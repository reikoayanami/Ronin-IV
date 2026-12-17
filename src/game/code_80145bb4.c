/* RKO (12/10/26 14:28) — T5.61: game/code_80145bb4.c (0x80145BB4-0x80148418, G4NJDA; último tramo del hueco entre code_80114b74.c y code_80148418.c; sin parches de SCON4; decomp propio desde el asm de GNT4): ayudantes de efectos compartidos (fn_80147F94, que llaman también los efectos de 0x8014FDF0 en adelante, y vecinas). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void GXBegin();
void GXClearVtxDesc();
void GXGetProjectionv();
void GXGetViewportv();
void GXInitTexObj();
void GXLoadPosMtxImm();
void GXLoadTexMtxImm();
void GXLoadTexObj();
void GXProject();
void GXSetAlphaCompare();
void GXSetAlphaUpdate();
void GXSetBlendMode();
void GXSetChanAmbColor();
void GXSetChanCtrl();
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
void HSD_CObjGetInvViewingMtxPtr();
void HSD_CObjGetViewingMtx();
void HSD_StateInvalidate();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXMultVecSR();
void PSVECMag();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskReciveMsg();
void fn_80014F24();
void fn_80085B2C();
void fn_80148418();
void fn_80148434();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
void fog_disable();
extern u8 lbl_80222BA8[];
extern u8 lbl_8022342C[];
extern u8 lbl_8027703C[4];
extern u8 lbl_8027736C[4];
extern const gf32 lbl_8027B080;
extern const gf32 lbl_8027B084;
extern const gf32 lbl_8027B088;
extern const gf32 lbl_8027B08C;
extern const gf32 lbl_8027B090;
extern const gf64 lbl_8027B098;
extern const gf32 lbl_8027B0A0;
extern const gf32 lbl_8027B0A4;
extern const gf32 lbl_8027B0A8;
extern const gf32 lbl_8027B0AC;
extern const gf64 lbl_8027B0B0;
extern const gf32 lbl_8027B0B8;
extern const gf32 lbl_8027B0BC;
extern const gf64 lbl_8027B0C0;
void memset();
void fn_80145BB4();
void fn_80145F2C();
void fn_80146154();
void fn_801464B8();
void fn_80146E5C();
void fn_801475D4();
void fn_80147800();
void fn_80147A88();
void fn_80147DC0();
void fn_80147E00();
void fn_80147F94();

asm void fn_80145BB4() {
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
    stmw r27, 0x12c(r1)
    mr r29, r3
    mr r27, r5
    mr r30, r6
    bl HSD_CObjGetCurrent
    addi r4, r1, 0xe8
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0xa8
    bl GXGetProjectionv
    addi r3, r1, 0x68
    bl GXGetViewportv
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0x38
    bl PSMTXCopy
    lha r0, 0x64(r29)
    addi r3, r1, 0xe8
    lwz r8, 0x3c(r29)
    addi r4, r1, 0xa8
    mulli r0, r0, 0xc
    addi r5, r1, 0x68
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    add r9, r8, r0
    lfsx f1, r8, r0
    lfs f2, 0x4(r9)
    addi r8, r1, 0x8
    lfs f3, 0x8(r9)
    lfs f0, 0x0(r9)
    stfs f2, 0x30(r1)
    stfs f0, 0x2c(r1)
    stfs f3, 0x34(r1)
    bl GXProject
    lha r4, 0x66(r29)
    lis r0, 0x4330
    stw r0, 0x118(r1)
    li r3, 0xa0
    addi r0, r4, 0x2
    lfd f1, lbl_8027B098(r2)
    slwi r31, r0, 1
    lfs f2, 0x10(r1)
    xoris r0, r31, 0x8000
    lfs f0, lbl_8027B080(r2)
    stw r0, 0x11c(r1)
    addi r0, r31, 0x2
    lfs f4, 0xc(r1)
    fdivs f22, f2, f0
    lfd f0, 0x118(r1)
    clrlwi r5, r0, 16
    lfs f3, lbl_8027B084(r2)
    li r4, 0x0
    lfs f2, lbl_8027B088(r2)
    fsubs f0, f0, f1
    lfs f24, lbl_8027B08C(r2)
    fdivs f21, f4, f3
    fdivs f23, f2, f0
    bl GXBegin
    lfs f1, 0x2c(r1)
    lis r9, 0xcc01
    lfs f2, 0x30(r1)
    addi r3, r1, 0xe8
    stfs f1, -0x8000(r9)
    addi r4, r1, 0xa8
    lfs f3, 0x34(r1)
    addi r5, r1, 0x68
    stfs f2, -0x8000(r9)
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stfs f3, -0x8000(r9)
    lbz r11, 0x4e(r29)
    lbz r10, 0x4d(r29)
    lbz r0, 0x4c(r29)
    stb r0, -0x8000(r9)
    stb r10, -0x8000(r9)
    stb r11, -0x8000(r9)
    stb r27, -0x8000(r9)
    bl GXProject
    lfs f1, 0x10(r1)
    lis r28, 0xcc01
    lfs f25, lbl_8027B080(r2)
    li r27, 0x0
    lfs f0, 0xc(r1)
    fdivs f2, f1, f25
    lfs f26, lbl_8027B084(r2)
    lfs f27, lbl_8027B090(r2)
    lfs f28, lbl_8027B08C(r2)
    lfs f29, 0x2c(r1)
    lfs f30, 0x30(r1)
    fdivs f1, f0, f26
    stfs f2, 0x20(r1)
    lfs f31, 0x34(r1)
    stfs f1, 0x24(r1)
    fsubs f0, f2, f22
    fsubs f1, f1, f21
    lfs f2, 0x54(r29)
    fmadds f0, f2, f0, f22
    fmadds f1, f2, f1, f21
    stfs f0, -0x8000(r28)
    stfs f1, -0x8000(r28)
    b lbl_80145EB8
lbl_80145DAC:
    fmuls f0, f27, f24
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x74(r29)
    fadds f24, f24, f23
    addi r3, r1, 0x38
    addi r4, r1, 0x20
    fctiwz f0, f0
    addi r5, r1, 0x14
    stfd f0, 0x118(r1)
    lwz r6, 0x11c(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r6, r6, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r7, r6
    lfsx f0, r7, r0
    fmuls f1, f2, f1
    fmuls f0, f2, f0
    stfs f28, 0x28(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x20(r1)
    bl PSMTXMultVecSR
    lfs f0, 0x14(r1)
    addi r3, r1, 0xe8
    lfs f2, 0x18(r1)
    addi r4, r1, 0xa8
    fadds f1, f0, f29
    lfs f0, 0x1c(r1)
    fadds f2, f2, f30
    addi r5, r1, 0x68
    fadds f0, f0, f31
    addi r6, r1, 0x10
    stfs f1, 0x20(r1)
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    stfs f1, -0x8000(r28)
    lfs f0, 0x24(r1)
    stfs f0, -0x8000(r28)
    lfs f0, 0x28(r1)
    stfs f0, -0x8000(r28)
    lbz r10, 0x52(r29)
    lbz r9, 0x51(r29)
    lbz r0, 0x50(r29)
    stb r0, -0x8000(r28)
    stb r9, -0x8000(r28)
    stb r10, -0x8000(r28)
    stb r30, -0x8000(r28)
    lfs f2, 0x24(r1)
    lfs f3, 0x28(r1)
    bl GXProject
    lfs f1, 0x10(r1)
    addi r27, r27, 0x1
    lfs f0, 0xc(r1)
    fdivs f2, f1, f25
    fdivs f1, f0, f26
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    fsubs f0, f2, f22
    fsubs f1, f1, f21
    lfs f2, 0x54(r29)
    fmadds f0, f2, f0, f22
    fmadds f1, f2, f1, f21
    stfs f0, -0x8000(r28)
    stfs f1, -0x8000(r28)
lbl_80145EB8:
    cmpw r27, r31
    ble lbl_80145DAC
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
    lmw r27, 0x12c(r1)
    lwz r0, 0x1f4(r1)
    mtlr r0
    addi r1, r1, 0x1f0
    blr
}

asm void fn_80145F2C() {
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
    stfd f25, 0x80(r1)
    psq_st f25, 0x88(r1), 0, 0
    stmw r26, 0x68(r1)
    mr r27, r3
    mr r28, r5
    mr r29, r6
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0x2c
    bl PSMTXCopy
    lha r4, 0x66(r27)
    lis r0, 0x4330
    lha r5, 0x64(r27)
    li r3, 0xa0
    addi r4, r4, 0x2
    stw r0, 0x60(r1)
    slwi r30, r4, 1
    lfd f1, lbl_8027B098(r2)
    xoris r0, r30, 0x8000
    lfs f2, lbl_8027B088(r2)
    stw r0, 0x64(r1)
    addi r0, r30, 0x2
    mulli r6, r5, 0xc
    lwz r7, 0x3c(r27)
    lfd f0, 0x60(r1)
    clrlwi r5, r0, 16
    lfs f28, lbl_8027B08C(r2)
    li r4, 0x0
    fsubs f0, f0, f1
    add r6, r7, r6
    lfs f3, 0x0(r6)
    lfs f1, 0x4(r6)
    fdivs f27, f2, f0
    lfs f0, 0x8(r6)
    stfs f3, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bl GXBegin
    lfs f0, 0x20(r1)
    lis r26, 0xcc01
    lfs f29, 0x24(r1)
    li r31, 0x0
    stfs f0, -0x8000(r26)
    lfs f30, 0x28(r1)
    stfs f29, -0x8000(r26)
    lfs f31, lbl_8027B090(r2)
    stfs f30, -0x8000(r26)
    lfs f25, lbl_8027B08C(r2)
    lbz r4, 0x4e(r27)
    lbz r3, 0x4d(r27)
    lbz r0, 0x4c(r27)
    lfs f26, 0x20(r1)
    stb r0, -0x8000(r26)
    stb r3, -0x8000(r26)
    stb r4, -0x8000(r26)
    stb r28, -0x8000(r26)
    b lbl_80146100
lbl_8014604C:
    fmuls f0, f31, f28
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x74(r27)
    fadds f28, f28, f27
    addi r3, r1, 0x2c
    addi r4, r1, 0x14
    fctiwz f0, f0
    addi r5, r1, 0x8
    stfd f0, 0x60(r1)
    lwz r6, 0x64(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r6, r6, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r7, r6
    lfsx f0, r7, r0
    fmuls f1, f2, f1
    fmuls f0, f2, f0
    stfs f25, 0x1c(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x14(r1)
    bl PSMTXMultVecSR
    lfs f2, 0x8(r1)
    addi r31, r31, 0x1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fadds f2, f2, f26
    fadds f1, f1, f29
    fadds f0, f0, f30
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f2, -0x8000(r26)
    lfs f0, 0x18(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x1c(r1)
    stfs f0, -0x8000(r26)
    lbz r4, 0x52(r27)
    lbz r3, 0x51(r27)
    lbz r0, 0x50(r27)
    stb r0, -0x8000(r26)
    stb r3, -0x8000(r26)
    stb r4, -0x8000(r26)
    stb r29, -0x8000(r26)
lbl_80146100:
    cmpw r31, r30
    ble lbl_8014604C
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
    psq_l f25, 0x88(r1), 0, 0
    lfd f25, 0x80(r1)
    lmw r26, 0x68(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_80146154() {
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
    stfd f25, 0x80(r1)
    psq_st f25, 0x88(r1), 0, 0
    stmw r26, 0x68(r1)
    mr r27, r3
    mr r31, r4
    lha r4, 0x64(r3)
    mr r28, r5
    lha r3, 0x66(r3)
    mr r29, r6
    extsh. r0, r4
    addi r0, r3, 0x2
    slwi r30, r0, 1
    beq lbl_801461CC
    subi r6, r4, 0x1
    b lbl_801461D4
lbl_801461CC:
    lha r3, 0x60(r27)
    subi r6, r3, 0x1
lbl_801461D4:
    mulli r0, r4, 0xc
    lwz r4, 0x3c(r27)
    addi r3, r1, 0x14
    add r5, r4, r0
    mulli r0, r6, 0xc
    lfs f3, 0x0(r5)
    lfs f2, 0x4(r5)
    lfs f1, 0x8(r5)
    add r4, r4, r0
    stfs f3, 0x20(r1)
    lfs f0, 0x0(r4)
    stfs f2, 0x24(r1)
    fsubs f0, f3, f0
    stfs f1, 0x28(r1)
    stfs f0, 0x14(r1)
    lfs f0, 0x4(r4)
    fsubs f0, f2, f0
    stfs f0, 0x18(r1)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_8027B08C(r2)
    fcmpu cr0, f0, f1
    beq lbl_80146264
    lfs f0, lbl_8027B0A0(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_80146264:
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
    lfs f0, lbl_8027B08C(r2)
    fcmpu cr0, f0, f1
    beq lbl_801462E0
    lfs f0, lbl_8027B0A0(r2)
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
lbl_801462E0:
    xoris r0, r30, 0x8000
    lis r3, 0x4330
    stw r0, 0x64(r1)
    addi r0, r30, 0x2
    lfs f6, 0x8(r1)
    clrlwi r5, r0, 16
    stw r3, 0x60(r1)
    li r3, 0xa0
    lfd f1, lbl_8027B098(r2)
    li r4, 0x0
    lfd f0, 0x60(r1)
    lfs f2, lbl_8027B0A4(r2)
    fsubs f0, f0, f1
    lfs f5, 0xc(r1)
    lfs f4, 0x10(r1)
    lfs f3, 0x14(r1)
    lfs f1, 0x18(r1)
    fdivs f28, f2, f0
    lfs f0, 0x1c(r1)
    stfs f6, 0x2c(r1)
    lfs f27, lbl_8027B0A8(r2)
    stfs f5, 0x3c(r1)
    stfs f4, 0x4c(r1)
    stfs f3, 0x30(r1)
    stfs f1, 0x40(r1)
    stfs f0, 0x50(r1)
    lfs f0, 0x0(r31)
    stfs f0, 0x34(r1)
    lfs f0, 0x4(r31)
    stfs f0, 0x44(r1)
    lfs f0, 0x8(r31)
    stfs f0, 0x54(r1)
    bl GXBegin
    lfs f0, 0x20(r1)
    lis r26, 0xcc01
    lfs f29, 0x24(r1)
    li r31, 0x0
    stfs f0, -0x8000(r26)
    lfs f30, 0x28(r1)
    stfs f29, -0x8000(r26)
    lfs f31, lbl_8027B090(r2)
    stfs f30, -0x8000(r26)
    lfs f25, lbl_8027B08C(r2)
    lbz r4, 0x4e(r27)
    lbz r3, 0x4d(r27)
    lbz r0, 0x4c(r27)
    lfs f26, 0x20(r1)
    stb r0, -0x8000(r26)
    stb r3, -0x8000(r26)
    stb r4, -0x8000(r26)
    stb r28, -0x8000(r26)
    b lbl_80146464
lbl_801463B0:
    fmuls f0, f31, f27
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x74(r27)
    fadds f27, f27, f28
    addi r3, r1, 0x2c
    addi r4, r1, 0x14
    fctiwz f0, f0
    addi r5, r1, 0x8
    stfd f0, 0x60(r1)
    lwz r6, 0x64(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r6, r6, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r7, r6
    lfsx f0, r7, r0
    fmuls f1, f2, f1
    fmuls f0, f2, f0
    stfs f25, 0x1c(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x14(r1)
    bl PSMTXMultVecSR
    lfs f2, 0x8(r1)
    addi r31, r31, 0x1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fadds f2, f2, f26
    fadds f1, f1, f29
    fadds f0, f0, f30
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f2, -0x8000(r26)
    lfs f0, 0x18(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x1c(r1)
    stfs f0, -0x8000(r26)
    lbz r4, 0x52(r27)
    lbz r3, 0x51(r27)
    lbz r0, 0x50(r27)
    stb r0, -0x8000(r26)
    stb r3, -0x8000(r26)
    stb r4, -0x8000(r26)
    stb r29, -0x8000(r26)
lbl_80146464:
    cmpw r31, r30
    ble lbl_801463B0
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
    psq_l f25, 0x88(r1), 0, 0
    lfd f25, 0x80(r1)
    lmw r26, 0x68(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_801464B8() {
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
    stfd f24, 0x190(r1)
    psq_st f24, 0x198(r1), 0, 0
    stfd f23, 0x180(r1)
    psq_st f23, 0x188(r1), 0, 0
    stfd f22, 0x170(r1)
    psq_st f22, 0x178(r1), 0, 0
    stfd f21, 0x160(r1)
    psq_st f21, 0x168(r1), 0, 0
    stmw r21, 0x134(r1)
    mr r21, r3
    mr r22, r4
    bl HSD_CObjGetCurrent
    addi r4, r1, 0xb8
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x78
    bl GXGetProjectionv
    addi r3, r1, 0x38
    bl GXGetViewportv
    lha r5, 0x62(r21)
    lha r4, 0x60(r21)
    cmpw r5, r4
    bne lbl_80146570
    lha r3, 0x64(r21)
    subi r25, r5, 0x1
    addi r3, r3, 0x1
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r28, r0, r3
    b lbl_80146578
lbl_80146570:
    li r28, 0x0
    mr r25, r5
lbl_80146578:
    lha r4, 0x64(r21)
    mulli r0, r28, 0xc
    lwz r6, 0x3c(r21)
    addi r3, r1, 0x20
    mulli r4, r4, 0xc
    add r5, r6, r0
    lfs f1, 0x0(r5)
    add r4, r6, r4
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, 0x74(r21)
    fcmpo cr0, f1, f0
    bge lbl_80146658
    lbz r0, 0x4f(r21)
    lis r4, 0x4330
    lbz r3, 0x53(r21)
    stw r0, 0xec(r1)
    lha r0, 0x64(r21)
    stw r4, 0xe8(r1)
    lfd f2, lbl_8027B0B0(r2)
    slwi r0, r0, 2
    lfd f0, 0xe8(r1)
    stw r3, 0xfc(r1)
    fsubs f1, f0, f2
    lfs f3, 0x7c(r21)
    stw r4, 0xf8(r1)
    lwz r3, 0x40(r21)
    lfd f0, 0xf8(r1)
    fmuls f1, f1, f3
    lwzx r0, r3, r0
    fsubs f0, f0, f2
    fctiwz f1, f1
    cmpwi r0, 0x0
    fmuls f0, f0, f3
    stfd f1, 0xf0(r1)
    fctiwz f0, f0
    lwz r27, 0xf4(r1)
    stfd f0, 0x100(r1)
    lwz r26, 0x104(r1)
    bne lbl_80146DF0
    mr r3, r21
    mr r4, r22
    mr r5, r27
    mr r6, r26
    bl fn_80145BB4
    b lbl_80146DF0
lbl_80146658:
    lha r0, 0x64(r21)
    addi r3, r1, 0xb8
    lwz r8, 0x3c(r21)
    addi r4, r1, 0x78
    mulli r0, r0, 0xc
    addi r5, r1, 0x38
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    add r9, r8, r0
    lfsx f1, r8, r0
    lfs f2, 0x4(r9)
    addi r8, r1, 0x8
    lfs f3, 0x8(r9)
    bl GXProject
    lfs f1, 0x10(r1)
    slwi r3, r25, 1
    lfs f25, lbl_8027B080(r2)
    addi r29, r3, 0x2
    lfs f0, 0xc(r1)
    li r23, 0x0
    lfs f26, lbl_8027B084(r2)
    fdivs f24, f1, f25
    lfd f27, lbl_8027B098(r2)
    lis r30, 0x4330
    lfs f28, lbl_8027B0AC(r2)
    lis r31, 0xcc01
    lfs f29, lbl_8027B08C(r2)
    fdivs f23, f0, f26
    lfs f30, lbl_8027B0A0(r2)
    lfd f31, lbl_8027B0B0(r2)
lbl_801466D0:
    cmpwi r23, 0x0
    bne lbl_801466E0
    lfs f21, 0x74(r21)
    b lbl_801466E8
lbl_801466E0:
    lfs f0, 0x74(r21)
    fneg f21, f0
lbl_801466E8:
    clrlwi r5, r29, 16
    li r3, 0x98
    li r4, 0x0
    bl GXBegin
    li r24, 0x0
    b lbl_80146BB8
lbl_80146700:
    lha r4, 0x60(r21)
    addi r5, r28, 0x1
    lha r3, 0x62(r21)
    xoris r6, r24, 0x8000
    divw r0, r5, r4
    stw r6, 0x104(r1)
    subi r6, r3, 0x1
    lwz r7, 0x3c(r21)
    stw r30, 0x100(r1)
    addi r3, r1, 0x20
    mullw r0, r0, r4
    xoris r4, r6, 0x8000
    lfd f0, 0x100(r1)
    stw r4, 0xfc(r1)
    fsubs f1, f0, f27
    stw r30, 0xf8(r1)
    subf r26, r0, r5
    lfd f0, 0xf8(r1)
    mulli r0, r26, 0xc
    fsubs f0, f0, f27
    mulli r28, r28, 0xc
    add r5, r7, r0
    fdivs f22, f1, f0
    lfs f0, 0x0(r5)
    add r4, r7, r28
    lfs f1, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    fadds f0, f0, f28
    lfs f2, 0x4(r4)
    lfs f1, 0x4(r5)
    fsubs f1, f2, f1
    stfs f1, 0x24(r1)
    lfs f2, 0x8(r4)
    lfs f1, 0x8(r5)
    fsubs f1, f2, f1
    stfs f0, 0x20(r1)
    stfs f1, 0x28(r1)
    bl PSVECMag
    fcmpu cr0, f29, f1
    beq lbl_801467D0
    lfs f0, lbl_8027B0A0(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_801467D0:
    lfs f7, 0x1c(r1)
    addi r3, r1, 0x20
    lfs f6, 0x4(r22)
    lfs f4, 0x0(r22)
    lfs f1, 0x18(r1)
    fmuls f0, f7, f6
    lfs f3, 0x8(r22)
    lfs f5, 0x14(r1)
    fmuls f2, f1, f4
    fmsubs f1, f1, f3, f0
    fmuls f3, f5, f3
    fmsubs f2, f5, f6, f2
    fadds f0, f1, f28
    stfs f1, 0x20(r1)
    fmsubs f1, f7, f4, f3
    stfs f2, 0x28(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x20(r1)
    bl PSVECMag
    fcmpu cr0, f29, f1
    beq lbl_80146850
    lfs f0, lbl_8027B0A0(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
lbl_80146850:
    lfs f4, 0x78(r21)
    lfs f2, 0x2c(r1)
    fsubs f3, f30, f4
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmadds f3, f3, f22, f4
    fmuls f4, f21, f3
    fmuls f3, f2, f4
    fmuls f2, f1, f4
    fmuls f1, f0, f4
    stfs f3, 0x20(r1)
    stfs f2, 0x24(r1)
    stfs f1, 0x28(r1)
    lwz r0, 0x3c(r21)
    add r3, r0, r28
    lfs f0, 0x0(r3)
    fadds f0, f3, f0
    stfs f0, 0x20(r1)
    lfs f0, 0x4(r3)
    fadds f0, f2, f0
    stfs f0, 0x24(r1)
    lfs f0, 0x8(r3)
    fadds f0, f1, f0
    stfs f0, 0x28(r1)
    lwz r3, 0x4(r21)
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_80146914
    lbz r4, 0x4f(r21)
    lis r3, 0x4330
    lbz r0, 0x53(r21)
    stw r4, 0x104(r1)
    lfd f2, lbl_8027B0B0(r2)
    stw r3, 0x100(r1)
    lfs f3, 0x7c(r21)
    lfd f0, 0x100(r1)
    stw r0, 0xf4(r1)
    fsubs f1, f0, f2
    stw r3, 0xf0(r1)
    lfd f0, 0xf0(r1)
    fmuls f1, f1, f3
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f3
    stfd f1, 0xf8(r1)
    fctiwz f0, f0
    lwz r27, 0xfc(r1)
    stfd f0, 0xe8(r1)
    lwz r11, 0xec(r1)
    b lbl_80146A68
lbl_80146914:
    rlwinm. r0, r3, 0, 8, 8
    beq lbl_801469D4
    lha r3, 0x62(r21)
    lis r5, 0x4330
    lbz r6, 0x4f(r21)
    xoris r4, r24, 0x8000
    subi r0, r3, 0x1
    lbz r3, 0x53(r21)
    xoris r0, r0, 0x8000
    stw r4, 0xfc(r1)
    lfd f2, lbl_8027B098(r2)
    stw r5, 0xf8(r1)
    lfd f3, lbl_8027B0B0(r2)
    lfd f0, 0xf8(r1)
    stw r0, 0xf4(r1)
    fsubs f1, f0, f2
    lfs f5, 0x7c(r21)
    stw r5, 0xf0(r1)
    lfd f0, 0xf0(r1)
    stw r6, 0x104(r1)
    fsubs f0, f0, f2
    stw r5, 0x100(r1)
    fdivs f4, f1, f0
    lfd f1, 0x100(r1)
    stw r6, 0xec(r1)
    stw r5, 0xe8(r1)
    stw r3, 0x114(r1)
    lfd f0, 0xe8(r1)
    stw r5, 0x110(r1)
    fsubs f2, f1, f3
    fsubs f1, f0, f3
    lfd f0, 0x110(r1)
    stw r3, 0x11c(r1)
    fnmsubs f2, f2, f4, f1
    stw r5, 0x118(r1)
    fsubs f1, f0, f3
    lfd f0, 0x118(r1)
    fmuls f2, f5, f2
    fsubs f0, f0, f3
    fctiwz f2, f2
    fnmsubs f0, f1, f4, f0
    stfd f2, 0x108(r1)
    fmuls f0, f5, f0
    lwz r27, 0x10c(r1)
    fctiwz f0, f0
    stfd f0, 0x120(r1)
    lwz r11, 0x124(r1)
    b lbl_80146A68
lbl_801469D4:
    lha r3, 0x62(r21)
    lis r5, 0x4330
    xoris r4, r24, 0x8000
    lbz r6, 0x4f(r21)
    subi r3, r3, 0x1
    lbz r0, 0x53(r21)
    xoris r3, r3, 0x8000
    stw r4, 0x11c(r1)
    lfd f2, lbl_8027B098(r2)
    stw r5, 0x118(r1)
    lfd f3, lbl_8027B0B0(r2)
    lfd f0, 0x118(r1)
    stw r3, 0x114(r1)
    fsubs f1, f0, f2
    lfs f4, 0x7c(r21)
    stw r5, 0x110(r1)
    lfd f0, 0x110(r1)
    stw r6, 0x124(r1)
    fsubs f0, f0, f2
    stw r5, 0x120(r1)
    fdivs f2, f1, f0
    lfd f1, 0x120(r1)
    stw r0, 0x104(r1)
    stw r5, 0x100(r1)
    lfd f0, 0x100(r1)
    fsubs f1, f1, f3
    fsubs f0, f0, f3
    fmuls f1, f1, f2
    fmuls f0, f0, f2
    fmuls f1, f4, f1
    fmuls f0, f4, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x108(r1)
    stfd f0, 0xf8(r1)
    lwz r27, 0x10c(r1)
    lwz r11, 0xfc(r1)
lbl_80146A68:
    lwz r3, 0x40(r21)
    slwi r0, r26, 2
    lwzx r0, r3, r0
    cmpwi r0, 0x0
    beq lbl_80146A84
    li r11, 0x0
    li r27, 0x0
lbl_80146A84:
    lfs f1, 0x20(r1)
    addi r3, r1, 0xb8
    addi r4, r1, 0x78
    addi r5, r1, 0x38
    stfs f1, -0x8000(r31)
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    lfs f0, 0x24(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x28(r1)
    stfs f0, -0x8000(r31)
    lbz r10, 0x52(r21)
    lbz r9, 0x51(r21)
    lbz r0, 0x50(r21)
    stb r0, -0x8000(r31)
    stb r9, -0x8000(r31)
    stb r10, -0x8000(r31)
    stb r11, -0x8000(r31)
    lfs f2, 0x24(r1)
    lfs f3, 0x28(r1)
    bl GXProject
    lfs f1, 0x10(r1)
    addi r3, r1, 0xb8
    lfs f0, 0xc(r1)
    addi r4, r1, 0x78
    fdivs f2, f1, f25
    addi r5, r1, 0x38
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    fdivs f1, f0, f26
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    fsubs f0, f2, f24
    fsubs f1, f1, f23
    lfs f2, 0x54(r21)
    fmadds f0, f2, f0, f24
    fmadds f1, f2, f1, f23
    stfs f0, -0x8000(r31)
    stfs f1, -0x8000(r31)
    lwz r0, 0x3c(r21)
    add r9, r0, r28
    lfs f2, 0x8(r9)
    lfs f1, 0x4(r9)
    lfs f0, 0x0(r9)
    stfs f0, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f2, -0x8000(r31)
    lbz r10, 0x4e(r21)
    lbz r9, 0x4d(r21)
    lbz r0, 0x4c(r21)
    stb r0, -0x8000(r31)
    stb r9, -0x8000(r31)
    stb r10, -0x8000(r31)
    stb r27, -0x8000(r31)
    lwz r0, 0x3c(r21)
    add r9, r0, r28
    lfs f1, 0x0(r9)
    lfs f2, 0x4(r9)
    lfs f3, 0x8(r9)
    bl GXProject
    lfs f1, 0x10(r1)
    mr r28, r26
    lfs f0, 0xc(r1)
    addi r24, r24, 0x1
    fdivs f2, f1, f25
    fdivs f1, f0, f26
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    fsubs f0, f2, f24
    fsubs f1, f1, f23
    lfs f2, 0x54(r21)
    fmadds f0, f2, f0, f24
    fmadds f1, f2, f1, f23
    stfs f0, -0x8000(r31)
    stfs f1, -0x8000(r31)
lbl_80146BB8:
    cmpw r24, r25
    blt lbl_80146700
    lfs f2, 0x2c(r1)
    mulli r28, r28, 0xc
    lfs f1, 0x30(r1)
    li r0, 0x0
    fmuls f4, f2, f21
    lfs f0, 0x34(r1)
    fmuls f3, f1, f21
    fmuls f2, f0, f21
    stw r30, 0x120(r1)
    addi r3, r1, 0xb8
    stfs f4, 0x20(r1)
    addi r4, r1, 0x78
    addi r5, r1, 0x38
    stfs f3, 0x24(r1)
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stfs f2, 0x28(r1)
    lwz r9, 0x3c(r21)
    stw r30, 0x110(r1)
    add r9, r9, r28
    lfs f0, 0x0(r9)
    fadds f1, f4, f0
    stfs f1, 0x20(r1)
    lfs f0, 0x4(r9)
    fadds f0, f3, f0
    stfs f0, 0x24(r1)
    lfs f0, 0x8(r9)
    fadds f0, f2, f0
    stfs f0, 0x28(r1)
    lbz r10, 0x4f(r21)
    lbz r9, 0x53(r21)
    lfs f4, 0x7c(r21)
    stw r10, 0x124(r1)
    stfs f1, -0x8000(r31)
    lfd f2, 0x120(r1)
    lfs f0, 0x24(r1)
    fsubs f3, f2, f31
    stw r9, 0x114(r1)
    stfs f0, -0x8000(r31)
    lfd f2, 0x110(r1)
    fmuls f3, f3, f4
    lfs f0, 0x28(r1)
    fsubs f2, f2, f31
    stfs f0, -0x8000(r31)
    fctiwz f3, f3
    stb r0, -0x8000(r31)
    fmuls f0, f2, f4
    stb r0, -0x8000(r31)
    fctiwz f0, f0
    stb r0, -0x8000(r31)
    stb r0, -0x8000(r31)
    stfd f3, 0x118(r1)
    lfs f2, 0x24(r1)
    stfd f0, 0x108(r1)
    lwz r27, 0x11c(r1)
    lwz r26, 0x10c(r1)
    lfs f3, 0x28(r1)
    bl GXProject
    lfs f1, 0x10(r1)
    addi r3, r1, 0xb8
    lfs f0, 0xc(r1)
    addi r4, r1, 0x78
    fdivs f2, f1, f25
    addi r5, r1, 0x38
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    fdivs f1, f0, f26
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    fsubs f0, f2, f24
    fsubs f1, f1, f23
    lfs f2, 0x54(r21)
    fmadds f0, f2, f0, f24
    fmadds f1, f2, f1, f23
    stfs f0, -0x8000(r31)
    stfs f1, -0x8000(r31)
    lwz r0, 0x3c(r21)
    add r9, r0, r28
    lfs f2, 0x8(r9)
    lfs f1, 0x4(r9)
    lfs f0, 0x0(r9)
    stfs f0, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f2, -0x8000(r31)
    lbz r10, 0x4e(r21)
    lbz r9, 0x4d(r21)
    lbz r0, 0x4c(r21)
    stb r0, -0x8000(r31)
    stb r9, -0x8000(r31)
    stb r10, -0x8000(r31)
    stb r27, -0x8000(r31)
    lwz r0, 0x3c(r21)
    add r9, r0, r28
    lfs f1, 0x0(r9)
    lfs f2, 0x4(r9)
    lfs f3, 0x8(r9)
    bl GXProject
    lfs f1, 0x10(r1)
    lfs f0, 0xc(r1)
    fdivs f2, f1, f25
    fdivs f1, f0, f26
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    fsubs f0, f2, f24
    fsubs f1, f1, f23
    lfs f2, 0x54(r21)
    fmadds f0, f2, f0, f24
    fmadds f1, f2, f1, f23
    stfs f0, -0x8000(r31)
    stfs f1, -0x8000(r31)
    lha r0, 0x62(r21)
    lha r4, 0x60(r21)
    cmpw r0, r4
    bne lbl_80146DA8
    lha r3, 0x64(r21)
    addi r3, r3, 0x1
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r28, r0, r3
    b lbl_80146DAC
lbl_80146DA8:
    li r28, 0x0
lbl_80146DAC:
    addi r23, r23, 0x1
    cmpwi r23, 0x2
    blt lbl_801466D0
    lha r0, 0x64(r21)
    lwz r3, 0x40(r21)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0x0
    bne lbl_80146DF0
    lwz r0, 0x4(r21)
    rlwinm. r0, r0, 0, 8, 8
    bne lbl_80146DF0
    mr r3, r21
    mr r4, r22
    mr r5, r27
    mr r6, r26
    bl fn_80145BB4
lbl_80146DF0:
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
    psq_l f24, 0x198(r1), 0, 0
    lfd f24, 0x190(r1)
    psq_l f23, 0x188(r1), 0, 0
    lfd f23, 0x180(r1)
    psq_l f22, 0x178(r1), 0, 0
    lfd f22, 0x170(r1)
    psq_l f21, 0x168(r1), 0, 0
    lfd f21, 0x160(r1)
    lmw r21, 0x134(r1)
    lwz r0, 0x214(r1)
    mtlr r0
    addi r1, r1, 0x210
    blr
}

asm void fn_80146E5C() {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stfd f31, 0x100(r1)
    psq_st f31, 0x108(r1), 0, 0
    stfd f30, 0xf0(r1)
    psq_st f30, 0xf8(r1), 0, 0
    stfd f29, 0xe0(r1)
    psq_st f29, 0xe8(r1), 0, 0
    stfd f28, 0xd0(r1)
    psq_st f28, 0xd8(r1), 0, 0
    stfd f27, 0xc0(r1)
    psq_st f27, 0xc8(r1), 0, 0
    stfd f26, 0xb0(r1)
    psq_st f26, 0xb8(r1), 0, 0
    stfd f25, 0xa0(r1)
    psq_st f25, 0xa8(r1), 0, 0
    stmw r21, 0x74(r1)
    mr r21, r3
    mr r22, r4
    lha r5, 0x62(r3)
    lha r4, 0x60(r3)
    cmpw r5, r4
    bne lbl_80146ED8
    lha r3, 0x64(r21)
    subi r25, r5, 0x1
    addi r3, r3, 0x1
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r27, r0, r3
    b lbl_80146EE0
lbl_80146ED8:
    li r27, 0x0
    mr r25, r5
lbl_80146EE0:
    lha r4, 0x64(r21)
    mulli r0, r27, 0xc
    lwz r6, 0x3c(r21)
    addi r3, r1, 0x14
    mulli r4, r4, 0xc
    add r5, r6, r0
    lfs f1, 0x0(r5)
    add r4, r6, r4
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, 0x74(r21)
    fcmpo cr0, f1, f0
    bge lbl_80146FB8
    lbz r0, 0x4f(r21)
    lis r4, 0x4330
    lbz r3, 0x53(r21)
    stw r0, 0x34(r1)
    lha r0, 0x64(r21)
    stw r4, 0x30(r1)
    lfd f2, lbl_8027B0B0(r2)
    slwi r0, r0, 2
    lfd f0, 0x30(r1)
    stw r3, 0x44(r1)
    fsubs f1, f0, f2
    lfs f3, 0x7c(r21)
    stw r4, 0x40(r1)
    lwz r3, 0x40(r21)
    lfd f0, 0x40(r1)
    fmuls f1, f1, f3
    lwzx r0, r3, r0
    fsubs f0, f0, f2
    fctiwz f1, f1
    cmpwi r0, 0x0
    fmuls f0, f0, f3
    stfd f1, 0x38(r1)
    fctiwz f0, f0
    lwz r5, 0x3c(r1)
    stfd f0, 0x48(r1)
    lwz r6, 0x4c(r1)
    bne lbl_80147588
    mr r3, r21
    mr r4, r22
    bl fn_80145F2C
    b lbl_80147588
lbl_80146FB8:
    slwi r3, r25, 1
    lfd f28, lbl_8027B098(r2)
    lfs f29, lbl_8027B0AC(r2)
    addi r29, r3, 0x2
    lfs f30, lbl_8027B08C(r2)
    li r23, 0x0
    lfs f31, lbl_8027B0A0(r2)
    lis r30, 0x4330
    lfd f25, lbl_8027B0B0(r2)
    lis r31, 0xcc01
lbl_80146FE0:
    cmpwi r23, 0x0
    bne lbl_80146FF0
    lfs f26, 0x74(r21)
    b lbl_80146FF8
lbl_80146FF0:
    lfs f0, 0x74(r21)
    fneg f26, f0
lbl_80146FF8:
    clrlwi r5, r29, 16
    li r3, 0x98
    li r4, 0x0
    bl GXBegin
    li r24, 0x0
    b lbl_8014740C
lbl_80147010:
    lha r4, 0x60(r21)
    addi r5, r27, 0x1
    lha r3, 0x62(r21)
    xoris r6, r24, 0x8000
    divw r0, r5, r4
    stw r6, 0x4c(r1)
    subi r6, r3, 0x1
    lwz r7, 0x3c(r21)
    stw r30, 0x48(r1)
    addi r3, r1, 0x14
    mullw r0, r0, r4
    xoris r4, r6, 0x8000
    lfd f0, 0x48(r1)
    stw r4, 0x44(r1)
    fsubs f1, f0, f28
    stw r30, 0x40(r1)
    subf r26, r0, r5
    lfd f0, 0x40(r1)
    mulli r0, r26, 0xc
    fsubs f0, f0, f28
    mulli r28, r27, 0xc
    add r5, r7, r0
    fdivs f27, f1, f0
    lfs f0, 0x0(r5)
    add r4, r7, r28
    lfs f1, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    fadds f0, f0, f29
    lfs f2, 0x4(r4)
    lfs f1, 0x4(r5)
    fsubs f1, f2, f1
    stfs f1, 0x18(r1)
    lfs f2, 0x8(r4)
    lfs f1, 0x8(r5)
    fsubs f1, f2, f1
    stfs f0, 0x14(r1)
    stfs f1, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f30, f1
    beq lbl_801470E0
    lfs f0, lbl_8027B0A0(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_801470E0:
    lfs f7, 0x10(r1)
    addi r3, r1, 0x14
    lfs f6, 0x4(r22)
    lfs f4, 0x0(r22)
    lfs f1, 0xc(r1)
    fmuls f0, f7, f6
    lfs f3, 0x8(r22)
    lfs f5, 0x8(r1)
    fmuls f2, f1, f4
    fmsubs f1, f1, f3, f0
    fmuls f3, f5, f3
    fmsubs f2, f5, f6, f2
    fadds f0, f1, f29
    stfs f1, 0x14(r1)
    fmsubs f1, f7, f4, f3
    stfs f2, 0x1c(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x14(r1)
    bl PSVECMag
    fcmpu cr0, f30, f1
    beq lbl_80147160
    lfs f0, lbl_8027B0A0(r2)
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
lbl_80147160:
    lfs f4, 0x78(r21)
    lfs f2, 0x20(r1)
    fsubs f3, f31, f4
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmadds f3, f3, f27, f4
    fmuls f4, f26, f3
    fmuls f3, f2, f4
    fmuls f2, f1, f4
    fmuls f1, f0, f4
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    lwz r0, 0x3c(r21)
    add r3, r0, r28
    lfs f0, 0x0(r3)
    fadds f0, f3, f0
    stfs f0, 0x14(r1)
    lfs f0, 0x4(r3)
    fadds f0, f2, f0
    stfs f0, 0x18(r1)
    lfs f0, 0x8(r3)
    fadds f0, f1, f0
    stfs f0, 0x1c(r1)
    lwz r3, 0x4(r21)
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_80147224
    lbz r4, 0x4f(r21)
    lis r3, 0x4330
    lbz r0, 0x53(r21)
    stw r4, 0x4c(r1)
    lfd f2, lbl_8027B0B0(r2)
    stw r3, 0x48(r1)
    lfs f3, 0x7c(r21)
    lfd f0, 0x48(r1)
    stw r0, 0x3c(r1)
    fsubs f1, f0, f2
    stw r3, 0x38(r1)
    lfd f0, 0x38(r1)
    fmuls f1, f1, f3
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f3
    stfd f1, 0x40(r1)
    fctiwz f0, f0
    lwz r5, 0x44(r1)
    stfd f0, 0x30(r1)
    lwz r6, 0x34(r1)
    b lbl_80147378
lbl_80147224:
    rlwinm. r0, r3, 0, 8, 8
    beq lbl_801472E4
    lha r3, 0x62(r21)
    lis r5, 0x4330
    lbz r6, 0x4f(r21)
    xoris r4, r24, 0x8000
    subi r0, r3, 0x1
    lbz r3, 0x53(r21)
    xoris r0, r0, 0x8000
    stw r4, 0x44(r1)
    lfd f2, lbl_8027B098(r2)
    stw r5, 0x40(r1)
    lfd f3, lbl_8027B0B0(r2)
    lfd f0, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f1, f0, f2
    lfs f5, 0x7c(r21)
    stw r5, 0x38(r1)
    lfd f0, 0x38(r1)
    stw r6, 0x4c(r1)
    fsubs f0, f0, f2
    stw r5, 0x48(r1)
    fdivs f4, f1, f0
    lfd f1, 0x48(r1)
    stw r6, 0x34(r1)
    stw r5, 0x30(r1)
    stw r3, 0x5c(r1)
    lfd f0, 0x30(r1)
    stw r5, 0x58(r1)
    fsubs f2, f1, f3
    fsubs f1, f0, f3
    lfd f0, 0x58(r1)
    stw r3, 0x64(r1)
    fnmsubs f2, f2, f4, f1
    stw r5, 0x60(r1)
    fsubs f1, f0, f3
    lfd f0, 0x60(r1)
    fmuls f2, f5, f2
    fsubs f0, f0, f3
    fctiwz f2, f2
    fnmsubs f0, f1, f4, f0
    stfd f2, 0x50(r1)
    fmuls f0, f5, f0
    lwz r5, 0x54(r1)
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r6, 0x6c(r1)
    b lbl_80147378
lbl_801472E4:
    lha r3, 0x62(r21)
    lis r5, 0x4330
    xoris r4, r24, 0x8000
    lbz r6, 0x4f(r21)
    subi r3, r3, 0x1
    lbz r0, 0x53(r21)
    xoris r3, r3, 0x8000
    stw r4, 0x64(r1)
    lfd f2, lbl_8027B098(r2)
    stw r5, 0x60(r1)
    lfd f3, lbl_8027B0B0(r2)
    lfd f0, 0x60(r1)
    stw r3, 0x5c(r1)
    fsubs f1, f0, f2
    lfs f4, 0x7c(r21)
    stw r5, 0x58(r1)
    lfd f0, 0x58(r1)
    stw r6, 0x6c(r1)
    fsubs f0, f0, f2
    stw r5, 0x68(r1)
    fdivs f2, f1, f0
    lfd f1, 0x68(r1)
    stw r0, 0x4c(r1)
    stw r5, 0x48(r1)
    lfd f0, 0x48(r1)
    fsubs f1, f1, f3
    fsubs f0, f0, f3
    fmuls f1, f1, f2
    fmuls f0, f0, f2
    fmuls f1, f4, f1
    fmuls f0, f4, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x50(r1)
    stfd f0, 0x40(r1)
    lwz r5, 0x54(r1)
    lwz r6, 0x44(r1)
lbl_80147378:
    lwz r3, 0x40(r21)
    slwi r0, r26, 2
    lwzx r0, r3, r0
    cmpwi r0, 0x0
    beq lbl_80147394
    li r6, 0x0
    li r5, 0x0
lbl_80147394:
    lfs f0, 0x14(r1)
    mr r27, r26
    addi r24, r24, 0x1
    stfs f0, -0x8000(r31)
    lfs f0, 0x18(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x1c(r1)
    stfs f0, -0x8000(r31)
    lbz r4, 0x52(r21)
    lbz r3, 0x51(r21)
    lbz r0, 0x50(r21)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r6, -0x8000(r31)
    lwz r0, 0x3c(r21)
    add r3, r0, r28
    lfs f2, 0x8(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x0(r3)
    stfs f0, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f2, -0x8000(r31)
    lbz r4, 0x4e(r21)
    lbz r3, 0x4d(r21)
    lbz r0, 0x4c(r21)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
lbl_8014740C:
    cmpw r24, r25
    blt lbl_80147010
    lfs f2, 0x20(r1)
    mulli r5, r27, 0xc
    lfs f1, 0x24(r1)
    fmuls f4, f2, f26
    lfs f0, 0x28(r1)
    fmuls f3, f1, f26
    stw r30, 0x58(r1)
    fmuls f2, f0, f26
    stfs f4, 0x14(r1)
    stfs f3, 0x18(r1)
    stfs f2, 0x1c(r1)
    lwz r0, 0x3c(r21)
    stw r30, 0x68(r1)
    add r3, r0, r5
    lfs f0, 0x0(r3)
    fadds f1, f4, f0
    stfs f1, 0x14(r1)
    lfs f0, 0x4(r3)
    fadds f0, f3, f0
    stfs f0, 0x18(r1)
    lfs f0, 0x8(r3)
    fadds f0, f2, f0
    stfs f0, 0x1c(r1)
    lbz r3, 0x4f(r21)
    lbz r0, 0x53(r21)
    lfs f3, 0x7c(r21)
    stw r0, 0x5c(r1)
    stfs f1, -0x8000(r31)
    lfd f1, 0x58(r1)
    lfs f0, 0x18(r1)
    fsubs f1, f1, f25
    stw r3, 0x6c(r1)
    stfs f0, -0x8000(r31)
    lfd f2, 0x68(r1)
    fmuls f1, f1, f3
    lfs f0, 0x1c(r1)
    fsubs f2, f2, f25
    stfs f0, -0x8000(r31)
    fctiwz f0, f1
    lbz r4, 0x52(r21)
    fmuls f1, f2, f3
    stfd f0, 0x50(r1)
    lbz r3, 0x51(r21)
    lbz r0, 0x50(r21)
    fctiwz f0, f1
    lwz r6, 0x54(r1)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r6, -0x8000(r31)
    lwz r0, 0x3c(r21)
    stfd f0, 0x60(r1)
    add r3, r0, r5
    lfs f2, 0x8(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x0(r3)
    lwz r5, 0x64(r1)
    stfs f0, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f2, -0x8000(r31)
    lbz r4, 0x4e(r21)
    lbz r3, 0x4d(r21)
    lbz r0, 0x4c(r21)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
    lha r0, 0x62(r21)
    lha r4, 0x60(r21)
    cmpw r0, r4
    bne lbl_80147548
    lha r3, 0x64(r21)
    addi r3, r3, 0x1
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r27, r0, r3
    b lbl_8014754C
lbl_80147548:
    li r27, 0x0
lbl_8014754C:
    addi r23, r23, 0x1
    cmpwi r23, 0x2
    blt lbl_80146FE0
    lha r0, 0x64(r21)
    lwz r3, 0x40(r21)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0x0
    bne lbl_80147588
    lwz r0, 0x4(r21)
    rlwinm. r0, r0, 0, 8, 8
    bne lbl_80147588
    mr r3, r21
    mr r4, r22
    bl fn_80146154
lbl_80147588:
    psq_l f31, 0x108(r1), 0, 0
    lfd f31, 0x100(r1)
    psq_l f30, 0xf8(r1), 0, 0
    lfd f30, 0xf0(r1)
    psq_l f29, 0xe8(r1), 0, 0
    lfd f29, 0xe0(r1)
    psq_l f28, 0xd8(r1), 0, 0
    lfd f28, 0xd0(r1)
    psq_l f27, 0xc8(r1), 0, 0
    lfd f27, 0xc0(r1)
    psq_l f26, 0xb8(r1), 0, 0
    lfd f26, 0xb0(r1)
    psq_l f25, 0xa8(r1), 0, 0
    lfd f25, 0xa0(r1)
    lmw r21, 0x74(r1)
    lwz r0, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm void fn_801475D4() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r4
    stw r30, 0x38(r1)
    lwz r30, 0x2c(r3)
    bl HSD_CObjGetCurrent
    cmplwi r31, 0x2
    mr r31, r3
    bne lbl_801477E8
    lwz r0, 0x8(r30)
    cmpwi r0, 0x0
    beq lbl_801477E8
    lha r0, 0x62(r30)
    cmpwi r0, 0x1
    blt lbl_801477E8
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_8014763C
    lwz r5, 0x58(r30)
    lis r4, 0x8
    addi r0, r4, 0x2
    lwz r4, 0x130(r5)
    and. r0, r4, r0
    bne lbl_801477E8
lbl_8014763C:
    li r4, 0x4
    bl fn_80147F94
    lwz r5, 0x28(r31)
    addi r3, r1, 0x8
    lwz r4, 0x24(r31)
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
    lfs f0, lbl_8027B08C(r2)
    fcmpu cr0, f0, f1
    beq lbl_801476BC
    lfs f0, lbl_8027B0A0(r2)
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
lbl_801476BC:
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80147780
    li r3, 0xb
    bl fn_80085B2C
    mr r4, r3
    addi r3, r1, 0x14
    li r5, 0x140
    li r6, 0xf0
    li r7, 0x4
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    addi r3, r1, 0x14
    li r4, 0x0
    bl GXLoadTexObj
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
    addi r4, r1, 0x8
    bl fn_801464B8
    b lbl_801477D8
lbl_80147780:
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
    addi r4, r1, 0x8
    bl fn_80146E5C
lbl_801477D8:
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_801477E8:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80147800() {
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
    mr r30, r3
    lis r3, 0x4330
    lha r4, 0x66(r30)
    lwz r0, 0x4(r30)
    xoris r4, r4, 0x8000
    stw r3, 0x38(r1)
    lfd f1, lbl_8027B098(r2)
    rlwinm. r0, r0, 0, 13, 13
    stw r4, 0x3c(r1)
    lfs f2, lbl_8027B0A0(r2)
    lfd f0, 0x38(r1)
    lha r31, 0x64(r30)
    fsubs f0, f0, f1
    fdivs f31, f2, f0
    fmr f30, f31
    beq lbl_801478A4
    lwz r0, 0x8(r30)
    cmpwi r0, 0x1
    ble lbl_801478A4
    lfs f0, 0x14(r30)
    stfs f0, 0x2c(r1)
    lfs f0, 0x18(r30)
    stfs f0, 0x30(r1)
    lfs f0, 0x1c(r30)
    stfs f0, 0x34(r1)
    b lbl_801478B4
lbl_801478A4:
    lwz r3, 0x38(r30)
    addi r4, r30, 0x2c
    addi r5, r1, 0x2c
    bl PSMTXMultVec
lbl_801478B4:
    lfs f13, lbl_8027B0A0(r2)
    li r5, 0x0
    lfs f12, lbl_8027B0B8(r2)
    b lbl_801479C8
lbl_801478C4:
    fsubs f1, f13, f30
    lfs f7, 0x20(r30)
    fmuls f0, f30, f30
    lfs f4, 0x14(r30)
    lfs f6, 0x24(r30)
    mulli r0, r31, 0xc
    fmuls f2, f1, f1
    lwz r3, 0x3c(r30)
    fmadds f28, f1, f30, f12
    lfs f1, 0x18(r30)
    lfs f3, 0x1c(r30)
    fmuls f27, f0, f12
    fmuls f29, f2, f12
    lfs f2, 0x2c(r1)
    fmuls f10, f4, f28
    lfs f5, 0x28(r30)
    fmuls f9, f1, f28
    lfs f0, 0x30(r1)
    fmuls f8, f7, f29
    lfs f1, 0x34(r1)
    fmuls f11, f6, f29
    add r3, r3, r0
    fmuls f7, f2, f27
    slwi r0, r31, 2
    fadds f4, f8, f10
    stfs f8, 0x20(r1)
    fmuls f2, f5, f29
    fmuls f8, f3, f28
    stfs f11, 0x24(r1)
    fmuls f6, f0, f27
    fadds f3, f11, f9
    stfs f2, 0x28(r1)
    fadds f0, f4, f7
    fmuls f5, f1, f27
    stfs f10, 0x14(r1)
    fadds f2, f2, f8
    fadds f1, f3, f6
    stfs f0, 0x0(r3)
    fadds f0, f2, f5
    stfs f9, 0x18(r1)
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
    lwz r4, 0x44(r30)
    lwz r3, 0x40(r30)
    stfs f8, 0x1c(r1)
    stwx r4, r3, r0
    lha r3, 0x62(r30)
    lha r0, 0x60(r30)
    stfs f7, 0x8(r1)
    cmpw r3, r0
    stfs f6, 0xc(r1)
    stfs f5, 0x10(r1)
    stfs f4, 0x20(r1)
    stfs f3, 0x24(r1)
    stfs f2, 0x28(r1)
    bge lbl_801479AC
    addi r0, r3, 0x1
    sth r0, 0x62(r30)
lbl_801479AC:
    lha r3, 0x60(r30)
    addi r4, r31, 0x1
    fadds f30, f30, f31
    addi r5, r5, 0x1
    divw r0, r4, r3
    mullw r0, r0, r3
    subf r31, r0, r4
lbl_801479C8:
    lha r0, 0x66(r30)
    cmpw r5, r0
    blt lbl_801478C4
    mulli r3, r31, 0xc
    lwz r5, 0x3c(r30)
    lfs f0, 0x2c(r1)
    slwi r0, r31, 2
    li r4, 0x0
    add r3, r5, r3
    stfs f0, 0x0(r3)
    lfs f0, 0x30(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x34(r1)
    stfs f0, 0x8(r3)
    lwz r3, 0x40(r30)
    stwx r4, r3, r0
    sth r31, 0x64(r30)
    lfs f0, 0x14(r30)
    stfs f0, 0x20(r30)
    lfs f0, 0x18(r30)
    stfs f0, 0x24(r30)
    lfs f0, 0x1c(r30)
    stfs f0, 0x28(r30)
    lfs f0, 0x2c(r1)
    stfs f0, 0x14(r30)
    lfs f0, 0x30(r1)
    stfs f0, 0x18(r30)
    lfs f0, 0x34(r1)
    stfs f0, 0x1c(r30)
    lwz r0, 0x44(r30)
    stw r0, 0x48(r30)
    stw r4, 0x44(r30)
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
    lwz r0, 0xa4(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80147A88() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    mr r30, r3
    beq lbl_80147B40
    clrlwi. r0, r4, 31
    beq lbl_80147AC4
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x8(r30)
    b lbl_80147DA8
lbl_80147AC4:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80147B38
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_80147B00
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_80147B00
    li r0, 0xf1
    stw r0, 0x8(r30)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80147DA8
lbl_80147B00:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x5c(r30)
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x54(r4)
    cmpw r3, r0
    bne lbl_80147B38
    lwz r3, 0x58(r4)
    lwz r0, 0x70(r30)
    cmpw r3, r0
    bne lbl_80147B38
    li r0, 0xef
    li r3, 0x1
    stw r0, 0x8(r30)
    b lbl_80147DA8
lbl_80147B38:
    li r3, 0x0
    b lbl_80147DA8
lbl_80147B40:
    lwz r0, 0x8(r30)
    cmpwi r0, 0xf1
    beq lbl_80147B98
    lwz r3, 0x58(r30)
    addi r4, r30, 0x4
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_80147B88
    lwz r0, 0x8(r30)
    cmpwi r0, 0x0
    bne lbl_80147B78
    li r0, 0xf1
    stw r0, 0x8(r30)
    b lbl_80147B88
lbl_80147B78:
    cmpwi r0, 0xf0
    beq lbl_80147B88
    li r0, 0xef
    stw r0, 0x8(r30)
lbl_80147B88:
    cmpwi r3, 0x2
    bne lbl_80147B98
    li r0, 0xf1
    stw r0, 0x8(r30)
lbl_80147B98:
    lwz r0, 0x8(r30)
    cmpwi r0, 0x1
    beq lbl_80147BB8
    bge lbl_80147BAC
    b lbl_80147C1C
lbl_80147BAC:
    cmpwi r0, 0xf0
    beq lbl_80147C04
    b lbl_80147C1C
lbl_80147BB8:
    addi r3, r30, 0x4
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80147BD0
    li r3, 0x0
    b lbl_80147DA8
lbl_80147BD0:
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 14, 14
    bne lbl_80147C1C
    lwz r3, 0x58(r30)
    lwz r4, 0x10(r30)
    lwz r0, 0x110(r3)
    cmplw r4, r0
    beq lbl_80147C1C
    li r0, 0xf0
    stw r0, 0x8(r30)
    lwz r0, 0x80(r30)
    stw r0, 0x6c(r30)
    b lbl_80147C1C
lbl_80147C04:
    addi r3, r30, 0x4
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80147C1C
    li r3, 0x0
    b lbl_80147DA8
lbl_80147C1C:
    lwz r0, 0x8(r30)
    cmpwi r0, 0xef
    beq lbl_80147D1C
    bge lbl_80147C44
    cmpwi r0, 0x1
    beq lbl_80147CE8
    bge lbl_80147DA4
    cmpwi r0, 0x0
    bge lbl_80147C54
    b lbl_80147DA4
lbl_80147C44:
    cmpwi r0, 0xf1
    beq lbl_80147D98
    bge lbl_80147DA4
    b lbl_80147D2C
lbl_80147C54:
    lha r0, 0x64(r30)
    cmpwi r0, 0x0
    bne lbl_80147C8C
    lwz r3, 0x38(r30)
    addi r4, r30, 0x2c
    addi r5, r30, 0x14
    bl PSMTXMultVec
    lwz r3, 0x38(r30)
    addi r4, r30, 0x2c
    addi r5, r30, 0x20
    bl PSMTXMultVec
    lha r3, 0x64(r30)
    addi r0, r3, 0x1
    sth r0, 0x64(r30)
lbl_80147C8C:
    lfs f0, 0x14(r30)
    addi r4, r30, 0x2c
    addi r5, r30, 0x14
    stfs f0, 0x20(r30)
    lfs f0, 0x18(r30)
    stfs f0, 0x24(r30)
    lfs f0, 0x1c(r30)
    stfs f0, 0x28(r30)
    lwz r3, 0x38(r30)
    bl PSMTXMultVec
    lwz r3, 0x68(r30)
    subic. r0, r3, 0x1
    stw r0, 0x68(r30)
    bgt lbl_80147DA4
    lfs f1, 0x74(r30)
    li r3, 0x0
    lfs f0, lbl_8027B0B8(r2)
    li r0, 0x1
    fmuls f0, f1, f0
    stfs f0, 0x74(r30)
    sth r3, 0x64(r30)
    stw r0, 0x8(r30)
    b lbl_80147DA4
lbl_80147CE8:
    mr r3, r30
    bl fn_80147800
    lwz r3, 0x6c(r30)
    cmpwi r3, -0x1
    ble lbl_80147D04
    subi r0, r3, 0x1
    stw r0, 0x6c(r30)
lbl_80147D04:
    lwz r0, 0x6c(r30)
    cmpwi r0, 0x0
    bne lbl_80147DA4
    li r0, 0xef
    stw r0, 0x8(r30)
    b lbl_80147DA4
lbl_80147D1C:
    lwz r3, 0x80(r30)
    li r0, 0xf0
    stw r3, 0x6c(r30)
    stw r0, 0x8(r30)
lbl_80147D2C:
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 12, 12
    bne lbl_80147D40
    mr r3, r30
    bl fn_80147800
lbl_80147D40:
    lwz r4, 0x6c(r30)
    lis r3, 0x4330
    lwz r0, 0x80(r30)
    xoris r4, r4, 0x8000
    stw r3, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027B098(r2)
    stw r4, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x7c(r30)
    lwz r3, 0x6c(r30)
    subic. r0, r3, 0x1
    stw r0, 0x6c(r30)
    bge lbl_80147DA4
    li r0, 0xf1
    stw r0, 0x8(r30)
lbl_80147D98:
    lwz r3, 0xc(r30)
    bl fn_801D7E68
    li r31, 0x1
lbl_80147DA4:
    mr r3, r31
lbl_80147DA8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80147DC0() {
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

asm void fn_80147E00() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r7, fn_80147A88@ha
    stw r0, 0x24(r1)
    addi r0, r7, fn_80147A88@l
    stmw r26, 0x8(r1)
    mr r29, r5
    mr r27, r3
    mr r28, r4
    mr r30, r6
    mr r4, r0
    li r3, 0x10
    lwz r5, lbl_8027736C(r13)
    bl fn_80014F24
    mr. r31, r3
    bne lbl_80147E48
    li r3, 0x0
    b lbl_80147F80
lbl_80147E48:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    rlwinm. r0, r30, 0, 9, 9
    mr r26, r3
    beq lbl_80147E80
    lis r4, fn_801475D4@ha
    li r5, 0x19
    addi r4, r4, fn_801475D4@l
    li r6, 0x0
    bl fn_801D8520
    b lbl_80147E94
lbl_80147E80:
    lis r4, fn_801475D4@ha
    li r5, 0x19
    addi r4, r4, fn_801475D4@l
    li r6, 0xff
    bl fn_801D8520
lbl_80147E94:
    lis r4, fn_80147DC0@ha
    mr r3, r26
    addi r5, r4, fn_80147DC0@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x88
    bl memset
    stw r26, 0xc(r31)
    li r0, 0x0
    cmplwi r27, 0x0
    stw r0, 0x8(r31)
    beq lbl_80147EE8
    stw r27, 0x58(r31)
    lwz r3, 0x4(r27)
    addi r0, r3, 0x3e8
    stw r0, 0x5c(r31)
    lwz r0, 0x110(r27)
    stw r0, 0x10(r31)
lbl_80147EE8:
    rlwinm. r0, r30, 0, 11, 11
    beq lbl_80147EFC
    lfs f0, lbl_8027B0BC(r2)
    stfs f0, 0x54(r31)
    b lbl_80147F04
lbl_80147EFC:
    lfs f0, lbl_8027B0A0(r2)
    stfs f0, 0x54(r31)
lbl_80147F04:
    mullw r3, r28, r29
    lfs f0, lbl_8027B0A0(r2)
    li r0, 0x1
    sth r3, 0x60(r31)
    sth r29, 0x66(r31)
    stfs f0, 0x78(r31)
    lha r3, 0x60(r31)
    stw r3, 0x80(r31)
    stfs f0, 0x7c(r31)
    stw r0, 0x84(r31)
    lwz r0, 0x58(r31)
    cmplwi r0, 0x0
    bne lbl_80147F50
    lwz r0, 0x4(r31)
    oris r0, r0, 0x2
    stw r0, 0x4(r31)
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x4(r31)
lbl_80147F50:
    lha r0, 0x60(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    slwi r4, r0, 4
    bl F_LoadMalloc
    lha r0, 0x60(r31)
    mr r4, r3
    mr r3, r31
    mulli r0, r0, 0xc
    stw r4, 0x3c(r31)
    add r0, r4, r0
    stw r0, 0x40(r31)
lbl_80147F80:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80147F94() {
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
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    lwz r0, lbl_8027B0C0(r2)
    addi r4, r1, 0x8
    li r3, 0x4
    stw r0, 0x8(r1)
    bl GXSetChanAmbColor
    clrlwi. r3, r30, 31
    beq lbl_80148010
    rlwinm. r0, r30, 0, 30, 30
    beq lbl_80148010
    li r3, 0x1
    li r4, 0x1
    li r5, 0x1
    bl GXSetZMode
    b lbl_80148058
lbl_80148010:
    cmplwi r3, 0x0
    beq lbl_8014802C
    li r3, 0x1
    li r4, 0x1
    li r5, 0x0
    bl GXSetZMode
    b lbl_80148058
lbl_8014802C:
    rlwinm. r0, r30, 0, 30, 30
    beq lbl_80148048
    li r3, 0x0
    li r4, 0x7
    li r5, 0x1
    bl GXSetZMode
    b lbl_80148058
lbl_80148048:
    li r3, 0x0
    li r4, 0x7
    li r5, 0x0
    bl GXSetZMode
lbl_80148058:
    rlwinm. r0, r30, 0, 29, 29
    beq lbl_80148078
    li r3, 0x1
    li r4, 0x4
    li r5, 0x1
    li r6, 0x0
    bl GXSetBlendMode
    b lbl_801480CC
lbl_80148078:
    rlwinm. r0, r30, 0, 28, 28
    beq lbl_80148098
    li r3, 0x3
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    bl GXSetBlendMode
    b lbl_801480CC
lbl_80148098:
    rlwinm. r0, r30, 0, 26, 26
    beq lbl_801480B8
    li r3, 0x2
    li r4, 0x1
    li r5, 0x1
    li r6, 0x6
    bl GXSetBlendMode
    b lbl_801480CC
lbl_801480B8:
    li r3, 0x1
    li r4, 0x4
    li r5, 0x5
    li r6, 0x0
    bl GXSetBlendMode
lbl_801480CC:
    rlwinm. r0, r30, 0, 19, 20
    beq lbl_80148304
    cmplwi r31, 0x5
    bne lbl_80148240
    rlwinm. r0, r30, 0, 7, 7
    beq lbl_80148240
    li r3, 0x2
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x1
    li r5, 0x4
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    li r3, 0x1
    li r4, 0x1
    li r5, 0x5
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    li r3, 0x2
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
    li r5, 0xf
    li r6, 0xf
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x7
    li r5, 0x7
    li r6, 0x7
    li r7, 0x4
    bl GXSetTevAlphaIn
    li r3, 0x1
    li r4, 0x1
    li r5, 0x1
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x1
    li r4, 0xf
    li r5, 0x8
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x1
    li r4, 0x7
    li r5, 0x4
    li r6, 0x0
    li r7, 0x7
    bl GXSetTevAlphaIn
    addi r3, r1, 0xc
    bl PSMTXIdentity
    addi r3, r1, 0xc
    li r4, 0x1e
    li r5, 0x1
    bl GXLoadTexMtxImm
    b lbl_80148390
lbl_80148240:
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
    addi r3, r1, 0xc
    bl PSMTXIdentity
    addi r3, r1, 0xc
    li r4, 0x1e
    li r5, 0x1
    bl GXLoadTexMtxImm
    b lbl_80148390
lbl_80148304:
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
lbl_80148390:
    rlwinm. r0, r30, 0, 27, 27
    beq lbl_801483A4
    li r3, 0x0
    bl GXSetZCompLoc
    b lbl_801483AC
lbl_801483A4:
    li r3, 0x1
    bl GXSetZCompLoc
lbl_801483AC:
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
    bl HSD_CObjGetCurrent
    addi r4, r1, 0xc
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0xc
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

#else
/* RKO (12/10/26 14:49) — T5.61: C del port de code_80145bb4.c, escrito desde el asm. De momento, fn_80147F94 (702
 * llamadas como stub): el estado de GX común de los efectos de personaje (lo llaman las estelas de code_8014cb78.c y
 * los efectos de 0x8014FDF0 en adelante con sus flags y el modo). */
#include "game/sdk.h"
#include "sysdolphin/initialize.h"

extern const GXColor lbl_8027B0C0;   /* 0x00000080: ambiente del canal */

void GXSetNumChans(u8 n);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetChanAmbColor(s32 chan, GXColor color);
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
void PSMTXIdentity(f32* m);
void fog_disable(void);

void fn_80147F94(u32 flags, s32 mode);

/* estado de GX de un efecto según flags: z (bit 0 = comparar, bit 1 = escribir), mezcla (0x4 aditiva, 0x8 resta, 0x20
 * 2/1/1/6, si no alfa normal), textura (0x1800: con mode 5 y 0x1000000, dos etapas con texcoord 1 multiplicada; si no,
 * una etapa modulada; sin textura, color del rasterizador), z antes de la textura salvo con 0x10, alfa sin
 * comparar, color sí y alfa no, matriz de vista de la cámara actual, sin culling ni niebla */
void fn_80147F94(u32 flags, s32 mode) {
    f32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027B0C0);
    if ((flags & 1) && (flags & 2)) {
        GXSetZMode(1, 1, 1);
    } else if (flags & 1) {
        GXSetZMode(1, 1, 0);
    } else if (flags & 2) {
        GXSetZMode(0, 7, 1);
    } else {
        GXSetZMode(0, 7, 0);
    }
    if (flags & 4) {
        GXSetBlendMode(1, 4, 1, 0);
    } else if (flags & 8) {
        GXSetBlendMode(3, 0, 0, 0);
    } else if (flags & 0x20) {
        GXSetBlendMode(2, 1, 1, 6);
    } else {
        GXSetBlendMode(1, 4, 5, 0);
    }
    if (flags & 0x1800) {
        if ((u32)mode == 5 && (flags & 0x1000000)) {
            GXSetNumTexGens(2);
            GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
            GXSetTexCoordGen2(1, 1, 5, 0x1E, 0, 0x7D);
            GXSetNumTevStages(2);
            GXSetTevOrder(0, 0, 0, 4);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
            GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xF);
            GXSetTevAlphaIn(0, 7, 7, 7, 4);
            GXSetTevOrder(1, 1, 1, 4);
            GXSetTevColorOp(1, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
            GXSetTevColorIn(1, 0xF, 8, 0xA, 0xF);
            GXSetTevAlphaIn(1, 7, 4, 0, 7);
        } else {
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
            GXSetNumTevStages(1);
            GXSetTevOrder(0, 0, 0, 4);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
            GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
            GXSetTevAlphaIn(0, 7, 4, 5, 7);
        }
        PSMTXIdentity(m);
        GXLoadTexMtxImm((void*)m, 0x1E, 1);
    } else {
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevColorIn(0, 0xF, 0xC, 0xA, 0xF);
        GXSetTevAlphaIn(0, 7, 6, 5, 7);
    }
    if (flags & 0x10) {
        GXSetZCompLoc(0);
    } else {
        GXSetZCompLoc(1);
    }
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])m);
    GXLoadPosMtxImm((f32(*)[4])m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fog_disable();
}

/* RKO (15/10/26 15:40) — T5.65: fn_80147E00 (12 llamadas como stub en la ejecución larga, desde el manejador de 0x2A/01
 * fn_800E7324 de code_800e657c.c), su tarea fn_80147A88 con el paso fn_80147800 y su liberador fn_80147DC0, desde el
 * asm. Una estela de un punto que sigue a una matriz: cada frame interpola (spline cuadrática) entre los dos puntos
 * anteriores y el nuevo, y guarda +0x66 muestras en un anillo de +0x60 entradas.
 *  - fn_80147E00(personaje, n, sh, flags): tarea T de 0x88 B (prioridad 0x10, pool lbl_8027736C) y GObj 0x8000 (p_link
 *    0x1E; dibujo fn_801475D4 en gx_link 0x19 con prioridad 0 si flags tiene 0x00400000 y 0xFF si no; datos de usuario
 *    T con el liberador fn_80147DC0). T: +0x8 estado (0), +0xC GObj; con personaje, +0x58 = él, +0x5C = su +0x4 +
 *    0x3E8 y +0x10 = su +0x110; +0x54 = 0.98 con el 0x00100000 de flags y 1.0 sin él; +0x60 (s16) = n·sh, +0x66 (s16)
 *    = sh, +0x78 = +0x7C = 1.0, +0x80 = (s16)+0x60, +0x84 = 1; sin personaje, +0x4 |= 0x20000 y quita el 0x80; anillo
 *    de puntos (+0x60 · 16 B de F_LoadMalloc) en +0x3C y, tras 12 B por entrada, sus palabras en +0x40. Los flags no
 *    se guardan (los pone el llamador).
 *  - fn_80147A88(T, msg): 1 → 0xF1 y 1; 0x800 sin el 0x200 de +0x4 y con el id 0x3E9 → 0xF1, recibido y 1; 0x800 para
 *    este personaje (+0x54 = +0x5C) con el id +0x70 → 0xEF y 1. Sin mensaje (salvo en 0xF1): fn_80148434(personaje,
 *    T+0x4) = 1 → 0xF1 desde 0 y 0xEF desde lo demás salvo 0xF0; = 2 → 0xF1. En 1 y 0xF0, en pausa (fn_80148418) nada;
 *    en 1, sin el 0x20000 y si el +0x110 del personaje cambió, 0xF0 con +0x6C = +0x80. Después: 0 = puntos iniciales
 *    (con +0x64 = 0, dos veces PSMTXMultVec(+0x38, +0x2C) a +0x14 y +0x20 y +0x64 = 1), +0x20 = +0x14 y +0x14 = la nueva
 *    posición; +0x68 - 1 y, al llegar a ≤ 0, +0x74 · 0.5, +0x64 = 0 y 1. 1 = paso fn_80147800 y +0x6C - 1 (si > -1) hasta
 *    0 → 0xEF. 0xEF = +0x6C = +0x80 y 0xF0. 0xF0 = paso (salvo con el 0x80000) y +0x7C = +0x6C / +0x80 (fdivs de los
 *    enteros con signo); +0x6C - 1 y, al bajar de 0, 0xF1. 0xF1 = borrar el GObj (su liberador hace TskFree de T) y 1.
 *  - fn_80147800(T): nuevo punto v = PSMTXMultVec(+0x38, +0x2C) (o +0x14 si +0x4 tiene el 0x40000 y +0x8 > 1); +0x66
 *    muestras desde u = 1/+0x66 con paso 1/+0x66: (1-u)²/2·P2 + ((1-u)·u + 1/2)·P1 + u²/2·v (P1 = +0x14, P2 = +0x20;
 *    fmuls/fmadds/fadds en el orden del asm) en el anillo (índice +0x64, módulo +0x60 con divw), su palabra = +0x44, y
 *    +0x62 cuenta hasta +0x60; al final, v en el índice siguiente con palabra 0, +0x64 = ese índice, +0x20 = +0x14,
 *    +0x14 = v, +0x48 = +0x44 y +0x44 = 0.
 *  - fn_80147DC0(T): SLIB_M_Free del anillo y TskFree(T).
 * El dibujo fn_801475D4 (y sus fn_801464B8, fn_80146E5C) sigue en stub. RKO (15/10/26 20:13) — T5.66: fn_801475D4 ya
 * tiene C (más abajo); fn_801464B8 y fn_80146E5C siguen en stub. */
#include "game/gobj.h"
#include "guest/ppcint.h"
#include "guest/ppcfp.h"
extern u8 lbl_80222BA8[];          /* pool de F_LoadMalloc */
extern gu32 lbl_8027736C;          /* .sbss: pool de tareas de estos efectos */
extern const gf32 lbl_8027B0A0;    /* 1.0 */
extern const gf32 lbl_8027B0B8;    /* 0.5 */
extern const gf32 lbl_8027B0BC;    /* 0.98 */
extern u8 lbl_8022342C[];          /* GameState */
void* fn_80014F24(int prio, void* fn, void* pool);   /* tsk.c: tarea de un pool */
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void* F_LoadMalloc(void* pool, u32 size);
void SLIB_M_Free__FUlPv(unsigned long pool, void* block);
void TskFree(void* data);
void TskReciveMsg(void);
void* memset(void* p, int c, GSIZE n);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
s32 fn_80148418(void);                       /* code_80148418.c: 1 en pausa */
s32 fn_80148434(void* chr, void* t);         /* code_80148418.c: flags de fin */
void fn_801475D4(void* gobj, int pass);      /* dibujo (C del port más abajo, T5.66) */
void fn_80147800(void* data);
s32 fn_80147A88(void* data, int msg);
void fn_80147DC0(void* data);
void* fn_80147E00(void* chr, s32 n, s32 sh, u32 flags);

#define TR_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define TR_S(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define TR_H(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define TR_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)

void fn_80147DC0(void* data) {
    SLIB_M_Free__FUlPv(GADDR(lbl_80222BA8), DP(void, TR_W(data, 0x3C)));
    TskFree(data);
}

void fn_80147800(void* data) {
    u8* t = (u8*)data;
    gf32 v[3];
    f32 step, u;
    s32 idx, i;
    u8* q;

    step = PPC_FDIVS(lbl_8027B0A0.v, (f32)(s32)TR_H(t, 0x66));
    u = step;
    idx = TR_H(t, 0x64);
    if ((TR_W(t, 0x4) & 0x40000) && TR_S(t, 0x8) > 1) {
        ((gu32*)v)[0].v = TR_W(t, 0x14); /* lfs/stfs: copias de los bits */
        ((gu32*)v)[1].v = TR_W(t, 0x18);
        ((gu32*)v)[2].v = TR_W(t, 0x1C);
    } else {
        PSMTXMultVec(DP(f32, TR_W(t, 0x38)), t + 0x2C, (void*)v);
    }
    for (i = 0; i < TR_H(t, 0x66); i++) {
        f32 a = PPC_FSUBS(lbl_8027B0A0.v, u);
        f32 u2 = PPC_FMULS(u, u);
        f32 a2 = PPC_FMULS(a, a);
        f32 m = PPC_FMADDS(a, u, lbl_8027B0B8.v);
        f32 c2 = PPC_FMULS(u2, lbl_8027B0B8.v);
        f32 c0 = PPC_FMULS(a2, lbl_8027B0B8.v);

        q = DP(u8, TR_W(t, 0x3C) + (u32)idx * 0xC);
        TR_F(q, 0x0) = PPC_FADDS(PPC_FADDS(PPC_FMULS(TR_F(t, 0x20), c0), PPC_FMULS(TR_F(t, 0x14), m)),
                                 PPC_FMULS(v[0].v, c2));
        TR_F(q, 0x4) = PPC_FADDS(PPC_FADDS(PPC_FMULS(TR_F(t, 0x24), c0), PPC_FMULS(TR_F(t, 0x18), m)),
                                 PPC_FMULS(v[1].v, c2));
        TR_F(q, 0x8) = PPC_FADDS(PPC_FADDS(PPC_FMULS(TR_F(t, 0x28), c0), PPC_FMULS(TR_F(t, 0x1C), m)),
                                 PPC_FMULS(v[2].v, c2));
        DP(gu32, TR_W(t, 0x40) + ((u32)idx << 2))->v = TR_W(t, 0x44);
        if (TR_H(t, 0x62) < TR_H(t, 0x60)) TR_H(t, 0x62) = (s16)(TR_H(t, 0x62) + 1);
        u = PPC_FADDS(u, step);
        idx = PPC_MODW(idx + 1, TR_H(t, 0x60));
    }
    q = DP(u8, TR_W(t, 0x3C) + (u32)idx * 0xC);
    TR_W(q, 0x0) = ((gu32*)v)[0].v;
    TR_W(q, 0x4) = ((gu32*)v)[1].v;
    TR_W(q, 0x8) = ((gu32*)v)[2].v;
    DP(gu32, TR_W(t, 0x40) + ((u32)idx << 2))->v = 0;
    TR_H(t, 0x64) = (s16)idx;
    TR_W(t, 0x20) = TR_W(t, 0x14);
    TR_W(t, 0x24) = TR_W(t, 0x18);
    TR_W(t, 0x28) = TR_W(t, 0x1C);
    TR_W(t, 0x14) = ((gu32*)v)[0].v;
    TR_W(t, 0x18) = ((gu32*)v)[1].v;
    TR_W(t, 0x1C) = ((gu32*)v)[2].v;
    TR_W(t, 0x48) = TR_W(t, 0x44);
    TR_W(t, 0x44) = 0;
}

s32 fn_80147A88(void* data, int msg) {
    u8* t = (u8*)data;
    u8* gs = lbl_8022342C;
    s32 r;

    if (msg != 0) {
        if (msg & 1) {
            TR_S(t, 0x8) = 0xF1;
            return 1;
        }
        if (!(msg & 0x800)) return 0;
        if (!(TR_W(t, 0x4) & 0x200) && TR_S(gs, 0x58) == 0x3E9) {
            TR_S(t, 0x8) = 0xF1;
            TskReciveMsg();
            return 1;
        }
        if (TR_S(gs, 0x54) == TR_S(t, 0x5C) && TR_S(gs, 0x58) == TR_S(t, 0x70)) {
            TR_S(t, 0x8) = 0xEF;
            return 1;
        }
        return 0;
    }
    if (TR_S(t, 0x8) != 0xF1) {
        r = fn_80148434(DP(void, TR_W(t, 0x58)), t + 0x4);
        if (r == 1) {
            if (TR_S(t, 0x8) == 0) {
                TR_S(t, 0x8) = 0xF1;
            } else if (TR_S(t, 0x8) != 0xF0) {
                TR_S(t, 0x8) = 0xEF;
            }
        }
        if (r == 2) TR_S(t, 0x8) = 0xF1;
    }
    if (TR_S(t, 0x8) == 1) {
        if (fn_80148418() != 0) return 0;
        if (!(TR_W(t, 0x4) & 0x20000) && TR_W(t, 0x10) != TR_W(DP(u8, TR_W(t, 0x58)), 0x110)) {
            TR_S(t, 0x8) = 0xF0;
            TR_W(t, 0x6C) = TR_W(t, 0x80);
        }
    } else if (TR_S(t, 0x8) == 0xF0) {
        if (fn_80148418() != 0) return 0;
    }
    switch (TR_S(t, 0x8)) {
    case 0: {
        s32 n;

        if (TR_H(t, 0x64) == 0) {
            PSMTXMultVec(DP(f32, TR_W(t, 0x38)), t + 0x2C, t + 0x14);
            PSMTXMultVec(DP(f32, TR_W(t, 0x38)), t + 0x2C, t + 0x20);
            TR_H(t, 0x64) = (s16)(TR_H(t, 0x64) + 1);
        }
        TR_W(t, 0x20) = TR_W(t, 0x14); /* lfs/stfs: copias de los bits */
        TR_W(t, 0x24) = TR_W(t, 0x18);
        TR_W(t, 0x28) = TR_W(t, 0x1C);
        PSMTXMultVec(DP(f32, TR_W(t, 0x38)), t + 0x2C, t + 0x14);
        n = TR_S(t, 0x68) - 1;
        TR_S(t, 0x68) = n;
        if (n > 0) break;
        TR_F(t, 0x74) = PPC_FMULS(TR_F(t, 0x74), lbl_8027B0B8.v);
        TR_H(t, 0x64) = 0;
        TR_S(t, 0x8) = 1;
        break;
    }
    case 1:
        fn_80147800(t);
        if (TR_S(t, 0x6C) > -1) TR_S(t, 0x6C) = TR_S(t, 0x6C) - 1;
        if (TR_S(t, 0x6C) == 0) TR_S(t, 0x8) = 0xEF;
        break;
    case 0xEF:
        TR_W(t, 0x6C) = TR_W(t, 0x80);
        TR_S(t, 0x8) = 0xF0;
        /* fallthrough */
    case 0xF0: {
        s32 n;

        if (!(TR_W(t, 0x4) & 0x80000)) fn_80147800(t);
        TR_F(t, 0x7C) = PPC_FDIVS((f32)TR_S(t, 0x6C), (f32)TR_S(t, 0x80));
        n = TR_S(t, 0x6C) - 1;
        TR_S(t, 0x6C) = n;
        if (n >= 0) break;
        TR_S(t, 0x8) = 0xF1;
    }
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, TR_W(t, 0xC)));
        return 1;
    default:
        break;
    }
    return 0;
}

void* fn_80147E00(void* chr, s32 n, s32 sh, u32 flags) {
    u8* t = (u8*)fn_80014F24(0x10, GFNP(fn_80147A88), DP(void, lbl_8027736C.v));
    HSD_GObj* g;
    void* ring;

    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    if (flags & 0x00400000) {
        fn_801D8520(g, GFNP(fn_801475D4), 0x19, 0);
    } else {
        fn_801D8520(g, GFNP(fn_801475D4), 0x19, 0xFF);
    }
    fn_801D8F38(g, 0x70, GFNP(fn_80147DC0), t);
    memset(t, 0, 0x88);
    TR_W(t, 0xC) = GADDR(g);
    TR_W(t, 0x8) = 0;
    if (chr != NULL) {
        TR_W(t, 0x58) = GADDR(chr);
        TR_W(t, 0x5C) = TR_W(chr, 0x4) + 0x3E8;
        TR_W(t, 0x10) = TR_W(chr, 0x110);
    }
    TR_F(t, 0x54) = (flags & 0x00100000) ? lbl_8027B0BC.v : lbl_8027B0A0.v;
    TR_H(t, 0x60) = (s16)((u32)n * (u32)sh);
    TR_H(t, 0x66) = (s16)sh;
    TR_F(t, 0x78) = lbl_8027B0A0.v;
    TR_S(t, 0x80) = TR_H(t, 0x60);
    TR_F(t, 0x7C) = lbl_8027B0A0.v;
    TR_S(t, 0x84) = 1;
    if (TR_W(t, 0x58) == 0) {
        TR_W(t, 0x4) = TR_W(t, 0x4) | 0x20000;
        TR_W(t, 0x4) = TR_W(t, 0x4) & ~0x80u;
    }
    ring = F_LoadMalloc(lbl_80222BA8, (u32)TR_H(t, 0x60) << 4);
    TR_W(t, 0x3C) = GADDR(ring);
    TR_W(t, 0x40) = GADDR(ring) + (u32)TR_H(t, 0x60) * 0xC;
    return t;
}
#undef TR_W
#undef TR_S
#undef TR_H
#undef TR_F

/* RKO (15/10/26 20:13) — T5.66: el dibujo fn_801475D4 (GObj, pase), desde el asm (era el stub de juego más llamado:
 * 102 llamadas en la ejecución larga de T5.65; lo registran fn_80147E00 y otros efectos con gx_link 0x19). Solo en el
 * pase 2 (cmplwi), con el efecto en marcha (T+0x8 ≠ 0) y alguna muestra (T+0x62, lha, ≥ 1), y salvo con el 0x10000
 * de T+0x4 si el personaje T+0x58 tiene algo de 0x80002 en +0x130: estado de GX de los efectos (fn_80147F94 con los
 * flags T+0x4 y el modo 4), dirección de la cámara actual (ojo +0x24 menos objetivo +0x28, la posición de los WObj en
 * +0xC), normalizada si su módulo no es 0.0 (fcmpu + beq: con NaN se normaliza, 1/m con fdivs y fmuls con frA = la
 * componente) y, con el 0x800 de T+0x4, la copia de pantalla (fn_80085B2C(0xB), 320×240, RGBA8) en el mapa 0 con VAT
 * 0 = posición, color y st (fn_801464B8), o sin ella posición y color (fn_80146E5C); después, culling 2 y
 * HSD_StateInvalidate(-1). fn_801464B8 y fn_80146E5C (con fn_80145BB4, fn_80145F2C y fn_80146154) solo escriben en la
 * FIFO de GX y siguen en stub: el port no dibuja. */
#define DR_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define DR_S(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define DR_H(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define DR_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)
extern const gf32 lbl_8027B08C;    /* 0.0 */
f32 PSVECMag(const void* v);
void* fn_80085B2C(s32 cmd);                                 /* code_800854d0.c */
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXLoadTexObj(void* obj, u32 id);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac);
void HSD_StateInvalidate(int mask);
void fn_801464B8(void* t, void* dir);                       /* dibujo con la copia de pantalla (C desde T5.75, al final) */
void fn_80146E5C(void* t, void* dir);                       /* dibujo sin textura (C desde T5.67, al final) */

void fn_801475D4(void* gobj, int pass) {
    u32 ta = DR_W(gobj, 0x2C);
    u8* cobj = (u8*)HSD_CObjGetCurrent();
    gf32 v[3];                                              /* sp+0x8 */
    u32 tobj[8];                                            /* sp+0x14: GXTexObj */
    u8* t;
    u8* e;
    u8* o;
    f32 m;

    if ((u32)pass != 2) return;
    t = DP(u8, ta);
    if (DR_S(t, 0x8) == 0) return;
    if (DR_H(t, 0x62) < 1) return;
    if ((DR_W(t, 0x4) & 0x10000) && (DR_W(DP(u8, DR_W(t, 0x58)), 0x130) & 0x80002)) return;
    fn_80147F94(DR_W(t, 0x4), 4);
    o = DP(u8, DR_W(cobj, 0x28));
    e = DP(u8, DR_W(cobj, 0x24));
    v[0].v = PPC_FSUBS(DR_F(e, 0xC), DR_F(o, 0xC));
    v[1].v = PPC_FSUBS(DR_F(e, 0x10), DR_F(o, 0x10));
    v[2].v = PPC_FSUBS(DR_F(e, 0x14), DR_F(o, 0x14));
    m = PSVECMag((void*)v);
    if (lbl_8027B08C.v != m) {
        f32 k = PPC_FDIVS(lbl_8027B0A0.v, m);

        v[0].v = PPC_FMULS(v[0].v, k);
        v[1].v = PPC_FMULS(v[1].v, k);
        v[2].v = PPC_FMULS(v[2].v, k);
    }
    if (DR_W(t, 0x4) & 0x800) {
        GXInitTexObj((void*)tobj, fn_80085B2C(0xB), 0x140, 0xF0, 4, 0, 0, 0);
        GXLoadTexObj((void*)tobj, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fn_801464B8(t, (void*)v);
    } else {
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        fn_80146E5C(t, (void*)v);
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}
#undef DR_W
#undef DR_S
#undef DR_H
#undef DR_F

/* RKO (16/10/26 15:02) — T5.67: el dibujo sin textura de la estela (fn_80146E5C, 636 llamadas como stub en la ejecución
 * larga sin mando; lo llama fn_801475D4 sin el 0x800 de T+0x4) y sus dos remates (fn_80145F2C y fn_80146154), desde el
 * asm. Solo escriben en la FIFO de GX (ppcdiff --fifo). T: anillo de puntos de 12 B en +0x3C con una palabra por punto
 * en +0x40 (≠ 0 = corte), +0x60 tamaño, +0x62 puntos, +0x64 el último, +0x66 muestras por paso, +0x74 medio ancho,
 * +0x78 ancho relativo de la cola, +0x7C alfa, color A = +0x4C..0x4F (RGBA) y color B = +0x50..0x53.
 * fn_80146E5C (T, v = dirección de vista): recorrido desde el más viejo ((+0x64 + 1) mod tamaño con el anillo lleno, y
 * entonces n = puntos − 1 tramos; si no, desde 0 y n = puntos). Si |P[inicio] − P[último]| < medio ancho (fcmpo + bge:
 * con NaN dibuja), nada más que el disco fn_80145F2C con alfas fctiwz(A.a·alfa) y fctiwz(B.a·alfa) si la palabra del
 * último es 0. Si no, dos tiras (0x98, 2n + 2 vértices), una con +medio ancho y otra con −: por tramo de P[cur] a
 * P[sig], e = normal(P[cur] − P[sig] con 0.00001 sumado a la x), m = normal(e × v con 0.00001 sumado a la x) y el borde
 * P[cur] + m·h·((1 − +0x78)·u + +0x78) (fmadds; u = i/(puntos − 1)) con el color B y P[cur] con el color A; alfas: con el
 * flag 0x200000, A.a·alfa y B.a·alfa; con 0x800000, (A.a − A.a·u)·alfa y (B.a − B.a·u)·alfa (fnmsubs); si no, A.a·u·alfa y
 * B.a·u·alfa (fctiwz; los dos a 0 si la palabra de P[sig] no es 0). Remate de cada tira: P[último recorrido] + m·h con
 * B.a·alfa y P con A.a·alfa. e y m solo se escriben si su vector no mide 0 (la primera vez, la pila sin escribir: aquí
 * 0) y pasan de un tramo y una tira a la siguiente. Al final, si la palabra del último es 0 y sin el 0x800000, la
 * media luna fn_80146154 con las alfas del último remate.
 * fn_80145F2C (T, v sin usar, a0, a1): abanico (0xA0) con centro P[último] (color A, alfa a0) y k + 1 puntos del borde
 * (k = 2·(+0x66 + 2); color B, alfa a1): ángulo fctiwz(182.04·g) con g = 0, 360/k, … (fadds), (r·cos, r·sin, 0) con r =
 * medio ancho, girado por la inversa de la vista de la cámara actual (PSMTXCopy de HSD_CObjGetInvViewingMtxPtr) y sumado
 * al centro.
 * fn_80146154 (T, v, a0, a1): media luna en P[último]: e = normal(P[último] − P[anterior]) (anterior = último − 1, o
 * tamaño − 1 si el último es 0), c = normal(e × v) y la matriz de columnas (e, c, v) (la cuarta no se escribe: la
 * PSMTXMultVecSR no la lee); el mismo abanico con g desde −90 y paso 180/k. Sumas, productos y cocientes con el orden de
 * frA del asm. */
#define TS_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define TS_H(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define TS_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define TS_B(p, o) (((u8*)(p))[o])
extern const gf32 lbl_8027B088;    /* 360.0 */
extern const gf32 lbl_8027B090;    /* 182.04445 */
extern const gf32 lbl_8027B0A4;    /* 180.0 */
extern const gf32 lbl_8027B0A8;    /* -90.0 */
extern const gf32 lbl_8027B0AC;    /* 0.00001 */
extern gu32 lbl_8027703C;          /* tabla de senos (0x4000 por vuelta; coseno = +0x1000) */
void GXBegin(int type, int vtxfmt, u16 nverts);
f32* HSD_CObjGetInvViewingMtxPtr(void* cobj);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
void fn_80145F2C(void* tp, void* dir, s32 a0, s32 a1);
void fn_80146154(void* tp, void* dir, s32 a0, s32 a1);

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void strip_fifo_u8(u8 v) { gxfifo_u8(v); }
static void strip_fifo_f32(f32 v) { gxfifo_f32(v); }

/* un vértice: posición y color (r, g, b de T+o y alfa a) */
static void strip_vtx(f32 x, f32 y, f32 z, const u8* t, u32 o, u8 a) {
    strip_fifo_f32(x);
    strip_fifo_f32(y);
    strip_fifo_f32(z);
    strip_fifo_u8(TS_B(t, o));
    strip_fifo_u8(TS_B(t, o + 1));
    strip_fifo_u8(TS_B(t, o + 2));
    strip_fifo_u8(a);
}

/* o = v / |v| si |v| ≠ 0 (fcmpu: con NaN sí se divide); si no, o no se toca */
static void strip_norm(gf32* o, const gf32* v) {
    f32 mag = PSVECMag((const void*)v);

    if (!(lbl_8027B08C.v == mag)) {
        f32 inv = PPC_FDIVS(lbl_8027B0A0.v, mag);

        o[0].v = PPC_FMULS(v[0].v, inv);
        o[1].v = PPC_FMULS(v[1].v, inv);
        o[2].v = PPC_FMULS(v[2].v, inv);
    }
}

/* o = a × b con los fmuls/fmsubs del asm (x = a.y·b.z − a.z·b.y, …) */
static void strip_cross(gf32* o, const gf32* a, const gf32* b) {
    f32 x = PPC_FMSUBS(a[1].v, b[2].v, PPC_FMULS(a[2].v, b[1].v));
    f32 y = PPC_FMSUBS(a[2].v, b[0].v, PPC_FMULS(a[0].v, b[2].v));
    f32 z = PPC_FMSUBS(a[0].v, b[1].v, PPC_FMULS(a[1].v, b[0].v));

    o[0].v = x;
    o[1].v = y;
    o[2].v = z;
}

/* punto i del anillo */
static u8* strip_pt(const u8* t, s32 i) { return DP(u8, TS_W(t, 0x3C) + (u32)i * 0xC); }

/* abanico de los remates: centro c (color A, alfa a0) y k + 1 puntos del borde (color B, alfa a1): ángulo
 * fctiwz(182.04·g) (g desde g0, paso st con fadds) y (r·cos, r·sin, 0) con r = T+0x74, girado por m y sumado a c */
static void strip_fan(const u8* t, const gf32* m, const gf32* c, s32 k, f32 g, f32 st, s32 a0, s32 a1) {
    s32 i;

    strip_vtx(c[0].v, c[1].v, c[2].v, t, 0x4C, (u8)a0);
    for (i = 0; i <= k; i++) {
        gf32 r[3], o[3];
        s32 ang = PPC_FCTIWZ(PPC_FMULS(lbl_8027B090.v, g));
        u32 tab = lbl_8027703C.v;
        f32 rad = TS_F(t, 0x74);
        u32 idx = (u32)((s32)((u32)ang + 2u) >> 2);
        f32 sn = DP(gf32, tab + ((idx << 2) & 0xFFFC))->v;
        f32 cs = DP(gf32, tab + (((idx + 0x1000u) << 2) & 0xFFFC))->v;

        g = PPC_FADDS(g, st);
        r[2].v = lbl_8027B08C.v;
        r[1].v = PPC_FMULS(rad, sn);
        r[0].v = PPC_FMULS(rad, cs);
        PSMTXMultVecSR((const f32*)(const void*)m, (const void*)r, (void*)o);
        strip_vtx(PPC_FADDS(o[0].v, c[0].v), PPC_FADDS(o[1].v, c[1].v), PPC_FADDS(o[2].v, c[2].v), t, 0x50, (u8)a1);
    }
}

void fn_80145F2C(void* tp, void* dir, s32 a0, s32 a1) {
    u8* t = (u8*)tp;
    gf32 m[12], c[3];
    s32 k;
    f32 st;
    u8* p;

    (void)dir;
    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(HSD_CObjGetCurrent()), (f32*)(void*)m);
    k = (s32)((u32)(TS_H(t, 0x66) + 2) << 1);
    p = strip_pt(t, TS_H(t, 0x64));
    st = PPC_FDIVS(lbl_8027B088.v, (f32)k);
    c[0].v = TS_F(p, 0x0);
    c[1].v = TS_F(p, 0x4);
    c[2].v = TS_F(p, 0x8);
    GXBegin(0xA0, 0, (u16)(k + 2));
    strip_fan(t, m, c, k, lbl_8027B08C.v, st, a0, a1);
}

void fn_80146154(void* tp, void* dir, s32 a0, s32 a1) {
    u8* t = (u8*)tp;
    const gf32* v = (const gf32*)dir;
    gf32 m[12], c[3], d[3];
    gf32 e[3] = {{0}, {0}, {0}};   /* sp+0x8: sin escribir si |d| = 0 (pila del arnés: 0) */
    s32 h = TS_H(t, 0x64), k, pv;
    f32 st;
    u8* p;
    u8* q;

    k = (s32)((u32)(TS_H(t, 0x66) + 2) << 1);
    pv = (s16)h != 0 ? h - 1 : TS_H(t, 0x60) - 1;
    p = strip_pt(t, h);
    q = strip_pt(t, pv);
    c[0].v = TS_F(p, 0x0);
    c[1].v = TS_F(p, 0x4);
    c[2].v = TS_F(p, 0x8);
    d[0].v = PPC_FSUBS(c[0].v, TS_F(q, 0x0));
    d[1].v = PPC_FSUBS(c[1].v, TS_F(q, 0x4));
    d[2].v = PPC_FSUBS(c[2].v, TS_F(q, 0x8));
    strip_norm(e, d);
    strip_cross(d, e, v);
    strip_norm(d, d);
    st = PPC_FDIVS(lbl_8027B0A4.v, (f32)k);
    m[0].v = e[0].v;
    m[4].v = e[1].v;
    m[8].v = e[2].v;
    m[1].v = d[0].v;
    m[5].v = d[1].v;
    m[9].v = d[2].v;
    m[2].v = v[0].v;
    m[6].v = v[1].v;
    m[10].v = v[2].v;
    m[3].v = m[7].v = m[11].v = 0.0f;   /* sin escribir en el asm; PSMTXMultVecSR no los lee */
    GXBegin(0xA0, 0, (u16)(k + 2));
    strip_fan(t, m, c, k, lbl_8027B0A8.v, st, a0, a1);
}

void fn_80146E5C(void* tp, void* dir) {
    u8* t = (u8*)tp;
    const gf32* v = (const gf32*)dir;
    gf32 d[3];
    gf32 e[3] = {{0}, {0}, {0}};   /* sp+0x8: sin escribir si el primer |d| = 0 (pila del arnés: 0) */
    gf32 m[3] = {{0}, {0}, {0}};   /* sp+0x20: ídem con el primer |e × v| = 0 */
    s32 cnt = TS_H(t, 0x62), n, start, cur, pass, i;
    s32 a0 = 0, a1 = 0;
    f32 h;
    u8* p;
    u8* q;

    if (cnt == TS_H(t, 0x60)) {
        n = cnt - 1;
        start = PPC_MODW(TS_H(t, 0x64) + 1, TS_H(t, 0x60));
    } else {
        start = 0;
        n = cnt;
    }
    cur = start;
    p = strip_pt(t, cur);
    q = strip_pt(t, TS_H(t, 0x64));
    d[0].v = PPC_FSUBS(TS_F(p, 0x0), TS_F(q, 0x0));
    d[1].v = PPC_FSUBS(TS_F(p, 0x4), TS_F(q, 0x4));
    d[2].v = PPC_FSUBS(TS_F(p, 0x8), TS_F(q, 0x8));
    if (PSVECMag((const void*)d) < TS_F(t, 0x74)) {
        a0 = PPC_FCTIWZ(PPC_FMULS((f32)TS_B(t, 0x4F), TS_F(t, 0x7C)));
        a1 = PPC_FCTIWZ(PPC_FMULS((f32)TS_B(t, 0x53), TS_F(t, 0x7C)));
        if (DP(gu32, TS_W(t, 0x40) + ((u32)TS_H(t, 0x64) << 2))->v == 0) fn_80145F2C(t, dir, a0, a1);
        return;
    }
    for (pass = 0; pass < 2; pass++) {
        h = (pass == 0) ? TS_F(t, 0x74) : -TS_F(t, 0x74);
        GXBegin(0x98, 0, (u16)(((u32)n << 1) + 2));
        for (i = 0; i < n; i++) {
            s32 nx = PPC_MODW(cur + 1, TS_H(t, 0x60));
            f32 u = PPC_FDIVS((f32)i, (f32)(s32)(TS_H(t, 0x62) - 1));
            f32 w, px, py, pz;
            u32 f;

            p = strip_pt(t, cur);
            q = strip_pt(t, nx);
            d[0].v = PPC_FADDS(PPC_FSUBS(TS_F(p, 0x0), TS_F(q, 0x0)), lbl_8027B0AC.v);
            d[1].v = PPC_FSUBS(TS_F(p, 0x4), TS_F(q, 0x4));
            d[2].v = PPC_FSUBS(TS_F(p, 0x8), TS_F(q, 0x8));
            strip_norm(e, d);
            strip_cross(d, e, v);
            d[0].v = PPC_FADDS(d[0].v, lbl_8027B0AC.v);
            strip_norm(m, d);
            w = PPC_FMULS(h, PPC_FMADDS(PPC_FSUBS(lbl_8027B0A0.v, TS_F(t, 0x78)), u, TS_F(t, 0x78)));
            p = strip_pt(t, cur);
            px = PPC_FADDS(PPC_FMULS(m[0].v, w), TS_F(p, 0x0));
            py = PPC_FADDS(PPC_FMULS(m[1].v, w), TS_F(p, 0x4));
            pz = PPC_FADDS(PPC_FMULS(m[2].v, w), TS_F(p, 0x8));
            f = TS_W(t, 0x4);
            if (f & 0x200000) {
                a0 = PPC_FCTIWZ(PPC_FMULS((f32)TS_B(t, 0x4F), TS_F(t, 0x7C)));
                a1 = PPC_FCTIWZ(PPC_FMULS((f32)TS_B(t, 0x53), TS_F(t, 0x7C)));
            } else if (f & 0x800000) {
                f32 ca = (f32)TS_B(t, 0x4F), cb = (f32)TS_B(t, 0x53);

                a0 = PPC_FCTIWZ(PPC_FMULS(TS_F(t, 0x7C), PPC_FNMSUBS(ca, u, ca)));
                a1 = PPC_FCTIWZ(PPC_FMULS(TS_F(t, 0x7C), PPC_FNMSUBS(cb, u, cb)));
            } else {
                a0 = PPC_FCTIWZ(PPC_FMULS(TS_F(t, 0x7C), PPC_FMULS((f32)TS_B(t, 0x4F), u)));
                a1 = PPC_FCTIWZ(PPC_FMULS(TS_F(t, 0x7C), PPC_FMULS((f32)TS_B(t, 0x53), u)));
            }
            if (DP(gu32, TS_W(t, 0x40) + ((u32)nx << 2))->v != 0) {
                a1 = 0;
                a0 = 0;
            }
            strip_vtx(px, py, pz, t, 0x50, (u8)a1);
            p = strip_pt(t, cur);
            strip_vtx(TS_F(p, 0x0), TS_F(p, 0x4), TS_F(p, 0x8), t, 0x4C, (u8)a0);
            cur = nx;
        }
        p = strip_pt(t, cur);
        a1 = PPC_FCTIWZ(PPC_FMULS((f32)TS_B(t, 0x53), TS_F(t, 0x7C)));
        a0 = PPC_FCTIWZ(PPC_FMULS((f32)TS_B(t, 0x4F), TS_F(t, 0x7C)));
        strip_vtx(PPC_FADDS(PPC_FMULS(m[0].v, h), TS_F(p, 0x0)), PPC_FADDS(PPC_FMULS(m[1].v, h), TS_F(p, 0x4)),
                  PPC_FADDS(PPC_FMULS(m[2].v, h), TS_F(p, 0x8)), t, 0x50, (u8)a1);
        strip_vtx(TS_F(p, 0x0), TS_F(p, 0x4), TS_F(p, 0x8), t, 0x4C, (u8)a0);
        cur = (TS_H(t, 0x62) == TS_H(t, 0x60)) ? PPC_MODW(TS_H(t, 0x64) + 1, TS_H(t, 0x60)) : 0;
    }
    if (DP(gu32, TS_W(t, 0x40) + ((u32)TS_H(t, 0x64) << 2))->v == 0 && !(TS_W(t, 0x4) & 0x800000)) {
        fn_80146154(t, dir, a0, a1);
    }
}
#undef TS_W
#undef TS_H
#undef TS_F
#undef TS_B
/* RKO (28/10/26 19:37) — T5.75 (P2; el orquestador me pasó el fichero): el dibujo CON TEXTURA de la estela
 * (fn_801464B8) y su disco (fn_80145BB4), desde el asm. Eran stub; fn_801464B8 la alcanza el dibujo fn_801475D4 (con el
 * 0x800 de T+0x4: la copia de pantalla como textura) en cuanto el proyectil de Jiraiya (fn_801393F8, T5.75) tiene C: 204
 * llamadas por pasada con Jiraiya (23) en SCON4. Son fn_80146E5C y fn_80145F2C con coordenadas de textura de pantalla: cada
 * vértice lleva posición, color y st, con st = k·(GXProject(vértice)/(640, 480) − s0) + s0 (fmadds), k = T+0x54 y s0 = la
 * proyección del último punto P[+0x64] (la vista, la proyección y el viewport de la cámara actual, una vez por llamada).
 * Diferencias con fn_80146E5C: el primer vértice del remate de cada tira lleva color (0, 0, 0, 0) en vez del color B, y el
 * disco final y el de «demasiado corto» son fn_80145BB4 (abanico con textura: centro con color A y alfa a0, k + 1 puntos del
 * borde con color B y alfa a1, como fn_80145F2C) con las alfas del último remate; la media luna de fn_80146154 no existe
 * aquí. Usa los ayudantes strip_* de fn_80146E5C (T5.67). */
extern const gf32 lbl_8027B080;    /* 640.0 */
extern const gf32 lbl_8027B084;    /* 480.0 */
void GXProject(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);
void GXGetProjectionv(f32* p);
void GXGetViewportv(f32* vp);
void fn_80145BB4(void* tp, void* dir, s32 a0, s32 a1);
void fn_801464B8(void* tp, void* dir);

#define TX_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define TX_H(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define TX_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define TX_B(p, o) (((u8*)(p))[o])

/* cámara de una llamada: vista (12), proyección (7) y viewport (6), en big-endian como los escribe el SDK */
typedef struct {
    gf32 vm[12];
    gf32 pm[7];
    gf32 vp[6];
} TxCam;

static void tx_cam(TxCam* k) {
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])(void*)k->vm);
    GXGetProjectionv((f32*)(void*)k->pm);
    GXGetViewportv((f32*)(void*)k->vp);
}

/* GXProject del punto (x, y, z) → (sx/640, sy/480) */
static void tx_proj(const TxCam* k, f32 x, f32 y, f32 z, f32* s, f32* t) {
    gf32 sx, sy, sz;

    GXProject(x, y, z, (const void*)k->vm, (const f32*)(const void*)k->pm, (const f32*)(const void*)k->vp,
              (f32*)(void*)&sx, (f32*)(void*)&sy, (f32*)(void*)&sz);
    *s = PPC_FDIVS(sx.v, lbl_8027B080.v);
    *t = PPC_FDIVS(sy.v, lbl_8027B084.v);
}

/* st del vértice (x, y, z): k·(s − s0) + s0 con k = T+0x54 (leído tras proyectar, como el asm) */
static void tx_st(const u8* t, const TxCam* k, f32 x, f32 y, f32 z, f32 s0, f32 t0) {
    f32 s, tt, kk;

    tx_proj(k, x, y, z, &s, &tt);
    kk = TX_F(t, 0x54);
    strip_fifo_f32(PPC_FMADDS(kk, PPC_FSUBS(s, s0), s0));
    strip_fifo_f32(PPC_FMADDS(kk, PPC_FSUBS(tt, t0), t0));
}

void fn_80145BB4(void* tp, void* dir, s32 a0, s32 a1) {
    u8* t = (u8*)tp;
    TxCam cam;
    gf32 m[12];
    f32 cx, cy, cz, s0, t0, st, g;
    s32 k, i;
    u8* p;

    (void)dir;
    tx_cam(&cam);
    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(HSD_CObjGetCurrent()), (f32*)(void*)m);
    p = strip_pt(t, TX_H(t, 0x64));
    cx = TX_F(p, 0x0);
    cy = TX_F(p, 0x4);
    cz = TX_F(p, 0x8);
    tx_proj(&cam, cx, cy, cz, &s0, &t0);
    k = (s32)((u32)(TX_H(t, 0x66) + 2) << 1);
    st = PPC_FDIVS(lbl_8027B088.v, (f32)k);
    g = lbl_8027B08C.v;
    GXBegin(0xA0, 0, (u16)(k + 2));
    strip_vtx(cx, cy, cz, t, 0x4C, (u8)a0);
    tx_st(t, &cam, cx, cy, cz, s0, t0);
    for (i = 0; i <= k; i++) {
        gf32 r[3], o[3];
        s32 ang = PPC_FCTIWZ(PPC_FMULS(lbl_8027B090.v, g));
        u32 tab = lbl_8027703C.v;
        f32 rad = TX_F(t, 0x74);
        u32 idx = (u32)((s32)((u32)ang + 2u) >> 2);
        f32 sn = DP(gf32, tab + ((idx << 2) & 0xFFFC))->v;
        f32 cs = DP(gf32, tab + (((idx + 0x1000u) << 2) & 0xFFFC))->v;
        f32 x, y, z;

        g = PPC_FADDS(g, st);
        r[2].v = lbl_8027B08C.v;
        r[1].v = PPC_FMULS(rad, sn);
        r[0].v = PPC_FMULS(rad, cs);
        PSMTXMultVecSR((const f32*)(const void*)m, (const void*)r, (void*)o);
        x = PPC_FADDS(o[0].v, cx);
        y = PPC_FADDS(o[1].v, cy);
        z = PPC_FADDS(o[2].v, cz);
        strip_vtx(x, y, z, t, 0x50, (u8)a1);
        tx_st(t, &cam, x, y, z, s0, t0);
    }
}

void fn_801464B8(void* tp, void* dir) {
    u8* t = (u8*)tp;
    const gf32* v = (const gf32*)dir;
    TxCam cam;
    gf32 d[3];
    gf32 e[3] = {{0}, {0}, {0}};   /* sp+0x14: sin escribir si el primer |d| = 0 (pila del arnés: 0) */
    gf32 m[3] = {{0}, {0}, {0}};   /* sp+0x2C: ídem con el primer |e × v| = 0 */
    s32 cnt, n, start, cur, pass, i;
    s32 a0 = 0, a1 = 0;
    f32 h, s0, t0;
    u8* p;
    u8* q;

    tx_cam(&cam);
    cnt = TX_H(t, 0x62);
    if (cnt == TX_H(t, 0x60)) {
        n = cnt - 1;
        start = PPC_MODW(TX_H(t, 0x64) + 1, TX_H(t, 0x60));
    } else {
        start = 0;
        n = cnt;
    }
    cur = start;
    p = strip_pt(t, cur);
    q = strip_pt(t, TX_H(t, 0x64));
    d[0].v = PPC_FSUBS(TX_F(p, 0x0), TX_F(q, 0x0));
    d[1].v = PPC_FSUBS(TX_F(p, 0x4), TX_F(q, 0x4));
    d[2].v = PPC_FSUBS(TX_F(p, 0x8), TX_F(q, 0x8));
    /* fcmpo + bge: con NaN se dibuja la tira */
    if (PSVECMag((const void*)d) < TX_F(t, 0x74)) {
        a0 = PPC_FCTIWZ(PPC_FMULS((f32)TX_B(t, 0x4F), TX_F(t, 0x7C)));
        a1 = PPC_FCTIWZ(PPC_FMULS((f32)TX_B(t, 0x53), TX_F(t, 0x7C)));
        if (DP(gu32, TX_W(t, 0x40) + ((u32)TX_H(t, 0x64) << 2))->v == 0) fn_80145BB4(t, dir, a0, a1);
        return;
    }
    q = strip_pt(t, TX_H(t, 0x64));
    tx_proj(&cam, TX_F(q, 0x0), TX_F(q, 0x4), TX_F(q, 0x8), &s0, &t0);
    for (pass = 0; pass < 2; pass++) {
        h = (pass == 0) ? TX_F(t, 0x74) : -TX_F(t, 0x74);
        GXBegin(0x98, 0, (u16)(((u32)n << 1) + 2));
        for (i = 0; i < n; i++) {
            s32 nx = PPC_MODW(cur + 1, TX_H(t, 0x60));
            f32 u = PPC_FDIVS((f32)i, (f32)(s32)(TX_H(t, 0x62) - 1));
            f32 w, px, py, pz;
            u32 f;

            p = strip_pt(t, cur);
            q = strip_pt(t, nx);
            d[0].v = PPC_FADDS(PPC_FSUBS(TX_F(p, 0x0), TX_F(q, 0x0)), lbl_8027B0AC.v);
            d[1].v = PPC_FSUBS(TX_F(p, 0x4), TX_F(q, 0x4));
            d[2].v = PPC_FSUBS(TX_F(p, 0x8), TX_F(q, 0x8));
            strip_norm(e, d);
            strip_cross(d, e, v);
            d[0].v = PPC_FADDS(d[0].v, lbl_8027B0AC.v);
            strip_norm(m, d);
            w = PPC_FMULS(h, PPC_FMADDS(PPC_FSUBS(lbl_8027B0A0.v, TX_F(t, 0x78)), u, TX_F(t, 0x78)));
            p = strip_pt(t, cur);
            px = PPC_FADDS(PPC_FMULS(m[0].v, w), TX_F(p, 0x0));
            py = PPC_FADDS(PPC_FMULS(m[1].v, w), TX_F(p, 0x4));
            pz = PPC_FADDS(PPC_FMULS(m[2].v, w), TX_F(p, 0x8));
            f = TX_W(t, 0x4);
            if (f & 0x200000) {
                a0 = PPC_FCTIWZ(PPC_FMULS((f32)TX_B(t, 0x4F), TX_F(t, 0x7C)));
                a1 = PPC_FCTIWZ(PPC_FMULS((f32)TX_B(t, 0x53), TX_F(t, 0x7C)));
            } else if (f & 0x800000) {
                f32 ca = (f32)TX_B(t, 0x4F), cb = (f32)TX_B(t, 0x53);

                a0 = PPC_FCTIWZ(PPC_FMULS(TX_F(t, 0x7C), PPC_FNMSUBS(ca, u, ca)));
                a1 = PPC_FCTIWZ(PPC_FMULS(TX_F(t, 0x7C), PPC_FNMSUBS(cb, u, cb)));
            } else {
                a0 = PPC_FCTIWZ(PPC_FMULS(TX_F(t, 0x7C), PPC_FMULS((f32)TX_B(t, 0x4F), u)));
                a1 = PPC_FCTIWZ(PPC_FMULS(TX_F(t, 0x7C), PPC_FMULS((f32)TX_B(t, 0x53), u)));
            }
            if (DP(gu32, TX_W(t, 0x40) + ((u32)nx << 2))->v != 0) {
                a1 = 0;
                a0 = 0;
            }
            strip_vtx(px, py, pz, t, 0x50, (u8)a1);
            tx_st(t, &cam, px, py, pz, s0, t0);
            p = strip_pt(t, cur);
            strip_vtx(TX_F(p, 0x0), TX_F(p, 0x4), TX_F(p, 0x8), t, 0x4C, (u8)a0);
            tx_st(t, &cam, TX_F(p, 0x0), TX_F(p, 0x4), TX_F(p, 0x8), s0, t0);
            cur = nx;
        }
        /* remate: el borde con color (0, 0, 0, 0) y el punto con el color A */
        {
            f32 ex, ey, ez;

            p = strip_pt(t, cur);
            ex = PPC_FADDS(PPC_FMULS(m[0].v, h), TX_F(p, 0x0));
            ey = PPC_FADDS(PPC_FMULS(m[1].v, h), TX_F(p, 0x4));
            ez = PPC_FADDS(PPC_FMULS(m[2].v, h), TX_F(p, 0x8));
            a0 = PPC_FCTIWZ(PPC_FMULS((f32)TX_B(t, 0x4F), TX_F(t, 0x7C)));
            a1 = PPC_FCTIWZ(PPC_FMULS((f32)TX_B(t, 0x53), TX_F(t, 0x7C)));
            strip_fifo_f32(ex);
            strip_fifo_f32(ey);
            strip_fifo_f32(ez);
            strip_fifo_u8(0);
            strip_fifo_u8(0);
            strip_fifo_u8(0);
            strip_fifo_u8(0);
            tx_st(t, &cam, ex, ey, ez, s0, t0);
            p = strip_pt(t, cur);
            strip_vtx(TX_F(p, 0x0), TX_F(p, 0x4), TX_F(p, 0x8), t, 0x4C, (u8)a0);
            tx_st(t, &cam, TX_F(p, 0x0), TX_F(p, 0x4), TX_F(p, 0x8), s0, t0);
        }
        cur = (TX_H(t, 0x62) == TX_H(t, 0x60)) ? PPC_MODW(TX_H(t, 0x64) + 1, TX_H(t, 0x60)) : 0;
    }
    if (DP(gu32, TX_W(t, 0x40) + ((u32)TX_H(t, 0x64) << 2))->v == 0 && !(TX_W(t, 0x4) & 0x800000)) {
        fn_80145BB4(t, dir, a0, a1);
    }
}
#undef TX_W
#undef TX_H
#undef TX_F
#undef TX_B
#endif
