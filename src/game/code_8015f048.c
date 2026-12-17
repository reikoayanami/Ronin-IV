/* RKO (14/10/26 19:03) — T5.64: game/code_8015f048.c (0x8015F048-0x80164DE8, G4NJDA; último tramo del hueco entre code_8014cb78.c y PPCArch.c; sin parches de SCON4; decomp propio desde el asm de GNT4): creadores y actualizadores de proyectiles (fn_80160740, fn_80160BA8, fn_801612EC, fn_8016166C y vecinos). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXBegin();
void GXClearVtxDesc();
void GXGetProjectionv();
void GXGetViewportv();
void GXInitTexObj();
void GXLoadTexObj();
void GXProject();
void GXSetCullMode();
void GXSetVtxAttrFmt();
void GXSetVtxDesc();
void HSD_CObjGetCurrent();
void HSD_CObjGetInvViewingMtxPtr();
void HSD_CObjGetViewingMtx();
void HSD_Rand();
void HSD_StateInvalidate();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXMultVecSR();
void PSMTXRotTrig();
void PSMTXTrans();
void PSVECDistance();
void PSVECMag();
void TskFree();
void TskReciveMsg();
void TskSendMsgTOT();
void fn_80014F24();
void fn_80062090();
void fn_800710B0();
void fn_80085B2C();
void fn_800E592C();
void fn_8010C448();
void fn_8010C47C();
void fn_801147AC();
void fn_80114AE4();
void fn_80114B0C();
void fn_80147F94();
void fn_80148418();
void fn_80148434();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
extern u8 lbl_80205268[];
extern u8 lbl_8022342C[];
extern u8 lbl_8027703C[4];
extern u8 lbl_8027734C[4];
extern u8 lbl_80277354[4];
extern const gf64 lbl_8027B5C8;
extern const gf32 lbl_8027B5D0;
extern const gf32 lbl_8027B5D4;
extern const gf32 lbl_8027B5D8;
extern const gf32 lbl_8027B5DC;
extern const gf32 lbl_8027B5E0;
extern const gf32 lbl_8027B5E4;
extern const gf64 lbl_8027B5E8;
extern const gf64 lbl_8027B5F0;
extern const gf32 lbl_8027B5F8;
extern const gf64 lbl_8027B600;
extern const gf64 lbl_8027B608;
extern const gf64 lbl_8027B610;
extern const gf64 lbl_8027B618;
extern const gf32 lbl_8027B620;
extern const gf32 lbl_8027B624;
extern const gf32 lbl_8027B628;
extern const gf32 lbl_8027B62C;
extern const gf32 lbl_8027B630;
extern const gf32 lbl_8027B634;
extern const gf32 lbl_8027B638;
extern const gf32 lbl_8027B63C;
extern const gf32 lbl_8027B640;
extern const gf32 lbl_8027B644;
extern const gf32 lbl_8027B648;
extern const gf64 lbl_8027B650;
extern const gf64 lbl_8027B658;
extern const gf32 lbl_8027B660;
extern const gf32 lbl_8027B664;
extern const gf32 lbl_8027B668;
extern const gf32 lbl_8027B66C;
extern const gf64 lbl_8027B670;
extern const gf32 lbl_8027B678;
extern const gf32 lbl_8027B67C;
extern const gf32 lbl_8027B680;
extern const gf64 lbl_8027B688;
extern const gf32 lbl_8027B690;
extern const gf32 lbl_8027B694;
extern const gf32 lbl_8027B698;
extern const gf32 lbl_8027B69C;
extern const gf64 lbl_8027B6A0;
extern const gf32 lbl_8027B6A8;
extern const gf64 lbl_8027B6B0;
extern const gf32 lbl_8027B6B8;
extern const gf64 lbl_8027B6C0;
void memset();
void fn_8015F048();
void fn_8015F3A4();
void fn_80160244();
void fn_80160350();
void fn_801603EC();
void call_zz_80014968_9();
void fn_80160740();
void fn_80160818();
void fn_80160BA8();
void fn_80160F2C();
void fn_801612EC();
void fn_8016166C();
void fn_80161AF8();
void fn_80161E70();
void fn_801623B8();
void fn_8016292C();
void fn_80163070();
void fn_80163818();
void fn_80164014();
void fn_801641E4();
void fn_80164630();
void fn_80164840();
void call_zz_80014968_10();
void fn_80164BB4();

asm void fn_8015F048() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stmw r26, 0x78(r1)
    mr r27, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    lwz r29, 0xd8(r3)
    cmpwi r0, 0x3c
    lwz r28, 0xc8(r3)
    beq lbl_8015F38C
    bge lbl_8015F09C
    cmpwi r0, 0xa
    beq lbl_8015F38C
    bge lbl_8015F090
    cmpwi r0, 0x0
    beq lbl_8015F0C4
    b lbl_8015F38C
lbl_8015F090:
    cmpwi r0, 0x32
    beq lbl_8015F38C
    b lbl_8015F38C
lbl_8015F09C:
    cmpwi r0, 0xf0
    beq lbl_8015F378
    bge lbl_8015F0B8
    cmpwi r0, 0xee
    beq lbl_8015F38C
    bge lbl_8015F35C
    b lbl_8015F38C
lbl_8015F0B8:
    cmpwi r0, 0xf2
    bge lbl_8015F38C
    b lbl_8015F380
lbl_8015F0C4:
    lwz r4, 0x1b0(r28)
    addi r3, r1, 0x44
    lwz r0, 0xe8(r27)
    lwz r31, 0xec(r27)
    subf r26, r4, r0
    bl PSMTXIdentity
    subi r0, r31, 0x3ffe
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r31, r5, 2, 16, 29
    rlwinm r26, r0, 2, 16, 29
    lfsx f1, r6, r31
    lfsx f2, r6, r26
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r28)
    lha r5, 0xe0(r27)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r27)
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    lfs f5, 0xc(r3)
    lfs f1, 0x138(r27)
    lfsx f0, r4, r31
    lfs f4, 0x1c(r3)
    fmuls f0, f1, f0
    lfs f2, 0x130(r27)
    lfsx f1, r4, r26
    lfs f3, 0x2c(r3)
    li r3, 0x0
    fmadds f0, f2, f1, f0
    stfs f5, 0x8(r1)
    fadds f0, f5, f0
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f0, 0x8(r1)
    bl fn_80062090
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x14
    lfs f0, 0x134(r27)
    lfsx f3, r4, r31
    fadds f4, f0, f1
    lfd f1, lbl_8027B5C8(r2)
    lfs f2, 0x138(r27)
    fneg f3, f3
    lfsx f0, r4, r26
    fadd f5, f1, f4
    fmuls f0, f2, f0
    lfs f2, 0x130(r27)
    lfs f1, 0x8(r1)
    lfs f4, 0x10(r1)
    fmadds f0, f2, f3, f0
    stfs f1, 0x100(r27)
    frsp f2, f5
    fadds f3, f4, f0
    stfs f2, 0x104(r27)
    stfs f2, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f3, 0x108(r27)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x100(r27)
    lfs f0, 0x10(r1)
    stfs f1, 0x104(r27)
    stfs f0, 0x108(r27)
    lwz r5, 0x1b0(r28)
    lwz r0, 0xe8(r27)
    lwz r4, 0xec(r27)
    subf r31, r5, r0
    lwz r6, lbl_8027703C(r13)
    addi r5, r31, 0x2
    addi r0, r4, 0x2
    srawi r8, r5, 2
    lfs f1, 0xfc(r27)
    rlwinm r4, r8, 2, 16, 29
    srawi r5, r0, 2
    lfsx f0, r6, r4
    addi r4, r5, 0x1000
    rlwinm r7, r5, 2, 16, 29
    addi r0, r8, 0x1000
    fmuls f1, f1, f0
    lfsx f0, r6, r7
    rlwinm r4, r4, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x118(r27)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0xfc(r27)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r27)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0xfc(r27)
    lfsx f1, r4, r0
    lfsx f0, r4, r7
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x120(r27)
    lwz r4, 0x3c(r29)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r5, 0x3c(r29)
    lis r3, lbl_8022342C@ha
    li r9, 0x0
    addi r7, r27, 0x10
    lwz r4, 0x0(r5)
    addi r8, r3, lbl_8022342C@l
    addi r6, r27, 0xb8
    li r0, 0x5
    ori r4, r4, 0x20
    li r3, 0x10
    stw r4, 0x0(r5)
    li r4, 0x800
    li r5, 0x1
    stw r31, 0xf0(r27)
    lwz r10, 0xec(r27)
    stw r10, 0xf4(r27)
    lwz r10, 0xf0(r27)
    neg r10, r10
    stw r10, 0x30(r27)
    stw r9, 0x34(r27)
    stw r9, 0x38(r27)
    stw r9, 0x188(r27)
    stw r28, 0x860(r8)
    stw r7, 0x86c(r8)
    stw r6, 0x870(r8)
    lfs f0, 0x100(r27)
    stfs f0, 0xae0(r8)
    lfs f0, 0x104(r27)
    stfs f0, 0xae4(r8)
    lfs f0, 0x108(r27)
    stfs f0, 0xae8(r8)
    lwz r6, 0x4(r28)
    addi r6, r6, 0x1
    stw r0, 0x58(r8)
    stw r6, 0x54(r8)
    bl TskSendMsgTOT
    b lbl_8015F38C
lbl_8015F35C:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_8015F38C
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_8015F38C
lbl_8015F378:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_8015F380:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r27)
lbl_8015F38C:
    mr r3, r30
    lmw r26, 0x78(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_8015F3A4() {
    nofralloc
    stwu r1, -0x340(r1)
    mflr r0
    stw r0, 0x344(r1)
    stfd f31, 0x330(r1)
    psq_st f31, 0x338(r1), 0, 0
    stfd f30, 0x320(r1)
    psq_st f30, 0x328(r1), 0, 0
    stfd f29, 0x310(r1)
    psq_st f29, 0x318(r1), 0, 0
    stfd f28, 0x300(r1)
    psq_st f28, 0x308(r1), 0, 0
    stfd f27, 0x2f0(r1)
    psq_st f27, 0x2f8(r1), 0, 0
    stfd f26, 0x2e0(r1)
    psq_st f26, 0x2e8(r1), 0, 0
    stfd f25, 0x2d0(r1)
    psq_st f25, 0x2d8(r1), 0, 0
    stfd f24, 0x2c0(r1)
    psq_st f24, 0x2c8(r1), 0, 0
    stfd f23, 0x2b0(r1)
    psq_st f23, 0x2b8(r1), 0, 0
    stfd f22, 0x2a0(r1)
    psq_st f22, 0x2a8(r1), 0, 0
    stfd f21, 0x290(r1)
    psq_st f21, 0x298(r1), 0, 0
    stfd f20, 0x280(r1)
    psq_st f20, 0x288(r1), 0, 0
    stfd f19, 0x270(r1)
    psq_st f19, 0x278(r1), 0, 0
    stfd f18, 0x260(r1)
    psq_st f18, 0x268(r1), 0, 0
    stfd f17, 0x250(r1)
    psq_st f17, 0x258(r1), 0, 0
    stfd f16, 0x240(r1)
    psq_st f16, 0x248(r1), 0, 0
    stfd f15, 0x230(r1)
    psq_st f15, 0x238(r1), 0, 0
    stfd f14, 0x220(r1)
    psq_st f14, 0x228(r1), 0, 0
    stmw r25, 0x204(r1)
    mr r25, r3
    bl HSD_CObjGetCurrent
    addi r4, r1, 0x128
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0xb8
    bl GXGetProjectionv
    addi r3, r1, 0x78
    bl GXGetViewportv
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0xf8
    bl PSMTXCopy
    lfs f1, lbl_8027B5D4(r2)
    lis r7, 0x4330
    lwz r8, 0x14(r25)
    li r3, 0xa0
    lfs f0, 0x70(r25)
    li r4, 0x0
    xoris r5, r8, 0x8000
    lwz r6, 0x18(r25)
    fmuls f0, f1, f0
    stw r5, 0x15c(r1)
    xoris r6, r6, 0x8000
    addi r0, r8, 0x2
    stw r7, 0x158(r1)
    clrlwi r5, r0, 16
    fctiwz f0, f0
    lfd f5, lbl_8027B5E8(r2)
    lfd f1, 0x158(r1)
    stw r6, 0x164(r1)
    lfs f4, 0x74(r25)
    stfd f0, 0x168(r1)
    fsubs f0, f1, f5
    lfs f1, lbl_8027B5D0(r2)
    lwz r0, 0x16c(r1)
    fdivs f0, f1, f0
    stw r7, 0x160(r1)
    xoris r0, r0, 0x8000
    lfd f1, 0x160(r1)
    stw r0, 0x174(r1)
    stw r7, 0x170(r1)
    stfs f0, 0x1dc(r1)
    fsubs f3, f1, f5
    lfd f0, 0x170(r1)
    stw r6, 0x17c(r1)
    fsubs f2, f0, f5
    fdivs f0, f4, f3
    stw r7, 0x178(r1)
    lfd f1, 0x178(r1)
    stfs f0, 0x1e0(r1)
    fsubs f0, f1, f5
    fdivs f0, f2, f0
    stfs f0, 0x1d8(r1)
    bl GXBegin
    lfs f1, 0x2c(r25)
    lis r0, 0x4330
    lfs f2, 0x30(r25)
    lis r9, 0xcc01
    lfs f3, 0x34(r25)
    addi r3, r1, 0x128
    stw r0, 0x180(r1)
    addi r4, r1, 0xb8
    lfd f5, lbl_8027B5F0(r2)
    addi r5, r1, 0x78
    stfs f1, -0x8000(r9)
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stfs f2, -0x8000(r9)
    stfs f3, -0x8000(r9)
    lbz r0, 0x3b(r25)
    lfs f0, 0x5c(r25)
    stw r0, 0x184(r1)
    lbz r11, 0x3a(r25)
    lfd f4, 0x180(r1)
    lbz r10, 0x39(r25)
    fsubs f4, f4, f5
    lbz r0, 0x38(r25)
    stfs f1, 0x54(r1)
    fmuls f0, f4, f0
    stb r0, -0x8000(r9)
    stb r10, -0x8000(r9)
    fctiwz f0, f0
    stb r11, -0x8000(r9)
    stfd f0, 0x188(r1)
    lwz r0, 0x18c(r1)
    stfs f2, 0x58(r1)
    stfs f3, 0x5c(r1)
    stb r0, -0x8000(r9)
    bl GXProject
    lfs f0, 0x10(r1)
    lis r30, 0x4330
    lfs f25, lbl_8027B5D8(r2)
    lis r31, 0xcc01
    lfs f1, 0xc(r1)
    li r27, 0x0
    lfs f24, lbl_8027B5DC(r2)
    fdivs f3, f0, f25
    stw r30, 0x1d0(r1)
    lfd f23, lbl_8027B5E8(r2)
    lfs f2, lbl_8027B5E0(r2)
    stw r30, 0x198(r1)
    lfd f0, lbl_8027B5F0(r2)
    fdivs f1, f1, f24
    stfs f3, 0x6c(r1)
    lfs f22, lbl_8027B5D4(r2)
    stw r30, 0x1a0(r1)
    lfs f21, lbl_8027B5E4(r2)
    stw r30, 0x1a8(r1)
    stfs f1, 0x70(r1)
    lfs f20, 0x54(r1)
    stfs f3, -0x8000(r31)
    lfs f19, 0x58(r1)
    lfs f1, 0x70(r1)
    stw r30, 0x1b8(r1)
    lfs f18, 0x5c(r1)
    stfs f1, -0x8000(r31)
    lwz r0, 0x18(r25)
    lbz r7, 0x3a(r25)
    xoris r0, r0, 0x8000
    lbz r5, 0x39(r25)
    stw r0, 0x1d4(r1)
    lbz r6, 0x38(r25)
    lfd f1, 0x1d0(r1)
    lbz r4, 0x3e(r25)
    fsubs f1, f1, f23
    lbz r3, 0x3d(r25)
    lbz r0, 0x3c(r25)
    stw r7, 0x19c(r1)
    lbz r7, 0x3b(r25)
    fdivs f5, f2, f1
    stw r5, 0x1a4(r1)
    lbz r5, 0x3f(r25)
    stw r6, 0x1ac(r1)
    lfd f2, 0x198(r1)
    stw r4, 0x1bc(r1)
    lfd f1, 0x1a0(r1)
    fsubs f2, f2, f0
    lfd f4, 0x1a8(r1)
    lfd f3, 0x1b8(r1)
    fsubs f1, f1, f0
    fsubs f12, f4, f0
    stw r3, 0x1c4(r1)
    fsubs f4, f3, f0
    stw r30, 0x1c0(r1)
    lfd f3, 0x1c0(r1)
    fsubs f6, f4, f2
    stw r0, 0x1cc(r1)
    fsubs f3, f3, f0
    fmadds f7, f5, f6, f2
    stw r30, 0x1c8(r1)
    lfd f9, 0x1c8(r1)
    fsubs f8, f3, f1
    frsp f6, f7
    stw r7, 0x194(r1)
    fsubs f10, f9, f0
    fmadds f8, f5, f8, f1
    stw r30, 0x190(r1)
    fctiwz f14, f6
    lfd f11, 0x190(r1)
    fsubs f9, f10, f12
    frsp f6, f8
    fsubs f13, f11, f0
    stw r5, 0x1b4(r1)
    fmadds f9, f5, f9, f12
    stw r30, 0x1b0(r1)
    fctiwz f15, f6
    lfd f11, 0x1b0(r1)
    frsp f6, f9
    stfs f12, 0x44(r1)
    fsubs f11, f11, f0
    fctiwz f16, f6
    stfs f1, 0x48(r1)
    fsubs f0, f11, f13
    stfs f2, 0x4c(r1)
    stfs f13, 0x50(r1)
    fmadds f0, f5, f0, f13
    stfs f10, 0x34(r1)
    frsp f17, f0
    stfs f3, 0x38(r1)
    stfs f4, 0x3c(r1)
    stfs f11, 0x40(r1)
    stfs f9, 0x24(r1)
    stfs f8, 0x28(r1)
    stfs f7, 0x2c(r1)
    stfs f0, 0x30(r1)
    b lbl_8015F954
lbl_8015F730:
    xoris r0, r27, 0x8000
    stw r30, 0x1d0(r1)
    lwz r7, lbl_8027703C(r13)
    addi r3, r1, 0xf8
    stw r0, 0x1d4(r1)
    addi r4, r1, 0x60
    addi r5, r1, 0x6c
    lfd f0, 0x1d0(r1)
    stw r30, 0x1c0(r1)
    fsubs f1, f0, f23
    lfs f0, 0x1dc(r1)
    fmuls f0, f0, f1
    fmuls f0, f22, f0
    fctiwz f0, f0
    stfd f0, 0x1c8(r1)
    lwz r0, 0x1cc(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x1c4(r1)
    lfd f0, 0x1c0(r1)
    fsubs f0, f0, f23
    fctiwz f0, f0
    stfd f0, 0x1b8(r1)
    lfs f0, 0x1e0(r1)
    lwz r6, 0x1bc(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r28, r6, 2, 16, 29
    rlwinm r26, r0, 2, 16, 29
    lfsx f2, r7, r28
    lfsx f1, r7, r26
    fmuls f3, f2, f0
    fmuls f0, f1, f0
    stfs f1, 0x6c(r1)
    stfs f2, 0x70(r1)
    stfs f21, 0x74(r1)
    stfs f0, 0x60(r1)
    stfs f3, 0x64(r1)
    stfs f21, 0x68(r1)
    bl PSMTXMultVecSR
    lfs f0, 0x6c(r1)
    addi r3, r1, 0x128
    lfs f2, 0x70(r1)
    addi r4, r1, 0xb8
    fadds f1, f0, f20
    lfs f0, 0x74(r1)
    fadds f2, f2, f19
    stfd f16, 0x1a8(r1)
    fadds f0, f0, f18
    addi r5, r1, 0x78
    stfd f15, 0x1a0(r1)
    addi r6, r1, 0x10
    lwz r10, 0x1ac(r1)
    addi r7, r1, 0xc
    stfs f1, 0x6c(r1)
    addi r8, r1, 0x8
    lwz r9, 0x1a4(r1)
    stfs f2, 0x70(r1)
    stfs f0, 0x74(r1)
    stfs f1, -0x8000(r31)
    lfs f0, 0x70(r1)
    stfd f14, 0x198(r1)
    stfs f0, -0x8000(r31)
    lwz r0, 0x19c(r1)
    lfs f0, 0x74(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x5c(r25)
    fmuls f0, f17, f0
    stb r10, -0x8000(r31)
    stb r9, -0x8000(r31)
    fctiwz f0, f0
    stb r0, -0x8000(r31)
    stfd f0, 0x1b0(r1)
    lwz r0, 0x1b4(r1)
    stb r0, -0x8000(r31)
    lfs f2, 0x70(r1)
    lfs f3, 0x74(r1)
    bl GXProject
    lfs f1, 0x10(r1)
    lfs f0, 0xc(r1)
    fdivs f1, f1, f25
    fdivs f0, f0, f24
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_8015F8F8
    lfs f3, 0x60(r25)
    lis r3, 0xcc01
    lfs f2, 0x1d8(r1)
    lwz r5, lbl_8027703C(r13)
    fadds f2, f2, f3
    lfs f6, 0x68(r25)
    lfs f3, 0x64(r25)
    lfsx f7, r5, r26
    fctiwz f2, f2
    lfsx f4, r5, r28
    stfd f2, 0x1d0(r1)
    lwz r4, 0x1d4(r1)
    addi r0, r4, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r4, r0, 2, 16, 29
    rlwinm r0, r6, 2, 16, 29
    lfsx f5, r5, r4
    lfsx f2, r5, r0
    fmuls f5, f6, f5
    fmuls f2, f3, f2
    fmuls f3, f7, f5
    fmadds f1, f4, f2, f1
    fadds f0, f0, f3
    stfs f1, -0x8000(r3)
    stfs f0, -0x8000(r3)
    b lbl_8015F950
lbl_8015F8F8:
    lfs f3, 0x60(r25)
    lis r3, 0xcc01
    lfs f2, 0x1d8(r1)
    lwz r5, lbl_8027703C(r13)
    fadds f3, f2, f3
    lfs f5, 0x68(r25)
    lfs f2, 0x64(r25)
    lfsx f6, r5, r26
    fctiwz f4, f3
    lfsx f3, r5, r28
    stfd f4, 0x1d0(r1)
    lwz r4, 0x1d4(r1)
    addi r0, r4, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f7, r5, r0
    fmuls f4, f5, f7
    fmuls f2, f2, f7
    fmuls f4, f6, f4
    fmadds f1, f3, f2, f1
    fadds f0, f0, f4
    stfs f1, -0x8000(r3)
    stfs f0, -0x8000(r3)
lbl_8015F950:
    addi r27, r27, 0x1
lbl_8015F954:
    lwz r3, 0x14(r25)
    addi r0, r3, 0x1
    cmpw r27, r0
    blt lbl_8015F730
    lwz r5, 0x18(r25)
    slwi r0, r0, 1
    li r3, 0x98
    li r4, 0x0
    subi r5, r5, 0x2
    mullw r0, r5, r0
    clrlwi r5, r0, 16
    bl GXBegin
    lfs f0, lbl_8027B5D4(r2)
    li r26, 0x1
    lfd f18, lbl_8027B5E8(r2)
    lis r30, 0x4330
    stfd f0, 0x1e8(r1)
    lis r31, 0xcc01
    lfs f19, lbl_8027B5E4(r2)
    lfs f20, 0x54(r1)
    lfs f21, 0x58(r1)
    lfs f22, 0x5c(r1)
    lfs f27, lbl_8027B5D8(r2)
    lfs f28, lbl_8027B5DC(r2)
    b lbl_80160190
lbl_8015F9B8:
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    cmpw r26, r0
    bge lbl_8015FB54
    lwz r3, 0x18(r25)
    lis r11, 0x4330
    addi r0, r26, 0x1
    lbz r12, 0x3b(r25)
    xoris r4, r3, 0x8000
    lbz r10, 0x3a(r25)
    stw r4, 0x194(r1)
    xoris r3, r26, 0x8000
    lbz r9, 0x39(r25)
    xoris r0, r0, 0x8000
    stw r11, 0x190(r1)
    lfd f11, lbl_8027B5E8(r2)
    lfd f0, 0x190(r1)
    stw r4, 0x184(r1)
    fsubs f1, f0, f11
    lfs f2, lbl_8027B5E0(r2)
    stw r11, 0x180(r1)
    lbz r8, 0x38(r25)
    lfd f0, 0x180(r1)
    fdivs f9, f2, f1
    lbz r7, 0x3f(r25)
    lbz r6, 0x3e(r25)
    lbz r5, 0x3d(r25)
    lbz r4, 0x3c(r25)
    stw r12, 0x1d4(r1)
    fsubs f0, f0, f11
    stw r11, 0x1d0(r1)
    lfd f13, lbl_8027B5F0(r2)
    lfd f3, 0x1d0(r1)
    fdivs f8, f2, f0
    stw r10, 0x1cc(r1)
    stw r11, 0x1c8(r1)
    lfd f1, 0x1c8(r1)
    stw r9, 0x1c4(r1)
    stw r11, 0x1c0(r1)
    lfd f0, 0x1c0(r1)
    fsubs f3, f3, f13
    fsubs f2, f1, f13
    stw r8, 0x1bc(r1)
    fsubs f1, f0, f13
    stw r11, 0x1b8(r1)
    lfd f0, 0x1b8(r1)
    stw r7, 0x1b4(r1)
    fsubs f0, f0, f13
    stw r11, 0x1b0(r1)
    lfd f4, 0x1b0(r1)
    stw r6, 0x1ac(r1)
    fsubs f6, f4, f13
    stw r11, 0x1a8(r1)
    lfd f4, 0x1a8(r1)
    fsubs f10, f6, f3
    stw r5, 0x1a4(r1)
    fsubs f5, f4, f13
    stw r11, 0x1a0(r1)
    lfd f4, 0x1a0(r1)
    fsubs f12, f5, f2
    stw r4, 0x19c(r1)
    fsubs f4, f4, f13
    stw r11, 0x198(r1)
    lfd f7, 0x198(r1)
    fsubs f14, f4, f1
    stw r3, 0x18c(r1)
    fsubs f17, f7, f13
    stw r11, 0x188(r1)
    lfd f7, 0x188(r1)
    fsubs f16, f17, f0
    stw r0, 0x17c(r1)
    fsubs f7, f7, f11
    stw r11, 0x178(r1)
    fmuls f9, f9, f7
    lfd f7, 0x178(r1)
    stfs f0, 0x44(r1)
    fsubs f7, f7, f11
    fmadds f15, f9, f16, f0
    stfs f1, 0x48(r1)
    fmadds f13, f9, f14, f1
    fmuls f23, f8, f7
    stfs f2, 0x4c(r1)
    fmadds f11, f9, f12, f2
    fmadds f9, f9, f10, f3
    stfs f3, 0x50(r1)
    fmadds f8, f23, f16, f0
    fmadds f7, f23, f14, f1
    stfs f17, 0x34(r1)
    fmadds f1, f23, f12, f2
    fmadds f0, f23, f10, f3
    stfs f4, 0x38(r1)
    stfs f5, 0x3c(r1)
    stfs f6, 0x40(r1)
    stfs f15, 0x24(r1)
    stfs f13, 0x28(r1)
    stfs f11, 0x2c(r1)
    stfs f9, 0x30(r1)
    stfs f8, 0x14(r1)
    stfs f7, 0x18(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x20(r1)
    b lbl_8015FCF8
lbl_8015FB54:
    lwz r3, 0x18(r25)
    lis r12, 0x4330
    lbz r11, 0x3e(r25)
    xoris r5, r3, 0x8000
    srwi r0, r3, 31
    stw r5, 0x194(r1)
    add r4, r0, r3
    srawi r3, r4, 1
    lbz r10, 0x3d(r25)
    stw r12, 0x190(r1)
    subi r0, r3, 0x1
    lfd f10, lbl_8027B5E8(r2)
    subf r0, r0, r26
    lfd f0, 0x190(r1)
    xoris r0, r0, 0x8000
    lfs f11, lbl_8027B5E0(r2)
    fsubs f0, f0, f10
    lbz r9, 0x3c(r25)
    lbz r7, 0x42(r25)
    lbz r6, 0x41(r25)
    fdivs f4, f11, f0
    lbz r3, 0x40(r25)
    lbz r27, 0x3f(r25)
    lbz r8, 0x43(r25)
    stw r11, 0x1cc(r1)
    lfd f13, lbl_8027B5F0(r2)
    stw r12, 0x1c8(r1)
    lfd f0, 0x1c8(r1)
    stw r10, 0x1c4(r1)
    fsubs f2, f0, f13
    stw r12, 0x1c0(r1)
    lfd f0, 0x1c0(r1)
    stw r9, 0x1bc(r1)
    fsubs f1, f0, f13
    stw r12, 0x1b8(r1)
    lfd f0, 0x1b8(r1)
    stw r7, 0x1ac(r1)
    fsubs f0, f0, f13
    stw r12, 0x1a8(r1)
    lfd f3, 0x1a8(r1)
    stw r6, 0x1a4(r1)
    fsubs f16, f3, f13
    stw r12, 0x1a0(r1)
    lfd f3, 0x1a0(r1)
    fsubs f7, f16, f2
    stw r3, 0x19c(r1)
    fsubs f15, f3, f13
    stw r12, 0x198(r1)
    lfd f3, 0x198(r1)
    fsubs f8, f15, f1
    stw r0, 0x18c(r1)
    fsubs f6, f3, f13
    stw r12, 0x188(r1)
    lfd f3, 0x188(r1)
    fsubs f9, f6, f0
    stw r27, 0x1d4(r1)
    fsubs f3, f3, f10
    stw r12, 0x1d0(r1)
    fmuls f17, f4, f3
    lfd f3, 0x1d0(r1)
    stw r8, 0x1b4(r1)
    fsubs f14, f3, f13
    stw r12, 0x1b0(r1)
    fmadds f5, f17, f9, f0
    fmadds f4, f17, f8, f1
    lfd f12, 0x1b0(r1)
    fmadds f3, f17, f7, f2
    stfs f0, 0x44(r1)
    fsubs f12, f12, f13
    stfs f1, 0x48(r1)
    stfs f2, 0x4c(r1)
    stfs f14, 0x50(r1)
    stfs f6, 0x34(r1)
    stfs f15, 0x38(r1)
    stfs f16, 0x3c(r1)
    stfs f12, 0x40(r1)
    stfs f5, 0x24(r1)
    stfs f4, 0x28(r1)
    stfs f3, 0x2c(r1)
    stw r5, 0x184(r1)
    srawi r3, r4, 1
    fsubs f6, f12, f14
    subi r3, r3, 0x1
    stw r12, 0x180(r1)
    addi r0, r26, 0x1
    subf r0, r3, r0
    lfd f3, 0x180(r1)
    xoris r0, r0, 0x8000
    fmadds f5, f17, f6, f14
    fsubs f3, f3, f10
    stw r0, 0x17c(r1)
    stw r12, 0x178(r1)
    fdivs f4, f11, f3
    lfd f3, 0x178(r1)
    stfs f5, 0x30(r1)
    fsubs f3, f3, f10
    fmuls f5, f4, f3
    fmadds f4, f5, f9, f0
    fmadds f3, f5, f8, f1
    fmadds f1, f5, f7, f2
    fmadds f0, f5, f6, f14
    stfs f4, 0x14(r1)
    stfs f3, 0x18(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x20(r1)
lbl_8015FCF8:
    xoris r3, r26, 0x8000
    lfs f1, 0x24(r1)
    stw r3, 0x1d4(r1)
    addi r0, r26, 0x1
    lfs f0, 0x28(r1)
    xoris r0, r0, 0x8000
    stw r30, 0x1d0(r1)
    fctiwz f24, f1
    lfs f1, 0x2c(r1)
    fctiwz f25, f0
    lfd f2, 0x1d0(r1)
    li r27, 0x0
    lfs f0, 0x14(r1)
    fsubs f3, f2, f18
    lfs f2, 0x18(r1)
    fctiwz f26, f1
    lfs f1, 0x1c(r1)
    fctiwz f30, f0
    lfs f0, 0x1e0(r1)
    fmuls f17, f0, f3
    stw r3, 0x1cc(r1)
    fctiwz f0, f1
    lfs f23, 0x30(r1)
    stw r30, 0x1c8(r1)
    fctiwz f31, f2
    stfd f0, 0x1f0(r1)
    lfd f0, 0x1c8(r1)
    stw r0, 0x1c4(r1)
    fsubs f2, f0, f18
    lfs f0, 0x1d8(r1)
    stw r30, 0x1c0(r1)
    lfs f29, 0x20(r1)
    fmuls f16, f0, f2
    lfd f1, 0x1c0(r1)
    stw r0, 0x1bc(r1)
    fsubs f2, f1, f18
    lfs f0, 0x1e0(r1)
    stw r30, 0x1b8(r1)
    lfd f1, 0x1b8(r1)
    fmuls f15, f0, f2
    lfs f0, 0x1d8(r1)
    fsubs f1, f1, f18
    fmuls f14, f0, f1
    b lbl_8016017C
lbl_8015FDA8:
    xoris r0, r27, 0x8000
    stw r30, 0x1d0(r1)
    lwz r7, lbl_8027703C(r13)
    addi r3, r1, 0xf8
    stw r0, 0x1d4(r1)
    addi r4, r1, 0x60
    addi r5, r1, 0x6c
    lfd f0, 0x1d0(r1)
    stw r30, 0x1c0(r1)
    fsubs f1, f0, f18
    lfs f0, 0x1dc(r1)
    fmuls f1, f0, f1
    lfd f0, 0x1e8(r1)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x1c8(r1)
    lwz r0, 0x1cc(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x1c4(r1)
    lfd f0, 0x1c0(r1)
    fsubs f0, f0, f18
    fctiwz f0, f0
    stfd f0, 0x1b8(r1)
    lwz r6, 0x1bc(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r28, r6, 2, 16, 29
    rlwinm r29, r0, 2, 16, 29
    lfsx f2, r7, r28
    lfsx f1, r7, r29
    fmuls f3, f2, f17
    fmuls f0, f1, f17
    stfs f1, 0x6c(r1)
    stfs f2, 0x70(r1)
    stfs f19, 0x74(r1)
    stfs f0, 0x60(r1)
    stfs f3, 0x64(r1)
    stfs f19, 0x68(r1)
    bl PSMTXMultVecSR
    lfs f0, 0x6c(r1)
    addi r3, r1, 0x128
    lfs f2, 0x70(r1)
    addi r4, r1, 0xb8
    fadds f1, f0, f20
    lfs f0, 0x74(r1)
    fadds f2, f2, f21
    stfd f24, 0x1a8(r1)
    fadds f0, f0, f22
    addi r5, r1, 0x78
    stfd f25, 0x1a0(r1)
    addi r6, r1, 0x10
    lwz r10, 0x1ac(r1)
    addi r7, r1, 0xc
    stfs f1, 0x6c(r1)
    addi r8, r1, 0x8
    lwz r9, 0x1a4(r1)
    stfs f2, 0x70(r1)
    stfs f0, 0x74(r1)
    stfs f1, -0x8000(r31)
    lfs f0, 0x70(r1)
    stfd f26, 0x198(r1)
    stfs f0, -0x8000(r31)
    lwz r0, 0x19c(r1)
    lfs f0, 0x74(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x5c(r25)
    fmuls f0, f23, f0
    stb r10, -0x8000(r31)
    stb r9, -0x8000(r31)
    fctiwz f0, f0
    stb r0, -0x8000(r31)
    stfd f0, 0x1b0(r1)
    lwz r0, 0x1b4(r1)
    stb r0, -0x8000(r31)
    lfs f2, 0x70(r1)
    lfs f3, 0x74(r1)
    bl GXProject
    lfs f1, 0x10(r1)
    lfs f0, 0xc(r1)
    fdivs f1, f1, f27
    fdivs f0, f0, f28
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_8015FF6C
    lfs f2, 0x60(r25)
    lis r3, 0xcc01
    lwz r5, lbl_8027703C(r13)
    fadds f2, f2, f16
    lfs f6, 0x68(r25)
    lfs f3, 0x64(r25)
    lfsx f7, r5, r29
    fctiwz f2, f2
    lfsx f4, r5, r28
    stfd f2, 0x1d0(r1)
    lwz r4, 0x1d4(r1)
    addi r0, r4, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r4, r0, 2, 16, 29
    rlwinm r0, r6, 2, 16, 29
    lfsx f5, r5, r4
    lfsx f2, r5, r0
    fmuls f5, f6, f5
    fmuls f2, f3, f2
    fmuls f3, f7, f5
    fmadds f1, f4, f2, f1
    fadds f0, f0, f3
    stfs f1, -0x8000(r3)
    stfs f0, -0x8000(r3)
    b lbl_8015FFC0
lbl_8015FF6C:
    lfs f2, 0x60(r25)
    lis r3, 0xcc01
    lwz r5, lbl_8027703C(r13)
    fadds f3, f2, f16
    lfs f5, 0x68(r25)
    lfs f2, 0x64(r25)
    lfsx f6, r5, r29
    fctiwz f4, f3
    lfsx f3, r5, r28
    stfd f4, 0x1d0(r1)
    lwz r4, 0x1d4(r1)
    addi r0, r4, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f7, r5, r0
    fmuls f4, f5, f7
    fmuls f2, f2, f7
    fmuls f4, f6, f4
    fmadds f1, f3, f2, f1
    fadds f0, f0, f4
    stfs f1, -0x8000(r3)
    stfs f0, -0x8000(r3)
lbl_8015FFC0:
    lwz r6, lbl_8027703C(r13)
    addi r3, r1, 0xf8
    addi r4, r1, 0x60
    addi r5, r1, 0x6c
    lfsx f2, r6, r28
    lfsx f1, r6, r29
    fmuls f3, f2, f15
    fmuls f0, f1, f15
    stfs f1, 0x6c(r1)
    stfs f2, 0x70(r1)
    stfs f19, 0x74(r1)
    stfs f0, 0x60(r1)
    stfs f3, 0x64(r1)
    stfs f19, 0x68(r1)
    bl PSMTXMultVecSR
    lfs f0, 0x6c(r1)
    addi r3, r1, 0x128
    lfs f2, 0x70(r1)
    addi r4, r1, 0xb8
    fadds f1, f0, f20
    lfs f0, 0x74(r1)
    fadds f2, f2, f21
    stfd f30, 0x1c8(r1)
    fadds f0, f0, f22
    addi r5, r1, 0x78
    stfd f31, 0x1c0(r1)
    addi r6, r1, 0x10
    lwz r10, 0x1cc(r1)
    addi r7, r1, 0xc
    stfs f1, 0x6c(r1)
    addi r8, r1, 0x8
    lwz r9, 0x1c4(r1)
    stfs f2, 0x70(r1)
    stfs f0, 0x74(r1)
    stfs f1, -0x8000(r31)
    lfs f0, 0x70(r1)
    stfs f0, -0x8000(r31)
    lfd f0, 0x1f0(r1)
    lfs f2, 0x74(r1)
    stfd f0, 0x1b8(r1)
    stfs f2, -0x8000(r31)
    lwz r0, 0x1bc(r1)
    lfs f0, 0x5c(r25)
    fmuls f0, f29, f0
    stb r10, -0x8000(r31)
    stb r9, -0x8000(r31)
    fctiwz f0, f0
    stb r0, -0x8000(r31)
    stfd f0, 0x1d0(r1)
    lwz r0, 0x1d4(r1)
    stb r0, -0x8000(r31)
    lfs f2, 0x70(r1)
    lfs f3, 0x74(r1)
    bl GXProject
    lfs f1, 0x10(r1)
    lfs f0, 0xc(r1)
    fdivs f1, f1, f27
    fdivs f0, f0, f28
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_80160124
    lfs f2, 0x60(r25)
    lis r3, 0xcc01
    lwz r5, lbl_8027703C(r13)
    fadds f2, f2, f14
    lfs f6, 0x68(r25)
    lfs f3, 0x64(r25)
    lfsx f7, r5, r29
    fctiwz f2, f2
    lfsx f4, r5, r28
    stfd f2, 0x1d0(r1)
    lwz r4, 0x1d4(r1)
    addi r0, r4, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r4, r0, 2, 16, 29
    rlwinm r0, r6, 2, 16, 29
    lfsx f5, r5, r4
    lfsx f2, r5, r0
    fmuls f5, f6, f5
    fmuls f2, f3, f2
    fmuls f3, f7, f5
    fmadds f1, f4, f2, f1
    fadds f0, f0, f3
    stfs f1, -0x8000(r3)
    stfs f0, -0x8000(r3)
    b lbl_80160178
lbl_80160124:
    lfs f2, 0x60(r25)
    lis r3, 0xcc01
    lwz r5, lbl_8027703C(r13)
    fadds f3, f2, f14
    lfs f5, 0x68(r25)
    lfs f2, 0x64(r25)
    lfsx f6, r5, r29
    fctiwz f4, f3
    lfsx f3, r5, r28
    stfd f4, 0x1d0(r1)
    lwz r4, 0x1d4(r1)
    addi r0, r4, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f7, r5, r0
    fmuls f4, f5, f7
    fmuls f2, f2, f7
    fmuls f4, f6, f4
    fmadds f1, f3, f2, f1
    fadds f0, f0, f4
    stfs f1, -0x8000(r3)
    stfs f0, -0x8000(r3)
lbl_80160178:
    addi r27, r27, 0x1
lbl_8016017C:
    lwz r3, 0x14(r25)
    addi r0, r3, 0x1
    cmpw r27, r0
    blt lbl_8015FDA8
    addi r26, r26, 0x1
lbl_80160190:
    lwz r3, 0x18(r25)
    subi r0, r3, 0x1
    cmpw r26, r0
    blt lbl_8015F9B8
    psq_l f31, 0x338(r1), 0, 0
    lfd f31, 0x330(r1)
    psq_l f30, 0x328(r1), 0, 0
    lfd f30, 0x320(r1)
    psq_l f29, 0x318(r1), 0, 0
    lfd f29, 0x310(r1)
    psq_l f28, 0x308(r1), 0, 0
    lfd f28, 0x300(r1)
    psq_l f27, 0x2f8(r1), 0, 0
    lfd f27, 0x2f0(r1)
    psq_l f26, 0x2e8(r1), 0, 0
    lfd f26, 0x2e0(r1)
    psq_l f25, 0x2d8(r1), 0, 0
    lfd f25, 0x2d0(r1)
    psq_l f24, 0x2c8(r1), 0, 0
    lfd f24, 0x2c0(r1)
    psq_l f23, 0x2b8(r1), 0, 0
    lfd f23, 0x2b0(r1)
    psq_l f22, 0x2a8(r1), 0, 0
    lfd f22, 0x2a0(r1)
    psq_l f21, 0x298(r1), 0, 0
    lfd f21, 0x290(r1)
    psq_l f20, 0x288(r1), 0, 0
    lfd f20, 0x280(r1)
    psq_l f19, 0x278(r1), 0, 0
    lfd f19, 0x270(r1)
    psq_l f18, 0x268(r1), 0, 0
    lfd f18, 0x260(r1)
    psq_l f17, 0x258(r1), 0, 0
    lfd f17, 0x250(r1)
    psq_l f16, 0x248(r1), 0, 0
    lfd f16, 0x240(r1)
    psq_l f15, 0x238(r1), 0, 0
    lfd f15, 0x230(r1)
    psq_l f14, 0x228(r1), 0, 0
    lfd f14, 0x220(r1)
    lmw r25, 0x204(r1)
    lwz r0, 0x344(r1)
    mtlr r0
    addi r1, r1, 0x340
    blr
}

asm void fn_80160244() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    lwz r31, 0x2c(r3)
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    beq lbl_8016033C
    lwz r3, 0x4(r31)
    li r4, 0xc
    bl fn_80147F94
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8016032C
    li r3, 0xb
    bl fn_80085B2C
    mr r4, r3
    addi r3, r1, 0x8
    li r5, 0x140
    li r6, 0xf0
    li r7, 0x4
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    addi r3, r1, 0x8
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
    mr r3, r31
    bl fn_8015F3A4
lbl_8016032C:
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8016033C:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80160350() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 14, 14
    bne lbl_80160388
    lwz r3, 0x1c(r31)
    cmplwi r3, 0x0
    beq lbl_80160388
    addi r4, r31, 0x20
    addi r5, r31, 0x2c
    bl PSMTXMultVec
lbl_80160388:
    lfs f1, lbl_8027B5D4(r2)
    lis r0, 0x4330
    lfs f0, 0x6c(r31)
    stw r0, 0x10(r1)
    fmuls f0, f1, f0
    lfd f1, lbl_8027B5E8(r2)
    lfs f2, 0x60(r31)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0x60(r31)
    lfs f1, 0x74(r31)
    lfs f0, 0x78(r31)
    fsubs f0, f1, f0
    stfs f0, 0x74(r31)
    lwz r31, 0x1c(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801603EC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    beq lbl_801604E8
    clrlwi. r0, r4, 31
    beq lbl_80160420
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x8(r31)
    b lbl_8016070C
lbl_80160420:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_801604E0
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    lwz r6, 0x58(r5)
    cmpwi r6, 0x3e9
    bne lbl_80160450
    li r0, 0xf1
    stw r0, 0x8(r31)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_8016070C
lbl_80160450:
    lwz r3, 0x10(r31)
    cmplwi r3, 0x0
    beq lbl_801604E0
    lwz r3, 0x4(r3)
    lwz r4, 0x54(r5)
    addi r0, r3, 0x3e8
    cmpw r4, r0
    bne lbl_801604E0
    lwz r0, 0x50(r31)
    cmplw r6, r0
    bne lbl_801604E0
    lwz r0, 0x60(r5)
    cmpwi r0, 0x0
    bne lbl_801604BC
    lwz r0, 0x8(r31)
    cmpwi r0, 0x1
    beq lbl_801604B0
    bge lbl_801604D4
    cmpwi r0, 0x0
    bge lbl_801604A4
    b lbl_801604D4
lbl_801604A4:
    li r0, 0xf1
    stw r0, 0x8(r31)
    b lbl_801604D4
lbl_801604B0:
    li r0, 0xef
    stw r0, 0x8(r31)
    b lbl_801604D4
lbl_801604BC:
    sth r0, 0x4c(r31)
    lwz r0, 0x8(r31)
    cmpwi r0, 0xf0
    bne lbl_801604D4
    li r0, 0x1
    stw r0, 0x8(r31)
lbl_801604D4:
    bl TskReciveMsg
    li r3, 0x1
    b lbl_8016070C
lbl_801604E0:
    li r3, 0x0
    b lbl_8016070C
lbl_801604E8:
    lwz r0, 0x8(r31)
    cmpwi r0, 0xf1
    beq lbl_80160520
    lwz r3, 0x10(r31)
    addi r4, r31, 0x4
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_80160510
    li r0, 0xef
    stw r0, 0x8(r31)
lbl_80160510:
    cmpwi r3, 0x2
    bne lbl_80160520
    li r0, 0xf1
    stw r0, 0x8(r31)
lbl_80160520:
    lwz r0, 0x8(r31)
    cmpwi r0, 0xef
    beq lbl_80160660
    bge lbl_80160548
    cmpwi r0, 0x1
    beq lbl_80160598
    bge lbl_80160708
    cmpwi r0, 0x0
    bge lbl_80160558
    b lbl_80160708
lbl_80160548:
    cmpwi r0, 0xf1
    beq lbl_80160700
    bge lbl_80160708
    b lbl_80160678
lbl_80160558:
    addi r3, r31, 0x4
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80160570
    li r3, 0x0
    b lbl_8016070C
lbl_80160570:
    lha r3, 0x44(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x44(r31)
    bgt lbl_8016058C
    li r0, 0x1
    stw r0, 0x8(r31)
lbl_8016058C:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    beq lbl_80160708
lbl_80160598:
    addi r3, r31, 0x4
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_801605B0
    li r3, 0x0
    b lbl_8016070C
lbl_801605B0:
    mr r3, r31
    bl fn_80160350
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    ble lbl_80160604
    lwz r4, 0x48(r31)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x8(r1)
    lfd f2, lbl_8027B5F0(r2)
    stw r4, 0xc(r1)
    lfd f1, lbl_8027B5E8(r2)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x5c(r31)
    b lbl_8016060C
lbl_80160604:
    lfs f0, lbl_8027B5F8(r2)
    stfs f0, 0x5c(r31)
lbl_8016060C:
    lfs f1, 0x5c(r31)
    lfs f0, lbl_8027B5F8(r2)
    fcmpo cr0, f1, f0
    ble lbl_80160620
    stfs f0, 0x5c(r31)
lbl_80160620:
    lha r3, 0x4c(r31)
    cmpwi r3, -0x1
    ble lbl_80160634
    subi r0, r3, 0x1
    sth r0, 0x4c(r31)
lbl_80160634:
    lha r0, 0x4c(r31)
    cmpwi r0, 0x0
    bne lbl_80160648
    li r0, 0xef
    stw r0, 0x8(r31)
lbl_80160648:
    lwz r3, 0x48(r31)
    addi r0, r3, 0x1
    stw r0, 0x48(r31)
    lwz r0, 0x8(r31)
    cmpwi r0, 0x1
    beq lbl_80160708
lbl_80160660:
    li r3, 0xf0
    li r0, 0x0
    stw r3, 0x8(r31)
    lwz r3, 0x58(r31)
    sth r3, 0x4c(r31)
    stw r0, 0x50(r31)
lbl_80160678:
    addi r3, r31, 0x4
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80160690
    li r3, 0x0
    b lbl_8016070C
lbl_80160690:
    mr r3, r31
    bl fn_80160350
    lha r4, 0x4c(r31)
    lis r3, 0x4330
    lwz r0, 0x58(r31)
    xoris r4, r4, 0x8000
    stw r3, 0x10(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027B5E8(r2)
    stw r4, 0x14(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x5c(r31)
    lha r3, 0x4c(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x4c(r31)
    bge lbl_801606F4
    li r0, 0xf1
    stw r0, 0x8(r31)
lbl_801606F4:
    lwz r0, 0x8(r31)
    cmpwi r0, 0xf0
    beq lbl_80160708
lbl_80160700:
    lwz r3, 0xc(r31)
    bl fn_801D7E68
lbl_80160708:
    li r3, 0x0
lbl_8016070C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void call_zz_80014968_9() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl TskFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80160740() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, fn_801603EC@ha
    stw r0, 0x24(r1)
    addi r0, r5, fn_801603EC@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    mr r4, r0
    stw r28, 0x10(r1)
    mr r28, r3
    li r3, 0x10
    lwz r5, lbl_8027734C(r13)
    bl fn_80014F24
    mr. r30, r3
    bne lbl_8016078C
    li r3, 0x0
    b lbl_801607F8
lbl_8016078C:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80160244@ha
    li r5, 0x19
    addi r4, r4, fn_80160244@l
    mr r31, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, call_zz_80014968_9@ha
    mr r3, r31
    addi r5, r4, call_zz_80014968_9@l
    mr r6, r30
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r30
    li r4, 0x0
    li r5, 0x80
    bl memset
    stw r31, 0xc(r30)
    mr r3, r30
    lfs f0, lbl_8027B5F8(r2)
    stw r29, 0x4(r30)
    stw r28, 0x10(r30)
    stfs f0, 0x5c(r30)
lbl_801607F8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80160818() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r26, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    lwz r31, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r28, 0xd8(r3)
    lwz r27, 0x40(r31)
    lwz r30, 0x68(r3)
    beq lbl_80160B90
    bge lbl_80160874
    cmpwi r0, 0xa
    beq lbl_80160AAC
    bge lbl_80160868
    cmpwi r0, 0x0
    beq lbl_8016089C
    b lbl_80160B90
lbl_80160868:
    cmpwi r0, 0x32
    beq lbl_80160B90
    b lbl_80160B90
lbl_80160874:
    cmpwi r0, 0xf0
    beq lbl_80160B7C
    bge lbl_80160890
    cmpwi r0, 0xee
    beq lbl_80160B90
    bge lbl_80160B60
    b lbl_80160B90
lbl_80160890:
    cmpwi r0, 0xf2
    bge lbl_80160B90
    b lbl_80160B84
lbl_8016089C:
    lwz r4, 0x1b0(r27)
    addi r3, r1, 0x50
    lwz r0, 0xe8(r26)
    lwz r30, 0xec(r26)
    subf r25, r4, r0
    bl PSMTXIdentity
    subi r0, r30, 0x3ffe
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r27)
    li r5, 0x3
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f1, 0x1c(r3)
    lfd f0, lbl_8027B600(r2)
    lfs f2, 0xc(r3)
    fadd f3, f0, f1
    lfs f0, 0x2c(r3)
    stfs f2, 0x14(r1)
    addi r3, r1, 0x50
    frsp f3, f3
    stfs f2, 0x100(r26)
    stfs f1, 0x18(r1)
    stfs f3, 0x104(r26)
    stfs f0, 0x108(r26)
    lwz r5, 0x1b0(r31)
    lwz r0, 0xe8(r26)
    lwz r4, 0xec(r26)
    subf r30, r5, r0
    lwz r6, lbl_8027703C(r13)
    addi r5, r30, 0x2
    addi r0, r4, 0x2
    srawi r7, r5, 2
    lfs f2, 0xfc(r26)
    rlwinm r4, r7, 2, 16, 29
    srawi r5, r0, 2
    lfsx f1, r6, r4
    addi r0, r7, 0x1000
    rlwinm r7, r5, 2, 16, 29
    stfs f0, 0x1c(r1)
    fmuls f1, f2, f1
    lfsx f0, r6, r7
    addi r4, r5, 0x1000
    rlwinm r0, r0, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x118(r26)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0xfc(r26)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r26)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0xfc(r26)
    lfsx f1, r4, r0
    lfsx f0, r4, r7
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x120(r26)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r7, 0x3c(r28)
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    li r5, 0x0
    lwz r4, 0x0(r7)
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    ori r4, r4, 0x20
    stw r4, 0x0(r7)
    stw r30, 0xf0(r26)
    lwz r4, 0xec(r26)
    stw r4, 0xf4(r26)
    lwz r4, 0xf0(r26)
    neg r4, r4
    stw r4, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    stw r0, 0x188(r26)
    stw r31, 0x860(r3)
    lwz r3, 0x114(r27)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r5, lbl_8022342C@ha
    addi r4, r26, 0x198
    addi r8, r5, lbl_8022342C@l
    addi r7, r26, 0x10
    addi r6, r26, 0xb8
    stw r3, 0x864(r8)
    li r0, 0x0
    li r3, 0x10
    stw r4, 0x868(r8)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x86c(r8)
    stw r6, 0x870(r8)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r8)
    stw r6, 0x54(r8)
    bl TskSendMsgTOT
    b lbl_80160B90
lbl_80160AAC:
    lwz r3, 0x198(r26)
    cmplwi r3, 0x0
    beq lbl_80160AF0
    li r4, 0x0
    bl fn_80114AE4
    lfs f1, 0x1c(r3)
    lfd f0, lbl_8027B608(r2)
    lfs f2, 0xc(r3)
    fadd f3, f0, f1
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    frsp f3, f3
    stfs f2, 0x100(r26)
    stfs f1, 0xc(r1)
    stfs f3, 0x104(r26)
    stfs f0, 0x10(r1)
    stfs f0, 0x108(r26)
lbl_80160AF0:
    cmplwi r30, 0x0
    beq lbl_80160B90
    lwz r0, 0x144(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80160B90
    lis r3, lbl_8022342C@ha
    li r5, 0x0
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    stw r30, 0x860(r3)
    lwz r3, 0x114(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0xc
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r7)
    li r3, 0x10
    li r5, 0x1
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    li r0, 0x0
    stw r0, 0x68(r26)
    b lbl_80160B90
lbl_80160B60:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80160B90
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80160B90
lbl_80160B7C:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80160B84:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r26)
lbl_80160B90:
    mr r3, r29
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80160BA8() {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    stw r0, 0xc4(r1)
    stfd f31, 0xb0(r1)
    psq_st f31, 0xb8(r1), 0, 0
    stmw r25, 0x94(r1)
    mr r27, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    lwz r3, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r29, 0xd8(r27)
    lwz r28, 0x40(r3)
    mr r31, r3
    lwz r26, 0x68(r27)
    beq lbl_80160F0C
    bge lbl_80160C10
    cmpwi r0, 0xa
    beq lbl_80160DE0
    bge lbl_80160C04
    cmpwi r0, 0x0
    beq lbl_80160C38
    b lbl_80160F0C
lbl_80160C04:
    cmpwi r0, 0x32
    beq lbl_80160F0C
    b lbl_80160F0C
lbl_80160C10:
    cmpwi r0, 0xf0
    beq lbl_80160EF8
    bge lbl_80160C2C
    cmpwi r0, 0xee
    beq lbl_80160F0C
    bge lbl_80160EDC
    b lbl_80160F0C
lbl_80160C2C:
    cmpwi r0, 0xf2
    bge lbl_80160F0C
    b lbl_80160F00
lbl_80160C38:
    lwz r4, 0x1b0(r28)
    addi r3, r1, 0x5c
    lwz r0, 0xe8(r27)
    lwz r26, 0xec(r27)
    subf r25, r4, r0
    bl PSMTXIdentity
    subi r0, r26, 0x3ffe
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x2c
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x5c
    addi r3, r1, 0x2c
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x2c
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x5c
    addi r3, r1, 0x2c
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r28)
    li r5, 0x3
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f1, 0xc(r3)
    lfs f0, 0x1c(r3)
    lfs f31, 0x2c(r3)
    li r3, 0x0
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    stfs f31, 0x28(r1)
    bl fn_80062090
    lfs f0, 0x20(r1)
    addi r3, r1, 0x5c
    stfs f0, 0x100(r27)
    stfs f1, 0x104(r27)
    stfs f31, 0x108(r27)
    lwz r5, 0x1b0(r31)
    lwz r0, 0xe8(r27)
    lwz r4, 0xec(r27)
    subf r31, r5, r0
    lwz r6, lbl_8027703C(r13)
    addi r5, r31, 0x2
    addi r0, r4, 0x2
    srawi r8, r5, 2
    lfs f1, 0xfc(r27)
    rlwinm r4, r8, 2, 16, 29
    srawi r5, r0, 2
    lfsx f0, r6, r4
    addi r4, r5, 0x1000
    rlwinm r7, r5, 2, 16, 29
    addi r0, r8, 0x1000
    fmuls f1, f1, f0
    lfsx f0, r6, r7
    rlwinm r4, r4, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x118(r27)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0xfc(r27)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r27)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0xfc(r27)
    lfsx f1, r4, r0
    lfsx f0, r4, r7
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x120(r27)
    lwz r4, 0x3c(r29)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r4, 0x3c(r29)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    stw r31, 0xf0(r27)
    lwz r3, 0xec(r27)
    stw r3, 0xf4(r27)
    lwz r3, 0xf0(r27)
    neg r3, r3
    stw r3, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    stw r0, 0x188(r27)
    b lbl_80160F0C
lbl_80160DE0:
    cmplwi r26, 0x0
    beq lbl_80160F0C
    lwz r0, 0x144(r26)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80160F0C
    lwz r3, 0x114(r26)
    li r5, 0x0
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lwz r7, 0x114(r26)
    mr r28, r3
    li r5, 0x6
    li r6, -0x1
    lwz r4, 0x3c(r7)
    mr r3, r7
    bl fn_80114B0C
    lfs f4, 0x1c(r3)
    lis r4, lbl_8022342C@ha
    lfd f0, lbl_8027B610(r2)
    addi r4, r4, lbl_8022342C@l
    lfs f7, 0x1c(r28)
    fadd f0, f0, f4
    lfs f8, 0xc(r28)
    lfs f6, 0x2c(r28)
    lfs f5, 0xc(r3)
    fsub f2, f0, f7
    lfd f1, lbl_8027B618(r2)
    lfs f3, 0x2c(r3)
    lfs f0, lbl_8027B620(r2)
    fdiv f1, f2, f1
    stfs f8, 0x14(r1)
    stfs f7, 0x18(r1)
    stfs f6, 0x1c(r1)
    stfs f5, 0x8(r1)
    stfs f4, 0xc(r1)
    frsp f1, f1
    stfs f3, 0x10(r1)
    stw r26, 0x860(r4)
    fcmpo cr0, f1, f0
    stw r28, 0x864(r4)
    stfs f1, 0x460(r4)
    bge lbl_80160E90
    stfs f0, 0x460(r4)
lbl_80160E90:
    lwz r4, 0x4(r31)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    li r0, 0x3
    addi r6, r4, 0x1
    stw r0, 0x58(r5)
    li r3, 0x10
    li r4, 0x800
    stw r6, 0x54(r5)
    li r5, 0x1
    bl TskSendMsgTOT
    mr r3, r31
    li r4, 0x1
    bl fn_801147AC
    li r3, 0x0
    li r0, 0xf1
    stw r3, 0x68(r27)
    stw r0, 0xb8(r27)
    b lbl_80160F0C
lbl_80160EDC:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_80160F0C
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_80160F0C
lbl_80160EF8:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_80160F00:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r27)
lbl_80160F0C:
    mr r3, r30
    psq_l f31, 0xb8(r1), 0, 0
    lfd f31, 0xb0(r1)
    lmw r25, 0x94(r1)
    lwz r0, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void fn_80160F2C() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stmw r25, 0x84(r1)
    mr r27, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    lwz r31, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r28, 0xd8(r3)
    lwz r30, 0x40(r31)
    beq lbl_801612CC
    bge lbl_80160F8C
    cmpwi r0, 0xa
    beq lbl_801612CC
    bge lbl_80160F80
    cmpwi r0, 0x0
    beq lbl_80160FB4
    b lbl_801612CC
lbl_80160F80:
    cmpwi r0, 0x32
    beq lbl_801612CC
    b lbl_801612CC
lbl_80160F8C:
    cmpwi r0, 0xf0
    beq lbl_801612B8
    bge lbl_80160FA8
    cmpwi r0, 0xee
    beq lbl_801612CC
    bge lbl_8016129C
    b lbl_801612CC
lbl_80160FA8:
    cmpwi r0, 0xf2
    bge lbl_801612CC
    b lbl_801612C0
lbl_80160FB4:
    lwz r4, 0x1b0(r30)
    addi r3, r1, 0x44
    lwz r0, 0xe8(r27)
    lwz r26, 0xec(r27)
    subf r25, r4, r0
    bl PSMTXIdentity
    subi r0, r26, 0x3ffe
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r30)
    li r5, 0x3
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f0, 0xc(r3)
    stfs f0, 0x8(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0xc(r1)
    lfs f31, 0x2c(r3)
    li r3, 0x0
    stfs f31, 0x10(r1)
    bl fn_80062090
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    stfs f0, 0x100(r27)
    stfs f1, 0x104(r27)
    stfs f31, 0x108(r27)
    lwz r5, 0x1b0(r31)
    lwz r0, 0xe8(r27)
    lwz r4, 0xec(r27)
    subf r30, r5, r0
    lwz r6, lbl_8027703C(r13)
    addi r5, r30, 0x2
    addi r0, r4, 0x2
    srawi r8, r5, 2
    lfs f1, 0xfc(r27)
    rlwinm r4, r8, 2, 16, 29
    srawi r5, r0, 2
    lfsx f0, r6, r4
    addi r4, r5, 0x1000
    rlwinm r7, r5, 2, 16, 29
    addi r0, r8, 0x1000
    fmuls f1, f1, f0
    lfsx f0, r6, r7
    rlwinm r4, r4, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x118(r27)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0xfc(r27)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r27)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0xfc(r27)
    lfsx f1, r4, r0
    lfsx f0, r4, r7
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x120(r27)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r7, 0x3c(r28)
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    li r5, 0x0
    lwz r4, 0x0(r7)
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    ori r4, r4, 0x20
    stw r4, 0x0(r7)
    stw r30, 0xf0(r27)
    lwz r4, 0xec(r27)
    stw r4, 0xf4(r27)
    lwz r4, 0xf0(r27)
    neg r4, r4
    stw r4, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    stw r0, 0x188(r27)
    stw r31, 0x860(r3)
    lwz r3, 0x114(r31)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f1, lbl_8027B624(r2)
    lis r4, lbl_8022342C@ha
    lfs f0, lbl_8027B628(r2)
    addi r30, r4, lbl_8022342C@l
    addi r7, r27, 0x10
    addi r6, r27, 0xb8
    li r0, 0x0
    addi r4, r1, 0x8
    stw r3, 0x864(r30)
    mr r5, r4
    stw r7, 0x86c(r30)
    stw r6, 0x870(r30)
    stw r0, 0x64(r30)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSMTXMultVecSR
    lfs f2, 0x100(r27)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x8(r1)
    addi r28, r3, lbl_8022342C@l
    lfs f1, 0xc(r1)
    li r0, 0x6
    fadds f2, f2, f0
    lfs f0, 0x10(r1)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stfs f2, 0xae0(r28)
    lfs f2, 0x104(r27)
    fadds f1, f2, f1
    stfs f1, 0xae4(r28)
    lfs f1, 0x108(r27)
    fadds f0, f1, f0
    stfs f0, 0xae8(r28)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r28)
    stw r6, 0x54(r28)
    bl TskSendMsgTOT
    lfs f1, lbl_8027B624(r2)
    li r0, 0x1
    lfs f0, lbl_8027B62C(r2)
    addi r4, r1, 0x8
    stw r0, 0x64(r30)
    mr r5, r4
    lwz r3, 0x864(r30)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSMTXMultVecSR
    lfs f2, 0x100(r27)
    li r0, 0x6
    lfs f0, 0x8(r1)
    li r3, 0x10
    lfs f1, 0xc(r1)
    li r4, 0x800
    fadds f2, f2, f0
    lfs f0, 0x10(r1)
    li r5, 0x1
    stfs f2, 0xae0(r28)
    lfs f2, 0x104(r27)
    fadds f1, f2, f1
    stfs f1, 0xae4(r28)
    lfs f1, 0x108(r27)
    fadds f0, f1, f0
    stfs f0, 0xae8(r28)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r28)
    stw r6, 0x54(r28)
    bl TskSendMsgTOT
    b lbl_801612CC
lbl_8016129C:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_801612CC
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_801612CC
lbl_801612B8:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_801612C0:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r27)
lbl_801612CC:
    mr r3, r29
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    lmw r25, 0x84(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_801612EC() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stmw r25, 0x84(r1)
    mr r27, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    lwz r30, 0xc8(r3)
    cmpwi r0, 0x32
    lwz r28, 0xd8(r3)
    lwz r31, 0x40(r30)
    beq lbl_8016164C
    bge lbl_80161358
    cmpwi r0, 0xf
    beq lbl_8016152C
    bge lbl_8016134C
    cmpwi r0, 0xa
    beq lbl_8016164C
    bge lbl_8016164C
    cmpwi r0, 0x0
    beq lbl_80161384
    b lbl_8016164C
lbl_8016134C:
    cmpwi r0, 0x14
    beq lbl_8016164C
    b lbl_8016164C
lbl_80161358:
    cmpwi r0, 0xef
    beq lbl_8016161C
    bge lbl_80161374
    cmpwi r0, 0x3c
    beq lbl_8016164C
    blt lbl_8016164C
    b lbl_8016164C
lbl_80161374:
    cmpwi r0, 0xf1
    beq lbl_80161640
    bge lbl_8016164C
    b lbl_80161638
lbl_80161384:
    lwz r4, 0x1b0(r31)
    addi r3, r1, 0x44
    lwz r0, 0xe8(r27)
    lwz r26, 0xec(r27)
    subf r25, r4, r0
    bl PSMTXIdentity
    subi r0, r26, 0x3ffe
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r31)
    li r5, 0x3
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f1, 0xc(r3)
    lfs f0, 0x1c(r3)
    lfs f31, 0x2c(r3)
    li r3, 0x0
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f31, 0x10(r1)
    bl fn_80062090
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    stfs f0, 0x100(r27)
    stfs f1, 0x104(r27)
    stfs f31, 0x108(r27)
    lwz r5, 0x1b0(r30)
    lwz r0, 0xe8(r27)
    lwz r4, 0xec(r27)
    subf r30, r5, r0
    lwz r6, lbl_8027703C(r13)
    addi r5, r30, 0x2
    addi r0, r4, 0x2
    srawi r8, r5, 2
    lfs f1, 0xfc(r27)
    rlwinm r4, r8, 2, 16, 29
    srawi r5, r0, 2
    lfsx f0, r6, r4
    addi r4, r5, 0x1000
    rlwinm r7, r5, 2, 16, 29
    addi r0, r8, 0x1000
    fmuls f1, f1, f0
    lfsx f0, r6, r7
    rlwinm r4, r4, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x118(r27)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0xfc(r27)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r27)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0xfc(r27)
    lfsx f1, r4, r0
    lfsx f0, r4, r7
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x120(r27)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r4, 0x3c(r28)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    stw r30, 0xf0(r27)
    lwz r3, 0xec(r27)
    stw r3, 0xf4(r27)
    lwz r3, 0xf0(r27)
    neg r3, r3
    stw r3, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    stw r0, 0x188(r27)
    b lbl_8016164C
lbl_8016152C:
    lis r3, lbl_8022342C@ha
    addi r7, r27, 0x10
    addi r31, r3, lbl_8022342C@l
    addi r6, r27, 0xb8
    li r4, 0x0
    stw r30, 0x860(r31)
    li r0, 0x8
    li r3, 0x10
    stw r4, 0x864(r31)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x86c(r31)
    stw r6, 0x870(r31)
    lfs f0, 0x100(r27)
    stfs f0, 0xae0(r31)
    lfs f0, 0x104(r27)
    stfs f0, 0xae4(r31)
    lfs f0, 0x108(r27)
    stfs f0, 0xae8(r31)
    lwz r6, 0x4(r30)
    addi r6, r6, 0x1
    stw r0, 0x58(r31)
    stw r6, 0x54(r31)
    bl TskSendMsgTOT
    stw r30, 0x860(r31)
    mr r3, r28
    li r4, 0x0
    bl fn_80114AE4
    lis r4, lbl_8022342C@ha
    lfs f1, lbl_8027B630(r2)
    addi r28, r4, lbl_8022342C@l
    lfs f0, lbl_8027B634(r2)
    stw r3, 0x864(r31)
    li r0, 0x7
    li r3, 0x10
    li r4, 0x800
    stfs f1, 0x460(r28)
    li r5, 0x1
    stfs f0, 0x464(r28)
    lwz r6, 0x4(r30)
    addi r6, r6, 0x1
    stw r0, 0x58(r31)
    stw r6, 0x54(r31)
    bl TskSendMsgTOT
    lfs f1, lbl_8027B638(r2)
    li r0, 0x7
    lfs f0, lbl_8027B63C(r2)
    li r3, 0x10
    stfs f1, 0x460(r28)
    li r4, 0x800
    li r5, 0x1
    stfs f0, 0x464(r28)
    lwz r6, 0x4(r30)
    addi r6, r6, 0x1
    stw r0, 0x58(r31)
    stw r6, 0x54(r31)
    bl TskSendMsgTOT
    li r0, 0x14
    stw r0, 0xb8(r27)
    b lbl_8016164C
lbl_8016161C:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_8016164C
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_8016164C
lbl_80161638:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_80161640:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r27)
lbl_8016164C:
    mr r3, r29
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    lmw r25, 0x84(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8016166C() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r24, 0x80(r1)
    mr r26, r3
    li r30, 0x0
    addi r31, r26, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x3c
    beq lbl_80161A48
    bge lbl_801616C8
    cmpwi r0, 0x28
    beq lbl_80161A48
    bge lbl_801616BC
    cmpwi r0, 0xa
    beq lbl_80161A3C
    bge lbl_80161AE0
    cmpwi r0, 0x0
    beq lbl_801616F4
    b lbl_80161AE0
lbl_801616BC:
    cmpwi r0, 0x32
    beq lbl_80161A48
    b lbl_80161AE0
lbl_801616C8:
    cmpwi r0, 0xef
    beq lbl_80161AB0
    bge lbl_801616E4
    cmpwi r0, 0x46
    beq lbl_80161AE0
    blt lbl_80161AE0
    b lbl_80161AE0
lbl_801616E4:
    cmpwi r0, 0xf1
    beq lbl_80161AD4
    bge lbl_80161AE0
    b lbl_80161ACC
lbl_801616F4:
    lwz r3, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r4, 0x954(r3)
    mr r29, r3
    cmplwi r4, 0x0
    bne lbl_80161710
    lwz r4, 0x40(r3)
lbl_80161710:
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80161724
    mr r3, r4
    b lbl_80161728
lbl_80161724:
    mr r3, r29
lbl_80161728:
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_80161760
    lwz r24, 0x24(r31)
    b lbl_8016176C
lbl_80161760:
    lwz r3, 0x1b0(r29)
    lwz r0, 0x24(r31)
    subf r24, r3, r0
lbl_8016176C:
    lwz r0, 0x28(r31)
    addi r3, r1, 0x14
    lwz r6, lbl_8027703C(r13)
    li r4, 0x58
    subfic r5, r0, 0x4000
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
    addi r0, r24, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r25, r5, 2, 16, 29
    rlwinm r24, r0, 2, 16, 29
    lfsx f1, r6, r25
    lfsx f2, r6, r24
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x14
    lfs f7, 0xc(r27)
    lfsx f0, r4, r25
    lfs f2, 0x74(r31)
    lfs f6, 0x1c(r27)
    fneg f1, f0
    fmuls f3, f2, f0
    lfsx f4, r4, r24
    lfs f5, 0x6c(r31)
    fmuls f0, f2, f4
    lfs f2, 0x70(r31)
    fmadds f3, f5, f4, f3
    lfs f4, 0x2c(r27)
    fadds f2, f6, f2
    fmadds f0, f5, f1, f0
    fadds f1, f7, f3
    stfs f6, 0xc(r1)
    stfs f7, 0x8(r1)
    fadds f3, f4, f0
    stfs f1, 0x3c(r31)
    stfs f4, 0x10(r1)
    stfs f2, 0x40(r31)
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f3, 0x44(r31)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0x10(r1)
    stfs f1, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r6, 0x3c(r28)
    li r0, 0x0
    lfs f1, lbl_8027B640(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x1
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r29)
    lwz r6, 0x24(r31)
    lwz r5, 0x28(r31)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f2, 0x38(r31)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f0, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f2, f2, f0
    lfsx f0, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r31)
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f0, r7, r6
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r6, r5
    lfsx f0, r6, r8
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r31)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    subf r5, r6, r5
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027B624(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lfs f1, lbl_8027B644(r2)
    lfs f0, lbl_8027B624(r2)
    stfs f1, 0x64(r31)
    lwz r3, 0x3c(r28)
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r28)
    stfs f0, 0xe8(r3)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x78(r1)
    addze r3, r3
    lfd f2, lbl_8027B650(r2)
    subi r0, r3, 0x2000
    lfs f0, lbl_8027B648(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0x3c(r28)
    stw r0, 0x7c(r1)
    lfd f1, 0x78(r1)
    fsubs f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    b lbl_80161AE0
lbl_80161A3C:
    mr r3, r31
    bl fn_8010C448
    b lbl_80161AE0
lbl_80161A48:
    lis r3, lbl_8022342C@ha
    lwz r8, 0x4(r31)
    lwz r6, 0x14(r31)
    addi r7, r3, lbl_8022342C@l
    li r0, 0x0
    li r3, 0x10
    stw r8, 0x860(r7)
    li r4, 0x800
    li r5, 0x1
    lwz r6, 0x3c(r6)
    lfs f0, 0x14(r6)
    stfs f0, 0x460(r7)
    lfs f0, 0x3c(r31)
    stfs f0, 0xae0(r7)
    lfs f0, 0x40(r31)
    stfs f0, 0xae4(r7)
    lfs f0, 0x44(r31)
    stfs f0, 0xae8(r7)
    lwz r6, 0x4(r8)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    li r0, 0xf0
    stw r0, 0xb8(r26)
    b lbl_80161AE0
lbl_80161AB0:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80161AE0
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80161AE0
lbl_80161ACC:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80161AD4:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_80161AE0:
    mr r3, r30
    lmw r24, 0x80(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80161AF8() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r27, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    lwz r31, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r28, 0xd8(r3)
    lwz r30, 0x40(r31)
    lwz r26, 0x68(r3)
    beq lbl_80161E58
    bge lbl_80161B54
    cmpwi r0, 0xa
    beq lbl_80161D8C
    bge lbl_80161B48
    cmpwi r0, 0x0
    beq lbl_80161B7C
    b lbl_80161E58
lbl_80161B48:
    cmpwi r0, 0x32
    beq lbl_80161E58
    b lbl_80161E58
lbl_80161B54:
    cmpwi r0, 0xf0
    beq lbl_80161E44
    bge lbl_80161B70
    cmpwi r0, 0xee
    beq lbl_80161E58
    bge lbl_80161E28
    b lbl_80161E58
lbl_80161B70:
    cmpwi r0, 0xf2
    bge lbl_80161E58
    b lbl_80161E4C
lbl_80161B7C:
    lwz r4, 0x1b0(r30)
    addi r3, r1, 0x44
    lwz r0, 0xe8(r27)
    lwz r26, 0xec(r27)
    subf r25, r4, r0
    bl PSMTXIdentity
    subi r0, r26, 0x3ffe
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r30)
    li r5, 0x3
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f1, 0x1c(r3)
    lfd f0, lbl_8027B658(r2)
    lfs f2, 0xc(r3)
    fadd f3, f0, f1
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    addi r3, r1, 0x44
    frsp f3, f3
    stfs f2, 0x100(r27)
    stfs f1, 0xc(r1)
    stfs f3, 0x104(r27)
    stfs f0, 0x108(r27)
    lwz r5, 0x1b0(r31)
    lwz r0, 0xe8(r27)
    lwz r4, 0xec(r27)
    subf r30, r5, r0
    lwz r6, lbl_8027703C(r13)
    addi r5, r30, 0x2
    addi r0, r4, 0x2
    srawi r7, r5, 2
    lfs f2, 0xfc(r27)
    rlwinm r4, r7, 2, 16, 29
    srawi r5, r0, 2
    lfsx f1, r6, r4
    addi r0, r7, 0x1000
    rlwinm r7, r5, 2, 16, 29
    stfs f0, 0x10(r1)
    fmuls f1, f2, f1
    lfsx f0, r6, r7
    addi r4, r5, 0x1000
    rlwinm r0, r0, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x118(r27)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0xfc(r27)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r27)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0xfc(r27)
    lfsx f1, r4, r0
    lfsx f0, r4, r7
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x120(r27)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r7, 0x3c(r28)
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    li r5, 0x0
    lwz r4, 0x0(r7)
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    ori r4, r4, 0x20
    stw r4, 0x0(r7)
    stw r30, 0xf0(r27)
    lwz r4, 0xec(r27)
    stw r4, 0xf4(r27)
    lwz r4, 0xf0(r27)
    neg r4, r4
    stw r4, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    stw r0, 0x188(r27)
    stw r31, 0x860(r3)
    lwz r3, 0x114(r31)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r5, lbl_8022342C@ha
    addi r4, r27, 0x198
    addi r8, r5, lbl_8022342C@l
    addi r7, r27, 0x10
    addi r6, r27, 0xb8
    stw r3, 0x864(r8)
    li r0, 0x2
    li r3, 0x10
    stw r4, 0x868(r8)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x86c(r8)
    stw r6, 0x870(r8)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r8)
    stw r6, 0x54(r8)
    bl TskSendMsgTOT
    b lbl_80161E58
lbl_80161D8C:
    lwz r3, 0x198(r27)
    cmplwi r3, 0x0
    beq lbl_80161DB8
    li r4, 0xa
    bl fn_80114AE4
    lfs f0, 0xc(r3)
    stfs f0, 0x100(r27)
    lfs f0, 0x1c(r3)
    stfs f0, 0x104(r27)
    lfs f0, 0x2c(r3)
    stfs f0, 0x108(r27)
lbl_80161DB8:
    cmplwi r26, 0x0
    beq lbl_80161E58
    lwz r0, 0x144(r26)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80161E58
    lis r3, lbl_8022342C@ha
    li r5, 0x0
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    stw r26, 0x860(r3)
    lwz r3, 0x114(r26)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0xc
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r7)
    li r3, 0x10
    li r5, 0x1
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    li r0, 0x0
    stw r0, 0x68(r27)
    b lbl_80161E58
lbl_80161E28:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_80161E58
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_80161E58
lbl_80161E44:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_80161E4C:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r27)
lbl_80161E58:
    mr r3, r29
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80161E70() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r24, 0x80(r1)
    mr r26, r3
    li r30, 0x0
    addi r31, r26, 0xc4
    lwz r0, 0xb8(r3)
    lwz r4, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r29, 0xd8(r3)
    lwz r7, 0x68(r3)
    mr r28, r4
    beq lbl_801623A0
    bge lbl_80161EDC
    cmpwi r0, 0x28
    beq lbl_801622A0
    bge lbl_80161ED0
    cmpwi r0, 0xa
    beq lbl_80162294
    bge lbl_801623A0
    cmpwi r0, 0x0
    beq lbl_80161F08
    b lbl_801623A0
lbl_80161ED0:
    cmpwi r0, 0x32
    beq lbl_801623A0
    b lbl_801623A0
lbl_80161EDC:
    cmpwi r0, 0xef
    beq lbl_80162370
    bge lbl_80161EF8
    cmpwi r0, 0x46
    beq lbl_801623A0
    blt lbl_801623A0
    b lbl_801623A0
lbl_80161EF8:
    cmpwi r0, 0xf1
    beq lbl_80162394
    bge lbl_801623A0
    b lbl_8016238C
lbl_80161F08:
    lwz r3, 0x954(r4)
    cmplwi r3, 0x0
    bne lbl_80161F18
    lwz r3, 0x40(r4)
lbl_80161F18:
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80161F28
    b lbl_80161F2C
lbl_80161F28:
    mr r3, r28
lbl_80161F2C:
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_80161F64
    lwz r24, 0x24(r31)
    b lbl_80161F70
lbl_80161F64:
    lwz r3, 0x1b0(r28)
    lwz r0, 0x24(r31)
    subf r24, r3, r0
lbl_80161F70:
    lwz r0, 0x28(r31)
    addi r3, r1, 0x14
    lwz r6, lbl_8027703C(r13)
    li r4, 0x58
    subfic r5, r0, 0x4000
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
    addi r0, r24, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r25, r5, 2, 16, 29
    rlwinm r24, r0, 2, 16, 29
    lfsx f1, r6, r25
    lfsx f2, r6, r24
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x14
    lfs f7, 0xc(r27)
    lfsx f0, r4, r25
    lfs f2, 0x74(r31)
    lfs f6, 0x1c(r27)
    fneg f1, f0
    fmuls f3, f2, f0
    lfsx f4, r4, r24
    lfs f5, 0x6c(r31)
    fmuls f0, f2, f4
    lfs f2, 0x70(r31)
    fmadds f3, f5, f4, f3
    lfs f4, 0x2c(r27)
    fadds f2, f6, f2
    fmadds f0, f5, f1, f0
    fadds f1, f7, f3
    stfs f6, 0xc(r1)
    stfs f7, 0x8(r1)
    fadds f3, f4, f0
    stfs f1, 0x3c(r31)
    stfs f4, 0x10(r1)
    stfs f2, 0x40(r31)
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f3, 0x44(r31)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0x10(r1)
    stfs f1, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r29)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r6, 0x3c(r29)
    li r0, 0x0
    lfs f1, lbl_8027B660(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x1
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r28)
    lwz r6, 0x24(r31)
    lwz r5, 0x28(r31)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f2, 0x38(r31)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f0, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f2, f2, f0
    lfsx f0, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r31)
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f0, r7, r6
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r6, r5
    lfsx f0, r6, r8
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r31)
    lwz r6, 0x1b0(r28)
    lwz r5, 0x24(r31)
    subf r5, r6, r5
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027B664(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lfs f1, lbl_8027B668(r2)
    lfs f0, lbl_8027B664(r2)
    stfs f1, 0x64(r31)
    lwz r3, 0x3c(r29)
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r29)
    stfs f0, 0xe8(r3)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r4, r3, 16
    stw r0, 0x78(r1)
    addze r4, r4
    lis r3, lbl_8022342C@ha
    subi r4, r4, 0x2000
    lfd f2, lbl_8027B670(r2)
    xoris r0, r4, 0x8000
    addi r10, r3, lbl_8022342C@l
    stw r0, 0x7c(r1)
    addi r8, r31, 0xd4
    lfs f0, lbl_8027B66C(r2)
    addi r7, r26, 0x10
    lfd f1, 0x78(r1)
    addi r6, r26, 0xb8
    lwz r9, 0x3c(r29)
    li r0, 0xb
    fsubs f1, f1, f2
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    fmuls f0, f0, f1
    stfs f0, 0x1a4(r9)
    lwz r11, 0x3c(r29)
    lwz r9, 0x0(r11)
    ori r9, r9, 0x4
    stw r9, 0x0(r11)
    lwz r11, 0x3c(r29)
    lwz r9, 0xb4(r11)
    ori r9, r9, 0x4
    stw r9, 0xb4(r11)
    lwz r11, 0x3c(r29)
    lwz r9, 0x168(r11)
    ori r9, r9, 0x4
    stw r9, 0x168(r11)
    stw r28, 0x860(r10)
    lwz r9, 0x3c(r29)
    addi r9, r9, 0x74
    stw r8, 0x868(r10)
    stw r9, 0x864(r10)
    stw r7, 0x86c(r10)
    stw r6, 0x870(r10)
    lwz r6, 0x4(r28)
    addi r6, r6, 0x1
    stw r0, 0x58(r10)
    stw r6, 0x54(r10)
    bl TskSendMsgTOT
    b lbl_801623A0
lbl_80162294:
    mr r3, r31
    bl fn_8010C448
    b lbl_801623A0
lbl_801622A0:
    cmplwi r7, 0x0
    beq lbl_80162364
    lis r3, lbl_8022342C@ha
    li r5, 0x4
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    stw r4, 0x860(r3)
    stw r7, 0x864(r3)
    lwz r3, 0x114(r7)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x868(r4)
    addi r3, r31, 0x54
    lfs f0, 0x3c(r31)
    stfs f0, 0xae0(r4)
    lfs f0, 0x40(r31)
    stfs f0, 0xae4(r4)
    lfs f0, 0x44(r31)
    stfs f0, 0xae8(r4)
    bl PSVECMag
    lfs f0, lbl_8027B664(r2)
    fcmpu cr0, f0, f1
    beq lbl_80162338
    lfs f2, lbl_8027B660(r2)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x54(r31)
    addi r3, r3, lbl_8022342C@l
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0xaf0(r3)
    lfs f0, 0x58(r31)
    fmuls f0, f0, f1
    stfs f0, 0xaf4(r3)
    lfs f0, 0x5c(r31)
    fmuls f0, f0, f1
    stfs f0, 0xaf8(r3)
lbl_80162338:
    lwz r4, 0x4(r28)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    li r0, 0xd
    addi r6, r4, 0x1
    stw r0, 0x58(r5)
    li r3, 0x10
    li r4, 0x800
    stw r6, 0x54(r5)
    li r5, 0x1
    bl TskSendMsgTOT
lbl_80162364:
    li r0, 0xa
    stw r0, 0xb8(r26)
    b lbl_801623A0
lbl_80162370:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_801623A0
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_801623A0
lbl_8016238C:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80162394:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_801623A0:
    mr r3, r30
    lmw r24, 0x80(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_801623B8() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r24, 0x80(r1)
    mr r26, r3
    li r30, 0x0
    addi r31, r26, 0xc4
    lwz r0, 0xb8(r3)
    lwz r5, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r29, 0xd8(r3)
    lwz r3, 0x68(r3)
    mr r28, r5
    beq lbl_80162840
    bge lbl_80162424
    cmpwi r0, 0x28
    beq lbl_80162794
    bge lbl_80162418
    cmpwi r0, 0xa
    beq lbl_80162788
    bge lbl_80162914
    cmpwi r0, 0x0
    beq lbl_80162450
    b lbl_80162914
lbl_80162418:
    cmpwi r0, 0x32
    beq lbl_80162840
    b lbl_80162914
lbl_80162424:
    cmpwi r0, 0xef
    beq lbl_801628E4
    bge lbl_80162440
    cmpwi r0, 0x46
    beq lbl_80162914
    blt lbl_80162914
    b lbl_80162914
lbl_80162440:
    cmpwi r0, 0xf1
    beq lbl_80162908
    bge lbl_80162914
    b lbl_80162900
lbl_80162450:
    lwz r3, 0x954(r5)
    cmplwi r3, 0x0
    bne lbl_80162460
    lwz r3, 0x40(r5)
lbl_80162460:
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80162470
    b lbl_80162474
lbl_80162470:
    mr r3, r28
lbl_80162474:
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801624AC
    lwz r24, 0x24(r31)
    b lbl_801624B8
lbl_801624AC:
    lwz r3, 0x1b0(r28)
    lwz r0, 0x24(r31)
    subf r24, r3, r0
lbl_801624B8:
    lwz r0, 0x28(r31)
    addi r3, r1, 0x14
    lwz r6, lbl_8027703C(r13)
    li r4, 0x58
    subfic r5, r0, 0x4000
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
    addi r0, r24, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r25, r5, 2, 16, 29
    rlwinm r24, r0, 2, 16, 29
    lfsx f1, r6, r25
    lfsx f2, r6, r24
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x14
    lfs f7, 0xc(r27)
    lfsx f0, r4, r25
    lfs f2, 0x74(r31)
    lfs f6, 0x1c(r27)
    fneg f1, f0
    fmuls f3, f2, f0
    lfsx f4, r4, r24
    lfs f5, 0x6c(r31)
    fmuls f0, f2, f4
    lfs f2, 0x70(r31)
    fmadds f3, f5, f4, f3
    lfs f4, 0x2c(r27)
    fadds f2, f6, f2
    fmadds f0, f5, f1, f0
    fadds f1, f7, f3
    stfs f6, 0xc(r1)
    stfs f7, 0x8(r1)
    fadds f3, f4, f0
    stfs f1, 0x3c(r31)
    stfs f4, 0x10(r1)
    stfs f2, 0x40(r31)
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f3, 0x44(r31)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0x10(r1)
    stfs f1, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r29)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r6, 0x3c(r29)
    li r0, 0x0
    lfs f1, lbl_8027B660(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x1
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r28)
    lwz r6, 0x24(r31)
    lwz r5, 0x28(r31)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f2, 0x38(r31)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f0, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f2, f2, f0
    lfsx f0, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r31)
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f0, r7, r6
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r6, r5
    lfsx f0, r6, r8
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r31)
    lwz r6, 0x1b0(r28)
    lwz r5, 0x24(r31)
    subf r5, r6, r5
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027B664(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lfs f1, lbl_8027B668(r2)
    lfs f0, lbl_8027B664(r2)
    stfs f1, 0x64(r31)
    lwz r3, 0x3c(r29)
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r29)
    stfs f0, 0xe8(r3)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x78(r1)
    addze r3, r3
    lfd f2, lbl_8027B670(r2)
    subi r0, r3, 0x2000
    lfs f0, lbl_8027B66C(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0x3c(r29)
    stw r0, 0x7c(r1)
    lfd f1, 0x78(r1)
    fsubs f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r29)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r29)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lwz r3, 0x3c(r29)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    b lbl_80162914
lbl_80162788:
    mr r3, r31
    bl fn_8010C448
    b lbl_80162914
lbl_80162794:
    cmplwi r3, 0x0
    beq lbl_80162834
    lis r4, lbl_8022342C@ha
    addi r3, r31, 0x54
    addi r4, r4, lbl_8022342C@l
    stw r5, 0x860(r4)
    lfs f0, 0x3c(r31)
    stfs f0, 0xae0(r4)
    lfs f0, 0x40(r31)
    stfs f0, 0xae4(r4)
    lfs f0, 0x44(r31)
    stfs f0, 0xae8(r4)
    bl PSVECMag
    lfs f0, lbl_8027B664(r2)
    fcmpu cr0, f0, f1
    beq lbl_80162808
    lfs f2, lbl_8027B660(r2)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x54(r31)
    addi r3, r3, lbl_8022342C@l
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0xaf0(r3)
    lfs f0, 0x58(r31)
    fmuls f0, f0, f1
    stfs f0, 0xaf4(r3)
    lfs f0, 0x5c(r31)
    fmuls f0, f0, f1
    stfs f0, 0xaf8(r3)
lbl_80162808:
    lwz r4, 0x4(r28)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    li r0, 0x8
    addi r6, r4, 0x1
    stw r0, 0x58(r5)
    li r3, 0x10
    li r4, 0x800
    stw r6, 0x54(r5)
    li r5, 0x1
    bl TskSendMsgTOT
lbl_80162834:
    li r0, 0xa
    stw r0, 0xb8(r26)
    b lbl_80162914
lbl_80162840:
    lis r4, lbl_8022342C@ha
    addi r3, r31, 0x54
    addi r4, r4, lbl_8022342C@l
    stw r28, 0x860(r4)
    lfs f0, 0x3c(r31)
    stfs f0, 0xae0(r4)
    lfs f0, 0x40(r31)
    stfs f0, 0xae4(r4)
    lfs f0, 0x44(r31)
    stfs f0, 0xae8(r4)
    bl PSVECMag
    lfs f0, lbl_8027B664(r2)
    fcmpu cr0, f0, f1
    beq lbl_801628AC
    lfs f2, lbl_8027B660(r2)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x54(r31)
    addi r3, r3, lbl_8022342C@l
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0xaf0(r3)
    lfs f0, 0x58(r31)
    fmuls f0, f0, f1
    stfs f0, 0xaf4(r3)
    lfs f0, 0x5c(r31)
    fmuls f0, f0, f1
    stfs f0, 0xaf8(r3)
lbl_801628AC:
    lwz r4, 0x4(r28)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    li r0, 0x9
    addi r6, r4, 0x1
    stw r0, 0x58(r5)
    li r3, 0x10
    li r4, 0x800
    stw r6, 0x54(r5)
    li r5, 0x1
    bl TskSendMsgTOT
    li r0, 0xf0
    stw r0, 0xb8(r26)
    b lbl_80162914
lbl_801628E4:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80162914
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80162914
lbl_80162900:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80162908:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_80162914:
    mr r3, r30
    lmw r24, 0x80(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8016292C() {
    nofralloc
    stwu r1, -0x290(r1)
    mflr r0
    stw r0, 0x294(r1)
    stfd f31, 0x280(r1)
    psq_st f31, 0x288(r1), 0, 0
    stfd f30, 0x270(r1)
    psq_st f30, 0x278(r1), 0, 0
    stfd f29, 0x260(r1)
    psq_st f29, 0x268(r1), 0, 0
    stfd f28, 0x250(r1)
    psq_st f28, 0x258(r1), 0, 0
    stfd f27, 0x240(r1)
    psq_st f27, 0x248(r1), 0, 0
    stfd f26, 0x230(r1)
    psq_st f26, 0x238(r1), 0, 0
    stfd f25, 0x220(r1)
    psq_st f25, 0x228(r1), 0, 0
    stfd f24, 0x210(r1)
    psq_st f24, 0x218(r1), 0, 0
    stfd f23, 0x200(r1)
    psq_st f23, 0x208(r1), 0, 0
    stfd f22, 0x1f0(r1)
    psq_st f22, 0x1f8(r1), 0, 0
    stfd f21, 0x1e0(r1)
    psq_st f21, 0x1e8(r1), 0, 0
    stfd f20, 0x1d0(r1)
    psq_st f20, 0x1d8(r1), 0, 0
    stfd f19, 0x1c0(r1)
    psq_st f19, 0x1c8(r1), 0, 0
    stfd f18, 0x1b0(r1)
    psq_st f18, 0x1b8(r1), 0, 0
    stfd f17, 0x1a0(r1)
    psq_st f17, 0x1a8(r1), 0, 0
    stfd f16, 0x190(r1)
    psq_st f16, 0x198(r1), 0, 0
    stmw r26, 0x178(r1)
    mr r27, r3
    addi r30, r1, 0xc8
    mr r26, r30
    li r31, 0x0
    mr r28, r27
    mr r29, r27
    b lbl_801629F8
lbl_801629D8:
    lwz r3, 0x34(r29)
    mr r5, r26
    addi r4, r28, 0x54
    bl PSMTXMultVec
    addi r26, r26, 0xc
    addi r28, r28, 0xc
    addi r29, r29, 0x4
    addi r31, r31, 0x1
lbl_801629F8:
    lwz r0, 0x2c(r27)
    cmpw r31, r0
    blt lbl_801629D8
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0x98
    bl PSMTXCopy
    lwz r5, 0x2c(r27)
    li r3, 0x98
    lwz r0, 0x30(r27)
    li r4, 0x0
    lfs f2, 0xa0(r1)
    mullw r0, r5, r0
    lfs f1, 0xb0(r1)
    lfs f0, 0xc0(r1)
    stfs f2, 0x5c(r1)
    stfs f1, 0x60(r1)
    rlwinm r5, r0, 1, 16, 30
    stfs f0, 0x64(r1)
    bl GXBegin
    lfs f26, lbl_8027B678(r2)
    li r28, 0x0
    lfd f27, lbl_8027B688(r2)
    lis r31, 0x4330
    lfs f28, lbl_8027B67C(r2)
    lis r26, 0xcc01
    lfs f22, lbl_8027B680(r2)
    lfs f25, 0x5c(r1)
    lfs f23, 0x64(r1)
    lfs f24, 0x60(r1)
    b lbl_80162FD0
lbl_80162A74:
    mr r3, r27
    mr r6, r28
    addi r4, r1, 0x40
    addi r5, r1, 0x20
    bl fn_801641E4
    cmpwi r28, 0x0
    bne lbl_80162AE0
    addi r0, r28, 0x1
    lfs f5, 0x0(r30)
    mulli r0, r0, 0xc
    lfs f4, 0x4(r30)
    lfs f3, 0x8(r30)
    addi r3, r1, 0xc8
    stfs f5, 0x74(r1)
    add r3, r3, r0
    lfs f2, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x8(r3)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
    stfs f5, 0x80(r1)
    stfs f4, 0x84(r1)
    stfs f3, 0x88(r1)
    stfs f2, 0x8c(r1)
    stfs f1, 0x90(r1)
    stfs f0, 0x94(r1)
    b lbl_80162BA8
lbl_80162AE0:
    lwz r3, 0x2c(r27)
    subi r0, r3, 0x1
    cmpw r28, r0
    bne lbl_80162B40
    subi r0, r28, 0x1
    lfs f2, 0x0(r30)
    mulli r0, r0, 0xc
    lfs f1, 0x4(r30)
    lfs f0, 0x8(r30)
    addi r3, r1, 0xc8
    stfs f2, 0x80(r1)
    add r3, r3, r0
    lfs f5, 0x0(r3)
    lfs f4, 0x4(r3)
    lfs f3, 0x8(r3)
    stfs f5, 0x74(r1)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    stfs f2, 0x8c(r1)
    stfs f1, 0x90(r1)
    stfs f0, 0x94(r1)
    b lbl_80162BA8
lbl_80162B40:
    subi r3, r28, 0x1
    addi r0, r28, 0x1
    mulli r3, r3, 0xc
    addi r4, r1, 0xc8
    lfs f5, 0x0(r30)
    mr r5, r4
    lfs f4, 0x4(r30)
    add r4, r4, r3
    mulli r0, r0, 0xc
    lfs f8, 0x0(r4)
    lfs f7, 0x4(r4)
    lfs f6, 0x8(r4)
    add r5, r5, r0
    lfs f3, 0x8(r30)
    lfs f2, 0x0(r5)
    lfs f1, 0x4(r5)
    lfs f0, 0x8(r5)
    stfs f8, 0x74(r1)
    stfs f7, 0x78(r1)
    stfs f6, 0x7c(r1)
    stfs f5, 0x80(r1)
    stfs f4, 0x84(r1)
    stfs f3, 0x88(r1)
    stfs f2, 0x8c(r1)
    stfs f1, 0x90(r1)
    stfs f0, 0x94(r1)
lbl_80162BA8:
    lfs f29, 0x8c(r1)
    li r29, 0x0
    lfs f30, 0x74(r1)
    lfs f31, 0x80(r1)
    lfs f16, 0x90(r1)
    lfs f17, 0x78(r1)
    lfs f18, 0x84(r1)
    lfs f19, 0x94(r1)
    lfs f20, 0x7c(r1)
    lfs f21, 0x88(r1)
    b lbl_80162FBC
lbl_80162BD4:
    xoris r3, r0, 0x8000
    xoris r0, r29, 0x8000
    stw r3, 0x12c(r1)
    cmpwi r29, 0x0
    stw r31, 0x128(r1)
    lfd f0, 0x128(r1)
    stw r0, 0x134(r1)
    fsubs f0, f0, f27
    stw r31, 0x130(r1)
    fdivs f1, f26, f0
    lfd f0, 0x130(r1)
    fsubs f0, f0, f27
    fmuls f2, f1, f0
    fsubs f3, f26, f2
    fmuls f0, f28, f2
    fmadds f4, f3, f2, f28
    fmuls f1, f28, f3
    fmuls f5, f0, f2
    fmuls f2, f31, f4
    fmuls f3, f1, f3
    fmuls f1, f18, f4
    fmuls f0, f21, f4
    fmadds f2, f30, f3, f2
    fmadds f1, f17, f3, f1
    fmadds f0, f20, f3, f0
    fmadds f2, f29, f5, f2
    fmadds f1, f16, f5, f1
    fmadds f0, f19, f5, f0
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bne lbl_80162CF4
    lwz r4, 0x30(r27)
    lis r3, 0x4330
    addi r0, r29, 0x1
    stw r3, 0x130(r1)
    xoris r4, r4, 0x8000
    stw r4, 0x134(r1)
    xoris r0, r0, 0x8000
    lfd f3, 0x130(r1)
    stw r0, 0x12c(r1)
    fsubs f3, f3, f27
    stw r3, 0x128(r1)
    fdivs f4, f26, f3
    lfd f3, 0x128(r1)
    fsubs f3, f3, f27
    fmuls f5, f4, f3
    fsubs f6, f26, f5
    fmuls f3, f28, f5
    fmadds f7, f6, f5, f28
    fmuls f4, f28, f6
    fmuls f8, f3, f5
    fmuls f5, f31, f7
    fmuls f6, f4, f6
    fmuls f4, f18, f7
    fmuls f3, f21, f7
    fmadds f5, f30, f6, f5
    fmadds f4, f17, f6, f4
    fmadds f3, f20, f6, f3
    fmadds f5, f29, f8, f5
    fmadds f4, f16, f8, f4
    fmadds f3, f19, f8, f3
    fsubs f2, f5, f2
    stfs f5, 0x50(r1)
    fsubs f1, f4, f1
    fsubs f0, f3, f0
    stfs f4, 0x54(r1)
    stfs f3, 0x58(r1)
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    b lbl_80162D18
lbl_80162CF4:
    lfs f5, 0x8(r1)
    lfs f4, 0xc(r1)
    lfs f3, 0x10(r1)
    fsubs f2, f2, f5
    fsubs f1, f1, f4
    fsubs f0, f0, f3
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
lbl_80162D18:
    addi r3, r1, 0x68
    bl PSVECMag
    fcmpu cr0, f22, f1
    beq lbl_80162D54
    lfs f0, lbl_8027B678(r2)
    lfs f2, 0x68(r1)
    fdivs f3, f0, f1
    lfs f1, 0x6c(r1)
    lfs f0, 0x70(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
lbl_80162D54:
    lfs f6, 0x70(r1)
    mr r3, r27
    lfs f4, 0x68(r1)
    addi r4, r1, 0x50
    lfs f5, 0x6c(r1)
    fmuls f0, f6, f24
    fmuls f3, f4, f23
    stw r31, 0x130(r1)
    fmuls f1, f5, f25
    lfs f2, 0xa4(r1)
    fmsubs f5, f5, f23, f0
    fmsubs f7, f6, f25, f3
    fmsubs f6, f4, f24, f1
    stw r31, 0x128(r1)
    lfs f1, 0xb4(r1)
    addi r5, r1, 0x14
    stfs f5, 0x68(r1)
    lfs f0, 0xc4(r1)
    stfs f7, 0x6c(r1)
    addi r6, r1, 0x40
    addi r7, r1, 0x30
    stfs f6, 0x70(r1)
    lwz r9, 0x2c(r27)
    lwz r8, 0x30(r27)
    mullw r10, r28, r9
    addi r9, r9, 0x1
    addi r0, r8, 0x1
    lfs f8, 0xe4(r27)
    lfs f3, 0xe8(r27)
    fsubs f4, f3, f8
    mullw r0, r9, r0
    add r8, r29, r10
    stfs f2, 0x50(r1)
    xoris r8, r8, 0x8000
    stw r8, 0x134(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x12c(r1)
    lfd f3, 0x130(r1)
    lfd f2, 0x128(r1)
    fsubs f3, f3, f27
    stfs f1, 0x54(r1)
    fsubs f1, f2, f27
    stfs f0, 0x58(r1)
    fdivs f0, f3, f1
    fmadds f0, f4, f0, f8
    fmuls f2, f5, f0
    fmuls f1, f7, f0
    fmuls f0, f6, f0
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    bl fn_80164014
    lfs f1, 0x14(r1)
    lfs f0, 0x68(r1)
    lfs f3, 0x18(r1)
    fadds f4, f1, f0
    lfs f2, 0x6c(r1)
    lfs f1, 0x1c(r1)
    lfs f0, 0x70(r1)
    fadds f2, f3, f2
    stfs f4, 0x50(r1)
    fadds f0, f1, f0
    stfs f2, 0x54(r1)
    stfs f0, 0x58(r1)
    stfs f4, -0x8000(r26)
    lfs f0, 0x54(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x58(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x30(r1)
    lfs f2, 0x3c(r1)
    fctiwz f0, f0
    lfs f1, 0x28(r27)
    fmuls f1, f2, f1
    stfd f0, 0x140(r1)
    lwz r0, 0x144(r1)
    fctiwz f1, f1
    stb r0, -0x8000(r26)
    lfs f0, 0x34(r1)
    stfd f1, 0x138(r1)
    fctiwz f0, f0
    lwz r3, 0x13c(r1)
    stfd f0, 0x148(r1)
    lwz r0, 0x14c(r1)
    stb r0, -0x8000(r26)
    lfs f0, 0x38(r1)
    fctiwz f0, f0
    stfd f0, 0x150(r1)
    lwz r0, 0x154(r1)
    stb r0, -0x8000(r26)
    stb r3, -0x8000(r26)
    lfs f1, 0x14(r1)
    lfs f0, 0x68(r1)
    lfs f3, 0x18(r1)
    fsubs f4, f1, f0
    lfs f2, 0x6c(r1)
    lfs f1, 0x1c(r1)
    lfs f0, 0x70(r1)
    fsubs f2, f3, f2
    stfs f4, 0x50(r1)
    fsubs f0, f1, f0
    stfs f2, 0x54(r1)
    stfs f0, 0x58(r1)
    stfs f4, -0x8000(r26)
    lfs f0, 0x54(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x58(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x30(r1)
    lfs f2, 0x3c(r1)
    fctiwz f0, f0
    lfs f1, 0x28(r27)
    fmuls f1, f2, f1
    stfd f0, 0x160(r1)
    lwz r0, 0x164(r1)
    fctiwz f1, f1
    stb r0, -0x8000(r26)
    lfs f0, 0x34(r1)
    stfd f1, 0x158(r1)
    fctiwz f0, f0
    lwz r0, 0x15c(r1)
    stfd f0, 0x168(r1)
    clrlwi r3, r0, 24
    lwz r0, 0x16c(r1)
    stb r0, -0x8000(r26)
    lfs f0, 0x38(r1)
    fctiwz f0, f0
    stfd f0, 0x170(r1)
    lwz r0, 0x174(r1)
    stb r0, -0x8000(r26)
    stb r3, -0x8000(r26)
    addi r29, r29, 0x1
    lfs f3, 0x40(r1)
    lfs f2, 0x20(r1)
    lfs f1, 0x44(r1)
    fadds f8, f3, f2
    lfs f0, 0x24(r1)
    lfs f6, 0x48(r1)
    fadds f7, f1, f0
    lfs f5, 0x28(r1)
    lfs f2, 0x14(r1)
    fadds f5, f6, f5
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    lfs f4, 0x4c(r1)
    lfs f3, 0x2c(r1)
    stfs f8, 0x40(r1)
    fadds f3, f4, f3
    stfs f7, 0x44(r1)
    stfs f5, 0x48(r1)
    stfs f3, 0x4c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_80162FBC:
    lwz r0, 0x30(r27)
    cmpw r29, r0
    blt lbl_80162BD4
    addi r30, r30, 0xc
    addi r28, r28, 0x1
lbl_80162FD0:
    lwz r0, 0x2c(r27)
    cmpw r28, r0
    blt lbl_80162A74
    psq_l f31, 0x288(r1), 0, 0
    lfd f31, 0x280(r1)
    psq_l f30, 0x278(r1), 0, 0
    lfd f30, 0x270(r1)
    psq_l f29, 0x268(r1), 0, 0
    lfd f29, 0x260(r1)
    psq_l f28, 0x258(r1), 0, 0
    lfd f28, 0x250(r1)
    psq_l f27, 0x248(r1), 0, 0
    lfd f27, 0x240(r1)
    psq_l f26, 0x238(r1), 0, 0
    lfd f26, 0x230(r1)
    psq_l f25, 0x228(r1), 0, 0
    lfd f25, 0x220(r1)
    psq_l f24, 0x218(r1), 0, 0
    lfd f24, 0x210(r1)
    psq_l f23, 0x208(r1), 0, 0
    lfd f23, 0x200(r1)
    psq_l f22, 0x1f8(r1), 0, 0
    lfd f22, 0x1f0(r1)
    psq_l f21, 0x1e8(r1), 0, 0
    lfd f21, 0x1e0(r1)
    psq_l f20, 0x1d8(r1), 0, 0
    lfd f20, 0x1d0(r1)
    psq_l f19, 0x1c8(r1), 0, 0
    lfd f19, 0x1c0(r1)
    psq_l f18, 0x1b8(r1), 0, 0
    lfd f18, 0x1b0(r1)
    psq_l f17, 0x1a8(r1), 0, 0
    lfd f17, 0x1a0(r1)
    psq_l f16, 0x198(r1), 0, 0
    lfd f16, 0x190(r1)
    lmw r26, 0x178(r1)
    lwz r0, 0x294(r1)
    mtlr r0
    addi r1, r1, 0x290
    blr
}

asm void fn_80163070() {
    nofralloc
    stwu r1, -0x2b0(r1)
    mflr r0
    stw r0, 0x2b4(r1)
    stfd f31, 0x2a0(r1)
    psq_st f31, 0x2a8(r1), 0, 0
    stfd f30, 0x290(r1)
    psq_st f30, 0x298(r1), 0, 0
    stfd f29, 0x280(r1)
    psq_st f29, 0x288(r1), 0, 0
    stfd f28, 0x270(r1)
    psq_st f28, 0x278(r1), 0, 0
    stfd f27, 0x260(r1)
    psq_st f27, 0x268(r1), 0, 0
    stfd f26, 0x250(r1)
    psq_st f26, 0x258(r1), 0, 0
    stfd f25, 0x240(r1)
    psq_st f25, 0x248(r1), 0, 0
    stfd f24, 0x230(r1)
    psq_st f24, 0x238(r1), 0, 0
    stfd f23, 0x220(r1)
    psq_st f23, 0x228(r1), 0, 0
    stfd f22, 0x210(r1)
    psq_st f22, 0x218(r1), 0, 0
    stfd f21, 0x200(r1)
    psq_st f21, 0x208(r1), 0, 0
    stfd f20, 0x1f0(r1)
    psq_st f20, 0x1f8(r1), 0, 0
    stfd f19, 0x1e0(r1)
    psq_st f19, 0x1e8(r1), 0, 0
    stfd f18, 0x1d0(r1)
    psq_st f18, 0x1d8(r1), 0, 0
    stfd f17, 0x1c0(r1)
    psq_st f17, 0x1c8(r1), 0, 0
    stfd f16, 0x1b0(r1)
    psq_st f16, 0x1b8(r1), 0, 0
    stfd f15, 0x1a0(r1)
    psq_st f15, 0x1a8(r1), 0, 0
    stfd f14, 0x190(r1)
    psq_st f14, 0x198(r1), 0, 0
    stmw r26, 0x178(r1)
    mr r27, r3
    addi r30, r1, 0xc8
    mr r26, r30
    li r31, 0x0
    mr r28, r27
    mr r29, r27
    b lbl_8016314C
lbl_8016312C:
    lwz r3, 0x34(r29)
    mr r5, r26
    addi r4, r28, 0x54
    bl PSMTXMultVec
    addi r26, r26, 0xc
    addi r28, r28, 0xc
    addi r29, r29, 0x4
    addi r31, r31, 0x1
lbl_8016314C:
    lwz r0, 0x2c(r27)
    cmpw r31, r0
    blt lbl_8016312C
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0x98
    bl PSMTXCopy
    lwz r5, 0x2c(r27)
    li r3, 0x98
    lwz r0, 0x30(r27)
    li r4, 0x0
    lfs f2, 0xa0(r1)
    mullw r0, r5, r0
    lfs f1, 0xb0(r1)
    lfs f0, 0xc0(r1)
    stfs f2, 0x5c(r1)
    lfs f18, 0xdc(r27)
    stfs f1, 0x60(r1)
    stfs f0, 0x64(r1)
    rlwinm r5, r0, 1, 16, 30
    bl GXBegin
    lfs f20, lbl_8027B678(r2)
    li r28, 0x0
    lfd f21, lbl_8027B688(r2)
    lis r31, 0x4330
    lfs f22, lbl_8027B67C(r2)
    lis r26, 0xcc01
    lfs f15, lbl_8027B680(r2)
    lfs f16, 0x5c(r1)
    lfs f19, 0x64(r1)
    lfs f17, 0x60(r1)
    b lbl_80163768
lbl_801631CC:
    mr r3, r27
    mr r6, r28
    addi r4, r1, 0x40
    addi r5, r1, 0x20
    bl fn_801641E4
    cmpwi r28, 0x0
    bne lbl_80163238
    addi r0, r28, 0x1
    lfs f5, 0x0(r30)
    mulli r0, r0, 0xc
    lfs f4, 0x4(r30)
    lfs f3, 0x8(r30)
    addi r3, r1, 0xc8
    stfs f5, 0x74(r1)
    add r3, r3, r0
    lfs f2, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x8(r3)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
    stfs f5, 0x80(r1)
    stfs f4, 0x84(r1)
    stfs f3, 0x88(r1)
    stfs f2, 0x8c(r1)
    stfs f1, 0x90(r1)
    stfs f0, 0x94(r1)
    b lbl_80163300
lbl_80163238:
    lwz r3, 0x2c(r27)
    subi r0, r3, 0x1
    cmpw r28, r0
    bne lbl_80163298
    subi r0, r28, 0x1
    lfs f2, 0x0(r30)
    mulli r0, r0, 0xc
    lfs f1, 0x4(r30)
    lfs f0, 0x8(r30)
    addi r3, r1, 0xc8
    stfs f2, 0x80(r1)
    add r3, r3, r0
    lfs f5, 0x0(r3)
    lfs f4, 0x4(r3)
    lfs f3, 0x8(r3)
    stfs f5, 0x74(r1)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    stfs f2, 0x8c(r1)
    stfs f1, 0x90(r1)
    stfs f0, 0x94(r1)
    b lbl_80163300
lbl_80163298:
    subi r3, r28, 0x1
    addi r0, r28, 0x1
    mulli r3, r3, 0xc
    addi r4, r1, 0xc8
    lfs f5, 0x0(r30)
    mr r5, r4
    lfs f4, 0x4(r30)
    add r4, r4, r3
    mulli r0, r0, 0xc
    lfs f8, 0x0(r4)
    lfs f7, 0x4(r4)
    lfs f6, 0x8(r4)
    add r5, r5, r0
    lfs f3, 0x8(r30)
    lfs f2, 0x0(r5)
    lfs f1, 0x4(r5)
    lfs f0, 0x8(r5)
    stfs f8, 0x74(r1)
    stfs f7, 0x78(r1)
    stfs f6, 0x7c(r1)
    stfs f5, 0x80(r1)
    stfs f4, 0x84(r1)
    stfs f3, 0x88(r1)
    stfs f2, 0x8c(r1)
    stfs f1, 0x90(r1)
    stfs f0, 0x94(r1)
lbl_80163300:
    lfs f23, 0x8c(r1)
    li r29, 0x0
    lfs f24, 0x74(r1)
    lfs f25, 0x80(r1)
    lfs f26, 0x90(r1)
    lfs f27, 0x78(r1)
    lfs f28, 0x84(r1)
    lfs f29, 0x94(r1)
    lfs f30, 0x7c(r1)
    lfs f31, 0x88(r1)
    b lbl_80163754
lbl_8016332C:
    xoris r3, r0, 0x8000
    xoris r0, r29, 0x8000
    stw r3, 0x12c(r1)
    cmpwi r29, 0x0
    stw r31, 0x128(r1)
    lfd f0, 0x128(r1)
    stw r0, 0x134(r1)
    fsubs f0, f0, f21
    stw r31, 0x130(r1)
    fdivs f1, f20, f0
    lfd f0, 0x130(r1)
    fsubs f0, f0, f21
    fmuls f2, f1, f0
    fsubs f3, f20, f2
    fmuls f0, f22, f2
    fmadds f4, f3, f2, f22
    fmuls f1, f22, f3
    fmuls f5, f0, f2
    fmuls f2, f25, f4
    fmuls f3, f1, f3
    fmuls f1, f28, f4
    fmuls f0, f31, f4
    fmadds f2, f24, f3, f2
    fmadds f1, f27, f3, f1
    fmadds f0, f30, f3, f0
    fmadds f2, f23, f5, f2
    fmadds f1, f26, f5, f1
    fmadds f0, f29, f5, f0
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bne lbl_8016345C
    lwz r3, 0x30(r27)
    lis r5, 0x4330
    addi r0, r29, 0x1
    stw r5, 0x130(r1)
    xoris r4, r3, 0x8000
    addi r3, r1, 0x50
    stw r4, 0x134(r1)
    xoris r0, r0, 0x8000
    addi r4, r1, 0x14
    lfd f3, 0x130(r1)
    stw r0, 0x12c(r1)
    fsubs f3, f3, f21
    stw r5, 0x128(r1)
    fdivs f4, f20, f3
    lfd f3, 0x128(r1)
    fsubs f3, f3, f21
    fmuls f6, f4, f3
    fsubs f5, f20, f6
    fmuls f3, f22, f6
    fmadds f8, f5, f6, f22
    fmuls f4, f22, f5
    fmuls f3, f3, f6
    fmuls f6, f25, f8
    fmuls f7, f4, f5
    fmuls f5, f28, f8
    fmuls f4, f31, f8
    fmadds f6, f24, f7, f6
    fmadds f5, f27, f7, f5
    fmadds f4, f30, f7, f4
    fmadds f6, f23, f3, f6
    fmadds f5, f26, f3, f5
    fmadds f3, f29, f3, f4
    fsubs f2, f6, f2
    stfs f6, 0x50(r1)
    fsubs f1, f5, f1
    fsubs f0, f3, f0
    stfs f5, 0x54(r1)
    stfs f3, 0x58(r1)
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    bl PSVECDistance
    fmr f14, f1
    b lbl_80163490
lbl_8016345C:
    lfs f5, 0x8(r1)
    addi r3, r1, 0x14
    lfs f4, 0xc(r1)
    addi r4, r1, 0x8
    lfs f3, 0x10(r1)
    fsubs f2, f2, f5
    fsubs f1, f1, f4
    fsubs f0, f0, f3
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    bl PSVECDistance
    fmr f14, f1
lbl_80163490:
    addi r3, r1, 0x68
    bl PSVECMag
    fcmpu cr0, f15, f1
    beq lbl_801634CC
    lfs f0, lbl_8027B678(r2)
    lfs f2, 0x68(r1)
    fdivs f3, f0, f1
    lfs f1, 0x6c(r1)
    lfs f0, 0x70(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
lbl_801634CC:
    lfs f5, 0x70(r1)
    mr r3, r27
    lfs f3, 0x68(r1)
    addi r4, r1, 0x50
    lfs f6, 0x6c(r1)
    fmuls f0, f5, f17
    fmuls f1, f3, f19
    stw r31, 0x130(r1)
    fmuls f2, f6, f16
    lfs f4, 0xa4(r1)
    fmsubs f7, f6, f19, f0
    fmsubs f1, f5, f16, f1
    fmsubs f0, f3, f17, f2
    stw r31, 0x128(r1)
    lfs f3, 0xb4(r1)
    addi r5, r1, 0x14
    stfs f7, 0x68(r1)
    lfs f2, 0xc4(r1)
    stfs f1, 0x6c(r1)
    addi r6, r1, 0x40
    addi r7, r1, 0x30
    stfs f0, 0x70(r1)
    lwz r9, 0x2c(r27)
    lwz r8, 0x30(r27)
    mullw r10, r28, r9
    addi r9, r9, 0x1
    addi r0, r8, 0x1
    lfs f8, 0xe4(r27)
    lfs f5, 0xe8(r27)
    fsubs f6, f5, f8
    mullw r0, r9, r0
    add r8, r29, r10
    stfs f4, 0x50(r1)
    xoris r8, r8, 0x8000
    stw r8, 0x134(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x12c(r1)
    lfd f5, 0x130(r1)
    lfd f4, 0x128(r1)
    fsubs f5, f5, f21
    stfs f3, 0x54(r1)
    fsubs f3, f4, f21
    stfs f2, 0x58(r1)
    fdivs f2, f5, f3
    fmadds f3, f6, f2, f8
    fmuls f2, f7, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    bl fn_80164014
    lfs f1, 0x14(r1)
    lfs f0, 0x68(r1)
    lfs f3, 0x18(r1)
    fadds f4, f1, f0
    lfs f2, 0x6c(r1)
    lfs f1, 0x1c(r1)
    lfs f0, 0x70(r1)
    fadds f2, f3, f2
    stfs f4, 0x50(r1)
    fadds f0, f1, f0
    stfs f2, 0x54(r1)
    stfs f0, 0x58(r1)
    stfs f4, -0x8000(r26)
    lfs f0, 0x54(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x58(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x30(r1)
    lfs f2, 0x3c(r1)
    fctiwz f0, f0
    lfs f1, 0x28(r27)
    fmuls f1, f2, f1
    stfd f0, 0x140(r1)
    lwz r0, 0x144(r1)
    fctiwz f1, f1
    stb r0, -0x8000(r26)
    lfs f0, 0x34(r1)
    stfd f1, 0x138(r1)
    fctiwz f0, f0
    lwz r3, 0x13c(r1)
    stfd f0, 0x148(r1)
    lwz r0, 0x14c(r1)
    stb r0, -0x8000(r26)
    lfs f0, 0x38(r1)
    fctiwz f0, f0
    stfd f0, 0x150(r1)
    lwz r0, 0x154(r1)
    stb r0, -0x8000(r26)
    stb r3, -0x8000(r26)
    stfs f18, -0x8000(r26)
    lfs f0, lbl_8027B680(r2)
    stfs f0, -0x8000(r26)
    lfs f1, 0x14(r1)
    lfs f0, 0x68(r1)
    lfs f3, 0x18(r1)
    fsubs f4, f1, f0
    lfs f2, 0x6c(r1)
    lfs f1, 0x1c(r1)
    lfs f0, 0x70(r1)
    fsubs f2, f3, f2
    stfs f4, 0x50(r1)
    fsubs f0, f1, f0
    stfs f2, 0x54(r1)
    stfs f0, 0x58(r1)
    stfs f4, -0x8000(r26)
    lfs f0, 0x54(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x58(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x30(r1)
    lfs f2, 0x3c(r1)
    fctiwz f0, f0
    lfs f1, 0x28(r27)
    fmuls f1, f2, f1
    stfd f0, 0x160(r1)
    lwz r0, 0x164(r1)
    fctiwz f1, f1
    stb r0, -0x8000(r26)
    lfs f0, 0x34(r1)
    stfd f1, 0x158(r1)
    fctiwz f0, f0
    lwz r0, 0x15c(r1)
    stfd f0, 0x168(r1)
    clrlwi r3, r0, 24
    lwz r0, 0x16c(r1)
    stb r0, -0x8000(r26)
    lfs f0, 0x38(r1)
    fctiwz f0, f0
    stfd f0, 0x170(r1)
    lwz r0, 0x174(r1)
    stb r0, -0x8000(r26)
    stb r3, -0x8000(r26)
    addi r29, r29, 0x1
    stfs f18, -0x8000(r26)
    lfs f0, lbl_8027B678(r2)
    stfs f0, -0x8000(r26)
    lfs f4, 0x44(r1)
    lfs f3, 0x24(r1)
    lfs f1, 0x40(r1)
    fadds f7, f4, f3
    lfs f0, 0x20(r1)
    lfs f2, 0x14(r1)
    fadds f8, f1, f0
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    lfs f6, 0x48(r1)
    lfs f5, 0x28(r1)
    lfs f4, 0x4c(r1)
    lfs f3, 0x2c(r1)
    fadds f5, f6, f5
    stfs f8, 0x40(r1)
    fadds f3, f4, f3
    stfs f7, 0x44(r1)
    stfs f5, 0x48(r1)
    stfs f3, 0x4c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0xd4(r27)
    fmadds f18, f0, f14, f18
lbl_80163754:
    lwz r0, 0x30(r27)
    cmpw r29, r0
    blt lbl_8016332C
    addi r30, r30, 0xc
    addi r28, r28, 0x1
lbl_80163768:
    lwz r0, 0x2c(r27)
    cmpw r28, r0
    blt lbl_801631CC
    psq_l f31, 0x2a8(r1), 0, 0
    lfd f31, 0x2a0(r1)
    psq_l f30, 0x298(r1), 0, 0
    lfd f30, 0x290(r1)
    psq_l f29, 0x288(r1), 0, 0
    lfd f29, 0x280(r1)
    psq_l f28, 0x278(r1), 0, 0
    lfd f28, 0x270(r1)
    psq_l f27, 0x268(r1), 0, 0
    lfd f27, 0x260(r1)
    psq_l f26, 0x258(r1), 0, 0
    lfd f26, 0x250(r1)
    psq_l f25, 0x248(r1), 0, 0
    lfd f25, 0x240(r1)
    psq_l f24, 0x238(r1), 0, 0
    lfd f24, 0x230(r1)
    psq_l f23, 0x228(r1), 0, 0
    lfd f23, 0x220(r1)
    psq_l f22, 0x218(r1), 0, 0
    lfd f22, 0x210(r1)
    psq_l f21, 0x208(r1), 0, 0
    lfd f21, 0x200(r1)
    psq_l f20, 0x1f8(r1), 0, 0
    lfd f20, 0x1f0(r1)
    psq_l f19, 0x1e8(r1), 0, 0
    lfd f19, 0x1e0(r1)
    psq_l f18, 0x1d8(r1), 0, 0
    lfd f18, 0x1d0(r1)
    psq_l f17, 0x1c8(r1), 0, 0
    lfd f17, 0x1c0(r1)
    psq_l f16, 0x1b8(r1), 0, 0
    lfd f16, 0x1b0(r1)
    psq_l f15, 0x1a8(r1), 0, 0
    lfd f15, 0x1a0(r1)
    psq_l f14, 0x198(r1), 0, 0
    lfd f14, 0x190(r1)
    lmw r26, 0x178(r1)
    lwz r0, 0x2b4(r1)
    mtlr r0
    addi r1, r1, 0x2b0
    blr
}

asm void fn_80163818() {
    nofralloc
    stwu r1, -0x370(r1)
    mflr r0
    stw r0, 0x374(r1)
    stfd f31, 0x360(r1)
    psq_st f31, 0x368(r1), 0, 0
    stfd f30, 0x350(r1)
    psq_st f30, 0x358(r1), 0, 0
    stfd f29, 0x340(r1)
    psq_st f29, 0x348(r1), 0, 0
    stfd f28, 0x330(r1)
    psq_st f28, 0x338(r1), 0, 0
    stfd f27, 0x320(r1)
    psq_st f27, 0x328(r1), 0, 0
    stfd f26, 0x310(r1)
    psq_st f26, 0x318(r1), 0, 0
    stfd f25, 0x300(r1)
    psq_st f25, 0x308(r1), 0, 0
    stfd f24, 0x2f0(r1)
    psq_st f24, 0x2f8(r1), 0, 0
    stfd f23, 0x2e0(r1)
    psq_st f23, 0x2e8(r1), 0, 0
    stfd f22, 0x2d0(r1)
    psq_st f22, 0x2d8(r1), 0, 0
    stfd f21, 0x2c0(r1)
    psq_st f21, 0x2c8(r1), 0, 0
    stfd f20, 0x2b0(r1)
    psq_st f20, 0x2b8(r1), 0, 0
    stfd f19, 0x2a0(r1)
    psq_st f19, 0x2a8(r1), 0, 0
    stfd f18, 0x290(r1)
    psq_st f18, 0x298(r1), 0, 0
    stfd f17, 0x280(r1)
    psq_st f17, 0x288(r1), 0, 0
    stfd f16, 0x270(r1)
    psq_st f16, 0x278(r1), 0, 0
    stfd f15, 0x260(r1)
    psq_st f15, 0x268(r1), 0, 0
    stfd f14, 0x250(r1)
    psq_st f14, 0x258(r1), 0, 0
    stmw r26, 0x238(r1)
    mr r27, r3
    bl HSD_CObjGetCurrent
    addi r4, r1, 0x124
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0xe4
    bl GXGetProjectionv
    addi r3, r1, 0xa4
    bl GXGetViewportv
    addi r30, r1, 0x184
    mr r28, r27
    mr r26, r30
    mr r29, r27
    li r31, 0x0
    b lbl_80163910
lbl_801638F0:
    lwz r3, 0x34(r29)
    mr r5, r26
    addi r4, r28, 0x54
    bl PSMTXMultVec
    addi r26, r26, 0xc
    addi r28, r28, 0xc
    addi r29, r29, 0x4
    addi r31, r31, 0x1
lbl_80163910:
    lwz r0, 0x2c(r27)
    cmpw r31, r0
    blt lbl_801638F0
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0x154
    bl PSMTXCopy
    lwz r5, 0x2c(r27)
    li r3, 0x98
    lwz r0, 0x30(r27)
    li r4, 0x0
    lfs f2, 0x15c(r1)
    mullw r0, r5, r0
    lfs f1, 0x16c(r1)
    lfs f0, 0x17c(r1)
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    rlwinm r5, r0, 1, 16, 30
    stfs f0, 0x70(r1)
    bl GXBegin
    lfs f19, lbl_8027B678(r2)
    li r28, 0x0
    lfd f20, lbl_8027B688(r2)
    lis r31, 0x4330
    lfs f21, lbl_8027B67C(r2)
    lis r26, 0xcc01
    lfs f14, lbl_8027B680(r2)
    lfs f18, 0x68(r1)
    lfs f16, 0x70(r1)
    lfs f17, 0x6c(r1)
    lfs f31, lbl_8027B690(r2)
    lfs f15, lbl_8027B694(r2)
    b lbl_80163F64
lbl_80163994:
    mr r3, r27
    mr r6, r28
    addi r4, r1, 0x4c
    addi r5, r1, 0x2c
    bl fn_801641E4
    cmpwi r28, 0x0
    bne lbl_80163A00
    addi r0, r28, 0x1
    lfs f5, 0x0(r30)
    mulli r0, r0, 0xc
    lfs f4, 0x4(r30)
    lfs f3, 0x8(r30)
    addi r3, r1, 0x184
    stfs f5, 0x80(r1)
    add r3, r3, r0
    lfs f2, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x8(r3)
    stfs f4, 0x84(r1)
    stfs f3, 0x88(r1)
    stfs f5, 0x8c(r1)
    stfs f4, 0x90(r1)
    stfs f3, 0x94(r1)
    stfs f2, 0x98(r1)
    stfs f1, 0x9c(r1)
    stfs f0, 0xa0(r1)
    b lbl_80163AC8
lbl_80163A00:
    lwz r3, 0x2c(r27)
    subi r0, r3, 0x1
    cmpw r28, r0
    bne lbl_80163A60
    subi r0, r28, 0x1
    lfs f2, 0x0(r30)
    mulli r0, r0, 0xc
    lfs f1, 0x4(r30)
    lfs f0, 0x8(r30)
    addi r3, r1, 0x184
    stfs f2, 0x8c(r1)
    add r3, r3, r0
    lfs f5, 0x0(r3)
    lfs f4, 0x4(r3)
    lfs f3, 0x8(r3)
    stfs f5, 0x80(r1)
    stfs f4, 0x84(r1)
    stfs f3, 0x88(r1)
    stfs f1, 0x90(r1)
    stfs f0, 0x94(r1)
    stfs f2, 0x98(r1)
    stfs f1, 0x9c(r1)
    stfs f0, 0xa0(r1)
    b lbl_80163AC8
lbl_80163A60:
    subi r3, r28, 0x1
    addi r0, r28, 0x1
    mulli r3, r3, 0xc
    addi r4, r1, 0x184
    lfs f5, 0x0(r30)
    mr r5, r4
    lfs f4, 0x4(r30)
    add r4, r4, r3
    mulli r0, r0, 0xc
    lfs f8, 0x0(r4)
    lfs f7, 0x4(r4)
    lfs f6, 0x8(r4)
    add r5, r5, r0
    lfs f3, 0x8(r30)
    lfs f2, 0x0(r5)
    lfs f1, 0x4(r5)
    lfs f0, 0x8(r5)
    stfs f8, 0x80(r1)
    stfs f7, 0x84(r1)
    stfs f6, 0x88(r1)
    stfs f5, 0x8c(r1)
    stfs f4, 0x90(r1)
    stfs f3, 0x94(r1)
    stfs f2, 0x98(r1)
    stfs f1, 0x9c(r1)
    stfs f0, 0xa0(r1)
lbl_80163AC8:
    lfs f22, 0x98(r1)
    li r29, 0x0
    lfs f23, 0x80(r1)
    lfs f24, 0x8c(r1)
    lfs f25, 0x9c(r1)
    lfs f26, 0x84(r1)
    lfs f27, 0x90(r1)
    lfs f28, 0xa0(r1)
    lfs f29, 0x88(r1)
    lfs f30, 0x94(r1)
    b lbl_80163F50
lbl_80163AF4:
    xoris r3, r0, 0x8000
    xoris r0, r29, 0x8000
    stw r3, 0x1ec(r1)
    cmpwi r29, 0x0
    stw r31, 0x1e8(r1)
    lfd f0, 0x1e8(r1)
    stw r0, 0x1f4(r1)
    fsubs f0, f0, f20
    stw r31, 0x1f0(r1)
    fdivs f1, f19, f0
    lfd f0, 0x1f0(r1)
    fsubs f0, f0, f20
    fmuls f2, f1, f0
    fsubs f3, f19, f2
    fmuls f0, f21, f2
    fmadds f4, f3, f2, f21
    fmuls f1, f21, f3
    fmuls f5, f0, f2
    fmuls f2, f24, f4
    fmuls f3, f1, f3
    fmuls f1, f27, f4
    fmuls f0, f30, f4
    fmadds f2, f23, f3, f2
    fmadds f1, f26, f3, f1
    fmadds f0, f29, f3, f0
    fmadds f2, f22, f5, f2
    fmadds f1, f25, f5, f1
    fmadds f0, f28, f5, f0
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bne lbl_80163C14
    lwz r4, 0x30(r27)
    lis r3, 0x4330
    addi r0, r29, 0x1
    stw r3, 0x1f0(r1)
    xoris r4, r4, 0x8000
    stw r4, 0x1f4(r1)
    xoris r0, r0, 0x8000
    lfd f3, 0x1f0(r1)
    stw r0, 0x1ec(r1)
    fsubs f3, f3, f20
    stw r3, 0x1e8(r1)
    fdivs f4, f19, f3
    lfd f3, 0x1e8(r1)
    fsubs f3, f3, f20
    fmuls f6, f4, f3
    fsubs f5, f19, f6
    fmuls f3, f21, f6
    fmadds f8, f5, f6, f21
    fmuls f4, f21, f5
    fmuls f3, f3, f6
    fmuls f6, f24, f8
    fmuls f7, f4, f5
    fmuls f5, f27, f8
    fmuls f4, f30, f8
    fmadds f6, f23, f7, f6
    fmadds f5, f26, f7, f5
    fmadds f4, f29, f7, f4
    fmadds f6, f22, f3, f6
    fmadds f5, f25, f3, f5
    fmadds f3, f28, f3, f4
    fsubs f2, f6, f2
    stfs f6, 0x5c(r1)
    fsubs f1, f5, f1
    fsubs f0, f3, f0
    stfs f5, 0x60(r1)
    stfs f3, 0x64(r1)
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
    b lbl_80163C38
lbl_80163C14:
    lfs f5, 0x14(r1)
    lfs f4, 0x18(r1)
    lfs f3, 0x1c(r1)
    fsubs f2, f2, f5
    fsubs f1, f1, f4
    fsubs f0, f0, f3
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
lbl_80163C38:
    addi r3, r1, 0x74
    bl PSVECMag
    fcmpu cr0, f14, f1
    beq lbl_80163C74
    lfs f0, lbl_8027B678(r2)
    lfs f2, 0x74(r1)
    fdivs f3, f0, f1
    lfs f1, 0x78(r1)
    lfs f0, 0x7c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
lbl_80163C74:
    lfs f5, 0x7c(r1)
    mr r3, r27
    lfs f3, 0x74(r1)
    addi r4, r1, 0x5c
    lfs f6, 0x78(r1)
    fmuls f0, f5, f17
    fmuls f1, f3, f16
    stw r31, 0x1f0(r1)
    fmuls f2, f6, f18
    lfs f4, 0x160(r1)
    fmsubs f7, f6, f16, f0
    fmsubs f1, f5, f18, f1
    fmsubs f0, f3, f17, f2
    stw r31, 0x1e8(r1)
    lfs f3, 0x170(r1)
    addi r5, r1, 0x20
    stfs f7, 0x74(r1)
    lfs f2, 0x180(r1)
    stfs f1, 0x78(r1)
    addi r6, r1, 0x4c
    addi r7, r1, 0x3c
    stfs f0, 0x7c(r1)
    lwz r9, 0x2c(r27)
    lwz r8, 0x30(r27)
    mullw r10, r28, r9
    addi r9, r9, 0x1
    addi r0, r8, 0x1
    lfs f8, 0xe4(r27)
    lfs f5, 0xe8(r27)
    fsubs f6, f5, f8
    mullw r0, r9, r0
    add r8, r29, r10
    stfs f4, 0x5c(r1)
    xoris r8, r8, 0x8000
    stw r8, 0x1f4(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x1ec(r1)
    lfd f5, 0x1f0(r1)
    lfd f4, 0x1e8(r1)
    fsubs f5, f5, f20
    stfs f3, 0x60(r1)
    fsubs f3, f4, f20
    stfs f2, 0x64(r1)
    fdivs f2, f5, f3
    fmadds f3, f6, f2, f8
    fmuls f2, f7, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
    bl fn_80164014
    lfs f1, 0x20(r1)
    addi r3, r1, 0x124
    lfs f0, 0x74(r1)
    addi r4, r1, 0xe4
    lfs f4, 0x24(r1)
    addi r5, r1, 0xa4
    fadds f1, f1, f0
    lfs f3, 0x78(r1)
    lfs f2, 0x28(r1)
    addi r6, r1, 0x10
    lfs f0, 0x7c(r1)
    fadds f3, f4, f3
    fadds f0, f2, f0
    stfs f1, 0x5c(r1)
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stfs f3, 0x60(r1)
    stfs f0, 0x64(r1)
    stfs f1, -0x8000(r26)
    lfs f0, 0x60(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x64(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x3c(r1)
    lfs f3, 0x48(r1)
    fctiwz f0, f0
    lfs f2, 0x28(r27)
    fmuls f2, f3, f2
    stfd f0, 0x200(r1)
    lwz r0, 0x204(r1)
    fctiwz f2, f2
    stb r0, -0x8000(r26)
    lfs f0, 0x40(r1)
    stfd f2, 0x1f8(r1)
    fctiwz f0, f0
    lwz r9, 0x1fc(r1)
    stfd f0, 0x208(r1)
    lwz r0, 0x20c(r1)
    stb r0, -0x8000(r26)
    lfs f0, 0x44(r1)
    fctiwz f0, f0
    stfd f0, 0x210(r1)
    lwz r0, 0x214(r1)
    stb r0, -0x8000(r26)
    stb r9, -0x8000(r26)
    lfs f2, 0x60(r1)
    lfs f3, 0x64(r1)
    bl GXProject
    lfs f0, 0x10(r1)
    addi r3, r1, 0x124
    addi r4, r1, 0xe4
    addi r5, r1, 0xa4
    fdivs f0, f0, f31
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stfs f0, -0x8000(r26)
    lfs f0, 0xc(r1)
    fdivs f0, f0, f15
    stfs f0, -0x8000(r26)
    lfs f1, 0x20(r1)
    lfs f0, 0x74(r1)
    lfs f4, 0x24(r1)
    fsubs f1, f1, f0
    lfs f3, 0x78(r1)
    lfs f2, 0x28(r1)
    lfs f0, 0x7c(r1)
    fsubs f3, f4, f3
    stfs f1, 0x5c(r1)
    fsubs f0, f2, f0
    stfs f3, 0x60(r1)
    stfs f0, 0x64(r1)
    stfs f1, -0x8000(r26)
    lfs f0, 0x60(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x64(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0x3c(r1)
    lfs f3, 0x48(r1)
    fctiwz f0, f0
    lfs f2, 0x28(r27)
    fmuls f2, f3, f2
    stfd f0, 0x220(r1)
    lwz r0, 0x224(r1)
    fctiwz f2, f2
    stb r0, -0x8000(r26)
    lfs f0, 0x40(r1)
    stfd f2, 0x218(r1)
    fctiwz f0, f0
    lwz r9, 0x21c(r1)
    stfd f0, 0x228(r1)
    lwz r0, 0x22c(r1)
    stb r0, -0x8000(r26)
    lfs f0, 0x44(r1)
    fctiwz f0, f0
    stfd f0, 0x230(r1)
    lwz r0, 0x234(r1)
    stb r0, -0x8000(r26)
    stb r9, -0x8000(r26)
    lfs f2, 0x60(r1)
    lfs f3, 0x64(r1)
    bl GXProject
    lfs f0, 0x10(r1)
    addi r29, r29, 0x1
    fdivs f0, f0, f31
    stfs f0, -0x8000(r26)
    lfs f0, 0xc(r1)
    fdivs f0, f0, f15
    stfs f0, -0x8000(r26)
    lfs f3, 0x4c(r1)
    lfs f2, 0x2c(r1)
    lfs f1, 0x50(r1)
    fadds f8, f3, f2
    lfs f0, 0x30(r1)
    lfs f6, 0x54(r1)
    fadds f7, f1, f0
    lfs f5, 0x34(r1)
    lfs f2, 0x20(r1)
    fadds f5, f6, f5
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    lfs f4, 0x58(r1)
    lfs f3, 0x38(r1)
    stfs f8, 0x4c(r1)
    fadds f3, f4, f3
    stfs f7, 0x50(r1)
    stfs f5, 0x54(r1)
    stfs f3, 0x58(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_80163F50:
    lwz r0, 0x30(r27)
    cmpw r29, r0
    blt lbl_80163AF4
    addi r30, r30, 0xc
    addi r28, r28, 0x1
lbl_80163F64:
    lwz r0, 0x2c(r27)
    cmpw r28, r0
    blt lbl_80163994
    psq_l f31, 0x368(r1), 0, 0
    lfd f31, 0x360(r1)
    psq_l f30, 0x358(r1), 0, 0
    lfd f30, 0x350(r1)
    psq_l f29, 0x348(r1), 0, 0
    lfd f29, 0x340(r1)
    psq_l f28, 0x338(r1), 0, 0
    lfd f28, 0x330(r1)
    psq_l f27, 0x328(r1), 0, 0
    lfd f27, 0x320(r1)
    psq_l f26, 0x318(r1), 0, 0
    lfd f26, 0x310(r1)
    psq_l f25, 0x308(r1), 0, 0
    lfd f25, 0x300(r1)
    psq_l f24, 0x2f8(r1), 0, 0
    lfd f24, 0x2f0(r1)
    psq_l f23, 0x2e8(r1), 0, 0
    lfd f23, 0x2e0(r1)
    psq_l f22, 0x2d8(r1), 0, 0
    lfd f22, 0x2d0(r1)
    psq_l f21, 0x2c8(r1), 0, 0
    lfd f21, 0x2c0(r1)
    psq_l f20, 0x2b8(r1), 0, 0
    lfd f20, 0x2b0(r1)
    psq_l f19, 0x2a8(r1), 0, 0
    lfd f19, 0x2a0(r1)
    psq_l f18, 0x298(r1), 0, 0
    lfd f18, 0x290(r1)
    psq_l f17, 0x288(r1), 0, 0
    lfd f17, 0x280(r1)
    psq_l f16, 0x278(r1), 0, 0
    lfd f16, 0x270(r1)
    psq_l f15, 0x268(r1), 0, 0
    lfd f15, 0x260(r1)
    psq_l f14, 0x258(r1), 0, 0
    lfd f14, 0x250(r1)
    lmw r26, 0x238(r1)
    lwz r0, 0x374(r1)
    mtlr r0
    addi r1, r1, 0x370
    blr
}

asm void fn_80164014() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r7
    stw r30, 0x38(r1)
    mr r30, r6
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_801641A4
    lfs f1, 0x0(r5)
    addi r3, r1, 0x8
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_8027B680(r2)
    fcmpu cr0, f0, f1
    beq lbl_801640AC
    lfs f0, lbl_8027B678(r2)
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
lbl_801640AC:
    lfs f4, lbl_8027B698(r2)
    lis r0, 0x4330
    lfs f0, 0x10(r1)
    lfs f3, 0x8(r1)
    fmuls f1, f4, f0
    lfs f0, lbl_8027B69C(r2)
    lwz r4, lbl_8027703C(r13)
    stw r0, 0x28(r1)
    fmadds f4, f4, f3, f1
    lfd f2, lbl_8027B6A0(r2)
    lfd f3, lbl_8027B688(r2)
    lfs f1, 0x0(r30)
    fmuls f4, f0, f4
    lfs f0, lbl_8027B6A8(r2)
    fctiwz f4, f4
    stfd f4, 0x18(r1)
    lwz r3, 0x1c(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f4, r4, r0
    fabs f4, f4
    fmul f2, f2, f4
    frsp f2, f2
    fctiwz f2, f2
    stfd f2, 0x20(r1)
    lwz r0, 0x24(r1)
    xori r0, r0, 0xff
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f2, 0x28(r1)
    fsubs f2, f2, f3
    fadds f1, f1, f2
    stfs f1, 0x0(r31)
    lfs f1, 0x0(r31)
    fcmpo cr0, f1, f0
    ble lbl_80164140
    stfs f0, 0x0(r31)
lbl_80164140:
    lfs f1, 0x4(r30)
    lfs f0, lbl_8027B6A8(r2)
    fadds f1, f1, f2
    stfs f1, 0x4(r31)
    lfs f1, 0x4(r31)
    fcmpo cr0, f1, f0
    ble lbl_80164160
    stfs f0, 0x4(r31)
lbl_80164160:
    lfs f1, 0x8(r30)
    lfs f0, lbl_8027B6A8(r2)
    fadds f1, f1, f2
    stfs f1, 0x8(r31)
    lfs f1, 0x8(r31)
    fcmpo cr0, f1, f0
    ble lbl_80164180
    stfs f0, 0x8(r31)
lbl_80164180:
    lfs f1, 0xc(r30)
    lfs f0, lbl_8027B6A8(r2)
    fadds f1, f1, f2
    stfs f1, 0xc(r31)
    lfs f1, 0xc(r31)
    fcmpo cr0, f1, f0
    ble lbl_801641CC
    stfs f0, 0xc(r31)
    b lbl_801641CC
lbl_801641A4:
    lfs f0, 0x0(r30)
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r30)
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r30)
    stfs f0, 0x8(r31)
    lfs f1, 0xc(r30)
    lfs f0, 0x28(r3)
    fmuls f0, f1, f0
    stfs f0, 0xc(r31)
lbl_801641CC:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_801641E4() {
    nofralloc
    cmpwi r6, 0x0
    stwu r1, -0x70(r1)
    bne lbl_80164378
    slwi r0, r6, 2
    lis r7, 0x4330
    add r8, r3, r0
    stw r7, 0x8(r1)
    lwz r0, 0xb4(r8)
    lfd f0, lbl_8027B6B0(r2)
    srwi r0, r0, 24
    stw r7, 0x10(r1)
    lfd f4, lbl_8027B688(r2)
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    stw r7, 0x18(r1)
    fsubs f1, f1, f0
    stw r7, 0x20(r1)
    stfs f1, 0x0(r4)
    lwz r0, 0xb4(r8)
    stw r7, 0x28(r1)
    extrwi r0, r0, 8, 8
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    stw r7, 0x30(r1)
    fsubs f1, f1, f0
    stw r7, 0x38(r1)
    stfs f1, 0x4(r4)
    lwz r0, 0xb4(r8)
    stw r7, 0x40(r1)
    extrwi r0, r0, 8, 16
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    stw r7, 0x48(r1)
    fsubs f1, f1, f0
    stw r7, 0x50(r1)
    stfs f1, 0x8(r4)
    lwz r0, 0xb4(r8)
    stw r7, 0x58(r1)
    clrlwi r0, r0, 24
    stw r0, 0x24(r1)
    lfd f1, 0x20(r1)
    stw r7, 0x60(r1)
    fsubs f1, f1, f0
    stfs f1, 0xc(r4)
    lwz r7, 0xb8(r8)
    lwz r0, 0x30(r3)
    srwi r7, r7, 24
    lfs f2, 0x0(r4)
    stw r7, 0x2c(r1)
    xoris r0, r0, 0x8000
    lfd f1, 0x28(r1)
    stw r0, 0x34(r1)
    fsubs f3, f1, f0
    lfd f1, 0x30(r1)
    fsubs f2, f3, f2
    fsubs f1, f1, f4
    fdivs f1, f2, f1
    stfs f1, 0x0(r5)
    lwz r7, 0xb8(r8)
    lwz r0, 0x30(r3)
    extrwi r7, r7, 8, 8
    lfs f2, 0x4(r4)
    stw r7, 0x3c(r1)
    xoris r0, r0, 0x8000
    lfd f1, 0x38(r1)
    stw r0, 0x44(r1)
    fsubs f3, f1, f0
    lfd f1, 0x40(r1)
    fsubs f2, f3, f2
    fsubs f1, f1, f4
    fdivs f1, f2, f1
    stfs f1, 0x4(r5)
    lwz r7, 0xb8(r8)
    lwz r0, 0x30(r3)
    extrwi r7, r7, 8, 16
    lfs f2, 0x8(r4)
    stw r7, 0x4c(r1)
    xoris r0, r0, 0x8000
    lfd f1, 0x48(r1)
    stw r0, 0x54(r1)
    fsubs f3, f1, f0
    lfd f1, 0x50(r1)
    fsubs f2, f3, f2
    fsubs f1, f1, f4
    fdivs f1, f2, f1
    stfs f1, 0x8(r5)
    lwz r7, 0xb8(r8)
    lwz r0, 0x30(r3)
    clrlwi r7, r7, 24
    lfs f1, 0xc(r4)
    stw r7, 0x5c(r1)
    xoris r0, r0, 0x8000
    lfd f2, 0x58(r1)
    stw r0, 0x64(r1)
    fsubs f2, f2, f0
    lfd f0, 0x60(r1)
    fsubs f1, f2, f1
    fsubs f0, f0, f4
    fdivs f0, f1, f0
    stfs f0, 0xc(r5)
    b lbl_801644FC
lbl_80164378:
    slwi r0, r6, 2
    lis r7, 0x4330
    add r8, r3, r0
    stw r7, 0x60(r1)
    lwz r0, 0xb0(r8)
    lfd f0, lbl_8027B6B0(r2)
    srwi r0, r0, 24
    stw r7, 0x58(r1)
    lfd f4, lbl_8027B688(r2)
    stw r0, 0x64(r1)
    lfd f1, 0x60(r1)
    stw r7, 0x50(r1)
    fsubs f1, f1, f0
    stw r7, 0x48(r1)
    stfs f1, 0x0(r4)
    lwz r0, 0xb0(r8)
    stw r7, 0x40(r1)
    extrwi r0, r0, 8, 8
    stw r0, 0x5c(r1)
    lfd f1, 0x58(r1)
    stw r7, 0x38(r1)
    fsubs f1, f1, f0
    stw r7, 0x30(r1)
    stfs f1, 0x4(r4)
    lwz r0, 0xb0(r8)
    stw r7, 0x28(r1)
    extrwi r0, r0, 8, 16
    stw r0, 0x54(r1)
    lfd f1, 0x50(r1)
    stw r7, 0x20(r1)
    fsubs f1, f1, f0
    stw r7, 0x18(r1)
    stfs f1, 0x8(r4)
    lwz r0, 0xb0(r8)
    stw r7, 0x10(r1)
    clrlwi r0, r0, 24
    stw r0, 0x4c(r1)
    lfd f1, 0x48(r1)
    stw r7, 0x8(r1)
    fsubs f1, f1, f0
    stfs f1, 0xc(r4)
    lwz r7, 0xb4(r8)
    lwz r0, 0x30(r3)
    srwi r7, r7, 24
    lfs f2, 0x0(r4)
    stw r7, 0x44(r1)
    xoris r0, r0, 0x8000
    lfd f1, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f3, f1, f0
    lfd f1, 0x38(r1)
    fsubs f2, f3, f2
    fsubs f1, f1, f4
    fdivs f1, f2, f1
    stfs f1, 0x0(r5)
    lwz r7, 0xb4(r8)
    lwz r0, 0x30(r3)
    extrwi r7, r7, 8, 8
    lfs f2, 0x4(r4)
    stw r7, 0x34(r1)
    xoris r0, r0, 0x8000
    lfd f1, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f3, f1, f0
    lfd f1, 0x28(r1)
    fsubs f2, f3, f2
    fsubs f1, f1, f4
    fdivs f1, f2, f1
    stfs f1, 0x4(r5)
    lwz r7, 0xb4(r8)
    lwz r0, 0x30(r3)
    extrwi r7, r7, 8, 16
    lfs f2, 0x8(r4)
    stw r7, 0x24(r1)
    xoris r0, r0, 0x8000
    lfd f1, 0x20(r1)
    stw r0, 0x1c(r1)
    fsubs f3, f1, f0
    lfd f1, 0x18(r1)
    fsubs f2, f3, f2
    fsubs f1, f1, f4
    fdivs f1, f2, f1
    stfs f1, 0x8(r5)
    lwz r7, 0xb4(r8)
    lwz r0, 0x30(r3)
    clrlwi r7, r7, 24
    lfs f1, 0xc(r4)
    stw r7, 0x14(r1)
    xoris r0, r0, 0x8000
    lfd f2, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f2, f2, f0
    lfd f0, 0x8(r1)
    fsubs f1, f2, f1
    fsubs f0, f0, f4
    fdivs f0, f1, f0
    stfs f0, 0xc(r5)
lbl_801644FC:
    cmplwi r6, 0x1
    ble lbl_80164520
    lwz r7, 0x2c(r3)
    subi r0, r7, 0x2
    cmpw r6, r0
    beq lbl_80164520
    subi r0, r7, 0x1
    cmpw r6, r0
    bne lbl_80164554
lbl_80164520:
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027B67C(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r5)
    fmuls f0, f0, f1
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r5)
    fmuls f0, f0, f1
    stfs f0, 0x8(r5)
    lfs f0, 0xc(r5)
    fmuls f0, f0, f1
    stfs f0, 0xc(r5)
lbl_80164554:
    cmpwi r6, 0x1
    beq lbl_8016456C
    lwz r7, 0x2c(r3)
    subi r0, r7, 0x1
    cmpw r6, r0
    bne lbl_80164628
lbl_8016456C:
    lwz r6, 0x30(r3)
    lis r0, 0x4330
    stw r0, 0x60(r1)
    xoris r6, r6, 0x8000
    lfd f4, lbl_8027B688(r2)
    stw r6, 0x64(r1)
    lfs f2, 0x0(r5)
    lfd f0, 0x60(r1)
    lfs f3, lbl_8027B67C(r2)
    fsubs f1, f0, f4
    lfs f0, 0x0(r4)
    stw r0, 0x58(r1)
    fmuls f1, f2, f1
    stw r0, 0x50(r1)
    stw r0, 0x48(r1)
    fmadds f0, f1, f3, f0
    stfs f0, 0x0(r4)
    lwz r0, 0x30(r3)
    lfs f2, 0x4(r5)
    xoris r0, r0, 0x8000
    lfs f0, 0x4(r4)
    stw r0, 0x5c(r1)
    lfd f1, 0x58(r1)
    fsubs f1, f1, f4
    fmuls f1, f2, f1
    fmadds f0, f1, f3, f0
    stfs f0, 0x4(r4)
    lwz r0, 0x30(r3)
    lfs f2, 0x8(r5)
    xoris r0, r0, 0x8000
    lfs f0, 0x8(r4)
    stw r0, 0x54(r1)
    lfd f1, 0x50(r1)
    fsubs f1, f1, f4
    fmuls f1, f2, f1
    fmadds f0, f1, f3, f0
    stfs f0, 0x8(r4)
    lwz r0, 0x30(r3)
    lfs f2, 0xc(r5)
    xoris r0, r0, 0x8000
    lfs f0, 0xc(r4)
    stw r0, 0x4c(r1)
    lfd f1, 0x48(r1)
    fsubs f1, f1, f4
    fmuls f1, f2, f1
    fmadds f0, f1, f3, f0
    stfs f0, 0xc(r4)
lbl_80164628:
    addi r1, r1, 0x70
    blr
}

asm void fn_80164630() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    lwz r31, 0x2c(r3)
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_8016482C
    lwz r3, 0x0(r31)
    li r4, 0xa
    bl fn_80147F94
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_8016471C
    li r3, 0xb
    bl fn_80085B2C
    mr r4, r3
    addi r3, r1, 0x8
    li r5, 0x140
    li r6, 0xf0
    li r7, 0x4
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    addi r3, r1, 0x8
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
    mr r3, r31
    bl fn_80163818
    b lbl_8016481C
lbl_8016471C:
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_801647C8
    lwz r0, 0x14(r31)
    li r6, 0x0
    lwz r3, 0x10(r31)
    li r7, 0x1
    slwi r0, r0, 2
    lwz r4, 0x18(r31)
    add r3, r3, r0
    lwz r3, 0x4(r3)
    mr r5, r4
    bl fn_800E592C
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
    mr r3, r31
    bl fn_80163070
    b lbl_8016481C
lbl_801647C8:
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
    mr r3, r31
    bl fn_8016292C
lbl_8016481C:
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8016482C:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80164840() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    beq lbl_80164950
    clrlwi. r0, r4, 31
    beq lbl_80164874
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80164B80
lbl_80164874:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80164948
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r6, 0x58(r3)
    cmpwi r6, 0x3e9
    bne lbl_801648B0
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_801648B0
    li r0, 0xf1
    stw r0, 0x4(r31)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80164B80
lbl_801648B0:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_80164948
    lis r4, lbl_8022342C@ha
    lwz r3, 0x4(r3)
    addi r5, r4, lbl_8022342C@l
    lwz r4, 0x54(r5)
    addi r0, r3, 0x3e8
    cmpw r4, r0
    bne lbl_80164948
    lwz r0, 0x20(r31)
    cmplw r6, r0
    bne lbl_80164948
    lwz r0, 0x60(r5)
    cmpwi r0, 0x0
    bne lbl_80164924
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_80164918
    bge lbl_8016493C
    cmpwi r0, 0x0
    bge lbl_8016490C
    b lbl_8016493C
lbl_8016490C:
    li r0, 0xf1
    stw r0, 0x4(r31)
    b lbl_8016493C
lbl_80164918:
    li r0, 0xef
    stw r0, 0x4(r31)
    b lbl_8016493C
lbl_80164924:
    sth r0, 0x1e(r31)
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    bne lbl_8016493C
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_8016493C:
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80164B80
lbl_80164948:
    li r3, 0x0
    b lbl_80164B80
lbl_80164950:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf1
    beq lbl_80164988
    lwz r3, 0xc(r31)
    mr r4, r31
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_80164978
    li r0, 0xef
    stw r0, 0x4(r31)
lbl_80164978:
    cmpwi r3, 0x2
    bne lbl_80164988
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_80164988:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xef
    beq lbl_80164A90
    bge lbl_801649B0
    cmpwi r0, 0x1
    beq lbl_80164A00
    bge lbl_80164B7C
    cmpwi r0, 0x0
    bge lbl_801649C0
    b lbl_80164B7C
lbl_801649B0:
    cmpwi r0, 0xf1
    beq lbl_80164B6C
    bge lbl_80164B7C
    b lbl_80164AA8
lbl_801649C0:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_801649D8
    li r3, 0x0
    b lbl_80164B80
lbl_801649D8:
    lha r3, 0x1c(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x1c(r31)
    bgt lbl_801649F4
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_801649F4:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_80164B7C
lbl_80164A00:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80164A18
    li r3, 0x0
    b lbl_80164B80
lbl_80164A18:
    lfs f2, 0xdc(r31)
    lfs f1, 0xe0(r31)
    lfs f0, lbl_8027B678(r2)
    fadds f1, f2, f1
    stfs f1, 0xdc(r31)
    lfs f1, 0xdc(r31)
    fcmpo cr0, f1, f0
    ble lbl_80164A40
    fsubs f0, f1, f0
    stfs f0, 0xdc(r31)
lbl_80164A40:
    lfs f1, 0xdc(r31)
    lfs f0, lbl_8027B6B8(r2)
    fcmpo cr0, f1, f0
    bge lbl_80164A5C
    lfs f0, lbl_8027B678(r2)
    fadds f0, f1, f0
    stfs f0, 0xdc(r31)
lbl_80164A5C:
    lha r3, 0x1e(r31)
    cmpwi r3, -0x1
    ble lbl_80164A70
    subi r0, r3, 0x1
    sth r0, 0x1e(r31)
lbl_80164A70:
    lha r0, 0x1e(r31)
    cmpwi r0, 0x0
    bne lbl_80164A84
    li r0, 0xef
    stw r0, 0x4(r31)
lbl_80164A84:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_80164B7C
lbl_80164A90:
    li r3, 0xf0
    li r0, 0x0
    stw r3, 0x4(r31)
    lwz r3, 0x24(r31)
    sth r3, 0x1e(r31)
    stw r0, 0x20(r31)
lbl_80164AA8:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80164AC0
    li r3, 0x0
    b lbl_80164B80
lbl_80164AC0:
    lfs f2, 0xdc(r31)
    lfs f1, 0xe0(r31)
    lfs f0, lbl_8027B678(r2)
    fadds f1, f2, f1
    stfs f1, 0xdc(r31)
    lfs f1, 0xdc(r31)
    fcmpo cr0, f1, f0
    ble lbl_80164AE8
    fsubs f0, f1, f0
    stfs f0, 0xdc(r31)
lbl_80164AE8:
    lfs f1, 0xdc(r31)
    lfs f0, lbl_8027B6B8(r2)
    fcmpo cr0, f1, f0
    bge lbl_80164B04
    lfs f0, lbl_8027B678(r2)
    fadds f0, f1, f0
    stfs f0, 0xdc(r31)
lbl_80164B04:
    lha r4, 0x1e(r31)
    lis r3, 0x4330
    lwz r0, 0x24(r31)
    xoris r4, r4, 0x8000
    stw r3, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027B688(r2)
    stw r4, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x28(r31)
    lha r3, 0x1e(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x1e(r31)
    bge lbl_80164B60
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_80164B60:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    beq lbl_80164B7C
lbl_80164B6C:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    stw r0, 0x4(r31)
lbl_80164B7C:
    li r3, 0x0
lbl_80164B80:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void call_zz_80014968_10() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl TskFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80164BB4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, fn_80164840@ha
    stw r0, 0x24(r1)
    addi r0, r5, fn_80164840@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    mr r4, r0
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    li r3, 0x10
    lwz r5, lbl_80277354(r13)
    bl fn_80014F24
    mr. r31, r3
    bne lbl_80164C00
    li r3, 0x0
    b lbl_80164DC8
lbl_80164C00:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80164630@ha
    li r5, 0x19
    addi r4, r4, fn_80164630@l
    mr r29, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, call_zz_80014968_10@ha
    mr r3, r29
    addi r5, r4, call_zz_80014968_10@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0xec
    bl memset
    cmplwi r28, 0x0
    beq lbl_80164C60
    stw r28, 0xc(r31)
lbl_80164C60:
    stw r29, 0x8(r31)
    lis r3, lbl_80205268@ha
    lfs f0, lbl_8027B678(r2)
    addi r3, r3, lbl_80205268@l
    lwz r0, 0x0(r30)
    li r4, 0x0
    stw r0, 0x0(r31)
    lwz r0, 0x4(r30)
    stw r0, 0x2c(r31)
    lwz r0, 0x8(r30)
    stw r0, 0x30(r31)
    stfs f0, 0x28(r31)
    lwz r0, 0xc(r30)
    sth r0, 0x1c(r31)
    lwz r0, 0x10(r30)
    sth r0, 0x1e(r31)
    lwz r0, 0x14(r30)
    stw r0, 0x24(r31)
    lwz r0, 0x34(r30)
    stw r0, 0x20(r31)
    bl fn_800710B0
    stw r3, 0x10(r31)
    lfd f1, lbl_8027B6C0(r2)
    lwz r0, 0x18(r30)
    stw r0, 0x14(r31)
    lwz r0, 0x1c(r30)
    stw r0, 0x18(r31)
    lfs f0, 0x20(r30)
    stfs f0, 0xd4(r31)
    lfs f0, 0x24(r30)
    stfs f0, 0xd8(r31)
    lfs f0, 0x28(r30)
    fneg f0, f0
    stfs f0, 0xe0(r31)
    lfs f0, 0x2c(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe4(r31)
    lfs f0, 0x30(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe8(r31)
    lwz r0, 0x2c(r31)
    cmpwi r0, 0x8
    ble lbl_80164D1C
    li r0, 0x8
    stw r0, 0x2c(r31)
lbl_80164D1C:
    lwz r0, 0x30(r31)
    cmpwi r0, 0x10
    ble lbl_80164D30
    li r0, 0x10
    stw r0, 0x2c(r31)
lbl_80164D30:
    lis r3, lbl_8022342C@ha
    lfd f3, lbl_8027B6C0(r2)
    addi r3, r3, lbl_8022342C@l
    mr r4, r31
    mr r5, r31
    addi r6, r30, 0x38
    li r7, 0x0
    b lbl_80164DB8
lbl_80164D50:
    lwz r0, 0x860(r3)
    cmplwi r0, 0x0
    bne lbl_80164D64
    li r0, 0x0
    stw r0, 0x1(r0)
lbl_80164D64:
    lwz r0, 0x860(r3)
    addi r3, r3, 0x4
    addi r7, r7, 0x1
    stw r0, 0x34(r4)
    lwz r0, 0xc(r6)
    stw r0, 0xb4(r4)
    addi r4, r4, 0x4
    lfs f0, 0x0(r6)
    lfs f1, 0x4(r6)
    fmul f0, f3, f0
    lfs f2, 0x8(r6)
    addi r6, r6, 0x10
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x54(r5)
    stfs f1, 0x58(r5)
    stfs f2, 0x5c(r5)
    addi r5, r5, 0xc
lbl_80164DB8:
    lwz r0, 0x2c(r31)
    cmpw r7, r0
    blt lbl_80164D50
    mr r3, r31
lbl_80164DC8:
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
/* RKO (14/10/26 19:36) — T5.64: C del port de code_8015f048.c, escrito desde el asm: el creador de efecto fn_80160740 con
 * su tarea y su liberador (esquema de code_8014cb78.c: tarea de un pool, fn_80014F24, y GObj de dibujo que la lleva
 * como datos de usuario, tipo 0x70; la tarea muere solo a través de su GObj y el liberador la devuelve a su pool) y los
 * manejadores de proyectil de la tabla lbl_80213490 (fn_80160818, fn_80160BA8, fn_801612EC, fn_8016166C). El dibujo
 * fn_80160244 (con fn_8015F3A4) tiene C desde T5.65 (al final). */
#include "game/gobj.h"
#include "game/tsk.h"
#include "guest/ppcfp.h"
#include "guest/ppcint.h"
#include <string.h>

#define W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)

extern u8 lbl_8022342C[];          /* GameState: +0x54 personaje + 0x3E8, +0x58 id de evento, +0x60 parámetro */

void* fn_80014F24(int prio, void* fn, void* pool);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
s32 fn_80148418(void);
s32 fn_80148434(void* chr, void* t);
void PSMTXMultVec(const f32* m, const void* src, void* dst);

/* RKO (14/10/26 19:36) — T5.64: fn_80160740 (creador), su tarea fn_801603EC con su paso fn_80160350 y su liberador
 * call_zz_80014968_9, desde el asm. T (0x80 B del pool lbl_8027734C): +0x4 flags (los de fn_80148434 empiezan aquí),
 * +0x8 estado, +0xC GObj, +0x10 personaje, +0x1C matriz del hueco (con ella y sin el flag 0x20000, +0x2C = +0x1C ·
 * +0x20), +0x44 frames de la fase 0 (s16), +0x48 frames transcurridos, +0x4C cuenta atrás (s16; -1 = sin fin), +0x50 id
 * de evento, +0x54 duración, +0x58 frames del desvanecido, +0x5C alfa (1.0), +0x60 ángulo con su velocidad +0x6C (en
 * unidades de 1/182.04: se suma fctiwz(182.04·v)), +0x74 -= +0x78. El resto lo rellena el llamador. */
extern gu32 lbl_8027734C;          /* pool de tareas de fn_80160740 (4 × 0x80 B) */
extern const gf32 lbl_8027B5D4;    /* 182.044449 (0x10000/360) */
extern const gf32 lbl_8027B5F8;    /* 1.0 */

void fn_80160244(void* gobj, int pass);
void fn_80160350(void* tp);
s32 fn_801603EC(void* data, u32 msg);
void call_zz_80014968_9(void* data);
void* fn_80160740(void* chr, u32 flags);

/* paso de la tarea: matriz del hueco por el desplazamiento (si hay matriz y no está el flag 0x20000), ángulo +0x60 +=
 * fctiwz(182.04·+0x6C) como float y +0x74 -= +0x78 */
void fn_80160350(void* tp) {
    u8* t = (u8*)tp;

    if (!(W32(t, 0x4) & 0x20000) && W32(t, 0x1C) != 0) PSMTXMultVec(DP(f32, W32(t, 0x1C)), t + 0x20, t + 0x2C);
    F32(t, 0x60) = PPC_FADDS(F32(t, 0x60), (f32)PPC_FCTIWZ(PPC_FMULS(lbl_8027B5D4.v, F32(t, 0x6C))));
    F32(t, 0x74) = PPC_FSUBS(F32(t, 0x74), F32(t, 0x78));
}

/* tarea de fn_80160740: como fn_80151714 (code_8014fdf0.c) con la cabecera desplazada 4 B. Mensajes: 1 → 0xF1 (devuelve
 * 1); 0x800: con el evento 0x3E9, 0xF1 (recibido); si no, solo si va a este personaje (GameState +0x54 = +0x4 del
 * personaje + 0x3E8, con signo) con este id (+0x58 = T+0x50, sin signo): con +0x60 = 0, estado 1 → 0xEF y 0 → 0xF1;
 * con +0x60 ≠ 0, cuenta atrás = +0x60 y 0xF0 vuelve a 1; recibido → 1. Otros mensajes → 0. Sin mensaje (salvo en
 * 0xF1): fn_80148434 (con T+4) da 1 → 0xEF y 2 → 0xF1. Pasos (en pausa, fn_80148418, no avanzan en 0, 1 ni 0xF0): 0 →
 * cuenta T+0x44 y, al llegar a 0, pasa a 1 en el mismo frame; 1 → paso, alfa = transcurridos/duración (1.0 sin
 * duración; sin pasar de 1.0), cuenta atrás hasta 0 → 0xEF y transcurridos + 1; 0xEF → 0xF0 con la cuenta del
 * desvanecido y el evento a 0; 0xF0 → paso, alfa = cuenta/desvanecido y, al pasar de 0, 0xF1; 0xF1 → borrar el GObj
 * (el liberador libera T; a diferencia de fn_80151714, el estado no pasa a -1). Sin mensaje devuelve siempre 0. */
s32 fn_801603EC(void* data, u32 msg) {
    u8* t = (u8*)data;
    s32 r;

    if (msg != 0) {
        if (msg & 1) {
            S32(t, 0x8) = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            u32 ev = W32(lbl_8022342C, 0x58);

            if ((s32)ev == 0x3E9) {
                S32(t, 0x8) = 0xF1;
                TskReciveMsg();
                return 1;
            }
            if (W32(t, 0x10) != 0 && S32(lbl_8022342C, 0x54) == (s32)(W32(DP(u8, W32(t, 0x10)), 0x4) + 0x3E8) &&
                ev == W32(t, 0x50)) {
                r = S32(lbl_8022342C, 0x60);
                if (r == 0) {
                    s32 s = S32(t, 0x8);

                    if (s == 1) {
                        S32(t, 0x8) = 0xEF;
                    } else if (s == 0) {
                        S32(t, 0x8) = 0xF1;
                    }
                } else {
                    S16(t, 0x4C) = (s16)r;
                    if (S32(t, 0x8) == 0xF0) S32(t, 0x8) = 1;
                }
                TskReciveMsg();
                return 1;
            }
        }
        return 0;
    }
    if (S32(t, 0x8) != 0xF1) {
        r = fn_80148434(DP(void, W32(t, 0x10)), t + 4);
        if (r == 1) S32(t, 0x8) = 0xEF;
        if (r == 2) S32(t, 0x8) = 0xF1;
    }
    switch (S32(t, 0x8)) {
    case 0:
        if (fn_80148418() != 0) return 0;
        r = S16(t, 0x44) - 1;
        S16(t, 0x44) = (s16)r;
        if ((s16)r <= 0) S32(t, 0x8) = 1;
        if (S32(t, 0x8) == 0) break;
        /* fallthrough */
    case 1:
        if (fn_80148418() != 0) return 0;
        fn_80160350(t);
        if (S32(t, 0x54) > 0) {
            F32(t, 0x5C) = PPC_FDIVS((f32)W32(t, 0x48), (f32)S32(t, 0x54));
        } else {
            F32(t, 0x5C) = lbl_8027B5F8.v;
        }
        if (F32(t, 0x5C) > lbl_8027B5F8.v) F32(t, 0x5C) = lbl_8027B5F8.v;
        r = S16(t, 0x4C);
        if (r > -1) S16(t, 0x4C) = (s16)(r - 1);
        if (S16(t, 0x4C) == 0) S32(t, 0x8) = 0xEF;
        W32(t, 0x48) = W32(t, 0x48) + 1;
        if (S32(t, 0x8) == 1) break;
        /* fallthrough */
    case 0xEF:
        S32(t, 0x8) = 0xF0;
        S16(t, 0x4C) = (s16)W32(t, 0x58);
        W32(t, 0x50) = 0;
        /* fallthrough */
    case 0xF0:
        if (fn_80148418() != 0) return 0;
        fn_80160350(t);
        F32(t, 0x5C) = PPC_FDIVS((f32)S16(t, 0x4C), (f32)S32(t, 0x58));
        r = S16(t, 0x4C) - 1;
        S16(t, 0x4C) = (s16)r;
        if ((s16)r < 0) S32(t, 0x8) = 0xF1;
        if (S32(t, 0x8) == 0xF0) break;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0xC)));
        break;
    }
    return 0;
}

/* liberador de los datos de usuario del GObj de fn_80160740: la propia tarea */
void call_zz_80014968_9(void* data) {
    TskFree(data);
}

/* crear el efecto: tarea T (fn_801603EC, prioridad 0x10) del pool lbl_8027734C (NULL si no queda), GObj 0x8000
 * (p_link 0x1E) con el dibujo fn_80160244 (gx_link 0x19, prioridad 0xFF) y T como datos con el liberador
 * call_zz_80014968_9; T a 0, +0xC GObj, +0x4 flags, +0x10 personaje y +0x5C = 1.0. Devuelve T. */
void* fn_80160740(void* chr, u32 flags) {
    u8* t;
    HSD_GObj* g;

    t = (u8*)fn_80014F24(0x10, GFNP(fn_801603EC), DP(void, lbl_8027734C.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80160244), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_9), t);
    memset(t, 0, 0x80);
    W32(t, 0xC) = GADDR(g);
    W32(t, 0x4) = flags;
    W32(t, 0x10) = GADDR(chr);
    F32(t, 0x5C) = lbl_8027B5F8.v;
    return t;
}
/* RKO (14/10/26 19:55) — T5.64: los manejadores de proyectil fn_80160818, fn_80160BA8, fn_801612EC y fn_8016166C de la
 * tabla lbl_80213490 (entradas 67, 71, 69 y 68), desde el asm. Proyectil p: +0x10 flags, +0x30/+0x34/+0x38 giro, +0x58
 * objeto de golpe, +0x68 rival alcanzado, +0x9C flags, +0xB8 estado (+0xBC siguiente, +0xC0 espera), +0xC4 bloque w
 * (+0x4 = +0xC8 dueño, +0x14 = +0xD8 modelo, +0x1C/+0x1E hueco, +0x24/+0x28 = +0xE8/+0xEC ángulos, +0x2C/+0x30 =
 * +0xF0/+0xF4 ángulos relativos, +0x38 = +0xFC rapidez, +0x3C = +0x100 posición, +0x54 = +0x118 velocidad, +0x64 giro
 * por frame, +0x6C..+0x74 desplazamiento), +0x188, +0x198. Los tres primeros son agarres a través del compañero del
 * dueño (+0x40): estado 0 = orientar el modelo (giro x de +0xEC − 0x4000 y giro y del ángulo relativo al compañero),
 * colocarlo en su hueco 3 y lanzarlo con el ángulo relativo al dueño; luego mandan eventos de escena (mensaje 0x800 a
 * las tareas de prioridad 0x10, con GameState +0x54 = +0x4 del dueño + 1 y +0x58 = id). fn_8016166C es un proyectil
 * normal (el estado 0 como fn_8010B048 de code_8010a6ac.c) que al tocar algo manda el evento 0. */
extern gu32 lbl_8027703C;          /* tabla de senos (0x4000 por vuelta; coseno = +0x1000) */
extern const gf64 lbl_8027B600;    /* 35.0 (doble) */
extern const gf64 lbl_8027B608;    /* 10.0 (doble) */
extern const gf64 lbl_8027B610;    /* 5.0 (doble) */
extern const gf64 lbl_8027B618;    /* 6.0 (doble) */
extern const gf32 lbl_8027B620;    /* 3.5 */
extern const gf32 lbl_8027B624;    /* 0.0 */
extern const gf32 lbl_8027B630;    /* 0.3 */
extern const gf32 lbl_8027B634;    /* 0.6 */
extern const gf32 lbl_8027B638;    /* 0.8 */
extern const gf32 lbl_8027B63C;    /* 1.2 */
extern const gf32 lbl_8027B640;    /* 1.0 */
extern const gf32 lbl_8027B644;    /* 0.52357 */
extern const gf32 lbl_8027B648;    /* 2π / 0x10000 */

u32 HSD_Rand(void);
f32 fn_80062090(void);
void* fn_80114AE4(void* mp, s32 i);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt);
void fn_801147AC(void* c, u32 v);
void fn_8010C448(void* w);
void fn_8010C47C(void* w, f32 x, s32 both);
void PSMTXIdentity(f32* m);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
void PSMTXCopy(const f32* src, f32* dst);
s32 fn_80160818(void* proj);
s32 fn_80160BA8(void* proj);
s32 fn_801612EC(void* proj);
s32 fn_8016166C(void* proj);

#define PJ_U32(a) (DP(gu32, (a))->v)
#define PJ_S32(a) (DP(gs32, (a))->v)
#define PJ_S16(a) (DP(gs16, (a))->v)
#define PJ_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla (0x4000 por vuelta): índice (a + 2) >> 2 con signo, rlwinm 2,16,29 */
#define PJ_SIN(t, a) PJ_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define PJ_COS(t, a) PJ_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))
#define GS_U32(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define GS_F32(o) (((gf32*)(lbl_8022342C + (o)))->v)

/* fadd/fsub/fdiv de doble con el NaN de Gekko (el de frA; si la operación lo genera, el de PPC) */
static inline f64 pj_dadd(f64 a, f64 b) { return ppcfp_nan2(a + b, a, b); }
static inline f64 pj_dsub(f64 a, f64 b) { return ppcfp_nan2(a - b, a, b); }
static inline f64 pj_ddiv(f64 a, f64 b) { return ppcfp_nan2(a / b, a, b); }

/* evento de escena id del dueño o: GameState +0x58 = id, +0x54 = +0x4 de o + 1 y mensaje 0x800 a las tareas de
 * prioridad 0x10, una vez */
static void pj_event(u32 o, u32 id) {
    GS_U32(0x58) = id;
    GS_U32(0x54) = PJ_U32(o + 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* velocidad (+0x118..+0x120) = rapidez +0xFC por la dirección (ángulo rel, elevación +0xEC) */
static void pj_velocity(u32 p, u32 rel) {
    u32 e = PJ_U32(p + 0xEC), tb;

    tb = lbl_8027703C.v;
    PJ_F32(p + 0x118) = PPC_FMULS(PPC_FMULS(PJ_F32(p + 0xFC), PJ_SIN(tb, rel)), PJ_SIN(tb, e));
    tb = lbl_8027703C.v;
    PJ_F32(p + 0x11C) = PPC_FMULS(PJ_F32(p + 0xFC), -PJ_COS(tb, e));
    tb = lbl_8027703C.v;
    PJ_F32(p + 0x120) = PPC_FMULS(PPC_FMULS(PJ_F32(p + 0xFC), PJ_COS(tb, rel)), PJ_SIN(tb, e));
}

/* ángulos relativos +0xF0 = rel y +0xF4 = +0xEC; giro +0x30 = −rel y +0x34/+0x38 = 0 */
static void pj_angles(u32 p, u32 rel) {
    PJ_U32(p + 0xF0) = rel;
    PJ_U32(p + 0xF4) = PJ_U32(p + 0xEC);
    PJ_U32(p + 0x30) = 0u - PJ_U32(p + 0xF0);
    PJ_U32(p + 0x34) = 0;
    PJ_U32(p + 0x38) = 0;
}

/* estado 0 de los agarres: matriz del modelo = giro x (+0xEC − 0x4000) y giro y (+0xE8 − ángulo del compañero
 * +0x1B0); posición = traslación del hueco 3 del compañero (gnd = 0: y + 35 en doble; gnd = 1: la altura del suelo,
 * fn_80062090); velocidad con el ángulo relativo al dueño; la matriz al modelo (+0x3C+0x74, flag 0x20), ángulos y
 * +0x188 = 0. Devuelve el compañero. */
static u32 pjb_launch(u32 p, s32 gnd) {
    u32 o = PJ_U32(p + 0xC8), part = PJ_U32(o + 0x40), mdl = PJ_U32(p + 0xD8);
    u32 rel = PJ_U32(p + 0xE8) - PJ_U32(part + 0x1B0), e = PJ_U32(p + 0xEC), tb, q, j;
    gf32 m[12], r[12];

    PSMTXIdentity((f32*)m);
    tb = lbl_8027703C.v;
    PSMTXRotTrig((f32*)r, 0x58, PJ_SIN(tb, e - 0x4000u), PJ_COS(tb, e - 0x4000u));
    PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
    tb = lbl_8027703C.v;
    PSMTXRotTrig((f32*)r, 0x59, PJ_SIN(tb, rel), PJ_COS(tb, rel));
    PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
    q = PJ_U32(part + 0x114);
    j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 3, -1));
    if (gnd) {
        u32 x = PJ_U32(j + 0xC), z = PJ_U32(j + 0x2C);
        f32 y = fn_80062090();

        PJ_U32(p + 0x100) = x;
        PJ_F32(p + 0x104) = y;
        PJ_U32(p + 0x108) = z;
    } else {
        f32 y = PPC_FRSP(pj_dadd(lbl_8027B600.v, (f64)PJ_F32(j + 0x1C)));

        PJ_U32(p + 0x100) = PJ_U32(j + 0xC);
        PJ_F32(p + 0x104) = y;
        PJ_U32(p + 0x108) = PJ_U32(j + 0x2C);
    }
    rel = PJ_U32(p + 0xE8) - PJ_U32(o + 0x1B0);
    pj_velocity(p, rel);
    PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
    pj_angles(p, rel);
    PJ_U32(p + 0x188) = 0;
    return part;
}

/* estados comunes: 0xEF = espera +0xC0 frames y pasa a +0xBC; 0xF0 → 0xF1 → -1 y devuelve 1 */
static s32 pj_wait_end(u32 p, s32 st) {
    if (st == 0xEF) {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        return 0;
    }
    if (st == 0xF0) PJ_S32(p + 0xB8) = 0xF1;
    PJ_S32(p + 0xB8) = -1;
    return 1;
}

/* tipo 67: agarre que se queda en el hueco del compañero. 0: colocar (35 más alto) y evento 0 con GameState +0x860 =
 * dueño, +0x864 = hueco 0 del compañero (en crudo), +0x868/+0x86C/+0x870 = p+0x198/+0x10/+0xB8 (direcciones de consola).
 * 0xA: si alguien dejó un modelo en +0x198, posición = su hueco 0 (y + 10 en doble); con rival alcanzado (+0x68) y el
 * bit 0x20 de su +0x144, evento 0xC con +0x860 = rival y +0x864 = su hueco 0, y se olvida el rival. */
s32 fn_80160818(void* proj) {
    u32 p = GADDR(proj);
    u32 o = PJ_U32(p + 0xC8);
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 part, q;

        part = pjb_launch(p, 0);
        GS_U32(0x860) = o;
        q = PJ_U32(part + 0x114);
        GS_U32(0x864) = GA_RAW(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 0, -1));
        GS_U32(0x868) = p + 0x198;
        GS_U32(0x86C) = p + 0x10;
        GS_U32(0x870) = p + 0xB8;
        pj_event(o, 0);
        break;
    }
    case 0xA: {
        u32 t = PJ_U32(p + 0x68);

        if (PJ_U32(p + 0x198) != 0) {
            u32 j = GADDR(fn_80114AE4(DP(void, PJ_U32(p + 0x198)), 0));
            u32 x = PJ_U32(j + 0xC), z = PJ_U32(j + 0x2C);
            f32 y = PPC_FRSP(pj_dadd(lbl_8027B608.v, (f64)PJ_F32(j + 0x1C)));

            PJ_U32(p + 0x100) = x;
            PJ_F32(p + 0x104) = y;
            PJ_U32(p + 0x108) = z;
        }
        if (t != 0 && (PJ_U32(t + 0x144) & 0x20)) {
            u32 q;

            GS_U32(0x860) = t;
            q = PJ_U32(t + 0x114);
            GS_U32(0x864) = GA_RAW(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 0, -1));
            pj_event(o, 0xC);
            PJ_U32(p + 0x68) = 0;
        }
        break;
    }
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_wait_end(p, st);
    }
    return 0;
}

/* tipo 71: agarre al suelo. 0: colocar (a la altura del suelo). 0xA: con rival alcanzado (+0x68) y el bit 0x40 de su
 * +0x144, evento 3 con +0x860 = rival, +0x864 = su hueco 0 y +0x460 = (5 + y del hueco 6 − y del hueco 0) / 6 (en doble
 * y frsp; como poco 3.5, fcmpo: con NaN se queda), fn_801147AC(dueño, 1), se olvida el rival y 0xF1. */
s32 fn_80160BA8(void* proj) {
    u32 p = GADDR(proj);
    u32 o = PJ_U32(p + 0xC8);
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0:
        pjb_launch(p, 1);
        break;
    case 0xA: {
        u32 t = PJ_U32(p + 0x68), q, j0, j6;
        f32 h;

        if (t == 0 || !(PJ_U32(t + 0x144) & 0x40)) break;
        q = PJ_U32(t + 0x114);
        j0 = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 0, -1));
        q = PJ_U32(t + 0x114);
        j6 = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 6, -1));
        h = PPC_FRSP(pj_ddiv(pj_dsub(pj_dadd(lbl_8027B610.v, (f64)PJ_F32(j6 + 0x1C)), (f64)PJ_F32(j0 + 0x1C)),
                             lbl_8027B618.v));
        GS_U32(0x860) = t;
        GS_U32(0x864) = j0;
        GS_F32(0x460) = h;
        if (h < lbl_8027B620.v) GS_F32(0x460) = lbl_8027B620.v;
        pj_event(o, 3);
        fn_801147AC(DP(void, o), 1);
        PJ_U32(p + 0x68) = 0;
        PJ_S32(p + 0xB8) = 0xF1;
        break;
    }
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_wait_end(p, st);
    }
    return 0;
}

/* tipo 69: 0 como fn_80160BA8; 0xF: evento 8 (+0x860 = dueño, +0x864 = 0, +0x86C/+0x870 = p+0x10/+0xB8, +0xAE0..+0xAE8
 * = posición) y dos eventos 7 (+0x860 = dueño, +0x864 = hueco 0 del modelo, +0x460/+0x464 = 0.3/0.6 y luego 0.8/1.2), y
 * pasa a 0x14. */
s32 fn_801612EC(void* proj) {
    u32 p = GADDR(proj);
    u32 o = PJ_U32(p + 0xC8);
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0:
        pjb_launch(p, 1);
        break;
    case 0xF:
        GS_U32(0x860) = o;
        GS_U32(0x864) = 0;
        GS_U32(0x86C) = p + 0x10;
        GS_U32(0x870) = p + 0xB8;
        GS_U32(0xAE0) = PJ_U32(p + 0x100);
        GS_U32(0xAE4) = PJ_U32(p + 0x104);
        GS_U32(0xAE8) = PJ_U32(p + 0x108);
        pj_event(o, 8);
        GS_U32(0x860) = o;
        GS_U32(0x864) = GA_RAW(fn_80114AE4(DP(void, PJ_U32(p + 0xD8)), 0));
        GS_F32(0x460) = lbl_8027B630.v;
        GS_F32(0x464) = lbl_8027B634.v;
        pj_event(o, 7);
        GS_F32(0x460) = lbl_8027B638.v;
        GS_F32(0x464) = lbl_8027B63C.v;
        pj_event(o, 7);
        PJ_S32(p + 0xB8) = 0x14;
        break;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_wait_end(p, st);
    }
    return 0;
}

/* tipo 68: 0 = colocar en el hueco (+0x1C/+0x1E) del dueño o de su compañero (+0x954/+0x40, con 0x200 en +0x9C),
 * orientar el modelo (giro x de 0x4000 − w+0x28 y giro y de w+0x24, relativo al dueño salvo con 0x400) con la traslación
 * (posición = hueco + desplazamiento girado por ese mismo ángulo), lanzar con el ángulo relativo al dueño, fundido 1.0
 * (fn_8010C47C), hueco 0 del objeto de golpe (+0x58) a la matriz del hueco, giro por frame 0.52357, giros +0x38/+0xE8
 * del modelo a 0 y +0x1A4 al azar (±0x2000); 0xA = avanzar (fn_8010C448); 0x28/0x32/0x3C (golpe, choque, suelo) =
 * evento 0 con +0x860 = dueño, +0x460 = escala x del modelo y +0xAE0..+0xAE8 = posición, y 0xF0. */
s32 fn_8016166C(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 o = PJ_U32(w + 0x4), mdl = PJ_U32(w + 0x14), alt, src, q, j, tb, e;
        gf32 m[12], r[12];
        s32 ang, d;
        f32 sn, cs, x, y, z;

        alt = PJ_U32(o + 0x954);
        if (alt == 0) alt = PJ_U32(o + 0x40);
        src = (PJ_U32(p + 0x9C) & 0x200) ? alt : o;
        q = PJ_U32(src + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity((f32*)m);
        if (PJ_U32(p + 0x9C) & 0x400)
            ang = PJ_S32(w + 0x24);
        else
            ang = (s32)(PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        e = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x58, PJ_SIN(tb, e), PJ_COS(tb, e));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x59, PJ_SIN(tb, ang), PJ_COS(tb, ang));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, ang);
        cs = PJ_COS(tb, ang);
        x = PPC_FADDS(PJ_F32(j + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(j + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(j + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXTrans((f32*)r, x, y, z);
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        pj_velocity(p, PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        pj_angles(p, PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        fn_8010C47C(DP(void, w), lbl_8027B640.v, 1);
        {
            u32 s = PJ_U32(PJ_U32(p + 0x58) + 0x3C);
            f32 z0 = lbl_8027B624.v;

            PJ_F32(s + 0x20) = z0;
            PJ_F32(s + 0x24) = z0;
            PJ_F32(s + 0x28) = z0;
            PJ_U32(s + 0x30) = PJ_U32(s + 0x20);
            PJ_U32(s + 0x34) = PJ_U32(s + 0x24);
            PJ_U32(s + 0x38) = PJ_U32(s + 0x28);
            PSMTXMultVec(DP(f32, j), DP(void, s + 0x30), DP(void, s + 0x30));
        }
        PJ_F32(w + 0x64) = lbl_8027B644.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = lbl_8027B624.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = lbl_8027B624.v;
        d = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;   /* rlwinm 14,2,17 + srawi/addze */
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = PPC_FMULS(lbl_8027B648.v, (f32)d);
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        break;
    }
    case 0xA:
        fn_8010C448(DP(void, w));
        break;
    case 0x28:
    case 0x32:
    case 0x3C: {
        u32 o = PJ_U32(w + 0x4);

        GS_U32(0x860) = o;
        GS_U32(0x460) = PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0x14);
        GS_U32(0xAE0) = PJ_U32(w + 0x3C);
        GS_U32(0xAE4) = PJ_U32(w + 0x40);
        GS_U32(0xAE8) = PJ_U32(w + 0x44);
        pj_event(o, 0);
        PJ_S32(p + 0xB8) = 0xF0;
        break;
    }
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_wait_end(p, st);
    }
    return 0;
}
/* RKO (22/10/26 10:41) — T5.73: fn_80161E70, manejador de proyectil de la tabla lbl_80213490 (4655 llamadas en el combate
 * de cuatro de SCON4, sg4_modo20), desde el asm. Es el tipo 68 (fn_8016166C) con otras constantes (las mismas en valor:
 * 1.0, 0.0, 0.52357 y 2π/0x10000 de lbl_8027B660-B66C) y otros eventos. 0 = colocar, orientar y lanzar como fn_8016166C y
 * evento 0xB con GameState +0x860 = dueño, +0x864 = matriz del modelo (+0x3C del modelo + 0x74), +0x868 = p+0x198,
 * +0x86C/+0x870 = p+0x10/+0xB8; 0xA = avanzar (fn_8010C448); 0x28 (golpe) = con rival alcanzado (+0x68), evento 0xD con
 * +0x860 = dueño, +0x864 = rival, +0x868 = su hueco 4 (fn_80114B0C, en crudo), +0xAE0..+0xAE8 = posición y +0xAF0..+0xAF8
 * = velocidad normalizada (sin tocar si su módulo, PSVECMag, es 0: fcmpu + beq, con NaN se normaliza), y en los dos
 * casos 0xA; 0x32/0x3C/0x46 y los demás, nada; 0xEF = espera; 0xF0/0xF1 = fin (-1, devuelve 1). Dueño (+0xC8), modelo
 * (+0xD8) y rival (+0x68) se leen al entrar, en todos los estados, como el asm. */
extern const gf32 lbl_8027B660;    /* 1.0 */
extern const gf32 lbl_8027B664;    /* 0.0 */
extern const gf32 lbl_8027B668;    /* 0.52357 */
extern const gf32 lbl_8027B66C;    /* 2π / 0x10000 */

f32 PSVECMag(const void* v);
s32 fn_80161E70(void* proj);

s32 fn_80161E70(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);
    u32 o = PJ_U32(p + 0xC8), mdl = PJ_U32(p + 0xD8), t = PJ_U32(p + 0x68);

    switch (st) {
    case 0: {
        u32 alt, src, q, j, tb, e;
        gf32 m[12], r[12];
        s32 ang, d;
        f32 sn, cs, x, y, z;

        alt = PJ_U32(o + 0x954);
        if (alt == 0) alt = PJ_U32(o + 0x40);
        src = (PJ_U32(p + 0x9C) & 0x200) ? alt : o;
        q = PJ_U32(src + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity((f32*)m);
        if (PJ_U32(p + 0x9C) & 0x400)
            ang = PJ_S32(w + 0x24);
        else
            ang = (s32)(PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        e = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x58, PJ_SIN(tb, e), PJ_COS(tb, e));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x59, PJ_SIN(tb, ang), PJ_COS(tb, ang));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, ang);
        cs = PJ_COS(tb, ang);
        x = PPC_FADDS(PJ_F32(j + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(j + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(j + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXTrans((f32*)r, x, y, z);
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        pj_velocity(p, PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        pj_angles(p, PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        fn_8010C47C(DP(void, w), lbl_8027B660.v, 1);
        {
            u32 s = PJ_U32(PJ_U32(p + 0x58) + 0x3C);
            f32 z0 = lbl_8027B664.v;

            PJ_F32(s + 0x20) = z0;
            PJ_F32(s + 0x24) = z0;
            PJ_F32(s + 0x28) = z0;
            PJ_U32(s + 0x30) = PJ_U32(s + 0x20);
            PJ_U32(s + 0x34) = PJ_U32(s + 0x24);
            PJ_U32(s + 0x38) = PJ_U32(s + 0x28);
            PSMTXMultVec(DP(f32, j), DP(void, s + 0x30), DP(void, s + 0x30));
        }
        PJ_F32(w + 0x64) = lbl_8027B668.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = lbl_8027B664.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = lbl_8027B664.v;
        d = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;   /* rlwinm 14,2,17 + srawi/addze */
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = PPC_FMULS(lbl_8027B66C.v, (f32)d);
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        GS_U32(0x860) = o;
        GS_U32(0x868) = w + 0xD4;
        GS_U32(0x864) = PJ_U32(mdl + 0x3C) + 0x74;
        GS_U32(0x86C) = p + 0x10;
        GS_U32(0x870) = p + 0xB8;
        pj_event(o, 0xB);
        break;
    }
    case 0xA:
        fn_8010C448(DP(void, w));
        break;
    case 0x28:
        if (t != 0) {
            u32 q;
            f32 mag;

            GS_U32(0x860) = o;
            GS_U32(0x864) = t;
            q = PJ_U32(t + 0x114);
            GS_U32(0x868) = GA_RAW(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 4, -1));
            GS_U32(0xAE0) = PJ_U32(w + 0x3C);
            GS_U32(0xAE4) = PJ_U32(w + 0x40);
            GS_U32(0xAE8) = PJ_U32(w + 0x44);
            mag = PSVECMag(DP(void, w + 0x54));
            if (lbl_8027B664.v != mag) {
                f32 k = PPC_FDIVS(lbl_8027B660.v, mag);

                GS_F32(0xAF0) = PPC_FMULS(PJ_F32(w + 0x54), k);
                GS_F32(0xAF4) = PPC_FMULS(PJ_F32(w + 0x58), k);
                GS_F32(0xAF8) = PPC_FMULS(PJ_F32(w + 0x5C), k);
            }
            pj_event(o, 0xD);
        }
        PJ_S32(p + 0xB8) = 0xA;
        break;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_wait_end(p, st);
    }
    return 0;
}
/* RKO (14/10/26 20:36) — T5.64: fn_8015F048, manejador de proyectil de la tabla lbl_80213490 (entrada 66), desde el asm.
 * Con todo T5.64 integrado salió como stub con 5845 llamadas en la ejecución larga. Estado 0: matriz del modelo = giro x
 * (+0xEC − 0x4000) y giro y del ángulo relativo al dueño, más la traslación; posición = hueco (+0xE0/+0xE2) del dueño +
 * desplazamiento (+0x130/+0x138) girado por ese ángulo, con y = 12 + (+0x134 + suelo) (fn_80062090; la suma de 12 en
 * doble y frsp); velocidad, ángulos, +0x188 = 0 y evento de escena 5 con GameState +0x860 = dueño, +0x86C/+0x870 =
 * p+0x10/+0xB8 y +0xAE0..+0xAE8 = posición. 0xEF = espera; 0xF0/0xF1 = fin (-1, devuelve 1). */
extern const gf64 lbl_8027B5C8;    /* 12.0 (doble) */

s32 fn_8015F048(void* proj);

s32 fn_8015F048(void* proj) {
    u32 p = GADDR(proj);
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 o = PJ_U32(p + 0xC8), mdl = PJ_U32(p + 0xD8), q, j, tb;
        u32 rel = PJ_U32(p + 0xE8) - PJ_U32(o + 0x1B0), e = PJ_U32(p + 0xEC);
        gf32 m[12], r[12];
        f32 sn, cs, x, y, z, g;

        PSMTXIdentity((f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x58, PJ_SIN(tb, e - 0x4000u), PJ_COS(tb, e - 0x4000u));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x59, PJ_SIN(tb, rel), PJ_COS(tb, rel));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        q = PJ_U32(o + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), PJ_S16(p + 0xE0), PJ_S16(p + 0xE2)));
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, rel);
        cs = PJ_COS(tb, rel);
        x = PPC_FADDS(PJ_F32(j + 0xC), PPC_FMADDS(PJ_F32(p + 0x130), cs, PPC_FMULS(PJ_F32(p + 0x138), sn)));
        z = PJ_F32(j + 0x2C);
        g = fn_80062090();
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, rel);
        cs = PJ_COS(tb, rel);
        y = PPC_FRSP(pj_dadd(lbl_8027B5C8.v, (f64)PPC_FADDS(PJ_F32(p + 0x134), g)));
        z = PPC_FADDS(z, PPC_FMADDS(PJ_F32(p + 0x130), -sn, PPC_FMULS(PJ_F32(p + 0x138), cs)));
        PJ_F32(p + 0x100) = x;
        PJ_F32(p + 0x104) = y;
        PJ_F32(p + 0x108) = z;
        PSMTXTrans((f32*)r, x, y, z);
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        rel = PJ_U32(p + 0xE8) - PJ_U32(o + 0x1B0);
        pj_velocity(p, rel);
        PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        pj_angles(p, rel);
        PJ_U32(p + 0x188) = 0;
        GS_U32(0x860) = o;
        GS_U32(0x86C) = p + 0x10;
        GS_U32(0x870) = p + 0xB8;
        GS_U32(0xAE0) = PJ_U32(p + 0x100);
        GS_U32(0xAE4) = PJ_U32(p + 0x104);
        GS_U32(0xAE8) = PJ_U32(p + 0x108);
        pj_event(o, 5);
        break;
    }
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_wait_end(p, st);
    }
    return 0;
}
/* RKO (15/10/26 14:27) — T5.65: el dibujo del efecto de fn_80160740 (fn_80160244, gx_link 0x19) y su disco
 * (fn_8015F3A4), desde el asm (fn_80160244 era un stub con 174 llamadas en la ejecución larga de T5.64).
 * fn_80160244 (GObj, pase; el pase no se mira): T = GObj +0x2C; con el efecto en marcha (T+0x8 ≠ 0), estado de GX de
 * los efectos (fn_80147F94 con los flags T+0x4 y el modo 0xC) y, con el flag 0x800, la copia de pantalla
 * (fn_80085B2C(0xB), 320×240, RGBA8) en el mapa 0, VAT 0 = posición f32 xyz, color RGBA8 y una coordenada f32 st, y el
 * disco; después, siempre (también sin el flag), culling 2 y HSD_StateInvalidate(-1).
 * fn_8015F3A4 (T): un disco en el plano de la pantalla (vectores girados por la inversa de la vista de la cámara
 * actual, PSMTXMultVecSR) alrededor del centro T+0x2C, con n1 = T+0x14 sectores y n2 = T+0x18 anillos de radio R =
 * T+0x74/n2:
 *  - abanico (0xA0, n1 + 2 vértices): el centro con el color T+0x38 (alfa fctiwz(T+0x3B · T+0x5C)) y el anillo 1 con el
 *    color T+0x38 + (2/n2)·(T+0x3C − T+0x38) (por canal, fmadds; alfa por T+0x5C);
 *  - tira (0x98, (n2 − 2)·2·(n1 + 1) vértices): para cada anillo j = 1..n2 − 2 y cada i = 0..n1, el vértice del anillo
 *    j y el del j + 1. Color: en la primera mitad (j < n2/2, división con signo) T+0x38 → T+0x3C con t = (2/n2)·j; en
 *    la segunda, T+0x3C → T+0x40 con t = (2/n2)·(j − (n2/2 − 1)).
 * Ángulo del sector i: fctiwz((f32)fctiwz(182.04·(360/n1 · i))) en unidades de 0x10000 por vuelta (tabla de senos
 * lbl_8027703C); vector (cos·R·j, sin·R·j, 0) girado y sumado al centro. Coordenada de textura: la proyección del
 * vértice (GXProject con la vista, la proyección y el viewport actuales) entre 640×480, más sin(a)·T+0x64·sin(b) en s y
 * cos(a)·T+0x68·cos(b) en t (con el flag 0x10000 de T+0x4; sin él, sin(b) también en t), con b = fctiwz(T+0x60 + C·j)
 * (en el anillo 1 de abanico, C + T+0x60), C = fctiwz(182.04·T+0x70)/n2. Antes de cada PSMTXMultVecSR el asm deja en el
 * vector de salida (cos, sin, 0): se reproduce. Sumas, productos y cocientes con el orden de frA. */
void fn_80147F94(u32 flags, s32 mode);                      /* code_80145bb4.c: estado de GX de los efectos */
void* fn_80085B2C(s32 cmd);                                 /* code_800854d0.c */
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXLoadTexObj(void* obj, u32 id);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac);
void GXSetCullMode(s32 mode);
void HSD_StateInvalidate(int mask);
void GXGetProjectionv(f32* p);
void GXGetViewportv(f32* vp);
void GXProject(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);
f32* HSD_CObjGetInvViewingMtxPtr(void* cobj);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
void fn_8015F3A4(void* tp);
extern const gf32 lbl_8027B5D0;    /* 360.0 */
extern const gf32 lbl_8027B5D8;    /* 640.0 */
extern const gf32 lbl_8027B5DC;    /* 480.0 */
extern const gf32 lbl_8027B5E0;    /* 2.0 */
extern const gf32 lbl_8027B5E4;    /* 0.0 */

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void dsk_fifo_u8(u8 v) { gxfifo_u8(v); }
static void dsk_fifo_f32(f32 v) { gxfifo_f32(v); }

/* ángulo del sector i: fctiwz, int → float (fsubs del 0x4330…) y otra vez fctiwz */
static s32 dsk_angle(f32 a, s32 i) {
    return PPC_FCTIWZ((f32)PPC_FCTIWZ(PPC_FMULS(lbl_8027B5D4.v, PPC_FMULS(a, (f32)i))));
}

/* vértice del anillo de radio r en el ángulo ang (tabla): posición (girada por inv, más el centro c), color (r, g, b
 * ya convertidos y alfa fctiwz(af · T+0x5C)) y coordenada (proyección / 640×480 + desplazamiento con b = fctiwz(bb)) */
static void dsk_vtx(u8* t, const gf32* inv, const gf32* c, const gf32* mtx, const gf32* pm, const gf32* vp, s32 ang,
                    f32 r, u8 cr, u8 cg, u8 cb, f32 af, f32 bb) {
    gf32 v[3], o[3];                                    /* sp+0x60 y sp+0x6C */
    gf32 sx, sy, sz;                                    /* sp+0x10, sp+0xC y sp+0x8 */
    u32 tb = lbl_8027703C.v;
    f32 sn = PJ_SIN(tb, ang), cs = PJ_COS(tb, ang), x, y, z, s, q;
    s32 b;

    o[0].v = cs;
    o[1].v = sn;
    ((gu32*)o)[2].v = ((const gu32*)&lbl_8027B5E4)->v;  /* lfs/stfs: bits */
    v[0].v = PPC_FMULS(cs, r);
    v[1].v = PPC_FMULS(sn, r);
    ((gu32*)v)[2].v = ((const gu32*)&lbl_8027B5E4)->v;
    PSMTXMultVecSR((const f32*)(const void*)inv, (void*)v, (void*)o);
    x = PPC_FADDS(o[0].v, c[0].v);
    y = PPC_FADDS(o[1].v, c[1].v);
    z = PPC_FADDS(o[2].v, c[2].v);
    dsk_fifo_f32(x);
    dsk_fifo_f32(y);
    dsk_fifo_f32(z);
    dsk_fifo_u8(cr);
    dsk_fifo_u8(cg);
    dsk_fifo_u8(cb);
    dsk_fifo_u8((u8)PPC_FCTIWZ(PPC_FMULS(af, F32(t, 0x5C))));
    GXProject(x, y, z, (const void*)mtx, (const f32*)(const void*)pm, (const f32*)(const void*)vp,
              (f32*)(void*)&sx, (f32*)(void*)&sy, (f32*)(void*)&sz);
    s = PPC_FDIVS(sx.v, lbl_8027B5D8.v);
    q = PPC_FDIVS(sy.v, lbl_8027B5DC.v);
    b = PPC_FCTIWZ(bb);
    tb = lbl_8027703C.v;
    if (W32(t, 0x4) & 0x10000) {
        f32 k1 = PPC_FMULS(F32(t, 0x68), PJ_COS(tb, b)), k0 = PPC_FMULS(F32(t, 0x64), PJ_SIN(tb, b));

        dsk_fifo_f32(PPC_FMADDS(PJ_SIN(tb, ang), k0, s));
        dsk_fifo_f32(PPC_FADDS(q, PPC_FMULS(PJ_COS(tb, ang), k1)));
    } else {
        f32 sb = PJ_SIN(tb, b), k1 = PPC_FMULS(F32(t, 0x68), sb), k0 = PPC_FMULS(F32(t, 0x64), sb);

        dsk_fifo_f32(PPC_FMADDS(PJ_SIN(tb, ang), k0, s));
        dsk_fifo_f32(PPC_FADDS(q, PPC_FMULS(PJ_COS(tb, ang), k1)));
    }
}

void fn_8015F3A4(void* tp) {
    u8* t = (u8*)tp;
    gf32 mtx[12], pm[7], vp[6], inv[12], c[3];         /* sp+0x128, sp+0xB8, sp+0x78, sp+0xF8 y sp+0x54 */
    gf32 sx, sy, sz;
    f32 a, rr, cc, s1, ca[4], cd[4];
    s32 i, j, k;

    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])(void*)mtx);
    GXGetProjectionv((f32*)(void*)pm);
    GXGetViewportv((f32*)(void*)vp);
    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(HSD_CObjGetCurrent()), (f32*)(void*)inv);
    a = PPC_FDIVS(lbl_8027B5D0.v, (f32)S32(t, 0x14));
    rr = PPC_FDIVS(F32(t, 0x74), (f32)S32(t, 0x18));
    cc = PPC_FDIVS((f32)PPC_FCTIWZ(PPC_FMULS(lbl_8027B5D4.v, F32(t, 0x70))), (f32)S32(t, 0x18));
    GXBegin(0xA0, 0, (u16)(W32(t, 0x14) + 2));
    /* centro */
    W32(c, 0x0) = W32(t, 0x2C);                       /* lfs/stfs: bits */
    W32(c, 0x4) = W32(t, 0x30);
    W32(c, 0x8) = W32(t, 0x34);
    dsk_fifo_f32(c[0].v);
    dsk_fifo_f32(c[1].v);
    dsk_fifo_f32(c[2].v);
    dsk_fifo_u8(t[0x38]);
    dsk_fifo_u8(t[0x39]);
    dsk_fifo_u8(t[0x3A]);
    dsk_fifo_u8((u8)PPC_FCTIWZ(PPC_FMULS((f32)t[0x3B], F32(t, 0x5C))));
    GXProject(c[0].v, c[1].v, c[2].v, (const void*)mtx, (const f32*)(void*)pm, (const f32*)(void*)vp,
              (f32*)(void*)&sx, (f32*)(void*)&sy, (f32*)(void*)&sz);
    dsk_fifo_f32(PPC_FDIVS(sx.v, lbl_8027B5D8.v));
    dsk_fifo_f32(PPC_FDIVS(sy.v, lbl_8027B5DC.v));
    /* anillo 1 */
    s1 = PPC_FDIVS(lbl_8027B5E0.v, (f32)S32(t, 0x18));
    for (k = 0; k < 4; k++) ca[k] = PPC_FMADDS(s1, PPC_FSUBS((f32)t[0x3C + k], (f32)t[0x38 + k]), (f32)t[0x38 + k]);
    {
        u8 r0 = (u8)PPC_FCTIWZ(ca[0]), g0 = (u8)PPC_FCTIWZ(ca[1]), b0 = (u8)PPC_FCTIWZ(ca[2]);

        for (i = 0; i < S32(t, 0x14) + 1; i++)
            dsk_vtx(t, inv, c, mtx, pm, vp, dsk_angle(a, i), rr, r0, g0, b0, ca[3], PPC_FADDS(cc, F32(t, 0x60)));
    }
    /* anillos 1..n2 − 2 con el siguiente */
    GXBegin(0x98, 0, (u16)((u32)(S32(t, 0x18) - 2) * ((u32)(S32(t, 0x14) + 1) << 1)));
    for (j = 1; j < S32(t, 0x18) - 1; j++) {
        s32 h = S32(t, 0x18) / 2;
        f32 ta, tb2;
        u8 ra, ga, ba, rb, gb, bb;
        f32 rj, rj1, cj, cj1;

        if (j < h) {
            ta = PPC_FMULS(PPC_FDIVS(lbl_8027B5E0.v, (f32)S32(t, 0x18)), (f32)j);
            tb2 = PPC_FMULS(PPC_FDIVS(lbl_8027B5E0.v, (f32)S32(t, 0x18)), (f32)(j + 1));
            for (k = 0; k < 4; k++) {
                f32 c0 = (f32)t[0x38 + k], d = PPC_FSUBS((f32)t[0x3C + k], c0);

                ca[k] = PPC_FMADDS(ta, d, c0);
                cd[k] = PPC_FMADDS(tb2, d, c0);
            }
        } else {
            h = S32(t, 0x18) / 2;
            ta = PPC_FMULS(PPC_FDIVS(lbl_8027B5E0.v, (f32)S32(t, 0x18)), (f32)(s32)((u32)j - (u32)(h - 1)));
            tb2 = PPC_FMULS(PPC_FDIVS(lbl_8027B5E0.v, (f32)S32(t, 0x18)), (f32)(s32)((u32)(j + 1) - (u32)(h - 1)));
            for (k = 0; k < 4; k++) {
                f32 c0 = (f32)t[0x3C + k], d = PPC_FSUBS((f32)t[0x40 + k], c0);

                ca[k] = PPC_FMADDS(ta, d, c0);
                cd[k] = PPC_FMADDS(tb2, d, c0);
            }
        }
        ra = (u8)PPC_FCTIWZ(ca[0]);
        ga = (u8)PPC_FCTIWZ(ca[1]);
        ba = (u8)PPC_FCTIWZ(ca[2]);
        rb = (u8)PPC_FCTIWZ(cd[0]);
        gb = (u8)PPC_FCTIWZ(cd[1]);
        bb = (u8)PPC_FCTIWZ(cd[2]);
        rj = PPC_FMULS(rr, (f32)j);
        cj = PPC_FMULS(cc, (f32)j);
        rj1 = PPC_FMULS(rr, (f32)(j + 1));
        cj1 = PPC_FMULS(cc, (f32)(j + 1));
        for (i = 0; i < S32(t, 0x14) + 1; i++) {
            s32 ang = dsk_angle(a, i);

            dsk_vtx(t, inv, c, mtx, pm, vp, ang, rj, ra, ga, ba, ca[3], PPC_FADDS(F32(t, 0x60), cj));
            dsk_vtx(t, inv, c, mtx, pm, vp, ang, rj1, rb, gb, bb, cd[3], PPC_FADDS(F32(t, 0x60), cj1));
        }
    }
}

void fn_80160244(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));

    (void)pass;
    if (S32(t, 0x8) == 0) return;
    fn_80147F94(W32(t, 0x4), 0xC);
    if (W32(t, 0x4) & 0x800) {
        u8 obj[0x20] __attribute__((aligned(8)));

        GXInitTexObj(obj, fn_80085B2C(0xB), 0x140, 0xF0, 4, 0, 0, 0);
        GXLoadTexObj(obj, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fn_8015F3A4(t);
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}
/* RKO (16/10/26 18:49) — T5.68 (personajes): fn_80160F2C, manejador de proyectil de la tabla lbl_80213490 (tipo 70: un
 * agarre de Jirobo, 32; 125 926 llamadas en tools/pad/chr_ent_bou_kid.pad), desde el asm. 0 = colocar como fn_80160BA8
 * (pjb_launch a la altura del suelo) y dos eventos 6 del dueño: GameState +0x860 = dueño, +0x864 = su hueco 0 (en crudo),
 * +0x86C/+0x870 = p+0x10/+0xB8, +0x64 = 0 en el primero y 1 en el segundo, y +0xAE0..+0xAE8 = posición + (0, -1.6, 0) y
 * luego (0, 1.6, 0) girados por la matriz del hueco 0 (PSMTXMultVecSR; el segundo la relee de +0x864). Los estados
 * 0xA, 0x32, 0x3C y 0xEE no hacen nada; 0xEF/0xF0/0xF1 como los demás (pj_wait_end). */
extern const gf32 lbl_8027B628;    /* -1.6 */
extern const gf32 lbl_8027B62C;    /* 1.6 */
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
s32 fn_80160F2C(void* proj);

static void pj70_event(u32 p, u32 o, u32 j, f32 dy) {
    gf32 v[3];

    v[0].v = lbl_8027B624.v;
    v[1].v = dy;
    v[2].v = lbl_8027B624.v;
    PSMTXMultVecSR(DP(f32, j), (void*)v, (void*)v);
    GS_F32(0xAE0) = PPC_FADDS(PJ_F32(p + 0x100), v[0].v);
    GS_F32(0xAE4) = PPC_FADDS(PJ_F32(p + 0x104), v[1].v);
    GS_F32(0xAE8) = PPC_FADDS(PJ_F32(p + 0x108), v[2].v);
    pj_event(o, 6);
}

s32 fn_80160F2C(void* proj) {
    u32 p = GADDR(proj);
    u32 o = PJ_U32(p + 0xC8);
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 q, j;

        pjb_launch(p, 1);
        GS_U32(0x860) = o;
        q = PJ_U32(o + 0x114);
        j = GA_RAW(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 0, -1));
        GS_U32(0x864) = j;
        GS_U32(0x86C) = p + 0x10;
        GS_U32(0x870) = p + 0xB8;
        GS_U32(0x64) = 0;
        pj70_event(p, o, j, lbl_8027B628.v);
        GS_U32(0x64) = 1;
        pj70_event(p, o, GS_U32(0x864), lbl_8027B62C.v);
        break;
    }
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_wait_end(p, st);
    }
    return 0;
}
/* RKO (28/10/26 19:05) — T5.75 (P4): fn_80161AF8, manejador de proyectil de la tabla lbl_80213490 (lo llama fn_8010742C), desde el asm (era
 * stub; con Kisame (36) y Zabuza (6) de SCON4 sus técnicas de chakra lo alcanzaban unas 4740 veces en el barrido de T7.12). Es
 * fn_801571C4 (code_80156bfc.c) con otros datos: p+0xB8 estado (cmpwi), +0xBC siguiente, +0xC0 espera; o = dueño (p+0xC8),
 * r = su rival (o+0x40), modelo p+0xD8. Estados:
 *  - 0: matriz giro X (p+0xEC - 0x4000) · giro Y (p+0xE8 - r+0x1B0) con la tabla de senos (lbl_8027703C, índice (a + 2) >> 2
 *    con signo, coseno 0x1000 más allá), copiada al modelo (+0x3C, +0x74) con su 0x20; p+0x100..+0x108 = traslación del hueco 3
 *    de r (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa) con la y + 35 (fadd en doble + frsp); velocidad
 *    p+0x118 = p+0xFC·sen a·sen b, +0x11C = p+0xFC·(-cos b), +0x120 = p+0xFC·cos a·sen b (a = p+0xE8 - o+0x1B0, b = p+0xEC);
 *    p+0xF0 = a, p+0xF4 = b, p+0x30 = -p+0xF0, p+0x34/+0x38/+0x188 = 0; y evento de escena 2 (GameState +0x860 = o, +0x864 =
 *    matriz del hueco 0 de o —no de r, como en fn_801571C4—, +0x868 = p+0x198, +0x86C = p+0x10, +0x870 = p+0xB8, +0x54 =
 *    o+0x4 + 1) con mensaje 0x800 a las tareas 0x10;
 *  - 0xA: con p+0x198 (un modelo), p+0x100..+0x108 = traslación de su hueco 0xA (fn_80114AE4), tal cual; y con p+0x68 (un
 *    personaje, leído al entrar) con el bit 0x20 en +0x144: evento de escena 0xC (+0x860 = él, +0x864 = matriz de su hueco 0,
 *    +0x54 = o+0x4 + 1), mensaje 0x800 y p+0x68 = 0;
 *  - 0xEF: espera (+0xC0 - 1; al llegar a ≤ 0, +0xB8 = +0xBC); 0xF0/0xF1: fin (-1, devuelve 1); el resto, nada. */
extern const gf64 lbl_8027B658;    /* 35.0 */
s32 fn_80161AF8(void* proj);

s32 fn_80161AF8(void* proj) {
    u32 p = GADDR(proj);
    s32 st = PJ_S32(p + 0xB8);
    u32 o = PJ_U32(p + 0xC8);
    u32 mdl = PJ_U32(p + 0xD8);
    u32 r = PJ_U32(o + 0x40);
    u32 c = PJ_U32(p + 0x68);
    s32 ret = 0;

    switch (st) {
    case 0: {
        gf32 m[12], t[12];   /* sp+0x44, sp+0x14 */
        u32 a2 = PJ_U32(p + 0xE8) - PJ_U32(r + 0x1B0);
        u32 b = PJ_U32(p + 0xEC);
        u32 tb, q, j, a, g;
        f32 y, sa, sb, ca, cb;

        PSMTXIdentity((f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)t, 0x58, PJ_SIN(tb, b - 0x4000u), PJ_COS(tb, b - 0x4000u));
        PSMTXConcat((f32*)t, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)t, 0x59, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat((f32*)t, (f32*)m, (f32*)m);
        q = PJ_U32(r + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 3, -1));
        y = PJ_F32(j + 0x1C);
        PJ_F32(p + 0x100) = PJ_F32(j + 0xC);
        PJ_F32(p + 0x104) = PPC_FRSP(lbl_8027B658.v + (f64)y);
        PJ_F32(p + 0x108) = PJ_F32(j + 0x2C);
        a = PJ_U32(p + 0xE8) - PJ_U32(o + 0x1B0);
        b = PJ_U32(p + 0xEC);
        tb = lbl_8027703C.v;
        sa = PJ_SIN(tb, a);
        sb = PJ_SIN(tb, b);
        PJ_F32(p + 0x118) = PPC_FMULS(PPC_FMULS(PJ_F32(p + 0xFC), sa), sb);
        tb = lbl_8027703C.v;
        cb = PJ_COS(tb, b);
        PJ_F32(p + 0x11C) = PPC_FMULS(PJ_F32(p + 0xFC), -cb);
        tb = lbl_8027703C.v;
        ca = PJ_COS(tb, a);
        sb = PJ_SIN(tb, b);
        PJ_F32(p + 0x120) = PPC_FMULS(PPC_FMULS(PJ_F32(p + 0xFC), ca), sb);
        PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(p + 0xF0) = a;
        PJ_U32(p + 0xF4) = PJ_U32(p + 0xEC);
        PJ_U32(p + 0x30) = 0u - PJ_U32(p + 0xF0);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        PJ_U32(p + 0x188) = 0;
        GS_U32(0x860) = o;
        q = PJ_U32(o + 0x114);
        g = GA_RAW(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 0, -1));
        GS_U32(0x864) = g;
        GS_U32(0x868) = p + 0x198;
        GS_U32(0x86C) = p + 0x10;
        GS_U32(0x870) = p + 0xB8;
        GS_U32(0x58) = 2;
        GS_U32(0x54) = PJ_U32(o + 0x4) + 1;
        TskSendMsgTOT(0x10, 0x800, 1);
        break;
    }
    case 0xA: {
        u32 mp = PJ_U32(p + 0x198);

        if (mp != 0) {
            u32 j = GADDR(fn_80114AE4(DP(void, mp), 0xA));

            PJ_F32(p + 0x100) = PJ_F32(j + 0xC);
            PJ_F32(p + 0x104) = PJ_F32(j + 0x1C);
            PJ_F32(p + 0x108) = PJ_F32(j + 0x2C);
        }
        if (c != 0 && (PJ_U32(c + 0x144) & 0x20)) {
            u32 q, g;

            GS_U32(0x860) = c;
            q = PJ_U32(c + 0x114);
            g = GA_RAW(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 0, -1));
            GS_U32(0x864) = g;
            GS_U32(0x58) = 0xC;
            GS_U32(0x54) = PJ_U32(o + 0x4) + 1;
            TskSendMsgTOT(0x10, 0x800, 1);
            PJ_U32(p + 0x68) = 0;
        }
        break;
    }
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fallthrough */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        ret = 1;
        break;
    }
    return ret;
}

/* RKO (29/10/26 11:16) — T5.77 (P2): fn_801623B8, manejador de proyectil de la tabla lbl_80213490 (entrada 75; el proyectil del
 * 3MC y del modo 20 de SCON4: 5882 llamadas como stub en sg4_modo_4p_3mc), desde el asm de GNT4 (SCON4 no la parchea;
 * cmpver: igual en las dos versiones). Es fn_80161E70 sin el evento del estado 0 y con otros eventos: 0 = colocar,
 * orientar y lanzar (igual que fn_80161E70, sin evento); 0xA = avanzar (fn_8010C448); 0x28 (golpe) = con rival
 * alcanzado (+0x68), evento 8 con GameState +0x860 = dueño, +0xAE0..+0xAE8 = posición y +0xAF0..+0xAF8 = velocidad
 * normalizada (sin tocar con módulo 0: fcmpu + beq, con NaN se normaliza), y en los dos casos 0xA; 0x32 y 0x3C =
 * lo mismo con el evento 9 (sin mirar al rival) y 0xF0; 0x46 y los demás, nada; 0xEF = espera; 0xF0/0xF1 = fin (-1,
 * devuelve 1). Dueño (+0xC8), modelo (+0xD8) y rival (+0x68) se leen al entrar, como el asm. */
s32 fn_801623B8(void* proj);

static void pj623_hit(u32 w, u32 o, u32 id) {
    f32 mag;

    GS_U32(0x860) = o;
    GS_U32(0xAE0) = PJ_U32(w + 0x3C);
    GS_U32(0xAE4) = PJ_U32(w + 0x40);
    GS_U32(0xAE8) = PJ_U32(w + 0x44);
    mag = PSVECMag(DP(void, w + 0x54));
    if (lbl_8027B664.v != mag) {
        f32 k = PPC_FDIVS(lbl_8027B660.v, mag);

        GS_F32(0xAF0) = PPC_FMULS(PJ_F32(w + 0x54), k);
        GS_F32(0xAF4) = PPC_FMULS(PJ_F32(w + 0x58), k);
        GS_F32(0xAF8) = PPC_FMULS(PJ_F32(w + 0x5C), k);
    }
    pj_event(o, id);
}

s32 fn_801623B8(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);
    u32 o = PJ_U32(p + 0xC8), mdl = PJ_U32(p + 0xD8), t = PJ_U32(p + 0x68);

    switch (st) {
    case 0: {
        u32 alt, src, q, j, tb, e;
        gf32 m[12], r[12];
        s32 ang, d;
        f32 sn, cs, x, y, z;

        alt = PJ_U32(o + 0x954);
        if (alt == 0) alt = PJ_U32(o + 0x40);
        src = (PJ_U32(p + 0x9C) & 0x200) ? alt : o;
        q = PJ_U32(src + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity((f32*)m);
        if (PJ_U32(p + 0x9C) & 0x400)
            ang = PJ_S32(w + 0x24);
        else
            ang = (s32)(PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        e = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x58, PJ_SIN(tb, e), PJ_COS(tb, e));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x59, PJ_SIN(tb, ang), PJ_COS(tb, ang));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, ang);
        cs = PJ_COS(tb, ang);
        x = PPC_FADDS(PJ_F32(j + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(j + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(j + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXTrans((f32*)r, x, y, z);
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        pj_velocity(p, PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        pj_angles(p, PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        fn_8010C47C(DP(void, w), lbl_8027B660.v, 1);
        {
            u32 s = PJ_U32(PJ_U32(p + 0x58) + 0x3C);
            f32 z0 = lbl_8027B664.v;

            PJ_F32(s + 0x20) = z0;
            PJ_F32(s + 0x24) = z0;
            PJ_F32(s + 0x28) = z0;
            PJ_U32(s + 0x30) = PJ_U32(s + 0x20);
            PJ_U32(s + 0x34) = PJ_U32(s + 0x24);
            PJ_U32(s + 0x38) = PJ_U32(s + 0x28);
            PSMTXMultVec(DP(f32, j), DP(void, s + 0x30), DP(void, s + 0x30));
        }
        PJ_F32(w + 0x64) = lbl_8027B668.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = lbl_8027B664.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = lbl_8027B664.v;
        d = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;   /* rlwinm 14,2,17 + srawi/addze */
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = PPC_FMULS(lbl_8027B66C.v, (f32)d);
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        break;
    }
    case 0xA:
        fn_8010C448(DP(void, w));
        break;
    case 0x28:
        if (t != 0) pj623_hit(w, o, 8);
        PJ_S32(p + 0xB8) = 0xA;
        break;
    case 0x32:
    case 0x3C:
        pj623_hit(w, o, 9);
        PJ_S32(p + 0xB8) = 0xF0;
        break;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_wait_end(p, st);
    }
    return 0;
}

/* RKO (30/10/26 08:10) — T5.79 (P1): el efecto de cinta de fn_80164BB4 (lo crea 0x10/02/0D de la VM de efectos, fn_800EA538 de
 * code_800e657c.c), desde el asm: el creador fn_80164BB4, su tarea fn_80164840 y su liberador call_zz_80014968_10 (el
 * esquema de fn_80160740: tarea del pool lbl_80277354 y GObj 0x8000 con el dibujo fn_80164630 que la lleva como datos de
 * usuario, tipo 0x70), el dibujo fn_80164630 con las tres variantes de la cinta (fn_8016292C solo color, fn_80163070 con
 * una textura que corre a lo largo, fn_80163818 con la copia de la pantalla) y sus ayudantes fn_801641E4 (colores del
 * tramo) y fn_80164014 (color del vértice). Ningún escenario las alcanza: validadas con ppcdiff (build/t579/p1/pd).
 * T (0xEC B): +0x0 flags (0x200 = sigue con el evento 0x3E9, 0x800 = copia de pantalla, 0x1000 = textura, 0x20000 =
 * brillo según la dirección de la cámara), +0x4 estado, +0x8 GObj, +0xC personaje, +0x10 fichero de texturas
 * (fn_800710B0 de "chr/cmn/1001") con su índice +0x14 y la imagen +0x18, +0x1C cuenta de la fase 0 (s16), +0x1E cuenta
 * atrás (s16; -1 = sin fin), +0x20 id de evento, +0x24 frames del desvanecido, +0x28 alfa, +0x2C n puntos, +0x30 m
 * tramos por punto, +0x34[n] matriz de cada punto (GameState +0x860[i]), +0x54[n] el punto local (×0.1), +0xB4[n] su
 * color RGBA, +0xD4 avance de la textura por unidad de longitud, +0xD8 (sin uso aquí), +0xDC desplazamiento de la
 * textura con su velocidad +0xE0 (en [-1, 1]), +0xE4/+0xE8 media anchura al principio y al final (×0.1). */
extern gu32 lbl_80277354;          /* pool de tareas de fn_80164BB4 */
extern char lbl_80205268[];        /* "chr/cmn/1001" */
extern const gf32 lbl_8027B678;    /* 1.0 */
extern const gf32 lbl_8027B67C;    /* 0.5 */
extern const gf32 lbl_8027B680;    /* 0.0 */
extern const gf32 lbl_8027B690;    /* 640.0 */
extern const gf32 lbl_8027B694;    /* 480.0 */
extern const gf32 lbl_8027B698;    /* 360.0 */
extern const gf32 lbl_8027B69C;    /* 182.044449 (0x10000/360) */
extern const gf64 lbl_8027B6A0;    /* 255.0 (doble) */
extern const gf32 lbl_8027B6A8;    /* 255.0 */
extern const gf32 lbl_8027B6B8;    /* -1.0 */
extern const gf64 lbl_8027B6C0;    /* 0.1 (doble) */

f32 PSVECDistance(const void* a, const void* b);
void fn_800E592C(void* tex, s32 img, s32 tlut, s32 map, s32 wrap);   /* eft_main.c */
void* fn_800710B0(char* path, u32 flags);                            /* modeldyn.c */
void fn_8016292C(void* tp);
void fn_80163070(void* tp);
void fn_80163818(void* tp);
void fn_80164014(void* tp, f32* cam, f32* q, f32* col, f32* out);
void fn_801641E4(void* tp, f32* col, f32* dc, s32 k);
void fn_80164630(void* gobj, int pass);
s32 fn_80164840(void* data, u32 msg);
void call_zz_80014968_10(void* data);
void* fn_80164BB4(void* chr, void* desc);

/* color del vértice: con el flag 0x20000, col + (fctiwz(255 · |sen a|) ^ 0xFF) por canal (con signo; cada canal con tope
 * 255: fcmpo + ble, con NaN no se recorta), con a = fctiwz(182.04 · (360·v.x + 360·v.z)) y v = q − cam normalizado
 * (si su módulo no es 0: fcmpu, con NaN sí); sin él, el color tal cual (palabras) y el alfa por T+0x28. */
void fn_80164014(void* tp, f32* cam, f32* q, f32* col, f32* out) {
    u8* t = (u8*)tp;
    const gf32* c = (const gf32*)(void*)cam;
    const gf32* p = (const gf32*)(void*)q;
    gf32* k = (gf32*)(void*)col;
    gf32* o = (gf32*)(void*)out;
    s32 i;

    if (W32(t, 0x0) & 0x20000) {
        gf32 v[3];                                     /* sp+0x8 */
        f32 mag, add;
        s32 a, b;
        u32 tb;

        v[0].v = PPC_FSUBS(p[0].v, c[0].v);
        v[1].v = PPC_FSUBS(p[1].v, c[1].v);
        v[2].v = PPC_FSUBS(p[2].v, c[2].v);
        mag = PSVECMag((const void*)v);
        if (lbl_8027B680.v != mag) {
            f32 r = PPC_FDIVS(lbl_8027B678.v, mag);

            v[0].v = PPC_FMULS(v[0].v, r);
            v[1].v = PPC_FMULS(v[1].v, r);
            v[2].v = PPC_FMULS(v[2].v, r);
        }
        a = PPC_FCTIWZ(PPC_FMULS(lbl_8027B69C.v,
                                 PPC_FMADDS(lbl_8027B698.v, v[0].v, PPC_FMULS(lbl_8027B698.v, v[2].v))));
        tb = lbl_8027703C.v;
        b = PPC_FCTIWZ(PPC_FRSP(lbl_8027B6A0.v * (f64)__builtin_fabsf(PJ_F32(tb + (((u32)a + 2u) & 0xFFFCu)))));
        add = (f32)(s32)((u32)b ^ 0xFFu);
        for (i = 0; i < 4; i++) {
            o[i].v = PPC_FADDS(k[i].v, add);
            if (o[i].v > lbl_8027B6A8.v) o[i].v = lbl_8027B6A8.v;
        }
    } else {
        W32(o, 0x0) = W32(k, 0x0);                     /* lfs/stfs: palabras */
        W32(o, 0x4) = W32(k, 0x4);
        W32(o, 0x8) = W32(k, 0x8);
        o[3].v = PPC_FMULS(k[3].v, F32(t, 0x28));
    }
}

/* colores del tramo k: col = el color del punto k − 1 (el 0 en el tramo 0) por canal (R en el byte alto) y dc = (color
 * del punto k (el 1 en el tramo 0) − col) / m; dc a la mitad en los tramos 0, 1, n − 2 y n − 1, y en los tramos 1 y n − 1
 * col avanza media cinta (col + dc·m·0.5, fmadds). Las palabras de color y m se releen en cada canal, como el asm. */
void fn_801641E4(void* tp, f32* col, f32* dc, s32 k) {
    gf32* c = (gf32*)(void*)col;
    gf32* d = (gf32*)(void*)dc;
    u32 b = GADDR(tp) + ((u32)k << 2);                 /* add r8, r3, k·4 */
    u32 o = (k == 0) ? 0xB4 : 0xB0;                    /* color de partida (+0xB4 o +0xB0) y el siguiente (+4) */
    s32 n, i;
    f32 h;

    for (i = 0; i < 4; i++) c[i].v = (f32)((PJ_U32(b + o) >> (24 - 8 * i)) & 0xFFu);
    for (i = 0; i < 4; i++)
        d[i].v = PPC_FDIVS(PPC_FSUBS((f32)((PJ_U32(b + o + 4) >> (24 - 8 * i)) & 0xFFu), c[i].v),
                           (f32)PJ_S32(GADDR(tp) + 0x30));
    n = PJ_S32(GADDR(tp) + 0x2C);
    h = lbl_8027B67C.v;
    if ((u32)k <= 1 || k == n - 2 || k == n - 1) {
        for (i = 0; i < 4; i++) d[i].v = PPC_FMULS(d[i].v, h);
    }
    if (k == 1 || k == PJ_S32(GADDR(tp) + 0x2C) - 1) {
        for (i = 0; i < 4; i++)
            c[i].v = PPC_FMADDS(PPC_FMULS(d[i].v, (f32)PJ_S32(GADDR(tp) + 0x30)), h, c[i].v);
    }
}

/* punto de la B-spline cuadrática uniforme de a, b y c en tt (fmuls/fmadds en el orden del asm): u = 1 − tt,
 * w0 = 0.5·u·u, w1 = u·tt + 0.5, w2 = 0.5·tt·tt; q = c·w2 + (a·w0 + b·w1) */
static void rb_spline(gf32* q, const f32* a, const f32* b, const f32* c, f32 tt) {
    f32 h = lbl_8027B67C.v;
    f32 u = PPC_FSUBS(lbl_8027B678.v, tt);
    f32 w1 = PPC_FMADDS(u, tt, h);
    f32 w0 = PPC_FMULS(PPC_FMULS(h, u), u);
    f32 w2 = PPC_FMULS(PPC_FMULS(h, tt), tt);
    s32 i;

    for (i = 0; i < 3; i++) q[i].v = PPC_FMADDS(c[i], w2, PPC_FMADDS(a[i], w0, PPC_FMULS(b[i], w1)));
}

/* la cinta (fn_8016292C: modo 0; fn_80163070: 1; fn_80163818: 2). Los n puntos (+0x54 por su matriz +0x34) se pasan al
 * mundo; con la cámara actual (columna z de la inversa de la vista y su traslación) se dibuja una tira (0x98) de n·m·2
 * vértices: para cada punto k, la B-spline de (k − 1, k, k + 1) (en los extremos, (0, 0, 1) y (n − 2, n − 1, n − 1)) en
 * t = j/m, j = 0..m − 1; la dirección (al siguiente en j = 0, si no desde el anterior) normalizada (fcmpu: con módulo NaN
 * sí), el lado = dirección × z de la cámara por la media anchura E4 + (E8 − E4)·(j + k·n)/((n + 1)·(m + 1)) (así, con n,
 * en el asm), y los vértices q + lado y q − lado con el color de fn_80164014 (alfa por T+0x28 otra vez). Modo 1: la
 * coordenada (s, 0) y (s, 1), con s desde T+0xDC y s += T+0xD4 · la distancia al anterior (PSVECDistance, antes del
 * PSVECMag); modo 2: la proyección del vértice (GXProject con la vista, la proyección y el viewport, pedidos antes) entre
 * 640×480. Con n = 1 el asm lee el punto 1 sin escribir (pila): aquí, 0. El asm guarda los puntos en un hueco de 8: con
 * n > 8 (solo si fn_80164BB4 cae en su +0x2C = 16, abajo) pisa sus temporales y, con 15 o 16, los registros guardados
 * del marco (la consola se cae al volver); el port los guarda en 16 y aborta con más. */
static void rb_cinta(u8* t, s32 modo) {
    gf32 pt[16 * 3];                                   /* sp+0xC8 (sp+0x184 en el modo 2) */
    gf32 inv[12], mtx[12], pm[7], vp[6];               /* sp+0x98; modo 2: sp+0x124, sp+0xE4 y sp+0xA4 */
    gf32 col[4], dc[4], out[4], q[3], q1[3], prev[3], dir[3], cam[3];
    gf32 sx, sy, sz;
    f32 one = lbl_8027B678.v, cx, cy, cz, s = 0.0f, dist = 0.0f;
    s32 k, j, i;

    memset(pt, 0, sizeof(pt));
    memset(prev, 0, sizeof(prev));
    if (modo == 2) {
        HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])(void*)mtx);
        GXGetProjectionv((f32*)(void*)pm);
        GXGetViewportv((f32*)(void*)vp);
    }
    if (S32(t, 0x2C) > 16) GUEST_CRASH();
    for (i = 0; i < S32(t, 0x2C); i++)
        PSMTXMultVec(DP(f32, W32(t, 0x34 + 4 * i)), DP(void, GADDR(t) + 0x54 + 0xC * (u32)i), (void*)&pt[3 * i]);
    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(HSD_CObjGetCurrent()), (f32*)(void*)inv);
    cx = inv[2].v;
    cy = inv[6].v;
    cz = inv[10].v;
    if (modo == 1) s = F32(t, 0xDC);
    GXBegin(0x98, 0, (u16)(((u32)S32(t, 0x2C) * (u32)S32(t, 0x30)) << 1));
    for (k = 0; k < S32(t, 0x2C); k++) {
        const gf32 *pa, *pb, *pc;
        f32 a[3], b[3], c[3];

        fn_801641E4(t, (f32*)(void*)col, (f32*)(void*)dc, k);
        if (k == 0) {
            pa = &pt[0];
            pb = &pt[0];
            pc = &pt[3];
        } else if (k == S32(t, 0x2C) - 1) {
            pa = &pt[3 * (k - 1)];
            pb = &pt[3 * k];
            pc = &pt[3 * k];
        } else {
            pa = &pt[3 * (k - 1)];
            pb = &pt[3 * k];
            pc = &pt[3 * (k + 1)];
        }
        for (i = 0; i < 3; i++) {
            a[i] = pa[i].v;
            b[i] = pb[i].v;
            c[i] = pc[i].v;
        }
        for (j = 0; j < S32(t, 0x30); j++) {
            f32 mag, w, lx, ly, lz, x, y, z;
            u32 idx, tot;
            s32 v;

            rb_spline(q, a, b, c, PPC_FMULS(PPC_FDIVS(one, (f32)S32(t, 0x30)), (f32)j));
            if (j == 0) {
                rb_spline(q1, a, b, c, PPC_FMULS(PPC_FDIVS(one, (f32)S32(t, 0x30)), (f32)(j + 1)));
                for (i = 0; i < 3; i++) dir[i].v = PPC_FSUBS(q1[i].v, q[i].v);
                if (modo == 1) dist = PSVECDistance((const void*)q1, (const void*)q);
            } else {
                for (i = 0; i < 3; i++) dir[i].v = PPC_FSUBS(q[i].v, prev[i].v);
                if (modo == 1) dist = PSVECDistance((const void*)q, (const void*)prev);
            }
            mag = PSVECMag((const void*)dir);
            if (lbl_8027B680.v != mag) {
                f32 r = PPC_FDIVS(lbl_8027B678.v, mag);

                for (i = 0; i < 3; i++) dir[i].v = PPC_FMULS(dir[i].v, r);
            }
            lx = PPC_FMSUBS(dir[1].v, cz, PPC_FMULS(dir[2].v, cy));
            ly = PPC_FMSUBS(dir[2].v, cx, PPC_FMULS(dir[0].v, cz));
            lz = PPC_FMSUBS(dir[0].v, cy, PPC_FMULS(dir[1].v, cx));
            idx = (u32)j + (u32)k * (u32)S32(t, 0x2C);
            tot = (u32)(S32(t, 0x2C) + 1) * (u32)(S32(t, 0x30) + 1);
            w = PPC_FMADDS(PPC_FSUBS(F32(t, 0xE8), F32(t, 0xE4)), PPC_FDIVS((f32)(s32)idx, (f32)(s32)tot), F32(t, 0xE4));
            W32(cam, 0x0) = W32(inv, 0xC);             /* la posición de la cámara (lfs/stfs) */
            W32(cam, 0x4) = W32(inv, 0x1C);
            W32(cam, 0x8) = W32(inv, 0x2C);
            dir[0].v = PPC_FMULS(lx, w);
            dir[1].v = PPC_FMULS(ly, w);
            dir[2].v = PPC_FMULS(lz, w);
            fn_80164014(t, (f32*)(void*)cam, (f32*)(void*)q, (f32*)(void*)col, (f32*)(void*)out);
            for (v = 0; v < 2; v++) {
                if (v == 0) {
                    x = PPC_FADDS(q[0].v, dir[0].v);
                    y = PPC_FADDS(q[1].v, dir[1].v);
                    z = PPC_FADDS(q[2].v, dir[2].v);
                } else {
                    x = PPC_FSUBS(q[0].v, dir[0].v);
                    y = PPC_FSUBS(q[1].v, dir[1].v);
                    z = PPC_FSUBS(q[2].v, dir[2].v);
                }
                dsk_fifo_f32(x);
                dsk_fifo_f32(y);
                dsk_fifo_f32(z);
                dsk_fifo_u8((u8)PPC_FCTIWZ(out[0].v));
                dsk_fifo_u8((u8)PPC_FCTIWZ(out[1].v));
                dsk_fifo_u8((u8)PPC_FCTIWZ(out[2].v));
                dsk_fifo_u8((u8)PPC_FCTIWZ(PPC_FMULS(out[3].v, F32(t, 0x28))));
                if (modo == 1) {
                    dsk_fifo_f32(s);
                    dsk_fifo_f32(v == 0 ? lbl_8027B680.v : lbl_8027B678.v);
                } else if (modo == 2) {
                    GXProject(x, y, z, (const void*)mtx, (const f32*)(void*)pm, (const f32*)(void*)vp,
                              (f32*)(void*)&sx, (f32*)(void*)&sy, (f32*)(void*)&sz);
                    dsk_fifo_f32(PPC_FDIVS(sx.v, lbl_8027B690.v));
                    dsk_fifo_f32(PPC_FDIVS(sy.v, lbl_8027B694.v));
                }
            }
            for (i = 0; i < 4; i++) col[i].v = PPC_FADDS(col[i].v, dc[i].v);
            W32(prev, 0x0) = W32(q, 0x0);
            W32(prev, 0x4) = W32(q, 0x4);
            W32(prev, 0x8) = W32(q, 0x8);
            if (modo == 1) s = PPC_FMADDS(F32(t, 0xD4), dist, s);
        }
    }
}

void fn_8016292C(void* tp) {
    rb_cinta((u8*)tp, 0);
}

void fn_80163070(void* tp) {
    rb_cinta((u8*)tp, 1);
}

void fn_80163818(void* tp) {
    rb_cinta((u8*)tp, 2);
}

/* dibujo (GObj, pase; el pase no se mira): con el efecto en marcha (T+0x4 ≠ 0), el estado de GX de los efectos
 * (fn_80147F94 con los flags y el modo 0xA) y la cinta: con 0x800, la copia de la pantalla (fn_80085B2C(0xB), 320×240,
 * RGBA8) en el mapa 0, posición f32, color RGBA8 y coordenada f32 (fn_80163818); con 0x1000, la imagen +0x18 del fichero
 * de texturas (fn_800E592C con la entrada +0x14 de la tabla +0x10 + 4 y envoltura 1), y lo mismo (fn_80163070); si no,
 * posición y color (fn_8016292C). Después, culling 2 y HSD_StateInvalidate(-1). */
void fn_80164630(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));
    u32 f;

    (void)pass;
    if (S32(t, 0x4) == 0) return;
    fn_80147F94(W32(t, 0x0), 0xA);
    f = W32(t, 0x0);
    if (f & 0x800) {
        u8 obj[0x20] __attribute__((aligned(8)));

        GXInitTexObj(obj, fn_80085B2C(0xB), 0x140, 0xF0, 4, 0, 0, 0);
        GXLoadTexObj(obj, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fn_80163818(t);
    } else if (f & 0x1000) {
        fn_800E592C(DP(void, PJ_U32(W32(t, 0x10) + (W32(t, 0x14) << 2) + 4)), S32(t, 0x18), S32(t, 0x18), 0, 1);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fn_80163070(t);
    } else {
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        fn_8016292C(t);
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* desplazamiento de la textura: +0xDC += +0xE0, y si pasa de 1 resta 1 y si baja de -1 suma 1 (fcmpo + ble/bge: con
 * NaN nada) */
static void rb_scroll(u8* t) {
    F32(t, 0xDC) = PPC_FADDS(F32(t, 0xDC), F32(t, 0xE0));
    if (F32(t, 0xDC) > lbl_8027B678.v) F32(t, 0xDC) = PPC_FSUBS(F32(t, 0xDC), lbl_8027B678.v);
    if (F32(t, 0xDC) < lbl_8027B6B8.v) F32(t, 0xDC) = PPC_FADDS(F32(t, 0xDC), lbl_8027B678.v);
}

/* tarea de fn_80164BB4: como fn_801603EC con el estado en +0x4. Mensajes: 1 → 0xF1 (devuelve 1); 0x800: con el evento
 * 0x3E9 y sin el flag 0x200, 0xF1 (recibido); si no, solo si va a este personaje (GameState +0x54 = +0x4 del personaje
 * + 0x3E8, con signo) con este id (+0x58 = T+0x20, sin signo): con +0x60 = 0, estado 1 → 0xEF y 0 → 0xF1; con +0x60 ≠ 0,
 * cuenta atrás = +0x60 y 0xF0 vuelve a 1; recibido → 1. Otros mensajes → 0. Sin mensaje (salvo en 0xF1): fn_80148434
 * (personaje, T) da 1 → 0xEF y 2 → 0xF1. Pasos (en pausa, fn_80148418, no avanzan en 0, 1 ni 0xF0): 0 → cuenta +0x1C y,
 * al llegar a 0, pasa a 1 en el mismo frame; 1 → desplazamiento, cuenta atrás (si > -1) hasta 0 → 0xEF; 0xEF → 0xF0 con
 * la cuenta del desvanecido y el evento a 0; 0xF0 → desplazamiento, alfa = cuenta/desvanecido y, al pasar de 0, 0xF1;
 * 0xF1 → borrar el GObj (el liberador libera T) y estado -1. Sin mensaje devuelve siempre 0. */
s32 fn_80164840(void* data, u32 msg) {
    u8* t = (u8*)data;
    s32 r;

    if (msg != 0) {
        if (msg & 1) {
            S32(t, 0x4) = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            u32 ev = W32(lbl_8022342C, 0x58);

            if ((s32)ev == 0x3E9 && !(W32(t, 0x0) & 0x200)) {
                S32(t, 0x4) = 0xF1;
                TskReciveMsg();
                return 1;
            }
            if (W32(t, 0xC) != 0 && S32(lbl_8022342C, 0x54) == (s32)(PJ_U32(W32(t, 0xC) + 0x4) + 0x3E8) &&
                ev == W32(t, 0x20)) {
                r = S32(lbl_8022342C, 0x60);
                if (r == 0) {
                    s32 s = S32(t, 0x4);

                    if (s == 1) {
                        S32(t, 0x4) = 0xEF;
                    } else if (s == 0) {
                        S32(t, 0x4) = 0xF1;
                    }
                } else {
                    S16(t, 0x1E) = (s16)r;
                    if (S32(t, 0x4) == 0xF0) S32(t, 0x4) = 1;
                }
                TskReciveMsg();
                return 1;
            }
        }
        return 0;
    }
    if (S32(t, 0x4) != 0xF1) {
        r = fn_80148434(DP(void, W32(t, 0xC)), t);
        if (r == 1) S32(t, 0x4) = 0xEF;
        if (r == 2) S32(t, 0x4) = 0xF1;
    }
    switch (S32(t, 0x4)) {
    case 0:
        if (fn_80148418() != 0) return 0;
        r = S16(t, 0x1C) - 1;
        S16(t, 0x1C) = (s16)r;
        if ((s16)r <= 0) S32(t, 0x4) = 1;
        if (S32(t, 0x4) == 0) break;
        /* fallthrough */
    case 1:
        if (fn_80148418() != 0) return 0;
        rb_scroll(t);
        r = S16(t, 0x1E);
        if (r > -1) S16(t, 0x1E) = (s16)(r - 1);
        if (S16(t, 0x1E) == 0) S32(t, 0x4) = 0xEF;
        if (S32(t, 0x4) == 1) break;
        /* fallthrough */
    case 0xEF:
        S32(t, 0x4) = 0xF0;
        S16(t, 0x1E) = (s16)W32(t, 0x24);
        W32(t, 0x20) = 0;
        /* fallthrough */
    case 0xF0:
        if (fn_80148418() != 0) return 0;
        rb_scroll(t);
        F32(t, 0x28) = PPC_FDIVS((f32)S16(t, 0x1E), (f32)S32(t, 0x24));
        r = S16(t, 0x1E) - 1;
        S16(t, 0x1E) = (s16)r;
        if ((s16)r < 0) S32(t, 0x4) = 0xF1;
        if (S32(t, 0x4) == 0xF0) break;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x8)));
        S32(t, 0x4) = -1;
        break;
    }
    return 0;
}

/* liberador de los datos de usuario del GObj de fn_80164BB4: la propia tarea */
void call_zz_80014968_10(void* data) {
    TskFree(data);
}

/* crear la cinta con la descripción d (del guion del efecto): tarea T (fn_80164840, prioridad 0x10) del pool
 * lbl_80277354 (NULL si no queda), GObj 0x8000 (p_link 0x1E) con el dibujo fn_80164630 (gx_link 0x19, prioridad 0xFF) y
 * T como datos con el liberador call_zz_80014968_10; T a 0 (0xEC B), +0xC personaje (si no es NULL), +0x8 GObj y, de d:
 * +0x0 flags, +0x4 n, +0x8 m, +0xC/+0x10 cuentas (s16), +0x14 desvanecido, +0x18/+0x1C textura, +0x20/+0x24 (palabras),
 * +0x28 velocidad del desplazamiento (negada), +0x2C/+0x30 anchuras (×0.1 en doble y frsp), +0x34 id de evento y, desde
 * +0x38, un punto por cada 0x10 B (x, y, z ×0.1 y el color). n con tope 8; el asm compara después m con 16 y, si pasa,
 * pone 16 en n (+0x2C, no en +0x30): se reproduce. Cada punto lleva la matriz GameState +0x860[i] (nula: el aserto
 * GUEST_CRASH, como el stw a 1 del asm); las escrituras van por desplazamientos, en el orden del asm. Devuelve T. */
void* fn_80164BB4(void* chr, void* desc) {
    u8* d = (u8*)desc;
    u8* t;
    HSD_GObj* g;
    s32 i;

    t = (u8*)fn_80014F24(0x10, GFNP(fn_80164840), DP(void, lbl_80277354.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80164630), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_10), t);
    memset(t, 0, 0xEC);
    if (chr != NULL) W32(t, 0xC) = GADDR(chr);
    W32(t, 0x8) = GADDR(g);
    W32(t, 0x0) = W32(d, 0x0);
    W32(t, 0x2C) = W32(d, 0x4);
    W32(t, 0x30) = W32(d, 0x8);
    F32(t, 0x28) = lbl_8027B678.v;
    S16(t, 0x1C) = (s16)W32(d, 0xC);
    S16(t, 0x1E) = (s16)W32(d, 0x10);
    W32(t, 0x24) = W32(d, 0x14);
    W32(t, 0x20) = W32(d, 0x34);
    W32(t, 0x10) = GADDR(fn_800710B0(lbl_80205268, 0));
    W32(t, 0x14) = W32(d, 0x18);
    W32(t, 0x18) = W32(d, 0x1C);
    W32(t, 0xD4) = W32(d, 0x20);                       /* lfs/stfs: palabras */
    W32(t, 0xD8) = W32(d, 0x24);
    W32(t, 0xE0) = W32(d, 0x28) ^ 0x80000000u;         /* fneg */
    F32(t, 0xE4) = PPC_FRSP(lbl_8027B6C0.v * (f64)F32(d, 0x2C));
    F32(t, 0xE8) = PPC_FRSP(lbl_8027B6C0.v * (f64)F32(d, 0x30));
    if (S32(t, 0x2C) > 8) W32(t, 0x2C) = 8;
    if (S32(t, 0x30) > 0x10) W32(t, 0x2C) = 0x10;
    for (i = 0; i < S32(t, 0x2C); i++) {
        u32 q = GADDR(d) + 0x38 + 0x10 * (u32)i;
        u32 o = GADDR(t);
        f32 x, y, z;

        if (W32(lbl_8022342C, 0x860 + 4 * i) == 0) GUEST_CRASH();
        PJ_U32(o + 0x34 + 4 * (u32)i) = W32(lbl_8022342C, 0x860 + 4 * i);
        PJ_U32(o + 0xB4 + 4 * (u32)i) = PJ_U32(q + 0xC);
        x = PJ_F32(q + 0x0);
        y = PJ_F32(q + 0x4);
        z = PJ_F32(q + 0x8);
        PJ_F32(o + 0x54 + 0xC * (u32)i) = PPC_FRSP(lbl_8027B6C0.v * (f64)x);
        PJ_F32(o + 0x58 + 0xC * (u32)i) = PPC_FRSP(lbl_8027B6C0.v * (f64)y);
        PJ_F32(o + 0x5C + 0xC * (u32)i) = PPC_FRSP(lbl_8027B6C0.v * (f64)z);
    }
    return t;
}
#endif
