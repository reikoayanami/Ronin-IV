/* RKO (27/09/26 14:16) — RKO (27/09/26 14:16) — T5.32: trozo de model.c sin nombre (0x80065074-0x80065FD0, G4NJDA; lo sigue model0.c): posición y orientación de los modelos del juego. La raíz del modelo es la traslación de su matriz en +0xA0 (+0xAC/+0xBC/+0xCC); movement_calculate rehace la matriz del hueco 0 y la de su JObj; mover (con o sin ejes girados, flag 0x400), leer posición/ángulo, girar hacia el rival, recalcular el árbol. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_JObjAnimAll();
void HSD_JObjCheckDependAll();
void HSD_JObjDispAll();
void HSD_JObjSetMtxDirtySub();
void HSD_JObjSetupMatrixSub();
void HSD_JObjWalkTree();
void HSD_SetupChannelAll();
void HSD_SetupPEMode();
void HSD_SetupTevStageAll();
void HSD_StateInitTev();
void HSD_StateSetNumTexGens();
void MATH_atan2();
void PSMTXConcat();
void PSMTXCopy();
void __assert();
void fn_8006682C();
extern u8 lbl_8020A2B8[];
extern u8 lbl_80228EA0[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802770B8[8];
extern u8 lbl_802770CC[4];
extern u8 lbl_802770D4[4];
extern const gf32 lbl_80278EF0;
extern const gf32 lbl_80278EF4;
extern const u8 lbl_80278EF8[7];
extern const u8 lbl_80278F00[5];
void fn_80065074();
void fn_800651A4();
void fn_800651C4();
void fn_800651D8();
void fn_8006528C();
void fn_800652F8();
void movement_set_chr();
void fn_800654B4();
void fn_80065500();
void fn_800655C4();
void correct_forward_movement_towards_opponent();
void fn_8006593C();
void movement_calculate();
void fn_80065C18();
void fn_80065CA4();
void fn_80065DB4();
void fn_80065E20();
void fn_80065ED8();

asm void fn_80065074() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r9, lbl_8020A2B8@ha
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r25, r3
    mr r26, r4
    mr r27, r5
    mr r28, r6
    mr r29, r7
    mr r30, r8
    addi r31, r9, lbl_8020A2B8@l
    bl HSD_StateInitTev
    addi r3, r31, 0x60
    bl HSD_SetupTevStageAll
    bl HSD_StateSetNumTexGens
    rlwinm r0, r30, 0, 24, 27
    cmpwi r0, 0x20
    beq lbl_80065108
    bge lbl_800650DC
    cmpwi r0, 0x10
    beq lbl_800650F8
    bge lbl_80065118
    cmpwi r0, 0x0
    beq lbl_800650E8
    b lbl_80065118
lbl_800650DC:
    cmpwi r0, 0x30
    beq lbl_80065118
    b lbl_80065118
lbl_800650E8:
    addi r4, r31, 0xd4
    li r3, 0x0
    bl HSD_SetupPEMode
    b lbl_80065124
lbl_800650F8:
    addi r4, r31, 0xe0
    li r3, 0x0
    bl HSD_SetupPEMode
    b lbl_80065124
lbl_80065108:
    addi r4, r31, 0xec
    li r3, 0x0
    bl HSD_SetupPEMode
    b lbl_80065124
lbl_80065118:
    addi r4, r31, 0xf8
    li r3, 0x0
    bl HSD_SetupPEMode
lbl_80065124:
    rlwinm r0, r30, 0, 20, 23
    cmpwi r0, 0x100
    beq lbl_8006515C
    bge lbl_8006515C
    cmpwi r0, 0x0
    beq lbl_80065140
    b lbl_8006515C
lbl_80065140:
    addi r3, r31, 0x0
    stb r26, 0x10(r3)
    stb r27, 0x11(r3)
    stb r28, 0x12(r3)
    stb r29, 0x13(r3)
    bl HSD_SetupChannelAll
    b lbl_8006517C
lbl_8006515C:
    addi r3, r31, 0x30
    li r0, 0x1
    stw r0, 0x20(r3)
    stb r26, 0x10(r3)
    stb r27, 0x11(r3)
    stb r28, 0x12(r3)
    stb r29, 0x13(r3)
    bl HSD_SetupChannelAll
lbl_8006517C:
    lwz r3, 0x28(r25)
    li r4, 0x0
    li r5, 0x5
    lis r6, 0x400
    bl HSD_JObjDispAll
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800651A4() {
    nofralloc
    lbz r0, lbl_802770B8(r13)
    la r4, lbl_802770B8(r13)
    stb r0, 0x0(r3)
    lbz r0, 0x1(r4)
    stb r0, 0x1(r3)
    lbz r0, 0x2(r4)
    stb r0, 0x2(r3)
    blr
}

asm void fn_800651C4() {
    nofralloc
    la r6, lbl_802770B8(r13)
    stb r3, lbl_802770B8(r13)
    stb r4, 0x1(r6)
    stb r5, 0x2(r6)
    blr
}

asm void fn_800651D8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r3, 0x3c(r3)
    cmplwi r3, 0x0
    beq lbl_80065278
    lwz r6, 0xa8(r3)
    cmplwi r6, 0x0
    beq lbl_80065278
    lfs f1, 0x50(r6)
    lis r3, fn_8006528C@ha
    lfs f0, 0x7c(r31)
    lis r5, lbl_80228EA0@ha
    addi r4, r3, fn_8006528C@l
    li r0, -0x1
    fsubs f0, f1, f0
    addi r3, r5, lbl_80228EA0@l
    li r5, 0x0
    stfs f0, 0xc(r3)
    lfs f1, 0x60(r6)
    lfs f0, 0x8c(r31)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r3)
    lfs f1, 0x70(r6)
    lfs f0, 0x9c(r31)
    fsubs f0, f1, f0
    stw r0, lbl_802770D4(r13)
    stfs f0, 0x2c(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0xa8(r3)
    stw r0, lbl_802770CC(r13)
    lwz r3, 0x34(r31)
    bl HSD_JObjWalkTree
    lwz r3, 0x3c(r31)
    addi r4, r31, 0x70
    lwz r3, 0xa8(r3)
    addi r3, r3, 0x44
    bl PSMTXCopy
lbl_80065278:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8006528C() {
    nofralloc
    lwz r0, lbl_802770D4(r13)
    cmpwi r0, 0x0
    bge lbl_800652B0
    lwz r0, lbl_802770CC(r13)
    cmplw r0, r3
    bnelr
    li r0, 0x1
    stw r0, lbl_802770D4(r13)
    blr
lbl_800652B0:
    lis r4, lbl_80228EA0@ha
    lfs f1, 0x50(r3)
    addi r4, r4, lbl_80228EA0@l
    lfs f0, 0xc(r4)
    fadds f0, f1, f0
    stfs f0, 0x50(r3)
    lfs f1, 0x60(r3)
    lfs f0, 0x1c(r4)
    fadds f0, f1, f0
    stfs f0, 0x60(r3)
    lfs f1, 0x70(r3)
    lfs f0, 0x2c(r4)
    fadds f0, f1, f0
    stfs f0, 0x70(r3)
    lwz r3, lbl_802770D4(r13)
    addi r0, r3, 0x1
    stw r0, lbl_802770D4(r13)
    blr
}

asm void fn_800652F8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r4
    mr r29, r5
    addi r3, r28, 0x40
    addi r4, r27, 0x40
    bl PSMTXCopy
    addi r3, r28, 0xa0
    addi r4, r27, 0xa0
    bl PSMTXCopy
    addi r3, r28, 0xd0
    addi r4, r27, 0xd0
    bl PSMTXCopy
    li r30, 0x0
    li r31, 0x0
    b lbl_80065434
lbl_80065344:
    lwz r4, 0x3c(r28)
    addi r0, r31, 0xa8
    lwz r3, 0x3c(r27)
    lwzx r5, r4, r0
    lwzx r4, r3, r0
    addi r3, r5, 0x44
    addi r4, r4, 0x44
    bl PSMTXCopy
    lwz r3, 0x3c(r28)
    addi r5, r31, 0x4
    mr r4, r5
    lwz r0, 0x3c(r27)
    add r5, r3, r5
    addi r7, r31, 0x14
    lfs f0, 0x0(r5)
    add r4, r0, r4
    addi r9, r31, 0x34
    addi r11, r31, 0x24
    stfs f0, 0x0(r4)
    mr r6, r7
    mr r8, r9
    mr r10, r11
    lfs f0, 0x4(r5)
    addi r31, r31, 0xb4
    addi r30, r30, 0x1
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lwz r3, 0x3c(r28)
    lwz r0, 0x3c(r27)
    add r7, r3, r7
    lfs f0, 0x0(r7)
    add r6, r0, r6
    stfs f0, 0x0(r6)
    lfs f0, 0x4(r7)
    stfs f0, 0x4(r6)
    lfs f0, 0x8(r7)
    stfs f0, 0x8(r6)
    lwz r3, 0x3c(r28)
    lwz r0, 0x3c(r27)
    add r9, r3, r9
    lfs f0, 0x0(r9)
    add r8, r0, r8
    stfs f0, 0x0(r8)
    lfs f0, 0x4(r9)
    stfs f0, 0x4(r8)
    lfs f0, 0x8(r9)
    stfs f0, 0x8(r8)
    lwz r3, 0x3c(r28)
    lwz r0, 0x3c(r27)
    add r11, r3, r11
    lfs f0, 0x0(r11)
    add r10, r0, r10
    stfs f0, 0x0(r10)
    lfs f0, 0x4(r11)
    stfs f0, 0x4(r10)
    lfs f0, 0x8(r11)
    stfs f0, 0x8(r10)
    lfs f0, 0xc(r11)
    stfs f0, 0xc(r10)
lbl_80065434:
    cmpw r30, r29
    blt lbl_80065344
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void movement_set_chr() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r5, 0x3c(r3)
    lwz r0, 0x0(r5)
    lwz r31, 0xa8(r5)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_80065484
    li r4, 0x0
    bl movement_calculate
lbl_80065484:
    lfs f0, 0x50(r31)
    stfs f0, 0x0(r30)
    lfs f0, 0x60(r31)
    stfs f0, 0x4(r30)
    lfs f0, 0x70(r31)
    stfs f0, 0x8(r30)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800654B4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r4, 0x3c(r3)
    lwz r0, 0x0(r4)
    lwz r31, 0xa8(r4)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_800654E0
    li r4, 0x0
    bl movement_calculate
lbl_800654E0:
    lfs f1, 0x6c(r31)
    lfs f2, 0x4c(r31)
    bl MATH_atan2
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80065500() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_80065568
    lfs f1, 0xac(r3)
    li r0, -0x1d1
    lfs f0, 0x0(r4)
    fadds f0, f1, f0
    stfs f0, 0xac(r3)
    lfs f1, 0xbc(r3)
    lfs f0, 0x4(r4)
    fadds f0, f1, f0
    stfs f0, 0xbc(r3)
    lfs f0, 0x8(r4)
    li r4, 0x0
    lfs f1, 0xcc(r3)
    fadds f0, f1, f0
    stfs f0, 0xcc(r3)
    lwz r6, 0x3c(r3)
    lwz r5, 0x0(r6)
    and r0, r5, r0
    stw r0, 0x0(r6)
    bl movement_calculate
    b lbl_800655B4
lbl_80065568:
    lfs f1, 0xcc(r3)
    li r0, -0x1d1
    lfs f0, 0x0(r4)
    fadds f0, f1, f0
    stfs f0, 0xcc(r3)
    lfs f1, 0xac(r3)
    lfs f0, 0x4(r4)
    fadds f0, f1, f0
    stfs f0, 0xac(r3)
    lfs f0, 0x8(r4)
    li r4, 0x0
    lfs f1, 0xbc(r3)
    fadds f0, f1, f0
    stfs f0, 0xbc(r3)
    lwz r6, 0x3c(r3)
    lwz r5, 0x0(r6)
    and r0, r5, r0
    stw r0, 0x0(r6)
    bl movement_calculate
lbl_800655B4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800655C4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_80065660
    addi r4, r1, 0x8
    bl movement_set_chr
    lfs f1, 0x0(r31)
    li r0, -0x1d1
    lfs f0, 0x8(r1)
    mr r3, r30
    lfs f2, 0xac(r30)
    li r4, 0x0
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xac(r30)
    lfs f1, 0x4(r31)
    lfs f0, 0xc(r1)
    lfs f2, 0xbc(r30)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xbc(r30)
    lfs f1, 0x8(r31)
    lfs f0, 0x10(r1)
    lfs f2, 0xcc(r30)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xcc(r30)
    lwz r6, 0x3c(r30)
    lwz r5, 0x0(r6)
    and r0, r5, r0
    stw r0, 0x0(r6)
    bl movement_calculate
    b lbl_800656D0
lbl_80065660:
    addi r4, r1, 0x8
    bl movement_set_chr
    lfs f1, 0x0(r31)
    li r0, -0x1d1
    lfs f0, 0x8(r1)
    mr r3, r30
    lfs f2, 0xcc(r30)
    li r4, 0x0
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xcc(r30)
    lfs f1, 0x4(r31)
    lfs f0, 0xc(r1)
    lfs f2, 0xac(r30)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xac(r30)
    lfs f1, 0x8(r31)
    lfs f0, 0x10(r1)
    lfs f2, 0xbc(r30)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xbc(r30)
    lwz r6, 0x3c(r30)
    lwz r5, 0x0(r6)
    and r0, r5, r0
    stw r0, 0x0(r6)
    bl movement_calculate
lbl_800656D0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void correct_forward_movement_towards_opponent() {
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
    stw r31, 0x7c(r1)
    stw r30, 0x78(r1)
    stw r29, 0x74(r1)
    mr r29, r4
    lwz r4, 0x3c(r3)
    mr r30, r3
    lwz r0, 0x0(r4)
    lwz r31, 0xa8(r4)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8006573C
    li r4, 0x0
    bl movement_calculate
lbl_8006573C:
    lwz r0, 0x0(r30)
    lfs f29, 0x50(r31)
    rlwinm. r0, r0, 0, 21, 21
    lfs f31, 0x60(r31)
    lfs f30, 0x70(r31)
    beq lbl_80065830
    neg r4, r29
    addi r3, r30, 0xa0
    addi r0, r4, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, lbl_80278EF0(r2)
    rlwinm r0, r4, 2, 16, 29
    lfs f1, lbl_80278EF4(r2)
    lfsx f3, r6, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    mr r5, r3
    fneg f0, f3
    lfsx f4, r6, r0
    addi r4, r1, 0x38
    stfs f4, 0x38(r1)
    stfs f2, 0x3c(r1)
    stfs f3, 0x40(r1)
    stfs f2, 0x44(r1)
    stfs f2, 0x48(r1)
    stfs f1, 0x4c(r1)
    stfs f2, 0x50(r1)
    stfs f2, 0x54(r1)
    stfs f0, 0x58(r1)
    stfs f2, 0x5c(r1)
    stfs f4, 0x60(r1)
    stfs f2, 0x64(r1)
    bl PSMTXConcat
    mr r3, r30
    li r4, 0x1
    bl movement_calculate
    lfs f0, 0x50(r31)
    li r0, -0x1d1
    lfs f1, 0xac(r30)
    mr r3, r30
    fsubs f0, f29, f0
    li r4, 0x0
    fadds f0, f1, f0
    stfs f0, 0xac(r30)
    lfs f0, 0x60(r31)
    lfs f1, 0xbc(r30)
    fsubs f0, f31, f0
    fadds f0, f1, f0
    stfs f0, 0xbc(r30)
    lfs f0, 0x70(r31)
    lfs f1, 0xcc(r30)
    fsubs f0, f30, f0
    fadds f0, f1, f0
    stfs f0, 0xcc(r30)
    lwz r6, 0x3c(r30)
    lwz r5, 0x0(r6)
    and r0, r5, r0
    stw r0, 0x0(r6)
    bl movement_calculate
    b lbl_80065908
lbl_80065830:
    neg r4, r29
    addi r3, r30, 0xa0
    addi r0, r4, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, lbl_80278EF4(r2)
    rlwinm r0, r4, 2, 16, 29
    lfs f1, lbl_80278EF0(r2)
    lfsx f3, r6, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    mr r5, r3
    fneg f0, f3
    lfsx f4, r6, r0
    addi r4, r1, 0x8
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f1, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f4, 0x1c(r1)
    stfs f0, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f1, 0x28(r1)
    stfs f3, 0x2c(r1)
    stfs f4, 0x30(r1)
    stfs f1, 0x34(r1)
    bl PSMTXConcat
    mr r3, r30
    li r4, 0x1
    bl movement_calculate
    lfs f0, 0x50(r31)
    li r0, -0x1d1
    lfs f1, 0xcc(r30)
    mr r3, r30
    fsubs f0, f29, f0
    li r4, 0x0
    fadds f0, f1, f0
    stfs f0, 0xcc(r30)
    lfs f0, 0x60(r31)
    lfs f1, 0xac(r30)
    fsubs f0, f31, f0
    fadds f0, f1, f0
    stfs f0, 0xac(r30)
    lfs f0, 0x70(r31)
    lfs f1, 0xbc(r30)
    fsubs f0, f30, f0
    fadds f0, f1, f0
    stfs f0, 0xbc(r30)
    lwz r6, 0x3c(r30)
    lwz r5, 0x0(r6)
    and r0, r5, r0
    stw r0, 0x0(r6)
    bl movement_calculate
lbl_80065908:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r0, 0xb4(r1)
    lwz r29, 0x74(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8006593C() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stfd f29, 0x20(r1)
    psq_st f29, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r4, 0x3c(r3)
    mr r30, r3
    lwz r0, 0x0(r4)
    lwz r31, 0xa8(r4)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_80065990
    li r4, 0x0
    bl movement_calculate
lbl_80065990:
    lwz r0, 0x0(r30)
    lfs f29, 0x50(r31)
    rlwinm. r0, r0, 0, 21, 21
    lfs f31, 0x60(r31)
    lfs f30, 0x70(r31)
    beq lbl_80065A68
    neg r3, r29
    lwz r5, lbl_8027703C(r13)
    addi r0, r3, 0x2
    lfs f2, lbl_80278EF0(r2)
    srawi r4, r0, 2
    lfs f1, lbl_80278EF4(r2)
    addi r0, r4, 0x1000
    mr r3, r30
    rlwinm r4, r4, 2, 16, 29
    lfsx f3, r5, r4
    rlwinm r0, r0, 2, 16, 29
    lfsx f4, r5, r0
    li r4, 0x1
    fneg f0, f3
    stfs f4, 0xa0(r30)
    stfs f2, 0xa4(r30)
    stfs f3, 0xa8(r30)
    stfs f2, 0xb0(r30)
    stfs f1, 0xb4(r30)
    stfs f2, 0xb8(r30)
    stfs f0, 0xc0(r30)
    stfs f2, 0xc4(r30)
    stfs f4, 0xc8(r30)
    bl movement_calculate
    lfs f0, 0x50(r31)
    li r0, -0x1d1
    lfs f1, 0xac(r30)
    mr r3, r30
    fsubs f0, f29, f0
    li r4, 0x0
    fadds f0, f1, f0
    stfs f0, 0xac(r30)
    lfs f0, 0x60(r31)
    lfs f1, 0xbc(r30)
    fsubs f0, f31, f0
    fadds f0, f1, f0
    stfs f0, 0xbc(r30)
    lfs f0, 0x70(r31)
    lfs f1, 0xcc(r30)
    fsubs f0, f30, f0
    fadds f0, f1, f0
    stfs f0, 0xcc(r30)
    lwz r6, 0x3c(r30)
    lwz r5, 0x0(r6)
    and r0, r5, r0
    stw r0, 0x0(r6)
    bl movement_calculate
    b lbl_80065B24
lbl_80065A68:
    neg r3, r29
    lwz r5, lbl_8027703C(r13)
    addi r0, r3, 0x2
    lfs f2, lbl_80278EF4(r2)
    srawi r4, r0, 2
    lfs f1, lbl_80278EF0(r2)
    addi r0, r4, 0x1000
    mr r3, r30
    rlwinm r4, r4, 2, 16, 29
    lfsx f3, r5, r4
    rlwinm r0, r0, 2, 16, 29
    lfsx f4, r5, r0
    li r4, 0x1
    fneg f0, f3
    stfs f2, 0xa0(r30)
    stfs f1, 0xa4(r30)
    stfs f1, 0xa8(r30)
    stfs f1, 0xb0(r30)
    stfs f4, 0xb4(r30)
    stfs f0, 0xb8(r30)
    stfs f1, 0xc0(r30)
    stfs f3, 0xc4(r30)
    stfs f4, 0xc8(r30)
    bl movement_calculate
    lfs f0, 0x50(r31)
    li r0, -0x1d1
    lfs f1, 0xcc(r30)
    mr r3, r30
    fsubs f0, f29, f0
    li r4, 0x0
    fadds f0, f1, f0
    stfs f0, 0xcc(r30)
    lfs f0, 0x60(r31)
    lfs f1, 0xac(r30)
    fsubs f0, f31, f0
    fadds f0, f1, f0
    stfs f0, 0xac(r30)
    lfs f0, 0x70(r31)
    lfs f1, 0xbc(r30)
    fsubs f0, f30, f0
    fadds f0, f1, f0
    stfs f0, 0xbc(r30)
    lwz r6, 0x3c(r30)
    lwz r5, 0x0(r6)
    and r0, r5, r0
    stw r0, 0x0(r6)
    bl movement_calculate
lbl_80065B24:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    psq_l f29, 0x28(r1), 0, 0
    lfd f29, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r0, 0x54(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void movement_calculate() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r31, 0x3c(r3)
    lwz r30, 0xa8(r31)
    bne lbl_80065B98
    lwz r5, 0xa4(r31)
    mr r3, r30
    mr r4, r31
    addi r5, r5, 0xd0
    bl fn_8006682C
lbl_80065B98:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80065BB8
    lwz r4, 0xa4(r31)
    addi r5, r30, 0x44
    addi r3, r4, 0xa0
    addi r4, r4, 0xd0
    bl PSMTXConcat
lbl_80065BB8:
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_80065BD8
    addi r4, r30, 0x44
    addi r3, r3, 0x44
    mr r5, r4
    bl PSMTXConcat
    b lbl_80065BF0
lbl_80065BD8:
    lwz r3, 0x100(r29)
    cmplwi r3, 0x0
    beq lbl_80065BF0
    addi r4, r30, 0x44
    mr r5, r4
    bl PSMTXConcat
lbl_80065BF0:
    lwz r0, 0x0(r31)
    ori r0, r0, 0x1d0
    stw r0, 0x0(r31)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80065C18() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80065C44
    lwz r3, 0x34(r31)
    bl HSD_JObjAnimAll
    b lbl_80065C4C
lbl_80065C44:
    lwz r3, 0x34(r31)
    bl HSD_JObjCheckDependAll
lbl_80065C4C:
    mr r3, r31
    li r4, 0x1
    bl fn_80065E20
    lis r4, fn_80065DB4@ha
    lwz r3, 0x34(r31)
    addi r4, r4, fn_80065DB4@l
    li r5, 0x0
    bl HSD_JObjWalkTree
    lwz r3, 0x3c(r31)
    cmplwi r3, 0x0
    beq lbl_80065C90
    lwz r3, 0xa8(r3)
    cmplwi r3, 0x0
    beq lbl_80065C90
    addi r3, r3, 0x44
    addi r4, r31, 0x70
    bl PSMTXCopy
lbl_80065C90:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80065CA4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    li r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    bl fn_80065ED8
    lwz r3, 0x0(r28)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80065CF0
    lis r4, fn_80065DB4@ha
    lwz r3, 0x34(r28)
    addi r4, r4, fn_80065DB4@l
    li r5, 0x0
    bl HSD_JObjWalkTree
    b lbl_80065D70
lbl_80065CF0:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80065D70
    li r30, 0x0
    li r31, 0x0
    b lbl_80065D64
lbl_80065D04:
    lwz r3, 0x3c(r28)
    addi r0, r31, 0xa8
    lwzx r29, r3, r0
    cmplwi r29, 0x0
    beq lbl_80065D5C
    beq lbl_80065D5C
    bne lbl_80065D30
    la r3, lbl_80278EF8(r2)
    li r4, 0x25d
    la r5, lbl_80278F00(r2)
    bl __assert
lbl_80065D30:
    lwz r4, 0x14(r29)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_80065D4C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_80065D4C
    li r3, 0x1
lbl_80065D4C:
    cmpwi r3, 0x0
    beq lbl_80065D5C
    mr r3, r29
    bl HSD_JObjSetupMatrixSub
lbl_80065D5C:
    addi r31, r31, 0xb4
    addi r30, r30, 0x1
lbl_80065D64:
    lwz r0, 0x38(r28)
    cmpw r30, r0
    blt lbl_80065D04
lbl_80065D70:
    lwz r3, 0x3c(r28)
    cmplwi r3, 0x0
    beq lbl_80065D94
    lwz r3, 0xa8(r3)
    cmplwi r3, 0x0
    beq lbl_80065D94
    addi r3, r3, 0x44
    addi r4, r28, 0x70
    bl PSMTXCopy
lbl_80065D94:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80065DB4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_80065E0C
    bne lbl_80065DE0
    la r3, lbl_80278EF8(r2)
    li r4, 0x25d
    la r5, lbl_80278F00(r2)
    bl __assert
lbl_80065DE0:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_80065DFC
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_80065DFC
    li r3, 0x1
lbl_80065DFC:
    cmpwi r3, 0x0
    beq lbl_80065E0C
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_80065E0C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80065E20() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    b lbl_80065EAC
lbl_80065E4C:
    lwz r3, 0x3c(r28)
    addi r0, r31, 0xa8
    lwzx r29, r3, r0
    cmplwi r29, 0x0
    beq lbl_80065EA4
    beq lbl_80065EA4
    bne lbl_80065E78
    la r3, lbl_80278EF8(r2)
    li r4, 0x25d
    la r5, lbl_80278F00(r2)
    bl __assert
lbl_80065E78:
    lwz r4, 0x14(r29)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_80065E94
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_80065E94
    li r3, 0x1
lbl_80065E94:
    cmpwi r3, 0x0
    bne lbl_80065EA4
    mr r3, r29
    bl HSD_JObjSetMtxDirtySub
lbl_80065EA4:
    addi r31, r31, 0xb4
    addi r30, r30, 0x1
lbl_80065EAC:
    lwz r0, 0x38(r28)
    cmpw r30, r0
    blt lbl_80065E4C
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80065ED8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    b lbl_80065F84
lbl_80065F04:
    lwz r0, 0x3c(r28)
    add r4, r0, r31
    lwz r29, 0xa8(r4)
    cmplwi r29, 0x0
    beq lbl_80065F7C
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_80065F7C
    rlwinm. r0, r3, 0, 23, 25
    beq lbl_80065F7C
    rlwinm r0, r3, 0, 26, 22
    cmplwi r29, 0x0
    stw r0, 0x0(r4)
    beq lbl_80065F7C
    bne lbl_80065F50
    la r3, lbl_80278EF8(r2)
    li r4, 0x25d
    la r5, lbl_80278F00(r2)
    bl __assert
lbl_80065F50:
    lwz r4, 0x14(r29)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_80065F6C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_80065F6C
    li r3, 0x1
lbl_80065F6C:
    cmpwi r3, 0x0
    bne lbl_80065F7C
    mr r3, r29
    bl HSD_JObjSetMtxDirtySub
lbl_80065F7C:
    addi r31, r31, 0xb4
    addi r30, r30, 0x1
lbl_80065F84:
    lwz r0, 0x38(r28)
    cmpw r30, r0
    blt lbl_80065F04
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80065FA8
    lwz r3, 0x34(r28)
    bl HSD_JObjAnimAll
    b lbl_80065FB0
lbl_80065FA8:
    lwz r3, 0x34(r28)
    bl HSD_JObjCheckDependAll
lbl_80065FB0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
#include "guest/ppcfp.h"
/* GCC ve la rama NULL de DP() en las cadenas modelo → huecos → JObj (-Warray-bounds); falso positivo */
#pragma GCC diagnostic ignored "-Warray-bounds"

#define CU32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define CS32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define CF32(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define SLOTS(m) DP(u8, CU32(m, 0x3C))           /* huecos de 0xB4 B */
#define SLOT0J(m) DP(u8, CU32(SLOTS(m), 0xA8))    /* JObj raíz (hueco 0) */

extern GPTR(f32) lbl_8027703C;
#define SIN16(i) (((gf32*)GVP(f32, lbl_8027703C))[(i) & 0x3FFF].v)
extern gf32 lbl_80278EF0;           /* 0.0 */
extern gf32 lbl_80278EF4;           /* 1.0 */
extern u8 lbl_80228EA0[];           /* desplazamiento para fn_8006528C (traslación de una matriz) */
extern gu32 lbl_802770CC;           /* JObj raíz buscado */
extern gs32 lbl_802770D4;
void HSD_JObjWalkTree(void* jobj, void* cb, void* arg);
void HSD_JObjSetupMatrixSub(void* jobj);
void HSD_JObjSetMtxDirtySub(void* jobj);
void HSD_JObjAnimAll(void* jobj);
void HSD_JObjCheckDependAll(void* jobj);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXCopy(const f32* src, f32* dst);
void fn_8006682C(void* jobj, void* slot, f32* mtx);
s32 MATH_atan2(f32 y, f32 x);
void movement_calculate(u8* m, s32 keep);

/* sumar el desplazamiento a los JObj que siguen al raíz en el recorrido (y contarlos).
 * RKO (14/10/26 19:14) — T5.64 (diagnostico): corregido desde el asm. Mientras el contador es negativo, el asm no toca
 * el nodo: si es el raíz pone el contador a 1 y vuelve (blr) sin sumarle nada. El C anterior sumaba también al raíz y a
 * los nodos previos del recorrido (el JObj padre del raíz, +0x34 del modelo); como el raíz se recalcula cada frame
 * desde ese padre (movement_calculate), el desplazamiento se realimentaba y la traslación de los huecos crecía ×17
 * por frame hasta ~1e19 (la cámara del modo 2 los sigue con fn_8001DE8C). Sumas con fadds (NaN de frA = el JObj) */
void fn_8006528C(u8* j) {
    if (lbl_802770D4.v < 0) {
        if (lbl_802770CC.v == GADDR(j)) {
            lbl_802770D4.v = 1;
        }
        return;
    }
    CF32(j, 0x50) = PPC_FADDS(CF32(j, 0x50), CF32(lbl_80228EA0, 0xC));
    CF32(j, 0x60) = PPC_FADDS(CF32(j, 0x60), CF32(lbl_80228EA0, 0x1C));
    CF32(j, 0x70) = PPC_FADDS(CF32(j, 0x70), CF32(lbl_80228EA0, 0x2C));
    lbl_802770D4.v++;
}

/* llevar todo el árbol a la posición del raíz respecto a la matriz guardada en +0x70 (los nodos que siguen al raíz en el
 * recorrido se desplazan lo que se movió el raíz; el raíz y los anteriores no se tocan, ver fn_8006528C).
 * RKO (14/10/26 19:14) — T5.64 (diagnostico): restas con fsubs (PPC_FSUBS) */
void fn_800651D8(u8* m) {
    u8* j;

    if (CU32(m, 0x3C) == 0) return;
    j = SLOT0J(m);
    if (j == NULL) return;
    CF32(lbl_80228EA0, 0xC) = PPC_FSUBS(CF32(j, 0x50), CF32(m, 0x7C));
    CF32(lbl_80228EA0, 0x1C) = PPC_FSUBS(CF32(j, 0x60), CF32(m, 0x8C));
    lbl_802770D4.v = -1;
    CF32(lbl_80228EA0, 0x2C) = PPC_FSUBS(CF32(j, 0x70), CF32(m, 0x9C));
    lbl_802770CC.v = CU32(SLOTS(m), 0xA8);
    HSD_JObjWalkTree(DP(void, CU32(m, 0x34)), GFNP(fn_8006528C), NULL);
    PSMTXCopy((f32*)(SLOT0J(m) + 0x44), (f32*)(m + 0x70));
}

/* posición de mundo del modelo (traslación del JObj raíz) */
void movement_set_chr(u8* m, gf32* v) {
    u8* s = SLOTS(m);
    u8* j = DP(u8, CU32(s, 0xA8));

    if (!(CU32(s, 0x0) & 0x10)) movement_calculate(m, 0);
    v[0].v = CF32(j, 0x50);
    v[1].v = CF32(j, 0x60);
    v[2].v = CF32(j, 0x70);
}

/* orientación del modelo (0x10000 por vuelta) */
s32 fn_800654B4(u8* m) {
    u8* s = SLOTS(m);
    u8* j = DP(u8, CU32(s, 0xA8));

    if (!(CU32(s, 0x0) & 0x10)) movement_calculate(m, 0);
    return MATH_atan2(CF32(j, 0x6C), CF32(j, 0x4C));
}

static void root_dirty_recalc(u8* m) {
    CU32(SLOTS(m), 0x0) &= ~0x1D0;
    movement_calculate(m, 0);
}

/* RKO (15/10/26 15:58) — T5.65: fn_80065500, fn_800655C4 y correct_forward_movement_towards_opponent, de + y - de C
 * plano a PPC_FADDS/PPC_FSUBS con los operandos del asm (fsubs con frA = la posición nueva, fadds con frA = el campo de la
 * raíz): con dos NaN, GCC podía conmutar los operandos y elegir el otro NaN. Además, como el asm, los flags de m+0x0 se
 * leen una sola vez (en fn_800655C4, antes de movement_set_chr; en la corrección, tras el primer movement_calculate)
 * y la corrección usa un solo flag para la matriz y para las sumas. */

/* mover la raíz (con el flag 0x400 los ejes van girados: x→+0xAC, y→+0xBC, z→+0xCC) */
void fn_80065500(u8* m, gf32* v) {
    if (CU32(m, 0x0) & 0x400) {
        CF32(m, 0xAC) = PPC_FADDS(CF32(m, 0xAC), v[0].v);
        CF32(m, 0xBC) = PPC_FADDS(CF32(m, 0xBC), v[1].v);
        CF32(m, 0xCC) = PPC_FADDS(CF32(m, 0xCC), v[2].v);
    } else {
        CF32(m, 0xCC) = PPC_FADDS(CF32(m, 0xCC), v[0].v);
        CF32(m, 0xAC) = PPC_FADDS(CF32(m, 0xAC), v[1].v);
        CF32(m, 0xBC) = PPC_FADDS(CF32(m, 0xBC), v[2].v);
    }
    root_dirty_recalc(m);
}

/* poner la raíz en la posición v */
void fn_800655C4(u8* m, gf32* v) {
    gf32 p[3];
    u32 f = CU32(m, 0x0);

    movement_set_chr(m, p);
    if (f & 0x400) {
        CF32(m, 0xAC) = PPC_FADDS(CF32(m, 0xAC), PPC_FSUBS(v[0].v, p[0].v));
        CF32(m, 0xBC) = PPC_FADDS(CF32(m, 0xBC), PPC_FSUBS(v[1].v, p[1].v));
        CF32(m, 0xCC) = PPC_FADDS(CF32(m, 0xCC), PPC_FSUBS(v[2].v, p[2].v));
    } else {
        CF32(m, 0xCC) = PPC_FADDS(CF32(m, 0xCC), PPC_FSUBS(v[0].v, p[0].v));
        CF32(m, 0xAC) = PPC_FADDS(CF32(m, 0xAC), PPC_FSUBS(v[1].v, p[1].v));
        CF32(m, 0xBC) = PPC_FADDS(CF32(m, 0xBC), PPC_FSUBS(v[2].v, p[2].v));
    }
    root_dirty_recalc(m);
}

/* girar la raíz ang (0x10000 por vuelta) sin moverla de sitio */
void correct_forward_movement_towards_opponent(u8* m, s32 ang) {
    u8* s = SLOTS(m);
    u8* j = DP(u8, CU32(s, 0xA8));
    f32 x, y, z, sn, cs;
    gf32 r[12];
    s32 i;
    u32 f;

    if (!(CU32(s, 0x0) & 0x10)) movement_calculate(m, 0);
    f = CU32(m, 0x0);
    x = CF32(j, 0x50);
    y = CF32(j, 0x60);
    z = CF32(j, 0x70);
    i = (-ang + 2) >> 2;
    sn = SIN16(i);
    cs = SIN16(i + 0x1000);
    for (s32 k = 0; k < 12; k++) r[k].v = lbl_80278EF0.v;
    if (f & 0x400) { /* giro en Y */
        r[0].v = cs;
        r[2].v = sn;
        r[5].v = lbl_80278EF4.v;
        r[8].v = -sn;
        r[10].v = cs;
    } else { /* giro en X */
        r[0].v = lbl_80278EF4.v;
        r[5].v = cs;
        r[6].v = -sn;
        r[9].v = sn;
        r[10].v = cs;
    }
    PSMTXConcat((f32*)(m + 0xA0), (f32*)r, (f32*)(m + 0xA0));
    movement_calculate(m, 1);
    if (f & 0x400) {
        CF32(m, 0xAC) = PPC_FADDS(CF32(m, 0xAC), PPC_FSUBS(x, CF32(j, 0x50)));
        CF32(m, 0xBC) = PPC_FADDS(CF32(m, 0xBC), PPC_FSUBS(y, CF32(j, 0x60)));
        CF32(m, 0xCC) = PPC_FADDS(CF32(m, 0xCC), PPC_FSUBS(z, CF32(j, 0x70)));
    } else {
        CF32(m, 0xCC) = PPC_FADDS(CF32(m, 0xCC), PPC_FSUBS(x, CF32(j, 0x50)));
        CF32(m, 0xAC) = PPC_FADDS(CF32(m, 0xAC), PPC_FSUBS(y, CF32(j, 0x60)));
        CF32(m, 0xBC) = PPC_FADDS(CF32(m, 0xBC), PPC_FSUBS(z, CF32(j, 0x70)));
    }
    root_dirty_recalc(m);
}

/* matriz del hueco 0 (salvo keep) y de su JObj: raíz del modelo (+0xA0) · +0xD0, por el padre o por +0x100 */
/* RKO (02/10/26 18:22) — T5.48: corregido con ppcdiff (fn_8006593C): la concatenación con el padre (o con +0x100) se
 * hace siempre; en el asm (lbl_80065BB8) no depende del bit 8 del hueco, que solo decide la de +0xA0 · +0xD0. */
void movement_calculate(u8* m, s32 keep) {
    u8* s = SLOTS(m);
    u8* j = DP(u8, CU32(s, 0xA8));

    if (keep == 0) {
        fn_8006682C(j, s, (f32*)(DP(u8, CU32(s, 0xA4)) + 0xD0));
    }
    if (CU32(s, 0x0) & 8) {
        u8* mo = DP(u8, CU32(s, 0xA4));

        PSMTXConcat((f32*)(mo + 0xA0), (f32*)(mo + 0xD0), (f32*)(j + 0x44));
    }
    if (CU32(j, 0xC) != 0) {
        PSMTXConcat((f32*)(DP(u8, CU32(j, 0xC)) + 0x44), (f32*)(j + 0x44), (f32*)(j + 0x44));
    } else if (CU32(m, 0x100) != 0) {
        PSMTXConcat((f32*)DP(u8, CU32(m, 0x100)), (f32*)(j + 0x44), (f32*)(j + 0x44));
    }
    CU32(s, 0x0) |= 0x1D0;
}

static s32 jobj_needs_setup(u8* j) {
    u32 f = CU32(j, 0x14);

    return !(f & 0x800000) && (f & 0x40);
}

void fn_80065DB4(u8* j) {
    if (j != NULL && jobj_needs_setup(j)) HSD_JObjSetupMatrixSub(j);
}

/* marcar sucias las matrices de los huecos tocados, animar y resolver dependencias */
void fn_80065ED8(u8* m) {
    s32 i;

    for (i = 0; i < CS32(m, 0x38); i++) {
        u8* s = SLOTS(m) + i * 0xB4;
        u8* j = DP(u8, CU32(s, 0xA8));

        if (j != NULL && !(CU32(s, 0x0) & 2) && (CU32(s, 0x0) & 0x1C0)) {
            CU32(s, 0x0) &= ~0x1C0;
            if (!jobj_needs_setup(j)) HSD_JObjSetMtxDirtySub(j);
        }
    }
    if (CU32(m, 0x0) & 0x40) HSD_JObjAnimAll(DP(void, CU32(m, 0x34)));
    HSD_JObjCheckDependAll(DP(void, CU32(m, 0x34)));
}

/* recalcular las matrices del modelo al final del frame */
void fn_80065CA4(u8* m) {
    fn_80065ED8(m);
    if (CU32(m, 0x0) & 0x20) {
        HSD_JObjWalkTree(DP(void, CU32(m, 0x34)), GFNP(fn_80065DB4), NULL);
    } else if (CU32(m, 0x0) & 0x10) {
        s32 i;

        for (i = 0; i < CS32(m, 0x38); i++) {
            u8* j = DP(u8, CU32(SLOTS(m) + i * 0xB4, 0xA8));

            if (j != NULL && jobj_needs_setup(j)) HSD_JObjSetupMatrixSub(j);
        }
    }
    if (CU32(m, 0x3C) != 0 && CU32(SLOTS(m), 0xA8) != 0) {
        PSMTXCopy((f32*)(SLOT0J(m) + 0x44), (f32*)(m + 0x70));
    }
}

/* RKO (02/10/26 18:16) — T5.48: color (r, g, b) del contorno (lbl_802770B8, lo usa scene_draw.c) */
extern u8 lbl_802770B8[8];
void fn_800651C4(u8 a, u8 b, u8 c) {
    lbl_802770B8[0] = a;
    lbl_802770B8[1] = b;
    lbl_802770B8[2] = c;
}

/* RKO (08/10/26 13:50) — T5.54: C del port de fn_800651A4, desde el asm: copiar el color del contorno (los 3 B de
 * lbl_802770B8, de uno en uno: lbz/stb) en rgb */
void fn_800651A4(u8* rgb) {
    rgb[0] = lbl_802770B8[0];
    rgb[1] = lbl_802770B8[1];
    rgb[2] = lbl_802770B8[2];
}

/* RKO (02/10/26 18:16) — T5.48: copia la pose de prev en model: matrices +0x40/+0xA0/+0xD0 y, en los n primeros huecos (0xB4 B),
 * la matriz del JObj (+0x44) y los vectores +0x4, +0x14, +0x34 (3 floats) y +0x24 (4 floats). Copias de palabras
 * (lfs/stfs no tocan los bits); cada grupo relee las tablas de huecos, como el asm. Direcciones en u32. */
void fn_800652F8(void* model, void* prev, s32 x) {
    u32 d = GADDR(model);
    u32 s = GADDR(prev);
    u32 off = 0;
    s32 i, k;
    static const u8 grp[4] = {0x4, 0x14, 0x34, 0x24};

    PSMTXCopy(DP(f32, s + 0x40), DP(f32, d + 0x40));
    PSMTXCopy(DP(f32, s + 0xA0), DP(f32, d + 0xA0));
    PSMTXCopy(DP(f32, s + 0xD0), DP(f32, d + 0xD0));
    for (i = 0; i < x; i++, off += 0xB4) {
        u32 js = CU32(DP(u8, CU32(DP(u8, s), 0x3C) + off), 0xA8);
        u32 jd = CU32(DP(u8, CU32(DP(u8, d), 0x3C) + off), 0xA8);

        PSMTXCopy(DP(f32, js + 0x44), DP(f32, jd + 0x44));
        for (k = 0; k < 4; k++) {
            u8* vs = DP(u8, CU32(DP(u8, s), 0x3C) + off + grp[k]);
            u8* vd = DP(u8, CU32(DP(u8, d), 0x3C) + off + grp[k]);

            CU32(vd, 0x0) = CU32(vs, 0x0);
            CU32(vd, 0x4) = CU32(vs, 0x4);
            CU32(vd, 0x8) = CU32(vs, 0x8);
            if (k == 3) CU32(vd, 0xC) = CU32(vs, 0xC);
        }
    }
}

/* RKO (02/10/26 18:16) — T5.48: orienta la raíz del modelo al ángulo absoluto ang (0x10000 por vuelta; giro en Y con el flag
 * 0x400, en X sin él) y la deja en la misma posición (la del JObj del hueco 0 antes del giro). */
void fn_8006593C(void* m, s32 ang) {
    u8* p = (u8*)m;
    u8* j = DP(u8, CU32(SLOTS(p), 0xA8));
    f32 x, y, z, sn, cs;
    s32 i;

    if (!(CU32(SLOTS(p), 0x0) & 0x10)) movement_calculate(p, 0);
    x = CF32(j, 0x50);
    y = CF32(j, 0x60);
    z = CF32(j, 0x70);
    i = (s32)((0u - (u32)ang) + 2) >> 2;
    sn = SIN16(i);
    cs = SIN16(i + 0x1000);
    if (CU32(p, 0x0) & 0x400) { /* giro en Y */
        CF32(p, 0xA0) = cs;
        CF32(p, 0xA4) = lbl_80278EF0.v;
        CF32(p, 0xA8) = sn;
        CF32(p, 0xB0) = lbl_80278EF0.v;
        CF32(p, 0xB4) = lbl_80278EF4.v;
        CF32(p, 0xB8) = lbl_80278EF0.v;
        CF32(p, 0xC0) = -sn;
        CF32(p, 0xC4) = lbl_80278EF0.v;
        CF32(p, 0xC8) = cs;
        movement_calculate(p, 1);
        CF32(p, 0xAC) = CF32(p, 0xAC) + (x - CF32(j, 0x50));
        CF32(p, 0xBC) = CF32(p, 0xBC) + (y - CF32(j, 0x60));
        CF32(p, 0xCC) = CF32(p, 0xCC) + (z - CF32(j, 0x70));
    } else { /* giro en X */
        CF32(p, 0xA0) = lbl_80278EF4.v;
        CF32(p, 0xA4) = lbl_80278EF0.v;
        CF32(p, 0xA8) = lbl_80278EF0.v;
        CF32(p, 0xB0) = lbl_80278EF0.v;
        CF32(p, 0xB4) = cs;
        CF32(p, 0xB8) = -sn;
        CF32(p, 0xC0) = lbl_80278EF0.v;
        CF32(p, 0xC4) = sn;
        CF32(p, 0xC8) = cs;
        movement_calculate(p, 1);
        CF32(p, 0xCC) = CF32(p, 0xCC) + (x - CF32(j, 0x50));
        CF32(p, 0xAC) = CF32(p, 0xAC) + (y - CF32(j, 0x60));
        CF32(p, 0xBC) = CF32(p, 0xBC) + (z - CF32(j, 0x70));
    }
    root_dirty_recalc(p);
}

/* RKO (03/10/26 15:00) — T5.51: fn_80065074, escrita desde el asm: dibujar el árbol de JObj del GObj (+0x28) de un
 * color plano (r, g, b, a), como fn_80064F44 de scene_draw.c pero con el GObj: TEV de lbl_8020A2B8+0x60, modo PE según
 * flags & 0xF0 (0x00 → +0xD4, 0x10 → +0xE0, 0x20 → +0xEC, el resto → +0xF8) y canal según flags & 0xF00 (0: +0x00; si
 * no, +0x30 con su palabra +0x20 a 1), con el color en los bytes +0x10-0x13 del canal. El JObj se lee al final. */
extern u8 lbl_8020A2B8[];           /* descriptores de dibujo plano: canales +0x00/+0x30, TEV +0x60, PE +0xD4-+0xF8 */
void HSD_StateInitTev(void);
void HSD_SetupTevStageAll(void* tev);
void HSD_StateSetNumTexGens(void);
void HSD_SetupPEMode(u32 mode, void* pe);
void HSD_SetupChannelAll(void* ch);
void HSD_JObjDispAll(void* jobj, void* vmtx, u32 flags, u32 rendermode);

void fn_80065074(void* gobj, u32 r, u32 g, u32 b, u32 a, u32 flags) {
    u8* d = lbl_8020A2B8;
    u8* ch;

    HSD_StateInitTev();
    HSD_SetupTevStageAll(d + 0x60);
    HSD_StateSetNumTexGens();
    switch (flags & 0xF0) {
    case 0x00:
        HSD_SetupPEMode(0, d + 0xD4);
        break;
    case 0x10:
        HSD_SetupPEMode(0, d + 0xE0);
        break;
    case 0x20:
        HSD_SetupPEMode(0, d + 0xEC);
        break;
    default:
        HSD_SetupPEMode(0, d + 0xF8);
        break;
    }
    if ((flags & 0xF00) == 0) {
        ch = d;
    } else {
        ch = d + 0x30;
        CU32(ch, 0x20) = 1;
    }
    ch[0x10] = (u8)r;
    ch[0x11] = (u8)g;
    ch[0x12] = (u8)b;
    ch[0x13] = (u8)a;
    HSD_SetupChannelAll(ch);
    HSD_JObjDispAll(DP(void, CU32(gobj, 0x28)), NULL, 5, 0x04000000);
}

/* RKO (10/10/26 16:19) — T5.60: fn_80065E20 y fn_80065C18 desde el asm. fn_80065E20 marca sucias las matrices de los
 * JObj de todos los huecos que no piden setup (como fn_80065ED8, pero sin mirar los flags del hueco; el asm relee +0x3C
 * y +0x38 en cada vuelta; el aserto de NULL es inalcanzable y r4 no se lee). fn_80065C18 recalcula el modelo de un
 * proyectil (fn_80107314 de code_80103550.c): anima (flag 0x40) o resuelve dependencias, marca, hace el setup de todo
 * el árbol y copia la matriz del JObj del hueco 0 a +0x70. */
void fn_80065E20(u8* m, s32 unused) {
    s32 i;
    u32 off = 0;

    (void)unused;
    for (i = 0; i < CS32(m, 0x38); i++, off += 0xB4) {
        u8* j = DP(u8, CU32(DP(u8, CU32(m, 0x3C) + off), 0xA8));

        if (j != NULL && !jobj_needs_setup(j)) HSD_JObjSetMtxDirtySub(j);
    }
}

void fn_80065C18(void* mv) {
    u8* m = (u8*)mv;

    if (CU32(m, 0x0) & 0x40) {
        HSD_JObjAnimAll(DP(void, CU32(m, 0x34)));
    } else {
        HSD_JObjCheckDependAll(DP(void, CU32(m, 0x34)));
    }
    fn_80065E20(m, 1);
    HSD_JObjWalkTree(DP(void, CU32(m, 0x34)), GFNP(fn_80065DB4), NULL);
    if (CU32(m, 0x3C) != 0 && CU32(SLOTS(m), 0xA8) != 0) {
        PSMTXCopy((f32*)(SLOT0J(m) + 0x44), (f32*)(m + 0x70));
    }
}
#endif
