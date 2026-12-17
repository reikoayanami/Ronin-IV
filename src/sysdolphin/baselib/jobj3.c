/* RKO (27/09/26 12:58) — T5.28: trozo de sysdolphin/baselib/jobj.c (0x801BAE74-0x801BCF44, G4NJDA; decomp propio): matriz de un JObj (escala acumulada, SRT o SRT con cuaternión, concatenada con la del padre y posición restringida), animaciones (Req/Add/Anim), dibujo del árbol y matrices de instancia. En el DOL, su asm original; en el port, C de HSD_JObjMakeMatrix. */
#include "sysdolphin/jobj.h"

EXTERN_C_BEGIN
void HSD_JObjMakeMatrix(HSD_JObj* jobj);
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_AObjInitEndCallBack();
void HSD_AObjInterpretAnim();
void HSD_AObjInvokeCallBacks();
void HSD_AObjLoadDesc();
void HSD_AObjRemove();
void HSD_AObjReqAnim();
void HSD_DObjAddAnimAll();
void HSD_DObjAnimAll();
void HSD_DObjReqAnimAllByFlags();
void HSD_JObjCheckDepend();
void HSD_JObjClearFlags();
void HSD_JObjClearFlagsAll();
void HSD_JObjDisp();
void HSD_JObjMtxIsDirty();
void HSD_JObjSetFlags();
void HSD_JObjSetFlagsAll();
void HSD_JObjSetMtxDirtySub();
void HSD_JObjSetupMatrixSub();
void HSD_MtxGetRotation();
void HSD_MtxGetScale();
void HSD_MtxGetTranslate();
void HSD_MtxInverseConcat();
void HSD_MtxSRT();
void HSD_MtxSRTQuat();
void HSD_RObjAddAnimAll();
void HSD_RObjAnimAll();
void HSD_RObjGetByType();
void HSD_RObjReqAnimAllByFlags();
void HSD_VecAlloc();
void HSD_VecFree();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXInverse();
void PSMTXMultVec();
void __assert();
extern u8 jumptable_8021A140[];
extern u8 lbl_8021A098[];
extern u8 lbl_80276D10[7];
extern u8 lbl_80276D18[5];
extern u8 lbl_80276D20[7];
extern u8 lbl_80276D28[3];
extern u8 lbl_8027799C[4];
extern u8 lbl_802779A0[4];
extern u8 lbl_802779A4[4];
extern u8 lbl_802779A8[4];
extern const gf64 lbl_8027C028;
extern const gf32 lbl_8027C030;
extern const gf64 lbl_8027C038;
extern const gf32 lbl_8027C040;
extern const gf64 lbl_8027C048;
extern const gf64 lbl_8027C050;
void splArcLengthPoint();
void HSD_JObjReqAnimByFlags();
void HSD_JObjReqAnimAllByFlags();
void HSD_JObjReqAnimAll();
void JObjSortAnim(gu32* aobj);
void HSD_JObjAddAnim();
void HSD_JObjAddAnimAll();
void JObjUpdateFunc();
void HSD_JObjAnim();
void JObjAnimAll();
void HSD_JObjAnimAll();
void setupInstanceMtx();
void HSD_JObjDispAll();
void HSD_CObjGetViewingMtxPtrDirect();
void HSD_JObjSetupMatrix();

asm void HSD_JObjMakeMatrix(HSD_JObj* jobj) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    lwz r30, 0xc(r3)
    cmplwi r30, 0x0
    beq lbl_801BAED8
    bne lbl_801BAEAC
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BAEAC:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BAEC8
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BAEC8
    li r3, 0x1
lbl_801BAEC8:
    cmpwi r3, 0x0
    beq lbl_801BAED8
    mr r3, r30
    bl HSD_JObjSetupMatrixSub
lbl_801BAED8:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BAF54
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_801BAF38
    lwz r0, 0x74(r3)
    cmplwi r0, 0x0
    beq lbl_801BAF38
    lwz r0, 0x74(r31)
    cmplwi r0, 0x0
    bne lbl_801BAF10
    bl HSD_VecAlloc
    stw r3, 0x74(r31)
lbl_801BAF10:
    lwz r3, 0xc(r31)
    lwz r4, 0x74(r31)
    lwz r5, 0x74(r3)
    lwz r3, 0x0(r5)
    lwz r0, 0x4(r5)
    stw r3, 0x0(r4)
    stw r0, 0x4(r4)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r4)
    b lbl_801BAFEC
lbl_801BAF38:
    lwz r3, 0x74(r31)
    cmplwi r3, 0x0
    beq lbl_801BAFEC
    bl HSD_VecFree
    li r0, 0x0
    stw r0, 0x74(r31)
    b lbl_801BAFEC
lbl_801BAF54:
    lwz r0, 0x74(r31)
    cmplwi r0, 0x0
    bne lbl_801BAF68
    bl HSD_VecAlloc
    stw r3, 0x74(r31)
lbl_801BAF68:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_801BAFD0
    lwz r3, 0x74(r3)
    cmplwi r3, 0x0
    beq lbl_801BAFD0
    lfs f1, 0x2c(r31)
    lfs f0, 0x0(r3)
    lwz r3, 0x74(r31)
    fmuls f0, f1, f0
    stfs f0, 0x0(r3)
    lwz r3, 0xc(r31)
    lfs f1, 0x30(r31)
    lwz r4, 0x74(r3)
    lwz r3, 0x74(r31)
    lfs f0, 0x4(r4)
    fmuls f0, f1, f0
    stfs f0, 0x4(r3)
    lwz r3, 0xc(r31)
    lfs f1, 0x34(r31)
    lwz r4, 0x74(r3)
    lwz r3, 0x74(r31)
    lfs f0, 0x8(r4)
    fmuls f0, f1, f0
    stfs f0, 0x8(r3)
    b lbl_801BAFEC
lbl_801BAFD0:
    lwz r4, 0x74(r31)
    lwz r3, 0x2c(r31)
    lwz r0, 0x30(r31)
    stw r3, 0x0(r4)
    stw r0, 0x4(r4)
    lwz r0, 0x34(r31)
    stw r0, 0x8(r4)
lbl_801BAFEC:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_801BB044
    lwz r4, 0xc(r31)
    li r3, 0x0
    cmplwi r4, 0x0
    beq lbl_801BB018
    lwz r0, 0x74(r4)
    cmplwi r0, 0x0
    beq lbl_801BB018
    li r3, 0x1
lbl_801BB018:
    cmpwi r3, 0x0
    beq lbl_801BB028
    lwz r7, 0x74(r4)
    b lbl_801BB02C
lbl_801BB028:
    li r7, 0x0
lbl_801BB02C:
    addi r3, r31, 0x44
    addi r4, r31, 0x2c
    addi r5, r31, 0x1c
    addi r6, r31, 0x38
    bl HSD_MtxSRTQuat
    b lbl_801BB08C
lbl_801BB044:
    lwz r4, 0xc(r31)
    li r3, 0x0
    cmplwi r4, 0x0
    beq lbl_801BB064
    lwz r0, 0x74(r4)
    cmplwi r0, 0x0
    beq lbl_801BB064
    li r3, 0x1
lbl_801BB064:
    cmpwi r3, 0x0
    beq lbl_801BB074
    lwz r7, 0x74(r4)
    b lbl_801BB078
lbl_801BB074:
    li r7, 0x0
lbl_801BB078:
    addi r3, r31, 0x44
    addi r4, r31, 0x2c
    addi r5, r31, 0x1c
    addi r6, r31, 0x38
    bl HSD_MtxSRT
lbl_801BB08C:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_801BB0A8
    addi r4, r31, 0x44
    addi r3, r3, 0x44
    mr r5, r4
    bl PSMTXConcat
lbl_801BB0A8:
    lwz r3, 0x7c(r31)
    cmplwi r3, 0x0
    beq lbl_801BB12C
    lwz r30, 0x18(r3)
    cmplwi r30, 0x0
    beq lbl_801BB12C
    beq lbl_801BB104
    bne lbl_801BB0D8
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BB0D8:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BB0F4
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BB0F4
    li r3, 0x1
lbl_801BB0F4:
    cmpwi r3, 0x0
    beq lbl_801BB104
    mr r3, r30
    bl HSD_JObjSetupMatrixSub
lbl_801BB104:
    addi r3, r30, 0x44
    addi r4, r31, 0x38
    addi r5, r1, 0x8
    bl PSMTXMultVec
    lfs f0, 0x8(r1)
    stfs f0, 0x50(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0x60(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0x70(r31)
lbl_801BB12C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_JObjReqAnimByFlags() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    mr r31, r4
    stw r30, 0x10(r1)
    mr. r30, r3
    beq lbl_801BB1B0
    clrlwi. r0, r31, 31
    beq lbl_801BB17C
    lwz r3, 0x7c(r30)
    bl HSD_AObjReqAnim
lbl_801BB17C:
    lwz r0, 0x14(r30)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BB1A0
    fmr f1, f31
    lwz r3, 0x18(r30)
    mr r4, r31
    bl HSD_DObjReqAnimAllByFlags
lbl_801BB1A0:
    fmr f1, f31
    lwz r3, 0x80(r30)
    mr r4, r31
    bl HSD_RObjReqAnimAllByFlags
lbl_801BB1B0:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_JObjReqAnimAllByFlags() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x28
    stfd f31, 0x28(r1)
    bl _savegpr_24
    mr. r24, r3
    fmr f31, f1
    mr r27, r4
    beq lbl_801BB478
    beq lbl_801BB23C
    clrlwi. r0, r27, 31
    beq lbl_801BB208
    lwz r3, 0x7c(r24)
    bl HSD_AObjReqAnim
lbl_801BB208:
    lwz r0, 0x14(r24)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BB22C
    fmr f1, f31
    lwz r3, 0x18(r24)
    mr r4, r27
    bl HSD_DObjReqAnimAllByFlags
lbl_801BB22C:
    fmr f1, f31
    lwz r3, 0x80(r24)
    mr r4, r27
    bl HSD_RObjReqAnimAllByFlags
lbl_801BB23C:
    lwz r0, 0x14(r24)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BB478
    lwz r28, 0x10(r24)
    clrlwi r29, r27, 31
    b lbl_801BB470
lbl_801BB254:
    cmplwi r28, 0x0
    beq lbl_801BB46C
    beq lbl_801BB2A8
    cmplwi r29, 0x0
    beq lbl_801BB274
    fmr f1, f31
    lwz r3, 0x7c(r28)
    bl HSD_AObjReqAnim
lbl_801BB274:
    lwz r0, 0x14(r28)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BB298
    fmr f1, f31
    lwz r3, 0x18(r28)
    mr r4, r27
    bl HSD_DObjReqAnimAllByFlags
lbl_801BB298:
    fmr f1, f31
    lwz r3, 0x80(r28)
    mr r4, r27
    bl HSD_RObjReqAnimAllByFlags
lbl_801BB2A8:
    lwz r0, 0x14(r28)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BB46C
    lwz r31, 0x10(r28)
    b lbl_801BB464
lbl_801BB2BC:
    cmplwi r31, 0x0
    beq lbl_801BB460
    beq lbl_801BB310
    cmplwi r29, 0x0
    beq lbl_801BB2DC
    fmr f1, f31
    lwz r3, 0x7c(r31)
    bl HSD_AObjReqAnim
lbl_801BB2DC:
    lwz r0, 0x14(r31)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BB300
    fmr f1, f31
    lwz r3, 0x18(r31)
    mr r4, r27
    bl HSD_DObjReqAnimAllByFlags
lbl_801BB300:
    fmr f1, f31
    lwz r3, 0x80(r31)
    mr r4, r27
    bl HSD_RObjReqAnimAllByFlags
lbl_801BB310:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BB460
    lwz r30, 0x10(r31)
    b lbl_801BB458
lbl_801BB324:
    cmplwi r30, 0x0
    beq lbl_801BB454
    beq lbl_801BB378
    cmplwi r29, 0x0
    beq lbl_801BB344
    fmr f1, f31
    lwz r3, 0x7c(r30)
    bl HSD_AObjReqAnim
lbl_801BB344:
    lwz r0, 0x14(r30)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BB368
    fmr f1, f31
    lwz r3, 0x18(r30)
    mr r4, r27
    bl HSD_DObjReqAnimAllByFlags
lbl_801BB368:
    fmr f1, f31
    lwz r3, 0x80(r30)
    mr r4, r27
    bl HSD_RObjReqAnimAllByFlags
lbl_801BB378:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BB454
    lwz r26, 0x10(r30)
    b lbl_801BB44C
lbl_801BB38C:
    cmplwi r26, 0x0
    beq lbl_801BB448
    beq lbl_801BB3E0
    cmplwi r29, 0x0
    beq lbl_801BB3AC
    fmr f1, f31
    lwz r3, 0x7c(r26)
    bl HSD_AObjReqAnim
lbl_801BB3AC:
    lwz r0, 0x14(r26)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BB3D0
    fmr f1, f31
    lwz r3, 0x18(r26)
    mr r4, r27
    bl HSD_DObjReqAnimAllByFlags
lbl_801BB3D0:
    fmr f1, f31
    lwz r3, 0x80(r26)
    mr r4, r27
    bl HSD_RObjReqAnimAllByFlags
lbl_801BB3E0:
    lwz r0, 0x14(r26)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BB448
    lwz r25, 0x10(r26)
    b lbl_801BB440
lbl_801BB3F4:
    cmplwi r25, 0x0
    beq lbl_801BB43C
    fmr f1, f31
    mr r3, r25
    mr r4, r27
    bl HSD_JObjReqAnimByFlags
    lwz r0, 0x14(r25)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BB43C
    lwz r24, 0x10(r25)
    b lbl_801BB434
lbl_801BB420:
    fmr f1, f31
    mr r3, r24
    mr r4, r27
    bl HSD_JObjReqAnimAllByFlags
    lwz r24, 0x8(r24)
lbl_801BB434:
    cmplwi r24, 0x0
    bne lbl_801BB420
lbl_801BB43C:
    lwz r25, 0x8(r25)
lbl_801BB440:
    cmplwi r25, 0x0
    bne lbl_801BB3F4
lbl_801BB448:
    lwz r26, 0x8(r26)
lbl_801BB44C:
    cmplwi r26, 0x0
    bne lbl_801BB38C
lbl_801BB454:
    lwz r30, 0x8(r30)
lbl_801BB458:
    cmplwi r30, 0x0
    bne lbl_801BB324
lbl_801BB460:
    lwz r31, 0x8(r31)
lbl_801BB464:
    cmplwi r31, 0x0
    bne lbl_801BB2BC
lbl_801BB46C:
    lwz r28, 0x8(r28)
lbl_801BB470:
    cmplwi r28, 0x0
    bne lbl_801BB254
lbl_801BB478:
    addi r11, r1, 0x28
    lfd f31, 0x28(r1)
    bl _restgpr_24
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_JObjReqAnimAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x7ff
    stw r0, 0x14(r1)
    bl HSD_JObjReqAnimAllByFlags
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

/* el ensamblador en línea de MWCC convierte «bne; blr» en beqlr: esta va en C (lista de FObj de un AObj: la de
 * tipo 0xC pasa al principio) */
void JObjSortAnim(gu32* aobj) {
    gu32* f;
    gu32* pp;

    if (aobj == NULL || aobj[5].v == 0) {
        return;
    }
    for (pp = &aobj[5]; (f = DP(gu32, pp->v)) != NULL; pp = f) {
        if (((u8*)f)[0x13] == 0xC) {
            pp->v = f[0].v;
            f[0].v = aobj[5].v;
            aobj[5].v = GADDR(f);
            return;
        }
    }
}

asm void HSD_JObjAddAnim() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr. r31, r3
    stw r30, 0x18(r1)
    mr r30, r6
    stw r29, 0x14(r1)
    mr r29, r5
    stw r28, 0x10(r1)
    mr r28, r4
    beq lbl_801BB630
    cmplwi r28, 0x0
    beq lbl_801BB5EC
    lwz r3, 0x7c(r31)
    cmplwi r3, 0x0
    beq lbl_801BB558
    bl HSD_AObjRemove
lbl_801BB558:
    lwz r3, 0x8(r28)
    bl HSD_AObjLoadDesc
    stw r3, 0x7c(r31)
    lwz r4, 0x7c(r31)
    cmplwi r4, 0x0
    beq lbl_801BB5B8
    lwz r0, 0x14(r4)
    cmplwi r0, 0x0
    beq lbl_801BB5B8
    addi r3, r4, 0x14
    b lbl_801BB5AC
lbl_801BB584:
    lbz r0, 0x13(r5)
    cmplwi r0, 0xc
    bne lbl_801BB5A8
    lwz r0, 0x0(r5)
    stw r0, 0x0(r3)
    lwz r0, 0x14(r4)
    stw r0, 0x0(r5)
    stw r5, 0x14(r4)
    b lbl_801BB5B8
lbl_801BB5A8:
    mr r3, r5
lbl_801BB5AC:
    lwz r5, 0x0(r3)
    cmplwi r5, 0x0
    bne lbl_801BB584
lbl_801BB5B8:
    lwz r3, 0x80(r31)
    lwz r4, 0xc(r28)
    bl HSD_RObjAddAnimAll
    lwz r0, 0x10(r28)
    clrlwi. r0, r0, 31
    beq lbl_801BB5E0
    mr r3, r31
    li r4, 0x8
    bl HSD_JObjSetFlags
    b lbl_801BB5EC
lbl_801BB5E0:
    mr r3, r31
    li r4, 0x8
    bl HSD_JObjClearFlags
lbl_801BB5EC:
    lwz r0, 0x14(r31)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BB630
    cmplwi r30, 0x0
    beq lbl_801BB610
    lwz r5, 0x8(r30)
    b lbl_801BB614
lbl_801BB610:
    li r5, 0x0
lbl_801BB614:
    cmplwi r29, 0x0
    lwz r3, 0x18(r31)
    beq lbl_801BB628
    lwz r4, 0x8(r29)
    b lbl_801BB62C
lbl_801BB628:
    li r4, 0x0
lbl_801BB62C:
    bl HSD_DObjAddAnimAll
lbl_801BB630:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_JObjAddAnimAll() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    addi r11, r1, 0x40
    bl _savegpr_20
    mr. r31, r3
    mr r30, r4
    mr r29, r5
    mr r28, r6
    beq lbl_801BBA14
    beq lbl_801BB76C
    cmplwi r30, 0x0
    beq lbl_801BB728
    lwz r3, 0x7c(r31)
    cmplwi r3, 0x0
    beq lbl_801BB694
    bl HSD_AObjRemove
lbl_801BB694:
    lwz r3, 0x8(r30)
    bl HSD_AObjLoadDesc
    stw r3, 0x7c(r31)
    lwz r4, 0x7c(r31)
    cmplwi r4, 0x0
    beq lbl_801BB6F4
    lwz r0, 0x14(r4)
    cmplwi r0, 0x0
    beq lbl_801BB6F4
    addi r3, r4, 0x14
    b lbl_801BB6E8
lbl_801BB6C0:
    lbz r0, 0x13(r5)
    cmplwi r0, 0xc
    bne lbl_801BB6E4
    lwz r0, 0x0(r5)
    stw r0, 0x0(r3)
    lwz r0, 0x14(r4)
    stw r0, 0x0(r5)
    stw r5, 0x14(r4)
    b lbl_801BB6F4
lbl_801BB6E4:
    mr r3, r5
lbl_801BB6E8:
    lwz r5, 0x0(r3)
    cmplwi r5, 0x0
    bne lbl_801BB6C0
lbl_801BB6F4:
    lwz r3, 0x80(r31)
    lwz r4, 0xc(r30)
    bl HSD_RObjAddAnimAll
    lwz r0, 0x10(r30)
    clrlwi. r0, r0, 31
    beq lbl_801BB71C
    mr r3, r31
    li r4, 0x8
    bl HSD_JObjSetFlags
    b lbl_801BB728
lbl_801BB71C:
    mr r3, r31
    li r4, 0x8
    bl HSD_JObjClearFlags
lbl_801BB728:
    lwz r0, 0x14(r31)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BB76C
    cmplwi r28, 0x0
    beq lbl_801BB74C
    lwz r5, 0x8(r28)
    b lbl_801BB750
lbl_801BB74C:
    li r5, 0x0
lbl_801BB750:
    cmplwi r29, 0x0
    lwz r3, 0x18(r31)
    beq lbl_801BB764
    lwz r4, 0x8(r29)
    b lbl_801BB768
lbl_801BB764:
    li r4, 0x0
lbl_801BB768:
    bl HSD_DObjAddAnimAll
lbl_801BB76C:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BBA14
    cmplwi r30, 0x0
    lwz r31, 0x10(r31)
    beq lbl_801BB78C
    lwz r30, 0x0(r30)
    b lbl_801BB790
lbl_801BB78C:
    li r30, 0x0
lbl_801BB790:
    cmplwi r29, 0x0
    beq lbl_801BB7A0
    lwz r29, 0x0(r29)
    b lbl_801BB7A4
lbl_801BB7A0:
    li r29, 0x0
lbl_801BB7A4:
    cmplwi r28, 0x0
    beq lbl_801BB7B4
    lwz r28, 0x0(r28)
    b lbl_801BBA0C
lbl_801BB7B4:
    li r28, 0x0
    b lbl_801BBA0C
lbl_801BB7BC:
    cmplwi r31, 0x0
    beq lbl_801BB9CC
    beq lbl_801BB86C
    cmplwi r30, 0x0
    beq lbl_801BB828
    lwz r3, 0x7c(r31)
    cmplwi r3, 0x0
    beq lbl_801BB7E0
    bl HSD_AObjRemove
lbl_801BB7E0:
    lwz r3, 0x8(r30)
    bl HSD_AObjLoadDesc
    stw r3, 0x7c(r31)
    lwz r3, 0x7c(r31)
    bl JObjSortAnim
    lwz r3, 0x80(r31)
    lwz r4, 0xc(r30)
    bl HSD_RObjAddAnimAll
    lwz r0, 0x10(r30)
    clrlwi. r0, r0, 31
    beq lbl_801BB81C
    mr r3, r31
    li r4, 0x8
    bl HSD_JObjSetFlags
    b lbl_801BB828
lbl_801BB81C:
    mr r3, r31
    li r4, 0x8
    bl HSD_JObjClearFlags
lbl_801BB828:
    lwz r0, 0x14(r31)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BB86C
    cmplwi r28, 0x0
    beq lbl_801BB84C
    lwz r5, 0x8(r28)
    b lbl_801BB850
lbl_801BB84C:
    li r5, 0x0
lbl_801BB850:
    cmplwi r29, 0x0
    lwz r3, 0x18(r31)
    beq lbl_801BB864
    lwz r4, 0x8(r29)
    b lbl_801BB868
lbl_801BB864:
    li r4, 0x0
lbl_801BB868:
    bl HSD_DObjAddAnimAll
lbl_801BB86C:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BB9CC
    cmplwi r30, 0x0
    lwz r24, 0x10(r31)
    beq lbl_801BB88C
    lwz r25, 0x0(r30)
    b lbl_801BB890
lbl_801BB88C:
    li r25, 0x0
lbl_801BB890:
    cmplwi r29, 0x0
    beq lbl_801BB8A0
    lwz r26, 0x0(r29)
    b lbl_801BB8A4
lbl_801BB8A0:
    li r26, 0x0
lbl_801BB8A4:
    cmplwi r28, 0x0
    beq lbl_801BB8B4
    lwz r27, 0x0(r28)
    b lbl_801BB9C4
lbl_801BB8B4:
    li r27, 0x0
    b lbl_801BB9C4
lbl_801BB8BC:
    cmplwi r24, 0x0
    beq lbl_801BB984
    mr r3, r24
    mr r4, r25
    mr r5, r26
    mr r6, r27
    bl HSD_JObjAddAnim
    lwz r0, 0x14(r24)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BB984
    cmplwi r25, 0x0
    lwz r20, 0x10(r24)
    beq lbl_801BB8F8
    lwz r21, 0x0(r25)
    b lbl_801BB8FC
lbl_801BB8F8:
    li r21, 0x0
lbl_801BB8FC:
    cmplwi r26, 0x0
    beq lbl_801BB90C
    lwz r22, 0x0(r26)
    b lbl_801BB910
lbl_801BB90C:
    li r22, 0x0
lbl_801BB910:
    cmplwi r27, 0x0
    beq lbl_801BB920
    lwz r23, 0x0(r27)
    b lbl_801BB97C
lbl_801BB920:
    li r23, 0x0
    b lbl_801BB97C
lbl_801BB928:
    mr r3, r20
    mr r4, r21
    mr r5, r22
    mr r6, r23
    bl HSD_JObjAddAnimAll
    cmplwi r21, 0x0
    lwz r20, 0x8(r20)
    beq lbl_801BB950
    lwz r21, 0x4(r21)
    b lbl_801BB954
lbl_801BB950:
    li r21, 0x0
lbl_801BB954:
    cmplwi r22, 0x0
    beq lbl_801BB964
    lwz r22, 0x4(r22)
    b lbl_801BB968
lbl_801BB964:
    li r22, 0x0
lbl_801BB968:
    cmplwi r23, 0x0
    beq lbl_801BB978
    lwz r23, 0x4(r23)
    b lbl_801BB97C
lbl_801BB978:
    li r23, 0x0
lbl_801BB97C:
    cmplwi r20, 0x0
    bne lbl_801BB928
lbl_801BB984:
    cmplwi r25, 0x0
    lwz r24, 0x8(r24)
    beq lbl_801BB998
    lwz r25, 0x4(r25)
    b lbl_801BB99C
lbl_801BB998:
    li r25, 0x0
lbl_801BB99C:
    cmplwi r26, 0x0
    beq lbl_801BB9AC
    lwz r26, 0x4(r26)
    b lbl_801BB9B0
lbl_801BB9AC:
    li r26, 0x0
lbl_801BB9B0:
    cmplwi r27, 0x0
    beq lbl_801BB9C0
    lwz r27, 0x4(r27)
    b lbl_801BB9C4
lbl_801BB9C0:
    li r27, 0x0
lbl_801BB9C4:
    cmplwi r24, 0x0
    bne lbl_801BB8BC
lbl_801BB9CC:
    cmplwi r30, 0x0
    lwz r31, 0x8(r31)
    beq lbl_801BB9E0
    lwz r30, 0x4(r30)
    b lbl_801BB9E4
lbl_801BB9E0:
    li r30, 0x0
lbl_801BB9E4:
    cmplwi r29, 0x0
    beq lbl_801BB9F4
    lwz r29, 0x4(r29)
    b lbl_801BB9F8
lbl_801BB9F4:
    li r29, 0x0
lbl_801BB9F8:
    cmplwi r28, 0x0
    beq lbl_801BBA08
    lwz r28, 0x4(r28)
    b lbl_801BBA0C
lbl_801BBA08:
    li r28, 0x0
lbl_801BBA0C:
    cmplwi r31, 0x0
    bne lbl_801BB7BC
lbl_801BBA14:
    addi r11, r1, 0x40
    bl _restgpr_20
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void JObjUpdateFunc() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stfd f31, 0x70(r1)
    psq_st f31, 0x78(r1), 0, 0
    addi r11, r1, 0x70
    bl _savegpr_27
    mr. r30, r3
    lis r6, lbl_8021A098@ha
    mr r27, r4
    mr r29, r5
    addi r31, r6, lbl_8021A098@l
    beq lbl_801BC350
    cmplwi r27, 0x39
    bgt lbl_801BC350
    lis r4, jumptable_8021A140@ha
    slwi r0, r27, 2
    addi r4, r4, jumptable_8021A140@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lfs f1, 0x0(r29)
    lfd f0, lbl_8027C028(r2)
    fcmpo cr0, f1, f0
    bge lbl_801BBA98
    lfs f0, lbl_8027C030(r2)
    stfs f0, 0x0(r29)
lbl_801BBA98:
    lfd f1, lbl_8027C038(r2)
    lfs f0, 0x0(r29)
    fcmpo cr0, f1, f0
    bge lbl_801BBAB0
    lfs f0, lbl_8027C040(r2)
    stfs f0, 0x0(r29)
lbl_801BBAB0:
    lwz r0, 0x7c(r30)
    cmplwi r0, 0x0
    bne lbl_801BBACC
    addi r5, r31, 0x64
    la r3, lbl_80276D20(r13)
    li r4, 0x24e
    bl __assert
lbl_801BBACC:
    lwz r3, 0x7c(r30)
    lwz r28, 0x18(r3)
    cmplwi r28, 0x0
    bne lbl_801BBAEC
    la r3, lbl_80276D20(r13)
    li r4, 0x250
    la r5, lbl_80276D28(r13)
    bl __assert
lbl_801BBAEC:
    lwz r0, 0x18(r28)
    cmplwi r0, 0x0
    bne lbl_801BBB08
    addi r5, r31, 0x70
    la r3, lbl_80276D20(r13)
    li r4, 0x251
    bl __assert
lbl_801BBB08:
    lwz r4, 0x18(r28)
    addi r3, r1, 0x8
    lfs f1, 0x0(r29)
    bl splArcLengthPoint
    cmplwi r30, 0x0
    lfs f31, 0x8(r1)
    bne lbl_801BBB34
    la r3, lbl_80276D10(r13)
    li r4, 0x3b8
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBB34:
    stfs f31, 0x38(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BBB8C
    cmplwi r30, 0x0
    beq lbl_801BBB8C
    bne lbl_801BBB60
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBB60:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BBB7C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BBB7C
    li r3, 0x1
lbl_801BBB7C:
    cmpwi r3, 0x0
    bne lbl_801BBB8C
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
lbl_801BBB8C:
    cmplwi r30, 0x0
    lfs f31, 0xc(r1)
    bne lbl_801BBBA8
    la r3, lbl_80276D10(r13)
    li r4, 0x3c6
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBBA8:
    stfs f31, 0x3c(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BBC00
    cmplwi r30, 0x0
    beq lbl_801BBC00
    bne lbl_801BBBD4
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBBD4:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BBBF0
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BBBF0
    li r3, 0x1
lbl_801BBBF0:
    cmpwi r3, 0x0
    bne lbl_801BBC00
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
lbl_801BBC00:
    cmplwi r30, 0x0
    lfs f31, 0x10(r1)
    bne lbl_801BBC1C
    la r3, lbl_80276D10(r13)
    li r4, 0x3d4
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBC1C:
    stfs f31, 0x40(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BC350
    cmplwi r30, 0x0
    beq lbl_801BC350
    bne lbl_801BBC48
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBC48:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BBC64
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BBC64
    li r3, 0x1
lbl_801BBC64:
    cmpwi r3, 0x0
    bne lbl_801BC350
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
    b lbl_801BC350
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 10, 10
    beq lbl_801BBCA4
    lwz r3, 0x80(r30)
    lis r4, 0x4000
    li r5, 0x0
    bl HSD_RObjGetByType
    cmplwi r3, 0x0
    beq lbl_801BBCA4
    lfs f0, 0x0(r29)
    stfs f0, 0xc(r3)
lbl_801BBCA4:
    cmplwi r30, 0x0
    lfs f31, 0x0(r29)
    bne lbl_801BBCC0
    la r3, lbl_80276D10(r13)
    li r4, 0x2a4
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBCC0:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_801BBCDC
    addi r5, r31, 0x80
    la r3, lbl_80276D10(r13)
    li r4, 0x2a5
    bl __assert
lbl_801BBCDC:
    stfs f31, 0x1c(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BC350
    cmplwi r30, 0x0
    beq lbl_801BC350
    bne lbl_801BBD08
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBD08:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BBD24
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BBD24
    li r3, 0x1
lbl_801BBD24:
    cmpwi r3, 0x0
    bne lbl_801BC350
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
    b lbl_801BC350
    cmplwi r30, 0x0
    lfs f31, 0x0(r29)
    bne lbl_801BBD54
    la r3, lbl_80276D10(r13)
    li r4, 0x2b8
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBD54:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_801BBD70
    addi r5, r31, 0x80
    la r3, lbl_80276D10(r13)
    li r4, 0x2b9
    bl __assert
lbl_801BBD70:
    stfs f31, 0x20(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BC350
    cmplwi r30, 0x0
    beq lbl_801BC350
    bne lbl_801BBD9C
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBD9C:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BBDB8
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BBDB8
    li r3, 0x1
lbl_801BBDB8:
    cmpwi r3, 0x0
    bne lbl_801BC350
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
    b lbl_801BC350
    cmplwi r30, 0x0
    lfs f31, 0x0(r29)
    bne lbl_801BBDE8
    la r3, lbl_80276D10(r13)
    li r4, 0x2cc
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBDE8:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_801BBE04
    addi r5, r31, 0x80
    la r3, lbl_80276D10(r13)
    li r4, 0x2cd
    bl __assert
lbl_801BBE04:
    stfs f31, 0x24(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BC350
    cmplwi r30, 0x0
    beq lbl_801BC350
    bne lbl_801BBE30
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBE30:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BBE4C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BBE4C
    li r3, 0x1
lbl_801BBE4C:
    cmpwi r3, 0x0
    bne lbl_801BC350
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
    b lbl_801BC350
    cmplwi r30, 0x0
    lfs f31, 0x0(r29)
    bne lbl_801BBE7C
    la r3, lbl_80276D10(r13)
    li r4, 0x3b8
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBE7C:
    stfs f31, 0x38(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BC350
    cmplwi r30, 0x0
    beq lbl_801BC350
    bne lbl_801BBEA8
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBEA8:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BBEC4
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BBEC4
    li r3, 0x1
lbl_801BBEC4:
    cmpwi r3, 0x0
    bne lbl_801BC350
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
    b lbl_801BC350
    cmplwi r30, 0x0
    lfs f31, 0x0(r29)
    bne lbl_801BBEF4
    la r3, lbl_80276D10(r13)
    li r4, 0x3c6
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBEF4:
    stfs f31, 0x3c(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BC350
    cmplwi r30, 0x0
    beq lbl_801BC350
    bne lbl_801BBF20
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBF20:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BBF3C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BBF3C
    li r3, 0x1
lbl_801BBF3C:
    cmpwi r3, 0x0
    bne lbl_801BC350
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
    b lbl_801BC350
    cmplwi r30, 0x0
    lfs f31, 0x0(r29)
    bne lbl_801BBF6C
    la r3, lbl_80276D10(r13)
    li r4, 0x3d4
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBF6C:
    stfs f31, 0x40(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BC350
    cmplwi r30, 0x0
    beq lbl_801BC350
    bne lbl_801BBF98
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBF98:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BBFB4
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BBFB4
    li r3, 0x1
lbl_801BBFB4:
    cmpwi r3, 0x0
    bne lbl_801BC350
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
    b lbl_801BC350
    cmplwi r30, 0x0
    lfs f31, 0x0(r29)
    bne lbl_801BBFE4
    la r3, lbl_80276D10(r13)
    li r4, 0x325
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BBFE4:
    stfs f31, 0x2c(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BC350
    cmplwi r30, 0x0
    beq lbl_801BC350
    bne lbl_801BC010
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC010:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BC02C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BC02C
    li r3, 0x1
lbl_801BC02C:
    cmpwi r3, 0x0
    bne lbl_801BC350
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
    b lbl_801BC350
    cmplwi r30, 0x0
    lfs f31, 0x0(r29)
    bne lbl_801BC05C
    la r3, lbl_80276D10(r13)
    li r4, 0x333
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC05C:
    stfs f31, 0x30(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BC350
    cmplwi r30, 0x0
    beq lbl_801BC350
    bne lbl_801BC088
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC088:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BC0A4
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BC0A4
    li r3, 0x1
lbl_801BC0A4:
    cmpwi r3, 0x0
    bne lbl_801BC350
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
    b lbl_801BC350
    cmplwi r30, 0x0
    lfs f31, 0x0(r29)
    bne lbl_801BC0D4
    la r3, lbl_80276D10(r13)
    li r4, 0x341
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC0D4:
    stfs f31, 0x34(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_801BC350
    cmplwi r30, 0x0
    beq lbl_801BC350
    bne lbl_801BC100
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC100:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BC11C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BC11C
    li r3, 0x1
lbl_801BC11C:
    cmpwi r3, 0x0
    bne lbl_801BC350
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
    b lbl_801BC350
    lfs f1, 0x0(r29)
    lfd f0, lbl_8027C048(r2)
    fcmpo cr0, f1, f0
    ble lbl_801BC14C
    li r4, 0x10
    bl HSD_JObjClearFlagsAll
    b lbl_801BC350
lbl_801BC14C:
    li r4, 0x10
    bl HSD_JObjSetFlagsAll
    b lbl_801BC350
    lfs f1, 0x0(r29)
    lfd f0, lbl_8027C048(r2)
    fcmpo cr0, f1, f0
    ble lbl_801BC174
    li r4, 0x10
    bl HSD_JObjClearFlags
    b lbl_801BC350
lbl_801BC174:
    li r4, 0x10
    bl HSD_JObjSetFlags
    b lbl_801BC350
    lwz r28, lbl_8027799C(r13)
    lis r31, 0x4330
    lfd f31, lbl_8027C050(r2)
    b lbl_801BC1C0
lbl_801BC190:
    lwz r0, 0x0(r29)
    mr r3, r30
    stw r31, 0x48(r1)
    mr r4, r27
    xoris r0, r0, 0x8000
    lwz r12, 0x4(r28)
    stw r0, 0x4c(r1)
    lfd f0, 0x48(r1)
    fsubs f1, f0, f31
    mtctr r12
    bctrl
    lwz r28, 0x0(r28)
lbl_801BC1C0:
    cmplwi r28, 0x0
    bne lbl_801BC190
    b lbl_801BC350
    lwz r28, lbl_8027799C(r13)
    b lbl_801BC1F0
lbl_801BC1D4:
    lwz r12, 0x4(r28)
    mr r3, r30
    mr r4, r27
    lfs f1, 0x0(r29)
    mtctr r12
    bctrl
    lwz r28, 0x0(r28)
lbl_801BC1F0:
    cmplwi r28, 0x0
    bne lbl_801BC1D4
    b lbl_801BC350
    lwz r12, lbl_802779A0(r13)
    lwz r0, 0x0(r29)
    cmplwi r12, 0x0
    clrlwi r4, r0, 26
    extrwi r5, r0, 24, 2
    beq lbl_801BC350
    mr r6, r30
    li r3, 0x0
    mtctr r12
    bctrl
    b lbl_801BC350
    lwz r12, lbl_802779A4(r13)
    cmplwi r12, 0x0
    beq lbl_801BC350
    lwz r3, 0x0(r29)
    mtctr r12
    bctrl
    b lbl_801BC350
    lwz r12, lbl_802779A8(r13)
    cmplwi r12, 0x0
    beq lbl_801BC350
    lwz r4, 0x0(r29)
    mtctr r12
    bctrl
    b lbl_801BC350
    lfs f0, 0x0(r29)
    stfs f0, 0x44(r30)
    lfs f0, 0x4(r29)
    stfs f0, 0x54(r30)
    lfs f0, 0x8(r29)
    stfs f0, 0x64(r30)
    b lbl_801BC350
    lfs f0, 0x0(r29)
    stfs f0, 0x48(r30)
    lfs f0, 0x4(r29)
    stfs f0, 0x58(r30)
    lfs f0, 0x8(r29)
    stfs f0, 0x68(r30)
    b lbl_801BC350
    lfs f0, 0x0(r29)
    stfs f0, 0x4c(r30)
    lfs f0, 0x4(r29)
    stfs f0, 0x5c(r30)
    lfs f0, 0x8(r29)
    stfs f0, 0x6c(r30)
    b lbl_801BC350
    lfs f0, 0x0(r29)
    stfs f0, 0x50(r30)
    lfs f0, 0x4(r29)
    stfs f0, 0x60(r30)
    lfs f0, 0x8(r29)
    stfs f0, 0x70(r30)
    b lbl_801BC350
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_801BC2F0
    addi r3, r3, 0x44
    addi r4, r30, 0x44
    addi r5, r1, 0x14
    bl HSD_MtxInverseConcat
    b lbl_801BC2FC
lbl_801BC2F0:
    addi r3, r30, 0x44
    addi r4, r1, 0x14
    bl PSMTXCopy
lbl_801BC2FC:
    cmplwi r27, 0x36
    beq lbl_801BC30C
    cmplwi r27, 0x38
    bne lbl_801BC318
lbl_801BC30C:
    addi r3, r1, 0x14
    addi r4, r30, 0x38
    bl HSD_MtxGetTranslate
lbl_801BC318:
    cmplwi r27, 0x36
    beq lbl_801BC328
    cmplwi r27, 0x37
    bne lbl_801BC334
lbl_801BC328:
    addi r3, r1, 0x14
    addi r4, r30, 0x1c
    bl HSD_MtxGetRotation
lbl_801BC334:
    cmplwi r27, 0x36
    beq lbl_801BC344
    cmplwi r27, 0x39
    bne lbl_801BC350
lbl_801BC344:
    addi r3, r1, 0x14
    addi r4, r30, 0x2c
    bl HSD_MtxGetScale
lbl_801BC350:
    psq_l f31, 0x78(r1), 0, 0
    addi r11, r1, 0x70
    lfd f31, 0x70(r1)
    bl _restgpr_27
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void HSD_JObjAnim() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    stw r30, 0x8(r1)
    beq lbl_801BC4BC
    beq lbl_801BC484
    bne lbl_801BC3A4
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC3A4:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r5, r4, 0, 8, 8
    bne lbl_801BC3C0
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BC3C0
    li r3, 0x1
lbl_801BC3C0:
    cmpwi r3, 0x0
    bne lbl_801BC484
    cmplwi r5, 0x0
    beq lbl_801BC42C
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_801BC484
    lwz r30, 0xc(r31)
    cmplwi r30, 0x0
    beq lbl_801BC484
    bne lbl_801BC3F8
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC3F8:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BC414
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BC414
    li r3, 0x1
lbl_801BC414:
    cmpwi r3, 0x0
    beq lbl_801BC484
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
    b lbl_801BC484
lbl_801BC42C:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_801BC444
    lwz r0, 0x14(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_801BC478
lbl_801BC444:
    rlwinm r3, r4, 0, 9, 10
    subis r0, r3, 0x20
    cmplwi r0, 0x0
    beq lbl_801BC478
    subis r0, r3, 0x40
    cmplwi r0, 0x0
    beq lbl_801BC478
    subis r0, r3, 0x60
    cmplwi r0, 0x0
    beq lbl_801BC478
    lwz r0, 0x80(r31)
    cmplwi r0, 0x0
    beq lbl_801BC484
lbl_801BC478:
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
lbl_801BC484:
    lwz r5, 0x0(r31)
    mr r4, r31
    lwz r3, 0x7c(r31)
    lwz r5, 0x50(r5)
    bl HSD_AObjInterpretAnim
    lwz r3, 0x80(r31)
    bl HSD_RObjAnimAll
    lwz r0, 0x14(r31)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BC4BC
    lwz r3, 0x18(r31)
    bl HSD_DObjAnimAll
lbl_801BC4BC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void JObjAnimAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr. r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    beq lbl_801BC7FC
    beq lbl_801BC62C
    beq lbl_801BC5F4
    bne lbl_801BC514
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC514:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r5, r4, 0, 8, 8
    bne lbl_801BC530
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BC530
    li r3, 0x1
lbl_801BC530:
    cmpwi r3, 0x0
    bne lbl_801BC5F4
    cmplwi r5, 0x0
    beq lbl_801BC59C
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_801BC5F4
    lwz r28, 0xc(r31)
    cmplwi r28, 0x0
    beq lbl_801BC5F4
    bne lbl_801BC568
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC568:
    lwz r4, 0x14(r28)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BC584
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BC584
    li r3, 0x1
lbl_801BC584:
    cmpwi r3, 0x0
    beq lbl_801BC5F4
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
    b lbl_801BC5F4
lbl_801BC59C:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_801BC5B4
    lwz r0, 0x14(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_801BC5E8
lbl_801BC5B4:
    rlwinm r3, r4, 0, 9, 10
    subis r0, r3, 0x20
    cmplwi r0, 0x0
    beq lbl_801BC5E8
    subis r0, r3, 0x40
    cmplwi r0, 0x0
    beq lbl_801BC5E8
    subis r0, r3, 0x60
    cmplwi r0, 0x0
    beq lbl_801BC5E8
    lwz r0, 0x80(r31)
    cmplwi r0, 0x0
    beq lbl_801BC5F4
lbl_801BC5E8:
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
lbl_801BC5F4:
    lwz r5, 0x0(r31)
    mr r4, r31
    lwz r3, 0x7c(r31)
    lwz r5, 0x50(r5)
    bl HSD_AObjInterpretAnim
    lwz r3, 0x80(r31)
    bl HSD_RObjAnimAll
    lwz r0, 0x14(r31)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BC62C
    lwz r3, 0x18(r31)
    bl HSD_DObjAnimAll
lbl_801BC62C:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BC7FC
    lwz r31, 0x10(r31)
    b lbl_801BC7F4
lbl_801BC640:
    cmplwi r31, 0x0
    beq lbl_801BC7F0
    beq lbl_801BC72C
    beq lbl_801BC6F4
    mr r3, r31
    bl HSD_JObjMtxIsDirty
    cmpwi r3, 0x0
    bne lbl_801BC6F4
    lwz r3, 0x14(r31)
    rlwinm. r0, r3, 0, 8, 8
    beq lbl_801BC69C
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_801BC6F4
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_801BC6F4
    bl HSD_JObjMtxIsDirty
    cmpwi r3, 0x0
    beq lbl_801BC6F4
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
    b lbl_801BC6F4
lbl_801BC69C:
    lwz r4, 0xc(r31)
    cmplwi r4, 0x0
    beq lbl_801BC6B4
    lwz r0, 0x14(r4)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_801BC6E8
lbl_801BC6B4:
    rlwinm r3, r3, 0, 9, 10
    subis r0, r3, 0x20
    cmplwi r0, 0x0
    beq lbl_801BC6E8
    subis r0, r3, 0x40
    cmplwi r0, 0x0
    beq lbl_801BC6E8
    subis r0, r3, 0x60
    cmplwi r0, 0x0
    beq lbl_801BC6E8
    lwz r0, 0x80(r31)
    cmplwi r0, 0x0
    beq lbl_801BC6F4
lbl_801BC6E8:
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
lbl_801BC6F4:
    lwz r5, 0x0(r31)
    mr r4, r31
    lwz r3, 0x7c(r31)
    lwz r5, 0x50(r5)
    bl HSD_AObjInterpretAnim
    lwz r3, 0x80(r31)
    bl HSD_RObjAnimAll
    lwz r0, 0x14(r31)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BC72C
    lwz r3, 0x18(r31)
    bl HSD_DObjAnimAll
lbl_801BC72C:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BC7F0
    lwz r30, 0x10(r31)
    b lbl_801BC7E8
lbl_801BC740:
    cmplwi r30, 0x0
    beq lbl_801BC7E4
    beq lbl_801BC78C
    mr r3, r30
    bl HSD_JObjCheckDepend
    lwz r5, 0x0(r30)
    mr r4, r30
    lwz r3, 0x7c(r30)
    lwz r5, 0x50(r5)
    bl HSD_AObjInterpretAnim
    lwz r3, 0x80(r30)
    bl HSD_RObjAnimAll
    lwz r0, 0x14(r30)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BC78C
    lwz r3, 0x18(r30)
    bl HSD_DObjAnimAll
lbl_801BC78C:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BC7E4
    lwz r29, 0x10(r30)
    b lbl_801BC7DC
lbl_801BC7A0:
    cmplwi r29, 0x0
    beq lbl_801BC7D8
    mr r3, r29
    bl HSD_JObjAnim
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BC7D8
    lwz r28, 0x10(r29)
    b lbl_801BC7D0
lbl_801BC7C4:
    mr r3, r28
    bl JObjAnimAll
    lwz r28, 0x8(r28)
lbl_801BC7D0:
    cmplwi r28, 0x0
    bne lbl_801BC7C4
lbl_801BC7D8:
    lwz r29, 0x8(r29)
lbl_801BC7DC:
    cmplwi r29, 0x0
    bne lbl_801BC7A0
lbl_801BC7E4:
    lwz r30, 0x8(r30)
lbl_801BC7E8:
    cmplwi r30, 0x0
    bne lbl_801BC740
lbl_801BC7F0:
    lwz r31, 0x8(r31)
lbl_801BC7F4:
    cmplwi r31, 0x0
    bne lbl_801BC640
lbl_801BC7FC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_JObjAnimAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801BC844
    bl HSD_AObjInitEndCallBack
    mr r3, r31
    bl JObjAnimAll
    bl HSD_AObjInvokeCallBacks
lbl_801BC844:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void setupInstanceMtx() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr. r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    beq lbl_801BC8C4
    bne lbl_801BC898
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC898:
    lwz r4, 0x14(r29)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BC8B4
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BC8B4
    li r3, 0x1
lbl_801BC8B4:
    cmpwi r3, 0x0
    beq lbl_801BC8C4
    mr r3, r29
    bl HSD_JObjSetupMatrixSub
lbl_801BC8C4:
    lwz r31, 0x10(r29)
    cmplwi r31, 0x0
    beq lbl_801BC910
    bne lbl_801BC8E4
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC8E4:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BC900
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BC900
    li r3, 0x1
lbl_801BC900:
    cmpwi r3, 0x0
    beq lbl_801BC910
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_801BC910:
    lwz r3, 0x10(r29)
    mr r4, r30
    addi r3, r3, 0x44
    bl PSMTXInverse
    mr r4, r30
    mr r5, r30
    addi r3, r29, 0x44
    bl PSMTXConcat
    cmplwi r28, 0x0
    beq lbl_801BC94C
    mr r3, r28
    mr r4, r30
    mr r5, r30
    bl PSMTXConcat
    b lbl_801BC968
lbl_801BC94C:
    bl HSD_CObjGetCurrent
    cmplwi r3, 0x0
    beq lbl_801BC968
    mr r4, r30
    mr r5, r30
    addi r3, r3, 0x54
    bl PSMTXConcat
lbl_801BC968:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_JObjDispAll() {
    nofralloc
    stwu r1, -0x180(r1)
    mflr r0
    stw r0, 0x184(r1)
    addi r11, r1, 0x180
    bl _savegpr_24
    mr. r26, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    beq lbl_801BCEB4
    lwz r7, 0x14(r26)
    rlwinm. r0, r7, 0, 19, 19
    beq lbl_801BCC90
    rlwinm. r0, r7, 0, 27, 27
    bne lbl_801BCEB4
    cmplwi r26, 0x0
    beq lbl_801BCA0C
    bne lbl_801BC9E0
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BC9E0:
    lwz r4, 0x14(r26)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BC9FC
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BC9FC
    li r3, 0x1
lbl_801BC9FC:
    cmpwi r3, 0x0
    beq lbl_801BCA0C
    mr r3, r26
    bl HSD_JObjSetupMatrixSub
lbl_801BCA0C:
    lwz r30, 0x10(r26)
    cmplwi r30, 0x0
    beq lbl_801BCA58
    bne lbl_801BCA2C
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BCA2C:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BCA48
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BCA48
    li r3, 0x1
lbl_801BCA48:
    cmpwi r3, 0x0
    beq lbl_801BCA58
    mr r3, r30
    bl HSD_JObjSetupMatrixSub
lbl_801BCA58:
    lwz r3, 0x10(r26)
    addi r4, r1, 0x128
    addi r3, r3, 0x44
    bl PSMTXInverse
    addi r4, r1, 0x128
    addi r3, r26, 0x44
    mr r5, r4
    bl PSMTXConcat
    cmplwi r27, 0x0
    beq lbl_801BCA94
    addi r4, r1, 0x128
    mr r3, r27
    mr r5, r4
    bl PSMTXConcat
    b lbl_801BCAB0
lbl_801BCA94:
    bl HSD_CObjGetCurrent
    cmplwi r3, 0x0
    beq lbl_801BCAB0
    addi r4, r1, 0x128
    addi r3, r3, 0x54
    mr r5, r4
    bl PSMTXConcat
lbl_801BCAB0:
    lwz r26, 0x10(r26)
    cmplwi r26, 0x0
    beq lbl_801BCEB4
    lwz r3, 0x14(r26)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_801BCBB4
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_801BCEB4
    mr r3, r26
    bl HSD_JObjSetupMatrix
    lwz r3, 0x10(r26)
    bl HSD_JObjSetupMatrix
    lwz r3, 0x10(r26)
    addi r4, r1, 0xf8
    addi r3, r3, 0x44
    bl PSMTXInverse
    addi r4, r1, 0xf8
    addi r3, r26, 0x44
    mr r5, r4
    bl PSMTXConcat
    addi r4, r1, 0xf8
    addi r3, r1, 0x128
    mr r5, r4
    bl PSMTXConcat
    lwz r25, 0x10(r26)
    cmplwi r25, 0x0
    beq lbl_801BCEB4
    lwz r3, 0x14(r25)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_801BCB58
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_801BCEB4
    mr r4, r25
    addi r3, r1, 0xf8
    addi r5, r1, 0x98
    bl setupInstanceMtx
    lwz r3, 0x10(r25)
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0x98
    bl HSD_JObjDispAll
    b lbl_801BCEB4
lbl_801BCB58:
    slwi r0, r28, 18
    and. r0, r3, r0
    beq lbl_801BCB78
    mr r3, r25
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0xf8
    bl HSD_JObjDisp
lbl_801BCB78:
    lwz r3, 0x14(r25)
    slwi r0, r28, 28
    and. r0, r3, r0
    beq lbl_801BCEB4
    lwz r24, 0x10(r25)
    b lbl_801BCBA8
lbl_801BCB90:
    mr r3, r24
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0xf8
    bl HSD_JObjDispAll
    lwz r24, 0x8(r24)
lbl_801BCBA8:
    cmplwi r24, 0x0
    bne lbl_801BCB90
    b lbl_801BCEB4
lbl_801BCBB4:
    slwi r24, r28, 18
    and. r0, r3, r24
    beq lbl_801BCBD4
    mr r3, r26
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0x128
    bl HSD_JObjDisp
lbl_801BCBD4:
    lwz r0, 0x14(r26)
    slwi r27, r28, 28
    and. r0, r0, r27
    beq lbl_801BCEB4
    lwz r26, 0x10(r26)
    b lbl_801BCC84
lbl_801BCBEC:
    cmplwi r26, 0x0
    beq lbl_801BCC80
    lwz r3, 0x14(r26)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_801BCC30
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_801BCC80
    mr r4, r26
    addi r3, r1, 0x128
    addi r5, r1, 0x68
    bl setupInstanceMtx
    lwz r3, 0x10(r26)
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0x68
    bl HSD_JObjDispAll
    b lbl_801BCC80
lbl_801BCC30:
    and. r0, r3, r24
    beq lbl_801BCC4C
    mr r3, r26
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0x128
    bl HSD_JObjDisp
lbl_801BCC4C:
    lwz r0, 0x14(r26)
    and. r0, r0, r27
    beq lbl_801BCC80
    lwz r25, 0x10(r26)
    b lbl_801BCC78
lbl_801BCC60:
    mr r3, r25
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0x128
    bl HSD_JObjDispAll
    lwz r25, 0x8(r25)
lbl_801BCC78:
    cmplwi r25, 0x0
    bne lbl_801BCC60
lbl_801BCC80:
    lwz r26, 0x8(r26)
lbl_801BCC84:
    cmplwi r26, 0x0
    bne lbl_801BCBEC
    b lbl_801BCEB4
lbl_801BCC90:
    slwi r31, r28, 18
    and. r0, r7, r31
    beq lbl_801BCCA0
    bl HSD_JObjDisp
lbl_801BCCA0:
    lwz r0, 0x14(r26)
    slwi r30, r28, 28
    and. r0, r0, r30
    beq lbl_801BCEB4
    lwz r26, 0x10(r26)
    b lbl_801BCEAC
lbl_801BCCB8:
    cmplwi r26, 0x0
    beq lbl_801BCEA8
    lwz r3, 0x14(r26)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_801BCDD8
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_801BCEA8
    mr r3, r26
    bl HSD_JObjSetupMatrix
    lwz r3, 0x10(r26)
    bl HSD_JObjSetupMatrix
    lwz r3, 0x10(r26)
    addi r4, r1, 0xc8
    addi r3, r3, 0x44
    bl PSMTXInverse
    addi r4, r1, 0xc8
    addi r3, r26, 0x44
    mr r5, r4
    bl PSMTXConcat
    cmplwi r27, 0x0
    beq lbl_801BCD20
    addi r4, r1, 0xc8
    mr r3, r27
    mr r5, r4
    bl PSMTXConcat
    b lbl_801BCD3C
lbl_801BCD20:
    bl HSD_CObjGetCurrent
    cmplwi r3, 0x0
    beq lbl_801BCD3C
    bl HSD_CObjGetViewingMtxPtrDirect
    addi r4, r1, 0xc8
    mr r5, r4
    bl PSMTXConcat
lbl_801BCD3C:
    lwz r25, 0x10(r26)
    cmplwi r25, 0x0
    beq lbl_801BCEA8
    lwz r3, 0x14(r25)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_801BCD84
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_801BCEA8
    mr r4, r25
    addi r3, r1, 0xc8
    addi r5, r1, 0x38
    bl setupInstanceMtx
    lwz r3, 0x10(r25)
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0x38
    bl HSD_JObjDispAll
    b lbl_801BCEA8
lbl_801BCD84:
    and. r0, r3, r31
    beq lbl_801BCDA0
    mr r3, r25
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0xc8
    bl HSD_JObjDisp
lbl_801BCDA0:
    lwz r0, 0x14(r25)
    and. r0, r0, r30
    beq lbl_801BCEA8
    lwz r24, 0x10(r25)
    b lbl_801BCDCC
lbl_801BCDB4:
    mr r3, r24
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0xc8
    bl HSD_JObjDispAll
    lwz r24, 0x8(r24)
lbl_801BCDCC:
    cmplwi r24, 0x0
    bne lbl_801BCDB4
    b lbl_801BCEA8
lbl_801BCDD8:
    and. r0, r3, r31
    beq lbl_801BCDF4
    mr r3, r26
    mr r4, r27
    mr r5, r28
    mr r6, r29
    bl HSD_JObjDisp
lbl_801BCDF4:
    lwz r0, 0x14(r26)
    and. r0, r0, r30
    beq lbl_801BCEA8
    lwz r25, 0x10(r26)
    b lbl_801BCEA0
lbl_801BCE08:
    cmplwi r25, 0x0
    beq lbl_801BCE9C
    lwz r3, 0x14(r25)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_801BCE4C
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_801BCE9C
    mr r3, r27
    mr r4, r25
    addi r5, r1, 0x8
    bl setupInstanceMtx
    lwz r3, 0x10(r25)
    mr r5, r28
    mr r6, r29
    addi r4, r1, 0x8
    bl HSD_JObjDispAll
    b lbl_801BCE9C
lbl_801BCE4C:
    and. r0, r3, r31
    beq lbl_801BCE68
    mr r3, r25
    mr r4, r27
    mr r5, r28
    mr r6, r29
    bl HSD_JObjDisp
lbl_801BCE68:
    lwz r0, 0x14(r25)
    and. r0, r0, r30
    beq lbl_801BCE9C
    lwz r24, 0x10(r25)
    b lbl_801BCE94
lbl_801BCE7C:
    mr r3, r24
    mr r4, r27
    mr r5, r28
    mr r6, r29
    bl HSD_JObjDispAll
    lwz r24, 0x8(r24)
lbl_801BCE94:
    cmplwi r24, 0x0
    bne lbl_801BCE7C
lbl_801BCE9C:
    lwz r25, 0x8(r25)
lbl_801BCEA0:
    cmplwi r25, 0x0
    bne lbl_801BCE08
lbl_801BCEA8:
    lwz r26, 0x8(r26)
lbl_801BCEAC:
    cmplwi r26, 0x0
    bne lbl_801BCCB8
lbl_801BCEB4:
    addi r11, r1, 0x180
    bl _restgpr_24
    lwz r0, 0x184(r1)
    mtlr r0
    addi r1, r1, 0x180
    blr
}

asm void HSD_CObjGetViewingMtxPtrDirect() {
    nofralloc
    addi r3, r3, 0x54
    blr
}

asm void HSD_JObjSetupMatrix() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801BCF30
    bne lbl_801BCF00
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BCF00:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BCF1C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BCF1C
    li r3, 0x1
lbl_801BCF1C:
    cmpwi r3, 0x0
    bne lbl_801BCF28
    b lbl_801BCF30
lbl_801BCF28:
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_801BCF30:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void* HSD_VecAlloc(void);
void HSD_VecFree(void* v);
void HSD_MtxSRT(f32* m, HSD_Vec3* vs, f32* r, HSD_Vec3* vt, HSD_Vec3* psv);
void HSD_MtxSRTQuat(f32* m, HSD_Vec3* vs, f32* q, HSD_Vec3* vt, HSD_Vec3* psv);
void PSMTXConcat(f32* a, f32* b, f32* ab);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
#define JOBJ_MTX_DIRTY(j) (!((j)->flags & 0x800000) && ((j)->flags & 0x40))
#define JMTX(j) ((f32*)((u8*)(j) + 0x44))

void HSD_JObjMakeMatrix(HSD_JObj* jobj) {
    HSD_JObj* parent = DP(HSD_JObj, jobj->parent);
    HSD_Vec3* psv;
    gu32* aobj;

    if (parent != NULL && JOBJ_MTX_DIRTY(parent)) {
        HSD_JObjSetupMatrixSub(parent);
    }
    /* escala acumulada (para compensar la del padre) */
    if (jobj->flags & 8) {
        if (parent != NULL && parent->scl != 0) {
            if (jobj->scl == 0) {
                DP_SET(jobj->scl, HSD_VecAlloc());
            }
            *DP(HSD_Vec3, jobj->scl) = *DP(HSD_Vec3, parent->scl);
        } else if (jobj->scl != 0) {
            HSD_VecFree(DP(void, jobj->scl));
            jobj->scl = 0;
        }
    } else {
        HSD_Vec3* s;

        if (jobj->scl == 0) {
            DP_SET(jobj->scl, HSD_VecAlloc());
        }
        s = DP(HSD_Vec3, jobj->scl);
        if (parent != NULL && parent->scl != 0) {
            HSD_Vec3* ps = DP(HSD_Vec3, parent->scl);

            s->x = jobj->scale.x * ps->x;
            s->y = jobj->scale.y * ps->y;
            s->z = jobj->scale.z * ps->z;
        } else {
            *s = jobj->scale;
        }
    }
    psv = (parent != NULL && parent->scl != 0) ? DP(HSD_Vec3, parent->scl) : NULL;
    if (jobj->flags & 0x20000) {
        HSD_MtxSRTQuat(JMTX(jobj), &jobj->scale, (f32*)((u8*)jobj + 0x1C), &jobj->translate, psv);
    } else {
        HSD_MtxSRT(JMTX(jobj), &jobj->scale, (f32*)((u8*)jobj + 0x1C), &jobj->translate, psv);
    }
    if (parent != NULL) {
        PSMTXConcat(JMTX(parent), JMTX(jobj), JMTX(jobj));
    }
    /* posición restringida al JObj de su AObj */
    aobj = DP(gu32, jobj->aobj);
    if (aobj != NULL) {
        HSD_JObj* t = DP(HSD_JObj, aobj[0x18 / 4].v);

        if (t != NULL) {
            HSD_Vec3 v;

            if (JOBJ_MTX_DIRTY(t)) {
                HSD_JObjSetupMatrixSub(t);
            }
            PSMTXMultVec(JMTX(t), &jobj->translate, &v);
            ((gf32*)JMTX(jobj))[3].v = v.x;
            ((gf32*)JMTX(jobj))[7].v = v.y;
            ((gf32*)JMTX(jobj))[11].v = v.z;
        }
    }
}

/* RKO (30/09/26 22:50) — T5.45: C del port de la petición y la carga de animaciones de un JObj y de su árbol: AObj propio,
 * DObj (si el JObj no es de partículas ni spline) y RObj; los descriptores de animación van en árboles paralelos al de
 * JObj (hijo en +0, hermano en +4). JObjSortAnim es el mismo C que compila el DOL (arriba, en la sección MWCC). */
#include "sysdolphin/aobj.h"
#include "sysdolphin/robj.h"

#define JOBJ_DOBJ_UNION(j) (!((j)->flags & (JOBJ_PTCL | JOBJ_SPLINE)))

/* árbol de animación de articulaciones (AnimJoint) y los de material y forma, paralelos al de JObj */
typedef struct DISC_STRUCT HSD_AnimJoint {
    DISC_PTR(struct HSD_AnimJoint) child; /* 0x00 */
    DISC_PTR(struct HSD_AnimJoint) next;  /* 0x04 */
    DISC_PTR(HSD_AObjDesc) aobjdesc;      /* 0x08 */
    DISC_PTR(void) robj_anim;             /* 0x0C */
    u32 flags;                            /* 0x10 bit 0 = escala acumulada (JObj flag 8) */
} HSD_AnimJoint;

typedef struct DISC_STRUCT HSD_SubAnimJoint {
    DISC_PTR(struct HSD_SubAnimJoint) child; /* 0x00 */
    DISC_PTR(struct HSD_SubAnimJoint) next;  /* 0x04 */
    DISC_PTR(void) anim;                     /* 0x08 MatAnim / ShapeAnim (listas por DObj) */
} HSD_SubAnimJoint;

void HSD_DObjReqAnimAllByFlags(HSD_DObj* dobj, u32 flags, f32 frame);
void HSD_DObjAddAnimAll(HSD_DObj* dobj, gu32* matanim, gu32* shapeanim);
void HSD_JObjSetFlags(HSD_JObj* jobj, u32 flags);
void HSD_JObjClearFlags(HSD_JObj* jobj, u32 flags);
void JObjSortAnim(gu32* aobj);
void HSD_JObjReqAnimByFlags(HSD_JObj* jobj, u32 flags, f32 frame);
void HSD_JObjReqAnimAllByFlags(HSD_JObj* jobj, u32 flags, f32 frame);
void HSD_JObjReqAnimAll(HSD_JObj* jobj, f32 frame);
void HSD_JObjAddAnim(HSD_JObj* jobj, HSD_AnimJoint* an, HSD_SubAnimJoint* mat, HSD_SubAnimJoint* sh);
void HSD_JObjAddAnimAll(HSD_JObj* jobj, HSD_AnimJoint* an, HSD_SubAnimJoint* mat, HSD_SubAnimJoint* sh);

void HSD_JObjReqAnimByFlags(HSD_JObj* jobj, u32 flags, f32 frame) {
    if (jobj == NULL) return;
    if (flags & 1) HSD_AObjReqAnim(DP(HSD_AObj, jobj->aobj), frame);
    if (JOBJ_DOBJ_UNION(jobj)) HSD_DObjReqAnimAllByFlags(DP(HSD_DObj, jobj->u), flags, frame);
    HSD_RObjReqAnimAllByFlags(DP(void, jobj->robj), flags, frame);
}

void HSD_JObjReqAnimAllByFlags(HSD_JObj* jobj, u32 flags, f32 frame) {
    HSD_JObj* child;

    if (jobj == NULL) return;
    HSD_JObjReqAnimByFlags(jobj, flags, frame);
    if (jobj->flags & JOBJ_INSTANCE) return;
    for (child = DP(HSD_JObj, jobj->child); child != NULL; child = DP(HSD_JObj, child->next)) {
        HSD_JObjReqAnimAllByFlags(child, flags, frame);
    }
}

void HSD_JObjReqAnimAll(HSD_JObj* jobj, f32 frame) {
    HSD_JObjReqAnimAllByFlags(jobj, 0x7FF, frame);
}

/* mismo C que el de la sección MWCC (lista de FObj de un AObj: la de tipo 0xC pasa al principio) */
void JObjSortAnim(gu32* aobj) {
    gu32* f;
    gu32* pp;

    if (aobj == NULL || aobj[5].v == 0) {
        return;
    }
    for (pp = &aobj[5]; (f = DP(gu32, pp->v)) != NULL; pp = f) {
        if (((u8*)f)[0x13] == 0xC) {
            pp->v = f[0].v;
            f[0].v = aobj[5].v;
            aobj[5].v = GADDR(f);
            return;
        }
    }
}

void HSD_JObjAddAnim(HSD_JObj* jobj, HSD_AnimJoint* an, HSD_SubAnimJoint* mat, HSD_SubAnimJoint* sh) {
    if (jobj == NULL) return;
    if (an != NULL) {
        if (jobj->aobj != 0) HSD_AObjRemove(DP(void, jobj->aobj));
        DP_SET(jobj->aobj, HSD_AObjLoadDesc(DP(HSD_AObjDesc, an->aobjdesc)));
        JObjSortAnim(DP(gu32, jobj->aobj));
        HSD_RObjAddAnimAll(DP(void, jobj->robj), DP(void, an->robj_anim));
        if (an->flags & 1) {
            HSD_JObjSetFlags(jobj, 8);
        } else {
            HSD_JObjClearFlags(jobj, 8);
        }
    }
    if (JOBJ_DOBJ_UNION(jobj)) {
        HSD_DObjAddAnimAll(DP(HSD_DObj, jobj->u), mat != NULL ? DP(gu32, mat->anim) : NULL,
                           sh != NULL ? DP(gu32, sh->anim) : NULL);
    }
}

void HSD_JObjAddAnimAll(HSD_JObj* jobj, HSD_AnimJoint* an, HSD_SubAnimJoint* mat, HSD_SubAnimJoint* sh) {
    HSD_JObj* child;
    HSD_AnimJoint* ac;
    HSD_SubAnimJoint* mc;
    HSD_SubAnimJoint* sc;

    if (jobj == NULL) return;
    HSD_JObjAddAnim(jobj, an, mat, sh);
    if (jobj->flags & JOBJ_INSTANCE) return;
    child = DP(HSD_JObj, jobj->child);
    ac = an != NULL ? DP(HSD_AnimJoint, an->child) : NULL;
    mc = mat != NULL ? DP(HSD_SubAnimJoint, mat->child) : NULL;
    sc = sh != NULL ? DP(HSD_SubAnimJoint, sh->child) : NULL;
    while (child != NULL) {
        HSD_JObjAddAnimAll(child, ac, mc, sc);
        child = DP(HSD_JObj, child->next);
        ac = ac != NULL ? DP(HSD_AnimJoint, ac->next) : NULL;
        mc = mc != NULL ? DP(HSD_SubAnimJoint, mc->next) : NULL;
        sc = sc != NULL ? DP(HSD_SubAnimJoint, sc->next) : NULL;
    }
}

/* RKO (01/10/26 08:02) — T5.46: C del port de la animación por frame de un JObj y de su árbol (JObjUpdateFunc es el
 * update de la clase, +0x50, al que llaman las pistas de la AObj), de la matriz bajo demanda y del dibujo del árbol.
 * Los inline de jobj.h (MtxIsDirty, CheckDepend, SetMtxDirty, SetTranslate…) se copian aquí: el asm los despliega en
 * línea a unos niveles y llama a la función de jobj.c en otros; se respeta en qué nivel hay llamada, para que el C haga
 * las mismas llamadas que el asm. Los asertos de jobj != NULL que el asm no puede alcanzar no se transcriben. */
extern char lbl_80276D10[7];        /* "jobj.h" */
extern char lbl_80276D18[5];        /* "jobj" */
extern char lbl_80276D20[7];        /* "jobj.c" */
extern char lbl_80276D28[3];        /* "jp" */
/* +0x10 "jobj->aobj", +0x1C "jp->u.spline", +0x2C "!(jobj->flags & JOBJ_USE_QUATERNION)" */
extern char lbl_8021A0EC[0x54];
extern const gf64 lbl_8027C028;     /* 0.0 */
extern const gf32 lbl_8027C030;     /* 0.0f */
extern const gf64 lbl_8027C038;     /* 1.0 */
extern const gf32 lbl_8027C040;     /* 1.0f */
extern const gf64 lbl_8027C048;     /* 0.5 */

/* lista de callbacks de las pistas 20-39 (SETBYTE / SETFLOAT) y los de partículas (40) y otros dos (41, 42) */
typedef struct DISC_STRUCT HSD_JObjAnimCB {
    DISC_PTR(struct HSD_JObjAnimCB) next; /* 0x0 */
    gmem_u32 func;                        /* 0x4 void (HSD_JObj* jobj, u32 type, f32 val) */
} HSD_JObjAnimCB;
extern GPTR(HSD_JObjAnimCB) lbl_8027799C;
extern gu32 lbl_802779A0;           /* void (s32, u32 bank, u32 id, HSD_JObj*) */
extern gu32 lbl_802779A4;           /* void (u32) */
extern gu32 lbl_802779A8;           /* void (HSD_JObj*, u32) */
typedef void (*HSD_JObjAnimCBFn)(HSD_JObj* jobj, u32 type, f32 val);
typedef void (*HSD_JObjPtclCBFn)(s32 zero, u32 bank, u32 id, HSD_JObj* jobj);
typedef void (*HSD_JObjU32CBFn)(u32 val);
typedef void (*HSD_JObjJObjU32CBFn)(HSD_JObj* jobj, u32 val);

#define JOBJ_HIDDEN         0x10u
#define JOBJ_USE_QUATERNION 0x20000u
#define JOBJ_ROBJ_ROTX      0x00200000u /* ROTX también va a la restricción 0x40000000 (+0xC) */
#define JOBJ_MTX_INDEP_SRT  0x02000000u

void __assert(char* file, int line, char* cond);
void HSD_JObjSetMtxDirtySub(HSD_JObj* jobj);
int HSD_JObjMtxIsDirty(HSD_JObj* jobj);
void HSD_JObjCheckDepend(HSD_JObj* jobj);
void HSD_JObjSetFlagsAll(HSD_JObj* jobj, u32 flags);
void HSD_JObjClearFlagsAll(HSD_JObj* jobj, u32 flags);
void HSD_DObjAnimAll(HSD_DObj* dobj);
void HSD_AObjInitEndCallBack(void);
void splArcLengthPoint(void* p, void* spline, f32 t);
u32 HSD_MtxInverseConcat(const f32* inv, const f32* src, f32* dest);
void HSD_MtxGetTranslate(const f32* m, void* v);
void HSD_MtxGetRotation(const f32* m, void* v);
void HSD_MtxGetScale(const f32* m, void* v);
void PSMTXCopy(const f32* src, f32* dst);
u32 PSMTXInverse(const f32* src, f32* inv);
void* HSD_CObjGetCurrent(void);
void HSD_JObjDisp(HSD_JObj* jobj, void* vmtx, u32 flags, u32 rendermode);
void JObjUpdateFunc(void* obj, u32 type, void* val);
void HSD_JObjAnim(HSD_JObj* jobj);
void JObjAnimAll(HSD_JObj* jobj);
void HSD_JObjAnimAll(HSD_JObj* jobj);
void setupInstanceMtx(void* vmtx, HSD_JObj* jobj, f32* mtx);
void HSD_JObjDispAll(HSD_JObj* jobj, void* vmtx, u32 flags, u32 rendermode);
f32* HSD_CObjGetViewingMtxPtrDirect(void* cobj);
void HSD_JObjSetupMatrix(HSD_JObj* jobj);

/* HSD_JObjSetMtxDirty en línea, con la condición de MTX_INDEPEND_SRT de los SetTranslate/SetRotation/SetScale */
static inline void jobj_srt_dirty(HSD_JObj* jobj) {
    if (!(jobj->flags & JOBJ_MTX_INDEP_SRT) && !JOBJ_MTX_DIRTY(jobj)) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline void jobj_set_rotation(HSD_JObj* jobj, int i, f32 v, int line) {
    if (jobj->flags & JOBJ_USE_QUATERNION) __assert(lbl_80276D10, line, lbl_8021A0EC + 0x2C);
    jobj->rotate[i] = v;
    jobj_srt_dirty(jobj);
}

/* HSD_JObjCheckDepend en línea entera (MtxIsDirty también en línea): niveles 0 de HSD_JObjAnim y JObjAnimAll */
static inline void jobj_check_depend_inl(HSD_JObj* jobj) {
    HSD_JObj* parent;
    u32 flags = jobj->flags;

    if (JOBJ_MTX_DIRTY(jobj)) return;
    if (flags & 0x00800000) {
        if (flags & 0x01000000) return;
        parent = DP(HSD_JObj, jobj->parent);
        if (parent != NULL && JOBJ_MTX_DIRTY(parent)) jobj->flags |= 0x40;
    } else {
        parent = DP(HSD_JObj, jobj->parent);
        if ((parent != NULL && (parent->flags & 0x40)) || (flags & 0x00600000) != 0 || jobj->robj != 0) {
            jobj->flags |= 0x40;
        }
    }
}

/* lo mismo con las dos comprobaciones de MtxIsDirty como llamada (nivel 1 de JObjAnimAll) */
static inline void jobj_check_depend_call(HSD_JObj* jobj) {
    HSD_JObj* parent;
    u32 flags;

    if (HSD_JObjMtxIsDirty(jobj)) return;
    flags = jobj->flags;
    if (flags & 0x00800000) {
        if (flags & 0x01000000) return;
        parent = DP(HSD_JObj, jobj->parent);
        if (parent != NULL && HSD_JObjMtxIsDirty(parent)) jobj->flags |= 0x40;
    } else {
        parent = DP(HSD_JObj, jobj->parent);
        if ((parent != NULL && (parent->flags & 0x40)) || (flags & 0x00600000) != 0 || jobj->robj != 0) {
            jobj->flags |= 0x40;
        }
    }
}

/* resto de HSD_JObjAnim: pistas de la AObj con el update de la clase, restricciones y DObj (si el JObj tiene DObj) */
static inline void jobj_anim_body(HSD_JObj* jobj) {
    HSD_AObjInterpretAnim(DP(void, jobj->aobj), (void*)jobj, HSD_OBJ_INFO(jobj)->m50);
    HSD_RObjAnimAll(DP(void, jobj->robj));
    if (JOBJ_DOBJ_UNION(jobj)) HSD_DObjAnimAll(DP(HSD_DObj, jobj->u));
}

/* update de la clase JObj: aplica el valor de una pista (tipos HSD_A_J_*) */
void JObjUpdateFunc(void* obj, u32 type, void* p) {
    HSD_JObj* jobj = (HSD_JObj*)obj;
    gf32* val = (gf32*)p;
    f32 v;

    if (jobj == NULL) return;
    switch (type) {
    case 1: /* ROTX (y la restricción de rotación si la hay) */
        if (jobj->flags & JOBJ_ROBJ_ROTX) {
            u8* robj = (u8*)HSD_RObjGetByType(DP(void, jobj->robj), 0x40000000, 0);

            if (robj != NULL) ((gf32*)(robj + 0xC))->v = val->v;
        }
        jobj_set_rotation(jobj, 0, val->v, 0x2A5);
        break;
    case 2: /* ROTY */
        jobj_set_rotation(jobj, 1, val->v, 0x2B9);
        break;
    case 3: /* ROTZ */
        jobj_set_rotation(jobj, 2, val->v, 0x2CD);
        break;
    case 4: { /* PATH: posición sobre el spline del JObj de la AObj, parámetro recortado a [0, 1] */
        HSD_AObj* aobj;
        HSD_JObj* jp;
        gf32 pos[3];

        if ((f64)val->v < lbl_8027C028.v) val->v = lbl_8027C030.v;
        if (lbl_8027C038.v < (f64)val->v) val->v = lbl_8027C040.v;
        if (jobj->aobj == 0) __assert(lbl_80276D20, 0x24E, lbl_8021A0EC + 0x10);
        aobj = DP(HSD_AObj, jobj->aobj);
        jp = DP(HSD_JObj, aobj->hsd_obj);
        if (jp == NULL) __assert(lbl_80276D20, 0x250, lbl_80276D28);
        if (jp->u == 0) __assert(lbl_80276D20, 0x251, lbl_8021A0EC + 0x1C);
        /* splArcLengthPoint escribe las tres; a 0 para no leer pila sin inicializar si no lo hiciera (stub) */
        pos[0].v = pos[1].v = pos[2].v = 0.0f;
        splArcLengthPoint((void*)pos, DP(void, jp->u), val->v);
        jobj->translate.x = pos[0].v;
        jobj_srt_dirty(jobj);
        jobj->translate.y = pos[1].v;
        jobj_srt_dirty(jobj);
        jobj->translate.z = pos[2].v;
        jobj_srt_dirty(jobj);
        break;
    }
    case 5: /* TRAX */
        jobj->translate.x = val->v;
        jobj_srt_dirty(jobj);
        break;
    case 6:
        jobj->translate.y = val->v;
        jobj_srt_dirty(jobj);
        break;
    case 7:
        jobj->translate.z = val->v;
        jobj_srt_dirty(jobj);
        break;
    case 8: /* SCAX */
        jobj->scale.x = val->v;
        jobj_srt_dirty(jobj);
        break;
    case 9:
        jobj->scale.y = val->v;
        jobj_srt_dirty(jobj);
        break;
    case 10:
        jobj->scale.z = val->v;
        jobj_srt_dirty(jobj);
        break;
    case 11: /* VIS: solo este JObj */
        if ((f64)val->v > lbl_8027C048.v) {
            HSD_JObjClearFlags(jobj, JOBJ_HIDDEN);
        } else {
            HSD_JObjSetFlags(jobj, JOBJ_HIDDEN);
        }
        break;
    case 12: /* BRANCH: el subárbol */
        if ((f64)val->v > lbl_8027C048.v) {
            HSD_JObjClearFlagsAll(jobj, JOBJ_HIDDEN);
        } else {
            HSD_JObjSetFlagsAll(jobj, JOBJ_HIDDEN);
        }
        break;
    case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: { /* SETBYTE0-9 */
        HSD_JObjAnimCB* cb;

        for (cb = GVP(HSD_JObjAnimCB, lbl_8027799C); cb != NULL; cb = DP(HSD_JObjAnimCB, cb->next)) {
            /* el entero de la pista como s32 → double exacto → simple (fsubs con 0x4330000080000000) */
            v = (f32)(s32)((gu32*)p)->v;
            GFNCALL(HSD_JObjAnimCBFn, cb->func)(jobj, type, v);
        }
        break;
    }
    case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39: { /* SETFLOAT0-9 */
        HSD_JObjAnimCB* cb;

        for (cb = GVP(HSD_JObjAnimCB, lbl_8027799C); cb != NULL; cb = DP(HSD_JObjAnimCB, cb->next)) {
            GFNCALL(HSD_JObjAnimCBFn, cb->func)(jobj, type, val->v);
        }
        break;
    }
    case 40: { /* PTCL: banco en los 6 bits bajos, id de generador en los 24 siguientes */
        u32 iv = ((gu32*)p)->v;

        if (lbl_802779A0.v != 0) {
            GFNCALL(HSD_JObjPtclCBFn, lbl_802779A0.v)(0, iv & 0x3F, (iv >> 6) & 0xFFFFFF, jobj);
        }
        break;
    }
    case 41:
        if (lbl_802779A4.v != 0) GFNCALL(HSD_JObjU32CBFn, lbl_802779A4.v)(((gu32*)p)->v);
        break;
    case 42:
        if (lbl_802779A8.v != 0) GFNCALL(HSD_JObjJObjU32CBFn, lbl_802779A8.v)(jobj, ((gu32*)p)->v);
        break;
    case 50: case 51: case 52: case 53: { /* columna (type - 50) de la matriz, 3 valores */
        u32 c = type - 50;

        ((gf32*)JMTX(jobj))[0 + c].v = val[0].v;
        ((gf32*)JMTX(jobj))[4 + c].v = val[1].v;
        ((gf32*)JMTX(jobj))[8 + c].v = val[2].v;
        break;
    }
    case 54: case 55: case 56: case 57: { /* descomponer la matriz local: 54 todo, 55 R, 56 T, 57 S */
        gf32 m[12];
        HSD_JObj* parent = DP(HSD_JObj, jobj->parent);

        if (parent != NULL) {
            HSD_MtxInverseConcat(JMTX(parent), JMTX(jobj), (f32*)m);
        } else {
            PSMTXCopy(JMTX(jobj), (f32*)m);
        }
        if (type == 54 || type == 56) HSD_MtxGetTranslate((f32*)m, (u8*)jobj + 0x38);
        if (type == 54 || type == 55) HSD_MtxGetRotation((f32*)m, (u8*)jobj + 0x1C);
        if (type == 54 || type == 57) HSD_MtxGetScale((f32*)m, (u8*)jobj + 0x2C);
        break;
    }
    default:
        break;
    }
}

void HSD_JObjAnim(HSD_JObj* jobj) {
    if (jobj == NULL) return;
    jobj_check_depend_inl(jobj);
    jobj_anim_body(jobj);
}

/* el árbol (sin entrar en los hijos de una instancia). Niveles del asm: 0 todo en línea; 1 CheckDepend en línea con
 * llamadas a HSD_JObjMtxIsDirty; 2 llamada a HSD_JObjCheckDepend; 3 llamada a HSD_JObjAnim; 4 recursión */
void JObjAnimAll(HSD_JObj* jobj) {
    HSD_JObj* c1;
    HSD_JObj* c2;
    HSD_JObj* c3;
    HSD_JObj* c4;

    if (jobj == NULL) return;
    jobj_check_depend_inl(jobj);
    jobj_anim_body(jobj);
    if (jobj->flags & JOBJ_INSTANCE) return;
    for (c1 = DP(HSD_JObj, jobj->child); c1 != NULL; c1 = DP(HSD_JObj, c1->next)) {
        jobj_check_depend_call(c1);
        jobj_anim_body(c1);
        if (c1->flags & JOBJ_INSTANCE) continue;
        for (c2 = DP(HSD_JObj, c1->child); c2 != NULL; c2 = DP(HSD_JObj, c2->next)) {
            HSD_JObjCheckDepend(c2);
            jobj_anim_body(c2);
            if (c2->flags & JOBJ_INSTANCE) continue;
            for (c3 = DP(HSD_JObj, c2->child); c3 != NULL; c3 = DP(HSD_JObj, c3->next)) {
                HSD_JObjAnim(c3);
                if (c3->flags & JOBJ_INSTANCE) continue;
                for (c4 = DP(HSD_JObj, c3->child); c4 != NULL; c4 = DP(HSD_JObj, c4->next)) {
                    JObjAnimAll(c4);
                }
            }
        }
    }
}

void HSD_JObjAnimAll(HSD_JObj* jobj) {
    if (jobj == NULL) return;
    HSD_AObjInitEndCallBack();
    JObjAnimAll(jobj);
    HSD_AObjInvokeCallBacks();
}

/* matriz de una instancia: mtx = vmtx · jobj · child⁻¹ (child = el JObj instanciado); sin vmtx, la de vista de la cámara
 * actual. Sin hijo, el asm pasa 0x44 a PSMTXInverse (igual aquí: JMTX(NULL)). */
void setupInstanceMtx(void* vmtx, HSD_JObj* jobj, f32* mtx) {
    void* cobj;

    HSD_JObjSetupMatrix(jobj);
    HSD_JObjSetupMatrix(DP(HSD_JObj, jobj->child));
    PSMTXInverse(JMTX(DP(HSD_JObj, jobj->child)), mtx);
    PSMTXConcat(JMTX(jobj), mtx, mtx);
    if (vmtx != NULL) {
        PSMTXConcat((f32*)vmtx, mtx, mtx);
    } else {
        cobj = HSD_CObjGetCurrent();
        if (cobj != NULL) PSMTXConcat(HSD_CObjGetViewingMtxPtrDirect(cobj), mtx, mtx);
    }
}

/* dibujo del árbol: una instancia oculta se salta entera; si no, su hijo con la matriz de instancia. Un JObj normal se
 * dibuja si tiene alguno de los bits de pasada (flags << 18: OPA/XLU/TEXEDGE) y baja a los hijos si tiene alguno de los
 * de raíz (flags << 28: ROOT_*). El asm despliega dos niveles en línea. */
void HSD_JObjDispAll(HSD_JObj* jobj, void* vmtx, u32 flags, u32 rendermode) {
    HSD_JObj* child;

    if (jobj == NULL) return;
    if (jobj->flags & JOBJ_INSTANCE) {
        gf32 mtx[12];

        if (jobj->flags & JOBJ_HIDDEN) return;
        setupInstanceMtx(vmtx, jobj, (f32*)mtx);
        HSD_JObjDispAll(DP(HSD_JObj, jobj->child), (void*)mtx, flags, rendermode);
        return;
    }
    if (jobj->flags & (flags << 18)) HSD_JObjDisp(jobj, vmtx, flags, rendermode);
    if (jobj->flags & (flags << 28)) {
        for (child = DP(HSD_JObj, jobj->child); child != NULL; child = DP(HSD_JObj, child->next)) {
            HSD_JObjDispAll(child, vmtx, flags, rendermode);
        }
    }
}

f32* HSD_CObjGetViewingMtxPtrDirect(void* cobj) {
    return (f32*)((u8*)cobj + 0x54);
}

void HSD_JObjSetupMatrix(HSD_JObj* jobj) {
    if (jobj == NULL || !JOBJ_MTX_DIRTY(jobj)) return;
    HSD_JObjSetupMatrixSub(jobj);
}
#endif
