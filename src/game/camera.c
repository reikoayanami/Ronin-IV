/* RKO (30/09/26 22:40) — T5.45: game/camera.c (0x8001B528-0x8002A7BC, G4NJDA; trozo sin TU entre chr_look.c y chr_obj.c; decomp propio desde el asm de GNT4): sistema de cámara del combate (fn_8001D6E8, fn_8001D7C8, fn_800299DC…), precedido de save_data_process y stats_update_cumulative_play_time. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
void HSD_CObjAlloc();
void HSD_CObjGetEyePosition();
void HSD_CObjGetFlags();
void HSD_CObjGetFov();
void HSD_CObjGetInterest();
void HSD_CObjGetInvViewingMtxPtr();
void HSD_CObjGetRoll();
void HSD_CObjGetScissor();
void HSD_CObjGetViewingMtxPtr();
void HSD_CObjGetViewportf();
void HSD_CObjMtxIsDirty();
void HSD_CObjSetEyePosition();
void HSD_CObjSetFar();
void HSD_CObjSetFlags();
void HSD_CObjSetFov();
void HSD_CObjSetInterest();
void HSD_CObjSetNear();
void HSD_CObjSetOrtho();
void HSD_CObjSetPerspective();
void HSD_CObjSetProjectionType();
void HSD_CObjSetRoll();
void HSD_CObjSetScissorx4();
void HSD_CObjSetViewportfx4();
void HSD_CObjSetupViewingMtx();
void HSD_Rand();
void MATH_800127f4_();
void MATH_80012878_();
void MATH_atan2();
void MATH_vec_zx_atan2();
void PSMTXConcat();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXMultVecSR();
void PSMTXRotAxisRad();
void PSMTXRotTrig();
void PSMTXTranspose();
void PSQUATDotProduct();
void PSQUATScale();
void PSVECAdd();
void PSVECCrossProduct();
void PSVECDistance();
void PSVECMag();
void PSVECNormalize();
void PSVECSubtract();
void TskSendMsg();
void acos();
void fn_8000A8FC();
void fn_8000AB1C();
void fn_8000AE90();
void fn_8000AEA8();
void fn_8000AEE8();
void fn_8000AF00();
void fn_8000AF18();
void fn_8000B0A8();
void fn_8000B0D4();
void fn_8000B0EC();
void fn_8000B154();
void fn_8002B58C();
void fn_8002B6D8();
void fn_800421C4();
void fn_80042254();
void fn_80053158();
void fn_80053484();
void fn_80056D28();
void fn_80057598();
void fn_80062050();
void fn_80062090();
void fn_80064120();
void fn_8007C2C8();
void fn_8007F378();
void fn_800E2384();
void fn_801D7D88();
void fn_801D86B8();
void fn_801D8DF0();
void fn_801D8E20();
void fn_801D8E70();
void get_chr_unlocked_1();
void get_chr_unlocked_2();
extern u8 jumptable_80207190[];
extern u8 jumptable_80207204[];
extern u8 jumptable_80207278[];
extern u8 jumptable_802072EC[];
extern u8 jumptable_80207308[];
extern u8 jumptable_80207324[];
extern u8 jumptable_80207340[];
extern u8 jumptable_8020735C[];
extern u8 jumptable_80207378[];
extern u8 jumptable_80207394[];
extern u8 jumptable_802073B0[];
extern u8 jumptable_802073CC[];
extern u8 jumptable_802073E8[];
extern u8 jumptable_80207460[];
extern u8 jumptable_8020747C[];
extern u8 jumptable_80207498[];
extern u8 jumptable_802074B4[];
extern u8 jumptable_802074D0[];
extern u8 jumptable_802074EC[];
extern u8 jumptable_80207508[];
extern u8 jumptable_80207540[];
extern u8 jumptable_80207578[];
extern u8 jumptable_802075B0[];
extern u8 jumptable_802075E8[];
extern u8 jumptable_80207620[];
extern u8 jumptable_80207658[];
extern u8 jumptable_80207690[];
extern u8 lbl_801FE2A0[];
extern u8 lbl_80222EB0[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231E8[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_80224B58[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80276950[8];
extern u8 lbl_8027703C[4];
extern u8 lbl_80277070[4];
extern u8 lbl_80277074[4];
extern u8 lbl_80277AC3[5];
extern const gf32 lbl_802784F0;
extern const gf32 lbl_802784F4;
extern const gf32 lbl_802784F8;
extern const gf32 lbl_802784FC;
extern const gf32 lbl_80278500;
extern const gf32 lbl_80278504;
extern const gf32 lbl_80278508;
extern const gf32 lbl_8027850C;
extern const gf32 lbl_80278510;
extern const gf32 lbl_80278514;
extern const gf32 lbl_80278518;
extern const gf32 lbl_8027851C;
extern const gf32 lbl_80278520;
extern const gf64 lbl_80278528;
extern const gf64 lbl_80278530;
extern const gf32 lbl_80278538;
extern const gf32 lbl_8027853C;
extern const gf32 lbl_80278540;
extern const gf32 lbl_80278544;
extern const gf32 lbl_80278548;
extern const gf32 lbl_8027854C;
extern const gf64 lbl_80278550;
extern const gf32 lbl_80278558;
extern const gf64 lbl_80278560;
extern const gf64 lbl_80278568;
extern const gf64 lbl_80278570;
extern const gf32 lbl_80278578;
extern const gf32 lbl_8027857C;
extern const gf32 lbl_80278580;
extern const gf32 lbl_80278584;
extern const gf32 lbl_80278588;
extern const gf32 lbl_8027858C;
extern const gf64 lbl_80278590;
extern const gf64 lbl_80278598;
extern const gf32 lbl_802785A0;
extern const gf64 lbl_802785A8;
extern const gf32 lbl_802785B0;
extern const gf32 lbl_802785B4;
extern const gf64 lbl_802785B8;
extern const gf32 lbl_802785C0;
extern const gf64 lbl_802785C8;
extern const gf64 lbl_802785D0;
extern const gf32 lbl_802785D8;
extern const gf64 lbl_802785E0;
extern const gf64 lbl_802785E8;
extern const gf64 lbl_802785F0;
extern const gf32 lbl_802785F8;
extern const gf64 lbl_80278600;
extern const gf64 lbl_80278608;
extern const gf64 lbl_80278610;
extern const gf32 lbl_80278618;
extern const gf32 lbl_8027861C;
extern const gf64 lbl_80278620;
extern const gf32 lbl_80278628;
extern const gf32 lbl_8027862C;
extern const gf64 lbl_80278630;
extern const gf64 lbl_80278638;
extern const gf32 lbl_80278640;
extern const gf32 lbl_80278644;
extern const gf64 lbl_80278648;
extern const gf32 lbl_80278650;
extern const gf64 lbl_80278658;
extern const gf64 lbl_80278660;
extern const gf32 lbl_80278668;
extern const gf32 lbl_8027866C;
extern const gf64 lbl_80278670;
extern const gf32 lbl_80278678;
extern const gf32 lbl_8027867C;
extern const gf32 lbl_80278680;
extern const gf32 lbl_80278684;
extern const gf32 lbl_80278688;
extern const gf64 lbl_80278690;
extern const gf64 lbl_80278698;
extern const gf32 lbl_802786A0;
extern const gf32 lbl_802786A4;
extern const gf32 lbl_802786A8;
extern const gf32 lbl_802786AC;
extern const gf64 lbl_802786B0;
extern const gf32 lbl_802786B8;
extern const gf32 lbl_802786BC;
extern const gf64 lbl_802786C0;
extern const gf64 lbl_802786C8;
extern const gf64 lbl_802786D0;
extern const gf32 lbl_802786D8;
extern const gf32 lbl_802786DC;
extern const gf64 lbl_802786E0;
extern const gf32 lbl_802786E8;
extern const gf32 lbl_802786EC;
extern const gf32 lbl_802786F0;
extern const gf32 lbl_802786F4;
extern const gf32 lbl_802786F8;
extern const gf64 lbl_80278700;
void memcpy();
void memset();
void movement_set_chr();
void sin();
void tan();
void save_data_process();
void fn_8001B5C8();
void fn_8001B6CC();
void stats_update_cumulative_play_time();
void fn_8001B780();
void fn_8001B888();
void fn_8001B924();
void fn_8001BA68();
void fn_8001D4DC();
void fn_8001D520();
void fn_8001D540();
void fn_8001D624();
void fn_8001D66C();
void fn_8001D6E8();
void fn_8001D71C();
void fn_8001D750();
void fn_8001D7C8();
void fn_8001D8E4();
void fn_8001DE8C();
void fn_8001E990();
void fn_8001EA8C();
void fn_8001EC94();
void fn_8001F280();
void fn_8001F834();
void fn_8001FA8C();
void fn_8001FC74();
void fn_80020010();
void fn_8002009C();
void fn_800200F4();
void fn_80020444();
void fn_80020834();
void fn_80021C8C();
void fn_80021D48();
void fn_80022CBC();
void fn_80023734();
void fn_80023F88();
void fn_80024168();
void fn_800241D4();
void fn_8002432C();
void fn_80024530();
void fn_80024ADC();
void fn_80025EC8();
void fn_80026734();
void fn_80026B5C();
void fn_800274F4();
void fn_800275C8();
void fn_8002774C();
void fn_80028580();
void fn_800290B4();
void fn_800290B8();
void fn_80029270();
void fn_800292E0();
void fn_8002943C();
void fn_800294B0();
void fn_80029534();
void fn_800296A8();
void fn_8002970C();
void fn_800298E4();
void fn_8002991C();
void fn_80029964();
void fn_800299D8();
void fn_800299DC();
void fn_80029B10();
void fn_80029B54();
void fn_80029C2C();
void fn_80029CF0();
void fn_80029D68();
void fn_80029F34();
void fn_8002A0F4();
void fn_8002A280();
void fn_8002A414();
void fn_8002A574();
void fn_8002A6D0();

asm void save_data_process() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_80224B58@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_80224B58@l
    li r5, 0x166c
    bl memcpy
    lis r4, lbl_80224B58@ha
    lis r3, lbl_802231E8@ha
    addi r4, r4, lbl_80224B58@l
    li r5, 0x1c0
    addi r3, r3, lbl_802231E8@l
    addi r4, r4, 0xa8
    bl memcpy
    lis r4, lbl_80224B58@ha
    lis r3, lbl_802233A8@ha
    addi r4, r4, lbl_80224B58@l
    li r5, 0x84
    addi r3, r3, lbl_802233A8@l
    addi r4, r4, 0x24
    bl memcpy
    lis r4, lbl_80224B58@ha
    lis r3, lbl_802231E8@ha
    addi r4, r4, lbl_80224B58@l
    li r0, 0x0
    stw r0, 0x20(r4)
    addi r3, r3, lbl_802231E8@l
    bl fn_8000B154
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    bl fn_8000B0EC
    lis r3, lbl_802233A8@ha
    li r0, 0x0
    sth r0, lbl_802233A8@l(r3)
    bl fn_8001B5C8
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001B5C8() {
    nofralloc
    lis r3, lbl_80224B58@ha
    li r0, 0x4
    addi r4, r3, lbl_80224B58@l
    lwz r5, lbl_80276950(r13)
    mr r6, r4
    li r7, 0x0
    mtctr r0
lbl_8001B5E4:
    lbz r0, 0x0(r5)
    lbz r3, 0x0(r6)
    extsb r0, r0
    xori r0, r0, 0xff
    clrlwi r0, r0, 24
    cmpw r3, r0
    bne lbl_8001B670
    lbz r0, 0x1(r5)
    addi r7, r7, 0x1
    lbzu r3, 0x1(r6)
    extsb r0, r0
    xori r0, r0, 0xff
    clrlwi r0, r0, 24
    cmpw r3, r0
    bne lbl_8001B670
    lbz r0, 0x2(r5)
    addi r7, r7, 0x1
    lbzu r3, 0x1(r6)
    extsb r0, r0
    xori r0, r0, 0xff
    clrlwi r0, r0, 24
    cmpw r3, r0
    bne lbl_8001B670
    lbz r0, 0x3(r5)
    addi r7, r7, 0x1
    lbzu r3, 0x1(r6)
    extsb r0, r0
    xori r0, r0, 0xff
    clrlwi r0, r0, 24
    cmpw r3, r0
    bne lbl_8001B670
    addi r5, r5, 0x4
    addi r6, r6, 0x1
    addi r7, r7, 0x1
    bdnz lbl_8001B5E4
lbl_8001B670:
    cmpwi r7, 0x10
    bne lbl_8001B684
    lis r3, lbl_802233A8@ha
    li r0, 0x1
    sth r0, lbl_802233A8@l(r3)
lbl_8001B684:
    li r0, 0x0
    stb r0, 0x0(r4)
    stb r0, 0x1(r4)
    stb r0, 0x2(r4)
    stb r0, 0x3(r4)
    stb r0, 0x4(r4)
    stb r0, 0x5(r4)
    stb r0, 0x6(r4)
    stb r0, 0x7(r4)
    stb r0, 0x8(r4)
    stb r0, 0x9(r4)
    stb r0, 0xa(r4)
    stb r0, 0xb(r4)
    stb r0, 0xc(r4)
    stb r0, 0xd(r4)
    stb r0, 0xe(r4)
    stb r0, 0xf(r4)
    blr
}

asm void fn_8001B6CC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80224B58@ha
    lis r3, lbl_802231E8@ha
    addi r6, r4, lbl_80224B58@l
    stw r0, 0x14(r1)
    addi r4, r3, lbl_802231E8@l
    li r5, 0x1c0
    addi r3, r6, 0xa8
    bl memcpy
    lis r4, lbl_80224B58@ha
    lis r3, lbl_802233A8@ha
    addi r6, r4, lbl_80224B58@l
    li r5, 0x84
    addi r4, r3, lbl_802233A8@l
    addi r3, r6, 0x24
    bl memcpy
    lwz r0, 0x14(r1)
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void stats_update_cumulative_play_time() {
    nofralloc
    lis r4, lbl_80224B58@ha
    cmpwi r3, 0x8
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x1604(r5)
    addi r0, r4, 0x1
    stw r0, 0x1604(r5)
    bge lbl_8001B750
    cmpwi r3, 0x0
    beqlr
    b lbl_8001B754
lbl_8001B750:
    cmpwi r3, 0xb
lbl_8001B754:
    lis r4, lbl_80224B58@ha
    lis r3, 0x14a
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x1608(r5)
    subi r0, r3, 0x6901
    addi r3, r4, 0x1
    cmplw r3, r0
    stw r3, 0x1608(r5)
    blelr
    stw r0, 0x1608(r5)
    blr
}

asm void fn_8001B780() {
    nofralloc
    lwz r0, 0x1c(r3)
    lis r4, lbl_802261D8@ha
    addi r5, r4, lbl_802261D8@l
    cmpwi r0, 0x0
    beqlr
    lwz r0, 0x14(r5)
    cmplwi r0, 0x1c
    bgtlr
    lis r4, jumptable_80207190@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80207190@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lha r0, 0xa(r3)
    lis r4, lbl_80224B58@ha
    addi r6, r4, lbl_80224B58@l
    lis r4, 0xf
    mulli r5, r0, 0xe
    addi r6, r6, 0x1398
    addi r0, r4, 0x423f
    lhzx r4, r6, r5
    addi r4, r4, 0x1
    sthx r4, r6, r5
    lha r3, 0xa(r3)
    mulli r4, r3, 0xe
    lhzx r3, r6, r4
    cmpw r3, r0
    ble lbl_8001B7FC
    li r0, 0x423f
    sthx r0, r6, r4
lbl_8001B7FC:
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    blr
    lwz r0, 0xa8(r5)
    lis r5, lbl_80224B58@ha
    lis r4, 0xf
    addi r8, r5, lbl_80224B58@l
    addi r5, r4, 0x423f
    li r4, 0x423f
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8001B874
lbl_8001B834:
    lwz r0, 0x98(r3)
    mulli r0, r0, 0xe
    add r7, r8, r0
    lhz r6, 0x1398(r7)
    addi r0, r6, 0x1
    sth r0, 0x1398(r7)
    lwz r0, 0x98(r3)
    mulli r0, r0, 0xe
    add r6, r8, r0
    addi r6, r6, 0x1398
    lhz r0, 0x0(r6)
    cmpw r0, r5
    ble lbl_8001B86C
    sth r4, 0x0(r6)
lbl_8001B86C:
    addi r3, r3, 0x4
    bdnz lbl_8001B834
lbl_8001B874:
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    blr
}

asm void fn_8001B888() {
    nofralloc
    lha r6, 0xa(r3)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lis r5, lbl_80224B58@ha
    lwz r0, 0x14(r3)
    mulli r6, r6, 0xe
    addi r3, r5, lbl_80224B58@l
    cmplwi r0, 0x1c
    add r3, r3, r6
    addi r5, r3, 0x1398
    bgtlr
    lis r3, jumptable_80207204@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207204@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    blr
    cmpwi r4, 0x0
    bne lbl_8001B8E8
    lhz r3, 0xa(r5)
    addi r0, r3, 0x1
    sth r0, 0xa(r5)
    b lbl_8001B8F4
lbl_8001B8E8:
    lhz r3, 0x6(r5)
    addi r0, r3, 0x1
    sth r0, 0x6(r5)
lbl_8001B8F4:
    lis r3, 0xf
    lhz r4, 0x6(r5)
    addi r0, r3, 0x423f
    cmpw r4, r0
    ble lbl_8001B910
    li r0, 0x423f
    sth r0, 0x6(r5)
lbl_8001B910:
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    blr
}

asm void fn_8001B924() {
    nofralloc
    lha r7, 0xa(r3)
    lis r5, lbl_802261D8@ha
    addi r5, r5, lbl_802261D8@l
    lis r6, lbl_80224B58@ha
    lwz r0, 0x14(r5)
    mulli r7, r7, 0xe
    addi r5, r6, lbl_80224B58@l
    cmplwi r0, 0x1c
    add r5, r5, r7
    addi r5, r5, 0x1398
    bgtlr
    lis r6, jumptable_80207278@ha
    slwi r0, r0, 2
    addi r6, r6, jumptable_80207278@l
    lwzx r0, r6, r0
    mtctr r0
    bctr
    blr
    cmpwi r4, 0x0
    bne lbl_8001B990
    lhz r4, 0x8(r5)
    addi r0, r4, 0x1
    sth r0, 0x8(r5)
    lhz r4, 0xa(r5)
    addi r0, r4, 0x1
    sth r0, 0xa(r5)
    b lbl_8001B9A8
lbl_8001B990:
    lhz r4, 0x4(r5)
    addi r0, r4, 0x1
    sth r0, 0x4(r5)
    lhz r4, 0x6(r5)
    addi r0, r4, 0x1
    sth r0, 0x6(r5)
lbl_8001B9A8:
    lhz r4, 0x2(r5)
    addi r0, r4, 0x1
    sth r0, 0x2(r5)
    lhz r0, 0xc(r5)
    lwz r3, 0x54(r3)
    cmpw r0, r3
    bge lbl_8001B9C8
    sth r3, 0xc(r5)
lbl_8001B9C8:
    lis r3, 0xf
    lhz r4, 0x8(r5)
    addi r0, r3, 0x423f
    cmpw r4, r0
    ble lbl_8001B9E4
    li r0, 0x423f
    sth r0, 0x8(r5)
lbl_8001B9E4:
    lis r3, 0xf
    lhz r4, 0xa(r5)
    addi r0, r3, 0x423f
    cmpw r4, r0
    ble lbl_8001BA00
    li r0, 0x423f
    sth r0, 0xa(r5)
lbl_8001BA00:
    lis r3, 0xf
    lhz r4, 0x4(r5)
    addi r0, r3, 0x423f
    cmpw r4, r0
    ble lbl_8001BA1C
    li r0, 0x423f
    sth r0, 0x4(r5)
lbl_8001BA1C:
    lis r3, 0xf
    lhz r4, 0x6(r5)
    addi r0, r3, 0x423f
    cmpw r4, r0
    ble lbl_8001BA38
    li r0, 0x423f
    sth r0, 0x6(r5)
lbl_8001BA38:
    lis r3, 0xf
    lhz r4, 0x2(r5)
    addi r0, r3, 0x423f
    cmpw r4, r0
    ble lbl_8001BA54
    li r0, 0x423f
    sth r0, 0x2(r5)
lbl_8001BA54:
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    blr
}

asm void fn_8001BA68() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    addi r30, r5, lbl_802261D8@l
    mr r27, r3
    mr r28, r4
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001BAA0
    lwz r3, 0x40(r30)
    bl fn_800E2384
    mr r29, r3
lbl_8001BAA0:
    lwz r0, 0x14(r30)
    cmplwi r0, 0x1c
    bgt lbl_8001D3F4
    lis r3, jumptable_802073E8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802073E8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x1
    addi r31, r3, lbl_802231E8@l
    li r4, 0x0
    stw r4, 0x24(r31)
    beq lbl_8001BB88
    bge lbl_8001BAEC
    cmpwi r28, 0x0
    bge lbl_8001BAF8
    b lbl_8001BEA0
lbl_8001BAEC:
    cmpwi r28, 0x3
    bge lbl_8001BEA0
    b lbl_8001BC00
lbl_8001BAF8:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001BB10
    stw r4, 0x2260(r3)
lbl_8001BB10:
    lha r0, 0x40(r27)
    mulli r0, r0, 0xc8
    stw r0, 0x24(r31)
    bl fn_8001D4DC
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001BB48
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_8001BB48
    rlwinm r0, r3, 0, 3, 0
    stw r0, 0x3c(r4)
lbl_8001BB48:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0xc74(r3)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_8001D4C8
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001D4C8
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_8001D4C8
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001D4C8
lbl_8001BB88:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001BBA0
    stw r4, 0x2260(r3)
lbl_8001BBA0:
    lha r3, 0x40(r27)
    lwz r0, 0x8(r30)
    mulli r3, r3, 0xc8
    rlwinm. r0, r0, 0, 2, 2
    stw r3, 0x24(r31)
    beq lbl_8001BBD4
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_8001BBD4
    rlwinm r0, r3, 0, 3, 0
    stw r0, 0x3c(r4)
lbl_8001BBD4:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001BEA0
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_8001BEA0
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001BEA0
lbl_8001BC00:
    lha r0, 0x40(r27)
    lis r3, lbl_80224B58@ha
    addi r6, r3, lbl_80224B58@l
    li r3, 0x1
    mulli r7, r0, 0xc8
    lwz r4, 0x1618(r6)
    lwz r5, 0x1620(r6)
    addi r0, r4, 0x1
    lwz r4, 0x161c(r6)
    stw r7, 0x24(r31)
    stw r0, 0x1618(r6)
    lha r0, 0x10(r27)
    add r0, r5, r0
    stw r0, 0x1620(r6)
    lwz r0, 0x1c(r27)
    add r0, r4, r0
    stw r3, 0x20(r6)
    stw r0, 0x161c(r6)
    lha r4, 0xa(r27)
    cmpwi r4, 0x20
    bge lbl_8001BC60
    slw r3, r3, r4
    bl fn_8000AF00
    b lbl_8001BC6C
lbl_8001BC60:
    subi r0, r4, 0x20
    slw r3, r3, r0
    bl fn_8000AEE8
lbl_8001BC6C:
    li r3, 0x2
    bl fn_8000B0D4
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001BCC4
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    clrlwi. r0, r3, 31
    beq lbl_8001BCC4
    lwz r0, 0x30(r27)
    cmplw r0, r29
    blt lbl_8001BCB4
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001BCC4
lbl_8001BCB4:
    rlwinm r0, r3, 0, 3, 0
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001BCC4:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001BD14
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8001BD14
    lwz r0, 0x74(r27)
    cmpwi r0, 0x0
    bne lbl_8001BD04
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001BD14
lbl_8001BD04:
    rlwinm r0, r3, 0, 3, 0
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001BD14:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001BD64
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8001BD64
    lwz r0, 0x78(r27)
    cmpwi r0, 0x0
    bne lbl_8001BD54
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001BD64
lbl_8001BD54:
    rlwinm r0, r3, 0, 3, 0
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001BD64:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001BDB4
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8001BDB4
    lwz r0, 0x7c(r27)
    cmpw r0, r29
    blt lbl_8001BDA4
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001BDB4
lbl_8001BDA4:
    rlwinm r0, r3, 0, 3, 0
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001BDB4:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001BE18
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_8001BE18
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_8001BDFC
    lwz r0, 0x70(r27)
    cmpwi r0, 0x0
    bne lbl_8001BDFC
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001BE18
lbl_8001BDFC:
    lwz r0, 0x3c(r4)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    rlwinm r0, r0, 0, 3, 0
    lwz r3, 0x40(r3)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001BE18:
    bl fn_80057598
    cmpwi r3, 0x0
    blt lbl_8001BEA0
    cmplwi r3, 0x6
    bgt lbl_8001BEA0
    lis r4, jumptable_802073CC@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_802073CC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1388
    stw r0, 0x24(r31)
    b lbl_8001BEA0
    lwz r3, 0x24(r31)
    addi r0, r3, 0xbb8
    stw r0, 0x24(r31)
    b lbl_8001BEA0
    lwz r3, 0x24(r31)
    addi r0, r3, 0x5dc
    stw r0, 0x24(r31)
    b lbl_8001BEA0
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3e8
    stw r0, 0x24(r31)
    b lbl_8001BEA0
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001BEA0
    lwz r3, 0x24(r31)
    addi r0, r3, 0x12c
    stw r0, 0x24(r31)
lbl_8001BEA0:
    bl fn_8001D4DC
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x1
    addi r31, r3, lbl_802231E8@l
    li r4, 0x0
    stw r4, 0x24(r31)
    beq lbl_8001BF18
    bge lbl_8001BEE0
    cmpwi r28, 0x0
    bge lbl_8001BEEC
    b lbl_8001C010
lbl_8001BEE0:
    cmpwi r28, 0x3
    bge lbl_8001C010
    b lbl_8001BF40
lbl_8001BEEC:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001BF04
    stw r4, 0x2260(r3)
lbl_8001BF04:
    lha r0, 0x40(r27)
    mulli r0, r0, 0x190
    stw r0, 0x24(r31)
    bl fn_8001D4DC
    b lbl_8001D4C8
lbl_8001BF18:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001BF30
    stw r4, 0x2260(r3)
lbl_8001BF30:
    lha r0, 0x40(r27)
    mulli r0, r0, 0x190
    stw r0, 0x24(r31)
    b lbl_8001C010
lbl_8001BF40:
    lha r4, 0x40(r27)
    lis r3, lbl_80224B58@ha
    addi r6, r3, lbl_80224B58@l
    li r0, 0x1
    mulli r7, r4, 0x190
    lwz r3, 0x1618(r6)
    lwz r5, 0x1620(r6)
    addi r3, r3, 0x1
    lwz r4, 0x161c(r6)
    stw r7, 0x24(r31)
    stw r3, 0x1618(r6)
    lha r3, 0x10(r27)
    add r3, r5, r3
    stw r3, 0x1620(r6)
    lwz r3, 0x1c(r27)
    add r3, r4, r3
    stw r0, 0x20(r6)
    stw r3, 0x161c(r6)
    bl fn_80057598
    cmpwi r3, 0x0
    blt lbl_8001C010
    cmplwi r3, 0x6
    bgt lbl_8001C010
    lis r4, jumptable_802073B0@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_802073B0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1388
    stw r0, 0x24(r31)
    b lbl_8001C010
    lwz r3, 0x24(r31)
    addi r0, r3, 0xbb8
    stw r0, 0x24(r31)
    b lbl_8001C010
    lwz r3, 0x24(r31)
    addi r0, r3, 0x5dc
    stw r0, 0x24(r31)
    b lbl_8001C010
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3e8
    stw r0, 0x24(r31)
    b lbl_8001C010
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001C010
    lwz r3, 0x24(r31)
    addi r0, r3, 0x12c
    stw r0, 0x24(r31)
lbl_8001C010:
    bl fn_8001D4DC
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x1
    addi r31, r3, lbl_802231E8@l
    li r4, 0x0
    stw r4, 0x24(r31)
    beq lbl_8001C0C4
    bge lbl_8001C050
    cmpwi r28, 0x0
    bge lbl_8001C05C
    b lbl_8001C324
lbl_8001C050:
    cmpwi r28, 0x3
    bge lbl_8001C324
    b lbl_8001C114
lbl_8001C05C:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001C074
    stw r4, 0x2260(r3)
lbl_8001C074:
    lha r0, 0x40(r27)
    mulli r0, r0, 0xc8
    stw r0, 0x24(r31)
    bl fn_8001D4DC
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0xc74(r3)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_8001D4C8
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001D4C8
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_8001D4C8
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001D4C8
lbl_8001C0C4:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001C0DC
    stw r4, 0x2260(r3)
lbl_8001C0DC:
    lha r3, 0x40(r27)
    lwz r0, 0x8(r30)
    mulli r3, r3, 0xc8
    rlwinm. r0, r0, 0, 2, 2
    stw r3, 0x24(r31)
    beq lbl_8001C324
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_8001C324
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001C324
lbl_8001C114:
    lha r4, 0x40(r27)
    lis r3, lbl_80224B58@ha
    addi r6, r3, lbl_80224B58@l
    lwz r0, 0x8(r30)
    mulli r7, r4, 0xc8
    lwz r3, 0x1618(r6)
    rlwinm. r0, r0, 0, 2, 2
    lwz r5, 0x1620(r6)
    addi r3, r3, 0x1
    lwz r4, 0x161c(r6)
    stw r7, 0x24(r31)
    li r0, 0x1
    stw r3, 0x1618(r6)
    lha r3, 0x10(r27)
    add r3, r5, r3
    stw r3, 0x1620(r6)
    lwz r3, 0x1c(r27)
    add r3, r4, r3
    stw r0, 0x20(r6)
    stw r3, 0x161c(r6)
    beq lbl_8001C1AC
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    clrlwi. r0, r3, 31
    beq lbl_8001C1AC
    lwz r0, 0x30(r27)
    cmplw r0, r29
    blt lbl_8001C19C
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001C1AC
lbl_8001C19C:
    rlwinm r0, r3, 0, 3, 0
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001C1AC:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001C1FC
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8001C1FC
    lwz r0, 0x74(r27)
    cmpwi r0, 0x0
    bne lbl_8001C1EC
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001C1FC
lbl_8001C1EC:
    rlwinm r0, r3, 0, 3, 0
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001C1FC:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001C24C
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8001C24C
    lwz r0, 0x78(r27)
    cmpwi r0, 0x0
    bne lbl_8001C23C
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001C24C
lbl_8001C23C:
    rlwinm r0, r3, 0, 3, 0
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001C24C:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001C29C
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8001C29C
    lwz r0, 0x80(r27)
    cmpw r0, r29
    blt lbl_8001C28C
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001C29C
lbl_8001C28C:
    rlwinm r0, r3, 0, 3, 0
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001C29C:
    bl fn_80057598
    cmpwi r3, 0x0
    blt lbl_8001C324
    cmplwi r3, 0x6
    bgt lbl_8001C324
    lis r4, jumptable_80207394@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80207394@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1388
    stw r0, 0x24(r31)
    b lbl_8001C324
    lwz r3, 0x24(r31)
    addi r0, r3, 0xbb8
    stw r0, 0x24(r31)
    b lbl_8001C324
    lwz r3, 0x24(r31)
    addi r0, r3, 0x5dc
    stw r0, 0x24(r31)
    b lbl_8001C324
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3e8
    stw r0, 0x24(r31)
    b lbl_8001C324
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001C324
    lwz r3, 0x24(r31)
    addi r0, r3, 0x12c
    stw r0, 0x24(r31)
lbl_8001C324:
    bl fn_8001D4DC
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x0
    addi r31, r3, lbl_802231E8@l
    li r4, 0x0
    stw r4, 0x24(r31)
    beq lbl_8001C364
    blt lbl_8001C514
    cmpwi r28, 0x3
    bge lbl_8001C514
    b lbl_8001C3C8
lbl_8001C364:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001C37C
    stw r4, 0x2260(r3)
lbl_8001C37C:
    lis r3, lbl_8022342C@ha
    lha r4, 0x40(r27)
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0xc74(r3)
    mulli r3, r4, 0xc8
    rlwinm. r0, r0, 0, 21, 21
    stw r3, 0x24(r31)
    bne lbl_8001C514
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001C514
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_8001C514
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001C514
lbl_8001C3C8:
    lis r4, lbl_80224B58@ha
    lis r3, 0x99
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x1624(r5)
    subi r0, r3, 0x6981
    addi r3, r4, 0x1
    cmplw r3, r0
    stw r3, 0x1624(r5)
    ble lbl_8001C3F0
    stw r0, 0x1624(r5)
lbl_8001C3F0:
    lha r3, 0x40(r27)
    lwz r0, 0x8(r30)
    mulli r3, r3, 0xc8
    rlwinm. r0, r0, 0, 2, 2
    stw r3, 0x24(r31)
    beq lbl_8001C44C
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8001C44C
    lwz r0, 0x64(r27)
    cmpw r0, r29
    blt lbl_8001C43C
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001C44C
lbl_8001C43C:
    rlwinm r0, r3, 0, 3, 0
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001C44C:
    bl fn_80057598
    cmpwi r3, 0x0
    blt lbl_8001C4D4
    cmplwi r3, 0x6
    bgt lbl_8001C4D4
    lis r4, jumptable_80207378@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80207378@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1388
    stw r0, 0x24(r31)
    b lbl_8001C4D4
    lwz r3, 0x24(r31)
    addi r0, r3, 0xbb8
    stw r0, 0x24(r31)
    b lbl_8001C4D4
    lwz r3, 0x24(r31)
    addi r0, r3, 0x5dc
    stw r0, 0x24(r31)
    b lbl_8001C4D4
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3e8
    stw r0, 0x24(r31)
    b lbl_8001C4D4
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001C4D4
    lwz r3, 0x24(r31)
    addi r0, r3, 0x12c
    stw r0, 0x24(r31)
lbl_8001C4D4:
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    lha r0, 0x40(r27)
    cmpwi r0, 0xf
    blt lbl_8001C4F8
    li r3, 0x8
    bl fn_8000B0D4
lbl_8001C4F8:
    mr r3, r27
    li r4, 0x2
    bl fn_80056D28
    cmpwi r3, 0x0
    bne lbl_8001C514
    li r3, 0x20
    bl fn_8000B0D4
lbl_8001C514:
    bl fn_8001D4DC
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x0
    addi r31, r3, lbl_802231E8@l
    li r4, 0x0
    stw r4, 0x24(r31)
    beq lbl_8001C544
    blt lbl_8001C668
    cmpwi r28, 0x3
    bge lbl_8001C668
    b lbl_8001C56C
lbl_8001C544:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001C55C
    stw r4, 0x2260(r3)
lbl_8001C55C:
    lha r0, 0x40(r27)
    mulli r0, r0, 0x190
    stw r0, 0x24(r31)
    b lbl_8001C668
lbl_8001C56C:
    lis r4, lbl_80224B58@ha
    lis r3, 0x99
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x1624(r5)
    subi r0, r3, 0x6981
    addi r3, r4, 0x1
    cmplw r3, r0
    stw r3, 0x1624(r5)
    ble lbl_8001C594
    stw r0, 0x1624(r5)
lbl_8001C594:
    lha r0, 0x40(r27)
    mulli r0, r0, 0x190
    stw r0, 0x24(r31)
    bl fn_80057598
    cmpwi r3, 0x0
    blt lbl_8001C628
    cmplwi r3, 0x6
    bgt lbl_8001C628
    lis r4, jumptable_8020735C@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_8020735C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1388
    stw r0, 0x24(r31)
    b lbl_8001C628
    lwz r3, 0x24(r31)
    addi r0, r3, 0xbb8
    stw r0, 0x24(r31)
    b lbl_8001C628
    lwz r3, 0x24(r31)
    addi r0, r3, 0x5dc
    stw r0, 0x24(r31)
    b lbl_8001C628
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3e8
    stw r0, 0x24(r31)
    b lbl_8001C628
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001C628
    lwz r3, 0x24(r31)
    addi r0, r3, 0x12c
    stw r0, 0x24(r31)
lbl_8001C628:
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    lha r0, 0x40(r27)
    cmpwi r0, 0xf
    blt lbl_8001C64C
    li r3, 0x8
    bl fn_8000B0D4
lbl_8001C64C:
    mr r3, r27
    li r4, 0x6
    bl fn_80056D28
    cmpwi r3, 0x0
    bne lbl_8001C668
    li r3, 0x20
    bl fn_8000B0D4
lbl_8001C668:
    bl fn_8001D4DC
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x0
    addi r31, r3, lbl_802231E8@l
    li r4, 0x0
    stw r4, 0x24(r31)
    beq lbl_8001C698
    blt lbl_8001C848
    cmpwi r28, 0x3
    bge lbl_8001C848
    b lbl_8001C6FC
lbl_8001C698:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001C6B0
    stw r4, 0x2260(r3)
lbl_8001C6B0:
    lis r3, lbl_8022342C@ha
    lha r4, 0x40(r27)
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0xc74(r3)
    mulli r3, r4, 0x190
    rlwinm. r0, r0, 0, 21, 21
    stw r3, 0x24(r31)
    bne lbl_8001C848
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001C848
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_8001C848
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001C848
lbl_8001C6FC:
    lis r4, lbl_80224B58@ha
    lis r3, 0x99
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x1624(r5)
    subi r0, r3, 0x6981
    addi r3, r4, 0x1
    cmplw r3, r0
    stw r3, 0x1624(r5)
    ble lbl_8001C724
    stw r0, 0x1624(r5)
lbl_8001C724:
    lha r3, 0x40(r27)
    lwz r0, 0x8(r30)
    mulli r3, r3, 0x190
    rlwinm. r0, r0, 0, 2, 2
    stw r3, 0x24(r31)
    beq lbl_8001C780
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x3c(r4)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8001C780
    lwz r0, 0x64(r27)
    cmpw r0, r29
    blt lbl_8001C770
    oris r0, r3, 0x4000
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000AB1C
    b lbl_8001C780
lbl_8001C770:
    rlwinm r0, r3, 0, 3, 0
    lwz r3, 0x40(r4)
    stw r0, 0x3c(r4)
    bl fn_8000A8FC
lbl_8001C780:
    bl fn_80057598
    cmpwi r3, 0x0
    blt lbl_8001C808
    cmplwi r3, 0x6
    bgt lbl_8001C808
    lis r4, jumptable_80207340@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80207340@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1388
    stw r0, 0x24(r31)
    b lbl_8001C808
    lwz r3, 0x24(r31)
    addi r0, r3, 0xbb8
    stw r0, 0x24(r31)
    b lbl_8001C808
    lwz r3, 0x24(r31)
    addi r0, r3, 0x5dc
    stw r0, 0x24(r31)
    b lbl_8001C808
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3e8
    stw r0, 0x24(r31)
    b lbl_8001C808
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001C808
    lwz r3, 0x24(r31)
    addi r0, r3, 0x12c
    stw r0, 0x24(r31)
lbl_8001C808:
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    lha r0, 0x40(r27)
    cmpwi r0, 0xf
    blt lbl_8001C82C
    li r3, 0x8
    bl fn_8000B0D4
lbl_8001C82C:
    mr r3, r27
    li r4, 0x8
    bl fn_80056D28
    cmpwi r3, 0x0
    bne lbl_8001C848
    li r3, 0x20
    bl fn_8000B0D4
lbl_8001C848:
    bl fn_8001D4DC
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x1
    addi r31, r3, lbl_802231E8@l
    li r4, 0x0
    stw r4, 0x24(r31)
    beq lbl_8001C8E8
    bge lbl_8001C878
    cmpwi r28, 0x0
    bge lbl_8001C884
    b lbl_8001CA80
lbl_8001C878:
    cmpwi r28, 0x3
    bge lbl_8001CA80
    b lbl_8001C938
lbl_8001C884:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001C89C
    stw r4, 0x2260(r3)
lbl_8001C89C:
    lis r3, lbl_8022342C@ha
    lha r4, 0x40(r27)
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0xc74(r3)
    mulli r3, r4, 0x12c
    rlwinm. r0, r0, 0, 21, 21
    stw r3, 0x24(r31)
    bne lbl_8001CA80
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001CA80
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_8001CA80
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001CA80
lbl_8001C8E8:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001C900
    stw r4, 0x2260(r3)
lbl_8001C900:
    lha r3, 0x40(r27)
    lwz r0, 0x8(r30)
    mulli r3, r3, 0x12c
    rlwinm. r0, r0, 0, 2, 2
    stw r3, 0x24(r31)
    beq lbl_8001CA80
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_8001CA80
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001CA80
lbl_8001C938:
    lha r0, 0x40(r27)
    mulli r0, r0, 0x12c
    stw r0, 0x24(r31)
    lha r3, 0xa(r27)
    cmpwi r3, 0x20
    bge lbl_8001C960
    li r0, 0x1
    slw r3, r0, r3
    bl fn_8000AEA8
    b lbl_8001C970
lbl_8001C960:
    subi r0, r3, 0x20
    li r3, 0x1
    slw r3, r3, r0
    bl fn_8000AE90
lbl_8001C970:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001C9C4
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lwz r4, 0x3c(r5)
    rlwinm. r0, r4, 0, 27, 27
    beq lbl_8001C9C4
    mulli r0, r29, 0xe10
    lwz r3, 0x84(r27)
    cmplw r3, r0
    bge lbl_8001C9B4
    oris r0, r4, 0x4000
    lwz r3, 0x40(r5)
    stw r0, 0x3c(r5)
    bl fn_8000AB1C
    b lbl_8001C9C4
lbl_8001C9B4:
    rlwinm r0, r4, 0, 3, 0
    lwz r3, 0x40(r5)
    stw r0, 0x3c(r5)
    bl fn_8000A8FC
lbl_8001C9C4:
    bl fn_80057598
    cmpwi r3, 0x0
    blt lbl_8001CA4C
    cmplwi r3, 0x6
    bgt lbl_8001CA4C
    lis r4, jumptable_80207324@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80207324@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1388
    stw r0, 0x24(r31)
    b lbl_8001CA4C
    lwz r3, 0x24(r31)
    addi r0, r3, 0xbb8
    stw r0, 0x24(r31)
    b lbl_8001CA4C
    lwz r3, 0x24(r31)
    addi r0, r3, 0x5dc
    stw r0, 0x24(r31)
    b lbl_8001CA4C
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3e8
    stw r0, 0x24(r31)
    b lbl_8001CA4C
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001CA4C
    lwz r3, 0x24(r31)
    addi r0, r3, 0x12c
    stw r0, 0x24(r31)
lbl_8001CA4C:
    li r3, 0x4
    bl fn_8000B0D4
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r4, r3, lbl_80224B58@l
    mr r3, r27
    stw r0, 0x20(r4)
    li r4, 0x3
    bl fn_80056D28
    cmpwi r3, 0x0
    bne lbl_8001CA80
    li r3, 0x10
    bl fn_8000B0D4
lbl_8001CA80:
    bl fn_8001D4DC
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x1
    addi r31, r3, lbl_802231E8@l
    li r4, 0x0
    stw r4, 0x24(r31)
    beq lbl_8001CB20
    bge lbl_8001CAB0
    cmpwi r28, 0x0
    bge lbl_8001CABC
    b lbl_8001CC8C
lbl_8001CAB0:
    cmpwi r28, 0x3
    bge lbl_8001CC8C
    b lbl_8001CB70
lbl_8001CABC:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001CAD4
    stw r4, 0x2260(r3)
lbl_8001CAD4:
    lis r3, lbl_8022342C@ha
    lha r4, 0x40(r27)
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0xc74(r3)
    mulli r3, r4, 0x12c
    rlwinm. r0, r0, 0, 21, 21
    stw r3, 0x24(r31)
    bne lbl_8001CC8C
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001CC8C
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_8001CC8C
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001CC8C
lbl_8001CB20:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001CB38
    stw r4, 0x2260(r3)
lbl_8001CB38:
    lha r3, 0x40(r27)
    lwz r0, 0x8(r30)
    mulli r3, r3, 0x12c
    rlwinm. r0, r0, 0, 2, 2
    stw r3, 0x24(r31)
    beq lbl_8001CC8C
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_8001CC8C
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001CC8C
lbl_8001CB70:
    lha r3, 0x40(r27)
    lwz r0, 0x8(r30)
    mulli r3, r3, 0x12c
    rlwinm. r0, r0, 0, 2, 2
    stw r3, 0x24(r31)
    beq lbl_8001CBD0
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lwz r4, 0x3c(r5)
    rlwinm. r0, r4, 0, 27, 27
    beq lbl_8001CBD0
    mulli r0, r29, 0xe10
    lwz r3, 0x84(r27)
    cmplw r3, r0
    bge lbl_8001CBC0
    oris r0, r4, 0x4000
    lwz r3, 0x40(r5)
    stw r0, 0x3c(r5)
    bl fn_8000AB1C
    b lbl_8001CBD0
lbl_8001CBC0:
    rlwinm r0, r4, 0, 3, 0
    lwz r3, 0x40(r5)
    stw r0, 0x3c(r5)
    bl fn_8000A8FC
lbl_8001CBD0:
    bl fn_80057598
    cmpwi r3, 0x0
    blt lbl_8001CC58
    cmplwi r3, 0x6
    bgt lbl_8001CC58
    lis r4, jumptable_80207308@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80207308@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1388
    stw r0, 0x24(r31)
    b lbl_8001CC58
    lwz r3, 0x24(r31)
    addi r0, r3, 0xbb8
    stw r0, 0x24(r31)
    b lbl_8001CC58
    lwz r3, 0x24(r31)
    addi r0, r3, 0x5dc
    stw r0, 0x24(r31)
    b lbl_8001CC58
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3e8
    stw r0, 0x24(r31)
    b lbl_8001CC58
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001CC58
    lwz r3, 0x24(r31)
    addi r0, r3, 0x12c
    stw r0, 0x24(r31)
lbl_8001CC58:
    li r3, 0x4
    bl fn_8000B0D4
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r4, r3, lbl_80224B58@l
    mr r3, r27
    stw r0, 0x20(r4)
    li r4, 0x9
    bl fn_80056D28
    cmpwi r3, 0x0
    bne lbl_8001CC8C
    li r3, 0x10
    bl fn_8000B0D4
lbl_8001CC8C:
    bl fn_8001D4DC
    b lbl_8001D408
    lha r0, 0x4(r27)
    cmpwi r0, 0x0
    bne lbl_8001CCD0
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x3
    addi r3, r3, lbl_802231E8@l
    li r0, 0x0
    stw r0, 0x24(r3)
    bge lbl_8001CCD0
    cmpwi r28, 0x0
    bge lbl_8001CCC4
    b lbl_8001CCD0
lbl_8001CCC4:
    lwz r0, 0xa0(r30)
    mulli r0, r0, 0xc8
    stw r0, 0x24(r3)
lbl_8001CCD0:
    bl fn_8001D4DC
    b lbl_8001D408
    lha r0, 0x4(r27)
    cmpwi r0, 0x0
    bne lbl_8001CD14
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x3
    addi r3, r3, lbl_802231E8@l
    li r0, 0x0
    stw r0, 0x24(r3)
    bge lbl_8001CD14
    cmpwi r28, 0x0
    bge lbl_8001CD08
    b lbl_8001CD14
lbl_8001CD08:
    lwz r0, 0xa0(r30)
    mulli r0, r0, 0x190
    stw r0, 0x24(r3)
lbl_8001CD14:
    bl fn_8001D4DC
    b lbl_8001D408
    lha r0, 0x4(r27)
    cmpwi r0, 0x0
    bne lbl_8001CD58
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x3
    addi r3, r3, lbl_802231E8@l
    li r0, 0x0
    stw r0, 0x24(r3)
    bge lbl_8001CD58
    cmpwi r28, 0x0
    bge lbl_8001CD4C
    b lbl_8001CD58
lbl_8001CD4C:
    lwz r0, 0xa0(r30)
    mulli r0, r0, 0x258
    stw r0, 0x24(r3)
lbl_8001CD58:
    bl fn_8001D4DC
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x3
    addi r3, r3, lbl_802231E8@l
    li r0, 0x0
    stw r0, 0x24(r3)
    bge lbl_8001CD90
    cmpwi r28, 0x0
    bge lbl_8001CD84
    b lbl_8001CD90
lbl_8001CD84:
    lwz r0, 0xa0(r30)
    mulli r0, r0, 0xc8
    stw r0, 0x24(r3)
lbl_8001CD90:
    bl fn_8001D4DC
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x3
    addi r3, r3, lbl_802231E8@l
    li r0, 0x0
    stw r0, 0x24(r3)
    bge lbl_8001CDC8
    cmpwi r28, 0x0
    bge lbl_8001CDBC
    b lbl_8001CDC8
lbl_8001CDBC:
    lwz r0, 0xa0(r30)
    mulli r0, r0, 0x258
    stw r0, 0x24(r3)
lbl_8001CDC8:
    bl fn_8001D4DC
    b lbl_8001D408
    lwz r0, 0x8(r30)
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    li r4, 0x0
    rlwinm. r0, r0, 0, 2, 2
    stw r4, 0x24(r3)
    beq lbl_8001D408
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r4, 0x3c(r3)
    rlwinm. r0, r4, 0, 24, 24
    beq lbl_8001D408
    rlwinm. r0, r4, 0, 1, 1
    bne lbl_8001D408
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    li r0, 0x0
    addi r3, r3, lbl_802231E8@l
    stw r0, 0x24(r3)
    b lbl_8001D408
    cmpwi r28, 0x0
    beq lbl_8001CE40
    blt lbl_8001CF04
    cmpwi r28, 0x3
    bge lbl_8001CF04
    b lbl_8001CE60
lbl_8001CE40:
    lwz r0, 0x64(r27)
    lis r3, lbl_802231E8@ha
    addi r4, r3, lbl_802231E8@l
    mulli r0, r0, 0x1e
    lwz r3, 0x24(r4)
    add r0, r3, r0
    stw r0, 0x24(r4)
    b lbl_8001CF04
lbl_8001CE60:
    lwz r0, 0x64(r27)
    lis r3, lbl_802231E8@ha
    addi r31, r3, lbl_802231E8@l
    mulli r0, r0, 0x1e
    lwz r3, 0x24(r31)
    add r0, r3, r0
    stw r0, 0x24(r31)
    bl fn_80057598
    cmpwi r3, 0x0
    blt lbl_8001CF04
    cmplwi r3, 0x6
    bgt lbl_8001CF04
    lis r4, jumptable_802072EC@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_802072EC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1388
    stw r0, 0x24(r31)
    b lbl_8001CF04
    lwz r3, 0x24(r31)
    addi r0, r3, 0xbb8
    stw r0, 0x24(r31)
    b lbl_8001CF04
    lwz r3, 0x24(r31)
    addi r0, r3, 0x5dc
    stw r0, 0x24(r31)
    b lbl_8001CF04
    lwz r3, 0x24(r31)
    addi r0, r3, 0x3e8
    stw r0, 0x24(r31)
    b lbl_8001CF04
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001CF04
    lwz r3, 0x24(r31)
    addi r0, r3, 0x12c
    stw r0, 0x24(r31)
lbl_8001CF04:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001CF34
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r4, 0x3c(r3)
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8001CF34
    rlwinm. r0, r4, 0, 1, 1
    bne lbl_8001CF34
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
lbl_8001CF34:
    bl fn_8001D4DC
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x1
    addi r31, r3, lbl_802231E8@l
    li r4, 0x0
    stw r4, 0x24(r31)
    beq lbl_8001D088
    bge lbl_8001CF64
    cmpwi r28, 0x0
    bge lbl_8001CF70
    b lbl_8001D318
lbl_8001CF64:
    cmpwi r28, 0x3
    bge lbl_8001D318
    b lbl_8001D124
lbl_8001CF70:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001CF88
    stw r4, 0x2260(r3)
lbl_8001CF88:
    lwz r0, 0x8(r30)
    clrlwi. r0, r0, 31
    beq lbl_8001D00C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_8001CFDC
    bge lbl_8001CFB8
    cmpwi r0, 0x0
    bge lbl_8001CFC4
    b lbl_8001D080
lbl_8001CFB8:
    cmpwi r0, 0x3
    bge lbl_8001D080
    b lbl_8001CFF4
lbl_8001CFC4:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x190
    stw r0, 0x24(r31)
    b lbl_8001D080
lbl_8001CFDC:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001D080
lbl_8001CFF4:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x258
    stw r0, 0x24(r31)
    b lbl_8001D080
lbl_8001D00C:
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_8001D054
    bge lbl_8001D030
    cmpwi r0, 0x0
    bge lbl_8001D03C
    b lbl_8001D080
lbl_8001D030:
    cmpwi r0, 0x3
    bge lbl_8001D080
    b lbl_8001D06C
lbl_8001D03C:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x190
    stw r0, 0x24(r31)
    b lbl_8001D080
lbl_8001D054:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001D080
lbl_8001D06C:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x258
    stw r0, 0x24(r31)
lbl_8001D080:
    bl fn_8001D4DC
    b lbl_8001D4C8
lbl_8001D088:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x2260(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8001D0A0
    stw r4, 0x2260(r3)
lbl_8001D0A0:
    lwz r0, 0x8(r30)
    clrlwi. r0, r0, 31
    bne lbl_8001D318
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_8001D0F4
    bge lbl_8001D0D0
    cmpwi r0, 0x0
    bge lbl_8001D0DC
    b lbl_8001D318
lbl_8001D0D0:
    cmpwi r0, 0x3
    bge lbl_8001D318
    b lbl_8001D10C
lbl_8001D0DC:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x190
    stw r0, 0x24(r31)
    b lbl_8001D318
lbl_8001D0F4:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001D318
lbl_8001D10C:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x258
    stw r0, 0x24(r31)
    b lbl_8001D318
lbl_8001D124:
    lwz r0, 0x8(r30)
    clrlwi. r0, r0, 31
    beq lbl_8001D17C
    lha r0, 0x6(r31)
    cmpwi r0, 0x1
    beq lbl_8001D164
    bge lbl_8001D14C
    cmpwi r0, 0x0
    bge lbl_8001D158
    b lbl_8001D2B0
lbl_8001D14C:
    cmpwi r0, 0x3
    bge lbl_8001D2B0
    b lbl_8001D170
lbl_8001D158:
    li r0, 0x190
    stw r0, 0x24(r31)
    b lbl_8001D2B0
lbl_8001D164:
    li r0, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001D2B0
lbl_8001D170:
    li r0, 0x258
    stw r0, 0x24(r31)
    b lbl_8001D2B0
lbl_8001D17C:
    lha r0, 0x6(r31)
    cmpwi r0, 0x1
    beq lbl_8001D1BC
    bge lbl_8001D198
    cmpwi r0, 0x0
    bge lbl_8001D1A4
    b lbl_8001D1E8
lbl_8001D198:
    cmpwi r0, 0x3
    bge lbl_8001D1E8
    b lbl_8001D1D4
lbl_8001D1A4:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x190
    stw r0, 0x24(r31)
    b lbl_8001D1E8
lbl_8001D1BC:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x1f4
    stw r0, 0x24(r31)
    b lbl_8001D1E8
lbl_8001D1D4:
    lwz r3, 0x2b8(r27)
    lha r0, 0x40(r27)
    subf r0, r3, r0
    mulli r0, r0, 0x258
    stw r0, 0x24(r31)
lbl_8001D1E8:
    lis r3, lbl_80224B58@ha
    addi r4, r3, lbl_80224B58@l
    lwz r3, 0x1618(r4)
    addi r0, r3, 0x1
    stw r0, 0x1618(r4)
    lha r0, 0x40(r27)
    cmpwi r0, 0x7
    bne lbl_8001D210
    li r3, 0x400
    bl fn_8000B0D4
lbl_8001D210:
    lha r0, 0x40(r27)
    cmpwi r0, 0x11
    bne lbl_8001D224
    li r3, 0x800
    bl fn_8000B0D4
lbl_8001D224:
    lha r0, 0x40(r27)
    cmpwi r0, 0x18
    bne lbl_8001D238
    li r3, 0x1000
    bl fn_8000B0D4
lbl_8001D238:
    lha r0, 0x40(r27)
    cmpwi r0, 0xb
    bne lbl_8001D24C
    li r3, 0x2000
    bl fn_8000B0D4
lbl_8001D24C:
    li r3, 0x1
    bl fn_8000B0A8
    cmpwi r3, 0x0
    bne lbl_8001D268
    lwz r0, 0x8(r30)
    ori r0, r0, 0x100
    stw r0, 0x8(r30)
lbl_8001D268:
    li r3, 0x1
    bl fn_8000B0D4
    li r3, 0x2000
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_8001D2B0
    lis r3, 0xf06b
    subi r3, r3, 0x7f9c
    bl get_chr_unlocked_1
    addis r0, r3, 0xf96
    cmplwi r0, 0x8064
    bne lbl_8001D2B0
    li r3, 0x1fc
    bl get_chr_unlocked_2
    cmpwi r3, 0x1fc
    bne lbl_8001D2B0
    lis r3, 0x1
    bl fn_8000B0D4
lbl_8001D2B0:
    bl fn_8000AF18
    cmpwi r3, 0x0
    beq lbl_8001D2E8
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl fn_8000B0A8
    cmpwi r3, 0x0
    bne lbl_8001D2E8
    lwz r4, 0x24(r31)
    lis r3, 0x1
    addi r3, r3, -0x8000
    addi r0, r4, 0x7530
    stw r0, 0x24(r31)
    bl fn_8000B0D4
lbl_8001D2E8:
    lis r4, lbl_80224B58@ha
    lha r3, 0x10(r27)
    addi r6, r4, lbl_80224B58@l
    li r0, 0x1
    lwz r5, 0x1620(r6)
    lwz r4, 0x161c(r6)
    add r3, r5, r3
    stw r3, 0x1620(r6)
    lwz r3, 0x1c(r27)
    add r3, r4, r3
    stw r0, 0x20(r6)
    stw r3, 0x161c(r6)
lbl_8001D318:
    bl fn_8001D4DC
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    b lbl_8001D408
    lis r3, lbl_802231E8@ha
    cmpwi r28, 0x1
    addi r5, r3, lbl_802231E8@l
    li r0, 0x0
    stw r0, 0x24(r5)
    beq lbl_8001D374
    bge lbl_8001D358
    cmpwi r28, 0x0
    bge lbl_8001D364
    b lbl_8001D3A0
lbl_8001D358:
    cmpwi r28, 0x3
    bge lbl_8001D3A0
    b lbl_8001D384
lbl_8001D364:
    lha r0, 0x40(r27)
    mulli r0, r0, 0x12c
    stw r0, 0x24(r5)
    b lbl_8001D3A0
lbl_8001D374:
    lha r0, 0x40(r27)
    mulli r0, r0, 0x12c
    stw r0, 0x24(r5)
    b lbl_8001D3A0
lbl_8001D384:
    lha r4, 0x40(r27)
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    li r0, 0x1
    mulli r4, r4, 0xc8
    stw r0, 0x20(r3)
    stw r4, 0x24(r5)
lbl_8001D3A0:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8001D3DC
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r4, 0x3c(r3)
    rlwinm. r0, r4, 0, 22, 22
    beq lbl_8001D3DC
    rlwinm. r0, r4, 0, 1, 1
    beq lbl_8001D3D4
    lwz r3, 0x40(r3)
    bl fn_8000AB1C
    b lbl_8001D3DC
lbl_8001D3D4:
    lwz r3, 0x40(r3)
    bl fn_8000A8FC
lbl_8001D3DC:
    bl fn_8001D4DC
    lis r3, lbl_80224B58@ha
    li r0, 0x1
    addi r3, r3, lbl_80224B58@l
    stw r0, 0x20(r3)
    b lbl_8001D408
lbl_8001D3F4:
    lis r3, lbl_802231E8@ha
    li r0, 0x0
    addi r3, r3, lbl_802231E8@l
    stw r0, 0x24(r3)
    b lbl_8001D4C8
lbl_8001D408:
    lis r4, lbl_80224B58@ha
    lis r3, 0xf
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x1618(r5)
    addi r0, r3, 0x423f
    cmplw r4, r0
    ble lbl_8001D428
    stw r0, 0x1618(r5)
lbl_8001D428:
    lis r4, lbl_80224B58@ha
    lis r3, 0xf
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x1620(r5)
    addi r0, r3, 0x423f
    cmplw r4, r0
    ble lbl_8001D448
    stw r0, 0x1620(r5)
lbl_8001D448:
    lis r4, lbl_80224B58@ha
    lis r3, 0xf
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x161c(r5)
    addi r0, r3, 0x423f
    cmplw r4, r0
    ble lbl_8001D468
    stw r0, 0x161c(r5)
lbl_8001D468:
    lis r4, lbl_80224B58@ha
    lis r3, 0xf
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x160c(r5)
    addi r0, r3, 0x423f
    cmplw r4, r0
    ble lbl_8001D488
    stw r0, 0x160c(r5)
lbl_8001D488:
    lis r4, lbl_80224B58@ha
    lis r3, 0xf
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x1610(r5)
    addi r0, r3, 0x423f
    cmplw r4, r0
    ble lbl_8001D4A8
    stw r0, 0x1610(r5)
lbl_8001D4A8:
    lis r4, lbl_80224B58@ha
    lis r3, 0xf
    addi r5, r4, lbl_80224B58@l
    lwz r4, 0x1614(r5)
    addi r0, r3, 0x423f
    cmplw r4, r0
    ble lbl_8001D4C8
    stw r0, 0x1614(r5)
lbl_8001D4C8:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8001D4DC() {
    nofralloc
    lis r3, lbl_802231E8@ha
    addi r5, r3, lbl_802231E8@l
    lwz r0, 0x24(r5)
    cmplwi r0, 0x64
    bgelr
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x44(r3)
    cmpwi r0, 0x6
    bnelr
    lis r3, lbl_80224B58@ha
    li r4, 0x64
    addi r3, r3, lbl_80224B58@l
    li r0, 0x1
    stw r4, 0x24(r5)
    stw r0, 0x20(r3)
    blr
}

asm void fn_8001D520() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x5
    bgelr
    cmpwi r0, 0x2
    bgelr
    blr
}

asm void fn_8001D540() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    mr r28, r3
    li r3, 0x0
    bl fn_8001D71C
    lwz r29, 0xa8(r28)
    mr r30, r3
    lwz r4, 0xa4(r28)
    mr r3, r28
    addi r5, r1, 0x14
    bl fn_800241D4
    mr r31, r3
    mr r3, r28
    mr r4, r29
    addi r5, r1, 0x8
    bl fn_800241D4
    cmpwi r31, 0x0
    bne lbl_8001D5CC
    cmpwi r3, 0x0
    bne lbl_8001D5CC
    lfs f0, lbl_802784F0(r2)
    addi r4, r1, 0x14
    mr r5, r4
    addi r3, r30, 0x54
    stfs f0, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSMTXMultVec
    lfs f1, 0x1c(r1)
    b lbl_8001D604
lbl_8001D5CC:
    addi r4, r1, 0x14
    addi r3, r30, 0x54
    mr r5, r4
    bl PSMTXMultVec
    addi r4, r1, 0x8
    addi r3, r30, 0x54
    mr r5, r4
    bl PSMTXMultVec
    lfs f1, 0x1c(r1)
    lfs f0, 0x10(r1)
    fcmpo cr0, f1, f0
    ble lbl_8001D600
    b lbl_8001D604
lbl_8001D600:
    fmr f1, f0
lbl_8001D604:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8001D624() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    clrlwi r4, r4, 24
    bl fn_801D8DF0
    cmplwi r3, 0x0
    bne lbl_8001D654
    mr r3, r31
    bl fn_8001D66C
lbl_8001D654:
    lwz r0, 0x14(r1)
    lwz r3, 0x28(r3)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001D66C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r5, 0x80
    stw r0, 0x14(r1)
    mr r0, r3
    li r3, 0x0
    stw r31, 0xc(r1)
    clrlwi r4, r0, 24
    bl fn_801D7D88
    mr r31, r3
    bl fn_8001D7C8
    lbz r4, lbl_80277AC3(r13)
    mr r5, r3
    mr r3, r31
    bl fn_801D8E70
    lis r4, fn_80064120@ha
    mr r3, r31
    addi r4, r4, fn_80064120@l
    li r5, 0x1e
    bl fn_801D86B8
    lis r3, 0x200
    li r0, 0x8
    addi r4, r3, 0x21
    mr r3, r31
    stw r4, 0x24(r31)
    stw r0, 0x20(r31)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001D6E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8001D71C
    bl HSD_CObjGetInvViewingMtxPtr
    lfs f1, 0x20(r3)
    lfs f2, 0x28(r3)
    bl MATH_atan2
    lwz r0, 0x14(r1)
    neg r3, r3
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001D71C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    bl fn_801D8E20
    cmplwi r3, 0x0
    bne lbl_8001D73C
    bl fn_8001D750
lbl_8001D73C:
    lwz r0, 0x14(r1)
    lwz r3, 0x28(r3)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001D750() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    li r4, 0x0
    stw r0, 0x14(r1)
    li r5, 0x80
    stw r31, 0xc(r1)
    bl fn_801D7D88
    mr r31, r3
    bl fn_8001D7C8
    lbz r4, lbl_80277AC3(r13)
    mr r5, r3
    mr r3, r31
    bl fn_801D8E70
    lis r4, fn_80064120@ha
    mr r3, r31
    addi r4, r4, fn_80064120@l
    li r5, 0x1e
    bl fn_801D86B8
    lis r3, 0x200
    li r0, 0x8
    addi r4, r3, 0x21
    mr r3, r31
    stw r4, 0x24(r31)
    stw r0, 0x20(r31)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001D7C8() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    bl HSD_CObjAlloc
    li r4, 0x0
    mr r31, r3
    bl HSD_CObjSetFlags
    mr r3, r31
    li r4, 0x1
    bl HSD_CObjSetProjectionType
    mr r3, r31
    addi r4, r1, 0x1c
    bl HSD_CObjGetViewportf
    mr r3, r31
    addi r4, r1, 0x8
    bl HSD_CObjGetScissor
    lfs f1, lbl_802784F0(r2)
    mr r3, r31
    lfs f2, lbl_802784F4(r2)
    fmr f3, f1
    lfs f4, lbl_802784F8(r2)
    bl HSD_CObjSetViewportfx4
    mr r3, r31
    li r4, 0x0
    li r5, 0x280
    li r6, 0x0
    li r7, 0x1e0
    bl HSD_CObjSetScissorx4
    lfs f2, lbl_802784F0(r2)
    mr r3, r31
    lfs f1, lbl_802784FC(r2)
    addi r4, r1, 0x10
    lfs f0, lbl_80278500(r2)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    bl HSD_CObjSetEyePosition
    lfs f1, lbl_802784F0(r2)
    mr r3, r31
    lfs f0, lbl_802784FC(r2)
    addi r4, r1, 0x10
    stfs f1, 0x10(r1)
    stfs f0, 0x14(r1)
    stfs f1, 0x18(r1)
    bl HSD_CObjSetInterest
    lfs f1, lbl_802784F0(r2)
    mr r3, r31
    bl HSD_CObjSetRoll
    lfs f1, lbl_80278504(r2)
    mr r3, r31
    bl HSD_CObjSetNear
    lfs f1, lbl_80278508(r2)
    mr r3, r31
    bl HSD_CObjSetFar
    lfs f1, lbl_802784F0(r2)
    mr r3, r31
    lfs f2, lbl_802784F8(r2)
    fmr f3, f1
    lfs f4, lbl_802784F4(r2)
    bl HSD_CObjSetOrtho
    lfs f1, lbl_80278500(r2)
    mr r3, r31
    lfs f2, lbl_8027850C(r2)
    bl HSD_CObjSetPerspective
    lwz r0, 0x44(r1)
    mr r3, r31
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8001D8E4() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    cmpwi r6, 0x0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r4
    li r4, -0x1
    stw r30, 0x38(r1)
    li r30, 0x0
    bge lbl_8001D924
    mr r3, r31
    bl PSMTXIdentity
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x1c(r31)
    b lbl_8001DE74
lbl_8001D924:
    cmplwi r5, 0x0
    beq lbl_8001DAB8
    lwz r8, 0x110(r5)
    beq lbl_8001D988
    cmpwi r6, 0x0
    blt lbl_8001D988
    lwz r3, 0x28(r8)
    cmplwi r3, 0x0
    bne lbl_8001D950
    li r6, -0x1
    b lbl_8001D970
lbl_8001D950:
    lha r3, 0x0(r3)
    extsh. r0, r3
    bgt lbl_8001D964
    li r6, -0x1
    b lbl_8001D970
lbl_8001D964:
    cmpw r6, r3
    blt lbl_8001D970
    li r6, -0x1
lbl_8001D970:
    mulli r0, r6, 0xb4
    lwz r3, 0x3c(r8)
    mr r4, r6
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    addi r9, r3, 0x44
lbl_8001D988:
    cmpwi r4, 0x0
    blt lbl_8001DAB8
    cmplwi r5, 0x0
    beq lbl_8001DAB8
    cmpwi r7, 0x0
    bne lbl_8001DA44
    lwz r3, 0x3c(r8)
    lwz r3, 0xa8(r3)
    lfs f0, 0x4c(r3)
    stfs f0, 0x0(r31)
    lfs f0, 0x44(r3)
    stfs f0, 0x4(r31)
    lfs f0, 0x48(r3)
    stfs f0, 0x8(r31)
    lfs f0, 0xc(r9)
    stfs f0, 0xc(r31)
    lfs f0, 0x5c(r3)
    stfs f0, 0x10(r31)
    lfs f0, 0x54(r3)
    stfs f0, 0x14(r31)
    lfs f0, 0x58(r3)
    stfs f0, 0x18(r31)
    lfs f0, 0x1c(r9)
    stfs f0, 0x1c(r31)
    lfs f0, 0x6c(r3)
    stfs f0, 0x20(r31)
    lfs f0, 0x64(r3)
    stfs f0, 0x24(r31)
    lfs f0, 0x68(r3)
    stfs f0, 0x28(r31)
    lfs f0, 0x2c(r9)
    stfs f0, 0x2c(r31)
    lwz r3, 0x114(r5)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8001DE74
    lfs f0, 0x0(r31)
    lfs f1, lbl_80278510(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x10(r31)
    fmuls f0, f0, f1
    stfs f0, 0x10(r31)
    lfs f0, 0x20(r31)
    fmuls f0, f0, f1
    stfs f0, 0x20(r31)
    b lbl_8001DE74
lbl_8001DA44:
    lfs f0, 0x8(r9)
    stfs f0, 0x0(r31)
    lfs f0, 0x0(r9)
    stfs f0, 0x4(r31)
    lfs f0, 0x4(r9)
    stfs f0, 0x8(r31)
    lfs f0, 0xc(r9)
    stfs f0, 0xc(r31)
    lfs f0, 0x18(r9)
    stfs f0, 0x10(r31)
    lfs f0, 0x10(r9)
    stfs f0, 0x14(r31)
    lfs f0, 0x14(r9)
    stfs f0, 0x18(r31)
    lfs f0, 0x1c(r9)
    stfs f0, 0x1c(r31)
    lfs f0, 0x28(r9)
    stfs f0, 0x20(r31)
    lfs f0, 0x20(r9)
    stfs f0, 0x24(r31)
    lfs f0, 0x24(r9)
    stfs f0, 0x28(r31)
    lfs f0, 0x2c(r9)
    stfs f0, 0x2c(r31)
    lwz r3, 0x114(r5)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8001DAB8
    li r30, 0x1
lbl_8001DAB8:
    cmpwi r7, 0x0
    beq lbl_8001DE74
    lfs f3, 0x10(r31)
    lfs f5, lbl_802784F0(r2)
    fabs f1, f3
    lfs f4, lbl_80278514(r2)
    lfs f0, lbl_80278518(r2)
    stfs f5, 0x14(r1)
    frsp f1, f1
    stfs f4, 0x18(r1)
    fcmpo cr0, f1, f0
    stfs f5, 0x1c(r1)
    ble lbl_8001DC78
    lfs f3, 0x8(r31)
    addi r3, r1, 0x20
    stfs f3, 0x8(r1)
    fmuls f1, f4, f3
    lfs f2, 0x18(r31)
    stfs f2, 0xc(r1)
    fmuls f0, f5, f2
    fmsubs f6, f5, f2, f1
    lfs f2, 0x28(r31)
    fmuls f1, f5, f2
    stfs f2, 0x10(r1)
    fmsubs f0, f4, f2, f0
    stfs f6, 0x28(r1)
    fmsubs f1, f5, f3, f1
    stfs f0, 0x20(r1)
    stfs f1, 0x24(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001DB6C
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001DBB0
lbl_8001DB6C:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001DBB0:
    lfs f6, 0x28(r1)
    addi r3, r1, 0x8
    lfs f5, 0x18(r1)
    lfs f3, 0x14(r1)
    lfs f7, 0x24(r1)
    fmuls f0, f6, f5
    lfs f2, 0x1c(r1)
    lfs f4, 0x20(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x8(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x10(r1)
    stfs f0, 0xc(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001DC30
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001DDFC
lbl_8001DC30:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001DDFC
lbl_8001DC78:
    lfs f2, 0x0(r31)
    fmuls f0, f3, f5
    addi r3, r1, 0x8
    stfs f2, 0x20(r1)
    fmuls f1, f2, f5
    fmsubs f6, f2, f4, f0
    stfs f3, 0x24(r1)
    lfs f2, 0x20(r31)
    fmuls f0, f2, f4
    stfs f2, 0x28(r1)
    fmsubs f1, f2, f5, f1
    stfs f6, 0x10(r1)
    fmsubs f0, f3, f5, f0
    stfs f1, 0xc(r1)
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001DCF4
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001DD38
lbl_8001DCF4:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001DD38:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x20
    lfs f5, 0xc(r1)
    lfs f3, 0x8(r1)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x10(r1)
    lfs f4, 0x14(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x20(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x28(r1)
    stfs f0, 0x24(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001DDB8
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001DDFC
lbl_8001DDB8:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001DDFC:
    lfs f1, 0x20(r1)
    cmpwi r30, 0x0
    lfs f0, 0x14(r1)
    stfs f1, 0x0(r31)
    lfs f1, 0x18(r1)
    stfs f0, 0x4(r31)
    lfs f0, 0x1c(r1)
    lfs f2, 0x8(r1)
    stfs f2, 0x8(r31)
    lfs f2, 0x24(r1)
    stfs f2, 0x10(r31)
    stfs f1, 0x14(r31)
    lfs f1, 0xc(r1)
    stfs f1, 0x18(r31)
    lfs f1, 0x28(r1)
    stfs f1, 0x20(r31)
    stfs f0, 0x24(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0x28(r31)
    beq lbl_8001DE74
    lfs f0, 0x0(r31)
    lfs f1, lbl_80278510(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x10(r31)
    fmuls f0, f0, f1
    stfs f0, 0x10(r31)
    lfs f0, 0x20(r31)
    fmuls f0, f0, f1
    stfs f0, 0x20(r31)
lbl_8001DE74:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8001DE8C() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stmw r20, 0x30(r1)
    mr. r23, r6
    mr r20, r3
    mr r21, r4
    mr r22, r5
    mr r24, r7
    mr r25, r8
    li r30, 0x0
    li r29, -0x1
    li r28, -0x1
    bge lbl_8001DEE4
    cmpwi r24, 0x0
    bge lbl_8001DEE4
    mr r3, r21
    bl PSMTXIdentity
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x1c(r21)
    b lbl_8001E97C
lbl_8001DEE4:
    cmplwi r22, 0x0
    beq lbl_8001E5C0
    lwz r3, 0x50(r20)
    rlwinm. r0, r3, 0, 17, 17
    beq lbl_8001DF20
    li r3, 0x0
    li r4, 0x1
    bl fn_80053484
    mr r0, r3
    li r3, 0x0
    mr r22, r0
    li r4, 0x2
    bl fn_80053484
    mr r31, r3
    b lbl_8001DF48
lbl_8001DF20:
    rlwinm. r0, r3, 0, 18, 18
    beq lbl_8001DF44
    lwz r0, 0x954(r22)
    cmplwi r0, 0x0
    beq lbl_8001DF3C
    mr r31, r0
    b lbl_8001DF48
lbl_8001DF3C:
    lwz r31, 0x40(r22)
    b lbl_8001DF48
lbl_8001DF44:
    lwz r31, 0x40(r22)
lbl_8001DF48:
    lwz r3, 0x670(r20)
    bl HSD_CObjGetFlags
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_8001DF7C
    lwz r3, 0x110(r22)
    lwz r7, 0x110(r31)
    lwz r4, 0x114(r22)
    lwz r6, 0x114(r31)
    lwz r3, 0x124(r3)
    addi r5, r4, 0xc0
    lwz r4, 0x124(r7)
    addi r6, r6, 0xc0
    b lbl_8001DF8C
lbl_8001DF7C:
    lwz r3, 0x110(r22)
    lwz r4, 0x110(r31)
    lwz r5, 0x114(r22)
    lwz r6, 0x114(r31)
lbl_8001DF8C:
    cmplwi r22, 0x0
    beq lbl_8001DFF0
    cmpwi r23, 0x0
    blt lbl_8001DFF0
    lwz r7, 0x28(r3)
    cmplwi r7, 0x0
    bne lbl_8001DFB0
    li r8, -0x1
    b lbl_8001DFD8
lbl_8001DFB0:
    lha r7, 0x0(r7)
    extsh. r0, r7
    bgt lbl_8001DFC4
    li r8, -0x1
    b lbl_8001DFD8
lbl_8001DFC4:
    cmpw r23, r7
    blt lbl_8001DFD4
    li r8, -0x1
    b lbl_8001DFD8
lbl_8001DFD4:
    mr r8, r23
lbl_8001DFD8:
    mulli r0, r8, 0xb4
    lwz r7, 0x3c(r3)
    mr r29, r8
    add r7, r7, r0
    lwz r7, 0xa8(r7)
    addi r27, r7, 0x44
lbl_8001DFF0:
    cmplwi r31, 0x0
    beq lbl_8001E054
    cmpwi r24, 0x0
    blt lbl_8001E054
    lwz r7, 0x28(r4)
    cmplwi r7, 0x0
    bne lbl_8001E014
    li r8, -0x1
    b lbl_8001E03C
lbl_8001E014:
    lha r7, 0x0(r7)
    extsh. r0, r7
    bgt lbl_8001E028
    li r8, -0x1
    b lbl_8001E03C
lbl_8001E028:
    cmpw r24, r7
    blt lbl_8001E038
    li r8, -0x1
    b lbl_8001E03C
lbl_8001E038:
    mr r8, r24
lbl_8001E03C:
    mulli r0, r8, 0xb4
    lwz r7, 0x3c(r4)
    mr r28, r8
    add r7, r7, r0
    lwz r7, 0xa8(r7)
    addi r26, r7, 0x44
lbl_8001E054:
    cmpwi r29, 0x0
    blt lbl_8001E34C
    cmpwi r28, 0x0
    blt lbl_8001E34C
    lfs f2, 0xc(r26)
    addi r3, r1, 0x20
    lfs f0, 0xc(r27)
    lfs f1, lbl_80278520(r2)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0xc(r21)
    lfs f2, 0x1c(r26)
    lfs f0, 0x1c(r27)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x1c(r21)
    lfs f2, 0x2c(r26)
    lfs f0, 0x2c(r27)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x2c(r21)
    lfs f1, 0xc(r26)
    lfs f0, 0xc(r27)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x1c(r26)
    lfs f0, 0x1c(r27)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x2c(r26)
    lfs f0, 0x2c(r27)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001E118
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001E15C
lbl_8001E118:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001E15C:
    lfs f4, lbl_802784F0(r2)
    addi r3, r1, 0x8
    lfs f3, lbl_80278514(r2)
    lfs f6, 0x28(r1)
    lfs f5, 0x20(r1)
    lfs f7, 0x24(r1)
    fmuls f0, f6, f3
    fmuls f2, f5, f4
    stfs f4, 0x14(r1)
    fmuls f1, f7, f4
    fmsubs f0, f7, f4, f0
    stfs f3, 0x18(r1)
    fmsubs f2, f6, f4, f2
    fmsubs f1, f5, f3, f1
    stfs f4, 0x1c(r1)
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001E1E4
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001E228
lbl_8001E1E4:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001E228:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x20
    lfs f5, 0xc(r1)
    lfs f3, 0x8(r1)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x10(r1)
    lfs f4, 0x14(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x20(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x28(r1)
    stfs f0, 0x24(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001E2A8
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001E2EC
lbl_8001E2A8:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001E2EC:
    lfs f1, 0x20(r1)
    lfs f0, 0x14(r1)
    stfs f1, 0x0(r21)
    lfs f1, 0x18(r1)
    stfs f0, 0x4(r21)
    lfs f0, 0x1c(r1)
    lfs f2, 0x8(r1)
    stfs f2, 0x8(r21)
    lfs f2, 0x24(r1)
    stfs f2, 0x10(r21)
    stfs f1, 0x14(r21)
    lfs f1, 0xc(r1)
    stfs f1, 0x18(r21)
    lfs f1, 0x28(r1)
    stfs f1, 0x20(r21)
    stfs f0, 0x24(r21)
    lfs f0, 0x10(r1)
    stfs f0, 0x28(r21)
    lwz r0, 0x50(r20)
    rlwinm. r0, r0, 0, 4, 4
    beq lbl_8001E97C
    lfs f0, lbl_802784F0(r2)
    stfs f0, 0x1c(r21)
    b lbl_8001E97C
lbl_8001E34C:
    cmpwi r29, 0x0
    blt lbl_8001E48C
    cmplwi r22, 0x0
    beq lbl_8001E5C0
    cmpwi r25, 0x0
    bne lbl_8001E418
    lwz r3, 0x3c(r3)
    lwz r3, 0xa8(r3)
    lfs f0, 0x4c(r3)
    stfs f0, 0x0(r21)
    lfs f0, 0x44(r3)
    stfs f0, 0x4(r21)
    lfs f0, 0x48(r3)
    stfs f0, 0x8(r21)
    lfs f0, 0xc(r27)
    stfs f0, 0xc(r21)
    lfs f0, 0x5c(r3)
    stfs f0, 0x10(r21)
    lfs f0, 0x54(r3)
    stfs f0, 0x14(r21)
    lfs f0, 0x58(r3)
    stfs f0, 0x18(r21)
    lfs f0, 0x1c(r27)
    stfs f0, 0x1c(r21)
    lfs f0, 0x6c(r3)
    stfs f0, 0x20(r21)
    lfs f0, 0x64(r3)
    stfs f0, 0x24(r21)
    lfs f0, 0x68(r3)
    stfs f0, 0x28(r21)
    lfs f0, 0x2c(r27)
    stfs f0, 0x2c(r21)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8001E400
    lfs f0, 0x0(r21)
    lfs f1, lbl_80278510(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r21)
    lfs f0, 0x10(r21)
    fmuls f0, f0, f1
    stfs f0, 0x10(r21)
    lfs f0, 0x20(r21)
    fmuls f0, f0, f1
    stfs f0, 0x20(r21)
lbl_8001E400:
    lwz r0, 0x50(r20)
    rlwinm. r0, r0, 0, 4, 4
    beq lbl_8001E97C
    lfs f0, lbl_802784F0(r2)
    stfs f0, 0x1c(r21)
    b lbl_8001E97C
lbl_8001E418:
    lfs f0, 0x8(r27)
    stfs f0, 0x0(r21)
    lfs f0, 0x0(r27)
    stfs f0, 0x4(r21)
    lfs f0, 0x4(r27)
    stfs f0, 0x8(r21)
    lfs f0, 0xc(r27)
    stfs f0, 0xc(r21)
    lfs f0, 0x18(r27)
    stfs f0, 0x10(r21)
    lfs f0, 0x10(r27)
    stfs f0, 0x14(r21)
    lfs f0, 0x14(r27)
    stfs f0, 0x18(r21)
    lfs f0, 0x1c(r27)
    stfs f0, 0x1c(r21)
    lfs f0, 0x28(r27)
    stfs f0, 0x20(r21)
    lfs f0, 0x20(r27)
    stfs f0, 0x24(r21)
    lfs f0, 0x24(r27)
    stfs f0, 0x28(r21)
    lfs f0, 0x2c(r27)
    stfs f0, 0x2c(r21)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8001E5C0
    li r30, 0x1
    b lbl_8001E5C0
lbl_8001E48C:
    cmplwi r31, 0x0
    beq lbl_8001E5C0
    cmpwi r25, 0x0
    bne lbl_8001E550
    lwz r3, 0x3c(r4)
    lwz r3, 0xa8(r3)
    lfs f0, 0x4c(r3)
    stfs f0, 0x0(r21)
    lfs f0, 0x44(r3)
    stfs f0, 0x4(r21)
    lfs f0, 0x48(r3)
    stfs f0, 0x8(r21)
    lfs f0, 0xc(r26)
    stfs f0, 0xc(r21)
    lfs f0, 0x5c(r3)
    stfs f0, 0x10(r21)
    lfs f0, 0x54(r3)
    stfs f0, 0x14(r21)
    lfs f0, 0x58(r3)
    stfs f0, 0x18(r21)
    lfs f0, 0x1c(r26)
    stfs f0, 0x1c(r21)
    lfs f0, 0x6c(r3)
    stfs f0, 0x20(r21)
    lfs f0, 0x64(r3)
    stfs f0, 0x24(r21)
    lfs f0, 0x68(r3)
    stfs f0, 0x28(r21)
    lfs f0, 0x2c(r26)
    stfs f0, 0x2c(r21)
    lwz r0, 0x0(r6)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8001E538
    lfs f0, 0x0(r21)
    lfs f1, lbl_80278510(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r21)
    lfs f0, 0x10(r21)
    fmuls f0, f0, f1
    stfs f0, 0x10(r21)
    lfs f0, 0x20(r21)
    fmuls f0, f0, f1
    stfs f0, 0x20(r21)
lbl_8001E538:
    lwz r0, 0x50(r20)
    rlwinm. r0, r0, 0, 4, 4
    beq lbl_8001E97C
    lfs f0, lbl_802784F0(r2)
    stfs f0, 0x1c(r21)
    b lbl_8001E97C
lbl_8001E550:
    lfs f0, 0x8(r26)
    stfs f0, 0x0(r21)
    lfs f0, 0x0(r26)
    stfs f0, 0x4(r21)
    lfs f0, 0x4(r26)
    stfs f0, 0x8(r21)
    lfs f0, 0xc(r26)
    stfs f0, 0xc(r21)
    lfs f0, 0x18(r26)
    stfs f0, 0x10(r21)
    lfs f0, 0x10(r26)
    stfs f0, 0x14(r21)
    lfs f0, 0x14(r26)
    stfs f0, 0x18(r21)
    lfs f0, 0x1c(r26)
    stfs f0, 0x1c(r21)
    lfs f0, 0x28(r26)
    stfs f0, 0x20(r21)
    lfs f0, 0x20(r26)
    stfs f0, 0x24(r21)
    lfs f0, 0x24(r26)
    stfs f0, 0x28(r21)
    lfs f0, 0x2c(r26)
    stfs f0, 0x2c(r21)
    lwz r0, 0x0(r6)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8001E5C0
    li r30, 0x1
lbl_8001E5C0:
    cmpwi r25, 0x0
    beq lbl_8001E97C
    lfs f3, 0x10(r21)
    lfs f5, lbl_802784F0(r2)
    fabs f1, f3
    lfs f4, lbl_80278514(r2)
    lfs f0, lbl_80278518(r2)
    stfs f5, 0x14(r1)
    frsp f1, f1
    stfs f4, 0x18(r1)
    fcmpo cr0, f1, f0
    stfs f5, 0x1c(r1)
    ble lbl_8001E780
    lfs f3, 0x8(r21)
    addi r3, r1, 0x20
    stfs f3, 0x8(r1)
    fmuls f1, f4, f3
    lfs f2, 0x18(r21)
    stfs f2, 0xc(r1)
    fmuls f0, f5, f2
    fmsubs f6, f5, f2, f1
    lfs f2, 0x28(r21)
    fmuls f1, f5, f2
    stfs f2, 0x10(r1)
    fmsubs f0, f4, f2, f0
    stfs f6, 0x28(r1)
    fmsubs f1, f5, f3, f1
    stfs f0, 0x20(r1)
    stfs f1, 0x24(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001E674
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001E6B8
lbl_8001E674:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001E6B8:
    lfs f6, 0x28(r1)
    addi r3, r1, 0x8
    lfs f5, 0x18(r1)
    lfs f3, 0x14(r1)
    lfs f7, 0x24(r1)
    fmuls f0, f6, f5
    lfs f2, 0x1c(r1)
    lfs f4, 0x20(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x8(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x10(r1)
    stfs f0, 0xc(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001E738
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001E904
lbl_8001E738:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001E904
lbl_8001E780:
    lfs f2, 0x0(r21)
    fmuls f0, f3, f5
    addi r3, r1, 0x8
    stfs f2, 0x20(r1)
    fmuls f1, f2, f5
    fmsubs f6, f2, f4, f0
    stfs f3, 0x24(r1)
    lfs f2, 0x20(r21)
    fmuls f0, f2, f4
    stfs f2, 0x28(r1)
    fmsubs f1, f2, f5, f1
    stfs f6, 0x10(r1)
    fmsubs f0, f3, f5, f0
    stfs f1, 0xc(r1)
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001E7FC
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001E840
lbl_8001E7FC:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001E840:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x20
    lfs f5, 0xc(r1)
    lfs f3, 0x8(r1)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x10(r1)
    lfs f4, 0x14(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x20(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x28(r1)
    stfs f0, 0x24(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001E8C0
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001E904
lbl_8001E8C0:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001E904:
    lfs f1, 0x20(r1)
    cmpwi r30, 0x0
    lfs f0, 0x14(r1)
    stfs f1, 0x0(r21)
    lfs f1, 0x18(r1)
    stfs f0, 0x4(r21)
    lfs f0, 0x1c(r1)
    lfs f2, 0x8(r1)
    stfs f2, 0x8(r21)
    lfs f2, 0x24(r1)
    stfs f2, 0x10(r21)
    stfs f1, 0x14(r21)
    lfs f1, 0xc(r1)
    stfs f1, 0x18(r21)
    lfs f1, 0x28(r1)
    stfs f1, 0x20(r21)
    stfs f0, 0x24(r21)
    lfs f0, 0x10(r1)
    stfs f0, 0x28(r21)
    beq lbl_8001E97C
    lfs f0, 0x0(r21)
    lfs f1, lbl_80278510(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r21)
    lfs f0, 0x10(r21)
    fmuls f0, f0, f1
    stfs f0, 0x10(r21)
    lfs f0, 0x20(r21)
    fmuls f0, f0, f1
    stfs f0, 0x20(r21)
lbl_8001E97C:
    lmw r20, 0x30(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8001E990() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8022342C@ha
    cmpwi r4, 0x0
    stw r0, 0x14(r1)
    addi r5, r5, lbl_8022342C@l
    li r0, 0x2
    stw r0, 0x60(r5)
    bge lbl_8001EA20
    cmpwi r3, 0x320
    stw r0, 0x64(r5)
    blt lbl_8001E9C4
    li r3, 0x320
lbl_8001E9C4:
    lis r4, 0x2aab
    lis r0, 0x4330
    subi r4, r4, 0x5555
    lis r5, lbl_8022342C@ha
    mulhw r3, r4, r3
    stw r0, 0x8(r1)
    lfd f1, lbl_80278530(r2)
    addi r4, r5, lbl_8022342C@l
    lfs f0, lbl_802784F0(r2)
    lfd f2, lbl_80278528(r2)
    srawi r0, r3, 3
    stfs f0, 0xae0(r4)
    srwi r3, r0, 31
    add r0, r0, r3
    stfs f0, 0xae8(r4)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0xae4(r4)
    b lbl_8001EA74
lbl_8001EA20:
    lis r4, 0x5555
    lfs f0, lbl_802784F0(r2)
    addi r4, r4, 0x5556
    lis r0, 0x4330
    mulhw r3, r4, r3
    li r4, 0x1
    stw r0, 0x8(r1)
    lfd f1, lbl_80278530(r2)
    lfd f2, lbl_80278528(r2)
    stw r4, 0x64(r5)
    srwi r0, r3, 31
    stfs f0, 0xae4(r5)
    add r0, r3, r0
    xoris r0, r0, 0x8000
    stfs f0, 0xae8(r5)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0xae0(r5)
lbl_8001EA74:
    li r3, 0x400
    bl TskSendMsg
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001EA8C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    mr. r29, r3
    lis r3, lbl_801FE2A0@ha
    addi r30, r3, lbl_801FE2A0@l
    beq lbl_8001EC70
    lwz r4, 0x0(r29)
    addi r3, r30, 0xc
    lwz r5, 0x4(r29)
    lwz r6, 0x8(r29)
    lwz r7, 0x10(r29)
    lwz r8, 0x14(r29)
    lwz r9, 0x1c(r29)
    lwz r10, 0x20(r29)
    crclr 6
    bl GLIB_DPrintf
    li r3, 0x0
    bl fn_8001D6E8
    xoris r4, r3, 0x8000
    lis r5, 0x4330
    lwz r0, 0xd4(r29)
    addi r3, r30, 0x3c
    stw r4, 0xc(r1)
    xoris r0, r0, 0x8000
    lfd f5, lbl_80278530(r2)
    stw r5, 0x8(r1)
    lfs f3, lbl_80278538(r2)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f0, f5
    lwz r4, 0x50(r29)
    stw r5, 0x10(r1)
    lfs f1, 0x58(r29)
    lfd f0, 0x10(r1)
    fmuls f4, f3, f2
    lfs f2, 0x54(r29)
    fsubs f0, f0, f5
    fmuls f3, f3, f0
    crset 6
    bl GLIB_DPrintf
    lfs f1, 0xe4(r29)
    addi r3, r30, 0x70
    lfs f2, 0xe8(r29)
    lfs f3, 0xec(r29)
    crset 6
    bl GLIB_DPrintf
    lfs f1, 0xf0(r29)
    addi r3, r30, 0x88
    lfs f2, 0xf4(r29)
    lfs f3, 0xf8(r29)
    crset 6
    bl GLIB_DPrintf
    li r3, 0x0
    bl fn_8001D71C
    mr r29, r3
    bl HSD_CObjGetFov
    fmr f31, f1
    addi r3, r30, 0xa0
    crclr 6
    bl GLIB_DPrintf
    mr r3, r29
    bl HSD_CObjGetViewingMtxPtr
    mr r31, r3
    addi r3, r30, 0xac
    lfs f1, 0x0(r31)
    lfs f2, 0x4(r31)
    lfs f3, 0x8(r31)
    lfs f4, 0xc(r31)
    crset 6
    bl GLIB_DPrintf
    lfs f1, 0x10(r31)
    addi r3, r30, 0xac
    lfs f2, 0x14(r31)
    lfs f3, 0x18(r31)
    lfs f4, 0x1c(r31)
    crset 6
    bl GLIB_DPrintf
    lfs f1, 0x20(r31)
    addi r3, r30, 0xac
    lfs f2, 0x24(r31)
    lfs f3, 0x28(r31)
    lfs f4, 0x2c(r31)
    crset 6
    bl GLIB_DPrintf
    addi r3, r30, 0xc8
    crclr 6
    bl GLIB_DPrintf
    mr r3, r29
    bl HSD_CObjGetInvViewingMtxPtr
    mr r31, r3
    addi r3, r30, 0xac
    lfs f1, 0x0(r31)
    lfs f2, 0x4(r31)
    lfs f3, 0x8(r31)
    lfs f4, 0xc(r31)
    crset 6
    bl GLIB_DPrintf
    lfs f1, 0x10(r31)
    addi r3, r30, 0xac
    lfs f2, 0x14(r31)
    lfs f3, 0x18(r31)
    lfs f4, 0x1c(r31)
    crset 6
    bl GLIB_DPrintf
    lfs f1, 0x20(r31)
    addi r3, r30, 0xac
    lfs f2, 0x24(r31)
    lfs f3, 0x28(r31)
    lfs f4, 0x2c(r31)
    crset 6
    bl GLIB_DPrintf
    fmr f1, f31
    addi r3, r30, 0xd8
    crset 6
    bl GLIB_DPrintf
lbl_8001EC70:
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

asm void fn_8001EC94() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    mr r30, r3
    lwz r3, 0x0(r3)
    lfs f31, 0x54(r30)
    mr r31, r4
    rlwinm. r0, r3, 0, 8, 8
    beq lbl_8001ECD8
    rlwinm r0, r3, 0, 9, 7
    lfs f31, lbl_8027853C(r2)
    stw r0, 0x0(r30)
lbl_8001ECD8:
    lwz r3, 0x0(r30)
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_8001ECF0
    rlwinm r0, r3, 0, 8, 6
    lfs f31, lbl_80278540(r2)
    stw r0, 0x0(r30)
lbl_8001ECF0:
    lwz r3, 0x0(r30)
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_8001ED00
    lfs f31, lbl_80278514(r2)
lbl_8001ED00:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8001ED18
    lwz r0, 0x0(r30)
    lfs f31, lbl_80278514(r2)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x0(r30)
lbl_8001ED18:
    li r3, 0x0
    li r4, 0x1
    bl fn_80053484
    mr r29, r3
    li r3, 0x0
    li r4, 0x2
    bl fn_80053484
    cmplwi r29, 0x0
    beq lbl_8001ED4C
    lwz r0, 0x14c(r29)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8001ED4C
    lfs f31, lbl_80278544(r2)
lbl_8001ED4C:
    cmplwi r3, 0x0
    beq lbl_8001ED64
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8001ED64
    lfs f31, lbl_80278544(r2)
lbl_8001ED64:
    mr r3, r31
    bl HSD_CObjGetFlags
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_8001ED78
    lfs f31, lbl_80278514(r2)
lbl_8001ED78:
    lwz r3, 0x0(r30)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8001EDA8
    fmr f1, f31
    lwz r7, 0x40(r30)
    lwz r8, 0xd4(r30)
    mr r3, r31
    mr r6, r30
    addi r4, r30, 0xe4
    addi r5, r30, 0xf0
    bl fn_8001F834
    b lbl_8001EDF4
lbl_8001EDA8:
    rlwinm. r0, r3, 0, 6, 6
    beq lbl_8001EDD4
    fmr f1, f31
    lwz r7, 0x40(r30)
    lwz r8, 0xd4(r30)
    mr r3, r31
    mr r6, r30
    addi r4, r30, 0xe4
    addi r5, r30, 0xf0
    bl fn_8001F280
    b lbl_8001EDF4
lbl_8001EDD4:
    fmr f1, f31
    lwz r7, 0x40(r30)
    lwz r8, 0xd4(r30)
    mr r3, r31
    mr r6, r30
    addi r4, r30, 0xe4
    addi r5, r30, 0xf0
    bl fn_8001FA8C
lbl_8001EDF4:
    mr r3, r31
    bl HSD_CObjMtxIsDirty
    mr r3, r31
    bl HSD_CObjSetupViewingMtx
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8001EED4
    lwz r3, 0x0(r30)
    rlwinm. r0, r3, 0, 2, 2
    beq lbl_8001EED4
    lwz r5, 0x2bc(r30)
    lwz r0, 0x2c0(r30)
    cmpw r5, r0
    ble lbl_8001EECC
    lwz r4, 0x29c(r30)
    subf r5, r0, r5
    lwz r0, 0x2ac(r30)
    mr r3, r31
    subf r0, r4, r0
    divw r0, r0, r5
    add r0, r4, r0
    stw r0, 0x29c(r30)
    lwz r4, 0x2a0(r30)
    lwz r0, 0x2b0(r30)
    subf r0, r4, r0
    divw r0, r0, r5
    add r0, r4, r0
    stw r0, 0x2a0(r30)
    lwz r4, 0x2a4(r30)
    lwz r0, 0x2b4(r30)
    subf r0, r4, r0
    divw r0, r0, r5
    add r0, r4, r0
    stw r0, 0x2a4(r30)
    lwz r4, 0x2a8(r30)
    lwz r0, 0x2b8(r30)
    subf r0, r4, r0
    divw r0, r0, r5
    add r0, r4, r0
    stw r0, 0x2a8(r30)
    lwz r0, 0x29c(r30)
    lwz r5, 0x2a0(r30)
    lwz r6, 0x2a4(r30)
    clrlwi r4, r0, 16
    lwz r0, 0x2a8(r30)
    clrlwi r5, r5, 16
    clrlwi r6, r6, 16
    clrlwi r7, r0, 16
    bl HSD_CObjSetScissorx4
    lwz r3, 0x2c0(r30)
    addi r0, r3, 0x1
    stw r0, 0x2c0(r30)
    b lbl_8001EED4
lbl_8001EECC:
    rlwinm r0, r3, 0, 3, 1
    stw r0, 0x0(r30)
lbl_8001EED4:
    lfs f1, 0x60(r31)
    mr r3, r31
    lfs f0, 0x2c4(r30)
    fadds f0, f1, f0
    stfs f0, 0x60(r31)
    lfs f1, 0x70(r31)
    lfs f0, 0x2c8(r30)
    fadds f0, f1, f0
    stfs f0, 0x70(r31)
    lfs f1, 0x80(r31)
    lfs f0, 0x2cc(r30)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    bl HSD_CObjGetFlags
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_8001F25C
    lwz r0, 0x28(r30)
    cmpwi r0, 0xa
    bne lbl_8001F048
    lfs f1, 0x24c(r30)
    lfs f0, 0x264(r30)
    lfs f2, lbl_80278548(r2)
    fadds f0, f1, f0
    stfs f0, 0x24c(r30)
    lfs f1, 0x250(r30)
    lfs f0, 0x268(r30)
    fadds f0, f1, f0
    stfs f0, 0x250(r30)
    lfs f1, 0x254(r30)
    lfs f0, 0x26c(r30)
    fadds f0, f1, f0
    stfs f0, 0x254(r30)
    lfs f0, 0x24c(r30)
    lwz r4, lbl_8027703C(r13)
    fmuls f0, f2, f0
    lfs f1, 0x258(r30)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x114(r30)
    lfs f0, 0x250(r30)
    lwz r4, lbl_8027703C(r13)
    fmuls f0, f2, f0
    lfs f1, 0x25c(r30)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x118(r30)
    lfs f0, 0x254(r30)
    lwz r4, lbl_8027703C(r13)
    fmuls f0, f2, f0
    lfs f1, 0x260(r30)
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r30)
    lfs f1, 0x258(r30)
    lfs f0, 0x270(r30)
    fmuls f0, f1, f0
    stfs f0, 0x258(r30)
    lfs f1, 0x25c(r30)
    lfs f0, 0x274(r30)
    fmuls f0, f1, f0
    stfs f0, 0x25c(r30)
    lfs f1, 0x260(r30)
    lfs f0, 0x278(r30)
    fmuls f0, f1, f0
    stfs f0, 0x260(r30)
    lfs f1, 0x60(r31)
    lfs f0, 0x114(r30)
    fadds f0, f1, f0
    stfs f0, 0x60(r31)
    lfs f1, 0x70(r31)
    lfs f0, 0x118(r30)
    fadds f0, f1, f0
    stfs f0, 0x70(r31)
    lfs f1, 0x80(r31)
    lfs f0, 0x11c(r30)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    b lbl_8001F25C
lbl_8001F048:
    cmpwi r0, 0xb
    bne lbl_8001F1E8
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8001F25C
    lfs f1, 0x24c(r30)
    lfs f0, 0x264(r30)
    lfs f2, lbl_80278548(r2)
    fadds f0, f1, f0
    stfs f0, 0x24c(r30)
    lfs f1, 0x250(r30)
    lfs f0, 0x268(r30)
    fadds f0, f1, f0
    stfs f0, 0x250(r30)
    lfs f1, 0x254(r30)
    lfs f0, 0x26c(r30)
    fadds f0, f1, f0
    stfs f0, 0x254(r30)
    lfs f1, 0x27c(r30)
    lfs f0, 0x284(r30)
    fadds f0, f1, f0
    stfs f0, 0x27c(r30)
    lfs f0, 0x24c(r30)
    lwz r4, lbl_8027703C(r13)
    fmuls f0, f2, f0
    lfs f1, 0x258(r30)
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x114(r30)
    lfs f0, 0x250(r30)
    lwz r4, lbl_8027703C(r13)
    fmuls f0, f2, f0
    lfs f1, 0x25c(r30)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x118(r30)
    lfs f0, 0x254(r30)
    lwz r4, lbl_8027703C(r13)
    fmuls f0, f2, f0
    lfs f1, 0x260(r30)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r30)
    lfs f0, 0x27c(r30)
    lwz r4, lbl_8027703C(r13)
    fmuls f0, f2, f0
    lfs f1, 0x280(r30)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r0, 0x40(r30)
    lfs f1, 0x258(r30)
    lfs f0, 0x270(r30)
    fmuls f0, f1, f0
    stfs f0, 0x258(r30)
    lfs f1, 0x25c(r30)
    lfs f0, 0x274(r30)
    fmuls f0, f1, f0
    stfs f0, 0x25c(r30)
    lfs f1, 0x260(r30)
    lfs f0, 0x278(r30)
    fmuls f0, f1, f0
    stfs f0, 0x260(r30)
    lfs f1, 0x280(r30)
    lfs f0, 0x288(r30)
    fmuls f0, f1, f0
    stfs f0, 0x280(r30)
    lfs f1, 0x60(r31)
    lfs f0, 0x114(r30)
    fadds f0, f1, f0
    stfs f0, 0x60(r31)
    lfs f1, 0x70(r31)
    lfs f0, 0x118(r30)
    fadds f0, f1, f0
    stfs f0, 0x70(r31)
    lfs f1, 0x80(r31)
    lfs f0, 0x11c(r30)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    b lbl_8001F25C
lbl_8001F1E8:
    lwz r3, 0x2c(r30)
    cmpwi r3, 0x0
    bne lbl_8001F254
    stw r0, 0x2c(r30)
    lfs f1, lbl_8027854C(r2)
    lfs f0, 0x114(r30)
    fmuls f0, f0, f1
    stfs f0, 0x114(r30)
    lfs f0, 0x118(r30)
    fmuls f0, f0, f1
    stfs f0, 0x118(r30)
    lfs f0, 0x11c(r30)
    fmuls f0, f0, f1
    stfs f0, 0x11c(r30)
    lfs f1, 0x60(r31)
    lfs f0, 0x114(r30)
    fadds f0, f1, f0
    stfs f0, 0x60(r31)
    lfs f1, 0x70(r31)
    lfs f0, 0x118(r30)
    fadds f0, f1, f0
    stfs f0, 0x70(r31)
    lfs f1, 0x80(r31)
    lfs f0, 0x11c(r30)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    b lbl_8001F25C
lbl_8001F254:
    subi r0, r3, 0x1
    stw r0, 0x2c(r30)
lbl_8001F25C:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8001F280() {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stmw r26, 0xc8(r1)
    fmr f30, f1
    mr r27, r4
    mr r29, r3
    mr r26, r5
    mr r30, r7
    mr r31, r8
    addi r4, r1, 0x2c
    bl HSD_CObjGetInterest
    lfs f0, 0x0(r26)
    addi r3, r1, 0x8
    lfs f2, 0x2c(r1)
    lfs f1, 0x30(r1)
    fsubs f0, f0, f2
    lfs f5, 0x34(r1)
    stfs f0, 0x14(r1)
    fmuls f3, f0, f30
    lfs f0, 0x4(r26)
    fadds f2, f2, f3
    fsubs f0, f0, f1
    stfs f0, 0x18(r1)
    fmuls f0, f0, f30
    lfs f4, 0x8(r26)
    fadds f1, f1, f0
    fsubs f4, f4, f5
    stfs f3, 0x14(r1)
    stfs f0, 0x18(r1)
    fmuls f3, f4, f30
    stfs f4, 0x1c(r1)
    fadds f0, f5, f3
    stfs f3, 0x1c(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    lwz r5, 0x28(r29)
    lwz r4, 0x24(r29)
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001F39C
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001F3E0
lbl_8001F39C:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001F3E0:
    mr r3, r29
    addi r4, r1, 0x20
    bl HSD_CObjGetEyePosition
    mr r3, r27
    addi r4, r1, 0x2c
    bl PSVECDistance
    lfs f2, 0x0(r27)
    fmr f31, f1
    lfs f0, 0x2c(r1)
    addi r3, r1, 0x14
    lfs f1, 0x30(r1)
    fsubs f2, f2, f0
    lfs f0, 0x34(r1)
    stfs f2, 0x14(r1)
    lfs f2, 0x4(r27)
    fsubs f1, f2, f1
    stfs f1, 0x18(r1)
    lfs f1, 0x8(r27)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001F470
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001F4B4
lbl_8001F470:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001F4B4:
    addi r3, r1, 0x14
    bl fn_80042254
    mr r26, r3
    addi r3, r1, 0x14
    bl fn_800421C4
    mr r27, r3
    addi r3, r1, 0x8
    bl fn_80042254
    mr r28, r3
    addi r3, r1, 0x8
    bl fn_800421C4
    subf r0, r28, r26
    lis r6, 0x4330
    slwi r0, r0, 16
    subf r4, r3, r27
    srawi r5, r0, 16
    xoris r0, r3, 0x8000
    slwi r3, r4, 16
    lfs f1, lbl_802784F0(r2)
    srawi r4, r3, 16
    xoris r3, r5, 0x8000
    xoris r5, r28, 0x8000
    stw r3, 0x9c(r1)
    xoris r4, r4, 0x8000
    lfs f0, lbl_80278510(r2)
    stw r6, 0x98(r1)
    addi r3, r1, 0x68
    lfd f5, lbl_80278530(r2)
    lfd f2, 0x98(r1)
    stw r5, 0xa4(r1)
    fsubs f4, f2, f5
    stw r6, 0xa0(r1)
    lfd f2, 0xa0(r1)
    stw r4, 0xb4(r1)
    fsubs f3, f2, f5
    stw r6, 0xb0(r1)
    lfd f2, 0xb0(r1)
    fmadds f4, f4, f30, f3
    stw r0, 0xbc(r1)
    fsubs f3, f2, f5
    stw r6, 0xb8(r1)
    fctiwz f4, f4
    lfd f2, 0xb8(r1)
    stfd f4, 0xa8(r1)
    fsubs f2, f2, f5
    stfs f1, 0x14(r1)
    lwz r26, 0xac(r1)
    fmadds f2, f3, f30, f2
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    fctiwz f0, f2
    stfd f0, 0xc0(r1)
    lwz r27, 0xc4(r1)
    bl PSMTXIdentity
    addi r0, r27, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x38
    addi r0, r5, 0x1000
    li r4, 0x78
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x68
    addi r3, r1, 0x38
    mr r5, r4
    bl PSMTXConcat
    neg r3, r26
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, 0x2
    li r4, 0x79
    srawi r5, r0, 2
    addi r3, r1, 0x38
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x68
    addi r3, r1, 0x38
    mr r5, r4
    bl PSMTXConcat
    addi r4, r1, 0x14
    addi r3, r1, 0x68
    mr r5, r4
    bl PSMTXMultVec
    addi r3, r1, 0x14
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8001F65C
    lfs f0, lbl_80278514(r2)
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
    b lbl_8001F6A0
lbl_8001F65C:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8001F6A0:
    lwz r3, 0x24(r29)
    lwz r4, 0x28(r29)
    addi r3, r3, 0xc
    addi r4, r4, 0xc
    bl PSVECDistance
    lwz r3, 0x24(r29)
    fsubs f31, f31, f1
    lwz r4, 0x28(r29)
    addi r3, r3, 0xc
    addi r4, r4, 0xc
    bl PSVECDistance
    fmadds f3, f31, f30, f1
    lfs f2, 0x14(r1)
    lfs f1, 0x18(r1)
    lis r3, lbl_80222FB0@ha
    lfs f0, 0x1c(r1)
    fmuls f5, f2, f3
    fmuls f4, f1, f3
    lfs f2, 0x2c(r1)
    fmuls f3, f0, f3
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    lha r0, lbl_80222FB0@l(r3)
    fadds f2, f5, f2
    stfs f5, 0x20(r1)
    fadds f1, f4, f1
    cmpwi r0, 0x0
    stfs f4, 0x24(r1)
    fadds f0, f3, f0
    stfs f3, 0x28(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bne lbl_8001F73C
    lfd f0, lbl_80278528(r2)
    fcmpo cr0, f1, f0
    bge lbl_8001F73C
    lfs f0, lbl_80278504(r2)
    stfs f0, 0x24(r1)
lbl_8001F73C:
    lfs f1, 0x20(r1)
    lfs f0, 0x2c(r1)
    fcmpu cr0, f1, f0
    bne lbl_8001F77C
    lfs f2, 0x24(r1)
    lfs f0, 0x30(r1)
    fcmpu cr0, f2, f0
    bne lbl_8001F77C
    lfs f1, 0x28(r1)
    lfs f0, 0x34(r1)
    fcmpu cr0, f1, f0
    bne lbl_8001F77C
    lfd f0, lbl_80278550(r2)
    fadd f0, f2, f0
    frsp f0, f0
    stfs f0, 0x24(r1)
lbl_8001F77C:
    mr r3, r29
    addi r4, r1, 0x20
    bl HSD_CObjSetEyePosition
    mr r3, r29
    addi r4, r1, 0x2c
    bl HSD_CObjSetInterest
    mr r3, r29
    bl HSD_CObjGetRoll
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0xc4(r1)
    mr r3, r29
    lfd f2, lbl_80278530(r2)
    stw r0, 0xc0(r1)
    lfs f3, lbl_80278558(r2)
    lfd f0, 0xc0(r1)
    fsubs f0, f0, f2
    fmsubs f0, f3, f0, f1
    fmadds f1, f30, f0, f1
    bl HSD_CObjSetRoll
    mr r3, r29
    bl HSD_CObjGetFov
    srwi r3, r31, 31
    lis r0, 0x4330
    add r3, r3, r31
    stw r0, 0xb8(r1)
    srawi r0, r3, 1
    lfd f2, lbl_80278530(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_80278538(r2)
    stw r0, 0xbc(r1)
    mr r3, r29
    lfd f0, 0xb8(r1)
    fsubs f0, f0, f2
    fmsubs f0, f3, f0, f1
    fmadds f1, f30, f0, f1
    bl HSD_CObjSetFov
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    lmw r26, 0xc8(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_8001F834() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    stw r28, 0x40(r1)
    fmr f31, f1
    mr r29, r4
    mr r28, r3
    mr r30, r5
    mr r31, r7
    addi r4, r1, 0x14
    bl HSD_CObjGetEyePosition
    lfs f0, 0x0(r29)
    mr r3, r28
    lfs f3, 0x14(r1)
    addi r4, r1, 0x20
    lfs f1, 0x4(r29)
    fsubs f2, f0, f3
    lfs f7, 0x18(r1)
    lfs f0, 0x8(r29)
    fsubs f1, f1, f7
    lfs f6, 0x1c(r1)
    fmuls f5, f2, f31
    fsubs f0, f0, f6
    stfs f2, 0x8(r1)
    fmuls f4, f1, f31
    fadds f2, f3, f5
    stfs f1, 0xc(r1)
    fmuls f3, f0, f31
    fadds f1, f7, f4
    stfs f0, 0x10(r1)
    fadds f0, f6, f3
    stfs f5, 0x8(r1)
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl HSD_CObjGetInterest
    lfs f0, 0x0(r30)
    lfs f9, 0x20(r1)
    lfs f1, 0x4(r30)
    fsubs f4, f0, f9
    lfs f3, 0x24(r1)
    lfs f0, 0x8(r30)
    fsubs f8, f1, f3
    lfs f2, 0x28(r1)
    fmuls f6, f4, f31
    fsubs f7, f0, f2
    stfs f4, 0x8(r1)
    fmuls f5, f8, f31
    fadds f1, f9, f6
    lfs f0, 0x14(r1)
    fmuls f4, f7, f31
    fadds f3, f3, f5
    stfs f8, 0xc(r1)
    fcmpu cr0, f0, f1
    fadds f2, f2, f4
    stfs f7, 0x10(r1)
    stfs f6, 0x8(r1)
    stfs f5, 0xc(r1)
    stfs f4, 0x10(r1)
    stfs f1, 0x20(r1)
    stfs f3, 0x24(r1)
    stfs f2, 0x28(r1)
    bne lbl_8001F974
    lfs f1, 0x18(r1)
    fcmpu cr0, f1, f3
    bne lbl_8001F974
    lfs f0, 0x1c(r1)
    fcmpu cr0, f0, f2
    bne lbl_8001F974
    lfd f0, lbl_80278550(r2)
    fadd f0, f1, f0
    frsp f0, f0
    stfs f0, 0x18(r1)
lbl_8001F974:
    mr r3, r28
    addi r4, r1, 0x14
    bl HSD_CObjSetEyePosition
    mr r3, r28
    addi r4, r1, 0x20
    bl HSD_CObjSetInterest
    mr r3, r28
    bl HSD_CObjGetRoll
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    mr r3, r28
    lfd f2, lbl_80278530(r2)
    stw r0, 0x30(r1)
    lfs f3, lbl_80278558(r2)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f2
    fmsubs f0, f3, f0, f1
    fmadds f1, f31, f0, f1
    bl HSD_CObjSetRoll
    mr r3, r29
    mr r4, r30
    bl PSVECDistance
    lfd f0, lbl_80278560(r2)
    fcmpo cr0, f1, f0
    ble lbl_8001F9E4
    li r31, 0x471c
    b lbl_8001FA20
lbl_8001F9E4:
    lfd f0, lbl_80278568(r2)
    lfd f2, lbl_80278570(r2)
    fsub f1, f1, f0
    lfs f0, lbl_80278578(r2)
    fdiv f2, f1, f2
    frsp f2, f2
    fcmpo cr0, f2, f0
    bge lbl_8001FA08
    fmr f2, f0
lbl_8001FA08:
    lfs f1, lbl_80278580(r2)
    lfs f0, lbl_8027857C(r2)
    fmadds f0, f1, f2, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r31, 0x34(r1)
lbl_8001FA20:
    mr r3, r28
    bl HSD_CObjGetFov
    srwi r3, r31, 31
    lis r0, 0x4330
    add r3, r3, r31
    stw r0, 0x30(r1)
    srawi r0, r3, 1
    lfd f2, lbl_80278530(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_80278538(r2)
    stw r0, 0x34(r1)
    mr r3, r28
    lfd f0, 0x30(r1)
    fsubs f0, f0, f2
    fmsubs f0, f3, f0, f1
    fmadds f1, f31, f0, f1
    bl HSD_CObjSetFov
    psq_l f31, 0x58(r1), 0, 0
    lwz r0, 0x64(r1)
    lfd f31, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    lwz r28, 0x40(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8001FA8C() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stmw r27, 0x4c(r1)
    fmr f31, f1
    mr r28, r4
    mr r27, r3
    mr r29, r5
    mr r30, r7
    mr r31, r8
    addi r4, r1, 0x14
    bl HSD_CObjGetEyePosition
    lfs f0, 0x0(r28)
    mr r3, r27
    lfs f3, 0x14(r1)
    addi r4, r1, 0x20
    lfs f1, 0x4(r28)
    fsubs f2, f0, f3
    lfs f7, 0x18(r1)
    lfs f0, 0x8(r28)
    fsubs f1, f1, f7
    lfs f6, 0x1c(r1)
    fmuls f5, f2, f31
    fsubs f0, f0, f6
    stfs f2, 0x8(r1)
    fmuls f4, f1, f31
    fadds f2, f3, f5
    stfs f1, 0xc(r1)
    fmuls f3, f0, f31
    fadds f1, f7, f4
    stfs f0, 0x10(r1)
    fadds f0, f6, f3
    stfs f5, 0x8(r1)
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl HSD_CObjGetInterest
    lfs f0, 0x0(r29)
    lfs f9, 0x20(r1)
    lfs f1, 0x4(r29)
    fsubs f4, f0, f9
    lfs f3, 0x24(r1)
    lfs f0, 0x8(r29)
    fsubs f8, f1, f3
    lfs f2, 0x28(r1)
    fmuls f6, f4, f31
    fsubs f7, f0, f2
    stfs f4, 0x8(r1)
    fmuls f5, f8, f31
    fadds f1, f9, f6
    lfs f0, 0x14(r1)
    fmuls f4, f7, f31
    fadds f3, f3, f5
    stfs f8, 0xc(r1)
    fcmpu cr0, f0, f1
    fadds f2, f2, f4
    stfs f7, 0x10(r1)
    stfs f6, 0x8(r1)
    stfs f5, 0xc(r1)
    stfs f4, 0x10(r1)
    stfs f1, 0x20(r1)
    stfs f3, 0x24(r1)
    stfs f2, 0x28(r1)
    bne lbl_8001FBC4
    lfs f1, 0x18(r1)
    fcmpu cr0, f1, f3
    bne lbl_8001FBC4
    lfs f0, 0x1c(r1)
    fcmpu cr0, f0, f2
    bne lbl_8001FBC4
    lfd f0, lbl_80278550(r2)
    fadd f0, f1, f0
    frsp f0, f0
    stfs f0, 0x18(r1)
lbl_8001FBC4:
    mr r3, r27
    addi r4, r1, 0x14
    bl HSD_CObjSetEyePosition
    mr r3, r27
    addi r4, r1, 0x20
    bl HSD_CObjSetInterest
    mr r3, r27
    bl HSD_CObjGetRoll
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    mr r3, r27
    lfd f2, lbl_80278530(r2)
    stw r0, 0x30(r1)
    lfs f3, lbl_80278558(r2)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f2
    fmsubs f0, f3, f0, f1
    fmadds f1, f31, f0, f1
    bl HSD_CObjSetRoll
    mr r3, r27
    bl HSD_CObjGetFov
    srwi r3, r31, 31
    lis r0, 0x4330
    add r3, r3, r31
    stw r0, 0x38(r1)
    srawi r0, r3, 1
    lfd f2, lbl_80278530(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_80278538(r2)
    stw r0, 0x3c(r1)
    mr r3, r27
    lfd f0, 0x38(r1)
    fsubs f0, f0, f2
    fmsubs f0, f3, f0, f1
    fmadds f1, f31, f0, f1
    bl HSD_CObjSetFov
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    lmw r27, 0x4c(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_8001FC74() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802233A8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lha r5, lbl_802233A8@l(r5)
    cmpwi r5, 0x3
    blt lbl_8001FD48
    lwz r0, lbl_80277074(r13)
    lwz r3, 0x10(r30)
    cmpw r0, r3
    bge lbl_8001FCB4
    stw r3, lbl_80277074(r13)
lbl_8001FCB4:
    lwz r0, 0x10(r30)
    cmpwi r0, 0x0
    bne lbl_8001FD48
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r4, 0x68(r3)
    rlwinm. r0, r4, 0, 29, 29
    beq lbl_8001FCE0
    lwz r3, lbl_80277070(r13)
    addi r0, r3, 0x1
    stw r0, lbl_80277070(r13)
lbl_8001FCE0:
    rlwinm. r0, r4, 0, 28, 28
    beq lbl_8001FCF4
    lwz r3, lbl_80277070(r13)
    subi r0, r3, 0x1
    stw r0, lbl_80277070(r13)
lbl_8001FCF4:
    rlwinm. r0, r4, 0, 30, 30
    beq lbl_8001FD04
    li r0, 0x0
    stw r0, lbl_80277070(r13)
lbl_8001FD04:
    clrlwi. r0, r4, 31
    beq lbl_8001FD14
    li r0, 0x0
    stw r0, lbl_80277070(r13)
lbl_8001FD14:
    lwz r3, lbl_80277070(r13)
    cmpwi r3, 0x0
    bge lbl_8001FD2C
    lwz r0, lbl_80277074(r13)
    stw r0, lbl_80277070(r13)
    b lbl_8001FD40
lbl_8001FD2C:
    lwz r0, lbl_80277074(r13)
    cmpw r3, r0
    ble lbl_8001FD40
    li r0, 0x0
    stw r0, lbl_80277070(r13)
lbl_8001FD40:
    li r0, 0x0
    stw r0, lbl_80277074(r13)
lbl_8001FD48:
    cmpwi r5, 0x3
    blt lbl_8001FDA0
    lwz r0, 0x4(r30)
    cmpwi r0, 0x3
    beq lbl_8001FDA0
    bge lbl_8001FD6C
    cmpwi r0, 0x2
    bge lbl_8001FD7C
    b lbl_8001FDA0
lbl_8001FD6C:
    cmpwi r0, 0x5
    beq lbl_8001FDA0
    bge lbl_8001FDA0
    b lbl_8001FD90
lbl_8001FD7C:
    lwz r5, lbl_80277070(r13)
    mr r3, r30
    mr r4, r31
    bl fn_80024530
    b lbl_8001FDA0
lbl_8001FD90:
    lwz r5, lbl_80277070(r13)
    mr r3, r30
    mr r4, r31
    bl fn_80024530
lbl_8001FDA0:
    lis r3, lbl_802233A8@ha
    lha r0, lbl_802233A8@l(r3)
    cmpwi r0, 0x0
    beq lbl_8001FE0C
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x68(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8001FDD0
    lwz r0, 0x0(r30)
    xori r0, r0, 0x20
    stw r0, 0x0(r30)
lbl_8001FDD0:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0xf
    beq lbl_8001FDEC
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8001FE0C
lbl_8001FDEC:
    mr r3, r30
    li r4, 0x1
    bl fn_80020444
    lwz r5, lbl_80277070(r13)
    mr r3, r30
    mr r4, r31
    bl fn_800290B8
    b lbl_8001FFF8
lbl_8001FE0C:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8001FFF8
    lwz r0, 0x8(r30)
    cmpwi r0, 0x0
    beq lbl_8001FE34
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8001FE8C
lbl_8001FE34:
    lwz r3, 0x8(r30)
    addi r0, r3, 0x1
    stw r0, 0x8(r30)
    lwz r0, 0x4(r30)
    cmpwi r0, 0x4
    beq lbl_8001FE80
    bge lbl_8001FE5C
    cmpwi r0, 0x3
    bge lbl_8001FE68
    b lbl_8001FE80
lbl_8001FE5C:
    cmpwi r0, 0x6
    bge lbl_8001FE80
    b lbl_8001FE78
lbl_8001FE68:
    mr r3, r30
    li r4, 0x0
    bl fn_80020444
    b lbl_8001FE80
lbl_8001FE78:
    li r0, 0x3
    stw r0, 0x4(r30)
lbl_8001FE80:
    lwz r0, 0x0(r30)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x0(r30)
lbl_8001FE8C:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x3
    beq lbl_8001FEF8
    bge lbl_8001FEB4
    cmpwi r0, 0x1
    beq lbl_8001FED8
    bge lbl_8001FEE8
    cmpwi r0, 0x0
    bge lbl_8001FEC4
    b lbl_8001FFF8
lbl_8001FEB4:
    cmpwi r0, 0x5
    beq lbl_8001FEF8
    bge lbl_8001FFF8
    b lbl_8001FFEC
lbl_8001FEC4:
    lwz r5, lbl_80277070(r13)
    mr r3, r30
    mr r4, r31
    bl fn_800290B8
    b lbl_8001FFF8
lbl_8001FED8:
    mr r3, r30
    mr r4, r31
    bl fn_800290B4
    b lbl_8001FFF8
lbl_8001FEE8:
    mr r3, r30
    mr r4, r31
    bl fn_800274F4
    b lbl_8001FFF8
lbl_8001FEF8:
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0xa
    beq lbl_8001FF14
    cmpwi r0, 0xb
    bne lbl_8001FF6C
lbl_8001FF14:
    lwz r0, 0x14(r30)
    cmpwi r0, 0x1
    beq lbl_8001FF4C
    bge lbl_8001FF30
    cmpwi r0, 0x0
    bge lbl_8001FF3C
    b lbl_8001FFF8
lbl_8001FF30:
    cmpwi r0, 0x3
    bge lbl_8001FFF8
    b lbl_8001FF5C
lbl_8001FF3C:
    mr r3, r30
    li r4, 0x2
    bl fn_80021D48
    b lbl_8001FFF8
lbl_8001FF4C:
    mr r3, r30
    li r4, 0x0
    bl fn_80022CBC
    b lbl_8001FFF8
lbl_8001FF5C:
    mr r3, r30
    li r4, 0x0
    bl fn_80022CBC
    b lbl_8001FFF8
lbl_8001FF6C:
    lis r3, 0x8000
    lwz r4, 0x8(r4)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_8001FFBC
    bl fn_8002B58C
    mr r4, r3
    cmpwi r4, 0x2
    ble lbl_8001FF9C
    mr r3, r30
    bl fn_80020834
    b lbl_8001FFF8
lbl_8001FF9C:
    cmpwi r4, 0x1
    bne lbl_8001FFB0
    mr r3, r30
    bl fn_80023734
    b lbl_8001FFF8
lbl_8001FFB0:
    mr r3, r30
    bl fn_80021D48
    b lbl_8001FFF8
lbl_8001FFBC:
    bl fn_8002B6D8
    mr r4, r3
    cmpwi r4, 0x2
    ble lbl_8001FFE0
    bl fn_8002B58C
    mr r4, r3
    mr r3, r30
    bl fn_80020834
    b lbl_8001FFF8
lbl_8001FFE0:
    mr r3, r30
    bl fn_80021D48
    b lbl_8001FFF8
lbl_8001FFEC:
    mr r3, r30
    mr r4, r31
    bl fn_8002009C
lbl_8001FFF8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80020010() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    li r0, 0x0
    lfs f0, lbl_80278514(r2)
    stw r0, 0x8(r3)
    stw r4, 0x4(r3)
    stw r0, 0x40(r3)
    stw r0, 0x44(r3)
    stw r0, 0x48(r3)
    stw r0, 0x4c(r3)
    stfs f0, 0x34(r3)
    stfs f0, 0x30(r3)
    stfs f0, 0x38(r3)
    stfs f0, 0x3c(r3)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 4, 2
    stw r0, 0x0(r3)
    lwz r0, 0x4(r3)
    cmpwi r0, 0x3
    beq lbl_80020068
    cmpwi r0, 0x5
    bnelr
lbl_80020068:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x34(r4)
    cmpwi r0, 0x2
    ble lbl_8002008C
    lwz r0, 0x0(r3)
    oris r0, r0, 0x200
    stw r0, 0x0(r3)
    blr
lbl_8002008C:
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 7, 5
    stw r0, 0x0(r3)
    blr
}

asm void fn_8002009C() {
    nofralloc
    lwz r5, 0x24(r3)
    cmplwi r5, 0x0
    beqlr
    lwz r4, 0x110(r5)
    lwz r4, 0x3c(r4)
    lwz r4, 0x4a7c(r4)
    lfs f0, 0x50(r4)
    stfs f0, 0xe4(r3)
    lfs f0, 0x60(r4)
    stfs f0, 0xe8(r3)
    lfs f0, 0x70(r4)
    stfs f0, 0xec(r3)
    lwz r4, 0x110(r5)
    lwz r4, 0x3c(r4)
    lwz r4, 0x49c8(r4)
    lfs f0, 0x50(r4)
    stfs f0, 0xf0(r3)
    lfs f0, 0x60(r4)
    stfs f0, 0xf4(r3)
    lfs f0, 0x70(r4)
    stfs f0, 0xf8(r3)
    blr
}

asm void fn_800200F4() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    cmpwi r6, 0x0
    stw r0, 0x64(r1)
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    mr r29, r3
    bne lbl_80020124
    lwz r0, 0x0(r29)
    rlwinm r0, r0, 0, 29, 27
    stw r0, 0x0(r29)
lbl_80020124:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x34(r3)
    cmpwi r0, 0x2
    ble lbl_80020140
    mr r30, r5
    b lbl_80020148
lbl_80020140:
    lwz r4, 0xa4(r29)
    lwz r30, 0xa8(r29)
lbl_80020148:
    mr r3, r29
    addi r5, r1, 0x44
    bl fn_800241D4
    mr r31, r3
    mr r3, r29
    mr r4, r30
    addi r5, r1, 0x38
    bl fn_800241D4
    cmpwi r31, 0x0
    bne lbl_80020178
    cmpwi r3, 0x0
    beq lbl_80020428
lbl_80020178:
    lfs f2, 0x44(r1)
    addi r3, r1, 0x2c
    lfs f0, 0x38(r1)
    lfs f1, 0x48(r1)
    lfs f5, lbl_802784F0(r2)
    fsubs f3, f2, f0
    lfs f0, 0x3c(r1)
    lfs f4, lbl_80278514(r2)
    fsubs f2, f1, f0
    lfs f1, 0x4c(r1)
    lfs f0, 0x40(r1)
    stfs f5, 0x20(r1)
    fsubs f0, f1, f0
    stfs f4, 0x24(r1)
    stfs f5, 0x28(r1)
    stfs f3, 0x2c(r1)
    stfs f2, 0x30(r1)
    stfs f0, 0x34(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80020200
    lfs f0, lbl_80278514(r2)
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
    b lbl_80020244
lbl_80020200:
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x2c
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x2c(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_80020244:
    lfs f6, 0x28(r1)
    addi r3, r1, 0x14
    lfs f5, 0x30(r1)
    lfs f3, 0x2c(r1)
    lfs f7, 0x24(r1)
    fmuls f0, f6, f5
    lfs f2, 0x34(r1)
    lfs f4, 0x20(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x14(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_800202C4
    lfs f0, lbl_80278514(r2)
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
    b lbl_80020308
lbl_800202C4:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_80020308:
    lfs f0, 0x14(r1)
    addi r3, r1, 0x8
    stfs f0, 0xd8(r29)
    lfs f0, 0x18(r1)
    stfs f0, 0xdc(r29)
    lfs f0, 0x1c(r1)
    stfs f0, 0xe0(r29)
    lfs f1, 0xe4(r29)
    lfs f0, 0xf0(r29)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0xe8(r29)
    lfs f0, 0xf4(r29)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0xec(r29)
    lfs f0, 0xf8(r29)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80020394
    lfs f0, lbl_80278514(r2)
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
    b lbl_800203D8
lbl_80020394:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_800203D8:
    lfs f1, 0x18(r1)
    lfs f0, 0xc(r1)
    lfs f2, 0x14(r1)
    fmuls f0, f1, f0
    lfs f1, 0x8(r1)
    lfs f4, 0x1c(r1)
    lfs f3, 0x10(r1)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_802784F0(r2)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8002041C
    lwz r0, 0x0(r29)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x0(r29)
    b lbl_80020428
lbl_8002041C:
    lwz r0, 0x0(r29)
    ori r0, r0, 0x40
    stw r0, 0x0(r29)
lbl_80020428:
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r29, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80020444() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    cmpwi r4, 0x0
    stw r0, 0x64(r1)
    stw r31, 0x5c(r1)
    mr r31, r3
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    bne lbl_80020474
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 29, 27
    stw r0, 0x0(r31)
lbl_80020474:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800204B0
    li r3, 0x0
    li r4, 0x1
    bl fn_80053484
    mr r0, r3
    li r3, 0x0
    mr r30, r0
    li r4, 0x2
    bl fn_80053484
    mr r29, r3
    b lbl_800204B8
lbl_800204B0:
    lwz r30, 0xa4(r31)
    lwz r29, 0xa8(r31)
lbl_800204B8:
    mr r3, r31
    mr r4, r30
    addi r5, r1, 0x44
    bl fn_800241D4
    mr r30, r3
    mr r3, r31
    mr r4, r29
    addi r5, r1, 0x38
    bl fn_800241D4
    cmpwi r30, 0x0
    bne lbl_800204EC
    cmpwi r3, 0x0
    beq lbl_80020818
lbl_800204EC:
    lfs f2, 0x44(r1)
    addi r3, r1, 0x2c
    lfs f0, 0x38(r1)
    lfs f1, 0x48(r1)
    lfs f5, lbl_802784F0(r2)
    fsubs f3, f2, f0
    lfs f0, 0x3c(r1)
    lfs f4, lbl_80278514(r2)
    fsubs f2, f1, f0
    lfs f1, 0x4c(r1)
    lfs f0, 0x40(r1)
    stfs f5, 0x20(r1)
    fsubs f0, f1, f0
    stfs f4, 0x24(r1)
    stfs f5, 0x28(r1)
    stfs f3, 0x2c(r1)
    stfs f2, 0x30(r1)
    stfs f0, 0x34(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80020574
    lfs f0, lbl_80278514(r2)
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
    b lbl_800205B8
lbl_80020574:
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x2c
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x2c(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_800205B8:
    lfs f6, 0x28(r1)
    addi r3, r1, 0x14
    lfs f5, 0x30(r1)
    lfs f3, 0x2c(r1)
    lfs f7, 0x24(r1)
    fmuls f0, f6, f5
    lfs f2, 0x34(r1)
    lfs f4, 0x20(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x14(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80020638
    lfs f0, lbl_80278514(r2)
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
    b lbl_8002067C
lbl_80020638:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8002067C:
    lfs f0, 0x14(r1)
    addi r3, r1, 0x8
    stfs f0, 0xd8(r31)
    lfs f0, 0x18(r1)
    stfs f0, 0xdc(r31)
    lfs f0, 0x1c(r1)
    stfs f0, 0xe0(r31)
    lfs f1, 0xe4(r31)
    lfs f0, 0xf0(r31)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0xe8(r31)
    lfs f0, 0xf4(r31)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0xec(r31)
    lfs f0, 0xf8(r31)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80020708
    lfs f0, lbl_80278514(r2)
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
    b lbl_8002074C
lbl_80020708:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8002074C:
    lfs f1, 0x18(r1)
    lfs f0, 0xc(r1)
    lfs f2, 0x14(r1)
    fmuls f0, f1, f0
    lfs f1, 0x8(r1)
    lfs f4, 0x1c(r1)
    lfs f3, 0x10(r1)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_802784F0(r2)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80020790
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x0(r31)
    b lbl_8002079C
lbl_80020790:
    lwz r0, 0x0(r31)
    ori r0, r0, 0x40
    stw r0, 0x0(r31)
lbl_8002079C:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80020818
    lfs f3, lbl_802784F0(r2)
    lfs f2, lbl_802784FC(r2)
    stfs f3, 0xe4(r31)
    lfs f1, lbl_80278584(r2)
    stfs f2, 0xe8(r31)
    lfs f0, lbl_80278514(r2)
    stfs f1, 0xec(r31)
    stfs f3, 0xf0(r31)
    stfs f2, 0xf4(r31)
    stfs f3, 0xf8(r31)
    stfs f3, 0xd8(r31)
    stfs f3, 0xdc(r31)
    stfs f0, 0xe0(r31)
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x0(r31)
    stfs f3, 0x24c(r31)
    stfs f3, 0x250(r31)
    stfs f3, 0x254(r31)
    stfs f3, 0x27c(r31)
    stfs f3, 0x280(r31)
    stfs f3, 0x284(r31)
    stfs f3, 0x258(r31)
    stfs f3, 0x25c(r31)
    stfs f3, 0x260(r31)
    stfs f3, 0x270(r31)
    stfs f3, 0x274(r31)
    stfs f3, 0x278(r31)
lbl_80020818:
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r29, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80020834() {
    nofralloc
    stwu r1, -0x260(r1)
    mflr r0
    stw r0, 0x264(r1)
    stfd f31, 0x250(r1)
    psq_st f31, 0x258(r1), 0, 0
    stfd f30, 0x240(r1)
    psq_st f30, 0x248(r1), 0, 0
    stfd f29, 0x230(r1)
    psq_st f29, 0x238(r1), 0, 0
    stfd f28, 0x220(r1)
    psq_st f28, 0x228(r1), 0, 0
    stfd f27, 0x210(r1)
    psq_st f27, 0x218(r1), 0, 0
    stfd f26, 0x200(r1)
    psq_st f26, 0x208(r1), 0, 0
    stfd f25, 0x1f0(r1)
    psq_st f25, 0x1f8(r1), 0, 0
    stfd f24, 0x1e0(r1)
    psq_st f24, 0x1e8(r1), 0, 0
    stfd f23, 0x1d0(r1)
    psq_st f23, 0x1d8(r1), 0, 0
    stmw r21, 0x1a4(r1)
    lis r4, lbl_802261C8@ha
    mr r31, r3
    addi r30, r4, lbl_802261C8@l
    lwz r0, 0x0(r30)
    cmplwi r0, 0x0
    beq lbl_80021C30
    lwz r0, 0x4(r30)
    cmplwi r0, 0x0
    beq lbl_80021C30
    lwz r0, 0x8(r30)
    cmplwi r0, 0x0
    beq lbl_80021C30
    lwz r0, 0xc(r30)
    cmplwi r0, 0x0
    bne lbl_800208CC
    b lbl_80021C30
lbl_800208CC:
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0xc(r3)
    li r3, 0x0
    stfs f0, 0x80(r1)
    bl fn_80062090
    stfs f1, 0x84(r1)
    li r3, 0x0
    bl fn_80062050
    lfs f29, 0x2c(r3)
    lis r3, lbl_802261C8@ha
    addi r26, r3, lbl_802261C8@l
    lfs f31, 0x80(r1)
    stfs f29, 0x88(r1)
    mr r29, r26
    lfs f30, 0x84(r1)
    li r27, 0x0
    li r28, 0x0
    li r24, 0x0
lbl_80020918:
    lwz r3, 0x0(r29)
    lwz r25, 0xc(r3)
    b lbl_80020A1C
lbl_80020924:
    lwz r4, 0x0(r25)
    lwz r3, 0x0(r4)
    clrlwi. r0, r3, 31
    beq lbl_80020A18
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_80020A18
    rlwinm. r5, r3, 0, 7, 7
    beq lbl_80020950
    lwz r0, 0x150(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80020A18
lbl_80020950:
    cmplwi r5, 0x0
    beq lbl_8002096C
    lwz r0, 0x1c(r4)
    cmpwi r0, 0x8
    bne lbl_8002096C
    clrrwi. r0, r3, 31
    beq lbl_80020A18
lbl_8002096C:
    lwz r0, 0x134(r4)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_80020A18
    mr r3, r31
    addi r5, r1, 0x98
    bl fn_800241D4
    lfs f1, 0x80(r1)
    lfs f2, 0x98(r1)
    fsubs f0, f31, f1
    fsubs f1, f2, f1
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    stfs f0, 0x50(r1)
    cror eq, lt, eq
    bne lbl_800209B4
    fmr f31, f2
lbl_800209B4:
    lfs f1, 0x88(r1)
    lfs f2, 0xa0(r1)
    fsubs f0, f29, f1
    fsubs f1, f2, f1
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    stfs f0, 0x58(r1)
    cror eq, lt, eq
    bne lbl_800209E4
    fmr f29, f2
lbl_800209E4:
    lfs f1, 0x84(r1)
    lfs f2, 0x9c(r1)
    fsubs f0, f30, f1
    fsubs f1, f2, f1
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    stfs f0, 0x54(r1)
    cror eq, lt, eq
    bne lbl_80020A18
    fmr f30, f2
    lwz r27, 0x0(r25)
lbl_80020A18:
    lwz r25, 0xc(r25)
lbl_80020A1C:
    cmplwi r25, 0x0
    bne lbl_80020924
    addi r24, r24, 0x1
    addi r29, r29, 0x4
    cmpwi r24, 0x4
    blt lbl_80020918
    cmplwi r27, 0x0
    beq lbl_80020B60
    fmr f28, f31
    mr r29, r26
    fmr f27, f30
    li r24, 0x0
    fmr f26, f29
lbl_80020A50:
    lwz r3, 0x0(r29)
    lwz r25, 0xc(r3)
    b lbl_80020B48
lbl_80020A5C:
    lwz r4, 0x0(r25)
    lwz r3, 0x0(r4)
    clrlwi. r0, r3, 31
    beq lbl_80020B44
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_80020B44
    rlwinm. r5, r3, 0, 7, 7
    beq lbl_80020A88
    lwz r0, 0x150(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80020B44
lbl_80020A88:
    cmplwi r5, 0x0
    beq lbl_80020AA4
    lwz r0, 0x1c(r4)
    cmpwi r0, 0x8
    bne lbl_80020AA4
    clrrwi. r0, r3, 31
    beq lbl_80020B44
lbl_80020AA4:
    lwz r0, 0x134(r4)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_80020B44
    mr r3, r31
    addi r5, r1, 0x8c
    bl fn_800241D4
    lfs f2, 0x8c(r1)
    fsubs f0, f31, f28
    fsubs f1, f31, f2
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    stfs f0, 0x50(r1)
    cror eq, lt, eq
    bne lbl_80020AE8
    fmr f28, f2
lbl_80020AE8:
    lfs f2, 0x94(r1)
    fsubs f0, f29, f26
    fsubs f1, f29, f2
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    stfs f0, 0x58(r1)
    cror eq, lt, eq
    bne lbl_80020B14
    fmr f26, f2
lbl_80020B14:
    lfs f2, 0x90(r1)
    fsubs f0, f30, f27
    fsubs f1, f30, f2
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    stfs f0, 0x54(r1)
    cror eq, lt, eq
    bne lbl_80020B44
    fmr f27, f2
    lwz r28, 0x0(r25)
lbl_80020B44:
    lwz r25, 0xc(r25)
lbl_80020B48:
    cmplwi r25, 0x0
    bne lbl_80020A5C
    addi r24, r24, 0x1
    addi r29, r29, 0x4
    cmpwi r24, 0x4
    blt lbl_80020A50
lbl_80020B60:
    mr r3, r31
    mr r4, r27
    mr r5, r28
    bl fn_80024168
    fmr f23, f1
    mr r3, r31
    mr r4, r27
    addi r5, r1, 0x98
    bl fn_800241D4
    mr r21, r3
    mr r3, r31
    mr r4, r28
    addi r5, r1, 0x8c
    bl fn_800241D4
    cmpwi r21, 0x0
    bne lbl_80020BA8
    cmpwi r3, 0x0
    beq lbl_80021C30
lbl_80020BA8:
    lfs f1, 0x9c(r1)
    fcmpo cr0, f1, f23
    cror eq, gt, eq
    beq lbl_80020BC8
    lfs f0, 0x90(r1)
    fcmpo cr0, f0, f23
    cror eq, gt, eq
    bne lbl_80020BE4
lbl_80020BC8:
    fcmpo cr0, f1, f23
    bge lbl_80020BD4
    stfs f23, 0x9c(r1)
lbl_80020BD4:
    lfs f0, 0x90(r1)
    fcmpo cr0, f0, f23
    bge lbl_80020BE4
    stfs f23, 0x90(r1)
lbl_80020BE4:
    stfs f28, 0x98(r1)
    stfs f26, 0xa0(r1)
    stfs f31, 0x8c(r1)
    stfs f29, 0x94(r1)
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_80020C44
    frsp f4, f31
    lfs f5, 0x90(r1)
    frsp f2, f28
    lfs f1, 0x9c(r1)
    frsp f6, f29
    lfs f3, lbl_80278588(r2)
    frsp f0, f26
    fsubs f2, f2, f4
    fsubs f1, f1, f5
    fsubs f0, f0, f6
    fmadds f2, f3, f2, f4
    fmadds f1, f3, f1, f5
    fmadds f0, f3, f0, f6
    stfs f2, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    b lbl_80020D68
lbl_80020C44:
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_80020C90
    frsp f4, f31
    lfs f5, 0x90(r1)
    frsp f2, f28
    lfs f1, 0x9c(r1)
    frsp f6, f29
    lfs f3, lbl_8027858C(r2)
    frsp f0, f26
    fsubs f2, f2, f4
    fsubs f1, f1, f5
    fsubs f0, f0, f6
    fmadds f2, f3, f2, f4
    fmadds f1, f3, f1, f5
    fmadds f0, f3, f0, f6
    stfs f2, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    b lbl_80020D68
lbl_80020C90:
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_80020CDC
    frsp f4, f31
    lfs f5, 0x90(r1)
    frsp f2, f28
    lfs f1, 0x9c(r1)
    frsp f6, f29
    lfs f3, lbl_80278540(r2)
    frsp f0, f26
    fsubs f2, f2, f4
    fsubs f1, f1, f5
    fsubs f0, f0, f6
    fmadds f2, f3, f2, f4
    fmadds f1, f3, f1, f5
    fmadds f0, f3, f0, f6
    stfs f2, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    b lbl_80020D68
lbl_80020CDC:
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_80020D28
    frsp f4, f31
    lfs f5, 0x90(r1)
    frsp f2, f28
    lfs f1, 0x9c(r1)
    frsp f6, f29
    lfs f3, lbl_80278544(r2)
    frsp f0, f26
    fsubs f2, f2, f4
    fsubs f1, f1, f5
    fsubs f0, f0, f6
    fmadds f2, f3, f2, f4
    fmadds f1, f3, f1, f5
    fmadds f0, f3, f0, f6
    stfs f2, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    b lbl_80020D68
lbl_80020D28:
    frsp f4, f31
    lfs f5, 0x90(r1)
    frsp f2, f28
    lfs f1, 0x9c(r1)
    frsp f6, f29
    lfs f3, lbl_80278520(r2)
    frsp f0, f26
    fsubs f2, f2, f4
    fsubs f1, f1, f5
    fsubs f0, f0, f6
    fmadds f2, f3, f2, f4
    fmadds f1, f3, f1, f5
    fmadds f0, f3, f0, f6
    stfs f2, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
lbl_80020D68:
    lfs f4, 0x8c(r1)
    addi r3, r1, 0x74
    lfs f1, 0x98(r1)
    lfs f5, 0x90(r1)
    lfs f0, 0x9c(r1)
    fsubs f2, f1, f4
    lfs f3, lbl_80278520(r2)
    fsubs f1, f0, f5
    lfs f7, 0x94(r1)
    lfs f0, 0xa0(r1)
    fmadds f2, f3, f2, f4
    lfs f6, lbl_802784F0(r2)
    fsubs f0, f0, f7
    fmadds f8, f3, f1, f5
    stfs f2, 0xf0(r31)
    lfs f5, lbl_80278514(r2)
    fmadds f7, f3, f0, f7
    stfs f2, 0x80(r1)
    stfs f8, 0xf4(r31)
    stfs f7, 0xf8(r31)
    lfs f1, 0x9c(r1)
    lfs f0, 0x90(r1)
    lfs f4, 0x98(r1)
    fsubs f2, f1, f0
    lfs f3, 0x8c(r1)
    lfs f1, 0xa0(r1)
    lfs f0, 0x94(r1)
    fsubs f3, f4, f3
    stfs f2, 0x78(r1)
    fsubs f0, f1, f0
    stfs f8, 0x84(r1)
    stfs f7, 0x88(r1)
    stfs f6, 0x68(r1)
    stfs f5, 0x6c(r1)
    stfs f6, 0x70(r1)
    stfs f3, 0x74(r1)
    stfs f0, 0x7c(r1)
    stfs f6, 0x78(r1)
    bl PSVECMag
    lis r3, lbl_802261C8@ha
    fmr f31, f1
    addi r3, r3, lbl_802261C8@l
    lfs f23, lbl_802784F0(r2)
    lwz r3, 0x0(r3)
    fmr f25, f31
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_80020E30
    lwz r23, 0x0(r3)
    b lbl_80020E74
lbl_80020E30:
    lwz r3, 0x4(r30)
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_80020E48
    lwz r23, 0x0(r3)
    b lbl_80020E74
lbl_80020E48:
    lwz r3, 0x8(r30)
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_80020E60
    lwz r23, 0x0(r3)
    b lbl_80020E74
lbl_80020E60:
    lwz r3, 0xc(r30)
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_80020E74
    lwz r23, 0x0(r3)
lbl_80020E74:
    li r22, 0x0
    mr r21, r26
lbl_80020E7C:
    lwz r3, 0x0(r21)
    lwz r24, 0xc(r3)
    b lbl_80020EDC
lbl_80020E88:
    lwz r4, 0x0(r24)
    lwz r3, 0x0(r4)
    clrlwi. r0, r3, 31
    beq lbl_80020ED8
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_80020ED8
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_80020EB4
    lwz r0, 0x150(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80020ED8
lbl_80020EB4:
    mr r3, r31
    addi r5, r1, 0x44
    bl fn_800241D4
    lfs f0, 0x48(r1)
    fcmpo cr0, f23, f0
    cror eq, lt, eq
    bne lbl_80020ED8
    lwz r23, 0x0(r24)
    fmr f23, f0
lbl_80020ED8:
    lwz r24, 0xc(r24)
lbl_80020EDC:
    cmplwi r24, 0x0
    bne lbl_80020E88
    addi r22, r22, 0x1
    addi r21, r21, 0x4
    cmpwi r22, 0x4
    blt lbl_80020E7C
    mr r3, r31
    mr r4, r23
    li r5, 0x0
    bl fn_80024168
    fmr f30, f1
    fcmpo cr0, f23, f30
    cror eq, gt, eq
    bne lbl_80020F20
    fcmpo cr0, f23, f30
    bge lbl_80020F20
    fmr f23, f30
lbl_80020F20:
    fsubs f29, f23, f30
    lis r3, lbl_802261D8@ha
    addi r22, r3, lbl_802261D8@l
    lfd f1, lbl_80278590(r2)
    lwz r0, 0x14(r22)
    fabs f0, f29
    cmpwi r0, 0x1
    frsp f0, f0
    fmul f24, f1, f0
    frsp f24, f24
    beq lbl_80020F68
    cmpwi r0, 0x12
    beq lbl_80020F68
    lis r3, 0x8000
    lwz r4, 0x8(r22)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_80021350
lbl_80020F68:
    li r3, 0x0
    li r4, 0x1
    bl fn_80053484
    mr r21, r3
    lwz r3, 0x128(r3)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_80020F94
    lwz r23, 0x954(r21)
    cmplwi r23, 0x0
    beq lbl_80020F94
    b lbl_80020FB0
lbl_80020F94:
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_80020FAC
    lwz r23, 0x958(r21)
    cmplwi r23, 0x0
    beq lbl_80020FAC
    b lbl_80020FB0
lbl_80020FAC:
    lwz r23, 0x40(r21)
lbl_80020FB0:
    mr r3, r31
    mr r4, r21
    mr r5, r23
    bl fn_8002432C
    mr r3, r31
    mr r4, r21
    addi r5, r1, 0x98
    bl fn_800241D4
    mr r21, r3
    mr r3, r31
    mr r4, r23
    addi r5, r1, 0x8c
    bl fn_800241D4
    cmpwi r21, 0x0
    bne lbl_80020FF4
    cmpwi r3, 0x0
    beq lbl_80021C30
lbl_80020FF4:
    lfs f1, 0x9c(r1)
    fcmpo cr0, f1, f30
    cror eq, gt, eq
    beq lbl_80021014
    lfs f0, 0x90(r1)
    fcmpo cr0, f0, f30
    cror eq, gt, eq
    bne lbl_80021030
lbl_80021014:
    fcmpo cr0, f1, f30
    bge lbl_80021020
    stfs f30, 0x9c(r1)
lbl_80021020:
    lfs f0, 0x90(r1)
    fcmpo cr0, f0, f30
    bge lbl_80021030
    stfs f30, 0x90(r1)
lbl_80021030:
    lfs f1, 0x9c(r1)
    addi r3, r1, 0x74
    lfs f0, 0x90(r1)
    lfs f4, 0x98(r1)
    fsubs f2, f1, f0
    lfs f3, 0x8c(r1)
    lfs f1, 0xa0(r1)
    lfs f0, 0x94(r1)
    fsubs f3, f4, f3
    stfs f2, 0x78(r1)
    fsubs f1, f1, f0
    lfs f0, lbl_802784F0(r2)
    stfs f3, 0x74(r1)
    stfs f1, 0x7c(r1)
    stfs f0, 0x78(r1)
    bl PSVECMag
    lis r3, lbl_802261D8@ha
    stfs f1, 0x50(r1)
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800211F4
    lfs f4, 0x8c(r1)
    lfs f2, 0x98(r1)
    lfs f6, 0x90(r1)
    lfs f0, 0x9c(r1)
    fsubs f2, f2, f4
    lfs f5, lbl_80278520(r2)
    fsubs f3, f0, f6
    lfs f7, 0x94(r1)
    lfs f0, 0xa0(r1)
    fmadds f4, f5, f2, f4
    lfd f2, lbl_80278598(r2)
    fsubs f0, f0, f7
    fmadds f3, f5, f3, f6
    stfs f4, 0xf0(r31)
    fcmpo cr0, f31, f2
    fmadds f0, f5, f0, f7
    stfs f4, 0x80(r1)
    stfs f3, 0xf4(r31)
    stfs f3, 0x84(r1)
    stfs f0, 0x88(r1)
    stfs f0, 0xf8(r31)
    ble lbl_800211F4
    frsp f0, f1
    fcmpo cr0, f0, f2
    ble lbl_800211F0
    lfs f1, 0x8c(r1)
    addi r3, r1, 0x74
    lfs f0, 0x98(r1)
    mr r4, r3
    lfs f3, 0x90(r1)
    lfs f2, 0x9c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x94(r1)
    lfs f0, 0xa0(r1)
    fsubs f2, f3, f2
    stfs f4, 0x74(r1)
    fsubs f0, f1, f0
    stfs f2, 0x78(r1)
    stfs f0, 0x7c(r1)
    bl fn_80021C8C
    lfs f1, 0x74(r1)
    addi r3, r1, 0x74
    lfs f10, lbl_802785A0(r2)
    lfs f0, 0x7c(r1)
    fmuls f9, f1, f10
    lfs f3, 0x98(r1)
    fmuls f7, f0, f10
    lfs f5, 0xa0(r1)
    lfs f1, 0x9c(r1)
    fadds f6, f3, f9
    fadds f4, f5, f7
    lfs f0, 0x90(r1)
    lfs f8, 0x78(r1)
    fsubs f2, f1, f0
    lfs f0, lbl_802784F0(r2)
    fmuls f8, f8, f10
    fsubs f3, f3, f6
    stfs f9, 0x50(r1)
    fsubs f1, f5, f4
    stfs f2, 0x78(r1)
    stfs f8, 0x54(r1)
    stfs f7, 0x58(r1)
    stfs f6, 0x8c(r1)
    stfs f4, 0x94(r1)
    stfs f3, 0x74(r1)
    stfs f1, 0x7c(r1)
    stfs f0, 0x78(r1)
    bl PSVECMag
    lfs f5, 0x8c(r1)
    lfs f2, 0x98(r1)
    lfs f6, 0x90(r1)
    lfs f0, 0x9c(r1)
    fsubs f3, f2, f5
    lfs f4, lbl_80278520(r2)
    fsubs f2, f0, f6
    lfs f7, 0x94(r1)
    lfs f0, 0xa0(r1)
    fmadds f3, f4, f3, f5
    stfs f1, 0x50(r1)
    fsubs f0, f0, f7
    fmadds f1, f4, f2, f6
    stfs f3, 0xf0(r31)
    lfs f25, lbl_802785A0(r2)
    fmadds f0, f4, f0, f7
    stfs f3, 0x80(r1)
    stfs f1, 0xf4(r31)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    stfs f0, 0xf8(r31)
    b lbl_800211F4
lbl_800211F0:
    lfs f25, lbl_802785A0(r2)
lbl_800211F4:
    lwz r0, 0x14(r22)
    cmpwi r0, 0x1
    bne lbl_80021218
    lfs f1, lbl_802784F0(r2)
    lfs f0, lbl_80278514(r2)
    stfs f1, 0x5c(r1)
    stfs f1, 0x60(r1)
    stfs f0, 0x64(r1)
    b lbl_800219AC
lbl_80021218:
    lfs f1, 0x50(r1)
    lfd f0, lbl_802785A8(r2)
    fcmpo cr0, f1, f0
    blt lbl_80021234
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8002128C
lbl_80021234:
    lfs f1, 0x98(r1)
    addi r3, r1, 0x74
    lfs f0, 0x8c(r1)
    mr r4, r3
    lfs f3, 0x9c(r1)
    lfs f2, 0x90(r1)
    fsubs f4, f1, f0
    lfs f1, 0xa0(r1)
    lfs f0, 0x94(r1)
    fsubs f2, f3, f2
    stfs f4, 0x74(r1)
    fsubs f0, f1, f0
    stfs f2, 0x78(r1)
    stfs f0, 0x7c(r1)
    bl fn_80021C8C
    lfs f0, 0xd8(r31)
    stfs f0, 0x5c(r1)
    lfs f0, 0xdc(r31)
    stfs f0, 0x60(r1)
    lfs f0, 0xe0(r31)
    stfs f0, 0x64(r1)
    b lbl_800219AC
lbl_8002128C:
    lfs f1, 0x98(r1)
    addi r3, r1, 0x74
    lfs f0, 0x8c(r1)
    mr r4, r3
    lfs f3, 0x9c(r1)
    lfs f2, 0x90(r1)
    fsubs f4, f1, f0
    lfs f1, 0xa0(r1)
    lfs f0, 0x94(r1)
    fsubs f2, f3, f2
    stfs f4, 0x74(r1)
    fsubs f0, f1, f0
    stfs f2, 0x78(r1)
    stfs f0, 0x7c(r1)
    bl fn_80021C8C
    lfs f6, 0x70(r1)
    addi r3, r1, 0x5c
    lfs f5, 0x78(r1)
    mr r4, r3
    lfs f3, 0x74(r1)
    lfs f7, 0x6c(r1)
    fmuls f0, f6, f5
    lfs f2, 0x7c(r1)
    lfs f4, 0x68(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x5c(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x64(r1)
    stfs f0, 0x60(r1)
    bl fn_80021C8C
    lfs f1, 0xdc(r31)
    lfs f0, 0x60(r1)
    lfs f2, 0xd8(r31)
    fmuls f0, f1, f0
    lfs f1, 0x5c(r1)
    lfs f4, 0xe0(r31)
    lfs f3, 0x64(r1)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_802785B0(r2)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    bge lbl_800219AC
    lwz r0, 0x0(r31)
    xori r0, r0, 0x40
    stw r0, 0x0(r31)
    b lbl_800219AC
lbl_80021350:
    addi r3, r1, 0xd4
    li r4, 0x0
    li r5, 0x30
    bl memset
    lfs f0, lbl_802784F0(r2)
    addi r25, r1, 0xd4
    addi r24, r1, 0x104
    li r21, 0x0
    stfs f0, 0x74(r1)
    mr r28, r25
    mr r27, r24
    li r22, 0x0
    stfs f0, 0x78(r1)
    stfs f0, 0x7c(r1)
lbl_80021388:
    lwz r3, 0x0(r26)
    mr r29, r28
    mr r30, r27
    lwz r23, 0xc(r3)
    b lbl_800214D8
lbl_8002139C:
    lwz r3, 0x0(r23)
    lwz r8, 0x0(r3)
    clrlwi. r0, r8, 31
    beq lbl_800214D4
    li r0, 0x2
    mr r7, r25
    li r9, 0x0
    li r6, 0x1
    mtctr r0
lbl_800213C0:
    lwz r4, 0x40(r3)
    lwz r5, 0x4(r3)
    lwz r0, 0x4(r4)
    slw r4, r6, r5
    lwz r5, 0x0(r7)
    slw r0, r6, r0
    or r0, r4, r0
    cmpw r5, r0
    beq lbl_8002142C
    lwz r5, 0x4(r7)
    cmpw r5, r0
    beq lbl_8002142C
    lwz r5, 0x8(r7)
    cmpw r5, r0
    beq lbl_8002142C
    lwz r5, 0xc(r7)
    cmpw r5, r0
    beq lbl_8002142C
    lwz r5, 0x10(r7)
    cmpw r5, r0
    beq lbl_8002142C
    lwz r5, 0x14(r7)
    cmpw r5, r0
    beq lbl_8002142C
    addi r7, r7, 0x18
    addi r9, r9, 0x5
    bdnz lbl_800213C0
lbl_8002142C:
    rlwinm. r0, r8, 0, 27, 27
    bne lbl_800214D4
    rlwinm. r0, r8, 0, 7, 7
    bne lbl_800214D4
    lwz r5, 0x40(r3)
    li r6, 0x1
    lwz r3, 0x4(r3)
    addi r4, r1, 0x20
    lwz r0, 0x4(r5)
    slw r3, r6, r3
    slw r0, r6, r0
    or r0, r3, r0
    stw r0, 0x0(r29)
    lwz r3, 0x0(r23)
    lwz r3, 0x110(r3)
    bl movement_set_chr
    lwz r3, 0x0(r23)
    addi r4, r1, 0x14
    lwz r3, 0x40(r3)
    lwz r3, 0x110(r3)
    bl movement_set_chr
    lfs f1, 0x20(r1)
    mr r3, r30
    lfs f0, 0x14(r1)
    mr r4, r30
    lfs f4, lbl_802784F0(r2)
    fsubs f3, f1, f0
    lfs f1, 0x28(r1)
    lfs f0, 0x1c(r1)
    fsubs f2, f4, f4
    stfs f4, 0x18(r1)
    fsubs f0, f1, f0
    stfs f3, 0x0(r30)
    stfs f2, 0x4(r30)
    stfs f4, 0x24(r1)
    stfs f0, 0x8(r30)
    bl fn_80021C8C
    addi r29, r29, 0x4
    addi r30, r30, 0xc
    addi r28, r28, 0x4
    addi r27, r27, 0xc
    addi r21, r21, 0x1
lbl_800214D4:
    lwz r23, 0xc(r23)
lbl_800214D8:
    cmplwi r23, 0x0
    bne lbl_8002139C
    addi r22, r22, 0x1
    addi r26, r26, 0x4
    cmpwi r22, 0x4
    blt lbl_80021388
    lfs f0, lbl_802785B4(r2)
    fcmpo cr0, f31, f0
    stfs f0, 0x20(r1)
    blt lbl_80021528
    mr r3, r31
    addi r4, r1, 0x38
    addi r5, r1, 0x2c
    bl fn_80023F88
    lfd f0, lbl_802785B8(r2)
    fcmpo cr0, f1, f0
    blt lbl_80021528
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80021544
lbl_80021528:
    lfs f0, 0xd8(r31)
    stfs f0, 0x5c(r1)
    lfs f0, 0xdc(r31)
    stfs f0, 0x60(r1)
    lfs f0, 0xe0(r31)
    stfs f0, 0x64(r1)
    b lbl_800219AC
lbl_80021544:
    cmpwi r21, 0x1
    bne lbl_800215F8
    lfs f2, 0x104(r1)
    addi r3, r1, 0x74
    lfs f1, 0x108(r1)
    mr r4, r3
    lfs f0, 0x10c(r1)
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
    bl fn_80021C8C
    lfs f6, 0x70(r1)
    addi r3, r1, 0x5c
    lfs f5, 0x78(r1)
    mr r4, r3
    lfs f3, 0x74(r1)
    lfs f7, 0x6c(r1)
    fmuls f0, f6, f5
    lfs f2, 0x7c(r1)
    lfs f4, 0x68(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x5c(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x64(r1)
    stfs f0, 0x60(r1)
    bl fn_80021C8C
    lfs f1, 0xdc(r31)
    lfs f0, 0x60(r1)
    lfs f2, 0xd8(r31)
    fmuls f0, f1, f0
    lfs f1, 0x5c(r1)
    lfs f4, 0xe0(r31)
    lfs f3, 0x64(r1)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_802785B0(r2)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    bge lbl_800219AC
    lwz r0, 0x0(r31)
    xori r0, r0, 0x40
    stw r0, 0x0(r31)
    b lbl_800219AC
lbl_800215F8:
    li r3, 0x0
    bl fn_8001D71C
    lwz r6, 0x28(r3)
    lwz r5, 0x24(r3)
    addi r3, r1, 0x8
    lfs f0, 0xc(r6)
    mr r4, r3
    lfs f1, 0xc(r5)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x10(r5)
    lfs f0, 0x10(r6)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x14(r5)
    lfs f0, 0x14(r6)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80021C8C
    lfs f1, lbl_802784F0(r2)
    li r25, 0x0
    lfs f23, lbl_80278510(r2)
    mr r23, r25
    stfs f1, 0xc(r1)
    mr r22, r24
    lfs f27, 0x70(r1)
    lfs f0, 0xd8(r31)
    lfs f26, 0x68(r1)
    stfs f0, 0x8(r1)
    lfs f28, 0x6c(r1)
    lfs f0, 0xdc(r31)
    lfs f31, lbl_802785B0(r2)
    stfs f0, 0xc(r1)
    lfs f0, 0xe0(r31)
    stfs f0, 0x10(r1)
    stfs f1, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f1, 0x7c(r1)
    b lbl_80021760
lbl_80021694:
    lfs f3, 0x0(r22)
    addi r3, r1, 0x14
    lfs f5, 0x8(r22)
    mr r4, r3
    lfs f4, 0x4(r22)
    fmuls f1, f28, f3
    fmuls f2, f26, f5
    fmuls f0, f27, f4
    fmsubs f1, f26, f4, f1
    fmsubs f2, f27, f3, f2
    fmsubs f0, f28, f5, f0
    stfs f1, 0x1c(r1)
    stfs f0, 0x14(r1)
    stfs f2, 0x18(r1)
    bl fn_80021C8C
    lfs f0, 0xc(r1)
    lfs f1, 0x18(r1)
    lfs f3, 0x8(r1)
    fmuls f0, f0, f1
    lfs f2, 0x14(r1)
    lfs f5, 0x10(r1)
    lfs f4, 0x1c(r1)
    fmadds f0, f3, f2, f0
    fmadds f0, f5, f4, f0
    fcmpo cr0, f0, f31
    stfs f0, 0x20(r1)
    bge lbl_8002171C
    lfs f0, lbl_80278510(r2)
    fmuls f2, f2, f0
    fmuls f1, f1, f0
    fmuls f0, f4, f0
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_8002171C:
    lfs f1, 0xc(r1)
    lfs f0, 0x18(r1)
    lfs f2, 0x8(r1)
    fmuls f0, f1, f0
    lfs f1, 0x14(r1)
    lfs f4, 0x10(r1)
    lfs f3, 0x1c(r1)
    fmadds f0, f2, f1, f0
    fmadds f0, f4, f3, f0
    fcmpo cr0, f23, f0
    stfs f0, 0x20(r1)
    cror eq, lt, eq
    bne lbl_80021758
    fmr f23, f0
    mr r25, r23
lbl_80021758:
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_80021760:
    cmpw r23, r21
    blt lbl_80021694
    mulli r0, r25, 0xc
    addi r5, r1, 0x104
    addi r3, r1, 0x98
    lfs f6, 0x70(r1)
    lfs f4, 0x68(r1)
    add r5, r5, r0
    lfs f7, 0x8(r5)
    mr r4, r3
    lfs f5, 0x4(r5)
    lfs f3, 0x0(r5)
    fmuls f2, f4, f7
    lfs f8, 0x6c(r1)
    fmuls f0, f6, f5
    fmuls f1, f8, f3
    fmsubs f2, f6, f3, f2
    fmsubs f0, f8, f7, f0
    fmsubs f1, f4, f5, f1
    stfs f2, 0x9c(r1)
    stfs f0, 0x98(r1)
    stfs f1, 0xa0(r1)
    bl fn_80021C8C
    mr r22, r24
    li r23, 0x0
    b lbl_80021878
lbl_800217C8:
    cmpw r25, r23
    beq lbl_80021870
    lfs f6, 0x70(r1)
    addi r3, r1, 0x14
    lfs f5, 0x4(r22)
    mr r4, r3
    lfs f3, 0x0(r22)
    lfs f7, 0x6c(r1)
    fmuls f0, f6, f5
    lfs f2, 0x8(r22)
    lfs f4, 0x68(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x14(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl fn_80021C8C
    lfs f1, 0x9c(r1)
    lfs f0, 0x18(r1)
    lfs f2, 0x98(r1)
    fmuls f0, f1, f0
    lfs f1, 0x14(r1)
    lfs f4, 0xa0(r1)
    lfs f3, 0x1c(r1)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_802784F0(r2)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    bge lbl_80021870
    lfs f0, 0x0(r22)
    lfs f1, lbl_80278510(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r22)
    lfs f0, 0x4(r22)
    fmuls f0, f0, f1
    stfs f0, 0x4(r22)
    lfs f0, 0x8(r22)
    fmuls f0, f0, f1
    stfs f0, 0x8(r22)
lbl_80021870:
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_80021878:
    cmpw r23, r21
    blt lbl_800217C8
    lfs f31, lbl_802784F0(r2)
    li r22, 0x0
    lfs f27, 0x70(r1)
    lfs f26, 0x68(r1)
    lfs f28, 0x6c(r1)
    lfs f23, lbl_80278514(r2)
    b lbl_80021914
lbl_8002189C:
    lfs f4, 0x4(r24)
    mr r3, r24
    lfs f5, 0x8(r24)
    mr r4, r24
    fmuls f0, f27, f4
    lfs f3, 0x0(r24)
    fmuls f2, f26, f5
    fmuls f1, f28, f3
    fmsubs f0, f28, f5, f0
    fmsubs f2, f27, f3, f2
    fmsubs f1, f26, f4, f1
    stfs f0, 0x0(r24)
    stfs f2, 0x4(r24)
    stfs f1, 0x8(r24)
    bl fn_80021C8C
    lfs f1, 0x74(r1)
    fadds f31, f31, f23
    lfs f0, 0x0(r24)
    addi r22, r22, 0x1
    lfs f3, 0x78(r1)
    fadds f4, f1, f0
    lfs f2, 0x4(r24)
    lfs f0, 0x8(r24)
    addi r24, r24, 0xc
    lfs f1, 0x7c(r1)
    fadds f2, f3, f2
    fadds f0, f1, f0
    stfs f4, 0x74(r1)
    stfs f2, 0x78(r1)
    stfs f0, 0x7c(r1)
lbl_80021914:
    cmpw r22, r21
    blt lbl_8002189C
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f31
    bne lbl_8002192C
    lfs f31, lbl_80278514(r2)
lbl_8002192C:
    lfs f0, lbl_80278514(r2)
    addi r3, r1, 0x74
    lfs f2, 0x74(r1)
    mr r4, r3
    fdivs f3, f0, f31
    lfs f1, 0x78(r1)
    lfs f0, 0x7c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
    bl fn_80021C8C
    lfs f5, 0x74(r1)
    lfs f3, 0x78(r1)
    lfs f4, 0x7c(r1)
    stfs f5, 0x5c(r1)
    lfs f0, lbl_802785B0(r2)
    stfs f3, 0x60(r1)
    stfs f4, 0x64(r1)
    lfs f1, 0xdc(r31)
    lfs f2, 0xd8(r31)
    fmuls f1, f1, f3
    lfs f3, 0xe0(r31)
    fmadds f1, f2, f5, f1
    fmadds f1, f3, f4, f1
    fcmpo cr0, f1, f0
    bge lbl_800219AC
    lwz r0, 0x0(r31)
    xori r0, r0, 0x40
    stw r0, 0x0(r31)
lbl_800219AC:
    lfs f0, 0x5c(r1)
    stfs f0, 0xd8(r31)
    lfs f0, 0x60(r1)
    stfs f0, 0xdc(r31)
    lfs f0, 0x64(r1)
    stfs f0, 0xe0(r31)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800219F8
    lfs f2, 0x5c(r1)
    lfs f3, lbl_80278510(r2)
    lfs f1, 0x60(r1)
    lfs f0, 0x64(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x5c(r1)
    stfs f1, 0x60(r1)
    stfs f0, 0x64(r1)
lbl_800219F8:
    lis r3, 0x4
    lwz r4, 0x0(r31)
    addi r0, r3, 0x200
    lwz r5, 0x48(r31)
    and. r0, r4, r0
    beq lbl_80021A24
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_80021A20
    li r5, 0x2aaa
    b lbl_80021A24
lbl_80021A20:
    li r5, 0x5555
lbl_80021A24:
    lis r3, 0x2
    addi r0, r3, 0x400
    and. r0, r4, r0
    beq lbl_80021A48
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_80021A44
    li r5, -0x2aaa
    b lbl_80021A48
lbl_80021A44:
    li r5, -0x5555
lbl_80021A48:
    cmpwi r5, 0x0
    beq lbl_80021A8C
    addi r0, r5, 0x2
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
    addi r4, r1, 0x5c
    addi r3, r1, 0xa4
    mr r5, r4
    bl PSMTXMultVec
lbl_80021A8C:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_80021AB4
    lwz r3, 0x4c(r31)
    cmpwi r3, 0x0
    beq lbl_80021AB4
    lwz r0, 0x48(r31)
    add r0, r0, r3
    stw r0, 0x48(r31)
lbl_80021AB4:
    lfd f1, lbl_80278568(r2)
    lfd f0, lbl_802785C8(r2)
    fadd f3, f1, f25
    frsp f3, f3
    fcmpo cr0, f3, f0
    bge lbl_80021AD0
    lfs f3, lbl_802785C0(r2)
lbl_80021AD0:
    lfd f0, lbl_802785D0(r2)
    fadd f0, f0, f24
    fcmpo cr0, f3, f0
    bge lbl_80021AE4
    frsp f3, f0
lbl_80021AE4:
    lfs f1, 0x30(r31)
    fmr f6, f3
    lfs f0, lbl_802785D8(r2)
    lwz r0, 0x0(r31)
    fmuls f0, f1, f0
    rlwinm. r0, r0, 0, 21, 22
    fmuls f3, f3, f0
    beq lbl_80021B0C
    lfs f0, 0x34(r31)
    fmuls f3, f3, f0
lbl_80021B0C:
    lfs f2, 0x5c(r1)
    lfs f1, 0x60(r1)
    lfs f0, 0x64(r1)
    fmuls f2, f2, f3
    fmuls f5, f1, f3
    lfs f1, 0x80(r1)
    fmuls f4, f0, f3
    lfd f0, lbl_802785C8(r2)
    fadds f3, f2, f1
    stfs f2, 0x5c(r1)
    lfs f2, 0x84(r1)
    fcmpo cr0, f6, f0
    stfs f5, 0x60(r1)
    lfs f1, 0x88(r1)
    stfs f4, 0x64(r1)
    stfs f3, 0xe4(r31)
    lfs f3, 0x60(r1)
    fadds f2, f3, f2
    stfs f2, 0xe8(r31)
    lfs f2, 0x64(r1)
    fadds f1, f2, f1
    stfs f1, 0xec(r31)
    ble lbl_80021B84
    fsub f0, f6, f0
    lfd f1, lbl_802785E0(r2)
    lfs f2, 0xe8(r31)
    fmul f0, f1, f0
    frsp f0, f0
    fadds f0, f2, f0
    stfs f0, 0xe8(r31)
lbl_80021B84:
    lfd f1, lbl_802785E8(r2)
    lfd f0, lbl_802785A8(r2)
    fsub f1, f29, f1
    frsp f1, f1
    fcmpo cr0, f1, f0
    ble lbl_80021BDC
    fsub f1, f1, f0
    lfd f2, lbl_802785F0(r2)
    lfd f0, lbl_80278600(r2)
    fmul f2, f2, f1
    frsp f2, f2
    fcmpo cr0, f2, f0
    ble lbl_80021BBC
    lfs f2, lbl_802785F8(r2)
lbl_80021BBC:
    lfs f0, 0xe8(r31)
    lfd f1, lbl_80278608(r2)
    fadds f0, f0, f2
    stfs f0, 0xe8(r31)
    lfs f0, 0xf4(r31)
    fnmsub f0, f1, f2, f0
    frsp f0, f0
    stfs f0, 0xf4(r31)
lbl_80021BDC:
    lfs f0, 0xe8(r31)
    lfs f1, 0x38(r31)
    fsubs f0, f0, f30
    lfd f2, lbl_80278610(r2)
    fmadds f0, f1, f0, f30
    fsub f0, f0, f2
    frsp f0, f0
    stfs f0, 0xe8(r31)
    lfs f0, 0xf4(r31)
    lfs f1, 0x3c(r31)
    fsubs f0, f0, f30
    fmadds f0, f1, f0, f30
    fsub f0, f0, f2
    frsp f0, f0
    stfs f0, 0xf4(r31)
    bl fn_8002B58C
    cmpwi r3, 0x2
    ble lbl_80021C30
    lwz r0, 0x0(r31)
    oris r0, r0, 0x80
    stw r0, 0x0(r31)
lbl_80021C30:
    psq_l f31, 0x258(r1), 0, 0
    lfd f31, 0x250(r1)
    psq_l f30, 0x248(r1), 0, 0
    lfd f30, 0x240(r1)
    psq_l f29, 0x238(r1), 0, 0
    lfd f29, 0x230(r1)
    psq_l f28, 0x228(r1), 0, 0
    lfd f28, 0x220(r1)
    psq_l f27, 0x218(r1), 0, 0
    lfd f27, 0x210(r1)
    psq_l f26, 0x208(r1), 0, 0
    lfd f26, 0x200(r1)
    psq_l f25, 0x1f8(r1), 0, 0
    lfd f25, 0x1f0(r1)
    psq_l f24, 0x1e8(r1), 0, 0
    lfd f24, 0x1e0(r1)
    psq_l f23, 0x1d8(r1), 0, 0
    lfd f23, 0x1d0(r1)
    lmw r21, 0x1a4(r1)
    lwz r0, 0x264(r1)
    mtlr r0
    addi r1, r1, 0x260
    blr
}

asm void fn_80021C8C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    mr r3, r31
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80021CEC
    lfs f2, lbl_80278514(r2)
    lfs f0, 0x0(r31)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r30)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r30)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r30)
    b lbl_80021D30
lbl_80021CEC:
    lfs f1, 0x0(r31)
    mr r3, r31
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x0(r31)
    bl PSVECMag
    lfs f2, lbl_80278514(r2)
    lfs f0, 0x0(r31)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r30)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r30)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r30)
lbl_80021D30:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80021D48() {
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
    stmw r22, 0x98(r1)
    mr r29, r3
    li r3, 0x0
    li r4, 0x1
    bl fn_80053484
    mr r26, r3
    li r3, 0x0
    li r4, 0x2
    bl fn_80053484
    cmplwi r26, 0x0
    mr r27, r3
    li r31, 0x0
    li r0, 0x0
    beq lbl_80021DC8
    cmplwi r27, 0x0
    beq lbl_80021DC8
    li r0, 0x1
lbl_80021DC8:
    cmpwi r0, 0x1
    bne lbl_80021FF8
    lwz r3, 0x128(r26)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_80021DE8
    lwz r0, 0x128(r27)
    rlwinm. r0, r0, 0, 11, 11
    bne lbl_80021DFC
lbl_80021DE8:
    lwz r0, 0x128(r27)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80021FF8
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_80021FF8
lbl_80021DFC:
    cmplwi r27, 0x0
    beq lbl_80021E18
    lwz r3, 0x0(r27)
    clrlwi. r0, r3, 31
    beq lbl_80021E30
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_80021E30
lbl_80021E18:
    cmplwi r27, 0x0
    beq lbl_80021E94
    lwz r3, 0x970(r26)
    lwz r0, 0x970(r27)
    cmplw r3, r0
    bne lbl_80021E94
lbl_80021E30:
    li r0, 0xb
    addi r4, r29, 0x4
    li r6, 0x1
    mtctr r0
lbl_80021E40:
    lwz r3, 0xa4(r4)
    cmplwi r3, 0x0
    beq lbl_80021E88
    lwz r5, 0x0(r3)
    rlwinm. r0, r5, 0, 7, 7
    bne lbl_80021E88
    clrlwi. r0, r5, 31
    beq lbl_80021E88
    rlwinm. r0, r5, 0, 27, 27
    bne lbl_80021E88
    lwz r3, 0x970(r3)
    lwz r0, 0x970(r26)
    cmplw r3, r0
    beq lbl_80021E88
    slwi r0, r6, 2
    add r3, r29, r0
    lwz r27, 0xa4(r3)
    b lbl_80021E94
lbl_80021E88:
    addi r4, r4, 0x4
    addi r6, r6, 0x1
    bdnz lbl_80021E40
lbl_80021E94:
    mr r3, r29
    mr r4, r26
    mr r5, r27
    bl fn_80024168
    fmr f26, f1
    mr r3, r29
    mr r4, r26
    mr r5, r27
    bl fn_8002432C
    mr r3, r29
    mr r4, r26
    addi r5, r1, 0x50
    bl fn_800241D4
    mr r22, r3
    mr r3, r29
    mr r4, r27
    addi r5, r1, 0x44
    bl fn_800241D4
    cmpwi r22, 0x0
    bne lbl_80021EEC
    cmpwi r3, 0x0
    beq lbl_80022C78
lbl_80021EEC:
    lfs f1, 0x54(r1)
    fcmpo cr0, f1, f26
    cror eq, gt, eq
    beq lbl_80021F0C
    lfs f0, 0x48(r1)
    fcmpo cr0, f0, f26
    cror eq, gt, eq
    bne lbl_80021F28
lbl_80021F0C:
    fcmpo cr0, f1, f26
    bge lbl_80021F18
    stfs f26, 0x54(r1)
lbl_80021F18:
    lfs f0, 0x48(r1)
    fcmpo cr0, f0, f26
    bge lbl_80021F28
    stfs f26, 0x48(r1)
lbl_80021F28:
    lfs f4, 0x44(r1)
    addi r3, r1, 0x2c
    lfs f1, 0x50(r1)
    lfs f5, 0x48(r1)
    lfs f0, 0x54(r1)
    fsubs f2, f1, f4
    lfs f3, lbl_80278520(r2)
    fsubs f1, f0, f5
    lfs f7, 0x4c(r1)
    lfs f0, 0x58(r1)
    fmadds f2, f3, f2, f4
    lfs f6, lbl_802784F0(r2)
    fsubs f0, f0, f7
    fmadds f8, f3, f1, f5
    stfs f2, 0xf0(r29)
    lfs f5, lbl_80278514(r2)
    fmadds f7, f3, f0, f7
    stfs f2, 0x38(r1)
    stfs f8, 0xf4(r29)
    stfs f7, 0xf8(r29)
    lfs f1, 0x54(r1)
    lfs f0, 0x48(r1)
    lfs f4, 0x50(r1)
    fsubs f2, f1, f0
    lfs f3, 0x44(r1)
    lfs f1, 0x58(r1)
    lfs f0, 0x4c(r1)
    fsubs f3, f4, f3
    stfs f2, 0x30(r1)
    fsubs f0, f1, f0
    stfs f8, 0x3c(r1)
    stfs f7, 0x40(r1)
    stfs f6, 0x20(r1)
    stfs f5, 0x24(r1)
    stfs f6, 0x28(r1)
    stfs f3, 0x2c(r1)
    stfs f0, 0x34(r1)
    stfs f6, 0x30(r1)
    bl PSVECMag
    lfs f0, 0x54(r1)
    fmr f27, f1
    lfs f2, 0x48(r1)
    fcmpo cr0, f0, f2
    ble lbl_80021FE0
    fsubs f28, f0, f26
    b lbl_80021FE4
lbl_80021FE0:
    fsubs f28, f2, f26
lbl_80021FE4:
    fabs f0, f28
    lfs f1, lbl_80278618(r2)
    frsp f0, f0
    fmuls f30, f1, f0
    b lbl_80022698
lbl_80021FF8:
    lis r3, lbl_802261C8@ha
    addi r28, r3, lbl_802261C8@l
    lwz r0, 0x0(r28)
    cmplwi r0, 0x0
    beq lbl_80022C78
    lwz r0, 0x4(r28)
    cmplwi r0, 0x0
    beq lbl_80022C78
    lwz r0, 0x8(r28)
    cmplwi r0, 0x0
    beq lbl_80022C78
    lwz r0, 0xc(r28)
    cmplwi r0, 0x0
    bne lbl_80022034
    b lbl_80022C78
lbl_80022034:
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0xc(r3)
    li r3, 0x0
    stfs f0, 0x38(r1)
    bl fn_80062090
    stfs f1, 0x3c(r1)
    li r3, 0x0
    bl fn_80062050
    lfs f29, 0x2c(r3)
    lis r3, lbl_802261C8@ha
    addi r26, r3, lbl_802261C8@l
    lfs f31, 0x38(r1)
    stfs f29, 0x40(r1)
    mr r27, r26
    lfs f30, 0x3c(r1)
    li r23, 0x0
    li r22, 0x0
    li r25, 0x0
lbl_80022080:
    lwz r3, 0x0(r27)
    lwz r24, 0xc(r3)
    b lbl_800221B8
lbl_8002208C:
    lwz r4, 0x0(r24)
    lwz r3, 0x0(r4)
    clrlwi. r0, r3, 31
    beq lbl_800221B4
    rlwinm. r5, r3, 0, 7, 7
    beq lbl_800220B0
    lwz r0, 0x150(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800221B4
lbl_800220B0:
    lwz r6, 0x1c(r4)
    cmpwi r6, 0x8
    bne lbl_800220D0
    lwz r0, 0x150(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800220E0
    li r31, 0x0
    b lbl_800220E0
lbl_800220D0:
    lwz r0, 0x150(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800220E0
    li r31, 0x1
lbl_800220E0:
    cmplwi r5, 0x0
    beq lbl_80022104
    cmpwi r6, 0x8
    bne lbl_80022104
    clrrwi. r0, r3, 31
    beq lbl_800221B4
    lwz r0, 0x130(r4)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800221B4
lbl_80022104:
    lwz r0, 0x134(r4)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_800221B4
    mr r3, r29
    addi r5, r1, 0x50
    bl fn_800241D4
    lfs f1, 0x38(r1)
    lfs f2, 0x50(r1)
    fsubs f0, f31, f1
    fsubs f1, f2, f1
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80022148
    fmr f31, f2
lbl_80022148:
    lfs f1, 0x40(r1)
    lfs f2, 0x58(r1)
    fsubs f0, f29, f1
    fsubs f1, f2, f1
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80022174
    fmr f29, f2
lbl_80022174:
    lwz r3, 0x0(r24)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800221B4
    lfs f1, 0x3c(r1)
    lfs f2, 0x54(r1)
    fsubs f0, f30, f1
    fsubs f1, f2, f1
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_800221B4
    fmr f30, f2
    mr r23, r3
lbl_800221B4:
    lwz r24, 0xc(r24)
lbl_800221B8:
    cmplwi r24, 0x0
    bne lbl_8002208C
    addi r25, r25, 0x1
    addi r27, r27, 0x4
    cmpwi r25, 0x4
    blt lbl_80022080
    cmplwi r23, 0x0
    beq lbl_800222F8
    fmr f28, f31
    mr r27, r26
    fmr f27, f30
    li r25, 0x0
    fmr f26, f29
lbl_800221EC:
    lwz r3, 0x0(r27)
    lwz r24, 0xc(r3)
    b lbl_800222E0
lbl_800221F8:
    lwz r4, 0x0(r24)
    lwz r3, 0x0(r4)
    clrlwi. r0, r3, 31
    beq lbl_800222DC
    rlwinm. r5, r3, 0, 7, 7
    beq lbl_8002221C
    lwz r0, 0x150(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800222DC
lbl_8002221C:
    cmplwi r5, 0x0
    beq lbl_80022238
    lwz r0, 0x1c(r4)
    cmpwi r0, 0x8
    bne lbl_80022238
    clrrwi. r0, r3, 31
    beq lbl_800222DC
lbl_80022238:
    lwz r0, 0x134(r4)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_800222DC
    mr r3, r29
    addi r5, r1, 0x44
    bl fn_800241D4
    lfs f2, 0x44(r1)
    fsubs f0, f31, f28
    fsubs f1, f31, f2
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80022278
    fmr f28, f2
lbl_80022278:
    lfs f2, 0x4c(r1)
    fsubs f0, f29, f26
    fsubs f1, f29, f2
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_800222A0
    fmr f26, f2
lbl_800222A0:
    lwz r3, 0x0(r24)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800222DC
    lfs f2, 0x48(r1)
    fsubs f0, f30, f27
    fsubs f1, f30, f2
    fabs f3, f0
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_800222DC
    fmr f27, f2
    mr r22, r3
lbl_800222DC:
    lwz r24, 0xc(r24)
lbl_800222E0:
    cmplwi r24, 0x0
    bne lbl_800221F8
    addi r25, r25, 0x1
    addi r27, r27, 0x4
    cmpwi r25, 0x4
    blt lbl_800221EC
lbl_800222F8:
    mr r3, r29
    mr r4, r23
    mr r5, r22
    bl fn_80024168
    fmr f27, f1
    mr r3, r29
    mr r4, r23
    addi r5, r1, 0x50
    bl fn_800241D4
    mr r23, r3
    mr r3, r29
    mr r4, r22
    addi r5, r1, 0x44
    bl fn_800241D4
    cmpwi r23, 0x0
    bne lbl_80022340
    cmpwi r3, 0x0
    beq lbl_80022C78
lbl_80022340:
    lfs f1, 0x54(r1)
    fcmpo cr0, f1, f27
    cror eq, gt, eq
    beq lbl_80022360
    lfs f0, 0x48(r1)
    fcmpo cr0, f0, f27
    cror eq, gt, eq
    bne lbl_8002237C
lbl_80022360:
    fcmpo cr0, f1, f27
    bge lbl_8002236C
    stfs f27, 0x54(r1)
lbl_8002236C:
    lfs f0, 0x48(r1)
    fcmpo cr0, f0, f27
    bge lbl_8002237C
    stfs f27, 0x48(r1)
lbl_8002237C:
    frsp f4, f31
    lfs f6, lbl_802784F0(r2)
    frsp f2, f28
    lfs f5, lbl_80278514(r2)
    lfs f7, 0x48(r1)
    frsp f10, f29
    lfs f1, 0x54(r1)
    frsp f0, f26
    fsubs f2, f2, f4
    lfs f3, lbl_80278520(r2)
    fsubs f1, f1, f7
    stfs f28, 0x50(r1)
    fsubs f0, f0, f10
    fmadds f9, f3, f2, f4
    fmadds f8, f3, f1, f7
    stfs f26, 0x58(r1)
    fmadds f7, f3, f0, f10
    addi r3, r1, 0x2c
    stfs f31, 0x44(r1)
    stfs f29, 0x4c(r1)
    stfs f9, 0xf0(r29)
    stfs f8, 0xf4(r29)
    stfs f7, 0xf8(r29)
    lfs f1, 0x54(r1)
    lfs f0, 0x48(r1)
    lfs f4, 0x50(r1)
    fsubs f2, f1, f0
    lfs f3, 0x44(r1)
    lfs f1, 0x58(r1)
    lfs f0, 0x4c(r1)
    fsubs f3, f4, f3
    stfs f2, 0x30(r1)
    fsubs f0, f1, f0
    stfs f9, 0x38(r1)
    stfs f8, 0x3c(r1)
    stfs f7, 0x40(r1)
    stfs f6, 0x20(r1)
    stfs f5, 0x24(r1)
    stfs f6, 0x28(r1)
    stfs f3, 0x2c(r1)
    stfs f0, 0x34(r1)
    stfs f6, 0x30(r1)
    bl PSVECMag
    lis r3, lbl_802261C8@ha
    fmr f27, f1
    addi r3, r3, lbl_802261C8@l
    lfs f28, lbl_802784F0(r2)
    lwz r3, 0x0(r3)
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_80022450
    lwz r30, 0x0(r3)
    b lbl_80022494
lbl_80022450:
    lwz r3, 0x4(r28)
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_80022468
    lwz r30, 0x0(r3)
    b lbl_80022494
lbl_80022468:
    lwz r3, 0x8(r28)
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_80022480
    lwz r30, 0x0(r3)
    b lbl_80022494
lbl_80022480:
    lwz r3, 0xc(r28)
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_80022494
    lwz r30, 0x0(r3)
lbl_80022494:
    li r22, 0x0
lbl_80022498:
    lwz r3, 0x0(r26)
    lwz r23, 0xc(r3)
    b lbl_800224E4
lbl_800224A4:
    lwz r4, 0x0(r23)
    lwz r3, 0x0(r4)
    clrlwi. r0, r3, 31
    beq lbl_800224E0
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_800224E0
    mr r3, r29
    addi r5, r1, 0x8
    bl fn_800241D4
    lfs f0, 0xc(r1)
    fcmpo cr0, f28, f0
    cror eq, lt, eq
    bne lbl_800224E0
    lwz r30, 0x0(r23)
    fmr f28, f0
lbl_800224E0:
    lwz r23, 0xc(r23)
lbl_800224E4:
    cmplwi r23, 0x0
    bne lbl_800224A4
    addi r22, r22, 0x1
    addi r26, r26, 0x4
    cmpwi r22, 0x4
    blt lbl_80022498
    mr r3, r29
    mr r4, r30
    li r5, 0x0
    bl fn_80024168
    fmr f26, f1
    lfs f2, lbl_80278618(r2)
    li r3, 0x0
    li r4, 0x1
    fsubs f1, f28, f26
    fabs f0, f1
    fmr f28, f1
    frsp f0, f0
    fmuls f30, f2, f0
    bl fn_80053484
    mr r26, r3
    li r3, 0x0
    li r4, 0x2
    bl fn_80053484
    mr. r27, r3
    beq lbl_80022560
    lwz r3, 0x0(r27)
    clrlwi. r0, r3, 31
    beq lbl_80022578
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_80022578
lbl_80022560:
    cmplwi r27, 0x0
    beq lbl_800225D4
    lwz r3, 0x970(r26)
    lwz r0, 0x970(r27)
    cmplw r3, r0
    bne lbl_800225D4
lbl_80022578:
    li r0, 0xb
    addi r4, r29, 0x4
    li r6, 0x1
    mtctr r0
lbl_80022588:
    lwz r3, 0xa4(r4)
    cmplwi r3, 0x0
    beq lbl_800225C8
    lwz r5, 0x0(r3)
    rlwinm. r0, r5, 0, 7, 7
    bne lbl_800225C8
    clrlwi. r0, r5, 31
    beq lbl_800225C8
    lwz r3, 0x970(r3)
    lwz r0, 0x970(r26)
    cmplw r3, r0
    beq lbl_800225C8
    slwi r0, r6, 2
    add r3, r29, r0
    lwz r27, 0xa4(r3)
    b lbl_800225D4
lbl_800225C8:
    addi r4, r4, 0x4
    addi r6, r6, 0x1
    bdnz lbl_80022588
lbl_800225D4:
    mr r3, r29
    mr r4, r26
    mr r5, r27
    bl fn_8002432C
    mr r3, r29
    mr r4, r26
    addi r5, r1, 0x50
    bl fn_800241D4
    mr r22, r3
    mr r3, r29
    mr r4, r27
    addi r5, r1, 0x44
    bl fn_800241D4
    cmpwi r22, 0x0
    bne lbl_80022618
    cmpwi r3, 0x0
    beq lbl_80022C78
lbl_80022618:
    lfs f1, 0x54(r1)
    fcmpo cr0, f1, f26
    cror eq, gt, eq
    beq lbl_80022638
    lfs f0, 0x48(r1)
    fcmpo cr0, f0, f26
    cror eq, gt, eq
    bne lbl_80022654
lbl_80022638:
    fcmpo cr0, f1, f26
    bge lbl_80022644
    stfs f26, 0x54(r1)
lbl_80022644:
    lfs f0, 0x48(r1)
    fcmpo cr0, f0, f26
    bge lbl_80022654
    stfs f26, 0x48(r1)
lbl_80022654:
    lfs f1, 0x54(r1)
    addi r3, r1, 0x2c
    lfs f0, 0x48(r1)
    lfs f4, 0x50(r1)
    fsubs f2, f1, f0
    lfs f3, 0x44(r1)
    lfs f1, 0x58(r1)
    lfs f0, 0x4c(r1)
    fsubs f3, f4, f3
    stfs f2, 0x30(r1)
    fsubs f1, f1, f0
    lfs f0, lbl_802784F0(r2)
    stfs f3, 0x2c(r1)
    stfs f1, 0x34(r1)
    stfs f0, 0x30(r1)
    bl PSVECMag
    fmr f29, f1
lbl_80022698:
    lfd f0, lbl_802785A8(r2)
    fcmpo cr0, f29, f0
    blt lbl_800226B0
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80022784
lbl_800226B0:
    lfs f1, 0x50(r1)
    addi r3, r1, 0x2c
    lfs f0, 0x44(r1)
    lfs f3, 0x54(r1)
    lfs f2, 0x48(r1)
    fsubs f4, f1, f0
    lfs f1, 0x58(r1)
    lfs f0, 0x4c(r1)
    fsubs f2, f3, f2
    stfs f4, 0x2c(r1)
    fsubs f0, f1, f0
    stfs f2, 0x30(r1)
    stfs f0, 0x34(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80022724
    lfs f0, lbl_80278514(r2)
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
    b lbl_80022768
lbl_80022724:
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x2c
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x2c(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_80022768:
    lfs f0, 0xd8(r29)
    stfs f0, 0x14(r1)
    lfs f0, 0xdc(r29)
    stfs f0, 0x18(r1)
    lfs f0, 0xe0(r29)
    stfs f0, 0x1c(r1)
    b lbl_8002293C
lbl_80022784:
    lfs f1, 0x50(r1)
    addi r3, r1, 0x2c
    lfs f0, 0x44(r1)
    lfs f3, 0x54(r1)
    lfs f2, 0x48(r1)
    fsubs f4, f1, f0
    lfs f1, 0x58(r1)
    lfs f0, 0x4c(r1)
    fsubs f2, f3, f2
    stfs f4, 0x2c(r1)
    fsubs f0, f1, f0
    stfs f2, 0x30(r1)
    stfs f0, 0x34(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_800227F8
    lfs f0, lbl_80278514(r2)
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
    b lbl_8002283C
lbl_800227F8:
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x2c
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x2c(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8002283C:
    lfs f6, 0x28(r1)
    addi r3, r1, 0x14
    lfs f5, 0x30(r1)
    lfs f3, 0x2c(r1)
    lfs f7, 0x24(r1)
    fmuls f0, f6, f5
    lfs f2, 0x34(r1)
    lfs f4, 0x20(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x14(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_800228BC
    lfs f0, lbl_80278514(r2)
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
    b lbl_80022900
lbl_800228BC:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_80022900:
    lfs f1, 0xdc(r29)
    lfs f0, 0x18(r1)
    lfs f2, 0xd8(r29)
    fmuls f0, f1, f0
    lfs f1, 0x14(r1)
    lfs f4, 0xe0(r29)
    lfs f3, 0x1c(r1)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_802785B0(r2)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    bge lbl_8002293C
    lwz r0, 0x0(r29)
    xori r0, r0, 0x40
    stw r0, 0x0(r29)
lbl_8002293C:
    lfs f0, 0x14(r1)
    stfs f0, 0xd8(r29)
    lfs f0, 0x18(r1)
    stfs f0, 0xdc(r29)
    lfs f0, 0x1c(r1)
    stfs f0, 0xe0(r29)
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80022988
    lfs f2, 0x14(r1)
    lfs f3, lbl_80278510(r2)
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_80022988:
    lis r3, 0x4
    lwz r4, 0x0(r29)
    addi r0, r3, 0x200
    lwz r5, 0x48(r29)
    and. r0, r4, r0
    beq lbl_800229B4
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_800229B0
    li r5, 0x2aaa
    b lbl_800229B4
lbl_800229B0:
    li r5, 0x5555
lbl_800229B4:
    lis r3, 0x2
    addi r0, r3, 0x400
    and. r0, r4, r0
    beq lbl_800229D8
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_800229D4
    li r5, -0x2aaa
    b lbl_800229D8
lbl_800229D4:
    li r5, -0x5555
lbl_800229D8:
    cmpwi r5, 0x0
    beq lbl_80022A1C
    addi r0, r5, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x5c
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x14
    addi r3, r1, 0x5c
    mr r5, r4
    bl PSMTXMultVec
lbl_80022A1C:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_80022A44
    lwz r3, 0x4c(r29)
    cmpwi r3, 0x0
    beq lbl_80022A44
    lwz r0, 0x48(r29)
    add r0, r0, r3
    stw r0, 0x48(r29)
lbl_80022A44:
    lwz r3, 0x0(r29)
    rlwinm. r0, r3, 0, 3, 3
    beq lbl_80022A58
    lfs f0, lbl_8027861C(r2)
    fmuls f27, f27, f0
lbl_80022A58:
    cmplwi r26, 0x0
    beq lbl_80022AD4
    cmplwi r27, 0x0
    beq lbl_80022AD4
    lwz r0, 0x14c(r26)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_80022A80
    lwz r0, 0x14c(r27)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80022AA0
lbl_80022A80:
    lfd f1, lbl_80278568(r2)
    lfd f0, lbl_80278620(r2)
    fadd f3, f1, f27
    frsp f3, f3
    fcmpo cr0, f3, f0
    bge lbl_80022B04
    lfs f3, lbl_80278628(r2)
    b lbl_80022B04
lbl_80022AA0:
    lfd f1, lbl_80278568(r2)
    lfd f0, lbl_802785C8(r2)
    fadd f3, f1, f27
    frsp f3, f3
    fcmpo cr0, f3, f0
    bge lbl_80022ABC
    lfs f3, lbl_802785C0(r2)
lbl_80022ABC:
    lfd f0, lbl_802785D0(r2)
    fadd f0, f0, f30
    fcmpo cr0, f3, f0
    bge lbl_80022B04
    frsp f3, f0
    b lbl_80022B04
lbl_80022AD4:
    lfd f1, lbl_80278568(r2)
    lfd f0, lbl_802785C8(r2)
    fadd f3, f1, f27
    frsp f3, f3
    fcmpo cr0, f3, f0
    bge lbl_80022AF0
    lfs f3, lbl_802785C0(r2)
lbl_80022AF0:
    lfd f0, lbl_802785D0(r2)
    fadd f0, f0, f30
    fcmpo cr0, f3, f0
    bge lbl_80022B04
    frsp f3, f0
lbl_80022B04:
    lfs f0, 0x30(r29)
    fmr f6, f3
    rlwinm. r0, r3, 0, 21, 22
    fmuls f3, f3, f0
    beq lbl_80022B20
    lfs f0, 0x34(r29)
    fmuls f3, f3, f0
lbl_80022B20:
    lfs f2, 0x14(r1)
    lfs f0, 0x18(r1)
    lfs f1, 0x1c(r1)
    fmuls f5, f2, f3
    fmuls f2, f0, f3
    lfs f0, 0x38(r1)
    fmuls f1, f1, f3
    lfs f4, lbl_8027862C(r2)
    fadds f3, f5, f0
    stfs f5, 0x14(r1)
    lfd f0, lbl_802785C8(r2)
    fmuls f28, f28, f4
    stfs f2, 0x18(r1)
    lfs f2, 0x3c(r1)
    fcmpo cr0, f6, f0
    stfs f1, 0x1c(r1)
    lfs f1, 0x40(r1)
    stfs f3, 0xe4(r29)
    lfs f3, 0x18(r1)
    fadds f2, f3, f2
    stfs f2, 0xe8(r29)
    lfs f2, 0x1c(r1)
    fadds f1, f2, f1
    stfs f1, 0xec(r29)
    lfs f1, 0xe8(r29)
    fmuls f1, f1, f4
    stfs f1, 0xe8(r29)
    ble lbl_80022BE4
    fsub f2, f6, f0
    lfd f3, lbl_80278630(r2)
    lfd f1, lbl_80278638(r2)
    cmpwi r31, 0x0
    lfs f0, 0xe8(r29)
    fmul f2, f3, f2
    frsp f2, f2
    fmuls f2, f2, f4
    fmadd f0, f1, f2, f0
    frsp f0, f0
    stfs f0, 0xe8(r29)
    bne lbl_80022BD4
    lfs f1, lbl_80278640(r2)
    lfs f0, 0xf4(r29)
    fmadds f0, f1, f2, f0
    stfs f0, 0xf4(r29)
    b lbl_80022BE4
lbl_80022BD4:
    lfs f1, lbl_80278644(r2)
    lfs f0, 0xf4(r29)
    fmadds f0, f1, f2, f0
    stfs f0, 0xf4(r29)
lbl_80022BE4:
    lfd f1, lbl_802785E8(r2)
    lfd f0, lbl_802785A8(r2)
    fsub f28, f28, f1
    frsp f28, f28
    fcmpo cr0, f28, f0
    ble lbl_80022C38
    fsub f1, f28, f0
    lfd f2, lbl_80278648(r2)
    lfd f0, lbl_80278600(r2)
    fmul f2, f2, f1
    frsp f2, f2
    fcmpo cr0, f2, f0
    ble lbl_80022C1C
    lfs f2, lbl_802785F8(r2)
lbl_80022C1C:
    lfs f0, 0xe8(r29)
    lfs f1, lbl_80278650(r2)
    fadds f0, f0, f2
    stfs f0, 0xe8(r29)
    lfs f0, 0xf4(r29)
    fnmsubs f0, f1, f2, f0
    stfs f0, 0xf4(r29)
lbl_80022C38:
    lfs f0, 0xe8(r29)
    lfs f3, 0x38(r29)
    fsubs f2, f0, f26
    lfd f1, lbl_80278658(r2)
    lfd f0, lbl_80278660(r2)
    fmadds f2, f3, f2, f26
    fsub f1, f2, f1
    frsp f1, f1
    stfs f1, 0xe8(r29)
    lfs f1, 0xf4(r29)
    lfs f2, 0x3c(r29)
    fsubs f1, f1, f26
    fmadds f1, f2, f1, f26
    fsub f0, f1, f0
    frsp f0, f0
    stfs f0, 0xf4(r29)
lbl_80022C78:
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
    lmw r22, 0x98(r1)
    lwz r0, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_80022CBC() {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stfd f29, 0xd0(r1)
    psq_st f29, 0xd8(r1), 0, 0
    stfd f28, 0xc0(r1)
    psq_st f28, 0xc8(r1), 0, 0
    stw r31, 0xbc(r1)
    stw r30, 0xb8(r1)
    stw r29, 0xb4(r1)
    lis r4, lbl_802261D8@ha
    mr r31, r3
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0xa
    bne lbl_80022D18
    lwz r30, 0xa4(r31)
    lwz r29, 0xa8(r31)
    b lbl_80022D28
lbl_80022D18:
    cmpwi r0, 0xb
    bne lbl_80022D28
    lwz r30, 0x208(r3)
    lwz r29, 0x4c4(r3)
lbl_80022D28:
    mr r3, r31
    mr r4, r30
    mr r5, r29
    bl fn_80024168
    fmr f30, f1
    mr r3, r31
    mr r4, r30
    mr r5, r29
    bl fn_8002432C
    mr r3, r31
    mr r4, r30
    addi r5, r1, 0x68
    bl fn_800241D4
    mr r30, r3
    mr r3, r31
    mr r4, r29
    addi r5, r1, 0x5c
    bl fn_800241D4
    cmpwi r30, 0x0
    bne lbl_80022D80
    cmpwi r3, 0x0
    beq lbl_800236F8
lbl_80022D80:
    lfs f1, 0x6c(r1)
    fcmpo cr0, f1, f30
    cror eq, gt, eq
    beq lbl_80022DA0
    lfs f0, 0x60(r1)
    fcmpo cr0, f0, f30
    cror eq, gt, eq
    bne lbl_80022DBC
lbl_80022DA0:
    fcmpo cr0, f1, f30
    bge lbl_80022DAC
    stfs f30, 0x6c(r1)
lbl_80022DAC:
    lfs f0, 0x60(r1)
    fcmpo cr0, f0, f30
    bge lbl_80022DBC
    stfs f30, 0x60(r1)
lbl_80022DBC:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_80022E0C
    lfs f4, 0x5c(r1)
    lfs f1, 0x68(r1)
    lfs f5, 0x60(r1)
    lfs f0, 0x6c(r1)
    fsubs f2, f1, f4
    lfs f3, lbl_80278588(r2)
    fsubs f1, f0, f5
    lfs f6, 0x64(r1)
    lfs f0, 0x70(r1)
    fmadds f2, f3, f2, f4
    fsubs f0, f0, f6
    fmadds f1, f3, f1, f5
    stfs f2, 0x50(r1)
    fmadds f0, f3, f0, f6
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    b lbl_80022F30
lbl_80022E0C:
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_80022E58
    lfs f4, 0x5c(r1)
    lfs f1, 0x68(r1)
    lfs f5, 0x60(r1)
    lfs f0, 0x6c(r1)
    fsubs f2, f1, f4
    lfs f3, lbl_8027858C(r2)
    fsubs f1, f0, f5
    lfs f6, 0x64(r1)
    lfs f0, 0x70(r1)
    fmadds f2, f3, f2, f4
    fsubs f0, f0, f6
    fmadds f1, f3, f1, f5
    stfs f2, 0x50(r1)
    fmadds f0, f3, f0, f6
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    b lbl_80022F30
lbl_80022E58:
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_80022EA4
    lfs f4, 0x5c(r1)
    lfs f1, 0x68(r1)
    lfs f5, 0x60(r1)
    lfs f0, 0x6c(r1)
    fsubs f2, f1, f4
    lfs f3, lbl_80278540(r2)
    fsubs f1, f0, f5
    lfs f6, 0x64(r1)
    lfs f0, 0x70(r1)
    fmadds f2, f3, f2, f4
    fsubs f0, f0, f6
    fmadds f1, f3, f1, f5
    stfs f2, 0x50(r1)
    fmadds f0, f3, f0, f6
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    b lbl_80022F30
lbl_80022EA4:
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_80022EF0
    lfs f4, 0x5c(r1)
    lfs f1, 0x68(r1)
    lfs f5, 0x60(r1)
    lfs f0, 0x6c(r1)
    fsubs f2, f1, f4
    lfs f3, lbl_80278544(r2)
    fsubs f1, f0, f5
    lfs f6, 0x64(r1)
    lfs f0, 0x70(r1)
    fmadds f2, f3, f2, f4
    fsubs f0, f0, f6
    fmadds f1, f3, f1, f5
    stfs f2, 0x50(r1)
    fmadds f0, f3, f0, f6
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    b lbl_80022F30
lbl_80022EF0:
    lfs f4, 0x5c(r1)
    lfs f1, 0x68(r1)
    lfs f5, 0x60(r1)
    lfs f0, 0x6c(r1)
    fsubs f2, f1, f4
    lfs f3, lbl_80278520(r2)
    fsubs f1, f0, f5
    lfs f6, 0x64(r1)
    lfs f0, 0x70(r1)
    fmadds f2, f3, f2, f4
    fsubs f0, f0, f6
    fmadds f1, f3, f1, f5
    stfs f2, 0x50(r1)
    fmadds f0, f3, f0, f6
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
lbl_80022F30:
    lfs f0, 0x50(r1)
    lfs f1, 0x54(r1)
    stfs f0, 0xf0(r31)
    lfs f0, 0x58(r1)
    stfs f1, 0xf4(r31)
    stfs f0, 0xf8(r31)
    lwz r0, 0x14(r31)
    cmpwi r0, 0x2
    beq lbl_80023128
    bge lbl_80023134
    cmpwi r0, 0x1
    bge lbl_80022F64
    b lbl_80023134
lbl_80022F64:
    lis r3, lbl_802261D8@ha
    lis r4, 0x8889
    addi r5, r3, lbl_802261D8@l
    lis r3, 0x6666
    lwz r5, 0x221c(r5)
    subi r4, r4, 0x7777
    addi r0, r3, 0x6667
    lwz r3, 0x14(r5)
    mulhw r4, r4, r3
    add r3, r4, r3
    srawi r3, r3, 5
    srwi r4, r3, 31
    add r4, r3, r4
    mulhw r0, r0, r4
    srawi r0, r0, 3
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0x14
    subf r0, r0, r4
    cmpwi r0, 0x9
    bgt lbl_80023070
    lfs f1, 0x5c(r1)
    addi r3, r1, 0x20
    lfs f0, 0x68(r1)
    mr r4, r3
    lfs f3, 0x60(r1)
    lfs f2, 0x6c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x64(r1)
    lfs f0, 0x70(r1)
    fsubs f2, f3, f2
    stfs f4, 0x20(r1)
    fsubs f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    bl PSVECNormalize
    lfs f3, 0x50(r1)
    addi r3, r1, 0x14
    lfs f2, 0x5c(r1)
    lfs f1, 0x58(r1)
    lfs f0, 0x64(r1)
    fsubs f3, f3, f2
    lfs f2, lbl_802784F0(r2)
    fsubs f0, f1, f0
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfd f0, lbl_80278568(r2)
    lfs f4, 0x20(r1)
    fadd f5, f1, f0
    lfs f2, 0x28(r1)
    lfs f3, 0x24(r1)
    lfs f1, 0x50(r1)
    frsp f5, f5
    lfs f0, 0x58(r1)
    fmuls f4, f4, f5
    fmuls f2, f2, f5
    fmuls f3, f3, f5
    fadds f1, f1, f4
    stfs f4, 0x14(r1)
    fadds f0, f0, f2
    stfs f3, 0x18(r1)
    stfs f2, 0x1c(r1)
    stfs f1, 0x50(r1)
    stfs f0, 0x58(r1)
    b lbl_80023134
lbl_80023070:
    lfs f1, 0x68(r1)
    addi r3, r1, 0x20
    lfs f0, 0x5c(r1)
    mr r4, r3
    lfs f3, 0x6c(r1)
    lfs f2, 0x60(r1)
    fsubs f4, f1, f0
    lfs f1, 0x70(r1)
    lfs f0, 0x64(r1)
    fsubs f2, f3, f2
    stfs f4, 0x20(r1)
    fsubs f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    bl PSVECNormalize
    lfs f3, 0x50(r1)
    addi r3, r1, 0x8
    lfs f2, 0x68(r1)
    lfs f1, 0x58(r1)
    lfs f0, 0x70(r1)
    fsubs f3, f3, f2
    lfs f2, lbl_802784F0(r2)
    fsubs f0, f1, f0
    stfs f3, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfd f0, lbl_80278568(r2)
    lfs f4, 0x20(r1)
    fadd f5, f1, f0
    lfs f2, 0x28(r1)
    lfs f3, 0x24(r1)
    lfs f1, 0x50(r1)
    frsp f5, f5
    lfs f0, 0x58(r1)
    fmuls f4, f4, f5
    fmuls f2, f2, f5
    fmuls f3, f3, f5
    fadds f1, f1, f4
    stfs f4, 0x8(r1)
    fadds f0, f0, f2
    stfs f3, 0xc(r1)
    stfs f2, 0x10(r1)
    stfs f1, 0x50(r1)
    stfs f0, 0x58(r1)
    b lbl_80023134
lbl_80023128:
    lwz r3, 0x48(r31)
    addi r0, r3, 0x5b
    stw r0, 0x48(r31)
lbl_80023134:
    lfs f1, 0x6c(r1)
    addi r3, r1, 0x44
    lfs f0, 0x60(r1)
    lfs f3, 0x68(r1)
    fsubs f2, f1, f0
    lfs f0, 0x5c(r1)
    lfs f1, 0x70(r1)
    lfs f4, lbl_802784F0(r2)
    fsubs f3, f3, f0
    lfs f0, 0x64(r1)
    stfs f2, 0x48(r1)
    fsubs f0, f1, f0
    lfs f1, lbl_80278514(r2)
    stfs f4, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f4, 0x40(r1)
    stfs f3, 0x44(r1)
    stfs f0, 0x4c(r1)
    stfs f4, 0x48(r1)
    bl PSVECMag
    lfs f0, 0x6c(r1)
    fmr f31, f1
    lfs f1, 0x60(r1)
    fcmpo cr0, f0, f1
    ble lbl_800231A0
    fsubs f29, f0, f30
    b lbl_800231A4
lbl_800231A0:
    fsubs f29, f1, f30
lbl_800231A4:
    fabs f2, f29
    lfd f0, lbl_802785A8(r2)
    lfs f1, lbl_80278618(r2)
    fcmpo cr0, f31, f0
    frsp f0, f2
    fmuls f28, f1, f0
    blt lbl_800231CC
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800232A0
lbl_800231CC:
    lfs f1, 0x68(r1)
    addi r3, r1, 0x44
    lfs f0, 0x5c(r1)
    lfs f3, 0x6c(r1)
    lfs f2, 0x60(r1)
    fsubs f4, f1, f0
    lfs f1, 0x70(r1)
    lfs f0, 0x64(r1)
    fsubs f2, f3, f2
    stfs f4, 0x44(r1)
    fsubs f0, f1, f0
    stfs f2, 0x48(r1)
    stfs f0, 0x4c(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80023240
    lfs f0, lbl_80278514(r2)
    lfs f2, 0x44(r1)
    fdivs f3, f0, f1
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    b lbl_80023284
lbl_80023240:
    lfs f1, 0x44(r1)
    addi r3, r1, 0x44
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x44(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
    lfs f2, 0x44(r1)
    fdivs f3, f0, f1
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
lbl_80023284:
    lfs f0, 0xd8(r31)
    stfs f0, 0x2c(r1)
    lfs f0, 0xdc(r31)
    stfs f0, 0x30(r1)
    lfs f0, 0xe0(r31)
    stfs f0, 0x34(r1)
    b lbl_80023458
lbl_800232A0:
    lfs f1, 0x68(r1)
    addi r3, r1, 0x44
    lfs f0, 0x5c(r1)
    lfs f3, 0x6c(r1)
    lfs f2, 0x60(r1)
    fsubs f4, f1, f0
    lfs f1, 0x70(r1)
    lfs f0, 0x64(r1)
    fsubs f2, f3, f2
    stfs f4, 0x44(r1)
    fsubs f0, f1, f0
    stfs f2, 0x48(r1)
    stfs f0, 0x4c(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80023314
    lfs f0, lbl_80278514(r2)
    lfs f2, 0x44(r1)
    fdivs f3, f0, f1
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    b lbl_80023358
lbl_80023314:
    lfs f1, 0x44(r1)
    addi r3, r1, 0x44
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x44(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
    lfs f2, 0x44(r1)
    fdivs f3, f0, f1
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
lbl_80023358:
    lfs f6, 0x40(r1)
    addi r3, r1, 0x2c
    lfs f5, 0x48(r1)
    lfs f3, 0x44(r1)
    lfs f7, 0x3c(r1)
    fmuls f0, f6, f5
    lfs f2, 0x4c(r1)
    lfs f4, 0x38(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x2c(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x34(r1)
    stfs f0, 0x30(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_800233D8
    lfs f0, lbl_80278514(r2)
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
    b lbl_8002341C
lbl_800233D8:
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x2c
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x2c(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_8002341C:
    lfs f1, 0xdc(r31)
    lfs f0, 0x30(r1)
    lfs f2, 0xd8(r31)
    fmuls f0, f1, f0
    lfs f1, 0x2c(r1)
    lfs f4, 0xe0(r31)
    lfs f3, 0x34(r1)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_802785B0(r2)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    bge lbl_80023458
    lwz r0, 0x0(r31)
    xori r0, r0, 0x40
    stw r0, 0x0(r31)
lbl_80023458:
    lfs f0, 0x2c(r1)
    stfs f0, 0xd8(r31)
    lfs f0, 0x30(r1)
    stfs f0, 0xdc(r31)
    lfs f0, 0x34(r1)
    stfs f0, 0xe0(r31)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800234A4
    lfs f2, 0x2c(r1)
    lfs f3, lbl_80278510(r2)
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
lbl_800234A4:
    lis r3, 0x4
    lwz r4, 0x0(r31)
    addi r0, r3, 0x200
    lwz r5, 0x48(r31)
    and. r0, r4, r0
    beq lbl_800234D0
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_800234CC
    li r5, 0x2aaa
    b lbl_800234D0
lbl_800234CC:
    li r5, 0x5555
lbl_800234D0:
    lis r3, 0x2
    addi r0, r3, 0x400
    and. r0, r4, r0
    beq lbl_800234F4
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_800234F0
    li r5, -0x2aaa
    b lbl_800234F4
lbl_800234F0:
    li r5, -0x5555
lbl_800234F4:
    cmpwi r5, 0x0
    beq lbl_80023538
    addi r0, r5, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x74
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x2c
    addi r3, r1, 0x74
    mr r5, r4
    bl PSMTXMultVec
lbl_80023538:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_80023560
    lwz r3, 0x4c(r31)
    cmpwi r3, 0x0
    beq lbl_80023560
    lwz r0, 0x48(r31)
    add r0, r0, r3
    stw r0, 0x48(r31)
lbl_80023560:
    lfd f1, lbl_80278568(r2)
    lfd f0, lbl_802785C8(r2)
    fadd f3, f1, f31
    frsp f3, f3
    fcmpo cr0, f3, f0
    bge lbl_8002357C
    lfs f3, lbl_802785C0(r2)
lbl_8002357C:
    lfd f0, lbl_802785D0(r2)
    fadd f0, f0, f28
    fcmpo cr0, f3, f0
    bge lbl_80023590
    frsp f3, f0
lbl_80023590:
    lwz r0, 0x14(r31)
    fmr f6, f3
    cmpwi r0, 0x2
    beq lbl_800235BC
    bge lbl_800235C4
    cmpwi r0, 0x1
    bge lbl_800235B0
    b lbl_800235C4
lbl_800235B0:
    lfs f0, lbl_80278588(r2)
    fmuls f3, f3, f0
    b lbl_800235C4
lbl_800235BC:
    lfs f0, 0x30(r31)
    fmuls f3, f3, f0
lbl_800235C4:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 21, 22
    beq lbl_800235D8
    lfs f0, 0x34(r31)
    fmuls f3, f3, f0
lbl_800235D8:
    lfs f2, 0x2c(r1)
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f5, f1, f3
    lfs f1, 0x50(r1)
    fmuls f4, f0, f3
    lfd f0, lbl_802785C8(r2)
    fadds f3, f2, f1
    stfs f2, 0x2c(r1)
    lfs f2, 0x54(r1)
    fcmpo cr0, f6, f0
    stfs f5, 0x30(r1)
    lfs f1, 0x58(r1)
    stfs f4, 0x34(r1)
    stfs f3, 0xe4(r31)
    lfs f3, 0x30(r1)
    fadds f2, f3, f2
    stfs f2, 0xe8(r31)
    lfs f2, 0x34(r1)
    fadds f1, f2, f1
    stfs f1, 0xec(r31)
    ble lbl_8002365C
    fsub f1, f6, f0
    lfd f2, lbl_80278630(r2)
    lfs f0, 0xe8(r31)
    fmul f1, f2, f1
    frsp f1, f1
    fadds f0, f0, f1
    stfs f0, 0xe8(r31)
    lfs f0, 0xf4(r31)
    fadds f0, f0, f1
    stfs f0, 0xf4(r31)
lbl_8002365C:
    lfd f1, lbl_802785E8(r2)
    lfd f0, lbl_802785A8(r2)
    fsub f29, f29, f1
    frsp f29, f29
    fcmpo cr0, f29, f0
    ble lbl_800236B0
    fsub f1, f29, f0
    lfd f2, lbl_80278648(r2)
    lfd f0, lbl_80278600(r2)
    fmul f2, f2, f1
    frsp f2, f2
    fcmpo cr0, f2, f0
    ble lbl_80023694
    lfs f2, lbl_802785F8(r2)
lbl_80023694:
    lfs f0, 0xe8(r31)
    lfs f1, lbl_8027862C(r2)
    fadds f0, f0, f2
    stfs f0, 0xe8(r31)
    lfs f0, 0xf4(r31)
    fnmsubs f0, f1, f2, f0
    stfs f0, 0xf4(r31)
lbl_800236B0:
    lfs f0, 0xe8(r31)
    lfs f1, 0x38(r31)
    fsubs f0, f0, f30
    lfd f2, lbl_80278610(r2)
    fmadds f0, f1, f0, f30
    fsub f0, f0, f2
    frsp f0, f0
    stfs f0, 0xe8(r31)
    lfs f0, 0xf4(r31)
    lfs f1, 0x3c(r31)
    fsubs f0, f0, f30
    fmadds f0, f1, f0, f30
    fsub f0, f0, f2
    frsp f0, f0
    stfs f0, 0xf4(r31)
    lwz r0, 0x0(r31)
    oris r0, r0, 0x80
    stw r0, 0x0(r31)
lbl_800236F8:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    psq_l f29, 0xd8(r1), 0, 0
    lfd f29, 0xd0(r1)
    psq_l f28, 0xc8(r1), 0, 0
    lfd f28, 0xc0(r1)
    lwz r31, 0xbc(r1)
    lwz r30, 0xb8(r1)
    lwz r0, 0x104(r1)
    lwz r29, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_80023734() {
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
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    mr r31, r3
    li r3, 0x0
    li r4, 0x1
    bl fn_80053484
    mr r0, r3
    mr r3, r31
    mr r30, r0
    li r5, 0x0
    mr r4, r30
    bl fn_80024168
    fmr f31, f1
    mr r3, r31
    mr r4, r30
    li r5, 0x0
    bl fn_8002432C
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800237D4
    rlwinm r0, r3, 0, 24, 22
    mr r3, r31
    stw r0, 0x0(r31)
    li r4, 0x0
    bl fn_80020444
    lfs f0, lbl_80278514(r2)
    li r0, 0x0
    stfs f0, 0x38(r31)
    stw r0, 0x48(r31)
lbl_800237D4:
    mr r3, r31
    mr r4, r30
    addi r5, r1, 0x44
    bl fn_800241D4
    mr r30, r3
    mr r3, r31
    addi r5, r1, 0x38
    li r4, 0x0
    bl fn_800241D4
    cmpwi r30, 0x0
    bne lbl_80023808
    cmpwi r3, 0x0
    beq lbl_80023F50
lbl_80023808:
    li r3, 0x0
    bl fn_80062050
    lfs f1, 0xc(r3)
    li r3, 0x0
    lfs f0, 0x48(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    bl fn_80062050
    lfs f1, 0x48(r1)
    lfs f0, 0x3c(r1)
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x20
    fsubs f2, f1, f0
    lfs f0, 0x4c(r1)
    lfs f4, 0x44(r1)
    lfs f3, 0x38(r1)
    fsubs f1, f0, f5
    stfs f2, 0x24(r1)
    fsubs f2, f4, f3
    lfs f0, lbl_802784F0(r2)
    stfs f5, 0x40(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x28(r1)
    stfs f0, 0x24(r1)
    bl PSVECMag
    lfd f0, lbl_802785A8(r2)
    fcmpo cr0, f1, f0
    ble lbl_800238F4
    li r3, 0x0
    bl fn_80062050
    lfs f2, 0xc(r3)
    li r3, 0x0
    lfs f1, 0x44(r1)
    lfs f0, lbl_802784F0(r2)
    fsubs f1, f2, f1
    stfs f0, 0x3c(r1)
    stfs f1, 0x38(r1)
    bl fn_80062050
    lfs f1, 0x2c(r3)
    addi r3, r1, 0x38
    lfs f0, 0x4c(r1)
    mr r4, r3
    fsubs f0, f1, f0
    stfs f0, 0x40(r1)
    bl PSVECNormalize
    addi r3, r1, 0x38
    lfs f1, lbl_80278668(r2)
    mr r4, r3
    bl PSQUATScale
    lfs f3, 0x44(r1)
    lfs f2, 0x38(r1)
    lfs f1, 0x4c(r1)
    lfs f0, 0x40(r1)
    fadds f3, f3, f2
    lfs f2, 0x48(r1)
    fadds f0, f1, f0
    stfs f3, 0x38(r1)
    stfs f2, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_800238F4:
    lfs f1, 0x48(r1)
    fcmpo cr0, f1, f31
    cror eq, gt, eq
    beq lbl_80023914
    lfs f0, 0x3c(r1)
    fcmpo cr0, f0, f31
    cror eq, gt, eq
    bne lbl_80023930
lbl_80023914:
    fcmpo cr0, f1, f31
    bge lbl_80023920
    stfs f31, 0x48(r1)
lbl_80023920:
    lfs f0, 0x3c(r1)
    fcmpo cr0, f0, f31
    bge lbl_80023930
    stfs f31, 0x3c(r1)
lbl_80023930:
    lfs f4, 0x38(r1)
    addi r3, r1, 0x20
    lfs f1, 0x44(r1)
    lfs f5, 0x3c(r1)
    lfs f0, 0x48(r1)
    fsubs f2, f1, f4
    lfs f3, lbl_80278520(r2)
    fsubs f1, f0, f5
    lfs f7, 0x40(r1)
    lfs f0, 0x4c(r1)
    fmadds f2, f3, f2, f4
    lfs f6, lbl_802784F0(r2)
    fsubs f0, f0, f7
    fmadds f8, f3, f1, f5
    stfs f2, 0xf0(r31)
    lfs f5, lbl_80278514(r2)
    fmadds f7, f3, f0, f7
    stfs f2, 0x2c(r1)
    stfs f8, 0xf4(r31)
    stfs f7, 0xf8(r31)
    lfs f1, 0x48(r1)
    lfs f0, 0x3c(r1)
    lfs f4, 0x44(r1)
    fsubs f2, f1, f0
    lfs f3, 0x38(r1)
    lfs f1, 0x4c(r1)
    lfs f0, 0x40(r1)
    fsubs f3, f4, f3
    stfs f2, 0x24(r1)
    fsubs f0, f1, f0
    stfs f8, 0x30(r1)
    stfs f7, 0x34(r1)
    stfs f6, 0x14(r1)
    stfs f5, 0x18(r1)
    stfs f6, 0x1c(r1)
    stfs f3, 0x20(r1)
    stfs f0, 0x28(r1)
    stfs f6, 0x24(r1)
    bl PSVECMag
    lfd f0, lbl_80278670(r2)
    fmr f30, f1
    fcmpo cr0, f0, f1
    bge lbl_800239E0
    lfs f30, lbl_8027866C(r2)
lbl_800239E0:
    lfs f0, 0x48(r1)
    lfs f1, 0x3c(r1)
    fcmpo cr0, f0, f1
    ble lbl_800239F8
    fsubs f29, f0, f31
    b lbl_800239FC
lbl_800239F8:
    fsubs f29, f1, f31
lbl_800239FC:
    fabs f2, f29
    lfd f0, lbl_802785A8(r2)
    lfd f1, lbl_80278590(r2)
    fcmpo cr0, f30, f0
    frsp f0, f2
    fmul f28, f1, f0
    frsp f28, f28
    blt lbl_80023A28
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80023AFC
lbl_80023A28:
    lfs f1, 0x44(r1)
    addi r3, r1, 0x20
    lfs f0, 0x38(r1)
    lfs f3, 0x48(r1)
    lfs f2, 0x3c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x4c(r1)
    lfs f0, 0x40(r1)
    fsubs f2, f3, f2
    stfs f4, 0x20(r1)
    fsubs f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80023A9C
    lfs f0, lbl_80278514(r2)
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
    b lbl_80023AE0
lbl_80023A9C:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_80023AE0:
    lfs f0, 0xd8(r31)
    stfs f0, 0x8(r1)
    lfs f0, 0xdc(r31)
    stfs f0, 0xc(r1)
    lfs f0, 0xe0(r31)
    stfs f0, 0x10(r1)
    b lbl_80023CB4
lbl_80023AFC:
    lfs f1, 0x44(r1)
    addi r3, r1, 0x20
    lfs f0, 0x38(r1)
    lfs f3, 0x48(r1)
    lfs f2, 0x3c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x4c(r1)
    lfs f0, 0x40(r1)
    fsubs f2, f3, f2
    stfs f4, 0x20(r1)
    fsubs f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80023B70
    lfs f0, lbl_80278514(r2)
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
    b lbl_80023BB4
lbl_80023B70:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_80023BB4:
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
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80023C34
    lfs f0, lbl_80278514(r2)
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
    b lbl_80023C78
lbl_80023C34:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_80023C78:
    lfs f1, 0xdc(r31)
    lfs f0, 0xc(r1)
    lfs f2, 0xd8(r31)
    fmuls f0, f1, f0
    lfs f1, 0x8(r1)
    lfs f4, 0xe0(r31)
    lfs f3, 0x10(r1)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_802785B0(r2)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    bge lbl_80023CB4
    lwz r0, 0x0(r31)
    xori r0, r0, 0x40
    stw r0, 0x0(r31)
lbl_80023CB4:
    lfs f0, 0x8(r1)
    stfs f0, 0xd8(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xdc(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xe0(r31)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80023D00
    lfs f2, 0x8(r1)
    lfs f3, lbl_80278510(r2)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_80023D00:
    lis r3, 0x4
    lwz r4, 0x0(r31)
    addi r0, r3, 0x200
    lwz r5, 0x48(r31)
    and. r0, r4, r0
    beq lbl_80023D2C
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_80023D28
    li r5, 0x2aaa
    b lbl_80023D2C
lbl_80023D28:
    li r5, 0x5555
lbl_80023D2C:
    lis r3, 0x2
    addi r0, r3, 0x400
    and. r0, r4, r0
    beq lbl_80023D50
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_80023D4C
    li r5, -0x2aaa
    b lbl_80023D50
lbl_80023D4C:
    li r5, -0x5555
lbl_80023D50:
    cmpwi r5, 0x0
    beq lbl_80023D94
    addi r0, r5, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x50
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x8
    addi r3, r1, 0x50
    mr r5, r4
    bl PSMTXMultVec
lbl_80023D94:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_80023DBC
    lwz r3, 0x4c(r31)
    cmpwi r3, 0x0
    beq lbl_80023DBC
    lwz r0, 0x48(r31)
    add r0, r0, r3
    stw r0, 0x48(r31)
lbl_80023DBC:
    lfd f1, lbl_80278568(r2)
    lfd f0, lbl_802785C8(r2)
    fadd f3, f1, f30
    frsp f3, f3
    fcmpo cr0, f3, f0
    bge lbl_80023DD8
    lfs f3, lbl_802785C0(r2)
lbl_80023DD8:
    lfd f0, lbl_802785D0(r2)
    fadd f0, f0, f28
    fcmpo cr0, f3, f0
    bge lbl_80023DEC
    frsp f3, f0
lbl_80023DEC:
    lwz r0, 0x0(r31)
    fmr f6, f3
    lfs f0, lbl_80278678(r2)
    rlwinm. r0, r0, 0, 21, 22
    fmuls f3, f3, f0
    beq lbl_80023E0C
    lfs f0, 0x34(r31)
    fmuls f3, f3, f0
lbl_80023E0C:
    lfs f2, 0x8(r1)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f5, f1, f3
    lfs f1, 0x2c(r1)
    fmuls f4, f0, f3
    lfd f0, lbl_802785C8(r2)
    fadds f3, f2, f1
    stfs f2, 0x8(r1)
    lfs f2, 0x30(r1)
    fcmpo cr0, f6, f0
    stfs f5, 0xc(r1)
    lfs f1, 0x34(r1)
    stfs f4, 0x10(r1)
    stfs f3, 0xe4(r31)
    lfs f3, 0xc(r1)
    fadds f2, f3, f2
    stfs f2, 0xe8(r31)
    lfs f2, 0x10(r1)
    fadds f1, f2, f1
    stfs f1, 0xec(r31)
    ble lbl_80023E90
    fsub f1, f6, f0
    lfd f2, lbl_802785E0(r2)
    lfs f0, 0xe8(r31)
    fmul f1, f2, f1
    frsp f1, f1
    fadds f0, f0, f1
    stfs f0, 0xe8(r31)
    lfs f0, 0xf4(r31)
    fadds f0, f0, f1
    stfs f0, 0xf4(r31)
lbl_80023E90:
    lfd f1, lbl_802785E8(r2)
    lfd f0, lbl_802785A8(r2)
    fsub f29, f29, f1
    frsp f29, f29
    fcmpo cr0, f29, f0
    ble lbl_80023EE8
    fsub f1, f29, f0
    lfd f2, lbl_802785F0(r2)
    lfd f0, lbl_80278600(r2)
    fmul f2, f2, f1
    frsp f2, f2
    fcmpo cr0, f2, f0
    ble lbl_80023EC8
    lfs f2, lbl_802785F8(r2)
lbl_80023EC8:
    lfs f0, 0xe8(r31)
    lfd f1, lbl_80278608(r2)
    fadds f0, f0, f2
    stfs f0, 0xe8(r31)
    lfs f0, 0xf4(r31)
    fnmsub f0, f1, f2, f0
    frsp f0, f0
    stfs f0, 0xf4(r31)
lbl_80023EE8:
    lfs f0, 0xe8(r31)
    lis r3, lbl_802261D8@ha
    lfs f1, 0x38(r31)
    addi r3, r3, lbl_802261D8@l
    fsubs f0, f0, f31
    lfd f2, lbl_80278610(r2)
    fmadds f0, f1, f0, f31
    fsub f0, f0, f2
    frsp f0, f0
    stfs f0, 0xe8(r31)
    lfs f0, 0xf4(r31)
    lfs f1, 0x3c(r31)
    fsubs f0, f0, f31
    fmadds f0, f1, f0, f31
    fsub f0, f0, f2
    frsp f0, f0
    stfs f0, 0xf4(r31)
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80023F44
    lwz r0, 0x0(r31)
    oris r0, r0, 0x100
    stw r0, 0x0(r31)
lbl_80023F44:
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 7, 5
    stw r0, 0x0(r31)
lbl_80023F50:
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    psq_l f29, 0xa8(r1), 0, 0
    lfd f29, 0xa0(r1)
    psq_l f28, 0x98(r1), 0, 0
    lfd f28, 0x90(r1)
    lwz r31, 0x8c(r1)
    lwz r0, 0xd4(r1)
    lwz r30, 0x88(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_80023F88() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stmw r21, 0x24(r1)
    mr r22, r4
    mr r23, r5
    li r3, 0x0
    bl fn_80062050
    li r3, 0x0
    bl fn_80062090
    li r3, 0x0
    bl fn_80062050
    lis r3, lbl_802261C8@ha
    lfs f31, lbl_8027867C(r2)
    addi r30, r3, lbl_802261C8@l
    li r29, 0x0
    li r28, 0x0
    li r27, 0x0
    li r21, 0x0
lbl_80023FDC:
    lwz r3, 0x0(r30)
    lwz r25, 0xc(r3)
    b lbl_800240B8
lbl_80023FE8:
    lwz r3, 0x0(r25)
    lwz r3, 0x0(r3)
    clrlwi. r0, r3, 31
    beq lbl_800240B4
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_800240B4
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_800240B4
    lis r3, lbl_802261C8@ha
    mr r26, r27
    addi r0, r3, lbl_802261C8@l
    add r31, r0, r21
    b lbl_800240AC
lbl_8002401C:
    cmpw r27, r26
    beq lbl_800240A4
    lwz r3, 0x0(r31)
    lwz r24, 0xc(r3)
    b lbl_8002409C
lbl_80024030:
    lwz r3, 0x0(r24)
    lwz r3, 0x0(r3)
    clrlwi. r0, r3, 31
    beq lbl_80024098
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_80024098
    lwz r3, 0x0(r25)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80024098
    lwz r3, 0x110(r3)
    mr r4, r22
    bl movement_set_chr
    lwz r3, 0x0(r24)
    mr r4, r23
    lwz r3, 0x110(r3)
    bl movement_set_chr
    mr r3, r22
    mr r4, r23
    bl PSVECDistance
    fcmpo cr0, f31, f1
    cror eq, gt, eq
    bne lbl_80024098
    fmr f31, f1
    lwz r29, 0x0(r25)
    lwz r28, 0x0(r24)
lbl_80024098:
    lwz r24, 0xc(r24)
lbl_8002409C:
    cmplwi r24, 0x0
    bne lbl_80024030
lbl_800240A4:
    addi r31, r31, 0x4
    addi r26, r26, 0x1
lbl_800240AC:
    cmpwi r26, 0x4
    blt lbl_8002401C
lbl_800240B4:
    lwz r25, 0xc(r25)
lbl_800240B8:
    cmplwi r25, 0x0
    bne lbl_80023FE8
    addi r27, r27, 0x1
    addi r21, r21, 0x4
    cmpwi r27, 0x4
    addi r30, r30, 0x4
    blt lbl_80023FDC
    cmplwi r29, 0x0
    beq lbl_800240E4
    cmplwi r28, 0x0
    bne lbl_800240EC
lbl_800240E4:
    lfs f1, lbl_802784F0(r2)
    b lbl_8002414C
lbl_800240EC:
    lwz r3, 0x110(r29)
    mr r4, r22
    bl movement_set_chr
    lwz r3, 0x110(r28)
    mr r4, r23
    bl movement_set_chr
    lfs f2, lbl_802784F0(r2)
    addi r3, r1, 0x8
    stfs f2, 0x4(r23)
    stfs f2, 0x4(r22)
    lfs f1, 0x0(r22)
    lfs f0, 0x0(r23)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x4(r22)
    lfs f0, 0x4(r23)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x8(r22)
    lfs f0, 0x8(r23)
    fsubs f0, f1, f0
    stfs f2, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSVECMag
lbl_8002414C:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    lmw r21, 0x24(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80024168() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    bl fn_80062090
    cmplwi r30, 0x0
    beq lbl_800241A4
    lfs f0, 0x174(r30)
    fcmpo cr0, f1, f0
    bge lbl_800241A4
    fmr f1, f0
lbl_800241A4:
    cmplwi r31, 0x0
    beq lbl_800241BC
    lfs f0, 0x174(r31)
    fcmpo cr0, f1, f0
    bge lbl_800241BC
    fmr f1, f0
lbl_800241BC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800241D4() {
    nofralloc
    stwu r1, -0x20(r1)
    cmplwi r4, 0x0
    lfs f1, lbl_802784F0(r2)
    lfs f0, lbl_80278680(r2)
    stfs f1, 0x0(r5)
    stfs f0, 0x4(r5)
    stfs f1, 0x8(r5)
    bne lbl_800241FC
    li r3, 0x0
    b lbl_80024324
lbl_800241FC:
    lwz r0, 0x110(r4)
    cmplwi r0, 0x0
    bne lbl_80024210
    li r3, 0x0
    b lbl_80024324
lbl_80024210:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 10, 10
    beq lbl_80024250
    lfs f0, 0x19c(r4)
    li r3, 0x1
    lfd f1, lbl_802785E8(r2)
    stfs f0, 0x0(r5)
    lfs f0, 0x1a0(r4)
    stfs f0, 0x4(r5)
    lfs f0, 0x1a4(r4)
    stfs f0, 0x8(r5)
    lfs f0, 0x174(r4)
    fadd f0, f1, f0
    frsp f0, f0
    stfs f0, 0x4(r5)
    b lbl_80024324
lbl_80024250:
    lfd f3, lbl_802785E8(r2)
    lfs f0, 0x174(r4)
    fadd f0, f3, f0
    frsp f0, f0
    stfs f0, 0x4(r5)
    lwz r3, 0x110(r4)
    lwz r0, 0x128(r4)
    lwz r3, 0x3c(r3)
    andis. r0, r0, 0x4010
    lwz r3, 0x2c4(r3)
    lfs f2, 0x50(r3)
    lfs f1, 0x60(r3)
    lfs f0, 0x70(r3)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    beq lbl_800242C0
    stfs f2, 0x0(r5)
    stfs f1, 0x4(r5)
    stfs f0, 0x8(r5)
    lfs f0, 0x174(r4)
    lfs f1, 0x4(r5)
    fadd f0, f3, f0
    fcmpo cr0, f1, f0
    bge lbl_80024320
    frsp f0, f0
    stfs f0, 0x4(r5)
    b lbl_80024320
lbl_800242C0:
    lwz r0, 0x12c(r4)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_800242F8
    stfs f2, 0x0(r5)
    stfs f1, 0x4(r5)
    stfs f0, 0x8(r5)
    lfs f0, 0x174(r4)
    lfs f1, 0x4(r5)
    fadd f0, f3, f0
    fcmpo cr0, f1, f0
    bge lbl_80024320
    frsp f0, f0
    stfs f0, 0x4(r5)
    b lbl_80024320
lbl_800242F8:
    lfs f0, 0x19c(r4)
    stfs f0, 0x0(r5)
    lfs f0, 0x1a0(r4)
    stfs f0, 0x4(r5)
    lfs f0, 0x1a4(r4)
    stfs f0, 0x8(r5)
    lfs f0, 0x174(r4)
    fadd f0, f3, f0
    frsp f0, f0
    stfs f0, 0x4(r5)
lbl_80024320:
    li r3, 0x1
lbl_80024324:
    addi r1, r1, 0x20
    blr
}

asm void fn_8002432C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr. r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    bne lbl_8002435C
    li r3, 0x0
    b lbl_80024514
lbl_8002435C:
    cmplwi r31, 0x0
    bne lbl_8002436C
    li r3, 0x0
    b lbl_80024514
lbl_8002436C:
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x12
    beq lbl_800243A8
    lis r3, 0x8000
    lwz r4, 0x8(r4)
    addi r0, r3, 0xc
    and. r0, r4, r0
    bne lbl_800243A8
    bl fn_8002B6D8
    cmpwi r3, 0x2
    ble lbl_800243A8
    li r3, 0x1
    b lbl_80024514
lbl_800243A8:
    lwz r0, 0x0(r29)
    rlwinm r0, r0, 0, 15, 12
    stw r0, 0x0(r29)
    lwz r0, 0x128(r30)
    rlwinm. r0, r0, 0, 5, 5
    beq lbl_800243CC
    lwz r0, 0x0(r29)
    ori r0, r0, 0x10
    stw r0, 0x0(r29)
lbl_800243CC:
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 5, 5
    beq lbl_800243E4
    lwz r0, 0x0(r29)
    ori r0, r0, 0x10
    stw r0, 0x0(r29)
lbl_800243E4:
    lwz r3, 0x128(r30)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800243FC
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 11, 11
    bne lbl_80024410
lbl_800243FC:
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800244E0
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_800244E0
lbl_80024410:
    lwz r3, 0x0(r29)
    rlwinm. r0, r3, 0, 21, 22
    bne lbl_80024510
    lfs f1, lbl_80278514(r2)
    lfs f0, 0x38(r29)
    fcmpu cr0, f1, f0
    bne lbl_80024510
    lwz r0, 0x48(r29)
    cmpwi r0, 0x0
    bne lbl_80024510
    rlwinm. r0, r3, 0, 23, 23
    bne lbl_80024510
    ori r0, r3, 0x110
    stw r0, 0x0(r29)
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 13, 13
    bne lbl_80024460
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80024484
lbl_80024460:
    bl HSD_Rand
    extrwi. r0, r3, 1, 23
    beq lbl_80024478
    lfs f0, lbl_80278644(r2)
    stfs f0, 0x38(r29)
    b lbl_800244A4
lbl_80024478:
    lfs f0, lbl_80278684(r2)
    stfs f0, 0x38(r29)
    b lbl_800244A4
lbl_80024484:
    bl HSD_Rand
    extrwi. r0, r3, 1, 23
    beq lbl_8002449C
    lfs f0, lbl_80278520(r2)
    stfs f0, 0x38(r29)
    b lbl_800244A4
lbl_8002449C:
    lfs f0, lbl_80278688(r2)
    stfs f0, 0x38(r29)
lbl_800244A4:
    li r0, 0x1555
    stw r0, 0x48(r29)
    bl HSD_Rand
    extrwi. r0, r3, 1, 23
    beq lbl_800244C4
    lwz r0, 0x48(r29)
    slwi r0, r0, 1
    stw r0, 0x48(r29)
lbl_800244C4:
    bl HSD_Rand
    extrwi. r0, r3, 1, 23
    beq lbl_80024510
    lwz r0, 0x48(r29)
    mulli r0, r0, -0x1
    stw r0, 0x48(r29)
    b lbl_80024510
lbl_800244E0:
    lwz r3, 0x0(r29)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80024510
    rlwinm r0, r3, 0, 24, 22
    mr r3, r29
    stw r0, 0x0(r29)
    li r4, 0x0
    bl fn_80020444
    lfs f0, lbl_80278514(r2)
    li r0, 0x0
    stfs f0, 0x38(r29)
    stw r0, 0x48(r29)
lbl_80024510:
    li r3, 0x1
lbl_80024514:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80024530() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stw r31, 0xbc(r1)
    stw r30, 0xb8(r1)
    stw r29, 0xb4(r1)
    mr r30, r3
    lis r3, lbl_801FE2A0@ha
    lwz r0, 0x10(r30)
    addi r31, r3, lbl_801FE2A0@l
    cmpw r5, r0
    bne lbl_80024AB8
    mr r4, r5
    addi r3, r31, 0xe4
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x1c(r30)
    addi r3, r31, 0xf0
    lwz r5, 0x20(r30)
    crclr 6
    bl GLIB_DPrintf
    lfs f1, lbl_802785B4(r2)
    addi r4, r30, 0x21c
    li r3, 0x0
    bl fn_8007C2C8
    lwz r0, 0x50(r30)
    clrlwi. r0, r0, 31
    beq lbl_80024814
    lfs f0, 0x120(r30)
    addi r3, r1, 0x2c
    addi r4, r1, 0x20
    li r5, -0x1
    stfs f0, 0x2c(r1)
    li r6, -0x1
    li r7, 0xc
    li r8, 0x17
    lfs f0, 0x124(r30)
    stfs f0, 0x30(r1)
    lfs f0, 0x128(r30)
    stfs f0, 0x34(r1)
    lfs f0, 0x150(r30)
    stfs f0, 0x20(r1)
    lfs f0, 0x154(r30)
    stfs f0, 0x24(r1)
    lfs f0, 0x158(r30)
    stfs f0, 0x28(r1)
    bl fn_8007F378
    lfs f0, 0x120(r30)
    lis r3, 0x8081
    subi r5, r3, 0x7f01
    addi r3, r1, 0x2c
    stfs f0, 0x2c(r1)
    mr r6, r5
    addi r4, r1, 0x20
    li r7, 0xc
    lfs f0, 0x124(r30)
    li r8, 0x17
    stfs f0, 0x30(r1)
    lfs f0, 0x128(r30)
    stfs f0, 0x34(r1)
    lfs f0, 0x228(r30)
    stfs f0, 0x20(r1)
    lfs f0, 0x238(r30)
    stfs f0, 0x24(r1)
    lfs f0, 0x248(r30)
    stfs f0, 0x28(r1)
    bl fn_8007F378
    lfs f0, 0x150(r30)
    lis r3, 0x8081
    subi r5, r3, 0x7f01
    addi r3, r1, 0x2c
    stfs f0, 0x2c(r1)
    mr r6, r5
    addi r4, r1, 0x20
    li r7, 0xc
    lfs f0, 0x154(r30)
    li r8, 0x17
    stfs f0, 0x30(r1)
    lfs f0, 0x158(r30)
    stfs f0, 0x34(r1)
    lfs f0, 0x228(r30)
    stfs f0, 0x20(r1)
    lfs f0, 0x238(r30)
    stfs f0, 0x24(r1)
    lfs f0, 0x248(r30)
    stfs f0, 0x28(r1)
    bl fn_8007F378
    lfs f0, 0x180(r30)
    addi r3, r31, 0xfc
    lfs f2, 0x184(r30)
    lfs f3, lbl_802784FC(r2)
    fneg f1, f0
    lfs f0, 0x188(r30)
    fneg f2, f2
    fmuls f3, f3, f0
    crset 6
    bl GLIB_DPrintf
    lfs f1, 0xe4(r30)
    addi r3, r1, 0x14
    lfs f0, 0x228(r30)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0xe8(r30)
    lfs f0, 0x238(r30)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0xec(r30)
    lfs f0, 0x248(r30)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fmr f31, f1
    addi r3, r1, 0x14
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8002473C
    lfs f0, lbl_80278514(r2)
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
    b lbl_80024780
lbl_8002473C:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_80024780:
    lwz r0, 0x50(r30)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800247A8
    addi r3, r30, 0x21c
    addi r4, r1, 0x68
    bl PSMTXTranspose
    addi r4, r1, 0x14
    addi r3, r1, 0x68
    mr r5, r4
    bl PSMTXMultVecSR
lbl_800247A8:
    addi r3, r1, 0x14
    bl MATH_80012878_
    mr r29, r3
    addi r3, r1, 0x14
    bl MATH_vec_zx_atan2
    lis r4, 0x4330
    xoris r5, r29, 0x8000
    lfs f0, lbl_802784FC(r2)
    xoris r0, r3, 0x8000
    stw r5, 0x9c(r1)
    addi r3, r31, 0x120
    lfd f2, lbl_80278530(r2)
    fmuls f3, f0, f31
    stw r4, 0x98(r1)
    lfs f4, lbl_80278538(r2)
    lfd f0, 0x98(r1)
    stw r0, 0xa4(r1)
    fsubs f1, f0, f2
    stw r4, 0xa0(r1)
    lfd f0, 0xa0(r1)
    fmuls f1, f4, f1
    fsubs f0, f0, f2
    fneg f1, f1
    fmuls f0, f4, f0
    fneg f2, f0
    crset 6
    bl GLIB_DPrintf
lbl_80024814:
    lwz r0, 0x50(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80024A40
    lfs f0, 0x15c(r30)
    lis r3, 0x8080
    addi r5, r3, 0xff
    addi r3, r1, 0x2c
    stfs f0, 0x2c(r1)
    mr r6, r5
    addi r4, r1, 0x20
    li r7, 0xc
    lfs f0, 0x160(r30)
    li r8, 0x17
    stfs f0, 0x30(r1)
    lfs f0, 0x164(r30)
    stfs f0, 0x34(r1)
    lfs f0, 0x228(r30)
    stfs f0, 0x20(r1)
    lfs f0, 0x238(r30)
    stfs f0, 0x24(r1)
    lfs f0, 0x248(r30)
    stfs f0, 0x28(r1)
    bl fn_8007F378
    lfs f0, 0xf0(r30)
    lis r3, 0x8080
    addi r5, r3, 0xff
    addi r3, r1, 0x2c
    stfs f0, 0x2c(r1)
    mr r6, r5
    addi r4, r1, 0x20
    li r7, 0xc
    lfs f0, 0xf4(r30)
    li r8, 0x17
    stfs f0, 0x30(r1)
    lfs f0, 0xf8(r30)
    stfs f0, 0x34(r1)
    lfs f0, 0x228(r30)
    stfs f0, 0x20(r1)
    lfs f0, 0x238(r30)
    stfs f0, 0x24(r1)
    lfs f0, 0x248(r30)
    stfs f0, 0x28(r1)
    bl fn_8007F378
    lfs f0, 0x18c(r30)
    addi r3, r31, 0x144
    lfs f2, 0x190(r30)
    lfs f3, lbl_802784FC(r2)
    fneg f1, f0
    lfs f0, 0x194(r30)
    fneg f2, f2
    fmuls f3, f3, f0
    crset 6
    bl GLIB_DPrintf
    lfs f1, 0xf0(r30)
    addi r3, r1, 0x8
    lfs f0, 0x228(r30)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0xf4(r30)
    lfs f0, 0x238(r30)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0xf8(r30)
    lfs f0, 0x248(r30)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    fmr f31, f1
    addi r3, r1, 0x8
    bl PSVECMag
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80024968
    lfs f0, lbl_80278514(r2)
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
    b lbl_800249AC
lbl_80024968:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027851C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278514(r2)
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
lbl_800249AC:
    lwz r0, 0x50(r30)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800249D4
    addi r3, r30, 0x21c
    addi r4, r1, 0x38
    bl PSMTXTranspose
    addi r4, r1, 0x8
    addi r3, r1, 0x38
    mr r5, r4
    bl PSMTXMultVecSR
lbl_800249D4:
    addi r3, r1, 0x8
    bl MATH_80012878_
    mr r29, r3
    addi r3, r1, 0x8
    bl MATH_vec_zx_atan2
    lis r4, 0x4330
    xoris r5, r29, 0x8000
    lfs f0, lbl_802784FC(r2)
    xoris r0, r3, 0x8000
    stw r5, 0xa4(r1)
    addi r3, r31, 0x120
    lfd f2, lbl_80278530(r2)
    fmuls f3, f0, f31
    stw r4, 0xa0(r1)
    lfs f4, lbl_80278538(r2)
    lfd f0, 0xa0(r1)
    stw r0, 0x9c(r1)
    fsubs f1, f0, f2
    stw r4, 0x98(r1)
    lfd f0, 0x98(r1)
    fmuls f1, f4, f1
    fsubs f0, f0, f2
    fneg f1, f1
    fmuls f0, f4, f0
    fneg f2, f0
    crset 6
    bl GLIB_DPrintf
lbl_80024A40:
    lwz r4, 0x0(r30)
    addi r3, r31, 0x168
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0xd4(r30)
    lis r0, 0x4330
    stw r0, 0xa0(r1)
    addi r3, r31, 0x174
    xoris r0, r4, 0x8000
    lfd f1, lbl_80278530(r2)
    stw r0, 0xa4(r1)
    lfs f2, lbl_80278538(r2)
    lfd f0, 0xa0(r1)
    fsubs f0, f0, f1
    fmuls f1, f2, f0
    crset 6
    bl GLIB_DPrintf
    lwz r4, 0x40(r30)
    lis r0, 0x4330
    stw r0, 0x98(r1)
    addi r3, r31, 0x180
    xoris r0, r4, 0x8000
    lfd f1, lbl_80278530(r2)
    stw r0, 0x9c(r1)
    lfs f2, lbl_80278538(r2)
    lfd f0, 0x98(r1)
    fsubs f0, f0, f1
    fmuls f1, f2, f0
    crset 6
    bl GLIB_DPrintf
lbl_80024AB8:
    psq_l f31, 0xc8(r1), 0, 0
    lwz r0, 0xd4(r1)
    lfd f31, 0xc0(r1)
    lwz r31, 0xbc(r1)
    lwz r30, 0xb8(r1)
    lwz r29, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_80024ADC() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    mr r31, r3
    lwz r3, 0x50(r3)
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_80025024
    clrlwi. r0, r3, 31
    beq lbl_800251D0
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80024B3C
    rlwinm r0, r3, 0, 21, 19
    stw r0, 0x50(r31)
    lfs f0, 0x1b0(r31)
    stfs f0, 0x120(r31)
    lfs f0, 0x1b4(r31)
    stfs f0, 0x124(r31)
    lfs f0, 0x1b8(r31)
    stfs f0, 0x128(r31)
lbl_80024B3C:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80024B60
    lfs f0, 0x180(r31)
    stfs f0, 0x150(r31)
    lfs f0, 0x184(r31)
    stfs f0, 0x154(r31)
    lfs f0, 0x188(r31)
    stfs f0, 0x158(r31)
lbl_80024B60:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80024F78
    lwz r10, 0x8c(r31)
    lwz r8, 0x5c(r31)
    cmpw r10, r8
    bge lbl_80024B84
    lfs f1, lbl_802784F0(r2)
    b lbl_80024E8C
lbl_80024B84:
    lwz r5, 0x6c(r31)
    cmpw r10, r5
    blt lbl_80024B98
    lfs f1, lbl_80278514(r2)
    b lbl_80024E8C
lbl_80024B98:
    lwz r3, 0x7c(r31)
    addi r0, r3, 0x6
    cmplwi r0, 0x6
    bgt lbl_80024E8C
    lis r3, jumptable_802074B4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802074B4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    subf r4, r8, r10
    subf r0, r8, r5
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x1c(r1)
    lfs f0, lbl_80278514(r2)
    stw r3, 0x18(r1)
    lfd f1, 0x18(r1)
    stw r0, 0x24(r1)
    fsubs f2, f1, f3
    stw r3, 0x20(r1)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f0
    b lbl_80024E8C
    subf r3, r8, r5
    subf r0, r10, r5
    lis r4, 0x4330
    subf r5, r8, r10
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    xoris r0, r5, 0x8000
    lfd f4, lbl_80278530(r2)
    stw r4, 0x28(r1)
    lfd f2, lbl_80278690(r2)
    lfd f0, 0x28(r1)
    stw r3, 0x34(r1)
    fsubs f1, f0, f4
    stw r4, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x24(r1)
    fsubs f0, f0, f4
    stw r4, 0x20(r1)
    fdivs f0, f1, f0
    lfd f3, 0x20(r1)
    stw r3, 0x1c(r1)
    stw r4, 0x18(r1)
    lfd f1, 0x18(r1)
    fsub f0, f2, f0
    fsubs f2, f3, f4
    fsubs f1, f1, f4
    frsp f0, f0
    fdivs f1, f2, f1
    fmuls f1, f1, f0
    b lbl_80024E8C
    subf r3, r8, r5
    subf r0, r10, r5
    lis r4, 0x4330
    subf r5, r8, r10
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    xoris r0, r5, 0x8000
    lfd f4, lbl_80278530(r2)
    stw r4, 0x20(r1)
    lfd f2, lbl_80278690(r2)
    lfd f0, 0x20(r1)
    stw r3, 0x1c(r1)
    fsubs f1, f0, f4
    stw r4, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r0, 0x34(r1)
    fsubs f0, f0, f4
    stw r4, 0x30(r1)
    fdivs f0, f1, f0
    lfd f3, 0x30(r1)
    stw r3, 0x2c(r1)
    stw r4, 0x28(r1)
    lfd f1, 0x28(r1)
    fsub f5, f2, f0
    fsubs f2, f3, f4
    fsubs f0, f1, f4
    frsp f5, f5
    fdivs f1, f2, f0
    fmuls f5, f5, f5
    fmuls f1, f1, f5
    b lbl_80024E8C
    subf r3, r8, r5
    subf r0, r10, r5
    lis r4, 0x4330
    subf r5, r8, r10
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    xoris r0, r5, 0x8000
    lfd f4, lbl_80278530(r2)
    stw r4, 0x20(r1)
    lfd f2, lbl_80278690(r2)
    lfd f0, 0x20(r1)
    stw r3, 0x1c(r1)
    fsubs f1, f0, f4
    stw r4, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r0, 0x34(r1)
    fsubs f0, f0, f4
    stw r4, 0x30(r1)
    fdivs f0, f1, f0
    lfd f3, 0x30(r1)
    stw r3, 0x2c(r1)
    stw r4, 0x28(r1)
    lfd f1, 0x28(r1)
    fsub f5, f2, f0
    fsubs f2, f3, f4
    fsubs f0, f1, f4
    frsp f5, f5
    fdivs f1, f2, f0
    fmuls f5, f5, f5
    fmuls f5, f5, f5
    fmuls f1, f1, f5
    b lbl_80024E8C
    subf r4, r10, r5
    subf r0, r8, r5
    lis r3, 0x4330
    lfd f4, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f1, lbl_80278698(r2)
    stw r3, 0x30(r1)
    lfd f0, lbl_80278690(r2)
    lfd f2, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f3, f2, f4
    stw r3, 0x28(r1)
    lfd f2, 0x28(r1)
    fsubs f2, f2, f4
    fdivs f2, f3, f2
    fmuls f2, f2, f2
    fmadd f1, f1, f2, f0
    frsp f1, f1
    b lbl_80024E8C
    subf r4, r10, r5
    subf r0, r8, r5
    lis r3, 0x4330
    lfd f4, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f1, lbl_80278698(r2)
    stw r3, 0x30(r1)
    lfd f0, lbl_80278690(r2)
    lfd f2, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f3, f2, f4
    stw r3, 0x28(r1)
    lfd f2, 0x28(r1)
    fsubs f2, f2, f4
    fdivs f2, f3, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmadd f1, f1, f2, f0
    frsp f1, f1
    b lbl_80024E8C
    subf r4, r10, r5
    subf r0, r8, r5
    lis r3, 0x4330
    lfd f4, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f1, lbl_80278698(r2)
    stw r3, 0x30(r1)
    lfd f0, lbl_80278690(r2)
    lfd f2, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f3, f2, f4
    stw r3, 0x28(r1)
    lfd f2, 0x28(r1)
    fsubs f2, f2, f4
    fdivs f2, f3, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmadd f1, f1, f2, f0
    frsp f1, f1
lbl_80024E8C:
    lwz r7, 0x2e4(r31)
    addi r3, r31, 0x210
    lwz r9, 0x6c(r31)
    addi r4, r31, 0x2ec
    addi r5, r31, 0x46c
    addi r6, r31, 0x5ec
    bl fn_800275C8
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x214(r31)
    lfs f0, 0x210(r31)
    fmuls f2, f3, f1
    lfs f1, 0x218(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x34(r1)
    lwz r5, 0x2c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80024F00
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r1, 0x8
    bl PSMTXMultVec
    b lbl_80024F30
lbl_80024F00:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
lbl_80024F30:
    lfs f0, 0x8(r1)
    stfs f0, 0xe4(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xe8(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xec(r31)
    lwz r3, 0x8c(r31)
    lwz r0, 0x6c(r31)
    cmpw r3, r0
    bge lbl_80024F68
    lwz r0, 0x2dc(r31)
    add r0, r3, r0
    stw r0, 0x8c(r31)
    b lbl_800251D0
lbl_80024F68:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x50(r31)
    b lbl_800251D0
lbl_80024F78:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800251D0
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x154(r31)
    lfs f0, 0x150(r31)
    fmuls f2, f3, f1
    lfs f1, 0x158(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x34(r1)
    lwz r5, 0x2c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80024FD8
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r1, 0x8
    bl PSMTXMultVec
    b lbl_80025008
lbl_80024FD8:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
lbl_80025008:
    lfs f0, 0x8(r1)
    stfs f0, 0xe4(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xe8(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xec(r31)
    b lbl_800251D0
lbl_80025024:
    clrlwi. r0, r3, 31
    beq lbl_800251D0
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_800250C4
    rlwinm r0, r3, 0, 21, 19
    lfs f3, lbl_80278548(r2)
    stw r0, 0x50(r31)
    addi r3, r31, 0x210
    lfs f1, 0x1b4(r31)
    lfs f0, 0x1b0(r31)
    fmuls f2, f3, f1
    lfs f1, 0x1b8(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x34(r1)
    lwz r5, 0x2c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80025094
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r31, 0x120
    bl PSMTXMultVec
    b lbl_800250C4
lbl_80025094:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x120(r31)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0x124(r31)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x128(r31)
lbl_800250C4:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80025158
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x184(r31)
    lfs f0, 0x180(r31)
    fmuls f2, f3, f1
    lfs f1, 0x188(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x34(r1)
    lwz r5, 0x2c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80025128
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r31, 0x150
    bl PSMTXMultVec
    b lbl_80025158
lbl_80025128:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x150(r31)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0x154(r31)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x158(r31)
lbl_80025158:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800251B0
    lwz r6, 0x5c(r31)
    addi r3, r31, 0xe4
    lwz r7, 0x6c(r31)
    addi r4, r31, 0x120
    lwz r8, 0x7c(r31)
    addi r5, r31, 0x150
    lwz r9, 0x8c(r31)
    bl fn_80028580
    lwz r3, 0x8c(r31)
    lwz r0, 0x6c(r31)
    cmpw r3, r0
    bge lbl_800251A0
    addi r0, r3, 0x1
    stw r0, 0x8c(r31)
    b lbl_800251D0
lbl_800251A0:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x50(r31)
    b lbl_800251D0
lbl_800251B0:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800251D0
    lfs f0, 0x150(r31)
    stfs f0, 0xe4(r31)
    lfs f0, 0x154(r31)
    stfs f0, 0xe8(r31)
    lfs f0, 0x158(r31)
    stfs f0, 0xec(r31)
lbl_800251D0:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_800256F8
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800258A4
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_8002520C
    rlwinm r0, r3, 0, 20, 18
    stw r0, 0x50(r31)
    lfs f0, 0x1bc(r31)
    stfs f0, 0x12c(r31)
    lfs f0, 0x1c0(r31)
    stfs f0, 0x130(r31)
    lfs f0, 0x1c4(r31)
    stfs f0, 0x134(r31)
lbl_8002520C:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80025230
    lfs f0, 0x18c(r31)
    stfs f0, 0x15c(r31)
    lfs f0, 0x190(r31)
    stfs f0, 0x160(r31)
    lfs f0, 0x194(r31)
    stfs f0, 0x164(r31)
lbl_80025230:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8002564C
    lwz r10, 0x90(r31)
    lwz r8, 0x60(r31)
    cmpw r10, r8
    bge lbl_80025254
    lfs f30, lbl_802784F0(r2)
    b lbl_8002555C
lbl_80025254:
    lwz r5, 0x70(r31)
    cmpw r10, r5
    blt lbl_80025268
    lfs f30, lbl_80278514(r2)
    b lbl_8002555C
lbl_80025268:
    lwz r3, 0x80(r31)
    addi r0, r3, 0x6
    cmplwi r0, 0x6
    bgt lbl_8002555C
    lis r3, jumptable_80207498@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207498@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    subf r4, r8, r10
    subf r0, r8, r5
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfs f0, lbl_80278514(r2)
    stw r3, 0x30(r1)
    lfd f1, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f2, f1, f3
    stw r3, 0x28(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f3
    fdivs f30, f2, f1
    fmuls f30, f30, f0
    b lbl_8002555C
    subf r3, r8, r5
    subf r0, r10, r5
    lis r4, 0x4330
    subf r5, r8, r10
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    xoris r0, r5, 0x8000
    lfd f4, lbl_80278530(r2)
    stw r4, 0x20(r1)
    lfd f2, lbl_80278690(r2)
    lfd f0, 0x20(r1)
    stw r3, 0x1c(r1)
    fsubs f1, f0, f4
    stw r4, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r0, 0x34(r1)
    fsubs f0, f0, f4
    stw r4, 0x30(r1)
    fdivs f0, f1, f0
    lfd f3, 0x30(r1)
    stw r3, 0x2c(r1)
    stw r4, 0x28(r1)
    lfd f1, 0x28(r1)
    fsub f0, f2, f0
    fsubs f2, f3, f4
    fsubs f1, f1, f4
    frsp f0, f0
    fdivs f30, f2, f1
    fmuls f30, f30, f0
    b lbl_8002555C
    subf r3, r8, r5
    subf r0, r10, r5
    lis r4, 0x4330
    subf r5, r8, r10
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    xoris r0, r5, 0x8000
    lfd f4, lbl_80278530(r2)
    stw r4, 0x20(r1)
    lfd f2, lbl_80278690(r2)
    lfd f0, 0x20(r1)
    stw r3, 0x1c(r1)
    fsubs f1, f0, f4
    stw r4, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r0, 0x34(r1)
    fsubs f0, f0, f4
    stw r4, 0x30(r1)
    fdivs f0, f1, f0
    lfd f3, 0x30(r1)
    stw r3, 0x2c(r1)
    stw r4, 0x28(r1)
    lfd f1, 0x28(r1)
    fsub f5, f2, f0
    fsubs f2, f3, f4
    fsubs f0, f1, f4
    frsp f5, f5
    fdivs f30, f2, f0
    fmuls f5, f5, f5
    fmuls f30, f30, f5
    b lbl_8002555C
    subf r3, r8, r5
    subf r0, r10, r5
    lis r4, 0x4330
    subf r5, r8, r10
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    xoris r0, r5, 0x8000
    lfd f4, lbl_80278530(r2)
    stw r4, 0x20(r1)
    lfd f2, lbl_80278690(r2)
    lfd f0, 0x20(r1)
    stw r3, 0x1c(r1)
    fsubs f1, f0, f4
    stw r4, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r0, 0x34(r1)
    fsubs f0, f0, f4
    stw r4, 0x30(r1)
    fdivs f0, f1, f0
    lfd f3, 0x30(r1)
    stw r3, 0x2c(r1)
    stw r4, 0x28(r1)
    lfd f1, 0x28(r1)
    fsub f5, f2, f0
    fsubs f2, f3, f4
    fsubs f0, f1, f4
    frsp f5, f5
    fdivs f30, f2, f0
    fmuls f5, f5, f5
    fmuls f5, f5, f5
    fmuls f30, f30, f5
    b lbl_8002555C
    subf r4, r10, r5
    subf r0, r8, r5
    lis r3, 0x4330
    lfd f4, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f1, lbl_80278698(r2)
    stw r3, 0x30(r1)
    lfd f0, lbl_80278690(r2)
    lfd f2, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f3, f2, f4
    stw r3, 0x28(r1)
    lfd f2, 0x28(r1)
    fsubs f2, f2, f4
    fdivs f2, f3, f2
    fmuls f2, f2, f2
    fmadd f30, f1, f2, f0
    frsp f30, f30
    b lbl_8002555C
    subf r4, r10, r5
    subf r0, r8, r5
    lis r3, 0x4330
    lfd f4, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f1, lbl_80278698(r2)
    stw r3, 0x30(r1)
    lfd f0, lbl_80278690(r2)
    lfd f2, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f3, f2, f4
    stw r3, 0x28(r1)
    lfd f2, 0x28(r1)
    fsubs f2, f2, f4
    fdivs f2, f3, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmadd f30, f1, f2, f0
    frsp f30, f30
    b lbl_8002555C
    subf r4, r10, r5
    subf r0, r8, r5
    lis r3, 0x4330
    lfd f4, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f1, lbl_80278698(r2)
    stw r3, 0x30(r1)
    lfd f0, lbl_80278690(r2)
    lfd f2, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f3, f2, f4
    stw r3, 0x28(r1)
    lfd f2, 0x28(r1)
    fsubs f2, f2, f4
    fdivs f2, f3, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmadd f30, f1, f2, f0
    frsp f30, f30
lbl_8002555C:
    fmr f1, f30
    lwz r7, 0x2e8(r31)
    lwz r9, 0x70(r31)
    addi r3, r31, 0x210
    addi r4, r31, 0x3ac
    addi r5, r31, 0x52c
    addi r6, r31, 0x62c
    bl fn_800275C8
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x214(r31)
    lfs f0, 0x210(r31)
    fmuls f2, f3, f1
    lfs f1, 0x218(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x34(r1)
    lwz r5, 0x2c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800255D4
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r1, 0x8
    bl PSMTXMultVec
    b lbl_80025604
lbl_800255D4:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
lbl_80025604:
    lfs f0, 0x8(r1)
    stfs f0, 0xf0(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xf4(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xf8(r31)
    lwz r3, 0x90(r31)
    lwz r0, 0x70(r31)
    cmpw r3, r0
    bge lbl_8002563C
    lwz r0, 0x2e0(r31)
    add r0, r3, r0
    stw r0, 0x90(r31)
    b lbl_800258A4
lbl_8002563C:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x50(r31)
    b lbl_800258A4
lbl_8002564C:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_800258A4
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x160(r31)
    lfs f0, 0x15c(r31)
    fmuls f2, f3, f1
    lfs f1, 0x164(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x34(r1)
    lwz r5, 0x2c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800256AC
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r1, 0x8
    bl PSMTXMultVec
    b lbl_800256DC
lbl_800256AC:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
lbl_800256DC:
    lfs f0, 0x8(r1)
    stfs f0, 0xf0(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xf4(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xf8(r31)
    b lbl_800258A4
lbl_800256F8:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800258A4
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_80025798
    rlwinm r0, r3, 0, 20, 18
    lfs f3, lbl_80278548(r2)
    stw r0, 0x50(r31)
    addi r3, r31, 0x210
    lfs f1, 0x1c0(r31)
    lfs f0, 0x1bc(r31)
    fmuls f2, f3, f1
    lfs f1, 0x1c4(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x34(r1)
    lwz r5, 0x2c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80025768
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r31, 0x12c
    bl PSMTXMultVec
    b lbl_80025798
lbl_80025768:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x12c(r31)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0x130(r31)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x134(r31)
lbl_80025798:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8002582C
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x190(r31)
    lfs f0, 0x18c(r31)
    fmuls f2, f3, f1
    lfs f1, 0x194(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x34(r1)
    lwz r5, 0x2c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800257FC
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r31, 0x15c
    bl PSMTXMultVec
    b lbl_8002582C
lbl_800257FC:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x15c(r31)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0x160(r31)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x164(r31)
lbl_8002582C:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80025884
    lwz r6, 0x60(r31)
    addi r3, r31, 0xf0
    lwz r7, 0x70(r31)
    addi r4, r31, 0x12c
    lwz r8, 0x80(r31)
    addi r5, r31, 0x15c
    lwz r9, 0x90(r31)
    bl fn_80028580
    lwz r3, 0x90(r31)
    lwz r0, 0x70(r31)
    cmpw r3, r0
    bge lbl_80025874
    addi r0, r3, 0x1
    stw r0, 0x90(r31)
    b lbl_800258A4
lbl_80025874:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x50(r31)
    b lbl_800258A4
lbl_80025884:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_800258A4
    lfs f0, 0x15c(r31)
    stfs f0, 0xf0(r31)
    lfs f0, 0x160(r31)
    stfs f0, 0xf4(r31)
    lfs f0, 0x164(r31)
    stfs f0, 0xf8(r31)
lbl_800258A4:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_80025BA4
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_800258C8
    rlwinm r0, r3, 0, 11, 9
    stw r0, 0x50(r31)
    lfs f0, 0x1c8(r31)
    stfs f0, 0x138(r31)
lbl_800258C8:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_800258DC
    lfs f0, 0x198(r31)
    stfs f0, 0x168(r31)
lbl_800258DC:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80025BA4
    lwz r4, 0x94(r31)
    lwz r5, 0x64(r31)
    cmpw r4, r5
    bge lbl_80025900
    lfs f31, lbl_80278514(r2)
    b lbl_80025B4C
lbl_80025900:
    lwz r6, 0x74(r31)
    cmpw r4, r6
    blt lbl_80025914
    lfs f31, lbl_802784F0(r2)
    b lbl_80025B4C
lbl_80025914:
    lwz r3, 0x84(r31)
    addi r0, r3, 0x6
    cmplwi r0, 0x6
    bgt lbl_80025B4C
    lis r3, jumptable_8020747C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020747C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    stw r3, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    b lbl_80025B4C
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    stw r3, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fmuls f31, f0, f0
    b lbl_80025B4C
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    stw r3, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    b lbl_80025B4C
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    stw r3, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    b lbl_80025B4C
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x30(r1)
    lfd f1, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f2, f1, f3
    stw r3, 0x28(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f3
    fdivs f31, f2, f1
    fmuls f31, f31, f31
    fsub f31, f0, f31
    frsp f31, f31
    b lbl_80025B4C
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x30(r1)
    lfd f1, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f2, f1, f3
    stw r3, 0x28(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fsub f31, f0, f1
    frsp f31, f31
    b lbl_80025B4C
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x30(r1)
    lfd f1, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f2, f1, f3
    stw r3, 0x28(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fsub f31, f0, f1
    frsp f31, f31
lbl_80025B4C:
    lfs f1, lbl_80278514(r2)
    lfs f3, 0x138(r31)
    lfs f0, 0x168(r31)
    fsubs f1, f1, f31
    lfs f2, lbl_80278548(r2)
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    stw r0, 0xd4(r31)
    lwz r3, 0x94(r31)
    lwz r0, 0x74(r31)
    cmpw r3, r0
    bge lbl_80025B98
    addi r0, r3, 0x1
    stw r0, 0x94(r31)
    b lbl_80025BA4
lbl_80025B98:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x50(r31)
lbl_80025BA4:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 9, 9
    beq lbl_80025EA4
    rlwinm. r0, r3, 0, 5, 5
    beq lbl_80025BC8
    rlwinm r0, r3, 0, 6, 4
    stw r0, 0x50(r31)
    lfs f0, 0x1d4(r31)
    stfs f0, 0x144(r31)
lbl_80025BC8:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80025BDC
    lfs f0, 0x1a4(r31)
    stfs f0, 0x174(r31)
lbl_80025BDC:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80025EA4
    lwz r4, 0x98(r31)
    lwz r5, 0x68(r31)
    cmpw r4, r5
    bge lbl_80025C00
    lfs f31, lbl_80278514(r2)
    b lbl_80025E4C
lbl_80025C00:
    lwz r6, 0x78(r31)
    cmpw r4, r6
    blt lbl_80025C14
    lfs f31, lbl_802784F0(r2)
    b lbl_80025E4C
lbl_80025C14:
    lwz r3, 0x88(r31)
    addi r0, r3, 0x6
    cmplwi r0, 0x6
    bgt lbl_80025E4C
    lis r3, jumptable_80207460@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207460@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    stw r3, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    b lbl_80025E4C
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    stw r3, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fmuls f31, f0, f0
    b lbl_80025E4C
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    stw r3, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    b lbl_80025E4C
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    stw r3, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    b lbl_80025E4C
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x30(r1)
    lfd f1, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f2, f1, f3
    stw r3, 0x28(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f1
    fsub f31, f0, f1
    frsp f31, f31
    b lbl_80025E4C
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x30(r1)
    lfd f1, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f2, f1, f3
    stw r3, 0x28(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fsub f31, f0, f1
    frsp f31, f31
    b lbl_80025E4C
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x30(r1)
    lfd f1, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f2, f1, f3
    stw r3, 0x28(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fsub f31, f0, f1
    frsp f31, f31
lbl_80025E4C:
    lfs f1, lbl_80278514(r2)
    lfs f3, 0x144(r31)
    lfs f0, 0x174(r31)
    fsubs f1, f1, f31
    lfs f2, lbl_80278548(r2)
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    stw r0, 0x40(r31)
    lwz r3, 0x98(r31)
    lwz r0, 0x78(r31)
    cmpw r3, r0
    bge lbl_80025E98
    addi r0, r3, 0x1
    stw r0, 0x98(r31)
    b lbl_80025EA4
lbl_80025E98:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x50(r31)
lbl_80025EA4:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    lwz r0, 0x64(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80025EC8() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    mr r31, r3
    lwz r3, 0x50(r3)
    clrlwi. r0, r3, 31
    beq lbl_800262FC
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80025F20
    rlwinm r0, r3, 0, 21, 19
    stw r0, 0x50(r31)
    lfs f1, 0x1b0(r31)
    stfs f1, 0x120(r31)
    lfs f1, 0x1b4(r31)
    stfs f1, 0x124(r31)
    lfs f1, 0x1b8(r31)
    stfs f1, 0x128(r31)
lbl_80025F20:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80025F44
    lfs f1, 0x180(r31)
    stfs f1, 0x150(r31)
    lfs f1, 0x184(r31)
    stfs f1, 0x154(r31)
    lfs f1, 0x188(r31)
    stfs f1, 0x158(r31)
lbl_80025F44:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80026254
    lfs f3, 0x154(r31)
    lfs f2, 0x124(r31)
    lfs f1, lbl_802786A0(r2)
    fsubs f31, f3, f2
    fcmpo cr0, f31, f1
    bge lbl_80025F74
    lfs f1, lbl_802786A4(r2)
    fadds f31, f31, f1
    b lbl_80025F8C
lbl_80025F74:
    lfs f1, lbl_802786A8(r2)
    fcmpo cr0, f31, f1
    cror eq, gt, eq
    bne lbl_80025F8C
    lfs f1, lbl_802786A4(r2)
    fsubs f31, f31, f1
lbl_80025F8C:
    lwz r4, 0x8c(r31)
    lwz r3, 0x5c(r31)
    cmpw r4, r3
    bge lbl_80025FA4
    lfs f0, lbl_802784F0(r2)
    b lbl_80026124
lbl_80025FA4:
    lwz r5, 0x6c(r31)
    cmpw r4, r5
    blt lbl_80025FB8
    lfs f0, lbl_80278514(r2)
    b lbl_80026124
lbl_80025FB8:
    lwz r0, 0x7c(r31)
    cmpwi r0, -0x1
    beq lbl_8002602C
    bge lbl_80025FD8
    cmpwi r0, -0x3
    beq lbl_800260D0
    bge lbl_8002607C
    b lbl_80026124
lbl_80025FD8:
    cmpwi r0, 0x1
    bge lbl_80026124
    subf r4, r4, r5
    subf r0, r3, r5
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x1c(r1)
    lfd f3, lbl_80278690(r2)
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r0, 0x24(r1)
    fsubs f1, f0, f2
    stw r3, 0x20(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsub f0, f3, f0
    frsp f0, f0
    b lbl_80026124
lbl_8002602C:
    subf r4, r4, r5
    subf r0, r3, r5
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x24(r1)
    lfd f3, lbl_80278690(r2)
    stw r3, 0x20(r1)
    lfd f0, 0x20(r1)
    stw r0, 0x1c(r1)
    fsubs f1, f0, f2
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsub f0, f3, f0
    frsp f0, f0
    fmuls f0, f0, f0
    b lbl_80026124
lbl_8002607C:
    subf r4, r4, r5
    subf r0, r3, r5
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x24(r1)
    lfd f3, lbl_80278690(r2)
    stw r3, 0x20(r1)
    lfd f0, 0x20(r1)
    stw r0, 0x1c(r1)
    fsubs f1, f0, f2
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsub f0, f3, f0
    frsp f0, f0
    fmuls f0, f0, f0
    fmuls f0, f0, f0
    b lbl_80026124
lbl_800260D0:
    subf r0, r3, r5
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    xoris r4, r4, 0x8000
    stw r0, 0x1c(r1)
    lfd f2, lbl_80278530(r2)
    stw r3, 0x18(r1)
    lfd f1, lbl_802786B0(r2)
    lfd f0, 0x18(r1)
    stw r4, 0x24(r1)
    fsubs f0, f0, f2
    lfs f3, lbl_802786AC(r2)
    stw r3, 0x20(r1)
    fdiv f0, f1, f0
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    frsp f0, f0
    fmuls f0, f1, f0
    fmuls f1, f3, f0
    bl sin
    frsp f0, f1
lbl_80026124:
    lfs f1, lbl_802784F0(r2)
    fcmpo cr0, f31, f1
    cror eq, gt, eq
    bne lbl_80026154
    lfs f1, lbl_802786B8(r2)
    fcmpo cr0, f31, f1
    cror eq, lt, eq
    bne lbl_80026154
    fabs f1, f31
    fmul f4, f0, f1
    frsp f4, f4
    b lbl_80026164
lbl_80026154:
    fabs f1, f31
    fmul f1, f0, f1
    fneg f4, f1
    frsp f4, f4
lbl_80026164:
    lfs f2, 0x150(r31)
    addi r3, r31, 0x210
    lfs f6, 0x120(r31)
    lfs f1, 0x124(r31)
    fsubs f7, f2, f6
    lfs f3, lbl_80278548(r2)
    fadds f1, f1, f4
    lfs f4, 0x158(r31)
    lfs f5, 0x128(r31)
    fmuls f7, f7, f0
    fmuls f2, f3, f1
    fsubs f4, f4, f5
    fadds f1, f6, f7
    fctiwz f2, f2
    fmuls f4, f4, f0
    fmuls f0, f3, f1
    stfd f2, 0x20(r1)
    fadds f1, f5, f4
    fctiwz f0, f0
    lwz r4, 0x24(r1)
    stfd f0, 0x18(r1)
    lwz r5, 0x1c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800261E0
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r1, 0x8
    bl PSMTXMultVec
    b lbl_80026210
lbl_800261E0:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
lbl_80026210:
    lfs f0, 0x8(r1)
    stfs f0, 0xe4(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xe8(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xec(r31)
    lwz r3, 0x8c(r31)
    lwz r0, 0x6c(r31)
    cmpw r3, r0
    bge lbl_80026244
    addi r0, r3, 0x1
    stw r0, 0x8c(r31)
    b lbl_800262FC
lbl_80026244:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x50(r31)
    b lbl_800262FC
lbl_80026254:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800262FC
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x154(r31)
    lfs f0, 0x150(r31)
    fmuls f2, f3, f1
    lfs f1, 0x158(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r4, 0x24(r1)
    lwz r5, 0x1c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800262B4
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r1, 0x8
    bl PSMTXMultVec
    b lbl_800262E4
lbl_800262B4:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
lbl_800262E4:
    lfs f0, 0x8(r1)
    stfs f0, 0xe4(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xe8(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xec(r31)
lbl_800262FC:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80026710
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_80026330
    rlwinm r0, r3, 0, 20, 18
    stw r0, 0x50(r31)
    lfs f0, 0x1bc(r31)
    stfs f0, 0x12c(r31)
    lfs f0, 0x1c0(r31)
    stfs f0, 0x130(r31)
    lfs f0, 0x1c4(r31)
    stfs f0, 0x134(r31)
lbl_80026330:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80026354
    lfs f0, 0x18c(r31)
    stfs f0, 0x15c(r31)
    lfs f0, 0x190(r31)
    stfs f0, 0x160(r31)
    lfs f0, 0x194(r31)
    stfs f0, 0x164(r31)
lbl_80026354:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80026668
    lfs f2, 0x160(r31)
    lfs f1, 0x130(r31)
    lfs f0, lbl_802786A0(r2)
    fsubs f31, f2, f1
    fcmpo cr0, f31, f0
    bge lbl_80026384
    lfs f0, lbl_802786A4(r2)
    fadds f31, f31, f0
    b lbl_8002639C
lbl_80026384:
    lfs f0, lbl_802786A8(r2)
    fcmpo cr0, f31, f0
    cror eq, gt, eq
    bne lbl_8002639C
    lfs f0, lbl_802786A4(r2)
    fsubs f31, f31, f0
lbl_8002639C:
    lwz r0, 0x80(r31)
    cmpwi r0, -0x1
    beq lbl_8002641C
    bge lbl_800263BC
    cmpwi r0, -0x3
    beq lbl_800264D8
    bge lbl_80026478
    b lbl_80026538
lbl_800263BC:
    cmpwi r0, 0x1
    bge lbl_80026538
    lwz r5, 0x70(r31)
    lis r3, 0x4330
    lwz r4, 0x90(r31)
    lwz r0, 0x60(r31)
    subf r4, r4, r5
    stw r3, 0x20(r1)
    subf r0, r0, r5
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    stw r3, 0x18(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_80278690(r2)
    stw r4, 0x24(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x20(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsub f30, f3, f0
    frsp f30, f30
    b lbl_80026538
lbl_8002641C:
    lwz r5, 0x70(r31)
    lis r3, 0x4330
    lwz r4, 0x90(r31)
    lwz r0, 0x60(r31)
    subf r4, r4, r5
    stw r3, 0x20(r1)
    subf r0, r0, r5
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    stw r3, 0x18(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_80278690(r2)
    stw r4, 0x24(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x20(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsub f30, f3, f0
    frsp f30, f30
    fmuls f30, f30, f30
    b lbl_80026538
lbl_80026478:
    lwz r5, 0x70(r31)
    lis r3, 0x4330
    lwz r4, 0x90(r31)
    lwz r0, 0x60(r31)
    subf r4, r4, r5
    stw r3, 0x20(r1)
    subf r0, r0, r5
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    stw r3, 0x18(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_80278690(r2)
    stw r4, 0x24(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x20(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsub f30, f3, f0
    frsp f30, f30
    fmuls f30, f30, f30
    fmuls f30, f30, f30
    b lbl_80026538
lbl_800264D8:
    lwz r3, 0x60(r31)
    lis r4, 0x4330
    lwz r0, 0x70(r31)
    lwz r5, 0x90(r31)
    subf r0, r3, r0
    stw r4, 0x18(r1)
    xoris r0, r0, 0x8000
    xoris r3, r5, 0x8000
    stw r0, 0x1c(r1)
    lfd f2, lbl_80278530(r2)
    lfd f0, 0x18(r1)
    lfd f1, lbl_802786B0(r2)
    fsubs f0, f0, f2
    stw r3, 0x24(r1)
    lfs f3, lbl_802786AC(r2)
    stw r4, 0x20(r1)
    fdiv f0, f1, f0
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    frsp f0, f0
    fmuls f0, f1, f0
    fmuls f1, f3, f0
    bl sin
    frsp f30, f1
lbl_80026538:
    lfs f0, lbl_802784F0(r2)
    fcmpo cr0, f31, f0
    cror eq, gt, eq
    bne lbl_80026568
    lfs f0, lbl_802786B8(r2)
    fcmpo cr0, f31, f0
    cror eq, lt, eq
    bne lbl_80026568
    fabs f0, f31
    fmul f3, f30, f0
    frsp f3, f3
    b lbl_80026578
lbl_80026568:
    fabs f0, f31
    fmul f0, f30, f0
    fneg f3, f0
    frsp f3, f3
lbl_80026578:
    lfs f1, 0x15c(r31)
    addi r3, r31, 0x210
    lfs f5, 0x12c(r31)
    lfs f0, 0x130(r31)
    fsubs f6, f1, f5
    lfs f2, lbl_80278548(r2)
    fadds f0, f0, f3
    lfs f3, 0x164(r31)
    lfs f4, 0x134(r31)
    fmuls f6, f6, f30
    fmuls f1, f2, f0
    fsubs f3, f3, f4
    fadds f0, f5, f6
    fctiwz f1, f1
    fmuls f3, f3, f30
    fmuls f0, f2, f0
    stfd f1, 0x20(r1)
    fadds f1, f4, f3
    fctiwz f0, f0
    lwz r4, 0x24(r1)
    stfd f0, 0x18(r1)
    lwz r5, 0x1c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800265F4
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r1, 0x8
    bl PSMTXMultVec
    b lbl_80026624
lbl_800265F4:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
lbl_80026624:
    lfs f0, 0x8(r1)
    stfs f0, 0xf0(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xf4(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xf8(r31)
    lwz r3, 0x90(r31)
    lwz r0, 0x70(r31)
    cmpw r3, r0
    bge lbl_80026658
    addi r0, r3, 0x1
    stw r0, 0x90(r31)
    b lbl_80026710
lbl_80026658:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x50(r31)
    b lbl_80026710
lbl_80026668:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_80026710
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x160(r31)
    lfs f0, 0x15c(r31)
    fmuls f2, f3, f1
    lfs f1, 0x164(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r4, 0x24(r1)
    lwz r5, 0x1c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800266C8
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r1, 0x8
    bl PSMTXMultVec
    b lbl_800266F8
lbl_800266C8:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
lbl_800266F8:
    lfs f0, 0x8(r1)
    stfs f0, 0xf0(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xf4(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xf8(r31)
lbl_80026710:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lwz r0, 0x54(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80026734() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    lwz r3, 0x50(r3)
    clrlwi. r0, r3, 31
    beq lbl_800269A0
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_8002677C
    rlwinm r0, r3, 0, 21, 19
    stw r0, 0x50(r31)
    lfs f0, 0x1b0(r31)
    stfs f0, 0x120(r31)
    lfs f0, 0x1b4(r31)
    stfs f0, 0x124(r31)
    lfs f0, 0x1b8(r31)
    stfs f0, 0x128(r31)
lbl_8002677C:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800267A0
    lfs f0, 0x180(r31)
    stfs f0, 0x150(r31)
    lfs f0, 0x184(r31)
    stfs f0, 0x154(r31)
    lfs f0, 0x188(r31)
    stfs f0, 0x158(r31)
lbl_800267A0:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800268F8
    lfs f2, lbl_802786A8(r2)
    lfs f0, 0x124(r31)
    lfs f1, 0x154(r31)
    fadds f2, f2, f0
    lfs f0, lbl_802786A4(r2)
    fadds f1, f2, f1
    stfs f1, 0x124(r31)
    lfs f1, 0x124(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800267E0
    fsubs f0, f1, f0
    stfs f0, 0x124(r31)
lbl_800267E0:
    lfs f1, 0x124(r31)
    lfs f0, lbl_802784F0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800267FC
    lfs f0, lbl_802786A4(r2)
    fadds f0, f1, f0
    stfs f0, 0x124(r31)
lbl_800267FC:
    lfs f1, 0x124(r31)
    addi r3, r31, 0x210
    lfs f0, lbl_802786A8(r2)
    lfs f3, lbl_80278548(r2)
    fsubs f0, f1, f0
    stfs f0, 0x124(r31)
    lfs f1, 0x120(r31)
    lfs f0, 0x150(r31)
    fadds f0, f1, f0
    stfs f0, 0x120(r31)
    lfs f1, 0x128(r31)
    lfs f0, 0x158(r31)
    fadds f0, f1, f0
    stfs f0, 0x128(r31)
    lfs f1, 0x124(r31)
    lfs f0, 0x120(r31)
    fmuls f2, f3, f1
    lfs f1, 0x128(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x18(r1)
    stfd f0, 0x20(r1)
    lwz r4, 0x1c(r1)
    lwz r5, 0x24(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80026884
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r1, 0x8
    bl PSMTXMultVec
    b lbl_800268B4
lbl_80026884:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
lbl_800268B4:
    lfs f0, 0x8(r1)
    stfs f0, 0xe4(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xe8(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xec(r31)
    lwz r3, 0x8c(r31)
    lwz r0, 0x6c(r31)
    cmpw r3, r0
    bge lbl_800268E8
    addi r0, r3, 0x1
    stw r0, 0x8c(r31)
    b lbl_800269A0
lbl_800268E8:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x50(r31)
    b lbl_800269A0
lbl_800268F8:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800269A0
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x154(r31)
    lfs f0, 0x150(r31)
    fmuls f2, f3, f1
    lfs f1, 0x158(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r4, 0x24(r1)
    lwz r5, 0x1c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80026958
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r1, 0x8
    bl PSMTXMultVec
    b lbl_80026988
lbl_80026958:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
lbl_80026988:
    lfs f0, 0x8(r1)
    stfs f0, 0xe4(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0xe8(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0xec(r31)
lbl_800269A0:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80026B48
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_80026A44
    rlwinm r0, r3, 0, 20, 18
    lfs f3, lbl_80278548(r2)
    stw r0, 0x50(r31)
    addi r3, r31, 0x210
    lfs f1, 0x1c0(r31)
    lfs f0, 0x1bc(r31)
    fmuls f2, f3, f1
    lfs f1, 0x1c4(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r4, 0x24(r1)
    lwz r5, 0x1c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80026A14
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r31, 0x12c
    bl PSMTXMultVec
    b lbl_80026A44
lbl_80026A14:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x12c(r31)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0x130(r31)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x134(r31)
lbl_80026A44:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80026AD8
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x190(r31)
    lfs f0, 0x18c(r31)
    fmuls f2, f3, f1
    lfs f1, 0x194(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r4, 0x24(r1)
    lwz r5, 0x1c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80026AA8
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r31, 0x15c
    bl PSMTXMultVec
    b lbl_80026AD8
lbl_80026AA8:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x15c(r31)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0x160(r31)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x164(r31)
lbl_80026AD8:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80026B28
    lfs f0, 0x15c(r31)
    stfs f0, 0xf0(r31)
    lfs f0, 0x160(r31)
    stfs f0, 0xf4(r31)
    lfs f0, 0x164(r31)
    stfs f0, 0xf8(r31)
    lwz r3, 0x90(r31)
    lwz r0, 0x70(r31)
    cmpw r3, r0
    bge lbl_80026B18
    addi r0, r3, 0x1
    stw r0, 0x90(r31)
    b lbl_80026B48
lbl_80026B18:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x50(r31)
    b lbl_80026B48
lbl_80026B28:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_80026B48
    lfs f0, 0x15c(r31)
    stfs f0, 0xf0(r31)
    lfs f0, 0x160(r31)
    stfs f0, 0xf4(r31)
    lfs f0, 0x164(r31)
    stfs f0, 0xf8(r31)
lbl_80026B48:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80026B5C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    mr r31, r3
    lwz r3, 0x50(r3)
    clrlwi. r0, r3, 31
    beq lbl_80026D28
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80026C1C
    rlwinm r0, r3, 0, 21, 19
    lfs f3, lbl_80278548(r2)
    stw r0, 0x50(r31)
    addi r3, r31, 0x210
    lfs f1, 0x1b4(r31)
    lfs f0, 0x1b0(r31)
    fmuls f2, f3, f1
    lfs f1, 0x1b8(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r4, 0xc(r1)
    lwz r5, 0x14(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80026BEC
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r31, 0x120
    bl PSMTXMultVec
    b lbl_80026C1C
lbl_80026BEC:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x120(r31)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0x124(r31)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x128(r31)
lbl_80026C1C:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80026CB0
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x184(r31)
    lfs f0, 0x180(r31)
    fmuls f2, f3, f1
    lfs f1, 0x188(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r4, 0x14(r1)
    lwz r5, 0xc(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80026C80
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r31, 0x150
    bl PSMTXMultVec
    b lbl_80026CB0
lbl_80026C80:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x150(r31)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0x154(r31)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x158(r31)
lbl_80026CB0:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80026D08
    lwz r6, 0x5c(r31)
    addi r3, r31, 0xe4
    lwz r7, 0x6c(r31)
    addi r4, r31, 0x120
    lwz r8, 0x7c(r31)
    addi r5, r31, 0x150
    lwz r9, 0x8c(r31)
    bl fn_80028580
    lwz r3, 0x8c(r31)
    lwz r0, 0x6c(r31)
    cmpw r3, r0
    bge lbl_80026CF8
    addi r0, r3, 0x1
    stw r0, 0x8c(r31)
    b lbl_80026D28
lbl_80026CF8:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x50(r31)
    b lbl_80026D28
lbl_80026D08:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80026D28
    lfs f0, 0x150(r31)
    stfs f0, 0xe4(r31)
    lfs f0, 0x154(r31)
    stfs f0, 0xe8(r31)
    lfs f0, 0x158(r31)
    stfs f0, 0xec(r31)
lbl_80026D28:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80026ED8
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_80026DCC
    rlwinm r0, r3, 0, 20, 18
    lfs f3, lbl_80278548(r2)
    stw r0, 0x50(r31)
    addi r3, r31, 0x210
    lfs f1, 0x1c0(r31)
    lfs f0, 0x1bc(r31)
    fmuls f2, f3, f1
    lfs f1, 0x1c4(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r4, 0x14(r1)
    lwz r5, 0xc(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80026D9C
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r31, 0x12c
    bl PSMTXMultVec
    b lbl_80026DCC
lbl_80026D9C:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x12c(r31)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0x130(r31)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x134(r31)
lbl_80026DCC:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80026E60
    lfs f3, lbl_80278548(r2)
    addi r3, r31, 0x210
    lfs f1, 0x190(r31)
    lfs f0, 0x18c(r31)
    fmuls f2, f3, f1
    lfs f1, 0x194(r31)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r4, 0x14(r1)
    lwz r5, 0xc(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80026E30
    addi r3, r31, 0x21c
    addi r4, r31, 0x210
    addi r5, r31, 0x15c
    bl PSMTXMultVec
    b lbl_80026E60
lbl_80026E30:
    lfs f1, 0x228(r31)
    lfs f0, 0x210(r31)
    fadds f0, f1, f0
    stfs f0, 0x15c(r31)
    lfs f1, 0x238(r31)
    lfs f0, 0x214(r31)
    fadds f0, f1, f0
    stfs f0, 0x160(r31)
    lfs f1, 0x248(r31)
    lfs f0, 0x218(r31)
    fadds f0, f1, f0
    stfs f0, 0x164(r31)
lbl_80026E60:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80026EB8
    lwz r6, 0x60(r31)
    addi r3, r31, 0xf0
    lwz r7, 0x70(r31)
    addi r4, r31, 0x12c
    lwz r8, 0x80(r31)
    addi r5, r31, 0x15c
    lwz r9, 0x90(r31)
    bl fn_80028580
    lwz r3, 0x90(r31)
    lwz r0, 0x70(r31)
    cmpw r3, r0
    bge lbl_80026EA8
    addi r0, r3, 0x1
    stw r0, 0x90(r31)
    b lbl_80026ED8
lbl_80026EA8:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x50(r31)
    b lbl_80026ED8
lbl_80026EB8:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_80026ED8
    lfs f0, 0x15c(r31)
    stfs f0, 0xf0(r31)
    lfs f0, 0x160(r31)
    stfs f0, 0xf4(r31)
    lfs f0, 0x164(r31)
    stfs f0, 0xf8(r31)
lbl_80026ED8:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_800271D8
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_80026EFC
    rlwinm r0, r3, 0, 11, 9
    stw r0, 0x50(r31)
    lfs f0, 0x1c8(r31)
    stfs f0, 0x138(r31)
lbl_80026EFC:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_80026F10
    lfs f0, 0x198(r31)
    stfs f0, 0x168(r31)
lbl_80026F10:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_800271D8
    lwz r4, 0x94(r31)
    lwz r5, 0x64(r31)
    cmpw r4, r5
    bge lbl_80026F34
    lfs f31, lbl_80278514(r2)
    b lbl_80027180
lbl_80026F34:
    lwz r6, 0x74(r31)
    cmpw r4, r6
    blt lbl_80026F48
    lfs f31, lbl_802784F0(r2)
    b lbl_80027180
lbl_80026F48:
    lwz r3, 0x84(r31)
    addi r0, r3, 0x6
    cmplwi r0, 0x6
    bgt lbl_80027180
    lis r3, jumptable_802074EC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802074EC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    b lbl_80027180
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fmuls f31, f0, f0
    b lbl_80027180
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    b lbl_80027180
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    b lbl_80027180
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x10(r1)
    lfd f1, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f2, f1, f3
    stw r3, 0x8(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f3
    fdivs f31, f2, f1
    fmuls f31, f31, f31
    fsub f31, f0, f31
    frsp f31, f31
    b lbl_80027180
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x10(r1)
    lfd f1, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f2, f1, f3
    stw r3, 0x8(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fsub f31, f0, f1
    frsp f31, f31
    b lbl_80027180
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x10(r1)
    lfd f1, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f2, f1, f3
    stw r3, 0x8(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fsub f31, f0, f1
    frsp f31, f31
lbl_80027180:
    lfs f1, lbl_80278514(r2)
    lfs f3, 0x138(r31)
    lfs f0, 0x168(r31)
    fsubs f1, f1, f31
    lfs f2, lbl_80278548(r2)
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r0, 0xd4(r31)
    lwz r3, 0x94(r31)
    lwz r0, 0x74(r31)
    cmpw r3, r0
    bge lbl_800271CC
    addi r0, r3, 0x1
    stw r0, 0x94(r31)
    b lbl_800271D8
lbl_800271CC:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x50(r31)
lbl_800271D8:
    lwz r3, 0x50(r31)
    rlwinm. r0, r3, 0, 9, 9
    beq lbl_800274D8
    rlwinm. r0, r3, 0, 5, 5
    beq lbl_800271FC
    rlwinm r0, r3, 0, 6, 4
    stw r0, 0x50(r31)
    lfs f0, 0x1d4(r31)
    stfs f0, 0x144(r31)
lbl_800271FC:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80027210
    lfs f0, 0x1a4(r31)
    stfs f0, 0x174(r31)
lbl_80027210:
    lwz r0, 0x50(r31)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800274D8
    lwz r4, 0x98(r31)
    lwz r5, 0x68(r31)
    cmpw r4, r5
    bge lbl_80027234
    lfs f31, lbl_80278514(r2)
    b lbl_80027480
lbl_80027234:
    lwz r6, 0x78(r31)
    cmpw r4, r6
    blt lbl_80027248
    lfs f31, lbl_802784F0(r2)
    b lbl_80027480
lbl_80027248:
    lwz r3, 0x88(r31)
    addi r0, r3, 0x6
    cmplwi r0, 0x6
    bgt lbl_80027480
    lis r3, jumptable_802074D0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802074D0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    b lbl_80027480
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fmuls f31, f0, f0
    b lbl_80027480
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    b lbl_80027480
    subf r4, r4, r6
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f2, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f31, f1, f0
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    fmuls f31, f31, f31
    b lbl_80027480
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x10(r1)
    lfd f1, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f2, f1, f3
    stw r3, 0x8(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f1
    fsub f31, f0, f1
    frsp f31, f31
    b lbl_80027480
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x10(r1)
    lfd f1, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f2, f1, f3
    stw r3, 0x8(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fsub f31, f0, f1
    frsp f31, f31
    b lbl_80027480
    subf r4, r5, r4
    subf r0, r5, r6
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    lfd f0, lbl_80278690(r2)
    stw r3, 0x10(r1)
    lfd f1, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f2, f1, f3
    stw r3, 0x8(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fmuls f1, f1, f1
    fsub f31, f0, f1
    frsp f31, f31
lbl_80027480:
    lfs f1, lbl_80278514(r2)
    lfs f3, 0x144(r31)
    lfs f0, 0x174(r31)
    fsubs f1, f1, f31
    lfs f2, lbl_80278548(r2)
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r0, 0x40(r31)
    lwz r3, 0x98(r31)
    lwz r0, 0x78(r31)
    cmpw r3, r0
    bge lbl_800274CC
    addi r0, r3, 0x1
    stw r0, 0x98(r31)
    b lbl_800274D8
lbl_800274CC:
    lwz r0, 0x50(r31)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x50(r31)
lbl_800274D8:
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800274F4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x50(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80027538
    lwz r5, 0x24(r30)
    addi r4, r30, 0x21c
    lwz r6, 0x1c(r30)
    li r8, 0x1
    lwz r7, 0x20(r30)
    bl fn_8001DE8C
    b lbl_80027550
lbl_80027538:
    lwz r5, 0x24(r30)
    addi r4, r30, 0x21c
    lwz r6, 0x1c(r30)
    li r8, 0x0
    lwz r7, 0x20(r30)
    bl fn_8001DE8C
lbl_80027550:
    lwz r3, 0x50(r30)
    rlwinm. r0, r3, 0, 16, 16
    bne lbl_80027564
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_80027574
lbl_80027564:
    mr r3, r30
    mr r4, r31
    bl fn_80024ADC
    b lbl_800275B0
lbl_80027574:
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_8002758C
    mr r3, r30
    mr r4, r31
    bl fn_80026734
    b lbl_800275B0
lbl_8002758C:
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_800275A4
    mr r3, r30
    mr r4, r31
    bl fn_80025EC8
    b lbl_800275B0
lbl_800275A4:
    mr r3, r30
    mr r4, r31
    bl fn_80026B5C
lbl_800275B0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800275C8() {
    nofralloc
    cmpw r10, r8
    bge lbl_800275EC
    lfs f0, 0x0(r4)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r4)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r4)
    stfs f0, 0x8(r3)
    blr
lbl_800275EC:
    cmpw r10, r9
    blt lbl_8002761C
    subi r0, r7, 0x1
    mulli r0, r0, 0xc
    add r4, r4, r0
    lfs f0, 0x0(r4)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r4)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r4)
    stfs f0, 0x8(r3)
    blr
lbl_8002761C:
    subi r8, r7, 0x1
    li r9, 0x0
    b lbl_80027654
lbl_80027628:
    add r7, r9, r8
    srwi r0, r7, 31
    add r0, r0, r7
    srawi r7, r0, 1
    slwi r0, r7, 2
    lfsx f0, r6, r0
    fcmpo cr0, f0, f1
    bge lbl_80027650
    addi r9, r7, 0x1
    b lbl_80027654
lbl_80027650:
    mr r8, r7
lbl_80027654:
    cmpw r9, r8
    blt lbl_80027628
    cmpwi r9, 0x0
    ble lbl_80027668
    subi r9, r9, 0x1
lbl_80027668:
    mulli r8, r9, 0xc
    slwi r0, r9, 2
    lfsx f2, r6, r0
    add r7, r6, r0
    lfs f6, lbl_80278688(r2)
    add r6, r5, r8
    lfsx f7, r5, r8
    add r5, r4, r8
    lfs f4, 0xc(r6)
    fsubs f1, f1, f2
    lfs f0, 0x4(r7)
    fsubs f5, f4, f7
    lfsx f8, r4, r8
    lfs f3, 0xc(r5)
    fsubs f2, f0, f2
    fmadds f4, f6, f7, f4
    lfs f0, lbl_802786BC(r2)
    fmuls f5, f1, f5
    fsubs f3, f3, f8
    fdivs f5, f5, f2
    fdivs f3, f3, f2
    fmadds f5, f0, f7, f5
    fnmsubs f3, f2, f4, f3
    fmadds f3, f1, f5, f3
    fmadds f3, f1, f3, f8
    stfs f3, 0x0(r3)
    lfs f7, 0x4(r6)
    lfs f4, 0x10(r6)
    lfs f8, 0x4(r5)
    fsubs f5, f4, f7
    lfs f3, 0x10(r5)
    fmadds f4, f6, f7, f4
    fsubs f3, f3, f8
    fmuls f5, f1, f5
    fdivs f3, f3, f2
    fdivs f5, f5, f2
    fmadds f5, f0, f7, f5
    fnmsubs f3, f2, f4, f3
    fmadds f3, f1, f5, f3
    fmadds f3, f1, f3, f8
    stfs f3, 0x4(r3)
    lfs f7, 0x8(r6)
    lfs f4, 0x14(r6)
    lfs f8, 0x8(r5)
    fsubs f5, f4, f7
    lfs f3, 0x14(r5)
    fmadds f4, f6, f7, f4
    fsubs f3, f3, f8
    fmuls f5, f1, f5
    fdivs f3, f3, f2
    fdivs f5, f5, f2
    fmadds f5, f0, f7, f5
    fnmsubs f0, f2, f4, f3
    fmadds f0, f1, f5, f0
    fmadds f0, f1, f0, f8
    stfs f0, 0x8(r3)
    blr
}

asm void fn_8002774C() {
    nofralloc
    stwu r1, -0xd0(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stfd f30, 0xb0(r1)
    psq_st f30, 0xb8(r1), 0, 0
    stmw r24, 0x90(r1)
    lfs f4, lbl_802784F0(r2)
    subi r0, r3, 0x1
    addi r7, r5, 0xc
    addi r8, r4, 0x4
    stfs f4, 0x0(r4)
    mtctr r0
    cmpwi r3, 0x1
    ble lbl_80027820
lbl_80027784:
    lfs f1, 0x4(r7)
    lfs f0, -0x8(r7)
    lfs f3, 0x0(r7)
    fsubs f5, f1, f0
    lfs f0, -0xc(r7)
    lfs f2, 0x8(r7)
    fsubs f3, f3, f0
    lfs f1, -0x4(r7)
    fmuls f0, f5, f5
    fsubs f1, f2, f1
    fmadds f0, f3, f3, f0
    fmadds f5, f1, f1, f0
    fcmpo cr0, f5, f4
    ble lbl_80027808
    frsqrte f1, f5
    lfd f3, lbl_80278660(r2)
    lfd f2, lbl_802786C0(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f5, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f5, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f5, f0, f2
    fmul f0, f1, f0
    fmul f0, f5, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f5, 0x8(r1)
lbl_80027808:
    lfs f0, -0x4(r8)
    addi r7, r7, 0xc
    fadds f0, f0, f5
    stfs f0, 0x0(r8)
    addi r8, r8, 0x4
    bdnz lbl_80027784
lbl_80027820:
    cmpwi r3, 0x1
    li r10, 0x1
    ble lbl_80027920
    subi r0, r3, 0x1
    subi r8, r3, 0x8
    cmpwi r0, 0x8
    ble lbl_800278E8
    addi r0, r8, 0x6
    slwi r7, r3, 2
    srwi r0, r0, 3
    addi r9, r4, 0x4
    subi r7, r7, 0x4
    mtctr r0
    cmpwi r8, 0x1
    ble lbl_800278E8
lbl_8002785C:
    lfs f1, 0x0(r9)
    addi r10, r10, 0x8
    lfsx f0, r4, r7
    fdivs f0, f1, f0
    stfs f0, 0x0(r9)
    lfs f1, 0x4(r9)
    lfsx f0, r4, r7
    fdivs f0, f1, f0
    stfs f0, 0x4(r9)
    lfs f1, 0x8(r9)
    lfsx f0, r4, r7
    fdivs f0, f1, f0
    stfs f0, 0x8(r9)
    lfs f1, 0xc(r9)
    lfsx f0, r4, r7
    fdivs f0, f1, f0
    stfs f0, 0xc(r9)
    lfs f1, 0x10(r9)
    lfsx f0, r4, r7
    fdivs f0, f1, f0
    stfs f0, 0x10(r9)
    lfs f1, 0x14(r9)
    lfsx f0, r4, r7
    fdivs f0, f1, f0
    stfs f0, 0x14(r9)
    lfs f1, 0x18(r9)
    lfsx f0, r4, r7
    fdivs f0, f1, f0
    stfs f0, 0x18(r9)
    lfs f1, 0x1c(r9)
    lfsx f0, r4, r7
    fdivs f0, f1, f0
    stfs f0, 0x1c(r9)
    addi r9, r9, 0x20
    bdnz lbl_8002785C
lbl_800278E8:
    slwi r8, r10, 2
    slwi r7, r3, 2
    subf r0, r10, r3
    add r8, r4, r8
    subi r7, r7, 0x4
    mtctr r0
    cmpw r10, r3
    bge lbl_80027920
lbl_80027908:
    lfs f1, 0x0(r8)
    lfsx f0, r4, r7
    fdivs f0, f1, f0
    stfs f0, 0x0(r8)
    addi r8, r8, 0x4
    bdnz lbl_80027908
lbl_80027920:
    mulli r9, r3, 0xc
    lfs f0, lbl_802784F0(r2)
    subic. r0, r3, 0x1
    stfs f0, 0x0(r6)
    li r24, 0x0
    add r8, r6, r9
    stfs f0, -0xc(r8)
    ble lbl_80027AF4
    subi r0, r3, 0x1
    subi r7, r3, 0x9
    cmpwi r0, 0x8
    ble lbl_80027A88
    addi r0, r7, 0x7
    mr r10, r4
    srwi r0, r0, 3
    mr r12, r5
    addi r11, r1, 0x4c
    addi r29, r1, 0xc
    mtctr r0
    cmpwi r7, 0x0
    ble lbl_80027A88
lbl_80027974:
    lfs f5, 0x4(r10)
    addi r24, r24, 0x8
    lfs f0, 0x0(r10)
    lfs f3, 0x8(r10)
    fsubs f4, f5, f0
    lfs f2, 0xc(r10)
    fsubs f7, f3, f5
    lfs f1, 0x10(r10)
    fsubs f6, f2, f3
    lfs f0, 0x14(r10)
    stfs f4, 0x0(r11)
    fsubs f5, f1, f2
    lfs f2, 0x18(r10)
    fsubs f3, f0, f1
    lfs f10, 0x0(r11)
    lfs f1, 0x1c(r10)
    fsubs f4, f2, f0
    stfs f7, 0x4(r11)
    lfsu f0, 0x20(r10)
    fsubs f2, f1, f2
    lfs f13, 0x4(r11)
    fsubs f0, f0, f1
    lfs f7, 0xc(r12)
    stfs f6, 0x8(r11)
    lfs f1, 0x0(r12)
    lfs f11, 0x8(r11)
    fsubs f6, f7, f1
    lfs f8, 0x18(r12)
    stfs f5, 0xc(r11)
    fsubs f30, f8, f7
    lfs f1, 0x24(r12)
    fdivs f31, f6, f10
    lfs f9, 0xc(r11)
    lfs f5, 0x30(r12)
    stfs f3, 0x10(r11)
    lfs f6, 0x3c(r12)
    lfs f7, 0x10(r11)
    fsubs f12, f1, f8
    stfs f4, 0x14(r11)
    fsubs f8, f6, f5
    lfs f3, 0x48(r12)
    fsubs f10, f5, f1
    lfs f4, 0x54(r12)
    lfsu f1, 0x60(r12)
    fsubs f6, f3, f6
    lfs f5, 0x14(r11)
    fdivs f13, f30, f13
    stfs f31, 0x4(r29)
    stfs f2, 0x18(r11)
    lfs f2, 0x18(r11)
    stfs f0, 0x1c(r11)
    lfs f0, 0x1c(r11)
    fsubs f3, f4, f3
    stfs f13, 0x8(r29)
    fsubs f1, f1, f4
    addi r11, r11, 0x20
    fdivs f11, f12, f11
    fdivs f4, f10, f9
    stfs f11, 0xc(r29)
    stfs f4, 0x10(r29)
    fdivs f7, f8, f7
    fdivs f4, f6, f5
    stfs f7, 0x14(r29)
    fdivs f2, f3, f2
    stfs f4, 0x18(r29)
    fdivs f0, f1, f0
    stfs f2, 0x1c(r29)
    stfsu f0, 0x20(r29)
    bdnz lbl_80027974
lbl_80027A88:
    mulli r10, r24, 0xc
    subi r7, r3, 0x1
    slwi r25, r24, 2
    addi r12, r1, 0x4c
    addi r29, r1, 0xc
    subf r0, r24, r7
    add r11, r4, r25
    add r12, r12, r25
    add r10, r5, r10
    add r29, r29, r25
    mtctr r0
    cmpw r24, r7
    bge lbl_80027AF4
lbl_80027ABC:
    lfs f2, 0x4(r11)
    lfs f0, 0x0(r11)
    addi r11, r11, 0x4
    lfs f1, 0xc(r10)
    fsubs f2, f2, f0
    lfs f0, 0x0(r10)
    addi r10, r10, 0xc
    fsubs f1, f1, f0
    stfs f2, 0x0(r12)
    lfs f0, 0x0(r12)
    addi r12, r12, 0x4
    fdivs f0, f1, f0
    stfsu f0, 0x4(r29)
    bdnz lbl_80027ABC
lbl_80027AF4:
    lfs f1, 0x14(r1)
    subi r12, r3, 0x2
    lfs f0, 0x10(r1)
    addi r7, r1, 0x10
    addi r10, r1, 0x50
    lfs f2, 0x4c(r1)
    fsubs f0, f1, f0
    lfs f1, 0x0(r6)
    lfs f5, lbl_80278688(r2)
    cmpwi r12, 0x1
    mr r29, r7
    mr r30, r10
    fnmsubs f0, f2, f1, f0
    addi r31, r6, 0xc
    addi r28, r4, 0x4
    subi r11, r12, 0x1
    stfs f0, 0xc(r6)
    lfs f1, 0x8(r4)
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    fmuls f0, f5, f0
    stfs f0, 0x10(r1)
    ble lbl_80027C34
    srwi. r0, r11, 1
    mtctr r0
    beq lbl_80027BE8
lbl_80027B5C:
    lfs f4, 0x0(r30)
    lfs f0, 0x0(r29)
    lfs f1, 0x8(r29)
    fdivs f2, f4, f0
    lfs f0, 0x4(r29)
    lfs f3, 0x0(r31)
    fsubs f1, f1, f0
    fmuls f0, f2, f4
    lfs f4, 0x4(r30)
    addi r30, r30, 0x8
    fnmsubs f1, f2, f3, f1
    stfs f1, 0xc(r31)
    lfs f2, 0x8(r28)
    lfs f1, 0x0(r28)
    lfs f3, 0xc(r31)
    fsubs f1, f2, f1
    fmsubs f0, f5, f1, f0
    stfs f0, 0x4(r29)
    lfs f0, 0x4(r29)
    lfs f1, 0xc(r29)
    fdivs f2, f4, f0
    lfs f0, 0x8(r29)
    fsubs f1, f1, f0
    fmuls f0, f2, f4
    fnmsubs f1, f2, f3, f1
    stfsu f1, 0x18(r31)
    lfs f2, 0xc(r28)
    lfs f1, 0x4(r28)
    addi r28, r28, 0x8
    fsubs f1, f2, f1
    fmsubs f0, f5, f1, f0
    stfsu f0, 0x8(r29)
    bdnz lbl_80027B5C
    andi. r11, r11, 0x1
    beq lbl_80027C34
lbl_80027BE8:
    mtctr r11
lbl_80027BEC:
    lfs f4, 0x0(r30)
    addi r30, r30, 0x4
    lfs f0, 0x0(r29)
    lfs f1, 0x8(r29)
    fdivs f2, f4, f0
    lfs f0, 0x4(r29)
    lfs f3, 0x0(r31)
    fsubs f1, f1, f0
    fmuls f0, f2, f4
    fnmsubs f1, f2, f3, f1
    stfsu f1, 0xc(r31)
    lfs f2, 0x8(r28)
    lfs f1, 0x0(r28)
    addi r28, r28, 0x4
    fsubs f1, f2, f1
    fmsubs f0, f5, f1, f0
    stfsu f0, 0x4(r29)
    bdnz lbl_80027BEC
lbl_80027C34:
    add r29, r6, r9
    slwi r0, r3, 2
    addi r11, r1, 0x44
    lfs f1, -0xc(r8)
    lfsx f2, r11, r0
    mulli r8, r12, 0xc
    lfs f0, -0x18(r29)
    cmpwi r12, 0x0
    slwi r25, r12, 2
    fnmsubs f0, f2, f1, f0
    addi r30, r1, 0x4c
    addi r31, r1, 0xc
    add r28, r6, r8
    add r30, r30, r25
    stfs f0, -0x18(r29)
    add r31, r31, r25
    ble lbl_80027D3C
    srwi. r8, r12, 2
    mtctr r8
    beq lbl_80027D0C
lbl_80027C84:
    lfs f3, 0x0(r30)
    lfs f2, 0xc(r28)
    lfs f0, 0x0(r28)
    lfs f1, 0x0(r31)
    fnmsubs f0, f3, f2, f0
    lfs f3, -0x4(r30)
    fdivs f0, f0, f1
    lfs f1, -0x4(r31)
    stfs f0, 0x0(r28)
    lfs f2, 0x0(r28)
    lfs f0, -0xc(r28)
    fnmsubs f0, f3, f2, f0
    lfs f3, -0x8(r30)
    fdivs f0, f0, f1
    lfs f1, -0x8(r31)
    stfs f0, -0xc(r28)
    lfs f2, -0xc(r28)
    lfs f0, -0x18(r28)
    fnmsubs f0, f3, f2, f0
    lfs f3, -0xc(r30)
    subi r30, r30, 0x10
    fdivs f0, f0, f1
    lfs f1, -0xc(r31)
    subi r31, r31, 0x10
    stfs f0, -0x18(r28)
    lfs f2, -0x18(r28)
    lfs f0, -0x24(r28)
    fnmsubs f0, f3, f2, f0
    fdivs f0, f0, f1
    stfs f0, -0x24(r28)
    subi r28, r28, 0x30
    bdnz lbl_80027C84
    andi. r12, r12, 0x3
    beq lbl_80027D3C
lbl_80027D0C:
    mtctr r12
lbl_80027D10:
    lfs f3, 0x0(r30)
    subi r30, r30, 0x4
    lfs f2, 0xc(r28)
    lfs f0, 0x0(r28)
    lfs f1, 0x0(r31)
    subi r31, r31, 0x4
    fnmsubs f0, f3, f2, f0
    fdivs f0, f0, f1
    stfs f0, 0x0(r28)
    subi r28, r28, 0xc
    bdnz lbl_80027D10
lbl_80027D3C:
    lfs f0, lbl_802784F0(r2)
    add r8, r6, r9
    subic. r12, r3, 0x1
    li r12, 0x0
    stfs f0, 0x4(r6)
    stfs f0, -0x8(r8)
    ble lbl_80027F10
    subi r29, r3, 0x1
    subi r30, r3, 0x9
    cmpwi r29, 0x8
    ble lbl_80027EA4
    addi r31, r30, 0x7
    mr r28, r4
    srwi r31, r31, 3
    mr r27, r5
    addi r29, r1, 0x4c
    addi r26, r1, 0xc
    mtctr r31
    cmpwi r30, 0x0
    ble lbl_80027EA4
lbl_80027D8C:
    lfs f5, 0x4(r28)
    addi r12, r12, 0x8
    lfs f0, 0x0(r28)
    lfs f3, 0x8(r28)
    fsubs f4, f5, f0
    lfs f2, 0xc(r28)
    fsubs f7, f3, f5
    lfs f1, 0x10(r28)
    fsubs f6, f2, f3
    lfs f0, 0x14(r28)
    stfs f4, 0x0(r29)
    fsubs f5, f1, f2
    lfs f2, 0x18(r28)
    fsubs f3, f0, f1
    lfs f10, 0x0(r29)
    lfs f1, 0x1c(r28)
    fsubs f4, f2, f0
    stfs f7, 0x4(r29)
    lfsu f0, 0x20(r28)
    fsubs f2, f1, f2
    lfs f13, 0x4(r29)
    fsubs f0, f0, f1
    lfs f7, 0x10(r27)
    stfs f6, 0x8(r29)
    lfs f1, 0x4(r27)
    lfs f11, 0x8(r29)
    fsubs f6, f7, f1
    lfs f8, 0x1c(r27)
    stfs f5, 0xc(r29)
    fsubs f30, f8, f7
    lfs f1, 0x28(r27)
    fdivs f31, f6, f10
    lfs f9, 0xc(r29)
    lfs f5, 0x34(r27)
    stfs f3, 0x10(r29)
    lfs f6, 0x40(r27)
    lfs f7, 0x10(r29)
    fsubs f12, f1, f8
    stfs f4, 0x14(r29)
    fsubs f10, f5, f1
    lfs f3, 0x4c(r27)
    fsubs f8, f6, f5
    lfs f5, 0x14(r29)
    stfs f2, 0x18(r29)
    fdivs f13, f30, f13
    lfs f4, 0x58(r27)
    lfs f1, 0x64(r27)
    addi r27, r27, 0x60
    stfs f31, 0x4(r26)
    lfs f2, 0x18(r29)
    fsubs f6, f3, f6
    stfs f0, 0x1c(r29)
    fsubs f3, f4, f3
    fsubs f1, f1, f4
    lfs f0, 0x1c(r29)
    fdivs f11, f12, f11
    stfs f13, 0x8(r26)
    addi r29, r29, 0x20
    fdivs f4, f10, f9
    stfs f11, 0xc(r26)
    stfs f4, 0x10(r26)
    fdivs f7, f8, f7
    fdivs f4, f6, f5
    stfs f7, 0x14(r26)
    fdivs f2, f3, f2
    stfs f4, 0x18(r26)
    fdivs f0, f1, f0
    stfs f2, 0x1c(r26)
    stfsu f0, 0x20(r26)
    bdnz lbl_80027D8C
lbl_80027EA4:
    mulli r30, r12, 0xc
    subi r29, r3, 0x1
    slwi r24, r12, 2
    addi r27, r1, 0x4c
    addi r25, r1, 0xc
    subf r31, r12, r29
    add r26, r4, r24
    add r27, r27, r24
    add r28, r5, r30
    add r25, r25, r24
    mtctr r31
    cmpw r12, r29
    bge lbl_80027F10
lbl_80027ED8:
    lfs f2, 0x4(r26)
    lfs f0, 0x0(r26)
    addi r26, r26, 0x4
    lfs f1, 0x10(r28)
    fsubs f2, f2, f0
    lfs f0, 0x4(r28)
    addi r28, r28, 0xc
    fsubs f1, f1, f0
    stfs f2, 0x0(r27)
    lfs f0, 0x0(r27)
    addi r27, r27, 0x4
    fdivs f0, f1, f0
    stfsu f0, 0x4(r25)
    bdnz lbl_80027ED8
lbl_80027F10:
    lfs f1, 0x14(r1)
    subi r30, r3, 0x2
    lfs f0, 0x10(r1)
    cmpwi r30, 0x1
    lfs f2, 0x4c(r1)
    mr r25, r7
    fsubs f0, f1, f0
    lfs f1, 0x4(r6)
    lfs f5, lbl_80278688(r2)
    mr r26, r10
    addi r27, r6, 0xc
    addi r28, r4, 0x4
    fnmsubs f0, f2, f1, f0
    subi r31, r30, 0x1
    stfs f0, 0x10(r6)
    lfs f1, 0x8(r4)
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    fmuls f0, f5, f0
    stfs f0, 0x10(r1)
    ble lbl_80028050
    srwi. r12, r31, 1
    mtctr r12
    beq lbl_80028000
lbl_80027F70:
    lfs f4, 0x0(r26)
    lfs f0, 0x0(r25)
    lfs f1, 0x8(r25)
    fdivs f2, f4, f0
    lfs f0, 0x4(r25)
    lfs f3, 0x4(r27)
    fsubs f1, f1, f0
    fmuls f0, f2, f4
    lfs f4, 0x4(r26)
    addi r26, r26, 0x8
    fnmsubs f1, f2, f3, f1
    stfs f1, 0x10(r27)
    lfs f2, 0x8(r28)
    lfs f1, 0x0(r28)
    lfs f3, 0x10(r27)
    fsubs f1, f2, f1
    fmsubs f0, f5, f1, f0
    stfs f0, 0x4(r25)
    lfs f0, 0x4(r25)
    lfs f1, 0xc(r25)
    fdivs f2, f4, f0
    lfs f0, 0x8(r25)
    fsubs f1, f1, f0
    fmuls f0, f2, f4
    fnmsubs f1, f2, f3, f1
    stfs f1, 0x1c(r27)
    addi r27, r27, 0x18
    lfs f2, 0xc(r28)
    lfs f1, 0x4(r28)
    addi r28, r28, 0x8
    fsubs f1, f2, f1
    fmsubs f0, f5, f1, f0
    stfsu f0, 0x8(r25)
    bdnz lbl_80027F70
    andi. r31, r31, 0x1
    beq lbl_80028050
lbl_80028000:
    mtctr r31
lbl_80028004:
    lfs f4, 0x0(r26)
    addi r26, r26, 0x4
    lfs f0, 0x0(r25)
    lfs f1, 0x8(r25)
    fdivs f2, f4, f0
    lfs f0, 0x4(r25)
    lfs f3, 0x4(r27)
    fsubs f1, f1, f0
    fmuls f0, f2, f4
    fnmsubs f1, f2, f3, f1
    stfs f1, 0x10(r27)
    addi r27, r27, 0xc
    lfs f2, 0x8(r28)
    lfs f1, 0x0(r28)
    addi r28, r28, 0x4
    fsubs f1, f2, f1
    fmsubs f0, f5, f1, f0
    stfsu f0, 0x4(r25)
    bdnz lbl_80028004
lbl_80028050:
    add r29, r6, r9
    lfsx f2, r11, r0
    lfs f1, -0x8(r8)
    mulli r8, r30, 0xc
    lfs f0, -0x14(r29)
    cmpwi r30, 0x0
    slwi r24, r30, 2
    fnmsubs f0, f2, f1, f0
    addi r26, r1, 0x4c
    addi r27, r1, 0xc
    mr r12, r30
    add r25, r6, r8
    add r26, r26, r24
    stfs f0, -0x14(r29)
    add r27, r27, r24
    ble lbl_80028154
    srwi. r8, r30, 2
    mtctr r8
    beq lbl_80028124
lbl_8002809C:
    lfs f3, 0x0(r26)
    lfs f2, 0x10(r25)
    lfs f0, 0x4(r25)
    lfs f1, 0x0(r27)
    fnmsubs f0, f3, f2, f0
    lfs f3, -0x4(r26)
    fdivs f0, f0, f1
    lfs f1, -0x4(r27)
    stfs f0, 0x4(r25)
    lfs f2, 0x4(r25)
    lfs f0, -0x8(r25)
    fnmsubs f0, f3, f2, f0
    lfs f3, -0x8(r26)
    fdivs f0, f0, f1
    lfs f1, -0x8(r27)
    stfs f0, -0x8(r25)
    lfs f2, -0x8(r25)
    lfs f0, -0x14(r25)
    fnmsubs f0, f3, f2, f0
    lfs f3, -0xc(r26)
    subi r26, r26, 0x10
    fdivs f0, f0, f1
    lfs f1, -0xc(r27)
    subi r27, r27, 0x10
    stfs f0, -0x14(r25)
    lfs f2, -0x14(r25)
    lfs f0, -0x20(r25)
    fnmsubs f0, f3, f2, f0
    fdivs f0, f0, f1
    stfs f0, -0x20(r25)
    subi r25, r25, 0x30
    bdnz lbl_8002809C
    andi. r12, r12, 0x3
    beq lbl_80028154
lbl_80028124:
    mtctr r12
lbl_80028128:
    lfs f3, 0x0(r26)
    subi r26, r26, 0x4
    lfs f2, 0x10(r25)
    lfs f0, 0x4(r25)
    lfs f1, 0x0(r27)
    subi r27, r27, 0x4
    fnmsubs f0, f3, f2, f0
    fdivs f0, f0, f1
    stfs f0, 0x4(r25)
    subi r25, r25, 0xc
    bdnz lbl_80028128
lbl_80028154:
    lfs f0, lbl_802784F0(r2)
    add r8, r6, r9
    subic. r12, r3, 0x1
    li r12, 0x0
    stfs f0, 0x8(r6)
    stfs f0, -0x4(r8)
    ble lbl_80028328
    subi r29, r3, 0x1
    subi r30, r3, 0x9
    cmpwi r29, 0x8
    ble lbl_800282BC
    addi r31, r30, 0x7
    mr r25, r4
    srwi r31, r31, 3
    mr r27, r5
    addi r26, r1, 0x4c
    addi r28, r1, 0xc
    mtctr r31
    cmpwi r30, 0x0
    ble lbl_800282BC
lbl_800281A4:
    lfs f5, 0x4(r25)
    addi r12, r12, 0x8
    lfs f0, 0x0(r25)
    lfs f3, 0x8(r25)
    fsubs f4, f5, f0
    lfs f2, 0xc(r25)
    fsubs f7, f3, f5
    lfs f1, 0x10(r25)
    fsubs f6, f2, f3
    lfs f0, 0x14(r25)
    stfs f4, 0x0(r26)
    fsubs f5, f1, f2
    lfs f2, 0x18(r25)
    fsubs f3, f0, f1
    lfs f10, 0x0(r26)
    lfs f1, 0x1c(r25)
    fsubs f4, f2, f0
    stfs f7, 0x4(r26)
    lfsu f0, 0x20(r25)
    fsubs f2, f1, f2
    lfs f13, 0x4(r26)
    fsubs f0, f0, f1
    lfs f7, 0x14(r27)
    stfs f6, 0x8(r26)
    lfs f1, 0x8(r27)
    lfs f11, 0x8(r26)
    fsubs f6, f7, f1
    lfs f8, 0x20(r27)
    stfs f5, 0xc(r26)
    fsubs f31, f8, f7
    lfs f1, 0x2c(r27)
    fdivs f30, f6, f10
    lfs f9, 0xc(r26)
    lfs f5, 0x38(r27)
    stfs f3, 0x10(r26)
    lfs f6, 0x44(r27)
    lfs f7, 0x10(r26)
    fsubs f12, f1, f8
    stfs f4, 0x14(r26)
    fsubs f10, f5, f1
    lfs f3, 0x50(r27)
    fsubs f8, f6, f5
    lfs f5, 0x14(r26)
    stfs f2, 0x18(r26)
    fdivs f13, f31, f13
    lfs f4, 0x5c(r27)
    lfs f1, 0x68(r27)
    addi r27, r27, 0x60
    stfs f30, 0x4(r28)
    lfs f2, 0x18(r26)
    fsubs f6, f3, f6
    stfs f0, 0x1c(r26)
    fsubs f3, f4, f3
    fsubs f1, f1, f4
    lfs f0, 0x1c(r26)
    fdivs f11, f12, f11
    stfs f13, 0x8(r28)
    addi r26, r26, 0x20
    fdivs f4, f10, f9
    stfs f11, 0xc(r28)
    stfs f4, 0x10(r28)
    fdivs f7, f8, f7
    fdivs f4, f6, f5
    stfs f7, 0x14(r28)
    fdivs f2, f3, f2
    stfs f4, 0x18(r28)
    fdivs f0, f1, f0
    stfs f2, 0x1c(r28)
    stfsu f0, 0x20(r28)
    bdnz lbl_800281A4
lbl_800282BC:
    mulli r29, r12, 0xc
    subi r30, r3, 0x1
    slwi r24, r12, 2
    addi r26, r1, 0x4c
    addi r27, r1, 0xc
    subf r31, r12, r30
    add r25, r4, r24
    add r26, r26, r24
    add r5, r5, r29
    add r27, r27, r24
    mtctr r31
    cmpw r12, r30
    bge lbl_80028328
lbl_800282F0:
    lfs f2, 0x4(r25)
    lfs f0, 0x0(r25)
    addi r25, r25, 0x4
    lfs f1, 0x14(r5)
    fsubs f2, f2, f0
    lfs f0, 0x8(r5)
    addi r5, r5, 0xc
    fsubs f1, f1, f0
    stfs f2, 0x0(r26)
    lfs f0, 0x0(r26)
    addi r26, r26, 0x4
    fdivs f0, f1, f0
    stfsu f0, 0x4(r27)
    bdnz lbl_800282F0
lbl_80028328:
    lfs f1, 0x14(r1)
    subi r12, r3, 0x2
    lfs f0, 0x10(r1)
    cmpwi r12, 0x1
    lfs f2, 0x4c(r1)
    addi r25, r6, 0xc
    fsubs f0, f1, f0
    lfs f1, 0x8(r6)
    lfs f5, lbl_80278688(r2)
    addi r26, r4, 0x4
    subi r5, r12, 0x1
    fnmsubs f0, f2, f1, f0
    stfs f0, 0x14(r6)
    lfs f1, 0x8(r4)
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    fmuls f0, f5, f0
    stfs f0, 0x10(r1)
    ble lbl_80028460
    srwi. r3, r5, 1
    mtctr r3
    beq lbl_80028410
lbl_80028380:
    lfs f4, 0x0(r10)
    lfs f0, 0x0(r7)
    lfs f1, 0x8(r7)
    fdivs f2, f4, f0
    lfs f0, 0x4(r7)
    lfs f3, 0x8(r25)
    fsubs f1, f1, f0
    fmuls f0, f2, f4
    lfs f4, 0x4(r10)
    addi r10, r10, 0x8
    fnmsubs f1, f2, f3, f1
    stfs f1, 0x14(r25)
    lfs f2, 0x8(r26)
    lfs f1, 0x0(r26)
    lfs f3, 0x14(r25)
    fsubs f1, f2, f1
    fmsubs f0, f5, f1, f0
    stfs f0, 0x4(r7)
    lfs f0, 0x4(r7)
    lfs f1, 0xc(r7)
    fdivs f2, f4, f0
    lfs f0, 0x8(r7)
    fsubs f1, f1, f0
    fmuls f0, f2, f4
    fnmsubs f1, f2, f3, f1
    stfs f1, 0x20(r25)
    addi r25, r25, 0x18
    lfs f2, 0xc(r26)
    lfs f1, 0x4(r26)
    addi r26, r26, 0x8
    fsubs f1, f2, f1
    fmsubs f0, f5, f1, f0
    stfsu f0, 0x8(r7)
    bdnz lbl_80028380
    andi. r5, r5, 0x1
    beq lbl_80028460
lbl_80028410:
    mtctr r5
lbl_80028414:
    lfs f4, 0x0(r10)
    addi r10, r10, 0x4
    lfs f0, 0x0(r7)
    lfs f1, 0x8(r7)
    fdivs f2, f4, f0
    lfs f0, 0x4(r7)
    lfs f3, 0x8(r25)
    fsubs f1, f1, f0
    fmuls f0, f2, f4
    fnmsubs f1, f2, f3, f1
    stfs f1, 0x14(r25)
    addi r25, r25, 0xc
    lfs f2, 0x8(r26)
    lfs f1, 0x0(r26)
    addi r26, r26, 0x4
    fsubs f1, f2, f1
    fmsubs f0, f5, f1, f0
    stfsu f0, 0x4(r7)
    bdnz lbl_80028414
lbl_80028460:
    add r4, r6, r9
    lfsx f2, r11, r0
    lfs f1, -0x4(r8)
    mulli r0, r12, 0xc
    lfs f0, -0x10(r4)
    cmpwi r12, 0x0
    slwi r9, r12, 2
    fnmsubs f0, f2, f1, f0
    addi r7, r1, 0x4c
    addi r8, r1, 0xc
    mr r3, r12
    add r5, r6, r0
    add r7, r7, r9
    stfs f0, -0x10(r4)
    add r8, r8, r9
    ble lbl_80028564
    srwi. r0, r12, 2
    mtctr r0
    beq lbl_80028534
lbl_800284AC:
    lfs f3, 0x0(r7)
    lfs f2, 0x14(r5)
    lfs f0, 0x8(r5)
    lfs f1, 0x0(r8)
    fnmsubs f0, f3, f2, f0
    lfs f3, -0x4(r7)
    fdivs f0, f0, f1
    lfs f1, -0x4(r8)
    stfs f0, 0x8(r5)
    lfs f2, 0x8(r5)
    lfs f0, -0x4(r5)
    fnmsubs f0, f3, f2, f0
    lfs f3, -0x8(r7)
    fdivs f0, f0, f1
    lfs f1, -0x8(r8)
    stfs f0, -0x4(r5)
    lfs f2, -0x4(r5)
    lfs f0, -0x10(r5)
    fnmsubs f0, f3, f2, f0
    lfs f3, -0xc(r7)
    subi r7, r7, 0x10
    fdivs f0, f0, f1
    lfs f1, -0xc(r8)
    subi r8, r8, 0x10
    stfs f0, -0x10(r5)
    lfs f2, -0x10(r5)
    lfs f0, -0x1c(r5)
    fnmsubs f0, f3, f2, f0
    fdivs f0, f0, f1
    stfs f0, -0x1c(r5)
    subi r5, r5, 0x30
    bdnz lbl_800284AC
    andi. r3, r3, 0x3
    beq lbl_80028564
lbl_80028534:
    mtctr r3
lbl_80028538:
    lfs f3, 0x0(r7)
    subi r7, r7, 0x4
    lfs f2, 0x14(r5)
    lfs f0, 0x8(r5)
    lfs f1, 0x0(r8)
    subi r8, r8, 0x4
    fnmsubs f0, f3, f2, f0
    fdivs f0, f0, f1
    stfs f0, 0x8(r5)
    subi r5, r5, 0xc
    bdnz lbl_80028538
lbl_80028564:
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    lmw r24, 0x90(r1)
    addi r1, r1, 0xd0
    blr
}

asm void fn_80028580() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    cmpw r9, r6
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    mr r31, r5
    stw r30, 0x78(r1)
    mr r30, r4
    stw r29, 0x74(r1)
    mr r29, r3
    bge lbl_800285C8
    lfs f0, 0x0(r30)
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r30)
    stfs f0, 0x4(r29)
    lfs f0, 0x8(r30)
    stfs f0, 0x8(r29)
    b lbl_80029098
lbl_800285C8:
    cmpw r9, r7
    blt lbl_800285EC
    lfs f0, 0x0(r31)
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r31)
    stfs f0, 0x4(r29)
    lfs f0, 0x8(r31)
    stfs f0, 0x8(r29)
    b lbl_80029098
lbl_800285EC:
    addi r0, r8, 0xc
    cmplwi r0, 0xc
    bgt lbl_80028DBC
    lis r3, jumptable_80207508@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207508@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    subf r4, r9, r7
    subf r0, r6, r7
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x3c(r1)
    lfs f4, 0x0(r31)
    stw r3, 0x38(r1)
    lfs f0, 0x0(r30)
    lfd f1, 0x38(r1)
    stw r0, 0x44(r1)
    fsubs f0, f0, f4
    fsubs f2, f1, f3
    stw r3, 0x40(r1)
    lfd f1, 0x40(r1)
    fsubs f1, f1, f3
    fdivs f2, f2, f1
    fmadds f0, f2, f0, f4
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r4, r9, r7
    subf r0, r6, r7
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x44(r1)
    lfs f4, 0x0(r31)
    stw r3, 0x40(r1)
    lfs f0, 0x0(r30)
    lfd f1, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f0, f0, f4
    fsubs f2, f1, f3
    stw r3, 0x38(r1)
    lfd f1, 0x38(r1)
    fsubs f1, f1, f3
    fdivs f2, f2, f1
    fmuls f2, f2, f2
    fmadds f0, f2, f0, f4
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r4, r9, r7
    subf r0, r6, r7
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x44(r1)
    lfs f4, 0x0(r31)
    stw r3, 0x40(r1)
    lfs f0, 0x0(r30)
    lfd f1, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f0, f0, f4
    fsubs f2, f1, f3
    stw r3, 0x38(r1)
    lfd f1, 0x38(r1)
    fsubs f1, f1, f3
    fdivs f2, f2, f1
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmadds f0, f2, f0, f4
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r4, r9, r7
    subf r0, r6, r7
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x44(r1)
    lfs f4, 0x0(r31)
    stw r3, 0x40(r1)
    lfs f0, 0x0(r30)
    lfd f1, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f0, f0, f4
    fsubs f2, f1, f3
    stw r3, 0x38(r1)
    lfd f1, 0x38(r1)
    fsubs f1, f1, f3
    fdivs f2, f2, f1
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmadds f0, f2, f0, f4
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r4, r6, r9
    subf r0, r6, r7
    lis r3, 0x4330
    lfd f4, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x44(r1)
    lfd f1, lbl_80278690(r2)
    stw r3, 0x40(r1)
    lfs f5, 0x0(r31)
    lfd f0, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f3, f0, f4
    lfs f0, 0x0(r30)
    stw r3, 0x38(r1)
    fsubs f0, f0, f5
    lfd f2, 0x38(r1)
    fsubs f2, f2, f4
    fdivs f2, f3, f2
    fmuls f2, f2, f2
    fsub f2, f1, f2
    frsp f2, f2
    fmadds f0, f2, f0, f5
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r4, r6, r9
    subf r0, r6, r7
    lis r3, 0x4330
    lfd f4, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x44(r1)
    lfd f1, lbl_80278690(r2)
    stw r3, 0x40(r1)
    lfs f5, 0x0(r31)
    lfd f0, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f3, f0, f4
    lfs f0, 0x0(r30)
    stw r3, 0x38(r1)
    fsubs f0, f0, f5
    lfd f2, 0x38(r1)
    fsubs f2, f2, f4
    fdivs f2, f3, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fsub f2, f1, f2
    frsp f2, f2
    fmadds f0, f2, f0, f5
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r4, r6, r9
    subf r0, r6, r7
    lis r3, 0x4330
    lfd f4, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x44(r1)
    lfd f1, lbl_80278690(r2)
    stw r3, 0x40(r1)
    lfs f5, 0x0(r31)
    lfd f0, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f3, f0, f4
    lfs f0, 0x0(r30)
    stw r3, 0x38(r1)
    fsubs f0, f0, f5
    lfd f2, 0x38(r1)
    fsubs f2, f2, f4
    fdivs f2, f3, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fsub f2, f1, f2
    frsp f2, f2
    fmadds f0, f2, f0, f5
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r4, r9, r7
    subf r0, r6, r7
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x44(r1)
    lfs f4, 0x0(r31)
    stw r3, 0x40(r1)
    lfs f0, 0x0(r30)
    lfd f1, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f0, f0, f4
    fsubs f2, f1, f3
    stw r3, 0x38(r1)
    lfd f1, 0x38(r1)
    fsubs f1, f1, f3
    fdivs f2, f2, f1
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmuls f2, f2, f2
    fmadds f0, f2, f0, f4
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r0, r6, r7
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    xoris r4, r9, 0x8000
    stw r0, 0x3c(r1)
    lfd f2, lbl_80278530(r2)
    stw r3, 0x38(r1)
    lfd f1, lbl_802786B0(r2)
    lfd f0, 0x38(r1)
    stw r4, 0x44(r1)
    fsubs f0, f0, f2
    lfs f3, lbl_802786AC(r2)
    stw r3, 0x40(r1)
    fdiv f0, f1, f0
    lfd f1, 0x40(r1)
    fsubs f1, f1, f2
    frsp f0, f0
    fmuls f0, f1, f0
    fmuls f1, f3, f0
    bl sin
    lfd f0, lbl_80278690(r2)
    lfs f2, 0x0(r31)
    fsub f3, f0, f1
    lfs f0, 0x0(r30)
    fsubs f0, f0, f2
    frsp f3, f3
    fmadds f0, f3, f0, f2
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f3, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f3, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r0, r6, r7
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    xoris r4, r9, 0x8000
    stw r0, 0x3c(r1)
    lfd f2, lbl_80278530(r2)
    stw r3, 0x38(r1)
    lfd f1, lbl_802786B0(r2)
    lfd f0, 0x38(r1)
    stw r4, 0x44(r1)
    fsubs f0, f0, f2
    lfs f3, lbl_802786AC(r2)
    stw r3, 0x40(r1)
    fdiv f0, f1, f0
    lfd f1, 0x40(r1)
    fsubs f1, f1, f2
    frsp f0, f0
    fmuls f0, f1, f0
    fmuls f1, f3, f0
    bl sin
    lfd f0, lbl_80278690(r2)
    lfs f2, 0x0(r31)
    fsub f3, f0, f1
    lfs f0, 0x0(r30)
    fsubs f0, f0, f2
    frsp f3, f3
    fmuls f3, f3, f3
    fmadds f0, f3, f0, f2
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f3, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f3, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r0, r6, r7
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    xoris r4, r9, 0x8000
    stw r0, 0x3c(r1)
    lfd f2, lbl_80278530(r2)
    stw r3, 0x38(r1)
    lfd f1, lbl_802786B0(r2)
    lfd f0, 0x38(r1)
    stw r4, 0x44(r1)
    fsubs f0, f0, f2
    lfs f3, lbl_802786AC(r2)
    stw r3, 0x40(r1)
    fdiv f0, f1, f0
    lfd f1, 0x40(r1)
    fsubs f1, f1, f2
    frsp f0, f0
    fmuls f0, f1, f0
    fmuls f1, f3, f0
    bl sin
    lfd f0, lbl_80278690(r2)
    lfs f2, 0x0(r31)
    fsub f3, f0, f1
    lfs f0, 0x0(r30)
    fsubs f0, f0, f2
    frsp f3, f3
    fmuls f3, f3, f3
    fmuls f3, f3, f3
    fmadds f0, f3, f0, f2
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f3, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f3, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r0, r6, r7
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    xoris r4, r9, 0x8000
    stw r0, 0x3c(r1)
    lfd f2, lbl_80278530(r2)
    stw r3, 0x38(r1)
    lfd f1, lbl_802786B0(r2)
    lfd f0, 0x38(r1)
    stw r4, 0x44(r1)
    fsubs f0, f0, f2
    lfs f3, lbl_802786AC(r2)
    stw r3, 0x40(r1)
    fdiv f0, f1, f0
    lfd f1, 0x40(r1)
    fsubs f1, f1, f2
    frsp f0, f0
    fmuls f0, f1, f0
    fmuls f1, f3, f0
    bl sin
    lfd f0, lbl_80278690(r2)
    lfs f2, 0x0(r31)
    fsub f3, f0, f1
    lfs f0, 0x0(r30)
    fsubs f0, f0, f2
    frsp f3, f3
    fmuls f3, f3, f3
    fmuls f3, f3, f3
    fmuls f3, f3, f3
    fmadds f0, f3, f0, f2
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f3, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f3, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
    subf r4, r6, r9
    subf r0, r6, r7
    lis r3, 0x4330
    lfd f3, lbl_80278530(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x44(r1)
    lfd f0, lbl_802786C8(r2)
    stw r3, 0x40(r1)
    lfd f1, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f2, f1, f3
    stw r3, 0x38(r1)
    lfd f1, 0x38(r1)
    fsubs f1, f1, f3
    fdivs f3, f2, f1
    fcmpo cr0, f3, f0
    ble lbl_80028D30
    fmuls f0, f3, f3
    fmuls f3, f3, f0
    b lbl_80028D70
lbl_80028D30:
    lfd f0, lbl_802786D0(r2)
    fcmpo cr0, f3, f0
    ble lbl_80028D54
    fmuls f1, f3, f3
    lfs f0, lbl_802784FC(r2)
    lfs f2, lbl_802786D8(r2)
    fdivs f0, f1, f0
    fmuls f3, f2, f0
    b lbl_80028D70
lbl_80028D54:
    lfs f1, lbl_802784FC(r2)
    lfs f2, lbl_802786DC(r2)
    fdivs f0, f3, f1
    lfs f3, lbl_802786D8(r2)
    fmuls f0, f2, f0
    fdivs f0, f0, f1
    fmuls f3, f3, f0
lbl_80028D70:
    lfd f0, lbl_80278690(r2)
    lfs f1, 0x0(r31)
    fsub f2, f0, f3
    lfs f0, 0x0(r30)
    fsubs f0, f0, f1
    frsp f2, f2
    fmadds f0, f2, f0, f1
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r31)
    lfs f0, 0x4(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r30)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x8(r29)
    b lbl_80029098
lbl_80028DBC:
    add r3, r7, r6
    subf r5, r6, r7
    srwi r0, r3, 31
    lis r4, 0x4330
    add r0, r0, r3
    srwi r3, r5, 31
    srawi r10, r0, 1
    add r0, r6, r8
    add r3, r3, r5
    stw r4, 0x40(r1)
    srawi r3, r3, 1
    lfd f0, lbl_80278530(r2)
    slwi r3, r3, 1
    lfs f2, lbl_80278514(r2)
    subf r3, r8, r3
    lfs f6, 0x0(r31)
    mullw r3, r8, r3
    lfs f4, 0x0(r30)
    lfs f3, 0x4(r31)
    cmpw r9, r0
    lfs f1, 0x4(r30)
    fsubs f5, f6, f4
    xoris r0, r3, 0x8000
    fsubs f11, f3, f1
    stw r0, 0x44(r1)
    fadds f4, f6, f4
    lfs f7, lbl_80278520(r2)
    fadds f3, f3, f1
    lfd f1, 0x40(r1)
    lfs f10, 0x8(r31)
    fmuls f6, f5, f7
    fsubs f1, f1, f0
    lfs f9, 0x8(r30)
    stfs f5, 0x2c(r1)
    fmuls f5, f11, f7
    fsubs f8, f10, f9
    fdivs f12, f2, f1
    stfs f11, 0x30(r1)
    stfs f8, 0x34(r1)
    stfs f4, 0x20(r1)
    stfs f3, 0x24(r1)
    stfs f6, 0x2c(r1)
    fmuls f2, f8, f7
    stfs f5, 0x30(r1)
    fadds f1, f10, f9
    fmuls f9, f4, f7
    fmuls f8, f3, f7
    stfs f2, 0x34(r1)
    fmuls f6, f6, f12
    fmuls f5, f5, f12
    stfs f1, 0x28(r1)
    fmuls f7, f1, f7
    fmuls f4, f2, f12
    stfs f9, 0x20(r1)
    stfs f8, 0x24(r1)
    stfs f7, 0x28(r1)
    stfs f6, 0x14(r1)
    stfs f5, 0x18(r1)
    stfs f4, 0x1c(r1)
    bge lbl_80028F34
    subf r0, r6, r9
    stw r4, 0x40(r1)
    mullw r0, r0, r0
    stw r4, 0x38(r1)
    stw r4, 0x48(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    stw r0, 0x3c(r1)
    lfd f1, 0x40(r1)
    stw r0, 0x4c(r1)
    fsubs f3, f1, f0
    lfd f2, 0x38(r1)
    lfd f1, 0x48(r1)
    fsubs f2, f2, f0
    fmuls f3, f6, f3
    fsubs f0, f1, f0
    fmuls f1, f5, f2
    stfs f3, 0x0(r29)
    fmuls f0, f4, f0
    stfs f1, 0x4(r29)
    stfs f0, 0x8(r29)
    lfs f1, 0x0(r29)
    lfs f0, 0x0(r30)
    fadds f0, f1, f0
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r29)
    lfs f0, 0x4(r30)
    fadds f0, f1, f0
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r29)
    lfs f0, 0x8(r30)
    fadds f0, f1, f0
    stfs f0, 0x8(r29)
    b lbl_80029098
lbl_80028F34:
    subf r0, r8, r7
    cmpw r9, r0
    bge lbl_80029008
    slwi r0, r8, 1
    subf r5, r10, r9
    xoris r3, r0, 0x8000
    stw r4, 0x48(r1)
    xoris r0, r5, 0x8000
    stw r3, 0x4c(r1)
    lfd f1, 0x48(r1)
    stw r3, 0x44(r1)
    fsubs f2, f1, f0
    stw r4, 0x40(r1)
    lfd f1, 0x40(r1)
    fmuls f6, f6, f2
    stw r0, 0x54(r1)
    fsubs f2, f1, f0
    stw r4, 0x50(r1)
    lfd f1, 0x50(r1)
    fmuls f5, f5, f2
    stw r3, 0x3c(r1)
    fsubs f1, f1, f0
    stw r4, 0x38(r1)
    lfd f2, 0x38(r1)
    fmuls f3, f6, f1
    stw r0, 0x5c(r1)
    fsubs f2, f2, f0
    stw r4, 0x58(r1)
    lfd f1, 0x58(r1)
    fmuls f4, f4, f2
    stw r0, 0x64(r1)
    fsubs f2, f1, f0
    stw r4, 0x60(r1)
    lfd f1, 0x60(r1)
    fmuls f2, f5, f2
    stfs f3, 0x0(r29)
    fsubs f0, f1, f0
    stfs f2, 0x4(r29)
    fmuls f0, f4, f0
    stfs f6, 0x8(r1)
    stfs f5, 0xc(r1)
    stfs f0, 0x8(r29)
    lfs f0, 0x0(r29)
    stfs f4, 0x10(r1)
    fadds f0, f0, f9
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r29)
    fadds f0, f0, f8
    stfs f0, 0x4(r29)
    lfs f0, 0x8(r29)
    fadds f0, f0, f7
    stfs f0, 0x8(r29)
    b lbl_80029098
lbl_80029008:
    cmpw r9, r7
    bge lbl_80029098
    subf r0, r7, r9
    stw r4, 0x60(r1)
    mullw r0, r0, r0
    stw r4, 0x58(r1)
    stw r4, 0x50(r1)
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x64(r1)
    stw r0, 0x5c(r1)
    lfd f1, 0x60(r1)
    stw r0, 0x54(r1)
    fsubs f3, f1, f0
    lfd f2, 0x58(r1)
    lfd f1, 0x50(r1)
    fsubs f2, f2, f0
    fmuls f3, f6, f3
    fsubs f0, f1, f0
    fmuls f1, f5, f2
    stfs f3, 0x0(r29)
    fmuls f0, f4, f0
    stfs f1, 0x4(r29)
    stfs f0, 0x8(r29)
    lfs f1, 0x0(r29)
    lfs f0, 0x0(r31)
    fadds f0, f1, f0
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r29)
    lfs f0, 0x4(r31)
    fadds f0, f1, f0
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r29)
    lfs f0, 0x8(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r29)
lbl_80029098:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_800290B4() {
    nofralloc
    blr
}

asm void fn_800290B8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lwz r0, 0x10(r3)
    cmpw r5, r0
    bne lbl_8002925C
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_800290FC
    lis r4, lbl_80222EB0@ha
    addi r4, r4, lbl_80222EB0@l
    lfs f1, 0x4c(r4)
    lfs f2, 0x50(r4)
    bl fn_8002943C
    b lbl_8002917C
lbl_800290FC:
    lis r4, lbl_80222EB0@ha
    addi r4, r4, lbl_80222EB0@l
    lfs f1, 0x4c(r4)
    lfs f2, 0x50(r4)
    bl fn_80029534
    lis r3, lbl_80222EB0@ha
    lfs f1, lbl_802784F0(r2)
    addi r3, r3, lbl_80222EB0@l
    lwz r3, 0x64(r3)
    fmr f2, f1
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80029138
    lfd f0, lbl_80278660(r2)
    fadd f2, f1, f0
    frsp f2, f2
lbl_80029138:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8002914C
    lfd f0, lbl_80278660(r2)
    fsub f2, f2, f0
    frsp f2, f2
lbl_8002914C:
    clrlwi. r0, r3, 31
    beq lbl_80029160
    lfd f0, lbl_80278660(r2)
    fsub f1, f1, f0
    frsp f1, f1
lbl_80029160:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80029174
    lfd f0, lbl_80278660(r2)
    fadd f1, f1, f0
    frsp f1, f1
lbl_80029174:
    mr r3, r31
    bl fn_800292E0
lbl_8002917C:
    lis r4, lbl_80222EB0@ha
    mr r3, r31
    addi r4, r4, lbl_80222EB0@l
    lfs f1, 0xc(r4)
    lfs f2, 0x10(r4)
    bl fn_80029534
    lis r3, lbl_80222EB0@ha
    lfs f1, lbl_802784F0(r2)
    addi r4, r3, lbl_80222EB0@l
    mr r3, r31
    lfs f2, 0x18(r4)
    lfs f0, 0x14(r4)
    fsubs f2, f2, f0
    bl fn_800294B0
    lis r3, lbl_80222EB0@ha
    lis r0, 0x4330
    addi r4, r3, lbl_80222EB0@l
    stw r0, 0x8(r1)
    lwz r0, 0x64(r4)
    mr r3, r31
    lfs f1, 0x58(r4)
    rlwinm r0, r0, 0, 19, 19
    lfs f0, 0x54(r4)
    stw r0, 0xc(r1)
    lfd f2, lbl_802786E0(r2)
    fsubs f1, f1, f0
    lfd f0, 0x8(r1)
    fsubs f2, f0, f2
    bl fn_80029270
    lis r3, lbl_80222EB0@ha
    lfs f1, lbl_802784F0(r2)
    addi r3, r3, lbl_80222EB0@l
    lwz r3, 0x24(r3)
    fmr f2, f1
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80029218
    lfd f0, lbl_80278660(r2)
    fadd f2, f1, f0
    frsp f2, f2
lbl_80029218:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8002922C
    lfd f0, lbl_80278660(r2)
    fsub f2, f2, f0
    frsp f2, f2
lbl_8002922C:
    clrlwi. r0, r3, 31
    beq lbl_80029240
    lfd f0, lbl_80278660(r2)
    fsub f1, f1, f0
    frsp f1, f1
lbl_80029240:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80029254
    lfd f0, lbl_80278660(r2)
    fadd f1, f1, f0
    frsp f1, f1
lbl_80029254:
    mr r3, r31
    bl fn_800292E0
lbl_8002925C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80029270() {
    nofralloc
    lfs f0, lbl_802784F0(r2)
    stwu r1, -0x20(r1)
    fcmpu cr0, f0, f1
    beq lbl_800292C4
    lwz r4, 0x40(r3)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    fneg f0, f1
    xoris r0, r4, 0x8000
    lfs f3, lbl_802786EC(r2)
    stw r0, 0xc(r1)
    lfd f1, lbl_80278530(r2)
    fmuls f3, f3, f0
    lfd f0, 0x8(r1)
    lfs f4, lbl_802786E8(r2)
    fsubs f0, f0, f1
    fmadds f0, f4, f3, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r0, 0x40(r3)
lbl_800292C4:
    lfs f0, lbl_802784F0(r2)
    fcmpu cr0, f0, f2
    beq lbl_800292D8
    li r0, 0x0
    stw r0, 0x40(r3)
lbl_800292D8:
    addi r1, r1, 0x20
    blr
}

asm void fn_800292E0() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stfd f29, 0x30(r1)
    psq_st f29, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    fmr f29, f1
    lfs f0, lbl_802784F0(r2)
    fmr f30, f2
    mr r31, r3
    fcmpu cr0, f0, f29
    bne lbl_80029328
    fcmpu cr0, f0, f30
    beq lbl_80029410
lbl_80029328:
    mr r3, r31
    addi r4, r1, 0x14
    bl fn_800296A8
    mr r3, r31
    addi r4, r1, 0x8
    bl fn_8002970C
    mr r3, r31
    bl fn_800298E4
    lwz r3, 0xd4(r31)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    fmr f31, f1
    srwi r0, r3, 31
    lfd f2, lbl_80278530(r2)
    add r0, r0, r3
    lfs f3, lbl_80278538(r2)
    srawi r0, r0, 1
    xoris r0, r0, 0x8000
    lfs f4, lbl_802786AC(r2)
    stw r0, 0x24(r1)
    lfs f0, lbl_80278520(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fmuls f1, f4, f1
    fmuls f1, f1, f0
    bl tan
    frsp f1, f1
    addi r3, r1, 0x14
    lfs f2, lbl_80278688(r2)
    fneg f0, f29
    lfs f3, lbl_802786F0(r2)
    mr r4, r3
    fmuls f1, f31, f1
    fmuls f1, f2, f1
    fmuls f31, f3, f1
    fmuls f1, f31, f0
    bl PSQUATScale
    fmuls f1, f31, f30
    addi r3, r1, 0x8
    mr r4, r3
    bl PSQUATScale
    addi r3, r31, 0xf0
    addi r4, r1, 0x14
    mr r5, r3
    bl PSVECAdd
    addi r3, r31, 0xf0
    addi r4, r1, 0x8
    mr r5, r3
    bl PSVECAdd
    addi r3, r31, 0xe4
    addi r4, r1, 0x14
    mr r5, r3
    bl PSVECAdd
    addi r3, r31, 0xe4
    addi r4, r1, 0x8
    mr r5, r3
    bl PSVECAdd
lbl_80029410:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    psq_l f29, 0x38(r1), 0, 0
    lfd f29, 0x30(r1)
    lwz r0, 0x64(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8002943C() {
    nofralloc
    lfs f0, lbl_802784F0(r2)
    stwu r1, -0x10(r1)
    fcmpu cr0, f0, f2
    beq lbl_800294A8
    fneg f0, f2
    lfs f1, lbl_80278520(r2)
    lfs f2, lbl_80278548(r2)
    lwz r4, 0xd4(r3)
    fmuls f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    slwi r0, r0, 1
    add r0, r4, r0
    stw r0, 0xd4(r3)
    lwz r0, 0xd4(r3)
    cmpwi r0, 0x444
    bge lbl_80029490
    li r0, 0x444
    stw r0, 0xd4(r3)
lbl_80029490:
    lis r4, 0x1
    lwz r5, 0xd4(r3)
    subi r0, r4, 0x1c72
    cmpw r5, r0
    ble lbl_800294A8
    stw r0, 0xd4(r3)
lbl_800294A8:
    addi r1, r1, 0x10
    blr
}

asm void fn_800294B0() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    fmr f31, f2
    lfs f0, lbl_802784F0(r2)
    mr r31, r3
    fcmpu cr0, f0, f31
    beq lbl_80029518
    addi r4, r1, 0x8
    bl fn_8002991C
    mr r3, r31
    bl fn_800298E4
    lfs f2, lbl_80278544(r2)
    addi r3, r1, 0x8
    lfs f0, lbl_80278514(r2)
    mr r4, r3
    fnmsubs f0, f2, f31, f0
    fmuls f1, f1, f0
    bl PSQUATScale
    addi r3, r31, 0xf0
    addi r4, r1, 0x8
    addi r5, r31, 0xe4
    bl PSVECSubtract
lbl_80029518:
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80029534() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stfd f30, 0x70(r1)
    psq_st f30, 0x78(r1), 0, 0
    stw r31, 0x6c(r1)
    lis r4, lbl_801FE2A0@ha
    fmr f30, f1
    addi r6, r4, lbl_801FE2A0@l
    lfs f0, lbl_802784F0(r2)
    lwz r5, 0x0(r6)
    fmr f31, f2
    lwz r4, 0x4(r6)
    lwz r0, 0x8(r6)
    fcmpu cr0, f0, f30
    stw r5, 0x8(r1)
    mr r31, r3
    stw r4, 0xc(r1)
    stw r0, 0x10(r1)
    bne lbl_80029594
    fcmpu cr0, f0, f31
    beq lbl_80029684
lbl_80029594:
    mr r3, r31
    addi r4, r1, 0x20
    bl fn_8002991C
    addi r3, r1, 0x20
    addi r4, r1, 0x8
    bl PSQUATDotProduct
    bl acos
    frsp f3, f1
    lfs f2, lbl_802786F4(r2)
    lfs f1, lbl_80278688(r2)
    lfs f0, lbl_802786F8(r2)
    fmuls f2, f2, f3
    fmuls f31, f1, f31
    fadds f1, f2, f31
    fcmpo cr0, f1, f0
    ble lbl_800295D8
    fsubs f31, f0, f2
lbl_800295D8:
    fadds f1, f2, f31
    lfs f0, lbl_80278514(r2)
    fcmpo cr0, f1, f0
    bge lbl_800295EC
    fsubs f31, f0, f2
lbl_800295EC:
    addi r3, r1, 0x8
    addi r4, r1, 0x20
    addi r5, r1, 0x14
    bl PSVECCrossProduct
    addi r3, r1, 0x14
    mr r4, r3
    bl PSVECNormalize
    lfs f0, lbl_802786AC(r2)
    addi r3, r1, 0x2c
    addi r4, r1, 0x14
    fmuls f1, f0, f31
    bl PSMTXRotAxisRad
    addi r4, r1, 0x20
    addi r3, r1, 0x2c
    mr r5, r4
    bl PSMTXMultVec
    mr r3, r31
    bl fn_800298E4
    lfs f0, lbl_80278688(r2)
    fmr f31, f1
    lfs f2, lbl_802786AC(r2)
    addi r3, r1, 0x2c
    fmuls f0, f0, f30
    addi r4, r1, 0x8
    fmuls f1, f2, f0
    bl PSMTXRotAxisRad
    addi r4, r1, 0x20
    addi r3, r1, 0x2c
    mr r5, r4
    bl PSMTXMultVec
    fmr f1, f31
    addi r3, r1, 0x20
    mr r4, r3
    bl PSQUATScale
    addi r3, r31, 0xf0
    addi r4, r1, 0x20
    addi r5, r31, 0xe4
    bl PSVECSubtract
lbl_80029684:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    lwz r0, 0x94(r1)
    lwz r31, 0x6c(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_800296A8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r4
    addi r4, r1, 0x8
    stw r30, 0x28(r1)
    mr r30, r3
    bl fn_8002991C
    mr r3, r30
    addi r4, r1, 0x14
    bl fn_8002970C
    mr r5, r31
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    bl PSVECCrossProduct
    mr r3, r31
    mr r4, r31
    bl PSVECNormalize
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8002970C() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    mr r31, r4
    addi r4, r1, 0x28
    stw r30, 0x78(r1)
    mr r30, r3
    bl fn_8002991C
    lfs f3, 0x2c(r1)
    lfd f2, lbl_80278690(r2)
    fabs f1, f3
    lfd f0, lbl_80278700(r2)
    frsp f1, f1
    fsub f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_800297E8
    lfs f1, 0x30(r1)
    fmuls f2, f3, f3
    lfs f0, lbl_802784F0(r2)
    fmuls f1, f1, f1
    fadds f4, f2, f1
    fcmpo cr0, f4, f0
    ble lbl_800297B8
    frsqrte f1, f4
    lfd f3, lbl_80278660(r2)
    lfd f2, lbl_802786C0(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f0, f1, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f4, 0xc(r1)
lbl_800297B8:
    lfs f0, 0x28(r1)
    frsp f1, f4
    lfs f3, 0x2c(r1)
    fneg f2, f0
    lfs f0, 0x30(r1)
    stfs f4, 0x1c(r1)
    fdivs f2, f2, f1
    fmuls f1, f3, f2
    fmuls f0, f0, f2
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    b lbl_80029880
lbl_800297E8:
    lfs f0, 0x28(r1)
    lfs f1, 0x30(r1)
    fmuls f2, f0, f0
    lfs f0, lbl_802784F0(r2)
    fmuls f1, f1, f1
    fadds f4, f2, f1
    fcmpo cr0, f4, f0
    ble lbl_80029854
    frsqrte f1, f4
    lfd f3, lbl_80278660(r2)
    lfd f2, lbl_802786C0(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f0, f1, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f4, 0x8(r1)
lbl_80029854:
    lfs f0, 0x2c(r1)
    frsp f1, f4
    lfs f3, 0x28(r1)
    fneg f2, f0
    lfs f0, 0x30(r1)
    stfs f4, 0x20(r1)
    fdivs f2, f2, f1
    fmuls f1, f3, f2
    fmuls f0, f0, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x24(r1)
lbl_80029880:
    lwz r4, 0x40(r30)
    lis r0, 0x4330
    stw r0, 0x68(r1)
    addi r3, r1, 0x34
    neg r0, r4
    lfd f1, lbl_80278530(r2)
    xoris r0, r0, 0x8000
    addi r4, r1, 0x28
    stw r0, 0x6c(r1)
    lfd f0, 0x68(r1)
    fsubs f1, f0, f1
    bl PSMTXRotAxisRad
    addi r3, r1, 0x34
    addi r4, r1, 0x1c
    addi r5, r1, 0x10
    bl PSMTXMultVecSR
    mr r4, r31
    addi r3, r1, 0x10
    bl PSVECNormalize
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_800298E4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x24(r1)
    addi r3, r4, 0xf0
    addi r5, r1, 0x8
    addi r4, r4, 0xe4
    bl PSVECSubtract
    addi r3, r1, 0x8
    bl PSVECMag
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8002991C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r6, r3
    stw r0, 0x14(r1)
    addi r3, r6, 0xf0
    stw r31, 0xc(r1)
    mr r31, r4
    mr r5, r31
    addi r4, r6, 0xe4
    bl PSVECSubtract
    mr r3, r31
    mr r4, r31
    bl PSVECNormalize
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80029964() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    li r3, 0x0
    bl fn_80053158
    stw r3, 0x9c(r29)
    mr r31, r29
    li r30, 0x0
    b lbl_800299B0
lbl_80029998:
    addi r4, r30, 0x1
    li r3, 0x0
    bl fn_80053484
    stw r3, 0xa4(r31)
    addi r31, r31, 0x4
    addi r30, r30, 0x1
lbl_800299B0:
    lwz r0, 0x9c(r29)
    cmpw r30, r0
    blt lbl_80029998
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800299D8() {
    nofralloc
    blr
}

asm void fn_800299DC() {
    nofralloc
    li r8, 0x0
    li r7, -0x1
    stw r8, 0x0(r3)
    li r6, 0x4
    lfs f3, lbl_80278514(r2)
    li r5, 0x438e
    stw r8, 0x4(r3)
    li r4, 0x280
    lfs f2, lbl_802784F0(r2)
    li r0, 0x1e0
    stw r8, 0x8(r3)
    lfs f1, lbl_802784FC(r2)
    stw r8, 0xc(r3)
    lfs f0, lbl_80278584(r2)
    stw r8, 0x10(r3)
    stw r8, 0x14(r3)
    stw r8, 0x18(r3)
    stw r7, 0x1c(r3)
    stw r7, 0x20(r3)
    stw r8, 0x24(r3)
    stw r6, 0x28(r3)
    stw r6, 0x2c(r3)
    stw r8, 0x40(r3)
    stw r8, 0x44(r3)
    stw r8, 0x48(r3)
    stw r8, 0x4c(r3)
    stfs f3, 0x30(r3)
    stfs f3, 0x34(r3)
    stfs f3, 0x38(r3)
    stfs f3, 0x3c(r3)
    stw r8, 0x50(r3)
    stfs f2, 0x54(r3)
    stfs f2, 0x58(r3)
    stw r8, 0x9c(r3)
    stw r8, 0xa0(r3)
    stw r5, 0xd4(r3)
    stw r8, 0xa4(r3)
    stw r8, 0xa8(r3)
    stw r8, 0xac(r3)
    stw r8, 0xb0(r3)
    stw r8, 0xb4(r3)
    stw r8, 0xb8(r3)
    stw r8, 0xbc(r3)
    stw r8, 0xc0(r3)
    stw r8, 0xc4(r3)
    stw r8, 0xc8(r3)
    stw r8, 0xcc(r3)
    stw r8, 0xd0(r3)
    stfs f2, 0x114(r3)
    stfs f2, 0x118(r3)
    stfs f2, 0x11c(r3)
    stfs f2, 0xe4(r3)
    stfs f1, 0xe8(r3)
    stfs f0, 0xec(r3)
    stfs f2, 0xf0(r3)
    stfs f1, 0xf4(r3)
    stfs f2, 0xf8(r3)
    stfs f2, 0xd8(r3)
    stfs f2, 0xdc(r3)
    stfs f3, 0xe0(r3)
    stfs f2, 0x2c4(r3)
    stfs f2, 0x2c8(r3)
    stfs f2, 0x2cc(r3)
    stfs f2, 0x2d0(r3)
    stfs f2, 0x2d4(r3)
    stfs f2, 0x2d8(r3)
    stw r8, 0x29c(r3)
    stw r4, 0x2a0(r3)
    stw r8, 0x2a4(r3)
    stw r0, 0x2a8(r3)
    stw r8, 0x2ac(r3)
    stw r4, 0x2b0(r3)
    stw r8, 0x2b4(r3)
    stw r0, 0x2b8(r3)
    stw r8, 0x2bc(r3)
    stw r8, 0x2c0(r3)
    blr
}

asm void fn_80029B10() {
    nofralloc
    lis r4, lbl_802261C8@ha
    slwi r0, r3, 2
    addi r3, r4, lbl_802261C8@l
    lwzx r3, r3, r0
    lwz r4, 0xc(r3)
    b lbl_80029B44
lbl_80029B28:
    lwz r3, 0x0(r4)
    lwz r0, 0x10(r3)
    cmpwi r0, 0x0
    bne lbl_80029B40
    li r3, 0x1
    blr
lbl_80029B40:
    lwz r4, 0xc(r4)
lbl_80029B44:
    cmplwi r4, 0x0
    bne lbl_80029B28
    li r3, 0x0
    blr
}

asm void fn_80029B54() {
    nofralloc
    lis r3, lbl_802261C8@ha
    lis r5, lbl_802261D8@ha
    addi r4, r3, lbl_802261C8@l
    lwz r0, 0x0(r4)
    addi r5, r5, lbl_802261D8@l
    cmplwi r0, 0x0
    beqlr
    lwz r0, 0x4(r4)
    cmplwi r0, 0x0
    beqlr
    lwz r0, 0x8(r4)
    cmplwi r0, 0x0
    beqlr
    lwz r0, 0xc(r4)
    cmplwi r0, 0x0
    opword 0x40820008 /* bne +8: MWCC lo juntaría con el blr */
    blr
lbl_80029B98:
    lwz r3, 0x0(r4)
    lwz r6, 0xc(r3)
    b lbl_80029BB4
lbl_80029BA4:
    lwz r0, 0x98(r5)
    lwz r3, 0x0(r6)
    stw r0, 0x980(r3)
    lwz r6, 0xc(r6)
lbl_80029BB4:
    cmplwi r6, 0x0
    bne lbl_80029BA4
    lwzu r3, 0x4(r4)
    lwz r6, 0xc(r3)
    b lbl_80029BD8
lbl_80029BC8:
    lwz r0, 0x98(r5)
    lwz r3, 0x0(r6)
    stw r0, 0x980(r3)
    lwz r6, 0xc(r6)
lbl_80029BD8:
    cmplwi r6, 0x0
    bne lbl_80029BC8
    lwzu r3, 0x4(r4)
    lwz r6, 0xc(r3)
    b lbl_80029BFC
lbl_80029BEC:
    lwz r0, 0x98(r5)
    lwz r3, 0x0(r6)
    stw r0, 0x980(r3)
    lwz r6, 0xc(r6)
lbl_80029BFC:
    cmplwi r6, 0x0
    bne lbl_80029BEC
    lwz r3, 0x4(r4)
    lwz r6, 0xc(r3)
    b lbl_80029C20
lbl_80029C10:
    lwz r0, 0x98(r5)
    lwz r3, 0x0(r6)
    stw r0, 0x980(r3)
    lwz r6, 0xc(r6)
lbl_80029C20:
    cmplwi r6, 0x0
    bne lbl_80029C10
    blr
}

asm void fn_80029C2C() {
    nofralloc
    cmpwi r3, 0x0
    li r7, 0x0
    bge lbl_80029C44
    li r3, 0x0
    li r6, 0x4
    b lbl_80029C48
lbl_80029C44:
    addi r6, r3, 0x1
lbl_80029C48:
    lis r4, lbl_802261C8@ha
    slwi r5, r3, 2
    addi r4, r4, lbl_802261C8@l
    subf r0, r3, r6
    add r4, r4, r5
    mtctr r0
    cmpw r3, r6
    bge lbl_80029CE8
lbl_80029C68:
    lwz r3, 0x0(r4)
    lwz r6, 0xc(r3)
    b lbl_80029CC8
lbl_80029C74:
    lwz r3, 0x0(r6)
    lwz r5, 0x0(r3)
    clrlwi. r0, r5, 31
    beq lbl_80029CC4
    lwz r0, 0x260(r3)
    cmpwi r0, -0x1
    beq lbl_80029C98
    rlwinm. r0, r5, 0, 27, 27
    beq lbl_80029CA4
lbl_80029C98:
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_80029CC4
lbl_80029CA4:
    lwz r0, 0x12c(r3)
    addi r7, r7, 0x1
    rlwinm. r0, r0, 0, 3, 3
    bne lbl_80029CC0
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_80029CC4
lbl_80029CC0:
    subi r7, r7, 0x1
lbl_80029CC4:
    lwz r6, 0xc(r6)
lbl_80029CC8:
    cmplwi r6, 0x0
    bne lbl_80029C74
    cmpwi r7, 0x0
    beq lbl_80029CE0
    li r3, 0x0
    blr
lbl_80029CE0:
    addi r4, r4, 0x4
    bdnz lbl_80029C68
lbl_80029CE8:
    li r3, 0x1
    blr
}

asm void fn_80029CF0() {
    nofralloc
    cmpwi r3, 0x0
    bge lbl_80029D04
    li r3, 0x0
    li r7, 0x4
    b lbl_80029D08
lbl_80029D04:
    addi r7, r3, 0x1
lbl_80029D08:
    lis r5, lbl_802261C8@ha
    slwi r6, r3, 2
    addi r5, r5, lbl_802261C8@l
    subf r0, r3, r7
    add r5, r5, r6
    mtctr r0
    cmpw r3, r7
    bge lbl_80029D60
lbl_80029D28:
    lwz r3, 0x0(r5)
    lwz r6, 0xc(r3)
    b lbl_80029D50
lbl_80029D34:
    lwz r3, 0x0(r6)
    lwz r0, 0x1c(r3)
    cmpw r0, r4
    bne lbl_80029D4C
    li r3, 0x1
    blr
lbl_80029D4C:
    lwz r6, 0xc(r6)
lbl_80029D50:
    cmplwi r6, 0x0
    bne lbl_80029D34
    addi r5, r5, 0x4
    bdnz lbl_80029D28
lbl_80029D60:
    li r3, 0x0
    blr
}

asm void fn_80029D68() {
    nofralloc
    stwu r1, -0x10(r1)
    cmpwi r3, 0x0
    stw r31, 0xc(r1)
    bge lbl_80029D84
    li r3, 0x0
    li r0, 0x4
    b lbl_80029D88
lbl_80029D84:
    addi r0, r3, 0x1
lbl_80029D88:
    lis r6, lbl_802261C8@ha
    slwi r7, r3, 2
    addi r6, r6, lbl_802261C8@l
    li r8, 0x0
    add r6, r6, r7
    li r9, 0x0
    b lbl_80029F14
lbl_80029DA4:
    lwz r7, 0x0(r6)
    lwz r7, 0xc(r7)
    b lbl_80029F04
lbl_80029DB0:
    lwz r12, 0x0(r7)
    lwz r31, 0x0(r12)
    clrlwi. r10, r31, 31
    beq lbl_80029F00
    lwz r10, 0x868(r12)
    cmpwi r10, 0x0
    bne lbl_80029F00
    cmplwi r4, 0xd
    bgt lbl_80029EFC
    lis r11, jumptable_80207540@ha
    slwi r10, r4, 2
    addi r11, r11, jumptable_80207540@l
    lwzx r10, r11, r10
    mtctr r10
    bctr
    lwz r10, 0x124(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x128(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x12c(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x130(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x138(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x140(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x148(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x14c(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x150(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x154(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    and. r10, r31, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x13c(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x144(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
    b lbl_80029EFC
    lwz r10, 0x134(r12)
    and. r10, r10, r5
    beq lbl_80029EFC
    addi r8, r8, 0x1
lbl_80029EFC:
    addi r9, r9, 0x1
lbl_80029F00:
    lwz r7, 0xc(r7)
lbl_80029F04:
    cmplwi r7, 0x0
    bne lbl_80029DB0
    addi r6, r6, 0x4
    addi r3, r3, 0x1
lbl_80029F14:
    cmpw r3, r0
    blt lbl_80029DA4
    subf r0, r9, r8
    lwz r31, 0xc(r1)
    cntlzw r0, r0
    srwi r3, r0, 5
    addi r1, r1, 0x10
    blr
}

asm void fn_80029F34() {
    nofralloc
    stwu r1, -0x10(r1)
    cmpwi r3, 0x0
    stw r31, 0xc(r1)
    bge lbl_80029F50
    li r3, 0x0
    li r0, 0x4
    b lbl_80029F54
lbl_80029F50:
    addi r0, r3, 0x1
lbl_80029F54:
    lis r6, lbl_802261C8@ha
    slwi r7, r3, 2
    addi r6, r6, lbl_802261C8@l
    li r8, 0x0
    add r6, r6, r7
    li r9, 0x0
    b lbl_8002A0D4
lbl_80029F70:
    lwz r7, 0x0(r6)
    lwz r7, 0xc(r7)
    b lbl_8002A0C4
lbl_80029F7C:
    lwz r12, 0x0(r7)
    lwz r31, 0x0(r12)
    clrlwi. r10, r31, 31
    beq lbl_8002A0C0
    cmplwi r4, 0xd
    bgt lbl_8002A0BC
    lis r11, jumptable_80207578@ha
    slwi r10, r4, 2
    addi r11, r11, jumptable_80207578@l
    lwzx r10, r11, r10
    mtctr r10
    bctr
    lwz r10, 0x124(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x128(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x12c(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x130(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x138(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x140(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x148(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x14c(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x150(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x154(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    and. r10, r31, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x13c(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x144(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
    b lbl_8002A0BC
    lwz r10, 0x134(r12)
    and. r10, r10, r5
    beq lbl_8002A0BC
    addi r8, r8, 0x1
lbl_8002A0BC:
    addi r9, r9, 0x1
lbl_8002A0C0:
    lwz r7, 0xc(r7)
lbl_8002A0C4:
    cmplwi r7, 0x0
    bne lbl_80029F7C
    addi r6, r6, 0x4
    addi r3, r3, 0x1
lbl_8002A0D4:
    cmpw r3, r0
    blt lbl_80029F70
    subf r0, r9, r8
    lwz r31, 0xc(r1)
    cntlzw r0, r0
    srwi r3, r0, 5
    addi r1, r1, 0x10
    blr
}

asm void fn_8002A0F4() {
    nofralloc
    stwu r1, -0x10(r1)
    cmpwi r3, 0x0
    stw r31, 0xc(r1)
    bge lbl_8002A110
    li r3, 0x0
    li r0, 0x4
    b lbl_8002A114
lbl_8002A110:
    addi r0, r3, 0x1
lbl_8002A114:
    lis r6, lbl_802261C8@ha
    slwi r7, r3, 2
    addi r6, r6, lbl_802261C8@l
    li r8, 0x0
    add r6, r6, r7
    b lbl_8002A268
lbl_8002A12C:
    lwz r7, 0x0(r6)
    lwz r7, 0xc(r7)
    b lbl_8002A258
lbl_8002A138:
    lwz r11, 0x0(r7)
    lwz r31, 0x0(r11)
    clrlwi. r9, r31, 31
    beq lbl_8002A254
    lwz r9, 0x868(r11)
    cmpwi r9, 0x0
    bne lbl_8002A254
    lwz r12, 0x150(r11)
    rlwinm. r9, r12, 0, 29, 29
    bne lbl_8002A254
    cmplwi r4, 0xd
    bgt lbl_8002A254
    lis r10, jumptable_802075B0@ha
    slwi r9, r4, 2
    addi r10, r10, jumptable_802075B0@l
    lwzx r9, r10, r9
    mtctr r9
    bctr
    lwz r9, 0x124(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x128(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x12c(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x130(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x138(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x140(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x148(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x14c(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    and r9, r12, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x154(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    and r9, r31, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x13c(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x144(r11)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A254
    lwz r9, 0x134(r11)
    and r9, r9, r5
    add r8, r8, r9
lbl_8002A254:
    lwz r7, 0xc(r7)
lbl_8002A258:
    cmplwi r7, 0x0
    bne lbl_8002A138
    addi r6, r6, 0x4
    addi r3, r3, 0x1
lbl_8002A268:
    cmpw r3, r0
    blt lbl_8002A12C
    mr r3, r8
    lwz r31, 0xc(r1)
    addi r1, r1, 0x10
    blr
}

asm void fn_8002A280() {
    nofralloc
    cmpwi r3, 0x0
    bge lbl_8002A294
    li r3, 0x0
    li r0, 0x4
    b lbl_8002A298
lbl_8002A294:
    addi r0, r3, 0x1
lbl_8002A298:
    lis r6, lbl_802261C8@ha
    slwi r7, r3, 2
    addi r6, r6, lbl_802261C8@l
    li r8, 0x0
    add r6, r6, r7
    b lbl_8002A404
lbl_8002A2B0:
    lwz r7, 0x0(r6)
    lwz r7, 0xc(r7)
    b lbl_8002A3F4
lbl_8002A2BC:
    cmplwi r4, 0xd
    bgt lbl_8002A3F0
    lis r10, jumptable_802075E8@ha
    slwi r9, r4, 2
    addi r10, r10, jumptable_802075E8@l
    lwzx r9, r10, r9
    mtctr r9
    bctr
    lwz r9, 0x0(r7)
    lwz r9, 0x124(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x128(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x12c(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x130(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x138(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x140(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x148(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x14c(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x150(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x154(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x0(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x13c(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x144(r9)
    and r9, r9, r5
    add r8, r8, r9
    b lbl_8002A3F0
    lwz r9, 0x0(r7)
    lwz r9, 0x134(r9)
    and r9, r9, r5
    add r8, r8, r9
lbl_8002A3F0:
    lwz r7, 0xc(r7)
lbl_8002A3F4:
    cmplwi r7, 0x0
    bne lbl_8002A2BC
    addi r6, r6, 0x4
    addi r3, r3, 0x1
lbl_8002A404:
    cmpw r3, r0
    blt lbl_8002A2B0
    mr r3, r8
    blr
}

asm void fn_8002A414() {
    nofralloc
    lis r6, lbl_802261C8@ha
    slwi r7, r3, 2
    addi r3, r6, lbl_802261C8@l
    nor r0, r5, r5
    lwzx r3, r3, r7
    lwz r3, 0xc(r3)
    b lbl_8002A568
lbl_8002A430:
    cmplwi r4, 0xd
    bgt lbl_8002A564
    lis r6, jumptable_80207620@ha
    slwi r5, r4, 2
    addi r6, r6, jumptable_80207620@l
    lwzx r5, r6, r5
    mtctr r5
    bctr
    lwz r6, 0x0(r3)
    lwz r5, 0x124(r6)
    and r5, r5, r0
    stw r5, 0x124(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x128(r6)
    and r5, r5, r0
    stw r5, 0x128(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x12c(r6)
    and r5, r5, r0
    stw r5, 0x12c(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x130(r6)
    and r5, r5, r0
    stw r5, 0x130(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x138(r6)
    and r5, r5, r0
    stw r5, 0x138(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x140(r6)
    and r5, r5, r0
    stw r5, 0x140(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x148(r6)
    and r5, r5, r0
    stw r5, 0x148(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x14c(r6)
    and r5, r5, r0
    stw r5, 0x14c(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x150(r6)
    and r5, r5, r0
    stw r5, 0x150(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x154(r6)
    and r5, r5, r0
    stw r5, 0x154(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x0(r6)
    and r5, r5, r0
    stw r5, 0x0(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x13c(r6)
    and r5, r5, r0
    stw r5, 0x13c(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x144(r6)
    and r5, r5, r0
    stw r5, 0x144(r6)
    b lbl_8002A564
    lwz r6, 0x0(r3)
    lwz r5, 0x134(r6)
    and r5, r5, r0
    stw r5, 0x134(r6)
lbl_8002A564:
    lwz r3, 0xc(r3)
lbl_8002A568:
    cmplwi r3, 0x0
    bne lbl_8002A430
    blr
}

asm void fn_8002A574() {
    nofralloc
    lis r6, lbl_802261C8@ha
    slwi r0, r3, 2
    addi r3, r6, lbl_802261C8@l
    lwzx r3, r3, r0
    lwz r3, 0xc(r3)
    b lbl_8002A6C4
lbl_8002A58C:
    cmplwi r4, 0xd
    bgt lbl_8002A6C0
    lis r6, jumptable_80207658@ha
    slwi r0, r4, 2
    addi r6, r6, jumptable_80207658@l
    lwzx r0, r6, r0
    mtctr r0
    bctr
    lwz r6, 0x0(r3)
    lwz r0, 0x124(r6)
    or r0, r0, r5
    stw r0, 0x124(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x128(r6)
    or r0, r0, r5
    stw r0, 0x128(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x12c(r6)
    or r0, r0, r5
    stw r0, 0x12c(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x130(r6)
    or r0, r0, r5
    stw r0, 0x130(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x138(r6)
    or r0, r0, r5
    stw r0, 0x138(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x140(r6)
    or r0, r0, r5
    stw r0, 0x140(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x148(r6)
    or r0, r0, r5
    stw r0, 0x148(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x14c(r6)
    or r0, r0, r5
    stw r0, 0x14c(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x150(r6)
    or r0, r0, r5
    stw r0, 0x150(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x154(r6)
    or r0, r0, r5
    stw r0, 0x154(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x0(r6)
    or r0, r0, r5
    stw r0, 0x0(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x13c(r6)
    or r0, r0, r5
    stw r0, 0x13c(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x144(r6)
    or r0, r0, r5
    stw r0, 0x144(r6)
    b lbl_8002A6C0
    lwz r6, 0x0(r3)
    lwz r0, 0x134(r6)
    or r0, r0, r5
    stw r0, 0x134(r6)
lbl_8002A6C0:
    lwz r3, 0xc(r3)
lbl_8002A6C4:
    cmplwi r3, 0x0
    bne lbl_8002A58C
    blr
}

asm void fn_8002A6D0() {
    nofralloc
    lis r6, lbl_802261C8@ha
    slwi r0, r3, 2
    addi r3, r6, lbl_802261C8@l
    lwzx r3, r3, r0
    lwz r6, 0xc(r3)
    b lbl_8002A7B0
lbl_8002A6E8:
    cmplwi r4, 0xd
    bgt lbl_8002A7AC
    lis r3, jumptable_80207690@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_80207690@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x0(r6)
    stw r5, 0x124(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x128(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x12c(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x130(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x138(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x140(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x148(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x14c(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x150(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x154(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x0(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x13c(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x144(r3)
    b lbl_8002A7AC
    lwz r3, 0x0(r6)
    stw r5, 0x134(r3)
lbl_8002A7AC:
    lwz r6, 0xc(r6)
lbl_8002A7B0:
    cmplwi r6, 0x0
    bne lbl_8002A6E8
    blr
}

#else
/* RKO (30/09/26 22:50) — T5.45: C del port, escrito desde el asm. Cámara de combate: su estado de 0x674 B (el que
 * manejan fn_800D605C y el grupo 0x22 de la VM), el CObj de la escena y su GObj (clase 0), y el ángulo de la cámara. */
#include "game/gobj.h"
#include "guest/ppcfp.h"

#define U32AT(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32AT(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define F32AT(p, o) (((gf32*)((u8*)(p) + (o)))->v)

extern u8 lbl_80277AC3;           /* tipo de objeto de GObj para CObj */
extern const gf32 lbl_802784F0;   /* 0.0 */
extern const gf32 lbl_802784F4;   /* 640.0 */
extern const gf32 lbl_802784F8;   /* 480.0 */
extern const gf32 lbl_802784FC;   /* 10.0 */
extern const gf32 lbl_80278500;   /* 40.0 */
extern const gf32 lbl_80278504;   /* 0.1 */
extern const gf32 lbl_80278508;   /* 32768.0 */
extern const gf32 lbl_8027850C;   /* 1.27 */
extern const gf32 lbl_80278514;   /* 1.0 */
extern const gf32 lbl_80278584;   /* 50.0 */

/* CObj (cobj.c): misma firma que en tcg_type.c */
void* HSD_CObjAlloc(void);
void HSD_CObjSetFlags(void* cobj, u32 f);
void HSD_CObjSetProjectionType(void* cobj, s32 t);
void HSD_CObjGetViewportf(void* cobj, void* v);
void HSD_CObjGetScissor(void* cobj, void* v);
void HSD_CObjSetViewportfx4(void* cobj, f32 l, f32 r, f32 t, f32 b);
void HSD_CObjSetScissorx4(void* cobj, u16 a, u16 b, u16 c, u16 d);
void HSD_CObjSetEyePosition(void* cobj, void* v);
void HSD_CObjSetInterest(void* cobj, void* v);
void HSD_CObjSetRoll(void* cobj, f32 x);
void HSD_CObjSetNear(void* cobj, f32 x);
void HSD_CObjSetFar(void* cobj, f32 x);
void HSD_CObjSetOrtho(void* cobj, f32 t, f32 b, f32 l, f32 r);
void HSD_CObjSetPerspective(void* cobj, f32 fov, f32 aspect);
f32* HSD_CObjGetInvViewingMtxPtr(void* cobj); /* cobj.c (C del port desde T5.45): Mtx 3×4 (BE) inversa de la de vista */
/* GObj (gobj*.c) */
HSD_GObj* fn_801D7D88(u16 classifier, u8 p_link, u8 priority);
HSD_GObj* fn_801D8DF0(u16 classifier, u8 p_link);
HSD_GObj* fn_801D8E20(u16 classifier);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority);
void fn_80064120(void* gobj, int pass);
s32 MATH_atan2(f32 y, f32 x);

extern u8 lbl_802261D8[];         /* GameCfg (en bytes) */
s32 fn_80053158(void);             /* chr_util.c, sin C del port: nº de personajes */
void* fn_80053484(s32 a, s32 b);   /* chr_util.c, sin C del port: personaje b (desde 1) o NULL */

extern u8 lbl_801FE2A0[];         /* +0xC…: formatos del volcado de depuración de la cámara */
extern u8 lbl_80222EB0[];         /* mandos: +0x68 botones pulsados (depuración) */
extern gs16 lbl_80222FB0;         /* pausa del juego (SlibPause) */
extern gs16 lbl_802233A8;         /* nivel de depuración (MenuCursor.unk0) */
extern gs32 lbl_80277070;         /* depuración: personaje elegido para la cámara */
extern gs32 lbl_80277074;         /* depuración: máximo de +0x10 visto en el frame */
extern const gf32 lbl_8027851C;   /* 0.00001 */
extern const gf64 lbl_80278530;   /* 4503601774854144.0 (2^52 + 2^31: s32 → float) */
extern const gf32 lbl_80278538;   /* 0.005493164 (360 / 65536) */
extern const gf32 lbl_80278680;   /* 12.5 */
extern const gf64 lbl_802785E8;   /* 12.5 */
void GLIB_DPrintf(char* fmt, ...);
f32 HSD_CObjGetFov(void* cobj);
f32* HSD_CObjGetViewingMtxPtr(void* cobj);
f32 PSVECMag(const void* v);
int fn_8002B58C(void);            /* chr_obj.c */
int fn_8002B6D8(void);            /* chr_obj.c */
/* de este fichero, sin C del port (firmas deducidas con callgraph argregs: fn_80021D48, fn_80022CBC, fn_80020834,
 * fn_80023734 y fn_8002009C solo leen r3; fn_80024530 y fn_800290B8 leen r3 y r5, no r4) */
s32 fn_800241D4(void* cam, void* chr, void* out);
void fn_80024530(void* cam, u32 x, s32 n);
void fn_80020444(void* cam, s32 k);
void fn_800290B8(void* cam, u32 x, s32 n);
void fn_800274F4(void* cam, u32 x);
void fn_80021D48(void* cam);
void fn_80022CBC(void* cam);
void fn_80020834(void* cam);
void fn_80023734(void* cam);
void fn_8002009C(void* cam);

extern const gf32 lbl_8027853C;   /* 0.055 */
extern const gf32 lbl_80278540;   /* 0.3 */
extern const gf32 lbl_80278544;   /* 0.05 */
extern const gf32 lbl_80278548;   /* 182.04445 (65536 / 360) */
extern const gf32 lbl_8027854C;   /* -0.8 */
extern GPTR(f32) lbl_8027703C;    /* tabla de senos (16384 floats) */
#define CAM_SIN(a) (((gf32*)GVP(f32, lbl_8027703C))[((u32)(a) + 2) >> 2 & 0x3FFF].v)
#include "guest/ppcint.h"
s32 HSD_CObjMtxIsDirty(void* cobj);
u32 HSD_CObjGetFlags(void* cobj);
void HSD_CObjSetupViewingMtx(void* cobj);
/* de este fichero, sin C del port: (CObj, posición +0xE4, objetivo +0xF0, cámara (no se lee), +0x40, +0xD4, factor) */
void fn_8001F834(void* cobj, void* pos, void* tar, void* cam, s32 a, s32 b, f32 k);
void fn_8001F280(void* cobj, void* pos, void* tar, void* cam, s32 a, s32 b, f32 k);
void fn_8001FA8C(void* cobj, void* pos, void* tar, void* cam, s32 a, s32 b, f32 k);

/* prototipos de este fichero (mismas firmas que en seq12.c y chr_phys.c) */
void fn_8001EC94(void* p, u32 cobj);
void fn_8001EA8C(void* cam, s32 b);
void fn_800200F4(void* cam, void* c1, void* c2, s32 x);
void fn_8001FC74(void* cam, u32 x);
void fn_800290B4(void* cam, u32 x);
void* fn_8001D7C8(void);
void* fn_800299DC(void* cam, s32 b);
s32 fn_8001D6E8(s32 i);
void* fn_8001D71C(s32 i);
void* fn_8001D624(s32 a, s32 b);
HSD_GObj* fn_8001D66C(s32 link);
HSD_GObj* fn_8001D750(void);
void fn_800299D8(void);
void fn_80029964(void* cam, s32 b);
void fn_80020010(void* p, s32 x);

/* CObj de la escena de combate: viewport y scissor de 640 × 480, ojo en (0, 10, 40) mirando a (0, 10, 0), cerca 0,1,
 * lejos 32768, ortográfica 480 × 640 y perspectiva de 40° (1,27). Igual que fn_800D8F54 salvo el ojo y el fov */
void* fn_8001D7C8(void) {
    void* c = HSD_CObjAlloc();
    u8 sc[8];                  /* sp+0x08 */
    gf32 v[3];                 /* sp+0x10 */
    u8 vp[0x10];               /* sp+0x1C */

    HSD_CObjSetFlags(c, 0);
    HSD_CObjSetProjectionType(c, 1);
    HSD_CObjGetViewportf(c, vp);
    HSD_CObjGetScissor(c, sc);
    HSD_CObjSetViewportfx4(c, lbl_802784F0.v, lbl_802784F4.v, lbl_802784F0.v, lbl_802784F8.v);
    HSD_CObjSetScissorx4(c, 0, 0x280, 0, 0x1E0);
    v[0].v = lbl_802784F0.v;
    v[1].v = lbl_802784FC.v;
    v[2].v = lbl_80278500.v;
    HSD_CObjSetEyePosition(c, (void*)v);
    v[0].v = lbl_802784F0.v;
    v[1].v = lbl_802784FC.v;
    v[2].v = lbl_802784F0.v;
    HSD_CObjSetInterest(c, (void*)v);
    HSD_CObjSetRoll(c, lbl_802784F0.v);
    HSD_CObjSetNear(c, lbl_80278504.v);
    HSD_CObjSetFar(c, lbl_80278508.v);
    HSD_CObjSetOrtho(c, lbl_802784F0.v, lbl_802784F8.v, lbl_802784F0.v, lbl_802784F4.v);
    HSD_CObjSetPerspective(c, lbl_80278500.v, lbl_8027850C.v);
    return c;
}

/* RKO (30/09/26 22:50) — T5.45: ángulo de la cámara de la escena alrededor del eje y (1/65536 de vuelta, con signo
 * cambiado): -atan2(m[2][0], m[2][2]) de la matriz inversa de la de vista. i no se lee (el asm no toca r3 antes de
 * llamar a fn_8001D71C, que tampoco lo lee) */
s32 fn_8001D6E8(s32 i) {
    f32* m = HSD_CObjGetInvViewingMtxPtr(fn_8001D71C(i));

    return -MATH_atan2(((gf32*)m)[8].v, ((gf32*)m)[10].v);
}

/* RKO (30/09/26 22:50) — T5.45: reiniciar el estado de la cámara (hoja sin marco). b no se lee y el asm no toca r3:
 * devuelve cam (el grupo 0x22/0x00 lo guarda en r19/r21) */
void* fn_800299DC(void* cam, s32 b) {
    u8* c = cam;

    (void)b;
    U32AT(c, 0x0) = 0;
    U32AT(c, 0x4) = 0;
    U32AT(c, 0x8) = 0;
    U32AT(c, 0xC) = 0;
    U32AT(c, 0x10) = 0;
    U32AT(c, 0x14) = 0;
    U32AT(c, 0x18) = 0;
    S32AT(c, 0x1C) = -1;
    S32AT(c, 0x20) = -1;
    U32AT(c, 0x24) = 0;
    S32AT(c, 0x28) = 4;
    S32AT(c, 0x2C) = 4;
    U32AT(c, 0x40) = 0;
    U32AT(c, 0x44) = 0;
    U32AT(c, 0x48) = 0;
    U32AT(c, 0x4C) = 0;
    F32AT(c, 0x30) = lbl_80278514.v;
    F32AT(c, 0x34) = lbl_80278514.v;
    F32AT(c, 0x38) = lbl_80278514.v;
    F32AT(c, 0x3C) = lbl_80278514.v;
    U32AT(c, 0x50) = 0;
    F32AT(c, 0x54) = lbl_802784F0.v;
    F32AT(c, 0x58) = lbl_802784F0.v;
    U32AT(c, 0x9C) = 0;
    U32AT(c, 0xA0) = 0;
    S32AT(c, 0xD4) = 0x438E;
    U32AT(c, 0xA4) = 0;
    U32AT(c, 0xA8) = 0;
    U32AT(c, 0xAC) = 0;
    U32AT(c, 0xB0) = 0;
    U32AT(c, 0xB4) = 0;
    U32AT(c, 0xB8) = 0;
    U32AT(c, 0xBC) = 0;
    U32AT(c, 0xC0) = 0;
    U32AT(c, 0xC4) = 0;
    U32AT(c, 0xC8) = 0;
    U32AT(c, 0xCC) = 0;
    U32AT(c, 0xD0) = 0;
    F32AT(c, 0x114) = lbl_802784F0.v;
    F32AT(c, 0x118) = lbl_802784F0.v;
    F32AT(c, 0x11C) = lbl_802784F0.v;
    F32AT(c, 0xE4) = lbl_802784F0.v;   /* posición (0, 10, 50) */
    F32AT(c, 0xE8) = lbl_802784FC.v;
    F32AT(c, 0xEC) = lbl_80278584.v;
    F32AT(c, 0xF0) = lbl_802784F0.v;   /* objetivo (0, 10, 0) */
    F32AT(c, 0xF4) = lbl_802784FC.v;
    F32AT(c, 0xF8) = lbl_802784F0.v;
    F32AT(c, 0xD8) = lbl_802784F0.v;
    F32AT(c, 0xDC) = lbl_802784F0.v;
    F32AT(c, 0xE0) = lbl_80278514.v;
    F32AT(c, 0x2C4) = lbl_802784F0.v;
    F32AT(c, 0x2C8) = lbl_802784F0.v;
    F32AT(c, 0x2CC) = lbl_802784F0.v;
    F32AT(c, 0x2D0) = lbl_802784F0.v;
    F32AT(c, 0x2D4) = lbl_802784F0.v;
    F32AT(c, 0x2D8) = lbl_802784F0.v;
    S32AT(c, 0x29C) = 0;               /* tijera fija y destino de la animada: 640 × 480 */
    S32AT(c, 0x2A0) = 0x280;
    S32AT(c, 0x2A4) = 0;
    S32AT(c, 0x2A8) = 0x1E0;
    S32AT(c, 0x2AC) = 0;
    S32AT(c, 0x2B0) = 0x280;
    S32AT(c, 0x2B4) = 0;
    S32AT(c, 0x2B8) = 0x1E0;
    S32AT(c, 0x2BC) = 0;
    S32AT(c, 0x2C0) = 0;
    return cam;
}

/* RKO (30/09/26 22:54) — T5.45: CObj de la cámara de la escena (GObj de clase 0 en cualquier p_link); si no hay, la crea
 * en el p_link 0. i no se lee */
void* fn_8001D71C(s32 i) {
    HSD_GObj* g = fn_801D8E20(0);

    (void)i;
    if (g == NULL) {
        g = fn_8001D750();
    }
    return DP(void, g->hsd_obj);
}

/* RKO (30/09/26 22:54) — T5.45: lo mismo en el p_link (u8)b; si no hay, la crea allí. a no se lee */
void* fn_8001D624(s32 a, s32 b) {
    HSD_GObj* g = fn_801D8DF0(0, (u8)b);

    (void)a;
    if (g == NULL) {
        g = fn_8001D66C(b);
    }
    return DP(void, g->hsd_obj);
}

/* RKO (30/09/26 22:54) — T5.45: GObj de la cámara de la escena (clase 0, p_link (u8)link, prioridad 0x80): CObj de
 * fn_8001D7C8, dibujo por fn_80064120 con prioridad 0x1E y gx_links 0x0000000802000021 */
HSD_GObj* fn_8001D66C(s32 link) {
    HSD_GObj* g = fn_801D7D88(0, (u8)link, 0x80);

    fn_801D8E70(g, lbl_80277AC3, fn_8001D7C8());
    fn_801D86B8(g, GFNP(fn_80064120), 0x1E);
    g->gxlink_prios = ((u64)8 << 32) | 0x02000021; /* el original: 0x24 y luego 0x20 */
    return g;
}

/* RKO (30/09/26 22:54) — T5.45: lo mismo en el p_link 0 */
HSD_GObj* fn_8001D750(void) {
    HSD_GObj* g = fn_801D7D88(0, 0, 0x80);

    fn_801D8E70(g, lbl_80277AC3, fn_8001D7C8());
    fn_801D86B8(g, GFNP(fn_80064120), 0x1E);
    g->gxlink_prios = ((u64)8 << 32) | 0x02000021;
    return g;
}

/* RKO (30/09/26 22:54) — T5.45: vacía (el grupo 0x22/0x01 le pasa la cámara) */
void fn_800299D8(void) {}

/* RKO (30/09/26 22:54) — T5.45: lista de personajes de la cámara: +0x9C = cuántos, +0xA4… = cada uno (b no se lee; la
 * cuenta se relee en cada vuelta) */
void fn_80029964(void* cam, s32 b) {
    u8* c = cam;
    s32 i;

    (void)b;
    S32AT(c, 0x9C) = fn_80053158();
    for (i = 0; i < S32AT(cam, 0x9C); i++) {
        U32AT(c, 0xA4 + 4 * i) = GADDR(fn_80053484(0, i + 1));
    }
}

/* RKO (30/09/26 22:54) — T5.45: modo x de la cámara p (NULL: nada): reinicia +0x8, los contadores +0x40…+0x4C y los
 * factores +0x30…+0x3C a 1; quita el flag 0x10000000; en los modos 3 y 5, flag 0x02000000 si GameCfg+0x34 > 2 */
void fn_80020010(void* p, s32 x) {
    u8* c = p;

    if (c == NULL) return;
    U32AT(c, 0x8) = 0;
    S32AT(c, 0x4) = x;
    U32AT(c, 0x40) = 0;
    U32AT(c, 0x44) = 0;
    U32AT(c, 0x48) = 0;
    U32AT(c, 0x4C) = 0;
    F32AT(c, 0x34) = lbl_80278514.v;
    F32AT(c, 0x30) = lbl_80278514.v;
    F32AT(c, 0x38) = lbl_80278514.v;
    F32AT(c, 0x3C) = lbl_80278514.v;
    U32AT(c, 0x0) &= ~0x10000000u;
    if (S32AT(c, 0x4) == 3 || S32AT(c, 0x4) == 5) {
        if (S32AT(lbl_802261D8, 0x34) > 2) {
            U32AT(c, 0x0) |= 0x02000000u;
        } else {
            U32AT(c, 0x0) &= ~0x02000000u;
        }
    }
}

/* RKO (30/09/26 23:14) — T5.45: volcado de depuración de la cámara con GLIB_DPrintf (estado, ángulos, posición,
 * objetivo, matrices de vista y fov del CObj de la escena); NULL: nada. b no se lee */
void fn_8001EA8C(void* cam, s32 b) {
    u8* c = cam;
    const char* fmt = (const char*)lbl_801FE2A0;
    void* cobj;
    f32 fov, ang;
    gf32* m;
    s32 i;

    (void)b;
    if (c == NULL) return;
    GLIB_DPrintf((char*)fmt + 0xC, U32AT(c, 0x0), S32AT(c, 0x4), S32AT(c, 0x8), U32AT(c, 0x10), U32AT(c, 0x14),
                 S32AT(c, 0x1C), S32AT(c, 0x20));
    ang = (f32)fn_8001D6E8(0);
    GLIB_DPrintf((char*)fmt + 0x3C, U32AT(c, 0x50), (f64)F32AT(c, 0x58), (f64)F32AT(c, 0x54),
                 (f64)(f32)(lbl_80278538.v * (f32)S32AT(c, 0xD4)), (f64)(f32)(lbl_80278538.v * ang));
    GLIB_DPrintf((char*)fmt + 0x70, (f64)F32AT(c, 0xE4), (f64)F32AT(c, 0xE8), (f64)F32AT(c, 0xEC));
    GLIB_DPrintf((char*)fmt + 0x88, (f64)F32AT(c, 0xF0), (f64)F32AT(c, 0xF4), (f64)F32AT(c, 0xF8));
    cobj = fn_8001D71C(0);
    fov = HSD_CObjGetFov(cobj);
    GLIB_DPrintf((char*)fmt + 0xA0);
    m = (gf32*)HSD_CObjGetViewingMtxPtr(cobj);
    for (i = 0; i < 3; i++) {
        GLIB_DPrintf((char*)fmt + 0xAC, (f64)m[4 * i].v, (f64)m[4 * i + 1].v, (f64)m[4 * i + 2].v, (f64)m[4 * i + 3].v);
    }
    GLIB_DPrintf((char*)fmt + 0xC8);
    m = (gf32*)HSD_CObjGetInvViewingMtxPtr(cobj);
    for (i = 0; i < 3; i++) {
        GLIB_DPrintf((char*)fmt + 0xAC, (f64)m[4 * i].v, (f64)m[4 * i + 1].v, (f64)m[4 * i + 2].v, (f64)m[4 * i + 3].v);
    }
    GLIB_DPrintf((char*)fmt + 0xD8, (f64)fov);
}

/* normalizar en simple (1/|v| y tres fmuls); con |v| == 0 suma 0.00001 a la x y vuelve a medir sin comprobar */
static void cam_normalize(gf32* v) {
    f32 m = PSVECMag((void*)v);
    f32 k;

    if (lbl_802784F0.v == m) {
        v[0].v = v[0].v + lbl_8027851C.v;
        m = PSVECMag((void*)v);
    }
    k = lbl_80278514.v / m;
    v[0].v = v[0].v * k;
    v[1].v = v[1].v * k;
    v[2].v = v[2].v * k;
}

/* RKO (30/09/26 23:34) — T5.45: punto al que mira la cámara en el personaje chr (out = 3 floats; antes de nada,
 * (0, 12.5, 0)). Sin personaje o sin modelo (+0x110): 0. Con el flag 0x00200000 de la cámara, su posición (+0x19C)
 * a la altura suelo (+0x174) + 12.5; si no, la traslación del JObj +0x2C4 del modelo si está en el aire (+0x128 &
 * 0x40100000 o +0x12C & 0x40000; como mínimo a la altura suelo + 12.5, comparado en doble) o la posición a esa altura.
 * Devuelve 1 si hay personaje con modelo */
s32 fn_800241D4(void* cam, void* chr, void* out) {
    u8* ch = chr;
    gf32* o = (gf32*)out;
    u8* j;
    f64 h;

    o[0].v = lbl_802784F0.v;
    o[1].v = lbl_80278680.v;
    o[2].v = lbl_802784F0.v;
    if (ch == NULL) return 0;
    if (U32AT(ch, 0x110) == 0) return 0;
    if (U32AT(cam, 0x0) & 0x00200000u) {
        o[0].v = F32AT(ch, 0x19C);
        o[1].v = F32AT(ch, 0x1A0);
        o[2].v = F32AT(ch, 0x1A4);
        o[1].v = (f32)(lbl_802785E8.v + (f64)F32AT(ch, 0x174));
        return 1;
    }
    o[1].v = (f32)(lbl_802785E8.v + (f64)F32AT(ch, 0x174));
    j = DP(u8, U32AT(DP(u8, U32AT(DP(u8, U32AT(ch, 0x110)), 0x3C)), 0x2C4));
    if ((U32AT(ch, 0x128) & 0x40100000u) || (U32AT(ch, 0x12C) & 0x00040000u)) {
        f32 x = F32AT(j, 0x50), y = F32AT(j, 0x60), z = F32AT(j, 0x70);

        o[0].v = x;
        o[1].v = y;
        o[2].v = z;
        h = lbl_802785E8.v + (f64)F32AT(ch, 0x174);
        if ((f64)o[1].v < h) { /* fcmpo + bge: con NaN no se toca */
            o[1].v = (f32)h;
        }
    } else {
        /* el asm lee también aquí la traslación del JObj (a su pila, sin usarla): el C no la lee */
        o[0].v = F32AT(ch, 0x19C);
        o[1].v = F32AT(ch, 0x1A0);
        o[2].v = F32AT(ch, 0x1A4);
        o[1].v = (f32)(lbl_802785E8.v + (f64)F32AT(ch, 0x174));
    }
    return 1;
}

/* RKO (30/09/26 23:14) — T5.45: eje lateral de la cámara entre dos personajes: x == 0 quita el flag 8; con más de 2
 * jugadores (GameCfg+0x34 > 2) usa c1 y c2, si no los personajes +0xA4/+0xA8 de la cámara. Si alguno tiene posición
 * (fn_800241D4), +0xD8 = normalizado(arriba × normalizado(p1 - p2)) y el flag 0x40 = que la cámara (+0xE4 - +0xF0) mire
 * al lado contrario (producto escalar < 0 o NaN) */
void fn_800200F4(void* cam, void* c1, void* c2, s32 x) {
    u8* c = cam;
    gf32 e[3];                 /* sp+0x08 */
    gf32 s[3];                 /* sp+0x14 */
    gf32 up[3];                /* sp+0x20 */
    gf32 d[3];                 /* sp+0x2C */
    gf32 b[3];                 /* sp+0x38 */
    gf32 a[3];                 /* sp+0x44 */
    void* p1 = c1;
    void* p2 = c2;
    s32 ra, rb;
    f32 dot;

    if (x == 0) {
        U32AT(c, 0x0) &= ~0x8u;
    }
    if (S32AT(lbl_802261D8, 0x34) <= 2) {
        p1 = DP(void, U32AT(c, 0xA4));
        p2 = DP(void, U32AT(c, 0xA8));
    }
    ra = fn_800241D4(c, p1, (void*)a);
    rb = fn_800241D4(c, p2, (void*)b);
    if (ra == 0 && rb == 0) return;
    d[0].v = a[0].v - b[0].v;
    d[1].v = a[1].v - b[1].v;
    d[2].v = a[2].v - b[2].v;
    up[0].v = lbl_802784F0.v;
    up[1].v = lbl_80278514.v;
    up[2].v = lbl_802784F0.v;
    cam_normalize(d);
    s[0].v = PPC_FMSUBS(up[1].v, d[2].v, up[2].v * d[1].v);
    s[2].v = PPC_FMSUBS(up[0].v, d[1].v, up[1].v * d[0].v);
    s[1].v = PPC_FMSUBS(up[2].v, d[0].v, up[0].v * d[2].v);
    cam_normalize(s);
    F32AT(c, 0xD8) = s[0].v;
    F32AT(c, 0xDC) = s[1].v;
    F32AT(c, 0xE0) = s[2].v;
    e[0].v = F32AT(c, 0xE4) - F32AT(c, 0xF0);
    e[1].v = F32AT(c, 0xE8) - F32AT(c, 0xF4);
    e[2].v = F32AT(c, 0xEC) - F32AT(c, 0xF8);
    cam_normalize(e);
    dot = PPC_FMADDS(s[2].v, e[2].v, PPC_FMADDS(s[0].v, e[0].v, s[1].v * e[1].v));
    if (dot >= lbl_802784F0.v) {
        U32AT(c, 0x0) &= ~0x40u;
    } else {
        U32AT(c, 0x0) |= 0x40u;
    }
}

/* RKO (30/09/26 23:14) — T5.45: vacía */
void fn_800290B4(void* cam, u32 x) {
    (void)cam;
    (void)x;
}

/* RKO (12/10/26 17:18) — T5.62: fn_800274F4, desde el asm: modo 2 de la cámara (lo llama fn_8001FC74). Primero
 * fn_8001DE8C(cam, matriz +0x21C, personaje +0x24, +0x1C, +0x20, flag 0x100 de +0x50); después, por los flags de +0x50
 * (releídos tras la llamada): 0x8000 o 0x10000 → fn_80024ADC, 0x200 → fn_80026734, 0x400 → fn_80025EC8 y, si no,
 * fn_80026B5C. El asm les pasa r4 = x, que no leen (callgraph argregs: solo r3). Las cuatro tienen C del port desde
 * T5.63 (RKO 13/10/26 07:34, rev-cam), al final del fichero. */
void fn_8001DE8C(void* cam, void* mtx, void* chr, s32 x, s32 y, s32 flag);
void fn_80024ADC(void* cam);
void fn_80026734(void* cam);
void fn_80025EC8(void* cam);
void fn_80026B5C(void* cam);
void fn_800274F4(void* cam, u32 x) {
    u8* c = cam;
    u32 f;

    (void)x;
    fn_8001DE8C(c, c + 0x21C, DP(void, U32AT(c, 0x24)), S32AT(c, 0x1C), S32AT(c, 0x20),
                (U32AT(c, 0x50) & 0x100) ? 1 : 0);
    f = U32AT(c, 0x50);
    if ((f & 0x8000) || (f & 0x10000)) {
        fn_80024ADC(c);
    } else if (f & 0x200) {
        fn_80026734(c);
    } else if (f & 0x400) {
        fn_80025EC8(c);
    } else {
        fn_80026B5C(c);
    }
}

/* RKO (30/09/26 23:14) — T5.45: actualización por frame de la cámara según su modo (+0x4). Con depuración (nivel ≥ 3)
 * los botones eligen el personaje de lbl_80277070 (limitado por el máximo de +0x10 visto); con depuración y pausa 15 o
 * el flag 0x20 (que un botón alterna), cámara libre (fn_80020444(1) + fn_800290B8). En pausa, nada. Al entrar en un
 * modo (+0x8 == 0 o flag 0x80) cuenta +0x8 y prepara el modo 3 (fn_80020444(0)) o pasa del 5 al 3; después el modo
 * 0/1/2/4 llama a su función, y el 3/5 a la de la escena (entrenamiento 10/11: según +0x14) o a la de la cantidad de
 * personajes (fn_8002B58C/fn_8002B6D8) */
void fn_8001FC74(void* cam, u32 x) {
    u8* c = cam;
    s16 lv = lbl_802233A8.v;
    s32 m;

    if (lv >= 3) {
        if (lbl_80277074.v < S32AT(c, 0x10)) {
            lbl_80277074.v = S32AT(c, 0x10);
        }
        if (S32AT(c, 0x10) == 0) {
            u32 btn = U32AT(lbl_80222EB0, 0x68);

            if (btn & 4) lbl_80277070.v = lbl_80277070.v + 1;
            if (btn & 8) lbl_80277070.v = lbl_80277070.v - 1;
            if (btn & 2) lbl_80277070.v = 0;
            if (btn & 1) lbl_80277070.v = 0;
            if (lbl_80277070.v < 0) {
                lbl_80277070.v = lbl_80277074.v;
            } else if (lbl_80277070.v > lbl_80277074.v) {
                lbl_80277070.v = 0;
            }
            lbl_80277074.v = 0;
        }
    }
    if (lv >= 3) {
        m = S32AT(c, 0x4);
        if (m == 2 || m == 4) {
            fn_80024530(c, x, lbl_80277070.v);
        }
    }
    if (lbl_802233A8.v != 0) {
        if (U32AT(lbl_80222EB0, 0x68) & 0x10) {
            U32AT(c, 0x0) ^= 0x20;
        }
        if (lbl_80222FB0.v == 0xF || (U32AT(c, 0x0) & 0x20)) {
            fn_80020444(c, 1);
            fn_800290B8(c, x, lbl_80277070.v);
            return;
        }
    }
    if (lbl_80222FB0.v != 0) return;
    if (S32AT(c, 0x8) == 0 || (U32AT(c, 0x0) & 0x80)) {
        S32AT(c, 0x8) = S32AT(c, 0x8) + 1;
        m = S32AT(c, 0x4);
        if (m == 3) {
            fn_80020444(c, 0);
        } else if (m == 5) {
            S32AT(c, 0x4) = 3;
        }
        U32AT(c, 0x0) &= ~0x80u;
    }
    switch (S32AT(c, 0x4)) {
    case 0:
        fn_800290B8(c, x, lbl_80277070.v);
        break;
    case 1:
        fn_800290B4(c, x);
        break;
    case 2:
        fn_800274F4(c, x);
        break;
    case 4:
        fn_8002009C(c);
        break;
    case 3:
    case 5: {
        s32 g = S32AT(lbl_802261D8, 0x14);
        s32 n;

        if (g == 10 || g == 11) {
            switch (S32AT(c, 0x14)) {
            case 0:
                fn_80021D48(c);
                break;
            case 1:
            case 2:
                fn_80022CBC(c);
                break;
            }
        } else if (U32AT(lbl_802261D8, 0x8) & 0x8000000Cu) {
            n = fn_8002B58C();
            if (n > 2) {
                fn_80020834(c);
            } else if (n == 1) {
                fn_80023734(c);
            } else {
                fn_80021D48(c);
            }
        } else {
            n = fn_8002B6D8();
            if (n > 2) {
                fn_8002B58C();
                fn_80020834(c);
            } else {
                fn_80021D48(c);
            }
        }
        break;
    }
    }
}

/* +0x114…+0x11C: vibración (amplitud +0x258… por el seno de la fase +0x24C…, que avanza +0x264…; la amplitud se
 * multiplica por +0x270…) */
static void cam_shake(u8* c, f32 k) {
    F32AT(c, 0x114) = F32AT(c, 0x258) * CAM_SIN(PPC_FCTIWZ(k * F32AT(c, 0x24C)));
    F32AT(c, 0x118) = F32AT(c, 0x25C) * CAM_SIN(PPC_FCTIWZ(k * F32AT(c, 0x250)));
    F32AT(c, 0x11C) = F32AT(c, 0x260) * CAM_SIN(PPC_FCTIWZ(k * F32AT(c, 0x254)));
}

/* traslación de la matriz de vista del CObj += +o, +o+4, +o+8 */
static void cam_add_trans(u8* co, u8* c, u32 o) {
    F32AT(co, 0x60) = F32AT(co, 0x60) + F32AT(c, o);
    F32AT(co, 0x70) = F32AT(co, 0x70) + F32AT(c, o + 4);
    F32AT(co, 0x80) = F32AT(co, 0x80) + F32AT(c, o + 8);
}

/* RKO (30/09/26 23:41) — T5.45: pasar la cámara p al CObj cobj: elige el factor de suavizado (+0x54, o 0.055/0.3 una
 * vez con los flags 0x00800000/0x01000000, 1 con 0x00010000/0x10 o CObj con flag 0x01000000, 0.05 si uno de los dos
 * primeros personajes tiene +0x14C & 0x40000000), mueve el CObj (0x8: fn_8001F834, 0x02000000: fn_8001F280, si no
 * fn_8001FA8C), rehace la matriz de vista, anima la tijera (flag 0x20000000, +0x2BC pasos) y suma a la traslación
 * +0x2C4 y la vibración: tipo +0x28 == 10 (senoidal), 11 (senoidal más el balanceo de +0x40) u otro (rebote ·-0.8 cada
 * +0x28 frames, cuenta en +0x2C) */
void fn_8001EC94(void* p, u32 cobj) {
    u8* c = p;
    u8* co = DP(u8, cobj);
    f32 k = F32AT(c, 0x54);
    u32 f = U32AT(c, 0x0);
    u8* p1;
    u8* p2;
    s32 m;

    if (f & 0x00800000u) {
        k = lbl_8027853C.v;
        U32AT(c, 0x0) = f & ~0x00800000u;
    }
    f = U32AT(c, 0x0);
    if (f & 0x01000000u) {
        k = lbl_80278540.v;
        U32AT(c, 0x0) = f & ~0x01000000u;
    }
    f = U32AT(c, 0x0);
    if (f & 0x00010000u) k = lbl_80278514.v;
    if (f & 0x10u) {
        k = lbl_80278514.v;
        U32AT(c, 0x0) &= ~0x10u;
    }
    p1 = fn_80053484(0, 1);
    p2 = fn_80053484(0, 2);
    if (p1 != NULL && (U32AT(p1, 0x14C) & 0x40000000u)) k = lbl_80278544.v;
    if (p2 != NULL && (U32AT(p2, 0x14C) & 0x40000000u)) k = lbl_80278544.v;
    if (HSD_CObjGetFlags(co) & 0x01000000u) k = lbl_80278514.v;
    f = U32AT(c, 0x0);
    if (f & 0x8u) {
        fn_8001F834(co, c + 0xE4, c + 0xF0, c, S32AT(c, 0x40), S32AT(c, 0xD4), k);
    } else if (f & 0x02000000u) {
        fn_8001F280(co, c + 0xE4, c + 0xF0, c, S32AT(c, 0x40), S32AT(c, 0xD4), k);
    } else {
        fn_8001FA8C(co, c + 0xE4, c + 0xF0, c, S32AT(c, 0x40), S32AT(c, 0xD4), k);
    }
    HSD_CObjMtxIsDirty(co);
    HSD_CObjSetupViewingMtx(co);
    if (lbl_80222FB0.v == 0) {
        f = U32AT(c, 0x0);
        if (f & 0x20000000u) {
            if (S32AT(c, 0x2BC) > S32AT(c, 0x2C0)) {
                s32 n = (s32)((u32)S32AT(c, 0x2BC) - (u32)S32AT(c, 0x2C0));
                u32 o;

                for (o = 0; o < 0x10; o += 4) { /* +0x29C… hacia +0x2AC… en n pasos */
                    S32AT(c, 0x29C + o) = (s32)((u32)S32AT(c, 0x29C + o) +
                                                (u32)PPC_DIVW((s32)((u32)S32AT(c, 0x2AC + o) - (u32)S32AT(c, 0x29C + o)), n));
                }
                HSD_CObjSetScissorx4(co, (u16)S32AT(c, 0x29C), (u16)S32AT(c, 0x2A0), (u16)S32AT(c, 0x2A4),
                                     (u16)S32AT(c, 0x2A8));
                S32AT(c, 0x2C0) = S32AT(c, 0x2C0) + 1;
            } else {
                U32AT(c, 0x0) = f & ~0x20000000u;
            }
        }
    }
    cam_add_trans(co, c, 0x2C4);
    if (HSD_CObjGetFlags(co) & 0x01000000u) return;
    m = S32AT(c, 0x28);
    if (m == 10) {
        f32 w = lbl_80278548.v;

        F32AT(c, 0x24C) = F32AT(c, 0x24C) + F32AT(c, 0x264);
        F32AT(c, 0x250) = F32AT(c, 0x250) + F32AT(c, 0x268);
        F32AT(c, 0x254) = F32AT(c, 0x254) + F32AT(c, 0x26C);
        cam_shake(c, w);
        F32AT(c, 0x258) = F32AT(c, 0x258) * F32AT(c, 0x270);
        F32AT(c, 0x25C) = F32AT(c, 0x25C) * F32AT(c, 0x274);
        F32AT(c, 0x260) = F32AT(c, 0x260) * F32AT(c, 0x278);
        cam_add_trans(co, c, 0x114);
    } else if (m == 11) {
        f32 w = lbl_80278548.v;

        if (lbl_80222FB0.v != 0) return;
        F32AT(c, 0x24C) = F32AT(c, 0x24C) + F32AT(c, 0x264);
        F32AT(c, 0x250) = F32AT(c, 0x250) + F32AT(c, 0x268);
        F32AT(c, 0x254) = F32AT(c, 0x254) + F32AT(c, 0x26C);
        F32AT(c, 0x27C) = F32AT(c, 0x27C) + F32AT(c, 0x284);
        cam_shake(c, w);
        S32AT(c, 0x40) = PPC_FCTIWZ(w * (F32AT(c, 0x280) * CAM_SIN(PPC_FCTIWZ(w * F32AT(c, 0x27C)))));
        F32AT(c, 0x258) = F32AT(c, 0x258) * F32AT(c, 0x270);
        F32AT(c, 0x25C) = F32AT(c, 0x25C) * F32AT(c, 0x274);
        F32AT(c, 0x260) = F32AT(c, 0x260) * F32AT(c, 0x278);
        F32AT(c, 0x280) = F32AT(c, 0x280) * F32AT(c, 0x288);
        cam_add_trans(co, c, 0x114);
    } else if (S32AT(c, 0x2C) == 0) {
        S32AT(c, 0x2C) = m;
        F32AT(c, 0x114) = F32AT(c, 0x114) * lbl_8027854C.v;
        F32AT(c, 0x118) = F32AT(c, 0x118) * lbl_8027854C.v;
        F32AT(c, 0x11C) = F32AT(c, 0x11C) * lbl_8027854C.v;
        cam_add_trans(co, c, 0x114);
    } else {
        S32AT(c, 0x2C) = S32AT(c, 0x2C) - 1;
    }
}

/* RKO (01/10/26 07:59) — T5.46: C del port, escrito desde el asm. Mover el CObj hacia la cámara, matrices que siguen a
 * los huesos de los personajes (grupo 0x22 de la VM: 0x0B/0x26/0x27) y el spline de los recorridos de claves. */
extern const gf32 lbl_80278510;   /* -1.0 */
extern const gf32 lbl_80278518;   /* 0.9 */
extern const gf32 lbl_80278520;   /* 0.5 */
extern const gf64 lbl_80278550;   /* 0.01 */
extern const gf32 lbl_80278558;   /* 0.0000958738 (2π / 65536) */
extern const gf64 lbl_80278660;   /* 0.5 */
extern const gf32 lbl_80278688;   /* 2.0 */
extern const gf64 lbl_802786C0;   /* 3.0 */
void HSD_CObjGetEyePosition(void* cobj, void* v);
void HSD_CObjGetInterest(void* cobj, void* v);
f32 HSD_CObjGetRoll(void* cobj);  /* cobj.c, sin C del port (devuelve f1) */
void HSD_CObjSetFov(void* cobj, f32 v);
void PSMTXIdentity(f32* m);
f32 fn_80062090(void);            /* stage.c (el asm le pasa r3 = 0, que no lee) */

/* RKO (01/10/26 07:59) — T5.46: acercar el CObj a la cámara con el factor k: ojo += (pos - ojo)·k e interés += (tar -
 * interés)·k (fmuls + fadds, sin FMA); si quedan en el mismo punto, ojo.y += 0.01 (en doble). Después roll += k·(a·2π/65536
 * - roll) y fov += k·((b/2)·360/65536 - fov), con fmsubs + fmadds. cam no se lee */
void fn_8001FA8C(void* cobj, void* pos, void* tar, void* cam, s32 a, s32 b, f32 k) {
    gf32* p = (gf32*)pos;
    gf32* t = (gf32*)tar;
    gf32 e[3];                 /* sp+0x14 */
    gf32 in[3];                /* sp+0x20 */
    f32 r;
    s32 i;

    (void)cam;
    HSD_CObjGetEyePosition(cobj, (void*)e);
    for (i = 0; i < 3; i++) {
        e[i].v = e[i].v + (p[i].v - e[i].v) * k;
    }
    HSD_CObjGetInterest(cobj, (void*)in);
    for (i = 0; i < 3; i++) {
        in[i].v = in[i].v + (t[i].v - in[i].v) * k;
    }
    if (e[0].v == in[0].v && e[1].v == in[1].v && e[2].v == in[2].v) { /* fcmpu + bne: con NaN no se toca */
        e[1].v = PPC_FRSP((f64)e[1].v + lbl_80278550.v);
    }
    HSD_CObjSetEyePosition(cobj, (void*)e);
    HSD_CObjSetInterest(cobj, (void*)in);
    r = HSD_CObjGetRoll(cobj);
    HSD_CObjSetRoll(cobj, PPC_FMADDS(k, PPC_FMSUBS(lbl_80278558.v, (f32)a, r), r));
    r = HSD_CObjGetFov(cobj);
    HSD_CObjSetFov(cobj, PPC_FMADDS(k, PPC_FMSUBS(lbl_80278538.v, (f32)(b / 2), r), r));
}

/* p × arriba y arriba × p con arriba = (0, 1, 0) en la pila: las mismas fmuls + fmsubs que el asm */
static void cam_cross_pu(gf32* o, const gf32* p) {
    f32 u0 = lbl_802784F0.v, u1 = lbl_80278514.v, u2 = lbl_802784F0.v;
    f32 x = PPC_FMSUBS(p[1].v, u2, p[2].v * u1);
    f32 y = PPC_FMSUBS(p[2].v, u0, p[0].v * u2);
    f32 z = PPC_FMSUBS(p[0].v, u1, p[1].v * u0);

    o[0].v = x;
    o[1].v = y;
    o[2].v = z;
}

static void cam_cross_up(gf32* o, const gf32* p) {
    f32 u0 = lbl_802784F0.v, u1 = lbl_80278514.v, u2 = lbl_802784F0.v;
    f32 x = PPC_FMSUBS(u1, p[2].v, u2 * p[1].v);
    f32 y = PPC_FMSUBS(u2, p[0].v, u0 * p[2].v);
    f32 z = PPC_FMSUBS(u0, p[1].v, u1 * p[0].v);

    o[0].v = x;
    o[1].v = y;
    o[2].v = z;
}

/* base de la matriz: columna 0 = v, columna 1 = arriba, columna 2 = w (la traslación no se toca) */
static void cam_put_basis(gf32* m, const gf32* v, const gf32* w) {
    m[0].v = v[0].v;
    m[1].v = lbl_802784F0.v;
    m[2].v = w[0].v;
    m[4].v = v[1].v;
    m[5].v = lbl_80278514.v;
    m[6].v = w[1].v;
    m[8].v = v[2].v;
    m[9].v = lbl_802784F0.v;
    m[10].v = w[2].v;
}

/* espejo: columna 0 · -1 */
static void cam_mirror(gf32* m) {
    m[0].v = m[0].v * lbl_80278510.v;
    m[4].v = m[4].v * lbl_80278510.v;
    m[8].v = m[8].v * lbl_80278510.v;
}

/* rehacer la base con el eje y vertical: si |m[1][0]| > 0.9, desde la columna 2 (v = arriba × c2, w = v × arriba); si
 * no (o NaN), desde la columna 0 (w = c0 × arriba, v = arriba × w). Todo normalizado; luego el espejo */
static void cam_basis(gf32* m, s32 mirror) {
    gf32 a[3];
    gf32 v[3];                 /* sp+0x20 */
    gf32 w[3];                 /* sp+0x08 */

    if (fabsf(m[4].v) > lbl_80278518.v) {
        a[0].v = m[2].v;
        a[1].v = m[6].v;
        a[2].v = m[10].v;
        cam_cross_up(v, a);
        cam_normalize(v);
        cam_cross_pu(w, v);
        cam_normalize(w);
    } else {
        a[0].v = m[0].v;
        a[1].v = m[4].v;
        a[2].v = m[8].v;
        cam_cross_pu(w, a);
        cam_normalize(w);
        cam_cross_up(v, w);
        cam_normalize(v);
    }
    cam_put_basis(m, v, w);
    if (mirror) cam_mirror(m);
}

/* índice x del modelo mdl si es un hueco válido (+0x28: tabla cuya 1.ª media palabra es la cuenta), o -1 */
static s32 cam_bone_index(u8* mdl, s32 x) {
    u32 t = U32AT(mdl, 0x28);
    s16 n;

    if (t == 0) return -1;
    n = ((gs16*)DP(u8, t))->v;
    if (n <= 0) return -1;
    if (x >= n) return -1;
    return x;
}

/* dirección de la matriz (+0x44) del JObj (+0xA8) del hueco i (0xB4 B cada uno desde +0x3C del modelo). El asm la
 * calcula también con i = -1 (lee 0xC B antes del primer hueco) aunque después no la use */
static u32 cam_bone_mtx(u8* mdl, s32 i) {
    return U32AT(DP(u8, U32AT(mdl, 0x3C) + (u32)i * 0xB4u), 0xA8) + 0x44u;
}

/* giro del hueco 0 con los ejes en orden (z, x, y) y traslación de la matriz b */
static void cam_bone_rot0(gf32* m, u8* mdl, u32 b) {
    u8* r = DP(u8, U32AT(DP(u8, U32AT(mdl, 0x3C)), 0xA8));
    u8* t = DP(u8, b);

    m[0].v = F32AT(r, 0x4C);
    m[1].v = F32AT(r, 0x44);
    m[2].v = F32AT(r, 0x48);
    m[3].v = F32AT(t, 0xC);
    m[4].v = F32AT(r, 0x5C);
    m[5].v = F32AT(r, 0x54);
    m[6].v = F32AT(r, 0x58);
    m[7].v = F32AT(t, 0x1C);
    m[8].v = F32AT(r, 0x6C);
    m[9].v = F32AT(r, 0x64);
    m[10].v = F32AT(r, 0x68);
    m[11].v = F32AT(t, 0x2C);
}

/* la matriz b entera con las columnas de giro en orden (2, 0, 1) */
static void cam_bone_copy(gf32* m, u32 b) {
    u8* s = DP(u8, b);

    m[0].v = F32AT(s, 0x8);
    m[1].v = F32AT(s, 0x0);
    m[2].v = F32AT(s, 0x4);
    m[3].v = F32AT(s, 0xC);
    m[4].v = F32AT(s, 0x18);
    m[5].v = F32AT(s, 0x10);
    m[6].v = F32AT(s, 0x14);
    m[7].v = F32AT(s, 0x1C);
    m[8].v = F32AT(s, 0x28);
    m[9].v = F32AT(s, 0x20);
    m[10].v = F32AT(s, 0x24);
    m[11].v = F32AT(s, 0x2C);
}

/* RKO (01/10/26 07:59) — T5.46: matriz que sigue al hueco x del personaje chr (modelo +0x110, flags +0x114 con el bit 4 =
 * espejo). x < 0: identidad con la y de fn_80062090. Hueco válido y flag 0: giro del hueco 0 y traslación del hueco x
 * (espejo con el bit 4). Con flag: la matriz del hueco y después la base rehecha con el eje y vertical (también sin
 * personaje o con hueco no válido, sobre lo que hubiera en mtx). cam no se lee */
void fn_8001D8E4(void* cam, void* mtx, void* chr, s32 x, s32 flag) {
    gf32* m = (gf32*)mtx;
    u8* ch = (u8*)chr;
    s32 mirror = 0;

    (void)cam;
    if (x < 0) {
        PSMTXIdentity((f32*)m);
        m[7].v = fn_80062090();
        return;
    }
    if (ch != NULL) {
        u8* mdl = DP(u8, U32AT(ch, 0x110));
        s32 i = cam_bone_index(mdl, x);
        u32 b = cam_bone_mtx(mdl, i);

        if (i >= 0) {
            if (flag == 0) {
                cam_bone_rot0(m, mdl, b);
                if (U32AT(DP(u8, U32AT(ch, 0x114)), 0x0) & 4) cam_mirror(m);
                return;
            }
            cam_bone_copy(m, b);
            if (U32AT(DP(u8, U32AT(ch, 0x114)), 0x0) & 4) mirror = 1;
        }
    }
    if (flag == 0) return;
    cam_basis(m, mirror);
}

/* RKO (01/10/26 07:59) — T5.46: lo mismo entre dos personajes: el 2.º es el +0x40 de chr (con el bit 0x2000 de +0x50, el
 * +0x954 si lo hay), o con el bit 0x4000 los personajes 1 y 2. Con el CObj (+0x670) en modo 0x01000000 se usan los
 * modelos gemelos (+0x124) y la palabra +0xC0 de los flags. Con los dos huecos válidos: traslación = punto medio y base
 * con el eje x a lo largo de la recta entre los dos (y vertical). Con uno solo, como fn_8001D8E4. El bit 0x08000000 de
 * +0x50 pone a 0 la y de la traslación en los caminos que vuelven antes de la base. x < 0 e y < 0: identidad.
 * Si solo el 1.º índice no es un hueco válido e y < 0, el asm usa en el 2.º hueco un registro que no ha escrito (r26, lo
 * que dejó el llamador): aquí vale 0 y falla igual que con el arnés de ppcdiff */
void fn_8001DE8C(void* cam, void* mtx, void* chr, s32 x, s32 y, s32 flag) {
    u8* c = (u8*)cam;
    gf32* m = (gf32*)mtx;
    u8* c1 = (u8*)chr;
    u8* c2;
    u32 m1, m2;                /* modelos (r3, r4) */
    u32 f1, f2;                /* palabras de flags (r5, r6) */
    s32 i1 = -1, i2 = -1;
    u32 b1 = 0, b2 = 0;        /* matrices de los huecos (r27, r26) */
    s32 mirror = 0;
    u32 fl;

    if (x < 0 && y < 0) {
        PSMTXIdentity((f32*)m);
        m[7].v = fn_80062090();
        return;
    }
    if (c1 == NULL) goto basis;
    fl = U32AT(c, 0x50);
    if (fl & 0x4000) {
        c1 = (u8*)fn_80053484(0, 1);
        c2 = (u8*)fn_80053484(0, 2);
    } else if ((fl & 0x2000) && U32AT(c1, 0x954) != 0) {
        c2 = DP(u8, U32AT(c1, 0x954));
    } else {
        c2 = DP(u8, U32AT(c1, 0x40));
    }
    if (HSD_CObjGetFlags(DP(void, U32AT(c, 0x670))) & 0x01000000u) {
        m1 = U32AT(DP(u8, U32AT(c1, 0x110)), 0x124);
        m2 = U32AT(DP(u8, U32AT(c2, 0x110)), 0x124);
        f1 = U32AT(c1, 0x114) + 0xC0u;
        f2 = U32AT(c2, 0x114) + 0xC0u;
    } else {
        m1 = U32AT(c1, 0x110);
        m2 = U32AT(c2, 0x110);
        f1 = U32AT(c1, 0x114);
        f2 = U32AT(c2, 0x114);
    }
    if (c1 != NULL && x >= 0) {
        i1 = cam_bone_index(DP(u8, m1), x);
        b1 = cam_bone_mtx(DP(u8, m1), i1);
    }
    if (c2 != NULL && y >= 0) {
        i2 = cam_bone_index(DP(u8, m2), y);
        b2 = cam_bone_mtx(DP(u8, m2), i2);
    }
    if (i1 >= 0 && i2 >= 0) {
        u8* p1 = DP(u8, b1);
        u8* p2 = DP(u8, b2);
        gf32 d[3];             /* sp+0x20 */
        gf32 w[3];             /* sp+0x08 */
        gf32 v[3];             /* sp+0x20 */

        m[3].v = PPC_FMADDS(lbl_80278520.v, F32AT(p1, 0xC) - F32AT(p2, 0xC), F32AT(p2, 0xC));
        m[7].v = PPC_FMADDS(lbl_80278520.v, F32AT(p1, 0x1C) - F32AT(p2, 0x1C), F32AT(p2, 0x1C));
        m[11].v = PPC_FMADDS(lbl_80278520.v, F32AT(p1, 0x2C) - F32AT(p2, 0x2C), F32AT(p2, 0x2C));
        d[0].v = F32AT(p2, 0xC) - F32AT(p1, 0xC);
        d[1].v = F32AT(p2, 0x1C) - F32AT(p1, 0x1C);
        d[2].v = F32AT(p2, 0x2C) - F32AT(p1, 0x2C);
        cam_normalize(d);
        cam_cross_pu(w, d);
        cam_normalize(w);
        cam_cross_up(v, w);
        cam_normalize(v);
        cam_put_basis(m, v, w);
        if (U32AT(c, 0x50) & 0x08000000u) m[7].v = lbl_802784F0.v;
        return;
    }
    if (i1 >= 0) {
        if (c1 == NULL) goto basis;
        if (flag == 0) {
            cam_bone_rot0(m, DP(u8, m1), b1);
            if (U32AT(DP(u8, f1), 0x0) & 4) cam_mirror(m);
            if (U32AT(c, 0x50) & 0x08000000u) m[7].v = lbl_802784F0.v;
            return;
        }
        cam_bone_copy(m, b1);
        if (U32AT(DP(u8, f1), 0x0) & 4) mirror = 1;
        goto basis;
    }
    if (c2 == NULL) goto basis;
    if (flag == 0) {
        cam_bone_rot0(m, DP(u8, m2), b2);
        if (U32AT(DP(u8, f2), 0x0) & 4) cam_mirror(m);
        if (U32AT(c, 0x50) & 0x08000000u) m[7].v = lbl_802784F0.v;
        return;
    }
    cam_bone_copy(m, b2);
    if (U32AT(DP(u8, f2), 0x0) & 4) mirror = 1;
basis:
    if (flag == 0) return;
    cam_basis(m, mirror);
}

/* fnmsub en doble: -(a·c - b) con un redondeo (un NaN conserva el signo) */
static f64 cam_fnmsub(f64 a, f64 c, f64 b) {
    f64 r = PPC_FMSUB(a, c, b);

    return isnan(r) ? r : -r;
}

/* RKO (01/10/26 07:59) — T5.46: spline cúbico natural por las n claves 3D de keys (0xC B cada una), parametrizado por la
 * longitud de cuerda: out[i] = longitud acumulada normalizada a [0, 1] (out[0] = 0; la raíz con frsqrte y tres pasos de
 * Newton en doble) y x (0xC B por clave) = las segundas derivadas en x, y, z con los extremos a 0 (sistema tridiagonal:
 * eliminación hacia delante y sustitución hacia atrás). Los intervalos y pendientes viven en la pila (sp+0x4C y sp+0x10;
 * la diagonal se escribe sobre las pendientes ya usadas): aquí, fr[] con los mismos huecos. Con n ≤ 2 el asm lee huecos
 * de su pila sin escribir (aquí 0) y out[2] aunque no sea una clave, y con n ≤ 1 escribe antes de x. El script
 * (seq22_keys) solo pasa 0 ≤ n ≤ 16; fuera de eso, el marco del asm no basta y el port aborta */
void fn_8002774C(s32 n, void* out, void* keys, void* x) {
    gf32* t = (gf32*)out;
    u32 kp = GADDR(keys);
    u32 km = GADDR(x);
    f32 fr[0x24] = {0};        /* sp+4·j */
    s32 i, k, c;

#define KP(i, c) (((gf32*)DP(u8, kp + (u32)(i) * 0xCu + 4u * (u32)(c)))->v)
#define KM(i, c) (((gf32*)DP(u8, km + (u32)(i) * 0xCu + 4u * (u32)(c)))->v)
#define SL(i)    fr[4 + (i)]     /* sp+0x10: pendiente del tramo i; la diagonal b_k va en SL(k - 1) */
#define HH(i)    fr[0x13 + (i)]  /* sp+0x4C: longitud del tramo i */
    if (n < 0 || n > 16) GUEST_CRASH();
    t[0].v = lbl_802784F0.v;
    for (i = 1; i < n; i++) {
        f32 dy = KP(i, 1) - KP(i - 1, 1);
        f32 dx = KP(i, 0) - KP(i - 1, 0);
        f32 dz = KP(i, 2) - KP(i - 1, 2);
        f32 s = PPC_FMADDS(dz, dz, PPC_FMADDS(dx, dx, dy * dy));

        if (s > lbl_802784F0.v) {
            f64 e = PPC_FRSQRTE(s);
            s32 j;

            for (j = 0; j < 3; j++) {
                e = (lbl_80278660.v * e) * cam_fnmsub(s, e * e, lbl_802786C0.v);
            }
            s = PPC_FRSP((f64)s * e);
        }
        t[i].v = t[i - 1].v + s;
    }
    for (i = 1; i < n; i++) {
        t[i].v = t[i].v / t[n - 1].v;
    }
    for (c = 0; c < 3; c++) {
        KM(0, c) = lbl_802784F0.v;
        KM(n - 1, c) = lbl_802784F0.v;
        for (i = 0; i < n - 1; i++) {
            HH(i) = t[i + 1].v - t[i].v;
            SL(i) = (KP(i + 1, c) - KP(i, c)) / HH(i);
        }
        KM(1, c) = PPC_FNMSUBS(HH(0), KM(0, c), SL(1) - SL(0));
        SL(0) = lbl_80278688.v * (t[2].v - t[0].v);
        for (k = 1; k <= n - 3; k++) {
            f32 q = HH(k) / SL(k - 1);
            f32 qh = q * HH(k);

            KM(k + 1, c) = PPC_FNMSUBS(q, KM(k, c), SL(k + 1) - SL(k));
            SL(k) = PPC_FMSUBS(lbl_80278688.v, t[k + 2].v - t[k].v, qh);
        }
        KM(n - 2, c) = PPC_FNMSUBS(fr[0x11 + n], KM(n - 1, c), KM(n - 2, c)); /* sp+0x44+4n: HH(n - 2) */
        for (k = n - 2; k > 0; k--) {
            KM(k, c) = PPC_FNMSUBS(HH(k), KM(k + 1, c), KM(k, c)) / SL(k - 1);
        }
    }
#undef KP
#undef KM
#undef SL
#undef HH
}

/* RKO (03/10/26 14:59) — T5.51: fn_8002A414 y fn_8001F280 (cada frame en combate). */
extern gu32 lbl_802261C8[4];      /* cabezas de las 4 listas de equipo (ChrNode: +0x0 personaje, +0xC siguiente) */
extern const gf64 lbl_80278528;   /* 0.1 (doble) */
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA); /* sin shim en port/src/os (ver eft_proj.c) */
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
f32 PSVECDistance(const void* a, const void* b);
s32 fn_80042254(gf32* v);         /* chr_phys.c: ángulo horizontal de un vector */
s32 fn_800421C4(gf32* v);         /* chr_phys.c: ángulo vertical de un vector */
#define CAM_COS(a) CAM_SIN((u32)(a) + 0x4000u)

/* RKO (03/10/26 14:59) — T5.51: quita los bits mask de una palabra de flags (kind 0-13: +0x124, +0x128, +0x12C, +0x130,
 * +0x138, +0x140, +0x148, +0x14C, +0x150, +0x154, +0x0, +0x13C, +0x144, +0x134; tabla jumptable_80207620) de cada
 * personaje del equipo team. Con kind > 13 recorre la lista sin tocar nada. */
void fn_8002A414(s32 team, s32 kind, s32 mask) {
    static const u16 off[14] = {0x124, 0x128, 0x12C, 0x130, 0x138, 0x140, 0x148,
                                0x14C, 0x150, 0x154, 0x0,   0x13C, 0x144, 0x134};
    u32 nm = ~(u32)mask;
    u32 n = U32AT(DP(u8, DP(gu32, GADDR(lbl_802261C8) + (u32)team * 4u)->v), 0xC);

    for (; n != 0; n = U32AT(DP(u8, n), 0xC)) {
        if ((u32)kind <= 13) {
            u8* p = DP(u8, U32AT(DP(u8, n), 0x0));

            U32AT(p, off[kind]) = U32AT(p, off[kind]) & nm;
        }
    }
}

/* RKO (03/10/26 14:59) — T5.51: acercar el CObj con el factor k girando alrededor del interés (la variante «orbital»
 * de fn_8001FA8C; cam no se lee):
 * - interés += (tar - interés)·k;
 * - d = dirección actual (ojo - interés de los WObj del CObj) y w = pos - interés nuevo, normalizados (cam_normalize);
 * - ángulos de w y d (fn_80042254 horizontal, fn_800421C4 vertical): cada uno = d + k·(s16)(w - d), con fmadds y
 *   fctiwz;
 * - w = (0, 0, -1) girado en x por el vertical y en y por menos el horizontal, normalizado;
 * - ojo = interés + w·(dist + k·(|pos - interés| - dist)), con dist = |ojo - interés| del CObj (dos veces
 *   PSVECDistance, como el asm); sin pausa, ojo.y < 0,1 (en doble) → 0,1; si ojo == interés, ojo.y += 0,01;
 * - roll y fov como fn_8001FA8C. */
void fn_8001F280(void* cobj, void* pos, void* tar, void* cam, s32 a, s32 b, f32 k) {
    gf32* p = (gf32*)pos;
    gf32* t = (gf32*)tar;
    gf32 d[3];                 /* sp+0x08 */
    gf32 w[3];                 /* sp+0x14 */
    gf32 e[3];                 /* sp+0x20 */
    gf32 in[3];                /* sp+0x2C */
    gf32 rot[12];              /* sp+0x38 */
    gf32 m[12];                /* sp+0x68 */
    u8* eye;
    u8* itr;
    f32 dist, s, r;
    s32 h1, v1, h2, v2, ay, ax, i;

    (void)cam;
    HSD_CObjGetInterest(cobj, (void*)in);
    for (i = 0; i < 3; i++) {
        in[i].v = in[i].v + (t[i].v - in[i].v) * k;
    }
    itr = DP(u8, U32AT(cobj, 0x28));
    eye = DP(u8, U32AT(cobj, 0x24));
    d[0].v = F32AT(eye, 0xC) - F32AT(itr, 0xC);
    d[1].v = F32AT(eye, 0x10) - F32AT(itr, 0x10);
    d[2].v = F32AT(eye, 0x14) - F32AT(itr, 0x14);
    cam_normalize(d);
    HSD_CObjGetEyePosition(cobj, (void*)e);
    dist = PSVECDistance((void*)p, (void*)in);
    for (i = 0; i < 3; i++) {
        w[i].v = p[i].v - in[i].v;
    }
    cam_normalize(w);
    h1 = fn_80042254(w);
    v1 = fn_800421C4(w);
    h2 = fn_80042254(d);
    v2 = fn_800421C4(d);
    ay = PPC_FCTIWZ(PPC_FMADDS((f32)(s16)((u32)h1 - (u32)h2), k, (f32)h2));
    ax = PPC_FCTIWZ(PPC_FMADDS((f32)(s16)((u32)v1 - (u32)v2), k, (f32)v2));
    w[0].v = lbl_802784F0.v;
    w[1].v = lbl_802784F0.v;
    w[2].v = lbl_80278510.v;
    PSMTXIdentity((f32*)m);
    PSMTXRotTrig((f32*)rot, 'x', CAM_SIN(ax), CAM_COS(ax));
    PSMTXConcat((f32*)rot, (f32*)m, (f32*)m);
    PSMTXRotTrig((f32*)rot, 'y', CAM_SIN(0u - (u32)ay), CAM_COS(0u - (u32)ay));
    PSMTXConcat((f32*)rot, (f32*)m, (f32*)m);
    PSMTXMultVec((f32*)m, (void*)w, (void*)w);
    cam_normalize(w);
    dist = dist - PSVECDistance(DP(u8, U32AT(cobj, 0x24)) + 0xC, DP(u8, U32AT(cobj, 0x28)) + 0xC);
    s = PSVECDistance(DP(u8, U32AT(cobj, 0x24)) + 0xC, DP(u8, U32AT(cobj, 0x28)) + 0xC);
    s = PPC_FMADDS(dist, k, s);
    for (i = 0; i < 3; i++) {
        e[i].v = w[i].v * s + in[i].v;
    }
    if (lbl_80222FB0.v == 0 && (f64)e[1].v < lbl_80278528.v) { /* fcmpo + bge: con NaN no se toca */
        e[1].v = lbl_80278504.v;
    }
    if (e[0].v == in[0].v && e[1].v == in[1].v && e[2].v == in[2].v) { /* fcmpu + bne: con NaN no se toca */
        e[1].v = PPC_FRSP((f64)e[1].v + lbl_80278550.v);
    }
    HSD_CObjSetEyePosition(cobj, (void*)e);
    HSD_CObjSetInterest(cobj, (void*)in);
    r = HSD_CObjGetRoll(cobj);
    HSD_CObjSetRoll(cobj, PPC_FMADDS(k, PPC_FMSUBS(lbl_80278558.v, (f32)a, r), r));
    r = HSD_CObjGetFov(cobj);
    HSD_CObjSetFov(cobj, PPC_FMADDS(k, PPC_FMSUBS(lbl_80278538.v, (f32)(b / 2), r), r));
}

/* RKO (03/10/26 15:11) — T5.51: fn_80021D48, cámara de combate normal (cada frame). Constantes de .sdata2. */
extern const gf32 lbl_80278618;   /* 1.55 */
extern const gf64 lbl_802785A8;   /* 5.0 */
extern const gf32 lbl_802785B0;   /* 0.2 */
extern const gf32 lbl_8027861C;   /* 2.5 */
extern const gf64 lbl_80278568;   /* 15.0 */
extern const gf64 lbl_80278620;   /* 105.0 */
extern const gf32 lbl_80278628;   /* 105.0 */
extern const gf64 lbl_802785C8;   /* 35.0 */
extern const gf32 lbl_802785C0;   /* 35.0 */
extern const gf64 lbl_802785D0;   /* 8.0 */
extern const gf32 lbl_8027862C;   /* 0.85 */
extern const gf64 lbl_80278630;   /* 0.3 (de simple) */
extern const gf64 lbl_80278638;   /* 0.75 */
extern const gf32 lbl_80278640;   /* 1.3 */
extern const gf32 lbl_80278644;   /* 0.8 */
extern const gf64 lbl_80278648;   /* 0.35 (de simple) */
extern const gf64 lbl_80278600;   /* 20.0 */
extern const gf32 lbl_802785F8;   /* 20.0 */
extern const gf32 lbl_80278650;   /* 1.85 */
extern const gf64 lbl_80278658;   /* 2.3 */
f32 fn_80024168(void* cam, void* c1, void* c2);   /* lee r4-r5 y devuelve f1 */
s32 fn_8002432C(void* cam, void* c1, void* c2);   /* RKO (03/10/26 18:20) — T5.52: devuelve 0/1 (nadie lo lee) */
void* fn_80062050(void);                          /* stage.c (el asm le pasa r3 = 0, que no lee) */

/* RKO (03/10/26 15:11) — T5.51: rival c2 de c1 para la cámara: si c2 es válido (vivo y sin 0x10) y de otro equipo, o
 * NULL, se queda; si no, el primer personaje de la cámara (+0xA8…+0xD0) vivo, sin 0x01000000 (ni 0x10 si ko10: solo
 * la búsqueda de la rama del agarre lo mira) y de otro equipo que c1 (releído de la cámara, como el asm); si no hay,
 * c2. */
static u8* cam_pick_rival(u8* c, u8* c1, u8* c2, s32 ko10) {
    s32 k;

    if (c2 != NULL) {
        u32 f = U32AT(c2, 0x0);

        if (!(f & 1) || (f & 0x10)) goto search;
    }
    if (c2 == NULL) return c2;
    if (U32AT(c1, 0x970) != U32AT(c2, 0x970)) return c2;
search:
    for (k = 1; k <= 11; k++) {
        u8* p = DP(u8, U32AT(c, 0xA4 + 4 * k));
        u32 f;

        if (p == NULL) continue;
        f = U32AT(p, 0x0);
        if (f & 0x01000000) continue;
        if (!(f & 1)) continue;
        if (ko10 && (f & 0x10)) continue;
        if (U32AT(p, 0x970) == U32AT(c1, 0x970)) continue;
        return DP(u8, U32AT(c, 0xA4 + 4 * k));
    }
    return c2;
}

/* RKO (03/10/26 15:11) — T5.51: si alguna de las dos alturas llega a y (fcmpo + cror: >=, sin NaN), sube a y la que
 * quede por debajo (fcmpo + bge: solo si < y) */
static void cam_clamp_y(gf32* p1, gf32* p2, f32 y) {
    f32 a = p1[1].v;

    if (a >= y || p2[1].v >= y) {
        if (a < y) p1[1].v = y;
        if (p2[1].v < y) p2[1].v = y;
    }
}

/* RKO (03/10/26 15:11) — T5.51: ¿se queda con v? |ref - cur| <= |ref - v| en simple, con frsp en el segundo (fcmpo +
 * cror: con NaN no) */
static s32 cam_farther(f32 ref, f32 cur, f32 v) {
    f32 a = fabsf(ref - cur);
    f32 b = PPC_FRSP(fabs((f64)(f32)(ref - v)));

    return a <= b;
}

/* RKO (03/10/26 15:11) — T5.51: cámara de combate normal: centro (+0xF0) y posición (+0xE4) de la cámara.
 * - Con los dos primeros personajes (fn_80053484) uno agarrando al otro (0x40000000 / 0x100000 de +0x128): entre c1 y
 *   su rival (cam_pick_rival), centro a mitad (fmadds con 0,5), distancia horizontal y altura sobre el suelo
 *   (fn_80024168).
 * - Si no (y con las 4 listas de equipo): caja de todos los personajes válidos (desde el centro del escenario,
 *   fn_80062050 / fn_80062090, los extremos más lejanos en x, y, z; y otra pasada para los opuestos), el más alto (con
 *   fn_800241D4) para la altura, y la distancia horizontal de c1 y su rival.
 * Después elige el eje lateral (+0xD8: el de antes si están cerca, < 5, o con el flag 0x100; si no, arriba × dirección,
 * y cambia el flag 0x40 si gira mucho), lo gira por +0x48 (o ±0x2AAA/±0x5555 con los flags 0x40200/0x20400 y 0x800),
 * y lo escala por la distancia (15 + d, mínimo 35 u 8 + altura; 105 con el flag 0x40000000 de +0x14C de alguno)
 * × +0x30 (y +0x34 con 0x600); ajusta las alturas de +0xE8 y +0xF4 y las suaviza con +0x38/+0x3C.
 * Lo que el asm deja sin inicializar en algunas ramas (f29 con agarre; f26/f28 sin extremos; r30 con las listas vacías)
 * se fija a 0, como el arnés. */
void fn_80021D48(void* cam) {
    u8* c = cam;
    u8* c1;
    u8* c2;
    s32 sw = 0;                /* r31 */
    gf32 tmp[3];               /* sp+0x08 */
    gf32 ax[3];                /* sp+0x14 */
    /* sp+0x20: el vector arriba (0, 1, 0) que lee el producto vectorial; cam_cross_up lo pone él */
    gf32 dv[3];                /* sp+0x2C */
    gf32 ctr[3];               /* sp+0x38 */
    gf32 p2[3];                /* sp+0x44 */
    gf32 p1[3];                /* sp+0x50 */
    gf32 rot[12];              /* sp+0x5C */
    f32 f26 = 0.0f, f27, f28 = 0.0f, f29 = 0.0f, f30, f31, f3, f6;
    u32 fl;
    s32 r5;
    s32 i;

    c1 = fn_80053484(0, 1);
    c2 = fn_80053484(0, 2);
    if (c1 != NULL && c2 != NULL &&
        (((U32AT(c1, 0x128) & 0x40000000) && (U32AT(c2, 0x128) & 0x100000)) ||
         ((U32AT(c2, 0x128) & 0x40000000) && (U32AT(c1, 0x128) & 0x100000)))) {
        c2 = cam_pick_rival(c, c1, c2, 1);
        f26 = fn_80024168(c, c1, c2);
        fn_8002432C(c, c1, c2);
        {
            s32 a = fn_800241D4(c, c1, (void*)p1);
            s32 b = fn_800241D4(c, c2, (void*)p2);

            if (a == 0 && b == 0) return;
        }
        cam_clamp_y(p1, p2, f26);
        for (i = 0; i < 3; i++) {
            ctr[i].v = PPC_FMADDS(lbl_80278520.v, p1[i].v - p2[i].v, p2[i].v);
        }
        F32AT(c, 0xF0) = ctr[0].v;
        F32AT(c, 0xF4) = ctr[1].v;
        F32AT(c, 0xF8) = ctr[2].v;
        dv[0].v = p1[0].v - p2[0].v;
        dv[1].v = lbl_802784F0.v;
        dv[2].v = p1[2].v - p2[2].v;
        f27 = PSVECMag((void*)dv);
        if (p1[1].v > p2[1].v) { /* fcmpo + ble: con NaN, la de p2 */
            f28 = p1[1].v - f26;
        } else {
            f28 = p2[1].v - f26;
        }
        f30 = lbl_80278618.v * PPC_FRSP(fabs((f64)f28));
    } else {
        u32 r23 = 0, r22 = 0, r30 = 0;
        s32 t;
        u32 n;

        if (lbl_802261C8[0].v == 0 || lbl_802261C8[1].v == 0 || lbl_802261C8[2].v == 0 ||
            lbl_802261C8[3].v == 0) {
            return;
        }
        ctr[0].v = F32AT(fn_80062050(), 0xC);
        ctr[1].v = fn_80062090();
        f29 = F32AT(fn_80062050(), 0x2C);
        f31 = ctr[0].v;
        ctr[2].v = f29;
        f30 = ctr[1].v;
        /* extremos: los más lejanos del centro en x y z (todos) y en y (no acompañantes) */
        for (t = 0; t < 4; t++) {
            for (n = U32AT(DP(u8, lbl_802261C8[t].v), 0xC); n != 0; n = U32AT(DP(u8, n), 0xC)) {
                u8* p = DP(u8, U32AT(DP(u8, n), 0x0));
                u32 f = U32AT(p, 0x0);
                u32 m;
                s32 ty;

                if (!(f & 1)) continue;
                m = f & 0x01000000;
                if (m && !(U32AT(p, 0x150) & 0x1000)) continue;
                ty = S32AT(p, 0x1C);
                if (ty == 8) {
                    if (U32AT(p, 0x150) & 0x1000) sw = 0;
                } else {
                    if (U32AT(p, 0x150) & 0x1000) sw = 1;
                }
                if (m && ty == 8) {
                    if (!(f & 0x80000000)) continue;
                    if (U32AT(p, 0x130) & 2) continue;
                }
                if (U32AT(p, 0x134) & 0x200) continue;
                fn_800241D4(c, p, (void*)p1);
                if (cam_farther(ctr[0].v, f31, p1[0].v)) f31 = p1[0].v;
                if (cam_farther(ctr[2].v, f29, p1[2].v)) f29 = p1[2].v;
                p = DP(u8, U32AT(DP(u8, n), 0x0));
                if (U32AT(p, 0x0) & 0x01000000) continue;
                if (cam_farther(ctr[1].v, f30, p1[1].v)) {
                    f30 = p1[1].v;
                    r23 = GADDR(p);
                }
            }
        }
        if (r23 != 0) { /* extremos opuestos: los más lejanos de los anteriores */
            f28 = f31;
            f27 = f30;
            f26 = f29;
            for (t = 0; t < 4; t++) {
                for (n = U32AT(DP(u8, lbl_802261C8[t].v), 0xC); n != 0; n = U32AT(DP(u8, n), 0xC)) {
                    u8* p = DP(u8, U32AT(DP(u8, n), 0x0));
                    u32 f = U32AT(p, 0x0);
                    u32 m;

                    if (!(f & 1)) continue;
                    m = f & 0x01000000;
                    if (m && !(U32AT(p, 0x150) & 0x1000)) continue;
                    if (m && S32AT(p, 0x1C) == 8 && !(f & 0x80000000)) continue;
                    if (U32AT(p, 0x134) & 0x200) continue;
                    fn_800241D4(c, p, (void*)p2);
                    if (cam_farther(f31, f28, p2[0].v)) f28 = p2[0].v;
                    if (cam_farther(f29, f26, p2[2].v)) f26 = p2[2].v;
                    p = DP(u8, U32AT(DP(u8, n), 0x0));
                    if (U32AT(p, 0x0) & 0x01000000) continue;
                    if (cam_farther(f30, f27, p2[1].v)) {
                        f27 = p2[1].v;
                        r22 = GADDR(p);
                    }
                }
            }
        }
        f27 = fn_80024168(c, DP(void, r23), DP(void, r22));
        {
            s32 a = fn_800241D4(c, DP(void, r23), (void*)p1);
            s32 b = fn_800241D4(c, DP(void, r22), (void*)p2);

            if (a == 0 && b == 0) return;
        }
        cam_clamp_y(p1, p2, f27);
        {
            f32 x4 = PPC_FRSP(f31), x2 = PPC_FRSP(f28), z10 = PPC_FRSP(f29), z0 = PPC_FRSP(f26);
            f32 y7 = p2[1].v, y1 = p1[1].v;

            ctr[0].v = PPC_FMADDS(lbl_80278520.v, x2 - x4, x4);
            ctr[1].v = PPC_FMADDS(lbl_80278520.v, y1 - y7, y7);
            ctr[2].v = PPC_FMADDS(lbl_80278520.v, z0 - z10, z10);
        }
        p1[0].v = f28;
        p1[2].v = f26;
        p2[0].v = f31;
        p2[2].v = f29;
        F32AT(c, 0xF0) = ctr[0].v;
        F32AT(c, 0xF4) = ctr[1].v;
        F32AT(c, 0xF8) = ctr[2].v;
        dv[0].v = p1[0].v - p2[0].v;
        dv[1].v = lbl_802784F0.v;
        dv[2].v = p1[2].v - p2[2].v;
        f27 = PSVECMag((void*)dv);
        /* altura: el más alto de los vivos no acompañantes (de entrada, el primero de las listas) */
        f28 = lbl_802784F0.v;
        for (t = 0; t < 4; t++) {
            n = U32AT(DP(u8, lbl_802261C8[t].v), 0xC);
            if (n != 0) {
                r30 = U32AT(DP(u8, n), 0x0);
                break;
            }
        }
        for (t = 0; t < 4; t++) {
            for (n = U32AT(DP(u8, lbl_802261C8[t].v), 0xC); n != 0; n = U32AT(DP(u8, n), 0xC)) {
                u8* p = DP(u8, U32AT(DP(u8, n), 0x0));
                u32 f = U32AT(p, 0x0);

                if (!(f & 1)) continue;
                if (f & 0x01000000) continue;
                fn_800241D4(c, p, (void*)tmp);
                if (f28 <= tmp[1].v) { /* fcmpo + cror: con NaN no */
                    r30 = U32AT(DP(u8, n), 0x0);
                    f28 = tmp[1].v;
                }
            }
        }
        f26 = fn_80024168(c, DP(void, r30), NULL);
        f28 = f28 - f26;
        f30 = lbl_80278618.v * PPC_FRSP(fabs((f64)f28));
        c1 = fn_80053484(0, 1);
        c2 = fn_80053484(0, 2);
        c2 = cam_pick_rival(c, c1, c2, 0);
        fn_8002432C(c, c1, c2);
        {
            s32 a = fn_800241D4(c, c1, (void*)p1);
            s32 b = fn_800241D4(c, c2, (void*)p2);

            if (a == 0 && b == 0) return;
        }
        cam_clamp_y(p1, p2, f26);
        dv[0].v = p1[0].v - p2[0].v;
        dv[1].v = lbl_802784F0.v;
        dv[2].v = p1[2].v - p2[2].v;
        f29 = PSVECMag((void*)dv);
    }
    /* eje lateral */
    if ((f64)f29 < lbl_802785A8.v || (U32AT(c, 0x0) & 0x100)) { /* fcmpo + blt: con NaN, mira el flag */
        for (i = 0; i < 3; i++) dv[i].v = p1[i].v - p2[i].v;
        cam_normalize(dv);
        ax[0].v = F32AT(c, 0xD8);
        ax[1].v = F32AT(c, 0xDC);
        ax[2].v = F32AT(c, 0xE0);
    } else {
        f32 dot;

        for (i = 0; i < 3; i++) dv[i].v = p1[i].v - p2[i].v;
        cam_normalize(dv);
        cam_cross_up(ax, dv);
        cam_normalize(ax);
        dot = PPC_FMADDS(F32AT(c, 0xE0), ax[2].v,
                         PPC_FMADDS(F32AT(c, 0xD8), ax[0].v, F32AT(c, 0xDC) * ax[1].v));
        if (dot < lbl_802785B0.v) U32AT(c, 0x0) = U32AT(c, 0x0) ^ 0x40; /* fcmpo + bge: con NaN no */
    }
    F32AT(c, 0xD8) = ax[0].v;
    F32AT(c, 0xDC) = ax[1].v;
    F32AT(c, 0xE0) = ax[2].v;
    if (U32AT(c, 0x0) & 0x40) {
        for (i = 0; i < 3; i++) ax[i].v = ax[i].v * lbl_80278510.v;
    }
    fl = U32AT(c, 0x0);
    r5 = S32AT(c, 0x48);
    if (fl & 0x40200) r5 = (fl & 0x800) ? 0x5555 : 0x2AAA;
    if (fl & 0x20400) r5 = (fl & 0x800) ? -0x5555 : -0x2AAA;
    if (r5 != 0) {
        PSMTXRotTrig((f32*)rot, 'Y', CAM_SIN(r5), CAM_COS(r5)); /* 0x59: aquí en mayúscula */
        PSMTXMultVec((f32*)rot, (void*)ax, (void*)ax);
    }
    if (lbl_80222FB0.v == 0 && S32AT(c, 0x4C) != 0) {
        S32AT(c, 0x48) = (s32)((u32)S32AT(c, 0x48) + (u32)S32AT(c, 0x4C));
    }
    fl = U32AT(c, 0x0);
    if (fl & 0x10000000) f27 = f27 * lbl_8027861C.v;
    /* distancia: 15 + d con mínimos */
    f3 = PPC_FRSP(lbl_80278568.v + (f64)f27);
    if (c1 != NULL && c2 != NULL &&
        ((U32AT(c1, 0x14C) & 0x40000000) || (U32AT(c2, 0x14C) & 0x40000000))) {
        if ((f64)f3 < lbl_80278620.v) f3 = lbl_80278628.v; /* fcmpo + bge: con NaN no */
    } else {
        f64 h;

        if ((f64)f3 < lbl_802785C8.v) f3 = lbl_802785C0.v;
        h = lbl_802785D0.v + (f64)f30;
        if ((f64)f3 < h) f3 = PPC_FRSP(h);
    }
    f6 = f3;
    f3 = f3 * F32AT(c, 0x30);
    if (fl & 0x600) f3 = f3 * F32AT(c, 0x34);
    for (i = 0; i < 3; i++) ax[i].v = ax[i].v * f3;
    F32AT(c, 0xE4) = ax[0].v + ctr[0].v;
    f28 = f28 * lbl_8027862C.v;
    F32AT(c, 0xE8) = ax[1].v + ctr[1].v;
    F32AT(c, 0xEC) = ax[2].v + ctr[2].v;
    F32AT(c, 0xE8) = F32AT(c, 0xE8) * lbl_8027862C.v;
    if ((f64)f6 > lbl_802785C8.v) { /* fcmpo + ble: con NaN no */
        f32 f2 = PPC_FRSP(lbl_80278630.v * ((f64)f6 - lbl_802785C8.v));

        f2 = f2 * lbl_8027862C.v;
        F32AT(c, 0xE8) = PPC_FRSP(PPC_FMADD(lbl_80278638.v, f2, (f64)F32AT(c, 0xE8)));
        if (sw == 0) {
            F32AT(c, 0xF4) = PPC_FMADDS(lbl_80278640.v, f2, F32AT(c, 0xF4));
        } else {
            F32AT(c, 0xF4) = PPC_FMADDS(lbl_80278644.v, f2, F32AT(c, 0xF4));
        }
    }
    f28 = PPC_FRSP((f64)f28 - lbl_802785E8.v);
    if ((f64)f28 > lbl_802785A8.v) { /* fcmpo + ble: con NaN no */
        f32 f2 = PPC_FRSP(lbl_80278648.v * ((f64)f28 - lbl_802785A8.v));

        if ((f64)f2 > lbl_80278600.v) f2 = lbl_802785F8.v;
        F32AT(c, 0xE8) = F32AT(c, 0xE8) + f2;
        F32AT(c, 0xF4) = PPC_FNMSUBS(lbl_80278650.v, f2, F32AT(c, 0xF4));
    }
    F32AT(c, 0xE8) = PPC_FRSP((f64)PPC_FMADDS(F32AT(c, 0x38), F32AT(c, 0xE8) - f26, f26) - lbl_80278658.v);
    F32AT(c, 0xF4) = PPC_FRSP((f64)PPC_FMADDS(F32AT(c, 0x3C), F32AT(c, 0xF4) - f26, f26) - lbl_80278660.v);
}


/* RKO (03/10/26 15:11) — T5.51: fn_80029CF0 (0x80029CF0, 0x78 B; la llama 0x42/08 de la VM), escrito desde el asm.
 * ¿Hay en la lista del equipo `team` (0-3; negativo = las 4) algún personaje con id `chr` (ChrP +0x1C)? Cada lista
 * empieza en su centinela lbl_802261C8[team] (ChrNode: +0x0 personaje, +0xC siguiente); devuelve 1 en el primero que
 * casa y 0 si no hay ninguno. Como el asm: el índice no se comprueba (team*4 sumado a la tabla en 32 bits), el
 * centinela se lee sin mirar si es NULL y el fin es team + 1 en 32 bits (con 0x7FFFFFFF no entra en el bucle).
 * Usa la declaración `extern gu32 lbl_802261C8[4]` de la sección del port (la de fn_8002A414). */
s32 fn_80029CF0(s32 team, s32 chr) {
    s32 i;
    s32 end;
    u32 slot;
    u8* n;

    if (team < 0) {
        i = 0;
        end = 4;
    } else {
        i = team;
        end = (s32)((u32)team + 1);
    }
    slot = (u32)GA_RAW(lbl_802261C8) + ((u32)i << 2);
    for (; i < end; i++, slot += 4) {
        for (n = DP(u8, U32AT(DP(u8, U32AT(DP(u8, slot), 0)), 0xC)); n != NULL; n = DP(u8, U32AT(n, 0xC))) {
            if (S32AT(DP(u8, U32AT(n, 0x0)), 0x1C) == chr) {
                return 1;
            }
        }
    }
    return 0;
}

/* RKO (03/10/26 18:23) — T5.52: callees del grupo 0x42/02-07 de la VM (seq5.c), escritos desde el asm. Recorren las
 * listas de equipo lbl_802261C8[team] (centinela; +0xC primer ChrNode: +0x0 personaje, +0xC siguiente) y miran o tocan
 * una palabra de flags del personaje según kind (0-13, misma tabla que fn_8002A414: jumptable_80207540/78/B0/E8/
 * 20207658/90; con kind > 13 recorren la lista sin leer ni tocar nada).
 * - team < 0 = los 4 equipos; si no, solo ese (el fin es team + 1 en 32 bits y la comparación con signo, como
 *   fn_80029CF0). fn_8002A574 y fn_8002A6D0 no miran el signo: índice team·4 sin comprobar.
 * - fn_8002A574 y fn_8002A6D0 son void: el asm deja en r3 un puntero sin sentido y ningún llamador lo lee (seq5.c los
 *   declara s32 pero ignora el resultado; code_8004cfac.c ya los declara void). */
static const u16 cam_team_off[14] = {0x124, 0x128, 0x12C, 0x130, 0x138, 0x140, 0x148,
                                     0x14C, 0x150, 0x154, 0x0,   0x13C, 0x144, 0x134};

/* primer ChrNode de la lista del centinela que hay en la dirección slot */
#define CAM_TEAM_FIRST(slot) U32AT(DP(u8, U32AT(DP(u8, (slot)), 0x0)), 0xC)
#define CAM_NODE_CHR(n)      DP(u8, U32AT(DP(u8, (n)), 0x0))
#define CAM_NODE_NEXT(n)     U32AT(DP(u8, (n)), 0xC)

/* RKO (03/10/26 18:23) — T5.52: suma de (flags[kind] & mask) de todos los personajes de las listas (sin mirar si están
 * vivos); 0x42/02 */
s32 fn_8002A280(s32 team, s32 kind, u32 mask) {
    s32 i, end;
    u32 slot, n, sum = 0;

    if (team < 0) {
        i = 0;
        end = 4;
    } else {
        i = team;
        end = (s32)((u32)team + 1);
    }
    slot = (u32)GA_RAW(lbl_802261C8) + ((u32)i << 2);
    for (; i < end; i++, slot += 4) {
        for (n = CAM_TEAM_FIRST(slot); n != 0; n = CAM_NODE_NEXT(n)) {
            if ((u32)kind <= 13) {
                sum += U32AT(CAM_NODE_CHR(n), cam_team_off[kind]) & mask;
            }
        }
    }
    return (s32)sum;
}

/* RKO (03/10/26 18:23) — T5.52: ¿todos los personajes vivos (bit 0 de +0x0) tienen algún bit de mask en flags[kind]?
 * (1 también sin ninguno; con kind > 13, solo si no hay ninguno vivo); 0x42/03 */
s32 fn_80029F34(s32 team, s32 kind, u32 mask) {
    s32 i, end, hit = 0, tot = 0;
    u32 slot, n;

    if (team < 0) {
        i = 0;
        end = 4;
    } else {
        i = team;
        end = (s32)((u32)team + 1);
    }
    slot = (u32)GA_RAW(lbl_802261C8) + ((u32)i << 2);
    for (; i < end; i++, slot += 4) {
        for (n = CAM_TEAM_FIRST(slot); n != 0; n = CAM_NODE_NEXT(n)) {
            u8* p = CAM_NODE_CHR(n);

            if (!(U32AT(p, 0x0) & 1)) continue;
            if ((u32)kind <= 13 && (U32AT(p, cam_team_off[kind]) & mask)) hit++;
            tot++;
        }
    }
    return hit == tot;
}

/* RKO (03/10/26 18:23) — T5.52: lo mismo que fn_80029F34, pero solo con los vivos que tienen +0x868 == 0; 0x42/06 */
s32 fn_80029D68(s32 team, s32 kind, u32 mask) {
    s32 i, end, hit = 0, tot = 0;
    u32 slot, n;

    if (team < 0) {
        i = 0;
        end = 4;
    } else {
        i = team;
        end = (s32)((u32)team + 1);
    }
    slot = (u32)GA_RAW(lbl_802261C8) + ((u32)i << 2);
    for (; i < end; i++, slot += 4) {
        for (n = CAM_TEAM_FIRST(slot); n != 0; n = CAM_NODE_NEXT(n)) {
            u8* p = CAM_NODE_CHR(n);

            if (!(U32AT(p, 0x0) & 1)) continue;
            if (S32AT(p, 0x868) != 0) continue;
            if ((u32)kind <= 13 && (U32AT(p, cam_team_off[kind]) & mask)) hit++;
            tot++;
        }
    }
    return hit == tot;
}

/* RKO (03/10/26 18:23) — T5.52: flags[kind] |= mask en cada personaje de la lista del equipo team; 0x42/05 y
 * code_8004cfac.c */
void fn_8002A574(s32 team, s32 kind, u32 mask) {
    u32 n = U32AT(DP(u8, DP(gu32, (u32)GA_RAW(lbl_802261C8) + ((u32)team << 2))->v), 0xC);

    for (; n != 0; n = CAM_NODE_NEXT(n)) {
        if ((u32)kind <= 13) {
            u8* p = CAM_NODE_CHR(n);

            U32AT(p, cam_team_off[kind]) = U32AT(p, cam_team_off[kind]) | mask;
        }
    }
}

/* RKO (03/10/26 18:23) — T5.52: flags[kind] = mask en cada personaje de la lista del equipo team; 0x42/04 */
void fn_8002A6D0(s32 team, s32 kind, u32 mask) {
    u32 n = U32AT(DP(u8, DP(gu32, (u32)GA_RAW(lbl_802261C8) + ((u32)team << 2))->v), 0xC);

    for (; n != 0; n = CAM_NODE_NEXT(n)) {
        if ((u32)kind <= 13) {
            U32AT(CAM_NODE_CHR(n), cam_team_off[kind]) = mask;
        }
    }
}

/* RKO (03/10/26 18:23) — T5.52: 1 si en el equipo team (negativo: los 4) no queda nadie «en pie»: cuenta los vivos con
 * (+0x260 != -1 y sin el flag 0x10) o con +0x128 & 0x100000, salvo los que tienen +0x12C & 0x10000000 o +0x150 & 0x8000;
 * en cuanto una lista deja la cuenta distinta de 0, devuelve 0; 0x42/07 */
s32 fn_80029C2C(s32 team) {
    s32 i, end, cnt = 0;
    u32 slot, n;

    if (team < 0) {
        i = 0;
        end = 4;
    } else {
        i = team;
        end = (s32)((u32)team + 1);
    }
    slot = (u32)GA_RAW(lbl_802261C8) + ((u32)i << 2);
    for (; i < end; i++, slot += 4) {
        for (n = CAM_TEAM_FIRST(slot); n != 0; n = CAM_NODE_NEXT(n)) {
            u8* p = CAM_NODE_CHR(n);
            u32 f = U32AT(p, 0x0);

            if (!(f & 1)) continue;
            if ((S32AT(p, 0x260) == -1 || (f & 0x10)) && !(U32AT(p, 0x128) & 0x00100000u)) continue;
            cnt++;
            if ((U32AT(p, 0x12C) & 0x10000000u) || (U32AT(p, 0x150) & 0x8000u)) cnt--;
        }
        if (cnt != 0) return 0;
    }
    return 1;
}

/* RKO (03/10/26 18:23) — T5.52: altura del suelo para la cámara: la del escenario (fn_80062090) o la de c1/c2 (+0x174)
 * si es mayor (fcmpo + bge: con NaN no se cambia). cam no se lee */
f32 fn_80024168(void* cam, void* c1, void* c2) {
    f32 y = fn_80062090();

    (void)cam;
    if (c1 != NULL && y < F32AT(c1, 0x174)) y = F32AT(c1, 0x174);
    if (c2 != NULL && y < F32AT(c2, 0x174)) y = F32AT(c2, 0x174);
    return y;
}

/* RKO (03/10/26 18:23) — T5.52: balanceo de la cámara durante un agarre entre c1 y c2 (0 si falta alguno). Fuera de los
 * modos de 2 (escena 0x12 o GameCfg+0x8 & 0x8000000C), con más de 2 personajes (fn_8002B6D8) no hace nada. Quita los
 * flags 0x60000 y pone 0x10 si alguno tiene +0x128 & 0x04000000. Si uno agarra al otro (0x40000000 / 0x100000 de +0x128),
 * sin 0x600, con +0x38 == 1 (fcmpu: con NaN no), +0x48 == 0 y sin 0x100: flags |= 0x110, +0x38 = 0.8/1.25 (si alguno
 * tiene +0x12C & 0x40000) o 0.5/2 al azar, y +0x48 = ±0x1555 o ±0x2AAA (HSD_Rand, bit 0x100). Si no hay agarre y estaba
 * el 0x100: lo quita, fn_80020444(cam, 0), +0x38 = 1 y +0x48 = 0. Devuelve 1 */
u32 HSD_Rand(void);              /* baselib/random.c */
extern const gf32 lbl_80278684;   /* 1.25 */
s32 fn_8002432C(void* cam, void* c1, void* c2) {
    u8* c = cam;
    u32 a, f;

    if (c1 == NULL) return 0;
    if (c2 == NULL) return 0;
    if (S32AT(lbl_802261D8, 0x14) != 0x12 && !(U32AT(lbl_802261D8, 0x8) & 0x8000000Cu)) {
        if (fn_8002B6D8() > 2) return 1;
    }
    U32AT(c, 0x0) &= ~0x00060000u;
    if (U32AT(c1, 0x128) & 0x04000000u) U32AT(c, 0x0) |= 0x10;
    if (U32AT(c2, 0x128) & 0x04000000u) U32AT(c, 0x0) |= 0x10;
    a = U32AT(c1, 0x128);
    if (((a & 0x40000000u) && (U32AT(c2, 0x128) & 0x00100000u)) ||
        ((U32AT(c2, 0x128) & 0x40000000u) && (a & 0x00100000u))) {
        f = U32AT(c, 0x0);
        if (f & 0x600) return 1;
        if (!(lbl_80278514.v == F32AT(c, 0x38))) return 1;
        if (S32AT(c, 0x48) != 0) return 1;
        if (f & 0x100) return 1;
        U32AT(c, 0x0) = f | 0x110;
        if ((U32AT(c1, 0x12C) & 0x00040000u) || (U32AT(c2, 0x12C) & 0x00040000u)) {
            F32AT(c, 0x38) = (HSD_Rand() & 0x100) ? lbl_80278644.v : lbl_80278684.v;
        } else {
            F32AT(c, 0x38) = (HSD_Rand() & 0x100) ? lbl_80278520.v : lbl_80278688.v;
        }
        S32AT(c, 0x48) = 0x1555;
        if (HSD_Rand() & 0x100) S32AT(c, 0x48) = (s32)((u32)S32AT(c, 0x48) << 1);
        if (HSD_Rand() & 0x100) S32AT(c, 0x48) = (s32)(0u - (u32)S32AT(c, 0x48));
        return 1;
    }
    f = U32AT(c, 0x0);
    if (f & 0x100) {
        U32AT(c, 0x0) = f & ~0x100u;
        fn_80020444(c, 0);
        F32AT(c, 0x38) = lbl_80278514.v;
        S32AT(c, 0x48) = 0;
    }
    return 1;
}

/* RKO (03/10/26 18:42) — T5.52: fn_80020834 (cámara de combate con más de 2 personajes, cada frame) y sus auxiliares
 * de esta TU, fn_80021C8C y fn_80023F88, escritos desde el asm. Constantes de .sdata2: */
extern const gf32 lbl_8027867C;   /* 99999.0 */
extern const gf64 lbl_80278590;   /* 1.55 */
extern const gf64 lbl_80278598;   /* 60.0 */
extern const gf32 lbl_802785A0;   /* 60.0 */
extern const gf32 lbl_802785B4;   /* 5.0 */
extern const gf64 lbl_802785B8;   /* 9.0 */
extern const gf32 lbl_802785D8;   /* 1.01 */
extern const gf64 lbl_802785E0;   /* 0.3 */
extern const gf64 lbl_802785F0;   /* 0.35 */
extern const gf64 lbl_80278608;   /* 0.85 */
extern const gf64 lbl_80278610;   /* 1.6 */
void movement_set_chr(void* m, void* v);   /* model_pos.c: posición del JObj raíz del modelo */

/* RKO (03/10/26 18:42) — T5.52: dst = src normalizado (fdivs 1/|src| y tres fmuls); con |src| == 0 (fcmpu: con NaN no)
 * suma 0.00001 a la x de src y vuelve a medir sin comprobar. Como cam_normalize, pero con origen y destino */
void fn_80021C8C(void* dst, void* src) {
    gf32* d = (gf32*)dst;
    gf32* s = (gf32*)src;
    f32 m = PSVECMag(src);
    f32 k;

    if (lbl_802784F0.v == m) {
        s[0].v = s[0].v + lbl_8027851C.v;
        m = PSVECMag(src);
    }
    k = lbl_80278514.v / m;
    d[0].v = s[0].v * k;
    d[1].v = s[1].v * k;
    d[2].v = s[2].v * k;
}

/* RKO (03/10/26 18:42) — T5.52: distancia horizontal entre los dos personajes más cercanos de equipos distintos (vivos,
 * sin el flag 0x10; el primero tampoco con 0x01000000, el segundo sí puede llevarlo): busca el mínimo de PSVECDistance
 * entre las posiciones de sus modelos (movement_set_chr en a y b; fcmpo + cror: se queda con el último empate), deja en
 * a y b las de la pareja con la y a 0 y devuelve |a - b| (PSVECMag). Sin pareja, 0 (a y b como las dejó la búsqueda).
 * Las tres llamadas iniciales al escenario (fn_80062050, fn_80062090, fn_80062050) no se usan; se hacen como el asm. cam
 * no se lee. Los modelos van tal cual a movement_set_chr (GP_RAW: el asm no los mira) */
f32 fn_80023F88(void* cam, void* a, void* b) {
    gf32* va = (gf32*)a;
    gf32* vb = (gf32*)b;
    gf32 d[3];                 /* sp+0x08 */
    f32 best = lbl_8027867C.v;
    u32 c1 = 0, c2 = 0;        /* r29, r28 */
    s32 t, t2;
    u32 n1, n2;

    (void)cam;
    fn_80062050();
    fn_80062090();
    fn_80062050();
    for (t = 0; t < 4; t++) {
        for (n1 = U32AT(DP(u8, lbl_802261C8[t].v), 0xC); n1 != 0; n1 = CAM_NODE_NEXT(n1)) {
            u32 f = U32AT(CAM_NODE_CHR(n1), 0x0);

            if (!(f & 1) || (f & 0x10) || (f & 0x01000000)) continue;
            for (t2 = t; t2 < 4; t2++) {
                if (t2 == t) continue;
                for (n2 = U32AT(DP(u8, lbl_802261C8[t2].v), 0xC); n2 != 0; n2 = CAM_NODE_NEXT(n2)) {
                    u8* p1;
                    f32 dd;

                    f = U32AT(CAM_NODE_CHR(n2), 0x0);
                    if (!(f & 1) || (f & 0x10)) continue;
                    p1 = CAM_NODE_CHR(n1);
                    if (U32AT(p1, 0x0) & 0x01000000) continue;
                    movement_set_chr(GP_RAW(void, U32AT(p1, 0x110)), a);
                    movement_set_chr(GP_RAW(void, U32AT(CAM_NODE_CHR(n2), 0x110)), b);
                    dd = PSVECDistance(a, b);
                    if (best >= dd) {
                        best = dd;
                        c1 = U32AT(DP(u8, n1), 0x0);
                        c2 = U32AT(DP(u8, n2), 0x0);
                    }
                }
            }
        }
    }
    if (c1 == 0 || c2 == 0) return lbl_802784F0.v;
    movement_set_chr(GP_RAW(void, U32AT(DP(u8, c1), 0x110)), a);
    movement_set_chr(GP_RAW(void, U32AT(DP(u8, c2), 0x110)), b);
    vb[1].v = lbl_802784F0.v;
    va[1].v = lbl_802784F0.v;
    d[0].v = va[0].v - vb[0].v;
    d[1].v = lbl_802784F0.v;
    d[2].v = va[2].v - vb[2].v;
    return PSVECMag((void*)d);
}

/* ¿cuenta el personaje p para los extremos de fn_80020834? vivo, sin 0x10; con 0x01000000 (acompañante) solo con +0x150
 * & 0x1000, y si además es de tipo 8 (+0x1C), con 0x80000000; sin +0x134 & 0x200 */
static s32 cam_ext_ok(u8* p) {
    u32 f = U32AT(p, 0x0);
    u32 m;

    if (!(f & 1)) return 0;
    if (f & 0x10) return 0;
    m = f & 0x01000000;
    if (m && !(U32AT(p, 0x150) & 0x1000)) return 0;
    if (m && S32AT(p, 0x1C) == 8 && !(f & 0x80000000)) return 0;
    if (U32AT(p, 0x134) & 0x200) return 0;
    return 1;
}

/* ax·cam(+0xD8) < 0.2 (fcmpo + bge: con NaN no) → alterna el flag 0x40 de la cámara */
static void cam_side_flip(u8* c, const gf32* ax) {
    f32 dot = PPC_FMADDS(F32AT(c, 0xE0), ax[2].v, PPC_FMADDS(F32AT(c, 0xD8), ax[0].v, F32AT(c, 0xDC) * ax[1].v));

    if (dot < lbl_802785B0.v) U32AT(c, 0x0) = U32AT(c, 0x0) ^ 0x40;
}

/* RKO (03/10/26 18:42) — T5.52: cámara de combate con más de 2 personajes (fn_8001FC74, modos 3/5). Como la rama sin
 * agarre de fn_80021D48:
 * - extremos en x, z e y (los más lejanos del centro del escenario, y otra pasada para los opuestos; cam_ext_ok) y el
 *   más alto de los vivos (con fn_800241D4) para la altura sobre el suelo (fn_80024168);
 * - centro (+0xF0) = punto medio de los extremos. El asm calcula antes otro centro ponderado por los flags 0x200/
 *   0x20000/0x400/0x40000 (0.7/0.95/0.3/0.05) en su pila, pero lo pisa sin leerlo: aquí no se calcula.
 * Después, el eje lateral (+0xD8):
 * - modos de 2 (escena 1 o 0x12, o GameCfg+0x8 & 0x8000000C): entre el personaje 1 y su pareja (+0x954 con +0x128 &
 *   0x40000000, +0x958 con 0x100000, si no +0x40; balanceo con fn_8002432C), y con GameCfg+0x8 & 4 el centro pasa a su
 *   punto medio (si están a más de 60, el 2.º se acerca a 60 del 1.º); en la escena 1 el eje es (0, 0, 1); si no, como
 *   fn_80021D48 (el de antes si están cerca, < 5, o con el flag 0x100; si no, arriba × dirección y cambio del flag 0x40);
 * - si no: dirección horizontal de cada personaje vivo hacia su rival (+0x40; movement_set_chr), y si hay pareja de
 *   equipos distintos a 9 o más (fn_80023F88) y los extremos a 5 o más, sin el flag 0x100: con un solo personaje, arriba ×
 *   su dirección; con varios, la que más se parece al eje de antes fija el sentido de las demás y el eje es la media de
 *   sus perpendiculares (arriba × dirección), normalizada. Si no, el de antes.
 * Y como fn_80021D48: giro por +0x48 (o ±0x2AAA/±0x5555 con los flags 0x40200/0x20400 y 0x800), distancia 15 + d
 * (mínimos 35 y 8 + 1.55·altura) × +0x30 × 1.01 (y +0x34 con 0x600), alturas de +0xE8/+0xF4 suavizadas con +0x38/+0x3C, y
 * el flag 0x00800000 si hay más de 2 personajes (fn_8002B58C).
 * Lo que el asm deja sin inicializar y no llega a usar (f26-f28 sin segunda pasada, r23 con las listas vacías) vale 0.
 * El asm guarda en su pila hasta 12 claves de pareja ((1 << +0x4) | (1 << rival+0x4), sp+0xD4) y las direcciones
 * (sp+0x104), y la búsqueda de la clave no se usa: con 12 o más personajes las claves pisan las direcciones, como aquí;
 * con más de 13 el asm pisaría sus registros guardados y el port aborta. */
void fn_80020834(void* cam) {
    u8* c = cam;
    gf32 p1[3];                /* sp+0x98 */
    gf32 p2[3];                /* sp+0x8C */
    gf32 ctr[3];               /* sp+0x80 */
    gf32 dv[3];                /* sp+0x74 */
    gf32 ax[3];                /* sp+0x5C */
    gf32 tmp[3];               /* sp+0x44 */
    gf32 rot[12];              /* sp+0xA4 */
    f32 f31, f30, f29, f28 = 0.0f, f27 = 0.0f, f26 = 0.0f, f25, f24, f23, f3, f6, mag;
    u32 r27 = 0, r28 = 0, r23 = 0;
    u32 fl, n;
    s32 r5, t, g;

    if (lbl_802261C8[0].v == 0 || lbl_802261C8[1].v == 0 || lbl_802261C8[2].v == 0 ||
        lbl_802261C8[3].v == 0) {
        return;
    }
    ctr[0].v = F32AT(fn_80062050(), 0xC);
    ctr[1].v = fn_80062090();
    f29 = F32AT(fn_80062050(), 0x2C);
    f31 = ctr[0].v;
    ctr[2].v = f29;
    f30 = ctr[1].v;
    /* extremos: los más lejanos del centro (x, z, y) */
    for (t = 0; t < 4; t++) {
        for (n = U32AT(DP(u8, lbl_802261C8[t].v), 0xC); n != 0; n = CAM_NODE_NEXT(n)) {
            u8* p = CAM_NODE_CHR(n);

            if (!cam_ext_ok(p)) continue;
            fn_800241D4(c, p, (void*)p1);
            if (cam_farther(ctr[0].v, f31, p1[0].v)) f31 = p1[0].v;
            if (cam_farther(ctr[2].v, f29, p1[2].v)) f29 = p1[2].v;
            if (cam_farther(ctr[1].v, f30, p1[1].v)) {
                f30 = p1[1].v;
                r27 = U32AT(DP(u8, n), 0x0);
            }
        }
    }
    if (r27 != 0) { /* extremos opuestos: los más lejanos de los anteriores */
        f28 = f31;
        f27 = f30;
        f26 = f29;
        for (t = 0; t < 4; t++) {
            for (n = U32AT(DP(u8, lbl_802261C8[t].v), 0xC); n != 0; n = CAM_NODE_NEXT(n)) {
                u8* p = CAM_NODE_CHR(n);

                if (!cam_ext_ok(p)) continue;
                fn_800241D4(c, p, (void*)p2);
                if (cam_farther(f31, f28, p2[0].v)) f28 = p2[0].v;
                if (cam_farther(f29, f26, p2[2].v)) f26 = p2[2].v;
                if (cam_farther(f30, f27, p2[1].v)) {
                    f27 = p2[1].v;
                    r28 = U32AT(DP(u8, n), 0x0);
                }
            }
        }
    }
    f23 = fn_80024168(c, GP_RAW(void, r27), GP_RAW(void, r28));
    {
        s32 a = fn_800241D4(c, GP_RAW(void, r27), (void*)p1);
        s32 b = fn_800241D4(c, GP_RAW(void, r28), (void*)p2);

        if (a == 0 && b == 0) return;
    }
    cam_clamp_y(p1, p2, f23);
    p1[0].v = f28;
    p1[2].v = f26;
    p2[0].v = f31;
    p2[2].v = f29;
    for (t = 0; t < 3; t++) {
        ctr[t].v = PPC_FMADDS(lbl_80278520.v, p1[t].v - p2[t].v, p2[t].v);
    }
    F32AT(c, 0xF0) = ctr[0].v;
    F32AT(c, 0xF4) = ctr[1].v;
    F32AT(c, 0xF8) = ctr[2].v;
    /* sp+0x68: el vector arriba (0, 1, 0) de los productos vectoriales; cam_cross_up lo pone él */
    dv[0].v = p1[0].v - p2[0].v;
    dv[1].v = lbl_802784F0.v;
    dv[2].v = p1[2].v - p2[2].v;
    f31 = PSVECMag((void*)dv);
    f23 = lbl_802784F0.v;
    f25 = f31;
    /* altura: el más alto de los vivos (de entrada, el primero de las listas) */
    for (t = 0; t < 4; t++) {
        n = U32AT(DP(u8, lbl_802261C8[t].v), 0xC);
        if (n != 0) {
            r23 = U32AT(DP(u8, n), 0x0);
            break;
        }
    }
    for (t = 0; t < 4; t++) {
        for (n = U32AT(DP(u8, lbl_802261C8[t].v), 0xC); n != 0; n = CAM_NODE_NEXT(n)) {
            u8* p = CAM_NODE_CHR(n);
            u32 f = U32AT(p, 0x0);

            if (!(f & 1)) continue;
            if (f & 0x10) continue;
            if ((f & 0x01000000) && !(U32AT(p, 0x150) & 0x1000)) continue;
            fn_800241D4(c, p, (void*)tmp);
            if (f23 <= tmp[1].v) { /* fcmpo + cror: con NaN no */
                r23 = U32AT(DP(u8, n), 0x0);
                f23 = tmp[1].v;
            }
        }
    }
    f30 = fn_80024168(c, GP_RAW(void, r23), NULL);
    /* (el asm sube f23 a f30 solo si f23 >= f30 y f23 < f30: nunca) */
    f29 = f23 - f30;
    f24 = PPC_FRSP(lbl_80278590.v * (f64)fabsf(f29));
    g = S32AT(lbl_802261D8, 0x14);
    if (g == 1 || g == 0x12 || (U32AT(lbl_802261D8, 0x8) & 0x8000000Cu)) {
        u8* c1 = fn_80053484(0, 1);
        u32 h = U32AT(c1, 0x128);
        u32 c2;

        if ((h & 0x40000000) && (c2 = U32AT(c1, 0x954)) != 0) {
        } else if ((h & 0x00100000) && (c2 = U32AT(c1, 0x958)) != 0) {
        } else {
            c2 = U32AT(c1, 0x40);
        }
        fn_8002432C(c, c1, GP_RAW(void, c2));
        {
            s32 a = fn_800241D4(c, c1, (void*)p1);
            s32 b = fn_800241D4(c, GP_RAW(void, c2), (void*)p2);

            if (a == 0 && b == 0) return;
        }
        cam_clamp_y(p1, p2, f30);
        dv[0].v = p1[0].v - p2[0].v;
        dv[1].v = lbl_802784F0.v;
        dv[2].v = p1[2].v - p2[2].v;
        mag = PSVECMag((void*)dv);
        if (U32AT(lbl_802261D8, 0x8) & 0x4) {
            for (t = 0; t < 3; t++) {
                ctr[t].v = PPC_FMADDS(lbl_80278520.v, p1[t].v - p2[t].v, p2[t].v);
            }
            F32AT(c, 0xF0) = ctr[0].v;
            F32AT(c, 0xF4) = ctr[1].v;
            F32AT(c, 0xF8) = ctr[2].v;
            if ((f64)f31 > lbl_80278598.v) { /* fcmpo + ble: con NaN no */
                if ((f64)mag > lbl_80278598.v) { /* el 2.º, a 60 del 1.º en la misma dirección */
                    dv[0].v = p2[0].v - p1[0].v;
                    dv[1].v = p2[1].v - p1[1].v;
                    dv[2].v = p2[2].v - p1[2].v;
                    fn_80021C8C((void*)dv, (void*)dv);
                    p2[0].v = p1[0].v + dv[0].v * lbl_802785A0.v;
                    p2[2].v = p1[2].v + dv[2].v * lbl_802785A0.v;
                    dv[0].v = p1[0].v - p2[0].v;
                    dv[1].v = lbl_802784F0.v;
                    dv[2].v = p1[2].v - p2[2].v;
                    mag = PSVECMag((void*)dv);
                    for (t = 0; t < 3; t++) {
                        ctr[t].v = PPC_FMADDS(lbl_80278520.v, p1[t].v - p2[t].v, p2[t].v);
                    }
                    F32AT(c, 0xF0) = ctr[0].v;
                    F32AT(c, 0xF4) = ctr[1].v;
                    F32AT(c, 0xF8) = ctr[2].v;
                }
                f25 = lbl_802785A0.v;
            }
        }
        if (S32AT(lbl_802261D8, 0x14) == 1) {
            ax[0].v = lbl_802784F0.v;
            ax[1].v = lbl_802784F0.v;
            ax[2].v = lbl_80278514.v;
        } else if ((f64)mag < lbl_802785A8.v || (U32AT(c, 0x0) & 0x100)) { /* fcmpo + blt: con NaN, mira el flag */
            for (t = 0; t < 3; t++) dv[t].v = p1[t].v - p2[t].v;
            fn_80021C8C((void*)dv, (void*)dv);
            ax[0].v = F32AT(c, 0xD8);
            ax[1].v = F32AT(c, 0xDC);
            ax[2].v = F32AT(c, 0xE0);
        } else {
            for (t = 0; t < 3; t++) dv[t].v = p1[t].v - p2[t].v;
            fn_80021C8C((void*)dv, (void*)dv);
            cam_cross_up(ax, dv);
            fn_80021C8C((void*)ax, (void*)ax);
            cam_side_flip(c, ax);
        }
    } else {
        /* sp+0xD4…sp+0x1A4 del asm: 12 claves de pareja y, desde sp+0x104, las direcciones (3 floats cada una) */
        gf32 fr[0x34];
        gf32 a[3];             /* sp+0x20 */
        gf32 b[3];             /* sp+0x14 */
        gf32 fa[3];            /* sp+0x38 */
        gf32 fb[3];            /* sp+0x2C */
        s32 cnt = 0, k;
#define CAM_DIR(i) (&fr[12 + 3 * (i)])

        for (k = 0; k < 0x34; k++) fr[k].v = lbl_802784F0.v;
        dv[0].v = lbl_802784F0.v;
        dv[1].v = lbl_802784F0.v;
        dv[2].v = lbl_802784F0.v;
        for (t = 0; t < 4; t++) {
            for (n = U32AT(DP(u8, lbl_802261C8[t].v), 0xC); n != 0; n = CAM_NODE_NEXT(n)) {
                u8* p = CAM_NODE_CHR(n);
                u32 f = U32AT(p, 0x0);
                u32 key;
                gf32* d;

                if (!(f & 1)) continue;
                /* la búsqueda de la clave entre las 12 de la pila (resultado sin usar) lee ya +0x40 → +0x4 */
                key = PPC_SLW(1, U32AT(p, 0x4)) | PPC_SLW(1, U32AT(DP(u8, U32AT(p, 0x40)), 0x4));
                if (f & 0x10) continue;
                if (f & 0x01000000) continue;
                if (cnt > 12) GUEST_CRASH();
                ((gu32*)fr)[cnt].v = key;
                movement_set_chr(GP_RAW(void, U32AT(CAM_NODE_CHR(n), 0x110)), (void*)a);
                movement_set_chr(GP_RAW(void, U32AT(DP(u8, U32AT(CAM_NODE_CHR(n), 0x40)), 0x110)), (void*)b);
                d = CAM_DIR(cnt);
                d[0].v = a[0].v - b[0].v;
                d[1].v = lbl_802784F0.v - lbl_802784F0.v;
                b[1].v = lbl_802784F0.v;
                a[1].v = lbl_802784F0.v;
                d[2].v = a[2].v - b[2].v;
                fn_80021C8C((void*)d, (void*)d);
                cnt++;
            }
        }
        if (f31 < lbl_802785B4.v || fn_80023F88(c, (void*)fa, (void*)fb) < lbl_802785B8.v ||
            (U32AT(c, 0x0) & 0x100)) { /* fcmpo + blt: con NaN sigue */
            ax[0].v = F32AT(c, 0xD8);
            ax[1].v = F32AT(c, 0xDC);
            ax[2].v = F32AT(c, 0xE0);
        } else if (cnt == 1) {
            dv[0].v = CAM_DIR(0)[0].v;
            dv[1].v = CAM_DIR(0)[1].v;
            dv[2].v = CAM_DIR(0)[2].v;
            fn_80021C8C((void*)dv, (void*)dv);
            cam_cross_up(ax, dv);
            fn_80021C8C((void*)ax, (void*)ax);
            cam_side_flip(c, ax);
        } else {
            u8* co = fn_8001D71C(0);
            u8* itr = DP(u8, U32AT(co, 0x28));
            u8* eye = DP(u8, U32AT(co, 0x24));
            gf32 pv[3];        /* sp+0x08: eje de antes (antes, la dirección del CObj, que se pisa) */
            gf32 s[3];         /* sp+0x14 */
            gf32* ref = p1;    /* sp+0x98 */
            f32 best, sum;
            s32 bi = 0;

            pv[0].v = F32AT(eye, 0xC) - F32AT(itr, 0xC);
            pv[1].v = F32AT(eye, 0x10) - F32AT(itr, 0x10);
            pv[2].v = F32AT(eye, 0x14) - F32AT(itr, 0x14);
            fn_80021C8C((void*)pv, (void*)pv);
            best = lbl_80278510.v;
            pv[0].v = F32AT(c, 0xD8);
            pv[1].v = F32AT(c, 0xDC);
            pv[2].v = F32AT(c, 0xE0);
            dv[0].v = lbl_802784F0.v;
            dv[1].v = lbl_802784F0.v;
            dv[2].v = lbl_802784F0.v;
            /* la dirección cuya perpendicular (con el sentido que más se acerca) se parece más al eje de antes */
            for (k = 0; k < cnt; k++) {
                f32 dot;

                cam_cross_up(s, CAM_DIR(k));
                fn_80021C8C((void*)s, (void*)s);
                dot = PPC_FMADDS(pv[2].v, s[2].v, PPC_FMADDS(pv[0].v, s[0].v, pv[1].v * s[1].v));
                if (dot < lbl_802785B0.v) { /* fcmpo + bge: con NaN no */
                    s[0].v = s[0].v * lbl_80278510.v;
                    s[1].v = s[1].v * lbl_80278510.v;
                    s[2].v = s[2].v * lbl_80278510.v;
                }
                dot = PPC_FMADDS(pv[2].v, s[2].v, PPC_FMADDS(pv[0].v, s[0].v, pv[1].v * s[1].v));
                if (best <= dot) { /* fcmpo + cror: con NaN no */
                    best = dot;
                    bi = k;
                }
            }
            cam_cross_up(ref, CAM_DIR(bi));
            fn_80021C8C((void*)ref, (void*)ref);
            /* las demás direcciones, al mismo lado que esa */
            for (k = 0; k < cnt; k++) {
                gf32* d = CAM_DIR(k);
                f32 dot;

                if (k == bi) continue;
                cam_cross_up(s, d);
                fn_80021C8C((void*)s, (void*)s);
                dot = PPC_FMADDS(ref[2].v, s[2].v, PPC_FMADDS(ref[0].v, s[0].v, ref[1].v * s[1].v));
                if (dot < lbl_802784F0.v) { /* fcmpo + bge: con NaN no */
                    d[0].v = d[0].v * lbl_80278510.v;
                    d[1].v = d[1].v * lbl_80278510.v;
                    d[2].v = d[2].v * lbl_80278510.v;
                }
            }
            /* media de las perpendiculares */
            sum = lbl_802784F0.v;
            for (k = 0; k < cnt; k++) {
                gf32* d = CAM_DIR(k);

                cam_cross_up(d, d);
                fn_80021C8C((void*)d, (void*)d);
                sum = sum + lbl_80278514.v;
                dv[0].v = dv[0].v + d[0].v;
                dv[1].v = dv[1].v + d[1].v;
                dv[2].v = dv[2].v + d[2].v;
            }
            if (lbl_802784F0.v == sum) sum = lbl_80278514.v; /* fcmpu + bne */
            {
                f32 inv = lbl_80278514.v / sum;

                dv[0].v = dv[0].v * inv;
                dv[1].v = dv[1].v * inv;
                dv[2].v = dv[2].v * inv;
            }
            fn_80021C8C((void*)dv, (void*)dv);
            ax[0].v = dv[0].v;
            ax[1].v = dv[1].v;
            ax[2].v = dv[2].v;
            cam_side_flip(c, ax);
        }
#undef CAM_DIR
    }
    F32AT(c, 0xD8) = ax[0].v;
    F32AT(c, 0xDC) = ax[1].v;
    F32AT(c, 0xE0) = ax[2].v;
    if (U32AT(c, 0x0) & 0x40) {
        ax[0].v = ax[0].v * lbl_80278510.v;
        ax[1].v = ax[1].v * lbl_80278510.v;
        ax[2].v = ax[2].v * lbl_80278510.v;
    }
    fl = U32AT(c, 0x0);
    r5 = S32AT(c, 0x48);
    if (fl & 0x40200) r5 = (fl & 0x800) ? 0x5555 : 0x2AAA;
    if (fl & 0x20400) r5 = (fl & 0x800) ? -0x5555 : -0x2AAA;
    if (r5 != 0) {
        PSMTXRotTrig((f32*)rot, 'Y', CAM_SIN(r5), CAM_COS(r5)); /* 0x59: aquí en mayúscula */
        PSMTXMultVec((f32*)rot, (void*)ax, (void*)ax);
    }
    if (lbl_80222FB0.v == 0 && S32AT(c, 0x4C) != 0) {
        S32AT(c, 0x48) = (s32)((u32)S32AT(c, 0x48) + (u32)S32AT(c, 0x4C));
    }
    /* distancia: 15 + d con mínimos */
    f3 = PPC_FRSP(lbl_80278568.v + (f64)f25);
    if ((f64)f3 < lbl_802785C8.v) f3 = lbl_802785C0.v; /* fcmpo + bge: con NaN no */
    {
        f64 h = lbl_802785D0.v + (f64)f24;

        if ((f64)f3 < h) f3 = PPC_FRSP(h);
    }
    f6 = f3;
    f3 = f3 * (F32AT(c, 0x30) * lbl_802785D8.v);
    if (U32AT(c, 0x0) & 0x600) f3 = f3 * F32AT(c, 0x34);
    ax[0].v = ax[0].v * f3;
    ax[1].v = ax[1].v * f3;
    ax[2].v = ax[2].v * f3;
    F32AT(c, 0xE4) = ax[0].v + ctr[0].v;
    F32AT(c, 0xE8) = ax[1].v + ctr[1].v;
    F32AT(c, 0xEC) = ax[2].v + ctr[2].v;
    if ((f64)f6 > lbl_802785C8.v) { /* fcmpo + ble: con NaN no */
        F32AT(c, 0xE8) = F32AT(c, 0xE8) + PPC_FRSP(lbl_802785E0.v * ((f64)f6 - lbl_802785C8.v));
    }
    {
        f32 h = PPC_FRSP((f64)f29 - lbl_802785E8.v);

        if ((f64)h > lbl_802785A8.v) { /* fcmpo + ble: con NaN no */
            f32 f2 = PPC_FRSP(lbl_802785F0.v * ((f64)h - lbl_802785A8.v));

            if ((f64)f2 > lbl_80278600.v) f2 = lbl_802785F8.v;
            F32AT(c, 0xE8) = F32AT(c, 0xE8) + f2;
            F32AT(c, 0xF4) = PPC_FRSP(cam_fnmsub(lbl_80278608.v, (f64)f2, (f64)F32AT(c, 0xF4)));
        }
    }
    F32AT(c, 0xE8) = PPC_FRSP((f64)PPC_FMADDS(F32AT(c, 0x38), F32AT(c, 0xE8) - f30, f30) - lbl_80278610.v);
    F32AT(c, 0xF4) = PPC_FRSP((f64)PPC_FMADDS(F32AT(c, 0x3C), F32AT(c, 0xF4) - f30, f30) - lbl_80278610.v);
    if (fn_8002B58C() > 2) U32AT(c, 0x0) = U32AT(c, 0x0) | 0x00800000u;
}


/* RKO (29/10/26 17:10) — T5.78 (P4): constantes de la cámara del Kumite (fn_80023734), leídas en el DOL */
extern const gf32 lbl_80278668;   /* 24.0 */
extern const gf32 lbl_8027866C;   /* 12.0 */
extern const gf64 lbl_80278670;   /* 12.0 */
extern const gf32 lbl_80278678;   /* 1.2 */
void PSVECNormalize(const void* src, void* dst);
void PSQUATScale(const void* src, void* dst, f32 s);   /* en este DOL es un PSVECScale: x, y, z (mtx.c del port) */

/* RKO (29/10/26 17:10) — T5.78 (P4): normalizar como cam_normalize, pero con las operaciones en simple de PPC (con dos
 * NaN gana el de frA): 1/|v| (fdivs) y tres fmuls; con |v| == 0 (fcmpu) suma 0.00001 a la x y vuelve a medir */
static void kmt_normalize(gf32* v) {
    f32 m = PSVECMag((void*)v);
    f32 k;

    if (lbl_802784F0.v == m) {
        v[0].v = PPC_FADDS(v[0].v, lbl_8027851C.v);
        m = PSVECMag((void*)v);
    }
    k = PPC_FDIVS(lbl_80278514.v, m);
    v[0].v = PPC_FMULS(v[0].v, k);
    v[1].v = PPC_FMULS(v[1].v, k);
    v[2].v = PPC_FMULS(v[2].v, k);
}

/* RKO (29/10/26 17:10) — T5.78 (P4): fn_80023734 (0x80023734, 0x854 B), escrita desde el asm: la cámara del Kumite de SCON4
 * (modo 22; fn_8001FC74 la elige en los modos 3 y 5 de la cámara con los bits 0x8000000C de GameCfg+0x8 y un solo
 * personaje en combate, fn_8002B58C() == 1). Es la cámara de combate de fn_80021D48 con ese personaje
 * (c1 = fn_80053484(0, 1)) frente al centro del escenario (fn_80062050):
 * - suelo f31 = fn_80024168(c1, NULL); fn_8002432C(c1, NULL); con el flag 0x100 lo quita, fn_80020444(cam, 0),
 *   +0x38 = 1 y +0x48 = 0;
 * - p1 = punto de c1 y p2 = el del NULL (fn_800241D4; si los dos dan 0, nada más). p2 pasa a ser el centro del
 *   escenario (x, z +0xC/+0x2C) a la altura de p1 y, si está a más de 5 en horizontal, el punto a 24 de c1 hacia él
 *   (PSVECNormalize + PSQUATScale, que en este DOL escala solo x, y, z);
 * - lo demás, como fn_80021D48: alturas al suelo, centro a mitad (+0xF0), distancia horizontal (como mucho 12) y
 *   altura (1,55 · |…|) para la distancia de la cámara (15 + d, mínimos 35 y 8 + altura) × 1,2 (× +0x34 con 0x600);
 *   eje lateral (+0xD8) y su giro por +0x48; ajustes de +0xE8/+0xF4 suavizados con +0x38/+0x3C. Al final, el flag
 *   0x01000000 con el bit 0x4 de GameCfg+0x8 y fuera el 0x02000000.
 * Todas las operaciones en simple con PPC_* (NaN de frA, como el asm); ningún registro queda sin iniciar. */
void fn_80023734(void* cam) {
    u8* c = cam;
    void* c1;
    gf32 ax[3];    /* sp+0x08 (sp+0x14: el vector arriba, que pone cam_cross_up) */
    gf32 dv[3];    /* sp+0x20 */
    gf32 ctr[3];   /* sp+0x2C */
    gf32 p2[3];    /* sp+0x38 */
    gf32 p1[3];    /* sp+0x44 */
    gf32 rot[12];  /* sp+0x50 */
    f32 f28, f29, f30, f31, f3, f6;
    u32 fl;
    s32 r5, a, b;

    c1 = fn_80053484(0, 1);
    f31 = fn_80024168(c, c1, NULL);
    fn_8002432C(c, c1, NULL);
    fl = U32AT(c, 0x0);
    if (fl & 0x100) {
        U32AT(c, 0x0) = fl & ~0x100u;
        fn_80020444(c, 0);
        F32AT(c, 0x38) = lbl_80278514.v;
        S32AT(c, 0x48) = 0;
    }
    a = fn_800241D4(c, c1, (void*)p1);
    b = fn_800241D4(c, NULL, (void*)p2);
    if (a == 0 && b == 0) return;
    /* p2 = centro del escenario a la altura de p1 */
    p2[0].v = F32AT(fn_80062050(), 0xC);
    p2[1].v = p1[1].v;
    p2[2].v = F32AT(fn_80062050(), 0x2C);
    dv[0].v = PPC_FSUBS(p1[0].v, p2[0].v);
    dv[1].v = lbl_802784F0.v; /* el asm guarda antes p1.y - p2.y y la pisa */
    dv[2].v = PPC_FSUBS(p1[2].v, p2[2].v);
    if ((f64)PSVECMag((void*)dv) > lbl_802785A8.v) { /* fcmpo + ble: con NaN no */
        p2[0].v = PPC_FSUBS(F32AT(fn_80062050(), 0xC), p1[0].v);
        p2[1].v = lbl_802784F0.v;
        p2[2].v = PPC_FSUBS(F32AT(fn_80062050(), 0x2C), p1[2].v);
        PSVECNormalize((void*)p2, (void*)p2);
        PSQUATScale((void*)p2, (void*)p2, lbl_80278668.v);
        p2[0].v = PPC_FADDS(p1[0].v, p2[0].v);
        p2[1].v = p1[1].v;
        p2[2].v = PPC_FADDS(p1[2].v, p2[2].v);
    }
    cam_clamp_y(p1, p2, f31);
    ctr[0].v = PPC_FMADDS(lbl_80278520.v, PPC_FSUBS(p1[0].v, p2[0].v), p2[0].v);
    ctr[1].v = PPC_FMADDS(lbl_80278520.v, PPC_FSUBS(p1[1].v, p2[1].v), p2[1].v);
    ctr[2].v = PPC_FMADDS(lbl_80278520.v, PPC_FSUBS(p1[2].v, p2[2].v), p2[2].v);
    F32AT(c, 0xF0) = ctr[0].v;
    F32AT(c, 0xF4) = ctr[1].v;
    F32AT(c, 0xF8) = ctr[2].v;
    dv[0].v = PPC_FSUBS(p1[0].v, p2[0].v);
    dv[1].v = lbl_802784F0.v;
    dv[2].v = PPC_FSUBS(p1[2].v, p2[2].v);
    f30 = PSVECMag((void*)dv);
    if (lbl_80278670.v < (f64)f30) f30 = lbl_8027866C.v; /* fcmpo + bge: con NaN no */
    if (p1[1].v > p2[1].v) { /* fcmpo + ble: con NaN, la de p2 */
        f29 = PPC_FSUBS(p1[1].v, f31);
    } else {
        f29 = PPC_FSUBS(p2[1].v, f31);
    }
    f28 = PPC_FRSP(lbl_80278590.v * (f64)PPC_FRSP(fabs((f64)f29)));
    /* eje lateral */
    dv[0].v = PPC_FSUBS(p1[0].v, p2[0].v);
    dv[1].v = PPC_FSUBS(p1[1].v, p2[1].v);
    dv[2].v = PPC_FSUBS(p1[2].v, p2[2].v);
    kmt_normalize(dv);
    if ((f64)f30 < lbl_802785A8.v || (U32AT(c, 0x0) & 0x100)) { /* fcmpo + blt: con NaN, mira el flag */
        ax[0].v = F32AT(c, 0xD8);
        ax[1].v = F32AT(c, 0xDC);
        ax[2].v = F32AT(c, 0xE0);
    } else {
        f32 dot;

        cam_cross_up(ax, dv);
        kmt_normalize(ax);
        dot = PPC_FMADDS(F32AT(c, 0xE0), ax[2].v,
                         PPC_FMADDS(F32AT(c, 0xD8), ax[0].v, PPC_FMULS(F32AT(c, 0xDC), ax[1].v)));
        if (dot < lbl_802785B0.v) U32AT(c, 0x0) = U32AT(c, 0x0) ^ 0x40; /* fcmpo + bge: con NaN no */
    }
    F32AT(c, 0xD8) = ax[0].v;
    F32AT(c, 0xDC) = ax[1].v;
    F32AT(c, 0xE0) = ax[2].v;
    if (U32AT(c, 0x0) & 0x40) {
        ax[0].v = PPC_FMULS(ax[0].v, lbl_80278510.v);
        ax[1].v = PPC_FMULS(ax[1].v, lbl_80278510.v);
        ax[2].v = PPC_FMULS(ax[2].v, lbl_80278510.v);
    }
    fl = U32AT(c, 0x0);
    r5 = S32AT(c, 0x48);
    if (fl & 0x40200) r5 = (fl & 0x800) ? 0x5555 : 0x2AAA;
    if (fl & 0x20400) r5 = (fl & 0x800) ? -0x5555 : -0x2AAA;
    if (r5 != 0) {
        PSMTXRotTrig((f32*)rot, 'Y', CAM_SIN(r5), CAM_COS(r5));
        PSMTXMultVec((f32*)rot, (void*)ax, (void*)ax);
    }
    if (lbl_80222FB0.v == 0 && S32AT(c, 0x4C) != 0) {
        S32AT(c, 0x48) = (s32)((u32)S32AT(c, 0x48) + (u32)S32AT(c, 0x4C));
    }
    /* distancia: 15 + d con mínimos, × 1,2 */
    f3 = PPC_FRSP(lbl_80278568.v + (f64)f30);
    if ((f64)f3 < lbl_802785C8.v) f3 = lbl_802785C0.v; /* fcmpo + bge: con NaN no */
    {
        f64 h = lbl_802785D0.v + (f64)f28;

        if ((f64)f3 < h) f3 = PPC_FRSP(h);
    }
    f6 = f3;
    f3 = PPC_FMULS(f3, lbl_80278678.v);
    if (U32AT(c, 0x0) & 0x600) f3 = PPC_FMULS(f3, F32AT(c, 0x34));
    ax[0].v = PPC_FMULS(ax[0].v, f3);
    ax[1].v = PPC_FMULS(ax[1].v, f3);
    ax[2].v = PPC_FMULS(ax[2].v, f3);
    F32AT(c, 0xE4) = PPC_FADDS(ax[0].v, ctr[0].v);
    F32AT(c, 0xE8) = PPC_FADDS(ax[1].v, ctr[1].v);
    F32AT(c, 0xEC) = PPC_FADDS(ax[2].v, ctr[2].v);
    if ((f64)f6 > lbl_802785C8.v) { /* fcmpo + ble: con NaN no */
        f32 f1 = PPC_FRSP(lbl_802785E0.v * ((f64)f6 - lbl_802785C8.v));

        F32AT(c, 0xE8) = PPC_FADDS(F32AT(c, 0xE8), f1);
        F32AT(c, 0xF4) = PPC_FADDS(F32AT(c, 0xF4), f1);
    }
    f29 = PPC_FRSP((f64)f29 - lbl_802785E8.v);
    if ((f64)f29 > lbl_802785A8.v) { /* fcmpo + ble: con NaN no */
        f32 f2 = PPC_FRSP(lbl_802785F0.v * ((f64)f29 - lbl_802785A8.v));

        if ((f64)f2 > lbl_80278600.v) f2 = lbl_802785F8.v;
        F32AT(c, 0xE8) = PPC_FADDS(F32AT(c, 0xE8), f2);
        F32AT(c, 0xF4) = PPC_FRSP(cam_fnmsub(lbl_80278608.v, (f64)f2, (f64)F32AT(c, 0xF4)));
    }
    F32AT(c, 0xE8) =
        PPC_FRSP((f64)PPC_FMADDS(F32AT(c, 0x38), PPC_FSUBS(F32AT(c, 0xE8), f31), f31) - lbl_80278610.v);
    F32AT(c, 0xF4) =
        PPC_FRSP((f64)PPC_FMADDS(F32AT(c, 0x3C), PPC_FSUBS(F32AT(c, 0xF4), f31), f31) - lbl_80278610.v);
    if (U32AT(lbl_802261D8, 0x8) & 4) U32AT(c, 0x0) = U32AT(c, 0x0) | 0x01000000u;
    U32AT(c, 0x0) = U32AT(c, 0x0) & ~0x02000000u;
}
/* RKO (04/10/26 09:00) — T5.53: fn_8002A0F4, suma de (campo & mask) de los personajes vivos (bit 1 de +0x0), en
 * combate (+0x868 == 0) y sin el bit 4 de +0x150 de la lista de equipo team (todas con team < 0). El campo sale de la
 * tabla de salto jumptable_802075B0 por a (0-13; con otro a no suma): +0x124, +0x128, +0x12C, +0x130, +0x138, +0x140,
 * +0x148, +0x14C, +0x150, +0x154, +0x0, +0x13C, +0x144, +0x134. La suma da la vuelta en 32 bits como el add. */
extern gu32 lbl_802261C8[4];   /* cabezas (centinelas) de las 4 listas de equipo; nodo: +0x0 personaje, +0xC siguiente */

s32 fn_8002A0F4(s32 team, s32 a, u32 mask) {
    static const u16 field[14] = {0x124, 0x128, 0x12C, 0x130, 0x138, 0x140, 0x148,
                                  0x14C, 0x150, 0x154, 0x000, 0x13C, 0x144, 0x134};
    s32 end;
    u32 sum = 0;

    if (team < 0) {
        team = 0;
        end = 4;
    } else {
        end = (s32)((u32)team + 1u);
    }
    for (; team < end; team++) {
        u32 n = U32AT(DP(u8, DP(gu32, GADDR(lbl_802261C8) + (u32)team * 4u)->v), 0xC);

        for (; n != 0; n = U32AT(DP(u8, n), 0xC)) {
            u8* c = DP(u8, U32AT(DP(u8, n), 0x0));

            if (!(U32AT(c, 0x0) & 1)) continue;
            if (S32AT(c, 0x868) != 0) continue;
            if (U32AT(c, 0x150) & 4) continue;
            if ((u32)a > 13) continue;
            sum += U32AT(c, field[a]) & mask;
        }
    }
    return (s32)sum;
}

/* RKO (04/10/26 09:00) — T5.53: fn_80020444, como fn_800200F4 (eje lateral +0xD8 entre dos personajes y flag 0x40
 * según adónde mire la cámara), pero los personajes salen de fn_80053484(0, 1)/(0, 2) con el bit 0x40000000 de
 * GameCfg+0x8, y si no de +0xA4/+0xA8. k == 0 quita antes el flag 8. Después, con el flag 0x80 de la cámara: posición
 * (0, 10, 50), objetivo (0, 10, 0), eje (0, 0, 1), sin el flag 0x40 y a 0 +0x24C…+0x260 y +0x270…+0x284. */
void fn_80020444(void* cam, s32 k) {
    u8* c = cam;
    gf32 e[3];                 /* sp+0x08 */
    gf32 s[3];                 /* sp+0x14 */
    gf32 up[3];                /* sp+0x20 */
    gf32 d[3];                 /* sp+0x2C */
    gf32 b[3];                 /* sp+0x38 */
    gf32 a[3];                 /* sp+0x44 */
    void* p1;
    void* p2;
    s32 ra, rb;
    f32 dot;

    if (k == 0) {
        U32AT(c, 0x0) &= ~0x8u;
    }
    if (U32AT(lbl_802261D8, 0x8) & 0x40000000u) {
        p1 = fn_80053484(0, 1);
        p2 = fn_80053484(0, 2);
    } else {
        p1 = DP(void, U32AT(c, 0xA4));
        p2 = DP(void, U32AT(c, 0xA8));
    }
    ra = fn_800241D4(c, p1, (void*)a);
    rb = fn_800241D4(c, p2, (void*)b);
    if (ra == 0 && rb == 0) return;
    d[0].v = a[0].v - b[0].v;
    d[1].v = a[1].v - b[1].v;
    d[2].v = a[2].v - b[2].v;
    up[0].v = lbl_802784F0.v;
    up[1].v = lbl_80278514.v;
    up[2].v = lbl_802784F0.v;
    cam_normalize(d);
    s[0].v = PPC_FMSUBS(up[1].v, d[2].v, up[2].v * d[1].v);
    s[2].v = PPC_FMSUBS(up[0].v, d[1].v, up[1].v * d[0].v);
    s[1].v = PPC_FMSUBS(up[2].v, d[0].v, up[0].v * d[2].v);
    cam_normalize(s);
    F32AT(c, 0xD8) = s[0].v;
    F32AT(c, 0xDC) = s[1].v;
    F32AT(c, 0xE0) = s[2].v;
    e[0].v = F32AT(c, 0xE4) - F32AT(c, 0xF0);
    e[1].v = F32AT(c, 0xE8) - F32AT(c, 0xF4);
    e[2].v = F32AT(c, 0xEC) - F32AT(c, 0xF8);
    cam_normalize(e);
    dot = PPC_FMADDS(s[2].v, e[2].v, PPC_FMADDS(s[0].v, e[0].v, s[1].v * e[1].v));
    if (dot >= lbl_802784F0.v) {   /* fcmpo + cror eq,gt,eq: con NaN pone el flag */
        U32AT(c, 0x0) &= ~0x40u;
    } else {
        U32AT(c, 0x0) |= 0x40u;
    }
    if (U32AT(c, 0x0) & 0x80) {
        f32 z = lbl_802784F0.v;
        f32 h = lbl_802784FC.v;

        F32AT(c, 0xE4) = z;
        F32AT(c, 0xE8) = h;
        F32AT(c, 0xEC) = lbl_80278584.v;
        F32AT(c, 0xF0) = z;
        F32AT(c, 0xF4) = h;
        F32AT(c, 0xF8) = z;
        F32AT(c, 0xD8) = z;
        F32AT(c, 0xDC) = z;
        F32AT(c, 0xE0) = lbl_80278514.v;
        U32AT(c, 0x0) &= ~0x40u;
        F32AT(c, 0x24C) = z;
        F32AT(c, 0x250) = z;
        F32AT(c, 0x254) = z;
        F32AT(c, 0x27C) = z;
        F32AT(c, 0x280) = z;
        F32AT(c, 0x284) = z;
        F32AT(c, 0x258) = z;
        F32AT(c, 0x25C) = z;
        F32AT(c, 0x260) = z;
        F32AT(c, 0x270) = z;
        F32AT(c, 0x274) = z;
        F32AT(c, 0x278) = z;
    }
}

/* RKO (04/10/26 09:00) — T5.53: fn_8001D540, profundidad (z en espacio de vista, matriz +0x54 del CObj de la cámara 0)
 * del más lejano de los dos personajes de la cámara (+0xA4/+0xA8; +0xA8 se lee antes de las llamadas, como el asm),
 * con sus puntos de mira (fn_800241D4). Sin ninguno, la z del origen. Devuelve la mayor (fcmpo + ble: con NaN, la del
 * segundo). La usa fn_80061A10 (code_8005d4c8.c). */
void PSMTXMultVec(const f32* m, const void* src, void* dst);
f32 fn_8001D540(void* cam);

f32 fn_8001D540(void* cam) {
    u8* c = cam;
    u8* cobj = (u8*)fn_8001D71C(0);
    u32 p2 = U32AT(c, 0xA8);
    gf32 b[3];                 /* sp+0x08 */
    gf32 a[3];                 /* sp+0x14 */
    s32 ra, rb;

    ra = fn_800241D4(c, DP(void, U32AT(c, 0xA4)), (void*)a);
    rb = fn_800241D4(c, DP(void, p2), (void*)b);
    if (ra == 0 && rb == 0) {
        a[0].v = lbl_802784F0.v;
        a[1].v = lbl_802784F0.v;
        a[2].v = lbl_802784F0.v;
        PSMTXMultVec((f32*)(cobj + 0x54), (void*)a, (void*)a);
        return a[2].v;
    }
    PSMTXMultVec((f32*)(cobj + 0x54), (void*)a, (void*)a);
    PSMTXMultVec((f32*)(cobj + 0x54), (void*)b, (void*)b);
    if (a[2].v > b[2].v) return a[2].v;
    return b[2].v;
}

/* RKO (09/10/26 18:47) — T5.56: stats_update_cumulative_play_time, un frame más de juego en los datos de guardado
 * (lbl_80224B58): +0x1604 siempre y, con mode (GameCfg+0x10, lo pasa chr_obj.c) distinto de 0, +0x1608, sin pasar de
 * 0x014996FF (99:59:59 y 59 frames a 60 fps; comparación sin signo del valor ya sumado, como el cmplw). El cmpwi 0xB de
 * la rama mode >= 8 del asm no decide nada. */
extern u8 lbl_80224B58[];           /* datos de guardado: estadísticas */
void stats_update_cumulative_play_time(s32 mode);

void stats_update_cumulative_play_time(s32 mode) {
    u32 t;

    U32AT(lbl_80224B58, 0x1604) += 1;
    if (mode == 0) return;
    t = U32AT(lbl_80224B58, 0x1608) + 1;
    U32AT(lbl_80224B58, 0x1608) = t;
    if (t > 0x014996FFu) U32AT(lbl_80224B58, 0x1608) = 0x014996FFu;
}

/* RKO (12/10/26 22:07) — T5.63: C del port, desde el asm. El temblor de cámara (fn_8001E990) y los submodos del modo 2
 * que elige fn_800274F4 por los flags de +0x50: recorridos de la posición (+0xE4) y del objetivo (+0xF0) de la cámara
 * entre un punto inicial (+0x120 / +0x12C) y uno final (+0x150 / +0x15C) a lo largo de los frames +0x5C/+0x60 (inicio),
 * +0x6C/+0x70 (fin) con la curva +0x7C/+0x80 y el frame actual +0x8C/+0x90; el roll (+0xD4) y el fov (+0x40) van con
 * +0x64/+0x74/+0x84/+0x94 y +0x68/+0x78/+0x88/+0x98. Los puntos salen de ángulos en grados con MATH_800127f4_ (esfera,
 * ángulos de 16 bits = grados · 65536/360) y se llevan al espacio de +0x21C (PSMTXMultVec, flags 8 y 0x80) o se les suma
 * su traslación (+0x228/+0x238/+0x248). Los campos los rellena el grupo 0x22 de la VM (seq12.c). */
extern u8 lbl_8022342C[];         /* GameState */
extern const gf64 lbl_80278690;   /* 1.0 */
extern const gf64 lbl_80278698;   /* -1.0 */
extern const gf32 lbl_802786A0;   /* -180.0 */
extern const gf32 lbl_802786A4;   /* 360.0 */
extern const gf32 lbl_802786A8;   /* 180.0 */
extern const gf32 lbl_802786AC;   /* 0.017453292 (π/180) */
extern const gf64 lbl_802786B0;   /* 90.0 */
extern const gf32 lbl_802786B8;   /* 178.99475 */
extern const gf32 lbl_802786BC;   /* 3.0 */
extern const gf64 lbl_802786C8;   /* 0.8 */
extern const gf64 lbl_802786D0;   /* 0.6 */
extern const gf32 lbl_802786D8;   /* 8.0 */
extern const gf32 lbl_802786DC;   /* 6.0 */
int TskSendMsg(int msg);           /* tsk.c */
void MATH_800127f4_(void* v, s32 a, s32 b, f32 r); /* math.c: (cos a·cos b, sin b, sin a·cos b)·r */
void fn_8001E990(s32 x, s32 y);
void fn_80028580(void* out, void* a, void* b, s32 s, s32 e, s32 k, s32 x);

/* RKO (12/10/26 22:07) — T5.63: fn_8001E990, temblor de pantalla de intensidad x (GameState +0x60 = 2 y mensaje 0x400 a
 * las tareas). Con y < 0, vertical: +0x64 = 2 y +0xAE4 = 0.1·(x/48), con x ≤ 800; si no, horizontal: +0x64 = 1 y +0xAE0
 * = 0.1·(x/3) (sin tope). El otro eje y +0xAE8 a 0. La división es entera (truncada) y el producto, en doble con frsp. */
void fn_8001E990(s32 x, s32 y) {
    u8* g = lbl_8022342C;

    S32AT(g, 0x60) = 2;
    if (y < 0) {
        S32AT(g, 0x64) = 2;
        if (x >= 0x320) x = 0x320;
        F32AT(g, 0xAE0) = lbl_802784F0.v;
        F32AT(g, 0xAE8) = lbl_802784F0.v;
        F32AT(g, 0xAE4) = PPC_FRSP(lbl_80278528.v * (f64)(f32)(x / 48));
    } else {
        S32AT(g, 0x64) = 1;
        F32AT(g, 0xAE4) = lbl_802784F0.v;
        F32AT(g, 0xAE8) = lbl_802784F0.v;
        F32AT(g, 0xAE0) = PPC_FRSP(lbl_80278528.v * (f64)(f32)(x / 3));
    }
    TskSendMsg(0x400);
}

/* Avance de un recorrido del frame s al e en el frame x (s ≤ x < e), como floats de los enteros (la resta es de 32 bits,
 * como el subf): de bajada (e - x)/(e - s), de 1 a 0, y de subida (x - s)/(e - s), de 0 a 1 */
static f32 cam_down(s32 s, s32 e, s32 x) {
    return PPC_FDIVS((f32)(s32)((u32)e - (u32)x), (f32)(s32)((u32)e - (u32)s));
}
static f32 cam_up(s32 s, s32 e, s32 x) {
    return PPC_FDIVS((f32)(s32)((u32)x - (u32)s), (f32)(s32)((u32)e - (u32)s));
}
/* t elevado al cuadrado n veces (fmuls t, t, t) */
static f32 cam_sq(f32 t, s32 n) {
    while (n-- > 0) t = PPC_FMULS(t, t);
    return t;
}
/* 1 - t en doble (fsub con 1.0 de .sdata2) y frsp */
static f32 cam_1m(f32 t) {
    return PPC_FRSP(lbl_80278690.v - (f64)t);
}
/* RKO (22/10/26 11:06) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_sin(f64 x);
f64 msl_tan(f64 x);
f64 msl_acos(f64 x);
/* curva senoidal: sin((π/180)·(x·(90/(e - s)))) en doble (sin de MSL), con x (no x - s) como el asm; 90/(e - s) en doble
 * con frsp y los dos productos con fmuls */
static f64 cam_sin(s32 s, s32 e, s32 x) {
    f32 w = PPC_FRSP(lbl_802786B0.v / (f64)(f32)(s32)((u32)e - (u32)s));

    return msl_sin((f64)PPC_FMULS(lbl_802786AC.v, PPC_FMULS((f32)x, w)));
}
/* curvas 0 … -6 de los recorridos: 0, -1, -2, -3 = bajada^1, ^2, ^4, ^8; -4, -5, -6 = 1 - subida^2, ^4, ^8. Con otro
 * tipo devuelve t (en el asm, el valor que tuviera el registro: ver los llamadores) */
static f32 cam_ease(s32 k, s32 s, s32 e, s32 x, f32 t) {
    switch (k) {
    case 0:
    case -1:
    case -2:
    case -3:
        return cam_sq(cam_down(s, e, x), -k);
    case -4:
    case -5:
    case -6:
        return cam_1m(cam_sq(cam_up(s, e, x), -k - 3));
    }
    return t;
}
/* out = t·(a - b) + b, componente a componente (fmadds), escribiendo cada una antes de leer la siguiente */
static void cam_lerp(gf32* o, const gf32* a, const gf32* b, f32 t) {
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 q = b[i].v;

        o[i].v = PPC_FMADDS(t, PPC_FSUBS(a[i].v, q), q);
    }
}

/* RKO (12/10/26 22:07) — T5.63: fn_80028580, punto de un recorrido de a (frame s) a b (frame e) en el frame x con la curva
 * k (jumptable_80207508 para k = -12 … 0): antes de s, a; desde e, b; si no, out = t·(a - b) + b con t de 1 a 0:
 * 0…-6 las de cam_ease, -7 = bajada^16, -8…-11 = 1 - seno (cam_sin) a la 1, 2, 4 y 8, y -12 = 1 - v con v = u³
 * (u > 0.8), 8·(u²/10) (u > 0.6) u 8·((6·(u/10))/10), comparando u en doble (con NaN, la última). Con otro k, perfil de
 * velocidad trapezoidal con rampas de k frames: h = ((b - a)/2)/(k·(2·((e - s)/2) - k)); antes de s + k, a + h·(x - s)²;
 * antes de e - k, m + h·2k·(x - m) con m = (a + b)/2 y m = (e + s)/2 en el tiempo; si no, b + h·(-(x - e)²). Las restas y
 * productos enteros son de 32 bits. Lo llaman fn_80026B5C y fn_80024ADC. */
void fn_80028580(void* out, void* a, void* b, s32 s, s32 e, s32 k, s32 x) {
    gf32* o = (gf32*)out;
    gf32* p = (gf32*)a;
    gf32* q = (gf32*)b;
    f32 t, u, v;
    s32 i;

    if (x < s) {
        o[0].v = p[0].v;
        o[1].v = p[1].v;
        o[2].v = p[2].v;
        return;
    }
    if (x >= e) {
        o[0].v = q[0].v;
        o[1].v = q[1].v;
        o[2].v = q[2].v;
        return;
    }
    switch (k) {
    case 0:
    case -1:
    case -2:
    case -3:
    case -4:
    case -5:
    case -6:
        t = cam_ease(k, s, e, x, lbl_802784F0.v);
        break;
    case -7:
        t = cam_sq(cam_down(s, e, x), 4);
        break;
    case -8:
    case -9:
    case -10:
    case -11:
        t = cam_sq(PPC_FRSP(lbl_80278690.v - cam_sin(s, e, x)), -k - 8);
        break;
    case -12:
        u = cam_up(s, e, x);
        if ((f64)u > lbl_802786C8.v) {
            v = PPC_FMULS(u, PPC_FMULS(u, u));
        } else if ((f64)u > lbl_802786D0.v) {
            v = PPC_FMULS(lbl_802786D8.v, PPC_FDIVS(PPC_FMULS(u, u), lbl_802784FC.v));
        } else {
            v = PPC_FMULS(lbl_802786D8.v,
                          PPC_FDIVS(PPC_FMULS(lbl_802786DC.v, PPC_FDIVS(u, lbl_802784FC.v)), lbl_802784FC.v));
        }
        t = cam_1m(v);
        break;
    default: {
        s32 m = (s32)((u32)e + (u32)s) / 2;
        s32 d = (s32)((u32)k * ((u32)(((s32)((u32)e - (u32)s) / 2) * 2) - (u32)k));
        f32 inv = PPC_FDIVS(lbl_80278514.v, (f32)d);
        f32 h[3], mid[3];
        f32 w;

        for (i = 0; i < 3; i++) {
            h[i] = PPC_FMULS(PPC_FMULS(PPC_FSUBS(q[i].v, p[i].v), lbl_80278520.v), inv);
            mid[i] = PPC_FMULS(PPC_FADDS(q[i].v, p[i].v), lbl_80278520.v);
        }
        if (x < (s32)((u32)s + (u32)k)) {
            u32 dx = (u32)x - (u32)s;

            w = (f32)(s32)(dx * dx);
            for (i = 0; i < 3; i++) o[i].v = PPC_FMULS(h[i], w);
            for (i = 0; i < 3; i++) o[i].v = PPC_FADDS(o[i].v, p[i].v);
        } else if (x < (s32)((u32)e - (u32)k)) {
            f32 k2 = (f32)(s32)((u32)k << 1);

            w = (f32)(s32)((u32)x - (u32)m);
            for (i = 0; i < 3; i++) o[i].v = PPC_FMULS(PPC_FMULS(h[i], k2), w);
            for (i = 0; i < 3; i++) o[i].v = PPC_FADDS(o[i].v, mid[i]);
        } else if (x < e) {
            u32 dx = (u32)x - (u32)e;

            w = (f32)(s32)(0u - dx * dx);
            for (i = 0; i < 3; i++) o[i].v = PPC_FMULS(h[i], w);
            for (i = 0; i < 3; i++) o[i].v = PPC_FADDS(o[i].v, q[i].v);
        }
        return;
    }
    }
    cam_lerp(o, p, q, t);
}

/* RKO (15/10/26 16:35) — T5.65: los DISTINTOS que cambian de una pasada a otra en ppcdiff de fn_80024ADC y fn_80025EC8 con
 * entradas aleatorias (incluso de HEAD a HEAD) son un artefacto del arnés, no una lectura sin iniciar del port: dst es el
 * vector local v (sp+0x08) de los llamadores y, con el flag de matriz, solo lo escribe PSMTXMultVec, que ppcdiff sustituye
 * por un stub que no escribe; el asm copia entonces su pila (a cero) y el C la del host (lo que dejó la llamada anterior;
 * cambia con ASLR y con el entorno). En el port, PSMTXMultVec (os/mtx.c) escribe siempre los tres floats y la otra rama
 * los escribe aquí. Con «--follow PSMTXMultVec» las dos dan 0 DISTINTOS y salidas idénticas byte a byte entre pasadas
 * (2000 casos; seguir solo MATH_800127f4_ no basta: 141 DISTINTOS). Validar estas funciones siempre con ese --follow. */
/* el punto de la esfera de acimut az y elevación el, en grados, y radio r (en +0x210) va a dst: con el flag de +0x50,
 * llevado por la matriz +0x21C; si no, sumándole su traslación */
static void cam_sph_to(u8* c, f32 el, f32 az, f32 r, u32 flag, void* dst) {
    gf32* d = (gf32*)dst;

    MATH_800127f4_(c + 0x210, PPC_FCTIWZ(PPC_FMULS(lbl_80278548.v, az)), PPC_FCTIWZ(PPC_FMULS(lbl_80278548.v, el)), r);
    if (U32AT(c, 0x50) & flag) {
        PSMTXMultVec((const f32*)(c + 0x21C), c + 0x210, dst);
    } else {
        d[0].v = PPC_FADDS(F32AT(c, 0x228), F32AT(c, 0x210));
        d[1].v = PPC_FADDS(F32AT(c, 0x238), F32AT(c, 0x214));
        d[2].v = PPC_FADDS(F32AT(c, 0x248), F32AT(c, 0x218));
    }
}
/* la misma, con la elevación +ang, el acimut +ang+4 y el radio +ang+8 */
static void cam_sphere_pt(u8* c, u32 ang, u32 flag, void* dst) {
    cam_sph_to(c, F32AT(c, ang), F32AT(c, ang + 4), F32AT(c, ang + 8), flag, dst);
}
/* +d = +s (3 floats) */
static void cam_copy3(u8* c, u32 d, u32 s) {
    F32AT(c, d) = F32AT(c, s);
    F32AT(c, d + 4) = F32AT(c, s + 4);
    F32AT(c, d + 8) = F32AT(c, s + 8);
}
/* contador de un recorrido: +n < +end → +n += 1; si no, quitar el flag de +0x50 */
static void cam_step(u8* c, u32 n, u32 end, u32 flag) {
    if (S32AT(c, n) < S32AT(c, end)) {
        S32AT(c, n) = S32AT(c, n) + 1;
    } else {
        U32AT(c, 0x50) &= ~flag;
    }
}
/* valor de un recorrido escalar: a + (1 - t)·(b - a) (fsubs + fmadds), en ángulo de 16 bits (·65536/360, fctiwz) */
static s32 cam_scalar(u8* c, u32 a, u32 b, f32 t) {
    f32 va = F32AT(c, a);

    return PPC_FCTIWZ(PPC_FMULS(lbl_80278548.v,
                                PPC_FMADDS(PPC_FSUBS(lbl_80278514.v, t), PPC_FSUBS(F32AT(c, b), va), va)));
}

/* RKO (13/10/26 06:46) — T5.63: los tres trozos de fn_80026B5C, que fn_80024ADC repite (sus recorridos sin spline y el
 * roll y el fov enteros). Posición (flag 1): con 0x800 (que se quita) el punto inicial +0x120 desde los ángulos +0x1B0;
 * con 4 el final +0x150 desde +0x180 (flag de matriz 8); con 2, +0xE4 = fn_80028580(…) y cuenta +0x8C (al acabar quita
 * el 2); si no, con 4, +0xE4 = +0x150 */
static void cam_lin_pos(u8* c) {
    u32 f = U32AT(c, 0x50);

    if (f & 0x1) {
        if (f & 0x800) {
            U32AT(c, 0x50) = f & ~0x800u;
            cam_sphere_pt(c, 0x1B0, 0x8, c + 0x120);
        }
        if (U32AT(c, 0x50) & 0x4) cam_sphere_pt(c, 0x180, 0x8, c + 0x150);
        f = U32AT(c, 0x50);
        if (f & 0x2) {
            fn_80028580(c + 0xE4, c + 0x120, c + 0x150, S32AT(c, 0x5C), S32AT(c, 0x6C), S32AT(c, 0x7C), S32AT(c, 0x8C));
            cam_step(c, 0x8C, 0x6C, 0x2);
        } else if (f & 0x4) {
            cam_copy3(c, 0xE4, 0x150);
        }
    }
}
/* objetivo (flag 0x10): igual con 0x1000 (+0x12C desde +0x1BC), 0x40 (+0x15C desde +0x18C), matriz 0x80, 0x20 y
 * +0xF0/+0x60/+0x70/+0x80/+0x90 */
static void cam_lin_tgt(u8* c) {
    u32 f = U32AT(c, 0x50);

    if (f & 0x10) {
        if (f & 0x1000) {
            U32AT(c, 0x50) = f & ~0x1000u;
            cam_sphere_pt(c, 0x1BC, 0x80, c + 0x12C);
        }
        if (U32AT(c, 0x50) & 0x40) cam_sphere_pt(c, 0x18C, 0x80, c + 0x15C);
        f = U32AT(c, 0x50);
        if (f & 0x20) {
            fn_80028580(c + 0xF0, c + 0x12C, c + 0x15C, S32AT(c, 0x60), S32AT(c, 0x70), S32AT(c, 0x80), S32AT(c, 0x90));
            cam_step(c, 0x90, 0x70, 0x20);
        } else if (f & 0x40) {
            cam_copy3(c, 0xF0, 0x15C);
        }
    }
}
/* roll (flag 0x20000): con 0x200000 (que se quita) +0x138 = +0x1C8, con 0x80000 +0x168 = +0x198, y con 0x40000 +0xD4 =
 * de +0x138 a +0x168 con la curva +0x84 (tipos 0…-6 de cam_ease) y el contador +0x94 (inicio +0x64, fin +0x74). Fov
 * (flag 0x400000): 0x4000000 (+0x144 = +0x1D4), 0x1000000 (+0x174 = +0x1A4) y 0x800000 → +0x40 con +0x88/+0x98/+0x68/
 * +0x78. t es el f31 de la entrada: con un tipo fuera de -6…0 el asm usa el que haya, el del roll en el fov o, si no lo
 * hubo, el del llamador */
static void cam_roll_fov(u8* c, f32 t) {
    u32 f = U32AT(c, 0x50);
    s32 x, s, e;

    if (f & 0x20000) {
        if (f & 0x200000) {
            U32AT(c, 0x50) = f & ~0x200000u;
            F32AT(c, 0x138) = F32AT(c, 0x1C8);
        }
        if (U32AT(c, 0x50) & 0x80000) F32AT(c, 0x168) = F32AT(c, 0x198);
        if (U32AT(c, 0x50) & 0x40000) {
            x = S32AT(c, 0x94);
            s = S32AT(c, 0x64);
            if (x < s) {
                t = lbl_80278514.v;
            } else if (x >= (e = S32AT(c, 0x74))) {
                t = lbl_802784F0.v;
            } else {
                t = cam_ease(S32AT(c, 0x84), s, e, x, t);
            }
            S32AT(c, 0xD4) = cam_scalar(c, 0x138, 0x168, t);
            cam_step(c, 0x94, 0x74, 0x40000);
        }
    }
    f = U32AT(c, 0x50);
    if (f & 0x400000) {
        if (f & 0x4000000) {
            U32AT(c, 0x50) = f & ~0x4000000u;
            F32AT(c, 0x144) = F32AT(c, 0x1D4);
        }
        if (U32AT(c, 0x50) & 0x1000000) F32AT(c, 0x174) = F32AT(c, 0x1A4);
        if (U32AT(c, 0x50) & 0x800000) {
            x = S32AT(c, 0x98);
            s = S32AT(c, 0x68);
            if (x < s) {
                t = lbl_80278514.v;
            } else if (x >= (e = S32AT(c, 0x78))) {
                t = lbl_802784F0.v;
            } else {
                t = cam_ease(S32AT(c, 0x88), s, e, x, t);
            }
            S32AT(c, 0x40) = cam_scalar(c, 0x144, 0x174, t);
            cam_step(c, 0x98, 0x78, 0x800000);
        }
    }
}

/* RKO (12/10/26 22:07) — T5.63: fn_80026B5C, submodo por defecto del modo 2 (fn_800274F4, sin los flags 0x200, 0x400,
 * 0x8000 ni 0x10000): recorridos con fn_80028580 de la posición y del objetivo, el roll y el fov (cam_lin_pos,
 * cam_lin_tgt y cam_roll_fov; los tipos de recorrido del roll y del fov en jumptable_802074EC). Con un tipo fuera de
 * -6…0 el asm usa el f31 que haya: el del recorrido anterior de la función o, si no lo hubo, el del llamador (aquí 0,
 * como el arnés de ppcdiff, que arranca con los no volátiles a cero). */
void fn_80026B5C(void* cam) {
    u8* c = cam;

    cam_lin_pos(c);
    cam_lin_tgt(c);
    cam_roll_fov(c, lbl_802784F0.v);
}

/* RKO (12/10/26 22:07) — T5.63: fn_80026734, submodo del modo 2 con el flag 0x200: la posición gira alrededor del
 * objetivo. Posición (flag 1): con 0x800 (que se quita) +0x120 = +0x1B0 (ángulos y radio en grados, sin convertir); con 4
 * +0x150 = +0x180; con 2, cada frame suma +0x150 a +0x120 (acimut +0x124 en (-180, 180] con la vuelta de 360: +180, +paso,
 * ≥ 360 → -360, < 0 → +360, -180) y pone +0xE4 en el punto de esos ángulos (cam_sphere_pt hacia la pila: matriz con el
 * flag 8), y cuenta +0x8C hasta +0x6C (al acabar quita el 2); si no, con 4, +0xE4 = punto de +0x150. Objetivo (flag
 * 0x10): con 0x1000 (que se quita) +0x12C desde los ángulos +0x1BC, con 0x40 +0x15C desde +0x18C (matriz con 0x80); con
 * 0x20 +0xF0 = +0x15C y cuenta +0x90 hasta +0x70 (al acabar quita el 0x20); si no, con 0x40, +0xF0 = +0x15C. */
void fn_80026734(void* cam) {
    u8* c = cam;
    u32 f = U32AT(c, 0x50);
    gf32 v[3];                 /* sp+0x08 */

    if (f & 0x1) {
        if (f & 0x800) {
            U32AT(c, 0x50) = f & ~0x800u;
            cam_copy3(c, 0x120, 0x1B0);
        }
        if (U32AT(c, 0x50) & 0x4) cam_copy3(c, 0x150, 0x180);
        f = U32AT(c, 0x50);
        if (f & 0x2) {
            F32AT(c, 0x124) = PPC_FADDS(PPC_FADDS(lbl_802786A8.v, F32AT(c, 0x124)), F32AT(c, 0x154));
            if (F32AT(c, 0x124) >= lbl_802786A4.v) F32AT(c, 0x124) = PPC_FSUBS(F32AT(c, 0x124), lbl_802786A4.v);
            if (F32AT(c, 0x124) < lbl_802784F0.v) F32AT(c, 0x124) = PPC_FADDS(F32AT(c, 0x124), lbl_802786A4.v);
            F32AT(c, 0x124) = PPC_FSUBS(F32AT(c, 0x124), lbl_802786A8.v);
            F32AT(c, 0x120) = PPC_FADDS(F32AT(c, 0x120), F32AT(c, 0x150));
            F32AT(c, 0x128) = PPC_FADDS(F32AT(c, 0x128), F32AT(c, 0x158));
            cam_sphere_pt(c, 0x120, 0x8, (void*)v);
            F32AT(c, 0xE4) = v[0].v;
            F32AT(c, 0xE8) = v[1].v;
            F32AT(c, 0xEC) = v[2].v;
            cam_step(c, 0x8C, 0x6C, 0x2);
        } else if (f & 0x4) {
            cam_sphere_pt(c, 0x150, 0x8, (void*)v);
            F32AT(c, 0xE4) = v[0].v;
            F32AT(c, 0xE8) = v[1].v;
            F32AT(c, 0xEC) = v[2].v;
        }
    }
    f = U32AT(c, 0x50);
    if (f & 0x10) {
        if (f & 0x1000) {
            U32AT(c, 0x50) = f & ~0x1000u;
            cam_sphere_pt(c, 0x1BC, 0x80, c + 0x12C);
        }
        if (U32AT(c, 0x50) & 0x40) cam_sphere_pt(c, 0x18C, 0x80, c + 0x15C);
        f = U32AT(c, 0x50);
        if (f & 0x20) {
            cam_copy3(c, 0xF0, 0x15C);
            cam_step(c, 0x90, 0x70, 0x20);
        } else if (f & 0x40) {
            cam_copy3(c, 0xF0, 0x15C);
        }
    }
}

/* curvas 0 … -3 de fn_80025EC8 (de 0 a 1): 1 - bajada a la 1, 2 y 4 (1 - t en doble, frsp, y fmuls t, t, t) y el seno
 * de cam_sin con frsp. Con otro tipo devuelve t (en el asm, el registro sin tocar: ver fn_80025EC8) */
static f32 cam_ease_up(s32 k, s32 s, s32 e, s32 x, f32 t) {
    switch (k) {
    case 0:
    case -1:
    case -2:
        return cam_sq(cam_1m(cam_down(s, e, x)), -k);
    case -3:
        return PPC_FRSP(cam_sin(s, e, x));
    }
    return t;
}
/* diferencia de acimut +b - +a llevada a [-180, 180) con una vuelta de 360 (con NaN, tal cual) */
static f32 cam_azdiff(u8* c, u32 a, u32 b) {
    f32 d = PPC_FSUBS(F32AT(c, b), F32AT(c, a));

    if (d < lbl_802786A0.v) {
        d = PPC_FADDS(d, lbl_802786A4.v);
    } else if (d >= lbl_802786A8.v) {
        d = PPC_FSUBS(d, lbl_802786A4.v);
    }
    return d;
}
/* paso de acimut t·|d| (fmul en doble y frsp): positivo con 0 ≤ d ≤ 178.99475 y negativo si no (también con NaN) */
static f32 cam_azstep(f32 d, f32 t) {
    f64 ad = fabs((f64)d);
    f64 p = ppcfp_nan2((f64)t * ad, t, ad);

    if (d >= lbl_802784F0.v && d <= lbl_802786B8.v) return PPC_FRSP(p);
    return PPC_FRSP(-p);
}
/* punto del recorrido esférico de fn_80025EC8 de +a (elevación, acimut, radio) a +b en t, a dst: elevación y radio
 * a + (b - a)·t (fsubs, fmuls y fadds), acimut +a+4 + cam_azstep(d, t) */
static void cam_sph_lerp(u8* c, u32 a, u32 b, f32 d, f32 t, u32 flag, void* dst) {
    cam_sph_to(c, PPC_FADDS(F32AT(c, a), PPC_FMULS(PPC_FSUBS(F32AT(c, b), F32AT(c, a)), t)),
               PPC_FADDS(F32AT(c, a + 4), cam_azstep(d, t)),
               PPC_FADDS(F32AT(c, a + 8), PPC_FMULS(PPC_FSUBS(F32AT(c, b + 8), F32AT(c, a + 8)), t)), flag, dst);
}
/* +d = v (3 floats) */
static void cam_put3(u8* c, u32 d, const gf32* v) {
    F32AT(c, d) = v[0].v;
    F32AT(c, d + 4) = v[1].v;
    F32AT(c, d + 8) = v[2].v;
}

/* RKO (13/10/26 06:37) — T5.63: fn_80025EC8, submodo del modo 2 con el flag 0x400 (fn_800274F4, sin 0x8000, 0x10000 ni
 * 0x200): recorridos esféricos de los ángulos y el radio (en grados, sin convertir) por el camino corto del acimut.
 * Posición (flag 1): con 0x800 (que se quita) +0x120 = +0x1B0; con 4 +0x150 = +0x180; con 2, t de 0 a 1 en los frames
 * +0x5C … +0x6C (antes de +0x5C, 0; desde +0x6C, 1; si no, la curva +0x7C de cam_ease_up en el frame +0x8C), d = acimut
 * +0x154 - +0x124 en [-180, 180) y +0xE4 = punto (cam_sph_lerp de +0x120 a +0x150, matriz con el flag 8), y cuenta +0x8C
 * hasta +0x6C (al acabar quita el 2); si no, con 4, +0xE4 = punto de +0x150. Objetivo (flag 0x10): con 0x1000 +0x12C =
 * +0x1BC, con 0x40 +0x15C = +0x18C; con 0x20, igual de +0x12C a +0x15C con +0x60/+0x70/+0x80/+0x90, pero SIN comparar
 * el frame con el inicio ni el fin (t sale de la curva aunque se pase de 0 … 1) y con el flag de matriz 8 (no 0x80), como
 * el asm; cuenta +0x90 hasta +0x70 (al acabar quita el 0x20); si no, con 0x40, +0xF0 = punto de +0x15C (matriz con 0x80).
 * Con un tipo de curva fuera de -3 … 0 el asm deja el registro sin tocar: f0 de la entrada en la posición y f30 de la
 * entrada en el objetivo (lo que dejen fn_8001DE8C y los llamadores); el port usa 0, como el arnés de ppcdiff, que arranca
 * con los registros a cero (la VM, grupo 0x22, guarda en +0x7C/+0x80 el tipo que trae el script). */
void fn_80025EC8(void* cam) {
    u8* c = cam;
    u32 f = U32AT(c, 0x50);
    gf32 v[3];                 /* sp+0x08 */
    f32 d, t;
    s32 x, s, e;

    if (f & 0x1) {
        if (f & 0x800) {
            U32AT(c, 0x50) = f & ~0x800u;
            cam_copy3(c, 0x120, 0x1B0);
        }
        if (U32AT(c, 0x50) & 0x4) cam_copy3(c, 0x150, 0x180);
        f = U32AT(c, 0x50);
        if (f & 0x2) {
            d = cam_azdiff(c, 0x124, 0x154);
            x = S32AT(c, 0x8C);
            s = S32AT(c, 0x5C);
            if (x < s) {
                t = lbl_802784F0.v;
            } else if (x >= (e = S32AT(c, 0x6C))) {
                t = lbl_80278514.v;
            } else {
                t = cam_ease_up(S32AT(c, 0x7C), s, e, x, lbl_802784F0.v);
            }
            cam_sph_lerp(c, 0x120, 0x150, d, t, 0x8, (void*)v);
            cam_put3(c, 0xE4, v);
            cam_step(c, 0x8C, 0x6C, 0x2);
        } else if (f & 0x4) {
            cam_sphere_pt(c, 0x150, 0x8, (void*)v);
            cam_put3(c, 0xE4, v);
        }
    }
    f = U32AT(c, 0x50);
    if (f & 0x10) {
        if (f & 0x1000) {
            U32AT(c, 0x50) = f & ~0x1000u;
            cam_copy3(c, 0x12C, 0x1BC);
        }
        if (U32AT(c, 0x50) & 0x40) cam_copy3(c, 0x15C, 0x18C);
        f = U32AT(c, 0x50);
        if (f & 0x20) {
            d = cam_azdiff(c, 0x130, 0x160);
            t = cam_ease_up(S32AT(c, 0x80), S32AT(c, 0x60), S32AT(c, 0x70), S32AT(c, 0x90), lbl_802784F0.v);
            cam_sph_lerp(c, 0x12C, 0x15C, d, t, 0x8, (void*)v);
            cam_put3(c, 0xF0, v);
            cam_step(c, 0x90, 0x70, 0x20);
        } else if (f & 0x40) {
            cam_sphere_pt(c, 0x15C, 0x80, (void*)v);
            cam_put3(c, 0xF0, v);
        }
    }
}

/* RKO (13/10/26 06:46) — T5.63: fn_800275C8, punto del spline cúbico natural de fn_8002774C (n claves 3D en keys, 0xC B
 * cada una; segundas derivadas en m y parámetros de cuerda en tk, de 0 a 1) para u en [0, 1], a out. Antes del frame s,
 * la primera clave; desde el frame e, la última (keys + 0xC·(n - 1)); si no, el tramo i con tk[i] ≤ u (búsqueda binaria
 * del primer tk ≥ u en [0, n - 1), menos 1 si no es el 0) y, por componente, con h = tk[i+1] - tk[i] y d = u - tk[i]:
 * p0 + d·(d·(3·m0 + d·(m1 - m0)/h) + (p1 - p0)/h - h·(2·m0 + m1)) (fmuls, fdivs, fmadds y fnmsubs como el asm; cada
 * componente se lee y se escribe antes de la siguiente). Hoja; la llama fn_80024ADC. Las direcciones van en 32 bits */
void fn_800275C8(void* out, void* keys, void* m, void* tk, s32 n, s32 s, s32 e, s32 x, f32 u) {
    gf32* o = (gf32*)out;
    u32 kp = GADDR(keys);
    u32 mp = GADDR(m);
    u32 tp = GADDR(tk);
    s32 lo, hi, mid, c;
    f32 t0, h, d;

#define SPK(i, c) (((gf32*)DP(u8, kp + (u32)(i) * 0xCu + 4u * (u32)(c)))->v)
#define SPM(i, c) (((gf32*)DP(u8, mp + (u32)(i) * 0xCu + 4u * (u32)(c)))->v)
#define SPT(i)    (((gf32*)DP(u8, tp + ((u32)(i) << 2)))->v)
    if (x < s) {
        for (c = 0; c < 3; c++) o[c].v = SPK(0, c);
        return;
    }
    if (x >= e) {
        for (c = 0; c < 3; c++) o[c].v = SPK((u32)n - 1u, c);
        return;
    }
    lo = 0;
    hi = (s32)((u32)n - 1u);
    while (lo < hi) {
        mid = (s32)((u32)lo + (u32)hi) / 2;
        if (SPT(mid) < u) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo > 0) lo--;
    t0 = SPT(lo);
    h = PPC_FSUBS(SPT((u32)lo + 1u), t0);
    d = PPC_FSUBS(u, t0);
    for (c = 0; c < 3; c++) {
        f32 m0 = SPM(lo, c), m1 = SPM((u32)lo + 1u, c);
        f32 p0 = SPK(lo, c), p1 = SPK((u32)lo + 1u, c);
        f32 q = PPC_FMADDS(lbl_80278688.v, m0, m1);
        f32 a = PPC_FMADDS(lbl_802786BC.v, m0, PPC_FDIVS(PPC_FMULS(d, PPC_FSUBS(m1, m0)), h));
        f32 r = PPC_FNMSUBS(h, q, PPC_FDIVS(PPC_FSUBS(p1, p0), h));

        r = PPC_FMADDS(d, a, r);
        o[c].v = PPC_FMADDS(d, r, p0);
    }
#undef SPK
#undef SPM
#undef SPT
}

/* curvas 0 … -6 de los splines de fn_80024ADC (de 0 a 1, con s ≤ x < e): 0 = subida·1 (fmuls con 1.0), -1, -2, -3 =
 * subida·(1 - bajada) a la 1, 2 y 4, y -4, -5, -6 = 1 - bajada^2, ^4, ^8 (fmadd -1·v + 1 en doble y frsp). Con otro tipo
 * devuelve t (en el asm, el registro sin tocar: ver fn_80024ADC) */
static f32 cam_ease_sp(s32 k, s32 s, s32 e, s32 x, f32 t) {
    switch (k) {
    case 0:
        return PPC_FMULS(cam_up(s, e, x), lbl_80278514.v);
    case -1:
    case -2:
    case -3:
        return PPC_FMULS(cam_up(s, e, x), cam_sq(cam_1m(cam_down(s, e, x)), -k - 1));
    case -4:
    case -5:
    case -6:
        return PPC_FRSP(PPC_FMADD(lbl_80278698.v, cam_sq(cam_down(s, e, x), -k - 3), lbl_80278690.v));
    }
    return t;
}
/* recorrido por spline de fn_80024ADC (posición o, según i, objetivo): t de 0 a 1 en los frames +0x5C … +0x6C (+4·i;
 * antes, 0; desde el fin, 1; si no, la curva +0x7C de cam_ease_sp en el frame +0x8C), +0x210 = fn_800275C8 de las
 * claves +0x2EC (+0xC0·i), segundas derivadas +0x46C (+0xC0·i), parámetros +0x5EC (+0x40·i) y cuenta +0x2E4 (+4·i);
 * dst = punto de la esfera de +0x210 (matriz con el flag mf) y el frame +0x8C avanza el paso +0x2DC (+4·i) mientras no
 * llegue al fin (al llegar, se quita el flag fl). t0 es el registro de la entrada (f1 en la posición, f30 en el
 * objetivo) */
static void cam_spline(u8* c, u32 i, u32 mf, u32 dst, u32 fl, f32 t0) {
    gf32 v[3];                 /* sp+0x08 */
    s32 x = S32AT(c, 0x8C + 4 * i);
    s32 s = S32AT(c, 0x5C + 4 * i);
    s32 e;
    f32 t;

    if (x < s) {
        t = lbl_802784F0.v;
    } else if (x >= (e = S32AT(c, 0x6C + 4 * i))) {
        t = lbl_80278514.v;
    } else {
        t = cam_ease_sp(S32AT(c, 0x7C + 4 * i), s, e, x, t0);
    }
    fn_800275C8(c + 0x210, c + 0x2EC + 0xC0 * i, c + 0x46C + 0xC0 * i, c + 0x5EC + 0x40 * i, S32AT(c, 0x2E4 + 4 * i), s,
                S32AT(c, 0x6C + 4 * i), x, t);
    cam_sphere_pt(c, 0x210, mf, (void*)v);
    cam_put3(c, dst, v);
    x = S32AT(c, 0x8C + 4 * i);
    if (x < S32AT(c, 0x6C + 4 * i)) {
        S32AT(c, 0x8C + 4 * i) = (s32)((u32)x + (u32)S32AT(c, 0x2DC + 4 * i));
    } else {
        U32AT(c, 0x50) &= ~fl;
    }
}

/* RKO (13/10/26 06:46) — T5.63: fn_80024ADC, submodo del modo 2 con los flags 0x8000 o 0x10000 (fn_800274F4): recorridos
 * por spline (las claves que deja el grupo 0x22 de la VM con seq22_keys y fn_8002774C). Posición: con 0x8000 y el flag
 * 1, con 0x800 (que se quita) +0x120 = +0x1B0 y con 4 +0x150 = +0x180 (copias); con 2, cam_spline a +0xE4 (matriz con el
 * flag 8, al acabar quita el 2); si no, con 4, +0xE4 = punto de +0x150; sin 0x8000, cam_lin_pos (como fn_80026B5C).
 * Objetivo: con 0x10000 y el flag 0x10, igual con 0x1000 (+0x12C = +0x1BC), 0x40 (+0x15C = +0x18C), 0x20 (cam_spline a
 * +0xF0, matriz con 0x80) y el punto de +0x15C; sin 0x10000, cam_lin_tgt. Después, el roll y el fov de fn_80026B5C.
 * Con un tipo de curva fuera de -6 … 0 el asm deja el registro sin tocar (f1 de la entrada en la posición, f30 en el
 * objetivo y f31 en el roll y el fov): el port usa 0, como el arnés de ppcdiff, que arranca con los registros a cero */
void fn_80024ADC(void* cam) {
    u8* c = cam;
    u32 f = U32AT(c, 0x50);
    gf32 v[3];                 /* sp+0x08 */

    if (f & 0x8000) {
        if (f & 0x1) {
            if (f & 0x800) {
                U32AT(c, 0x50) = f & ~0x800u;
                cam_copy3(c, 0x120, 0x1B0);
            }
            if (U32AT(c, 0x50) & 0x4) cam_copy3(c, 0x150, 0x180);
            f = U32AT(c, 0x50);
            if (f & 0x2) {
                cam_spline(c, 0, 0x8, 0xE4, 0x2, lbl_802784F0.v);
            } else if (f & 0x4) {
                cam_sphere_pt(c, 0x150, 0x8, (void*)v);
                cam_put3(c, 0xE4, v);
            }
        }
    } else {
        cam_lin_pos(c);
    }
    f = U32AT(c, 0x50);
    if (f & 0x10000) {
        if (f & 0x10) {
            if (f & 0x1000) {
                U32AT(c, 0x50) = f & ~0x1000u;
                cam_copy3(c, 0x12C, 0x1BC);
            }
            if (U32AT(c, 0x50) & 0x40) cam_copy3(c, 0x15C, 0x18C);
            f = U32AT(c, 0x50);
            if (f & 0x20) {
                cam_spline(c, 1, 0x80, 0xF0, 0x20, lbl_802784F0.v);
            } else if (f & 0x40) {
                cam_sphere_pt(c, 0x15C, 0x80, (void*)v);
                cam_put3(c, 0xF0, v);
            }
        }
    } else {
        cam_lin_tgt(c);
    }
    cam_roll_fov(c, lbl_802784F0.v);
}
/* RKO (15/10/26 21:56) — T5.66: lo que alcanza el mando inyectado en camera.c (estadísticas de la partida guardada y
 * listas de equipo), desde el asm. Estadísticas por personaje en lbl_80224B58 + 0x1398 + id·0xE (u16: +0 partidas, +2
 * combates, +4/+6 victorias, +8/+A derrotas, +C mejor marca); cada cambio pone «guardado pendiente» (+0x20 = 1). Las
 * comparaciones del asm de esos u16 con 999999 (sth 0x423F si es mayor) nunca se cumplen: código muerto, no se escribe.
 * Modos de combate (GameCfg+0x14) por tabla de salto: jumptable_80207190 (fn_8001B780) y jumptable_80207204 /
 * jumptable_80207278 (fn_8001B888 / fn_8001B924). */
#define CAM_STAT(id) (GADDR(lbl_80224B58) + 0x1398u + (u32)(id) * 0xEu)
#define CAM_ST16(a, o) DP(gu16, (a) + (o))->v
#define CAM_SAVE_DIRTY() (U32AT(lbl_80224B58, 0x20) = 1)

/* ¿queda alguien en pie en el equipo team? (algún personaje de la lista con +0x10 == 0) */
s32 fn_80029B10(s32 team) {
    u32 n = U32AT(DP(u8, DP(gu32, (u32)GA_RAW(lbl_802261C8) + ((u32)team << 2))->v), 0xC);

    for (; n != 0; n = CAM_NODE_NEXT(n)) {
        if (S32AT(CAM_NODE_CHR(n), 0x10) == 0) return 1;
    }
    return 0;
}

/* con las 4 listas de equipo creadas, +0x980 de cada personaje = GameCfg+0x98 (releído en cada uno) */
void fn_80029B54(void) {
    s32 t;
    u32 n;

    if (lbl_802261C8[0].v == 0 || lbl_802261C8[1].v == 0 || lbl_802261C8[2].v == 0 || lbl_802261C8[3].v == 0) return;
    for (t = 0; t < 4; t++) {
        for (n = U32AT(DP(u8, lbl_802261C8[t].v), 0xC); n != 0; n = CAM_NODE_NEXT(n)) {
            U32AT(CAM_NODE_CHR(n), 0x980) = U32AT(lbl_802261D8, 0x98);
        }
    }
}

/* partidas jugadas (+0) del personaje del jugador pl (+0xA, s16) o, en los modos de equipo, de cada id de pl+0x98
 * (GameCfg+0xA8 entradas); nada sin pl+0x1C o en los modos 0, 1, 6, 7, 0xA, 0xB, 0x11, 0x12, 0x1C y > 0x1C */
void fn_8001B780(u8* pl) {
    u32 m;

    if (S32AT(pl, 0x1C) == 0) return;
    m = U32AT(lbl_802261D8, 0x14);
    if (m > 0x1C) return;
    switch (m) {
    case 2: case 3: case 5: case 8: case 9: case 0xE: case 0xF: case 0x10: case 0x13: case 0x14: case 0x15: case 0x16:
    case 0x17: case 0x18: case 0x19: {
        u32 a = CAM_STAT((s16)((gs16*)(pl + 0xA))->v);

        CAM_ST16(a, 0x0) = (u16)(CAM_ST16(a, 0x0) + 1);
        CAM_SAVE_DIRTY();
        break;
    }
    case 4: case 0xC: case 0xD: case 0x1A: case 0x1B: {
        s32 k, n = S32AT(lbl_802261D8, 0xA8);

        for (k = 0; k < n; k++) {
            u32 a = CAM_STAT(S32AT(pl, 0x98 + 4 * (u32)k));

            CAM_ST16(a, 0x0) = (u16)(CAM_ST16(a, 0x0) + 1);
        }
        CAM_SAVE_DIRTY();
        break;
    }
    default:
        break;
    }
}

/* modos con estadísticas (todos ≤ 0x1C salvo 0, 1, 6, 7, 0xA-0xD y 0x11) */
static int cam_stat_mode(u32 m) {
    if (m > 0x1C) return 0;
    switch (m) {
    case 0: case 1: case 6: case 7: case 0xA: case 0xB: case 0xC: case 0xD: case 0x11:
        return 0;
    default:
        return 1;
    }
}

/* fin de combate sin récord: lost == 0 → +0xA; si no, +0x6 */
void fn_8001B888(u8* pl, s32 lost) {
    u32 a = CAM_STAT(((gs16*)(pl + 0xA))->v);

    if (!cam_stat_mode(U32AT(lbl_802261D8, 0x14))) return;
    if (lost == 0) CAM_ST16(a, 0xA) = (u16)(CAM_ST16(a, 0xA) + 1);
    else CAM_ST16(a, 0x6) = (u16)(CAM_ST16(a, 0x6) + 1);
    CAM_SAVE_DIRTY();
}

/* fin de combate: lost == 0 → +0x8 y +0xA; si no, +0x4 y +0x6; +0x2 siempre; +0xC = pl+0x54 si es mayor (cmpw) */
void fn_8001B924(u8* pl, s32 lost) {
    u32 a = CAM_STAT(((gs16*)(pl + 0xA))->v);

    if (!cam_stat_mode(U32AT(lbl_802261D8, 0x14))) return;
    if (lost == 0) {
        CAM_ST16(a, 0x8) = (u16)(CAM_ST16(a, 0x8) + 1);
        CAM_ST16(a, 0xA) = (u16)(CAM_ST16(a, 0xA) + 1);
    } else {
        CAM_ST16(a, 0x4) = (u16)(CAM_ST16(a, 0x4) + 1);
        CAM_ST16(a, 0x6) = (u16)(CAM_ST16(a, 0x6) + 1);
    }
    CAM_ST16(a, 0x2) = (u16)(CAM_ST16(a, 0x2) + 1);
    if ((s32)CAM_ST16(a, 0xC) < S32AT(pl, 0x54)) CAM_ST16(a, 0xC) = (u16)S32AT(pl, 0x54);
    CAM_SAVE_DIRTY();
}

/* en combate (escena 6), la partida +0x24 sube a 100 si no llegaba (cmplw) y guardado pendiente */
void fn_8001D4DC(void) {
    extern u8 lbl_802231E8[];

    if (U32AT(lbl_802231E8, 0x24) >= 100) return;
    if (S32AT(lbl_8022342C, 0x44) != 6) return;
    U32AT(lbl_802231E8, 0x24) = 100;
    CAM_SAVE_DIRTY();
}

/* el asm solo compara el modo de combate y vuelve en todos los casos (cuerpo vacío en el original) */
void fn_8001D520(void) {
}
#undef CAM_STAT
#undef CAM_ST16
#undef CAM_SAVE_DIRTY
/* RKO (15/10/26 22:26) — T5.66: fn_8001BA68(pl, res), desde el asm: fin de combate en los modos de un jugador (GameCfg+0x14,
 * jumptable_802073E8): puntuación de la partida (lbl_802231E8 + 0x24), reglas de la misión en curso (GameCfg+0x3C: bits de
 * regla 0x1-0x200; 0x40000000 = cumplida → fn_8000AB1C; si no, quita 0x60000000 y fn_8000A8FC), premios por tiempo
 * (fn_80057598 0-5 → +5000/3000/1500/1000/500/300), contadores de la partida guardada (lbl_80224B58 + 0x1618…0x1624) y,
 * al final de casi todos los modos, el tope 999999 de seis contadores. res: 0 = derrota, 1 = abandono/empate, 2 = victoria
 * (lo que no es 0-2 apenas hace nada). El límite de la misión (fn_800E2384) solo se calcula con GameCfg+0x8 bit
 * 0x20000000; sin él, el asm deja r29 sin iniciar, pero solo lo usan las reglas, que exigen ese mismo bit: el port usa 0. */
extern u8 lbl_802231E8[];          /* partida en curso (+0x6 nivel s16, +0x24 puntuación) */
s32 fn_800E2384(s32 m);            /* code_800d9434.c: límite de la misión */
void fn_8000A8FC(s32 k);           /* save_data.c: misión fallida */
void fn_8000AB1C(s32 k);           /* save_data.c: misión cumplida */
void fn_8000AE90(u32 m);
void fn_8000AEA8(u32 m);
void fn_8000AEE8(u32 m);
void fn_8000AF00(u32 m);
u32 fn_8000AF18(void);
u32 fn_8000B0A8(u32 m);
void fn_8000B0D4(u32 m);
u32 get_chr_unlocked_1(u32 m);
u32 get_chr_unlocked_2(u32 m);
s32 fn_80056D28(void* pl, s32 k);  /* sin TU (stub) */
s32 fn_80057598(void);             /* sin TU (stub): tramo de tiempo 0-6 */
#define BA_P24 U32AT(lbl_802231E8, 0x24)
#define BA_CFG(o) U32AT(lbl_802261D8, (o))
#define BA_SAV(o) U32AT(lbl_80224B58, (o))
#define BA_PL40(pl) ((s32)((gs16*)((u8*)(pl) + 0x40))->v)

/* GameCfg+0x2260: a 0 salvo con el bit 0x40 */
static void ba_2260(void) {
    if (!(BA_CFG(0x2260) & 0x40)) BA_CFG(0x2260) = 0;
}

/* misión fallida si hay reglas y no estaba ya cumplida (con c74 = 1: además sin el bit 0x400 de GameState+0xC74) */
static void ba_fail(int c74) {
    if (c74 && (U32AT(lbl_8022342C, 0xC74) & 0x400)) return;
    if (!(BA_CFG(0x8) & 0x20000000)) return;
    if (BA_CFG(0x3C) & 0x40000000) return;
    fn_8000A8FC(S32AT(lbl_802261D8, 0x40));
}

/* regla bit de la misión: cumplida (ok) → +0x40000000 y fn_8000AB1C; si no, sin 0x60000000 y fn_8000A8FC */
static void ba_rule(u32 bit, int ok) {
    u32 f;

    if (!(BA_CFG(0x8) & 0x20000000)) return;
    f = BA_CFG(0x3C);
    if (!(f & bit)) return;
    if (ok) {
        BA_CFG(0x3C) = f | 0x40000000;
        fn_8000AB1C(S32AT(lbl_802261D8, 0x40));
    } else {
        BA_CFG(0x3C) = f & ~0x60000000u;
        fn_8000A8FC(S32AT(lbl_802261D8, 0x40));
    }
}

/* con reglas y la regla 0x100: quitar 0x60000000 (sin más) */
static void ba_clr100(void) {
    if (!(BA_CFG(0x8) & 0x20000000)) return;
    if (BA_CFG(0x3C) & 0x100) BA_CFG(0x3C) = BA_CFG(0x3C) & ~0x60000000u;
}

/* victorias (+0x1618), golpes (+0x1620 += pl+0x10 s16), daño (+0x161C += pl+0x1C) y guardado pendiente */
static void ba_stats(void* pl) {
    BA_SAV(0x1618) = BA_SAV(0x1618) + 1;
    BA_SAV(0x1620) = BA_SAV(0x1620) + (u32)(s32)((gs16*)((u8*)pl + 0x10))->v;
    BA_SAV(0x20) = 1;
    BA_SAV(0x161C) = BA_SAV(0x161C) + U32AT(pl, 0x1C);
}

/* premio por el tramo de tiempo de fn_80057598 (0-5; 6 o fuera de 0-6: nada) */
static void ba_bonus(void) {
    static const u32 add[6] = {5000, 3000, 1500, 1000, 500, 300};
    s32 k = fn_80057598();

    if (k >= 0 && (u32)k <= 5) BA_P24 = BA_P24 + add[k];
}

/* +0x1624 + 1 con tope 9999999 (cmplw) */
static void ba_1624(void) {
    u32 v = BA_SAV(0x1624) + 1;

    BA_SAV(0x1624) = v;
    if (v > 9999999u) BA_SAV(0x1624) = 9999999u;
}

/* bits de personaje pl+0xA (s16): 0-31 con fa, 32-63 con fb (slw de 1) */
static void ba_chrbit(void* pl, void (*fa)(u32), void (*fb)(u32)) {
    s32 id = ((gs16*)((u8*)pl + 0xA))->v;

    if (id < 0x20) fa(PPC_SLW(1, (u32)id));
    else fb(PPC_SLW(1, (u32)(id - 0x20)));
}

/* nivel de la partida (+0x6, s16) 0/1/2 → (pl+0x40 - pl+0x2B8) · 400/500/600 */
static void ba_lvl(void* pl) {
    static const s32 mul[3] = {0x190, 0x1F4, 0x258};
    s32 l = ((gs16*)(lbl_802231E8 + 0x6))->v;

    if (l >= 0 && l < 3) BA_P24 = (u32)((BA_PL40(pl) - S32AT(pl, 0x2B8)) * mul[l]);
}

void fn_8001BA68(u8* pl, s32 res) {
    s32 lim = 0;
    u32 m;

    if (BA_CFG(0x8) & 0x20000000) lim = fn_800E2384(S32AT(lbl_802261D8, 0x40));
    m = BA_CFG(0x14);
    if (m > 0x1C) {
        BA_P24 = 0;
        return;
    }
    switch (m) {
    case 2:
        BA_P24 = 0;
        if (res == 0) {
            ba_2260();
            BA_P24 = (u32)(BA_PL40(pl) * 0xC8);
            fn_8001D4DC();
            ba_clr100();
            ba_fail(1);
            return;
        }
        if (res == 1) {
            ba_2260();
            BA_P24 = (u32)(BA_PL40(pl) * 0xC8);
            ba_clr100();
            ba_fail(0);
        } else if (res == 2) {
            BA_P24 = (u32)(BA_PL40(pl) * 0xC8);
            ba_stats(pl);
            ba_chrbit(pl, fn_8000AF00, fn_8000AEE8);
            fn_8000B0D4(2);
            ba_rule(0x1, U32AT(pl, 0x30) >= (u32)lim);
            ba_rule(0x2, S32AT(pl, 0x74) == 0);
            ba_rule(0x4, S32AT(pl, 0x78) == 0);
            ba_rule(0x8, S32AT(pl, 0x7C) >= lim);
            if ((BA_CFG(0x8) & 0x20000000) && (BA_CFG(0x3C) & 0x100)) {
                u32 f = BA_CFG(0x3C);

                if ((f & 0x40000000) && S32AT(pl, 0x70) == 0) {
                    BA_CFG(0x3C) = f | 0x40000000;
                    fn_8000AB1C(S32AT(lbl_802261D8, 0x40));
                } else {
                    BA_CFG(0x3C) = BA_CFG(0x3C) & ~0x60000000u;
                    fn_8000A8FC(S32AT(lbl_802261D8, 0x40));
                }
            }
            ba_bonus();
        }
        fn_8001D4DC();
        BA_SAV(0x20) = 1;
        break;
    case 3:
    case 0x19:
        BA_P24 = 0;
        if (res == 0) {
            ba_2260();
            BA_P24 = (u32)(BA_PL40(pl) * 0x190);
            fn_8001D4DC();
            return;
        }
        if (res == 1) {
            ba_2260();
            BA_P24 = (u32)(BA_PL40(pl) * 0x190);
        } else if (res == 2) {
            BA_P24 = (u32)(BA_PL40(pl) * 0x190);
            ba_stats(pl);
            ba_bonus();
        }
        fn_8001D4DC();
        BA_SAV(0x20) = 1;
        break;
    case 4:
        BA_P24 = 0;
        if (res == 0) {
            ba_2260();
            BA_P24 = (u32)(BA_PL40(pl) * 0xC8);
            fn_8001D4DC();
            ba_fail(1);
            return;
        }
        if (res == 1) {
            ba_2260();
            BA_P24 = (u32)(BA_PL40(pl) * 0xC8);
            ba_fail(0);
        } else if (res == 2) {
            BA_P24 = (u32)(BA_PL40(pl) * 0xC8);
            ba_stats(pl);
            ba_rule(0x1, U32AT(pl, 0x30) >= (u32)lim);
            ba_rule(0x2, S32AT(pl, 0x74) == 0);
            ba_rule(0x4, S32AT(pl, 0x78) == 0);
            ba_rule(0x8, S32AT(pl, 0x80) >= lim);
            ba_bonus();
        }
        fn_8001D4DC();
        BA_SAV(0x20) = 1;
        break;
    case 8:
    case 0x15:
    case 0x17:
    case 0x18:
    case 0x1A: {
        s32 mul = (m == 8 || m == 0x15) ? 0xC8 : 0x190;
        s32 k = (m == 8 || m == 0x15) ? 2 : (m == 0x1A ? 8 : 6);

        BA_P24 = 0;
        if (res == 0) {
            ba_2260();
            BA_P24 = (u32)(BA_PL40(pl) * mul);
            if (m != 0x17 && m != 0x18) ba_fail(1);
        } else if (res == 1 || res == 2) {
            ba_1624();
            BA_P24 = (u32)(BA_PL40(pl) * mul);
            if (m != 0x17 && m != 0x18) ba_rule(0x20, S32AT(pl, 0x64) >= lim);
            ba_bonus();
            BA_SAV(0x20) = 1;
            if (BA_PL40(pl) >= 0xF) fn_8000B0D4(8);
            if (fn_80056D28(pl, k) == 0) fn_8000B0D4(0x20);
        }
        fn_8001D4DC();
        break;
    }
    case 9:
    case 0x1B:
        BA_P24 = 0;
        if (res == 0) {
            ba_2260();
            BA_P24 = (u32)(BA_PL40(pl) * 0x12C);
            ba_fail(1);
        } else if (res == 1) {
            ba_2260();
            BA_P24 = (u32)(BA_PL40(pl) * 0x12C);
            ba_fail(0);
        } else if (res == 2) {
            BA_P24 = (u32)(BA_PL40(pl) * 0x12C);
            if (m == 9) ba_chrbit(pl, fn_8000AEA8, fn_8000AE90);
            ba_rule(0x10, U32AT(pl, 0x84) < (u32)lim * 0xE10u);
            ba_bonus();
            fn_8000B0D4(4);
            BA_SAV(0x20) = 1;
            if (fn_80056D28(pl, m == 9 ? 3 : 9) == 0) fn_8000B0D4(0x10);
        }
        fn_8001D4DC();
        break;
    case 5:
    case 0x14:
    case 0xC:
    case 0x13:
    case 0xD: {
        s32 mul = (m == 5 || m == 0x13) ? 0xC8 : (m == 0x14 ? 0x190 : 0x258);

        if ((m == 0x13 || m == 0xD) || ((gs16*)(pl + 0x4))->v == 0) {
            BA_P24 = 0;
            if (res < 3 && res >= 0) BA_P24 = (u32)(S32AT(lbl_802261D8, 0xA0) * mul);
        }
        fn_8001D4DC();
        break;
    }
    case 6:
        BA_P24 = 0;
        if ((BA_CFG(0x8) & 0x20000000) && (BA_CFG(0x3C) & 0x80) && !(BA_CFG(0x3C) & 0x40000000))
            fn_8000A8FC(S32AT(lbl_802261D8, 0x40));
        break;
    case 1:
    case 7:
    case 0xA:
    case 0xB:
        BA_P24 = 0;
        break;
    case 0x16:
        if (res == 0) {
            BA_P24 = BA_P24 + U32AT(pl, 0x64) * 0x1Eu;
        } else if (res == 1 || res == 2) {
            BA_P24 = BA_P24 + U32AT(pl, 0x64) * 0x1Eu;
            ba_bonus();
        }
        if ((BA_CFG(0x8) & 0x20000000) && (BA_CFG(0x3C) & 0x40) && !(BA_CFG(0x3C) & 0x40000000))
            fn_8000A8FC(S32AT(lbl_802261D8, 0x40));
        fn_8001D4DC();
        break;
    case 0x12:
        BA_P24 = 0;
        if (res == 0) {
            ba_2260();
            ba_lvl(pl);   /* las dos ramas de GameCfg+0x8 bit 0 del asm son iguales */
            fn_8001D4DC();
            return;
        }
        if (res == 1) {
            ba_2260();
            if (!(BA_CFG(0x8) & 1)) ba_lvl(pl);
        } else if (res == 2) {
            int full = 1;

            if (BA_CFG(0x8) & 1) {
                static const u32 pts[3] = {0x190, 0x1F4, 0x258};
                s32 l = ((gs16*)(lbl_802231E8 + 0x6))->v;

                if (l >= 0 && l < 3) BA_P24 = pts[l];
                full = 0;
            } else {
                ba_lvl(pl);
            }
            if (full) {
                BA_SAV(0x1618) = BA_SAV(0x1618) + 1;
                if (BA_PL40(pl) == 7) fn_8000B0D4(0x400);
                if (BA_PL40(pl) == 0x11) fn_8000B0D4(0x800);
                if (BA_PL40(pl) == 0x18) fn_8000B0D4(0x1000);
                if (BA_PL40(pl) == 0xB) fn_8000B0D4(0x2000);
                if (fn_8000B0A8(1) == 0) BA_CFG(0x8) = BA_CFG(0x8) | 0x100;
                fn_8000B0D4(1);
                if (fn_8000B0A8(0x2000) != 0 && get_chr_unlocked_1(0xF06A8064u) == 0xF06A8064u &&
                    get_chr_unlocked_2(0x1FC) == 0x1FC)
                    fn_8000B0D4(0x10000);
            }
            if (fn_8000AF18() != 0 && fn_8000B0A8(0x8000) == 0) {
                BA_P24 = BA_P24 + 30000;
                fn_8000B0D4(0x8000);
            }
            BA_SAV(0x1620) = BA_SAV(0x1620) + (u32)(s32)((gs16*)(pl + 0x10))->v;
            BA_SAV(0x20) = 1;
            BA_SAV(0x161C) = BA_SAV(0x161C) + U32AT(pl, 0x1C);
        }
        fn_8001D4DC();
        BA_SAV(0x20) = 1;
        break;
    case 0x1C:
        BA_P24 = 0;
        if (res == 0 || res == 1) {
            BA_P24 = (u32)(BA_PL40(pl) * 0x12C);
        } else if (res == 2) {
            BA_SAV(0x20) = 1;
            BA_P24 = (u32)(BA_PL40(pl) * 0xC8);
        }
        if ((BA_CFG(0x8) & 0x20000000) && (BA_CFG(0x3C) & 0x200)) {
            if (BA_CFG(0x3C) & 0x40000000) fn_8000AB1C(S32AT(lbl_802261D8, 0x40));
            else fn_8000A8FC(S32AT(lbl_802261D8, 0x40));
        }
        fn_8001D4DC();
        BA_SAV(0x20) = 1;
        break;
    default: /* 0, 0xE-0x11: solo el tope de los contadores */
        break;
    }
    /* tope 999999 (cmplw) de +0x1618, +0x1620, +0x161C, +0x160C, +0x1610 y +0x1614 */
    if (BA_SAV(0x1618) > 999999u) BA_SAV(0x1618) = 999999u;
    if (BA_SAV(0x1620) > 999999u) BA_SAV(0x1620) = 999999u;
    if (BA_SAV(0x161C) > 999999u) BA_SAV(0x161C) = 999999u;
    if (BA_SAV(0x160C) > 999999u) BA_SAV(0x160C) = 999999u;
    if (BA_SAV(0x1610) > 999999u) BA_SAV(0x1610) = 999999u;
    if (BA_SAV(0x1614) > 999999u) BA_SAV(0x1614) = 999999u;
}
#undef BA_P24
#undef BA_CFG
#undef BA_SAV
#undef BA_PL40
/* RKO (21/10/26 19:10) — T5.71 s2: cámara libre (modo 0 y depuración), desde el asm: fn_800290B8 y sus ayudantes de esta
 * TU. Estado de la cámara: +0x0 flags (0x20 = libre con el mando 2), +0x10 personaje que sigue, +0x40 giro (entero; el
 * eje de vista gira -giro radianes), +0xD4 campo de visión (0x10000 = 360°, entre 0x444 y 0xE38E), +0xE4 ojo y +0xF0
 * objetivo. Mandos de lbl_80222EB0 (0x40 B por puerto): +0xC/+0x10 stick, +0x14/+0x18 gatillos, +0x24 botones. Con el
 * flag 0x20 el stick del mando 2 gira la cámara y su cruceta la desplaza; si no, el stick del mando 2 cambia el campo de
 * visión. Siempre: stick del mando 1 = órbita, gatillos del 1 = acercar/alejar, gatillos del 2 = giro (botón 0x1000 del 2
 * lo pone a 0) y cruceta del 1 = desplazamiento. PSQUATScale/PSQUATDotProduct del DOL son en realidad PSVECScale y
 * PSVECDotProduct (3 floats, port/src/os/mtx.c), así que los vectores de pila no se solapan. Las locales que solo
 * escriben los callees van a 0 (en ppcdiff, con los callees en stub, la pila del asm también empieza a 0). */
extern const gf64 lbl_802786E0;   /* 4503599627370496.0 (2^52: u32 → float) */
extern const gf32 lbl_802786E8;   /* 5000.0 */
extern const gf32 lbl_802786EC;   /* 0.02617994 (1,5° en radianes) */
extern const gf32 lbl_802786F0;   /* 0.015 */
extern const gf32 lbl_802786F4;   /* 57.29578 (180/π) */
extern const gf32 lbl_802786F8;   /* 179.0 */
extern const gf64 lbl_80278700;   /* 0.0001 */
void PSMTXRotAxisRad(f32* m, const void* axis, f32 rad);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
void PSVECAdd(const void* a, const void* b, void* ab);
void PSVECSubtract(const void* a, const void* b, void* ab);
void PSVECCrossProduct(const void* a, const void* b, void* axb);
void PSVECNormalize(const void* src, void* dst);
void PSQUATScale(const void* src, void* dst, f32 s);
f32 PSQUATDotProduct(const void* a, const void* b);
void fn_80029270(void* cam, f32 roll, f32 reset);
void fn_800292E0(void* cam, f32 dx, f32 dy);
void fn_8002943C(void* cam, f32 x, f32 y);
void fn_800294B0(void* cam, f32 x, f32 y);
void fn_80029534(void* cam, f32 x, f32 y);
void fn_800296A8(void* cam, void* out);
void fn_8002970C(void* cam, void* out);
f32 fn_800298E4(void* cam);
void fn_8002991C(void* cam, void* out);

#define CAM_EYE(c) ((void*)((u8*)(c) + 0xE4))
#define CAM_AT(c)  ((void*)((u8*)(c) + 0xF0))

/* sqrtf en línea de MSL (frsqrte y tres pasos de Newton en doble); sin tocar si s ≤ 0 o NaN (ble de fcmpo) */
static f32 cam_free_sqrtf(f32 s) {
    if (s > lbl_802784F0.v) {
        f64 e = PPC_FRSQRTE(s);
        s32 j;

        for (j = 0; j < 3; j++) {
            e = (lbl_80278660.v * e) * cam_fnmsub(s, e * e, lbl_802786C0.v);
        }
        s = PPC_FRSP((f64)s * e);
    }
    return s;
}

/* f2 y f1 de la cruceta (b: +0x24 de un mando): 8 → f2 + 0.5, 4 → f2 - 0.5, 1 → f1 - 0.5, 2 → f1 + 0.5 (en doble) */
static void cam_free_dpad(void* c, u32 b) {
    f32 f1 = lbl_802784F0.v;
    f32 f2 = f1;

    if (b & 8) f2 = PPC_FRSP((f64)f1 + lbl_80278660.v);
    if (b & 4) f2 = PPC_FRSP((f64)f2 - lbl_80278660.v);
    if (b & 1) f1 = PPC_FRSP((f64)f1 - lbl_80278660.v);
    if (b & 2) f1 = PPC_FRSP((f64)f1 + lbl_80278660.v);
    fn_800292E0(c, f1, f2);
}

/* x (r4) no se lee; solo actúa si n es el personaje que sigue la cámara (+0x10) */
void fn_800290B8(void* cam, u32 x, s32 n) {
    u8* c = cam;
    u8* pad = lbl_80222EB0;

    (void)x;
    if (n != S32AT(c, 0x10)) return;
    if (!(U32AT(c, 0x0) & 0x20)) {
        fn_8002943C(c, F32AT(pad, 0x4C), F32AT(pad, 0x50));
    } else {
        fn_80029534(c, F32AT(pad, 0x4C), F32AT(pad, 0x50));
        cam_free_dpad(c, U32AT(pad, 0x64));
    }
    fn_80029534(c, F32AT(pad, 0xC), F32AT(pad, 0x10));
    fn_800294B0(c, lbl_802784F0.v, PPC_FSUBS(F32AT(pad, 0x18), F32AT(pad, 0x14)));
    fn_80029270(c, PPC_FSUBS(F32AT(pad, 0x58), F32AT(pad, 0x54)), (f32)(U32AT(pad, 0x64) & 0x1000));
    cam_free_dpad(c, U32AT(pad, 0x24));
}

/* giro: con roll ≠ 0 (fcmpu: NaN también), +0x40 += 5000·(1,5°·-roll) (fmadds y fctiwz); con reset ≠ 0, +0x40 = 0 */
void fn_80029270(void* cam, f32 roll, f32 reset) {
    u8* c = cam;

    if (roll != lbl_802784F0.v) {
        f32 k = PPC_FMULS(lbl_802786EC.v, -roll);

        S32AT(c, 0x40) = PPC_FCTIWZ(PPC_FMADDS(lbl_802786E8.v, k, (f32)S32AT(c, 0x40)));
    }
    if (reset != lbl_802784F0.v) S32AT(c, 0x40) = 0;
}

/* desplazar ojo y objetivo en el plano de la vista: derecha·(-dx) y arriba·dy, escalados por
 * 0.015·2·distancia·tan(0.5·(π/180)·(360/65536)·(+0xD4 / 2)) (los productos en simple; tan en doble) */
void fn_800292E0(void* cam, f32 dx, f32 dy) {
    u8* c = cam;
    gf32 up[3] = {{0}}, right[3] = {{0}};   /* sp+0x8 y sp+0x14 */
    f32 d, a, k;

    if (!(dx != lbl_802784F0.v || dy != lbl_802784F0.v)) return;
    fn_800296A8(c, (void*)right);
    fn_8002970C(c, (void*)up);
    d = fn_800298E4(c);
    a = PPC_FMULS(lbl_80278538.v, (f32)(S32AT(c, 0xD4) / 2));
    a = PPC_FMULS(lbl_802786AC.v, a);
    a = PPC_FMULS(a, lbl_80278520.v);
    k = PPC_FMULS(d, PPC_FRSP(msl_tan((f64)a)));
    k = PPC_FMULS(lbl_80278688.v, k);
    k = PPC_FMULS(lbl_802786F0.v, k);
    PSQUATScale((void*)right, (void*)right, PPC_FMULS(k, -dx));
    PSQUATScale((void*)up, (void*)up, PPC_FMULS(k, dy));
    PSVECAdd(CAM_AT(c), (void*)right, CAM_AT(c));
    PSVECAdd(CAM_AT(c), (void*)up, CAM_AT(c));
    PSVECAdd(CAM_EYE(c), (void*)right, CAM_EYE(c));
    PSVECAdd(CAM_EYE(c), (void*)up, CAM_EYE(c));
}

/* campo de visión: con y ≠ 0 (fcmpu), +0xD4 += 2·(int)((65536/360)·(0.5·-y)), acotado a [0x444, 0xE38E] (cmpw); x no
 * se lee */
void fn_8002943C(void* cam, f32 x, f32 y) {
    u8* c = cam;
    f32 k;

    (void)x;
    if (y == lbl_802784F0.v) return;
    k = PPC_FMULS(lbl_80278520.v, -y);
    k = PPC_FMULS(lbl_80278548.v, k);
    U32AT(c, 0xD4) = U32AT(c, 0xD4) + ((u32)PPC_FCTIWZ(k) << 1);
    if (S32AT(c, 0xD4) < 0x444) S32AT(c, 0xD4) = 0x444;
    if (S32AT(c, 0xD4) > 0xE38E) S32AT(c, 0xD4) = 0xE38E;
}

/* acercar/alejar: con y ≠ 0, ojo = objetivo - dirección·distancia·(1 - 0.05·y) (fnmsubs); x no se lee */
void fn_800294B0(void* cam, f32 x, f32 y) {
    u8* c = cam;
    gf32 v[3] = {{0}};   /* sp+0x8 */
    f32 d;

    (void)x;
    if (y == lbl_802784F0.v) return;
    fn_8002991C(c, (void*)v);
    d = fn_800298E4(c);
    PSQUATScale((void*)v, (void*)v, PPC_FMULS(d, PPC_FNMSUBS(lbl_80278544.v, y, lbl_80278514.v)));
    PSVECSubtract(CAM_AT(c), (void*)v, CAM_EYE(c));
}

/* órbita: con x o y ≠ 0, la dirección gira alrededor de arriba × dirección por 2·y grados (recortados para que el
 * ángulo con la vertical, 57.3·acos(dirección · (0, 1, 0)), quede en [1, 179]; fcmpo: un NaN no recorta) y después
 * alrededor de (0, 1, 0) por 2·x grados; ojo = objetivo - dirección·distancia */
void fn_80029534(void* cam, f32 x, f32 y) {
    u8* c = cam;
    gf32 up[3], ax[3] = {{0}}, dir[3] = {{0}}, m[12] = {{0}};   /* sp+0x8, sp+0x14, sp+0x20 y sp+0x2C */
    f32 a, s, d;

    up[0].v = ((gf32*)lbl_801FE2A0)[0].v;   /* (0, 1, 0), copiado con lwz/stw */
    up[1].v = ((gf32*)lbl_801FE2A0)[1].v;
    up[2].v = ((gf32*)lbl_801FE2A0)[2].v;
    if (!(x != lbl_802784F0.v || y != lbl_802784F0.v)) return;
    fn_8002991C(c, (void*)dir);
    a = PPC_FRSP(msl_acos((f64)PSQUATDotProduct((void*)dir, (void*)up)));
    a = PPC_FMULS(lbl_802786F4.v, a);
    y = PPC_FMULS(lbl_80278688.v, y);
    s = PPC_FADDS(a, y);
    if (s > lbl_802786F8.v) y = PPC_FSUBS(lbl_802786F8.v, a);
    s = PPC_FADDS(a, y);
    if (s < lbl_80278514.v) y = PPC_FSUBS(lbl_80278514.v, a);
    PSVECCrossProduct((void*)up, (void*)dir, (void*)ax);
    PSVECNormalize((void*)ax, (void*)ax);
    PSMTXRotAxisRad((f32*)(void*)m, (void*)ax, PPC_FMULS(lbl_802786AC.v, y));
    PSMTXMultVec((f32*)(void*)m, (void*)dir, (void*)dir);
    d = fn_800298E4(c);
    PSMTXRotAxisRad((f32*)(void*)m, (void*)up, PPC_FMULS(lbl_802786AC.v, PPC_FMULS(lbl_80278688.v, x)));
    PSMTXMultVec((f32*)(void*)m, (void*)dir, (void*)dir);
    PSQUATScale((void*)dir, (void*)dir, d);
    PSVECSubtract(CAM_AT(c), (void*)dir, CAM_EYE(c));
}

/* derecha de la vista: normalizar(arriba × dirección) */
void fn_800296A8(void* cam, void* out) {
    gf32 dir[3] = {{0}}, up[3] = {{0}};   /* sp+0x8 y sp+0x14 */

    fn_8002991C(cam, (void*)dir);
    fn_8002970C(cam, (void*)up);
    PSVECCrossProduct((void*)up, (void*)dir, out);
    PSVECNormalize(out, out);
}

/* arriba de la vista: el vector perpendicular a la dirección d en el plano vertical que la contiene (si 1 - |d.y| <
 * 0.0001 en doble, en el plano de x: (h, -d.x·d.y/h, -d.x·d.z/h) con h = |(d.y, d.z)|; si no, (-d.y·d.x/h, h,
 * -d.y·d.z/h) con h = |(d.x, d.z)|), girado -(+0x40) radianes alrededor de d y normalizado */
void fn_8002970C(void* cam, void* out) {
    u8* c = cam;
    gf32 r[3] = {{0}}, u[3], d[3] = {{0}}, m[12] = {{0}};   /* sp+0x10, sp+0x1C, sp+0x28 y sp+0x34 */
    f32 h, q;

    fn_8002991C(c, (void*)d);
    if (lbl_80278690.v - (f64)fabsf(d[1].v) < lbl_80278700.v) {
        h = cam_free_sqrtf(PPC_FADDS(PPC_FMULS(d[1].v, d[1].v), PPC_FMULS(d[2].v, d[2].v)));
        u[0].v = h;
        q = PPC_FDIVS(-d[0].v, h);
        u[1].v = PPC_FMULS(d[1].v, q);
        u[2].v = PPC_FMULS(d[2].v, q);
    } else {
        h = cam_free_sqrtf(PPC_FADDS(PPC_FMULS(d[0].v, d[0].v), PPC_FMULS(d[2].v, d[2].v)));
        u[1].v = h;
        q = PPC_FDIVS(-d[1].v, h);
        u[0].v = PPC_FMULS(d[0].v, q);
        u[2].v = PPC_FMULS(d[2].v, q);
    }
    PSMTXRotAxisRad((f32*)(void*)m, (void*)d, (f32)(s32)(0u - U32AT(c, 0x40)));
    PSMTXMultVecSR((f32*)(void*)m, (void*)u, (void*)r);
    PSVECNormalize((void*)r, out);
}

/* distancia del ojo al objetivo */
f32 fn_800298E4(void* cam) {
    gf32 v[3] = {{0}};   /* sp+0x8 */

    PSVECSubtract(CAM_AT(cam), CAM_EYE(cam), (void*)v);
    return PSVECMag((void*)v);
}

/* dirección de la vista: normalizar(objetivo - ojo) */
void fn_8002991C(void* cam, void* out) {
    PSVECSubtract(CAM_AT(cam), CAM_EYE(cam), out);
    PSVECNormalize(out, out);
}
#undef CAM_EYE
#undef CAM_AT

/* RKO (30/10/26 08:51) — T5.79 (P4): fn_8001F834 y fn_8002009C, desde el asm (las llaman fn_8001EC94 y fn_8001FC74: grupo 0x22 de la VM,
 * cámaras de me/camera00-01.seq y ru/f_camera.seq). */
extern const gf64 lbl_80278560;   /* 45.0 */
extern const gf64 lbl_80278570;   /* 30.0 */
extern const gf32 lbl_80278578;   /* 0.0001 */
extern const gf32 lbl_8027857C;   /* 3640.0 */
extern const gf32 lbl_80278580;   /* 14564.0 */

/* fn_8001F834(cobj, pos, tar, cam, a, b, k): como fn_8001FA8C (ojo e interés hacia pos/tar con k, sin FMA; ojo.y += 0,01 si
 * coinciden; roll += k·(a·2π/65536 − roll)), pero el fov sale de la distancia pos-tar: > 45 (en doble) → 0x471C; si no,
 * t = (dist − 15)/30 en doble con frsp, como poco 0,0001, y fctiwz(14564·t + 3640); fov += k·((b'/2)·360/65536 − fov).
 * No lee cam ni b (r6, r8). */
void fn_8001F834(void* cobj, void* pos, void* tar, void* cam, s32 a, s32 b, f32 k) {
    gf32* p = (gf32*)pos;
    gf32* t = (gf32*)tar;
    gf32 e[3];                 /* sp+0x14 */
    gf32 in[3];                /* sp+0x20 */
    f32 r, d;
    s32 f, i;

    (void)cam;
    (void)b;
    HSD_CObjGetEyePosition(cobj, (void*)e);
    for (i = 0; i < 3; i++) e[i].v = PPC_FADDS(e[i].v, PPC_FMULS(PPC_FSUBS(p[i].v, e[i].v), k));
    HSD_CObjGetInterest(cobj, (void*)in);
    for (i = 0; i < 3; i++) in[i].v = PPC_FADDS(in[i].v, PPC_FMULS(PPC_FSUBS(t[i].v, in[i].v), k));
    if (e[0].v == in[0].v && e[1].v == in[1].v && e[2].v == in[2].v) { /* fcmpu + bne: con NaN no se toca */
        e[1].v = PPC_FRSP((f64)e[1].v + lbl_80278550.v);
    }
    HSD_CObjSetEyePosition(cobj, (void*)e);
    HSD_CObjSetInterest(cobj, (void*)in);
    r = HSD_CObjGetRoll(cobj);
    HSD_CObjSetRoll(cobj, PPC_FMADDS(k, PPC_FMSUBS(lbl_80278558.v, (f32)a, r), r));
    d = PSVECDistance(pos, tar);
    if ((f64)d > lbl_80278560.v) { /* fcmpo + ble: con NaN, la otra rama */
        f = 0x471C;
    } else {
        f32 u = PPC_FRSP(((f64)d - lbl_80278568.v) / lbl_80278570.v);

        if (u < lbl_80278578.v) u = lbl_80278578.v; /* fcmpo + bge: con NaN no se toca */
        f = PPC_FCTIWZ(PPC_FMADDS(lbl_80278580.v, u, lbl_8027857C.v));
    }
    r = HSD_CObjGetFov(cobj);
    HSD_CObjSetFov(cobj, PPC_FMADDS(k, PPC_FMSUBS(lbl_80278538.v, (f32)(f / 2), r), r));
}

/* fn_8002009C(cam): con el personaje cam+0x24, cam+0xE4-+0xEC = traslación de mundo (+0x50/+0x60/+0x70) del JObj en +0x4A7C de
 * su modelo (+0x110 → +0x3C) y cam+0xF0-+0xF8 la del de +0x49C8 (la cadena se relee, como el asm) */
void fn_8002009C(void* cam) {
    u8* c = (u8*)cam;
    u32 ch = U32AT(c, 0x24);
    u8* j;

    if (ch == 0) return;
    j = DP(u8, U32AT(DP(u8, U32AT(DP(u8, U32AT(DP(u8, ch), 0x110)), 0x3C)), 0x4A7C));
    F32AT(c, 0xE4) = F32AT(j, 0x50);
    F32AT(c, 0xE8) = F32AT(j, 0x60);
    F32AT(c, 0xEC) = F32AT(j, 0x70);
    j = DP(u8, U32AT(DP(u8, U32AT(DP(u8, U32AT(DP(u8, ch), 0x110)), 0x3C)), 0x49C8));
    F32AT(c, 0xF0) = F32AT(j, 0x50);
    F32AT(c, 0xF4) = F32AT(j, 0x60);
    F32AT(c, 0xF8) = F32AT(j, 0x70);
}

/* RKO (30/10/26 08:53) — T5.79 (P4): fn_80024530(cam, x, n), volcado de depuración de la cámara n (solo si cam+0x10 = n; no lee x),
 * desde el asm: «CAM NO», los huesos +0x1C/+0x20, los ejes de la matriz +0x21C (fn_8007C2C8, escala 5) y, con los bits 1 y
 * 0x10 de cam+0x50, los segmentos (fn_8007F378, vectores en la pila) de la posición +0x120 y el objetivo +0x150 (o +0x15C y
 * +0xF0) hasta el interés +0x228/+0x238/+0x248, con los ángulos de la dirección (MATH_80012878_ y MATH_vec_zx_atan2 sobre el
 * vector normalizado; con el bit 8, girado por la traspuesta de +0x21C) y la distancia; al final FLAG, ANG (+0xD4) y ROLL
 * (+0x40). Formatos en lbl_801FE2A0 (+0xE4…+0x180). */
u32 fn_8007F378(void* v, void* v2, u32 c0, u32 c1, s32 n, s32 flags);   /* code_8007a850.c */
void fn_8007C2C8(s32 a, f32* m, f32 s);                                 /* code_8007a850.c */
void PSMTXTranspose(const f32* src, f32* xpose);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
s32 MATH_80012878_(void* v);                                            /* math.c */
s32 MATH_vec_zx_atan2(void* v);                                         /* math.c */

/* segmento de (c+a) a (c+0x228, c+0x238, c+0x248) con el color k en los dos extremos (n = 0xC, flags 0x17) */
static void cam24530_seg(u8* c, u32 a, u32 k) {
    gf32 p[3];                 /* sp+0x2C */
    gf32 q[3];                 /* sp+0x20 */

    p[0].v = F32AT(c, a);
    p[1].v = F32AT(c, a + 4);
    p[2].v = F32AT(c, a + 8);
    q[0].v = F32AT(c, 0x228);
    q[1].v = F32AT(c, 0x238);
    q[2].v = F32AT(c, 0x248);
    fn_8007F378((void*)p, (void*)q, k, k, 0xC, 0x17);
}

/* dirección (c+a) − interés normalizada (si su módulo es 0, x += 0,00001 antes), con el bit 8 de +0x50 girada por la
 * traspuesta de +0x21C, y su línea «ANG DIR DIST» (−360/65536·elevación, −360/65536·rumbo, 10·módulo sin normalizar) */
static void cam24530_dir(u8* c, char* t, u32 a) {
    gf32 v[3];
    gf32 mt[12];
    f32 m, mm, k;
    s32 e, h;

    v[0].v = PPC_FSUBS(F32AT(c, a), F32AT(c, 0x228));
    v[1].v = PPC_FSUBS(F32AT(c, a + 4), F32AT(c, 0x238));
    v[2].v = PPC_FSUBS(F32AT(c, a + 8), F32AT(c, 0x248));
    m = PSVECMag((void*)v);
    mm = PSVECMag((void*)v);
    if (lbl_802784F0.v == mm) { /* fcmpu + beq: con NaN se normaliza sin sumar */
        v[0].v = PPC_FADDS(v[0].v, lbl_8027851C.v);
        mm = PSVECMag((void*)v);
    }
    k = PPC_FDIVS(lbl_80278514.v, mm);
    v[0].v = PPC_FMULS(v[0].v, k);
    v[1].v = PPC_FMULS(v[1].v, k);
    v[2].v = PPC_FMULS(v[2].v, k);
    if (U32AT(c, 0x50) & 8) {
        PSMTXTranspose((const f32*)(void*)(c + 0x21C), (f32*)(void*)mt);
        PSMTXMultVecSR((const f32*)(void*)mt, (void*)v, (void*)v);
    }
    e = MATH_80012878_((void*)v);
    h = MATH_vec_zx_atan2((void*)v);
    GLIB_DPrintf(t + 0x120, (f64)-PPC_FMULS(lbl_80278538.v, (f32)e), (f64)-PPC_FMULS(lbl_80278538.v, (f32)h),
                 (f64)PPC_FMULS(lbl_802784FC.v, m));
}

void fn_80024530(void* cam, u32 x, s32 n) {
    u8* c = (u8*)cam;
    char* t = (char*)lbl_801FE2A0;

    (void)x;
    if (n != S32AT(c, 0x10)) return;
    GLIB_DPrintf(t + 0xE4, n);
    GLIB_DPrintf(t + 0xF0, S32AT(c, 0x1C), S32AT(c, 0x20));
    fn_8007C2C8(0, (f32*)(void*)(c + 0x21C), lbl_802785B4.v);
    if (U32AT(c, 0x50) & 1) {
        gf32 p[3];             /* sp+0x2C */
        gf32 q[3];             /* sp+0x20 */

        p[0].v = F32AT(c, 0x120);
        p[1].v = F32AT(c, 0x124);
        p[2].v = F32AT(c, 0x128);
        q[0].v = F32AT(c, 0x150);
        q[1].v = F32AT(c, 0x154);
        q[2].v = F32AT(c, 0x158);
        fn_8007F378((void*)p, (void*)q, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xC, 0x17);
        cam24530_seg(c, 0x120, 0x808080FFu);
        cam24530_seg(c, 0x150, 0x808080FFu);
        GLIB_DPrintf(t + 0xFC, (f64)-F32AT(c, 0x180), (f64)-F32AT(c, 0x184), (f64)PPC_FMULS(lbl_802784FC.v, F32AT(c, 0x188)));
        cam24530_dir(c, t, 0xE4);
    }
    if (U32AT(c, 0x50) & 0x10) {
        cam24530_seg(c, 0x15C, 0x808000FFu);
        cam24530_seg(c, 0xF0, 0x808000FFu);
        GLIB_DPrintf(t + 0x144, (f64)-F32AT(c, 0x18C), (f64)-F32AT(c, 0x190), (f64)PPC_FMULS(lbl_802784FC.v, F32AT(c, 0x194)));
        cam24530_dir(c, t, 0xF0);
    }
    GLIB_DPrintf(t + 0x168, U32AT(c, 0x0));
    GLIB_DPrintf(t + 0x174, (f64)PPC_FMULS(lbl_80278538.v, (f32)S32AT(c, 0xD4)));
    GLIB_DPrintf(t + 0x180, (f64)PPC_FMULS(lbl_80278538.v, (f32)S32AT(c, 0x40)));
}

/* RKO (30/10/26 08:55) — T5.79 (P4): fn_80022CBC, cámara de los modos 0xA/0xB (GameCfg+0x14; el único llamador, fn_8001FC74, solo la
 * llama ahí, con la cámara en el modo 1 o 2), desde el asm; gemela de fn_80021D48. Los dos personajes son cam+0xA4/+0xA8 (0xA)
 * o GameCfg+0x208/+0x4C4 (0xB); con otro valor el asm usaría r30/r29 del llamador (inalcanzable): aquí NULL, como el arnés.
 * - Altura del suelo (fn_80024168), fn_8002432C y sus puntos (fn_800241D4; si no hay ninguno, nada); las alturas, como poco
 *   la del suelo (cam_clamp_y).
 * - Centro = p2 + k·(p1 − p2) con k = 0,7 (flag 0x200), 0,95 (0x20000), 0,3 (0x400), 0,05 (0x40000) o 0,5 → +0xF0.
 * - Modo de cámara 1: cada 10 s de partida (GameCfg+0x221C → +0x14 frames: (t/60) % 20 ≤ 9 o no) el centro se adelanta en
 *   xz hacia el otro personaje, (|centro − p|xz + 15) por la dirección normalizada (PSVECNormalize); modo 2: +0x48 += 0x5B.
 * - Eje lateral (+0xD8) como fn_80021D48 (el de antes si están cerca, < 5, o con 0x100; si no, arriba × dirección y el
 *   flag 0x40 si gira mucho), giro por +0x48 o ±0x2AAA/±0x5555, y escala 15 + d (como poco 35 y 8 + 1,55·|altura|),
 *   × 0,7 en el modo 1 o × +0x30 en el 2, y × +0x34 con 0x600 → +0xE4; ajustes de altura de +0xE8/+0xF4 (0,3·(e − 35) y
 *   0,35·(h − 12,5 − 5), como mucho 20, con 0,85) suavizados con +0x38/+0x3C y − 1,6; al final, el flag 0x800000. */
extern const gf32 lbl_80278588;   /* 0.7 */
extern const gf32 lbl_8027858C;   /* 0.95 */
void PSVECNormalize(const void* s, void* d);

/* v normalizado como el asm en línea (PSVECMag; con módulo 0, x += 0,00001 y otra vez), sin FMA y con el NaN de frA */
static void cam22cbc_norm(gf32* v) {
    f32 m = PSVECMag((void*)v);
    f32 k;

    if (lbl_802784F0.v == m) { /* fcmpu + beq: con NaN se normaliza sin sumar */
        v[0].v = PPC_FADDS(v[0].v, lbl_8027851C.v);
        m = PSVECMag((void*)v);
    }
    k = PPC_FDIVS(lbl_80278514.v, m);
    v[0].v = PPC_FMULS(v[0].v, k);
    v[1].v = PPC_FMULS(v[1].v, k);
    v[2].v = PPC_FMULS(v[2].v, k);
}

/* modo de cámara 1: el centro se adelanta en xz desde «de» hacia «a» */
static void cam22cbc_lead(gf32* ctr, const gf32* a, const gf32* de) {
    gf32 d[3];                 /* sp+0x20 */
    gf32 v[3];                 /* sp+0x14 o sp+0x8 */
    f32 s;

    d[0].v = PPC_FSUBS(a[0].v, de[0].v);
    d[1].v = PPC_FSUBS(a[1].v, de[1].v);
    d[2].v = PPC_FSUBS(a[2].v, de[2].v);
    PSVECNormalize((void*)d, (void*)d);
    v[0].v = PPC_FSUBS(ctr[0].v, a[0].v);
    v[1].v = lbl_802784F0.v;
    v[2].v = PPC_FSUBS(ctr[2].v, a[2].v);
    s = PPC_FRSP((f64)PSVECMag((void*)v) + lbl_80278568.v);
    ctr[0].v = PPC_FADDS(ctr[0].v, PPC_FMULS(d[0].v, s));
    ctr[2].v = PPC_FADDS(ctr[2].v, PPC_FMULS(d[2].v, s));
}

void fn_80022CBC(void* cam) {
    u8* c = (u8*)cam;
    u8* c1 = NULL;             /* r30 */
    u8* c2 = NULL;             /* r29 */
    gf32 ax[3];                /* sp+0x2C */
    gf32 up[3];                /* sp+0x38 */
    gf32 dv[3];                /* sp+0x44 */
    gf32 ctr[3];               /* sp+0x50 */
    gf32 p2[3];                /* sp+0x5C */
    gf32 p1[3];                /* sp+0x68 */
    gf32 rot[12];              /* sp+0x74 */
    f32 f28, f29, f30, f31, k, f3, f6;
    s32 mode = S32AT(lbl_802261D8, 0x14);
    u32 fl;
    s32 r5, i;

    if (mode == 0xA) {
        c1 = DP(u8, U32AT(c, 0xA4));
        c2 = DP(u8, U32AT(c, 0xA8));
    } else if (mode == 0xB) {
        c1 = DP(u8, U32AT(lbl_802261D8, 0x208));
        c2 = DP(u8, U32AT(lbl_802261D8, 0x4C4));
    }
    f30 = fn_80024168(c, c1, c2);
    fn_8002432C(c, c1, c2);
    {
        s32 a = fn_800241D4(c, c1, (void*)p1);
        s32 b = fn_800241D4(c, c2, (void*)p2);

        if (a == 0 && b == 0) return;
    }
    cam_clamp_y(p1, p2, f30);
    fl = U32AT(c, 0x0);
    if (fl & 0x200) k = lbl_80278588.v;
    else if (fl & 0x20000) k = lbl_8027858C.v;
    else if (fl & 0x400) k = lbl_80278540.v;
    else if (fl & 0x40000) k = lbl_80278544.v;
    else k = lbl_80278520.v;
    for (i = 0; i < 3; i++) ctr[i].v = PPC_FMADDS(k, PPC_FSUBS(p1[i].v, p2[i].v), p2[i].v);
    F32AT(c, 0xF0) = ctr[0].v;
    F32AT(c, 0xF4) = ctr[1].v;
    F32AT(c, 0xF8) = ctr[2].v;
    switch (S32AT(c, 0x14)) {
    case 1: {
        s32 t = S32AT(DP(u8, U32AT(lbl_802261D8, 0x221C)), 0x14) / 60;

        if (t % 20 <= 9) cam22cbc_lead(ctr, p2, p1);
        else cam22cbc_lead(ctr, p1, p2);
        break;
    }
    case 2:
        S32AT(c, 0x48) = (s32)((u32)S32AT(c, 0x48) + 0x5B);
        break;
    default:
        break;
    }
    up[0].v = lbl_802784F0.v;
    up[1].v = lbl_80278514.v;
    up[2].v = lbl_802784F0.v;
    dv[0].v = PPC_FSUBS(p1[0].v, p2[0].v);
    dv[1].v = lbl_802784F0.v;
    dv[2].v = PPC_FSUBS(p1[2].v, p2[2].v);
    f31 = PSVECMag((void*)dv);
    if (p1[1].v > p2[1].v) { /* fcmpo + ble: con NaN, la de p2 */
        f29 = PPC_FSUBS(p1[1].v, f30);
    } else {
        f29 = PPC_FSUBS(p2[1].v, f30);
    }
    f28 = PPC_FMULS(lbl_80278618.v, PPC_FRSP(fabs((f64)f29)));
    /* eje lateral */
    for (i = 0; i < 3; i++) dv[i].v = PPC_FSUBS(p1[i].v, p2[i].v);
    if ((f64)f31 < lbl_802785A8.v || (U32AT(c, 0x0) & 0x100)) { /* fcmpo + blt: con NaN, mira el flag */
        cam22cbc_norm(dv);
        ax[0].v = F32AT(c, 0xD8);
        ax[1].v = F32AT(c, 0xDC);
        ax[2].v = F32AT(c, 0xE0);
    } else {
        f32 dot;

        cam22cbc_norm(dv);
        ax[0].v = PPC_FMSUBS(up[1].v, dv[2].v, PPC_FMULS(up[2].v, dv[1].v));
        ax[2].v = PPC_FMSUBS(up[0].v, dv[1].v, PPC_FMULS(up[1].v, dv[0].v));
        ax[1].v = PPC_FMSUBS(up[2].v, dv[0].v, PPC_FMULS(up[0].v, dv[2].v));
        cam22cbc_norm(ax);
        dot = PPC_FMADDS(F32AT(c, 0xE0), ax[2].v,
                         PPC_FMADDS(F32AT(c, 0xD8), ax[0].v, PPC_FMULS(F32AT(c, 0xDC), ax[1].v)));
        if (dot < lbl_802785B0.v) U32AT(c, 0x0) = U32AT(c, 0x0) ^ 0x40; /* fcmpo + bge: con NaN no */
    }
    F32AT(c, 0xD8) = ax[0].v;
    F32AT(c, 0xDC) = ax[1].v;
    F32AT(c, 0xE0) = ax[2].v;
    if (U32AT(c, 0x0) & 0x40) {
        for (i = 0; i < 3; i++) ax[i].v = PPC_FMULS(ax[i].v, lbl_80278510.v);
    }
    fl = U32AT(c, 0x0);
    r5 = S32AT(c, 0x48);
    if (fl & 0x40200) r5 = (fl & 0x800) ? 0x5555 : 0x2AAA;
    if (fl & 0x20400) r5 = (fl & 0x800) ? -0x5555 : -0x2AAA;
    if (r5 != 0) {
        PSMTXRotTrig((f32*)rot, 0x59, CAM_SIN(r5), CAM_COS(r5));
        PSMTXMultVec((f32*)rot, (void*)ax, (void*)ax);
    }
    if (lbl_80222FB0.v == 0 && S32AT(c, 0x4C) != 0) {
        S32AT(c, 0x48) = (s32)((u32)S32AT(c, 0x48) + (u32)S32AT(c, 0x4C));
    }
    /* distancia: 15 + d con mínimos */
    f3 = PPC_FRSP(lbl_80278568.v + (f64)f31);
    if ((f64)f3 < lbl_802785C8.v) f3 = lbl_802785C0.v; /* fcmpo + bge: con NaN no */
    {
        f64 h = lbl_802785D0.v + (f64)f28;

        if ((f64)f3 < h) f3 = PPC_FRSP(h);
    }
    f6 = f3;
    switch (S32AT(c, 0x14)) {
    case 1:
        f3 = PPC_FMULS(f3, lbl_80278588.v);
        break;
    case 2:
        f3 = PPC_FMULS(f3, F32AT(c, 0x30));
        break;
    default:
        break;
    }
    if (U32AT(c, 0x0) & 0x600) f3 = PPC_FMULS(f3, F32AT(c, 0x34));
    for (i = 0; i < 3; i++) ax[i].v = PPC_FMULS(ax[i].v, f3);
    F32AT(c, 0xE4) = PPC_FADDS(ax[0].v, ctr[0].v);
    F32AT(c, 0xE8) = PPC_FADDS(ax[1].v, ctr[1].v);
    F32AT(c, 0xEC) = PPC_FADDS(ax[2].v, ctr[2].v);
    if ((f64)f6 > lbl_802785C8.v) { /* fcmpo + ble: con NaN no */
        f32 f1 = PPC_FRSP(lbl_80278630.v * ((f64)f6 - lbl_802785C8.v));

        F32AT(c, 0xE8) = PPC_FADDS(F32AT(c, 0xE8), f1);
        F32AT(c, 0xF4) = PPC_FADDS(F32AT(c, 0xF4), f1);
    }
    f29 = PPC_FRSP((f64)f29 - lbl_802785E8.v);
    if ((f64)f29 > lbl_802785A8.v) { /* fcmpo + ble: con NaN no */
        f32 f2 = PPC_FRSP(lbl_80278648.v * ((f64)f29 - lbl_802785A8.v));

        if ((f64)f2 > lbl_80278600.v) f2 = lbl_802785F8.v;
        F32AT(c, 0xE8) = PPC_FADDS(F32AT(c, 0xE8), f2);
        F32AT(c, 0xF4) = PPC_FNMSUBS(lbl_8027862C.v, f2, F32AT(c, 0xF4));
    }
    F32AT(c, 0xE8) = PPC_FRSP((f64)PPC_FMADDS(F32AT(c, 0x38), PPC_FSUBS(F32AT(c, 0xE8), f30), f30) - lbl_80278610.v);
    F32AT(c, 0xF4) = PPC_FRSP((f64)PPC_FMADDS(F32AT(c, 0x3C), PPC_FSUBS(F32AT(c, 0xF4), f30), f30) - lbl_80278610.v);
    U32AT(c, 0x0) = U32AT(c, 0x0) | 0x800000;
}

/* RKO (16/11/26 17:24) — T8.6 (B): la partida entre la tarjeta y el juego, desde el asm (las tres primeras funciones del trozo). El búfer
 * de la partida es lbl_80224B58 (0x166C B que van a la tarjeta): +0x20 la marca de «cambiada» del autoguardado, +0x24 el bloque de
 * opciones y menú lbl_802233A8 (0x84 B) y +0xA8 la partida lbl_802231E8 (0x1C0 B). Los 16 primeros bytes se comparan con la clave
 * NOT de lbl_80276950 («NAR20020226V000J» en G4NJDA) y se borran al cargar. */
#include <string.h>
extern u8 lbl_802231E8[];           /* partida (desbloqueos, opciones, banderas) */
extern gu32 lbl_80276950;           /* .sdata: puntero a la clave de 16 B */
void fn_8000B154(void* save);       /* save_data.c */
void fn_8000B0EC(void* p);          /* save_data.c */
void save_data_process(void* buf);
void fn_8001B5C8(void);
void fn_8001B6CC(void);

/* aplica una partida leída: buf → lbl_80224B58 (el único llamador, save_data_process_if_found, pasa el propio lbl_80224B58: memmove,
 * que con origen = destino deja lo mismo que el memcpy de MSL), su partida y su bloque de opciones a sus sitios, +0x20 = 0, las opciones
 * a los mandos y al sonido (fn_8000B154), el cursor de menú por defecto (fn_8000B0EC) con el nivel de depuración a 0 y la clave
 * (fn_8001B5C8) */
/* lbl_802233A8 está declarado aquí como gs16 (el nivel de depuración, su primer campo) y se copia entero (0x84 B): GCC avisa de
 * -Warray-bounds y -Wstringop-* en falso */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wstringop-overflow"
#pragma GCC diagnostic ignored "-Wstringop-overread"
void save_data_process(void* buf) {
    memmove(lbl_80224B58, buf, 0x166C);
    memcpy(lbl_802231E8, lbl_80224B58 + 0xA8, 0x1C0);
    memcpy((void*)&lbl_802233A8, lbl_80224B58 + 0x24, 0x84);
    U32AT(lbl_80224B58, 0x20) = 0;
    fn_8000B154(lbl_802231E8);
    fn_8000B0EC((void*)&lbl_802233A8);
    lbl_802233A8.v = 0;
    fn_8001B5C8();
}

/* si los 16 primeros bytes de la partida son la clave negada byte a byte, nivel de depuración 1 (lbl_802233A8 +0); después los borra */
void fn_8001B5C8(void) {
    const u8* k = DP(u8, lbl_80276950.v);
    u8* b = lbl_80224B58;
    s32 n;

    for (n = 0; n < 16; n++) {
        if (b[n] != (u8)~k[n]) break;
    }
    if (n == 0x10) lbl_802233A8.v = 1;
    for (n = 0; n < 16; n++) b[n] = 0;
}

/* lo contrario antes de guardar: la partida y el bloque de opciones al búfer (el asm deja r3 = lbl_80224B58; ningún llamador lo usa) */
void fn_8001B6CC(void) {
    memcpy(lbl_80224B58 + 0xA8, lbl_802231E8, 0x1C0);
    memcpy(lbl_80224B58 + 0x24, (void*)&lbl_802233A8, 0x84);
}
#pragma GCC diagnostic pop
#endif
