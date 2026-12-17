/* RKO (02/10/26 14:11) — T5.47: game/tobj3.c (0x801A8BBC-0x801AADF0, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): trozo de tobj.c: matrices de textura, generación de coordenadas, TEV de la textura (MakeColorGenTExp, TObjMakeTExp), reserva de recursos, HSD_TObjSetup y conversiones de índices GX. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXInitTexObj();
void GXInitTexObjCI();
void GXInitTexObjLOD();
void GXInitTlutObj();
void GXLoadTexMtxImm();
void GXLoadTexObj();
void GXLoadTlut();
void GXSetTexCoordGen2();
void HSD_CObjGetCurrent();
void HSD_CObjGetInvViewingMtxPtrDirect();
void HSD_LObjGetCurrentByType();
void HSD_LObjGetLightMaskDiffuse();
void HSD_LObjGetLightVector();
void HSD_MkRotationMtx();
void HSD_Panic();
void HSD_SetupTevStage();
void HSD_StateAssignTev();
void HSD_StateRegisterTexGen();
void HSD_TExpAlphaIn();
void HSD_TExpAlphaOp();
void HSD_TExpCnst();
void HSD_TExpColorIn();
void HSD_TExpColorOp();
void HSD_TExpOrder();
void HSD_TExpTev();
void OSReport();
void PSMTXConcat();
void PSMTXMultVecSR();
void PSMTXScale();
void PSMTXTrans();
void PSVECNormalize();
void __assert();
void _restgpr_14();
void _restgpr_22();
void _restgpr_25();
void _savegpr_14();
void _savegpr_22();
void _savegpr_25();
extern u8 jumptable_80218C08[];
extern u8 jumptable_80218D84[];
extern u8 jumptable_80218DA8[];
extern u8 jumptable_80218DFC[];
extern u8 jumptable_80218E1C[];
extern u8 jumptable_80218E3C[];
extern u8 jumptable_80218E5C[];
extern u8 jumptable_80218EA0[];
extern u8 jumptable_80218F48[];
extern u8 jumptable_80218F74[];
extern u8 jumptable_80218F94[];
extern u8 lbl_80218B30[];
extern u8 lbl_80218BF0[];
extern u8 lbl_80218C28[];
extern u8 lbl_80218C4C[];
extern u8 lbl_80218C7C[];
extern u8 lbl_80218C9C[];
extern u8 lbl_80218D10[];
extern u8 lbl_80218E7C[];
extern u8 lbl_80218F1C[];
extern u8 lbl_80276C08[7];
extern u8 lbl_80276C18[5];
extern u8 lbl_80276C20[2];
extern u8 lbl_80276C24[5];
extern u8 lbl_80276C2C[4];
extern u8 lbl_802778C4[4];
extern const gf32 lbl_8027BEE0;
extern const gf32 lbl_8027BEE4;
extern const gf32 lbl_8027BEEC;
extern const gf64 lbl_8027BEF0;
extern const gf32 lbl_8027BEF8;
extern const gf32 lbl_8027BEFC;
extern const gf32 lbl_8027BF00;
extern const gf64 lbl_8027BF08;
void HSD_TexMapID2PTTexMtx();
void MakeTextureMtx();
void TObjSetupMtx();
void HSD_TObjSetupTextureCoordGen();
void HSD_TObjSetupVolatileTev();
void MakeColorGenTExp();
void TObjMakeTExp();
void HSD_TObjAssignResources();
void HSD_TObjSetup();
void HSD_TGTex2Index();
void HSD_TexCoordID2TexGenSrc();
void HSD_TexCoord2Index();
void HSD_Index2TexCoord();
void HSD_TexMtx2Index();
void HSD_Index2TexMtx();
void HSD_Index2TexMap();
void HSD_TexMap2Index();

asm void HSD_TexMapID2PTTexMtx() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x7
    stw r0, 0x14(r1)
    bgt lbl_801A8C28
    lis r4, jumptable_80218C08@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80218C08@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x40
    b lbl_801A8C40
    li r3, 0x43
    b lbl_801A8C40
    li r3, 0x46
    b lbl_801A8C40
    li r3, 0x49
    b lbl_801A8C40
    li r3, 0x4c
    b lbl_801A8C40
    li r3, 0x4f
    b lbl_801A8C40
    li r3, 0x52
    b lbl_801A8C40
    li r3, 0x55
    b lbl_801A8C40
lbl_801A8C28:
    lis r4, lbl_80218BF0@ha
    la r3, lbl_80276C08(r13)
    addi r5, r4, lbl_80218BF0@l
    li r4, 0x258
    bl HSD_Panic
    li r3, 0x0
lbl_801A8C40:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void MakeTextureMtx() {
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
    stw r31, 0x6c(r1)
    mr r31, r3
    li r3, 0x0
    lbz r0, 0x48(r31)
    cmplwi r0, 0x0
    beq lbl_801A8C9C
    lbz r0, 0x49(r31)
    cmplwi r0, 0x0
    beq lbl_801A8C9C
    li r3, 0x1
lbl_801A8C9C:
    cmpwi r3, 0x0
    bne lbl_801A8CB8
    lis r4, lbl_80218C28@ha
    la r3, lbl_80276C08(r13)
    addi r5, r4, lbl_80218C28@l
    li r4, 0x267
    bl __assert
lbl_801A8CB8:
    lfs f2, 0x28(r31)
    lfs f0, lbl_8027BEEC(r2)
    fabs f1, f2
    frsp f1, f1
    fcmpo cr0, f1, f0
    bge lbl_801A8CD8
    lfs f31, lbl_8027BEE0(r2)
    b lbl_801A8CF8
lbl_801A8CD8:
    lbz r3, 0x48(r31)
    lis r0, 0x4330
    stw r0, 0x48(r1)
    lfd f1, lbl_8027BEF0(r2)
    stw r3, 0x4c(r1)
    lfd f0, 0x48(r1)
    fsubs f0, f0, f1
    fdivs f31, f0, f2
lbl_801A8CF8:
    lfs f2, 0x2c(r31)
    lfs f0, lbl_8027BEEC(r2)
    fabs f1, f2
    frsp f1, f1
    fcmpo cr0, f1, f0
    bge lbl_801A8D18
    lfs f30, lbl_8027BEE0(r2)
    b lbl_801A8D38
lbl_801A8D18:
    lbz r3, 0x49(r31)
    lis r0, 0x4330
    stw r0, 0x50(r1)
    lfd f1, lbl_8027BEF0(r2)
    stw r3, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f1
    fdivs f30, f0, f2
lbl_801A8D38:
    lfs f29, 0x30(r31)
    addi r3, r31, 0x74
    lfs f0, 0x18(r31)
    stfs f0, 0x8(r1)
    lfs f0, 0x1c(r31)
    stfs f0, 0xc(r1)
    lfs f0, 0x20(r31)
    fneg f0, f0
    stfs f0, 0x10(r1)
    lfs f0, 0x34(r31)
    lwz r0, 0x44(r31)
    fneg f1, f0
    lfs f5, 0x38(r31)
    cmpwi r0, 0x2
    bne lbl_801A8DA4
    lbz r4, 0x49(r31)
    lis r0, 0x4330
    stw r0, 0x58(r1)
    lfd f3, lbl_8027BEF0(r2)
    stw r4, 0x5c(r1)
    lfs f0, 0x2c(r31)
    lfd f2, 0x58(r1)
    lfs f4, lbl_8027BEE4(r2)
    fsubs f2, f2, f3
    fdivs f0, f2, f0
    fdivs f0, f4, f0
    b lbl_801A8DA8
lbl_801A8DA4:
    lfs f0, lbl_8027BEE0(r2)
lbl_801A8DA8:
    fadds f0, f5, f0
    lfs f3, 0x3c(r31)
    fneg f2, f0
    bl PSMTXTrans
    addi r3, r1, 0x18
    addi r4, r1, 0x8
    bl HSD_MkRotationMtx
    addi r4, r31, 0x74
    addi r3, r1, 0x18
    mr r5, r4
    bl PSMTXConcat
    fmr f1, f31
    addi r3, r1, 0x18
    fmr f2, f30
    fmr f3, f29
    bl PSMTXScale
    addi r4, r31, 0x74
    addi r3, r1, 0x18
    mr r5, r4
    bl PSMTXConcat
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    lwz r0, 0xa4(r1)
    lwz r31, 0x6c(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void TObjSetupMtx() {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    stw r0, 0xc4(r1)
    stw r31, 0xbc(r1)
    stw r30, 0xb8(r1)
    stw r29, 0xb4(r1)
    mr r29, r3
    lwz r4, 0x4c(r3)
    clrlwi r0, r4, 28
    cmplwi r0, 0x4
    beq lbl_801A90F0
    clrrwi. r0, r4, 31
    beq lbl_801A8E74
    lwz r4, 0x0(r29)
    lwz r12, 0x3c(r4)
    mtctr r12
    bctrl
    lwz r0, 0x4c(r29)
    clrlwi r0, r0, 1
    stw r0, 0x4c(r29)
lbl_801A8E74:
    lwz r3, 0x4c(r29)
    clrlwi r0, r3, 28
    cmpwi r0, 0x2
    beq lbl_801A8F68
    bge lbl_801A8E94
    cmpwi r0, 0x1
    bge lbl_801A8EA0
    b lbl_801A90C4
lbl_801A8E94:
    cmpwi r0, 0x4
    bge lbl_801A90C4
    b lbl_801A9098
lbl_801A8EA0:
    lfs f5, lbl_8027BEF8(r2)
    addi r3, r1, 0x80
    lfs f2, 0x74(r29)
    li r5, 0x0
    lfs f4, lbl_8027BEFC(r2)
    fmuls f0, f5, f2
    lfs f3, lbl_8027BEE0(r2)
    stfs f0, 0x80(r1)
    lfs f0, 0x78(r29)
    fmuls f1, f4, f0
    stfs f3, 0x88(r1)
    fmuls f0, f5, f0
    stfs f1, 0x84(r1)
    fmadds f0, f5, f2, f0
    lfs f1, 0x7c(r29)
    lfs f2, 0x80(r29)
    fadds f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x8c(r1)
    lfs f2, 0x84(r29)
    fmuls f0, f5, f2
    stfs f0, 0x90(r1)
    lfs f0, 0x88(r29)
    fmuls f1, f4, f0
    stfs f3, 0x98(r1)
    fmuls f0, f5, f0
    stfs f1, 0x94(r1)
    fmadds f0, f5, f2, f0
    lfs f1, 0x8c(r29)
    lfs f2, 0x90(r29)
    fadds f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x9c(r1)
    lfs f2, 0x94(r29)
    fmuls f0, f5, f2
    stfs f0, 0xa0(r1)
    lfs f0, 0x98(r29)
    fmuls f1, f4, f0
    stfs f3, 0xa8(r1)
    fmuls f0, f5, f0
    stfs f1, 0xa4(r1)
    fmadds f0, f5, f2, f0
    lfs f1, 0x9c(r29)
    lfs f2, 0xa0(r29)
    fadds f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xac(r1)
    lwz r4, 0x14(r29)
    bl GXLoadTexMtxImm
    b lbl_801A90F0
lbl_801A8F68:
    li r3, 0x1
    bl HSD_LObjGetCurrentByType
    mr. r30, r3
    beq lbl_801A9080
    bl HSD_CObjGetCurrent
    mr. r31, r3
    bne lbl_801A8F94
    la r3, lbl_80276C08(r13)
    li r4, 0x2c2
    la r5, lbl_80276C18(r13)
    bl __assert
lbl_801A8F94:
    mr r3, r30
    addi r4, r1, 0x14
    bl HSD_LObjGetLightVector
    addi r4, r1, 0x14
    addi r3, r31, 0x54
    mr r5, r4
    bl PSMTXMultVecSR
    lfs f1, 0x1c(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027BF00(r2)
    addi r4, r1, 0x8
    fadds f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECNormalize
    lfs f1, 0x8(r1)
    addi r3, r1, 0x50
    lfd f5, lbl_8027BF08(r2)
    li r5, 0x0
    lfs f0, 0xc(r1)
    lfs f2, 0x10(r1)
    fmul f4, f1, f5
    lfs f6, lbl_8027BEF8(r2)
    fmul f3, f0, f5
    lfs f1, lbl_8027BEE0(r2)
    lfs f0, lbl_8027BEE4(r2)
    fmul f2, f2, f5
    frsp f9, f4
    frsp f8, f3
    frsp f7, f2
    stfs f9, 0x8(r1)
    stfs f8, 0xc(r1)
    stfs f7, 0x10(r1)
    lfs f5, 0x74(r29)
    fmuls f4, f5, f9
    fmuls f3, f5, f8
    fmuls f2, f5, f7
    stfs f4, 0x50(r1)
    stfs f3, 0x54(r1)
    stfs f2, 0x58(r1)
    lfs f2, 0x80(r29)
    fmadds f2, f6, f5, f2
    stfs f2, 0x5c(r1)
    lfs f5, 0x84(r29)
    fmuls f4, f5, f9
    fmuls f3, f5, f8
    fmuls f2, f5, f7
    stfs f4, 0x60(r1)
    stfs f3, 0x64(r1)
    stfs f2, 0x68(r1)
    lfs f2, 0x90(r29)
    fmadds f2, f6, f5, f2
    stfs f1, 0x78(r1)
    stfs f1, 0x74(r1)
    stfs f2, 0x6c(r1)
    stfs f1, 0x70(r1)
    stfs f0, 0x7c(r1)
    lwz r4, 0x14(r29)
    bl GXLoadTexMtxImm
    b lbl_801A90F0
lbl_801A9080:
    lis r3, lbl_80218C4C@ha
    lwz r4, 0x14(r29)
    addi r3, r3, lbl_80218C4C@l
    li r5, 0x0
    bl GXLoadTexMtxImm
    b lbl_801A90F0
lbl_801A9098:
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtrDirect
    mr r4, r3
    addi r3, r29, 0x74
    addi r5, r1, 0x20
    bl PSMTXConcat
    lwz r4, 0x14(r29)
    addi r3, r1, 0x20
    li r5, 0x0
    bl GXLoadTexMtxImm
    b lbl_801A90F0
lbl_801A90C4:
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_801A90E0
    lwz r4, 0x14(r29)
    addi r3, r29, 0x74
    li r5, 0x1
    bl GXLoadTexMtxImm
    b lbl_801A90F0
lbl_801A90E0:
    lwz r4, 0x14(r29)
    addi r3, r29, 0x74
    li r5, 0x0
    bl GXLoadTexMtxImm
lbl_801A90F0:
    lwz r0, 0xc4(r1)
    lwz r31, 0xbc(r1)
    lwz r30, 0xb8(r1)
    lwz r29, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void HSD_TObjSetupTextureCoordGen() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    b lbl_801A937C
lbl_801A9128:
    lwz r0, 0xc(r30)
    cmpwi r0, 0xff
    beq lbl_801A9378
    lwz r0, 0x4c(r30)
    rlwinm. r3, r0, 0, 7, 7
    beq lbl_801A92B0
    clrlwi r0, r0, 28
    cmpwi r0, 0x3
    beq lbl_801A915C
    bge lbl_801A919C
    cmpwi r0, 0x1
    bge lbl_801A917C
    b lbl_801A919C
lbl_801A915C:
    lwz r3, 0xa4(r30)
    li r4, 0x0
    lwz r8, 0x14(r30)
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl GXSetTexCoordGen2
    b lbl_801A91E0
lbl_801A917C:
    lwz r3, 0xa4(r30)
    li r4, 0x0
    lwz r8, 0x14(r30)
    li r5, 0x1
    li r6, 0x1e
    li r7, 0x1
    bl GXSetTexCoordGen2
    b lbl_801A91E0
lbl_801A919C:
    cmplwi r3, 0x0
    beq lbl_801A91C4
    lwz r3, 0xa4(r30)
    li r4, 0x1
    lwz r5, 0x10(r30)
    li r7, 0x0
    lwz r6, 0x14(r30)
    li r8, 0x7d
    bl GXSetTexCoordGen2
    b lbl_801A91E0
lbl_801A91C4:
    lwz r3, 0xa4(r30)
    li r4, 0x1
    lwz r5, 0x10(r30)
    li r6, 0x3c
    lwz r8, 0x14(r30)
    li r7, 0x0
    bl GXSetTexCoordGen2
lbl_801A91E0:
    bl HSD_LObjGetLightMaskDiffuse
    li r31, 0x0
    li r4, 0x1
    slw r0, r4, r31
    and. r0, r3, r0
    bne lbl_801A926C
    slw r0, r4, r4
    mr r31, r4
    and. r0, r3, r0
    bne lbl_801A926C
    li r31, 0x2
    slw r0, r4, r31
    and. r0, r3, r0
    bne lbl_801A926C
    li r31, 0x3
    slw r0, r4, r31
    and. r0, r3, r0
    bne lbl_801A926C
    li r31, 0x4
    slw r0, r4, r31
    and. r0, r3, r0
    bne lbl_801A926C
    li r31, 0x5
    slw r0, r4, r31
    and. r0, r3, r0
    bne lbl_801A926C
    li r31, 0x6
    slw r0, r4, r31
    and. r0, r3, r0
    bne lbl_801A926C
    li r31, 0x7
    slw r0, r4, r31
    and. r0, r3, r0
    bne lbl_801A926C
    li r31, 0x8
lbl_801A926C:
    cmpwi r31, 0x8
    blt lbl_801A9278
    li r31, 0x0
lbl_801A9278:
    lwz r3, 0xa4(r30)
    bl HSD_TexCoordID2TexGenSrc
    lis r4, lbl_80218C7C@ha
    lwz r6, 0xa4(r30)
    slwi r0, r31, 2
    mr r5, r3
    addi r4, r4, lbl_80218C7C@l
    addi r3, r6, 0x1
    lwzx r4, r4, r0
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    b lbl_801A9378
lbl_801A92B0:
    clrlwi r0, r0, 28
    cmplwi r0, 0x4
    bne lbl_801A92DC
    lwz r3, 0xa4(r30)
    li r4, 0xa
    lwz r5, 0x10(r30)
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    b lbl_801A9378
lbl_801A92DC:
    cmpwi r0, 0x3
    beq lbl_801A92F4
    bge lbl_801A9334
    cmpwi r0, 0x1
    bge lbl_801A9314
    b lbl_801A9334
lbl_801A92F4:
    lwz r3, 0xa4(r30)
    li r4, 0x0
    lwz r8, 0x14(r30)
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl GXSetTexCoordGen2
    b lbl_801A9378
lbl_801A9314:
    lwz r3, 0xa4(r30)
    li r4, 0x0
    lwz r8, 0x14(r30)
    li r5, 0x1
    li r6, 0x1e
    li r7, 0x1
    bl GXSetTexCoordGen2
    b lbl_801A9378
lbl_801A9334:
    cmplwi r3, 0x0
    beq lbl_801A935C
    lwz r3, 0xa4(r30)
    li r4, 0x1
    lwz r5, 0x10(r30)
    li r7, 0x0
    lwz r6, 0x14(r30)
    li r8, 0x7d
    bl GXSetTexCoordGen2
    b lbl_801A9378
lbl_801A935C:
    lwz r3, 0xa4(r30)
    li r4, 0x1
    lwz r5, 0x10(r30)
    li r6, 0x3c
    lwz r8, 0x14(r30)
    li r7, 0x0
    bl GXSetTexCoordGen2
lbl_801A9378:
    lwz r30, 0x8(r30)
lbl_801A937C:
    cmplwi r30, 0x0
    bne lbl_801A9128
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_TObjSetupVolatileTev() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80218D10@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    addi r30, r4, lbl_80218D10@l
    b lbl_801A949C
lbl_801A93C0:
    lwz r0, 0xc(r31)
    cmpwi r0, 0xff
    beq lbl_801A9498
    lwz r0, 0x4c(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_801A943C
    bl HSD_StateAssignTev
    stw r3, 0x8(r30)
    lis r3, lbl_80218D10@ha
    li r0, 0x0
    lwz r4, 0xa4(r31)
    addi r3, r3, lbl_80218D10@l
    stw r4, 0xc(r30)
    lwz r4, 0xc(r31)
    stw r4, 0x10(r30)
    stw r0, 0x18(r30)
    stw r0, 0x3c(r30)
    stb r0, 0x34(r30)
    bl HSD_SetupTevStage
    bl HSD_StateAssignTev
    stw r3, 0x8(r30)
    lis r3, lbl_80218D10@ha
    li r0, 0x1
    lwz r4, 0xa4(r31)
    addi r3, r3, lbl_80218D10@l
    addi r4, r4, 0x1
    stw r0, 0x18(r30)
    stw r4, 0xc(r30)
    stw r0, 0x3c(r30)
    stb r0, 0x34(r30)
    bl HSD_SetupTevStage
lbl_801A943C:
    lwz r0, 0x4c(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_801A9498
    lis r3, lbl_80218C9C@ha
    mr r30, r31
    addi r31, r3, lbl_80218C9C@l
    b lbl_801A947C
lbl_801A9458:
    bl HSD_StateAssignTev
    stw r3, 0x8(r31)
    mr r3, r31
    lwz r0, 0xa4(r30)
    stw r0, 0xc(r31)
    lwz r0, 0xc(r30)
    stw r0, 0x10(r31)
    bl HSD_SetupTevStage
    lwz r30, 0x8(r30)
lbl_801A947C:
    cmplwi r30, 0x0
    beq lbl_801A94A4
    lwz r0, 0x4c(r30)
    clrlwi r0, r0, 28
    cmplwi r0, 0x3
    beq lbl_801A9458
    b lbl_801A94A4
lbl_801A9498:
    lwz r31, 0x8(r31)
lbl_801A949C:
    cmplwi r31, 0x0
    bne lbl_801A93C0
lbl_801A94A4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void MakeColorGenTExp() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    addi r11, r1, 0xb0
    bl _savegpr_14
    li r3, 0x0
    lwz r31, 0xa8(r4)
    stw r3, 0x5c(r1)
    li r3, 0x0
    mr r15, r4
    mr r16, r7
    stw r5, 0x10(r1)
    li r0, 0x0
    addi r5, r31, 0x8
    li r22, 0x0
    stw r3, 0x58(r1)
    li r21, 0x0
    li r20, 0x0
    li r19, 0x0
    stw r6, 0x14(r1)
    li r18, 0x0
    li r17, 0x0
    li r3, 0x0
lbl_801A9518:
    lbz r4, 0x0(r5)
    subi r6, r4, 0x80
    cmplwi r6, 0x8
    bgt lbl_801A958C
    lis r4, jumptable_80218D84@ha
    slwi r6, r6, 2
    addi r4, r4, jumptable_80218D84@l
    lwzx r4, r4, r6
    mtctr r4
    bctr
    li r0, 0x1
    b lbl_801A958C
    li r22, 0x1
    b lbl_801A958C
    li r21, 0x1
    b lbl_801A958C
    li r20, 0x1
    b lbl_801A958C
    li r19, 0x1
    b lbl_801A958C
    li r4, 0x1
    stw r4, 0x5c(r1)
    b lbl_801A958C
    li r18, 0x1
    b lbl_801A958C
    li r4, 0x1
    stw r4, 0x58(r1)
    b lbl_801A958C
    li r17, 0x1
lbl_801A958C:
    addi r3, r3, 0x1
    addi r5, r5, 0x1
    cmpwi r3, 0x4
    blt lbl_801A9518
    li r3, 0x2
    addi r4, r31, 0xc
    li r5, 0x0
    mtctr r3
lbl_801A95AC:
    lbz r3, 0x0(r4)
    cmpwi r3, 0x43
    beq lbl_801A95FC
    bge lbl_801A95D4
    cmpwi r3, 0x41
    beq lbl_801A95EC
    bge lbl_801A95F4
    cmpwi r3, 0x40
    bge lbl_801A95E4
    b lbl_801A9610
lbl_801A95D4:
    cmpwi r3, 0x45
    beq lbl_801A960C
    bge lbl_801A9610
    b lbl_801A9604
lbl_801A95E4:
    li r22, 0x1
    b lbl_801A9610
lbl_801A95EC:
    li r21, 0x1
    b lbl_801A9610
lbl_801A95F4:
    li r20, 0x1
    b lbl_801A9610
lbl_801A95FC:
    li r19, 0x1
    b lbl_801A9610
lbl_801A9604:
    li r18, 0x1
    b lbl_801A9610
lbl_801A960C:
    li r17, 0x1
lbl_801A9610:
    lbz r3, 0x1(r4)
    cmpwi r3, 0x43
    beq lbl_801A9660
    bge lbl_801A9638
    cmpwi r3, 0x41
    beq lbl_801A9650
    bge lbl_801A9658
    cmpwi r3, 0x40
    bge lbl_801A9648
    b lbl_801A9674
lbl_801A9638:
    cmpwi r3, 0x45
    beq lbl_801A9670
    bge lbl_801A9674
    b lbl_801A9668
lbl_801A9648:
    li r22, 0x1
    b lbl_801A9674
lbl_801A9650:
    li r21, 0x1
    b lbl_801A9674
lbl_801A9658:
    li r20, 0x1
    b lbl_801A9674
lbl_801A9660:
    li r19, 0x1
    b lbl_801A9674
lbl_801A9668:
    li r18, 0x1
    b lbl_801A9674
lbl_801A9670:
    li r17, 0x1
lbl_801A9674:
    addi r5, r5, 0x1
    addi r4, r4, 0x2
    bdnz lbl_801A95AC
    cmpwi r0, 0x0
    beq lbl_801A96A0
    mr r6, r16
    addi r3, r31, 0x10
    li r4, 0x1
    li r5, 0x0
    bl HSD_TExpCnst
    mr r14, r3
lbl_801A96A0:
    cmpwi r22, 0x0
    beq lbl_801A96C4
    lwz r3, 0xa8(r15)
    mr r6, r16
    li r4, 0x6
    li r5, 0x0
    addi r3, r3, 0x10
    bl HSD_TExpCnst
    mr r30, r3
lbl_801A96C4:
    cmpwi r21, 0x0
    beq lbl_801A96E8
    lwz r3, 0xa8(r15)
    mr r6, r16
    li r4, 0x6
    li r5, 0x0
    addi r3, r3, 0x11
    bl HSD_TExpCnst
    mr r29, r3
lbl_801A96E8:
    cmpwi r20, 0x0
    beq lbl_801A970C
    lwz r3, 0xa8(r15)
    mr r6, r16
    li r4, 0x6
    li r5, 0x0
    addi r3, r3, 0x12
    bl HSD_TExpCnst
    mr r28, r3
lbl_801A970C:
    cmpwi r19, 0x0
    beq lbl_801A9730
    lwz r3, 0xa8(r15)
    mr r6, r16
    li r4, 0x6
    li r5, 0x0
    addi r3, r3, 0x13
    bl HSD_TExpCnst
    mr r27, r3
lbl_801A9730:
    lwz r0, 0x5c(r1)
    cmpwi r0, 0x0
    beq lbl_801A9758
    lwz r3, 0xa8(r15)
    mr r6, r16
    li r4, 0x1
    li r5, 0x0
    addi r3, r3, 0x14
    bl HSD_TExpCnst
    mr r26, r3
lbl_801A9758:
    cmpwi r18, 0x0
    beq lbl_801A977C
    lwz r3, 0xa8(r15)
    mr r6, r16
    li r4, 0x6
    li r5, 0x0
    addi r3, r3, 0x17
    bl HSD_TExpCnst
    mr r25, r3
lbl_801A977C:
    lwz r0, 0x58(r1)
    cmpwi r0, 0x0
    beq lbl_801A97A4
    lwz r3, 0xa8(r15)
    mr r6, r16
    li r4, 0x1
    li r5, 0x0
    addi r3, r3, 0x18
    bl HSD_TExpCnst
    mr r24, r3
lbl_801A97A4:
    cmpwi r17, 0x0
    beq lbl_801A97C8
    lwz r3, 0xa8(r15)
    mr r6, r16
    li r4, 0x6
    li r5, 0x0
    addi r3, r3, 0x1b
    bl HSD_TExpCnst
    mr r23, r3
lbl_801A97C8:
    mr r3, r16
    bl HSD_TExpTev
    mr r4, r15
    mr r15, r3
    li r5, 0xff
    bl HSD_TExpOrder
    lwz r0, 0x1c(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_801A9B4C
    addi r19, r1, 0x48
    addi r20, r1, 0x38
    addi r18, r31, 0x8
    li r17, 0x0
lbl_801A97FC:
    lbz r0, 0x0(r18)
    cmpwi r0, 0x80
    beq lbl_801A98E8
    bge lbl_801A9848
    cmpwi r0, 0xc
    beq lbl_801A9898
    bge lbl_801A9830
    cmpwi r0, 0x9
    beq lbl_801A98D4
    bge lbl_801A9AD8
    cmpwi r0, 0x8
    bge lbl_801A98C0
    b lbl_801A9AD8
lbl_801A9830:
    cmpwi r0, 0xf
    beq lbl_801A9884
    bge lbl_801A9AD8
    cmpwi r0, 0xe
    bge lbl_801A9AD8
    b lbl_801A98AC
lbl_801A9848:
    cmpwi r0, 0x85
    beq lbl_801A9938
    bge lbl_801A986C
    cmpwi r0, 0x83
    beq lbl_801A9918
    bge lbl_801A9928
    cmpwi r0, 0x82
    bge lbl_801A9908
    b lbl_801A98F8
lbl_801A986C:
    cmpwi r0, 0x88
    beq lbl_801A9A70
    bge lbl_801A9AD8
    cmpwi r0, 0x87
    bge lbl_801A9A08
    b lbl_801A99A0
lbl_801A9884:
    li r3, 0x7
    li r0, 0x0
    stw r3, 0x0(r19)
    stw r0, 0x0(r20)
    b lbl_801A9AE8
lbl_801A9898:
    li r3, 0x8
    li r0, 0x0
    stw r3, 0x0(r19)
    stw r0, 0x0(r20)
    b lbl_801A9AE8
lbl_801A98AC:
    li r3, 0xc
    li r0, 0x0
    stw r3, 0x0(r19)
    stw r0, 0x0(r20)
    b lbl_801A9AE8
lbl_801A98C0:
    li r3, 0x1
    li r0, -0x1
    stw r3, 0x0(r19)
    stw r0, 0x0(r20)
    b lbl_801A9AE8
lbl_801A98D4:
    li r3, 0x5
    li r0, -0x1
    stw r3, 0x0(r19)
    stw r0, 0x0(r20)
    b lbl_801A9AE8
lbl_801A98E8:
    li r0, 0x1
    stw r14, 0x0(r20)
    stw r0, 0x0(r19)
    b lbl_801A9AE8
lbl_801A98F8:
    li r0, 0x6
    stw r30, 0x0(r20)
    stw r0, 0x0(r19)
    b lbl_801A9AE8
lbl_801A9908:
    li r0, 0x6
    stw r29, 0x0(r20)
    stw r0, 0x0(r19)
    b lbl_801A9AE8
lbl_801A9918:
    li r0, 0x6
    stw r28, 0x0(r20)
    stw r0, 0x0(r19)
    b lbl_801A9AE8
lbl_801A9928:
    li r0, 0x6
    stw r27, 0x0(r20)
    stw r0, 0x0(r19)
    b lbl_801A9AE8
lbl_801A9938:
    mr r3, r16
    bl HSD_TExpTev
    li r4, 0x0
    mr r21, r3
    li r5, 0xff
    bl HSD_TExpOrder
    mr r3, r21
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    stw r26, 0x8(r1)
    mr r3, r21
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
    li r0, 0x1
    stw r21, 0x0(r20)
    stw r0, 0x0(r19)
    b lbl_801A9AE8
lbl_801A99A0:
    mr r3, r16
    bl HSD_TExpTev
    li r4, 0x0
    mr r21, r3
    li r5, 0xff
    bl HSD_TExpOrder
    mr r3, r21
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    stw r25, 0x8(r1)
    mr r3, r21
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x6
    bl HSD_TExpColorIn
    li r0, 0x1
    stw r21, 0x0(r20)
    stw r0, 0x0(r19)
    b lbl_801A9AE8
lbl_801A9A08:
    mr r3, r16
    bl HSD_TExpTev
    li r4, 0x0
    mr r21, r3
    li r5, 0xff
    bl HSD_TExpOrder
    mr r3, r21
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    stw r24, 0x8(r1)
    mr r3, r21
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
    li r0, 0x1
    stw r21, 0x0(r20)
    stw r0, 0x0(r19)
    b lbl_801A9AE8
lbl_801A9A70:
    mr r3, r16
    bl HSD_TExpTev
    li r4, 0x0
    mr r21, r3
    li r5, 0xff
    bl HSD_TExpOrder
    mr r3, r21
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    stw r23, 0x8(r1)
    mr r3, r21
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x6
    bl HSD_TExpColorIn
    li r0, 0x1
    stw r21, 0x0(r20)
    stw r0, 0x0(r19)
    b lbl_801A9AE8
lbl_801A9AD8:
    la r3, lbl_80276C08(r13)
    li r4, 0x4c1
    la r5, lbl_80276C20(r13)
    bl __assert
lbl_801A9AE8:
    addi r17, r17, 0x1
    addi r20, r20, 0x4
    cmpwi r17, 0x4
    addi r18, r18, 0x1
    addi r19, r19, 0x4
    blt lbl_801A97FC
    lbz r4, 0x0(r31)
    mr r3, r15
    lbz r5, 0x2(r31)
    lbz r6, 0x4(r31)
    lbz r7, 0x6(r31)
    bl HSD_TExpColorOp
    lwz r0, 0x44(r1)
    mr r3, r15
    lwz r4, 0x48(r1)
    stw r0, 0x8(r1)
    lwz r5, 0x38(r1)
    lwz r6, 0x4c(r1)
    lwz r7, 0x3c(r1)
    lwz r8, 0x50(r1)
    lwz r9, 0x40(r1)
    lwz r10, 0x54(r1)
    bl HSD_TExpColorIn
    lwz r3, 0x10(r1)
    stw r15, 0x0(r3)
lbl_801A9B4C:
    lwz r0, 0x1c(r31)
    clrrwi. r0, r0, 31
    beq lbl_801A9D6C
    addi r14, r1, 0x28
    addi r17, r1, 0x18
    addi r19, r31, 0xc
    li r18, 0x0
lbl_801A9B68:
    lbz r0, 0x0(r19)
    cmpwi r0, 0x41
    beq lbl_801A9BF8
    bge lbl_801A9B9C
    cmpwi r0, 0x7
    beq lbl_801A9BC0
    bge lbl_801A9B90
    cmpwi r0, 0x4
    beq lbl_801A9BD4
    b lbl_801A9CF8
lbl_801A9B90:
    cmpwi r0, 0x40
    bge lbl_801A9BE8
    b lbl_801A9CF8
lbl_801A9B9C:
    cmpwi r0, 0x44
    beq lbl_801A9C28
    bge lbl_801A9BB4
    cmpwi r0, 0x43
    bge lbl_801A9C18
    b lbl_801A9C08
lbl_801A9BB4:
    cmpwi r0, 0x46
    bge lbl_801A9CF8
    b lbl_801A9C90
lbl_801A9BC0:
    li r3, 0x7
    li r0, 0x0
    stw r3, 0x0(r14)
    stw r0, 0x0(r17)
    b lbl_801A9D08
lbl_801A9BD4:
    li r3, 0x5
    li r0, -0x1
    stw r3, 0x0(r14)
    stw r0, 0x0(r17)
    b lbl_801A9D08
lbl_801A9BE8:
    li r0, 0x6
    stw r30, 0x0(r17)
    stw r0, 0x0(r14)
    b lbl_801A9D08
lbl_801A9BF8:
    li r0, 0x6
    stw r29, 0x0(r17)
    stw r0, 0x0(r14)
    b lbl_801A9D08
lbl_801A9C08:
    li r0, 0x6
    stw r28, 0x0(r17)
    stw r0, 0x0(r14)
    b lbl_801A9D08
lbl_801A9C18:
    li r0, 0x6
    stw r27, 0x0(r17)
    stw r0, 0x0(r14)
    b lbl_801A9D08
lbl_801A9C28:
    mr r3, r16
    bl HSD_TExpTev
    li r4, 0x0
    mr r20, r3
    li r5, 0xff
    bl HSD_TExpOrder
    mr r3, r20
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    stw r25, 0x8(r1)
    mr r3, r20
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x6
    bl HSD_TExpAlphaIn
    li r0, 0x5
    stw r20, 0x0(r17)
    stw r0, 0x0(r14)
    b lbl_801A9D08
lbl_801A9C90:
    mr r3, r16
    bl HSD_TExpTev
    li r4, 0x0
    mr r20, r3
    li r5, 0xff
    bl HSD_TExpOrder
    mr r3, r20
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    stw r23, 0x8(r1)
    mr r3, r20
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x6
    bl HSD_TExpAlphaIn
    li r0, 0x5
    stw r20, 0x0(r17)
    stw r0, 0x0(r14)
    b lbl_801A9D08
lbl_801A9CF8:
    la r3, lbl_80276C08(r13)
    li r4, 0x50a
    la r5, lbl_80276C20(r13)
    bl __assert
lbl_801A9D08:
    addi r18, r18, 0x1
    addi r17, r17, 0x4
    cmpwi r18, 0x4
    addi r19, r19, 0x1
    addi r14, r14, 0x4
    blt lbl_801A9B68
    lbz r4, 0x1(r31)
    mr r3, r15
    lbz r5, 0x3(r31)
    lbz r6, 0x5(r31)
    lbz r7, 0x7(r31)
    bl HSD_TExpAlphaOp
    lwz r0, 0x24(r1)
    mr r3, r15
    lwz r4, 0x28(r1)
    stw r0, 0x8(r1)
    lwz r5, 0x18(r1)
    lwz r6, 0x2c(r1)
    lwz r7, 0x1c(r1)
    lwz r8, 0x30(r1)
    lwz r9, 0x20(r1)
    lwz r10, 0x34(r1)
    bl HSD_TExpAlphaIn
    lwz r3, 0x14(r1)
    stw r15, 0x0(r3)
lbl_801A9D6C:
    addi r11, r1, 0xb0
    bl _restgpr_14
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void TObjMakeTExp() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    addi r11, r1, 0x40
    bl _savegpr_25
    mr r26, r3
    mr r29, r8
    lwz r3, 0x4c(r3)
    li r0, -0x1
    mr r25, r4
    mr r27, r6
    rlwinm r3, r3, 0, 23, 27
    stw r0, 0x14(r1)
    and r4, r5, r3
    mr r28, r7
    neg r3, r4
    stw r0, 0x10(r1)
    or r0, r3, r4
    mr r3, r29
    srwi r30, r0, 31
    bl HSD_TExpTev
    lwz r4, 0xa8(r26)
    mr r31, r3
    cmplwi r4, 0x0
    beq lbl_801A9E10
    lwz r0, 0x1c(r4)
    clrrwi. r0, r0, 30
    beq lbl_801A9E10
    mr r3, r25
    mr r4, r26
    mr r7, r29
    mr r8, r30
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl MakeColorGenTExp
lbl_801A9E10:
    mr r3, r31
    mr r4, r26
    li r5, 0xff
    bl HSD_TExpOrder
    lwz r3, 0x4c(r26)
    lis r0, 0x4
    rlwinm r3, r3, 0, 12, 15
    cmpw r3, r0
    beq lbl_801A9FA8
    bge lbl_801A9E74
    lis r0, 0x2
    cmpw r3, r0
    beq lbl_801A9EFC
    bge lbl_801A9E64
    lis r0, 0x1
    cmpw r3, r0
    beq lbl_801A9EB4
    bge lbl_801AA110
    cmpwi r3, 0x0
    beq lbl_801AA038
    b lbl_801AA110
lbl_801A9E64:
    lis r0, 0x3
    cmpw r3, r0
    beq lbl_801A9F44
    b lbl_801AA110
lbl_801A9E74:
    lis r0, 0x7
    cmpw r3, r0
    beq lbl_801AA080
    bge lbl_801A9EA4
    lis r0, 0x6
    cmpw r3, r0
    beq lbl_801AA038
    bge lbl_801AA110
    lis r0, 0x5
    cmpw r3, r0
    beq lbl_801A9FF0
    b lbl_801AA110
lbl_801A9EA4:
    lis r0, 0x8
    cmpw r3, r0
    beq lbl_801AA0C8
    b lbl_801AA110
lbl_801A9EB4:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    li r0, 0x0
    mr r3, r31
    stw r0, 0x8(r1)
    li r4, 0x1
    li r6, 0x1
    li r8, 0x5
    lwz r5, 0x0(r27)
    li r10, 0x7
    lwz r7, 0x14(r1)
    lwz r9, 0x10(r1)
    bl HSD_TExpColorIn
    b lbl_801AA120
lbl_801A9EFC:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    lwz r7, 0x14(r1)
    li r0, 0x0
    mr r3, r31
    li r4, 0x1
    stw r0, 0x8(r1)
    mr r9, r7
    li r6, 0x1
    li r8, 0x1
    lwz r5, 0x0(r27)
    li r10, 0x7
    bl HSD_TExpColorIn
    b lbl_801AA120
lbl_801A9F44:
    mr r6, r29
    addi r3, r26, 0x50
    li r4, 0x6
    li r5, 0x3
    bl HSD_TExpCnst
    mr r0, r3
    mr r3, r31
    mr r25, r0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    li r0, 0x0
    mr r3, r31
    stw r0, 0x8(r1)
    mr r9, r25
    li r4, 0x1
    li r6, 0x1
    lwz r5, 0x0(r27)
    li r8, 0x6
    lwz r7, 0x14(r1)
    li r10, 0x7
    bl HSD_TExpColorIn
    b lbl_801AA120
lbl_801A9FA8:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    li r0, 0x0
    mr r3, r31
    stw r0, 0x8(r1)
    li r4, 0x7
    li r5, 0x0
    li r6, 0x1
    lwz r7, 0x0(r27)
    li r8, 0x1
    lwz r9, 0x14(r1)
    li r10, 0x7
    bl HSD_TExpColorIn
    b lbl_801AA120
lbl_801A9FF0:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    lwz r0, 0x14(r1)
    mr r3, r31
    li r4, 0x7
    li r5, 0x0
    stw r0, 0x8(r1)
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
    b lbl_801AA120
lbl_801AA038:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    lwz r0, 0x0(r27)
    mr r3, r31
    li r4, 0x7
    li r5, 0x0
    stw r0, 0x8(r1)
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
    b lbl_801AA120
lbl_801AA080:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    lwz r0, 0x0(r27)
    mr r3, r31
    li r4, 0x1
    li r6, 0x7
    stw r0, 0x8(r1)
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    lwz r5, 0x14(r1)
    li r10, 0x1
    bl HSD_TExpColorIn
    b lbl_801AA120
lbl_801AA0C8:
    mr r3, r31
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    lwz r0, 0x0(r27)
    mr r3, r31
    li r4, 0x1
    li r6, 0x7
    stw r0, 0x8(r1)
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    lwz r5, 0x14(r1)
    li r10, 0x1
    bl HSD_TExpColorIn
    b lbl_801AA120
lbl_801AA110:
    la r3, lbl_80276C08(r13)
    li r4, 0x576
    la r5, lbl_80276C20(r13)
    bl __assert
lbl_801AA120:
    cmpwi r30, 0x0
    stw r31, 0x0(r27)
    bne lbl_801AA3D4
    lwz r3, 0x4c(r26)
    lis r0, 0x40
    rlwinm r3, r3, 0, 8, 11
    cmpw r3, r0
    beq lbl_801AA2A0
    bge lbl_801AA180
    lis r0, 0x20
    cmpw r3, r0
    beq lbl_801AA1F8
    bge lbl_801AA170
    lis r0, 0x10
    cmpw r3, r0
    beq lbl_801AA1B0
    bge lbl_801AA3C0
    cmpwi r3, 0x0
    beq lbl_801AA2E8
    b lbl_801AA3C0
lbl_801AA170:
    lis r0, 0x30
    cmpw r3, r0
    beq lbl_801AA258
    b lbl_801AA3C0
lbl_801AA180:
    lis r0, 0x60
    cmpw r3, r0
    beq lbl_801AA330
    bge lbl_801AA1A0
    lis r0, 0x50
    cmpw r3, r0
    beq lbl_801AA2E8
    b lbl_801AA3C0
lbl_801AA1A0:
    lis r0, 0x70
    cmpw r3, r0
    beq lbl_801AA378
    b lbl_801AA3C0
lbl_801AA1B0:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    lwz r7, 0x10(r1)
    li r0, 0x0
    mr r3, r31
    li r4, 0x5
    stw r0, 0x8(r1)
    mr r9, r7
    li r6, 0x5
    li r8, 0x5
    lwz r5, 0x0(r28)
    li r10, 0x7
    bl HSD_TExpAlphaIn
    b lbl_801AA3D0
lbl_801AA1F8:
    mr r6, r29
    addi r3, r26, 0x50
    li r4, 0x6
    li r5, 0x3
    bl HSD_TExpCnst
    mr r26, r3
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    li r0, 0x0
    mr r3, r31
    stw r0, 0x8(r1)
    mr r9, r26
    li r4, 0x5
    li r6, 0x5
    lwz r5, 0x0(r28)
    li r8, 0x6
    lwz r7, 0x10(r1)
    li r10, 0x7
    bl HSD_TExpAlphaIn
    b lbl_801AA3D0
lbl_801AA258:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    li r0, 0x0
    mr r3, r31
    stw r0, 0x8(r1)
    li r4, 0x7
    li r5, 0x0
    li r6, 0x5
    lwz r7, 0x0(r28)
    li r8, 0x5
    lwz r9, 0x10(r1)
    li r10, 0x7
    bl HSD_TExpAlphaIn
    b lbl_801AA3D0
lbl_801AA2A0:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    lwz r0, 0x10(r1)
    mr r3, r31
    li r4, 0x7
    li r5, 0x0
    stw r0, 0x8(r1)
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x5
    bl HSD_TExpAlphaIn
    b lbl_801AA3D0
lbl_801AA2E8:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    lwz r0, 0x0(r28)
    mr r3, r31
    li r4, 0x7
    li r5, 0x0
    stw r0, 0x8(r1)
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x5
    bl HSD_TExpAlphaIn
    b lbl_801AA3D0
lbl_801AA330:
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    lwz r0, 0x0(r28)
    mr r3, r31
    li r4, 0x5
    li r6, 0x7
    stw r0, 0x8(r1)
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    lwz r5, 0x10(r1)
    li r10, 0x5
    bl HSD_TExpAlphaIn
    b lbl_801AA3D0
lbl_801AA378:
    mr r3, r31
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    lwz r0, 0x0(r28)
    mr r3, r31
    li r4, 0x5
    li r6, 0x7
    stw r0, 0x8(r1)
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    lwz r5, 0x10(r1)
    li r10, 0x5
    bl HSD_TExpAlphaIn
    b lbl_801AA3D0
lbl_801AA3C0:
    la r3, lbl_80276C08(r13)
    li r4, 0x5b0
    la r5, lbl_80276C20(r13)
    bl __assert
lbl_801AA3D0:
    stw r31, 0x0(r28)
lbl_801AA3D4:
    addi r11, r1, 0x40
    bl _restgpr_25
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void HSD_TObjAssignResources() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    mr. r25, r3
    li r30, 0x0
    li r29, 0x0
    li r28, 0x8
    li r27, 0x0
    li r26, 0x0
    bne lbl_801AA424
    li r3, 0x0
    b lbl_801AA634
lbl_801AA424:
    mr r4, r25
    b lbl_801AA454
lbl_801AA42C:
    lwz r3, 0x4c(r4)
    clrlwi r0, r3, 28
    cmplwi r0, 0x4
    bne lbl_801AA444
    mr r26, r4
    b lbl_801AA450
lbl_801AA444:
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_801AA450
    mr r27, r4
lbl_801AA450:
    lwz r4, 0x8(r4)
lbl_801AA454:
    cmplwi r4, 0x0
    bne lbl_801AA42C
    cmplwi r26, 0x0
    beq lbl_801AA468
    li r28, 0x7
lbl_801AA468:
    cmplwi r27, 0x0
    beq lbl_801AA474
    subi r28, r28, 0x2
lbl_801AA474:
    mr r31, r25
    b lbl_801AA590
lbl_801AA47C:
    lwz r3, 0x4c(r31)
    clrlwi r0, r3, 28
    cmplwi r0, 0x4
    bne lbl_801AA4A0
    cmplw r31, r26
    beq lbl_801AA58C
    li r0, 0xff
    stw r0, 0xc(r31)
    b lbl_801AA58C
lbl_801AA4A0:
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_801AA4BC
    cmplw r31, r27
    beq lbl_801AA58C
    li r0, 0xff
    stw r0, 0xc(r31)
    b lbl_801AA58C
lbl_801AA4BC:
    cmplw r30, r28
    bge lbl_801AA584
    mr r3, r30
    addi r30, r30, 0x1
    bl HSD_Index2TexMap
    stw r3, 0xc(r31)
    lwz r0, 0xc(r31)
    cmplwi r0, 0x7
    bgt lbl_801AA538
    lis r3, jumptable_80218DA8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80218DA8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x40
    b lbl_801AA550
    li r0, 0x43
    b lbl_801AA550
    li r0, 0x46
    b lbl_801AA550
    li r0, 0x49
    b lbl_801AA550
    li r0, 0x4c
    b lbl_801AA550
    li r0, 0x4f
    b lbl_801AA550
    li r0, 0x52
    b lbl_801AA550
    li r0, 0x55
    b lbl_801AA550
lbl_801AA538:
    lis r4, lbl_80218BF0@ha
    la r3, lbl_80276C08(r13)
    addi r5, r4, lbl_80218BF0@l
    li r4, 0x258
    bl HSD_Panic
    li r0, 0x0
lbl_801AA550:
    stw r0, 0x14(r31)
    lwz r0, 0x4c(r31)
    clrlwi r0, r0, 28
    cmpwi r0, 0x4
    bge lbl_801AA58C
    cmpwi r0, 0x1
    bge lbl_801AA570
    b lbl_801AA58C
lbl_801AA570:
    mr r3, r29
    addi r29, r29, 0x1
    bl HSD_Index2TexCoord
    stw r3, 0xa4(r31)
    b lbl_801AA58C
lbl_801AA584:
    li r0, 0xff
    stw r0, 0xc(r31)
lbl_801AA58C:
    lwz r31, 0x8(r31)
lbl_801AA590:
    cmplwi r31, 0x0
    bne lbl_801AA47C
    b lbl_801AA5D4
lbl_801AA59C:
    lwz r0, 0xc(r25)
    cmpwi r0, 0xff
    beq lbl_801AA5D0
    lwz r3, 0x4c(r25)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_801AA5D0
    clrlwi. r0, r3, 28
    beq lbl_801AA5C0
    b lbl_801AA5D0
lbl_801AA5C0:
    mr r3, r29
    addi r29, r29, 0x1
    bl HSD_Index2TexCoord
    stw r3, 0xa4(r25)
lbl_801AA5D0:
    lwz r25, 0x8(r25)
lbl_801AA5D4:
    cmplwi r25, 0x0
    bne lbl_801AA59C
    cmplwi r27, 0x0
    beq lbl_801AA60C
    mr r3, r30
    addi r30, r30, 0x1
    bl HSD_Index2TexMap
    stw r3, 0xc(r27)
    li r0, 0x39
    mr r3, r29
    stw r0, 0x14(r27)
    bl HSD_Index2TexCoord
    stw r3, 0xa4(r27)
    addi r29, r29, 0x2
lbl_801AA60C:
    cmplwi r26, 0x0
    beq lbl_801AA630
    mr r3, r30
    bl HSD_Index2TexMap
    stw r3, 0xc(r26)
    mr r3, r29
    addi r29, r29, 0x1
    bl HSD_Index2TexCoord
    stw r3, 0xa4(r26)
lbl_801AA630:
    mr r3, r29
lbl_801AA634:
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_TObjSetup() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    addi r11, r1, 0x90
    bl _savegpr_22
    mr. r23, r3
    lis r4, lbl_80218B30@ha
    addi r31, r4, lbl_80218B30@l
    li r29, 0x0
    li r22, 0x0
    li r28, 0x0
    stw r23, lbl_802778C4(r13)
    li r27, 0x10
    beq lbl_801AA910
    bl HSD_TObjAssignResources
    cmpwi r3, 0x0
    ble lbl_801AA908
    subi r3, r3, 0x1
    bl HSD_Index2TexCoord
    bl HSD_StateRegisterTexGen
    b lbl_801AA908
lbl_801AA6A0:
    lwz r0, 0xc(r23)
    lwz r26, 0x58(r23)
    cmpwi r0, 0xff
    beq lbl_801AA904
    mr r3, r23
    bl TObjSetupMtx
    cmplwi r26, 0x0
    bne lbl_801AA6D0
    addi r5, r31, 0x2a8
    la r3, lbl_80276C08(r13)
    li r4, 0x644
    bl __assert
lbl_801AA6D0:
    lwz r0, 0x0(r26)
    cmplwi r0, 0x0
    bne lbl_801AA6EC
    addi r5, r31, 0x2b4
    la r3, lbl_80276C08(r13)
    li r4, 0x645
    bl __assert
lbl_801AA6EC:
    lwz r30, 0x60(r23)
    cmplwi r30, 0x0
    beq lbl_801AA6FC
    b lbl_801AA700
lbl_801AA6FC:
    addi r30, r31, 0x298
lbl_801AA700:
    lwz r0, 0x8(r26)
    lwz r25, 0x0(r30)
    cmpwi r0, 0xb
    bge lbl_801AA728
    cmpwi r0, 0x7
    beq lbl_801AA8B0
    bge lbl_801AA734
    cmpwi r0, 0x0
    bge lbl_801AA87C
    b lbl_801AA8B0
lbl_801AA728:
    cmpwi r0, 0xe
    beq lbl_801AA87C
    b lbl_801AA8B0
lbl_801AA734:
    lbz r0, 0x70(r23)
    cmplwi r0, 0xff
    beq lbl_801AA750
    lwz r3, 0x6c(r23)
    rlwinm r0, r0, 2, 22, 29
    lwzx r24, r3, r0
    b lbl_801AA754
lbl_801AA750:
    lwz r24, 0x5c(r23)
lbl_801AA754:
    cmplwi r24, 0x0
    bne lbl_801AA76C
    la r3, lbl_80276C08(r13)
    li r4, 0x655
    la r5, lbl_80276C24(r13)
    bl __assert
lbl_801AA76C:
    addi r5, r1, 0x1c
    li r6, 0x0
    mtctr r29
    cmpwi r29, 0x0
    ble lbl_801AA7B0
lbl_801AA780:
    lwz r3, 0x0(r5)
    li r4, 0x1
    lhz r0, 0xc(r24)
    lhz r3, 0xc(r3)
    cmplw r3, r0
    bne lbl_801AA79C
    li r4, 0x0
lbl_801AA79C:
    cmpwi r4, 0x0
    beq lbl_801AA7B0
    addi r5, r5, 0x4
    addi r6, r6, 0x1
    bdnz lbl_801AA780
lbl_801AA7B0:
    cmpw r6, r29
    bge lbl_801AA7D0
    slwi r0, r6, 2
    addi r3, r1, 0x1c
    lwzx r3, r3, r0
    lwz r0, 0x8(r3)
    stw r0, 0x8(r24)
    b lbl_801AA834
lbl_801AA7D0:
    cmpwi r29, 0x8
    bge lbl_801AA82C
    lhz r0, 0xc(r24)
    cmplwi r0, 0x100
    ble lbl_801AA7F0
    stw r27, 0x8(r24)
    addi r27, r27, 0x1
    b lbl_801AA7F8
lbl_801AA7F0:
    stw r28, 0x8(r24)
    addi r28, r28, 0x1
lbl_801AA7F8:
    lwz r4, 0x0(r24)
    addi r3, r1, 0x10
    lwz r5, 0x4(r24)
    lhz r6, 0xc(r24)
    bl GXInitTlutObj
    lwz r4, 0x8(r24)
    addi r3, r1, 0x10
    bl GXLoadTlut
    addi r3, r1, 0x1c
    addi r29, r29, 0x1
    stwx r24, r3, r22
    addi r22, r22, 0x4
    b lbl_801AA834
lbl_801AA82C:
    li r0, 0x0
    stw r0, 0x8(r24)
lbl_801AA834:
    lwz r0, 0x8(r24)
    addi r3, r1, 0x3c
    stw r0, 0x8(r1)
    lwz r6, 0xc(r26)
    lwz r4, 0x0(r26)
    neg r0, r6
    lhz r5, 0x4(r26)
    or r0, r0, r6
    lhz r6, 0x6(r26)
    lwz r7, 0x8(r26)
    srwi r10, r0, 31
    lwz r8, 0x40(r23)
    lwz r9, 0x44(r23)
    bl GXInitTexObjCI
    cmpwi r25, 0x5
    bne lbl_801AA8C0
    li r25, 0x3
    b lbl_801AA8C0
lbl_801AA87C:
    lwz r6, 0xc(r26)
    addi r3, r1, 0x3c
    lwz r4, 0x0(r26)
    neg r0, r6
    lhz r5, 0x4(r26)
    or r0, r0, r6
    lhz r6, 0x6(r26)
    lwz r7, 0x8(r26)
    srwi r10, r0, 31
    lwz r8, 0x40(r23)
    lwz r9, 0x44(r23)
    bl GXInitTexObj
    b lbl_801AA8C0
lbl_801AA8B0:
    la r3, lbl_80276C08(r13)
    li r4, 0x691
    la r5, lbl_80276C20(r13)
    bl __assert
lbl_801AA8C0:
    lwz r0, 0xc(r26)
    cmplwi r0, 0x0
    bne lbl_801AA8D0
    clrlwi r25, r25, 31
lbl_801AA8D0:
    lwz r5, 0x54(r23)
    mr r4, r25
    lfs f1, 0x10(r26)
    addi r3, r1, 0x3c
    lfs f2, 0x14(r26)
    lfs f3, 0x4(r30)
    lbz r6, 0x8(r30)
    lbz r7, 0x9(r30)
    lwz r8, 0xc(r30)
    bl GXInitTexObjLOD
    lwz r4, 0xc(r23)
    addi r3, r1, 0x3c
    bl GXLoadTexObj
lbl_801AA904:
    lwz r23, 0x8(r23)
lbl_801AA908:
    cmplwi r23, 0x0
    bne lbl_801AA6A0
lbl_801AA910:
    addi r11, r1, 0x90
    bl _restgpr_22
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void HSD_TGTex2Index() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    subi r0, r3, 0x4
    cmplwi r0, 0x7
    bgt lbl_801AA998
    lis r3, jumptable_80218DFC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80218DFC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_801AA9AC
    li r3, 0x1
    b lbl_801AA9AC
    li r3, 0x2
    b lbl_801AA9AC
    li r3, 0x3
    b lbl_801AA9AC
    li r3, 0x4
    b lbl_801AA9AC
    li r3, 0x5
    b lbl_801AA9AC
    li r3, 0x6
    b lbl_801AA9AC
    li r3, 0x7
    b lbl_801AA9AC
lbl_801AA998:
    la r3, lbl_80276C08(r13)
    li r4, 0x6bf
    la r5, lbl_80276C20(r13)
    bl __assert
    li r3, 0x4
lbl_801AA9AC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_TexCoordID2TexGenSrc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x7
    stw r0, 0x14(r1)
    bgt lbl_801AAA20
    lis r4, jumptable_80218E1C@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80218E1C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0xc
    b lbl_801AAA34
    li r3, 0xd
    b lbl_801AAA34
    li r3, 0xe
    b lbl_801AAA34
    li r3, 0xf
    b lbl_801AAA34
    li r3, 0x10
    b lbl_801AAA34
    li r3, 0x11
    b lbl_801AAA34
    li r3, 0x12
    b lbl_801AAA34
lbl_801AAA20:
    la r3, lbl_80276C08(r13)
    li r4, 0x6e4
    la r5, lbl_80276C20(r13)
    bl __assert
    li r3, 0xc
lbl_801AAA34:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_TexCoord2Index() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x7
    stw r0, 0x14(r1)
    bgt lbl_801AAAB0
    lis r4, jumptable_80218E3C@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80218E3C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_801AAAC4
    li r3, 0x1
    b lbl_801AAAC4
    li r3, 0x2
    b lbl_801AAAC4
    li r3, 0x3
    b lbl_801AAAC4
    li r3, 0x4
    b lbl_801AAAC4
    li r3, 0x5
    b lbl_801AAAC4
    li r3, 0x6
    b lbl_801AAAC4
    li r3, 0x7
    b lbl_801AAAC4
lbl_801AAAB0:
    la r3, lbl_80276C08(r13)
    li r4, 0x70a
    la r5, lbl_80276C20(r13)
    bl __assert
    li r3, 0x0
lbl_801AAAC4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_Index2TexCoord() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x7
    stw r0, 0x14(r1)
    bgt lbl_801AAB40
    lis r4, jumptable_80218E5C@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80218E5C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_801AAB54
    li r3, 0x1
    b lbl_801AAB54
    li r3, 0x2
    b lbl_801AAB54
    li r3, 0x3
    b lbl_801AAB54
    li r3, 0x4
    b lbl_801AAB54
    li r3, 0x5
    b lbl_801AAB54
    li r3, 0x6
    b lbl_801AAB54
    li r3, 0x7
    b lbl_801AAB54
lbl_801AAB40:
    la r3, lbl_80276C08(r13)
    li r4, 0x722
    la r5, lbl_80276C20(r13)
    bl __assert
    li r3, 0x0
lbl_801AAB54:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_TexMtx2Index() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    subi r0, r3, 0x1e
    cmplwi r0, 0x1e
    bgt lbl_801AABEC
    lis r3, jumptable_80218EA0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80218EA0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_801AAC04
    li r3, 0x1
    b lbl_801AAC04
    li r3, 0x2
    b lbl_801AAC04
    li r3, 0x3
    b lbl_801AAC04
    li r3, 0x4
    b lbl_801AAC04
    li r3, 0x5
    b lbl_801AAC04
    li r3, 0x6
    b lbl_801AAC04
    li r3, 0x7
    b lbl_801AAC04
    li r3, 0x8
    b lbl_801AAC04
    li r3, 0x9
    b lbl_801AAC04
    li r3, 0xa
    b lbl_801AAC04
lbl_801AABEC:
    lis r4, lbl_80218E7C@ha
    la r3, lbl_80276C08(r13)
    addi r5, r4, lbl_80218E7C@l
    li r4, 0x74f
    bl HSD_Panic
    li r3, -0x1
lbl_801AAC04:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_Index2TexMtx() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0xa
    stw r0, 0x14(r1)
    bgt lbl_801AAC98
    lis r4, jumptable_80218F48@ha
    slwi r0, r3, 2
    addi r4, r4, jumptable_80218F48@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r3, 0x1e
    b lbl_801AACC0
    li r3, 0x21
    b lbl_801AACC0
    li r3, 0x24
    b lbl_801AACC0
    li r3, 0x27
    b lbl_801AACC0
    li r3, 0x2a
    b lbl_801AACC0
    li r3, 0x2d
    b lbl_801AACC0
    li r3, 0x30
    b lbl_801AACC0
    li r3, 0x33
    b lbl_801AACC0
    li r3, 0x36
    b lbl_801AACC0
    li r3, 0x39
    b lbl_801AACC0
    li r3, 0x3c
    b lbl_801AACC0
lbl_801AAC98:
    lis r5, lbl_80218F1C@ha
    mr r4, r3
    addi r3, r5, lbl_80218F1C@l
    crclr 6
    bl OSReport
    la r3, lbl_80276C08(r13)
    li r4, 0x76f
    la r5, lbl_80276C2C(r13)
    bl HSD_Panic
    li r3, 0x3c
lbl_801AACC0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_Index2TexMap() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x7
    stw r0, 0x14(r1)
    bgt lbl_801AAD3C
    lis r4, jumptable_80218F74@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80218F74@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_801AAD50
    li r3, 0x1
    b lbl_801AAD50
    li r3, 0x2
    b lbl_801AAD50
    li r3, 0x3
    b lbl_801AAD50
    li r3, 0x4
    b lbl_801AAD50
    li r3, 0x5
    b lbl_801AAD50
    li r3, 0x6
    b lbl_801AAD50
    li r3, 0x7
    b lbl_801AAD50
lbl_801AAD3C:
    la r3, lbl_80276C08(r13)
    li r4, 0x795
    la r5, lbl_80276C20(r13)
    bl __assert
    li r3, 0x0
lbl_801AAD50:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_TexMap2Index() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x7
    stw r0, 0x14(r1)
    bgt lbl_801AADCC
    lis r4, jumptable_80218F94@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80218F94@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_801AADE0
    li r3, 0x1
    b lbl_801AADE0
    li r3, 0x2
    b lbl_801AADE0
    li r3, 0x3
    b lbl_801AADE0
    li r3, 0x4
    b lbl_801AADE0
    li r3, 0x5
    b lbl_801AADE0
    li r3, 0x6
    b lbl_801AADE0
    li r3, 0x7
    b lbl_801AADE0
lbl_801AADCC:
    la r3, lbl_80276C08(r13)
    li r4, 0x7ad
    la r5, lbl_80276C20(r13)
    bl __assert
    li r3, 0x0
lbl_801AADE0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (02/10/26 14:22) — T5.47: C del port de tobj3.c (texturas de HSD): reparto de recursos de GX entre las TObj de la
 * lista (mapa, matriz y coordenada; la de toon y la de bump al final), la etapa TEV de cada textura (TObjMakeTExp,
 * método +0x44 de hsdTObj) y las conversiones de índices de GX. Las funciones GX/PSMTX son shims del port. */
#include <math.h>
#include "sysdolphin/mobj.h"
#include "guest/ppcfp.h"

/* campos de HSD_TObj que mobj.h deja en el relleno o con nombre antiguo */
#define TOBJ_MAPID(t)  ((t)->unk0C)                                /* 0x0C GXTexMapID (0xFF = sin recurso) */
#define TOBJ_MTXID(t)  ((t)->mtx_dirty)                            /* 0x14 GXTexMtx */
#define TOBJ_COORD(t)  (((gu32*)((u8*)(t) + 0xA4))->v)             /* 0xA4 GXTexCoordID */
#define TOBJ_MTX(t)    ((gf32*)((u8*)(t) + 0x74))                  /* 0x74 Mtx de la textura */
#define TOBJ_TOON      4u          /* (flags & 0xF) == TEX_COORD_TOON */
#define TOBJ_BUMP      0x01000000u /* TEX_BUMP */
#define TEXP(v)        GP_RAW(void, (v))                           /* entrada TExp (dirección o -1/-2) */

extern char lbl_80218BF0[];                /* "unexpected texmap id.\n" */
extern char lbl_80218E7C[];                /* "specified texmtx id desn't exist.\n" */
extern char lbl_80218F1C[];                /* "texmtx index exceed hardware limit (%d).\n" */
extern char lbl_80276C08[7];               /* "tobj.c" */
extern char lbl_80276C20[2];               /* "0" */
extern char lbl_80276C2C[4];               /* "" */

void __assert(char* file, int line, char* cond);
void HSD_Panic(char* file, int line, char* msg);
void* HSD_TExpTev(void* list);
void HSD_TExpOrder(void* tev, HSD_TObj* tobj, u32 chan);
void HSD_TExpColorOp(void* tev, u32 op, u32 bias, u32 scale, u32 clamp);
void HSD_TExpAlphaOp(void* tev, u32 op, u32 bias, u32 scale, u32 clamp);
void HSD_TExpColorIn(void* tev, u32 sel_a, void* exp_a, u32 sel_b, void* exp_b, u32 sel_c, void* exp_c, u32 sel_d,
                     void* exp_d);
void HSD_TExpAlphaIn(void* tev, u32 sel_a, void* exp_a, u32 sel_b, void* exp_b, u32 sel_c, void* exp_c, u32 sel_d,
                     void* exp_d);
void* HSD_TExpCnst(void* val, u32 comp, u32 ctype, void* list);

s32 HSD_TObjAssignResources(HSD_TObj* tobj);
void TObjMakeTExp(HSD_TObj* tobj, u32 flags, u32 done, void* c, void* a, void* list);
/* el asm de TObjMakeTExp también pasa en r8 «ya hecho», pero MakeColorGenTExp no lo lee */
void MakeColorGenTExp(u32 flags, HSD_TObj* tobj, gu32* tc, gu32* ta, void* list);
u32 HSD_TexMapID2PTTexMtx(u32 id);
void MakeTextureMtx(HSD_TObj* tobj);
void HSD_TObjSetupTextureCoordGen(HSD_TObj* tobj);
void HSD_TObjSetupVolatileTev(HSD_TObj* tobj, u32 rendermode);
u32 HSD_TGTex2Index(u32 tg);
u32 HSD_TexCoordID2TexGenSrc(u32 coord);
u32 HSD_TexCoord2Index(u32 coord);
u32 HSD_Index2TexCoord(u32 idx);
s32 HSD_TexMtx2Index(u32 mtx);
u32 HSD_Index2TexMtx(u32 idx);
u32 HSD_Index2TexMap(u32 idx);
u32 HSD_TexMap2Index(u32 map);

/* RKO (02/10/26 14:22) — T5.47: reparto de mapas, matrices y coordenadas de GX; devuelve el nº de coordenadas usadas */
s32 HSD_TObjAssignResources(HSD_TObj* tobj_top) {
    HSD_TObj* t;
    HSD_TObj* toon = NULL;
    HSD_TObj* bump = NULL;
    u32 texmap_no = 0;
    u32 coord_no = 0;
    u32 limit = 8;

    if (tobj_top == NULL) return 0;
    for (t = tobj_top; t != NULL; t = DP(HSD_TObj, t->next)) {
        u32 f = t->flags;

        if ((f & 0xF) == TOBJ_TOON) {
            toon = t;
        } else if (f & TOBJ_BUMP) {
            bump = t;
        }
    }
    if (toon != NULL) limit = 7;
    if (bump != NULL) limit -= 2;

    for (t = tobj_top; t != NULL; t = DP(HSD_TObj, t->next)) {
        u32 f = t->flags;

        if ((f & 0xF) == TOBJ_TOON) {
            if (t != toon) TOBJ_MAPID(t) = 0xFF;
            continue;
        }
        if (f & TOBJ_BUMP) {
            if (t != bump) TOBJ_MAPID(t) = 0xFF;
            continue;
        }
        if (texmap_no < limit) {
            u32 id, mtx;
            s32 m;

            TOBJ_MAPID(t) = HSD_Index2TexMap(texmap_no++);
            id = TOBJ_MAPID(t);
            if (id <= 7) {
                mtx = 0x40 + 3 * id; /* GX_TEXMTX0 + 3·n */
            } else {
                HSD_Panic(lbl_80276C08, 0x258, lbl_80218BF0);
                mtx = 0;
            }
            TOBJ_MTXID(t) = mtx;
            m = (s32)(t->flags & 0xF);
            if (m < 4 && m >= 1) TOBJ_COORD(t) = HSD_Index2TexCoord(coord_no++);
        } else {
            TOBJ_MAPID(t) = 0xFF;
        }
    }
    for (t = tobj_top; t != NULL; t = DP(HSD_TObj, t->next)) {
        if ((s32)TOBJ_MAPID(t) != 0xFF && !(t->flags & TOBJ_BUMP) && (t->flags & 0xF) == 0) {
            TOBJ_COORD(t) = HSD_Index2TexCoord(coord_no++);
        }
    }
    if (bump != NULL) {
        TOBJ_MAPID(bump) = HSD_Index2TexMap(texmap_no++);
        TOBJ_MTXID(bump) = 0x39;
        TOBJ_COORD(bump) = HSD_Index2TexCoord(coord_no);
        coord_no += 2;
    }
    if (toon != NULL) {
        TOBJ_MAPID(toon) = HSD_Index2TexMap(texmap_no);
        TOBJ_COORD(toon) = HSD_Index2TexCoord(coord_no++);
    }
    return (s32)coord_no;
}

/* RKO (02/10/26 14:28) — T5.47: matriz de textura de GX (GX_PTTEXMTX0 + 3·n) del mapa; fuera de rango, pánico y 0 */
u32 HSD_TexMapID2PTTexMtx(u32 id) {
    if (id <= 7) return 0x40 + 3 * id;
    HSD_Panic(lbl_80276C08, 0x258, lbl_80218BF0);
    return 0;
}

/* RKO (02/10/26 14:28) — T5.47: matriz de la textura (método +0x3C de hsdTObj) en tobj+0x74: traslación (−x, −(y +
 * 1/(repeat_t/scale.y) si wrap_t es espejo), z), rotación (x, y, −z) y escala repeat/scale (0 si |scale| < 1e-10). */
void HSD_MkRotationMtx(void* mtx, const void* rot);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
void PSMTXScale(f32* m, f32 x, f32 y, f32 z);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);

extern char lbl_80218C28[];                /* "tobj->repeat_s && tobj->repeat_t" */
extern const gf32 lbl_8027BEE0;            /* 0 */
extern const gf32 lbl_8027BEE4;            /* 1 */
extern const gf32 lbl_8027BEEC;            /* 1e-10 */

void MakeTextureMtx(HSD_TObj* tobj) {
    gf32 rot[3];
    gf32 tmp[12];
    f32 sx, sy, sz, off;
    f32* mtx = (f32*)TOBJ_MTX(tobj);

    if (!(tobj->repeat_s != 0 && tobj->repeat_t != 0)) __assert(lbl_80276C08, 0x267, lbl_80218C28);
    if (PPC_FRSP(fabs(tobj->scale.x)) < lbl_8027BEEC.v) { /* bge del asm: un NaN va a la división */
        sx = lbl_8027BEE0.v;
    } else {
        sx = (f32)tobj->repeat_s / tobj->scale.x;
    }
    if (PPC_FRSP(fabs(tobj->scale.y)) < lbl_8027BEEC.v) { /* bge del asm: un NaN va a la división */
        sy = lbl_8027BEE0.v;
    } else {
        sy = (f32)tobj->repeat_t / tobj->scale.y;
    }
    sz = tobj->scale.z;
    rot[0].v = tobj->rotate[0];
    rot[1].v = tobj->rotate[1];
    rot[2].v = -tobj->rotate[2];
    if (tobj->wrap_t == 2) { /* GX_MIRROR */
        off = lbl_8027BEE4.v / ((f32)tobj->repeat_t / tobj->scale.y);
    } else {
        off = lbl_8027BEE0.v;
    }
    PSMTXTrans(mtx, -tobj->translate.x, -(tobj->translate.y + off), tobj->translate.z);
    HSD_MkRotationMtx((void*)tmp, (const void*)rot);
    PSMTXConcat((f32*)tmp, mtx, mtx);
    PSMTXScale((f32*)tmp, sx, sy, sz);
    PSMTXConcat((f32*)tmp, mtx, mtx);
}

/* RKO (02/10/26 14:29) — T5.47: carga de la matriz de textura de la TObj en GX según su tipo de coordenada: rehace la
 * matriz si está sucia (método +0x3C), UV (1: escala ½/−½ y centro), reflejo (2: con el vector de la luz de tipo 1
 * en vista), posición en vista (3: por la inversa de la cámara) y el resto tal cual (bump: con normalización). */
#include "sysdolphin/lobj.h"
void* HSD_CObjGetCurrent(void);
f32* HSD_CObjGetInvViewingMtxPtrDirect(void* cobj); /* HSD_CObj* en cobj.c (tipo local) */
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
void PSVECNormalize(const void* vs, void* vd);
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type);
void TObjSetupMtx(HSD_TObj* tobj);

extern char lbl_80276C18[5];               /* "cobj" */
extern u8 lbl_80218C4C[];                  /* Mtx de reflejo sin luz */
extern const gf32 lbl_8027BEF8;            /* 0.5 */
extern const gf32 lbl_8027BEFC;            /* -0.5 */
extern const gf32 lbl_8027BF00;            /* -1 */
extern const gf64 lbl_8027BF08;            /* -0.5 */

typedef void (*TObjMakeMtxFn)(HSD_TObj* tobj);

void TObjSetupMtx(HSD_TObj* tobj) {
    gf32* t = TOBJ_MTX(tobj);
    gf32 m[12];
    u32 mode;

    if ((tobj->flags & 0xF) == TOBJ_TOON) return;
    if (tobj->flags & 0x80000000u) {
        GFNCALL(TObjMakeMtxFn, HSD_OBJ_INFO(tobj)->m3C)(tobj);
        tobj->flags &= 0x7FFFFFFFu;
    }
    mode = tobj->flags & 0xF;
    if ((s32)mode == 1) { /* UV */
        f32 h = lbl_8027BEF8.v, nh = lbl_8027BEFC.v, z = lbl_8027BEE0.v;
        int r;

        for (r = 0; r < 3; r++) {
            f32 a = t[r * 4 + 0].v, b = t[r * 4 + 1].v;

            m[r * 4 + 0].v = PPC_FMULS(h, a);
            m[r * 4 + 1].v = PPC_FMULS(nh, b);
            m[r * 4 + 2].v = z;
            /* RKO (24/10/26 18:36) — T7.9 (R): las dos sumas con PPC_FADDS en el orden del asm (fadds f0, t2, f0 y fadds f0, t3, f0): con +
             * plano, GCC conmuta el addss y con dos NaN salía el del otro operando (ppcdiff --fifo --strict-nan, HSD_TObjSetup) */
            m[r * 4 + 3].v = PPC_FADDS(t[r * 4 + 3].v, PPC_FADDS(t[r * 4 + 2].v, PPC_FMADDS(h, a, PPC_FMULS(h, b))));
        }
        GXLoadTexMtxImm((void*)m, TOBJ_MTXID(tobj), 0);
    } else if ((s32)mode == 2) { /* reflejo */
        HSD_LObj* lobj = HSD_LObjGetCurrentByType(1);

        if (lobj != NULL) {
            void* cobj = HSD_CObjGetCurrent();
            gf32 v[3], n[3];
            f32 h = lbl_8027BEF8.v;
            f32 x, y, zz;
            int r;

            if (cobj == NULL) __assert(lbl_80276C08, 0x2C2, lbl_80276C18);
            HSD_LObjGetLightVector(lobj, (void*)v);
            PSMTXMultVecSR((f32*)((u8*)cobj + 0x54), (void*)v, (void*)v);
            v[2].v = v[2].v + lbl_8027BF00.v;
            PSVECNormalize((void*)v, (void*)n);
            x = PPC_FRSP((f64)n[0].v * lbl_8027BF08.v);
            y = PPC_FRSP((f64)n[1].v * lbl_8027BF08.v);
            zz = PPC_FRSP((f64)n[2].v * lbl_8027BF08.v);
            for (r = 0; r < 2; r++) {
                f32 a = t[r == 0 ? 0 : 4].v;

                m[r * 4 + 0].v = PPC_FMULS(a, x);
                m[r * 4 + 1].v = PPC_FMULS(a, y);
                m[r * 4 + 2].v = PPC_FMULS(a, zz);
                m[r * 4 + 3].v = PPC_FMADDS(h, a, t[r == 0 ? 3 : 7].v);
            }
            m[8].v = lbl_8027BEE0.v;
            m[9].v = lbl_8027BEE0.v;
            m[10].v = lbl_8027BEE0.v;
            m[11].v = lbl_8027BEE4.v;
            GXLoadTexMtxImm((void*)m, TOBJ_MTXID(tobj), 0);
        } else {
            GXLoadTexMtxImm(lbl_80218C4C, TOBJ_MTXID(tobj), 0);
        }
    } else if ((s32)mode == 3) { /* posición en vista */
        f32* inv = HSD_CObjGetInvViewingMtxPtrDirect(HSD_CObjGetCurrent());

        PSMTXConcat((f32*)t, inv, (f32*)m);
        GXLoadTexMtxImm((void*)m, TOBJ_MTXID(tobj), 0);
    } else {
        GXLoadTexMtxImm((void*)t, TOBJ_MTXID(tobj), (tobj->flags & TOBJ_BUMP) ? 1 : 0);
    }
}

/* RKO (02/10/26 14:28) — T5.47: generación de coordenadas de textura de la lista (GXSetTexCoordGen2 por TObj con
 * recurso; bump: además la coordenada siguiente con el tipo de bump de la primera luz difusa) */
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx);
u32 HSD_LObjGetLightMaskDiffuse(void);
extern gu32 lbl_80218C7C[8];               /* GX_TG_BUMP0..7 */

void HSD_TObjSetupTextureCoordGen(HSD_TObj* tobj) {
    HSD_TObj* t;

    for (t = tobj; t != NULL; t = DP(HSD_TObj, t->next)) {
        u32 f, bump, m;

        if ((s32)TOBJ_MAPID(t) == 0xFF) continue;
        f = t->flags;
        bump = f & TOBJ_BUMP;
        m = f & 0xF;
        if (!bump && m == TOBJ_TOON) {
            GXSetTexCoordGen2(TOBJ_COORD(t), 0xA, t->src, 0x3C, 0, 0x7D);
            continue;
        }
        if ((s32)m == 3) {
            GXSetTexCoordGen2(TOBJ_COORD(t), 0, 0, 0, 0, TOBJ_MTXID(t));
        } else if ((s32)m >= 1 && (s32)m < 3) {
            GXSetTexCoordGen2(TOBJ_COORD(t), 0, 1, 0x1E, 1, TOBJ_MTXID(t));
        } else if (bump) {
            GXSetTexCoordGen2(TOBJ_COORD(t), 1, t->src, TOBJ_MTXID(t), 0, 0x7D);
        } else {
            GXSetTexCoordGen2(TOBJ_COORD(t), 1, t->src, 0x3C, 0, TOBJ_MTXID(t));
        }
        if (bump) {
            u32 mask = HSD_LObjGetLightMaskDiffuse();
            s32 i;
            u32 src;

            for (i = 0; i < 8; i++) {
                if (mask & (1u << i)) break;
            }
            if (i >= 8) i = 0;
            src = HSD_TexCoordID2TexGenSrc(TOBJ_COORD(t));
            GXSetTexCoordGen2(TOBJ_COORD(t) + 1, lbl_80218C7C[i].v, src, 0x3C, 0, 0x7D);
        }
    }
}

/* RKO (02/10/26 14:28) — T5.47: etapas TEV «volátiles» de la lista: bump (dos etapas con la TevDesc estática
 * lbl_80218D10) y, en la primera TObj con 0x100, las etapas de las TObj de coordenada 3 seguidas (lbl_80218C9C), y
 * se acaba ahí. El modo de render no se usa. */
struct HSD_TevDesc;
u32 HSD_StateAssignTev(void);
void HSD_SetupTevStage(struct HSD_TevDesc* desc);
extern u8 lbl_80218C9C[];                  /* HSD_TevDesc estática (reflejo) */
extern u8 lbl_80218D10[];                  /* HSD_TevDesc estática (bump) */
#define TD_U32(d, off) (((gu32*)((d) + (off)))->v)

void HSD_TObjSetupVolatileTev(HSD_TObj* tobj, u32 rendermode) {
    HSD_TObj* t;
    u8* d;

    (void)rendermode;
    for (t = tobj; t != NULL; t = DP(HSD_TObj, t->next)) {
        if ((s32)TOBJ_MAPID(t) == 0xFF) continue;
        if (t->flags & TOBJ_BUMP) {
            d = lbl_80218D10;
            TD_U32(d, 0x8) = HSD_StateAssignTev();
            TD_U32(d, 0xC) = TOBJ_COORD(t);
            TD_U32(d, 0x10) = TOBJ_MAPID(t);
            TD_U32(d, 0x18) = 0;
            TD_U32(d, 0x3C) = 0;
            d[0x34] = 0;
            HSD_SetupTevStage((struct HSD_TevDesc*)d);
            TD_U32(d, 0x8) = HSD_StateAssignTev();
            TD_U32(d, 0x18) = 1;
            TD_U32(d, 0xC) = TOBJ_COORD(t) + 1;
            TD_U32(d, 0x3C) = 1;
            d[0x34] = 1;
            HSD_SetupTevStage((struct HSD_TevDesc*)d);
        }
        if (t->flags & 0x100) {
            HSD_TObj* r;

            d = lbl_80218C9C;
            for (r = t; r != NULL && (r->flags & 0xF) == 3; r = DP(HSD_TObj, r->next)) {
                TD_U32(d, 0x8) = HSD_StateAssignTev();
                TD_U32(d, 0xC) = TOBJ_COORD(r);
                TD_U32(d, 0x10) = TOBJ_MAPID(r);
                HSD_SetupTevStage((struct HSD_TevDesc*)d);
            }
            return;
        }
    }
}

/* RKO (02/10/26 14:26) — T5.47: TEV de textura propia (TObjTev, 0x20 B): constantes de color con HSD_TExpCnst según las
 * entradas que las usan (0x80-0x88 en color, 0x40-0x45 en alfa), una etapa con las 4 entradas de color (si active
 * tiene 0x40000000) y otra con las de alfa (0x80000000); las entradas TEX0/TEX1 piden una etapa previa. Escribe la
 * etapa en *tc / *ta. Una entrada desconocida da aserto y deja su par sel/exp sin escribir (en el asm, basura de pila). */
typedef struct DISC_STRUCT HSD_TObjTev {
    u8 color_op, alpha_op, color_bias, alpha_bias, color_scale, alpha_scale, color_clamp, alpha_clamp; /* 0x00 */
    u8 color_in[4];            /* 0x08 a, b, c, d */
    u8 alpha_in[4];            /* 0x0C */
    u8 konst[4];               /* 0x10 GXColor */
    u8 tev0[4];                /* 0x14 */
    u8 tev1[4];                /* 0x18 */
    u32 active;                /* 0x1C */
} HSD_TObjTev;
GMEM_ASSERT_SIZE(HSD_TObjTev, 0x20);

/* etapa auxiliar: entrada d = (sel, exp) y las demás a cero */
static void* tobj_cnst_stage(void* list, int alpha, u32 sel, void* exp) {
    void* t = HSD_TExpTev(list);

    HSD_TExpOrder(t, NULL, 0xFF);
    if (alpha) {
        HSD_TExpAlphaOp(t, 0, 0, 0, 1);
        HSD_TExpAlphaIn(t, 7, NULL, 7, NULL, 7, NULL, sel, exp);
    } else {
        HSD_TExpColorOp(t, 0, 0, 0, 1);
        HSD_TExpColorIn(t, 7, NULL, 7, NULL, 7, NULL, sel, exp);
    }
    return t;
}

void MakeColorGenTExp(u32 flags, HSD_TObj* tobj, gu32* tc, gu32* ta, void* list) {
    HSD_TObjTev* tev = DP(HSD_TObjTev, tobj->tev);
    int k_rgb = 0, k_r = 0, k_g = 0, k_b = 0, k_a = 0, t0_rgb = 0, t0_a = 0, t1_rgb = 0, t1_a = 0;
    void* c_rgb = NULL;
    void* c_r = NULL;
    void* c_g = NULL;
    void* c_b = NULL;
    void* c_a = NULL;
    void* c_t0rgb = NULL;
    void* c_t0a = NULL;
    void* c_t1rgb = NULL;
    void* c_t1a = NULL;
    void* stage;
    u32 sel[4] = {0, 0, 0, 0};
    void* exp[4] = {NULL, NULL, NULL, NULL};
    int i;

    (void)flags;
    for (i = 0; i < 4; i++) {
        switch (tev->color_in[i]) {
        case 0x80: k_rgb = 1; break;
        case 0x81: k_r = 1; break;
        case 0x82: k_g = 1; break;
        case 0x83: k_b = 1; break;
        case 0x84: k_a = 1; break;
        case 0x85: t0_rgb = 1; break;
        case 0x86: t0_a = 1; break;
        case 0x87: t1_rgb = 1; break;
        case 0x88: t1_a = 1; break;
        }
    }
    for (i = 0; i < 4; i++) {
        switch (tev->alpha_in[i]) {
        case 0x40: k_r = 1; break;
        case 0x41: k_g = 1; break;
        case 0x42: k_b = 1; break;
        case 0x43: k_a = 1; break;
        case 0x44: t0_a = 1; break;
        case 0x45: t1_a = 1; break;
        }
    }
#define TEV_AT(off) ((u8*)DP(HSD_TObjTev, tobj->tev) + (off))
    if (k_rgb) c_rgb = HSD_TExpCnst((u8*)tev + 0x10, 1, 0, list);
    if (k_r) c_r = HSD_TExpCnst(TEV_AT(0x10), 6, 0, list);
    if (k_g) c_g = HSD_TExpCnst(TEV_AT(0x11), 6, 0, list);
    if (k_b) c_b = HSD_TExpCnst(TEV_AT(0x12), 6, 0, list);
    if (k_a) c_a = HSD_TExpCnst(TEV_AT(0x13), 6, 0, list);
    if (t0_rgb) c_t0rgb = HSD_TExpCnst(TEV_AT(0x14), 1, 0, list);
    if (t0_a) c_t0a = HSD_TExpCnst(TEV_AT(0x17), 6, 0, list);
    if (t1_rgb) c_t1rgb = HSD_TExpCnst(TEV_AT(0x18), 1, 0, list);
    if (t1_a) c_t1a = HSD_TExpCnst(TEV_AT(0x1B), 6, 0, list);
#undef TEV_AT

    stage = HSD_TExpTev(list);
    HSD_TExpOrder(stage, tobj, 0xFF);
    if (tev->active & 0x40000000u) {
        for (i = 0; i < 4; i++) {
            switch (tev->color_in[i]) {
            case 0x0F: sel[i] = 7; exp[i] = NULL; break;              /* cero */
            case 0x0C: sel[i] = 8; exp[i] = NULL; break;              /* 1/2 */
            case 0x0D: sel[i] = 0xC; exp[i] = NULL; break;            /* 1 */
            case 0x08: sel[i] = 1; exp[i] = TEXP(0xFFFFFFFFu); break; /* textura */
            case 0x09: sel[i] = 5; exp[i] = TEXP(0xFFFFFFFFu); break; /* alfa de textura */
            case 0x80: sel[i] = 1; exp[i] = c_rgb; break;
            case 0x81: sel[i] = 6; exp[i] = c_r; break;
            case 0x82: sel[i] = 6; exp[i] = c_g; break;
            case 0x83: sel[i] = 6; exp[i] = c_b; break;
            case 0x84: sel[i] = 6; exp[i] = c_a; break;
            case 0x85: sel[i] = 1; exp[i] = tobj_cnst_stage(list, 0, 1, c_t0rgb); break;
            case 0x86: sel[i] = 1; exp[i] = tobj_cnst_stage(list, 0, 6, c_t0a); break;
            case 0x87: sel[i] = 1; exp[i] = tobj_cnst_stage(list, 0, 1, c_t1rgb); break;
            case 0x88: sel[i] = 1; exp[i] = tobj_cnst_stage(list, 0, 6, c_t1a); break;
            default: __assert(lbl_80276C08, 0x4C1, lbl_80276C20); break;
            }
        }
        HSD_TExpColorOp(stage, tev->color_op, tev->color_bias, tev->color_scale, tev->color_clamp);
        HSD_TExpColorIn(stage, sel[0], exp[0], sel[1], exp[1], sel[2], exp[2], sel[3], exp[3]);
        tc->v = GA_RAW(stage);
    }
    if (tev->active & 0x80000000u) {
        for (i = 0; i < 4; i++) {
            sel[i] = 0;
            exp[i] = NULL;
        }
        for (i = 0; i < 4; i++) {
            switch (tev->alpha_in[i]) {
            case 0x07: sel[i] = 7; exp[i] = NULL; break;              /* cero */
            case 0x04: sel[i] = 5; exp[i] = TEXP(0xFFFFFFFFu); break; /* alfa de textura */
            case 0x40: sel[i] = 6; exp[i] = c_r; break;
            case 0x41: sel[i] = 6; exp[i] = c_g; break;
            case 0x42: sel[i] = 6; exp[i] = c_b; break;
            case 0x43: sel[i] = 6; exp[i] = c_a; break;
            case 0x44: sel[i] = 5; exp[i] = tobj_cnst_stage(list, 1, 6, c_t0a); break;
            case 0x45: sel[i] = 5; exp[i] = tobj_cnst_stage(list, 1, 6, c_t1a); break;
            default: __assert(lbl_80276C08, 0x50A, lbl_80276C20); break;
            }
        }
        HSD_TExpAlphaOp(stage, tev->alpha_op, tev->alpha_bias, tev->alpha_scale, tev->alpha_clamp);
        HSD_TExpAlphaIn(stage, sel[0], exp[0], sel[1], exp[1], sel[2], exp[2], sel[3], exp[3]);
        ta->v = GA_RAW(stage);
    }
}

/* RKO (02/10/26 14:22) — T5.47: etapa TEV de la textura (método +0x44 de hsdTObj). c y a apuntan a las entradas de
 * color y alfa acumuladas (palabras de consola con un TExp, -1 = HSD_TEXP_TEX, -2 = HSD_TEXP_RAS); se sustituyen por
 * la etapa nueva. Si la textura ya se mezcló como «hecha» (done & flags & 0x1F0), solo se toca el color. */
void TObjMakeTExp(HSD_TObj* tobj, u32 flags, u32 done, void* c_, void* a_, void* list) {
    gu32* c = (gu32*)c_;
    gu32* a = (gu32*)a_;
    gu32 tc, ta;
    void* tev;
    void* cnst;
    u32 repeat;

    repeat = (done & (tobj->flags & 0x1F0)) != 0;
    tc.v = 0xFFFFFFFFu;
    ta.v = 0xFFFFFFFFu;
    tev = HSD_TExpTev(list);
    if (tobj->tev != 0 && (DP(gu32, tobj->tev + 0x1C)->v & 0xC0000000u)) {
        MakeColorGenTExp(flags, tobj, &tc, &ta, list);
    }
    HSD_TExpOrder(tev, tobj, 0xFF);

    switch (tobj->flags & 0xF0000) { /* colormap */
    case 0x00000: /* NONE */
    case 0x60000: /* PASS */
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 7, NULL, 7, NULL, 7, NULL, 1, TEXP(c->v));
        break;
    case 0x10000: /* ALPHA_MASK */
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 1, TEXP(c->v), 1, TEXP(tc.v), 5, TEXP(ta.v), 7, NULL);
        break;
    case 0x20000: /* RGB_MASK */
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 1, TEXP(c->v), 1, TEXP(tc.v), 1, TEXP(tc.v), 7, NULL);
        break;
    case 0x30000: /* BLEND */
        cnst = HSD_TExpCnst((u8*)tobj + 0x50, 6, 3, list);
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 1, TEXP(c->v), 1, TEXP(tc.v), 6, cnst, 7, NULL);
        break;
    case 0x40000: /* MODULATE */
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 7, NULL, 1, TEXP(c->v), 1, TEXP(tc.v), 7, NULL);
        break;
    case 0x50000: /* REPLACE */
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 7, NULL, 7, NULL, 7, NULL, 1, TEXP(tc.v));
        break;
    case 0x70000: /* ADD */
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 1, TEXP(tc.v), 7, NULL, 7, NULL, 1, TEXP(c->v));
        break;
    case 0x80000: /* SUB */
        HSD_TExpColorOp(tev, 1, 0, 0, 1);
        HSD_TExpColorIn(tev, 1, TEXP(tc.v), 7, NULL, 7, NULL, 1, TEXP(c->v));
        break;
    default:
        __assert(lbl_80276C08, 0x576, lbl_80276C20);
        break;
    }
    c->v = GA_RAW(tev);
    if (repeat) return;

    switch (tobj->flags & 0xF00000) { /* alphamap */
    case 0x000000: /* NONE */
    case 0x500000: /* PASS */
        HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
        HSD_TExpAlphaIn(tev, 7, NULL, 7, NULL, 7, NULL, 5, TEXP(a->v));
        break;
    case 0x100000: /* ALPHA_MASK */
        HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
        HSD_TExpAlphaIn(tev, 5, TEXP(a->v), 5, TEXP(ta.v), 5, TEXP(ta.v), 7, NULL);
        break;
    case 0x200000: /* BLEND */
        cnst = HSD_TExpCnst((u8*)tobj + 0x50, 6, 3, list);
        HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
        HSD_TExpAlphaIn(tev, 5, TEXP(a->v), 5, TEXP(ta.v), 6, cnst, 7, NULL);
        break;
    case 0x300000: /* MODULATE */
        HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
        HSD_TExpAlphaIn(tev, 7, NULL, 5, TEXP(a->v), 5, TEXP(ta.v), 7, NULL);
        break;
    case 0x400000: /* REPLACE */
        HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
        HSD_TExpAlphaIn(tev, 7, NULL, 7, NULL, 7, NULL, 5, TEXP(ta.v));
        break;
    case 0x600000: /* ADD */
        HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
        HSD_TExpAlphaIn(tev, 5, TEXP(ta.v), 7, NULL, 7, NULL, 5, TEXP(a->v));
        break;
    case 0x700000: /* SUB */
        HSD_TExpAlphaOp(tev, 1, 0, 0, 1);
        HSD_TExpAlphaIn(tev, 5, TEXP(ta.v), 7, NULL, 7, NULL, 5, TEXP(a->v));
        break;
    default:
        __assert(lbl_80276C08, 0x5B0, lbl_80276C20);
        break;
    }
    a->v = GA_RAW(tev);
}

/* RKO (02/10/26 14:32) — T5.47: preparar las texturas de la lista en GX: la lista pasa a ser la actual, recursos y
 * nº de coordenadas, y por TObj con mapa: su matriz, el objeto de textura (paleta CI: hasta 8 paletas distintas por
 * llamada, nombres 0.. si caben en 256 entradas y 0x10.. si no), LOD (el de la TObj o el de por defecto) y la carga. */
typedef struct DISC_STRUCT HSD_ImageDesc {
    DISC_PTR(void) image_ptr;  /* 0x00 */
    u16 width;                 /* 0x04 */
    u16 height;                /* 0x06 */
    u32 format;                /* 0x08 */
    u32 mipmap;                /* 0x0C */
    f32 minLOD;                /* 0x10 */
    f32 maxLOD;                /* 0x14 */
} HSD_ImageDesc;
GMEM_ASSERT_SIZE(HSD_ImageDesc, 0x18);

typedef struct DISC_STRUCT HSD_Tlut {
    DISC_PTR(void) lut;        /* 0x00 */
    u32 fmt;                   /* 0x04 */
    u32 tlut_name;             /* 0x08 */
    u16 n_entries;             /* 0x0C */
    u16 pad0E;
} HSD_Tlut;
GMEM_ASSERT_SIZE(HSD_Tlut, 0x10);

typedef struct DISC_STRUCT HSD_TexLODDesc {
    u32 minFilt;               /* 0x00 */
    f32 LODBias;               /* 0x04 */
    u8 bias_clamp;             /* 0x08 */
    u8 edgeLOD;                /* 0x09 */
    u8 pad0A[2];
    u32 max_anisotropy;        /* 0x0C */
} HSD_TexLODDesc;
GMEM_ASSERT_SIZE(HSD_TexLODDesc, 0x10);

void HSD_TObjSetup(HSD_TObj* tobj);
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXInitTexObjCI(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap, u32 tlut_name);
void GXInitTexObjLOD(void* obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp,
                     u8 edge_lod, u32 max_aniso);
void GXInitTlutObj(void* obj, void* lut, u32 fmt, u16 n_entries);
void GXLoadTlut(void* obj, u32 name);
void GXLoadTexObj(void* obj, u32 id);
void HSD_StateRegisterTexGen(s32 coord);

extern GPTR(HSD_TObj) lbl_802778C4;         /* lista de texturas actual */
extern u8 lbl_80218DC8[];                  /* HSD_TexLODDesc por defecto; +0x10 "imagedesc", +0x1C "imagedesc->image_ptr" */
extern char lbl_80276C24[5];               /* "tlut" */

void HSD_TObjSetup(HSD_TObj* tobj) {
    HSD_TObj* t;
    HSD_Tlut* tluts[8];
    s32 n_tlut = 0;
    u32 small_name = 0;
    u32 big_name = 0x10;
    s32 n;

    DP_SET(GV(lbl_802778C4), tobj);
    if (tobj == NULL) return;
    n = HSD_TObjAssignResources(tobj);
    if (n > 0) HSD_StateRegisterTexGen((s32)HSD_Index2TexCoord((u32)(n - 1)));
    for (t = tobj; t != NULL; t = DP(HSD_TObj, t->next)) {
        u32 mapid = TOBJ_MAPID(t);
        HSD_ImageDesc* idesc = DP(HSD_ImageDesc, t->imagedesc);
        HSD_TexLODDesc* lod;
        u32 fmt, min_filt;
        u8 texobj[0x20];

        if ((s32)mapid == 0xFF) continue;
        TObjSetupMtx(t);
        if (idesc == NULL) __assert(lbl_80276C08, 0x644, (char*)lbl_80218DC8 + 0x10);
        if (idesc->image_ptr == 0) __assert(lbl_80276C08, 0x645, (char*)lbl_80218DC8 + 0x1C);
        lod = t->lod != 0 ? DP(HSD_TexLODDesc, t->lod) : (HSD_TexLODDesc*)lbl_80218DC8;
        fmt = idesc->format;
        min_filt = lod->minFilt;
        if ((s32)fmt >= 8 && (s32)fmt <= 10) { /* GX_TF_C4/C8/C14X2 */
            HSD_Tlut* tlut;
            s32 i;

            if (t->tlut_no != 0xFF) {
                tlut = DP(HSD_Tlut, DP(gu32, t->tluttbl + (((u32)t->tlut_no << 2) & 0x3FC))->v);
            } else {
                tlut = DP(HSD_Tlut, t->tlut);
            }
            if (tlut == NULL) __assert(lbl_80276C08, 0x655, lbl_80276C24);
            for (i = 0; i < n_tlut; i++) {
                if (tluts[i]->n_entries == tlut->n_entries) break;
            }
            if (i < n_tlut) {
                tlut->tlut_name = tluts[i]->tlut_name;
            } else if (n_tlut < 8) {
                u8 tlutobj[0xC];

                if (tlut->n_entries > 0x100) {
                    tlut->tlut_name = big_name++;
                } else {
                    tlut->tlut_name = small_name++;
                }
                /* RKO (24/10/26 17:44) — T7.9 (P2): solo en el port. GXInitTlutObj conserva los bits 21-23 de +4 y los
                 * bytes +0xA-0xB, y GXLoadTlut manda +4 a la FIFO (BP 0x64) y copia +8 en la región de TLUT de __GXData:
                 * sin iniciar, era basura de la pila del host. En la consola es basura de su pila; aquí, 0. */
                __builtin_memset(tlutobj, 0, sizeof tlutobj);
                GXInitTlutObj(tlutobj, DP(void, tlut->lut), tlut->fmt, tlut->n_entries);
                GXLoadTlut(tlutobj, tlut->tlut_name);
                tluts[n_tlut++] = tlut;
            } else {
                tlut->tlut_name = 0;
            }
            GXInitTexObjCI(texobj, DP(void, idesc->image_ptr), idesc->width, idesc->height, idesc->format, t->wrap_s,
                           t->wrap_t, idesc->mipmap != 0, tlut->tlut_name);
            if ((s32)min_filt == 5) min_filt = 3;
        } else if (((s32)fmt >= 0 && (s32)fmt <= 6) || (s32)fmt == 0xE) {
            GXInitTexObj(texobj, DP(void, idesc->image_ptr), idesc->width, idesc->height, idesc->format, t->wrap_s,
                         t->wrap_t, idesc->mipmap != 0);
        } else {
            __assert(lbl_80276C08, 0x691, lbl_80276C20);
        }
        if (idesc->mipmap == 0) min_filt &= 1;
        GXInitTexObjLOD(texobj, min_filt, t->mag_filt, idesc->minLOD, idesc->maxLOD, lod->LODBias, lod->bias_clamp,
                        lod->edgeLOD, lod->max_anisotropy);
        GXLoadTexObj(texobj, TOBJ_MAPID(t));
    }
}

/* RKO (02/10/26 14:22) — T5.47: conversiones de índices de GX (tablas de salto del asm; fuera de rango, aserto o pánico
 * y un valor por defecto) */
u32 HSD_TGTex2Index(u32 tg) {
    if (tg - 4 <= 7) return tg - 4; /* GX_TG_TEX0..7 */
    __assert(lbl_80276C08, 0x6BF, lbl_80276C20);
    return 4;
}

u32 HSD_TexCoordID2TexGenSrc(u32 coord) {
    if (coord <= 6) return 0xC + coord; /* GX_TG_TEXCOORD0..6 */
    __assert(lbl_80276C08, 0x6E4, lbl_80276C20);
    return 0xC;
}

u32 HSD_TexCoord2Index(u32 coord) {
    if (coord <= 7) return coord;
    __assert(lbl_80276C08, 0x70A, lbl_80276C20);
    return 0;
}

u32 HSD_Index2TexCoord(u32 idx) {
    if (idx <= 7) return idx;
    __assert(lbl_80276C08, 0x722, lbl_80276C20);
    return 0;
}

s32 HSD_TexMtx2Index(u32 mtx) {
    u32 n = mtx - 0x1E; /* GX_TEXMTX0 = 30, de 3 en 3 */

    if (n <= 0x1E && n % 3 == 0) return (s32)(n / 3);
    HSD_Panic(lbl_80276C08, 0x74F, lbl_80218E7C);
    return -1;
}

u32 HSD_Index2TexMtx(u32 idx) {
    if (idx <= 10) return 0x1E + 3 * idx;
    OSReport(lbl_80218F1C, idx);
    HSD_Panic(lbl_80276C08, 0x76F, lbl_80276C2C);
    return 0x3C;
}

u32 HSD_Index2TexMap(u32 idx) {
    if (idx <= 7) return idx;
    __assert(lbl_80276C08, 0x795, lbl_80276C20);
    return 0;
}

u32 HSD_TexMap2Index(u32 map) {
    if (map <= 7) return map;
    __assert(lbl_80276C08, 0x7AD, lbl_80276C20);
    return 0;
}
#endif
