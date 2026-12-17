/* RKO (12/10/26 14:28) — T5.61: game/code_80115dbc.c (0x80115DBC-0x8011DE50, G4NJDA; primer tramo del hueco entre code_80114b74.c y code_80148418.c, hasta las entradas de carga y liberación del personaje 0x17; sin parches de SCON4; decomp propio desde el asm de GNT4): efectos por personaje (entradas de lbl_802135C8/lbl_80213670 de los personajes 0x12, 2, 0xC, 9, 5, 0x1C y 0x17) y manejadores de eventos de escena de lbl_80212868 (0x2A/00). En el DOL, su asm original; en el port, C de lo que se alcanza. */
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
void PSMTXTrans();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskReciveMsg();
void TskSendMsgTOT();
void cos();
void dJointSetCharacterNoMotionDirection();
void fn_80015004();
void fn_8001E990();
void fn_800421C4();
void fn_80042254();
void fn_8004F234();
void fn_80062090();
void fn_800710B0();
void fn_8007A788();
void fn_8007A7F4();
void fn_8007A81C();
void fn_800878EC();
void fn_80087A28();
void fn_80087A3C();
void fn_800E36AC();
void fn_800E3888();
void fn_800E3DC8();
void fn_800E592C();
void fn_800EEC18();
void fn_800EED0C();
void fn_801033B4();
void fn_80103484();
void fn_801130D0();
void fn_80114B0C();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
void fog_disable();
extern u8 jumptable_80213718[];
extern u8 jumptable_8021374C[];
extern u8 jumptable_80213780[];
extern u8 lbl_80203404[];
extern u8 lbl_80203424[];
extern u8 lbl_802035A0[];
extern u8 lbl_80203648[];
extern u8 lbl_80203668[];
extern u8 lbl_80203678[];
extern u8 lbl_80204C20[];
extern u8 lbl_80204CC8[];
extern u8 lbl_80204CE8[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_80243A20[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802773EC[4];
extern u8 lbl_802773F0[8];
extern const gf32 lbl_8027A5C4;
extern const gf32 lbl_8027A5C8;
extern const gf32 lbl_8027A5CC;
extern const gf32 lbl_8027A5D0;
extern const gf32 lbl_8027A5D4;
extern const gf64 lbl_8027A5D8;
extern const gf64 lbl_8027A5E0;
extern const gf32 lbl_8027A5E8;
extern const gf32 lbl_8027A5EC;
extern const gf32 lbl_8027A5F0;
extern const gf32 lbl_8027A5F4;
extern const gf64 lbl_8027A5F8;
extern const gf32 lbl_8027A600;
extern const gf32 lbl_8027A604;
extern const gf32 lbl_8027A608;
extern const gf32 lbl_8027A60C;
extern const gf32 lbl_8027A610;
extern const gf32 lbl_8027A614;
extern const gf32 lbl_8027A618;
extern const gf64 lbl_8027A620;
extern const gf32 lbl_8027A628;
extern const gf32 lbl_8027A62C;
extern const gf64 lbl_8027A630;
extern const gf32 lbl_8027A638;
extern const gf32 lbl_8027A63C;
extern const gf64 lbl_8027A640;
extern const gf32 lbl_8027A648;
extern const gf32 lbl_8027A64C;
extern const gf64 lbl_8027A650;
extern const gf64 lbl_8027A658;
extern const gf32 lbl_8027A660;
extern const gf64 lbl_8027A668;
extern const gf32 lbl_8027A670;
extern const gf32 lbl_8027A674;
extern const gf32 lbl_8027A678;
extern const gf32 lbl_8027A67C;
extern const gf32 lbl_8027A680;
extern const gf32 lbl_8027A684;
extern const gf64 lbl_8027A688;
extern const gf64 lbl_8027A690;
extern const gf64 lbl_8027A698;
extern const gf64 lbl_8027A6A0;
extern const gf32 lbl_8027A6A8;
extern const gf32 lbl_8027A6AC;
extern const gf64 lbl_8027A6B0;
extern const gf32 lbl_8027A6B8;
extern const gf32 lbl_8027A6BC;
extern const gf64 lbl_8027A6C0;
extern const gf32 lbl_8027A6C8;
void memset();
void sin();
void sound_queue_add();
void fn_80115DBC();
void fn_80115DFC();
void fn_801161F0();
void fn_80116418();
void fn_80116540();
void fn_80116688();
void fn_8011674C();
void fn_80116A2C();
void fn_8011729C();
void call_PSMTXMultVec();
void fn_80119C0C();
void fn_8011A7B8();
void fn_8011A85C();
void fn_8011AAB8();
void fn_8011AE6C();
void fn_8011AEF0();
void fn_8011AF54();
void fn_8011AFAC();
void fn_8011B020();
void fn_8011B094();
void fn_8011B300();
void fn_8011B47C();
void fn_8011B624();
void fn_8011B63C();
void fn_8011B654();
void fn_8011B690();
void fn_8011B6A8();
void fn_8011B6DC();
void fn_8011B820();
void fn_8011B8A4();
void fn_8011B928();
void fn_8011B92C();
void fn_8011B930();
void fn_8011BA60();
void fn_8011BAB0();
void fn_8011BB64();
void fn_8011BD60();
void fn_8011BD64();
void fn_8011BD68();
void fn_8011BDDC();
void fn_8011BE70();
void fn_8011BF18();
void fn_8011BF70();
void fn_8011BF74();
void fn_8011BF78();
void fn_8011BF7C();
void fn_8011BF80();
void fn_8011BFC0();
void fn_8011C348();
void fn_8011C548();
void fn_8011C65C();
void fn_8011C7A4();
void fn_8011C874();
void fn_8011CB48();
void fn_8011CCC0();
void fn_8011CECC();
void fn_8011D178();
void fn_8011D1C8();
void fn_8011D2FC();
void fn_8011D484();
void fn_8011D66C();
void fn_8011D8B8();
void fn_8011D8BC();
void fn_8011D8C0();
void fn_8011DAA0();
void fn_8011DC80();
void fn_8011DDB8();
void fn_8011DE08();
void fn_8011DE2C();

asm void fn_80115DBC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x24(r31)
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

asm void fn_80115DFC() {
    nofralloc
    stwu r1, -0x1f0(r1)
    mflr r0
    stw r0, 0x1f4(r1)
    stfd f31, 0x1e0(r1)
    psq_st f31, 0x1e8(r1), 0, 0
    stfd f30, 0x1d0(r1)
    psq_st f30, 0x1d8(r1), 0, 0
    stfd f29, 0x1c0(r1)
    psq_st f29, 0x1c8(r1), 0, 0
    stfd f28, 0x1b0(r1)
    psq_st f28, 0x1b8(r1), 0, 0
    stfd f27, 0x1a0(r1)
    psq_st f27, 0x1a8(r1), 0, 0
    stfd f26, 0x190(r1)
    psq_st f26, 0x198(r1), 0, 0
    stfd f25, 0x180(r1)
    psq_st f25, 0x188(r1), 0, 0
    stfd f24, 0x170(r1)
    psq_st f24, 0x178(r1), 0, 0
    stfd f23, 0x160(r1)
    psq_st f23, 0x168(r1), 0, 0
    stfd f22, 0x150(r1)
    psq_st f22, 0x158(r1), 0, 0
    stfd f21, 0x140(r1)
    psq_st f21, 0x148(r1), 0, 0
    stfd f20, 0x130(r1)
    psq_st f20, 0x138(r1), 0, 0
    stmw r25, 0x114(r1)
    mr r25, r3
    mr r31, r4
    addi r3, r1, 0x44
    bl PSMTXIdentity
    lwz r5, 0x28(r25)
    addi r3, r1, 0x8
    lwz r4, 0x24(r25)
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
    bl fn_80042254
    mr r30, r3
    addi r3, r1, 0x8
    bl fn_800421C4
    neg r3, r3
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, 0x2
    li r4, 0x78
    srawi r5, r0, 2
    addi r3, r1, 0x14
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
    lis r3, 0x1
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, -0x8000
    li r4, 0x79
    subf r5, r30, r0
    addi r3, r1, 0x14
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
    lwz r26, 0x30(r31)
    addi r30, r1, 0xb0
    lfs f31, lbl_8027A5D4(r2)
    addi r29, r1, 0xbc
    addi r28, r1, 0xc8
    lis r31, 0xcc01
    b lbl_80116170
lbl_80115F6C:
    lfs f1, 0x98(r27)
    addi r4, r1, 0xa4
    mr r5, r4
    addi r3, r1, 0x44
    fneg f0, f1
    stfs f1, 0xa8(r1)
    stfs f31, 0xac(r1)
    stfs f0, 0xa4(r1)
    stfs f1, 0x0(r30)
    stfs f1, 0xb4(r1)
    stfs f31, 0xb8(r1)
    stfs f1, 0x0(r29)
    stfs f0, 0xc0(r1)
    stfs f31, 0xc4(r1)
    stfs f0, 0x0(r28)
    stfs f0, 0xcc(r1)
    stfs f31, 0xd0(r1)
    bl PSMTXMultVec
    mr r4, r30
    mr r5, r30
    addi r3, r1, 0x44
    bl PSMTXMultVec
    mr r4, r29
    mr r5, r29
    addi r3, r1, 0x44
    bl PSMTXMultVec
    mr r4, r28
    mr r5, r28
    addi r3, r1, 0x44
    bl PSMTXMultVec
    lwz r25, 0x20(r27)
    b lbl_80116160
lbl_80115FEC:
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    lfs f8, 0x98(r27)
    li r5, 0x0
    lfs f1, 0xa4(r1)
    li r4, 0x1
    lfs f0, 0xa8(r1)
    li r3, 0x2
    fmuls f7, f1, f8
    lfs f10, 0x28(r27)
    fmuls f6, f0, f8
    lfs f1, 0xac(r1)
    lfs f9, 0x2c(r27)
    li r0, 0x3
    fadds f24, f10, f7
    lfs f0, 0x0(r30)
    fmuls f5, f1, f8
    lfs f3, 0xb4(r1)
    lfs f2, 0xb8(r1)
    fadds f25, f9, f6
    lfs f1, 0x0(r29)
    fmuls f4, f0, f8
    lfs f0, 0xc0(r1)
    fmuls f3, f3, f8
    lfs f20, 0xc4(r1)
    fmuls f1, f1, f8
    lfs f13, 0x0(r28)
    lfs f12, 0xcc(r1)
    fadds f28, f10, f4
    lfs f11, 0xd0(r1)
    fmuls f2, f2, f8
    lfs f26, 0x30(r27)
    fadds f29, f9, f3
    fmuls f0, f0, f8
    stfs f24, -0x8000(r31)
    fadds f27, f26, f5
    fadds f30, f26, f2
    stfs f25, -0x8000(r31)
    fmuls f20, f20, f8
    fmuls f21, f13, f8
    stfs f27, -0x8000(r31)
    fmuls f22, f12, f8
    fmuls f23, f11, f8
    stb r5, -0x8000(r31)
    fadds f13, f10, f1
    fadds f12, f9, f0
    stb r5, -0x8000(r31)
    fadds f11, f26, f20
    fadds f10, f10, f21
    stfs f28, -0x8000(r31)
    fadds f9, f9, f22
    fadds f8, f26, f23
    stfs f29, -0x8000(r31)
    stfs f30, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r4, -0x8000(r31)
    stfs f13, -0x8000(r31)
    stfs f12, -0x8000(r31)
    stfs f11, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f10, -0x8000(r31)
    stfs f9, -0x8000(r31)
    stfs f8, -0x8000(r31)
    stb r0, -0x8000(r31)
    stb r0, -0x8000(r31)
    stfs f7, 0x74(r1)
    lwz r25, 0x8(r25)
    stfs f6, 0x78(r1)
    stfs f5, 0x7c(r1)
    stfs f4, 0x80(r1)
    stfs f3, 0x84(r1)
    stfs f2, 0x88(r1)
    stfs f1, 0x8c(r1)
    stfs f0, 0x90(r1)
    stfs f20, 0x94(r1)
    stfs f21, 0x98(r1)
    stfs f22, 0x9c(r1)
    stfs f23, 0xa0(r1)
    stfs f24, 0xd4(r1)
    stfs f25, 0xd8(r1)
    stfs f27, 0xdc(r1)
    stfs f28, 0xe0(r1)
    stfs f29, 0xe4(r1)
    stfs f30, 0xe8(r1)
    stfs f13, 0xec(r1)
    stfs f12, 0xf0(r1)
    stfs f11, 0xf4(r1)
    stfs f10, 0xf8(r1)
    stfs f9, 0xfc(r1)
    stfs f8, 0x100(r1)
lbl_80116160:
    lwz r27, 0x0(r25)
    cmplwi r27, 0x1
    bne lbl_80115FEC
    lwz r26, 0x8(r26)
lbl_80116170:
    lwz r27, 0x0(r26)
    cmplwi r27, 0x1
    bne lbl_80115F6C
    psq_l f31, 0x1e8(r1), 0, 0
    lfd f31, 0x1e0(r1)
    psq_l f30, 0x1d8(r1), 0, 0
    lfd f30, 0x1d0(r1)
    psq_l f29, 0x1c8(r1), 0, 0
    lfd f29, 0x1c0(r1)
    psq_l f28, 0x1b8(r1), 0, 0
    lfd f28, 0x1b0(r1)
    psq_l f27, 0x1a8(r1), 0, 0
    lfd f27, 0x1a0(r1)
    psq_l f26, 0x198(r1), 0, 0
    lfd f26, 0x190(r1)
    psq_l f25, 0x188(r1), 0, 0
    lfd f25, 0x180(r1)
    psq_l f24, 0x178(r1), 0, 0
    lfd f24, 0x170(r1)
    psq_l f23, 0x168(r1), 0, 0
    lfd f23, 0x160(r1)
    psq_l f22, 0x158(r1), 0, 0
    lfd f22, 0x150(r1)
    psq_l f21, 0x148(r1), 0, 0
    lfd f21, 0x140(r1)
    psq_l f20, 0x138(r1), 0, 0
    lfd f20, 0x130(r1)
    lmw r25, 0x114(r1)
    lwz r0, 0x1f4(r1)
    mtlr r0
    addi r1, r1, 0x1f0
    blr
}

asm void fn_801161F0() {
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
    lwz r0, lbl_8027A5CC(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A5D0(r2)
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
    lwz r5, 0xc(r31)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lis r4, lbl_80203678@ha
    lwz r6, 0x1c(r5)
    addi r4, r4, lbl_80203678@l
    lwz r0, 0x90(r3)
    li r5, 0x0
    mulli r7, r6, 0x84
    lwz r3, 0x10(r31)
    slwi r0, r0, 2
    lwz r3, 0x4(r3)
    li r6, 0x0
    add r4, r4, r7
    lwzx r4, r4, r0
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

asm void fn_80116418() {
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
    bne lbl_80116528
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_80116528
    cmpwi r0, 0xf8
    blt lbl_8011645C
    b lbl_80116528
lbl_8011645C:
    lwz r4, 0xc(r31)
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bgt lbl_80116528
    mr r4, r31
    bl fn_801161F0
    lis r4, lbl_80203668@ha
    li r3, 0xb
    addi r4, r4, lbl_80203668@l
    li r5, 0x4
    bl GXSetArray
    lis r4, lbl_80203648@ha
    li r3, 0xd
    addi r4, r4, lbl_80203648@l
    li r5, 0x8
    bl GXSetArray
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x2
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
    bl fn_80115DFC
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_80116528:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80116540() {
    nofralloc
    cmplwi r4, 0x0
    bne lbl_801165F4
    lwz r9, 0x48(r3)
    addi r4, r3, 0x4c
    b lbl_80116598
lbl_80116554:
    lwz r7, 0x1c(r8)
    addi r6, r8, 0xc
    lwz r5, 0x20(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r7, 0x4(r8)
    lwz r5, 0x8(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x54(r3)
    stw r6, 0x4(r5)
    stw r8, 0xc(r8)
    stw r4, 0x10(r8)
    lwz r0, 0x54(r3)
    stw r0, 0x14(r8)
    stw r6, 0x54(r3)
    lwz r9, 0x8(r9)
lbl_80116598:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_80116554
    lwz r9, 0x30(r3)
    addi r4, r3, 0x34
    b lbl_801165E4
lbl_801165B0:
    lwz r7, 0x4(r8)
    addi r6, r8, 0xc
    lwz r5, 0x8(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x3c(r3)
    stw r6, 0x4(r5)
    stw r8, 0xc(r8)
    stw r4, 0x10(r8)
    lwz r0, 0x3c(r3)
    stw r0, 0x14(r8)
    stw r6, 0x3c(r3)
    lwz r9, 0x8(r9)
lbl_801165E4:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_801165B0
    blr
lbl_801165F4:
    lwz r10, 0x20(r4)
    addi r5, r3, 0x4c
    b lbl_80116644
lbl_80116600:
    lwz r8, 0x1c(r9)
    addi r7, r9, 0xc
    lwz r6, 0x20(r9)
    stw r6, 0x8(r8)
    stw r8, 0x4(r6)
    lwz r8, 0x4(r9)
    lwz r6, 0x8(r9)
    stw r6, 0x8(r8)
    stw r8, 0x4(r6)
    lwz r6, 0x54(r3)
    stw r7, 0x4(r6)
    stw r9, 0xc(r9)
    stw r5, 0x10(r9)
    lwz r0, 0x54(r3)
    stw r0, 0x14(r9)
    stw r7, 0x54(r3)
    lwz r10, 0x8(r10)
lbl_80116644:
    lwz r9, 0x0(r10)
    cmplwi r9, 0x1
    bne lbl_80116600
    lwz r7, 0x4(r4)
    addi r6, r4, 0xc
    lwz r5, 0x8(r4)
    addi r0, r3, 0x34
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x3c(r3)
    stw r6, 0x4(r5)
    stw r4, 0xc(r4)
    stw r0, 0x10(r4)
    lwz r0, 0x3c(r3)
    stw r0, 0x14(r4)
    stw r6, 0x3c(r3)
    blr
}

asm void fn_80116688() {
    nofralloc
    cmplwi r4, 0x0
    bne lbl_801166FC
    lwz r6, 0x48(r3)
    li r0, 0x0
    lfs f0, lbl_8027A5D4(r2)
    b lbl_801166B8
lbl_801166A0:
    stw r4, 0x24(r5)
    stfs f0, 0x9c(r5)
    stfs f0, 0xa0(r5)
    stfs f0, 0xa4(r5)
    sth r0, 0x94(r5)
    lwz r6, 0x8(r6)
lbl_801166B8:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x1
    bne lbl_801166A0
    lwz r6, 0x30(r3)
    li r4, 0x0
    li r0, 0x6
    b lbl_801166EC
lbl_801166D4:
    sth r4, 0x34(r5)
    lwz r3, 0x28(r5)
    clrrwi r3, r3, 1
    stw r3, 0x28(r5)
    stw r0, 0x2c(r5)
    lwz r6, 0x8(r6)
lbl_801166EC:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x1
    bne lbl_801166D4
    blr
lbl_801166FC:
    li r3, 0x0
    li r0, 0x6
    sth r3, 0x34(r4)
    lfs f0, lbl_8027A5D4(r2)
    stw r0, 0x2c(r4)
    lwz r0, 0x28(r4)
    clrrwi r0, r0, 1
    stw r0, 0x28(r4)
    lwz r6, 0x20(r4)
    b lbl_8011673C
lbl_80116724:
    stw r4, 0x24(r5)
    stfs f0, 0x9c(r5)
    stfs f0, 0xa0(r5)
    stfs f0, 0xa4(r5)
    sth r3, 0x94(r5)
    lwz r6, 0x8(r6)
lbl_8011673C:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x1
    bne lbl_80116724
    blr
}

asm void fn_8011674C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r25, 0x14(r1)
    mr r26, r4
    mr r25, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0xb
    beq lbl_801168D0
    bge lbl_80116A10
    cmpwi r0, 0xa
    bge lbl_80116788
    b lbl_80116A10
lbl_80116788:
    lwz r27, 0x30(r25)
    lfd f31, lbl_8027A5D8(r2)
    b lbl_801168C0
lbl_80116794:
    lwz r4, 0x0(r26)
    li r3, 0x0
    li r0, 0x1
    mr r31, r26
    stw r4, 0x2c(r29)
    mr r30, r29
    li r28, 0x0
    lwz r4, 0x28(r29)
    clrrwi r4, r4, 1
    stw r4, 0x28(r29)
    lwz r4, 0x4(r26)
    sth r4, 0x36(r29)
    lwz r4, 0x8(r26)
    sth r4, 0x38(r29)
    lfs f0, 0xc(r26)
    stfs f0, 0x9c(r29)
    stw r3, 0x30(r29)
    sth r0, 0x34(r29)
lbl_801167DC:
    lwz r4, 0xc(r25)
    lwz r5, 0x10(r31)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r6, 0x14(r31)
    bl fn_80114B0C
    stw r3, 0x40(r30)
    lwz r3, 0xc(r25)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80116854
    lfd f3, lbl_8027A5D8(r2)
    addi r0, r28, 0x1
    lfs f0, 0x18(r31)
    mulli r3, r0, 0xc
    lfs f1, 0x1c(r31)
    fmul f0, f3, f0
    lfs f2, 0x20(r31)
    addi r3, r3, 0x4c
    fmul f1, f3, f1
    add r3, r29, r3
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f2, 0x8(r3)
    b lbl_80116898
lbl_80116854:
    lfd f3, lbl_8027A5D8(r2)
    addi r0, r28, 0x1
    lfs f0, 0x24(r31)
    mulli r3, r0, 0xc
    lfs f1, 0x28(r31)
    fmul f0, f3, f0
    lfs f2, 0x2c(r31)
    addi r3, r3, 0x4c
    fmul f1, f3, f1
    add r3, r29, r3
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f2, 0x8(r3)
lbl_80116898:
    lfs f0, 0x30(r31)
    addi r28, r28, 0x1
    cmpwi r28, 0x2
    addi r31, r31, 0x24
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x80(r30)
    addi r30, r30, 0x4
    blt lbl_801167DC
    lwz r27, 0x8(r27)
lbl_801168C0:
    lwz r29, 0x0(r27)
    cmplwi r29, 0x1
    bne lbl_80116794
    b lbl_80116A10
lbl_801168D0:
    lwz r28, 0x30(r25)
    lfd f31, lbl_8027A5D8(r2)
    b lbl_80116A04
lbl_801168DC:
    lwz r3, 0x0(r26)
    li r27, 0x0
    li r0, 0x1
    mr r30, r26
    stw r3, 0x2c(r29)
    mr r31, r29
    lwz r3, 0x28(r29)
    clrrwi r3, r3, 1
    stw r3, 0x28(r29)
    lwz r3, 0x4(r26)
    sth r3, 0x36(r29)
    lwz r3, 0x8(r26)
    sth r3, 0x38(r29)
    lfs f0, 0xc(r26)
    stfs f0, 0x9c(r29)
    stw r27, 0x30(r29)
    sth r0, 0x34(r29)
lbl_80116920:
    lwz r4, 0xc(r25)
    lwz r5, 0x10(r30)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r6, 0x14(r30)
    bl fn_80114B0C
    stw r3, 0x40(r31)
    lwz r3, 0xc(r25)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80116998
    lfd f3, lbl_8027A5D8(r2)
    addi r0, r27, 0x1
    lfs f0, 0x18(r30)
    mulli r3, r0, 0xc
    lfs f1, 0x1c(r30)
    fmul f0, f3, f0
    lfs f2, 0x20(r30)
    addi r3, r3, 0x4c
    fmul f1, f3, f1
    add r3, r29, r3
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f2, 0x8(r3)
    b lbl_801169DC
lbl_80116998:
    lfd f3, lbl_8027A5D8(r2)
    addi r0, r27, 0x1
    lfs f0, 0x24(r30)
    mulli r3, r0, 0xc
    lfs f1, 0x28(r30)
    fmul f0, f3, f0
    lfs f2, 0x2c(r30)
    addi r3, r3, 0x4c
    fmul f1, f3, f1
    add r3, r29, r3
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f2, 0x8(r3)
lbl_801169DC:
    lfs f0, 0x30(r30)
    addi r27, r27, 0x1
    cmpwi r27, 0x3
    addi r30, r30, 0x24
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x80(r31)
    addi r31, r31, 0x4
    blt lbl_80116920
    lwz r28, 0x8(r28)
lbl_80116A04:
    lwz r29, 0x0(r28)
    cmplwi r29, 0x1
    bne lbl_801168DC
lbl_80116A10:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r25, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80116A2C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r25, 0x14(r1)
    mr r25, r4
    mr r31, r3
    lwz r4, 0x0(r4)
    cmplwi r4, 0xc
    bgt lbl_80117280
    lis r3, jumptable_80213718@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_80213718@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x3c(r31)
    b lbl_80116BD0
lbl_80116A78:
    lwz r4, 0x10(r28)
    addi r0, r31, 0x28
    lwz r3, 0x14(r28)
    mr r30, r25
    lfd f31, lbl_8027A5D8(r2)
    mr r29, r28
    stw r3, 0x8(r4)
    li r26, 0x0
    lfd f0, lbl_8027A5E0(r2)
    stw r4, 0x4(r3)
    lwz r3, 0x30(r31)
    stw r28, 0x4(r3)
    stw r28, 0x0(r28)
    stw r0, 0x4(r28)
    lwz r0, 0x30(r31)
    stw r0, 0x8(r28)
    stw r28, 0x30(r31)
    lwz r0, 0x0(r25)
    stw r0, 0x2c(r28)
    lwz r0, 0x4(r25)
    stw r0, 0x28(r28)
    lwz r0, 0x8(r25)
    stw r0, 0x30(r28)
    lwz r0, 0xc(r25)
    sth r0, 0x34(r28)
    lwz r0, 0x10(r25)
    sth r0, 0x36(r28)
    lwz r0, 0x14(r25)
    sth r0, 0x38(r28)
    lfs f1, 0x18(r25)
    fmul f1, f31, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x98(r28)
    lfs f0, 0x1c(r25)
    stfs f0, 0x9c(r28)
lbl_80116B08:
    lwz r4, 0xc(r31)
    lwz r5, 0x20(r30)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r6, 0x24(r30)
    bl fn_80114B0C
    stw r3, 0x3c(r28)
    lwz r3, 0xc(r31)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80116B70
    lfd f3, lbl_8027A5D8(r2)
    lfs f0, 0x28(r30)
    lfs f1, 0x2c(r30)
    fmul f0, f3, f0
    lfs f2, 0x30(r30)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x4c(r29)
    stfs f1, 0x50(r29)
    stfs f2, 0x54(r29)
    b lbl_80116BA4
lbl_80116B70:
    lfd f3, lbl_8027A5D8(r2)
    lfs f0, 0x34(r30)
    lfs f1, 0x38(r30)
    fmul f0, f3, f0
    lfs f2, 0x3c(r30)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x4c(r29)
    stfs f1, 0x50(r29)
    stfs f2, 0x54(r29)
lbl_80116BA4:
    lfs f0, 0x40(r30)
    addi r26, r26, 0x1
    cmpwi r26, 0x3
    addi r30, r30, 0x24
    fmul f0, f31, f0
    addi r29, r29, 0xc
    frsp f0, f0
    stfs f0, 0x7c(r28)
    addi r28, r28, 0x4
    blt lbl_80116B08
    b lbl_80117280
lbl_80116BD0:
    lwz r28, 0x0(r3)
    cmplwi r28, 0x1
    bne lbl_80116A78
    b lbl_80117280
    lwz r3, 0x3c(r31)
    b lbl_80116D60
lbl_80116BE8:
    lwz r4, 0x10(r27)
    addi r0, r31, 0x28
    lwz r3, 0x14(r27)
    mr r29, r25
    lfd f31, lbl_8027A5D8(r2)
    mr r30, r27
    stw r3, 0x8(r4)
    mr r28, r27
    lfd f0, lbl_8027A5E0(r2)
    li r26, 0x0
    stw r4, 0x4(r3)
    lwz r3, 0x30(r31)
    stw r27, 0x4(r3)
    stw r27, 0x0(r27)
    stw r0, 0x4(r27)
    lwz r0, 0x30(r31)
    stw r0, 0x8(r27)
    stw r27, 0x30(r31)
    lwz r0, 0x0(r25)
    stw r0, 0x2c(r27)
    lwz r0, 0x4(r25)
    stw r0, 0x28(r27)
    lwz r0, 0x8(r25)
    stw r0, 0x30(r27)
    lwz r0, 0xc(r25)
    sth r0, 0x34(r27)
    lwz r0, 0x10(r25)
    sth r0, 0x36(r27)
    lwz r0, 0x14(r25)
    sth r0, 0x38(r27)
    lfs f1, 0x18(r25)
    fmul f1, f31, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x98(r27)
    lfs f0, 0x1c(r25)
    stfs f0, 0x9c(r27)
lbl_80116C7C:
    lwz r4, 0xc(r31)
    lwz r5, 0x20(r29)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r6, 0x24(r29)
    bl fn_80114B0C
    stw r3, 0x3c(r30)
    lwz r3, 0xc(r31)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80116CE4
    lfd f3, lbl_8027A5D8(r2)
    lfs f0, 0x28(r29)
    lfs f1, 0x2c(r29)
    fmul f0, f3, f0
    lfs f2, 0x30(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x4c(r28)
    stfs f1, 0x50(r28)
    stfs f2, 0x54(r28)
    b lbl_80116D18
lbl_80116CE4:
    lfd f3, lbl_8027A5D8(r2)
    lfs f0, 0x34(r29)
    lfs f1, 0x38(r29)
    fmul f0, f3, f0
    lfs f2, 0x3c(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x4c(r28)
    stfs f1, 0x50(r28)
    stfs f2, 0x54(r28)
lbl_80116D18:
    lfs f0, 0x40(r29)
    addi r26, r26, 0x1
    cmpwi r26, 0x3
    addi r29, r29, 0x24
    fmul f0, f31, f0
    addi r28, r28, 0xc
    frsp f0, f0
    stfs f0, 0x7c(r30)
    addi r30, r30, 0x4
    blt lbl_80116C7C
    addi r4, r27, 0x4c
    lwz r3, 0x3c(r27)
    mr r5, r4
    bl PSMTXMultVec
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x50(r27)
    b lbl_80117280
lbl_80116D60:
    lwz r27, 0x0(r3)
    cmplwi r27, 0x1
    bne lbl_80116BE8
    b lbl_80117280
    lwz r3, 0x3c(r31)
    b lbl_80116ED0
lbl_80116D78:
    lwz r4, 0x10(r27)
    addi r0, r31, 0x28
    lwz r3, 0x14(r27)
    mr r28, r25
    lfd f31, lbl_8027A5D8(r2)
    mr r29, r27
    stw r3, 0x8(r4)
    li r26, 0x0
    lfd f0, lbl_8027A5E0(r2)
    stw r4, 0x4(r3)
    lwz r3, 0x30(r31)
    stw r27, 0x4(r3)
    stw r27, 0x0(r27)
    stw r0, 0x4(r27)
    lwz r0, 0x30(r31)
    stw r0, 0x8(r27)
    stw r27, 0x30(r31)
    lwz r0, 0x0(r25)
    stw r0, 0x2c(r27)
    lwz r0, 0x4(r25)
    stw r0, 0x28(r27)
    lwz r0, 0x8(r25)
    stw r0, 0x30(r27)
    lwz r0, 0xc(r25)
    sth r0, 0x34(r27)
    lwz r0, 0x10(r25)
    sth r0, 0x36(r27)
    lwz r0, 0x14(r25)
    sth r0, 0x38(r27)
    lfs f1, 0x18(r25)
    fmul f1, f31, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x98(r27)
    lfs f0, 0x1c(r25)
    stfs f0, 0x9c(r27)
lbl_80116E08:
    lwz r4, 0xc(r31)
    lwz r5, 0x20(r28)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r6, 0x24(r28)
    bl fn_80114B0C
    stw r3, 0x3c(r27)
    lwz r3, 0xc(r31)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80116E70
    lfd f3, lbl_8027A5D8(r2)
    lfs f0, 0x28(r28)
    lfs f1, 0x2c(r28)
    fmul f0, f3, f0
    lfs f2, 0x30(r28)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x4c(r29)
    stfs f1, 0x50(r29)
    stfs f2, 0x54(r29)
    b lbl_80116EA4
lbl_80116E70:
    lfd f3, lbl_8027A5D8(r2)
    lfs f0, 0x34(r28)
    lfs f1, 0x38(r28)
    fmul f0, f3, f0
    lfs f2, 0x3c(r28)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x4c(r29)
    stfs f1, 0x50(r29)
    stfs f2, 0x54(r29)
lbl_80116EA4:
    lfs f0, 0x40(r28)
    addi r26, r26, 0x1
    cmpwi r26, 0x4
    addi r28, r28, 0x24
    fmul f0, f31, f0
    addi r29, r29, 0xc
    frsp f0, f0
    stfs f0, 0x7c(r27)
    addi r27, r27, 0x4
    blt lbl_80116E08
    b lbl_80117280
lbl_80116ED0:
    lwz r27, 0x0(r3)
    cmplwi r27, 0x1
    bne lbl_80116D78
    b lbl_80117280
    lwz r3, 0x3c(r31)
    b lbl_80117060
lbl_80116EE8:
    lwz r4, 0x10(r27)
    addi r0, r31, 0x28
    lwz r3, 0x14(r27)
    mr r28, r25
    lfd f31, lbl_8027A5D8(r2)
    mr r29, r27
    stw r3, 0x8(r4)
    mr r30, r27
    lfd f0, lbl_8027A5E0(r2)
    li r26, 0x0
    stw r4, 0x4(r3)
    lwz r3, 0x30(r31)
    stw r27, 0x4(r3)
    stw r27, 0x0(r27)
    stw r0, 0x4(r27)
    lwz r0, 0x30(r31)
    stw r0, 0x8(r27)
    stw r27, 0x30(r31)
    lwz r0, 0x0(r25)
    stw r0, 0x2c(r27)
    lwz r0, 0x4(r25)
    stw r0, 0x28(r27)
    lwz r0, 0x8(r25)
    stw r0, 0x30(r27)
    lwz r0, 0xc(r25)
    sth r0, 0x34(r27)
    lwz r0, 0x10(r25)
    sth r0, 0x36(r27)
    lwz r0, 0x14(r25)
    sth r0, 0x38(r27)
    lfs f1, 0x18(r25)
    fmul f1, f31, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x98(r27)
    lfs f0, 0x1c(r25)
    stfs f0, 0x9c(r27)
lbl_80116F7C:
    lwz r4, 0xc(r31)
    lwz r5, 0x20(r28)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r6, 0x24(r28)
    bl fn_80114B0C
    stw r3, 0x3c(r29)
    lwz r3, 0xc(r31)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80116FE4
    lfd f3, lbl_8027A5D8(r2)
    lfs f0, 0x28(r28)
    lfs f1, 0x2c(r28)
    fmul f0, f3, f0
    lfs f2, 0x30(r28)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x4c(r30)
    stfs f1, 0x50(r30)
    stfs f2, 0x54(r30)
    b lbl_80117018
lbl_80116FE4:
    lfd f3, lbl_8027A5D8(r2)
    lfs f0, 0x34(r28)
    lfs f1, 0x38(r28)
    fmul f0, f3, f0
    lfs f2, 0x3c(r28)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x4c(r30)
    stfs f1, 0x50(r30)
    stfs f2, 0x54(r30)
lbl_80117018:
    lfs f0, 0x40(r28)
    addi r26, r26, 0x1
    cmpwi r26, 0x4
    addi r28, r28, 0x24
    fmul f0, f31, f0
    addi r30, r30, 0xc
    frsp f0, f0
    stfs f0, 0x7c(r29)
    addi r29, r29, 0x4
    blt lbl_80116F7C
    addi r4, r27, 0x4c
    lwz r3, 0x3c(r27)
    mr r5, r4
    bl PSMTXMultVec
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x50(r27)
    b lbl_80117280
lbl_80117060:
    lwz r27, 0x0(r3)
    cmplwi r27, 0x1
    bne lbl_80116EE8
    b lbl_80117280
    cmpwi r4, 0x7
    bne lbl_80117080
    lwz r27, 0xc(r31)
    b lbl_80117094
lbl_80117080:
    lwz r3, 0xc(r31)
    lwz r27, 0x954(r3)
    cmplwi r27, 0x0
    bne lbl_80117094
    lwz r27, 0x40(r3)
lbl_80117094:
    lwz r3, 0x3c(r31)
    b lbl_801171D4
lbl_8011709C:
    stw r4, 0x2c(r26)
    lfd f2, lbl_8027A5D8(r2)
    lwz r0, 0x4(r25)
    lfd f0, lbl_8027A5E0(r2)
    stw r0, 0x28(r26)
    lwz r0, 0x28(r26)
    clrrwi r0, r0, 1
    stw r0, 0x28(r26)
    lwz r0, 0x8(r25)
    stw r0, 0x30(r26)
    lwz r0, 0xc(r25)
    sth r0, 0x34(r26)
    lfs f1, 0x10(r25)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x98(r26)
    lwz r3, 0x114(r27)
    lwz r4, 0x110(r27)
    lwz r5, 0x14(r25)
    lwz r6, 0x18(r25)
    bl fn_80114B0C
    stw r3, 0x3c(r26)
    lwz r3, 0x114(r27)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80117140
    lfd f3, lbl_8027A5D8(r2)
    lfs f0, 0x1c(r25)
    lfs f1, 0x20(r25)
    fmul f0, f3, f0
    lfs f2, 0x24(r25)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x4c(r26)
    stfs f1, 0x50(r26)
    stfs f2, 0x54(r26)
    b lbl_80117174
lbl_80117140:
    lfd f3, lbl_8027A5D8(r2)
    lfs f0, 0x28(r25)
    lfs f1, 0x2c(r25)
    fmul f0, f3, f0
    lfs f2, 0x30(r25)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x4c(r26)
    stfs f1, 0x50(r26)
    stfs f2, 0x54(r26)
lbl_80117174:
    lfd f1, lbl_8027A5D8(r2)
    addi r0, r31, 0x28
    lfs f0, 0x34(r25)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x7c(r26)
    lfs f0, 0x38(r25)
    stfs f0, 0x8c(r26)
    lfs f0, 0x3c(r25)
    stfs f0, 0x90(r26)
    lfs f0, 0x40(r25)
    stfs f0, 0x94(r26)
    lwz r4, 0x10(r26)
    lwz r3, 0x14(r26)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, 0x30(r31)
    stw r26, 0x4(r3)
    stw r26, 0x0(r26)
    stw r0, 0x4(r26)
    lwz r0, 0x30(r31)
    stw r0, 0x8(r26)
    stw r26, 0x30(r31)
    b lbl_80117280
lbl_801171D4:
    lwz r26, 0x0(r3)
    cmplwi r26, 0x1
    bne lbl_8011709C
    b lbl_80117280
    lwz r3, 0x3c(r31)
    b lbl_80117274
lbl_801171EC:
    stw r4, 0x2c(r5)
    li r3, 0x1
    lfd f2, lbl_8027A5D8(r2)
    addi r0, r31, 0x28
    lwz r4, 0x4(r25)
    lfd f0, lbl_8027A5E0(r2)
    stw r4, 0x28(r5)
    lwz r4, 0x28(r5)
    clrrwi r4, r4, 1
    stw r4, 0x28(r5)
    lwz r4, 0x8(r25)
    stw r4, 0x30(r5)
    sth r3, 0x34(r5)
    lfs f1, 0xc(r25)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x98(r5)
    lwz r3, 0x10(r25)
    sth r3, 0x36(r5)
    lwz r3, 0x14(r25)
    sth r3, 0x38(r5)
    lwz r4, 0x10(r5)
    lwz r3, 0x14(r5)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, 0x30(r31)
    stw r5, 0x4(r3)
    stw r5, 0x0(r5)
    stw r0, 0x4(r5)
    lwz r0, 0x30(r31)
    stw r0, 0x8(r5)
    stw r5, 0x30(r31)
    b lbl_80117280
lbl_80117274:
    lwz r5, 0x0(r3)
    cmplwi r5, 0x1
    bne lbl_801171EC
lbl_80117280:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r25, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8011729C() {
    nofralloc
    stwu r1, -0x210(r1)
    mflr r0
    stw r0, 0x214(r1)
    stfd f31, 0x200(r1)
    psq_st f31, 0x208(r1), 0, 0
    stfd f30, 0x1f0(r1)
    psq_st f30, 0x1f8(r1), 0, 0
    stfd f29, 0x1e0(r1)
    psq_st f29, 0x1e8(r1), 0, 0
    stfd f28, 0x1d0(r1)
    psq_st f28, 0x1d8(r1), 0, 0
    stfd f27, 0x1c0(r1)
    psq_st f27, 0x1c8(r1), 0, 0
    stfd f26, 0x1b0(r1)
    psq_st f26, 0x1b8(r1), 0, 0
    stfd f25, 0x1a0(r1)
    psq_st f25, 0x1a8(r1), 0, 0
    stmw r15, 0x15c(r1)
    lis r4, lbl_802035A0@ha
    li r0, 0x15
    addi r4, r4, lbl_802035A0@l
    mr r25, r3
    addi r5, r1, 0x94
    subi r4, r4, 0x4
    mtctr r0
lbl_80117300:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_80117300
    lwz r16, 0x30(r25)
    addi r19, r1, 0x74
    addi r20, r1, 0x80
    addi r26, r1, 0x44
    addi r27, r1, 0x50
    addi r28, r1, 0x14
    addi r30, r1, 0x20
    addi r17, r1, 0x8c
    addi r21, r1, 0x5c
    addi r22, r1, 0x2c
    li r15, 0x0
    b lbl_80119B7C
lbl_80117344:
    lwz r0, 0x2c(r18)
    mr r31, r18
    li r29, 0x0
    cmplwi r0, 0xc
    bgt lbl_80119B50
    lis r3, jumptable_8021374C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8021374C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r4, 0x3c(r18)
    addi r3, r1, 0x68
    addi r5, r18, 0x4c
    bl call_PSMTXMultVec
    lwz r4, 0x40(r18)
    mr r3, r19
    addi r5, r18, 0x58
    bl call_PSMTXMultVec
    lwz r4, 0x44(r18)
    mr r3, r20
    addi r5, r18, 0x64
    bl call_PSMTXMultVec
    lwz r3, 0x28(r18)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_801174F0
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5EC(r2)
    b lbl_801174E0
lbl_801173C4:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r23, 0x64
    lha r6, 0x96(r23)
    addi r0, r6, 0x1
    sth r0, 0x96(r23)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    lha r0, 0x96(r23)
    addi r3, r1, 0x8
    lha r5, 0x94(r23)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x140(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x144(r1)
    lfd f0, 0x140(r1)
    stw r5, 0x14c(r1)
    fsubs f1, f0, f30
    stw r18, 0x148(r1)
    lfd f0, 0x148(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f31, f29, f25
    fmuls f1, f31, f31
    bl fn_8007A7F4
    fmuls f0, f28, f31
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f25, f0
    bge lbl_801174A0
    b lbl_801174A4
lbl_801174A0:
    fmr f0, f25
lbl_801174A4:
    stfs f0, 0x98(r23)
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_801174D8
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_801174D8:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_801174E0:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_801173C4
    b lbl_80119B50
lbl_801174F0:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8011763C
    lwz r23, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5EC(r2)
    b lbl_8011762C
lbl_80117510:
    stw r31, 0x24(r24)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r24, 0x64
    lha r6, 0x96(r24)
    addi r0, r6, 0x1
    sth r0, 0x96(r24)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r24, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r24, 0x7c
    bl fn_8007A81C
    lha r0, 0x96(r24)
    addi r3, r1, 0x8
    lha r5, 0x94(r24)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f31, f29, f25
    fmuls f1, f31, f31
    bl fn_8007A7F4
    fmuls f0, f28, f31
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r24, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f31, f0
    bge lbl_801175EC
    b lbl_801175F0
lbl_801175EC:
    fmr f0, f31
lbl_801175F0:
    stfs f0, 0x98(r24)
    lha r3, 0x96(r24)
    lha r0, 0x94(r24)
    cmpw r3, r0
    ble lbl_80117624
    addi r3, r24, 0x18
    bl fn_800EEC18
    mr r3, r24
    bl fn_800EEC18
    mr r3, r24
    addi r4, r24, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80117624:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_8011762C:
    lwz r24, 0x0(r23)
    cmplwi r24, 0x1
    bne lbl_80117510
    b lbl_80119B50
lbl_8011763C:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_801177CC
    lwz r23, 0x20(r18)
    lis r18, 0x4330
    lfd f31, lbl_8027A5F8(r2)
    lfs f30, lbl_8027A5E8(r2)
    lfs f29, lbl_8027A5EC(r2)
    lfs f28, lbl_8027A5F0(r2)
    b lbl_801177BC
lbl_80117660:
    stw r31, 0x24(r24)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r24, 0x64
    lha r6, 0x96(r24)
    addi r0, r6, 0x1
    sth r0, 0x96(r24)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r24, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r24, 0x7c
    bl fn_8007A81C
    lha r0, 0x96(r24)
    addi r3, r1, 0x8
    lha r5, 0x94(r24)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f31
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f31
    fdivs f25, f1, f0
    fsubs f27, f30, f25
    fmuls f1, f27, f27
    bl fn_8007A7F4
    fmuls f0, f29, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r24, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    fcmpo cr0, f25, f28
    cror eq, lt, eq
    bne lbl_8011775C
    lfs f0, lbl_8027A5EC(r2)
    lfs f1, lbl_8027A5E8(r2)
    fmuls f0, f0, f25
    fcmpo cr0, f0, f1
    ble lbl_80117750
    b lbl_80117754
lbl_80117750:
    fmr f1, f0
lbl_80117754:
    stfs f1, 0x98(r24)
    b lbl_80117784
lbl_8011775C:
    fsubs f1, f25, f28
    lfs f2, lbl_8027A5EC(r2)
    lfs f0, lbl_8027A5E8(r2)
    lfs f3, 0x9c(r31)
    fnmsubs f0, f2, f1, f0
    fcmpo cr0, f0, f3
    bge lbl_8011777C
    b lbl_80117780
lbl_8011777C:
    fmr f3, f0
lbl_80117780:
    stfs f3, 0x98(r24)
lbl_80117784:
    lha r3, 0x96(r24)
    lha r0, 0x94(r24)
    cmpw r3, r0
    ble lbl_801177B4
    addi r3, r24, 0x18
    bl fn_800EEC18
    mr r3, r24
    bl fn_800EEC18
    mr r3, r24
    addi r4, r24, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_801177B4:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_801177BC:
    lwz r24, 0x0(r23)
    cmplwi r24, 0x1
    bne lbl_80117660
    b lbl_80119B50
lbl_801177CC:
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5EC(r2)
    b lbl_801178E8
lbl_801177E4:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r23, 0x64
    lha r6, 0x96(r23)
    addi r0, r6, 0x1
    sth r0, 0x96(r23)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    lha r5, 0x96(r23)
    addi r3, r1, 0x8
    lha r0, 0x94(r23)
    addi r4, r1, 0x38
    xoris r5, r5, 0x8000
    stw r18, 0x148(r1)
    xoris r0, r0, 0x8000
    stw r5, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r0, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f27, f29, f25
    fmuls f1, f27, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_801178E0
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_801178E0:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_801178E8:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_801177E4
    b lbl_80119B50
    addi r3, r1, 0x68
    addi r4, r18, 0x4c
    bl dJointSetCharacterNoMotionDirection
    lwz r4, 0x40(r18)
    mr r3, r19
    addi r5, r18, 0x58
    bl call_PSMTXMultVec
    lwz r4, 0x44(r18)
    mr r3, r20
    addi r5, r18, 0x64
    bl call_PSMTXMultVec
    lwz r3, 0x28(r18)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80117A74
    lwz r23, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5EC(r2)
    b lbl_80117A64
lbl_80117948:
    stw r31, 0x24(r24)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r24, 0x64
    lha r6, 0x96(r24)
    addi r0, r6, 0x1
    sth r0, 0x96(r24)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r24, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r24, 0x7c
    bl fn_8007A81C
    lha r0, 0x96(r24)
    addi r3, r1, 0x8
    lha r5, 0x94(r24)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f27, f29, f25
    fmuls f1, f27, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r24, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f25, f0
    bge lbl_80117A24
    b lbl_80117A28
lbl_80117A24:
    fmr f0, f25
lbl_80117A28:
    stfs f0, 0x98(r24)
    lha r3, 0x96(r24)
    lha r0, 0x94(r24)
    cmpw r3, r0
    ble lbl_80117A5C
    addi r3, r24, 0x18
    bl fn_800EEC18
    mr r3, r24
    bl fn_800EEC18
    mr r3, r24
    addi r4, r24, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80117A5C:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_80117A64:
    lwz r24, 0x0(r23)
    cmplwi r24, 0x1
    bne lbl_80117948
    b lbl_80119B50
lbl_80117A74:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80117BC0
    lwz r23, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5EC(r2)
    b lbl_80117BB0
lbl_80117A94:
    stw r31, 0x24(r24)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r24, 0x64
    lha r6, 0x96(r24)
    addi r0, r6, 0x1
    sth r0, 0x96(r24)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r24, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r24, 0x7c
    bl fn_8007A81C
    lha r0, 0x96(r24)
    addi r3, r1, 0x8
    lha r5, 0x94(r24)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f27, f29, f25
    fmuls f1, f27, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r24, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f27, f0
    bge lbl_80117B70
    b lbl_80117B74
lbl_80117B70:
    fmr f0, f27
lbl_80117B74:
    stfs f0, 0x98(r24)
    lha r3, 0x96(r24)
    lha r0, 0x94(r24)
    cmpw r3, r0
    ble lbl_80117BA8
    addi r3, r24, 0x18
    bl fn_800EEC18
    mr r3, r24
    bl fn_800EEC18
    mr r3, r24
    addi r4, r24, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80117BA8:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_80117BB0:
    lwz r24, 0x0(r23)
    cmplwi r24, 0x1
    bne lbl_80117A94
    b lbl_80119B50
lbl_80117BC0:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80117D50
    lwz r23, 0x20(r18)
    lis r18, 0x4330
    lfd f31, lbl_8027A5F8(r2)
    lfs f30, lbl_8027A5E8(r2)
    lfs f29, lbl_8027A5EC(r2)
    lfs f28, lbl_8027A5F0(r2)
    b lbl_80117D40
lbl_80117BE4:
    stw r31, 0x24(r24)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r24, 0x64
    lha r6, 0x96(r24)
    addi r0, r6, 0x1
    sth r0, 0x96(r24)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r24, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r24, 0x7c
    bl fn_8007A81C
    lha r0, 0x96(r24)
    addi r3, r1, 0x8
    lha r5, 0x94(r24)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f31
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f31
    fdivs f25, f1, f0
    fsubs f27, f30, f25
    fmuls f1, f27, f27
    bl fn_8007A7F4
    fmuls f0, f29, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r24, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    fcmpo cr0, f25, f28
    cror eq, lt, eq
    bne lbl_80117CE0
    lfs f0, lbl_8027A5EC(r2)
    lfs f1, lbl_8027A5E8(r2)
    fmuls f0, f0, f25
    fcmpo cr0, f0, f1
    ble lbl_80117CD4
    b lbl_80117CD8
lbl_80117CD4:
    fmr f1, f0
lbl_80117CD8:
    stfs f1, 0x98(r24)
    b lbl_80117D08
lbl_80117CE0:
    fsubs f1, f25, f28
    lfs f2, lbl_8027A5EC(r2)
    lfs f0, lbl_8027A5E8(r2)
    lfs f3, 0x9c(r31)
    fnmsubs f0, f2, f1, f0
    fcmpo cr0, f0, f3
    bge lbl_80117D00
    b lbl_80117D04
lbl_80117D00:
    fmr f3, f0
lbl_80117D04:
    stfs f3, 0x98(r24)
lbl_80117D08:
    lha r3, 0x96(r24)
    lha r0, 0x94(r24)
    cmpw r3, r0
    ble lbl_80117D38
    addi r3, r24, 0x18
    bl fn_800EEC18
    mr r3, r24
    bl fn_800EEC18
    mr r3, r24
    addi r4, r24, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80117D38:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_80117D40:
    lwz r24, 0x0(r23)
    cmplwi r24, 0x1
    bne lbl_80117BE4
    b lbl_80119B50
lbl_80117D50:
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5EC(r2)
    b lbl_80117E6C
lbl_80117D68:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r23, 0x64
    lha r6, 0x96(r23)
    addi r0, r6, 0x1
    sth r0, 0x96(r23)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    lha r5, 0x96(r23)
    addi r3, r1, 0x8
    lha r0, 0x94(r23)
    addi r4, r1, 0x38
    xoris r5, r5, 0x8000
    stw r18, 0x148(r1)
    xoris r0, r0, 0x8000
    stw r5, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r0, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f27, f29, f25
    fmuls f1, f27, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_80117E64
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80117E64:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_80117E6C:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_80117D68
    b lbl_80119B50
    lwz r3, 0x28(r18)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80117FC0
    lwz r18, 0x20(r18)
    lis r24, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5EC(r2)
    b lbl_80117FB0
lbl_80117EA0:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r23, 0x64
    lha r5, 0x96(r23)
    addi r0, r5, 0x1
    sth r0, 0x96(r23)
    bl dJointSetCharacterNoMotionDirection
    mr r3, r26
    addi r4, r23, 0x70
    bl dJointSetCharacterNoMotionDirection
    mr r3, r27
    addi r4, r23, 0x7c
    bl dJointSetCharacterNoMotionDirection
    lha r5, 0x96(r23)
    addi r3, r1, 0x8
    lha r0, 0x94(r23)
    addi r4, r1, 0x38
    xoris r5, r5, 0x8000
    stw r24, 0x148(r1)
    xoris r0, r0, 0x8000
    stw r5, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r0, 0x144(r1)
    fsubs f1, f0, f30
    stw r24, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f27, f29, f25
    fmuls f1, f27, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f25, f0
    bge lbl_80117F70
    b lbl_80117F74
lbl_80117F70:
    fmr f0, f25
lbl_80117F74:
    stfs f0, 0x98(r23)
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_80117FA8
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80117FA8:
    lwz r18, 0x8(r18)
    addi r29, r29, 0x1
lbl_80117FB0:
    lwz r23, 0x0(r18)
    cmplwi r23, 0x1
    bne lbl_80117EA0
    b lbl_80119B50
lbl_80117FC0:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80118100
    lwz r18, 0x20(r18)
    lis r24, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5EC(r2)
    b lbl_801180F0
lbl_80117FE0:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r23, 0x64
    lha r5, 0x96(r23)
    addi r0, r5, 0x1
    sth r0, 0x96(r23)
    bl dJointSetCharacterNoMotionDirection
    mr r3, r26
    addi r4, r23, 0x70
    bl dJointSetCharacterNoMotionDirection
    mr r3, r27
    addi r4, r23, 0x7c
    bl dJointSetCharacterNoMotionDirection
    lha r5, 0x96(r23)
    addi r3, r1, 0x8
    lha r0, 0x94(r23)
    addi r4, r1, 0x38
    xoris r5, r5, 0x8000
    stw r24, 0x148(r1)
    xoris r0, r0, 0x8000
    stw r5, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r0, 0x144(r1)
    fsubs f1, f0, f30
    stw r24, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f27, f29, f25
    fmuls f1, f27, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f27, f0
    bge lbl_801180B0
    b lbl_801180B4
lbl_801180B0:
    fmr f0, f27
lbl_801180B4:
    stfs f0, 0x98(r23)
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_801180E8
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_801180E8:
    lwz r18, 0x8(r18)
    addi r29, r29, 0x1
lbl_801180F0:
    lwz r23, 0x0(r18)
    cmplwi r23, 0x1
    bne lbl_80117FE0
    b lbl_80119B50
lbl_80118100:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80118284
    lwz r18, 0x20(r18)
    lis r24, 0x4330
    lfd f31, lbl_8027A5F8(r2)
    lfs f30, lbl_8027A5E8(r2)
    lfs f29, lbl_8027A5EC(r2)
    lfs f28, lbl_8027A5F0(r2)
    b lbl_80118274
lbl_80118124:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r23, 0x64
    lha r5, 0x96(r23)
    addi r0, r5, 0x1
    sth r0, 0x96(r23)
    bl dJointSetCharacterNoMotionDirection
    mr r3, r26
    addi r4, r23, 0x70
    bl dJointSetCharacterNoMotionDirection
    mr r3, r27
    addi r4, r23, 0x7c
    bl dJointSetCharacterNoMotionDirection
    lha r5, 0x96(r23)
    addi r3, r1, 0x8
    lha r0, 0x94(r23)
    addi r4, r1, 0x38
    xoris r5, r5, 0x8000
    stw r24, 0x148(r1)
    xoris r0, r0, 0x8000
    stw r5, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r0, 0x144(r1)
    fsubs f1, f0, f31
    stw r24, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f31
    fdivs f25, f1, f0
    fsubs f27, f30, f25
    fmuls f1, f27, f27
    bl fn_8007A7F4
    fmuls f0, f29, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    fcmpo cr0, f25, f28
    cror eq, lt, eq
    bne lbl_80118214
    lfs f0, lbl_8027A5EC(r2)
    lfs f1, lbl_8027A5E8(r2)
    fmuls f0, f0, f25
    fcmpo cr0, f0, f1
    ble lbl_80118208
    b lbl_8011820C
lbl_80118208:
    fmr f1, f0
lbl_8011820C:
    stfs f1, 0x98(r23)
    b lbl_8011823C
lbl_80118214:
    fsubs f1, f25, f28
    lfs f2, lbl_8027A5EC(r2)
    lfs f0, lbl_8027A5E8(r2)
    lfs f3, 0x9c(r31)
    fnmsubs f0, f2, f1, f0
    fcmpo cr0, f0, f3
    bge lbl_80118234
    b lbl_80118238
lbl_80118234:
    fmr f3, f0
lbl_80118238:
    stfs f3, 0x98(r23)
lbl_8011823C:
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_8011826C
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_8011826C:
    lwz r18, 0x8(r18)
    addi r29, r29, 0x1
lbl_80118274:
    lwz r23, 0x0(r18)
    cmplwi r23, 0x1
    bne lbl_80118124
    b lbl_80119B50
lbl_80118284:
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5EC(r2)
    b lbl_80118394
lbl_8011829C:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r23, 0x64
    lha r5, 0x96(r23)
    addi r0, r5, 0x1
    sth r0, 0x96(r23)
    bl dJointSetCharacterNoMotionDirection
    mr r3, r26
    addi r4, r23, 0x70
    bl dJointSetCharacterNoMotionDirection
    mr r3, r27
    addi r4, r23, 0x7c
    bl dJointSetCharacterNoMotionDirection
    lha r5, 0x96(r23)
    addi r3, r1, 0x8
    lha r0, 0x94(r23)
    addi r4, r1, 0x38
    xoris r5, r5, 0x8000
    stw r18, 0x148(r1)
    xoris r0, r0, 0x8000
    stw r5, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r0, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f27, f29, f25
    fmuls f1, f27, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f25
    bl fn_8007A7F4
    fmuls f1, f25, f25
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_8011838C
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_8011838C:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_80118394:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_8011829C
    b lbl_80119B50
    lwz r4, 0x3c(r18)
    addi r3, r1, 0x68
    addi r5, r18, 0x4c
    bl call_PSMTXMultVec
    lwz r4, 0x40(r18)
    mr r3, r19
    addi r5, r18, 0x58
    bl call_PSMTXMultVec
    lwz r4, 0x44(r18)
    mr r3, r20
    addi r5, r18, 0x64
    bl call_PSMTXMultVec
    lwz r4, 0x48(r18)
    mr r3, r17
    addi r5, r18, 0x70
    bl call_PSMTXMultVec
    lwz r3, 0x28(r18)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80118570
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5F4(r2)
    b lbl_80118560
lbl_80118408:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r23, 0x64
    lha r6, 0x96(r23)
    addi r0, r6, 0x1
    sth r0, 0x96(r23)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    mr r3, r21
    mr r4, r17
    addi r5, r23, 0x88
    bl fn_8007A81C
    lha r0, 0x96(r23)
    addi r3, r1, 0x8
    lha r5, 0x94(r23)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f27, f29, f25
    fmuls f31, f27, f27
    fmuls f1, f27, f31
    bl fn_8007A7F4
    fmuls f0, f28, f31
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r30
    fmuls f27, f25, f25
    mr r4, r27
    fmuls f1, f0, f27
    bl fn_8007A7F4
    fmuls f1, f25, f27
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f25, f0
    bge lbl_80118520
    b lbl_80118524
lbl_80118520:
    fmr f0, f25
lbl_80118524:
    stfs f0, 0x98(r23)
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_80118558
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80118558:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_80118560:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_80118408
    b lbl_80119B50
lbl_80118570:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_801186F8
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5F4(r2)
    b lbl_801186E8
lbl_80118590:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r23, 0x64
    lha r6, 0x96(r23)
    addi r0, r6, 0x1
    sth r0, 0x96(r23)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    mr r3, r21
    mr r4, r17
    addi r5, r23, 0x88
    bl fn_8007A81C
    lha r0, 0x96(r23)
    addi r3, r1, 0x8
    lha r5, 0x94(r23)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f27, f29, f25
    fmuls f31, f27, f27
    fmuls f1, f27, f31
    bl fn_8007A7F4
    fmuls f0, f28, f31
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r30
    fmuls f31, f25, f25
    mr r4, r27
    fmuls f1, f0, f31
    bl fn_8007A7F4
    fmuls f1, f25, f31
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f27, f0
    bge lbl_801186A8
    b lbl_801186AC
lbl_801186A8:
    fmr f0, f27
lbl_801186AC:
    stfs f0, 0x98(r23)
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_801186E0
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_801186E0:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_801186E8:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_80118590
    b lbl_80119B50
lbl_801186F8:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_801188C4
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f31, lbl_8027A5F8(r2)
    lfs f30, lbl_8027A5E8(r2)
    lfs f29, lbl_8027A5F4(r2)
    lfs f28, lbl_8027A5F0(r2)
    b lbl_801188B4
lbl_8011871C:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r23, 0x64
    lha r6, 0x96(r23)
    addi r0, r6, 0x1
    sth r0, 0x96(r23)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    mr r3, r21
    mr r4, r17
    addi r5, r23, 0x88
    bl fn_8007A81C
    lha r0, 0x96(r23)
    addi r3, r1, 0x8
    lha r5, 0x94(r23)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f31
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f31
    fdivs f25, f1, f0
    fsubs f27, f30, f25
    fmuls f26, f27, f27
    fmuls f1, f27, f26
    bl fn_8007A7F4
    fmuls f0, f29, f26
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f29, f27
    mr r3, r30
    fmuls f26, f25, f25
    mr r4, r27
    fmuls f1, f0, f26
    bl fn_8007A7F4
    fmuls f1, f25, f26
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    fcmpo cr0, f25, f28
    cror eq, lt, eq
    bne lbl_80118854
    lfs f0, lbl_8027A5EC(r2)
    lfs f1, lbl_8027A5E8(r2)
    fmuls f0, f0, f25
    fcmpo cr0, f0, f1
    ble lbl_80118848
    b lbl_8011884C
lbl_80118848:
    fmr f1, f0
lbl_8011884C:
    stfs f1, 0x98(r23)
    b lbl_8011887C
lbl_80118854:
    fsubs f1, f25, f28
    lfs f2, lbl_8027A5EC(r2)
    lfs f0, lbl_8027A5E8(r2)
    lfs f3, 0x9c(r31)
    fnmsubs f0, f2, f1, f0
    fcmpo cr0, f0, f3
    bge lbl_80118874
    b lbl_80118878
lbl_80118874:
    fmr f3, f0
lbl_80118878:
    stfs f3, 0x98(r23)
lbl_8011887C:
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_801188AC
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_801188AC:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_801188B4:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_8011871C
    b lbl_80119B50
lbl_801188C4:
    lwz r23, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5F4(r2)
    b lbl_80118A1C
lbl_801188DC:
    stw r31, 0x24(r24)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r24, 0x64
    lha r6, 0x96(r24)
    addi r0, r6, 0x1
    sth r0, 0x96(r24)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r24, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r24, 0x7c
    bl fn_8007A81C
    mr r3, r21
    mr r4, r17
    addi r5, r24, 0x88
    bl fn_8007A81C
    lha r0, 0x96(r24)
    addi r3, r1, 0x8
    lha r5, 0x94(r24)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f26, f29, f25
    fmuls f27, f26, f26
    fmuls f1, f26, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f28, f26
    mr r3, r30
    fmuls f26, f25, f25
    mr r4, r27
    fmuls f1, f0, f26
    bl fn_8007A7F4
    fmuls f1, f25, f26
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r24, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lha r3, 0x96(r24)
    lha r0, 0x94(r24)
    cmpw r3, r0
    ble lbl_80118A14
    addi r3, r24, 0x18
    bl fn_800EEC18
    mr r3, r24
    bl fn_800EEC18
    mr r3, r24
    addi r4, r24, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80118A14:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_80118A1C:
    lwz r24, 0x0(r23)
    cmplwi r24, 0x1
    bne lbl_801188DC
    b lbl_80119B50
    addi r3, r1, 0x68
    addi r4, r18, 0x4c
    bl dJointSetCharacterNoMotionDirection
    lwz r4, 0x40(r18)
    mr r3, r19
    addi r5, r18, 0x58
    bl call_PSMTXMultVec
    lwz r4, 0x44(r18)
    mr r3, r20
    addi r5, r18, 0x64
    bl call_PSMTXMultVec
    lwz r4, 0x48(r18)
    mr r3, r17
    addi r5, r18, 0x70
    bl call_PSMTXMultVec
    lwz r3, 0x28(r18)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80118BF4
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5F4(r2)
    b lbl_80118BE4
lbl_80118A8C:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r23, 0x64
    lha r6, 0x96(r23)
    addi r0, r6, 0x1
    sth r0, 0x96(r23)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    mr r3, r21
    mr r4, r17
    addi r5, r23, 0x88
    bl fn_8007A81C
    lha r0, 0x96(r23)
    addi r3, r1, 0x8
    lha r5, 0x94(r23)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f26, f29, f25
    fmuls f27, f26, f26
    fmuls f1, f26, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f28, f26
    mr r3, r30
    fmuls f26, f25, f25
    mr r4, r27
    fmuls f1, f0, f26
    bl fn_8007A7F4
    fmuls f1, f25, f26
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f25, f0
    bge lbl_80118BA4
    b lbl_80118BA8
lbl_80118BA4:
    fmr f0, f25
lbl_80118BA8:
    stfs f0, 0x98(r23)
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_80118BDC
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80118BDC:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_80118BE4:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_80118A8C
    b lbl_80119B50
lbl_80118BF4:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80118D7C
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5F4(r2)
    b lbl_80118D6C
lbl_80118C14:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r23, 0x64
    lha r6, 0x96(r23)
    addi r0, r6, 0x1
    sth r0, 0x96(r23)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    mr r3, r21
    mr r4, r17
    addi r5, r23, 0x88
    bl fn_8007A81C
    lha r0, 0x96(r23)
    addi r3, r1, 0x8
    lha r5, 0x94(r23)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f26, f29, f25
    fmuls f27, f26, f26
    fmuls f1, f26, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f28, f26
    mr r3, r30
    fmuls f27, f25, f25
    mr r4, r27
    fmuls f1, f0, f27
    bl fn_8007A7F4
    fmuls f1, f25, f27
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f26, f0
    bge lbl_80118D2C
    b lbl_80118D30
lbl_80118D2C:
    fmr f0, f26
lbl_80118D30:
    stfs f0, 0x98(r23)
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_80118D64
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80118D64:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_80118D6C:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_80118C14
    b lbl_80119B50
lbl_80118D7C:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80118F48
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f31, lbl_8027A5F8(r2)
    lfs f30, lbl_8027A5E8(r2)
    lfs f29, lbl_8027A5F4(r2)
    lfs f28, lbl_8027A5F0(r2)
    b lbl_80118F38
lbl_80118DA0:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r23, 0x64
    lha r6, 0x96(r23)
    addi r0, r6, 0x1
    sth r0, 0x96(r23)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    mr r3, r21
    mr r4, r17
    addi r5, r23, 0x88
    bl fn_8007A81C
    lha r0, 0x96(r23)
    addi r3, r1, 0x8
    lha r5, 0x94(r23)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f31
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f31
    fdivs f25, f1, f0
    fsubs f26, f30, f25
    fmuls f27, f26, f26
    fmuls f1, f26, f27
    bl fn_8007A7F4
    fmuls f0, f29, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f29, f26
    mr r3, r30
    fmuls f26, f25, f25
    mr r4, r27
    fmuls f1, f0, f26
    bl fn_8007A7F4
    fmuls f1, f25, f26
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    fcmpo cr0, f25, f28
    cror eq, lt, eq
    bne lbl_80118ED8
    lfs f0, lbl_8027A5EC(r2)
    lfs f1, lbl_8027A5E8(r2)
    fmuls f0, f0, f25
    fcmpo cr0, f0, f1
    ble lbl_80118ECC
    b lbl_80118ED0
lbl_80118ECC:
    fmr f1, f0
lbl_80118ED0:
    stfs f1, 0x98(r23)
    b lbl_80118F00
lbl_80118ED8:
    fsubs f1, f25, f28
    lfs f2, lbl_8027A5EC(r2)
    lfs f0, lbl_8027A5E8(r2)
    lfs f3, 0x9c(r31)
    fnmsubs f0, f2, f1, f0
    fcmpo cr0, f0, f3
    bge lbl_80118EF8
    b lbl_80118EFC
lbl_80118EF8:
    fmr f3, f0
lbl_80118EFC:
    stfs f3, 0x98(r23)
lbl_80118F00:
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_80118F30
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80118F30:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_80118F38:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_80118DA0
    b lbl_80119B50
lbl_80118F48:
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5F4(r2)
    b lbl_801190A0
lbl_80118F60:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r1, 0x68
    addi r5, r23, 0x64
    lha r6, 0x96(r23)
    addi r0, r6, 0x1
    sth r0, 0x96(r23)
    bl fn_8007A81C
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    mr r3, r21
    mr r4, r17
    addi r5, r23, 0x88
    bl fn_8007A81C
    lha r0, 0x96(r23)
    addi r3, r1, 0x8
    lha r5, 0x94(r23)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f26, f29, f25
    fmuls f27, f26, f26
    fmuls f1, f26, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f28, f26
    mr r3, r30
    fmuls f26, f25, f25
    mr r4, r27
    fmuls f1, f0, f26
    bl fn_8007A7F4
    fmuls f1, f25, f26
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_80119098
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80119098:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_801190A0:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_80118F60
    b lbl_80119B50
    lwz r3, 0x28(r18)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8011922C
    lwz r23, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5F4(r2)
    b lbl_8011921C
lbl_801190D4:
    stw r31, 0x24(r24)
    addi r3, r1, 0x38
    addi r4, r24, 0x64
    lha r5, 0x96(r24)
    addi r0, r5, 0x1
    sth r0, 0x96(r24)
    bl dJointSetCharacterNoMotionDirection
    mr r3, r26
    addi r4, r24, 0x70
    bl dJointSetCharacterNoMotionDirection
    mr r3, r27
    addi r4, r24, 0x7c
    bl dJointSetCharacterNoMotionDirection
    mr r3, r21
    addi r4, r24, 0x88
    bl dJointSetCharacterNoMotionDirection
    lha r0, 0x96(r24)
    addi r3, r1, 0x8
    lha r5, 0x94(r24)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f26, f29, f25
    fmuls f27, f26, f26
    fmuls f1, f26, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f28, f26
    mr r3, r30
    fmuls f26, f25, f25
    mr r4, r27
    fmuls f1, f0, f26
    bl fn_8007A7F4
    fmuls f1, f25, f26
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r24, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f25, f0
    bge lbl_801191DC
    b lbl_801191E0
lbl_801191DC:
    fmr f0, f25
lbl_801191E0:
    stfs f0, 0x98(r24)
    lha r3, 0x96(r24)
    lha r0, 0x94(r24)
    cmpw r3, r0
    ble lbl_80119214
    addi r3, r24, 0x18
    bl fn_800EEC18
    mr r3, r24
    bl fn_800EEC18
    mr r3, r24
    addi r4, r24, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80119214:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_8011921C:
    lwz r24, 0x0(r23)
    cmplwi r24, 0x1
    bne lbl_801190D4
    b lbl_80119B50
lbl_8011922C:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_801193A4
    lwz r23, 0x20(r18)
    lis r18, 0x4330
    lfd f30, lbl_8027A5F8(r2)
    lfs f29, lbl_8027A5E8(r2)
    lfs f28, lbl_8027A5F4(r2)
    b lbl_80119394
lbl_8011924C:
    stw r31, 0x24(r24)
    addi r3, r1, 0x38
    addi r4, r24, 0x64
    lha r5, 0x96(r24)
    addi r0, r5, 0x1
    sth r0, 0x96(r24)
    bl dJointSetCharacterNoMotionDirection
    mr r3, r26
    addi r4, r24, 0x70
    bl dJointSetCharacterNoMotionDirection
    mr r3, r27
    addi r4, r24, 0x7c
    bl dJointSetCharacterNoMotionDirection
    mr r3, r21
    addi r4, r24, 0x88
    bl dJointSetCharacterNoMotionDirection
    lha r0, 0x96(r24)
    addi r3, r1, 0x8
    lha r5, 0x94(r24)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f30
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f30
    fdivs f25, f1, f0
    fsubs f26, f29, f25
    fmuls f27, f26, f26
    fmuls f1, f26, f27
    bl fn_8007A7F4
    fmuls f0, f28, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f28, f26
    mr r3, r30
    fmuls f27, f25, f25
    mr r4, r27
    fmuls f1, f0, f27
    bl fn_8007A7F4
    fmuls f1, f25, f27
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r24, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f26, f0
    bge lbl_80119354
    b lbl_80119358
lbl_80119354:
    fmr f0, f26
lbl_80119358:
    stfs f0, 0x98(r24)
    lha r3, 0x96(r24)
    lha r0, 0x94(r24)
    cmpw r3, r0
    ble lbl_8011938C
    addi r3, r24, 0x18
    bl fn_800EEC18
    mr r3, r24
    bl fn_800EEC18
    mr r3, r24
    addi r4, r24, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_8011938C:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_80119394:
    lwz r24, 0x0(r23)
    cmplwi r24, 0x1
    bne lbl_8011924C
    b lbl_80119B50
lbl_801193A4:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80119560
    lwz r23, 0x20(r18)
    lis r18, 0x4330
    lfd f28, lbl_8027A5F8(r2)
    lfs f31, lbl_8027A5E8(r2)
    lfs f30, lbl_8027A5F4(r2)
    lfs f29, lbl_8027A5F0(r2)
    b lbl_80119550
lbl_801193C8:
    stw r31, 0x24(r24)
    addi r3, r1, 0x38
    addi r4, r24, 0x64
    lha r5, 0x96(r24)
    addi r0, r5, 0x1
    sth r0, 0x96(r24)
    bl dJointSetCharacterNoMotionDirection
    mr r3, r26
    addi r4, r24, 0x70
    bl dJointSetCharacterNoMotionDirection
    mr r3, r27
    addi r4, r24, 0x7c
    bl dJointSetCharacterNoMotionDirection
    mr r3, r21
    addi r4, r24, 0x88
    bl dJointSetCharacterNoMotionDirection
    lha r0, 0x96(r24)
    addi r3, r1, 0x8
    lha r5, 0x94(r24)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f28
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f28
    fdivs f25, f1, f0
    fsubs f26, f31, f25
    fmuls f27, f26, f26
    fmuls f1, f26, f27
    bl fn_8007A7F4
    fmuls f0, f30, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f25, f0
    bl fn_8007A7F4
    fmuls f0, f30, f26
    mr r3, r30
    fmuls f26, f25, f25
    mr r4, r27
    fmuls f1, f0, f26
    bl fn_8007A7F4
    fmuls f1, f25, f26
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r24, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    fcmpo cr0, f25, f29
    cror eq, lt, eq
    bne lbl_801194F0
    lfs f0, lbl_8027A5EC(r2)
    lfs f1, lbl_8027A5E8(r2)
    fmuls f0, f0, f25
    fcmpo cr0, f0, f1
    ble lbl_801194E4
    b lbl_801194E8
lbl_801194E4:
    fmr f1, f0
lbl_801194E8:
    stfs f1, 0x98(r24)
    b lbl_80119518
lbl_801194F0:
    fsubs f1, f25, f29
    lfs f2, lbl_8027A5EC(r2)
    lfs f0, lbl_8027A5E8(r2)
    lfs f3, 0x9c(r31)
    fnmsubs f0, f2, f1, f0
    fcmpo cr0, f0, f3
    bge lbl_80119510
    b lbl_80119514
lbl_80119510:
    fmr f3, f0
lbl_80119514:
    stfs f3, 0x98(r24)
lbl_80119518:
    lha r3, 0x96(r24)
    lha r0, 0x94(r24)
    cmpw r3, r0
    ble lbl_80119548
    addi r3, r24, 0x18
    bl fn_800EEC18
    mr r3, r24
    bl fn_800EEC18
    mr r3, r24
    addi r4, r24, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80119548:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_80119550:
    lwz r24, 0x0(r23)
    cmplwi r24, 0x1
    bne lbl_801193C8
    b lbl_80119B50
lbl_80119560:
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f31, lbl_8027A5F8(r2)
    lfs f30, lbl_8027A5E8(r2)
    lfs f29, lbl_8027A5F4(r2)
    b lbl_801196A8
lbl_80119578:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r23, 0x64
    lha r5, 0x96(r23)
    addi r0, r5, 0x1
    sth r0, 0x96(r23)
    bl dJointSetCharacterNoMotionDirection
    mr r3, r26
    addi r4, r23, 0x70
    bl dJointSetCharacterNoMotionDirection
    mr r3, r27
    addi r4, r23, 0x7c
    bl dJointSetCharacterNoMotionDirection
    mr r3, r21
    addi r4, r23, 0x88
    bl dJointSetCharacterNoMotionDirection
    lha r5, 0x96(r23)
    addi r3, r1, 0x8
    lha r0, 0x94(r23)
    addi r4, r1, 0x38
    xoris r5, r5, 0x8000
    stw r18, 0x148(r1)
    xoris r0, r0, 0x8000
    stw r5, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r0, 0x144(r1)
    fsubs f1, f0, f31
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f31
    fdivs f28, f1, f0
    fsubs f26, f30, f28
    fmuls f27, f26, f26
    fmuls f1, f26, f27
    bl fn_8007A7F4
    fmuls f0, f29, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f28, f0
    bl fn_8007A7F4
    fmuls f0, f29, f26
    mr r3, r30
    fmuls f26, f28, f28
    mr r4, r27
    fmuls f1, f0, f26
    bl fn_8007A7F4
    fmuls f1, f28, f26
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_801196A0
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_801196A0:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_801196A8:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_80119578
    b lbl_80119B50
    lwz r0, 0x28(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80119790
    lwz r23, 0x20(r31)
    li r24, 0x0
    b lbl_80119770
lbl_801196D0:
    stw r31, 0x24(r18)
    lha r3, 0x94(r18)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x94(r18)
    bge lbl_80119768
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x2c(r18)
    fcmpo cr0, f0, f1
    ble lbl_80119764
    lfs f1, 0xa0(r18)
    addi r3, r1, 0x98
    lfs f0, 0xa8(r18)
    fadds f0, f1, f0
    stfs f0, 0xa0(r18)
    lwz r4, 0xc(r25)
    lfs f0, 0xa0(r18)
    lwz r0, 0x1c(r4)
    slwi r0, r0, 2
    lfsx f1, r3, r0
    fcmpo cr0, f0, f1
    ble lbl_80119730
    stfs f1, 0xa0(r18)
lbl_80119730:
    addi r3, r18, 0x28
    addi r5, r18, 0x9c
    mr r4, r3
    bl fn_8007A788
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x2c(r18)
    fcmpo cr0, f0, f1
    bge lbl_80119768
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x2c(r18)
    b lbl_80119768
lbl_80119764:
    addi r24, r24, 0x1
lbl_80119768:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_80119770:
    lwz r18, 0x0(r23)
    cmplwi r18, 0x1
    bne lbl_801196D0
    cmpw r29, r24
    bne lbl_80119B50
    li r0, 0x9
    stw r0, 0x2c(r31)
    b lbl_80119B50
lbl_80119790:
    lwz r18, 0x20(r31)
    b lbl_80119830
lbl_80119798:
    stw r31, 0x24(r23)
    lha r3, 0x94(r23)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x94(r23)
    bge lbl_80119828
    lfs f1, 0xa0(r23)
    addi r3, r1, 0x98
    lfs f0, 0xa8(r23)
    fadds f0, f1, f0
    stfs f0, 0xa0(r23)
    lwz r4, 0xc(r25)
    lfs f0, 0xa0(r23)
    lwz r0, 0x1c(r4)
    slwi r0, r0, 2
    lfsx f1, r3, r0
    fcmpo cr0, f0, f1
    ble lbl_801197E4
    stfs f1, 0xa0(r23)
lbl_801197E4:
    addi r3, r23, 0x28
    addi r5, r23, 0x9c
    mr r4, r3
    bl fn_8007A788
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x2c(r23)
    fcmpo cr0, f0, f1
    bge lbl_80119828
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80119828:
    lwz r18, 0x8(r18)
    addi r29, r29, 0x1
lbl_80119830:
    lwz r23, 0x0(r18)
    cmplwi r23, 0x1
    bne lbl_80119798
    b lbl_80119B50
    li r29, 0x1
    b lbl_80119B50
    lwz r4, 0x40(r18)
    mr r3, r19
    addi r5, r18, 0x58
    bl call_PSMTXMultVec
    lwz r4, 0x44(r18)
    mr r3, r20
    addi r5, r18, 0x64
    bl call_PSMTXMultVec
    lwz r23, 0x20(r18)
    lis r18, 0x4330
    lfd f31, lbl_8027A5F8(r2)
    lfs f30, lbl_8027A5E8(r2)
    lfs f29, lbl_8027A5EC(r2)
    b lbl_80119998
lbl_80119880:
    stw r31, 0x24(r24)
    addi r3, r1, 0x38
    addi r4, r24, 0x64
    lha r5, 0x96(r24)
    addi r0, r5, 0x1
    sth r0, 0x96(r24)
    bl dJointSetCharacterNoMotionDirection
    mr r3, r26
    mr r4, r19
    addi r5, r24, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r24, 0x7c
    bl fn_8007A81C
    lha r0, 0x96(r24)
    addi r3, r1, 0x8
    lha r5, 0x94(r24)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f31
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f31
    fdivs f27, f1, f0
    fsubs f26, f30, f27
    fmuls f1, f26, f26
    bl fn_8007A7F4
    fmuls f0, f29, f26
    mr r3, r28
    mr r4, r26
    fmuls f1, f0, f27
    bl fn_8007A7F4
    fmuls f1, f27, f27
    mr r3, r30
    mr r4, r27
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r5, r30
    addi r3, r24, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f26, f0
    bge lbl_80119958
    b lbl_8011995C
lbl_80119958:
    fmr f0, f26
lbl_8011995C:
    stfs f0, 0x98(r24)
    lha r3, 0x96(r24)
    lha r0, 0x94(r24)
    cmpw r3, r0
    ble lbl_80119990
    addi r3, r24, 0x18
    bl fn_800EEC18
    mr r3, r24
    bl fn_800EEC18
    mr r3, r24
    addi r4, r24, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80119990:
    lwz r23, 0x8(r23)
    addi r29, r29, 0x1
lbl_80119998:
    lwz r24, 0x0(r23)
    cmplwi r24, 0x1
    bne lbl_80119880
    b lbl_80119B50
    lwz r4, 0x40(r18)
    mr r3, r19
    addi r5, r18, 0x58
    bl call_PSMTXMultVec
    lwz r4, 0x44(r18)
    mr r3, r20
    addi r5, r18, 0x64
    bl call_PSMTXMultVec
    lwz r4, 0x48(r18)
    mr r3, r17
    addi r5, r18, 0x70
    bl call_PSMTXMultVec
    lwz r24, 0x20(r18)
    lis r18, 0x4330
    lfd f29, lbl_8027A5F8(r2)
    lfs f30, lbl_8027A5E8(r2)
    lfs f31, lbl_8027A5F4(r2)
    b lbl_80119B44
lbl_801199F0:
    stw r31, 0x24(r23)
    addi r3, r1, 0x38
    addi r4, r23, 0x64
    lha r5, 0x96(r23)
    addi r0, r5, 0x1
    sth r0, 0x96(r23)
    bl dJointSetCharacterNoMotionDirection
    mr r3, r26
    mr r4, r19
    addi r5, r23, 0x70
    bl fn_8007A81C
    mr r3, r27
    mr r4, r20
    addi r5, r23, 0x7c
    bl fn_8007A81C
    mr r3, r21
    mr r4, r17
    addi r5, r23, 0x88
    bl fn_8007A81C
    lha r0, 0x96(r23)
    addi r3, r1, 0x8
    lha r5, 0x94(r23)
    addi r4, r1, 0x38
    xoris r0, r0, 0x8000
    stw r18, 0x148(r1)
    xoris r5, r5, 0x8000
    stw r0, 0x14c(r1)
    lfd f0, 0x148(r1)
    stw r5, 0x144(r1)
    fsubs f1, f0, f29
    stw r18, 0x140(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f29
    fdivs f28, f1, f0
    fsubs f26, f30, f28
    fmuls f27, f26, f26
    fmuls f1, f26, f27
    bl fn_8007A7F4
    fmuls f0, f31, f27
    mr r3, r28
    mr r4, r26
    fmuls f1, f28, f0
    bl fn_8007A7F4
    fmuls f0, f31, f26
    mr r3, r30
    fmuls f27, f28, f28
    mr r4, r27
    fmuls f1, f0, f27
    bl fn_8007A7F4
    fmuls f1, f28, f27
    mr r3, r22
    mr r4, r21
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r28
    mr r4, r3
    bl fn_8007A81C
    mr r3, r30
    mr r4, r30
    mr r5, r22
    bl fn_8007A81C
    mr r5, r30
    addi r3, r23, 0x28
    addi r4, r1, 0x8
    bl fn_8007A81C
    lfs f0, 0x9c(r31)
    fcmpo cr0, f26, f0
    bge lbl_80119B04
    b lbl_80119B08
lbl_80119B04:
    fmr f0, f26
lbl_80119B08:
    stfs f0, 0x98(r23)
    lha r3, 0x96(r23)
    lha r0, 0x94(r23)
    cmpw r3, r0
    ble lbl_80119B3C
    addi r3, r23, 0x18
    bl fn_800EEC18
    mr r3, r23
    bl fn_800EEC18
    mr r3, r23
    addi r4, r23, 0xc
    addi r5, r25, 0x4c
    bl fn_800EED0C
lbl_80119B3C:
    lwz r24, 0x8(r24)
    addi r29, r29, 0x1
lbl_80119B44:
    lwz r23, 0x0(r24)
    cmplwi r23, 0x1
    bne lbl_801199F0
lbl_80119B50:
    cmpwi r29, 0x0
    bne lbl_80119B74
    mr r3, r31
    bl fn_800EEC18
    mr r3, r31
    addi r4, r31, 0xc
    addi r5, r25, 0x34
    bl fn_800EED0C
    b lbl_80119B78
lbl_80119B74:
    addi r15, r15, 0x1
lbl_80119B78:
    lwz r16, 0x8(r16)
lbl_80119B7C:
    lwz r18, 0x0(r16)
    cmplwi r18, 0x1
    bne lbl_80117344
    mr r3, r15
    psq_l f31, 0x208(r1), 0, 0
    lfd f31, 0x200(r1)
    psq_l f30, 0x1f8(r1), 0, 0
    lfd f30, 0x1f0(r1)
    psq_l f29, 0x1e8(r1), 0, 0
    lfd f29, 0x1e0(r1)
    psq_l f28, 0x1d8(r1), 0, 0
    lfd f28, 0x1d0(r1)
    psq_l f27, 0x1c8(r1), 0, 0
    lfd f27, 0x1c0(r1)
    psq_l f26, 0x1b8(r1), 0, 0
    lfd f26, 0x1b0(r1)
    psq_l f25, 0x1a8(r1), 0, 0
    lfd f25, 0x1a0(r1)
    lmw r15, 0x15c(r1)
    lwz r0, 0x214(r1)
    mtlr r0
    addi r1, r1, 0x210
    blr
}

asm void call_PSMTXMultVec() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r6, r3
    mr r3, r4
    stw r0, 0x14(r1)
    mr r0, r5
    mr r5, r6
    mr r4, r0
    bl PSMTXMultVec
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80119C0C() {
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
    stmw r18, 0x58(r1)
    mr r25, r3
    lis r4, lbl_80203404@ha
    lis r3, lbl_80203424@ha
    lwz r29, 0x30(r25)
    addi r31, r4, lbl_80203404@l
    addi r30, r3, lbl_80203424@l
    b lbl_8011A778
lbl_80119C58:
    lha r0, 0x34(r20)
    mr r28, r20
    cmpwi r0, 0x0
    ble lbl_8011A774
    lwz r0, 0x2c(r20)
    li r27, 0x0
    cmplwi r0, 0xc
    bgt lbl_8011A768
    lis r3, jumptable_80213780@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213780@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r18, 0x54(r25)
    addi r24, r25, 0x40
    lfs f30, lbl_8027A5D4(r2)
    addi r23, r28, 0x18
    lfs f29, lbl_8027A5E8(r2)
    b lbl_80119DB8
lbl_80119CA8:
    lwz r5, 0x10(r20)
    addi r4, r20, 0x18
    lwz r3, 0x14(r20)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x48(r25)
    stw r20, 0x4(r3)
    stw r20, 0x0(r20)
    stw r24, 0x4(r20)
    lwz r0, 0x48(r25)
    stw r0, 0x8(r20)
    stw r20, 0x48(r25)
    lwz r3, 0x20(r28)
    stw r4, 0x4(r3)
    stw r20, 0x18(r20)
    stw r23, 0x1c(r20)
    lwz r0, 0x20(r28)
    stw r0, 0x20(r20)
    stw r4, 0x20(r28)
    lfs f1, 0x7c(r28)
    lfs f0, 0x34(r20)
    fmuls f0, f0, f1
    stfs f0, 0x64(r20)
    lfs f0, 0x38(r20)
    fmuls f0, f0, f1
    stfs f0, 0x68(r20)
    lfs f0, 0x3c(r20)
    fmuls f0, f0, f1
    stfs f0, 0x6c(r20)
    lfs f1, 0x80(r28)
    lfs f0, 0x40(r20)
    fmuls f0, f0, f1
    stfs f0, 0x70(r20)
    lfs f0, 0x44(r20)
    fmuls f0, f0, f1
    stfs f0, 0x74(r20)
    lfs f0, 0x48(r20)
    fmuls f0, f0, f1
    stfs f0, 0x78(r20)
    lfs f1, 0x84(r28)
    lfs f0, 0x4c(r20)
    fmuls f0, f0, f1
    stfs f0, 0x7c(r20)
    lfs f0, 0x50(r20)
    fmuls f0, f0, f1
    stfs f0, 0x80(r20)
    lfs f0, 0x54(r20)
    fmuls f0, f0, f1
    stfs f0, 0x84(r20)
    lha r21, 0x36(r28)
    bl HSD_Rand
    lha r4, 0x38(r28)
    clrlwi r5, r3, 16
    li r0, 0x0
    addi r27, r27, 0x1
    subf r3, r21, r4
    mullw r3, r3, r5
    srawi r3, r3, 16
    addze r3, r3
    add r3, r21, r3
    sth r3, 0x94(r20)
    sth r0, 0x96(r20)
    stfs f30, 0xa0(r20)
    stfs f29, 0x98(r20)
    lwz r0, 0x30(r28)
    cmpw r27, r0
    beq lbl_8011A768
    lwz r18, 0x8(r18)
lbl_80119DB8:
    lwz r20, 0x0(r18)
    cmplwi r20, 0x1
    bne lbl_80119CA8
    b lbl_8011A768
    addi r21, r1, 0x8
    mr r19, r20
    mr r18, r21
    li r22, 0x0
lbl_80119DD8:
    lwz r3, 0x3c(r19)
    mr r5, r18
    addi r4, r20, 0x4c
    bl PSMTXMultVec
    addi r22, r22, 0x1
    addi r20, r20, 0xc
    cmpwi r22, 0x3
    addi r19, r19, 0x4
    addi r18, r18, 0xc
    blt lbl_80119DD8
    lwz r18, 0x54(r25)
    addi r24, r25, 0x40
    lfs f30, lbl_8027A5D4(r2)
    addi r23, r28, 0x18
    lfs f29, lbl_8027A5E8(r2)
    b lbl_80119F38
lbl_80119E18:
    lwz r5, 0x10(r20)
    addi r4, r20, 0x18
    lwz r3, 0x14(r20)
    li r0, 0x3
    mr r6, r28
    mr r7, r20
    stw r3, 0x8(r5)
    mr r8, r21
    stw r5, 0x4(r3)
    lwz r3, 0x48(r25)
    stw r20, 0x4(r3)
    stw r20, 0x0(r20)
    stw r24, 0x4(r20)
    lwz r3, 0x48(r25)
    stw r3, 0x8(r20)
    stw r20, 0x48(r25)
    lwz r3, 0x20(r28)
    stw r4, 0x4(r3)
    stw r20, 0x18(r20)
    stw r23, 0x1c(r20)
    lwz r3, 0x20(r28)
    stw r3, 0x20(r20)
    stw r4, 0x20(r28)
    mtctr r0
lbl_80119E78:
    lfs f1, 0x7c(r6)
    addi r6, r6, 0x4
    lfs f0, 0x34(r7)
    fmuls f0, f0, f1
    stfs f0, 0x64(r7)
    lfs f0, 0x38(r7)
    fmuls f0, f0, f1
    stfs f0, 0x68(r7)
    lfs f0, 0x3c(r7)
    fmuls f0, f0, f1
    stfs f0, 0x6c(r7)
    lfs f1, 0x0(r8)
    lfs f0, 0x64(r7)
    fadds f0, f1, f0
    stfs f0, 0x64(r7)
    lfs f1, 0x4(r8)
    lfs f0, 0x68(r7)
    fadds f0, f1, f0
    stfs f0, 0x68(r7)
    lfs f1, 0x8(r8)
    addi r8, r8, 0xc
    lfs f0, 0x6c(r7)
    fadds f0, f1, f0
    stfs f0, 0x6c(r7)
    addi r7, r7, 0xc
    bdnz lbl_80119E78
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x80(r20)
    lha r22, 0x36(r28)
    bl HSD_Rand
    lha r4, 0x38(r28)
    clrlwi r5, r3, 16
    li r0, 0x0
    addi r27, r27, 0x1
    subf r3, r22, r4
    mullw r3, r3, r5
    srawi r3, r3, 16
    addze r3, r3
    add r3, r22, r3
    sth r3, 0x94(r20)
    sth r0, 0x96(r20)
    stfs f30, 0xa0(r20)
    stfs f29, 0x98(r20)
    lwz r0, 0x30(r28)
    cmpw r27, r0
    beq lbl_8011A768
    lwz r18, 0x8(r18)
lbl_80119F38:
    lwz r20, 0x0(r18)
    cmplwi r20, 0x1
    bne lbl_80119E18
    b lbl_8011A768
    lwz r18, 0x54(r25)
    addi r24, r25, 0x40
    lfs f30, lbl_8027A5D4(r2)
    addi r23, r28, 0x18
    lfs f29, lbl_8027A5E8(r2)
    b lbl_8011A098
lbl_80119F60:
    lwz r5, 0x10(r20)
    addi r4, r20, 0x18
    lwz r3, 0x14(r20)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x48(r25)
    stw r20, 0x4(r3)
    stw r20, 0x0(r20)
    stw r24, 0x4(r20)
    lwz r0, 0x48(r25)
    stw r0, 0x8(r20)
    stw r20, 0x48(r25)
    lwz r3, 0x20(r28)
    stw r4, 0x4(r3)
    stw r20, 0x18(r20)
    stw r23, 0x1c(r20)
    lwz r0, 0x20(r28)
    stw r0, 0x20(r20)
    stw r4, 0x20(r28)
    lfs f1, 0x7c(r28)
    lfs f0, 0x34(r20)
    fmuls f0, f0, f1
    stfs f0, 0x64(r20)
    lfs f0, 0x38(r20)
    fmuls f0, f0, f1
    stfs f0, 0x68(r20)
    lfs f0, 0x3c(r20)
    fmuls f0, f0, f1
    stfs f0, 0x6c(r20)
    lfs f1, 0x80(r28)
    lfs f0, 0x40(r20)
    fmuls f0, f0, f1
    stfs f0, 0x70(r20)
    lfs f0, 0x44(r20)
    fmuls f0, f0, f1
    stfs f0, 0x74(r20)
    lfs f0, 0x48(r20)
    fmuls f0, f0, f1
    stfs f0, 0x78(r20)
    lfs f1, 0x84(r28)
    lfs f0, 0x4c(r20)
    fmuls f0, f0, f1
    stfs f0, 0x7c(r20)
    lfs f0, 0x50(r20)
    fmuls f0, f0, f1
    stfs f0, 0x80(r20)
    lfs f0, 0x54(r20)
    fmuls f0, f0, f1
    stfs f0, 0x84(r20)
    lfs f1, 0x88(r28)
    lfs f0, 0x58(r20)
    fmuls f0, f0, f1
    stfs f0, 0x88(r20)
    lfs f0, 0x5c(r20)
    fmuls f0, f0, f1
    stfs f0, 0x8c(r20)
    lfs f0, 0x60(r20)
    fmuls f0, f0, f1
    stfs f0, 0x90(r20)
    lha r21, 0x36(r28)
    bl HSD_Rand
    lha r4, 0x38(r28)
    clrlwi r5, r3, 16
    li r0, 0x0
    addi r27, r27, 0x1
    subf r3, r21, r4
    mullw r3, r3, r5
    srawi r3, r3, 16
    addze r3, r3
    add r3, r21, r3
    sth r3, 0x94(r20)
    sth r0, 0x96(r20)
    stfs f30, 0xa0(r20)
    stfs f29, 0x98(r20)
    lwz r0, 0x30(r28)
    cmpw r27, r0
    beq lbl_8011A768
    lwz r18, 0x8(r18)
lbl_8011A098:
    lwz r20, 0x0(r18)
    cmplwi r20, 0x1
    bne lbl_80119F60
    b lbl_8011A768
    addi r21, r1, 0x8
    mr r19, r20
    mr r18, r21
    li r22, 0x0
lbl_8011A0B8:
    lwz r3, 0x3c(r19)
    mr r5, r18
    addi r4, r20, 0x4c
    bl PSMTXMultVec
    addi r22, r22, 0x1
    addi r20, r20, 0xc
    cmpwi r22, 0x4
    addi r19, r19, 0x4
    addi r18, r18, 0xc
    blt lbl_8011A0B8
    lwz r18, 0x54(r25)
    addi r24, r25, 0x40
    lfs f30, lbl_8027A5D4(r2)
    addi r23, r28, 0x18
    lfs f29, lbl_8027A5E8(r2)
    b lbl_8011A270
lbl_8011A0F8:
    lwz r5, 0x10(r20)
    addi r4, r20, 0x18
    lwz r3, 0x14(r20)
    li r0, 0x2
    mr r6, r28
    mr r7, r20
    stw r3, 0x8(r5)
    mr r8, r21
    stw r5, 0x4(r3)
    lwz r3, 0x48(r25)
    stw r20, 0x4(r3)
    stw r20, 0x0(r20)
    stw r24, 0x4(r20)
    lwz r3, 0x48(r25)
    stw r3, 0x8(r20)
    stw r20, 0x48(r25)
    lwz r3, 0x20(r28)
    stw r4, 0x4(r3)
    stw r20, 0x18(r20)
    stw r23, 0x1c(r20)
    lwz r3, 0x20(r28)
    stw r3, 0x20(r20)
    stw r4, 0x20(r28)
    mtctr r0
lbl_8011A158:
    lfs f1, 0x7c(r6)
    lfs f0, 0x34(r7)
    fmuls f0, f0, f1
    stfs f0, 0x64(r7)
    lfs f0, 0x38(r7)
    fmuls f0, f0, f1
    stfs f0, 0x68(r7)
    lfs f0, 0x3c(r7)
    fmuls f0, f0, f1
    stfs f0, 0x6c(r7)
    lfs f1, 0x0(r8)
    lfs f0, 0x64(r7)
    fadds f0, f1, f0
    stfs f0, 0x64(r7)
    lfs f1, 0x4(r8)
    lfs f0, 0x68(r7)
    fadds f0, f1, f0
    stfs f0, 0x68(r7)
    lfs f1, 0x8(r8)
    lfs f0, 0x6c(r7)
    fadds f0, f1, f0
    stfs f0, 0x6c(r7)
    lfs f1, 0x80(r6)
    addi r6, r6, 0x8
    lfs f0, 0x40(r7)
    fmuls f0, f0, f1
    stfs f0, 0x70(r7)
    lfs f0, 0x44(r7)
    fmuls f0, f0, f1
    stfs f0, 0x74(r7)
    lfs f0, 0x48(r7)
    fmuls f0, f0, f1
    stfs f0, 0x78(r7)
    lfs f1, 0xc(r8)
    lfs f0, 0x70(r7)
    fadds f0, f1, f0
    stfs f0, 0x70(r7)
    lfs f1, 0x10(r8)
    lfs f0, 0x74(r7)
    fadds f0, f1, f0
    stfs f0, 0x74(r7)
    lfs f1, 0x14(r8)
    addi r8, r8, 0x18
    lfs f0, 0x78(r7)
    fadds f0, f1, f0
    stfs f0, 0x78(r7)
    addi r7, r7, 0x18
    bdnz lbl_8011A158
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x8c(r20)
    lha r22, 0x36(r28)
    bl HSD_Rand
    lha r4, 0x38(r28)
    clrlwi r5, r3, 16
    li r0, 0x0
    addi r27, r27, 0x1
    subf r3, r22, r4
    mullw r3, r3, r5
    srawi r3, r3, 16
    addze r3, r3
    add r3, r22, r3
    sth r3, 0x94(r20)
    sth r0, 0x96(r20)
    stfs f30, 0xa0(r20)
    stfs f29, 0x98(r20)
    lwz r0, 0x30(r28)
    cmpw r27, r0
    bge lbl_8011A768
    lwz r18, 0x8(r18)
lbl_8011A270:
    lwz r20, 0x0(r18)
    cmplwi r20, 0x1
    bne lbl_8011A0F8
    b lbl_8011A768
    lwz r5, 0xc(r25)
    addi r3, r1, 0x8
    lwz r4, 0x3c(r28)
    addi r6, r28, 0x4c
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3DC8
    lwz r18, 0x54(r25)
    addi r24, r25, 0x40
    lfd f30, lbl_8027A5F8(r2)
    addi r23, r28, 0x18
    lfs f31, lbl_8027A600(r2)
    lis r19, 0x4330
    lfs f29, lbl_8027A5E8(r2)
    b lbl_8011A420
lbl_8011A2BC:
    lwz r5, 0x10(r20)
    addi r4, r20, 0x18
    lwz r3, 0x14(r20)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x48(r25)
    stw r20, 0x4(r3)
    stw r20, 0x0(r20)
    stw r24, 0x4(r20)
    lwz r0, 0x48(r25)
    stw r0, 0x8(r20)
    stw r20, 0x48(r25)
    lwz r3, 0x20(r28)
    stw r4, 0x4(r3)
    stw r20, 0x18(r20)
    stw r23, 0x1c(r20)
    lwz r0, 0x20(r28)
    stw r0, 0x20(r20)
    stw r4, 0x20(r28)
    lfs f1, 0x7c(r28)
    lfs f0, 0x34(r20)
    fmuls f0, f0, f1
    stfs f0, 0x64(r20)
    lfs f0, 0x38(r20)
    fmuls f0, f0, f1
    stfs f0, 0x68(r20)
    lfs f0, 0x3c(r20)
    fmuls f0, f0, f1
    stfs f0, 0x6c(r20)
    lfs f1, 0x8(r1)
    lfs f0, 0x64(r20)
    fadds f0, f1, f0
    stfs f0, 0x28(r20)
    lfs f1, 0xc(r1)
    lfs f0, 0x68(r20)
    fadds f0, f1, f0
    stfs f0, 0x2c(r20)
    lfs f1, 0x10(r1)
    lfs f0, 0x6c(r20)
    fadds f0, f1, f0
    stfs f0, 0x30(r20)
    lfs f28, 0x8c(r28)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r19, 0x38(r1)
    fadds f1, f28, f28
    stw r0, 0x3c(r1)
    fneg f0, f28
    lfd f2, 0x38(r1)
    fsubs f2, f2, f30
    fmuls f1, f1, f2
    fdivs f1, f1, f31
    fadds f0, f0, f1
    stfs f0, 0x9c(r20)
    lfs f28, 0x90(r28)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x94(r28)
    stw r0, 0x44(r1)
    fsubs f0, f0, f28
    stw r19, 0x40(r1)
    lfd f1, 0x40(r1)
    fsubs f1, f1, f30
    fmuls f0, f0, f1
    fdivs f0, f0, f31
    fadds f0, f28, f0
    fneg f0, f0
    stfs f0, 0xa0(r20)
    lfs f28, 0x8c(r28)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    stw r19, 0x48(r1)
    fadds f1, f28, f28
    li r0, 0x0
    stw r3, 0x4c(r1)
    fneg f0, f28
    addi r27, r27, 0x1
    lfd f2, 0x48(r1)
    fsubs f2, f2, f30
    fmuls f1, f1, f2
    fdivs f1, f1, f31
    fadds f0, f0, f1
    stfs f0, 0xa4(r20)
    sth r0, 0x94(r20)
    stfs f29, 0x98(r20)
    lwz r0, 0x30(r28)
    cmpw r27, r0
    bge lbl_8011A768
    lwz r18, 0x8(r18)
lbl_8011A420:
    lwz r20, 0x0(r18)
    cmplwi r20, 0x1
    bne lbl_8011A2BC
    b lbl_8011A768
    lwz r18, 0x20(r20)
    b lbl_8011A4D4
lbl_8011A438:
    lfs f0, 0x28(r19)
    stfs f0, 0x64(r19)
    lfs f0, 0x2c(r19)
    stfs f0, 0x68(r19)
    lfs f0, 0x30(r19)
    stfs f0, 0x6c(r19)
    lfs f1, 0x80(r28)
    lfs f0, 0x40(r19)
    fmuls f0, f0, f1
    stfs f0, 0x70(r19)
    lfs f0, 0x44(r19)
    fmuls f0, f0, f1
    stfs f0, 0x74(r19)
    lfs f0, 0x48(r19)
    fmuls f0, f0, f1
    stfs f0, 0x78(r19)
    lfs f1, 0x84(r28)
    lfs f0, 0x4c(r19)
    fmuls f0, f0, f1
    stfs f0, 0x7c(r19)
    lfs f0, 0x50(r19)
    fmuls f0, f0, f1
    stfs f0, 0x80(r19)
    lfs f0, 0x54(r19)
    fmuls f0, f0, f1
    stfs f0, 0x84(r19)
    lha r20, 0x36(r28)
    bl HSD_Rand
    lha r4, 0x38(r28)
    clrlwi r5, r3, 16
    li r0, 0x0
    subf r3, r20, r4
    mullw r3, r3, r5
    srawi r3, r3, 16
    addze r3, r3
    add r3, r20, r3
    sth r3, 0x94(r19)
    sth r0, 0x96(r19)
    lwz r18, 0x8(r18)
lbl_8011A4D4:
    lwz r19, 0x0(r18)
    cmplwi r19, 0x1
    bne lbl_8011A438
    b lbl_8011A768
    lwz r18, 0x20(r20)
    b lbl_8011A5B0
lbl_8011A4EC:
    lfs f0, 0x28(r19)
    stfs f0, 0x64(r19)
    lfs f0, 0x2c(r19)
    stfs f0, 0x68(r19)
    lfs f0, 0x30(r19)
    stfs f0, 0x6c(r19)
    lfs f1, 0x80(r28)
    lfs f0, 0x40(r19)
    fmuls f0, f0, f1
    stfs f0, 0x70(r19)
    lfs f0, 0x44(r19)
    fmuls f0, f0, f1
    stfs f0, 0x74(r19)
    lfs f0, 0x48(r19)
    fmuls f0, f0, f1
    stfs f0, 0x78(r19)
    lfs f1, 0x84(r28)
    lfs f0, 0x4c(r19)
    fmuls f0, f0, f1
    stfs f0, 0x7c(r19)
    lfs f0, 0x50(r19)
    fmuls f0, f0, f1
    stfs f0, 0x80(r19)
    lfs f0, 0x54(r19)
    fmuls f0, f0, f1
    stfs f0, 0x84(r19)
    lfs f1, 0x88(r28)
    lfs f0, 0x58(r19)
    fmuls f0, f0, f1
    stfs f0, 0x88(r19)
    lfs f0, 0x5c(r19)
    fmuls f0, f0, f1
    stfs f0, 0x8c(r19)
    lfs f0, 0x60(r19)
    fmuls f0, f0, f1
    stfs f0, 0x90(r19)
    lha r20, 0x36(r28)
    bl HSD_Rand
    lha r4, 0x38(r28)
    clrlwi r5, r3, 16
    li r0, 0x0
    subf r3, r20, r4
    mullw r3, r3, r5
    srawi r3, r3, 16
    addze r3, r3
    add r3, r20, r3
    sth r3, 0x94(r19)
    sth r0, 0x96(r19)
    lwz r18, 0x8(r18)
lbl_8011A5B0:
    lwz r19, 0x0(r18)
    cmplwi r19, 0x1
    bne lbl_8011A4EC
    b lbl_8011A768
    lwz r4, 0xc(r25)
    li r26, 0x0
    lha r5, 0x0(r31)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    mr r6, r5
    bl fn_80114B0C
    lfs f1, 0xc(r3)
    mr r22, r31
    lfs f0, 0x0(r30)
    mr r21, r30
    stfs f1, 0x8(r1)
    addi r23, r25, 0x40
    lfs f31, lbl_8027A5D4(r2)
    addi r24, r20, 0x18
    lfs f1, 0x1c(r3)
    lfs f30, lbl_8027A5E8(r2)
    stfs f1, 0xc(r1)
    lfs f1, 0x2c(r3)
    stfs f1, 0x10(r1)
    stfs f0, 0x7c(r20)
    lwz r18, 0x54(r25)
    b lbl_8011A75C
lbl_8011A61C:
    lwz r5, 0x10(r20)
    addi r4, r20, 0x18
    lwz r3, 0x14(r20)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x48(r25)
    stw r20, 0x4(r3)
    stw r20, 0x0(r20)
    stw r23, 0x4(r20)
    lwz r0, 0x48(r25)
    stw r0, 0x8(r20)
    stw r20, 0x48(r25)
    lwz r3, 0x20(r28)
    stw r4, 0x4(r3)
    stw r20, 0x18(r20)
    stw r24, 0x1c(r20)
    lwz r0, 0x20(r28)
    stw r0, 0x20(r20)
    stw r4, 0x20(r28)
    lfs f2, 0x7c(r28)
    lfs f1, 0x34(r20)
    lfs f0, 0x8(r1)
    fmuls f1, f1, f2
    stfs f1, 0x14(r1)
    fadds f0, f0, f1
    lfs f1, 0x38(r20)
    fmuls f1, f1, f2
    stfs f1, 0x18(r1)
    lfs f1, 0x3c(r20)
    fmuls f1, f1, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x28(r20)
    lfs f1, 0xc(r1)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x2c(r20)
    lfs f1, 0x10(r1)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x30(r20)
    stfs f31, 0x9c(r20)
    stfs f31, 0xa0(r20)
    stfs f31, 0xa4(r20)
    stfs f30, 0x98(r20)
    lha r19, 0x36(r28)
    bl HSD_Rand
    lha r0, 0x38(r28)
    clrlwi r3, r3, 16
    addi r26, r26, 0x1
    subf r0, r19, r0
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    add r0, r19, r0
    sth r0, 0x94(r20)
    lwz r0, 0x30(r28)
    cmpw r26, r0
    blt lbl_8011A744
    lwz r4, 0xc(r25)
    addi r21, r21, 0x4
    lhau r5, 0x2(r22)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    mr r6, r5
    bl fn_80114B0C
    lfs f1, 0xc(r3)
    li r26, 0x0
    lfs f0, 0x0(r21)
    stfs f1, 0x8(r1)
    lfs f1, 0x1c(r3)
    stfs f1, 0xc(r1)
    lfs f1, 0x2c(r3)
    stfs f1, 0x10(r1)
    stfs f0, 0x7c(r28)
lbl_8011A744:
    lwz r0, 0x30(r28)
    addi r27, r27, 0x1
    mulli r0, r0, 0xf
    cmpw r27, r0
    bge lbl_8011A768
    lwz r18, 0x8(r18)
lbl_8011A75C:
    lwz r20, 0x0(r18)
    cmplwi r20, 0x1
    bne lbl_8011A61C
lbl_8011A768:
    lha r3, 0x34(r28)
    subi r0, r3, 0x1
    sth r0, 0x34(r28)
lbl_8011A774:
    lwz r29, 0x8(r29)
lbl_8011A778:
    lwz r20, 0x0(r29)
    cmplwi r20, 0x1
    bne lbl_80119C58
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    psq_l f29, 0xa8(r1), 0, 0
    lfd f29, 0xa0(r1)
    psq_l f28, 0x98(r1), 0, 0
    lfd f28, 0x90(r1)
    lmw r18, 0x58(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_8011A7B8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r31, 0x30(r3)
    b lbl_8011A838
lbl_8011A7D8:
    lwz r0, 0x28(r3)
    mr r4, r3
    clrlwi. r0, r0, 31
    beq lbl_8011A834
    beq lbl_8011A834
    lwz r5, 0xc(r30)
    lwz r0, 0x154(r5)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_8011A808
    lwz r0, 0x12c(r5)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_8011A81C
lbl_8011A808:
    lis r3, 0x11
    lwz r5, 0x128(r5)
    addi r0, r3, -0x8000
    and. r0, r5, r0
    beq lbl_8011A834
lbl_8011A81C:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x1
    beq lbl_8011A82C
    b lbl_8011A834
lbl_8011A82C:
    mr r3, r30
    bl fn_80116688
lbl_8011A834:
    lwz r31, 0x8(r31)
lbl_8011A838:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x1
    bne lbl_8011A7D8
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011A85C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_8011A95C
    clrlwi. r0, r4, 31
    beq lbl_8011A898
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_8011AAA0
lbl_8011A898:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8011A954
    lis r4, lbl_8022342C@ha
    addi r5, r4, lbl_8022342C@l
    lwz r6, 0x58(r5)
    cmpwi r6, 0x3e9
    bne lbl_8011A8E8
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8011A8D8
    li r4, 0x0
    bl fn_80116540
    li r0, 0xf8
    li r3, 0x0
    stw r0, 0x4(r30)
    b lbl_8011AAA0
lbl_8011A8D8:
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_8011AAA0
lbl_8011A8E8:
    lwz r4, 0x54(r5)
    lwz r0, 0x18(r30)
    cmpw r4, r0
    bne lbl_8011A954
    lwz r0, 0x14(r30)
    cmpw r6, r0
    bne lbl_8011A954
    lwz r0, 0x64(r5)
    cmpwi r0, 0x1
    beq lbl_8011A938
    bge lbl_8011A94C
    cmpwi r0, 0x0
    bge lbl_8011A920
    b lbl_8011A94C
lbl_8011A920:
    lwz r4, 0x864(r5)
    bl fn_80116A2C
    li r0, 0x1
    stw r0, 0x4(r30)
    bl TskReciveMsg
    b lbl_8011A94C
lbl_8011A938:
    lwz r4, 0x864(r5)
    bl fn_8011674C
    li r0, 0x1
    stw r0, 0x4(r30)
    bl TskReciveMsg
lbl_8011A94C:
    li r3, 0x0
    b lbl_8011AAA0
lbl_8011A954:
    li r3, 0x0
    b lbl_8011AAA0
lbl_8011A95C:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf0
    bge lbl_8011A974
    cmpwi r0, 0x0
    beq lbl_8011AA10
    b lbl_8011A980
lbl_8011A974:
    cmpwi r0, 0xf2
    bge lbl_8011A980
    b lbl_8011AA10
lbl_8011A980:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_8011A998
    li r3, 0x0
    b lbl_8011AAA0
lbl_8011A998:
    lwz r3, 0xc(r30)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_8011A9B0
    li r3, 0x0
    b lbl_8011AAA0
lbl_8011A9B0:
    lwz r0, 0x86c(r3)
    cmpwi r0, 0x0
    ble lbl_8011A9C4
    li r3, 0x0
    b lbl_8011AAA0
lbl_8011A9C4:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_8011AA08
    lwz r3, 0xc(r30)
    lwz r0, 0x140(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8011AA08
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_8011A9FC
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8011AA08
lbl_8011A9FC:
    mr r3, r30
    li r4, 0x0
    bl fn_80116540
lbl_8011AA08:
    mr r3, r30
    bl fn_8011A7B8
lbl_8011AA10:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf0
    beq lbl_8011AA80
    bge lbl_8011AA38
    cmpwi r0, 0x1
    beq lbl_8011AA5C
    bge lbl_8011AA9C
    cmpwi r0, 0x0
    bge lbl_8011AA50
    b lbl_8011AA9C
lbl_8011AA38:
    cmpwi r0, 0xf8
    beq lbl_8011AA9C
    bge lbl_8011AA9C
    cmpwi r0, 0xf2
    bge lbl_8011AA9C
    b lbl_8011AA88
lbl_8011AA50:
    li r0, 0xf8
    stw r0, 0x4(r30)
    b lbl_8011AA9C
lbl_8011AA5C:
    mr r3, r30
    bl fn_80119C0C
    mr r3, r30
    bl fn_8011729C
    cmpwi r3, 0x0
    bne lbl_8011AA9C
    li r0, 0xf8
    stw r0, 0x4(r30)
    b lbl_8011AA9C
lbl_8011AA80:
    li r0, 0xf1
    stw r0, 0x4(r30)
lbl_8011AA88:
    lwz r3, 0x8(r30)
    bl fn_801D7E68
    li r0, -0x1
    li r31, 0x1
    stw r0, 0x4(r30)
lbl_8011AA9C:
    mr r3, r31
lbl_8011AAA0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011AAB8() {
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
    stmw r24, 0x30(r1)
    lis r5, lbl_802233A8@ha
    lwz r7, lbl_8027A5C4(r2)
    addi r5, r5, lbl_802233A8@l
    lwz r6, lbl_8027A5C8(r2)
    lwz r0, 0x4(r5)
    mr r27, r3
    stw r7, 0x8(r1)
    mr r28, r4
    rlwinm. r0, r0, 0, 28, 28
    stw r6, 0xc(r1)
    bne lbl_8011AB2C
    li r3, 0x0
    b lbl_8011AE28
lbl_8011AB2C:
    cmplwi r27, 0x0
    bne lbl_8011AB3C
    li r3, 0x0
    b lbl_8011AE28
lbl_8011AB3C:
    lwz r0, 0x1c(r27)
    cmpwi r0, 0x12
    beq lbl_8011AB4C
    b lbl_8011AB60
lbl_8011AB4C:
    mr r3, r6
    li r4, 0x808
    bl fn_800710B0
    mr r29, r3
    b lbl_8011AB70
lbl_8011AB60:
    mr r3, r7
    li r4, 0x808
    bl fn_800710B0
    mr r29, r3
lbl_8011AB70:
    cmplwi r29, 0x0
    bne lbl_8011AB80
    li r3, 0x0
    b lbl_8011AE28
lbl_8011AB80:
    lis r4, fn_8011A85C@ha
    li r3, 0x10
    addi r4, r4, fn_8011A85C@l
    li r5, 0x58
    bl fn_80015004
    mr. r30, r3
    bne lbl_8011ABA4
    li r3, 0x0
    b lbl_8011AE28
lbl_8011ABA4:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80116418@ha
    li r5, 0x19
    addi r4, r4, fn_80116418@l
    mr r31, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_80115DBC@ha
    mr r3, r31
    addi r5, r4, fn_80115DBC@l
    mr r6, r30
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r30
    li r4, 0x0
    li r5, 0x58
    bl memset
    li r8, 0x1
    lis r3, lbl_80222BA8@ha
    stw r8, 0x28(r30)
    addi r0, r30, 0x28
    addi r7, r30, 0x34
    addi r6, r30, 0x40
    stw r0, 0x2c(r30)
    addi r5, r30, 0x4c
    li r4, 0x47d
    addi r3, r3, lbl_80222BA8@l
    stw r0, 0x30(r30)
    li r0, 0x0
    stw r8, 0x34(r30)
    stw r7, 0x38(r30)
    stw r7, 0x3c(r30)
    stw r8, 0x40(r30)
    stw r6, 0x44(r30)
    stw r6, 0x48(r30)
    stw r8, 0x4c(r30)
    stw r5, 0x50(r30)
    stw r5, 0x54(r30)
    lwz r5, 0x0(r28)
    stw r5, 0x0(r30)
    stw r4, 0x14(r30)
    stw r0, 0x4(r30)
    stw r27, 0xc(r30)
    lwz r4, 0x4(r27)
    addi r0, r4, 0x1
    stw r0, 0x18(r30)
    stw r31, 0x8(r30)
    stw r29, 0x10(r30)
    lwz r0, 0x4(r28)
    stw r0, 0x1c(r30)
    lwz r0, 0x8(r28)
    stw r0, 0x20(r30)
    lwz r4, 0x1c(r30)
    lwz r0, 0x20(r30)
    mulli r4, r4, 0xac
    mulli r0, r0, 0xa0
    add r25, r4, r0
    mr r4, r25
    bl M_Alloc_Full
    mr r5, r25
    mr r29, r3
    li r4, 0x0
    bl memset
    stw r29, 0x24(r30)
    addi r3, r30, 0x34
    li r7, 0x0
    li r6, 0x1
    b lbl_8011AD00
lbl_8011ACC4:
    stw r6, 0x18(r29)
    addi r0, r29, 0x18
    addi r5, r29, 0xc
    addi r7, r7, 0x1
    stw r0, 0x1c(r29)
    stw r0, 0x20(r29)
    lwz r4, 0x3c(r30)
    stw r5, 0x4(r4)
    stw r29, 0xc(r29)
    stw r3, 0x10(r29)
    lwz r0, 0x3c(r30)
    stw r0, 0x14(r29)
    stw r5, 0x3c(r30)
    stw r30, 0x24(r29)
    addi r29, r29, 0xa0
lbl_8011AD00:
    lwz r0, 0x20(r30)
    cmpw r7, r0
    blt lbl_8011ACC4
    lfd f28, lbl_8027A5F8(r2)
    addi r28, r30, 0x4c
    lfs f29, lbl_8027A5EC(r2)
    li r25, 0x0
    lfs f30, lbl_8027A600(r2)
    lis r27, 0x4330
    lfs f31, lbl_8027A604(r2)
    lfs f26, lbl_8027A60C(r2)
    lfs f27, lbl_8027A608(r2)
    b lbl_8011AE18
lbl_8011AD34:
    lwz r3, 0x54(r30)
    addi r4, r29, 0xc
    mr r31, r29
    mr r26, r29
    stw r4, 0x4(r3)
    li r24, 0x0
    stw r29, 0xc(r29)
    stw r28, 0x10(r29)
    lwz r0, 0x54(r30)
    stw r0, 0x14(r29)
    addi r29, r29, 0xac
    stw r4, 0x54(r30)
lbl_8011AD64:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r27, 0x10(r1)
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f28
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f31, f0
    stfs f0, 0x34(r26)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r27, 0x18(r1)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f28
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f31, f0
    stfs f0, 0x38(r26)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    addi r24, r24, 0x1
    stw r0, 0x24(r1)
    cmpwi r24, 0x4
    stw r27, 0x20(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f28
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f31, f0
    stfs f0, 0x3c(r26)
    addi r26, r26, 0xc
    blt lbl_8011AD64
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r27, 0x20(r1)
    addi r25, r25, 0x1
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f28
    fmuls f0, f26, f0
    fdivs f0, f0, f30
    fadds f0, f27, f0
    stfs f0, 0xa8(r31)
lbl_8011AE18:
    lwz r0, 0x1c(r30)
    cmpw r25, r0
    blt lbl_8011AD34
    mr r3, r30
lbl_8011AE28:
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
    lmw r24, 0x30(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8011AE6C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    lfd f2, lbl_8027A5D8(r2)
    stw r0, 0x14(r1)
    addi r7, r3, lbl_8022342C@l
    li r0, 0x6
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    lfs f0, 0x4(r5)
    lfs f1, 0x0(r5)
    li r5, 0x1
    fmul f3, f2, f0
    lfs f0, lbl_8027A5D4(r2)
    fmul f1, f2, f1
    stfs f0, 0xaf4(r7)
    frsp f3, f3
    frsp f0, f1
    stfs f3, 0xaf8(r7)
    stfs f0, 0xaf0(r7)
    lwz r6, 0x8(r31)
    stw r4, 0x860(r7)
    li r4, 0x800
    stw r6, 0x64(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0xc
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011AEF0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_8011AF14
    lwz r7, 0x40(r4)
lbl_8011AF14:
    lis r3, lbl_8022342C@ha
    li r0, 0x5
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

asm void fn_8011AF54() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x4
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r5, 0x64(r6)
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

asm void fn_8011AFAC() {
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
    li r0, 0x3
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

asm void fn_8011B020() {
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

asm void fn_8011B094() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r5
    stw r30, 0x38(r1)
    mr r30, r4
    stw r29, 0x34(r1)
    lwz r9, 0x6c(r3)
    lwz r0, 0x9c(r9)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8011B2E4
    xoris r3, r7, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f3, lbl_8027A5F8(r2)
    stw r0, 0x18(r1)
    lfs f1, lbl_8027A610(r2)
    lfd f2, 0x18(r1)
    lfs f0, lbl_8027A5F0(r2)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_8011B0FC
    fmr f1, f0
    b lbl_8011B10C
lbl_8011B0FC:
    lfs f0, lbl_8027A5E8(r2)
    fcmpo cr0, f1, f0
    ble lbl_8011B10C
    lfs f1, lbl_8027A614(r2)
lbl_8011B10C:
    lis r3, lbl_8022342C@ha
    lis r10, 0x4330
    addi r12, r3, lbl_8022342C@l
    xoris r8, r7, 0x8000
    stfs f1, 0xb00(r12)
    li r7, 0x0
    lfs f2, lbl_8027A5D4(r2)
    li r0, 0x1
    stfs f1, 0xb04(r12)
    li r3, 0x10
    lfd f5, lbl_8027A5F8(r2)
    li r4, 0x800
    stfs f1, 0xb08(r12)
    li r5, 0x1
    lfs f6, lbl_8027A618(r2)
    lwz r11, 0xf0(r9)
    lwz r9, 0xf4(r9)
    addis r29, r11, 0x1
    stw r10, 0x18(r1)
    subi r9, r9, 0x4000
    lfs f0, lbl_8027A5F0(r2)
    xoris r11, r9, 0x8000
    addi r29, r29, -0x8000
    xoris r9, r29, 0x8000
    stw r11, 0x1c(r1)
    lfd f3, 0x18(r1)
    stw r10, 0x20(r1)
    fsubs f3, f3, f5
    stw r9, 0x24(r1)
    fmuls f4, f6, f3
    lfd f1, 0x20(r1)
    stw r8, 0x2c(r1)
    fsubs f1, f1, f5
    stw r10, 0x28(r1)
    fmuls f3, f6, f1
    lfd f1, 0x28(r1)
    stfs f2, 0xb18(r12)
    fsubs f1, f1, f5
    stfs f4, 0xb10(r12)
    fmuls f0, f1, f0
    stfs f3, 0xb14(r12)
    lfs f1, 0x0(r6)
    fneg f0, f0
    stfs f4, 0x8(r1)
    stfs f1, 0xaf0(r12)
    lfs f1, 0x4(r6)
    stfs f3, 0xc(r1)
    stfs f1, 0xaf4(r12)
    lfs f1, 0x8(r6)
    stfs f2, 0x10(r1)
    stfs f1, 0xaf8(r12)
    stfs f0, 0x464(r12)
    stw r7, 0x64(r12)
    stw r31, 0x860(r12)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r12)
    stw r6, 0x54(r12)
    bl TskSendMsgTOT
    lwz r0, 0x128(r31)
    clrrwi. r0, r0, 31
    beq lbl_8011B2E4
    lwz r0, 0x138(r31)
    rlwinm. r0, r0, 0, 4, 4
    bne lbl_8011B218
    li r0, 0xa
    stw r0, 0x870(r31)
lbl_8011B218:
    lwz r0, 0x138(r30)
    rlwinm. r0, r0, 0, 4, 4
    bne lbl_8011B22C
    li r0, 0xa
    stw r0, 0x870(r30)
lbl_8011B22C:
    lwz r3, 0x858(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    li r4, -0x1
    xoris r0, r3, 0x8000
    lfd f1, lbl_8027A5F8(r2)
    stw r0, 0x2c(r1)
    lfd f2, lbl_8027A620(r2)
    lfd f0, 0x28(r1)
    fsub f0, f0, f1
    fmul f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    bl fn_8001E990
    lfs f1, lbl_8027A5D4(r2)
    li r3, 0x2
    fmr f2, f1
    fmr f3, f1
    bl fn_800878EC
    lfs f1, lbl_8027A628(r2)
    li r3, 0x3
    lfs f3, lbl_8027A5D4(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A62C(r2)
    li r3, 0x0
    lfs f3, lbl_8027A5D4(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A630(r2)
    li r3, 0x1
    lfs f3, lbl_8027A5D4(r2)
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
lbl_8011B2E4:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8011B300() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8011B328
    lwz r0, 0x134(r4)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8011B468
lbl_8011B328:
    xoris r7, r6, 0x8000
    lis r0, 0x4330
    stw r7, 0x1c(r1)
    lfd f3, lbl_8027A5F8(r2)
    stw r0, 0x18(r1)
    lfs f1, lbl_8027A610(r2)
    lfd f2, 0x18(r1)
    lfs f0, lbl_8027A5F0(r2)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_8011B360
    fmr f1, f0
    b lbl_8011B370
lbl_8011B360:
    lfs f0, lbl_8027A5E8(r2)
    fcmpo cr0, f1, f0
    ble lbl_8011B370
    lfs f1, lbl_8027A614(r2)
lbl_8011B370:
    lis r7, lbl_8022342C@ha
    lis r9, 0x4330
    addi r31, r7, lbl_8022342C@l
    lis r8, 0x1
    stfs f1, 0xb00(r31)
    xoris r7, r6, 0x8000
    lfs f2, lbl_8027A5D4(r2)
    addi r10, r8, -0x8000
    stfs f1, 0xb04(r31)
    li r6, 0x0
    lfd f5, lbl_8027A5F8(r2)
    li r0, 0x1
    stfs f1, 0xb08(r31)
    lfs f3, lbl_8027A618(r2)
    lwz r8, 0x2c0(r3)
    lwz r12, 0x1b0(r3)
    lwz r11, 0x2b8(r3)
    subi r3, r8, 0x4000
    xoris r3, r3, 0x8000
    stw r9, 0x18(r1)
    add r8, r12, r11
    lfs f0, lbl_8027A5F0(r2)
    subf r8, r8, r10
    stw r3, 0x1c(r1)
    xoris r8, r8, 0x8000
    li r3, 0x10
    lfd f1, 0x18(r1)
    stw r8, 0x24(r1)
    fsubs f1, f1, f5
    stw r9, 0x20(r1)
    fmuls f4, f3, f1
    lfd f1, 0x20(r1)
    stw r7, 0x2c(r1)
    fsubs f1, f1, f5
    stw r9, 0x28(r1)
    fmuls f3, f3, f1
    lfd f1, 0x28(r1)
    stfs f4, 0xb10(r31)
    fsubs f1, f1, f5
    stfs f3, 0xb14(r31)
    stfs f2, 0xb18(r31)
    fmuls f0, f1, f0
    lfs f1, 0x0(r5)
    fneg f0, f0
    stfs f4, 0x8(r1)
    stfs f1, 0xaf0(r31)
    lfs f1, 0x4(r5)
    stfs f3, 0xc(r1)
    stfs f1, 0xaf4(r31)
    lfs f1, 0x8(r5)
    li r5, 0x1
    stfs f2, 0x10(r1)
    stfs f1, 0xaf8(r31)
    stfs f0, 0x464(r31)
    stw r6, 0x64(r31)
    stw r4, 0x860(r31)
    lwz r6, 0x4(r4)
    li r4, 0x800
    addi r6, r6, 0x1
    stw r0, 0x58(r31)
    stw r6, 0x54(r31)
    bl TskSendMsgTOT
lbl_8011B468:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8011B47C() {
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
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8011B4B8
    lwz r0, 0x134(r30)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8011B608
lbl_8011B4B8:
    mr r3, r30
    bl fn_8011B63C
    cmpwi r3, 0x0
    beq lbl_8011B608
    mr r3, r30
    li r4, 0x0
    bl fn_8011B624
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
    lwz r0, 0x128(r30)
    clrrwi. r0, r0, 31
    beq lbl_8011B608
    lwz r0, 0x138(r30)
    rlwinm. r0, r0, 0, 4, 4
    bne lbl_8011B524
    li r0, 0xa
    stw r0, 0x870(r30)
lbl_8011B524:
    lwz r0, 0x138(r29)
    rlwinm. r0, r0, 0, 4, 4
    bne lbl_8011B538
    li r0, 0xa
    stw r0, 0x870(r29)
lbl_8011B538:
    lwz r3, 0x858(r30)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    li r4, -0x1
    xoris r0, r3, 0x8000
    lfd f1, lbl_8027A5F8(r2)
    stw r0, 0xc(r1)
    lfd f2, lbl_8027A620(r2)
    lfd f0, 0x8(r1)
    fsub f0, f0, f1
    fmul f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    bl fn_8001E990
    lfs f1, lbl_8027A5D4(r2)
    li r3, 0x2
    fmr f2, f1
    fmr f3, f1
    bl fn_800878EC
    lfs f1, lbl_8027A628(r2)
    li r3, 0x3
    lfs f3, lbl_8027A5D4(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A62C(r2)
    li r3, 0x0
    lfs f3, lbl_8027A5D4(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A630(r2)
    li r3, 0x1
    lfs f3, lbl_8027A5D4(r2)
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
    lfs f1, lbl_8027A5D4(r2)
    mr r3, r29
    mr r4, r31
    li r5, 0x14
    fmr f2, f1
    bl fn_801130D0
lbl_8011B608:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8011B624() {
    nofralloc
    lwz r0, 0x4(r3)
    lis r3, lbl_80243A20@ha
    addi r3, r3, lbl_80243A20@l
    slwi r0, r0, 2
    stwx r4, r3, r0
    blr
}

asm void fn_8011B63C() {
    nofralloc
    lwz r0, 0x4(r3)
    lis r3, lbl_80243A20@ha
    addi r3, r3, lbl_80243A20@l
    slwi r0, r0, 2
    lwzx r3, r3, r0
    blr
}

asm void fn_8011B654() {
    nofralloc
    li r0, 0x1
    lis r3, lbl_80243A20@ha
    stwu r0, lbl_80243A20@l(r3)
    stw r0, 0x4(r3)
    stw r0, 0x8(r3)
    stw r0, 0xc(r3)
    stw r0, 0x10(r3)
    stw r0, 0x14(r3)
    stw r0, 0x18(r3)
    stw r0, 0x1c(r3)
    stw r0, 0x20(r3)
    stw r0, 0x24(r3)
    stw r0, 0x28(r3)
    stw r0, 0x2c(r3)
    blr
}

asm void fn_8011B690() {
    nofralloc
    lwz r0, lbl_802773F0(r13)
    cmpwi r0, 0x1
    bnelr
    li r0, 0x0
    stw r0, lbl_802773F0(r13)
    blr
}

asm void fn_8011B6A8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_802773F0(r13)
    cmpwi r0, 0x0
    bne lbl_8011B6CC
    bl fn_8011B654
    li r0, 0x1
    stw r0, lbl_802773F0(r13)
lbl_8011B6CC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011B6DC() {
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
    beq lbl_8011B72C
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r7, r0
    b lbl_8011B73C
lbl_8011B72C:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    subf r7, r3, r0
lbl_8011B73C:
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
    lfd f3, lbl_8027A640(r2)
    stw r5, 0x8(r1)
    srawi r7, r0, 2
    lfd f1, 0x10(r1)
    addi r0, r7, 0x1000
    stw r6, 0xc(r1)
    rlwinm r6, r7, 2, 16, 29
    rlwinm r7, r0, 2, 16, 29
    lfs f4, lbl_8027A638(r2)
    lfd f0, 0x8(r1)
    li r0, 0x2
    lwz r9, lbl_8027703C(r13)
    li r3, 0x10
    fsubs f2, f0, f3
    lfs f0, lbl_8027A63C(r2)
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

asm void fn_8011B820() {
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

asm void fn_8011B8A4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r3, 0x110(r4)
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8011B8DC
    lis r3, lbl_8022342C@ha
    li r0, 0x1
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x64(r3)
    b lbl_8011B8EC
lbl_8011B8DC:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x64(r3)
lbl_8011B8EC:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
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

asm void fn_8011B928() {
    nofralloc
    blr
}

asm void fn_8011B92C() {
    nofralloc
    blr
}

asm void fn_8011B930() {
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
    stfs f0, 0xae8(r4)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8011B9B4
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_8011B9C4
lbl_8011B9B4:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_8011B9C4:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027A650(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027A648(r2)
    addi r6, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x3
    lfs f0, lbl_8027A64C(r2)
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
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x10
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011BA60() {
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

asm void fn_8011BAB0() {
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
    lfd f3, lbl_8027A658(r2)
    addi r7, r4, lbl_8022342C@l
    li r0, 0x1
    stw r3, 0x864(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    lfs f2, 0xc(r31)
    lfs f1, 0x8(r31)
    lfs f0, 0x4(r31)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0xaf8(r7)
    stfs f0, 0xaf0(r7)
    stfs f1, 0xaf4(r7)
    lwz r6, 0x10(r31)
    slwi r6, r6, 4
    stw r30, 0x860(r7)
    stw r6, 0x64(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x14
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011BB64() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x34(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r5
    stw r29, 0x24(r1)
    mr r29, r4
    lwz r0, 0x10(r5)
    cmpwi r0, 0x2
    stw r0, 0x64(r3)
    beq lbl_8011BC64
    lwz r31, 0x954(r29)
    cmplwi r31, 0x0
    bne lbl_8011BBAC
    lwz r31, 0x40(r29)
lbl_8011BBAC:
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
    beq lbl_8011BBF4
    neg r6, r6
lbl_8011BBF4:
    lwz r3, 0x8(r30)
    lis r4, 0x4330
    lis r5, 0x1
    slwi r0, r6, 4
    slwi r6, r3, 4
    lis r3, lbl_8022342C@ha
    addi r5, r5, -0x8000
    xoris r0, r0, 0x8000
    subf r5, r6, r5
    stw r4, 0x8(r1)
    xoris r5, r5, 0x8000
    lfd f3, lbl_8027A650(r2)
    stw r5, 0xc(r1)
    addi r3, r3, lbl_8022342C@l
    lfs f0, lbl_8027A64C(r2)
    lfd f1, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f1, f3
    lfs f4, lbl_8027A660(r2)
    stw r4, 0x10(r1)
    lfd f1, 0x10(r1)
    fmuls f2, f4, f2
    stfs f0, 0xb08(r3)
    fsubs f0, f1, f3
    stfs f2, 0xb00(r3)
    fmuls f0, f4, f0
    stfs f0, 0xb04(r3)
    b lbl_8011BD18
lbl_8011BC64:
    lwz r3, 0x114(r29)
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
    lwz r3, 0x114(r29)
    lwz r6, 0x4(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8011BCAC
    neg r6, r6
lbl_8011BCAC:
    lwz r3, 0x8(r30)
    lis r4, 0x4330
    lis r5, 0x1
    slwi r0, r6, 4
    slwi r6, r3, 4
    lis r3, lbl_8022342C@ha
    addi r5, r5, -0x8000
    xoris r0, r0, 0x8000
    subf r5, r6, r5
    stw r4, 0x10(r1)
    xoris r5, r5, 0x8000
    lfd f3, lbl_8027A650(r2)
    stw r5, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    lfs f0, lbl_8027A64C(r2)
    lfd f1, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f2, f1, f3
    lfs f4, lbl_8027A660(r2)
    stw r4, 0x8(r1)
    lfd f1, 0x8(r1)
    fmuls f2, f4, f2
    stfs f0, 0xb08(r3)
    fsubs f0, f1, f3
    stfs f2, 0xb00(r3)
    fmuls f0, f4, f0
    stfs f0, 0xb04(r3)
lbl_8011BD18:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r29, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r31, 0x864(r6)
    stw r0, 0x58(r6)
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

asm void fn_8011BD60() {
    nofralloc
    blr
}

asm void fn_8011BD64() {
    nofralloc
    blr
}

asm void fn_8011BD68() {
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
    bne lbl_8011BD9C
    lwz r7, 0x40(r4)
lbl_8011BD9C:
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
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011BDDC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r8, r4
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    beq lbl_8011BE18
    bge lbl_8011BE28
    cmpwi r0, 0x0
    bge lbl_8011BE10
    b lbl_8011BE28
lbl_8011BE10:
    mr r7, r8
    b lbl_8011BE28
lbl_8011BE18:
    lwz r7, 0x954(r8)
    cmplwi r7, 0x0
    bne lbl_8011BE28
    lwz r7, 0x40(r8)
lbl_8011BE28:
    lis r3, lbl_8022342C@ha
    lwz r4, 0x4(r31)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x2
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

asm void fn_8011BE70() {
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
    lfd f3, lbl_8027A668(r2)
    addi r6, r4, lbl_8022342C@l
    li r0, 0x1
    stw r3, 0x864(r6)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    lfs f2, 0xc(r31)
    lfs f1, 0x8(r31)
    lfs f0, 0x4(r31)
    fmul f2, f3, f2
    fmul f1, f3, f1
    stw r30, 0x860(r6)
    fmul f0, f3, f0
    stw r0, 0x58(r6)
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0xaf8(r6)
    stfs f0, 0xaf0(r6)
    stfs f1, 0xaf4(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x10
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011BF18() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r7, r3, lbl_8022342C@l
    li r0, 0x0
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r7)
    li r4, 0x800
    lwz r6, 0x0(r31)
    stw r6, 0x60(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011BF70() {
    nofralloc
    blr
}

asm void fn_8011BF74() {
    nofralloc
    blr
}

asm void fn_8011BF78() {
    nofralloc
    blr
}

asm void fn_8011BF7C() {
    nofralloc
    blr
}

asm void fn_8011BF80() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x24(r31)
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

asm void fn_8011BFC0() {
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
    stfd f28, 0x150(r1)
    psq_st f28, 0x158(r1), 0, 0
    stfd f27, 0x140(r1)
    psq_st f27, 0x148(r1), 0, 0
    stfd f26, 0x130(r1)
    psq_st f26, 0x138(r1), 0, 0
    stmw r21, 0x104(r1)
    lwz r23, 0x3c(r4)
    addi r30, r1, 0xa4
    lfs f31, lbl_8027A678(r2)
    addi r29, r1, 0xb0
    addi r28, r1, 0xbc
    addi r27, r1, 0x74
    addi r26, r1, 0x80
    addi r25, r1, 0x8c
    lis r31, 0xcc01
    b lbl_8011C2F8
lbl_8011C028:
    lfs f2, 0x8(r3)
    lfs f1, 0x4(r3)
    fneg f3, f2
    fneg f0, f1
    stfs f2, 0x9c(r1)
    stfs f31, 0xa0(r1)
    stfs f0, 0x98(r1)
    stfs f1, 0x0(r30)
    stfs f2, 0xa8(r1)
    stfs f31, 0xac(r1)
    stfs f1, 0x0(r29)
    stfs f3, 0xb4(r1)
    stfs f31, 0xb8(r1)
    stfs f0, 0x0(r28)
    stfs f3, 0xc0(r1)
    stfs f31, 0xc4(r1)
    lwz r22, 0x70(r3)
    b lbl_8011C2E8
lbl_8011C070:
    addi r3, r1, 0x38
    bl PSMTXIdentity
    addi r3, r24, 0x30
    bl fn_80042254
    neg r3, r3
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, 0x2
    li r4, 0x79
    srawi r5, r0, 2
    addi r3, r1, 0x8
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
    addi r3, r1, 0x38
    addi r4, r1, 0x98
    addi r5, r1, 0x68
    bl PSMTXMultVec
    mr r4, r30
    mr r5, r27
    addi r3, r1, 0x38
    bl PSMTXMultVec
    mr r4, r29
    mr r5, r26
    addi r3, r1, 0x38
    bl PSMTXMultVec
    mr r4, r28
    mr r5, r25
    addi r3, r1, 0x38
    bl PSMTXMultVec
    lfs f9, 0x4c(r24)
    li r3, 0x80
    lfs f2, 0x68(r1)
    li r4, 0x0
    lfs f1, 0x6c(r1)
    li r5, 0x4
    lfs f0, 0x70(r1)
    fmuls f26, f2, f9
    lfs f8, 0x48(r24)
    fmuls f27, f1, f9
    lfs f1, 0x0(r27)
    fmuls f28, f0, f9
    lfs f0, 0x78(r1)
    lfs f2, 0x7c(r1)
    fmuls f29, f1, f9
    lfs f1, 0x0(r26)
    fmuls f7, f0, f9
    lfs f0, 0x84(r1)
    fmuls f6, f2, f9
    lfs f3, 0x88(r1)
    lfs f2, 0x0(r25)
    fmuls f5, f1, f9
    lfs f1, 0x90(r1)
    fmuls f4, f0, f9
    lfs f0, 0x94(r1)
    fmuls f30, f3, f9
    fmuls f13, f2, f9
    fmuls f12, f1, f9
    stfs f26, 0x68(r1)
    fmuls f11, f0, f9
    fctiwz f0, f8
    stfs f27, 0x6c(r1)
    stfs f28, 0x70(r1)
    stfd f0, 0xf8(r1)
    stfs f29, 0x0(r27)
    lwz r21, 0xfc(r1)
    stfs f7, 0x78(r1)
    stfs f6, 0x7c(r1)
    stfs f5, 0x0(r26)
    stfs f4, 0x84(r1)
    stfs f30, 0x88(r1)
    stfs f13, 0x0(r25)
    stfs f12, 0x90(r1)
    stfs f11, 0x94(r1)
    lfs f10, 0x30(r24)
    lfs f9, 0x34(r24)
    lfs f8, 0x38(r24)
    fadds f3, f10, f26
    fadds f2, f9, f27
    fadds f1, f8, f28
    fadds f0, f10, f29
    stfs f3, 0xc8(r1)
    fadds f7, f9, f7
    fadds f6, f8, f6
    stfs f2, 0xcc(r1)
    fadds f5, f10, f5
    fadds f4, f9, f4
    stfs f1, 0xd0(r1)
    fadds f3, f8, f30
    fadds f2, f10, f13
    stfs f0, 0xd4(r1)
    fadds f1, f9, f12
    fadds f0, f8, f11
    stfs f7, 0xd8(r1)
    stfs f6, 0xdc(r1)
    stfs f5, 0xe0(r1)
    stfs f4, 0xe4(r1)
    stfs f3, 0xe8(r1)
    stfs f2, 0xec(r1)
    stfs f1, 0xf0(r1)
    stfs f0, 0xf4(r1)
    bl GXBegin
    lfs f0, 0xc8(r1)
    li r6, 0xff
    lfs f1, 0xcc(r1)
    li r5, 0x0
    stfs f0, -0x8000(r31)
    li r4, 0x1
    lfs f0, 0xd0(r1)
    li r3, 0x2
    stfs f1, -0x8000(r31)
    li r0, 0x3
    lfs f1, 0xd4(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0xd8(r1)
    stb r6, -0x8000(r31)
    lfs f6, 0xdc(r1)
    stb r6, -0x8000(r31)
    lfs f5, 0xe0(r1)
    stb r6, -0x8000(r31)
    lfs f4, 0xe4(r1)
    stb r21, -0x8000(r31)
    lfs f3, 0xe8(r1)
    stb r5, -0x8000(r31)
    lfs f2, 0xec(r1)
    stfs f1, -0x8000(r31)
    lfs f1, 0xf0(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0xf4(r1)
    stfs f6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r21, -0x8000(r31)
    stb r4, -0x8000(r31)
    stfs f5, -0x8000(r31)
    stfs f4, -0x8000(r31)
    stfs f3, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r21, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f0, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r21, -0x8000(r31)
    stb r0, -0x8000(r31)
    lwz r22, 0x8(r22)
lbl_8011C2E8:
    lwz r24, 0x0(r22)
    cmplwi r24, 0x1
    bne lbl_8011C070
    lwz r23, 0x8(r23)
lbl_8011C2F8:
    lwz r3, 0x0(r23)
    cmplwi r3, 0x1
    bne lbl_8011C028
    psq_l f31, 0x188(r1), 0, 0
    lfd f31, 0x180(r1)
    psq_l f30, 0x178(r1), 0, 0
    lfd f30, 0x170(r1)
    psq_l f29, 0x168(r1), 0, 0
    lfd f29, 0x160(r1)
    psq_l f28, 0x158(r1), 0, 0
    lfd f28, 0x150(r1)
    psq_l f27, 0x148(r1), 0, 0
    lfd f27, 0x140(r1)
    psq_l f26, 0x138(r1), 0, 0
    lfd f26, 0x130(r1)
    lmw r21, 0x104(r1)
    lwz r0, 0x194(r1)
    mtlr r0
    addi r1, r1, 0x190
    blr
}

asm void fn_8011C348() {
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
    lwz r0, lbl_8027A670(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A674(r2)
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
    bl GXSetNumTevStages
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

asm void fn_8011C548() {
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
    bne lbl_8011C644
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_8011C644
    cmpwi r0, 0xf8
    blt lbl_8011C58C
    b lbl_8011C644
lbl_8011C58C:
    lwz r4, 0xc(r31)
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bgt lbl_8011C644
    mr r4, r31
    bl fn_8011C348
    lis r4, lbl_80204CC8@ha
    li r3, 0xd
    addi r4, r4, lbl_80204CC8@l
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
    bl fn_8011BFC0
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8011C644:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011C65C() {
    nofralloc
    cmplwi r4, 0x0
    bne lbl_8011C710
    lwz r9, 0x60(r3)
    addi r4, r3, 0x64
    b lbl_8011C6B4
lbl_8011C670:
    lwz r7, 0x10(r8)
    addi r6, r8, 0x18
    lwz r5, 0x14(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r7, 0x28(r8)
    lwz r5, 0x2c(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x6c(r3)
    stw r6, 0x4(r5)
    stw r8, 0x18(r8)
    stw r4, 0x1c(r8)
    lwz r0, 0x6c(r3)
    stw r0, 0x20(r8)
    stw r6, 0x6c(r3)
    lwz r9, 0x8(r9)
lbl_8011C6B4:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_8011C670
    lwz r9, 0x3c(r3)
    addi r4, r3, 0x40
    b lbl_8011C700
lbl_8011C6CC:
    lwz r7, 0x54(r8)
    addi r6, r8, 0x5c
    lwz r5, 0x58(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x48(r3)
    stw r6, 0x4(r5)
    stw r8, 0x5c(r8)
    stw r4, 0x60(r8)
    lwz r0, 0x48(r3)
    stw r0, 0x64(r8)
    stw r6, 0x48(r3)
    lwz r9, 0x8(r9)
lbl_8011C700:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_8011C6CC
    blr
lbl_8011C710:
    lwz r10, 0x70(r4)
    addi r5, r3, 0x64
    b lbl_8011C760
lbl_8011C71C:
    lwz r8, 0x28(r9)
    addi r7, r9, 0x18
    lwz r6, 0x2c(r9)
    stw r6, 0x8(r8)
    stw r8, 0x4(r6)
    lwz r8, 0x10(r9)
    lwz r6, 0x14(r9)
    stw r6, 0x8(r8)
    stw r8, 0x4(r6)
    lwz r6, 0x6c(r3)
    stw r7, 0x4(r6)
    stw r9, 0x18(r9)
    stw r5, 0x1c(r9)
    lwz r0, 0x6c(r3)
    stw r0, 0x20(r9)
    stw r7, 0x6c(r3)
    lwz r10, 0x8(r10)
lbl_8011C760:
    lwz r9, 0x0(r10)
    cmplwi r9, 0x1
    bne lbl_8011C71C
    lwz r7, 0x54(r4)
    addi r6, r4, 0x5c
    lwz r5, 0x58(r4)
    addi r0, r3, 0x40
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x48(r3)
    stw r6, 0x4(r5)
    stw r4, 0x5c(r4)
    stw r0, 0x60(r4)
    lwz r0, 0x48(r3)
    stw r0, 0x64(r4)
    stw r6, 0x48(r3)
    blr
}

asm void fn_8011C7A4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    li r27, 0x0
    lwz r30, 0x3c(r3)
    b lbl_8011C850
lbl_8011C7C4:
    lwz r29, 0x70(r31)
    li r28, 0x0
    b lbl_8011C7FC
lbl_8011C7D0:
    lwz r3, 0x54(r4)
    addi r3, r3, 0x1
    stw r3, 0x54(r4)
    lwz r0, 0x50(r4)
    cmpw r3, r0
    ble lbl_8011C7F4
    addi r3, r4, 0x48
    addi r4, r4, 0x58
    bl fn_800E36AC
lbl_8011C7F4:
    lwz r29, 0x8(r29)
    addi r28, r28, 0x1
lbl_8011C7FC:
    lwz r4, 0x0(r29)
    cmplwi r4, 0x1
    bne lbl_8011C7D0
    cmpwi r28, 0x0
    bne lbl_8011C848
    lwz r5, 0x54(r31)
    addi r4, r31, 0x5c
    lwz r3, 0x58(r31)
    addi r0, r26, 0x40
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x48(r26)
    stw r4, 0x4(r3)
    stw r31, 0x5c(r31)
    stw r0, 0x60(r31)
    lwz r0, 0x48(r26)
    stw r0, 0x64(r31)
    stw r4, 0x48(r26)
    b lbl_8011C84C
lbl_8011C848:
    addi r27, r27, 0x1
lbl_8011C84C:
    lwz r30, 0x8(r30)
lbl_8011C850:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_8011C7C4
    mr r3, r27
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011C874() {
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
    stfd f25, 0x60(r1)
    psq_st f25, 0x68(r1), 0, 0
    stfd f24, 0x50(r1)
    psq_st f24, 0x58(r1), 0, 0
    stmw r22, 0x28(r1)
    mr r23, r3
    lwz r26, 0x3c(r3)
    b lbl_8011CAE8
lbl_8011C8D0:
    lwz r0, 0xc(r28)
    cmpwi r0, 0x0
    ble lbl_8011CAE4
    lhz r3, 0x10(r28)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    li r24, 0x0
    lfd f1, lbl_8027A688(r2)
    stw r3, 0xc(r1)
    lfs f2, lbl_8027A67C(r2)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fdivs f28, f2, f0
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r29, 0x4330
    stw r0, 0x14(r1)
    addi r30, r23, 0x58
    lfd f30, lbl_8027A690(r2)
    addi r31, r28, 0x68
    stw r29, 0x10(r1)
    lfs f31, lbl_8027A680(r2)
    lfd f0, 0x10(r1)
    lwz r25, 0x6c(r23)
    fsubs f0, f0, f30
    lfs f26, lbl_8027A678(r2)
    lfs f27, lbl_8027A684(r2)
    fmuls f0, f28, f0
    fdivs f29, f0, f31
    b lbl_8011CACC
lbl_8011C948:
    lwz r6, 0x1c(r27)
    addi r5, r27, 0xc
    lwz r3, 0x20(r27)
    addi r4, r27, 0x24
    stw r3, 0x8(r6)
    stw r6, 0x4(r3)
    lwz r3, 0x60(r23)
    stw r5, 0x4(r3)
    stw r27, 0xc(r27)
    stw r30, 0x10(r27)
    lwz r0, 0x60(r23)
    stw r0, 0x14(r27)
    stw r5, 0x60(r23)
    lwz r3, 0x70(r28)
    stw r4, 0x4(r3)
    stw r27, 0x24(r27)
    stw r31, 0x28(r27)
    lwz r0, 0x70(r28)
    stw r0, 0x2c(r27)
    stw r4, 0x70(r28)
    lfs f25, 0x2c(r28)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x30(r28)
    stw r0, 0x14(r1)
    fmr f1, f29
    fsubs f0, f0, f25
    stw r29, 0x10(r1)
    lfd f2, 0x10(r1)
    fsubs f2, f2, f30
    fmuls f0, f0, f2
    fdivs f0, f0, f31
    fadds f24, f25, f0
    bl sin
    fmul f25, f24, f1
    fmr f1, f29
    bl cos
    fmsub f2, f24, f1, f25
    lfs f0, 0x34(r28)
    fmr f1, f29
    fadd f0, f0, f2
    frsp f0, f0
    stfs f0, 0x30(r27)
    lfs f2, 0x8(r28)
    lfs f0, 0x38(r28)
    fadds f0, f2, f0
    stfs f0, 0x34(r27)
    bl cos
    fmul f25, f24, f1
    fmr f1, f29
    bl sin
    fmadd f1, f24, f1, f25
    lfs f0, 0x3c(r28)
    li r0, 0x0
    fadds f29, f29, f28
    fadd f0, f0, f1
    frsp f0, f0
    stfs f0, 0x38(r27)
    stfs f26, 0x48(r27)
    stfs f27, 0x4c(r27)
    stw r0, 0x54(r27)
    lwz r22, 0x14(r28)
    bl HSD_Rand
    lwz r0, 0x18(r28)
    clrlwi r3, r3, 16
    subf r0, r22, r0
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    add r0, r22, r0
    stw r0, 0x50(r27)
    lfs f25, 0x24(r28)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lfs f0, 0x28(r28)
    xoris r0, r0, 0x8000
    stw r29, 0x8(r1)
    fsubs f0, f0, f25
    lfs f1, 0x1c(r28)
    stw r0, 0xc(r1)
    addi r3, r27, 0x58
    lfs f2, 0x20(r28)
    li r4, 0x2
    lfd f3, 0x8(r1)
    fsubs f3, f3, f30
    fmuls f0, f0, f3
    fdivs f0, f0, f31
    fadds f0, f25, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r5, 0x1c(r1)
    bl fn_800E3888
    lhz r0, 0x10(r28)
    addi r24, r24, 0x1
    cmpw r24, r0
    bge lbl_8011CAD8
    lwz r25, 0x8(r25)
lbl_8011CACC:
    lwz r27, 0x0(r25)
    cmplwi r27, 0x1
    bne lbl_8011C948
lbl_8011CAD8:
    lwz r3, 0xc(r28)
    subi r0, r3, 0x1
    stw r0, 0xc(r28)
lbl_8011CAE4:
    lwz r26, 0x8(r26)
lbl_8011CAE8:
    lwz r28, 0x0(r26)
    cmplwi r28, 0x1
    bne lbl_8011C8D0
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
    psq_l f25, 0x68(r1), 0, 0
    lfd f25, 0x60(r1)
    psq_l f24, 0x58(r1), 0, 0
    lfd f24, 0x50(r1)
    lmw r22, 0x28(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_8011CB48() {
    nofralloc
    stwu r1, -0x30(r1)
    lwz r5, 0x48(r3)
    b lbl_8011CCAC
lbl_8011CB54:
    lwz r8, 0x60(r9)
    lis r0, 0x4330
    lwz r6, 0x64(r9)
    addi r7, r9, 0x50
    addi r5, r3, 0x34
    lfd f3, lbl_8027A698(r2)
    stw r6, 0x8(r8)
    lfd f2, lbl_8027A6A0(r2)
    stw r8, 0x4(r6)
    lfd f1, lbl_8027A690(r2)
    lwz r6, 0x3c(r3)
    stw r0, 0x8(r1)
    stw r7, 0x4(r6)
    stw r9, 0x50(r9)
    stw r5, 0x54(r9)
    lwz r5, 0x3c(r3)
    stw r0, 0x10(r1)
    stw r5, 0x58(r9)
    stw r7, 0x3c(r3)
    lwz r3, 0x0(r4)
    stw r0, 0x18(r1)
    stb r3, 0x0(r9)
    lfs f0, 0x4(r4)
    stw r0, 0x20(r1)
    fmul f0, f3, f0
    fmul f0, f0, f2
    frsp f0, f0
    stfs f0, 0x4(r9)
    lfs f0, 0x8(r4)
    fmul f0, f3, f0
    fmul f0, f0, f2
    frsp f0, f0
    stfs f0, 0x8(r9)
    lwz r0, 0xc(r4)
    stw r0, 0xc(r9)
    lwz r0, 0x10(r4)
    sth r0, 0x10(r9)
    lwz r0, 0x14(r4)
    stw r0, 0x14(r9)
    lwz r0, 0x18(r4)
    stw r0, 0x18(r9)
    lwz r0, 0x1c(r4)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    stfs f0, 0x1c(r9)
    lwz r0, 0x20(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    stfs f0, 0x20(r9)
    lwz r0, 0x24(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x24(r9)
    lwz r0, 0x28(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0x28(r9)
    lfs f0, 0x2c(r4)
    fmul f0, f3, f0
    frsp f0, f0
    stfs f0, 0x2c(r9)
    lfs f0, 0x30(r4)
    fmul f0, f3, f0
    frsp f0, f0
    stfs f0, 0x30(r9)
    lfs f0, 0x34(r4)
    lfs f1, 0x38(r4)
    fmul f0, f3, f0
    lfs f2, 0x3c(r4)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x34(r9)
    stfs f1, 0x38(r9)
    stfs f2, 0x3c(r9)
    b lbl_8011CCB8
lbl_8011CCAC:
    lwz r9, 0x0(r5)
    cmplwi r9, 0x1
    bne lbl_8011CB54
lbl_8011CCB8:
    addi r1, r1, 0x30
    blr
}

asm void fn_8011CCC0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    li r30, 0x0
    beq lbl_8011CDC0
    clrlwi. r0, r4, 31
    beq lbl_8011CCFC
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_8011CEB4
lbl_8011CCFC:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8011CDB8
    lis r4, lbl_8022342C@ha
    addi r5, r4, lbl_8022342C@l
    lwz r6, 0x58(r5)
    cmpwi r6, 0x3e9
    bne lbl_8011CD4C
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8011CD3C
    li r4, 0x0
    bl fn_8011C65C
    li r0, 0xf8
    li r3, 0x0
    stw r0, 0x4(r31)
    b lbl_8011CEB4
lbl_8011CD3C:
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_8011CEB4
lbl_8011CD4C:
    lwz r4, 0x54(r5)
    lwz r0, 0x18(r31)
    cmpw r4, r0
    bne lbl_8011CDB8
    lwz r0, 0x14(r31)
    cmpw r6, r0
    bne lbl_8011CDB8
    lwz r0, 0x64(r5)
    cmpwi r0, 0x1
    beq lbl_8011CD9C
    bge lbl_8011CDB0
    cmpwi r0, 0x0
    bge lbl_8011CD84
    b lbl_8011CDB0
lbl_8011CD84:
    lwz r4, 0x864(r5)
    bl fn_8011CB48
    li r0, 0x1
    stw r0, 0x4(r31)
    bl TskReciveMsg
    b lbl_8011CDB0
lbl_8011CD9C:
    li r4, 0x0
    bl fn_8011C65C
    li r0, 0xf8
    stw r0, 0x4(r31)
    bl TskReciveMsg
lbl_8011CDB0:
    li r3, 0x0
    b lbl_8011CEB4
lbl_8011CDB8:
    li r3, 0x0
    b lbl_8011CEB4
lbl_8011CDC0:
    lwz r4, 0x4(r31)
    cmpwi r4, 0xf0
    bge lbl_8011CDD8
    cmpwi r4, 0x0
    beq lbl_8011CE28
    b lbl_8011CDE4
lbl_8011CDD8:
    cmpwi r4, 0xf2
    bge lbl_8011CDE4
    b lbl_8011CE28
lbl_8011CDE4:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_8011CDFC
    li r3, 0x0
    b lbl_8011CEB4
lbl_8011CDFC:
    lwz r3, 0xc(r31)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_8011CE14
    li r3, 0x0
    b lbl_8011CEB4
lbl_8011CE14:
    lwz r0, 0x86c(r3)
    cmpwi r0, 0x0
    ble lbl_8011CE28
    li r3, 0x0
    b lbl_8011CEB4
lbl_8011CE28:
    cmpwi r4, 0xf0
    beq lbl_8011CE94
    bge lbl_8011CE4C
    cmpwi r4, 0x1
    beq lbl_8011CE70
    bge lbl_8011CEB0
    cmpwi r4, 0x0
    bge lbl_8011CE64
    b lbl_8011CEB0
lbl_8011CE4C:
    cmpwi r4, 0xf8
    beq lbl_8011CEB0
    bge lbl_8011CEB0
    cmpwi r4, 0xf2
    bge lbl_8011CEB0
    b lbl_8011CE9C
lbl_8011CE64:
    li r0, 0xf8
    stw r0, 0x4(r31)
    b lbl_8011CEB0
lbl_8011CE70:
    mr r3, r31
    bl fn_8011C874
    mr r3, r31
    bl fn_8011C7A4
    cmpwi r3, 0x0
    bne lbl_8011CEB0
    li r0, 0xf8
    stw r0, 0x4(r31)
    b lbl_8011CEB0
lbl_8011CE94:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_8011CE9C:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_8011CEB0:
    mr r3, r30
lbl_8011CEB4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011CECC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802233A8@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    addi r3, r5, lbl_802233A8@l
    mr r28, r4
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_8011CF00
    li r3, 0x0
    b lbl_8011D164
lbl_8011CF00:
    cmplwi r27, 0x0
    bne lbl_8011CF10
    li r3, 0x0
    b lbl_8011D164
lbl_8011CF10:
    lis r3, lbl_80204CE8@ha
    li r4, 0x808
    addi r3, r3, lbl_80204CE8@l
    bl fn_800710B0
    mr. r31, r3
    bne lbl_8011CF30
    li r3, 0x0
    b lbl_8011D164
lbl_8011CF30:
    lis r4, fn_8011CCC0@ha
    li r3, 0x10
    addi r4, r4, fn_8011CCC0@l
    li r5, 0x70
    bl fn_80015004
    mr. r29, r3
    bne lbl_8011CF54
    li r3, 0x0
    b lbl_8011D164
lbl_8011CF54:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_8011C548@ha
    li r5, 0x19
    addi r4, r4, fn_8011C548@l
    mr r30, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_8011BF80@ha
    mr r3, r30
    addi r5, r4, fn_8011BF80@l
    mr r6, r29
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r29
    li r4, 0x0
    li r5, 0x70
    bl memset
    li r10, 0x1
    lis r3, lbl_80222BA8@ha
    stw r10, 0x28(r29)
    addi r0, r29, 0x28
    addi r9, r29, 0x34
    addi r8, r29, 0x40
    stw r0, 0x2c(r29)
    addi r7, r29, 0x4c
    addi r6, r29, 0x58
    addi r5, r29, 0x64
    stw r0, 0x30(r29)
    li r4, 0x481
    li r0, 0x0
    addi r3, r3, lbl_80222BA8@l
    stw r10, 0x34(r29)
    stw r9, 0x38(r29)
    stw r9, 0x3c(r29)
    stw r10, 0x40(r29)
    stw r8, 0x44(r29)
    stw r8, 0x48(r29)
    stw r10, 0x4c(r29)
    stw r7, 0x50(r29)
    stw r7, 0x54(r29)
    stw r10, 0x58(r29)
    stw r6, 0x5c(r29)
    stw r6, 0x60(r29)
    stw r10, 0x64(r29)
    stw r5, 0x68(r29)
    stw r5, 0x6c(r29)
    lwz r5, 0x0(r28)
    stw r5, 0x0(r29)
    stw r4, 0x14(r29)
    stw r0, 0x4(r29)
    stw r27, 0xc(r29)
    lwz r4, 0x4(r27)
    addi r0, r4, 0x1
    stw r0, 0x18(r29)
    stw r30, 0x8(r29)
    stw r31, 0x10(r29)
    lwz r0, 0x4(r28)
    stw r0, 0x1c(r29)
    lwz r0, 0x8(r28)
    stw r0, 0x20(r29)
    lwz r4, 0x20(r29)
    lwz r0, 0x1c(r29)
    mulli r4, r4, 0x74
    mulli r0, r0, 0x68
    add r27, r4, r0
    mr r4, r27
    bl M_Alloc_Full
    mr r5, r27
    mr r30, r3
    li r4, 0x0
    bl memset
    stw r30, 0x24(r29)
    addi r6, r29, 0x28
    addi r3, r29, 0x40
    li r8, 0x0
    b lbl_8011D0F4
lbl_8011D094:
    li r4, 0x1
    addi r0, r30, 0x68
    stw r4, 0x68(r30)
    addi r7, r30, 0x44
    addi r5, r30, 0x5c
    addi r8, r8, 0x1
    stw r0, 0x6c(r30)
    stw r0, 0x70(r30)
    lwz r4, 0x30(r29)
    stw r7, 0x4(r4)
    stw r30, 0x44(r30)
    stw r6, 0x48(r30)
    lwz r0, 0x30(r29)
    stw r0, 0x4c(r30)
    stw r7, 0x30(r29)
    lwz r4, 0x48(r29)
    stw r5, 0x4(r4)
    stw r30, 0x5c(r30)
    stw r3, 0x60(r30)
    lwz r0, 0x48(r29)
    stw r0, 0x64(r30)
    stw r5, 0x48(r29)
    stw r29, 0x40(r30)
    addi r30, r30, 0x74
lbl_8011D0F4:
    lwz r0, 0x20(r29)
    cmpw r8, r0
    blt lbl_8011D094
    addi r6, r29, 0x4c
    addi r3, r29, 0x64
    li r7, 0x0
    b lbl_8011D154
lbl_8011D110:
    lwz r4, 0x54(r29)
    addi r5, r30, 0x18
    addi r7, r7, 0x1
    stw r30, 0x4(r4)
    stw r30, 0x0(r30)
    stw r6, 0x4(r30)
    lwz r0, 0x54(r29)
    stw r0, 0x8(r30)
    stw r30, 0x54(r29)
    lwz r4, 0x6c(r29)
    stw r5, 0x4(r4)
    stw r30, 0x18(r30)
    stw r3, 0x1c(r30)
    lwz r0, 0x6c(r29)
    stw r0, 0x20(r30)
    addi r30, r30, 0x68
    stw r5, 0x6c(r29)
lbl_8011D154:
    lwz r0, 0x1c(r29)
    cmpw r7, r0
    blt lbl_8011D110
    mr r3, r29
lbl_8011D164:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011D178() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x4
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

asm void fn_8011D1C8() {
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
    beq lbl_8011D238
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_8011D248
lbl_8011D238:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_8011D248:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027A690(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027A6A8(r2)
    addi r6, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x3
    lfs f0, lbl_8027A678(r2)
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
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r6)
    lfs f0, 0x10(r31)
    stfs f0, 0xae0(r6)
    lfs f0, 0x14(r31)
    stfs f0, 0xae4(r6)
    lfs f0, 0x18(r31)
    stfs f0, 0xae8(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x1c
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011D2FC() {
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
    beq lbl_8011D36C
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r7, r0
    b lbl_8011D37C
lbl_8011D36C:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r7, r3, r0
lbl_8011D37C:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    xoris r3, r7, 0x8000
    lis r4, lbl_8022342C@ha
    slwi r6, r0, 4
    stw r3, 0x14(r1)
    subi r6, r6, 0x4000
    addi r11, r4, lbl_8022342C@l
    xoris r6, r6, 0x8000
    stw r5, 0x10(r1)
    addi r0, r7, 0x2
    lfd f3, lbl_8027A690(r2)
    stw r5, 0x8(r1)
    srawi r7, r0, 2
    lfd f1, 0x10(r1)
    li r9, 0x78
    stw r6, 0xc(r1)
    li r8, 0xb4
    lfs f4, lbl_8027A6AC(r2)
    rlwinm r6, r7, 2, 16, 29
    lfd f0, 0x8(r1)
    addi r0, r7, 0x1000
    rlwinm r7, r0, 2, 16, 29
    lwz r12, lbl_8027703C(r13)
    fsubs f2, f0, f3
    lfs f0, lbl_8027A678(r2)
    li r0, 0x2
    li r3, 0x10
    stfs f0, 0xaf8(r11)
    fsubs f0, f1, f3
    fmuls f2, f4, f2
    li r4, 0x800
    fmuls f0, f4, f0
    li r5, 0x1
    stfs f2, 0xaf0(r11)
    stfs f0, 0xaf4(r11)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r11)
    lwz r10, 0x10(r31)
    stw r10, 0x60(r11)
    lwz r10, 0x14(r31)
    stw r10, 0x64(r11)
    stw r9, 0x68(r11)
    stw r8, 0x6c(r11)
    lfsx f0, r12, r6
    lfs f3, 0x20(r31)
    lfsx f4, r12, r7
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x18(r31)
    fmuls f0, f3, f4
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    stfs f2, 0xae0(r11)
    lfs f1, 0x1c(r31)
    stfs f1, 0xae4(r11)
    stfs f0, 0xae8(r11)
    stw r0, 0x58(r11)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x24
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011D484() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    lis r3, lbl_80204C20@ha
    stw r0, 0xd4(r1)
    li r0, 0x15
    addi r3, r3, lbl_80204C20@l
    addi r6, r1, 0x4
    stw r31, 0xcc(r1)
    mr r31, r5
    subi r5, r3, 0x4
    stw r30, 0xc8(r1)
    mtctr r0
lbl_8011D4B4:
    lwz r3, 0x4(r5)
    lwzu r0, 0x8(r5)
    stw r3, 0x4(r6)
    stwu r0, 0x8(r6)
    bdnz lbl_8011D4B4
    lwz r30, 0x954(r4)
    cmplwi r30, 0x0
    bne lbl_8011D4D8
    lwz r30, 0x40(r4)
lbl_8011D4D8:
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    addi r3, r3, lbl_8022342C@l
    stw r4, 0x860(r3)
    lwz r3, 0x114(r30)
    lwz r5, 0x0(r31)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r6, r4, lbl_8022342C@l
    stfs f0, 0xae0(r6)
    addi r4, r1, 0x8
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r6)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r6)
    lwz r0, 0x1c(r30)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    stfs f0, 0xae4(r6)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8011D554
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r8, r0
    b lbl_8011D564
lbl_8011D554:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r8, r3, r0
lbl_8011D564:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    lis r4, lbl_8022342C@ha
    xoris r3, r8, 0x8000
    slwi r7, r0, 4
    stw r3, 0xbc(r1)
    subi r7, r7, 0x4000
    addi r10, r4, lbl_8022342C@l
    xoris r4, r7, 0x8000
    lfs f0, lbl_8027A678(r2)
    stw r4, 0xb4(r1)
    addi r0, r8, 0x2
    srawi r7, r0, 2
    lfd f3, lbl_8027A690(r2)
    stw r5, 0xb0(r1)
    addi r0, r7, 0x1000
    rlwinm r8, r0, 2, 16, 29
    lfs f4, lbl_8027A6AC(r2)
    lfd f1, 0xb0(r1)
    rlwinm r7, r7, 2, 16, 29
    stw r5, 0xb8(r1)
    li r0, 0x1
    fsubs f2, f1, f3
    lwz r11, lbl_8027703C(r13)
    lfd f1, 0xb8(r1)
    li r3, 0x10
    stfs f0, 0xaf8(r10)
    li r4, 0x800
    fsubs f0, f1, f3
    lfs f8, 0xae0(r6)
    fmuls f2, f4, f2
    lfs f3, 0xae4(r6)
    li r5, 0x1
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r10)
    lfs f2, 0xae8(r10)
    stfs f0, 0xaf4(r10)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r10)
    lwz r9, 0x10(r31)
    stw r9, 0x60(r10)
    lfsx f0, r11, r7
    lfs f5, 0x1c(r31)
    lfsx f6, r11, r8
    fneg f1, f0
    fmuls f4, f5, f0
    lfs f7, 0x14(r31)
    fmuls f0, f5, f6
    fmadds f4, f7, f6, f4
    fmadds f0, f7, f1, f0
    fadds f1, f8, f4
    fadds f0, f2, f0
    stfs f1, 0xae0(r6)
    lfs f1, 0x18(r31)
    fadds f1, f3, f1
    stfs f0, 0xae8(r10)
    stw r0, 0x58(r10)
    stfs f1, 0xae4(r6)
    bl TskSendMsgTOT
    lwz r0, 0xd4(r1)
    addi r3, r31, 0x20
    lwz r31, 0xcc(r1)
    lwz r30, 0xc8(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_8011D66C() {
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
    bne lbl_8011D6CC
    lwz r29, 0x40(r30)
lbl_8011D6CC:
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
    lfs f30, lbl_8027A6B0(r2)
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
    li r0, 0x0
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

asm void fn_8011D8B8() {
    nofralloc
    blr
}

asm void fn_8011D8BC() {
    nofralloc
    blr
}

asm void fn_8011D8C0() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stfd f31, 0x70(r1)
    psq_st f31, 0x78(r1), 0, 0
    stfd f30, 0x60(r1)
    psq_st f30, 0x68(r1), 0, 0
    stfd f29, 0x50(r1)
    psq_st f29, 0x58(r1), 0, 0
    stfd f28, 0x40(r1)
    psq_st f28, 0x48(r1), 0, 0
    stfd f27, 0x30(r1)
    psq_st f27, 0x38(r1), 0, 0
    stmw r26, 0x18(r1)
    mr r29, r3
    lis r3, lbl_8022342C@ha
    lwz r28, 0x40(r29)
    addi r3, r3, lbl_8022342C@l
    mr r26, r6
    fmr f28, f1
    stw r29, 0x860(r3)
    fmr f29, f2
    fmr f30, f3
    mr r27, r7
    stw r4, 0x864(r3)
    fmr f27, f4
    mr r30, r8
    lwz r3, 0x114(r28)
    fmr f31, f5
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r31, r4, lbl_8022342C@l
    stfs f0, 0xae0(r31)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r31)
    lfs f0, 0x2c(r3)
    li r3, 0x0
    stfs f0, 0xae8(r31)
    bl fn_80062090
    lis r3, lbl_8022342C@ha
    lis r5, 0x4330
    addi r9, r3, lbl_8022342C@l
    frsp f0, f1
    stfs f1, 0xae4(r9)
    slwi r3, r27, 4
    subi r0, r3, 0x4000
    slwi r4, r26, 4
    lwz r6, 0x1b0(r28)
    xoris r3, r0, 0x8000
    lfs f1, lbl_8027A6BC(r2)
    subf r6, r6, r4
    stw r3, 0xc(r1)
    xoris r4, r6, 0x8000
    lfd f4, lbl_8027A6C0(r2)
    stw r5, 0x8(r1)
    addi r3, r6, 0x2
    srawi r6, r3, 2
    lfs f6, lbl_8027A6B8(r2)
    lfd f2, 0x8(r1)
    addi r3, r6, 0x1000
    stw r4, 0x14(r1)
    rlwinm r7, r3, 2, 16, 29
    fsubs f3, f2, f4
    lwz r10, lbl_8027703C(r13)
    stw r5, 0x10(r1)
    rlwinm r6, r6, 2, 16, 29
    fadds f0, f0, f27
    lfs f5, 0xae0(r31)
    fmuls f3, f6, f3
    lfd f2, 0x10(r1)
    stfs f1, 0xaf8(r9)
    li r0, 0x3
    fsubs f1, f2, f4
    lfs f2, 0xae8(r9)
    stfs f3, 0xaf0(r9)
    li r3, 0x10
    fmuls f1, f6, f1
    li r4, 0x800
    stfs f28, 0x460(r9)
    li r5, 0x1
    stfs f1, 0xaf4(r9)
    stfs f29, 0x464(r9)
    lwz r8, 0x1b0(r29)
    stw r8, 0x60(r9)
    stw r30, 0x64(r9)
    lfsx f1, r10, r6
    lfsx f4, r10, r7
    fmuls f3, f31, f1
    stfs f0, 0xae4(r9)
    fneg f1, f1
    fmuls f0, f31, f4
    fmadds f3, f30, f4, f3
    fmadds f0, f30, f1, f0
    fadds f1, f5, f3
    fadds f0, f2, f0
    stfs f1, 0xae0(r31)
    stfs f0, 0xae8(r9)
    lwz r6, 0x4(r29)
    addi r6, r6, 0x1
    stw r0, 0x58(r9)
    stw r6, 0x54(r9)
    bl TskSendMsgTOT
    psq_l f31, 0x78(r1), 0, 0
    lfd f31, 0x70(r1)
    psq_l f30, 0x68(r1), 0, 0
    lfd f30, 0x60(r1)
    psq_l f29, 0x58(r1), 0, 0
    lfd f29, 0x50(r1)
    psq_l f28, 0x48(r1), 0, 0
    lfd f28, 0x40(r1)
    psq_l f27, 0x38(r1), 0, 0
    lfd f27, 0x30(r1)
    lmw r26, 0x18(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8011DAA0() {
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
    beq lbl_8011DB24
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r10, r0
    b lbl_8011DB34
lbl_8011DB24:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r10, r3, r0
lbl_8011DB34:
    addi r3, r10, 0x2
    lwz r0, 0x8(r31)
    srawi r5, r3, 2
    lwz r9, lbl_8027703C(r13)
    slwi r8, r0, 4
    lis r4, 0x4330
    rlwinm r0, r5, 2, 16, 29
    lfs f8, 0x10(r31)
    lfsx f11, r9, r0
    addi r0, r8, 0x2
    srawi r3, r0, 2
    addi r5, r5, 0x1000
    rlwinm r0, r3, 2, 16, 29
    fmuls f0, f8, f11
    lfsx f10, r9, r0
    addi r7, r3, 0x1000
    subi r0, r8, 0x4000
    lis r3, lbl_8022342C@ha
    fmuls f0, f0, f10
    addi r8, r3, lbl_8022342C@l
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    xoris r3, r10, 0x8000
    rlwinm r7, r7, 2, 16, 29
    stfs f0, 0xaf0(r8)
    rlwinm r5, r5, 2, 16, 29
    lfd f5, lbl_8027A6C0(r2)
    fneg f1, f11
    lfsx f0, r9, r7
    li r0, 0x0
    stw r4, 0x8(r1)
    fneg f2, f0
    lfs f7, lbl_8027A6B8(r2)
    stw r3, 0x14(r1)
    li r3, 0x10
    lfs f0, lbl_8027A6BC(r2)
    fmuls f3, f8, f2
    lfd f2, 0x8(r1)
    stw r4, 0x10(r1)
    li r4, 0x800
    fsubs f2, f2, f5
    lfs f6, 0xae0(r6)
    stfs f3, 0xaf4(r8)
    lfs f3, 0xae4(r8)
    lfsx f9, r9, r5
    fmuls f4, f7, f2
    lfd f2, 0x10(r1)
    li r5, 0x1
    fmuls f8, f8, f9
    stfs f0, 0xb08(r8)
    stfs f4, 0xb00(r8)
    fsubs f4, f2, f5
    fmuls f5, f8, f10
    lfs f2, 0xae8(r8)
    fmuls f0, f7, f4
    stfs f5, 0xaf8(r8)
    stfs f0, 0xb04(r8)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r8)
    lwz r7, 0x14(r31)
    stw r7, 0x60(r8)
    lfs f0, 0x20(r31)
    lfs f5, 0x18(r31)
    fmuls f4, f0, f11
    fmuls f0, f0, f9
    fmadds f4, f5, f9, f4
    fmadds f0, f5, f1, f0
    fadds f1, f6, f4
    fadds f0, f2, f0
    stfs f1, 0xae0(r6)
    lfs f1, 0x1c(r31)
    fadds f1, f3, f1
    stfs f0, 0xae8(r8)
    stw r0, 0x58(r8)
    stfs f1, 0xae4(r8)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x24
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011DC80() {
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
    stfs f0, 0xae8(r4)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8011DD04
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_8011DD14
lbl_8011DD04:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_8011DD14:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subfic r5, r5, 0x4000
    lfd f3, lbl_8027A6C0(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027A6C8(r2)
    addi r7, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x2
    lfs f0, lbl_8027A6BC(r2)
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

asm void fn_8011DDB8() {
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

asm void fn_8011DE08() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802773EC(r13)
    bl fn_801033B4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011DE2C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802773EC(r13)
    bl fn_80103484
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (12/10/26 14:40) — T5.61: C del port de code_80115dbc.c, escrito desde el asm. De momento, lo que alcanza la
 * ejecución larga:
 *  - entradas de carga (lbl_802135C8) y liberación (lbl_80213670) por personaje: las de 2, 0xC, 9, 5 y 0x1C son vacías
 *    (blr); las de 0x12 (fn_8011B6A8/fn_8011B690) marcan lbl_802773F0 y ponen a 1 las 12 palabras de lbl_80243A20
 *    (fn_8011B654); las de 0x17 (fn_8011DE2C/fn_8011DE08) crean y liberan los pools de tareas del efecto de chakra del
 *    personaje en curso (lbl_802773EC), del bloque validado en T5.60 (build/t560/f103088/bloque_hueco_80115dbc.c). */
extern gu32 lbl_802773EC;        /* personaje en curso de la carga/liberación por personaje (fn_80114A20/fn_801148FC) */
extern gs32 lbl_802773F0;        /* 1 = lbl_80243A20 inicializada (personaje 0x12) */
extern gu32 lbl_80243A20[12];

void fn_801033B4(void* c);       /* code_800f7a88.c */
void fn_80103484(void* c);       /* code_800f7a88.c */

void fn_8011B654(void);
void fn_8011B690(void);
void fn_8011B6A8(void);
void fn_8011B928(void);
void fn_8011B92C(void);
void fn_8011BD60(void);
void fn_8011BD64(void);
void fn_8011BF70(void);
void fn_8011BF74(void);
void fn_8011BF78(void);
void fn_8011BF7C(void);
void fn_8011D8B8(void);
void fn_8011D8BC(void);
void fn_8011DE08(void);
void fn_8011DE2C(void);

/* las 12 palabras de lbl_80243A20 a 1 */
void fn_8011B654(void) {
    s32 i;

    for (i = 0; i < 12; i++) {
        lbl_80243A20[i].v = 1;
    }
}

/* 0x12: liberar (marca 1 → 0) / cargar (marca 0: fn_8011B654 y marca 1); cmpwi con signo */
void fn_8011B690(void) {
    if (lbl_802773F0.v == 1) {
        lbl_802773F0.v = 0;
    }
}

void fn_8011B6A8(void) {
    if (lbl_802773F0.v == 0) {
        fn_8011B654();
        lbl_802773F0.v = 1;
    }
}

/* 2: entradas vacías (blr) */
void fn_8011B928(void) {
}

void fn_8011B92C(void) {
}

/* 0xC */
void fn_8011BD60(void) {
}

void fn_8011BD64(void) {
}

/* 9 */
void fn_8011BF70(void) {
}

void fn_8011BF74(void) {
}

/* 5 */
void fn_8011BF78(void) {
}

void fn_8011BF7C(void) {
}

/* 0x1C */
void fn_8011D8B8(void) {
}

void fn_8011D8BC(void) {
}

/* 0x17 (Jiraiya): liberar / crear los pools del efecto de chakra del personaje en curso */
void fn_8011DE08(void) {
    fn_801033B4(DP(void, lbl_802773EC.v));
}

void fn_8011DE2C(void) {
    fn_80103484(DP(void, lbl_802773EC.v));
}
extern u8 lbl_8022342C[];   /* GameState */
/* RKO (12/10/26 15:05) — T5.61: manejadores de lbl_80212868 (eventos de escena del 0x2A/00, despachados por fn_800E9518 con
 * (seq, b, pc); devuelven el pc) de esta TU con las dos formas más comunes, desde el asm: sin operandos (b en GameState
 * +0x860, el evento en +0x58 y mensaje 0x800 a las tareas de prioridad 0x10, una vez; devuelven el mismo pc) y con la
 * matriz del hueco pc[0] del personaje b (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; en crudo) en
 * +0x864, antes de lo mismo; siguen en pc + 1. Aún no los alcanza la ejecución larga: así no repiten el evento cada
 * pasada cuando lleguen (T5.56). */
struct _SEQ_T;
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */

static unsigned int* scene_ev0_80115dbc(void* b, unsigned int* pc, s32 k) {
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gs32*)(lbl_8022342C + 0x58))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

/* el asm lee el +0x114 de b, pc[0] y el +0x3C antes de la llamada; escribe +0x864, +0x860 y +0x58 */
static unsigned int* scene_evm_80115dbc(void* b, unsigned int* pc, s32 k) {
    u8* a = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    u32 m;

    m = GA_RAW(fn_80114B0C(a, DP(void, ((gu32*)(a + 0x3C))->v), (s32)((gu32*)pc)[0].v, -1));
    ((gu32*)(lbl_8022342C + 0x864))->v = m;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gs32*)(lbl_8022342C + 0x58))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

unsigned int* fn_8011AFAC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011AFAC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evm_80115dbc(b, pc, 3);
}

unsigned int* fn_8011B020(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011B020(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evm_80115dbc(b, pc, 2);
}

unsigned int* fn_8011BA60(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011BA60(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_80115dbc(b, pc, 2);
}

unsigned int* fn_8011D178(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011D178(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_80115dbc(b, pc, 4);
}

unsigned int* fn_8011DDB8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011DDB8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_80115dbc(b, pc, 1);
}

/* RKO (12/10/26 15:14) — T5.61: manejadores de lbl_80212868 de la tercera forma, desde el asm: matriz del hueco pc[0] (como
 * arriba) en GameState +0x864, el float pc[1] (copiado con lfs/stfs) en los tres ángulos +0xAF0/+0xAF4/+0xAF8, b en
 * +0x860 y el evento en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Siguen en pc + 2. */
struct _SEQ_T;
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */

static unsigned int* scene_evm2_80115dbc(void* b, unsigned int* pc, s32 k) {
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

unsigned int* fn_8011B820(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011B820(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evm2_80115dbc(b, pc, 1);
}
/* RKO (12/10/26 17:29) — T5.62: dos manejadores más de lbl_80212868 (eventos de escena del 0x2A/00), desde el asm:
 *  - fn_8011B6DC (992 llamadas como stub): evento 2 con b en GameState +0x860, pc[0] en +0x60, ángulos +0xAF0 =
 *    K·(pc[2]·16 - 0x4000), +0xAF4 = K·a y +0xAF8 = 0, con a = pc[1]·16 - b+0x1B0 (o -(pc[1]·16 + b+0x1B0) si b mira a la
 *    izquierda: bit 4 del +0x0 de su +0x114), el float pc[3] en +0x460 y (pc[4], pc[5], pc[6]) girado en y por a en
 *    +0xAE0..+0xAE8 (x = pc4·cos + pc6·sin, z = pc6·cos - pc4·sin, con fmadds); sigue en pc + 7.
 *  - fn_8011B8A4 (669): en +0x64, 1 si el +0x4 del modelo de b (+0x110) tiene el bit 0x2000 (si no, 0), y evento 0 sin
 *    operandos; devuelve el mismo pc.
 * En los dos, mensaje 0x800 a las tareas de prioridad 0x10, una vez. */
#include "guest/ppcfp.h"
extern gu32 lbl_8027703C;        /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027A638;  /* 2π/65536 */
extern const gf32 lbl_8027A63C;  /* 0.0 */
unsigned int* fn_8011B6DC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011B8A4(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011B6DC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gu32* q = (gu32*)pc;
    gf32* qf = (gf32*)pc;
    u32 a, k, tb, i;
    f32 s, c;

    (void)seq;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gu32*)(lbl_8022342C + 0x60))->v = q[0].v;
    if (((gu32*)DP(u8, ((gu32*)((u8*)b + 0x114))->v))->v & 4) {
        a = 0u - (((gu32*)((u8*)b + 0x1B0))->v + (q[1].v << 4));
    } else {
        a = (q[1].v << 4) - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    k = (q[2].v << 4) - 0x4000u;
    tb = lbl_8027703C.v;
    i = (u32)((s32)(a + 2u) >> 2);
    ((gf32*)(lbl_8022342C + 0xAF8))->v = lbl_8027A63C.v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = PPC_FMULS(lbl_8027A638.v, (f32)(s32)k);
    ((gf32*)(lbl_8022342C + 0xAF4))->v = PPC_FMULS(lbl_8027A638.v, (f32)(s32)a);
    ((gf32*)(lbl_8022342C + 0x460))->v = qf[3].v;
    s = DP(gf32, tb + ((i << 2) & 0xFFFCu))->v;
    c = DP(gf32, tb + (((i + 0x1000u) << 2) & 0xFFFCu))->v;
    ((gf32*)(lbl_8022342C + 0xAE0))->v = PPC_FMADDS(qf[4].v, c, PPC_FMULS(qf[6].v, s));
    ((gf32*)(lbl_8022342C + 0xAE4))->v = qf[5].v;
    ((gf32*)(lbl_8022342C + 0xAE8))->v = PPC_FMADDS(qf[4].v, -s, PPC_FMULS(qf[6].v, c));
    ((gs32*)(lbl_8022342C + 0x58))->v = 2;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}

unsigned int* fn_8011B8A4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* m = DP(u8, ((gu32*)((u8*)b + 0x110))->v);

    (void)seq;
    ((gs32*)(lbl_8022342C + 0x64))->v = (((gu32*)(m + 0x4))->v & 0x2000) ? 1 : 0;
    return scene_ev0_80115dbc(b, pc, 0);
}
/* RKO (12/10/26 17:29) — T5.62: fn_8011B624 / fn_8011B63C, desde el asm: escribir / leer la palabra de lbl_80243A20 de la
 * ranura del personaje (c+0x4; dirección en u32, como el asm). La pone a 1 fn_8011B654 al cargar el personaje 0x12, la
 * consulta y borra fn_8011B47C (aún stub) y la vuelve a poner EFT_SEQ_Exec cuando fn_800E4230 da ≠ 0 con un 0x12 (antes
 * no se alcanzaba: fn_800E4230 era stub) y el 0x10/0x0C de la VM de efectos (code_800e657c.c). */
void fn_8011B624(void* c, s32 x);
s32 fn_8011B63C(void* c);

void fn_8011B624(void* c, s32 x) {
    DP(gs32, GADDR(lbl_80243A20) + (((gu32*)((u8*)c + 0x4))->v << 2))->v = x;
}

s32 fn_8011B63C(void* c) {
    return DP(gs32, GADDR(lbl_80243A20) + (((gu32*)((u8*)c + 0x4))->v << 2))->v;
}
/* RKO (12/10/26 17:51) — T5.62: fn_8011D2FC y fn_8011D66C, desde el asm: dos manejadores más de lbl_80212868 que empezó a
 * alcanzar la ejecución larga con fn_800E4230/fn_800E42F0 y los tipos de proyectil de T5.62 (893 llamadas cada uno en el
 * árbol privado de mixtoA, desde seq_opcode_group_2A):
 *  - fn_8011D2FC: evento 2 como fn_8011B6DC con la matriz del hueco pc[0] de b (fn_80114B0C, sin alternativa; en crudo) en
 *    +0x864, ángulos en grados (360/65536) +0xAF0 = k·(pc[2]·16 - 0x4000) y +0xAF4 = k·a, el float pc[3] en +0x460, pc[4]
 *    y pc[5] en +0x60/+0x64, 0x78 y 0xB4 en +0x68/+0x6C y (pc[6], pc[7], pc[8]) girado por a en +0xAE0..+0xAE8; sigue en
 *    pc + 9.
 *  - fn_8011D66C: evento 0 con una matriz propia en GameState +0x960 (+0x864 apunta a ella): giro fijo en y (entradas
 *    0x5DE/0x15DE de la tabla de senos) y traslación al punto medio de los «centros» (mitad entre los JObj de los huecos 6
 *    y 3 del modelo, +0x4E0/+0x2C4 del +0x3C) de b y del otro (b+0x954 o, sin él, b+0x40), con la y del suelo; pc[0] en
 *    +0x64; sigue en pc + 1.
 * En los dos, b en +0x860 y mensaje 0x800 a las tareas de prioridad 0x10, una vez. */
extern const gf32 lbl_8027A678;  /* 0.0 */
extern const gf32 lbl_8027A6AC;  /* 360/65536 */
extern const gf32 lbl_8027A6B0;  /* 0.5 */
void PSMTXIdentity(f32* m);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
f32 fn_80062090(void);                                 /* stage.c: y del suelo */
unsigned int* fn_8011D2FC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011D66C(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011D2FC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gu32* q = (gu32*)pc;
    gf32* qf = (gf32*)pc;
    u8* ap;
    u32 m, a, k, tb, i;
    f32 s, c;

    (void)seq;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ap = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    m = GA_RAW(fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), (s32)q[0].v, -1));
    ((gu32*)(lbl_8022342C + 0x864))->v = m;
    if (((gu32*)DP(u8, ((gu32*)((u8*)b + 0x114))->v))->v & 4) {
        a = 0u - (((gu32*)((u8*)b + 0x1B0))->v + (q[1].v << 4));
    } else {
        a = (q[1].v << 4) - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    k = (q[2].v << 4) - 0x4000u;
    tb = lbl_8027703C.v;
    i = (u32)((s32)(a + 2u) >> 2);
    ((gf32*)(lbl_8022342C + 0xAF8))->v = lbl_8027A678.v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = PPC_FMULS(lbl_8027A6AC.v, (f32)(s32)k);
    ((gf32*)(lbl_8022342C + 0xAF4))->v = PPC_FMULS(lbl_8027A6AC.v, (f32)(s32)a);
    ((gf32*)(lbl_8022342C + 0x460))->v = qf[3].v;
    ((gu32*)(lbl_8022342C + 0x60))->v = q[4].v;
    ((gu32*)(lbl_8022342C + 0x64))->v = q[5].v;
    ((gs32*)(lbl_8022342C + 0x68))->v = 0x78;
    ((gs32*)(lbl_8022342C + 0x6C))->v = 0xB4;
    s = DP(gf32, tb + ((i << 2) & 0xFFFCu))->v;
    c = DP(gf32, tb + (((i + 0x1000u) << 2) & 0xFFFCu))->v;
    ((gf32*)(lbl_8022342C + 0xAE0))->v = PPC_FMADDS(qf[6].v, c, PPC_FMULS(qf[8].v, s));
    ((gf32*)(lbl_8022342C + 0xAE4))->v = qf[7].v;
    ((gf32*)(lbl_8022342C + 0xAE8))->v = PPC_FMADDS(qf[6].v, -s, PPC_FMULS(qf[8].v, c));
    ((gs32*)(lbl_8022342C + 0x58))->v = 2;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 9;
}

/* punto medio h·(a - b) + b (fmadds con h = 0.5) */
#define MID_8011D66C(a, b) PPC_FMADDS(lbl_8027A6B0.v, PPC_FSUBS((a), (b)), (b))

unsigned int* fn_8011D66C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* o = DP(u8, ((gu32*)((u8*)b + 0x954))->v);
    u32 tb, sb, so, hb, pb, ho, po;
    f32 m74[12], m44[12];
    f32 bx, bz, ox, oz, x, z, gnd;

    (void)seq;
    if (o == NULL) o = DP(u8, ((gu32*)((u8*)b + 0x40))->v);
    PSMTXIdentity(m74);
    tb = lbl_8027703C.v;
    PSMTXRotTrig(m44, 0x59, DP(gf32, tb + 0x1778)->v, DP(gf32, tb + 0x5778)->v);
    PSMTXConcat(m44, m74, m74);
    sb = ((gu32*)(DP(u8, ((gu32*)((u8*)b + 0x110))->v) + 0x3C))->v;
    so = ((gu32*)(DP(u8, ((gu32*)(o + 0x110))->v) + 0x3C))->v;
    hb = ((gu32*)DP(u8, sb + 0x4E0))->v;
    pb = ((gu32*)DP(u8, sb + 0x2C4))->v;
    ho = ((gu32*)DP(u8, so + 0x4E0))->v;
    po = ((gu32*)DP(u8, so + 0x2C4))->v;
    /* la y del punto medio también la calcula el asm, pero la pisa la del suelo: solo se leen sus campos */
    bx = MID_8011D66C(DP(gf32, hb + 0x50)->v, DP(gf32, pb + 0x50)->v);
    (void)DP(gf32, hb + 0x60)->v;
    (void)DP(gf32, pb + 0x60)->v;
    bz = MID_8011D66C(DP(gf32, hb + 0x70)->v, DP(gf32, pb + 0x70)->v);
    ox = MID_8011D66C(DP(gf32, ho + 0x50)->v, DP(gf32, po + 0x50)->v);
    (void)DP(gf32, ho + 0x60)->v;
    (void)DP(gf32, po + 0x60)->v;
    oz = MID_8011D66C(DP(gf32, ho + 0x70)->v, DP(gf32, po + 0x70)->v);
    x = MID_8011D66C(bx, ox);
    z = MID_8011D66C(bz, oz);
    gnd = fn_80062090();
    PSMTXTrans(m44, x, gnd, z);
    PSMTXConcat(m44, m74, m74);
    PSMTXCopy(m74, (f32*)(lbl_8022342C + 0x960));
    ((gu32*)(lbl_8022342C + 0x864))->v = GADDR(lbl_8022342C + 0x960);
    ((gu32*)(lbl_8022342C + 0x64))->v = ((gu32*)pc)[0].v;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gs32*)(lbl_8022342C + 0x58))->v = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}
#undef MID_8011D66C
/* RKO (12/10/26 19:41) — T5.62: fn_8011D484, desde el asm: otro manejador de lbl_80212868, hermano de fn_8011D2FC, que
 * empezó a alcanzar la ejecución larga en cuanto este tuvo C (893 llamadas como stub en el árbol privado de mixtoA, desde
 * seq_opcode_group_2A). Evento 1 centrado en el otro personaje o (b+0x954 o, sin él, b+0x40): la posición del hueco pc[0]
 * de o (fn_80114B0C con el +0x114 de o, sin alternativa) en GameState +0xAE0..+0xAE8, con la y cambiada por la altura de
 * la tabla lbl_80204C20 (42 floats; el asm la copia a la pila y la indexa con o+0x1C: aquí se lee en .rodata, igual en
 * 0..41) y luego desplazada por (pc[5], pc[6], pc[7]) girado en y por a = pc[1]·16 - o+0x1B0 (o -(pc[1]·16 + o+0x1B0) si
 * o mira a la izquierda); ángulos en grados +0xAF0 = k·(pc[2]·16 - 0x4000), +0xAF4 = k·a y +0xAF8 = 0, el float pc[3] en
 * +0x460 y pc[4] en +0x60. b en +0x860 y mensaje 0x800 a las tareas de prioridad 0x10, una vez; sigue en pc + 8. */
extern u8 lbl_80204C20[];        /* .rodata: 42 floats por personaje (índice +0x1C) */
unsigned int* fn_8011D484(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011D484(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gu32* q = (gu32*)pc;
    gf32* qf = (gf32*)pc;
    u8* o = DP(u8, ((gu32*)((u8*)b + 0x954))->v);
    u8* ap;
    u32 m, a, k, tb, i;
    f32 s, c, x, y, z;

    (void)seq;
    if (o == NULL) o = DP(u8, ((gu32*)((u8*)b + 0x40))->v);
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ap = DP(u8, ((gu32*)(o + 0x114))->v);
    m = GA_RAW(fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), (s32)q[0].v, -1));
    ((gf32*)(lbl_8022342C + 0xAE0))->v = DP(gf32, m + 0xC)->v;
    ((gf32*)(lbl_8022342C + 0xAE4))->v = DP(gf32, m + 0x1C)->v;
    ((gf32*)(lbl_8022342C + 0xAE8))->v = DP(gf32, m + 0x2C)->v;
    ((gf32*)(lbl_8022342C + 0xAE4))->v = DP(gf32, GADDR(lbl_80204C20) + (((gu32*)(o + 0x1C))->v << 2))->v;
    if (((gu32*)DP(u8, ((gu32*)(o + 0x114))->v))->v & 4) {
        a = 0u - (((gu32*)(o + 0x1B0))->v + (q[1].v << 4));
    } else {
        a = (q[1].v << 4) - ((gu32*)(o + 0x1B0))->v;
    }
    k = (q[2].v << 4) - 0x4000u;
    tb = lbl_8027703C.v;
    i = (u32)((s32)(a + 2u) >> 2);
    ((gf32*)(lbl_8022342C + 0xAF8))->v = lbl_8027A678.v;
    x = ((gf32*)(lbl_8022342C + 0xAE0))->v;
    y = ((gf32*)(lbl_8022342C + 0xAE4))->v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = PPC_FMULS(lbl_8027A6AC.v, (f32)(s32)k);
    z = ((gf32*)(lbl_8022342C + 0xAE8))->v;
    ((gf32*)(lbl_8022342C + 0xAF4))->v = PPC_FMULS(lbl_8027A6AC.v, (f32)(s32)a);
    ((gf32*)(lbl_8022342C + 0x460))->v = qf[3].v;
    ((gu32*)(lbl_8022342C + 0x60))->v = q[4].v;
    s = DP(gf32, tb + ((i << 2) & 0xFFFCu))->v;
    c = DP(gf32, tb + (((i + 0x1000u) << 2) & 0xFFFCu))->v;
    ((gf32*)(lbl_8022342C + 0xAE0))->v = PPC_FADDS(x, PPC_FMADDS(qf[5].v, c, PPC_FMULS(qf[7].v, s)));
    ((gf32*)(lbl_8022342C + 0xAE8))->v = PPC_FADDS(z, PPC_FMADDS(qf[5].v, -s, PPC_FMULS(qf[7].v, c)));
    ((gs32*)(lbl_8022342C + 0x58))->v = 1;
    ((gf32*)(lbl_8022342C + 0xAE4))->v = PPC_FADDS(y, qf[6].v);
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 8;
}
/* RKO (12/10/26 20:06) — T5.62 (rev-mixtoA, para empalmar en code_80115dbc.c antes del #endif final, tras fn_8011D484):
 * dos manejadores más de lbl_80212868 (eventos de escena del 0x2A/00) que la ejecución larga con TODO el tramo integrado
 * alcanza en cuanto fn_8011D2FC/fn_8011D66C/fn_8011D484 tienen C (sin el trabajo de mixtoA no salen): como stub devolvían
 * NULL, el hilo de la VM se quedaba esperando en el opcode y fn_800E9518 repetía +0x54/+0x58/+0x860 en cada pasada.
 * Desde el asm:
 *  - fn_8011D1C8 (567 llamadas como stub): evento 3 como fn_8011D2FC sin el giro: matriz del hueco pc[0] de b
 *    (fn_80114B0C con su +0x114, sin alternativa; en crudo) en +0x864, ángulos en radianes (2π/65536, lbl_8027A6A8)
 *    +0xAF0 = K·(pc[2]·16 - 0x4000), +0xAF4 = K·a (a = pc[1]·16 - b+0x1B0, o -(pc[1]·16 + b+0x1B0) si b mira a la
 *    izquierda) y +0xAF8 = 0, el float pc[3] en +0x460 y (pc[4], pc[5], pc[6]) tal cual en +0xAE0..+0xAE8; sigue en pc + 7.
 *  - fn_8011BDDC (320): evento 2 con +0x864 = el otro personaje (b+0x954 o, sin él, b+0x40) si pc[0] = 1 y b si no, y
 *    pc[1] en +0x64; sigue en pc + 2. Con pc[0] fuera de 0/1 el asm guarda r7 sin tocarlo: su único llamador,
 *    fn_800E9518 (bctrl desde la tabla; ningún bl directo), lo deja igual a b («mr r4, r7»), así que también es b.
 * En los dos, b en +0x860 y mensaje 0x800 a las tareas de prioridad 0x10, una vez. */
extern const gf32 lbl_8027A6A8;  /* 2π/65536 */
unsigned int* fn_8011D1C8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011BDDC(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011D1C8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gu32* q = (gu32*)pc;
    gf32* qf = (gf32*)pc;
    u8* ap;
    u32 m, a, k;

    (void)seq;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ap = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    m = GA_RAW(fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), (s32)q[0].v, -1));
    ((gu32*)(lbl_8022342C + 0x864))->v = m;
    if (((gu32*)DP(u8, ((gu32*)((u8*)b + 0x114))->v))->v & 4) {
        a = 0u - (((gu32*)((u8*)b + 0x1B0))->v + (q[1].v << 4));
    } else {
        a = (q[1].v << 4) - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    k = (q[2].v << 4) - 0x4000u;
    ((gf32*)(lbl_8022342C + 0xAF8))->v = lbl_8027A678.v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = PPC_FMULS(lbl_8027A6A8.v, (f32)(s32)k);
    ((gf32*)(lbl_8022342C + 0xAF4))->v = PPC_FMULS(lbl_8027A6A8.v, (f32)(s32)a);
    ((gf32*)(lbl_8022342C + 0x460))->v = qf[3].v;
    ((gf32*)(lbl_8022342C + 0xAE0))->v = qf[4].v;
    ((gf32*)(lbl_8022342C + 0xAE4))->v = qf[5].v;
    ((gf32*)(lbl_8022342C + 0xAE8))->v = qf[6].v;
    ((gs32*)(lbl_8022342C + 0x58))->v = 3;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}

/* RKO (12/10/26 21:20) — T5.62: con pc[0] fuera de {0, 1} el asm guarda en GameState +0x864 el r7 de entrada, sin iniciar
 * (comportamiento indefinido del original; los scripts de G4NJDA solo usan 0 y 1): el port guarda b. Por eso ppcdiff da
 * DISTINTOS con pc[0] aleatorio; se valida con pc[0] ∈ {0, 1} (build/t562/rev-mixtoA). */
unsigned int* fn_8011BDDC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    s32 k = (s32)((gu32*)pc)[0].v;
    u32 o = GADDR(b);

    (void)seq;
    if (k == 1) {
        o = ((gu32*)((u8*)b + 0x954))->v;
        if (o == 0) o = ((gu32*)((u8*)b + 0x40))->v;
    }
    ((gu32*)(lbl_8022342C + 0x64))->v = ((gu32*)pc)[1].v;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gu32*)(lbl_8022342C + 0x864))->v = o;
    ((gs32*)(lbl_8022342C + 0x58))->v = 2;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 2;
}

/* RKO (12/10/26 20:17) — T5.62 (rev-mixtoA): fn_8011BD68, desde el asm: el manejador siguiente de la misma cadena (874
 * llamadas como stub en la ejecución larga con todo el tramo, los bloques de e9594 y los dos de arriba): evento 3 con
 * pc[0] en +0x64 y +0x864 = el otro personaje (b+0x954 o, sin él, b+0x40; en crudo, como el asm); b en +0x860 y mensaje
 * 0x800 a las tareas de prioridad 0x10, una vez; sigue en pc + 1. */
unsigned int* fn_8011BD68(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011BD68(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 o;

    (void)seq;
    ((gu32*)(lbl_8022342C + 0x64))->v = ((gu32*)pc)[0].v;
    o = ((gu32*)((u8*)b + 0x954))->v;
    if (o == 0) o = ((gu32*)((u8*)b + 0x40))->v;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gu32*)(lbl_8022342C + 0x864))->v = o;
    ((gs32*)(lbl_8022342C + 0x58))->v = 3;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

/* RKO (12/10/26 20:21) — T5.62 (rev-mixtoA): fn_8011BF18, desde el asm: el siguiente de la cadena (869 llamadas como stub
 * con fn_8011BD68 ya en C): evento 0 con pc[0] en +0x60; b en +0x860 y mensaje 0x800 a las tareas de prioridad 0x10, una
 * vez; sigue en pc + 1. */
unsigned int* fn_8011BF18(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011BF18(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gu32*)(lbl_8022342C + 0x60))->v = ((gu32*)pc)[0].v;
    ((gs32*)(lbl_8022342C + 0x58))->v = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

/* RKO (12/10/26 20:51) — T5.62 (rev-e9594; bloque para code_80115dbc.c, a empalmar antes del #endif final, después del
 * de rev-mixtoA si se integra): fn_8011AE6C, desde el asm: manejador 0x48 de lbl_80212868 (eventos de escena del
 * 0x2A/00). Con TODO T5.62 integrado (árbol de trabajo + bloques de e9594 + los arreglos de rev-mixtoA y rev-ef210), la
 * ejecución larga lo alcanza 71 veces como stub (sin los bloques de e9594, ninguna): devolvía NULL y el hilo repetía el
 * 0x2A/00 en cada frame (T5.55). Evento 6: +0xAF4 = 0.0 (palabra), +0xAF8 / +0xAF0 = pc[1] / pc[0] · 0.1 (fmul en doble +
 * frsp, en ese orden), +0x860 = b (también NULL), +0x64 = pc[2]; mensaje 0x800 a las tareas de prioridad 0x10, una vez.
 * Sigue en pc + 3.
 * Y fn_8011AEF0 (entrada 0x45; 10 llamadas como stub en la ejecución larga con fn_8011AE6C y los de code_8010a6ac.c en
 * C): evento 5 con b en +0x860 y, en +0x864, el otro personaje (b+0x954 o, sin él, b+0x40; no mira si b es NULL);
 * sin operandos: sigue en pc. */
extern u8 lbl_8022342C[];         /* GameState */
extern const gf32 lbl_8027A5D4;   /* 0.0 */
extern const gf64 lbl_8027A5D8;   /* 0.1 */
int TskSendMsgTOT(int prio, int msg, int cnt);
unsigned int* fn_8011AE6C(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011AEF0(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011AE6C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gf32* qf = (gf32*)pc;
    f32 p1 = qf[1].v, p0 = qf[0].v;   /* el asm lee pc[1] y pc[0] antes de escribir */

    (void)seq;
    ((gu32*)(lbl_8022342C + 0xAF4))->v = ((const gu32*)&lbl_8027A5D4)->v;
    ((gf32*)(lbl_8022342C + 0xAF8))->v = PPC_FRSP(lbl_8027A5D8.v * (f64)p1);
    ((gf32*)(lbl_8022342C + 0xAF0))->v = PPC_FRSP(lbl_8027A5D8.v * (f64)p0);
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gu32*)(lbl_8022342C + 0x64))->v = ((gu32*)pc)[2].v;
    ((gs32*)(lbl_8022342C + 0x58))->v = 6;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 3;
}

unsigned int* fn_8011AEF0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 o = ((gu32*)((u8*)b + 0x954))->v;

    (void)seq;
    if (o == 0) o = ((gu32*)((u8*)b + 0x40))->v;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gu32*)(lbl_8022342C + 0x864))->v = o;
    ((gs32*)(lbl_8022342C + 0x58))->v = 5;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}


/* RKO (14/10/26 19:42) — T5.64 (proyectiles, bloque para empalmar en code_80115dbc.c antes del #endif final):
 * fn_8011D8C0, desde el asm. La alcanza fn_801391A0 (tipo 0x2B de lbl_80213490, code_80133afc.c) al nacer: con
 * (c, out, hueco, a, b, d, f1..f5) pide por mensaje (TskSendMsgTOT(0x10, 0x800, 1), evento 3 en GameState +0x58 y
 * c+0x4 + 1 en +0x54) un efecto en el hueco del rival o = c+0x40: +0x860 = c, +0x864 = out, +0xAE0..0xAE8 = posición =
 * (x del hueco + f3·cos g + f5·sen g, suelo (fn_80062090) + f4, z del hueco + f3·(-sen g) + f5·cos g) con g = (a << 4)
 * - o+0x1B0, +0xAF0 = 360/65536 · ((b << 4) - 0x4000), +0xAF4 = 360/65536 · g, +0xAF8 = 0, +0x460/+0x464 = f1/f2,
 * +0x60 = c+0x1B0 y +0x64 = d. Las escrituras intermedias de +0xAE4 (la y del hueco y luego el suelo) siguen al asm. */
extern u8 lbl_8022342C[];        /* GameState */
extern gu32 lbl_8027703C;        /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027A6B8;  /* 360/65536 */
extern const gf32 lbl_8027A6BC;  /* 0.0 */
f32 fn_80062090(void);                                 /* stage.c: y del suelo */
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
void fn_8011D8C0(void* cp, void* out, s32 slot, s32 a, s32 b, s32 d, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);

#define D8C0_U32(x) (DP(gu32, (x))->v)
#define D8C0_F32(x) (DP(gf32, (x))->v)
#define D8C0_GS(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define D8C0_GF(o) (((gf32*)(lbl_8022342C + (o)))->v)

void fn_8011D8C0(void* cp, void* out, s32 slot, s32 a, s32 b, s32 d, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    u32 c = GADDR(cp);
    u32 o = D8C0_U32(c + 0x40);
    u32 m, ap, g, tb, ofs, n;
    f32 y, sn, cs, x, z;

    D8C0_GS(0x860) = c;
    D8C0_GS(0x864) = GADDR(out);
    ap = D8C0_U32(o + 0x114);
    m = GADDR(fn_80114B0C(DP(void, ap), DP(void, D8C0_U32(ap + 0x3C)), slot, -1));
    D8C0_GF(0xAE0) = D8C0_F32(m + 0xC);
    D8C0_GF(0xAE4) = D8C0_F32(m + 0x1C);
    D8C0_GF(0xAE8) = D8C0_F32(m + 0x2C);
    y = fn_80062090();
    D8C0_GF(0xAE4) = y;
    g = ((u32)a << 4) - D8C0_U32(o + 0x1B0);
    y = PPC_FADDS(y, f4);
    x = D8C0_GF(0xAE0);
    D8C0_GF(0xAF0) = PPC_FMULS(lbl_8027A6B8.v, (f32)(s32)(((u32)b << 4) - 0x4000u));
    D8C0_GF(0xAF8) = lbl_8027A6BC.v;
    z = D8C0_GF(0xAE8);
    D8C0_GF(0xAF4) = PPC_FMULS(lbl_8027A6B8.v, (f32)(s32)g);
    D8C0_GF(0x460) = f1;
    D8C0_GF(0x464) = f2;
    D8C0_GS(0x60) = D8C0_U32(c + 0x1B0);
    D8C0_GS(0x64) = (u32)d;
    /* seno y coseno de g: índice (g + 2) >> 2 con signo, rlwinm 2,16,29 */
    tb = lbl_8027703C.v;
    ofs = (u32)((s32)(g + 2u) >> 2);
    sn = D8C0_F32(tb + ((ofs << 2) & 0xFFFC));
    cs = D8C0_F32(tb + (((ofs + 0x1000u) << 2) & 0xFFFC));
    D8C0_GF(0xAE4) = y;
    x = PPC_FADDS(x, PPC_FMADDS(f3, cs, PPC_FMULS(f5, sn)));
    z = PPC_FADDS(z, PPC_FMADDS(f3, -sn, PPC_FMULS(f5, cs)));
    D8C0_GF(0xAE0) = x;
    D8C0_GF(0xAE8) = z;
    n = D8C0_U32(c + 0x4) + 1;
    D8C0_GS(0x58) = 3;
    D8C0_GS(0x54) = n;
    TskSendMsgTOT(0x10, 0x800, 1);
}
#undef D8C0_U32
#undef D8C0_F32
#undef D8C0_GS
#undef D8C0_GF

/* RKO (15/10/26 14:26) — T5.65: fn_8011B300 y fn_8011B47C, desde el asm. Las llama la resolución de golpes (battle.c y
 * code_8005d4c8.c) con (atacante a, golpeado b, punto v, daño d); 11 llamadas cada una como stub en la ejecución larga.
 * Las dos salen sin hacer nada si a+0x130 tiene el bit 0x40 y b+0x134 el 0x10.
 *  - fn_8011B300: evento 1 (GameState +0x58) de golpe: escala s = d / 14 (fdivs) limitada así: s < 0.5 → 0.5 y, si no,
 *    s > 1.0 → 1.5 (sic, lbl_8027A614) (fcmpo + bge / ble: un NaN no entraría en ninguna), en +0xB00/+0xB04/+0xB08;
 *    ángulos K·(a+0x2C0 - 0x4000) y K·(0x8000 - (a+0x1B0 + a+0x2B8)) (K = 2π/65536; enteros → float con signo) en
 *    +0xB10/+0xB14 y 0 en +0xB18; el punto v en
 *    +0xAF0..+0xAF8 (lfs/stfs: copia exacta, palabra a palabra y leída tras cada escritura, como el asm); +0x464 =
 *    -(d · 0.5); +0x64 = 0, +0x860 = b, +0x54 = b+0x4 + 1 y mensaje 0x800 a las tareas de prioridad 0x10, una vez.
 *    El asm deja también (+0xB10, +0xB14, 0) en su pila sin usarlo.
 *  - fn_8011B47C: si la palabra de lbl_80243A20 de b (fn_8011B63C) no es 0, la borra y manda el evento 0 (+0x860 = b,
 *    +0x54 = b+0x4 + 1); además, con el bit alto de b+0x128: +0x870 = 10 en b y en a si no tienen el 0x08000000 de
 *    +0x138, temblor de cámara fn_8001E990((s32)(2.0 · b+0x858), -1) (fmul en doble y fctiwz), los cuatro canales de
 *    fn_800878EC, fn_80087A28(0x14), fn_80087A3C(0, 0x38), el sonido 0x20D por el canal 0x300 y fn_801130D0(a, v, 0x14,
 *    0, 0). d no se lee. */
extern u8 lbl_8022342C[];         /* GameState */
extern const gf32 lbl_8027A5D4;   /* 0.0 */
extern const gf32 lbl_8027A5E8;   /* 1.0 */
extern const gf32 lbl_8027A5F0;   /* 0.5 */
extern const gf32 lbl_8027A610;   /* 14.0 */
extern const gf32 lbl_8027A614;   /* 1.5 */
extern const gf32 lbl_8027A618;   /* 2π/65536 */
extern const gf64 lbl_8027A620;   /* 2.0 */
extern const gf32 lbl_8027A628;   /* 1.05 */
extern const gf32 lbl_8027A62C;   /* 125.0 */
extern const gf32 lbl_8027A630;   /* 255.0 */
void fn_8001E990(s32 x, s32 y);                         /* camera.c: temblor */
void fn_800878EC(u32 k, f32 a, f32 b, f32 n);          /* gfx2d2.c */
void fn_80087A28(s16 n);                               /* gfx2d2.c */
void fn_80087A3C(s16 w, u16 f);                        /* gfx2d2.c */
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
void fn_801130D0(void* c, void* v, s32 n, f32 a, f32 b); /* code_8010a6ac.c */
void fn_8011B300(void* a, void* b, void* v, s32 d);
void fn_8011B47C(void* a, void* b, void* v, s32 d);

#define HIT_W(p, o)  (((gu32*)((u8*)(p) + (o)))->v)
#define HIT_S(p, o)  (((gs32*)((u8*)(p) + (o)))->v)
#define HIT_GW(o)    (((gu32*)(lbl_8022342C + (o)))->v)
#define HIT_GF(o)    (((gf32*)(lbl_8022342C + (o)))->v)

void fn_8011B300(void* a, void* b, void* v, s32 d) {
    f32 s, k, r1, r2;
    u32 n;

    if ((HIT_W(a, 0x130) & 0x40) && (HIT_W(b, 0x134) & 0x10)) return;
    s = PPC_FDIVS((f32)d, lbl_8027A610.v);
    if (s < lbl_8027A5F0.v) {
        s = lbl_8027A5F0.v;
    } else if (s > lbl_8027A5E8.v) {
        s = lbl_8027A614.v;
    }
    HIT_GF(0xB00) = s;
    HIT_GF(0xB04) = s;
    HIT_GF(0xB08) = s;
    k = lbl_8027A618.v;
    r1 = PPC_FMULS(k, (f32)(s32)(HIT_W(a, 0x2C0) - 0x4000u));
    r2 = PPC_FMULS(k, (f32)(s32)(0x8000u - (HIT_W(a, 0x1B0) + HIT_W(a, 0x2B8))));
    HIT_GF(0xB10) = r1;
    HIT_GF(0xB14) = r2;
    HIT_GF(0xB18) = lbl_8027A5D4.v;
    HIT_GW(0xAF0) = HIT_W(v, 0x0);
    HIT_GW(0xAF4) = HIT_W(v, 0x4);
    HIT_GW(0xAF8) = HIT_W(v, 0x8);
    HIT_GF(0x464) = -PPC_FMULS((f32)d, lbl_8027A5F0.v);
    HIT_GW(0x64) = 0;
    HIT_GW(0x860) = GADDR(b);
    n = HIT_W(b, 0x4) + 1;
    HIT_GW(0x58) = 1;
    HIT_GW(0x54) = n;
    TskSendMsgTOT(0x10, 0x800, 1);
}

void fn_8011B47C(void* a, void* b, void* v, s32 d) {
    u32 n;

    (void)d;
    if ((HIT_W(a, 0x130) & 0x40) && (HIT_W(b, 0x134) & 0x10)) return;
    if (fn_8011B63C(b) == 0) return;
    fn_8011B624(b, 0);
    HIT_GW(0x860) = GADDR(b);
    n = HIT_W(b, 0x4) + 1;
    HIT_GW(0x58) = 0;
    HIT_GW(0x54) = n;
    TskSendMsgTOT(0x10, 0x800, 1);
    if (!(HIT_W(b, 0x128) & 0x80000000u)) return;
    if (!(HIT_W(b, 0x138) & 0x08000000)) HIT_S(b, 0x870) = 10;
    if (!(HIT_W(a, 0x138) & 0x08000000)) HIT_S(a, 0x870) = 10;
    fn_8001E990(PPC_FCTIWZ(lbl_8027A620.v * (f64)HIT_S(b, 0x858)), -1);
    fn_800878EC(2, lbl_8027A5D4.v, lbl_8027A5D4.v, lbl_8027A5D4.v);
    fn_800878EC(3, lbl_8027A628.v, lbl_8027A628.v, lbl_8027A5D4.v);
    fn_800878EC(0, lbl_8027A62C.v, lbl_8027A62C.v, lbl_8027A5D4.v);
    fn_800878EC(1, lbl_8027A630.v, lbl_8027A630.v, lbl_8027A5D4.v);
    fn_80087A28(0x14);
    fn_80087A3C(0, 0x38);
    sound_queue_add(0x300, 0x20D, 0x7F00, 0, 0);
    fn_801130D0(a, v, 0x14, lbl_8027A5D4.v, lbl_8027A5D4.v);
}
#undef HIT_W
#undef HIT_S
#undef HIT_GW
#undef HIT_GF

/* RKO (15/10/26 15:28) — T5.65: fn_8011CECC (4 llamadas como stub en la ejecución larga, desde la VM de seq6.c), su tarea
 * fn_8011CCC0 con los pasos fn_8011C874, fn_8011C7A4, fn_8011CB48 y fn_8011C65C, y su liberador fn_8011BF80, desde el
 * asm. Un efecto de anillos de partículas (fichero lbl_80204CE8) que se arranca y se para por mensajes.
 *  - T (0x70 B, tarea de prioridad 0x10 con M_Alloc_Full): +0x0 flags (d+0x0; 0x200 = con el id 0x3E9 para y espera en
 *    vez de acabar), +0x4 estado (0 → 0xF8 = en espera; 1 = activo; 0xF0 → 0xF1 → borrar el GObj y -1), +0x8 GObj, +0xC
 *    personaje c, +0x10 fichero, +0x14 id de mensaje 0x481, +0x18 c+0x4 + 1, +0x1C/+0x20 nº de partículas P / de
 *    emisores E (d+0x4 / d+0x8), +0x24 nodos (E de 0x74 B y luego P de 0x68 B), y seis centinelas {1, siguiente,
 *    anterior}: +0x28 todos los E, +0x34 E activos, +0x40 E libres, +0x4C todas las P, +0x58 P activas, +0x64 P libres.
 *  - E: +0x0 u8 y +0x4..+0x3C parámetros (fn_8011CB48), +0xC disparos pendientes, +0x10 u16 partículas por disparo,
 *    +0x40 T, enlaces +0x44 (todos), +0x50 (activos) y +0x5C (libres), +0x68 centinela de sus P.
 *  - P: enlaces +0x0 (todas), +0xC (activas), +0x18 (libres) y +0x24 (las de su E); +0x30..+0x38 posición, +0x48/+0x4C
 *    0 y 1, +0x50 vida, +0x54 edad, +0x58 interpolador (fn_800E3888 / fn_800E36AC).
 *  - fn_8011CCC0(T, msg): 1 → 0xF0 y 1; 0x800 con el id 0x3E9: con el flag 0x200, fn_8011C65C(T, NULL) y 0xF8 (0); sin
 *    él, 0xF0 y 1; 0x800 para este personaje (+0x54 = +0x18) y este id (+0x58 = +0x14), según GameState +0x64: 0 =
 *    arrancar un E con los parámetros de GameState +0x864 (fn_8011CB48) y estado 1; 1 = pararlo todo (fn_8011C65C) y
 *    0xF8; los dos lo dan por recibido. Sin mensaje y fuera de 0, 0xF0 y 0xF1: en pausa (lbl_80222FB0, lha) o con
 *    c+0x868 / c+0x86C > 0, nada. 1: fn_8011C874 y, si fn_8011C7A4 da 0 E vivos, 0xF8. El estado del switch es el leído
 *    antes de esas comprobaciones (el asm no lo relee).
 *  - fn_8011C874: cada E activo con disparos (+0xC > 0, cmpwi) saca hasta +0x10 P libres (a activas y a su E) en un
 *    anillo: ángulo inicial 2π/+0x10 · (s32)HSD_Rand()/65536 y paso 2π/+0x10, radio +0x2C..+0x30 al azar, posición (E34
 *    + r·cos a - r·sen a, E8 + E38, E3C + r·sen a + r·cos a) con sin/cos de MSL en doble y fmsub/fmadd de Gekko, vida
 *    +0x14..+0x18 al azar e interpolador (modo 2, +0x1C → +0x20 en +0x24..+0x28 frames al azar); +0xC - 1.
 *  - fn_8011C7A4: edad + 1 de cada P de cada E activo (con edad > vida, fn_800E36AC del interpolador); un E sin P pasa a
 *    libres. Devuelve los E que siguen con P.
 *  - fn_8011C65C(T, e): con e = NULL todas las P activas a libres y todos los E activos a libres; si no, solo las P de e
 *    y e.
 *  - fn_8011BF80(T): SLIB_M_Free de los nodos y TskFree(T).
 * Las listas son las de slib (el siguiente en +0x4 y el anterior en +0x8 de cada enlace; se recorren desde el último y
 * el asm lee los dos vecinos antes de desenlazar). El dibujo fn_8011C548 (y fn_8011BFC0, fn_8011C348) sigue en stub. */
#include "game/gobj.h"
#include "guest/ppcint.h"
extern u8 lbl_80204CE8[];         /* .data: ruta del fichero del efecto */
extern u8 lbl_80222BA8[];         /* pool de M_Alloc_Full / F_LoadMalloc */
extern u8 lbl_80222FB0[];         /* SlibPause: +0x0 s16 en pausa */
extern u8 lbl_802233A8[];         /* MenuCursor: +0x4 flags (8 = efectos) */
extern const gf32 lbl_8027A678;   /* 0.0 */
extern const gf32 lbl_8027A67C;   /* 2π */
extern const gf32 lbl_8027A680;   /* 65536.0 */
extern const gf32 lbl_8027A684;   /* 1.0 */
extern const gf64 lbl_8027A698;   /* 0.1 */
extern const gf64 lbl_8027A6A0;   /* 0.5 */
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority); /* gobjgxlink.c */
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data); /* gobjuserdata.c */
void* fn_800710B0(char* path, u32 flags);
void* fn_80015004(int prio, void* fn, u32 size);      /* tsk.c: tarea con M_Alloc_Full */
void* M_Alloc_Full(void* pool, u32 size);
void SLIB_M_Free__FUlPv(unsigned long pool, void* block);
void TskFree(void* data);
void TskReciveMsg(void);
u32 HSD_Rand(void);
void* memset(void* p, int c, GSIZE n);
f64 msl_sin(f64 x);   /* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_cos(f64 x);
void fn_800E3888(void* ip, s32 mode, f32 a, f32 b, s32 n); /* code_800d9434.c: interpolador */
void fn_800E36AC(void* out, void* ip);                      /* code_800d9434.c: paso del interpolador */
void fn_8011C548(void* gobj, int pass);                     /* dibujo (stub) */
void fn_8011BF80(void* data);
void fn_8011C65C(void* data, void* ep);
s32 fn_8011C7A4(void* data);
void fn_8011C874(void* data);
void fn_8011CB48(void* data, void* dp);
s32 fn_8011CCC0(void* data, int msg);
void* fn_8011CECC(void* c, void* data);

#define CH_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define CH_S(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define CH_H(p, o) (((gu16*)((u8*)(p) + (o)))->v)
#define CH_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define CH_OWN(l)  DP(u8, CH_W(DP(u8, (l)), 0x0))   /* dueño del enlace l (1 = centinela) */

/* quitar el enlace n+lo de su lista: lee siguiente y anterior y después escribe, como el asm */
static void ch_unlink(u8* n, u32 lo) {
    u32 nx = CH_W(n, lo + 0x4);
    u32 pv = CH_W(n, lo + 0x8);

    DP(gu32, nx + 0x8)->v = pv;
    DP(gu32, pv + 0x4)->v = nx;
}

/* poner el enlace n+lo (dueño n) al final de la lista del centinela b+s (la cola, en b+s+0x8) */
static void ch_append(u8* b, u32 s, u8* n, u32 lo) {
    u32 l = GADDR(n) + lo;

    DP(gu32, CH_W(b, s + 0x8) + 0x4)->v = l;
    CH_W(n, lo) = GADDR(n);
    CH_W(n, lo + 0x4) = GADDR(b) + s;
    CH_W(n, lo + 0x8) = CH_W(b, s + 0x8);
    CH_W(b, s + 0x8) = l;
}

static f64 ch_dmul(f64 a, f64 c) { return ppcfp_nan2(a * c, a, c); }
static f64 ch_dadd(f64 a, f64 b) { return ppcfp_nan2(a + b, a, b); }

void fn_8011BF80(void* data) {
    SLIB_M_Free__FUlPv(GADDR(lbl_80222BA8), DP(void, CH_W(data, 0x24)));
    TskFree(data);
}

void fn_8011C65C(void* data, void* ep) {
    u8* t = (u8*)data;
    u8* e = (u8*)ep;
    u32 l;

    if (e == NULL) {
        for (l = CH_W(t, 0x60); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
            u8* p = CH_OWN(l);

            ch_unlink(p, 0xC);
            ch_unlink(p, 0x24);
            ch_append(t, 0x64, p, 0x18);
        }
        for (l = CH_W(t, 0x3C); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
            u8* q = CH_OWN(l);

            ch_unlink(q, 0x50);
            ch_append(t, 0x40, q, 0x5C);
        }
        return;
    }
    for (l = CH_W(e, 0x70); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
        u8* p = CH_OWN(l);

        ch_unlink(p, 0x24);
        ch_unlink(p, 0xC);
        ch_append(t, 0x64, p, 0x18);
    }
    ch_unlink(e, 0x50);
    ch_append(t, 0x40, e, 0x5C);
}

s32 fn_8011C7A4(void* data) {
    u8* t = (u8*)data;
    s32 n = 0;
    u32 l;

    for (l = CH_W(t, 0x3C); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
        u8* e = CH_OWN(l);
        s32 k = 0;
        u32 m;

        for (m = CH_W(e, 0x70); CH_W(DP(u8, m), 0x0) != 1; m = CH_W(DP(u8, m), 0x8)) {
            u8* p = CH_OWN(m);
            s32 a = CH_S(p, 0x54) + 1;

            CH_S(p, 0x54) = a;
            if (a > CH_S(p, 0x50)) fn_800E36AC(p + 0x48, p + 0x58);
            k++;
        }
        if (k == 0) {
            ch_unlink(e, 0x50);
            ch_append(t, 0x40, e, 0x5C);
        } else {
            n++;
        }
    }
    return n;
}

void fn_8011C874(void* data) {
    u8* t = (u8*)data;
    u32 l;

    for (l = CH_W(t, 0x3C); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
        u8* e = CH_OWN(l);
        f32 step, ang;
        s32 i;
        u32 m;

        if (CH_S(e, 0xC) <= 0) continue;
        step = PPC_FDIVS(lbl_8027A67C.v, (f32)(u32)CH_H(e, 0x10));
        ang = PPC_FDIVS(PPC_FMULS(step, (f32)(s32)HSD_Rand()), lbl_8027A680.v);
        i = 0;
        for (m = CH_W(t, 0x6C); CH_W(DP(u8, m), 0x0) != 1; m = CH_W(DP(u8, m), 0x8)) {
            u8* p = CH_OWN(m);
            f32 lo, r;
            f64 sn, cs, x;
            s32 base;
            u32 h;

            ch_unlink(p, 0x18);
            ch_append(t, 0x58, p, 0xC);
            ch_append(e, 0x68, p, 0x24);
            lo = CH_F(e, 0x2C);
            {
                f32 rnd = (f32)(s32)HSD_Rand();

                r = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(CH_F(e, 0x30), lo), rnd), lbl_8027A680.v));
            }
            sn = msl_sin((f64)ang);
            x = ch_dmul(r, sn);
            cs = msl_cos((f64)ang);
            CH_F(p, 0x30) = PPC_FRSP(ch_dadd(CH_F(e, 0x34), PPC_FMSUB(r, cs, x)));
            CH_F(p, 0x34) = PPC_FADDS(CH_F(e, 0x8), CH_F(e, 0x38));
            cs = msl_cos((f64)ang);
            x = ch_dmul(r, cs);
            sn = msl_sin((f64)ang);
            x = PPC_FMADD(r, sn, x);
            ang = PPC_FADDS(ang, step);
            CH_F(p, 0x38) = PPC_FRSP(ch_dadd(CH_F(e, 0x3C), x));
            CH_F(p, 0x48) = lbl_8027A678.v;
            CH_F(p, 0x4C) = lbl_8027A684.v;
            CH_S(p, 0x54) = 0;
            base = CH_S(e, 0x14);
            h = HSD_Rand() & 0xFFFF;
            CH_S(p, 0x50) = base + PPC_DIVW((s32)((CH_W(e, 0x18) - (u32)base) * h), 0x10000);
            lo = CH_F(e, 0x24);
            h = HSD_Rand() & 0xFFFF;
            fn_800E3888(p + 0x58, 2, CH_F(e, 0x1C), CH_F(e, 0x20),
                        PPC_FCTIWZ(PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(CH_F(e, 0x28), lo), (f32)(s32)h),
                                                           lbl_8027A680.v))));
            if (++i >= (s32)CH_H(e, 0x10)) break;
        }
        CH_S(e, 0xC) = CH_S(e, 0xC) - 1;
    }
}

void fn_8011CB48(void* data, void* dp) {
    u8* t = (u8*)data;
    u8* d = (u8*)dp;
    u32 l = CH_W(t, 0x48);
    u8* e;

    if (CH_W(DP(u8, l), 0x0) == 1) return;
    e = CH_OWN(l);
    ch_unlink(e, 0x5C);
    ch_append(t, 0x34, e, 0x50);
    e[0x0] = (u8)CH_W(d, 0x0);
    CH_F(e, 0x4) = PPC_FRSP(ch_dmul(ch_dmul(lbl_8027A698.v, CH_F(d, 0x4)), lbl_8027A6A0.v));
    CH_F(e, 0x8) = PPC_FRSP(ch_dmul(ch_dmul(lbl_8027A698.v, CH_F(d, 0x8)), lbl_8027A6A0.v));
    CH_W(e, 0xC) = CH_W(d, 0xC);
    CH_H(e, 0x10) = (u16)CH_W(d, 0x10);
    CH_W(e, 0x14) = CH_W(d, 0x14);
    CH_W(e, 0x18) = CH_W(d, 0x18);
    CH_F(e, 0x1C) = (f32)CH_S(d, 0x1C);
    CH_F(e, 0x20) = (f32)CH_S(d, 0x20);
    CH_F(e, 0x24) = (f32)CH_S(d, 0x24);
    CH_F(e, 0x28) = (f32)CH_S(d, 0x28);
    CH_F(e, 0x2C) = PPC_FRSP(ch_dmul(lbl_8027A698.v, CH_F(d, 0x2C)));
    CH_F(e, 0x30) = PPC_FRSP(ch_dmul(lbl_8027A698.v, CH_F(d, 0x30)));
    CH_F(e, 0x34) = PPC_FRSP(ch_dmul(lbl_8027A698.v, CH_F(d, 0x34)));
    CH_F(e, 0x38) = PPC_FRSP(ch_dmul(lbl_8027A698.v, CH_F(d, 0x38)));
    CH_F(e, 0x3C) = PPC_FRSP(ch_dmul(lbl_8027A698.v, CH_F(d, 0x3C)));
}

s32 fn_8011CCC0(void* data, int msg) {
    u8* t = (u8*)data;
    u8* gs = lbl_8022342C;
    s32 s;

    if (msg != 0) {
        s32 id;

        if (msg & 1) {
            CH_S(t, 0x4) = 0xF0;
            return 1;
        }
        if (!(msg & 0x800)) return 0;
        id = CH_S(gs, 0x58);
        if (id == 0x3E9) {
            if (CH_W(t, 0x0) & 0x200) {
                fn_8011C65C(t, NULL);
                CH_S(t, 0x4) = 0xF8;
                return 0;
            }
            CH_S(t, 0x4) = 0xF0;
            return 1;
        }
        if (CH_S(gs, 0x54) != CH_S(t, 0x18)) return 0;
        if (id != CH_S(t, 0x14)) return 0;
        switch (CH_S(gs, 0x64)) {
        case 0:
            fn_8011CB48(t, DP(void, CH_W(gs, 0x864)));
            CH_S(t, 0x4) = 1;
            TskReciveMsg();
            break;
        case 1:
            fn_8011C65C(t, NULL);
            CH_S(t, 0x4) = 0xF8;
            TskReciveMsg();
            break;
        }
        return 0;
    }
    s = CH_S(t, 0x4);
    if (s != 0 && (s < 0xF0 || s >= 0xF2)) {
        u8* c;

        if (((gs16*)lbl_80222FB0)->v != 0) return 0;
        c = DP(u8, CH_W(t, 0xC));
        if (CH_S(c, 0x868) > 0) return 0;
        if (CH_S(c, 0x86C) > 0) return 0;
    }
    switch (s) {
    case 0:
        CH_S(t, 0x4) = 0xF8;
        break;
    case 1:
        fn_8011C874(t);
        if (fn_8011C7A4(t) == 0) CH_S(t, 0x4) = 0xF8;
        break;
    case 0xF0:
        CH_S(t, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, CH_W(t, 0x8)));
        CH_S(t, 0x4) = -1; /* T ya está libre (TskFree del liberador del GObj); el asm escribe igual */
        return 1;
    default:
        break;
    }
    return 0;
}

void* fn_8011CECC(void* c, void* data) {
    u8* d = (u8*)data;
    u8* t;
    u8* nd;
    void* fl;
    HSD_GObj* g;
    u32 size, s;
    s32 i;

    if (!(CH_W(lbl_802233A8, 0x4) & 8)) return NULL;
    if (c == NULL) return NULL;
    fl = fn_800710B0((char*)lbl_80204CE8, 0x808);
    if (fl == NULL) return NULL;
    t = (u8*)fn_80015004(0x10, GFNP(fn_8011CCC0), 0x70);
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_8011C548), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_8011BF80), t);
    memset(t, 0, 0x70);
    for (s = 0x28; s <= 0x64; s += 0xC) {
        CH_W(t, s) = 1;
        CH_W(t, s + 0x4) = GADDR(t) + s;
        CH_W(t, s + 0x8) = GADDR(t) + s;
    }
    CH_W(t, 0x0) = CH_W(d, 0x0);
    CH_W(t, 0x14) = 0x481;
    CH_W(t, 0x4) = 0;
    CH_W(t, 0xC) = GADDR(c);
    CH_W(t, 0x18) = CH_W(c, 0x4) + 1;
    CH_W(t, 0x8) = GADDR(g);
    CH_W(t, 0x10) = GADDR(fl);
    CH_W(t, 0x1C) = CH_W(d, 0x4);
    CH_W(t, 0x20) = CH_W(d, 0x8);
    size = CH_W(t, 0x20) * 0x74 + CH_W(t, 0x1C) * 0x68;
    nd = (u8*)M_Alloc_Full(lbl_80222BA8, size);
    memset(nd, 0, size);
    CH_W(t, 0x24) = GADDR(nd);
    for (i = 0; i < CH_S(t, 0x20); i++) {
        CH_W(nd, 0x68) = 1;
        CH_W(nd, 0x6C) = GADDR(nd) + 0x68;
        CH_W(nd, 0x70) = GADDR(nd) + 0x68;
        ch_append(t, 0x28, nd, 0x44);
        ch_append(t, 0x40, nd, 0x5C);
        CH_W(nd, 0x40) = GADDR(t);
        nd += 0x74;
    }
    for (i = 0; i < CH_S(t, 0x1C); i++) {
        ch_append(t, 0x4C, nd, 0x0);
        ch_append(t, 0x64, nd, 0x18);
        nd += 0x68;
    }
    return t;
}

/* RKO (15/10/26 15:52) — T5.65: fn_8011AAB8 (5 llamadas como stub en la ejecución larga, desde la VM de seq6.c), su
 * tarea fn_8011A85C con los ayudantes fn_8011A7B8, fn_80116688 y fn_80116540, y su liberador fn_80115DBC, desde el asm.
 * Otro efecto de partículas por mensajes (fichero lbl_8027A5C8 para el personaje 0x12 y lbl_8027A5C4 para el resto;
 * punteros de .sdata2), con el ciclo de vida completo; sus pasos grandes siguen en stub (ver abajo).
 *  - T (0x58 B, tarea de prioridad 0x10 con M_Alloc_Full): +0x0 flags (d+0x0; 0x200 como en fn_8011CCC0), +0x4 estado
 *    (0 → 0xF8; 1 activo; 0xF0 → 0xF1 → borrar el GObj y -1), +0x8 GObj (0x8000, p_link 0x1E, dibujo fn_80116418 en
 *    gx_link 0x19), +0xC personaje c, +0x10 fichero, +0x14 id 0x47D, +0x18 c+0x4 + 1, +0x1C/+0x20 nº de P (0xAC B) / E
 *    (0xA0 B) (d+0x4 / d+0x8), +0x24 nodos (primero los E), centinelas +0x28 (E activos), +0x34 (E libres), +0x40 (P
 *    activas) y +0x4C (P libres).
 *  - E: enlaces +0x0 (activos) y +0xC (libres), +0x18 centinela de sus P, +0x24 T, +0x28 flags (bit 0), +0x2C, +0x34
 *    s16. P: enlaces +0x0 (activas), +0xC (libres) y +0x18 (las de su E), +0x24 su E, +0x34..+0x60 cuatro vectores al
 *    azar (-1 + 2·r/65536 cada componente), +0x94 s16, +0x9C..+0xA4, +0xA8 = 0.03 + 0.07·r/65536.
 *  - fn_8011A85C(T, msg): como fn_8011CCC0 (1, 0x3E9 con o sin 0x200 —con él fn_80116540(T, NULL) y 0xF8—, personaje
 *    +0x18 e id +0x14) pero GameState +0x64 = 0 → fn_80116A2C(T, +0x864) y 1 = fn_8011674C(T, +0x864), los dos con estado
 *    1 y recibido. Sin mensaje y fuera de 0/0xF0/0xF1: en pausa o con c+0x868/+0x86C > 0, nada; si fn_8004F234(0) ≠ 0 y c
 *    acabó (0x01000000 de +0x140 con 0x04000000 de +0x12C o 0x00800000 de +0x14C), fn_80116540(T, NULL); después
 *    fn_8011A7B8(T). Luego (estado releído): 0 → 0xF8; 1 → fn_80119C0C(T) y, si fn_8011729C(T) da 0, 0xF8; 0xF0/0xF1 →
 *    fin.
 *  - fn_8011A7B8(T): con estado 1, fn_80116688(T, E) de cada E activo con el bit 0 de +0x28 si c tiene el 0x20000000
 *    de +0x12C (sin el 0x1000 de +0x154) o algo de 0x108000 en +0x128.
 *  - fn_80116688(T, e): e = NULL: cada P activa → +0x24 = 0, +0x9C..+0xA4 = 0.0, +0x94 = 0; cada E activo → +0x34 = 0,
 *    sin el bit 0 de +0x28 y +0x2C = 6. Con e: lo mismo para e y sus P (+0x24 = e).
 *  - fn_80116540(T, e): e = NULL: todas las P activas (fuera de las listas +0x18 y +0x0) a libres y todos los E activos
 *    a libres; con e, sus P y e.
 *  - fn_80115DBC(T): SLIB_M_Free de los nodos y TskFree(T).
 * Siguen en stub (se alcanzan solo con el efecto arrancado por mensaje): fn_80116A2C (0x870 B), fn_8011674C (0x2E0),
 * fn_80119C0C (0xBAC), fn_8011729C (0x293C; en stub da 0 y el efecto vuelve a 0xF8 al frame siguiente), y el dibujo
 * fn_80116418. RKO (15/10/26 20:54) — T5.66: fn_80116A2C, fn_8011674C, fn_80119C0C y fn_8011729C ya tienen C (al final,
 * con fn_800E3DC8 en code_800d9434.c); el dibujo fn_80116418 tiene C desde T5.65. */
extern const gu32 lbl_8027A5C4;   /* .sdata2: ruta del fichero (personajes ≠ 0x12) */
extern const gu32 lbl_8027A5C8;   /* .sdata2: ruta del fichero del personaje 0x12 */
extern const gf32 lbl_8027A5D4;   /* 0.0 */
extern const gf32 lbl_8027A5EC;   /* 2.0 */
extern const gf32 lbl_8027A600;   /* 65536.0 */
extern const gf32 lbl_8027A604;   /* -1.0 */
extern const gf32 lbl_8027A608;   /* 0.03 */
extern const gf32 lbl_8027A60C;   /* 0.07 */
s32 fn_8004F234(s32 x);                      /* code_8004cfac.c */
void fn_80116418(void* gobj, int pass);      /* dibujo (stub) */
void fn_80116A2C(void* data, void* d);       /* T5.66: al final */
void fn_8011674C(void* data, void* d);       /* T5.66: al final */
void fn_80119C0C(void* data);                /* T5.66: al final */
s32 fn_8011729C(void* data);                 /* T5.66: al final */
void fn_80115DBC(void* data);
void fn_80116540(void* data, void* ep);
void fn_80116688(void* data, void* ep);
void fn_8011A7B8(void* data);
s32 fn_8011A85C(void* data, int msg);
void* fn_8011AAB8(void* c, void* data);

void fn_80115DBC(void* data) {
    SLIB_M_Free__FUlPv(GADDR(lbl_80222BA8), DP(void, CH_W(data, 0x24)));
    TskFree(data);
}

void fn_80116540(void* data, void* ep) {
    u8* t = (u8*)data;
    u8* e = (u8*)ep;
    u32 l;

    if (e == NULL) {
        for (l = CH_W(t, 0x48); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
            u8* p = CH_OWN(l);

            ch_unlink(p, 0x18);
            ch_unlink(p, 0x0);
            ch_append(t, 0x4C, p, 0xC);
        }
        for (l = CH_W(t, 0x30); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
            u8* q = CH_OWN(l);

            ch_unlink(q, 0x0);
            ch_append(t, 0x34, q, 0xC);
        }
        return;
    }
    for (l = CH_W(e, 0x20); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
        u8* p = CH_OWN(l);

        ch_unlink(p, 0x18);
        ch_unlink(p, 0x0);
        ch_append(t, 0x4C, p, 0xC);
    }
    ch_unlink(e, 0x0);
    ch_append(t, 0x34, e, 0xC);
}

void fn_80116688(void* data, void* ep) {
    u8* t = (u8*)data;
    u8* e = (u8*)ep;
    u32 l;

    if (e == NULL) {
        for (l = CH_W(t, 0x48); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
            u8* p = CH_OWN(l);

            CH_W(p, 0x24) = 0;
            CH_F(p, 0x9C) = lbl_8027A5D4.v;
            CH_F(p, 0xA0) = lbl_8027A5D4.v;
            CH_F(p, 0xA4) = lbl_8027A5D4.v;
            CH_H(p, 0x94) = 0;
        }
        for (l = CH_W(t, 0x30); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
            u8* q = CH_OWN(l);

            CH_H(q, 0x34) = 0;
            CH_W(q, 0x28) = CH_W(q, 0x28) & ~1u;
            CH_W(q, 0x2C) = 6;
        }
        return;
    }
    CH_H(e, 0x34) = 0;
    CH_W(e, 0x2C) = 6;
    CH_W(e, 0x28) = CH_W(e, 0x28) & ~1u;
    for (l = CH_W(e, 0x20); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
        u8* p = CH_OWN(l);

        CH_W(p, 0x24) = GADDR(e);
        CH_F(p, 0x9C) = lbl_8027A5D4.v;
        CH_F(p, 0xA0) = lbl_8027A5D4.v;
        CH_F(p, 0xA4) = lbl_8027A5D4.v;
        CH_H(p, 0x94) = 0;
    }
}

void fn_8011A7B8(void* data) {
    u8* t = (u8*)data;
    u32 l;

    for (l = CH_W(t, 0x30); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
        u8* e = CH_OWN(l);
        u8* c;

        if (!(CH_W(e, 0x28) & 1)) continue;
        c = DP(u8, CH_W(t, 0xC));
        if ((CH_W(c, 0x154) & 0x1000) || !(CH_W(c, 0x12C) & 0x20000000)) {
            if (!(CH_W(c, 0x128) & 0x108000)) continue;
        }
        if (CH_S(t, 0x4) == 1) fn_80116688(t, e);
    }
}

s32 fn_8011A85C(void* data, int msg) {
    u8* t = (u8*)data;
    u8* gs = lbl_8022342C;
    s32 s;

    if (msg != 0) {
        s32 id;

        if (msg & 1) {
            CH_S(t, 0x4) = 0xF0;
            return 1;
        }
        if (!(msg & 0x800)) return 0;
        id = CH_S(gs, 0x58);
        if (id == 0x3E9) {
            if (CH_W(t, 0x0) & 0x200) {
                fn_80116540(t, NULL);
                CH_S(t, 0x4) = 0xF8;
                return 0;
            }
            CH_S(t, 0x4) = 0xF0;
            return 1;
        }
        if (CH_S(gs, 0x54) != CH_S(t, 0x18)) return 0;
        if (id != CH_S(t, 0x14)) return 0;
        switch (CH_S(gs, 0x64)) {
        case 0:
            fn_80116A2C(t, DP(void, CH_W(gs, 0x864)));
            CH_S(t, 0x4) = 1;
            TskReciveMsg();
            break;
        case 1:
            fn_8011674C(t, DP(void, CH_W(gs, 0x864)));
            CH_S(t, 0x4) = 1;
            TskReciveMsg();
            break;
        }
        return 0;
    }
    s = CH_S(t, 0x4);
    if (s != 0 && (s < 0xF0 || s >= 0xF2)) {
        u8* c;

        if (((gs16*)lbl_80222FB0)->v != 0) return 0;
        c = DP(u8, CH_W(t, 0xC));
        if (CH_S(c, 0x868) > 0) return 0;
        if (CH_S(c, 0x86C) > 0) return 0;
        if (fn_8004F234(0) != 0) {
            c = DP(u8, CH_W(t, 0xC)); /* el asm relee +0xC */
            if ((CH_W(c, 0x140) & 0x01000000) && ((CH_W(c, 0x12C) & 0x04000000) || (CH_W(c, 0x14C) & 0x00800000)))
                fn_80116540(t, NULL);
        }
        fn_8011A7B8(t);
    }
    switch (CH_S(t, 0x4)) {
    case 0:
        CH_S(t, 0x4) = 0xF8;
        break;
    case 1:
        fn_80119C0C(t);
        if (fn_8011729C(t) == 0) CH_S(t, 0x4) = 0xF8;
        break;
    case 0xF0:
        CH_S(t, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, CH_W(t, 0x8)));
        CH_S(t, 0x4) = -1; /* T ya está libre (TskFree del liberador del GObj); el asm escribe igual */
        return 1;
    default:
        break;
    }
    return 0;
}

/* -1 + 2·(s32)HSD_Rand()/65536 (fmuls, fdivs y fadds en ese orden) */
static f32 ch_rand_unit(void) {
    f32 r = (f32)(s32)HSD_Rand();

    return PPC_FADDS(lbl_8027A604.v, PPC_FDIVS(PPC_FMULS(lbl_8027A5EC.v, r), lbl_8027A600.v));
}

void* fn_8011AAB8(void* c, void* data) {
    u8* d = (u8*)data;
    u8* t;
    u8* nd;
    void* fl;
    HSD_GObj* g;
    u32 size, s;
    s32 i, j;

    if (!(CH_W(lbl_802233A8, 0x4) & 8)) return NULL;
    if (c == NULL) return NULL;
    if (CH_S(c, 0x1C) == 0x12) {
        fl = fn_800710B0(DP(char, lbl_8027A5C8.v), 0x808);
    } else {
        fl = fn_800710B0(DP(char, lbl_8027A5C4.v), 0x808);
    }
    if (fl == NULL) return NULL;
    t = (u8*)fn_80015004(0x10, GFNP(fn_8011A85C), 0x58);
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80116418), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_80115DBC), t);
    memset(t, 0, 0x58);
    for (s = 0x28; s <= 0x4C; s += 0xC) {
        CH_W(t, s) = 1;
        CH_W(t, s + 0x4) = GADDR(t) + s;
        CH_W(t, s + 0x8) = GADDR(t) + s;
    }
    CH_W(t, 0x0) = CH_W(d, 0x0);
    CH_W(t, 0x14) = 0x47D;
    CH_W(t, 0x4) = 0;
    CH_W(t, 0xC) = GADDR(c);
    CH_W(t, 0x18) = CH_W(c, 0x4) + 1;
    CH_W(t, 0x8) = GADDR(g);
    CH_W(t, 0x10) = GADDR(fl);
    CH_W(t, 0x1C) = CH_W(d, 0x4);
    CH_W(t, 0x20) = CH_W(d, 0x8);
    size = CH_W(t, 0x1C) * 0xAC + CH_W(t, 0x20) * 0xA0;
    nd = (u8*)M_Alloc_Full(lbl_80222BA8, size);
    memset(nd, 0, size);
    CH_W(t, 0x24) = GADDR(nd);
    for (i = 0; i < CH_S(t, 0x20); i++) {
        CH_W(nd, 0x18) = 1;
        CH_W(nd, 0x1C) = GADDR(nd) + 0x18;
        CH_W(nd, 0x20) = GADDR(nd) + 0x18;
        ch_append(t, 0x34, nd, 0xC);
        CH_W(nd, 0x24) = GADDR(t);
        nd += 0xA0;
    }
    for (i = 0; i < CH_S(t, 0x1C); i++) {
        u8* q = nd;

        ch_append(t, 0x4C, nd, 0xC);
        nd += 0xAC;
        for (j = 0; j < 4; j++) {
            CH_F(q, 0x34 + j * 0xC) = ch_rand_unit();
            CH_F(q, 0x38 + j * 0xC) = ch_rand_unit();
            CH_F(q, 0x3C + j * 0xC) = ch_rand_unit();
        }
        CH_F(q, 0xA8) = PPC_FADDS(lbl_8027A608.v,
                                  PPC_FDIVS(PPC_FMULS(lbl_8027A60C.v, (f32)(s32)HSD_Rand()), lbl_8027A600.v));
    }
    return t;
}

/* RKO (15/10/26 16:26) — T5.65: los dibujos de los dos efectos de arriba, desde el asm. Con sus GObj ya vivos (y estos en
 * stub) la ejecución larga del árbol privado los llamaba 10 812 veces cada uno. Mismo esquema que fn_801020C8
 * (code_800f7a88.c): callback GX del GObj en el pase 2 con T (gobj+0x2C) en estado 1..0xF7 y su personaje (+0xC) sin
 * +0x868 > 0; la cámara (HSD_CObjGetCurrent) se pide antes de mirar el pase; estado de GX, vértices (posición f32
 * directa y el resto como diga cada uno), cuadros por partícula y después culling 2 y HSD_StateInvalidate(-1).
 *  - fn_8011C548 / fn_8011C348 / fn_8011BFC0 (efecto de fn_8011CECC): mezcla 1/4/5, colores lbl_8027A670/674 (0), textura
 *    del fichero (+0x10, su +0x4) con imagen y paleta 0; color directo y uv por índice (lbl_80204CC8). Cada P de cada E
 *    activo: cuadro (∓E+0x4, ±E+0x8, 0) girado en y por -fn_80042254(P+0x30) (tabla de senos), escalado por P+0x4C y
 *    desplazado a P+0x30; color blanco con alfa fctiwz(P+0x48) e índice de uv = la esquina.
 *  - fn_80116418 / fn_801161F0 / fn_80115DFC (efecto de fn_8011AAB8): igual de estado pero colores lbl_8027A5CC/5D0, la
 *    imagen lbl_80203678[c+0x1C][GameCfg+0x90] y el orden texgen → tev del asm; color y uv por índice (lbl_80203668 y
 *    lbl_80203648). Cuadro de lado E+0x98 girado hacia la cámara (x por -ángulo vertical y luego y por 0x8000 - ángulo
 *    horizontal del vector ojo - objetivo, como fn_80101B08) una vez por E; cada P lo escala por su +0x98 (el asm relee
 *    con el registro de la P) y lo desplaza a P+0x28; índices de color y uv = la esquina.
 * Cada producto y suma con el orden de frA del asm. La FIFO de GX (0xCC008000) no existe en el port: las escrituras van a
 * ch_fifo_* (sin efecto hasta F7; ppcdiff --fifo las compara).
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.7 los ch_fifo_* llaman a gxfifo_* y escriben la FIFO del port
 * (include/guest/gxfifo.h), que leen gxdec, el volcado .dff (SCON4_GXFIFO_DFF) y dffview; ya no van «sin efecto». */
#include "game/sdk.h"
#include "sysdolphin/initialize.h"
extern u8 lbl_80203648[];          /* .data: uv por índice del efecto de fn_8011AAB8 */
extern u8 lbl_80203668[];          /* .data: colores por índice del mismo */
extern u8 lbl_80203678[];          /* .data: imagen por personaje (0x84 B) y escena (palabra) */
extern u8 lbl_80204CC8[];          /* .data: uv por índice del efecto de fn_8011CECC */
extern u8 lbl_802261D8[];          /* GameCfg (+0x90 escena) */
extern const GXColor lbl_8027A5CC; /* 0x80808040 */
extern const GXColor lbl_8027A5D0; /* 0xFFFFFFFF */
extern const GXColor lbl_8027A670; /* 0x00000000 */
extern const GXColor lbl_8027A674; /* 0x00000000 */
extern gu32 lbl_8027703C;          /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000 entradas) */
void HSD_StateInvalidate(int what);
void PSMTXIdentity(f32* m);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
s32 fn_80042254(gf32* v);          /* chr_phys.c: ángulo horizontal de un vector (0x10000 = 360°) */
s32 fn_800421C4(gf32* v);          /* chr_phys.c: ángulo vertical de un vector */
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
void fn_80115DFC(void* cobj, void* data);
void fn_801161F0(void* cobj, void* data);
void fn_80116418(void* gobj, int pass);
void fn_8011BFC0(void* cobj, void* data);
void fn_8011C348(void* cobj, void* data);
void fn_8011C548(void* gobj, int pass);

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void ch_fifo_f32(f32 v) { gxfifo_f32(v); }
static void ch_fifo_u8(u8 v) { gxfifo_u8(v); }

/* seno de la tabla lbl_8027703C para el índice a (ya >> 2; rlwinm 2,16,29) */
#define CH_SIN(a) (DP(gf32, lbl_8027703C.v + (((u32)(a) << 2) & 0xFFFC))->v)

/* las 4 esquinas (-w, h, 0), (w, h, 0), (w, -h, 0), (-w, -h, 0) (fneg = cambio de signo) */
static void ch_quad(gf32* q, f32 w, f32 h, f32 z) {
    q[0].v = -w;
    q[1].v = h;
    q[2].v = z;
    q[3].v = w;
    q[4].v = h;
    q[5].v = z;
    q[6].v = w;
    q[7].v = -h;
    q[8].v = z;
    q[9].v = -w;
    q[10].v = -h;
    q[11].v = z;
}

void fn_8011C348(void* cobj, void* data) {
    u8* t = (u8*)data;
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027A670);
    GXSetChanMatColor(4, lbl_8027A674);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetNumTevStages(1);
    fn_800E592C(DP(void, CH_W(DP(u8, CH_W(t, 0x10)), 0x4)), 0, 0, 0, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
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

void fn_8011BFC0(void* cobj, void* data) {
    u8* t = (u8*)data;
    u32 l;

    (void)cobj;
    for (l = CH_W(t, 0x3C); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
        u8* e = CH_OWN(l);
        gf32 q[12];
        u32 m;

        ch_quad(q, CH_F(e, 0x4), CH_F(e, 0x8), lbl_8027A678.v);
        for (m = CH_W(e, 0x70); CH_W(DP(u8, m), 0x0) != 1; m = CH_W(DP(u8, m), 0x8)) {
            u8* p = CH_OWN(m);
            gf32 M[12], R[12], o[12];
            f32 k, v[12];
            s32 a, i;
            u8 al;

            PSMTXIdentity((f32*)M);
            a = (s32)(0u - (u32)fn_80042254((gf32*)(p + 0x30)) + 2) >> 2;
            PSMTXRotTrig((f32*)R, 'y', CH_SIN(a), CH_SIN(a + 0x1000));
            PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
            PSMTXMultVec((f32*)M, (void*)&q[0], (void*)&o[0]);
            PSMTXMultVec((f32*)M, (void*)&q[3], (void*)&o[3]);
            PSMTXMultVec((f32*)M, (void*)&q[6], (void*)&o[6]);
            PSMTXMultVec((f32*)M, (void*)&q[9], (void*)&o[9]);
            k = CH_F(p, 0x4C);
            al = (u8)PPC_FCTIWZ(CH_F(p, 0x48));
            for (i = 0; i < 12; i++) v[i] = PPC_FADDS(CH_F(p, 0x30 + 4 * (i % 3)), PPC_FMULS(o[i].v, k));
            GXBegin(0x80, 0, 4);
            for (i = 0; i < 4; i++) {
                ch_fifo_f32(v[3 * i + 0]);
                ch_fifo_f32(v[3 * i + 1]);
                ch_fifo_f32(v[3 * i + 2]);
                ch_fifo_u8(0xFF);
                ch_fifo_u8(0xFF);
                ch_fifo_u8(0xFF);
                ch_fifo_u8(al);
                ch_fifo_u8((u8)i);
            }
        }
    }
}

void fn_8011C548(void* gobj, int pass) {
    u32 ta = CH_W(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;
    s32 st;

    if ((u32)pass != 2) return;
    t = DP(u8, ta); /* el asm no lo desreferencia hasta aquí */
    st = CH_S(t, 0x4);
    if (st < 1) return;
    if (st >= 0xF8) return;
    if (CH_S(DP(u8, CH_W(t, 0xC)), 0x868) > 0) return;
    fn_8011C348(cobj, t);
    GXSetArray(0xD, lbl_80204CC8, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_8011BFC0(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

void fn_801161F0(void* cobj, void* data) {
    u8* t = (u8*)data;
    gf32 m[12];
    u32 img;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027A5CC);
    GXSetChanMatColor(4, lbl_8027A5D0);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
    img = DP(gu32, GADDR(lbl_80203678) + CH_W(DP(u8, CH_W(t, 0xC)), 0x1C) * 0x84u +
                       ((u32)((gs32*)(lbl_802261D8 + 0x90))->v << 2))->v;
    fn_800E592C(DP(void, CH_W(DP(u8, CH_W(t, 0x10)), 0x4)), (s32)img, 0, 0, 0);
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

void fn_80115DFC(void* cobj, void* data) {
    u8* t = (u8*)data;
    u8* eye = DP(u8, CH_W(cobj, 0x24));
    u8* tar = DP(u8, CH_W(cobj, 0x28));
    gf32 v[3], R[12], M[12];
    s32 ay, ax, a;
    u32 l;

    PSMTXIdentity((f32*)M);
    v[0].v = PPC_FSUBS(CH_F(eye, 0xC), CH_F(tar, 0xC));
    v[1].v = PPC_FSUBS(CH_F(eye, 0x10), CH_F(tar, 0x10));
    v[2].v = PPC_FSUBS(CH_F(eye, 0x14), CH_F(tar, 0x14));
    ay = fn_80042254(v);
    ax = fn_800421C4(v);
    a = (s32)(0u - (u32)ax + 2) >> 2;
    PSMTXRotTrig((f32*)R, 'x', CH_SIN(a), CH_SIN(a + 0x1000));
    PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
    a = (s32)(0x8000u - (u32)ay + 2) >> 2;
    PSMTXRotTrig((f32*)R, 'y', CH_SIN(a), CH_SIN(a + 0x1000));
    PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
    for (l = CH_W(t, 0x30); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
        u8* e = CH_OWN(l);
        gf32 q[12];
        u32 m;

        ch_quad(q, CH_F(e, 0x98), CH_F(e, 0x98), lbl_8027A5D4.v);
        PSMTXMultVec((f32*)M, (void*)&q[0], (void*)&q[0]);
        PSMTXMultVec((f32*)M, (void*)&q[3], (void*)&q[3]);
        PSMTXMultVec((f32*)M, (void*)&q[6], (void*)&q[6]);
        PSMTXMultVec((f32*)M, (void*)&q[9], (void*)&q[9]);
        for (m = CH_W(e, 0x20); CH_W(DP(u8, m), 0x0) != 1; m = CH_W(DP(u8, m), 0x8)) {
            u8* p = CH_OWN(m);
            f32 k, w[12];
            s32 i;

            GXBegin(0x80, 0, 4);
            k = CH_F(p, 0x98);
            for (i = 0; i < 12; i++) w[i] = PPC_FADDS(CH_F(p, 0x28 + 4 * (i % 3)), PPC_FMULS(q[i].v, k));
            for (i = 0; i < 4; i++) {
                ch_fifo_f32(w[3 * i + 0]);
                ch_fifo_f32(w[3 * i + 1]);
                ch_fifo_f32(w[3 * i + 2]);
                ch_fifo_u8((u8)i);
                ch_fifo_u8((u8)i);
            }
        }
    }
}

void fn_80116418(void* gobj, int pass) {
    u32 ta = CH_W(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;
    s32 st;

    if ((u32)pass != 2) return;
    t = DP(u8, ta); /* el asm no lo desreferencia hasta aquí */
    st = CH_S(t, 0x4);
    if (st < 1) return;
    if (st >= 0xF8) return;
    if (CH_S(DP(u8, CH_W(t, 0xC)), 0x868) > 0) return;
    fn_801161F0(cobj, t);
    GXSetArray(0xB, lbl_80203668, 4);
    GXSetArray(0xD, lbl_80203648, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 2);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_80115DFC(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* RKO (15/10/26 20:26) — T5.66: fn_80116A2C, desde el asm: arranque de un emisor E del efecto de fn_8011AAB8 (lo llama la
 * tarea fn_8011A85C con el mensaje 0x800 de GameState +0x64 = 0 y los parámetros d = GameState +0x864). Según el tipo
 * d+0x0 (cmplwi: > 12, nada; tabla de salto jumptable_80213718) toma el último E libre (centinela T+0x34, cola en +0x3C;
 * con la lista vacía, nada), lo pasa a activos (T+0x28) y le copia los parámetros de d:
 *  - 0 y 2 (3 huecos), 1 (3 y el primer punto llevado al mundo: PSMTXMultVec con la matriz E+0x3C sobre E+0x4C y la y
 *    del suelo, fn_80062090, en E+0x50), 3 y 5 (4 huecos), 4 (4 y lo mismo que 1): E+0x2C tipo, +0x28/+0x30 palabras,
 *    +0x34/+0x36/+0x38 (s16) d+0xC/+0x10/+0x14, +0x98 = d+0x18·0.1·0.5 (en doble), +0x9C = d+0x1C; por hueco i (bloques
 *    de 0x24 B desde d): matriz (fn_80114B0C con el +0x114 y el +0x110 del personaje T+0xC, hueco d+0x20 y alternativa
 *    d+0x24; en crudo) en E+0x3C + 4i, punto ·0.1 (d+0x28.. sin el bit 0x4 del +0x114, d+0x34.. con él) en E+0x4C + 0xCi
 *    y escala d+0x40·0.1 en E+0x7C + 4i;
 *  - 7 (personaje T+0xC) y 8 (su otro: +0x954, o +0x40 si es 0): un hueco con los campos de d en otro orden, +0x28 sin
 *    el bit 0, +0x8C..+0x94 = d+0x38..+0x40, y el paso a activos al final;
 *  - 12: sin huecos (+0x34 = 1, +0x98, +0x36/+0x38), +0x28 sin el bit 0, paso a activos al final;
 *  - 6, 9, 10 y 11: nada.
 * Las multiplicaciones por 0.1 y 0.5 son fmul en doble con frsp; las copias de floats sin aritmética van como palabras. */
extern const gf64 lbl_8027A5E0;   /* 0.5 */
void PSMTXMultVec(const f32* m, const void* src, void* dst);

/* 0.1·x (fmul en doble con el NaN de frA y frsp) */
static f32 ch_tenth(f32 x) { return PPC_FRSP(ch_dmul(lbl_8027A5D8.v, x)); }

/* E de los tipos 0-5: n huecos; con wv, el primer punto al mundo y la y del suelo */
static void ch_emit_slots(u8* t, u8* d, u8* e, s32 n, int wv) {
    s32 i;

    ch_unlink(e, 0xC);
    ch_append(t, 0x28, e, 0x0);
    CH_W(e, 0x2C) = CH_W(d, 0x0);
    CH_W(e, 0x28) = CH_W(d, 0x4);
    CH_W(e, 0x30) = CH_W(d, 0x8);
    CH_H(e, 0x34) = (u16)CH_W(d, 0xC);
    CH_H(e, 0x36) = (u16)CH_W(d, 0x10);
    CH_H(e, 0x38) = (u16)CH_W(d, 0x14);
    CH_F(e, 0x98) = PPC_FRSP(ch_dmul(ch_dmul(lbl_8027A5D8.v, CH_F(d, 0x18)), lbl_8027A5E0.v));
    CH_W(e, 0x9C) = CH_W(d, 0x1C);
    for (i = 0; i < n; i++) {
        u8* s = d + 0x24 * i;
        u8* c = DP(u8, CH_W(t, 0xC));
        u32 so;

        CH_W(e, 0x3C + 4 * i) =
            GA_RAW(fn_80114B0C(DP(void, CH_W(c, 0x114)), DP(void, CH_W(c, 0x110)), CH_S(s, 0x20), CH_S(s, 0x24)));
        c = DP(u8, CH_W(t, 0xC));
        so = (CH_W(DP(u8, CH_W(c, 0x114)), 0x0) & 4) ? 0x34 : 0x28;
        CH_F(e, 0x4C + 0xC * i) = ch_tenth(CH_F(s, so));
        CH_F(e, 0x50 + 0xC * i) = ch_tenth(CH_F(s, so + 0x4));
        CH_F(e, 0x54 + 0xC * i) = ch_tenth(CH_F(s, so + 0x8));
        CH_F(e, 0x7C + 4 * i) = ch_tenth(CH_F(s, 0x40));
    }
    if (wv) {
        PSMTXMultVec(DP(f32, CH_W(e, 0x3C)), e + 0x4C, e + 0x4C);
        CH_F(e, 0x50) = fn_80062090();
    }
}

void fn_80116A2C(void* data, void* dp) {
    u8* t = (u8*)data;
    u8* d = (u8*)dp;
    u32 k = CH_W(d, 0x0), l;
    u8* e;
    u8* c;

    switch (k) {
    case 0:
    case 2:
    case 1:
    case 3:
    case 5:
    case 4:
        l = CH_W(t, 0x3C);
        if (CH_W(DP(u8, l), 0x0) == 1) break;
        e = CH_OWN(l);
        ch_emit_slots(t, d, e, (k == 0 || k == 1 || k == 2) ? 3 : 4, k == 1 || k == 4);
        break;
    case 7:
    case 8:
        c = DP(u8, CH_W(t, 0xC));
        if (k != 7) {
            u32 o = CH_W(c, 0x954);

            if (o == 0) o = CH_W(c, 0x40);
            c = DP(u8, o);
        }
        l = CH_W(t, 0x3C);
        if (CH_W(DP(u8, l), 0x0) == 1) break;
        e = CH_OWN(l);
        CH_W(e, 0x2C) = k;
        CH_W(e, 0x28) = CH_W(d, 0x4);
        CH_W(e, 0x28) = CH_W(e, 0x28) & ~1u;
        CH_W(e, 0x30) = CH_W(d, 0x8);
        CH_H(e, 0x34) = (u16)CH_W(d, 0xC);
        CH_F(e, 0x98) = PPC_FRSP(ch_dmul(ch_dmul(lbl_8027A5D8.v, CH_F(d, 0x10)), lbl_8027A5E0.v));
        CH_W(e, 0x3C) =
            GA_RAW(fn_80114B0C(DP(void, CH_W(c, 0x114)), DP(void, CH_W(c, 0x110)), CH_S(d, 0x14), CH_S(d, 0x18)));
        {
            u32 so = (CH_W(DP(u8, CH_W(c, 0x114)), 0x0) & 4) ? 0x28 : 0x1C;

            CH_F(e, 0x4C) = ch_tenth(CH_F(d, so));
            CH_F(e, 0x50) = ch_tenth(CH_F(d, so + 0x4));
            CH_F(e, 0x54) = ch_tenth(CH_F(d, so + 0x8));
        }
        CH_F(e, 0x7C) = ch_tenth(CH_F(d, 0x34));
        CH_W(e, 0x8C) = CH_W(d, 0x38);
        CH_W(e, 0x90) = CH_W(d, 0x3C);
        CH_W(e, 0x94) = CH_W(d, 0x40);
        ch_unlink(e, 0xC);
        ch_append(t, 0x28, e, 0x0);
        break;
    case 12:
        l = CH_W(t, 0x3C);
        if (CH_W(DP(u8, l), 0x0) == 1) break;
        e = CH_OWN(l);
        CH_W(e, 0x2C) = k;
        CH_W(e, 0x28) = CH_W(d, 0x4);
        CH_W(e, 0x28) = CH_W(e, 0x28) & ~1u;
        CH_W(e, 0x30) = CH_W(d, 0x8);
        CH_H(e, 0x34) = 1;
        CH_F(e, 0x98) = PPC_FRSP(ch_dmul(ch_dmul(lbl_8027A5D8.v, CH_F(d, 0xC)), lbl_8027A5E0.v));
        CH_H(e, 0x36) = (u16)CH_W(d, 0x10);
        CH_H(e, 0x38) = (u16)CH_W(d, 0x14);
        ch_unlink(e, 0xC);
        ch_append(t, 0x28, e, 0x0);
        break;
    default:
        break;
    }
}

/* RKO (15/10/26 20:31) — T5.66: fn_80119C0C, desde el asm: disparo de los emisores del efecto de fn_8011AAB8 (paso del
 * estado 1 de la tarea fn_8011A85C). Por cada E activo (desde la cola T+0x30) con disparos +0x34 > 0 (lha): según el tipo
 * +0x2C (cmplwi: > 12, nada; tabla jumptable_80213780) saca P libres (desde la cola T+0x54; cada una pasa a activas,
 * T+0x40, y a las de E, E+0x18) y les pone los puntos; después +0x34 − 1.
 *  - 0/1 (3 puntos) y 3/4 (4): punto k = P+0x34 + 0xC·k (vector unidad al azar) · escala E+0x7C + 4·k (fmuls), en
 *    P+0x64 + 0xC·k; +0x94 = vida al azar entre E+0x36 y E+0x38 (s16, mullw y srawi/addze), +0x96 = 0, +0xA0 = 0.0,
 *    +0x98 = 1.0; hasta E+0x30 P (cmpw + beq: con E+0x30 ≤ 0, todas las libres).
 *  - 2 (3) y 5 (4): igual, más el punto de cada hueco en el mundo (PSMTXMultVec con la matriz E+0x3C + 4·k sobre
 *    E+0x4C + 0xC·k, hecho una vez por E antes de sacar P; fadds mundo + punto) y la y del suelo (fn_80062090) en la
 *    y del último punto (P+0x80 / P+0x8C). El 5 acaba con ≥ (bge).
 *  - 7/8: punto base = fn_800E3DC8 (traslación de la matriz E+0x3C más E+0x4C girado −c+0x1B0; c = T+0xC); P+0x28 = base
 *    + P+0x34·E+0x7C (que queda en P+0x64), velocidad +0x9C/+0xA4 al azar en ±E+0x8C y +0xA0 = −(E+0x90..E+0x94 al azar),
 *    +0x94 = 0, +0x98 = 1.0; hasta ≥ E+0x30.
 *  - 10 (3) y 11 (4): sin sacar P, a cada P de E (desde la cola E+0x20; enlace P+0x18): P+0x64 = P+0x28 (copia),
 *    puntos 1.. reescalados, vida nueva y +0x96 = 0.
 *  - 12: camino de huesos de lbl_80203404 (s16) y escalas lbl_80203424: hueso j con fn_80114B0C (c+0x114, c+0x110, h, h),
 *    base = su traslación; P+0x28 = base + P+0x34·E+0x7C, +0x9C..+0xA4 = 0, +0x98 = 1.0, vida; cada E+0x30 P pasa al
 *    hueso siguiente (E+0x7C = su escala); hasta 15·E+0x30 P.
 *  - 6, 9: nada (solo + 0x34 − 1).
 * Los azares son (s32)HSD_Rand() con fmuls/fdivs por 65536 en el orden del asm; las copias de floats van como palabras. */
extern const gf32 lbl_8027A5E8;   /* 1.0 */
extern u8 lbl_80203404[];         /* .data: huesos del camino (s16) */
extern u8 lbl_80203424[];         /* .data: escala de cada hueso (f32) */
void fn_800E3DC8(void* out, void* m, s32 a, void* v);   /* code_800d9434.c: base girada (bloque en build/t566/restosB) */

static void ch_take_p(u8* t, u8* e, u8* p) {
    ch_unlink(p, 0xC);
    ch_append(t, 0x40, p, 0x0);
    ch_append(e, 0x18, p, 0x18);
}

/* vida al azar entre E+0x36 y E+0x38 (s16): mín. + (máx. − mín.)·(r & 0xFFFF) / 65536 (mullw; srawi + addze) */
static u16 ch_life(u8* e) {
    s32 mn = (s16)CH_H(e, 0x36), mx;
    u32 r = HSD_Rand();

    mx = (s16)CH_H(e, 0x38);
    return (u16)(mn + (s32)((u32)(mx - mn) * (r & 0xFFFFu)) / 0x10000);
}

/* puntos k0..n−1 de P: P+0x34 + 0xC·k · E+0x7C + 4·k en P+0x64 + 0xC·k; con wv, más el punto del mundo (fadds wv + p,
 * releyendo lo guardado) */
static void ch_scale_p(u8* e, u8* p, s32 k0, s32 n, const gf32* wv) {
    s32 k;

    for (k = k0; k < n; k++) {
        u32 o = 0xC * (u32)k;
        f32 s = CH_F(e, 0x7C + 4 * k);

        CH_F(p, 0x64 + o) = PPC_FMULS(CH_F(p, 0x34 + o), s);
        CH_F(p, 0x68 + o) = PPC_FMULS(CH_F(p, 0x38 + o), s);
        CH_F(p, 0x6C + o) = PPC_FMULS(CH_F(p, 0x3C + o), s);
        if (wv != NULL) {
            CH_F(p, 0x64 + o) = PPC_FADDS(wv[3 * k].v, CH_F(p, 0x64 + o));
            CH_F(p, 0x68 + o) = PPC_FADDS(wv[3 * k + 1].v, CH_F(p, 0x68 + o));
            CH_F(p, 0x6C + o) = PPC_FADDS(wv[3 * k + 2].v, CH_F(p, 0x6C + o));
        }
    }
}

/* tipos 0-5: n puntos (con wv, del mundo y suelo en la y del último); ge = acaba con ≥ (bge) en vez de = (beq) */
static void ch_shoot(u8* t, u8* e, s32 n, const gf32* wv, int ge) {
    u32 l;
    s32 cnt = 0;

    for (l = CH_W(t, 0x54); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
        u8* p = CH_OWN(l);

        ch_take_p(t, e, p);
        ch_scale_p(e, p, 0, n, wv);
        if (wv != NULL) CH_F(p, 0x68 + 0xC * (u32)(n - 1)) = fn_80062090();
        CH_H(p, 0x94) = ch_life(e);
        CH_H(p, 0x96) = 0;
        CH_F(p, 0xA0) = lbl_8027A5D4.v;
        CH_F(p, 0x98) = lbl_8027A5E8.v;
        cnt++;
        if (ge ? cnt >= CH_S(e, 0x30) : cnt == CH_S(e, 0x30)) break;
    }
}

/* −a + (a + a)·azar/65536 */
static f32 ch_rand_sym(f32 a) {
    f32 r = (f32)(s32)HSD_Rand();

    return PPC_FADDS(-a, PPC_FDIVS(PPC_FMULS(PPC_FADDS(a, a), r), lbl_8027A600.v));
}

void fn_80119C0C(void* data) {
    u8* t = (u8*)data;
    u32 le;

    for (le = CH_W(t, 0x30); CH_W(DP(u8, le), 0x0) != 1; le = CH_W(DP(u8, le), 0x8)) {
        u8* e = CH_OWN(le);
        u32 typ;

        if ((s16)CH_H(e, 0x34) <= 0) continue;
        typ = CH_W(e, 0x2C);
        switch (typ) {
        case 0:
        case 1:
            ch_shoot(t, e, 3, NULL, 0);
            break;
        case 3:
        case 4:
            ch_shoot(t, e, 4, NULL, 0);
            break;
        case 2:
        case 5: {
            gf32 wv[12];   /* sp+0x8 */
            s32 n = (typ == 2) ? 3 : 4, k;

            for (k = 0; k < n; k++) {
                PSMTXMultVec(DP(f32, CH_W(e, 0x3C + 4 * k)), e + 0x4C + 0xC * k, (void*)&wv[3 * k]);
            }
            ch_shoot(t, e, n, wv, typ == 5);
            break;
        }
        case 7:
        case 8: {
            gf32 b[3] = {{0}, {0}, {0}};   /* sp+0x8; a 0 por si fn_800E3DC8 sigue en stub (no escribe; el asm leería su pila) */
            u32 l;
            s32 cnt = 0;

            fn_800E3DC8((void*)b, DP(void, CH_W(e, 0x3C)), (s32)(0u - CH_W(DP(u8, CH_W(t, 0xC)), 0x1B0)), e + 0x4C);
            for (l = CH_W(t, 0x54); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
                u8* p = CH_OWN(l);
                f32 a, lo;

                ch_take_p(t, e, p);
                ch_scale_p(e, p, 0, 1, NULL);
                CH_F(p, 0x28) = PPC_FADDS(b[0].v, CH_F(p, 0x64));
                CH_F(p, 0x2C) = PPC_FADDS(b[1].v, CH_F(p, 0x68));
                CH_F(p, 0x30) = PPC_FADDS(b[2].v, CH_F(p, 0x6C));
                CH_F(p, 0x9C) = ch_rand_sym(CH_F(e, 0x8C));
                lo = CH_F(e, 0x90);
                {
                    f32 r = (f32)(s32)HSD_Rand();

                    a = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(CH_F(e, 0x94), lo), r), lbl_8027A600.v));
                }
                CH_F(p, 0xA0) = -a;
                CH_F(p, 0xA4) = ch_rand_sym(CH_F(e, 0x8C));
                CH_H(p, 0x94) = 0;
                CH_F(p, 0x98) = lbl_8027A5E8.v;
                cnt++;
                if (cnt >= CH_S(e, 0x30)) break;
            }
            break;
        }
        case 10:
        case 11: {
            u32 l;

            for (l = CH_W(e, 0x20); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
                u8* p = CH_OWN(l);

                CH_W(p, 0x64) = CH_W(p, 0x28);
                CH_W(p, 0x68) = CH_W(p, 0x2C);
                CH_W(p, 0x6C) = CH_W(p, 0x30);
                ch_scale_p(e, p, 1, (typ == 10) ? 3 : 4, NULL);
                CH_H(p, 0x94) = ch_life(e);
                CH_H(p, 0x96) = 0;
            }
            break;
        }
        case 12: {
            u32 l, ha = GADDR(lbl_80203404), sa = GADDR(lbl_80203424), m;
            gf32 b[3];   /* sp+0x8: traslación del hueso (copiada como palabras) */
            s32 j = 0, cnt = 0;
            u8* c = DP(u8, CH_W(t, 0xC));
            s32 h = DP(gs16, ha)->v;

            m = GA_RAW(fn_80114B0C(DP(void, CH_W(c, 0x114)), DP(void, CH_W(c, 0x110)), h, h));
            ((gu32*)(void*)&b[0])->v = DP(gu32, m + 0xC)->v;
            ((gu32*)(void*)&b[1])->v = DP(gu32, m + 0x1C)->v;
            ((gu32*)(void*)&b[2])->v = DP(gu32, m + 0x2C)->v;
            CH_W(e, 0x7C) = DP(gu32, sa)->v;
            for (l = CH_W(t, 0x54); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
                u8* p = CH_OWN(l);
                f32 s, x, y, z;

                ch_take_p(t, e, p);
                s = CH_F(e, 0x7C);
                x = PPC_FMULS(CH_F(p, 0x34), s);
                y = PPC_FMULS(CH_F(p, 0x38), s);
                z = PPC_FMULS(CH_F(p, 0x3C), s);
                CH_F(p, 0x28) = PPC_FADDS(b[0].v, x);
                CH_F(p, 0x2C) = PPC_FADDS(b[1].v, y);
                CH_F(p, 0x30) = PPC_FADDS(b[2].v, z);
                CH_F(p, 0x9C) = lbl_8027A5D4.v;
                CH_F(p, 0xA0) = lbl_8027A5D4.v;
                CH_F(p, 0xA4) = lbl_8027A5D4.v;
                CH_F(p, 0x98) = lbl_8027A5E8.v;
                CH_H(p, 0x94) = ch_life(e);
                j++;
                if (j >= CH_S(e, 0x30)) {
                    sa += 4;
                    ha += 2;
                    h = DP(gs16, ha)->v;
                    c = DP(u8, CH_W(t, 0xC));
                    m = GA_RAW(fn_80114B0C(DP(void, CH_W(c, 0x114)), DP(void, CH_W(c, 0x110)), h, h));
                    j = 0;
                    ((gu32*)(void*)&b[0])->v = DP(gu32, m + 0xC)->v;
                    ((gu32*)(void*)&b[1])->v = DP(gu32, m + 0x1C)->v;
                    ((gu32*)(void*)&b[2])->v = DP(gu32, m + 0x2C)->v;
                    CH_W(e, 0x7C) = DP(gu32, sa)->v;
                }
                cnt++;
                if (cnt >= (s32)((u32)CH_W(e, 0x30) * 15)) break;
            }
            break;
        }
        default:
            break;
        }
        CH_H(e, 0x34) = (u16)(CH_H(e, 0x34) - 1);
    }
}

/* RKO (15/10/26 20:45) — T5.66: fn_8011729C y call_PSMTXMultVec, desde el asm: movimiento de las partículas del efecto de
 * fn_8011AAB8 (estado 1 de la tarea fn_8011A85C, tras el disparo fn_80119C0C; como stub daba 0 y el efecto pasaba a 0xF8
 * al frame siguiente). Por cada E activo (desde la cola T+0x30), según su tipo +0x2C (cmplwi: > 12 = sin P), recorre sus P
 * (desde la cola E+0x20; enlace P+0x18) y cuenta cuántas tiene; un E sin P sale de activos (fn_800EEC18) y vuelve a libres
 * (fn_800EED0C con T+0x34). Devuelve cuántos E siguen.
 *  - 0-5: curva de Bézier (0-2 cuadrática de 3 puntos, 3-5 cúbica de 4) en t = +0x96 / +0x94 (s16; +0x96 sube 1 antes):
 *    punto k = base k de E + P+0x64 + 0xC·k (base: 0 y 3, la matriz E+0x3C + 4·k por E+0x4C + 0xC·k; 1 y 4, la primera es
 *    E+0x4C tal cual) o, en 2 y 5, solo P+0x64 + 0xC·k; pesos (1−t)², 2(1−t)t, t² o (1−t)³, 3(1−t)²t, 3(1−t)t², t³ (fmuls
 *    en el orden del asm) y la suma en P+0x28 con fn_8007A7F4/fn_8007A81C. Alfa +0x98 según los flags E+0x28: 0x2 → t,
 *    0x4 → 1−t (los dos con mínimo E+0x9C; fcmpo + bge: NaN pasa), 0x8 → 2t hasta 1.0 con t ≤ 0.5 y 1 − 2(t − 0.5)
 *    (fnmsubs) con mínimo E+0x9C si no; sin ninguno, no se toca. Con +0x96 > +0x94, la P se acaba: sale de las listas de E
 *    y de activas y vuelve a libres (T+0x4C).
 *  - 10/11: igual con la primera base = P+0x64 (su salida) y el alfa de 0x4.
 *  - 9: solo cuenta como vivo.
 *  - 6, 7, 8, 12: caída. Vida +0x94 − 1; con ella < 0, velocidad +0xA0 += gravedad +0xA8 (tope por personaje en
 *    lbl_802035A0[c+0x1C], que el asm copia a su pila; un índice ≥ 42 leería otra cosa de esa pila) y P+0x28 −= P+0x9C
 *    (fn_8007A788). Con el flag 0x10, solo cae lo que está por encima del suelo (fn_80062090; lo que no, «posada») y no
 *    baja de él; si todas están posadas, tipo 9. Sin el flag, la que queda por debajo del suelo se acaba. */
extern u8 lbl_802035A0[];         /* .data: tope de la velocidad de caída por personaje (42 f32) */
extern const gf32 lbl_8027A5F0;   /* 0.5 */
extern const gf32 lbl_8027A5F4;   /* 3.0 */
void dJointSetCharacterNoMotionDirection(gf32* d, gf32* s);   /* vecutil.c: copia de 3 floats */
void fn_8007A788(gf32* d, gf32* a, gf32* b);                  /* vecutil.c: d = a − b */
void fn_8007A7F4(gf32* d, gf32* a, f32 k);                    /* vecutil.c: d = a·k */
void fn_8007A81C(gf32* d, gf32* a, gf32* b);                  /* vecutil.c: d = a + b */
void fn_800EEC18(void* n);                                    /* code_800e657c.c: desenganchar */
void fn_800EED0C(void* data, void* node, void* list);         /* code_800e657c.c: enganchar al final */
void call_PSMTXMultVec(void* out, f32* m, void* v);
s32 fn_8011729C(void* data);

/* PSMTXMultVec con los argumentos en otro orden: out = m·v */
void call_PSMTXMultVec(void* out, f32* m, void* v) {
    PSMTXMultVec(m, v, out);
}

/* fin de una P: fuera de la lista de su E y de activas, y a libres */
static void ch_p_end(u8* t, u8* p) {
    fn_800EEC18(p + 0x18);
    fn_800EEC18(p);
    fn_800EED0C(p, p + 0xC, t + 0x4C);
}

/* una P sobre la curva de n puntos: los ncopy primeros, copia de P+0x64 + 0xC·k; el resto, cp[k] + P+0x64 + 0xC·k;
 * alfa: 0 nada, 1 t, 2 1−t, 3 flag 0x8 */
static void ch_curve_p(u8* t, u8* e, u8* p, s32 n, s32 ncopy, gf32* cp, s32 amode) {
    gf32 ctl[12], acc[12];   /* sp+0x38.. y sp+0x8.. */
    f32 tt, u;
    s32 k;

    CH_W(p, 0x24) = GADDR(e);
    CH_H(p, 0x96) = (u16)(CH_H(p, 0x96) + 1);
    for (k = 0; k < n; k++) {
        gf32* s = (gf32*)(p + 0x64 + 0xC * k);

        if (k < ncopy) {
            dJointSetCharacterNoMotionDirection(&ctl[3 * k], s);
        } else {
            fn_8007A81C(&ctl[3 * k], &cp[3 * k], s);
        }
    }
    tt = PPC_FDIVS((f32)(s32)(s16)CH_H(p, 0x96), (f32)(s32)(s16)CH_H(p, 0x94));
    u = PPC_FSUBS(lbl_8027A5E8.v, tt);
    if (n == 3) {
        fn_8007A7F4(&acc[0], &ctl[0], PPC_FMULS(u, u));
        fn_8007A7F4(&acc[3], &ctl[3], PPC_FMULS(PPC_FMULS(lbl_8027A5EC.v, u), tt));
        fn_8007A7F4(&acc[6], &ctl[6], PPC_FMULS(tt, tt));
        fn_8007A81C(&acc[0], &acc[0], &acc[3]);
        fn_8007A81C((gf32*)(p + 0x28), &acc[0], &acc[6]);
    } else {
        f32 uu = PPC_FMULS(u, u), t2;

        fn_8007A7F4(&acc[0], &ctl[0], PPC_FMULS(u, uu));
        fn_8007A7F4(&acc[3], &ctl[3], PPC_FMULS(tt, PPC_FMULS(lbl_8027A5F4.v, uu)));
        t2 = PPC_FMULS(tt, tt);
        fn_8007A7F4(&acc[6], &ctl[6], PPC_FMULS(PPC_FMULS(lbl_8027A5F4.v, u), t2));
        fn_8007A7F4(&acc[9], &ctl[9], PPC_FMULS(tt, t2));
        fn_8007A81C(&acc[0], &acc[0], &acc[3]);
        fn_8007A81C(&acc[6], &acc[6], &acc[9]);
        fn_8007A81C((gf32*)(p + 0x28), &acc[0], &acc[6]);
    }
    if (amode == 1 || amode == 2) {
        f32 a = (amode == 1) ? tt : u, lim = CH_F(e, 0x9C);

        CH_F(p, 0x98) = (a < lim) ? lim : a;
    } else if (amode == 3) {
        if (tt <= lbl_8027A5F0.v) {
            f32 f = PPC_FMULS(lbl_8027A5EC.v, tt), one = lbl_8027A5E8.v;

            CH_F(p, 0x98) = (f > one) ? one : f;
        } else {
            f32 f = PPC_FNMSUBS(lbl_8027A5EC.v, PPC_FSUBS(tt, lbl_8027A5F0.v), lbl_8027A5E8.v), lim = CH_F(e, 0x9C);

            CH_F(p, 0x98) = (f < lim) ? lim : f;
        }
    }
    if ((s16)CH_H(p, 0x96) > (s16)CH_H(p, 0x94)) ch_p_end(t, p);
}

/* caída de una P: velocidad +0xA0 += +0xA8 con el tope del personaje y P+0x28 −= P+0x9C */
static void ch_fall(u8* t, u8* p) {
    f32 lim;

    CH_F(p, 0xA0) = PPC_FADDS(CH_F(p, 0xA0), CH_F(p, 0xA8));
    lim = DP(gf32, GADDR(lbl_802035A0) + (CH_W(DP(u8, CH_W(t, 0xC)), 0x1C) << 2))->v;
    if (CH_F(p, 0xA0) > lim) CH_F(p, 0xA0) = lim;
    fn_8007A788((gf32*)(p + 0x28), (gf32*)(p + 0x28), (gf32*)(p + 0x9C));
}

s32 fn_8011729C(void* data) {
    u8* t = (u8*)data;
    u32 le;
    s32 alive = 0;

    for (le = CH_W(t, 0x30); CH_W(DP(u8, le), 0x0) != 1; le = CH_W(DP(u8, le), 0x8)) {
        u8* e = CH_OWN(le);
        u32 typ = CH_W(e, 0x2C), l;
        s32 np = 0, k;
        gf32 cp[12];   /* sp+0x68.. */

        switch (typ) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            s32 n = (typ < 3) ? 3 : 4, src = (s32)(typ % 3), amode;
            u32 fl;

            for (k = 0; k < n && src != 2; k++) {
                if (k == 0 && src == 1) {
                    dJointSetCharacterNoMotionDirection(&cp[0], (gf32*)(e + 0x4C));
                } else {
                    call_PSMTXMultVec((void*)&cp[3 * k], DP(f32, CH_W(e, 0x3C + 4 * k)), e + 0x4C + 0xC * k);
                }
            }
            fl = CH_W(e, 0x28);
            amode = (fl & 2) ? 1 : (fl & 4) ? 2 : (fl & 8) ? 3 : 0;
            for (l = CH_W(e, 0x20); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
                ch_curve_p(t, e, CH_OWN(l), n, (src == 2) ? n : 0, cp, amode);
                np++;
            }
            break;
        }
        case 10:
        case 11: {
            s32 n = (typ == 10) ? 3 : 4;

            for (k = 1; k < n; k++) {
                call_PSMTXMultVec((void*)&cp[3 * k], DP(f32, CH_W(e, 0x3C + 4 * k)), e + 0x4C + 0xC * k);
            }
            for (l = CH_W(e, 0x20); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
                ch_curve_p(t, e, CH_OWN(l), n, 1, cp, 2);
                np++;
            }
            break;
        }
        case 9:
            np = 1;
            break;
        case 6:
        case 7:
        case 8:
        case 12:
            if (CH_W(e, 0x28) & 0x10) {
                s32 landed = 0;

                for (l = CH_W(e, 0x20); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
                    u8* p = CH_OWN(l);
                    s16 lf;

                    CH_W(p, 0x24) = GADDR(e);
                    lf = (s16)(CH_H(p, 0x94) - 1);
                    CH_H(p, 0x94) = (u16)lf;
                    if (lf < 0) {
                        f32 g = fn_80062090();

                        if (CH_F(p, 0x2C) > g) {
                            ch_fall(t, p);
                            g = fn_80062090();
                            if (CH_F(p, 0x2C) < g) CH_F(p, 0x2C) = fn_80062090();
                        } else {
                            landed++;
                        }
                    }
                    np++;
                }
                if (np == landed) CH_W(e, 0x2C) = 9;
            } else {
                for (l = CH_W(e, 0x20); CH_W(DP(u8, l), 0x0) != 1; l = CH_W(DP(u8, l), 0x8)) {
                    u8* p = CH_OWN(l);
                    s16 lf;

                    CH_W(p, 0x24) = GADDR(e);
                    lf = (s16)(CH_H(p, 0x94) - 1);
                    CH_H(p, 0x94) = (u16)lf;
                    if (lf < 0) {
                        f32 g;

                        ch_fall(t, p);
                        g = fn_80062090();
                        if (CH_F(p, 0x2C) < g) ch_p_end(t, p);
                    }
                    np++;
                }
            }
            break;
        default:
            break;
        }
        if (np == 0) {
            fn_800EEC18(e);
            fn_800EED0C(e, e + 0xC, t + 0x34);
        } else {
            alive++;
        }
    }
    return alive;
}

/* RKO (15/10/26 20:54) — T5.66: fn_8011674C, desde el asm: cambio de tipo de todos los E activos del efecto de
 * fn_8011AAB8 (mensaje 0x800 con GameState +0x64 = 1 en fn_8011A85C; d = GameState +0x864). Con d+0x0 = 0xA (2 huecos) u
 * 0xB (3; cmpwi, el resto nada), a cada E activo (desde la cola T+0x30): +0x2C = tipo, +0x28 sin el bit 0, +0x36/+0x38
 * (s16) = d+0x4/+0x8, +0x9C = d+0xC (copia), +0x30 = 0 y +0x34 = 1; por hueco k (bloques de 0x24 B desde d): matriz
 * (fn_80114B0C con el +0x114 y el +0x110 del personaje T+0xC, hueco d+0x10 y alternativa d+0x14; en crudo) en
 * E+0x40 + 4·k, punto ·0.1 (d+0x18.. sin el bit 0x4 del +0x114, d+0x24.. con él) en E+0x4C + 0xC·(k + 1) y escala
 * d+0x30·0.1 en E+0x80 + 4·k (fmul en doble y frsp). Los tipos 0xA/0xB los mueve fn_8011729C desde la salida de cada P. */
void fn_8011674C(void* data, void* dp);

void fn_8011674C(void* data, void* dp) {
    u8* t = (u8*)data;
    u8* d = (u8*)dp;
    s32 typ = CH_S(d, 0x0), n, k;
    u32 le;

    if (typ == 0xB) {
        n = 3;
    } else if (typ == 0xA) {
        n = 2;
    } else {
        return;
    }
    for (le = CH_W(t, 0x30); CH_W(DP(u8, le), 0x0) != 1; le = CH_W(DP(u8, le), 0x8)) {
        u8* e = CH_OWN(le);

        CH_W(e, 0x2C) = CH_W(d, 0x0);
        CH_W(e, 0x28) = CH_W(e, 0x28) & ~1u;
        CH_H(e, 0x36) = (u16)CH_W(d, 0x4);
        CH_H(e, 0x38) = (u16)CH_W(d, 0x8);
        CH_W(e, 0x9C) = CH_W(d, 0xC);
        CH_W(e, 0x30) = 0;
        CH_H(e, 0x34) = 1;
        for (k = 0; k < n; k++) {
            u8* s = d + 0x24 * k;
            u8* c = DP(u8, CH_W(t, 0xC));
            u32 so, po = 0x4C + 0xC * (u32)(k + 1);

            CH_W(e, 0x40 + 4 * k) =
                GA_RAW(fn_80114B0C(DP(void, CH_W(c, 0x114)), DP(void, CH_W(c, 0x110)), CH_S(s, 0x10), CH_S(s, 0x14)));
            c = DP(u8, CH_W(t, 0xC));
            so = (CH_W(DP(u8, CH_W(c, 0x114)), 0x0) & 4) ? 0x24 : 0x18;
            CH_F(e, po) = ch_tenth(CH_F(s, so));
            CH_F(e, po + 0x4) = ch_tenth(CH_F(s, so + 0x4));
            CH_F(e, po + 0x8) = ch_tenth(CH_F(s, so + 0x8));
            CH_F(e, 0x80 + 4 * k) = ch_tenth(CH_F(s, 0x30));
        }
    }
}
#undef CH_SIN
#undef CH_W
#undef CH_S
#undef CH_H
#undef CH_F
#undef CH_OWN
/* RKO (16/10/26 19:11) — T5.68 (personajes): dos manejadores más de lbl_80212868 (eventos de escena del 0x2A/00,
 * despachados con (seq, b, pc)) que alcanza tools/pad/chr_vs_gar_jir.pad (Gaara contra Jiraiya), desde el asm:
 * - fn_8011AF54 (316 llamadas): GameState +0x860 = b, +0x64 = 1 y evento 4 en +0x58; mensaje 0x800 a las tareas de
 *   prioridad 0x10, una vez. Devuelve el mismo pc.
 * - fn_8011B930 (96 llamadas): +0x860 = b; posición +0xAE0..+0xAE8 = traslación de la matriz del hueco pc[0] de b
 *   (fn_80114B0C, sin alternativa; copias lfs/stfs en crudo); ángulos +0xAF0 = 0.005493164 · (f32)(pc[2]·16 − 0x4000) y
 *   +0xAF4 = 0.005493164 · (f32)a, con a = pc[1]·16 − ángulo +0x1B0 de b, o −(pc[1]·16 + +0x1B0) con el bit 0x4 de la
 *   palabra 0 de su +0x114 (los dos en enteros de 32 bits; el float, por la constante 0x4330… con fsubs), +0xAF8 = 0.0;
 *   +0x460 = el float pc[3] (en crudo) y evento 3. Sigue en pc + 4. */
extern const gf32 lbl_8027A648;    /* 0.0054931640625 (360/65536) */
extern const gf32 lbl_8027A64C;    /* 0.0 */
unsigned int* fn_8011AF54(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011B930(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011AF54(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gs32*)(lbl_8022342C + 0x64))->v = 1;
    ((gs32*)(lbl_8022342C + 0x58))->v = 4;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

unsigned int* fn_8011B930(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u32 j, ang, e;

    (void)seq;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    a = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    j = GADDR(fn_80114B0C(a, DP(void, ((gu32*)(a + 0x3C))->v), (s32)((gu32*)pc)[0].v, -1));
    ((gu32*)(lbl_8022342C + 0xAE0))->v = DP(gu32, j + 0xC)->v;
    ((gu32*)(lbl_8022342C + 0xAE4))->v = DP(gu32, j + 0x1C)->v;
    ((gu32*)(lbl_8022342C + 0xAE8))->v = DP(gu32, j + 0x2C)->v;
    a = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    if (((gu32*)a)->v & 4)
        ang = 0u - ((((gu32*)pc)[1].v << 4) + ((gu32*)((u8*)b + 0x1B0))->v);
    else
        ang = (((gu32*)pc)[1].v << 4) - ((gu32*)((u8*)b + 0x1B0))->v;
    e = (((gu32*)pc)[2].v << 4) - 0x4000u;
    ((gf32*)(lbl_8022342C + 0xAF8))->v = lbl_8027A64C.v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = PPC_FMULS(lbl_8027A648.v, (f32)(s32)e);
    ((gf32*)(lbl_8022342C + 0xAF4))->v = PPC_FMULS(lbl_8027A648.v, (f32)(s32)ang);
    ((gu32*)(lbl_8022342C + 0x460))->v = ((gu32*)pc)[3].v;
    ((gs32*)(lbl_8022342C + 0x58))->v = 3;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}
/* RKO (16/10/26 19:23) — T5.68 (personajes): fn_8011B094(o, a, b, v, d), desde el asm (10 llamadas desde el golpe de
 * code_8005d4c8.c en tools/pad/chr_vs_gar_jir.pad): evento 1 de impacto. Sin el bit 0x2 de los flags +0x9C del personaje
 * c = +0x6C de o: escala +0xB00..+0xB08 = d/14 (fdivs; menor que 0.5 → 0.5, si no, mayor que 1.0 → 1.5; con NaN se queda),
 * +0xB10 = K·(f32)(+0xF4 de c − 0x4000), +0xB14 = K·(f32)(+0xF0 de c + 0x8000) (K = 2π/65536), +0xB18 = 0.0, ángulos
 * +0xAF0..+0xAF8 = v (copias en crudo), +0x464 = −((f32)d · 0.5), +0x64 = 0, +0x860 = b y evento 1 (+0x54 = +0x4 de b + 1;
 * mensaje 0x800 a las tareas de prioridad 0x10, una vez). Si además b tiene el bit 31 de +0x128: +0x870 = 0xA en b y en a
 * si no tienen el bit 0x08000000 de +0x138, fn_8001E990(fctiwz(2.0 · (doble) +0x858 de b), -1), los cuatro
 * fn_800878EC (2: 0,0,0; 3: 1.05,1.05,0; 0: 125,125,0; 1: 255,255,0), fn_80087A28(0x14), fn_80087A3C(0, 0x38) y el sonido
 * 0x20D. */
extern const gf32 lbl_8027A5D4;    /* 0.0 */
extern const gf32 lbl_8027A5E8;    /* 1.0 */
extern const gf32 lbl_8027A5F0;    /* 0.5 */
extern const gf32 lbl_8027A610;    /* 14.0 */
extern const gf32 lbl_8027A614;    /* 1.5 */
extern const gf32 lbl_8027A618;    /* 2π/65536 */
extern const gf64 lbl_8027A620;    /* 2.0 */
extern const gf32 lbl_8027A628;    /* 1.05 */
extern const gf32 lbl_8027A62C;    /* 125.0 */
extern const gf32 lbl_8027A630;    /* 255.0 */
void fn_8001E990(s32 x, s32 y);
void fn_800878EC(u32 k, f32 a, f32 b, f32 n);
void fn_80087A28(s16 n);
void fn_80087A3C(s16 w, u16 f);
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
void fn_8011B094(void* o, void* a, void* b, void* v, s32 d);

void fn_8011B094(void* o, void* a, void* b, void* v, s32 d) {
    u8* g = lbl_8022342C;
    u8* pa = (u8*)a;
    u8* pb = (u8*)b;
    u32 c = ((gu32*)((u8*)o + 0x6C))->v;
    f32 x, nf;

    if (DP(gu32, c + 0x9C)->v & 2) return;
    nf = (f32)d;
    x = PPC_FDIVS(nf, lbl_8027A610.v);
    if (x < lbl_8027A5F0.v)
        x = lbl_8027A5F0.v;
    else if (x > lbl_8027A5E8.v)
        x = lbl_8027A614.v;
    ((gf32*)(g + 0xB00))->v = x;
    ((gf32*)(g + 0xB04))->v = x;
    ((gf32*)(g + 0xB08))->v = x;
    ((gu32*)(g + 0xB18))->v = ((const gu32*)(const void*)&lbl_8027A5D4)->v;
    ((gf32*)(g + 0xB10))->v = PPC_FMULS(lbl_8027A618.v, (f32)(s32)(DP(gu32, c + 0xF4)->v - 0x4000u));
    ((gf32*)(g + 0xB14))->v = PPC_FMULS(lbl_8027A618.v, (f32)(s32)(DP(gu32, c + 0xF0)->v + 0x8000u));
    ((gu32*)(g + 0xAF0))->v = ((gu32*)v)[0].v;
    ((gu32*)(g + 0xAF4))->v = ((gu32*)v)[1].v;
    ((gu32*)(g + 0xAF8))->v = ((gu32*)v)[2].v;
    ((gf32*)(g + 0x464))->v = -PPC_FMULS(nf, lbl_8027A5F0.v);
    ((gs32*)(g + 0x64))->v = 0;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    ((gs32*)(g + 0x58))->v = 1;
    ((gu32*)(g + 0x54))->v = ((gu32*)(pb + 0x4))->v + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    if (!(((gu32*)(pb + 0x128))->v & 0x80000000u)) return;
    if (!(((gu32*)(pb + 0x138))->v & 0x08000000u)) ((gs32*)(pb + 0x870))->v = 0xA;
    if (!(((gu32*)(pa + 0x138))->v & 0x08000000u)) ((gs32*)(pa + 0x870))->v = 0xA;
    fn_8001E990(PPC_FCTIWZ(lbl_8027A620.v * (f64)((gs32*)(pb + 0x858))->v), -1);
    fn_800878EC(2, lbl_8027A5D4.v, lbl_8027A5D4.v, lbl_8027A5D4.v);
    fn_800878EC(3, lbl_8027A628.v, lbl_8027A628.v, lbl_8027A5D4.v);
    fn_800878EC(0, lbl_8027A62C.v, lbl_8027A62C.v, lbl_8027A5D4.v);
    fn_800878EC(1, lbl_8027A630.v, lbl_8027A630.v, lbl_8027A5D4.v);
    fn_80087A28(0x14);
    fn_80087A3C(0, 0x38);
    sound_queue_add(0x300, 0x20D, 0x7F00, 0, 0);
}
/* RKO (21/10/26 19:20) — T5.71 s2: fn_8011DC80, desde el asm: otro manejador de lbl_80212868 (eventos de escena del
 * 0x2A/00; 456 llamadas como stub en chr_vs_sik_cho), hermano de fn_8011B6DC: evento 2 con b en GameState +0x860, la
 * traslación (+0xC/+0x1C/+0x2C, copiada con lfs/stfs) de la matriz del hueco pc[0] de b (fn_80114B0C con el +0x114 de b y
 * su +0x3C, sin alternativa) en +0xAE0..+0xAE8, ángulos en radianes (2π/65536) +0xAF0 = k·(0x4000 - pc[2]·16) y
 * +0xAF4 = k·a, con a = pc[1]·16 - b+0x1B0 (o -(pc[1]·16 + b+0x1B0) si b mira a la izquierda: bit 4 del +0x0 de su +0x114,
 * releído tras la llamada), +0xAF8 = 0, el float pc[3] en +0x460 y pc[4] en +0x60; mensaje 0x800 a las tareas de
 * prioridad 0x10, una vez; sigue en pc + 5. */
extern const gf32 lbl_8027A6C8;  /* 2π/65536 */
unsigned int* fn_8011DC80(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011DC80(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gu32* q = (gu32*)pc;
    u8* ap;
    u8* m;
    u32 a, k;

    (void)seq;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ap = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    m = (u8*)fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), (s32)q[0].v, -1);
    ((gu32*)(lbl_8022342C + 0xAE0))->v = ((gu32*)(m + 0xC))->v;
    ((gu32*)(lbl_8022342C + 0xAE4))->v = ((gu32*)(m + 0x1C))->v;
    ((gu32*)(lbl_8022342C + 0xAE8))->v = ((gu32*)(m + 0x2C))->v;
    if (((gu32*)DP(u8, ((gu32*)((u8*)b + 0x114))->v))->v & 4) {
        a = 0u - (((gu32*)((u8*)b + 0x1B0))->v + (q[1].v << 4));
    } else {
        a = (q[1].v << 4) - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    k = 0x4000u - (q[2].v << 4);
    ((gf32*)(lbl_8022342C + 0xAF8))->v = lbl_8027A6BC.v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = PPC_FMULS(lbl_8027A6C8.v, (f32)(s32)k);
    ((gf32*)(lbl_8022342C + 0xAF4))->v = PPC_FMULS(lbl_8027A6C8.v, (f32)(s32)a);
    ((gu32*)(lbl_8022342C + 0x460))->v = q[3].v;
    ((gu32*)(lbl_8022342C + 0x60))->v = q[4].v;
    ((gs32*)(lbl_8022342C + 0x58))->v = 2;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}
/* RKO (21/10/26 19:52) — T5.71 s2: fn_8011DAA0, desde el asm: el manejador de lbl_80212868 que alcanza chr_vs_sik_cho
 * con fn_8011DC80 en C (456 llamadas como stub): evento 0 con b en GameState +0x860, la traslación de la matriz del hueco
 * pc[0] de b (fn_80114B0C, como fn_8011DC80; copiada con lfs/stfs) en +0xAE0..+0xAE8 más (pc[6], pc[7], pc[8]) girado
 * en y por a (x += pc6·cos a + pc8·sin a, y += pc7, z += pc8·cos a - pc6·sin a, con fmadds), con a = pc[1]·16 - b+0x1B0
 * (o -(pc[1]·16 + b+0x1B0) si b mira a la izquierda) y k = pc[2]·16 (tabla de senos de MATH); la dirección r·(sin a ·
 * sin k, -cos k, cos a · sin k) con r = el float pc[4] en +0xAF0..+0xAF8, los ángulos en grados (360/65536) +0xB00 =
 * k - 0x4000, +0xB04 = a y +0xB08 = 0, el float pc[3] en +0x460 y pc[5] en +0x60; mensaje 0x800 a las tareas de
 * prioridad 0x10, una vez; sigue en pc + 9. */
unsigned int* fn_8011DAA0(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011DAA0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gu32* q = (gu32*)pc;
    gf32* qf = (gf32*)pc;
    u8* ap;
    u8* m;
    u32 a, k, ia, ik, tb;
    f32 r, sa, ca, sk, ck, x, z;

    (void)seq;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ap = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    m = (u8*)fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), (s32)q[0].v, -1);
    ((gu32*)(lbl_8022342C + 0xAE0))->v = ((gu32*)(m + 0xC))->v;
    ((gu32*)(lbl_8022342C + 0xAE4))->v = ((gu32*)(m + 0x1C))->v;
    ((gu32*)(lbl_8022342C + 0xAE8))->v = ((gu32*)(m + 0x2C))->v;
    if (((gu32*)DP(u8, ((gu32*)((u8*)b + 0x114))->v))->v & 4) {
        a = 0u - (((gu32*)((u8*)b + 0x1B0))->v + (q[1].v << 4));
    } else {
        a = (q[1].v << 4) - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    k = q[2].v << 4;
    tb = lbl_8027703C.v;
    ia = (u32)((s32)(a + 2u) >> 2);
    ik = (u32)((s32)(k + 2u) >> 2);
    r = qf[4].v;
    sa = DP(gf32, tb + ((ia << 2) & 0xFFFCu))->v;
    sk = DP(gf32, tb + ((ik << 2) & 0xFFFCu))->v;
    ck = DP(gf32, tb + (((ik + 0x1000u) << 2) & 0xFFFCu))->v;
    ca = DP(gf32, tb + (((ia + 0x1000u) << 2) & 0xFFFCu))->v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = PPC_FMULS(PPC_FMULS(r, sa), sk);
    ((gf32*)(lbl_8022342C + 0xAF4))->v = PPC_FMULS(r, -ck);
    ((gf32*)(lbl_8022342C + 0xB08))->v = lbl_8027A6BC.v;
    ((gf32*)(lbl_8022342C + 0xB00))->v = PPC_FMULS(lbl_8027A6B8.v, (f32)(s32)(k - 0x4000u));
    ((gf32*)(lbl_8022342C + 0xAF8))->v = PPC_FMULS(PPC_FMULS(r, ca), sk);
    ((gf32*)(lbl_8022342C + 0xB04))->v = PPC_FMULS(lbl_8027A6B8.v, (f32)(s32)a);
    ((gu32*)(lbl_8022342C + 0x460))->v = q[3].v;
    ((gu32*)(lbl_8022342C + 0x60))->v = q[5].v;
    x = PPC_FMADDS(qf[6].v, ca, PPC_FMULS(qf[8].v, sa));
    z = PPC_FMADDS(qf[6].v, -sa, PPC_FMULS(qf[8].v, ca));
    ((gf32*)(lbl_8022342C + 0xAE0))->v = PPC_FADDS(((gf32*)(lbl_8022342C + 0xAE0))->v, x);
    ((gf32*)(lbl_8022342C + 0xAE8))->v = PPC_FADDS(((gf32*)(lbl_8022342C + 0xAE8))->v, z);
    ((gs32*)(lbl_8022342C + 0x58))->v = 0;
    ((gf32*)(lbl_8022342C + 0xAE4))->v = PPC_FADDS(((gf32*)(lbl_8022342C + 0xAE4))->v, qf[7].v);
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 9;
}
/* RKO (28/10/26 18:22) — T5.75 (P4): fn_8011BB64, desde el asm (era stub; con Hinata (12), la técnica final 403 que sigue a 5X se quedaba
 * para siempre en este manejador: el stub devuelve NULL y la VM repite el 0x2A/00; bloqueada en G4NJDA y también conectando
 * en SCON4). Manejador de lbl_80212868 (índice 0x3D; eventos de escena del 0x2A/00, despachados por fn_800E9518 con
 * (seq, b, pc)): pc[4] en GameState +0x64; con pc[4] ≠ 2 (cmpwi), o = el otro personaje (b+0x954 o, sin él, b+0x40) y en
 * +0x868 la matriz del hueco pc[0] de o (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; en crudo); con
 * pc[4] = 2, la del hueco pc[0] de b. El float pc[3] (lfs/stfs) en los tres ángulos +0xAF0..+0xAF8; +0xB00 =
 * K·(0x8000 - pc[2]·16) y +0xB04 = K·(pc[1]·16, con el signo cambiado si mira a la izquierda: bit 0x4 del +0x0 del +0x114 de
 * o, releído tras la llamada, o de b con pc[4] = 2), K = 2π/65536 (lbl_8027A660), +0xB08 = 0 (lbl_8027A64C); b en +0x860, o
 * en +0x864 y el evento 0 en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 5.
 * Con pc[4] = 2 el asm no da valor a r31 y guarda en +0x864 el r31 de su llamador: fn_800E9518 no lo toca y su único llamador
 * (seq_opcode_group_2A, 0x2A/00) tiene ahí su segundo argumento, los registros (SREG_T) del hilo en curso. El port lo
 * reconstruye con el hilo en curso del script (SG_TID, +0x4 de los registros del hilo 0, & 0xFFFF: SEQ_Exec, SEQ_Msg y
 * SEQ_Exit ejecutan cada hilo, hook o manejador con esos registros). La técnica de Hinata usa pc[4] = 0 (gdb sobre el stub,
 * build/t575/p4/e2e0). ppcdiff no ve ese r31 (el arnés arranca con los no volátiles a 0): esa rama se valida con una copia que
 * guarda 0 (build/t575/p4/bb64). */
extern const gf32 lbl_8027A660;    /* 2π/65536 */
unsigned int* fn_8011BB64(struct _SEQ_T* seq, void* b, unsigned int* pc);

static u32 bb64_reg_hilo(struct _SEQ_T* seq) {
    u32 g = ((gu32*)((u8*)seq + 0x14))->v;          /* _SEQ_T.reg: registros del hilo 0 */

    return g + (DP(gu32, g + 0x4)->v & 0xFFFFu) * 0x60u;
}

unsigned int* fn_8011BB64(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gu32* q = (gu32*)pc;
    u8* ap;
    u32 o, m, a, f;

    ((gu32*)(lbl_8022342C + 0x64))->v = q[4].v;
    if ((s32)q[4].v != 2) {
        o = ((gu32*)((u8*)b + 0x954))->v;
        if (o == 0) o = ((gu32*)((u8*)b + 0x40))->v;
        ap = DP(u8, DP(gu32, o + 0x114)->v);
    } else {
        o = bb64_reg_hilo(seq);
        ap = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    }
    m = GA_RAW(fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), (s32)q[0].v, -1));
    ((gu32*)(lbl_8022342C + 0x868))->v = m;
    f = q[3].v;
    ((gu32*)(lbl_8022342C + 0xAF0))->v = f;
    ((gu32*)(lbl_8022342C + 0xAF4))->v = f;
    ((gu32*)(lbl_8022342C + 0xAF8))->v = f;
    if ((s32)q[4].v != 2) {
        ap = DP(u8, DP(gu32, o + 0x114)->v);
    } else {
        ap = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    }
    a = q[1].v;
    if (((gu32*)ap)->v & 4) a = 0u - a;
    ((gf32*)(lbl_8022342C + 0xB08))->v = lbl_8027A64C.v;
    ((gf32*)(lbl_8022342C + 0xB00))->v = PPC_FMULS(lbl_8027A660.v, (f32)(s32)(0x8000u - (q[2].v << 4)));
    ((gf32*)(lbl_8022342C + 0xB04))->v = PPC_FMULS(lbl_8027A660.v, (f32)(s32)(a << 4));
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gu32*)(lbl_8022342C + 0x864))->v = o;
    ((gs32*)(lbl_8022342C + 0x58))->v = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}
/* RKO (28/10/26 18:30) — T5.75 (P4): fn_8011BAB0, desde el asm (era stub; con Hinata (12, G4NJDA) la técnica bloqueada pasaba a este
 * manejador en cuanto fn_8011BB64 tuvo C y se quedaba en él: la VM repetía el 0x2A/00). Manejador de lbl_80212868 (índice
 * 0x49): en GameState +0x864 la matriz del hueco pc[0] de b (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa;
 * en crudo); ángulos +0xAF0/+0xAF4/+0xAF8 = 0.1·(los floats pc[1], pc[2], pc[3]) (fmul en doble con el 0.1 de lbl_8027A658 y
 * frsp); pc[4]·16 en +0x64, b en +0x860 y el evento 1 en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue
 * en pc + 5. */
extern const gf64 lbl_8027A658;    /* 0.1 */
unsigned int* fn_8011BAB0(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011BAB0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gu32* q = (gu32*)pc;
    gf32* qf = (gf32*)pc;
    u8* ap = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    u32 m;
    f32 z, y, x;

    (void)seq;
    m = GA_RAW(fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), (s32)q[0].v, -1));
    ((gu32*)(lbl_8022342C + 0x864))->v = m;
    z = PPC_FRSP(lbl_8027A658.v * (f64)qf[3].v);
    y = PPC_FRSP(lbl_8027A658.v * (f64)qf[2].v);
    x = PPC_FRSP(lbl_8027A658.v * (f64)qf[1].v);
    ((gf32*)(lbl_8022342C + 0xAF8))->v = z;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = x;
    ((gf32*)(lbl_8022342C + 0xAF4))->v = y;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gu32*)(lbl_8022342C + 0x64))->v = q[4].v << 4;
    ((gs32*)(lbl_8022342C + 0x58))->v = 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}
/* RKO (28/10/26 18:35) — T5.75 (P4): fn_8011BE70, desde el asm: el último manejador de lbl_80212868 de esta TU que seguía en stub (índice
 * 0x39; ninguna pasada lo alcanza aún, pero como stub devolvería NULL y la VM repetiría el 0x2A/00). Como fn_8011BAB0 sin el
 * +0x64: matriz del hueco pc[0] de b (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; en crudo) en GameState
 * +0x864, b en +0x860, el evento 1 en +0x58 y los ángulos +0xAF0/+0xAF4/+0xAF8 = K·(los floats pc[1], pc[2], pc[3]) (fmul en
 * doble con el 0.1 de lbl_8027A668 y frsp); mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 4. */
extern const gf64 lbl_8027A668;    /* 0.1 */
unsigned int* fn_8011BE70(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011BE70(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gu32* q = (gu32*)pc;
    gf32* qf = (gf32*)pc;
    u8* ap = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    u32 m;
    f32 z, y, x;

    (void)seq;
    m = GA_RAW(fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), (s32)q[0].v, -1));
    ((gu32*)(lbl_8022342C + 0x864))->v = m;
    z = PPC_FRSP(lbl_8027A668.v * (f64)qf[3].v);
    y = PPC_FRSP(lbl_8027A668.v * (f64)qf[2].v);
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    x = PPC_FRSP(lbl_8027A668.v * (f64)qf[1].v);
    ((gs32*)(lbl_8022342C + 0x58))->v = 1;
    ((gf32*)(lbl_8022342C + 0xAF8))->v = z;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = x;
    ((gf32*)(lbl_8022342C + 0xAF4))->v = y;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}
#endif
