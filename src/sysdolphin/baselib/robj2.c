/* RKO (30/09/26 22:36) — T5.45: trozo de sysdolphin/baselib/robj.c (0x801C7910-0x801C9898, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): RObj (restricciones de referencia: flags, búsqueda por tipo, animación, posición global, restricciones de dirección y límites, actualización, resolución de referencias, carga, reserva/liberación) y Rvalue (expresiones y bytecode de expresiones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_AObjInterpretAnim();
void HSD_AObjLoadDesc();
void HSD_AObjRemove();
void HSD_AObjReqAnim();
void HSD_Alloc();
void HSD_ByteCodeEval();
void HSD_GetNbBits();
void HSD_IDGetDataFromTable();
void HSD_JObjMakeMatrix();
void HSD_JObjSetupMatrixSub();
void HSD_JObjUnrefThis();
void HSD_MtxGetRotation();
void HSD_MtxGetScale();
void HSD_ObjAlloc();
void HSD_ObjFree();
void HSD_Panic();
void OSReport();
void PSMTXCopy();
void PSQUATDotProduct();
void PSQUATScale();
void PSVECCrossProduct();
void PSVECMag();
void PSVECSubtract();
void __assert();
void _restgpr_24();
void _restgpr_25();
void _restgpr_26();
void _restgpr_27();
void _savegpr_24();
void _savegpr_25();
void _savegpr_26();
void _savegpr_27();
extern u8 jumptable_8021A870[];
extern u8 lbl_80205980[];
extern u8 lbl_8021A858[];
extern u8 lbl_8021A864[];
extern u8 lbl_8021A8E8[];
extern u8 lbl_8021A91C[];
extern u8 lbl_8024CAA0[];
extern u8 lbl_8024CACC[];
extern u8 lbl_80276E18[7];
extern u8 lbl_80276E20[7];
extern u8 lbl_80276E28[5];
extern u8 lbl_80276E30[4];
extern u8 lbl_80276E34[4];
extern u8 lbl_80276E38[4];
extern u8 lbl_80276E3C[7];
extern u8 lbl_80277A10[4];
extern u8 lbl_80277A14[4];
extern const gf64 lbl_8027C1B0;
extern const gf32 lbl_8027C1B8;
extern const gf64 lbl_8027C1C0;
extern const gf32 lbl_8027C1C8;
extern const gf32 lbl_8027C1CC;
extern const gf64 lbl_8027C1D0;
extern const gf64 lbl_8027C1D8;
extern const gf32 lbl_8027C1E0;
extern const gf32 lbl_8027C1E4;
void memset();
void HSD_RObjGetFlags();
void HSD_RObjSetFlags();
void HSD_RObjClearFlags();
void HSD_RObjGetByType();
void RObjUpdateFunc();
void HSD_RObjAnimAll();
void HSD_RObjReqAnimAllByFlags();
void HSD_RObjReqAnimAll();
void HSD_RObjAddAnimAll();
void HSD_RObjGetGlobalPosition();
void resolveCnsDirUp();
void resolveLimits();
void HSD_RObjUpdateAll();
void HSD_RObjResolveRefsAll();
void HSD_RObjLoadDesc();
void HSD_RObjRemoveAll();
void HSD_RObjAlloc();
void HSD_RObjFree();
void expEvaluate();
void dummy_func();
void HSD_RvalueRemoveAll();
void expLoadDesc();
void bcexpLoadDesc();
void HSD_RvalueResolveRefsAll();

asm void HSD_RObjGetFlags() {
    nofralloc
    cmplwi r3, 0x0
    beq lbl_801C7920
    lwz r3, 0x4(r3)
    blr
lbl_801C7920:
    li r3, 0x0
    blr
}

asm void HSD_RObjSetFlags() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r0, 0x4(r3)
    or r0, r0, r4
    stw r0, 0x4(r3)
    blr
}

asm void HSD_RObjClearFlags() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r0, 0x4(r3)
    andc r0, r0, r4
    stw r0, 0x4(r3)
    blr
}

asm void HSD_RObjGetByType() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_801C79A0
    li r3, 0x0
    blr
    b lbl_801C79A0
lbl_801C796C:
    lwz r6, 0x4(r3)
    srwi. r0, r6, 31
    beq lbl_801C799C
    rlwinm r0, r6, 0, 1, 3
    cmplw r0, r4
    bne lbl_801C799C
    cmplwi r5, 0x0
    beqlr
    clrlwi r0, r6, 4
    cmplw r5, r0
    opword 0x40820008 /* bne +8: MWCC lo juntaría con el blr */
    blr
lbl_801C799C:
    lwz r3, 0x0(r3)
lbl_801C79A0:
    cmplwi r3, 0x0
    bne lbl_801C796C
    li r3, 0x0
    blr
}

asm void RObjUpdateFunc() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    cmpwi r4, 0x1
    bnelr
    lfs f1, 0x0(r5)
    lfd f0, lbl_8027C1B0(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801C79E4
    lwz r0, 0x4(r3)
    oris r0, r0, 0x8000
    stw r0, 0x4(r3)
    blr
lbl_801C79E4:
    lwz r0, 0x4(r3)
    clrlwi r0, r0, 1
    stw r0, 0x4(r3)
    blr
}

asm void HSD_RObjAnimAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    beq lbl_801C7A44
    lis r4, RObjUpdateFunc@ha
    mr r30, r3
    addi r31, r4, RObjUpdateFunc@l
    b lbl_801C7A3C
lbl_801C7A20:
    cmplwi r30, 0x0
    beq lbl_801C7A38
    lwz r3, 0x18(r30)
    mr r4, r30
    mr r5, r31
    bl HSD_AObjInterpretAnim
lbl_801C7A38:
    lwz r30, 0x0(r30)
lbl_801C7A3C:
    cmplwi r30, 0x0
    bne lbl_801C7A20
lbl_801C7A44:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_RObjReqAnimAllByFlags() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    stw r30, 0x10(r1)
    mr. r30, r3
    bne lbl_801C7ABC
    b lbl_801C7AC4
    b lbl_801C7AB0
lbl_801C7A88:
    cmplwi r30, 0x0
    beq lbl_801C7AAC
    lwz r3, 0x18(r30)
    cmplwi r3, 0x0
    beq lbl_801C7AAC
    cmplwi r31, 0x0
    beq lbl_801C7AAC
    fmr f1, f31
    bl HSD_AObjReqAnim
lbl_801C7AAC:
    lwz r30, 0x0(r30)
lbl_801C7AB0:
    cmplwi r30, 0x0
    bne lbl_801C7A88
    b lbl_801C7AC4
lbl_801C7ABC:
    rlwinm r31, r4, 0, 24, 24
    b lbl_801C7AB0
lbl_801C7AC4:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_RObjReqAnimAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    mr r31, r3
    bne lbl_801C7B2C
    b lbl_801C7B34
    b lbl_801C7B2C
lbl_801C7B0C:
    cmplwi r31, 0x0
    beq lbl_801C7B28
    lwz r3, 0x18(r31)
    cmplwi r3, 0x0
    beq lbl_801C7B28
    fmr f1, f31
    bl HSD_AObjReqAnim
lbl_801C7B28:
    lwz r31, 0x0(r31)
lbl_801C7B2C:
    cmplwi r31, 0x0
    bne lbl_801C7B0C
lbl_801C7B34:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_RObjAddAnimAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    beq lbl_801C7BC4
    cmplwi r4, 0x0
    bne lbl_801C7B74
    b lbl_801C7BC4
lbl_801C7B74:
    mr r31, r3
    mr r30, r4
    b lbl_801C7BB4
lbl_801C7B80:
    cmplwi r31, 0x0
    beq lbl_801C7BAC
    cmplwi r30, 0x0
    beq lbl_801C7BAC
    lwz r3, 0x18(r31)
    cmplwi r3, 0x0
    beq lbl_801C7BA0
    bl HSD_AObjRemove
lbl_801C7BA0:
    lwz r3, 0x4(r30)
    bl HSD_AObjLoadDesc
    stw r3, 0x18(r31)
lbl_801C7BAC:
    lwz r31, 0x0(r31)
    lwz r30, 0x0(r30)
lbl_801C7BB4:
    cmplwi r31, 0x0
    beq lbl_801C7BC4
    cmplwi r30, 0x0
    bne lbl_801C7B80
lbl_801C7BC4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_RObjGetGlobalPosition() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    addi r11, r1, 0x40
    bl _savegpr_26
    lis r6, lbl_80205980@ha
    mr r27, r4
    addi r7, r6, lbl_80205980@l
    cmplwi r3, 0x0
    lwz r6, 0x0(r7)
    mr r28, r5
    lwz r4, 0x4(r7)
    li r29, 0x0
    lwz r0, 0x8(r7)
    stw r6, 0x8(r1)
    stw r4, 0xc(r1)
    stw r0, 0x10(r1)
    bne lbl_801C7C2C
    li r3, 0x0
    b lbl_801C7D78
lbl_801C7C2C:
    mr r30, r3
    lis r31, 0x1000
    b lbl_801C7D1C
lbl_801C7C38:
    lwz r4, 0x4(r30)
    rlwinm r0, r4, 0, 1, 3
    subf r0, r0, r31
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801C7D18
    clrrwi. r0, r4, 31
    beq lbl_801C7D18
    cntlzw r3, r30
    clrlwi r0, r4, 4
    extrwi r3, r3, 1, 26
    neg r3, r3
    andc r0, r0, r3
    cmplw r27, r0
    bne lbl_801C7D18
    lwz r0, 0x8(r30)
    cmplwi r0, 0x0
    bne lbl_801C7C94
    lis r4, lbl_8021A858@ha
    la r3, lbl_80276E18(r13)
    addi r5, r4, lbl_8021A858@l
    li r4, 0x1f2
    bl __assert
lbl_801C7C94:
    lwz r26, 0x8(r30)
    cmplwi r26, 0x0
    beq lbl_801C7CE0
    bne lbl_801C7CB4
    la r3, lbl_80276E20(r13)
    li r4, 0x25d
    la r5, lbl_80276E28(r13)
    bl __assert
lbl_801C7CB4:
    lwz r4, 0x14(r26)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801C7CD0
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801C7CD0
    li r3, 0x1
lbl_801C7CD0:
    cmpwi r3, 0x0
    beq lbl_801C7CE0
    mr r3, r26
    bl HSD_JObjSetupMatrixSub
lbl_801C7CE0:
    lwz r3, 0x8(r30)
    addi r29, r29, 0x1
    lfs f1, 0x8(r1)
    lfs f0, 0x50(r3)
    lfs f3, 0xc(r1)
    lfs f2, 0x60(r3)
    fadds f4, f1, f0
    lfs f1, 0x10(r1)
    lfs f0, 0x70(r3)
    fadds f2, f3, f2
    stfs f4, 0x8(r1)
    fadds f0, f1, f0
    stfs f2, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_801C7D18:
    lwz r30, 0x0(r30)
lbl_801C7D1C:
    cmplwi r30, 0x0
    bne lbl_801C7C38
    cmpwi r29, 0x0
    beq lbl_801C7D74
    xoris r3, r29, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f1, lbl_8027C1C0(r2)
    stw r0, 0x18(r1)
    lfs f4, lbl_8027C1B8(r2)
    lfd f0, 0x18(r1)
    lfs f2, 0x8(r1)
    fsubs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fdivs f3, f4, f3
    fmuls f2, f3, f2
    fmuls f1, f3, f1
    fmuls f0, f3, f0
    stfs f2, 0x0(r28)
    stfs f1, 0x4(r28)
    stfs f0, 0x8(r28)
lbl_801C7D74:
    mr r3, r29
lbl_801C7D78:
    addi r11, r1, 0x40
    bl _restgpr_26
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void resolveCnsDirUp() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    addi r11, r1, 0xa0
    bl _savegpr_24
    lis r6, lbl_80205980@ha
    mr. r25, r3
    addi r30, r6, lbl_80205980@l
    mr r26, r4
    lwz r10, 0xc(r30)
    mr r27, r5
    lwz r9, 0x10(r30)
    li r29, 0x0
    lwz r8, 0x14(r30)
    lwz r7, 0x18(r30)
    lwz r6, 0x1c(r30)
    lwz r5, 0x20(r30)
    lwz r4, 0x0(r30)
    lwz r3, 0x4(r30)
    lwz r0, 0x8(r30)
    stw r10, 0x64(r1)
    stw r9, 0x68(r1)
    stw r8, 0x6c(r1)
    stw r7, 0x58(r1)
    stw r6, 0x5c(r1)
    stw r5, 0x60(r1)
    stw r4, 0x34(r1)
    stw r3, 0x38(r1)
    stw r0, 0x3c(r1)
    bne lbl_801C7E0C
    b lbl_801C7F54
lbl_801C7E0C:
    mr r28, r25
    lis r31, 0x1000
    b lbl_801C7EFC
lbl_801C7E18:
    lwz r4, 0x4(r28)
    rlwinm r0, r4, 0, 1, 3
    subf r0, r0, r31
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801C7EF8
    clrrwi. r0, r4, 31
    beq lbl_801C7EF8
    cntlzw r3, r28
    clrlwi r0, r4, 4
    extrwi r3, r3, 1, 26
    neg r3, r3
    andc r0, r0, r3
    cmplwi r0, 0x2
    bne lbl_801C7EF8
    lwz r0, 0x8(r28)
    cmplwi r0, 0x0
    bne lbl_801C7E74
    lis r4, lbl_8021A858@ha
    la r3, lbl_80276E18(r13)
    addi r5, r4, lbl_8021A858@l
    li r4, 0x1f2
    bl __assert
lbl_801C7E74:
    lwz r24, 0x8(r28)
    cmplwi r24, 0x0
    beq lbl_801C7EC0
    bne lbl_801C7E94
    la r3, lbl_80276E20(r13)
    li r4, 0x25d
    la r5, lbl_80276E28(r13)
    bl __assert
lbl_801C7E94:
    lwz r4, 0x14(r24)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801C7EB0
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801C7EB0
    li r3, 0x1
lbl_801C7EB0:
    cmpwi r3, 0x0
    beq lbl_801C7EC0
    mr r3, r24
    bl HSD_JObjSetupMatrixSub
lbl_801C7EC0:
    lwz r3, 0x8(r28)
    addi r29, r29, 0x1
    lfs f1, 0x34(r1)
    lfs f0, 0x50(r3)
    lfs f3, 0x38(r1)
    fadds f4, f1, f0
    lfs f2, 0x60(r3)
    lfs f1, 0x3c(r1)
    lfs f0, 0x70(r3)
    fadds f2, f3, f2
    stfs f4, 0x34(r1)
    fadds f0, f1, f0
    stfs f2, 0x38(r1)
    stfs f0, 0x3c(r1)
lbl_801C7EF8:
    lwz r28, 0x0(r28)
lbl_801C7EFC:
    cmplwi r28, 0x0
    bne lbl_801C7E18
    cmpwi r29, 0x0
    beq lbl_801C7F54
    xoris r3, r29, 0x8000
    lis r0, 0x4330
    stw r3, 0x74(r1)
    lfd f1, lbl_8027C1C0(r2)
    stw r0, 0x70(r1)
    lfs f4, lbl_8027C1B8(r2)
    lfd f0, 0x70(r1)
    lfs f2, 0x34(r1)
    fsubs f3, f0, f1
    lfs f1, 0x38(r1)
    lfs f0, 0x3c(r1)
    fdivs f3, f4, f3
    fmuls f2, f3, f2
    fmuls f1, f3, f1
    fmuls f0, f3, f0
    stfs f2, 0x4c(r1)
    stfs f1, 0x50(r1)
    stfs f0, 0x54(r1)
lbl_801C7F54:
    cmpwi r29, 0x0
    beq lbl_801C8360
    lfs f0, 0x50(r26)
    addi r3, r1, 0x4c
    mr r5, r3
    addi r4, r1, 0x40
    stfs f0, 0x40(r1)
    lfs f0, 0x60(r26)
    stfs f0, 0x44(r1)
    lfs f0, 0x70(r26)
    stfs f0, 0x48(r1)
    bl PSVECSubtract
    lwz r4, 0x0(r30)
    cmplwi r25, 0x0
    lwz r3, 0x4(r30)
    li r28, 0x0
    lwz r0, 0x8(r30)
    stw r4, 0x28(r1)
    stw r3, 0x2c(r1)
    stw r0, 0x30(r1)
    bne lbl_801C7FAC
    b lbl_801C80F4
lbl_801C7FAC:
    mr r29, r25
    lis r31, 0x1000
    b lbl_801C809C
lbl_801C7FB8:
    lwz r4, 0x4(r29)
    rlwinm r0, r4, 0, 1, 3
    subf r0, r0, r31
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801C8098
    clrrwi. r0, r4, 31
    beq lbl_801C8098
    cntlzw r3, r29
    clrlwi r0, r4, 4
    extrwi r3, r3, 1, 26
    neg r3, r3
    andc r0, r0, r3
    cmplwi r0, 0x3
    bne lbl_801C8098
    lwz r0, 0x8(r29)
    cmplwi r0, 0x0
    bne lbl_801C8014
    lis r4, lbl_8021A858@ha
    la r3, lbl_80276E18(r13)
    addi r5, r4, lbl_8021A858@l
    li r4, 0x1f2
    bl __assert
lbl_801C8014:
    lwz r24, 0x8(r29)
    cmplwi r24, 0x0
    beq lbl_801C8060
    bne lbl_801C8034
    la r3, lbl_80276E20(r13)
    li r4, 0x25d
    la r5, lbl_80276E28(r13)
    bl __assert
lbl_801C8034:
    lwz r4, 0x14(r24)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801C8050
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801C8050
    li r3, 0x1
lbl_801C8050:
    cmpwi r3, 0x0
    beq lbl_801C8060
    mr r3, r24
    bl HSD_JObjSetupMatrixSub
lbl_801C8060:
    lwz r3, 0x8(r29)
    addi r28, r28, 0x1
    lfs f1, 0x28(r1)
    lfs f0, 0x50(r3)
    lfs f3, 0x2c(r1)
    fadds f4, f1, f0
    lfs f2, 0x60(r3)
    lfs f1, 0x30(r1)
    lfs f0, 0x70(r3)
    fadds f2, f3, f2
    stfs f4, 0x28(r1)
    fadds f0, f1, f0
    stfs f2, 0x2c(r1)
    stfs f0, 0x30(r1)
lbl_801C8098:
    lwz r29, 0x0(r29)
lbl_801C809C:
    cmplwi r29, 0x0
    bne lbl_801C7FB8
    cmpwi r28, 0x0
    beq lbl_801C80F4
    xoris r3, r28, 0x8000
    lis r0, 0x4330
    stw r3, 0x74(r1)
    lfd f1, lbl_8027C1C0(r2)
    stw r0, 0x70(r1)
    lfs f4, lbl_8027C1B8(r2)
    lfd f0, 0x70(r1)
    lfs f2, 0x28(r1)
    fsubs f3, f0, f1
    lfs f1, 0x2c(r1)
    lfs f0, 0x30(r1)
    fdivs f3, f4, f3
    fmuls f2, f3, f2
    fmuls f1, f3, f1
    fmuls f0, f3, f0
    stfs f2, 0x58(r1)
    stfs f1, 0x5c(r1)
    stfs f0, 0x60(r1)
lbl_801C80F4:
    cmpwi r28, 0x0
    beq lbl_801C8110
    addi r3, r1, 0x58
    addi r4, r1, 0x40
    mr r5, r3
    bl PSVECSubtract
    b lbl_801C8144
lbl_801C8110:
    addi r3, r1, 0x4c
    addi r4, r1, 0x58
    bl PSQUATDotProduct
    lfs f2, lbl_8027C1B8(r2)
    lfd f0, lbl_8027C1D8(r2)
    fsubs f1, f2, f1
    fabs f1, f1
    fcmpo cr0, f1, f0
    bge lbl_801C8144
    lfs f0, lbl_8027C1CC(r2)
    stfs f2, 0x60(r1)
    stfs f0, 0x58(r1)
    stfs f0, 0x5c(r1)
lbl_801C8144:
    lwz r5, 0x74(r26)
    cmplwi r5, 0x0
    beq lbl_801C8168
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r4, 0x64(r1)
    stw r3, 0x68(r1)
    stw r0, 0x6c(r1)
lbl_801C8168:
    addi r3, r1, 0x4c
    addi r4, r1, 0x58
    addi r5, r1, 0x10
    bl PSVECCrossProduct
    addi r3, r1, 0x4c
    mr r4, r3
    bl PSQUATDotProduct
    lfs f0, lbl_8027C1C8(r2)
    lfs f2, lbl_8027C1B8(r2)
    fadds f1, f0, f1
    lfs f0, lbl_8027C1CC(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801C81EC
    frsqrte f2, f1
    lfd f4, lbl_8027C1B0(r2)
    lfd f3, lbl_8027C1D0(r2)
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
    stfs f0, 0xc(r1)
    lfs f1, 0xc(r1)
lbl_801C81EC:
    addi r3, r1, 0x4c
    mr r4, r3
    bl PSQUATScale
    addi r3, r1, 0x10
    mr r4, r3
    bl PSQUATDotProduct
    lfs f0, lbl_8027C1C8(r2)
    lfs f2, lbl_8027C1B8(r2)
    fadds f1, f0, f1
    lfs f0, lbl_8027C1CC(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801C826C
    frsqrte f2, f1
    lfd f4, lbl_8027C1B0(r2)
    lfd f3, lbl_8027C1D0(r2)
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
    stfs f0, 0x8(r1)
    lfs f1, 0x8(r1)
lbl_801C826C:
    addi r3, r1, 0x10
    mr r4, r3
    bl PSQUATScale
    addi r3, r1, 0x10
    addi r4, r1, 0x4c
    addi r5, r1, 0x58
    bl PSVECCrossProduct
    lfs f2, 0x4c(r1)
    mr r12, r27
    lfs f3, 0x64(r1)
    mr r3, r26
    lfs f1, 0x50(r1)
    addi r5, r1, 0x1c
    lfs f0, 0x54(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    li r4, 0x32
    fmuls f0, f0, f3
    stfs f2, 0x1c(r1)
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    mtctr r12
    bctrl
    lfs f2, 0x58(r1)
    mr r12, r27
    lfs f3, 0x68(r1)
    mr r3, r26
    lfs f1, 0x5c(r1)
    addi r5, r1, 0x1c
    lfs f0, 0x60(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    li r4, 0x33
    fmuls f0, f0, f3
    stfs f2, 0x1c(r1)
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    mtctr r12
    bctrl
    lfs f2, 0x10(r1)
    mr r12, r27
    lfs f3, 0x6c(r1)
    mr r3, r26
    lfs f1, 0x14(r1)
    addi r5, r1, 0x1c
    lfs f0, 0x18(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    li r4, 0x34
    fmuls f0, f0, f3
    stfs f2, 0x1c(r1)
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    mtctr r12
    bctrl
    mr r12, r27
    mr r3, r26
    li r4, 0x37
    li r5, 0x0
    mtctr r12
    bctrl
lbl_801C8360:
    addi r11, r1, 0xa0
    bl _restgpr_24
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void resolveLimits() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr. r31, r4
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r3
    bne lbl_801C83B0
    la r3, lbl_80276E18(r13)
    li r4, 0x29e
    la r5, lbl_80276E28(r13)
    bl __assert
lbl_801C83B0:
    mr r4, r29
    b lbl_801C83D0
lbl_801C83B8:
    lwz r0, 0x4(r4)
    rlwinm r3, r0, 0, 1, 3
    subis r0, r3, 0x2000
    cmplwi r0, 0x0
    beq lbl_801C83D8
    lwz r4, 0x0(r4)
lbl_801C83D0:
    cmplwi r4, 0x0
    bne lbl_801C83B8
lbl_801C83D8:
    cmplwi r4, 0x0
    beq lbl_801C8564
    mr r5, r29
    lis r4, 0x2000
    b lbl_801C854C
lbl_801C83EC:
    lwz r3, 0x4(r5)
    rlwinm r0, r3, 0, 1, 3
    subf r0, r0, r4
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801C8548
    clrlwi r0, r3, 4
    cmplwi r0, 0xc
    bgt lbl_801C8548
    lis r3, jumptable_8021A870@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8021A870@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lfs f0, 0x1c(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    bge lbl_801C8544
    stfs f1, 0x1c(r31)
    b lbl_801C8544
    lfs f0, 0x1c(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    ble lbl_801C8544
    stfs f1, 0x1c(r31)
    b lbl_801C8544
    lfs f0, 0x20(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    bge lbl_801C8544
    stfs f1, 0x20(r31)
    b lbl_801C8544
    lfs f0, 0x20(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    ble lbl_801C8544
    stfs f1, 0x20(r31)
    b lbl_801C8544
    lfs f0, 0x24(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    bge lbl_801C8544
    stfs f1, 0x24(r31)
    b lbl_801C8544
    lfs f0, 0x24(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    ble lbl_801C8544
    stfs f1, 0x24(r31)
    b lbl_801C8544
    lfs f0, 0x38(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    bge lbl_801C8544
    stfs f1, 0x38(r31)
    b lbl_801C8544
    lfs f0, 0x38(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    ble lbl_801C8544
    stfs f1, 0x38(r31)
    b lbl_801C8544
    lfs f0, 0x3c(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    bge lbl_801C8544
    stfs f1, 0x3c(r31)
    b lbl_801C8544
    lfs f0, 0x3c(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    ble lbl_801C8544
    stfs f1, 0x3c(r31)
    b lbl_801C8544
    lfs f0, 0x40(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    bge lbl_801C8544
    stfs f1, 0x40(r31)
    b lbl_801C8544
    lfs f0, 0x40(r31)
    lfs f1, 0x8(r5)
    fcmpo cr0, f0, f1
    ble lbl_801C8544
    stfs f1, 0x40(r31)
lbl_801C8544:
    li r30, 0x1
lbl_801C8548:
    lwz r5, 0x0(r5)
lbl_801C854C:
    cmplwi r5, 0x0
    bne lbl_801C83EC
    cmpwi r30, 0x0
    beq lbl_801C8564
    mr r3, r31
    bl HSD_JObjMakeMatrix
lbl_801C8564:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_RObjUpdateAll() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    addi r11, r1, 0x90
    bl _savegpr_25
    mr. r26, r3
    mr r27, r4
    mr r28, r5
    beq lbl_801C89DC
    lis r3, lbl_80205980@ha
    li r30, 0x0
    addi r5, r3, lbl_80205980@l
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r4, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    bne lbl_801C85E0
    b lbl_801C8728
lbl_801C85E0:
    mr r29, r26
    lis r31, 0x1000
    b lbl_801C86D0
lbl_801C85EC:
    lwz r4, 0x4(r29)
    rlwinm r0, r4, 0, 1, 3
    subf r0, r0, r31
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801C86CC
    clrrwi. r0, r4, 31
    beq lbl_801C86CC
    cntlzw r3, r29
    clrlwi r0, r4, 4
    extrwi r3, r3, 1, 26
    neg r3, r3
    andc r0, r0, r3
    cmplwi r0, 0x1
    bne lbl_801C86CC
    lwz r0, 0x8(r29)
    cmplwi r0, 0x0
    bne lbl_801C8648
    lis r4, lbl_8021A858@ha
    la r3, lbl_80276E18(r13)
    addi r5, r4, lbl_8021A858@l
    li r4, 0x1f2
    bl __assert
lbl_801C8648:
    lwz r25, 0x8(r29)
    cmplwi r25, 0x0
    beq lbl_801C8694
    bne lbl_801C8668
    la r3, lbl_80276E20(r13)
    li r4, 0x25d
    la r5, lbl_80276E28(r13)
    bl __assert
lbl_801C8668:
    lwz r4, 0x14(r25)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801C8684
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801C8684
    li r3, 0x1
lbl_801C8684:
    cmpwi r3, 0x0
    beq lbl_801C8694
    mr r3, r25
    bl HSD_JObjSetupMatrixSub
lbl_801C8694:
    lwz r3, 0x8(r29)
    addi r30, r30, 0x1
    lfs f1, 0xc(r1)
    lfs f0, 0x50(r3)
    lfs f3, 0x10(r1)
    fadds f4, f1, f0
    lfs f2, 0x60(r3)
    lfs f1, 0x14(r1)
    lfs f0, 0x70(r3)
    fadds f2, f3, f2
    stfs f4, 0xc(r1)
    fadds f0, f1, f0
    stfs f2, 0x10(r1)
    stfs f0, 0x14(r1)
lbl_801C86CC:
    lwz r29, 0x0(r29)
lbl_801C86D0:
    cmplwi r29, 0x0
    bne lbl_801C85EC
    cmpwi r30, 0x0
    beq lbl_801C8728
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x64(r1)
    lfd f1, lbl_8027C1C0(r2)
    stw r0, 0x60(r1)
    lfs f4, lbl_8027C1B8(r2)
    lfd f0, 0x60(r1)
    lfs f2, 0xc(r1)
    fsubs f3, f0, f1
    lfs f1, 0x10(r1)
    lfs f0, 0x14(r1)
    fdivs f3, f4, f3
    fmuls f2, f3, f2
    fmuls f1, f3, f1
    fmuls f0, f3, f0
    stfs f2, 0x24(r1)
    stfs f1, 0x28(r1)
    stfs f0, 0x2c(r1)
lbl_801C8728:
    cmpwi r30, 0x0
    beq lbl_801C8760
    mr r12, r28
    mr r3, r27
    addi r5, r1, 0x24
    li r4, 0x35
    mtctr r12
    bctrl
    mr r12, r28
    mr r3, r27
    li r4, 0x38
    li r5, 0x0
    mtctr r12
    bctrl
lbl_801C8760:
    mr r3, r26
    mr r4, r27
    mr r5, r28
    bl resolveCnsDirUp
    cmplwi r27, 0x0
    bne lbl_801C8788
    la r3, lbl_80276E18(r13)
    li r4, 0x276
    la r5, lbl_80276E30(r13)
    bl __assert
lbl_801C8788:
    cmplwi r26, 0x0
    bne lbl_801C8798
    li r4, 0x0
    b lbl_801C87DC
lbl_801C8798:
    mr r4, r26
    b lbl_801C87D0
lbl_801C87A0:
    lwz r5, 0x4(r4)
    srwi. r0, r5, 31
    beq lbl_801C87CC
    rlwinm r3, r5, 0, 1, 3
    subis r0, r3, 0x1000
    cmplwi r0, 0x0
    bne lbl_801C87CC
    clrlwi r0, r5, 4
    cmplwi r0, 0x4
    bne lbl_801C87CC
    b lbl_801C87DC
lbl_801C87CC:
    lwz r4, 0x0(r4)
lbl_801C87D0:
    cmplwi r4, 0x0
    bne lbl_801C87A0
    li r4, 0x0
lbl_801C87DC:
    cmplwi r4, 0x0
    beq lbl_801C8988
    lwz r29, 0x8(r4)
    cmplwi r29, 0x0
    bne lbl_801C8800
    la r3, lbl_80276E20(r13)
    li r4, 0x47c
    la r5, lbl_80276E28(r13)
    bl __assert
lbl_801C8800:
    cmplwi r29, 0x0
    beq lbl_801C8848
    bne lbl_801C881C
    la r3, lbl_80276E20(r13)
    li r4, 0x25d
    la r5, lbl_80276E28(r13)
    bl __assert
lbl_801C881C:
    lwz r4, 0x14(r29)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801C8838
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801C8838
    li r3, 0x1
lbl_801C8838:
    cmpwi r3, 0x0
    beq lbl_801C8848
    mr r3, r29
    bl HSD_JObjSetupMatrixSub
lbl_801C8848:
    addi r3, r29, 0x44
    addi r4, r1, 0x30
    bl PSMTXCopy
    lis r3, lbl_8021A864@ha
    li r29, 0x0
    lfs f30, lbl_8027C1C8(r2)
    addi r31, r3, lbl_8021A864@l
    lfs f31, lbl_8027C1CC(r2)
    mr r30, r29
    addi r25, r1, 0x30
lbl_801C8870:
    lfs f2, 0x0(r25)
    addi r3, r1, 0x18
    lfs f1, 0x10(r25)
    lfs f0, 0x20(r25)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x20(r1)
    bl PSVECMag
    fcmpo cr0, f1, f30
    ble lbl_801C88A0
    lfs f0, lbl_8027C1B8(r2)
    fdivs f1, f0, f1
lbl_801C88A0:
    add r3, r27, r30
    lfs f2, 0x54(r3)
    lfs f0, 0x44(r3)
    fmuls f2, f2, f2
    lfs f3, 0x64(r3)
    fmuls f0, f0, f0
    fmuls f3, f3, f3
    fadds f0, f2, f0
    fadds f5, f3, f0
    fcmpo cr0, f5, f31
    ble lbl_801C8918
    frsqrte f2, f5
    lfd f4, lbl_8027C1B0(r2)
    lfd f3, lbl_8027C1D0(r2)
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f5, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f5, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f5, f0, f3
    fmul f0, f2, f0
    fmul f0, f5, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f5, 0x8(r1)
lbl_801C8918:
    fmuls f1, f1, f5
    lfs f3, 0x18(r1)
    lfs f2, 0x1c(r1)
    mr r12, r28
    lfs f0, 0x20(r1)
    mr r3, r27
    fmuls f3, f3, f1
    addi r5, r1, 0x18
    fmuls f2, f2, f1
    lwz r4, 0x0(r31)
    fmuls f0, f0, f1
    stfs f3, 0x18(r1)
    stfs f2, 0x1c(r1)
    stfs f0, 0x20(r1)
    mtctr r12
    bctrl
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x3
    addi r31, r31, 0x4
    addi r25, r25, 0x4
    blt lbl_801C8870
    mr r12, r28
    mr r3, r27
    li r4, 0x37
    li r5, 0x0
    mtctr r12
    bctrl
lbl_801C8988:
    mr r3, r26
    mr r4, r27
    mr r5, r28
    bl resolveLimits
    mr r25, r26
    b lbl_801C89D4
lbl_801C89A0:
    lwz r4, 0x4(r25)
    rlwinm r0, r4, 0, 1, 3
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801C89D0
    clrrwi. r0, r4, 31
    beq lbl_801C89D0
    mr r5, r27
    mr r6, r28
    addi r3, r25, 0x8
    clrlwi r4, r4, 4
    bl expEvaluate
lbl_801C89D0:
    lwz r25, 0x0(r25)
lbl_801C89D4:
    cmplwi r25, 0x0
    bne lbl_801C89A0
lbl_801C89DC:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    addi r11, r1, 0x90
    lfd f30, 0x90(r1)
    bl _restgpr_25
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void HSD_RObjResolveRefsAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_8021A858@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r5, lbl_8021A858@l
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    b lbl_801C8AEC
lbl_801C8A30:
    cmplwi r29, 0x0
    beq lbl_801C8AE4
    cmplwi r30, 0x0
    beq lbl_801C8AE4
    lwz r3, 0x4(r29)
    lis r0, 0x1000
    rlwinm r3, r3, 0, 1, 3
    cmpw r3, r0
    beq lbl_801C8A64
    bge lbl_801C8AE4
    cmpwi r3, 0x0
    beq lbl_801C8AD4
    b lbl_801C8AE4
lbl_801C8A64:
    lwz r3, 0x8(r29)
    bl HSD_JObjUnrefThis
    lwz r4, 0x8(r30)
    li r3, 0x0
    li r5, 0x0
    bl HSD_IDGetDataFromTable
    stw r3, 0x8(r29)
    lwz r0, 0x8(r29)
    cmplwi r0, 0x0
    bne lbl_801C8A9C
    addi r5, r31, 0x4c
    la r3, lbl_80276E18(r13)
    li r4, 0x330
    bl __assert
lbl_801C8A9C:
    lwz r4, 0x8(r29)
    cmplwi r4, 0x0
    beq lbl_801C8AE4
    lhz r3, 0x6(r4)
    addi r0, r3, 0x1
    sth r0, 0x6(r4)
    lhz r0, 0x6(r4)
    cmplwi r0, 0x0
    bne lbl_801C8AE4
    addi r3, r31, 0x5c
    addi r5, r31, 0x68
    li r4, 0x9e
    bl __assert
    b lbl_801C8AE4
lbl_801C8AD4:
    lwz r4, 0x8(r30)
    lwz r3, 0xc(r29)
    lwz r4, 0x4(r4)
    bl HSD_RvalueResolveRefsAll
lbl_801C8AE4:
    lwz r29, 0x0(r29)
    lwz r30, 0x0(r30)
lbl_801C8AEC:
    cmplwi r29, 0x0
    beq lbl_801C8AFC
    cmplwi r30, 0x0
    bne lbl_801C8A30
lbl_801C8AFC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_RObjLoadDesc() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_24
    mr. r25, r3
    beq lbl_801C8F70
    bl HSD_RObjAlloc
    lwz r30, 0x0(r25)
    mr r26, r3
    cmplwi r30, 0x0
    beq lbl_801C8E70
    bl HSD_RObjAlloc
    lwz r28, 0x0(r30)
    mr r31, r3
    cmplwi r28, 0x0
    beq lbl_801C8D74
    bl HSD_RObjAlloc
    lwz r24, 0x0(r28)
    mr r29, r3
    cmplwi r24, 0x0
    beq lbl_801C8C78
    bl HSD_RObjAlloc
    mr r27, r3
    lwz r3, 0x0(r24)
    bl HSD_RObjLoadDesc
    stw r3, 0x0(r27)
    lis r0, 0x2000
    lwz r3, 0x4(r24)
    stw r3, 0x4(r27)
    lwz r4, 0x4(r27)
    rlwinm r3, r4, 0, 1, 3
    cmpw r3, r0
    beq lbl_801C8BE0
    bge lbl_801C8BC0
    lis r0, 0x1000
    cmpw r3, r0
    beq lbl_801C8C7C
    bge lbl_801C8C60
    cmpwi r3, 0x0
    beq lbl_801C8C18
    b lbl_801C8C60
lbl_801C8BC0:
    lis r0, 0x4000
    cmpw r3, r0
    beq lbl_801C8C44
    bge lbl_801C8C60
    lis r0, 0x3000
    cmpw r3, r0
    beq lbl_801C8C28
    b lbl_801C8C60
lbl_801C8BE0:
    clrlwi r0, r4, 4
    cmpwi r0, 0x7
    bge lbl_801C8C0C
    cmpwi r0, 0x1
    bge lbl_801C8BF8
    b lbl_801C8C0C
lbl_801C8BF8:
    lfs f1, lbl_8027C1E0(r2)
    lfs f0, 0x8(r24)
    fmuls f0, f1, f0
    stfs f0, 0x8(r27)
    b lbl_801C8C7C
lbl_801C8C0C:
    lfs f0, 0x8(r24)
    stfs f0, 0x8(r27)
    b lbl_801C8C7C
lbl_801C8C18:
    lwz r4, 0x8(r24)
    addi r3, r27, 0x8
    bl expLoadDesc
    b lbl_801C8C7C
lbl_801C8C28:
    lwz r4, 0x8(r24)
    addi r3, r27, 0x8
    bl bcexpLoadDesc
    lwz r0, 0x4(r27)
    rlwinm r0, r0, 0, 4, 0
    stw r0, 0x4(r27)
    b lbl_801C8C7C
lbl_801C8C44:
    lwz r3, 0x8(r24)
    lfs f0, 0x0(r3)
    stfs f0, 0x8(r27)
    lwz r3, 0x8(r24)
    lfs f0, 0x4(r3)
    stfs f0, 0xc(r27)
    b lbl_801C8C7C
lbl_801C8C60:
    lis r4, lbl_8021A8E8@ha
    la r3, lbl_80276E18(r13)
    addi r5, r4, lbl_8021A8E8@l
    li r4, 0x37d
    bl HSD_Panic
    b lbl_801C8C7C
lbl_801C8C78:
    li r27, 0x0
lbl_801C8C7C:
    stw r27, 0x0(r29)
    lis r0, 0x2000
    lwz r3, 0x4(r28)
    stw r3, 0x4(r29)
    lwz r4, 0x4(r29)
    rlwinm r3, r4, 0, 1, 3
    cmpw r3, r0
    beq lbl_801C8CDC
    bge lbl_801C8CBC
    lis r0, 0x1000
    cmpw r3, r0
    beq lbl_801C8D78
    bge lbl_801C8D5C
    cmpwi r3, 0x0
    beq lbl_801C8D14
    b lbl_801C8D5C
lbl_801C8CBC:
    lis r0, 0x4000
    cmpw r3, r0
    beq lbl_801C8D40
    bge lbl_801C8D5C
    lis r0, 0x3000
    cmpw r3, r0
    beq lbl_801C8D24
    b lbl_801C8D5C
lbl_801C8CDC:
    clrlwi r0, r4, 4
    cmpwi r0, 0x7
    bge lbl_801C8D08
    cmpwi r0, 0x1
    bge lbl_801C8CF4
    b lbl_801C8D08
lbl_801C8CF4:
    lfs f1, lbl_8027C1E0(r2)
    lfs f0, 0x8(r28)
    fmuls f0, f1, f0
    stfs f0, 0x8(r29)
    b lbl_801C8D78
lbl_801C8D08:
    lfs f0, 0x8(r28)
    stfs f0, 0x8(r29)
    b lbl_801C8D78
lbl_801C8D14:
    lwz r4, 0x8(r28)
    addi r3, r29, 0x8
    bl expLoadDesc
    b lbl_801C8D78
lbl_801C8D24:
    lwz r4, 0x8(r28)
    addi r3, r29, 0x8
    bl bcexpLoadDesc
    lwz r0, 0x4(r29)
    rlwinm r0, r0, 0, 4, 0
    stw r0, 0x4(r29)
    b lbl_801C8D78
lbl_801C8D40:
    lwz r3, 0x8(r28)
    lfs f0, 0x0(r3)
    stfs f0, 0x8(r29)
    lwz r3, 0x8(r28)
    lfs f0, 0x4(r3)
    stfs f0, 0xc(r29)
    b lbl_801C8D78
lbl_801C8D5C:
    lis r4, lbl_8021A8E8@ha
    la r3, lbl_80276E18(r13)
    addi r5, r4, lbl_8021A8E8@l
    li r4, 0x37d
    bl HSD_Panic
    b lbl_801C8D78
lbl_801C8D74:
    li r29, 0x0
lbl_801C8D78:
    stw r29, 0x0(r31)
    lis r0, 0x2000
    lwz r3, 0x4(r30)
    stw r3, 0x4(r31)
    lwz r4, 0x4(r31)
    rlwinm r3, r4, 0, 1, 3
    cmpw r3, r0
    beq lbl_801C8DD8
    bge lbl_801C8DB8
    lis r0, 0x1000
    cmpw r3, r0
    beq lbl_801C8E74
    bge lbl_801C8E58
    cmpwi r3, 0x0
    beq lbl_801C8E10
    b lbl_801C8E58
lbl_801C8DB8:
    lis r0, 0x4000
    cmpw r3, r0
    beq lbl_801C8E3C
    bge lbl_801C8E58
    lis r0, 0x3000
    cmpw r3, r0
    beq lbl_801C8E20
    b lbl_801C8E58
lbl_801C8DD8:
    clrlwi r0, r4, 4
    cmpwi r0, 0x7
    bge lbl_801C8E04
    cmpwi r0, 0x1
    bge lbl_801C8DF0
    b lbl_801C8E04
lbl_801C8DF0:
    lfs f1, lbl_8027C1E0(r2)
    lfs f0, 0x8(r30)
    fmuls f0, f1, f0
    stfs f0, 0x8(r31)
    b lbl_801C8E74
lbl_801C8E04:
    lfs f0, 0x8(r30)
    stfs f0, 0x8(r31)
    b lbl_801C8E74
lbl_801C8E10:
    lwz r4, 0x8(r30)
    addi r3, r31, 0x8
    bl expLoadDesc
    b lbl_801C8E74
lbl_801C8E20:
    lwz r4, 0x8(r30)
    addi r3, r31, 0x8
    bl bcexpLoadDesc
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 4, 0
    stw r0, 0x4(r31)
    b lbl_801C8E74
lbl_801C8E3C:
    lwz r3, 0x8(r30)
    lfs f0, 0x0(r3)
    stfs f0, 0x8(r31)
    lwz r3, 0x8(r30)
    lfs f0, 0x4(r3)
    stfs f0, 0xc(r31)
    b lbl_801C8E74
lbl_801C8E58:
    lis r4, lbl_8021A8E8@ha
    la r3, lbl_80276E18(r13)
    addi r5, r4, lbl_8021A8E8@l
    li r4, 0x37d
    bl HSD_Panic
    b lbl_801C8E74
lbl_801C8E70:
    li r31, 0x0
lbl_801C8E74:
    stw r31, 0x0(r26)
    lis r0, 0x2000
    lwz r3, 0x4(r25)
    stw r3, 0x4(r26)
    lwz r4, 0x4(r26)
    rlwinm r3, r4, 0, 1, 3
    cmpw r3, r0
    beq lbl_801C8ED4
    bge lbl_801C8EB4
    lis r0, 0x1000
    cmpw r3, r0
    beq lbl_801C8F68
    bge lbl_801C8F54
    cmpwi r3, 0x0
    beq lbl_801C8F0C
    b lbl_801C8F54
lbl_801C8EB4:
    lis r0, 0x4000
    cmpw r3, r0
    beq lbl_801C8F38
    bge lbl_801C8F54
    lis r0, 0x3000
    cmpw r3, r0
    beq lbl_801C8F1C
    b lbl_801C8F54
lbl_801C8ED4:
    clrlwi r0, r4, 4
    cmpwi r0, 0x7
    bge lbl_801C8F00
    cmpwi r0, 0x1
    bge lbl_801C8EEC
    b lbl_801C8F00
lbl_801C8EEC:
    lfs f1, lbl_8027C1E0(r2)
    lfs f0, 0x8(r25)
    fmuls f0, f1, f0
    stfs f0, 0x8(r26)
    b lbl_801C8F68
lbl_801C8F00:
    lfs f0, 0x8(r25)
    stfs f0, 0x8(r26)
    b lbl_801C8F68
lbl_801C8F0C:
    lwz r4, 0x8(r25)
    addi r3, r26, 0x8
    bl expLoadDesc
    b lbl_801C8F68
lbl_801C8F1C:
    lwz r4, 0x8(r25)
    addi r3, r26, 0x8
    bl bcexpLoadDesc
    lwz r0, 0x4(r26)
    rlwinm r0, r0, 0, 4, 0
    stw r0, 0x4(r26)
    b lbl_801C8F68
lbl_801C8F38:
    lwz r3, 0x8(r25)
    lfs f0, 0x0(r3)
    stfs f0, 0x8(r26)
    lwz r3, 0x8(r25)
    lfs f0, 0x4(r3)
    stfs f0, 0xc(r26)
    b lbl_801C8F68
lbl_801C8F54:
    lis r4, lbl_8021A8E8@ha
    la r3, lbl_80276E18(r13)
    addi r5, r4, lbl_8021A8E8@l
    li r4, 0x37d
    bl HSD_Panic
lbl_801C8F68:
    mr r3, r26
    b lbl_801C8F74
lbl_801C8F70:
    li r3, 0x0
lbl_801C8F74:
    addi r11, r1, 0x30
    bl _restgpr_24
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_RObjRemoveAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    lis r31, 0x1000
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    b lbl_801C9004
lbl_801C8FB0:
    cmplwi r29, 0x0
    lwz r30, 0x0(r29)
    beq lbl_801C9000
    lwz r0, 0x4(r29)
    rlwinm r0, r0, 0, 1, 3
    cmpw r0, r31
    beq lbl_801C8FDC
    bge lbl_801C8FF0
    cmpwi r0, 0x0
    beq lbl_801C8FE8
    b lbl_801C8FF0
lbl_801C8FDC:
    lwz r3, 0x8(r29)
    bl HSD_JObjUnrefThis
    b lbl_801C8FF0
lbl_801C8FE8:
    lwz r3, 0xc(r29)
    bl HSD_RvalueRemoveAll
lbl_801C8FF0:
    lwz r3, 0x18(r29)
    bl HSD_AObjRemove
    mr r3, r29
    bl HSD_RObjFree
lbl_801C9000:
    mr r29, r30
lbl_801C9004:
    cmplwi r29, 0x0
    bne lbl_801C8FB0
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_RObjAlloc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8024CAA0@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8024CAA0@l
    stw r31, 0xc(r1)
    bl HSD_ObjAlloc
    mr. r31, r3
    bne lbl_801C905C
    la r3, lbl_80276E18(r13)
    li r4, 0x3c5
    la r5, lbl_80276E34(r13)
    bl __assert
lbl_801C905C:
    mr r3, r31
    li r4, 0x0
    li r5, 0x1c
    bl memset
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_RObjFree() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8024CAA0@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_8024CAA0@l
    bl HSD_ObjFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void expEvaluate() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    addi r11, r1, 0x50
    bl _savegpr_24
    mr r24, r3
    mr r25, r4
    lwz r3, 0x8(r3)
    mr r26, r5
    mr r27, r6
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_801C910C
    lwz r29, 0x4(r24)
    li r28, 0x0
    b lbl_801C9100
lbl_801C90F0:
    lwz r3, 0x4(r29)
    bl HSD_GetNbBits
    add r28, r28, r3
    lwz r29, 0x0(r29)
lbl_801C9100:
    cmplwi r29, 0x0
    bne lbl_801C90F0
    stw r28, 0x8(r24)
lbl_801C910C:
    lwz r0, lbl_80277A10(r13)
    cmplwi r0, 0x0
    bne lbl_801C913C
    lwz r0, lbl_80277A14(r13)
    cmplwi r0, 0x0
    bne lbl_801C912C
    li r0, 0x64
    stw r0, lbl_80277A14(r13)
lbl_801C912C:
    lwz r0, lbl_80277A14(r13)
    slwi r3, r0, 2
    bl HSD_Alloc
    stw r3, lbl_80277A10(r13)
lbl_801C913C:
    lwz r5, lbl_80277A14(r13)
    lwz r4, 0x8(r24)
    cmplw r5, r4
    bge lbl_801C916C
    lis r3, lbl_8021A91C@ha
    addi r3, r3, lbl_8021A91C@l
    crclr 6
    bl OSReport
    la r3, lbl_80276E18(r13)
    li r4, 0x41b
    la r5, lbl_80276E38(r13)
    bl HSD_Panic
lbl_801C916C:
    lwz r30, lbl_80277A10(r13)
    lwz r31, 0x4(r24)
    b lbl_801C94BC
lbl_801C9178:
    lwz r28, 0x8(r31)
    cmplwi r28, 0x0
    bne lbl_801C9194
    la r3, lbl_80276E18(r13)
    li r4, 0x424
    la r5, lbl_80276E28(r13)
    bl __assert
lbl_801C9194:
    lwz r29, 0x8(r31)
    cmplwi r29, 0x0
    beq lbl_801C91E0
    bne lbl_801C91B4
    la r3, lbl_80276E20(r13)
    li r4, 0x25d
    la r5, lbl_80276E28(r13)
    bl __assert
lbl_801C91B4:
    lwz r4, 0x14(r29)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801C91D0
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801C91D0
    li r3, 0x1
lbl_801C91D0:
    cmpwi r3, 0x0
    beq lbl_801C91E0
    mr r3, r29
    bl HSD_JObjSetupMatrixSub
lbl_801C91E0:
    li r29, 0x1
    b lbl_801C94A4
lbl_801C91E8:
    and r3, r0, r29
    cmpwi r3, 0x400
    beq lbl_801C94A0
    bge lbl_801C9270
    cmpwi r3, 0x20
    beq lbl_801C9364
    bge lbl_801C9240
    cmpwi r3, 0x4
    beq lbl_801C933C
    bge lbl_801C9228
    cmpwi r3, 0x2
    beq lbl_801C9324
    bge lbl_801C94A0
    cmpwi r3, 0x1
    bge lbl_801C930C
    b lbl_801C94A0
lbl_801C9228:
    cmpwi r3, 0x10
    beq lbl_801C9354
    bge lbl_801C94A0
    cmpwi r3, 0x8
    beq lbl_801C94A0
    b lbl_801C94A0
lbl_801C9240:
    cmpwi r3, 0x100
    beq lbl_801C9394
    bge lbl_801C9264
    cmpwi r3, 0x80
    beq lbl_801C9384
    bge lbl_801C94A0
    cmpwi r3, 0x40
    beq lbl_801C9374
    b lbl_801C94A0
lbl_801C9264:
    cmpwi r3, 0x200
    beq lbl_801C93A4
    b lbl_801C94A0
lbl_801C9270:
    lis r0, 0x20
    cmpw r3, r0
    beq lbl_801C9430
    bge lbl_801C92CC
    lis r0, 0x2
    cmpw r3, r0
    beq lbl_801C93D8
    bge lbl_801C92AC
    lis r0, 0x1
    cmpw r3, r0
    beq lbl_801C93B4
    bge lbl_801C94A0
    cmpwi r3, 0x800
    beq lbl_801C94A0
    b lbl_801C94A0
lbl_801C92AC:
    lis r0, 0x10
    cmpw r3, r0
    beq lbl_801C9420
    bge lbl_801C94A0
    lis r0, 0x4
    cmpw r3, r0
    beq lbl_801C93FC
    b lbl_801C94A0
lbl_801C92CC:
    lis r0, 0x100
    cmpw r3, r0
    beq lbl_801C946C
    bge lbl_801C92FC
    lis r0, 0x80
    cmpw r3, r0
    beq lbl_801C9450
    bge lbl_801C94A0
    lis r0, 0x40
    cmpw r3, r0
    beq lbl_801C9440
    b lbl_801C94A0
lbl_801C92FC:
    lis r0, 0x200
    cmpw r3, r0
    beq lbl_801C9488
    b lbl_801C94A0
lbl_801C930C:
    lfs f1, lbl_8027C1E4(r2)
    lfs f0, 0x1c(r28)
    fmuls f0, f1, f0
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9324:
    lfs f1, lbl_8027C1E4(r2)
    lfs f0, 0x20(r28)
    fmuls f0, f1, f0
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C933C:
    lfs f1, lbl_8027C1E4(r2)
    lfs f0, 0x24(r28)
    fmuls f0, f1, f0
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9354:
    lfs f0, 0x38(r28)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9364:
    lfs f0, 0x3c(r28)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9374:
    lfs f0, 0x40(r28)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9384:
    lfs f0, 0x2c(r28)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9394:
    lfs f0, 0x30(r28)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C93A4:
    lfs f0, 0x34(r28)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C93B4:
    addi r3, r28, 0x44
    addi r4, r1, 0x14
    bl HSD_MtxGetRotation
    lfs f1, lbl_8027C1E4(r2)
    lfs f0, 0x14(r1)
    fmuls f0, f1, f0
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C93D8:
    addi r3, r28, 0x44
    addi r4, r1, 0x14
    bl HSD_MtxGetRotation
    lfs f1, lbl_8027C1E4(r2)
    lfs f0, 0x18(r1)
    fmuls f0, f1, f0
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C93FC:
    addi r3, r28, 0x44
    addi r4, r1, 0x14
    bl HSD_MtxGetRotation
    lfs f1, lbl_8027C1E4(r2)
    lfs f0, 0x1c(r1)
    fmuls f0, f1, f0
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9420:
    lfs f0, 0x50(r28)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9430:
    lfs f0, 0x60(r28)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9440:
    lfs f0, 0x70(r28)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9450:
    addi r3, r28, 0x44
    addi r4, r1, 0x24
    bl HSD_MtxGetScale
    lfs f0, 0x24(r1)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C946C:
    addi r3, r28, 0x44
    addi r4, r1, 0x24
    bl HSD_MtxGetScale
    lfs f0, 0x28(r1)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
    b lbl_801C94A0
lbl_801C9488:
    addi r3, r28, 0x44
    addi r4, r1, 0x24
    bl HSD_MtxGetScale
    lfs f0, 0x2c(r1)
    stfs f0, 0x0(r30)
    addi r30, r30, 0x4
lbl_801C94A0:
    slwi r29, r29, 1
lbl_801C94A4:
    cmpwi r29, 0x0
    beq lbl_801C94B8
    lwz r0, 0x4(r31)
    cmplw r29, r0
    ble lbl_801C91E8
lbl_801C94B8:
    lwz r31, 0x0(r31)
lbl_801C94BC:
    cmplwi r31, 0x0
    bne lbl_801C9178
    lbz r0, 0xc(r24)
    cmplwi r0, 0x0
    beq lbl_801C94E4
    lwz r3, 0x0(r24)
    lwz r4, lbl_80277A10(r13)
    lwz r5, 0x8(r24)
    bl HSD_ByteCodeEval
    b lbl_801C94F4
lbl_801C94E4:
    lwz r12, 0x0(r24)
    lwz r3, lbl_80277A10(r13)
    mtctr r12
    bctrl
lbl_801C94F4:
    subi r0, r25, 0x1
    stfs f1, 0x8(r1)
    cmplwi r0, 0x1
    ble lbl_801C950C
    cmplwi r25, 0x3
    bne lbl_801C951C
lbl_801C950C:
    lfs f1, lbl_8027C1E0(r2)
    lfs f0, 0x8(r1)
    fmuls f0, f1, f0
    stfs f0, 0x8(r1)
lbl_801C951C:
    mr r12, r27
    mr r3, r26
    mr r4, r25
    addi r5, r1, 0x8
    mtctr r12
    bctrl
    addi r11, r1, 0x50
    bl _restgpr_24
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void dummy_func() {
    nofralloc
    lfs f1, lbl_8027C1CC(r2)
    blr
}

asm void HSD_RvalueRemoveAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_8024CACC@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_8024CACC@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    b lbl_801C95A0
lbl_801C957C:
    cmplwi r29, 0x0
    lwz r30, 0x0(r29)
    beq lbl_801C959C
    lwz r3, 0x8(r29)
    bl HSD_JObjUnrefThis
    mr r3, r31
    mr r4, r29
    bl HSD_ObjFree
lbl_801C959C:
    mr r29, r30
lbl_801C95A0:
    cmplwi r29, 0x0
    bne lbl_801C957C
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void expLoadDesc() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_27
    mr r28, r4
    mr r27, r3
    li r4, 0x0
    li r5, 0x10
    bl memset
    cmplwi r28, 0x0
    beq lbl_801C96A0
    lwz r0, 0x0(r28)
    cmplwi r0, 0x0
    beq lbl_801C9608
    stw r0, 0x0(r27)
    b lbl_801C9614
lbl_801C9608:
    lis r3, dummy_func@ha
    addi r0, r3, dummy_func@l
    stw r0, 0x0(r27)
lbl_801C9614:
    lwz r29, 0x4(r28)
    li r0, 0x0
    addi r30, r1, 0x8
    cmplwi r29, 0x0
    stw r0, 0x8(r1)
    bne lbl_801C9630
    b lbl_801C9694
lbl_801C9630:
    lis r3, lbl_8024CACC@ha
    addi r31, r3, lbl_8024CACC@l
    b lbl_801C9684
lbl_801C963C:
    mr r3, r31
    bl HSD_ObjAlloc
    mr. r28, r3
    bne lbl_801C965C
    la r3, lbl_80276E18(r13)
    li r4, 0x485
    la r5, lbl_80276E3C(r13)
    bl __assert
lbl_801C965C:
    mr r3, r28
    li r4, 0x0
    li r5, 0xc
    bl memset
    stw r28, 0x0(r30)
    lwz r0, 0x0(r29)
    addi r29, r29, 0x8
    lwz r3, 0x0(r30)
    stw r0, 0x4(r3)
    lwz r30, 0x0(r30)
lbl_801C9684:
    lwz r0, 0x4(r29)
    cmplwi r0, 0x0
    bne lbl_801C963C
    lwz r0, 0x8(r1)
lbl_801C9694:
    stw r0, 0x4(r27)
    li r0, -0x1
    stw r0, 0x8(r27)
lbl_801C96A0:
    addi r11, r1, 0x30
    bl _restgpr_27
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void bcexpLoadDesc() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_27
    mr r28, r4
    mr r27, r3
    li r4, 0x0
    li r5, 0x10
    bl memset
    cmplwi r28, 0x0
    beq lbl_801C9798
    lwz r0, 0x0(r28)
    cmplwi r0, 0x0
    beq lbl_801C96FC
    stw r0, 0x0(r27)
    b lbl_801C9704
lbl_801C96FC:
    li r0, 0x0
    stw r0, 0x0(r27)
lbl_801C9704:
    lwz r29, 0x4(r28)
    li r0, 0x0
    addi r30, r1, 0x8
    cmplwi r29, 0x0
    stw r0, 0x8(r1)
    bne lbl_801C9720
    b lbl_801C9784
lbl_801C9720:
    lis r3, lbl_8024CACC@ha
    addi r31, r3, lbl_8024CACC@l
    b lbl_801C9774
lbl_801C972C:
    mr r3, r31
    bl HSD_ObjAlloc
    mr. r28, r3
    bne lbl_801C974C
    la r3, lbl_80276E18(r13)
    li r4, 0x485
    la r5, lbl_80276E3C(r13)
    bl __assert
lbl_801C974C:
    mr r3, r28
    li r4, 0x0
    li r5, 0xc
    bl memset
    stw r28, 0x0(r30)
    lwz r0, 0x0(r29)
    addi r29, r29, 0x8
    lwz r3, 0x0(r30)
    stw r0, 0x4(r3)
    lwz r30, 0x0(r30)
lbl_801C9774:
    lwz r0, 0x4(r29)
    cmplwi r0, 0x0
    bne lbl_801C972C
    lwz r0, 0x8(r1)
lbl_801C9784:
    stw r0, 0x4(r27)
    li r3, -0x1
    li r0, 0x1
    stw r3, 0x8(r27)
    stb r0, 0xc(r27)
lbl_801C9798:
    addi r11, r1, 0x30
    bl _restgpr_27
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_RvalueResolveRefsAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr. r30, r4
    lis r4, lbl_8021A858@ha
    stw r29, 0x14(r1)
    mr r29, r3
    addi r31, r4, lbl_8021A858@l
    bne lbl_801C9868
    b lbl_801C987C
    b lbl_801C9868
lbl_801C97E4:
    cmplwi r29, 0x0
    beq lbl_801C9860
    cmplwi r30, 0x0
    beq lbl_801C9860
    lwz r3, 0x8(r29)
    bl HSD_JObjUnrefThis
    lwz r4, 0x4(r30)
    li r3, 0x0
    li r5, 0x0
    bl HSD_IDGetDataFromTable
    stw r3, 0x8(r29)
    lwz r0, 0x8(r29)
    cmplwi r0, 0x0
    bne lbl_801C982C
    addi r5, r31, 0x130
    la r3, lbl_80276E18(r13)
    li r4, 0x4f2
    bl __assert
lbl_801C982C:
    lwz r4, 0x8(r29)
    cmplwi r4, 0x0
    beq lbl_801C9860
    lhz r3, 0x6(r4)
    addi r0, r3, 0x1
    sth r0, 0x6(r4)
    lhz r0, 0x6(r4)
    cmplwi r0, 0x0
    bne lbl_801C9860
    addi r3, r31, 0x5c
    addi r5, r31, 0x68
    li r4, 0x9e
    bl __assert
lbl_801C9860:
    lwz r29, 0x0(r29)
    addi r30, r30, 0x8
lbl_801C9868:
    cmplwi r29, 0x0
    beq lbl_801C987C
    lwz r0, 0x4(r30)
    cmplwi r0, 0x0
    bne lbl_801C97E4
lbl_801C987C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (30/09/26 22:47) — T5.45: C del port de los flags y la búsqueda por tipo de los RObj y de su animación (petición,
 * carga desde la lista paralela de descriptores e intérprete con RObjUpdateFunc, que activa la restricción si el canal 1
 * vale ≥ 0.5). El resto (posición global, dirección y límites, actualización, carga, referencias,
 * borrado, reserva y Rvalue) va en el bloque de T5.46, más abajo. */
#include "sysdolphin/robj.h"
#include "sysdolphin/aobj.h"

extern gf64 lbl_8027C1B0; /* umbral de activación (0.5) */

u32 HSD_RObjGetFlags(void* p) {
    HSD_RObj* robj = (HSD_RObj*)p;

    return robj != NULL ? robj->flags : 0;
}

void HSD_RObjSetFlags(void* p, u32 flags) {
    HSD_RObj* robj = (HSD_RObj*)p;

    if (robj == NULL) return;
    robj->flags |= flags;
}

void HSD_RObjClearFlags(void* p, u32 flags) {
    HSD_RObj* robj = (HSD_RObj*)p;

    if (robj == NULL) return;
    robj->flags &= ~flags;
}

/* primera restricción activa del tipo pedido (subtype 0 = cualquiera) */
void* HSD_RObjGetByType(void* p, u32 type, u32 subtype) {
    HSD_RObj* robj;

    for (robj = (HSD_RObj*)p; robj != NULL; robj = DP(HSD_RObj, robj->next)) {
        u32 f = robj->flags;

        if ((f & ROBJ_ACTIVE) && (f & ROBJ_TYPE_MASK) == type) {
            if (subtype == 0 || subtype == (f & ROBJ_CNST_MASK)) return (void*)robj;
        }
    }
    return NULL;
}

void RObjUpdateFunc(void* obj, u32 type, void* val) {
    HSD_RObj* robj = (HSD_RObj*)obj;

    if (robj == NULL || type != 1) return;
    if ((f64)((gf32*)val)->v >= lbl_8027C1B0.v) {
        robj->flags |= ROBJ_ACTIVE;
    } else {
        robj->flags &= ~ROBJ_ACTIVE;
    }
}

void HSD_RObjAnimAll(void* p) {
    HSD_RObj* robj;

    for (robj = (HSD_RObj*)p; robj != NULL; robj = DP(HSD_RObj, robj->next)) {
        HSD_AObjInterpretAnim(DP(void, robj->aobj), (void*)robj, GFNU(RObjUpdateFunc));
    }
}

void HSD_RObjReqAnimAllByFlags(void* p, u32 flags, f32 frame) {
    HSD_RObj* robj;

    if (p == NULL) return;
    for (robj = (HSD_RObj*)p; robj != NULL; robj = DP(HSD_RObj, robj->next)) {
        if (robj->aobj != 0 && (flags & 0x80)) HSD_AObjReqAnim(DP(HSD_AObj, robj->aobj), frame);
    }
}

void HSD_RObjReqAnimAll(void* p, f32 frame) {
    HSD_RObj* robj;

    for (robj = (HSD_RObj*)p; robj != NULL; robj = DP(HSD_RObj, robj->next)) {
        if (robj->aobj != 0) HSD_AObjReqAnim(DP(HSD_AObj, robj->aobj), frame);
    }
}

void HSD_RObjAddAnimAll(void* p, void* anim) {
    HSD_RObj* robj;
    HSD_RObjAnimJoint* an;

    if (p == NULL || anim == NULL) return;
    for (robj = (HSD_RObj*)p, an = (HSD_RObjAnimJoint*)anim; robj != NULL && an != NULL;
         robj = DP(HSD_RObj, robj->next), an = DP(HSD_RObjAnimJoint, an->next)) {
        if (robj->aobj != 0) HSD_AObjRemove(DP(void, robj->aobj));
        DP_SET(robj->aobj, HSD_AObjLoadDesc(DP(HSD_AObjDesc, an->aobjdesc)));
    }
}

/* RKO (01/10/26 08:05) — T5.46: C del port del resto de robj.c: posición global (media de las restricciones de JObj de
 * un subtipo), restricciones de dirección/arriba y de dirección de escala, límites, actualización, carga y resolución
 * de referencias, borrado, reserva y Rvalue (expresiones con su búfer de argumentos compartido lbl_80277A10). */
#include <math.h>
#include <string.h>
#include "sysdolphin/jobj.h"
#include "sysdolphin/objalloc.h"
#include "sysdolphin/memory.h"
#include "guest/ppcfp.h"

extern HSD_ObjAllocData lbl_8024CAA0;      /* reserva de HSD_RObj */
extern HSD_ObjAllocData lbl_8024CACC;      /* reserva de HSD_Rvalue */
extern char lbl_80276E18[7];               /* "robj.c" */
extern char lbl_80276E20[7];               /* "jobj.h" */
extern char lbl_80276E28[5];               /* "jobj" */
extern char lbl_80276E30[4];
extern char lbl_80276E34[4];
extern char lbl_80276E38[4];
extern char lbl_80276E3C[7];
extern char lbl_8021A858[];                /* "rp->u.jobj" y los demás textos de la TU */
extern char lbl_8021A8E8[];
extern char lbl_8021A91C[];
extern gu32 lbl_8021A864[3];               /* tipos de update de las columnas: 0x32, 0x33, 0x34 */
extern HSD_Vec3 lbl_80205980[3];           /* (0,0,0), escala (1,1,1), arriba (0,1,0) */
extern GPTR(void) lbl_80277A10;            /* búfer de argumentos de las expresiones (f32[]) */
extern gu32 lbl_80277A14;                  /* su capacidad en floats */
extern const gf32 lbl_8027C1B8;            /* 1.0f */
extern const gf32 lbl_8027C1C8;            /* 1e-10f */
extern const gf32 lbl_8027C1CC;            /* 0.0f */
extern const gf64 lbl_8027C1D0;            /* 3.0 */
extern const gf64 lbl_8027C1D8;            /* 1e-10 */
extern const gf32 lbl_8027C1E0;            /* grados → radianes */
extern const gf32 lbl_8027C1E4;            /* radianes → grados */

void __assert(char* file, int line, char* cond);
void HSD_Panic(char* file, int line, char* msg);
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void HSD_JObjMakeMatrix(HSD_JObj* jobj);
void HSD_MtxGetRotation(f32* m, HSD_Vec3* rot);
void HSD_MtxGetScale(f32* m, HSD_Vec3* scale);
f32 HSD_ByteCodeEval(void* code, void* args, u32 nb_args);
void PSMTXCopy(const f32* src, f32* dst);
f32 PSVECMag(const void* v);
void PSVECSubtract(const void* a, const void* b, void* d);
void PSVECCrossProduct(const void* a, const void* b, void* d);
f32 PSQUATDotProduct(const void* p, const void* q);
void PSQUATScale(const void* q, void* r, f32 scale);

s32 HSD_RObjGetGlobalPosition(void* robj, u32 cnst, HSD_Vec3* pos);
void resolveCnsDirUp(HSD_RObj* robj, HSD_JObj* jobj, gmem_u32 update);
void resolveLimits(HSD_RObj* robj, HSD_JObj* jobj);
void HSD_RObjUpdateAll(void* robj, HSD_JObj* jobj, gmem_u32 update);
void expEvaluate(HSD_Exp* exp, u32 type, HSD_JObj* jobj, gmem_u32 update);
f32 dummy_func(void);
void HSD_RvalueRemoveAll(HSD_Rvalue* rv);
void expLoadDesc(HSD_Exp* exp, HSD_ExpDesc* desc);
void bcexpLoadDesc(HSD_Exp* exp, HSD_ExpDesc* desc);
void HSD_RvalueResolveRefsAll(HSD_Rvalue* rv, HSD_RvalueList* list);

typedef void (*RObjUpdFn)(void* obj, u32 type, void* val);
typedef f32 (*RObjExpFn)(void* args);
#define ROBJ_STR    lbl_8021A858
#define ROBJ_JOBJ(r) DP(HSD_JObj, ROBJ_U32(r, 0))
#define JMTX(j)     ((f32*)((u8*)(j) + 0x44))

/* HSD_JObjSetupMatrix en línea: sin USER_DEF_MTX y con MTX_DIRTY */
static inline void robj_setup_mtx(HSD_JObj* jobj) {
    u32 f = jobj->flags;

    if (!(f & 0x800000) && (f & 0x40)) HSD_JObjSetupMatrixSub(jobj);
}

/* HSD_JObjRefThis en línea (contador individual de jobj.h) */
static inline void robj_ref_inc(HSD_JObj* jobj) {
    jobj->object.ref_count_individual++;
    if (jobj->object.ref_count_individual == 0) __assert(ROBJ_STR + 0x5C, 0x9E, ROBJ_STR + 0x68);
}

/* sqrtf en línea de MWCC: frsqrte y tres pasos de Newton en doble (fnmsub fusionado), x · e y frsp */
static f32 robj_sqrtf(f32 x) {
    if (x > lbl_8027C1CC.v) {
        f64 e = PPC_FRSQRTE(x);
        int i;

        for (i = 0; i < 3; i++) {
            f64 t = PPC_FMSUB(x, e * e, lbl_8027C1D0.v);

            t = isnan(t) ? t : -t;
            e = (lbl_8027C1B0.v * e) * t;
        }
        return PPC_FRSP((f64)x * e);
    }
    return x;
}

/* media de las posiciones (columna 3 de la matriz) de los JObj de las restricciones activas de tipo JObj y subtipo cnst;
 * escribe out solo si hay alguna */
static s32 robj_avg_pos(HSD_RObj* robj, u32 cnst, HSD_Vec3* out) {
    HSD_Vec3 sum = lbl_80205980[0];
    HSD_RObj* r;
    s32 n = 0;

    for (r = robj; r != NULL; r = DP(HSD_RObj, r->next)) {
        u32 f = r->flags;
        HSD_JObj* j;

        if ((f & ROBJ_TYPE_MASK) != ROBJ_TYPE_REFJOBJ || !(f & ROBJ_ACTIVE) || (f & ROBJ_CNST_MASK) != cnst) continue;
        if (ROBJ_U32(r, 0) == 0) __assert(lbl_80276E18, 0x1F2, ROBJ_STR);
        j = ROBJ_JOBJ(r);
        if (j != NULL) robj_setup_mtx(j);
        j = ROBJ_JOBJ(r);
        n++;
        sum.x = sum.x + j->mtx[3];
        sum.y = sum.y + j->mtx[7];
        sum.z = sum.z + j->mtx[11];
    }
    if (n != 0) {
        f32 inv = lbl_8027C1B8.v / (f32)n;

        out->x = inv * sum.x;
        out->y = inv * sum.y;
        out->z = inv * sum.z;
    }
    return n;
}

s32 HSD_RObjGetGlobalPosition(void* robj, u32 cnst, HSD_Vec3* pos) {
    if (robj == NULL) return 0;
    return robj_avg_pos((HSD_RObj*)robj, cnst, pos);
}

/* huecos de la pila del asm, en su orden: PSQUATDotProduct/PSQUATScale leen y escriben 4 floats sobre vectores de 3, así
 * que la w de dir es up.x, la de up es scale.x y la de side es v.x (el original lee ahí basura de la pila: aquí, 0) */
typedef struct DISC_STRUCT CnsDirUpFrame {
    HSD_Vec3 side;  /* 0x10 */
    HSD_Vec3 v;     /* 0x1C */
    HSD_Vec3 sum2;  /* 0x28 */
    HSD_Vec3 sum1;  /* 0x34 */
    HSD_Vec3 pos;   /* 0x40 */
    HSD_Vec3 dir;   /* 0x4C */
    HSD_Vec3 up;    /* 0x58 */
    HSD_Vec3 scale; /* 0x64 */
} CnsDirUpFrame;

/* dirección (subtipo 2) y arriba (subtipo 3): ejes de la matriz por columnas 0x32/0x33/0x34 y 0x37 al final */
void resolveCnsDirUp(HSD_RObj* robj, HSD_JObj* jobj, gmem_u32 update) {
    CnsDirUpFrame f;
    f32 s;

    memset(&f, 0, sizeof(f));
    f.scale = lbl_80205980[1];
    f.up = lbl_80205980[2];
    if (robj == NULL || robj_avg_pos(robj, 2, &f.dir) == 0) return;

    f.pos.x = jobj->mtx[3];
    f.pos.y = jobj->mtx[7];
    f.pos.z = jobj->mtx[11];
    PSVECSubtract((void*)&f.dir, (void*)&f.pos, (void*)&f.dir);
    if (robj_avg_pos(robj, 3, &f.up) != 0) {
        PSVECSubtract((void*)&f.up, (void*)&f.pos, (void*)&f.up);
    } else {
        f32 one = lbl_8027C1B8.v;
        f32 d = one - PSQUATDotProduct((void*)&f.dir, (void*)&f.up);

        if (fabsf(d) < lbl_8027C1D8.v) {
            f.up.z = one;
            f.up.x = lbl_8027C1CC.v;
            f.up.y = lbl_8027C1CC.v;
        }
    }
    if (jobj->scl != 0) f.scale = *DP(HSD_Vec3, jobj->scl);

    PSVECCrossProduct((void*)&f.dir, (void*)&f.up, (void*)&f.side);
    s = lbl_8027C1B8.v / (lbl_8027C1C8.v + PSQUATDotProduct((void*)&f.dir, (void*)&f.dir));
    s = robj_sqrtf(s);
    PSQUATScale((void*)&f.dir, (void*)&f.dir, s);
    s = lbl_8027C1B8.v / (lbl_8027C1C8.v + PSQUATDotProduct((void*)&f.side, (void*)&f.side));
    s = robj_sqrtf(s);
    PSQUATScale((void*)&f.side, (void*)&f.side, s);
    PSVECCrossProduct((void*)&f.side, (void*)&f.dir, (void*)&f.up);

    f.v.x = f.dir.x * f.scale.x;
    f.v.y = f.dir.y * f.scale.x;
    f.v.z = f.dir.z * f.scale.x;
    GFNCALL(RObjUpdFn, update)((void*)jobj, 0x32, (void*)&f.v);
    f.v.x = f.up.x * f.scale.y;
    f.v.y = f.up.y * f.scale.y;
    f.v.z = f.up.z * f.scale.y;
    GFNCALL(RObjUpdFn, update)((void*)jobj, 0x33, (void*)&f.v);
    f.v.x = f.side.x * f.scale.z;
    f.v.y = f.side.y * f.scale.z;
    f.v.z = f.side.z * f.scale.z;
    GFNCALL(RObjUpdFn, update)((void*)jobj, 0x34, (void*)&f.v);
    GFNCALL(RObjUpdFn, update)((void*)jobj, 0x37, NULL);
}

/* límites (tipo 2): subtipo 1-12 = mín/máx de rotación x, y, z y de traslación x, y, z; rehace la matriz si hubo alguno */
void resolveLimits(HSD_RObj* robj, HSD_JObj* jobj) {
    static const u8 off[6] = {0x1C, 0x20, 0x24, 0x38, 0x3C, 0x40};
    HSD_RObj* r;
    s32 dirty = 0;

    if (jobj == NULL) __assert(lbl_80276E18, 0x29E, lbl_80276E28);
    for (r = robj; r != NULL; r = DP(HSD_RObj, r->next)) {
        if ((r->flags & ROBJ_TYPE_MASK) == ROBJ_TYPE_LIMIT) break;
    }
    if (r == NULL) return;
    for (r = robj; r != NULL; r = DP(HSD_RObj, r->next)) {
        u32 f = r->flags, cnst = f & ROBJ_CNST_MASK;
        gf32* v;
        f32 lim;

        if ((f & ROBJ_TYPE_MASK) != ROBJ_TYPE_LIMIT || cnst > 12) continue;
        if (cnst == 0) continue;
        v = (gf32*)((u8*)jobj + off[(cnst - 1) / 2]);
        lim = ROBJ_F32(r, 0);
        /* fcmpo + bge/ble: con NaN (no ordenado) el asm salta y no escribe */
        if (cnst & 1) {
            if (v->v < lim) v->v = lim;
        } else {
            if (v->v > lim) v->v = lim;
        }
        dirty = 1;
    }
    if (dirty) HSD_JObjMakeMatrix(jobj);
}

void HSD_RObjUpdateAll(void* p, HSD_JObj* jobj, gmem_u32 update) {
    HSD_RObj* robj = (HSD_RObj*)p;
    HSD_RObj* r;
    HSD_Vec3 pos;

    if (robj == NULL) return;

    /* posición (subtipo 1): media de los JObj de referencia */
    if (robj_avg_pos(robj, 1, &pos) != 0) {
        GFNCALL(RObjUpdFn, update)((void*)jobj, 0x35, (void*)&pos);
        GFNCALL(RObjUpdFn, update)((void*)jobj, 0x38, NULL);
    }
    resolveCnsDirUp(robj, jobj, update);

    /* dirección de escala (subtipo 4): ejes del JObj de referencia con la longitud de los propios */
    if (jobj == NULL) __assert(lbl_80276E18, 0x276, lbl_80276E30);
    for (r = robj; r != NULL; r = DP(HSD_RObj, r->next)) {
        u32 f = r->flags;

        if ((f & ROBJ_ACTIVE) && (f & ROBJ_TYPE_MASK) == ROBJ_TYPE_REFJOBJ && (f & ROBJ_CNST_MASK) == 4) break;
    }
    if (r != NULL) {
        HSD_JObj* t = ROBJ_JOBJ(r);
        gf32 m[12];
        HSD_Vec3 v;
        int i;

        if (t == NULL) __assert(lbl_80276E20, 0x47C, lbl_80276E28);
        if (t != NULL) robj_setup_mtx(t);
        PSMTXCopy(JMTX(t), (f32*)m);
        for (i = 0; i < 3; i++) {
            f32 s, a, b, c;

            v.x = m[i].v;
            v.y = m[4 + i].v;
            v.z = m[8 + i].v;
            s = PSVECMag((void*)&v);
            if (s > lbl_8027C1C8.v) s = lbl_8027C1B8.v / s;
            a = jobj->mtx[4 + i] * jobj->mtx[4 + i];
            b = jobj->mtx[i] * jobj->mtx[i];
            c = jobj->mtx[8 + i] * jobj->mtx[8 + i];
            s = s * robj_sqrtf(c + (a + b));
            v.x = v.x * s;
            v.y = v.y * s;
            v.z = v.z * s;
            GFNCALL(RObjUpdFn, update)((void*)jobj, lbl_8021A864[i].v, (void*)&v);
        }
        GFNCALL(RObjUpdFn, update)((void*)jobj, 0x37, NULL);
    }
    resolveLimits(robj, jobj);

    /* expresiones activas */
    for (r = robj; r != NULL; r = DP(HSD_RObj, r->next)) {
        u32 f = r->flags;

        if ((f & ROBJ_TYPE_MASK) == ROBJ_TYPE_EXP && (f & ROBJ_ACTIVE)) {
            expEvaluate(ROBJ_EXP(r), f & ROBJ_CNST_MASK, jobj, update);
        }
    }
}

void HSD_RObjResolveRefsAll(void* p, void* d) {
    HSD_RObj* robj = (HSD_RObj*)p;
    HSD_RObjDesc* desc = (HSD_RObjDesc*)d;

    for (; robj != NULL && desc != NULL;
         robj = DP(HSD_RObj, robj->next), desc = DP(HSD_RObjDesc, desc->next)) {
        switch (robj->flags & ROBJ_TYPE_MASK) {
        case ROBJ_TYPE_REFJOBJ:
            HSD_JObjUnrefThis(ROBJ_JOBJ(robj));
            ROBJ_U32(robj, 0) = GADDR(HSD_IDGetDataFromTable(NULL, desc->u, NULL));
            if (ROBJ_U32(robj, 0) == 0) __assert(lbl_80276E18, 0x330, ROBJ_STR + 0x4C);
            if (ROBJ_U32(robj, 0) != 0) robj_ref_inc(ROBJ_JOBJ(robj));
            break;
        case ROBJ_TYPE_EXP:
            HSD_RvalueResolveRefsAll(DP(HSD_Rvalue, ROBJ_EXP(robj)->rvalue),
                                     DP(HSD_RvalueList, DP(HSD_ExpDesc, desc->u)->rvalue));
            break;
        }
    }
}

/* lista enlazada en el mismo orden que la del .dat; la recursión sobre next va antes de rellenar el nodo */
void* HSD_RObjLoadDesc(void* p) {
    HSD_RObjDesc* desc = (HSD_RObjDesc*)p;
    HSD_RObj* robj;

    if (desc == NULL) return NULL;
    robj = HSD_RObjAlloc();
    DP_SET(robj->next, (HSD_RObj*)HSD_RObjLoadDesc(DP(void, desc->next)));
    robj->flags = desc->flags;
    switch (robj->flags & ROBJ_TYPE_MASK) {
    case ROBJ_TYPE_REFJOBJ:
        break;
    case ROBJ_TYPE_EXP:
        expLoadDesc(ROBJ_EXP(robj), DP(HSD_ExpDesc, desc->u));
        break;
    case ROBJ_TYPE_LIMIT: {
        s32 cnst = (s32)(robj->flags & ROBJ_CNST_MASK);
        f32 v = ((gf32*)((u8*)desc + 8))->v;

        /* límites de rotación: el .dat va en grados */
        ROBJ_F32(robj, 0) = (cnst >= 1 && cnst < 7) ? lbl_8027C1E0.v * v : v;
        break;
    }
    case ROBJ_TYPE_BYTECODE:
        bcexpLoadDesc(ROBJ_EXP(robj), DP(HSD_ExpDesc, desc->u));
        robj->flags &= ~ROBJ_TYPE_MASK;
        break;
    case ROBJ_TYPE_IKHINT: {
        gf32* src = DP(gf32, desc->u);

        ROBJ_F32(robj, 0) = src[0].v;
        ROBJ_F32(robj, 4) = src[1].v;
        break;
    }
    default:
        HSD_Panic(lbl_80276E18, 0x37D, lbl_8021A8E8);
        break;
    }
    return (void*)robj;
}

void HSD_RObjRemoveAll(void* p) {
    HSD_RObj* robj = (HSD_RObj*)p;
    HSD_RObj* next;

    for (; robj != NULL; robj = next) {
        next = DP(HSD_RObj, robj->next);
        switch (robj->flags & ROBJ_TYPE_MASK) {
        case ROBJ_TYPE_REFJOBJ:
            HSD_JObjUnrefThis(ROBJ_JOBJ(robj));
            break;
        case ROBJ_TYPE_EXP:
            HSD_RvalueRemoveAll(DP(HSD_Rvalue, ROBJ_EXP(robj)->rvalue));
            break;
        }
        HSD_AObjRemove(DP(void, robj->aobj));
        HSD_RObjFree(robj);
    }
}

HSD_RObj* HSD_RObjAlloc(void) {
    HSD_RObj* robj = (HSD_RObj*)HSD_ObjAlloc(&lbl_8024CAA0);

    if (robj == NULL) __assert(lbl_80276E18, 0x3C5, lbl_80276E34);
    memset(robj, 0, sizeof(HSD_RObj));
    return robj;
}

void HSD_RObjFree(HSD_RObj* robj) {
    HSD_ObjFree(&lbl_8024CAA0, (void*)robj);
}

/* reúne los argumentos (bits de flags de cada Rvalue, de menor a mayor) en el búfer compartido, evalúa la función o el
 * bytecode y entrega el resultado (en radianes si el tipo es una rotación 1-3) con update */
void expEvaluate(HSD_Exp* exp, u32 type, HSD_JObj* jobj, gmem_u32 update) {
    HSD_Rvalue* rv;
    gf32* args;
    gf32 val;

    if (exp->nb_args == 0xFFFFFFFFu) {
        u32 n = 0;

        for (rv = DP(HSD_Rvalue, exp->rvalue); rv != NULL; rv = DP(HSD_Rvalue, rv->next)) {
            n += HSD_GetNbBits(rv->flags);
        }
        exp->nb_args = n;
    }
    if (GV(lbl_80277A10) == 0) {
        if (lbl_80277A14.v == 0) lbl_80277A14.v = 100;
        DP_SET(GV(lbl_80277A10), HSD_Alloc(lbl_80277A14.v << 2));
    }
    if (lbl_80277A14.v < exp->nb_args) {
        OSReport(lbl_8021A91C);
        HSD_Panic(lbl_80276E18, 0x41B, lbl_80276E38);
    }
    args = GVP(gf32, lbl_80277A10);
    for (rv = DP(HSD_Rvalue, exp->rvalue); rv != NULL; rv = DP(HSD_Rvalue, rv->next)) {
        HSD_JObj* j = DP(HSD_JObj, rv->jobj);
        HSD_Vec3 v;
        u32 bit;

        if (j == NULL) __assert(lbl_80276E18, 0x424, lbl_80276E28);
        if (j != NULL) robj_setup_mtx(j);
        for (bit = 1; bit != 0 && bit <= rv->flags; bit <<= 1) {
            switch (rv->flags & bit) {
            case 0x1:
                (args++)->v = lbl_8027C1E4.v * j->rotate[0];
                break;
            case 0x2:
                (args++)->v = lbl_8027C1E4.v * j->rotate[1];
                break;
            case 0x4:
                (args++)->v = lbl_8027C1E4.v * j->rotate[2];
                break;
            case 0x10:
                (args++)->v = j->translate.x;
                break;
            case 0x20:
                (args++)->v = j->translate.y;
                break;
            case 0x40:
                (args++)->v = j->translate.z;
                break;
            case 0x80:
                (args++)->v = j->scale.x;
                break;
            case 0x100:
                (args++)->v = j->scale.y;
                break;
            case 0x200:
                (args++)->v = j->scale.z;
                break;
            case 0x10000:
                HSD_MtxGetRotation(JMTX(j), &v);
                (args++)->v = lbl_8027C1E4.v * v.x;
                break;
            case 0x20000:
                HSD_MtxGetRotation(JMTX(j), &v);
                (args++)->v = lbl_8027C1E4.v * v.y;
                break;
            case 0x40000:
                HSD_MtxGetRotation(JMTX(j), &v);
                (args++)->v = lbl_8027C1E4.v * v.z;
                break;
            case 0x100000:
                (args++)->v = j->mtx[3];
                break;
            case 0x200000:
                (args++)->v = j->mtx[7];
                break;
            case 0x400000:
                (args++)->v = j->mtx[11];
                break;
            case 0x800000:
                HSD_MtxGetScale(JMTX(j), &v);
                (args++)->v = v.x;
                break;
            case 0x1000000:
                HSD_MtxGetScale(JMTX(j), &v);
                (args++)->v = v.y;
                break;
            case 0x2000000:
                HSD_MtxGetScale(JMTX(j), &v);
                (args++)->v = v.z;
                break;
            default: /* 0x8, 0x400, 0x800 y el resto: sin argumento */
                break;
            }
        }
    }
    if (exp->is_bytecode) {
        val.v = HSD_ByteCodeEval(DP(void, exp->func), GVP(void, lbl_80277A10), exp->nb_args);
    } else {
        val.v = GFNCALL(RObjExpFn, exp->func)(GVP(void, lbl_80277A10));
    }
    if (type - 1 <= 1 || type == 3) val.v = lbl_8027C1E0.v * val.v;
    GFNCALL(RObjUpdFn, update)((void*)jobj, type, (void*)&val);
}

f32 dummy_func(void) {
    return lbl_8027C1CC.v;
}

void HSD_RvalueRemoveAll(HSD_Rvalue* rv) {
    HSD_Rvalue* next;

    for (; rv != NULL; rv = next) {
        next = DP(HSD_Rvalue, rv->next);
        HSD_JObjUnrefThis(DP(HSD_JObj, rv->jobj));
        HSD_ObjFree(&lbl_8024CACC, (void*)rv);
    }
}

/* lista de Rvalue desde la del .dat (hasta id 0), en el mismo orden */
static gmem_u32 rvalue_load_list(HSD_RvalueList* list) {
    gu32 head;
    gu32* tail = &head;

    head.v = 0;
    if (list == NULL) return 0;
    for (; list->id != 0; list++) {
        HSD_Rvalue* rv = (HSD_Rvalue*)HSD_ObjAlloc(&lbl_8024CACC);

        if (rv == NULL) __assert(lbl_80276E18, 0x485, lbl_80276E3C);
        memset(rv, 0, sizeof(HSD_Rvalue));
        DP_SET(tail->v, rv);
        rv->flags = list->flags;
        tail = (gu32*)rv; /* &rv->next */
    }
    return head.v;
}

/* bcexpLoadDesc va antes que expLoadDesc: tools/ppcdiff.py busca el prototipo por subcadena («expLoadDesc (») y se
 * queda con la última definición que casa */
void bcexpLoadDesc(HSD_Exp* exp, HSD_ExpDesc* desc) {
    memset(exp, 0, sizeof(HSD_Exp));
    if (desc == NULL) return;
    exp->func = desc->func;
    exp->rvalue = rvalue_load_list(DP(HSD_RvalueList, desc->rvalue));
    exp->nb_args = 0xFFFFFFFFu;
    exp->is_bytecode = 1;
}

void expLoadDesc(HSD_Exp* exp, HSD_ExpDesc* desc) {
    memset(exp, 0, sizeof(HSD_Exp));
    if (desc == NULL) return;
    exp->func = desc->func != 0 ? desc->func : GFNU(dummy_func);
    exp->rvalue = rvalue_load_list(DP(HSD_RvalueList, desc->rvalue));
    exp->nb_args = 0xFFFFFFFFu;
}

void HSD_RvalueResolveRefsAll(HSD_Rvalue* rv, HSD_RvalueList* list) {
    if (list == NULL) return;
    for (; rv != NULL && list->id != 0; rv = DP(HSD_Rvalue, rv->next), list++) {
        HSD_JObjUnrefThis(DP(HSD_JObj, rv->jobj));
        DP_SET(rv->jobj, HSD_IDGetDataFromTable(NULL, list->id, NULL));
        if (rv->jobj == 0) __assert(lbl_80276E18, 0x4F2, ROBJ_STR + 0x130);
        if (rv->jobj != 0) robj_ref_inc(DP(HSD_JObj, rv->jobj));
    }
}
#endif
