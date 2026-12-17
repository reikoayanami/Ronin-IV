/* RKO (04/10/26 08:54) — T5.53: game/code_8010a6ac.c (0x8010A6AC-0x80114B74, G4NJDA; primer tramo del hueco entre eft_proj.c y PPCArch.c, que llega a 0x80164DE8; sin parches de SCON4 en el tramo; decomp propio desde el asm de GNT4): proyectiles y gráficos de golpes (update_projectiles, return_FLOAT_802773d0/d4, show_atk_hit_gfx, slow_slice_hit_gfx, show_character_specific_gfx y vecinas, 105 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void GXBegin();
void GXClearVtxDesc();
void GXLoadPosMtxImm();
void GXSetAlphaCompare();
void GXSetAlphaUpdate();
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
void GXSetVtxAttrFmt();
void GXSetVtxDesc();
void GXSetZCompLoc();
void GXSetZMode();
void HSD_CObjGetCurrent();
void HSD_CObjGetViewingMtx();
void HSD_JObjAnimAll();
void HSD_JObjCheckDependAll();
void HSD_JObjSetMtxDirtySub();
void HSD_JObjSetupMatrixSub();
void HSD_JObjWalkTree();
void HSD_Rand();
void HSD_StateInvalidate();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXRotTrig();
void PSMTXTrans();
void PSVECDistance();
void PSVECMag();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskSendMsgTOT();
void __assert();
void cos();
void fn_8000AB50();
void fn_80014F24();
void fn_80014FBC();
void fn_8001E990();
void fn_80042254();
void fn_8004F234();
void fn_8004F550();
void fn_8004F570();
void fn_8005D350();
void fn_80062090();
void fn_800676DC();
void fn_800878EC();
void fn_80087A28();
void fn_80087A3C();
void fn_8009FD8C();
void fn_800A0198();
void fn_800A02A8();
void fn_800E413C();
void fn_800E417C();
void fn_80104868();
void fn_80107314();
void fn_801080FC();
void fn_80109300();
void fn_801093B8();
void fn_8011B654();
void fn_80124E34();
void fn_801337B8();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
void fog_disable();
void get_disable_water();
void get_projectiles();
void heal_chr();
extern u8 lbl_80203404[];
extern u8 lbl_80203560[];
extern u8 lbl_802135C8[];
extern u8 lbl_80213670[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80243688[];
extern u8 lbl_802436B8[];
extern u8 lbl_802436D0[];
extern u8 lbl_80243700[];
extern u8 lbl_80243720[];
extern u8 lbl_802437B0[];
extern u8 lbl_80243840[];
extern u8 lbl_80243A50[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802773BC[4];
extern u8 lbl_802773C8[2];
extern u8 lbl_802773CC[4];
extern u8 lbl_802773D0[4];
extern u8 lbl_802773D4[4];
extern u8 lbl_802773D8[8];
extern u8 lbl_802773E0[8];
extern u8 lbl_802773E8[4];
extern u8 lbl_802773EC[4];
extern u8 lbl_80277418[4];
extern const gf32 lbl_8027A2F0;
extern const gf64 lbl_8027A328;
extern const gf32 lbl_8027A330;
extern const gf32 lbl_8027A334;
extern const gf32 lbl_8027A338;
extern const gf32 lbl_8027A33C;
extern const gf32 lbl_8027A340;
extern const gf32 lbl_8027A344;
extern const gf32 lbl_8027A348;
extern const gf32 lbl_8027A34C;
extern const gf32 lbl_8027A350;
extern const gf32 lbl_8027A354;
extern const gf64 lbl_8027A358;
extern const gf32 lbl_8027A360;
extern const gf32 lbl_8027A364;
extern const gf32 lbl_8027A368;
extern const gf32 lbl_8027A36C;
extern const gf32 lbl_8027A370;
extern const gf32 lbl_8027A374;
extern const gf32 lbl_8027A378;
extern const gf32 lbl_8027A37C;
extern const gf32 lbl_8027A380;
extern const gf32 lbl_8027A384;
extern const gf32 lbl_8027A388;
extern const gf32 lbl_8027A38C;
extern const gf32 lbl_8027A390;
extern const gf64 lbl_8027A398;
extern const gf64 lbl_8027A3A0;
extern const gf32 lbl_8027A3A8;
extern const gf64 lbl_8027A3B0;
extern const gf32 lbl_8027A3B8;
extern const gf32 lbl_8027A3BC;
extern const gf64 lbl_8027A3C0;
extern const gf32 lbl_8027A3C8;
extern const gf32 lbl_8027A3CC;
extern const gf32 lbl_8027A3D0;
extern const gf32 lbl_8027A3D4;
extern const gf32 lbl_8027A3D8;
extern const gf32 lbl_8027A3DC;
extern const gf32 lbl_8027A3E0;
extern const gf32 lbl_8027A3E4;
extern const gf32 lbl_8027A3E8;
extern const gf64 lbl_8027A3F0;
extern const gf64 lbl_8027A3F8;
extern const gf32 lbl_8027A408;
extern const gf32 lbl_8027A40C;
extern const gf32 lbl_8027A410;
extern const gf32 lbl_8027A414;
extern const gf32 lbl_8027A418;
extern const gf64 lbl_8027A420;
extern const gf64 lbl_8027A428;
extern const gf32 lbl_8027A430;
extern const gf64 lbl_8027A438;
extern const gf64 lbl_8027A440;
extern const u8 lbl_8027A448[7];
extern const u8 lbl_8027A450[5];
extern const gf32 lbl_8027A458;
extern const gf32 lbl_8027A45C;
extern const gf64 lbl_8027A460;
extern const gf32 lbl_8027A468;
extern const gf32 lbl_8027A46C;
extern const gf64 lbl_8027A470;
extern const gf32 lbl_8027A478;
extern const gf32 lbl_8027A47C;
extern const gf64 lbl_8027A480;
extern const gf32 lbl_8027A488;
extern const gf32 lbl_8027A48C;
extern const gf32 lbl_8027A490;
extern const gf64 lbl_8027A498;
extern const gf32 lbl_8027A4A0;
extern const gf32 lbl_8027A4A4;
extern const gf32 lbl_8027A4A8;
extern const gf32 lbl_8027A4AC;
extern const gf32 lbl_8027A4B0;
extern const gf32 lbl_8027A4B4;
extern const gf32 lbl_8027A4B8;
extern const gf32 lbl_8027A4BC;
extern const gf32 lbl_8027A4C0;
extern const gf32 lbl_8027A4C4;
extern const gf64 lbl_8027A4C8;
extern const gf32 lbl_8027A4D0;
extern const gf64 lbl_8027A4D8;
extern const gf32 lbl_8027A4E0;
extern const gf64 lbl_8027A4E8;
extern const gf32 lbl_8027A4F0;
extern const gf32 lbl_8027A4F4;
extern const gf32 lbl_8027A4F8;
extern const gf32 lbl_8027A4FC;
extern const gf32 lbl_8027A500;
extern const gf64 lbl_8027A508;
extern const gf64 lbl_8027A510;
extern const gf64 lbl_8027A518;
extern const gf64 lbl_8027A520;
extern const gf64 lbl_8027A528;
extern const gf32 lbl_8027A530;
extern const gf32 lbl_8027A534;
extern const gf64 lbl_8027A538;
extern const gf64 lbl_8027A540;
extern const gf32 lbl_8027A548;
extern const gf32 lbl_8027A54C;
extern const gf64 lbl_8027A550;
extern const gf64 lbl_8027A558;
extern const gf64 lbl_8027A560;
extern const gf64 lbl_8027A568;
extern const gf32 lbl_8027A570;
extern const gf32 lbl_8027A574;
extern const gf64 lbl_8027A578;
void memset();
void psAddGeneratorAppSRT();
void psCreateGeneratorID();
void sound_queue_add();
void spawn_projectile();
void update_projectile();
void fn_8010A6AC();
void fn_8010B048();
void fn_8010B758();
void fn_8010BDE0();
void fn_8010BE28();
void fn_8010BF54();
void fn_8010C084();
void fn_8010C100();
void fn_8010C448();
void fn_8010C47C();
void fn_8010C4E8();
void fn_8010C5EC();
void fn_8010C9A0();
void fn_8010CA24();
void return_FLOAT_802773d0();
void return_FLOAT_802773d4();
void fn_8010CD0C();
void fn_8010CD14();
void fn_8010D4FC();
void fn_8010D5A0();
void fn_8010D708();
void fn_8010D798();
void fn_8010D7B4();
void fn_8010D7BC();
void fn_8010D864();
void fn_8010D938();
void fn_8010D9F4();
void update_projectiles();
void fn_8010DAF4();
void fn_8010DB34();
void fn_8010EA6C();
void fn_8010EC40();
void fn_8010ED20();
void fn_8010EF74();
void fn_8010F304();
void fn_8010F548();
void fn_8010F57C();
void fn_8010F5A8();
void fn_8010F6D8();
void fn_8010F804();
void fn_8010F870();
void fn_8010F8B8();
void fn_8010FB5C();
void fn_8010FDEC();
void fn_801100B8();
void fn_801101E0();
void fn_80110214();
void fn_80110274();
void fn_801102D4();
void fn_80110360();
void fn_8011048C();
void fn_80110654();
void fn_80110868();
void fn_80110A58();
void fn_80110BD0();
void fn_80110DD0();
void fn_80110EE4();
void fn_80111108();
void fn_80111254();
void fn_80111444();
void fn_801115C4();
void fn_80111648();
void fn_801117BC();
void fn_8011180C();
void fn_80111918();
void fn_801119FC();
void fn_80111BA0();
void fn_80111C80();
void fn_80111E94();
void fn_80112050();
void fn_801120E8();
void fn_8011234C();
void fn_80112524();
void fn_801126C4();
void fn_801127A0();
void fn_801128F4();
void fn_80112CB4();
void fn_80112EFC();
void fn_80112F00();
void fn_80113088();
void fn_801130D0();
void fn_801132AC();
void fn_8011376C();
void show_character_specific_gfx();
void show_character_specific_2_gfx();
void slow_slice_hit_gfx();
void fn_80113F68();
void show_atk_hit_gfx();
void fn_80114794();
void fn_801147AC();
void fn_801147C4();
void fn_801147D8();
void fn_801147EC();
void fn_8011480C();
void fn_8011482C();
void fn_8011484C();
void fn_8011486C();
void fn_8011489C();
void fn_801148CC();
void fn_801148F8();
void fn_801148FC();
void fn_80114958();
void fn_80114A20();
void fn_80114AE4();
void fn_80114B0C();

asm void fn_8010A6AC() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stmw r25, 0xf4(r1)
    mr r26, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    addi r31, r26, 0xc4
    cmpwi r0, 0x32
    beq lbl_8010B028
    bge lbl_8010A710
    cmpwi r0, 0xa
    beq lbl_8010AF88
    bge lbl_8010A704
    cmpwi r0, 0x1
    beq lbl_8010AB48
    bge lbl_8010B028
    cmpwi r0, 0x0
    bge lbl_8010A73C
    b lbl_8010B028
lbl_8010A704:
    cmpwi r0, 0x28
    beq lbl_8010AFAC
    b lbl_8010B028
lbl_8010A710:
    cmpwi r0, 0xef
    beq lbl_8010AFF8
    bge lbl_8010A72C
    cmpwi r0, 0x3c
    beq lbl_8010B028
    blt lbl_8010B028
    b lbl_8010B028
lbl_8010A72C:
    cmpwi r0, 0xf1
    beq lbl_8010B01C
    bge lbl_8010B028
    b lbl_8010B014
lbl_8010A73C:
    lwz r29, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0xb0
    mr r27, r0
    bl PSMTXIdentity
    lis r3, 0x800
    lwz r4, 0x140(r29)
    addi r0, r3, 0x4400
    and. r0, r4, r0
    beq lbl_8010A7B4
    lfs f0, lbl_8027A330(r2)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    li r3, 0xe38
    lfd f1, lbl_8027A328(r2)
    stfs f0, 0x60(r31)
    lfs f2, lbl_8027A334(r2)
    lwz r0, 0x288(r29)
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f31, f2, f0
    b lbl_8010A86C
lbl_8010A7B4:
    lwz r0, 0x288(r29)
    cmpwi r0, 0x14
    ble lbl_8010A7F8
    lfs f0, lbl_8027A338(r2)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    li r3, 0xaaa
    lfd f1, lbl_8027A328(r2)
    stfs f0, 0x60(r31)
    lfs f2, lbl_8027A33C(r2)
    lwz r0, 0x288(r29)
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f31, f2, f0
    b lbl_8010A86C
lbl_8010A7F8:
    cmpwi r0, 0xa
    ble lbl_8010A838
    lfs f0, lbl_8027A340(r2)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    li r3, 0x71c
    lfd f1, lbl_8027A328(r2)
    stfs f0, 0x60(r31)
    lfs f2, lbl_8027A344(r2)
    lwz r0, 0x288(r29)
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f31, f2, f0
    b lbl_8010A86C
lbl_8010A838:
    lfs f0, lbl_8027A348(r2)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    li r3, 0x38e
    lfd f1, lbl_8027A328(r2)
    stfs f0, 0x60(r31)
    lfs f2, lbl_8027A34C(r2)
    lwz r0, 0x288(r29)
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f31, f2, f0
lbl_8010A86C:
    lfs f0, lbl_8027A350(r2)
    fcmpo cr0, f31, f0
    ble lbl_8010A87C
    fmr f31, f0
lbl_8010A87C:
    lwz r0, 0x88c(r29)
    cmpwi r0, 0x2000
    bgt lbl_8010A898
    lfs f1, 0x60(r31)
    lfs f0, lbl_8027A354(r2)
    fmuls f0, f1, f0
    stfs f0, 0x60(r31)
lbl_8010A898:
    addi r0, r3, 0x2
    lwz r3, 0x890(r29)
    srawi r4, r0, 2
    lwz r5, lbl_8027703C(r13)
    addi r0, r4, 0x1000
    neg r25, r3
    rlwinm r4, r4, 2, 16, 29
    addi r3, r1, 0x80
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r5, r4
    lfsx f2, r5, r0
    li r4, 0x58
    bl PSMTXRotTrig
    addi r4, r1, 0xb0
    addi r3, r1, 0x80
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x80
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0xb0
    addi r3, r1, 0x80
    mr r5, r4
    bl PSMTXConcat
    lwz r0, 0x890(r29)
    li r3, 0x0
    lfs f7, 0x1c(r27)
    neg r4, r0
    lfs f0, 0x70(r31)
    addi r0, r4, 0x2
    lfs f8, 0xc(r27)
    srawi r5, r0, 2
    fadds f2, f7, f0
    addi r0, r5, 0x1000
    lwz r6, lbl_8027703C(r13)
    rlwinm r4, r0, 2, 16, 29
    lfs f6, 0x2c(r27)
    rlwinm r0, r5, 2, 16, 29
    lfsx f3, r6, r0
    lfs f0, 0x74(r31)
    fneg f1, f3
    lfsx f4, r6, r4
    fmuls f3, f0, f3
    lfs f5, 0x6c(r31)
    fmuls f0, f0, f4
    stfs f7, 0x18(r1)
    fmadds f3, f5, f4, f3
    stfs f8, 0x14(r1)
    fmadds f0, f5, f1, f0
    stfs f6, 0x1c(r1)
    fadds f1, f8, f3
    fadds f0, f6, f0
    stfs f2, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    bl fn_80062090
    lfd f2, lbl_8027A358(r2)
    lfs f0, 0x18(r1)
    fadd f1, f2, f1
    fcmpo cr0, f0, f1
    bge lbl_8010A9C4
    li r3, 0x0
    bl fn_80062090
    lfd f0, lbl_8027A358(r2)
    fadd f0, f0, f1
    frsp f0, f0
    stfs f0, 0x18(r1)
lbl_8010A9C4:
    lfs f0, 0x14(r1)
    addi r3, r1, 0xb0
    lfs f1, 0x18(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0x1c(r1)
    stfs f1, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r4, 0x3c(r28)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    lwz r3, 0x0(r4)
    lfs f3, lbl_8027A2F0(r2)
    ori r0, r3, 0x20
    lfd f2, lbl_8027A328(r2)
    stw r0, 0x0(r4)
    lwz r0, 0x890(r29)
    lwz r4, lbl_8027703C(r13)
    neg r3, r0
    lwz r5, 0x88c(r29)
    addi r3, r3, 0x2
    srawi r6, r3, 2
    addi r0, r5, 0x2
    rlwinm r3, r6, 2, 16, 29
    lfsx f1, r4, r3
    rlwinm r5, r0, 0, 16, 29
    addi r0, r6, 0x1000
    lfsx f0, r4, r5
    fmuls f1, f31, f1
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r31)
    lwz r3, lbl_8027703C(r13)
    lfsx f1, r3, r0
    lfsx f0, r3, r5
    fmuls f1, f31, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r31)
    lwz r3, 0x88c(r29)
    stfs f3, 0x84(r31)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    stfs f3, 0x88(r31)
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    stfs f3, 0x8c(r31)
    lwz r4, 0x288(r29)
    lwz r3, lbl_8027703C(r13)
    xoris r4, r4, 0x8000
    stw r4, 0xe4(r1)
    lfsx f0, r3, r0
    lfd f1, 0xe0(r1)
    fneg f0, f0
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfs f0, 0x90(r31)
    lfs f0, 0x90(r31)
    fcmpo cr0, f0, f3
    bge lbl_8010AABC
    stfs f3, 0x90(r31)
lbl_8010AABC:
    lwz r4, 0x890(r29)
    li r0, 0x0
    lfs f0, lbl_8027A2F0(r2)
    mr r3, r27
    neg r4, r4
    stw r4, 0x2c(r31)
    lwz r4, 0x88c(r29)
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
    lfs f0, lbl_8027A2F0(r2)
    lwz r3, 0x3c(r28)
    stfs f0, 0x250(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    b lbl_8010B028
lbl_8010AB48:
    lwz r4, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r4)
    lwz r27, 0x95c(r4)
    lwz r4, 0x3c(r3)
    lha r5, 0x1c(r31)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x50
    mr r29, r0
    bl PSMTXIdentity
    lwz r0, 0x138(r27)
    andis. r0, r0, 0x421
    beq lbl_8010ABBC
    lfs f0, lbl_8027A330(r2)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    li r3, 0xe38
    lfd f1, lbl_8027A328(r2)
    stfs f0, 0x60(r31)
    lfs f2, lbl_8027A334(r2)
    lwz r0, 0x2bc(r27)
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f31, f2, f0
    b lbl_8010AC74
lbl_8010ABBC:
    lwz r0, 0x2bc(r27)
    cmpwi r0, 0x14
    ble lbl_8010AC00
    lfs f0, lbl_8027A338(r2)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    li r3, 0xaaa
    lfd f1, lbl_8027A328(r2)
    stfs f0, 0x60(r31)
    lfs f2, lbl_8027A33C(r2)
    lwz r0, 0x2bc(r27)
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f31, f2, f0
    b lbl_8010AC74
lbl_8010AC00:
    cmpwi r0, 0xa
    ble lbl_8010AC40
    lfs f0, lbl_8027A340(r2)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    li r3, 0x71c
    lfd f1, lbl_8027A328(r2)
    stfs f0, 0x60(r31)
    lfs f2, lbl_8027A344(r2)
    lwz r0, 0x2bc(r27)
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f31, f2, f0
    b lbl_8010AC74
lbl_8010AC40:
    lfs f0, lbl_8027A348(r2)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    li r3, 0x38e
    lfd f1, lbl_8027A328(r2)
    stfs f0, 0x60(r31)
    lfs f2, lbl_8027A34C(r2)
    lwz r0, 0x2bc(r27)
    xoris r0, r0, 0x8000
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f31, f2, f0
lbl_8010AC74:
    lwz r0, 0x2c0(r27)
    cmpwi r0, 0x2000
    bgt lbl_8010AC90
    lfs f1, 0x60(r31)
    lfs f0, lbl_8027A354(r2)
    fmuls f0, f1, f0
    stfs f0, 0x60(r31)
lbl_8010AC90:
    addi r0, r3, 0x2
    lwz r5, 0x1b0(r27)
    srawi r3, r0, 2
    lwz r4, 0x2b8(r27)
    addi r0, r3, 0x1000
    lwz r6, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    add r4, r5, r4
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r3
    neg r25, r4
    lfsx f2, r6, r0
    addi r3, r1, 0x20
    li r4, 0x58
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
    lwz r4, 0x1b0(r27)
    li r3, 0x0
    lwz r0, 0x2b8(r27)
    lfs f8, 0x1c(r29)
    add r0, r4, r0
    lfs f0, 0x70(r31)
    neg r4, r0
    lfs f9, 0xc(r29)
    addi r0, r4, 0x2
    lfs f7, 0x2c(r29)
    srawi r5, r0, 2
    lwz r6, lbl_8027703C(r13)
    addi r0, r5, 0x1000
    lfs f4, 0x74(r31)
    rlwinm r4, r0, 2, 16, 29
    fadds f2, f8, f0
    rlwinm r0, r5, 2, 16, 29
    lfsx f5, r6, r4
    lfsx f1, r6, r0
    fmuls f0, f4, f5
    lfs f6, 0x6c(r31)
    fmuls f3, f4, f1
    stfs f8, 0xc(r1)
    fneg f1, f1
    stfs f9, 0x8(r1)
    fmadds f3, f6, f5, f3
    fmadds f0, f6, f1, f0
    stfs f7, 0x10(r1)
    fadds f1, f9, f3
    stfs f2, 0xc(r1)
    fadds f0, f7, f0
    stfs f1, 0x8(r1)
    stfs f0, 0x10(r1)
    bl fn_80062090
    lfd f2, lbl_8027A358(r2)
    lfs f0, 0xc(r1)
    fadd f1, f2, f1
    fcmpo cr0, f0, f1
    bge lbl_8010ADCC
    li r3, 0x0
    bl fn_80062090
    lfd f0, lbl_8027A358(r2)
    fadd f0, f0, f1
    frsp f0, f0
    stfs f0, 0xc(r1)
lbl_8010ADCC:
    lfs f0, 0x8(r1)
    addi r3, r1, 0x50
    lfs f1, 0xc(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0x10(r1)
    stfs f1, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r4, 0x3c(r28)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    lwz r3, 0x0(r4)
    lfs f3, lbl_8027A2F0(r2)
    ori r0, r3, 0x20
    lfd f2, lbl_8027A328(r2)
    stw r0, 0x0(r4)
    lwz r3, 0x1b0(r27)
    lwz r0, 0x2b8(r27)
    lwz r5, 0x2c0(r27)
    add r0, r3, r0
    lwz r4, lbl_8027703C(r13)
    neg r3, r0
    addi r3, r3, 0x2
    addi r0, r5, 0x2
    srawi r5, r3, 2
    rlwinm r3, r0, 0, 16, 29
    rlwinm r0, r5, 2, 16, 29
    lfsx f0, r4, r3
    lfsx f1, r4, r0
    addi r0, r5, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fmuls f1, f31, f1
    fmuls f0, f1, f0
    stfs f0, 0x54(r31)
    lwz r4, lbl_8027703C(r13)
    lfsx f1, r4, r0
    lfsx f0, r4, r3
    fmuls f1, f31, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r31)
    lwz r3, 0x2c0(r27)
    stfs f3, 0x84(r31)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    stfs f3, 0x88(r31)
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    stfs f3, 0x8c(r31)
    lwz r4, 0x2bc(r27)
    lwz r3, lbl_8027703C(r13)
    xoris r4, r4, 0x8000
    stw r4, 0xe4(r1)
    lfsx f0, r3, r0
    lfd f1, 0xe0(r1)
    fneg f0, f0
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfs f0, 0x90(r31)
    lfs f0, 0x90(r31)
    fcmpo cr0, f0, f3
    bge lbl_8010AECC
    stfs f3, 0x90(r31)
lbl_8010AECC:
    lwz r5, 0x1b0(r27)
    li r0, 0x0
    lwz r4, 0x2b8(r27)
    mr r3, r29
    lfs f0, lbl_8027A2F0(r2)
    add r4, r5, r4
    neg r4, r4
    stw r4, 0x2c(r31)
    lwz r4, 0x2c0(r27)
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
    lwz r3, 0x58(r26)
    lfs f0, lbl_8027A2F0(r2)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x2
    stw r0, 0x0(r3)
    lwz r3, 0x58(r26)
    lwz r3, 0x3c(r3)
    lwz r0, 0x40(r3)
    ori r0, r0, 0x2
    stw r0, 0x40(r3)
    lwz r3, 0x3c(r28)
    stfs f0, 0x250(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    b lbl_8010B028
lbl_8010AF88:
    mr r3, r31
    bl fn_8010C084
    mr r3, r26
    bl fn_80107314
    lfs f1, lbl_8027A360(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_8010B028
lbl_8010AFAC:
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
    lfs f1, lbl_8027A360(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_8010B028
lbl_8010AFF8:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8010B028
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8010B028
lbl_8010B014:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8010B01C:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_8010B028:
    mr r3, r30
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    lmw r25, 0xf4(r1)
    lwz r0, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_8010B048() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stmw r24, 0xa0(r1)
    mr r26, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    addi r31, r26, 0xc4
    cmpwi r0, 0x3c
    beq lbl_8010B6F4
    bge lbl_8010B0B8
    cmpwi r0, 0x28
    beq lbl_8010B460
    bge lbl_8010B0A0
    cmpwi r0, 0xa
    beq lbl_8010B42C
    bge lbl_8010B738
    cmpwi r0, 0x0
    beq lbl_8010B0E4
    b lbl_8010B738
lbl_8010B0A0:
    cmpwi r0, 0x32
    beq lbl_8010B738
    bge lbl_8010B738
    cmpwi r0, 0x2a
    bge lbl_8010B738
    b lbl_8010B654
lbl_8010B0B8:
    cmpwi r0, 0xef
    beq lbl_8010B708
    bge lbl_8010B0D4
    cmpwi r0, 0x46
    beq lbl_8010B738
    blt lbl_8010B738
    b lbl_8010B738
lbl_8010B0D4:
    cmpwi r0, 0xf1
    beq lbl_8010B72C
    bge lbl_8010B738
    b lbl_8010B724
lbl_8010B0E4:
    lwz r3, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r4, 0x954(r3)
    mr r29, r3
    cmplwi r4, 0x0
    bne lbl_8010B100
    lwz r4, 0x40(r3)
lbl_8010B100:
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8010B114
    mr r3, r4
    b lbl_8010B118
lbl_8010B114:
    mr r3, r29
lbl_8010B118:
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8010B150
    lwz r24, 0x24(r31)
    b lbl_8010B15C
lbl_8010B150:
    lwz r3, 0x1b0(r29)
    lwz r0, 0x24(r31)
    subf r24, r3, r0
lbl_8010B15C:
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
    lfs f1, lbl_8027A364(r2)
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
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027A2F0(r2)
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
    lfs f1, lbl_8027A368(r2)
    lfs f0, lbl_8027A2F0(r2)
    stfs f1, 0x64(r31)
    lwz r3, 0x3c(r28)
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r28)
    stfs f0, 0xe8(r3)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x78(r1)
    addze r3, r3
    lfd f2, lbl_8027A328(r2)
    subi r0, r3, 0x2000
    lfs f0, lbl_8027A36C(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0x3c(r28)
    stw r0, 0x7c(r1)
    lfd f1, 0x78(r1)
    fsubs f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    b lbl_8010B738
lbl_8010B42C:
    lwz r5, 0x14(r31)
    mr r3, r31
    lfs f0, 0x64(r31)
    lwz r4, 0x3c(r5)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r5)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C448
    b lbl_8010B738
lbl_8010B460:
    lwz r0, 0x10(r26)
    lwz r24, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8010B498
    li r4, 0x0
    bl fn_8010BF54
    li r3, 0x300
    li r4, 0x20e
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f31, 0x38(r31)
    b lbl_8010B4A4
lbl_8010B498:
    lfs f1, lbl_8027A370(r2)
    lfs f0, 0x38(r31)
    fmuls f31, f1, f0
lbl_8010B4A4:
    lfs f1, lbl_8027A2F0(r2)
    lfs f0, lbl_8027A374(r2)
    stfs f1, 0x84(r31)
    fmuls f0, f0, f31
    stfs f1, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f0, 0x90(r31)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x78(r1)
    addze r3, r3
    lfd f2, lbl_8027A328(r2)
    subi r4, r3, 0x2000
    lfs f3, lbl_8027A36C(r2)
    xoris r0, r4, 0x8000
    lwz r3, 0x3c(r24)
    stw r0, 0x7c(r1)
    lfs f0, lbl_8027A378(r2)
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
    stw r0, 0x30(r26)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x84(r1)
    lfd f1, lbl_8027A328(r2)
    stw r0, 0x80(r1)
    lwz r3, 0x2c(r31)
    lfd f0, 0x80(r1)
    lfs f3, lbl_8027A354(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027A37C(r2)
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
    lfd f1, lbl_8027A328(r2)
    li r0, 0x29
    lfs f2, lbl_8027A380(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0x98(r1)
    addi r3, r4, 0x28
    lfs f3, lbl_8027A36C(r2)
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
    stw r0, 0xb8(r26)
lbl_8010B654:
    lwz r24, 0x14(r31)
    mr r3, r31
    bl fn_8010C084
    lwz r4, 0x3c(r24)
    mr r3, r26
    lfs f0, 0x64(r31)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r24)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027A2F0(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, 0x34(r31)
    lfs f0, lbl_8027A384(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8010B6E0
    lfs f1, lbl_8027A2F0(r2)
    li r3, 0x5
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027A2F0(r2)
    li r3, 0x6
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027A2F0(r2)
    li r3, 0x7
    li r4, 0x1
    bl fn_801080FC
lbl_8010B6E0:
    lfs f1, lbl_8027A364(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_8010B738
lbl_8010B6F4:
    lfs f1, lbl_8027A388(r2)
    mr r3, r31
    li r4, 0x1
    bl fn_8010C47C
    b lbl_8010B738
lbl_8010B708:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8010B738
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8010B738
lbl_8010B724:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8010B72C:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_8010B738:
    mr r3, r30
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    lmw r24, 0xa0(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_8010B758() {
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
    beq lbl_8010BDC0
    bge lbl_8010B7BC
    cmpwi r0, 0xa
    beq lbl_8010BB1C
    bge lbl_8010B7A4
    cmpwi r0, 0x0
    beq lbl_8010B7E8
    b lbl_8010BDC0
lbl_8010B7A4:
    cmpwi r0, 0x29
    beq lbl_8010BD20
    bge lbl_8010BDC0
    cmpwi r0, 0x28
    bge lbl_8010BB28
    b lbl_8010BDC0
lbl_8010B7BC:
    cmpwi r0, 0xef
    beq lbl_8010BD90
    bge lbl_8010B7D8
    cmpwi r0, 0x3c
    beq lbl_8010BD7C
    blt lbl_8010BDC0
    b lbl_8010BDC0
lbl_8010B7D8:
    cmpwi r0, 0xf1
    beq lbl_8010BDB4
    bge lbl_8010BDC0
    b lbl_8010BDAC
lbl_8010B7E8:
    lwz r3, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r4, 0x954(r3)
    mr r29, r3
    cmplwi r4, 0x0
    bne lbl_8010B804
    lwz r4, 0x40(r3)
lbl_8010B804:
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8010B818
    mr r3, r4
    b lbl_8010B81C
lbl_8010B818:
    mr r3, r29
lbl_8010B81C:
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8010B854
    lwz r25, 0x24(r31)
    b lbl_8010B860
lbl_8010B854:
    lwz r3, 0x1b0(r29)
    lwz r0, 0x24(r31)
    subf r25, r3, r0
lbl_8010B860:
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
    lfs f1, lbl_8027A364(r2)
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
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027A2F0(r2)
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
    lfs f0, lbl_8027A2F0(r2)
    lwz r3, 0x3c(r28)
    stfs f0, 0x38(r3)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x78(r1)
    addze r3, r3
    lfd f3, lbl_8027A328(r2)
    subi r0, r3, 0x2000
    lfs f1, lbl_8027A36C(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0x3c(r28)
    stw r0, 0x7c(r1)
    lfs f0, lbl_8027A2F0(r2)
    lfd f2, 0x78(r1)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    stfs f1, 0x1a4(r3)
    lwz r3, 0x3c(r28)
    stfs f0, 0x250(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    b lbl_8010BDC0
lbl_8010BB1C:
    mr r3, r31
    bl fn_8010C448
    b lbl_8010BDC0
lbl_8010BB28:
    lwz r0, 0x10(r26)
    lwz r25, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8010BB60
    li r4, 0x4
    bl fn_8010BF54
    li r3, 0x300
    li r4, 0x20e
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f31, 0x38(r31)
    b lbl_8010BB6C
lbl_8010BB60:
    lfs f1, lbl_8027A370(r2)
    lfs f0, 0x38(r31)
    fmuls f31, f1, f0
lbl_8010BB6C:
    lfs f1, lbl_8027A2F0(r2)
    lfs f0, lbl_8027A374(r2)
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
    lfd f2, lbl_8027A328(r2)
    lfs f3, lbl_8027A36C(r2)
    srawi r0, r3, 16
    lwz r3, 0x3c(r25)
    addze r4, r0
    lfs f0, lbl_8027A2F0(r2)
    subi r4, r4, 0x1555
    xoris r0, r4, 0x8000
    stw r0, 0x7c(r1)
    lfd f1, 0x78(r1)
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
    lfd f1, lbl_8027A328(r2)
    stw r0, 0x80(r1)
    lwz r3, 0x2c(r31)
    lfd f0, 0x80(r1)
    lfs f3, lbl_8027A354(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027A37C(r2)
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
    lfd f1, lbl_8027A328(r2)
    li r0, 0x29
    lfs f2, lbl_8027A380(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0x98(r1)
    addi r3, r4, 0x1e
    lfs f3, lbl_8027A36C(r2)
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
lbl_8010BD20:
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
    lfs f1, lbl_8027A2F0(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027A38C(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_8010BDC0
lbl_8010BD7C:
    lfs f1, lbl_8027A388(r2)
    mr r3, r31
    li r4, 0x1
    bl fn_8010C47C
    b lbl_8010BDC0
lbl_8010BD90:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8010BDC0
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8010BDC0
lbl_8010BDAC:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8010BDB4:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_8010BDC0:
    mr r3, r30
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    lmw r25, 0xa4(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_8010BDE0() {
    nofralloc
    lwz r0, 0xb8(r3)
    li r4, 0x0
    cmpwi r0, 0xf0
    beq lbl_8010BE0C
    bge lbl_8010BE00
    cmpwi r0, 0x0
    beq lbl_8010BE0C
    b lbl_8010BE20
lbl_8010BE00:
    cmpwi r0, 0xf2
    bge lbl_8010BE20
    b lbl_8010BE14
lbl_8010BE0C:
    li r0, 0xf1
    stw r0, 0xb8(r3)
lbl_8010BE14:
    li r0, -0x1
    li r4, 0x1
    stw r0, 0xb8(r3)
lbl_8010BE20:
    mr r3, r4
    blr
}

asm void fn_8010BE28() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    lwz r31, 0x5c(r3)
    cmplwi r31, 0x0
    beq lbl_8010BF38
    lwz r3, 0x58(r3)
    addi r5, r1, 0x8
    lwz r30, 0x6c(r31)
    lwz r4, 0x3c(r3)
    lwz r3, 0x44(r4)
    addi r4, r4, 0x60
    bl PSMTXMultVec
    lfs f2, 0x8(r1)
    li r3, 0x0
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bl fn_80062090
    lfs f0, 0x24(r1)
    fcmpo cr0, f0, f1
    bge lbl_8010BEAC
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x24(r1)
lbl_8010BEAC:
    lwz r3, 0xf4(r30)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_8027A328(r2)
    stw r0, 0x34(r1)
    lfs f3, lbl_8027A390(r2)
    lfd f1, 0x30(r1)
    lfd f0, lbl_8027A398(r2)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fcmpo cr0, f1, f0
    ble lbl_8010BEF8
    lfd f0, lbl_8027A3A0(r2)
    fcmpo cr0, f1, f0
    bge lbl_8010BEF8
    addis r3, r3, 0x1
    addi r0, r3, -0x8000
    stw r0, 0xf4(r30)
lbl_8010BEF8:
    lis r3, 0xffff
    lwz r29, 0x9c(r30)
    addi r0, r3, 0x7ff9
    mr r3, r31
    and r0, r29, r0
    addi r4, r1, 0x20
    stw r0, 0x9c(r30)
    lwz r5, 0x20(r31)
    bl fn_80113F68
    li r3, 0x300
    li r4, 0x209
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    stw r29, 0x9c(r30)
lbl_8010BF38:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8010BF54() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r5, lbl_802233A8@ha
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    addi r3, r5, lbl_802233A8@l
    stw r30, 0x38(r1)
    mr r30, r4
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8010C06C
    lwz r3, 0xc8(r31)
    li r4, 0x0
    li r5, 0x4
    lwz r3, 0x978(r3)
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_8010C06C
    lwz r5, 0x20(r31)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    li r4, 0x1
    xoris r0, r5, 0x8000
    lfd f1, lbl_8027A328(r2)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x8(r3)
    bl psAddGeneratorAppSRT
    lwz r6, 0xf0(r31)
    lis r5, 0x4330
    lwz r4, 0xf4(r31)
    mulli r0, r30, 0xb4
    addi r6, r6, 0x4000
    lfs f4, lbl_8027A2F0(r2)
    subi r7, r4, 0x4000
    stw r5, 0x20(r1)
    xoris r4, r6, 0x8000
    stw r4, 0x24(r1)
    xoris r4, r7, 0x8000
    lfd f2, lbl_8027A328(r2)
    lfd f0, 0x20(r1)
    stw r4, 0x2c(r1)
    fsubs f1, f0, f2
    lfs f3, lbl_8027A36C(r2)
    stw r5, 0x28(r1)
    lfd f0, 0x28(r1)
    fmuls f1, f3, f1
    stfs f4, 0x14(r3)
    fsubs f0, f0, f2
    stfs f1, 0x18(r3)
    fmuls f0, f3, f0
    stfs f4, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x1c(r3)
    lwz r4, 0xd8(r31)
    stfs f0, 0x10(r1)
    lwz r4, 0x3c(r4)
    add r4, r4, r0
    lwz r4, 0xa8(r4)
    lfs f2, 0x50(r4)
    lfs f1, 0x60(r4)
    lfs f0, 0x70(r4)
    stfs f2, 0x8(r1)
    stfs f2, 0x8(r3)
    stfs f1, 0xc(r3)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x10(r3)
lbl_8010C06C:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8010C084() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lfs f0, lbl_8027A3A8(r2)
    stw r0, 0x14(r1)
    lfd f1, lbl_8027A3B0(r2)
    lfs f2, 0x88(r3)
    fadds f2, f2, f0
    lfs f0, lbl_8027A2F0(r2)
    stfs f2, 0x88(r3)
    lfs f4, 0x88(r3)
    lfs f2, 0x90(r3)
    fmul f3, f1, f4
    lfs f1, 0x8c(r3)
    fmuls f2, f2, f4
    fnmsub f2, f3, f4, f2
    frsp f2, f2
    fsubs f1, f2, f1
    stfs f2, 0x8c(r3)
    stfs f1, 0x58(r3)
    lfs f1, 0x58(r3)
    fcmpo cr0, f1, f0
    bge lbl_8010C0EC
    lfs f1, 0x84(r3)
    lfs f0, lbl_8027A364(r2)
    fadds f0, f1, f0
    stfs f0, 0x84(r3)
lbl_8010C0EC:
    bl fn_8010C448
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8010C100() {
    nofralloc
    stwu r1, -0x30(r1)
    lwz r0, 0xec(r3)
    cmpwi r0, 0x2
    beq lbl_8010C290
    bge lbl_8010C124
    cmpwi r0, 0x0
    beq lbl_8010C130
    bge lbl_8010C1D0
    b lbl_8010C428
lbl_8010C124:
    cmpwi r0, 0x4
    bge lbl_8010C428
    b lbl_8010C354
lbl_8010C130:
    lwz r4, 0x118(r3)
    lwz r0, 0x114(r3)
    cmpw r4, r0
    bge lbl_8010C428
    addi r0, r4, 0x1
    lis r4, 0x4330
    stw r0, 0x118(r3)
    lfd f5, lbl_8027A328(r2)
    lwz r5, 0x118(r3)
    lwz r0, 0x114(r3)
    xoris r5, r5, 0x8000
    stw r4, 0x18(r1)
    xoris r0, r0, 0x8000
    lfs f6, 0xf0(r3)
    stw r5, 0x1c(r1)
    lfs f0, 0x108(r3)
    lfd f1, 0x18(r1)
    stw r0, 0x24(r1)
    fsubs f2, f0, f6
    fsubs f4, f1, f5
    lfs f7, 0xf4(r3)
    stw r4, 0x20(r1)
    lfs f0, 0x10c(r3)
    lfd f3, 0x20(r1)
    fsubs f1, f0, f7
    lfs f8, 0xf8(r3)
    fsubs f3, f3, f5
    lfs f0, 0x110(r3)
    fsubs f0, f0, f8
    fdivs f3, f4, f3
    fmadds f2, f3, f2, f6
    fmadds f1, f3, f1, f7
    fmadds f0, f3, f0, f8
    stfs f2, 0x3c(r3)
    stfs f1, 0x40(r3)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x44(r3)
    b lbl_8010C428
lbl_8010C1D0:
    lwz r4, 0x118(r3)
    lwz r0, 0x114(r3)
    cmpw r4, r0
    bge lbl_8010C428
    addi r4, r4, 0x1
    lis r0, 0x4
    stw r4, 0x118(r3)
    lwz r4, 0x118(r3)
    lwz r5, 0x114(r3)
    mullw r6, r4, r4
    mullw r7, r5, r5
    b lbl_8010C208
lbl_8010C200:
    srawi r6, r6, 1
    srawi r7, r7, 1
lbl_8010C208:
    cmpw r7, r0
    bgt lbl_8010C200
    lis r4, 0x4330
    xoris r5, r6, 0x8000
    xoris r0, r7, 0x8000
    stw r5, 0x24(r1)
    lfd f3, lbl_8027A328(r2)
    stw r4, 0x20(r1)
    lfs f5, 0xf0(r3)
    lfd f0, 0x20(r1)
    stw r0, 0x1c(r1)
    fsubs f4, f0, f3
    lfs f0, 0x108(r3)
    stw r4, 0x18(r1)
    fsubs f2, f0, f5
    lfs f6, 0xf4(r3)
    lfd f0, 0x18(r1)
    lfs f1, 0x10c(r3)
    fsubs f3, f0, f3
    lfs f7, 0xf8(r3)
    lfs f0, 0x110(r3)
    fsubs f1, f1, f6
    fdivs f3, f4, f3
    fmadds f2, f3, f2, f5
    fsubs f0, f0, f7
    fmadds f1, f3, f1, f6
    stfs f2, 0x3c(r3)
    fmadds f0, f3, f0, f7
    stfs f1, 0x40(r3)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x44(r3)
    b lbl_8010C428
lbl_8010C290:
    lwz r4, 0x118(r3)
    lwz r0, 0x114(r3)
    cmpw r4, r0
    bge lbl_8010C428
    addi r4, r4, 0x1
    lis r0, 0x4
    stw r4, 0x118(r3)
    lwz r5, 0x114(r3)
    lwz r4, 0x118(r3)
    mullw r6, r5, r5
    subf r5, r4, r5
    mullw r5, r5, r5
    b lbl_8010C2CC
lbl_8010C2C4:
    srawi r5, r5, 1
    srawi r6, r6, 1
lbl_8010C2CC:
    cmpw r6, r0
    bgt lbl_8010C2C4
    lis r4, 0x4330
    xoris r5, r5, 0x8000
    xoris r0, r6, 0x8000
    stw r5, 0x24(r1)
    lfd f3, lbl_8027A328(r2)
    stw r4, 0x20(r1)
    lfs f5, 0x108(r3)
    lfd f0, 0x20(r1)
    stw r0, 0x1c(r1)
    fsubs f4, f0, f3
    lfs f0, 0xf0(r3)
    stw r4, 0x18(r1)
    fsubs f2, f0, f5
    lfs f6, 0x10c(r3)
    lfd f0, 0x18(r1)
    lfs f1, 0xf4(r3)
    fsubs f3, f0, f3
    lfs f7, 0x110(r3)
    lfs f0, 0xf8(r3)
    fsubs f1, f1, f6
    fdivs f3, f4, f3
    fmadds f2, f3, f2, f5
    fsubs f0, f0, f7
    fmadds f1, f3, f1, f6
    stfs f2, 0x3c(r3)
    fmadds f0, f3, f0, f7
    stfs f1, 0x40(r3)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x44(r3)
    b lbl_8010C428
lbl_8010C354:
    lwz r4, 0x118(r3)
    lwz r0, 0x114(r3)
    cmpw r4, r0
    bge lbl_8010C428
    addi r0, r4, 0x1
    lis r4, 0x4330
    stw r0, 0x118(r3)
    lfd f2, lbl_8027A328(r2)
    lwz r5, 0x114(r3)
    lwz r0, 0x118(r3)
    xoris r5, r5, 0x8000
    stw r4, 0x20(r1)
    xoris r0, r0, 0x8000
    lfs f11, lbl_8027A364(r2)
    stw r5, 0x24(r1)
    lfs f6, lbl_8027A38C(r2)
    lfd f0, 0x20(r1)
    stw r0, 0x1c(r1)
    fsubs f0, f0, f2
    lfs f7, 0xfc(r3)
    stw r4, 0x18(r1)
    lfs f3, 0x100(r3)
    fdivs f13, f11, f0
    lfd f1, 0x18(r1)
    lfs f8, 0xf0(r3)
    lfs f0, 0x104(r3)
    lfs f4, 0xf4(r3)
    lfs f9, 0x108(r3)
    fsubs f10, f1, f2
    lfs f1, 0xf8(r3)
    lfs f5, 0x10c(r3)
    lfs f2, 0x110(r3)
    fmuls f13, f13, f10
    fsubs f10, f11, f13
    fmuls f12, f13, f13
    fmuls f6, f6, f10
    fmuls f11, f10, f10
    fmuls f10, f6, f13
    fmuls f6, f7, f10
    fmuls f3, f3, f10
    fmuls f0, f0, f10
    fmadds f6, f8, f11, f6
    fmadds f3, f4, f11, f3
    fmadds f0, f1, f11, f0
    fmadds f4, f9, f12, f6
    fmadds f1, f5, f12, f3
    fmadds f0, f2, f12, f0
    stfs f4, 0x3c(r3)
    stfs f1, 0x40(r3)
    stfs f4, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x44(r3)
lbl_8010C428:
    lwz r5, 0x118(r3)
    lwz r0, 0x114(r3)
    srawi r4, r5, 31
    srwi r3, r0, 31
    subfc r0, r0, r5
    adde r3, r4, r3
    addi r1, r1, 0x30
    blr
}

asm void fn_8010C448() {
    nofralloc
    lfs f1, 0x3c(r3)
    lfs f0, 0x54(r3)
    fadds f0, f1, f0
    stfs f0, 0x3c(r3)
    lfs f1, 0x40(r3)
    lfs f0, 0x58(r3)
    fadds f0, f1, f0
    stfs f0, 0x40(r3)
    lfs f1, 0x44(r3)
    lfs f0, 0x5c(r3)
    fadds f0, f1, f0
    stfs f0, 0x44(r3)
    blr
}

asm void fn_8010C47C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    stw r30, 0x10(r1)
    mr r30, r4
    lwz r31, 0x14(r3)
    lwz r4, 0x3c(r31)
    mr r3, r31
    addi r4, r4, 0x21c
    bl fn_800A02A8
    cmpwi r30, 0x0
    beq lbl_8010C4CC
    lwz r4, 0x3c(r31)
    fmr f1, f31
    mr r3, r31
    addi r4, r4, 0x168
    bl fn_800A0198
lbl_8010C4CC:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010C4E8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    bl fn_801093B8
    li r30, 0x0
    cmpwi r27, 0x1
    stw r30, 0x0(r29)
    mr r31, r3
    li r29, 0x0
    beq lbl_8010C580
    bge lbl_8010C5D4
    cmpwi r27, 0x0
    bge lbl_8010C534
    b lbl_8010C5D4
lbl_8010C534:
    li r30, 0x0
lbl_8010C538:
    cmpw r30, r31
    beq lbl_8010C570
    mr r3, r30
    bl get_projectiles
    lwz r4, 0x8(r3)
    b lbl_8010C564
lbl_8010C550:
    lha r0, 0xc4(r3)
    cmpw r0, r28
    bne lbl_8010C560
    addi r29, r29, 0x1
lbl_8010C560:
    lwz r4, 0x8(r4)
lbl_8010C564:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_8010C550
lbl_8010C570:
    addi r30, r30, 0x1
    cmpwi r30, 0x5
    blt lbl_8010C538
    b lbl_8010C5D4
lbl_8010C580:
    cmpw r30, r31
    bne lbl_8010C5C8
    mr r3, r30
    bl get_projectiles
    lwz r5, 0x8(r3)
    b lbl_8010C5BC
lbl_8010C598:
    lbz r3, 0xcc(r4)
    lwz r0, 0x4(r26)
    cmpw r3, r0
    bne lbl_8010C5B8
    lha r0, 0xc4(r4)
    cmpw r0, r28
    bne lbl_8010C5B8
    addi r29, r29, 0x1
lbl_8010C5B8:
    lwz r5, 0x8(r5)
lbl_8010C5BC:
    lwz r4, 0x0(r5)
    cmplwi r4, 0x1
    bne lbl_8010C598
lbl_8010C5C8:
    addi r30, r30, 0x1
    cmpwi r30, 0x5
    blt lbl_8010C580
lbl_8010C5D4:
    mr r3, r29
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010C5EC() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stfd f31, 0x70(r1)
    psq_st f31, 0x78(r1), 0, 0
    stmw r21, 0x44(r1)
    mr. r25, r7
    mr r21, r3
    mr r22, r4
    mr r23, r5
    mr r24, r6
    bgt lbl_8010C624
    li r3, 0x0
    b lbl_8010C984
lbl_8010C624:
    bl fn_801093B8
    li r0, 0x0
    cmpwi r25, 0x0
    stw r0, 0x0(r22)
    mr r30, r3
    li r6, 0x0
    ble lbl_8010C6F8
    cmpwi r25, 0x8
    subi r3, r25, 0x8
    ble lbl_8010C6C0
    addi r0, r3, 0x7
    mr r4, r23
    srwi r0, r0, 3
    mr r5, r24
    lfs f1, lbl_8027A3B8(r2)
    lfs f0, lbl_8027A2F0(r2)
    mtctr r0
    cmpwi r3, 0x0
    ble lbl_8010C6C0
lbl_8010C670:
    stfs f1, 0x0(r4)
    addi r6, r6, 0x8
    stfs f0, 0x0(r5)
    stfs f1, 0x4(r4)
    stfs f0, 0x4(r5)
    stfs f1, 0x8(r4)
    stfs f0, 0x8(r5)
    stfs f1, 0xc(r4)
    stfs f0, 0xc(r5)
    stfs f1, 0x10(r4)
    stfs f0, 0x10(r5)
    stfs f1, 0x14(r4)
    stfs f0, 0x14(r5)
    stfs f1, 0x18(r4)
    stfs f0, 0x18(r5)
    stfs f1, 0x1c(r4)
    addi r4, r4, 0x20
    stfs f0, 0x1c(r5)
    addi r5, r5, 0x20
    bdnz lbl_8010C670
lbl_8010C6C0:
    slwi r4, r6, 2
    subf r0, r6, r25
    add r3, r23, r4
    lfs f1, lbl_8027A3B8(r2)
    add r4, r24, r4
    lfs f0, lbl_8027A2F0(r2)
    mtctr r0
    cmpw r6, r25
    bge lbl_8010C6F8
lbl_8010C6E4:
    stfs f1, 0x0(r3)
    addi r3, r3, 0x4
    stfs f0, 0x0(r4)
    addi r4, r4, 0x4
    bdnz lbl_8010C6E4
lbl_8010C6F8:
    li r26, 0x0
    li r29, 0x0
lbl_8010C700:
    cmpw r29, r30
    beq lbl_8010C974
    mr r3, r29
    bl get_projectiles
    lwz r28, 0x8(r3)
    b lbl_8010C954
lbl_8010C718:
    lwz r0, 0x10(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8010C950
    lwz r3, 0x9c(r31)
    clrlwi. r0, r3, 31
    bne lbl_8010C950
    rlwinm. r0, r3, 0, 20, 20
    bne lbl_8010C950
    mr r3, r21
    mr r4, r31
    bl fn_8010C9A0
    fmr f31, f1
    mr r3, r23
    li r27, 0x0
    mtctr r25
    cmpwi r25, 0x0
    ble lbl_8010C950
lbl_8010C75C:
    lfs f0, 0x0(r3)
    fcmpo cr0, f31, f0
    bge lbl_8010C944
    stw r31, 0x0(r22)
    lis r0, 0x4330
    lfd f1, lbl_8027A328(r2)
    addi r3, r1, 0x20
    lwz r31, 0x0(r22)
    stw r0, 0x30(r1)
    lwz r0, 0xf0(r31)
    lfs f2, lbl_8027A390(r2)
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, lbl_802773D4(r13)
    lwz r5, 0x110(r21)
    lwz r4, 0xd8(r31)
    lwz r5, 0x3c(r5)
    lwz r4, 0x3c(r4)
    lwz r5, 0xa8(r5)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r5)
    lfs f5, 0x50(r4)
    lfs f7, 0x60(r5)
    lfs f4, 0x60(r4)
    fsubs f2, f5, f0
    lfs f6, 0x70(r5)
    lfs f3, 0x70(r4)
    fsubs f1, f4, f7
    stfs f0, 0x14(r1)
    fsubs f0, f3, f6
    stfs f7, 0x18(r1)
    stfs f6, 0x1c(r1)
    stfs f5, 0x8(r1)
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bl fn_80042254
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x3c(r1)
    li r3, 0x0
    lfd f1, lbl_8027A328(r2)
    stw r0, 0x38(r1)
    lfs f2, lbl_8027A390(r2)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, lbl_802773D0(r13)
    bl fn_80062090
    lfs f2, 0xc(r1)
    lfs f0, lbl_8027A2F0(r2)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, lbl_802773CC(r13)
    bge lbl_8010C854
    stfs f0, lbl_802773CC(r13)
lbl_8010C854:
    subi r0, r25, 0x1
    lha r3, 0xc4(r31)
    slwi r4, r27, 2
    add r6, r23, r4
    cmpw r27, r0
    add r7, r24, r4
    sth r3, lbl_802773C8(r13)
    mr r4, r6
    subf r3, r27, r0
    mr r5, r7
    bge lbl_8010C930
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_8010C918
lbl_8010C88C:
    lfs f0, 0x0(r4)
    stfs f0, 0x4(r4)
    lfs f0, 0x0(r5)
    stfs f0, 0x4(r5)
    lfs f0, 0x4(r4)
    stfs f0, 0x8(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x8(r5)
    lfs f0, 0x8(r4)
    stfs f0, 0xc(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0xc(r5)
    lfs f0, 0xc(r4)
    stfs f0, 0x10(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0x10(r5)
    lfs f0, 0x10(r4)
    stfs f0, 0x14(r4)
    lfs f0, 0x10(r5)
    stfs f0, 0x14(r5)
    lfs f0, 0x14(r4)
    stfs f0, 0x18(r4)
    lfs f0, 0x14(r5)
    stfs f0, 0x18(r5)
    lfs f0, 0x18(r4)
    stfs f0, 0x1c(r4)
    lfs f0, 0x18(r5)
    stfs f0, 0x1c(r5)
    lfs f0, 0x1c(r4)
    stfsu f0, 0x20(r4)
    lfs f0, 0x1c(r5)
    stfsu f0, 0x20(r5)
    bdnz lbl_8010C88C
    andi. r3, r3, 0x7
    beq lbl_8010C930
lbl_8010C918:
    mtctr r3
lbl_8010C91C:
    lfs f0, 0x0(r4)
    stfsu f0, 0x4(r4)
    lfs f0, 0x0(r5)
    stfsu f0, 0x4(r5)
    bdnz lbl_8010C91C
lbl_8010C930:
    stfs f31, 0x0(r6)
    addi r26, r26, 0x1
    lfs f0, lbl_802773D4(r13)
    stfs f0, 0x0(r7)
    b lbl_8010C950
lbl_8010C944:
    addi r3, r3, 0x4
    addi r27, r27, 0x1
    bdnz lbl_8010C75C
lbl_8010C950:
    lwz r28, 0x8(r28)
lbl_8010C954:
    lwz r31, 0x0(r28)
    cmplwi r31, 0x1
    bne lbl_8010C718
    lwz r0, 0x0(r22)
    cmplwi r0, 0x0
    bne lbl_8010C974
    li r3, 0x0
    b lbl_8010C984
lbl_8010C974:
    addi r29, r29, 0x1
    cmpwi r29, 0x5
    blt lbl_8010C700
    mr r3, r26
lbl_8010C984:
    psq_l f31, 0x78(r1), 0, 0
    lfd f31, 0x70(r1)
    lmw r21, 0x44(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8010C9A0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lfs f0, lbl_8027A2F0(r2)
    stw r0, 0x24(r1)
    lwz r5, 0x110(r3)
    addi r3, r1, 0x14
    lwz r5, 0x3c(r5)
    lwz r5, 0xa8(r5)
    lfs f1, 0x50(r5)
    stfs f1, 0x14(r1)
    lfs f1, 0x60(r5)
    stfs f1, 0x18(r1)
    lfs f1, 0x70(r5)
    stfs f1, 0x1c(r1)
    lwz r5, 0xd8(r4)
    addi r4, r1, 0x8
    lwz r5, 0x3c(r5)
    lwz r5, 0xa8(r5)
    lfs f1, 0x50(r5)
    stfs f1, 0x8(r1)
    lfs f1, 0x60(r5)
    stfs f1, 0xc(r1)
    lfs f1, 0x70(r5)
    stfs f1, 0x10(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x18(r1)
    bl PSVECDistance
    fabs f0, f1
    lwz r0, 0x24(r1)
    frsp f1, f0
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010CA24() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stmw r26, 0x48(r1)
    mr r30, r3
    mr r26, r4
    mr r31, r5
    bl fn_801093B8
    li r27, 0x0
    cmpwi r26, 0x1
    stw r27, 0x0(r31)
    mr r29, r3
    beq lbl_8010CAF8
    bge lbl_8010CA70
    cmpwi r26, 0x0
    bge lbl_8010CA7C
    b lbl_8010CBDC
lbl_8010CA70:
    cmpwi r26, 0x3
    bge lbl_8010CBDC
    b lbl_8010CB70
lbl_8010CA7C:
    lfs f31, lbl_8027A3B8(r2)
    li r27, 0x0
lbl_8010CA84:
    cmpw r27, r29
    beq lbl_8010CAE8
    mr r3, r27
    bl get_projectiles
    lwz r26, 0x8(r3)
    b lbl_8010CADC
lbl_8010CA9C:
    lwz r0, 0x10(r28)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8010CAD8
    lwz r3, 0x9c(r28)
    clrlwi. r0, r3, 31
    bne lbl_8010CAD8
    rlwinm. r0, r3, 0, 20, 20
    bne lbl_8010CAD8
    mr r3, r30
    mr r4, r28
    bl fn_8010C9A0
    fcmpo cr0, f1, f31
    bge lbl_8010CAD8
    fmr f31, f1
    stw r28, 0x0(r31)
lbl_8010CAD8:
    lwz r26, 0x8(r26)
lbl_8010CADC:
    lwz r28, 0x0(r26)
    cmplwi r28, 0x1
    bne lbl_8010CA9C
lbl_8010CAE8:
    addi r27, r27, 0x1
    cmpwi r27, 0x5
    blt lbl_8010CA84
    b lbl_8010CBDC
lbl_8010CAF8:
    lfs f31, lbl_8027A2F0(r2)
lbl_8010CAFC:
    cmpw r27, r29
    beq lbl_8010CB60
    mr r3, r27
    bl get_projectiles
    lwz r26, 0x8(r3)
    b lbl_8010CB54
lbl_8010CB14:
    lwz r0, 0x10(r28)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8010CB50
    lwz r3, 0x9c(r28)
    clrlwi. r0, r3, 31
    bne lbl_8010CB50
    rlwinm. r0, r3, 0, 20, 20
    bne lbl_8010CB50
    mr r3, r30
    mr r4, r28
    bl fn_8010C9A0
    fcmpo cr0, f1, f31
    ble lbl_8010CB50
    fmr f31, f1
    stw r28, 0x0(r31)
lbl_8010CB50:
    lwz r26, 0x8(r26)
lbl_8010CB54:
    lwz r28, 0x0(r26)
    cmplwi r28, 0x1
    bne lbl_8010CB14
lbl_8010CB60:
    addi r27, r27, 0x1
    cmpwi r27, 0x5
    blt lbl_8010CAFC
    b lbl_8010CBDC
lbl_8010CB70:
    lfs f31, lbl_8027A3B8(r2)
lbl_8010CB74:
    cmpw r27, r29
    beq lbl_8010CBD0
    mr r3, r27
    bl get_projectiles
    lwz r26, 0x8(r3)
    b lbl_8010CBC4
lbl_8010CB8C:
    lwz r0, 0x10(r28)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8010CBC0
    lwz r0, 0x9c(r28)
    clrlwi. r0, r0, 31
    bne lbl_8010CBC0
    mr r3, r30
    mr r4, r28
    bl fn_8010C9A0
    fcmpo cr0, f1, f31
    bge lbl_8010CBC0
    fmr f31, f1
    stw r28, 0x0(r31)
lbl_8010CBC0:
    lwz r26, 0x8(r26)
lbl_8010CBC4:
    lwz r28, 0x0(r26)
    cmplwi r28, 0x1
    bne lbl_8010CB8C
lbl_8010CBD0:
    addi r27, r27, 0x1
    cmpwi r27, 0x5
    blt lbl_8010CB74
lbl_8010CBDC:
    lwz r28, 0x0(r31)
    cmplwi r28, 0x0
    bne lbl_8010CBF0
    lfs f1, lbl_8027A3BC(r2)
    b lbl_8010CCE0
lbl_8010CBF0:
    lwz r4, 0xf0(r28)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    addi r3, r1, 0x20
    neg r0, r4
    lfd f1, lbl_8027A328(r2)
    xoris r0, r0, 0x8000
    lfs f2, lbl_8027A390(r2)
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, lbl_802773D4(r13)
    lwz r5, 0x110(r30)
    lwz r4, 0xd8(r28)
    lwz r5, 0x3c(r5)
    lwz r4, 0x3c(r4)
    lwz r5, 0xa8(r5)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r5)
    lfs f5, 0x50(r4)
    lfs f7, 0x60(r5)
    lfs f4, 0x60(r4)
    fsubs f2, f5, f0
    lfs f6, 0x70(r5)
    lfs f3, 0x70(r4)
    fsubs f1, f4, f7
    stfs f0, 0x14(r1)
    fsubs f0, f3, f6
    stfs f7, 0x18(r1)
    stfs f6, 0x1c(r1)
    stfs f5, 0x8(r1)
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bl fn_80042254
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x3c(r1)
    li r3, 0x0
    lfd f1, lbl_8027A328(r2)
    stw r0, 0x38(r1)
    lfs f2, lbl_8027A390(r2)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, lbl_802773D0(r13)
    bl fn_80062090
    lfs f2, 0xc(r1)
    lfs f0, lbl_8027A2F0(r2)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, lbl_802773CC(r13)
    bge lbl_8010CCD4
    stfs f0, lbl_802773CC(r13)
lbl_8010CCD4:
    lha r0, 0xc4(r28)
    fmr f1, f31
    sth r0, lbl_802773C8(r13)
lbl_8010CCE0:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    lmw r26, 0x48(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void return_FLOAT_802773d0() {
    nofralloc
    lfs f1, lbl_802773D0(r13)
    blr
}

asm void return_FLOAT_802773d4() {
    nofralloc
    lfs f1, lbl_802773D4(r13)
    blr
}

asm void fn_8010CD0C() {
    nofralloc
    stfs f1, lbl_802773D4(r13)
    blr
}

asm void fn_8010CD14() {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    stw r0, 0xc4(r1)
    stmw r24, 0xa0(r1)
    mr r24, r3
    li r28, 0x0
    addi r29, r24, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x28
    beq lbl_8010D4E4
    bge lbl_8010CD88
    cmpwi r0, 0xf
    beq lbl_8010D14C
    bge lbl_8010CD70
    cmpwi r0, 0x9
    beq lbl_8010D108
    bge lbl_8010CD64
    cmpwi r0, 0x0
    beq lbl_8010CDC4
    b lbl_8010D4E4
lbl_8010CD64:
    cmpwi r0, 0xb
    bge lbl_8010D4E4
    b lbl_8010D128
lbl_8010CD70:
    cmpwi r0, 0x15
    beq lbl_8010D3D4
    bge lbl_8010D4E4
    cmpwi r0, 0x14
    bge lbl_8010D178
    b lbl_8010D4E4
lbl_8010CD88:
    cmpwi r0, 0xee
    beq lbl_8010D4E4
    bge lbl_8010CDAC
    cmpwi r0, 0x3c
    beq lbl_8010D4E4
    bge lbl_8010D4E4
    cmpwi r0, 0x32
    beq lbl_8010D4E4
    b lbl_8010D4E4
lbl_8010CDAC:
    cmpwi r0, 0xf1
    beq lbl_8010D4D8
    bge lbl_8010D4E4
    cmpwi r0, 0xf0
    bge lbl_8010D4D0
    b lbl_8010D4B4
lbl_8010CDC4:
    lwz r3, 0x4(r29)
    lwz r27, 0x14(r29)
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r29)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r29)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x58
    mr r26, r0
    bl PSMTXIdentity
    bl HSD_Rand
    slwi r0, r3, 16
    lwz r6, lbl_8027703C(r13)
    srawi r3, r0, 16
    lwz r0, 0x28(r29)
    addze r25, r3
    subfic r4, r0, 0x4000
    addi r3, r1, 0x28
    addi r0, r4, 0x2
    srawi r5, r0, 2
    li r4, 0x58
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x58
    addi r3, r1, 0x28
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x28
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r31, r5, 2, 16, 29
    rlwinm r30, r0, 2, 16, 29
    lfsx f1, r6, r31
    lfsx f2, r6, r30
    bl PSMTXRotTrig
    addi r4, r1, 0x58
    addi r3, r1, 0x28
    mr r5, r4
    bl PSMTXConcat
    lwz r4, lbl_8027703C(r13)
    li r3, 0x0
    lfs f7, 0xc(r26)
    lfsx f0, r4, r31
    lfs f3, 0x74(r29)
    lfsx f4, r4, r30
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x6c(r29)
    fmuls f0, f3, f4
    lfs f6, 0x1c(r26)
    lfs f3, 0x2c(r26)
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    lfs f1, 0x70(r29)
    stfs f7, 0x1c(r1)
    fadds f2, f7, f2
    fadds f1, f6, f1
    stfs f6, 0x20(r1)
    fadds f0, f3, f0
    stfs f3, 0x24(r1)
    stfs f2, 0x1c(r1)
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    bl fn_80062090
    lfd f2, lbl_8027A3C0(r2)
    lfs f0, 0x20(r1)
    fadd f1, f2, f1
    fcmpo cr0, f0, f1
    bge lbl_8010CF10
    li r3, 0x0
    bl fn_80062090
    lfd f0, lbl_8027A3C0(r2)
    fadd f0, f0, f1
    frsp f0, f0
    stfs f0, 0x20(r1)
lbl_8010CF10:
    lfs f0, 0x1c(r1)
    addi r3, r1, 0x58
    lfs f1, 0x20(r1)
    stfs f0, 0x3c(r29)
    lfs f0, 0x24(r1)
    stfs f1, 0x40(r29)
    stfs f0, 0x44(r29)
    lwz r4, 0x3c(r27)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r3, 0x3c(r27)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x20
    stw r0, 0x0(r3)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x8c(r1)
    lfd f2, lbl_8027A3F8(r2)
    stw r0, 0x88(r1)
    lwz r3, 0x28(r29)
    lfd f1, 0x88(r1)
    lfs f0, lbl_8027A3CC(r2)
    addi r0, r3, 0x2
    fsubs f2, f1, f2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027A3D0(r2)
    lfs f3, lbl_8027A3C8(r2)
    rlwinm r5, r3, 2, 16, 29
    fmuls f4, f0, f2
    lwz r4, lbl_8027703C(r13)
    rlwinm r0, r0, 2, 16, 29
    lfs f0, lbl_8027A3D4(r2)
    lfsx f2, r4, r31
    fdivs f4, f4, f1
    lfsx f1, r4, r5
    fadds f3, f3, f4
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x54(r29)
    lwz r3, lbl_8027703C(r13)
    lfsx f1, r3, r0
    fneg f1, f1
    fmuls f1, f3, f1
    stfs f1, 0x58(r29)
    lwz r3, lbl_8027703C(r13)
    lfsx f2, r3, r30
    lfsx f1, r3, r5
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r29)
    stfs f0, 0x84(r29)
    stfs f0, 0x88(r29)
    stfs f0, 0x8c(r29)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0x94(r1)
    li r0, 0x0
    lfd f2, lbl_8027A3F8(r2)
    mr r3, r26
    stw r4, 0x90(r1)
    lfs f3, lbl_8027A3D8(r2)
    lfd f0, 0x90(r1)
    lfs f1, lbl_8027A3D0(r2)
    fsubs f2, f0, f2
    lfs f0, lbl_8027A3D4(r2)
    fmuls f2, f3, f2
    fdivs f1, f2, f1
    fadds f1, f3, f1
    stfs f1, 0x90(r29)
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
    lwz r3, 0x58(r24)
    li r0, 0x0
    lfs f0, lbl_8027A3D4(r2)
    lwz r4, 0x3c(r3)
    lwz r3, 0x0(r4)
    ori r3, r3, 0x2
    stw r3, 0x0(r4)
    lwz r3, 0x58(r24)
    lwz r4, 0x3c(r3)
    lwz r3, 0x40(r4)
    ori r3, r3, 0x2
    stw r3, 0x40(r4)
    lwz r3, 0x3c(r27)
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r27)
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r27)
    stfs f0, 0x1a4(r3)
    lwz r4, 0x3c(r27)
    lwz r3, 0x0(r4)
    ori r3, r3, 0x4
    stw r3, 0x0(r4)
    lwz r4, 0x3c(r27)
    lwz r3, 0xb4(r4)
    ori r3, r3, 0x4
    stw r3, 0xb4(r4)
    lwz r4, 0x3c(r27)
    lwz r3, 0x168(r4)
    ori r3, r3, 0x4
    stw r3, 0x168(r4)
    stw r0, 0xc0(r29)
    b lbl_8010D4E4
lbl_8010D108:
    lfs f0, 0x54(r29)
    li r0, 0xa
    fneg f0, f0
    stfs f0, 0x54(r29)
    lfs f0, 0x5c(r29)
    fneg f0, f0
    stfs f0, 0x5c(r29)
    stw r0, 0xb8(r24)
lbl_8010D128:
    mr r3, r29
    bl fn_8010C084
    mr r3, r24
    bl fn_80107314
    lfs f1, lbl_8027A3DC(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_8010D4E4
lbl_8010D14C:
    lwz r4, 0x14(r29)
    lfs f0, lbl_8027A3E0(r2)
    lwz r3, 0x3c(r4)
    lfs f1, 0x38(r3)
    fadds f0, f1, f0
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r4)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    b lbl_8010D4E4
lbl_8010D178:
    lwz r3, 0x64(r24)
    bl fn_8004F550
    cmplwi r3, 0x0
    beq lbl_8010D198
    lwz r3, 0x64(r24)
    bl fn_8004F550
    mr r31, r3
    b lbl_8010D19C
lbl_8010D198:
    lwz r31, 0x64(r24)
lbl_8010D19C:
    lwz r0, 0xbc(r29)
    cmpwi r0, 0x3
    beq lbl_8010D2B0
    bge lbl_8010D1C4
    cmpwi r0, 0x1
    beq lbl_8010D1F8
    bge lbl_8010D21C
    cmpwi r0, 0x0
    bge lbl_8010D1D4
    b lbl_8010D374
lbl_8010D1C4:
    cmpwi r0, 0x5
    beq lbl_8010D2F0
    bge lbl_8010D374
    b lbl_8010D2D0
lbl_8010D1D4:
    cmplwi r31, 0x0
    beq lbl_8010D374
    lwz r0, 0x0(r31)
    clrlwi. r0, r0, 31
    beq lbl_8010D374
    mr r3, r31
    li r4, 0x1e
    bl heal_chr
    b lbl_8010D374
lbl_8010D1F8:
    cmplwi r31, 0x0
    beq lbl_8010D374
    lwz r0, 0x0(r31)
    clrlwi. r0, r0, 31
    beq lbl_8010D374
    mr r3, r31
    li r4, 0x32
    bl heal_chr
    b lbl_8010D374
lbl_8010D21C:
    cmplwi r31, 0x0
    beq lbl_8010D374
    lwz r0, 0x0(r31)
    clrlwi. r0, r0, 31
    beq lbl_8010D374
    lwz r0, 0x154(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_8010D294
    li r3, 0x1000
    li r4, 0x0
    bl fn_80109300
    lis r3, 0xff00
    addi r4, r1, 0xc
    addi r0, r3, 0xff
    stw r0, 0x984(r31)
    lwz r0, 0x984(r31)
    stw r0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_8009FD8C
    lwz r0, 0x154(r31)
    lis r3, lbl_80243688@ha
    addi r3, r3, lbl_80243688@l
    li r4, 0x258
    ori r0, r0, 0x1000
    stw r0, 0x154(r31)
    stw r31, 0xc0(r29)
    lwz r0, 0x4(r31)
    slwi r0, r0, 2
    stwx r4, r3, r0
    b lbl_8010D374
lbl_8010D294:
    lwz r0, 0x4(r31)
    lis r3, lbl_80243688@ha
    addi r3, r3, lbl_80243688@l
    li r4, 0x258
    slwi r0, r0, 2
    stwx r4, r3, r0
    b lbl_8010D374
lbl_8010D2B0:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x8(r3)
    clrrwi. r0, r0, 31
    beq lbl_8010D374
    li r3, 0x32
    bl fn_8000AB50
    b lbl_8010D374
lbl_8010D2D0:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x8(r3)
    clrrwi. r0, r0, 31
    beq lbl_8010D374
    li r3, 0xc8
    bl fn_8000AB50
    b lbl_8010D374
lbl_8010D2F0:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x4
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_8010D374
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f3, lbl_8027A3E4(r2)
    mr r25, r3
    lfs f2, lbl_8027A3D4(r2)
    li r3, 0x0
    stfs f3, 0x24(r25)
    lfs f1, lbl_8027A3E8(r2)
    stfs f3, 0x28(r25)
    stfs f3, 0x2c(r25)
    stfs f2, 0x14(r25)
    stfs f1, 0x18(r25)
    stfs f2, 0x1c(r25)
    lfs f0, 0x3c(r29)
    stfs f3, 0x10(r1)
    stfs f0, 0x8(r25)
    lfs f0, 0x40(r29)
    stfs f3, 0x14(r1)
    stfs f0, 0xc(r25)
    stfs f3, 0x18(r1)
    lfs f0, 0x44(r29)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f0, 0x10(r25)
    bl fn_80062090
    stfs f1, 0xc(r25)
lbl_8010D374:
    li r0, 0x2
    li r4, 0x14
    stw r0, 0xec(r29)
    li r3, 0x0
    lfd f1, lbl_8027A3F0(r2)
    li r0, 0x15
    stw r4, 0x114(r29)
    lfs f0, 0x3c(r29)
    stfs f0, 0xf0(r29)
    lfs f0, 0x40(r29)
    stfs f0, 0xf4(r29)
    lfs f0, 0x44(r29)
    stfs f0, 0xf8(r29)
    lfs f0, 0x3c(r29)
    stfs f0, 0x108(r29)
    lfs f0, 0x40(r29)
    fadd f0, f1, f0
    frsp f0, f0
    stfs f0, 0x10c(r29)
    lfs f0, 0x44(r29)
    stfs f0, 0x110(r29)
    stw r3, 0x118(r29)
    stw r0, 0xb8(r24)
    b lbl_8010D4E4
lbl_8010D3D4:
    lwz r0, 0xbc(r29)
    cmpwi r0, 0x2
    beq lbl_8010D40C
    bge lbl_8010D3E8
    b lbl_8010D3F0
lbl_8010D3E8:
    cmpwi r0, 0x5
    beq lbl_8010D4E4
lbl_8010D3F0:
    mr r3, r29
    bl fn_8010C100
    cmpwi r3, 0x0
    beq lbl_8010D4E4
    li r0, 0xee
    stw r0, 0xb8(r24)
    b lbl_8010D4E4
lbl_8010D40C:
    lwz r25, 0xc0(r29)
    cmplwi r25, 0x0
    beq lbl_8010D498
    mr r3, r29
    bl fn_8010C100
    cmpwi r3, 0x0
    beq lbl_8010D434
    li r3, 0x10
    li r4, 0x0
    bl fn_80109300
lbl_8010D434:
    lwz r0, 0x4(r25)
    lis r3, lbl_80243688@ha
    addi r4, r3, lbl_80243688@l
    slwi r5, r0, 2
    lwzx r3, r4, r5
    subic. r0, r3, 0x1
    stwx r0, r4, r5
    ble lbl_8010D464
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_8010D4E4
lbl_8010D464:
    li r0, 0xff
    addi r4, r1, 0x8
    stw r0, 0x984(r25)
    lwz r0, 0x984(r25)
    stw r0, 0x8(r1)
    lwz r3, 0x110(r25)
    bl fn_8009FD8C
    lwz r3, 0x154(r25)
    li r0, 0x0
    rlwinm r3, r3, 0, 20, 18
    stw r3, 0x154(r25)
    stw r0, 0xc0(r29)
    b lbl_8010D4E4
lbl_8010D498:
    mr r3, r29
    bl fn_8010C100
    cmpwi r3, 0x0
    beq lbl_8010D4E4
    li r0, 0xee
    stw r0, 0xb8(r24)
    b lbl_8010D4E4
lbl_8010D4B4:
    lwz r3, 0xc0(r24)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r24)
    bgt lbl_8010D4E4
    lwz r0, 0xbc(r24)
    stw r0, 0xb8(r24)
    b lbl_8010D4E4
lbl_8010D4D0:
    li r0, 0xf1
    stw r0, 0xb8(r24)
lbl_8010D4D8:
    li r0, -0x1
    li r28, 0x1
    stw r0, 0xb8(r24)
lbl_8010D4E4:
    mr r3, r28
    lmw r24, 0xa0(r1)
    lwz r0, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void fn_8010D4FC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x14
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x12
    beq lbl_8010D568
    bge lbl_8010D548
    cmpwi r0, 0x6
    bge lbl_8010D53C
    b lbl_8010D58C
lbl_8010D53C:
    cmpwi r0, 0x9
    bge lbl_8010D58C
    b lbl_8010D554
lbl_8010D548:
    cmpwi r0, 0x14
    bge lbl_8010D58C
    b lbl_8010D57C
lbl_8010D554:
    mr r4, r31
    li r3, 0x2
    li r5, 0x2
    bl fn_8010D5A0
    b lbl_8010D58C
lbl_8010D568:
    mr r4, r31
    li r3, 0x0
    li r5, 0x2
    bl fn_8010D5A0
    b lbl_8010D58C
lbl_8010D57C:
    mr r4, r31
    li r3, 0x1
    li r5, 0x2
    bl fn_8010D5A0
lbl_8010D58C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8010D5A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r5, 0x1
    stw r0, 0x14(r1)
    mr r0, r4
    beq lbl_8010D5C0
    cmpwi r5, 0x2
    bne lbl_8010D6F8
lbl_8010D5C0:
    cmpwi r3, 0x3
    beq lbl_8010D678
    bge lbl_8010D5E4
    cmpwi r3, 0x1
    beq lbl_8010D620
    bge lbl_8010D64C
    cmpwi r3, 0x0
    bge lbl_8010D5F4
    b lbl_8010D6F8
lbl_8010D5E4:
    cmpwi r3, 0x5
    beq lbl_8010D6D0
    bge lbl_8010D6F8
    b lbl_8010D6A4
lbl_8010D5F4:
    lis r3, lbl_802436B8@ha
    lwz r4, lbl_802773D8(r13)
    addi r6, r3, lbl_802436B8@l
    mr r3, r0
    lwz r7, 0x0(r6)
    mr r8, r5
    li r5, 0x15
    li r6, 0x0
    li r9, 0x19
    bl spawn_projectile
    b lbl_8010D6F8
lbl_8010D620:
    lis r3, lbl_802436B8@ha
    lwz r4, lbl_802773D8(r13)
    addi r6, r3, lbl_802436B8@l
    mr r3, r0
    lwz r7, 0x4(r6)
    mr r8, r5
    li r5, 0x15
    li r6, 0x1
    li r9, 0x19
    bl spawn_projectile
    b lbl_8010D6F8
lbl_8010D64C:
    lis r3, lbl_802436B8@ha
    lwz r4, lbl_802773D8(r13)
    addi r6, r3, lbl_802436B8@l
    mr r3, r0
    lwz r7, 0x8(r6)
    mr r8, r5
    li r5, 0x15
    li r6, 0x2
    li r9, 0x19
    bl spawn_projectile
    b lbl_8010D6F8
lbl_8010D678:
    lis r3, lbl_802436B8@ha
    lwz r4, lbl_802773D8(r13)
    addi r6, r3, lbl_802436B8@l
    mr r3, r0
    lwz r7, 0xc(r6)
    mr r8, r5
    li r5, 0x15
    li r6, 0x3
    li r9, 0x19
    bl spawn_projectile
    b lbl_8010D6F8
lbl_8010D6A4:
    lis r3, lbl_802436B8@ha
    lwz r4, lbl_802773D8(r13)
    addi r6, r3, lbl_802436B8@l
    mr r3, r0
    lwz r7, 0x10(r6)
    mr r8, r5
    li r5, 0x15
    li r6, 0x4
    li r9, 0x19
    bl spawn_projectile
    b lbl_8010D6F8
lbl_8010D6D0:
    lis r3, lbl_802436B8@ha
    lwz r4, lbl_802773D8(r13)
    addi r6, r3, lbl_802436B8@l
    mr r3, r0
    lwz r7, 0x14(r6)
    mr r8, r5
    li r5, 0x15
    li r6, 0x5
    li r9, 0x19
    bl spawn_projectile
lbl_8010D6F8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8010D708() {
    nofralloc
    li r0, 0x0
    lis r3, lbl_80243A50@ha
    stwu r0, lbl_80243A50@l(r3)
    lis r4, lbl_80243688@ha
    stw r0, 0x4(r3)
    stw r0, 0x8(r3)
    stw r0, 0x48(r3)
    stw r0, 0x4c(r3)
    stw r0, 0x50(r3)
    stwu r0, lbl_80243688@l(r4)
    stw r0, 0x90(r3)
    stw r0, 0x4(r4)
    stw r0, 0x94(r3)
    stw r0, 0x8(r4)
    stw r0, 0x98(r3)
    stw r0, 0xc(r4)
    stw r0, 0xd8(r3)
    stw r0, 0x10(r4)
    stw r0, 0xdc(r3)
    stw r0, 0x14(r4)
    stw r0, 0xe0(r3)
    stw r0, 0x18(r4)
    stw r0, 0x120(r3)
    stw r0, 0x1c(r4)
    stw r0, 0x124(r3)
    stw r0, 0x20(r4)
    stw r0, 0x128(r3)
    stw r0, 0x24(r4)
    stw r0, 0x168(r3)
    stw r0, 0x28(r4)
    stw r0, 0x16c(r3)
    stw r0, 0x170(r3)
    stw r0, 0x2c(r4)
    stw r0, lbl_802773BC(r13)
    stw r0, lbl_80277418(r13)
    blr
}

asm void fn_8010D798() {
    nofralloc
    cmpwi r3, 0x6
    bgelr
    lis r5, lbl_802436B8@ha
    slwi r0, r3, 2
    addi r3, r5, lbl_802436B8@l
    stwx r4, r3, r0
    blr
}

asm void fn_8010D7B4() {
    nofralloc
    stw r3, lbl_802773D8(r13)
    blr
}

asm void fn_8010D7BC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    lis r31, 0xff40
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    li r29, 0x0
    stw r28, 0x10(r1)
    mr r28, r3
lbl_8010D7E4:
    mr r3, r29
    bl get_projectiles
    lwz r30, 0x8(r3)
    b lbl_8010D82C
lbl_8010D7F4:
    lbz r3, 0xcc(r4)
    lwz r0, 0x4(r28)
    cmpw r3, r0
    bne lbl_8010D828
    lwz r0, 0x28(r4)
    cmpwi r0, 0x0
    beq lbl_8010D828
    lwz r0, 0x18(r4)
    cmpwi r0, -0x1
    beq lbl_8010D828
    lwz r3, 0x58(r4)
    addi r4, r31, 0x40c8
    bl fn_800676DC
lbl_8010D828:
    lwz r30, 0x8(r30)
lbl_8010D82C:
    lwz r4, 0x0(r30)
    cmplwi r4, 0x1
    bne lbl_8010D7F4
    addi r29, r29, 0x1
    cmpwi r29, 0x4
    blt lbl_8010D7E4
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010D864() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8010D890
    bl fn_8004F570
lbl_8010D890:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8010D8A4
    mr r3, r29
    bl fn_8004F550
lbl_8010D8A4:
    lis r3, lbl_802261C8@ha
    li r30, 0x0
    addi r31, r3, lbl_802261C8@l
lbl_8010D8B0:
    cmpwi r30, 0x4
    bge lbl_8010D8C8
    lwz r3, 0x970(r29)
    lwz r0, 0x0(r31)
    cmplw r3, r0
    bne lbl_8010D908
lbl_8010D8C8:
    mr r3, r30
    bl get_projectiles
    lwz r4, 0x8(r3)
    b lbl_8010D8FC
lbl_8010D8D8:
    lwz r0, 0x9c(r3)
    clrlwi. r0, r0, 31
    bne lbl_8010D8F8
    lwz r0, 0xc8(r3)
    cmplw r0, r29
    bne lbl_8010D8F8
    li r3, 0x1
    b lbl_8010D91C
lbl_8010D8F8:
    lwz r4, 0x8(r4)
lbl_8010D8FC:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_8010D8D8
lbl_8010D908:
    addi r30, r30, 0x1
    addi r31, r31, 0x4
    cmpwi r30, 0x5
    blt lbl_8010D8B0
    li r3, 0x0
lbl_8010D91C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010D938() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261C8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_802261C8@l
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r3
lbl_8010D960:
    cmpwi r30, 0x4
    bge lbl_8010D978
    lwz r3, 0x970(r29)
    lwz r0, 0x0(r31)
    cmplw r3, r0
    beq lbl_8010D9C4
lbl_8010D978:
    mr r3, r30
    bl get_projectiles
    lwz r4, 0x8(r3)
    b lbl_8010D9B8
lbl_8010D988:
    lwz r0, 0x9c(r3)
    clrlwi. r0, r0, 31
    bne lbl_8010D9B4
    lwz r0, 0x28(r3)
    cmpwi r0, 0x0
    beq lbl_8010D9B4
    lwz r0, 0x18(r3)
    cmpwi r0, -0x1
    beq lbl_8010D9B4
    li r3, 0x1
    b lbl_8010D9D8
lbl_8010D9B4:
    lwz r4, 0x8(r4)
lbl_8010D9B8:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_8010D988
lbl_8010D9C4:
    addi r30, r30, 0x1
    addi r31, r31, 0x4
    cmpwi r30, 0x5
    blt lbl_8010D960
    li r3, 0x0
lbl_8010D9D8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010D9F4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    li r28, 0x0
lbl_8010DA08:
    mr r3, r28
    bl get_projectiles
    lwz r31, 0x8(r3)
    b lbl_8010DA64
lbl_8010DA18:
    mr r29, r0
    li r27, 0x0
lbl_8010DA20:
    cmpw r28, r27
    beq lbl_8010DA54
    mr r3, r27
    bl get_projectiles
    lwz r30, 0x8(r3)
    b lbl_8010DA48
lbl_8010DA38:
    mr r3, r29
    li r5, 0x0
    bl fn_8005D350
    lwz r30, 0x8(r30)
lbl_8010DA48:
    lwz r4, 0x0(r30)
    cmplwi r4, 0x1
    bne lbl_8010DA38
lbl_8010DA54:
    addi r27, r27, 0x1
    cmpwi r27, 0x5
    blt lbl_8010DA20
    lwz r31, 0x8(r31)
lbl_8010DA64:
    lwz r0, 0x0(r31)
    cmplwi r0, 0x1
    bne lbl_8010DA18
    addi r28, r28, 0x1
    cmpwi r28, 0x5
    blt lbl_8010DA08
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void update_projectiles() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    li r30, 0x0
lbl_8010DAA8:
    mr r3, r30
    bl get_projectiles
    lwz r31, 0x8(r3)
    b lbl_8010DAC4
lbl_8010DAB8:
    mr r4, r30
    bl update_projectile
    lwz r31, 0x8(r31)
lbl_8010DAC4:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x1
    bne lbl_8010DAB8
    addi r30, r30, 0x1
    cmpwi r30, 0x5
    blt lbl_8010DAA8
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8010DAF4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x3c(r31)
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

asm void fn_8010DB34() {
    nofralloc
    stwu r1, -0x150(r1)
    mflr r0
    stw r0, 0x154(r1)
    stfd f31, 0x140(r1)
    psq_st f31, 0x148(r1), 0, 0
    stfd f30, 0x130(r1)
    psq_st f30, 0x138(r1), 0, 0
    stfd f29, 0x120(r1)
    psq_st f29, 0x128(r1), 0, 0
    stfd f28, 0x110(r1)
    psq_st f28, 0x118(r1), 0, 0
    stfd f27, 0x100(r1)
    psq_st f27, 0x108(r1), 0, 0
    stfd f26, 0xf0(r1)
    psq_st f26, 0xf8(r1), 0, 0
    stfd f25, 0xe0(r1)
    psq_st f25, 0xe8(r1), 0, 0
    stfd f24, 0xd0(r1)
    psq_st f24, 0xd8(r1), 0, 0
    stfd f23, 0xc0(r1)
    psq_st f23, 0xc8(r1), 0, 0
    stmw r16, 0x80(r1)
    lwz r5, 0x28(r3)
    mr r26, r4
    lwz r4, 0x24(r3)
    addi r3, r1, 0x44
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x44(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0x48(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x4c(r1)
    bl PSVECMag
    lfs f0, lbl_8027A410(r2)
    fcmpu cr0, f0, f1
    beq lbl_8010DC0C
    lfs f0, lbl_8027A414(r2)
    lfs f2, 0x44(r1)
    fdivs f3, f0, f1
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x5c(r1)
    stfs f1, 0x60(r1)
    stfs f0, 0x64(r1)
    b lbl_8010DC50
lbl_8010DC0C:
    lfs f1, 0x44(r1)
    addi r3, r1, 0x44
    lfs f0, lbl_8027A418(r2)
    fadds f0, f1, f0
    stfs f0, 0x44(r1)
    bl PSVECMag
    lfs f0, lbl_8027A414(r2)
    lfs f2, 0x44(r1)
    fdivs f3, f0, f1
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x5c(r1)
    stfs f1, 0x60(r1)
    stfs f0, 0x64(r1)
lbl_8010DC50:
    lwz r4, 0x50(r26)
    lwz r5, 0x34(r26)
    cmpw r4, r5
    blt lbl_8010DC7C
    lwz r3, 0x4c(r26)
    subi r27, r4, 0x1
    addi r3, r3, 0x1
    divw r0, r3, r5
    mullw r0, r0, r5
    subf r30, r0, r3
    b lbl_8010DC84
lbl_8010DC7C:
    li r30, 0x0
    mr r27, r4
lbl_8010DC84:
    addi r4, r30, 0x1
    lwz r0, 0x0(r26)
    divw r3, r4, r5
    rlwinm. r0, r0, 0, 28, 28
    mullw r0, r3, r5
    subf r29, r0, r4
    bne lbl_8010E368
    lbz r3, 0x27(r26)
    lis r4, 0x4330
    addi r5, r27, 0x1
    lwz r0, 0x24(r26)
    stw r3, 0x74(r1)
    xoris r3, r5, 0x8000
    lfd f1, lbl_8027A428(r2)
    mulli r23, r30, 0xc
    stw r4, 0x70(r1)
    lis r24, 0xcc01
    lfd f3, lbl_8027A420(r2)
    lfd f0, 0x70(r1)
    stw r3, 0x6c(r1)
    fsubs f1, f0, f1
    lfs f0, 0x28(r26)
    stw r4, 0x68(r1)
    lfs f4, 0x2c(r26)
    lfd f2, 0x68(r1)
    fmuls f1, f1, f0
    stw r3, 0x7c(r1)
    fsubs f2, f2, f3
    lwz r18, 0x48(r26)
    stw r4, 0x78(r1)
    lfs f31, lbl_8027A410(r2)
    lfd f0, 0x78(r1)
    fdivs f25, f4, f2
    stw r0, 0x10(r1)
    lfs f30, 0x5c(r1)
    lbz r20, 0x11(r1)
    lbz r19, 0x12(r1)
    lfs f28, 0x64(r1)
    fsubs f0, f0, f3
    lfs f29, 0x60(r1)
    lbz r25, 0x10(r1)
    fdivs f27, f1, f0
    b lbl_8010E0FC
lbl_8010DD30:
    lwz r0, 0x38(r4)
    fmr f24, f25
    fmr f26, f27
    lfs f23, lbl_8027A410(r2)
    add r3, r0, r23
    mr r31, r4
    lfs f0, 0x0(r3)
    mr r28, r30
    stfs f0, 0x44(r1)
    mr r17, r29
    li r16, 0x0
    lfs f1, 0x4(r3)
    stfs f0, 0x2c(r1)
    stfs f1, 0x48(r1)
    lfs f0, 0x8(r3)
    stfs f1, 0x30(r1)
    stfs f0, 0x4c(r1)
    stfs f0, 0x34(r1)
    b lbl_8010E0F0
lbl_8010DD7C:
    mulli r22, r17, 0xc
    lwz r0, 0x38(r31)
    addi r3, r1, 0x14
    mulli r21, r28, 0xc
    add r5, r0, r22
    lfs f0, 0x0(r5)
    add r4, r0, r21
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
    beq lbl_8010DE00
    lfs f0, lbl_8027A414(r2)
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
    b lbl_8010DE44
lbl_8010DE00:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A418(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A414(r2)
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
lbl_8010DE44:
    lfs f4, 0x1c(r1)
    addi r3, r1, 0x14
    lfs f3, 0x14(r1)
    lfs f5, 0x18(r1)
    fmuls f0, f4, f29
    fmuls f2, f3, f28
    fmuls f1, f5, f30
    fmsubs f0, f5, f28, f0
    fmsubs f2, f4, f30, f2
    fmsubs f1, f3, f29, f1
    stfs f0, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8010DEB4
    lfs f0, lbl_8027A414(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    b lbl_8010DEF8
lbl_8010DEB4:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A418(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A414(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
lbl_8010DEF8:
    fneg f5, f24
    lfs f2, 0x50(r1)
    lfs f1, 0x54(r1)
    li r3, 0x98
    lfs f0, 0x58(r1)
    fmuls f4, f2, f24
    lwz r0, 0x38(r31)
    fmuls f3, f1, f24
    fmuls f9, f0, f24
    stfs f4, 0x38(r1)
    add r4, r0, r22
    fmuls f8, f2, f5
    lfs f2, 0x0(r4)
    fmuls f7, f1, f5
    lfs f1, 0x4(r4)
    fmuls f6, f0, f5
    lfs f0, 0x8(r4)
    fadds f5, f2, f4
    fadds f4, f1, f3
    stfs f3, 0x3c(r1)
    fadds f3, f0, f9
    fadds f2, f2, f8
    li r4, 0x0
    stfs f9, 0x40(r1)
    fadds f1, f1, f7
    li r5, 0x6
    stfs f8, 0x20(r1)
    fadds f0, f0, f6
    stfs f7, 0x24(r1)
    stfs f6, 0x28(r1)
    stfs f5, 0x38(r1)
    stfs f4, 0x3c(r1)
    stfs f3, 0x40(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bl GXBegin
    lfs f2, 0x44(r1)
    fctiwz f1, f23
    fctiwz f0, f26
    li r6, 0x0
    stfs f2, -0x8000(r24)
    fmr f23, f26
    lfs f2, 0x38(r1)
    lfs f3, 0x48(r1)
    stfd f0, 0x70(r1)
    addi r4, r17, 0x1
    lfs f9, 0x3c(r1)
    fadds f24, f24, f25
    stfs f3, -0x8000(r24)
    fadds f26, f26, f27
    lfs f8, 0x40(r1)
    mr r28, r17
    stfd f1, 0x78(r1)
    lfs f1, 0x4c(r1)
    addi r16, r16, 0x1
    lfs f7, 0x2c(r1)
    stfs f1, -0x8000(r24)
    lfs f0, 0x20(r1)
    stb r25, -0x8000(r24)
    lwz r3, 0x7c(r1)
    stb r20, -0x8000(r24)
    lwz r0, 0x74(r1)
    stb r19, -0x8000(r24)
    lfs f6, 0x30(r1)
    stb r6, -0x8000(r24)
    lfs f3, 0x24(r1)
    stfs f2, -0x8000(r24)
    lfs f5, 0x34(r1)
    stfs f9, -0x8000(r24)
    lfs f2, 0x28(r1)
    stfs f8, -0x8000(r24)
    lfs f4, 0x20(r1)
    stb r25, -0x8000(r24)
    lfs f1, 0x38(r1)
    stb r20, -0x8000(r24)
    stb r19, -0x8000(r24)
    stb r6, -0x8000(r24)
    lwz r5, 0x38(r31)
    stfs f0, 0x2c(r1)
    add r5, r5, r21
    lfs f11, 0x8(r5)
    lfs f10, 0x4(r5)
    lfs f0, 0x0(r5)
    stfs f3, 0x30(r1)
    stfs f0, -0x8000(r24)
    stfs f10, -0x8000(r24)
    stfs f11, -0x8000(r24)
    stb r25, -0x8000(r24)
    stb r20, -0x8000(r24)
    stb r19, -0x8000(r24)
    stb r3, -0x8000(r24)
    lwz r3, 0x38(r31)
    stfs f2, 0x34(r1)
    add r3, r3, r22
    lfs f11, 0x8(r3)
    lfs f10, 0x4(r3)
    lfs f0, 0x0(r3)
    stfs f0, -0x8000(r24)
    stfs f10, -0x8000(r24)
    stfs f11, -0x8000(r24)
    stb r25, -0x8000(r24)
    stb r20, -0x8000(r24)
    stb r19, -0x8000(r24)
    stb r0, -0x8000(r24)
    stfs f7, -0x8000(r24)
    stfs f6, -0x8000(r24)
    stfs f5, -0x8000(r24)
    stb r25, -0x8000(r24)
    stb r20, -0x8000(r24)
    stb r19, -0x8000(r24)
    stb r6, -0x8000(r24)
    stfs f4, -0x8000(r24)
    stfs f3, -0x8000(r24)
    stfs f2, -0x8000(r24)
    stb r25, -0x8000(r24)
    stb r20, -0x8000(r24)
    stb r19, -0x8000(r24)
    stb r6, -0x8000(r24)
    lwz r3, 0x34(r26)
    divw r0, r4, r3
    stfs f1, 0x44(r1)
    stfs f9, 0x48(r1)
    stfs f8, 0x4c(r1)
    mullw r0, r0, r3
    subf r17, r0, r4
lbl_8010E0F0:
    cmpw r16, r27
    blt lbl_8010DD7C
    lwz r18, 0x8(r18)
lbl_8010E0FC:
    lwz r4, 0x0(r18)
    cmplwi r4, 0x1
    bne lbl_8010DD30
    cmpwi r28, 0x0
    bne lbl_8010E11C
    lwz r3, 0x50(r26)
    subi r0, r3, 0x1
    b lbl_8010E120
lbl_8010E11C:
    subi r0, r28, 0x1
lbl_8010E120:
    mulli r0, r0, 0xc
    lwz r4, 0x38(r31)
    addi r3, r1, 0x14
    mulli r21, r28, 0xc
    add r5, r4, r0
    lfs f0, 0x0(r5)
    add r4, r4, r21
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
    lfs f0, lbl_8027A410(r2)
    fcmpu cr0, f0, f1
    beq lbl_8010E1A8
    lfs f0, lbl_8027A414(r2)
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
    b lbl_8010E1EC
lbl_8010E1A8:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A418(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A414(r2)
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
lbl_8010E1EC:
    lfs f4, 0x2c(r26)
    li r3, 0x90
    lfs f2, 0x14(r1)
    li r4, 0x0
    lfs f1, 0x18(r1)
    li r5, 0x6
    lfs f0, 0x1c(r1)
    fmuls f3, f2, f4
    fmuls f2, f1, f4
    fmuls f1, f0, f4
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    lwz r0, 0x38(r31)
    add r6, r0, r21
    lfs f0, 0x0(r6)
    fadds f0, f0, f3
    stfs f0, 0x14(r1)
    lfs f0, 0x4(r6)
    fadds f0, f0, f2
    stfs f0, 0x18(r1)
    lfs f0, 0x8(r6)
    fadds f0, f0, f1
    stfs f0, 0x1c(r1)
    bl GXBegin
    lfs f1, 0x44(r1)
    fctiwz f0, f23
    lis r7, 0xcc01
    lbz r6, 0x10(r1)
    stfs f1, -0x8000(r7)
    li r5, 0x0
    lfs f2, 0x2c(r1)
    lfs f3, 0x48(r1)
    stfd f0, 0x78(r1)
    lfs f1, 0x30(r1)
    stfs f3, -0x8000(r7)
    lwz r3, 0x7c(r1)
    lfs f3, 0x4c(r1)
    stfd f0, 0x70(r1)
    lfs f0, 0x34(r1)
    stfs f3, -0x8000(r7)
    lwz r0, 0x74(r1)
    stb r6, -0x8000(r7)
    stb r20, -0x8000(r7)
    stb r19, -0x8000(r7)
    stb r5, -0x8000(r7)
    lfs f6, 0x14(r1)
    stfs f6, -0x8000(r7)
    lfs f7, 0x18(r1)
    stfs f7, -0x8000(r7)
    lfs f8, 0x1c(r1)
    stfs f8, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r20, -0x8000(r7)
    stb r19, -0x8000(r7)
    stb r5, -0x8000(r7)
    lwz r8, 0x38(r31)
    add r4, r8, r21
    lfsx f3, r8, r21
    lfs f5, 0x8(r4)
    lfs f4, 0x4(r4)
    stfs f3, -0x8000(r7)
    stfs f4, -0x8000(r7)
    stfs f5, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r20, -0x8000(r7)
    stb r19, -0x8000(r7)
    stb r3, -0x8000(r7)
    stfs f2, -0x8000(r7)
    stfs f1, -0x8000(r7)
    stfs f0, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r20, -0x8000(r7)
    stb r19, -0x8000(r7)
    stb r5, -0x8000(r7)
    stfs f6, -0x8000(r7)
    stfs f7, -0x8000(r7)
    stfs f8, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r20, -0x8000(r7)
    stb r19, -0x8000(r7)
    stb r5, -0x8000(r7)
    lwz r4, 0x38(r31)
    add r3, r4, r21
    lfsx f0, r4, r21
    lfs f2, 0x8(r3)
    lfs f1, 0x4(r3)
    stfs f0, -0x8000(r7)
    stfs f1, -0x8000(r7)
    stfs f2, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r20, -0x8000(r7)
    stb r19, -0x8000(r7)
    stb r0, -0x8000(r7)
    b lbl_8010EA10
lbl_8010E368:
    addi r3, r27, 0x1
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x78(r1)
    lfd f3, lbl_8027A420(r2)
    mulli r23, r30, 0xc
    stw r3, 0x7c(r1)
    lis r25, 0xcc01
    lfs f4, 0x2c(r26)
    lfd f0, 0x78(r1)
    stw r3, 0x74(r1)
    fsubs f2, f0, f3
    lfs f1, 0x28(r26)
    stw r0, 0x70(r1)
    lwz r21, 0x48(r26)
    lfd f0, 0x70(r1)
    fdivs f27, f4, f2
    lfs f31, lbl_8027A410(r2)
    lfs f28, 0x5c(r1)
    lfs f30, 0x64(r1)
    lfs f29, 0x60(r1)
    fsubs f0, f0, f3
    fdivs f26, f1, f0
    b lbl_8010E7B4
lbl_8010E3C8:
    lwz r0, 0x38(r4)
    fmr f25, f27
    fmr f24, f26
    lfs f23, lbl_8027A410(r2)
    add r3, r0, r23
    mr r31, r4
    lfs f0, 0x0(r3)
    mr r28, r30
    stfs f0, 0x44(r1)
    mr r22, r29
    li r24, 0x0
    lfs f1, 0x4(r3)
    stfs f0, 0x2c(r1)
    stfs f1, 0x48(r1)
    lfs f0, 0x8(r3)
    stfs f1, 0x30(r1)
    stfs f0, 0x4c(r1)
    stfs f0, 0x34(r1)
    b lbl_8010E7A8
lbl_8010E414:
    mulli r19, r22, 0xc
    lwz r0, 0x38(r31)
    addi r3, r1, 0x14
    mulli r20, r28, 0xc
    add r5, r0, r19
    lfs f0, 0x0(r5)
    add r4, r0, r20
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
    beq lbl_8010E498
    lfs f0, lbl_8027A414(r2)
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
    b lbl_8010E4DC
lbl_8010E498:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A418(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A414(r2)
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
lbl_8010E4DC:
    lfs f4, 0x1c(r1)
    addi r3, r1, 0x14
    lfs f3, 0x14(r1)
    lfs f5, 0x18(r1)
    fmuls f0, f4, f29
    fmuls f2, f3, f30
    fmuls f1, f5, f28
    fmsubs f0, f5, f30, f0
    fmsubs f2, f4, f28, f2
    fmsubs f1, f3, f29, f1
    stfs f0, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8010E54C
    lfs f0, lbl_8027A414(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    b lbl_8010E590
lbl_8010E54C:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A418(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A414(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
lbl_8010E590:
    fneg f6, f25
    lfs f3, 0x50(r1)
    lfs f2, 0x54(r1)
    fmr f1, f23
    lfs f0, 0x58(r1)
    fmuls f5, f3, f25
    lwz r0, 0x38(r31)
    fmuls f4, f2, f25
    fmuls f10, f0, f25
    stfs f5, 0x38(r1)
    add r3, r0, r19
    fmuls f9, f3, f6
    lfs f3, 0x0(r3)
    fmuls f8, f2, f6
    lfs f2, 0x4(r3)
    fmuls f7, f0, f6
    lfs f0, 0x8(r3)
    fadds f6, f3, f5
    fadds f5, f2, f4
    stfs f4, 0x3c(r1)
    fadds f4, f0, f10
    fadds f3, f3, f9
    addi r3, r1, 0xc
    stfs f10, 0x40(r1)
    fadds f2, f2, f8
    addi r4, r26, 0x24
    stfs f9, 0x20(r1)
    fadds f0, f0, f7
    stfs f8, 0x24(r1)
    stfs f7, 0x28(r1)
    stfs f6, 0x38(r1)
    stfs f5, 0x3c(r1)
    stfs f4, 0x40(r1)
    stfs f3, 0x20(r1)
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    bl fn_800E417C
    fmr f1, f24
    addi r3, r1, 0x8
    addi r4, r26, 0x24
    bl fn_800E417C
    li r3, 0x98
    li r4, 0x0
    li r5, 0x6
    bl GXBegin
    lfs f0, 0x44(r1)
    fmr f23, f24
    li r3, 0x0
    lfs f1, 0x38(r1)
    stfs f0, -0x8000(r25)
    addi r4, r22, 0x1
    lfs f9, 0x3c(r1)
    lfs f0, 0x48(r1)
    fadds f25, f25, f27
    lfs f8, 0x40(r1)
    fadds f24, f24, f26
    stfs f0, -0x8000(r25)
    mr r28, r22
    lfs f7, 0x2c(r1)
    lfs f2, 0x4c(r1)
    addi r24, r24, 0x1
    lfs f0, 0x20(r1)
    stfs f2, -0x8000(r25)
    lfs f6, 0x30(r1)
    stb r3, -0x8000(r25)
    lfs f3, 0x24(r1)
    stb r3, -0x8000(r25)
    lfs f5, 0x34(r1)
    stb r3, -0x8000(r25)
    lfs f2, 0x28(r1)
    stb r3, -0x8000(r25)
    lfs f4, 0x20(r1)
    stfs f1, -0x8000(r25)
    lfs f1, 0x38(r1)
    stfs f9, -0x8000(r25)
    stfs f8, -0x8000(r25)
    stb r3, -0x8000(r25)
    stb r3, -0x8000(r25)
    stb r3, -0x8000(r25)
    stb r3, -0x8000(r25)
    lwz r0, 0x38(r31)
    stfs f0, 0x2c(r1)
    add r5, r0, r20
    lfs f11, 0x8(r5)
    lfs f10, 0x4(r5)
    lfs f0, 0x0(r5)
    stfs f3, 0x30(r1)
    stfs f0, -0x8000(r25)
    stfs f10, -0x8000(r25)
    stfs f11, -0x8000(r25)
    lbz r0, 0xc(r1)
    stfs f2, 0x34(r1)
    stb r0, -0x8000(r25)
    lbz r0, 0xd(r1)
    stb r0, -0x8000(r25)
    lbz r0, 0xe(r1)
    stb r0, -0x8000(r25)
    stb r3, -0x8000(r25)
    lwz r0, 0x38(r31)
    add r5, r0, r19
    lfs f11, 0x8(r5)
    lfs f10, 0x4(r5)
    lfs f0, 0x0(r5)
    stfs f0, -0x8000(r25)
    stfs f10, -0x8000(r25)
    stfs f11, -0x8000(r25)
    lbz r0, 0x8(r1)
    stb r0, -0x8000(r25)
    lbz r0, 0x9(r1)
    stb r0, -0x8000(r25)
    lbz r0, 0xa(r1)
    stb r0, -0x8000(r25)
    stb r3, -0x8000(r25)
    stfs f7, -0x8000(r25)
    stfs f6, -0x8000(r25)
    stfs f5, -0x8000(r25)
    stb r3, -0x8000(r25)
    stb r3, -0x8000(r25)
    stb r3, -0x8000(r25)
    stb r3, -0x8000(r25)
    stfs f4, -0x8000(r25)
    stfs f3, -0x8000(r25)
    stfs f2, -0x8000(r25)
    stb r3, -0x8000(r25)
    stb r3, -0x8000(r25)
    stb r3, -0x8000(r25)
    stb r3, -0x8000(r25)
    lwz r3, 0x34(r26)
    divw r0, r4, r3
    stfs f1, 0x44(r1)
    stfs f9, 0x48(r1)
    stfs f8, 0x4c(r1)
    mullw r0, r0, r3
    subf r22, r0, r4
lbl_8010E7A8:
    cmpw r24, r27
    blt lbl_8010E414
    lwz r21, 0x8(r21)
lbl_8010E7B4:
    lwz r4, 0x0(r21)
    cmplwi r4, 0x1
    bne lbl_8010E3C8
    cmpwi r28, 0x0
    bne lbl_8010E7D4
    lwz r3, 0x50(r26)
    subi r0, r3, 0x1
    b lbl_8010E7D8
lbl_8010E7D4:
    subi r0, r28, 0x1
lbl_8010E7D8:
    mulli r0, r0, 0xc
    lwz r4, 0x38(r31)
    addi r3, r1, 0x14
    mulli r16, r28, 0xc
    add r5, r4, r0
    lfs f0, 0x0(r5)
    add r4, r4, r16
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
    lfs f0, lbl_8027A410(r2)
    fcmpu cr0, f0, f1
    beq lbl_8010E860
    lfs f0, lbl_8027A414(r2)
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
    b lbl_8010E8A4
lbl_8010E860:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A418(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A414(r2)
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
lbl_8010E8A4:
    lfs f4, 0x2c(r26)
    li r3, 0x90
    lfs f2, 0x14(r1)
    li r4, 0x0
    lfs f1, 0x18(r1)
    li r5, 0x6
    lfs f0, 0x1c(r1)
    fmuls f3, f2, f4
    fmuls f2, f1, f4
    fmuls f1, f0, f4
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    lwz r0, 0x38(r31)
    add r6, r0, r16
    lfs f0, 0x0(r6)
    fadds f0, f0, f3
    stfs f0, 0x14(r1)
    lfs f0, 0x4(r6)
    fadds f0, f0, f2
    stfs f0, 0x18(r1)
    lfs f0, 0x8(r6)
    fadds f0, f0, f1
    stfs f0, 0x1c(r1)
    bl GXBegin
    lfs f0, 0x44(r1)
    lis r4, 0xcc01
    li r0, 0x0
    lfs f2, 0x2c(r1)
    stfs f0, -0x8000(r4)
    lfs f1, 0x30(r1)
    lfs f3, 0x48(r1)
    lfs f0, 0x34(r1)
    stfs f3, -0x8000(r4)
    lfs f3, 0x4c(r1)
    stfs f3, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    lfs f6, 0x14(r1)
    stfs f6, -0x8000(r4)
    lfs f7, 0x18(r1)
    stfs f7, -0x8000(r4)
    lfs f8, 0x1c(r1)
    stfs f8, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    lwz r5, 0x38(r31)
    add r3, r5, r16
    lfsx f3, r5, r16
    lfs f5, 0x8(r3)
    lfs f4, 0x4(r3)
    stfs f3, -0x8000(r4)
    stfs f4, -0x8000(r4)
    stfs f5, -0x8000(r4)
    lbz r6, 0xc(r1)
    stb r6, -0x8000(r4)
    lbz r7, 0xd(r1)
    stb r7, -0x8000(r4)
    lbz r8, 0xe(r1)
    stb r8, -0x8000(r4)
    stb r0, -0x8000(r4)
    stfs f2, -0x8000(r4)
    stfs f1, -0x8000(r4)
    stfs f0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stfs f6, -0x8000(r4)
    stfs f7, -0x8000(r4)
    stfs f8, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    lwz r5, 0x38(r31)
    add r3, r5, r16
    lfsx f0, r5, r16
    lfs f2, 0x8(r3)
    lfs f1, 0x4(r3)
    stfs f0, -0x8000(r4)
    stfs f1, -0x8000(r4)
    stfs f2, -0x8000(r4)
    stb r6, -0x8000(r4)
    stb r7, -0x8000(r4)
    stb r8, -0x8000(r4)
    stb r0, -0x8000(r4)
lbl_8010EA10:
    psq_l f31, 0x148(r1), 0, 0
    lfd f31, 0x140(r1)
    psq_l f30, 0x138(r1), 0, 0
    lfd f30, 0x130(r1)
    psq_l f29, 0x128(r1), 0, 0
    lfd f29, 0x120(r1)
    psq_l f28, 0x118(r1), 0, 0
    lfd f28, 0x110(r1)
    psq_l f27, 0x108(r1), 0, 0
    lfd f27, 0x100(r1)
    psq_l f26, 0xf8(r1), 0, 0
    lfd f26, 0xf0(r1)
    psq_l f25, 0xe8(r1), 0, 0
    lfd f25, 0xe0(r1)
    psq_l f24, 0xd8(r1), 0, 0
    lfd f24, 0xd0(r1)
    psq_l f23, 0xc8(r1), 0, 0
    lfd f23, 0xc0(r1)
    lmw r16, 0x80(r1)
    lwz r0, 0x154(r1)
    mtlr r0
    addi r1, r1, 0x150
    blr
}

asm void fn_8010EA6C() {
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
    lwz r0, lbl_8027A408(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A40C(r2)
    addi r4, r1, 0x8
    li r3, 0x4
    stw r0, 0x8(r1)
    bl GXSetChanMatColor
    li r3, 0x1
    li r4, 0x1
    li r5, 0x0
    bl GXSetZMode
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8010EB2C
    li r3, 0x3
    li r4, 0x4
    li r5, 0x3
    li r6, 0x0
    bl GXSetBlendMode
    b lbl_8010EB40
lbl_8010EB2C:
    li r3, 0x1
    li r4, 0x4
    li r5, 0x1
    li r6, 0x0
    bl GXSetBlendMode
lbl_8010EB40:
    li r3, 0x0
    bl GXSetNumTexGens
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0xff
    li r5, 0xff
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
    li r5, 0xc
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x7
    li r5, 0x6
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

asm void fn_8010EC40() {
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
    bne lbl_8010ED08
    lwz r0, 0x4(r31)
    cmpwi r0, 0x15
    blt lbl_8010ED08
    lwz r0, 0x50(r31)
    cmpwi r0, 0x1
    blt lbl_8010ED08
    lwz r4, 0x10(r31)
    lwz r4, 0xd8(r4)
    lwz r0, 0x0(r4)
    clrlwi. r0, r0, 31
    bne lbl_8010ED08
    mr r4, r31
    bl fn_8010EA6C
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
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
    mr r3, r30
    mr r4, r31
    bl fn_8010DB34
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8010ED08:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8010ED20() {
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
    stfd f27, 0x50(r1)
    psq_st f27, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    stw r28, 0x40(r1)
    mr r31, r3
    lfs f30, lbl_8027A414(r2)
    lwz r28, 0x48(r3)
    lis r30, 0x4330
    lfs f31, lbl_8027A430(r2)
    lfd f29, lbl_8027A420(r2)
    b lbl_8010EF04
lbl_8010ED80:
    lwz r3, 0x10(r29)
    addi r4, r29, 0x2c
    addi r5, r1, 0x2c
    bl PSMTXMultVec
    lwz r0, 0x38(r31)
    li r6, 0x0
    stw r30, 0x38(r1)
    xoris r0, r0, 0x8000
    lwz r4, 0x4c(r31)
    stw r0, 0x3c(r1)
    lwz r5, 0x50(r31)
    lfd f0, 0x38(r1)
    lfs f1, lbl_8027A410(r2)
    fsubs f0, f0, f29
    fdivs f0, f30, f0
    b lbl_8010EEA0
lbl_8010EDC0:
    fsubs f3, f30, f1
    mulli r0, r4, 0xc
    fmuls f2, f1, f1
    lwz r3, 0x38(r29)
    lfs f10, 0x20(r29)
    addi r4, r4, 0x1
    fmuls f4, f3, f3
    lfs f6, 0x14(r29)
    fmadds f28, f3, f1, f31
    lfs f3, 0x18(r29)
    fmuls f27, f2, f31
    lfs f9, 0x24(r29)
    fmuls f13, f4, f31
    lfs f4, 0x2c(r1)
    fmuls f7, f6, f28
    lfs f5, 0x1c(r29)
    fmuls f11, f3, f28
    lfs f8, 0x28(r29)
    fmuls f10, f10, f13
    lfs f2, 0x30(r1)
    fmuls f12, f9, f13
    lfs f3, 0x34(r1)
    fmuls f9, f4, f27
    stfs f7, 0x14(r1)
    fmuls f4, f8, f13
    stfs f10, 0x20(r1)
    fadds f6, f10, f7
    add r3, r3, r0
    fmuls f10, f5, f28
    stfs f12, 0x24(r1)
    fmuls f8, f2, f27
    stfs f4, 0x28(r1)
    fadds f5, f12, f11
    addi r5, r5, 0x1
    fmuls f7, f3, f27
    stfs f11, 0x18(r1)
    fadds f2, f6, f9
    stfs f10, 0x1c(r1)
    fadds f4, f4, f10
    addi r6, r6, 0x1
    fadds f3, f5, f8
    stfs f9, 0x8(r1)
    stfs f2, 0x0(r3)
    fadds f2, f4, f7
    fadds f1, f1, f0
    stfs f3, 0x4(r3)
    stfs f2, 0x8(r3)
    lwz r3, 0x34(r31)
    stfs f8, 0xc(r1)
    divw r0, r4, r3
    stfs f7, 0x10(r1)
    stfs f6, 0x20(r1)
    stfs f5, 0x24(r1)
    stfs f4, 0x28(r1)
    mullw r0, r0, r3
    subf r4, r0, r4
lbl_8010EEA0:
    lwz r0, 0x38(r31)
    cmpw r6, r0
    blt lbl_8010EDC0
    mulli r0, r4, 0xc
    lwz r3, 0x38(r29)
    lfs f0, 0x2c(r1)
    add r3, r3, r0
    stfs f0, 0x0(r3)
    lfs f0, 0x30(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x34(r1)
    stfs f0, 0x8(r3)
    lfs f0, 0x14(r29)
    stfs f0, 0x20(r29)
    lfs f0, 0x18(r29)
    stfs f0, 0x24(r29)
    lfs f0, 0x1c(r29)
    stfs f0, 0x28(r29)
    lfs f0, 0x2c(r1)
    stfs f0, 0x14(r29)
    lfs f0, 0x30(r1)
    stfs f0, 0x18(r29)
    lfs f0, 0x34(r1)
    stfs f0, 0x1c(r29)
    lwz r28, 0x8(r28)
lbl_8010EF04:
    lwz r29, 0x0(r28)
    cmplwi r29, 0x1
    bne lbl_8010ED80
    stw r4, 0x4c(r31)
    lwz r0, 0x34(r31)
    cmpw r5, r0
    ble lbl_8010EF28
    stw r0, 0x50(r31)
    b lbl_8010EF2C
lbl_8010EF28:
    stw r5, 0x50(r31)
lbl_8010EF2C:
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    psq_l f28, 0x68(r1), 0, 0
    lfd f28, 0x60(r1)
    psq_l f27, 0x58(r1), 0, 0
    lfd f27, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    lwz r0, 0xa4(r1)
    lwz r28, 0x40(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8010EF74() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    li r31, 0x0
    stw r30, 0x28(r1)
    mr r30, r3
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    beq lbl_8010EFF8
    clrlwi. r0, r4, 31
    beq lbl_8010EFB8
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_8010F2E4
lbl_8010EFB8:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8010EFF0
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_8010EFF0
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_8010EFF0
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_8010F2E4
lbl_8010EFF0:
    li r3, 0x0
    b lbl_8010F2E4
lbl_8010EFF8:
    lwz r0, 0x14(r30)
    cmplwi r0, 0x0
    beq lbl_8010F074
    rlwinm. r0, r0, 0, 29, 30
    beq lbl_8010F058
    lwz r0, 0x4(r30)
    cmpwi r0, 0x1f
    bge lbl_8010F058
    lwz r0, 0x20(r30)
    stw r0, 0x1c(r30)
    lwz r0, 0x1c(r30)
    cmpwi r0, 0x0
    bgt lbl_8010F038
    li r0, 0xf0
    stw r0, 0x4(r30)
    b lbl_8010F058
lbl_8010F038:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8010F050
    li r0, 0x1f
    stw r0, 0x4(r30)
    b lbl_8010F058
lbl_8010F050:
    li r0, 0x29
    stw r0, 0x4(r30)
lbl_8010F058:
    lwz r0, 0x14(r30)
    clrlwi. r0, r0, 31
    beq lbl_8010F06C
    li r0, 0xf0
    stw r0, 0x4(r30)
lbl_8010F06C:
    li r0, 0x0
    stw r0, 0x14(r30)
lbl_8010F074:
    lwz r5, 0x4(r30)
    cmpwi r5, 0xf2
    bge lbl_8010F088
    cmpwi r5, 0xf0
    bge lbl_8010F0D0
lbl_8010F088:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_8010F0A0
    li r3, 0x0
    b lbl_8010F2E4
lbl_8010F0A0:
    lwz r4, 0x10(r30)
    lwz r3, 0xd8(r4)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_8010F0BC
    li r3, 0x0
    b lbl_8010F2E4
lbl_8010F0BC:
    lwz r0, 0x9c(r4)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8010F0D0
    li r3, 0x0
    b lbl_8010F2E4
lbl_8010F0D0:
    cmpwi r5, 0x1f
    beq lbl_8010F254
    bge lbl_8010F10C
    cmpwi r5, 0xb
    beq lbl_8010F170
    bge lbl_8010F0F4
    cmpwi r5, 0x0
    beq lbl_8010F130
    b lbl_8010F2E0
lbl_8010F0F4:
    cmpwi r5, 0x16
    beq lbl_8010F248
    bge lbl_8010F2E0
    cmpwi r5, 0x15
    bge lbl_8010F1EC
    b lbl_8010F2E0
lbl_8010F10C:
    cmpwi r5, 0xf0
    beq lbl_8010F2B8
    bge lbl_8010F124
    cmpwi r5, 0x29
    beq lbl_8010F25C
    b lbl_8010F2E0
lbl_8010F124:
    cmpwi r5, 0xf2
    bge lbl_8010F2E0
    b lbl_8010F2C0
lbl_8010F130:
    lwz r28, 0x48(r30)
    b lbl_8010F15C
lbl_8010F138:
    lwz r3, 0x10(r29)
    addi r4, r29, 0x2c
    addi r5, r29, 0x14
    bl PSMTXMultVec
    lwz r3, 0x10(r29)
    addi r4, r29, 0x2c
    addi r5, r29, 0x20
    bl PSMTXMultVec
    lwz r28, 0x8(r28)
lbl_8010F15C:
    lwz r29, 0x0(r28)
    cmplwi r29, 0x1
    bne lbl_8010F138
    li r0, 0xb
    stw r0, 0x4(r30)
lbl_8010F170:
    lwz r29, 0x48(r30)
    b lbl_8010F1A4
lbl_8010F178:
    lfs f0, 0x14(r3)
    addi r4, r3, 0x2c
    addi r5, r3, 0x14
    stfs f0, 0x20(r3)
    lfs f0, 0x18(r3)
    stfs f0, 0x24(r3)
    lfs f0, 0x1c(r3)
    stfs f0, 0x28(r3)
    lwz r3, 0x10(r3)
    bl PSMTXMultVec
    lwz r29, 0x8(r29)
lbl_8010F1A4:
    lwz r3, 0x0(r29)
    cmplwi r3, 0x1
    bne lbl_8010F178
    lwz r3, 0x18(r30)
    subic. r0, r3, 0x1
    stw r0, 0x18(r30)
    bgt lbl_8010F2E0
    li r0, 0x0
    stw r0, 0x4c(r30)
    lwz r0, 0x1c(r30)
    cmpwi r0, 0x0
    bgt lbl_8010F1E0
    li r0, 0x16
    stw r0, 0x4(r30)
    b lbl_8010F2E0
lbl_8010F1E0:
    li r0, 0x15
    stw r0, 0x4(r30)
    b lbl_8010F2E0
lbl_8010F1EC:
    mr r3, r30
    bl fn_8010ED20
    lwz r3, 0x1c(r30)
    subic. r0, r3, 0x1
    stw r0, 0x1c(r30)
    bgt lbl_8010F2E0
    lwz r0, 0x20(r30)
    stw r0, 0x1c(r30)
    lwz r0, 0x1c(r30)
    cmpwi r0, 0x0
    bgt lbl_8010F224
    li r0, 0xf0
    stw r0, 0x4(r30)
    b lbl_8010F2E0
lbl_8010F224:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_8010F23C
    li r0, 0x1f
    stw r0, 0x4(r30)
    b lbl_8010F2E0
lbl_8010F23C:
    li r0, 0x29
    stw r0, 0x4(r30)
    b lbl_8010F2E0
lbl_8010F248:
    mr r3, r30
    bl fn_8010ED20
    b lbl_8010F2E0
lbl_8010F254:
    mr r3, r30
    bl fn_8010ED20
lbl_8010F25C:
    lwz r4, 0x1c(r30)
    lis r3, 0x4330
    lwz r0, 0x20(r30)
    xoris r4, r4, 0x8000
    stw r3, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027A420(r2)
    stw r4, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x28(r30)
    lwz r3, 0x1c(r30)
    subic. r0, r3, 0x1
    stw r0, 0x1c(r30)
    bgt lbl_8010F2E0
    li r0, 0xf0
    stw r0, 0x4(r30)
    b lbl_8010F2E0
lbl_8010F2B8:
    li r0, 0xf1
    stw r0, 0x4(r30)
lbl_8010F2C0:
    lwz r3, 0x8(r30)
    bl fn_801D7E68
    lwz r3, 0x10(r30)
    li r4, 0x0
    li r0, -0x1
    li r31, 0x1
    stw r4, 0x1f8(r3)
    stw r0, 0x4(r30)
lbl_8010F2E0:
    mr r3, r31
lbl_8010F2E4:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8010F304() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802233A8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    addi r3, r5, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_8010F344
    li r3, 0x0
    b lbl_8010F528
lbl_8010F344:
    lis r3, fn_8010EF74@ha
    lwz r5, lbl_802773E0(r13)
    addi r4, r3, fn_8010EF74@l
    li r3, 0x10
    bl fn_80014F24
    mr. r30, r3
    bne lbl_8010F368
    li r3, 0x0
    b lbl_8010F528
lbl_8010F368:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_8010EC40@ha
    li r5, 0x19
    addi r4, r4, fn_8010EC40@l
    mr r31, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_8010DAF4@ha
    mr r3, r31
    addi r5, r4, fn_8010DAF4@l
    mr r6, r30
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r30
    li r4, 0x0
    li r5, 0x54
    bl memset
    li r0, 0x1
    lis r3, lbl_80222BA8@ha
    stw r0, 0x40(r30)
    addi r4, r30, 0x40
    li r0, 0x0
    lfd f3, lbl_8027A438(r2)
    stw r4, 0x44(r30)
    addi r3, r3, lbl_80222BA8@l
    lfd f1, lbl_8027A440(r2)
    stw r4, 0x48(r30)
    lfs f0, lbl_8027A414(r2)
    lwz r4, 0x0(r29)
    stw r4, 0x0(r30)
    stw r0, 0x4(r30)
    lwz r0, 0xc8(r28)
    stw r0, 0xc(r30)
    stw r31, 0x8(r30)
    stw r28, 0x10(r30)
    lwz r0, 0x4(r29)
    stw r0, 0x30(r30)
    lwz r0, 0xc(r29)
    stw r0, 0x38(r30)
    lwz r4, 0x8(r29)
    lwz r0, 0x38(r30)
    mullw r0, r4, r0
    stw r0, 0x34(r30)
    lfs f2, 0x10(r29)
    fmul f2, f3, f2
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0x2c(r30)
    stfs f0, 0x28(r30)
    lwz r0, 0x18(r29)
    stw r0, 0x18(r30)
    lwz r0, 0x1c(r29)
    stw r0, 0x1c(r30)
    lwz r0, 0x20(r29)
    stw r0, 0x20(r30)
    lbz r0, 0x14(r29)
    stb r0, 0x24(r30)
    lbz r0, 0x15(r29)
    stb r0, 0x25(r30)
    lbz r0, 0x16(r29)
    stb r0, 0x26(r30)
    lbz r0, 0x17(r29)
    stb r0, 0x27(r30)
    lwz r0, 0x34(r30)
    lwz r5, 0x30(r30)
    mulli r4, r0, 0xc
    addi r0, r4, 0x3c
    mullw r31, r5, r0
    mr r4, r31
    bl F_LoadMalloc
    mr r5, r31
    mr r31, r3
    li r4, 0x0
    bl memset
    stw r31, 0x3c(r30)
    mr r8, r29
    addi r3, r30, 0x40
    li r10, 0x0
    b lbl_8010F518
lbl_8010F4B4:
    lwz r0, 0x34(r30)
    addi r9, r31, 0x3c
    mr r7, r31
    addi r10, r10, 0x1
    stw r9, 0x38(r31)
    mulli r4, r0, 0xc
    addi r5, r7, 0x4
    lwz r0, 0x24(r8)
    addi r8, r8, 0x4
    lwz r6, 0xd8(r28)
    add r31, r9, r4
    mulli r4, r0, 0xb4
    lwz r6, 0x3c(r6)
    addi r0, r4, 0xa8
    lwzx r4, r6, r0
    addi r0, r4, 0x44
    stw r0, 0x10(r7)
    stw r30, 0x0(r7)
    lwz r4, 0x48(r30)
    stw r5, 0x4(r4)
    stw r7, 0x4(r7)
    stw r3, 0x8(r7)
    lwz r0, 0x48(r30)
    stw r0, 0xc(r7)
    stw r5, 0x48(r30)
lbl_8010F518:
    lwz r0, 0x30(r30)
    cmpw r10, r0
    blt lbl_8010F4B4
    mr r3, r30
lbl_8010F528:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010F548() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    lwz r4, lbl_802773E0(r13)
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_802773E0(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8010F57C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x3c
    li r4, 0x54
    stw r0, 0x14(r1)
    bl fn_80014FBC
    stw r3, lbl_802773E0(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8010F5A8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80222FB0@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lha r0, lbl_80222FB0@l(r4)
    cmpwi r0, 0x0
    beq lbl_8010F5E4
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 4, 4
    bne lbl_8010F67C
lbl_8010F5E4:
    li r29, 0x0
    li r30, 0x0
    b lbl_8010F670
lbl_8010F5F0:
    lwz r0, 0x3c(r31)
    add r4, r0, r30
    lwz r28, 0xa8(r4)
    cmplwi r28, 0x0
    beq lbl_8010F668
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_8010F668
    rlwinm. r0, r3, 0, 23, 25
    beq lbl_8010F668
    rlwinm r0, r3, 0, 26, 22
    cmplwi r28, 0x0
    stw r0, 0x0(r4)
    beq lbl_8010F668
    bne lbl_8010F63C
    la r3, lbl_8027A448(r2)
    li r4, 0x25d
    la r5, lbl_8027A450(r2)
    bl __assert
lbl_8010F63C:
    lwz r4, 0x14(r28)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8010F658
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8010F658
    li r3, 0x1
lbl_8010F658:
    cmpwi r3, 0x0
    bne lbl_8010F668
    mr r3, r28
    bl HSD_JObjSetMtxDirtySub
lbl_8010F668:
    addi r30, r30, 0xb4
    addi r29, r29, 0x1
lbl_8010F670:
    lwz r0, 0x38(r31)
    cmpw r29, r0
    blt lbl_8010F5F0
lbl_8010F67C:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_8010F698
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 3, 3
    bne lbl_8010F6B8
lbl_8010F698:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8010F6B0
    lwz r3, 0x34(r31)
    bl HSD_JObjAnimAll
    b lbl_8010F6B8
lbl_8010F6B0:
    lwz r3, 0x34(r31)
    bl HSD_JObjCheckDependAll
lbl_8010F6B8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010F6D8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    li r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    bl fn_8010F5A8
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_8010F71C
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 4, 4
    bne lbl_8010F7C0
lbl_8010F71C:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8010F740
    lis r4, fn_8010F804@ha
    lwz r3, 0x34(r31)
    addi r4, r4, fn_8010F804@l
    li r5, 0x0
    bl HSD_JObjWalkTree
    b lbl_8010F7C0
lbl_8010F740:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8010F7C0
    li r29, 0x0
    li r30, 0x0
    b lbl_8010F7B4
lbl_8010F754:
    lwz r3, 0x3c(r31)
    addi r0, r30, 0xa8
    lwzx r28, r3, r0
    cmplwi r28, 0x0
    beq lbl_8010F7AC
    beq lbl_8010F7AC
    bne lbl_8010F780
    la r3, lbl_8027A448(r2)
    li r4, 0x25d
    la r5, lbl_8027A450(r2)
    bl __assert
lbl_8010F780:
    lwz r4, 0x14(r28)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8010F79C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8010F79C
    li r3, 0x1
lbl_8010F79C:
    cmpwi r3, 0x0
    beq lbl_8010F7AC
    mr r3, r28
    bl HSD_JObjSetupMatrixSub
lbl_8010F7AC:
    addi r30, r30, 0xb4
    addi r29, r29, 0x1
lbl_8010F7B4:
    lwz r0, 0x38(r31)
    cmpw r29, r0
    blt lbl_8010F754
lbl_8010F7C0:
    lwz r3, 0x3c(r31)
    cmplwi r3, 0x0
    beq lbl_8010F7E4
    lwz r3, 0xa8(r3)
    cmplwi r3, 0x0
    beq lbl_8010F7E4
    addi r3, r3, 0x44
    addi r4, r31, 0x70
    bl PSMTXCopy
lbl_8010F7E4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010F804() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_8010F85C
    bne lbl_8010F830
    la r3, lbl_8027A448(r2)
    li r4, 0x25d
    la r5, lbl_8027A450(r2)
    bl __assert
lbl_8010F830:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8010F84C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8010F84C
    li r3, 0x1
lbl_8010F84C:
    cmpwi r3, 0x0
    beq lbl_8010F85C
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_8010F85C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8010F870() {
    nofralloc
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8010F884
    lwz r3, 0x28(r3)
    b lbl_8010F888
lbl_8010F884:
    lwz r3, 0x24(r3)
lbl_8010F888:
    lha r0, 0x0(r3)
    lwz r4, 0x3c(r4)
    cmpw r5, r0
    bge lbl_8010F8A4
    slwi r0, r5, 1
    add r3, r3, r0
    lha r5, 0x2(r3)
lbl_8010F8A4:
    mulli r0, r5, 0xb4
    add r3, r4, r0
    lwz r3, 0xa8(r3)
    addi r3, r3, 0x44
    blr
}

asm void fn_8010F8B8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    cmpwi r5, 0x1
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r6
    stw r30, 0x28(r1)
    mr r30, r4
    stw r29, 0x24(r1)
    mr r29, r3
    beq lbl_8010F918
    bge lbl_8010F8F4
    cmpwi r5, 0x0
    bge lbl_8010F900
    b lbl_8010F944
lbl_8010F8F4:
    cmpwi r5, 0x3
    bge lbl_8010F944
    b lbl_8010F930
lbl_8010F900:
    lfs f0, lbl_8027A45C(r2)
    lfs f1, lbl_8027A458(r2)
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    b lbl_8010F944
lbl_8010F918:
    lfs f1, lbl_8027A45C(r2)
    lfs f0, lbl_8027A458(r2)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
    b lbl_8010F944
lbl_8010F930:
    lfs f1, lbl_8027A45C(r2)
    lfs f0, lbl_8027A458(r2)
    stfs f1, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_8010F944:
    lfs f6, 0x8(r31)
    addi r3, r1, 0x8
    lfs f5, 0x18(r1)
    lfs f3, 0x14(r1)
    lfs f7, 0x4(r31)
    fmuls f0, f6, f5
    lfs f2, 0x1c(r1)
    lfs f4, 0x0(r31)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x8(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x10(r1)
    stfs f0, 0xc(r1)
    bl PSVECMag
    lfs f0, lbl_8027A45C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8010F9C0
    lfs f0, lbl_8027A458(r2)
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
lbl_8010F9C0:
    lfs f6, 0x10(r1)
    addi r3, r1, 0x14
    lfs f5, 0x4(r31)
    lfs f3, 0x0(r31)
    lfs f7, 0xc(r1)
    fmuls f0, f6, f5
    lfs f2, 0x8(r31)
    lfs f4, 0x8(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x14(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl PSVECMag
    lfs f0, lbl_8027A45C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8010FA3C
    lfs f0, lbl_8027A458(r2)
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
lbl_8010FA3C:
    cmpwi r30, 0x1
    beq lbl_8010FAAC
    bge lbl_8010FA54
    cmpwi r30, 0x0
    bge lbl_8010FA60
    b lbl_8010FB40
lbl_8010FA54:
    cmpwi r30, 0x3
    bge lbl_8010FB40
    b lbl_8010FAF8
lbl_8010FA60:
    lfs f0, 0x0(r31)
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r31)
    stfs f0, 0x10(r29)
    lfs f0, 0x8(r31)
    stfs f0, 0x20(r29)
    lfs f0, 0x14(r1)
    stfs f0, 0x4(r29)
    lfs f0, 0x18(r1)
    stfs f0, 0x14(r29)
    lfs f0, 0x1c(r1)
    stfs f0, 0x24(r29)
    lfs f0, 0x8(r1)
    stfs f0, 0x8(r29)
    lfs f0, 0xc(r1)
    stfs f0, 0x18(r29)
    lfs f0, 0x10(r1)
    stfs f0, 0x28(r29)
    b lbl_8010FB40
lbl_8010FAAC:
    lfs f0, 0x8(r1)
    stfs f0, 0x0(r29)
    lfs f0, 0xc(r1)
    stfs f0, 0x10(r29)
    lfs f0, 0x10(r1)
    stfs f0, 0x20(r29)
    lfs f0, 0x0(r31)
    stfs f0, 0x4(r29)
    lfs f0, 0x4(r31)
    stfs f0, 0x14(r29)
    lfs f0, 0x8(r31)
    stfs f0, 0x24(r29)
    lfs f0, 0x14(r1)
    stfs f0, 0x8(r29)
    lfs f0, 0x18(r1)
    stfs f0, 0x18(r29)
    lfs f0, 0x1c(r1)
    stfs f0, 0x28(r29)
    b lbl_8010FB40
lbl_8010FAF8:
    lfs f0, 0x14(r1)
    stfs f0, 0x0(r29)
    lfs f0, 0x18(r1)
    stfs f0, 0x10(r29)
    lfs f0, 0x1c(r1)
    stfs f0, 0x20(r29)
    lfs f0, 0x8(r1)
    stfs f0, 0x4(r29)
    lfs f0, 0xc(r1)
    stfs f0, 0x14(r29)
    lfs f0, 0x10(r1)
    stfs f0, 0x24(r29)
    lfs f0, 0x0(r31)
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r31)
    stfs f0, 0x18(r29)
    lfs f0, 0x8(r31)
    stfs f0, 0x28(r29)
lbl_8010FB40:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8010FB5C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lfd f0, lbl_8027A460(r2)
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r5
    stw r30, 0x28(r1)
    mr r30, r4
    stw r29, 0x24(r1)
    mr r29, r3
    lfs f1, 0x4(r5)
    fabs f1, f1
    fcmpo cr0, f1, f0
    ble lbl_8010FBAC
    lfs f0, lbl_8027A45C(r2)
    lfs f1, lbl_8027A458(r2)
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    b lbl_8010FBC0
lbl_8010FBAC:
    lfs f1, lbl_8027A45C(r2)
    lfs f0, lbl_8027A458(r2)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
lbl_8010FBC0:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x14
    lfs f5, 0x4(r31)
    lfs f3, 0x0(r31)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x8(r31)
    lfs f4, 0x14(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x14(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl PSVECMag
    lfs f0, lbl_8027A45C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8010FC3C
    lfs f0, lbl_8027A458(r2)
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
lbl_8010FC3C:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x8
    lfs f5, 0x4(r31)
    lfs f3, 0x0(r31)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x8(r31)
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
    lfs f0, lbl_8027A45C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8010FCB8
    lfs f0, lbl_8027A458(r2)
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
lbl_8010FCB8:
    cmpwi r30, 0x0
    bne lbl_8010FD34
    lfs f2, 0x8(r1)
    lfs f3, lbl_8027A468(r2)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x0(r31)
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r31)
    stfs f0, 0x10(r29)
    lfs f0, 0x8(r31)
    stfs f0, 0x20(r29)
    lfs f0, 0x14(r1)
    stfs f0, 0x4(r29)
    lfs f0, 0x18(r1)
    stfs f0, 0x14(r29)
    lfs f0, 0x1c(r1)
    stfs f0, 0x24(r29)
    lfs f0, 0x8(r1)
    stfs f0, 0x8(r29)
    lfs f0, 0xc(r1)
    stfs f0, 0x18(r29)
    lfs f0, 0x10(r1)
    stfs f0, 0x28(r29)
    b lbl_8010FDD0
lbl_8010FD34:
    cmpwi r30, 0x1
    bne lbl_8010FD88
    lfs f0, 0x14(r1)
    stfs f0, 0x0(r29)
    lfs f0, 0x18(r1)
    stfs f0, 0x10(r29)
    lfs f0, 0x1c(r1)
    stfs f0, 0x20(r29)
    lfs f0, 0x0(r31)
    stfs f0, 0x4(r29)
    lfs f0, 0x4(r31)
    stfs f0, 0x14(r29)
    lfs f0, 0x8(r31)
    stfs f0, 0x24(r29)
    lfs f0, 0x8(r1)
    stfs f0, 0x8(r29)
    lfs f0, 0xc(r1)
    stfs f0, 0x18(r29)
    lfs f0, 0x10(r1)
    stfs f0, 0x28(r29)
    b lbl_8010FDD0
lbl_8010FD88:
    lfs f0, 0x8(r1)
    stfs f0, 0x0(r29)
    lfs f0, 0xc(r1)
    stfs f0, 0x10(r29)
    lfs f0, 0x10(r1)
    stfs f0, 0x20(r29)
    lfs f0, 0x14(r1)
    stfs f0, 0x4(r29)
    lfs f0, 0x18(r1)
    stfs f0, 0x14(r29)
    lfs f0, 0x1c(r1)
    stfs f0, 0x24(r29)
    lfs f0, 0x0(r31)
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r31)
    stfs f0, 0x18(r29)
    lfs f0, 0x8(r31)
    stfs f0, 0x28(r29)
lbl_8010FDD0:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8010FDEC() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r4
    stw r30, 0x38(r1)
    mr r30, r3
    mr r3, r31
    bl PSVECMag
    lfs f0, lbl_8027A45C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8010FE4C
    lfs f0, lbl_8027A458(r2)
    lfs f2, 0x0(r31)
    fdivs f3, f0, f1
    lfs f1, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_8010FE90
lbl_8010FE4C:
    lfs f1, 0x0(r31)
    mr r3, r31
    lfs f0, lbl_8027A46C(r2)
    fadds f0, f1, f0
    stfs f0, 0x0(r31)
    bl PSVECMag
    lfs f0, lbl_8027A458(r2)
    lfs f2, 0x0(r31)
    fdivs f3, f0, f1
    lfs f1, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_8010FE90:
    lfs f1, 0x24(r1)
    lfd f0, lbl_8027A460(r2)
    fabs f1, f1
    fcmpo cr0, f1, f0
    ble lbl_8010FEBC
    lfs f0, lbl_8027A45C(r2)
    lfs f1, lbl_8027A458(r2)
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    b lbl_8010FED0
lbl_8010FEBC:
    lfs f1, lbl_8027A45C(r2)
    lfs f0, lbl_8027A458(r2)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
lbl_8010FED0:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x14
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
    stfs f0, 0x14(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl PSVECMag
    lfs f0, lbl_8027A45C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8010FF50
    lfs f0, lbl_8027A458(r2)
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
    b lbl_8010FF94
lbl_8010FF50:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A46C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A458(r2)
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
lbl_8010FF94:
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
    lfs f0, lbl_8027A45C(r2)
    fcmpu cr0, f0, f1
    beq lbl_80110014
    lfs f0, lbl_8027A458(r2)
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
    b lbl_80110058
lbl_80110014:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027A46C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027A458(r2)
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
lbl_80110058:
    lfs f0, 0x14(r1)
    lfs f2, 0x20(r1)
    stfs f0, 0x0(r30)
    lfs f1, 0x24(r1)
    lfs f3, 0x18(r1)
    lfs f0, 0x28(r1)
    stfs f3, 0x10(r30)
    lfs f3, 0x1c(r1)
    stfs f3, 0x20(r30)
    stfs f2, 0x4(r30)
    stfs f1, 0x14(r30)
    stfs f0, 0x24(r30)
    lfs f0, 0x8(r1)
    stfs f0, 0x8(r30)
    lfs f0, 0xc(r1)
    stfs f0, 0x18(r30)
    lfs f0, 0x10(r1)
    stfs f0, 0x28(r30)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_801100B8() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    cmpwi r4, 0x1
    stw r0, 0x44(r1)
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    lwz r6, lbl_8027703C(r13)
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f3, r6, r5
    lfsx f4, r6, r0
    beq lbl_80110148
    bge lbl_801100FC
    cmpwi r4, 0x0
    bge lbl_80110108
    b lbl_801101C4
lbl_801100FC:
    cmpwi r4, 0x3
    bge lbl_801101C4
    b lbl_80110188
lbl_80110108:
    fneg f0, f3
    lfs f1, lbl_8027A45C(r2)
    lfs f2, lbl_8027A458(r2)
    stfs f1, 0xc(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f4, 0x1c(r1)
    stfs f3, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f1, 0x28(r1)
    stfs f0, 0x2c(r1)
    stfs f4, 0x30(r1)
    stfs f1, 0x34(r1)
    b lbl_801101C4
lbl_80110148:
    fneg f1, f3
    lfs f2, lbl_8027A45C(r2)
    lfs f0, lbl_8027A458(r2)
    stfs f4, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f2, 0x20(r1)
    stfs f2, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x2c(r1)
    stfs f4, 0x30(r1)
    stfs f2, 0x34(r1)
    b lbl_801101C4
lbl_80110188:
    fneg f1, f3
    lfs f2, lbl_8027A45C(r2)
    lfs f0, lbl_8027A458(r2)
    stfs f4, 0x8(r1)
    stfs f3, 0xc(r1)
    stfs f2, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f4, 0x1c(r1)
    stfs f2, 0x20(r1)
    stfs f2, 0x24(r1)
    stfs f2, 0x28(r1)
    stfs f2, 0x2c(r1)
    stfs f0, 0x30(r1)
    stfs f2, 0x34(r1)
lbl_801101C4:
    mr r5, r3
    addi r4, r1, 0x8
    bl PSMTXConcat
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_801101E0() {
    nofralloc
    lfs f2, lbl_8027A458(r2)
    lfs f0, 0x0(r5)
    fsubs f3, f2, f1
    lfs f2, 0x0(r4)
    fmuls f0, f3, f0
    fmadds f0, f1, f2, f0
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r5)
    lfs f2, 0x4(r4)
    fmuls f0, f3, f0
    fmadds f0, f1, f2, f0
    stfs f0, 0x4(r3)
    blr
}

asm void fn_80110214() {
    nofralloc
    addi r0, r4, 0x2
    lwz r7, lbl_8027703C(r13)
    srawi r6, r0, 2
    addi r0, r5, 0x2
    rlwinm r5, r6, 2, 16, 29
    addi r4, r6, 0x1000
    srawi r6, r0, 2
    lfsx f2, r7, r5
    rlwinm r0, r4, 2, 16, 29
    lfsx f0, r7, r0
    addi r0, r6, 0x1000
    rlwinm r4, r6, 2, 16, 29
    fneg f1, f2
    stfs f0, 0x0(r3)
    rlwinm r0, r0, 2, 16, 29
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r4
    fmuls f0, f2, f0
    stfs f0, 0x4(r3)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x8(r3)
    blr
}

asm void fn_80110274() {
    nofralloc
    addi r0, r4, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r7, r0, 2
    addi r0, r5, 0x2
    rlwinm r4, r7, 2, 16, 29
    srawi r5, r0, 2
    lfsx f2, r6, r4
    addi r4, r5, 0x1000
    addi r0, r7, 0x1000
    rlwinm r4, r4, 2, 16, 29
    fneg f1, f2
    lfsx f0, r6, r4
    rlwinm r4, r0, 2, 16, 29
    rlwinm r0, r5, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x0(r3)
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r4
    stfs f0, 0x4(r3)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r0
    fmuls f0, f2, f0
    stfs f0, 0x8(r3)
    blr
}

asm void fn_801102D4() {
    nofralloc
    lfs f0, lbl_8027A470(r2)
    stwu r1, -0x20(r1)
    fmuls f1, f0, f1
    fmuls f0, f0, f2
    lwz r6, lbl_8027703C(r13)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r5, 0xc(r1)
    lwz r4, 0x14(r1)
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r4, 0x2
    rlwinm r4, r5, 2, 16, 29
    srawi r7, r0, 2
    lfsx f2, r6, r4
    addi r0, r7, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fneg f1, f2
    lfsx f0, r6, r0
    addi r0, r5, 0x1000
    rlwinm r4, r0, 2, 16, 29
    fmuls f0, f1, f0
    rlwinm r0, r7, 2, 16, 29
    stfs f0, 0x0(r3)
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r4
    stfs f0, 0x4(r3)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r0
    fmuls f0, f2, f0
    stfs f0, 0x8(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_80110360() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r5
    beq lbl_80110390
    lwz r3, 0x114(r4)
    mr r31, r4
    lwz r4, 0x3c(r3)
    b lbl_801103A8
lbl_80110390:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r5, 0x888(r3)
    lwz r31, 0x88c(r3)
    lwz r4, 0x3c(r5)
    mr r3, r5
lbl_801103A8:
    lis r5, lbl_8022342C@ha
    lwz r0, 0x0(r30)
    addi r5, r5, lbl_8022342C@l
    li r6, -0x1
    stw r0, 0x64(r5)
    lwz r5, 0x4(r30)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lwz r0, 0x8(r30)
    cmpwi r0, 0x0
    bge lbl_801103FC
    bl HSD_Rand
    rlwinm r0, r3, 12, 4, 19
    lis r3, lbl_8022342C@ha
    srawi r0, r0, 16
    addze r0, r0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x74(r3)
    b lbl_80110404
lbl_801103FC:
    slwi r0, r0, 4
    stw r0, 0x74(r4)
lbl_80110404:
    lis r3, lbl_8022342C@ha
    lwz r4, 0xc(r30)
    addi r3, r3, lbl_8022342C@l
    li r0, 0x1
    stw r4, 0x68(r3)
    lfs f0, 0x10(r30)
    stfs f0, 0x460(r3)
    lwz r3, 0x14(r30)
    cmpwi r3, 0x0
    ble lbl_80110430
    mr r0, r3
lbl_80110430:
    lis r3, lbl_8022342C@ha
    li r7, 0x1
    addi r9, r3, lbl_8022342C@l
    li r6, 0x15
    stw r0, 0x70(r9)
    li r0, 0x1c
    li r3, 0x10
    li r4, 0x800
    lwz r8, 0x18(r30)
    li r5, 0x1
    stw r8, 0x78(r9)
    stw r7, 0x88(r9)
    stw r6, 0x6c(r9)
    stw r31, 0x860(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r30, 0x1c
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011048C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    beq lbl_801104C4
    lwz r3, 0x114(r4)
    mr r31, r4
    lwz r4, 0x3c(r3)
    b lbl_801104DC
lbl_801104C4:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r5, 0x888(r3)
    lwz r31, 0x88c(r3)
    lwz r4, 0x3c(r5)
    mr r3, r5
lbl_801104DC:
    lis r5, lbl_8022342C@ha
    lwz r0, 0x4(r30)
    addi r5, r5, lbl_8022342C@l
    li r6, -0x1
    stw r0, 0x64(r5)
    lwz r5, 0x8(r30)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lwz r0, 0xc(r30)
    cmpwi r0, 0x0
    bge lbl_80110530
    bl HSD_Rand
    rlwinm r0, r3, 12, 4, 19
    lis r3, lbl_8022342C@ha
    srawi r0, r0, 16
    addze r0, r0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x74(r3)
    b lbl_80110538
lbl_80110530:
    slwi r0, r0, 4
    stw r0, 0x74(r4)
lbl_80110538:
    lis r3, lbl_8022342C@ha
    lwz r4, 0x10(r30)
    addi r28, r3, lbl_8022342C@l
    li r0, 0x1
    stw r4, 0x68(r28)
    lfs f0, 0x14(r30)
    stfs f0, 0x460(r28)
    lwz r3, 0x18(r30)
    cmpwi r3, 0x0
    ble lbl_80110564
    mr r0, r3
lbl_80110564:
    lis r4, lbl_8022342C@ha
    lis r3, lbl_802261D8@ha
    addi r29, r4, lbl_8022342C@l
    stw r0, 0x70(r29)
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x90(r3)
    lwz r3, 0x1c(r30)
    cmpwi r0, 0x17
    stw r3, 0x78(r29)
    beq lbl_801105A0
    li r0, 0x1
    stw r0, 0x88(r29)
    lwz r0, 0x0(r30)
    stw r0, 0x6c(r29)
    b lbl_8011060C
lbl_801105A0:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_801105BC
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_801105D8
lbl_801105BC:
    lis r3, lbl_8022342C@ha
    li r0, 0x1
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x88(r3)
    lwz r0, 0x0(r30)
    stw r0, 0x6c(r3)
    b lbl_8011060C
lbl_801105D8:
    lis r3, lbl_8022342C@ha
    li r4, 0x3
    addi r3, r3, lbl_8022342C@l
    li r0, 0x1
    stw r4, 0x88(r3)
    lfs f1, 0x460(r28)
    stw r0, 0x6c(r3)
    lfs f2, lbl_8027A478(r2)
    lfs f3, lbl_8027A47C(r2)
    bl fn_800E413C
    li r0, 0x1
    stfs f1, 0x460(r28)
    stw r0, 0x70(r29)
lbl_8011060C:
    lis r3, lbl_8022342C@ha
    li r0, 0x1b
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r31, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r30, 0x20
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80110654() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stmw r27, 0x3c(r1)
    lis r3, lbl_802261D8@ha
    mr r27, r4
    addi r3, r3, lbl_802261D8@l
    mr r28, r5
    lwz r0, 0x90(r3)
    cmpwi r0, 0x17
    beq lbl_80110690
    addi r3, r28, 0x8
    b lbl_8011084C
lbl_80110690:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_80110848
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_80110848
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    addi r30, r3, lbl_8022342C@l
    stw r27, 0x860(r30)
    lwz r29, 0x88(r30)
    lwz r3, 0x114(r27)
    lfs f31, 0x4(r28)
    lwz r4, 0x3c(r3)
    lwz r5, 0x0(r28)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    clrlwi. r0, r29, 31
    lfs f1, 0x1c(r3)
    mr r31, r3
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    beq lbl_80110704
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0xc(r1)
lbl_80110704:
    lfs f1, 0xc(r1)
    lfd f0, lbl_8027A480(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80110848
    li r3, 0x0
    bl fn_80062090
    frsp f2, f1
    lis r3, lbl_8022342C@ha
    lfs f3, 0x8(r1)
    addi r3, r3, lbl_8022342C@l
    lfs f0, 0x10(r1)
    stfs f1, 0xc(r1)
    stfs f3, 0xae0(r3)
    stfs f2, 0xae4(r3)
    stfs f0, 0xae8(r3)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r5, 0x4330
    mulli r4, r0, 0xb4
    lwz r0, 0x1b0(r27)
    lis r3, lbl_8022342C@ha
    stw r5, 0x18(r1)
    lfd f4, lbl_8027A498(r2)
    neg r7, r0
    srawi r0, r4, 16
    addi r27, r3, lbl_8022342C@l
    addze r0, r0
    lfs f0, lbl_8027A48C(r2)
    xoris r0, r0, 0x8000
    li r6, 0x0
    stw r0, 0x1c(r1)
    li r0, 0x1a
    lfs f2, lbl_8027A488(r2)
    li r3, 0x10
    lfd f1, 0x18(r1)
    li r4, 0x800
    stw r5, 0x28(r1)
    li r5, 0x1
    fsubs f3, f1, f4
    lfs f1, lbl_8027A490(r2)
    stfs f0, 0xaf0(r27)
    fmuls f2, f2, f3
    stfs f0, 0xaf8(r27)
    stfs f31, 0x460(r27)
    fctiwz f0, f2
    stw r6, 0x60(r27)
    stfd f0, 0x20(r1)
    lwz r6, 0x24(r1)
    stw r0, 0x58(r27)
    add r0, r7, r6
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    stfs f0, 0xaf4(r27)
    bl TskSendMsgTOT
    lis r4, lbl_8022342C@ha
    li r3, 0x3
    addi r4, r4, lbl_8022342C@l
    li r0, 0x1
    fmr f1, f31
    stw r31, 0x864(r4)
    lfs f2, lbl_8027A478(r2)
    stw r3, 0x88(r30)
    lfs f3, lbl_8027A47C(r2)
    stw r0, 0x64(r4)
    bl fn_800E413C
    lis r3, lbl_8022342C@ha
    li r0, 0x4
    addi r6, r3, lbl_8022342C@l
    stfs f1, 0xaf0(r27)
    li r3, 0x10
    li r4, 0x800
    stfs f1, 0xaf4(r27)
    li r5, 0x1
    stfs f1, 0xaf8(r27)
    stw r29, 0x8c(r6)
    stw r0, 0x58(r27)
    bl TskSendMsgTOT
lbl_80110848:
    addi r3, r28, 0x8
lbl_8011084C:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    lmw r27, 0x3c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80110868() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    stw r28, 0x30(r1)
    lis r8, lbl_8022342C@ha
    mr r28, r3
    addi r3, r8, lbl_8022342C@l
    mr r29, r6
    stw r28, 0x860(r3)
    fmr f31, f1
    mr r31, r4
    mr r30, r7
    lwz r3, 0x114(r28)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    clrlwi. r0, r31, 31
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    beq lbl_801108E8
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0xc(r1)
lbl_801108E8:
    lfs f1, 0xc(r1)
    lfd f0, lbl_8027A480(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80110A30
    li r3, 0x0
    bl fn_80062090
    frsp f2, f1
    lis r3, lbl_8022342C@ha
    lfs f3, 0x8(r1)
    addi r31, r3, lbl_8022342C@l
    lfs f0, 0x10(r1)
    stfs f1, 0xc(r1)
    stfs f3, 0xae0(r31)
    stfs f2, 0xae4(r31)
    stfs f0, 0xae8(r31)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r4, 0x4330
    mulli r5, r0, 0xb4
    lwz r0, 0x1b0(r28)
    lis r3, lbl_8022342C@ha
    stw r4, 0x18(r1)
    neg r8, r0
    lfd f4, lbl_8027A498(r2)
    srawi r0, r5, 16
    addi r9, r3, lbl_8022342C@l
    addze r0, r0
    lfs f0, lbl_8027A48C(r2)
    xoris r3, r0, 0x8000
    stw r4, 0x28(r1)
    lfs f2, lbl_8027A488(r2)
    addi r0, r8, 0x2
    stw r3, 0x1c(r1)
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lwz r11, lbl_8027703C(r13)
    lfd f1, 0x18(r1)
    rlwinm r6, r3, 2, 16, 29
    rlwinm r7, r0, 2, 16, 29
    stfs f0, 0xaf0(r9)
    fsubs f3, f1, f4
    lfs f1, lbl_8027A490(r2)
    stfs f0, 0xaf8(r9)
    li r0, 0x1a
    lfs f8, 0xae0(r31)
    li r3, 0x10
    fmuls f2, f2, f3
    stfs f31, 0x460(r9)
    lfs f3, 0xae4(r9)
    li r4, 0x800
    stw r30, 0x60(r9)
    li r5, 0x1
    fctiwz f0, f2
    lfs f2, 0xae8(r9)
    stfd f0, 0x20(r1)
    lwz r10, 0x24(r1)
    add r8, r8, r10
    xoris r8, r8, 0x8000
    stw r8, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    stfs f0, 0xaf4(r9)
    lfsx f0, r11, r6
    lfs f5, 0x8(r29)
    lfsx f6, r11, r7
    fneg f1, f0
    fmuls f4, f5, f0
    lfs f7, 0x0(r29)
    fmuls f0, f5, f6
    fmadds f4, f7, f6, f4
    fmadds f0, f7, f1, f0
    fadds f1, f8, f4
    fadds f0, f2, f0
    stfs f1, 0xae0(r31)
    lfs f1, 0x4(r29)
    fadds f1, f3, f1
    stfs f0, 0xae8(r9)
    stw r0, 0x58(r9)
    stfs f1, 0xae4(r9)
    bl TskSendMsgTOT
lbl_80110A30:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    lwz r28, 0x30(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80110A58() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    lis r6, lbl_8022342C@ha
    mr r30, r3
    addi r3, r6, lbl_8022342C@l
    fmr f31, f1
    stw r30, 0x860(r3)
    mr r31, r4
    li r6, -0x1
    lwz r3, 0x114(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    clrlwi. r0, r31, 31
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    beq lbl_80110AC8
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0xc(r1)
lbl_80110AC8:
    lfs f1, 0xc(r1)
    lfd f0, lbl_8027A480(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80110BB0
    li r3, 0x0
    bl fn_80062090
    frsp f2, f1
    lis r3, lbl_8022342C@ha
    lfs f3, 0x8(r1)
    addi r3, r3, lbl_8022342C@l
    lfs f0, 0x10(r1)
    stfs f1, 0xc(r1)
    stfs f3, 0xae0(r3)
    stfs f2, 0xae4(r3)
    stfs f0, 0xae8(r3)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r5, 0x4330
    mulli r4, r0, 0xb4
    lwz r0, 0x1b0(r30)
    lis r3, lbl_8022342C@ha
    stw r5, 0x18(r1)
    lfd f4, lbl_8027A498(r2)
    neg r8, r0
    srawi r0, r4, 16
    addi r7, r3, lbl_8022342C@l
    addze r0, r0
    lfs f0, lbl_8027A48C(r2)
    xoris r0, r0, 0x8000
    li r6, 0x0
    stw r0, 0x1c(r1)
    li r0, 0x1a
    lfs f2, lbl_8027A488(r2)
    li r3, 0x10
    lfd f1, 0x18(r1)
    li r4, 0x800
    stw r5, 0x28(r1)
    li r5, 0x1
    fsubs f3, f1, f4
    lfs f1, lbl_8027A490(r2)
    stfs f0, 0xaf0(r7)
    fmuls f2, f2, f3
    stfs f0, 0xaf8(r7)
    stfs f31, 0x460(r7)
    fctiwz f0, f2
    stw r6, 0x60(r7)
    stfd f0, 0x20(r1)
    lwz r6, 0x24(r1)
    stw r0, 0x58(r7)
    add r0, r8, r6
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    stfs f0, 0xaf4(r7)
    bl TskSendMsgTOT
lbl_80110BB0:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80110BD0() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stfd f30, 0x80(r1)
    psq_st f30, 0x88(r1), 0, 0
    stmw r24, 0x60(r1)
    lis r7, lbl_80203560@ha
    lis r6, lbl_8022342C@ha
    addi r24, r7, lbl_80203560@l
    mr r26, r3
    lwz r25, 0x0(r24)
    addi r31, r6, lbl_8022342C@l
    lwz r12, 0x4(r24)
    fmr f31, f1
    lwz r11, 0x8(r24)
    mr r27, r4
    lwz r10, 0xc(r24)
    mr r28, r5
    lwz r9, 0x10(r24)
    lwz r8, 0x14(r24)
    addi r30, r1, 0x14
    lwz r7, 0x18(r24)
    li r29, 0x0
    lwz r6, 0x1c(r24)
    lwz r5, 0x20(r24)
    lwz r4, 0x24(r24)
    lwz r3, 0x28(r24)
    lwz r0, 0x2c(r24)
    stw r25, 0x14(r1)
    lfd f30, lbl_8027A480(r2)
    stw r12, 0x18(r1)
    stw r11, 0x1c(r1)
    stw r10, 0x20(r1)
    stw r9, 0x24(r1)
    stw r8, 0x28(r1)
    stw r7, 0x2c(r1)
    stw r6, 0x30(r1)
    stw r5, 0x34(r1)
    stw r4, 0x38(r1)
    stw r3, 0x3c(r1)
    stw r0, 0x40(r1)
    stw r26, 0x860(r31)
lbl_80110C80:
    lfs f0, 0x0(r30)
    mr r3, r27
    mr r4, r28
    li r6, -0x1
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r5, 0x4c(r1)
    bl fn_80114B0C
    lfs f1, 0x1c(r3)
    lfs f2, 0xc(r3)
    lfs f0, 0x2c(r3)
    fcmpo cr0, f1, f30
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    cror eq, lt, eq
    bne lbl_80110D9C
    li r3, 0x0
    bl fn_80062090
    frsp f2, f1
    lfs f3, 0x8(r1)
    lfs f0, 0x10(r1)
    stfs f1, 0xc(r1)
    stfs f3, 0xae0(r31)
    stfs f2, 0xae4(r31)
    stfs f0, 0xae8(r31)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0xb4
    lwz r0, 0x1b0(r26)
    lfs f2, lbl_8027A48C(r2)
    lfs f0, 0x4(r30)
    neg r0, r0
    srawi r4, r4, 16
    addze r4, r4
    fmuls f0, f31, f0
    xoris r4, r4, 0x8000
    stw r3, 0x48(r1)
    lfd f5, lbl_8027A498(r2)
    stw r4, 0x4c(r1)
    lfs f3, lbl_8027A488(r2)
    lfd f1, 0x48(r1)
    stw r3, 0x58(r1)
    fsubs f4, f1, f5
    lfs f1, lbl_8027A490(r2)
    stfs f2, 0xaf0(r31)
    fmuls f3, f3, f4
    stfs f2, 0xaf8(r31)
    stfs f0, 0x460(r31)
    fctiwz f0, f3
    stfd f0, 0x50(r1)
    lwz r3, 0x54(r1)
    add r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0x5c(r1)
    lfd f0, 0x58(r1)
    fsubs f0, f0, f5
    fmuls f0, f1, f0
    stfs f0, 0xaf4(r31)
    bl HSD_Rand
    rlwinm r3, r3, 1, 15, 30
    li r0, 0x1a
    srawi r3, r3, 16
    stw r0, 0x58(r31)
    addze r5, r3
    li r4, 0x800
    stw r5, 0x60(r31)
    li r3, 0x10
    li r5, 0x1
    bl TskSendMsgTOT
lbl_80110D9C:
    addi r29, r29, 0x1
    addi r30, r30, 0x8
    cmpwi r29, 0x6
    blt lbl_80110C80
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    lmw r24, 0x60(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80110DD0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    beq lbl_80110E10
    lwz r6, 0x114(r4)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    mr r7, r4
    lwz r4, 0x3c(r6)
    mr r3, r6
    lwz r30, 0x88(r5)
    b lbl_80110E28
lbl_80110E10:
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    lwz r3, 0x888(r5)
    lwz r7, 0x88c(r5)
    lwz r4, 0x3c(r3)
    lwz r30, 0x88(r5)
lbl_80110E28:
    lis r5, lbl_8022342C@ha
    lwz r0, 0x0(r31)
    addi r5, r5, lbl_8022342C@l
    li r6, -0x1
    stw r0, 0x60(r5)
    stw r7, 0x860(r5)
    lwz r5, 0x4(r31)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x19
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r7)
    li r3, 0x10
    li r5, 0x1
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
    stw r30, 0x88(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    rlwinm. r0, r30, 0, 29, 29
    beq lbl_80110EC8
    li r3, 0x300
    li r4, 0x223
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80110EC8:
    lwz r0, 0x14(r1)
    addi r3, r31, 0x24
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80110EE4() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r27, r5
    mr r26, r4
    lwz r5, 0x0(r5)
    cmpwi r5, 0x0
    bge lbl_80110F2C
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, lbl_80203404@ha
    mulli r0, r0, 0xf
    addi r3, r3, lbl_80203404@l
    srawi r0, r0, 16
    addze r0, r0
    slwi r0, r0, 1
    lhax r5, r3, r0
lbl_80110F2C:
    lwz r3, 0x114(r26)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lis r0, 0x4330
    addi r4, r4, lbl_8022342C@l
    stw r0, 0x8(r1)
    lfd f3, lbl_8027A498(r2)
    stw r3, 0x864(r4)
    lfs f1, lbl_8027A4A0(r2)
    lwz r31, 0xc(r27)
    lfs f0, lbl_8027A4A4(r2)
    xoris r0, r31, 0x8000
    stw r0, 0xc(r1)
    lfd f2, 0x8(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_80110F84
    fmr f1, f0
    b lbl_80110F94
lbl_80110F84:
    lfs f0, lbl_8027A4A8(r2)
    fcmpo cr0, f1, f0
    ble lbl_80110F94
    fmr f1, f0
lbl_80110F94:
    lis r3, lbl_8022342C@ha
    lfs f0, lbl_8027A4AC(r2)
    addi r3, r3, lbl_8022342C@l
    stfs f1, 0x464(r3)
    fmuls f1, f1, f0
    stfs f1, 0x468(r3)
    lwz r25, 0x4(r27)
    lwz r30, 0x10(r27)
    cmpwi r25, 0x0
    bge lbl_80110FCC
    bl HSD_Rand
    rlwinm r0, r3, 12, 4, 19
    srawi r0, r0, 16
    addze r25, r0
lbl_80110FCC:
    lwz r0, 0x8(r27)
    cmpwi r0, 0x0
    bge lbl_80110FE8
    bl HSD_Rand
    rlwinm r0, r3, 11, 5, 20
    srawi r0, r0, 16
    addze r0, r0
lbl_80110FE8:
    slwi r0, r0, 4
    lis r3, lbl_8022342C@ha
    cmpwi r30, 0x2
    slwi r4, r25, 4
    addi r3, r3, lbl_8022342C@l
    neg r0, r0
    stw r4, 0x64(r3)
    stw r0, 0x68(r3)
    beq lbl_8011102C
    bge lbl_80111038
    cmpwi r30, 0x1
    bge lbl_8011101C
    b lbl_80111038
lbl_8011101C:
    lis r3, lbl_80243700@ha
    addi r3, r3, lbl_80243700@l
    lwz r29, 0x4(r3)
    b lbl_80111038
lbl_8011102C:
    lis r3, lbl_80243700@ha
    addi r3, r3, lbl_80243700@l
    lwz r29, 0x8(r3)
lbl_80111038:
    cmpwi r29, 0x3
    beq lbl_8011107C
    bge lbl_80111054
    cmpwi r29, 0x1
    beq lbl_80111064
    bge lbl_80111070
    b lbl_8011109C
lbl_80111054:
    cmpwi r29, 0x5
    beq lbl_80111094
    bge lbl_8011109C
    b lbl_80111088
lbl_80111064:
    lis r3, 0x1
    subi r28, r3, 0x80
    b lbl_8011109C
lbl_80111070:
    lis r3, 0x100
    subi r28, r3, 0x80
    b lbl_8011109C
lbl_8011107C:
    lis r3, 0xff
    addi r28, r3, 0x80
    b lbl_8011109C
lbl_80111088:
    lis r3, 0xffff
    addi r28, r3, 0x80
    b lbl_8011109C
lbl_80111094:
    lis r3, 0xff80
    addi r28, r3, 0x80
lbl_8011109C:
    xoris r0, r31, 0x8000
    lis r3, 0x4330
    stw r0, 0xc(r1)
    lis r4, lbl_8022342C@ha
    addi r6, r4, lbl_8022342C@l
    li r0, 0x18
    stw r3, 0x8(r1)
    li r3, 0x10
    lfd f2, lbl_8027A498(r2)
    li r4, 0x800
    lfd f1, 0x8(r1)
    li r5, 0x1
    lfs f0, lbl_8027A4AC(r2)
    fsubs f1, f1, f2
    stw r28, 0x6c(r6)
    stw r26, 0x860(r6)
    fdivs f0, f1, f0
    stw r0, 0x58(r6)
    fneg f0, f0
    stfs f0, 0x46c(r6)
    bl TskSendMsgTOT
    addi r3, r27, 0x14
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80111108() {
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
    addi r4, r4, lbl_8022342C@l
    stfs f0, 0xae0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r4)
    lfs f0, 0x2c(r3)
    li r3, 0x0
    stfs f0, 0xae8(r4)
    bl fn_80062090
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    stfs f1, 0xae4(r3)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801111A0
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_801111B0
lbl_801111A0:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_801111B0:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027A498(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027A490(r2)
    addi r7, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x17
    lfs f0, lbl_8027A48C(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r7)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r7)
    stfs f0, 0xaf4(r7)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r7)
    lwz r6, 0x10(r31)
    stw r6, 0x60(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x14
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80111254() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r5
    stw r30, 0x38(r1)
    mr r30, r4
    stw r29, 0x34(r1)
    lwz r5, 0x0(r5)
    cmpwi r5, 0x0
    bge lbl_801112A4
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, lbl_80203404@ha
    mulli r0, r0, 0xf
    addi r3, r3, lbl_80203404@l
    srawi r0, r0, 16
    addze r0, r0
    slwi r0, r0, 1
    lhax r5, r3, r0
lbl_801112A4:
    lwz r3, 0x114(r30)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r4, r4, lbl_8022342C@l
    lis r0, 0x4330
    stfs f0, 0xaf0(r4)
    lfd f3, lbl_8027A498(r2)
    lfs f0, 0x1c(r3)
    stw r0, 0x18(r1)
    lfs f1, lbl_8027A4B0(r2)
    stfs f0, 0xaf4(r4)
    lfs f0, lbl_8027A4B4(r2)
    lfs f2, 0x2c(r3)
    stfs f2, 0xaf8(r4)
    lwz r0, 0xc(r31)
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f2, 0x18(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_80111310
    fmr f1, f0
    b lbl_80111320
lbl_80111310:
    lfs f0, lbl_8027A4B8(r2)
    fcmpo cr0, f1, f0
    ble lbl_80111320
    fmr f1, f0
lbl_80111320:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    stfs f1, 0xb00(r3)
    stfs f1, 0xb04(r3)
    stfs f1, 0xb08(r3)
    lwz r29, 0x4(r31)
    cmpwi r29, 0x0
    bge lbl_80111350
    bl HSD_Rand
    rlwinm r0, r3, 12, 4, 19
    srawi r0, r0, 16
    addze r29, r0
lbl_80111350:
    lwz r4, 0x8(r31)
    cmpwi r4, 0x0
    bge lbl_80111370
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x900
    srawi r0, r0, 16
    addze r4, r0
lbl_80111370:
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80111394
    lwz r3, 0x1b0(r30)
    slwi r0, r29, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_801113A0
lbl_80111394:
    lwz r3, 0x1b0(r30)
    slwi r0, r29, 4
    subf r0, r3, r0
lbl_801113A0:
    slwi r3, r4, 4
    lis r8, 0x4330
    subi r3, r3, 0x4000
    xoris r7, r0, 0x8000
    xoris r0, r3, 0x8000
    lfs f0, lbl_8027A48C(r2)
    stw r0, 0x1c(r1)
    lis r3, lbl_8022342C@ha
    addi r6, r3, lbl_8022342C@l
    li r0, 0x6
    stw r8, 0x18(r1)
    li r3, 0x10
    lfd f3, lbl_8027A498(r2)
    li r4, 0x800
    lfd f1, 0x18(r1)
    li r5, 0x1
    stw r7, 0x24(r1)
    fsubs f1, f1, f3
    lfs f4, lbl_8027A4BC(r2)
    stw r8, 0x20(r1)
    fmuls f2, f4, f1
    lfd f1, 0x20(r1)
    stfs f0, 0x10(r1)
    fsubs f1, f1, f3
    stfs f2, 0x8(r1)
    fmuls f1, f4, f1
    stfs f2, 0xb10(r6)
    stfs f0, 0xb18(r6)
    stfs f1, 0xc(r1)
    stfs f1, 0xb14(r6)
    stw r30, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x44(r1)
    addi r3, r31, 0x10
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80111444() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stmw r26, 0x8(r1)
    lwz r3, 0x114(r4)
    mr r30, r4
    mr r31, r5
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    li r6, -0x1
    bl fn_80114B0C
    lis r5, lbl_8022342C@ha
    lis r4, lbl_802261D8@ha
    addi r28, r5, lbl_8022342C@l
    stw r3, 0x864(r28)
    addi r29, r4, lbl_802261D8@l
    lwz r0, 0x90(r29)
    addi r27, r28, 0xaf4
    lfs f31, 0x4(r31)
    addi r26, r28, 0xaf8
    cmpwi r0, 0x17
    stfs f31, 0xaf0(r28)
    stfs f31, 0xaf4(r28)
    stfs f31, 0xaf8(r28)
    lwz r0, 0x8(r31)
    slwi r0, r0, 4
    stw r0, 0x68(r28)
    beq lbl_801114D0
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x88(r28)
    stw r0, 0x64(r28)
    b lbl_80111540
lbl_801114D0:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_801114EC
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80111508
lbl_801114EC:
    lis r3, lbl_8022342C@ha
    li r4, 0x1
    addi r3, r3, lbl_8022342C@l
    li r0, 0x3
    stw r4, 0x88(r3)
    stw r0, 0x64(r3)
    b lbl_80111540
lbl_80111508:
    lis r3, lbl_8022342C@ha
    fmr f1, f31
    addi r3, r3, lbl_8022342C@l
    li r4, 0x3
    li r0, 0x1
    stw r4, 0x88(r3)
    lfs f2, lbl_8027A478(r2)
    stw r0, 0x64(r3)
    lfs f3, lbl_8027A47C(r2)
    bl fn_800E413C
    fmr f31, f1
    stfs f31, 0xaf0(r28)
    stfs f31, 0x0(r27)
    stfs f31, 0x0(r26)
lbl_80111540:
    lis r3, lbl_8022342C@ha
    li r0, 0x16
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r30, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x90(r29)
    cmpwi r0, 0x17
    beq lbl_80111574
    b lbl_801115A4
lbl_80111574:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_801115A4
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_801115A4
    lwz r4, 0x114(r30)
    fmr f1, f31
    mr r3, r30
    lwz r5, 0x3c(r4)
    bl fn_80110BD0
lbl_801115A4:
    addi r3, r31, 0xc
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    lmw r26, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_801115C4() {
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
    li r0, 0x12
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

asm void fn_80111648() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    beq lbl_80111690
    lwz r6, 0x114(r4)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    mr r31, r4
    lwz r4, 0x3c(r6)
    mr r3, r6
    lwz r28, 0x88(r5)
    b lbl_801116A8
lbl_80111690:
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    lwz r3, 0x888(r5)
    lwz r31, 0x88c(r5)
    lwz r4, 0x3c(r3)
    lwz r28, 0x88(r5)
lbl_801116A8:
    lwz r5, 0x0(r30)
    li r6, -0x1
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r29, r4, lbl_8022342C@l
    clrlwi. r0, r28, 31
    stfs f0, 0xae0(r29)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r29)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r29)
    beq lbl_801116F0
    li r3, 0x0
    bl fn_80062090
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    stfs f1, 0xae4(r3)
lbl_801116F0:
    lis r3, lbl_8022342C@ha
    lfs f0, 0x4(r30)
    addi r8, r3, lbl_8022342C@l
    lwz r9, lbl_8027703C(r13)
    stfs f0, 0xaf0(r8)
    li r0, 0x11
    lfs f8, 0xae0(r29)
    li r3, 0x10
    stfs f0, 0xaf4(r8)
    li r4, 0x800
    lfs f3, 0xae4(r8)
    li r5, 0x1
    stfs f0, 0xaf8(r8)
    lfs f2, 0xae8(r8)
    lwz r6, 0x8(r30)
    lwz r7, 0x1b0(r31)
    slwi r6, r6, 4
    lfs f5, 0x18(r30)
    subf r6, r7, r6
    lfs f7, 0x10(r30)
    addi r6, r6, 0x2
    srawi r6, r6, 2
    addi r7, r6, 0x1000
    rlwinm r6, r6, 2, 16, 29
    lfsx f0, r9, r6
    rlwinm r6, r7, 2, 16, 29
    lfsx f6, r9, r6
    fmuls f4, f5, f0
    fneg f1, f0
    fmuls f0, f5, f6
    fmadds f4, f7, f6, f4
    fmadds f0, f7, f1, f0
    fadds f1, f8, f4
    fadds f0, f2, f0
    stfs f1, 0xae0(r29)
    lfs f1, 0x14(r30)
    fadds f1, f3, f1
    stfs f0, 0xae8(r8)
    stw r31, 0x860(r8)
    stfs f1, 0xae4(r8)
    stw r0, 0x58(r8)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r30, 0x1c
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801117BC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x10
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

asm void fn_8011180C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    lwz r5, 0x0(r5)
    cmpwi r5, 0x0
    bge lbl_8011185C
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, lbl_80203404@ha
    mulli r0, r0, 0xf
    addi r3, r3, lbl_80203404@l
    srawi r0, r0, 16
    addze r0, r0
    slwi r0, r0, 1
    lhax r5, r3, r0
lbl_8011185C:
    lwz r3, 0x114(r30)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lfs f0, 0xc(r31)
    stfs f0, 0xaf0(r4)
    stfs f0, 0xaf4(r4)
    stfs f0, 0xaf8(r4)
    lwz r29, 0x4(r31)
    cmpwi r29, 0x0
    bge lbl_801118A4
    bl HSD_Rand
    rlwinm r0, r3, 12, 4, 19
    srawi r0, r0, 16
    addze r29, r0
lbl_801118A4:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    bge lbl_801118C0
    bl HSD_Rand
    rlwinm r0, r3, 11, 5, 20
    srawi r0, r0, 16
    addze r0, r0
lbl_801118C0:
    slwi r0, r0, 4
    lis r3, lbl_8022342C@ha
    addi r7, r3, lbl_8022342C@l
    slwi r3, r29, 4
    neg r6, r0
    li r0, 0x14
    stw r3, 0x64(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x68(r7)
    stw r30, 0x860(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x10
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80111918() {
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
    beq lbl_8011197C
    lwz r0, 0x1b0(r30)
    neg r0, r0
    b lbl_80111984
lbl_8011197C:
    lwz r0, 0x1b0(r30)
    neg r0, r0
lbl_80111984:
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lis r3, lbl_8022342C@ha
    lfd f1, lbl_8027A498(r2)
    addi r6, r3, lbl_8022342C@l
    stw r0, 0x8(r1)
    li r0, 0x15
    lfs f3, lbl_8027A48C(r2)
    li r3, 0x10
    lfd f0, 0x8(r1)
    li r4, 0x800
    lfs f2, lbl_8027A490(r2)
    li r5, 0x1
    fsubs f1, f0, f1
    lfs f0, lbl_8027A4C0(r2)
    stfs f3, 0xaf0(r6)
    fmuls f1, f2, f1
    stfs f3, 0xaf8(r6)
    stfs f0, 0x460(r6)
    stfs f1, 0xaf4(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x4
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801119FC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    lwz r5, 0x0(r5)
    cmpwi r5, 0x0
    bge lbl_80111A4C
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, lbl_80203404@ha
    mulli r0, r0, 0xf
    addi r3, r3, lbl_80203404@l
    srawi r0, r0, 16
    addze r0, r0
    slwi r0, r0, 1
    lhax r5, r3, r0
lbl_80111A4C:
    lwz r3, 0x114(r30)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lis r0, 0x4330
    addi r4, r4, lbl_8022342C@l
    stw r0, 0x8(r1)
    lfd f3, lbl_8027A498(r2)
    stw r3, 0x864(r4)
    lfs f1, lbl_8027A4C4(r2)
    lwz r0, 0xc(r31)
    lfs f0, lbl_8027A4B4(r2)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f2, 0x8(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_80111AA4
    fmr f1, f0
    b lbl_80111AB4
lbl_80111AA4:
    lfs f0, lbl_8027A4A8(r2)
    fcmpo cr0, f1, f0
    ble lbl_80111AB4
    fmr f1, f0
lbl_80111AB4:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    stfs f1, 0xaf0(r3)
    stfs f1, 0xaf4(r3)
    stfs f1, 0xaf8(r3)
    lwz r29, 0x4(r31)
    cmpwi r29, 0x0
    bge lbl_80111AE4
    bl HSD_Rand
    rlwinm r0, r3, 12, 4, 19
    srawi r0, r0, 16
    addze r29, r0
lbl_80111AE4:
    lwz r5, 0x8(r31)
    cmpwi r5, 0x0
    bge lbl_80111B00
    bl HSD_Rand
    rlwinm r0, r3, 11, 5, 20
    srawi r0, r0, 16
    addze r5, r0
lbl_80111B00:
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80111B2C
    lwz r4, 0x1b0(r30)
    slwi r0, r29, 4
    lis r3, lbl_8022342C@ha
    subf r0, r4, r0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x64(r3)
    b lbl_80111B48
lbl_80111B2C:
    lwz r4, 0x1b0(r30)
    slwi r0, r29, 4
    lis r3, lbl_8022342C@ha
    add r0, r4, r0
    neg r0, r0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x64(r3)
lbl_80111B48:
    slwi r4, r5, 4
    lis r3, lbl_8022342C@ha
    addi r7, r3, lbl_8022342C@l
    li r6, 0x1
    subi r3, r4, 0x4000
    li r0, 0x8
    stw r3, 0x68(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x6c(r7)
    stw r30, 0x860(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x10
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80111BA0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r5
    beq lbl_80111BD0
    lwz r3, 0x114(r4)
    mr r31, r4
    lwz r4, 0x3c(r3)
    b lbl_80111BE8
lbl_80111BD0:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r5, 0x888(r3)
    lwz r31, 0x88c(r3)
    lwz r4, 0x3c(r5)
    mr r3, r5
lbl_80111BE8:
    lwz r5, 0x0(r30)
    li r6, -0x1
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfd f3, lbl_8027A4C8(r2)
    addi r6, r4, lbl_8022342C@l
    li r0, 0xf
    stw r3, 0x864(r6)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    lfs f0, 0x4(r30)
    stfs f0, 0xaf0(r6)
    stfs f0, 0xaf4(r6)
    stfs f0, 0xaf8(r6)
    lfs f2, 0x10(r30)
    lfs f1, 0xc(r30)
    lfs f0, 0x8(r30)
    fmul f2, f3, f2
    fmul f1, f3, f1
    stw r0, 0x64(r6)
    fmul f0, f3, f0
    stw r31, 0x860(r6)
    frsp f2, f2
    stw r0, 0x58(r6)
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0xb08(r6)
    stfs f0, 0xb00(r6)
    stfs f1, 0xb04(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r30, 0x14
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80111C80() {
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
    lis r3, lbl_802261D8@ha
    mr r31, r5
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r29, 0x38(r3)
    lwz r30, 0x954(r29)
    cmplwi r30, 0x0
    bne lbl_80111CEC
    lwz r30, 0x40(r29)
lbl_80111CEC:
    addi r3, r1, 0x74
    bl PSMTXIdentity
    lwz r5, 0x110(r29)
    addi r3, r1, 0x44
    lwz r4, 0x110(r30)
    lwz r5, 0x3c(r5)
    lwz r4, 0x3c(r4)
    lwz r7, 0x4e0(r5)
    lwz r6, 0x2c4(r5)
    lfs f4, 0x70(r7)
    lwz r5, 0x4e0(r4)
    lwz r4, 0x2c4(r4)
    lfs f29, 0x70(r6)
    lfs f5, 0x50(r7)
    lfs f27, 0x50(r6)
    fsubs f0, f4, f29
    lfs f26, 0x60(r7)
    lfs f28, 0x60(r6)
    fsubs f2, f5, f27
    lfs f3, lbl_8027A4A4(r2)
    fsubs f1, f26, f28
    lfs f11, 0x60(r5)
    fmadds f13, f3, f0, f29
    lfs f8, 0x60(r4)
    fmadds f30, f3, f2, f27
    lfs f12, 0x50(r5)
    fmadds f31, f3, f1, f28
    lfs f9, 0x50(r4)
    stfs f5, 0x38(r1)
    fsubs f0, f11, f8
    fsubs f1, f12, f9
    lfs f10, 0x70(r5)
    fmadds f5, f3, f0, f8
    lfs f7, 0x70(r4)
    fmadds f6, f3, f1, f9
    stfs f4, 0x40(r1)
    fsubs f2, f10, f7
    stfs f26, 0x3c(r1)
    fsubs f1, f30, f6
    fmadds f4, f3, f2, f7
    stfs f27, 0x2c(r1)
    fsubs f0, f31, f5
    fmadds f1, f3, f1, f6
    stfs f28, 0x30(r1)
    fmadds f2, f3, f0, f5
    stfs f29, 0x34(r1)
    fsubs f0, f13, f4
    stfs f30, 0x20(r1)
    fmadds f3, f3, f0, f4
    stfs f31, 0x24(r1)
    stfs f13, 0x28(r1)
    stfs f12, 0x38(r1)
    stfs f11, 0x3c(r1)
    stfs f10, 0x40(r1)
    stfs f9, 0x2c(r1)
    stfs f8, 0x30(r1)
    stfs f7, 0x34(r1)
    stfs f6, 0x14(r1)
    stfs f5, 0x18(r1)
    stfs f4, 0x1c(r1)
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f3, 0x10(r1)
    bl PSMTXTrans
    addi r4, r1, 0x74
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x74
    addi r4, r4, lbl_8022342C@l
    addi r30, r4, 0x960
    mr r4, r30
    bl PSMTXCopy
    lis r3, lbl_8022342C@ha
    li r0, 0xe
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r30, 0x864(r7)
    li r4, 0x800
    li r5, 0x1
    lwz r6, 0x0(r31)
    stw r6, 0x64(r7)
    stw r29, 0x860(r7)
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

asm void fn_80111E94() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r29, r5
    beq lbl_80111ED0
    lwz r6, 0x114(r4)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    mr r31, r4
    lwz r4, 0x3c(r6)
    mr r3, r6
    lwz r30, 0x88(r5)
    b lbl_80111EE8
lbl_80111ED0:
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    lwz r3, 0x888(r5)
    lwz r31, 0x88c(r5)
    lwz r4, 0x3c(r3)
    lwz r30, 0x88(r5)
lbl_80111EE8:
    lis r5, lbl_8022342C@ha
    lwz r0, 0x0(r29)
    addi r5, r5, lbl_8022342C@l
    li r6, -0x1
    stw r0, 0x64(r5)
    lwz r5, 0x4(r29)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lwz r0, 0x8(r29)
    cmpwi r0, 0x0
    bge lbl_80111F3C
    bl HSD_Rand
    rlwinm r0, r3, 12, 4, 19
    lis r3, lbl_8022342C@ha
    srawi r0, r0, 16
    addze r0, r0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x74(r3)
    b lbl_80111F44
lbl_80111F3C:
    slwi r0, r0, 4
    stw r0, 0x74(r4)
lbl_80111F44:
    lis r3, lbl_8022342C@ha
    lwz r0, 0xc(r29)
    addi r27, r3, lbl_8022342C@l
    li r5, 0x1
    stw r0, 0x68(r27)
    lfs f0, 0x10(r29)
    stfs f0, 0x460(r27)
    lwz r0, 0x14(r29)
    cmpwi r0, 0x0
    ble lbl_80111F70
    mr r5, r0
lbl_80111F70:
    lis r3, lbl_802261D8@ha
    lis r4, lbl_8022342C@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x90(r3)
    addi r28, r4, lbl_8022342C@l
    stw r5, 0x70(r28)
    cmpwi r0, 0x17
    beq lbl_80111FA4
    li r3, 0x1
    li r0, 0xc
    stw r3, 0x88(r28)
    stw r0, 0x6c(r28)
    b lbl_80112010
lbl_80111FA4:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_80111FC0
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80111FDC
lbl_80111FC0:
    lis r3, lbl_8022342C@ha
    li r4, 0x1
    addi r3, r3, lbl_8022342C@l
    li r0, 0xc
    stw r4, 0x88(r3)
    stw r0, 0x6c(r3)
    b lbl_80112010
lbl_80111FDC:
    lis r3, lbl_8022342C@ha
    li r4, 0x3
    addi r3, r3, lbl_8022342C@l
    li r0, 0x0
    stw r4, 0x88(r3)
    lfs f1, 0x460(r27)
    stw r0, 0x6c(r3)
    lfs f2, lbl_8027A478(r2)
    lfs f3, lbl_8027A47C(r2)
    bl fn_800E413C
    li r0, 0x1
    stfs f1, 0x460(r27)
    stw r0, 0x70(r28)
lbl_80112010:
    lis r3, lbl_8022342C@ha
    li r0, 0xd
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r31, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r30, 0x8c(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    addi r3, r29, 0x18
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80112050() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r5
    beq lbl_80112080
    lwz r3, 0x114(r4)
    mr r31, r4
    lwz r4, 0x3c(r3)
    b lbl_80112098
lbl_80112080:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r5, 0x888(r3)
    lwz r31, 0x88c(r3)
    lwz r4, 0x3c(r5)
    mr r3, r5
lbl_80112098:
    lwz r5, 0x0(r30)
    li r6, -0x1
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0xc
    addi r6, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r6)
    li r3, 0x10
    li r5, 0x1
    stw r31, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r30, 0x4
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801120E8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r5
    stw r29, 0x24(r1)
    mr r29, r4
    stw r28, 0x20(r1)
    lwz r5, 0x0(r5)
    cmpwi r5, 0x0
    bge lbl_8011213C
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, lbl_80203404@ha
    mulli r0, r0, 0xf
    addi r3, r3, lbl_80203404@l
    srawi r0, r0, 16
    addze r0, r0
    slwi r0, r0, 1
    lhax r5, r3, r0
lbl_8011213C:
    lwz r3, 0x114(r29)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lis r0, 0x4330
    addi r4, r4, lbl_8022342C@l
    stw r0, 0x8(r1)
    lfd f3, lbl_8027A498(r2)
    stw r3, 0x864(r4)
    lfs f1, lbl_8027A4A0(r2)
    lwz r31, 0xc(r30)
    lfs f0, lbl_8027A4A4(r2)
    xoris r0, r31, 0x8000
    stw r0, 0xc(r1)
    lfd f2, 0x8(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_80112194
    fmr f1, f0
    b lbl_801121A4
lbl_80112194:
    lfs f0, lbl_8027A4A8(r2)
    fcmpo cr0, f1, f0
    ble lbl_801121A4
    fmr f1, f0
lbl_801121A4:
    lis r3, lbl_8022342C@ha
    lfs f0, lbl_8027A4AC(r2)
    addi r3, r3, lbl_8022342C@l
    stfs f1, 0x464(r3)
    fmuls f1, f1, f0
    stfs f1, 0x468(r3)
    lwz r0, 0x10(r30)
    cmpwi r0, 0x2
    stw r0, 0x6c(r3)
    beq lbl_80112234
    bge lbl_801122D0
    cmpwi r0, 0x1
    bge lbl_801121DC
    b lbl_801122D0
lbl_801121DC:
    lwz r28, 0x4(r30)
    cmpwi r28, 0x0
    bge lbl_801121F8
    bl HSD_Rand
    rlwinm r0, r3, 12, 4, 19
    srawi r0, r0, 16
    addze r28, r0
lbl_801121F8:
    lwz r0, 0x8(r30)
    cmpwi r0, 0x0
    bge lbl_80112214
    bl HSD_Rand
    rlwinm r0, r3, 11, 5, 20
    srawi r0, r0, 16
    addze r0, r0
lbl_80112214:
    slwi r0, r0, 4
    lis r3, lbl_8022342C@ha
    slwi r4, r28, 4
    addi r3, r3, lbl_8022342C@l
    neg r0, r0
    stw r4, 0x64(r3)
    stw r0, 0x68(r3)
    b lbl_801122D8
lbl_80112234:
    lwz r28, 0x4(r30)
    cmpwi r28, 0x0
    bge lbl_80112250
    bl HSD_Rand
    rlwinm r0, r3, 12, 4, 19
    srawi r0, r0, 16
    addze r28, r0
lbl_80112250:
    lwz r0, 0x8(r30)
    cmpwi r0, 0x0
    bge lbl_8011226C
    bl HSD_Rand
    rlwinm r0, r3, 11, 5, 20
    srawi r0, r0, 16
    addze r0, r0
lbl_8011226C:
    lis r3, 0x1
    lis r4, 0x4330
    slwi r6, r0, 4
    slwi r0, r28, 4
    addi r5, r3, -0x8000
    lis r3, lbl_8022342C@ha
    subf r6, r6, r5
    xoris r5, r0, 0x8000
    xoris r0, r6, 0x8000
    stw r5, 0xc(r1)
    lfd f2, lbl_8027A498(r2)
    addi r3, r3, lbl_8022342C@l
    stw r4, 0x8(r1)
    lfs f3, lbl_8027A4BC(r2)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r4, 0x10(r1)
    lfd f0, 0x10(r1)
    fmuls f1, f3, f1
    fsubs f0, f0, f2
    stfs f1, 0x470(r3)
    fmuls f0, f3, f0
    stfs f0, 0x474(r3)
    b lbl_801122D8
lbl_801122D0:
    addi r3, r30, 0x14
    b lbl_8011232C
lbl_801122D8:
    xoris r0, r31, 0x8000
    lis r4, 0x4330
    stw r0, 0x14(r1)
    lis r3, lbl_8022342C@ha
    addi r6, r3, lbl_8022342C@l
    li r0, 0x1
    stw r4, 0x10(r1)
    li r3, 0x10
    lfd f2, lbl_8027A498(r2)
    li r4, 0x800
    lfd f1, 0x10(r1)
    li r5, 0x1
    lfs f0, lbl_8027A4AC(r2)
    fsubs f1, f1, f2
    stw r29, 0x860(r6)
    stw r0, 0x58(r6)
    fdivs f0, f1, f0
    fneg f0, f0
    stfs f0, 0x46c(r6)
    bl TskSendMsgTOT
    addi r3, r30, 0x14
lbl_8011232C:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8011234C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r26, 0x18(r1)
    lwz r3, 0x114(r4)
    mr r30, r4
    mr r31, r5
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    li r6, -0x1
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, lbl_8027A48C(r2)
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lfs f31, 0x4(r31)
    fcmpo cr0, f31, f0
    cror eq, lt, eq
    bne lbl_801123EC
    lwz r3, 0x288(r30)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_8027A498(r2)
    stw r0, 0xc(r1)
    lfs f3, lbl_8027A4D0(r2)
    lfd f1, 0x8(r1)
    lfd f0, lbl_8027A4D8(r2)
    fsubs f1, f1, f2
    fmuls f31, f3, f1
    fcmpo cr0, f31, f0
    bge lbl_801123DC
    lfs f31, lbl_8027A4E0(r2)
    b lbl_801123EC
lbl_801123DC:
    lfd f0, lbl_8027A4E8(r2)
    fcmpo cr0, f31, f0
    ble lbl_801123EC
    lfs f31, lbl_8027A4F0(r2)
lbl_801123EC:
    lis r3, lbl_802261D8@ha
    lis r4, lbl_8022342C@ha
    addi r29, r3, lbl_802261D8@l
    lwz r0, 0x90(r29)
    addi r28, r4, lbl_8022342C@l
    addi r27, r28, 0xaf4
    stfs f31, 0xaf0(r28)
    addi r26, r28, 0xaf8
    cmpwi r0, 0x17
    stfs f31, 0xaf4(r28)
    stfs f31, 0xaf8(r28)
    beq lbl_80112430
    li r3, 0x1
    li r0, 0xd
    stw r3, 0x88(r28)
    stw r0, 0x64(r28)
    b lbl_801124A0
lbl_80112430:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_8011244C
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80112468
lbl_8011244C:
    lis r3, lbl_8022342C@ha
    li r4, 0x1
    addi r3, r3, lbl_8022342C@l
    li r0, 0xd
    stw r4, 0x88(r3)
    stw r0, 0x64(r3)
    b lbl_801124A0
lbl_80112468:
    lis r3, lbl_8022342C@ha
    fmr f1, f31
    addi r3, r3, lbl_8022342C@l
    li r4, 0x3
    li r0, 0x2
    stw r4, 0x88(r3)
    lfs f2, lbl_8027A478(r2)
    stw r0, 0x64(r3)
    lfs f3, lbl_8027A47C(r2)
    bl fn_800E413C
    fmr f31, f1
    stfs f31, 0xaf0(r28)
    stfs f31, 0x0(r27)
    stfs f31, 0x0(r26)
lbl_801124A0:
    lis r3, lbl_8022342C@ha
    li r0, 0xa
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r30, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x90(r29)
    cmpwi r0, 0x17
    beq lbl_801124D4
    b lbl_80112504
lbl_801124D4:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_80112504
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_80112504
    lwz r4, 0x114(r30)
    fmr f1, f31
    mr r3, r30
    lwz r5, 0x3c(r4)
    bl fn_80110BD0
lbl_80112504:
    addi r3, r31, 0x8
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r26, 0x18(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80112524() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    mr r30, r5
    beq lbl_80112554
    lwz r3, 0x114(r4)
    mr r31, r4
    lwz r4, 0x3c(r3)
    b lbl_8011256C
lbl_80112554:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r5, 0x888(r3)
    lwz r31, 0x88c(r3)
    lwz r4, 0x3c(r5)
    mr r3, r5
lbl_8011256C:
    lwz r5, 0x0(r30)
    li r6, -0x1
    bl fn_80114B0C
    lis r5, lbl_8022342C@ha
    lis r4, lbl_802261D8@ha
    addi r5, r5, lbl_8022342C@l
    stw r3, 0x864(r5)
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x221c(r4)
    lfs f0, 0xc(r3)
    lwz r4, 0x40(r4)
    lfs f7, 0x1c(r3)
    lfs f6, 0x2c(r3)
    addi r3, r1, 0x8
    lfs f5, 0xe4(r4)
    lfs f4, 0xe8(r4)
    lfs f3, 0xec(r4)
    fsubs f2, f5, f0
    fsubs f1, f4, f7
    stfs f0, 0x14(r1)
    fsubs f0, f3, f6
    stfs f7, 0x18(r1)
    stfs f6, 0x1c(r1)
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f2, 0x8(r30)
    lfs f0, lbl_8027A48C(r2)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80112614
    lfs f2, lbl_8027A4F4(r2)
    lfs f0, lbl_8027A4F8(r2)
    fdivs f2, f1, f2
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80112614
    fmr f2, f0
lbl_80112614:
    lis r3, lbl_8022342C@ha
    lfs f0, lbl_8027A48C(r2)
    addi r3, r3, lbl_8022342C@l
    stfs f2, 0xaf0(r3)
    stfs f2, 0xaf4(r3)
    stfs f2, 0xaf8(r3)
    lfs f2, 0xc(r30)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80112658
    lfs f2, lbl_8027A4FC(r2)
    lfs f0, lbl_8027A500(r2)
    fdivs f2, f2, f1
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80112658
    fmr f2, f0
lbl_80112658:
    lis r3, lbl_8022342C@ha
    li r0, 0x9
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stfs f2, 0xb00(r7)
    li r4, 0x800
    li r5, 0x1
    stfs f2, 0xb04(r7)
    stfs f2, 0xb08(r7)
    lwz r6, 0x4(r30)
    stw r6, 0x64(r7)
    lfs f2, 0x18(r30)
    lfs f1, 0x14(r30)
    lfs f0, 0x10(r30)
    stfs f0, 0xb10(r7)
    stfs f1, 0xb14(r7)
    stfs f2, 0xb18(r7)
    stw r31, 0x860(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x44(r1)
    addi r3, r30, 0x1c
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_801126C4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_802261D8@l
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r0, 0x90(r3)
    cmpwi r0, 0x17
    beq lbl_80112710
    lis r3, lbl_8022342C@ha
    li r4, 0x1
    addi r3, r3, lbl_8022342C@l
    li r0, 0xc
    stw r4, 0x88(r3)
    stw r0, 0x64(r3)
    b lbl_80112760
lbl_80112710:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_8011272C
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80112748
lbl_8011272C:
    lis r3, lbl_8022342C@ha
    li r4, 0x1
    addi r3, r3, lbl_8022342C@l
    li r0, 0xc
    stw r4, 0x88(r3)
    stw r0, 0x64(r3)
    b lbl_80112760
lbl_80112748:
    lis r3, lbl_8022342C@ha
    li r4, 0x3
    addi r3, r3, lbl_8022342C@l
    li r0, 0x0
    stw r4, 0x88(r3)
    stw r0, 0x64(r3)
lbl_80112760:
    lis r3, lbl_8022342C@ha
    li r0, 0x7
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r30, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801127A0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    beq lbl_801127D4
    lwz r3, 0x114(r4)
    mr r31, r4
    lwz r4, 0x3c(r3)
    b lbl_801127EC
lbl_801127D4:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r5, 0x888(r3)
    lwz r31, 0x88c(r3)
    lwz r4, 0x3c(r5)
    mr r3, r5
lbl_801127EC:
    lwz r5, 0x0(r30)
    li r6, -0x1
    bl fn_80114B0C
    lis r5, lbl_8022342C@ha
    lis r4, lbl_802261D8@ha
    addi r29, r5, lbl_8022342C@l
    lfs f0, lbl_8027A4AC(r2)
    stw r3, 0x864(r29)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x90(r3)
    lfs f1, 0x4(r30)
    cmpwi r0, 0x17
    stfs f1, 0x464(r29)
    fdivs f1, f1, f0
    stfs f1, 0x468(r29)
    lwz r0, 0x8(r30)
    slwi r0, r0, 4
    stw r0, 0x68(r29)
    beq lbl_8011284C
    li r3, 0x1
    li r0, 0xa
    stw r3, 0x88(r29)
    stw r0, 0x64(r29)
    b lbl_801128B0
lbl_8011284C:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_80112868
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80112884
lbl_80112868:
    lis r3, lbl_8022342C@ha
    li r4, 0x1
    addi r3, r3, lbl_8022342C@l
    li r0, 0xa
    stw r4, 0x88(r3)
    stw r0, 0x64(r3)
    b lbl_801128B0
lbl_80112884:
    lis r3, lbl_8022342C@ha
    li r4, 0x3
    addi r3, r3, lbl_8022342C@l
    li r0, 0x0
    stw r4, 0x88(r3)
    lfs f1, 0x468(r29)
    stw r0, 0x64(r3)
    lfs f2, lbl_8027A478(r2)
    lfs f3, lbl_8027A47C(r2)
    bl fn_800E413C
    stfs f1, 0x468(r29)
lbl_801128B0:
    lis r3, lbl_8022342C@ha
    li r0, 0x5
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r31, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r30, 0xc
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801128F4() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stmw r26, 0x38(r1)
    cmplwi r4, 0x0
    mr r27, r5
    beq lbl_80112940
    lwz r6, 0x114(r4)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    mr r30, r4
    lwz r4, 0x3c(r6)
    mr r3, r6
    lwz r28, 0x88(r5)
    b lbl_80112958
lbl_80112940:
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    lwz r3, 0x888(r5)
    lwz r30, 0x88c(r5)
    lwz r4, 0x3c(r3)
    lwz r28, 0x88(r5)
lbl_80112958:
    lwz r5, 0x0(r27)
    li r6, -0x1
    mr r29, r5
    bl fn_80114B0C
    lis r5, lbl_8022342C@ha
    lis r4, lbl_802261D8@ha
    addi r26, r5, lbl_8022342C@l
    stw r3, 0x864(r26)
    addi r31, r4, lbl_802261D8@l
    lwz r0, 0x90(r31)
    lfs f30, 0x4(r27)
    cmpwi r0, 0x17
    stfs f30, 0xaf0(r26)
    stfs f30, 0xaf4(r26)
    stfs f30, 0xaf8(r26)
    beq lbl_801129AC
    li r3, 0x1
    li r0, 0x9
    stw r3, 0x88(r26)
    stw r0, 0x64(r26)
    b lbl_80112A1C
lbl_801129AC:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_801129C8
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_801129E4
lbl_801129C8:
    lis r3, lbl_8022342C@ha
    li r4, 0x1
    addi r3, r3, lbl_8022342C@l
    li r0, 0x9
    stw r4, 0x88(r3)
    stw r0, 0x64(r3)
    b lbl_80112A1C
lbl_801129E4:
    lis r3, lbl_8022342C@ha
    fmr f1, f30
    addi r3, r3, lbl_8022342C@l
    li r4, 0x3
    li r0, 0x1
    stw r4, 0x88(r3)
    lfs f2, lbl_8027A478(r2)
    stw r0, 0x64(r3)
    lfs f3, lbl_8027A47C(r2)
    bl fn_800E413C
    fmr f31, f1
    stfs f31, 0xaf0(r26)
    stfs f31, 0xaf4(r26)
    stfs f31, 0xaf8(r26)
lbl_80112A1C:
    lis r3, lbl_8022342C@ha
    li r0, 0x4
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r30, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r28, 0x8c(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x90(r31)
    cmpwi r0, 0x17
    beq lbl_80112A54
    b lbl_80112C8C
lbl_80112A54:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_80112C8C
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_80112C8C
    cmpwi r29, 0x0
    bne lbl_80112C78
    fmr f1, f30
    lfs f2, lbl_8027A478(r2)
    lfs f3, lbl_8027A47C(r2)
    bl fn_800E413C
    lfs f0, lbl_8027A48C(r2)
    fmr f31, f1
    stfs f0, 0xc(r1)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f3, lbl_8027A498(r2)
    stw r0, 0x18(r1)
    lfd f2, lbl_8027A510(r2)
    lfd f0, 0x18(r1)
    lfd f1, lbl_8027A518(r2)
    fsub f3, f0, f3
    lfd f0, lbl_8027A508(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    fmr f1, f31
    lfd f3, lbl_8027A498(r2)
    mr r3, r30
    stw r0, 0x20(r1)
    mr r4, r28
    lfd f4, lbl_8027A528(r2)
    lfd f0, 0x20(r1)
    addi r6, r1, 0x8
    lfd f2, lbl_8027A518(r2)
    li r5, 0x0
    fsub f5, f0, f3
    lfd f0, lbl_8027A520(r2)
    lwz r10, lbl_8027703C(r13)
    li r7, 0x0
    lfs f3, 0x8(r1)
    fmul f4, f4, f5
    fdiv f2, f4, f2
    fadd f0, f0, f2
    frsp f4, f0
    stfs f4, 0x10(r1)
    lwz r0, 0x1b0(r30)
    neg r8, r0
    addi r0, r8, 0x2
    srawi r9, r0, 2
    srawi r11, r0, 2
    rlwinm r0, r9, 2, 16, 29
    addi r8, r9, 0x1000
    lfsx f0, r10, r0
    rlwinm r0, r8, 2, 16, 29
    lfsx f2, r10, r0
    addi r0, r11, 0x1000
    fmuls f0, f4, f0
    rlwinm r8, r11, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmadds f3, f3, f2, f0
    stfs f3, 0x8(r1)
    lfsx f2, r10, r8
    lfsx f0, r10, r0
    fneg f2, f2
    fmuls f0, f4, f0
    fmadds f0, f3, f2, f0
    stfs f0, 0x10(r1)
    bl fn_80110868
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfd f3, lbl_8027A498(r2)
    stw r0, 0x28(r1)
    lfd f1, lbl_8027A508(r2)
    lfd f2, 0x28(r1)
    lfd f0, lbl_8027A518(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    fmr f1, f31
    lfd f3, lbl_8027A498(r2)
    mr r3, r30
    stw r0, 0x30(r1)
    mr r4, r28
    lfd f0, lbl_8027A518(r2)
    lfd f2, 0x30(r1)
    addi r6, r1, 0x8
    lwz r10, lbl_8027703C(r13)
    li r5, 0x0
    fsub f2, f2, f3
    lfs f3, 0x8(r1)
    li r7, 0x3
    fdiv f0, f2, f0
    frsp f4, f0
    stfs f4, 0x10(r1)
    lwz r0, 0x1b0(r30)
    neg r8, r0
    addi r0, r8, 0x2
    srawi r9, r0, 2
    srawi r11, r0, 2
    rlwinm r0, r9, 2, 16, 29
    addi r8, r9, 0x1000
    lfsx f0, r10, r0
    rlwinm r0, r8, 2, 16, 29
    lfsx f2, r10, r0
    addi r0, r11, 0x1000
    fmuls f0, f4, f0
    rlwinm r8, r11, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmadds f3, f3, f2, f0
    stfs f3, 0x8(r1)
    lfsx f2, r10, r8
    lfsx f0, r10, r0
    fneg f2, f2
    fmuls f0, f4, f0
    fmadds f0, f3, f2, f0
    stfs f0, 0x10(r1)
    bl fn_80110868
    b lbl_80112C8C
lbl_80112C78:
    fmr f1, f31
    mr r3, r30
    mr r4, r28
    mr r5, r29
    bl fn_80110A58
lbl_80112C8C:
    addi r3, r27, 0x8
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    lmw r26, 0x38(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_80112CB4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r5
    beq lbl_80112CF8
    lwz r5, 0x114(r4)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r30, 0x3c(r5)
    mr r29, r5
    lwz r6, 0x88(r3)
    b lbl_80112D14
lbl_80112CF8:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r5, 0x888(r3)
    lwz r4, 0x88c(r3)
    lwz r30, 0x3c(r5)
    mr r29, r5
    lwz r6, 0x88(r3)
lbl_80112D14:
    lis r5, lbl_8022342C@ha
    lis r3, lbl_802261D8@ha
    addi r31, r5, lbl_8022342C@l
    stw r4, 0x860(r31)
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x90(r3)
    lfs f0, 0xc(r28)
    cmpwi r0, 0x17
    stfs f0, 0x460(r31)
    lfs f2, 0x18(r28)
    lfs f1, 0x14(r28)
    lfs f0, 0x10(r28)
    stfs f0, 0xae0(r31)
    stfs f1, 0xae4(r31)
    stfs f2, 0xae8(r31)
    stw r6, 0x8c(r31)
    beq lbl_80112DC4
    li r5, 0x1
    li r0, 0x6
    stw r5, 0x88(r31)
    mr r3, r29
    mr r4, r30
    li r6, -0x1
    stw r0, 0x6c(r31)
    stw r5, 0x70(r31)
    lwz r5, 0x0(r28)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x3
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r7)
    li r3, 0x10
    li r5, 0x1
    lwz r6, 0x4(r28)
    slwi r6, r6, 4
    stw r6, 0x64(r7)
    lwz r6, 0x8(r28)
    slwi r6, r6, 4
    stw r0, 0x58(r7)
    neg r0, r6
    stw r0, 0x68(r7)
    bl TskSendMsgTOT
    b lbl_80112ED8
lbl_80112DC4:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_80112DE0
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80112E54
lbl_80112DE0:
    lis r3, lbl_8022342C@ha
    li r7, 0x1
    addi r5, r3, lbl_8022342C@l
    li r0, 0x6
    stw r7, 0x88(r5)
    mr r3, r29
    mr r4, r30
    li r6, -0x1
    stw r0, 0x6c(r5)
    stw r7, 0x70(r5)
    lwz r5, 0x0(r28)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x3
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r7)
    li r3, 0x10
    li r5, 0x1
    lwz r6, 0x4(r28)
    slwi r6, r6, 4
    stw r6, 0x64(r7)
    lwz r6, 0x8(r28)
    slwi r6, r6, 4
    stw r0, 0x58(r7)
    neg r0, r6
    stw r0, 0x68(r7)
    bl TskSendMsgTOT
    b lbl_80112ED8
lbl_80112E54:
    lis r3, lbl_8022342C@ha
    li r6, 0x3
    addi r5, r3, lbl_8022342C@l
    li r4, 0x0
    li r3, -0x8000
    li r0, 0xa
    stw r6, 0x88(r5)
    lfs f1, 0x460(r31)
    stw r4, 0x64(r5)
    lfs f2, lbl_8027A478(r2)
    stw r3, 0x68(r5)
    lfs f3, lbl_8027A47C(r2)
    stw r6, 0x6c(r5)
    stw r0, 0x70(r5)
    bl fn_800E413C
    stfs f1, 0x460(r31)
    mr r3, r29
    mr r4, r30
    li r5, 0x11
    li r6, -0x1
    bl fn_80114B0C
    lwz r4, 0x8c(r31)
    lis r5, lbl_8022342C@ha
    addi r6, r5, lbl_8022342C@l
    li r0, 0x3
    clrrwi r5, r4, 1
    stw r3, 0x864(r6)
    li r3, 0x10
    li r4, 0x800
    stw r5, 0x8c(r31)
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
lbl_80112ED8:
    lwz r0, 0x24(r1)
    addi r3, r28, 0x1c
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80112EFC() {
    nofralloc
    blr
}

asm void fn_80112F00() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x18(r1), 0, 0
    stw r31, 0xc(r1)
    cmpwi r4, 0x0
    mr r31, r3
    beq lbl_80112F28
    b lbl_8011306C
lbl_80112F28:
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x14
    beq lbl_80112F44
    bge lbl_80112FF4
    cmpwi r0, 0x6
    beq lbl_80112F54
    b lbl_80112FF4
lbl_80112F44:
    lfs f1, lbl_8027A4B4(r2)
    li r4, 0x5
    bl fn_80124E34
    b lbl_8011306C
lbl_80112F54:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x12
    bne lbl_80112F78
    lfs f1, lbl_8027A530(r2)
    li r4, 0x5
    bl fn_801337B8
    b lbl_8011306C
lbl_80112F78:
    cmplwi r6, 0x0
    bne lbl_80112F88
    li r5, 0x0
    b lbl_80112F8C
lbl_80112F88:
    lwz r5, 0x0(r6)
lbl_80112F8C:
    cmplwi r7, 0x0
    bne lbl_80112F9C
    lfs f31, lbl_8027A4B4(r2)
    b lbl_80112FA0
lbl_80112F9C:
    lfs f31, 0x0(r7)
lbl_80112FA0:
    lwz r3, 0x114(r31)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r6, 0xf
    addi r7, r4, lbl_8022342C@l
    li r0, 0x0
    stw r3, 0x864(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stfs f31, 0xaf0(r7)
    stfs f31, 0xaf4(r7)
    stfs f31, 0xaf8(r7)
    stw r6, 0x64(r7)
    stw r31, 0x860(r7)
    stw r0, 0x54(r7)
    stw r6, 0x58(r7)
    bl TskSendMsgTOT
    b lbl_8011306C
lbl_80112FF4:
    cmplwi r6, 0x0
    bne lbl_80113004
    li r5, 0x0
    b lbl_80113008
lbl_80113004:
    lwz r5, 0x0(r6)
lbl_80113008:
    cmplwi r7, 0x0
    bne lbl_80113018
    lfs f31, lbl_8027A4B4(r2)
    b lbl_8011301C
lbl_80113018:
    lfs f31, 0x0(r7)
lbl_8011301C:
    lwz r3, 0x114(r31)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r6, 0xf
    addi r7, r4, lbl_8022342C@l
    li r0, 0x0
    stw r3, 0x864(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stfs f31, 0xaf0(r7)
    stfs f31, 0xaf4(r7)
    stfs f31, 0xaf8(r7)
    stw r6, 0x64(r7)
    stw r31, 0x860(r7)
    stw r0, 0x54(r7)
    stw r6, 0x58(r7)
    bl TskSendMsgTOT
lbl_8011306C:
    psq_l f31, 0x18(r1), 0, 0
    lwz r0, 0x24(r1)
    lfd f31, 0x10(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80113088() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    li r6, 0x0
    stw r0, 0x14(r1)
    addi r7, r4, lbl_8022342C@l
    li r0, 0x13
    li r4, 0x800
    stw r3, 0x860(r7)
    li r3, 0x10
    li r5, 0x1
    stw r6, 0x54(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801130D0() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    stw r29, 0x84(r1)
    stw r28, 0x80(r1)
    lwz r0, 0x130(r3)
    fmr f30, f1
    fmr f31, f2
    mr r30, r3
    rlwinm. r0, r0, 0, 25, 25
    mr r28, r4
    mr r31, r5
    bne lbl_8011327C
    addi r3, r1, 0x50
    bl PSMTXIdentity
    lfs f1, 0x0(r28)
    addi r3, r1, 0x20
    lfs f2, 0x4(r28)
    lfs f3, 0x8(r28)
    bl PSMTXTrans
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x50
    addi r4, r4, lbl_8022342C@l
    addi r29, r4, 0x960
    mr r4, r29
    bl PSMTXCopy
    lis r3, lbl_8022342C@ha
    lis r4, lbl_802261D8@ha
    addi r5, r3, lbl_8022342C@l
    addi r3, r1, 0x14
    addi r4, r4, lbl_802261D8@l
    stw r29, 0x864(r5)
    lwz r4, 0x221c(r4)
    lfs f0, 0x0(r28)
    lwz r4, 0x40(r4)
    lfs f3, 0xe4(r4)
    lfs f2, 0xe8(r4)
    lfs f1, 0xec(r4)
    fsubs f0, f3, f0
    stfs f3, 0x8(r1)
    stfs f0, 0x14(r1)
    lfs f0, 0x4(r28)
    stfs f2, 0xc(r1)
    fsubs f0, f2, f0
    stfs f1, 0x10(r1)
    stfs f0, 0x18(r1)
    lfs f0, 0x8(r28)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_8027A48C(r2)
    fcmpo cr0, f30, f0
    cror eq, lt, eq
    bne lbl_801131EC
    lfs f2, lbl_8027A4F4(r2)
    lfs f0, lbl_8027A4F8(r2)
    fdivs f30, f1, f2
    fcmpo cr0, f30, f0
    cror eq, lt, eq
    bne lbl_801131EC
    fmr f30, f0
lbl_801131EC:
    lfs f0, lbl_8027A48C(r2)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    fcmpo cr0, f31, f0
    stfs f30, 0xaf0(r3)
    stfs f30, 0xaf4(r3)
    stfs f30, 0xaf8(r3)
    cror eq, lt, eq
    bne lbl_8011322C
    lfs f2, lbl_8027A4FC(r2)
    lfs f0, lbl_8027A500(r2)
    fdivs f30, f2, f1
    fcmpo cr0, f30, f0
    cror eq, lt, eq
    bne lbl_8011322C
    fmr f30, f0
lbl_8011322C:
    lis r3, lbl_8022342C@ha
    lfs f0, lbl_8027A48C(r2)
    addi r7, r3, lbl_8022342C@l
    li r6, 0x0
    li r0, 0x9
    stfs f30, 0xb00(r7)
    li r3, 0x10
    li r4, 0x800
    stfs f30, 0xb04(r7)
    li r5, 0x1
    stfs f30, 0xb08(r7)
    stw r31, 0x64(r7)
    stw r6, 0x68(r7)
    stfs f0, 0xb10(r7)
    stfs f0, 0xb14(r7)
    stfs f0, 0xb18(r7)
    stw r30, 0x860(r7)
    stw r6, 0x54(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
lbl_8011327C:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    lwz r29, 0x84(r1)
    lwz r0, 0xb4(r1)
    lwz r28, 0x80(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_801132AC() {
    nofralloc
    stwu r1, -0x180(r1)
    mflr r0
    stw r0, 0x184(r1)
    stfd f31, 0x170(r1)
    psq_st f31, 0x178(r1), 0, 0
    stfd f30, 0x160(r1)
    psq_st f30, 0x168(r1), 0, 0
    stfd f29, 0x150(r1)
    psq_st f29, 0x158(r1), 0, 0
    stfd f28, 0x140(r1)
    psq_st f28, 0x148(r1), 0, 0
    stfd f27, 0x130(r1)
    psq_st f27, 0x138(r1), 0, 0
    stfd f26, 0x120(r1)
    psq_st f26, 0x128(r1), 0, 0
    stfd f25, 0x110(r1)
    psq_st f25, 0x118(r1), 0, 0
    stfd f24, 0x100(r1)
    psq_st f24, 0x108(r1), 0, 0
    stfd f23, 0xf0(r1)
    psq_st f23, 0xf8(r1), 0, 0
    stfd f22, 0xe0(r1)
    psq_st f22, 0xe8(r1), 0, 0
    stfd f21, 0xd0(r1)
    psq_st f21, 0xd8(r1), 0, 0
    stfd f20, 0xc0(r1)
    psq_st f20, 0xc8(r1), 0, 0
    stfd f19, 0xb0(r1)
    psq_st f19, 0xb8(r1), 0, 0
    stmw r22, 0x88(r1)
    lwz r0, 0x130(r3)
    mr r23, r3
    mr r24, r5
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80113344
    lwz r0, 0x134(r4)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_801136F0
lbl_80113344:
    xoris r3, r6, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f3, lbl_8027A498(r2)
    stw r0, 0x8(r1)
    lfs f1, lbl_8027A534(r2)
    lfd f2, 0x8(r1)
    lfs f0, lbl_8027A4A4(r2)
    fsubs f2, f2, f3
    fdivs f19, f2, f1
    fcmpo cr0, f19, f0
    bge lbl_8011337C
    fmr f19, f0
    b lbl_8011338C
lbl_8011337C:
    lfs f0, lbl_8027A4B4(r2)
    fcmpo cr0, f19, f0
    ble lbl_8011338C
    fmr f19, f0
lbl_8011338C:
    lis r4, lbl_8022342C@ha
    lis r3, 0xff40
    addi r29, r4, lbl_8022342C@l
    lfd f21, lbl_8027A498(r2)
    stfs f19, 0x460(r29)
    addi r31, r3, 0x40ff
    lfd f22, lbl_8027A540(r2)
    li r25, 0x0
    lfd f23, lbl_8027A518(r2)
    li r26, 0x0
    lfd f24, lbl_8027A538(r2)
    lis r30, 0x4330
    lfs f25, lbl_8027A548(r2)
    lfs f26, lbl_8027A54C(r2)
    lfd f27, lbl_8027A550(r2)
    lfd f28, lbl_8027A558(r2)
    lfs f29, lbl_8027A48C(r2)
    lfd f30, lbl_8027A568(r2)
    lfd f31, lbl_8027A560(r2)
lbl_801133D8:
    stw r23, 0x860(r29)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0x8(r1)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r31, 0x64(r29)
    fsub f0, f0, f21
    fmul f0, f22, f0
    fdiv f0, f0, f23
    fadd f0, f24, f0
    frsp f0, f0
    stfs f0, 0x460(r29)
    lwz r3, 0x1b0(r23)
    lwz r0, 0x2b8(r23)
    add r0, r3, r0
    neg r22, r0
    bl HSD_Rand
    mulli r3, r3, 0x2aaa
    subi r0, r22, 0x1555
    stw r30, 0x10(r1)
    xoris r0, r0, 0x8000
    xoris r3, r3, 0x8000
    stw r0, 0x1c(r1)
    stw r3, 0x14(r1)
    lfd f0, 0x10(r1)
    stw r30, 0x18(r1)
    fsubs f1, f0, f21
    lfd f0, 0x18(r1)
    fdivs f1, f1, f25
    fsubs f0, f0, f21
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r22, 0x24(r1)
    bl HSD_Rand
    bl HSD_Rand
    mulli r0, r3, 0x14
    stw r30, 0x28(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f21
    fdivs f0, f0, f25
    fadds f0, f26, f0
    stfs f0, 0xb00(r29)
    bl HSD_Rand
    mulli r0, r3, 0x14
    stw r30, 0x30(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f21
    fdivs f0, f0, f25
    fadds f0, f26, f0
    stfs f0, 0xb04(r29)
    bl HSD_Rand
    mulli r3, r3, 0x14
    xoris r0, r25, 0x8000
    stw r30, 0x38(r1)
    xoris r3, r3, 0x8000
    stw r0, 0x44(r1)
    stw r3, 0x3c(r1)
    lfd f0, 0x38(r1)
    stw r30, 0x40(r1)
    fsubs f1, f0, f21
    lfd f0, 0x40(r1)
    fdivs f1, f1, f25
    fadds f2, f26, f1
    fsub f1, f0, f21
    stfs f2, 0xb08(r29)
    lfs f0, 0x0(r24)
    stfs f0, 0xae0(r29)
    lfs f0, 0x4(r24)
    stfs f0, 0xae4(r29)
    lfs f0, 0x8(r24)
    stfs f0, 0xae8(r29)
    bl cos
    fmul f0, f27, f1
    xoris r0, r25, 0x8000
    stw r0, 0x4c(r1)
    stw r30, 0x48(r1)
    fmul f20, f19, f0
    lfd f0, 0x48(r1)
    fsub f1, f0, f21
    frsp f20, f20
    bl cos
    fmul f1, f28, f1
    addi r0, r22, 0x2
    srawi r4, r0, 2
    lfs f0, 0xae4(r29)
    addi r0, r4, 0x1000
    lwz r3, lbl_8027703C(r13)
    fmul f6, f19, f1
    rlwinm r28, r0, 2, 16, 29
    rlwinm r27, r4, 2, 16, 29
    lfsx f4, r3, r28
    lfsx f3, r3, r27
    fadds f0, f0, f20
    frsp f6, f6
    stfs f0, 0xae4(r29)
    fneg f1, f3
    lfs f5, 0xae0(r29)
    lfs f2, 0xae8(r29)
    fcmpo cr0, f20, f29
    fmuls f3, f6, f3
    addi r25, r25, 0x9
    fmuls f0, f6, f4
    fmadds f3, f29, f4, f3
    fmadds f0, f29, f1, f0
    fadds f1, f5, f3
    fadds f0, f2, f0
    stfs f1, 0xae0(r29)
    stfs f0, 0xae8(r29)
    lwz r22, 0x2c0(r23)
    bge lbl_80113600
    bl HSD_Rand
    mulli r4, r3, 0x18e3
    lis r3, 0x4330
    subi r0, r22, 0x18e3
    stw r3, 0x50(r1)
    lfd f2, lbl_8027A498(r2)
    xoris r4, r4, 0x8000
    stw r4, 0x54(r1)
    xoris r0, r0, 0x8000
    lfs f0, lbl_8027A548(r2)
    lfd f1, 0x50(r1)
    stw r0, 0x5c(r1)
    fsubs f1, f1, f2
    stw r3, 0x58(r1)
    fdivs f1, f1, f0
    lfd f0, 0x58(r1)
    fsubs f0, f0, f2
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r22, 0x64(r1)
    b lbl_80113650
lbl_80113600:
    bl HSD_Rand
    mulli r4, r3, 0x18e3
    lis r3, 0x4330
    xoris r0, r22, 0x8000
    stw r3, 0x68(r1)
    lfd f2, lbl_8027A498(r2)
    xoris r4, r4, 0x8000
    stw r4, 0x6c(r1)
    lfs f0, lbl_8027A548(r2)
    lfd f1, 0x68(r1)
    stw r0, 0x74(r1)
    fsubs f1, f1, f2
    stw r3, 0x70(r1)
    fdivs f1, f1, f0
    lfd f0, 0x70(r1)
    fsubs f0, f0, f2
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r22, 0x7c(r1)
lbl_80113650:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r8, lbl_8027703C(r13)
    stw r0, 0x84(r1)
    addi r0, r22, 0x2
    srawi r3, r0, 2
    lfsx f0, r8, r27
    stw r30, 0x80(r1)
    addi r0, r3, 0x1000
    rlwinm r3, r3, 2, 16, 29
    li r6, 0x0
    lfd f2, 0x80(r1)
    rlwinm r7, r0, 2, 16, 29
    lfsx f1, r8, r3
    li r0, 0xb
    fsub f2, f2, f21
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    fmul f2, f30, f2
    fdiv f2, f2, f23
    fadd f2, f31, f2
    frsp f2, f2
    fmuls f0, f2, f0
    fmuls f0, f0, f1
    stfs f0, 0xaf0(r29)
    lfsx f0, r8, r7
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0xaf4(r29)
    lfsx f0, r8, r28
    fmuls f0, f2, f0
    stw r6, 0x54(r29)
    stw r0, 0x58(r29)
    fmuls f0, f0, f1
    stfs f0, 0xaf8(r29)
    bl TskSendMsgTOT
    addi r26, r26, 0x1
    cmpwi r26, 0x14
    blt lbl_801133D8
lbl_801136F0:
    psq_l f31, 0x178(r1), 0, 0
    lfd f31, 0x170(r1)
    psq_l f30, 0x168(r1), 0, 0
    lfd f30, 0x160(r1)
    psq_l f29, 0x158(r1), 0, 0
    lfd f29, 0x150(r1)
    psq_l f28, 0x148(r1), 0, 0
    lfd f28, 0x140(r1)
    psq_l f27, 0x138(r1), 0, 0
    lfd f27, 0x130(r1)
    psq_l f26, 0x128(r1), 0, 0
    lfd f26, 0x120(r1)
    psq_l f25, 0x118(r1), 0, 0
    lfd f25, 0x110(r1)
    psq_l f24, 0x108(r1), 0, 0
    lfd f24, 0x100(r1)
    psq_l f23, 0xf8(r1), 0, 0
    lfd f23, 0xf0(r1)
    psq_l f22, 0xe8(r1), 0, 0
    lfd f22, 0xe0(r1)
    psq_l f21, 0xd8(r1), 0, 0
    lfd f21, 0xd0(r1)
    psq_l f20, 0xc8(r1), 0, 0
    lfd f20, 0xc0(r1)
    psq_l f19, 0xb8(r1), 0, 0
    lfd f19, 0xb0(r1)
    lmw r22, 0x88(r1)
    lwz r0, 0x184(r1)
    mtlr r0
    addi r1, r1, 0x180
    blr
}

asm void fn_8011376C() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r23, 0x5c(r1)
    mr r28, r4
    mr r23, r3
    mr r29, r5
    mr r30, r6
    mr r31, r7
    mr r24, r8
    mr r25, r9
    lwz r0, 0x130(r4)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801137B0
    lwz r0, 0x134(r29)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_80113A44
lbl_801137B0:
    addi r3, r1, 0x8
    bl PSMTXIdentity
    lis r3, lbl_8022342C@ha
    cmpwi r23, 0x1
    addi r3, r3, lbl_8022342C@l
    stw r28, 0x860(r3)
    lfs f2, 0x8(r30)
    lfs f1, 0x4(r30)
    lfs f0, 0x0(r30)
    stfs f0, 0xae0(r3)
    stfs f1, 0xae4(r3)
    stfs f2, 0xae8(r3)
    beq lbl_80113810
    bge lbl_8011381C
    cmpwi r23, 0x0
    bge lbl_801137F4
    b lbl_8011381C
lbl_801137F4:
    lwz r4, 0x1b0(r28)
    lis r3, 0x1
    addi r0, r3, -0x8000
    mr r26, r25
    add r3, r4, r24
    subf r27, r3, r0
    b lbl_8011381C
lbl_80113810:
    addis r27, r24, 0x1
    mr r26, r25
    addi r27, r27, -0x8000
lbl_8011381C:
    lis r4, 0x4330
    xoris r0, r31, 0x8000
    stw r0, 0x4c(r1)
    xoris r5, r26, 0x8000
    xoris r0, r27, 0x8000
    lis r3, lbl_8022342C@ha
    stw r4, 0x48(r1)
    addi r3, r3, lbl_8022342C@l
    lfd f4, lbl_8027A498(r2)
    lfd f1, 0x48(r1)
    lfs f0, lbl_8027A534(r2)
    fsubs f1, f1, f4
    lfs f2, lbl_8027A48C(r2)
    stw r5, 0x3c(r1)
    lfs f5, lbl_8027A490(r2)
    fdivs f6, f1, f0
    stw r4, 0x38(r1)
    lfs f0, lbl_8027A4A4(r2)
    lfd f3, 0x38(r1)
    stw r0, 0x44(r1)
    stw r4, 0x40(r1)
    lfd f1, 0x40(r1)
    fsubs f3, f3, f4
    fcmpo cr0, f6, f0
    stfs f2, 0xaf8(r3)
    fsubs f1, f1, f4
    fmuls f2, f5, f3
    fmuls f1, f5, f1
    stfs f2, 0xaf0(r3)
    stfs f1, 0xaf4(r3)
    bge lbl_801138A0
    fmr f6, f0
    b lbl_801138B0
lbl_801138A0:
    lfs f0, lbl_8027A4B4(r2)
    fcmpo cr0, f6, f0
    ble lbl_801138B0
    fmr f6, f0
lbl_801138B0:
    lis r3, lbl_8022342C@ha
    addi r4, r3, lbl_8022342C@l
    stfs f6, 0x460(r4)
    lwz r5, 0x298(r29)
    lwz r3, 0x294(r29)
    srawi r0, r5, 2
    addze r0, r0
    cmpw r0, r3
    ble lbl_801138E4
    lis r3, 0xff40
    addi r0, r3, 0x40ff
    stw r0, 0x60(r4)
    b lbl_80113914
lbl_801138E4:
    srwi r0, r5, 31
    add r0, r0, r5
    srawi r0, r0, 1
    cmpw r0, r3
    ble lbl_80113908
    lis r3, 0xdc96
    addi r0, r3, 0x2dff
    stw r0, 0x60(r4)
    b lbl_80113914
lbl_80113908:
    lis r3, 0x8081
    subi r0, r3, 0x1
    stw r0, 0x60(r4)
lbl_80113914:
    lis r3, lbl_8022342C@ha
    li r7, 0x0
    addi r6, r3, lbl_8022342C@l
    li r0, 0x2
    stw r7, 0x88(r6)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x54(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x128(r29)
    clrrwi. r0, r0, 31
    beq lbl_80113A44
    lwz r0, 0x138(r29)
    rlwinm. r0, r0, 0, 4, 4
    bne lbl_80113960
    li r0, 0xa
    stw r0, 0x870(r29)
lbl_80113960:
    lwz r0, 0x138(r28)
    rlwinm. r0, r0, 0, 4, 4
    bne lbl_80113974
    li r0, 0xa
    stw r0, 0x870(r28)
lbl_80113974:
    lwz r3, 0x858(r29)
    lis r0, 0x4330
    stw r0, 0x48(r1)
    li r4, -0x1
    xoris r0, r3, 0x8000
    lfd f1, lbl_8027A498(r2)
    stw r0, 0x4c(r1)
    lfd f2, lbl_8027A558(r2)
    lfd f0, 0x48(r1)
    fsub f0, f0, f1
    fmul f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r3, 0x44(r1)
    bl fn_8001E990
    lfs f1, lbl_8027A48C(r2)
    li r3, 0x2
    fmr f2, f1
    fmr f3, f1
    bl fn_800878EC
    lfs f1, lbl_8027A570(r2)
    li r3, 0x3
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A574(r2)
    li r3, 0x0
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A578(r2)
    li r3, 0x1
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    li r3, 0x14
    bl fn_80087A28
    li r3, 0x0
    li r4, 0x38
    bl fn_80087A3C
    li r3, 0x300
    li r4, 0x20d
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f1, lbl_8027A48C(r2)
    mr r3, r28
    mr r4, r30
    li r5, 0x14
    fmr f2, f1
    bl fn_801130D0
lbl_80113A44:
    lmw r23, 0x5c(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void show_character_specific_gfx() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    stw r30, 0x78(r1)
    mr r30, r5
    stw r29, 0x74(r1)
    mr r29, r4
    stw r28, 0x70(r1)
    mr r28, r3
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_80113BA0
    addi r3, r1, 0x38
    bl PSMTXIdentity
    lfs f1, 0x0(r30)
    addi r3, r1, 0x8
    lfs f2, 0x4(r30)
    lfs f3, 0x8(r30)
    bl PSMTXTrans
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
    lfs f0, lbl_8027A4B4(r2)
    addi r7, r3, lbl_8022342C@l
    li r0, 0x3
    stw r31, 0x864(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stfs f0, 0xaf0(r7)
    stfs f0, 0xaf4(r7)
    stfs f0, 0xaf8(r7)
    stw r28, 0x860(r7)
    stw r29, 0x864(r7)
    lwz r6, 0x4(r28)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x888(r28)
    cmpwi r0, -0x1
    beq lbl_80113BA0
    lfs f1, lbl_8027A48C(r2)
    li r3, 0x2
    fmr f2, f1
    fmr f3, f1
    bl fn_800878EC
    lfs f1, lbl_8027A570(r2)
    li r3, 0x3
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A574(r2)
    li r3, 0x0
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A578(r2)
    li r3, 0x1
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    li r3, 0x14
    bl fn_80087A28
    li r3, 0x0
    li r4, 0x38
    bl fn_80087A3C
    lfs f1, lbl_8027A48C(r2)
    mr r3, r28
    mr r4, r30
    li r5, 0x14
    fmr f2, f1
    bl fn_801130D0
lbl_80113BA0:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void show_character_specific_2_gfx() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    mr r31, r4
    stw r30, 0x78(r1)
    mr r30, r3
    stw r29, 0x74(r1)
    stw r28, 0x70(r1)
    mr r28, r5
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_80113D80
    addi r3, r1, 0x38
    bl PSMTXIdentity
    lfs f1, 0x0(r31)
    addi r3, r1, 0x8
    lfs f2, 0x4(r31)
    lfs f3, 0x8(r31)
    bl PSMTXTrans
    addi r4, r1, 0x38
    addi r3, r1, 0x8
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x38
    addi r4, r4, lbl_8022342C@l
    addi r29, r4, 0x960
    mr r4, r29
    bl PSMTXCopy
    xoris r3, r28, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lfd f3, lbl_8027A498(r2)
    stw r0, 0x68(r1)
    lfs f1, lbl_8027A4C4(r2)
    lfd f2, 0x68(r1)
    lfs f0, lbl_8027A4B4(r2)
    fsubs f2, f2, f3
    stw r29, 0x864(r3)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_80113C7C
    fmr f1, f0
    b lbl_80113C8C
lbl_80113C7C:
    lfs f0, lbl_8027A4A8(r2)
    fcmpo cr0, f1, f0
    ble lbl_80113C8C
    fmr f1, f0
lbl_80113C8C:
    lis r3, lbl_8022342C@ha
    addi r4, r3, lbl_8022342C@l
    stfs f1, 0xaf0(r4)
    addi r3, r4, 0xaf0
    stfs f1, 0xaf4(r4)
    stfs f1, 0xaf8(r4)
    lfs f0, 0x0(r31)
    stfs f0, 0xae0(r4)
    lfs f0, 0x4(r31)
    stfs f0, 0xae4(r4)
    lfs f0, 0x8(r31)
    stfs f0, 0xae8(r4)
    lwz r4, 0x2b8(r30)
    lwz r5, 0x2c0(r30)
    bl fn_80110274
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r30, 0x860(r7)
    li r4, 0x800
    li r5, 0x1
    lwz r6, 0x4(r30)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x888(r30)
    cmpwi r0, -0x1
    beq lbl_80113D80
    lfs f1, lbl_8027A48C(r2)
    li r3, 0x2
    fmr f2, f1
    fmr f3, f1
    bl fn_800878EC
    lfs f1, lbl_8027A570(r2)
    li r3, 0x3
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A574(r2)
    li r3, 0x0
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A578(r2)
    li r3, 0x1
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    li r3, 0x14
    bl fn_80087A28
    li r3, 0x0
    li r4, 0x38
    bl fn_80087A3C
    lfs f1, lbl_8027A48C(r2)
    mr r3, r30
    mr r4, r31
    li r5, 0x14
    fmr f2, f1
    bl fn_801130D0
lbl_80113D80:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void slow_slice_hit_gfx() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    mr r31, r4
    stw r30, 0x78(r1)
    mr r30, r3
    stw r29, 0x74(r1)
    stw r28, 0x70(r1)
    mr r28, r5
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_80113F48
    addi r3, r1, 0x38
    bl PSMTXIdentity
    lfs f1, 0x0(r31)
    addi r3, r1, 0x8
    lfs f2, 0x4(r31)
    lfs f3, 0x8(r31)
    bl PSMTXTrans
    addi r4, r1, 0x38
    addi r3, r1, 0x8
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x38
    addi r4, r4, lbl_8022342C@l
    addi r29, r4, 0x960
    mr r4, r29
    bl PSMTXCopy
    xoris r3, r28, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lfd f3, lbl_8027A498(r2)
    stw r0, 0x68(r1)
    lfs f1, lbl_8027A4C4(r2)
    lfd f2, 0x68(r1)
    lfs f0, lbl_8027A4B4(r2)
    fsubs f2, f2, f3
    stw r29, 0x864(r3)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_80113E5C
    fmr f1, f0
    b lbl_80113E6C
lbl_80113E5C:
    lfs f0, lbl_8027A4A8(r2)
    fcmpo cr0, f1, f0
    ble lbl_80113E6C
    fmr f1, f0
lbl_80113E6C:
    lis r3, lbl_8022342C@ha
    li r6, 0x0
    addi r8, r3, lbl_8022342C@l
    li r0, 0x8
    stfs f1, 0xaf0(r8)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stfs f1, 0xaf4(r8)
    stfs f1, 0xaf8(r8)
    lwz r7, 0x2b8(r30)
    neg r7, r7
    stw r7, 0x64(r8)
    lwz r7, 0x2c0(r30)
    neg r7, r7
    stw r6, 0x6c(r8)
    stw r7, 0x68(r8)
    stw r30, 0x860(r8)
    stw r6, 0x54(r8)
    stw r0, 0x58(r8)
    bl TskSendMsgTOT
    lwz r0, 0x888(r30)
    cmpwi r0, -0x1
    beq lbl_80113F48
    lfs f1, lbl_8027A48C(r2)
    li r3, 0x2
    fmr f2, f1
    fmr f3, f1
    bl fn_800878EC
    lfs f1, lbl_8027A570(r2)
    li r3, 0x3
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A574(r2)
    li r3, 0x0
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A578(r2)
    li r3, 0x1
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    li r3, 0x14
    bl fn_80087A28
    li r3, 0x0
    li r4, 0x38
    bl fn_80087A3C
    lfs f1, lbl_8027A48C(r2)
    mr r3, r30
    mr r4, r31
    li r5, 0x14
    fmr f2, f1
    bl fn_801130D0
lbl_80113F48:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_80113F68() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r27, 0x8c(r1)
    mr r29, r3
    mr r30, r4
    mr r27, r5
    lwz r31, 0x6c(r3)
    lwz r3, 0x9c(r31)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_80114598
    rlwinm. r0, r3, 0, 16, 16
    bne lbl_801140A8
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_801142F4
    xoris r3, r27, 0x8000
    lis r0, 0x4330
    stw r3, 0x7c(r1)
    lfd f3, lbl_8027A498(r2)
    stw r0, 0x78(r1)
    lfs f1, lbl_8027A4B0(r2)
    lfd f2, 0x78(r1)
    lfs f0, lbl_8027A4B4(r2)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_80113FDC
    fmr f1, f0
    b lbl_80113FEC
lbl_80113FDC:
    lfs f0, lbl_8027A4B8(r2)
    fcmpo cr0, f1, f0
    ble lbl_80113FEC
    fmr f1, f0
lbl_80113FEC:
    lis r3, lbl_8022342C@ha
    lis r8, 0x4330
    addi r10, r3, lbl_8022342C@l
    lfs f0, lbl_8027A48C(r2)
    stfs f1, 0xb00(r10)
    li r6, 0x0
    lfd f3, lbl_8027A498(r2)
    li r0, 0x6
    stfs f1, 0xb04(r10)
    li r3, 0x10
    lfs f4, lbl_8027A4BC(r2)
    li r4, 0x800
    stfs f1, 0xb08(r10)
    li r5, 0x1
    lwz r9, 0xf0(r31)
    lwz r7, 0xf4(r31)
    addis r11, r9, 0x1
    stw r8, 0x78(r1)
    xoris r9, r7, 0x8000
    stw r9, 0x7c(r1)
    addi r11, r11, -0x8000
    xoris r7, r11, 0x8000
    lfd f1, 0x78(r1)
    stw r7, 0x84(r1)
    fsubs f1, f1, f3
    stw r8, 0x80(r1)
    fmuls f2, f4, f1
    lfd f1, 0x80(r1)
    stfs f0, 0xb18(r10)
    fsubs f1, f1, f3
    stfs f2, 0xb10(r10)
    fmuls f1, f4, f1
    stfs f0, 0x10(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xb14(r10)
    lfs f0, 0x0(r30)
    stfs f1, 0xc(r1)
    stfs f0, 0xaf0(r10)
    lfs f0, 0x4(r30)
    stfs f0, 0xaf4(r10)
    lfs f0, 0x8(r30)
    stfs f0, 0xaf8(r10)
    lwz r7, 0xc8(r31)
    stw r7, 0x860(r10)
    stw r6, 0x54(r10)
    stw r0, 0x58(r10)
    bl TskSendMsgTOT
lbl_801140A8:
    lwz r0, 0x9c(r31)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_80114598
    lwz r3, 0x10(r29)
    lis r0, 0x400
    andis. r3, r3, 0x500
    cmpw r3, r0
    beq lbl_801140F8
    bge lbl_80114110
    lis r0, 0x100
    cmpw r3, r0
    beq lbl_801140DC
    b lbl_80114110
lbl_801140DC:
    li r3, 0x300
    li r4, 0x222
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114110
lbl_801140F8:
    li r3, 0x300
    li r4, 0x222
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80114110:
    lwz r3, 0x9c(r31)
    rlwinm. r0, r3, 0, 16, 16
    bne lbl_80114598
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_8011420C
    lwz r0, 0x0(r29)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8011416C
    bge lbl_80114144
    cmpwi r0, 0x8
    beq lbl_80114150
    b lbl_801141A4
lbl_80114144:
    cmpwi r0, 0x20
    beq lbl_80114188
    b lbl_801141A4
lbl_80114150:
    li r3, 0x300
    li r4, 0x203
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_8011416C:
    li r3, 0x300
    li r4, 0x204
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_80114188:
    li r3, 0x300
    li r4, 0x205
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_801141A4:
    lwz r0, 0x20(r29)
    cmpwi r0, 0x19
    ble lbl_801141CC
    li r3, 0x300
    li r4, 0x205
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_801141CC:
    cmpwi r0, 0x14
    ble lbl_801141F0
    li r3, 0x300
    li r4, 0x204
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_801141F0:
    li r3, 0x300
    li r4, 0x203
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_8011420C:
    lwz r0, 0x0(r29)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_80114254
    bge lbl_8011422C
    cmpwi r0, 0x8
    beq lbl_80114238
    b lbl_8011428C
lbl_8011422C:
    cmpwi r0, 0x20
    beq lbl_80114270
    b lbl_8011428C
lbl_80114238:
    li r3, 0x300
    li r4, 0x209
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_80114254:
    li r3, 0x300
    li r4, 0x20a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_80114270:
    li r3, 0x300
    li r4, 0x20b
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_8011428C:
    lwz r0, 0x20(r29)
    cmpwi r0, 0x19
    ble lbl_801142B4
    li r3, 0x300
    li r4, 0x20b
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_801142B4:
    cmpwi r0, 0x14
    ble lbl_801142D8
    li r3, 0x300
    li r4, 0x20a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_801142D8:
    li r3, 0x300
    li r4, 0x209
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_801142F4:
    addi r3, r1, 0x44
    bl PSMTXIdentity
    lfs f1, 0x0(r30)
    addi r3, r1, 0x14
    lfs f2, 0x4(r30)
    lfs f3, 0x8(r30)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x44
    addi r4, r4, lbl_8022342C@l
    addi r28, r4, 0x960
    mr r4, r28
    bl PSMTXCopy
    xoris r3, r27, 0x8000
    lis r0, 0x4330
    stw r3, 0x84(r1)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lfd f3, lbl_8027A498(r2)
    stw r0, 0x80(r1)
    lfs f1, lbl_8027A4A0(r2)
    lfd f2, 0x80(r1)
    lfs f0, lbl_8027A4A4(r2)
    fsubs f2, f2, f3
    stw r28, 0x864(r3)
    fdivs f3, f2, f1
    fcmpo cr0, f3, f0
    bge lbl_8011437C
    fmr f3, f0
    b lbl_8011438C
lbl_8011437C:
    lfs f0, lbl_8027A4A8(r2)
    fcmpo cr0, f3, f0
    ble lbl_8011438C
    fmr f3, f0
lbl_8011438C:
    xoris r3, r27, 0x8000
    lis r0, 0x4330
    stw r3, 0x84(r1)
    lis r3, lbl_8022342C@ha
    addi r9, r3, lbl_8022342C@l
    lfd f1, lbl_8027A498(r2)
    stw r0, 0x80(r1)
    li r6, 0x0
    lfs f2, lbl_8027A4AC(r2)
    li r0, 0x1
    lfd f0, 0x80(r1)
    li r3, 0x10
    stfs f3, 0x464(r9)
    fmuls f3, f3, f2
    fsubs f0, f0, f1
    li r4, 0x800
    li r5, 0x1
    stfs f3, 0x468(r9)
    fdivs f0, f0, f2
    lwz r8, 0xc8(r31)
    lwz r7, 0x2b8(r8)
    neg r7, r7
    stw r7, 0x64(r9)
    lwz r7, 0x2c0(r8)
    fneg f0, f0
    neg r7, r7
    stw r7, 0x68(r9)
    stfs f0, 0x46c(r9)
    stw r6, 0x6c(r9)
    stw r8, 0x860(r9)
    stw r6, 0x54(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x9c(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801144A8
    lwz r3, 0xc8(r31)
    lwz r0, 0x888(r3)
    cmpwi r0, -0x1
    beq lbl_801144A8
    lfs f1, lbl_8027A48C(r2)
    li r3, 0x2
    fmr f2, f1
    fmr f3, f1
    bl fn_800878EC
    lfs f1, lbl_8027A570(r2)
    li r3, 0x3
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A574(r2)
    li r3, 0x0
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A578(r2)
    li r3, 0x1
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    li r3, 0x14
    bl fn_80087A28
    li r3, 0x0
    li r4, 0x38
    bl fn_80087A3C
    lfs f1, lbl_8027A48C(r2)
    mr r4, r30
    lwz r3, 0xc8(r31)
    li r5, 0x14
    fmr f2, f1
    bl fn_801130D0
lbl_801144A8:
    lwz r0, 0x9c(r31)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_80114598
    lwz r0, 0x0(r29)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_801144FC
    bge lbl_801144D4
    cmpwi r0, 0x8
    beq lbl_801144E0
    b lbl_80114534
lbl_801144D4:
    cmpwi r0, 0x20
    beq lbl_80114518
    b lbl_80114534
lbl_801144E0:
    li r3, 0x300
    li r4, 0x203
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_801144FC:
    li r3, 0x300
    li r4, 0x204
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_80114518:
    li r3, 0x300
    li r4, 0x205
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_80114534:
    lwz r0, 0x20(r29)
    cmpwi r0, 0x19
    ble lbl_8011455C
    li r3, 0x300
    li r4, 0x205
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_8011455C:
    cmpwi r0, 0x14
    ble lbl_80114580
    li r3, 0x300
    li r4, 0x204
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80114598
lbl_80114580:
    li r3, 0x300
    li r4, 0x203
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80114598:
    lmw r27, 0x8c(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void show_atk_hit_gfx() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stmw r27, 0x7c(r1)
    mr r29, r3
    mr r30, r4
    mr r27, r5
    mr r31, r6
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_80114780
    addi r3, r1, 0x38
    bl PSMTXIdentity
    lfs f1, 0x0(r30)
    addi r3, r1, 0x8
    lfs f2, 0x4(r30)
    lfs f3, 0x8(r30)
    bl PSMTXTrans
    addi r4, r1, 0x38
    addi r3, r1, 0x8
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x38
    addi r4, r4, lbl_8022342C@l
    addi r28, r4, 0x960
    mr r4, r28
    bl PSMTXCopy
    xoris r3, r27, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lfd f3, lbl_8027A498(r2)
    stw r0, 0x68(r1)
    lfs f1, lbl_8027A4A0(r2)
    lfd f2, 0x68(r1)
    lfs f0, lbl_8027A4A4(r2)
    fsubs f2, f2, f3
    stw r28, 0x864(r3)
    fdivs f3, f2, f1
    fcmpo cr0, f3, f0
    bge lbl_80114660
    fmr f3, f0
    b lbl_80114670
lbl_80114660:
    lfs f0, lbl_8027A4A8(r2)
    fcmpo cr0, f3, f0
    ble lbl_80114670
    fmr f3, f0
lbl_80114670:
    xoris r3, r27, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lis r3, lbl_8022342C@ha
    addi r8, r3, lbl_8022342C@l
    lfd f1, lbl_8027A498(r2)
    stw r0, 0x68(r1)
    li r6, 0x0
    lfs f2, lbl_8027A4AC(r2)
    li r0, 0x1
    lfd f0, 0x68(r1)
    li r3, 0x10
    stfs f3, 0x464(r8)
    fmuls f3, f3, f2
    fsubs f0, f0, f1
    li r4, 0x800
    li r5, 0x1
    stfs f3, 0x468(r8)
    fdivs f0, f0, f2
    lwz r7, 0x2b8(r29)
    neg r7, r7
    stw r7, 0x64(r8)
    lwz r7, 0x2c0(r29)
    neg r7, r7
    fneg f0, f0
    stw r7, 0x68(r8)
    stw r6, 0x6c(r8)
    stfs f0, 0x46c(r8)
    stw r29, 0x860(r8)
    stw r6, 0x54(r8)
    stw r0, 0x58(r8)
    bl TskSendMsgTOT
    cmpwi r31, 0x0
    beq lbl_80114780
    lwz r0, 0x888(r29)
    cmpwi r0, -0x1
    beq lbl_80114780
    lfs f1, lbl_8027A48C(r2)
    li r3, 0x2
    fmr f2, f1
    fmr f3, f1
    bl fn_800878EC
    lfs f1, lbl_8027A570(r2)
    li r3, 0x3
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A574(r2)
    li r3, 0x0
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A578(r2)
    li r3, 0x1
    lfs f3, lbl_8027A48C(r2)
    fmr f2, f1
    bl fn_800878EC
    li r3, 0x14
    bl fn_80087A28
    li r3, 0x0
    li r4, 0x38
    bl fn_80087A3C
    lfs f1, lbl_8027A48C(r2)
    mr r3, r29
    mr r4, r30
    li r5, 0x14
    fmr f2, f1
    bl fn_801130D0
lbl_80114780:
    lmw r27, 0x7c(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_80114794() {
    nofralloc
    lwz r0, 0x4(r3)
    lis r3, lbl_802436D0@ha
    addi r3, r3, lbl_802436D0@l
    slwi r0, r0, 2
    lwzx r3, r3, r0
    blr
}

asm void fn_801147AC() {
    nofralloc
    lwz r0, 0x4(r3)
    lis r3, lbl_802436D0@ha
    addi r3, r3, lbl_802436D0@l
    slwi r0, r0, 2
    stwx r4, r3, r0
    blr
}

asm void fn_801147C4() {
    nofralloc
    lis r3, lbl_80243700@ha
    slwi r0, r4, 2
    addi r3, r3, lbl_80243700@l
    lwzx r3, r3, r0
    blr
}

asm void fn_801147D8() {
    nofralloc
    lis r3, lbl_80243700@ha
    slwi r0, r4, 2
    addi r3, r3, lbl_80243700@l
    stwx r5, r3, r0
    blr
}

asm void fn_801147EC() {
    nofralloc
    lwz r5, 0x4(r3)
    lis r3, lbl_80243720@ha
    addi r3, r3, lbl_80243720@l
    slwi r0, r4, 2
    mulli r4, r5, 0xc
    add r3, r3, r4
    lwzx r3, r3, r0
    blr
}

asm void fn_8011480C() {
    nofralloc
    lwz r6, 0x4(r3)
    lis r3, lbl_80243720@ha
    addi r3, r3, lbl_80243720@l
    slwi r0, r4, 2
    mulli r4, r6, 0xc
    add r3, r3, r4
    stwx r5, r3, r0
    blr
}

asm void fn_8011482C() {
    nofralloc
    lwz r5, 0x4(r3)
    lis r3, lbl_802437B0@ha
    addi r3, r3, lbl_802437B0@l
    slwi r0, r4, 2
    mulli r4, r5, 0xc
    add r3, r3, r4
    lwzx r3, r3, r0
    blr
}

asm void fn_8011484C() {
    nofralloc
    lwz r6, 0x4(r3)
    lis r3, lbl_802437B0@ha
    addi r3, r3, lbl_802437B0@l
    slwi r0, r4, 2
    mulli r4, r6, 0xc
    add r3, r3, r4
    stwx r5, r3, r0
    blr
}

asm void fn_8011486C() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_8011487C
    li r0, 0x9
    b lbl_80114880
lbl_8011487C:
    lwz r0, 0x4(r3)
lbl_80114880:
    mulli r5, r0, 0x28
    lis r3, lbl_80243840@ha
    slwi r0, r4, 2
    addi r3, r3, lbl_80243840@l
    add r3, r3, r5
    lwzx r3, r3, r0
    blr
}

asm void fn_8011489C() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_801148AC
    li r0, 0x9
    b lbl_801148B0
lbl_801148AC:
    lwz r0, 0x4(r3)
lbl_801148B0:
    mulli r6, r0, 0x28
    lis r3, lbl_80243840@ha
    slwi r0, r4, 2
    addi r3, r3, lbl_80243840@l
    add r3, r3, r6
    stwx r5, r3, r0
    blr
}

asm void fn_801148CC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8011B654
    bl fn_80104868
    li r0, 0x0
    stw r0, lbl_802773E8(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801148F8() {
    nofralloc
    blr
}

asm void fn_801148FC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r0, lbl_802773E8(r13)
    bne lbl_80114920
    li r0, 0x0
    b lbl_80114924
lbl_80114920:
    lwz r0, 0x1c(r3)
lbl_80114924:
    lis r4, lbl_80213670@ha
    slwi r0, r0, 2
    addi r4, r4, lbl_80213670@l
    stw r3, lbl_802773EC(r13)
    lwzx r12, r4, r0
    cmplwi r12, 0x0
    beq lbl_80114948
    mtctr r12
    bctrl
lbl_80114948:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80114958() {
    nofralloc
    lis r3, lbl_802436D0@ha
    li r0, 0x6
    addi r3, r3, lbl_802436D0@l
    li r7, 0x0
    addi r4, r3, 0x170
    addi r5, r3, 0xe0
    addi r6, r3, 0x50
    mtctr r0
lbl_80114978:
    li r0, 0x0
    stw r0, 0x0(r4)
    stw r0, 0x4(r4)
    stw r0, 0x8(r4)
    stw r0, 0xc(r4)
    stw r0, 0x10(r4)
    stw r0, 0x14(r4)
    stw r0, 0x18(r4)
    stw r0, 0x1c(r4)
    stw r0, 0x0(r5)
    stw r0, 0x0(r6)
    stw r0, 0x20(r4)
    stw r0, 0x4(r5)
    stw r0, 0x4(r6)
    stw r0, 0x8(r5)
    addi r5, r5, 0xc
    stw r0, 0x8(r6)
    addi r6, r6, 0xc
    stw r0, 0x24(r4)
    addi r4, r4, 0x28
    stw r0, 0x0(r4)
    addi r7, r7, 0x1
    stw r0, 0x4(r4)
    stw r0, 0x8(r4)
    stw r0, 0xc(r4)
    stw r0, 0x10(r4)
    stw r0, 0x14(r4)
    stw r0, 0x18(r4)
    stw r0, 0x1c(r4)
    stw r0, 0x0(r5)
    stw r0, 0x0(r6)
    stw r0, 0x20(r4)
    stw r0, 0x4(r5)
    stw r0, 0x4(r6)
    stw r0, 0x8(r5)
    addi r5, r5, 0xc
    stw r0, 0x8(r6)
    addi r6, r6, 0xc
    stw r0, 0x24(r4)
    addi r4, r4, 0x28
    bdnz lbl_80114978
    blr
}

asm void fn_80114A20() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr. r30, r3
    stw r0, lbl_802773E8(r13)
    bne lbl_80114A4C
    li r31, 0x0
    b lbl_80114AAC
lbl_80114A4C:
    stw r30, lbl_802773EC(r13)
    lwz r0, 0x0(r30)
    lwz r31, 0x1c(r30)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80114A70
    bl fn_8004F550
    lwz r0, 0x978(r3)
    stw r0, 0x978(r30)
    b lbl_80114AAC
lbl_80114A70:
    lwz r3, 0x4(r30)
    addi r0, r3, 0x2
    stw r0, 0x978(r30)
    lwz r0, 0x978(r30)
    cmpwi r0, 0x8
    blt lbl_80114A90
    li r0, 0x7
    stw r0, 0x978(r30)
lbl_80114A90:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80114AAC
    mr r3, r30
    bl fn_8004F570
    lwz r0, 0x978(r30)
    stw r0, 0x978(r3)
lbl_80114AAC:
    lis r3, lbl_802135C8@ha
    slwi r0, r31, 2
    addi r3, r3, lbl_802135C8@l
    lwzx r12, r3, r0
    cmplwi r12, 0x0
    beq lbl_80114ACC
    mtctr r12
    bctrl
lbl_80114ACC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80114AE4() {
    nofralloc
    mulli r0, r4, 0xb4
    lwz r3, 0x3c(r3)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    cmplwi r3, 0x0
    bne lbl_80114B04
    li r3, 0x0
    blr
lbl_80114B04:
    addi r3, r3, 0x44
    blr
}

asm void fn_80114B0C() {
    nofralloc
    cmpwi r6, 0x0
    bge lbl_80114B4C
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80114B28
    lwz r3, 0x28(r3)
    b lbl_80114B2C
lbl_80114B28:
    lwz r3, 0x24(r3)
lbl_80114B2C:
    lha r0, 0x0(r3)
    cmpw r5, r0
    bge lbl_80114B5C
    slwi r0, r5, 1
    add r3, r3, r0
    lha r5, 0x2(r3)
    b lbl_80114B5C
    b lbl_80114B5C
lbl_80114B4C:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80114B5C
    mr r5, r6
lbl_80114B5C:
    mulli r0, r5, 0xb4
    lwz r3, 0x3c(r4)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    addi r3, r3, 0x44
    blr
}

#else
/* RKO (04/10/26 09:19) — T5.53: C del port de code_8010a6ac.c, escrito desde el asm de GNT4: lo que alcanza el combate.
 * Proyectiles: 5 listas de 0xC B (get_projectiles(i) en eft_proj.c; +8 primer nodo; nodo +0 objeto, 1 = centinela,
 * +8 siguiente). */
#include "game/slib.h"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)

void* get_projectiles(s32 i);
void update_projectile(void* obj, s32 i);
void fn_8005D350(void* a, void* b);                 /* el asm le pasa r5 = 0, que no lee */
void* fn_80014FBC(int count, u32 size);
void fn_8011B654(void);
void fn_80104868(void);
u8* fn_8004F550(u8* c);
u8* fn_8004F570(u8* c);

extern gu32 lbl_80243A50[0x6C];     /* 6 bloques de 0x48 B: las 3 primeras palabras de cada uno */
extern gu32 lbl_80243688[0xC];
extern gu32 lbl_802773BC;
extern gu32 lbl_80277418;
extern u8 lbl_80222BA8[];           /* pool de memoria de SLIB */
extern gu32 lbl_802773E0;           /* pool de 0x3C nodos de 0x54 B (fn_80014FBC) */
extern gu32 lbl_802773E8;
extern gu32 lbl_802773EC;           /* personaje del último fn_80114A20 */
extern gu32 lbl_802135C8[0x2A];     /* void (*)(void) por personaje (+0x1C) */
extern gf32 lbl_802773D0;
extern gf32 lbl_802773D4;

/* RKO (04/10/26 09:19) — T5.53: accesores de dos floats globales (lfs + blr) */
f32 return_FLOAT_802773d0(void) { return lbl_802773D0.v; }
f32 return_FLOAT_802773d4(void) { return lbl_802773D4.v; }

/* RKO (04/10/26 09:19) — T5.53: limpieza de tablas de efectos: las 3 primeras palabras de 6 bloques de 0x48 B de
 * lbl_80243A50, las 12 de lbl_80243688 y dos contadores (el asm intercala las escrituras; no se solapan). */
void fn_8010D708(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        lbl_80243A50[i * 0x12 + 0].v = 0;
        lbl_80243A50[i * 0x12 + 1].v = 0;
        lbl_80243A50[i * 0x12 + 2].v = 0;
    }
    for (i = 0; i < 0xC; i++) lbl_80243688[i].v = 0;
    lbl_802773BC.v = 0;
    lbl_80277418.v = 0;
}

/* RKO (04/10/26 09:19) — T5.53: choque entre proyectiles: cada objeto de la lista i contra cada objeto de las otras 4
 * (fn_8005D350(a, b), en chr_tbl.c). El objeto de la lista exterior se toma una vez por nodo, como el asm (r29). */
void fn_8010D9F4(void) {
    s32 i, j;

    for (i = 0; i < 5; i++) {
        u8* n = DP(u8, CU32(get_projectiles(i), 0x8));
        u32 a;

        while ((a = CU32(n, 0x0)) != 1) {
            for (j = 0; j < 5; j++) {
                u8* m;
                u32 b;

                if (i == j) continue;
                m = DP(u8, CU32(get_projectiles(j), 0x8));
                while ((b = CU32(m, 0x0)) != 1) {
                    fn_8005D350(GP_RAW(void, a), GP_RAW(void, b));
                    m = DP(u8, CU32(m, 0x8));
                }
            }
            n = DP(u8, CU32(n, 0x8));
        }
    }
}

/* RKO (04/10/26 09:19) — T5.53: update_projectile(objeto, i) para cada objeto de las 5 listas. */
void update_projectiles(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        u8* n = DP(u8, CU32(get_projectiles(i), 0x8));
        u32 o;

        while ((o = CU32(n, 0x0)) != 1) {
            update_projectile(GP_RAW(void, o), i);
            n = DP(u8, CU32(n, 0x8));
        }
    }
}

/* RKO (04/10/26 09:19) — T5.53: libera el pool de lbl_802773E0 (SLIB_M_Free en el pool lbl_80222BA8) y lo deja a 0. */
void fn_8010F548(void) {
    SLIB_M_Free(GADDR(lbl_80222BA8), GP_RAW(void, lbl_802773E0.v));   /* pool u32 → unsigned long del prototipo */
    lbl_802773E0.v = 0;
}

/* RKO (04/10/26 09:19) — T5.53: crea el pool de 0x3C nodos de 0x54 B (fn_80014FBC) en lbl_802773E0 y lo devuelve (r3
 * sigue siendo el de fn_80014FBC al volver). */
u32 fn_8010F57C(void) {
    u32 p = GA_RAW(fn_80014FBC(0x3C, 0x54));

    lbl_802773E0.v = p;
    return p;
}

/* RKO (04/10/26 09:19) — T5.53: fn_8011B654 y fn_80104868 (los dos sin argumentos) y lbl_802773E8 = 0. */
void fn_801148CC(void) {
    fn_8011B654();
    fn_80104868();
    lbl_802773E8.v = 0;
}

/* RKO (04/10/26 09:19) — T5.53: preparación por personaje (0x47 de la VM, seq6.c). lbl_802773E8 = 0; sin personaje,
 * k = 0. Con él: lbl_802773EC = c, k = +0x1C; con 0x01000000 en +0x0, +0x978 = el de fn_8004F550(c) (el dueño); si no,
 * +0x978 = +0x4 + 2 (tope 7) y, con 0x00800000 en +0x0, se copia al de fn_8004F570(c). Después llama a la entrada k de
 * lbl_802135C8 si no es 0 (el asm le deja r3 = la tabla, que ninguna entrada lee). */
void fn_80114A20(void* cp) {
    u8* c = (u8*)cp;
    u32 k;
    u32 fn;

    lbl_802773E8.v = 0;
    if (c == NULL) {
        k = 0;
    } else {
        u32 f;

        lbl_802773EC.v = GADDR(c);
        f = CU32(c, 0x0);
        k = CU32(c, 0x1C);
        if (f & 0x01000000) {
            u8* o = fn_8004F550(c);

            CU32(c, 0x978) = CU32(o, 0x978);
        } else {
            CU32(c, 0x978) = CU32(c, 0x4) + 2;
            if ((s32)CU32(c, 0x978) >= 8) CU32(c, 0x978) = 7;
            if (CU32(c, 0x0) & 0x00800000) {
                u8* o = fn_8004F570(c);

                CU32(o, 0x978) = CU32(c, 0x978);
            }
        }
    }
    fn = DP(gu32, GADDR(lbl_802135C8) + (k << 2))->v;
    if (fn != 0) GFNCALL(void (*)(void), fn)();
}

/* RKO (08/10/26 13:32) — T5.54: fn_8010D938, fn_801148F8, fn_801148FC y fn_80114958, desde el asm. */
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)

extern gu32 lbl_802261C8[4];        /* centinelas de las 4 listas de equipo */
extern gu32 lbl_80213670[0x2A];     /* void (*)(void) por personaje (+0x1C), la pareja de lbl_802135C8 */
extern gu32 lbl_80243720[0x24];     /* 12 × 0xC B (lbl_802436D0 + 0x50) */
extern gu32 lbl_802437B0[0x24];     /* 12 × 0xC B (lbl_802436D0 + 0xE0) */
extern gu32 lbl_80243840[0x78];     /* 12 × 0x28 B (lbl_802436D0 + 0x170) */

/* ¿hay un proyectil activo de otro equipo? Recorre las 5 listas de proyectiles saltando la i (< 4) cuyo centinela de
 * equipo sea el del personaje (+0x970, releído en cada vuelta; la lista 4 no tiene equipo y se recorre siempre).
 * Activo: sin el bit 0 de +0x9C, +0x28 != 0 y +0x18 != -1. */
s32 fn_8010D938(void* cp) {
    u8* c = (u8*)cp;
    s32 i;

    for (i = 0; i < 5; i++) {
        u8* n;
        u32 o;

        if (i < 4 && CU32(c, 0x970) == lbl_802261C8[i].v) continue;
        n = DP(u8, CU32(get_projectiles(i), 0x8));
        while ((o = CU32(n, 0x0)) != 1) {
            u8* p = DP(u8, o);

            if (!(CU32(p, 0x9C) & 1) && CS32(p, 0x28) != 0 && CS32(p, 0x18) != -1) return 1;
            n = DP(u8, CU32(n, 0x8));
        }
    }
    return 0;
}

/* entrada 0 de lbl_80213670 (blr) */
void fn_801148F8(void) {
}

/* como fn_80114A20 pero con la tabla lbl_80213670: lbl_802773E8 = 0, k = +0x1C del personaje (0 sin él),
 * lbl_802773EC = c (también NULL) y llamada a la entrada k si no es 0. El asm le deja r3 = c, que ninguna de las 31
 * funciones distintas de la tabla lee (callgraph argregs). */
void fn_801148FC(void* cp) {
    u8* c = (u8*)cp;
    u32 k;
    u32 fn;

    lbl_802773E8.v = 0;
    k = (c == NULL) ? 0 : CU32(c, 0x1C);
    lbl_802773EC.v = GADDR(c);
    fn = DP(gu32, GADDR(lbl_80213670) + (k << 2))->v;
    if (fn != 0) GFNCALL(void (*)(void), fn)();
}

/* entrada 0 de lbl_802135C8: pone a 0 lbl_802436D0+0x50…+0x350, es decir, los 12 elementos de las tablas de 0xC B
 * lbl_80243720 y lbl_802437B0 y de la de 0x28 B lbl_80243840 (el asm desenrolla 2 por vuelta; solo escribe) */
void fn_80114958(void) {
    s32 i, j;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 10; j++) lbl_80243840[i * 10 + j].v = 0;
        for (j = 0; j < 3; j++) {
            lbl_802437B0[i * 3 + j].v = 0;
            lbl_80243720[i * 3 + j].v = 0;
        }
    }
}
#undef CS32
/* RKO (08/10/26 15:05) — T5.54 (vm26, para empalmar en code_8010a6ac.c): fn_8010C9A0, fn_8010CA24 y fn_8010CD0C, desde
 * el asm. fn_8010CA24 la llama la CPU del modo entrenamiento (fn_800BC8A8) cada frame y devuelve un float: en stub, el
 * port leía basura de xmm0. */
#include "guest/ppcfp.h"
s32 fn_801093B8(void* c);                 /* eft_proj.c: lista de proyectiles propia del personaje */
s32 fn_80042254(gf32* v);                 /* chr_phys.c: ángulo horizontal de un vector (0x10000 = 360°) */
f32 fn_80062090(void);                    /* altura del suelo (el asm le pasa r3 = 0, que no lee) */
f32 PSVECDistance(const void* a, const void* b);
extern gf32 lbl_8027A2F0;                 /* 0.0f */
extern gf32 lbl_8027A3B8;                 /* 1000.0f */
extern gf32 lbl_8027A3BC;                 /* -1.0f */
extern gf32 lbl_8027A390;                 /* 360 / 0x10000 */
extern gf32 lbl_802773CC;                 /* altura del proyectil elegido sobre el suelo (≥ 0) */
extern gs16 lbl_802773C8;                 /* su +0xC4 */

#define CF32(c, o) (((gf32*)((u8*)(c) + (o)))->v)

/* traslación de mundo del JObj del hueco -1 del modelo m (m+0x3C → +0xA8: +0x50/+0x60/+0x70) */
static void pj_pos(gf32* v, u32 m) {
    u8* j = DP(u8, CU32(DP(u8, CU32(DP(u8, m), 0x3C)), 0xA8));

    v[0].v = CF32(j, 0x50);
    v[1].v = CF32(j, 0x60);
    v[2].v = CF32(j, 0x70);
}

/* 0x8010C9A0: distancia en el plano XZ entre el personaje c (modelo en +0x110) y el proyectil p (modelo en +0xD8):
 * |PSVECDistance| con las dos y a 0 (fabs + frsp, exacto en simple) */
f32 fn_8010C9A0(void* c, void* p) {
    f32 z = lbl_8027A2F0.v;
    gf32 a[3], b[3];

    pj_pos(a, CU32(c, 0x110));
    pj_pos(b, CU32(p, 0xD8));
    b[1].v = z;
    a[1].v = z;
    return __builtin_fabsf(PSVECDistance((void*)a, (void*)b)); /* vectores BE locales (T5.38) */
}

/* 0x8010CA24: el proyectil vivo (+0x10 & 0x20, sin el bit 0 de +0x9C) de las otras listas (no la de fn_801093B8(c)) más
 * cercano (k = 0, 2) o más lejano (k = 1) al personaje c en XZ, en *out (0 si no hay; con k = 0/1 también sin 0x800 en
 * +0x9C). Devuelve la distancia (desde 1000 en k = 0/2 y desde 0 en k = 1) o -1 sin proyectil (también con k fuera de
 * 0-2, sin recorrer las listas). Con proyectil: lbl_802773D4 = -(+0xF0) y lbl_802773D0 = fn_80042254(proyectil − c),
 * los dos en grados; lbl_802773CC = su altura sobre fn_80062090() (≥ 0) y lbl_802773C8 = su +0xC4 (s16). */
f32 fn_8010CA24(u8* c, s32 k, void* outp) {
    gu32* out = (gu32*)outp;
    s32 own = fn_801093B8(c);
    f32 best = 0;
    s32 i;

    out->v = 0;
    if (k >= 0 && k < 3) {
        best = k == 1 ? lbl_8027A2F0.v : lbl_8027A3B8.v;
        for (i = 0; i < 5; i++) {
            u8* n;
            u32 o;

            if (i == own) continue;
            n = DP(u8, CU32(get_projectiles(i), 0x8));
            while ((o = CU32(n, 0x0)) != 1) {
                u8* p = DP(u8, o);

                if ((CU32(p, 0x10) & 0x20) && !(CU32(p, 0x9C) & 1) && (k == 2 || !(CU32(p, 0x9C) & 0x800))) {
                    f32 d = fn_8010C9A0(c, p);

                    if (k == 1 ? d > best : d < best) { /* fcmpo + ble/bge: con NaN no cambia */
                        best = d;
                        out->v = o;
                    }
                }
                n = DP(u8, CU32(n, 0x8));
            }
        }
    }
    if (out->v == 0) return lbl_8027A3BC.v;
    {
        u8* p = DP(u8, out->v);
        gf32 a[3], b[3], v[3];
        f32 h;

        lbl_802773D4.v = PPC_FMULS(lbl_8027A390.v, (f32)(s32)(0u - CU32(p, 0xF0)));
        pj_pos(a, CU32(c, 0x110));
        pj_pos(b, CU32(p, 0xD8));
        v[0].v = PPC_FSUBS(b[0].v, a[0].v);   /* RKO (14/10/26 19:13) — T5.64: fsubs con el NaN de frA (era C plano) */
        v[1].v = PPC_FSUBS(b[1].v, a[1].v);
        v[2].v = PPC_FSUBS(b[2].v, a[2].v);
        lbl_802773D0.v = PPC_FMULS(lbl_8027A390.v, (f32)fn_80042254(v));
        h = PPC_FSUBS(b[1].v, fn_80062090());
        lbl_802773CC.v = h;
        if (h < lbl_8027A2F0.v) lbl_802773CC.v = lbl_8027A2F0.v;
        lbl_802773C8.v = ((gs16*)(p + 0xC4))->v; /* lha + sth */
    }
    return best;
}

/* 0x8010CD0C: lbl_802773D4 = x */
void fn_8010CD0C(f32 x) { lbl_802773D4.v = x; }
#undef CF32

/* RKO (09/10/26 18:13) — T5.56: fn_80114AE4 y fn_80114B0C, desde el asm: matriz (+0x44) del JObj (+0xA8) del hueco i
 * (huecos de 0xB4 B en +0x3C del modelo m). fn_80114B0C traduce antes el hueco con el descriptor a del personaje (el
 * +0x114): con alt < 0, si i < t[0] (s16, con signo), i = t[1 + i], siendo t la tabla de s16 de +0x28 con el bit 0x4
 * de +0x0 o la de +0x24 sin él; con alt ≥ 0, i = alt solo con el bit 0x4. No comprueba el JObj (NULL → 0x44, como el
 * asm). Era el fallo latente de T5.55: como stub devolvía 0 y fn_80103F28 leía F32(NULL, 0xC) con la primera burbuja
 * del agua (escenario 0x17). Las direcciones se calculan en 32 bits como el asm (mulli/slwi). */
void* fn_80114AE4(void* mp, s32 i) {
    u32 j = CU32(DP(u8, CU32(mp, 0x3C) + (u32)i * 0xB4), 0xA8);

    if (j == 0) return NULL;
    return GP_RAW(void, j + 0x44); /* sin desreferenciar, como el asm */
}

void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt) {
    u8* a = (u8*)ap;

    if (alt < 0) {
        u32 t = CU32(a, (CU32(a, 0x0) & 4) ? 0x28 : 0x24);

        if (i < DP(gs16, t)->v) i = DP(gs16, t + ((u32)i << 1) + 2)->v; /* lha + lha con el índice */
    } else if (CU32(a, 0x0) & 4) {
        i = alt;
    }
    return GP_RAW(void, CU32(DP(u8, CU32(mp, 0x3C) + (u32)i * 0xB4), 0xA8) + 0x44);
}

/* RKO (09/10/26 18:13) — T5.56: accesores de las tablas por personaje de lbl_802436D0 (las que limpia fn_80114958),
 * desde el asm: fila = +0x4 del personaje c (en las de 0x28 B, 9 sin personaje), columna i (palabras). Las llama la VM
 * (seq6.c, grupo 0x47). */
u32 fn_8011482C(void* c, s32 i) { return DP(gu32, GADDR(lbl_802437B0) + CU32(c, 0x4) * 0xC + ((u32)i << 2))->v; }
void fn_8011480C(void* c, s32 i, u32 v) { DP(gu32, GADDR(lbl_80243720) + CU32(c, 0x4) * 0xC + ((u32)i << 2))->v = v; }
void fn_8011484C(void* c, s32 i, u32 v) { DP(gu32, GADDR(lbl_802437B0) + CU32(c, 0x4) * 0xC + ((u32)i << 2))->v = v; }

u32 fn_8011486C(void* c, s32 i) {
    u32 k = (c == NULL) ? 9 : CU32(c, 0x4);

    return DP(gu32, GADDR(lbl_80243840) + k * 0x28 + ((u32)i << 2))->v;
}

void fn_8011489C(void* c, s32 i, u32 v) {
    u32 k = (c == NULL) ? 9 : CU32(c, 0x4);

    DP(gu32, GADDR(lbl_80243840) + k * 0x28 + ((u32)i << 2))->v = v;
}

/* RKO (10/10/26 13:52) — T5.59: el resto de accesores de lbl_802436D0, desde el asm (lwz/stw con slwi y, en la tabla
 * de 0xC B, mulli; índices en u32 como el asm). fn_80114794/fn_801147AC: palabra por personaje (fila = +0x4 de c) de
 * lbl_802436D0 (0x30 B); fn_801147C4/fn_801147D8: palabra i de lbl_80243700 (0x20 B; el asm no lee r3); fn_801147EC:
 * la lectura de lbl_80243720 que faltaba junto a fn_8011480C. Las cuatro primeras las llama el grupo 0x49 de la VM
 * (seq6.c; fn_80114794, 72 llamadas como stub, devolvía 0). */
extern gu32 lbl_802436D0[0xC];
extern gu32 lbl_80243700[8];

u32 fn_80114794(void* c) { return DP(gu32, GADDR(lbl_802436D0) + (CU32(c, 0x4) << 2))->v; }
void fn_801147AC(void* c, u32 v) { DP(gu32, GADDR(lbl_802436D0) + (CU32(c, 0x4) << 2))->v = v; }
u32 fn_801147C4(u32 unused, s32 i) {
    (void)unused;
    return DP(gu32, GADDR(lbl_80243700) + ((u32)i << 2))->v;
}
void fn_801147D8(u32 unused, s32 i, u32 v) {
    (void)unused;
    DP(gu32, GADDR(lbl_80243700) + ((u32)i << 2))->v = v;
}
u32 fn_801147EC(void* c, s32 i) { return DP(gu32, GADDR(lbl_80243720) + CU32(c, 0x4) * 0xC + ((u32)i << 2))->v; }

/* RKO (09/10/26 18:13) — T5.56: manejadores de eventos de escena de lbl_80212868 (0x2A/00 de la VM, despachados por
 * fn_800E9518 en code_800e657c.c con (seq, b, pc); devuelven el pc siguiente). Son eventos de cámara: rellenan el
 * bloque de GameState (lbl_8022342C) +0x58 = tipo, +0x5C… parámetros, +0x860 = personaje, +0x864 = matriz de su hueco
 * (fn_80114B0C), y avisan a las tareas de prioridad 0x10 con el mensaje 0x800. Sin b, el personaje es GameState
 * +0x888 (descriptor) / +0x88C. En el escenario 0x17 (lbl_802261D8 +0x90) con agua (get_disable_water() = 0 y
 * fn_8004F234(0) = 0) cambian el modo de +0x88 a 3 y limitan la intensidad a [0.8, 1.1] con fn_800E413C. Como stubs
 * devolvían NULL: el hilo repetía el 0x2A/00 en cada frame (fn_80111E94, 17 757 veces en T5.55) y fn_800E9518
 * volvía a escribir +0x54/+0x58. Los floats que el asm copia con lfs/stfs sin operar van como bits. */
struct _SEQ_T;
extern u8 lbl_8022342C[];               /* GameState */
extern u8 lbl_802261D8[];               /* +0x90: escenario */
extern gu32 lbl_8027703C;               /* tabla de senos (0x4000 por vuelta; coseno = +0x1000) */
extern gf32 lbl_8027A478;               /* 0.8f */
extern gf32 lbl_8027A47C;               /* 1.1f */
extern gf64 lbl_8027A480;               /* 3.5 */
extern gf32 lbl_8027A488;               /* 182.04445f (0x10000 / 360) */
extern gf32 lbl_8027A48C;               /* 0.0f */
extern gf32 lbl_8027A490;               /* 360 / 0x10000 */
extern gf32 lbl_8027A4AC;               /* 2.5f */
extern gf64 lbl_8027A508;               /* 0.5 */
extern gf64 lbl_8027A510;               /* -0.5 */
extern gf64 lbl_8027A518;               /* 65536.0 */
extern gf64 lbl_8027A520;               /* 1.0 */
extern gf64 lbl_8027A528;               /* -1.0 */
u32 HSD_Rand(void);
s32 get_disable_water(void);
s32 fn_8004F234(s32 x);
f32 fn_800E413C(f32 x, f32 lo, f32 hi);  /* code_800d9434.c: limita x a [lo, hi] */
int TskSendMsgTOT(int prio, int msg, int cnt);

#define GSU(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define GSF(o) (((gf32*)(lbl_8022342C + (o)))->v)
#define PCU(n) (((gu32*)pc)[n].v)
#define PCF(n) (((gf32*)pc)[n].v)
#define SINT(ang, d) (DP(gf32, lbl_8027703C.v + ((((u32)(ang) + (d)) << 2) & 0xFFFC))->v) /* rlwinm 2,16,29 */

/* ¿escenario 0x17 con agua? (el asm llama a fn_8004F234 solo si get_disable_water() es 0) */
static int ev_water(void) {
    if (((gs32*)(lbl_802261D8 + 0x90))->v != 0x17) return 0;
    return get_disable_water() == 0 && fn_8004F234(0) == 0;
}

/* personaje del evento: con b, descriptor b+0x114 y dueño b; sin b, GameState +0x888 / +0x88C */
static u8* ev_chr(void* b, u32* owner) {
    if (b != NULL) {
        *owner = GADDR(b);
        return DP(u8, CU32(b, 0x114));
    }
    *owner = GSU(0x88C);
    return DP(u8, GSU(0x888));
}

/* 0x80110868: temblor por impacto en el suelo. GameState +0x860 = c; p = traslación de la matriz del hueco i
 * (+0xC/+0x1C/+0x2C); con el bit 0 de k, p.y = altura del suelo (fn_80062090). Si p.y ≤ 3.5 (fcmpo + cror: NaN no
 * entra): +0xAE0… = (p.x, suelo (otra llamada), p.z), +0xAF0 = +0xAF8 = 0, +0xAF4 = ángulo en grados de
 * -c+0x1B0 + fctiwz(182.04 · azar(0..0xB3)), +0x460 = s, +0x60 = w; a +0xAE0… se le suma v girado en XZ por
 * (−c+0x1B0 + 2) >> 2, +0x58 = 0x1A y mensaje 0x800. */
void fn_80110868(void* cp, u32 k, s32 i, void* vp, u32 w, f32 s) {
    u8* c = (u8*)cp;
    gf32* v = (gf32*)vp;
    u8* a = DP(u8, CU32(c, 0x114));
    u8* j;
    f32 p0, p1, p2, f8, f3, f2, f4, f0, sn, cs, x;
    u32 r, q, ang;
    s32 h;

    GSU(0x860) = GADDR(c);
    j = (u8*)fn_80114B0C(a, DP(void, CU32(a, 0x3C)), i, -1);
    p0 = ((gf32*)(j + 0xC))->v;
    p1 = ((gf32*)(j + 0x1C))->v;
    p2 = ((gf32*)(j + 0x2C))->v;
    if (k & 1) p1 = fn_80062090();
    if (!((f64)p1 <= lbl_8027A480.v)) return;
    x = fn_80062090();
    GSF(0xAE0) = p0;
    GSF(0xAE4) = PPC_FRSP(x);
    GSF(0xAE8) = p2;
    r = HSD_Rand();
    q = (u32)((s32)((r & 0xFFFF) * 0xB4) / 0x10000);
    ang = 0u - CU32(c, 0x1B0);
    h = (s32)(ang + 2) >> 2;
    GSF(0xAF0) = lbl_8027A48C.v;
    GSF(0xAF8) = lbl_8027A48C.v;
    f8 = GSF(0xAE0);
    GSF(0x460) = s;
    f3 = GSF(0xAE4);
    GSU(0x60) = w;
    f2 = GSF(0xAE8);
    ang += (u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A488.v, (f32)(s32)q));
    GSF(0xAF4) = PPC_FMULS(lbl_8027A490.v, (f32)(s32)ang);
    sn = SINT(h, 0);
    cs = SINT(h, 0x1000);
    f4 = PPC_FMADDS(v[0].v, cs, PPC_FMULS(v[2].v, sn));
    f0 = PPC_FMADDS(v[0].v, -sn, PPC_FMULS(v[2].v, cs));
    /* RKO (15/10/26 15:31) — T5.65 (eventos): fadds con el NaN de frA (PPC_FADDS), no + de C (T5.57) */
    GSF(0xAE0) = PPC_FADDS(f8, f4);
    x = PPC_FADDS(f3, v[1].v);
    GSF(0xAE8) = PPC_FADDS(f2, f0);
    GSU(0x58) = 0x1A;
    GSF(0xAE4) = x;
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* 0x80110A58: como fn_80110868 sin desplazamiento ni giro: +0xAE0… = (p.x, suelo, p.z), +0xAF0 = +0xAF8 = 0,
 * +0x460 = s, +0x60 = 0, +0x58 = 0x1A y +0xAF4 = el ángulo en grados de -c+0x1B0 + fctiwz(182.04 · azar(0..0xB3)). */
void fn_80110A58(void* cp, u32 k, s32 i, f32 s) {
    u8* c = (u8*)cp;
    u8* a = DP(u8, CU32(c, 0x114));
    u8* j;
    f32 p0, p1, p2, x;
    u32 r, q, ang;

    GSU(0x860) = GADDR(c);
    j = (u8*)fn_80114B0C(a, DP(void, CU32(a, 0x3C)), i, -1);
    p0 = ((gf32*)(j + 0xC))->v;
    p1 = ((gf32*)(j + 0x1C))->v;
    p2 = ((gf32*)(j + 0x2C))->v;
    if (k & 1) p1 = fn_80062090();
    if (!((f64)p1 <= lbl_8027A480.v)) return;
    x = fn_80062090();
    GSF(0xAE0) = p0;
    GSF(0xAE4) = PPC_FRSP(x);
    GSF(0xAE8) = p2;
    r = HSD_Rand();
    q = (u32)((s32)((r & 0xFFFF) * 0xB4) / 0x10000);
    ang = 0u - CU32(c, 0x1B0);
    GSF(0xAF0) = lbl_8027A48C.v;
    GSF(0xAF8) = lbl_8027A48C.v;
    GSF(0x460) = s;
    GSU(0x60) = 0;
    GSU(0x58) = 0x1A;
    ang += (u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A488.v, (f32)(s32)q));
    GSF(0xAF4) = PPC_FMULS(lbl_8027A490.v, (f32)(s32)ang);
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* 0x80111E94, evento 9 (+0x58 = 0xD): +0x64 = pc[0], +0x864 = matriz del hueco pc[1], +0x74 = pc[2]·16 (con pc[2] < 0,
 * azar 0..0xFFF), +0x68 = pc[3], +0x460 = pc[4] (float), +0x70 = pc[5] (1 si ≤ 0); modo +0x88 = 1 y +0x6C = 0xC, o con
 * agua +0x88 = 3, +0x6C = 0, +0x460 limitado y +0x70 = 1; +0x8C = el +0x88 anterior. Sigue en pc + 6. */
unsigned int* fn_80111E94(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner, prev, n;
    u8* a;

    (void)seq;
    a = ev_chr(b, &owner);
    prev = GSU(0x88);
    GSU(0x64) = PCU(0);
    GSU(0x864) = GADDR(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), PCU(1), -1));
    if ((s32)PCU(2) < 0) {
        GSU(0x74) = (u32)((s32)((HSD_Rand() << 12) & 0x0FFFF000) / 0x10000); /* rlwinm 12,4,19 + srawi/addze */
    } else {
        GSU(0x74) = PCU(2) << 4;
    }
    GSU(0x68) = PCU(3);
    GSU(0x460) = PCU(4);
    n = 1;
    if ((s32)PCU(5) > 0) n = PCU(5);
    GSU(0x70) = n;
    if (!ev_water()) {
        GSU(0x88) = 1;
        GSU(0x6C) = 0xC;
    } else {
        GSU(0x88) = 3;
        GSU(0x6C) = 0;
        GSF(0x460) = fn_800E413C(GSF(0x460), lbl_8027A478.v, lbl_8027A47C.v);
        GSU(0x70) = 1;
    }
    GSU(0x860) = owner;
    GSU(0x8C) = prev;
    GSU(0x58) = 0xD;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 6;
}

/* 0x801127A0, evento 3 (+0x58 = 5): +0x864 = matriz del hueco pc[0], +0x464 = pc[1] (float), +0x468 = pc[1] / 2.5,
 * +0x68 = pc[2]·16; +0x88 = 1 y +0x64 = 0xA, o con agua +0x88 = 3, +0x64 = 0 y +0x468 limitado. Sigue en pc + 3. */
unsigned int* fn_801127A0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner;
    u8* a;

    (void)seq;
    a = ev_chr(b, &owner);
    GSU(0x864) = GADDR(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), PCU(0), -1));
    GSU(0x464) = PCU(1);
    GSF(0x468) = PCF(1) / lbl_8027A4AC.v; /* fdivs */
    GSU(0x68) = PCU(2) << 4;
    if (!ev_water()) {
        GSU(0x88) = 1;
        GSU(0x64) = 0xA;
    } else {
        GSU(0x88) = 3;
        GSU(0x64) = 0;
        GSF(0x468) = fn_800E413C(GSF(0x468), lbl_8027A478.v, lbl_8027A47C.v);
    }
    GSU(0x860) = owner;
    GSU(0x58) = 5;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 3;
}

/* giro de v (x, z) por (−c+0x1B0 + 2) >> 2 como el asm de fn_801128F4: la z girada usa la x ya girada (y redondeada) */
static void ev_rot(gf32* v, u8* c) {
    s32 h = (s32)(0u - CU32(c, 0x1B0) + 2) >> 2;
    f32 z = v[2].v;
    f32 x = PPC_FMADDS(v[0].v, SINT(h, 0x1000), PPC_FMULS(z, SINT(h, 0)));

    v[0].v = x;
    v[2].v = PPC_FMADDS(x, -SINT(h, 0), PPC_FMULS(z, SINT(h, 0x1000)));
}

/* 0x801128F4, evento 2 (+0x58 = 4): +0x864 = matriz del hueco pc[0], +0xAF0/+0xAF4/+0xAF8 = pc[1] (float); +0x88 = 1 y
 * +0x64 = 9, o con agua +0x88 = 3, +0x64 = 1 y las tres limitadas; +0x8C = el +0x88 anterior. Después, con agua (se
 * vuelve a preguntar): con pc[0] = 0, dos temblores fn_80110868 (w = 0 y 3) con vectores al azar girados por el
 * personaje; si no, fn_80110A58 con el hueco pc[0]. Sigue en pc + 2. */
unsigned int* fn_801128F4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner, prev, slot;
    u8* a;
    u8* c;
    f32 s0, s = 0; /* f31: el asm la deja con lo del llamante si el segundo «con agua» no coincide con el primero */
    gf32 v[3];

    (void)seq;
    a = ev_chr(b, &owner);
    prev = GSU(0x88);
    slot = PCU(0);
    GSU(0x864) = GADDR(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), slot, -1));
    s0 = PCF(1);
    GSF(0xAF0) = s0;
    GSF(0xAF4) = s0;
    GSF(0xAF8) = s0;
    if (!ev_water()) {
        GSU(0x88) = 1;
        GSU(0x64) = 9;
    } else {
        GSU(0x88) = 3;
        GSU(0x64) = 1;
        s = fn_800E413C(s0, lbl_8027A478.v, lbl_8027A47C.v);
        GSF(0xAF0) = s;
        GSF(0xAF4) = s;
        GSF(0xAF8) = s;
    }
    GSU(0x860) = owner;
    GSU(0x8C) = prev;
    GSU(0x58) = 4;
    TskSendMsgTOT(0x10, 0x800, 1);
    if (!ev_water()) return pc + 2;
    c = DP(u8, owner);
    if (slot == 0) {
        s = fn_800E413C(s0, lbl_8027A478.v, lbl_8027A47C.v);
        v[1].v = lbl_8027A48C.v;
        v[0].v = PPC_FRSP(lbl_8027A508.v + lbl_8027A510.v * (f64)(s32)HSD_Rand() / lbl_8027A518.v);
        v[2].v = PPC_FRSP(lbl_8027A520.v + lbl_8027A528.v * (f64)(s32)HSD_Rand() / lbl_8027A518.v);
        ev_rot(v, c);
        fn_80110868(c, prev, 0, (void*)v, 0, s); /* vector BE local (T5.38) */
        v[0].v = PPC_FRSP(lbl_8027A508.v * (f64)(s32)HSD_Rand() / lbl_8027A518.v);
        v[2].v = PPC_FRSP((f64)(s32)HSD_Rand() / lbl_8027A518.v);
        ev_rot(v, c);
        fn_80110868(c, prev, 0, (void*)v, 3, s);
    } else {
        fn_80110A58(c, prev, slot, s);
    }
    return pc + 2;
}

/* 0x80112CB4, evento 1 (+0x58 = 3): +0x860 = personaje, +0x460 = pc[3], +0xAE0…+0xAE8 = pc[4..6] (floats), +0x8C = el
 * +0x88 anterior. Sin agua: +0x88 = 1, +0x6C = 6, +0x70 = 1, +0x864 = matriz del hueco pc[0], +0x64 = pc[1]·16,
 * +0x68 = -pc[2]·16. Con agua: +0x88 = 3, +0x64 = 0, +0x68 = -0x8000, +0x6C = 3, +0x70 = 0xA, +0x460 limitado,
 * +0x864 = matriz del hueco 0x11 y +0x8C sin el bit 0. Sigue en pc + 7. */
unsigned int* fn_80112CB4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner;
    u8* a;
    void* m;

    (void)seq;
    a = ev_chr(b, &owner);
    m = DP(void, CU32(a, 0x3C));
    GSU(0x860) = owner;
    GSU(0x460) = PCU(3);
    GSU(0xAE0) = PCU(4);
    GSU(0xAE4) = PCU(5);
    GSU(0xAE8) = PCU(6);
    GSU(0x8C) = GSU(0x88);
    if (!ev_water()) {
        GSU(0x88) = 1;
        GSU(0x6C) = 6;
        GSU(0x70) = 1;
        GSU(0x864) = GADDR(fn_80114B0C(a, m, PCU(0), -1));
        GSU(0x64) = PCU(1) << 4;
        GSU(0x58) = 3;
        GSU(0x68) = 0u - (PCU(2) << 4);
    } else {
        GSU(0x88) = 3;
        GSU(0x64) = 0;
        GSU(0x68) = (u32)-0x8000;
        GSU(0x6C) = 3;
        GSU(0x70) = 0xA;
        GSF(0x460) = fn_800E413C(GSF(0x460), lbl_8027A478.v, lbl_8027A47C.v);
        GSU(0x864) = GADDR(fn_80114B0C(a, m, 0x11, -1));
        GSU(0x8C) = GSU(0x8C) & ~1u;
        GSU(0x58) = 3;
    }
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}

/* RKO (09/10/26 18:48) — T5.56: más manejadores de lbl_80212868 de esta TU, desde el asm (no salían en la frontera de
 * T5.55, pero los scripts que se quedaban parados en el evento 9 pueden llegar a ellos). Los de 14, 15 y 18 no miran
 * si b es NULL (siempre traen personaje). */
extern gf64 lbl_8027A4C8;               /* 0.1 */
extern gf32 lbl_8027A4C0;               /* 1.3f */
extern gs16 lbl_80203404[0x10];         /* huecos al azar del evento 15 */
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);

/* 0x801126C4, evento 4 (+0x58 = 7): +0x88 = 1 y +0x64 = 0xC, o con agua +0x88 = 3 y +0x64 = 0; +0x860 = b (también
 * NULL). Sin operandos: sigue en pc. */
unsigned int* fn_801126C4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    if (!ev_water()) {
        GSU(0x88) = 1;
        GSU(0x64) = 0xC;
    } else {
        GSU(0x88) = 3;
        GSU(0x64) = 0;
    }
    GSU(0x860) = GADDR(b);
    GSU(0x58) = 7;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

/* 0x80112050, evento 8 (+0x58 = 0xC): +0x864 = matriz del hueco pc[0] y +0x860 = personaje. Sigue en pc + 1. */
unsigned int* fn_80112050(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner;
    u8* a;

    (void)seq;
    a = ev_chr(b, &owner);
    GSU(0x864) = GADDR(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), PCU(0), -1));
    GSU(0x860) = owner;
    GSU(0x58) = 0xC;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

/* 0x80111BA0, evento 11 (+0x58 = 0xF): +0x864 = matriz del hueco pc[0], +0xAF0/+0xAF4/+0xAF8 = pc[1] (float),
 * +0x64 = 0xF, +0x860 = personaje y +0xB00/+0xB04/+0xB08 = pc[2..4] · 0.1 (fmul en doble + frsp). Sigue en pc + 5. */
unsigned int* fn_80111BA0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner;
    u8* a;
    f32 s, x, y, z;

    (void)seq;
    a = ev_chr(b, &owner);
    GSU(0x864) = GADDR(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), PCU(0), -1));
    s = PCF(1);
    GSF(0xAF0) = s;
    GSF(0xAF4) = s;
    GSF(0xAF8) = s;
    z = PPC_FRSP(lbl_8027A4C8.v * (f64)PCF(4));
    y = PPC_FRSP(lbl_8027A4C8.v * (f64)PCF(3));
    x = PPC_FRSP(lbl_8027A4C8.v * (f64)PCF(2));
    GSU(0x64) = 0xF;
    GSU(0x860) = owner;
    GSU(0x58) = 0xF;
    GSF(0xB08) = z;
    GSF(0xB00) = x;
    GSF(0xB04) = y;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}

/* 0x80111918, evento 14 (+0x58 = 0x15): +0x860 = b, +0x864 = matriz del hueco pc[0], +0xAF0 = +0xAF8 = 0,
 * +0x460 = 1.3 y +0xAF4 = -b+0x1B0 en grados (el asm mira el bit 0x4 del descriptor, pero las dos ramas hacen lo
 * mismo). Sigue en pc + 1. */
unsigned int* fn_80111918(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    f32 d;

    (void)seq;
    GSU(0x860) = GADDR(b);
    a = DP(u8, CU32(b, 0x114));
    GSU(0x864) = GADDR(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), PCU(0), -1));
    d = PPC_FMULS(lbl_8027A490.v, (f32)(s32)(0u - CU32(b, 0x1B0)));
    GSF(0xAF0) = lbl_8027A48C.v;
    GSF(0xAF8) = lbl_8027A48C.v;
    GSF(0x460) = lbl_8027A4C0.v;
    GSF(0xAF4) = d;
    GSU(0x58) = 0x15;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

/* 0x8011180C, evento 15 (+0x58 = 0x14): +0x864 = matriz del hueco pc[0] (con pc[0] < 0, uno al azar de los 15 de
 * lbl_80203404), +0xAF0/+0xAF4/+0xAF8 = pc[3] (float), +0x64 = pc[1]·16 (con pc[1] < 0, azar 0..0xFFF),
 * +0x68 = -pc[2]·16 (con pc[2] < 0, azar 0..0x7FF), +0x860 = b. Sigue en pc + 4. */
unsigned int* fn_8011180C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u32 slot, x, y;
    f32 s;

    (void)seq;
    slot = PCU(0);
    if ((s32)slot < 0) {
        u32 k = (u32)((s32)((HSD_Rand() & 0xFFFF) * 0xF) / 0x10000);

        slot = (u32)DP(gs16, GADDR(lbl_80203404) + (k << 1))->v; /* lhax: con signo */
    }
    a = DP(u8, CU32(b, 0x114));
    GSU(0x864) = GADDR(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), slot, -1));
    s = PCF(3);
    GSF(0xAF0) = s;
    GSF(0xAF4) = s;
    GSF(0xAF8) = s;
    x = PCU(1);
    if ((s32)x < 0) x = (u32)((s32)((HSD_Rand() << 12) & 0x0FFFF000) / 0x10000); /* rlwinm 12,4,19 */
    y = PCU(2);
    if ((s32)y < 0) y = (u32)((s32)((HSD_Rand() << 11) & 0x07FFF800) / 0x10000); /* rlwinm 11,5,20 */
    GSU(0x64) = x << 4;
    GSU(0x68) = 0u - (y << 4);
    GSU(0x860) = GADDR(b);
    GSU(0x58) = 0x14;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

/* 0x801115C4, evento 18 (+0x58 = 0x12): +0x864 = matriz del hueco pc[0], +0xAF0/+0xAF4/+0xAF8 = pc[1] (float) y
 * +0x860 = b. Sigue en pc + 2. */
unsigned int* fn_801115C4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    f32 s;

    (void)seq;
    a = DP(u8, CU32(b, 0x114));
    GSU(0x864) = GADDR(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), PCU(0), -1));
    s = PCF(1);
    GSF(0xAF0) = s;
    GSF(0xAF4) = s;
    GSF(0xAF8) = s;
    GSU(0x860) = GADDR(b);
    GSU(0x58) = 0x12;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 2;
}

/* 0x801117BC, evento 16 (+0x58 = 0x10): +0x860 = b. Sin operandos: sigue en pc. */
unsigned int* fn_801117BC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    GSU(0x860) = GADDR(b);
    GSU(0x58) = 0x10;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

/* 0x80110DD0, evento 23 (+0x58 = 0x19): +0x60 = pc[0], +0x860 = personaje, +0x864 = matriz del hueco pc[1],
 * +0x64 = pc[2], +0x68 = pc[3], +0x460 = pc[4] (float), +0x6C = pc[5], +0xAE0…+0xAE8 = pc[6..8] (floats) y +0x88 se
 * vuelve a escribir con su valor. Tras el mensaje, con el bit 0x4 de ese +0x88, sonido 0x223 (cola 0x300, 0x7F00).
 * Sigue en pc + 9. */
unsigned int* fn_80110DD0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner, prev;
    u8* a;

    (void)seq;
    a = ev_chr(b, &owner);
    prev = GSU(0x88);
    GSU(0x60) = PCU(0);
    GSU(0x860) = owner;
    GSU(0x864) = GADDR(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), PCU(1), -1));
    GSU(0x64) = PCU(2);
    GSU(0x68) = PCU(3);
    GSU(0x460) = PCU(4);
    GSU(0x6C) = PCU(5);
    GSU(0xAE0) = PCU(6);
    GSU(0xAE4) = PCU(7);
    GSU(0xAE8) = PCU(8);
    GSU(0x88) = prev;
    GSU(0x58) = 0x19;
    TskSendMsgTOT(0x10, 0x800, 1);
    if (prev & 4) sound_queue_add(0x300, 0x223, 0x7F00, 0, 0);
    return pc + 9;
}

/* RKO (10/10/26 13:52) — T5.59: fn_8011048C, desde el asm: manejador 25 de lbl_80212868, evento +0x58 = 0x1B (como el 9,
 * fn_80111E94, con un operando más). Seguía en stub y el hilo repetía el 0x2A/00 en cada frame. +0x64 = pc[1], +0x864 =
 * matriz del hueco pc[2] (en crudo), +0x74 = pc[3]·16 (con pc[3] < 0, azar 0..0xFFF), +0x68 = pc[4], +0x460 = pc[5]
 * (float, como bits), +0x70 = pc[6] (1 si ≤ 0), +0x78 = pc[7]; modo +0x88 = 1 y +0x6C = pc[0], o con agua +0x88 = 3,
 * +0x6C = 1, +0x460 limitado a [0.8, 1.1] y +0x70 = 1; +0x860 = personaje. Sigue en pc + 8 (addi r3, r30, 0x20). El
 * modelo (+0x3C del descriptor) se lee antes de escribir +0x64, como el asm. */
unsigned int* fn_8011048C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner, n;
    u8* a;
    void* m;

    (void)seq;
    a = ev_chr(b, &owner);
    m = DP(void, CU32(a, 0x3C));
    GSU(0x64) = PCU(1);
    GSU(0x864) = GA_RAW(fn_80114B0C(a, m, PCU(2), -1));
    if ((s32)PCU(3) < 0) {
        GSU(0x74) = (u32)((s32)((HSD_Rand() << 12) & 0x0FFFF000) / 0x10000); /* rlwinm 12,4,19 + srawi/addze */
    } else {
        GSU(0x74) = PCU(3) << 4;
    }
    GSU(0x68) = PCU(4);
    GSU(0x460) = PCU(5);
    n = 1;
    if ((s32)PCU(6) > 0) n = PCU(6);
    GSU(0x70) = n;
    GSU(0x78) = PCU(7);
    if (!ev_water()) {
        GSU(0x88) = 1;
        GSU(0x6C) = PCU(0);
    } else {
        GSU(0x88) = 3;
        GSU(0x6C) = 1;
        GSF(0x460) = fn_800E413C(GSF(0x460), lbl_8027A478.v, lbl_8027A47C.v);
        GSU(0x70) = 1;
    }
    GSU(0x860) = owner;
    GSU(0x58) = 0x1B;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 8;
}

/* RKO (12/10/26 14:28) — T5.61: fn_80111648, desde el asm: manejador 17 de lbl_80212868 (evento +0x58 = 0x11). Como
 * stub devolvía NULL y el hilo repetía el 0x2A/00 en cada frame (3025 llamadas en la ejecución larga de T5.60).
 * +0xAE0… = traslación de la matriz del hueco pc[0] del personaje (+0xC/+0x1C/+0x2C; con el bit 0 del modo +0x88,
 * +0xAE4 = altura del suelo), +0xAF0/+0xAF4/+0xAF8 = pc[1] (float, como bits), y a +0xAE0… se le suma
 * (pc[4], pc[5], pc[6]) con x/z girados por (pc[2]·16 − dueño+0x1B0 + 2) >> 2 (fmuls + fmadds como el asm); +0x860 =
 * dueño. pc[3] no se lee. Sigue en pc + 7 (addi r3, r30, 0x1c). */
f32 fn_80062090(void);
unsigned int* fn_80111648(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner, mode, s;
    u8* a;
    u8* j;
    f32 x, y, z, sn, cs, dx, dz;
    s32 h;

    (void)seq;
    a = ev_chr(b, &owner);
    mode = GSU(0x88);
    j = (u8*)fn_80114B0C(a, DP(void, CU32(a, 0x3C)), PCU(0), -1);
    GSU(0xAE0) = CU32(j, 0xC);
    GSU(0xAE4) = CU32(j, 0x1C);
    GSU(0xAE8) = CU32(j, 0x2C);
    if (mode & 1) GSF(0xAE4) = fn_80062090();
    s = PCU(1);
    GSU(0xAF0) = s;
    GSU(0xAF4) = s;
    GSU(0xAF8) = s;
    x = GSF(0xAE0);
    y = GSF(0xAE4);
    z = GSF(0xAE8);
    h = (s32)((PCU(2) << 4) - DP(gu32, owner + 0x1B0)->v + 2u) >> 2;
    sn = SINT(h, 0);
    cs = SINT(h, 0x1000);
    dx = PPC_FMADDS(PCF(4), cs, PPC_FMULS(PCF(6), sn));
    dz = PPC_FMADDS(PCF(4), -sn, PPC_FMULS(PCF(6), cs));
    GSF(0xAE0) = PPC_FADDS(x, dx);
    y = PPC_FADDS(y, PCF(5));
    GSF(0xAE8) = PPC_FADDS(z, dz);
    GSU(0x860) = owner;
    GSF(0xAE4) = y;
    GSU(0x58) = 0x11;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}

/* RKO (12/10/26 17:13) — T5.62: fn_80110BD0, desde el asm: temblores del suelo en los 6 huecos de la tabla
 * lbl_80203560 (pares {hueco (float, fctiwz), escala}, que el asm copia antes a la pila) del personaje c (a = su
 * descriptor, m = su modelo). GameState +0x860 = c; por cada hueco cuya matriz (fn_80114B0C) tenga la traslación y ≤ 3.5
 * (fcmpo + cror: NaN no entra): +0xAE0… = (x, suelo, z), +0xAF0 = +0xAF8 = 0, +0x460 = s·escala, +0xAF4 = el ángulo en
 * grados de -c+0x1B0 + fctiwz(182.04 · azar(0..0xB3)), +0x58 = 0x1A, +0x60 = azar(0..1) y mensaje 0x800. La llama
 * fn_8011234C en el escenario 0x17 con agua. */
extern gu32 lbl_80203560[12];           /* .rodata: 6 × {hueco (f32), escala (f32)} */
void fn_80110BD0(void* cp, void* ap, void* mp, f32 s) {
    u8* c = (u8*)cp;
    gu32 tab[12];
    s32 i;

    for (i = 0; i < 12; i++) tab[i].v = lbl_80203560[i].v;
    GSU(0x860) = GADDR(c);
    for (i = 0; i < 6; i++) {
        u8* j = (u8*)fn_80114B0C(ap, mp, PPC_FCTIWZ(((gf32*)&tab[2 * i])->v), -1);
        f32 p1 = ((gf32*)(j + 0x1C))->v;
        u32 x0 = CU32(j, 0xC);
        u32 z0 = CU32(j, 0x2C);
        u32 r, q, ang;
        f32 y;

        if (!((f64)p1 <= lbl_8027A480.v)) continue;
        y = fn_80062090();
        GSU(0xAE0) = x0; /* lfs/stfs: copia de los bits */
        GSF(0xAE4) = PPC_FRSP(y);
        GSU(0xAE8) = z0;
        r = HSD_Rand();
        q = (u32)((s32)((r & 0xFFFF) * 0xB4) / 0x10000);
        ang = 0u - CU32(c, 0x1B0);
        GSF(0xAF0) = lbl_8027A48C.v;
        GSF(0xAF8) = lbl_8027A48C.v;
        GSF(0x460) = PPC_FMULS(s, ((gf32*)&tab[2 * i + 1])->v);
        ang += (u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A488.v, (f32)(s32)q));
        GSF(0xAF4) = PPC_FMULS(lbl_8027A490.v, (f32)(s32)ang);
        r = HSD_Rand();
        GSU(0x58) = 0x1A;
        GSU(0x60) = (u32)((s32)((r << 1) & 0x1FFFE) / 0x10000); /* rlwinm 1,15,30 + srawi/addze */
        TskSendMsgTOT(0x10, 0x800, 1);
    }
}

/* RKO (12/10/26 17:13) — T5.62: fn_8011234C, desde el asm: manejador de lbl_80212868 (0x2A/00), evento +0x58 = 0xA.
 * Como stub devolvía NULL y el hilo repetía el 0x2A/00 en cada frame (3816 llamadas en la ejecución larga de T5.61).
 * Siempre con b (el asm no mira b = NULL): +0x864 = matriz del hueco pc[0] (en crudo); intensidad s = pc[1] (float) o,
 * si s ≤ 0 (NaN no entra), 0.1·b+0x288 limitado a [2.2, 2.8] (fcmpo con dobles: < 2.2 → 2.2; > 2.8 → 2.8);
 * +0xAF0/+0xAF4/+0xAF8 = s. Sin agua: +0x88 = 1 y +0x64 = 0xD; con agua: +0x88 = 3, +0x64 = 2 y s limitado a
 * [0.8, 1.1] (fn_800E413C). +0x860 = b, +0x58 = 0xA y mensaje 0x800; después, con agua (se vuelve a preguntar), los
 * temblores de fn_80110BD0. Sigue en pc + 2 (addi r3, r31, 0x8). */
extern gf32 lbl_8027A4D0;               /* 0.1f */
extern gf64 lbl_8027A4D8;               /* 2.2 */
extern gf32 lbl_8027A4E0;               /* 2.2f */
extern gf64 lbl_8027A4E8;               /* 2.8 */
extern gf32 lbl_8027A4F0;               /* 2.8f */
unsigned int* fn_8011234C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    f32 s;

    (void)seq;
    a = DP(u8, CU32(b, 0x114));
    GSU(0x864) = GA_RAW(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), PCU(0), -1));
    s = PCF(1);
    if (s <= lbl_8027A48C.v) {
        s = PPC_FMULS(lbl_8027A4D0.v, (f32)((gs32*)((u8*)b + 0x288))->v);
        if ((f64)s < lbl_8027A4D8.v) {
            s = lbl_8027A4E0.v;
        } else if ((f64)s > lbl_8027A4E8.v) {
            s = lbl_8027A4F0.v;
        }
    }
    GSF(0xAF0) = s;
    GSF(0xAF4) = s;
    GSF(0xAF8) = s;
    if (!ev_water()) {
        GSU(0x88) = 1;
        GSU(0x64) = 0xD;
    } else {
        GSU(0x88) = 3;
        GSU(0x64) = 2;
        s = fn_800E413C(s, lbl_8027A478.v, lbl_8027A47C.v);
        GSF(0xAF0) = s;
        GSF(0xAF4) = s;
        GSF(0xAF8) = s;
    }
    GSU(0x860) = GADDR(b);
    GSU(0x58) = 0xA;
    TskSendMsgTOT(0x10, 0x800, 1);
    if (ev_water()) {
        a = DP(u8, CU32(b, 0x114));
        fn_80110BD0(b, a, DP(void, CU32(a, 0x3C)), s);
    }
    return pc + 2;
}
#undef GSU
#undef GSF
#undef PCU
#undef PCF
#undef SINT

/* RKO (10/10/26 16:45) — T5.60: manejadores por tipo de proyectil fn_8010B758 (tipo 1) y fn_8010B048 (tipo 2) de
 * lbl_80213490 (los llama fn_8010742C de code_80103550.c en cada frame) y sus ayudantes fn_8010BF54, fn_8010C084,
 * fn_8010C448 y fn_8010C47C, desde el asm. Gemelos de fn_80109DA8 (eft_proj.c): máquina de estados [p+0xB8] con el
 * bloque w = p+0xC4 (+0x4 dueño, +0x14 modelo, +0x1C/+0x1E hueco, +0x24/+0x28 ángulos de salida, +0x2C/+0x30
 * ángulos, +0x34, +0x38 rapidez, +0x3C posición, +0x54 velocidad, +0x60/+0x64 giro por frame, +0x6C desplazamiento,
 * +0x84-+0x90 caída). Estados: 0 = colocar en el hueco del dueño (o de su compañero +0x954/+0x40 con 0x200 en +0x9C),
 * orientar el modelo y lanzar; 0xA = avanzar; 0x28 = rebote al azar (con 0x1000 en +0x10, partículas y sonido) → 0x29
 * = caer girando; 0x3C = fundido; 0xEF = espera; 0xF0/0xF1 = fin (-1, devuelve 1; 0xF0 pasa por 0xF1 en el mismo
 * frame). Los int → float del asm (xoris + 0x4330…) son exactos en doble y frsp redondea: (f32)(s32). */
extern gf32 lbl_8027A354;                /* 0.25 */
extern gf32 lbl_8027A364;                /* 1.0 */
extern gf32 lbl_8027A368;                /* 0.52357 */
extern gf32 lbl_8027A36C;                /* 2π / 0x10000 */
extern gf32 lbl_8027A370;                /* 0.5 */
extern gf32 lbl_8027A374;                /* 7.0 */
extern gf32 lbl_8027A378;                /* π / 2 */
extern gf32 lbl_8027A37C;                /* 65536.0 */
extern gf32 lbl_8027A380;                /* 0x10000 / 360 */
extern gf32 lbl_8027A384;                /* 5.0 */
extern gf32 lbl_8027A388;                /* -0.05 */
extern gf32 lbl_8027A38C;                /* 2.0 */
extern gf32 lbl_8027A3A8;                /* 1/30 */
extern gf64 lbl_8027A3B0;                /* 49.000001 (doble) */
extern u8 lbl_802233A8[];                /* +0x4: flags de opciones (8 = partículas de los rebotes) */
void PSMTXIdentity(f32* m);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
s32 fn_80107314(u8* p);                                  /* code_80103550.c */
s32 fn_801080FC(s32 i, f32 f, s32 k);                    /* eft_proj.c */
void* psCreateGeneratorID(s32 kind, s32 bank, s32 id);
void* psAddGeneratorAppSRT(void* gen, s32 flag);
s32 fn_800A02A8(void* m, void* slot, f32 x);             /* code_8009a044.c */
s32 fn_800A0198(void* m, void* slot, f32 x);             /* code_8009a044.c */
void fn_8010BF54(void* p, s32 slot);
void fn_8010C084(void* w);
void fn_8010C448(void* w);
void fn_8010C47C(void* w, f32 x, s32 both);

#define PJ_U32(a) (DP(gu32, (a))->v)
#define PJ_S32(a) (DP(gs32, (a))->v)
#define PJ_S16(a) (DP(gs16, (a))->v)
#define PJ_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla (0x4000 por vuelta): índice (a + 2) >> 2 con signo, rlwinm 2,16,29 */
#define PJ_SIN(t, a) PJ_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define PJ_COS(t, a) PJ_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))

/* fadds de Gekko con dos NaN: el de frA (a) */
static inline f32 pj_fadds(f32 a, f32 b) { return isnan(a) ? a + a : a + b; }

/* azar del asm: ((HSD_Rand() << 14) & 0x3FFFC000) / 0x10000 - 0x2000 (rlwinm 14,2,17 + srawi/addze) */
static s32 pj_rand_ang(void) { return (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000; }

/* x += vx, y += vy, z += vz (w+0x3C += w+0x54…) */
void fn_8010C448(void* w) {
    u32 a = GADDR(w);

    PJ_F32(a + 0x3C) = pj_fadds(PJ_F32(a + 0x3C), PJ_F32(a + 0x54));
    PJ_F32(a + 0x40) = pj_fadds(PJ_F32(a + 0x40), PJ_F32(a + 0x58));
    PJ_F32(a + 0x44) = pj_fadds(PJ_F32(a + 0x44), PJ_F32(a + 0x5C));
}

/* caída: t (+0x88) += 1/30; y = +0x90·t - 49·t² (fnmsub en doble y frsp); vy (+0x58) = y - y anterior (+0x8C); al
 * bajar (vy < 0; fcmpo + bge: NaN no) +0x84 += 1; y avanza (fn_8010C448) */
void fn_8010C084(void* w) {
    u32 a = GADDR(w);
    f32 t, y, prev;
    f64 d;

    PJ_F32(a + 0x88) = pj_fadds(PJ_F32(a + 0x88), lbl_8027A3A8.v);
    t = PJ_F32(a + 0x88);
    prev = PJ_F32(a + 0x8C);
    d = PPC_FMSUB(lbl_8027A3B0.v * (f64)t, t, PPC_FMULS(PJ_F32(a + 0x90), t));
    d = isnan(d) ? d : -d;   /* fnmsub: el NaN no cambia de signo */
    y = PPC_FRSP(d);
    PJ_F32(a + 0x8C) = y;
    PJ_F32(a + 0x58) = y - prev;
    if (PJ_F32(a + 0x58) < lbl_8027A2F0.v) PJ_F32(a + 0x84) = pj_fadds(PJ_F32(a + 0x84), lbl_8027A364.v);
    fn_8010C448(w);
}

/* fundido del modelo w+0x14: fn_800A02A8 con su hueco 3 (+0x21C) y, con both, fn_800A0198 con el 2 (+0x168), los dos
 * con x (f1 sigue intacto al llamarlos) */
void fn_8010C47C(void* w, f32 x, s32 both) {
    u32 m = PJ_U32(GADDR(w) + 0x14);

    fn_800A02A8(DP(void, m), DP(void, PJ_U32(m + 0x3C) + 0x21C), x);
    if (both != 0) fn_800A0198(DP(void, m), DP(void, PJ_U32(m + 0x3C) + 0x168), x);
}

/* partículas del rebote (con 8 en lbl_802233A8+0x4): generador 4 del banco 0 del dueño (+0xC8, enlace +0x978), escala
 * +0x8 = (f32)p+0x20, AppSRT con giro (0, (p+0xF0 + 0x4000)·k, (p+0xF4 - 0x4000)·k) y posición la del JObj del hueco
 * slot del modelo p+0xD8. Los +0xF0/+0xF4 se leen antes de escribir el AppSRT, como el asm. */
void fn_8010BF54(void* pv, s32 slot) {
    u32 p = GADDR(pv);
    u32 g, a, j, f0, f4;
    f32 rx, ry;

    if (!(((gu32*)(lbl_802233A8 + 4))->v & 8)) return;
    g = GADDR(psCreateGeneratorID(PJ_S32(PJ_U32(p + 0xC8) + 0x978), 0, 4));
    if (g == 0) return;
    PJ_F32(g + 0x8) = (f32)PJ_S32(p + 0x20);
    a = GADDR(psAddGeneratorAppSRT(DP(void, g), 1));
    f0 = PJ_U32(p + 0xF0) + 0x4000;
    f4 = PJ_U32(p + 0xF4) - 0x4000;
    rx = PPC_FMULS(lbl_8027A36C.v, (f32)(s32)f0);
    PJ_F32(a + 0x14) = lbl_8027A2F0.v;
    PJ_F32(a + 0x18) = rx;
    ry = PPC_FMULS(lbl_8027A36C.v, (f32)(s32)f4);
    PJ_F32(a + 0x1C) = ry;
    j = PJ_U32(PJ_U32(PJ_U32(p + 0xD8) + 0x3C) + (u32)slot * 0xB4 + 0xA8);
    PJ_F32(a + 0x8) = PJ_F32(j + 0x50);
    PJ_F32(a + 0xC) = PJ_F32(j + 0x60);
    PJ_F32(a + 0x10) = PJ_F32(j + 0x70);
}

/* estado 0, común a los dos manejadores: matriz del hueco (+0x1C/+0x1E) del dueño o de su compañero, orientación del
 * modelo (giro x de 0x4000 - w+0x28 y giro y del ángulo: w+0x24 con 0x400 en +0x9C o relativo al dueño), posición =
 * traslación de esa matriz + desplazamiento w+0x6C girado por el ángulo relativo (en fn_8010B048, por el de la
 * orientación, que además lleva la traslación), velocidad, ángulos, fundido y el hueco 0 del objeto de golpe (+0x58)
 * a la matriz del hueco. */
static void pj_launch(u32 p, s32 trans) {
    u32 w = p + 0xC4;
    u32 o = PJ_U32(w + 0x4), mdl = PJ_U32(w + 0x14), alt, src, q, j, tb;
    gf32 m44[12], m14[12];
    s32 ang, rel;
    f32 sn, cs, x, y, z;

    alt = PJ_U32(o + 0x954);
    if (alt == 0) alt = PJ_U32(o + 0x40);
    src = (PJ_U32(p + 0x9C) & 0x200) ? alt : o;
    q = PJ_U32(src + 0x114);
    j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
    PSMTXIdentity((f32*)m44);
    if (PJ_U32(p + 0x9C) & 0x400)
        ang = PJ_S32(w + 0x24);
    else
        ang = (s32)(PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
    {
        u32 e = 0x4000u - PJ_U32(w + 0x28);

        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)m14, 0x58, PJ_SIN(tb, e), PJ_COS(tb, e));
    }
    PSMTXConcat((f32*)m14, (f32*)m44, (f32*)m44);
    tb = lbl_8027703C.v;
    PSMTXRotTrig((f32*)m14, 0x59, PJ_SIN(tb, ang), PJ_COS(tb, ang));
    PSMTXConcat((f32*)m14, (f32*)m44, (f32*)m44);
    rel = trans ? ang : (s32)(PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
    tb = lbl_8027703C.v;
    sn = PJ_SIN(tb, rel);
    cs = PJ_COS(tb, rel);
    x = pj_fadds(PJ_F32(j + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
    y = pj_fadds(PJ_F32(j + 0x1C), PJ_F32(w + 0x70));
    z = pj_fadds(PJ_F32(j + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
    PJ_F32(w + 0x3C) = x;
    PJ_F32(w + 0x40) = y;
    PJ_F32(w + 0x44) = z;
    if (trans) {
        PSMTXTrans((f32*)m14, x, y, z);
        PSMTXConcat((f32*)m14, (f32*)m44, (f32*)m44);
    }
    PSMTXCopy((f32*)m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
    {
        u32 e = PJ_U32(w + 0x28);

        rel = (s32)(PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, rel)), PJ_SIN(tb, e));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, e));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, rel)), PJ_SIN(tb, e));
    }
    PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0);
    PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
    PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
    PJ_U32(p + 0x34) = 0;
    PJ_U32(p + 0x38) = 0;
    fn_8010C47C(DP(void, w), lbl_8027A364.v, 1);
    {
        u32 s = PJ_U32(PJ_U32(p + 0x58) + 0x3C);
        f32 z0 = lbl_8027A2F0.v;

        PJ_F32(s + 0x20) = z0;
        PJ_F32(s + 0x24) = z0;
        PJ_F32(s + 0x28) = z0;
        PJ_F32(s + 0x30) = PJ_F32(s + 0x20);
        PJ_F32(s + 0x34) = PJ_F32(s + 0x24);
        PJ_F32(s + 0x38) = PJ_F32(s + 0x28);
        PSMTXMultVec(DP(f32, j), DP(void, s + 0x30), DP(void, s + 0x30));
    }
}

/* estado 0x28, común: rebote al azar. pj_bounce_speed: con 0x1000 en p+0x10, partículas (fn_8010BF54 con el hueco
 * slot) y sonido, y la rapidez entera; si no, la mitad; reinicia la caída (+0x84…+0x90) y devuelve la rapidez. En el
 * llamador: giro del modelo con d al azar y w+0x2C += d; pj_bounce_vel: velocidad horizontal hacia atrás escalada por
 * 0.25 + azar/0x40000; pj_spin: giro por frame -(base + azar(0..19)) grados (fctiwz). */
static f32 pj_bounce_speed(u32 p, s32 slot) {
    u32 w = p + 0xC4;
    f32 sp;

    if (PJ_U32(p + 0x10) & 0x1000) {
        fn_8010BF54(DP(void, p), slot);
        sound_queue_add(0x300, 0x20E, 0x7F00, 0, 0);
        sp = PJ_F32(w + 0x38);
    } else {
        sp = PPC_FMULS(lbl_8027A370.v, PJ_F32(w + 0x38));
    }
    PJ_F32(w + 0x84) = lbl_8027A2F0.v;
    PJ_F32(w + 0x88) = lbl_8027A2F0.v;
    PJ_F32(w + 0x8C) = lbl_8027A2F0.v;
    PJ_F32(w + 0x90) = PPC_FMULS(lbl_8027A374.v, sp);
    return sp;
}

static void pj_bounce_vel(u32 p, f32 sp) {
    u32 w = p + 0xC4, tb;
    s32 a;
    f32 k, f;

    PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
    k = PPC_FMULS(lbl_8027A354.v, (f32)(s32)HSD_Rand());
    a = PJ_S32(w + 0x2C);
    tb = lbl_8027703C.v;
    PJ_F32(w + 0x54) = PPC_FMULS(sp, PJ_SIN(tb, a));
    f = k / lbl_8027A37C.v;
    tb = lbl_8027703C.v;
    PJ_F32(w + 0x5C) = PPC_FMULS(sp, PJ_COS(tb, a));
    f = pj_fadds(lbl_8027A354.v, f);
    PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
    PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
    PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
    PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
}

/* giro por frame: -(base + azar(0..19)) grados → fctiwz(·0x10000/360) · 2π/0x10000 */
static f32 pj_spin(s32 base) {
    s32 n = (s32)(((HSD_Rand() & 0xFFFFu) * 0x14u) >> 16);
    s32 deg = -(n + base);

    return PPC_FMULS(lbl_8027A36C.v, (f32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A380.v, (f32)deg)));
}

/* tipo 2 (lbl_80213490[2]) */
s32 fn_8010B048(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 mdl = PJ_U32(w + 0x14);

        pj_launch(p, 1);
        PJ_F32(w + 0x64) = lbl_8027A368.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = lbl_8027A2F0.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = lbl_8027A2F0.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = PPC_FMULS(lbl_8027A36C.v, (f32)pj_rand_ang());
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        break;
    }
    case 0xA: {
        u32 s = PJ_U32(PJ_U32(w + 0x14) + 0x3C);

        PJ_F32(s + 0x254) = pj_fadds(PJ_F32(s + 0x254), PJ_F32(w + 0x64));
        PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0x21C) |= 4;
        fn_8010C448(DP(void, w));
        break;
    }
    case 0x28: {
        u32 mdl = PJ_U32(w + 0x14);
        f32 sp = pj_bounce_speed(p, 0);
        s32 d = pj_rand_ang();

        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027A36C.v, (f32)d);
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027A378.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        pj_bounce_vel(p, sp);
        PJ_F32(w + 0x64) = pj_spin(0x28);
        PJ_S32(p + 0xB8) = 0x29;
    }
    /* fall through */
    case 0x29: {
        u32 mdl = PJ_U32(w + 0x14);
        u32 s;

        fn_8010C084(DP(void, w));
        s = PJ_U32(mdl + 0x3C);
        PJ_F32(s + 0x254) = pj_fadds(PJ_F32(s + 0x254), PJ_F32(w + 0x64));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        fn_80107314(DP(u8, p));
        fn_801080FC(4, lbl_8027A2F0.v, 1);
        if (PJ_F32(w + 0x34) >= lbl_8027A384.v) {   /* fcmpo + cror gt|eq: NaN no */
            fn_801080FC(5, lbl_8027A2F0.v, 1);
            fn_801080FC(6, lbl_8027A2F0.v, 1);
            fn_801080FC(7, lbl_8027A2F0.v, 1);
        }
        fn_801080FC(0, lbl_8027A364.v, 2);
        break;
    }
    case 0x3C:
        fn_8010C47C(DP(void, w), lbl_8027A388.v, 1);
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

/* tipo 1 (lbl_80213490[1]): como fn_8010B048, pero el desplazamiento va siempre por el ángulo relativo y la matriz no
 * lleva la traslación; giro del modelo en el hueco 0 +0x1A4 y +0x250 (w+0x60); rebote con d = azar·0x2AAA/0x10000 -
 * 0x1555 y giro base 30; la caída solo prueba los huecos 4 y 0 (con 2.0) */
s32 fn_8010B758(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 mdl = PJ_U32(w + 0x14);
        f32 z0;

        pj_launch(p, 0);
        z0 = lbl_8027A2F0.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = z0;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = PPC_FMULS(lbl_8027A36C.v, (f32)pj_rand_ang());
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x250) = z0;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        break;
    }
    case 0xA:
        fn_8010C448(DP(void, w));
        break;
    case 0x28: {
        u32 mdl = PJ_U32(w + 0x14);
        f32 sp = pj_bounce_speed(p, 4);
        s32 d = (s32)(((HSD_Rand() & 0xFFFFu) * 0x2AAAu) >> 16) - 0x1555;

        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027A36C.v, (f32)d);
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027A2F0.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        pj_bounce_vel(p, sp);
        PJ_F32(w + 0x60) = pj_spin(0x1E);
        PJ_S32(p + 0xB8) = 0x29;
    }
    /* fall through */
    case 0x29: {
        u32 mdl = PJ_U32(w + 0x14);
        u32 s;

        fn_8010C084(DP(void, w));
        s = PJ_U32(mdl + 0x3C);
        PJ_F32(s + 0x250) = pj_fadds(PJ_F32(s + 0x250), PJ_F32(w + 0x60));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        fn_80107314(DP(u8, p));
        fn_801080FC(4, lbl_8027A2F0.v, 1);
        fn_801080FC(0, lbl_8027A38C.v, 2);
        break;
    }
    case 0x3C:
        fn_8010C47C(DP(void, w), lbl_8027A388.v, 1);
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
#undef PJ_U32
#undef PJ_S32
#undef PJ_S16
#undef PJ_F32
#undef PJ_SIN
#undef PJ_COS

/* RKO (10/10/26 17:08) — T5.60: fn_8011376C desde el asm: chispa de golpe confirmado de a sobre b en v (la llaman
 * apply_projectile_flags con k = 1, y damage_stuff y guard_break_check de battle.c con k = 0: li r3, 0 en 0x8003C28C,
 * 0x8003C2B8, 0x8003C2DC y 0x8003F084; RKO (10/10/26 18:00), revisión). Salvo con 0x40 en a+0x130 y 0x10 en b+0x134:
 * mensaje 0x800 al gestor de efectos por GameState (lbl_8022342C): +0x860 = a, +0xAE0 = v, +0xAF0/+0xAF4/+0xAF8 = giro
 * (ángulos e+0x8000 y f con k = 1; 0x8000 - (a+0x1B0 + e) y f con k = 0), +0x460 = d/25 limitado a [0.5, 1.0]
 * (fcmpo: NaN pasa sin tocar), +0x60 = color según la vida de b (+0x294 frente a +0x298/4 y /2), +0x88 = 0, +0x54 = 0
 * y +0x58 = 2. Con b en el aire (0x80000000 en +0x128): +0x870 = 10 en los dos (salvo 0x08000000 en +0x138), vibración
 * (fn_8001E990), temblor de pantalla (fn_800878EC, fn_80087A28, fn_80087A3C), sonido y fn_801130D0. Con k fuera de
 * 0-1 el asm usa r26/r27 sin inicializar (basura del llamador); aquí, 0. La matriz identidad de sp+0x8 no se usa. */
extern gf32 lbl_8027A534;                /* 25.0 */
extern gf32 lbl_8027A4A4;                /* 0.5 */
extern gf32 lbl_8027A4B4;                /* 1.0 */
extern gf64 lbl_8027A558;                /* 2.0 (doble) */
extern gf32 lbl_8027A570;                /* 1.05 */
extern gf32 lbl_8027A574;                /* 125.0 */
extern gf32 lbl_8027A578;                /* 255.0 */
void fn_8001E990(s32 x, s32 y);                                   /* camera.c (stub) */
void fn_800878EC(u32 k, f32 a, f32 b, f32 n);                     /* gfx2d2.c */
void fn_80087A28(s16 n);                                          /* gfx2d2.c */
void fn_80087A3C(s16 w, u16 f);                                   /* gfx2d2.c */
void fn_801130D0(void* c, void* v, s32 n, f32 a, f32 b);          /* más abajo (T5.60) */
void fn_8011376C(s32 k, void* a, void* b, void* v, s32 d, s32 e, s32 f);

#define HS_U32(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define HS_F32(o) (((gf32*)(lbl_8022342C + (o)))->v)
#define HC_S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)

void fn_8011376C(s32 k, void* a, void* b, void* v, s32 d, s32 e, s32 f) {
    u8* pa = (u8*)a;
    u8* pb = (u8*)b;
    gf32* pv = (gf32*)v;
    gf32 m[12];   /* sp+0x8 */
    s32 ry = 0, rz = 0;   /* r26/r27 */
    f32 s, x0, x1, x2;

    if ((CU32(pa, 0x130) & 0x40) && (CU32(pb, 0x134) & 0x10)) return;
    PSMTXIdentity((f32*)m);
    HS_U32(0x860) = GADDR(pa);
    x2 = pv[2].v;
    x1 = pv[1].v;
    x0 = pv[0].v;
    HS_F32(0xAE0) = x0;
    HS_F32(0xAE4) = x1;
    HS_F32(0xAE8) = x2;
    if (k == 1) {
        rz = (s32)((u32)e + 0x8000u);
        ry = f;
    } else if (k == 0) {
        ry = f;
        rz = (s32)(0x8000u - (CU32(pa, 0x1B0) + (u32)e));
    }
    s = (f32)d / lbl_8027A534.v;
    HS_F32(0xAF8) = lbl_8027A48C.v;
    HS_F32(0xAF0) = PPC_FMULS(lbl_8027A490.v, (f32)ry);
    HS_F32(0xAF4) = PPC_FMULS(lbl_8027A490.v, (f32)rz);
    if (s < lbl_8027A4A4.v)
        s = lbl_8027A4A4.v;
    else if (s > lbl_8027A4B4.v)
        s = lbl_8027A4B4.v;
    HS_F32(0x460) = s;
    {
        s32 mx = HC_S32(pb, 0x298), hp = HC_S32(pb, 0x294);

        if (mx / 4 > hp)
            HS_U32(0x60) = 0xFF4040FFu;
        else if (mx / 2 > hp)
            HS_U32(0x60) = 0xDC962DFFu;
        else
            HS_U32(0x60) = 0x8080FFFFu;
    }
    HS_U32(0x88) = 0;
    HS_U32(0x54) = 0;
    HS_U32(0x58) = 2;
    TskSendMsgTOT(0x10, 0x800, 1);
    if (!(CU32(pb, 0x128) & 0x80000000)) return;
    if (!(CU32(pb, 0x138) & 0x08000000)) HC_S32(pb, 0x870) = 0xA;
    if (!(CU32(pa, 0x138) & 0x08000000)) HC_S32(pa, 0x870) = 0xA;
    fn_8001E990(PPC_FCTIWZ(lbl_8027A558.v * (f64)HC_S32(pb, 0x858)), -1);
    fn_800878EC(2, lbl_8027A48C.v, lbl_8027A48C.v, lbl_8027A48C.v);
    fn_800878EC(3, lbl_8027A570.v, lbl_8027A570.v, lbl_8027A48C.v);
    fn_800878EC(0, lbl_8027A574.v, lbl_8027A574.v, lbl_8027A48C.v);
    fn_800878EC(1, lbl_8027A578.v, lbl_8027A578.v, lbl_8027A48C.v);
    fn_80087A28(0x14);
    fn_80087A3C(0, 0x38);
    sound_queue_add(0x300, 0x20D, 0x7F00, 0, 0);
    fn_801130D0(pa, v, 0x14, lbl_8027A48C.v, lbl_8027A48C.v);
}
#undef HS_U32
#undef HS_F32
#undef HC_S32

/* RKO (10/10/26 17:08) — T5.60: fn_801130D0 desde el asm: destello de golpe en v (lo llaman fn_8011376C y damage_stuff).
 * Salvo con 0x40 en c+0x130: matriz de traslación a v en GameState +0x960 (+0x864 = su dirección), escala +0xAF0… = a
 * o, con a ≤ 0 (fcmpo + cror lt|eq: NaN no), |cámara - v|/70 (mínimo 0.75); +0xB00… = esa misma escala o, con b ≤ 0,
 * 20/|cámara - v| (mínimo 0.25; b no se usa más); +0x64 = n, +0x68 = 0, +0xB10… = 0, +0x860 = c, +0x54 = 0,
 * +0x58 = 9 y mensaje 0x800. Cámara: +0xE4/+0xE8/+0xEC del +0x40 de lbl_802261D8.sceneWork. */
extern gf32 lbl_8027A4F4;                /* 70.0 */
extern gf32 lbl_8027A4F8;                /* 0.75 */
extern gf32 lbl_8027A4FC;                /* 20.0 */
extern gf32 lbl_8027A500;                /* 0.25 */
extern u8 lbl_802261D8[];                /* GameCfg: +0x221C sceneWork */
f32 PSVECMag(const void* v);

#define HS_U32(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define HS_F32(o) (((gf32*)(lbl_8022342C + (o)))->v)

void fn_801130D0(void* c, void* v, s32 n, f32 a, f32 b) {
    gf32* pv = (gf32*)v;
    gf32 m50[12], m20[12], d[3];
    u32 cam;
    f32 mag, s = a;

    if (((gu32*)((u8*)c + 0x130))->v & 0x40) return;
    PSMTXIdentity((f32*)m50);
    PSMTXTrans((f32*)m20, pv[0].v, pv[1].v, pv[2].v);
    PSMTXConcat((f32*)m20, (f32*)m50, (f32*)m50);
    PSMTXCopy((f32*)m50, (f32*)(lbl_8022342C + 0x960));
    HS_U32(0x864) = GADDR(lbl_8022342C + 0x960);
    cam = DP(gu32, ((gu32*)(lbl_802261D8 + 0x221C))->v + 0x40)->v;
    d[0].v = DP(gf32, cam + 0xE4)->v - pv[0].v;
    d[1].v = DP(gf32, cam + 0xE8)->v - pv[1].v;
    d[2].v = DP(gf32, cam + 0xEC)->v - pv[2].v;
    mag = PSVECMag((void*)d);
    if (a <= lbl_8027A48C.v) {
        s = mag / lbl_8027A4F4.v;
        if (s <= lbl_8027A4F8.v) s = lbl_8027A4F8.v;
    }
    HS_F32(0xAF0) = s;
    HS_F32(0xAF4) = s;
    HS_F32(0xAF8) = s;
    if (b <= lbl_8027A48C.v) {
        s = lbl_8027A4FC.v / mag;
        if (s <= lbl_8027A500.v) s = lbl_8027A500.v;
    }
    HS_F32(0xB00) = s;
    HS_F32(0xB04) = s;
    HS_F32(0xB08) = s;
    HS_U32(0x64) = (u32)n;
    HS_U32(0x68) = 0;
    HS_F32(0xB10) = lbl_8027A48C.v;
    HS_F32(0xB14) = lbl_8027A48C.v;
    HS_F32(0xB18) = lbl_8027A48C.v;
    HS_U32(0x860) = GADDR(c);
    HS_U32(0x54) = 0;
    HS_U32(0x58) = 9;
    TskSendMsgTOT(0x10, 0x800, 1);
}
#undef HS_U32
#undef HS_F32

/* RKO (10/10/26 17:10) — T5.60: fn_80113F68 desde el asm: efectos y sonido de un golpe de proyectil (lo llama
 * apply_projectile_flags con o = objeto de golpe, v = punto, d = daño). Proyectil p = o+0x6C; nada con 2 en p+0x9C.
 * - Sin 0x8000 ni 4 en p+0x9C: chispa (mensaje 0x800, GameState +0x58 = 6): escala d/7 en [1.0, 1.6], giro
 *   (0, p+0xF0 + 0x8000) → +0xB10/+0xB14 (·2π/0x10000), +0xAF0 = v, +0x860 = dueño (+0xC8).
 * - Con 4 (y sin 0x8000): onda en v (+0x58 = 1): matriz en +0x960, escala d/15 en [0.5, 2.0] (+0x464, ·2.5 en +0x468),
 *   +0x46C = -d/2.5, +0x64/+0x68 = -(dueño +0x2B8/+0x2C0); con 8 en +0x9C y dueño+0x888 != -1, temblor y destello
 *   (fn_801130D0).
 * Sonidos (sin 0x4000 en +0x9C): en el primer caso, 0x222 si o+0x10 & 0x05000000 es 0x04000000 o 0x01000000; luego,
 * sin 0x8000, el golpe 0x203-0x205 (con 0x10000 en +0x9C) o 0x209-0x20B según la fuerza (o+0x0 & 0x38) o, sin ella,
 * según o+0x20 (> 0x19, > 0x14). En el segundo caso, solo 0x203-0x205. Los límites de escala con fcmpo dejan pasar NaN. */
extern gf32 lbl_8027A4A0;                /* 15.0 */
extern gf32 lbl_8027A4A8;                /* 2.0 */
extern gf32 lbl_8027A4B0;                /* 7.0 */
extern gf32 lbl_8027A4B8;                /* 1.6 */
extern gf32 lbl_8027A4BC;                /* 2π / 0x10000 */
void fn_80113F68(void* o, void* v, s32 d);

#define HS_U32(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define HS_F32(o) (((gf32*)(lbl_8022342C + (o)))->v)
#define HS_SND(id) sound_queue_add(0x300, (id), 0x7F00, 0, 0)

/* sonido por fuerza: base, base + 1, base + 2 (8, 0x10, 0x20) o, si no, por el daño o+0x20 */
static void hs_hit_sound(u8* po, s32 base) {
    u32 t = CU32(po, 0x0) & 0x38;

    if (t == 8)
        HS_SND(base);
    else if (t == 0x10)
        HS_SND(base + 1);
    else if (t == 0x20)
        HS_SND(base + 2);
    else if (((gs32*)(po + 0x20))->v > 0x19)
        HS_SND(base + 2);
    else if (((gs32*)(po + 0x20))->v > 0x14)
        HS_SND(base + 1);
    else
        HS_SND(base);
}

void fn_80113F68(void* o, void* v, s32 d) {
    u8* po = (u8*)o;
    gf32* pv = (gf32*)v;
    u32 p = CU32(po, 0x6C);
    u32 f = DP(gu32, p + 0x9C)->v;

    if (f & 2) return;
    if (!(f & 0x8000)) {
        if (f & 4) {
            gf32 m44[12], m14[12];
            u32 q;
            f32 s, k;

            PSMTXIdentity((f32*)m44);
            PSMTXTrans((f32*)m14, pv[0].v, pv[1].v, pv[2].v);
            PSMTXConcat((f32*)m14, (f32*)m44, (f32*)m44);
            PSMTXCopy((f32*)m44, (f32*)(lbl_8022342C + 0x960));
            HS_U32(0x864) = GADDR(lbl_8022342C + 0x960);
            s = (f32)d / lbl_8027A4A0.v;
            if (s < lbl_8027A4A4.v)
                s = lbl_8027A4A4.v;
            else if (s > lbl_8027A4A8.v)
                s = lbl_8027A4A8.v;
            HS_F32(0x464) = s;
            HS_F32(0x468) = PPC_FMULS(s, lbl_8027A4AC.v);
            k = (f32)d / lbl_8027A4AC.v;
            q = DP(gu32, p + 0xC8)->v;
            HS_U32(0x64) = 0u - DP(gu32, q + 0x2B8)->v;
            HS_U32(0x68) = 0u - DP(gu32, q + 0x2C0)->v;
            HS_F32(0x46C) = -k;
            HS_U32(0x6C) = 0;
            HS_U32(0x860) = q;
            HS_U32(0x54) = 0;
            HS_U32(0x58) = 1;
            TskSendMsgTOT(0x10, 0x800, 1);
            if ((DP(gu32, p + 0x9C)->v & 8) && DP(gs32, DP(gu32, p + 0xC8)->v + 0x888)->v != -1) {
                fn_800878EC(2, lbl_8027A48C.v, lbl_8027A48C.v, lbl_8027A48C.v);
                fn_800878EC(3, lbl_8027A570.v, lbl_8027A570.v, lbl_8027A48C.v);
                fn_800878EC(0, lbl_8027A574.v, lbl_8027A574.v, lbl_8027A48C.v);
                fn_800878EC(1, lbl_8027A578.v, lbl_8027A578.v, lbl_8027A48C.v);
                fn_80087A28(0x14);
                fn_80087A3C(0, 0x38);
                fn_801130D0(DP(void, DP(gu32, p + 0xC8)->v), v, 0x14, lbl_8027A48C.v, lbl_8027A48C.v);
            }
            if (DP(gu32, p + 0x9C)->v & 0x4000) return;
            hs_hit_sound(po, 0x203);
            return;
        } else {
            f32 s;
            u32 f0, f4;

            s = (f32)d / lbl_8027A4B0.v;
            if (s < lbl_8027A4B4.v)
                s = lbl_8027A4B4.v;
            else if (s > lbl_8027A4B8.v)
                s = lbl_8027A4B8.v;
            HS_F32(0xB00) = s;
            HS_F32(0xB04) = s;
            HS_F32(0xB08) = s;
            f0 = DP(gu32, p + 0xF0)->v;
            f4 = DP(gu32, p + 0xF4)->v;
            HS_F32(0xB18) = lbl_8027A48C.v;
            HS_F32(0xB10) = PPC_FMULS(lbl_8027A4BC.v, (f32)(s32)f4);
            HS_F32(0xB14) = PPC_FMULS(lbl_8027A4BC.v, (f32)(s32)(f0 + 0x8000u));
            HS_F32(0xAF0) = pv[0].v;
            HS_F32(0xAF4) = pv[1].v;
            HS_F32(0xAF8) = pv[2].v;
            HS_U32(0x860) = DP(gu32, p + 0xC8)->v;
            HS_U32(0x54) = 0;
            HS_U32(0x58) = 6;
            TskSendMsgTOT(0x10, 0x800, 1);
        }
    }
    if (DP(gu32, p + 0x9C)->v & 0x4000) return;
    {
        u32 t = CU32(po, 0x10) & 0x05000000;

        if (t == 0x04000000 || t == 0x01000000) HS_SND(0x222);
    }
    f = DP(gu32, p + 0x9C)->v;
    if (f & 0x8000) return;
    hs_hit_sound(po, (f & 0x10000) ? 0x203 : 0x209);
}
#undef HS_U32
#undef HS_F32
#undef HS_SND

/* RKO (10/10/26 17:15) — T5.60 (eftcmd; bloque para code_8010a6ac.c, a empalmar antes del #endif final): direcciones
 * unitarias por dos ángulos de 16 bits (0x10000 por vuelta) con la tabla de senos de MATH (0x4000 entradas: ángulo + 2
 * desplazado 2 con signo; coseno = +0x1000 entradas). fn_80110214 → (cos a, sen a · sen b, -sen a · cos b);
 * fn_80110274 → (-sen a · cos b, cos a, sen a · sen b). Las llaman EFT_CmdV 0x0A/0x0B/0x11 (eft_scmd.c). El asm relee
 * el puntero de la tabla tras cada escritura en out (aquí, una lectura por entrada). */
#include "guest/ppcfp.h"
extern gu32 lbl_8027703C;   /* tabla de senos (f32, 0x4000 por vuelta) */

/* entrada i (módulo 0x4000) de la tabla de senos: dirección de consola en u32, como el asm (clrlslwi 18,2 + lfsx) */
static f32 dir_sin16(s32 i) {
    return DP(gf32, lbl_8027703C.v + (((u32)i & 0x3FFF) << 2))->v;
}

void fn_80110214(f32* out, s32 a, s32 b) {
    gf32* o = (gf32*)out;
    s32 ia = (s32)((u32)a + 2) >> 2;
    s32 ib = (s32)((u32)b + 2) >> 2;
    f32 sa = dir_sin16(ia);

    o[0].v = dir_sin16(ia + 0x1000);
    o[1].v = PPC_FMULS(sa, dir_sin16(ib));
    o[2].v = PPC_FMULS(-sa, dir_sin16(ib + 0x1000));
}

void fn_80110274(f32* out, s32 a, s32 b) {
    gf32* o = (gf32*)out;
    s32 ia = (s32)((u32)a + 2) >> 2;
    s32 ib = (s32)((u32)b + 2) >> 2;
    f32 sa = dir_sin16(ia);

    o[0].v = PPC_FMULS(-sa, dir_sin16(ib + 0x1000));
    o[1].v = dir_sin16(ia + 0x1000);
    o[2].v = PPC_FMULS(sa, dir_sin16(ib));
}

/* RKO (12/10/26 14:28) — T5.61: fn_8010A6AC, desde el asm: manejador de los tipos 4 y 25 de lbl_80213490 (los llama
 * fn_8010742C de code_80103550.c en cada frame; 3025 llamadas en la ejecución larga de T5.60). Máquina de estados
 * [p+0xB8] con el bloque w = p+0xC4 de fn_8010B048. Estado 0: salida desde el hueco (+0x1C/+0x1E) del dueño o = w+0x4
 * con su fuerza o+0x288, su ángulo de golpe o+0x88C (inclinación) y o+0x890 (rumbo); estado 1: lo mismo desde el hueco
 * del dueño pero con los datos del golpe que recibió (t = o+0x95C: fuerza t+0x2BC, inclinación t+0x2C0, rumbo
 * t+0x1B0 + t+0x2B8, flags t+0x138), sin el tope de 2.5 y marcando el hueco 0 y el 1 del objeto de golpe (+0x58). En
 * los dos: giro por frame w+0x60 y rapidez k (k · fuerza) según los flags o la fuerza (> 20, > 10, resto); giro / 4
 * con inclinación ≤ 0x2000; matriz del modelo = giro x por el ángulo de la rama · giro y por el rumbo; posición = la
 * del hueco + w+0x6C/+0x70/+0x74 girado por el rumbo, con y al menos 4 sobre el suelo (fn_80062090; fcmpo + bge: NaN
 * no); velocidad k·sin(rumbo)·sin(incl.) y k·cos(rumbo)·sin(incl.); caída +0x90 = fuerza · -cos(incl.) (≥ 0); +0x2C/+0x30
 * = rumbo/inclinación; p+0x30 = -rumbo; el hueco 0 del objeto de golpe va a la matriz del hueco. 0xA = avanzar
 * (fn_8010C084), choques (fn_80107314) y fn_801080FC(0, 4.0, 2); 0x28 = lo mismo girando el hueco 3 del modelo
 * (+0x250 += w+0x60); 0xEF = espera; 0xF0/0xF1 = fin (-1, devuelve 1). 0x32 y 0x3C están en el switch sin código.
 * Los campos que el asm relee tras escribir en w o en la pila se releen igual (PA_*). */
extern gf64 lbl_8027A328;                /* 4503601774854144.0 (0x4330000080000000, int → float) */
extern gf32 lbl_8027A330;                /* 0.34898 (20° en radianes) */
extern gf32 lbl_8027A334;                /* 0.1 */
extern gf32 lbl_8027A338;                /* 0.26174 (15°) */
extern gf32 lbl_8027A33C;                /* 0.06 */
extern gf32 lbl_8027A340;                /* 0.17449 (10°) */
extern gf32 lbl_8027A344;                /* 0.04 */
extern gf32 lbl_8027A348;                /* 0.08725 (5°) */
extern gf32 lbl_8027A34C;                /* 0.02 */
extern gf32 lbl_8027A350;                /* 2.5 */
extern gf32 lbl_8027A354;                /* 0.25 */
extern gf64 lbl_8027A358;                /* 4.0 (doble) */
extern gf32 lbl_8027A360;                /* 4.0 */

#define PJ_U32(a) (DP(gu32, (a))->v)
#define PJ_S32(a) (DP(gs32, (a))->v)
#define PJ_S16(a) (DP(gs16, (a))->v)
#define PJ_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla (0x4000 por vuelta): índice (a + 2) >> 2 con signo, rlwinm 2,16,29 */
#define PJ_SIN(t, a) PJ_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define PJ_COS(t, a) PJ_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))
/* datos del golpe: del dueño (estado 0) o de lo que recibió (estado 1, s = o+0x95C) */
#define PA_FORCE() (alt ? PJ_S32(s + 0x2BC) : PJ_S32(s + 0x288))
#define PA_PITCH() (alt ? PJ_U32(s + 0x2C0) : PJ_U32(s + 0x88C))
#define PA_YAW() (alt ? 0u - (PJ_U32(s + 0x1B0) + PJ_U32(s + 0x2B8)) : 0u - PJ_U32(s + 0x890))

static void pa_launch(u32 p, int alt) {
    u32 w = p + 0xC4;
    u32 o = PJ_U32(w + 0x4), mdl = PJ_U32(w + 0x14), q = PJ_U32(o + 0x114), s, j, tb, ang, yaw;
    gf32 M[12], T[12];
    f32 k, f31, x, y, z, sn, cs;

    s = alt ? PJ_U32(o + 0x95C) : o;
    j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
    PSMTXIdentity((f32*)M);
    if (alt ? (PJ_U32(s + 0x138) & 0x04210000u) : (PJ_U32(s + 0x140) & 0x08004400u)) {
        PJ_F32(w + 0x60) = lbl_8027A330.v;
        ang = 0xE38;
        k = lbl_8027A334.v;
    } else {
        s32 n = PA_FORCE();

        if (n > 0x14) {
            PJ_F32(w + 0x60) = lbl_8027A338.v;
            ang = 0xAAA;
            k = lbl_8027A33C.v;
        } else if (n > 0xA) {
            PJ_F32(w + 0x60) = lbl_8027A340.v;
            ang = 0x71C;
            k = lbl_8027A344.v;
        } else {
            PJ_F32(w + 0x60) = lbl_8027A348.v;
            ang = 0x38E;
            k = lbl_8027A34C.v;
        }
    }
    f31 = PPC_FMULS(k, (f32)PA_FORCE());
    if (!alt && f31 > lbl_8027A350.v) f31 = lbl_8027A350.v; /* fcmpo + ble: NaN no */
    if ((s32)PA_PITCH() <= 0x2000) PJ_F32(w + 0x60) = PPC_FMULS(PJ_F32(w + 0x60), lbl_8027A354.v);
    yaw = PA_YAW();
    tb = lbl_8027703C.v;
    PSMTXRotTrig((f32*)T, 0x58, PJ_SIN(tb, ang), PJ_COS(tb, ang));
    PSMTXConcat((f32*)T, (f32*)M, (f32*)M);
    tb = lbl_8027703C.v;
    PSMTXRotTrig((f32*)T, 0x59, PJ_SIN(tb, yaw), PJ_COS(tb, yaw));
    PSMTXConcat((f32*)T, (f32*)M, (f32*)M);
    yaw = PA_YAW();
    tb = lbl_8027703C.v;
    sn = PJ_SIN(tb, yaw);
    cs = PJ_COS(tb, yaw);
    y = PPC_FADDS(PJ_F32(j + 0x1C), PJ_F32(w + 0x70));
    x = PPC_FADDS(PJ_F32(j + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
    z = PPC_FADDS(PJ_F32(j + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
    if ((f64)y < lbl_8027A358.v + (f64)fn_80062090()) y = PPC_FRSP(lbl_8027A358.v + (f64)fn_80062090());
    PJ_F32(w + 0x3C) = x;
    PJ_F32(w + 0x40) = y;
    PJ_F32(w + 0x44) = z;
    PSMTXCopy((f32*)M, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
    {
        u32 e;

        yaw = PA_YAW();
        e = PA_PITCH();
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(f31, PJ_SIN(tb, yaw)), PJ_SIN(tb, e));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(f31, PJ_COS(tb, yaw)), PJ_SIN(tb, e));
        e = PA_PITCH();
        PJ_F32(w + 0x84) = lbl_8027A2F0.v;
        PJ_F32(w + 0x88) = lbl_8027A2F0.v;
        PJ_F32(w + 0x8C) = lbl_8027A2F0.v;
        {
            f32 fz = (f32)PA_FORCE();

            tb = lbl_8027703C.v;
            PJ_F32(w + 0x90) = PPC_FMULS(fz, -PJ_COS(tb, e));
        }
        if (PJ_F32(w + 0x90) < lbl_8027A2F0.v) PJ_F32(w + 0x90) = lbl_8027A2F0.v; /* fcmpo + bge: NaN no */
    }
    PJ_U32(w + 0x2C) = PA_YAW();
    PJ_U32(w + 0x30) = PA_PITCH();
    PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
    PJ_U32(p + 0x34) = 0;
    PJ_U32(p + 0x38) = 0;
    {
        u32 h = PJ_U32(PJ_U32(p + 0x58) + 0x3C);
        f32 z0 = lbl_8027A2F0.v;

        PJ_F32(h + 0x20) = z0;
        PJ_F32(h + 0x24) = z0;
        PJ_F32(h + 0x28) = z0;
        PJ_F32(h + 0x30) = PJ_F32(h + 0x20);
        PJ_F32(h + 0x34) = PJ_F32(h + 0x24);
        PJ_F32(h + 0x38) = PJ_F32(h + 0x28);
        PSMTXMultVec(DP(f32, j), DP(void, h + 0x30), DP(void, h + 0x30));
    }
    if (alt) {
        PJ_U32(PJ_U32(PJ_U32(p + 0x58) + 0x3C) + 0x0) |= 2;
        PJ_U32(PJ_U32(PJ_U32(p + 0x58) + 0x3C) + 0x40) |= 2;
    }
    PJ_F32(PJ_U32(mdl + 0x3C) + 0x250) = lbl_8027A2F0.v;
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
}

/* tipos 4 y 25 (lbl_80213490[4] y [25]) */
s32 fn_8010A6AC(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0:
        pa_launch(p, 0);
        break;
    case 1:
        pa_launch(p, 1);
        break;
    case 0xA:
        fn_8010C084(DP(void, w));
        fn_80107314(DP(u8, p));
        fn_801080FC(0, lbl_8027A360.v, 2);
        break;
    case 0x28: {
        u32 mdl = PJ_U32(w + 0x14);
        u32 h;

        fn_8010C084(DP(void, w));
        h = PJ_U32(mdl + 0x3C);
        PJ_F32(h + 0x250) = PPC_FADDS(PJ_F32(h + 0x250), PJ_F32(w + 0x60));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        fn_80107314(DP(u8, p));
        fn_801080FC(0, lbl_8027A360.v, 2);
        break;
    }
    case 0x32: /* comparado en el asm, sin código */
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
#undef PA_FORCE
#undef PA_PITCH
#undef PA_YAW
#undef PJ_U32
#undef PJ_S32
#undef PJ_S16
#undef PJ_F32
#undef PJ_SIN
#undef PJ_COS

/* RKO (12/10/26 15:20) — T5.61 (efthand): fn_8010F870, desde el asm (hoja de 0x48 B): matriz (+0x44) del JObj (+0xA8)
 * del hueco i del modelo mp (huecos de 0xB4 B en +0x3C) traducido con el descriptor ap del personaje (su +0x114): si
 * i < t[0] (s16, con signo), i = t[1 + i] (lha), siendo t la tabla de s16 de +0x28 con el bit 0x4 de +0x0 o la de +0x24
 * sin él. Es fn_80114B0C con alt = -1; no comprueba el JObj (NULL → 0x44, como el asm). La llama 0x10/07 de la VM de
 * efectos (fn_800EA538, code_800e657c.c), que lee la traslación (+0xC/+0x1C/+0x2C) sin comprobar NULL: como stub
 * devolvía 0 y ese C caía. También la llaman seq_opcode_group_29 y fn_800EF210. Índices en u32 como el asm. */
void* fn_8010F870(void* ap, void* mp, s32 i) {
    u8* a = (u8*)ap;
    u32 t = CU32(a, (CU32(a, 0x0) & 4) ? 0x28 : 0x24);

    if (i < DP(gs16, t)->v) i = DP(gs16, t + ((u32)i << 1) + 2)->v; /* lha + lha con el índice */
    return GP_RAW(void, CU32(DP(u8, CU32(mp, 0x3C) + (u32)i * 0xB4), 0xA8) + 0x44);
}


/* RKO (12/10/26 15:51) — T5.61 (rev-efthand2): fn_8010FB5C, desde el asm (0x290 B). Base ortonormal a partir de la
 * dirección v (3 floats) en las tres primeras columnas de la matriz m (3×4, filas de 0x10 B). Con T5.61 integrado la
 * alcanza 0x0C/04 (fn_800EED54, manejador 0x0C de la VM de efectos): 478 llamadas en la ejecución larga, todas desde
 * ahí; como stub no orientaba la matriz +0x74 del hueco. La llaman también EFT_CmdM (eft_scmd.c) y fn_800EC63C.
 *  - Auxiliar t = (1, 0, 0) si |v.y| > 0.9 (fabs + fcmpo con la constante doble; NaN → no), si no (0, 1, 0).
 *  - u = t × v y w = u × v, cada uno normalizado con PSVECMag (si la norma es ≠ 0: × 1/norma, fdivs + fmuls).
 *    Productos y restas con fmuls/fmsubs (PPC_FMULS/PPC_FMSUBS, frA y frC como el asm).
 *  - n = 0: columnas (v, u, −w); n = 1: (u, v, w); otro: (w, u, v). Las copias lfs/stfs van como palabras y en el
 *    orden del asm (v se relee de memoria tras cada escritura en m).
 *  - u y w son vectores de la pila en big-endian (PSVECMag del port lee BEVec). */
f32 PSVECMag(const void* v);
extern const gf32 lbl_8027A458; /* 1.0 */
extern const gf32 lbl_8027A45C; /* 0.0 */
extern const gf64 lbl_8027A460; /* 0.9f en doble */
extern const gf32 lbl_8027A468; /* -1.0 */

void fn_8010FB5C(f32* m, s32 n, f32* v);

/* columna c de la fila r de la matriz (palabra en m + r·0x10 + c·4) */
#define FB5C_M(m, r, c) (((gu32*)(m))[(r) * 4 + (c)].v)

/* a × b sobre la pila (orden de fmuls/fmsubs del asm: x = ay·bz − az·by, z = ax·by − ay·bx, y = az·bx − ax·bz) */
static void fb5c_cross(gf32* o, f32 ax, f32 ay, f32 az, const gf32* b) {
    f32 bx = b[0].v, by = b[1].v, bz = b[2].v;
    f32 p0 = PPC_FMULS(az, by);
    f32 p1 = PPC_FMULS(ay, bx);
    f32 x = PPC_FMSUBS(ay, bz, p0);
    f32 p2 = PPC_FMULS(ax, bz);
    f32 z = PPC_FMSUBS(ax, by, p1);

    o[0].v = x;
    o[1].v = PPC_FMSUBS(az, bx, p2);
    o[2].v = z;
}

/* o / |o| si la norma no es 0 (fcmpu: con NaN sí se divide) */
static void fb5c_norm(gf32* o) {
    f32 mag = PSVECMag((const void*)o);

    if (lbl_8027A45C.v != mag) {
        f32 inv = PPC_FDIVS(lbl_8027A458.v, mag);

        o[0].v = PPC_FMULS(o[0].v, inv);
        o[1].v = PPC_FMULS(o[1].v, inv);
        o[2].v = PPC_FMULS(o[2].v, inv);
    }
}

void fn_8010FB5C(f32* m, s32 n, f32* v) {
    const gf32* V = (const gf32*)v;
    gf32 u[3], w[3];
    gu32* U = (gu32*)u;
    gu32* W = (gu32*)w;
    const gu32* VW = (const gu32*)v;

    if (__builtin_fabs((f64)V[1].v) > lbl_8027A460.v) {
        u[0].v = lbl_8027A458.v;
        u[1].v = lbl_8027A45C.v;
        u[2].v = lbl_8027A45C.v;
    } else {
        u[0].v = lbl_8027A45C.v;
        u[1].v = lbl_8027A458.v;
        u[2].v = lbl_8027A45C.v;
    }
    fb5c_cross(u, u[0].v, u[1].v, u[2].v, V);
    fb5c_norm(u);
    fb5c_cross(w, u[0].v, u[1].v, u[2].v, V);
    fb5c_norm(w);
    if (n == 0) {
        w[0].v = PPC_FMULS(w[0].v, lbl_8027A468.v);
        w[1].v = PPC_FMULS(w[1].v, lbl_8027A468.v);
        w[2].v = PPC_FMULS(w[2].v, lbl_8027A468.v);
        FB5C_M(m, 0, 0) = VW[0].v;
        FB5C_M(m, 1, 0) = VW[1].v;
        FB5C_M(m, 2, 0) = VW[2].v;
        FB5C_M(m, 0, 1) = U[0].v;
        FB5C_M(m, 1, 1) = U[1].v;
        FB5C_M(m, 2, 1) = U[2].v;
        FB5C_M(m, 0, 2) = W[0].v;
        FB5C_M(m, 1, 2) = W[1].v;
        FB5C_M(m, 2, 2) = W[2].v;
    } else if (n == 1) {
        FB5C_M(m, 0, 0) = U[0].v;
        FB5C_M(m, 1, 0) = U[1].v;
        FB5C_M(m, 2, 0) = U[2].v;
        FB5C_M(m, 0, 1) = VW[0].v;
        FB5C_M(m, 1, 1) = VW[1].v;
        FB5C_M(m, 2, 1) = VW[2].v;
        FB5C_M(m, 0, 2) = W[0].v;
        FB5C_M(m, 1, 2) = W[1].v;
        FB5C_M(m, 2, 2) = W[2].v;
    } else {
        FB5C_M(m, 0, 0) = W[0].v;
        FB5C_M(m, 1, 0) = W[1].v;
        FB5C_M(m, 2, 0) = W[2].v;
        FB5C_M(m, 0, 1) = U[0].v;
        FB5C_M(m, 1, 1) = U[1].v;
        FB5C_M(m, 2, 1) = U[2].v;
        FB5C_M(m, 0, 2) = VW[0].v;
        FB5C_M(m, 1, 2) = VW[1].v;
        FB5C_M(m, 2, 2) = VW[2].v;
    }
}

/* RKO (12/10/26 18:10) — T5.62 (e9594; bloque para code_8010a6ac.c, a empalmar antes del #endif final): fn_801102D4 y
 * fn_8010FDEC, desde el asm. Las llama fn_800EC934 (0x0D/13 y 0x0D/15 de la VM de efectos, code_800e657c.c): como
 * stubs no escribían su salida y los nodos de dirección aleatoria se creaban con la pila sin iniciar.
 *  - fn_801102D4(out, a, b): dirección unitaria por dos ángulos en grados (fmuls por 65536/360 y fctiwz; tabla de senos de
 *    MATH, 0x4000 entradas: ángulo + 2 desplazado 2 con signo, coseno = +0x1000 entradas) → (−sen a · cos b, cos a,
 *    sen a · sen b), como fn_80110274 pero con floats. El asm relee el puntero de la tabla tras cada escritura en out.
 *  - fn_8010FDEC(m, v): base ortonormal con u = v normalizado (si |v| = 0, v.x += 1e-5 en v y se vuelve a medir; fcmpu:
 *    con NaN no), w = (1, 0, 0) si |u.y| > 0.9 (fcmpo + ble: con NaN no) o (0, 1, 0), w = w × u normalizado, t = w × u
 *    normalizado (fmuls + fmsubs). Columnas de la matriz 3×4: w, u, t (m[0/4/8], m[1/5/9], m[2/6/10]); la traslación
 *    (m[3], m[7], m[11]) no se toca. */
#include "guest/ppcfp.h"
extern gu32 lbl_8027703C;          /* tabla de senos (f32, 0x4000 por vuelta) */
extern const gf32 lbl_8027A458;    /* 1.0 */
extern const gf32 lbl_8027A45C;    /* 0.0 */
extern const gf64 lbl_8027A460;    /* 0.9 (doble del float 0.9) */
extern const gf32 lbl_8027A46C;    /* 1e-5 */
extern const gf32 lbl_8027A470;    /* 65536/360 (grados → ángulo de 16 bits) */
f32 PSVECMag(const void* v);
void fn_801102D4(f32* out, f32 a, f32 b);
void fn_8010FDEC(f32* m, f32* v);

/* entrada i (módulo 0x4000) de la tabla de senos, releyendo el puntero (clrlslwi 18,2 + lfsx) */
static f32 e95x_sin16(s32 i) {
    return DP(gf32, lbl_8027703C.v + (((u32)i & 0x3FFF) << 2))->v;
}

void fn_801102D4(f32* out, f32 a, f32 b) {
    gf32* o = (gf32*)out;
    s32 ia = (s32)((u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A470.v, a)) + 2u) >> 2;
    s32 ib = (s32)((u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A470.v, b)) + 2u) >> 2;
    f32 sa = e95x_sin16(ia);

    o[0].v = PPC_FMULS(-sa, e95x_sin16((s32)((u32)ib + 0x1000)));
    o[1].v = e95x_sin16((s32)((u32)ia + 0x1000));
    o[2].v = PPC_FMULS(sa, e95x_sin16(ib));
}

/* v normalizado en d (fdivs 1/|v| y fmuls con v como frA); con |v| = 0, v.x += 1e-5 en v y se vuelve a medir */
static void e95x_norm(gf32* d, gf32* v) {
    f32 mag = PSVECMag((void*)v);
    f32 k;

    if (lbl_8027A45C.v == mag) {
        v[0].v = PPC_FADDS(v[0].v, lbl_8027A46C.v);
        mag = PSVECMag((void*)v);
    }
    k = PPC_FDIVS(lbl_8027A458.v, mag);
    d[0].v = PPC_FMULS(v[0].v, k);
    d[1].v = PPC_FMULS(v[1].v, k);
    d[2].v = PPC_FMULS(v[2].v, k);
}

/* d = w × u (fmuls + fmsubs, todo leído antes de escribir) */
static void e95x_cross(gf32* d, gf32* w, gf32* u) {
    f32 w0 = w[0].v, w1 = w[1].v, w2 = w[2].v, u0 = u[0].v, u1 = u[1].v, u2 = u[2].v;
    f32 x = PPC_FMSUBS(w1, u2, PPC_FMULS(w2, u1));
    f32 z = PPC_FMSUBS(w0, u1, PPC_FMULS(w1, u0));
    f32 y = PPC_FMSUBS(w2, u0, PPC_FMULS(w0, u2));

    d[0].v = x;
    d[2].v = z;
    d[1].v = y;
}

void fn_8010FDEC(f32* m, f32* v) {
    gf32* M = (gf32*)m;
    gf32 u[3], w[3], t[3];

    e95x_norm(u, (gf32*)v);
    if ((f64)fabsf(u[1].v) > lbl_8027A460.v) {
        w[0].v = lbl_8027A458.v;
        w[1].v = lbl_8027A45C.v;
        w[2].v = lbl_8027A45C.v;
    } else {
        w[0].v = lbl_8027A45C.v;
        w[1].v = lbl_8027A458.v;
        w[2].v = lbl_8027A45C.v;
    }
    e95x_cross(w, w, u);
    e95x_norm(w, w);
    e95x_cross(t, w, u);
    e95x_norm(t, t);
    M[0].v = w[0].v;
    M[4].v = w[1].v;
    M[8].v = w[2].v;
    M[1].v = u[0].v;
    M[5].v = u[1].v;
    M[9].v = u[2].v;
    M[2].v = t[0].v;
    M[6].v = t[1].v;
    M[10].v = t[2].v;
}

/* RKO (12/10/26 20:51) — T5.62 (rev-e9594; bloque para code_8010a6ac.c, a empalmar antes del #endif final, DESPUÉS de
 * build/t562/e9594/bloque_8010a6ac.c): fn_801119FC y fn_80110360, desde el asm: manejadores 0x0D y 0x1A de lbl_80212868
 * (eventos de escena del 0x2A/00, despachados por fn_800E9518 con (seq, b, pc)). Con TODO T5.62 integrado (árbol de
 * trabajo + bloques de e9594 + los arreglos de rev-mixtoA y rev-ef210), la ejecución larga empieza a alcanzarlos (569 y 3
 * llamadas como stub; sin los bloques de e9594, ninguna): como stubs devolvían NULL, el hilo repetía el 0x2A/00 en cada
 * frame y fn_800E9518 volvía a escribir +0x54/+0x58 (T5.55). Usan CU32 y ev_chr del bloque de T5.56 (sus GSU/PCU ya
 * están anulados aquí: macros propias EVR_*).
 *  - fn_801119FC, evento 13 (+0x58 = 8): +0x864 = matriz del hueco pc[0] de b (con pc[0] < 0, uno al azar de los 15 de
 *    lbl_80203404, como el evento 15), +0xAF0/+0xAF4/+0xAF8 = pc[3]/14 (fsubs + fdivs) limitado a [1, 2] (fcmpo: con NaN
 *    se queda), +0x64 = pc[1]·16 − b+0x1B0 (o −(b+0x1B0 + pc[1]·16) si b mira a la izquierda: bit 4 del +0x0 de su
 *    +0x114), con pc[1] < 0 azar 0..0xFFF; +0x68 = pc[2]·16 − 0x4000 (pc[2] < 0: azar 0..0x7FF), +0x6C = 1, +0x860 = b.
 *    No mira si b es NULL. Sigue en pc + 4.
 *  - fn_80110360, evento 26 (+0x58 = 0x1C): como el 25 (fn_8011048C) sin agua: +0x64 = pc[0] (tras leer el modelo),
 *    +0x864 = matriz del hueco pc[1] (en crudo), +0x74 = pc[2]·16 (pc[2] < 0: azar 0..0xFFF), +0x68 = pc[3], +0x460 =
 *    pc[4] (float, como bits), +0x70 = pc[5] (1 si ≤ 0), +0x78 = pc[6], +0x88 = 1, +0x6C = 0x15, +0x860 = personaje
 *    (sin b, el de GameState +0x888/+0x88C). Sigue en pc + 7.
 *  - fn_80115774 (13 llamadas como stub en la ejecución larga con los dos de arriba en C): evento 0 con b en +0x860
 *    (también NULL), pc[0] en +0x60 y pc[1] en +0x64. Sigue en pc + 2.
 * En todos, mensaje 0x800 a las tareas de prioridad 0x10, una vez. */
extern gf32 lbl_8027A4A8;         /* 2.0 (así declarada en la parte del port) */
extern gf32 lbl_8027A4B4;         /* 1.0 */
extern gf32 lbl_8027A4C4;         /* 14.0 */
#define EVR_GSU(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define EVR_GSF(o) (((gf32*)(lbl_8022342C + (o)))->v)
#define EVR_PCU(n) (((gu32*)pc)[n].v)
unsigned int* fn_801119FC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80110360(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80115774(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_801119FC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u32 slot, x, y;
    f32 s;

    (void)seq;
    slot = EVR_PCU(0);
    if ((s32)slot < 0) {
        u32 k = (u32)((s32)((HSD_Rand() & 0xFFFF) * 0xF) / 0x10000);

        slot = (u32)DP(gs16, GADDR(lbl_80203404) + (k << 1))->v; /* lhax: con signo */
    }
    a = DP(u8, CU32(b, 0x114));
    EVR_GSU(0x864) = GA_RAW(fn_80114B0C(a, DP(void, CU32(a, 0x3C)), slot, -1));
    s = PPC_FDIVS(PPC_FRSP((f64)(s32)EVR_PCU(3)), lbl_8027A4C4.v);
    if (s < lbl_8027A4B4.v) {
        s = lbl_8027A4B4.v;
    } else if (s > lbl_8027A4A8.v) {
        s = lbl_8027A4A8.v;
    }
    EVR_GSF(0xAF0) = s;
    EVR_GSF(0xAF4) = s;
    EVR_GSF(0xAF8) = s;
    x = EVR_PCU(1);
    if ((s32)x < 0) x = (u32)((s32)((HSD_Rand() << 12) & 0x0FFFF000) / 0x10000); /* rlwinm 12,4,19 */
    y = EVR_PCU(2);
    if ((s32)y < 0) y = (u32)((s32)((HSD_Rand() << 11) & 0x07FFF800) / 0x10000); /* rlwinm 11,5,20 */
    if (CU32(DP(u8, CU32(b, 0x114)), 0x0) & 4) {
        EVR_GSU(0x64) = 0u - (CU32(b, 0x1B0) + (x << 4));
    } else {
        EVR_GSU(0x64) = (x << 4) - CU32(b, 0x1B0);
    }
    EVR_GSU(0x68) = (y << 4) - 0x4000;
    EVR_GSU(0x6C) = 1;
    EVR_GSU(0x860) = GADDR(b);
    EVR_GSU(0x58) = 8;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

unsigned int* fn_80110360(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner, n;
    u8* a;
    void* m;

    (void)seq;
    a = ev_chr(b, &owner);
    m = DP(void, CU32(a, 0x3C));
    EVR_GSU(0x64) = EVR_PCU(0);
    EVR_GSU(0x864) = GA_RAW(fn_80114B0C(a, m, EVR_PCU(1), -1));
    if ((s32)EVR_PCU(2) < 0) {
        EVR_GSU(0x74) = (u32)((s32)((HSD_Rand() << 12) & 0x0FFFF000) / 0x10000); /* rlwinm 12,4,19 + srawi/addze */
    } else {
        EVR_GSU(0x74) = EVR_PCU(2) << 4;
    }
    EVR_GSU(0x68) = EVR_PCU(3);
    EVR_GSU(0x460) = EVR_PCU(4);
    n = 1;
    if ((s32)EVR_PCU(5) > 0) n = EVR_PCU(5);
    EVR_GSU(0x70) = n;
    EVR_GSU(0x78) = EVR_PCU(6);
    EVR_GSU(0x88) = 1;
    EVR_GSU(0x6C) = 0x15;
    EVR_GSU(0x860) = owner;
    EVR_GSU(0x58) = 0x1C;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}

unsigned int* fn_80115774(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    EVR_GSU(0x860) = GADDR(b);
    EVR_GSU(0x60) = EVR_PCU(0);
    EVR_GSU(0x64) = EVR_PCU(1);
    EVR_GSU(0x58) = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 2;
}

#undef EVR_GSU
#undef EVR_GSF
#undef EVR_PCU

/* RKO (12/10/26 22:05) — T5.63 (8010a): fn_8010F5A8, fn_8010F804 y fn_8010F6D8, desde el asm: puesta al día de las
 * matrices de un modelo (+0x34 JObj raíz, +0x38 número de huecos, +0x3C huecos de 0xB4 B con flags en +0x0 y JObj en
 * +0xA8, +0x70 matriz de salida). Con la pausa (lbl_80222FB0, s16) y el bit 0x08000000 del modelo no tocan los huecos;
 * con la pausa y 0x10000000 no animan. fn_8010F6D8 (13 308 llamadas como stub en la ejecución larga de T5.62) la llama
 * la VM de efectos (code_800e657c.c, por pila): fn_8010F5A8, después HSD_JObjSetupMatrix en línea (sin USER_DEF_MTX
 * 0x00800000 y con MTX_DIRTY 0x40) de todo el árbol (0x20: HSD_JObjWalkTree con fn_8010F804) o de cada hueco (0x10), y
 * copia en +0x70 la matriz (+0x44) del JObj del hueco 0. fn_8010F5A8: los huecos con JObj, sin el bit 0x2 y con alguno de
 * 0x1C0 pierden 0x1C0 y se marcan sucios (HSD_JObjSetMtxDirty en línea: llama a la Sub si NO están ya sucios); después
 * HSD_JObjAnimAll (0x40 del modelo) o HSD_JObjCheckDependAll. El r4 = 0 que le pasa fn_8010F6D8 no lo lee. El asm relee
 * los campos del modelo en cada uso (los callees no los tocan); direcciones de los huecos en u32 (add/addi). */
#define K_U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define K_S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
void HSD_JObjSetupMatrixSub(void* jobj);
void HSD_JObjSetMtxDirtySub(void* jobj);
void HSD_JObjAnimAll(void* jobj);
void HSD_JObjCheckDependAll(void* jobj);
void HSD_JObjWalkTree(void* jobj, void* cb, void* arg);
void PSMTXCopy(const f32* src, f32* dst);
void fn_8010F5A8(void* mp);
void fn_8010F804(void* jobj, void* arg, u32 type);
void fn_8010F6D8(void* mp);

void fn_8010F5A8(void* mp) {
    u8* m = (u8*)mp;
    s32 i;
    u32 off;

    if (lbl_80222FB0.value == 0 || !(K_U32(m, 0x0) & 0x08000000)) {
        for (i = 0, off = 0; i < K_S32(m, 0x38); i++, off += 0xB4) {
            u32 s = K_U32(m, 0x3C) + off;
            u32 j = DP(gu32, s + 0xA8)->v;
            u32 f, g;

            if (j == 0) continue;
            f = DP(gu32, s)->v;
            if (f & 0x2) continue;
            if (!(f & 0x1C0)) continue;
            DP(gu32, s)->v = f & ~0x1C0u;          /* rlwinm 26,22 */
            g = K_U32(DP(u8, j), 0x14);
            if (!(!(g & 0x00800000) && (g & 0x40))) HSD_JObjSetMtxDirtySub(DP(void, j));
        }
    }
    if (lbl_80222FB0.value == 0 || !(K_U32(m, 0x0) & 0x10000000)) {
        if (K_U32(m, 0x0) & 0x40)
            HSD_JObjAnimAll(DP(void, K_U32(m, 0x34)));
        else
            HSD_JObjCheckDependAll(DP(void, K_U32(m, 0x34)));
    }
}

/* callback de HSD_JObjWalkTree de fn_8010F6D8: HSD_JObjSetupMatrix en línea (solo lee r3) */
void fn_8010F804(void* jobj, void* arg, u32 type) {
    u32 g;

    (void)arg;
    (void)type;
    if (jobj == NULL) return;
    g = K_U32(jobj, 0x14);
    if (!(g & 0x00800000) && (g & 0x40)) HSD_JObjSetupMatrixSub(jobj);
}

void fn_8010F6D8(void* mp) {
    u8* m = (u8*)mp;
    u32 f, s;

    fn_8010F5A8(m);
    if (lbl_80222FB0.value == 0 || !(K_U32(m, 0x0) & 0x08000000)) {
        f = K_U32(m, 0x0);
        if (f & 0x20) {
            HSD_JObjWalkTree(DP(void, K_U32(m, 0x34)), GFNP(fn_8010F804), NULL);
        } else if (f & 0x10) {
            s32 i;
            u32 off;

            for (i = 0, off = 0; i < K_S32(m, 0x38); i++, off += 0xB4) {
                u32 j = DP(gu32, K_U32(m, 0x3C) + (off + 0xA8))->v;   /* addi + lwzx */
                u32 g;

                if (j == 0) continue;
                g = K_U32(DP(u8, j), 0x14);
                if (!(g & 0x00800000) && (g & 0x40)) HSD_JObjSetupMatrixSub(DP(void, j));
            }
        }
    }
    s = K_U32(m, 0x3C);
    if (s != 0) {
        u32 j = K_U32(DP(u8, s), 0xA8);

        if (j != 0) PSMTXCopy(DP(f32, j + 0x44), (f32*)(m + 0x70));
    }
}

/* RKO (12/10/26 22:05) — T5.63 (8010a): fn_80113088, desde el asm (la llama battle.c al llenarse la barra): evento de
 * escena 0x13 con el personaje c en GameState +0x860 (+0x54 = 0) y mensaje 0x800 a las tareas de prioridad 0x10. */
#define K_GSU(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define K_GSF(o) (((gf32*)(lbl_8022342C + (o)))->v)
#define K_PCU(n) (((gu32*)pc)[n].v)
#define K_PCF(n) (((gf32*)pc)[n].v)
void fn_80113088(void* c);

void fn_80113088(void* c) {
    K_GSU(0x860) = GADDR(c);
    K_GSU(0x54) = 0;
    K_GSU(0x58) = 0x13;
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* RKO (12/10/26 22:05) — T5.63 (8010a): fn_80110654, desde el asm: manejador de lbl_80212868 (0x2A/00, despachado por
 * fn_800E9518 con (seq, b, pc); 1862 llamadas como stub en la ejecución larga de T5.62). Solo en el escenario 0x17 con
 * agua (get_disable_water() = 0 y luego fn_8004F234(0) = 0); si no, nada. Con agua: +0x860 = b (no mira si es NULL),
 * p = traslación de la matriz del hueco pc[0] de b (fn_80114B0C con alt = -1), con el bit 0 del modo anterior (+0x88)
 * p.y = suelo (fn_80062090); si p.y ≤ 3.5 (fcmpo + cror: NaN no entra), primero el temblor 0x1A como fn_80110A58
 * (+0xAE0… = (p.x, suelo, p.z), +0xAF0 = +0xAF8 = 0, +0x460 = pc[1] como bits, +0x60 = 0, +0xAF4 = ángulo en grados de
 * -b+0x1B0 + fctiwz(182.04 · azar(0..0xB3)); mensaje 0x800) y después el evento 4: +0x864 = la matriz, +0x88 = 3, +0x64 =
 * 1, +0xAF0/+0xAF4/+0xAF8 = pc[1] limitado a [0.8, 1.1] (fn_800E413C), +0x8C = el +0x88 anterior y otro mensaje 0x800.
 * Sigue en pc + 2 siempre. */
unsigned int* fn_80110654(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_80110654(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* c = (u8*)b;
    u8* a;
    u32 prev, j, r, q, ang;
    f32 s, p0, p1, p2, x;

    (void)seq;
    if (((gs32*)(lbl_802261D8 + 0x90))->v != 0x17) return pc + 2;
    if (get_disable_water() != 0) return pc + 2;
    if (fn_8004F234(0) != 0) return pc + 2;
    K_GSU(0x860) = GADDR(c);
    prev = K_GSU(0x88);
    a = DP(u8, K_U32(c, 0x114));
    s = K_PCF(1);
    j = GA_RAW(fn_80114B0C(a, DP(void, K_U32(a, 0x3C)), (s32)K_PCU(0), -1));
    p0 = DP(gf32, j + 0xC)->v;
    p1 = DP(gf32, j + 0x1C)->v;
    p2 = DP(gf32, j + 0x2C)->v;
    if (prev & 1) p1 = fn_80062090();
    if (!((f64)p1 <= lbl_8027A480.v)) return pc + 2;
    x = fn_80062090();
    K_GSF(0xAE0) = p0;
    K_GSF(0xAE4) = PPC_FRSP(x);
    K_GSF(0xAE8) = p2;
    r = HSD_Rand();
    q = (u32)((s32)((r & 0xFFFF) * 0xB4) / 0x10000);  /* srawi 16 + addze */
    ang = 0u - K_U32(c, 0x1B0);
    K_GSF(0xAF0) = lbl_8027A48C.v;
    K_GSF(0xAF8) = lbl_8027A48C.v;
    K_GSU(0x460) = K_PCU(1);                          /* lfs f31 / stfs f31: bits */
    ang += (u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A488.v, (f32)(s32)q));
    K_GSU(0x60) = 0;
    K_GSU(0x58) = 0x1A;
    K_GSF(0xAF4) = PPC_FMULS(lbl_8027A490.v, (f32)(s32)ang);
    TskSendMsgTOT(0x10, 0x800, 1);
    K_GSU(0x864) = j;
    K_GSU(0x88) = 3;
    K_GSU(0x64) = 1;
    x = fn_800E413C(s, lbl_8027A478.v, lbl_8027A47C.v);
    K_GSF(0xAF0) = x;
    K_GSF(0xAF4) = x;
    K_GSF(0xAF8) = x;
    K_GSU(0x8C) = prev;
    K_GSU(0x58) = 4;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 2;
}

/* RKO (12/10/26 22:05) — T5.63 (8010a): fn_80112524, desde el asm: manejador de lbl_80212868 (0x2A/00; primera llamada
 * desde seq_opcode_group_2A+0x584, 472 como stub), evento 9: personaje b (sin b, GameState +0x888 / +0x88C), +0x864 =
 * matriz del hueco pc[0] (fn_80114B0C, alt = -1), d = |objeto de cámara (lbl_802261D8+0x221C → +0x40) +0xE4… − su
 * traslación| (PSVECMag del vector de la pila); +0xAF0/+0xAF4/+0xAF8 = pc[2] o, si pc[2] ≤ 0, d/70 con mínimo 0.75;
 * +0xB00/+0xB04/+0xB08 = pc[3] o, si pc[3] ≤ 0, 20/d con mínimo 0.25 (fcmpo + cror: con NaN no se cambia); +0x64 =
 * pc[1], +0xB10… = pc[4..6] (lfs/stfs: bits), +0x860 = dueño, +0x58 = 9 y mensaje 0x800. Sigue en pc + 7. */
extern gf32 lbl_8027A4F4;               /* 70.0 */
extern gf32 lbl_8027A4F8;               /* 0.75 */
extern gf32 lbl_8027A4FC;               /* 20.0 */
extern gf32 lbl_8027A500;               /* 0.25 */
f32 PSVECMag(const void* v);
unsigned int* fn_80112524(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_80112524(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 owner, j, o;
    u8* a;
    gf32 d[3];   /* sp+0x8 */
    f32 mag, s;

    (void)seq;
    if (b != NULL) {
        a = DP(u8, K_U32(b, 0x114));
        owner = GADDR(b);
    } else {
        a = DP(u8, K_GSU(0x888));
        owner = K_GSU(0x88C);
    }
    j = GA_RAW(fn_80114B0C(a, DP(void, K_U32(a, 0x3C)), (s32)K_PCU(0), -1));
    K_GSU(0x864) = j;
    o = K_U32(DP(u8, K_U32(lbl_802261D8, 0x221C)), 0x40);
    d[0].v = PPC_FSUBS(DP(gf32, o + 0xE4)->v, DP(gf32, j + 0xC)->v);
    d[1].v = PPC_FSUBS(DP(gf32, o + 0xE8)->v, DP(gf32, j + 0x1C)->v);
    d[2].v = PPC_FSUBS(DP(gf32, o + 0xEC)->v, DP(gf32, j + 0x2C)->v);
    mag = PSVECMag((void*)d);
    s = K_PCF(2);
    if (s <= lbl_8027A48C.v) {
        s = PPC_FDIVS(mag, lbl_8027A4F4.v);
        if (s <= lbl_8027A4F8.v) s = lbl_8027A4F8.v;
    }
    K_GSF(0xAF0) = s;
    K_GSF(0xAF4) = s;
    K_GSF(0xAF8) = s;
    s = K_PCF(3);
    if (s <= lbl_8027A48C.v) {
        s = PPC_FDIVS(lbl_8027A4FC.v, mag);
        if (s <= lbl_8027A500.v) s = lbl_8027A500.v;
    }
    K_GSF(0xB00) = s;
    K_GSF(0xB04) = s;
    K_GSF(0xB08) = s;
    K_GSU(0x64) = K_PCU(1);
    K_GSU(0xB10) = K_PCU(4);
    K_GSU(0xB14) = K_PCU(5);
    K_GSU(0xB18) = K_PCU(6);
    K_GSU(0x860) = owner;
    K_GSU(0x58) = 9;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}

/* RKO (12/10/26 22:05) — T5.63 (8010a): show_atk_hit_gfx, desde el asm (la llama damage_stuff de battle.c, 79 veces como
 * stub): salvo con 0x40 en c+0x130, matriz de traslación a v en GameState +0x960 (identidad · traslación, PSMTXConcat en
 * la pila; +0x864 = su dirección), +0x464 = d/15 limitado a [0.5, 2] (fcmpo + bge/ble: con NaN no se limita), +0x468 =
 * +0x464 · 2.5, +0x46C = −(d/2.5), +0x64 = −c+0x2B8, +0x68 = −c+0x2C0, +0x6C = 0, +0x860 = c, +0x54 = 0, +0x58 = 1 y
 * mensaje 0x800. Con k != 0 y c+0x888 != −1, además, el temblor de pantalla (fn_800878EC ×4, fn_80087A28,
 * fn_80087A3C) y fn_801130D0(c, v, 0x14, 0, 0), como fn_8011376C. */
extern gf32 lbl_8027A4A0;               /* 15.0 */
void show_atk_hit_gfx(void* c, void* v, s32 d, s32 k);

void show_atk_hit_gfx(void* cp, void* vp, s32 d, s32 k) {
    u8* c = (u8*)cp;
    gf32* v = (gf32*)vp;
    gf32 m8[12], m38[12];   /* sp+0x8 y sp+0x38 */
    f32 s;

    if (K_U32(c, 0x130) & 0x40) return;
    PSMTXIdentity((f32*)m38);
    PSMTXTrans((f32*)m8, v[0].v, v[1].v, v[2].v);
    PSMTXConcat((f32*)m8, (f32*)m38, (f32*)m38);
    PSMTXCopy((f32*)m38, (f32*)(lbl_8022342C + 0x960));
    s = PPC_FDIVS((f32)d, lbl_8027A4A0.v);
    K_GSU(0x864) = GADDR(lbl_8022342C + 0x960);
    if (s < lbl_8027A4A4.v)
        s = lbl_8027A4A4.v;
    else if (s > lbl_8027A4A8.v)
        s = lbl_8027A4A8.v;
    K_GSF(0x464) = s;
    K_GSF(0x468) = PPC_FMULS(s, lbl_8027A4AC.v);
    K_GSU(0x64) = 0u - K_U32(c, 0x2B8);
    K_GSU(0x68) = 0u - K_U32(c, 0x2C0);
    K_GSU(0x6C) = 0;
    K_GSF(0x46C) = -PPC_FDIVS((f32)d, lbl_8027A4AC.v);
    K_GSU(0x860) = GADDR(c);
    K_GSU(0x54) = 0;
    K_GSU(0x58) = 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    if (k == 0) return;
    if (K_S32(c, 0x888) == -1) return;
    fn_800878EC(2, lbl_8027A48C.v, lbl_8027A48C.v, lbl_8027A48C.v);
    fn_800878EC(3, lbl_8027A570.v, lbl_8027A570.v, lbl_8027A48C.v);
    fn_800878EC(0, lbl_8027A574.v, lbl_8027A574.v, lbl_8027A48C.v);
    fn_800878EC(1, lbl_8027A578.v, lbl_8027A578.v, lbl_8027A48C.v);
    fn_80087A28(0x14);
    fn_80087A3C(0, 0x38);
    fn_801130D0(c, vp, 0x14, lbl_8027A48C.v, lbl_8027A48C.v);
}

/* RKO (14/10/26 19:13) — T5.64 (estela): slow_slice_hit_gfx, desde el asm (la llama damage_stuff de battle.c; 19 veces
 * como stub en la ejecución larga de T5.63). Como show_atk_hit_gfx con el evento 8: salvo con 0x40 en c+0x130, matriz de
 * traslación a v en GameState +0x960 (identidad · traslación, PSMTXConcat en la pila; +0x864 = su dirección),
 * +0xAF0/+0xAF4/+0xAF8 = d/14 limitado a [1, 2] (fcmpo + bge/ble: con NaN no se limita), +0x64 = −c+0x2B8, +0x68 =
 * −c+0x2C0, +0x6C = 0, +0x860 = c, +0x54 = 0, +0x58 = 8 y mensaje 0x800. Con c+0x888 != −1, además, el temblor de
 * pantalla (fn_800878EC ×4, fn_80087A28, fn_80087A3C) y fn_801130D0(c, v, 0x14, 0, 0); no tiene el k de show_atk_hit_gfx. */
void slow_slice_hit_gfx(void* c, void* v, s32 d);

void slow_slice_hit_gfx(void* cp, void* vp, s32 d) {
    u8* c = (u8*)cp;
    gf32* v = (gf32*)vp;
    gf32 m8[12], m38[12];   /* sp+0x8 y sp+0x38 */
    f32 s;

    if (K_U32(c, 0x130) & 0x40) return;
    PSMTXIdentity((f32*)m38);
    PSMTXTrans((f32*)m8, v[0].v, v[1].v, v[2].v);
    PSMTXConcat((f32*)m8, (f32*)m38, (f32*)m38);
    PSMTXCopy((f32*)m38, (f32*)(lbl_8022342C + 0x960));
    K_GSU(0x864) = GADDR(lbl_8022342C + 0x960);
    s = PPC_FDIVS((f32)d, lbl_8027A4C4.v);
    if (s < lbl_8027A4B4.v)
        s = lbl_8027A4B4.v;
    else if (s > lbl_8027A4A8.v)
        s = lbl_8027A4A8.v;
    K_GSF(0xAF0) = s;
    K_GSF(0xAF4) = s;
    K_GSF(0xAF8) = s;
    K_GSU(0x64) = 0u - K_U32(c, 0x2B8);
    K_GSU(0x6C) = 0;
    K_GSU(0x68) = 0u - K_U32(c, 0x2C0);
    K_GSU(0x860) = GADDR(c);
    K_GSU(0x54) = 0;
    K_GSU(0x58) = 8;
    TskSendMsgTOT(0x10, 0x800, 1);
    if (K_S32(c, 0x888) == -1) return;
    fn_800878EC(2, lbl_8027A48C.v, lbl_8027A48C.v, lbl_8027A48C.v);
    fn_800878EC(3, lbl_8027A570.v, lbl_8027A570.v, lbl_8027A48C.v);
    fn_800878EC(0, lbl_8027A574.v, lbl_8027A574.v, lbl_8027A48C.v);
    fn_800878EC(1, lbl_8027A578.v, lbl_8027A578.v, lbl_8027A48C.v);
    fn_80087A28(0x14);
    fn_80087A3C(0, 0x38);
    fn_801130D0(c, vp, 0x14, lbl_8027A48C.v, lbl_8027A48C.v);
}

#undef K_GSU
#undef K_GSF
#undef K_PCU
#undef K_PCF
#undef K_U32
#undef K_S32

/* RKO (12/10/26 22:28) — T5.63 (8010a): estela de un proyectil, desde el asm: fn_8010F304 la crea (la llama fn_801083D0
 * de eft_proj.c con k = 0; 127 llamadas como stub en la ejecución larga de T5.62) con el esquema de las burbujas: una
 * tarea del pool lbl_802773E0 (fn_80014F24, prioridad 0x10, fn_8010EF74) y un GObj 0x8000 (p_link 0x1E; dibujo
 * fn_8010EC40 en gx_link 0x19) que la lleva como datos de usuario (tipo 0x70) con fn_8010DAF4 como liberador: devuelve
 * a lbl_80222BA8 el búfer de puntos (+0x3C) y la tarea a su pool (TskFree). Solo con el bit 0x8 de lbl_802233A8+4.
 * Tarea T (0x54 B): +0 flags (d[0]), +4 estado, +8 GObj, +0xC el +0xC8 del proyectil, +0x10 proyectil, +0x14 avisos
 * (fn_801083B0), +0x18/+0x1C/+0x20 = d[6..8] (cuentas), +0x24 color (4 B de d+0x14), +0x28 alfa (1.0), +0x2C ancho =
 * frsp(0.1 · d[4] · 0.5) en doble, +0x30 = d[1] nodos, +0x34 = d[2] · d[3] puntos por nodo, +0x38 = d[3] pasos, +0x3C
 * búfer de F_LoadMalloc (+0x30 · (0x3C + 0xC · +0x34) B, a 0), +0x40 centinela {1, primero, último} y +0x4C/+0x50
 * índice y número de puntos. Nodo (0x3C B + los puntos): +0 T, +4 enlace {nodo, siguiente, anterior} que se añade tras
 * el último, +0x10 matriz (+0x44) del JObj del hueco d[9 + i] del modelo del proyectil (+0xD8 → +0x3C; sin mirar NULL),
 * +0x14/+0x20 punto actual y anterior, +0x2C desplazamiento local, +0x38 sus puntos.
 * fn_8010EF74 (tarea): mensaje 1 → 0xF0; 0x800 → 0xF0 con GameState +0x58 = 0x3E9 (salvo 0x200 en +0); los avisos de
 * +0x14 (0x6 antes del estado 0x1F: reinicia la cuenta +0x1C y pasa a 0xF0, 0x1F o 0x29; 0x1 → 0xF0) se consumen. Sin
 * mensaje y fuera de 0xF0/0xF1 no avanza en pausa, con el bit 0 del modelo del proyectil (+0xD8 → +0) ni con 0x20 en su
 * +0x9C. Estados: 0 (puntos iniciales) → 0xB (sigue al JObj +0x18 frames) → 0x15 (estela con fn_8010ED20 durante +0x1C
 * frames; luego 0x1F con 0x10000 en +0, si no 0x29) o 0x16 (sin fin); 0x1F y 0x29: alfa = +0x1C/+0x20 hasta 0; 0xF0 →
 * 0xF1: borra el GObj (el liberador devuelve T, que el asm sigue escribiendo), +0x1F8 del proyectil = 0, -1 y devuelve 1.
 * fn_8010ED20: por nodo (del último al primero por +8), P = matriz · +0x2C (PSMTXMultVec en la pila) y +0x38 puntos de la
 * B-spline cuadrática (0.5·u², 0.5 + u·s, 0.5·s² con s = k/+0x38) entre el anterior, el actual y P en el anillo de
 * +0x34 (índice desde +0x4C, módulo con divw), luego P; anterior = actual y actual = P. Al final +0x4C = índice y +0x50 =
 * min(cuenta, +0x34), los del último nodo (cada nodo empieza en los mismos). Con la lista vacía el asm guarda el r4 y r5
 * del llamador, que desde fn_8010EF74 (su único llamador) son +0x10 y el estado de T: aquí se leen de ahí. */
#include "guest/ppcint.h"
extern u8 lbl_802233A8[];           /* MenuCursor: +0x4 flags de depuración (0x8: estelas) */
extern gf32 lbl_8027A410;           /* 0.0 */
extern gf32 lbl_8027A414;           /* 1.0 */
extern gf32 lbl_8027A430;           /* 0.5 */
extern gf64 lbl_8027A438;           /* 0.1 */
extern gf64 lbl_8027A440;           /* 0.5 */
struct HSD_GObj;
struct HSD_GObj* fn_801D7D88(u16 classifier, u8 p_link, u8 priority);
void fn_801D8520(struct HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(struct HSD_GObj* gobj, u8 kind, void* remove, void* data);
void fn_801D7E68(struct HSD_GObj* gobj);
void* fn_80014F24(int prio, void* fn, void* pool);
void TskFree(void* data);
void* F_LoadMalloc(void* pool, u32 size);
#include <string.h>
void fn_8010EC40(void* gobj, int pass);          /* dibujo de la estela (T5.64, más abajo) */
void fn_8010DAF4(void* t);
void fn_8010ED20(void* t);
s32 fn_8010EF74(void* t, int msg);
void* fn_8010F304(void* proj, void* data);

#define K_U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define K_S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define K_F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define KA_U32(a) (DP(gu32, (a))->v)
#define KA_S32(a) (DP(gs32, (a))->v)
#define KA_F32(a) (DP(gf32, (a))->v)

void fn_8010DAF4(void* t) {
    SLIB_M_Free(GADDR(lbl_80222BA8), GP_RAW(void, K_U32(t, 0x3C)));
    TskFree(t);
}

void fn_8010ED20(void* tp) {
    u8* t = (u8*)tp;
    u32 l = K_U32(t, 0x48);
    u32 n;
    u32 i4 = K_U32(t, 0x10), i5 = K_U32(t, 0x4);   /* lista vacía: el r4/r5 de fn_8010EF74 */

    while ((n = KA_U32(l)) != 1) {
        gf32 p[3];   /* sp+0x2C */
        f32 step, s;
        s32 k;
        u32 e;

        PSMTXMultVec(DP(f32, KA_U32(n + 0x10)), DP(void, n + 0x2C), (void*)p);
        k = 0;
        i4 = K_U32(t, 0x4C);
        i5 = K_U32(t, 0x50);
        step = PPC_FDIVS(lbl_8027A414.v, (f32)K_S32(t, 0x38));
        s = lbl_8027A410.v;
        while (k < K_S32(t, 0x38)) {
            f32 u = PPC_FSUBS(lbl_8027A414.v, s);
            f32 s2 = PPC_FMULS(s, s);
            f32 u2, w0, w1, w2, x, y, z;

            e = KA_U32(n + 0x38) + i4 * 0xC;
            u2 = PPC_FMULS(u, u);
            w1 = PPC_FMADDS(u, s, lbl_8027A430.v);
            w2 = PPC_FMULS(s2, lbl_8027A430.v);
            w0 = PPC_FMULS(u2, lbl_8027A430.v);
            x = PPC_FADDS(PPC_FADDS(PPC_FMULS(KA_F32(n + 0x20), w0), PPC_FMULS(KA_F32(n + 0x14), w1)),
                          PPC_FMULS(p[0].v, w2));
            y = PPC_FADDS(PPC_FADDS(PPC_FMULS(KA_F32(n + 0x24), w0), PPC_FMULS(KA_F32(n + 0x18), w1)),
                          PPC_FMULS(p[1].v, w2));
            z = PPC_FADDS(PPC_FADDS(PPC_FMULS(KA_F32(n + 0x28), w0), PPC_FMULS(KA_F32(n + 0x1C), w1)),
                          PPC_FMULS(p[2].v, w2));
            i4++;
            i5++;
            k++;
            KA_F32(e) = x;
            KA_F32(e + 4) = y;
            KA_F32(e + 8) = z;
            s = PPC_FADDS(s, step);
            i4 = (u32)PPC_MODW((s32)i4, K_S32(t, 0x34));   /* divw + mullw + subf */
        }
        e = KA_U32(n + 0x38) + i4 * 0xC;
        KA_U32(e) = ((gu32*)p)[0].v;                     /* lfs/stfs: bits */
        KA_U32(e + 4) = ((gu32*)p)[1].v;
        KA_U32(e + 8) = ((gu32*)p)[2].v;
        KA_U32(n + 0x20) = KA_U32(n + 0x14);
        KA_U32(n + 0x24) = KA_U32(n + 0x18);
        KA_U32(n + 0x28) = KA_U32(n + 0x1C);
        KA_U32(n + 0x14) = ((gu32*)p)[0].v;
        KA_U32(n + 0x18) = ((gu32*)p)[1].v;
        KA_U32(n + 0x1C) = ((gu32*)p)[2].v;
        l = KA_U32(l + 8);
    }
    K_U32(t, 0x4C) = i4;
    if ((s32)i5 > K_S32(t, 0x34))
        K_U32(t, 0x50) = K_U32(t, 0x34);
    else
        K_U32(t, 0x50) = i5;
}

s32 fn_8010EF74(void* tp, int msg) {
    u8* t = (u8*)tp;
    s32 ret = 0;
    s32 st;
    u32 l, n;

    if (msg != 0) {
        if (msg & 1) {
            K_S32(t, 0x4) = 0xF0;
            return 1;
        }
        if ((msg & 0x800) && !(K_U32(t, 0x0) & 0x200) && ((gs32*)(lbl_8022342C + 0x58))->v == 0x3E9) {
            K_S32(t, 0x4) = 0xF0;
            return 1;
        }
        return 0;
    }
    if (K_U32(t, 0x14) != 0) {
        if ((K_U32(t, 0x14) & 6) && K_S32(t, 0x4) < 0x1F) {
            K_U32(t, 0x1C) = K_U32(t, 0x20);
            if (K_S32(t, 0x1C) <= 0)
                K_S32(t, 0x4) = 0xF0;
            else if (K_U32(t, 0x14) & 4)
                K_S32(t, 0x4) = 0x1F;
            else
                K_S32(t, 0x4) = 0x29;
        }
        if (K_U32(t, 0x14) & 1) K_S32(t, 0x4) = 0xF0;
        K_U32(t, 0x14) = 0;
    }
    st = K_S32(t, 0x4);
    if (st >= 0xF2 || st < 0xF0) {
        u32 p;

        if (lbl_80222FB0.value != 0) return 0;
        p = K_U32(t, 0x10);
        if (KA_U32(KA_U32(p + 0xD8)) & 1) return 0;
        if (KA_U32(p + 0x9C) & 0x20) return 0;
    }
    switch (st) {
    case 0:
        for (l = K_U32(t, 0x48); (n = KA_U32(l)) != 1; l = KA_U32(l + 8)) {
            PSMTXMultVec(DP(f32, KA_U32(n + 0x10)), DP(void, n + 0x2C), DP(void, n + 0x14));
            PSMTXMultVec(DP(f32, KA_U32(n + 0x10)), DP(void, n + 0x2C), DP(void, n + 0x20));
        }
        K_S32(t, 0x4) = 0xB;
        /* fallthrough */
    case 0xB:
        for (l = K_U32(t, 0x48); (n = KA_U32(l)) != 1; l = KA_U32(l + 8)) {
            KA_U32(n + 0x20) = KA_U32(n + 0x14);
            KA_U32(n + 0x24) = KA_U32(n + 0x18);
            KA_U32(n + 0x28) = KA_U32(n + 0x1C);
            PSMTXMultVec(DP(f32, KA_U32(n + 0x10)), DP(void, n + 0x2C), DP(void, n + 0x14));
        }
        K_U32(t, 0x18) = K_U32(t, 0x18) - 1;            /* subic. en 32 bits */
        if (K_S32(t, 0x18) > 0) break;
        K_U32(t, 0x4C) = 0;
        if (K_S32(t, 0x1C) > 0)
            K_S32(t, 0x4) = 0x15;
        else
            K_S32(t, 0x4) = 0x16;
        break;
    case 0x15:
        fn_8010ED20(t);
        K_U32(t, 0x1C) = K_U32(t, 0x1C) - 1;
        if (K_S32(t, 0x1C) > 0) break;
        K_U32(t, 0x1C) = K_U32(t, 0x20);
        if (K_S32(t, 0x1C) <= 0)
            K_S32(t, 0x4) = 0xF0;
        else if (K_U32(t, 0x0) & 0x10000)
            K_S32(t, 0x4) = 0x1F;
        else
            K_S32(t, 0x4) = 0x29;
        break;
    case 0x16:
        fn_8010ED20(t);
        break;
    case 0x1F:
        fn_8010ED20(t);
        /* fallthrough */
    case 0x29:
        K_F32(t, 0x28) = PPC_FDIVS((f32)K_S32(t, 0x1C), (f32)K_S32(t, 0x20));
        K_U32(t, 0x1C) = K_U32(t, 0x1C) - 1;
        if (K_S32(t, 0x1C) > 0) break;
        K_S32(t, 0x4) = 0xF0;
        break;
    case 0xF0:
        K_S32(t, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(struct HSD_GObj, K_U32(t, 0x8)));
        KA_U32(K_U32(t, 0x10) + 0x1F8) = 0;
        ret = 1;
        K_S32(t, 0x4) = -1;
        break;
    default:
        break;
    }
    return ret;
}

void* fn_8010F304(void* proj, void* data) {
    u8* p = (u8*)proj;
    u8* d = (u8*)data;
    u8* t;
    struct HSD_GObj* g;
    u32 size, buf, sent, dp;
    s32 i;

    if (!(((gu32*)(lbl_802233A8 + 0x4))->v & 0x8)) return NULL;
    t = (u8*)fn_80014F24(0x10, GFNP(fn_8010EF74), DP(void, lbl_802773E0.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_8010EC40), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_8010DAF4), t);
    memset(t, 0, 0x54);
    sent = GADDR(t + 0x40);
    K_U32(t, 0x40) = 1;
    K_U32(t, 0x44) = sent;
    K_U32(t, 0x48) = sent;
    K_U32(t, 0x0) = K_U32(d, 0x0);
    K_U32(t, 0x4) = 0;
    K_U32(t, 0xC) = K_U32(p, 0xC8);
    K_U32(t, 0x8) = GADDR(g);
    K_U32(t, 0x10) = GADDR(p);
    K_U32(t, 0x30) = K_U32(d, 0x4);
    K_U32(t, 0x38) = K_U32(d, 0xC);
    K_U32(t, 0x34) = K_U32(d, 0x8) * K_U32(t, 0x38);    /* mullw */
    K_F32(t, 0x2C) = PPC_FRSP((lbl_8027A438.v * (f64)K_F32(d, 0x10)) * lbl_8027A440.v);
    K_F32(t, 0x28) = lbl_8027A414.v;
    K_U32(t, 0x18) = K_U32(d, 0x18);
    K_U32(t, 0x1C) = K_U32(d, 0x1C);
    K_U32(t, 0x20) = K_U32(d, 0x20);
    t[0x24] = d[0x14];
    t[0x25] = d[0x15];
    t[0x26] = d[0x16];
    t[0x27] = d[0x17];
    size = K_U32(t, 0x30) * (K_U32(t, 0x34) * 0xC + 0x3C);
    buf = GA_RAW(F_LoadMalloc(lbl_80222BA8, size));
    memset(DP(void, buf), 0, size);
    K_U32(t, 0x3C) = buf;
    dp = GADDR(d);
    for (i = 0; i < K_S32(t, 0x30); i++) {
        u32 n = buf, ent = n + 0x3C;

        KA_U32(n + 0x38) = ent;
        buf = ent + K_U32(t, 0x34) * 0xC;
        KA_U32(n + 0x10) = KA_U32(KA_U32(KA_U32(GADDR(p) + 0xD8) + 0x3C) + KA_U32(dp + 0x24) * 0xB4 + 0xA8) + 0x44;
        dp += 4;
        KA_U32(n + 0x0) = GADDR(t);
        KA_U32(K_U32(t, 0x48) + 4) = n + 4;
        KA_U32(n + 0x4) = n;
        KA_U32(n + 0x8) = sent;
        KA_U32(n + 0xC) = K_U32(t, 0x48);
        K_U32(t, 0x48) = n + 4;
    }
    return t;
}

/* RKO (14/10/26 19:13) — T5.64 (estela): el dibujo de la estela de fn_8010F304, desde el asm (fn_8010EC40 era un stub con
 * 14 241 llamadas en la ejecución larga de T5.63).
 * fn_8010EC40 (GObj, pase), callback de dibujo del GObj (gx_link 0x19): T = GObj +0x2C (se lee antes de mirar el pase) y
 * la cámara de HSD_CObjGetCurrent (se pide siempre). Solo en el pase 2, con la estela en marcha (T+0x4 ≥ 0x15), algún
 * punto (T+0x50 ≥ 1) y sin el bit 0 del modelo del proyectil (+0x10 → +0xD8 → +0): estado de GX (fn_8010EA6C), VAT 0 =
 * posición f32 xyz y color RGBA8 directos, la estela (fn_8010DB34), culling 2 y HSD_StateInvalidate(-1).
 * fn_8010EA6C (cámara, T): un canal de color sin luz (ambiente 0x80808040 y material blanco), z con prueba y sin escritura,
 * mezcla 3/4/3 (resta) con el bit 0x8 de T+0 y 1/4/1 sin él, una etapa de TEV que pasa el color del vértice, sin prueba de
 * alfa, solo color, la matriz de vista de la cámara en la 0, sin culling y sin niebla.
 * fn_8010DB34 (cámara, T): dirección de vista u = normal(ojo − interés) (WObj +0x24/+0x28; posición en +0xC). Parejas por
 * nodo: n = T+0x50 desde el índice 0 del anillo (+0x34 puntos), o, con el anillo lleno (+0x50 ≥ +0x34), n − 1 desde
 * (+0x4C + 1) mod +0x34 (divw). Por nodo (del último al primero, por +8 del enlace), una tira de triángulos (0x98, 6
 * vértices) por pareja de puntos seguidos p (actual) y q (siguiente): m = normal(normal(p − q) × u), bordes A = q + m·w y
 * B = q − m·w, con w = +0x2C/(n+1) que crece +0x2C/(n+1) por pareja; vértices: A anterior, A, p, q, B anterior y B (los
 * anteriores empiezan en el primer punto, sin ancho). Tras la lista, con el último p del último nodo recorrido (el primero),
 * un remate de triángulos (0x90, 6 vértices) hasta la punta p + normal(p − punto anterior)·+0x2C. normal(v) = v/|v| con
 * PSVECMag; con |v| = 0 (fcmpu + beq; con NaN se divide), antes v.x += 1e-5 y otra vez PSVECMag.
 * Color: sin el bit 0x8, el RGB de T+0x24 en todos los vértices, alfa 0 en los bordes y en p/q fctiwz de a, que empieza en
 * 0 (p de la primera pareja) y sube (T+0x27 · T+0x28)/(n+1) por pareja. Con el bit 0x8, bordes negros con alfa 0 y en p/q
 * el color T+0x24 escalado por a (fn_800E417C, de code_800d9434.c; pasos de T+0x28/(n+1)) con alfa 0.
 * Con la lista vacía, el asm usaría el r28/r31/f23 del llamador (r31 = T desde fn_8010EC40, su único llamador), su borde A
 * anterior sería ojo − interés (sp+0x44) y el B, pila sin escribir, y leería los puntos en el entero T+0x38 (los pasos): la
 * consola fallaría; aquí se toman T, índice 0, alfa 0, ese A y B = 0, y el DP aborta. Con n = 0 y el bit 0x8, el color del
 * remate sería la pila sin escribir: aquí 0. Sumas, restas y productos con el orden de frA. */
#include "sysdolphin/initialize.h"      /* GXColor */
void GXSetNumChans(u8 n);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetChanAmbColor(s32 chan, GXColor color);
void GXSetChanMatColor(s32 chan, GXColor color);
void GXSetZMode(u8 enable, int func, u8 update);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetNumTexGens(u8 n);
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
void GXSetCullMode(s32 mode);
void GXClearVtxDesc(void);
void HSD_StateInvalidate(int what);
void fog_disable(void);
void fn_800E417C(u8* out, const u8* col, f32 s);   /* code_800d9434.c: out[i] = fctiwz(col[i] · s) */
void fn_8010EA6C(void* cobj, void* t);
void fn_8010DB34(void* cobj, void* t);
extern const GXColor lbl_8027A408;      /* 0x80808040 */
extern const GXColor lbl_8027A40C;      /* 0xFFFFFFFF */
extern gf32 lbl_8027A418;               /* 1e-5 */

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void str_fifo_u8(u8 v) { gxfifo_u8(v); }
static void str_fifo_f32(f32 v) { gxfifo_f32(v); }

/* un vértice: posición y color RGBA8 */
static void str_vtx(f32 x, f32 y, f32 z, u8 r, u8 g, u8 b, u8 a) {
    str_fifo_f32(x);
    str_fifo_f32(y);
    str_fifo_f32(z);
    str_fifo_u8(r);
    str_fifo_u8(g);
    str_fifo_u8(b);
    str_fifo_u8(a);
}

/* o = v/|v| (v en la pila, para PSVECMag; o puede ser v); con |v| = 0, antes v.x += 1e-5 y otra vez PSVECMag */
static void str_norm(gf32* v, gf32* o) {
    f32 m = PSVECMag((void*)v);
    f32 q;

    if (lbl_8027A410.v == m) {   /* fcmpu + beq: con NaN se divide */
        v[0].v = PPC_FADDS(v[0].v, lbl_8027A418.v);
        m = PSVECMag((void*)v);
    }
    q = PPC_FDIVS(lbl_8027A414.v, m);
    o[0].v = PPC_FMULS(v[0].v, q);
    o[1].v = PPC_FMULS(v[1].v, q);
    o[2].v = PPC_FMULS(v[2].v, q);
}

void fn_8010DB34(void* cobj, void* tp) {
    u8* t = (u8*)tp;
    u8* eye = DP(u8, K_U32(cobj, 0x24));
    u8* itr = DP(u8, K_U32(cobj, 0x28));
    u32 tint = K_U32(t, 0x0) & 8;
    gf32 u[3], d[3], m[3];                              /* sp+0x5C, sp+0x14 y sp+0x50 */
    gf32 pa[3], pb[3];                                  /* bordes A y B anteriores: sp+0x44 y sp+0x2C */
    u8 c0[4] = {0, 0, 0, 0}, c1[4] = {0, 0, 0, 0};      /* sp+0xC y sp+0x8 (fn_800E417C) */
    u8 cr = 0, cg = 0, cb = 0;
    u32 l, node, nd, pp, pq;
    s32 cnt, ring, n, i0, i1, cur, nx, k;
    f32 nf, wstep, astep, w, a, ap;

    d[0].v = PPC_FSUBS(K_F32(eye, 0xC), K_F32(itr, 0xC));
    d[1].v = PPC_FSUBS(K_F32(eye, 0x10), K_F32(itr, 0x10));
    d[2].v = PPC_FSUBS(K_F32(eye, 0x14), K_F32(itr, 0x14));
    str_norm(d, u);
    cnt = K_S32(t, 0x50);
    ring = K_S32(t, 0x34);
    if (cnt >= ring) {
        n = (s32)((u32)cnt - 1);
        i0 = PPC_MODW((s32)(K_U32(t, 0x4C) + 1), ring);
    } else {
        i0 = 0;
        n = cnt;
    }
    i1 = PPC_MODW((s32)((u32)i0 + 1), ring);
    nf = (f32)(s32)((u32)n + 1);
    wstep = PPC_FDIVS(K_F32(t, 0x2C), nf);
    if (tint) {
        astep = PPC_FDIVS(K_F32(t, 0x28), nf);
    } else {
        cr = t[0x24];
        cg = t[0x25];
        cb = t[0x26];
        astep = PPC_FDIVS(PPC_FMULS((f32)t[0x27], K_F32(t, 0x28)), nf);
    }
    memcpy(pa, d, sizeof(pa));  /* lista vacía: sp+0x44 aún con ojo − interés, … */
    for (k = 0; k < 3; k++) pb[k].v = lbl_8027A410.v;   /* … sp+0x2C sin escribir (aquí 0), … */
    nd = GADDR(t);              /* … el r31 de fn_8010EC40, … */
    cur = 0;                    /* … un r28 sin iniciar … */
    ap = lbl_8027A410.v;        /* … y su f23 */
    l = K_U32(t, 0x48);
    while ((node = KA_U32(l)) != 1) {
        w = wstep;
        a = astep;
        ap = lbl_8027A410.v;
        nd = node;
        cur = i0;
        nx = i1;
        pp = KA_U32(node + 0x38) + (u32)i0 * 0xC;
        for (k = 0; k < 3; k++) {                       /* lfs/stfs: bits */
            ((gu32*)pa)[k].v = KA_U32(pp + 4 * k);
            ((gu32*)pb)[k].v = KA_U32(pp + 4 * k);
        }
        for (k = 0; k < n; k++) {
            gf32 ea[3], eb[3];                          /* sp+0x38 y sp+0x20 */
            f32 x, y, z, nw;

            pq = KA_U32(node + 0x38) + (u32)nx * 0xC;
            pp = KA_U32(node + 0x38) + (u32)cur * 0xC;
            d[0].v = PPC_FSUBS(KA_F32(pp), KA_F32(pq));
            d[1].v = PPC_FSUBS(KA_F32(pp + 4), KA_F32(pq + 4));
            d[2].v = PPC_FSUBS(KA_F32(pp + 8), KA_F32(pq + 8));
            str_norm(d, d);
            x = d[0].v;
            y = d[1].v;
            z = d[2].v;
            d[0].v = PPC_FMSUBS(y, u[2].v, PPC_FMULS(z, u[1].v));
            d[1].v = PPC_FMSUBS(z, u[0].v, PPC_FMULS(x, u[2].v));
            d[2].v = PPC_FMSUBS(x, u[1].v, PPC_FMULS(y, u[0].v));
            str_norm(d, m);
            nw = -w;                                    /* fneg */
            pq = KA_U32(node + 0x38) + (u32)nx * 0xC;
            ea[0].v = PPC_FADDS(KA_F32(pq), PPC_FMULS(m[0].v, w));
            ea[1].v = PPC_FADDS(KA_F32(pq + 4), PPC_FMULS(m[1].v, w));
            ea[2].v = PPC_FADDS(KA_F32(pq + 8), PPC_FMULS(m[2].v, w));
            eb[0].v = PPC_FADDS(KA_F32(pq), PPC_FMULS(m[0].v, nw));
            eb[1].v = PPC_FADDS(KA_F32(pq + 4), PPC_FMULS(m[1].v, nw));
            eb[2].v = PPC_FADDS(KA_F32(pq + 8), PPC_FMULS(m[2].v, nw));
            if (tint) {
                fn_800E417C(c0, t + 0x24, ap);
                fn_800E417C(c1, t + 0x24, a);
            }
            GXBegin(0x98, 0, 6);
            pp = KA_U32(node + 0x38) + (u32)cur * 0xC;
            pq = KA_U32(node + 0x38) + (u32)nx * 0xC;
            if (tint) {
                str_vtx(pa[0].v, pa[1].v, pa[2].v, 0, 0, 0, 0);
                str_vtx(ea[0].v, ea[1].v, ea[2].v, 0, 0, 0, 0);
                str_vtx(KA_F32(pp), KA_F32(pp + 4), KA_F32(pp + 8), c0[0], c0[1], c0[2], 0);
                str_vtx(KA_F32(pq), KA_F32(pq + 4), KA_F32(pq + 8), c1[0], c1[1], c1[2], 0);
                str_vtx(pb[0].v, pb[1].v, pb[2].v, 0, 0, 0, 0);
                str_vtx(eb[0].v, eb[1].v, eb[2].v, 0, 0, 0, 0);
            } else {
                u8 a0 = (u8)PPC_FCTIWZ(ap), a1 = (u8)PPC_FCTIWZ(a);

                str_vtx(pa[0].v, pa[1].v, pa[2].v, cr, cg, cb, 0);
                str_vtx(ea[0].v, ea[1].v, ea[2].v, cr, cg, cb, 0);
                str_vtx(KA_F32(pp), KA_F32(pp + 4), KA_F32(pp + 8), cr, cg, cb, a0);
                str_vtx(KA_F32(pq), KA_F32(pq + 4), KA_F32(pq + 8), cr, cg, cb, a1);
                str_vtx(pb[0].v, pb[1].v, pb[2].v, cr, cg, cb, 0);
                str_vtx(eb[0].v, eb[1].v, eb[2].v, cr, cg, cb, 0);
            }
            ap = a;
            w = PPC_FADDS(w, wstep);
            a = PPC_FADDS(a, astep);
            cur = nx;
            nx = PPC_MODW((s32)((u32)nx + 1), K_S32(t, 0x34));
            memcpy(pa, ea, sizeof(pa));                 /* lfs/stfs: bits */
            memcpy(pb, eb, sizeof(pb));
        }
        l = KA_U32(l + 8);
    }
    /* remate: la punta, a +0x2C de p en la dirección (p − punto anterior) */
    {
        s32 pi = cur == 0 ? (s32)(K_U32(t, 0x50) - 1) : (s32)((u32)cur - 1);
        f32 wd;

        pq = KA_U32(nd + 0x38) + (u32)pi * 0xC;
        pp = KA_U32(nd + 0x38) + (u32)cur * 0xC;
        d[0].v = PPC_FSUBS(KA_F32(pp), KA_F32(pq));
        d[1].v = PPC_FSUBS(KA_F32(pp + 4), KA_F32(pq + 4));
        d[2].v = PPC_FSUBS(KA_F32(pp + 8), KA_F32(pq + 8));
        str_norm(d, d);
        wd = K_F32(t, 0x2C);
        d[0].v = PPC_FMULS(d[0].v, wd);
        d[1].v = PPC_FMULS(d[1].v, wd);
        d[2].v = PPC_FMULS(d[2].v, wd);
        pp = KA_U32(nd + 0x38) + (u32)cur * 0xC;
        d[0].v = PPC_FADDS(KA_F32(pp), d[0].v);
        d[1].v = PPC_FADDS(KA_F32(pp + 4), d[1].v);
        d[2].v = PPC_FADDS(KA_F32(pp + 8), d[2].v);
        GXBegin(0x90, 0, 6);
        pp = KA_U32(nd + 0x38) + (u32)cur * 0xC;
        if (tint) {
            str_vtx(pa[0].v, pa[1].v, pa[2].v, 0, 0, 0, 0);
            str_vtx(d[0].v, d[1].v, d[2].v, 0, 0, 0, 0);
            str_vtx(KA_F32(pp), KA_F32(pp + 4), KA_F32(pp + 8), c0[0], c0[1], c0[2], 0);
            str_vtx(pb[0].v, pb[1].v, pb[2].v, 0, 0, 0, 0);
            str_vtx(d[0].v, d[1].v, d[2].v, 0, 0, 0, 0);
            str_vtx(KA_F32(pp), KA_F32(pp + 4), KA_F32(pp + 8), c0[0], c0[1], c0[2], 0);
        } else {
            u8 a0 = (u8)PPC_FCTIWZ(ap);

            str_vtx(pa[0].v, pa[1].v, pa[2].v, cr, cg, cb, 0);
            str_vtx(d[0].v, d[1].v, d[2].v, cr, cg, cb, 0);
            str_vtx(KA_F32(pp), KA_F32(pp + 4), KA_F32(pp + 8), cr, cg, cb, a0);
            str_vtx(pb[0].v, pb[1].v, pb[2].v, cr, cg, cb, 0);
            str_vtx(d[0].v, d[1].v, d[2].v, cr, cg, cb, 0);
            str_vtx(KA_F32(pp), KA_F32(pp + 4), KA_F32(pp + 8), cr, cg, cb, a0);
        }
    }
}

void fn_8010EA6C(void* cobj, void* tp) {
    gf32 mtx[12];   /* sp+0x10 */

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027A408);
    GXSetChanMatColor(4, lbl_8027A40C);
    GXSetZMode(1, 1, 0);
    if (K_U32(tp, 0x0) & 8)
        GXSetBlendMode(3, 4, 3, 0);
    else
        GXSetBlendMode(1, 4, 1, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 0xC, 0xA, 0xF);
    GXSetTevAlphaIn(0, 7, 6, 5, 7);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    HSD_CObjGetViewingMtx(cobj, (f32(*)[4])(void*)mtx);
    GXLoadPosMtxImm((f32(*)[4])(void*)mtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fog_disable();
}

void fn_8010EC40(void* gobj, int pass) {
    u32 ta = K_U32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;

    if ((u32)pass != 2) return;
    t = DP(u8, ta);
    if (K_S32(t, 0x4) < 0x15) return;
    if (K_S32(t, 0x50) < 1) return;
    if (KA_U32(KA_U32(K_U32(t, 0x10) + 0xD8)) & 1) return;
    fn_8010EA6C(cobj, t);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    fn_8010DB34(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}
#undef KA_U32
#undef KA_S32
#undef KA_F32
#undef K_U32
#undef K_S32
#undef K_F32

/* RKO (13/10/26 06:26) — T5.63 (8010a): fn_8010C5EC, desde el asm (la llama 0x26/F9 de code_800bba48.c, 13 veces como
 * stub en la ejecución larga de T5.62): los proyectiles vivos de las otras listas (las de fn_8010CA24: +0x10 & 0x20, sin
 * los bits 0x1 ni 0x800 de +0x9C), ordenados por distancia en XZ (fn_8010C9A0) en las n entradas de dist (desde 1000)
 * y ang (desde 0). Con n ≤ 0 devuelve 0 sin tocar nada. Por proyectil, la primera k con d < dist[k] (fcmpo + bge: un
 * NaN no entra) recibe d y ang[k] = lbl_802773D4, tras el desplazamiento del asm, que copia HACIA DELANTE
 * (dist[j + 1] = dist[j] desde j = k hasta n − 2, lfs/stfs: bits), así que deja copias de la antigua dist[k] en todo el
 * tramo; los cuatro globales de fn_8010CA24 (lbl_802773D4/D0/CC/C8) se ponen con ese proyectil y *out = el proyectil.
 * Tras cada lista que no sea la propia (fn_801093B8(c)), si *out sigue a 0 devuelve 0; si no, devuelve cuántos
 * proyectiles insertó (puede pasar de n: el llamador lo recorta). */
#define K_U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
s32 fn_8010C5EC(void* c, void* out, gf32* dist, gf32* ang, s32 n);

s32 fn_8010C5EC(void* cp, void* outp, gf32* dist, gf32* ang, s32 n) {
    u8* c = (u8*)cp;
    gu32* out = (gu32*)outp;
    s32 own, cnt, i, k, j;

    if (n <= 0) return 0;
    own = fn_801093B8(c);
    out->v = 0;
    for (i = 0; i < n; i++) {
        dist[i].v = lbl_8027A3B8.v;
        ang[i].v = lbl_8027A2F0.v;
    }
    cnt = 0;
    for (i = 0; i < 5; i++) {
        u8* l;
        u32 o;

        if (i == own) continue;
        l = DP(u8, K_U32(get_projectiles(i), 0x8));
        while ((o = K_U32(l, 0x0)) != 1) {
            u8* p = DP(u8, o);
            u32 f9c;
            f32 d;

            if (!(K_U32(p, 0x10) & 0x20)) goto next;
            f9c = K_U32(p, 0x9C);
            if (f9c & 1) goto next;
            if (f9c & 0x800) goto next;
            d = fn_8010C9A0(c, p);
            for (k = 0; k < n; k++) {
                if (d < dist[k].v) {
                    gf32 a[3], b[3], v[3];   /* sp+0x14, sp+0x8 y sp+0x20 */
                    f32 h;

                    out->v = o;
                    p = DP(u8, out->v);
                    lbl_802773D4.v = PPC_FMULS(lbl_8027A390.v, (f32)(s32)(0u - K_U32(p, 0xF0)));
                    pj_pos(a, K_U32(c, 0x110));
                    pj_pos(b, K_U32(p, 0xD8));
                    v[0].v = PPC_FSUBS(b[0].v, a[0].v);
                    v[1].v = PPC_FSUBS(b[1].v, a[1].v);
                    v[2].v = PPC_FSUBS(b[2].v, a[2].v);
                    lbl_802773D0.v = PPC_FMULS(lbl_8027A390.v, (f32)fn_80042254(v));
                    h = PPC_FSUBS(b[1].v, fn_80062090());
                    lbl_802773CC.v = h;
                    if (h < lbl_8027A2F0.v) lbl_802773CC.v = lbl_8027A2F0.v;
                    lbl_802773C8.v = ((gs16*)(p + 0xC4))->v;        /* lha + sth */
                    for (j = k; j < n - 1; j++) {                    /* hacia delante, como el asm */
                        ((gu32*)dist)[j + 1].v = ((gu32*)dist)[j].v;
                        ((gu32*)ang)[j + 1].v = ((gu32*)ang)[j].v;
                    }
                    dist[k].v = d;
                    cnt++;
                    ((gu32*)ang)[k].v = ((gu32*)&lbl_802773D4)->v;  /* lfs/stfs: bits */
                    break;
                }
            }
        next:
            l = DP(u8, K_U32(l, 0x8));
        }
        if (out->v == 0) return 0;
    }
    return cnt;
}
#undef K_U32


/* RKO (13/10/26 06:39) — T5.63 (8010a): fn_801120E8, desde el asm: manejador de lbl_80212868 (0x2A/00; primera llamada
 * desde seq_opcode_group_2A+0x584, como fn_80112524), evento 1 (temblor al golpear, como show_atk_hit_gfx): +0x864 =
 * matriz del hueco pc[0] de b (con pc[0] < 0, uno al azar de los 15 de lbl_80203404; fn_80114B0C con alt = -1; b sin
 * mirar NULL), +0x464 = pc[3]/15 limitado a [0.5, 2] (fcmpo + bge/ble), +0x468 = +0x464 · 2.5 y +0x6C = pc[4]. Solo con
 * pc[4] = 1 o 2 sigue: +0x64 = pc[1]·16 y +0x68 = -pc[2]·16 (1), o +0x470 = pc[1]·16 y +0x474 = (0x8000 - pc[2]·16) en
 * radianes (2π/0x10000, lbl_8027A4BC) (2), con pc[1] < 0 azar 0..0xFFF y pc[2] < 0 azar 0..0x7FF; después +0x860 = b,
 * +0x58 = 1, +0x46C = -(pc[3]/2.5) y mensaje 0x800 a las tareas de prioridad 0x10. Sigue en pc + 5 siempre. */
#define K_U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define K_GSU(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define K_GSF(o) (((gf32*)(lbl_8022342C + (o)))->v)
#define K_PCU(n) (((gu32*)pc)[n].v)
extern gf32 lbl_8027A4BC;               /* 2π / 0x10000 */
unsigned int* fn_801120E8(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_801120E8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* c = (u8*)b;
    u8* a;
    u32 slot, x, y;
    s32 d, k;
    f32 s;

    (void)seq;
    slot = K_PCU(0);
    if ((s32)slot < 0) {
        u32 i = (u32)((s32)((HSD_Rand() & 0xFFFF) * 0xF) / 0x10000);

        slot = (u32)DP(gs16, GADDR(lbl_80203404) + (i << 1))->v;   /* lhax: con signo */
    }
    a = DP(u8, K_U32(c, 0x114));
    K_GSU(0x864) = GA_RAW(fn_80114B0C(a, DP(void, K_U32(a, 0x3C)), (s32)slot, -1));
    d = (s32)K_PCU(3);
    s = PPC_FDIVS((f32)d, lbl_8027A4A0.v);
    if (s < lbl_8027A4A4.v)
        s = lbl_8027A4A4.v;
    else if (s > lbl_8027A4A8.v)
        s = lbl_8027A4A8.v;
    K_GSF(0x464) = s;
    K_GSF(0x468) = PPC_FMULS(s, lbl_8027A4AC.v);
    k = (s32)K_PCU(4);
    K_GSU(0x6C) = (u32)k;
    if (k != 1 && k != 2) return pc + 5;
    x = K_PCU(1);
    if ((s32)x < 0) x = (u32)((s32)((HSD_Rand() << 12) & 0x0FFFF000) / 0x10000);   /* rlwinm 12,4,19 */
    y = K_PCU(2);
    if ((s32)y < 0) y = (u32)((s32)((HSD_Rand() << 11) & 0x07FFF800) / 0x10000);   /* rlwinm 11,5,20 */
    if (k == 1) {
        K_GSU(0x64) = x << 4;
        K_GSU(0x68) = 0u - (y << 4);
    } else {
        K_GSF(0x470) = PPC_FMULS(lbl_8027A4BC.v, (f32)(s32)(x << 4));
        K_GSF(0x474) = PPC_FMULS(lbl_8027A4BC.v, (f32)(s32)(0x8000u - (y << 4)));
    }
    K_GSU(0x860) = GADDR(c);
    K_GSU(0x58) = 1;
    K_GSF(0x46C) = -PPC_FDIVS((f32)d, lbl_8027A4AC.v);
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}
#undef K_U32
#undef K_GSU
#undef K_GSF
#undef K_PCU


/* RKO (14/10/26 19:40) — T5.64 (proyectiles, bloque para empalmar en code_8010a6ac.c antes del #endif final):
 * fn_8010C100, desde el asm. La alcanza fn_80144E14 (tipo 0x22 de lbl_80213490, code_80133afc.c) en cada frame del
 * estado 0xA: en stub devolvía 0 y el proyectil se quedaba quieto en 0xA para siempre. Recorrido del bloque w en
 * w+0x114 pasos (w+0x118 = el paso actual) según el modo w+0xEC: 0 lineal de w+0xF0 a w+0x108 (t = k/n); 1 acelerando
 * (t = k²/n², los dos cuadrados divididos por 2 —srawi— hasta que n² ≤ 0x40000); 2 frenando desde w+0x108 hacia
 * w+0xF0 (t = (n-k)²/n²); 3 Bézier cuadrática con control w+0xFC ((1-t)²·A + 2(1-t)t·C + t²·B, t = (1/n)·k). Cada
 * llamada avanza un paso si quedan y deja la posición en w+0x3C..0x44; los demás modos no hacen nada. Devuelve
 * w+0x118 >= w+0x114 (con signo: srawi/srwi + subfc/adde). Los int → float son (f32)(s32) (xoris + 0x4330 + fsubs). */
extern gf32 lbl_8027A364;                /* 1.0 */
extern gf32 lbl_8027A38C;                /* 2.0 */
s32 fn_8010C100(void* wp);

#define C100_S32(a) (DP(gs32, (a))->v)
#define C100_F32(a) (DP(gf32, (a))->v)
#define C100_I2F(x) ((f32)(s32)(x))

/* posición = o + t·(e - o) por eje (fsubs e - o y fmadds t, d, o), o = w+oo y e = w+oe */
static void c100_lerp(u32 w, f32 t, u32 oo, u32 oe) {
    f32 x0 = C100_F32(w + oo), y0 = C100_F32(w + oo + 4), z0 = C100_F32(w + oo + 8);
    f32 dx = PPC_FSUBS(C100_F32(w + oe), x0);
    f32 dy = PPC_FSUBS(C100_F32(w + oe + 4), y0);
    f32 dz = PPC_FSUBS(C100_F32(w + oe + 8), z0);
    f32 x = PPC_FMADDS(t, dx, x0), y = PPC_FMADDS(t, dy, y0), z = PPC_FMADDS(t, dz, z0);

    C100_F32(w + 0x3C) = x;
    C100_F32(w + 0x40) = y;
    C100_F32(w + 0x44) = z;
}

s32 fn_8010C100(void* wp) {
    u32 w = GADDR(wp);

    switch (C100_S32(w + 0xEC)) {
    case 0:
        if (C100_S32(w + 0x118) < C100_S32(w + 0x114)) {
            f32 k, n;

            C100_S32(w + 0x118) = C100_S32(w + 0x118) + 1;
            k = C100_I2F(C100_S32(w + 0x118));
            n = C100_I2F(C100_S32(w + 0x114));
            c100_lerp(w, PPC_FDIVS(k, n), 0xF0, 0x108);
        }
        break;
    case 1:
        if (C100_S32(w + 0x118) < C100_S32(w + 0x114)) {
            s32 a, b;

            C100_S32(w + 0x118) = C100_S32(w + 0x118) + 1;
            a = (s32)((u32)C100_S32(w + 0x118) * (u32)C100_S32(w + 0x118));
            b = (s32)((u32)C100_S32(w + 0x114) * (u32)C100_S32(w + 0x114));
            while (b > 0x40000) {
                a >>= 1;
                b >>= 1;
            }
            c100_lerp(w, PPC_FDIVS(C100_I2F(a), C100_I2F(b)), 0xF0, 0x108);
        }
        break;
    case 2:
        if (C100_S32(w + 0x118) < C100_S32(w + 0x114)) {
            s32 n, k, a, b;

            C100_S32(w + 0x118) = C100_S32(w + 0x118) + 1;
            n = C100_S32(w + 0x114);
            k = C100_S32(w + 0x118);
            b = (s32)((u32)n * (u32)n);
            a = (s32)((u32)(n - k) * (u32)(n - k));
            while (b > 0x40000) {
                a >>= 1;
                b >>= 1;
            }
            c100_lerp(w, PPC_FDIVS(C100_I2F(a), C100_I2F(b)), 0x108, 0xF0);
        }
        break;
    case 3:
        if (C100_S32(w + 0x118) < C100_S32(w + 0x114)) {
            f32 n, k, t, u, t2, u2, m;
            f32 x, y, z;

            C100_S32(w + 0x118) = C100_S32(w + 0x118) + 1;
            n = C100_I2F(C100_S32(w + 0x114));
            k = C100_I2F(C100_S32(w + 0x118));
            t = PPC_FMULS(PPC_FDIVS(lbl_8027A364.v, n), k);
            u = PPC_FSUBS(lbl_8027A364.v, t);
            t2 = PPC_FMULS(t, t);
            u2 = PPC_FMULS(u, u);
            m = PPC_FMULS(PPC_FMULS(lbl_8027A38C.v, u), t);
            x = PPC_FMADDS(C100_F32(w + 0x108), t2,
                           PPC_FMADDS(C100_F32(w + 0xF0), u2, PPC_FMULS(C100_F32(w + 0xFC), m)));
            y = PPC_FMADDS(C100_F32(w + 0x10C), t2,
                           PPC_FMADDS(C100_F32(w + 0xF4), u2, PPC_FMULS(C100_F32(w + 0x100), m)));
            z = PPC_FMADDS(C100_F32(w + 0x110), t2,
                           PPC_FMADDS(C100_F32(w + 0xF8), u2, PPC_FMULS(C100_F32(w + 0x104), m)));
            C100_F32(w + 0x3C) = x;
            C100_F32(w + 0x40) = y;
            C100_F32(w + 0x44) = z;
        }
        break;
    default:
        break;
    }
    return C100_S32(w + 0x118) >= C100_S32(w + 0x114);
}
#undef C100_S32
#undef C100_F32
#undef C100_I2F
/* RKO (15/10/26 14:31) — T5.65 (eventos): los 5 manejadores de lbl_80212868 de esta TU que seguían en stub (0x2A/00,
 * despachados por fn_800E9518 con (seq, b, pc); como stub devolvían NULL y el hilo repetía el evento cada frame), desde
 * el asm. Todos acaban con el mensaje 0x800 a las tareas de prioridad 0x10, una vez. «Hueco al azar» (pc[0] < 0): uno
 * de los 15 primeros de lbl_80203404 (s16, lhax) con el índice ((HSD_Rand() & 0xFFFF)·15) >> 16, como fn_8011180C.
 *  - fn_80111C80 (0xA, evento 0xE): no mira b. Dueño c = GameCfg (lbl_802261D8) +0x221C → +0x38 y su rival r (+0x954
 *    o, si es 0, +0x40); GameState +0x960 = identidad · traslación al punto medio (fmadds 0.5·(p − q) + q) de los puntos
 *    medios de los huesos +0x4E0 y +0x2C4 (JObj, traslación de mundo +0x50/+0x60/+0x70) del modelo (+0x110 → +0x3C) de
 *    c y de r; +0x864 = su dirección, +0x64 = pc[0], +0x860 = c, evento 0xE; pc + 1.
 *  - fn_80111444 (0x13, evento 0x16): +0x864 = matriz del hueco pc[0] de b, +0xAF0/+0xAF4/+0xAF8 = pc[1] (bits),
 *    +0x68 = pc[2]·16; +0x88 = 1 y +0x64 = 3, o con agua (escenario 0x17, get_disable_water() = 0 y fn_8004F234(0) = 0)
 *    +0x88 = 3, +0x64 = 1 y las tres escalas = pc[1] limitado a [0.8, 1.1] (fn_800E413C); +0x860 = b, evento 0x16,
 *    mensaje y, si sigue habiendo agua (el asm lo vuelve a mirar), los temblores de fn_80110BD0(b, su +0x114, el +0x3C
 *    de este, la escala); pc + 3.
 *  - fn_80111254 (0x14, evento 6): +0xAF0/+0xAF4/+0xAF8 = traslación (+0xC/+0x1C/+0x2C, bits) de la matriz del hueco
 *    pc[0] (al azar si < 0) de b; +0xB00/+0xB04/+0xB08 = pc[3]/7 limitado a [1, 1.6] (fcmpo + bge/ble: con NaN no se
 *    limita); ángulo h = x·16 − b+0x1B0, o −(b+0x1B0 + x·16) con el bit 0x4 del +0x0 del +0x114 de b (x = pc[1] o, si es
 *    < 0, azar 0..0xFFF), y v = y·16 − 0x4000 (y = pc[2] o, si es < 0, azar 0..0x8FF); +0xB10 = K·v, +0xB14 = K·h,
 *    +0xB18 = 0 (K = 2π/0x10000, radianes), +0x860 = b, evento 6; pc + 4.
 *  - fn_80111108 (0x15, evento 0x17): +0x860 = b; +0xAE0/+0xAE8 = traslación x/z de la matriz del hueco pc[0] de b y
 *    +0xAE4 = la altura del suelo (fn_80062090); ángulos en grados (360/0x10000) +0xAF0 = pc[2]·16 − 0x4000 y +0xAF4 = h
 *    (como fn_80111254 con pc[1]), +0xAF8 = 0, +0x460 = pc[3] (bits), +0x60 = pc[4], evento 0x17; pc + 5.
 *  - fn_80110EE4 (0x16, evento 0x18): +0x864 = matriz del hueco pc[0] (al azar si < 0) de b; +0x464 = pc[3]/15
 *    limitado a [0.5, 2], +0x468 = +0x464 · 2.5, +0x46C = −(pc[3]/2.5); +0x64 = x·16 (x = pc[1] o azar 0..0xFFF) y
 *    +0x68 = −(y·16) (y = pc[2] o azar 0..0x7FF); +0x6C = color RGBA del jugador pc[4] (1 o 2) según lbl_80243700[pc[4]]
 *    (1 = 0x0000FF80, 2 = 0x00FFFF80, 3 = 0x00FF0080, 4 = 0xFFFF0080, 5 = 0xFF800080), +0x860 = b, evento 0x18; pc + 5.
 *    OJO: con pc[4] ∉ {1, 2} o un valor de la tabla ∉ 1..5 el asm guarda r28 sin iniciar: el del llamador (desde el
 *    0x2A/00, el r28 de SEQ_Exec: los hilos ejecutados en esa pasada, 0 en sus bucles de mensajes; con pc[4] ∉ {1, 2},
 *    r29 es el seq del 0x2A, negativo, y cae al mismo caso). El port pone 0 (transparente), que es lo que da el asm en
 *    el arnés de ppcdiff (no volátiles a 0).
 * Y fn_8010BDE0, tipo 0 de la tabla de tipos de proyectil lbl_80213490: estado +0xB8; 0 y 0xF0 → 0xF1 → −1 y devuelve 1
 * (el proyectil se acaba); 0xF1 → −1 y 1; cualquier otro, 0. */
extern gs16 lbl_80203404[0x10];         /* huecos al azar (s16) */
extern gu32 lbl_80243700[8];            /* +4·j: color del jugador j (1-5) */
extern gf32 lbl_8027A4A0;               /* 15.0 */
extern gf32 lbl_8027A4A4;               /* 0.5 */
extern gf32 lbl_8027A4A8;               /* 2.0 */
extern gf32 lbl_8027A4B0;               /* 7.0 */
extern gf32 lbl_8027A4B4;               /* 1.0 */
extern gf32 lbl_8027A4B8;               /* 1.6 */
extern gf32 lbl_8027A4BC;               /* 2π / 0x10000 */
unsigned int* fn_80111C80(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80111444(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80111254(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80111108(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80110EE4(struct _SEQ_T* seq, void* b, unsigned int* pc);
s32 fn_8010BDE0(void* proj);

#define E65A_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define E65A_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define E65A_GSU(o)  (((gu32*)(lbl_8022342C + (o)))->v)
#define E65A_GSF(o)  (((gf32*)(lbl_8022342C + (o)))->v)
#define E65A_PC(i)   (((gu32*)pc)[i].v)
#define E65A_PCF(i)  (((gf32*)pc)[i].v)

/* hueco al azar: lbl_80203404[((HSD_Rand() & 0xFFFF)·15) >> 16] (mulli + srawi/addze; lhax con signo) */
static u32 e65a_rndslot(void) {
    u32 k = (u32)((s32)((HSD_Rand() & 0xFFFF) * 0xF) / 0x10000);

    return (u32)(s32)DP(gs16, GADDR(lbl_80203404) + (k << 1))->v;
}

/* ángulo del evento con x: x·16 − b+0x1B0, o −(b+0x1B0 + x·16) con el bit 0x4 del +0x0 del +0x114 de b */
static u32 e65a_angle(void* b, u32 x) {
    if (E65A_W(DP(u8, E65A_W(b, 0x114)), 0x0) & 0x4)
        return 0u - (E65A_W(b, 0x1B0) + (x << 4));
    return (x << 4) - E65A_W(b, 0x1B0);
}

unsigned int* fn_80111C80(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gf32 m44[12], m74[12];   /* sp+0x44 y sp+0x74 */
    u8 *c, *r, *mc, *mr, *j1, *j2, *k1, *k2;
    u32 ru;
    f32 h, xc, yc, zc, xr, yr, zr, x, y, z;

    (void)seq;
    (void)b;
    c = DP(u8, E65A_W(DP(u8, E65A_W(lbl_802261D8, 0x221C)), 0x38));
    ru = E65A_W(c, 0x954);
    if (ru == 0) ru = E65A_W(c, 0x40);
    r = DP(u8, ru);
    PSMTXIdentity((f32*)m74);
    mc = DP(u8, E65A_W(DP(u8, E65A_W(c, 0x110)), 0x3C));
    mr = DP(u8, E65A_W(DP(u8, E65A_W(r, 0x110)), 0x3C));
    j1 = DP(u8, E65A_W(mc, 0x4E0));
    j2 = DP(u8, E65A_W(mc, 0x2C4));
    k1 = DP(u8, E65A_W(mr, 0x4E0));
    k2 = DP(u8, E65A_W(mr, 0x2C4));
    h = lbl_8027A4A4.v;
    zc = PPC_FMADDS(h, PPC_FSUBS(E65A_F(j1, 0x70), E65A_F(j2, 0x70)), E65A_F(j2, 0x70));
    xc = PPC_FMADDS(h, PPC_FSUBS(E65A_F(j1, 0x50), E65A_F(j2, 0x50)), E65A_F(j2, 0x50));
    yc = PPC_FMADDS(h, PPC_FSUBS(E65A_F(j1, 0x60), E65A_F(j2, 0x60)), E65A_F(j2, 0x60));
    yr = PPC_FMADDS(h, PPC_FSUBS(E65A_F(k1, 0x60), E65A_F(k2, 0x60)), E65A_F(k2, 0x60));
    xr = PPC_FMADDS(h, PPC_FSUBS(E65A_F(k1, 0x50), E65A_F(k2, 0x50)), E65A_F(k2, 0x50));
    zr = PPC_FMADDS(h, PPC_FSUBS(E65A_F(k1, 0x70), E65A_F(k2, 0x70)), E65A_F(k2, 0x70));
    x = PPC_FMADDS(h, PPC_FSUBS(xc, xr), xr);
    y = PPC_FMADDS(h, PPC_FSUBS(yc, yr), yr);
    z = PPC_FMADDS(h, PPC_FSUBS(zc, zr), zr);
    PSMTXTrans((f32*)m44, x, y, z);
    PSMTXConcat((f32*)m44, (f32*)m74, (f32*)m74);
    PSMTXCopy((f32*)m74, (f32*)(lbl_8022342C + 0x960));
    E65A_GSU(0x864) = GADDR(lbl_8022342C + 0x960);
    E65A_GSU(0x64) = E65A_PC(0);
    E65A_GSU(0x860) = GADDR(c);
    E65A_GSU(0x58) = 0xE;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

unsigned int* fn_80111444(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u32 fb;
    f32 f;

    (void)seq;
    a = DP(u8, E65A_W(b, 0x114));
    E65A_GSU(0x864) = GA_RAW(fn_80114B0C(a, DP(void, E65A_W(a, 0x3C)), (s32)E65A_PC(0), -1));
    fb = E65A_PC(1);            /* lfs/stfs: bits */
    f = E65A_PCF(1);
    E65A_GSU(0xAF0) = fb;
    E65A_GSU(0xAF4) = fb;
    E65A_GSU(0xAF8) = fb;
    E65A_GSU(0x68) = E65A_PC(2) << 4;
    if (!ev_water()) {
        E65A_GSU(0x88) = 1;
        E65A_GSU(0x64) = 3;
    } else {
        E65A_GSU(0x88) = 3;
        E65A_GSU(0x64) = 1;
        f = fn_800E413C(f, lbl_8027A478.v, lbl_8027A47C.v);
        E65A_GSF(0xAF0) = f;
        E65A_GSF(0xAF4) = f;
        E65A_GSF(0xAF8) = f;
    }
    E65A_GSU(0x860) = GADDR(b);
    E65A_GSU(0x58) = 0x16;
    TskSendMsgTOT(0x10, 0x800, 1);
    if (ev_water()) {
        a = DP(u8, E65A_W(b, 0x114));
        fn_80110BD0(b, a, DP(void, E65A_W(a, 0x3C)), f);
    }
    return pc + 3;
}

unsigned int* fn_80111254(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8 *a, *j;
    u32 slot, x, y, ang, v;
    f32 s, fv, fh;

    (void)seq;
    slot = E65A_PC(0);
    if ((s32)slot < 0) slot = e65a_rndslot();
    a = DP(u8, E65A_W(b, 0x114));
    j = (u8*)fn_80114B0C(a, DP(void, E65A_W(a, 0x3C)), (s32)slot, -1);
    E65A_GSU(0xAF0) = E65A_W(j, 0xC);       /* lfs/stfs: bits */
    E65A_GSU(0xAF4) = E65A_W(j, 0x1C);
    E65A_GSU(0xAF8) = E65A_W(j, 0x2C);
    s = PPC_FDIVS((f32)(s32)E65A_PC(3), lbl_8027A4B0.v);
    if (s < lbl_8027A4B4.v)
        s = lbl_8027A4B4.v;
    else if (s > lbl_8027A4B8.v)
        s = lbl_8027A4B8.v;
    E65A_GSF(0xB00) = s;
    E65A_GSF(0xB04) = s;
    E65A_GSF(0xB08) = s;
    x = E65A_PC(1);
    if ((s32)x < 0) x = (u32)((s32)((HSD_Rand() << 12) & 0x0FFFF000) / 0x10000);   /* rlwinm 12,4,19 */
    y = E65A_PC(2);
    if ((s32)y < 0) y = (u32)((s32)((HSD_Rand() & 0xFFFF) * 0x900) / 0x10000);     /* mulli 0x900 */
    ang = e65a_angle(b, x);
    v = (y << 4) - 0x4000u;
    fv = PPC_FMULS(lbl_8027A4BC.v, (f32)(s32)v);
    fh = PPC_FMULS(lbl_8027A4BC.v, (f32)(s32)ang);
    E65A_GSF(0xB10) = fv;
    E65A_GSF(0xB18) = lbl_8027A48C.v;
    E65A_GSF(0xB14) = fh;
    E65A_GSU(0x860) = GADDR(b);
    E65A_GSU(0x58) = 6;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

unsigned int* fn_80111108(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8 *a, *j;
    u32 ang, v;

    (void)seq;
    E65A_GSU(0x860) = GADDR(b);
    a = DP(u8, E65A_W(b, 0x114));
    j = (u8*)fn_80114B0C(a, DP(void, E65A_W(a, 0x3C)), (s32)E65A_PC(0), -1);
    E65A_GSU(0xAE0) = E65A_W(j, 0xC);       /* lfs/stfs: bits */
    E65A_GSU(0xAE4) = E65A_W(j, 0x1C);
    E65A_GSU(0xAE8) = E65A_W(j, 0x2C);
    E65A_GSF(0xAE4) = fn_80062090();
    ang = e65a_angle(b, E65A_PC(1));
    v = (E65A_PC(2) << 4) - 0x4000u;
    E65A_GSF(0xAF8) = lbl_8027A48C.v;
    E65A_GSF(0xAF0) = PPC_FMULS(lbl_8027A490.v, (f32)(s32)v);
    E65A_GSF(0xAF4) = PPC_FMULS(lbl_8027A490.v, (f32)(s32)ang);
    E65A_GSU(0x460) = E65A_PC(3);           /* lfs/stfs: bits */
    E65A_GSU(0x60) = E65A_PC(4);
    E65A_GSU(0x58) = 0x17;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}

unsigned int* fn_80110EE4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u32 slot, x, y, col;
    s32 n, who;
    f32 s;

    (void)seq;
    slot = E65A_PC(0);
    if ((s32)slot < 0) slot = e65a_rndslot();
    a = DP(u8, E65A_W(b, 0x114));
    E65A_GSU(0x864) = GA_RAW(fn_80114B0C(a, DP(void, E65A_W(a, 0x3C)), (s32)slot, -1));
    n = (s32)E65A_PC(3);
    s = PPC_FDIVS((f32)n, lbl_8027A4A0.v);
    if (s < lbl_8027A4A4.v)
        s = lbl_8027A4A4.v;
    else if (s > lbl_8027A4A8.v)
        s = lbl_8027A4A8.v;
    E65A_GSF(0x464) = s;
    E65A_GSF(0x468) = PPC_FMULS(s, lbl_8027A4AC.v);
    x = E65A_PC(1);
    who = (s32)E65A_PC(4);
    if ((s32)x < 0) x = (u32)((s32)((HSD_Rand() << 12) & 0x0FFFF000) / 0x10000);   /* rlwinm 12,4,19 */
    y = E65A_PC(2);
    if ((s32)y < 0) y = (u32)((s32)((HSD_Rand() << 11) & 0x07FFF800) / 0x10000);   /* rlwinm 11,5,20 */
    E65A_GSU(0x64) = x << 4;
    E65A_GSU(0x68) = 0u - (y << 4);
    col = 0;    /* r28 sin iniciar en el asm (ver arriba) */
    if (who == 1 || who == 2) {
        switch ((s32)lbl_80243700[who].v) {
        case 1: col = 0x0000FF80u; break;
        case 2: col = 0x00FFFF80u; break;
        case 3: col = 0x00FF0080u; break;
        case 4: col = 0xFFFF0080u; break;
        case 5: col = 0xFF800080u; break;
        default: break;
        }
    }
    E65A_GSU(0x6C) = col;
    E65A_GSU(0x860) = GADDR(b);
    E65A_GSU(0x58) = 0x18;
    E65A_GSF(0x46C) = -PPC_FDIVS((f32)n, lbl_8027A4AC.v);
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}

s32 fn_8010BDE0(void* proj) {
    s32 s = (s32)E65A_W(proj, 0xB8);

    if (s == 0xF0 || s == 0)
        E65A_W(proj, 0xB8) = 0xF1;
    else if (s != 0xF1)
        return 0;
    E65A_W(proj, 0xB8) = (u32)-1;
    return 1;
}
#undef E65A_W
#undef E65A_F
#undef E65A_GSU
#undef E65A_GSF
#undef E65A_PC
#undef E65A_PCF

/* RKO (15/10/26 20:54) — T5.66: fn_801132AC (1 llamada como stub en la ejecución larga, desde battle.c), desde el asm:
 * ráfaga de 20 eventos de escena 0xB (mensaje 0x800 a las tareas de prioridad 0x10) alrededor del punto v. Nada si a
 * tiene el 0x40 de +0x130 y b el 0x10 de +0x134. Escala s = (f32)d / 25 recortada a [0.5, 1.0] (fcmpo + bge/ble: con
 * NaN no se recorta; no puede serlo) en GameState +0x460. Por evento i (k = 9·i): +0x860 = a, +0x64 = 0xFF4040FF,
 * +0x460 = frsp(0.6 + 0.1·r/65536) (en doble), ángulo1 = fctiwz(-(a+0x1B0 + a+0x2B8) - 0x1555 + (r·0x2AAA)/65536.0f)
 * (mulli de 32 bits; fadds con frA = la base), un HSD_Rand que no se usa, +0xB00..0xB08 = 10 + (r·20)/65536.0f, la
 * posición +0xAE0..0xAE8 = v desplazada (y += h = frsp(s·5.5·cos k); x/z += 0·cos/sen + r2·sen/cos con r2 = frsp(s·2·cos
 * k), fmadds) con cos de MSL (el port, la de la libc: k es un entero de 0 a 171), ángulo2 = fctiwz(a+0x2C0 (- 0x18E3
 * si h < 0.0) + (r·0x18E3)/65536.0f) y velocidad +0xAF0..0xAF8 = q·(sen a1·sen a2, -cos a2, cos a1·sen a2) con q =
 * frsp(0.7 + 0.1·r/65536); +0x54 = 0, +0x58 = 0xB y TskSendMsgTOT(0x10, 0x800, 1). Senos por la tabla lbl_8027703C
 * (rlwinm 2,16,29 de (ángulo + 2) >> 2). La firma es la de battle.c (seis argumentos; el asm solo lee r3-r6). */
extern gf64 lbl_8027A498;               /* 2^52 + 2^31 (int → doble) */
extern gf32 lbl_8027A4A4;               /* 0.5f */
extern gf32 lbl_8027A4B4;               /* 1.0f */
extern gf32 lbl_8027A534;               /* 25.0f */
extern gf64 lbl_8027A538;               /* 0.6 */
extern gf64 lbl_8027A540;               /* 0.1 (por debajo) */
extern gf32 lbl_8027A548;               /* 65536.0f */
extern gf32 lbl_8027A54C;               /* 10.0f */
extern gf64 lbl_8027A550;               /* 5.5 */
extern gf64 lbl_8027A558;               /* 2.0 */
extern gf64 lbl_8027A560;               /* 0.7 */
extern gf64 lbl_8027A568;               /* 0.1 (por encima) */
f64 msl_cos(f64 x);   /* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
void fn_801132AC(void* a, void* b, void* v, s32 d, s32 e, s32 f);

/* seno (d = 0) o coseno (d = 0x1000) del ángulo de 16 bits a: (a + 2) >> 2 con signo, más d, rlwinm 2,16,29 */
#define SP_TRIG(a, d) (DP(gf32, lbl_8027703C.v + ((((u32)((s32)((u32)(a) + 2u) >> 2) + (d)) << 2) & 0xFFFC))->v)
#define SP_U(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define SP_F(o) (((gf32*)(lbl_8022342C + (o)))->v)

void fn_801132AC(void* a, void* b, void* v, s32 d, s32 e, s32 f) {
    u8* ap = (u8*)a;
    u8* vp = (u8*)v;
    f32 s;
    s32 i, k;

    (void)e, (void)f;
    if ((CU32(ap, 0x130) & 0x40) && (CU32(b, 0x134) & 0x10)) return;
    s = PPC_FDIVS((f32)d, lbl_8027A534.v);
    if (s < lbl_8027A4A4.v) {
        s = lbl_8027A4A4.v;
    } else if (s > lbl_8027A4B4.v) {
        s = lbl_8027A4B4.v;
    }
    SP_F(0x460) = s;
    for (i = 0, k = 0; i < 20; i++, k += 9) {
        s32 a1, a2, base;
        f32 h, r2, q, sa, ca, sb;
        f64 c;

        SP_U(0x860) = GADDR(ap);
        {
            s32 r = (s32)HSD_Rand();

            SP_U(0x64) = 0xFF4040FFu;
            SP_F(0x460) = PPC_FRSP(lbl_8027A538.v + (lbl_8027A540.v * (f64)r) / lbl_8027A518.v);
        }
        base = (s32)(0u - (CU32(ap, 0x1B0) + CU32(ap, 0x2B8)));
        {
            s32 r = (s32)(HSD_Rand() * 0x2AAAu);

            a1 = PPC_FCTIWZ(PPC_FADDS((f32)(s32)((u32)base - 0x1555u), PPC_FDIVS((f32)r, lbl_8027A548.v)));
        }
        HSD_Rand();
        SP_F(0xB00) = PPC_FADDS(lbl_8027A54C.v, PPC_FDIVS((f32)(s32)(HSD_Rand() * 0x14u), lbl_8027A548.v));
        SP_F(0xB04) = PPC_FADDS(lbl_8027A54C.v, PPC_FDIVS((f32)(s32)(HSD_Rand() * 0x14u), lbl_8027A548.v));
        SP_F(0xB08) = PPC_FADDS(lbl_8027A54C.v, PPC_FDIVS((f32)(s32)(HSD_Rand() * 0x14u), lbl_8027A548.v));
        SP_U(0xAE0) = ((gu32*)vp)[0].v; /* lfs/stfs: copias de los bits */
        SP_U(0xAE4) = ((gu32*)vp)[1].v;
        SP_U(0xAE8) = ((gu32*)vp)[2].v;
        c = msl_cos((f64)k);
        h = PPC_FRSP((f64)s * (lbl_8027A550.v * c));
        c = msl_cos((f64)k);
        r2 = PPC_FRSP((f64)s * (lbl_8027A558.v * c));
        sa = SP_TRIG(a1, 0);
        ca = SP_TRIG(a1, 0x1000);
        SP_F(0xAE4) = PPC_FADDS(SP_F(0xAE4), h);
        SP_F(0xAE0) = PPC_FADDS(SP_F(0xAE0), PPC_FMADDS(lbl_8027A48C.v, ca, PPC_FMULS(r2, sa)));
        SP_F(0xAE8) = PPC_FADDS(SP_F(0xAE8), PPC_FMADDS(lbl_8027A48C.v, -sa, PPC_FMULS(r2, ca)));
        base = (s32)CU32(ap, 0x2C0);
        if (h < lbl_8027A48C.v) base = (s32)((u32)base - 0x18E3u);
        {
            s32 r = (s32)(HSD_Rand() * 0x18E3u);

            a2 = PPC_FCTIWZ(PPC_FADDS((f32)base, PPC_FDIVS((f32)r, lbl_8027A548.v)));
        }
        q = PPC_FRSP(lbl_8027A560.v + (lbl_8027A568.v * (f64)(s32)HSD_Rand()) / lbl_8027A518.v);
        sb = SP_TRIG(a2, 0);
        SP_F(0xAF0) = PPC_FMULS(PPC_FMULS(q, sa), sb);
        SP_F(0xAF4) = PPC_FMULS(q, -SP_TRIG(a2, 0x1000));
        SP_U(0x54) = 0;
        SP_U(0x58) = 0xB;
        SP_F(0xAF8) = PPC_FMULS(PPC_FMULS(q, ca), sb);
        TskSendMsgTOT(0x10, 0x800, 1);
    }
}
#undef SP_TRIG
#undef SP_U
#undef SP_F

/* RKO (15/10/26 21:07) — T5.66: fn_80112F00 (la alcanza fn_80034808 de code_80033cd0.c, que pasa a tener C en T5.66),
 * desde el asm: evento de escena de un golpe o similar para el personaje c. Solo con k = 0. c+0x1C = 0x14 →
 * fn_80124E34(c, 5, 1.0) (code_8011de50.c, evento 1); 6 en la escena 0x12 (GameCfg+0x14) → fn_801337B8(c, 5, 1.5)
 * (code_80129894.c, evento 2); si no: hueco *st (0 sin st) de c con fn_80114B0C(c+0x114, su +0x3C, hueco, -1) en
 * GameState +0x864, *f (1.0 sin f; lfs/stfs: copia de los bits) en +0xAF0..0xAF8, +0x64 = 0xF, c en +0x860, +0x54 = 0,
 * evento 0xF en +0x58 y mensaje 0x800 a las tareas de prioridad 0x10. El tercer argumento no se lee (el asm pisa r5). */
extern gf32 lbl_8027A530;                /* 1.5 */
void fn_80124E34(void* c, s32 i, f32 f); /* code_8011de50.c (stub) */
void fn_801337B8(void* c, s32 i, f32 f); /* code_80129894.c */
void fn_80112F00(void* c, s32 k, s32 a, gs32* st, void* f);

void fn_80112F00(void* c, s32 k, s32 a, gs32* st, void* f) {
    u8* g = lbl_8022342C;
    s32 n = (s32)CU32(c, 0x1C);
    u32 v;
    u8* ap;
    void* m;

    (void)a;
    if (k != 0) return;
    if (n == 0x14) {
        fn_80124E34(c, 5, lbl_8027A4B4.v);
        return;
    }
    if (n == 6 && ((gs32*)((u8*)&lbl_802261D8 + 0x14))->v == 0x12) {
        fn_801337B8(c, 5, lbl_8027A530.v);
        return;
    }
    v = (f == NULL) ? ((gu32*)&lbl_8027A4B4)->v : ((gu32*)f)->v;
    ap = DP(u8, CU32(c, 0x114));
    m = fn_80114B0C(ap, DP(void, CU32(ap, 0x3C)), (st == NULL) ? 0 : st->v, -1);
    ((gu32*)(g + 0x864))->v = GADDR(m);
    ((gu32*)(g + 0xAF0))->v = v;
    ((gu32*)(g + 0xAF4))->v = v;
    ((gu32*)(g + 0xAF8))->v = v;
    ((gs32*)(g + 0x64))->v = 0xF;
    ((gu32*)(g + 0x860))->v = GADDR(c);
    ((gs32*)(g + 0x54))->v = 0;
    ((gs32*)(g + 0x58))->v = 0xF;
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* RKO (15/10/26 21:55) — T5.66 (nuevaA, para empalmar en code_8010a6ac.c antes del #endif final): fn_801101E0, desde el
 * asm: interpolación 2D out = t·a + (1 - t)·b (x, y), con 1 - t en simple (lbl_8027A458 = 1.0) y fmadds (t·a + s·b);
 * out[0] se escribe antes de leer a[1]/b[1]. La usa el destello de lente de code_800d9434.c (fn_800E4D50): en stub, el
 * centro de cada elemento quedaba sin iniciar (solo afecta a la FIFO). */
void fn_801101E0(void* out, const void* a, const void* b, f32 t) {
    f32 s = PPC_FSUBS(1.0f, t);

    ((gf32*)out)[0].v = PPC_FMADDS(t, ((const gf32*)a)[0].v, PPC_FMULS(s, ((const gf32*)b)[0].v));
    ((gf32*)out)[1].v = PPC_FMADDS(t, ((const gf32*)a)[1].v, PPC_FMULS(s, ((const gf32*)b)[1].v));
}

/* RKO (16/10/26 14:47) — T5.67: fn_8010D864, desde el asm: ¿tiene el personaje un proyectil propio activo? Gemela de
 * fn_8010D938 con la condición de equipo al revés: recorre la lista de proyectiles de su equipo (la i < 4 cuyo centinela
 * de lbl_802261C8 sea +0x970, releído en cada vuelta) y la 4, que no tiene equipo; 1 si algún objeto sin el bit 0 de
 * +0x9C tiene a c de dueño (+0xC8). Antes llama a fn_8004F570(c) (bit 0x800000 de +0x0) y a fn_8004F550(c) (bit
 * 0x1000000) y descarta lo que devuelven (el asm no los usa). */
s32 fn_8010D864(void* cp);

s32 fn_8010D864(void* cp) {
    u8* c = (u8*)cp;
    s32 i;

    if (CU32(c, 0x0) & 0x800000) fn_8004F570(c);
    if (CU32(c, 0x0) & 0x1000000) fn_8004F550(c);
    for (i = 0; i < 5; i++) {
        u8* n;
        u32 o;

        if (i < 4 && CU32(c, 0x970) != lbl_802261C8[i].v) continue;
        n = DP(u8, CU32(get_projectiles(i), 0x8));
        while ((o = CU32(n, 0x0)) != 1) {
            u8* p = DP(u8, o);

            if (!(CU32(p, 0x9C) & 1) && CU32(p, 0xC8) == GADDR(c)) return 1;
            n = DP(u8, CU32(n, 0x8));
        }
    }
    return 0;
}

/* RKO (16/10/26 19:21) — T5.68 (personajes): fn_8010BE28(p), desde el asm (2 llamadas desde fn_801421C8 en
 * tools/pad/chr_vs_gar_jir.pad y chr_vs_sin_kib.pad): un proyectil p con objetivo o (+0x5C; sin él, nada) lo golpea en el
 * punto v = matriz +0x44 · vector +0x60 del +0x3C de su modelo (+0x58), con la y como poco la altura del suelo
 * (fn_80062090; fcmpo + bge: con NaN se queda). Si el ángulo del personaje c = +0x6C de o (+0xF4 · 360/65536, en
 * float) está entre 90 y 270 (en doble, sin los extremos), le suma 0x8000 (gira medio). Con los flags +0x9C de c sin
 * 0x8006 llama a fn_80113F68(o, v, +0x20 de o), suena 0x209 y deja los flags como estaban. */
extern const gf64 lbl_8027A398;            /* 90.0 */
extern const gf64 lbl_8027A3A0;            /* 270.0 */
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
f32 fn_80062090(void);
void fn_80113F68(void* o, void* v, s32 d);
void fn_8010BE28(void* proj);

void fn_8010BE28(void* proj) {
    u8* p = (u8*)proj;
    u32 o = ((gu32*)(p + 0x5C))->v, c, m, fl;
    gf32 w[3], v[3];
    f32 a;

    if (o == 0) return;
    m = DP(gu32, ((gu32*)(p + 0x58))->v + 0x3C)->v;
    c = DP(gu32, o + 0x6C)->v;
    PSMTXMultVec(DP(f32, DP(gu32, m + 0x44)->v), DP(void, m + 0x60), (void*)w);
    v[0].v = w[0].v;
    v[1].v = w[1].v;
    v[2].v = w[2].v;
    if (v[1].v < fn_80062090()) v[1].v = fn_80062090();
    a = PPC_FMULS(lbl_8027A390.v, (f32)DP(gs32, c + 0xF4)->v);
    if ((f64)a > lbl_8027A398.v && (f64)a < lbl_8027A3A0.v) DP(gu32, c + 0xF4)->v += 0x8000u;
    fl = DP(gu32, c + 0x9C)->v;
    DP(gu32, c + 0x9C)->v = fl & 0xFFFF7FF9u;
    fn_80113F68(DP(void, o), (void*)v, DP(gs32, o + 0x20)->v);
    sound_queue_add(0x300, 0x209, 0x7F00, 0, 0);
    DP(gu32, c + 0x9C)->v = fl;
}
/* RKO (21/10/26 19:25) — T5.71 s2: fn_8010C4E8(c, a, b, out), desde el asm (la llaman 0x2F/32 de seq9.c y
 * code_8005d4c8.c; 2 llamadas como stub en chr_vs_gar_jir y 1 en chr_vs_kak_nej): cuántos proyectiles de tipo b (+0xC4
 * del objeto, lha; cmpw) hay. Con a = 0, en las listas que no son la propia (fn_801093B8(c)); con a = 1, en la propia,
 * solo los del jugador de c (+0xCC del objeto, lbz, contra c+0x4 con cmpw); con otro a, 0. *out = 0 siempre, después de
 * fn_801093B8 (como el asm). */
s32 fn_8010C4E8(void* cp, s32 a, s32 b, gs32* out);

s32 fn_8010C4E8(void* cp, s32 a, s32 b, gs32* out) {
    u8* c = (u8*)cp;
    s32 own = fn_801093B8(c);
    s32 n = 0, i;

    out->v = 0;
    if (a == 0) {
        for (i = 0; i < 5; i++) {
            u8* l;
            u32 o;

            if (i == own) continue;
            l = DP(u8, CU32(get_projectiles(i), 0x8));
            while ((o = CU32(l, 0x0)) != 1) {
                if (((gs16*)(DP(u8, o) + 0xC4))->v == b) n++;
                l = DP(u8, CU32(l, 0x8));
            }
        }
    } else if (a == 1) {
        for (i = 0; i < 5; i++) {
            u8* l;
            u32 o;

            if (i != own) continue;
            l = DP(u8, CU32(get_projectiles(i), 0x8));
            while ((o = CU32(l, 0x0)) != 1) {
                u8* p = DP(u8, o);

                if ((s32)p[0xCC] == (s32)CU32(c, 0x4) && ((gs16*)(p + 0xC4))->v == b) n++;
                l = DP(u8, CU32(l, 0x8));
            }
        }
    }
    return n;
}
/* RKO (21/10/26 19:37) — T5.71 s2: fn_801100B8(m, n, a), desde el asm (la llama el paso de la estela fn_80152D50 de
 * code_8014fdf0.c): m = m · R, con R el giro de a (ángulo de 16 bits: tabla de senos de MATH, (a + 2) >> 2 con signo,
 * coseno = +0x1000 entradas) alrededor del eje n: 0 = x (filas [1 0 0], [0 c s], [0 -s c]), 1 = y ([c 0 -s], [0 1 0],
 * [s 0 c]) y 2 = z ([c s 0], [-s c 0], [0 0 1]), traslación 0 (PSMTXConcat(m, R, m)). Con otro n el asm concatena la pila
 * sin iniciar; aquí R a 0 (determinista, como la pila del arnés de ppcdiff). */
void fn_801100B8(f32* m, s32 n, s32 a);

void fn_801100B8(f32* m, s32 n, s32 a) {
    gf32 R[12] = {{0}};   /* sp+0x8 */
    u32 i = (u32)((s32)((u32)a + 2u) >> 2);
    u32 tb = lbl_8027703C.v;
    f32 sn = DP(gf32, tb + ((i << 2) & 0xFFFCu))->v;
    f32 cs = DP(gf32, tb + (((i + 0x1000u) << 2) & 0xFFFCu))->v;
    f32 one = lbl_8027A458.v, zero = lbl_8027A45C.v;

    if (n == 0) {
        R[0].v = one;  R[1].v = zero;  R[2].v = zero;  R[3].v = zero;
        R[4].v = zero; R[5].v = cs;    R[6].v = sn;    R[7].v = zero;
        R[8].v = zero; R[9].v = -sn;   R[10].v = cs;   R[11].v = zero;
    } else if (n == 1) {
        R[0].v = cs;   R[1].v = zero;  R[2].v = -sn;   R[3].v = zero;
        R[4].v = zero; R[5].v = one;   R[6].v = zero;  R[7].v = zero;
        R[8].v = sn;   R[9].v = zero;  R[10].v = cs;   R[11].v = zero;
    } else if (n == 2) {
        R[0].v = cs;   R[1].v = sn;    R[2].v = zero;  R[3].v = zero;
        R[4].v = -sn;  R[5].v = cs;    R[6].v = zero;  R[7].v = zero;
        R[8].v = zero; R[9].v = zero;  R[10].v = one;  R[11].v = zero;
    }
    PSMTXConcat(m, (f32*)(void*)R, m);
}
/* RKO (28/10/26 19:03) — T5.75 (P4): show_character_specific_gfx y show_character_specific_2_gfx, desde el asm (eran stub; las llama
 * damage_stuff, battle.c, con los bits 0x1000 y 0x400 de a+0x13C; en el barrido de T7.12 las alcanzaban Kabuto (39) y Kisame (36)
 * en SCON4). Salvo con 0x40 en a+0x130: matriz de traslación a v (identidad · PSMTXTrans) copiada en GameState +0x960 (+0x864 =
 * su dirección) y mensaje 0x800 a las tareas de prioridad 0x10, una vez; con a+0x888 ≠ -1 (cmpwi), además, el temblor de
 * pantalla de fn_8011376C (fn_800878EC ×4, fn_80087A28, fn_80087A3C) y el destello fn_801130D0(a, v, 0x14, 0, 0) (sin sonido ni
 * vibración).
 *  - show_character_specific_gfx(a, b, v): ángulos +0xAF0..+0xAF8 = 1.0, +0x860 = a, +0x864 = b (pisa la dirección de la
 *    matriz), evento 3 en +0x58 y +0x54 = a+4 + 1.
 *  - show_character_specific_2_gfx(a, v, d): +0xAF0..+0xAF8 = d/14 acotado a [1, 2] (fdivs; fcmpo + bge/ble: con NaN pasa
 *    sin tocar), posición v en +0xAE0..+0xAE8 y, encima de esa escala (la pisa entera: el original la calcula para nada), el
 *    eje de fn_80110274 con los ángulos a+0x2B8 y a+0x2C0; +0x860 = a, evento 0 en +0x58 y +0x54 = a+4 + 1. */
extern gf32 lbl_8027A4C4;                /* 14.0 */
extern gf32 lbl_8027A4A8;                /* 2.0 */
void show_character_specific_gfx(void* a, void* b, void* v);
void show_character_specific_2_gfx(void* a, void* v, s32 d);

#define SC_U32(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define SC_F32(o) (((gf32*)(lbl_8022342C + (o)))->v)
#define SC_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)

/* matriz de traslación a v en GameState +0x960 */
static void scg_mtx_8010a6ac(gf32* pv) {
    gf32 m44[12], m14[12];   /* sp+0x38, sp+0x8 */

    PSMTXIdentity((f32*)m44);
    PSMTXTrans((f32*)m14, pv[0].v, pv[1].v, pv[2].v);
    PSMTXConcat((f32*)m14, (f32*)m44, (f32*)m44);
    PSMTXCopy((f32*)m44, (f32*)(lbl_8022342C + 0x960));
}

/* temblor de pantalla y destello, con a+0x888 ≠ -1 */
static void scg_shake_8010a6ac(u8* pa, void* v) {
    if ((s32)SC_W(pa, 0x888) == -1) return;
    fn_800878EC(2, lbl_8027A48C.v, lbl_8027A48C.v, lbl_8027A48C.v);
    fn_800878EC(3, lbl_8027A570.v, lbl_8027A570.v, lbl_8027A48C.v);
    fn_800878EC(0, lbl_8027A574.v, lbl_8027A574.v, lbl_8027A48C.v);
    fn_800878EC(1, lbl_8027A578.v, lbl_8027A578.v, lbl_8027A48C.v);
    fn_80087A28(0x14);
    fn_80087A3C(0, 0x38);
    fn_801130D0(pa, v, 0x14, lbl_8027A48C.v, lbl_8027A48C.v);
}

void show_character_specific_gfx(void* a, void* b, void* v) {
    u8* pa = (u8*)a;
    f32 k;

    if (SC_W(pa, 0x130) & 0x40) return;
    scg_mtx_8010a6ac((gf32*)v);
    k = lbl_8027A4B4.v;
    SC_U32(0x864) = GADDR(lbl_8022342C) + 0x960u;
    SC_F32(0xAF0) = k;
    SC_F32(0xAF4) = k;
    SC_F32(0xAF8) = k;
    SC_U32(0x860) = GADDR(pa);
    SC_U32(0x864) = GADDR(b);
    SC_U32(0x58) = 3;
    SC_U32(0x54) = SC_W(pa, 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    scg_shake_8010a6ac(pa, v);
}

void show_character_specific_2_gfx(void* a, void* v, s32 d) {
    u8* pa = (u8*)a;
    gf32* pv = (gf32*)v;
    f32 s;

    if (SC_W(pa, 0x130) & 0x40) return;
    scg_mtx_8010a6ac(pv);
    s = PPC_FDIVS((f32)d, lbl_8027A4C4.v);
    SC_U32(0x864) = GADDR(lbl_8022342C) + 0x960u;
    if (s < lbl_8027A4B4.v) {
        s = lbl_8027A4B4.v;
    } else if (s > lbl_8027A4A8.v) {
        s = lbl_8027A4A8.v;
    }
    SC_F32(0xAF0) = s;
    SC_F32(0xAF4) = s;
    SC_F32(0xAF8) = s;
    SC_F32(0xAE0) = pv[0].v;
    SC_F32(0xAE4) = pv[1].v;
    SC_F32(0xAE8) = pv[2].v;
    fn_80110274((f32*)(lbl_8022342C + 0xAF0), (s32)SC_W(pa, 0x2B8), (s32)SC_W(pa, 0x2C0));
    SC_U32(0x860) = GADDR(pa);
    SC_U32(0x58) = 0;
    SC_U32(0x54) = SC_W(pa, 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    scg_shake_8010a6ac(pa, v);
}
#undef SC_U32
#undef SC_F32
#undef SC_W

/* RKO (29/10/26 18:21) — T5.78 (P4): los proyectiles del Kumite de SCON4 (tipo 0x15, objetos que dan las victorias:
 * fn_800D091C los lanza con fn_8010D5A0/fn_8010D4FC) y su manejador fn_8010CD14, escritos desde el asm. */
#define KP_U32(a) (DP(gu32, (a))->v)
#define KP_S32(a) (DP(gs32, (a))->v)
#define KP_S16(a) (DP(gs16, (a))->v)
#define KP_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla t (0x4000 por vuelta; srawi + clrlslwi 18,2) */
#define KP_SIN(t, a) KP_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define KP_COS(t, a) KP_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))
extern gu32 lbl_802436B8[6];             /* .bss: el parámetro d de spawn_projectile de cada objeto (fn_8010D798) */
extern gu32 lbl_802773D8;                /* .sbss: el script de los objetos (fn_8010D7B4: _SEQ_T.script) */
extern const gf64 lbl_8027A3C0;          /* 5.0 */
extern const gf32 lbl_8027A3C8;          /* 0.1 */
extern const gf32 lbl_8027A3CC;          /* 0.9 */
extern const gf32 lbl_8027A3D0;          /* 65536.0 */
extern const gf32 lbl_8027A3D4;          /* 0.0 */
extern const gf32 lbl_8027A3D8;          /* 40.0 */
extern const gf32 lbl_8027A3DC;          /* 4.0 */
extern const gf32 lbl_8027A3E0;          /* 0.034898 (2 grados) */
extern const gf32 lbl_8027A3E4;          /* 10.0 */
extern const gf32 lbl_8027A3E8;          /* 1.5707964 (pi/2) */
extern const gf64 lbl_8027A3F0;          /* 20.0 */
void* spawn_projectile(void* c, void* script, s32 a, s32 b, s32 d, s32 e, s32 f); /* eft_proj.c */
void heal_chr(void* c, s32 k);                                                   /* battle.c */
void fn_80109300(u32 set, u32 clr);
void fn_8009FD8C(void* model, void* v);  /* code_8009a044.c: v = color RGBA (4 B) */
void fn_8000AB50(s32 n);
s32 fn_8010C100(void* wp);
void fn_8010D5A0(s32 a, void* c, s32 b);

/* RKO (29/10/26 18:21) — T5.78 (P4): fn_8010CD14 (0x8010CD14, 0x7E8 B): manejador de los objetos del Kumite (p = objeto,
 * w = p + 0xC4; +0xB8 estado, w+0xBC qué objeto es, 0-5). Devuelve 1 solo al acabar (0xF0/0xF1).
 * - 0: lanzamiento desde el hueco w+0x1C/+0x1E del modelo del dueño (w+0x4 → +0x114): orientación con el giro x de
 *   0x4000 - w+0x28 y un giro y al azar ((s16)HSD_Rand()), posición = hueco + w+0x6C/+0x70/+0x74 girado (y al menos 5
 *   sobre el suelo), velocidad (0,1 + 0,9·azar/65536 en esa dirección), caída a 0, giro w+0x90 = 40 + 40·azar/65536,
 *   ángulos (+0x2C/+0x30, p+0x30 = -ángulo), el hueco 0 del objeto de golpe (+0x58) a la matriz del hueco y los flags
 *   del modelo; w+0xC0 = 0.
 * - 9: invierte la velocidad horizontal y pasa a 0xA; 0xA: vuelo (fn_8010C084), choques (fn_80107314) y
 *   fn_801080FC(0, 4.0, 2). 0xF: gira el modelo 2 grados por frame.
 * - 0x14 (recogido): el efecto en el personaje (+0x64, o su dueño con fn_8004F550): 0 cura 30 y 1 cura 50 (si vive);
 *   2 le da 600 frames de 0x1000 en +0x154 con el color 0xFF0000FF (lbl_80243688[id] = 600; w+0xC0 = él); 3 y 4 suman
 *   50 o 200 con fn_8000AB50 (solo con el bit 0x80000000 de GameCfg+0x8); 5 partículas (0, 0, 4) en w+0x3C a la altura
 *   del suelo. Después prepara la salida (w+0xEC = 2, +0x114 = 0x14, +0xF0 y +0x108 = posición, +0x10C 20 más alto) y
 *   pasa a 0x15.
 * - 0x15: con el objeto 2 cuenta los 600 frames (o hasta fn_8004F234) y devuelve el color 0xFF y el flag; con el 5,
 *   nada; con los demás (o el 2 sin personaje) espera a fn_8010C100 y pasa a 0xEE.
 * - 0xEF: cuenta p+0xC0 y vuelve a p+0xBC. 0x28, 0x32, 0x3C, 0xEE y lo demás: nada. */
s32 fn_8010CD14(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 ret = 0;

    switch (KP_S32(p + 0xB8)) {
    case 0: { /* 0x8010CDC4 */
        u32 mdl = KP_U32(w + 0x14), q, j, tb, s, ro, rc;
        gf32 m58[12], m28[12];
        s32 r25, e;
        f32 sn, cs, x, y, z, sp;

        q = KP_U32(KP_U32(w + 0x4) + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, KP_U32(q + 0x3C)), KP_S16(w + 0x1C), KP_S16(w + 0x1E)));
        PSMTXIdentity((f32*)m58);
        r25 = (s16)HSD_Rand(); /* slwi 16 + srawi 16 + addze: división exacta */
        e = (s32)(0x4000u - KP_U32(w + 0x28));
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)m28, 0x58, KP_SIN(tb, e), KP_COS(tb, e));
        PSMTXConcat((f32*)m28, (f32*)m58, (f32*)m58);
        tb = lbl_8027703C.v;
        ro = ((u32)((s32)((u32)r25 + 2u) >> 2) << 2) & 0xFFFC;           /* r31: desplazamiento del seno */
        rc = (((u32)((s32)((u32)r25 + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC; /* r30: el del coseno */
        PSMTXRotTrig((f32*)m28, 0x59, KP_F32(tb + ro), KP_F32(tb + rc));
        PSMTXConcat((f32*)m28, (f32*)m58, (f32*)m58);
        tb = lbl_8027703C.v;
        sn = KP_F32(tb + ro);
        cs = KP_F32(tb + rc);
        x = PPC_FADDS(KP_F32(j + 0xC), PPC_FMADDS(KP_F32(w + 0x6C), cs, PPC_FMULS(KP_F32(w + 0x74), sn)));
        y = PPC_FADDS(KP_F32(j + 0x1C), KP_F32(w + 0x70));
        z = PPC_FADDS(KP_F32(j + 0x2C), PPC_FMADDS(KP_F32(w + 0x6C), -sn, PPC_FMULS(KP_F32(w + 0x74), cs)));
        if ((f64)y < lbl_8027A3C0.v + (f64)fn_80062090()) { /* fcmpo + bge: con NaN no */
            y = PPC_FRSP(lbl_8027A3C0.v + (f64)fn_80062090());
        }
        KP_F32(w + 0x3C) = x;
        KP_F32(w + 0x40) = y;
        KP_F32(w + 0x44) = z;
        PSMTXCopy((f32*)m58, DP(f32, KP_U32(mdl + 0x3C) + 0x74));
        KP_U32(KP_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: 0,1 + 0,9·azar/65536 en la dirección (giro y r25, inclinación w+0x28) */
        sp = PPC_FADDS(lbl_8027A3C8.v,
                       PPC_FDIVS(PPC_FMULS(lbl_8027A3CC.v, (f32)(s32)HSD_Rand()), lbl_8027A3D0.v));
        e = KP_S32(w + 0x28);
        tb = lbl_8027703C.v;
        KP_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(sp, KP_F32(tb + ro)), KP_SIN(tb, e));
        tb = lbl_8027703C.v;
        KP_F32(w + 0x58) = PPC_FMULS(sp, -KP_COS(tb, e));
        tb = lbl_8027703C.v;
        KP_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(sp, KP_F32(tb + rc)), KP_SIN(tb, e));
        KP_F32(w + 0x84) = lbl_8027A3D4.v;
        KP_F32(w + 0x88) = lbl_8027A3D4.v;
        KP_F32(w + 0x8C) = lbl_8027A3D4.v;
        KP_F32(w + 0x90) = PPC_FADDS(lbl_8027A3D8.v,
                                     PPC_FDIVS(PPC_FMULS(lbl_8027A3D8.v, (f32)(s32)HSD_Rand()), lbl_8027A3D0.v));
        KP_S32(w + 0x2C) = r25;
        KP_U32(w + 0x30) = KP_U32(w + 0x28);
        KP_U32(p + 0x30) = 0u - KP_U32(w + 0x2C);
        KP_U32(p + 0x34) = 0;
        KP_U32(p + 0x38) = 0;
        s = KP_U32(KP_U32(p + 0x58) + 0x3C);
        KP_F32(s + 0x20) = lbl_8027A3D4.v;
        KP_F32(s + 0x24) = lbl_8027A3D4.v;
        KP_F32(s + 0x28) = lbl_8027A3D4.v;
        KP_F32(s + 0x30) = KP_F32(s + 0x20);
        KP_F32(s + 0x34) = KP_F32(s + 0x24);
        KP_F32(s + 0x38) = KP_F32(s + 0x28);
        PSMTXMultVec(DP(f32, j), DP(void, s + 0x30), DP(void, s + 0x30));
        KP_U32(KP_U32(KP_U32(p + 0x58) + 0x3C) + 0x0) |= 2;
        KP_U32(KP_U32(KP_U32(p + 0x58) + 0x3C) + 0x40) |= 2;
        KP_F32(KP_U32(mdl + 0x3C) + 0x38) = lbl_8027A3D4.v;
        KP_F32(KP_U32(mdl + 0x3C) + 0xE8) = lbl_8027A3D4.v;
        KP_F32(KP_U32(mdl + 0x3C) + 0x1A4) = lbl_8027A3D4.v;
        KP_U32(KP_U32(mdl + 0x3C) + 0x0) |= 4;
        KP_U32(KP_U32(mdl + 0x3C) + 0xB4) |= 4;
        KP_U32(KP_U32(mdl + 0x3C) + 0x168) |= 4;
        KP_U32(w + 0xC0) = 0;
        break;
    }
    case 9: /* 0x8010D108 */
        KP_F32(w + 0x54) = -KP_F32(w + 0x54);
        KP_F32(w + 0x5C) = -KP_F32(w + 0x5C);
        KP_S32(p + 0xB8) = 0xA;
        /* fallthrough */
    case 0xA: /* 0x8010D128 */
        fn_8010C084(DP(void, w));
        fn_80107314(DP(u8, p));
        fn_801080FC(0, lbl_8027A3DC.v, 2);
        break;
    case 0xF: { /* 0x8010D14C */
        u32 mdl = KP_U32(w + 0x14);

        KP_F32(KP_U32(mdl + 0x3C) + 0x38) = PPC_FADDS(KP_F32(KP_U32(mdl + 0x3C) + 0x38), lbl_8027A3E0.v);
        KP_U32(KP_U32(mdl + 0x3C) + 0x0) |= 4;
        break;
    }
    case 0x14: { /* 0x8010D178 */
        u32 c;

        if (fn_8004F550(DP(u8, KP_U32(p + 0x64))) != NULL) {
            c = GADDR(fn_8004F550(DP(u8, KP_U32(p + 0x64))));
        } else {
            c = KP_U32(p + 0x64);
        }
        switch (KP_S32(w + 0xBC)) {
        case 0:
            if (c != 0 && (KP_U32(c + 0x0) & 1)) heal_chr(DP(void, c), 0x1E);
            break;
        case 1:
            if (c != 0 && (KP_U32(c + 0x0) & 1)) heal_chr(DP(void, c), 0x32);
            break;
        case 2:
            if (c != 0 && (KP_U32(c + 0x0) & 1)) {
                if (!(KP_U32(c + 0x154) & 0x1000)) {
                    gu32 col;

                    fn_80109300(0x1000, 0);
                    KP_U32(c + 0x984) = 0xFF0000FFu;
                    col.v = KP_U32(c + 0x984);
                    fn_8009FD8C(DP(void, KP_U32(c + 0x110)), (void*)&col);
                    KP_U32(c + 0x154) |= 0x1000;
                    KP_U32(w + 0xC0) = c;
                }
                /* lbl_80243688[id] sin comprobar el índice (slwi + stwx en 32 bits) */
                KP_U32(GADDR(lbl_80243688) + (KP_U32(c + 0x4) << 2)) = 0x258;
            }
            break;
        case 3:
            if (KP_U32(GADDR(lbl_802261D8) + 0x8) & 0x80000000u) fn_8000AB50(0x32);
            break;
        case 4:
            if (KP_U32(GADDR(lbl_802261D8) + 0x8) & 0x80000000u) fn_8000AB50(0xC8);
            break;
        case 5: {
            void* g = psCreateGeneratorID(0, 0, 4);

            if (g != NULL) {
                u32 a = GADDR(psAddGeneratorAppSRT(g, 1));

                KP_F32(a + 0x24) = lbl_8027A3E4.v;
                KP_F32(a + 0x28) = lbl_8027A3E4.v;
                KP_F32(a + 0x2C) = lbl_8027A3E4.v;
                KP_F32(a + 0x14) = lbl_8027A3D4.v;
                KP_F32(a + 0x18) = lbl_8027A3E8.v;
                KP_F32(a + 0x1C) = lbl_8027A3D4.v;
                /* el asm deja además (10, 10, 10) y luego (0, pi/2, 0) en su pila: no lo lee nadie */
                KP_F32(a + 0x8) = KP_F32(w + 0x3C);
                KP_F32(a + 0xC) = KP_F32(w + 0x40);
                KP_F32(a + 0x10) = KP_F32(w + 0x44);
                KP_F32(a + 0xC) = fn_80062090();
            }
            break;
        }
        default:
            break;
        }
        KP_U32(w + 0xEC) = 2;
        KP_U32(w + 0x114) = 0x14;
        KP_F32(w + 0xF0) = KP_F32(w + 0x3C);
        KP_F32(w + 0xF4) = KP_F32(w + 0x40);
        KP_F32(w + 0xF8) = KP_F32(w + 0x44);
        KP_F32(w + 0x108) = KP_F32(w + 0x3C);
        KP_F32(w + 0x10C) = PPC_FRSP(lbl_8027A3F0.v + (f64)KP_F32(w + 0x40));
        KP_F32(w + 0x110) = KP_F32(w + 0x44);
        KP_U32(w + 0x118) = 0;
        KP_S32(p + 0xB8) = 0x15;
        break;
    }
    case 0x15: /* 0x8010D3D4 */
        switch (KP_S32(w + 0xBC)) {
        case 2: {
            u32 c = KP_U32(w + 0xC0);

            if (c != 0) {
                u32 a;

                if (fn_8010C100(DP(void, w)) != 0) fn_80109300(0x10, 0);
                a = GADDR(lbl_80243688) + (KP_U32(c + 0x4) << 2);
                KP_U32(a) = KP_U32(a) - 1; /* subic. en 32 bits */
                if (KP_S32(a) <= 0 || fn_8004F234(0) != 0) {
                    gu32 col;

                    KP_U32(c + 0x984) = 0xFF;
                    col.v = KP_U32(c + 0x984);
                    fn_8009FD8C(DP(void, KP_U32(c + 0x110)), (void*)&col);
                    KP_U32(c + 0x154) &= ~0x1000u;
                    KP_U32(w + 0xC0) = 0;
                }
            } else if (fn_8010C100(DP(void, w)) != 0) {
                KP_S32(p + 0xB8) = 0xEE;
            }
            break;
        }
        case 5:
            break;
        default:
            if (fn_8010C100(DP(void, w)) != 0) KP_S32(p + 0xB8) = 0xEE;
            break;
        }
        break;
    case 0xEF: /* 0x8010D4B4 */
        KP_U32(p + 0xC0) = KP_U32(p + 0xC0) - 1;
        if (KP_S32(p + 0xC0) <= 0) KP_U32(p + 0xB8) = KP_U32(p + 0xBC);
        break;
    case 0xF0:
        KP_S32(p + 0xB8) = 0xF1;
        /* fallthrough */
    case 0xF1:
        ret = 1;
        KP_S32(p + 0xB8) = -1;
        break;
    default: /* 0x28, 0x32, 0x3C, 0xEE y el resto */
        break;
    }
    return ret;
}

/* RKO (29/10/26 18:21) — T5.78 (P4): fn_8010D4FC (0xA4 B): un objeto al azar para c: (HSD_Rand() & 0xFFFF)·20 >> 16 (0-19):
 * 18 → objeto 0, 19 → 1, 6-8 → 2; lo demás, nada (fn_8010D5A0 con b = 2) */
void fn_8010D4FC(void* c) {
    s32 r = (s32)((HSD_Rand() & 0xFFFF) * 0x14) >> 16; /* srawi + addze: el producto no es negativo */

    if (r == 0x12) {
        fn_8010D5A0(0, c, 2);
    } else if (r == 0x13) {
        fn_8010D5A0(1, c, 2);
    } else if (r >= 6 && r < 9) {
        fn_8010D5A0(2, c, 2);
    }
}

/* RKO (29/10/26 18:21) — T5.78 (P4): fn_8010D5A0 (0x168 B): con b = 1 o 2, lanza el objeto a (0-5) para c:
 * spawn_projectile(c, script lbl_802773D8, 0x15, a, lbl_802436B8[a], b, 0x19); con otro a o b, nada */
void fn_8010D5A0(s32 a, void* c, s32 b) {
    if (b != 1 && b != 2) return;
    if (a < 0 || a > 5) return;
    spawn_projectile(c, DP(void, lbl_802773D8.v), 0x15, a, (s32)lbl_802436B8[a].v, b, 0x19);
}

/* RKO (29/10/26 18:21) — T5.78 (P4): fn_8010D798 (0x1C B): lbl_802436B8[i] = v con i < 6 (con signo: un i negativo escribe
 * antes de la tabla, como el stwx del asm) */
void fn_8010D798(s32 i, u32 v) {
    if (i >= 6) return;
    KP_U32(GADDR(lbl_802436B8) + ((u32)i << 2)) = v;
}

/* RKO (29/10/26 18:21) — T5.78 (P4): fn_8010D7B4 (8 B): el script de los objetos (lbl_802773D8) */
void fn_8010D7B4(u32 script) {
    lbl_802773D8.v = script;
}
#undef KP_U32
#undef KP_S32
#undef KP_S16
#undef KP_F32
#undef KP_SIN
#undef KP_COS

/* RKO (30/10/26 08:35) — T5.79 (P1): fn_8010D7BC, fn_8010F8B8 y fn_80112EFC, desde el asm (ningún escenario las alcanza; validadas
 * con ppcdiff, build/t579/p1/pd).
 *  - fn_8010D7BC(c) (la llama fn_800379EC, code_800376b0.c): en las 4 primeras listas de proyectiles, cada objeto con
 *    +0xCC (u8) = c+0x4 (con signo, releído en cada nodo), +0x28 ≠ 0 y +0x18 ≠ -1 → fn_800676DC(+0x58, 0xFF4040C8), el
 *    color rojo de las cajas de golpe de fn_800379EC.
 *  - fn_8010F8B8(m, a, b, v) (0x0C/05 de la VM de efectos, fn_800EED54 de code_800e657c.c): base de la dirección v en
 *    las tres primeras columnas de m, como fn_8010FB5C pero con el eje auxiliar elegido por b (0 = x, 1 = y, 2 = z):
 *    u = v × eje y w = u × v, normalizados (fb5c_cross/fb5c_norm, el mismo orden de fmuls/fmsubs); columnas (v, w, u)
 *    con a = 0, (u, v, w) con a = 1, (w, u, v) con a = 2 y nada con otro a. Con b fuera de 0-2 el asm usa el eje que
 *    hubiera en su pila (sin iniciar): el port usa (0, 0, 0) (u = w = 0 sin normalizar).
 *  - fn_80112EFC: vacía (blr); la llama 0x4B/07 (seq6.c) con c y d, que no lee. */
void fn_800676DC(void* node, u32 color);               /* model1.c */
void fn_8010D7BC(void* c);
void fn_8010F8B8(f32* m, s32 a, s32 b, f32* v);
void fn_80112EFC(void);

void fn_8010D7BC(void* c) {
    s32 i;

    for (i = 0; i < 4; i++) {
        u8* n = DP(u8, CU32(get_projectiles(i), 0x8));
        u32 o;

        while ((o = CU32(n, 0x0)) != 1) {
            u8* p = DP(u8, o);

            if ((s32)p[0xCC] == (s32)CU32(c, 0x4) && CU32(p, 0x28) != 0 && (s32)CU32(p, 0x18) != -1)
                fn_800676DC(GP_RAW(void, CU32(p, 0x58)), 0xFF4040C8u);
            n = DP(u8, CU32(n, 0x8));
        }
    }
}

void fn_8010F8B8(f32* m, s32 a, s32 b, f32* v) {
    const gf32* V = (const gf32*)v;
    const gu32* VW = (const gu32*)v;
    gf32 e[3], u[3], w[3];                             /* sp+0x14 (el eje y luego w) y sp+0x8 */
    gu32* U = (gu32*)u;
    gu32* W = (gu32*)w;
    f32 one = lbl_8027A458.v, zero = lbl_8027A45C.v;

    if (b == 0) {
        e[0].v = one;
        e[1].v = zero;
        e[2].v = zero;
    } else if (b == 1) {
        e[0].v = zero;
        e[1].v = one;
        e[2].v = zero;
    } else if (b == 2) {
        e[0].v = zero;
        e[1].v = zero;
        e[2].v = one;
    } else {
        memset(e, 0, sizeof(e));                       /* el asm: lo que haya en su pila */
    }
    fb5c_cross(u, V[0].v, V[1].v, V[2].v, e);
    fb5c_norm(u);
    fb5c_cross(w, u[0].v, u[1].v, u[2].v, V);
    fb5c_norm(w);
    if (a == 0) {
        FB5C_M(m, 0, 0) = VW[0].v;
        FB5C_M(m, 1, 0) = VW[1].v;
        FB5C_M(m, 2, 0) = VW[2].v;
        FB5C_M(m, 0, 1) = W[0].v;
        FB5C_M(m, 1, 1) = W[1].v;
        FB5C_M(m, 2, 1) = W[2].v;
        FB5C_M(m, 0, 2) = U[0].v;
        FB5C_M(m, 1, 2) = U[1].v;
        FB5C_M(m, 2, 2) = U[2].v;
    } else if (a == 1) {
        FB5C_M(m, 0, 0) = U[0].v;
        FB5C_M(m, 1, 0) = U[1].v;
        FB5C_M(m, 2, 0) = U[2].v;
        FB5C_M(m, 0, 1) = VW[0].v;
        FB5C_M(m, 1, 1) = VW[1].v;
        FB5C_M(m, 2, 1) = VW[2].v;
        FB5C_M(m, 0, 2) = W[0].v;
        FB5C_M(m, 1, 2) = W[1].v;
        FB5C_M(m, 2, 2) = W[2].v;
    } else if (a == 2) {
        FB5C_M(m, 0, 0) = W[0].v;
        FB5C_M(m, 1, 0) = W[1].v;
        FB5C_M(m, 2, 0) = W[2].v;
        FB5C_M(m, 0, 1) = U[0].v;
        FB5C_M(m, 1, 1) = U[1].v;
        FB5C_M(m, 2, 1) = U[2].v;
        FB5C_M(m, 0, 2) = VW[0].v;
        FB5C_M(m, 1, 2) = VW[1].v;
        FB5C_M(m, 2, 2) = VW[2].v;
    }
}

void fn_80112EFC(void) {
}
#endif
