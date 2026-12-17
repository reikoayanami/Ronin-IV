/* RKO (08/10/26 13:50) — T5.54: game/code_80103550.c (0x80103550-0x801078D8, G4NJDA; último tramo del hueco entre eft_scmd.c y eft_proj.c, que empieza en 0x800F7A88, desde el primer proc de fn_801043EC; sin parches de SCON4 en el hueco; decomp propio desde el asm de GNT4): efectos y proyectiles (fn_801043EC y sus procs fn_80103550/fn_80103A7C/fn_80104218, fn_80104868, fn_80106124, fn_80106188, read_projectile, fn_801074C0 y vecinas, 73 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void DeleteObj();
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
void HSD_JObjClearFlagsAll();
void HSD_JObjGetDObj();
void HSD_JObjSetFlagsAll();
void HSD_MObjCompileTev();
void HSD_Rand();
void HSD_StateInvalidate();
void M_Alloc_Full();
void PSMTXIdentity();
void PSMTXMultVec();
void PSVECMag();
void SEQ_Exec__FP6_SEQ_Ti();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskReciveMsg();
void TskSendMsg();
void fn_80014F24();
void fn_80014FBC();
void fn_80015004();
void fn_8004F234();
void fn_8004F2D8();
void fn_8004F3F0();
void fn_8004F460();
void fn_80062050();
void fn_80062090();
void fn_80063EE4();
void fn_80065C18();
void fn_80066ECC();
void fn_80070CE8();
void fn_80070DF8();
void fn_800710B0();
void fn_800D0E68();
void fn_800E36AC();
void fn_800E3888();
void fn_800E3ED4();
void fn_800E4230();
void fn_800E42F0();
void fn_800E592C();
void fn_801083B0();
void fn_80109324();
void fn_801093B8();
void fn_80114B0C();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D87D0();
void fn_801D8F38();
void fog_disable();
void get_disable_water();
void get_projectiles();
extern u8 lbl_80202BC0[];
extern u8 lbl_80202BE8[];
extern u8 lbl_80202C08[];
extern u8 lbl_80202C98[];
extern u8 lbl_80202CA8[];
extern u8 lbl_80202CB8[];
extern u8 lbl_802103A0[];
extern u8 lbl_80213478[];
extern u8 lbl_80213490[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_8024361C[];
extern u8 lbl_80243650[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802773A4[4];
extern u8 lbl_802773A8[4];
extern u8 lbl_802773AC[4];
extern u8 lbl_802773B8[4];
extern const gf64 lbl_8027A198;
extern const gf32 lbl_8027A1A0;
extern const gf32 lbl_8027A1A4;
extern const gf32 lbl_8027A1A8;
extern const gf32 lbl_8027A1AC;
extern const gf32 lbl_8027A1B0;
extern const gf32 lbl_8027A1B4;
extern const gf64 lbl_8027A1F8;
extern const gf32 lbl_8027A208;
extern const gf64 lbl_8027A218;
extern const gf64 lbl_8027A248;
extern const gf32 lbl_8027A250;
extern const gf64 lbl_8027A258;
extern const gf32 lbl_8027A260;
extern const gf32 lbl_8027A264;
extern const gf64 lbl_8027A268;
extern const gf32 lbl_8027A270;
extern const gf64 lbl_8027A278;
extern const gf32 lbl_8027A280;
extern const gf32 lbl_8027A284;
extern const gf32 lbl_8027A288;
extern const gf32 lbl_8027A28C;
extern const gf32 lbl_8027A290;
extern const gf32 lbl_8027A294;
extern const gf32 lbl_8027A298;
extern const gf32 lbl_8027A29C;
extern const gf32 lbl_8027A2A0;
extern const gf64 lbl_8027A2A8;
extern const gf64 lbl_8027A2B0;
extern const gf32 lbl_8027A2B8;
extern const gf64 lbl_8027A2C0;
extern const gf32 lbl_8027A2C8;
extern const gf32 lbl_8027A2CC;
extern const gf32 lbl_8027A2D0;
extern const gf32 lbl_8027A2D4;
extern const gf32 lbl_8027A2D8;
extern const gf32 lbl_8027A2DC;
extern const gf32 lbl_8027A2E0;
void memcpy();
void memset();
void set_current_projectile();
void sound_effect_randomize();
void sound_queue_add();
void fn_80103550();
void fn_80103590();
void fn_8010387C();
void fn_80103A7C();
void fn_80103BB8();
void fn_80103C30();
void fn_80103D78();
void fn_80103F28();
void fn_80104218();
void fn_801043EC();
void fn_80104868();
void call_zz_80014968_3();
void fn_801048C4();
void fn_80104EFC();
void fn_80105118();
void fn_80105278();
void fn_801054E8();
void fn_80105798();
void fn_80105904();
void call_zz_80014968_4();
void fn_80105AA0();
void fn_80105B9C();
void fn_80105D58();
void fn_80105E7C();
void fn_80105FD8();
void fn_80106124();
void fn_80106188();
void fn_801061D4();
void fn_80106240();
void fn_801062B0();
void fn_801063B0();
void fn_801063D0();
void fn_8010646C();
void fn_801064EC();
void fn_80106640();
void fn_801066BC();
void fn_80106758();
void fn_80106780();
void fn_801067AC();
void fn_801067B8();
void fn_801067C4();
void fn_80106814();
void fn_80106820();
void fn_80106834();
void fn_8010687C();
void fn_801068D8();
void fn_80106904();
void fn_80106930();
void fn_80106944();
void fn_80106958();
void fn_801069A8();
void fn_80106A14();
void fn_80106A30();
void fn_80106AC4();
void fn_80106C50();
void fn_80106CD0();
void fn_80106D50();
void fn_80106D68();
void fn_80106D84();
void fn_80106DA4();
void fn_80106DC4();
void fn_80106DE4();
void fn_80106E04();
void fn_80106E90();
void read_projectile_header();
void read_projectile();
void return_0();
void fn_801071BC();
void fn_801072D4();
void fn_80107314();
void fn_80107364();
void fn_8010742C();
void fn_801074C0();

asm void fn_80103550() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x14(r31)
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

asm void fn_80103590() {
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
    stfd f25, 0xb0(r1)
    psq_st f25, 0xb8(r1), 0, 0
    stw r31, 0xac(r1)
    stw r30, 0xa8(r1)
    stw r29, 0xa4(r1)
    stw r28, 0xa0(r1)
    lfs f0, lbl_8027A208(r2)
    lis r31, 0xcc01
    lwz r30, 0x2c(r4)
    frsp f28, f0
    stfs f0, 0x3c(r1)
    stfs f0, 0x48(r1)
    stfs f0, 0x54(r1)
    stfs f0, 0x60(r1)
    b lbl_80103818
lbl_80103608:
    lfs f2, 0x30(r3)
    lfs f1, 0x2c(r3)
    fneg f3, f2
    stfs f2, 0x40(r1)
    fneg f0, f1
    lwz r29, 0x24(r3)
    frsp f29, f2
    stfs f1, 0x44(r1)
    frsp f27, f0
    stfs f0, 0x38(r1)
    frsp f30, f1
    frsp f31, f3
    stfs f2, 0x4c(r1)
    stfs f1, 0x50(r1)
    stfs f3, 0x58(r1)
    stfs f0, 0x5c(r1)
    stfs f3, 0x64(r1)
    b lbl_80103808
lbl_80103650:
    lfs f12, 0x30(r5)
    li r3, 0x80
    lfs f25, 0x40(r5)
    li r4, 0x0
    fmuls f10, f28, f12
    lfs f2, 0x24(r5)
    fmuls f11, f27, f12
    lfs f1, 0x28(r5)
    fmuls f8, f30, f12
    lfs f0, 0x2c(r5)
    fmuls f9, f29, f12
    stfs f11, 0x8(r1)
    fmuls f3, f31, f12
    li r5, 0x4
    fmr f26, f11
    stfs f10, 0xc(r1)
    fmr f7, f10
    stfs f3, 0x28(r1)
    fmr f6, f9
    fmr f5, f8
    stfs f9, 0x10(r1)
    fmr f4, f10
    fmr f13, f10
    stfs f8, 0x14(r1)
    fmuls f12, f31, f12
    fctiwz f25, f25
    stfs f7, 0x18(r1)
    fadds f11, f2, f11
    stfs f6, 0x1c(r1)
    fadds f10, f1, f10
    fadds f9, f0, f9
    stfs f5, 0x20(r1)
    fadds f8, f2, f8
    fadds f5, f2, f5
    fadds f7, f1, f7
    stfs f4, 0x24(r1)
    fadds f4, f1, f4
    fadds f6, f0, f6
    stfd f25, 0x98(r1)
    fadds f3, f0, f3
    fadds f2, f2, f26
    stfs f26, 0x2c(r1)
    fadds f1, f1, f13
    fadds f0, f0, f12
    stfs f13, 0x30(r1)
    lwz r28, 0x9c(r1)
    stfs f12, 0x34(r1)
    stfs f11, 0x68(r1)
    stfs f10, 0x6c(r1)
    stfs f9, 0x70(r1)
    stfs f8, 0x74(r1)
    stfs f7, 0x78(r1)
    stfs f6, 0x7c(r1)
    stfs f5, 0x80(r1)
    stfs f4, 0x84(r1)
    stfs f3, 0x88(r1)
    stfs f2, 0x8c(r1)
    stfs f1, 0x90(r1)
    stfs f0, 0x94(r1)
    bl GXBegin
    lfs f0, 0x68(r1)
    li r6, 0xff
    lfs f1, 0x6c(r1)
    li r5, 0x0
    stfs f0, -0x8000(r31)
    li r4, 0x1
    lfs f0, 0x70(r1)
    li r3, 0x2
    stfs f1, -0x8000(r31)
    li r0, 0x3
    lfs f1, 0x74(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x78(r1)
    stb r6, -0x8000(r31)
    lfs f6, 0x7c(r1)
    stb r6, -0x8000(r31)
    lfs f5, 0x80(r1)
    stb r6, -0x8000(r31)
    lfs f4, 0x84(r1)
    stb r28, -0x8000(r31)
    lfs f3, 0x88(r1)
    stb r5, -0x8000(r31)
    lfs f2, 0x8c(r1)
    stfs f1, -0x8000(r31)
    lfs f1, 0x90(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x94(r1)
    stfs f6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r28, -0x8000(r31)
    stb r4, -0x8000(r31)
    stfs f5, -0x8000(r31)
    stfs f4, -0x8000(r31)
    stfs f3, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r28, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f0, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r28, -0x8000(r31)
    stb r0, -0x8000(r31)
    lwz r29, 0x8(r29)
lbl_80103808:
    lwz r5, 0x0(r29)
    cmplwi r5, 0x1
    bne lbl_80103650
    lwz r30, 0x8(r30)
lbl_80103818:
    lwz r3, 0x0(r30)
    cmplwi r3, 0x1
    bne lbl_80103608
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
    psq_l f25, 0xb8(r1), 0, 0
    lfd f25, 0xb0(r1)
    lwz r31, 0xac(r1)
    lwz r30, 0xa8(r1)
    lwz r29, 0xa4(r1)
    lwz r0, 0x124(r1)
    lwz r28, 0xa0(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_8010387C() {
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
    lwz r0, lbl_8027A1B0(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A1B4(r2)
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
    lwz r3, 0x10(r31)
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

asm void fn_80103A7C() {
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
    bne lbl_80103BA0
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_80103BA0
    cmpwi r0, 0xf8
    blt lbl_80103AC0
    b lbl_80103BA0
lbl_80103AC0:
    lwz r3, 0xc(r31)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bgt lbl_80103BA0
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    bne lbl_80103BA0
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80103AF4
    b lbl_80103BA0
lbl_80103AF4:
    mr r3, r30
    mr r4, r31
    bl fn_8010387C
    lis r4, lbl_80202C08@ha
    li r3, 0xd
    addi r4, r4, lbl_80202C08@l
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
    bl fn_80103590
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_80103BA0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80103BB8() {
    nofralloc
    lwz r5, 0x2c(r3)
    addi r4, r3, 0x48
    b lbl_80103C20
lbl_80103BC4:
    lwz r9, 0x24(r5)
    b lbl_80103C10
lbl_80103BCC:
    lwz r7, 0x1c(r8)
    addi r6, r8, 0xc
    lwz r5, 0x20(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r7, 0x4(r8)
    lwz r5, 0x8(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x50(r3)
    stw r6, 0x4(r5)
    stw r8, 0xc(r8)
    stw r4, 0x10(r8)
    lwz r0, 0x50(r3)
    stw r0, 0x14(r8)
    stw r6, 0x50(r3)
    lwz r9, 0x8(r9)
lbl_80103C10:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_80103BCC
    lwz r5, 0x8(r9)
lbl_80103C20:
    lwz r5, 0x0(r5)
    cmplwi r5, 0x1
    bne lbl_80103BC4
    blr
}

asm void fn_80103C30() {
    nofralloc
    cmplwi r4, 0x0
    bne lbl_80103CE4
    lwz r9, 0x44(r3)
    addi r4, r3, 0x48
    b lbl_80103C88
lbl_80103C44:
    lwz r7, 0x4(r8)
    addi r6, r8, 0xc
    lwz r5, 0x8(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r7, 0x1c(r8)
    lwz r5, 0x20(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x50(r3)
    stw r6, 0x4(r5)
    stw r8, 0xc(r8)
    stw r4, 0x10(r8)
    lwz r0, 0x50(r3)
    stw r0, 0x14(r8)
    stw r6, 0x50(r3)
    lwz r9, 0x8(r9)
lbl_80103C88:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_80103C44
    lwz r9, 0x2c(r3)
    addi r4, r3, 0x30
    b lbl_80103CD4
lbl_80103CA0:
    lwz r7, 0x8(r8)
    addi r6, r8, 0x10
    lwz r5, 0xc(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x38(r3)
    stw r6, 0x4(r5)
    stw r8, 0x10(r8)
    stw r4, 0x14(r8)
    lwz r0, 0x38(r3)
    stw r0, 0x18(r8)
    stw r6, 0x38(r3)
    lwz r9, 0x8(r9)
lbl_80103CD4:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_80103CA0
    blr
lbl_80103CE4:
    lwz r10, 0x24(r4)
    addi r5, r3, 0x48
    b lbl_80103D34
lbl_80103CF0:
    lwz r8, 0x1c(r9)
    addi r7, r9, 0xc
    lwz r6, 0x20(r9)
    stw r6, 0x8(r8)
    stw r8, 0x4(r6)
    lwz r8, 0x4(r9)
    lwz r6, 0x8(r9)
    stw r6, 0x8(r8)
    stw r8, 0x4(r6)
    lwz r6, 0x50(r3)
    stw r7, 0x4(r6)
    stw r9, 0xc(r9)
    stw r5, 0x10(r9)
    lwz r0, 0x50(r3)
    stw r0, 0x14(r9)
    stw r7, 0x50(r3)
    lwz r10, 0x8(r10)
lbl_80103D34:
    lwz r9, 0x0(r10)
    cmplwi r9, 0x1
    bne lbl_80103CF0
    lwz r7, 0x8(r4)
    addi r6, r4, 0x10
    lwz r5, 0xc(r4)
    addi r0, r3, 0x30
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x38(r3)
    stw r6, 0x4(r5)
    stw r4, 0x10(r4)
    stw r0, 0x14(r4)
    lwz r0, 0x38(r3)
    stw r0, 0x18(r4)
    stw r6, 0x38(r3)
    blr
}

asm void fn_80103D78() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    lwz r29, 0x2c(r3)
    b lbl_80103F04
lbl_80103D94:
    lwz r28, 0x24(r31)
    b lbl_80103EF4
lbl_80103D9C:
    lfs f1, 0x24(r30)
    lfs f0, 0x34(r30)
    fadds f0, f1, f0
    stfs f0, 0x24(r30)
    lfs f1, 0x28(r30)
    lfs f0, 0x38(r30)
    fadds f0, f1, f0
    stfs f0, 0x28(r30)
    lfs f1, 0x2c(r30)
    lfs f0, 0x3c(r30)
    fadds f0, f1, f0
    stfs f0, 0x2c(r30)
    lfs f1, 0x30(r30)
    lfs f0, 0x70(r31)
    fadds f0, f1, f0
    stfs f0, 0x30(r30)
    lfs f0, 0x30(r30)
    lfs f1, 0x74(r31)
    fcmpo cr0, f0, f1
    ble lbl_80103DF0
    stfs f1, 0x30(r30)
lbl_80103DF0:
    lbz r3, 0x44(r30)
    cmpwi r3, 0x1
    beq lbl_80103E4C
    bge lbl_80103E0C
    cmpwi r3, 0x0
    bge lbl_80103E18
    b lbl_80103E94
lbl_80103E0C:
    cmpwi r3, 0x3
    bge lbl_80103E94
    b lbl_80103E80
lbl_80103E18:
    lwz r0, 0x48(r30)
    clrlwi. r0, r0, 31
    beq lbl_80103E94
    lfs f1, 0x40(r30)
    addi r3, r30, 0x48
    lbz r5, 0x67(r31)
    li r4, 0x2
    fmr f2, f1
    bl fn_800E3888
    lbz r3, 0x44(r30)
    addi r0, r3, 0x1
    stb r0, 0x44(r30)
    b lbl_80103E94
lbl_80103E4C:
    lwz r0, 0x48(r30)
    clrlwi. r0, r0, 31
    beq lbl_80103E94
    lfs f1, 0x40(r30)
    addi r3, r30, 0x48
    lfs f2, lbl_8027A208(r2)
    li r4, 0x2
    lbz r5, 0x68(r31)
    bl fn_800E3888
    lbz r3, 0x44(r30)
    addi r0, r3, 0x1
    stb r0, 0x44(r30)
    b lbl_80103E94
lbl_80103E80:
    lwz r0, 0x48(r30)
    clrlwi. r0, r0, 31
    beq lbl_80103E94
    addi r0, r3, 0x1
    stb r0, 0x44(r30)
lbl_80103E94:
    addi r3, r30, 0x40
    addi r4, r30, 0x48
    bl fn_800E36AC
    lbz r0, 0x44(r30)
    cmplwi r0, 0x3
    blt lbl_80103EF0
    lwz r5, 0x4(r30)
    addi r4, r30, 0xc
    lwz r3, 0x8(r30)
    addi r0, r27, 0x48
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r5, 0x1c(r30)
    lwz r3, 0x20(r30)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x50(r27)
    stw r4, 0x4(r3)
    stw r30, 0xc(r30)
    stw r0, 0x10(r30)
    lwz r0, 0x50(r27)
    stw r0, 0x14(r30)
    stw r4, 0x50(r27)
lbl_80103EF0:
    lwz r28, 0x8(r28)
lbl_80103EF4:
    lwz r30, 0x0(r28)
    cmplwi r30, 0x1
    bne lbl_80103D9C
    lwz r29, 0x8(r29)
lbl_80103F04:
    lwz r31, 0x0(r29)
    cmplwi r31, 0x1
    bne lbl_80103D94
    lmw r27, 0xc(r1)
    li r3, 0x1
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80103F28() {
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
    stfd f26, 0x80(r1)
    psq_st f26, 0x88(r1), 0, 0
    stfd f25, 0x70(r1)
    psq_st f25, 0x78(r1), 0, 0
    stmw r20, 0x40(r1)
    lwz r6, 0xc(r3)
    mr r21, r3
    lwz r5, 0x0(r6)
    clrlwi. r0, r5, 31
    beq lbl_801041CC
    rlwinm. r0, r5, 0, 27, 27
    beq lbl_80103F90
    b lbl_801041CC
lbl_80103F90:
    lwz r0, 0x86c(r6)
    cmpwi r0, 0x0
    bgt lbl_801041CC
    lis r3, 0x8
    lwz r4, 0x130(r6)
    addi r0, r3, 0x2
    and. r0, r4, r0
    bne lbl_801041CC
    rlwinm. r0, r5, 0, 7, 7
    beq lbl_80103FC4
    lwz r0, 0x150(r6)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_801041CC
lbl_80103FC4:
    li r29, 0x0
    lwz r25, 0x2c(r21)
    lfs f31, lbl_8027A250(r2)
    mr r28, r29
    li r23, 0x0
    b lbl_801041C0
lbl_80103FDC:
    lfs f1, 0x3c(r27)
    lfs f0, 0x38(r27)
    fadds f0, f1, f0
    stfs f0, 0x3c(r27)
    lfs f0, 0x3c(r27)
    fcmpo cr0, f0, f31
    blt lbl_801041BC
    addi r0, r29, 0x40
    addi r5, r28, 0x48
    lwzx r4, r27, r0
    addi r3, r1, 0x8
    add r5, r27, r5
    lfs f0, 0xc(r4)
    stfs f0, 0x8(r1)
    lfs f0, 0x1c(r4)
    stfs f0, 0xc(r1)
    lfs f0, 0x2c(r4)
    stfs f0, 0x10(r1)
    lwz r4, 0xc(r21)
    lwz r4, 0x1b0(r4)
    bl fn_800E3ED4
    lfs f1, 0xc(r1)
    lfd f0, lbl_8027A258(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80104194
    lwz r24, 0x50(r21)
    addi r30, r21, 0x3c
    lfs f26, lbl_8027A260(r2)
    addi r31, r27, 0x1c
    lfd f27, lbl_8027A268(r2)
    li r22, 0x0
    lfd f28, lbl_8027A218(r2)
    lis r20, 0x4330
    lfs f29, lbl_8027A264(r2)
    lfs f30, lbl_8027A208(r2)
    b lbl_80104188
lbl_80104070:
    lwz r7, 0x10(r26)
    addi r6, r26, 0x18
    lwz r5, 0x14(r26)
    li r0, 0x0
    stw r20, 0x18(r1)
    addi r3, r26, 0x48
    li r4, 0x2
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x44(r21)
    stw r20, 0x20(r1)
    stw r26, 0x4(r5)
    stw r26, 0x0(r26)
    stw r30, 0x4(r26)
    lwz r5, 0x44(r21)
    stw r5, 0x8(r26)
    stw r26, 0x44(r21)
    lwz r5, 0x24(r27)
    stw r6, 0x4(r5)
    stw r26, 0x18(r26)
    stw r31, 0x1c(r26)
    lwz r5, 0x24(r27)
    stw r5, 0x20(r26)
    stw r6, 0x24(r27)
    lfs f0, 0x8(r1)
    stfs f0, 0x24(r26)
    lfs f0, 0xc(r1)
    stfs f0, 0x28(r26)
    lfs f0, 0x10(r1)
    stfs f0, 0x2c(r26)
    stfs f26, 0x28(r26)
    stb r0, 0x44(r26)
    lbz r5, 0x64(r27)
    lbz r0, 0x65(r27)
    stw r5, 0x1c(r1)
    lbz r5, 0x66(r27)
    stw r0, 0x24(r1)
    lfd f1, 0x18(r1)
    lfd f0, 0x20(r1)
    fsubs f1, f1, f27
    fsubs f2, f0, f27
    bl fn_800E3888
    lbz r0, 0x64(r27)
    stw r20, 0x28(r1)
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f27
    stfs f0, 0x40(r26)
    lfs f25, 0x78(r27)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x7c(r27)
    stw r0, 0x34(r1)
    addi r22, r22, 0x1
    fsubs f0, f0, f25
    stw r20, 0x30(r1)
    lfd f1, 0x30(r1)
    stfs f30, 0x34(r26)
    fsubs f1, f1, f28
    stfs f30, 0x38(r26)
    fmuls f0, f0, f1
    fdivs f0, f0, f29
    fadds f0, f25, f0
    stfs f0, 0x3c(r26)
    lfs f0, 0x6c(r27)
    stfs f0, 0x30(r26)
    lhz r0, 0x34(r27)
    cmpw r22, r0
    bge lbl_80104194
    lwz r24, 0x8(r24)
lbl_80104188:
    lwz r26, 0x0(r24)
    cmplwi r26, 0x1
    bne lbl_80104070
lbl_80104194:
    lfs f1, 0x3c(r27)
    addi r23, r23, 0x1
    lfs f0, lbl_8027A250(r2)
    addi r29, r29, 0x4
    addi r28, r28, 0xc
    fsubs f0, f1, f0
    stfs f0, 0x3c(r27)
    lhz r0, 0x22(r21)
    cmpw r23, r0
    bge lbl_801041CC
lbl_801041BC:
    lwz r25, 0x8(r25)
lbl_801041C0:
    lwz r27, 0x0(r25)
    cmplwi r27, 0x1
    bne lbl_80103FDC
lbl_801041CC:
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
    psq_l f26, 0x88(r1), 0, 0
    lfd f26, 0x80(r1)
    psq_l f25, 0x78(r1), 0, 0
    lfd f25, 0x70(r1)
    lmw r20, 0x40(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void fn_80104218() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    li r30, 0x0
    beq lbl_801042D8
    clrlwi. r0, r4, 31
    beq lbl_80104254
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_801043D4
lbl_80104254:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_801042D0
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_8010428C
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_8010428C
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_801043D4
lbl_8010428C:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x1c(r31)
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x58(r4)
    cmpw r3, r0
    bne lbl_801042D0
    lwz r0, 0x60(r4)
    cmpwi r0, 0x0
    beq lbl_801042B4
    b lbl_801042C4
lbl_801042B4:
    mr r3, r31
    bl fn_80103BB8
    bl TskReciveMsg
    b lbl_801042C8
lbl_801042C4:
    bl TskReciveMsg
lbl_801042C8:
    li r3, 0x0
    b lbl_801043D4
lbl_801042D0:
    li r3, 0x0
    b lbl_801043D4
lbl_801042D8:
    lwz r5, 0x4(r31)
    cmpwi r5, 0xf0
    bge lbl_801042F0
    cmpwi r5, 0x0
    beq lbl_80104340
    b lbl_801042FC
lbl_801042F0:
    cmpwi r5, 0xf2
    bge lbl_801042FC
    b lbl_80104340
lbl_801042FC:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_80104314
    li r3, 0x0
    b lbl_801043D4
lbl_80104314:
    lwz r4, 0xc(r31)
    lwz r3, 0x0(r4)
    clrlwi. r0, r3, 31
    beq lbl_80104340
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_80104340
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    ble lbl_80104340
    li r3, 0x0
    b lbl_801043D4
lbl_80104340:
    cmpwi r5, 0xf0
    beq lbl_801043A8
    bge lbl_80104364
    cmpwi r5, 0x1
    beq lbl_80104384
    bge lbl_801043D0
    cmpwi r5, 0x0
    bge lbl_8010437C
    b lbl_801043D0
lbl_80104364:
    cmpwi r5, 0xf8
    beq lbl_801043D0
    bge lbl_801043D0
    cmpwi r5, 0xf2
    bge lbl_801043D0
    b lbl_801043BC
lbl_8010437C:
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_80104384:
    mr r3, r31
    bl fn_80103F28
    mr r3, r31
    bl fn_80103D78
    cmpwi r3, 0x0
    bne lbl_801043D0
    li r0, 0xf8
    stw r0, 0x4(r31)
    b lbl_801043D0
lbl_801043A8:
    mr r3, r31
    li r4, 0x0
    bl fn_80103C30
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_801043BC:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_801043D0:
    mr r3, r30
lbl_801043D4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801043EC() {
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
    stmw r23, 0xc(r1)
    lis r5, lbl_802261D8@ha
    mr r24, r3
    addi r3, r5, lbl_802261D8@l
    mr r31, r4
    lwz r0, 0x90(r3)
    cmpwi r0, 0x17
    bne lbl_8010443C
    bl get_disable_water
    cmpwi r3, 0x0
    beq lbl_80104444
lbl_8010443C:
    li r3, 0x0
    b lbl_8010483C
lbl_80104444:
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80104460
    li r3, 0x0
    b lbl_8010483C
lbl_80104460:
    cmplwi r24, 0x0
    bne lbl_80104470
    li r3, 0x0
    b lbl_8010483C
lbl_80104470:
    lis r3, lbl_80202C98@ha
    li r4, 0x808
    addi r3, r3, lbl_80202C98@l
    bl fn_800710B0
    mr. r30, r3
    bne lbl_80104490
    li r3, 0x0
    b lbl_8010483C
lbl_80104490:
    lis r4, fn_80104218@ha
    li r3, 0x10
    addi r4, r4, fn_80104218@l
    li r5, 0x54
    bl fn_80015004
    mr. r26, r3
    bne lbl_801044B4
    li r3, 0x0
    b lbl_8010483C
lbl_801044B4:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80103A7C@ha
    li r5, 0x19
    addi r4, r4, fn_80103A7C@l
    mr r27, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_80103550@ha
    mr r3, r27
    addi r5, r4, fn_80103550@l
    mr r6, r26
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r26
    li r4, 0x0
    li r5, 0x54
    bl memset
    li r8, 0x1
    lis r3, lbl_80222BA8@ha
    stw r8, 0x24(r26)
    addi r0, r26, 0x24
    addi r7, r26, 0x30
    addi r6, r26, 0x3c
    stw r0, 0x28(r26)
    addi r5, r26, 0x48
    li r4, 0x0
    addi r3, r3, lbl_80222BA8@l
    stw r0, 0x2c(r26)
    li r0, 0x482
    stw r8, 0x30(r26)
    stw r7, 0x34(r26)
    stw r7, 0x38(r26)
    stw r8, 0x3c(r26)
    stw r6, 0x40(r26)
    stw r6, 0x44(r26)
    stw r8, 0x48(r26)
    stw r5, 0x4c(r26)
    stw r5, 0x50(r26)
    lwz r5, 0x0(r31)
    stw r5, 0x0(r26)
    stw r4, 0x4(r26)
    stw r24, 0xc(r26)
    lwz r4, 0x4(r24)
    addi r4, r4, 0x1
    stw r4, 0x18(r26)
    stw r0, 0x1c(r26)
    stw r27, 0x8(r26)
    stw r30, 0x10(r26)
    lwz r0, 0x4(r31)
    sth r0, 0x20(r26)
    lwz r0, 0x8(r31)
    sth r0, 0x22(r26)
    lhz r0, 0x20(r26)
    lhz r4, 0x22(r26)
    mulli r0, r0, 0x58
    slwi r4, r4, 7
    add r23, r4, r0
    mr r4, r23
    bl M_Alloc_Full
    mr r5, r23
    mr r23, r3
    li r4, 0x0
    bl memset
    stw r23, 0x14(r26)
    addi r3, r26, 0x30
    li r7, 0x0
    li r6, 0x1
    b lbl_80104610
lbl_801045D4:
    stw r6, 0x1c(r23)
    addi r0, r23, 0x1c
    addi r5, r23, 0x10
    addi r7, r7, 0x1
    stw r0, 0x20(r23)
    stw r0, 0x24(r23)
    lwz r4, 0x38(r26)
    stw r5, 0x4(r4)
    stw r23, 0x10(r23)
    stw r3, 0x14(r23)
    lwz r0, 0x38(r26)
    stw r0, 0x18(r23)
    stw r5, 0x38(r26)
    stw r26, 0x0(r23)
    addi r23, r23, 0x80
lbl_80104610:
    lhz r0, 0x22(r26)
    cmpw r7, r0
    blt lbl_801045D4
    addi r3, r26, 0x48
    li r6, 0x0
    b lbl_80104650
lbl_80104628:
    lwz r4, 0x50(r26)
    addi r5, r23, 0xc
    addi r6, r6, 0x1
    stw r5, 0x4(r4)
    stw r23, 0xc(r23)
    stw r3, 0x10(r23)
    lwz r0, 0x50(r26)
    stw r0, 0x14(r23)
    addi r23, r23, 0x58
    stw r5, 0x50(r26)
lbl_80104650:
    lhz r0, 0x20(r26)
    cmpw r6, r0
    blt lbl_80104628
    lwz r25, 0x38(r26)
    addi r30, r26, 0x24
    lfd f29, lbl_8027A248(r2)
    li r24, 0x0
    lfd f30, lbl_8027A1F8(r2)
    lfs f31, lbl_8027A208(r2)
    b lbl_8010482C
lbl_80104678:
    lwz r5, 0x14(r28)
    li r27, 0x0
    lwz r3, 0x18(r28)
    addi r4, r28, 0x4
    mr r23, r27
    mr r29, r28
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x2c(r26)
    stw r4, 0x4(r3)
    stw r28, 0x4(r28)
    stw r30, 0x8(r28)
    lwz r0, 0x2c(r26)
    stw r0, 0xc(r28)
    stw r4, 0x2c(r26)
    lwz r0, 0xc(r31)
    sth r0, 0x28(r28)
    lfs f0, 0x10(r31)
    fmul f0, f29, f0
    fmul f0, f0, f30
    frsp f0, f0
    stfs f0, 0x2c(r28)
    lfs f0, 0x14(r31)
    fmul f0, f29, f0
    fmul f0, f0, f30
    frsp f0, f0
    stfs f0, 0x30(r28)
    lwz r0, 0x18(r31)
    sth r0, 0x34(r28)
    lfs f0, 0x1c(r31)
    stfs f0, 0x38(r28)
    stfs f31, 0x3c(r28)
    lwz r0, 0x20(r31)
    sth r0, 0x60(r28)
    lwz r0, 0x24(r31)
    sth r0, 0x62(r28)
    lwz r0, 0x28(r31)
    stb r0, 0x64(r28)
    lwz r0, 0x2c(r31)
    stb r0, 0x65(r28)
    lwz r0, 0x30(r31)
    stb r0, 0x66(r28)
    lwz r0, 0x34(r31)
    stb r0, 0x67(r28)
    lwz r0, 0x38(r31)
    stb r0, 0x68(r28)
    lfs f0, 0x3c(r31)
    stfs f0, 0x6c(r28)
    lfs f0, 0x40(r31)
    stfs f0, 0x70(r28)
    lfs f0, 0x44(r31)
    stfs f0, 0x74(r28)
    lfs f0, 0x48(r31)
    stfs f0, 0x78(r28)
    lfs f0, 0x4c(r31)
    stfs f0, 0x7c(r28)
lbl_80104758:
    lwz r4, 0xc(r26)
    add r6, r31, r23
    lwz r5, 0x50(r6)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r6, 0x54(r6)
    bl fn_80114B0C
    stw r3, 0x40(r28)
    lwz r3, 0xc(r26)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_801047C8
    add r3, r31, r23
    lfd f3, lbl_8027A248(r2)
    lfs f0, 0x58(r3)
    lfs f1, 0x5c(r3)
    fmul f0, f3, f0
    lfs f2, 0x60(r3)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x48(r29)
    stfs f1, 0x4c(r29)
    stfs f2, 0x50(r29)
    b lbl_80104800
lbl_801047C8:
    add r3, r31, r23
    lfd f3, lbl_8027A248(r2)
    lfs f0, 0x64(r3)
    lfs f1, 0x68(r3)
    fmul f0, f3, f0
    lfs f2, 0x6c(r3)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x48(r29)
    stfs f1, 0x4c(r29)
    stfs f2, 0x50(r29)
lbl_80104800:
    addi r27, r27, 0x1
    addi r28, r28, 0x4
    cmpwi r27, 0x2
    addi r29, r29, 0xc
    addi r23, r23, 0x20
    blt lbl_80104758
    lhz r0, 0x22(r26)
    addi r24, r24, 0x1
    cmpw r24, r0
    bge lbl_80104838
    lwz r25, 0x8(r25)
lbl_8010482C:
    lwz r28, 0x0(r25)
    cmplwi r28, 0x1
    bne lbl_80104678
lbl_80104838:
    mr r3, r26
lbl_8010483C:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    psq_l f29, 0x38(r1), 0, 0
    lfd f29, 0x30(r1)
    lmw r23, 0xc(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80104868() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r5, 0x482
    stw r0, 0x14(r1)
    addi r4, r3, lbl_8022342C@l
    li r0, 0x0
    li r3, 0x800
    stw r5, 0x58(r4)
    stw r0, 0x60(r4)
    bl TskSendMsg
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_80014968_3() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl TskFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801048C4() {
    nofralloc
    stwu r1, -0x1c0(r1)
    mflr r0
    stw r0, 0x1c4(r1)
    stfd f31, 0x1b0(r1)
    psq_st f31, 0x1b8(r1), 0, 0
    stfd f30, 0x1a0(r1)
    psq_st f30, 0x1a8(r1), 0, 0
    stfd f29, 0x190(r1)
    psq_st f29, 0x198(r1), 0, 0
    stfd f28, 0x180(r1)
    psq_st f28, 0x188(r1), 0, 0
    stfd f27, 0x170(r1)
    psq_st f27, 0x178(r1), 0, 0
    stfd f26, 0x160(r1)
    psq_st f26, 0x168(r1), 0, 0
    stfd f25, 0x150(r1)
    psq_st f25, 0x158(r1), 0, 0
    stfd f24, 0x140(r1)
    psq_st f24, 0x148(r1), 0, 0
    stfd f23, 0x130(r1)
    psq_st f23, 0x138(r1), 0, 0
    stfd f22, 0x120(r1)
    psq_st f22, 0x128(r1), 0, 0
    stfd f21, 0x110(r1)
    psq_st f21, 0x118(r1), 0, 0
    stfd f20, 0x100(r1)
    psq_st f20, 0x108(r1), 0, 0
    stfd f19, 0xf0(r1)
    psq_st f19, 0xf8(r1), 0, 0
    stfd f18, 0xe0(r1)
    psq_st f18, 0xe8(r1), 0, 0
    stw r31, 0xdc(r1)
    mr r31, r4
    lwz r0, 0x10(r4)
    cmplwi r0, 0x0
    beq lbl_80104990
    lwz r3, 0x24(r31)
    addi r4, r31, 0x2c
    addi r5, r1, 0x44
    bl PSMTXMultVec
    lfs f2, lbl_8027A208(r2)
    stfs f2, 0x48(r1)
    lwz r3, 0x10(r31)
    lfs f0, 0x1a0(r3)
    lfs f1, 0x19c(r3)
    stfs f0, 0x3c(r1)
    lfs f0, 0x1a4(r3)
    stfs f1, 0x38(r1)
    stfs f0, 0x40(r1)
    stfs f2, 0x3c(r1)
    b lbl_801049D0
lbl_80104990:
    lwz r3, 0x24(r31)
    addi r4, r31, 0x2c
    addi r5, r1, 0x44
    bl PSMTXMultVec
    lfs f0, lbl_8027A208(r2)
    li r3, 0x0
    stfs f0, 0x48(r1)
    bl fn_80062050
    lfs f1, 0xc(r3)
    li r3, 0x0
    lfs f0, lbl_8027A208(r2)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    bl fn_80062050
    lfs f0, 0x2c(r3)
    stfs f0, 0x40(r1)
lbl_801049D0:
    lfs f1, 0x38(r1)
    addi r3, r1, 0x2c
    lfs f0, 0x44(r1)
    lfs f3, 0x3c(r1)
    lfs f2, 0x48(r1)
    fsubs f4, f1, f0
    lfs f1, 0x40(r1)
    lfs f0, 0x4c(r1)
    fsubs f2, f3, f2
    stfs f4, 0x2c(r1)
    fsubs f0, f1, f0
    stfs f2, 0x30(r1)
    stfs f0, 0x34(r1)
    bl PSVECMag
    lfd f0, lbl_8027A278(r2)
    fmr f31, f1
    fcmpo cr0, f1, f0
    ble lbl_80104A1C
    lfs f31, lbl_8027A270(r2)
lbl_80104A1C:
    addi r3, r1, 0x2c
    bl PSVECMag
    lfs f0, lbl_8027A208(r2)
    fcmpu cr0, f0, f1
    beq lbl_80104A60
    lfs f0, lbl_8027A250(r2)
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
    b lbl_80104AA4
lbl_80104A60:
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x2c
    lfs f0, lbl_8027A280(r2)
    fadds f0, f1, f0
    stfs f0, 0x2c(r1)
    bl PSVECMag
    lfs f0, lbl_8027A250(r2)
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
lbl_80104AA4:
    lfs f5, 0x2c(r1)
    lis r4, 0x4330
    lfs f7, 0x30(r1)
    li r3, 0x0
    lfs f30, lbl_8027A208(r2)
    fmuls f22, f5, f31
    lfs f9, 0x34(r1)
    fmuls f23, f7, f31
    lfs f12, lbl_8027A250(r2)
    fmuls f3, f5, f30
    fmuls f2, f7, f30
    fmuls f0, f9, f12
    lfs f1, lbl_8027A284(r2)
    fmsubs f6, f9, f30, f3
    lfs f4, 0x44(r1)
    fmsubs f5, f5, f12, f2
    fmsubs f0, f7, f30, f0
    fmuls f10, f6, f1
    lfs f7, lbl_8027A288(r2)
    fmuls f8, f5, f1
    lfs f18, 0x48(r1)
    fmuls f11, f0, f1
    stfs f10, 0x30(r1)
    fmuls f13, f9, f31
    lfs f31, 0x4c(r1)
    stfs f11, 0x2c(r1)
    fadds f3, f4, f22
    fadds f2, f18, f23
    lfd f9, lbl_8027A268(r2)
    stfs f8, 0x34(r1)
    fadds f1, f31, f13
    fmuls f19, f0, f7
    fmuls f20, f6, f7
    lbz r5, 0x3b(r31)
    fmuls f21, f5, f7
    lbz r0, 0x3f(r31)
    stfs f22, 0x20(r1)
    fadds f22, f3, f19
    stfs f23, 0x24(r1)
    fadds f23, f2, f20
    fadds f24, f1, f21
    lfs f7, 0x40(r31)
    stfs f13, 0x28(r1)
    fadds f25, f3, f11
    fadds f26, f2, f10
    stfs f30, 0x20(r1)
    fadds f27, f1, f8
    fadds f28, f4, f11
    stfs f12, 0x24(r1)
    fadds f29, f18, f10
    fadds f13, f31, f8
    stfs f30, 0x28(r1)
    fadds f12, f4, f19
    fadds f11, f18, f20
    stw r5, 0x84(r1)
    fadds f10, f31, f21
    stw r4, 0x80(r1)
    lfd f4, 0x80(r1)
    stw r0, 0x8c(r1)
    fsubs f8, f4, f9
    stw r4, 0x88(r1)
    lfd f4, 0x88(r1)
    fmuls f31, f8, f7
    stfs f3, 0x14(r1)
    fsubs f3, f4, f9
    stfs f2, 0x18(r1)
    fmuls f30, f3, f7
    stfs f1, 0x1c(r1)
    stfs f0, 0x8(r1)
    stfs f6, 0xc(r1)
    stfs f5, 0x10(r1)
    stfs f19, 0x20(r1)
    stfs f20, 0x24(r1)
    stfs f21, 0x28(r1)
    stfs f22, 0x50(r1)
    stfs f23, 0x54(r1)
    stfs f24, 0x58(r1)
    stfs f25, 0x5c(r1)
    stfs f26, 0x60(r1)
    stfs f27, 0x64(r1)
    stfs f28, 0x68(r1)
    stfs f29, 0x6c(r1)
    stfs f13, 0x70(r1)
    stfs f12, 0x74(r1)
    stfs f11, 0x78(r1)
    stfs f10, 0x7c(r1)
    bl fn_80062090
    lfs f0, lbl_8027A28C(r2)
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    fadds f0, f0, f1
    stfs f0, 0x78(r1)
    stfs f0, 0x6c(r1)
    stfs f0, 0x60(r1)
    stfs f0, 0x54(r1)
    bl GXBegin
    frsp f0, f22
    lis r8, 0xcc01
    fctiwz f8, f31
    lfs f1, 0x54(r1)
    fctiwz f3, f30
    li r6, 0x0
    stfs f0, -0x8000(r8)
    frsp f0, f24
    frsp f7, f27
    li r4, 0x1
    stfs f1, -0x8000(r8)
    frsp f1, f25
    frsp f6, f28
    stfs f0, -0x8000(r8)
    lfs f0, 0x60(r1)
    li r5, 0x2
    lbz r10, 0x3a(r31)
    li r0, 0x3
    lbz r9, 0x39(r31)
    li r3, 0x0
    lbz r7, 0x38(r31)
    stfd f8, 0x90(r1)
    lfs f5, 0x6c(r1)
    stb r7, -0x8000(r8)
    lwz r7, 0x94(r1)
    stb r9, -0x8000(r8)
    lfs f4, 0x70(r1)
    stb r10, -0x8000(r8)
    lfs f2, 0x74(r1)
    stb r7, -0x8000(r8)
    stb r6, -0x8000(r8)
    stfs f1, -0x8000(r8)
    lfs f1, 0x78(r1)
    stfs f0, -0x8000(r8)
    lfs f0, 0x7c(r1)
    stfs f7, -0x8000(r8)
    stfd f8, 0x98(r1)
    lbz r10, 0x3a(r31)
    lbz r9, 0x39(r31)
    lbz r6, 0x38(r31)
    lwz r7, 0x9c(r1)
    stb r6, -0x8000(r8)
    stb r9, -0x8000(r8)
    stb r10, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r4, -0x8000(r8)
    stfs f6, -0x8000(r8)
    stfs f5, -0x8000(r8)
    stfs f4, -0x8000(r8)
    stfd f3, 0xa0(r1)
    lbz r9, 0x3e(r31)
    lbz r7, 0x3d(r31)
    lbz r4, 0x3c(r31)
    lwz r6, 0xa4(r1)
    stb r4, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r9, -0x8000(r8)
    stb r6, -0x8000(r8)
    stb r5, -0x8000(r8)
    stfs f2, -0x8000(r8)
    stfs f1, -0x8000(r8)
    stfs f0, -0x8000(r8)
    stfd f3, 0xa8(r1)
    lbz r7, 0x3e(r31)
    lbz r6, 0x3d(r31)
    lbz r5, 0x3c(r31)
    lwz r4, 0xac(r1)
    stb r5, -0x8000(r8)
    stb r6, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r4, -0x8000(r8)
    stb r0, -0x8000(r8)
    bl fn_80062090
    lfs f0, lbl_8027A290(r2)
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    fadds f0, f0, f1
    li r6, 0x4
    stfs f0, 0x78(r1)
    stfs f0, 0x6c(r1)
    stfs f0, 0x60(r1)
    stfs f0, 0x54(r1)
    bl GXSetTevOrder
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    frsp f0, f22
    lis r8, 0xcc01
    fctiwz f9, f31
    li r7, 0xff
    fctiwz f3, f30
    li r5, 0x0
    stfs f0, -0x8000(r8)
    frsp f1, f24
    lfs f0, 0x54(r1)
    frsp f7, f27
    stfd f9, 0xb0(r1)
    li r4, 0x1
    lfs f8, 0x60(r1)
    stfs f0, -0x8000(r8)
    frsp f0, f25
    lwz r6, 0xb4(r1)
    frsp f6, f28
    stfs f1, -0x8000(r8)
    li r3, 0x2
    lfs f5, 0x6c(r1)
    stb r7, -0x8000(r8)
    li r0, 0x3
    lfs f4, 0x70(r1)
    stb r7, -0x8000(r8)
    lfs f2, 0x74(r1)
    stb r7, -0x8000(r8)
    lfs f1, 0x78(r1)
    stb r6, -0x8000(r8)
    stb r5, -0x8000(r8)
    stfs f0, -0x8000(r8)
    lfs f0, 0x7c(r1)
    stfs f8, -0x8000(r8)
    stfs f7, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r7, -0x8000(r8)
    stfd f9, 0xb8(r1)
    lwz r5, 0xbc(r1)
    stb r7, -0x8000(r8)
    stb r5, -0x8000(r8)
    stb r4, -0x8000(r8)
    stfs f6, -0x8000(r8)
    stfs f5, -0x8000(r8)
    stfs f4, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r7, -0x8000(r8)
    stfd f3, 0xc0(r1)
    lwz r4, 0xc4(r1)
    stb r7, -0x8000(r8)
    stb r4, -0x8000(r8)
    stb r3, -0x8000(r8)
    stfs f2, -0x8000(r8)
    stfs f1, -0x8000(r8)
    stfs f0, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r7, -0x8000(r8)
    stfd f3, 0xc8(r1)
    lwz r3, 0xcc(r1)
    stb r7, -0x8000(r8)
    stb r3, -0x8000(r8)
    stb r0, -0x8000(r8)
    psq_l f31, 0x1b8(r1), 0, 0
    lfd f31, 0x1b0(r1)
    psq_l f30, 0x1a8(r1), 0, 0
    lfd f30, 0x1a0(r1)
    psq_l f29, 0x198(r1), 0, 0
    lfd f29, 0x190(r1)
    psq_l f28, 0x188(r1), 0, 0
    lfd f28, 0x180(r1)
    psq_l f27, 0x178(r1), 0, 0
    lfd f27, 0x170(r1)
    psq_l f26, 0x168(r1), 0, 0
    lfd f26, 0x160(r1)
    psq_l f25, 0x158(r1), 0, 0
    lfd f25, 0x150(r1)
    psq_l f24, 0x148(r1), 0, 0
    lfd f24, 0x140(r1)
    psq_l f23, 0x138(r1), 0, 0
    lfd f23, 0x130(r1)
    psq_l f22, 0x128(r1), 0, 0
    lfd f22, 0x120(r1)
    psq_l f21, 0x118(r1), 0, 0
    lfd f21, 0x110(r1)
    psq_l f20, 0x108(r1), 0, 0
    lfd f20, 0x100(r1)
    psq_l f19, 0xf8(r1), 0, 0
    lfd f19, 0xf0(r1)
    psq_l f18, 0xe8(r1), 0, 0
    lfd f18, 0xe0(r1)
    lwz r0, 0x1c4(r1)
    lwz r31, 0xdc(r1)
    mtlr r0
    addi r1, r1, 0x1c0
    blr
}

asm void fn_80104EFC() {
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
    lwz r0, lbl_8027A1A8(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A1AC(r2)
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
    li r5, 0x5
    li r6, 0x0
    bl GXSetBlendMode
    lwz r3, 0x14(r31)
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    lwz r3, 0x4(r3)
    li r7, 0x0
    bl fn_800E592C
    lwz r3, 0x14(r31)
    li r4, 0x1
    li r5, 0x0
    li r6, 0x1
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

asm void fn_80105118() {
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
    bne lbl_80105260
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_80105260
    lwz r5, 0xc(r31)
    lwz r0, 0x868(r5)
    cmpwi r0, 0x0
    bgt lbl_80105260
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_80105260
    lis r3, 0x8
    lwz r4, 0x130(r5)
    addi r0, r3, 0x2
    and. r0, r4, r0
    bne lbl_80105260
    lwz r0, 0x14c(r5)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_80105260
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x8(r3)
    cmpwi r0, 0x9
    bge lbl_80105260
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_80105260
    mr r3, r30
    mr r4, r31
    bl fn_80104EFC
    lis r4, lbl_80202BE8@ha
    li r3, 0xd
    addi r4, r4, lbl_80202BE8@l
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
    bl fn_801048C4
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_80105260:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80105278() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    mr r30, r3
    beq lbl_80105340
    clrlwi. r0, r4, 31
    beq lbl_801052B4
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_801054D0
lbl_801052B4:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80105338
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_801052EC
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_801052EC
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_801054D0
lbl_801052EC:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x1c(r30)
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x54(r4)
    cmpw r3, r0
    bne lbl_80105338
    lwz r3, 0x58(r4)
    lwz r0, 0x18(r30)
    cmpw r3, r0
    bne lbl_80105338
    lwz r0, 0x64(r4)
    cmpwi r0, 0x0
    beq lbl_80105324
    b lbl_8010532C
lbl_80105324:
    bl TskReciveMsg
    b lbl_80105330
lbl_8010532C:
    bl TskReciveMsg
lbl_80105330:
    li r3, 0x0
    b lbl_801054D0
lbl_80105338:
    li r3, 0x0
    b lbl_801054D0
lbl_80105340:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf2
    bge lbl_80105354
    cmpwi r0, 0xf0
    bge lbl_80105384
lbl_80105354:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_8010536C
    li r3, 0x0
    b lbl_801054D0
lbl_8010536C:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80105384
    li r3, 0x0
    b lbl_801054D0
lbl_80105384:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x3
    beq lbl_8010548C
    bge lbl_801053AC
    cmpwi r0, 0x1
    beq lbl_801053CC
    bge lbl_80105424
    cmpwi r0, 0x0
    bge lbl_801053C4
    b lbl_801054CC
lbl_801053AC:
    cmpwi r0, 0xf1
    beq lbl_801054B8
    bge lbl_801054CC
    cmpwi r0, 0xf0
    bge lbl_801054B0
    b lbl_801054CC
lbl_801053C4:
    li r0, 0x1
    stw r0, 0x4(r30)
lbl_801053CC:
    lwz r3, 0xc(r30)
    lwz r3, 0x40(r3)
    cmplwi r3, 0x0
    beq lbl_801053EC
    lwz r0, 0x10(r30)
    cmplw r3, r0
    beq lbl_801053EC
    stw r3, 0x10(r30)
lbl_801053EC:
    lwz r3, 0xc(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8010540C
    li r3, 0x3c
    li r0, 0x2
    stw r3, 0x20(r30)
    stw r0, 0x4(r30)
lbl_8010540C:
    bl fn_800D0E68
    cmpwi r3, 0x0
    beq lbl_801054CC
    li r0, 0x0
    stw r0, 0x10(r30)
    b lbl_801054CC
lbl_80105424:
    lwz r3, 0x20(r30)
    subic. r0, r3, 0x1
    stw r0, 0x20(r30)
    bgt lbl_8010543C
    li r0, 0x3
    stw r0, 0x4(r30)
lbl_8010543C:
    lwz r3, 0x20(r30)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_8027A218(r2)
    stw r0, 0xc(r1)
    lfs f0, lbl_8027A294(r2)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0x40(r30)
    lwz r3, 0xc(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_801054CC
    lfs f0, lbl_8027A250(r2)
    li r0, 0x1
    stfs f0, 0x40(r30)
    stw r0, 0x4(r30)
    b lbl_801054CC
lbl_8010548C:
    lwz r3, 0xc(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_801054CC
    lfs f0, lbl_8027A250(r2)
    li r0, 0x1
    stfs f0, 0x40(r30)
    stw r0, 0x4(r30)
    b lbl_801054CC
lbl_801054B0:
    li r0, 0xf1
    stw r0, 0x4(r30)
lbl_801054B8:
    lwz r3, 0x8(r30)
    bl fn_801D7E68
    li r0, -0x1
    li r31, 0x1
    stw r0, 0x4(r30)
lbl_801054CC:
    mr r3, r31
lbl_801054D0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801054E8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    mr r30, r3
    beq lbl_801055B0
    clrlwi. r0, r4, 31
    beq lbl_80105524
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_80105780
lbl_80105524:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_801055A8
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_8010555C
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_8010555C
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_80105780
lbl_8010555C:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x1c(r30)
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x54(r4)
    cmpw r3, r0
    bne lbl_801055A8
    lwz r3, 0x58(r4)
    lwz r0, 0x18(r30)
    cmpw r3, r0
    bne lbl_801055A8
    lwz r0, 0x64(r4)
    cmpwi r0, 0x0
    beq lbl_80105594
    b lbl_8010559C
lbl_80105594:
    bl TskReciveMsg
    b lbl_801055A0
lbl_8010559C:
    bl TskReciveMsg
lbl_801055A0:
    li r3, 0x0
    b lbl_80105780
lbl_801055A8:
    li r3, 0x0
    b lbl_80105780
lbl_801055B0:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf2
    bge lbl_801055C4
    cmpwi r0, 0xf0
    bge lbl_801055F4
lbl_801055C4:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_801055DC
    li r3, 0x0
    b lbl_80105780
lbl_801055DC:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_801055F4
    li r3, 0x0
    b lbl_80105780
lbl_801055F4:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x3
    beq lbl_8010573C
    bge lbl_8010561C
    cmpwi r0, 0x1
    beq lbl_8010563C
    bge lbl_801056D4
    cmpwi r0, 0x0
    bge lbl_80105634
    b lbl_8010577C
lbl_8010561C:
    cmpwi r0, 0xf1
    beq lbl_80105768
    bge lbl_8010577C
    cmpwi r0, 0xf0
    bge lbl_80105760
    b lbl_8010577C
lbl_80105634:
    li r0, 0x1
    stw r0, 0x4(r30)
lbl_8010563C:
    lwz r3, 0xc(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8010565C
    li r3, 0x3c
    li r0, 0x2
    stw r3, 0x20(r30)
    stw r0, 0x4(r30)
lbl_8010565C:
    lwz r3, 0xc(r30)
    lwz r3, 0x40(r3)
    cmplwi r3, 0x0
    beq lbl_8010577C
    lwz r0, 0x10(r30)
    cmplw r3, r0
    beq lbl_8010577C
    stw r3, 0x10(r30)
    bl fn_801093B8
    lis r4, lbl_80202BC0@ha
    slwi r3, r3, 3
    addi r0, r4, lbl_80202BC0@l
    add r4, r0, r3
    lbz r3, 0x0(r4)
    lbz r0, 0x1(r4)
    stb r3, 0x38(r30)
    lbz r3, 0x2(r4)
    stb r0, 0x39(r30)
    lbz r0, 0x3(r4)
    stb r3, 0x3a(r30)
    lbz r3, 0x4(r4)
    stb r0, 0x3b(r30)
    lbz r0, 0x5(r4)
    stb r3, 0x3c(r30)
    lbz r3, 0x6(r4)
    stb r0, 0x3d(r30)
    lbz r0, 0x7(r4)
    stb r3, 0x3e(r30)
    stb r0, 0x3f(r30)
    b lbl_8010577C
lbl_801056D4:
    lwz r3, 0x20(r30)
    subic. r0, r3, 0x1
    stw r0, 0x20(r30)
    bgt lbl_801056EC
    li r0, 0x3
    stw r0, 0x4(r30)
lbl_801056EC:
    lwz r3, 0x20(r30)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_8027A218(r2)
    stw r0, 0xc(r1)
    lfs f0, lbl_8027A294(r2)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0x40(r30)
    lwz r3, 0xc(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8010577C
    lfs f0, lbl_8027A250(r2)
    li r0, 0x1
    stfs f0, 0x40(r30)
    stw r0, 0x4(r30)
    b lbl_8010577C
lbl_8010573C:
    lwz r3, 0xc(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8010577C
    lfs f0, lbl_8027A250(r2)
    li r0, 0x1
    stfs f0, 0x40(r30)
    stw r0, 0x4(r30)
    b lbl_8010577C
lbl_80105760:
    li r0, 0xf1
    stw r0, 0x4(r30)
lbl_80105768:
    lwz r3, 0x8(r30)
    bl fn_801D7E68
    li r0, -0x1
    li r31, 0x1
    stw r0, 0x4(r30)
lbl_8010577C:
    mr r3, r31
lbl_80105780:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80105798() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr. r30, r3
    mr r27, r4
    bne lbl_801057BC
    li r3, 0x0
    b lbl_801058F0
lbl_801057BC:
    lis r3, lbl_80202CA8@ha
    li r4, 0x808
    addi r3, r3, lbl_80202CA8@l
    bl fn_800710B0
    mr. r29, r3
    bne lbl_801057DC
    li r3, 0x0
    b lbl_801058F0
lbl_801057DC:
    lis r3, fn_80105278@ha
    lwz r5, lbl_802773A8(r13)
    addi r4, r3, fn_80105278@l
    li r3, 0x10
    bl fn_80014F24
    mr. r31, r3
    bne lbl_80105800
    li r3, 0x0
    b lbl_801058F0
lbl_80105800:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80105118@ha
    li r5, 0xf
    addi r4, r4, fn_80105118@l
    mr r28, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, call_zz_80014968_3@ha
    mr r3, r28
    addi r5, r4, call_zz_80014968_3@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x44
    bl memset
    lwz r4, 0x0(r27)
    li r3, 0x47a
    li r0, 0x0
    li r5, 0x3
    stw r4, 0x0(r31)
    li r6, -0x1
    stw r3, 0x18(r31)
    stw r0, 0x4(r31)
    stw r30, 0xc(r31)
    lwz r3, 0x4(r30)
    addi r0, r3, 0x1
    stw r0, 0x1c(r31)
    stw r28, 0x8(r31)
    stw r29, 0x14(r31)
    lwz r3, 0x114(r30)
    lwz r4, 0x110(r30)
    bl fn_80114B0C
    lis r4, lbl_80202BC0@ha
    stw r3, 0x24(r31)
    addi r5, r4, lbl_80202BC0@l
    lfs f0, lbl_8027A250(r2)
    lbz r4, 0x20(r5)
    mr r3, r31
    lbz r0, 0x21(r5)
    stb r4, 0x38(r31)
    lbz r4, 0x22(r5)
    stb r0, 0x39(r31)
    lbz r0, 0x23(r5)
    stb r4, 0x3a(r31)
    lbz r4, 0x24(r5)
    stb r0, 0x3b(r31)
    lbz r0, 0x25(r5)
    stb r4, 0x3c(r31)
    lbz r4, 0x26(r5)
    stb r0, 0x3d(r31)
    lbz r0, 0x27(r5)
    stb r4, 0x3e(r31)
    stb r0, 0x3f(r31)
    stfs f0, 0x40(r31)
lbl_801058F0:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80105904() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr. r30, r3
    mr r27, r4
    bne lbl_80105928
    li r3, 0x0
    b lbl_80105A6C
lbl_80105928:
    lis r3, lbl_80202CA8@ha
    li r4, 0x808
    addi r3, r3, lbl_80202CA8@l
    bl fn_800710B0
    mr. r29, r3
    bne lbl_80105948
    li r3, 0x0
    b lbl_80105A6C
lbl_80105948:
    lis r3, fn_801054E8@ha
    lwz r5, lbl_802773A8(r13)
    addi r4, r3, fn_801054E8@l
    li r3, 0x10
    bl fn_80014F24
    mr. r31, r3
    bne lbl_8010596C
    li r3, 0x0
    b lbl_80105A6C
lbl_8010596C:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80105118@ha
    li r5, 0xf
    addi r4, r4, fn_80105118@l
    mr r28, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, call_zz_80014968_3@ha
    mr r3, r28
    addi r5, r4, call_zz_80014968_3@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x44
    bl memset
    lwz r4, 0x0(r27)
    li r3, 0x47a
    li r0, 0x0
    li r5, 0x3
    stw r4, 0x0(r31)
    li r6, -0x1
    stw r3, 0x18(r31)
    stw r0, 0x4(r31)
    stw r30, 0xc(r31)
    lwz r3, 0x4(r30)
    addi r0, r3, 0x1
    stw r0, 0x1c(r31)
    stw r28, 0x8(r31)
    stw r29, 0x14(r31)
    lwz r3, 0x114(r30)
    lwz r4, 0x110(r30)
    bl fn_80114B0C
    stw r3, 0x24(r31)
    lwz r3, 0x40(r30)
    bl fn_801093B8
    lis r4, lbl_80202BC0@ha
    slwi r3, r3, 3
    addi r0, r4, lbl_80202BC0@l
    lfs f0, lbl_8027A250(r2)
    add r5, r0, r3
    mr r3, r31
    lbz r4, 0x0(r5)
    lbz r0, 0x1(r5)
    stb r4, 0x38(r31)
    lbz r4, 0x2(r5)
    stb r0, 0x39(r31)
    lbz r0, 0x3(r5)
    stb r4, 0x3a(r31)
    lbz r4, 0x4(r5)
    stb r0, 0x3b(r31)
    lbz r0, 0x5(r5)
    stb r4, 0x3c(r31)
    lbz r4, 0x6(r5)
    stb r0, 0x3d(r31)
    lbz r0, 0x7(r5)
    stb r4, 0x3e(r31)
    stb r0, 0x3f(r31)
    stfs f0, 0x40(r31)
lbl_80105A6C:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void call_zz_80014968_4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl TskFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80105AA0() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    mr r31, r4
    addi r5, r1, 0x8
    lwz r3, 0x18(r4)
    addi r4, r31, 0x1c
    bl PSMTXMultVec
    li r3, 0x0
    bl fn_80062090
    lfs f0, lbl_8027A298(r2)
    li r3, 0xa0
    lfs f31, lbl_8027A208(r2)
    li r4, 0x0
    fadds f0, f0, f1
    li r5, 0xe
    stfs f0, 0xc(r1)
    bl GXBegin
    lfs f6, 0x8(r1)
    lis r5, 0xcc01
    li r4, 0x0
    li r0, 0xd
    stfs f6, -0x8000(r5)
    li r3, 0x1
    lfs f3, lbl_8027A29C(r2)
    lfs f4, 0xc(r1)
    lfs f0, lbl_8027A2A0(r2)
    stfs f4, -0x8000(r5)
    lfs f5, 0x10(r1)
    stfs f5, -0x8000(r5)
    stb r4, -0x8000(r5)
    lwz r6, lbl_8027703C(r13)
    mtctr r0
lbl_80105B30:
    fmuls f1, f3, f31
    lfs f7, 0x28(r31)
    fadds f31, f31, f0
    fctiwz f1, f1
    stfd f1, 0x18(r1)
    lwz r4, 0x1c(r1)
    addi r0, r4, 0x2
    srawi r4, r0, 2
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    lfsx f1, r6, r0
    lfsx f2, r6, r4
    fmadds f1, f7, f1, f6
    fmadds f2, f7, f2, f5
    stfs f1, -0x8000(r5)
    stfs f4, -0x8000(r5)
    stfs f2, -0x8000(r5)
    stb r3, -0x8000(r5)
    bdnz lbl_80105B30
    psq_l f31, 0x38(r1), 0, 0
    lwz r0, 0x44(r1)
    lfd f31, 0x30(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80105B9C() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r3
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
    lwz r0, lbl_8027A1A0(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A1A4(r2)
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
    li r5, 0x5
    li r6, 0x0
    bl GXSetBlendMode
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
    addi r3, r1, 0x10
    bl PSMTXIdentity
    addi r3, r1, 0x10
    li r4, 0x1e
    li r5, 0x1
    bl GXLoadTexMtxImm
    mr r3, r31
    addi r4, r1, 0x10
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x10
    li r4, 0x0
    bl GXLoadPosMtxImm
    li r3, 0x0
    bl GXSetCurrentMtx
    li r3, 0x0
    bl GXSetCullMode
    bl fn_80066ECC
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80105D58() {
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
    bne lbl_80105E64
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_80105E64
    lwz r5, 0xc(r31)
    lwz r0, 0x868(r5)
    cmpwi r0, 0x0
    bgt lbl_80105E64
    lwz r6, 0x0(r5)
    clrlwi. r0, r6, 31
    beq lbl_80105E64
    lis r3, 0x8
    lwz r4, 0x130(r5)
    addi r0, r3, 0x2
    and. r0, r4, r0
    bne lbl_80105E64
    lwz r0, 0x14c(r5)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_80105E64
    rlwinm. r0, r6, 0, 7, 7
    beq lbl_80105DE0
    lwz r0, 0x150(r5)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80105E64
lbl_80105DE0:
    mr r3, r30
    mr r4, r31
    bl fn_80105B9C
    li r3, 0xb
    la r4, lbl_8027A198(r2)
    li r5, 0x4
    bl GXSetArray
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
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
    mr r3, r30
    mr r4, r31
    bl fn_80105AA0
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_80105E64:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80105E7C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x0
    beq lbl_80105F40
    clrlwi. r0, r4, 31
    beq lbl_80105EB4
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80105FC4
lbl_80105EB4:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80105F38
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_80105EEC
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_80105EEC
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80105FC4
lbl_80105EEC:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x14(r31)
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x54(r4)
    cmpw r3, r0
    bne lbl_80105F38
    lwz r3, 0x58(r4)
    lwz r0, 0x10(r31)
    cmpw r3, r0
    bne lbl_80105F38
    lwz r0, 0x64(r4)
    cmpwi r0, 0x0
    beq lbl_80105F24
    b lbl_80105F2C
lbl_80105F24:
    bl TskReciveMsg
    b lbl_80105F30
lbl_80105F2C:
    bl TskReciveMsg
lbl_80105F30:
    li r3, 0x0
    b lbl_80105FC4
lbl_80105F38:
    li r3, 0x0
    b lbl_80105FC4
lbl_80105F40:
    lwz r5, 0x4(r31)
    cmpwi r5, 0xf2
    bge lbl_80105F54
    cmpwi r5, 0xf0
    bge lbl_80105F6C
lbl_80105F54:
    lis r4, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r4)
    cmpwi r0, 0x0
    beq lbl_80105F6C
    li r3, 0x0
    b lbl_80105FC4
lbl_80105F6C:
    cmpwi r5, 0xf0
    beq lbl_80105FA8
    bge lbl_80105F90
    cmpwi r5, 0x1
    beq lbl_80105FC4
    bge lbl_80105FC4
    cmpwi r5, 0x0
    bge lbl_80105F9C
    b lbl_80105FC4
lbl_80105F90:
    cmpwi r5, 0xf2
    bge lbl_80105FC4
    b lbl_80105FB0
lbl_80105F9C:
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_80105FC4
lbl_80105FA8:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_80105FB0:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r3, 0x1
    stw r0, 0x4(r31)
lbl_80105FC4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80105FD8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802233A8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    addi r3, r5, lbl_802233A8@l
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_80106018
    li r3, 0x0
    b lbl_80106104
lbl_80106018:
    cmplwi r30, 0x0
    bne lbl_80106028
    li r3, 0x0
    b lbl_80106104
lbl_80106028:
    lis r3, fn_80105E7C@ha
    lwz r5, lbl_802773AC(r13)
    addi r4, r3, fn_80105E7C@l
    li r3, 0x10
    bl fn_80014F24
    mr. r28, r3
    bne lbl_8010604C
    li r3, 0x0
    b lbl_80106104
lbl_8010604C:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80105D58@ha
    li r5, 0xf
    addi r4, r4, fn_80105D58@l
    mr r29, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, call_zz_80014968_4@ha
    mr r3, r29
    addi r5, r4, call_zz_80014968_4@l
    mr r6, r28
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r28
    li r4, 0x0
    li r5, 0x2c
    bl memset
    lwz r4, 0x0(r31)
    li r3, 0x479
    li r0, 0x0
    lfd f2, lbl_8027A248(r2)
    stw r4, 0x0(r28)
    li r5, 0x3
    lfd f0, lbl_8027A1F8(r2)
    li r6, -0x1
    stw r3, 0x10(r28)
    stw r0, 0x4(r28)
    stw r30, 0xc(r28)
    lwz r3, 0x4(r30)
    addi r0, r3, 0x1
    stw r0, 0x14(r28)
    stw r29, 0x8(r28)
    lfs f1, 0x4(r31)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x28(r28)
    lwz r3, 0x114(r30)
    lwz r4, 0x110(r30)
    bl fn_80114B0C
    stw r3, 0x18(r28)
    mr r3, r28
lbl_80106104:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80106124() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    lwz r4, lbl_802773A4(r13)
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    lis r3, lbl_80222BA8@ha
    stw r0, lbl_802773A4(r13)
    addi r3, r3, lbl_80222BA8@l
    lwz r4, lbl_802773A8(r13)
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    lis r3, lbl_80222BA8@ha
    stw r0, lbl_802773A8(r13)
    addi r3, r3, lbl_80222BA8@l
    lwz r4, lbl_802773AC(r13)
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_802773AC(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80106188() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0xc
    li r4, 0x2c
    stw r0, 0x14(r1)
    bl fn_80014FBC
    stw r3, lbl_802773AC(r13)
    li r3, 0x4
    li r4, 0x44
    bl fn_80014FBC
    stw r3, lbl_802773A8(r13)
    li r3, 0x4
    li r4, 0x3c
    bl fn_80014FBC
    stw r3, lbl_802773A4(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801061D4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r6, r3
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r5, lbl_802773B8(r13)
    lwz r31, 0xc8(r5)
    lwz r0, 0x130(r31)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_80106228
    mr r3, r31
    mr r4, r6
    li r5, 0x0
    bl sound_effect_randomize
    cmpwi r3, 0x0
    blt lbl_80106228
    stw r3, 0x828(r31)
    slwi r0, r30, 8
    stw r0, 0x82c(r31)
lbl_80106228:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80106240() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    rlwinm r0, r4, 0, 20, 23
    cmpwi r0, 0xb00
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0xc8(r3)
    bne lbl_8010628C
    lwz r7, 0x844(r3)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r7, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r4, r0
    bl sound_queue_add
    b lbl_801062A0
lbl_8010628C:
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_801062A0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801062B0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    lwz r4, 0x12c(r3)
    lwz r0, 0x128(r3)
    cmpw r4, r0
    bge lbl_801062D8
    addi r0, r4, 0x1
    stw r0, 0x12c(r3)
    b lbl_801062E0
lbl_801062D8:
    li r3, 0x1
    b lbl_801063A0
lbl_801062E0:
    lbz r0, 0x11c(r3)
    cmpwi r0, 0x1
    beq lbl_80106348
    bge lbl_8010639C
    cmpwi r0, 0x0
    bge lbl_80106300
    b lbl_8010639C
    b lbl_8010639C
lbl_80106300:
    lwz r5, 0x128(r3)
    lis r4, 0x4330
    lwz r3, 0x12c(r3)
    xoris r0, r5, 0x8000
    stw r4, 0x8(r1)
    subf r3, r3, r5
    lfd f2, lbl_8027A2A8(r2)
    xoris r3, r3, 0x8000
    stw r0, 0x14(r1)
    stw r3, 0xc(r1)
    stw r4, 0x10(r1)
    lfd f1, 0x8(r1)
    lfd f0, 0x10(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    bl fn_8010646C
    b lbl_8010639C
lbl_80106348:
    lwz r5, 0x12c(r3)
    lis r4, 0x4330
    lwz r0, 0x128(r3)
    xoris r5, r5, 0x8000
    stw r4, 0x10(r1)
    xoris r0, r0, 0x8000
    lfs f4, 0x120(r3)
    stw r5, 0x14(r1)
    lfs f0, 0x124(r3)
    lfd f3, lbl_8027A2A8(r2)
    lfd f2, 0x10(r1)
    fsubs f1, f0, f4
    stw r0, 0xc(r1)
    fsubs f2, f2, f3
    stw r4, 0x8(r1)
    lfd f0, 0x8(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fdivs f0, f1, f0
    fadds f1, f4, f0
    bl fn_801064EC
lbl_8010639C:
    li r3, 0x0
lbl_801063A0:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801063B0() {
    nofralloc
    lwz r5, lbl_802773B8(r13)
    li r0, 0x0
    stb r3, 0x1e0(r5)
    stfs f1, 0x1e4(r5)
    stfs f2, 0x1e8(r5)
    stw r4, 0x1ec(r5)
    stw r0, 0x1f0(r5)
    blr
}

asm void fn_801063D0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    lwz r3, lbl_802773B8(r13)
    lwz r27, 0xdc(r3)
    lwz r26, 0xd8(r3)
    lwz r3, 0x38(r27)
    subi r30, r3, 0x1
    mulli r31, r30, 0xb4
    b lbl_80106450
lbl_801063FC:
    lwz r4, 0x3c(r27)
    addi r0, r31, 0xb0
    lwz r3, 0x3c(r26)
    lwzx r29, r4, r0
    lwzx r28, r3, r0
    b lbl_80106440
lbl_80106414:
    lwz r3, 0x8(r28)
    li r5, 0x14
    lwz r4, 0x8(r29)
    lwz r3, 0xc(r3)
    lwz r4, 0xc(r4)
    bl memcpy
    lwz r4, 0x8(r29)
    lwz r3, 0x8(r28)
    lwz r0, 0x4(r4)
    stw r0, 0x4(r3)
    lwz r28, 0x4(r28)
lbl_80106440:
    cmplwi r28, 0x0
    bne lbl_80106414
    subi r31, r31, 0xb4
    subi r30, r30, 0x1
lbl_80106450:
    cmpwi r30, 0x0
    bge lbl_801063FC
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010646C() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    li r6, 0x0
    li r5, 0x0
    lwz r10, 0xd8(r3)
    lwz r9, 0xdc(r3)
    lwz r0, 0x0(r10)
    ori r0, r0, 0x4000
    stw r0, 0x0(r10)
    b lbl_801064DC
lbl_80106490:
    lwz r4, 0x3c(r9)
    addi r0, r5, 0xb0
    lwz r3, 0x3c(r10)
    lwzx r7, r4, r0
    lwzx r8, r3, r0
    b lbl_801064CC
lbl_801064A8:
    lwz r4, 0x8(r7)
    lwz r3, 0x8(r8)
    lwz r4, 0xc(r4)
    lwz r3, 0xc(r3)
    lfs f0, 0xc(r4)
    fmuls f0, f1, f0
    stfs f0, 0xc(r3)
    lwz r7, 0x4(r7)
    lwz r8, 0x4(r8)
lbl_801064CC:
    cmplwi r7, 0x0
    bne lbl_801064A8
    addi r5, r5, 0xb4
    addi r6, r6, 0x1
lbl_801064DC:
    lwz r0, 0x38(r9)
    cmpw r6, r0
    blt lbl_80106490
    blr
}

asm void fn_801064EC() {
    nofralloc
    stwu r1, -0x50(r1)
    li r4, 0x0
    lfd f2, lbl_8027A2B0(r2)
    li r3, 0x0
    lwz r5, lbl_802773B8(r13)
    lis r0, 0x4330
    lwz r8, 0xd8(r5)
    lwz r7, 0xdc(r5)
    lwz r5, 0x0(r8)
    ori r5, r5, 0x4000
    stw r5, 0x0(r8)
    b lbl_8010662C
lbl_8010651C:
    lwz r5, 0x3c(r7)
    addi r9, r3, 0xb0
    lwz r6, 0x3c(r8)
    lwzx r5, r5, r9
    lwzx r6, r6, r9
    b lbl_8010661C
lbl_80106534:
    lwz r10, 0x8(r5)
    lwz r9, 0x8(r6)
    lwz r10, 0xc(r10)
    stw r0, 0x8(r1)
    lbz r10, 0x4(r10)
    lwz r9, 0xc(r9)
    stw r10, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x18(r1)
    fsubs f0, f0, f2
    stw r0, 0x28(r1)
    fmuls f0, f1, f0
    stw r0, 0x38(r1)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r10, 0x14(r1)
    stb r10, 0x4(r9)
    lwz r10, 0x8(r5)
    lwz r9, 0x8(r6)
    lwz r10, 0xc(r10)
    lwz r9, 0xc(r9)
    lbz r10, 0x5(r10)
    stw r10, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r10, 0x24(r1)
    stb r10, 0x5(r9)
    lwz r10, 0x8(r5)
    lwz r9, 0x8(r6)
    lwz r10, 0xc(r10)
    lwz r9, 0xc(r9)
    lbz r10, 0x6(r10)
    stw r10, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r10, 0x34(r1)
    stb r10, 0x6(r9)
    lwz r10, 0x8(r5)
    lwz r9, 0x8(r6)
    lwz r10, 0xc(r10)
    lwz r9, 0xc(r9)
    lbz r10, 0x7(r10)
    stw r10, 0x3c(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r10, 0x44(r1)
    stb r10, 0x7(r9)
    lwz r5, 0x4(r5)
    lwz r6, 0x4(r6)
lbl_8010661C:
    cmplwi r5, 0x0
    bne lbl_80106534
    addi r3, r3, 0xb4
    addi r4, r4, 0x1
lbl_8010662C:
    lwz r5, 0x38(r7)
    cmpw r4, r5
    blt lbl_8010651C
    addi r1, r1, 0x50
    blr
}

asm void fn_80106640() {
    nofralloc
    lwz r5, lbl_802773B8(r13)
    nor r7, r4, r4
    li r8, 0x0
    li r6, 0x0
    lwz r10, 0xdc(r5)
    lwz r11, 0xd8(r5)
    b lbl_801066AC
lbl_8010665C:
    lwz r5, 0x3c(r10)
    addi r0, r6, 0xb0
    lwz r4, 0x3c(r11)
    lwzx r5, r5, r0
    lwzx r9, r4, r0
    b lbl_8010669C
lbl_80106674:
    lwz r4, 0x8(r9)
    lwz r0, 0x4(r4)
    or r0, r0, r3
    stw r0, 0x4(r4)
    lwz r4, 0x8(r9)
    lwz r0, 0x4(r4)
    and r0, r0, r7
    stw r0, 0x4(r4)
    lwz r5, 0x4(r5)
    lwz r9, 0x4(r9)
lbl_8010669C:
    cmplwi r5, 0x0
    bne lbl_80106674
    addi r6, r6, 0xb4
    addi r8, r8, 0x1
lbl_801066AC:
    lwz r0, 0x38(r10)
    cmpw r8, r0
    blt lbl_8010665C
    blr
}

asm void fn_801066BC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mulli r31, r3, 0xb4
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r5
    lwz r6, lbl_802773B8(r13)
    lwz r30, 0xd8(r6)
    lwz r0, 0x3c(r30)
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjSetFlagsAll
    lwz r0, 0x3c(r30)
    mr r4, r29
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjClearFlagsAll
    lwz r0, 0x3c(r30)
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjGetDObj
    mr r31, r3
    b lbl_80106734
lbl_80106720:
    cmplwi r31, 0x0
    beq lbl_80106730
    lwz r3, 0x8(r31)
    bl HSD_MObjCompileTev
lbl_80106730:
    lwz r31, 0x4(r31)
lbl_80106734:
    cmplwi r31, 0x0
    bne lbl_80106720
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80106758() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0xd8(r3)
    bl fn_80065C18
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80106780() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lfs f1, lbl_8027A2B8(r2)
    stw r0, 0x14(r1)
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0xd8(r3)
    bl fn_80063EE4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801067AC() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0xb8(r3)
    blr
}

asm void fn_801067B8() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    lha r3, 0x144(r3)
    blr
}

asm void fn_801067C4() {
    nofralloc
    stwu r1, -0x20(r1)
    frsp f0, f1
    lfs f2, lbl_8027A2B8(r2)
    lwz r3, lbl_802773B8(r13)
    stfs f1, 0x8(r1)
    lwz r4, 0xd8(r3)
    stfs f1, 0xc(r1)
    lwz r3, 0x3c(r4)
    stfs f1, 0x10(r1)
    stfs f0, 0x14(r3)
    stfs f0, 0x18(r3)
    stfs f0, 0x1c(r3)
    stfs f2, 0x20(r3)
    lwz r3, 0x3c(r4)
    stfs f2, 0x14(r1)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x80
    stw r0, 0x0(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_80106814() {
    nofralloc
    lwz r3, lbl_802773B8(r13)
    lwz r3, 0x68(r3)
    blr
}

asm void fn_80106820() {
    nofralloc
    lwz r5, lbl_802773B8(r13)
    sth r3, 0xe2(r5)
    lwz r3, lbl_802773B8(r13)
    sth r4, 0xe4(r3)
    blr
}

asm void fn_80106834() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80106844
    li r3, 0x0
    blr
lbl_80106844:
    lwz r6, 0xc8(r3)
    lwz r6, 0x114(r6)
    lwz r0, 0x0(r6)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80106868
    neg r0, r4
    slwi r0, r0, 4
    stw r0, 0xe8(r3)
    b lbl_80106870
lbl_80106868:
    slwi r0, r4, 4
    stw r0, 0xe8(r3)
lbl_80106870:
    slwi r0, r5, 4
    stw r0, 0xec(r3)
    blr
}

asm void fn_8010687C() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_8010688C
    li r3, 0x0
    blr
lbl_8010688C:
    lwz r0, 0x9c(r3)
    slwi r4, r4, 6
    lwz r5, 0x58(r3)
    rlwinm. r0, r0, 0, 14, 14
    lwz r5, 0x3c(r5)
    add r4, r5, r4
    beq lbl_801068B8
    lwz r0, 0x0(r4)
    oris r0, r0, 0x2
    stw r0, 0x0(r4)
    b lbl_801068C4
lbl_801068B8:
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
lbl_801068C4:
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x2c(r4)
    blr
}

asm void fn_801068D8() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_801068E8
    li r3, 0x0
    blr
lbl_801068E8:
    lwz r0, 0x0(r3)
    or r0, r0, r4
    stw r0, 0x0(r3)
    lwz r0, 0x0(r3)
    andc r0, r0, r5
    stw r0, 0x0(r3)
    blr
}

asm void fn_80106904() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80106914
    li r3, 0x0
    blr
lbl_80106914:
    lwz r0, 0x9c(r3)
    or r0, r0, r4
    stw r0, 0x9c(r3)
    lwz r0, 0x9c(r3)
    andc r0, r0, r5
    stw r0, 0x9c(r3)
    blr
}

asm void fn_80106930() {
    nofralloc
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x138(r3)
    blr
}

asm void fn_80106944() {
    nofralloc
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x134(r3)
    blr
}

asm void fn_80106958() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80106968
    li r3, 0x0
    blr
lbl_80106968:
    lwz r4, 0xc8(r3)
    lwz r4, 0x114(r4)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80106994
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x130(r3)
    blr
lbl_80106994:
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x130(r3)
    blr
}

asm void fn_801069A8() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_801069B8
    li r3, 0x0
    blr
lbl_801069B8:
    lwz r4, 0xc8(r3)
    lwz r4, 0x114(r4)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801069E4
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x130(r3)
    b lbl_801069F4
lbl_801069E4:
    lfd f0, lbl_8027A2C0(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x130(r3)
lbl_801069F4:
    lfd f0, lbl_8027A2C0(r2)
    fmul f1, f0, f2
    fmul f0, f0, f3
    frsp f1, f1
    frsp f0, f0
    stfs f1, 0x134(r3)
    stfs f0, 0x138(r3)
    blr
}

asm void fn_80106A14() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80106A24
    li r3, 0x0
    blr
lbl_80106A24:
    sth r4, 0x144(r3)
    sth r4, 0x70(r3)
    blr
}

asm void fn_80106A30() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x20(r1)
    bne lbl_80106A44
    li r3, 0x0
    b lbl_80106ABC
lbl_80106A44:
    lwz r5, 0xd8(r3)
    frsp f2, f1
    lfs f0, lbl_8027A2B8(r2)
    lwz r4, 0x3c(r5)
    stfs f1, 0x8(r1)
    stfs f2, 0x14(r4)
    stfs f2, 0x18(r4)
    stfs f2, 0x1c(r4)
    stfs f0, 0x20(r4)
    lwz r4, 0x3c(r5)
    stfs f1, 0xc(r1)
    lwz r0, 0x0(r4)
    stfs f1, 0x10(r1)
    ori r0, r0, 0x80
    stw r0, 0x0(r4)
    stfs f2, 0xf8(r3)
    lfs f1, 0xf8(r3)
    stfs f0, 0x14(r1)
    fcmpo cr0, f2, f1
    ble lbl_80106A98
    b lbl_80106A9C
lbl_80106A98:
    fmr f2, f1
lbl_80106A9C:
    stfs f2, 0xf8(r3)
    lfs f0, 0x10(r1)
    lfs f1, 0xf8(r3)
    fcmpo cr0, f0, f1
    ble lbl_80106AB4
    b lbl_80106AB8
lbl_80106AB4:
    fmr f0, f1
lbl_80106AB8:
    stfs f0, 0xf8(r3)
lbl_80106ABC:
    addi r1, r1, 0x20
    blr
}

asm void fn_80106AC4() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x20(r1)
    bne lbl_80106AD8
    li r3, 0x0
    b lbl_80106C48
lbl_80106AD8:
    lis r7, 0x4330
    xoris r4, r4, 0x8000
    xoris r0, r5, 0x8000
    stw r4, 0xc(r1)
    lfd f1, lbl_8027A2A8(r2)
    cmpwi r6, 0x1
    stw r7, 0x8(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f0, f1
    stw r7, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f3, f0, f1
    beq lbl_80106B24
    bge lbl_80106B18
    b lbl_80106BE0
lbl_80106B18:
    cmpwi r6, 0x3
    bge lbl_80106BE0
    b lbl_80106BC4
lbl_80106B24:
    lwz r5, 0xc8(r3)
    lfs f1, lbl_8027A2C8(r2)
    lwz r4, 0x154(r5)
    clrlwi. r0, r4, 31
    beq lbl_80106B40
    lfs f0, lbl_8027A2CC(r2)
    fadds f1, f1, f0
lbl_80106B40:
    rlwinm. r0, r4, 0, 30, 30
    beq lbl_80106B50
    lfs f0, lbl_8027A2D0(r2)
    fadds f1, f1, f0
lbl_80106B50:
    lwz r0, 0x1c(r5)
    cmpwi r0, 0x22
    bne lbl_80106B70
    lwz r0, 0x854(r5)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80106B70
    lfs f0, lbl_8027A2D4(r2)
    fadds f1, f1, f0
lbl_80106B70:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x8(r4)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80106BB8
    lwz r4, 0x34(r5)
    cmplwi r4, 0x0
    beq lbl_80106BB8
    lwz r0, 0x94(r4)
    cmpwi r0, 0x1
    bne lbl_80106BA8
    lfs f0, lbl_8027A2D8(r2)
    fadds f1, f1, f0
    b lbl_80106BB8
lbl_80106BA8:
    cmpwi r0, 0x2
    bne lbl_80106BB8
    lfs f0, lbl_8027A2CC(r2)
    fadds f1, f1, f0
lbl_80106BB8:
    fmuls f2, f2, f1
    fmuls f3, f3, f1
    b lbl_80106BE0
lbl_80106BC4:
    lwz r4, 0xc8(r3)
    lwz r0, 0x154(r4)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80106BE0
    lfs f0, lbl_8027A2DC(r2)
    fmuls f2, f2, f0
    fmuls f3, f3, f0
lbl_80106BE0:
    lwz r4, 0xc8(r3)
    lwz r0, 0x154(r4)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80106BFC
    lfs f0, lbl_8027A2D0(r2)
    fmuls f2, f2, f0
    fmuls f3, f3, f0
lbl_80106BFC:
    lwz r0, 0x1c(r4)
    cmpwi r0, 0x8
    bne lbl_80106C28
    lwz r4, 0x0(r4)
    rlwinm. r0, r4, 0, 7, 7
    beq lbl_80106C28
    clrrwi. r0, r4, 31
    beq lbl_80106C28
    lfs f0, lbl_8027A2D0(r2)
    fmuls f2, f2, f0
    fmuls f3, f3, f0
lbl_80106C28:
    fctiwz f1, f2
    fctiwz f0, f3
    stfd f1, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r4, 0x14(r1)
    lwz r0, 0xc(r1)
    stw r4, 0x20(r3)
    stw r0, 0x28(r3)
lbl_80106C48:
    addi r1, r1, 0x20
    blr
}

asm void fn_80106C50() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x10(r1)
    bne lbl_80106C64
    li r3, 0x0
    b lbl_80106CC8
lbl_80106C64:
    lwz r4, 0xc8(r3)
    lwz r4, 0x114(r4)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80106C98
    fneg f0, f1
    lfs f1, lbl_8027A2E0(r2)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stw r0, 0xe8(r3)
    b lbl_80106CB0
lbl_80106C98:
    lfs f0, lbl_8027A2E0(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stw r0, 0xe8(r3)
lbl_80106CB0:
    lfs f0, lbl_8027A2E0(r2)
    fmuls f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stw r0, 0xec(r3)
lbl_80106CC8:
    addi r1, r1, 0x10
    blr
}

asm void fn_80106CD0() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x10(r1)
    bne lbl_80106CE4
    li r3, 0x0
    b lbl_80106D48
lbl_80106CE4:
    lwz r4, 0xc8(r3)
    lwz r4, 0x114(r4)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80106D18
    fneg f0, f1
    lfs f1, lbl_8027A2E0(r2)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stw r0, 0x1c(r3)
    b lbl_80106D30
lbl_80106D18:
    lfs f0, lbl_8027A2E0(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stw r0, 0x1c(r3)
lbl_80106D30:
    lfs f0, lbl_8027A2E0(r2)
    fmuls f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stw r0, 0x24(r3)
lbl_80106D48:
    addi r1, r1, 0x10
    blr
}

asm void fn_80106D50() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80106D60
    li r3, 0x0
    blr
lbl_80106D60:
    stfs f1, 0xfc(r3)
    blr
}

asm void fn_80106D68() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80106D78
    li r3, 0x0
    blr
lbl_80106D78:
    sth r4, 0xe2(r3)
    sth r5, 0xe4(r3)
    blr
}

asm void fn_80106D84() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80106D94
    li r3, 0x0
    blr
lbl_80106D94:
    sth r4, 0xe0(r3)
    li r0, -0x1
    sth r0, 0xe2(r3)
    blr
}

asm void fn_80106DA4() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80106DB4
    li r3, 0x0
    blr
lbl_80106DB4:
    slwi r0, r4, 2
    add r4, r3, r0
    stfs f1, 0x18c(r4)
    blr
}

asm void fn_80106DC4() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80106DD4
    li r3, 0x0
    blr
lbl_80106DD4:
    slwi r0, r4, 2
    add r4, r3, r0
    stw r5, 0x198(r4)
    blr
}

asm void fn_80106DE4() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80106DF4
    li r3, 0x0
    blr
lbl_80106DF4:
    slwi r0, r4, 2
    add r4, r3, r0
    stw r5, 0x180(r4)
    blr
}

asm void fn_80106E04() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r3, 0x20(r3)
    cmplwi r3, 0x0
    beq lbl_80106E3C
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 14, 15
    bne lbl_80106E3C
    bl DeleteObj
lbl_80106E3C:
    li r0, 0x0
    stw r0, 0x20(r30)
    stw r0, 0x24(r30)
    lwz r4, 0x14(r30)
    cmplwi r4, 0x0
    beq lbl_80106E70
    lis r3, lbl_8024361C@ha
    slwi r0, r31, 2
    addi r3, r3, lbl_8024361C@l
    lwzx r3, r3, r0
    lwz r0, 0x0(r3)
    stwu r0, -0x4(r4)
    stw r4, 0x0(r3)
lbl_80106E70:
    li r0, 0x0
    stw r0, 0x14(r30)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80106E90() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r4, 0x14(r3)
    stw r0, 0xc(r4)
    lwz r0, 0x10(r4)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80106F1C
    li r0, 0x200
    lis r3, 0xfffc
    stw r0, 0xc(r4)
    addi r0, r3, 0x1
    lwz r3, 0x14(r29)
    stw r0, 0x4(r3)
    lwz r3, 0x14(r29)
    lwz r5, 0x14(r3)
    addi r30, r3, 0x60
    cmplwi r5, 0x0
    beq lbl_80106F1C
    lis r3, lbl_802103A0@ha
    addi r31, r3, lbl_802103A0@l
lbl_80106EF8:
    lwz r0, 0x0(r5)
    mr r3, r29
    mr r4, r30
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r31, r0
    mtctr r12
    bctrl
    mr. r5, r3
    bne lbl_80106EF8
lbl_80106F1C:
    lwz r0, 0x24(r1)
    mr r3, r5
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void read_projectile_header() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    addi r0, r4, 0x1
    lis r4, lbl_8024361C@ha
    stw r0, 0x8(r3)
    slwi r0, r7, 2
    addi r4, r4, lbl_8024361C@l
    stw r5, 0xc(r3)
    stw r6, 0x10(r3)
    lwz r8, 0x8(r3)
    lwz r6, 0x10(r3)
    subi r5, r8, 0x1
    lwz r7, 0xc(r3)
    mullw r5, r6, r5
    mulli r6, r8, 0x60
    srwi r6, r6, 2
    add r5, r6, r5
    add r5, r7, r5
    stw r5, 0x0(r3)
    lwzx r5, r4, r0
    lwz r4, 0x0(r5)
    cmplwi r4, 0x0
    bne lbl_80106FA4
    li r4, 0x0
    b lbl_80106FB0
lbl_80106FA4:
    lwz r0, 0x0(r4)
    addi r4, r4, 0x4
    stw r0, 0x0(r5)
lbl_80106FB0:
    stw r4, 0x14(r3)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne lbl_80106FC8
    li r3, 0x0
    b lbl_8010700C
lbl_80106FC8:
    lwz r0, 0x8(r3)
    li r4, 0x0
    mulli r0, r0, 0x60
    clrrwi r0, r0, 2
    add r0, r5, r0
    stw r0, 0x18(r3)
    lwz r0, 0xc(r3)
    lwz r5, 0x18(r3)
    slwi r0, r0, 2
    add r0, r5, r0
    stw r0, 0x1c(r3)
    lwz r0, 0x8(r3)
    lwz r3, 0x14(r3)
    mulli r0, r0, 0x60
    clrrwi r5, r0, 2
    bl memset
    li r3, 0x1
lbl_8010700C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void read_projectile() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    add r31, r4, r6
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    addi r30, r29, 0x74
    stw r4, 0x98(r3)
    mr r3, r30
    stw r5, 0x94(r29)
    lwz r4, 0x0(r31)
    lwz r5, 0x4(r31)
    lwz r6, 0x8(r31)
    bl read_projectile_header
    cmpwi r3, 0x0
    bne lbl_8010706C
    li r3, 0x0
    b lbl_80107198
lbl_8010706C:
    li r7, 0x1
    li r6, 0x60
    b lbl_801070A4
lbl_80107078:
    lwz r4, 0x10(r30)
    subf r3, r7, r0
    addi r0, r6, 0x5c
    lwz r5, 0x1c(r30)
    mullw r4, r4, r3
    lwz r3, 0x14(r30)
    addi r6, r6, 0x60
    addi r7, r7, 0x1
    slwi r4, r4, 2
    add r4, r5, r4
    stwx r4, r3, r0
lbl_801070A4:
    lwz r0, 0x8(r30)
    cmpw r7, r0
    blt lbl_80107078
    lwz r6, 0x14(r30)
    li r5, 0x15
    li r4, 0x0
    stw r4, 0x0(r6)
    slwi r3, r5, 2
    subfic r0, r5, 0x17
    stw r4, 0x4(r6)
    add r3, r6, r3
    stw r4, 0x8(r6)
    stw r4, 0xc(r6)
    stw r4, 0x10(r6)
    stw r4, 0x14(r6)
    stw r4, 0x18(r6)
    stw r4, 0x1c(r6)
    stw r4, 0x20(r6)
    stw r4, 0x24(r6)
    stw r4, 0x28(r6)
    stw r4, 0x2c(r6)
    stw r4, 0x30(r6)
    stw r4, 0x34(r6)
    stw r4, 0x38(r6)
    stw r4, 0x3c(r6)
    stw r4, 0x40(r6)
    stw r4, 0x44(r6)
    stw r4, 0x48(r6)
    stw r4, 0x4c(r6)
    stw r4, 0x50(r6)
    mtctr r0
    cmpwi r5, 0x17
    bge lbl_80107134
lbl_80107128:
    stw r4, 0x0(r3)
    addi r3, r3, 0x4
    bdnz lbl_80107128
lbl_80107134:
    stw r29, 0x34(r6)
    li r4, 0x100
    addi r0, r31, 0x10
    li r3, 0x1
    lwz r5, 0x0(r30)
    stw r5, 0x3c(r6)
    lwz r5, 0x8(r30)
    stw r5, 0x40(r6)
    lwz r5, 0xc(r30)
    stw r5, 0x44(r6)
    lwz r5, 0x10(r30)
    stw r5, 0x48(r6)
    lwz r5, 0x14(r30)
    stw r5, 0x4c(r6)
    lwz r5, 0x18(r30)
    stw r5, 0x50(r6)
    lwz r5, 0x1c(r30)
    stw r5, 0x54(r6)
    lwz r5, 0x20(r30)
    stw r5, 0x58(r6)
    lwz r5, 0x24(r30)
    stw r5, 0x5c(r6)
    stw r4, 0x2c(r6)
    lwz r4, 0x14(r30)
    stw r0, 0xb8(r4)
lbl_80107198:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void return_0() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_801071BC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lbz r31, 0xd4(r3)
    bl set_current_projectile
    li r3, 0x1
    bl fn_801083B0
    lwz r3, 0xd8(r30)
    cmplwi r3, 0x0
    beq lbl_80107204
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80107204
    li r4, 0x0
    bl fn_80070CE8
lbl_80107204:
    lwz r3, 0xd8(r30)
    cmplwi r3, 0x0
    beq lbl_80107268
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_80107230
    bl fn_801063D0
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 18, 16
    stw r0, 0x0(r3)
lbl_80107230:
    lwz r3, 0xd8(r30)
    lwz r3, 0x30(r3)
    lbz r0, 0x3(r3)
    cmplwi r0, 0xff
    beq lbl_80107248
    bl fn_801D87D0
lbl_80107248:
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r3)
lbl_80107268:
    bl fn_80109324
    addi r3, r30, 0x74
    li r4, 0x0
    bl fn_80106E90
    mr r4, r31
    addi r3, r30, 0x74
    li r5, 0x0
    bl fn_80106E04
    lwz r6, 0xac(r30)
    lis r3, lbl_80243650@ha
    lwz r5, 0xb0(r30)
    slwi r0, r31, 2
    addi r4, r3, lbl_80243650@l
    subi r7, r30, 0x4
    stw r5, 0x8(r6)
    li r3, 0x0
    stw r6, 0x4(r5)
    lwzx r4, r4, r0
    lwz r0, 0x0(r4)
    stw r0, -0x4(r30)
    stw r7, 0x0(r4)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801072D4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, 0xd8(r3)
    cmplwi r3, 0x0
    beq lbl_80107300
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80107300
    li r4, 0x0
    bl fn_80070DF8
lbl_80107300:
    lwz r0, 0x14(r1)
    li r3, 0x0
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80107314() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r4, 0xd8(r3)
    cmplwi r4, 0x0
    beq lbl_80107350
    lwz r4, 0x3c(r4)
    lfs f0, 0x100(r3)
    stfs f0, 0x80(r4)
    lfs f0, 0x104(r3)
    stfs f0, 0x90(r4)
    lfs f0, 0x108(r3)
    stfs f0, 0xa0(r4)
    lwz r3, 0xd8(r3)
    bl fn_80065C18
lbl_80107350:
    lwz r0, 0x14(r1)
    li r3, 0x0
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80107364() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r0, 0xd8(r3)
    cmplwi r0, 0x0
    beq lbl_80107408
    lwz r3, 0x58(r28)
    li r29, 0x0
    li r31, 0x0
    lwz r30, 0x34(r3)
    b lbl_80107400
lbl_801073A4:
    lwz r3, 0x58(r28)
    lwz r0, 0x3c(r3)
    add r6, r0, r31
    lwz r0, 0x8(r6)
    cmpwi r0, 0x0
    blt lbl_801073F8
    lwz r3, 0x0(r6)
    clrlwi. r0, r3, 30
    bne lbl_801073F8
    rlwinm. r0, r3, 0, 2, 3
    beq lbl_801073F8
    lfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    lwz r3, 0x4(r6)
    bl PSMTXMultVec
lbl_801073F8:
    addi r31, r31, 0x40
    addi r29, r29, 0x1
lbl_80107400:
    cmpw r29, r30
    blt lbl_801073A4
lbl_80107408:
    lwz r0, 0x24(r1)
    li r3, 0x0
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010742C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    bl set_current_projectile
    addi r3, r30, 0x74
    li r4, 0x0
    bl SEQ_Exec__FP6_SEQ_Ti
    cmpwi r3, 0x0
    bne lbl_80107464
    li r31, 0x1
lbl_80107464:
    cmpwi r31, 0x0
    bne lbl_80107498
    lha r0, 0xc4(r30)
    lis r3, lbl_80213490@ha
    addi r4, r3, lbl_80213490@l
    mr r3, r30
    slwi r0, r0, 2
    lwzx r12, r4, r0
    mtctr r12
    bctrl
    cmpwi r3, 0x0
    beq lbl_80107498
    li r31, 0x1
lbl_80107498:
    lwz r0, 0xf0(r30)
    mr r3, r31
    neg r0, r0
    stw r0, 0x30(r30)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801074C0() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r3, lbl_80213478@ha
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    li r27, 0x0
    addi r31, r3, lbl_80213478@l
lbl_801074DC:
    mr r3, r27
    bl get_projectiles
    lwz r29, 0x8(r3)
    b lbl_801078AC
lbl_801074EC:
    lwz r0, 0x9c(r30)
    lwz r28, 0xc8(r30)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x9c(r30)
    lwz r3, 0xd8(r30)
    cmplwi r3, 0x0
    beq lbl_8010775C
    lwz r0, 0x0(r3)
    clrrwi r0, r0, 1
    stw r0, 0x0(r3)
    lwz r0, 0x9c(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80107534
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    b lbl_80107588
lbl_80107534:
    li r3, 0x0
    bl fn_8004F2D8
    cmpwi r3, 0x0
    beq lbl_80107558
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x80
    stw r0, 0x0(r3)
    b lbl_80107588
lbl_80107558:
    lwz r0, 0x9c(r30)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_80107578
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x80
    stw r0, 0x0(r3)
    b lbl_80107588
lbl_80107578:
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x0(r3)
lbl_80107588:
    lwz r0, 0x9c(r30)
    clrlwi. r0, r0, 31
    beq lbl_80107600
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_801075C4
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    lwz r0, 0x9c(r30)
    ori r0, r0, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_801075C4:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80107700
    lwz r0, 0x9c(r30)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_80107700
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    lwz r0, 0x9c(r30)
    ori r0, r0, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_80107600:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_801076E0
    mr r3, r28
    bl fn_800E42F0
    cmpwi r3, 0x0
    beq lbl_80107640
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    lwz r0, 0x9c(r30)
    ori r0, r0, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_80107640:
    mr r3, r28
    bl fn_800E4230
    cmpwi r3, 0x0
    beq lbl_8010768C
    li r0, 0xf0
    lis r3, lbl_80213490@ha
    stw r0, 0xb8(r30)
    addi r4, r3, lbl_80213490@l
    mr r3, r30
    lha r0, 0xc4(r30)
    slwi r0, r0, 2
    lwzx r12, r4, r0
    mtctr r12
    bctrl
    lwz r12, 0x14(r31)
    mr r3, r30
    mtctr r12
    bctrl
    b lbl_801078A8
lbl_8010768C:
    lwz r3, 0x9c(r30)
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_801076B8
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    lwz r0, 0x9c(r30)
    ori r0, r0, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_801076B8:
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_801076E0
    lwz r3, 0xd8(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    lwz r0, 0x9c(r30)
    ori r0, r0, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_801076E0:
    li r3, 0x0
    bl fn_8004F3F0
    cmpwi r3, 0x0
    beq lbl_80107700
    lwz r0, 0x9c(r30)
    ori r0, r0, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_80107700:
    lis r4, lbl_80202CB8@ha
    lis r3, lbl_80213478@ha
    addi r26, r4, lbl_80202CB8@l
    li r25, 0x0
    addi r28, r3, lbl_80213478@l
lbl_80107714:
    lwz r0, 0x0(r26)
    mr r3, r30
    slwi r0, r0, 2
    lwzx r12, r28, r0
    mtctr r12
    bctrl
    cmpwi r3, 0x0
    beq lbl_80107748
    lwz r12, 0x14(r31)
    mr r3, r30
    mtctr r12
    bctrl
    b lbl_801078A8
lbl_80107748:
    addi r25, r25, 0x1
    addi r26, r26, 0x4
    cmpwi r25, 0x3
    blt lbl_80107714
    b lbl_801078A8
lbl_8010775C:
    lwz r0, 0x9c(r30)
    clrlwi. r0, r0, 31
    beq lbl_801077B0
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_80107788
    lwz r0, 0x9c(r30)
    ori r0, r0, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_80107788:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80107850
    lwz r3, 0x9c(r30)
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_80107850
    ori r0, r3, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_801077B0:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80107830
    mr r3, r28
    bl fn_800E42F0
    cmpwi r3, 0x0
    beq lbl_801077E0
    lwz r0, 0x9c(r30)
    ori r0, r0, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_801077E0:
    mr r3, r28
    bl fn_800E4230
    cmpwi r3, 0x0
    beq lbl_80107804
    lwz r12, 0x14(r31)
    mr r3, r30
    mtctr r12
    bctrl
    b lbl_801078A8
lbl_80107804:
    lwz r3, 0x9c(r30)
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_8010781C
    ori r0, r3, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_8010781C:
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_80107830
    ori r0, r3, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_80107830:
    li r3, 0x0
    bl fn_8004F3F0
    cmpwi r3, 0x0
    beq lbl_80107850
    lwz r0, 0x9c(r30)
    ori r0, r0, 0x20
    stw r0, 0x9c(r30)
    b lbl_801078A8
lbl_80107850:
    lis r4, lbl_80202CB8@ha
    lis r3, lbl_80213478@ha
    addi r26, r4, lbl_80202CB8@l
    li r25, 0x0
    addi r28, r3, lbl_80213478@l
lbl_80107864:
    lwz r0, 0x0(r26)
    mr r3, r30
    slwi r0, r0, 2
    lwzx r12, r28, r0
    mtctr r12
    bctrl
    cmpwi r3, 0x0
    beq lbl_80107898
    lwz r12, 0x14(r31)
    mr r3, r30
    mtctr r12
    bctrl
    b lbl_801078A8
lbl_80107898:
    addi r25, r25, 0x1
    addi r26, r26, 0x4
    cmpwi r25, 0x3
    blt lbl_80107864
lbl_801078A8:
    lwz r29, 0x8(r29)
lbl_801078AC:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_801074EC
    addi r27, r27, 0x1
    cmpwi r27, 0x4
    blt lbl_801074DC
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

#else
/* RKO (08/10/26 14:11) — T5.54: C del port de code_80103550.c, escrito desde el asm. Dos bloques:
 *  1) Burbujas del agua del escenario 23 (fn_801043EC y lo que instala): una tarea (fn_80104218) con un bloque W de
 *     0x54 B, un GObj de dibujo (fn_80103A7C) y su destructor (fn_80103550). W lleva cuatro listas con centinela
 *     incrustado {+0 dueño (1 = centinela), +4 anterior, +8 siguiente}:
 *       W+0x24 L1 emisores activos, W+0x30 L2 emisores libres, W+0x3C L3 burbujas vivas, W+0x48 L4 burbujas libres.
 *     Emisor B (0x80 B): +0 W, +4 enlace de L1, +0x10 enlace de L2, +0x1C centinela de sus burbujas, +0x28-0x7C los
 *     parámetros del descriptor y +0x40/+0x44 la matriz del hueco de cada lado (fn_80114B0C).
 *     Burbuja A (0x58 B): +0 enlace de L3, +0xC enlace de L4, +0x18 enlace de la sublista del emisor, +0x24 posición,
 *     +0x30 escala, +0x34 velocidad, +0x40 alfa y +0x48 interpolador de alfa (fn_800E3888/fn_800E36AC).
 *     W: +0 flags (0x200 = sigue con el mensaje 0x3E9), +4 estado, +8 GObj, +0xC personaje, +0x10 fichero
 *     stg/023/1121, +0x14 bloque de nodos, +0x18 id+1 del personaje, +0x1C id de mensaje (0x482), +0x20/+0x22 nº de
 *     burbujas/emisores.
 *  2) Paso por frame de los proyectiles (fn_801074C0) y la tabla de filtros lbl_80213478 (todas de esta TU): borrar,
 *     script (SEQ_Exec + manejador por tipo), matriz del modelo y huesos.
 * La FIFO de GX (0xCC008000) no existe en el port: las escrituras de fn_80103590 van a eft_fifo_* (sin efecto hasta F7).
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.7 los eft_fifo_* llaman a gxfifo_* y escriben la FIFO del port
 * (include/guest/gxfifo.h), que leen gxdec, el volcado .dff (SCON4_GXFIFO_DFF) y dffview; ya no van «sin efecto». */
#include "game/game.h"
#include "game/gobj.h"
#include "game/sdk.h"
#include "game/seq.h"
#include "game/slib.h"
#include "game/tsk.h"
#include "guest/ppcfp.h"
#include "sysdolphin/initialize.h"
#include <string.h>

extern u8 lbl_80202C08[];          /* .rodata: 4 pares uv (f32) del cuadro de la burbuja */
extern u8 lbl_80202C98[];          /* .rodata: "stg/023/1121" */
extern const gs32 lbl_80202CB8[4]; /* .rodata: filtros que prueba fn_801074C0 (1, 2, 3) */
extern gu32 lbl_80213478[6];       /* .data: filtros de proyectil int (*)(p); [5] = borrar (fn_801071BC) */
extern gu32 lbl_80213490[];        /* .data: manejador por tipo de proyectil (p+0xC4) */
extern gu32 lbl_8024361C[];        /* tipo k → cabeza de la lista libre de registros de script */
extern gu32 lbl_80243650[];        /* tipo k → cabeza de la lista libre de proyectiles (pool de 0x204 B) */
extern gu32 lbl_802773A4, lbl_802773A8, lbl_802773AC; /* pools de nodos de fn_80106188 */
extern gu32 lbl_802773B8;          /* proyectil en curso (set_current_projectile) */
extern const GXColor lbl_8027A1B0; /* 0x80808080 */
extern const GXColor lbl_8027A1B4; /* 0xFFFFFFFF */
extern const gf64 lbl_8027A1F8;    /* 0.5 */
extern const gf32 lbl_8027A208;    /* 0.0 */
extern const gf64 lbl_8027A248;    /* 0.1 */
extern const gf32 lbl_8027A250;    /* 1.0 */
extern const gf64 lbl_8027A258;    /* 3.0 */
extern const gf32 lbl_8027A260;    /* 1.1 */
extern const gf32 lbl_8027A264;    /* 65536.0 */

s32 get_disable_water(void);
void* fn_800710B0(char* path, u32 flags);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void* fn_80114B0C(void* a, void* model, s32 x, s32 y); /* code_8010a6ac.c, sin C del port: matriz del hueco */
void* fn_80014FBC(int count, u32 size);
u32 HSD_Rand(void);
void* HSD_CObjGetCurrent(void);
void HSD_StateInvalidate(int what);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void fog_disable(void);
void PSMTXIdentity(f32* m);
s32 fn_8004F234(s32 x);
s32 fn_8004F2D8(s32 x);
s32 fn_8004F3F0(u8* c);
s32 fn_8004F460(s32 x);
/* code_800d9434.c / eft_main.c / model_pos.c, sin C del port */
s32 fn_800E4230(void* c);
s32 fn_800E42F0(void* c);
void fn_800E3888(void* ip, s32 mode, f32 a, f32 b, s32 n);   /* interpolador: modo, inicio, fin, frames */
void fn_800E36AC(void* out, void* ip);                     /* avanza el interpolador y escribe *out */
void fn_800E3ED4(void* out, s32 angle, void* off);         /* out += off girado en y */
void fn_800E592C(void* tex, s32 a, s32 b, s32 c, s32 d);
void fn_80065C18(void* m);
/* eft_proj.c, seq.c, gobjgxlink.c */
void set_current_projectile(void* p);
void fn_801083B0(u32 flags);
void fn_80109324(void);
void fn_80070CE8(void* m, s32 x);
void fn_80070DF8(void* m, s32 x);
void* get_projectiles(s32 i);
/* GX */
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
void GXBegin(int type, int vtxfmt, u16 nverts);

/* funciones de la TU */
void fn_80103550(void* data);
void fn_80103590(void* cobj, u8* w);
void fn_8010387C(void* cobj, u8* w);
void fn_80103A7C(void* gobj, int pass);
void fn_80103BB8(u8* w);
void fn_80103C30(u8* w, u8* b);
s32 fn_80103D78(u8* w);
void fn_80103F28(u8* w);
s32 fn_80104218(void* data, int msg);
void* fn_801043EC(void* c, void* data);
void fn_80104868(void);
void fn_80106124(void);
void fn_80106188(void);
void fn_801063D0(void);
void fn_80106E04(u8* seq, s32 k);
void fn_80106E90(_SEQ_T* seq, int x);
s32 return_0(void);
s32 fn_801071BC(u8* p);
s32 fn_801072D4(u8* p);
s32 fn_80107314(u8* p);
s32 fn_80107364(u8* p);
s32 fn_8010742C(u8* p);
void fn_801074C0(void);

#define W32(p, o)  (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o)  (((gs32*)((u8*)(p) + (o)))->v)
#define U16(p, o)  (((gu16*)((u8*)(p) + (o)))->v)
#define S16(p, o)  (((gs16*)((u8*)(p) + (o)))->v)
#define F32(p, o)  (((gf32*)((u8*)(p) + (o)))->v)
#define B8(p, o)   (*((u8*)(p) + (o)))
#define PTR(p, o)  DP(u8, W32(p, o))
/* entrada i de una tabla de punteros a función de consola (índice con signo, en u32 como el slwi + lwzx) */
#define EFT_FN(tbl, i) (DP(gu32, GADDR(tbl) + ((u32)(i) << 2))->v)
#define EFT_POOL (GADDR(lbl_80222BA8))

/* quitar el enlace l de su lista (anterior +4, siguiente +8), en el orden del asm */
static void eft_unlink(u8* l) {
    u32 pv = W32(l, 4);
    u32 nx = W32(l, 8);

    W32(DP(u8, pv), 8) = nx;
    W32(DP(u8, nx), 4) = pv;
}

/* meter el enlace l (dueño o) al principio de la lista de centinela h; el asm relee h+8 tras escribir el anterior */
static void eft_push(u8* h, u8* l, u8* o) {
    W32(PTR(h, 8), 4) = GADDR(l);
    W32(l, 0) = GADDR(o);
    W32(l, 4) = GADDR(h);
    W32(l, 8) = W32(h, 8);
    W32(h, 8) = GADDR(l);
}

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void eft_fifo_f32(f32 v) { gxfifo_f32(v); }
static void eft_fifo_u8(u8 v) { gxfifo_u8(v); }

/* vértice del cuadro de burbuja: posición, color (blanco con alfa a) e índice de uv */
static void eft_vtx(f32 x, f32 y, f32 z, u8 a, u8 uv) {
    eft_fifo_f32(x);
    eft_fifo_f32(y);
    eft_fifo_f32(z);
    eft_fifo_u8(0xFF);
    eft_fifo_u8(0xFF);
    eft_fifo_u8(0xFF);
    eft_fifo_u8(a);
    eft_fifo_u8(uv);
}

/* destructor de los datos de usuario del GObj: el bloque de nodos y la tarea */
void fn_80103550(void* data) {
    SLIB_M_Free(EFT_POOL, PTR(data, 0x14));
    TskFree(data);
}

/* un cuadro (GX_QUADS) por burbuja viva de cada emisor activo: semiancho B+0x2C en x y semialto B+0x30 en z, por la
 * escala A+0x30, alrededor de A+0x24; alfa = A+0x40 truncado (fctiwz). y lleva + 0·escala (lbl_8027A208), como el asm. */
void fn_80103590(void* cobj, u8* w) {
    f32 zero = lbl_8027A208.v;
    u8* l = PTR(w, 0x2C);

    (void)cobj;
    for (;;) {
        u32 ob = W32(l, 0);
        u8* b;
        u8* s;
        f32 hw, hh;

        if (ob == 1) break;
        b = DP(u8, ob);
        hh = F32(b, 0x30);
        hw = F32(b, 0x2C);
        s = PTR(b, 0x24);
        for (;;) {
            u32 oa = W32(s, 0);
            u8* a;
            f32 sc, x, y, z, dx0, dx1, dy, dz0, dz1;
            u8 al;

            if (oa == 1) break;
            a = DP(u8, oa);
            sc = F32(a, 0x30);
            dy = zero * sc;
            dx0 = -hw * sc;
            dx1 = hw * sc;
            dz0 = hh * sc;
            dz1 = -hh * sc;
            al = (u8)PPC_FCTIWZ(F32(a, 0x40));
            x = F32(a, 0x24);
            y = F32(a, 0x28);
            z = F32(a, 0x2C);
            GXBegin(0x80, 0, 4);
            eft_vtx(x + dx0, y + dy, z + dz0, al, 0);
            eft_vtx(x + dx1, y + dy, z + dz0, al, 1);
            eft_vtx(x + dx1, y + dy, z + dz1, al, 2);
            eft_vtx(x + dx0, y + dy, z + dz1, al, 3);
            s = PTR(s, 8);
        }
        l = PTR(l, 8);
    }
}

/* estado de GX de las burbujas: un canal de color con material blanco, mezcla, textura de W->fichero+4, TEV
 * modulado, matriz de textura identidad, matriz de vista de la cámara, sin culling ni niebla */
void fn_8010387C(void* cobj, u8* w) {
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027A1B0);
    GXSetChanMatColor(4, lbl_8027A1B4);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 1, 0);
    fn_800E592C(DP(void, W32(PTR(w, 0x10), 4)), 0, 0, 0, 0);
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

/* callback GX del GObj (pase 2): con estado 1..0xF7, el personaje sin +0x868 > 0 y sin los modos especiales de
 * fn_8004F460/fn_8004F234, dibuja las burbujas (posición f32, color directo, uv por índice de lbl_80202C08) */
void fn_80103A7C(void* gobj, int pass) {
    u32 wa = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* w;
    s32 s;

    if ((u32)pass != 2) return;
    w = DP(u8, wa);
    s = S32(w, 4);
    if (s < 1) return;
    if (s >= 0xF8) return;
    if (S32(PTR(w, 0xC), 0x868) > 0) return;
    if (fn_8004F460(0) != 0) return;
    if (fn_8004F234(0) != 0) return;
    fn_8010387C(cobj, w);
    GXSetArray(0xD, lbl_80202C08, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_80103590(cobj, w);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* devolver a L4 las burbujas del primer emisor activo. Como el asm, tras la sublista el bucle de emisores sigue desde
 * el siguiente del centinela de esa sublista (ya vacía: él mismo, dueño 1), así que solo trata el primer emisor */
void fn_80103BB8(u8* w) {
    u8* l = PTR(w, 0x2C);

    for (;;) {
        u32 ob = W32(l, 0);
        u8* s;

        if (ob == 1) break;
        s = PTR(DP(u8, ob), 0x24);
        for (;;) {
            u32 oa = W32(s, 0);
            u8* a;

            if (oa == 1) break;
            a = DP(u8, oa);
            eft_unlink(a + 0x18);
            eft_unlink(a);
            eft_push(w + 0x48, a + 0xC, a);
            s = PTR(s, 8);
        }
        l = PTR(s, 8);
    }
}

/* b == NULL: todas las burbujas vivas (L3) a L4 y todos los emisores activos (L1) a L2; si no, las burbujas del
 * emisor b a L4 y b a L2 */
void fn_80103C30(u8* w, u8* b) {
    u8* l;

    if (b == NULL) {
        l = PTR(w, 0x44);
        for (;;) {
            u32 oa = W32(l, 0);
            u8* a;

            if (oa == 1) break;
            a = DP(u8, oa);
            eft_unlink(a);
            eft_unlink(a + 0x18);
            eft_push(w + 0x48, a + 0xC, a);
            l = PTR(l, 8);
        }
        l = PTR(w, 0x2C);
        for (;;) {
            u32 ob = W32(l, 0);
            u8* e;

            if (ob == 1) break;
            e = DP(u8, ob);
            eft_unlink(e + 4);
            eft_push(w + 0x30, e + 0x10, e);
            l = PTR(l, 8);
        }
        return;
    }
    l = PTR(b, 0x24);
    for (;;) {
        u32 oa = W32(l, 0);
        u8* a;

        if (oa == 1) break;
        a = DP(u8, oa);
        eft_unlink(a + 0x18);
        eft_unlink(a);
        eft_push(w + 0x48, a + 0xC, a);
        l = PTR(l, 8);
    }
    eft_unlink(b + 4);
    eft_push(w + 0x30, b + 0x10, b);
}

/* mover las burbujas: posición += velocidad, escala += B+0x70 hasta B+0x74; fases de alfa (0: subir hasta A+0x40 en
 * B+0x67 frames, 1: bajar a 0 en B+0x68, 2: fin) cuando el interpolador acaba (bit 1 de A+0x48); en la fase 3, a L4 */
s32 fn_80103D78(u8* w) {
    u8* l = PTR(w, 0x2C);

    for (;;) {
        u32 ob = W32(l, 0);
        u8* b;
        u8* s;

        if (ob == 1) break;
        b = DP(u8, ob);
        s = PTR(b, 0x24);
        for (;;) {
            u32 oa = W32(s, 0);
            u8* a;
            f32 mx;

            if (oa == 1) break;
            a = DP(u8, oa);
            F32(a, 0x24) = F32(a, 0x24) + F32(a, 0x34);
            F32(a, 0x28) = F32(a, 0x28) + F32(a, 0x38);
            F32(a, 0x2C) = F32(a, 0x2C) + F32(a, 0x3C);
            F32(a, 0x30) = F32(a, 0x30) + F32(b, 0x70);
            mx = F32(b, 0x74);
            if (F32(a, 0x30) > mx) F32(a, 0x30) = mx;   /* fcmpo + ble: con NaN no se recorta */
            switch (B8(a, 0x44)) {
            case 0:
                if (W32(a, 0x48) & 1) {
                    fn_800E3888(a + 0x48, 2, F32(a, 0x40), F32(a, 0x40), B8(b, 0x67));
                    B8(a, 0x44) = B8(a, 0x44) + 1;
                }
                break;
            case 1:
                if (W32(a, 0x48) & 1) {
                    fn_800E3888(a + 0x48, 2, F32(a, 0x40), lbl_8027A208.v, B8(b, 0x68));
                    B8(a, 0x44) = B8(a, 0x44) + 1;
                }
                break;
            case 2:
                if (W32(a, 0x48) & 1) B8(a, 0x44) = 3;
                break;
            }
            fn_800E36AC(a + 0x40, a + 0x48);
            if (B8(a, 0x44) >= 3) {
                eft_unlink(a);
                eft_unlink(a + 0x18);
                eft_push(w + 0x48, a + 0xC, a);
            }
            s = PTR(s, 8);
        }
        l = PTR(l, 8);
    }
    return 1;
}

/* emitir: con el personaje vivo, sin +0x10, sin +0x86C > 0, sin los bits 0x80002 de +0x130 y sin el 4 de +0x150 si
 * tiene el 0x01000000, cada emisor activo acumula B+0x38 en B+0x3C; al llegar a 1 toma la traslación de la matriz de
 * su hueco (k = nº de emisores que ya emitieron este frame: B+0x40+4k y el desplazamiento B+0x48+0xCk, como el asm),
 * le suma el desplazamiento girado por el ángulo del personaje (+0x1B0) y, si y ≤ 3, saca hasta B+0x34 burbujas de
 * L4: a L3 y a su sublista, en esa posición con y = 1.1, alfa 0 → B+0x64 en B+0x65 frames (B+0x66), escala
 * B+0x6C y velocidad y aleatoria en [B+0x78, B+0x7C) */
void fn_80103F28(u8* w) {
    u8* c = PTR(w, 0xC);
    u32 f = W32(c, 0);
    f32 one;
    s32 k;
    u8* l;

    if (!(f & 1)) return;
    if (f & 0x10) return;
    if (S32(c, 0x86C) > 0) return;
    if (W32(c, 0x130) & 0x80002) return;
    if ((f & 0x01000000) && (W32(c, 0x150) & 4)) return;
    k = 0;
    l = PTR(w, 0x2C);
    one = lbl_8027A250.v;
    for (;;) {
        u32 ob = W32(l, 0);
        u8* b;

        if (ob == 1) break;
        b = DP(u8, ob);
        F32(b, 0x3C) = F32(b, 0x3C) + F32(b, 0x38);
        if (!(F32(b, 0x3C) < one)) {   /* fcmpo + blt: con NaN emite */
            gf32 v[3];
            u8* m = PTR(b, 0x40 + 4 * k);

            v[0].v = F32(m, 0xC);
            v[1].v = F32(m, 0x1C);
            v[2].v = F32(m, 0x2C);
            fn_800E3ED4((void*)v, S32(PTR(w, 0xC), 0x1B0), b + 0x48 + 0xC * k);
            if ((f64)v[1].v <= lbl_8027A258.v) {
                u8* l2 = PTR(w, 0x50);
                s32 n = 0;

                for (;;) {
                    u32 oa = W32(l2, 0);
                    u8* a;
                    f32 lo;
                    u32 r;

                    if (oa == 1) break;
                    a = DP(u8, oa);
                    eft_unlink(a + 0xC);
                    eft_push(w + 0x3C, a, a);
                    eft_push(b + 0x1C, a + 0x18, a);
                    F32(a, 0x24) = v[0].v;
                    F32(a, 0x28) = v[1].v;
                    F32(a, 0x2C) = v[2].v;
                    F32(a, 0x28) = lbl_8027A260.v;
                    B8(a, 0x44) = 0;
                    fn_800E3888(a + 0x48, 2, (f32)B8(b, 0x64), (f32)B8(b, 0x65), B8(b, 0x66));
                    F32(a, 0x40) = (f32)B8(b, 0x64);
                    lo = F32(b, 0x78);
                    r = HSD_Rand();
                    F32(a, 0x34) = lbl_8027A208.v;
                    F32(a, 0x38) = lbl_8027A208.v;
                    F32(a, 0x3C) = lo + ((F32(b, 0x7C) - lo) * (f32)(s32)r) / lbl_8027A264.v;
                    F32(a, 0x30) = F32(b, 0x6C);
                    if (++n >= (s32)U16(b, 0x34)) break;
                    l2 = PTR(l2, 8);
                }
            }
            F32(b, 0x3C) = F32(b, 0x3C) - lbl_8027A250.v;
            if (++k >= (s32)U16(w, 0x22)) break;
        }
        l = PTR(l, 8);
    }
}

/* tarea de las burbujas. Mensajes: 1 → terminar (0xF0); 0x800 (lbl_8022342C+0x58 = id, +0x60 = parámetro):
 * 0x3E9 termina salvo con el flag 0x200; el id propio (W+0x1C) con parámetro 0 devuelve las burbujas del primer
 * emisor (fn_80103BB8), y en los dos casos lo da por recibido. Sin mensaje: en pausa (lbl_80222FB0) o con el personaje
 * vivo y +0x868 > 0 no avanza (salvo en los estados 0, 0xF0 y 0xF1); 0 → 1 → emitir y mover; 0xF0 → todo a las
 * listas libres; 0xF1 → borrar el GObj, estado -1 y devolver 1 */
s32 fn_80104218(void* data, int msg) {
    u8* w = (u8*)data;
    s32 ret = 0;
    s32 s;

    if (msg != 0) {
        if (msg & 1) {
            S32(w, 4) = 0xF0;
            return 1;
        }
        if (msg & 0x800) {
            if (!(W32(w, 0) & 0x200) && S32(&lbl_8022342C, 0x58) == 0x3E9) {
                S32(w, 4) = 0xF0;
                return 1;
            }
            if (S32(&lbl_8022342C, 0x58) == S32(w, 0x1C)) {
                if (S32(&lbl_8022342C, 0x60) == 0) fn_80103BB8(w);
                TskReciveMsg();
            }
        }
        return 0;
    }
    s = S32(w, 4);
    if (s != 0 && s != 0xF0 && s != 0xF1) {
        u8* c;
        u32 f;

        if (lbl_80222FB0.value != 0) return 0;
        c = PTR(w, 0xC);
        f = W32(c, 0);
        if ((f & 1) && !(f & 0x10) && S32(c, 0x868) > 0) return 0;
    }
    switch (s) {
    case 0:
        S32(w, 4) = 1;
        /* fallthrough */
    case 1:
        fn_80103F28(w);
        if (fn_80103D78(w) == 0) S32(w, 4) = 0xF8;
        break;
    case 0xF0:
        fn_80103C30(w, NULL);
        S32(w, 4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(w, 8)));
        S32(w, 4) = -1;
        ret = 1;
        break;
    }
    return ret;
}

/* crear las burbujas del agua para el personaje c con el descriptor d (solo en el escenario 0x17 con agua y el flag
 * 8 de lbl_802233A8+4): fichero stg/023/1121, tarea de prioridad 0x10 con W, GObj 0x8000 (p_link 0x1E, gx_link 0x19)
 * con W de datos de usuario. Nodos: d+8 emisores (0x80 B, a L2) y d+4 burbujas (0x58 B, a L4) en un bloque; luego
 * hasta d+8 emisores pasan a L1 con sus parámetros (dos lados: d+0x50+0x20j hueco, d+0x58/+0x64 desplazamiento sin/con
 * el bit 4 del modelo del personaje, ×0.1) */
void* fn_801043EC(void* c, void* data) {
    u8* d = (u8*)data;
    u8* w;
    u8* fl;
    u8* p;
    u8* l;
    HSD_GObj* g;
    u32 size;
    s32 i, n;

    if (S32(&lbl_802261D8, 0x90) != 0x17 || get_disable_water() != 0) return NULL;
    if (!(lbl_802233A8.flags4 & 8)) return NULL;
    if (c == NULL) return NULL;
    fl = (u8*)fn_800710B0((char*)lbl_80202C98, 0x808);
    if (fl == NULL) return NULL;
    w = (u8*)fn_80015004(0x10, GFNP(fn_80104218), 0x54);
    if (w == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80103A7C), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_80103550), w);
    memset(w, 0, 0x54);
    W32(w, 0x24) = 1;
    W32(w, 0x28) = GADDR(w + 0x24);
    W32(w, 0x2C) = GADDR(w + 0x24);
    W32(w, 0x30) = 1;
    W32(w, 0x34) = GADDR(w + 0x30);
    W32(w, 0x38) = GADDR(w + 0x30);
    W32(w, 0x3C) = 1;
    W32(w, 0x40) = GADDR(w + 0x3C);
    W32(w, 0x44) = GADDR(w + 0x3C);
    W32(w, 0x48) = 1;
    W32(w, 0x4C) = GADDR(w + 0x48);
    W32(w, 0x50) = GADDR(w + 0x48);
    W32(w, 0) = W32(d, 0);
    W32(w, 4) = 0;
    W32(w, 0xC) = GADDR(c);
    W32(w, 0x18) = W32(c, 4) + 1;
    W32(w, 0x1C) = 0x482;
    W32(w, 8) = GADDR(g);
    W32(w, 0x10) = GADDR(fl);
    U16(w, 0x20) = (u16)W32(d, 4);
    U16(w, 0x22) = (u16)W32(d, 8);
    size = ((u32)U16(w, 0x22) << 7) + (u32)U16(w, 0x20) * 0x58;
    p = (u8*)M_Alloc_Full(lbl_80222BA8, size);
    memset(p, 0, size);
    W32(w, 0x14) = GADDR(p);
    for (i = 0; i < (s32)U16(w, 0x22); i++) {
        W32(p, 0x1C) = 1;
        W32(p, 0x20) = GADDR(p + 0x1C);
        W32(p, 0x24) = GADDR(p + 0x1C);
        eft_push(w + 0x30, p + 0x10, p);
        W32(p, 0) = GADDR(w);
        p += 0x80;
    }
    for (i = 0; i < (s32)U16(w, 0x20); i++) {
        eft_push(w + 0x48, p + 0xC, p);
        p += 0x58;
    }
    l = PTR(w, 0x38);
    n = 0;
    for (;;) {
        u32 ob = W32(l, 0);
        u8* b;
        s32 j;

        if (ob == 1) break;
        b = DP(u8, ob);
        eft_unlink(b + 0x10);
        eft_push(w + 0x24, b + 4, b);
        U16(b, 0x28) = (u16)W32(d, 0xC);
        F32(b, 0x2C) = (f32)(lbl_8027A248.v * (f64)F32(d, 0x10) * lbl_8027A1F8.v);
        F32(b, 0x30) = (f32)(lbl_8027A248.v * (f64)F32(d, 0x14) * lbl_8027A1F8.v);
        U16(b, 0x34) = (u16)W32(d, 0x18);
        F32(b, 0x38) = F32(d, 0x1C);
        F32(b, 0x3C) = lbl_8027A208.v;
        U16(b, 0x60) = (u16)W32(d, 0x20);
        U16(b, 0x62) = (u16)W32(d, 0x24);
        B8(b, 0x64) = (u8)W32(d, 0x28);
        B8(b, 0x65) = (u8)W32(d, 0x2C);
        B8(b, 0x66) = (u8)W32(d, 0x30);
        B8(b, 0x67) = (u8)W32(d, 0x34);
        B8(b, 0x68) = (u8)W32(d, 0x38);
        F32(b, 0x6C) = F32(d, 0x3C);
        F32(b, 0x70) = F32(d, 0x40);
        F32(b, 0x74) = F32(d, 0x44);
        F32(b, 0x78) = F32(d, 0x48);
        F32(b, 0x7C) = F32(d, 0x4C);
        for (j = 0; j < 2; j++) {
            u8* cc = PTR(w, 0xC);
            u8* e = d + 0x20 * j;
            u8* side = b + 0xC * j;

            W32(b, 0x40 + 4 * j) = GADDR(fn_80114B0C(DP(void, W32(cc, 0x114)), DP(void, W32(cc, 0x110)), S32(e, 0x50),
                                                     S32(e, 0x54)));
            if (!(W32(PTR(PTR(w, 0xC), 0x114), 0) & 4)) {
                F32(side, 0x48) = (f32)(lbl_8027A248.v * (f64)F32(e, 0x58));
                F32(side, 0x4C) = (f32)(lbl_8027A248.v * (f64)F32(e, 0x5C));
                F32(side, 0x50) = (f32)(lbl_8027A248.v * (f64)F32(e, 0x60));
            } else {
                F32(side, 0x48) = (f32)(lbl_8027A248.v * (f64)F32(e, 0x64));
                F32(side, 0x4C) = (f32)(lbl_8027A248.v * (f64)F32(e, 0x68));
                F32(side, 0x50) = (f32)(lbl_8027A248.v * (f64)F32(e, 0x6C));
            }
        }
        if (++n >= (s32)U16(w, 0x22)) break;
        l = PTR(l, 8);
    }
    return w;
}

/* mensaje 0x800 a las tareas con id 0x482 y parámetro 0: las burbujas devuelven las del primer emisor */
void fn_80104868(void) {
    S32(&lbl_8022342C, 0x58) = 0x482;
    S32(&lbl_8022342C, 0x60) = 0;
    TskSendMsg(0x800);
}

/* RKO (08/10/26 18:43) — T5.55: dos efectos de personaje del grupo 0x4B/07 (subefectos 8 y 5 de seq6.c), con el mismo
 * esquema que las burbujas: una tarea de un pool de nodos (fn_80014F24, prioridad 0x10) y un GObj 0x8000 (p_link 0x1E,
 * gx_link 0xF) que la lleva como datos de usuario (tipo 0x70) con un envoltorio de TskFree como liberador. La tarea muere
 * solo a través de su GObj: en 0xF1 lo borra (fn_801D7E68) y el liberador la devuelve a su pool. Si el liberador fuera
 * stub, la tarea sobreviviría al GObj y lo volvería a borrar ya reasignado (la doble liberación de T5.54).
 *  - fn_80105904 (8, tarea fn_801054E8, 0x44 B): fichero chr/cmn/1000, color del equipo del rival (+0x38, 8 B de
 *    lbl_80202BC0) y alfa +0x40, que baja en 60 frames mientras el personaje lleva el bit 0x10.
 *  - fn_80105FD8 (5, tarea fn_80105E7C, 0x2C B): solo con lbl_802233A8+4 & 0x20; radio +0x28 = d[1]·0.1·0.5.
 * Los dos dibujos (fn_80105118, fn_80105D58) leen la matriz de fn_80114B0C (code_8010a6ac.c); su C está más abajo
 * (T5.56). */
s32 fn_801054E8(void* data, int msg);
s32 fn_80105E7C(void* data, int msg);
void fn_80105118(void* gobj, int pass); /* dibujos (GObj, pase) */
void fn_80105D58(void* gobj, int pass);
void* fn_80014F24(int prio, void* fn, void* pool);
s32 fn_801093B8(void* c);
extern u8 lbl_80202BC0[];          /* .rodata: 5 colores de 8 B (equipo 0-3; el 4 es el de fn_80105798) */
extern u8 lbl_80202CA8[];          /* .rodata: "chr/cmn/1000" (fn_80105904/fn_80105798) */
extern const gf32 lbl_8027A294;    /* 60.0: frames de la bajada de alfa */

/* liberador de los datos de usuario del GObj de fn_80105904 (y de fn_80105798): la propia tarea */
void call_zz_80014968_3(void* data) {
    TskFree(data);
}

/* 8 B de color de la entrada k de lbl_80202BC0 (slwi + add en 32 bits) a dst, byte a byte */
static void eft_team_col(u8* dst, s32 k) {
    u8* s = DP(u8, GADDR(lbl_80202BC0) + ((u32)k << 3));
    int i;

    for (i = 0; i < 8; i++) dst[i] = s[i];
}

/* tarea de fn_80105904 (T = 0x44 B: +0 flags, +4 estado, +8 GObj, +0xC personaje, +0x10 rival visto, +0x14 fichero,
 * +0x18 id de mensaje 0x47A, +0x1C id+1 del personaje, +0x20 cuenta atrás, +0x24 matriz, +0x38 color, +0x40 alfa).
 * Mensajes: 1 → 0xF0; 0x800 → 0xF0 con el id 0x3E9 (salvo el flag 0x200), o lo da por recibido si va a este personaje
 * (+0x54) con este id (+0x58). Sin mensaje: en pausa o con fn_8004F234(0) no avanza (salvo en 0xF0/0xF1).
 * 0 → 1; 1: con el bit 0x10 del personaje, 60 frames de bajada (2) y luego 3; recolorea si cambia el rival (+0x40);
 * 2: alfa = cuenta/lbl_8027A294; 2 y 3 vuelven a 1 con alfa 1 cuando se quita el bit 0x10. 0xF0 → 0xF1 → borrar el GObj,
 * -1 y devolver 1 (si no, 0). */
s32 fn_801054E8(void* data, int msg) {
    u8* w = (u8*)data;
    s32 ret = 0;
    u32 o;
    s32 s;

    if (msg != 0) {
        if (msg & 1) {
            S32(w, 4) = 0xF0;
            return 1;
        }
        if (msg & 0x800) {
            if (!(W32(w, 0) & 0x200) && S32(&lbl_8022342C, 0x58) == 0x3E9) {
                S32(w, 4) = 0xF0;
                return 1;
            }
            if (S32(&lbl_8022342C, 0x54) == S32(w, 0x1C) && S32(&lbl_8022342C, 0x58) == S32(w, 0x18)) {
                TskReciveMsg(); /* las dos ramas de +0x64 llaman a lo mismo */
            }
        }
        return 0;
    }
    s = S32(w, 4);
    if (s >= 0xF2 || s < 0xF0) {
        if (lbl_80222FB0.value != 0) return 0;
        if (fn_8004F234(0) != 0) return 0;
    }
    switch (S32(w, 4)) {
    case 0:
        S32(w, 4) = 1;
        /* fallthrough */
    case 1:
        if (W32(PTR(w, 0xC), 0) & 0x10) {
            S32(w, 0x20) = 0x3C;
            S32(w, 4) = 2;
        }
        o = W32(PTR(w, 0xC), 0x40);
        if (o == 0 || o == W32(w, 0x10)) break;
        W32(w, 0x10) = o;
        eft_team_col(w + 0x38, fn_801093B8(DP(void, o)));
        break;
    case 2:
        W32(w, 0x20) = W32(w, 0x20) - 1; /* subic. en 32 bits: sin el UB de --INT_MIN */
        if (S32(w, 0x20) <= 0) S32(w, 4) = 3;
        F32(w, 0x40) = (f32)S32(w, 0x20) / lbl_8027A294.v;
        if (!(W32(PTR(w, 0xC), 0) & 0x10)) {
            F32(w, 0x40) = lbl_8027A250.v;
            S32(w, 4) = 1;
        }
        break;
    case 3:
        if (!(W32(PTR(w, 0xC), 0) & 0x10)) {
            F32(w, 0x40) = lbl_8027A250.v;
            S32(w, 4) = 1;
        }
        break;
    case 0xF0:
        S32(w, 4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(w, 8)));
        S32(w, 4) = -1;
        ret = 1;
        break;
    }
    return ret;
}

/* crear el efecto 0x4B/07/8 para el personaje c con los parámetros d (el llamador ya miró los pesos y el acompañante) */
void* fn_80105904(void* c, void* data) {
    u8* d = (u8*)data;
    u8* t;
    void* fl;
    HSD_GObj* g;

    if (c == NULL) return NULL;
    fl = fn_800710B0((char*)lbl_80202CA8, 0x808);
    if (fl == NULL) return NULL;
    t = (u8*)fn_80014F24(0x10, GFNP(fn_801054E8), DP(void, lbl_802773A8.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80105118), 0xF, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_3), t);
    memset(t, 0, 0x44);
    W32(t, 0) = W32(d, 0);
    W32(t, 0x18) = 0x47A;
    W32(t, 4) = 0;
    W32(t, 0xC) = GADDR(c);
    W32(t, 0x1C) = W32(c, 4) + 1;
    W32(t, 8) = GADDR(g);
    W32(t, 0x14) = GADDR(fl);
    W32(t, 0x24) = GADDR(fn_80114B0C(DP(void, W32(c, 0x114)), DP(void, W32(c, 0x110)), 3, -1));
    eft_team_col(t + 0x38, fn_801093B8(PTR(c, 0x40)));
    F32(t, 0x40) = lbl_8027A250.v;
    return t;
}


/* RKO (29/10/26 18:18) — T5.78 (P4): el efecto de fn_80105798 (Kumite de SCON4), gemelo de fn_80105904 con color fijo (la
 * entrada 4 de lbl_80202BC0) y sin recolorear: tarea fn_80105278 de un pool de nodos (prioridad 0x10) y GObj 0x8000
 * (p_link 0x1E, dibujo fn_80105118 en gx_link 0xF) con la tarea como datos de usuario (tipo 0x70) y call_zz_80014968_3
 * como liberador. Escritas desde el asm. */
s32 fn_800D0E68(void);   /* code_800cf300.c: lo llaman chr_phys.c y code_800376b0.c con la misma firma */
s32 fn_80105278(void* data, int msg);

/* tarea de fn_80105798 (T = 0x44 B, como la de fn_801054E8: +0 flags, +4 estado, +8 GObj, +0xC personaje, +0x10 rival
 * visto, +0x14 fichero, +0x18 id de mensaje 0x47A, +0x1C id+1 del personaje, +0x20 cuenta atrás, +0x24 matriz, +0x38
 * color, +0x40 alfa). Mensajes y pausa como fn_801054E8. 0 → 1; 1: apunta el rival nuevo (+0x40 del personaje, si no
 * es 0 ni el de antes) sin recolorear, con el bit 0x10 del personaje pasa a 2 con 60 frames, y si fn_800D0E68() da
 * distinto de 0 olvida el rival; 2: alfa = cuenta/60 y a 3 al acabar; 2 y 3 vuelven a 1 con alfa 1 sin el bit 0x10;
 * 0xF0 → 0xF1 → borrar el GObj, -1 y devolver 1 (si no, 0). */
/* RKO (29/10/26 19:04) — T5.78 (P4): -Warray-bounds de GCC en W32(PTR(w, 0xC), 0x40) (PTR puede ser NULL) es un falso positivo
 * (regla de T5.32): se apaga solo en esta función */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
s32 fn_80105278(void* data, int msg) {
    u8* w = (u8*)data;
    s32 ret = 0;
    u32 o;
    s32 s;

    if (msg != 0) {
        if (msg & 1) {
            S32(w, 4) = 0xF0;
            return 1;
        }
        if (msg & 0x800) {
            if (!(W32(w, 0) & 0x200) && S32(&lbl_8022342C, 0x58) == 0x3E9) {
                S32(w, 4) = 0xF0;
                return 1;
            }
            if (S32(&lbl_8022342C, 0x54) == S32(w, 0x1C) && S32(&lbl_8022342C, 0x58) == S32(w, 0x18)) {
                TskReciveMsg(); /* las dos ramas de +0x64 llaman a lo mismo */
            }
        }
        return 0;
    }
    s = S32(w, 4);
    if (s >= 0xF2 || s < 0xF0) {
        if (lbl_80222FB0.value != 0) return 0;
        if (fn_8004F234(0) != 0) return 0;
    }
    switch (S32(w, 4)) {
    case 0:
        S32(w, 4) = 1;
        /* fallthrough */
    case 1:
        o = W32(PTR(w, 0xC), 0x40);
        if (o != 0 && o != W32(w, 0x10)) W32(w, 0x10) = o;
        if (W32(PTR(w, 0xC), 0) & 0x10) {
            S32(w, 0x20) = 0x3C;
            S32(w, 4) = 2;
        }
        if (fn_800D0E68() != 0) W32(w, 0x10) = 0;
        break;
    case 2:
        W32(w, 0x20) = W32(w, 0x20) - 1; /* subic. en 32 bits: sin el UB de --INT_MIN */
        if (S32(w, 0x20) <= 0) S32(w, 4) = 3;
        F32(w, 0x40) = (f32)S32(w, 0x20) / lbl_8027A294.v;
        if (!(W32(PTR(w, 0xC), 0) & 0x10)) {
            F32(w, 0x40) = lbl_8027A250.v;
            S32(w, 4) = 1;
        }
        break;
    case 3:
        if (!(W32(PTR(w, 0xC), 0) & 0x10)) {
            F32(w, 0x40) = lbl_8027A250.v;
            S32(w, 4) = 1;
        }
        break;
    case 0xF0:
        S32(w, 4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(w, 8)));
        S32(w, 4) = -1;
        ret = 1;
        break;
    }
    return ret;
}
#pragma GCC diagnostic pop

/* crear el efecto para el personaje c con los parámetros d (+0 flags): como fn_80105904, con el color 4 de lbl_80202BC0 */
void* fn_80105798(void* c, void* data) {
    u8* d = (u8*)data;
    u8* t;
    void* fl;
    HSD_GObj* g;

    if (c == NULL) return NULL;
    fl = fn_800710B0((char*)lbl_80202CA8, 0x808);
    if (fl == NULL) return NULL;
    t = (u8*)fn_80014F24(0x10, GFNP(fn_80105278), DP(void, lbl_802773A8.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80105118), 0xF, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_3), t);
    memset(t, 0, 0x44);
    W32(t, 0) = W32(d, 0);
    W32(t, 0x18) = 0x47A;
    W32(t, 4) = 0;
    W32(t, 0xC) = GADDR(c);
    W32(t, 0x1C) = W32(c, 4) + 1;
    W32(t, 8) = GADDR(g);
    W32(t, 0x14) = GADDR(fl);
    W32(t, 0x24) = GADDR(fn_80114B0C(DP(void, W32(c, 0x114)), DP(void, W32(c, 0x110)), 3, -1));
    eft_team_col(t + 0x38, 4);
    F32(t, 0x40) = lbl_8027A250.v;
    return t;
}
/* liberador de los datos de usuario del GObj de fn_80105FD8: la propia tarea */
void call_zz_80014968_4(void* data) {
    TskFree(data);
}

/* tarea de fn_80105FD8 (T = 0x2C B: +0 flags, +4 estado, +8 GObj, +0xC personaje, +0x10 id de mensaje 0x479, +0x14 id+1
 * del personaje, +0x18 matriz, +0x28 radio). Mensajes como fn_801054E8 (con +0x10/+0x14). Sin mensaje: en pausa no
 * avanza (salvo en 0xF0/0xF1) y no mira fn_8004F234; 0 → 1, 1 no hace nada (el trabajo es del dibujo) y 0xF0 → 0xF1 →
 * borrar el GObj, -1 y devolver 1. El estado no se relee tras la pausa (r5). */
s32 fn_80105E7C(void* data, int msg) {
    u8* w = (u8*)data;
    s32 s;

    if (msg != 0) {
        if (msg & 1) {
            S32(w, 4) = 0xF0;
            return 1;
        }
        if (msg & 0x800) {
            if (!(W32(w, 0) & 0x200) && S32(&lbl_8022342C, 0x58) == 0x3E9) {
                S32(w, 4) = 0xF0;
                return 1;
            }
            if (S32(&lbl_8022342C, 0x54) == S32(w, 0x14) && S32(&lbl_8022342C, 0x58) == S32(w, 0x10)) {
                TskReciveMsg(); /* las dos ramas de +0x64 llaman a lo mismo */
            }
        }
        return 0;
    }
    s = S32(w, 4);
    if (s >= 0xF2 || s < 0xF0) {
        if (lbl_80222FB0.value != 0) return 0;
    }
    switch (s) {
    case 0:
        S32(w, 4) = 1;
        break;
    case 0xF0:
        S32(w, 4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(w, 8)));
        S32(w, 4) = -1;
        return 1;
    }
    return 0;
}

/* crear el efecto 0x4B/07/5 para el personaje c con los parámetros d (solo con el flag 0x20 de lbl_802233A8+4) */
void* fn_80105FD8(void* c, void* data) {
    u8* d = (u8*)data;
    u8* t;
    HSD_GObj* g;

    if (!(lbl_802233A8.flags4 & 0x20)) return NULL;
    if (c == NULL) return NULL;
    t = (u8*)fn_80014F24(0x10, GFNP(fn_80105E7C), DP(void, lbl_802773AC.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80105D58), 0xF, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_4), t);
    memset(t, 0, 0x2C);
    W32(t, 0) = W32(d, 0);
    W32(t, 0x10) = 0x479;
    W32(t, 4) = 0;
    W32(t, 0xC) = GADDR(c);
    W32(t, 0x14) = W32(c, 4) + 1;
    W32(t, 8) = GADDR(g);
    F32(t, 0x28) = (f32)(lbl_8027A248.v * (f64)F32(d, 4) * lbl_8027A1F8.v);
    W32(t, 0x18) = GADDR(fn_80114B0C(DP(void, W32(c, 0x114)), DP(void, W32(c, 0x110)), 3, -1));
    return t;
}

/* RKO (09/10/26 18:16) — T5.56: los dibujos de los dos efectos de T5.55 (callbacks GX de sus GObj; solo dibujan en el
 * pase 2) y lo que llaman, desde el asm. Los dos miran lo mismo antes de dibujar: estado de la tarea ≥ 1 y un personaje
 * sin +0x868 > 0, con el bit 0x1 de +0x0 y sin los bits 0x80002 de +0x130 ni 0x4000 de +0x14C.
 *  - fn_80105118 (efecto 8, tarea fn_801054E8): además, escena (GameCfg.sceneWork+8) < 9 y fn_8004F234(0) = 0; estado
 *    de GX con la textura del fichero (fn_80104EFC) y la cinta de fn_801048C4 (posición f32, color directo, uv por
 *    índice de lbl_80202BE8).
 *  - fn_80105D58 (efecto 5, tarea fn_80105E7C): además, con el bit 0x01000000 de +0x0, sin el 4 de +0x150; estado de GX
 *    sin textura (fn_80105B9C) y el abanico de fn_80105AA0 (posición f32, color por índice de lbl_8027A198).
 * Lo que va a la FIFO de GX pasa por eft_fifo_* (sin efecto hasta F7; ppcdiff no lo compara: validado aparte con el
 * registro de la FIFO del arnés privado de T5.55). Mientras fn_80114B0C (code_8010a6ac.c) siga en stub, la matriz del
 * hueco (+0x24 en la tarea de fn_801054E8, +0x18 en la de fn_80105E7C) vale 0: en la consola nunca es 0 (y leerla
 * fallaría); el port no dibuja en ese caso (solo en el port, como la regla de T5.29).
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.7 los eft_fifo_* llaman a gxfifo_* y escriben la FIFO del port
 * (include/guest/gxfifo.h), que leen gxdec, el volcado .dff (SCON4_GXFIFO_DFF) y dffview; ya no van «sin efecto». */
extern u8 lbl_80202BE8[];          /* .rodata: 4 pares uv (f32) de la cinta */
extern u8 lbl_8027A198[];          /* .sdata2: 2 colores del abanico (0x202020FF centro, 0x20202000 borde) */
extern const GXColor lbl_8027A1A0; /* 0x80808040 */
extern const GXColor lbl_8027A1A4; /* 0xFFFFFFFF */
extern const GXColor lbl_8027A1A8; /* 0x80808040 */
extern const GXColor lbl_8027A1AC; /* 0xFFFFFFFF */
extern const gf32 lbl_8027A270;    /* 16.0: largo máximo de la cinta */
extern const gf64 lbl_8027A278;    /* 16.0 (doble, para comparar) */
extern const gf32 lbl_8027A280;    /* 1e-5: empujón de x con |d| = 0 */
extern const gf32 lbl_8027A284;    /* 4.0: semiancho de la cinta */
extern const gf32 lbl_8027A288;    /* -4.0 */
extern const gf32 lbl_8027A28C;    /* 0.15: altura sobre el suelo de la 1.ª pasada */
extern const gf32 lbl_8027A290;    /* 0.16: de la 2.ª */
extern const gf32 lbl_8027A298;    /* 0.05: del abanico */
extern const gf32 lbl_8027A29C;    /* 182.04445 = 0x10000/360: grados → índice de la tabla de senos */
extern const gf32 lbl_8027A2A0;    /* 30.0: paso del abanico en grados */
extern GPTR(f32) lbl_8027703C;     /* tabla de senos (0x4000 entradas por vuelta, MATH_Init) */
void* fn_80062050(void);           /* stage.c: datos del escenario (+0xC x y +0x2C z del punto de referencia) */
f32 fn_80062090(void);             /* stage.c: altura del suelo */
void fn_80066ECC(void);            /* model1.c: niebla de la escena (o ninguna) */
f32 PSVECMag(const void* v);
void fn_80104EFC(void* cobj, u8* w);
void fn_801048C4(void* cobj, u8* w);
void fn_80105AA0(void* cobj, u8* w);
void fn_80105B9C(void* cobj);

/* vértice de la cinta: posición, color RGB de 3 bytes de la tarea + alfa, índice de uv */
static void eft_vtx_rgb(f32 x, f32 y, f32 z, const u8* rgb, u8 a, u8 uv) {
    eft_fifo_f32(x);
    eft_fifo_f32(y);
    eft_fifo_f32(z);
    eft_fifo_u8(rgb[0]);
    eft_fifo_u8(rgb[1]);
    eft_fifo_u8(rgb[2]);
    eft_fifo_u8(a);
    eft_fifo_u8(uv);
}

/* la cinta del efecto 8 en el suelo, desde el personaje hacia el rival que mira (+0x10: su +0x19C/+0x1A4) o, sin
 * rival, hacia el punto del escenario (fn_80062050: +0xC/+0x2C). p = matriz del hueco (+0x24) · +0x2C con y = 0,
 * d = destino - p (y = 0 - 0). Largo l = |d| con tope 16 (si |d| > 16 en doble; con NaN se queda) y d normalizado
 * (con |d| = 0, antes d.x += 1e-5). Lado c = d × (0, 1, 0) en línea (fmuls + fmsubs, como el asm). Cuadro
 * v0 = p + l·d - 4c, v1 = p + l·d + 4c, v2 = p + 4c, v3 = p - 4c, dos veces: a suelo + 0.15 con los colores de +0x38
 * (v0, v1) y +0x3C (v2, v3), y a suelo + 0.16 en blanco con la textura 1. Alfa = byte de alfa de cada color · +0x40
 * (fmuls; fctiwz y byte bajo). Las y de los vértices que el asm calcula y guarda en la pila se pisan con la altura. */
void fn_801048C4(void* cobj, u8* w) {
    gf32 p[3], q[3], d[3];
    f32 zero, one, l, m, s, cx, cy, cz, k4, k4n, ex, ez, ax, az, bx, bz, h;
    f32 v0x, v0z, v1x, v1z, v2x, v2z, v3x, v3z, al;
    u8 aa, ab;

    (void)cobj;
    if (W32(w, 0x10) != 0) {
        u8* r;

        PSMTXMultVec(DP(f32, W32(w, 0x24)), w + 0x2C, (void*)p);
        p[1].v = lbl_8027A208.v;
        r = PTR(w, 0x10); /* el asm relee +0x10 tras la llamada */
        q[0].v = F32(r, 0x19C);
        q[2].v = F32(r, 0x1A4);
        q[1].v = lbl_8027A208.v; /* el asm lee antes +0x1A0 y lo pisa */
    } else {
        PSMTXMultVec(DP(f32, W32(w, 0x24)), w + 0x2C, (void*)p);
        p[1].v = lbl_8027A208.v;
        q[0].v = F32(fn_80062050(), 0xC);
        q[1].v = lbl_8027A208.v;
        q[2].v = F32(fn_80062050(), 0x2C);
    }
    d[0].v = q[0].v - p[0].v;
    d[1].v = q[1].v - p[1].v;
    d[2].v = q[2].v - p[2].v;
    m = PSVECMag((void*)d);
    l = m;
    if ((f64)m > lbl_8027A278.v) l = lbl_8027A270.v;
    m = PSVECMag((void*)d);
    if (lbl_8027A208.v == m) { /* fcmpu + beq: con NaN normaliza */
        d[0].v = d[0].v + lbl_8027A280.v;
        m = PSVECMag((void*)d);
    }
    s = lbl_8027A250.v / m;
    d[0].v = d[0].v * s;
    d[1].v = d[1].v * s;
    d[2].v = d[2].v * s;

    zero = lbl_8027A208.v;
    one = lbl_8027A250.v;
    cx = PPC_FMSUBS(d[1].v, zero, d[2].v * one);
    cy = PPC_FMSUBS(d[2].v, zero, d[0].v * zero);
    cz = PPC_FMSUBS(d[0].v, one, d[1].v * zero);
    (void)cy; /* solo daría las y, que se pisan */
    k4 = lbl_8027A284.v;
    k4n = lbl_8027A288.v;
    ex = p[0].v + d[0].v * l;
    ez = p[2].v + d[2].v * l;
    ax = cx * k4;
    az = cz * k4;
    bx = cx * k4n;
    bz = cz * k4n;
    v0x = ex + bx;
    v0z = ez + bz;
    v1x = ex + ax;
    v1z = ez + az;
    v2x = p[0].v + ax;
    v2z = p[2].v + az;
    v3x = p[0].v + bx;
    v3z = p[2].v + bz;
    al = F32(w, 0x40);
    aa = (u8)PPC_FCTIWZ((f32)B8(w, 0x3B) * al);
    ab = (u8)PPC_FCTIWZ((f32)B8(w, 0x3F) * al);

    h = lbl_8027A28C.v + fn_80062090();
    GXBegin(0x80, 0, 4);
    eft_vtx_rgb(v0x, h, v0z, w + 0x38, aa, 0);
    eft_vtx_rgb(v1x, h, v1z, w + 0x38, aa, 1);
    eft_vtx_rgb(v2x, h, v2z, w + 0x3C, ab, 2);
    eft_vtx_rgb(v3x, h, v3z, w + 0x3C, ab, 3);

    h = lbl_8027A290.v + fn_80062090();
    GXSetTevOrder(0, 0, 1, 4);
    GXBegin(0x80, 0, 4);
    eft_vtx(v0x, h, v0z, aa, 0);
    eft_vtx(v1x, h, v1z, aa, 1);
    eft_vtx(v2x, h, v2z, ab, 2);
    eft_vtx(v3x, h, v3z, ab, 3);
}

/* estado de GX de la cinta: como fn_8010387C (burbujas) pero con mezcla normal (srcalpha, 1 - srcalpha), ambiente
 * 0x80808040 y dos texturas del fichero de la tarea (+0x14 → +4) en los mapas 0 y 1 */
void fn_80104EFC(void* cobj, u8* w) {
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027A1A8);
    GXSetChanMatColor(4, lbl_8027A1AC);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
    fn_800E592C(DP(void, W32(PTR(w, 0x14), 4)), 0, 0, 0, 0);
    fn_800E592C(DP(void, W32(PTR(w, 0x14), 4)), 1, 0, 1, 0);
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

/* callback GX del GObj del efecto 8 (fn_80105904); HSD_CObjGetCurrent va antes de mirar el pase, como el asm */
void fn_80105118(void* gobj, int pass) {
    u32 wa = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* w;
    u8* c;

    if ((u32)pass != 2) return;
    w = DP(u8, wa);
    if (S32(w, 4) < 1) return;
    c = PTR(w, 0xC);
    if (S32(c, 0x868) > 0) return;
    if (!(W32(c, 0) & 1)) return;
    if (W32(c, 0x130) & 0x80002) return;
    if (W32(c, 0x14C) & 0x4000) return;
    if (S32(DP(u8, lbl_802261D8.sceneWork), 8) >= 9) return;
    if (fn_8004F234(0) != 0) return;
    fn_80104EFC(cobj, w);
    GXSetArray(0xD, lbl_80202BE8, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_801048C4(cobj, w);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* el abanico del efecto 5 (GX_TRIANGLEFAN, 14 vértices) en el suelo alrededor del personaje: centro = matriz del hueco
 * (+0x18) · +0x1C a suelo + 0.05 (color 0) y 13 puntos de radio +0x28 (releído en cada vuelta) cada 30° de 0 a 360°
 * (color 1). Índice de la tabla de senos: fctiwz(182.04·ángulo) + 2, srawi 2 y slwi 2 en 16 bits (el coseno, +0x1000
 * entradas); x = r·cos + cx y z = r·sen + cz con fmadds. */
void fn_80105AA0(void* cobj, u8* w) {
    gf32 c[3];
    f32 ang, k, step, y;
    u32 tab;
    int i;

    (void)cobj;
    PSMTXMultVec(DP(f32, W32(w, 0x18)), w + 0x1C, (void*)c);
    y = lbl_8027A298.v + fn_80062090();
    ang = lbl_8027A208.v;
    GXBegin(0xA0, 0, 0xE);
    eft_fifo_f32(c[0].v);
    eft_fifo_f32(y);
    eft_fifo_f32(c[2].v);
    eft_fifo_u8(0);
    k = lbl_8027A29C.v;
    step = lbl_8027A2A0.v;
    tab = GV(lbl_8027703C);
    for (i = 0; i < 13; i++) {
        u32 q = (u32)((s32)((u32)PPC_FCTIWZ(k * ang) + 2) >> 2);
        f32 cs = DP(gf32, tab + (((q + 0x1000) << 2) & 0xFFFC))->v;
        f32 sn = DP(gf32, tab + ((q << 2) & 0xFFFC))->v;
        f32 r = F32(w, 0x28);

        ang = ang + step;
        eft_fifo_f32(PPC_FMADDS(r, cs, c[0].v));
        eft_fifo_f32(y);
        eft_fifo_f32(PPC_FMADDS(r, sn, c[2].v));
        eft_fifo_u8(1);
    }
}

/* estado de GX del abanico: un canal de color sin texturas (TEV: color del rasterizador; alfa, el suyo por la
 * constante), mezcla normal, matriz de vista de la cámara, sin culling y con la niebla de la escena (fn_80066ECC) */
void fn_80105B9C(void* cobj) {
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027A1A0);
    GXSetChanMatColor(4, lbl_8027A1A4);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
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
    PSMTXIdentity((f32*)m);
    GXLoadTexMtxImm((void*)m, 0x1E, 1);
    HSD_CObjGetViewingMtx(cobj, (f32(*)[4])m);
    GXLoadPosMtxImm((f32(*)[4])m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fn_80066ECC();
}

/* callback GX del GObj del efecto 5 (fn_80105FD8) */
void fn_80105D58(void* gobj, int pass) {
    u32 wa = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* w;
    u8* c;
    u32 f;

    if ((u32)pass != 2) return;
    w = DP(u8, wa);
    if (S32(w, 4) < 1) return;
    c = PTR(w, 0xC);
    if (S32(c, 0x868) > 0) return;
    f = W32(c, 0);
    if (!(f & 1)) return;
    if (W32(c, 0x130) & 0x80002) return;
    if (W32(c, 0x14C) & 0x4000) return;
    if ((f & 0x01000000) && (W32(c, 0x150) & 4)) return;
    fn_80105B9C(cobj);
    GXSetArray(0xB, lbl_8027A198, 4);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    fn_80105AA0(cobj, w);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* RKO (08/10/26 14:11) — T5.54: pools de nodos de los efectos (fn_80106188 los crea y fn_80106124 los libera) */
void fn_80106124(void) {
    SLIB_M_Free(EFT_POOL, DP(void, lbl_802773A4.v));
    lbl_802773A4.v = 0;
    SLIB_M_Free(EFT_POOL, DP(void, lbl_802773A8.v));
    lbl_802773A8.v = 0;
    SLIB_M_Free(EFT_POOL, DP(void, lbl_802773AC.v));
    lbl_802773AC.v = 0;
}

void fn_80106188(void) {
    lbl_802773AC.v = GADDR(fn_80014FBC(0xC, 0x2C));
    lbl_802773A8.v = GADDR(fn_80014FBC(4, 0x44));
    lbl_802773A4.v = GADDR(fn_80014FBC(4, 0x3C));
}

/* RKO (08/10/26 14:11) — T5.54: copiar al modelo del proyectil en curso (+0xD8), hueco a hueco desde el último
 * (nº de huecos del modelo +0xDC), los 0x14 B de +0xC y la palabra +4 del nodo +8 de cada entrada de la cadena +0xB0
 * (siguiente en +4). La fuente es siempre la cabeza de la cadena del modelo +0xDC, como en el asm. */
void fn_801063D0(void) {
    u8* p = DP(u8, lbl_802773B8.v);
    u8* m2 = PTR(p, 0xDC);
    u8* m1 = PTR(p, 0xD8);
    s32 i = S32(m2, 0x38) - 1;
    u32 off = (u32)i * 0xB4;

    for (; i >= 0; i--, off -= 0xB4) {
        u32 src = DP(gu32, W32(m2, 0x3C) + off + 0xB0)->v;
        u32 dst = DP(gu32, W32(m1, 0x3C) + off + 0xB0)->v;

        while (dst != 0) {
            u8* dn = DP(u8, dst);

            memcpy(PTR(PTR(dn, 8), 0xC), PTR(PTR(DP(u8, src), 8), 0xC), 0x14);
            W32(PTR(dn, 8), 4) = W32(PTR(DP(u8, src), 8), 4);
            dst = W32(dn, 4);
        }
    }
}

/* fin del script del proyectil (seq = p+0x74, de 0x28 B): borrar su objeto (salvo los bits 0x30000), y devolver sus
 * registros a la lista libre del tipo k (lbl_8024361C[k]: la palabra anterior al bloque enlaza) */
void fn_80106E04(u8* seq, s32 k) {
    u32 o = W32(seq, 0x20);
    u32 r;

    if (o != 0 && !(W32(DP(u8, o), 0) & 0x30000)) DeleteObj(DP(ObjEntry, o));
    W32(seq, 0x20) = 0;
    W32(seq, 0x24) = 0;
    r = W32(seq, 0x14);
    if (r != 0) {
        u8* h = DP(u8, EFT_FN(lbl_8024361C, k));

        W32(DP(u8, r - 4), 0) = W32(h, 0);
        W32(h, 0) = r - 4;
    }
    W32(seq, 0x14) = 0;
}

/* manejador de fin (evento 0x200) del script del proyectil: el mismo código que SEQ_Exit (seq_main.c), con la
 * guarda de pila del port. El asm devuelve el último pc (o r5 sin tocar sin manejador); nadie lo usa. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wscalar-storage-order" /* seq/r big-endian a seq_trace/seq_handler_check (void*) */
void fn_80106E90(_SEQ_T* seq, int x) {
    SREG_T* g = DP(SREG_T, seq->reg);
    SREG_T* r;
    seqw* pc;

    (void)x;
    g->r[SG_EVENT] = 0;
    if (g->r[SG_EVMASK] & 0x200) {
        g->r[SG_EVENT] = 0x200;
        DP(SREG_T, seq->reg)->r[SG_TID] = 0xFFFC0001;
        g = DP(SREG_T, seq->reg);
        r = g + 1;
        pc = DP(seqw, g->r[SG_EVPC]);
        if (pc != NULL) {
            s32 sp0_ = r->r[ST_SP];   /* T5.49: guarda de pila del manejador (seq.h) */
            unsigned int hits0_ = gunimpl_any_hits;
            seqw* pc0_ = pc;

            do {
                pc = SEQ_CMD(seq, r, pc);
            } while (pc != NULL);
            seq_handler_check(seq, r, pc0_, sp0_, hits0_);
        }
    }
}
#pragma GCC diagnostic pop

/* RKO (08/10/26 14:11) — T5.54: tabla de filtros lbl_80213478 (p = proyectil) */
s32 return_0(void) { return 0; }

/* [5]: borrar el proyectil p (tipo k = p+0xD4): fin del script, modelo +0xD8 (dependencias, fuera del gx_link,
 * oculto), fuera de su lista (enlace +0xA8) y a la lista libre del tipo (la palabra p-4 enlaza) */
s32 fn_801071BC(u8* p) {
    u8 k = B8(p, 0xD4);
    u32 m;

    set_current_projectile(p);
    fn_801083B0(1);
    m = W32(p, 0xD8);
    if (m != 0 && (W32(DP(u8, m), 0) & 0x800)) fn_80070CE8(DP(void, m), 0);
    if (W32(p, 0xD8) != 0) {
        if (W32(PTR(p, 0xD8), 0) & 0x4000) {
            fn_801063D0();
            W32(PTR(p, 0xD8), 0) &= ~0x4000u;
        }
        if (B8(PTR(PTR(p, 0xD8), 0x30), 3) != 0xFF) fn_801D87D0(DP(HSD_GObj, W32(PTR(p, 0xD8), 0x30)));
        W32(PTR(p, 0xD8), 0) |= 1;
        W32(PTR(p, 0xD8), 0) &= ~0x20000u;
    }
    fn_80109324();
    fn_80106E90((_SEQ_T*)(p + 0x74), 0);
    fn_80106E04(p + 0x74, k);
    eft_unlink(p + 0xA8);
    {
        u8* h = DP(u8, EFT_FN(lbl_80243650, k));

        W32(p, -4) = W32(h, 0);
        W32(h, 0) = GADDR(p) - 4;
    }
    return 0;
}

/* [4]: actualizar las dependencias del modelo (flag 0x800) */
s32 fn_801072D4(u8* p) {
    u32 m = W32(p, 0xD8);

    if (m != 0 && (W32(DP(u8, m), 0) & 0x800)) fn_80070DF8(DP(void, m), 0);
    return 0;
}

/* [3]: posición del proyectil (+0x100) a la traslación del hueco 0 del modelo y recalcular (fn_80065C18) */
s32 fn_80107314(u8* p) {
    if (W32(p, 0xD8) != 0) {
        u8* s = PTR(PTR(p, 0xD8), 0x3C);

        W32(s, 0x80) = W32(p, 0x100);
        W32(s, 0x90) = W32(p, 0x104);
        W32(s, 0xA0) = W32(p, 0x108);
        fn_80065C18(PTR(p, 0xD8));
    }
    return 0;
}

/* [2]: con modelo, para cada entrada (0x40 B) de la tabla del objeto +0x58 (nº en +0x34, tabla en +0x3C) con +8 ≥ 0,
 * sin los bits 3 y con alguno de 0x30000000: +0x30 = matriz (+4) · +0x20 */
s32 fn_80107364(u8* p) {
    if (W32(p, 0xD8) != 0) {
        s32 n = S32(PTR(p, 0x58), 0x34);
        s32 i;
        u32 off = 0;

        for (i = 0; i < n; i++, off += 0x40) {
            u8* e = DP(u8, W32(PTR(p, 0x58), 0x3C) + off);

            if (S32(e, 8) < 0) continue;
            if (W32(e, 0) & 3) continue;
            if (!(W32(e, 0) & 0x30000000)) continue;
            W32(e, 0x30) = W32(e, 0x20);
            W32(e, 0x34) = W32(e, 0x24);
            W32(e, 0x38) = W32(e, 0x28);
            PSMTXMultVec(DP(f32, W32(e, 4)), e + 0x30, e + 0x30);
        }
    }
    return 0;
}

/* [1]: un frame del script del proyectil y, si sigue, su manejador por tipo (lbl_80213490[+0xC4]); 1 = borrar.
 * +0x30 = -(+0xF0) */
s32 fn_8010742C(u8* p) {
    s32 r = 0;

    set_current_projectile(p);
    if (SEQ_Exec((_SEQ_T*)(p + 0x74), 0) == 0) r = 1;
    if (r == 0) {
        if (GFNCALL(s32 (*)(void*), EFT_FN(lbl_80213490, S16(p, 0xC4)))(p) != 0) r = 1;
    }
    W32(p, 0x30) = -W32(p, 0xF0);
    return r;
}

/* RKO (08/10/26 14:11) — T5.54: paso por frame de los proyectiles de las listas 0-3. Primero el modelo (+0xD8):
 * oculto con el flag 0x10, con el bit 0x80 en el modo de fn_8004F2D8 o con el flag 0x2000. Si el proyectil se
 * congela (se oculta y se marca 0x20 en +0x9C, o solo se marca) no avanza; si no, filtros 1, 2 y 3 de
 * lbl_80213478 (lbl_80202CB8) y, al primero que diga 1, el [5] lo borra. Con el flag 1 (+0x9C) se congela en el modo
 * de fn_8004F460 o en el de fn_8004F234 sin el flag 0x1000; sin él, en el de fn_8004F234 manda el dueño (+0xC8):
 * fn_800E42F0 lo congela, fn_800E4230 lo termina (estado 0xF0, manejador por tipo y borrar; sin modelo, solo borrar)
 * y si no, se congela con 0x80000 o sin 0x1000; fn_8004F3F0(NULL) solo lo marca. */
#define EFT_HIDE(p)                                \
    do {                                           \
        W32(PTR(p, 0xD8), 0) |= 1;                 \
        W32(p, 0x9C) |= 0x20;                      \
    } while (0)

static void eft_proj_frame(u8* p) {
    u32 c = W32(p, 0xC8);
    s32 j;

    W32(p, 0x9C) &= ~0x20u;
    if (W32(p, 0xD8) != 0) {
        W32(PTR(p, 0xD8), 0) &= ~1u;
        if (W32(p, 0x9C) & 0x10) {
            W32(PTR(p, 0xD8), 0) |= 1;
        } else if (fn_8004F2D8(0) != 0) {
            W32(PTR(p, 0xD8), 0) |= 0x80;
        } else if (W32(p, 0x9C) & 0x2000) {
            W32(PTR(p, 0xD8), 0) |= 0x80;
        } else {
            W32(PTR(p, 0xD8), 0) &= ~0x80u;
        }
        if (W32(p, 0x9C) & 1) {
            if (fn_8004F460(0) != 0) {
                EFT_HIDE(p);
                return;
            }
            if (fn_8004F234(0) != 0 && !(W32(p, 0x9C) & 0x1000)) {
                EFT_HIDE(p);
                return;
            }
        } else {
            if (fn_8004F234(0) != 0) {
                if (fn_800E42F0(DP(void, c)) != 0) {
                    EFT_HIDE(p);
                    return;
                }
                if (fn_800E4230(DP(void, c)) != 0) {
                    W32(p, 0xB8) = 0xF0;
                    GFNCALL(s32 (*)(void*), EFT_FN(lbl_80213490, S16(p, 0xC4)))(p);
                    GFNCALL(s32 (*)(void*), lbl_80213478[5].v)(p);
                    return;
                }
                if ((W32(p, 0x9C) & 0x80000) || !(W32(p, 0x9C) & 0x1000)) {
                    EFT_HIDE(p);
                    return;
                }
            }
            if (fn_8004F3F0(NULL) != 0) {
                W32(p, 0x9C) |= 0x20;
                return;
            }
        }
    } else if (W32(p, 0x9C) & 1) {
        if (fn_8004F460(0) != 0) {
            W32(p, 0x9C) |= 0x20;
            return;
        }
        if (fn_8004F234(0) != 0 && !(W32(p, 0x9C) & 0x1000)) {
            W32(p, 0x9C) |= 0x20;
            return;
        }
    } else {
        if (fn_8004F234(0) != 0) {
            if (fn_800E42F0(DP(void, c)) != 0) {
                W32(p, 0x9C) |= 0x20;
                return;
            }
            if (fn_800E4230(DP(void, c)) != 0) {
                GFNCALL(s32 (*)(void*), lbl_80213478[5].v)(p);
                return;
            }
            if ((W32(p, 0x9C) & 0x80000) || !(W32(p, 0x9C) & 0x1000)) {
                W32(p, 0x9C) |= 0x20;
                return;
            }
        }
        if (fn_8004F3F0(NULL) != 0) {
            W32(p, 0x9C) |= 0x20;
            return;
        }
    }
    for (j = 0; j < 3; j++) {
        if (GFNCALL(s32 (*)(void*), EFT_FN(lbl_80213478, lbl_80202CB8[j].v))(p) != 0) {
            GFNCALL(s32 (*)(void*), lbl_80213478[5].v)(p);
            return;
        }
    }
}

void fn_801074C0(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        u8* n = PTR(get_projectiles(i), 8);
        u32 o;

        while ((o = W32(n, 0)) != 1) {
            eft_proj_frame(DP(u8, o));
            n = PTR(n, 8);
        }
    }
}

/* RKO (10/10/26 13:30) — T5.59: read_projectile_header y read_projectile, desde el asm. Son SEQ_Setup y
 * SEQ_Setup_Inner (seq_main.c) para el script de un proyectil (create_projectile, eft_proj.c, 183 llamadas como stub:
 * devolvía 0 y el proyectil volvía al pool sin crearse), con los registros sacados de la lista libre del tipo k
 * (lbl_8024361C[k] = lbl_80243578+0xA4: pools de nodos de 0x2A8 B que crea fn_80109898, 0x46/02, en eft_proj.c; la
 * palabra 0 de cada nodo enlaza y el bloque empieza en +4) en vez del montón; no se comprueba que quepa, como en el asm.
 * seq = p+0x74 (_SEQ_T de 0x28 B). Aritmética u32 como el asm (mullw/mulli, srwi y clrrwi). Con esto create_projectile
 * crea proyectiles de verdad y corren sus scripts y sus manejadores por tipo (lbl_80213490: 69 de 78 siguen en stub). */
s32 read_projectile_header(u8* seq, s32 nthr, s32 nglob, s32 nstack, s32 k);
s32 read_projectile(void* obj, void* script, s32 z, s32 d, s32 k);

/* +0x8 = nthr + 1 hilos, +0xC globales, +0x10 pila por hilo, +0x0 = palabras (globales + pilas de los hilos 1… +
 * registros); registros (+0x14) = nodo libre del tipo k + 4 (0 sin nodo → 0), +0x18 = zona global tras los 0x60 B por
 * hilo y +0x1C = pilas; los registros a cero (memset de MSL). Devuelve 1, o 0 sin nodo. */
s32 read_projectile_header(u8* seq, s32 nthr, s32 nglob, s32 nstack, s32 k) {
    u32 n, h, r;

    W32(seq, 0x8) = (u32)nthr + 1;
    W32(seq, 0xC) = (u32)nglob;
    W32(seq, 0x10) = (u32)nstack;
    n = W32(seq, 0x8);
    W32(seq, 0x0) = W32(seq, 0xC) + (((n * 0x60) >> 2) + W32(seq, 0x10) * (n - 1));
    h = EFT_FN(lbl_8024361C, k);
    r = W32(DP(u8, h), 0);
    if (r != 0) {
        W32(DP(u8, h), 0) = W32(DP(u8, r), 0);
        r += 4;
    }
    W32(seq, 0x14) = r;
    if (W32(seq, 0x14) == 0) return 0;
    W32(seq, 0x18) = W32(seq, 0x14) + ((W32(seq, 0x8) * 0x60) & ~3u);
    W32(seq, 0x1C) = W32(seq, 0x18) + (W32(seq, 0xC) << 2);
    memset(DP(void, W32(seq, 0x14)), 0, (W32(seq, 0x8) * 0x60) & ~3u);
    return 1;
}

/* script del proyectil obj: +0x98 = script, +0x94 = z (el objeto del script; create_projectile pasa 0) y la cabecera
 * en script + d (hilos - 1, globales, pila). Pila de cada hilo i ≥ 1 = pilas + pila·(n - i) palabras; el hilo 0 (estado
 * global) a cero hasta r[0x16], SG_TASK = obj, la copia de _SEQ_T en SG_SEQ, SG_SPEED = 0x100 y el pc del hilo 1 tras
 * la cabecera (+0x10). Devuelve 1, o 0 si no hay nodo de registros. */
s32 read_projectile(void* obj, void* script, s32 z, s32 d, s32 k) {
    u8* p = (u8*)obj;
    u8* s = p + 0x74;
    u32 hd = GADDR(script) + (u32)d;
    u32 off;
    s32 i, n;
    u8* g;

    W32(p, 0x98) = GADDR(script);
    W32(p, 0x94) = (u32)z;
    if (read_projectile_header(s, S32(DP(u8, hd), 0x0), S32(DP(u8, hd), 0x4), S32(DP(u8, hd), 0x8), k) == 0) return 0;
    for (i = 1, off = 0x60; i < (n = S32(s, 0x8)); i++, off += 0x60) /* n se relee en cada vuelta (cmpw) */
        DP(gu32, W32(s, 0x14) + off + 0x5C)->v = W32(s, 0x1C) + ((W32(s, 0x10) * (u32)(n - i)) << 2);
    g = PTR(s, 0x14);
    for (i = 0; i < 0x17; i++) W32(g, i * 4) = 0;
    W32(g, SG_TASK * 4) = GADDR(p);
    W32(g, (SG_SEQ + 0) * 4) = W32(s, 0x0);
    W32(g, (SG_SEQ + 1) * 4) = W32(s, 0x8);
    W32(g, (SG_SEQ + 2) * 4) = W32(s, 0xC);
    W32(g, (SG_SEQ + 3) * 4) = W32(s, 0x10);
    W32(g, (SG_SEQ + 4) * 4) = W32(s, 0x14);
    W32(g, (SG_SEQ + 5) * 4) = W32(s, 0x18);
    W32(g, (SG_SEQ + 6) * 4) = W32(s, 0x1C);
    W32(g, (SG_SEQ + 7) * 4) = W32(s, 0x20);
    W32(g, (SG_SEQ + 8) * 4) = W32(s, 0x24);
    W32(g, SG_SPEED * 4) = 0x100;
    W32(PTR(s, 0x14), 0x60 + ST_PC * 4) = hd + 0x10;
    return 1;
}

/* RKO (10/10/26 16:13) — T5.60: fn_801067AC desde el asm: estado [+0xB8] del proyectil en curso (lbl_802773B8; lo lee
 * 0x47 de la VM en seq6.c). */
u32 fn_801067AC(void) { return W32(DP(u8, lbl_802773B8.v), 0xB8); }

/* RKO (10/10/26 17:05) — T5.60: accesores del proyectil del grupo 0x4C de la VM (seq6.c), desde el asm. Con p NULL
 * devuelven NULL; si no, devuelven p (el asm deja r3 intacto). «Espejo» = 4 en +0x0 del descriptor (+0x114) del dueño
 * (+0xC8). fn_801069A8: +0x130/+0x134/+0x138 = 0.1·(x, y, z) en doble y frsp (x con el signo cambiado en espejo);
 * fn_80106C50 / fn_80106CD0: +0xE8/+0xEC y +0x1C/+0x24 = fctiwz(16·(±x, y)); fn_80106D50: +0xFC = x; fn_80106D84:
 * +0xE0 = v, +0xE2 = -1 (sth). */
extern const gf64 lbl_8027A2C0;    /* 0.1 */
extern const gf32 lbl_8027A2E0;    /* 16.0 */
#define EFT_MIRROR(p) (W32(PTR(PTR(p, 0xC8), 0x114), 0) & 4)

void* fn_801069A8(void* pv, f32 x, f32 y, f32 z) {
    u8* p = (u8*)pv;

    if (p == NULL) return NULL;
    if (EFT_MIRROR(p))
        F32(p, 0x130) = PPC_FRSP(-(lbl_8027A2C0.v * (f64)x));
    else
        F32(p, 0x130) = PPC_FRSP(lbl_8027A2C0.v * (f64)x);
    F32(p, 0x134) = PPC_FRSP(lbl_8027A2C0.v * (f64)y);
    F32(p, 0x138) = PPC_FRSP(lbl_8027A2C0.v * (f64)z);
    return pv;
}

void* fn_80106C50(void* pv, f32 x, f32 y) {
    u8* p = (u8*)pv;

    if (p == NULL) return NULL;
    if (EFT_MIRROR(p))
        S32(p, 0xE8) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A2E0.v, -x));
    else
        S32(p, 0xE8) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A2E0.v, x));
    S32(p, 0xEC) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A2E0.v, y));
    return pv;
}

void* fn_80106CD0(void* pv, f32 x, f32 y) {
    u8* p = (u8*)pv;

    if (p == NULL) return NULL;
    if (EFT_MIRROR(p))
        S32(p, 0x1C) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A2E0.v, -x));
    else
        S32(p, 0x1C) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A2E0.v, x));
    S32(p, 0x24) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A2E0.v, y));
    return pv;
}

void* fn_80106D50(void* pv, f32 x) {
    if (pv == NULL) return NULL;
    F32(pv, 0xFC) = x;
    return pv;
}

void* fn_80106D84(void* pv, s16 v) {
    if (pv == NULL) return NULL;
    S16(pv, 0xE0) = v;
    S16(pv, 0xE2) = -1;
    return pv;
}
#undef EFT_MIRROR
/* RKO (12/10/26 19:36) — T5.62: fn_80106820, desde el asm: el subopcode 0x2D del grupo 0x4C de la VM (seq6.c) pone los
 * huecos w+0x1E y w+0x20 (+0xE2/+0xE4) del proyectil en curso (lbl_802773B8), releyendo el global para la segunda
 * escritura como el asm. Como stub (lo empezó a alcanzar la ejecución larga con fn_8011D2FC) dejaba w+0x1E = -1 (el de
 * fn_80106D84) y fn_8013A50C pedía a fn_80114B0C un hueco inexistente (JObj NULL → 0x44 → gmem). */
void fn_80106820(s16 x, s16 y);

void fn_80106820(s16 x, s16 y) {
    S16(DP(u8, lbl_802773B8.v), 0xE2) = x;
    S16(DP(u8, lbl_802773B8.v), 0xE4) = y;
}

/* RKO (12/10/26 20:15) — T5.62 (rev-ef210; bloque para code_80103550.c, a empalmar antes del #endif final): fn_80106814,
 * desde el asm (lwz del proyectil en curso lbl_802773B8 + lwz +0x68): +0x68 del proyectil en curso (set_current_projectile).
 * La llama 0x4C/1E de la VM principal (seq6.c), que guarda el resultado en r19/r21. Como stub devolvía 0 y, con ef210 y
 * e9594 integrados juntos, el script del proyectil leía después [r19 + 0x130] (0x04/03 en 0x8037A590) → SIGSEGV en
 * SEQ_CmdI en el frame 17645 de la ejecución larga. */
u32 fn_80106814(void);
u32 fn_80106814(void) { return DP(gu32, lbl_802773B8.v + 0x68)->v; }

/* RKO (12/10/26 22:14) — T5.63: el resto de los parámetros de proyectil del grupo 0x4C de la VM (seq6.c) y los dos que
 * llaman los manejadores por tipo de code_80133afc.c, desde el asm.
 *  - Accesores encadenables de un proyectil p (como fn_801069A8 y compañía): con p NULL devuelven NULL; si no, devuelven
 *    p (el asm deja r3 intacto) y 0x4C los guarda en r19/r21. Como stub devolvían 0 aunque p existiera.
 *    fn_80106930/fn_80106944 no comprueban p (la consola fallaría igual con NULL).
 *  - Del proyectil en curso (lbl_802773B8): fn_801067C4 (escala uniforme del hueco 0 del modelo +0xD8: +0x14/+0x18/+0x1C
 *    = x, +0x20 = 0, y el bit 0x80), fn_801063B0, fn_801067B8, fn_80106758/fn_80106780 (modelo +0xD8), el tinte de los
 *    modelos (fn_8010646C: alfa +0xC de cada nodo; fn_801064EC: color +4-+7; fn_80106640: flags +4; recorren los huecos
 *    del modelo +0xDC y en paralelo las cadenas +0xB0 de los dos modelos, parando al final de la del +0xDC), fn_801066BC
 *    (flags del JObj de un hueco y recompilar el TEV de sus MObj) y los sonidos fn_801061D4/fn_80106240 del dueño +0xC8.
 *  - fn_801062B0 (w = p+0xC4; 148 llamadas desde los manejadores por tipo): contador +0x12C hasta +0x128 (devuelve 1 al
 *    llegar, sin tocar nada) y, según +0x11C, el alfa (n - k)/n con fn_8010646C o el color a + k·(b - a)/n (+0x120/+0x124)
 *    con fn_801064EC. Los manejadores no usan el retorno.
 * «Espejo» = 4 en +0x0 del descriptor (+0x114) del dueño (+0xC8), como fn_801069A8. Floats con ppcfp.h (frA del asm). */
extern const gf32 lbl_8027A2B8;    /* 0.0 */
extern const gf32 lbl_8027A2C8;    /* 1.0 */
extern const gf32 lbl_8027A2CC;    /* 0.25 */
extern const gf32 lbl_8027A2D0;    /* 0.5 */
extern const gf32 lbl_8027A2D4;    /* 0.2 */
extern const gf32 lbl_8027A2D8;    /* 0.125 */
extern const gf32 lbl_8027A2DC;    /* 1.5 */
struct HSD_JObj;
struct HSD_MObj;
void HSD_JObjSetFlagsAll(struct HSD_JObj* jobj, u32 flags);
void HSD_JObjClearFlagsAll(struct HSD_JObj* jobj, u32 flags);
void* HSD_JObjGetDObj(struct HSD_JObj* jobj);
void HSD_MObjCompileTev(struct HSD_MObj* mobj);
void fn_80063EE4(void* m, f32 frame);
s32 sound_effect_randomize(u8* c, s32 id, s32 mode);
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
void fn_801061D4(s32 x, s32 y);
void fn_80106240(u32 x);
s32 fn_801062B0(void* w);
void fn_801063B0(s32 a, f32 x, f32 y, s32 b);
void fn_8010646C(f32 v);
void fn_801064EC(f32 v);
void fn_80106640(u32 set, u32 clr);
void fn_801066BC(s32 i, u32 set, u32 clr);
void fn_80106758(void);
void fn_80106780(void);
s16 fn_801067B8(void);
void fn_801067C4(f32 x);
void* fn_80106834(void* pv, s32 x, s32 y);
void* fn_8010687C(void* pv, s32 i, f32 v);
void* fn_801068D8(void* pv, u32 set, u32 clr);
void* fn_80106904(void* pv, u32 set, u32 clr);
void* fn_80106930(void* pv, f32 v);
void* fn_80106944(void* pv, f32 v);
void* fn_80106958(void* pv, f32 v);
void* fn_80106A14(void* pv, s32 v);
void* fn_80106A30(void* pv, f32 v);
void* fn_80106AC4(void* pv, s32 x, s32 y, s32 k);
void* fn_80106D68(void* pv, s16 x, s16 y);
void* fn_80106DA4(void* pv, s32 i, f32 v);
void* fn_80106DC4(void* pv, s32 i, u32 v);
void* fn_80106DE4(void* pv, s32 i, u32 v);

#define PJ_CUR      DP(u8, lbl_802773B8.v)
/* -Warray-bounds en las cadenas DP() que pueden ser NULL (modelo → huecos → nodo): falso positivo (f5_workflow, T5.32) */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
#define PJ_MIRROR(p) (W32(PTR(PTR(p, 0xC8), 0x114), 0) & 4)
/* nodo de la cadena del hueco (off = i·0xB4) del modelo m: la palabra en m->huecos + off + 0xB0 */
#define PJ_CHAIN(m, off) (DP(gu32, W32(m, 0x3C) + (off) + 0xB0)->v)
/* bloque +0xC del nodo +8 de un eslabón e de la cadena */
#define PJ_LEAF(e) PTR(PTR(DP(u8, e), 8), 0xC)

/* sonido id del dueño (+0xC8) del proyectil en curso salvo con su bit 2 de +0x130: con un canal válido, lo guarda en
 * +0x828 y y << 8 en +0x82C */
void fn_801061D4(s32 x, s32 y) {
    u8* c = PTR(PJ_CUR, 0xC8);
    s32 ch;

    if (W32(c, 0x130) & 2) return;
    ch = sound_effect_randomize(c, x, 0);
    if (ch < 0) return;
    S32(c, 0x828) = ch;
    W32(c, 0x82C) = (u32)y << 8;
}

/* cola de sonido: los 0xBxx van al banco 0x300 desplazados por (dueño+0x844 - 0xB) << 8; el resto al 0x30A. El asm lee el
 * dueño (+0xC8) antes de mirar x, sin desreferenciarlo en el segundo caso */
void fn_80106240(u32 x) {
    u32 c = W32(PJ_CUR, 0xC8);

    if ((x & 0xF00) == 0xB00)
        sound_queue_add(0x300, (s32)(x + ((W32(DP(u8, c), 0x844) - 0xB) << 8)), 0x7F00, 0, 0);
    else
        sound_queue_add(0x30A, (s32)x, 0x7F00, 0, 0);
}

s32 fn_801062B0(void* wv) {
    u8* w = (u8*)wv;
    s32 k = S32(w, 0x12C);

    if (k >= S32(w, 0x128)) return 1;
    S32(w, 0x12C) = (s32)((u32)k + 1);
    switch (B8(w, 0x11C)) {
    case 0: {
        s32 n = S32(w, 0x128);
        f32 a = (f32)(s32)((u32)n - (u32)S32(w, 0x12C));

        fn_8010646C(PPC_FDIVS(a, (f32)n));
        break;
    }
    case 1: {
        f32 a = F32(w, 0x120);
        f32 d = PPC_FSUBS(F32(w, 0x124), a);
        f32 t = PPC_FMULS((f32)S32(w, 0x12C), d);

        fn_801064EC(PPC_FADDS(a, PPC_FDIVS(t, (f32)S32(w, 0x128))));
        break;
    }
    default:
        break;
    }
    return 0;
}

/* +0x1E0 = (u8)a, +0x1E4 = x, +0x1E8 = y, +0x1EC = b y +0x1F0 = 0 del proyectil en curso */
void fn_801063B0(s32 a, f32 x, f32 y, s32 b) {
    u8* p = PJ_CUR;

    B8(p, 0x1E0) = (u8)a;
    F32(p, 0x1E4) = x;
    F32(p, 0x1E8) = y;
    S32(p, 0x1EC) = b;
    W32(p, 0x1F0) = 0;
}

/* alfa (+0xC del bloque) de cada nodo del modelo +0xD8 = v · el del modelo +0xDC (y el bit 0x4000 en +0xD8) */
void fn_8010646C(f32 v) {
    u8* m1 = PTR(PJ_CUR, 0xD8);
    u8* m2 = PTR(PJ_CUR, 0xDC);
    u32 off = 0, s, d;
    s32 i;

    W32(m1, 0) |= 0x4000;
    for (i = 0; i < S32(m2, 0x38); i++, off += 0xB4) {
        s = PJ_CHAIN(m2, off);
        d = PJ_CHAIN(m1, off);
        for (; s != 0; s = W32(DP(u8, s), 4), d = W32(DP(u8, d), 4))
            F32(PJ_LEAF(d), 0xC) = PPC_FMULS(v, F32(PJ_LEAF(s), 0xC));
    }
}

/* color (bytes +4-+7 del bloque) de cada nodo del modelo +0xD8 = fctiwz(v · el del modelo +0xDC), byte a byte releyendo
 * las dos cadenas como el asm (y el bit 0x4000 en +0xD8) */
void fn_801064EC(f32 v) {
    u8* m1 = PTR(PJ_CUR, 0xD8);
    u8* m2 = PTR(PJ_CUR, 0xDC);
    u32 off = 0, s, d, j;
    s32 i;

    W32(m1, 0) |= 0x4000;
    for (i = 0; i < S32(m2, 0x38); i++, off += 0xB4) {
        s = PJ_CHAIN(m2, off);
        d = PJ_CHAIN(m1, off);
        for (; s != 0; s = W32(DP(u8, s), 4), d = W32(DP(u8, d), 4)) {
            for (j = 4; j < 8; j++) {
                u8 b = B8(PJ_LEAF(s), j);

                B8(PJ_LEAF(d), j) = (u8)PPC_FCTIWZ(PPC_FMULS(v, (f32)b));
            }
        }
    }
}

/* flags +4 del nodo +8 de cada eslabón del modelo +0xD8 (|= set, luego &= ~clr), recorriendo con la cadena del +0xDC */
void fn_80106640(u32 set, u32 clr) {
    u8* m2 = PTR(PJ_CUR, 0xDC);
    u32 m1 = W32(PJ_CUR, 0xD8); /* el asm no lo desreferencia hasta el primer hueco */
    u32 off = 0, s, d;
    s32 i;

    for (i = 0; i < S32(m2, 0x38); i++, off += 0xB4) {
        s = PJ_CHAIN(m2, off);
        d = PJ_CHAIN(DP(u8, m1), off);
        for (; s != 0; s = W32(DP(u8, s), 4), d = W32(DP(u8, d), 4)) {
            W32(PTR(DP(u8, d), 8), 4) |= set;
            W32(PTR(DP(u8, d), 8), 4) &= ~clr;
        }
    }
}

/* JObj (+0xA8) del hueco i del modelo +0xD8: activar set y quitar clr en todo su árbol y recompilar el TEV del MObj (+8) de
 * cada DObj de su lista (siguiente +4) */
void fn_801066BC(s32 i, u32 set, u32 clr) {
    u32 off = (u32)i * 0xB4;
    u8* m = PTR(PJ_CUR, 0xD8);
    u32 d;

    HSD_JObjSetFlagsAll(DP(struct HSD_JObj, DP(gu32, W32(m, 0x3C) + off + 0xA8)->v), set);
    HSD_JObjClearFlagsAll(DP(struct HSD_JObj, DP(gu32, W32(m, 0x3C) + off + 0xA8)->v), clr);
    for (d = GADDR(HSD_JObjGetDObj(DP(struct HSD_JObj, DP(gu32, W32(m, 0x3C) + off + 0xA8)->v))); d != 0;
         d = W32(DP(u8, d), 4))
        HSD_MObjCompileTev(DP(struct HSD_MObj, W32(DP(u8, d), 8)));
}

void fn_80106758(void) { fn_80065C18(PTR(PJ_CUR, 0xD8)); }

void fn_80106780(void) { fn_80063EE4(PTR(PJ_CUR, 0xD8), lbl_8027A2B8.v); }

/* (s16) +0x144 del proyectil en curso (lha) */
s16 fn_801067B8(void) { return S16(PJ_CUR, 0x144); }

/* escala uniforme x (frsp) en el hueco 0 del modelo +0xD8 del proyectil en curso: +0x14/+0x18/+0x1C = x, +0x20 = 0.0 y
 * el bit 0x80 de sus flags (el asm relee los huecos antes de ponerlo) */
void fn_801067C4(f32 x) {
    u8* m = PTR(PJ_CUR, 0xD8);
    f32 s = PPC_FRSP(x);

    F32(PTR(m, 0x3C), 0x14) = s;
    F32(PTR(m, 0x3C), 0x18) = s;
    F32(PTR(m, 0x3C), 0x1C) = s;
    F32(PTR(m, 0x3C), 0x20) = lbl_8027A2B8.v;
    W32(PTR(m, 0x3C), 0) |= 0x80;
}

/* +0xE8 = 16·x (−16·x en espejo) y +0xEC = 16·y, en enteros (slwi) */
void* fn_80106834(void* pv, s32 x, s32 y) {
    u8* p = (u8*)pv;

    if (p == NULL) return NULL;
    if (PJ_MIRROR(p))
        W32(p, 0xE8) = (0u - (u32)x) << 4;
    else
        W32(p, 0xE8) = (u32)x << 4;
    W32(p, 0xEC) = (u32)y << 4;
    return pv;
}

/* entrada i (0x40 B) de la tabla +0x3C del objeto +0x58: el bit 0x20000 copiado del de +0x9C del proyectil y
 * +0x2C = 0.1·v (en doble y frsp) */
void* fn_8010687C(void* pv, s32 i, f32 v) {
    u8* p = (u8*)pv;
    u8* e;

    if (p == NULL) return NULL;
    e = DP(u8, W32(PTR(p, 0x58), 0x3C) + ((u32)i << 6));
    if (W32(p, 0x9C) & 0x20000)
        W32(e, 0) |= 0x20000;
    else
        W32(e, 0) &= ~0x20000u;
    F32(e, 0x2C) = PPC_FRSP(lbl_8027A2C0.v * (f64)v);
    return pv;
}

/* flags +0x00 (|= set, luego &= ~clr, releyendo) */
void* fn_801068D8(void* pv, u32 set, u32 clr) {
    if (pv == NULL) return NULL;
    W32(pv, 0) |= set;
    W32(pv, 0) &= ~clr;
    return pv;
}

/* flags +0x9C (ídem) */
void* fn_80106904(void* pv, u32 set, u32 clr) {
    if (pv == NULL) return NULL;
    W32(pv, 0x9C) |= set;
    W32(pv, 0x9C) &= ~clr;
    return pv;
}

/* +0x138 = 0.1·v (en doble y frsp), sin comprobar p */
void* fn_80106930(void* pv, f32 v) {
    F32(pv, 0x138) = PPC_FRSP(lbl_8027A2C0.v * (f64)v);
    return pv;
}

/* +0x134 = 0.1·v, sin comprobar p */
void* fn_80106944(void* pv, f32 v) {
    F32(pv, 0x134) = PPC_FRSP(lbl_8027A2C0.v * (f64)v);
    return pv;
}

/* +0x130 = 0.1·v (con el signo cambiado en espejo) */
void* fn_80106958(void* pv, f32 v) {
    u8* p = (u8*)pv;

    if (p == NULL) return NULL;
    if (PJ_MIRROR(p))
        F32(p, 0x130) = PPC_FRSP(-(lbl_8027A2C0.v * (f64)v));
    else
        F32(p, 0x130) = PPC_FRSP(lbl_8027A2C0.v * (f64)v);
    return pv;
}

/* +0x144 y +0x70 = (s16)v */
void* fn_80106A14(void* pv, s32 v) {
    if (pv == NULL) return NULL;
    S16(pv, 0x144) = (s16)v;
    S16(pv, 0x70) = (s16)v;
    return pv;
}

/* escala uniforme v del hueco 0 del modelo +0xD8 (como fn_801067C4) y +0xF8 = el mayor de los tres componentes (el
 * máximo en línea del asm: fcmpo + ble se queda con el segundo si no es mayor, también con NaN) */
void* fn_80106A30(void* pv, f32 v) {
    u8* p = (u8*)pv;
    u8* m;
    f32 s, t;

    if (p == NULL) return NULL;
    m = PTR(p, 0xD8);
    s = PPC_FRSP(v);
    F32(PTR(m, 0x3C), 0x14) = s;
    F32(PTR(m, 0x3C), 0x18) = s;
    F32(PTR(m, 0x3C), 0x1C) = s;
    F32(PTR(m, 0x3C), 0x20) = lbl_8027A2B8.v;
    W32(PTR(m, 0x3C), 0) |= 0x80;
    F32(p, 0xF8) = s;
    t = F32(p, 0xF8);
    F32(p, 0xF8) = s > t ? s : t;
    t = F32(p, 0xF8);
    F32(p, 0xF8) = v > t ? v : t;
    return pv;
}

/* +0x20/+0x28 = fctiwz((x, y) · factor): con k = 1, 1 + 0.25/0.5 por los bits 1/2 de dueño+0x154, + 0.2 con el personaje
 * 0x22 y el bit 2 de +0x854, y + 0.125/0.25 según el +0x94 del objeto +0x34 con el bit 0x40000000 de GameCfg+8; con
 * k = 2, ·1.5 con el bit 0x10 de +0x154; después, ·0.5 con el bit 0x40000000 de +0x154 y otra vez ·0.5 con el personaje 8
 * y los bits 0x01000000 y 0x80000000 de su +0 */
void* fn_80106AC4(void* pv, s32 x, s32 y, s32 k) {
    u8* p = (u8*)pv;
    u8* c;
    f32 fx, fy;

    if (p == NULL) return NULL;
    fx = (f32)x;
    fy = (f32)y;
    if (k == 1) {
        f32 s = lbl_8027A2C8.v;
        u32 fl;

        c = PTR(p, 0xC8);
        fl = W32(c, 0x154);
        if (fl & 1) s = PPC_FADDS(s, lbl_8027A2CC.v);
        if (fl & 2) s = PPC_FADDS(s, lbl_8027A2D0.v);
        if (S32(c, 0x1C) == 0x22 && (W32(c, 0x854) & 2)) s = PPC_FADDS(s, lbl_8027A2D4.v);
        if ((lbl_802261D8.flags8 & 0x40000000) && W32(c, 0x34) != 0) {
            s32 t = S32(PTR(c, 0x34), 0x94);

            if (t == 1)
                s = PPC_FADDS(s, lbl_8027A2D8.v);
            else if (t == 2)
                s = PPC_FADDS(s, lbl_8027A2CC.v);
        }
        fx = PPC_FMULS(fx, s);
        fy = PPC_FMULS(fy, s);
    } else if (k == 2) {
        if (W32(PTR(p, 0xC8), 0x154) & 0x10) {
            fx = PPC_FMULS(fx, lbl_8027A2DC.v);
            fy = PPC_FMULS(fy, lbl_8027A2DC.v);
        }
    }
    c = PTR(p, 0xC8);
    if (W32(c, 0x154) & 0x40000000) {
        fx = PPC_FMULS(fx, lbl_8027A2D0.v);
        fy = PPC_FMULS(fy, lbl_8027A2D0.v);
    }
    if (S32(c, 0x1C) == 8 && (W32(c, 0) & 0x01000000) && (W32(c, 0) & 0x80000000u)) {
        fx = PPC_FMULS(fx, lbl_8027A2D0.v);
        fy = PPC_FMULS(fy, lbl_8027A2D0.v);
    }
    S32(p, 0x20) = PPC_FCTIWZ(fx);
    S32(p, 0x28) = PPC_FCTIWZ(fy);
    return pv;
}

/* +0xE2 = x, +0xE4 = y (sth) */
void* fn_80106D68(void* pv, s16 x, s16 y) {
    if (pv == NULL) return NULL;
    S16(pv, 0xE2) = x;
    S16(pv, 0xE4) = y;
    return pv;
}

/* tablas del proyectil indexadas por i (aritmética u32, como slwi + add): +0x18C + 4i = v (float), +0x198 + 4i y
 * +0x180 + 4i = v (palabra) */
void* fn_80106DA4(void* pv, s32 i, f32 v) {
    if (pv == NULL) return NULL;
    DP(gf32, GADDR(pv) + ((u32)i << 2) + 0x18C)->v = v;
    return pv;
}

void* fn_80106DC4(void* pv, s32 i, u32 v) {
    if (pv == NULL) return NULL;
    DP(gu32, GADDR(pv) + ((u32)i << 2) + 0x198)->v = v;
    return pv;
}

void* fn_80106DE4(void* pv, s32 i, u32 v) {
    if (pv == NULL) return NULL;
    DP(gu32, GADDR(pv) + ((u32)i << 2) + 0x180)->v = v;
    return pv;
}
#pragma GCC diagnostic pop
#undef PJ_CUR
#undef PJ_MIRROR
#undef PJ_CHAIN
#undef PJ_LEAF

#endif
