/* RKO (01/10/26 07:55) — T5.46: game/seq_cmdcmn5.c = 5.º trozo de seq_cmdcmn.c (0x800A188C-0x800A2A8C, G4NJDA; hueco sin TU entre chr_face.c y seq_cmdcmn3.c): comandos de la VM SEQ_CmdRGB, SEQ_CmdFM, SEQ_CmdFV y SEQ_CmdIV. En el DOL, su asm original; en el port, C. C++ en el DOL. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
EXTERN_C_BEGIN /* nombres mangled literales del mapa: enlace C en el compilador C++ */
void HSD_Rand();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXInverse();
void PSMTXMultVec();
void PSMTXTrans();
void PSMTXTranspose();
void PSVECDistance();
void PSVECMag();
void PSVECSquareDistance();
void PSVECSquareMag();
void SEQ_Print__FP6_SEQ_TPc();
void SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi();
void SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi();
void __cvt_fp2unsigned();
extern u8 jumptable_8020DCFC[];
extern u8 jumptable_8020DD28[];
extern u8 jumptable_8020DD98[];
extern u8 lbl_80201D50[];
extern u8 lbl_80201D6C[];
extern u8 lbl_80201D80[];
extern u8 lbl_8020DCF0[];
extern const gf64 lbl_802796A0;
extern const gf32 lbl_802796A8;
extern const gf32 lbl_802796AC;
extern const gf32 lbl_802796B0;
extern const gf32 lbl_802796B4;
extern const gf32 lbl_802796B8;
extern const gf32 lbl_802796BC;
extern const gf64 lbl_802796C0;
void sprintf();
void SEQ_CmdRGB__FP6_SEQ_TP6SREG_TPUi();
void SEQ_CmdFM__FP6_SEQ_TP6SREG_TPUi();
void SEQ_CmdFV__FP6_SEQ_TP6SREG_TPUi();
void SEQ_CmdIV__FP6_SEQ_TP6SREG_TPUi();

asm void SEQ_CmdRGB__FP6_SEQ_TP6SREG_TPUi() {
    nofralloc
    mr r3, r5
    blr
}

asm void SEQ_CmdFM__FP6_SEQ_TP6SREG_TPUi() {
    nofralloc
    stwu r1, -0x190(r1)
    mflr r0
    stw r0, 0x194(r1)
    stfd f31, 0x180(r1)
    psq_st f31, 0x188(r1), 0, 0
    stmw r25, 0x164(r1)
    lwz r0, 0x0(r5)
    mr r31, r5
    mr r29, r3
    mr r30, r4
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xa
    bgt lbl_800A1C3C
    lis r5, jumptable_8020DCFC@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020DCFC@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0xc(r1)
    mr r0, r3
    lis r4, lbl_80201D50@ha
    addi r3, r1, 0x50
    lfs f1, 0x0(r5)
    addi r4, r4, lbl_80201D50@l
    lfs f2, 0x4(r5)
    mr r31, r0
    lfs f3, 0x8(r5)
    lfs f4, 0xc(r5)
    crset 6
    bl sprintf
    mr r3, r29
    addi r4, r1, 0x50
    bl SEQ_Print__FP6_SEQ_TPc
    lwz r5, 0xc(r1)
    lis r3, lbl_80201D50@ha
    addi r4, r3, lbl_80201D50@l
    lfs f1, 0x10(r5)
    addi r3, r1, 0x50
    lfs f2, 0x14(r5)
    lfs f3, 0x18(r5)
    lfs f4, 0x1c(r5)
    crset 6
    bl sprintf
    mr r3, r29
    addi r4, r1, 0x50
    bl SEQ_Print__FP6_SEQ_TPc
    lwz r5, 0xc(r1)
    lis r3, lbl_80201D50@ha
    addi r4, r3, lbl_80201D50@l
    lfs f1, 0x20(r5)
    addi r3, r1, 0x50
    lfs f2, 0x24(r5)
    lfs f3, 0x28(r5)
    lfs f4, 0x2c(r5)
    crset 6
    bl sprintf
    mr r3, r29
    addi r4, r1, 0x50
    bl SEQ_Print__FP6_SEQ_TPc
    b lbl_800A1C3C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x8(r1)
    lwz r4, 0xc(r1)
    mr r31, r0
    bl PSMTXCopy
    b lbl_800A1C3C
    lwz r27, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x8(r1)
    lwz r4, 0x0(r27)
    mr r31, r0
    lwz r5, 0xc(r1)
    bl PSMTXConcat
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A1C3C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x8(r1)
    lwz r4, 0xc(r1)
    mr r31, r0
    bl PSMTXTranspose
    b lbl_800A1C3C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x8(r1)
    lwz r4, 0xc(r1)
    mr r31, r0
    bl PSMTXInverse
    b lbl_800A1C3C
    lwz r28, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r27, 0xc(r1)
    mr r31, r3
    lwz r0, 0x8(r1)
    lwz r29, 0x0(r28)
    cmplw r27, r0
    beq lbl_800A1A80
    mr r3, r0
    mr r4, r27
    bl PSMTXCopy
lbl_800A1A80:
    lfs f1, 0x0(r29)
    mr r3, r27
    lfs f2, 0x4(r29)
    lfs f3, 0x8(r29)
    bl PSMTXTrans
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A1C3C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r0, r3
    lwz r3, 0xc(r1)
    mr r31, r0
    bl PSMTXIdentity
    b lbl_800A1C3C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    li r0, 0x3
    mr r31, r3
    li r7, 0x0
    mtctr r0
lbl_800A1AE0:
    lwz r6, 0xc(r1)
    addi r5, r7, 0x4
    lwz r3, 0x5c(r30)
    addi r4, r7, 0x8
    lfsx f0, r6, r7
    addi r0, r7, 0xc
    subi r3, r3, 0x4
    addi r7, r7, 0x10
    stw r3, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stfs f0, 0x0(r3)
    lwz r6, 0xc(r1)
    lwz r3, 0x5c(r30)
    lfsx f0, r6, r5
    subi r3, r3, 0x4
    stw r3, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stfs f0, 0x0(r3)
    lwz r5, 0xc(r1)
    lwz r3, 0x5c(r30)
    lfsx f0, r5, r4
    subi r3, r3, 0x4
    stw r3, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stfs f0, 0x0(r3)
    lwz r4, 0xc(r1)
    lwz r3, 0x5c(r30)
    lfsx f0, r4, r0
    subi r0, r3, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stfs f0, 0x0(r3)
    bdnz lbl_800A1AE0
    b lbl_800A1C3C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lfd f31, lbl_802796A0(r2)
    mr r31, r3
    li r26, 0x2
    li r27, 0x20
    lis r29, 0x4330
lbl_800A1B88:
    li r25, 0x3
    li r28, 0xc
lbl_800A1B90:
    lwz r3, 0x5c(r30)
    lfs f1, 0x0(r3)
    bl __cvt_fp2unsigned
    lwz r4, 0x5c(r30)
    subic. r25, r25, 0x1
    stw r3, 0x154(r1)
    addi r0, r4, 0x4
    stw r29, 0x150(r1)
    stw r0, 0x5c(r30)
    lfd f0, 0x150(r1)
    lwz r0, 0xc(r1)
    fsubs f0, f0, f31
    add r0, r0, r28
    subi r28, r28, 0x4
    stfsx f0, r27, r0
    bge lbl_800A1B90
    subic. r26, r26, 0x1
    subi r27, r27, 0x10
    bge lbl_800A1B88
    b lbl_800A1C3C
    lwz r25, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    addi r3, r1, 0x10
    mr r31, r0
    bl PSMTXIdentity
    lwz r6, 0x0(r25)
    addi r4, r1, 0x10
    lwz r3, 0x8(r1)
    lfs f0, 0x0(r6)
    lwz r5, 0xc(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x4(r6)
    stfs f0, 0x24(r1)
    lfs f0, 0x8(r6)
    stfs f0, 0x38(r1)
    bl PSMTXConcat
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
lbl_800A1C3C:
    mr r3, r31
    psq_l f31, 0x188(r1), 0, 0
    lfd f31, 0x180(r1)
    lmw r25, 0x164(r1)
    lwz r0, 0x194(r1)
    mtlr r0
    addi r1, r1, 0x190
    blr
}

asm void SEQ_CmdFV__FP6_SEQ_TP6SREG_TPUi() {
    nofralloc
    stwu r1, -0x180(r1)
    mflr r0
    stw r0, 0x184(r1)
    stfd f31, 0x170(r1)
    psq_st f31, 0x178(r1), 0, 0
    stw r31, 0x16c(r1)
    stw r30, 0x168(r1)
    stw r29, 0x164(r1)
    stw r28, 0x160(r1)
    lwz r0, 0x0(r5)
    mr r31, r5
    mr r29, r3
    mr r30, r4
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x1b
    bgt lbl_800A2720
    lis r5, jumptable_8020DD28@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020DD28@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0x2c
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x2c(r1)
    mr r0, r3
    lis r4, lbl_80201D6C@ha
    addi r3, r1, 0x40
    lfs f1, 0x0(r5)
    addi r4, r4, lbl_80201D6C@l
    lfs f2, 0x4(r5)
    mr r31, r0
    lfs f3, 0x8(r5)
    crset 6
    bl sprintf
    mr r3, r29
    addi r4, r1, 0x40
    bl SEQ_Print__FP6_SEQ_TPc
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x28(r1)
    mr r31, r3
    lwz r4, 0x2c(r1)
    lfs f0, 0x0(r5)
    fctiwz f0, f0
    stfd f0, 0x140(r1)
    lwz r0, 0x144(r1)
    stw r0, 0x0(r4)
    lwz r4, 0x28(r1)
    lwz r3, 0x2c(r1)
    lfs f0, 0x10(r4)
    fctiwz f0, f0
    stfd f0, 0x148(r1)
    lwz r0, 0x14c(r1)
    stw r0, 0x10(r3)
    lwz r4, 0x28(r1)
    lwz r3, 0x2c(r1)
    lfs f0, 0x20(r4)
    fctiwz f0, f0
    stfd f0, 0x150(r1)
    lwz r0, 0x154(r1)
    stw r0, 0x20(r3)
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x28(r1)
    mr r31, r3
    lwz r5, 0x2c(r1)
    lfs f0, 0x0(r4)
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r4)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r4)
    stfs f0, 0x8(r5)
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x5c(r30)
    mr r31, r3
    lwz r5, 0x28(r1)
    lwz r3, 0x0(r4)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r3)
    lwz r4, 0x2c(r1)
    fadds f0, f1, f0
    stfs f0, 0x0(r4)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r3)
    fadds f0, f1, f0
    stfs f0, 0x4(r4)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r3)
    fadds f0, f1, f0
    stfs f0, 0x8(r4)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x5c(r30)
    mr r31, r3
    lwz r5, 0x28(r1)
    lwz r3, 0x0(r4)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r3)
    lwz r4, 0x2c(r1)
    fsubs f0, f1, f0
    stfs f0, 0x0(r4)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r3)
    fsubs f0, f1, f0
    stfs f0, 0x4(r4)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x8(r4)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x5c(r30)
    mr r31, r3
    lwz r5, 0x28(r1)
    lwz r3, 0x0(r4)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r3)
    lwz r4, 0x2c(r1)
    fmuls f0, f1, f0
    stfs f0, 0x0(r4)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r3)
    fmuls f0, f1, f0
    stfs f0, 0x4(r4)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r3)
    fmuls f0, f1, f0
    stfs f0, 0x8(r4)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x5c(r30)
    mr r31, r3
    lwz r4, 0x28(r1)
    lfs f0, 0x0(r5)
    lfs f1, 0x0(r4)
    lwz r3, 0x2c(r1)
    fdivs f0, f1, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r5)
    fdivs f0, f1, f0
    stfs f0, 0x4(r3)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r5)
    fdivs f0, f1, f0
    stfs f0, 0x8(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x5c(r30)
    mr r31, r3
    lwz r5, 0x28(r1)
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r5)
    lwz r3, 0x2c(r1)
    fmuls f0, f0, f1
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r5)
    fmuls f0, f0, f1
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r5)
    fmuls f0, f0, f1
    stfs f0, 0x8(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x28(r1)
    mr r31, r3
    lwz r5, 0x2c(r1)
    lfs f0, 0x0(r4)
    lfs f3, 0x0(r5)
    lfs f2, 0x4(r5)
    fsubs f4, f3, f0
    lfs f1, 0x4(r4)
    lfs f0, lbl_802796A8(r2)
    fsubs f3, f2, f1
    lfs f2, 0x8(r5)
    lfs f1, 0x8(r4)
    fcmpo cr0, f4, f0
    stfs f4, 0x30(r1)
    fsubs f1, f2, f1
    stfs f3, 0x34(r1)
    stfs f1, 0x38(r1)
    bge lbl_800A1FF8
    fcmpo cr0, f3, f0
    bge lbl_800A1FF8
    fcmpo cr0, f1, f0
    bge lbl_800A1FF8
    li r0, 0x0
    stw r0, 0x54(r30)
    b lbl_800A2720
lbl_800A1FF8:
    li r0, 0x1
    stw r0, 0x54(r30)
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x28(r1)
    mr r31, r3
    lfs f1, lbl_802796AC(r2)
    lfs f0, 0x0(r4)
    lwz r3, 0x2c(r1)
    fmuls f0, f0, f1
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r4)
    fmuls f0, f0, f1
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r4)
    fmuls f0, f0, f1
    stfs f0, 0x8(r3)
    b lbl_800A2720
    mr r6, r31
    addi r5, r1, 0x2c
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x5c(r30)
    mr r31, r3
    lwz r4, 0x2c(r1)
    lfs f2, 0x0(r5)
    lfs f1, 0x4(r5)
    lfs f0, 0x8(r5)
    stfs f0, 0x0(r4)
    stfs f1, 0x4(r4)
    stfs f2, 0x8(r4)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0xc
    stw r0, 0x5c(r30)
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r30, 0x28(r1)
    mr r31, r3
    lwz r29, 0x2c(r1)
    mr r3, r30
    bl PSVECMag
    lfs f0, lbl_802796B0(r2)
    fcmpu cr0, f0, f1
    beq lbl_800A20EC
    lfs f2, lbl_802796B4(r2)
    lfs f0, 0x0(r30)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r30)
    fmuls f0, f0, f1
    stfs f0, 0x4(r29)
    lfs f0, 0x8(r30)
    fmuls f0, f0, f1
    stfs f0, 0x8(r29)
    b lbl_800A2720
lbl_800A20EC:
    lfs f1, 0x0(r30)
    mr r3, r30
    lfs f0, lbl_802796B8(r2)
    fadds f0, f1, f0
    stfs f0, 0x0(r30)
    bl PSVECMag
    lfs f2, lbl_802796B4(r2)
    lfs f0, 0x0(r30)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r30)
    fmuls f0, f0, f1
    stfs f0, 0x4(r29)
    lfs f0, 0x8(r30)
    fmuls f0, f0, f1
    stfs f0, 0x8(r29)
    b lbl_800A2720
    mr r7, r31
    addi r5, r1, 0x24
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x28(r1)
    mr r31, r0
    bl PSVECSquareMag
    lwz r3, 0x24(r1)
    stfs f1, 0x0(r3)
    mr r3, r29
    mr r4, r30
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x28(r1)
    mr r31, r0
    bl PSVECMag
    lwz r3, 0x20(r1)
    stfs f1, 0x0(r3)
    b lbl_800A2720
    lwz r28, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0x1c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x28(r1)
    lwz r4, 0x0(r28)
    mr r31, r0
    bl PSVECSquareDistance
    lwz r3, 0x1c(r1)
    stfs f1, 0x0(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    lwz r28, 0x5c(r30)
    mr r3, r29
    mr r4, r30
    mr r7, r31
    addi r5, r1, 0x18
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x28(r1)
    lwz r4, 0x0(r28)
    mr r31, r0
    bl PSVECDistance
    lwz r3, 0x18(r1)
    stfs f1, 0x0(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    lwz r28, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x0(r28)
    mr r31, r3
    lwz r5, 0x28(r1)
    lfs f5, 0x4(r4)
    lfs f6, 0x8(r5)
    lfs f4, 0x0(r5)
    lfs f1, 0x8(r4)
    fmuls f0, f6, f5
    lfs f7, 0x4(r5)
    lfs f3, 0x0(r4)
    fmuls f2, f4, f1
    fmsubs f0, f7, f1, f0
    lwz r3, 0x2c(r1)
    fmuls f1, f7, f3
    fmsubs f2, f6, f3, f2
    stfs f0, 0x0(r3)
    fmsubs f0, f4, f5, f1
    stfs f2, 0x4(r3)
    stfs f0, 0x8(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    lwz r28, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x28(r1)
    mr r31, r3
    lwz r4, 0x0(r28)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    lfs f2, 0x0(r5)
    fmuls f0, f1, f0
    lfs f1, 0x0(r4)
    lfs f4, 0x8(r5)
    lfs f3, 0x8(r4)
    fmadds f0, f2, f1, f0
    lwz r3, 0x14(r1)
    fmadds f0, f4, f3, f0
    stfs f0, 0x0(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    lwz r29, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x4(r29)
    mr r31, r3
    lwz r5, 0x28(r1)
    lfs f2, 0x0(r4)
    lfs f0, 0x0(r5)
    lfs f1, 0x0(r29)
    fsubs f0, f0, f2
    lwz r3, 0x2c(r1)
    fmadds f0, f1, f0, f2
    stfs f0, 0x0(r3)
    lfs f2, 0x4(r4)
    lfs f0, 0x4(r5)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x4(r3)
    lfs f2, 0x8(r4)
    lfs f0, 0x8(r5)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x8(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800A2720
    lwz r28, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x10(r1)
    lwz r4, 0x0(r28)
    mr r31, r0
    lwz r5, 0x2c(r1)
    bl PSMTXMultVec
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    lwz r28, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, 0x2c(r1)
    lfs f2, 0x0(r4)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r28)
    fcmpo cr0, f1, f2
    bge lbl_800A23CC
    fmr f1, f2
    b lbl_800A23D8
lbl_800A23CC:
    fcmpo cr0, f1, f0
    ble lbl_800A23D8
    fmr f1, f0
lbl_800A23D8:
    stfs f1, 0x0(r5)
    lfs f1, 0x4(r5)
    fcmpo cr0, f1, f2
    bge lbl_800A23F0
    fmr f1, f2
    b lbl_800A23FC
lbl_800A23F0:
    fcmpo cr0, f1, f0
    ble lbl_800A23FC
    fmr f1, f0
lbl_800A23FC:
    stfs f1, 0x4(r5)
    lfs f1, 0x8(r5)
    fcmpo cr0, f1, f2
    bge lbl_800A2410
    b lbl_800A2424
lbl_800A2410:
    fcmpo cr0, f1, f0
    ble lbl_800A2420
    fmr f2, f0
    b lbl_800A2424
lbl_800A2420:
    fmr f2, f1
lbl_800A2424:
    stfs f2, 0x8(r5)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    lwz r28, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lfs f31, 0x0(r4)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x154(r1)
    lfs f0, 0x0(r28)
    stw r0, 0x150(r1)
    lfd f3, lbl_802796C0(r2)
    fsubs f1, f0, f31
    lfd f2, 0x150(r1)
    lfs f0, lbl_802796BC(r2)
    fsubs f2, f2, f3
    lwz r3, 0x2c(r1)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f31, f0
    stfs f0, 0x0(r3)
    lwz r3, 0x8(r1)
    lfs f31, 0x0(r3)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14c(r1)
    lfs f0, 0x0(r28)
    stw r0, 0x148(r1)
    lfd f3, lbl_802796C0(r2)
    fsubs f1, f0, f31
    lfd f2, 0x148(r1)
    lfs f0, lbl_802796BC(r2)
    fsubs f2, f2, f3
    lwz r3, 0x2c(r1)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f31, f0
    stfs f0, 0x4(r3)
    lwz r3, 0x8(r1)
    lfs f31, 0x0(r3)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x144(r1)
    lfs f0, 0x0(r28)
    stw r0, 0x140(r1)
    lfd f3, lbl_802796C0(r2)
    fsubs f1, f0, f31
    lfd f2, 0x140(r1)
    lfs f0, lbl_802796BC(r2)
    fsubs f2, f2, f3
    lwz r3, 0x2c(r1)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f31, f0
    stfs f0, 0x8(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2720
    mr r6, r31
    addi r5, r1, 0x2c
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x2c(r1)
    mr r31, r3
    lwz r4, 0x5c(r30)
    lfs f0, 0x0(r5)
    subi r0, r4, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stfs f0, 0x0(r3)
    lwz r4, 0x2c(r1)
    lwz r3, 0x5c(r30)
    lfs f0, 0x4(r4)
    subi r0, r3, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stfs f0, 0x0(r3)
    lwz r4, 0x2c(r1)
    lwz r3, 0x5c(r30)
    lfs f0, 0x8(r4)
    subi r0, r3, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stfs f0, 0x0(r3)
    lwz r4, 0x2c(r1)
    lwz r3, 0x5c(r30)
    lfs f0, 0xc(r4)
    subi r0, r3, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stfs f0, 0x0(r3)
    b lbl_800A2720
    mr r6, r31
    addi r5, r1, 0x2c
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x5c(r30)
    mr r31, r3
    lfs f1, 0x0(r4)
    bl __cvt_fp2unsigned
    lis r0, 0x4330
    lwz r4, 0x5c(r30)
    stw r3, 0x154(r1)
    addi r3, r4, 0x4
    lfd f1, lbl_802796A0(r2)
    stw r0, 0x150(r1)
    lfd f0, 0x150(r1)
    stw r3, 0x5c(r30)
    fsubs f0, f0, f1
    lwz r3, 0x2c(r1)
    stfs f0, 0xc(r3)
    lwz r3, 0x5c(r30)
    lfs f1, 0x0(r3)
    bl __cvt_fp2unsigned
    lis r0, 0x4330
    lwz r4, 0x5c(r30)
    stw r3, 0x14c(r1)
    addi r3, r4, 0x4
    lfd f1, lbl_802796A0(r2)
    stw r0, 0x148(r1)
    lfd f0, 0x148(r1)
    stw r3, 0x5c(r30)
    fsubs f0, f0, f1
    lwz r3, 0x2c(r1)
    stfs f0, 0x8(r3)
    lwz r3, 0x5c(r30)
    lfs f1, 0x0(r3)
    bl __cvt_fp2unsigned
    lis r0, 0x4330
    lwz r4, 0x5c(r30)
    stw r3, 0x144(r1)
    addi r3, r4, 0x4
    lfd f1, lbl_802796A0(r2)
    stw r0, 0x140(r1)
    lfd f0, 0x140(r1)
    stw r3, 0x5c(r30)
    fsubs f0, f0, f1
    lwz r3, 0x2c(r1)
    stfs f0, 0x4(r3)
    lwz r3, 0x5c(r30)
    lfs f1, 0x0(r3)
    bl __cvt_fp2unsigned
    lis r0, 0x4330
    lwz r4, 0x5c(r30)
    stw r3, 0x15c(r1)
    addi r3, r4, 0x4
    lfd f1, lbl_802796A0(r2)
    stw r0, 0x158(r1)
    lfd f0, 0x158(r1)
    stw r3, 0x5c(r30)
    fsubs f0, f0, f1
    lwz r3, 0x2c(r1)
    stfs f0, 0x0(r3)
    b lbl_800A2720
    lwz r28, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0x2c
    addi r6, r1, 0x28
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x28(r1)
    lis r4, lbl_8020DCF0@ha
    mr r31, r3
    lfsu f2, lbl_8020DCF0@l(r4)
    lfs f0, 0x0(r5)
    lfs f1, 0x0(r28)
    fsubs f0, f0, f2
    lwz r3, 0x2c(r1)
    fmadds f0, f1, f0, f2
    stfs f0, 0x0(r3)
    lfs f2, 0x4(r4)
    lfs f0, 0x4(r5)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x4(r3)
    lfs f2, 0x8(r4)
    lfs f0, 0x8(r5)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x8(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
lbl_800A2720:
    mr r3, r31
    psq_l f31, 0x178(r1), 0, 0
    lwz r0, 0x184(r1)
    lfd f31, 0x170(r1)
    lwz r31, 0x16c(r1)
    lwz r30, 0x168(r1)
    lwz r29, 0x164(r1)
    lwz r28, 0x160(r1)
    mtlr r0
    addi r1, r1, 0x180
    blr
}

asm void SEQ_CmdIV__FP6_SEQ_TP6SREG_TPUi() {
    nofralloc
    stwu r1, -0x140(r1)
    mflr r0
    stw r0, 0x144(r1)
    stw r31, 0x13c(r1)
    mr r31, r5
    stw r30, 0x138(r1)
    mr r30, r4
    stw r29, 0x134(r1)
    mr r29, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xa
    bgt lbl_800A2A6C
    lis r5, jumptable_8020DD98@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020DD98@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r7, 0xc(r1)
    mr r0, r3
    lis r4, lbl_80201D80@ha
    addi r3, r1, 0x10
    lwz r5, 0x0(r7)
    addi r4, r4, lbl_80201D80@l
    lwz r6, 0x4(r7)
    mr r31, r0
    lwz r7, 0x8(r7)
    crclr 6
    bl sprintf
    mr r3, r29
    addi r4, r1, 0x10
    bl SEQ_Print__FP6_SEQ_TPc
    b lbl_800A2A6C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    lis r0, 0x4330
    mr r31, r3
    stw r0, 0x110(r1)
    lwz r4, 0x0(r4)
    lfd f1, lbl_802796C0(r2)
    xoris r4, r4, 0x8000
    lwz r3, 0xc(r1)
    stw r4, 0x114(r1)
    lfd f0, 0x110(r1)
    stw r0, 0x118(r1)
    fsubs f0, f0, f1
    stw r0, 0x120(r1)
    stfs f0, 0x0(r3)
    lwz r4, 0x8(r1)
    lwz r3, 0xc(r1)
    lwz r0, 0x10(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x11c(r1)
    lfd f0, 0x118(r1)
    fsubs f0, f0, f1
    stfs f0, 0x10(r3)
    lwz r4, 0x8(r1)
    lwz r3, 0xc(r1)
    lwz r0, 0x20(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x124(r1)
    lfd f0, 0x120(r1)
    fsubs f0, f0, f1
    stfs f0, 0x20(r3)
    b lbl_800A2A6C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lwz r4, 0x8(r1)
    lwz r3, 0xc(r1)
    lwz r0, 0x10(r4)
    stw r0, 0x10(r3)
    lwz r4, 0x8(r1)
    lwz r3, 0xc(r1)
    lwz r0, 0x20(r4)
    stw r0, 0x20(r3)
    b lbl_800A2A6C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x5c(r30)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    lwz r4, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r3, 0xc(r1)
    add r0, r4, r0
    stw r0, 0x0(r3)
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    lwz r4, 0x4(r4)
    lwz r0, 0x4(r3)
    lwz r3, 0xc(r1)
    add r0, r4, r0
    stw r0, 0x4(r3)
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    lwz r4, 0x8(r4)
    lwz r0, 0x8(r3)
    lwz r3, 0xc(r1)
    add r0, r4, r0
    stw r0, 0x8(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2A6C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x5c(r30)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r3)
    lwz r3, 0xc(r1)
    subf r0, r4, r0
    stw r0, 0x0(r3)
    lwz r4, 0x0(r5)
    lwz r3, 0x8(r1)
    lwz r4, 0x4(r4)
    lwz r0, 0x4(r3)
    lwz r3, 0xc(r1)
    subf r0, r4, r0
    stw r0, 0x4(r3)
    lwz r4, 0x0(r5)
    lwz r3, 0x8(r1)
    lwz r4, 0x8(r4)
    lwz r0, 0x8(r3)
    lwz r3, 0xc(r1)
    subf r0, r4, r0
    stw r0, 0x8(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A2A6C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x5c(r30)
    lwz r5, 0x0(r5)
    subi r0, r4, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stw r5, 0x0(r3)
    lwz r4, 0xc(r1)
    lwz r3, 0x5c(r30)
    lwz r4, 0x4(r4)
    subi r0, r3, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stw r4, 0x0(r3)
    lwz r4, 0xc(r1)
    lwz r3, 0x5c(r30)
    lwz r4, 0x8(r4)
    subi r0, r3, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0x5c(r30)
    stw r4, 0x0(r3)
    b lbl_800A2A6C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x5c(r30)
    mr r31, r3
    lwz r5, 0x0(r4)
    addi r0, r4, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0xc(r1)
    stw r5, 0x8(r3)
    lwz r3, 0x5c(r30)
    lwz r4, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0xc(r1)
    stw r4, 0x4(r3)
    lwz r3, 0x5c(r30)
    lwz r4, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    lwz r3, 0xc(r1)
    stw r4, 0x0(r3)
lbl_800A2A6C:
    lwz r0, 0x144(r1)
    mr r3, r31
    lwz r31, 0x13c(r1)
    lwz r30, 0x138(r1)
    lwz r29, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x140
    blr
}

EXTERN_C_END
#else
/* RKO (01/10/26 08:06) — T5.46: C del port de los cuatro comandos, con TODOS los subopcodes del asm (los que no existen
 * —el asm devuelve el mismo pc, la consola repetiría el opcode— avisan con SEQ_CASE_UNIMPL). Las matrices son 3×4 floats
 * y los vectores, 3 (4 en FV/0x18-0x19), en RAM de consola big-endian. La pila del hilo es r->r[ST_SP]: algunos
 * subopcodes sacan de ella un PUNTERO a un vector/matriz (stk_ptr) y otros leen el dato directamente en la pila
 * (STKF); el orden de lecturas y escrituras sigue al asm (el tope se lee antes o después de SEQ_RegCMD2 según el
 * caso). Rarezas del original que se conservan: FV/0x01, IV/0x01 y IV/0x02 saltan de 0x10 en 0x10 (índices 0, 4, 8),
 * FV/0x0C y FV/0x0E no tienen break (decodifican también los operandos del caso siguiente), FV/0x15 usa siempre b[0]
 * como mínimo y FV/0x19 y FM/0x08 sacan los floats con __cvt_fp2unsigned. */
#include "game/seq.h"
#include "guest/ppcfp.h"

#define SEQ_ACC 0x15

#define SEQ_CmdRGB SEQ_CmdRGB__FP6_SEQ_TP6SREG_TPUi
#define SEQ_CmdFM SEQ_CmdFM__FP6_SEQ_TP6SREG_TPUi
#define SEQ_CmdFV SEQ_CmdFV__FP6_SEQ_TP6SREG_TPUi
#define SEQ_CmdIV SEQ_CmdIV__FP6_SEQ_TP6SREG_TPUi

EXTERN_C_BEGIN
extern const u8 lbl_80201D50[];     /* "[%4.2f,%4.2f,%4.2f,%4.2f]" */
extern const u8 lbl_80201D6C[];     /* "(%4.2f,%4.2f,%4.2f)" */
extern const u8 lbl_80201D80[];     /* "(%d,%d,%d)" */
extern gf32 lbl_8020DCF0[3];        /* (1, 0, 0): extremo fijo de FV/0x1B (.data) */
extern const gf32 lbl_802796A8;     /* 0.0001f: margen de FV/0x08 */
extern const gf32 lbl_802796AC;     /* -1.0f */
extern const gf32 lbl_802796B0;     /* 0.0f */
extern const gf32 lbl_802796B4;     /* 1.0f */
extern const gf32 lbl_802796B8;     /* 0.00001f: empujón en x al normalizar el vector nulo */
extern const gf32 lbl_802796BC;     /* 65536.0f (divisor del aleatorio) */
/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);
u32 HSD_Rand(void);
void PSMTXIdentity(f32* m);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
u32 PSMTXInverse(const f32* src, f32* inv);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
f32 PSVECMag(const void* v);
f32 PSVECDistance(const void* a, const void* b);
/* sin shim en port/src/os (T5.46): firmas del SDK de dolphin/mtx */
void PSMTXTranspose(const f32* src, f32* xpose);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
f32 PSVECSquareMag(const void* v);
f32 PSVECSquareDistance(const void* a, const void* b);
EXTERN_C_END

#define VF(p, i) (((gf32*)(p))[i].v)                 /* float i del operando */
#define VW(p, i) (((gu32*)(p))[i].v)                 /* palabra i del operando */
#define STKF(sp, i) (((gf32*)DP(seqw, (sp)))[i].v)   /* float i directamente en la pila (sp = dirección de consola) */

/* puntero (dirección de consola) guardado en la pila del hilo en sp */
static seqw* stk_ptr(u32 sp) {
    return DP(seqw, SEQ_W(DP(seqw, sp)));
}

/* RKO (01/10/26 08:06) — T5.46: color RGB. Vacío en el original (mr r3, r5; blr → el mismo pc): como un subopcode
 * inexistente */
seqw* SEQ_CmdRGB(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    (void)seq;
    (void)r;
    SEQ_CASE_UNIMPL(pc);
}

/* RKO (01/10/26 08:06) — T5.46: matrices 3×4 (0x800A1894, jumptable_8020DCFC, 0x00-0x09): imprimir, copiar, a = b·pop,
 * trasponer, invertir, trasladar, identidad, apilar/desapilar los 12 floats y a = b·escala(pop) */
seqw* SEQ_CmdFM(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    seqw* v;
    char buf[0x100];
    gf32 m[12];
    u32 sp;
    u32 u;
    f32 t;
    s32 i;
    s32 j;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* imprimir (una fila por línea) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        for (i = 0; i < 3; i++) {
            msl_sprintf(buf, (const char*)lbl_80201D50, (f64)VF(a, i * 4 + 0), (f64)VF(a, i * 4 + 1),
                        (f64)VF(a, i * 4 + 2), (f64)VF(a, i * 4 + 3));
            SEQ_Print(seq, buf);
        }
        break;
    case 0x01:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        PSMTXCopy((const f32*)b, (f32*)a);
        break;
    case 0x02: /* a = b · (matriz apuntada por el tope) */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        PSMTXConcat((const f32*)b, (const f32*)stk_ptr(sp), (f32*)a);
        r->r[ST_SP] += 4;
        break;
    case 0x03:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        PSMTXTranspose((const f32*)b, (f32*)a);
        break;
    case 0x04:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        PSMTXInverse((const f32*)b, (f32*)a);
        break;
    case 0x05: /* a = b y PSMTXTrans(a, vector apuntado por el tope) (la copia no sirve: PSMTXTrans pisa la matriz) */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = stk_ptr(sp);
        if (a != b) {
            PSMTXCopy((const f32*)b, (f32*)a);
        }
        PSMTXTrans((f32*)a, VF(v, 0), VF(v, 1), VF(v, 2));
        r->r[ST_SP] += 4;
        break;
    case 0x06:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        PSMTXIdentity((f32*)a);
        break;
    case 0x07: /* apilar los 12 floats (el primero queda al fondo) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        for (i = 0; i < 12; i++) {
            t = VF(a, i);
            r->r[ST_SP] -= 4;
            STKF(r->r[ST_SP], 0) = t;
        }
        break;
    case 0x08: /* desapilar los 12 (del último al primero), cada uno por __cvt_fp2unsigned */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        for (i = 2; i >= 0; i--) {
            for (j = 3; j >= 0; j--) {
                u = PPC_FP2U(STKF(r->r[ST_SP], 0));
                r->r[ST_SP] += 4;
                VF(a, i * 4 + j) = (f32)u;
            }
        }
        break;
    case 0x09: /* a = b · escala(vector apuntado por el tope) */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        PSMTXIdentity((f32*)m);
        v = stk_ptr(sp);
        m[0].v = VF(v, 0);
        m[5].v = VF(v, 1);
        m[10].v = VF(v, 2);
        PSMTXConcat((const f32*)b, (const f32*)m, (f32*)a);
        r->r[ST_SP] += 4;
        break;
    default:
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (01/10/26 08:06) — T5.46: vectores de 3 floats (0x800A1C5C, jumptable_8020DD28, 0x00-0x1B salvo 0x16, 0x17 y
 * 0x1A): imprimir, a ↔ enteros, operaciones con el vector del tope, comparación, normalizar, módulo y distancias,
 * producto vectorial y escalar, interpolación, matriz · vector, clamp, aleatorio y apilar/desapilar */
seqw* SEQ_CmdFV(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    seqw* v;
    char buf[0x100];
    u32 sp;
    u32 u;
    f32 t;
    f32 c;
    f32 lo;
    f32 hi;
    f32 x;
    f32 b0, b1, b2, v0, v1, v2;
    s32 i;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* imprimir */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        msl_sprintf(buf, (const char*)lbl_80201D6C, (f64)VF(a, 0), (f64)VF(a, 1), (f64)VF(a, 2));
        SEQ_Print(seq, buf);
        break;
    case 0x01: /* a = (s32) b con fctiwz; el original salta de 0x10 en 0x10 (índices 0, 4, 8) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        VW(a, 0) = (u32)PPC_FCTIWZ(VF(b, 0));
        VW(a, 4) = (u32)PPC_FCTIWZ(VF(b, 4));
        VW(a, 8) = (u32)PPC_FCTIWZ(VF(b, 8));
        break;
    case 0x02:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        VF(a, 0) = VF(b, 0);
        VF(a, 1) = VF(b, 1);
        VF(a, 2) = VF(b, 2);
        break;
    case 0x03: /* a = b + (vector apuntado por el tope) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = stk_ptr(r->r[ST_SP]);
        for (i = 0; i < 3; i++) {
            VF(a, i) = VF(b, i) + VF(v, i);
        }
        r->r[ST_SP] += 4;
        break;
    case 0x04:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = stk_ptr(r->r[ST_SP]);
        for (i = 0; i < 3; i++) {
            VF(a, i) = VF(b, i) - VF(v, i);
        }
        r->r[ST_SP] += 4;
        break;
    case 0x05:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = stk_ptr(r->r[ST_SP]);
        for (i = 0; i < 3; i++) {
            VF(a, i) = VF(b, i) * VF(v, i);
        }
        r->r[ST_SP] += 4;
        break;
    case 0x06: /* a = b / (3 floats en la pila misma, no por puntero); solo se quita una palabra */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        sp = r->r[ST_SP];
        for (i = 0; i < 3; i++) {
            VF(a, i) = VF(b, i) / STKF(sp, i);
        }
        r->r[ST_SP] += 4;
        break;
    case 0x07: /* a = b · (escalar en la pila) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        t = STKF(r->r[ST_SP], 0);
        for (i = 0; i < 3; i++) {
            VF(a, i) = VF(b, i) * t;
        }
        r->r[ST_SP] += 4;
        break;
    case 0x08: { /* r21 = 1 si alguna componente de a − b no es menor que el margen (NaN cuenta como no menor) */
        f32 d0, d1, d2;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        d0 = VF(a, 0) - VF(b, 0);
        d1 = VF(a, 1) - VF(b, 1);
        d2 = VF(a, 2) - VF(b, 2);
        t = lbl_802796A8.v;
        r->r[SEQ_ACC] = (!(d0 < t) || !(d1 < t) || !(d2 < t)) ? 1 : 0;
        break;
    }
    case 0x09: /* a = b · −1 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        for (i = 0; i < 3; i++) {
            VF(a, i) = VF(b, i) * lbl_802796AC.v;
        }
        break;
    case 0x0A: /* desapilar 3 floats (el tope va a z) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        sp = r->r[ST_SP];
        lo = STKF(sp, 0);
        hi = STKF(sp, 1);
        x = STKF(sp, 2);
        VF(a, 0) = x;
        VF(a, 1) = hi;
        VF(a, 2) = lo;
        r->r[ST_SP] += 0xC;
        break;
    case 0x0B: /* a = b normalizado; si |b| == 0, b.x += 0.00001 (en el propio b) y se repite */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        t = PSVECMag(b);
        if (lbl_802796B0.v == t) {
            VF(b, 0) = VF(b, 0) + lbl_802796B8.v;
            t = PSVECMag(b);
        }
        t = lbl_802796B4.v / t;
        for (i = 0; i < 3; i++) {
            VF(a, i) = VF(b, i) * t;
        }
        break;
    case 0x0C: /* a = |b|²; sin break en el original: sigue con 0x0D sobre los operandos siguientes */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        VF(a, 0) = PSVECSquareMag(b);
        __attribute__((fallthrough));
    case 0x0D: /* a = |b| */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        VF(a, 0) = PSVECMag(b);
        break;
    case 0x0E: /* a = distancia² de b al vector apuntado por el tope; sin break: sigue con 0x0F */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = stk_ptr(sp);
        VF(a, 0) = PSVECSquareDistance(b, v);
        r->r[ST_SP] += 4;
        __attribute__((fallthrough));
    case 0x0F: /* a = distancia */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = stk_ptr(sp);
        VF(a, 0) = PSVECDistance(b, v);
        r->r[ST_SP] += 4;
        break;
    case 0x10: /* a = b × v (fmuls + fmsubs como el asm) */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = stk_ptr(sp);
        v1 = VF(v, 1);
        b2 = VF(b, 2);
        b0 = VF(b, 0);
        v2 = VF(v, 2);
        b1 = VF(b, 1);
        v0 = VF(v, 0);
        x = PPC_FMSUBS(b1, v2, b2 * v1);
        lo = PPC_FMSUBS(b2, v0, b0 * v2);
        hi = PPC_FMSUBS(b0, v1, b1 * v0);
        VF(a, 0) = x;
        VF(a, 1) = lo;
        VF(a, 2) = hi;
        r->r[ST_SP] += 4;
        break;
    case 0x11: /* a = b · v (escalar) */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = stk_ptr(sp);
        t = VF(b, 1) * VF(v, 1);
        t = PPC_FMADDS(VF(b, 0), VF(v, 0), t);
        VF(a, 0) = PPC_FMADDS(VF(b, 2), VF(v, 2), t);
        r->r[ST_SP] += 4;
        break;
    case 0x12: /* a = v + t·(b − v): t en el tope y v apuntado por la palabra de debajo; quita 2 */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = stk_ptr(sp + 4);
        t = STKF(sp, 0);
        for (i = 0; i < 3; i++) {
            c = VF(v, i);
            VF(a, i) = PPC_FMADDS(t, VF(b, i) - c, c);
        }
        r->r[ST_SP] += 8;
        break;
    case 0x13: /* a = (matriz b) · (vector apuntado por el tope) */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        PSMTXMultVec((const f32*)b, stk_ptr(sp), a);
        r->r[ST_SP] += 4;
        break;
    case 0x14: /* clamp de cada componente de a entre b[0] y el escalar del tope */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        lo = VF(b, 0);
        hi = STKF(sp, 0);
        for (i = 0; i < 3; i++) {
            x = VF(a, i);
            VF(a, i) = x < lo ? lo : x > hi ? hi : x;
        }
        r->r[ST_SP] += 4;
        break;
    case 0x15: /* a[i] = aleatorio entre b[0] (siempre la x) y el escalar del tope */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        for (i = 0; i < 3; i++) {
            lo = VF(b, 0);
            u = HSD_Rand();
            hi = STKF(sp, 0);
            VF(a, i) = lo + (hi - lo) * (f32)(s32)u / lbl_802796BC.v;
        }
        r->r[ST_SP] += 4;
        break;
    case 0x18: /* apilar 4 floats (a[0] al fondo) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        for (i = 0; i < 4; i++) {
            t = VF(a, i);
            r->r[ST_SP] -= 4;
            STKF(r->r[ST_SP], 0) = t;
        }
        break;
    case 0x19: /* desapilar 4 (a[3] primero), cada uno por __cvt_fp2unsigned */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        for (i = 3; i >= 0; i--) {
            u = PPC_FP2U(STKF(r->r[ST_SP], 0));
            r->r[ST_SP] += 4;
            VF(a, i) = (f32)u;
        }
        break;
    case 0x1B: /* a = (1,0,0) + t·(b − (1,0,0)), t en el tope */
        sp = r->r[ST_SP];
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        t = STKF(sp, 0);
        for (i = 0; i < 3; i++) {
            c = lbl_8020DCF0[i].v;
            VF(a, i) = PPC_FMADDS(t, VF(b, i) - c, c);
        }
        r->r[ST_SP] += 4;
        break;
    default:
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (01/10/26 08:06) — T5.46: vectores de 3 enteros (0x800A274C, jumptable_8020DD98, 0x00-0x06): imprimir, a = (f32)
 * b (índices 0, 4, 8), copiar (ídem), suma y resta con el vector apuntado por el tope y apilar/desapilar */
seqw* SEQ_CmdIV(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    char buf[0x100];
    u32 sp;
    u32 u;
    s32 i;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* imprimir */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        msl_sprintf(buf, (const char*)lbl_80201D80, (s32)VW(a, 0), (s32)VW(a, 1), (s32)VW(a, 2));
        SEQ_Print(seq, buf);
        break;
    case 0x01: /* a = (f32) b; de 0x10 en 0x10 como FV/0x01 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        VF(a, 0) = (f32)(s32)VW(b, 0);
        VF(a, 4) = (f32)(s32)VW(b, 4);
        VF(a, 8) = (f32)(s32)VW(b, 8);
        break;
    case 0x02:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        VW(a, 0) = VW(b, 0);
        VW(a, 4) = VW(b, 4);
        VW(a, 8) = VW(b, 8);
        break;
    case 0x03: /* a = b + (vector apuntado por el tope; el puntero se relee en cada componente) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        sp = r->r[ST_SP];
        for (i = 0; i < 3; i++) {
            VW(a, i) = VW(b, i) + VW(stk_ptr(sp), i);
        }
        r->r[ST_SP] += 4;
        break;
    case 0x04:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        sp = r->r[ST_SP];
        for (i = 0; i < 3; i++) {
            VW(a, i) = VW(b, i) - VW(stk_ptr(sp), i);
        }
        r->r[ST_SP] += 4;
        break;
    case 0x05: /* apilar 3 (a[0] al fondo) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        for (i = 0; i < 3; i++) {
            u = VW(a, i);
            r->r[ST_SP] -= 4;
            SEQ_W(DP(seqw, r->r[ST_SP])) = u;
        }
        break;
    case 0x06: /* desapilar 3 (a[2] primero) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        for (i = 2; i >= 0; i--) {
            u = SEQ_W(DP(seqw, r->r[ST_SP]));
            r->r[ST_SP] += 4;
            VW(a, i) = u;
        }
        break;
    default:
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#endif
