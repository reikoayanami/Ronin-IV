/* RKO (27/09/26 15:34) — T5.38: trozo de displayfunc.c de HSD (0x801BFF2C-0x801C1394, G4NJDA; decomp propio desde el asm de GNT4): lista Z de objetos translúcidos (ordenar, dibujar, vaciar), modo de orden Z y funciones de dibujo de JObj/DObj. En el DOL, su asm original; en el port, C de lo que no toca GX. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_CObjGetCurrent();
void HSD_DObjSetCurrent();
void HSD_JObjSetCurrent();
void HSD_JObjSetupMatrixSub();
void HSD_LObjSetupSpecularInit();
void HSD_MtxAlloc();
void HSD_MtxFree();
void HSD_MtxInverseConcat();
void HSD_ObjAlloc();
void HSD_ObjFree();
void HSD_PObjClearMtxMark();
void HSD_Panic();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXInverse();
void PSMTXRotRad();
void PSMTXScale();
void PSQUATScale();
void PSVECCrossProduct();
void PSVECMag();
void PSVECNormalize();
void __assert();
void _restgpr_27();
void _savegpr_27();
extern u8 lbl_802058F0[];
extern u8 lbl_8021A460[];
extern u8 lbl_8021A470[];
extern u8 lbl_8024B168[];
extern u8 lbl_80276D40[4];
extern u8 lbl_80276D44[4];
extern u8 lbl_80276D48[4];
extern u8 lbl_80276D4C[5];
extern u8 lbl_80276D54[2];
extern u8 lbl_80276D58[7];
extern u8 lbl_802779B0[4];
extern u8 lbl_802779B4[4];
extern u8 lbl_802779B8[4];
extern u8 lbl_802779BC[4];
extern u8 lbl_802779C0[4];
extern u8 lbl_802779C4[4];
extern u8 lbl_802779C8[4];
extern u8 lbl_802779CC[4];
extern const gf32 lbl_8027C078;
extern const gf32 lbl_8027C07C;
extern const gf32 lbl_8027C080;
extern const gf64 lbl_8027C088;
extern const gf64 lbl_8027C090;
extern const gf64 lbl_8027C098;
void memset();
void mkVBillBoardMtx();
void mkHBillBoardMtx();
void mkBillBoardMtx();
void mkRBillBoardMtx();
void HSD_JObjMakePositionMtx();
void _HSD_mkEnvelopeModelNodeMtx();
void HSD_JObjDispSub();
void HSD_JObjDispDObj();
void zlist_sort();
void _HSD_ZListSort();
void _HSD_ZListDisp();
void _HSD_ZListClear();
void HSD_SetZSortMode();
void HSD_JObjDisp();
void HSD_JObjSetSPtclCallback();

asm void mkVBillBoardMtx() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stfd f30, 0x70(r1)
    psq_st f30, 0x78(r1), 0, 0
    stw r31, 0x6c(r1)
    stw r30, 0x68(r1)
    stw r29, 0x64(r1)
    mr r30, r4
    mr r29, r3
    lfs f0, 0xc(r4)
    mr r31, r5
    addi r3, r1, 0x34
    stfs f0, 0x4c(r1)
    lfs f0, 0x1c(r4)
    stfs f0, 0x50(r1)
    lfs f0, 0x2c(r4)
    stfs f0, 0x54(r1)
    lfs f0, 0x4(r4)
    stfs f0, 0x34(r1)
    lfs f0, 0x14(r4)
    stfs f0, 0x38(r1)
    lfs f0, 0x24(r4)
    stfs f0, 0x3c(r1)
    bl PSVECMag
    lfs f2, lbl_8027C07C(r2)
    addi r3, r1, 0x34
    lfs f0, lbl_8027C078(r2)
    addi r4, r1, 0x1c
    fadds f1, f2, f1
    fdivs f1, f0, f1
    bl PSQUATScale
    lfs f1, 0x10(r30)
    lfs f0, 0x0(r30)
    fmuls f2, f1, f1
    lfs f3, 0x20(r30)
    fmuls f1, f0, f0
    lfs f0, lbl_8027C080(r2)
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f31, f3, f1
    fcmpo cr0, f31, f0
    ble lbl_801C002C
    frsqrte f1, f31
    lfd f3, lbl_8027C088(r2)
    lfd f2, lbl_8027C090(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f0, f1, f0
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f31, 0xc(r1)
lbl_801C002C:
    lfs f1, 0x18(r30)
    lfs f0, 0x8(r30)
    fmuls f2, f1, f1
    lfs f3, 0x28(r30)
    fmuls f1, f0, f0
    lfs f0, lbl_8027C080(r2)
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f30, f3, f1
    fcmpo cr0, f30, f0
    ble lbl_801C00A4
    frsqrte f1, f30
    lfd f3, lbl_8027C088(r2)
    lfd f2, lbl_8027C090(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f30, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f30, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f30, f0, f2
    fmul f0, f1, f0
    fmul f0, f30, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f30, 0x8(r1)
lbl_801C00A4:
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_801C00E8
    addi r3, r1, 0x4c
    bl PSVECMag
    lfs f2, lbl_8027C07C(r2)
    addi r3, r1, 0x4c
    lfs f0, lbl_8027C098(r2)
    addi r4, r1, 0x28
    fadds f1, f2, f1
    fdivs f1, f0, f1
    bl PSQUATScale
    addi r3, r1, 0x1c
    addi r4, r1, 0x28
    addi r5, r1, 0x40
    bl PSVECCrossProduct
    b lbl_801C0118
lbl_801C00E8:
    lis r4, lbl_802058F0@ha
    addi r3, r1, 0x1c
    addi r8, r4, lbl_802058F0@l
    addi r4, r1, 0x10
    lwz r7, 0x0(r8)
    addi r5, r1, 0x40
    lwz r6, 0x4(r8)
    lwz r0, 0x8(r8)
    stw r7, 0x10(r1)
    stw r6, 0x14(r1)
    stw r0, 0x18(r1)
    bl PSVECCrossProduct
lbl_801C0118:
    addi r3, r1, 0x40
    bl PSVECMag
    lfs f0, lbl_8027C07C(r2)
    fcmpo cr0, f1, f0
    blt lbl_801C01D0
    fdivs f31, f31, f1
    addi r3, r1, 0x40
    addi r4, r1, 0x1c
    addi r5, r1, 0x28
    bl PSVECCrossProduct
    addi r3, r1, 0x28
    bl PSVECMag
    lfs f0, 0x40(r1)
    lfs f2, lbl_8027C07C(r2)
    fmuls f0, f31, f0
    fadds f1, f2, f1
    stfs f0, 0x0(r31)
    fdivs f1, f30, f1
    lfs f0, 0x44(r1)
    fmuls f0, f31, f0
    stfs f0, 0x10(r31)
    lfs f0, 0x48(r1)
    fmuls f0, f31, f0
    stfs f0, 0x20(r31)
    lfs f0, 0x34(r1)
    stfs f0, 0x4(r31)
    lfs f0, 0x38(r1)
    stfs f0, 0x14(r31)
    lfs f0, 0x3c(r1)
    stfs f0, 0x24(r31)
    lfs f0, 0x28(r1)
    fmuls f0, f1, f0
    stfs f0, 0x8(r31)
    lfs f0, 0x2c(r1)
    fmuls f0, f1, f0
    stfs f0, 0x18(r31)
    lfs f0, 0x30(r1)
    fmuls f0, f1, f0
    stfs f0, 0x28(r31)
    lfs f0, 0x4c(r1)
    stfs f0, 0xc(r31)
    lfs f0, 0x50(r1)
    stfs f0, 0x1c(r31)
    lfs f0, 0x54(r1)
    stfs f0, 0x2c(r31)
    b lbl_801C01DC
lbl_801C01D0:
    mr r3, r30
    mr r4, r31
    bl PSMTXCopy
lbl_801C01DC:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    lwz r31, 0x6c(r1)
    lwz r30, 0x68(r1)
    lwz r0, 0x94(r1)
    lwz r29, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void mkHBillBoardMtx() {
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
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    mr r30, r4
    mr r29, r3
    lfs f29, 0xc(r4)
    mr r31, r5
    lfs f28, 0x1c(r4)
    addi r3, r1, 0x38
    lfs f27, 0x2c(r4)
    lfs f0, 0x0(r4)
    stfs f0, 0x38(r1)
    lfs f0, 0x10(r4)
    stfs f0, 0x3c(r1)
    lfs f0, 0x20(r4)
    stfs f0, 0x40(r1)
    bl PSVECMag
    lfs f2, lbl_8027C07C(r2)
    addi r3, r1, 0x38
    lfs f0, lbl_8027C078(r2)
    addi r4, r1, 0x14
    fadds f1, f2, f1
    fdivs f1, f0, f1
    bl PSQUATScale
    lfs f1, 0x14(r30)
    lfs f0, 0x4(r30)
    fmuls f2, f1, f1
    lfs f3, 0x24(r30)
    fmuls f1, f0, f0
    lfs f0, lbl_8027C080(r2)
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f31, f3, f1
    fcmpo cr0, f31, f0
    ble lbl_801C0314
    frsqrte f1, f31
    lfd f3, lbl_8027C088(r2)
    lfd f2, lbl_8027C090(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f0, f1, f0
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f31, 0xc(r1)
lbl_801C0314:
    lfs f1, 0x18(r30)
    lfs f0, 0x8(r30)
    fmuls f2, f1, f1
    lfs f3, 0x28(r30)
    fmuls f1, f0, f0
    lfs f0, lbl_8027C080(r2)
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f30, f3, f1
    fcmpo cr0, f30, f0
    ble lbl_801C038C
    frsqrte f1, f30
    lfd f3, lbl_8027C088(r2)
    lfd f2, lbl_8027C090(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f30, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f30, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f30, f0, f2
    fmul f0, f1, f0
    fmul f0, f30, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f30, 0x8(r1)
lbl_801C038C:
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_801C042C
    fmuls f1, f27, f27
    lfs f0, lbl_8027C080(r2)
    fmadds f4, f29, f29, f1
    fcmpo cr0, f4, f0
    ble lbl_801C03F8
    frsqrte f1, f4
    lfd f3, lbl_8027C088(r2)
    lfd f2, lbl_8027C090(r2)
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
    stfs f0, 0x10(r1)
    lfs f4, 0x10(r1)
lbl_801C03F8:
    lfs f0, lbl_8027C07C(r2)
    addi r3, r1, 0x2c
    fneg f2, f28
    mr r4, r3
    fadds f1, f0, f4
    fdivs f0, f2, f1
    stfs f1, 0x30(r1)
    fmuls f1, f29, f0
    fmuls f0, f27, f0
    stfs f1, 0x2c(r1)
    stfs f0, 0x34(r1)
    bl PSVECNormalize
    b lbl_801C0440
lbl_801C042C:
    lfs f1, lbl_8027C080(r2)
    lfs f0, lbl_8027C078(r2)
    stfs f1, 0x2c(r1)
    stfs f0, 0x30(r1)
    stfs f1, 0x34(r1)
lbl_801C0440:
    addi r3, r1, 0x14
    addi r4, r1, 0x2c
    addi r5, r1, 0x20
    bl PSVECCrossProduct
    addi r3, r1, 0x20
    bl PSVECMag
    lfs f0, lbl_8027C07C(r2)
    fcmpo cr0, f1, f0
    blt lbl_801C04FC
    fdivs f30, f30, f1
    addi r3, r1, 0x20
    addi r4, r1, 0x14
    addi r5, r1, 0x2c
    bl PSVECCrossProduct
    addi r3, r1, 0x2c
    bl PSVECMag
    lfs f2, lbl_8027C07C(r2)
    lfs f0, 0x38(r1)
    fadds f1, f2, f1
    stfs f0, 0x0(r31)
    fdivs f1, f31, f1
    lfs f0, 0x3c(r1)
    stfs f0, 0x10(r31)
    lfs f0, 0x40(r1)
    stfs f0, 0x20(r31)
    lfs f0, 0x2c(r1)
    fmuls f0, f1, f0
    stfs f0, 0x4(r31)
    lfs f0, 0x30(r1)
    fmuls f0, f1, f0
    stfs f0, 0x14(r31)
    lfs f0, 0x34(r1)
    fmuls f0, f1, f0
    stfs f0, 0x24(r31)
    lfs f0, 0x20(r1)
    fmuls f0, f30, f0
    stfs f0, 0x8(r31)
    lfs f0, 0x24(r1)
    fmuls f0, f30, f0
    stfs f0, 0x18(r31)
    lfs f0, 0x28(r1)
    fmuls f0, f30, f0
    stfs f0, 0x28(r31)
    stfs f29, 0xc(r31)
    stfs f28, 0x1c(r31)
    stfs f27, 0x2c(r31)
    b lbl_801C0508
lbl_801C04FC:
    mr r3, r30
    mr r4, r31
    bl PSMTXCopy
lbl_801C0508:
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
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r0, 0xb4(r1)
    lwz r29, 0x54(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void mkBillBoardMtx() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stfd f30, 0x70(r1)
    psq_st f30, 0x78(r1), 0, 0
    stfd f29, 0x60(r1)
    psq_st f29, 0x68(r1), 0, 0
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    mr r30, r4
    lfs f0, lbl_8027C080(r2)
    lfs f2, 0x10(r4)
    mr r29, r3
    lfs f1, 0x0(r4)
    mr r31, r5
    fmuls f2, f2, f2
    lfs f3, 0x20(r4)
    fmuls f1, f1, f1
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f31, f3, f1
    fcmpo cr0, f31, f0
    ble lbl_801C0600
    frsqrte f1, f31
    lfd f3, lbl_8027C088(r2)
    lfd f2, lbl_8027C090(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f0, f1, f0
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f31, 0xc(r1)
lbl_801C0600:
    lfs f1, 0x18(r30)
    lfs f0, 0x8(r30)
    fmuls f2, f1, f1
    lfs f3, 0x28(r30)
    fmuls f1, f0, f0
    lfs f0, lbl_8027C080(r2)
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f30, f3, f1
    fcmpo cr0, f30, f0
    ble lbl_801C0678
    frsqrte f1, f30
    lfd f3, lbl_8027C088(r2)
    lfd f2, lbl_8027C090(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f30, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f30, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f30, f0, f2
    fmul f0, f1, f0
    fmul f0, f30, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f30, 0x8(r1)
lbl_801C0678:
    lfs f0, 0x4(r30)
    addi r3, r1, 0x2c
    stfs f0, 0x2c(r1)
    lfs f0, 0x14(r30)
    stfs f0, 0x30(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0x34(r1)
    bl PSVECMag
    lfs f0, 0xc(r30)
    fmr f29, f1
    stfs f0, 0x14(r1)
    lfs f0, 0x1c(r30)
    stfs f0, 0x18(r1)
    lfs f0, 0x2c(r30)
    stfs f0, 0x1c(r1)
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_801C06E8
    addi r3, r1, 0x14
    bl PSVECMag
    lfs f2, lbl_8027C07C(r2)
    addi r3, r1, 0x14
    lfs f0, lbl_8027C098(r2)
    addi r4, r1, 0x20
    fadds f1, f2, f1
    fdivs f1, f0, f1
    bl PSQUATScale
    b lbl_801C06FC
lbl_801C06E8:
    lfs f1, lbl_8027C080(r2)
    lfs f0, lbl_8027C078(r2)
    stfs f1, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_801C06FC:
    lfs f0, lbl_8027C07C(r2)
    addi r3, r1, 0x2c
    lfs f1, lbl_8027C078(r2)
    mr r4, r3
    fadds f0, f0, f29
    fdivs f1, f1, f0
    bl PSQUATScale
    addi r3, r1, 0x2c
    addi r4, r1, 0x20
    addi r5, r1, 0x38
    bl PSVECCrossProduct
    addi r3, r1, 0x38
    bl PSVECMag
    lfs f0, lbl_8027C07C(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801C076C
    fdivs f31, f31, f1
    addi r3, r1, 0x20
    addi r4, r1, 0x38
    addi r5, r1, 0x2c
    bl PSVECCrossProduct
    addi r3, r1, 0x2c
    bl PSVECMag
    lfs f0, lbl_8027C07C(r2)
    fadds f0, f0, f1
    fdivs f29, f29, f0
    b lbl_801C082C
lbl_801C076C:
    lfs f0, 0x20(r1)
    lfs f1, 0x28(r1)
    fmuls f2, f0, f0
    lfs f0, lbl_8027C080(r2)
    fmuls f1, f1, f1
    fadds f4, f2, f1
    fcmpo cr0, f4, f0
    ble lbl_801C07D8
    frsqrte f1, f4
    lfd f3, lbl_8027C088(r2)
    lfd f2, lbl_8027C090(r2)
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
    stfs f0, 0x10(r1)
    lfs f4, 0x10(r1)
lbl_801C07D8:
    lfs f1, lbl_8027C07C(r2)
    addi r3, r1, 0x2c
    lfs f0, 0x24(r1)
    addi r4, r1, 0x20
    fadds f2, f1, f4
    lfs f1, 0x20(r1)
    fneg f3, f0
    lfs f0, 0x28(r1)
    addi r5, r1, 0x38
    stfs f2, 0x30(r1)
    fdivs f2, f3, f2
    fmuls f1, f1, f2
    fmuls f0, f0, f2
    stfs f1, 0x2c(r1)
    stfs f0, 0x34(r1)
    bl PSVECCrossProduct
    addi r3, r1, 0x38
    bl PSVECMag
    lfs f0, lbl_8027C07C(r2)
    fadds f0, f0, f1
    fdivs f31, f31, f0
lbl_801C082C:
    lfs f0, 0x38(r1)
    fmuls f0, f31, f0
    stfs f0, 0x0(r31)
    lfs f0, 0x3c(r1)
    fmuls f0, f31, f0
    stfs f0, 0x10(r31)
    lfs f0, 0x40(r1)
    fmuls f0, f31, f0
    stfs f0, 0x20(r31)
    lfs f0, 0x2c(r1)
    fmuls f0, f29, f0
    stfs f0, 0x4(r31)
    lfs f0, 0x30(r1)
    fmuls f0, f29, f0
    stfs f0, 0x14(r31)
    lfs f0, 0x34(r1)
    fmuls f0, f29, f0
    stfs f0, 0x24(r31)
    lfs f0, 0x20(r1)
    fmuls f0, f30, f0
    stfs f0, 0x8(r31)
    lfs f0, 0x24(r1)
    fmuls f0, f30, f0
    stfs f0, 0x18(r31)
    lfs f0, 0x28(r1)
    fmuls f0, f30, f0
    stfs f0, 0x28(r31)
    lfs f0, 0x14(r1)
    stfs f0, 0xc(r31)
    lfs f0, 0x18(r1)
    stfs f0, 0x1c(r31)
    lfs f0, 0x1c(r1)
    stfs f0, 0x2c(r31)
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    psq_l f29, 0x68(r1), 0, 0
    lfd f29, 0x60(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r0, 0x94(r1)
    lwz r29, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void mkRBillBoardMtx() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    lfs f0, lbl_8027C080(r2)
    stw r0, 0x94(r1)
    stw r31, 0x8c(r1)
    mr r31, r5
    stw r30, 0x88(r1)
    mr r30, r4
    stw r29, 0x84(r1)
    mr r29, r3
    lfs f2, 0x10(r4)
    lfs f1, 0x0(r4)
    fmuls f2, f2, f2
    lfs f3, 0x20(r4)
    fmuls f1, f1, f1
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f1, f3, f1
    fcmpo cr0, f1, f0
    ble lbl_801C0980
    frsqrte f2, f1
    lfd f4, lbl_8027C088(r2)
    lfd f3, lbl_8027C090(r2)
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f0, f2, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x10(r1)
    lfs f1, 0x10(r1)
lbl_801C0980:
    lfs f2, 0x14(r30)
    lfs f0, 0x4(r30)
    fmuls f3, f2, f2
    lfs f4, 0x24(r30)
    fmuls f2, f0, f0
    lfs f0, lbl_8027C080(r2)
    fmuls f4, f4, f4
    fadds f2, f3, f2
    fadds f2, f4, f2
    fcmpo cr0, f2, f0
    ble lbl_801C09F8
    frsqrte f3, f2
    lfd f5, lbl_8027C088(r2)
    lfd f4, lbl_8027C090(r2)
    fmul f0, f3, f3
    fmul f3, f5, f3
    fnmsub f0, f2, f0, f4
    fmul f3, f3, f0
    fmul f0, f3, f3
    fmul f3, f5, f3
    fnmsub f0, f2, f0, f4
    fmul f3, f3, f0
    fmul f0, f3, f3
    fmul f3, f5, f3
    fnmsub f0, f2, f0, f4
    fmul f0, f3, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f2, 0xc(r1)
lbl_801C09F8:
    lfs f3, 0x18(r30)
    lfs f0, 0x8(r30)
    fmuls f4, f3, f3
    lfs f5, 0x28(r30)
    fmuls f3, f0, f0
    lfs f0, lbl_8027C080(r2)
    fmuls f5, f5, f5
    fadds f3, f4, f3
    fadds f3, f5, f3
    fcmpo cr0, f3, f0
    ble lbl_801C0A70
    frsqrte f4, f3
    lfd f6, lbl_8027C088(r2)
    lfd f5, lbl_8027C090(r2)
    fmul f0, f4, f4
    fmul f4, f6, f4
    fnmsub f0, f3, f0, f5
    fmul f4, f4, f0
    fmul f0, f4, f4
    fmul f4, f6, f4
    fnmsub f0, f3, f0, f5
    fmul f4, f4, f0
    fmul f0, f4, f4
    fmul f4, f6, f4
    fnmsub f0, f3, f0, f5
    fmul f0, f4, f0
    fmul f0, f3, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f3, 0x8(r1)
lbl_801C0A70:
    addi r3, r1, 0x14
    bl PSMTXScale
    lfs f1, 0x24(r29)
    addi r3, r1, 0x44
    li r4, 0x7a
    bl PSMTXRotRad
    lfs f0, 0xc(r30)
    mr r5, r31
    addi r3, r1, 0x44
    addi r4, r1, 0x14
    stfs f0, 0x50(r1)
    lfs f0, 0x1c(r30)
    stfs f0, 0x60(r1)
    lfs f0, 0x2c(r30)
    stfs f0, 0x70(r1)
    bl PSMTXConcat
    lwz r0, 0x94(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    lwz r29, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void HSD_JObjMakePositionMtx() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r5
    stw r30, 0x38(r1)
    mr r30, r3
    lwz r0, 0x14(r3)
    rlwinm. r0, r0, 0, 20, 22
    beq lbl_801C0BA8
    mr r3, r4
    addi r4, r30, 0x44
    addi r5, r1, 0x8
    bl PSMTXConcat
    lwz r0, 0x14(r30)
    rlwinm r0, r0, 0, 20, 22
    cmpwi r0, 0x600
    beq lbl_801C0B64
    bge lbl_801C0B30
    cmpwi r0, 0x400
    beq lbl_801C0B50
    bge lbl_801C0B8C
    cmpwi r0, 0x200
    beq lbl_801C0B3C
    b lbl_801C0B8C
lbl_801C0B30:
    cmpwi r0, 0x800
    beq lbl_801C0B78
    b lbl_801C0B8C
lbl_801C0B3C:
    mr r3, r30
    mr r5, r31
    addi r4, r1, 0x8
    bl mkBillBoardMtx
    b lbl_801C0BB4
lbl_801C0B50:
    mr r3, r30
    mr r5, r31
    addi r4, r1, 0x8
    bl mkVBillBoardMtx
    b lbl_801C0BB4
lbl_801C0B64:
    mr r3, r30
    mr r5, r31
    addi r4, r1, 0x8
    bl mkHBillBoardMtx
    b lbl_801C0BB4
lbl_801C0B78:
    mr r3, r30
    mr r5, r31
    addi r4, r1, 0x8
    bl mkRBillBoardMtx
    b lbl_801C0BB4
lbl_801C0B8C:
    lis r3, lbl_8021A460@ha
    lis r5, lbl_8021A470@ha
    addi r3, r3, lbl_8021A460@l
    li r4, 0x170
    addi r5, r5, lbl_8021A470@l
    bl HSD_Panic
    b lbl_801C0BB4
lbl_801C0BA8:
    mr r3, r4
    addi r4, r30, 0x44
    bl PSMTXConcat
lbl_801C0BB4:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void _HSD_mkEnvelopeModelNodeMtx() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    mr r30, r4
    stw r29, 0x44(r1)
    mr r29, r3
    lwz r0, 0x14(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_801C0C00
    li r3, 0x0
    b lbl_801C0CBC
lbl_801C0C00:
    cmplwi r29, 0x0
    mr r31, r29
    bne lbl_801C0C38
    lis r3, lbl_8021A460@ha
    li r4, 0x184
    addi r3, r3, lbl_8021A460@l
    la r5, lbl_80276D4C(r13)
    bl __assert
    b lbl_801C0C38
lbl_801C0C24:
    lwz r0, 0x14(r31)
    clrlwi. r0, r0, 30
    beq lbl_801C0C34
    b lbl_801C0C44
lbl_801C0C34:
    lwz r31, 0xc(r31)
lbl_801C0C38:
    cmplwi r31, 0x0
    bne lbl_801C0C24
    li r31, 0x0
lbl_801C0C44:
    cmplwi r31, 0x0
    bne lbl_801C0C60
    lis r3, lbl_8021A460@ha
    li r4, 0x1d4
    addi r3, r3, lbl_8021A460@l
    la r5, lbl_80276D54(r13)
    bl __assert
lbl_801C0C60:
    cmplw r31, r29
    bne lbl_801C0C78
    lwz r3, 0x78(r31)
    mr r4, r30
    bl PSMTXInverse
    b lbl_801C0CB8
lbl_801C0C78:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_801C0C98
    mr r5, r30
    addi r3, r31, 0x44
    addi r4, r29, 0x44
    bl HSD_MtxInverseConcat
    b lbl_801C0CB8
lbl_801C0C98:
    lwz r4, 0x78(r31)
    addi r3, r31, 0x44
    addi r5, r1, 0x8
    bl PSMTXConcat
    mr r5, r30
    addi r3, r1, 0x8
    addi r4, r29, 0x44
    bl HSD_MtxInverseConcat
lbl_801C0CB8:
    mr r3, r30
lbl_801C0CBC:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void HSD_JObjDispSub() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr r31, r3
    mr r27, r4
    mr r28, r5
    mr r30, r6
    mr r29, r7
    bl HSD_JObjSetCurrent
    rlwinm. r0, r29, 0, 5, 5
    slwi r30, r30, 1
    bne lbl_801C0D24
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_801C0D24
    mr r3, r28
    bl HSD_LObjSetupSpecularInit
lbl_801C0D24:
    li r3, 0x0
    li r4, 0x0
    bl HSD_PObjClearMtxMark
    lwz r31, 0x18(r31)
    b lbl_801C0D78
lbl_801C0D38:
    lwz r3, 0x14(r31)
    clrlwi. r0, r3, 31
    bne lbl_801C0D74
    and. r0, r3, r30
    beq lbl_801C0D74
    mr r3, r31
    bl HSD_DObjSetCurrent
    lwz r6, 0x0(r31)
    mr r3, r31
    mr r4, r27
    mr r5, r28
    lwz r12, 0x3c(r6)
    mr r6, r29
    mtctr r12
    bctrl
lbl_801C0D74:
    lwz r31, 0x4(r31)
lbl_801C0D78:
    cmplwi r31, 0x0
    bne lbl_801C0D38
    li r3, 0x0
    bl HSD_DObjSetCurrent
    li r3, 0x0
    bl HSD_JObjSetCurrent
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_JObjDispDObj() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    addi r11, r1, 0x50
    bl _savegpr_27
    mr r28, r3
    lwz r3, 0x14(r3)
    mr r29, r4
    mr r30, r6
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_801C0F98
    slwi r0, r5, 18
    and. r31, r3, r0
    beq lbl_801C0F98
    cmplwi r28, 0x0
    beq lbl_801C0E28
    bne lbl_801C0DFC
    la r3, lbl_80276D58(r13)
    li r4, 0x25d
    la r5, lbl_80276D4C(r13)
    bl __assert
lbl_801C0DFC:
    lwz r4, 0x14(r28)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801C0E18
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801C0E18
    li r3, 0x1
lbl_801C0E18:
    cmpwi r3, 0x0
    beq lbl_801C0E28
    mr r3, r28
    bl HSD_JObjSetupMatrixSub
lbl_801C0E28:
    cmplwi r29, 0x0
    bne lbl_801C0E38
    bl HSD_CObjGetCurrent
    addi r29, r3, 0x54
lbl_801C0E38:
    lwz r6, 0x0(r28)
    mr r3, r28
    mr r4, r29
    addi r5, r1, 0x8
    lwz r12, 0x44(r6)
    mtctr r12
    bctrl
    rlwinm. r0, r31, 0, 13, 13
    beq lbl_801C0E80
    lwz r5, 0x0(r28)
    mr r3, r28
    mr r4, r29
    mr r7, r30
    lwz r12, 0x48(r5)
    addi r5, r1, 0x8
    li r6, 0x1
    mtctr r12
    bctrl
lbl_801C0E80:
    lwz r0, lbl_802779B4(r13)
    cmpwi r0, 0x0
    bne lbl_801C0EE8
    rlwinm. r0, r31, 0, 11, 11
    beq lbl_801C0EB8
    lwz r5, 0x0(r28)
    mr r3, r28
    mr r4, r29
    mr r7, r30
    lwz r12, 0x48(r5)
    addi r5, r1, 0x8
    li r6, 0x4
    mtctr r12
    bctrl
lbl_801C0EB8:
    rlwinm. r0, r31, 0, 12, 12
    beq lbl_801C0F98
    lwz r5, 0x0(r28)
    mr r3, r28
    mr r4, r29
    mr r7, r30
    lwz r12, 0x48(r5)
    addi r5, r1, 0x8
    li r6, 0x2
    mtctr r12
    bctrl
    b lbl_801C0F98
lbl_801C0EE8:
    rlwinm. r0, r31, 0, 11, 12
    beq lbl_801C0F98
    lis r3, lbl_8024B168@ha
    addi r3, r3, lbl_8024B168@l
    bl HSD_ObjAlloc
    mr r27, r3
    li r4, 0x0
    li r5, 0x18
    addi r3, r27, 0x30
    bl memset
    mr r4, r27
    addi r3, r1, 0x8
    bl PSMTXCopy
    cmplwi r29, 0x0
    beq lbl_801C0F38
    bl HSD_MtxAlloc
    stw r3, 0x30(r27)
    mr r3, r29
    lwz r4, 0x30(r27)
    bl PSMTXCopy
lbl_801C0F38:
    stw r28, 0x34(r27)
    rlwinm. r0, r31, 0, 11, 11
    addi r0, r27, 0x44
    stw r30, 0x38(r27)
    lwz r3, lbl_80276D40(r13)
    stw r27, 0x0(r3)
    stw r0, lbl_80276D40(r13)
    beq lbl_801C0F74
    lwz r3, lbl_80276D44(r13)
    addi r0, r27, 0x3c
    stw r27, 0x0(r3)
    lwz r3, lbl_802779C4(r13)
    stw r0, lbl_80276D44(r13)
    addi r0, r3, 0x1
    stw r0, lbl_802779C4(r13)
lbl_801C0F74:
    rlwinm. r0, r31, 0, 12, 12
    beq lbl_801C0F98
    lwz r3, lbl_80276D48(r13)
    addi r0, r27, 0x40
    stw r27, 0x0(r3)
    lwz r3, lbl_802779CC(r13)
    stw r0, lbl_80276D48(r13)
    addi r0, r3, 0x1
    stw r0, lbl_802779CC(r13)
lbl_801C0F98:
    addi r11, r1, 0x50
    bl _restgpr_27
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void zlist_sort() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r4, 0x1
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r3, 0x8(r1)
    bgt lbl_801C0FF0
    cmplwi r3, 0x0
    beq lbl_801C0FE8
    li r0, 0x0
    stwx r0, r3, r31
lbl_801C0FE8:
    lwz r3, 0x8(r1)
    b lbl_801C1100
lbl_801C0FF0:
    srwi r0, r4, 31
    li r6, 0x0
    add r0, r0, r4
    mr r30, r3
    srawi. r5, r0, 1
    subf r29, r5, r4
    ble lbl_801C106C
    cmpwi r5, 0x8
    subi r4, r5, 0x8
    ble lbl_801C1054
    addi r0, r4, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r4, 0x0
    ble lbl_801C1054
lbl_801C102C:
    lwzx r4, r30, r31
    addi r6, r6, 0x8
    lwzx r4, r4, r31
    lwzx r4, r4, r31
    lwzx r4, r4, r31
    lwzx r4, r4, r31
    lwzx r4, r4, r31
    lwzx r4, r4, r31
    lwzx r30, r4, r31
    bdnz lbl_801C102C
lbl_801C1054:
    subf r0, r6, r5
    mtctr r0
    cmpw r6, r5
    bge lbl_801C106C
lbl_801C1064:
    lwzx r30, r30, r31
    bdnz lbl_801C1064
lbl_801C106C:
    mr r4, r5
    mr r5, r31
    bl zlist_sort
    mr r0, r3
    mr r3, r30
    mr r30, r0
    mr r4, r29
    mr r5, r31
    bl zlist_sort
    li r0, 0x0
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    b lbl_801C10D0
lbl_801C10A0:
    lfs f1, 0x2c(r30)
    lfs f0, 0x2c(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801C10C0
    stw r30, 0x0(r4)
    lwzx r30, r30, r31
    b lbl_801C10C8
lbl_801C10C0:
    stw r3, 0x0(r4)
    lwzx r3, r3, r31
lbl_801C10C8:
    lwz r0, 0x0(r4)
    add r4, r0, r31
lbl_801C10D0:
    cmplwi r30, 0x0
    beq lbl_801C10E0
    cmplwi r3, 0x0
    bne lbl_801C10A0
lbl_801C10E0:
    cmplwi r30, 0x0
    beq lbl_801C10F0
    stw r30, 0x0(r4)
    b lbl_801C10FC
lbl_801C10F0:
    cmplwi r3, 0x0
    beq lbl_801C10FC
    stw r3, 0x0(r4)
lbl_801C10FC:
    lwz r3, 0x8(r1)
lbl_801C1100:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void _HSD_ZListSort() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_802779B8(r13)
    cmpwi r0, 0x0
    beq lbl_801C115C
    lwz r3, lbl_802779C0(r13)
    li r5, 0x3c
    lwz r4, lbl_802779C4(r13)
    bl zlist_sort
    stw r3, lbl_802779C0(r13)
    li r5, 0x40
    lwz r3, lbl_802779C8(r13)
    lwz r4, lbl_802779CC(r13)
    bl zlist_sort
    stw r3, lbl_802779C8(r13)
lbl_801C115C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _HSD_ZListDisp() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    bl HSD_CObjGetCurrent
    lwz r30, lbl_802779C0(r13)
    addi r31, r3, 0x54
    b lbl_801C11C8
lbl_801C1190:
    lwz r4, 0x30(r30)
    cmplwi r4, 0x0
    beq lbl_801C11A0
    b lbl_801C11A4
lbl_801C11A0:
    mr r4, r31
lbl_801C11A4:
    lwz r3, 0x34(r30)
    mr r5, r30
    lwz r7, 0x38(r30)
    li r6, 0x4
    lwz r8, 0x0(r3)
    lwz r12, 0x48(r8)
    mtctr r12
    bctrl
    lwz r30, 0x3c(r30)
lbl_801C11C8:
    cmplwi r30, 0x0
    bne lbl_801C1190
    lwz r30, lbl_802779C8(r13)
    b lbl_801C1210
lbl_801C11D8:
    lwz r4, 0x30(r30)
    cmplwi r4, 0x0
    beq lbl_801C11E8
    b lbl_801C11EC
lbl_801C11E8:
    mr r4, r31
lbl_801C11EC:
    lwz r3, 0x34(r30)
    mr r5, r30
    lwz r7, 0x38(r30)
    li r6, 0x2
    lwz r8, 0x0(r3)
    lwz r12, 0x48(r8)
    mtctr r12
    bctrl
    lwz r30, 0x40(r30)
lbl_801C1210:
    cmplwi r30, 0x0
    bne lbl_801C11D8
    bl _HSD_ZListClear
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _HSD_ZListClear() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8024B168@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_8024B168@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lwz r30, lbl_802779BC(r13)
    b lbl_801C1280
lbl_801C125C:
    lwz r3, 0x30(r30)
    lwz r29, 0x44(r30)
    cmplwi r3, 0x0
    beq lbl_801C1270
    bl HSD_MtxFree
lbl_801C1270:
    mr r3, r31
    mr r4, r30
    bl HSD_ObjFree
    mr r30, r29
lbl_801C1280:
    cmplwi r30, 0x0
    bne lbl_801C125C
    li r5, 0x0
    la r4, lbl_802779BC(r13)
    la r3, lbl_802779C0(r13)
    la r0, lbl_802779C8(r13)
    stw r5, lbl_802779BC(r13)
    stw r4, lbl_80276D40(r13)
    stw r5, lbl_802779C0(r13)
    stw r3, lbl_80276D44(r13)
    stw r5, lbl_802779C4(r13)
    stw r5, lbl_802779C8(r13)
    stw r0, lbl_80276D48(r13)
    stw r5, lbl_802779CC(r13)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_SetZSortMode() {
    nofralloc
    stw r3, lbl_802779B4(r13)
    stw r4, lbl_802779B8(r13)
    blr
}

asm void HSD_JObjDisp() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_801C1374
    lwz r7, 0x14(r30)
    andi. r0, r7, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801C1318
    bl HSD_JObjDispDObj
    b lbl_801C1374
lbl_801C1318:
    rlwinm. r0, r7, 0, 26, 26
    beq lbl_801C1374
    lwz r0, lbl_802779B0(r13)
    cmplwi r0, 0x0
    beq lbl_801C1374
    lwz r31, 0x18(r30)
    b lbl_801C136C
lbl_801C1334:
    lwz r3, 0x4(r31)
    clrrwi. r0, r3, 31
    beq lbl_801C135C
    lwz r12, lbl_802779B0(r13)
    mr r6, r30
    clrlwi r4, r3, 26
    extrwi r5, r3, 24, 2
    li r3, 0x0
    mtctr r12
    bctrl
lbl_801C135C:
    lwz r0, 0x4(r31)
    clrlwi r0, r0, 1
    stw r0, 0x4(r31)
    lwz r31, 0x0(r31)
lbl_801C136C:
    cmplwi r31, 0x0
    bne lbl_801C1334
lbl_801C1374:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_JObjSetSPtclCallback() {
    nofralloc
    stw r3, lbl_802779B0(r13)
    blr
}

#else
/* RKO (27/09/26 15:39) — T5.38: C del port de la lista Z (objetos translúcidos que se dibujan al final, ordenados por z) y del modo
 * de orden. Mientras el port no dibuje (F7) las listas quedan vacías; el recorrido y el orden ya son los del juego. */
#include "sysdolphin/objalloc.h"

/* entrada (0x48 B): +0 matriz de modelo (z = +0x2C), +0x30 matriz de vista (0 = la de la cámara), +0x34 DObj,
 * +0x38 modo, +0x3C siguiente (lista 1), +0x40 siguiente (lista 2), +0x44 siguiente (reservadas) */
#define ZE_U32(e, o) (((gu32*)(DP(u8, (e)) + (o)))->v)
#define ZE_Z(e) (((gf32*)(DP(u8, (e)) + 0x2C))->v)

extern HSD_ObjAllocData lbl_8024B168;   /* entradas */
extern gu32 lbl_80276D40, lbl_80276D44, lbl_80276D48;   /* colas (dirección del último enlace) */
extern gs32 lbl_802779B4, lbl_802779B8; /* modo de orden: pedido / activo */
extern gu32 lbl_802779BC, lbl_802779C0, lbl_802779C4, lbl_802779C8, lbl_802779CC;
void* HSD_CObjGetCurrent(void);
void HSD_MtxFree(void* m);
void _HSD_ZListClear(void);

/* mergesort de n nodos enlazados por el campo `link`, de menor a mayor z */
u32 zlist_sort(u32 list, s32 n, s32 link) {
    u32 mid = list, a, b;
    gu32 head, *tail;
    s32 half, k;

    if (n <= 1) {
        if (list != 0) ZE_U32(list, link) = 0;
        return list;
    }
    half = n / 2;
    for (k = 0; k < half; k++) mid = ZE_U32(mid, link);
    a = zlist_sort(list, half, link);
    b = zlist_sort(mid, n - half, link);
    head.v = 0;
    tail = &head;
    while (a != 0 && b != 0) {
        if (ZE_Z(a) <= ZE_Z(b)) {
            tail->v = a;
            a = ZE_U32(a, link);
        } else {
            tail->v = b;
            b = ZE_U32(b, link);
        }
        tail = (gu32*)(DP(u8, tail->v) + link);
    }
    if (a != 0) {
        tail->v = a;
    } else if (b != 0) {
        tail->v = b;
    }
    return head.v;
}

void _HSD_ZListSort(void) {
    if (lbl_802779B8.v != 0) {
        lbl_802779C0.v = zlist_sort(lbl_802779C0.v, lbl_802779C4.v, 0x3C);
        lbl_802779C8.v = zlist_sort(lbl_802779C8.v, lbl_802779CC.v, 0x40);
    }
}

static void zlist_disp(u32 e, u32 cam_mtx, u32 mode, s32 link) {
    for (; e != 0; e = ZE_U32(e, link)) {
        u32 vm = ZE_U32(e, 0x30) != 0 ? ZE_U32(e, 0x30) : cam_mtx;
        u8* dobj = DP(u8, ZE_U32(e, 0x34));
        u8* cls = DP(u8, ((gu32*)dobj)->v);

        GFNCALL(void (*)(void*, f32*, f32*, u32, u32), ((gu32*)(cls + 0x48))->v)(dobj, DP(f32, vm), DP(f32, e), mode,
                                                                                  ZE_U32(e, 0x38));
    }
}

void _HSD_ZListDisp(void) {
    u32 cam = GADDR(HSD_CObjGetCurrent()) + 0x54;

    zlist_disp(lbl_802779C0.v, cam, 4, 0x3C);
    zlist_disp(lbl_802779C8.v, cam, 2, 0x40);
    _HSD_ZListClear();
}

void _HSD_ZListClear(void) {
    u32 e = lbl_802779BC.v;

    while (e != 0) {
        u32 next = ZE_U32(e, 0x44);

        if (ZE_U32(e, 0x30) != 0) HSD_MtxFree(DP(void, ZE_U32(e, 0x30)));
        HSD_ObjFree(&lbl_8024B168, DP(void, e));
        e = next;
    }
    lbl_802779BC.v = 0;
    lbl_80276D40.v = GADDR(&lbl_802779BC);
    lbl_802779C0.v = 0;
    lbl_80276D44.v = GADDR(&lbl_802779C0);
    lbl_802779C4.v = 0;
    lbl_802779C8.v = 0;
    lbl_80276D48.v = GADDR(&lbl_802779C8);
    lbl_802779CC.v = 0;
}

void HSD_SetZSortMode(s32 requested, s32 active) {
    lbl_802779B4.v = requested;
    lbl_802779B8.v = active;
}

/* RKO (02/10/26 14:27) — T5.47: C del port de HSD_JObjDisp, HSD_JObjDispDObj, HSD_JObjDispSub y
 * HSD_JObjMakePositionMtx, desde el asm (displayfunc.c de HSD). Dibujo de un JObj: make_pmtx (+0x44 de su clase:
 * HSD_JObjMakePositionMtx) y disp (+0x48: HSD_JObjDispSub, que llama al disp de cada DObj, +0x3C de su clase) por
 * pase (1 opaco, 4 translúcido, 2 «xlu» de la máscara << 18 de los flags), o a la lista Z con el orden Z activado.
 * El GX queda en los disp de los DObj. Los JObj de partículas (0x20) llaman al callback de lbl_802779B0. */
#include <string.h>
#include "sysdolphin/jobj.h"

extern gu32 lbl_802779B0;        /* callback de partículas (HSD_JObjSetSPtclCallback) */
extern char lbl_8021A460[];      /* "displayfunc.c" */
extern char lbl_8021A470[];      /* mensaje del pánico de billboard */
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void HSD_DObjSetCurrent(HSD_DObj* dobj);
void HSD_LObjSetupSpecularInit(f32* vmtx);
void HSD_PObjClearMtxMark(void* obj, u32 mark);   /* pobj3.c, sin C del port */
void* HSD_MtxAlloc(void);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void HSD_Panic(char* file, int line, char* msg);
void mkBillBoardMtx(HSD_JObj* jobj, f32* mtx, f32* pmtx);
void mkVBillBoardMtx(HSD_JObj* jobj, f32* mtx, f32* pmtx);
void mkHBillBoardMtx(HSD_JObj* jobj, f32* mtx, f32* pmtx);
void mkRBillBoardMtx(HSD_JObj* jobj, f32* mtx, f32* pmtx);
void HSD_JObjDispDObj(HSD_JObj* jobj, void* vmtx, u32 flags, u32 rendermode);
extern char lbl_80276D4C[];      /* "jobj" */
extern char lbl_80276D54[];      /* "x" */
void __assert(char* file, int line, char* cond);
u32 PSMTXInverse(const f32* src, f32* inv);
u32 HSD_MtxInverseConcat(const f32* inv, const f32* src, f32* dest);

/* matriz de posición del JObj: vmtx · jobj->mtx, o la billboard que piden los bits 0xE00 de sus flags */
void HSD_JObjMakePositionMtx(HSD_JObj* jobj, f32* vmtx, f32* pmtx) {
    f32* jm = (f32*)((u8*)jobj + 0x44);

    if (jobj->flags & 0xE00) {
        gf32 tmp[12];
        f32* t = (f32*)(void*)tmp;

        PSMTXConcat(vmtx, jm, t);
        switch (jobj->flags & 0xE00) {
        case 0x200:
            mkBillBoardMtx(jobj, t, pmtx);
            break;
        case 0x400:
            mkVBillBoardMtx(jobj, t, pmtx);
            break;
        case 0x600:
            mkHBillBoardMtx(jobj, t, pmtx);
            break;
        case 0x800:
            mkRBillBoardMtx(jobj, t, pmtx);
            break;
        default:
            HSD_Panic(lbl_8021A460, 0x170, lbl_8021A470);
            break;
        }
    } else {
        PSMTXConcat(vmtx, jm, pmtx);
    }
}

/* RKO (02/10/26 20:01) — T5.49: matriz del nodo de modelo de un envelope (la usa pobj3.c al mezclar pesos). Sube desde
 * jobj hasta el primer JObj de esqueleto (flags & 3: 1 = hueso, 2 = raíz) y da en mtx la inversa de su matriz de
 * enlace concatenada con la de jobj; NULL si jobj ya es raíz de esqueleto. Lee los flags antes del aserto de NULL,
 * como el asm. */
void* _HSD_mkEnvelopeModelNodeMtx(HSD_JObj* jobj, void* mtx) {
    HSD_JObj* x;
    f32* jm;

    if (jobj->flags & 2) return NULL;
    if (jobj == NULL) __assert(lbl_8021A460, 0x184, lbl_80276D4C);
    for (x = jobj; x != NULL; x = DP(HSD_JObj, x->parent)) {
        if (x->flags & 3) break;
    }
    if (x == NULL) __assert(lbl_8021A460, 0x1D4, lbl_80276D54);
    jm = (f32*)((u8*)jobj + 0x44);
    if (x == jobj) {
        PSMTXInverse(DP(f32, x->envelopemtx), (f32*)mtx);
    } else if (x->flags & 2) {
        HSD_MtxInverseConcat((f32*)((u8*)x + 0x44), jm, (f32*)mtx);
    } else {
        gf32 tmp[12];

        PSMTXConcat((f32*)((u8*)x + 0x44), DP(f32, x->envelopemtx), (f32*)(void*)tmp);
        HSD_MtxInverseConcat((f32*)(void*)tmp, jm, (f32*)mtx);
    }
    return mtx;
}

/* RKO (26/11/26 13:00) — T9.3 (A): O1 (ADR 008). La misma subida y los mismos asertos que _HSD_mkEnvelopeModelNodeMtx, pero
 * sin la cuenta (la matriz del nodo solo va a GX, por SetupSharedVtxModelMtx): rellena la orden NODO con COPIAS de sus
 * entradas, leídas en el mismo momento que antes, y la cuenta la hace el ejecutor (port/src/gfx/gxmtx.c, con las mismas
 * PSMTXInverse / PSMTXConcat / HSD_MtxInverseConcat). Devuelve 0 donde la otra devolvía NULL (sin nodo). */
#include "../../port/src/gfx/gxmtx.h"

int _HSD_mkEnvelopeModelNodeMtx_orden(HSD_JObj* jobj, GxmtxOrden* o) {
    HSD_JObj* x;
    const void* jm;

    if (jobj->flags & 2) return 0;
    if (jobj == NULL) __assert(lbl_8021A460, 0x184, lbl_80276D4C);
    for (x = jobj; x != NULL; x = DP(HSD_JObj, x->parent)) {
        if (x->flags & 3) break;
    }
    if (x == NULL) __assert(lbl_8021A460, 0x1D4, lbl_80276D54);
    jm = (const u8*)jobj + 0x44;
    o->tipo = GXMTX_NODO;
    if (x == jobj) {
        o->bits = GXMTX_NODO_INV;
        gxmtx_copiar(o->m[0], DP(void, x->envelopemtx));
    } else if (x->flags & 2) {
        o->bits = GXMTX_NODO_INVCAT;
        gxmtx_copiar(o->m[0], (const u8*)x + 0x44);
        gxmtx_copiar(o->m[1], jm);
    } else {
        o->bits = GXMTX_NODO_CAT_INV;
        gxmtx_copiar(o->m[0], (const u8*)x + 0x44);
        gxmtx_copiar(o->m[1], DP(void, x->envelopemtx));
        gxmtx_copiar(o->m[2], jm);
    }
    return 1;
}

/* disp de la clase JObj: los DObj visibles (sin el bit 1) del pase (máscara << 1), cada uno con el disp de su clase */
void HSD_JObjDispSub(HSD_JObj* jobj, void* vmtx, f32* pmtx, u32 trsp_mask, u32 rendermode) {
    u32 mask;
    u32 d;

    HSD_JObjSetCurrent(jobj);
    mask = trsp_mask << 1;
    if (!(rendermode & 0x04000000) && (jobj->flags & 0x10000)) HSD_LObjSetupSpecularInit(pmtx);
    HSD_PObjClearMtxMark(NULL, 0);
    for (d = jobj->u; d != 0; d = DP(HSD_DObj, d)->next) {
        HSD_DObj* dobj = DP(HSD_DObj, d);
        u32 f = dobj->flags;

        if (!(f & 1) && (f & mask)) {
            HSD_DObjSetCurrent(dobj);
            GFNCALL(void (*)(HSD_DObj*, void*, f32*, u32), HSD_OBJ_INFO(dobj)->m3C)(dobj, vmtx, pmtx, rendermode);
        }
    }
    HSD_DObjSetCurrent(NULL);
    HSD_JObjSetCurrent(NULL);
}

/* disp de la clase del JObj (se relee la clase en cada llamada, como el asm) */
static void jobj_disp_pass(HSD_JObj* jobj, u32 vm, f32* pmtx, u32 pass, u32 rendermode) {
    GFNCALL(void (*)(HSD_JObj*, f32*, f32*, u32, u32), HSD_OBJ_INFO(jobj)->m48)(jobj, DP(f32, vm), pmtx, pass,
                                                                                rendermode);
}

/* cola de una lista Z: *cola = e; cola = e + off */
static void zlist_append(gu32* tail, u32 e, u32 off) {
    ((gu32*)DP(u8, tail->v))->v = e;
    tail->v = e + off;
}

void HSD_JObjDispDObj(HSD_JObj* jobj, void* vmtx, u32 flags, u32 rendermode) {
    u32 f = jobj->flags;
    u32 m;
    u32 vm;
    gf32 pm[12];
    f32* pmtx = (f32*)(void*)pm;

    if (f & 0x10) return;   /* oculto */
    m = f & (flags << 18);
    if (m == 0) return;
    if (jobj != NULL) {
        u32 g = jobj->flags;

        if (!(g & 0x800000) && (g & 0x40)) HSD_JObjSetupMatrixSub(jobj);
    }
    vm = GADDR(vmtx);
    if (vm == 0) vm = GADDR(HSD_CObjGetCurrent()) + 0x54;
    GFNCALL(void (*)(HSD_JObj*, f32*, f32*), HSD_OBJ_INFO(jobj)->m44)(jobj, DP(f32, vm), pmtx);
    if (m & 0x40000) jobj_disp_pass(jobj, vm, pmtx, 1, rendermode);
    if (lbl_802779B4.v == 0) {
        if (m & 0x100000) jobj_disp_pass(jobj, vm, pmtx, 4, rendermode);
        if (m & 0x80000) jobj_disp_pass(jobj, vm, pmtx, 2, rendermode);
    } else if (m & 0x180000) {
        u8* z = (u8*)HSD_ObjAlloc(&lbl_8024B168);
        u32 za = GADDR(z);

        memset(z + 0x30, 0, 0x18);
        PSMTXCopy(pmtx, (f32*)z);
        if (vm != 0) {
            ZE_U32(za, 0x30) = GADDR(HSD_MtxAlloc());
            PSMTXCopy(DP(f32, vm), DP(f32, ZE_U32(za, 0x30)));
        }
        ZE_U32(za, 0x34) = GADDR(jobj);
        ZE_U32(za, 0x38) = rendermode;
        zlist_append(&lbl_80276D40, za, 0x44);
        if (m & 0x100000) {
            zlist_append(&lbl_80276D44, za, 0x3C);
            lbl_802779C4.v++;
        }
        if (m & 0x80000) {
            zlist_append(&lbl_80276D48, za, 0x40);
            lbl_802779CC.v++;
        }
    }
}

/* dibujar un JObj: el normal por HSD_JObjDispDObj; los de partículas (0x20, sin spline) con el callback, por cada
 * generador de su lista (+0x18; +0 siguiente, +4 bit 31 = pendiente, bits 0-5 banco, 6-29 id), que se baja al pasar */
void HSD_JObjDisp(HSD_JObj* jobj, void* vmtx, u32 flags, u32 rendermode) {
    u32 f;

    if (jobj == NULL) return;
    f = jobj->flags;
    if ((f & 0x4020) == 0) {
        HSD_JObjDispDObj(jobj, vmtx, flags, rendermode);
        return;
    }
    if ((f & 0x20) && lbl_802779B0.v != 0) {
        u32 p;

        for (p = jobj->u; p != 0; p = ((gu32*)DP(u8, p))->v) {
            gu32* w = (gu32*)(DP(u8, p) + 4);
            u32 v = w->v;

            if (v & 0x80000000) {
                GFNCALL(void (*)(s32, s32, s32, HSD_JObj*), lbl_802779B0.v)(0, v & 0x3F, (v >> 6) & 0xFFFFFF, jobj);
            }
            w->v = w->v & 0x7FFFFFFF;
        }
    }
}

/* RKO (03/10/26 21:08) — T5.52: registra el callback de partículas de los JObj (lo pone fn_800E69B4 al arrancar el sistema
 * de partículas: psCreateGeneratorIDJObjS); el asm guarda r3 tal cual */
void HSD_JObjSetSPtclCallback(void* cb) {
    lbl_802779B0.v = GA_RAW(cb);
}

/* RKO (09/10/26 18:16) — T5.56: mkVBillBoardMtx desde el asm (displayfunc.c de HSD), el billboard vertical de
 * HSD_JObjMakePositionMtx (flags & 0xE00 = 0x400). mtx es vista · JObj; pmtx conserva su eje y (columna 1) y su
 * traslación y gira x y z hacia la cámara: uy = eje y / (|eje y| + FLT_EPSILON); ux = uy × (0, 0, 1) (lbl_802058F0) o,
 * con el bit 0x2000 de los flags del JObj, uy × -pos / (|pos| + FLT_EPSILON); uz = ux × uy. Las columnas 0 y 2 llevan
 * la escala de las de mtx (sqrtf en línea de MSL de su norma; con norma ≤ 0 o NaN, la suma de cuadrados tal cual):
 * x = sx / |ux| · ux y z = sz / (|uz| + FLT_EPSILON) · uz. Con |ux| < FLT_EPSILON (NaN no) copia mtx. Lee todo mtx
 * antes de escribir pmtx (pueden ser la misma). */
#include "guest/ppcfp.h"

extern const gf32 lbl_8027C078;   /* 1.0 */
extern const gf32 lbl_8027C07C;   /* FLT_EPSILON (2^-23) */
extern const gf32 lbl_8027C080;   /* 0.0 */
extern const gf64 lbl_8027C088;   /* 0.5 */
extern const gf64 lbl_8027C090;   /* 3.0 */
extern const gf32 lbl_8027C098;   /* -1.0 (el asm lo lee con lfs; dtk lo da como 8 B) */
extern u8 lbl_802058F0[];         /* .rodata: (0, 0, 1) */
f32 PSVECMag(const void* v);
void PSQUATScale(const void* src, void* dst, f32 s); /* en el DOL es PSVECScale (mtx.c del port) */
void PSVECCrossProduct(const void* a, const void* b, void* d);

/* sqrtf en línea de MSL: frsqrte y 3 pasos de Newton en doble (fnmsub: el NaN no cambia de signo) */
static f32 dsp_sqrtf(f32 x) {
    if (x > lbl_8027C080.v) {
        f64 half = lbl_8027C088.v, three = lbl_8027C090.v;
        f64 r = PPC_FRSQRTE(x), t;
        int k;

        for (k = 0; k < 3; k++) {
            t = r * r;
            r = half * r;
            t = PPC_FMSUB(x, t, three);
            t = isnan(t) ? t : -t;
            r = r * t;
        }
        return (f32)(x * r);
    }
    return x;
}

/* RKO (09/10/26 20:26) — T5.57: fadds de Gekko con dos NaN: devuelve el de frA (a). GCC puede intercambiar los operandos
 * de addss en a + b, y entonces sale el NaN de b (ppcdiff --strict-nan de HSD_JObjMakePositionMtx con dos columnas NaN
 * en mtx). Para las sumas de cuadrados de las escalas de mkBillBoardMtx y mkVBillBoardMtx: en el asm, frA es m[8]² (m[10]²)
 * en la suma exterior y m[4]² (m[6]²) en la interior; en el ramal sin |ux| de mkBillBoardMtx, up.x². */
static inline f32 dsp_fadds(f32 a, f32 b) { return isnan(a) ? a + a : a + b; }

void mkVBillBoardMtx(HSD_JObj* jobj, f32* mtx, f32* pmtx) {
    gf32* m = (gf32*)(void*)mtx;
    gf32* o = (gf32*)(void*)pmtx;
    gf32 pos[3], ay[3], uy[3], up[3], ux[3], uz[3];
    f32 sx, sz, n;

    pos[0].v = m[3].v;
    pos[1].v = m[7].v;
    pos[2].v = m[11].v;
    ay[0].v = m[1].v;
    ay[1].v = m[5].v;
    ay[2].v = m[9].v;
    n = lbl_8027C07C.v + PSVECMag((void*)ay);
    PSQUATScale((void*)ay, (void*)uy, lbl_8027C078.v / n);
    sx = dsp_sqrtf(dsp_fadds(m[8].v * m[8].v, dsp_fadds(m[4].v * m[4].v, m[0].v * m[0].v)));
    sz = dsp_sqrtf(dsp_fadds(m[10].v * m[10].v, dsp_fadds(m[6].v * m[6].v, m[2].v * m[2].v)));
    if (jobj->flags & 0x2000) {
        n = lbl_8027C07C.v + PSVECMag((void*)pos);
        PSQUATScale((void*)pos, (void*)up, lbl_8027C098.v / n);
    } else {
        memcpy(up, lbl_802058F0, 12); /* lwz/stw: copia de bits */
    }
    PSVECCrossProduct((void*)uy, (void*)up, (void*)ux);
    n = PSVECMag((void*)ux);
    if (n < lbl_8027C07C.v) {
        PSMTXCopy(mtx, pmtx);
        return;
    }
    sx = sx / n;
    PSVECCrossProduct((void*)ux, (void*)uy, (void*)uz);
    n = sz / (lbl_8027C07C.v + PSVECMag((void*)uz));
    o[0].v = PPC_FMULS(sx, ux[0].v); /* fmuls: con dos NaN, el de frA (x86 podría dar el otro) */
    o[4].v = PPC_FMULS(sx, ux[1].v);
    o[8].v = PPC_FMULS(sx, ux[2].v);
    o[1].v = ay[0].v;
    o[5].v = ay[1].v;
    o[9].v = ay[2].v;
    o[2].v = PPC_FMULS(n, uz[0].v);
    o[6].v = PPC_FMULS(n, uz[1].v);
    o[10].v = PPC_FMULS(n, uz[2].v);
    o[3].v = pos[0].v;
    o[7].v = pos[1].v;
    o[11].v = pos[2].v;
}

/* RKO (09/10/26 20:09) — T5.57: mkBillBoardMtx desde el asm (displayfunc.c de HSD), el billboard completo de
 * HSD_JObjMakePositionMtx (flags & 0xE00 = 0x200), gemelo de mkVBillBoardMtx. mtx es vista · JObj; pmtx conserva la
 * traslación y las escalas de las tres columnas de mtx (sx, sz con el sqrtf en línea de MSL; sy = |eje y| con PSVECMag)
 * y mira de frente a la cámara: el eje z es up = (0, 0, 1) (stfs de 0.0/1.0) o, con el bit 0x2000 de los flags del
 * JObj, -pos / (|pos| + FLT_EPSILON); uy = eje y / (|eje y| + FLT_EPSILON) y ux = uy × up. Con |ux| ≥ FLT_EPSILON
 * (fcmpo + cror gt|eq: NaN no) x = sx / |ux| · ux, y = sy / (|up × ux| + FLT_EPSILON) · (up × ux). Si no (también con
 * NaN), el eje y se rehace en el plano de up: h = FLT_EPSILON + √(up.x² + up.z²), y = (up.x·k, h, up.z·k) con
 * k = -up.y / h, ux = y × up, x = sx / (|ux| + FLT_EPSILON) · ux, y la columna 1 lleva sy · y sin normalizar. La
 * columna 2 es sz · up. Lee todo mtx antes de escribir pmtx. */
void mkBillBoardMtx(HSD_JObj* jobj, f32* mtx, f32* pmtx) {
    gf32* m = (gf32*)(void*)mtx;
    gf32* o = (gf32*)(void*)pmtx;
    gf32 pos[3], uy[3], up[3], ux[3];
    f32 sx, sy, sz, n;

    sx = dsp_sqrtf(dsp_fadds(m[8].v * m[8].v, dsp_fadds(m[4].v * m[4].v, m[0].v * m[0].v)));
    sz = dsp_sqrtf(dsp_fadds(m[10].v * m[10].v, dsp_fadds(m[6].v * m[6].v, m[2].v * m[2].v)));
    uy[0].v = m[1].v;
    uy[1].v = m[5].v;
    uy[2].v = m[9].v;
    sy = PSVECMag((void*)uy);
    pos[0].v = m[3].v;
    pos[1].v = m[7].v;
    pos[2].v = m[11].v;
    if (jobj->flags & 0x2000) {
        n = lbl_8027C07C.v + PSVECMag((void*)pos);
        PSQUATScale((void*)pos, (void*)up, lbl_8027C098.v / n);
    } else {
        up[0].v = lbl_8027C080.v;
        up[1].v = lbl_8027C080.v;
        up[2].v = lbl_8027C078.v;
    }
    PSQUATScale((void*)uy, (void*)uy, lbl_8027C078.v / (lbl_8027C07C.v + sy));
    PSVECCrossProduct((void*)uy, (void*)up, (void*)ux);
    n = PSVECMag((void*)ux);
    if (n >= lbl_8027C07C.v) {
        sx = sx / n;
        PSVECCrossProduct((void*)up, (void*)ux, (void*)uy);
        sy = sy / (lbl_8027C07C.v + PSVECMag((void*)uy));
    } else {
        f32 h = lbl_8027C07C.v + dsp_sqrtf(dsp_fadds(up[0].v * up[0].v, up[2].v * up[2].v));
        f32 k = -up[1].v / h;   /* fneg: también cambia el signo de un NaN */

        uy[1].v = h;
        uy[0].v = PPC_FMULS(up[0].v, k);
        uy[2].v = PPC_FMULS(up[2].v, k);
        PSVECCrossProduct((void*)uy, (void*)up, (void*)ux);
        sx = sx / (lbl_8027C07C.v + PSVECMag((void*)ux));
    }
    o[0].v = PPC_FMULS(sx, ux[0].v); /* fmuls: con dos NaN, el de frA */
    o[4].v = PPC_FMULS(sx, ux[1].v);
    o[8].v = PPC_FMULS(sx, ux[2].v);
    o[1].v = PPC_FMULS(sy, uy[0].v);
    o[5].v = PPC_FMULS(sy, uy[1].v);
    o[9].v = PPC_FMULS(sy, uy[2].v);
    o[2].v = PPC_FMULS(sz, up[0].v);
    o[6].v = PPC_FMULS(sz, up[1].v);
    o[10].v = PPC_FMULS(sz, up[2].v);
    o[3].v = pos[0].v;
    o[7].v = pos[1].v;
    o[11].v = pos[2].v;
}

/* RKO (10/10/26 16:23) — T5.60: mkRBillBoardMtx desde el asm (displayfunc.c de HSD), el billboard «R» de
 * HSD_JObjMakePositionMtx (flags & 0xE00 = 0x800), gemelo de mkBillBoardMtx: pmtx = R · S, con S = escala de las tres
 * columnas de mtx (sqrtf en línea de MSL de cada norma, con la suma de cuadrados tal cual si es ≤ 0 o NaN; frA es m[8]²
 * / m[9]² / m[10]² en la suma exterior y m[4]² / m[5]² / m[6]² en la interior), R = giro en z de rotate[2] del JObj
 * (+0x24) con la traslación de mtx. Lee la traslación de mtx antes de escribir pmtx. */
void PSMTXScale(f32* m, f32 x, f32 y, f32 z);
void PSMTXRotRad(f32* m, char axis, f32 rad);

void mkRBillBoardMtx(HSD_JObj* jobj, f32* mtx, f32* pmtx) {
    gf32* m = (gf32*)(void*)mtx;
    gf32 sm[12], rm[12];
    f32 sx, sy, sz;

    sx = dsp_sqrtf(dsp_fadds(m[8].v * m[8].v, dsp_fadds(m[4].v * m[4].v, m[0].v * m[0].v)));
    sy = dsp_sqrtf(dsp_fadds(m[9].v * m[9].v, dsp_fadds(m[5].v * m[5].v, m[1].v * m[1].v)));
    sz = dsp_sqrtf(dsp_fadds(m[10].v * m[10].v, dsp_fadds(m[6].v * m[6].v, m[2].v * m[2].v)));
    PSMTXScale((f32*)(void*)sm, sx, sy, sz);
    PSMTXRotRad((f32*)(void*)rm, 'z', jobj->rotate[2]);
    rm[3].v = m[3].v;
    rm[7].v = m[7].v;
    rm[11].v = m[11].v;
    PSMTXConcat((f32*)(void*)rm, (f32*)(void*)sm, pmtx);
}

/* RKO (04/11/26 18:36) — T5.80 (P4): mkHBillBoardMtx desde el asm (displayfunc.c de HSD), el billboard horizontal de
 * HSD_JObjMakePositionMtx (flags & 0xE00 = 0x600), gemelo de mkVBillBoardMtx con el eje x en lugar del y: pmtx conserva la
 * columna 0 de mtx tal cual y su traslación, y gira y y z hacia la cámara: ux = eje x / (|eje x| + FLT_EPSILON);
 * up = (0, 1, 0) (stfs de 0.0/1.0) o, con el bit 0x2000 de los flags del JObj, normalize(pos.x·k, h, pos.z·k) con
 * h = FLT_EPSILON + √(pos.x² + pos.z²) (fmadds; sqrtf en línea de MSL) y k = -pos.y / h; uz = ux × up; con |uz| <
 * FLT_EPSILON (NaN no: fcmpo + blt) copia mtx; si no, z = sz / |uz| · uz e y = sy / (|uz × ux| + FLT_EPSILON) · (uz × ux).
 * sy y sz: la escala de las columnas 1 y 2 de mtx (frA m[9]² / m[10]² en la suma exterior y m[5]² / m[6]² en la interior).
 * Lee todo mtx antes de escribir pmtx (pueden ser la misma). */
void PSVECNormalize(const void* s, void* d);

void mkHBillBoardMtx(HSD_JObj* jobj, f32* mtx, f32* pmtx) {
    gf32* m = (gf32*)(void*)mtx;
    gf32* o = (gf32*)(void*)pmtx;
    gf32 ax[3], ux[3], up[3], uz[3];
    f32 px, py, pz, sy, sz, n;

    px = m[3].v;
    py = m[7].v;
    pz = m[11].v;
    ax[0].v = m[0].v;
    ax[1].v = m[4].v;
    ax[2].v = m[8].v;
    n = lbl_8027C07C.v + PSVECMag((void*)ax);
    PSQUATScale((void*)ax, (void*)ux, lbl_8027C078.v / n);
    sy = dsp_sqrtf(dsp_fadds(m[9].v * m[9].v, dsp_fadds(m[5].v * m[5].v, m[1].v * m[1].v)));
    sz = dsp_sqrtf(dsp_fadds(m[10].v * m[10].v, dsp_fadds(m[6].v * m[6].v, m[2].v * m[2].v)));
    if (jobj->flags & 0x2000) {
        f32 h = lbl_8027C07C.v + dsp_sqrtf(PPC_FMADDS(px, px, pz * pz));
        f32 k = -py / h;   /* fneg: también cambia el signo de un NaN */

        up[1].v = h;
        up[0].v = PPC_FMULS(px, k);
        up[2].v = PPC_FMULS(pz, k);
        PSVECNormalize((void*)up, (void*)up);
    } else {
        up[0].v = lbl_8027C080.v;
        up[1].v = lbl_8027C078.v;
        up[2].v = lbl_8027C080.v;
    }
    PSVECCrossProduct((void*)ux, (void*)up, (void*)uz);
    n = PSVECMag((void*)uz);
    if (n < lbl_8027C07C.v) {
        PSMTXCopy(mtx, pmtx);
        return;
    }
    sz = sz / n;
    PSVECCrossProduct((void*)uz, (void*)ux, (void*)up);
    n = sy / (lbl_8027C07C.v + PSVECMag((void*)up));
    o[0].v = ax[0].v;
    o[4].v = ax[1].v;
    o[8].v = ax[2].v;
    o[1].v = PPC_FMULS(n, up[0].v); /* fmuls: con dos NaN, el de frA */
    o[5].v = PPC_FMULS(n, up[1].v);
    o[9].v = PPC_FMULS(n, up[2].v);
    o[2].v = PPC_FMULS(sz, uz[0].v);
    o[6].v = PPC_FMULS(sz, uz[1].v);
    o[10].v = PPC_FMULS(sz, uz[2].v);
    o[3].v = px;
    o[7].v = py;
    o[11].v = pz;
}
#endif
