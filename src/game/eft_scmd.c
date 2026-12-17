/* RKO (10/10/26 16:12) — T5.60: game/eft_scmd.c (0x800F484C-0x800F7A88, G4NJDA; TU del mapa sin fuente hasta ahora, dtk enlazaba su asm extraído; sin parches de SCON4 en el rango según inventory.csv; decomp propio desde el asm de GNT4): comandos de la VM de efectos (EFT_CmdSEQ0/SEQ1/TSK/I/IS/IC/F/P/V/M, manejadores 0x00-0x09 de lbl_80212C40) y sus operandos (EFT_REG_CMD1/CMD2/GP); 13 funciones. C++ en el DOL (nombres mangled). En el DOL, su asm original; en el port, C */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void EFT_MdlSetSeqTsk();
void EFT_SeqTskSet();
void EFT_SeqTskSetMem();
void GLIB_DPrintf();
void GXSetZMode();
void HSD_Rand();
void MATH_atan2();
void MATH_sph2cart();
void MATH_vec_euler_rotation();
void MATH_vec_reflect();
void MATH_yaw_pitch_roll();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXMultVecSR();
void PSMTXRotTrig();
void PSMTXTranspose();
void PSVECMag();
void TskExecFunc();
void TskSendMsg();
void fn_8000E608();
void fn_8001D71C();
void fn_80064C0C();
void fn_8010FB5C();
void fn_8010FDEC();
void fn_80110214();
void fn_80110274();
void fn_801D8520();
extern u8 jumptable_80212FF0[];
extern u8 jumptable_80213028[];
extern u8 jumptable_8021308C[];
extern u8 jumptable_802130D4[];
extern u8 jumptable_80213100[];
extern u8 jumptable_80213150[];
extern u8 jumptable_802131A8[];
extern u8 jumptable_802131DC[];
extern u8 jumptable_80213250[];
extern u8 lbl_802029C0[];
extern u8 lbl_80212C40[];
extern u8 lbl_80222E70[];
extern u8 lbl_80222EB0[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231A8[];
extern u8 lbl_802231E8[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_8027703C[4];
extern const gf32 lbl_8027A040;
extern const gf32 lbl_8027A044;
extern const gf32 lbl_8027A048;
extern const gf32 lbl_8027A04C;
extern const gf64 lbl_8027A058;
extern const gf64 lbl_8027A060;
extern const gf32 lbl_8027A068;
extern const gf32 lbl_8027A06C;
extern const gf64 lbl_8027A070;
extern const gf32 lbl_8027A088;
extern const gf32 lbl_8027A0A0;
extern const gf32 lbl_8027A0A8;
extern const gf32 lbl_8027A0AC;
extern const gf32 lbl_8027A0B0;
extern const gf32 lbl_8027A0B4;
extern const u8 lbl_8027A0B8[6];
void memcpy();
void EFT_CmdM__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi();
void EFT_CmdV__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi();
void EFT_CmdP__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi();
void EFT_CmdF__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi();
void EFT_CmdIC__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi();
void EFT_CmdIS__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi();
void EFT_CmdI__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi();
void EFT_CmdTSK__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi();
void EFT_CmdSEQ1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi();
void EFT_CmdSEQ0__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi();
void EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi();
void EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi();
void EFT_REG_GP__FiPPUi();

asm void EFT_CmdM__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r5
    stw r30, 0x28(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xd
    bgt lbl_800F4CE4
    lis r3, jumptable_80212FF0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80212FF0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r30
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r31, r3
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x18(r1)
    mr r31, r3
    lwz r5, 0x14(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl PSMTXCopy
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x14(r1)
    addi r31, r3, 0x4
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    slwi r0, r0, 2
    lfs f0, 0x0(r5)
    add r3, r4, r0
    stfsx f0, r4, r0
    lfs f0, 0x4(r5)
    stfs f0, 0x10(r3)
    lfs f0, 0x8(r5)
    stfs f0, 0x20(r3)
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    addi r31, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r3, 0x18(r1)
    lwz r4, 0x0(r4)
    slwi r0, r0, 2
    lwz r5, 0x0(r3)
    lfsx f0, r4, r0
    add r4, r4, r0
    add r3, r5, r0
    stfsx f0, r5, r0
    lfs f0, 0x10(r4)
    stfs f0, 0x10(r3)
    lfs f0, 0x20(r4)
    stfs f0, 0x20(r3)
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    lwz r0, 0x4(r3)
    lwz r4, 0x0(r4)
    slwi r0, r0, 2
    lwz r5, 0x18(r1)
    lfsx f0, r4, r0
    add r4, r4, r0
    stfs f0, 0x0(r5)
    lfs f0, 0x10(r4)
    stfs f0, 0x4(r5)
    lfs f0, 0x20(r4)
    stfs f0, 0x8(r5)
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_800F49D0
    lfs f0, lbl_8027A044(r2)
    lwz r4, 0x18(r1)
    stfs f0, 0xc(r4)
lbl_800F49D0:
    addi r31, r3, 0x8
    b lbl_800F4CE4
    mr r3, r30
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x18(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl PSMTXIdentity
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    mr r3, r30
    mr r31, r0
    addi r4, r1, 0x10
    mr r5, r31
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r31, r3
    lwz r6, 0x14(r1)
    lwz r5, 0x18(r1)
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl PSMTXConcat
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r3, 0x0(r5)
    lwz r5, 0x18(r1)
    bl PSMTXMultVec
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    lwz r5, 0x18(r1)
    bl PSMTXMultVecSR
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x18(r1)
    mr r31, r3
    lwz r5, 0x14(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl PSMTXTranspose
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x18(r1)
    mr r31, r3
    lwz r4, 0x14(r1)
    lwz r3, 0x0(r5)
    bl fn_8010FDEC
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r6, 0x14(r1)
    addi r31, r3, 0x8
    lwz r4, 0x4(r3)
    lwz r5, 0x18(r1)
    lwz r0, 0x0(r3)
    slwi r4, r4, 2
    lwz r3, 0x0(r6)
    lwz r5, 0x0(r5)
    slwi r0, r0, 2
    lfsx f0, r3, r4
    add r4, r3, r4
    add r3, r5, r0
    stfsx f0, r5, r0
    lfs f0, 0x10(r4)
    stfs f0, 0x10(r3)
    lfs f0, 0x20(r4)
    stfs f0, 0x20(r3)
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r31, r3
    lwz r0, 0x0(r3)
    cmpwi r0, 0x1
    beq lbl_800F4C10
    bge lbl_800F4BB4
    cmpwi r0, 0x0
    bge lbl_800F4BC0
    b lbl_800F4CAC
lbl_800F4BB4:
    cmpwi r0, 0x3
    bge lbl_800F4CAC
    b lbl_800F4C60
lbl_800F4BC0:
    lwz r5, 0x14(r1)
    li r4, 0x58
    lwz r3, 0x18(r1)
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r5)
    lwz r6, lbl_8027703C(r13)
    fmuls f0, f1, f0
    lwz r3, 0x0(r3)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r5, 0x24(r1)
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    b lbl_800F4CAC
lbl_800F4C10:
    lwz r5, 0x14(r1)
    li r4, 0x59
    lwz r3, 0x18(r1)
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r5)
    lwz r6, lbl_8027703C(r13)
    fmuls f0, f1, f0
    lwz r3, 0x0(r3)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r5, 0x24(r1)
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    b lbl_800F4CAC
lbl_800F4C60:
    lwz r5, 0x14(r1)
    li r4, 0x5a
    lwz r3, 0x18(r1)
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r5)
    lwz r6, lbl_8027703C(r13)
    fmuls f0, f1, f0
    lwz r3, 0x0(r3)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r5, 0x24(r1)
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
lbl_800F4CAC:
    addi r31, r31, 0x4
    b lbl_800F4CE4
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x18(r1)
    mr r31, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x14(r1)
    bl fn_8010FB5C
    addi r31, r31, 0x4
lbl_800F4CE4:
    lwz r0, 0x34(r1)
    mr r3, r31
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void EFT_CmdV__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stw r31, 0xbc(r1)
    stw r30, 0xb8(r1)
    stw r29, 0xb4(r1)
    lwz r0, 0x0(r5)
    mr r30, r5
    mr r31, r4
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x18
    bgt lbl_800F57AC
    lis r3, jumptable_80213028@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213028@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r31
    addi r4, r1, 0x54
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r30, r3
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x50(r1)
    mr r30, r3
    lwz r5, 0x54(r1)
    lfs f0, 0x0(r4)
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r4)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r4)
    stfs f0, 0x8(r5)
    b lbl_800F57AC
    mr r3, r31
    addi r4, r1, 0x54
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x54(r1)
    addi r30, r3, 0xc
    lfs f0, 0x0(r3)
    stfs f0, 0x0(r4)
    lfs f0, 0x4(r3)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r3)
    stfs f0, 0x8(r4)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    mr r3, r31
    mr r30, r0
    addi r4, r1, 0x4c
    mr r5, r30
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x4c(r1)
    mr r30, r3
    lwz r5, 0x50(r1)
    lfs f0, 0x0(r4)
    lfs f1, 0x0(r5)
    lwz r3, 0x54(r1)
    fadds f0, f1, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fadds f0, f1, f0
    stfs f0, 0x4(r3)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fadds f0, f1, f0
    stfs f0, 0x8(r3)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x48
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x48(r1)
    mr r30, r3
    lwz r5, 0x50(r1)
    lfs f0, 0x0(r4)
    lfs f1, 0x0(r5)
    lwz r3, 0x54(r1)
    fsubs f0, f1, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x4(r3)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r3)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x44
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x44(r1)
    mr r30, r3
    lwz r5, 0x50(r1)
    lfs f0, 0x0(r4)
    lfs f1, 0x0(r5)
    lwz r3, 0x54(r1)
    fmuls f0, f1, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fmuls f0, f1, f0
    stfs f0, 0x4(r3)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fmuls f0, f1, f0
    stfs f0, 0x8(r3)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x40
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x40(r1)
    mr r30, r3
    lwz r5, 0x50(r1)
    lfs f2, lbl_8027A068(r2)
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r5)
    fdivs f1, f2, f1
    lwz r3, 0x54(r1)
    fmuls f0, f0, f1
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r5)
    fmuls f0, f0, f1
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r5)
    fmuls f0, f0, f1
    stfs f0, 0x8(r3)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x3c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x3c(r1)
    mr r30, r3
    lwz r5, 0x50(r1)
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r5)
    lwz r3, 0x54(r1)
    fmuls f0, f0, f1
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r5)
    fmuls f0, f0, f1
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r5)
    fmuls f0, f0, f1
    stfs f0, 0x8(r3)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x50(r1)
    mr r30, r3
    lfs f1, lbl_8027A0A0(r2)
    lfs f0, 0x0(r4)
    lwz r3, 0x54(r1)
    fmuls f0, f0, f1
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r4)
    fmuls f0, f0, f1
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r4)
    fmuls f0, f0, f1
    stfs f0, 0x8(r3)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r29, 0x50(r1)
    mr r30, r3
    lwz r31, 0x54(r1)
    mr r3, r29
    bl PSVECMag
    lfs f0, lbl_8027A044(r2)
    fcmpu cr0, f0, f1
    beq lbl_800F5088
    lfs f2, lbl_8027A068(r2)
    lfs f0, 0x0(r29)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r29)
    fmuls f0, f0, f1
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r29)
    fmuls f0, f0, f1
    stfs f0, 0x8(r31)
    b lbl_800F57AC
lbl_800F5088:
    lfs f1, 0x0(r29)
    mr r3, r29
    lfs f0, lbl_8027A06C(r2)
    fadds f0, f1, f0
    stfs f0, 0x0(r29)
    bl PSVECMag
    lfs f2, lbl_8027A068(r2)
    lfs f0, 0x0(r29)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r29)
    fmuls f0, f0, f1
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r29)
    fmuls f0, f0, f1
    stfs f0, 0x8(r31)
    b lbl_800F57AC
    mr r3, r31
    addi r4, r1, 0x54
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r30, r3
    lfs f2, lbl_8027A048(r2)
    lfs f1, 0x0(r3)
    lfs f0, 0x4(r3)
    fmuls f1, f2, f1
    lwz r3, 0x54(r1)
    fmuls f0, f2, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x88(r1)
    stfd f0, 0x90(r1)
    lwz r4, 0x8c(r1)
    lwz r5, 0x94(r1)
    bl fn_80110274
    addi r30, r30, 0x8
    b lbl_800F57AC
    mr r3, r31
    addi r4, r1, 0x54
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r31, r3
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x94(r1)
    lfd f3, lbl_8027A058(r2)
    stw r0, 0x90(r1)
    lfs f2, lbl_8027A0A8(r2)
    lfd f0, 0x90(r1)
    lfs f1, lbl_8027A088(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027A048(r2)
    lfs f31, 0x0(r31)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x88(r1)
    lwz r30, 0x8c(r1)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x9c(r1)
    mr r5, r30
    lfs f0, 0x4(r31)
    stw r0, 0x98(r1)
    fsubs f2, f0, f31
    lfd f3, lbl_8027A058(r2)
    lfd f0, 0x98(r1)
    lfs f1, lbl_8027A088(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027A048(r2)
    lwz r3, 0x54(r1)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f1, f31, f1
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0xa0(r1)
    lwz r4, 0xa4(r1)
    bl fn_80110274
    addi r30, r31, 0x8
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x38
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x34
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x38(r1)
    mr r30, r3
    lwz r5, 0x50(r1)
    lfs f2, 0x0(r4)
    lfs f0, 0x0(r5)
    lwz r3, 0x34(r1)
    fsubs f0, f0, f2
    lwz r6, 0x54(r1)
    lfs f1, 0x0(r3)
    fmadds f0, f1, f0, f2
    stfs f0, 0x0(r6)
    lfs f2, 0x4(r4)
    lfs f0, 0x4(r5)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x4(r6)
    lfs f2, 0x8(r4)
    lfs f0, 0x8(r5)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x8(r6)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x54(r1)
    lwz r4, 0x50(r1)
    mr r30, r0
    bl MATH_vec_euler_rotation
    b lbl_800F57AC
    mr r3, r31
    addi r4, r1, 0x54
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r31, 0x54(r1)
    mr r30, r3
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xa4(r1)
    lfd f3, lbl_8027A058(r2)
    stw r0, 0xa0(r1)
    lfs f2, lbl_8027A0AC(r2)
    lfd f0, 0xa0(r1)
    lfs f1, lbl_8027A088(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027A0A0(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    stfs f0, 0x0(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x9c(r1)
    lfd f3, lbl_8027A058(r2)
    stw r0, 0x98(r1)
    lfs f2, lbl_8027A0AC(r2)
    lfd f0, 0x98(r1)
    lfs f1, lbl_8027A088(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027A0A0(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    stfs f0, 0x4(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x94(r1)
    mr r3, r31
    lfd f3, lbl_8027A058(r2)
    stw r0, 0x90(r1)
    lfs f2, lbl_8027A0AC(r2)
    lfd f0, 0x90(r1)
    lfs f1, lbl_8027A088(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027A0A0(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    stfs f0, 0x8(r31)
    bl PSVECMag
    lfs f0, lbl_8027A044(r2)
    fcmpu cr0, f0, f1
    beq lbl_800F57AC
    lfs f2, lbl_8027A068(r2)
    lfs f0, 0x0(r31)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r31)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x30
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r30, r3
    lwz r3, 0x54(r1)
    lfs f0, 0x0(r4)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r4)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r4)
    stfs f0, 0x8(r3)
    lwz r3, 0x54(r1)
    lwz r4, 0x30(r1)
    lfs f1, 0x0(r30)
    bl MATH_vec_reflect
    addi r30, r30, 0x4
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x50(r1)
    mr r30, r0
    bl PSVECMag
    lwz r3, 0x54(r1)
    stfs f1, 0x0(r3)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    lwz r29, 0x0(r5)
    addi r4, r1, 0x2c
    addi r5, r5, 0x4
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    cmpwi r29, 0x1
    mr r30, r3
    beq lbl_800F54B0
    bge lbl_800F57AC
    cmpwi r29, 0x0
    bge lbl_800F5470
    b lbl_800F57AC
lbl_800F5470:
    lwz r4, 0x50(r1)
    lwz r3, 0x2c(r1)
    lfs f2, lbl_8027A048(r2)
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r3)
    fmuls f1, f2, f1
    lwz r3, 0x54(r1)
    fmuls f0, f2, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0xa0(r1)
    stfd f0, 0x98(r1)
    lwz r4, 0xa4(r1)
    lwz r5, 0x9c(r1)
    bl fn_80110214
    b lbl_800F57AC
lbl_800F54B0:
    lwz r4, 0x50(r1)
    lwz r3, 0x2c(r1)
    lfs f2, lbl_8027A048(r2)
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r3)
    fmuls f1, f2, f1
    lwz r3, 0x54(r1)
    fmuls f0, f2, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0xa0(r1)
    stfd f0, 0x98(r1)
    lwz r4, 0xa4(r1)
    lwz r5, 0x9c(r1)
    bl fn_80110274
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x28
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x28(r1)
    mr r30, r3
    lwz r5, 0x50(r1)
    lfs f5, 0x4(r4)
    lfs f6, 0x8(r5)
    lfs f4, 0x0(r5)
    lfs f1, 0x8(r4)
    fmuls f0, f6, f5
    lfs f7, 0x4(r5)
    lfs f3, 0x0(r4)
    fmuls f2, f4, f1
    fmsubs f0, f7, f1, f0
    lwz r3, 0x54(r1)
    fmuls f1, f7, f3
    fmsubs f2, f6, f3, f2
    stfs f0, 0x0(r3)
    fmsubs f0, f4, f5, f1
    stfs f2, 0x4(r3)
    stfs f0, 0x8(r3)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x54(r1)
    lwz r4, 0x50(r1)
    mr r30, r0
    bl MATH_yaw_pitch_roll
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x54(r1)
    lwz r4, 0x50(r1)
    mr r30, r0
    bl MATH_sph2cart
    b lbl_800F57AC
    mr r3, r31
    addi r4, r1, 0x54
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x24
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x20
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x1c(r1)
    mr r30, r3
    lwz r4, 0x20(r1)
    lwz r3, 0x24(r1)
    lfs f1, 0x0(r4)
    lfs f2, 0x0(r5)
    lwz r4, 0x54(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0x0(r4)
    stfs f1, 0x4(r4)
    stfs f2, 0x8(r4)
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x50(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r3, 0x0(r5)
    lwz r5, 0x54(r1)
    bl PSMTXMultVec
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x50(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lwz r3, 0x0(r5)
    lwz r5, 0x54(r1)
    bl PSMTXMultVecSR
    b lbl_800F57AC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x54
    addi r5, r1, 0x50
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lfs f9, 0x0(r4)
    lfs f0, lbl_8027A068(r2)
    lwz r3, 0x50(r1)
    lfs f1, lbl_8027A0B0(r2)
    fsubs f3, f0, f9
    lfs f8, 0x0(r5)
    fmuls f2, f1, f9
    lfs f7, 0x4(r5)
    fmuls f0, f1, f3
    lfs f11, 0x0(r3)
    fmadds f4, f3, f9, f1
    lwz r4, 0xc(r1)
    fmuls f12, f0, f3
    lfs f6, 0x8(r5)
    fmuls f0, f8, f4
    lfs f10, 0x4(r3)
    fmuls f13, f2, f9
    lfs f9, 0x8(r3)
    fmuls f1, f7, f4
    lfs f5, 0x0(r4)
    fmadds f2, f11, f12, f0
    lfs f3, 0x8(r4)
    fmuls f0, f6, f4
    lfs f4, 0x4(r4)
    fmadds f1, f10, f12, f1
    lwz r3, 0x54(r1)
    fmadds f2, f5, f13, f2
    stfs f11, 0x7c(r1)
    fmadds f0, f9, f12, f0
    fmadds f1, f4, f13, f1
    stfs f2, 0x0(r3)
    fmadds f0, f3, f13, f0
    stfs f1, 0x4(r3)
    stfs f10, 0x80(r1)
    stfs f9, 0x84(r1)
    stfs f8, 0x70(r1)
    stfs f7, 0x74(r1)
    stfs f6, 0x78(r1)
    stfs f5, 0x64(r1)
    stfs f4, 0x68(r1)
    stfs f3, 0x6c(r1)
    stfs f2, 0x58(r1)
    stfs f1, 0x5c(r1)
    stfs f0, 0x60(r1)
    stfs f0, 0x8(r3)
lbl_800F57AC:
    mr r3, r30
    psq_l f31, 0xc8(r1), 0, 0
    lwz r0, 0xd4(r1)
    lfd f31, 0xc0(r1)
    lwz r31, 0xbc(r1)
    lwz r30, 0xb8(r1)
    lwz r29, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void EFT_CmdP__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x2
    beq lbl_800F585C
    bge lbl_800F580C
    cmpwi r0, 0x0
    beq lbl_800F5818
    bge lbl_800F582C
    b lbl_800F58A4
lbl_800F580C:
    cmpwi r0, 0x4
    bge lbl_800F58A4
    b lbl_800F5884
lbl_800F5818:
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    b lbl_800F58A4
lbl_800F582C:
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r6, 0x8(r1)
    mr r5, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r6)
    stw r0, 0x0(r4)
    stw r0, 0x68(r31)
    b lbl_800F58A4
lbl_800F585C:
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r0, 0x8(r1)
    mr r5, r3
    lwz r4, 0xc(r1)
    stw r0, 0x0(r4)
    b lbl_800F58A4
lbl_800F5884:
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r0, 0x0(r3)
    addi r5, r3, 0x4
    lwz r4, 0xc(r1)
    add r0, r3, r0
    stw r0, 0x0(r4)
lbl_800F58A4:
    lwz r0, 0x24(r1)
    mr r3, r5
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void EFT_CmdF__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    lwz r0, 0x0(r5)
    mr r31, r5
    mr r30, r4
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x11
    bgt lbl_800F5DB0
    lis r3, jumptable_8021308C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8021308C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r30
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r31, r3
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x18(r1)
    mr r31, r3
    lwz r4, 0x1c(r1)
    lfs f1, 0x0(r5)
    fctiwz f0, f1
    stfs f1, 0x0(r4)
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x68(r30)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x1c(r1)
    mr r31, r3
    lwz r4, 0x18(r1)
    lfs f2, 0x0(r5)
    lfs f3, 0x0(r4)
    lfs f1, lbl_8027A0B4(r2)
    fsubs f0, f2, f3
    fcmpo cr0, f0, f1
    ble lbl_800F599C
    li r0, 0x1
    stw r0, 0x68(r30)
    b lbl_800F5DB0
lbl_800F599C:
    fsubs f0, f3, f2
    fcmpo cr0, f0, f1
    ble lbl_800F59B4
    li r0, -0x1
    stw r0, 0x68(r30)
    b lbl_800F5DB0
lbl_800F59B4:
    li r0, 0x0
    stw r0, 0x68(r30)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    mr r3, r30
    mr r31, r0
    addi r4, r1, 0x14
    mr r5, r31
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x18(r1)
    mr r31, r3
    lwz r4, 0x14(r1)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    lwz r3, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x0(r3)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x18(r1)
    mr r31, r3
    lwz r4, 0x14(r1)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    lwz r3, 0x1c(r1)
    fsubs f0, f1, f0
    stfs f0, 0x0(r3)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x18(r1)
    mr r31, r3
    lwz r4, 0x14(r1)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    lwz r3, 0x1c(r1)
    fmuls f0, f1, f0
    stfs f0, 0x0(r3)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x18(r1)
    mr r31, r3
    lwz r4, 0x14(r1)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    lwz r3, 0x1c(r1)
    fdivs f0, f1, f0
    stfs f0, 0x0(r3)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x18(r1)
    mr r31, r3
    lwz r4, 0x1c(r1)
    lfs f0, 0x0(r5)
    fneg f0, f0
    stfs f0, 0x0(r4)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x1c(r1)
    mr r31, r3
    lwz r4, 0x18(r1)
    lfs f0, 0x0(r5)
    lfs f1, 0x0(r4)
    fcmpo cr0, f0, f1
    bge lbl_800F5B5C
    b lbl_800F5B74
lbl_800F5B5C:
    lwz r3, 0x10(r1)
    lfs f1, 0x0(r3)
    fcmpo cr0, f0, f1
    ble lbl_800F5B70
    b lbl_800F5B74
lbl_800F5B70:
    fmr f1, f0
lbl_800F5B74:
    stfs f1, 0x0(r5)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x18(r1)
    mr r31, r3
    lfs f31, 0x0(r4)
    bl HSD_Rand
    xoris r4, r3, 0x8000
    lis r0, 0x4330
    lwz r3, 0xc(r1)
    stw r4, 0x24(r1)
    lfs f0, 0x0(r3)
    stw r0, 0x20(r1)
    lfd f3, lbl_8027A058(r2)
    fsubs f1, f0, f31
    lfd f2, 0x20(r1)
    lfs f0, lbl_8027A088(r2)
    fsubs f2, f2, f3
    lwz r3, 0x1c(r1)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f31, f0
    stfs f0, 0x0(r3)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lfs f1, 0x0(r3)
    addi r31, r3, 0xc
    lfs f0, 0x4(r3)
    lwz r4, 0x18(r1)
    fdivs f1, f1, f0
    lfs f0, 0x8(r3)
    lfs f2, 0x0(r4)
    lwz r3, 0x1c(r1)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r3)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x18(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lfs f1, 0x0(r5)
    lfs f2, 0x0(r4)
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_8027A058(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_8027A040(r2)
    lfd f1, 0x20(r1)
    lwz r3, 0x1c(r1)
    fsubs f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0x0(r3)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x18(r1)
    mr r31, r3
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r4)
    lwz r5, lbl_8027703C(r13)
    fmuls f0, f1, f0
    lwz r3, 0x1c(r1)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    addi r0, r4, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r5, r0
    stfs f0, 0x0(r3)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x18(r1)
    mr r31, r3
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r4)
    lwz r5, lbl_8027703C(r13)
    fmuls f0, f1, f0
    lwz r3, 0x1c(r1)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    addi r0, r4, 0x2
    srawi r4, r0, 2
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r5, r0
    stfs f0, 0x0(r3)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x18(r1)
    mr r31, r3
    lwz r4, 0x1c(r1)
    lfs f0, 0x0(r5)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x0(r4)
    b lbl_800F5DB0
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x18(r1)
    mr r31, r3
    lfs f1, lbl_8027A04C(r2)
    lfs f0, 0x0(r4)
    lwz r3, 0x1c(r1)
    fmuls f0, f1, f0
    stfs f0, 0x0(r3)
lbl_800F5DB0:
    mr r3, r31
    psq_l f31, 0x38(r1), 0, 0
    lwz r0, 0x44(r1)
    lfd f31, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void EFT_CmdIC__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xa
    bgt lbl_800F6088
    lis r3, jumptable_802130D4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802130D4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    b lbl_800F6088
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r6, 0x8(r1)
    mr r5, r3
    lwz r4, 0xc(r1)
    lbz r0, 0x0(r6)
    stb r0, 0x0(r4)
    extsb r0, r0
    stw r0, 0x68(r31)
    b lbl_800F6088
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r5, r3
    lwz r6, 0x8(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r6)
    extsb r0, r0
    extsb r3, r3
    subf r0, r3, r0
    stw r0, 0x68(r31)
    b lbl_800F6088
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r5, r3
    lwz r6, 0xc(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r6)
    extsb r0, r0
    extsb r3, r3
    and r0, r3, r0
    stw r0, 0x68(r31)
    b lbl_800F6088
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    lis r0, 0x4330
    stw r0, 0x10(r1)
    mr r5, r3
    lbz r0, 0x0(r4)
    lfd f1, lbl_8027A058(r2)
    extsb r0, r0
    lwz r3, 0xc(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f1, f0, f1
    fctiwz f0, f1
    stfs f1, 0x0(r3)
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    stw r0, 0x68(r31)
    b lbl_800F6088
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r5, r3
    lwz r6, 0xc(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r6)
    andc r0, r3, r0
    stb r0, 0x0(r6)
    extsb r0, r0
    stw r0, 0x68(r31)
    b lbl_800F6088
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r5, r3
    lwz r6, 0xc(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r6)
    and r0, r3, r0
    stb r0, 0x0(r6)
    extsb r0, r0
    stw r0, 0x68(r31)
    b lbl_800F6088
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r5, r3
    lwz r6, 0xc(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r6)
    or r0, r3, r0
    stb r0, 0x0(r6)
    extsb r0, r0
    stw r0, 0x68(r31)
    b lbl_800F6088
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r5, r3
    lwz r6, 0xc(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r6)
    xor r0, r3, r0
    stb r0, 0x0(r6)
    extsb r0, r0
    stw r0, 0x68(r31)
    b lbl_800F6088
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r6, 0x8(r1)
    mr r5, r3
    lwz r4, 0xc(r1)
    lbz r0, 0x0(r6)
    nor r0, r0, r0
    stb r0, 0x0(r4)
    extsb r0, r0
    stw r0, 0x68(r31)
    b lbl_800F6088
    mr r3, r31
    mr r6, r5
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r6, 0x8(r1)
    mr r5, r3
    lwz r4, 0xc(r1)
    lbz r0, 0x0(r6)
    neg r0, r0
    stb r0, 0x0(r4)
    extsb r0, r0
    stw r0, 0x68(r31)
lbl_800F6088:
    lwz r0, 0x34(r1)
    mr r3, r5
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void EFT_CmdIS__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r4
    stw r30, 0x38(r1)
    mr r30, r5
    stw r29, 0x34(r1)
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x13
    bgt lbl_800F65BC
    lis r3, jumptable_80213100@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213100@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r31
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r30, r3
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x10(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lha r0, 0x0(r5)
    sth r0, 0x0(r4)
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    subf r0, r3, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    and r0, r3, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    mr r30, r3
    lha r0, 0x0(r4)
    lfd f1, lbl_8027A058(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0x14(r1)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f0, f1
    fctiwz f0, f1
    stfs f1, 0x0(r3)
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    andc r0, r3, r0
    sth r0, 0x0(r5)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    add r0, r3, r0
    sth r0, 0x0(r5)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    subf r0, r3, r0
    sth r0, 0x0(r4)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    mullw r0, r3, r0
    sth r0, 0x0(r5)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    divw r0, r3, r0
    sth r0, 0x0(r5)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    slw r0, r3, r0
    sth r0, 0x0(r5)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    sraw r0, r3, r0
    sth r0, 0x0(r5)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    and r0, r3, r0
    sth r0, 0x0(r5)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    or r0, r3, r0
    sth r0, 0x0(r5)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    xor r0, r3, r0
    sth r0, 0x0(r5)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x10(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lha r0, 0x0(r5)
    nor r0, r0, r0
    sth r0, 0x0(r4)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x10(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lha r0, 0x0(r5)
    neg r0, r0
    sth r0, 0x0(r4)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    mr r3, r31
    mr r30, r0
    addi r4, r1, 0xc
    mr r5, r30
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r6, 0x14(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lha r5, 0x0(r6)
    lha r0, 0x0(r4)
    cmpw r5, r0
    bge lbl_800F6500
    b lbl_800F6518
lbl_800F6500:
    lwz r3, 0xc(r1)
    lha r0, 0x0(r3)
    cmpw r5, r0
    ble lbl_800F6514
    mr r5, r0
lbl_800F6514:
    mr r0, r5
lbl_800F6518:
    sth r0, 0x0(r6)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lha r29, 0x0(r4)
    bl HSD_Rand
    lwz r4, 0x8(r1)
    clrlwi r5, r3, 16
    lwz r3, 0x14(r1)
    lha r0, 0x0(r4)
    subf r0, r29, r0
    mullw r0, r0, r5
    srawi r0, r0, 16
    addze r0, r0
    add r0, r29, r0
    sth r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F65BC
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x10(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lha r0, 0x0(r5)
    stw r0, 0x0(r4)
    stw r0, 0x68(r31)
lbl_800F65BC:
    lwz r0, 0x44(r1)
    mr r3, r30
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void EFT_CmdI__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r4
    stw r30, 0x38(r1)
    mr r30, r5
    stw r29, 0x34(r1)
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x15
    bgt lbl_800F6B34
    lis r3, jumptable_80213150@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213150@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r31
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r30, r3
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x10(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    subf r0, r3, r0
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    and r0, r3, r0
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    lfd f1, lbl_8027A060(r2)
    stw r0, 0x1c(r1)
    lwz r3, 0x14(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f0, f1
    fctiwz f0, f1
    stfs f1, 0x0(r3)
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    andc r0, r3, r0
    stw r0, 0x0(r5)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    add r0, r3, r0
    stw r0, 0x0(r5)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    subf r0, r3, r0
    stw r0, 0x0(r4)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    mullw r0, r3, r0
    stw r0, 0x0(r5)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    divwu r0, r3, r0
    stw r0, 0x0(r5)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    slw r0, r3, r0
    stw r0, 0x0(r5)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    srw r0, r3, r0
    stw r0, 0x0(r5)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    and r0, r3, r0
    stw r0, 0x0(r5)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    or r0, r3, r0
    stw r0, 0x0(r5)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    xor r0, r3, r0
    stw r0, 0x0(r5)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x10(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lwz r0, 0x0(r5)
    nor r0, r0, r0
    stw r0, 0x0(r4)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x10(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lwz r0, 0x0(r5)
    neg r0, r0
    stw r0, 0x0(r4)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    mr r3, r31
    mr r30, r0
    addi r4, r1, 0xc
    mr r5, r30
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r6, 0x14(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lwz r5, 0x0(r6)
    lwz r0, 0x0(r4)
    cmplw r5, r0
    bge lbl_800F6A08
    b lbl_800F6A20
lbl_800F6A08:
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    cmplw r5, r0
    ble lbl_800F6A1C
    mr r5, r0
lbl_800F6A1C:
    mr r0, r5
lbl_800F6A20:
    stw r0, 0x0(r6)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r29, 0x0(r4)
    bl HSD_Rand
    lwz r4, 0x8(r1)
    clrlwi r5, r3, 16
    lwz r3, 0x14(r1)
    lwz r0, 0x0(r4)
    subf r0, r29, r0
    mullw r0, r0, r5
    srwi r0, r0, 16
    add r0, r29, r0
    stw r0, 0x0(r3)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r6, 0x14(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lwz r5, 0x0(r6)
    lwz r3, 0x0(r4)
    divwu r0, r5, r3
    mullw r0, r0, r3
    subf r0, r0, r5
    stw r0, 0x0(r6)
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x10(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lwz r0, 0x0(r5)
    sth r0, 0x0(r4)
    extsh r0, r0
    stw r0, 0x68(r31)
    b lbl_800F6B34
    mr r3, r31
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x14(r1)
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    bne lbl_800F6B30
    lwz r4, 0x0(r3)
    li r0, 0x0
    stw r0, 0x50(r31)
    add r30, r3, r4
    b lbl_800F6B34
lbl_800F6B30:
    addi r30, r3, 0x4
lbl_800F6B34:
    lwz r0, 0x44(r1)
    mr r3, r30
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void EFT_CmdTSK__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r26, r5
    mr r25, r3
    mr r31, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x3
    beq lbl_800F6CC8
    bge lbl_800F6B9C
    cmpwi r0, 0x1
    beq lbl_800F6C48
    bge lbl_800F6C8C
    cmpwi r0, 0x0
    bge lbl_800F6BAC
    b lbl_800F6D50
lbl_800F6B9C:
    cmpwi r0, 0x5
    beq lbl_800F6D34
    bge lbl_800F6D50
    b lbl_800F6CE8
lbl_800F6BAC:
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r29, r3
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r29)
    lwz r3, 0x0(r3)
    lwz r5, 0x4(r29)
    add r4, r29, r0
    lwz r6, 0x8(r29)
    lwz r7, 0xc(r29)
    bl EFT_SeqTskSet
    mr. r27, r3
    beq lbl_800F6C38
    lwz r0, 0x8(r25)
    lis r3, fn_80064C0C@ha
    mr r28, r27
    li r26, 0x0
    stw r0, 0x8(r27)
    addi r30, r3, fn_80064C0C@l
    lwz r0, 0xc(r25)
    stw r0, 0xc(r27)
    b lbl_800F6C2C
lbl_800F6C08:
    lwz r3, 0x34(r28)
    mr r4, r30
    li r5, 0x19
    li r6, 0xf0
    lwz r3, 0x4(r3)
    lwz r3, 0x30(r3)
    bl fn_801D8520
    addi r28, r28, 0x4
    addi r26, r26, 0x1
lbl_800F6C2C:
    lwz r0, 0x54(r27)
    cmpw r26, r0
    blt lbl_800F6C08
lbl_800F6C38:
    stw r27, 0x6c(r31)
    addi r26, r29, 0x10
    stw r27, 0x68(r31)
    b lbl_800F6D50
lbl_800F6C48:
    lwz r0, 0x4(r26)
    lwz r4, 0x8(r26)
    add r3, r26, r0
    lwz r5, 0xc(r26)
    lwz r6, 0x10(r26)
    addi r3, r3, 0x4
    bl EFT_SeqTskSetMem
    cmplwi r3, 0x0
    beq lbl_800F6C7C
    lwz r0, 0x8(r25)
    stw r0, 0x8(r3)
    lwz r0, 0xc(r25)
    stw r0, 0xc(r3)
lbl_800F6C7C:
    stw r3, 0x6c(r31)
    addi r26, r26, 0x14
    stw r3, 0x68(r31)
    b lbl_800F6D50
lbl_800F6C8C:
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r3, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r30)
    bl EFT_MdlSetSeqTsk
    stw r3, 0x68(r31)
    addi r26, r30, 0x4
    b lbl_800F6D50
lbl_800F6CC8:
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl TskExecFunc
    b lbl_800F6D50
lbl_800F6CE8:
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r31, r3
    lwz r3, 0xc(r1)
    lwz r5, 0x0(r31)
    lwz r4, 0x0(r3)
    rlwinm r3, r5, 10, 22, 29
    rlwinm r0, r5, 18, 22, 29
    add r3, r4, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x10(r3)
    rlwinm r5, r5, 26, 22, 29
    add r3, r3, r0
    bl memcpy
    addi r26, r31, 0x4
    b lbl_800F6D50
lbl_800F6D34:
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl TskSendMsg
lbl_800F6D50:
    mr r3, r26
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void EFT_CmdSEQ1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi() {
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
    stw r28, 0x20(r1)
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xc
    bgt lbl_800F6F70
    lis r3, jumptable_802131A8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802131A8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r31, r31, 0x4
lbl_800F6DBC:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800F6DE8
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800F6DE8
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800F6DE8
    clrlwi. r0, r3, 24
    beq lbl_800F6DE8
    addi r31, r31, 0x4
    b lbl_800F6DBC
lbl_800F6DE8:
    addi r31, r31, 0x4
    b lbl_800F6F70
    lwz r0, 0x4(r31)
    stw r0, 0x78(r30)
    lwz r0, 0x8(r31)
    add r3, r31, r0
    addi r31, r31, 0xc
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800F6F70
    mr r3, r30
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x14(r1)
    addi r31, r3, 0x4
    lwz r0, 0x0(r4)
    stw r0, 0x78(r30)
    lwz r0, 0x0(r3)
    add r0, r3, r0
    stw r0, 0x5c(r30)
    b lbl_800F6F70
    lwz r3, 0x60(r29)
    li r4, 0x0
    b lbl_800F6E50
lbl_800F6E48:
    lwz r3, 0x8(r3)
    addi r4, r4, 0x1
lbl_800F6E50:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x1
    bne lbl_800F6E48
    stw r4, 0x6c(r30)
    addi r31, r31, 0x4
    b lbl_800F6F70
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r5, 0x0(r29)
    lwz r0, 0x0(r4)
    or r0, r5, r0
    stw r0, 0x0(r29)
    lwz r3, 0x10(r1)
    lwz r4, 0x0(r29)
    lwz r0, 0x0(r3)
    andc r0, r4, r0
    stw r0, 0x0(r29)
    b lbl_800F6F70
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    mr r3, r30
    mr r31, r0
    addi r4, r1, 0xc
    mr r5, r31
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r31, r3
    b lbl_800F6F70
    li r3, 0x1
    li r4, 0x1
    li r5, 0x0
    bl GXSetZMode
    addi r31, r31, 0x4
    b lbl_800F6F70
    li r3, 0x0
    bl fn_8001D71C
    mr r0, r3
    li r3, 0x1e
    mr r29, r0
    li r4, 0x30
    bl fn_8000E608
    la r3, lbl_8027A0B8(r2)
    crclr 6
    bl GLIB_DPrintf
    lis r3, lbl_802029C0@ha
    mr r30, r29
    addi r29, r3, lbl_802029C0@l
    li r28, 0x0
lbl_800F6F40:
    lfs f1, 0x54(r30)
    mr r3, r29
    lfs f2, 0x58(r30)
    lfs f3, 0x5c(r30)
    lfs f4, 0x60(r30)
    crset 6
    bl GLIB_DPrintf
    addi r28, r28, 0x1
    addi r30, r30, 0x10
    cmpwi r28, 0x3
    blt lbl_800F6F40
    addi r31, r31, 0x4
lbl_800F6F70:
    lwz r0, 0x34(r1)
    mr r3, r31
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void EFT_CmdSEQ0__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r30, r5
    mr r28, r3
    mr r29, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x1c
    bgt lbl_800F7630
    lis r3, jumptable_802131DC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802131DC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0xf0
    mr r5, r28
    stw r0, 0x4(r28)
    li r6, 0x0
    li r4, 0x0
    b lbl_800F7010
lbl_800F6FF0:
    lwz r3, 0x10(r5)
    addi r6, r6, 0x1
    stw r4, 0x60(r3)
    lwz r3, 0x10(r5)
    stw r4, 0x74(r3)
    lwz r3, 0x10(r5)
    addi r5, r5, 0x4
    stw r4, 0x50(r3)
lbl_800F7010:
    lwz r0, 0x30(r28)
    cmpw r6, r0
    blt lbl_800F6FF0
    li r30, 0x0
    b lbl_800F7630
    li r3, 0x0
    li r5, 0x0
    stw r3, 0x60(r29)
    slwi r0, r5, 2
    add r4, r28, r0
    stw r3, 0x74(r29)
    stw r3, 0x50(r29)
    lwz r0, 0x30(r28)
    mtctr r0
    cmpw r5, r0
    bge lbl_800F706C
lbl_800F7050:
    lwz r3, 0x10(r4)
    lwz r0, 0x60(r3)
    cmplwi r0, 0x0
    beq lbl_800F7064
    addi r5, r5, 0x1
lbl_800F7064:
    addi r4, r4, 0x4
    bdnz lbl_800F7050
lbl_800F706C:
    cmpwi r5, 0x0
    bne lbl_800F707C
    li r0, 0xf0
    stw r0, 0x4(r28)
lbl_800F707C:
    li r30, 0x0
    b lbl_800F7630
    li r30, 0x0
    b lbl_800F7630
    addi r0, r30, 0x4
    li r30, 0x0
    stw r0, 0x60(r29)
    b lbl_800F7630
    mr r3, r29
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    beq lbl_800F7630
    stw r30, 0x60(r29)
    li r30, 0x0
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x70(r29)
    b lbl_800F7630
    lwz r0, 0x4(r30)
    cmplwi r0, 0x0
    beq lbl_800F70F8
    addi r0, r30, 0x8
    stw r0, 0x60(r29)
    lwz r0, 0x4(r30)
    li r30, 0x0
    stw r0, 0x70(r29)
    b lbl_800F7630
lbl_800F70F8:
    addi r30, r30, 0x8
    b lbl_800F7630
    stw r30, 0x50(r29)
    mr r3, r29
    mr r6, r30
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r0, 0x54(r29)
    addi r30, r3, 0x4
    lwz r31, 0x0(r3)
    cmpwi r0, 0x0
    bne lbl_800F7138
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r29)
lbl_800F7138:
    lwz r3, 0x8(r1)
    lwz r25, 0x0(r3)
    cmpwi r25, 0x0
    beq lbl_800F71CC
    lis r3, lbl_80212C40@ha
    mr r26, r31
    addi r27, r3, lbl_80212C40@l
    b lbl_800F7198
lbl_800F7158:
    lwz r0, 0x0(r30)
    mr r3, r28
    mr r4, r29
    mr r5, r30
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r27, r0
    mtctr r12
    bctrl
    lwz r0, 0x50(r29)
    mr r30, r3
    cmplwi r0, 0x0
    bne lbl_800F7194
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800F7634
lbl_800F7194:
    subi r26, r26, 0x1
lbl_800F7198:
    cmpwi r26, 0x0
    bgt lbl_800F7158
    lwz r3, 0x54(r29)
    subic. r0, r3, 0x1
    stw r0, 0x54(r29)
    beq lbl_800F71BC
    lwz r0, 0x50(r29)
    stw r0, 0x60(r29)
    b lbl_800F71C0
lbl_800F71BC:
    stw r30, 0x60(r29)
lbl_800F71C0:
    stw r25, 0x70(r29)
    li r30, 0x0
    b lbl_800F7630
lbl_800F71CC:
    lis r3, lbl_80212C40@ha
    mr r25, r30
    addi r27, r3, lbl_80212C40@l
    b lbl_800F7224
lbl_800F71DC:
    mr r30, r25
    mr r26, r31
    b lbl_800F7210
lbl_800F71E8:
    lwz r0, 0x0(r30)
    mr r3, r28
    mr r4, r29
    mr r5, r30
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r27, r0
    mtctr r12
    bctrl
    mr r30, r3
    subi r26, r26, 0x1
lbl_800F7210:
    cmpwi r26, 0x0
    bgt lbl_800F71E8
    lwz r3, 0x54(r29)
    subi r0, r3, 0x1
    stw r0, 0x54(r29)
lbl_800F7224:
    lwz r0, 0x54(r29)
    cmpwi r0, 0x0
    bgt lbl_800F71DC
    b lbl_800F7630
    li r0, 0x0
    addi r30, r30, 0x4
    stw r0, 0x50(r29)
    stw r0, 0x54(r29)
    b lbl_800F7630
    mr r3, r29
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r30, r3, 0x4
    lwz r5, 0x0(r3)
    lwz r0, 0x0(r4)
    add r4, r3, r5
    slwi r0, r0, 2
    add r3, r28, r0
    lwz r3, 0x10(r3)
    stw r4, 0x60(r3)
    b lbl_800F7630
    lwz r0, 0x4(r30)
    add r3, r30, r0
    addi r30, r30, 0x8
    addi r0, r3, 0x4
    stw r0, 0x74(r29)
    b lbl_800F7630
    li r0, 0x0
    addi r30, r30, 0x4
    stw r0, 0x74(r29)
    b lbl_800F7630
    lis r3, lbl_80222FB0@ha
    addi r30, r30, 0x4
    lha r0, lbl_80222FB0@l(r3)
    stw r0, 0x6c(r29)
    stw r0, 0x68(r29)
    b lbl_800F7630
    lwz r3, 0x4(r30)
    li r0, 0x0
    add r30, r30, r3
    stw r0, 0x50(r29)
    addi r30, r30, 0x4
    b lbl_800F7630
    lwz r0, 0x68(r29)
    cmpwi r0, 0x0
    bne lbl_800F72F8
    lwz r3, 0x4(r30)
    li r0, 0x0
    add r30, r30, r3
    stw r0, 0x50(r29)
    addi r30, r30, 0x4
    b lbl_800F7630
lbl_800F72F8:
    addi r30, r30, 0x8
    b lbl_800F7630
    lwz r0, 0x68(r29)
    cmpwi r0, 0x0
    beq lbl_800F7324
    lwz r3, 0x4(r30)
    li r0, 0x0
    add r30, r30, r3
    stw r0, 0x50(r29)
    addi r30, r30, 0x4
    b lbl_800F7630
lbl_800F7324:
    addi r30, r30, 0x8
    b lbl_800F7630
    lwz r0, 0x68(r29)
    cmpwi r0, 0x0
    ble lbl_800F7350
    lwz r3, 0x4(r30)
    li r0, 0x0
    add r30, r30, r3
    stw r0, 0x50(r29)
    addi r30, r30, 0x4
    b lbl_800F7630
lbl_800F7350:
    addi r30, r30, 0x8
    b lbl_800F7630
    lwz r0, 0x68(r29)
    cmpwi r0, 0x0
    blt lbl_800F737C
    lwz r3, 0x4(r30)
    li r0, 0x0
    add r30, r30, r3
    stw r0, 0x50(r29)
    addi r30, r30, 0x4
    b lbl_800F7630
lbl_800F737C:
    addi r30, r30, 0x8
    b lbl_800F7630
    lwz r0, 0x68(r29)
    cmpwi r0, 0x0
    bge lbl_800F73A8
    lwz r3, 0x4(r30)
    li r0, 0x0
    add r30, r30, r3
    stw r0, 0x50(r29)
    addi r30, r30, 0x4
    b lbl_800F7630
lbl_800F73A8:
    addi r30, r30, 0x8
    b lbl_800F7630
    lwz r0, 0x68(r29)
    cmpwi r0, 0x0
    bgt lbl_800F73D4
    lwz r3, 0x4(r30)
    li r0, 0x0
    add r30, r30, r3
    stw r0, 0x50(r29)
    addi r30, r30, 0x4
    b lbl_800F7630
lbl_800F73D4:
    addi r30, r30, 0x8
    b lbl_800F7630
    lwz r0, 0x68(r29)
    cmpwi r0, 0x0
    bge lbl_800F7400
    lwz r3, 0x4(r30)
    li r0, 0x0
    add r30, r30, r3
    stw r0, 0x50(r29)
    addi r30, r30, 0x4
    b lbl_800F7630
lbl_800F7400:
    addi r30, r30, 0x8
    b lbl_800F7630
    lwz r0, 0x68(r29)
    cmpwi r0, 0x0
    blt lbl_800F742C
    lwz r3, 0x4(r30)
    li r0, 0x0
    add r30, r30, r3
    stw r0, 0x50(r29)
    addi r30, r30, 0x4
    b lbl_800F7630
lbl_800F742C:
    addi r30, r30, 0x8
    b lbl_800F7630
    lwz r3, 0x58(r29)
    cmpwi r3, 0x0
    bge lbl_800F7450
    lwz r0, 0x4(r30)
    add r30, r30, r0
    addi r30, r30, 0x4
    b lbl_800F7630
lbl_800F7450:
    subi r0, r3, 0x1
    stw r0, 0x58(r29)
    lwz r0, 0x58(r29)
    cmpwi r0, 0x0
    beq lbl_800F7474
    lwz r0, 0x4(r30)
    add r30, r30, r0
    addi r30, r30, 0x4
    b lbl_800F7630
lbl_800F7474:
    addi r30, r30, 0x8
    b lbl_800F7630
    mr r3, r29
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r30, r3, 0x4
    lwz r5, 0x0(r3)
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    blt lbl_800F74BC
    cmpw r0, r5
    bge lbl_800F74BC
    slwi r0, r0, 2
    add r3, r30, r0
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_800F74C8
lbl_800F74BC:
    slwi r0, r5, 2
    add r30, r30, r0
    b lbl_800F7630
lbl_800F74C8:
    add r30, r3, r0
    b lbl_800F7630
    lwz r25, 0x4(r30)
    addi r30, r30, 0x8
    bl HSD_Rand
    clrlwi r0, r3, 16
    mullw r0, r25, r0
    srawi r0, r0, 16
    addze r0, r0
    slwi r0, r0, 2
    add r3, r30, r0
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_800F750C
    slwi r0, r25, 2
    add r30, r30, r0
    b lbl_800F7630
lbl_800F750C:
    add r30, r3, r0
    b lbl_800F7630
    mr r3, r29
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r0, 0x0(r3)
    lwz r25, 0x0(r4)
    extrwi r30, r0, 8, 8
    clrlwi r31, r0, 24
    cmpwi r25, 0x0
    bge lbl_800F754C
    lwz r26, 0x54(r28)
    li r25, 0x0
    b lbl_800F7550
lbl_800F754C:
    addi r26, r25, 0x1
lbl_800F7550:
    slwi r0, r25, 2
    lis r3, fn_80064C0C@ha
    add r27, r28, r0
    addi r28, r3, fn_80064C0C@l
    b lbl_800F7588
lbl_800F7564:
    lwz r3, 0x34(r27)
    mr r4, r28
    mr r5, r30
    mr r6, r31
    lwz r3, 0x4(r3)
    lwz r3, 0x30(r3)
    bl fn_801D8520
    addi r27, r27, 0x4
    addi r25, r25, 0x1
lbl_800F7588:
    cmpw r25, r26
    blt lbl_800F7564
    addi r30, r29, 0x4
    b lbl_800F7630
    mr r3, r29
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r3, 0xc(r1)
    li r0, 0x0
    lwz r30, 0x0(r3)
    stw r0, 0x50(r29)
    b lbl_800F7630
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 25, 27
    beq lbl_800F75D4
    li r0, 0x1
    stw r0, 0x6c(r29)
    stw r0, 0x68(r29)
    b lbl_800F75E0
lbl_800F75D4:
    li r0, 0x0
    stw r0, 0x6c(r29)
    stw r0, 0x68(r29)
lbl_800F75E0:
    addi r30, r30, 0x4
    b lbl_800F7630
    lwz r0, 0x4(r30)
    slwi r0, r0, 2
    add r3, r28, r0
    lwz r3, 0x10(r3)
    lwz r0, 0x60(r3)
    cmplwi r0, 0x0
    beq lbl_800F7614
    li r0, 0x1
    li r30, 0x0
    stw r0, 0x70(r29)
    b lbl_800F7630
lbl_800F7614:
    addi r30, r30, 0x8
    b lbl_800F7630
    li r0, 0x0
    li r30, 0x0
    stw r0, 0x60(r29)
    stw r0, 0x74(r29)
    stw r0, 0x50(r29)
lbl_800F7630:
    mr r3, r30
lbl_800F7634:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r6
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r0, 0x0(r6)
    extrwi r0, r0, 8, 16
    cmpwi r0, 0x20
    bge lbl_800F769C
    slwi r0, r0, 2
    add r0, r28, r0
    stw r0, 0x0(r29)
    lwz r0, 0x0(r31)
    clrlwi r0, r0, 24
    b lbl_800F7788
lbl_800F769C:
    cmpwi r0, 0x29
    bge lbl_800F76B8
    mr r3, r0
    bl EFT_REG_GP__FiPPUi
    lwz r0, 0x0(r31)
    clrlwi r0, r0, 24
    b lbl_800F7788
lbl_800F76B8:
    cmpwi r0, 0x2a
    bne lbl_800F76D4
    addi r0, r31, 0x4
    stw r0, 0x0(r29)
    lwzu r0, 0x8(r31)
    srwi r0, r0, 24
    b lbl_800F7788
lbl_800F76D4:
    cmpwi r0, 0x2b
    bne lbl_800F7758
    lwz r0, 0x8(r31)
    cmplwi r0, 0x20
    bge lbl_800F7704
    slwi r0, r0, 2
    lwz r3, 0x4(r31)
    lwzx r0, r28, r0
    addi r31, r31, 0xc
    add r0, r3, r0
    stw r0, 0x0(r29)
    b lbl_800F774C
lbl_800F7704:
    cmplwi r0, 0x29
    bge lbl_800F772C
    mr r3, r0
    bl EFT_REG_GP__FiPPUi
    lwz r3, 0x4(r31)
    addi r31, r31, 0xc
    lwz r0, 0x0(r29)
    add r0, r3, r0
    stw r0, 0x0(r29)
    b lbl_800F774C
lbl_800F772C:
    addi r5, r31, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x0(r29)
    lwz r5, 0x4(r31)
    mr r31, r3
    lwz r0, 0x0(r4)
    add r0, r5, r0
    stw r0, 0x0(r29)
lbl_800F774C:
    lwz r0, 0x0(r31)
    srwi r0, r0, 24
    b lbl_800F7788
lbl_800F7758:
    cmpwi r0, 0x2c
    bne lbl_800F7788
    lfd f1, lbl_8027A070(r2)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x4(r31)
    addi r3, r3, lbl_8022342C@l
    fmul f0, f1, f0
    frsp f0, f0
    stfsu f0, 0x780(r3)
    stw r3, 0x0(r29)
    lwzu r0, 0x8(r31)
    srwi r0, r0, 24
lbl_800F7788:
    cmpwi r0, 0x20
    bge lbl_800F77A4
    slwi r0, r0, 2
    addi r31, r31, 0x4
    add r0, r28, r0
    stw r0, 0x0(r30)
    b lbl_800F788C
lbl_800F77A4:
    cmpwi r0, 0x29
    bge lbl_800F77C0
    mr r3, r0
    mr r4, r30
    bl EFT_REG_GP__FiPPUi
    addi r31, r31, 0x4
    b lbl_800F788C
lbl_800F77C0:
    cmpwi r0, 0x2a
    bne lbl_800F77D8
    addi r0, r31, 0x4
    addi r31, r31, 0x8
    stw r0, 0x0(r30)
    b lbl_800F788C
lbl_800F77D8:
    cmpwi r0, 0x2b
    bne lbl_800F7860
    lwz r3, 0x8(r31)
    cmplwi r3, 0x20
    bge lbl_800F7808
    slwi r0, r3, 2
    lwz r3, 0x4(r31)
    lwzx r0, r28, r0
    addi r31, r31, 0xc
    add r0, r3, r0
    stw r0, 0x0(r30)
    b lbl_800F788C
lbl_800F7808:
    cmplwi r3, 0x29
    bge lbl_800F7830
    mr r4, r30
    bl EFT_REG_GP__FiPPUi
    lwz r3, 0x4(r31)
    addi r31, r31, 0xc
    lwz r0, 0x0(r30)
    add r0, r3, r0
    stw r0, 0x0(r30)
    b lbl_800F788C
lbl_800F7830:
    mr r29, r31
    mr r3, r28
    mr r4, r30
    addi r5, r31, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x0(r30)
    mr r31, r3
    lwz r5, 0x4(r29)
    lwz r0, 0x0(r4)
    add r0, r5, r0
    stw r0, 0x0(r30)
    b lbl_800F788C
lbl_800F7860:
    cmpwi r0, 0x2c
    bne lbl_800F788C
    lfs f0, 0x4(r31)
    lis r3, lbl_8022342C@ha
    lfd f1, lbl_8027A070(r2)
    addi r3, r3, lbl_8022342C@l
    addi r31, r31, 0x8
    fmul f0, f1, f0
    frsp f0, f0
    stfsu f0, 0x784(r3)
    stw r3, 0x0(r30)
lbl_800F788C:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    clrlwi r0, r0, 24
    cmpwi r0, 0x20
    bge lbl_800F78F0
    slwi r0, r0, 2
    addi r31, r31, 0x4
    add r0, r3, r0
    stw r0, 0x0(r30)
    b lbl_800F79C8
lbl_800F78F0:
    cmpwi r0, 0x29
    bge lbl_800F7908
    mr r3, r0
    bl EFT_REG_GP__FiPPUi
    addi r31, r31, 0x4
    b lbl_800F79C8
lbl_800F7908:
    cmpwi r0, 0x2a
    bne lbl_800F7920
    addi r0, r31, 0x4
    addi r31, r31, 0x8
    stw r0, 0x0(r30)
    b lbl_800F79C8
lbl_800F7920:
    cmpwi r0, 0x2b
    bne lbl_800F799C
    lwz r0, 0x8(r31)
    cmplwi r0, 0x20
    bge lbl_800F7950
    slwi r0, r0, 2
    lwz r4, 0x4(r31)
    lwzx r0, r3, r0
    addi r31, r31, 0xc
    add r0, r4, r0
    stw r0, 0x0(r30)
    b lbl_800F79C8
lbl_800F7950:
    cmplwi r0, 0x29
    bge lbl_800F7978
    mr r3, r0
    bl EFT_REG_GP__FiPPUi
    lwz r3, 0x4(r31)
    addi r31, r31, 0xc
    lwz r0, 0x0(r30)
    add r0, r3, r0
    stw r0, 0x0(r30)
    b lbl_800F79C8
lbl_800F7978:
    addi r5, r31, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x0(r30)
    lwz r5, 0x4(r31)
    mr r31, r3
    lwz r0, 0x0(r4)
    add r0, r5, r0
    stw r0, 0x0(r30)
    b lbl_800F79C8
lbl_800F799C:
    cmpwi r0, 0x2c
    bne lbl_800F79C8
    lfs f0, 0x4(r31)
    lis r3, lbl_8022342C@ha
    lfd f1, lbl_8027A070(r2)
    addi r3, r3, lbl_8022342C@l
    addi r31, r31, 0x8
    fmul f0, f1, f0
    frsp f0, f0
    stfsu f0, 0x780(r3)
    stw r3, 0x0(r30)
lbl_800F79C8:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void EFT_REG_GP__FiPPUi() {
    nofralloc
    subi r0, r3, 0x21
    cmplwi r0, 0x7
    bgtlr
    lis r3, jumptable_80213250@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213250@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_8022342C@ha
    addi r0, r3, lbl_8022342C@l
    stw r0, 0x0(r4)
    blr
    lis r3, lbl_80222EB0@ha
    addi r0, r3, lbl_80222EB0@l
    stw r0, 0x0(r4)
    blr
    lis r3, lbl_80222E70@ha
    addi r0, r3, lbl_80222E70@l
    stw r0, 0x0(r4)
    blr
    lis r3, lbl_802231A8@ha
    addi r0, r3, lbl_802231A8@l
    stw r0, 0x0(r4)
    blr
    lis r3, lbl_802231E8@ha
    addi r0, r3, lbl_802231E8@l
    stw r0, 0x0(r4)
    blr
    lis r3, lbl_802233A8@ha
    addi r0, r3, lbl_802233A8@l
    stw r0, 0x0(r4)
    blr
    lis r3, lbl_80222FB0@ha
    addi r0, r3, lbl_80222FB0@l
    stw r0, 0x0(r4)
    blr
    lis r3, lbl_802261D8@ha
    addi r0, r3, lbl_802261D8@l
    stw r0, 0x0(r4)
    blr
}

#else
/* RKO (10/10/26 16:21) — T5.60: C del port de eft_scmd.c, escrito desde el asm de GNT4 (sin fuente ni referencia).
 * Comandos de la VM de efectos (EFT_SEQ_Exec, code_800f7a88.c): la tabla lbl_80212C40 los llama por el byte alto de la
 * palabra en pc con (T, bloque de registros, pc) y cada uno devuelve el pc siguiente, o NULL = esperar (EFT_SEQ_Exec
 * solo guarda el pc en +0x60 cuando no es NULL). El subopcode va en el byte 2 de la palabra; un subopcode fuera de la
 * tabla de salto devuelve el mismo pc (como el asm: la VM se quedaría en él).
 *  - Bloque de registros (0x80 B, 32 registros): +0x50 inicio del bucle en curso (0 = fuera), +0x54 vueltas que quedan,
 *    +0x58 contador, +0x5C pc de reanudación por mensaje, +0x60 pc, +0x68 resultado (r26), +0x6C resultado 2, +0x70
 *    espera, +0x74 pc de cada frame, +0x78 mensaje esperado, +0x7C pc de fin.
 *  - Operandos (EFT_REG_CMD1/CMD2; descriptor de 8 bits): 0x00-0x1F registro n del bloque; 0x21-0x28 estructuras del
 *    juego (EFT_REG_GP; 0x20 no escribe nada); 0x2A inmediato en la palabra siguiente; 0x2B [x + imm32] con imm en la
 *    palabra siguiente y x en la otra: palabra < 0x20 = registro, < 0x29 = estructura (su dirección), si no, otro
 *    operando (byte bajo) cuyo valor se lee; 0x2C float × 0.1 en GameState+0x780 (+0x784 el segundo operando).
 *    CMD1 lee el descriptor del byte bajo de la palabra; CMD2, el primero del byte 1 y el segundo del byte bajo (o, si
 *    el primero lleva palabras de extensión, del byte alto de la palabra que sigue). Los nombres del mapa de CMD1/CMD2
 *    llevan un _EFTSEQ_T* de más: el asm recibe (bloque, salida, pc).
 *  - Los operandos son direcciones de consola (punteros del host por el mapeo en identidad): las que salen de
 *    [x + imm] se calculan en u32 como el asm y se convierten sin comprobar la ventana; se comprueba al leerlas (DP).
 *  - Un operando cuyo descriptor no escribe nada (0x20, 0x29, ≥ 0x2D) deja en el asm la palabra que hubiera en su hueco
 *    de la pila del comando (basura del llamante): en C los operandos empiezan en NULL (pauta de T5.49). */
#include "game/game.h"
#include "game/gobj.h"
#include "game/slib.h"
#include "game/tsk.h"
#include "guest/ppcfp.h"
#include "guest/ppcint.h"
#include <math.h>
#include <string.h>

/* RKO (10/10/26 17:30) — T5.60: -Warray-bounds de GCC en W32(TBLK(t, i), …) (DP de una palabra que puede ser 0): falso
 * positivo, como en chr_phys.c (T5.32) */
#pragma GCC diagnostic ignored "-Warray-bounds"

#define EFT_REG_CMD1 EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
#define EFT_REG_CMD2 EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
#define EFT_REG_GP EFT_REG_GP__FiPPUi
#define EFT_CmdSEQ0 EFT_CmdSEQ0__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi
#define EFT_CmdSEQ1 EFT_CmdSEQ1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi
#define EFT_CmdTSK EFT_CmdTSK__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi
#define EFT_CmdI EFT_CmdI__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi
#define EFT_CmdIS EFT_CmdIS__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi
#define EFT_CmdIC EFT_CmdIC__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi
#define EFT_CmdF EFT_CmdF__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi
#define EFT_CmdP EFT_CmdP__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi
#define EFT_CmdV EFT_CmdV__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi
#define EFT_CmdM EFT_CmdM__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi

extern u8 lbl_80222EB0[];
extern u8 lbl_80222E70[];
extern u8 lbl_802231A8[];
extern u8 lbl_802231E8[];
extern gu32 lbl_80212C40[];     /* .data: manejadores de la VM de efectos por byte alto del opcode (19 entradas) */
extern const gf64 lbl_8027A058; /* 4503601774854144.0 (0x4330000080000000: int con signo → float) */
extern const gf64 lbl_8027A060; /* 4503599627370496.0 (0x4330000000000000: int sin signo → float) */
extern const gf64 lbl_8027A070; /* 0.1 (operando 0x2C) */

extern gu32 lbl_8027703C;       /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000 entradas) */
extern const gf32 lbl_8027A040; /* 360/65536 (ángulo de MATH_atan2 → grados) */
extern const gf32 lbl_8027A048; /* 65536/360 (grados → ángulo) */
extern const gf32 lbl_8027A04C; /* π/180 */
extern const gf32 lbl_8027A044; /* 0.0 */
extern const gf32 lbl_8027A068; /* 1.0 */
extern const gf32 lbl_8027A06C; /* 1e-5 (EFT_CmdV 09: vector nulo) */
extern const gf32 lbl_8027A088; /* 65536.0 */
extern const gf32 lbl_8027A0A0; /* -1.0 */
extern const gf32 lbl_8027A0A8; /* 360.0 */
extern const gf32 lbl_8027A0AC; /* 2.0 */
extern const gf32 lbl_8027A0B0; /* 0.5 */
extern const gf32 lbl_8027A0B4; /* 1e-4 (margen de la comparación de floats) */
extern const u8 lbl_8027A0B8[]; /* "MTX \n" */
extern const u8 lbl_802029C0[]; /* "    { %8f %8f %8f %8f }\n" */

u32 HSD_Rand(void);
s32 MATH_atan2(f32 y, f32 x);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_80064C0C(void* gobj, int pass);
void* fn_8001D71C(s32 i);
void fn_8000E608(s32 x, s32 y);
void GXSetZMode(u8 enable, int func, u8 update);
void GLIB_DPrintf(char* fmt, ...);
f32 PSVECMag(const void* v);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXIdentity(f32* m);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXTranspose(const f32* src, f32* xpose);   /* sin C del port */
void MATH_sph2cart(f32* out, f32* in);
void MATH_vec_euler_rotation(f32* out, f32* in);
void MATH_vec_reflect(f32* v, f32* n, f32 k);      /* sin C del port (math.c) */
void MATH_yaw_pitch_roll(f32* out, f32* in);       /* sin C del port (math.c) */
/* code_8010a6ac.c, sin C del port */
void fn_8010FB5C(f32* m, s32 n, f32* v);
void fn_8010FDEC(f32* m, f32* v);
void fn_80110214(f32* out, s32 a, s32 b);
void fn_80110274(f32* out, s32 a, s32 b);
/* code_800f7a88.c */
void* EFT_SeqTskSet(void* model, void* data, s32 n1, s32 n2, s32 prio);
void* EFT_SeqTskSetMem(void* data, s32 n1, s32 n2, s32 prio);
s32 EFT_MdlSetSeqTsk(void* eft, void* model, u32 i);

/* funciones de la TU */
unsigned int* EFT_REG_CMD1(void* reg, unsigned int** a, unsigned int* pc);
unsigned int* EFT_REG_CMD2(void* reg, unsigned int** a, unsigned int** b, unsigned int* pc);
void EFT_REG_GP(int n, unsigned int** a);
u32* EFT_CmdSEQ0(void* t, void* reg, u32* pc);
u32* EFT_CmdSEQ1(void* t, void* reg, u32* pc);
u32* EFT_CmdTSK(void* t, void* reg, u32* pc);
u32* EFT_CmdI(void* t, void* reg, u32* pc);
u32* EFT_CmdIS(void* t, void* reg, u32* pc);
u32* EFT_CmdIC(void* t, void* reg, u32* pc);
u32* EFT_CmdF(void* t, void* reg, u32* pc);
u32* EFT_CmdP(void* t, void* reg, u32* pc);
u32* EFT_CmdV(void* t, void* reg, u32* pc);
u32* EFT_CmdM(void* t, void* reg, u32* pc);

#define W32(p, o)  (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o)  (((gs32*)((u8*)(p) + (o)))->v)
#define F32(p, o)  (((gf32*)((u8*)(p) + (o)))->v)
#define PTR(p, o)  DP(u8, W32(p, o))
/* palabra n del script en pc (big-endian) */
#define PCW(pc, n) (((gu32*)(pc))[n].v)
/* dirección de consola u32 → puntero sin comprobar la ventana (direcciones que el script calcula) */
#define RAWP(v)    GP_RAW(u32, (u32)(v))
/* valor en la dirección de un operando: palabra, media palabra con signo, byte, float (comprueba la ventana) */
#define OPW(p)     (DP(gu32, GA_RAW(p))->v)
#define OPH(p)     (DP(gs16, GA_RAW(p))->v)
#define OPB(p)     (*DP(u8, GA_RAW(p)))
#define OPF(p)     (DP(gf32, GA_RAW(p))->v)

/* manejador de un opcode de la VM de efectos (firma de EFT_SEQ_Exec) */
typedef u32* (*EftCmd)(void* t, void* reg, u32* pc);

/* un paso de la VM dentro de un comando (bucle 0x00/06): el manejador del byte alto (rlwinm 10,22,29 + lwzx) */
static u32* eft_cmd(void* t, void* reg, u32* pc) {
    return GFNCALL(EftCmd, lbl_80212C40[PCW(pc, 0) >> 24].v)(t, reg, pc);
}

/* operando [x + imm]: imm en pc[1], x según la palabra pc[2] (registro, estructura o un operando anidado) */
static u32* eft_reg_off(void* reg, unsigned int** a, u32* pc) {
    u32 w = PCW(pc, 2);
    u32* np;

    if (w < 0x20) {
        *a = RAWP(PCW(pc, 1) + W32(reg, w * 4));
        return pc + 3;
    }
    if (w < 0x29) {
        EFT_REG_GP(w, a);
        *a = RAWP(PCW(pc, 1) + GA_RAW(*a));
        return pc + 3;
    }
    np = EFT_REG_CMD1(reg, a, pc + 2);
    *a = RAWP(PCW(pc, 1) + OPW(*a));
    return np;
}

/* operando 0x2C: float del script × 0.1 (fmul en doble + frsp) en GameState+off */
static void eft_reg_f01(unsigned int** a, u32* pc, u32 off) {
    F32(&lbl_8022342C, off) = PPC_FRSP(lbl_8027A070.v * (f64)((gf32*)(pc + 1))->v);
    *a = (u32*)((u8*)&lbl_8022342C + off);
}

/* Dos operandos: el primero con el descriptor del byte 1 de pc[0] y el segundo con el del byte bajo, o con el del byte
 * alto de la palabra que sigue a las extensiones del primero. Un primer descriptor 0x29 o ≥ 0x2D no toca nada y hace de
 * segundo descriptor (tampoco toca nada). Devuelve el pc tras los dos. */
unsigned int* EFT_REG_CMD2(void* reg, unsigned int** a, unsigned int** b, unsigned int* pc) {
    u32 d = (PCW(pc, 0) >> 8) & 0xFF;

    if ((s32)d < 0x20) {
        *a = (u32*)((u8*)reg + d * 4);
        d = PCW(pc, 0) & 0xFF;
    } else if ((s32)d < 0x29) {
        EFT_REG_GP(d, a);
        d = PCW(pc, 0) & 0xFF;
    } else if (d == 0x2A) {
        *a = pc + 1;
        pc += 2;
        d = PCW(pc, 0) >> 24;
    } else if (d == 0x2B) {
        pc = eft_reg_off(reg, a, pc);
        d = PCW(pc, 0) >> 24;
    } else if (d == 0x2C) {
        eft_reg_f01(a, pc, 0x780);
        pc += 2;
        d = PCW(pc, 0) >> 24;
    }

    if ((s32)d < 0x20) {
        *b = (u32*)((u8*)reg + d * 4);
        pc += 1;
    } else if ((s32)d < 0x29) {
        EFT_REG_GP(d, b);
        pc += 1;
    } else if (d == 0x2A) {
        *b = pc + 1;
        pc += 2;
    } else if (d == 0x2B) {
        pc = eft_reg_off(reg, b, pc);
    } else if (d == 0x2C) {
        eft_reg_f01(b, pc, 0x784);
        pc += 2;
    }
    return pc;
}

/* Un operando con el descriptor del byte bajo de pc[0]; devuelve el pc siguiente (descriptor 0x29 o ≥ 0x2D: el mismo) */
unsigned int* EFT_REG_CMD1(void* reg, unsigned int** a, unsigned int* pc) {
    u32 d = PCW(pc, 0) & 0xFF;

    if ((s32)d < 0x20) {
        *a = (u32*)((u8*)reg + d * 4);
        pc += 1;
    } else if ((s32)d < 0x29) {
        EFT_REG_GP(d, a);
        pc += 1;
    } else if (d == 0x2A) {
        *a = pc + 1;
        pc += 2;
    } else if (d == 0x2B) {
        pc = eft_reg_off(reg, a, pc);
    } else if (d == 0x2C) {
        eft_reg_f01(a, pc, 0x780);
        pc += 2;
    }
    return pc;
}

/* Estructuras del juego como operando (0x21-0x28); fuera de ese rango no escribe nada (0x20 incluido) */
void EFT_REG_GP(int n, unsigned int** a) {
    switch (n - 0x21) {
    case 0:
        *a = (u32*)&lbl_8022342C;
        break;
    case 1:
        *a = (u32*)lbl_80222EB0;
        break;
    case 2:
        *a = (u32*)lbl_80222E70;
        break;
    case 3:
        *a = (u32*)lbl_802231A8;
        break;
    case 4:
        *a = (u32*)lbl_802231E8;
        break;
    case 5:
        *a = (u32*)&lbl_802233A8;
        break;
    case 6:
        *a = (u32*)&lbl_80222FB0;
        break;
    case 7:
        *a = (u32*)&lbl_802261D8;
        break;
    }
}

/* 0x07: punteros. 00 solo decodifica el operando; 01 a = b (y r26); 02 a = dirección de b; 03 a = pc + desplazamiento
 * relativo (palabra tras el operando) */
u32* EFT_CmdP(void* t, void* reg, u32* pc) {
    u32* a = NULL;
    u32* b = NULL;
    u32 v;

    (void)t;

    switch ((PCW(pc, 0) >> 16) & 0xFF) {
    case 0:
        pc = EFT_REG_CMD1(reg, &a, pc);
        break;
    case 1:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 2:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        OPW(a) = GA_RAW(b);
        break;
    case 3:
        pc = EFT_REG_CMD1(reg, &a, pc);
        OPW(a) = GA_RAW(pc) + PCW(pc, 0);
        pc += 1;
        break;
    }
    return pc;
}

/* int (s32/u32 en coma flotante) → float con la constante 0x4330… de MWCC: fsubs (redondeo a simple) */
static inline f32 eft_u2f(u32 v) { return PPC_FRSP((f64)v); }
static inline f32 eft_s2f(s32 v) { return PPC_FRSP((f64)v); }

/* 0x03: enteros de 32 bits; casi todos dejan el resultado en a y en r26 (+0x68). 02/03 solo comparan (r26 = a - b,
 * a & b); 04 a = (float)b sin signo y r26 = (int)a; 09/0x13 división y resto sin signo; 0x0A/0x0B desplazamientos;
 * 0x11 a = b ≤ a ≤ c (sin signo); 0x12 a = b + (c - b)·rand16 / 0x10000; 0x14 media palabra (r26 con signo); 0x15
 * salto relativo si a == 0 (y fuera del bucle: +0x50 = 0). */
u32* EFT_CmdI(void* t, void* reg, u32* pc) {
    u32* a = NULL;
    u32* b = NULL;
    u32* c = NULL;
    u32 v, lo, hi;
    f32 f;

    (void)t;

    switch ((PCW(pc, 0) >> 16) & 0xFF) {
    case 0x00:
        pc = EFT_REG_CMD1(reg, &a, pc);
        break;
    case 0x01:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x02:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        W32(reg, 0x68) = OPW(a) - OPW(b);
        break;
    case 0x03:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        W32(reg, 0x68) = OPW(a) & OPW(b);
        break;
    case 0x04:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        f = eft_u2f(OPW(b));
        OPF(a) = f;
        S32(reg, 0x68) = PPC_FCTIWZ(f);
        break;
    case 0x05:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(a) & ~OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x06:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(a) + OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x07:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(a) - OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x08:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(a) * OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x09:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = PPC_DIVWU(OPW(a), OPW(b));
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x0A:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = PPC_SLW(OPW(a), OPW(b));
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x0B:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = PPC_SRW(OPW(a), OPW(b));
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x0C:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(a) & OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x0D:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(a) | OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x0E:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(a) ^ OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x0F:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = ~OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x10:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = -OPW(b);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x11:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        v = OPW(a);
        lo = OPW(b);
        if (v < lo) {
            v = lo;
        } else {
            hi = OPW(c);
            if (v > hi) v = hi;
        }
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x12:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        lo = OPW(b);
        v = HSD_Rand() & 0xFFFF;
        v = lo + (((OPW(c) - lo) * v) >> 16);
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x13:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(a);
        lo = OPW(b);
        v = v - PPC_DIVWU(v, lo) * lo;
        OPW(a) = v;
        W32(reg, 0x68) = v;
        break;
    case 0x14:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPW(b);
        OPH(a) = (s16)v;
        S32(reg, 0x68) = (s16)v;
        break;
    case 0x15:
        pc = EFT_REG_CMD1(reg, &a, pc);
        if (OPW(a) == 0) {
            v = PCW(pc, 0);
            W32(reg, 0x50) = 0;
            pc = RAWP(GA_RAW(pc) + v);
        } else {
            pc += 1;
        }
        break;
    }
    return pc;
}

/* fadds/fsubs/fdivs con el NaN de Gekko: el de frA, si no el de frB (silenciados), y si no el NaN por defecto positivo
 * (x86 da 0xFFC00000 y puede conmutar los operandos de addss) */
static f32 eft_fnan(f32 a, f32 b) {
    u32 u;
    f32 r;

    if (isnan(a)) r = a;
    else if (isnan(b)) r = b;
    else {
        u = 0x7FC00000u;
        memcpy(&r, &u, 4);
        return r;
    }
    memcpy(&u, &r, 4);
    u |= 0x00400000u;
    memcpy(&r, &u, 4);
    return r;
}
static inline f32 eft_fadds(f32 a, f32 b) {
    f32 r = a + b;
    return isnan(r) ? eft_fnan(a, b) : r;
}
static inline f32 eft_fsubs(f32 a, f32 b) {
    f32 r = a - b;
    return isnan(r) ? eft_fnan(a, b) : r;
}
static inline f32 eft_fdivs(f32 a, f32 b) {
    f32 r = a / b;
    return isnan(r) ? eft_fnan(a, b) : r;
}

/* palabra en una dirección de consola calculada en u32 (índices del script: sin aritmética de punteros del host) */
#define AW(addr)   (DP(gu32, (u32)(addr))->v)
/* bloque de registros i de T (T+0x10 + 4·i) */
#define TBLK(t, i) DP(u8, AW(GA_RAW(t) + 0x10 + (u32)(i) * 4))

/* GObj de la copia del modelo de la pila i de T (T+0x34 + 4·i → +0x4 copia → +0x30) */
static HSD_GObj* eft_copy_gobj(void* t, s32 i) {
    return DP(HSD_GObj, W32(PTR(DP(u8, AW(GA_RAW(t) + 0x34 + (u32)i * 4)), 0x4), 0x30));
}

/* 0x04: como EFT_CmdI pero con medias palabras con signo (lha/sth; r26 extendido): 09 divw, 0x0B sraw, 0x11 límites
 * con signo, 0x12 aleatorio con la división con signo de MWCC (srawi + addze), 0x13 a (32 bits) = b extendido. Sin el
 * salto de 0x15. */
u32* EFT_CmdIS(void* t, void* reg, u32* pc) {
    u32* a = NULL;
    u32* b = NULL;
    u32* c = NULL;
    s32 v, lo;
    f32 f;

    (void)t;
    switch ((PCW(pc, 0) >> 16) & 0xFF) {
    case 0x00:
        pc = EFT_REG_CMD1(reg, &a, pc);
        return pc;
    case 0x01:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPH(b);
        OPH(a) = (s16)v;
        S32(reg, 0x68) = v;
        return pc;
    case 0x02:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        S32(reg, 0x68) = OPH(a) - OPH(b);
        return pc;
    case 0x03:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        S32(reg, 0x68) = OPH(a) & OPH(b);
        return pc;
    case 0x04:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        f = eft_s2f(OPH(b));
        OPF(a) = f;
        S32(reg, 0x68) = PPC_FCTIWZ(f);
        return pc;
    case 0x05:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPH(a) & ~OPH(b);
        break;
    case 0x06:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPH(a) + OPH(b);
        break;
    case 0x07:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPH(a) - OPH(b);
        break;
    case 0x08:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPH(a) * OPH(b);
        break;
    case 0x09:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = PPC_DIVW(OPH(a), OPH(b));
        break;
    case 0x0A:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = (s32)PPC_SLW(OPH(a), OPH(b));
        break;
    case 0x0B:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = PPC_SRAW(OPH(a), OPH(b));
        break;
    case 0x0C:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPH(a) & OPH(b);
        break;
    case 0x0D:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPH(a) | OPH(b);
        break;
    case 0x0E:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPH(a) ^ OPH(b);
        break;
    case 0x0F:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = ~OPH(b);
        break;
    case 0x10:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = -OPH(b);
        break;
    case 0x11:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        v = OPH(a);
        lo = OPH(b);
        if (v < lo) {
            v = lo;
        } else {
            lo = OPH(c);
            if (v > lo) v = lo;
        }
        break;
    case 0x12:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        lo = OPH(b);
        v = HSD_Rand() & 0xFFFF;
        v = lo + (s32)((u32)(OPH(c) - lo) * (u32)v) / 0x10000;
        break;
    case 0x13:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPH(b);
        OPW(a) = v;
        S32(reg, 0x68) = v;
        return pc;
    default:
        return pc;
    }
    OPH(a) = (s16)v;
    S32(reg, 0x68) = (s16)v;
    return pc;
}

/* 0x05: bytes con signo (lbz + extsb; stb): copiar, comparar (02 resta, 03 and), 04 a = (float)b, y and-not, and, or,
 * xor, not y neg con r26 extendido */
u32* EFT_CmdIC(void* t, void* reg, u32* pc) {
    u32* a = NULL;
    u32* b = NULL;
    u32 v;
    f32 f;

    (void)t;
    switch ((PCW(pc, 0) >> 16) & 0xFF) {
    case 0x00:
        pc = EFT_REG_CMD1(reg, &a, pc);
        return pc;
    case 0x01:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPB(b);
        break;
    case 0x02:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        S32(reg, 0x68) = (s8)OPB(a) - (s8)OPB(b);
        return pc;
    case 0x03:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        S32(reg, 0x68) = (s8)OPB(a) & (s8)OPB(b);
        return pc;
    case 0x04:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        f = eft_s2f((s8)OPB(b));
        OPF(a) = f;
        S32(reg, 0x68) = PPC_FCTIWZ(f);
        return pc;
    case 0x05:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPB(a) & ~(u32)OPB(b);
        break;
    case 0x06:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPB(a) & OPB(b);
        break;
    case 0x07:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPB(a) | OPB(b);
        break;
    case 0x08:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = OPB(a) ^ OPB(b);
        break;
    case 0x09:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = ~(u32)OPB(b);
        break;
    case 0x0A:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        v = -(u32)OPB(b);
        break;
    default:
        return pc;
    }
    OPB(a) = (u8)v;
    S32(reg, 0x68) = (s8)v;
    return pc;
}

/* 0x06: floats. 01 a = b (r26 = (int)b); 02 compara con margen 1e-4 (r26 = 1, -1 o 0; NaN → 0); 03-06 a = b op c;
 * 07 a = -b; 08 a = b ≤ a ≤ c (con NaN se queda a); 09 a = b + (c - b)·rand32/65536 (rand con signo); 0x0A a = b·(p0/p1)
 * + p2 con tres floats del script (fmadds); 0x0B a = atan2(b, c) en grados; 0x0C/0x0D seno/coseno de la tabla de
 * MATH (b en grados, 0x4000 por vuelta, redondeado: +2 y >> 2); 0x0E a (entero) = (int)b; 0x0F grados → radianes. */
u32* EFT_CmdF(void* t, void* reg, u32* pc) {
    u32* a = NULL;
    u32* b = NULL;
    u32* c = NULL;
    f32 fa, fb, fc, x;
    s32 i;

    (void)t;
    switch ((PCW(pc, 0) >> 16) & 0xFF) {
    case 0x00:
        pc = EFT_REG_CMD1(reg, &a, pc);
        break;
    case 0x01:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        fb = OPF(b);
        OPF(a) = fb;
        S32(reg, 0x68) = PPC_FCTIWZ(fb);
        break;
    case 0x02:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        fa = OPF(a);
        fb = OPF(b);
        if ((f32)(fa - fb) > lbl_8027A0B4.v) {
            S32(reg, 0x68) = 1;
        } else if ((f32)(fb - fa) > lbl_8027A0B4.v) {
            S32(reg, 0x68) = -1;
        } else {
            S32(reg, 0x68) = 0;
        }
        break;
    case 0x03:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        OPF(a) = eft_fadds(OPF(b), OPF(c));
        break;
    case 0x04:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        OPF(a) = eft_fsubs(OPF(b), OPF(c));
        break;
    case 0x05:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        OPF(a) = PPC_FMULS(OPF(b), OPF(c));
        break;
    case 0x06:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        OPF(a) = eft_fdivs(OPF(b), OPF(c));
        break;
    case 0x07:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        OPW(a) = OPW(b) ^ 0x80000000u; /* fneg: también cambia el signo de un NaN */
        break;
    case 0x08:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        fa = OPF(a);
        fb = OPF(b);
        if (!(fa < fb)) { /* bge: también con NaN */
            fb = OPF(c);
            if (!(fa > fb)) fb = fa; /* ble: también con NaN */
        }
        OPF(a) = fb;
        break;
    case 0x09:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        fb = OPF(b);
        i = (s32)HSD_Rand();
        fc = OPF(c);
        x = eft_fdivs(PPC_FMULS(eft_fsubs(fc, fb), eft_s2f(i)), lbl_8027A088.v);
        OPF(a) = eft_fadds(fb, x);
        break;
    case 0x0A:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        x = eft_fdivs(((gf32*)pc)[0].v, ((gf32*)pc)[1].v);
        OPF(a) = PPC_FMADDS(OPF(b), x, ((gf32*)pc)[2].v);
        pc += 3;
        break;
    case 0x0B:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        i = MATH_atan2(OPF(b), OPF(c));
        OPF(a) = PPC_FMULS(lbl_8027A040.v, eft_s2f(i));
        break;
    case 0x0C:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        i = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, OPF(b)));
        OPF(a) = F32(DP(u8, lbl_8027703C.v), ((u32)i + 2) & 0xFFFC);
        break;
    case 0x0D:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        i = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, OPF(b)));
        OPF(a) = F32(DP(u8, lbl_8027703C.v), ((u32)(((s32)((u32)i + 2) >> 2) + 0x1000) & 0x3FFF) << 2);
        break;
    case 0x0E:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        OPW(a) = (u32)PPC_FCTIWZ(OPF(b));
        break;
    case 0x0F:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        OPF(a) = PPC_FMULS(lbl_8027A04C.v, OPF(b));
        break;
    }
    return pc;
}

/* 0x02: tareas. 00 EFT_SeqTskSet(modelo, script relativo, n1, n2, prioridad) con el personaje y el id de T, y el
 * dibujo de las copias del modelo (GObj de la copia +0x30: fn_80064C0C, capa 0x19, prioridad 0xF0); 01 lo mismo con
 * EFT_SeqTskSetMem (sin modelo); los dos dejan la tarea en r26 y r27. 02 EFT_MdlSetSeqTsk(a, b, palabra) → r26;
 * 03 TskExecFunc(a); 04 copia b (byte 1 de la palabra × 4 bytes) al registro (byte 2) del bloque (byte 3) de la
 * tarea a; 05 TskSendMsg(a). */
u32* EFT_CmdTSK(void* t, void* reg, u32* pc) {
    u32* a = NULL;
    u32* b = NULL;
    u8* tsk;
    u32 w;
    s32 i;

    switch ((PCW(pc, 0) >> 16) & 0xFF) {
    case 0:
        pc = EFT_REG_CMD1(reg, &a, pc);
        tsk = (u8*)EFT_SeqTskSet(DP(void, OPW(a)), RAWP(GA_RAW(pc) + PCW(pc, 0)), PCW(pc, 1), PCW(pc, 2), PCW(pc, 3));
        if (tsk != NULL) {
            W32(tsk, 0x8) = W32(t, 0x8);
            W32(tsk, 0xC) = W32(t, 0xC);
            for (i = 0; i < S32(tsk, 0x54); i++) {
                fn_801D8520(eft_copy_gobj(tsk, i), GFNP(fn_80064C0C), 0x19, 0xF0);
            }
        }
        W32(reg, 0x6C) = GADDR(tsk);
        W32(reg, 0x68) = GADDR(tsk);
        return pc + 4;
    case 1:
        tsk = (u8*)EFT_SeqTskSetMem(RAWP(GA_RAW(pc) + PCW(pc, 1) + 4), PCW(pc, 2), PCW(pc, 3), PCW(pc, 4));
        if (tsk != NULL) {
            W32(tsk, 0x8) = W32(t, 0x8);
            W32(tsk, 0xC) = W32(t, 0xC);
        }
        W32(reg, 0x6C) = GADDR(tsk);
        W32(reg, 0x68) = GADDR(tsk);
        return pc + 5;
    case 2:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        S32(reg, 0x68) = EFT_MdlSetSeqTsk(DP(void, OPW(a)), DP(void, OPW(b)), PCW(pc, 0));
        return pc + 1;
    case 3:
        pc = EFT_REG_CMD1(reg, &a, pc);
        TskExecFunc(DP(void, OPW(a)));
        return pc;
    case 4:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        w = PCW(pc, 0);
        memcpy(PTR(DP(u8, OPW(a)), 0x10 + ((w >> 24) & 0xFF) * 4) + ((w >> 16) & 0xFF) * 4, b, ((w >> 8) & 0xFF) * 4);
        return pc + 1;
    case 5:
        pc = EFT_REG_CMD1(reg, &a, pc);
        TskSendMsg((int)OPW(a));
        return pc;
    }
    return pc;
}

/* 0x01: script. 00 salta una cadena (palabras hasta la que tenga un byte 0); 01/02 esperar un mensaje (id inmediato o
 * de operando en +0x78; reanudación relativa en +0x5C); 03 r27 = nº de interpoladores de T (lista de T+0x58); 04
 * flags de T: |= a, &= ~b; 05-09 nada (devuelven el mismo pc); 0x0A decodifica tres operandos sin usarlos; 0x0B
 * GXSetZMode(1, 1, 0); 0x0C imprime la matriz de la cámara 0 (depuración). */
u32* EFT_CmdSEQ1(void* t, void* reg, u32* pc) {
    u32* a = NULL;
    u32* b = NULL;
    u32* c = NULL;
    u8* p;
    u32 w;
    s32 n;

    switch ((PCW(pc, 0) >> 16) & 0xFF) {
    case 0x00:
        for (pc++;; pc++) {
            w = PCW(pc, 0);
            if (!(w & 0xFF000000u) || !(w & 0x00FF0000u) || !(w & 0x0000FF00u) || !(w & 0xFFu)) break;
        }
        return pc + 1;
    case 0x01:
        W32(reg, 0x78) = PCW(pc, 1);
        W32(reg, 0x5C) = GA_RAW(pc) + PCW(pc, 2) + 8;
        return pc + 3;
    case 0x02:
        pc = EFT_REG_CMD1(reg, &a, pc);
        W32(reg, 0x78) = OPW(a);
        W32(reg, 0x5C) = GA_RAW(pc) + PCW(pc, 0);
        return pc + 1;
    case 0x03:
        n = 0;
        for (p = PTR(t, 0x60); W32(p, 0x0) != 1; p = PTR(p, 0x8)) n++;
        S32(reg, 0x6C) = n;
        return pc + 1;
    case 0x04:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        W32(t, 0x0) = W32(t, 0x0) | OPW(a);
        W32(t, 0x0) = W32(t, 0x0) & ~OPW(b);
        return pc;
    case 0x0A:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        pc = EFT_REG_CMD1(reg, &a, pc);
        return pc;
    case 0x0B:
        GXSetZMode(1, 1, 0);
        return pc + 1;
    case 0x0C:
        p = (u8*)fn_8001D71C(0);
        fn_8000E608(0x1E, 0x30);
        GLIB_DPrintf((char*)lbl_8027A0B8);
        for (n = 0; n < 3; n++, p += 0x10) {
            GLIB_DPrintf((char*)lbl_802029C0, (f64)F32(p, 0x54), (f64)F32(p, 0x58), (f64)F32(p, 0x5C), (f64)F32(p, 0x60));
        }
        return pc + 1;
    }
    return pc;
}

/* salto relativo de las condiciones de EFT_CmdSEQ0 (pc + palabra 1 + 4) y fin del bucle en curso (+0x50 = 0) */
static u32* eft_jump(void* reg, u32* pc) {
    u32 off = PCW(pc, 1);

    W32(reg, 0x50) = 0;
    return RAWP(GA_RAW(pc) + off + 4);
}

/* entrada i de una tabla de saltos relativos tras el pc (cada entrada relativa a sí misma; 0 = la salida, tras las n) */
static u32* eft_table(u32* body, s32 i, s32 n) {
    u32* e = RAWP(GA_RAW(body) + (u32)i * 4);
    u32 off = PCW(e, 0);

    if (off == 0) return RAWP(GA_RAW(body) + (u32)n * 4);
    return RAWP(GA_RAW(e) + off);
}

/* 0x00: control. 00 fin de T (estado 0xF0; para todos los bloques); 01 fin de este bloque (T acaba si ya no queda
 * ninguno con pc); 02 esperar siempre; 03 ceder un frame; 04/05 esperar n frames (operando o inmediato; 0 = seguir);
 * 06 bucle: el cuerpo (n opcodes tras el operando) se repite a veces (la primera vez +0x54 = a) y, si b ≠ 0, una vuelta
 * por cada b frames (+0x70), saliendo si un opcode del cuerpo pone +0x50 = 0; si b = 0, todas las vueltas en este frame;
 * 07 romper el bucle; 08 arrancar el bloque a en un pc relativo; 09/0A pc de cada frame (+0x74); 0x0B r26 = r27 = pausa;
 * 0x0C salto; 0x0D-0x14 saltos según r26 (== 0, != 0, > 0, >= 0, < 0, <= 0, < 0, >= 0); 0x15 contador +0x58 (< 0: salta
 * siempre; si no, decrementa y salta mientras no llegue a 0); 0x16/0x17 tabla de saltos por operando o aleatoria; 0x18
 * capa y prioridad de dibujo de las copias del modelo (todas si a < 0); 0x19 salto absoluto a un operando; 0x1A r26 =
 * r27 = (flags de T & 0x70) ≠ 0; 0x1B esperar mientras el bloque n tenga pc; 0x1C fin de este bloque sin más. */
u32* EFT_CmdSEQ0(void* t, void* reg, u32* pc) {
    u32* a = NULL;
    u32* b = NULL;
    u32* body;
    u32 w;
    s32 i, n, k, cnt, end;

    switch ((PCW(pc, 0) >> 16) & 0xFF) {
    case 0x00:
        W32(t, 0x4) = 0xF0;
        for (i = 0; i < S32(t, 0x30); i++) {
            W32(TBLK(t, i), 0x60) = 0;
            W32(TBLK(t, i), 0x74) = 0;
            W32(TBLK(t, i), 0x50) = 0;
        }
        return NULL;
    case 0x01:
        W32(reg, 0x60) = 0;
        W32(reg, 0x74) = 0;
        W32(reg, 0x50) = 0;
        n = 0;
        cnt = S32(t, 0x30);
        for (i = 0; i < cnt; i++) {
            if (W32(TBLK(t, i), 0x60) != 0) n++;
        }
        if (n == 0) W32(t, 0x4) = 0xF0;
        return NULL;
    case 0x02:
        return NULL;
    case 0x03:
        W32(reg, 0x60) = GA_RAW(pc + 1);
        return NULL;
    case 0x04:
        pc = EFT_REG_CMD1(reg, &a, pc);
        if (OPW(a) == 0) return pc;
        W32(reg, 0x60) = GA_RAW(pc);
        W32(reg, 0x70) = OPW(a);
        return NULL;
    case 0x05:
        if (PCW(pc, 1) == 0) return pc + 2;
        W32(reg, 0x60) = GA_RAW(pc + 2);
        W32(reg, 0x70) = PCW(pc, 1);
        return NULL;
    case 0x06:
        W32(reg, 0x50) = GA_RAW(pc);
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        body = pc + 1;
        cnt = S32(pc, 0);
        if (S32(reg, 0x54) == 0) W32(reg, 0x54) = OPW(a);
        w = OPW(b);
        if (w != 0) {
            pc = body;
            for (k = cnt; k > 0; k--) {
                pc = eft_cmd(t, reg, pc);
                if (W32(reg, 0x50) == 0) {
                    W32(reg, 0x54) = 0;
                    return pc;
                }
            }
            S32(reg, 0x54) = S32(reg, 0x54) - 1;
            if (S32(reg, 0x54) != 0) {
                W32(reg, 0x60) = W32(reg, 0x50);
            } else {
                W32(reg, 0x60) = GA_RAW(pc);
            }
            W32(reg, 0x70) = w;
            return NULL;
        }
        pc = body;
        while (S32(reg, 0x54) > 0) {
            pc = body;
            for (k = cnt; k > 0; k--) pc = eft_cmd(t, reg, pc);
            S32(reg, 0x54) = S32(reg, 0x54) - 1;
        }
        return pc;
    case 0x07:
        W32(reg, 0x50) = 0;
        W32(reg, 0x54) = 0;
        return pc + 1;
    case 0x08:
        pc = EFT_REG_CMD1(reg, &a, pc);
        W32(TBLK(t, OPW(a)), 0x60) = GA_RAW(pc) + PCW(pc, 0);
        return pc + 1;
    case 0x09:
        W32(reg, 0x74) = GA_RAW(pc) + PCW(pc, 1) + 4;
        return pc + 2;
    case 0x0A:
        W32(reg, 0x74) = 0;
        return pc + 1;
    case 0x0B:
        S32(reg, 0x6C) = lbl_80222FB0.value;
        S32(reg, 0x68) = lbl_80222FB0.value;
        return pc + 1;
    case 0x0C:
        return eft_jump(reg, pc);
    case 0x0D:
        return S32(reg, 0x68) == 0 ? eft_jump(reg, pc) : pc + 2;
    case 0x0E:
        return S32(reg, 0x68) != 0 ? eft_jump(reg, pc) : pc + 2;
    case 0x0F:
        return S32(reg, 0x68) > 0 ? eft_jump(reg, pc) : pc + 2;
    case 0x10:
        return S32(reg, 0x68) >= 0 ? eft_jump(reg, pc) : pc + 2;
    case 0x11:
        return S32(reg, 0x68) < 0 ? eft_jump(reg, pc) : pc + 2;
    case 0x12:
        return S32(reg, 0x68) <= 0 ? eft_jump(reg, pc) : pc + 2;
    case 0x13:
        return S32(reg, 0x68) < 0 ? eft_jump(reg, pc) : pc + 2;
    case 0x14:
        return S32(reg, 0x68) >= 0 ? eft_jump(reg, pc) : pc + 2;
    case 0x15:
        n = S32(reg, 0x58);
        if (n < 0) return RAWP(GA_RAW(pc) + PCW(pc, 1) + 4);
        S32(reg, 0x58) = n - 1;
        if (S32(reg, 0x58) != 0) return RAWP(GA_RAW(pc) + PCW(pc, 1) + 4);
        return pc + 2;
    case 0x16:
        pc = EFT_REG_CMD1(reg, &a, pc);
        body = pc + 1;
        n = S32(pc, 0);
        i = (s32)OPW(a);
        if (i < 0 || i >= n) return RAWP(GA_RAW(body) + (u32)n * 4);
        return eft_table(body, i, n);
    case 0x17:
        n = S32(pc, 4);
        body = pc + 2;
        i = (s32)((u32)n * (HSD_Rand() & 0xFFFF)) / 0x10000;
        return eft_table(body, i, n);
    case 0x18:
        pc = EFT_REG_CMD1(reg, &a, pc);
        w = PCW(pc, 0);
        i = (s32)OPW(a);
        if (i < 0) {
            end = S32(t, 0x54);
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            fn_801D8520(eft_copy_gobj(t, i), GFNP(fn_80064C0C), (w >> 16) & 0xFF, w & 0xFF);
        }
        return pc + 1;
    case 0x19:
        pc = EFT_REG_CMD1(reg, &a, pc);
        w = OPW(a);
        W32(reg, 0x50) = 0;
        return RAWP(w);
    case 0x1A:
        if (W32(t, 0x0) & 0x70) {
            S32(reg, 0x6C) = 1;
            S32(reg, 0x68) = 1;
        } else {
            S32(reg, 0x6C) = 0;
            S32(reg, 0x68) = 0;
        }
        return pc + 1;
    case 0x1B:
        if (W32(TBLK(t, PCW(pc, 1)), 0x60) != 0) {
            S32(reg, 0x70) = 1;
            return NULL;
        }
        return pc + 2;
    case 0x1C:
        W32(reg, 0x60) = 0;
        W32(reg, 0x74) = 0;
        W32(reg, 0x50) = 0;
        return NULL;
    }
    return pc;
}

/* float en una dirección de consola calculada en u32 (columnas de matriz del script) */
#define AF(addr)   (DP(gf32, (u32)(addr))->v)
/* componente k de un vector de floats en la dirección de un operando */
#define VF(p, k)   (DP(gf32, GA_RAW(p) + (k) * 4)->v)

/* 0x08: vectores (3 floats en la dirección del operando). 01 copiar; 02 inmediato (3 floats tras el operando); 03-05
 * a = b op c por componentes; 06/07 a = b / c, b · c (c escalar); 08 a = -b; 09 normalizar (si |b| = 0, b.x += 1e-5 y
 * se normaliza igualmente); 0x0A/0x0B dirección por dos ángulos en grados (fn_80110274), fijos o aleatorios (yaw de una
 * vuelta, pitch entre dos valores); 0x0C a = c + (b - c)·t; 0x0D-0x0F, 0x13, 0x14 funciones de MATH (rotación de
 * Euler, reflejo, yaw/pitch/roll, esféricas → cartesianas); 0x0E vector aleatorio normalizado; 0x10 a (float) = |b|;
 * 0x11 dirección por dos ángulos de operandos (modo 0 fn_80110214, 1 fn_80110274); 0x12 a = b × c; 0x15 a = (c, d, e);
 * 0x16/0x17 a = matriz(b) · c (con o sin traslación); 0x18 Bézier cuadrática b, c, d en t = e. */
u32* EFT_CmdV(void* t, void* reg, u32* pc) {
    u32* a = NULL;
    u32* b = NULL;
    u32* c = NULL;
    u32* d = NULL;
    u32* e = NULL;
    f32 x, y, z, s, m, h;
    f32 b0, b1, b2, c0, c1, c2;
    s32 i1, i2, k;
    u32 mode;

    (void)t;
    switch ((PCW(pc, 0) >> 16) & 0xFF) {
    case 0x00:
        pc = EFT_REG_CMD1(reg, &a, pc);
        break;
    case 0x01:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        for (k = 0; k < 3; k++) VF(a, k) = VF(b, k);
        break;
    case 0x02:
        pc = EFT_REG_CMD1(reg, &a, pc);
        for (k = 0; k < 3; k++) VF(a, k) = ((gf32*)pc)[k].v;
        pc += 3;
        break;
    case 0x03:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        for (k = 0; k < 3; k++) VF(a, k) = eft_fadds(VF(b, k), VF(c, k));
        break;
    case 0x04:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        for (k = 0; k < 3; k++) VF(a, k) = eft_fsubs(VF(b, k), VF(c, k));
        break;
    case 0x05:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        for (k = 0; k < 3; k++) VF(a, k) = PPC_FMULS(VF(b, k), VF(c, k));
        break;
    case 0x06:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        s = eft_fdivs(lbl_8027A068.v, OPF(c));
        for (k = 0; k < 3; k++) VF(a, k) = PPC_FMULS(VF(b, k), s);
        break;
    case 0x07:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        s = OPF(c);
        for (k = 0; k < 3; k++) VF(a, k) = PPC_FMULS(VF(b, k), s);
        break;
    case 0x08:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        for (k = 0; k < 3; k++) VF(a, k) = PPC_FMULS(VF(b, k), lbl_8027A0A0.v);
        break;
    case 0x09:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        m = PSVECMag(b);
        if (lbl_8027A044.v == m) {   /* fcmpu + beq: un NaN normaliza */
            VF(b, 0) = eft_fadds(VF(b, 0), lbl_8027A06C.v);
            m = PSVECMag(b);
        }
        s = eft_fdivs(lbl_8027A068.v, m);
        for (k = 0; k < 3; k++) VF(a, k) = PPC_FMULS(VF(b, k), s);
        break;
    case 0x0A:
        pc = EFT_REG_CMD1(reg, &a, pc);
        i1 = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, ((gf32*)pc)[0].v));
        i2 = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, ((gf32*)pc)[1].v));
        fn_80110274((f32*)a, i1, i2);
        pc += 2;
        break;
    case 0x0B:
        pc = EFT_REG_CMD1(reg, &a, pc);
        x = eft_fdivs(PPC_FMULS(lbl_8027A0A8.v, eft_s2f((s32)HSD_Rand())), lbl_8027A088.v);
        s = ((gf32*)pc)[0].v;
        i1 = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, x));
        k = (s32)HSD_Rand();
        y = eft_fsubs(((gf32*)pc)[1].v, s);
        x = eft_fadds(s, eft_fdivs(PPC_FMULS(y, eft_s2f(k)), lbl_8027A088.v));
        i2 = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, x));
        fn_80110274((f32*)a, i2, i1);
        pc += 2;
        break;
    case 0x0C:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        pc = EFT_REG_CMD1(reg, &d, pc);
        s = OPF(d);
        for (k = 0; k < 3; k++) {
            x = VF(c, k);
            VF(a, k) = PPC_FMADDS(s, eft_fsubs(VF(b, k), x), x);
        }
        break;
    case 0x0D:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        MATH_vec_euler_rotation((f32*)a, (f32*)b);
        break;
    case 0x0E:
        pc = EFT_REG_CMD1(reg, &a, pc);
        for (k = 0; k < 3; k++) {
            x = eft_fdivs(PPC_FMULS(lbl_8027A0AC.v, eft_s2f((s32)HSD_Rand())), lbl_8027A088.v);
            VF(a, k) = eft_fadds(lbl_8027A0A0.v, x);
        }
        m = PSVECMag(a);
        if (lbl_8027A044.v != m) {
            s = eft_fdivs(lbl_8027A068.v, m);
            for (k = 0; k < 3; k++) VF(a, k) = PPC_FMULS(VF(a, k), s);
        }
        break;
    case 0x0F:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        for (k = 0; k < 3; k++) VF(a, k) = VF(b, k);
        MATH_vec_reflect((f32*)a, (f32*)c, ((gf32*)pc)[0].v);
        pc += 1;
        break;
    case 0x10:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        OPF(a) = PSVECMag(b);
        break;
    case 0x11:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        mode = PCW(pc, 0);
        pc = EFT_REG_CMD1(reg, &c, pc + 1);
        if (mode == 0 || mode == 1) {
            i1 = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, OPF(b)));
            i2 = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, OPF(c)));
            if (mode == 0) fn_80110214((f32*)a, i1, i2);
            else fn_80110274((f32*)a, i1, i2);
        }
        break;
    case 0x12:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        b0 = VF(b, 0);
        b1 = VF(b, 1);
        b2 = VF(b, 2);
        c0 = VF(c, 0);
        c1 = VF(c, 1);
        c2 = VF(c, 2);
        x = PPC_FMSUBS(b1, c2, PPC_FMULS(b2, c1));
        y = PPC_FMSUBS(b2, c0, PPC_FMULS(b0, c2));
        z = PPC_FMSUBS(b0, c1, PPC_FMULS(b1, c0));
        VF(a, 0) = x;
        VF(a, 1) = y;
        VF(a, 2) = z;
        break;
    case 0x13:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        MATH_yaw_pitch_roll((f32*)a, (f32*)b);
        break;
    case 0x14:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        MATH_sph2cart((f32*)a, (f32*)b);
        break;
    case 0x15:
        pc = EFT_REG_CMD1(reg, &a, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        pc = EFT_REG_CMD1(reg, &d, pc);
        pc = EFT_REG_CMD1(reg, &e, pc);
        y = OPF(d);
        z = OPF(e);
        x = OPF(c);
        VF(a, 0) = x;
        VF(a, 1) = y;
        VF(a, 2) = z;
        break;
    case 0x16:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        PSMTXMultVec(DP(f32, OPW(b)), c, a);
        break;
    case 0x17:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        PSMTXMultVecSR(DP(f32, OPW(b)), c, a);
        break;
    case 0x18:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        pc = EFT_REG_CMD1(reg, &d, pc);
        pc = EFT_REG_CMD1(reg, &e, pc);
        s = OPF(e);                                         /* t */
        h = lbl_8027A0B0.v;                                 /* 0.5 */
        z = eft_fsubs(lbl_8027A068.v, s);                   /* 1 - t */
        m = PPC_FMULS(PPC_FMULS(h, z), z);                  /* peso de b: (1 - t)² / 2 */
        y = PPC_FMADDS(z, s, h);                            /* peso de c: (1 - t)·t + 1/2 */
        x = PPC_FMULS(PPC_FMULS(h, s), s);                  /* peso de d: t² / 2 */
        b0 = PPC_FMADDS(VF(d, 0), x, PPC_FMADDS(VF(b, 0), m, PPC_FMULS(VF(c, 0), y)));
        b1 = PPC_FMADDS(VF(d, 1), x, PPC_FMADDS(VF(b, 1), m, PPC_FMULS(VF(c, 1), y)));
        b2 = PPC_FMADDS(VF(d, 2), x, PPC_FMADDS(VF(b, 2), m, PPC_FMULS(VF(c, 2), y)));
        VF(a, 0) = b0;
        VF(a, 1) = b1;
        VF(a, 2) = b2;
        break;
    }
    return pc;
}

/* seno y coseno (tabla de MATH) de un ángulo en grados: 182.04·g truncado, +2 y >> 2 (0x4000 por vuelta) */
static void eft_sincos(f32 deg, f32* sn, f32* cs) {
    s32 i = (s32)((u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, deg)) + 2) >> 2;
    u8* tab = DP(u8, lbl_8027703C.v);

    *sn = F32(tab, ((u32)i & 0x3FFF) << 2);
    *cs = F32(tab, ((u32)(i + 0x1000) & 0x3FFF) << 2);
}

/* 0x09: matrices 3×4 (el operando a/b/c es la dirección de un registro que guarda el puntero a la matriz; los
 * vectores van en la dirección del operando). 01 copiar; 02/03 columna n (palabra tras los operandos) desde un vector
 * o desde otra matriz; 04 vector = columna n (+0xC = 0 si la primera palabra ≠ 0); 05 identidad; 06 a = b·c; 07/08
 * vector = b·c con o sin traslación; 09 trasponer; 0x0A/0x0D funciones de code_8010a6ac.c; 0x0B columna j = columna i
 * de otra matriz; 0x0C rotación en X/Y/Z (palabra 0/1/2) por un ángulo en grados. */
u32* EFT_CmdM(void* t, void* reg, u32* pc) {
    u32* a = NULL;
    u32* b = NULL;
    u32* c = NULL;
    u32 src, dst, w;
    f32 sn, cs;

    (void)t;
    switch ((PCW(pc, 0) >> 16) & 0xFF) {
    case 0x00:
        pc = EFT_REG_CMD1(reg, &a, pc);
        break;
    case 0x01:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        PSMTXCopy(DP(f32, OPW(b)), DP(f32, OPW(a)));
        break;
    case 0x02:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        dst = OPW(a) + PCW(pc, 0) * 4;
        AF(dst) = VF(b, 0);
        AF(dst + 0x10) = VF(b, 1);
        AF(dst + 0x20) = VF(b, 2);
        pc += 1;
        break;
    case 0x03:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        w = PCW(pc, 0) * 4;
        src = OPW(b) + w;
        dst = OPW(a) + w;
        AF(dst) = AF(src);
        AF(dst + 0x10) = AF(src + 0x10);
        AF(dst + 0x20) = AF(src + 0x20);
        pc += 1;
        break;
    case 0x04:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        src = OPW(b) + PCW(pc, 1) * 4;
        VF(a, 0) = AF(src);
        VF(a, 1) = AF(src + 0x10);
        VF(a, 2) = AF(src + 0x20);
        if (PCW(pc, 0) != 0) VF(a, 3) = lbl_8027A044.v;
        pc += 2;
        break;
    case 0x05:
        pc = EFT_REG_CMD1(reg, &a, pc);
        PSMTXIdentity(DP(f32, OPW(a)));
        break;
    case 0x06:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        PSMTXConcat(DP(f32, OPW(b)), DP(f32, OPW(c)), DP(f32, OPW(a)));
        break;
    case 0x07:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        PSMTXMultVec(DP(f32, OPW(b)), c, a);
        break;
    case 0x08:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        pc = EFT_REG_CMD1(reg, &c, pc);
        PSMTXMultVecSR(DP(f32, OPW(b)), c, a);
        break;
    case 0x09:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        PSMTXTranspose(DP(f32, OPW(b)), DP(f32, OPW(a)));
        break;
    case 0x0A:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        fn_8010FDEC(DP(f32, OPW(a)), (f32*)b);
        break;
    case 0x0B:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        src = OPW(b) + PCW(pc, 1) * 4;
        dst = OPW(a) + PCW(pc, 0) * 4;
        AF(dst) = AF(src);
        AF(dst + 0x10) = AF(src + 0x10);
        AF(dst + 0x20) = AF(src + 0x20);
        pc += 2;
        break;
    case 0x0C:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        w = PCW(pc, 0);
        if (w <= 2) {
            eft_sincos(OPF(b), &sn, &cs);
            PSMTXRotTrig(DP(f32, OPW(a)), (char)(0x58 + w), sn, cs);
        }
        pc += 1;
        break;
    case 0x0D:
        pc = EFT_REG_CMD2(reg, &a, &b, pc);
        fn_8010FB5C(DP(f32, OPW(a)), (s32)PCW(pc, 0), (f32*)b);
        pc += 1;
        break;
    }
    return pc;
}
#endif
