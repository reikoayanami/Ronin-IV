/* RKO (08/10/26 13:50) — T5.54: game/psdisp.c (0x801A2418-0x801A61A0, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): dibujo de las partículas de HSD (psDispParticles y sus subrutinas: polígonos, AppSRT, puntos y estelas; registros de TEV y de canales). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXBegin();
void GXClearVtxDesc();
void GXEnableTexOffsets();
void GXGetProjectionv();
void GXInitTexObj();
void GXInitTexObjCI();
void GXInitTexObjLOD();
void GXInitTlutObj();
void GXLoadPosMtxImm();
void GXLoadTexMtxImm();
void GXLoadTexObj();
void GXLoadTlut();
void GXSetAlphaCompare();
void GXSetArray();
void GXSetBlendMode();
void GXSetChanAmbColor();
void GXSetChanCtrl();
void GXSetChanMatColor();
void GXSetCullMode();
void GXSetCurrentMtx();
void GXSetLineWidth();
void GXSetNumChans();
void GXSetPointSize();
void GXSetTevColor();
void GXSetTexCoordGen2();
void GXSetVtxAttrFmt();
void GXSetVtxDesc();
void GXSetZCompLoc();
void GXSetZMode();
void HSD_CObjGetCurrent();
void HSD_CObjGetViewingMtx();
void HSD_FogSet();
void HSD_LObjGetActiveByID();
void HSD_LObjGetLightMaskAttnFunc();
void HSD_LObjGetLightMaskDiffuse();
void HSD_MtxGetRotationMtx();
void HSD_MtxSRT();
void HSD_MulColor();
void HSD_StateInvalidate();
void OSReport();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXInverse();
void PSMTXMultVec();
void PSMTXRotAxisRad();
void PSMTXScale();
void __assert();
void _restgpr_14();
void _restgpr_23();
void _savegpr_14();
void _savegpr_23();
void atan2();
void cos();
extern u8 lbl_80205880[];
extern u8 lbl_80218900[];
extern u8 lbl_8024A870[];
extern u8 lbl_8024A970[];
extern u8 lbl_8024AC90[];
extern u8 lbl_8024AD3C[];
extern u8 lbl_80276BD0[1];
extern u8 lbl_80276BD4[2];
extern u8 lbl_80277848[4];
extern u8 lbl_8027784C[4];
extern u8 lbl_80277850[4];
extern u8 lbl_80277854[4];
extern u8 lbl_80277858[4];
extern u8 lbl_8027785C[4];
extern u8 lbl_80277860[4];
extern u8 lbl_80277864[4];
extern u8 lbl_80277868[4];
extern u8 lbl_8027786C[4];
extern u8 lbl_80277870[4];
extern u8 lbl_80277874[4];
extern u8 lbl_80277878[4];
extern u8 lbl_8027787C[4];
extern u8 lbl_80277880[4];
extern u8 lbl_80277884[4];
extern u8 lbl_80277888[8];
extern const gf32 lbl_8027BE70;
extern const gf32 lbl_8027BE74;
extern const gf32 lbl_8027BE78;
extern const gf32 lbl_8027BE7C;
extern const gf32 lbl_8027BE80;
extern const gf32 lbl_8027BE84;
extern const gf64 lbl_8027BE88;
extern const gf32 lbl_8027BE90;
extern const gf64 lbl_8027BE98;
extern const gf32 lbl_8027BEA0;
extern const gf32 lbl_8027BEA4;
extern const gf64 lbl_8027BEA8;
extern const gf64 lbl_8027BEB0;
extern const gf64 lbl_8027BEB8;
extern const gf32 lbl_8027BEC0;
extern const gf64 lbl_8027BEC8;
void particleSort();
void psSetupTev();
void psSetupTevCommon();
void psSetupTevInvalidState();
void sin();
void tan();
void psDispParticles();
void psDispSub();
void psDispSubMakePolygon();
void psDispSubAppSRT();
void psDispSubPointTrail();
void psDispSubAPPSRTPoint();
void setupTevReg();
void setupChanReg();

asm void psDispParticles() {
    nofralloc
    stwu r1, -0x160(r1)
    mflr r0
    stw r0, 0x164(r1)
    stfd f31, 0x150(r1)
    psq_st f31, 0x158(r1), 0, 0
    stfd f30, 0x140(r1)
    psq_st f30, 0x148(r1), 0, 0
    stfd f29, 0x130(r1)
    psq_st f29, 0x138(r1), 0, 0
    addi r11, r1, 0x130
    bl _savegpr_14
    mr. r0, r4
    stw r4, 0x14(r1)
    li r0, 0x0
    lis r5, lbl_80218900@ha
    lis r4, lbl_8024AC90@ha
    stw r3, 0x10(r1)
    addi r30, r5, lbl_80218900@l
    li r22, 0x0
    stw r0, 0xe0(r1)
    li r0, 0x0
    addi r31, r4, lbl_8024AC90@l
    stb r0, 0xdd(r1)
    li r0, 0xff
    stb r0, 0xdc(r1)
    li r0, 0x1
    stw r0, 0xd8(r1)
    bne lbl_801A24A8
    lbz r3, lbl_80276BD0(r13)
    li r0, 0x1
    cmplwi r3, 0xff
    bge lbl_801A24A0
    addi r0, r3, 0x1
    clrlwi r0, r0, 24
lbl_801A24A0:
    stb r0, lbl_80276BD0(r13)
    b lbl_801A326C
lbl_801A24A8:
    li r0, 0x0
    addi r29, r31, 0x0
    stw r0, 0xe4(r1)
    addi r28, r31, 0x30
    addi r27, r31, 0x4c
    addi r26, r31, 0x7c
lbl_801A24C0:
    lwz r0, 0xe4(r1)
    li r3, 0x1
    slw r3, r3, r0
    lwz r0, 0x10(r1)
    and. r0, r0, r3
    beq lbl_801A3240
    lwz r3, 0xe4(r1)
    addi r4, r1, 0x30
    addi r5, r1, 0x2c
    bl particleSort
    lwz r0, 0x14(r1)
    cmpwi r0, 0x2
    beq lbl_801A250C
    bge lbl_801A3240
    cmpwi r0, 0x1
    bge lbl_801A2504
    b lbl_801A3240
lbl_801A2504:
    lwz r25, 0x30(r1)
    b lbl_801A2510
lbl_801A250C:
    lwz r25, 0x2c(r1)
lbl_801A2510:
    lfs f31, lbl_8027BE74(r2)
    b lbl_801A3238
lbl_801A2518:
    lwz r0, 0x14(r1)
    cmplwi r0, 0x1
    bne lbl_801A2530
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801A3240
lbl_801A2530:
    lfs f0, 0x4c(r25)
    fcmpo cr0, f0, f31
    blt lbl_801A3230
    lwz r0, 0xd8(r1)
    cmpwi r0, 0x0
    beq lbl_801A2A30
    li r0, -0x1
    li r24, 0x0
    stw r0, lbl_80277888(r13)
    stw r0, lbl_80277884(r13)
    stw r0, lbl_80277864(r13)
    bl psSetupTevInvalidState
    rlwinm r15, r15, 0, 8, 6
    li r23, -0x1
    li r14, -0x1
    li r3, 0x0
    bl HSD_FogSet
    li r6, 0xff
    la r5, lbl_80277860(r13)
    la r3, lbl_80277860(r13)
    stb r6, 0x1(r5)
    la r5, lbl_80277860(r13)
    addi r4, r1, 0x28
    stb r6, 0x2(r3)
    li r3, 0x4
    stb r6, 0x3(r5)
    la r5, lbl_8027785C(r13)
    stb r6, lbl_80277860(r13)
    lwz r0, lbl_80277860(r13)
    stb r6, 0x2(r5)
    la r5, lbl_8027785C(r13)
    stb r6, 0x1(r5)
    la r5, lbl_8027785C(r13)
    stb r6, lbl_8027785C(r13)
    stb r6, 0x3(r5)
    stw r0, 0x28(r1)
    bl GXSetChanMatColor
    lwz r0, lbl_8027785C(r13)
    addi r4, r1, 0x24
    li r3, 0x4
    stw r0, 0x24(r1)
    bl GXSetChanAmbColor
    bl psSetupTevInvalidState
    bl psSetupTevCommon
    li r7, 0xff
    la r5, lbl_80277858(r13)
    stb r7, 0x1(r5)
    la r5, lbl_80277858(r13)
    li r6, 0x0
    addi r4, r1, 0x20
    stb r7, 0x2(r5)
    la r5, lbl_80277858(r13)
    li r3, 0x1
    stb r7, 0x3(r5)
    la r5, lbl_80277854(r13)
    stb r6, 0x1(r5)
    la r5, lbl_80277854(r13)
    stb r7, lbl_80277858(r13)
    stb r6, 0x2(r5)
    la r5, lbl_80277854(r13)
    lwz r0, lbl_80277858(r13)
    stb r6, 0x3(r5)
    la r5, lbl_80277850(r13)
    stb r7, 0x1(r5)
    la r5, lbl_80277850(r13)
    stb r7, 0x2(r5)
    la r5, lbl_80277850(r13)
    stb r6, lbl_80277854(r13)
    stb r7, lbl_80277850(r13)
    stb r7, 0x3(r5)
    stw r0, 0x20(r1)
    bl GXSetTevColor
    lwz r0, lbl_80277854(r13)
    addi r4, r1, 0x1c
    li r3, 0x2
    stw r0, 0x1c(r1)
    bl GXSetTevColor
    lwz r0, lbl_80277850(r13)
    addi r4, r1, 0x18
    li r3, 0x3
    stw r0, 0x18(r1)
    bl GXSetTevColor
    li r0, -0x1
    li r3, 0x0
    stw r0, lbl_80277868(r13)
    bl GXSetZCompLoc
    bl HSD_CObjGetCurrent
    addi r4, r31, 0x0
    bl HSD_CObjGetViewingMtx
    addi r3, r31, 0x0
    addi r4, r31, 0x7c
    bl PSMTXInverse
    addi r3, r31, 0x30
    bl GXGetProjectionv
    lfs f1, lbl_8027BE70(r2)
    lfs f0, 0x30(r31)
    fcmpu cr0, f1, f0
    bne lbl_801A275C
    lfs f2, 0x8(r28)
    lfs f0, 0x20(r29)
    lfs f3, 0x24(r29)
    lfs f7, 0x10(r28)
    fmuls f9, f2, f0
    lfs f12, 0x28(r29)
    fmuls f1, f2, f3
    lfs f10, 0x2c(r29)
    fmuls f0, f7, f0
    fmuls f5, f2, f12
    fmuls f2, f2, f10
    lfs f29, 0x4(r28)
    lfs f11, 0x0(r31)
    fmuls f4, f7, f3
    lfs f8, 0x4(r29)
    lfs f6, 0x8(r29)
    lfs f3, 0xc(r29)
    fmadds f30, f29, f11, f9
    fmadds f13, f29, f8, f1
    lfs f8, 0xc(r28)
    lfs f1, 0x10(r29)
    fmadds f11, f29, f6, f5
    lfs f5, 0x14(r29)
    fmadds f9, f29, f3, f2
    fmadds f6, f8, f1, f0
    lfs f3, 0x18(r29)
    fmuls f2, f7, f12
    lfs f1, 0x1c(r29)
    fmuls f0, f7, f10
    fmadds f4, f8, f5, f4
    fmadds f2, f8, f3, f2
    stfs f30, 0x4c(r31)
    fmadds f0, f8, f1, f0
    stfs f13, 0x4(r27)
    stfs f11, 0x8(r27)
    stfs f9, 0xc(r27)
    stfs f6, 0x10(r27)
    stfs f4, 0x14(r27)
    stfs f2, 0x18(r27)
    stfs f0, 0x1c(r27)
    b lbl_801A27CC
lbl_801A275C:
    lfs f4, 0x4(r28)
    lfs f0, 0x0(r31)
    lfs f3, 0x8(r28)
    lfs f2, 0x4(r29)
    lfs f1, 0x8(r29)
    fmadds f9, f4, f0, f3
    lfs f0, 0xc(r29)
    fmadds f8, f4, f2, f3
    fmadds f7, f4, f1, f3
    lfs f5, 0xc(r28)
    fmadds f6, f4, f0, f3
    lfs f0, 0x10(r29)
    lfs f4, 0x10(r28)
    lfs f2, 0x14(r29)
    lfs f1, 0x18(r29)
    fmadds f3, f5, f0, f4
    lfs f0, 0x1c(r29)
    fmadds f2, f5, f2, f4
    fmadds f1, f5, f1, f4
    stfs f9, 0x4c(r31)
    fmadds f0, f5, f0, f4
    stfs f8, 0x4(r27)
    stfs f7, 0x8(r27)
    stfs f6, 0xc(r27)
    stfs f3, 0x10(r27)
    stfs f2, 0x14(r27)
    stfs f1, 0x18(r27)
    stfs f0, 0x1c(r27)
lbl_801A27CC:
    lfs f2, 0x7c(r31)
    addi r3, r31, 0x0
    lfs f0, 0x4(r26)
    li r4, 0x0
    lfs f3, 0x10(r26)
    lfs f1, 0x14(r26)
    fadds f6, f2, f0
    fsubs f5, f2, f0
    lfs f2, 0x20(r26)
    lfs f0, 0x24(r26)
    fadds f4, f3, f1
    fsubs f3, f3, f1
    fadds f1, f2, f0
    fsubs f0, f2, f0
    stfs f6, lbl_80277880(r13)
    stfs f5, lbl_8027787C(r13)
    stfs f4, lbl_80277878(r13)
    stfs f3, lbl_80277874(r13)
    stfs f1, lbl_80277870(r13)
    stfs f0, lbl_8027786C(r13)
    bl GXLoadPosMtxImm
    lis r4, lbl_80205880@ha
    addi r3, r1, 0xa0
    addi r19, r4, lbl_80205880@l
    li r4, 0x3
    lwz r18, 0x0(r19)
    lwz r17, 0x4(r19)
    lwz r16, 0x8(r19)
    lwz r12, 0xc(r19)
    lwz r11, 0x10(r19)
    lwz r10, 0x14(r19)
    lwz r9, 0x18(r19)
    lwz r8, 0x1c(r19)
    lwz r7, 0x20(r19)
    lwz r6, 0x24(r19)
    lwz r5, 0x28(r19)
    lwz r0, 0x2c(r19)
    stw r18, 0xa0(r1)
    stw r17, 0xa4(r1)
    stw r16, 0xa8(r1)
    stw r12, 0xac(r1)
    stw r11, 0xb0(r1)
    stw r10, 0xb4(r1)
    stw r9, 0xb8(r1)
    stw r8, 0xbc(r1)
    stw r7, 0xc0(r1)
    stw r6, 0xc4(r1)
    stw r5, 0xc8(r1)
    stw r0, 0xcc(r1)
    bl GXLoadPosMtxImm
    li r0, 0x3
    cmpwi r0, 0x0
    stw r0, lbl_8027784C(r13)
    beq lbl_801A28B4
    li r0, 0x0
    li r3, 0x0
    stw r0, lbl_8027784C(r13)
    bl GXSetCurrentMtx
lbl_801A28B4:
    li r3, 0x0
    li r4, 0x1
    li r5, 0x1
    bl GXEnableTexOffsets
    addi r3, r31, 0x7c
    addi r4, r31, 0xac
    li r5, 0x7a
    li r6, 0x78
    bl HSD_MtxGetRotationMtx
    li r3, 0x2
    bl GXSetCullMode
    addi r4, r30, 0x40
    li r3, 0xd
    li r5, 0x2
    bl GXSetArray
    li r3, 0x0
    li r4, 0x9
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x0
    li r4, 0xd
    li r5, 0x1
    li r6, 0x0
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x1
    li r4, 0x9
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x2
    li r4, 0x9
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x2
    li r4, 0xb
    li r5, 0x1
    li r6, 0x5
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x2
    li r4, 0xd
    li r5, 0x1
    li r6, 0x0
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x3
    li r4, 0x9
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x3
    li r4, 0xb
    li r5, 0x1
    li r6, 0x5
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x4
    li r4, 0x9
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x4
    li r4, 0xd
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x5
    li r4, 0x9
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x5
    li r4, 0xb
    li r5, 0x1
    li r6, 0x5
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x5
    li r4, 0xd
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r0, 0x0
    stw r0, 0xd8(r1)
lbl_801A2A30:
    lwz r3, 0x4(r25)
    lwz r0, lbl_80277868(r13)
    extrwi r3, r3, 2, 8
    cmpw r0, r3
    beq lbl_801A2ADC
    cmpwi r3, 0x2
    stw r3, lbl_80277868(r13)
    beq lbl_801A2AA0
    bge lbl_801A2A64
    cmpwi r3, 0x0
    beq lbl_801A2A70
    bge lbl_801A2A88
    b lbl_801A2AD0
lbl_801A2A64:
    cmpwi r3, 0x4
    bge lbl_801A2AD0
    b lbl_801A2AB8
lbl_801A2A70:
    li r3, 0x1
    li r4, 0x4
    li r5, 0x5
    li r6, 0x0
    bl GXSetBlendMode
    b lbl_801A2ADC
lbl_801A2A88:
    li r3, 0x1
    li r4, 0x4
    li r5, 0x1
    li r6, 0x0
    bl GXSetBlendMode
    b lbl_801A2ADC
lbl_801A2AA0:
    li r3, 0x3
    li r4, 0x4
    li r5, 0x5
    li r6, 0x0
    bl GXSetBlendMode
    b lbl_801A2ADC
lbl_801A2AB8:
    li r3, 0x1
    li r4, 0x2
    li r5, 0x0
    li r6, 0x0
    bl GXSetBlendMode
    b lbl_801A2ADC
lbl_801A2AD0:
    addi r3, r30, 0x60
    crclr 6
    bl OSReport
lbl_801A2ADC:
    lhz r4, 0x54(r25)
    cmplwi r4, 0x0
    beq lbl_801A2B38
    lhz r0, 0x7c(r25)
    lbz r5, 0x7e(r25)
    slwi r0, r0, 16
    lbz r3, 0x57(r25)
    divw r7, r0, r4
    lbz r6, 0x7f(r25)
    lbz r0, 0x58(r25)
    subf r3, r5, r3
    slwi r5, r5, 16
    subf r0, r6, r0
    mullw r4, r7, r3
    slwi r3, r6, 16
    mullw r0, r7, r0
    add r4, r5, r4
    srawi r4, r4, 16
    add r0, r3, r0
    clrlwi r4, r4, 24
    srawi r0, r0, 16
    clrlwi r7, r0, 24
    b lbl_801A2B40
lbl_801A2B38:
    lbz r4, 0x57(r25)
    lbz r7, 0x58(r25)
lbl_801A2B40:
    lbz r6, 0x56(r25)
    lwz r0, 0xe0(r1)
    cmpw r0, r6
    bne lbl_801A2B70
    lbz r3, 0xdd(r1)
    clrlwi r0, r4, 24
    cmplw r3, r0
    bne lbl_801A2B70
    lbz r3, 0xdc(r1)
    clrlwi r0, r7, 24
    cmplw r3, r0
    beq lbl_801A2B8C
lbl_801A2B70:
    stw r6, 0xe0(r1)
    extrwi r3, r6, 3, 26
    extrwi r5, r6, 2, 24
    clrlwi r6, r6, 29
    stb r4, 0xdd(r1)
    stb r7, 0xdc(r1)
    bl GXSetAlphaCompare
lbl_801A2B8C:
    mr r3, r25
    bl psSetupTev
    lwz r3, 0x4(r25)
    lwz r0, lbl_80277864(r13)
    andis. r3, r3, 0x8010
    cmplw r3, r0
    beq lbl_801A2D08
    stw r3, lbl_80277864(r13)
    li r3, 0x1
    bl GXSetNumChans
    lwz r4, lbl_80277864(r13)
    lis r0, 0x8010
    cmpw r4, r0
    beq lbl_801A2C6C
    bge lbl_801A2BDC
    lis r3, 0x8000
    addi r0, r3, 0x1
    cmpw r4, r0
    bge lbl_801A2CC8
    b lbl_801A2C10
lbl_801A2BDC:
    lis r0, 0x10
    cmpw r4, r0
    beq lbl_801A2BEC
    b lbl_801A2CC8
lbl_801A2BEC:
    li r3, 0x4
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    li r7, 0x0
    li r8, 0x0
    li r9, 0x2
    bl GXSetChanCtrl
    b lbl_801A2CE8
lbl_801A2C10:
    bl HSD_LObjGetLightMaskAttnFunc
    cmpwi r3, 0x0
    li r16, 0x2
    beq lbl_801A2C24
    li r16, 0x1
lbl_801A2C24:
    bl HSD_LObjGetLightMaskDiffuse
    mr r7, r3
    mr r9, r16
    li r3, 0x0
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r8, 0x0
    bl GXSetChanCtrl
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    li r9, 0x2
    bl GXSetChanCtrl
    b lbl_801A2CE8
lbl_801A2C6C:
    bl HSD_LObjGetLightMaskAttnFunc
    cmpwi r3, 0x0
    li r16, 0x2
    beq lbl_801A2C80
    li r16, 0x1
lbl_801A2C80:
    bl HSD_LObjGetLightMaskDiffuse
    mr r7, r3
    mr r9, r16
    li r3, 0x0
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r8, 0x0
    bl GXSetChanCtrl
    li r3, 0x2
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    li r7, 0x0
    li r8, 0x0
    li r9, 0x2
    bl GXSetChanCtrl
    b lbl_801A2CE8
lbl_801A2CC8:
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    li r9, 0x2
    bl GXSetChanCtrl
lbl_801A2CE8:
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    li r9, 0x2
    bl GXSetChanCtrl
lbl_801A2D08:
    mr r3, r25
    bl setupChanReg
    mr r3, r25
    bl setupTevReg
    lis r3, 0x1000
    lwz r4, 0x4(r25)
    addi r0, r3, 0x8
    and r3, r4, r0
    cmplw r3, r14
    beq lbl_801A2D68
    rlwinm. r0, r3, 0, 28, 28
    mr r14, r3
    beq lbl_801A2D54
    extrwi r0, r4, 1, 3
    li r4, 0x3
    xori r3, r0, 0x1
    li r5, 0x1
    bl GXSetZMode
    b lbl_801A2D68
lbl_801A2D54:
    extrwi r0, r4, 1, 3
    li r4, 0x3
    xori r3, r0, 0x1
    li r5, 0x0
    bl GXSetZMode
lbl_801A2D68:
    lwz r3, 0x4(r25)
    xor r0, r3, r15
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_801A2D94
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_801A2D8C
    lwz r3, lbl_80277848(r13)
    bl HSD_FogSet
    b lbl_801A2D94
lbl_801A2D8C:
    li r3, 0x0
    bl HSD_FogSet
lbl_801A2D94:
    lbz r0, 0x8(r25)
    lis r3, lbl_8024A970@ha
    addi r3, r3, lbl_8024A970@l
    slwi r0, r0, 2
    lwzx r3, r3, r0
    cmplwi r3, 0x0
    beq lbl_801A2DE0
    lbz r0, 0x9(r25)
    slwi r0, r0, 2
    lwzx r4, r3, r0
    cmplwi r4, 0x0
    beq lbl_801A2DE0
    addic. r0, r4, 0x4
    beq lbl_801A2DE0
    lbz r0, 0xa(r25)
    slwi r3, r0, 2
    addi r0, r3, 0x4
    lwzx r21, r4, r0
    b lbl_801A2DE4
lbl_801A2DE0:
    li r21, 0x0
lbl_801A2DE4:
    lwz r3, 0x4(r25)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_801A30D8
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_801A2E04
    lfs f1, lbl_8027BE78(r2)
    li r16, 0x2
    b lbl_801A2E0C
lbl_801A2E04:
    lfs f1, lbl_8027BE7C(r2)
    li r16, 0x0
lbl_801A2E0C:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_801A2E20
    lfs f2, lbl_8027BE78(r2)
    li r15, 0x2
    b lbl_801A2E28
lbl_801A2E20:
    lfs f2, lbl_8027BE7C(r2)
    li r15, 0x0
lbl_801A2E28:
    rlwinm r0, r3, 0, 25, 26
    cmplw r0, r23
    beq lbl_801A2E88
    lfs f3, lbl_8027BE7C(r2)
    mr r23, r0
    addi r3, r1, 0x70
    li r24, 0x0
    bl PSMTXScale
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801A2E5C
    lfs f0, lbl_8027BE7C(r2)
    stfs f0, 0x8c(r1)
lbl_801A2E5C:
    addi r3, r1, 0x70
    li r4, 0x1e
    li r5, 0x1
    bl GXLoadTexMtxImm
    li r3, 0x0
    li r4, 0x1
    li r5, 0x4
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
lbl_801A2E88:
    lbz r4, 0x8(r25)
    lis r3, lbl_8024A870@ha
    lbz r0, 0x9(r25)
    addi r3, r3, lbl_8024A870@l
    slwi r4, r4, 2
    lwzx r3, r3, r4
    slwi r0, r0, 2
    lwzx r3, r3, r0
    cmplwi r3, 0x0
    beq lbl_801A2EC4
    lwz r20, 0x4(r3)
    addi r4, r3, 0x18
    lwz r19, 0xc(r3)
    lwz r18, 0x10(r3)
    b lbl_801A2ED4
lbl_801A2EC4:
    li r20, 0x0
    li r18, 0x0
    li r19, 0x0
    li r4, 0x0
lbl_801A2ED4:
    cmplwi r4, 0x0
    beq lbl_801A2EEC
    lbz r0, 0xa(r25)
    slwi r0, r0, 2
    lwzx r17, r4, r0
    b lbl_801A2EF0
lbl_801A2EEC:
    li r17, 0x0
lbl_801A2EF0:
    cmpwi r20, 0x8
    beq lbl_801A2F00
    cmpwi r20, 0x9
    bne lbl_801A2FA0
lbl_801A2F00:
    cmplwi r4, 0x0
    beq lbl_801A2FA0
    lwz r0, 0x0(r3)
    slwi r0, r0, 2
    add. r4, r4, r0
    beq lbl_801A2FA0
    lbz r0, 0xb(r25)
    cmplwi r0, 0xff
    beq lbl_801A2F30
    rlwinm r0, r0, 2, 22, 29
    lwzx r4, r4, r0
    b lbl_801A2F50
lbl_801A2F30:
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_801A2F4C
    lbz r0, 0xa(r25)
    slwi r0, r0, 2
    lwzx r4, r4, r0
    b lbl_801A2F50
lbl_801A2F4C:
    lwz r4, 0x0(r4)
lbl_801A2F50:
    li r0, 0x0
    cmplw r4, r0
    beq lbl_801A2F9C
    lwz r3, 0x8(r3)
    li r0, 0x0
    cmpwi r20, 0x8
    stw r0, 0x48(r1)
    li r0, 0x100
    stw r3, 0x44(r1)
    bne lbl_801A2F7C
    li r0, 0x10
lbl_801A2F7C:
    sth r0, 0x4c(r1)
    clrlwi r6, r0, 16
    lwz r5, 0x44(r1)
    addi r3, r1, 0x34
    bl GXInitTlutObj
    lwz r4, 0x48(r1)
    addi r3, r1, 0x34
    bl GXLoadTlut
lbl_801A2F9C:
    li r24, 0x0
lbl_801A2FA0:
    cmplw r24, r17
    beq lbl_801A308C
    cmplwi r17, 0x0
    beq lbl_801A308C
    cmpwi r20, 0xa
    mr r24, r17
    bge lbl_801A2FD4
    cmpwi r20, 0x7
    beq lbl_801A3038
    bge lbl_801A2FE0
    cmpwi r20, 0x0
    bge lbl_801A3010
    b lbl_801A3038
lbl_801A2FD4:
    cmpwi r20, 0xe
    beq lbl_801A3010
    b lbl_801A3038
lbl_801A2FE0:
    li r0, 0x0
    mr r4, r17
    stw r0, 0x8(r1)
    mr r7, r20
    mr r8, r16
    mr r9, r15
    addi r3, r1, 0x50
    clrlwi r5, r19, 16
    clrlwi r6, r18, 16
    li r10, 0x0
    bl GXInitTexObjCI
    b lbl_801A3048
lbl_801A3010:
    mr r4, r17
    mr r7, r20
    mr r8, r16
    mr r9, r15
    addi r3, r1, 0x50
    clrlwi r5, r19, 16
    clrlwi r6, r18, 16
    li r10, 0x0
    bl GXInitTexObj
    b lbl_801A3048
lbl_801A3038:
    addi r3, r30, 0x84
    li r4, 0x75a
    la r5, lbl_80276BD4(r13)
    bl __assert
lbl_801A3048:
    lfs f1, lbl_8027BE70(r2)
    addi r3, r1, 0x50
    lwz r0, 0x4(r25)
    li r6, 0x0
    fmr f2, f1
    li r7, 0x0
    rlwinm r22, r0, 0, 22, 22
    extrwi r0, r0, 1, 22
    xori r5, r0, 0x1
    fmr f3, f1
    cntlzw r0, r22
    li r8, 0x0
    srwi r4, r0, 5
    bl GXInitTexObjLOD
    addi r3, r1, 0x50
    li r4, 0x0
    bl GXLoadTexObj
lbl_801A308C:
    lwz r0, 0x4(r25)
    rlwinm r3, r0, 0, 22, 22
    cmplw r22, r3
    beq lbl_801A30D8
    lfs f1, lbl_8027BE70(r2)
    cntlzw r0, r3
    srwi r4, r0, 5
    mr r22, r3
    fmr f2, f1
    mr r5, r4
    fmr f3, f1
    addi r3, r1, 0x50
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl GXInitTexObjLOD
    addi r3, r1, 0x50
    li r4, 0x0
    bl GXLoadTexObj
lbl_801A30D8:
    lwz r3, 0x4(r25)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_801A3208
    lwz r0, 0x90(r25)
    cmplwi r0, 0x0
    beq lbl_801A30FC
    mr r3, r25
    bl psDispSubAPPSRTPoint
    b lbl_801A3230
lbl_801A30FC:
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_801A3114
    mr r3, r25
    bl psDispSubPointTrail
    mr r25, r3
    b lbl_801A3230
lbl_801A3114:
    lwz r0, lbl_8027784C(r13)
    cmpwi r0, 0x0
    beq lbl_801A3130
    li r0, 0x0
    li r3, 0x0
    stw r0, lbl_8027784C(r13)
    bl GXSetCurrentMtx
lbl_801A3130:
    lfs f1, 0x4c(r25)
    lfd f0, lbl_8027BE88(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A3148
    lfs f0, lbl_8027BE80(r2)
    b lbl_801A3150
lbl_801A3148:
    lfs f0, lbl_8027BE84(r2)
    fmuls f0, f0, f1
lbl_801A3150:
    fctiwz f0, f0
    lwz r0, lbl_80277888(r13)
    stfd f0, 0xd0(r1)
    lwz r3, 0xd4(r1)
    clrlwi r4, r3, 24
    cmpw r0, r4
    beq lbl_801A3178
    stw r4, lbl_80277888(r13)
    li r4, 0x5
    bl GXSetPointSize
lbl_801A3178:
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A31B4
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xd
    li r4, 0x2
    bl GXSetVtxDesc
    li r3, 0xb8
    li r4, 0x0
    li r5, 0x1
    bl GXBegin
    b lbl_801A31D4
lbl_801A31B4:
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb8
    li r4, 0x1
    li r5, 0x1
    bl GXBegin
lbl_801A31D4:
    lfs f2, 0x48(r25)
    lis r3, 0xcc01
    lfs f1, 0x44(r25)
    lfs f0, 0x40(r25)
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stfs f2, -0x8000(r3)
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A3230
    li r0, 0x1
    stb r0, -0x8000(r3)
    b lbl_801A3230
lbl_801A3208:
    lwz r0, 0x90(r25)
    cmplwi r0, 0x0
    beq lbl_801A3224
    mr r3, r25
    mr r4, r21
    bl psDispSubAppSRT
    b lbl_801A3230
lbl_801A3224:
    mr r3, r25
    mr r4, r21
    bl psDispSub
lbl_801A3230:
    lwz r15, 0x4(r25)
    lwz r25, 0x0(r25)
lbl_801A3238:
    cmplwi r25, 0x0
    bne lbl_801A2518
lbl_801A3240:
    lwz r3, 0xe4(r1)
    addi r3, r3, 0x1
    mr r0, r3
    stw r3, 0xe4(r1)
    cmpwi r0, 0x10
    blt lbl_801A24C0
    lwz r0, 0xd8(r1)
    cmpwi r0, 0x0
    bne lbl_801A326C
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_801A326C:
    psq_l f31, 0x158(r1), 0, 0
    lfd f31, 0x150(r1)
    psq_l f30, 0x148(r1), 0, 0
    lfd f30, 0x140(r1)
    psq_l f29, 0x138(r1), 0, 0
    addi r11, r1, 0x130
    lfd f29, 0x130(r1)
    bl _restgpr_14
    lwz r0, 0x164(r1)
    mtlr r0
    addi r1, r1, 0x160
    blr
}

asm void psDispSub() {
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
    stfd f26, 0x110(r1)
    psq_st f26, 0x118(r1), 0, 0
    stfd f25, 0x100(r1)
    psq_st f25, 0x108(r1), 0, 0
    stfd f24, 0xf0(r1)
    psq_st f24, 0xf8(r1), 0, 0
    stfd f23, 0xe0(r1)
    psq_st f23, 0xe8(r1), 0, 0
    stfd f22, 0xd0(r1)
    psq_st f22, 0xd8(r1), 0, 0
    stfd f21, 0xc0(r1)
    psq_st f21, 0xc8(r1), 0, 0
    stfd f20, 0xb0(r1)
    psq_st f20, 0xb8(r1), 0, 0
    stfd f19, 0xa0(r1)
    psq_st f19, 0xa8(r1), 0, 0
    stfd f18, 0x90(r1)
    psq_st f18, 0x98(r1), 0, 0
    stfd f17, 0x80(r1)
    psq_st f17, 0x88(r1), 0, 0
    stfd f16, 0x70(r1)
    psq_st f16, 0x78(r1), 0, 0
    stw r31, 0x6c(r1)
    stw r30, 0x68(r1)
    stw r29, 0x64(r1)
    stw r28, 0x60(r1)
    mr r30, r3
    lfs f0, 0x40(r3)
    lfs f1, 0x44(r30)
    lis r3, lbl_8024AC90@ha
    lfs f2, 0x48(r30)
    mr. r31, r4
    fmr f31, f0
    addi r29, r3, lbl_8024AC90@l
    fmr f30, f1
    fmr f29, f2
    beq lbl_801A33AC
    addi r3, r29, 0x7c
    lfs f8, 0x7c(r29)
    lfs f5, 0x4(r3)
    lfs f4, 0x14(r3)
    lfs f3, 0x24(r3)
    fneg f7, f5
    lfs f9, 0x4c(r30)
    fneg f5, f4
    fneg f3, f3
    lfs f6, 0x10(r3)
    lfs f4, 0x20(r3)
    fmuls f28, f8, f9
    fmuls f27, f7, f9
    fmuls f26, f6, f9
    fmuls f25, f5, f9
    fmuls f24, f4, f9
    fmuls f23, f3, f9
    b lbl_801A33E0
lbl_801A33AC:
    lfs f5, lbl_80277880(r13)
    lfs f6, 0x4c(r30)
    lfs f4, lbl_8027787C(r13)
    lfs f3, lbl_80277878(r13)
    fmuls f28, f5, f6
    lfs f5, lbl_80277874(r13)
    fmuls f27, f4, f6
    lfs f4, lbl_80277870(r13)
    fmuls f26, f3, f6
    lfs f3, lbl_8027786C(r13)
    fmuls f25, f5, f6
    fmuls f24, f4, f6
    fmuls f23, f3, f6
lbl_801A33E0:
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 11, 11
    bne lbl_801A33F4
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_801A3800
lbl_801A33F4:
    lfs f4, lbl_8027BE70(r2)
    lfs f3, 0x30(r29)
    fcmpu cr0, f4, f3
    bne lbl_801A360C
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_801A351C
    lwz r28, 0x8c(r30)
    cmplwi r28, 0x0
    bne lbl_801A3428
    fmr f8, f0
    fmr f4, f1
    fmr f9, f2
    b lbl_801A3534
lbl_801A3428:
    lfs f1, 0x38(r30)
    bl sin
    frsp f22, f1
    lfs f1, 0x3c(r30)
    bl sin
    frsp f21, f1
    lfs f1, 0x38(r30)
    bl cos
    frsp f20, f1
    lfs f1, 0x3c(r30)
    bl cos
    lfs f3, 0x34(r30)
    frsp f19, f1
    lfs f0, 0x60(r28)
    lfs f2, 0x2c(r30)
    lfs f1, 0x3c(r28)
    fsubs f18, f3, f0
    lfs f16, 0x48(r28)
    lfs f0, lbl_8027BE70(r2)
    fsubs f17, f2, f1
    fcmpo cr0, f16, f0
    bge lbl_801A3484
    fneg f16, f16
lbl_801A3484:
    lfs f1, 0x4c(r28)
    lfs f0, lbl_8027BE70(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A3498
    fneg f1, f1
lbl_801A3498:
    bl tan
    frsp f2, f1
    lfs f0, 0x30(r30)
    fmr f1, f17
    fmadds f16, f18, f2, f16
    fmuls f16, f16, f0
    bl cos
    frsp f0, f1
    fmr f1, f17
    fmuls f17, f16, f0
    bl sin
    frsp f1, f1
    lfs f8, 0x24(r28)
    fneg f9, f17
    lfs f6, 0x28(r28)
    fmuls f0, f18, f21
    lfs f3, 0x2c(r28)
    fmuls f5, f16, f1
    fmadds f7, f17, f19, f0
    fmuls f4, f9, f22
    fmuls f2, f5, f20
    fmuls f1, f9, f20
    fmuls f0, f5, f22
    fmuls f5, f18, f22
    fmadds f4, f21, f4, f2
    fmuls f2, f18, f20
    fmsubs f0, f21, f1, f0
    fmadds f1, f19, f5, f4
    fadds f8, f8, f7
    fmadds f0, f19, f2, f0
    fadds f4, f6, f1
    fadds f9, f3, f0
    b lbl_801A3534
lbl_801A351C:
    lfs f5, 0x2c(r30)
    lfs f4, 0x30(r30)
    lfs f3, 0x34(r30)
    fsubs f8, f0, f5
    fsubs f4, f1, f4
    fsubs f9, f2, f3
lbl_801A3534:
    addi r3, r29, 0x0
    lfs f0, 0x44(r30)
    lfs f7, 0x24(r3)
    lfs f10, 0x20(r3)
    fmuls f3, f7, f0
    lfs f1, 0x40(r30)
    lfs f12, 0x28(r3)
    lfs f2, 0x48(r30)
    fmadds f3, f10, f1, f3
    lfs f13, 0x2c(r3)
    lfs f6, lbl_8027BE70(r2)
    fmadds f3, f12, f2, f3
    fadds f11, f13, f3
    fcmpu cr0, f6, f11
    beq lbl_801A3800
    lfs f5, lbl_8027BE90(r2)
    fmuls f3, f7, f4
    fdivs f11, f5, f11
    fmadds f3, f10, f8, f3
    fmadds f3, f12, f9, f3
    fadds f3, f13, f3
    fcmpu cr0, f6, f3
    beq lbl_801A3800
    fdivs f10, f5, f3
    addi r3, r29, 0x4c
    lfs f13, 0x4(r3)
    lfs f19, 0x14(r3)
    lfs f18, 0x4c(r29)
    lfs f5, 0x10(r3)
    fmuls f7, f13, f4
    lfs f3, 0x8(r3)
    fmuls f12, f19, f4
    lfs f6, 0x18(r3)
    fmuls f17, f13, f0
    lfs f4, 0xc(r3)
    fmadds f16, f18, f8, f7
    lfs f7, 0x1c(r3)
    fmuls f13, f19, f0
    fmadds f0, f5, f8, f12
    fmadds f12, f18, f1, f17
    fmadds f8, f3, f9, f16
    fmadds f1, f5, f1, f13
    fmadds f0, f6, f9, f0
    fmadds f5, f3, f2, f12
    fadds f3, f4, f8
    fmadds f1, f6, f2, f1
    fadds f0, f7, f0
    fadds f4, f4, f5
    fmuls f3, f10, f3
    fadds f2, f7, f1
    fmuls f0, f10, f0
    fmsubs f1, f11, f4, f3
    fmsubs f2, f11, f2, f0
    b lbl_801A37AC
lbl_801A360C:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_801A376C
    lwz r28, 0x8c(r30)
    cmplwi r28, 0x0
    bne lbl_801A362C
    fmr f4, f0
    fmr f5, f2
    b lbl_801A371C
lbl_801A362C:
    lfs f1, 0x38(r30)
    bl sin
    frsp f19, f1
    lfs f1, 0x3c(r30)
    bl sin
    frsp f20, f1
    lfs f1, 0x38(r30)
    bl cos
    frsp f21, f1
    lfs f1, 0x3c(r30)
    bl cos
    lfs f3, 0x34(r30)
    frsp f22, f1
    lfs f0, 0x60(r28)
    lfs f2, 0x2c(r30)
    lfs f1, 0x3c(r28)
    fsubs f16, f3, f0
    lfs f18, 0x48(r28)
    lfs f0, lbl_8027BE70(r2)
    fsubs f17, f2, f1
    fcmpo cr0, f18, f0
    bge lbl_801A3688
    fneg f18, f18
lbl_801A3688:
    lfs f1, 0x4c(r28)
    lfs f0, lbl_8027BE70(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A369C
    fneg f1, f1
lbl_801A369C:
    bl tan
    frsp f2, f1
    lfs f0, 0x30(r30)
    fmr f1, f17
    fmadds f18, f16, f2, f18
    fmuls f18, f18, f0
    bl cos
    frsp f0, f1
    fmr f1, f17
    fmuls f17, f18, f0
    bl sin
    frsp f1, f1
    lfs f8, 0x24(r28)
    fneg f9, f17
    lfs f6, 0x28(r28)
    fmuls f0, f16, f20
    lfs f3, 0x2c(r28)
    fmuls f5, f18, f1
    fmadds f7, f17, f22, f0
    fmuls f4, f9, f19
    fmuls f2, f5, f21
    fmuls f1, f9, f21
    fmuls f0, f5, f19
    fmuls f5, f16, f19
    fmadds f4, f20, f4, f2
    fmuls f2, f16, f21
    fmsubs f0, f20, f1, f0
    fmadds f1, f22, f5, f4
    fadds f4, f8, f7
    fmadds f0, f22, f2, f0
    fadds f1, f6, f1
    fadds f5, f3, f0
lbl_801A371C:
    lfs f0, 0x44(r30)
    addi r3, r29, 0x4c
    lfs f2, 0x40(r30)
    fsubs f7, f0, f1
    lfs f1, 0x4(r3)
    lfs f0, 0x14(r3)
    fsubs f6, f2, f4
    lfs f4, 0x48(r30)
    fmuls f2, f1, f7
    lfs f3, 0x4c(r29)
    fmuls f0, f0, f7
    lfs f1, 0x10(r3)
    fsubs f5, f4, f5
    fmadds f3, f3, f6, f2
    lfs f4, 0x8(r3)
    fmadds f0, f1, f6, f0
    lfs f2, 0x18(r3)
    fmadds f1, f4, f5, f3
    fmadds f2, f2, f5, f0
    b lbl_801A37AC
lbl_801A376C:
    addi r3, r29, 0x4c
    lfs f4, 0x30(r30)
    lfs f1, 0x4(r3)
    lfs f0, 0x14(r3)
    fmuls f2, f1, f4
    lfs f3, 0x4c(r29)
    lfs f5, 0x2c(r30)
    fmuls f0, f0, f4
    lfs f1, 0x10(r3)
    fmadds f3, f3, f5, f2
    fmadds f0, f1, f5, f0
    lfs f1, 0x8(r3)
    lfs f4, 0x34(r30)
    lfs f2, 0x18(r3)
    fmadds f1, f1, f4, f3
    fmadds f2, f2, f4, f0
lbl_801A37AC:
    fabs f3, f2
    lfd f0, lbl_8027BE98(r2)
    fcmpo cr0, f3, f0
    bge lbl_801A37DC
    lfs f0, lbl_8027BE70(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A37D4
    lfs f1, lbl_8027BEA0(r2)
    b lbl_801A37E8
lbl_801A37D4:
    lfs f1, lbl_8027BEA4(r2)
    b lbl_801A37E8
lbl_801A37DC:
    bl atan2
    frsp f0, f1
    fmr f1, f0
lbl_801A37E8:
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 10, 10
    beq lbl_801A3804
    lfs f0, 0x50(r30)
    fadds f1, f1, f0
    b lbl_801A3804
lbl_801A3800:
    lfs f1, 0x50(r30)
lbl_801A3804:
    fabs f2, f1
    lfd f0, lbl_8027BEA8(r2)
    fcmpo cr0, f2, f0
    ble lbl_801A38C0
    fmuls f3, f24, f25
    addi r3, r1, 0x24
    fmuls f2, f28, f23
    addi r4, r1, 0x18
    fmuls f0, f26, f27
    fmsubs f3, f26, f23, f3
    fmsubs f2, f24, f27, f2
    fmsubs f0, f28, f25, f0
    fmr f16, f28
    stfs f3, 0x18(r1)
    fmr f17, f26
    fmr f18, f27
    stfs f2, 0x1c(r1)
    fmr f19, f25
    stfs f0, 0x20(r1)
    bl PSMTXRotAxisRad
    lfs f0, 0x28(r1)
    lfs f1, 0x38(r1)
    lfs f7, 0x48(r1)
    fmuls f5, f0, f26
    lfs f6, 0x24(r1)
    fmuls f2, f0, f25
    fmuls f4, f1, f26
    lfs f8, 0x34(r1)
    fmuls f1, f1, f25
    fmuls f3, f7, f17
    lfs f9, 0x44(r1)
    fmuls f0, f7, f19
    fmadds f5, f6, f28, f5
    lfs f7, 0x2c(r1)
    fmadds f2, f6, f27, f2
    fmadds f4, f8, f16, f4
    lfs f6, 0x3c(r1)
    fmadds f1, f8, f18, f1
    fmadds f3, f9, f16, f3
    lfs f8, 0x4c(r1)
    fmadds f0, f9, f18, f0
    fmadds f28, f7, f24, f5
    fmadds f26, f6, f24, f4
    fmadds f24, f8, f24, f3
    fmadds f27, f7, f23, f2
    fmadds f25, f6, f23, f1
    fmadds f23, f8, f23, f0
lbl_801A38C0:
    stfs f24, 0x8(r1)
    fmr f1, f31
    fmr f2, f30
    mr r3, r30
    stfs f27, 0xc(r1)
    fmr f3, f29
    fmr f7, f28
    stfs f25, 0x10(r1)
    fmr f8, f26
    mr r4, r31
    stfs f23, 0x14(r1)
    lfs f4, 0x2c(r30)
    lfs f5, 0x30(r30)
    lfs f6, 0x34(r30)
    bl psDispSubMakePolygon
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
    psq_l f26, 0x118(r1), 0, 0
    lfd f26, 0x110(r1)
    psq_l f25, 0x108(r1), 0, 0
    lfd f25, 0x100(r1)
    psq_l f24, 0xf8(r1), 0, 0
    lfd f24, 0xf0(r1)
    psq_l f23, 0xe8(r1), 0, 0
    lfd f23, 0xe0(r1)
    psq_l f22, 0xd8(r1), 0, 0
    lfd f22, 0xd0(r1)
    psq_l f21, 0xc8(r1), 0, 0
    lfd f21, 0xc0(r1)
    psq_l f20, 0xb8(r1), 0, 0
    lfd f20, 0xb0(r1)
    psq_l f19, 0xa8(r1), 0, 0
    lfd f19, 0xa0(r1)
    psq_l f18, 0x98(r1), 0, 0
    lfd f18, 0x90(r1)
    psq_l f17, 0x88(r1), 0, 0
    lfd f17, 0x80(r1)
    psq_l f16, 0x78(r1), 0, 0
    lfd f16, 0x70(r1)
    lwz r31, 0x6c(r1)
    lwz r30, 0x68(r1)
    lwz r29, 0x64(r1)
    lwz r0, 0x174(r1)
    lwz r28, 0x60(r1)
    mtlr r0
    addi r1, r1, 0x170
    blr
}

asm void psDispSubMakePolygon() {
    nofralloc
    stwu r1, -0x1a0(r1)
    mflr r0
    stw r0, 0x1a4(r1)
    stfd f31, 0x190(r1)
    psq_st f31, 0x198(r1), 0, 0
    stfd f30, 0x180(r1)
    psq_st f30, 0x188(r1), 0, 0
    stfd f29, 0x170(r1)
    psq_st f29, 0x178(r1), 0, 0
    stfd f28, 0x160(r1)
    psq_st f28, 0x168(r1), 0, 0
    stfd f27, 0x150(r1)
    psq_st f27, 0x158(r1), 0, 0
    stfd f26, 0x140(r1)
    psq_st f26, 0x148(r1), 0, 0
    stfd f25, 0x130(r1)
    psq_st f25, 0x138(r1), 0, 0
    stfd f24, 0x120(r1)
    psq_st f24, 0x128(r1), 0, 0
    stfd f23, 0x110(r1)
    psq_st f23, 0x118(r1), 0, 0
    stfd f22, 0x100(r1)
    psq_st f22, 0x108(r1), 0, 0
    stfd f21, 0xf0(r1)
    psq_st f21, 0xf8(r1), 0, 0
    stfd f20, 0xe0(r1)
    psq_st f20, 0xe8(r1), 0, 0
    stfd f19, 0xd0(r1)
    psq_st f19, 0xd8(r1), 0, 0
    stfd f18, 0xc0(r1)
    psq_st f18, 0xc8(r1), 0, 0
    stfd f17, 0xb0(r1)
    psq_st f17, 0xb8(r1), 0, 0
    stfd f16, 0xa0(r1)
    psq_st f16, 0xa8(r1), 0, 0
    addi r11, r1, 0xa0
    bl _savegpr_23
    lwz r0, lbl_8027784C(r13)
    fmr f23, f1
    fmr f24, f2
    lfs f28, 0x1a8(r1)
    fmr f25, f3
    cmpwi r0, 0x0
    fmr f16, f4
    fmr f17, f5
    fmr f18, f6
    lfs f29, 0x1ac(r1)
    fmr f26, f7
    lfs f30, 0x1b0(r1)
    fmr f27, f8
    lfs f31, 0x1b4(r1)
    mr r30, r3
    mr r31, r4
    beq lbl_801A3A84
    li r0, 0x0
    li r3, 0x0
    stw r0, lbl_8027784C(r13)
    bl GXSetCurrentMtx
lbl_801A3A84:
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_801A429C
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_801A3D08
    lwz r0, 0x90(r30)
    cmplwi r0, 0x0
    beq lbl_801A3BF8
    lwz r26, 0x8c(r30)
    cmplwi r26, 0x0
    bne lbl_801A3AC0
    lfs f16, 0x40(r30)
    lfs f17, 0x44(r30)
    lfs f18, 0x48(r30)
    b lbl_801A3BB0
lbl_801A3AC0:
    lfs f1, 0x38(r30)
    bl sin
    frsp f22, f1
    lfs f1, 0x3c(r30)
    bl sin
    frsp f21, f1
    lfs f1, 0x38(r30)
    bl cos
    frsp f20, f1
    lfs f1, 0x3c(r30)
    bl cos
    lfs f3, 0x34(r30)
    frsp f19, f1
    lfs f0, 0x60(r26)
    lfs f2, 0x2c(r30)
    lfs f1, 0x3c(r26)
    fsubs f16, f3, f0
    lfs f18, 0x48(r26)
    lfs f0, lbl_8027BE70(r2)
    fsubs f17, f2, f1
    fcmpo cr0, f18, f0
    bge lbl_801A3B1C
    fneg f18, f18
lbl_801A3B1C:
    lfs f1, 0x4c(r26)
    lfs f0, lbl_8027BE70(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A3B30
    fneg f1, f1
lbl_801A3B30:
    bl tan
    frsp f2, f1
    lfs f0, 0x30(r30)
    fmr f1, f17
    fmadds f18, f16, f2, f18
    fmuls f18, f18, f0
    bl cos
    frsp f0, f1
    fmr f1, f17
    fmuls f17, f18, f0
    bl sin
    frsp f1, f1
    lfs f8, 0x24(r26)
    fneg f9, f17
    lfs f6, 0x28(r26)
    fmuls f0, f16, f21
    lfs f3, 0x2c(r26)
    fmuls f5, f18, f1
    fmadds f7, f17, f19, f0
    fmuls f4, f9, f22
    fmuls f2, f5, f20
    fmuls f1, f9, f20
    fmuls f0, f5, f22
    fmuls f5, f16, f22
    fmadds f4, f21, f4, f2
    fmuls f2, f16, f20
    fmsubs f0, f21, f1, f0
    fmadds f1, f19, f5, f4
    fadds f16, f8, f7
    fmadds f0, f19, f2, f0
    fadds f17, f6, f1
    fadds f18, f3, f0
lbl_801A3BB0:
    lwz r6, 0x90(r30)
    addi r3, r1, 0x20
    li r7, 0x0
    addi r4, r6, 0x24
    addi r5, r6, 0x14
    addi r6, r6, 0x8
    bl HSD_MtxSRT
    addi r4, r1, 0x14
    stfs f16, 0x14(r1)
    mr r5, r4
    addi r3, r1, 0x20
    stfs f17, 0x18(r1)
    stfs f18, 0x1c(r1)
    bl PSMTXMultVec
    lfs f16, 0x14(r1)
    lfs f17, 0x18(r1)
    lfs f18, 0x1c(r1)
    b lbl_801A3D14
lbl_801A3BF8:
    lwz r26, 0x8c(r30)
    cmplwi r26, 0x0
    bne lbl_801A3C14
    lfs f16, 0x40(r30)
    lfs f17, 0x44(r30)
    lfs f18, 0x48(r30)
    b lbl_801A3D14
lbl_801A3C14:
    lfs f1, 0x38(r30)
    bl sin
    frsp f19, f1
    lfs f1, 0x3c(r30)
    bl sin
    frsp f20, f1
    lfs f1, 0x38(r30)
    bl cos
    frsp f21, f1
    lfs f1, 0x3c(r30)
    bl cos
    lfs f3, 0x34(r30)
    frsp f22, f1
    lfs f0, 0x60(r26)
    lfs f2, 0x2c(r30)
    lfs f1, 0x3c(r26)
    fsubs f18, f3, f0
    lfs f16, 0x48(r26)
    lfs f0, lbl_8027BE70(r2)
    fsubs f17, f2, f1
    fcmpo cr0, f16, f0
    bge lbl_801A3C70
    fneg f16, f16
lbl_801A3C70:
    lfs f1, 0x4c(r26)
    lfs f0, lbl_8027BE70(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A3C84
    fneg f1, f1
lbl_801A3C84:
    bl tan
    frsp f2, f1
    lfs f0, 0x30(r30)
    fmr f1, f17
    fmadds f16, f18, f2, f16
    fmuls f16, f16, f0
    bl cos
    frsp f0, f1
    fmr f1, f17
    fmuls f17, f16, f0
    bl sin
    frsp f1, f1
    lfs f8, 0x24(r26)
    fneg f9, f17
    lfs f6, 0x28(r26)
    fmuls f0, f18, f20
    lfs f3, 0x2c(r26)
    fmuls f5, f16, f1
    fmadds f7, f17, f22, f0
    fmuls f4, f9, f19
    fmuls f2, f5, f21
    fmuls f1, f9, f21
    fmuls f0, f5, f19
    fmuls f5, f18, f19
    fmadds f4, f20, f4, f2
    fmuls f2, f18, f21
    fmsubs f0, f20, f1, f0
    fmadds f1, f22, f5, f4
    fadds f16, f8, f7
    fmadds f0, f22, f2, f0
    fadds f17, f6, f1
    fadds f18, f3, f0
    b lbl_801A3D14
lbl_801A3D08:
    fsubs f16, f23, f16
    fsubs f17, f24, f17
    fsubs f18, f25, f18
lbl_801A3D14:
    lis r3, 0x8000
    lwz r0, 0x4(r30)
    addi r5, r3, 0x80
    and. r4, r0, r5
    beq lbl_801A3D54
    bge lbl_801A3D48
    cmpw r4, r5
    beq lbl_801A3DFC
    bge lbl_801A3E10
    addi r3, r3, 0x1
    cmpw r4, r3
    bge lbl_801A3E10
    b lbl_801A3D54
lbl_801A3D48:
    cmpwi r4, 0x80
    beq lbl_801A3DFC
    b lbl_801A3E10
lbl_801A3D54:
    lhz r5, 0xe(r30)
    cmplwi r5, 0x0
    beq lbl_801A3DF0
    lhz r3, 0x6c(r30)
    lbz r6, 0x70(r30)
    slwi r3, r3, 16
    lbz r7, 0x71(r30)
    divw r11, r3, r5
    lbz r4, 0x12(r30)
    lbz r3, 0x13(r30)
    slwi r10, r6, 16
    subf r5, r6, r4
    lbz r12, 0x72(r30)
    subf r6, r7, r3
    slwi r8, r7, 16
    mullw r7, r11, r6
    lbz r4, 0x14(r30)
    lbz r26, 0x73(r30)
    slwi r6, r12, 16
    lbz r3, 0x15(r30)
    subf r3, r26, r3
    mullw r9, r11, r5
    subf r5, r12, r4
    add r7, r8, r7
    mullw r5, r11, r5
    add r4, r10, r9
    srawi r9, r4, 16
    srawi r7, r7, 16
    stb r9, 0x10(r1)
    add r5, r6, r5
    srawi r5, r5, 16
    slwi r4, r26, 16
    mullw r3, r11, r3
    stb r7, 0x11(r1)
    stb r5, 0x12(r1)
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x13(r1)
    b lbl_801A3E10
lbl_801A3DF0:
    lwz r3, 0x12(r30)
    stw r3, 0x10(r1)
    b lbl_801A3E10
lbl_801A3DFC:
    li r3, 0xff
    stb r3, 0x13(r1)
    stb r3, 0x12(r1)
    stb r3, 0x11(r1)
    stb r3, 0x10(r1)
lbl_801A3E10:
    cmplwi r31, 0x0
    bne lbl_801A4000
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A3E5C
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
    li r3, 0x80
    li r4, 0x2
    li r5, 0x4
    bl GXBegin
    b lbl_801A3E88
lbl_801A3E5C:
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0x80
    li r4, 0x3
    li r5, 0x4
    bl GXBegin
lbl_801A3E88:
    fsubs f1, f16, f26
    lbz r8, 0x13(r1)
    lis r3, 0xcc01
    lis r0, 0x4330
    fsubs f0, f17, f27
    stw r8, 0x54(r1)
    stfs f1, -0x8000(r3)
    fsubs f2, f18, f28
    lfd f1, lbl_8027BEC8(r2)
    stfs f0, -0x8000(r3)
    lbz r7, 0x10(r1)
    stw r0, 0x50(r1)
    lbz r6, 0x11(r1)
    lfd f0, 0x50(r1)
    stfs f2, -0x8000(r3)
    fsubs f1, f0, f1
    lbz r5, 0x12(r1)
    lfs f0, 0x88(r30)
    fmuls f0, f1, f0
    stb r7, -0x8000(r3)
    stb r6, -0x8000(r3)
    fctiwz f0, f0
    stb r5, -0x8000(r3)
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    stb r0, -0x8000(r3)
    lwz r4, 0x4(r30)
    rlwinm. r0, r4, 0, 21, 21
    beq lbl_801A3F04
    rlwinm r0, r4, 16, 28, 29
    stb r0, -0x8000(r3)
lbl_801A3F04:
    fsubs f2, f23, f29
    lis r4, 0xcc01
    fsubs f1, f24, f30
    fsubs f0, f25, f31
    stfs f2, -0x8000(r4)
    stfs f1, -0x8000(r4)
    stfs f0, -0x8000(r4)
    stb r7, -0x8000(r4)
    stb r6, -0x8000(r4)
    stb r5, -0x8000(r4)
    stb r8, -0x8000(r4)
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_801A3F48
    rlwinm r3, r3, 16, 28, 29
    addi r0, r3, 0x1
    stb r0, -0x8000(r4)
lbl_801A3F48:
    fadds f2, f23, f26
    lis r4, 0xcc01
    fadds f1, f24, f27
    fadds f0, f25, f28
    stfs f2, -0x8000(r4)
    stfs f1, -0x8000(r4)
    stfs f0, -0x8000(r4)
    stb r7, -0x8000(r4)
    stb r6, -0x8000(r4)
    stb r5, -0x8000(r4)
    stb r8, -0x8000(r4)
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_801A3F8C
    rlwinm r3, r3, 16, 28, 29
    addi r0, r3, 0x2
    stb r0, -0x8000(r4)
lbl_801A3F8C:
    fadds f1, f16, f29
    lis r4, 0xcc01
    lis r0, 0x4330
    fadds f0, f17, f30
    stw r8, 0x64(r1)
    fadds f2, f18, f31
    stfs f1, -0x8000(r4)
    lfd f1, lbl_8027BEC8(r2)
    stfs f0, -0x8000(r4)
    stw r0, 0x60(r1)
    lfd f0, 0x60(r1)
    stfs f2, -0x8000(r4)
    fsubs f1, f0, f1
    lfs f0, 0x88(r30)
    fmuls f0, f1, f0
    stb r7, -0x8000(r4)
    stb r6, -0x8000(r4)
    fctiwz f0, f0
    stb r5, -0x8000(r4)
    stfd f0, 0x68(r1)
    lwz r0, 0x6c(r1)
    stb r0, -0x8000(r4)
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_801A44E4
    rlwinm r3, r3, 16, 28, 29
    addi r0, r3, 0x3
    stb r0, -0x8000(r4)
    b lbl_801A44E4
lbl_801A4000:
    fmuls f0, f30, f30
    lfs f3, lbl_8027BE7C(r2)
    lfs f2, 0x88(r30)
    lfs f4, lbl_8027BE80(r2)
    fmadds f0, f29, f29, f0
    lfs f1, lbl_8027BE70(r2)
    fsubs f2, f3, f2
    fmadds f0, f31, f31, f0
    fmuls f19, f4, f2
    fcmpo cr0, f0, f1
    ble lbl_801A4078
    frsqrte f2, f0
    lfd f4, lbl_8027BEB0(r2)
    lfd f3, lbl_8027BEB8(r2)
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f1, f2, f1
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f0, 0xc(r1)
lbl_801A4078:
    fabs f2, f0
    lfd f1, lbl_8027BE98(r2)
    fcmpo cr0, f2, f1
    blt lbl_801A44E4
    fsubs f3, f23, f16
    lfs f1, lbl_8027BE70(r2)
    fsubs f2, f24, f17
    fsubs f4, f25, f18
    fmuls f3, f3, f3
    fmuls f2, f2, f2
    fmuls f4, f4, f4
    fadds f2, f3, f2
    fadds f5, f4, f2
    fcmpo cr0, f5, f1
    ble lbl_801A4100
    frsqrte f2, f5
    lfd f4, lbl_8027BEB0(r2)
    lfd f3, lbl_8027BEB8(r2)
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f5, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f5, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f5, f1, f3
    fmul f1, f2, f1
    fmul f1, f5, f1
    frsp f1, f1
    stfs f1, 0x8(r1)
    lfs f5, 0x8(r1)
lbl_801A4100:
    fdivs f1, f5, f0
    lfs f0, lbl_8027BE7C(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A4114
    fmr f1, f0
lbl_801A4114:
    fmuls f29, f29, f1
    lwz r25, 0x0(r31)
    fmuls f30, f30, f1
    lbz r26, 0x10(r1)
    fmuls f31, f31, f1
    lbz r27, 0x11(r1)
    lbz r28, 0x12(r1)
    lis r29, 0xcc01
    lfs f22, lbl_8027BE78(r2)
    addi r31, r31, 0x4
    lfs f21, lbl_8027BEC0(r2)
    lfs f20, lbl_8027BE80(r2)
    b lbl_801A4290
lbl_801A4148:
    lwz r0, 0x4(r30)
    lbz r24, 0x0(r31)
    rlwinm. r0, r0, 0, 21, 21
    lbz r23, 0x1(r31)
    addi r31, r31, 0x4
    beq lbl_801A419C
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xd
    li r4, 0x1
    bl GXSetVtxDesc
    mr r3, r24
    mr r5, r23
    li r4, 0x5
    bl GXBegin
    b lbl_801A41C8
lbl_801A419C:
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
    bl GXSetVtxDesc
    mr r3, r24
    mr r5, r23
    li r4, 0x3
    bl GXBegin
lbl_801A41C8:
    mtctr r23
    cmpwi r23, 0x0
    ble lbl_801A428C
lbl_801A41D4:
    lfs f3, 0x0(r31)
    lwz r3, 0x4(r30)
    fsubs f0, f3, f21
    rlwinm. r0, r3, 0, 13, 13
    fmuls f5, f22, f0
    beq lbl_801A41F4
    lfs f0, lbl_8027BE7C(r2)
    fsubs f3, f0, f3
lbl_801A41F4:
    lfs f4, 0x4(r31)
    addi r31, r31, 0x8
    fnmsubs f0, f4, f19, f20
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r4, 0x6c(r1)
    cmpwi r4, 0x0
    bge lbl_801A4218
    li r4, 0x0
lbl_801A4218:
    cmpwi r4, 0xff
    ble lbl_801A4224
    li r4, 0xff
lbl_801A4224:
    fsubs f0, f4, f21
    rlwinm. r0, r3, 0, 12, 12
    fmuls f6, f22, f0
    beq lbl_801A423C
    lfs f0, lbl_8027BE7C(r2)
    fsubs f4, f0, f4
lbl_801A423C:
    fmadds f2, f26, f5, f23
    fmadds f1, f27, f5, f24
    fmadds f0, f28, f5, f25
    fmadds f2, f29, f6, f2
    fmadds f1, f30, f6, f1
    fmadds f0, f31, f6, f0
    stfs f2, -0x8000(r29)
    stfs f1, -0x8000(r29)
    stfs f0, -0x8000(r29)
    stb r26, -0x8000(r29)
    stb r27, -0x8000(r29)
    stb r28, -0x8000(r29)
    stb r4, -0x8000(r29)
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A4288
    lis r3, 0xcc01
    stfs f3, -0x8000(r3)
    stfs f4, -0x8000(r3)
lbl_801A4288:
    bdnz lbl_801A41D4
lbl_801A428C:
    subi r25, r25, 0x1
lbl_801A4290:
    cmplwi r25, 0x0
    bne lbl_801A4148
    b lbl_801A44E4
lbl_801A429C:
    cmplwi r31, 0x0
    bne lbl_801A43CC
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_801A42DC
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xd
    li r4, 0x2
    bl GXSetVtxDesc
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    b lbl_801A42FC
lbl_801A42DC:
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0x80
    li r4, 0x1
    li r5, 0x4
    bl GXBegin
lbl_801A42FC:
    fsubs f2, f23, f26
    lis r3, 0xcc01
    fsubs f1, f24, f27
    fsubs f0, f25, f28
    stfs f2, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stfs f0, -0x8000(r3)
    lwz r4, 0x4(r30)
    rlwinm. r0, r4, 0, 21, 21
    beq lbl_801A432C
    rlwinm r0, r4, 16, 28, 29
    stb r0, -0x8000(r3)
lbl_801A432C:
    fsubs f2, f23, f29
    lis r4, 0xcc01
    fsubs f1, f24, f30
    fsubs f0, f25, f31
    stfs f2, -0x8000(r4)
    stfs f1, -0x8000(r4)
    stfs f0, -0x8000(r4)
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_801A4360
    rlwinm r3, r3, 16, 28, 29
    addi r0, r3, 0x1
    stb r0, -0x8000(r4)
lbl_801A4360:
    fadds f2, f23, f26
    lis r4, 0xcc01
    fadds f1, f24, f27
    fadds f0, f25, f28
    stfs f2, -0x8000(r4)
    stfs f1, -0x8000(r4)
    stfs f0, -0x8000(r4)
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_801A4394
    rlwinm r3, r3, 16, 28, 29
    addi r0, r3, 0x2
    stb r0, -0x8000(r4)
lbl_801A4394:
    fadds f2, f23, f29
    lis r4, 0xcc01
    fadds f1, f24, f30
    fadds f0, f25, f31
    stfs f2, -0x8000(r4)
    stfs f1, -0x8000(r4)
    stfs f0, -0x8000(r4)
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_801A44E4
    rlwinm r3, r3, 16, 28, 29
    addi r0, r3, 0x3
    stb r0, -0x8000(r4)
    b lbl_801A44E4
lbl_801A43CC:
    lwz r23, 0x0(r31)
    lis r29, 0xcc01
    lfs f20, lbl_8027BE78(r2)
    addi r31, r31, 0x4
    lfs f19, lbl_8027BEC0(r2)
    b lbl_801A44DC
lbl_801A43E4:
    lwz r0, 0x4(r30)
    lbz r24, 0x0(r31)
    rlwinm. r0, r0, 0, 21, 21
    lbz r25, 0x1(r31)
    addi r31, r31, 0x4
    beq lbl_801A442C
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xd
    li r4, 0x1
    bl GXSetVtxDesc
    mr r3, r24
    mr r5, r25
    li r4, 0x4
    bl GXBegin
    b lbl_801A444C
lbl_801A442C:
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    mr r3, r24
    mr r5, r25
    li r4, 0x1
    bl GXBegin
lbl_801A444C:
    mtctr r25
    cmpwi r25, 0x0
    ble lbl_801A44D8
lbl_801A4458:
    lfs f3, 0x0(r31)
    lwz r3, 0x4(r30)
    fsubs f0, f3, f19
    rlwinm. r0, r3, 0, 13, 13
    fmuls f5, f20, f0
    beq lbl_801A4478
    lfs f0, lbl_8027BE7C(r2)
    fsubs f3, f0, f3
lbl_801A4478:
    lfs f4, 0x4(r31)
    rlwinm. r0, r3, 0, 12, 12
    addi r31, r31, 0x8
    fsubs f0, f4, f19
    fmuls f6, f20, f0
    beq lbl_801A4498
    lfs f0, lbl_8027BE7C(r2)
    fsubs f4, f0, f4
lbl_801A4498:
    fmadds f2, f26, f5, f23
    fmadds f1, f27, f5, f24
    fmadds f0, f28, f5, f25
    fmadds f2, f29, f6, f2
    fmadds f1, f30, f6, f1
    fmadds f0, f31, f6, f0
    stfs f2, -0x8000(r29)
    stfs f1, -0x8000(r29)
    stfs f0, -0x8000(r29)
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A44D4
    lis r3, 0xcc01
    stfs f3, -0x8000(r3)
    stfs f4, -0x8000(r3)
lbl_801A44D4:
    bdnz lbl_801A4458
lbl_801A44D8:
    subi r23, r23, 0x1
lbl_801A44DC:
    cmplwi r23, 0x0
    bne lbl_801A43E4
lbl_801A44E4:
    psq_l f31, 0x198(r1), 0, 0
    lfd f31, 0x190(r1)
    psq_l f30, 0x188(r1), 0, 0
    lfd f30, 0x180(r1)
    psq_l f29, 0x178(r1), 0, 0
    lfd f29, 0x170(r1)
    psq_l f28, 0x168(r1), 0, 0
    lfd f28, 0x160(r1)
    psq_l f27, 0x158(r1), 0, 0
    lfd f27, 0x150(r1)
    psq_l f26, 0x148(r1), 0, 0
    lfd f26, 0x140(r1)
    psq_l f25, 0x138(r1), 0, 0
    lfd f25, 0x130(r1)
    psq_l f24, 0x128(r1), 0, 0
    lfd f24, 0x120(r1)
    psq_l f23, 0x118(r1), 0, 0
    lfd f23, 0x110(r1)
    psq_l f22, 0x108(r1), 0, 0
    lfd f22, 0x100(r1)
    psq_l f21, 0xf8(r1), 0, 0
    lfd f21, 0xf0(r1)
    psq_l f20, 0xe8(r1), 0, 0
    lfd f20, 0xe0(r1)
    psq_l f19, 0xd8(r1), 0, 0
    lfd f19, 0xd0(r1)
    psq_l f18, 0xc8(r1), 0, 0
    lfd f18, 0xc0(r1)
    psq_l f17, 0xb8(r1), 0, 0
    lfd f17, 0xb0(r1)
    psq_l f16, 0xa8(r1), 0, 0
    addi r11, r1, 0xa0
    lfd f16, 0xa0(r1)
    bl _restgpr_23
    lwz r0, 0x1a4(r1)
    mtlr r0
    addi r1, r1, 0x1a0
    blr
}

asm void psDispSubAppSRT() {
    nofralloc
    stwu r1, -0x220(r1)
    mflr r0
    stw r0, 0x224(r1)
    stfd f31, 0x210(r1)
    psq_st f31, 0x218(r1), 0, 0
    stfd f30, 0x200(r1)
    psq_st f30, 0x208(r1), 0, 0
    stfd f29, 0x1f0(r1)
    psq_st f29, 0x1f8(r1), 0, 0
    stfd f28, 0x1e0(r1)
    psq_st f28, 0x1e8(r1), 0, 0
    stfd f27, 0x1d0(r1)
    psq_st f27, 0x1d8(r1), 0, 0
    stfd f26, 0x1c0(r1)
    psq_st f26, 0x1c8(r1), 0, 0
    stfd f25, 0x1b0(r1)
    psq_st f25, 0x1b8(r1), 0, 0
    stfd f24, 0x1a0(r1)
    psq_st f24, 0x1a8(r1), 0, 0
    stfd f23, 0x190(r1)
    psq_st f23, 0x198(r1), 0, 0
    stfd f22, 0x180(r1)
    psq_st f22, 0x188(r1), 0, 0
    stfd f21, 0x170(r1)
    psq_st f21, 0x178(r1), 0, 0
    stfd f20, 0x160(r1)
    psq_st f20, 0x168(r1), 0, 0
    stfd f19, 0x150(r1)
    psq_st f19, 0x158(r1), 0, 0
    stfd f18, 0x140(r1)
    psq_st f18, 0x148(r1), 0, 0
    stfd f17, 0x130(r1)
    psq_st f17, 0x138(r1), 0, 0
    stfd f16, 0x120(r1)
    psq_st f16, 0x128(r1), 0, 0
    stfd f15, 0x110(r1)
    psq_st f15, 0x118(r1), 0, 0
    stfd f14, 0x100(r1)
    psq_st f14, 0x108(r1), 0, 0
    stw r31, 0xfc(r1)
    stw r30, 0xf8(r1)
    stw r29, 0xf4(r1)
    stw r28, 0xf0(r1)
    mr r29, r3
    lis r3, lbl_8024AC90@ha
    lwz r6, 0x90(r29)
    mr r30, r4
    lbz r0, lbl_80276BD0(r13)
    addi r31, r3, lbl_8024AC90@l
    lbz r3, 0x31(r6)
    cmplw r3, r0
    beq lbl_801A4688
    lbz r0, 0x30(r6)
    cmplwi r0, 0x2
    beq lbl_801A4670
    addi r3, r6, 0x34
    addi r4, r6, 0x24
    addi r5, r6, 0x14
    addi r6, r6, 0x8
    li r7, 0x0
    bl HSD_MtxSRT
lbl_801A4670:
    lwz r3, 0x90(r29)
    lbz r0, 0x30(r3)
    cmplwi r0, 0x1
    bne lbl_801A4688
    li r0, 0x2
    stb r0, 0x30(r3)
lbl_801A4688:
    lbz r0, lbl_80276BD0(r13)
    addi r4, r1, 0xa8
    lwz r3, 0x90(r29)
    stb r0, 0x31(r3)
    lwz r3, 0x90(r29)
    addi r3, r3, 0x34
    bl PSMTXCopy
    lwz r6, 0x90(r29)
    addi r4, r1, 0x3c
    lfs f1, 0xb4(r1)
    mr r5, r4
    lfs f0, 0x8(r6)
    addi r3, r1, 0xa8
    lfs f2, 0xc4(r1)
    fsubs f0, f1, f0
    lfs f1, 0xd4(r1)
    stfs f0, 0xb4(r1)
    lfs f0, 0xc(r6)
    fsubs f0, f2, f0
    stfs f0, 0xc4(r1)
    lfs f0, 0x10(r6)
    fsubs f0, f1, f0
    stfs f0, 0xd4(r1)
    lfs f0, 0x2c(r29)
    stfs f0, 0x3c(r1)
    lfs f0, 0x30(r29)
    stfs f0, 0x40(r1)
    lfs f0, 0x34(r29)
    stfs f0, 0x44(r1)
    bl PSMTXMultVec
    lwz r3, 0x90(r29)
    lbz r0, 0x72(r3)
    cmplwi r0, 0x0
    beq lbl_801A472C
    lwz r0, 0x4(r29)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_801A472C
    addi r4, r1, 0x3c
    addi r3, r31, 0xac
    mr r5, r4
    bl PSMTXMultVec
lbl_801A472C:
    lfs f22, 0x3c(r1)
    lfs f0, 0x40(r29)
    lfs f21, 0x40(r1)
    stfs f0, 0x3c(r1)
    lfs f20, 0x44(r1)
    lfs f0, 0x44(r29)
    stfs f0, 0x40(r1)
    lfs f0, 0x48(r29)
    stfs f0, 0x44(r1)
    lwz r3, 0x90(r29)
    lbz r0, 0x72(r3)
    cmplwi r0, 0x0
    beq lbl_801A47B8
    addi r4, r1, 0x3c
    addi r3, r1, 0xa8
    mr r5, r4
    bl PSMTXMultVec
    addi r4, r1, 0x3c
    addi r3, r31, 0xac
    mr r5, r4
    bl PSMTXMultVec
    lwz r3, 0x90(r29)
    lfs f1, 0x3c(r1)
    lfs f0, 0x8(r3)
    lfs f2, 0x40(r1)
    fadds f0, f1, f0
    lfs f1, 0x44(r1)
    stfs f0, 0x3c(r1)
    lfs f0, 0xc(r3)
    fadds f0, f2, f0
    stfs f0, 0x40(r1)
    lfs f0, 0x10(r3)
    fadds f0, f1, f0
    stfs f0, 0x44(r1)
    b lbl_801A47C8
lbl_801A47B8:
    addi r4, r1, 0x3c
    addi r3, r3, 0x34
    mr r5, r4
    bl PSMTXMultVec
lbl_801A47C8:
    cmplwi r30, 0x0
    lfs f25, 0x3c(r1)
    lfs f24, 0x40(r1)
    lfs f23, 0x44(r1)
    beq lbl_801A4848
    lwz r4, 0x90(r29)
    addi r3, r1, 0x78
    lfs f3, lbl_8027BE7C(r2)
    lfs f1, 0x24(r4)
    lfs f2, 0x28(r4)
    bl PSMTXScale
    addi r4, r1, 0x78
    addi r3, r31, 0x7c
    mr r5, r4
    bl PSMTXConcat
    lfs f2, 0x7c(r1)
    lfs f1, 0x8c(r1)
    lfs f0, 0x9c(r1)
    fneg f4, f2
    lfs f6, 0x4c(r29)
    fneg f2, f1
    fneg f0, f0
    lfs f5, 0x78(r1)
    lfs f3, 0x88(r1)
    lfs f1, 0x98(r1)
    fmuls f31, f5, f6
    fmuls f30, f4, f6
    fmuls f29, f3, f6
    fmuls f28, f2, f6
    fmuls f27, f1, f6
    fmuls f26, f0, f6
    b lbl_801A48E4
lbl_801A4848:
    lwz r7, 0x90(r29)
    addi r6, r31, 0x0
    addi r4, r1, 0x30
    lfs f1, 0xc(r6)
    lfs f0, 0x24(r7)
    mr r5, r4
    lfs f3, 0x1c(r6)
    addi r3, r31, 0x7c
    fadds f2, f0, f1
    lfs f4, 0x2c(r6)
    stfs f2, 0x30(r1)
    lfs f1, 0x28(r7)
    fneg f0, f1
    stfs f4, 0x38(r1)
    fadds f1, f1, f3
    stfs f2, 0x24(r1)
    fadds f0, f0, f3
    stfs f1, 0x34(r1)
    stfs f0, 0x28(r1)
    stfs f4, 0x2c(r1)
    bl PSMTXMultVec
    lfs f2, 0x30(r1)
    addi r4, r1, 0x24
    lfs f3, 0x4c(r29)
    mr r5, r4
    lfs f1, 0x34(r1)
    addi r3, r31, 0x7c
    lfs f0, 0x38(r1)
    fmuls f31, f2, f3
    fmuls f29, f1, f3
    fmuls f27, f0, f3
    bl PSMTXMultVec
    lfs f2, 0x24(r1)
    lfs f3, 0x4c(r29)
    lfs f1, 0x28(r1)
    lfs f0, 0x2c(r1)
    fmuls f30, f2, f3
    fmuls f28, f1, f3
    fmuls f26, f0, f3
lbl_801A48E4:
    lwz r3, 0x4(r29)
    rlwinm. r0, r3, 0, 11, 11
    bne lbl_801A48F8
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_801A4E0C
lbl_801A48F8:
    lfs f1, lbl_8027BE70(r2)
    lfs f0, 0x30(r31)
    fcmpu cr0, f1, f0
    bne lbl_801A4B94
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_801A4ABC
    lwz r28, 0x8c(r29)
    cmplwi r28, 0x0
    bne lbl_801A492C
    lfs f5, 0x40(r29)
    lfs f1, 0x44(r29)
    lfs f0, 0x48(r29)
    b lbl_801A4A28
lbl_801A492C:
    lfs f1, 0x38(r29)
    bl sin
    frsp f17, f1
    lfs f1, 0x3c(r29)
    bl sin
    frsp f16, f1
    lfs f1, 0x38(r29)
    bl cos
    frsp f15, f1
    lfs f1, 0x3c(r29)
    bl cos
    frsp f14, f1
    lfs f3, 0x34(r29)
    lfs f1, 0x60(r28)
    lfs f2, 0x2c(r29)
    lfs f0, 0x3c(r28)
    fsubs f19, f3, f1
    lfs f18, 0x48(r28)
    lfs f1, lbl_8027BE70(r2)
    fsubs f0, f2, f0
    fcmpo cr0, f18, f1
    stfs f0, 0xe4(r1)
    bge lbl_801A498C
    fneg f18, f18
lbl_801A498C:
    lfs f1, 0x4c(r28)
    lfs f0, lbl_8027BE70(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A49A0
    fneg f1, f1
lbl_801A49A0:
    bl tan
    frsp f2, f1
    lfs f0, 0x30(r29)
    lfs f1, 0xe4(r1)
    fmadds f18, f19, f2, f18
    fmuls f18, f18, f0
    bl cos
    frsp f0, f1
    lfs f1, 0xe4(r1)
    fmuls f0, f18, f0
    stfs f0, 0xe0(r1)
    bl sin
    frsp f3, f1
    lfs f1, 0xe0(r1)
    fmuls f2, f19, f16
    lfs f0, 0x24(r28)
    fneg f9, f1
    lfs f7, 0x28(r28)
    fmuls f6, f18, f3
    lfs f4, 0x2c(r28)
    fmadds f8, f1, f14, f2
    fmuls f5, f9, f17
    fmuls f3, f6, f15
    fmuls f1, f6, f17
    fmuls f2, f9, f15
    fmadds f5, f16, f5, f3
    fmuls f6, f19, f17
    fmsubs f1, f16, f2, f1
    fmuls f3, f19, f15
    fmadds f2, f14, f6, f5
    fadds f5, f0, f8
    fmadds f0, f14, f3, f1
    fadds f1, f7, f2
    fadds f0, f4, f0
lbl_801A4A28:
    stfs f5, 0x3c(r1)
    stfs f1, 0x40(r1)
    stfs f0, 0x44(r1)
    lwz r3, 0x90(r29)
    lbz r0, 0x72(r3)
    cmplwi r0, 0x0
    beq lbl_801A4A9C
    addi r4, r1, 0x3c
    addi r3, r1, 0xa8
    mr r5, r4
    bl PSMTXMultVec
    addi r4, r1, 0x3c
    addi r3, r31, 0xac
    mr r5, r4
    bl PSMTXMultVec
    lwz r3, 0x90(r29)
    lfs f1, 0x3c(r1)
    lfs f0, 0x8(r3)
    lfs f2, 0x40(r1)
    fadds f0, f1, f0
    lfs f1, 0x44(r1)
    stfs f0, 0x3c(r1)
    lfs f0, 0xc(r3)
    fadds f0, f2, f0
    stfs f0, 0x40(r1)
    lfs f0, 0x10(r3)
    fadds f0, f1, f0
    stfs f0, 0x44(r1)
    b lbl_801A4AAC
lbl_801A4A9C:
    addi r4, r1, 0x3c
    addi r3, r3, 0x34
    mr r5, r4
    bl PSMTXMultVec
lbl_801A4AAC:
    lfs f5, 0x3c(r1)
    lfs f1, 0x40(r1)
    lfs f6, 0x44(r1)
    b lbl_801A4AC8
lbl_801A4ABC:
    fsubs f5, f25, f22
    fsubs f1, f24, f21
    fsubs f6, f23, f20
lbl_801A4AC8:
    addi r3, r31, 0x0
    lfs f3, lbl_8027BE70(r2)
    lfs f4, 0x24(r3)
    lfs f7, 0x20(r3)
    fmuls f0, f4, f24
    lfs f9, 0x28(r3)
    lfs f10, 0x2c(r3)
    fmadds f0, f7, f25, f0
    fmadds f0, f9, f23, f0
    fadds f8, f10, f0
    fcmpu cr0, f3, f8
    beq lbl_801A4E0C
    lfs f2, lbl_8027BE90(r2)
    fmuls f0, f4, f1
    fdivs f8, f2, f8
    fmadds f0, f7, f5, f0
    fmadds f0, f9, f6, f0
    fadds f0, f10, f0
    fcmpu cr0, f3, f0
    beq lbl_801A4E0C
    fdivs f7, f2, f0
    addi r3, r31, 0x4c
    lfs f10, 0x4(r3)
    lfs f14, 0x14(r3)
    lfs f13, 0x4c(r31)
    lfs f2, 0x10(r3)
    fmuls f4, f10, f1
    lfs f0, 0x8(r3)
    fmuls f9, f14, f1
    lfs f3, 0x18(r3)
    fmuls f12, f10, f24
    lfs f1, 0xc(r3)
    fmadds f11, f13, f5, f4
    lfs f4, 0x1c(r3)
    fmuls f10, f14, f24
    fmadds f5, f2, f5, f9
    fmadds f12, f13, f25, f12
    fmadds f11, f0, f6, f11
    fmadds f9, f2, f25, f10
    fmadds f2, f3, f6, f5
    fmadds f6, f0, f23, f12
    fadds f5, f1, f11
    fmadds f3, f3, f23, f9
    fadds f0, f4, f2
    fadds f6, f1, f6
    fmuls f1, f7, f5
    fadds f2, f4, f3
    fmuls f0, f7, f0
    fmsubs f1, f8, f6, f1
    fmsubs f2, f8, f2, f0
    b lbl_801A4DBC
lbl_801A4B94:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_801A4D88
    lwz r28, 0x8c(r29)
    cmplwi r28, 0x0
    bne lbl_801A4BB8
    lfs f5, 0x40(r29)
    lfs f1, 0x44(r29)
    lfs f0, 0x48(r29)
    b lbl_801A4CB4
lbl_801A4BB8:
    lfs f1, 0x38(r29)
    bl sin
    frsp f14, f1
    lfs f1, 0x3c(r29)
    bl sin
    frsp f15, f1
    lfs f1, 0x38(r29)
    bl cos
    frsp f16, f1
    lfs f1, 0x3c(r29)
    bl cos
    frsp f17, f1
    lfs f3, 0x34(r29)
    lfs f1, 0x60(r28)
    lfs f2, 0x2c(r29)
    lfs f0, 0x3c(r28)
    fsubs f18, f3, f1
    lfs f19, 0x48(r28)
    lfs f1, lbl_8027BE70(r2)
    fsubs f0, f2, f0
    fcmpo cr0, f19, f1
    stfs f0, 0xdc(r1)
    bge lbl_801A4C18
    fneg f19, f19
lbl_801A4C18:
    lfs f1, 0x4c(r28)
    lfs f0, lbl_8027BE70(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A4C2C
    fneg f1, f1
lbl_801A4C2C:
    bl tan
    frsp f2, f1
    lfs f0, 0x30(r29)
    lfs f1, 0xdc(r1)
    fmadds f19, f18, f2, f19
    fmuls f19, f19, f0
    bl cos
    frsp f0, f1
    lfs f1, 0xdc(r1)
    fmuls f0, f19, f0
    stfs f0, 0xd8(r1)
    bl sin
    frsp f3, f1
    lfs f1, 0xd8(r1)
    fmuls f2, f18, f15
    lfs f0, 0x24(r28)
    fneg f9, f1
    lfs f7, 0x28(r28)
    fmuls f6, f19, f3
    lfs f4, 0x2c(r28)
    fmadds f8, f1, f17, f2
    fmuls f5, f9, f14
    fmuls f3, f6, f16
    fmuls f1, f6, f14
    fmuls f2, f9, f16
    fmadds f5, f15, f5, f3
    fmuls f6, f18, f14
    fmsubs f1, f15, f2, f1
    fmuls f3, f18, f16
    fmadds f2, f17, f6, f5
    fadds f5, f0, f8
    fmadds f0, f17, f3, f1
    fadds f1, f7, f2
    fadds f0, f4, f0
lbl_801A4CB4:
    stfs f5, 0x3c(r1)
    stfs f1, 0x40(r1)
    stfs f0, 0x44(r1)
    lwz r3, 0x90(r29)
    lbz r0, 0x72(r3)
    cmplwi r0, 0x0
    beq lbl_801A4D28
    addi r4, r1, 0x3c
    addi r3, r1, 0xa8
    mr r5, r4
    bl PSMTXMultVec
    addi r4, r1, 0x3c
    addi r3, r31, 0xac
    mr r5, r4
    bl PSMTXMultVec
    lwz r3, 0x90(r29)
    lfs f1, 0x3c(r1)
    lfs f0, 0x8(r3)
    lfs f2, 0x40(r1)
    fadds f0, f1, f0
    lfs f1, 0x44(r1)
    stfs f0, 0x3c(r1)
    lfs f0, 0xc(r3)
    fadds f0, f2, f0
    stfs f0, 0x40(r1)
    lfs f0, 0x10(r3)
    fadds f0, f1, f0
    stfs f0, 0x44(r1)
    b lbl_801A4D38
lbl_801A4D28:
    addi r4, r1, 0x3c
    addi r3, r3, 0x34
    mr r5, r4
    bl PSMTXMultVec
lbl_801A4D38:
    lfs f0, 0x40(r1)
    addi r3, r31, 0x4c
    lfs f2, 0x3c(r1)
    fsubs f6, f24, f0
    lfs f1, 0x4(r3)
    lfs f0, 0x14(r3)
    fsubs f5, f25, f2
    lfs f4, 0x44(r1)
    fmuls f2, f1, f6
    lfs f3, 0x4c(r31)
    fmuls f0, f0, f6
    lfs f1, 0x10(r3)
    fsubs f6, f23, f4
    fmadds f3, f3, f5, f2
    lfs f4, 0x8(r3)
    fmadds f0, f1, f5, f0
    lfs f2, 0x18(r3)
    fmadds f1, f4, f6, f3
    fmadds f2, f2, f6, f0
    b lbl_801A4DBC
lbl_801A4D88:
    addi r3, r31, 0x4c
    lfs f4, 0x4c(r31)
    lfs f1, 0x4(r3)
    lfs f0, 0x14(r3)
    fmuls f3, f1, f21
    lfs f1, 0x10(r3)
    fmuls f0, f0, f21
    lfs f5, 0x8(r3)
    lfs f2, 0x18(r3)
    fmadds f3, f4, f22, f3
    fmadds f0, f1, f22, f0
    fmadds f1, f5, f20, f3
    fmadds f2, f2, f20, f0
lbl_801A4DBC:
    fabs f3, f2
    lfd f0, lbl_8027BE98(r2)
    fcmpo cr0, f3, f0
    bge lbl_801A4DEC
    lfs f0, lbl_8027BE70(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A4DE4
    lfs f1, lbl_8027BEA0(r2)
    b lbl_801A4DF4
lbl_801A4DE4:
    lfs f1, lbl_8027BEA4(r2)
    b lbl_801A4DF4
lbl_801A4DEC:
    bl atan2
    frsp f1, f1
lbl_801A4DF4:
    lwz r0, 0x4(r29)
    rlwinm. r0, r0, 0, 10, 10
    beq lbl_801A4E10
    lfs f0, 0x50(r29)
    fadds f1, f1, f0
    b lbl_801A4E10
lbl_801A4E0C:
    lfs f1, 0x50(r29)
lbl_801A4E10:
    fabs f2, f1
    lfd f0, lbl_8027BEA8(r2)
    fcmpo cr0, f2, f0
    ble lbl_801A4ECC
    fmuls f3, f27, f28
    addi r3, r1, 0x48
    fmuls f2, f31, f26
    addi r4, r1, 0x18
    fmuls f0, f29, f30
    fmsubs f3, f29, f26, f3
    fmsubs f2, f27, f30, f2
    fmsubs f0, f31, f28, f0
    fmr f14, f31
    stfs f3, 0x18(r1)
    fmr f15, f29
    fmr f16, f30
    stfs f2, 0x1c(r1)
    fmr f17, f28
    stfs f0, 0x20(r1)
    bl PSMTXRotAxisRad
    lfs f0, 0x4c(r1)
    lfs f1, 0x5c(r1)
    lfs f7, 0x6c(r1)
    fmuls f5, f0, f29
    lfs f6, 0x48(r1)
    fmuls f2, f0, f28
    fmuls f4, f1, f29
    lfs f8, 0x58(r1)
    fmuls f1, f1, f28
    fmuls f3, f7, f15
    lfs f9, 0x68(r1)
    fmuls f0, f7, f17
    fmadds f5, f6, f31, f5
    lfs f7, 0x50(r1)
    fmadds f2, f6, f30, f2
    fmadds f4, f8, f14, f4
    lfs f6, 0x60(r1)
    fmadds f1, f8, f16, f1
    fmadds f3, f9, f14, f3
    lfs f8, 0x70(r1)
    fmadds f0, f9, f16, f0
    fmadds f31, f7, f27, f5
    fmadds f29, f6, f27, f4
    fmadds f27, f8, f27, f3
    fmadds f30, f7, f26, f2
    fmadds f28, f6, f26, f1
    fmadds f26, f8, f26, f0
lbl_801A4ECC:
    stfs f27, 0x8(r1)
    fmr f1, f25
    fmr f2, f24
    mr r3, r29
    stfs f30, 0xc(r1)
    fmr f3, f23
    fmr f4, f22
    stfs f28, 0x10(r1)
    fmr f5, f21
    mr r4, r30
    fmr f6, f20
    stfs f26, 0x14(r1)
    fmr f7, f31
    fmr f8, f29
    bl psDispSubMakePolygon
    psq_l f31, 0x218(r1), 0, 0
    lfd f31, 0x210(r1)
    psq_l f30, 0x208(r1), 0, 0
    lfd f30, 0x200(r1)
    psq_l f29, 0x1f8(r1), 0, 0
    lfd f29, 0x1f0(r1)
    psq_l f28, 0x1e8(r1), 0, 0
    lfd f28, 0x1e0(r1)
    psq_l f27, 0x1d8(r1), 0, 0
    lfd f27, 0x1d0(r1)
    psq_l f26, 0x1c8(r1), 0, 0
    lfd f26, 0x1c0(r1)
    psq_l f25, 0x1b8(r1), 0, 0
    lfd f25, 0x1b0(r1)
    psq_l f24, 0x1a8(r1), 0, 0
    lfd f24, 0x1a0(r1)
    psq_l f23, 0x198(r1), 0, 0
    lfd f23, 0x190(r1)
    psq_l f22, 0x188(r1), 0, 0
    lfd f22, 0x180(r1)
    psq_l f21, 0x178(r1), 0, 0
    lfd f21, 0x170(r1)
    psq_l f20, 0x168(r1), 0, 0
    lfd f20, 0x160(r1)
    psq_l f19, 0x158(r1), 0, 0
    lfd f19, 0x150(r1)
    psq_l f18, 0x148(r1), 0, 0
    lfd f18, 0x140(r1)
    psq_l f17, 0x138(r1), 0, 0
    lfd f17, 0x130(r1)
    psq_l f16, 0x128(r1), 0, 0
    lfd f16, 0x120(r1)
    psq_l f15, 0x118(r1), 0, 0
    lfd f15, 0x110(r1)
    psq_l f14, 0x108(r1), 0, 0
    lfd f14, 0x100(r1)
    lwz r31, 0xfc(r1)
    lwz r30, 0xf8(r1)
    lwz r29, 0xf4(r1)
    lwz r0, 0x224(r1)
    lwz r28, 0xf0(r1)
    mtlr r0
    addi r1, r1, 0x220
    blr
}

asm void psDispSubPointTrail() {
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
    stfd f26, 0x40(r1)
    psq_st f26, 0x48(r1), 0, 0
    stfd f25, 0x30(r1)
    psq_st f25, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    lwz r0, lbl_8027784C(r13)
    mr r31, r3
    cmpwi r0, 0x0
    beq lbl_801A5024
    li r0, 0x0
    li r3, 0x0
    stw r0, lbl_8027784C(r13)
    bl GXSetCurrentMtx
lbl_801A5024:
    lfs f1, 0x4c(r31)
    lfd f0, lbl_8027BE88(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A503C
    lfs f0, lbl_8027BE80(r2)
    b lbl_801A5044
lbl_801A503C:
    lfs f0, lbl_8027BE84(r2)
    fmuls f0, f0, f1
lbl_801A5044:
    fctiwz f0, f0
    lwz r0, lbl_80277884(r13)
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    clrlwi r4, r3, 24
    cmpw r0, r4
    beq lbl_801A506C
    stw r4, lbl_80277884(r13)
    li r4, 0x5
    bl GXSetLineWidth
lbl_801A506C:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801A5188
    lwz r30, 0x8c(r31)
    cmplwi r30, 0x0
    bne lbl_801A5094
    lfs f25, 0x40(r31)
    lfs f26, 0x44(r31)
    lfs f27, 0x48(r31)
    b lbl_801A51AC
lbl_801A5094:
    lfs f1, 0x38(r31)
    bl sin
    frsp f30, f1
    lfs f1, 0x3c(r31)
    bl sin
    frsp f29, f1
    lfs f1, 0x38(r31)
    bl cos
    frsp f28, f1
    lfs f1, 0x3c(r31)
    bl cos
    lfs f3, 0x34(r31)
    frsp f27, f1
    lfs f0, 0x60(r30)
    lfs f2, 0x2c(r31)
    lfs f1, 0x3c(r30)
    fsubs f31, f3, f0
    lfs f25, 0x48(r30)
    lfs f0, lbl_8027BE70(r2)
    fsubs f26, f2, f1
    fcmpo cr0, f25, f0
    bge lbl_801A50F0
    fneg f25, f25
lbl_801A50F0:
    lfs f1, 0x4c(r30)
    lfs f0, lbl_8027BE70(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A5104
    fneg f1, f1
lbl_801A5104:
    bl tan
    frsp f2, f1
    lfs f0, 0x30(r31)
    fmr f1, f26
    fmadds f25, f31, f2, f25
    fmuls f25, f25, f0
    bl cos
    frsp f0, f1
    fmr f1, f26
    fmuls f26, f25, f0
    bl sin
    frsp f1, f1
    lfs f8, 0x24(r30)
    fneg f9, f26
    lfs f6, 0x28(r30)
    fmuls f0, f31, f29
    lfs f3, 0x2c(r30)
    fmuls f5, f25, f1
    fmadds f7, f26, f27, f0
    fmuls f4, f9, f30
    fmuls f2, f5, f28
    fmuls f1, f9, f28
    fmuls f0, f5, f30
    fmuls f5, f31, f30
    fmadds f4, f29, f4, f2
    fmuls f2, f31, f28
    fmsubs f0, f29, f1, f0
    fmadds f1, f27, f5, f4
    fadds f25, f8, f7
    fmadds f0, f27, f2, f0
    fadds f26, f6, f1
    fadds f27, f3, f0
    b lbl_801A51AC
lbl_801A5188:
    lfs f1, 0x40(r31)
    lfs f0, 0x2c(r31)
    lfs f3, 0x44(r31)
    lfs f2, 0x30(r31)
    fsubs f25, f1, f0
    lfs f1, 0x48(r31)
    lfs f0, 0x34(r31)
    fsubs f26, f3, f2
    fsubs f27, f1, f0
lbl_801A51AC:
    lis r3, 0x8000
    lwz r0, 0x4(r31)
    addi r5, r3, 0x80
    and. r4, r0, r5
    beq lbl_801A51EC
    bge lbl_801A51E0
    cmpw r4, r5
    beq lbl_801A5294
    bge lbl_801A52A8
    addi r3, r3, 0x1
    cmpw r4, r3
    bge lbl_801A52A8
    b lbl_801A51EC
lbl_801A51E0:
    cmpwi r4, 0x80
    beq lbl_801A5294
    b lbl_801A52A8
lbl_801A51EC:
    lhz r5, 0xe(r31)
    cmplwi r5, 0x0
    beq lbl_801A5288
    lhz r3, 0x6c(r31)
    lbz r6, 0x70(r31)
    slwi r3, r3, 16
    lbz r7, 0x71(r31)
    divw r11, r3, r5
    lbz r4, 0x12(r31)
    lbz r3, 0x13(r31)
    slwi r10, r6, 16
    subf r5, r6, r4
    lbz r12, 0x72(r31)
    subf r6, r7, r3
    slwi r8, r7, 16
    mullw r7, r11, r6
    lbz r4, 0x14(r31)
    lbz r30, 0x73(r31)
    slwi r6, r12, 16
    lbz r3, 0x15(r31)
    subf r3, r30, r3
    mullw r9, r11, r5
    subf r5, r12, r4
    add r7, r8, r7
    mullw r5, r11, r5
    add r4, r10, r9
    srawi r9, r4, 16
    srawi r7, r7, 16
    stb r9, 0x8(r1)
    add r5, r6, r5
    srawi r5, r5, 16
    slwi r4, r30, 16
    mullw r3, r11, r3
    stb r7, 0x9(r1)
    stb r5, 0xa(r1)
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0xb(r1)
    b lbl_801A52A8
lbl_801A5288:
    lwz r3, 0x12(r31)
    stw r3, 0x8(r1)
    b lbl_801A52A8
lbl_801A5294:
    li r3, 0xff
    stb r3, 0xb(r1)
    stb r3, 0xa(r1)
    stb r3, 0x9(r1)
    stb r3, 0x8(r1)
lbl_801A52A8:
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A52EC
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
    li r3, 0xa8
    li r4, 0x2
    li r5, 0x2
    bl GXBegin
    b lbl_801A5318
lbl_801A52EC:
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xa8
    li r4, 0x3
    li r5, 0x2
    bl GXBegin
lbl_801A5318:
    lbz r7, 0xb(r1)
    lis r3, 0xcc01
    stfs f25, -0x8000(r3)
    lis r0, 0x4330
    lfd f2, lbl_8027BEC8(r2)
    stfs f26, -0x8000(r3)
    lbz r6, 0x8(r1)
    stfs f27, -0x8000(r3)
    lbz r5, 0x9(r1)
    lfs f0, 0x88(r31)
    stw r7, 0x14(r1)
    lbz r4, 0xa(r1)
    stw r0, 0x10(r1)
    lfd f1, 0x10(r1)
    stb r6, -0x8000(r3)
    fsubs f1, f1, f2
    stb r5, -0x8000(r3)
    fmuls f0, f1, f0
    stb r4, -0x8000(r3)
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    stb r0, -0x8000(r3)
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A5388
    li r0, 0x0
    stb r0, -0x8000(r3)
lbl_801A5388:
    lfs f2, 0x48(r31)
    lis r3, 0xcc01
    lfs f1, 0x44(r31)
    lfs f0, 0x40(r31)
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stfs f2, -0x8000(r3)
    stb r6, -0x8000(r3)
    stb r5, -0x8000(r3)
    stb r4, -0x8000(r3)
    stb r7, -0x8000(r3)
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A53C8
    li r0, 0x1
    stb r0, -0x8000(r3)
lbl_801A53C8:
    mr r3, r31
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
    psq_l f26, 0x48(r1), 0, 0
    lfd f26, 0x40(r1)
    psq_l f25, 0x38(r1), 0, 0
    lfd f25, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r0, 0xa4(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void psDispSubAPPSRTPoint() {
    nofralloc
    stwu r1, -0x140(r1)
    mflr r0
    stw r0, 0x144(r1)
    stfd f31, 0x130(r1)
    psq_st f31, 0x138(r1), 0, 0
    stfd f30, 0x120(r1)
    psq_st f30, 0x128(r1), 0, 0
    stfd f29, 0x110(r1)
    psq_st f29, 0x118(r1), 0, 0
    stfd f28, 0x100(r1)
    psq_st f28, 0x108(r1), 0, 0
    stfd f27, 0xf0(r1)
    psq_st f27, 0xf8(r1), 0, 0
    stfd f26, 0xe0(r1)
    psq_st f26, 0xe8(r1), 0, 0
    stfd f25, 0xd0(r1)
    psq_st f25, 0xd8(r1), 0, 0
    stfd f24, 0xc0(r1)
    psq_st f24, 0xc8(r1), 0, 0
    stfd f23, 0xb0(r1)
    psq_st f23, 0xb8(r1), 0, 0
    stfd f22, 0xa0(r1)
    psq_st f22, 0xa8(r1), 0, 0
    stw r31, 0x9c(r1)
    stw r30, 0x98(r1)
    lwz r0, lbl_8027784C(r13)
    mr r31, r3
    cmpwi r0, 0x0
    beq lbl_801A54A0
    li r0, 0x0
    li r3, 0x0
    stw r0, lbl_8027784C(r13)
    bl GXSetCurrentMtx
lbl_801A54A0:
    lwz r6, 0x90(r31)
    lbz r0, lbl_80276BD0(r13)
    lbz r3, 0x31(r6)
    cmplw r3, r0
    beq lbl_801A54F0
    lbz r0, 0x30(r6)
    cmplwi r0, 0x2
    beq lbl_801A54D8
    addi r3, r6, 0x34
    addi r4, r6, 0x24
    addi r5, r6, 0x14
    addi r6, r6, 0x8
    li r7, 0x0
    bl HSD_MtxSRT
lbl_801A54D8:
    lwz r3, 0x90(r31)
    lbz r0, 0x30(r3)
    cmplwi r0, 0x1
    bne lbl_801A54F0
    li r0, 0x2
    stb r0, 0x30(r3)
lbl_801A54F0:
    lbz r0, lbl_80276BD0(r13)
    addi r4, r1, 0x54
    lwz r3, 0x90(r31)
    stb r0, 0x31(r3)
    lwz r3, 0x90(r31)
    addi r3, r3, 0x34
    bl PSMTXCopy
    lwz r6, 0x90(r31)
    addi r4, r1, 0x18
    lfs f1, 0x60(r1)
    mr r5, r4
    lfs f0, 0x8(r6)
    addi r3, r1, 0x54
    lfs f2, 0x70(r1)
    fsubs f0, f1, f0
    lfs f1, 0x80(r1)
    stfs f0, 0x60(r1)
    lfs f0, 0xc(r6)
    fsubs f0, f2, f0
    stfs f0, 0x70(r1)
    lfs f0, 0x10(r6)
    fsubs f0, f1, f0
    stfs f0, 0x80(r1)
    lfs f0, 0x2c(r31)
    stfs f0, 0x18(r1)
    lfs f0, 0x30(r31)
    stfs f0, 0x1c(r1)
    lfs f0, 0x34(r31)
    stfs f0, 0x20(r1)
    bl PSMTXMultVec
    lwz r3, 0x90(r31)
    lbz r0, 0x72(r3)
    cmplwi r0, 0x0
    beq lbl_801A558C
    lis r3, lbl_8024AD3C@ha
    addi r4, r1, 0x18
    addi r3, r3, lbl_8024AD3C@l
    mr r5, r4
    bl PSMTXMultVec
lbl_801A558C:
    lfs f22, 0x18(r1)
    lfs f0, 0x40(r31)
    lfs f27, 0x1c(r1)
    stfs f0, 0x18(r1)
    lfs f28, 0x20(r1)
    lfs f0, 0x44(r31)
    stfs f0, 0x1c(r1)
    lfs f0, 0x48(r31)
    stfs f0, 0x20(r1)
    lwz r3, 0x90(r31)
    lbz r0, 0x72(r3)
    cmplwi r0, 0x0
    beq lbl_801A561C
    addi r4, r1, 0x18
    addi r3, r1, 0x54
    mr r5, r4
    bl PSMTXMultVec
    lis r3, lbl_8024AD3C@ha
    addi r4, r1, 0x18
    addi r3, r3, lbl_8024AD3C@l
    mr r5, r4
    bl PSMTXMultVec
    lwz r3, 0x90(r31)
    lfs f1, 0x18(r1)
    lfs f0, 0x8(r3)
    lfs f2, 0x1c(r1)
    fadds f0, f1, f0
    lfs f1, 0x20(r1)
    stfs f0, 0x18(r1)
    lfs f0, 0xc(r3)
    fadds f0, f2, f0
    stfs f0, 0x1c(r1)
    lfs f0, 0x10(r3)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    b lbl_801A562C
lbl_801A561C:
    addi r4, r1, 0x18
    addi r3, r3, 0x34
    mr r5, r4
    bl PSMTXMultVec
lbl_801A562C:
    lwz r0, 0x4(r31)
    lfs f26, 0x18(r1)
    rlwinm. r0, r0, 0, 29, 29
    lfs f25, 0x1c(r1)
    lfs f24, 0x20(r1)
    beq lbl_801A5798
    lwz r30, 0x8c(r31)
    cmplwi r30, 0x0
    bne lbl_801A5660
    lfs f22, 0x40(r31)
    lfs f23, 0x44(r31)
    lfs f27, 0x48(r31)
    b lbl_801A5750
lbl_801A5660:
    lfs f1, 0x38(r31)
    bl sin
    frsp f30, f1
    lfs f1, 0x3c(r31)
    bl sin
    frsp f29, f1
    lfs f1, 0x38(r31)
    bl cos
    frsp f28, f1
    lfs f1, 0x3c(r31)
    bl cos
    lfs f3, 0x34(r31)
    frsp f27, f1
    lfs f0, 0x60(r30)
    lfs f2, 0x2c(r31)
    lfs f1, 0x3c(r30)
    fsubs f31, f3, f0
    lfs f22, 0x48(r30)
    lfs f0, lbl_8027BE70(r2)
    fsubs f23, f2, f1
    fcmpo cr0, f22, f0
    bge lbl_801A56BC
    fneg f22, f22
lbl_801A56BC:
    lfs f1, 0x4c(r30)
    lfs f0, lbl_8027BE70(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A56D0
    fneg f1, f1
lbl_801A56D0:
    bl tan
    frsp f2, f1
    lfs f0, 0x30(r31)
    fmr f1, f23
    fmadds f22, f31, f2, f22
    fmuls f22, f22, f0
    bl cos
    frsp f0, f1
    fmr f1, f23
    fmuls f23, f22, f0
    bl sin
    frsp f1, f1
    lfs f8, 0x24(r30)
    fneg f9, f23
    lfs f6, 0x28(r30)
    fmuls f0, f31, f29
    lfs f3, 0x2c(r30)
    fmuls f5, f22, f1
    fmadds f7, f23, f27, f0
    fmuls f4, f9, f30
    fmuls f2, f5, f28
    fmuls f1, f9, f28
    fmuls f0, f5, f30
    fmuls f5, f31, f30
    fmadds f4, f29, f4, f2
    fmuls f2, f31, f28
    fmsubs f0, f29, f1, f0
    fmadds f1, f27, f5, f4
    fadds f22, f8, f7
    fmadds f0, f27, f2, f0
    fadds f23, f6, f1
    fadds f27, f3, f0
lbl_801A5750:
    lwz r6, 0x90(r31)
    addi r3, r1, 0x24
    li r7, 0x0
    addi r4, r6, 0x24
    addi r5, r6, 0x14
    addi r6, r6, 0x8
    bl HSD_MtxSRT
    addi r4, r1, 0xc
    stfs f22, 0xc(r1)
    mr r5, r4
    addi r3, r1, 0x24
    stfs f23, 0x10(r1)
    stfs f27, 0x14(r1)
    bl PSMTXMultVec
    lfs f22, 0xc(r1)
    lfs f23, 0x10(r1)
    lfs f27, 0x14(r1)
    b lbl_801A57A4
lbl_801A5798:
    fsubs f22, f26, f22
    fsubs f23, f25, f27
    fsubs f27, f24, f28
lbl_801A57A4:
    lfs f1, 0x4c(r31)
    lfd f0, lbl_8027BE88(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A57BC
    lfs f0, lbl_8027BE80(r2)
    b lbl_801A57C4
lbl_801A57BC:
    lfs f0, lbl_8027BE84(r2)
    fmuls f0, f0, f1
lbl_801A57C4:
    fctiwz f0, f0
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 11, 11
    stfd f0, 0x88(r1)
    lwz r3, 0x8c(r1)
    beq lbl_801A5A0C
    lwz r0, lbl_80277884(r13)
    clrlwi r4, r3, 24
    cmpw r0, r4
    beq lbl_801A57F8
    stw r4, lbl_80277884(r13)
    li r4, 0x5
    bl GXSetLineWidth
lbl_801A57F8:
    lis r3, 0x8000
    lwz r0, 0x4(r31)
    addi r5, r3, 0x80
    and. r4, r0, r5
    beq lbl_801A5838
    bge lbl_801A582C
    cmpw r4, r5
    beq lbl_801A58E0
    bge lbl_801A58F4
    addi r3, r3, 0x1
    cmpw r4, r3
    bge lbl_801A58F4
    b lbl_801A5838
lbl_801A582C:
    cmpwi r4, 0x80
    beq lbl_801A58E0
    b lbl_801A58F4
lbl_801A5838:
    lhz r5, 0xe(r31)
    cmplwi r5, 0x0
    beq lbl_801A58D4
    lhz r3, 0x6c(r31)
    lbz r6, 0x70(r31)
    slwi r3, r3, 16
    lbz r7, 0x71(r31)
    divw r11, r3, r5
    lbz r4, 0x12(r31)
    lbz r3, 0x13(r31)
    slwi r10, r6, 16
    subf r5, r6, r4
    lbz r12, 0x72(r31)
    subf r6, r7, r3
    slwi r8, r7, 16
    mullw r7, r11, r6
    lbz r4, 0x14(r31)
    lbz r30, 0x73(r31)
    slwi r6, r12, 16
    lbz r3, 0x15(r31)
    subf r3, r30, r3
    mullw r9, r11, r5
    subf r5, r12, r4
    add r7, r8, r7
    mullw r5, r11, r5
    add r4, r10, r9
    srawi r9, r4, 16
    srawi r7, r7, 16
    stb r9, 0x8(r1)
    add r5, r6, r5
    srawi r5, r5, 16
    slwi r4, r30, 16
    mullw r3, r11, r3
    stb r7, 0x9(r1)
    stb r5, 0xa(r1)
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0xb(r1)
    b lbl_801A58F4
lbl_801A58D4:
    lwz r3, 0x12(r31)
    stw r3, 0x8(r1)
    b lbl_801A58F4
lbl_801A58E0:
    li r3, 0xff
    stb r3, 0xb(r1)
    stb r3, 0xa(r1)
    stb r3, 0x9(r1)
    stb r3, 0x8(r1)
lbl_801A58F4:
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A5938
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
    li r3, 0xa8
    li r4, 0x2
    li r5, 0x2
    bl GXBegin
    b lbl_801A5964
lbl_801A5938:
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xa8
    li r4, 0x3
    li r5, 0x2
    bl GXBegin
lbl_801A5964:
    lbz r7, 0xb(r1)
    lis r3, 0xcc01
    stfs f22, -0x8000(r3)
    lis r0, 0x4330
    lfd f2, lbl_8027BEC8(r2)
    stfs f23, -0x8000(r3)
    lbz r6, 0x8(r1)
    stfs f27, -0x8000(r3)
    lbz r5, 0x9(r1)
    lfs f0, 0x88(r31)
    stw r7, 0x8c(r1)
    lbz r4, 0xa(r1)
    stw r0, 0x88(r1)
    lfd f1, 0x88(r1)
    stb r6, -0x8000(r3)
    fsubs f1, f1, f2
    stb r5, -0x8000(r3)
    fmuls f0, f1, f0
    stb r4, -0x8000(r3)
    fctiwz f0, f0
    stfd f0, 0x90(r1)
    lwz r0, 0x94(r1)
    stb r0, -0x8000(r3)
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A59D4
    li r0, 0x0
    stb r0, -0x8000(r3)
lbl_801A59D4:
    lis r3, 0xcc01
    stfs f26, -0x8000(r3)
    stfs f25, -0x8000(r3)
    stfs f24, -0x8000(r3)
    stb r6, -0x8000(r3)
    stb r5, -0x8000(r3)
    stb r4, -0x8000(r3)
    stb r7, -0x8000(r3)
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A5AA8
    li r0, 0x1
    stb r0, -0x8000(r3)
    b lbl_801A5AA8
lbl_801A5A0C:
    lwz r0, lbl_80277888(r13)
    clrlwi r4, r3, 24
    cmpw r0, r4
    beq lbl_801A5A28
    stw r4, lbl_80277888(r13)
    li r4, 0x5
    bl GXSetPointSize
lbl_801A5A28:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A5A64
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xd
    li r4, 0x2
    bl GXSetVtxDesc
    li r3, 0xb8
    li r4, 0x0
    li r5, 0x1
    bl GXBegin
    b lbl_801A5A84
lbl_801A5A64:
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb8
    li r4, 0x1
    li r5, 0x1
    bl GXBegin
lbl_801A5A84:
    lis r3, 0xcc01
    stfs f26, -0x8000(r3)
    stfs f25, -0x8000(r3)
    stfs f24, -0x8000(r3)
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801A5AA8
    li r0, 0x1
    stb r0, -0x8000(r3)
lbl_801A5AA8:
    psq_l f31, 0x138(r1), 0, 0
    lfd f31, 0x130(r1)
    psq_l f30, 0x128(r1), 0, 0
    lfd f30, 0x120(r1)
    psq_l f29, 0x118(r1), 0, 0
    lfd f29, 0x110(r1)
    psq_l f28, 0x108(r1), 0, 0
    lfd f28, 0x100(r1)
    psq_l f27, 0xf8(r1), 0, 0
    lfd f27, 0xf0(r1)
    psq_l f26, 0xe8(r1), 0, 0
    lfd f26, 0xe0(r1)
    psq_l f25, 0xd8(r1), 0, 0
    lfd f25, 0xd0(r1)
    psq_l f24, 0xc8(r1), 0, 0
    lfd f24, 0xc0(r1)
    psq_l f23, 0xb8(r1), 0, 0
    lfd f23, 0xb0(r1)
    psq_l f22, 0xa8(r1), 0, 0
    lfd f22, 0xa0(r1)
    lwz r31, 0x9c(r1)
    lwz r0, 0x144(r1)
    lwz r30, 0x98(r1)
    mtlr r0
    addi r1, r1, 0x140
    blr
}

asm void setupTevReg() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    lhz r4, 0xe(r3)
    cmplwi r4, 0x0
    beq lbl_801A5BC0
    lhz r0, 0x6c(r31)
    lbz r5, 0x70(r31)
    slwi r0, r0, 16
    lbz r6, 0x71(r31)
    divw r10, r0, r4
    lbz r3, 0x12(r31)
    lbz r0, 0x13(r31)
    slwi r9, r5, 16
    subf r4, r5, r3
    lbz r11, 0x72(r31)
    subf r5, r6, r0
    slwi r7, r6, 16
    mullw r6, r10, r5
    lbz r3, 0x14(r31)
    lbz r12, 0x73(r31)
    slwi r5, r11, 16
    lbz r0, 0x15(r31)
    subf r0, r12, r0
    mullw r8, r10, r4
    subf r4, r11, r3
    add r6, r7, r6
    mullw r4, r10, r4
    add r3, r9, r8
    srawi r8, r3, 16
    srawi r6, r6, 16
    stb r8, 0x2c(r1)
    add r4, r5, r4
    srawi r4, r4, 16
    slwi r3, r12, 16
    mullw r0, r10, r0
    stb r6, 0x2d(r1)
    stb r4, 0x2e(r1)
    add r0, r3, r0
    srawi r0, r0, 16
    stb r0, 0x2f(r1)
    b lbl_801A5BC8
lbl_801A5BC0:
    lwz r0, 0x12(r31)
    stw r0, 0x2c(r1)
lbl_801A5BC8:
    lhz r4, 0x10(r31)
    cmplwi r4, 0x0
    beq lbl_801A5C64
    lhz r0, 0x6e(r31)
    lbz r5, 0x74(r31)
    slwi r0, r0, 16
    lbz r6, 0x75(r31)
    divw r10, r0, r4
    lbz r3, 0x16(r31)
    lbz r0, 0x17(r31)
    slwi r9, r5, 16
    subf r4, r5, r3
    lbz r11, 0x76(r31)
    subf r5, r6, r0
    slwi r7, r6, 16
    mullw r6, r10, r5
    lbz r3, 0x18(r31)
    lbz r12, 0x77(r31)
    slwi r5, r11, 16
    lbz r0, 0x19(r31)
    subf r0, r12, r0
    mullw r8, r10, r4
    subf r4, r11, r3
    add r6, r7, r6
    mullw r4, r10, r4
    add r3, r9, r8
    srawi r8, r3, 16
    srawi r6, r6, 16
    stb r8, 0x28(r1)
    add r4, r5, r4
    srawi r4, r4, 16
    slwi r3, r12, 16
    mullw r0, r10, r0
    stb r6, 0x29(r1)
    stb r4, 0x2a(r1)
    add r0, r3, r0
    srawi r0, r0, 16
    stb r0, 0x2b(r1)
    b lbl_801A5C6C
lbl_801A5C64:
    lwz r0, 0x16(r31)
    stw r0, 0x28(r1)
lbl_801A5C6C:
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 24, 24
    bne lbl_801A5C88
    clrrwi. r0, r3, 31
    bne lbl_801A5DB0
    rlwinm. r0, r3, 0, 11, 11
    bne lbl_801A5DB0
lbl_801A5C88:
    lbz r3, lbl_80277858(r13)
    lbz r0, 0x2c(r1)
    cmplw r3, r0
    bne lbl_801A5CCC
    la r4, lbl_80277858(r13)
    lbz r0, 0x2d(r1)
    lbz r3, 0x1(r4)
    cmplw r3, r0
    bne lbl_801A5CCC
    lbz r3, 0x2(r4)
    lbz r0, 0x2e(r1)
    cmplw r3, r0
    bne lbl_801A5CCC
    lbz r3, 0x3(r4)
    lbz r0, 0x2f(r1)
    cmplw r3, r0
    beq lbl_801A5CE4
lbl_801A5CCC:
    lwz r0, 0x2c(r1)
    addi r4, r1, 0x20
    li r3, 0x1
    stw r0, lbl_80277858(r13)
    stw r0, 0x20(r1)
    bl GXSetTevColor
lbl_801A5CE4:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801A5D50
    lbz r3, lbl_80277854(r13)
    lbz r0, 0x28(r1)
    cmplw r3, r0
    bne lbl_801A5D34
    la r4, lbl_80277854(r13)
    lbz r0, 0x29(r1)
    lbz r3, 0x1(r4)
    cmplw r3, r0
    bne lbl_801A5D34
    lbz r3, 0x2(r4)
    lbz r0, 0x2a(r1)
    cmplw r3, r0
    bne lbl_801A5D34
    lbz r3, 0x3(r4)
    lbz r0, 0x2b(r1)
    cmplw r3, r0
    beq lbl_801A5DB0
lbl_801A5D34:
    lwz r0, 0x28(r1)
    addi r4, r1, 0x1c
    li r3, 0x2
    stw r0, lbl_80277854(r13)
    stw r0, 0x1c(r1)
    bl GXSetTevColor
    b lbl_801A5DB0
lbl_801A5D50:
    lbz r0, lbl_80277854(r13)
    cmplwi r0, 0x0
    bne lbl_801A5D84
    la r3, lbl_80277854(r13)
    lbz r0, 0x1(r3)
    cmplwi r0, 0x0
    bne lbl_801A5D84
    lbz r0, 0x2(r3)
    cmplwi r0, 0x0
    bne lbl_801A5D84
    lbz r0, 0x3(r3)
    cmplwi r0, 0x0
    beq lbl_801A5DB0
lbl_801A5D84:
    li r0, 0x0
    la r5, lbl_80277854(r13)
    stb r0, 0x3(r5)
    addi r4, r1, 0x18
    li r3, 0x2
    stb r0, 0x2(r5)
    stb r0, 0x1(r5)
    stb r0, lbl_80277854(r13)
    lwz r0, lbl_80277854(r13)
    stw r0, 0x18(r1)
    bl GXSetTevColor
lbl_801A5DB0:
    lwz r8, 0x4(r31)
    clrrwi. r0, r8, 31
    beq lbl_801A5F18
    lhz r4, 0x5a(r31)
    cmplwi r4, 0x0
    beq lbl_801A5E20
    lhz r0, 0x78(r31)
    lbz r5, 0x84(r31)
    slwi r0, r0, 16
    lbz r3, 0x80(r31)
    divw r6, r0, r4
    lbz r7, 0x85(r31)
    subf r3, r5, r3
    lbz r0, 0x81(r31)
    slwi r5, r5, 16
    subf r0, r7, r0
    mullw r4, r6, r3
    slwi r3, r7, 16
    mullw r0, r6, r0
    add r4, r5, r4
    srawi r4, r4, 16
    stb r4, 0x26(r1)
    add r0, r3, r0
    srawi r0, r0, 16
    stb r4, 0x25(r1)
    stb r4, 0x24(r1)
    stb r0, 0x27(r1)
    b lbl_801A5E38
lbl_801A5E20:
    lbz r3, 0x80(r31)
    lbz r0, 0x81(r31)
    stb r3, 0x26(r1)
    stb r3, 0x25(r1)
    stb r3, 0x24(r1)
    stb r0, 0x27(r1)
lbl_801A5E38:
    rlwinm. r0, r8, 0, 24, 24
    beq lbl_801A5EA4
    lbz r3, lbl_80277850(r13)
    lbz r0, 0x24(r1)
    cmplw r3, r0
    bne lbl_801A5E84
    la r4, lbl_80277850(r13)
    lbz r0, 0x25(r1)
    lbz r3, 0x1(r4)
    cmplw r3, r0
    bne lbl_801A5E84
    lbz r3, 0x2(r4)
    lbz r0, 0x26(r1)
    cmplw r3, r0
    bne lbl_801A5E84
    lbz r3, 0x3(r4)
    lbz r0, 0x27(r1)
    cmplw r3, r0
    beq lbl_801A5F18
lbl_801A5E84:
    lwz r0, 0x24(r1)
    addi r4, r1, 0x14
    li r3, 0x3
    stw r0, 0xc(r1)
    stw r0, lbl_80277850(r13)
    stw r0, 0x14(r1)
    bl GXSetTevColor
    b lbl_801A5F18
lbl_801A5EA4:
    lbz r4, 0x27(r1)
    lbz r0, 0x2f(r1)
    lbz r3, lbl_80277850(r13)
    mullw r4, r4, r0
    lbz r0, 0x24(r1)
    cmplw r3, r0
    srawi r0, r4, 8
    stb r0, 0x27(r1)
    clrlwi r5, r0, 24
    bne lbl_801A5EFC
    la r4, lbl_80277850(r13)
    lbz r0, 0x25(r1)
    lbz r3, 0x1(r4)
    cmplw r3, r0
    bne lbl_801A5EFC
    lbz r3, 0x2(r4)
    lbz r0, 0x26(r1)
    cmplw r3, r0
    bne lbl_801A5EFC
    lbz r0, 0x3(r4)
    cmplw r0, r5
    beq lbl_801A5F18
lbl_801A5EFC:
    lwz r0, 0x24(r1)
    addi r4, r1, 0x10
    li r3, 0x3
    stw r0, 0x8(r1)
    stw r0, lbl_80277850(r13)
    stw r0, 0x10(r1)
    bl GXSetTevColor
lbl_801A5F18:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void setupChanReg() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    lwz r0, 0x4(r3)
    clrrwi. r0, r0, 31
    beq lbl_801A6190
    lhz r5, 0x5c(r3)
    cmplwi r5, 0x0
    beq lbl_801A5FA8
    lhz r0, 0x7a(r3)
    lbz r6, 0x86(r3)
    slwi r4, r0, 16
    lbz r0, 0x82(r3)
    divw r5, r4, r5
    subf r0, r6, r0
    slwi r4, r6, 16
    mullw r0, r5, r0
    add r0, r4, r0
    srawi r0, r0, 16
    stb r0, 0x16(r1)
    stb r0, 0x15(r1)
    stb r0, 0x14(r1)
    lbz r6, 0x87(r3)
    lbz r0, 0x83(r3)
    slwi r4, r6, 16
    subf r0, r6, r0
    mullw r0, r5, r0
    add r0, r4, r0
    srawi r0, r0, 16
    stb r0, 0x17(r1)
    b lbl_801A5FC0
lbl_801A5FA8:
    lbz r0, 0x82(r3)
    stb r0, 0x16(r1)
    stb r0, 0x15(r1)
    stb r0, 0x14(r1)
    lbz r0, 0x83(r3)
    stb r0, 0x17(r1)
lbl_801A5FC0:
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801A5FE0
    li r0, 0xff
    stb r0, 0x1a(r1)
    stb r0, 0x19(r1)
    stb r0, 0x18(r1)
    b lbl_801A60C0
lbl_801A5FE0:
    lhz r5, 0xe(r3)
    cmplwi r5, 0x0
    beq lbl_801A607C
    lhz r0, 0x6c(r3)
    lbz r6, 0x70(r3)
    slwi r0, r0, 16
    lbz r4, 0x12(r3)
    divw r10, r0, r5
    lbz r7, 0x71(r3)
    subf r5, r6, r4
    lbz r0, 0x13(r3)
    lbz r11, 0x72(r3)
    slwi r9, r6, 16
    lbz r4, 0x14(r3)
    mullw r8, r10, r5
    subf r5, r7, r0
    lbz r12, 0x73(r3)
    lbz r0, 0x15(r3)
    subf r4, r11, r4
    slwi r7, r7, 16
    mullw r6, r10, r5
    subf r0, r12, r0
    add r3, r9, r8
    slwi r5, r11, 16
    srawi r8, r3, 16
    slwi r3, r12, 16
    mullw r4, r10, r4
    add r6, r7, r6
    stb r8, 0x18(r1)
    srawi r6, r6, 16
    stb r6, 0x19(r1)
    mullw r0, r10, r0
    add r4, r5, r4
    srawi r4, r4, 16
    stb r4, 0x1a(r1)
    add r0, r3, r0
    srawi r0, r0, 16
    stb r0, 0x1b(r1)
    b lbl_801A6084
lbl_801A607C:
    lwz r0, 0x12(r3)
    stw r0, 0x18(r1)
lbl_801A6084:
    lbz r3, 0x14(r1)
    lbz r0, 0x18(r1)
    lbz r5, 0x15(r1)
    mullw r6, r3, r0
    lbz r4, 0x19(r1)
    lbz r3, 0x16(r1)
    lbz r0, 0x1a(r1)
    srawi r6, r6, 8
    mullw r4, r5, r4
    stb r6, 0x14(r1)
    srawi r4, r4, 8
    mullw r0, r3, r0
    stb r4, 0x15(r1)
    srawi r0, r0, 8
    stb r0, 0x16(r1)
lbl_801A60C0:
    lbz r3, 0x18(r1)
    lbz r0, lbl_80277860(r13)
    cmplw r3, r0
    bne lbl_801A60F4
    la r4, lbl_80277860(r13)
    lbz r3, 0x19(r1)
    lbz r0, 0x1(r4)
    cmplw r3, r0
    bne lbl_801A60F4
    lbz r3, 0x1a(r1)
    lbz r0, 0x2(r4)
    cmplw r3, r0
    beq lbl_801A610C
lbl_801A60F4:
    lwz r0, 0x18(r1)
    addi r4, r1, 0x10
    li r3, 0x0
    stw r0, lbl_80277860(r13)
    stw r0, 0x10(r1)
    bl GXSetChanMatColor
lbl_801A610C:
    li r3, 0x100
    bl HSD_LObjGetActiveByID
    mr. r4, r3
    beq lbl_801A6130
    addi r3, r1, 0x14
    addi r4, r4, 0x10
    mr r5, r3
    bl HSD_MulColor
    b lbl_801A6140
lbl_801A6130:
    li r0, 0x0
    stb r0, 0x16(r1)
    stb r0, 0x15(r1)
    stb r0, 0x14(r1)
lbl_801A6140:
    lbz r3, 0x14(r1)
    lbz r0, lbl_8027785C(r13)
    cmplw r3, r0
    bne lbl_801A6174
    la r4, lbl_8027785C(r13)
    lbz r3, 0x15(r1)
    lbz r0, 0x1(r4)
    cmplw r3, r0
    bne lbl_801A6174
    lbz r3, 0x16(r1)
    lbz r0, 0x2(r4)
    cmplw r3, r0
    beq lbl_801A6190
lbl_801A6174:
    lwz r0, 0x14(r1)
    addi r4, r1, 0xc
    li r3, 0x0
    stw r0, 0x8(r1)
    stw r0, lbl_8027785C(r13)
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
lbl_801A6190:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (08/10/26 13:54) — T5.54: C del port de psdisp.c, escrito desde el asm de GNT4 (KAR solo como referencia de
 * nombres). Las llamadas a GX van a los shims del port (port/src/os/gx.c, sin dibujo hasta F7) y lo que el asm escribe
 * en la FIFO (0xCC008000) va a ps_fifo_* (sin efecto). Lo que se reproduce es la lógica: el recorrido de las 16 listas,
 * las matrices de lbl_8024AC90, la caché de estado GX de las globales lbl_80277848-lbl_80277888 y lo que se guarda en
 * las partículas. La partícula es HSD_Particle (sysdolphin/particle.h).
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.8-T7.9 las funciones de GX del port (port/src/os/gx/, antes gx.c)
 * escriben su FIFO y __GXData como el SDK, y desde T7.10 esa FIFO llega a la imagen (volcado .dff y dffview). Los ps_fifo_*
 * llaman a gxfifo_* desde T7.7. */
#include "game/sdk.h"   /* gnames.h: __assert y OSReport del DOL; Mtx, GXBegin, GXSetVtxDesc… */
#include "guest/ppcfp.h"
#include "guest/ppcint.h"
#include "sysdolphin/initialize.h" /* GXColor */
#include "sysdolphin/particle.h"

#pragma GCC diagnostic ignored "-Wscalar-storage-order" /* matrices big-endian de consola pasadas como f32* */

/* lbl_8024AC90 (0xAC B): matrices del dibujo de partículas, que psDispParticles calcula al empezar */
typedef struct DISC_STRUCT PsDispMtx {
    f32 view[12];              /* 0x00 vista del CObj en curso (3×4) */
    f32 proj[7];               /* 0x30 GXGetProjectionv: tipo (0.0 = perspectiva) y p0-p5 */
    f32 clip[8];               /* 0x4C filas x e y de proyección × vista (para recortar en pantalla) */
    u8 pad6C[0x10];            /* 0x6C */
    f32 inv[12];               /* 0x7C inversa de la vista */
} PsDispMtx;
GMEM_ASSERT_SIZE(PsDispMtx, 0xAC);

extern PsDispMtx lbl_8024AC90;
extern gf32 lbl_8024AD3C[13];    /* 0xAC de lo anterior: HSD_MtxGetRotationMtx de la inversa */
extern gu32 lbl_8024A870[];      /* = lbl_8024A670 + PS_BANK_TEX: grupos de texturas por banco */
extern gu32 lbl_8024A970[];      /* = lbl_8024A670 + PS_BANK_FORM: formas por banco */
extern u8 lbl_80205880[];        /* .rodata: Mtx identidad */
extern char lbl_80218900[];      /* .data: +0x40 coordenadas de textura de los puntos, +0x60 "Particle:setBlendMode:Unknown
                                  * mode\n", +0x84 "psdisp.c" */
extern char lbl_80276BD4[];      /* "0" */
extern gu8 lbl_80276BD0;         /* frames sin dibujo (modo 0); valor inicial 0x7B */
extern gu32 lbl_80277848;        /* HSD_Fog de las partículas con el bit 0x01000000 */
extern gs32 lbl_8027784C;        /* matriz de posición en curso (caché de GXSetCurrentMtx) */
extern GXColor lbl_80277850, lbl_80277854, lbl_80277858; /* registros de TEV 3, 2 y 1 */
extern GXColor lbl_8027785C, lbl_80277860; /* color ambiente y de material del canal 4 */
extern gu32 lbl_80277864;        /* kind & 0x80100000 de la última partícula (canales) */
extern gs32 lbl_80277868;        /* modo de mezcla en curso (kind >> 22 & 3) */
extern gf32 lbl_8027786C, lbl_80277870, lbl_80277874, lbl_80277878, lbl_8027787C, lbl_80277880; /* ejes de la
                                  * cámara: inv[8] ∓ inv[9], inv[4] ∓ inv[5], inv[0] ∓ inv[1] */
extern gs32 lbl_80277884;
extern gs32 lbl_80277888;        /* tamaño de punto en curso */
extern const gf32 lbl_8027BE70;  /* 0.0 */
extern const gf32 lbl_8027BE74;  /* 1.1920929e-07 (FLT_EPSILON): tamaño mínimo */
extern const gf32 lbl_8027BE78;  /* 2.0 */
extern const gf32 lbl_8027BE7C;  /* 1.0 */
extern const gf32 lbl_8027BE80;  /* 255.0 */
extern const gf32 lbl_8027BE84;  /* 6.0 */
extern const gf64 lbl_8027BE88;  /* 42.5 */

void __assert(char* file, int line, char* cond);
void HSD_FogSet(void* fog);
void HSD_StateInvalidate(int what);
u32 PSMTXInverse(const f32* src, f32* inv);
void PSMTXScale(f32* m, f32 x, f32 y, f32 z);
void HSD_MtxGetRotationMtx(f32* m, f32* r, s32 a, s32 b);
u32 HSD_LObjGetLightMaskDiffuse(void);
u32 HSD_LObjGetLightMaskAttnFunc(void);
void psSetupTevInvalidState(void);
void psSetupTevCommon(void);
void psSetupTev(HSD_Particle* p);
HSD_Particle* particleSort(s32 linkNo, gu32* first, gu32* second);
void GXSetChanMatColor(s32 chan, GXColor color);
void GXSetChanAmbColor(s32 chan, GXColor color);
void GXSetTevColor(u32 id, GXColor color);
void GXSetZCompLoc(u8 before_tex);
void GXGetProjectionv(f32* p);
void GXEnableTexOffsets(s32 coord, u8 line_enable, u8 point_enable);
void GXSetCullMode(s32 mode);
void GXSetArray(s32 attr, void* base, u8 stride);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetAlphaCompare(int c0, u8 r0, int op, int c1, u8 r1);
void GXSetNumChans(u8 n);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetZMode(u8 enable, int func, u8 update);
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type);
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx);
void GXInitTlutObj(void* obj, void* lut, u32 fmt, u16 n_entries);
void GXLoadTlut(void* obj, u32 name);
void GXInitTexObjCI(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap, u32 tlut_name);
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXInitTexObjLOD(void* obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp,
                     u8 edge_lod, u32 max_aniso);
void GXLoadTexObj(void* obj, u32 id);
void GXSetPointSize(u8 size, int fmt);
void GXClearVtxDesc(void);

/* subrutinas de la TU (shape = entrada de la tabla de formas del banco, dirección de consola o 0) */
void psDispSub(HSD_Particle* p, u32 shape);
void psDispSubAppSRT(HSD_Particle* p, u32 shape);
HSD_Particle* psDispSubPointTrail(HSD_Particle* p);
void psDispSubAPPSRTPoint(HSD_Particle* p);
void setupTevReg(HSD_Particle* p);
void setupChanReg(HSD_Particle* p);

#define PS_W(a) (DP(gu32, (a))->v)  /* palabra de consola en la dirección a */

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void ps_fifo_u8(u8 v) { gxfifo_u8(v); }
static void ps_fifo_f32(f32 v) { gxfifo_f32(v); }

/* RKO (08/10/26 19:25) — T5.55: psDispParticles(mask, mode), dibujo de las listas de partículas, desde el asm (C de
 * T5.54, retirado sin validar; repasado instrucción a instrucción y validado con particleSort, los PSMTX y la FIFO).
 *   - mode 0: solo cuenta el frame en lbl_80276BD0 (u8; de 0xFF vuelve a 1) y sale.
 *   - Para cada lista i < 16 con el bit i de mask: particleSort(i, &first, &second); mode 1 dibuja la primera mitad
 *     (bit 0x8 de kind) y para en la primera sin él; mode 2 dibuja la segunda; otro modo, nada.
 *   - Partículas con size < FLT_EPSILON (fcmpo + blt: NaN se dibuja), fuera.
 *   - La primera que se dibuja inicializa el estado: cachés a -1, fog y canales, colores de TEV, matrices de
 *     lbl_8024AC90 (vista, inversa, proyección × vista con fmadds), ejes de cámara, matrices 0 y 3, formatos de
 *     vértice 0-5.
 *   - Por partícula, solo lo que cambia: mezcla (kind >> 22 & 3), test de alfa (+0x56 con referencias +0x57/+0x58,
 *     interpoladas hacia +0x7E/+0x7F con +0x7C/+0x54 si +0x54 ≠ 0), TEV (psSetupTev), canales (kind & 0x80100000),
 *     setupChanReg/setupTevReg, z (kind & 0x10000008), fog (bit 0x01000000 frente a la anterior, aunque esa no se
 *     dibujara) y, con 0x400, la matriz de textura (0x20/0x40 = repetir en espejo), paleta y textura del grupo
 *     (tex_group, pose, palette) con su LOD (0x200).
 *   - Dibujo: 0x40000000 = punto (con AppSRT → psDispSubAPPSRTPoint; 0x00100000 → psDispSubPointTrail, de cuyo
 *     retorno, la propia partícula, sigue el recorrido; si no, un punto de tamaño 6·size, 255 si size > 42.5) y si no,
 *     psDispSubAppSRT o psDispSub con la entrada de forma (bank, tex_group, pose).
 *   - Al final, HSD_StateInvalidate(-1) si se dibujó algo.
 * Los registros que el asm deja sin iniciar hasta la primera partícula (r14, r15, r23, r24) se usan solo después de
 * iniciarlos: aquí tienen valor desde el principio. Del r15 (kind de la anterior) solo se mira el bit 0x01000000, que
 * la inicialización borra (el asm reutiliza r15 para el wrap_t de la textura, pero lo recarga con kind al acabar cada
 * partícula, también las que se saltan por tamaño). T5.55: el `if (lbl_8027784C.v != 0)` del punto suelto no se da
 * nunca (solo psdisp escribe esa global y la deja a 0 tras la inicialización), igual que el default de la mezcla. */
void psDispParticles(u32 mask, s32 mode) {
    HSD_Particle* p;
    gu32 first, second;
    s32 first_draw = 1;         /* sp+0xD8 */
    s32 acomp = 0;              /* sp+0xE0 */
    u8 aref0 = 0, aref1 = 0xFF; /* sp+0xDD, sp+0xDC */
    u32 lod = 0;                /* r22: kind & 0x200 del último LOD */
    u32 cur_img = 0;            /* r24 */
    u32 texmtx = (u32)-1;       /* r23: kind & 0x60 de la matriz de textura */
    u32 zmode = (u32)-1;        /* r14: kind & 0x10000008 */
    u32 prev_kind = 0;          /* r15 */
    u32 texobj[8];              /* sp+0x50: GXTexObj */
    u32 tlutobj[3] = {0, 0, 0}; /* sp+0x34: GXTlutObj */
    /* RKO (24/10/26 17:44) — T7.9 (P2): tlutobj a 0 solo en el port: GXInitTlutObj conserva los bits 21-23 de +4 y los bytes
     * +0xA-0xB, y GXLoadTlut manda +4 a la FIFO (BP 0x64) y copia +8 en la región de TLUT de __GXData; sin iniciar, era
     * basura de la pila del host (en la consola, de la suya). */
    s32 i;

    if (mode == 0) {
        u8 n = lbl_80276BD0.v;
        lbl_80276BD0.v = n < 0xFF ? (u8)(n + 1) : 1;
        return;
    }
    for (i = 0; i < 16; i++) {
        if (!(mask & PPC_SLW(1, i))) {
            continue;
        }
        particleSort(i, &first, &second);
        if (mode == 2) {
            p = DP(HSD_Particle, second.v);
        } else if (mode == 1) {
            p = DP(HSD_Particle, first.v);
        } else {
            continue;
        }
        for (; p != NULL; prev_kind = p->kind, p = DP(HSD_Particle, p->next)) {
            u32 k, shape, form;
            u8 ref0, ref1, ac;

            if (mode == 1 && !(p->kind & 8)) {
                break;
            }
            if (p->size < lbl_8027BE74.v) {
                continue;
            }
            if (first_draw != 0) {
                Mtx m3;
                gu32* src = (gu32*)lbl_80205880;
                PsDispMtx* M = &lbl_8024AC90;
                s32 j;

                lbl_80277888.v = -1;
                lbl_80277884.v = -1;
                lbl_80277864.v = (u32)-1;
                cur_img = 0;
                psSetupTevInvalidState();
                prev_kind &= ~0x01000000u;
                texmtx = (u32)-1;
                zmode = (u32)-1;
                HSD_FogSet(NULL);
                lbl_80277860.r = lbl_80277860.g = lbl_80277860.b = lbl_80277860.a = 0xFF;
                lbl_8027785C.r = lbl_8027785C.g = lbl_8027785C.b = lbl_8027785C.a = 0xFF;
                GXSetChanMatColor(4, lbl_80277860);
                GXSetChanAmbColor(4, lbl_8027785C);
                psSetupTevInvalidState();
                psSetupTevCommon();
                lbl_80277858.r = lbl_80277858.g = lbl_80277858.b = lbl_80277858.a = 0xFF;
                lbl_80277854.r = lbl_80277854.g = lbl_80277854.b = lbl_80277854.a = 0;
                lbl_80277850.r = lbl_80277850.g = lbl_80277850.b = lbl_80277850.a = 0xFF;
                GXSetTevColor(1, lbl_80277858);
                GXSetTevColor(2, lbl_80277854);
                GXSetTevColor(3, lbl_80277850);
                lbl_80277868.v = -1;
                GXSetZCompLoc(0);
                HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])(void*)M->view);
                PSMTXInverse((f32*)M->view, (f32*)M->inv);
                GXGetProjectionv((f32*)M->proj);
                if (lbl_8027BE70.v == M->proj[0]) {
                    /* perspectiva: x = p0·fila0 + p1·fila2, y = p2·fila1 + p3·fila2 (fmadds, un redondeo) */
                    f32 p0 = M->proj[1], p1 = M->proj[2], p2 = M->proj[3], p3 = M->proj[4];
                    f32 a8 = M->view[8], a9 = M->view[9], a10 = M->view[10], a11 = M->view[11];
                    f32 c0 = PPC_FMADDS(p0, M->view[0], PPC_FMULS(p1, a8));
                    f32 c1 = PPC_FMADDS(p0, M->view[1], PPC_FMULS(p1, a9));
                    f32 c2 = PPC_FMADDS(p0, M->view[2], PPC_FMULS(p1, a10));
                    f32 c3 = PPC_FMADDS(p0, M->view[3], PPC_FMULS(p1, a11));
                    f32 c4 = PPC_FMADDS(p2, M->view[4], PPC_FMULS(p3, a8));
                    f32 c5 = PPC_FMADDS(p2, M->view[5], PPC_FMULS(p3, a9));
                    f32 c6 = PPC_FMADDS(p2, M->view[6], PPC_FMULS(p3, a10));
                    f32 c7 = PPC_FMADDS(p2, M->view[7], PPC_FMULS(p3, a11));
                    M->clip[0] = c0; M->clip[1] = c1; M->clip[2] = c2; M->clip[3] = c3;
                    M->clip[4] = c4; M->clip[5] = c5; M->clip[6] = c6; M->clip[7] = c7;
                } else {
                    /* ortográfica: x = p0·fila0 + p1, y = p2·fila1 + p3 */
                    f32 p0 = M->proj[1], p1 = M->proj[2], p2 = M->proj[3], p3 = M->proj[4];
                    f32 c0 = PPC_FMADDS(p0, M->view[0], p1);
                    f32 c1 = PPC_FMADDS(p0, M->view[1], p1);
                    f32 c2 = PPC_FMADDS(p0, M->view[2], p1);
                    f32 c3 = PPC_FMADDS(p0, M->view[3], p1);
                    f32 c4 = PPC_FMADDS(p2, M->view[4], p3);
                    f32 c5 = PPC_FMADDS(p2, M->view[5], p3);
                    f32 c6 = PPC_FMADDS(p2, M->view[6], p3);
                    f32 c7 = PPC_FMADDS(p2, M->view[7], p3);
                    M->clip[0] = c0; M->clip[1] = c1; M->clip[2] = c2; M->clip[3] = c3;
                    M->clip[4] = c4; M->clip[5] = c5; M->clip[6] = c6; M->clip[7] = c7;
                }
                {
                    f32 i0 = M->inv[0], i1 = M->inv[1], i4 = M->inv[4], i5 = M->inv[5], i8 = M->inv[8], i9 = M->inv[9];
                    lbl_80277880.v = i0 + i1;
                    lbl_8027787C.v = i0 - i1;
                    lbl_80277878.v = i4 + i5;
                    lbl_80277874.v = i4 - i5;
                    lbl_80277870.v = i8 + i9;
                    lbl_8027786C.v = i8 - i9;
                }
                GXLoadPosMtxImm((f32(*)[4])(void*)M->view, 0);
                for (j = 0; j < 12; j++) {
                    ((gu32*)m3)[j].v = src[j].v;   /* copia de la identidad tal cual (palabras big-endian) */
                }
                GXLoadPosMtxImm(m3, 3);
                /* el asm deja el 3 y, como no es 0, lo vuelve a poner a 0 con GXSetCurrentMtx(0) */
                lbl_8027784C.v = 3;
                lbl_8027784C.v = 0;
                GXSetCurrentMtx(0);
                GXEnableTexOffsets(0, 1, 1);
                HSD_MtxGetRotationMtx((f32*)M->inv, (f32*)lbl_8024AD3C, 0x7A, 0x78);
                GXSetCullMode(2);
                GXSetArray(0xD, lbl_80218900 + 0x40, 2);
                GXSetVtxAttrFmt(0, 9, 1, 4, 0);
                GXSetVtxAttrFmt(0, 0xD, 1, 0, 0);
                GXSetVtxAttrFmt(1, 9, 1, 4, 0);
                GXSetVtxAttrFmt(2, 9, 1, 4, 0);
                GXSetVtxAttrFmt(2, 0xB, 1, 5, 0);
                GXSetVtxAttrFmt(2, 0xD, 1, 0, 0);
                GXSetVtxAttrFmt(3, 9, 1, 4, 0);
                GXSetVtxAttrFmt(3, 0xB, 1, 5, 0);
                GXSetVtxAttrFmt(4, 9, 1, 4, 0);
                GXSetVtxAttrFmt(4, 0xD, 1, 4, 0);
                GXSetVtxAttrFmt(5, 9, 1, 4, 0);
                GXSetVtxAttrFmt(5, 0xB, 1, 5, 0);
                GXSetVtxAttrFmt(5, 0xD, 1, 4, 0);
                first_draw = 0;
            }

            /* mezcla */
            k = (p->kind >> 22) & 3;
            if ((s32)k != lbl_80277868.v) {
                lbl_80277868.v = (s32)k;
                switch (k) {
                case 0: GXSetBlendMode(1, 4, 5, 0); break;
                case 1: GXSetBlendMode(1, 4, 1, 0); break;
                case 2: GXSetBlendMode(3, 4, 5, 0); break;
                case 3: GXSetBlendMode(1, 2, 0, 0); break;
                default: OSReport(lbl_80218900 + 0x60); break;
                }
            }

            /* test de alfa: referencias interpoladas (16.16) de +0x57/+0x58 hacia +0x7E/+0x7F */
            if (p->u54 != 0) {
                s32 t = PPC_DIVW((s32)((u32)p->u7C << 16), (s32)p->u54);
                ref0 = (u8)(((((u32)p->u7E[0] << 16) + (u32)t * (u32)((s32)p->u57 - (s32)p->u7E[0])) >> 16));
                ref1 = (u8)(((((u32)p->u7E[1] << 16) + (u32)t * (u32)((s32)p->u58 - (s32)p->u7E[1])) >> 16));
            } else {
                ref0 = p->u57;
                ref1 = p->u58;
            }
            ac = p->u56;
            if (acomp != (s32)ac || aref0 != ref0 || aref1 != ref1) {
                acomp = ac;
                aref0 = ref0;
                aref1 = ref1;
                GXSetAlphaCompare((ac >> 3) & 7, ref0, (ac >> 6) & 3, ac & 7, ref1);
            }
            psSetupTev(p);

            /* canales de color: 0x80000000 = luces en el color, 0x00100000 = alfa del vértice */
            k = p->kind & 0x80100000u;
            if (k != lbl_80277864.v) {
                s32 v;

                lbl_80277864.v = k;
                GXSetNumChans(1);
                v = (s32)lbl_80277864.v;
                if (v == (s32)0x80100000) {
                    s32 attn = HSD_LObjGetLightMaskAttnFunc() != 0 ? 1 : 2;
                    u32 lm = HSD_LObjGetLightMaskDiffuse();
                    GXSetChanCtrl(0, 1, 0, 0, lm, 0, attn);
                    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
                } else if (v > (s32)0x80100000 ? v == 0x00100000 : 0) {
                    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
                } else if (v > (s32)0x80100000 || v >= (s32)0x80000001) {
                    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
                } else {
                    s32 attn = HSD_LObjGetLightMaskAttnFunc() != 0 ? 1 : 2;
                    u32 lm = HSD_LObjGetLightMaskDiffuse();
                    GXSetChanCtrl(0, 1, 0, 0, lm, 0, attn);
                    GXSetChanCtrl(2, 0, 0, 0, 0, 0, 2);
                }
                GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
            }
            setupChanReg(p);
            setupTevReg(p);

            /* z: 0x10000000 = sin test, 0x8 = con escritura */
            k = p->kind;
            if ((k & 0x10000008u) != zmode) {
                zmode = k & 0x10000008u;
                GXSetZMode(((k >> 28) & 1) ^ 1, 3, (zmode & 8) ? 1 : 0);
            }

            /* fog: el bit 0x01000000 frente al de la partícula anterior (dibujada o no) */
            k = p->kind;
            if ((k ^ prev_kind) & 0x01000000u) {
                if (k & 0x01000000u) {
                    HSD_FogSet(DP(void, lbl_80277848.v));
                } else {
                    HSD_FogSet(NULL);
                }
            }

            /* forma: tabla del banco → entrada tex_group → (+4)[pose] */
            shape = 0;
            form = lbl_8024A970[p->bank].v;
            if (form != 0) {
                u32 e = PS_W(form + ((u32)p->tex_group << 2));
                if (e != 0 && e + 4 != 0) {
                    shape = PS_W(e + ((u32)p->pose << 2) + 4);
                }
            }

            /* textura */
            k = p->kind;
            if (k & 0x400) {
                f32 ss, st;
                u32 wrap_s, wrap_t, tg, fmt, w, h, imgs, img;

                if (k & 0x20) {
                    ss = lbl_8027BE78.v;
                    wrap_s = 2;
                } else {
                    ss = lbl_8027BE7C.v;
                    wrap_s = 0;
                }
                if (k & 0x40) {
                    st = lbl_8027BE78.v;
                    wrap_t = 2;
                } else {
                    st = lbl_8027BE7C.v;
                    wrap_t = 0;
                }
                if ((k & 0x60) != texmtx) {
                    gf32 tm[12] __attribute__((aligned(8)));   /* sp+0x70 */

                    texmtx = k & 0x60;
                    cur_img = 0;
                    PSMTXScale((f32*)tm, ss, st, lbl_8027BE7C.v);
                    if (p->kind & 0x40) {
                        tm[7].v = lbl_8027BE7C.v;   /* traslación en t: el espejo de [1, 2] a [-1, 1] */
                    }
                    GXLoadTexMtxImm(tm, 0x1E, 1);
                    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
                }
                tg = PS_W(lbl_8024A870[p->bank].v + ((u32)p->tex_group << 2));
                if (tg != 0) {
                    fmt = PS_W(tg + 4);
                    imgs = tg + 0x18;
                    w = PS_W(tg + 0xC);
                    h = PS_W(tg + 0x10);
                } else {
                    fmt = 0;
                    h = 0;
                    w = 0;
                    imgs = 0;
                }
                img = imgs != 0 ? PS_W(imgs + ((u32)p->pose << 2)) : 0;
                if (((s32)fmt == 8 || (s32)fmt == 9) && imgs != 0) {
                    u32 pals = imgs + (PS_W(tg) << 2);

                    if (pals != 0) {
                        u32 lut;

                        if (p->palette != 0xFF) {
                            lut = PS_W(pals + ((u32)p->palette << 2));
                        } else if (p->kind & 0x10) {
                            lut = PS_W(pals);
                        } else {
                            lut = PS_W(pals + ((u32)p->pose << 2));
                        }
                        if (lut != 0) {
                            u32 tfmt = PS_W(tg + 8);
                            u16 n = (s32)fmt == 8 ? 0x10 : 0x100;

                            /* T5.55: la paleta y la imagen van tal cual (el asm no las lee; el shim solo guarda la
                             * dirección): GP_RAW, sin comprobar la ventana */
                            GXInitTlutObj(tlutobj, GP_RAW(void, lut), tfmt, n);
                            GXLoadTlut(tlutobj, 0);
                        }
                        cur_img = 0;
                    }
                }
                if (cur_img != img && img != 0) {
                    s32 f = (s32)fmt;
                    u32 kk;

                    cur_img = img;
                    if (f < 0xA && f > 7) {
                        GXInitTexObjCI(texobj, GP_RAW(void, img), (u16)w, (u16)h, fmt, wrap_s, wrap_t, 0, 0);
                    } else if ((f < 0xA && f >= 0 && f != 7) || f == 0xE) {
                        GXInitTexObj(texobj, GP_RAW(void, img), (u16)w, (u16)h, fmt, wrap_s, wrap_t, 0);
                    } else {
                        __assert(lbl_80218900 + 0x84, 0x75A, lbl_80276BD4);
                    }
                    kk = p->kind;
                    lod = kk & 0x200;
                    GXInitTexObjLOD(texobj, lod == 0, ((kk >> 9) & 1) ^ 1, lbl_8027BE70.v, lbl_8027BE70.v,
                                    lbl_8027BE70.v, 0, 0, 0);
                    GXLoadTexObj(texobj, 0);
                }
                k = p->kind & 0x200;
                if (lod != k) {
                    u32 f = k == 0;

                    lod = k;
                    GXInitTexObjLOD(texobj, f, f, lbl_8027BE70.v, lbl_8027BE70.v, lbl_8027BE70.v, 0, 0, 0);
                    GXLoadTexObj(texobj, 0);
                }
            }

            /* dibujo */
            k = p->kind;
            if (k & 0x40000000) {
                if (p->appsrt != 0) {
                    psDispSubAPPSRTPoint(p);
                } else if (k & 0x00100000) {
                    p = psDispSubPointTrail(p);
                } else {
                    f32 sz;
                    s32 n;

                    if (lbl_8027784C.v != 0) {
                        lbl_8027784C.v = 0;
                        GXSetCurrentMtx(0);
                    }
                    sz = p->size;
                    n = PPC_FCTIWZ((f64)sz > lbl_8027BE88.v ? lbl_8027BE80.v : PPC_FMULS(lbl_8027BE84.v, sz));
                    if (lbl_80277888.v != (s32)(n & 0xFF)) {
                        lbl_80277888.v = n & 0xFF;
                        GXSetPointSize((u8)n, 5);
                    }
                    if (p->kind & 0x400) {
                        GXClearVtxDesc();
                        GXSetVtxDesc(9, 1);
                        GXSetVtxDesc(0xD, 2);
                        GXBegin(0xB8, 0, 1);
                    } else {
                        GXClearVtxDesc();
                        GXSetVtxDesc(9, 1);
                        GXBegin(0xB8, 1, 1);
                    }
                    ps_fifo_f32(p->pos[0]);
                    ps_fifo_f32(p->pos[1]);
                    ps_fifo_f32(p->pos[2]);
                    if (p->kind & 0x400) {
                        ps_fifo_u8(1);   /* índice de la coordenada de textura (lbl_80218900 + 0x40) */
                    }
                }
            } else if (p->appsrt != 0) {
                psDispSubAppSRT(p, shape);
            } else {
                psDispSub(p, shape);
            }
        }
    }
    if (first_draw == 0) {
        HSD_StateInvalidate(-1);
    }
}

/* RKO (08/10/26 14:12) — T5.54: ayudantes comunes de las subrutinas de dibujo (desde el asm; en el original van en
 * línea en cada función) */
#include <math.h>
/* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_sin(f64 x);
f64 msl_cos(f64 x);
f64 msl_tan(f64 x);
f64 msl_atan2(f64 y, f64 x);

#define PS_F(a) (DP(gf32, (a))->v)  /* float de consola en la dirección a */

void* HSD_LObjGetActiveByID(s32 id);
void HSD_MulColor(GXColor* a, GXColor* b, GXColor* dst);
void GXSetLineWidth(u8 width, u32 tex_offsets);

/* interpolación 16.16 de un byte, de «from» hacia «to»: from + (to - from)·t (mullw/add/srawi, se queda el byte) */
static u8 ps_lerp8(s32 t, u8 from, u8 to) {
    return (u8)((((u32)from << 16) + (u32)t * (u32)((s32)to - (s32)from)) >> 16);
}

/* color interpolado: con len ≠ 0, t = (cnt << 16) / len (divw) y cada canal de from hacia to; si no, to tal cual */
static void ps_color_lerp(GXColor* out, u16 len, u16 cnt, const u8* from, const u8* to) {
    if (len != 0) {
        s32 t = PPC_DIVW((s32)((u32)cnt << 16), (s32)len);

        out->r = ps_lerp8(t, from[0], to[0]);
        out->g = ps_lerp8(t, from[1], to[1]);
        out->b = ps_lerp8(t, from[2], to[2]);
        out->a = ps_lerp8(t, from[3], to[3]);
    } else {
        out->r = to[0];
        out->g = to[1];
        out->b = to[2];
        out->a = to[3];
    }
}

static int ps_color_eq(const GXColor* a, const GXColor* b) {
    return a->r == b->r && a->g == b->g && a->b == b->b && a->a == b->a;
}

/* posición de una partícula «polar» (kind & 4) respecto a su generador g (dirección de consola): ángulos en +0x38/+0x3C
 * (sin/cos de MSL con frsp), radio |g+0x48| + (p+0x34 - g+0x60)·tan|g+0x4C| escalado por p+0x30, giro p+0x2C - g+0x3C,
 * y el centro del generador en g+0x24. Mismas operaciones (fmuls/fmadds/fmsubs) que el asm. */
static void ps_polar_pos(HSD_Particle* p, u32 g, f32* x, f32* y, f32* z) {
    f32 s38 = PPC_FRSP(msl_sin(p->grav));
    f32 s3C = PPC_FRSP(msl_sin(p->fric));
    f32 c38 = PPC_FRSP(msl_cos(p->grav));
    f32 c3C = PPC_FRSP(msl_cos(p->fric));
    f32 d = p->vel[2] - PS_F(g + 0x60);
    f32 a = p->vel[0] - PS_F(g + 0x3C);
    f32 r = PS_F(g + 0x48), t, h, sa, nh, e0, e1, e2, e3, e4, e5, e6;

    if (r < lbl_8027BE70.v) {
        r = -r;
    }
    t = PS_F(g + 0x4C);
    if (t < lbl_8027BE70.v) {
        t = -t;
    }
    r = PPC_FMADDS(d, PPC_FRSP(msl_tan(t)), r);
    r = PPC_FMULS(r, p->vel[1]);
    h = PPC_FMULS(r, PPC_FRSP(msl_cos(a)));
    sa = PPC_FRSP(msl_sin(a));
    nh = -h;
    e0 = PPC_FMULS(d, s3C);
    e1 = PPC_FMULS(r, sa);
    e2 = PPC_FMADDS(h, c3C, e0);
    e3 = PPC_FMADDS(s3C, PPC_FMULS(nh, s38), PPC_FMULS(e1, c38));
    e4 = PPC_FMSUBS(s3C, PPC_FMULS(nh, c38), PPC_FMULS(e1, s38));
    e5 = PPC_FMADDS(c3C, PPC_FMULS(d, s38), e3);
    e6 = PPC_FMADDS(c3C, PPC_FMULS(d, c38), e4);
    *x = PS_F(g + 0x24) + e2;
    *y = PS_F(g + 0x28) + e5;
    *z = PS_F(g + 0x2C) + e6;
}

/* RKO (08/10/26 14:12) — T5.54: psDispSubPointTrail, estela de un punto (kind 0x40000000 | 0x00100000, sin AppSRT),
 * desde el asm: matriz 0 (caché lbl_8027784C), grosor de línea 6·size (255 si size > 42.5; caché lbl_80277884) y una
 * línea (GX_LINES, formato 2 con textura o 3 sin ella) del origen al punto. Origen: con kind & 4, la posición polar
 * respecto al generador (la propia posición si no tiene); si no, pos - vel. Color: blanco con 0x80 (también 0x80000080),
 * y si no (0 o 0x80000000) el primario interpolado (+0x0E/+0x6C, de +0x70 hacia +0x12); el alfa del origen va
 * multiplicado por +0x88. La línea solo va a la FIFO. Devuelve la propia partícula. */
HSD_Particle* psDispSubPointTrail(HSD_Particle* p) {
    /* RKO (24/10/26 18:28) — T7.9 (R): pos - vel con PPC_FSUBS (fsubs con el NaN de Gekko; regla de T5.60): con - plano, un
     * inf - inf daba el NaN de x86 (0xFFC00000) en la FIFO en lugar de 0x7FC00000 */
    f32 x0, y0, z0;
    GXColor c = {0, 0, 0, 0};   /* en el asm, sin escribir si kind & 0x80000080 no es 0, 0x80, 0x80000000 ni 0x80000080 */
    s32 n, k;
    u32 g;

    if (lbl_8027784C.v != 0) {
        lbl_8027784C.v = 0;
        GXSetCurrentMtx(0);
    }
    n = PPC_FCTIWZ((f64)p->size > lbl_8027BE88.v ? lbl_8027BE80.v : PPC_FMULS(lbl_8027BE84.v, p->size));
    if (lbl_80277884.v != (s32)(n & 0xFF)) {
        lbl_80277884.v = n & 0xFF;
        GXSetLineWidth((u8)n, 5);
    }
    if (p->kind & 4) {
        g = p->gen;
        if (g == 0) {
            x0 = p->pos[0];
            y0 = p->pos[1];
            z0 = p->pos[2];
        } else {
            ps_polar_pos(p, g, &x0, &y0, &z0);
        }
    } else {
        x0 = PPC_FSUBS(p->pos[0], p->vel[0]);
        y0 = PPC_FSUBS(p->pos[1], p->vel[1]);
        z0 = PPC_FSUBS(p->pos[2], p->vel[2]);
    }
    k = (s32)(p->kind & 0x80000080u);
    if (k == 0) {
        ps_color_lerp(&c, p->u0E, p->u6C, p->u70, p->prim_col);
    } else if (k > 0 ? k == 0x80 : k == (s32)0x80000080) {
        c.r = c.g = c.b = c.a = 0xFF;
    } else if (k < 0 && k < (s32)0x80000001) {
        ps_color_lerp(&c, p->u0E, p->u6C, p->u70, p->prim_col);
    }
    if (p->kind & 0x400) {
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 2);
        GXBegin(0xA8, 2, 2);
    } else {
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXBegin(0xA8, 3, 2);
    }
    ps_fifo_f32(x0);
    ps_fifo_f32(y0);
    ps_fifo_f32(z0);
    ps_fifo_u8(c.r);
    ps_fifo_u8(c.g);
    ps_fifo_u8(c.b);
    ps_fifo_u8((u8)PPC_FCTIWZ(PPC_FMULS((f32)c.a, p->u88)));
    if (p->kind & 0x400) {
        ps_fifo_u8(0);
    }
    ps_fifo_f32(p->pos[0]);
    ps_fifo_f32(p->pos[1]);
    ps_fifo_f32(p->pos[2]);
    ps_fifo_u8(c.r);
    ps_fifo_u8(c.g);
    ps_fifo_u8(c.b);
    ps_fifo_u8(c.a);
    if (p->kind & 0x400) {
        ps_fifo_u8(1);
    }
    return p;
}

/* RKO (08/10/26 14:12) — T5.54: setupTevReg, colores de los registros de TEV de una partícula (caché en
 * lbl_80277850-58), desde el asm. Primario (+0x0E/+0x6C, de +0x70 hacia +0x12) y de entorno (+0x10/+0x6E, de +0x74
 * hacia +0x16) interpolados. Con 0x80, o sin 0x80000000 ni 0x00100000: registro 1 = primario y registro 2 = entorno
 * (con 0x80) o negro. Con 0x80000000: registro 3 = gris (+0x5A/+0x78, de +0x84 hacia +0x80; el alfa de +0x85 hacia
 * +0x81), con el alfa multiplicado por el del primario (>> 8) si no hay 0x80. */
void setupTevReg(HSD_Particle* p) {
    GXColor prim, env, c;
    u32 k;

    ps_color_lerp(&prim, p->u0E, p->u6C, p->u70, p->prim_col);
    ps_color_lerp(&env, p->u10, p->u6E, p->u74, p->env_col);
    k = p->kind;
    if ((k & 0x80) || (!(k & 0x80000000u) && !(k & 0x00100000u))) {
        if (!ps_color_eq(&lbl_80277858, &prim)) {
            lbl_80277858 = prim;
            GXSetTevColor(1, prim);
        }
        if (p->kind & 0x80) {
            if (!ps_color_eq(&lbl_80277854, &env)) {
                lbl_80277854 = env;
                GXSetTevColor(2, env);
            }
        } else if (lbl_80277854.r != 0 || lbl_80277854.g != 0 || lbl_80277854.b != 0 || lbl_80277854.a != 0) {
            lbl_80277854.r = lbl_80277854.g = lbl_80277854.b = lbl_80277854.a = 0;
            GXSetTevColor(2, lbl_80277854);
        }
    }
    k = p->kind;
    if (k & 0x80000000u) {
        if (p->u5A != 0) {
            s32 t = PPC_DIVW((s32)((u32)p->u78 << 16), (s32)p->u5A);

            c.r = c.g = c.b = ps_lerp8(t, p->u84[0], p->u80[0]);
            c.a = ps_lerp8(t, p->u84[1], p->u80[1]);
        } else {
            c.r = c.g = c.b = p->u80[0];
            c.a = p->u80[1];
        }
        if (!(k & 0x80)) {
            c.a = (u8)(((s32)c.a * (s32)prim.a) >> 8);
        }
        if (!ps_color_eq(&lbl_80277850, &c)) {
            lbl_80277850 = c;
            GXSetTevColor(3, c);
        }
    }
}

/* RKO (08/10/26 14:12) — T5.54: setupChanReg, colores del canal 0 de una partícula con luces (kind & 0x80000000; caché
 * en lbl_8027785C/60), desde el asm. Ambiente gris (+0x5C/+0x7A, de +0x86 hacia +0x82; alfa de +0x87 hacia +0x83).
 * Material: blanco con 0x80; si no, el primario interpolado, que además multiplica el ambiente (>> 8, sin el alfa).
 * Ambiente × color de la luz 0x100 (HSD_MulColor; negro sin ella). Solo se comparan r, g, b. */
void setupChanReg(HSD_Particle* p) {
    GXColor amb, mat;
    u8* lobj;

    if (!(p->kind & 0x80000000u)) {
        return;
    }
    if (p->u5C != 0) {
        s32 t = PPC_DIVW((s32)((u32)p->u7A << 16), (s32)p->u5C);

        amb.r = amb.g = amb.b = ps_lerp8(t, p->u84[2], p->u80[2]);
        amb.a = ps_lerp8(t, p->u84[3], p->u80[3]);
    } else {
        amb.r = amb.g = amb.b = p->u80[2];
        amb.a = p->u80[3];
    }
    if (p->kind & 0x80) {
        mat.r = mat.g = mat.b = 0xFF;
        mat.a = 0;   /* el asm no escribe el alfa (sp+0x1B: lo que haya en la pila); aquí, 0 */
    } else {
        ps_color_lerp(&mat, p->u0E, p->u6C, p->u70, p->prim_col);
        amb.r = (u8)(((s32)amb.r * (s32)mat.r) >> 8);
        amb.g = (u8)(((s32)amb.g * (s32)mat.g) >> 8);
        amb.b = (u8)(((s32)amb.b * (s32)mat.b) >> 8);
    }
    if (mat.r != lbl_80277860.r || mat.g != lbl_80277860.g || mat.b != lbl_80277860.b) {
        lbl_80277860 = mat;
        GXSetChanMatColor(0, mat);
    }
    lobj = (u8*)HSD_LObjGetActiveByID(0x100);
    if (lobj != NULL) {
        HSD_MulColor(&amb, (GXColor*)(lobj + 0x10), &amb);
    } else {
        amb.r = amb.g = amb.b = 0;
    }
    if (amb.r != lbl_8027785C.r || amb.g != lbl_8027785C.g || amb.b != lbl_8027785C.b) {
        lbl_8027785C = amb;
        GXSetChanAmbColor(0, amb);
    }
}

/* RKO (08/10/26 14:31) — T5.54: más ayudantes de las subrutinas de polígono (desde el asm) */
extern const gf32 lbl_8027BE90;  /* -1.0 */
extern const gf64 lbl_8027BE98;  /* FLT_MIN (1.1754944e-38) */
extern const gf32 lbl_8027BEA0;  /* π/2 */
extern const gf32 lbl_8027BEA4;  /* -π/2 */
extern const gf64 lbl_8027BEA8;  /* 0.01 */
extern const gf64 lbl_8027BEB0;  /* 0.5 */
extern const gf64 lbl_8027BEB8;  /* 3.0 */
extern const gf32 lbl_8027BEC0;  /* 0.5 */

void PSMTXRotAxisRad(f32* m, const void* axis, f32 rad);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void HSD_MtxSRT(f32* m, void* s, void* r, void* t, void* parent_scale);
void psDispSubMakePolygon(HSD_Particle* p, u32 shape, f32 px, f32 py, f32 pz, f32 ax, f32 ay, f32 az, f32 ux, f32 uy,
                          f32 uz, f32 vx, f32 vy, f32 vz);

#define PS_B(a) (DP(u8, (a))[0])    /* byte de consola en la dirección a */

/* sqrtf en línea de MSL: frsqrte + 3 pasos de Newton en doble (e = (0.5·e)·-(x·e² - 3), fnmsub con un redondeo; el NaN
 * no cambia de signo) y frsp(x·e). Con x ≤ 0 o NaN, x tal cual. */
static f32 ps_sqrtf(f32 x) {
    f64 e, t, h;
    int i;

    if (!(x > lbl_8027BE70.v)) {
        return x;
    }
    e = PPC_FRSQRTE(x);
    for (i = 0; i < 3; i++) {
        t = e * e;
        h = lbl_8027BEB0.v * e;
        t = PPC_FMSUB(x, t, lbl_8027BEB8.v);
        if (!isnan(t)) {
            t = -t;
        }
        e = h * t;
    }
    return PPC_FRSP((f64)x * e);
}

/* alfa de un vértice: color.a × el factor de +0x88 (fmuls + fctiwz, se queda el byte) */
static u8 ps_alpha88(HSD_Particle* p, u8 a) {
    return (u8)PPC_FCTIWZ(PPC_FMULS((f32)a, p->u88));
}

/* color de las estelas (kind & 0x80000080): blanco con 0x80 (o 0x80000080); el primario interpolado con 0 o
 * 0x80000000. Otro valor no puede darse (en el asm el color quedaría sin escribir). */
static void ps_trail_color(HSD_Particle* p, GXColor* c) {
    s32 k = (s32)(p->kind & 0x80000080u);

    if (k == 0) {
        ps_color_lerp(c, p->u0E, p->u6C, p->u70, p->prim_col);
    } else if (k > 0 ? k == 0x80 : k == (s32)0x80000080) {
        c->r = c->g = c->b = c->a = 0xFF;
    } else if (k < 0 && k < (s32)0x80000001) {
        ps_color_lerp(c, p->u0E, p->u6C, p->u70, p->prim_col);
    }
}

/* RKO (23/10/26 19:30) — T7.7: los dos compuestos pasan por ps_fifo_f32/ps_fifo_u8 (así ppcdiff --fifo
 * los ve), en el orden del asm de psDispSubMakePolygon y psDispSubAPPSRTPoint: stfs x, y, z y stb r, g, b (+0/+1/+2
 * del GXColor); el alfa lo escribe el llamador después */
static void ps_fifo_pos(f32 x, f32 y, f32 z) {
    ps_fifo_f32(x);
    ps_fifo_f32(y);
    ps_fifo_f32(z);
}

static void ps_fifo_rgb(const GXColor* c) {
    ps_fifo_u8(c->r);
    ps_fifo_u8(c->g);
    ps_fifo_u8(c->b);
}

/* RKO (08/10/26 14:31) — T5.54: psDispSubMakePolygon(p, shape, posición, a, u, v), desde el asm. u y v son las medias
 * diagonales del cuadro en el mundo; a, el desplazamiento de la estela (en psDispSub, la velocidad).
 *   - Matriz 0 (caché lbl_8027784C).
 *   - Estela (kind & 0x00100000): origen q = la posición polar respecto al generador (kind & 4; con AppSRT, además por
 *     HSD_MtxSRT de su escala/giro/traslación y PSMTXMultVec) o posición - a; color de ps_trail_color; sin forma, un
 *     cuadro de q a la posición (formato 2 con textura o 3) con el alfa de los vértices de q × +0x88; con forma, v se
 *     alarga en |posición - q| / |v| (mínimo 1; nada si |v| < FLT_MIN) y el alfa baja con t (255 - t·255·(1 - +0x88),
 *     de 0 a 255).
 *   - Sin estela: sin forma, un cuadro (formato 0 con textura o 1); con forma, sus primitivas.
 *   - Forma: u32 n y n primitivas {u8 tipo, u8 vértices, 2 B} seguidas de (s, t) f32 por vértice; vértice =
 *     posición + u·2(s - 0.5) + v·2(t - 0.5); 0x00040000 / 0x00080000 invierten s / t en la textura.
 *   - Coordenadas de textura del cuadro: índices ((kind >> 16) & 0xC) + 0-3.
 * Todo lo que no son llamadas va a la FIFO. */
void psDispSubMakePolygon(HSD_Particle* p, u32 shape, f32 px, f32 py, f32 pz, f32 ax, f32 ay, f32 az, f32 ux, f32 uy,
                          f32 uz, f32 vx, f32 vy, f32 vz) {
    /* RKO (24/10/26 18:28) — T7.9 (R): las sumas, restas y la división en float de aquí (los vértices que van a la FIFO, el origen
     * q = posición - a, |posición - q| y su cociente) con PPC_FADDS/PPC_FSUBS/PPC_FDIVS en el orden de operandos del asm
     * (fadds f2, f23, f26 = px + ux…): con + plano, GCC conmuta el addss y con dos NaN salía el de ux, no el de px (frA),
     * y un inf - inf daba el NaN de x86. Lo vio ppcdiff --fifo --strict-nan en psDispParticles (T7.9, caso 871). Mismo
     * resultado con números normales. */
    u32 k, n, ptr;

    if (lbl_8027784C.v != 0) {
        lbl_8027784C.v = 0;
        GXSetCurrentMtx(0);
    }
    k = p->kind;
    if (k & 0x00100000u) {
        f32 qx, qy, qz;
        GXColor c = {0, 0, 0, 0};

        if (k & 4) {
            if (p->appsrt != 0) {
                gf32 m[12] __attribute__((aligned(8)));   /* sp+0x20 */
                gf32 q[3];                                /* sp+0x14 */

                if (p->gen == 0) {
                    qx = p->pos[0];
                    qy = p->pos[1];
                    qz = p->pos[2];
                } else {
                    ps_polar_pos(p, p->gen, &qx, &qy, &qz);
                }
                HSD_MtxSRT((f32*)m, DP(void, p->appsrt + 0x24), DP(void, p->appsrt + 0x14), DP(void, p->appsrt + 8), NULL);
                q[0].v = qx;
                q[1].v = qy;
                q[2].v = qz;
                PSMTXMultVec((f32*)m, q, q);
                qx = q[0].v;
                qy = q[1].v;
                qz = q[2].v;
            } else if (p->gen == 0) {
                qx = p->pos[0];
                qy = p->pos[1];
                qz = p->pos[2];
            } else {
                ps_polar_pos(p, p->gen, &qx, &qy, &qz);
            }
        } else {
            qx = PPC_FSUBS(px, ax);
            qy = PPC_FSUBS(py, ay);
            qz = PPC_FSUBS(pz, az);
        }
        ps_trail_color(p, &c);
        if (shape == 0) {
            u32 t;

            if (p->kind & 0x400) {
                GXClearVtxDesc();
                GXSetVtxDesc(9, 1);
                GXSetVtxDesc(0xB, 1);
                GXSetVtxDesc(0xD, 2);
                GXBegin(0x80, 2, 4);
            } else {
                GXClearVtxDesc();
                GXSetVtxDesc(9, 1);
                GXSetVtxDesc(0xB, 1);
                GXBegin(0x80, 3, 4);
            }
            ps_fifo_pos(PPC_FSUBS(qx, ux), PPC_FSUBS(qy, uy), PPC_FSUBS(qz, uz));
            ps_fifo_rgb(&c);
            ps_fifo_u8(ps_alpha88(p, c.a));
            t = (p->kind >> 16) & 0xC;
            if (p->kind & 0x400) {
                ps_fifo_u8((u8)t);
            }
            ps_fifo_pos(PPC_FSUBS(px, vx), PPC_FSUBS(py, vy), PPC_FSUBS(pz, vz));
            ps_fifo_rgb(&c);
            ps_fifo_u8(c.a);
            if (p->kind & 0x400) {
                ps_fifo_u8((u8)(((p->kind >> 16) & 0xC) + 1));
            }
            ps_fifo_pos(PPC_FADDS(px, ux), PPC_FADDS(py, uy), PPC_FADDS(pz, uz));
            ps_fifo_rgb(&c);
            ps_fifo_u8(c.a);
            if (p->kind & 0x400) {
                ps_fifo_u8((u8)(((p->kind >> 16) & 0xC) + 2));
            }
            ps_fifo_pos(PPC_FADDS(qx, vx), PPC_FADDS(qy, vy), PPC_FADDS(qz, vz));
            ps_fifo_rgb(&c);
            ps_fifo_u8(ps_alpha88(p, c.a));
            if (p->kind & 0x400) {
                ps_fifo_u8((u8)(((p->kind >> 16) & 0xC) + 3));
            }
        } else {
            f32 len = PPC_FMADDS(vz, vz, PPC_FMADDS(vx, vx, PPC_FMULS(vy, vy)));
            f32 fade = PPC_FMULS(lbl_8027BE80.v, lbl_8027BE7C.v - p->u88);
            f32 dx, dy, dz, d, r;

            len = ps_sqrtf(len);
            if (fabs((f64)len) < lbl_8027BE98.v) {
                return;
            }
            dx = PPC_FSUBS(px, qx);
            dy = PPC_FSUBS(py, qy);
            dz = PPC_FSUBS(pz, qz);
            d = PPC_FADDS(PPC_FMULS(dz, dz), PPC_FADDS(PPC_FMULS(dx, dx), PPC_FMULS(dy, dy)));
            d = ps_sqrtf(d);
            r = PPC_FDIVS(d, len);
            if (r < lbl_8027BE7C.v) {
                r = lbl_8027BE7C.v;
            }
            vx = PPC_FMULS(vx, r);
            vy = PPC_FMULS(vy, r);
            vz = PPC_FMULS(vz, r);
            n = PS_W(shape);
            ptr = shape + 4;
            for (; n != 0; n--) {
                u8 prim = PS_B(ptr), nv = PS_B(ptr + 1);
                s32 i;

                ptr += 4;
                if (p->kind & 0x400) {
                    GXClearVtxDesc();
                    GXSetVtxDesc(9, 1);
                    GXSetVtxDesc(0xB, 1);
                    GXSetVtxDesc(0xD, 1);
                    GXBegin(prim, 5, nv);
                } else {
                    GXClearVtxDesc();
                    GXSetVtxDesc(9, 1);
                    GXSetVtxDesc(0xB, 1);
                    GXBegin(prim, 3, nv);
                }
                for (i = nv; i > 0; i--) {
                    f32 s = PS_F(ptr), t, a, b;
                    u32 kk = p->kind;
                    s32 al;

                    a = PPC_FMULS(lbl_8027BE78.v, s - lbl_8027BEC0.v);
                    if (kk & 0x00040000u) {
                        s = lbl_8027BE7C.v - s;
                    }
                    t = PS_F(ptr + 4);
                    ptr += 8;
                    al = PPC_FCTIWZ(PPC_FNMSUBS(t, fade, lbl_8027BE80.v));
                    if (al < 0) {
                        al = 0;
                    }
                    if (al > 0xFF) {
                        al = 0xFF;
                    }
                    b = PPC_FMULS(lbl_8027BE78.v, t - lbl_8027BEC0.v);
                    if (kk & 0x00080000u) {
                        t = lbl_8027BE7C.v - t;
                    }
                    ps_fifo_pos(PPC_FMADDS(vx, b, PPC_FMADDS(ux, a, px)), PPC_FMADDS(vy, b, PPC_FMADDS(uy, a, py)),
                                PPC_FMADDS(vz, b, PPC_FMADDS(uz, a, pz)));
                    ps_fifo_rgb(&c);
                    ps_fifo_u8((u8)al);
                    if (p->kind & 0x400) {
                        ps_fifo_f32(s);
                        ps_fifo_f32(t);
                    }
                }
            }
        }
    } else if (shape == 0) {
        if (k & 0x400) {
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xD, 2);
            GXBegin(0x80, 0, 4);
        } else {
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXBegin(0x80, 1, 4);
        }
        ps_fifo_pos(PPC_FSUBS(px, ux), PPC_FSUBS(py, uy), PPC_FSUBS(pz, uz));
        if (p->kind & 0x400) {
            ps_fifo_u8((u8)((p->kind >> 16) & 0xC));
        }
        ps_fifo_pos(PPC_FSUBS(px, vx), PPC_FSUBS(py, vy), PPC_FSUBS(pz, vz));
        if (p->kind & 0x400) {
            ps_fifo_u8((u8)(((p->kind >> 16) & 0xC) + 1));
        }
        ps_fifo_pos(PPC_FADDS(px, ux), PPC_FADDS(py, uy), PPC_FADDS(pz, uz));
        if (p->kind & 0x400) {
            ps_fifo_u8((u8)(((p->kind >> 16) & 0xC) + 2));
        }
        ps_fifo_pos(PPC_FADDS(px, vx), PPC_FADDS(py, vy), PPC_FADDS(pz, vz));
        if (p->kind & 0x400) {
            ps_fifo_u8((u8)(((p->kind >> 16) & 0xC) + 3));
        }
    } else {
        n = PS_W(shape);
        ptr = shape + 4;
        for (; n != 0; n--) {
            u8 prim = PS_B(ptr), nv = PS_B(ptr + 1);
            s32 i;

            ptr += 4;
            if (p->kind & 0x400) {
                GXClearVtxDesc();
                GXSetVtxDesc(9, 1);
                GXSetVtxDesc(0xD, 1);
                GXBegin(prim, 4, nv);
            } else {
                GXClearVtxDesc();
                GXSetVtxDesc(9, 1);
                GXBegin(prim, 1, nv);
            }
            for (i = nv; i > 0; i--) {
                f32 s = PS_F(ptr), t, a, b;
                u32 kk = p->kind;

                a = PPC_FMULS(lbl_8027BE78.v, s - lbl_8027BEC0.v);
                if (kk & 0x00040000u) {
                    s = lbl_8027BE7C.v - s;
                }
                t = PS_F(ptr + 4);
                ptr += 8;
                b = PPC_FMULS(lbl_8027BE78.v, t - lbl_8027BEC0.v);
                if (kk & 0x00080000u) {
                    t = lbl_8027BE7C.v - t;
                }
                ps_fifo_pos(PPC_FMADDS(vx, b, PPC_FMADDS(ux, a, px)), PPC_FMADDS(vy, b, PPC_FMADDS(uy, a, py)),
                            PPC_FMADDS(vz, b, PPC_FMADDS(uz, a, pz)));
                if (p->kind & 0x400) {
                    ps_fifo_f32(s);
                    ps_fifo_f32(t);
                }
            }
        }
    }
}

/* RKO (08/10/26 14:43) — T5.54: AppSRT de una partícula (psappsrt.c), por desplazamiento: +0x08 traslación, +0x14 giro,
 * +0x24 escala, +0x30 estado (2 = la matriz ya no se recalcula; 1 pasa a 2 tras calcularla), +0x31 frame de la última
 * actualización (lbl_80276BD0), +0x34 matriz SRT, +0x72 ≠ 0: además la rotación de cámara lbl_8024AD3C */
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);

/* matriz SRT del frame (una vez por frame y AppSRT) y copia sin traslación en m */
static void ps_appsrt_frame(HSD_Particle* p, gf32* m) {
    u32 a = p->appsrt;

    if (PS_B(a + 0x31) != lbl_80276BD0.v) {
        if (PS_B(a + 0x30) != 2) {
            HSD_MtxSRT(DP(f32, a + 0x34), DP(void, a + 0x24), DP(void, a + 0x14), DP(void, a + 8), NULL);
        }
        a = p->appsrt;
        if (PS_B(a + 0x30) == 1) {
            PS_B(a + 0x30) = 2;
        }
    }
    PS_B(p->appsrt + 0x31) = lbl_80276BD0.v;
    PSMTXCopy(DP(f32, p->appsrt + 0x34), (f32*)m);
    a = p->appsrt;
    m[3].v = m[3].v - PS_F(a + 8);
    m[7].v = m[7].v - PS_F(a + 0xC);
    m[11].v = m[11].v - PS_F(a + 0x10);
}

/* posición al mundo: con +0x72, m (sin traslación) · rotación de cámara + traslación; si no, la matriz SRT entera */
static void ps_appsrt_pos(HSD_Particle* p, gf32* m, gf32* v) {
    if (PS_B(p->appsrt + 0x72) != 0) {
        u32 a;

        PSMTXMultVec((f32*)m, v, v);
        PSMTXMultVec((f32*)lbl_8024AD3C, v, v);
        a = p->appsrt;
        v[0].v = v[0].v + PS_F(a + 8);
        v[1].v = v[1].v + PS_F(a + 0xC);
        v[2].v = v[2].v + PS_F(a + 0x10);
    } else {
        PSMTXMultVec(DP(f32, p->appsrt + 0x34), v, v);
    }
}

/* posición anterior de una partícula polar o la propia (kind & 4), pasada al mundo con ps_appsrt_pos */
static void ps_appsrt_prev(HSD_Particle* p, gf32* m, f32* qx, f32* qy, f32* qz) {
    gf32 v[3];

    if (p->gen == 0) {
        *qx = p->pos[0];
        *qy = p->pos[1];
        *qz = p->pos[2];
    } else {
        ps_polar_pos(p, p->gen, qx, qy, qz);
    }
    v[0].v = *qx;
    v[1].v = *qy;
    v[2].v = *qz;
    ps_appsrt_pos(p, m, v);
    *qx = v[0].v;
    *qy = v[1].v;
    *qz = v[2].v;
}

/* giro de las medias diagonales u y v del cuadro sobre u × v (PSMTXRotAxisRad), con los fmadds del asm */
static void ps_rotate_uv(f32 ang, f32* u, f32* v) {
    gf32 axis[3];
    gf32 m[12] __attribute__((aligned(8)));
    f32 m0, m1, m2, m4, m5, m6, m8, m9, m10, nu[3], nv[3];

    axis[0].v = PPC_FMSUBS(u[1], v[2], PPC_FMULS(u[2], v[1]));
    axis[1].v = PPC_FMSUBS(u[2], v[0], PPC_FMULS(u[0], v[2]));
    axis[2].v = PPC_FMSUBS(u[0], v[1], PPC_FMULS(u[1], v[0]));
    PSMTXRotAxisRad((f32*)m, axis, ang);
    m0 = m[0].v; m1 = m[1].v; m2 = m[2].v;
    m4 = m[4].v; m5 = m[5].v; m6 = m[6].v;
    m8 = m[8].v; m9 = m[9].v; m10 = m[10].v;
    nu[0] = PPC_FMADDS(m2, u[2], PPC_FMADDS(m0, u[0], PPC_FMULS(m1, u[1])));
    nu[1] = PPC_FMADDS(m6, u[2], PPC_FMADDS(m4, u[0], PPC_FMULS(m5, u[1])));
    nu[2] = PPC_FMADDS(m10, u[2], PPC_FMADDS(m8, u[0], PPC_FMULS(m9, u[1])));
    nv[0] = PPC_FMADDS(m2, v[2], PPC_FMADDS(m0, v[0], PPC_FMULS(m1, v[1])));
    nv[1] = PPC_FMADDS(m6, v[2], PPC_FMADDS(m4, v[0], PPC_FMULS(m5, v[1])));
    nv[2] = PPC_FMADDS(m10, v[2], PPC_FMADDS(m8, v[0], PPC_FMULS(m9, v[1])));
    u[0] = nu[0]; u[1] = nu[1]; u[2] = nu[2];
    v[0] = nv[0]; v[1] = nv[1]; v[2] = nv[2];
}

/* giro en pantalla: atan2(dx, dy) redondeado (±π/2 con |dy| < FLT_MIN según el signo de dx; NaN → atan2) */
static f32 ps_screen_angle(f32 sx, f32 sy) {
    if (fabs((f64)sy) < lbl_8027BE98.v) {   /* fcmpo + bge: con NaN, atan2 */
        return sx >= lbl_8027BE70.v ? lbl_8027BEA0.v : lbl_8027BEA4.v;
    }
    return PPC_FRSP(msl_atan2(sx, sy));
}

/* RKO (08/10/26 19:25) — T5.55: psDispSub(p, shape), polígono de una partícula sin AppSRT, desde el asm (C de T5.54,
 * repasado contra el asm: era correcto; su DISTINTO venía de PSMTXRotAxisRad en stub, que no escribe la matriz y deja
 * leer la pila sin iniciar en los dos lados: se valida siguiéndolo, y con la FIFO comparada). Medias
 * diagonales u/v del cuadro: con forma, la columna 0 de la inversa de la vista y la 1 con el signo cambiado; sin ella,
 * los ejes de cámara
 * diagonales de lbl_8027786C-80; las dos por size. Con 0x00100000 (estela) o 0x00200000 (orientada), el giro sale de
 * la dirección en pantalla del movimiento: en perspectiva, la diferencia entre la posición y la anterior (polar, o
 * posición - vel) proyectadas con clip y divididas por -z (si una z es 0, el giro es el de +0x50); en ortográfica, clip
 * · (posición - anterior) o clip · vel. atan2(dx, dy) (±π/2 con |dy| < FLT_MIN), más +0x50 con 0x00200000. Sin esos
 * bits, el giro es +0x50. Con |giro| > 0.01, u y v giran sobre u × v (PSMTXRotAxisRad). Después,
 * psDispSubMakePolygon(p, shape, pos, vel, u, v). */
void psDispSub(HSD_Particle* p, u32 shape) {
    PsDispMtx* M = &lbl_8024AC90;
    f32 x = p->pos[0], y = p->pos[1], z = p->pos[2];
    f32 ux, uy, uz, vx, vy, vz, s, ang;
    u32 k;

    if (shape != 0) {
        f32 i0 = M->inv[0], i1 = M->inv[1], i5 = M->inv[5], i9 = M->inv[9];

        s = p->size;
        ux = PPC_FMULS(i0, s);
        vx = PPC_FMULS(-i1, s);
        uy = PPC_FMULS(M->inv[4], s);
        vy = PPC_FMULS(-i5, s);
        uz = PPC_FMULS(M->inv[8], s);
        vz = PPC_FMULS(-i9, s);
    } else {
        s = p->size;
        ux = PPC_FMULS(lbl_80277880.v, s);
        vx = PPC_FMULS(lbl_8027787C.v, s);
        uy = PPC_FMULS(lbl_80277878.v, s);
        vy = PPC_FMULS(lbl_80277874.v, s);
        uz = PPC_FMULS(lbl_80277870.v, s);
        vz = PPC_FMULS(lbl_8027786C.v, s);
    }
    k = p->kind;
    if (!(k & 0x00100000u) && !(k & 0x00200000u)) {
        ang = p->rotate;
    } else {
        f32 sx, sy, qx, qy, qz;

        if (lbl_8027BE70.v == M->proj[0]) {
            f32 d1, d0, cx, cy, ox, oy;

            if (k & 4) {
                if (p->gen == 0) {
                    qx = x;
                    qy = y;
                    qz = z;
                } else {
                    ps_polar_pos(p, p->gen, &qx, &qy, &qz);
                }
            } else {
                qx = x - p->vel[0];
                qy = y - p->vel[1];
                qz = z - p->vel[2];
            }
            d1 = M->view[11] + PPC_FMADDS(M->view[10], p->pos[2], PPC_FMADDS(M->view[8], p->pos[0],
                                                                              PPC_FMULS(M->view[9], p->pos[1])));
            if (lbl_8027BE70.v == d1) {
                goto no_dir;
            }
            d1 = lbl_8027BE90.v / d1;
            d0 = M->view[11] + PPC_FMADDS(M->view[10], qz, PPC_FMADDS(M->view[8], qx, PPC_FMULS(M->view[9], qy)));
            if (lbl_8027BE70.v == d0) {
                goto no_dir;
            }
            d0 = lbl_8027BE90.v / d0;
            ox = M->clip[3] + PPC_FMADDS(M->clip[2], qz, PPC_FMADDS(M->clip[0], qx, PPC_FMULS(M->clip[1], qy)));
            oy = M->clip[7] + PPC_FMADDS(M->clip[6], qz, PPC_FMADDS(M->clip[4], qx, PPC_FMULS(M->clip[5], qy)));
            cx = M->clip[3] + PPC_FMADDS(M->clip[2], p->pos[2], PPC_FMADDS(M->clip[0], p->pos[0], PPC_FMULS(M->clip[1], p->pos[1])));
            cy = M->clip[7] + PPC_FMADDS(M->clip[6], p->pos[2], PPC_FMADDS(M->clip[4], p->pos[0], PPC_FMULS(M->clip[5], p->pos[1])));
            sx = PPC_FMSUBS(d1, cx, PPC_FMULS(d0, ox));
            sy = PPC_FMSUBS(d1, cy, PPC_FMULS(d0, oy));
        } else if (k & 4) {
            f32 dx, dy, dz;

            if (p->gen == 0) {
                qx = x;
                qy = y;
                qz = z;
            } else {
                ps_polar_pos(p, p->gen, &qx, &qy, &qz);
            }
            dy = p->pos[1] - qy;
            dx = p->pos[0] - qx;
            dz = p->pos[2] - qz;
            sx = PPC_FMADDS(M->clip[2], dz, PPC_FMADDS(M->clip[0], dx, PPC_FMULS(M->clip[1], dy)));
            sy = PPC_FMADDS(M->clip[6], dz, PPC_FMADDS(M->clip[4], dx, PPC_FMULS(M->clip[5], dy)));
        } else {
            sx = PPC_FMADDS(M->clip[2], p->vel[2], PPC_FMADDS(M->clip[0], p->vel[0], PPC_FMULS(M->clip[1], p->vel[1])));
            sy = PPC_FMADDS(M->clip[6], p->vel[2], PPC_FMADDS(M->clip[4], p->vel[0], PPC_FMULS(M->clip[5], p->vel[1])));
        }
        ang = ps_screen_angle(sx, sy);
        if (p->kind & 0x00200000u) {
            ang = ang + p->rotate;
        }
        goto rotate;
no_dir:
        ang = p->rotate;
    }
rotate:
    if ((f64)fabsf(ang) > lbl_8027BEA8.v) {
        f32 u[3] = {ux, uy, uz}, w[3] = {vx, vy, vz};

        ps_rotate_uv(ang, u, w);
        ux = u[0]; uy = u[1]; uz = u[2];
        vx = w[0]; vy = w[1]; vz = w[2];
    }
    psDispSubMakePolygon(p, shape, x, y, z, p->vel[0], p->vel[1], p->vel[2], ux, uy, uz, vx, vy, vz);
}

/* RKO (08/10/26 19:25) — T5.55: psDispSubAppSRT(p, shape), polígono de una partícula con AppSRT, desde el asm (C de
 * T5.54, repasado contra el asm: correcto; su DISTINTO era el mismo de psDispSub, PSMTXRotAxisRad/PSMTXScale/
 * PSMTXConcat en stub sin escribir sus matrices: se valida siguiéndolos). Como
 * psDispSub, pero con la posición y la velocidad pasadas al mundo por el AppSRT (ps_appsrt_frame/ps_appsrt_pos; la
 * velocidad, sin traslación y con la rotación de cámara solo si +0x72 y no es polar). Medias diagonales: con forma,
 * columna 0 y columna 1 cambiada de signo de inversa · escala(+0x24, +0x28, 1); sin ella, inversa · (traslación de la
 * vista + (sx, ±sy, 0)).
 * La posición anterior de las polares también pasa por el AppSRT. */
void psDispSubAppSRT(HSD_Particle* p, u32 shape) {
    PsDispMtx* M = &lbl_8024AC90;
    gf32 m[12] __attribute__((aligned(8)));   /* sp+0xA8 */
    gf32 v[3];                                /* sp+0x3C */
    f32 avx, avy, avz, wx, wy, wz, u[3], w[3], ang, sz;
    u32 k;

    ps_appsrt_frame(p, m);
    v[0].v = p->vel[0];
    v[1].v = p->vel[1];
    v[2].v = p->vel[2];
    PSMTXMultVec((f32*)m, v, v);
    if (PS_B(p->appsrt + 0x72) != 0 && !(p->kind & 4)) {
        PSMTXMultVec((f32*)lbl_8024AD3C, v, v);
    }
    avx = v[0].v;
    avy = v[1].v;
    avz = v[2].v;
    v[0].v = p->pos[0];
    v[1].v = p->pos[1];
    v[2].v = p->pos[2];
    ps_appsrt_pos(p, m, v);
    wx = v[0].v;
    wy = v[1].v;
    wz = v[2].v;
    if (shape != 0) {
        gf32 s2[12] __attribute__((aligned(8)));   /* sp+0x78 */
        u32 a = p->appsrt;
        f32 n1, n5, n9;

        PSMTXScale((f32*)s2, PS_F(a + 0x24), PS_F(a + 0x28), lbl_8027BE7C.v);
        PSMTXConcat((f32*)M->inv, (f32*)s2, (f32*)s2);
        n1 = -s2[1].v;
        n5 = -s2[5].v;
        n9 = -s2[9].v;
        sz = p->size;
        u[0] = PPC_FMULS(s2[0].v, sz);
        w[0] = PPC_FMULS(n1, sz);
        u[1] = PPC_FMULS(s2[4].v, sz);
        w[1] = PPC_FMULS(n5, sz);
        u[2] = PPC_FMULS(s2[8].v, sz);
        w[2] = PPC_FMULS(n9, sz);
    } else {
        gf32 A[3], B[3];   /* sp+0x30, sp+0x24 */
        u32 a = p->appsrt;
        f32 t3 = M->view[3], t7 = M->view[7], t11 = M->view[11], ax = PS_F(a + 0x24) + t3, sy = PS_F(a + 0x28);

        A[0].v = ax;
        A[1].v = sy + t7;
        A[2].v = t11;
        B[0].v = ax;
        B[1].v = -sy + t7;
        B[2].v = t11;
        PSMTXMultVec((f32*)M->inv, A, A);
        sz = p->size;
        u[0] = PPC_FMULS(A[0].v, sz);
        u[1] = PPC_FMULS(A[1].v, sz);
        u[2] = PPC_FMULS(A[2].v, sz);
        PSMTXMultVec((f32*)M->inv, B, B);
        sz = p->size;
        w[0] = PPC_FMULS(B[0].v, sz);
        w[1] = PPC_FMULS(B[1].v, sz);
        w[2] = PPC_FMULS(B[2].v, sz);
    }
    k = p->kind;
    if (!(k & 0x00100000u) && !(k & 0x00200000u)) {
        ang = p->rotate;
    } else {
        f32 sx, sy, qx, qy, qz;

        if (lbl_8027BE70.v == M->proj[0]) {
            f32 d1, d0, cx, cy, ox, oy;

            if (k & 4) {
                ps_appsrt_prev(p, m, &qx, &qy, &qz);
            } else {
                qx = wx - avx;
                qy = wy - avy;
                qz = wz - avz;
            }
            d1 = M->view[11] + PPC_FMADDS(M->view[10], wz, PPC_FMADDS(M->view[8], wx, PPC_FMULS(M->view[9], wy)));
            if (lbl_8027BE70.v == d1) {
                goto no_dir;
            }
            d1 = lbl_8027BE90.v / d1;
            d0 = M->view[11] + PPC_FMADDS(M->view[10], qz, PPC_FMADDS(M->view[8], qx, PPC_FMULS(M->view[9], qy)));
            if (lbl_8027BE70.v == d0) {
                goto no_dir;
            }
            d0 = lbl_8027BE90.v / d0;
            ox = M->clip[3] + PPC_FMADDS(M->clip[2], qz, PPC_FMADDS(M->clip[0], qx, PPC_FMULS(M->clip[1], qy)));
            oy = M->clip[7] + PPC_FMADDS(M->clip[6], qz, PPC_FMADDS(M->clip[4], qx, PPC_FMULS(M->clip[5], qy)));
            cx = M->clip[3] + PPC_FMADDS(M->clip[2], wz, PPC_FMADDS(M->clip[0], wx, PPC_FMULS(M->clip[1], wy)));
            cy = M->clip[7] + PPC_FMADDS(M->clip[6], wz, PPC_FMADDS(M->clip[4], wx, PPC_FMULS(M->clip[5], wy)));
            sx = PPC_FMSUBS(d1, cx, PPC_FMULS(d0, ox));
            sy = PPC_FMSUBS(d1, cy, PPC_FMULS(d0, oy));
        } else if (k & 4) {
            f32 dx, dy, dz;

            ps_appsrt_prev(p, m, &qx, &qy, &qz);
            dy = wy - qy;
            dx = wx - qx;
            dz = wz - qz;
            sx = PPC_FMADDS(M->clip[2], dz, PPC_FMADDS(M->clip[0], dx, PPC_FMULS(M->clip[1], dy)));
            sy = PPC_FMADDS(M->clip[6], dz, PPC_FMADDS(M->clip[4], dx, PPC_FMULS(M->clip[5], dy)));
        } else {
            sx = PPC_FMADDS(M->clip[2], avz, PPC_FMADDS(M->clip[0], avx, PPC_FMULS(M->clip[1], avy)));
            sy = PPC_FMADDS(M->clip[6], avz, PPC_FMADDS(M->clip[4], avx, PPC_FMULS(M->clip[5], avy)));
        }
        ang = ps_screen_angle(sx, sy);
        if (p->kind & 0x00200000u) {
            ang = ang + p->rotate;
        }
        goto rotate;
no_dir:
        ang = p->rotate;
    }
rotate:
    if ((f64)fabsf(ang) > lbl_8027BEA8.v) {
        ps_rotate_uv(ang, u, w);
    }
    psDispSubMakePolygon(p, shape, wx, wy, wz, avx, avy, avz, u[0], u[1], u[2], w[0], w[1], w[2]);
}

/* RKO (08/10/26 14:43) — T5.54: psDispSubAPPSRTPoint, punto o estela (0x00100000) de una partícula con AppSRT, desde el
 * asm: matriz 0, posición y velocidad al mundo por el AppSRT (la velocidad, con la rotación de cámara si +0x72), y
 * origen de la estela: polar/propia por HSD_MtxSRT del AppSRT (kind & 4) o mundo - velocidad. Tamaño 6·size (255 si
 * size > 42.5): grosor de línea (caché lbl_80277884) o de punto (lbl_80277888). La estela, como psDispSubPointTrail
 * (GX_LINES, formato 2/3, color de ps_trail_color); el punto, GX_POINTS formato 0/1. Lo dibujado va a la FIFO. */
void psDispSubAPPSRTPoint(HSD_Particle* p) {
    gf32 m[12] __attribute__((aligned(8)));   /* sp+0x54 */
    gf32 v[3];                                /* sp+0x18 */
    f32 avx, avy, avz, wx, wy, wz, qx, qy, qz;
    s32 n;

    if (lbl_8027784C.v != 0) {
        lbl_8027784C.v = 0;
        GXSetCurrentMtx(0);
    }
    ps_appsrt_frame(p, m);
    v[0].v = p->vel[0];
    v[1].v = p->vel[1];
    v[2].v = p->vel[2];
    PSMTXMultVec((f32*)m, v, v);
    if (PS_B(p->appsrt + 0x72) != 0) {
        PSMTXMultVec((f32*)lbl_8024AD3C, v, v);
    }
    avx = v[0].v;
    avy = v[1].v;
    avz = v[2].v;
    v[0].v = p->pos[0];
    v[1].v = p->pos[1];
    v[2].v = p->pos[2];
    ps_appsrt_pos(p, m, v);
    wx = v[0].v;
    wy = v[1].v;
    wz = v[2].v;
    if (p->kind & 4) {
        gf32 m2[12] __attribute__((aligned(8)));   /* sp+0x24 */
        gf32 q[3];                                 /* sp+0xC */
        u32 a;

        if (p->gen == 0) {
            qx = p->pos[0];
            qy = p->pos[1];
            qz = p->pos[2];
        } else {
            ps_polar_pos(p, p->gen, &qx, &qy, &qz);
        }
        a = p->appsrt;
        HSD_MtxSRT((f32*)m2, DP(void, a + 0x24), DP(void, a + 0x14), DP(void, a + 8), NULL);
        q[0].v = qx;
        q[1].v = qy;
        q[2].v = qz;
        PSMTXMultVec((f32*)m2, q, q);
        qx = q[0].v;
        qy = q[1].v;
        qz = q[2].v;
    } else {
        qx = wx - avx;
        qy = wy - avy;
        qz = wz - avz;
    }
    n = PPC_FCTIWZ((f64)p->size > lbl_8027BE88.v ? lbl_8027BE80.v : PPC_FMULS(lbl_8027BE84.v, p->size));
    if (p->kind & 0x00100000u) {
        GXColor c = {0, 0, 0, 0};

        if (lbl_80277884.v != (s32)(n & 0xFF)) {
            lbl_80277884.v = n & 0xFF;
            GXSetLineWidth((u8)n, 5);
        }
        ps_trail_color(p, &c);
        if (p->kind & 0x400) {
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxDesc(0xD, 2);
            GXBegin(0xA8, 2, 2);
        } else {
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xB, 1);
            GXBegin(0xA8, 3, 2);
        }
        ps_fifo_pos(qx, qy, qz);
        ps_fifo_rgb(&c);
        ps_fifo_u8(ps_alpha88(p, c.a));
        if (p->kind & 0x400) {
            ps_fifo_u8(0);
        }
        ps_fifo_pos(wx, wy, wz);
        ps_fifo_rgb(&c);
        ps_fifo_u8(c.a);
        if (p->kind & 0x400) {
            ps_fifo_u8(1);
        }
    } else {
        if (lbl_80277888.v != (s32)(n & 0xFF)) {
            lbl_80277888.v = n & 0xFF;
            GXSetPointSize((u8)n, 5);
        }
        if (p->kind & 0x400) {
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(0xD, 2);
            GXBegin(0xB8, 0, 1);
        } else {
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXBegin(0xB8, 1, 1);
        }
        ps_fifo_pos(wx, wy, wz);
        if (p->kind & 0x400) {
            ps_fifo_u8(1);
        }
    }
}

#endif
