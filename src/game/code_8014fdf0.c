/* RKO (14/10/26 19:03) — T5.64: game/code_8014fdf0.c (0x8014FDF0-0x80156BFC, G4NJDA; 1.er tramo del hueco entre code_8014cb78.c y PPCArch.c; sin parches de SCON4; decomp propio desde el asm de GNT4): creadores de efectos y proyectiles (fn_80150DEC, fn_80151A70, fn_80154B18 y vecinos). En el DOL, su asm original; en el port, C de lo que se alcanza. */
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
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXMultVecSR();
void PSVECDistance();
void PSVECMag();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskReciveMsg();
void fn_80014F24();
void fn_8004F570();
void fn_80062090();
void fn_80085B2C();
void fn_800E592C();
void fn_8010FB5C();
void fn_801100B8();
void fn_801102D4();
void fn_80147F94();
void fn_80148418();
void fn_80148434();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
extern u8 lbl_80222BA8[];
extern u8 lbl_8022342C[];
extern u8 lbl_8027703C[4];
extern u8 lbl_8027732C[4];
extern u8 lbl_80277330[4];
extern u8 lbl_80277350[4];
extern u8 lbl_8027735C[4];
extern u8 lbl_80277360[4];
extern u8 lbl_80277364[4];
extern const gf32 lbl_8027B1F8;
extern const gf32 lbl_8027B1FC;
extern const gf32 lbl_8027B200;
extern const gf32 lbl_8027B204;
extern const gf32 lbl_8027B208;
extern const gf64 lbl_8027B210;
extern const gf32 lbl_8027B218;
extern const gf32 lbl_8027B21C;
extern const gf32 lbl_8027B220;
extern const gf32 lbl_8027B224;
extern const gf64 lbl_8027B228;
extern const gf32 lbl_8027B230;
extern const gf32 lbl_8027B234;
extern const gf32 lbl_8027B238;
extern const gf32 lbl_8027B23C;
extern const gf32 lbl_8027B240;
extern const gf32 lbl_8027B244;
extern const gf64 lbl_8027B248;
extern const gf64 lbl_8027B250;
extern const gf32 lbl_8027B258;
extern const gf32 lbl_8027B25C;
extern const gf32 lbl_8027B260;
extern const gf32 lbl_8027B264;
extern const gf64 lbl_8027B268;
extern const gf32 lbl_8027B270;
extern const gf32 lbl_8027B274;
extern const gf32 lbl_8027B278;
extern const gf32 lbl_8027B27C;
extern const gf32 lbl_8027B280;
extern const gf64 lbl_8027B288;
extern const gf32 lbl_8027B290;
extern const gf32 lbl_8027B294;
extern const gf32 lbl_8027B298;
extern const gf32 lbl_8027B29C;
extern const gf64 lbl_8027B2A0;
extern const gf32 lbl_8027B2A8;
extern const gf32 lbl_8027B2AC;
extern const gf32 lbl_8027B2B0;
extern const gf64 lbl_8027B2B8;
extern const gf32 lbl_8027B2C0;
extern const gf32 lbl_8027B2C4;
extern const gf64 lbl_8027B2C8;
extern const gf32 lbl_8027B2D0;
extern const gf32 lbl_8027B2D4;
extern const gf32 lbl_8027B2D8;
extern const gf64 lbl_8027B2E0;
extern const gf32 lbl_8027B2E8;
extern const gf32 lbl_8027B2EC;
extern const gf32 lbl_8027B2F0;
extern const gf32 lbl_8027B2F4;
extern const gf32 lbl_8027B2F8;
extern const gf32 lbl_8027B2FC;
extern const gf64 lbl_8027B300;
extern const gf32 lbl_8027B308;
extern const gf64 lbl_8027B310;
extern const gf32 lbl_8027B318;
extern const gf32 lbl_8027B31C;
extern const gf64 lbl_8027B320;
void memset();
void fn_8014FDF0();
void fn_801502A8();
void fn_80150494();
void fn_801509F4();
void fn_80150D7C();
void fn_80150DEC();
void fn_80150FA0();
void fn_80151500();
void fn_80151600();
void fn_80151714();
void call_zz_80014968_6();
void fn_80151A70();
void fn_80151C50();
void fn_80151F7C();
void fn_801523A4();
void fn_801527C4();
void fn_801529D4();
void fn_80152B20();
void fn_80152CE0();
void fn_80152D50();
void fn_801533F4();
void call_zz_80014968_7();
void fn_8015376C();
void fn_80153844();
void fn_80153BD8();
void fn_80153D04();
void fn_801543D0();
void fn_80154AA8();
void fn_80154B18();
void fn_80154CD0();
void fn_801550BC();
void fn_80155530();
void fn_80155A3C();
void fn_80155C0C();
void fn_80155DFC();
void fn_8015609C();
void fn_80156780();
void call_zz_80014968_8();

asm void fn_8014FDF0() {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    stw r0, 0xe4(r1)
    stfd f31, 0xd0(r1)
    psq_st f31, 0xd8(r1), 0, 0
    stfd f30, 0xc0(r1)
    psq_st f30, 0xc8(r1), 0, 0
    stfd f29, 0xb0(r1)
    psq_st f29, 0xb8(r1), 0, 0
    stfd f28, 0xa0(r1)
    psq_st f28, 0xa8(r1), 0, 0
    stfd f27, 0x90(r1)
    psq_st f27, 0x98(r1), 0, 0
    stfd f26, 0x80(r1)
    psq_st f26, 0x88(r1), 0, 0
    stmw r21, 0x54(r1)
    mr r23, r3
    mr r24, r4
    lha r4, 0x3c(r4)
    mr r25, r5
    lha r7, 0x38(r3)
    cmpw r4, r7
    bne lbl_8014FE78
    lha r3, 0x3e(r24)
    subi r26, r4, 0x1
    rlwinm r5, r4, 1, 16, 30
    li r4, 0x0
    addi r6, r3, 0x1
    li r3, 0x98
    divw r0, r6, r7
    mullw r0, r0, r7
    subf r28, r0, r6
    bl GXBegin
    b lbl_8014FE94
lbl_8014FE78:
    addi r0, r4, 0x1
    mr r26, r4
    li r28, 0x0
    li r3, 0x98
    rlwinm r5, r0, 1, 16, 30
    li r4, 0x0
    bl GXBegin
lbl_8014FE94:
    lfs f1, lbl_8027B1F8(r2)
    li r29, 0x0
    lfs f0, 0x4c(r23)
    li r30, 0x0
    lfs f29, lbl_8027B1FC(r2)
    lis r21, 0x4330
    fmuls f28, f1, f0
    lfs f30, lbl_8027B208(r2)
    lfd f31, lbl_8027B210(r2)
    lis r22, 0xcc01
    b lbl_8015016C
lbl_8014FEC0:
    lha r4, 0x38(r23)
    addi r5, r28, 0x1
    mulli r31, r28, 0xc
    lwz r7, 0x34(r24)
    addi r3, r1, 0x8
    divw r0, r5, r4
    add r6, r7, r31
    lfs f1, 0x0(r6)
    mullw r0, r0, r4
    subf r27, r0, r5
    mulli r0, r27, 0xc
    add r4, r7, r0
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x4(r6)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x8(r6)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    fcmpu cr0, f29, f1
    beq lbl_8014FF54
    lfs f0, lbl_8027B200(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_8014FF54:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x20
    lfs f5, 0x4(r25)
    lfs f3, 0x0(r25)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x8(r25)
    lfs f4, 0x14(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x20(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x28(r1)
    stfs f0, 0x24(r1)
    bl PSVECMag
    fcmpu cr0, f29, f1
    beq lbl_8014FFCC
    lfs f0, lbl_8027B200(r2)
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
lbl_8014FFCC:
    lfs f3, 0x4c(r23)
    clrlwi. r0, r29, 31
    lfs f2, 0x2c(r1)
    mr r28, r27
    lfs f1, 0x30(r1)
    fneg f8, f3
    fmuls f7, f2, f3
    lfs f0, 0x34(r1)
    fmuls f6, f1, f3
    addi r29, r29, 0x1
    fmuls f5, f0, f3
    stfs f7, 0x20(r1)
    fmuls f3, f0, f8
    stfs f6, 0x24(r1)
    fmuls f4, f1, f8
    fmuls f2, f2, f8
    stfs f5, 0x28(r1)
    lwz r0, 0x34(r24)
    stfs f2, 0x14(r1)
    add r3, r0, r31
    lfs f0, 0x0(r3)
    stfs f4, 0x18(r1)
    fadds f1, f7, f0
    fadds f0, f2, f0
    stfs f3, 0x1c(r1)
    stfs f1, 0x20(r1)
    lfs f2, 0x4(r3)
    stfs f0, 0x14(r1)
    fadds f1, f6, f2
    fadds f0, f4, f2
    stfs f1, 0x24(r1)
    lfs f2, 0x8(r3)
    stfs f0, 0x18(r1)
    fadds f1, f5, f2
    fadds f0, f3, f2
    stfs f1, 0x28(r1)
    stfs f0, 0x1c(r1)
    bne lbl_801500A4
    addi r3, r1, 0x8
    bl PSVECMag
    fdivs f0, f1, f28
    lfs f1, lbl_8027B204(r2)
    lfs f27, lbl_8027B1FC(r2)
    fmuls f0, f1, f0
    fmuls f26, f1, f0
    fcmpo cr0, f26, f27
    bge lbl_80150090
    fmr f1, f27
    b lbl_801500A0
lbl_80150090:
    fcmpo cr0, f26, f1
    ble lbl_8015009C
    b lbl_801500A0
lbl_8015009C:
    fmr f1, f26
lbl_801500A0:
    fadds f26, f27, f1
lbl_801500A4:
    lha r3, 0x3c(r24)
    xoris r0, r30, 0x8000
    stw r0, 0x3c(r1)
    li r0, 0xff
    subi r3, r3, 0x1
    lfs f6, 0x48(r23)
    stw r21, 0x38(r1)
    xoris r3, r3, 0x8000
    lfs f0, 0x20(r1)
    addi r30, r30, 0x1
    lfd f1, 0x38(r1)
    stw r3, 0x44(r1)
    fsubs f5, f1, f31
    lfs f2, 0x14(r1)
    stw r21, 0x40(r1)
    lfd f1, 0x40(r1)
    stfs f0, -0x8000(r22)
    fsubs f4, f1, f31
    lfs f1, 0x18(r1)
    lfs f3, 0x24(r1)
    lfs f0, 0x1c(r1)
    fdivs f4, f5, f4
    stfs f3, -0x8000(r22)
    lfs f3, 0x28(r1)
    stfs f3, -0x8000(r22)
    stb r0, -0x8000(r22)
    stb r0, -0x8000(r22)
    fmuls f3, f30, f4
    stb r0, -0x8000(r22)
    fmuls f3, f6, f3
    fctiwz f3, f3
    stfd f3, 0x48(r1)
    lwz r3, 0x4c(r1)
    stb r3, -0x8000(r22)
    stfs f27, -0x8000(r22)
    lfs f3, lbl_8027B1FC(r2)
    stfs f3, -0x8000(r22)
    stfs f2, -0x8000(r22)
    stfs f1, -0x8000(r22)
    stfs f0, -0x8000(r22)
    stb r0, -0x8000(r22)
    stb r0, -0x8000(r22)
    stb r0, -0x8000(r22)
    stb r3, -0x8000(r22)
    stfs f27, -0x8000(r22)
    fsubs f27, f26, f27
    lfs f0, lbl_8027B200(r2)
    fsubs f26, f26, f27
    stfs f0, -0x8000(r22)
    fadds f27, f27, f26
lbl_8015016C:
    cmpw r30, r26
    blt lbl_8014FEC0
    lfs f4, 0x4c(r23)
    mulli r6, r27, 0xc
    lfs f1, 0x2c(r1)
    lis r4, 0xcc01
    lfs f2, 0x30(r1)
    fneg f5, f4
    lfs f0, 0x34(r1)
    fmuls f3, f1, f4
    li r3, 0xff
    fmuls f7, f2, f4
    li r0, 0x0
    fmuls f6, f0, f4
    stfs f3, 0x20(r1)
    fmuls f1, f1, f5
    stfs f7, 0x24(r1)
    fmuls f2, f2, f5
    fmuls f5, f0, f5
    stfs f6, 0x28(r1)
    lwz r5, 0x34(r24)
    stfs f1, 0x14(r1)
    add r5, r5, r6
    lfs f0, 0x0(r5)
    stfs f2, 0x18(r1)
    fadds f4, f3, f0
    fadds f3, f1, f0
    stfs f5, 0x1c(r1)
    stfs f4, 0x20(r1)
    lfs f1, 0x4(r5)
    stfs f3, 0x14(r1)
    fadds f0, f7, f1
    fadds f2, f2, f1
    stfs f0, 0x24(r1)
    lfs f1, 0x8(r5)
    stfs f2, 0x18(r1)
    fadds f0, f6, f1
    fadds f1, f5, f1
    stfs f0, 0x28(r1)
    stfs f4, -0x8000(r4)
    lfs f0, 0x24(r1)
    stfs f1, 0x1c(r1)
    stfs f0, -0x8000(r4)
    lfs f0, 0x28(r1)
    stfs f0, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r0, -0x8000(r4)
    stfs f27, -0x8000(r4)
    lfs f0, lbl_8027B1FC(r2)
    stfs f0, -0x8000(r4)
    stfs f3, -0x8000(r4)
    stfs f2, -0x8000(r4)
    stfs f1, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r0, -0x8000(r4)
    stfs f27, -0x8000(r4)
    lfs f0, lbl_8027B200(r2)
    stfs f0, -0x8000(r4)
    psq_l f31, 0xd8(r1), 0, 0
    lfd f31, 0xd0(r1)
    psq_l f30, 0xc8(r1), 0, 0
    lfd f30, 0xc0(r1)
    psq_l f29, 0xb8(r1), 0, 0
    lfd f29, 0xb0(r1)
    psq_l f28, 0xa8(r1), 0, 0
    lfd f28, 0xa0(r1)
    psq_l f27, 0x98(r1), 0, 0
    lfd f27, 0x90(r1)
    psq_l f26, 0x88(r1), 0, 0
    lfd f26, 0x80(r1)
    lmw r21, 0x54(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void fn_801502A8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    lwz r31, 0x2c(r3)
    bl HSD_CObjGetCurrent
    lwz r0, 0x4(r31)
    mr r30, r3
    cmpwi r0, 0x1
    ble lbl_8015047C
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_80150324
    lwz r6, 0x24(r31)
    cmplwi r6, 0x0
    beq lbl_80150324
    lis r4, 0x8
    lwz r5, 0x130(r6)
    addi r0, r4, 0x2
    and. r0, r5, r0
    bne lbl_8015047C
    lwz r0, 0x148(r6)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_8015047C
    lwz r0, 0x0(r6)
    clrlwi. r0, r0, 31
    beq lbl_8015047C
    lwz r0, 0x868(r6)
    cmpwi r0, 0x0
    bgt lbl_8015047C
lbl_80150324:
    li r4, 0x7
    bl fn_80147F94
    lwz r5, 0x28(r30)
    addi r3, r1, 0x8
    lwz r4, 0x24(r30)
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
    lfs f0, lbl_8027B1FC(r2)
    fcmpu cr0, f0, f1
    beq lbl_801503A4
    lfs f0, lbl_8027B200(r2)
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
lbl_801503A4:
    lwz r0, 0x1c(r31)
    li r6, 0x0
    lwz r3, 0x18(r31)
    li r7, 0x1
    slwi r0, r0, 2
    lwz r4, 0x20(r31)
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
    lwz r30, 0x14(r31)
    b lbl_80150460
lbl_80150444:
    lha r0, 0x3c(r4)
    cmpwi r0, 0x3
    ble lbl_8015045C
    mr r3, r31
    addi r5, r1, 0x8
    bl fn_8014FDF0
lbl_8015045C:
    lwz r30, 0x8(r30)
lbl_80150460:
    lwz r4, 0x0(r30)
    cmplwi r4, 0x1
    bne lbl_80150444
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8015047C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80150494() {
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
    stmw r26, 0x98(r1)
    mr r27, r3
    mr r28, r4
    lha r3, 0x3a(r3)
    lis r0, 0x4330
    stw r0, 0x80(r1)
    addi r4, r28, 0x10
    xoris r0, r3, 0x8000
    lfd f1, lbl_8027B210(r2)
    stw r0, 0x84(r1)
    addi r5, r1, 0x44
    lfs f2, lbl_8027B200(r2)
    lfd f0, 0x80(r1)
    lwz r3, 0x38(r28)
    fsubs f0, f0, f1
    fdivs f23, f2, f0
    bl PSMTXMultVec
    lha r0, 0x3c(r28)
    lha r29, 0x3e(r28)
    cmpwi r0, 0x0
    lfs f22, lbl_8027B1FC(r2)
    beq lbl_801505BC
    cmpwi r29, 0x0
    beq lbl_8015058C
    subi r0, r29, 0x1
    lwz r3, 0x34(r28)
    mulli r0, r0, 0xc
    add r3, r3, r0
    lfs f2, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x8(r3)
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_801505D8
lbl_8015058C:
    lha r3, 0x38(r27)
    lwz r4, 0x34(r28)
    subi r0, r3, 0x1
    mulli r0, r0, 0xc
    add r3, r4, r0
    lfs f2, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x8(r3)
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_801505D8
lbl_801505BC:
    lwz r3, 0x34(r28)
    lfs f2, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x8(r3)
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_801505D8:
    lfd f26, lbl_8027B210(r2)
    li r31, 0x0
    lfs f27, lbl_8027B228(r2)
    lis r26, 0x4330
    lfs f28, lbl_8027B21C(r2)
    lfs f29, lbl_8027B224(r2)
    lfs f30, lbl_8027B1FC(r2)
    lfs f31, lbl_8027B218(r2)
    lfs f25, lbl_8027B200(r2)
    b lbl_8015094C
lbl_80150600:
    fadds f22, f22, f23
    lfs f4, 0x1c(r28)
    lfs f8, 0x28(r28)
    addi r3, r1, 0x14
    lfs f5, 0x2c(r28)
    fsubs f7, f25, f22
    fmuls f1, f22, f22
    lfs f6, 0x30(r28)
    lfs f3, 0x44(r1)
    fmadds f0, f7, f22, f31
    lfs f2, 0x48(r1)
    fmuls f9, f1, f31
    fmuls f7, f7, f7
    lfs f1, 0x4c(r1)
    fmuls f4, f4, f0
    fmuls f11, f3, f9
    lfs f3, 0x38(r1)
    fmuls f7, f7, f31
    stfs f4, 0x14(r1)
    fmuls f10, f2, f9
    fmuls f9, f1, f9
    lfs f1, 0x20(r28)
    fmuls f21, f8, f7
    fmuls f13, f5, f7
    lfs f2, 0x3c(r1)
    fmuls f5, f1, f0
    fmuls f12, f6, f7
    lfs f1, 0x40(r1)
    fadds f4, f21, f4
    stfs f5, 0x18(r1)
    fadds f8, f13, f5
    lfs f7, 0x24(r28)
    fadds f6, f4, f11
    fadds f5, f8, f10
    stfs f21, 0x20(r1)
    fmuls f0, f7, f0
    stfs f13, 0x24(r1)
    fsubs f3, f6, f3
    fsubs f2, f5, f2
    fadds f7, f12, f0
    stfs f0, 0x1c(r1)
    stfs f4, 0x14(r1)
    fadds f4, f7, f9
    stfs f12, 0x28(r1)
    fsubs f0, f4, f1
    stfs f8, 0x18(r1)
    stfs f7, 0x1c(r1)
    stfs f11, 0x8(r1)
    stfs f10, 0xc(r1)
    stfs f9, 0x10(r1)
    stfs f6, 0x20(r1)
    stfs f5, 0x24(r1)
    stfs f4, 0x28(r1)
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f20, 0x50(r27)
    fmr f21, f1
    fmuls f24, f20, f31
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r26, 0x80(r1)
    fsubs f0, f20, f24
    li r30, 0x0
    stw r0, 0x84(r1)
    lfd f1, 0x80(r1)
    fsubs f1, f1, f26
    fmuls f0, f0, f1
    fdivs f0, f0, f28
    fadds f24, f24, f0
    b lbl_80150940
lbl_80150720:
    cmpwi r30, 0x0
    bne lbl_80150778
    addi r3, r1, 0x14
    bl PSVECMag
    lfs f0, lbl_8027B1FC(r2)
    fcmpu cr0, f0, f1
    beq lbl_80150768
    lfs f0, lbl_8027B200(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
lbl_80150768:
    addi r3, r1, 0x50
    addi r5, r1, 0x2c
    li r4, 0x1
    bl fn_8010FB5C
lbl_80150778:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r26, 0x80(r1)
    lfs f1, lbl_8027B220(r2)
    addi r3, r1, 0x14
    stw r0, 0x84(r1)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f26
    fmuls f0, f27, f0
    fdivs f0, f0, f28
    fadds f2, f29, f0
    bl fn_801102D4
    addi r4, r1, 0x14
    addi r3, r1, 0x50
    mr r5, r4
    bl PSMTXMultVecSR
    addi r3, r1, 0x14
    bl PSVECMag
    fcmpu cr0, f30, f1
    beq lbl_801507F4
    lfs f0, lbl_8027B200(r2)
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
lbl_801507F4:
    lfs f2, 0x2c(r1)
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f24
    fmuls f1, f1, f24
    lfs f20, 0x54(r27)
    fmuls f0, f0, f24
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r26, 0x80(r1)
    fadds f0, f20, f20
    lfs f8, 0x14(r1)
    stw r0, 0x84(r1)
    fneg f9, f20
    lfs f7, 0x18(r1)
    mulli r4, r29, 0xc
    lfd f1, 0x80(r1)
    fsubs f21, f21, f24
    lfs f6, 0x1c(r1)
    fsubs f1, f1, f26
    lfs f5, 0x20(r1)
    lfs f4, 0x24(r1)
    lfs f2, 0x38(r1)
    fmuls f10, f0, f1
    lfs f3, 0x28(r1)
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fdivs f10, f10, f28
    fadds f9, f9, f10
    fmuls f8, f8, f9
    fmuls f7, f7, f9
    fmuls f6, f6, f9
    fadds f5, f5, f8
    stfs f8, 0x14(r1)
    fadds f4, f4, f7
    fadds f3, f3, f6
    stfs f7, 0x18(r1)
    fadds f2, f5, f2
    stfs f6, 0x1c(r1)
    fadds f1, f4, f1
    fadds f0, f3, f0
    lwz r0, 0x34(r28)
    stfs f5, 0x8(r1)
    add r3, r0, r4
    stfs f2, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
    lwz r0, 0x34(r28)
    lfs f20, 0x50(r27)
    add r3, r0, r4
    stfs f4, 0xc(r1)
    lfs f2, 0x0(r3)
    fmuls f24, f20, f31
    lfs f1, 0x4(r3)
    lfs f0, 0x8(r3)
    stfs f3, 0x10(r1)
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r26, 0x88(r1)
    lha r5, 0x38(r27)
    addi r4, r29, 0x1
    stw r0, 0x8c(r1)
    fsubs f0, f20, f24
    divw r0, r4, r5
    lha r3, 0x3c(r28)
    lfd f1, 0x88(r1)
    cmpw r3, r5
    fsubs f1, f1, f26
    fmuls f0, f0, f1
    fdivs f0, f0, f28
    mullw r0, r0, r5
    subf r29, r0, r4
    fadds f24, f24, f0
    bge lbl_8015093C
    addi r0, r3, 0x1
    sth r0, 0x3c(r28)
lbl_8015093C:
    addi r30, r30, 0x1
lbl_80150940:
    fcmpo cr0, f21, f24
    bgt lbl_80150720
    addi r31, r31, 0x1
lbl_8015094C:
    lha r0, 0x3a(r27)
    cmpw r31, r0
    blt lbl_80150600
    mulli r0, r29, 0xc
    lwz r3, 0x34(r28)
    lfs f0, 0x44(r1)
    add r3, r3, r0
    stfs f0, 0x0(r3)
    lfs f0, 0x48(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x4c(r1)
    stfs f0, 0x8(r3)
    sth r29, 0x3e(r28)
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
    lmw r26, 0x98(r1)
    lwz r0, 0x174(r1)
    mtlr r0
    addi r1, r1, 0x170
    blr
}

asm void fn_801509F4() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    beq lbl_80150AA4
    clrlwi. r0, r4, 31
    beq lbl_80150A30
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80150D60
lbl_80150A30:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80150A9C
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r4, 0x58(r3)
    cmpwi r4, 0x3e9
    bne lbl_80150A60
    li r0, 0xf1
    stw r0, 0x4(r31)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80150D60
lbl_80150A60:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf1
    beq lbl_80150A9C
    lwz r3, 0x54(r3)
    lwz r0, 0x28(r31)
    cmpw r3, r0
    bne lbl_80150A9C
    lwz r0, 0x40(r31)
    cmplw r4, r0
    bne lbl_80150A9C
    bl TskReciveMsg
    li r0, 0xef
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80150D60
lbl_80150A9C:
    li r3, 0x0
    b lbl_80150D60
lbl_80150AA4:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x3
    bge lbl_80150AC0
    cmpwi r0, 0x0
    beq lbl_80150B20
    bge lbl_80150ACC
    b lbl_80150B20
lbl_80150AC0:
    cmpwi r0, 0xf0
    beq lbl_80150B0C
    b lbl_80150B20
lbl_80150ACC:
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80150AE0
    li r3, 0x0
    b lbl_80150D60
lbl_80150AE0:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80150B20
    lwz r3, 0x24(r31)
    lwz r4, 0x2c(r31)
    lwz r0, 0x110(r3)
    cmplw r4, r0
    beq lbl_80150B20
    li r0, 0xef
    stw r0, 0x4(r31)
    b lbl_80150B20
lbl_80150B0C:
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80150B20
    li r3, 0x0
    b lbl_80150D60
lbl_80150B20:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xef
    beq lbl_80150CE0
    bge lbl_80150B54
    cmpwi r0, 0x1
    beq lbl_80150BF4
    bge lbl_80150B48
    cmpwi r0, 0x0
    bge lbl_80150B64
    b lbl_80150D5C
lbl_80150B48:
    cmpwi r0, 0x3
    bge lbl_80150D5C
    b lbl_80150C6C
lbl_80150B54:
    cmpwi r0, 0xf1
    beq lbl_80150D4C
    bge lbl_80150D5C
    b lbl_80150CF0
lbl_80150B64:
    lwz r0, 0x34(r31)
    lis r3, lbl_80222BA8@ha
    lha r4, 0x38(r31)
    addi r3, r3, lbl_80222BA8@l
    mulli r0, r0, 0xc
    mullw r4, r4, r0
    bl F_LoadMalloc
    stw r3, 0x30(r31)
    lwz r5, 0x14(r31)
    b lbl_80150BA0
lbl_80150B8C:
    lha r0, 0x38(r31)
    stw r3, 0x34(r4)
    mulli r0, r0, 0xc
    lwz r5, 0x8(r5)
    add r3, r3, r0
lbl_80150BA0:
    lwz r4, 0x0(r5)
    cmplwi r4, 0x1
    bne lbl_80150B8C
    lwz r29, 0x14(r31)
    b lbl_80150BE0
lbl_80150BB4:
    lwz r3, 0x38(r30)
    addi r4, r30, 0x10
    addi r5, r30, 0x1c
    bl PSMTXMultVec
    lha r3, 0x3c(r30)
    addi r0, r3, 0x1
    sth r0, 0x3c(r30)
    lha r3, 0x3e(r30)
    addi r0, r3, 0x1
    sth r0, 0x3e(r30)
    lwz r29, 0x8(r29)
lbl_80150BE0:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_80150BB4
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_80150BF4:
    lwz r29, 0x14(r31)
    b lbl_80150C44
lbl_80150BFC:
    lfs f0, 0x1c(r30)
    addi r4, r30, 0x10
    addi r5, r30, 0x1c
    stfs f0, 0x28(r30)
    lfs f0, 0x20(r30)
    stfs f0, 0x2c(r30)
    lfs f0, 0x24(r30)
    stfs f0, 0x30(r30)
    lwz r3, 0x38(r30)
    bl PSMTXMultVec
    lwz r3, 0x34(r30)
    lfs f0, 0x1c(r30)
    stfs f0, 0x0(r3)
    lfs f0, 0x20(r30)
    stfs f0, 0x4(r3)
    lfs f0, 0x24(r30)
    stfs f0, 0x8(r3)
    lwz r29, 0x8(r29)
lbl_80150C44:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_80150BFC
    lha r3, 0x3c(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x3c(r31)
    bgt lbl_80150D5C
    li r0, 0x2
    stw r0, 0x4(r31)
lbl_80150C6C:
    lwz r29, 0x14(r31)
    b lbl_80150CAC
lbl_80150C74:
    lfs f0, 0x1c(r30)
    addi r4, r30, 0x10
    addi r5, r30, 0x1c
    stfs f0, 0x28(r30)
    lfs f0, 0x20(r30)
    stfs f0, 0x2c(r30)
    lfs f0, 0x24(r30)
    stfs f0, 0x30(r30)
    lwz r3, 0x38(r30)
    bl PSMTXMultVec
    mr r3, r31
    mr r4, r30
    bl fn_80150494
    lwz r29, 0x8(r29)
lbl_80150CAC:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_80150C74
    lha r3, 0x3e(r31)
    cmpwi r3, -0x1
    ble lbl_80150D5C
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x3e(r31)
    bgt lbl_80150D5C
    li r0, 0xef
    stw r0, 0x4(r31)
    b lbl_80150D5C
lbl_80150CE0:
    li r0, 0xf0
    stw r0, 0x4(r31)
    lwz r0, 0x44(r31)
    sth r0, 0x3e(r31)
lbl_80150CF0:
    lha r4, 0x3e(r31)
    lis r3, 0x4330
    lwz r0, 0x44(r31)
    xoris r4, r4, 0x8000
    stw r3, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027B210(r2)
    stw r4, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x48(r31)
    lha r3, 0x3e(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x3e(r31)
    bge lbl_80150D5C
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_80150D4C:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    stw r0, 0x4(r31)
lbl_80150D5C:
    li r3, 0x0
lbl_80150D60:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80150D7C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r5, 0x14(r3)
    b lbl_80150DAC
lbl_80150D98:
    lwz r4, lbl_8027732C(r13)
    lwz r0, 0x0(r4)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r4)
    lwz r5, 0x8(r5)
lbl_80150DAC:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x1
    bne lbl_80150D98
    lwz r4, 0x30(r31)
    cmplwi r4, 0x0
    beq lbl_80150DD0
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80150DD0:
    mr r3, r31
    bl TskFree
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80150DEC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r7, fn_801509F4@ha
    stw r0, 0x24(r1)
    addi r0, r7, fn_801509F4@l
    stmw r27, 0xc(r1)
    mr r28, r5
    mr r29, r3
    mr r30, r4
    mr r27, r6
    mr r4, r0
    li r3, 0x10
    lwz r5, lbl_80277360(r13)
    bl fn_80014F24
    mr. r31, r3
    bne lbl_80150E34
    li r3, 0x0
    b lbl_80150F8C
lbl_80150E34:
    li r4, 0x0
    li r5, 0x58
    bl memset
    li r3, 0x1
    addi r0, r31, 0xc
    stw r3, 0xc(r31)
    cmplwi r29, 0x0
    stw r0, 0x10(r31)
    stw r0, 0x14(r31)
    beq lbl_80150E78
    stw r29, 0x24(r31)
    lwz r3, 0x4(r29)
    addi r0, r3, 0x3e8
    stw r0, 0x28(r31)
    lwz r0, 0x110(r29)
    stw r0, 0x2c(r31)
    b lbl_80150E84
lbl_80150E78:
    lwz r0, 0x0(r31)
    oris r0, r0, 0x1
    stw r0, 0x0(r31)
lbl_80150E84:
    sth r28, 0x38(r31)
    srwi r0, r28, 31
    add r0, r0, r28
    lfs f0, lbl_8027B200(r2)
    sth r27, 0x3a(r31)
    srawi r0, r0, 1
    addi r29, r31, 0xc
    li r27, 0x0
    stw r0, 0x44(r31)
    stfs f0, 0x48(r31)
    b lbl_80150F1C
lbl_80150EB0:
    lwz r4, lbl_8027732C(r13)
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_80150EC8
    li r28, 0x0
    b lbl_80150ED4
lbl_80150EC8:
    lwz r0, 0x0(r3)
    addi r28, r3, 0x4
    stw r0, 0x0(r4)
lbl_80150ED4:
    cmplwi r28, 0x0
    beq lbl_80150F24
    addi r3, r28, 0x4
    li r4, 0x0
    li r5, 0x3c
    bl memset
    lwz r3, 0x14(r31)
    addi r4, r28, 0x4
    addi r27, r27, 0x1
    stw r4, 0x4(r3)
    stw r28, 0x4(r28)
    stw r29, 0x8(r28)
    lwz r0, 0x14(r31)
    stw r0, 0xc(r28)
    stw r4, 0x14(r31)
    lwz r3, 0x34(r31)
    addi r0, r3, 0x1
    stw r0, 0x34(r31)
lbl_80150F1C:
    cmpw r27, r30
    blt lbl_80150EB0
lbl_80150F24:
    lwz r0, 0x34(r31)
    cmplwi r0, 0x0
    bne lbl_80150F40
    mr r3, r31
    bl TskFree
    li r3, 0x0
    b lbl_80150F8C
lbl_80150F40:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_801502A8@ha
    li r5, 0x19
    addi r4, r4, fn_801502A8@l
    mr r28, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_80150D7C@ha
    mr r3, r28
    addi r5, r4, fn_80150D7C@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    stw r28, 0x8(r31)
    mr r3, r31
lbl_80150F8C:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80150FA0() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stfd f30, 0x100(r1)
    psq_st f30, 0x108(r1), 0, 0
    stfd f29, 0xf0(r1)
    psq_st f29, 0xf8(r1), 0, 0
    stfd f28, 0xe0(r1)
    psq_st f28, 0xe8(r1), 0, 0
    stfd f27, 0xd0(r1)
    psq_st f27, 0xd8(r1), 0, 0
    stfd f26, 0xc0(r1)
    psq_st f26, 0xc8(r1), 0, 0
    stfd f25, 0xb0(r1)
    psq_st f25, 0xb8(r1), 0, 0
    stfd f24, 0xa0(r1)
    psq_st f24, 0xa8(r1), 0, 0
    stmw r21, 0x74(r1)
    lfs f27, lbl_8027B234(r2)
    mr r23, r3
    lfd f28, lbl_8027B248(r2)
    li r24, 0x0
    lfs f29, lbl_8027B230(r2)
    li r22, 0x0
    lfs f30, lbl_8027B238(r2)
    lis r28, 0x4330
    lfd f31, lbl_8027B250(r2)
    lis r29, 0xcc01
lbl_80151018:
    li r3, 0x98
    li r4, 0x0
    li r5, 0x2a
    bl GXBegin
    addi r3, r24, 0x1
    xoris r27, r24, 0x8000
    mulli r0, r3, 0x1e
    xoris r30, r22, 0x8000
    xoris r31, r3, 0x8000
    li r25, 0x0
    xoris r21, r0, 0x8000
    li r26, 0x0
lbl_80151048:
    stw r27, 0x4c(r1)
    xoris r4, r25, 0x8000
    lwz r0, 0x0(r23)
    stw r28, 0x48(r1)
    lfs f2, 0x74(r23)
    rlwinm. r0, r0, 0, 14, 14
    lfd f0, 0x48(r1)
    stw r4, 0x1c(r1)
    fsubs f1, f0, f28
    lfs f0, 0x44(r23)
    stw r28, 0x18(r1)
    lfs f4, 0x6c(r23)
    fmadds f0, f2, f1, f0
    lfd f3, 0x18(r1)
    stw r27, 0xc(r1)
    fsubs f2, f3, f28
    lfs f1, 0x3c(r23)
    fmuls f0, f27, f0
    stw r28, 0x8(r1)
    fmadds f2, f4, f2, f1
    lfs f6, 0x70(r23)
    lfd f3, 0x8(r1)
    fctiwz f0, f0
    stw r4, 0x34(r1)
    fsubs f5, f3, f28
    stfd f0, 0x50(r1)
    fmuls f3, f27, f2
    lfs f4, 0x40(r23)
    stw r28, 0x30(r1)
    fmadds f4, f6, f5, f4
    lfs f2, 0x78(r23)
    lfd f1, 0x30(r1)
    lwz r3, 0x54(r1)
    fsubs f1, f1, f28
    lfs f0, 0x48(r23)
    addi r0, r3, 0x2
    stw r4, 0x2c(r1)
    fmuls f4, f27, f4
    lwz r6, lbl_8027703C(r13)
    fmadds f0, f2, f1, f0
    stw r28, 0x28(r1)
    fctiwz f1, f3
    rlwinm r0, r0, 0, 16, 29
    fctiwz f2, f4
    stw r27, 0x44(r1)
    stfd f1, 0x20(r1)
    fmuls f0, f27, f0
    lfd f1, 0x28(r1)
    lwz r3, 0x24(r1)
    fctiwz f0, f0
    stfd f2, 0x10(r1)
    fsubs f1, f1, f28
    addi r3, r3, 0x2
    stw r28, 0x40(r1)
    rlwinm r4, r3, 0, 16, 29
    stfd f0, 0x38(r1)
    fmuls f26, f29, f1
    lwz r5, 0x14(r1)
    lwz r3, 0x3c(r1)
    addi r5, r5, 0x2
    lfs f1, 0x64(r23)
    lfsx f0, r6, r0
    addi r3, r3, 0x2
    rlwinm r5, r5, 0, 16, 29
    lfd f2, 0x40(r1)
    fmuls f0, f1, f0
    lfs f3, 0x5c(r23)
    fsubs f1, f2, f28
    lfsx f2, r6, r4
    rlwinm r0, r3, 0, 16, 29
    lfs f5, 0x60(r23)
    fmadds f3, f3, f2, f26
    lfsx f4, r6, r5
    fmadds f0, f30, f1, f0
    lfs f2, 0x68(r23)
    lfsx f1, r6, r0
    fmadds f25, f5, f4, f3
    fmadds f24, f2, f1, f0
    beq lbl_801511FC
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x54(r1)
    lfd f3, lbl_8027B248(r2)
    stw r0, 0x50(r1)
    lfs f2, lbl_8027B240(r2)
    lfd f0, 0x50(r1)
    lfs f1, lbl_8027B244(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027B23C(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fadds f25, f25, f0
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4c(r1)
    lfd f3, lbl_8027B248(r2)
    stw r0, 0x48(r1)
    lfs f2, lbl_8027B240(r2)
    lfd f0, 0x48(r1)
    lfs f1, lbl_8027B244(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027B23C(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fadds f24, f24, f0
lbl_801511FC:
    xoris r3, r26, 0x8000
    xoris r0, r25, 0x8000
    stw r3, 0x54(r1)
    stw r28, 0x50(r1)
    lfd f0, 0x50(r1)
    stw r30, 0x4c(r1)
    fsubs f1, f0, f28
    stw r28, 0x48(r1)
    lfd f0, 0x48(r1)
    stfs f1, -0x8000(r29)
    fsubs f0, f0, f28
    stw r28, 0x40(r1)
    stfs f0, -0x8000(r29)
    lbz r3, 0x7f(r23)
    lfs f0, 0x38(r23)
    stw r3, 0x44(r1)
    lbz r5, 0x7e(r23)
    lfd f1, 0x40(r1)
    lbz r4, 0x7d(r23)
    fsubs f1, f1, f31
    lbz r3, 0x7c(r23)
    stw r31, 0x64(r1)
    fmuls f0, f1, f0
    stb r3, -0x8000(r29)
    stb r4, -0x8000(r29)
    fctiwz f0, f0
    stb r5, -0x8000(r29)
    stfd f0, 0x38(r1)
    lwz r3, 0x3c(r1)
    stw r28, 0x60(r1)
    stb r3, -0x8000(r29)
    lfd f0, 0x60(r1)
    stfs f25, -0x8000(r29)
    fsubs f1, f0, f28
    stfs f24, -0x8000(r29)
    stw r0, 0x24(r1)
    lfs f2, 0x74(r23)
    stw r28, 0x20(r1)
    lfs f0, 0x44(r23)
    lfd f3, 0x20(r1)
    fmadds f0, f2, f1, f0
    stw r31, 0x34(r1)
    fsubs f2, f3, f28
    lfs f3, 0x6c(r23)
    stw r28, 0x30(r1)
    lfs f1, 0x3c(r23)
    lfd f4, 0x30(r1)
    fmuls f0, f27, f0
    fmadds f1, f3, f2, f1
    stw r0, 0x14(r1)
    fsubs f5, f4, f28
    lfs f6, 0x70(r23)
    stw r28, 0x10(r1)
    fmuls f4, f27, f1
    lfs f3, 0x40(r23)
    fctiwz f0, f0
    lfd f2, 0x10(r1)
    fmadds f5, f6, f5, f3
    lfs f3, 0x78(r23)
    stfd f0, 0x68(r1)
    fctiwz f4, f4
    fsubs f2, f2, f28
    lfs f1, 0x48(r23)
    lwz r3, 0x6c(r1)
    fmuls f5, f27, f5
    fmadds f0, f3, f2, f1
    stfd f4, 0x18(r1)
    addi r0, r3, 0x2
    lwz r6, lbl_8027703C(r13)
    fctiwz f1, f5
    fmuls f0, f27, f0
    lwz r3, 0x1c(r1)
    rlwinm r0, r0, 0, 16, 29
    stfd f1, 0x28(r1)
    fctiwz f0, f0
    addi r3, r3, 0x2
    rlwinm r4, r3, 0, 16, 29
    lwz r3, 0x2c(r1)
    stw r31, 0x5c(r1)
    addi r3, r3, 0x2
    stw r28, 0x58(r1)
    rlwinm r5, r3, 0, 16, 29
    lfs f1, 0x64(r23)
    stfd f0, 0x8(r1)
    lfd f2, 0x58(r1)
    lfsx f0, r6, r0
    lwz r3, 0xc(r1)
    fsubs f2, f2, f28
    fmuls f0, f1, f0
    lfs f3, 0x5c(r23)
    lfsx f1, r6, r4
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    fmadds f3, f3, f1, f26
    fmadds f0, f30, f2, f0
    lfs f5, 0x60(r23)
    lfsx f4, r6, r5
    lfs f2, 0x68(r23)
    lfsx f1, r6, r0
    fmadds f26, f5, f4, f3
    fmadds f25, f2, f1, f0
    lwz r0, 0x0(r23)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_80151414
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f3, lbl_8027B248(r2)
    stw r0, 0x68(r1)
    lfs f2, lbl_8027B240(r2)
    lfd f0, 0x68(r1)
    lfs f1, lbl_8027B244(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027B23C(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fadds f26, f26, f0
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x64(r1)
    lfd f3, lbl_8027B248(r2)
    stw r0, 0x60(r1)
    lfs f2, lbl_8027B240(r2)
    lfd f0, 0x60(r1)
    lfs f1, lbl_8027B244(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027B23C(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fadds f25, f25, f0
lbl_80151414:
    xoris r0, r26, 0x8000
    addi r25, r25, 0x1
    stw r0, 0x6c(r1)
    cmpwi r25, 0x15
    addi r26, r26, 0x20
    stw r28, 0x68(r1)
    lfd f0, 0x68(r1)
    stw r21, 0x64(r1)
    fsubs f1, f0, f28
    stw r28, 0x60(r1)
    lfd f0, 0x60(r1)
    stfs f1, -0x8000(r29)
    fsubs f0, f0, f28
    stw r28, 0x58(r1)
    stfs f0, -0x8000(r29)
    lbz r0, 0x7f(r23)
    lfs f0, 0x38(r23)
    stw r0, 0x5c(r1)
    lbz r4, 0x7e(r23)
    lfd f1, 0x58(r1)
    lbz r3, 0x7d(r23)
    fsubs f1, f1, f31
    lbz r0, 0x7c(r23)
    stb r0, -0x8000(r29)
    fmuls f0, f1, f0
    stb r3, -0x8000(r29)
    fctiwz f0, f0
    stb r4, -0x8000(r29)
    stfd f0, 0x50(r1)
    lwz r0, 0x54(r1)
    stb r0, -0x8000(r29)
    stfs f26, -0x8000(r29)
    stfs f25, -0x8000(r29)
    blt lbl_80151048
    addi r24, r24, 0x1
    addi r22, r22, 0x1e
    cmpwi r24, 0x10
    blt lbl_80151018
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    psq_l f30, 0x108(r1), 0, 0
    lfd f30, 0x100(r1)
    psq_l f29, 0xf8(r1), 0, 0
    lfd f29, 0xf0(r1)
    psq_l f28, 0xe8(r1), 0, 0
    lfd f28, 0xe0(r1)
    psq_l f27, 0xd8(r1), 0, 0
    lfd f27, 0xd0(r1)
    psq_l f26, 0xc8(r1), 0, 0
    lfd f26, 0xc0(r1)
    psq_l f25, 0xb8(r1), 0, 0
    lfd f25, 0xb0(r1)
    psq_l f24, 0xa8(r1), 0, 0
    lfd f24, 0xa0(r1)
    lmw r21, 0x74(r1)
    lwz r0, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_80151500() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    lwz r31, 0x2c(r3)
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_801515EC
    lwz r3, 0x0(r31)
    li r4, 0xb
    bl fn_80147F94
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
    li r5, 0x0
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
    bl fn_80150FA0
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_801515EC:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80151600() {
    nofralloc
    lfs f2, 0x3c(r3)
    lfs f1, 0x4c(r3)
    lfs f0, lbl_8027B258(r2)
    fadds f1, f2, f1
    stfs f1, 0x3c(r3)
    lfs f2, 0x40(r3)
    lfs f1, 0x50(r3)
    fadds f1, f2, f1
    stfs f1, 0x40(r3)
    lfs f2, 0x44(r3)
    lfs f1, 0x54(r3)
    fadds f1, f2, f1
    stfs f1, 0x44(r3)
    lfs f2, 0x48(r3)
    lfs f1, 0x58(r3)
    fadds f1, f2, f1
    stfs f1, 0x48(r3)
    lfs f1, 0x3c(r3)
    fcmpo cr0, f1, f0
    bge lbl_8015165C
    lfs f0, lbl_8027B25C(r2)
    fadds f0, f1, f0
    stfs f0, 0x3c(r3)
lbl_8015165C:
    lfs f1, 0x3c(r3)
    lfs f0, lbl_8027B25C(r2)
    fcmpo cr0, f1, f0
    ble lbl_80151674
    fsubs f0, f1, f0
    stfs f0, 0x3c(r3)
lbl_80151674:
    lfs f1, 0x40(r3)
    lfs f0, lbl_8027B258(r2)
    fcmpo cr0, f1, f0
    bge lbl_80151690
    lfs f0, lbl_8027B25C(r2)
    fadds f0, f1, f0
    stfs f0, 0x40(r3)
lbl_80151690:
    lfs f1, 0x40(r3)
    lfs f0, lbl_8027B25C(r2)
    fcmpo cr0, f1, f0
    ble lbl_801516A8
    fsubs f0, f1, f0
    stfs f0, 0x40(r3)
lbl_801516A8:
    lfs f1, 0x44(r3)
    lfs f0, lbl_8027B258(r2)
    fcmpo cr0, f1, f0
    bge lbl_801516C4
    lfs f0, lbl_8027B25C(r2)
    fadds f0, f1, f0
    stfs f0, 0x44(r3)
lbl_801516C4:
    lfs f1, 0x44(r3)
    lfs f0, lbl_8027B25C(r2)
    fcmpo cr0, f1, f0
    ble lbl_801516DC
    fsubs f0, f1, f0
    stfs f0, 0x44(r3)
lbl_801516DC:
    lfs f1, 0x48(r3)
    lfs f0, lbl_8027B258(r2)
    fcmpo cr0, f1, f0
    bge lbl_801516F8
    lfs f0, lbl_8027B25C(r2)
    fadds f0, f1, f0
    stfs f0, 0x48(r3)
lbl_801516F8:
    lfs f1, 0x48(r3)
    lfs f0, lbl_8027B25C(r2)
    fcmpo cr0, f1, f0
    blelr
    fsubs f0, f1, f0
    stfs f0, 0x48(r3)
    blr
}

asm void fn_80151714() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    beq lbl_80151810
    clrlwi. r0, r4, 31
    beq lbl_80151748
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80151A3C
lbl_80151748:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80151808
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    lwz r6, 0x58(r5)
    cmpwi r6, 0x3e9
    bne lbl_80151778
    li r0, 0xf1
    stw r0, 0x4(r31)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80151A3C
lbl_80151778:
    lwz r3, 0x18(r31)
    cmplwi r3, 0x0
    beq lbl_80151808
    lwz r3, 0x4(r3)
    lwz r4, 0x54(r5)
    addi r0, r3, 0x3e8
    cmpw r4, r0
    bne lbl_80151808
    lwz r0, 0x2c(r31)
    cmplw r6, r0
    bne lbl_80151808
    lwz r0, 0x60(r5)
    cmpwi r0, 0x0
    bne lbl_801517E4
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_801517D8
    bge lbl_801517FC
    cmpwi r0, 0x0
    bge lbl_801517CC
    b lbl_801517FC
lbl_801517CC:
    li r0, 0xf1
    stw r0, 0x4(r31)
    b lbl_801517FC
lbl_801517D8:
    li r0, 0xef
    stw r0, 0x4(r31)
    b lbl_801517FC
lbl_801517E4:
    sth r0, 0x28(r31)
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    bne lbl_801517FC
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_801517FC:
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80151A3C
lbl_80151808:
    li r3, 0x0
    b lbl_80151A3C
lbl_80151810:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf1
    beq lbl_80151848
    lwz r3, 0x18(r31)
    mr r4, r31
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_80151838
    li r0, 0xef
    stw r0, 0x4(r31)
lbl_80151838:
    cmpwi r3, 0x2
    bne lbl_80151848
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_80151848:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xef
    beq lbl_80151988
    bge lbl_80151870
    cmpwi r0, 0x1
    beq lbl_801518C0
    bge lbl_80151A38
    cmpwi r0, 0x0
    bge lbl_80151880
    b lbl_80151A38
lbl_80151870:
    cmpwi r0, 0xf1
    beq lbl_80151A28
    bge lbl_80151A38
    b lbl_801519A0
lbl_80151880:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80151898
    li r3, 0x0
    b lbl_80151A3C
lbl_80151898:
    lha r3, 0x20(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x20(r31)
    bgt lbl_801518B4
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_801518B4:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_80151A38
lbl_801518C0:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_801518D8
    li r3, 0x0
    b lbl_80151A3C
lbl_801518D8:
    mr r3, r31
    bl fn_80151600
    lwz r0, 0x30(r31)
    cmpwi r0, 0x0
    ble lbl_8015192C
    lwz r4, 0x24(r31)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x8(r1)
    lfd f2, lbl_8027B250(r2)
    stw r4, 0xc(r1)
    lfd f1, lbl_8027B248(r2)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x38(r31)
    b lbl_80151934
lbl_8015192C:
    lfs f0, lbl_8027B260(r2)
    stfs f0, 0x38(r31)
lbl_80151934:
    lfs f1, 0x38(r31)
    lfs f0, lbl_8027B260(r2)
    fcmpo cr0, f1, f0
    ble lbl_80151948
    stfs f0, 0x38(r31)
lbl_80151948:
    lha r3, 0x28(r31)
    cmpwi r3, -0x1
    ble lbl_8015195C
    subi r0, r3, 0x1
    sth r0, 0x28(r31)
lbl_8015195C:
    lha r0, 0x28(r31)
    cmpwi r0, 0x0
    bne lbl_80151970
    li r0, 0xef
    stw r0, 0x4(r31)
lbl_80151970:
    lwz r3, 0x24(r31)
    addi r0, r3, 0x1
    stw r0, 0x24(r31)
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_80151A38
lbl_80151988:
    li r3, 0xf0
    li r0, 0x0
    stw r3, 0x4(r31)
    lwz r3, 0x34(r31)
    sth r3, 0x28(r31)
    stw r0, 0x2c(r31)
lbl_801519A0:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_801519B8
    li r3, 0x0
    b lbl_80151A3C
lbl_801519B8:
    mr r3, r31
    bl fn_80151600
    lha r4, 0x28(r31)
    lis r3, 0x4330
    lwz r0, 0x34(r31)
    xoris r4, r4, 0x8000
    stw r3, 0x10(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027B248(r2)
    stw r4, 0x14(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x38(r31)
    lha r3, 0x28(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x28(r31)
    bge lbl_80151A1C
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_80151A1C:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    beq lbl_80151A38
lbl_80151A28:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    stw r0, 0x4(r31)
lbl_80151A38:
    li r3, 0x0
lbl_80151A3C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void call_zz_80014968_6() {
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

asm void fn_80151A70() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, fn_80151714@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r3, 0x4(r4)
    addi r4, r5, fn_80151714@l
    lwz r5, lbl_80277350(r13)
    bl fn_80014F24
    mr. r31, r3
    bne lbl_80151AB8
    li r3, 0x0
    b lbl_80151C30
lbl_80151AB8:
    li r3, 0x4000
    li r4, 0x0
    li r5, 0x0
    bl fn_801D7D88
    lwz r0, 0x0(r30)
    mr r29, r3
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_80151AF0
    lis r4, fn_80151500@ha
    li r5, 0xa
    addi r4, r4, fn_80151500@l
    li r6, 0xff
    bl fn_801D8520
    b lbl_80151B04
lbl_80151AF0:
    lis r4, fn_80151500@ha
    li r5, 0xa
    addi r4, r4, fn_80151500@l
    li r6, 0x0
    bl fn_801D8520
lbl_80151B04:
    lis r4, call_zz_80014968_6@ha
    mr r3, r29
    addi r5, r4, call_zz_80014968_6@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x80
    bl memset
    li r3, 0x1
    addi r0, r31, 0xc
    stw r3, 0xc(r31)
    cmplwi r28, 0x0
    stw r0, 0x10(r31)
    stw r0, 0x14(r31)
    stw r29, 0x8(r31)
    beq lbl_80151B50
    stw r28, 0x18(r31)
lbl_80151B50:
    lwz r0, 0x0(r30)
    lfs f0, lbl_8027B260(r2)
    ori r0, r0, 0x800
    stw r0, 0x0(r31)
    stfs f0, 0x38(r31)
    lwz r0, 0x8(r30)
    sth r0, 0x20(r31)
    lwz r3, 0x10(r30)
    cmpwi r3, 0x0
    blt lbl_80151B88
    lwz r0, 0xc(r30)
    add r0, r3, r0
    sth r0, 0x28(r31)
    b lbl_80151B90
lbl_80151B88:
    li r0, -0x1
    sth r0, 0x28(r31)
lbl_80151B90:
    lwz r4, 0xc(r30)
    li r0, 0x0
    lfs f0, lbl_8027B264(r2)
    mr r3, r31
    stw r4, 0x30(r31)
    lwz r4, 0x14(r30)
    stw r4, 0x34(r31)
    lwz r4, 0x4c(r30)
    stw r4, 0x2c(r31)
    stw r0, 0x1c(r31)
    stfs f0, 0x3c(r31)
    stfs f0, 0x40(r31)
    stfs f0, 0x44(r31)
    stfs f0, 0x48(r31)
    lfs f0, 0x18(r30)
    stfs f0, 0x4c(r31)
    lfs f0, 0x1c(r30)
    stfs f0, 0x50(r31)
    lfs f0, 0x20(r30)
    stfs f0, 0x54(r31)
    lfs f0, 0x24(r30)
    stfs f0, 0x58(r31)
    lfs f0, 0x28(r30)
    stfs f0, 0x5c(r31)
    lfs f0, 0x2c(r30)
    stfs f0, 0x60(r31)
    lfs f0, 0x30(r30)
    stfs f0, 0x64(r31)
    lfs f0, 0x34(r30)
    stfs f0, 0x68(r31)
    lfs f0, 0x38(r30)
    stfs f0, 0x6c(r31)
    lfs f0, 0x3c(r30)
    stfs f0, 0x70(r31)
    lfs f0, 0x40(r30)
    stfs f0, 0x74(r31)
    lfs f0, 0x44(r30)
    stfs f0, 0x78(r31)
    lwz r0, 0x48(r30)
    stw r0, 0x7c(r31)
lbl_80151C30:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80151C50() {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stw r31, 0xfc(r1)
    stw r30, 0xf8(r1)
    stw r29, 0xf4(r1)
    mr r29, r3
    bl fn_80152CE0
    mr. r30, r3
    ble lbl_80151F60
    mr r7, r29
    mr r8, r30
    addi r3, r1, 0xc
    addi r4, r1, 0x8
    addi r5, r1, 0x20
    addi r6, r1, 0x10
    bl fn_80152B20
    rlwinm r5, r30, 1, 16, 30
    li r3, 0x98
    li r4, 0x0
    bl GXBegin
    mr r31, r29
    li r30, 0x0
    b lbl_80151F54
lbl_80151CB0:
    cmpwi r30, 0x0
    ble lbl_80151CFC
    lfs f1, 0x48(r31)
    lfs f0, 0x3c(r31)
    fcmpu cr0, f1, f0
    bne lbl_80151CE8
    lfs f1, 0x4c(r31)
    lfs f0, 0x40(r31)
    fcmpu cr0, f1, f0
    bne lbl_80151CE8
    lfs f1, 0x50(r31)
    lfs f0, 0x44(r31)
    fcmpu cr0, f1, f0
    beq lbl_80151CF0
lbl_80151CE8:
    li r0, 0x0
    b lbl_80151CF4
lbl_80151CF0:
    li r0, 0x1
lbl_80151CF4:
    cmpwi r0, 0x0
    bne lbl_80151F4C
lbl_80151CFC:
    xoris r7, r30, 0x8000
    lis r0, 0x4330
    stw r7, 0x5c(r1)
    mr r5, r29
    lfd f4, lbl_8027B268(r2)
    mr r6, r30
    stw r0, 0x58(r1)
    addi r3, r1, 0x3c
    lfs f5, 0xc(r1)
    addi r4, r1, 0x30
    lfd f0, 0x58(r1)
    stw r7, 0x64(r1)
    fsubs f1, f0, f4
    lfs f0, 0x12a8(r29)
    stw r0, 0x60(r1)
    lfs f3, 0x8(r1)
    lfd f2, 0x60(r1)
    fnmsubs f1, f5, f1, f0
    lfs f0, 0x12b0(r29)
    fsubs f2, f2, f4
    fnmsubs f2, f3, f2, f0
    bl fn_801529D4
    lfs f1, 0x3c(r1)
    xoris r4, r30, 0x8000
    lfs f0, 0x30(r1)
    lis r3, 0x4330
    lfs f3, 0x40(r1)
    lis r5, 0xcc01
    fadds f10, f1, f0
    lfs f2, 0x34(r1)
    lfs f1, 0x44(r1)
    lfs f0, 0x38(r1)
    fadds f9, f3, f2
    stw r4, 0x7c(r1)
    fadds f8, f1, f0
    lfd f0, lbl_8027B268(r2)
    stfs f10, -0x8000(r5)
    stw r3, 0x78(r1)
    stfs f9, -0x8000(r5)
    lfd f1, 0x78(r1)
    stfs f8, -0x8000(r5)
    fsubs f2, f1, f0
    lfs f3, 0x10(r1)
    lfs f1, 0x20(r1)
    stw r4, 0x8c(r1)
    fnmsubs f1, f3, f2, f1
    lfs f7, 0x129c(r29)
    stw r3, 0x88(r1)
    lfs f6, 0x1c(r1)
    fctiwz f3, f1
    lfd f1, 0x88(r1)
    lfs f4, 0x2c(r1)
    stw r4, 0x6c(r1)
    fsubs f2, f1, f0
    stfd f3, 0x80(r1)
    lwz r0, 0x84(r1)
    stw r3, 0x68(r1)
    stb r0, -0x8000(r5)
    lfd f5, 0x68(r1)
    lfs f3, 0x14(r1)
    lfs f1, 0x24(r1)
    fsubs f5, f5, f0
    stw r4, 0x9c(r1)
    fnmsubs f1, f3, f2, f1
    fnmsubs f2, f6, f5, f4
    stw r3, 0x98(r1)
    fctiwz f3, f1
    lfd f1, 0x98(r1)
    fmuls f4, f7, f2
    stfs f10, 0x48(r1)
    fsubs f2, f1, f0
    stfd f3, 0x90(r1)
    fctiwz f1, f4
    lwz r0, 0x94(r1)
    stfs f9, 0x4c(r1)
    stb r0, -0x8000(r5)
    stfd f1, 0x70(r1)
    lfs f3, 0x18(r1)
    lfs f1, 0x28(r1)
    lwz r6, 0x74(r1)
    fnmsubs f1, f3, f2, f1
    stfs f8, 0x50(r1)
    fctiwz f1, f1
    stfd f1, 0xa0(r1)
    lwz r0, 0xa4(r1)
    stb r0, -0x8000(r5)
    stb r6, -0x8000(r5)
    lfs f2, 0x3c(r1)
    lfs f1, 0x30(r1)
    lfs f4, 0x40(r1)
    fsubs f5, f2, f1
    lfs f3, 0x34(r1)
    lfs f2, 0x44(r1)
    lfs f1, 0x38(r1)
    fsubs f3, f4, f3
    stfs f5, 0x48(r1)
    fsubs f2, f2, f1
    stfs f3, 0x4c(r1)
    stfs f2, 0x50(r1)
    stfs f5, -0x8000(r5)
    stw r4, 0xbc(r1)
    stw r3, 0xb8(r1)
    stfs f3, -0x8000(r5)
    lfd f1, 0xb8(r1)
    stfs f2, -0x8000(r5)
    fsubs f2, f1, f0
    lfs f3, 0x10(r1)
    lfs f1, 0x20(r1)
    stw r4, 0xcc(r1)
    fnmsubs f1, f3, f2, f1
    lfs f7, 0x129c(r29)
    stw r3, 0xc8(r1)
    lfs f6, 0x1c(r1)
    fctiwz f3, f1
    lfd f1, 0xc8(r1)
    lfs f4, 0x2c(r1)
    fsubs f2, f1, f0
    stw r4, 0xac(r1)
    stfd f3, 0xc0(r1)
    lwz r0, 0xc4(r1)
    stw r3, 0xa8(r1)
    stb r0, -0x8000(r5)
    lfd f5, 0xa8(r1)
    lfs f3, 0x14(r1)
    lfs f1, 0x24(r1)
    fsubs f5, f5, f0
    stw r4, 0xdc(r1)
    fnmsubs f1, f3, f2, f1
    stw r3, 0xd8(r1)
    fnmsubs f3, f6, f5, f4
    fctiwz f2, f1
    lfd f1, 0xd8(r1)
    fmuls f3, f7, f3
    fsubs f1, f1, f0
    stfd f2, 0xd0(r1)
    fctiwz f3, f3
    lwz r0, 0xd4(r1)
    stb r0, -0x8000(r5)
    lfs f2, 0x18(r1)
    lfs f0, 0x28(r1)
    stfd f3, 0xb0(r1)
    fnmsubs f0, f2, f1, f0
    lwz r3, 0xb4(r1)
    fctiwz f0, f0
    stfd f0, 0xe0(r1)
    lwz r0, 0xe4(r1)
    stb r0, -0x8000(r5)
    stb r3, -0x8000(r5)
lbl_80151F4C:
    addi r31, r31, 0xc
    addi r30, r30, 0x1
lbl_80151F54:
    lwz r0, 0x24(r29)
    cmpw r30, r0
    blt lbl_80151CB0
lbl_80151F60:
    lwz r0, 0x104(r1)
    lwz r31, 0xfc(r1)
    lwz r30, 0xf8(r1)
    lwz r29, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_80151F7C() {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stfd f31, 0x120(r1)
    psq_st f31, 0x128(r1), 0, 0
    stfd f30, 0x110(r1)
    psq_st f30, 0x118(r1), 0, 0
    stfd f29, 0x100(r1)
    psq_st f29, 0x108(r1), 0, 0
    stw r31, 0xfc(r1)
    stw r30, 0xf8(r1)
    stw r29, 0xf4(r1)
    mr r29, r3
    bl fn_80152CE0
    mr. r30, r3
    ble lbl_80152370
    mr r7, r29
    mr r8, r30
    addi r3, r1, 0xc
    addi r4, r1, 0x8
    addi r5, r1, 0x20
    addi r6, r1, 0x10
    bl fn_80152B20
    rlwinm r5, r30, 1, 16, 30
    li r3, 0x98
    li r4, 0x0
    bl GXBegin
    lfs f31, lbl_8027B270(r2)
    mr r31, r29
    li r30, 0x0
    b lbl_80152364
lbl_80151FF8:
    cmpwi r30, 0x0
    ble lbl_80152044
    lfs f1, 0x48(r31)
    lfs f0, 0x3c(r31)
    fcmpu cr0, f1, f0
    bne lbl_80152030
    lfs f1, 0x4c(r31)
    lfs f0, 0x40(r31)
    fcmpu cr0, f1, f0
    bne lbl_80152030
    lfs f1, 0x50(r31)
    lfs f0, 0x44(r31)
    fcmpu cr0, f1, f0
    beq lbl_80152038
lbl_80152030:
    li r0, 0x0
    b lbl_8015203C
lbl_80152038:
    li r0, 0x1
lbl_8015203C:
    cmpwi r0, 0x0
    bne lbl_8015235C
lbl_80152044:
    cmpwi r30, 0x0
    beq lbl_801520A0
    subi r0, r30, 0x1
    addi r3, r1, 0x54
    mulli r5, r0, 0xc
    addi r4, r1, 0x48
    addi r5, r5, 0x48
    add r5, r29, r5
    lfs f0, 0x0(r5)
    stfs f0, 0x54(r1)
    lfs f0, 0x4(r5)
    stfs f0, 0x58(r1)
    lfs f0, 0x8(r5)
    stfs f0, 0x5c(r1)
    lfs f0, 0x48(r31)
    stfs f0, 0x48(r1)
    lfs f0, 0x4c(r31)
    stfs f0, 0x4c(r1)
    lfs f0, 0x50(r31)
    stfs f0, 0x50(r1)
    bl PSVECDistance
    lfs f0, 0x12b8(r29)
    fmadds f31, f0, f1, f31
lbl_801520A0:
    lwz r0, 0x4(r29)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_801520E4
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x64(r1)
    lfd f2, lbl_8027B268(r2)
    stw r0, 0x60(r1)
    lfs f3, 0xc(r1)
    lfd f1, 0x60(r1)
    lfs f0, 0x12a8(r29)
    fsubs f1, f1, f2
    lfs f2, 0x12bc(r29)
    fnmsubs f0, f3, f1, f0
    fmuls f30, f2, f0
    fneg f29, f30
    b lbl_801520EC
lbl_801520E4:
    lfs f30, lbl_8027B270(r2)
    lfs f29, lbl_8027B274(r2)
lbl_801520EC:
    xoris r7, r30, 0x8000
    lis r0, 0x4330
    stw r7, 0x64(r1)
    mr r5, r29
    lfd f4, lbl_8027B268(r2)
    mr r6, r30
    stw r0, 0x60(r1)
    addi r3, r1, 0x3c
    lfs f5, 0xc(r1)
    addi r4, r1, 0x30
    lfd f0, 0x60(r1)
    stw r7, 0x6c(r1)
    fsubs f1, f0, f4
    lfs f0, 0x12a8(r29)
    stw r0, 0x68(r1)
    lfs f3, 0x8(r1)
    lfd f2, 0x68(r1)
    fnmsubs f1, f5, f1, f0
    lfs f0, 0x12b0(r29)
    fsubs f2, f2, f4
    fnmsubs f2, f3, f2, f0
    bl fn_801529D4
    lfs f1, 0x3c(r1)
    xoris r4, r30, 0x8000
    lfs f0, 0x30(r1)
    lis r3, 0x4330
    lfs f3, 0x40(r1)
    lis r5, 0xcc01
    fadds f4, f1, f0
    lfs f2, 0x34(r1)
    lfs f1, 0x44(r1)
    lfs f0, 0x38(r1)
    fadds f2, f3, f2
    stfs f4, 0x54(r1)
    fadds f1, f1, f0
    lfd f0, lbl_8027B268(r2)
    stfs f2, 0x58(r1)
    stfs f1, 0x5c(r1)
    stfs f4, -0x8000(r5)
    lfs f1, 0x58(r1)
    stw r4, 0x84(r1)
    stfs f1, -0x8000(r5)
    stw r3, 0x80(r1)
    lfs f2, 0x5c(r1)
    lfd f1, 0x80(r1)
    stfs f2, -0x8000(r5)
    fsubs f2, f1, f0
    lfs f3, 0x10(r1)
    lfs f1, 0x20(r1)
    stw r4, 0x94(r1)
    fnmsubs f1, f3, f2, f1
    lfs f7, 0x129c(r29)
    stw r3, 0x90(r1)
    lfs f6, 0x1c(r1)
    fctiwz f3, f1
    lfd f1, 0x90(r1)
    lfs f4, 0x2c(r1)
    stw r4, 0x74(r1)
    fsubs f2, f1, f0
    stfd f3, 0x88(r1)
    lwz r0, 0x8c(r1)
    stw r3, 0x70(r1)
    stb r0, -0x8000(r5)
    lfd f5, 0x70(r1)
    lfs f3, 0x14(r1)
    lfs f1, 0x24(r1)
    fsubs f5, f5, f0
    stw r4, 0xa4(r1)
    fnmsubs f1, f3, f2, f1
    fnmsubs f2, f6, f5, f4
    stw r3, 0xa0(r1)
    fctiwz f3, f1
    lfd f1, 0xa0(r1)
    fmuls f4, f7, f2
    fsubs f2, f1, f0
    stfd f3, 0x98(r1)
    fctiwz f1, f4
    lwz r0, 0x9c(r1)
    stb r0, -0x8000(r5)
    stfd f1, 0x78(r1)
    lfs f3, 0x18(r1)
    lfs f1, 0x28(r1)
    lwz r6, 0x7c(r1)
    fnmsubs f1, f3, f2, f1
    fctiwz f1, f1
    stfd f1, 0xa8(r1)
    lwz r0, 0xac(r1)
    stb r0, -0x8000(r5)
    stb r6, -0x8000(r5)
    stfs f31, -0x8000(r5)
    stfs f30, -0x8000(r5)
    lfs f2, 0x3c(r1)
    lfs f1, 0x30(r1)
    lfs f4, 0x40(r1)
    fsubs f5, f2, f1
    lfs f3, 0x34(r1)
    lfs f2, 0x44(r1)
    lfs f1, 0x38(r1)
    fsubs f3, f4, f3
    stfs f5, 0x54(r1)
    fsubs f1, f2, f1
    stfs f3, 0x58(r1)
    stfs f1, 0x5c(r1)
    stfs f5, -0x8000(r5)
    lfs f1, 0x58(r1)
    stw r4, 0xc4(r1)
    stfs f1, -0x8000(r5)
    stw r3, 0xc0(r1)
    lfs f2, 0x5c(r1)
    lfd f1, 0xc0(r1)
    stfs f2, -0x8000(r5)
    fsubs f2, f1, f0
    lfs f3, 0x10(r1)
    lfs f1, 0x20(r1)
    stw r4, 0xd4(r1)
    fnmsubs f1, f3, f2, f1
    lfs f7, 0x129c(r29)
    stw r3, 0xd0(r1)
    lfs f6, 0x1c(r1)
    fctiwz f3, f1
    lfd f1, 0xd0(r1)
    lfs f4, 0x2c(r1)
    fsubs f2, f1, f0
    stw r4, 0xb4(r1)
    stfd f3, 0xc8(r1)
    lwz r0, 0xcc(r1)
    stw r3, 0xb0(r1)
    stb r0, -0x8000(r5)
    lfd f5, 0xb0(r1)
    lfs f3, 0x14(r1)
    lfs f1, 0x24(r1)
    fsubs f5, f5, f0
    stw r4, 0xe4(r1)
    fnmsubs f1, f3, f2, f1
    stw r3, 0xe0(r1)
    fnmsubs f3, f6, f5, f4
    fctiwz f2, f1
    lfd f1, 0xe0(r1)
    fmuls f3, f7, f3
    fsubs f1, f1, f0
    stfd f2, 0xd8(r1)
    fctiwz f3, f3
    lwz r0, 0xdc(r1)
    stb r0, -0x8000(r5)
    lfs f2, 0x18(r1)
    lfs f0, 0x28(r1)
    stfd f3, 0xb8(r1)
    fnmsubs f0, f2, f1, f0
    lwz r3, 0xbc(r1)
    fctiwz f0, f0
    stfd f0, 0xe8(r1)
    lwz r0, 0xec(r1)
    stb r0, -0x8000(r5)
    stb r3, -0x8000(r5)
    stfs f31, -0x8000(r5)
    stfs f29, -0x8000(r5)
lbl_8015235C:
    addi r31, r31, 0xc
    addi r30, r30, 0x1
lbl_80152364:
    lwz r0, 0x24(r29)
    cmpw r30, r0
    blt lbl_80151FF8
lbl_80152370:
    psq_l f31, 0x128(r1), 0, 0
    lfd f31, 0x120(r1)
    psq_l f30, 0x118(r1), 0, 0
    lfd f30, 0x110(r1)
    psq_l f29, 0x108(r1), 0, 0
    lfd f29, 0x100(r1)
    lwz r31, 0xfc(r1)
    lwz r30, 0xf8(r1)
    lwz r0, 0x134(r1)
    lwz r29, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void fn_801523A4() {
    nofralloc
    stwu r1, -0x1c0(r1)
    mflr r0
    stw r0, 0x1c4(r1)
    stfd f31, 0x1b0(r1)
    psq_st f31, 0x1b8(r1), 0, 0
    stw r31, 0x1ac(r1)
    stw r30, 0x1a8(r1)
    stw r29, 0x1a4(r1)
    mr r29, r3
    bl HSD_CObjGetCurrent
    addi r4, r1, 0xe0
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0xa0
    bl GXGetProjectionv
    addi r3, r1, 0x60
    bl GXGetViewportv
    lwz r0, 0x4(r29)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_801523F8
    lfs f31, lbl_8027B278(r2)
    b lbl_801523FC
lbl_801523F8:
    lfs f31, lbl_8027B270(r2)
lbl_801523FC:
    mr r3, r29
    bl fn_80152CE0
    mr. r30, r3
    ble lbl_801527A0
    mr r7, r29
    mr r8, r30
    addi r3, r1, 0x18
    addi r4, r1, 0x14
    addi r5, r1, 0x2c
    addi r6, r1, 0x1c
    bl fn_80152B20
    rlwinm r5, r30, 1, 16, 30
    li r3, 0x98
    li r4, 0x0
    bl GXBegin
    mr r31, r29
    li r30, 0x0
    b lbl_80152794
lbl_80152444:
    cmpwi r30, 0x0
    ble lbl_80152490
    lfs f1, 0x48(r31)
    lfs f0, 0x3c(r31)
    fcmpu cr0, f1, f0
    bne lbl_8015247C
    lfs f1, 0x4c(r31)
    lfs f0, 0x40(r31)
    fcmpu cr0, f1, f0
    bne lbl_8015247C
    lfs f1, 0x50(r31)
    lfs f0, 0x44(r31)
    fcmpu cr0, f1, f0
    beq lbl_80152484
lbl_8015247C:
    li r0, 0x0
    b lbl_80152488
lbl_80152484:
    li r0, 0x1
lbl_80152488:
    cmpwi r0, 0x0
    bne lbl_8015278C
lbl_80152490:
    xoris r7, r30, 0x8000
    lis r0, 0x4330
    stw r7, 0x114(r1)
    mr r5, r29
    lfd f4, lbl_8027B268(r2)
    mr r6, r30
    stw r0, 0x110(r1)
    addi r3, r1, 0x48
    lfs f5, 0x18(r1)
    addi r4, r1, 0x3c
    lfd f0, 0x110(r1)
    stw r7, 0x11c(r1)
    fsubs f1, f0, f4
    lfs f0, 0x12a8(r29)
    stw r0, 0x118(r1)
    lfs f3, 0x14(r1)
    lfd f2, 0x118(r1)
    fnmsubs f1, f5, f1, f0
    lfs f0, 0x12b0(r29)
    fsubs f2, f2, f4
    fnmsubs f2, f3, f2, f0
    bl fn_801529D4
    lfs f1, 0x48(r1)
    xoris r10, r30, 0x8000
    lfs f0, 0x3c(r1)
    lis r9, 0x4330
    lfs f4, 0x4c(r1)
    lis r11, 0xcc01
    fadds f1, f1, f0
    lfs f2, 0x40(r1)
    lfs f3, 0x50(r1)
    addi r3, r1, 0xe0
    lfs f0, 0x44(r1)
    fadds f2, f4, f2
    stfs f1, -0x8000(r11)
    fadds f3, f3, f0
    lfd f8, lbl_8027B268(r2)
    addi r4, r1, 0xa0
    stfs f2, -0x8000(r11)
    addi r5, r1, 0x60
    addi r6, r1, 0x10
    stfs f3, -0x8000(r11)
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stw r10, 0x134(r1)
    lfs f5, 0x1c(r1)
    stw r9, 0x130(r1)
    lfs f0, 0x2c(r1)
    lfd f4, 0x130(r1)
    stw r10, 0x144(r1)
    fsubs f4, f4, f8
    lfs f9, 0x129c(r29)
    stw r9, 0x140(r1)
    lfs f7, 0x28(r1)
    fnmsubs f4, f5, f4, f0
    lfd f0, 0x140(r1)
    stw r10, 0x124(r1)
    fsubs f5, f0, f8
    lfs f6, 0x38(r1)
    fctiwz f0, f4
    stw r9, 0x120(r1)
    stfd f0, 0x138(r1)
    lfd f0, 0x120(r1)
    lwz r0, 0x13c(r1)
    fsubs f0, f0, f8
    stw r10, 0x154(r1)
    stb r0, -0x8000(r11)
    fnmsubs f0, f7, f0, f6
    lfs f6, 0x20(r1)
    lfs f4, 0x30(r1)
    stw r9, 0x150(r1)
    fmuls f7, f9, f0
    fnmsubs f5, f6, f5, f4
    lfd f0, 0x150(r1)
    fctiwz f6, f7
    stfs f1, 0x54(r1)
    fsubs f4, f0, f8
    fctiwz f0, f5
    stfs f2, 0x58(r1)
    stfd f6, 0x128(r1)
    stfd f0, 0x148(r1)
    lwz r9, 0x12c(r1)
    lwz r0, 0x14c(r1)
    stfs f3, 0x5c(r1)
    stb r0, -0x8000(r11)
    lfs f5, 0x24(r1)
    lfs f0, 0x34(r1)
    fnmsubs f0, f5, f4, f0
    fctiwz f0, f0
    stfd f0, 0x158(r1)
    lwz r0, 0x15c(r1)
    stb r0, -0x8000(r11)
    stb r9, -0x8000(r11)
    bl GXProject
    lfs f2, 0x10(r1)
    xoris r10, r30, 0x8000
    lfs f0, lbl_8027B27C(r2)
    lis r9, 0x4330
    lfs f1, 0xc(r1)
    lis r11, 0xcc01
    fdivs f8, f2, f0
    lfs f0, lbl_8027B280(r2)
    stw r10, 0x174(r1)
    addi r3, r1, 0xe0
    lfd f9, lbl_8027B268(r2)
    addi r4, r1, 0xa0
    fdivs f0, f1, f0
    stw r9, 0x170(r1)
    addi r5, r1, 0x60
    addi r6, r1, 0x10
    lfd f1, 0x170(r1)
    addi r7, r1, 0xc
    fadds f3, f8, f31
    stw r10, 0x184(r1)
    fadds f2, f0, f31
    addi r8, r1, 0x8
    stw r9, 0x180(r1)
    fsubs f5, f1, f9
    stfs f3, -0x8000(r11)
    lfd f1, 0x180(r1)
    stfs f2, -0x8000(r11)
    fsubs f6, f1, f9
    lfs f2, 0x48(r1)
    lfs f1, 0x3c(r1)
    lfs f7, 0x4c(r1)
    fsubs f1, f2, f1
    lfs f2, 0x40(r1)
    stfs f8, 0x54(r1)
    lfs f4, 0x50(r1)
    fsubs f2, f7, f2
    lfs f3, 0x44(r1)
    stw r10, 0x164(r1)
    fsubs f3, f4, f3
    stfs f1, -0x8000(r11)
    stfs f2, -0x8000(r11)
    stfs f3, -0x8000(r11)
    stfs f0, 0x58(r1)
    lfs f7, 0x1c(r1)
    lfs f4, 0x2c(r1)
    stw r9, 0x160(r1)
    fnmsubs f4, f7, f5, f4
    lfs f8, 0x129c(r29)
    lfs f7, 0x28(r1)
    lfs f5, 0x38(r1)
    fctiwz f4, f4
    stw r10, 0x194(r1)
    stw r9, 0x190(r1)
    stfd f4, 0x178(r1)
    lfd f4, 0x160(r1)
    lwz r0, 0x17c(r1)
    fsubs f4, f4, f9
    stfs f1, 0x54(r1)
    stb r0, -0x8000(r11)
    fnmsubs f4, f7, f4, f5
    lfs f7, 0x20(r1)
    lfs f5, 0x30(r1)
    fmuls f8, f8, f4
    lfd f4, 0x190(r1)
    fnmsubs f5, f7, f6, f5
    stfs f2, 0x58(r1)
    fsubs f4, f4, f9
    fctiwz f6, f8
    fctiwz f0, f5
    stfs f3, 0x5c(r1)
    stfd f6, 0x168(r1)
    stfd f0, 0x188(r1)
    lwz r9, 0x16c(r1)
    lwz r0, 0x18c(r1)
    stb r0, -0x8000(r11)
    lfs f5, 0x24(r1)
    lfs f0, 0x34(r1)
    fnmsubs f0, f5, f4, f0
    fctiwz f0, f0
    stfd f0, 0x198(r1)
    lwz r0, 0x19c(r1)
    stb r0, -0x8000(r11)
    stb r9, -0x8000(r11)
    bl GXProject
    lfs f2, 0x10(r1)
    lis r3, 0xcc01
    lfs f0, lbl_8027B27C(r2)
    lfs f1, 0xc(r1)
    fdivs f2, f2, f0
    lfs f0, lbl_8027B280(r2)
    fdivs f0, f1, f0
    stfs f2, 0x54(r1)
    fadds f1, f2, f31
    stfs f0, 0x58(r1)
    fadds f0, f0, f31
    stfs f1, -0x8000(r3)
    stfs f0, -0x8000(r3)
lbl_8015278C:
    addi r31, r31, 0xc
    addi r30, r30, 0x1
lbl_80152794:
    lwz r0, 0x24(r29)
    cmpw r30, r0
    blt lbl_80152444
lbl_801527A0:
    psq_l f31, 0x1b8(r1), 0, 0
    lwz r0, 0x1c4(r1)
    lfd f31, 0x1b0(r1)
    lwz r31, 0x1ac(r1)
    lwz r30, 0x1a8(r1)
    lwz r29, 0x1a4(r1)
    mtlr r0
    addi r1, r1, 0x1c0
    blr
}

asm void fn_801527C4() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    lwz r31, 0x2c(r3)
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    beq lbl_801529C0
    lwz r3, 0x4(r31)
    li r4, 0x8
    bl fn_80147F94
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_801528B0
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
    bl fn_801523A4
    b lbl_801529B0
lbl_801528B0:
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_8015295C
    lwz r0, 0x1c(r31)
    li r6, 0x0
    lwz r3, 0x18(r31)
    li r7, 0x1
    slwi r0, r0, 2
    lwz r4, 0x20(r31)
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
    bl fn_80151F7C
    b lbl_801529B0
lbl_8015295C:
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
    bl fn_80151C50
lbl_801529B0:
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_801529C0:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_801529D4() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stmw r27, 0x1c(r1)
    mulli r0, r6, 0xc
    mr r27, r3
    fmr f30, f1
    mr r28, r4
    fmr f31, f2
    addi r3, r1, 0x8
    add r31, r5, r0
    lfs f1, 0xc48(r31)
    addi r30, r31, 0xc4c
    lfs f0, 0x48(r31)
    addi r29, r31, 0xc50
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0xc4c(r31)
    lfs f0, 0x4c(r31)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0xc50(r31)
    lfs f0, 0x50(r31)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_8027B270(r2)
    fcmpu cr0, f0, f1
    beq lbl_80152A84
    lfs f0, lbl_8027B274(r2)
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
lbl_80152A84:
    lfs f0, 0x648(r31)
    fmuls f0, f0, f31
    stfs f0, 0x0(r27)
    lfs f0, 0x64c(r31)
    fmuls f0, f0, f31
    stfs f0, 0x4(r27)
    lfs f0, 0x650(r31)
    fmuls f0, f0, f31
    stfs f0, 0x8(r27)
    lfs f1, 0xc48(r31)
    lfs f0, 0x0(r27)
    fadds f0, f1, f0
    stfs f0, 0x0(r27)
    lfs f1, 0x0(r30)
    lfs f0, 0x4(r27)
    fadds f0, f1, f0
    stfs f0, 0x4(r27)
    lfs f1, 0x0(r29)
    lfs f0, 0x8(r27)
    fadds f0, f1, f0
    stfs f0, 0x8(r27)
    lfs f0, 0x8(r1)
    fmuls f0, f0, f30
    stfs f0, 0x0(r28)
    lfs f0, 0xc(r1)
    fmuls f0, f0, f30
    stfs f0, 0x4(r28)
    lfs f0, 0x10(r1)
    fmuls f0, f0, f30
    stfs f0, 0x8(r28)
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lmw r27, 0x1c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80152B20() {
    nofralloc
    stwu r1, -0x80(r1)
    lis r0, 0x4330
    lfd f7, lbl_8027B268(r2)
    subi r8, r8, 0x1
    lwz r9, 0x24(r7)
    stw r0, 0x8(r1)
    subi r9, r9, 0x1
    lfs f2, 0x12a8(r7)
    xoris r10, r9, 0x8000
    lfs f1, 0x12ac(r7)
    stw r10, 0xc(r1)
    xoris r9, r8, 0x8000
    fsubs f1, f2, f1
    lfd f6, lbl_8027B288(r2)
    lfd f0, 0x8(r1)
    stw r0, 0x10(r1)
    fsubs f0, f0, f7
    stw r9, 0x44(r1)
    fdivs f0, f1, f0
    stw r0, 0x40(r1)
    stw r0, 0x30(r1)
    stw r0, 0x28(r1)
    stw r0, 0x20(r1)
    stw r0, 0x18(r1)
    stfs f0, 0x0(r3)
    lfd f0, 0x40(r1)
    lwz r3, 0x24(r7)
    lfs f2, 0x12b0(r7)
    fsubs f4, f0, f7
    subi r3, r3, 0x1
    lfs f1, 0x12b4(r7)
    xoris r3, r3, 0x8000
    stw r0, 0x38(r1)
    fsubs f2, f2, f1
    stw r3, 0x14(r1)
    lfd f1, 0x10(r1)
    stw r9, 0x54(r1)
    fsubs f0, f1, f7
    stw r0, 0x50(r1)
    fdivs f1, f2, f0
    lfd f0, 0x50(r1)
    stw r0, 0x48(r1)
    stw r0, 0x58(r1)
    stw r9, 0x64(r1)
    stw r0, 0x60(r1)
    stfs f1, 0x0(r4)
    fsubs f2, f0, f7
    lfd f0, 0x60(r1)
    lbz r3, 0x1278(r7)
    lbz r4, 0x1279(r7)
    fsubs f0, f0, f7
    stw r3, 0x34(r1)
    lbz r3, 0x127a(r7)
    stw r4, 0x2c(r1)
    lfd f1, 0x30(r1)
    stw r3, 0x24(r1)
    lbz r3, 0x127b(r7)
    fsubs f1, f1, f6
    lfd f3, 0x28(r1)
    lfd f5, 0x20(r1)
    stw r3, 0x1c(r1)
    fsubs f3, f3, f6
    fsubs f5, f5, f6
    stfs f1, 0x0(r5)
    lfd f1, 0x18(r1)
    stfs f3, 0x4(r5)
    fsubs f1, f1, f6
    stfs f5, 0x8(r5)
    stfs f1, 0xc(r5)
    lbz r4, 0x127f(r7)
    lbz r3, 0x127b(r7)
    lbz r8, 0x127e(r7)
    subf r3, r4, r3
    lbz r5, 0x127a(r7)
    xoris r10, r3, 0x8000
    lbz r4, 0x127d(r7)
    lbz r3, 0x1279(r7)
    subf r5, r8, r5
    stw r10, 0x3c(r1)
    xoris r5, r5, 0x8000
    subf r3, r4, r3
    xoris r3, r3, 0x8000
    stw r5, 0x4c(r1)
    lfd f1, 0x38(r1)
    lfd f3, 0x48(r1)
    fsubs f5, f1, f7
    stw r3, 0x5c(r1)
    fsubs f3, f3, f7
    lfd f1, 0x58(r1)
    fdivs f4, f5, f4
    fsubs f1, f1, f7
    fdivs f3, f3, f2
    fdivs f2, f1, f0
    lbz r4, 0x127c(r7)
    lbz r3, 0x1278(r7)
    stw r0, 0x68(r1)
    subf r3, r4, r3
    xoris r3, r3, 0x8000
    stw r9, 0x74(r1)
    stw r3, 0x6c(r1)
    stw r0, 0x70(r1)
    lfd f1, 0x68(r1)
    lfd f0, 0x70(r1)
    fsubs f1, f1, f7
    fsubs f0, f0, f7
    fdivs f0, f1, f0
    stfs f0, 0x0(r6)
    stfs f2, 0x4(r6)
    stfs f3, 0x8(r6)
    stfs f4, 0xc(r6)
    addi r1, r1, 0x80
    blr
}

asm void fn_80152CE0() {
    nofralloc
    lwz r5, 0x24(r3)
    addi r4, r3, 0xc
    li r3, 0x1
    subi r0, r5, 0x1
    mtctr r0
    cmpwi r5, 0x1
    blelr
lbl_80152CFC:
    lfs f1, 0x48(r4)
    lfs f0, 0x3c(r4)
    fcmpu cr0, f1, f0
    bne lbl_80152D2C
    lfs f1, 0x4c(r4)
    lfs f0, 0x40(r4)
    fcmpu cr0, f1, f0
    bne lbl_80152D2C
    lfs f1, 0x50(r4)
    lfs f0, 0x44(r4)
    fcmpu cr0, f1, f0
    beq lbl_80152D34
lbl_80152D2C:
    li r0, 0x0
    b lbl_80152D38
lbl_80152D34:
    li r0, 0x1
lbl_80152D38:
    cmpwi r0, 0x0
    bne lbl_80152D44
    addi r3, r3, 0x1
lbl_80152D44:
    addi r4, r4, 0xc
    bdnz lbl_80152CFC
    blr
}

asm void fn_80152D50() {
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
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    stw r29, 0x84(r1)
    lfs f27, lbl_8027B274(r2)
    mr r30, r3
    lfd f28, lbl_8027B268(r2)
    li r31, 0x0
    lfs f29, lbl_8027B270(r2)
    lis r29, 0x4330
    lfs f30, lbl_8027B290(r2)
    lfs f31, lbl_8027B298(r2)
    lfs f26, lbl_8027B29C(r2)
    b lbl_8015339C
lbl_80152DC0:
    lwz r3, 0x24(r30)
    subic. r7, r3, 0x1
    mulli r0, r7, 0xc
    mr r3, r7
    add r5, r30, r0
    ble lbl_80152F04
    srwi. r0, r7, 1
    mtctr r0
    beq lbl_80152EA0
lbl_80152DE4:
    subi r4, r7, 0x1
    mulli r0, r4, 0xc
    subi r4, r7, 0x2
    subi r7, r7, 0x2
    add r6, r30, r0
    lfs f0, 0x48(r6)
    mulli r0, r4, 0xc
    stfs f0, 0x48(r5)
    lfs f0, 0x4c(r6)
    stfs f0, 0x4c(r5)
    lfs f0, 0x50(r6)
    stfs f0, 0x50(r5)
    lfs f0, 0x648(r6)
    stfs f0, 0x648(r5)
    lfs f0, 0x64c(r6)
    stfs f0, 0x64c(r5)
    lfs f0, 0x650(r6)
    stfs f0, 0x650(r5)
    lfs f0, 0xc48(r6)
    stfs f0, 0xc48(r5)
    lfs f0, 0xc4c(r6)
    stfs f0, 0xc4c(r5)
    lfs f0, 0xc50(r6)
    add r6, r30, r0
    stfs f0, 0xc50(r5)
    lfs f0, 0x48(r6)
    stfs f0, 0x3c(r5)
    lfs f0, 0x4c(r6)
    stfs f0, 0x40(r5)
    lfs f0, 0x50(r6)
    stfs f0, 0x44(r5)
    lfs f0, 0x648(r6)
    stfs f0, 0x63c(r5)
    lfs f0, 0x64c(r6)
    stfs f0, 0x640(r5)
    lfs f0, 0x650(r6)
    stfs f0, 0x644(r5)
    lfs f0, 0xc48(r6)
    stfs f0, 0xc3c(r5)
    lfs f0, 0xc4c(r6)
    stfs f0, 0xc40(r5)
    lfs f0, 0xc50(r6)
    stfs f0, 0xc44(r5)
    subi r5, r5, 0x18
    bdnz lbl_80152DE4
    andi. r3, r3, 0x1
    beq lbl_80152F04
lbl_80152EA0:
    mtctr r3
lbl_80152EA4:
    subi r4, r7, 0x1
    subi r7, r7, 0x1
    mulli r0, r4, 0xc
    add r6, r30, r0
    lfs f0, 0x48(r6)
    stfs f0, 0x48(r5)
    lfs f0, 0x4c(r6)
    stfs f0, 0x4c(r5)
    lfs f0, 0x50(r6)
    stfs f0, 0x50(r5)
    lfs f0, 0x648(r6)
    stfs f0, 0x648(r5)
    lfs f0, 0x64c(r6)
    stfs f0, 0x64c(r5)
    lfs f0, 0x650(r6)
    stfs f0, 0x650(r5)
    lfs f0, 0xc48(r6)
    stfs f0, 0xc48(r5)
    lfs f0, 0xc4c(r6)
    stfs f0, 0xc4c(r5)
    lfs f0, 0xc50(r6)
    stfs f0, 0xc50(r5)
    subi r5, r5, 0xc
    bdnz lbl_80152EA4
lbl_80152F04:
    lfs f0, 0x1248(r30)
    cmpwi r31, 0x0
    stfs f0, 0x1254(r30)
    lfs f0, 0x124c(r30)
    stfs f0, 0x1258(r30)
    lfs f0, 0x1250(r30)
    stfs f0, 0x125c(r30)
    bne lbl_8015302C
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_80152F98
    lwz r0, 0x8(r30)
    cmpwi r0, 0x1
    ble lbl_80152F98
    lfs f1, 0x12a4(r30)
    lfs f0, 0x126c(r30)
    fmuls f0, f0, f1
    stfs f0, 0x126c(r30)
    lfs f0, 0x1270(r30)
    fmuls f0, f0, f1
    stfs f0, 0x1270(r30)
    lfs f0, 0x1274(r30)
    fmuls f0, f0, f1
    stfs f0, 0x1274(r30)
    lfs f1, 0xc48(r30)
    lfs f0, 0x126c(r30)
    fadds f0, f1, f0
    stfs f0, 0xc48(r30)
    lfs f1, 0xc4c(r30)
    lfs f0, 0x1270(r30)
    fadds f0, f1, f0
    stfs f0, 0xc4c(r30)
    lfs f1, 0xc50(r30)
    lfs f0, 0x1274(r30)
    fadds f0, f1, f0
    stfs f0, 0xc50(r30)
    b lbl_80152FFC
lbl_80152F98:
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_80152FBC
    lfs f0, 0x30(r30)
    stfs f0, 0xc48(r30)
    lfs f0, 0x34(r30)
    stfs f0, 0xc4c(r30)
    lfs f0, 0x38(r30)
    stfs f0, 0xc50(r30)
    b lbl_80152FCC
lbl_80152FBC:
    lwz r3, 0x2c(r30)
    addi r4, r30, 0x1260
    addi r5, r30, 0xc48
    bl PSMTXMultVec
lbl_80152FCC:
    lfs f1, 0xc48(r30)
    lfs f0, 0xc54(r30)
    fsubs f0, f1, f0
    stfs f0, 0x126c(r30)
    lfs f1, 0xc4c(r30)
    lfs f0, 0xc58(r30)
    fsubs f0, f1, f0
    stfs f0, 0x1270(r30)
    lfs f1, 0xc50(r30)
    lfs f0, 0xc5c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x1274(r30)
lbl_80152FFC:
    lfs f5, 0xc48(r30)
    lfs f4, 0xc4c(r30)
    lfs f3, 0xc50(r30)
    lfs f2, 0xc54(r30)
    lfs f1, 0xc58(r30)
    lfs f0, 0xc5c(r30)
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_8015302C:
    lwz r3, 0x28(r30)
    addi r0, r31, 0x1
    xoris r0, r0, 0x8000
    stw r29, 0x60(r1)
    xoris r3, r3, 0x8000
    lfs f5, 0x8(r1)
    stw r3, 0x64(r1)
    lfs f0, 0x14(r1)
    lfd f1, 0x60(r1)
    stw r0, 0x6c(r1)
    fsubs f2, f0, f5
    fsubs f0, f1, f28
    lfs f6, 0xc(r1)
    stw r29, 0x68(r1)
    lfs f1, 0x18(r1)
    fdivs f4, f27, f0
    lfd f3, 0x68(r1)
    lfs f7, 0x10(r1)
    lfs f0, 0x1c(r1)
    fsubs f3, f3, f28
    fsubs f1, f1, f6
    fsubs f0, f0, f7
    fmuls f3, f4, f3
    fmadds f2, f3, f2, f5
    fmadds f1, f3, f1, f6
    fmadds f0, f3, f0, f7
    stfs f2, 0xc48(r30)
    stfs f1, 0xc4c(r30)
    stfs f0, 0xc50(r30)
    lfs f1, 0xc48(r30)
    lfs f0, 0xc54(r30)
    fcmpu cr0, f1, f0
    bne lbl_801530D0
    lfs f1, 0xc4c(r30)
    lfs f0, 0xc58(r30)
    fcmpu cr0, f1, f0
    bne lbl_801530D0
    lfs f1, 0xc50(r30)
    lfs f0, 0xc5c(r30)
    fcmpu cr0, f1, f0
    beq lbl_801530D8
lbl_801530D0:
    li r0, 0x0
    b lbl_801530DC
lbl_801530D8:
    li r0, 0x1
lbl_801530DC:
    cmpwi r0, 0x0
    bne lbl_80153158
    lfs f1, 0xc48(r30)
    addi r3, r30, 0x1248
    lfs f0, 0xc54(r30)
    fsubs f0, f1, f0
    stfs f0, 0x1248(r30)
    lfs f1, 0xc4c(r30)
    lfs f0, 0xc58(r30)
    fsubs f0, f1, f0
    stfs f0, 0x124c(r30)
    lfs f1, 0xc50(r30)
    lfs f0, 0xc5c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x1250(r30)
    bl PSVECMag
    lfs f0, lbl_8027B270(r2)
    fcmpu cr0, f0, f1
    beq lbl_80153170
    lfs f2, lbl_8027B274(r2)
    lfs f0, 0x1248(r30)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x1248(r30)
    lfs f0, 0x124c(r30)
    fmuls f0, f0, f1
    stfs f0, 0x124c(r30)
    lfs f0, 0x1250(r30)
    fmuls f0, f0, f1
    stfs f0, 0x1250(r30)
    b lbl_80153170
lbl_80153158:
    lfs f0, 0x1254(r30)
    stfs f0, 0x1248(r30)
    lfs f0, 0x1258(r30)
    stfs f0, 0x124c(r30)
    lfs f0, 0x125c(r30)
    stfs f0, 0x1250(r30)
lbl_80153170:
    addi r3, r1, 0x2c
    bl PSMTXIdentity
    addi r3, r1, 0x2c
    addi r5, r30, 0x1248
    li r4, 0x2
    bl fn_8010FB5C
    lfs f0, 0x1280(r30)
    addi r3, r1, 0x2c
    li r4, 0x2
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r5, 0x6c(r1)
    bl fn_801100B8
    addi r4, r1, 0x20
    stfs f29, 0x20(r1)
    mr r5, r4
    addi r3, r1, 0x2c
    stfs f27, 0x24(r1)
    stfs f29, 0x28(r1)
    bl PSMTXMultVecSR
    lfs f1, 0xc48(r30)
    lfs f0, 0x20(r1)
    fadds f0, f1, f0
    stfs f0, 0x48(r30)
    lfs f1, 0xc4c(r30)
    lfs f0, 0x24(r1)
    fadds f0, f1, f0
    stfs f0, 0x4c(r30)
    lfs f1, 0xc50(r30)
    lfs f0, 0x28(r1)
    fadds f0, f1, f0
    stfs f0, 0x50(r30)
    lfs f0, 0x30(r1)
    stfs f0, 0x648(r30)
    lfs f0, 0x40(r1)
    stfs f0, 0x64c(r30)
    lfs f0, 0x50(r1)
    stfs f0, 0x650(r30)
    lfs f1, 0x48(r30)
    lfs f0, 0x54(r30)
    fsubs f0, f1, f0
    fnmsubs f0, f30, f0, f1
    stfs f0, 0x48(r30)
    lfs f1, 0x4c(r30)
    lfs f0, 0x58(r30)
    fsubs f0, f1, f0
    fnmsubs f0, f30, f0, f1
    stfs f0, 0x4c(r30)
    lfs f1, 0x50(r30)
    lfs f0, 0x5c(r30)
    fsubs f0, f1, f0
    fnmsubs f0, f30, f0, f1
    stfs f0, 0x50(r30)
    lwz r0, 0x1288(r30)
    cmplwi r0, 0x0
    bne lbl_801532D8
    cmpwi r31, 0x0
    bne lbl_801532D8
    addi r3, r30, 0xc
    li r4, 0x1
    b lbl_801532B4
lbl_80153264:
    lfs f0, 0x48(r30)
    addi r4, r4, 0x1
    stfs f0, 0x48(r3)
    lfs f0, 0x4c(r30)
    stfs f0, 0x4c(r3)
    lfs f0, 0x50(r30)
    stfs f0, 0x50(r3)
    lfs f0, 0x648(r30)
    stfs f0, 0x648(r3)
    lfs f0, 0x64c(r30)
    stfs f0, 0x64c(r3)
    lfs f0, 0x650(r30)
    stfs f0, 0x650(r3)
    lfs f0, 0xc48(r30)
    stfs f0, 0xc48(r3)
    lfs f0, 0xc4c(r30)
    stfs f0, 0xc4c(r3)
    lfs f0, 0xc50(r30)
    stfs f0, 0xc50(r3)
    addi r3, r3, 0xc
lbl_801532B4:
    lwz r0, 0x24(r30)
    cmpw r4, r0
    blt lbl_80153264
    lfs f0, 0x1248(r30)
    stfs f0, 0x1254(r30)
    lfs f0, 0x124c(r30)
    stfs f0, 0x1258(r30)
    lfs f0, 0x1250(r30)
    stfs f0, 0x125c(r30)
lbl_801532D8:
    lfs f4, 0x12a0(r30)
    fcmpu cr0, f29, f4
    beq lbl_8015333C
    lwz r3, 0x28(r30)
    lis r0, 0x4330
    stw r0, 0x68(r1)
    xoris r3, r3, 0x8000
    lfd f1, lbl_8027B268(r2)
    stw r3, 0x6c(r1)
    lfs f2, lbl_8027B294(r2)
    lfd f0, 0x68(r1)
    stw r0, 0x70(r1)
    fsubs f0, f0, f1
    lfs f3, 0x1280(r30)
    fdivs f0, f4, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r0, 0x64(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x74(r1)
    lfd f0, 0x70(r1)
    fsubs f0, f0, f1
    fadds f0, f3, f0
    stfs f0, 0x1280(r30)
lbl_8015333C:
    lfs f1, 0x1280(r30)
    fmuls f0, f31, f1
    fcmpo cr0, f0, f26
    cror eq, gt, eq
    bne lbl_8015335C
    lfs f0, lbl_8027B2A0(r2)
    fsubs f0, f1, f0
    stfs f0, 0x1280(r30)
lbl_8015335C:
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 10, 10
    beq lbl_80153398
    lfs f1, 0x30(r30)
    lfs f0, 0x3c(r30)
    fadds f0, f1, f0
    stfs f0, 0x30(r30)
    lfs f1, 0x34(r30)
    lfs f0, 0x40(r30)
    fadds f0, f1, f0
    stfs f0, 0x34(r30)
    lfs f1, 0x38(r30)
    lfs f0, 0x44(r30)
    fadds f0, f1, f0
    stfs f0, 0x38(r30)
lbl_80153398:
    addi r31, r31, 0x1
lbl_8015339C:
    lwz r0, 0x28(r30)
    cmpw r31, r0
    blt lbl_80152DC0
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
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    lwz r0, 0xf4(r1)
    lwz r29, 0x84(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_801533F4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 12, 10
    stw r0, 0x4(r3)
    beq lbl_801534FC
    clrlwi. r0, r4, 31
    beq lbl_80153434
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x8(r31)
    b lbl_80153738
lbl_80153434:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_801534F4
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    lwz r6, 0x58(r5)
    cmpwi r6, 0x3e9
    bne lbl_80153464
    li r0, 0xf1
    stw r0, 0x8(r31)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80153738
lbl_80153464:
    lwz r3, 0x10(r31)
    cmplwi r3, 0x0
    beq lbl_801534F4
    lwz r3, 0x4(r3)
    lwz r4, 0x54(r5)
    addi r0, r3, 0x3e8
    cmpw r4, r0
    bne lbl_801534F4
    lwz r0, 0x1290(r31)
    cmplw r6, r0
    bne lbl_801534F4
    lwz r0, 0x60(r5)
    cmpwi r0, 0x0
    bne lbl_801534D0
    lwz r0, 0x8(r31)
    cmpwi r0, 0x1
    beq lbl_801534C4
    bge lbl_801534E8
    cmpwi r0, 0x0
    bge lbl_801534B8
    b lbl_801534E8
lbl_801534B8:
    li r0, 0xf1
    stw r0, 0x8(r31)
    b lbl_801534E8
lbl_801534C4:
    li r0, 0xef
    stw r0, 0x8(r31)
    b lbl_801534E8
lbl_801534D0:
    sth r0, 0x128c(r31)
    lwz r0, 0x8(r31)
    cmpwi r0, 0xf0
    bne lbl_801534E8
    li r0, 0x1
    stw r0, 0x8(r31)
lbl_801534E8:
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80153738
lbl_801534F4:
    li r3, 0x0
    b lbl_80153738
lbl_801534FC:
    lwz r0, 0x8(r31)
    cmpwi r0, 0xf1
    beq lbl_80153534
    lwz r3, 0x10(r31)
    addi r4, r31, 0x4
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_80153524
    li r0, 0xef
    stw r0, 0x8(r31)
lbl_80153524:
    cmpwi r3, 0x2
    bne lbl_80153534
    li r0, 0xf1
    stw r0, 0x8(r31)
lbl_80153534:
    lwz r0, 0x8(r31)
    cmpwi r0, 0xef
    beq lbl_80153680
    bge lbl_8015355C
    cmpwi r0, 0x1
    beq lbl_801535AC
    bge lbl_80153734
    cmpwi r0, 0x0
    bge lbl_8015356C
    b lbl_80153734
lbl_8015355C:
    cmpwi r0, 0xf1
    beq lbl_8015372C
    bge lbl_80153734
    b lbl_80153698
lbl_8015356C:
    addi r3, r31, 0x4
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80153584
    li r3, 0x0
    b lbl_80153738
lbl_80153584:
    lha r3, 0x1284(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x1284(r31)
    bgt lbl_801535A0
    li r0, 0x1
    stw r0, 0x8(r31)
lbl_801535A0:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    beq lbl_80153734
lbl_801535AC:
    addi r3, r31, 0x4
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_801535C4
    li r3, 0x0
    b lbl_80153738
lbl_801535C4:
    mr r3, r31
    bl fn_80152D50
    lwz r0, 0x1294(r31)
    cmpwi r0, 0x0
    ble lbl_80153618
    lwz r4, 0x1288(r31)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x8(r1)
    lfd f2, lbl_8027B288(r2)
    stw r4, 0xc(r1)
    lfd f1, lbl_8027B268(r2)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x129c(r31)
    b lbl_80153620
lbl_80153618:
    lfs f0, lbl_8027B274(r2)
    stfs f0, 0x129c(r31)
lbl_80153620:
    lfs f1, 0x129c(r31)
    lfs f0, lbl_8027B274(r2)
    fcmpo cr0, f1, f0
    ble lbl_80153634
    stfs f0, 0x129c(r31)
lbl_80153634:
    lha r3, 0x128c(r31)
    cmpwi r3, -0x1
    ble lbl_80153648
    subi r0, r3, 0x1
    sth r0, 0x128c(r31)
lbl_80153648:
    lha r0, 0x128c(r31)
    cmpwi r0, 0x0
    bne lbl_8015365C
    li r0, 0xef
    stw r0, 0x8(r31)
lbl_8015365C:
    lwz r3, 0x1288(r31)
    addi r0, r3, 0x1
    stw r0, 0x1288(r31)
    lwz r0, 0x4(r31)
    oris r0, r0, 0x10
    stw r0, 0x4(r31)
    lwz r0, 0x8(r31)
    cmpwi r0, 0x1
    beq lbl_80153734
lbl_80153680:
    li r3, 0xf0
    li r0, 0x0
    stw r3, 0x8(r31)
    lwz r3, 0x1298(r31)
    sth r3, 0x128c(r31)
    stw r0, 0x1290(r31)
lbl_80153698:
    addi r3, r31, 0x4
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_801536B0
    li r3, 0x0
    b lbl_80153738
lbl_801536B0:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 11, 11
    bne lbl_801536C4
    mr r3, r31
    bl fn_80152D50
lbl_801536C4:
    lha r4, 0x128c(r31)
    lis r3, 0x4330
    lwz r0, 0x1298(r31)
    xoris r4, r4, 0x8000
    stw r3, 0x10(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027B268(r2)
    stw r4, 0x14(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x129c(r31)
    lha r3, 0x128c(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x128c(r31)
    bge lbl_80153720
    li r0, 0xf1
    stw r0, 0x8(r31)
lbl_80153720:
    lwz r0, 0x8(r31)
    cmpwi r0, 0xf0
    beq lbl_80153734
lbl_8015372C:
    lwz r3, 0xc(r31)
    bl fn_801D7E68
lbl_80153734:
    li r3, 0x0
lbl_80153738:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void call_zz_80014968_7() {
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

asm void fn_8015376C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, fn_801533F4@ha
    stw r0, 0x24(r1)
    addi r0, r5, fn_801533F4@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    mr r4, r0
    stw r28, 0x10(r1)
    mr r28, r3
    li r3, 0x10
    lwz r5, lbl_8027735C(r13)
    bl fn_80014F24
    mr. r30, r3
    bne lbl_801537B8
    li r3, 0x0
    b lbl_80153824
lbl_801537B8:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_801527C4@ha
    li r5, 0x19
    addi r4, r4, fn_801527C4@l
    mr r31, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, call_zz_80014968_7@ha
    mr r3, r31
    addi r5, r4, call_zz_80014968_7@l
    mr r6, r30
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r30
    li r4, 0x0
    li r5, 0x12c4
    bl memset
    stw r31, 0xc(r30)
    mr r3, r30
    lfs f0, lbl_8027B274(r2)
    stw r29, 0x4(r30)
    stw r28, 0x10(r30)
    stfs f0, 0x129c(r30)
lbl_80153824:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80153844() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    li r6, 0x0
    li r7, 0x1
    stw r0, 0x54(r1)
    stmw r27, 0x3c(r1)
    mr r27, r3
    mr r28, r4
    mr r29, r5
    li r4, 0x1
    li r5, 0x1
    lwz r3, 0x18(r3)
    lwz r3, 0x4(r3)
    bl fn_800E592C
    lha r5, 0x4c(r27)
    li r3, 0x98
    li r4, 0x0
    subi r0, r5, 0x2
    rlwinm r5, r0, 2, 16, 29
    bl GXBegin
    lfs f4, lbl_8027B2A8(r2)
    li r3, 0x0
    lfd f3, lbl_8027B2B8(r2)
    lis r9, 0x4330
    lis r8, 0xcc01
    b lbl_80153A64
lbl_801538AC:
    xoris r5, r0, 0x8000
    xoris r0, r3, 0x8000
    stw r0, 0xc(r1)
    addi r0, r3, 0x1
    xoris r4, r0, 0x8000
    lwz r0, 0x4c(r28)
    stw r9, 0x8(r1)
    mulli r10, r29, 0xc
    lfs f7, 0x48(r27)
    li r7, 0xff
    lfd f0, 0x8(r1)
    stw r5, 0x14(r1)
    add r6, r0, r10
    fsubs f2, f0, f3
    lfs f6, 0x8(r6)
    stw r9, 0x10(r1)
    lfs f5, 0x4(r6)
    lfd f1, 0x10(r1)
    lfs f0, 0x0(r6)
    fsubs f1, f1, f3
    stw r4, 0x24(r1)
    stfs f0, -0x8000(r8)
    fdivs f1, f2, f1
    stw r9, 0x20(r1)
    stfs f5, -0x8000(r8)
    lfd f0, 0x20(r1)
    stfs f6, -0x8000(r8)
    stb r7, -0x8000(r8)
    fmuls f2, f4, f1
    stw r5, 0x2c(r1)
    fsubs f1, f0, f3
    stw r9, 0x28(r1)
    fmuls f2, f7, f2
    lfd f0, 0x28(r1)
    stb r7, -0x8000(r8)
    fsubs f0, f0, f3
    fctiwz f2, f2
    stb r7, -0x8000(r8)
    fdivs f1, f1, f0
    stfd f2, 0x18(r1)
    lwz r31, 0x1c(r1)
    stb r31, -0x8000(r8)
    lfs f0, lbl_8027B2AC(r2)
    stfs f0, -0x8000(r8)
    lfs f0, lbl_8027B2AC(r2)
    fmuls f1, f4, f1
    stfs f0, -0x8000(r8)
    fmuls f0, f7, f1
    lwz r0, 0x50(r28)
    add r4, r0, r10
    fctiwz f1, f0
    lfs f5, 0x8(r4)
    lfs f2, 0x4(r4)
    lfs f0, 0x0(r4)
    stfd f1, 0x30(r1)
    stfs f0, -0x8000(r8)
    lwz r30, 0x34(r1)
    stfs f2, -0x8000(r8)
    stfs f5, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r31, -0x8000(r8)
    lfs f0, lbl_8027B2AC(r2)
    stfs f0, -0x8000(r8)
    lfs f0, lbl_8027B2B0(r2)
    stfs f0, -0x8000(r8)
    lha r4, 0x32(r27)
    addi r5, r29, 0x1
    lwz r6, 0x4c(r28)
    addi r3, r3, 0x1
    divw r0, r5, r4
    mullw r0, r0, r4
    subf r0, r0, r5
    mulli r10, r0, 0xc
    add r4, r6, r10
    lfs f2, 0x8(r4)
    lfs f1, 0x4(r4)
    lfs f0, 0x0(r4)
    stfs f0, -0x8000(r8)
    stfs f1, -0x8000(r8)
    stfs f2, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r30, -0x8000(r8)
    lfs f0, lbl_8027B2B0(r2)
    stfs f0, -0x8000(r8)
    lfs f0, lbl_8027B2AC(r2)
    stfs f0, -0x8000(r8)
    lwz r0, 0x50(r28)
    add r4, r0, r10
    lfs f2, 0x8(r4)
    lfs f1, 0x4(r4)
    lfs f0, 0x0(r4)
    stfs f0, -0x8000(r8)
    stfs f1, -0x8000(r8)
    stfs f2, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r7, -0x8000(r8)
    stb r30, -0x8000(r8)
    lfs f0, lbl_8027B2B0(r2)
    stfs f0, -0x8000(r8)
    lfs f0, lbl_8027B2B0(r2)
    stfs f0, -0x8000(r8)
    lha r4, 0x32(r27)
    divw r0, r5, r4
    mullw r0, r0, r4
    subf r29, r0, r5
lbl_80153A64:
    lha r4, 0x4c(r27)
    subi r0, r4, 0x2
    cmpw r3, r0
    blt lbl_801538AC
    lwz r3, 0x18(r27)
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    lwz r3, 0x4(r3)
    li r7, 0x1
    bl fn_800E592C
    li r3, 0x98
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    mulli r0, r29, 0xc
    lwz r4, 0x4c(r28)
    lis r6, 0xcc01
    li r5, 0xff
    add r3, r4, r0
    lfsx f0, r4, r0
    lfs f2, 0x8(r3)
    addi r4, r29, 0x1
    lfs f1, 0x4(r3)
    stfs f0, -0x8000(r6)
    stfs f1, -0x8000(r6)
    stfs f2, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r31, -0x8000(r6)
    lfs f0, lbl_8027B2AC(r2)
    stfs f0, -0x8000(r6)
    lfs f0, lbl_8027B2AC(r2)
    stfs f0, -0x8000(r6)
    lwz r7, 0x50(r28)
    add r3, r7, r0
    lfsx f0, r7, r0
    lfs f2, 0x8(r3)
    lfs f1, 0x4(r3)
    stfs f0, -0x8000(r6)
    stfs f1, -0x8000(r6)
    stfs f2, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r31, -0x8000(r6)
    lfs f0, lbl_8027B2AC(r2)
    stfs f0, -0x8000(r6)
    lfs f0, lbl_8027B2B0(r2)
    stfs f0, -0x8000(r6)
    lha r3, 0x32(r27)
    lwz r7, 0x4c(r28)
    divw r0, r4, r3
    mullw r0, r0, r3
    subf r0, r0, r4
    mulli r0, r0, 0xc
    add r3, r7, r0
    lfsx f0, r7, r0
    lfs f2, 0x8(r3)
    lfs f1, 0x4(r3)
    stfs f0, -0x8000(r6)
    stfs f1, -0x8000(r6)
    stfs f2, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r30, -0x8000(r6)
    lfs f0, lbl_8027B2B0(r2)
    stfs f0, -0x8000(r6)
    lfs f0, lbl_8027B2AC(r2)
    stfs f0, -0x8000(r6)
    lwz r4, 0x50(r28)
    add r3, r4, r0
    lfsx f0, r4, r0
    lfs f2, 0x8(r3)
    lfs f1, 0x4(r3)
    stfs f0, -0x8000(r6)
    stfs f1, -0x8000(r6)
    stfs f2, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r5, -0x8000(r6)
    stb r30, -0x8000(r6)
    lfs f0, lbl_8027B2B0(r2)
    stfs f0, -0x8000(r6)
    lfs f0, lbl_8027B2B0(r2)
    stfs f0, -0x8000(r6)
    lmw r27, 0x3c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80153BD8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lwz r31, 0x2c(r3)
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    ble lbl_80153CE8
    lha r0, 0x4c(r31)
    cmpwi r0, 0x2
    ble lbl_80153CE8
    lwz r3, 0x0(r31)
    li r4, 0x6
    bl fn_80147F94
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
    lha r0, 0x4c(r31)
    lha r4, 0x32(r31)
    cmpw r0, r4
    blt lbl_80153CB0
    lha r3, 0x4e(r31)
    addi r3, r3, 0x1
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r29, r0, r3
    b lbl_80153CB4
lbl_80153CB0:
    li r29, 0x1
lbl_80153CB4:
    lwz r30, 0x14(r31)
    b lbl_80153CCC
lbl_80153CBC:
    mr r3, r31
    mr r5, r29
    bl fn_80153844
    lwz r30, 0x8(r30)
lbl_80153CCC:
    lwz r4, 0x0(r30)
    cmplwi r4, 0x1
    bne lbl_80153CBC
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_80153CE8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80153D04() {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stfd f29, 0xd0(r1)
    psq_st f29, 0xd8(r1), 0, 0
    stfd f28, 0xc0(r1)
    psq_st f28, 0xc8(r1), 0, 0
    stfd f27, 0xb0(r1)
    psq_st f27, 0xb8(r1), 0, 0
    stfd f26, 0xa0(r1)
    psq_st f26, 0xa8(r1), 0, 0
    stfd f25, 0x90(r1)
    psq_st f25, 0x98(r1), 0, 0
    stfd f24, 0x80(r1)
    psq_st f24, 0x88(r1), 0, 0
    stfd f23, 0x70(r1)
    psq_st f23, 0x78(r1), 0, 0
    stmw r26, 0x58(r1)
    mr r27, r3
    lis r0, 0x4330
    lha r3, 0x34(r3)
    lwz r4, 0x2c(r27)
    xoris r3, r3, 0x8000
    stw r0, 0x50(r1)
    lfs f2, 0xc(r4)
    stw r3, 0x54(r1)
    lfd f3, lbl_8027B2B8(r2)
    frsp f25, f2
    lfd f0, 0x50(r1)
    lfs f1, 0x1c(r4)
    fsubs f3, f0, f3
    lfs f24, lbl_8027B2AC(r2)
    lfs f0, 0x2c(r4)
    frsp f26, f1
    stfs f2, 0x20(r1)
    fdivs f23, f24, f3
    stfs f1, 0x24(r1)
    lwz r28, 0x14(r27)
    stfs f0, 0x28(r1)
    lfs f30, lbl_8027B2C4(r2)
    lfs f28, lbl_8027B2C0(r2)
    frsp f27, f0
    lfs f29, lbl_8027B2B0(r2)
    b lbl_80154318
lbl_80153DC4:
    lwz r3, 0x2c(r27)
    addi r4, r31, 0x10
    addi r5, r1, 0x14
    bl PSMTXMultVec
    lfs f0, 0x14(r1)
    addi r3, r1, 0x44
    lfs f1, 0x18(r1)
    fsubs f3, f0, f25
    lfs f0, 0x1c(r1)
    fsubs f2, f1, f26
    fsubs f1, f0, f27
    fadds f0, f3, f28
    stfs f3, 0x44(r1)
    stfs f2, 0x48(r1)
    stfs f1, 0x4c(r1)
    stfs f0, 0x44(r1)
    bl PSVECMag
    fcmpu cr0, f29, f1
    beq lbl_80153E3C
    lfs f0, lbl_8027B2AC(r2)
    lfs f2, 0x44(r1)
    fdivs f3, f0, f1
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_80153E3C:
    lfs f4, 0x54(r31)
    fmr f3, f23
    lfs f2, 0x38(r1)
    li r3, 0x0
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f6, f2, f4
    fmuls f5, f1, f4
    lfs f1, 0x14(r1)
    fmuls f4, f0, f4
    lfs f0, 0x18(r1)
    fadds f2, f6, f1
    fadds f1, f5, f0
    lfs f0, 0x1c(r1)
    stfs f6, 0x44(r1)
    frsp f9, f2
    fadds f0, f4, f0
    stfs f5, 0x48(r1)
    frsp f7, f1
    stfs f4, 0x4c(r1)
    frsp f5, f0
    stfs f2, 0x8(r1)
    lha r30, 0x4e(r27)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_801540C0
lbl_80153EA4:
    fsubs f1, f24, f3
    lfs f12, 0x34(r31)
    fmuls f0, f3, f3
    lfs f8, 0x14(r1)
    lfs f6, 0x18(r1)
    fmuls f10, f1, f1
    fmuls f2, f0, f30
    lfs f4, 0x1c(r1)
    fmadds f1, f1, f3, f30
    fmuls f0, f10, f30
    fmuls f11, f8, f2
    fmuls f10, f6, f2
    fmuls f6, f12, f0
    fmuls f8, f4, f2
    stfs f11, 0x2c(r1)
    stfs f6, 0x44(r1)
    lfs f4, 0x38(r31)
    stfs f10, 0x30(r1)
    fmuls f12, f4, f0
    stfs f8, 0x34(r1)
    stfs f12, 0x48(r1)
    lfs f4, 0x3c(r31)
    fmuls f13, f4, f0
    stfs f13, 0x4c(r1)
    lfs f4, 0x1c(r31)
    fmuls f4, f4, f1
    stfs f4, 0x38(r1)
    fadds f6, f6, f4
    lfs f4, 0x20(r31)
    fmuls f4, f4, f1
    stfs f4, 0x3c(r1)
    fadds f4, f12, f4
    lfs f12, 0x24(r31)
    fmuls f12, f12, f1
    stfs f6, 0x44(r1)
    stfs f4, 0x48(r1)
    fadds f4, f13, f12
    stfs f12, 0x40(r1)
    stfs f4, 0x4c(r1)
    lwz r0, 0x4(r27)
    cmpwi r0, 0xf0
    bne lbl_80153F88
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 13, 13
    bne lbl_80153FB4
    mulli r0, r30, 0xc
    lwz r4, 0x4c(r31)
    fadds f4, f6, f11
    add r4, r4, r0
    stfs f4, 0x0(r4)
    lfs f4, 0x48(r1)
    fadds f4, f4, f10
    stfs f4, 0x4(r4)
    lfs f4, 0x4c(r1)
    fadds f4, f4, f8
    stfs f4, 0x8(r4)
    b lbl_80153FB4
lbl_80153F88:
    mulli r0, r30, 0xc
    lwz r4, 0x4c(r31)
    fadds f4, f6, f11
    add r4, r4, r0
    stfs f4, 0x0(r4)
    lfs f4, 0x48(r1)
    fadds f4, f4, f10
    stfs f4, 0x4(r4)
    lfs f4, 0x4c(r1)
    fadds f4, f4, f8
    stfs f4, 0x8(r4)
lbl_80153FB4:
    lfs f4, 0x40(r31)
    fmuls f8, f9, f2
    fmuls f6, f7, f2
    fmuls f12, f4, f0
    fmuls f4, f5, f2
    stfs f8, 0x2c(r1)
    stfs f12, 0x44(r1)
    lfs f2, 0x44(r31)
    stfs f6, 0x30(r1)
    fmuls f10, f2, f0
    stfs f4, 0x34(r1)
    stfs f10, 0x48(r1)
    lfs f2, 0x48(r31)
    fmuls f11, f2, f0
    stfs f11, 0x4c(r1)
    lfs f0, 0x28(r31)
    fmuls f0, f0, f1
    stfs f0, 0x38(r1)
    fadds f2, f12, f0
    lfs f0, 0x2c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x3c(r1)
    fadds f0, f10, f0
    lfs f10, 0x30(r31)
    fmuls f1, f10, f1
    stfs f2, 0x44(r1)
    stfs f0, 0x48(r1)
    fadds f0, f11, f1
    stfs f1, 0x40(r1)
    stfs f0, 0x4c(r1)
    lwz r0, 0x4(r27)
    cmpwi r0, 0xf0
    bne lbl_80154074
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 13, 13
    bne lbl_801540A0
    mulli r0, r30, 0xc
    lwz r4, 0x50(r31)
    fadds f0, f2, f8
    add r4, r4, r0
    stfs f0, 0x0(r4)
    lfs f0, 0x48(r1)
    fadds f0, f0, f6
    stfs f0, 0x4(r4)
    lfs f0, 0x4c(r1)
    fadds f0, f0, f4
    stfs f0, 0x8(r4)
    b lbl_801540A0
lbl_80154074:
    mulli r0, r30, 0xc
    lwz r4, 0x50(r31)
    fadds f0, f2, f8
    add r4, r4, r0
    stfs f0, 0x0(r4)
    lfs f0, 0x48(r1)
    fadds f0, f0, f6
    stfs f0, 0x4(r4)
    lfs f0, 0x4c(r1)
    fadds f0, f0, f4
    stfs f0, 0x8(r4)
lbl_801540A0:
    lha r4, 0x32(r27)
    addi r5, r30, 0x1
    fadds f3, f3, f23
    mr r29, r30
    divw r0, r5, r4
    addi r3, r3, 0x1
    mullw r0, r0, r4
    subf r30, r0, r5
lbl_801540C0:
    lha r0, 0x34(r27)
    cmpw r3, r0
    blt lbl_80153EA4
    lwz r0, 0x4(r27)
    li r3, 0x0
    cmpwi r0, 0xf0
    bne lbl_801540F0
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_801540F4
    li r3, 0x1
    b lbl_801540F4
lbl_801540F0:
    li r3, 0x1
lbl_801540F4:
    cmpwi r3, 0x0
    beq lbl_80154314
    mulli r26, r29, 0xc
    lwz r0, 0x4c(r31)
    lfs f1, 0x14(r1)
    addi r3, r1, 0x44
    lfs f5, 0x18(r1)
    add r4, r0, r26
    lfs f0, 0x0(r4)
    lfs f4, 0x1c(r1)
    fsubs f0, f1, f0
    lfs f3, 0x8(r1)
    lfs f2, 0xc(r1)
    lfs f1, 0x10(r1)
    stfs f0, 0x44(r1)
    lfs f0, 0x4(r4)
    fsubs f0, f5, f0
    stfs f0, 0x48(r1)
    lfs f0, 0x8(r4)
    fsubs f0, f4, f0
    stfs f0, 0x4c(r1)
    lwz r0, 0x50(r31)
    add r4, r0, r26
    lfs f0, 0x0(r4)
    fsubs f0, f3, f0
    stfs f0, 0x38(r1)
    lfs f0, 0x4(r4)
    fsubs f0, f2, f0
    stfs f0, 0x3c(r1)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x40(r1)
    bl PSVECMag
    lfs f2, 0x38(r1)
    fmr f31, f1
    lfs f0, lbl_8027B2C0(r2)
    addi r3, r1, 0x38
    fadds f0, f2, f0
    stfs f0, 0x38(r1)
    bl PSVECMag
    lfs f0, lbl_8027B2B0(r2)
    fcmpu cr0, f0, f1
    beq lbl_801541CC
    lfs f0, lbl_8027B2AC(r2)
    lfs f2, 0x38(r1)
    fdivs f3, f0, f1
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
lbl_801541CC:
    lfs f2, 0x44(r1)
    addi r3, r1, 0x44
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    fmuls f6, f2, f31
    fmuls f8, f1, f31
    lfs f3, 0x14(r1)
    fmuls f7, f0, f31
    lfs f2, 0x18(r1)
    stfs f6, 0x38(r1)
    lfs f1, 0x1c(r1)
    stfs f8, 0x3c(r1)
    lfs f0, lbl_8027B2C0(r2)
    stfs f7, 0x40(r1)
    lwz r0, 0x50(r31)
    add r4, r0, r26
    lfs f4, 0x0(r4)
    lfs f5, 0x4(r4)
    fadds f6, f6, f4
    lfs f4, 0x8(r4)
    fadds f5, f8, f5
    fadds f4, f7, f4
    fsubs f3, f6, f3
    stfs f6, 0x8(r1)
    fsubs f2, f5, f2
    fsubs f1, f4, f1
    stfs f5, 0xc(r1)
    fadds f0, f3, f0
    stfs f3, 0x44(r1)
    stfs f4, 0x10(r1)
    stfs f2, 0x48(r1)
    stfs f1, 0x4c(r1)
    stfs f0, 0x44(r1)
    bl PSVECMag
    lfs f0, lbl_8027B2B0(r2)
    fcmpu cr0, f0, f1
    beq lbl_8015428C
    lfs f0, lbl_8027B2AC(r2)
    lfs f2, 0x44(r1)
    fdivs f3, f0, f1
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_8015428C:
    lfs f2, lbl_8027B2C8(r2)
    mulli r4, r30, 0xc
    lfs f0, 0x54(r31)
    lfs f1, 0x38(r1)
    fmuls f5, f2, f0
    lfs f0, 0x3c(r1)
    lfs f2, 0x40(r1)
    lfs f4, 0x14(r1)
    fmuls f3, f1, f5
    lfs f1, 0x18(r1)
    fmuls f6, f0, f5
    lfs f0, 0x1c(r1)
    fmuls f5, f2, f5
    stfs f3, 0x44(r1)
    fadds f3, f3, f4
    stfs f6, 0x48(r1)
    fadds f2, f6, f1
    fadds f1, f5, f0
    stfs f5, 0x4c(r1)
    lwz r0, 0x4c(r31)
    stfs f3, 0x8(r1)
    add r3, r0, r4
    stfs f4, 0x0(r3)
    lfs f0, 0x18(r1)
    stfs f2, 0xc(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x1c(r1)
    stfs f1, 0x10(r1)
    stfs f0, 0x8(r3)
    lwz r0, 0x50(r31)
    add r3, r0, r4
    stfs f3, 0x0(r3)
    stfs f2, 0x4(r3)
    stfs f1, 0x8(r3)
lbl_80154314:
    lwz r28, 0x8(r28)
lbl_80154318:
    lwz r31, 0x0(r28)
    cmplwi r31, 0x1
    bne lbl_80153DC4
    lha r4, 0x4e(r27)
    lha r0, 0x34(r27)
    lha r3, 0x32(r27)
    add r4, r4, r0
    divw r0, r4, r3
    mullw r0, r0, r3
    subf r0, r0, r4
    sth r0, 0x4e(r27)
    lha r3, 0x4c(r27)
    lha r0, 0x32(r27)
    cmpw r3, r0
    bge lbl_80154374
    lha r0, 0x34(r27)
    add r0, r3, r0
    sth r0, 0x4c(r27)
    lha r0, 0x4c(r27)
    lha r3, 0x32(r27)
    cmpw r0, r3
    ble lbl_80154374
    sth r3, 0x4c(r27)
lbl_80154374:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    psq_l f29, 0xd8(r1), 0, 0
    lfd f29, 0xd0(r1)
    psq_l f28, 0xc8(r1), 0, 0
    lfd f28, 0xc0(r1)
    psq_l f27, 0xb8(r1), 0, 0
    lfd f27, 0xb0(r1)
    psq_l f26, 0xa8(r1), 0, 0
    lfd f26, 0xa0(r1)
    psq_l f25, 0x98(r1), 0, 0
    lfd f25, 0x90(r1)
    psq_l f24, 0x88(r1), 0, 0
    lfd f24, 0x80(r1)
    psq_l f23, 0x78(r1), 0, 0
    lfd f23, 0x70(r1)
    lmw r26, 0x58(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_801543D0() {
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
    cmplwi r4, 0x0
    mr r31, r3
    beq lbl_8015446C
    clrlwi. r0, r4, 31
    beq lbl_80154434
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80154A64
lbl_80154434:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80154464
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_80154464
    li r0, 0xf1
    stw r0, 0x4(r31)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80154A64
lbl_80154464:
    li r3, 0x0
    b lbl_80154A64
lbl_8015446C:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_801544B8
    cmpwi r0, 0xf1
    beq lbl_801544B8
    lwz r3, 0x1c(r31)
    mr r4, r31
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_801544A8
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    beq lbl_801544A8
    li r0, 0xef
    stw r0, 0x4(r31)
lbl_801544A8:
    cmpwi r3, 0x2
    bne lbl_801544B8
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_801544B8:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x3
    bge lbl_801544D4
    cmpwi r0, 0x0
    beq lbl_8015456C
    bge lbl_801544E8
    b lbl_8015456C
lbl_801544D4:
    cmpwi r0, 0xf1
    bge lbl_8015456C
    cmpwi r0, 0xef
    bge lbl_80154554
    b lbl_8015456C
lbl_801544E8:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80154500
    li r3, 0x0
    b lbl_80154A64
lbl_80154500:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80154528
    lwz r3, 0x1c(r31)
    lwz r4, 0x20(r31)
    lwz r0, 0x110(r3)
    cmplw r4, r0
    beq lbl_80154528
    li r0, 0xef
    stw r0, 0x4(r31)
lbl_80154528:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_8015456C
    lwz r3, 0x1c(r31)
    lwz r4, 0x24(r31)
    lwz r0, 0x23c(r3)
    cmpw r4, r0
    beq lbl_8015456C
    li r0, 0xef
    stw r0, 0x4(r31)
    b lbl_8015456C
lbl_80154554:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_8015456C
    li r3, 0x0
    b lbl_80154A64
lbl_8015456C:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xef
    beq lbl_801549CC
    bge lbl_801545A0
    cmpwi r0, 0x1
    beq lbl_80154610
    bge lbl_80154594
    cmpwi r0, 0x0
    bge lbl_801545B0
    b lbl_80154A60
lbl_80154594:
    cmpwi r0, 0x3
    bge lbl_80154A60
    b lbl_80154820
lbl_801545A0:
    cmpwi r0, 0xf1
    beq lbl_80154A50
    bge lbl_80154A60
    b lbl_801549DC
lbl_801545B0:
    lha r0, 0x30(r31)
    lis r3, lbl_80222BA8@ha
    lha r4, 0x32(r31)
    addi r3, r3, lbl_80222BA8@l
    mulli r0, r0, 0x18
    mullw r4, r4, r0
    bl F_LoadMalloc
    stw r3, 0x28(r31)
    lwz r6, 0x14(r31)
    b lbl_801545FC
lbl_801545D8:
    lha r0, 0x32(r31)
    stw r3, 0x4c(r5)
    mulli r4, r0, 0xc
    lha r0, 0x32(r31)
    add r3, r3, r4
    stw r3, 0x50(r5)
    mulli r0, r0, 0xc
    lwz r6, 0x8(r6)
    add r3, r3, r0
lbl_801545FC:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x1
    bne lbl_801545D8
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_80154610:
    lha r0, 0x4e(r31)
    cmpwi r0, 0x0
    bne lbl_80154698
    lwz r29, 0x14(r31)
    b lbl_80154680
lbl_80154624:
    lwz r3, 0x2c(r31)
    addi r4, r30, 0x10
    addi r5, r30, 0x1c
    bl PSMTXMultVec
    lwz r3, 0x2c(r31)
    addi r4, r30, 0x10
    addi r5, r30, 0x28
    bl PSMTXMultVec
    lwz r3, 0x4c(r30)
    lfs f0, 0x1c(r30)
    stfs f0, 0x0(r3)
    lfs f0, 0x20(r30)
    stfs f0, 0x4(r3)
    lfs f0, 0x24(r30)
    stfs f0, 0x8(r3)
    lwz r3, 0x50(r30)
    lfs f0, 0x28(r30)
    stfs f0, 0x0(r3)
    lfs f0, 0x2c(r30)
    stfs f0, 0x4(r3)
    lfs f0, 0x30(r30)
    stfs f0, 0x8(r3)
    lwz r29, 0x8(r29)
lbl_80154680:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_80154624
    lha r3, 0x4e(r31)
    addi r0, r3, 0x1
    sth r0, 0x4e(r31)
lbl_80154698:
    lwz r3, 0x2c(r31)
    lwz r29, 0x14(r31)
    lfs f2, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    frsp f31, f2
    frsp f30, f1
    stfs f2, 0x8(r1)
    frsp f29, f0
    lfs f28, lbl_8027B2C0(r2)
    stfs f1, 0xc(r1)
    lfs f27, lbl_8027B2B0(r2)
    stfs f0, 0x10(r1)
    b lbl_801547EC
lbl_801546D0:
    lwz r3, 0x2c(r31)
    addi r4, r30, 0x10
    addi r5, r1, 0x14
    bl PSMTXMultVec
    lfs f0, 0x14(r1)
    addi r3, r1, 0x2c
    lfs f1, 0x18(r1)
    fsubs f3, f0, f31
    lfs f0, 0x1c(r1)
    fsubs f2, f1, f30
    fsubs f1, f0, f29
    fadds f0, f3, f28
    stfs f3, 0x2c(r1)
    stfs f2, 0x30(r1)
    stfs f1, 0x34(r1)
    stfs f0, 0x2c(r1)
    bl PSVECMag
    fcmpu cr0, f27, f1
    beq lbl_80154748
    lfs f0, lbl_8027B2AC(r2)
    lfs f2, 0x2c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_80154748:
    lfs f3, 0x54(r30)
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    lfs f0, 0x1c(r30)
    stfs f0, 0x34(r30)
    lfs f0, 0x20(r30)
    stfs f0, 0x38(r30)
    lfs f0, 0x24(r30)
    stfs f0, 0x3c(r30)
    lfs f0, 0x28(r30)
    stfs f0, 0x40(r30)
    lfs f0, 0x2c(r30)
    stfs f0, 0x44(r30)
    lfs f0, 0x30(r30)
    stfs f0, 0x48(r30)
    lfs f0, 0x14(r1)
    stfs f0, 0x1c(r30)
    lfs f0, 0x18(r1)
    stfs f0, 0x20(r30)
    lfs f0, 0x1c(r1)
    stfs f0, 0x24(r30)
    lfs f1, 0x2c(r1)
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x28(r30)
    lfs f1, 0x30(r1)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x2c(r30)
    lfs f1, 0x34(r1)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x30(r30)
    lwz r29, 0x8(r29)
lbl_801547EC:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_801546D0
    lha r3, 0x36(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x36(r31)
    bgt lbl_80154A60
    li r3, 0x0
    li r0, 0x2
    sth r3, 0x4e(r31)
    stw r0, 0x4(r31)
    b lbl_80154A60
lbl_80154820:
    mr r3, r31
    bl fn_80153D04
    lwz r3, 0x2c(r31)
    lwz r29, 0x14(r31)
    lfs f2, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    frsp f27, f2
    frsp f28, f1
    stfs f2, 0x8(r1)
    frsp f29, f0
    lfs f30, lbl_8027B2C0(r2)
    stfs f1, 0xc(r1)
    lfs f31, lbl_8027B2B0(r2)
    stfs f0, 0x10(r1)
    b lbl_8015497C
lbl_80154860:
    lwz r3, 0x2c(r31)
    addi r4, r30, 0x10
    addi r5, r1, 0x14
    bl PSMTXMultVec
    lfs f0, 0x14(r1)
    addi r3, r1, 0x2c
    lfs f1, 0x18(r1)
    fsubs f3, f0, f27
    lfs f0, 0x1c(r1)
    fsubs f2, f1, f28
    fsubs f1, f0, f29
    fadds f0, f3, f30
    stfs f3, 0x2c(r1)
    stfs f2, 0x30(r1)
    stfs f1, 0x34(r1)
    stfs f0, 0x2c(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_801548D8
    lfs f0, lbl_8027B2AC(r2)
    lfs f2, 0x2c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_801548D8:
    lfs f3, 0x54(r30)
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    lfs f0, 0x1c(r30)
    stfs f0, 0x34(r30)
    lfs f0, 0x20(r30)
    stfs f0, 0x38(r30)
    lfs f0, 0x24(r30)
    stfs f0, 0x3c(r30)
    lfs f0, 0x28(r30)
    stfs f0, 0x40(r30)
    lfs f0, 0x2c(r30)
    stfs f0, 0x44(r30)
    lfs f0, 0x30(r30)
    stfs f0, 0x48(r30)
    lfs f0, 0x14(r1)
    stfs f0, 0x1c(r30)
    lfs f0, 0x18(r1)
    stfs f0, 0x20(r30)
    lfs f0, 0x1c(r1)
    stfs f0, 0x24(r30)
    lfs f1, 0x2c(r1)
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x28(r30)
    lfs f1, 0x30(r1)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x2c(r30)
    lfs f1, 0x34(r1)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x30(r30)
    lwz r29, 0x8(r29)
lbl_8015497C:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_80154860
    lha r3, 0x38(r31)
    cmpwi r3, -0x1
    ble lbl_8015499C
    subi r0, r3, 0x1
    sth r0, 0x38(r31)
lbl_8015499C:
    lha r0, 0x38(r31)
    cmpwi r0, 0x0
    beq lbl_801549B8
    lwz r3, 0x3c(r31)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    beq lbl_80154A60
lbl_801549B8:
    li r0, 0xf0
    stw r0, 0x4(r31)
    lwz r0, 0x44(r31)
    sth r0, 0x38(r31)
    b lbl_80154A60
lbl_801549CC:
    li r0, 0xf0
    stw r0, 0x4(r31)
    lwz r0, 0x44(r31)
    sth r0, 0x38(r31)
lbl_801549DC:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_801549F0
    mr r3, r31
    bl fn_80153D04
lbl_801549F0:
    lha r4, 0x38(r31)
    lis r3, 0x4330
    lwz r0, 0x44(r31)
    xoris r4, r4, 0x8000
    stw r3, 0x38(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027B2B8(r2)
    stw r4, 0x3c(r1)
    lfd f0, 0x38(r1)
    stw r0, 0x44(r1)
    fsubs f1, f0, f2
    stw r3, 0x40(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x48(r31)
    lha r3, 0x38(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x38(r31)
    bge lbl_80154A60
    li r0, 0xf1
    stw r0, 0x4(r31)
    b lbl_80154A60
lbl_80154A50:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    stw r0, 0x4(r31)
lbl_80154A60:
    li r3, 0x0
lbl_80154A64:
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

asm void fn_80154AA8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r5, 0x14(r3)
    b lbl_80154AD8
lbl_80154AC4:
    lwz r4, lbl_80277330(r13)
    lwz r0, 0x0(r4)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r4)
    lwz r5, 0x8(r5)
lbl_80154AD8:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x1
    bne lbl_80154AC4
    lwz r4, 0x28(r31)
    cmplwi r4, 0x0
    beq lbl_80154AFC
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80154AFC:
    mr r3, r31
    bl TskFree
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80154B18() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r7, fn_801543D0@ha
    stw r0, 0x24(r1)
    addi r0, r7, fn_801543D0@l
    stmw r27, 0xc(r1)
    mr r27, r5
    mr r29, r3
    mr r30, r4
    mr r28, r6
    mr r4, r0
    li r3, 0x10
    lwz r5, lbl_80277364(r13)
    bl fn_80014F24
    mr. r31, r3
    bne lbl_80154B60
    li r3, 0x0
    b lbl_80154CBC
lbl_80154B60:
    li r4, 0x0
    li r5, 0x50
    bl memset
    li r3, 0x1
    addi r0, r31, 0xc
    stw r3, 0xc(r31)
    cmplwi r29, 0x0
    stw r0, 0x10(r31)
    stw r0, 0x14(r31)
    beq lbl_80154BA0
    stw r29, 0x1c(r31)
    lwz r0, 0x110(r29)
    stw r0, 0x20(r31)
    lwz r0, 0x23c(r29)
    stw r0, 0x24(r31)
    b lbl_80154BB4
lbl_80154BA0:
    lwz r3, 0x0(r31)
    li r0, -0x1
    oris r3, r3, 0x1
    stw r3, 0x0(r31)
    stw r0, 0x24(r31)
lbl_80154BB4:
    mullw r3, r27, r28
    lfs f0, lbl_8027B2AC(r2)
    addi r0, r31, 0x40
    addi r29, r31, 0xc
    li r27, 0x0
    sth r3, 0x32(r31)
    sth r28, 0x34(r31)
    stw r3, 0x44(r31)
    stfs f0, 0x48(r31)
    stw r0, 0x3c(r31)
    b lbl_80154C4C
lbl_80154BE0:
    lwz r4, lbl_80277330(r13)
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_80154BF8
    li r28, 0x0
    b lbl_80154C04
lbl_80154BF8:
    lwz r0, 0x0(r3)
    addi r28, r3, 0x4
    stw r0, 0x0(r4)
lbl_80154C04:
    cmplwi r28, 0x0
    beq lbl_80154C54
    addi r3, r28, 0x4
    li r4, 0x0
    li r5, 0x54
    bl memset
    lwz r3, 0x14(r31)
    addi r4, r28, 0x4
    addi r27, r27, 0x1
    stw r4, 0x4(r3)
    stw r28, 0x4(r28)
    stw r29, 0x8(r28)
    lwz r0, 0x14(r31)
    stw r0, 0xc(r28)
    stw r4, 0x14(r31)
    lha r3, 0x30(r31)
    addi r0, r3, 0x1
    sth r0, 0x30(r31)
lbl_80154C4C:
    cmpw r27, r30
    blt lbl_80154BE0
lbl_80154C54:
    lha r0, 0x30(r31)
    cmpwi r0, 0x0
    bne lbl_80154C70
    mr r3, r31
    bl TskFree
    li r3, 0x0
    b lbl_80154CBC
lbl_80154C70:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80153BD8@ha
    li r5, 0x19
    addi r4, r4, fn_80153BD8@l
    mr r28, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_80154AA8@ha
    mr r3, r28
    addi r5, r4, fn_80154AA8@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    stw r28, 0x8(r31)
    mr r3, r31
lbl_80154CBC:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80154CD0() {
    nofralloc
    stwu r1, -0x150(r1)
    mflr r0
    stw r0, 0x154(r1)
    stfd f31, 0x140(r1)
    psq_st f31, 0x148(r1), 0, 0
    stfd f30, 0x130(r1)
    psq_st f30, 0x138(r1), 0, 0
    stfd f29, 0x120(r1)
    psq_st f29, 0x128(r1), 0, 0
    stfd f28, 0x110(r1)
    psq_st f28, 0x118(r1), 0, 0
    stfd f27, 0x100(r1)
    psq_st f27, 0x108(r1), 0, 0
    stfd f26, 0xf0(r1)
    psq_st f26, 0xf8(r1), 0, 0
    stmw r27, 0xdc(r1)
    mr r29, r3
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0x5c
    bl PSMTXCopy
    lfs f2, 0x64(r1)
    mr r3, r29
    lfs f1, 0x74(r1)
    addi r4, r1, 0x28
    lfs f0, 0x84(r1)
    addi r5, r1, 0x8
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    bl fn_80155C0C
    li r3, 0x98
    li r4, 0x0
    li r5, 0x3c
    bl GXBegin
    lfs f29, lbl_8027B2D0(r2)
    mr r31, r29
    lfs f28, 0x44(r1)
    li r30, 0x0
    lfs f26, 0x4c(r1)
    lis r27, 0x4330
    lfs f27, 0x48(r1)
    lis r28, 0xcc01
    lfd f30, lbl_8027B2E0(r2)
    lfs f31, lbl_8027B2D8(r2)
lbl_80154D84:
    cmpwi r30, 0x0
    bne lbl_80154DD0
    addi r0, r30, 0x1
    lfs f0, 0x1b4(r31)
    mulli r3, r0, 0xc
    addi r3, r3, 0x1b4
    add r3, r29, r3
    lfs f1, 0x0(r3)
    fsubs f0, f1, f0
    stfs f0, 0x50(r1)
    lfs f1, 0x4(r3)
    lfs f0, 0x1b8(r31)
    fsubs f0, f1, f0
    stfs f0, 0x54(r1)
    lfs f1, 0x8(r3)
    lfs f0, 0x1bc(r31)
    fsubs f0, f1, f0
    stfs f0, 0x58(r1)
    b lbl_80154E10
lbl_80154DD0:
    subi r0, r30, 0x1
    lfs f1, 0x1b4(r31)
    mulli r3, r0, 0xc
    addi r3, r3, 0x1b4
    add r3, r29, r3
    lfs f0, 0x0(r3)
    fsubs f0, f1, f0
    stfs f0, 0x50(r1)
    lfs f1, 0x1b8(r31)
    lfs f0, 0x4(r3)
    fsubs f0, f1, f0
    stfs f0, 0x54(r1)
    lfs f1, 0x1bc(r31)
    lfs f0, 0x8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x58(r1)
lbl_80154E10:
    addi r3, r1, 0x50
    bl PSVECMag
    fcmpu cr0, f29, f1
    beq lbl_80154E4C
    lfs f0, lbl_8027B2D4(r2)
    lfs f2, 0x50(r1)
    fdivs f3, f0, f1
    lfs f1, 0x54(r1)
    lfs f0, 0x58(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
lbl_80154E4C:
    xoris r0, r30, 0x8000
    lfs f7, 0x58(r1)
    stw r0, 0x94(r1)
    mr r3, r29
    lfs f8, 0x50(r1)
    fmuls f5, f7, f27
    stw r27, 0x90(r1)
    addi r4, r1, 0x38
    lfs f9, 0x54(r1)
    fmuls f4, f8, f26
    lfd f0, 0x90(r1)
    fmuls f6, f9, f28
    lfs f2, 0x68(r1)
    fsubs f3, f0, f30
    lfs f1, 0x78(r1)
    fmsubs f7, f7, f28, f4
    lfs f0, 0x88(r1)
    fdivs f4, f3, f31
    addi r5, r31, 0x1b4
    stfs f7, 0x54(r1)
    addi r6, r1, 0x28
    addi r7, r1, 0x18
    fmsubs f6, f8, f27, f6
    fmsubs f5, f9, f26, f5
    stfs f6, 0x58(r1)
    stfs f5, 0x50(r1)
    lfs f8, 0x340(r29)
    lfs f3, 0x344(r29)
    fsubs f3, f3, f8
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    fmadds f3, f4, f3, f8
    stfs f0, 0x40(r1)
    fmuls f2, f5, f3
    fmuls f1, f7, f3
    fmuls f0, f6, f3
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_80155A3C
    lfs f2, 0x1b4(r31)
    addi r30, r30, 0x1
    lfs f0, 0x50(r1)
    cmpwi r30, 0x1e
    lfs f1, 0x54(r1)
    fadds f3, f2, f0
    lfs f0, 0x58(r1)
    stfs f3, 0x38(r1)
    lfs f2, 0x1b8(r31)
    fadds f1, f2, f1
    stfs f1, 0x3c(r1)
    lfs f1, 0x1bc(r31)
    fadds f0, f1, f0
    stfs f0, 0x40(r1)
    stfs f3, -0x8000(r28)
    lfs f0, 0x3c(r1)
    stfs f0, -0x8000(r28)
    lfs f0, 0x40(r1)
    stfs f0, -0x8000(r28)
    lfs f0, 0x18(r1)
    lfs f2, 0x24(r1)
    fctiwz f0, f0
    lfs f1, 0x30(r29)
    fmuls f1, f2, f1
    stfd f0, 0xa0(r1)
    lwz r0, 0xa4(r1)
    fctiwz f1, f1
    stb r0, -0x8000(r28)
    lfs f0, 0x1c(r1)
    stfd f1, 0x98(r1)
    fctiwz f0, f0
    lwz r3, 0x9c(r1)
    stfd f0, 0xa8(r1)
    lwz r0, 0xac(r1)
    stb r0, -0x8000(r28)
    lfs f0, 0x20(r1)
    fctiwz f0, f0
    stfd f0, 0xb0(r1)
    lwz r0, 0xb4(r1)
    stb r0, -0x8000(r28)
    stb r3, -0x8000(r28)
    lfs f2, 0x1b4(r31)
    lfs f0, 0x50(r1)
    lfs f1, 0x54(r1)
    fsubs f3, f2, f0
    lfs f0, 0x58(r1)
    stfs f3, 0x38(r1)
    lfs f2, 0x1b8(r31)
    fsubs f1, f2, f1
    stfs f1, 0x3c(r1)
    lfs f1, 0x1bc(r31)
    addi r31, r31, 0xc
    fsubs f0, f1, f0
    stfs f0, 0x40(r1)
    stfs f3, -0x8000(r28)
    lfs f0, 0x3c(r1)
    stfs f0, -0x8000(r28)
    lfs f0, 0x40(r1)
    stfs f0, -0x8000(r28)
    lfs f0, 0x18(r1)
    lfs f2, 0x24(r1)
    fctiwz f0, f0
    lfs f1, 0x30(r29)
    fmuls f1, f2, f1
    stfd f0, 0xc0(r1)
    lwz r0, 0xc4(r1)
    fctiwz f1, f1
    stb r0, -0x8000(r28)
    lfs f0, 0x1c(r1)
    stfd f1, 0xb8(r1)
    fctiwz f0, f0
    lwz r0, 0xbc(r1)
    stfd f0, 0xc8(r1)
    clrlwi r3, r0, 24
    lwz r0, 0xcc(r1)
    stb r0, -0x8000(r28)
    lfs f0, 0x20(r1)
    fctiwz f0, f0
    stfd f0, 0xd0(r1)
    lwz r0, 0xd4(r1)
    stb r0, -0x8000(r28)
    stb r3, -0x8000(r28)
    lfs f3, 0x28(r1)
    lfs f2, 0x8(r1)
    lfs f1, 0x2c(r1)
    fadds f5, f3, f2
    lfs f0, 0xc(r1)
    lfs f3, 0x30(r1)
    fadds f4, f1, f0
    lfs f2, 0x10(r1)
    lfs f1, 0x34(r1)
    lfs f0, 0x14(r1)
    fadds f2, f3, f2
    stfs f5, 0x28(r1)
    fadds f0, f1, f0
    stfs f4, 0x2c(r1)
    stfs f2, 0x30(r1)
    stfs f0, 0x34(r1)
    blt lbl_80154D84
    psq_l f31, 0x148(r1), 0, 0
    lfd f31, 0x140(r1)
    psq_l f30, 0x138(r1), 0, 0
    lfd f30, 0x130(r1)
    psq_l f29, 0x128(r1), 0, 0
    lfd f29, 0x120(r1)
    psq_l f28, 0x118(r1), 0, 0
    lfd f28, 0x110(r1)
    psq_l f27, 0x108(r1), 0, 0
    lfd f27, 0x100(r1)
    psq_l f26, 0xf8(r1), 0, 0
    lfd f26, 0xf0(r1)
    lmw r27, 0xdc(r1)
    lwz r0, 0x154(r1)
    mtlr r0
    addi r1, r1, 0x150
    blr
}

asm void fn_801550BC() {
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
    stfd f28, 0x120(r1)
    psq_st f28, 0x128(r1), 0, 0
    stfd f27, 0x110(r1)
    psq_st f27, 0x118(r1), 0, 0
    stfd f26, 0x100(r1)
    psq_st f26, 0x108(r1), 0, 0
    stfd f25, 0xf0(r1)
    psq_st f25, 0xf8(r1), 0, 0
    stmw r27, 0xdc(r1)
    mr r27, r3
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0x5c
    bl PSMTXCopy
    lfs f2, 0x64(r1)
    mr r3, r27
    lfs f1, 0x74(r1)
    addi r4, r1, 0x28
    lfs f0, 0x84(r1)
    addi r5, r1, 0x8
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    bl fn_80155C0C
    lfs f25, lbl_8027B2D0(r2)
    li r3, 0x98
    li r4, 0x0
    li r5, 0x3c
    bl GXBegin
    lfs f29, lbl_8027B2D0(r2)
    mr r29, r27
    lfs f28, 0x44(r1)
    li r28, 0x0
    lfs f26, 0x4c(r1)
    lis r30, 0x4330
    lfs f27, 0x48(r1)
    lis r31, 0xcc01
    lfd f30, lbl_8027B2E0(r2)
    lfs f31, lbl_8027B2D8(r2)
lbl_8015517C:
    cmpwi r28, 0x0
    bne lbl_801551C8
    addi r0, r28, 0x1
    lfs f0, 0x1b4(r29)
    mulli r3, r0, 0xc
    addi r3, r3, 0x1b4
    add r3, r27, r3
    lfs f1, 0x0(r3)
    fsubs f0, f1, f0
    stfs f0, 0x50(r1)
    lfs f1, 0x4(r3)
    lfs f0, 0x1b8(r29)
    fsubs f0, f1, f0
    stfs f0, 0x54(r1)
    lfs f1, 0x8(r3)
    lfs f0, 0x1bc(r29)
    fsubs f0, f1, f0
    stfs f0, 0x58(r1)
    b lbl_80155208
lbl_801551C8:
    subi r0, r28, 0x1
    lfs f1, 0x1b4(r29)
    mulli r3, r0, 0xc
    addi r3, r3, 0x1b4
    add r3, r27, r3
    lfs f0, 0x0(r3)
    fsubs f0, f1, f0
    stfs f0, 0x50(r1)
    lfs f1, 0x1b8(r29)
    lfs f0, 0x4(r3)
    fsubs f0, f1, f0
    stfs f0, 0x54(r1)
    lfs f1, 0x1bc(r29)
    lfs f0, 0x8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x58(r1)
lbl_80155208:
    addi r3, r1, 0x50
    bl PSVECMag
    fcmpu cr0, f29, f1
    beq lbl_80155244
    lfs f0, lbl_8027B2D4(r2)
    lfs f2, 0x50(r1)
    fdivs f3, f0, f1
    lfs f1, 0x54(r1)
    lfs f0, 0x58(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
lbl_80155244:
    xoris r0, r28, 0x8000
    lfs f7, 0x58(r1)
    stw r0, 0x94(r1)
    mr r3, r27
    lfs f8, 0x50(r1)
    fmuls f5, f7, f27
    stw r30, 0x90(r1)
    addi r4, r1, 0x38
    lfs f9, 0x54(r1)
    fmuls f4, f8, f26
    lfd f0, 0x90(r1)
    fmuls f6, f9, f28
    lfs f2, 0x68(r1)
    fsubs f3, f0, f30
    lfs f1, 0x78(r1)
    fmsubs f7, f7, f28, f4
    lfs f0, 0x88(r1)
    fdivs f4, f3, f31
    addi r5, r29, 0x1b4
    stfs f7, 0x54(r1)
    addi r6, r1, 0x28
    addi r7, r1, 0x18
    fmsubs f6, f8, f27, f6
    fmsubs f5, f9, f26, f5
    stfs f6, 0x58(r1)
    stfs f5, 0x50(r1)
    lfs f8, 0x340(r27)
    lfs f3, 0x344(r27)
    fsubs f3, f3, f8
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    fmadds f3, f4, f3, f8
    stfs f0, 0x40(r1)
    fmuls f2, f5, f3
    fmuls f1, f7, f3
    fmuls f0, f6, f3
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_80155A3C
    lfs f2, 0x1b4(r29)
    lfs f0, 0x50(r1)
    lfs f1, 0x54(r1)
    fadds f3, f2, f0
    lfs f0, 0x58(r1)
    stfs f3, 0x38(r1)
    lfs f2, 0x1b8(r29)
    fadds f1, f2, f1
    stfs f1, 0x3c(r1)
    lfs f1, 0x1bc(r29)
    fadds f0, f1, f0
    stfs f0, 0x40(r1)
    stfs f3, -0x8000(r31)
    lfs f0, 0x3c(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x40(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x18(r1)
    lfs f2, 0x24(r1)
    fctiwz f0, f0
    lfs f1, 0x30(r27)
    fmuls f1, f2, f1
    stfd f0, 0xa0(r1)
    lwz r0, 0xa4(r1)
    fctiwz f1, f1
    stb r0, -0x8000(r31)
    lfs f0, 0x1c(r1)
    stfd f1, 0x98(r1)
    fctiwz f0, f0
    lwz r3, 0x9c(r1)
    stfd f0, 0xa8(r1)
    lwz r0, 0xac(r1)
    stb r0, -0x8000(r31)
    lfs f0, 0x20(r1)
    fctiwz f0, f0
    stfd f0, 0xb0(r1)
    lwz r0, 0xb4(r1)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f25, -0x8000(r31)
    lfs f0, lbl_8027B2D0(r2)
    stfs f0, -0x8000(r31)
    lfs f2, 0x1b4(r29)
    lfs f0, 0x50(r1)
    lfs f1, 0x54(r1)
    fsubs f3, f2, f0
    lfs f0, 0x58(r1)
    stfs f3, 0x38(r1)
    lfs f2, 0x1b8(r29)
    fsubs f1, f2, f1
    stfs f1, 0x3c(r1)
    lfs f1, 0x1bc(r29)
    fsubs f0, f1, f0
    stfs f0, 0x40(r1)
    stfs f3, -0x8000(r31)
    lfs f0, 0x3c(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x40(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x18(r1)
    lfs f2, 0x24(r1)
    fctiwz f0, f0
    lfs f1, 0x30(r27)
    fmuls f1, f2, f1
    stfd f0, 0xc0(r1)
    lwz r0, 0xc4(r1)
    fctiwz f1, f1
    stb r0, -0x8000(r31)
    lfs f0, 0x1c(r1)
    stfd f1, 0xb8(r1)
    fctiwz f0, f0
    lwz r0, 0xbc(r1)
    stfd f0, 0xc8(r1)
    clrlwi r3, r0, 24
    lwz r0, 0xcc(r1)
    stb r0, -0x8000(r31)
    lfs f0, 0x20(r1)
    fctiwz f0, f0
    stfd f0, 0xd0(r1)
    lwz r0, 0xd4(r1)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f25, -0x8000(r31)
    lfs f0, lbl_8027B2D4(r2)
    stfs f0, -0x8000(r31)
    lfs f3, 0x28(r1)
    lfs f2, 0x8(r1)
    lfs f1, 0x2c(r1)
    fadds f5, f3, f2
    lfs f0, 0xc(r1)
    lfs f3, 0x30(r1)
    fadds f4, f1, f0
    lfs f2, 0x10(r1)
    lfs f1, 0x34(r1)
    lfs f0, 0x14(r1)
    fadds f2, f3, f2
    stfs f5, 0x28(r1)
    fadds f0, f1, f0
    stfs f4, 0x2c(r1)
    stfs f2, 0x30(r1)
    stfs f0, 0x34(r1)
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80155490
    lfs f0, lbl_8027B2E8(r2)
    fadds f25, f25, f0
    b lbl_801554D4
lbl_80155490:
    cmpwi r28, 0x0
    bne lbl_801554B4
    addi r0, r28, 0x1
    addi r3, r29, 0x1b4
    mulli r4, r0, 0xc
    addi r4, r4, 0x1b4
    add r4, r27, r4
    bl PSVECDistance
    b lbl_801554CC
lbl_801554B4:
    subi r0, r28, 0x1
    addi r3, r29, 0x1b4
    mulli r4, r0, 0xc
    addi r4, r4, 0x1b4
    add r4, r27, r4
    bl PSVECDistance
lbl_801554CC:
    lfs f0, 0x338(r27)
    fmadds f25, f0, f1, f25
lbl_801554D4:
    addi r28, r28, 0x1
    addi r29, r29, 0xc
    cmpwi r28, 0x1e
    blt lbl_8015517C
    psq_l f31, 0x158(r1), 0, 0
    lfd f31, 0x150(r1)
    psq_l f30, 0x148(r1), 0, 0
    lfd f30, 0x140(r1)
    psq_l f29, 0x138(r1), 0, 0
    lfd f29, 0x130(r1)
    psq_l f28, 0x128(r1), 0, 0
    lfd f28, 0x120(r1)
    psq_l f27, 0x118(r1), 0, 0
    lfd f27, 0x110(r1)
    psq_l f26, 0x108(r1), 0, 0
    lfd f26, 0x100(r1)
    psq_l f25, 0xf8(r1), 0, 0
    lfd f25, 0xf0(r1)
    lmw r27, 0xdc(r1)
    lwz r0, 0x164(r1)
    mtlr r0
    addi r1, r1, 0x160
    blr
}

asm void fn_80155530() {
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
    stmw r27, 0x17c(r1)
    mr r27, r3
    bl HSD_CObjGetCurrent
    addi r4, r1, 0xe8
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0xa8
    bl GXGetProjectionv
    addi r3, r1, 0x68
    bl GXGetViewportv
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0x118
    bl PSMTXCopy
    lfs f2, 0x120(r1)
    mr r3, r27
    lfs f1, 0x130(r1)
    addi r4, r1, 0x34
    lfs f0, 0x140(r1)
    addi r5, r1, 0x14
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_80155C0C
    li r3, 0x98
    li r4, 0x0
    li r5, 0x3c
    bl GXBegin
    lfs f29, lbl_8027B2D0(r2)
    mr r29, r27
    lfs f28, 0x50(r1)
    li r28, 0x0
    lfs f26, 0x58(r1)
    lis r30, 0x4330
    lfs f27, 0x54(r1)
    lis r31, 0xcc01
    lfd f30, lbl_8027B2E0(r2)
    lfs f31, lbl_8027B2D8(r2)
lbl_80155600:
    cmpwi r28, 0x0
    bne lbl_8015564C
    addi r0, r28, 0x1
    lfs f0, 0x1b4(r29)
    mulli r3, r0, 0xc
    addi r3, r3, 0x1b4
    add r3, r27, r3
    lfs f1, 0x0(r3)
    fsubs f0, f1, f0
    stfs f0, 0x5c(r1)
    lfs f1, 0x4(r3)
    lfs f0, 0x1b8(r29)
    fsubs f0, f1, f0
    stfs f0, 0x60(r1)
    lfs f1, 0x8(r3)
    lfs f0, 0x1bc(r29)
    fsubs f0, f1, f0
    stfs f0, 0x64(r1)
    b lbl_8015568C
lbl_8015564C:
    subi r0, r28, 0x1
    lfs f1, 0x1b4(r29)
    mulli r3, r0, 0xc
    addi r3, r3, 0x1b4
    add r3, r27, r3
    lfs f0, 0x0(r3)
    fsubs f0, f1, f0
    stfs f0, 0x5c(r1)
    lfs f1, 0x1b8(r29)
    lfs f0, 0x4(r3)
    fsubs f0, f1, f0
    stfs f0, 0x60(r1)
    lfs f1, 0x1bc(r29)
    lfs f0, 0x8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x64(r1)
lbl_8015568C:
    addi r3, r1, 0x5c
    bl PSVECMag
    fcmpu cr0, f29, f1
    beq lbl_801556C8
    lfs f0, lbl_8027B2D4(r2)
    lfs f2, 0x5c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x60(r1)
    lfs f0, 0x64(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x5c(r1)
    stfs f1, 0x60(r1)
    stfs f0, 0x64(r1)
lbl_801556C8:
    xoris r0, r28, 0x8000
    lfs f7, 0x64(r1)
    stw r0, 0x14c(r1)
    mr r3, r27
    lfs f8, 0x5c(r1)
    fmuls f5, f7, f27
    stw r30, 0x148(r1)
    addi r4, r1, 0x44
    lfs f9, 0x60(r1)
    fmuls f4, f8, f26
    lfd f0, 0x148(r1)
    fmuls f6, f9, f28
    lfs f2, 0x124(r1)
    fsubs f3, f0, f30
    lfs f1, 0x134(r1)
    fmsubs f7, f7, f28, f4
    lfs f0, 0x144(r1)
    fdivs f4, f3, f31
    addi r5, r29, 0x1b4
    stfs f7, 0x60(r1)
    addi r6, r1, 0x34
    addi r7, r1, 0x24
    fmsubs f6, f8, f27, f6
    fmsubs f5, f9, f26, f5
    stfs f6, 0x64(r1)
    stfs f5, 0x5c(r1)
    lfs f8, 0x340(r27)
    lfs f3, 0x344(r27)
    fsubs f3, f3, f8
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    fmadds f3, f4, f3, f8
    stfs f0, 0x4c(r1)
    fmuls f2, f5, f3
    fmuls f1, f7, f3
    fmuls f0, f6, f3
    stfs f2, 0x5c(r1)
    stfs f1, 0x60(r1)
    stfs f0, 0x64(r1)
    bl fn_80155A3C
    lfs f1, 0x1b4(r29)
    addi r3, r1, 0xe8
    lfs f0, 0x5c(r1)
    addi r4, r1, 0xa8
    lfs f2, 0x60(r1)
    addi r5, r1, 0x68
    fadds f1, f1, f0
    lfs f0, 0x64(r1)
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stfs f1, 0x44(r1)
    lfs f3, 0x1b8(r29)
    fadds f2, f3, f2
    stfs f2, 0x48(r1)
    lfs f2, 0x1bc(r29)
    fadds f0, f2, f0
    stfs f0, 0x4c(r1)
    stfs f1, -0x8000(r31)
    lfs f0, 0x48(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x4c(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x24(r1)
    lfs f3, 0x30(r1)
    fctiwz f0, f0
    lfs f2, 0x30(r27)
    fmuls f2, f3, f2
    stfd f0, 0x158(r1)
    lwz r0, 0x15c(r1)
    fctiwz f2, f2
    stb r0, -0x8000(r31)
    lfs f0, 0x28(r1)
    stfd f2, 0x150(r1)
    fctiwz f0, f0
    lwz r9, 0x154(r1)
    stfd f0, 0x160(r1)
    lwz r0, 0x164(r1)
    stb r0, -0x8000(r31)
    lfs f0, 0x2c(r1)
    fctiwz f0, f0
    stfd f0, 0x168(r1)
    lwz r0, 0x16c(r1)
    stb r0, -0x8000(r31)
    stb r9, -0x8000(r31)
    lfs f2, 0x48(r1)
    lfs f3, 0x4c(r1)
    bl GXProject
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_80155864
    lfs f2, 0x10(r1)
    lis r3, 0xcc01
    lfs f0, lbl_8027B2EC(r2)
    lfs f1, lbl_8027B2F0(r2)
    fdivs f2, f2, f0
    lfs f0, lbl_8027B2F4(r2)
    stfs f2, -0x8000(r3)
    lfs f2, 0xc(r1)
    fdivs f1, f2, f1
    fsubs f0, f1, f0
    stfs f0, -0x8000(r3)
    b lbl_80155888
lbl_80155864:
    lfs f2, 0x10(r1)
    lis r3, 0xcc01
    lfs f1, lbl_8027B2EC(r2)
    lfs f0, lbl_8027B2F0(r2)
    fdivs f1, f2, f1
    stfs f1, -0x8000(r3)
    lfs f1, 0xc(r1)
    fdivs f0, f1, f0
    stfs f0, -0x8000(r3)
lbl_80155888:
    lfs f1, 0x1b4(r29)
    addi r3, r1, 0xe8
    lfs f0, 0x5c(r1)
    addi r4, r1, 0xa8
    lfs f2, 0x60(r1)
    addi r5, r1, 0x68
    fsubs f1, f1, f0
    lfs f0, 0x64(r1)
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stfs f1, 0x44(r1)
    lfs f3, 0x1b8(r29)
    fsubs f2, f3, f2
    stfs f2, 0x48(r1)
    lfs f2, 0x1bc(r29)
    fsubs f0, f2, f0
    stfs f0, 0x4c(r1)
    stfs f1, -0x8000(r31)
    lfs f0, 0x48(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x4c(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x24(r1)
    lfs f3, 0x30(r1)
    fctiwz f0, f0
    lfs f2, 0x30(r27)
    fmuls f2, f3, f2
    stfd f0, 0x160(r1)
    lwz r0, 0x164(r1)
    fctiwz f2, f2
    stb r0, -0x8000(r31)
    lfs f0, 0x28(r1)
    stfd f2, 0x168(r1)
    fctiwz f0, f0
    lwz r9, 0x16c(r1)
    stfd f0, 0x158(r1)
    lwz r0, 0x15c(r1)
    stb r0, -0x8000(r31)
    lfs f0, 0x2c(r1)
    fctiwz f0, f0
    stfd f0, 0x150(r1)
    lwz r0, 0x154(r1)
    stb r0, -0x8000(r31)
    stb r9, -0x8000(r31)
    lfs f2, 0x48(r1)
    lfs f3, 0x4c(r1)
    bl GXProject
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_80155984
    lfs f2, 0x10(r1)
    lis r3, 0xcc01
    lfs f0, lbl_8027B2EC(r2)
    lfs f1, lbl_8027B2F0(r2)
    fdivs f2, f2, f0
    lfs f0, lbl_8027B2F4(r2)
    stfs f2, -0x8000(r3)
    lfs f2, 0xc(r1)
    fdivs f1, f2, f1
    fsubs f0, f1, f0
    stfs f0, -0x8000(r3)
    b lbl_801559A8
lbl_80155984:
    lfs f2, 0x10(r1)
    lis r3, 0xcc01
    lfs f1, lbl_8027B2EC(r2)
    lfs f0, lbl_8027B2F0(r2)
    fdivs f1, f2, f1
    stfs f1, -0x8000(r3)
    lfs f1, 0xc(r1)
    fdivs f0, f1, f0
    stfs f0, -0x8000(r3)
lbl_801559A8:
    lfs f3, 0x34(r1)
    addi r28, r28, 0x1
    lfs f2, 0x14(r1)
    cmpwi r28, 0x1e
    lfs f1, 0x38(r1)
    addi r29, r29, 0xc
    fadds f5, f3, f2
    lfs f0, 0x18(r1)
    lfs f3, 0x3c(r1)
    fadds f4, f1, f0
    lfs f2, 0x1c(r1)
    lfs f1, 0x40(r1)
    lfs f0, 0x20(r1)
    fadds f2, f3, f2
    stfs f5, 0x34(r1)
    fadds f0, f1, f0
    stfs f4, 0x38(r1)
    stfs f2, 0x3c(r1)
    stfs f0, 0x40(r1)
    blt lbl_80155600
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
    lmw r27, 0x17c(r1)
    lwz r0, 0x1f4(r1)
    mtlr r0
    addi r1, r1, 0x1f0
    blr
}

asm void fn_80155A3C() {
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
    beq lbl_80155BCC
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
    lfs f0, lbl_8027B2D0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80155AD4
    lfs f0, lbl_8027B2D4(r2)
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
lbl_80155AD4:
    lfs f4, lbl_8027B2F8(r2)
    lis r0, 0x4330
    lfs f0, 0x10(r1)
    lfs f3, 0x8(r1)
    fmuls f1, f4, f0
    lfs f0, lbl_8027B2FC(r2)
    lwz r4, lbl_8027703C(r13)
    stw r0, 0x28(r1)
    fmadds f4, f4, f3, f1
    lfd f2, lbl_8027B300(r2)
    lfd f3, lbl_8027B2E0(r2)
    lfs f1, 0x0(r30)
    fmuls f4, f0, f4
    lfs f0, lbl_8027B308(r2)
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
    ble lbl_80155B68
    stfs f0, 0x0(r31)
lbl_80155B68:
    lfs f1, 0x4(r30)
    lfs f0, lbl_8027B308(r2)
    fadds f1, f1, f2
    stfs f1, 0x4(r31)
    lfs f1, 0x4(r31)
    fcmpo cr0, f1, f0
    ble lbl_80155B88
    stfs f0, 0x4(r31)
lbl_80155B88:
    lfs f1, 0x8(r30)
    lfs f0, lbl_8027B308(r2)
    fadds f1, f1, f2
    stfs f1, 0x8(r31)
    lfs f1, 0x8(r31)
    fcmpo cr0, f1, f0
    ble lbl_80155BA8
    stfs f0, 0x8(r31)
lbl_80155BA8:
    lfs f1, 0xc(r30)
    lfs f0, lbl_8027B308(r2)
    fadds f1, f1, f2
    stfs f1, 0xc(r31)
    lfs f1, 0xc(r31)
    fcmpo cr0, f1, f0
    ble lbl_80155BF4
    stfs f0, 0xc(r31)
    b lbl_80155BF4
lbl_80155BCC:
    lfs f0, 0x0(r30)
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r30)
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r30)
    stfs f0, 0x8(r31)
    lfs f1, 0xc(r30)
    lfs f0, 0x30(r3)
    fmuls f0, f1, f0
    stfs f0, 0xc(r31)
lbl_80155BF4:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80155C0C() {
    nofralloc
    stwu r1, -0x90(r1)
    lis r6, 0x4330
    lfd f0, lbl_8027B310(r2)
    lis r7, 0x8889
    lwz r0, 0x354(r3)
    stw r6, 0x8(r1)
    srwi r0, r0, 24
    lfd f3, lbl_8027B2E0(r2)
    stw r0, 0xc(r1)
    subi r0, r7, 0x7777
    lfd f1, 0x8(r1)
    stw r6, 0x10(r1)
    fsubs f1, f1, f0
    stw r6, 0x18(r1)
    stfs f1, 0x0(r4)
    lwz r7, 0x354(r3)
    stw r6, 0x20(r1)
    extrwi r7, r7, 8, 8
    stw r7, 0x14(r1)
    lfd f1, 0x10(r1)
    stw r6, 0x28(r1)
    fsubs f1, f1, f0
    stw r6, 0x38(r1)
    stfs f1, 0x4(r4)
    lwz r7, 0x354(r3)
    stw r6, 0x40(r1)
    extrwi r7, r7, 8, 16
    stw r7, 0x1c(r1)
    lfd f1, 0x18(r1)
    stw r6, 0x50(r1)
    fsubs f1, f1, f0
    stw r6, 0x58(r1)
    stfs f1, 0x8(r4)
    lwz r7, 0x354(r3)
    stw r6, 0x68(r1)
    clrlwi r7, r7, 24
    stw r7, 0x24(r1)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f0
    stfs f1, 0xc(r4)
    lwz r7, 0x358(r3)
    lfs f1, 0x0(r4)
    srwi r7, r7, 24
    stw r7, 0x2c(r1)
    lfd f2, 0x28(r1)
    fsubs f2, f2, f0
    fsubs f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x30(r1)
    lwz r7, 0x34(r1)
    mulhw r8, r0, r7
    add r7, r8, r7
    srawi r7, r7, 4
    srwi r8, r7, 31
    add r7, r7, r8
    xoris r7, r7, 0x8000
    stw r7, 0x3c(r1)
    lfd f1, 0x38(r1)
    fsubs f1, f1, f3
    stfs f1, 0x0(r5)
    lwz r7, 0x358(r3)
    lfs f1, 0x4(r4)
    extrwi r7, r7, 8, 8
    stw r7, 0x44(r1)
    lfd f2, 0x40(r1)
    fsubs f2, f2, f0
    fsubs f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x48(r1)
    lwz r7, 0x4c(r1)
    mulhw r8, r0, r7
    add r7, r8, r7
    srawi r7, r7, 4
    srwi r8, r7, 31
    add r7, r7, r8
    xoris r7, r7, 0x8000
    stw r7, 0x54(r1)
    lfd f1, 0x50(r1)
    fsubs f1, f1, f3
    stfs f1, 0x4(r5)
    lwz r7, 0x358(r3)
    lfs f1, 0x8(r4)
    extrwi r7, r7, 8, 16
    stw r7, 0x5c(r1)
    lfd f2, 0x58(r1)
    fsubs f2, f2, f0
    fsubs f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x60(r1)
    lwz r7, 0x64(r1)
    mulhw r8, r0, r7
    add r7, r8, r7
    srawi r7, r7, 4
    srwi r8, r7, 31
    add r7, r7, r8
    xoris r7, r7, 0x8000
    stw r7, 0x6c(r1)
    lfd f1, 0x68(r1)
    fsubs f1, f1, f3
    stfs f1, 0x8(r5)
    lwz r3, 0x358(r3)
    stw r6, 0x70(r1)
    clrlwi r3, r3, 24
    lfs f1, 0xc(r4)
    stw r3, 0x74(r1)
    lfd f2, 0x70(r1)
    stw r6, 0x80(r1)
    fsubs f0, f2, f0
    fsubs f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r3, 0x7c(r1)
    mulhw r0, r0, r3
    add r0, r0, r3
    srawi r0, r0, 4
    srwi r3, r0, 31
    add r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0x84(r1)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f3
    stfs f0, 0xc(r5)
    addi r1, r1, 0x90
    blr
}

asm void fn_80155DFC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    lwz r31, 0x2c(r3)
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_80156088
    lwz r6, 0x0(r31)
    rlwinm. r0, r6, 0, 8, 8
    beq lbl_80155E60
    lwz r5, 0xc(r31)
    cmplwi r5, 0x0
    beq lbl_80155E60
    lis r3, 0x8
    lwz r4, 0x130(r5)
    addi r0, r3, 0x2
    and. r0, r4, r0
    bne lbl_80156088
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_80156088
    lwz r0, 0x868(r5)
    cmpwi r0, 0x0
    bgt lbl_80156088
lbl_80155E60:
    rlwinm. r0, r6, 0, 7, 7
    beq lbl_80155EAC
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_80155EAC
    bl fn_8004F570
    cmplwi r3, 0x0
    beq lbl_80155EAC
    lis r4, 0x8
    lwz r5, 0x130(r3)
    addi r0, r4, 0x2
    and. r0, r5, r0
    bne lbl_80156088
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_80156088
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bgt lbl_80156088
lbl_80155EAC:
    lwz r3, 0x0(r31)
    li r4, 0x9
    bl fn_80147F94
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80155F78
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
    bl fn_80155530
    b lbl_80156078
lbl_80155F78:
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_80156024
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
    bl fn_801550BC
    b lbl_80156078
lbl_80156024:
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
    bl fn_80154CD0
lbl_80156078:
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_80156088:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8015609C() {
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
    stfd f24, 0x90(r1)
    psq_st f24, 0x98(r1), 0, 0
    stfd f23, 0x80(r1)
    psq_st f23, 0x88(r1), 0, 0
    stfd f22, 0x70(r1)
    psq_st f22, 0x78(r1), 0, 0
    stw r31, 0x6c(r1)
    mr r31, r3
    addi r5, r1, 0x50
    lwz r3, 0x1c(r3)
    addi r4, r31, 0x320
    bl PSMTXMultVec
    lwz r3, 0x20(r31)
    addi r4, r31, 0x32c
    addi r5, r1, 0x44
    bl PSMTXMultVec
    addi r3, r1, 0x50
    addi r4, r1, 0x44
    bl PSVECDistance
    stfs f1, 0x348(r31)
    li r0, 0x1d
    addi r4, r31, 0x15c
    li r5, 0x1d
    lfs f0, 0x34(r31)
    stfs f0, 0x38(r1)
    lfs f0, 0x38(r31)
    stfs f0, 0x3c(r1)
    lfs f0, 0x3c(r31)
    stfs f0, 0x40(r1)
    mtctr r0
lbl_80156158:
    lwz r3, 0x350(r31)
    subi r0, r3, 0x1
    cmpw r5, r0
    bgt lbl_80156194
    subi r0, r5, 0x1
    mulli r3, r0, 0xc
    addi r3, r3, 0x34
    add r3, r31, r3
    lfs f0, 0x0(r3)
    stfs f0, 0x34(r4)
    lfs f0, 0x4(r3)
    stfs f0, 0x38(r4)
    lfs f0, 0x8(r3)
    stfs f0, 0x3c(r4)
    b lbl_801561B8
lbl_80156194:
    mulli r3, r0, 0xc
    addi r3, r3, 0x34
    add r3, r31, r3
    lfs f0, 0x0(r3)
    stfs f0, 0x34(r4)
    lfs f0, 0x4(r3)
    stfs f0, 0x38(r4)
    lfs f0, 0x8(r3)
    stfs f0, 0x3c(r4)
lbl_801561B8:
    subi r4, r4, 0xc
    subi r5, r5, 0x1
    bdnz lbl_80156158
    lfs f2, 0x44(r1)
    li r3, 0x0
    lfs f0, 0x50(r1)
    lfs f1, lbl_8027B318(r2)
    fsubs f0, f0, f2
    lfs f3, lbl_8027B31C(r2)
    fmadds f0, f1, f0, f2
    stfs f0, 0x34(r31)
    lfs f2, 0x48(r1)
    lfs f0, 0x54(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x38(r31)
    lfs f2, 0x4c(r1)
    lfs f0, 0x58(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x3c(r31)
    lfs f2, 0x34c(r31)
    lfs f1, 0x348(r31)
    lfs f0, 0x38(r31)
    fmuls f1, f2, f1
    fnmsubs f0, f3, f1, f0
    stfs f0, 0x38(r31)
    bl fn_80062090
    lfs f0, 0x38(r31)
    fcmpo cr0, f0, f1
    bge lbl_80156240
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x38(r31)
lbl_80156240:
    addi r3, r31, 0x34
    addi r4, r1, 0x38
    bl PSVECDistance
    lfd f0, lbl_8027B320(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80156358
    li r0, 0x4
    addi r3, r31, 0xc
    li r4, 0x1
    mtctr r0
lbl_8015626C:
    lfs f0, 0x34(r31)
    addi r4, r4, 0x7
    stfs f0, 0x34(r3)
    lfs f0, 0x38(r31)
    stfs f0, 0x38(r3)
    lfs f0, 0x3c(r31)
    stfs f0, 0x3c(r3)
    lfs f0, 0x34(r31)
    stfs f0, 0x40(r3)
    lfs f0, 0x38(r31)
    stfs f0, 0x44(r3)
    lfs f0, 0x3c(r31)
    stfs f0, 0x48(r3)
    lfs f0, 0x34(r31)
    stfs f0, 0x4c(r3)
    lfs f0, 0x38(r31)
    stfs f0, 0x50(r3)
    lfs f0, 0x3c(r31)
    stfs f0, 0x54(r3)
    lfs f0, 0x34(r31)
    stfs f0, 0x58(r3)
    lfs f0, 0x38(r31)
    stfs f0, 0x5c(r3)
    lfs f0, 0x3c(r31)
    stfs f0, 0x60(r3)
    lfs f0, 0x34(r31)
    stfs f0, 0x64(r3)
    lfs f0, 0x38(r31)
    stfs f0, 0x68(r3)
    lfs f0, 0x3c(r31)
    stfs f0, 0x6c(r3)
    lfs f0, 0x34(r31)
    stfs f0, 0x70(r3)
    lfs f0, 0x38(r31)
    stfs f0, 0x74(r3)
    lfs f0, 0x3c(r31)
    stfs f0, 0x78(r3)
    lfs f0, 0x34(r31)
    stfs f0, 0x7c(r3)
    lfs f0, 0x38(r31)
    stfs f0, 0x80(r3)
    lfs f0, 0x3c(r31)
    stfs f0, 0x84(r3)
    addi r3, r3, 0x54
    bdnz lbl_8015626C
    mulli r3, r4, 0xc
    subfic r0, r4, 0x1e
    add r3, r31, r3
    mtctr r0
    cmpwi r4, 0x1e
    bge lbl_80156358
lbl_80156338:
    lfs f0, 0x34(r31)
    stfs f0, 0x34(r3)
    lfs f0, 0x38(r31)
    stfs f0, 0x38(r3)
    lfs f0, 0x3c(r31)
    stfs f0, 0x3c(r3)
    addi r3, r3, 0xc
    bdnz lbl_80156338
lbl_80156358:
    lwz r6, 0x0(r31)
    rlwinm. r0, r6, 0, 8, 8
    beq lbl_8015646C
    lwz r5, 0xc(r31)
    cmplwi r5, 0x0
    beq lbl_8015646C
    lis r3, 0x8
    lwz r4, 0x130(r5)
    addi r0, r3, 0x2
    and. r0, r4, r0
    bne lbl_80156390
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    bne lbl_8015646C
lbl_80156390:
    li r0, 0xf
    mr r4, r31
    lfd f3, lbl_8027B2E0(r2)
    li r5, 0x0
    lfs f1, lbl_8027B2D8(r2)
    lis r3, 0x4330
    mtctr r0
lbl_801563AC:
    addi r0, r5, 0x1
    stw r3, 0x60(r1)
    xoris r0, r0, 0x8000
    lfs f4, 0x44(r1)
    stw r0, 0x64(r1)
    addi r0, r5, 0x2
    lfs f0, 0x50(r1)
    xoris r0, r0, 0x8000
    lfd f2, 0x60(r1)
    addi r5, r5, 0x2
    fsubs f0, f0, f4
    fsubs f2, f2, f3
    stw r0, 0x64(r1)
    stw r3, 0x60(r1)
    fdivs f5, f2, f1
    lfd f2, 0x60(r1)
    fmadds f0, f5, f0, f4
    fsubs f2, f2, f3
    stfs f0, 0x1b4(r4)
    lfs f4, 0x48(r1)
    lfs f0, 0x54(r1)
    fsubs f0, f0, f4
    fmadds f0, f5, f0, f4
    stfs f0, 0x1b8(r4)
    lfs f4, 0x4c(r1)
    lfs f0, 0x58(r1)
    fsubs f0, f0, f4
    fmadds f0, f5, f0, f4
    fdivs f5, f2, f1
    stfs f0, 0x1bc(r4)
    lfs f4, 0x44(r1)
    lfs f0, 0x50(r1)
    fsubs f0, f0, f4
    fmadds f0, f5, f0, f4
    stfs f0, 0x1c0(r4)
    lfs f4, 0x48(r1)
    lfs f0, 0x54(r1)
    fsubs f0, f0, f4
    fmadds f0, f5, f0, f4
    stfs f0, 0x1c4(r4)
    lfs f4, 0x4c(r1)
    lfs f0, 0x58(r1)
    fsubs f0, f0, f4
    fmadds f0, f5, f0, f4
    stfs f0, 0x1c8(r4)
    addi r4, r4, 0x18
    bdnz lbl_801563AC
    b lbl_8015671C
lbl_8015646C:
    rlwinm. r0, r6, 0, 6, 6
    beq lbl_801564D4
    lwz r3, 0x350(r31)
    lfs f2, 0x34(r31)
    subi r0, r3, 0x1
    lfs f6, 0x38(r31)
    mulli r3, r0, 0xc
    lfs f4, 0x3c(r31)
    addi r3, r3, 0x34
    add r3, r31, r3
    lfs f0, 0x0(r3)
    lfs f1, 0x4(r3)
    fsubs f7, f2, f0
    lfs f0, 0x8(r3)
    fsubs f5, f6, f1
    fsubs f3, f4, f0
    fadds f2, f2, f7
    stfs f7, 0x2c(r1)
    fadds f1, f6, f5
    stfs f5, 0x30(r1)
    fadds f0, f4, f3
    stfs f3, 0x34(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    b lbl_80156500
lbl_801564D4:
    lwz r3, 0x350(r31)
    subi r0, r3, 0x1
    mulli r3, r0, 0xc
    addi r3, r3, 0x34
    add r3, r31, r3
    lfs f2, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x8(r3)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
lbl_80156500:
    lfs f27, lbl_8027B31C(r2)
    mr r5, r31
    lfd f28, lbl_8027B2E0(r2)
    li r7, 0x0
    lfs f29, lbl_8027B2D4(r2)
    lis r3, 0x4330
    lfs f30, lbl_8027B318(r2)
lbl_8015651C:
    cmpwi r7, 0x1
    beq lbl_80156580
    bge lbl_80156534
    cmpwi r7, 0x0
    bge lbl_80156540
    b lbl_80156608
lbl_80156534:
    cmpwi r7, 0x3
    bge lbl_80156608
    b lbl_801565CC
lbl_80156540:
    lfs f5, 0x50(r1)
    lfs f4, 0x54(r1)
    lfs f3, 0x58(r1)
    lfs f2, 0x2c(r1)
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80156608
lbl_80156580:
    lfs f8, 0x50(r1)
    lfs f7, 0x54(r1)
    lfs f6, 0x58(r1)
    lfs f5, 0x2c(r1)
    lfs f4, 0x30(r1)
    lfs f3, 0x34(r1)
    lfs f2, 0x44(r1)
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    stfs f8, 0x20(r1)
    stfs f7, 0x24(r1)
    stfs f6, 0x28(r1)
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80156608
lbl_801565CC:
    lfs f2, 0x44(r1)
    lfs f1, 0x48(r1)
    lfs f0, 0x4c(r1)
    lfs f5, 0x2c(r1)
    lfs f4, 0x30(r1)
    lfs f3, 0x34(r1)
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_80156608:
    li r0, 0x5
    mr r4, r5
    lfs f13, 0x8(r1)
    li r6, 0x0
    lfs f12, 0x20(r1)
    lfs f11, 0x14(r1)
    lfs f9, 0xc(r1)
    lfs f8, 0x24(r1)
    lfs f7, 0x18(r1)
    lfs f4, 0x10(r1)
    lfs f3, 0x28(r1)
    lfs f2, 0x1c(r1)
    mtctr r0
lbl_8015663C:
    xoris r0, r6, 0x8000
    stw r3, 0x60(r1)
    addi r6, r6, 0x1
    addi r5, r5, 0x18
    stw r0, 0x64(r1)
    xoris r0, r6, 0x8000
    addi r6, r6, 0x1
    lfd f0, 0x60(r1)
    fsubs f0, f0, f28
    stw r0, 0x64(r1)
    stw r3, 0x60(r1)
    fmuls f25, f27, f0
    lfd f0, 0x60(r1)
    fsubs f26, f29, f25
    fmuls f31, f30, f25
    fsubs f0, f0, f28
    fmadds f23, f26, f25, f30
    fmuls f6, f30, f26
    fmuls f22, f31, f25
    fmuls f25, f27, f0
    fmuls f24, f6, f26
    fmuls f10, f11, f23
    fmuls f6, f7, f23
    fmuls f1, f2, f23
    fsubs f26, f29, f25
    fmadds f5, f8, f24, f6
    fmadds f0, f3, f24, f1
    fmadds f10, f12, f24, f10
    fmuls f6, f30, f26
    fmadds f23, f26, f25, f30
    fmadds f1, f13, f22, f10
    fmuls f24, f6, f26
    fmuls f10, f11, f23
    stfs f1, 0x1b4(r4)
    fmadds f5, f9, f22, f5
    fmuls f31, f30, f25
    fmadds f0, f4, f22, f0
    stfs f5, 0x1b8(r4)
    fmuls f6, f7, f23
    fmuls f1, f2, f23
    stfs f0, 0x1bc(r4)
    fmuls f22, f31, f25
    fmadds f5, f8, f24, f6
    fmadds f0, f3, f24, f1
    fmadds f10, f12, f24, f10
    fmadds f5, f9, f22, f5
    fmadds f0, f4, f22, f0
    fmadds f1, f13, f22, f10
    stfs f1, 0x1c0(r4)
    stfs f5, 0x1c4(r4)
    stfs f0, 0x1c8(r4)
    addi r4, r4, 0x18
    bdnz lbl_8015663C
    addi r7, r7, 0x1
    cmpwi r7, 0x3
    blt lbl_8015651C
lbl_8015671C:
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
    psq_l f24, 0x98(r1), 0, 0
    lfd f24, 0x90(r1)
    psq_l f23, 0x88(r1), 0, 0
    lfd f23, 0x80(r1)
    psq_l f22, 0x78(r1), 0, 0
    lfd f22, 0x70(r1)
    lwz r0, 0x114(r1)
    lwz r31, 0x6c(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm void fn_80156780() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    beq lbl_80156890
    clrlwi. r0, r4, 31
    beq lbl_801567B4
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80156BC8
lbl_801567B4:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80156888
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r6, 0x58(r3)
    cmpwi r6, 0x3e9
    bne lbl_801567F0
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_801567F0
    li r0, 0xf1
    stw r0, 0x4(r31)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80156BC8
lbl_801567F0:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_80156888
    lis r4, lbl_8022342C@ha
    lwz r3, 0x4(r3)
    addi r5, r4, lbl_8022342C@l
    lwz r4, 0x54(r5)
    addi r0, r3, 0x3e8
    cmpw r4, r0
    bne lbl_80156888
    lwz r0, 0x28(r31)
    cmplw r6, r0
    bne lbl_80156888
    lwz r0, 0x60(r5)
    cmpwi r0, 0x0
    bne lbl_80156864
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_80156858
    bge lbl_8015687C
    cmpwi r0, 0x0
    bge lbl_8015684C
    b lbl_8015687C
lbl_8015684C:
    li r0, 0xf1
    stw r0, 0x4(r31)
    b lbl_8015687C
lbl_80156858:
    li r0, 0xef
    stw r0, 0x4(r31)
    b lbl_8015687C
lbl_80156864:
    sth r0, 0x26(r31)
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    bne lbl_8015687C
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_8015687C:
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80156BC8
lbl_80156888:
    li r3, 0x0
    b lbl_80156BC8
lbl_80156890:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf1
    beq lbl_801568C8
    lwz r3, 0xc(r31)
    mr r4, r31
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_801568B8
    li r0, 0xef
    stw r0, 0x4(r31)
lbl_801568B8:
    cmpwi r3, 0x2
    bne lbl_801568C8
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_801568C8:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xef
    beq lbl_80156B14
    bge lbl_801568F0
    cmpwi r0, 0x1
    beq lbl_80156AC0
    bge lbl_80156BC4
    cmpwi r0, 0x0
    bge lbl_80156900
    b lbl_80156BC4
lbl_801568F0:
    cmpwi r0, 0xf1
    beq lbl_80156BB4
    bge lbl_80156BC4
    b lbl_80156B2C
lbl_80156900:
    lwz r3, 0x1c(r31)
    li r0, 0x5
    lwz r4, 0x20(r31)
    addi r5, r31, 0xc
    lfs f8, 0xc(r3)
    li r6, 0x1
    lfs f5, 0xc(r4)
    lfs f7, 0x1c(r3)
    lfs f4, 0x1c(r4)
    fsubs f0, f8, f5
    lfs f6, 0x2c(r3)
    lfs f3, 0x2c(r4)
    fsubs f2, f7, f4
    lfs f1, lbl_8027B318(r2)
    stfs f0, 0x34(r31)
    fsubs f0, f6, f3
    stfs f2, 0x38(r31)
    stfs f0, 0x3c(r31)
    lfs f0, 0x34(r31)
    stfs f8, 0x14(r1)
    fmuls f0, f0, f1
    stfs f7, 0x18(r1)
    stfs f0, 0x34(r31)
    lfs f0, 0x38(r31)
    stfs f6, 0x1c(r1)
    fmuls f0, f0, f1
    stfs f5, 0x8(r1)
    stfs f0, 0x38(r31)
    lfs f0, 0x3c(r31)
    stfs f4, 0xc(r1)
    fmuls f0, f0, f1
    stfs f3, 0x10(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0x34(r31)
    fsubs f0, f8, f0
    stfs f0, 0x34(r31)
    lfs f0, 0x38(r31)
    fsubs f0, f7, f0
    stfs f0, 0x38(r31)
    lfs f0, 0x3c(r31)
    fsubs f0, f6, f0
    stfs f0, 0x3c(r31)
    mtctr r0
lbl_801569AC:
    lfs f0, 0x34(r31)
    addi r6, r6, 0x6
    stfs f0, 0x34(r5)
    lfs f0, 0x38(r31)
    stfs f0, 0x38(r5)
    lfs f0, 0x3c(r31)
    stfs f0, 0x3c(r5)
    lfs f0, 0x34(r31)
    stfs f0, 0x40(r5)
    lfs f0, 0x38(r31)
    stfs f0, 0x44(r5)
    lfs f0, 0x3c(r31)
    stfs f0, 0x48(r5)
    lfs f0, 0x34(r31)
    stfs f0, 0x4c(r5)
    lfs f0, 0x38(r31)
    stfs f0, 0x50(r5)
    lfs f0, 0x3c(r31)
    stfs f0, 0x54(r5)
    lfs f0, 0x34(r31)
    stfs f0, 0x58(r5)
    lfs f0, 0x38(r31)
    stfs f0, 0x5c(r5)
    lfs f0, 0x3c(r31)
    stfs f0, 0x60(r5)
    lfs f0, 0x34(r31)
    stfs f0, 0x64(r5)
    lfs f0, 0x38(r31)
    stfs f0, 0x68(r5)
    lfs f0, 0x3c(r31)
    stfs f0, 0x6c(r5)
    lfs f0, 0x34(r31)
    stfs f0, 0x70(r5)
    lfs f0, 0x38(r31)
    stfs f0, 0x74(r5)
    lfs f0, 0x3c(r31)
    stfs f0, 0x78(r5)
    addi r5, r5, 0x48
    bdnz lbl_801569AC
    mulli r3, r6, 0xc
    subfic r0, r6, 0x20
    add r3, r31, r3
    mtctr r0
    cmpwi r6, 0x20
    bge lbl_80156A80
lbl_80156A60:
    lfs f0, 0x34(r31)
    stfs f0, 0x34(r3)
    lfs f0, 0x38(r31)
    stfs f0, 0x38(r3)
    lfs f0, 0x3c(r31)
    stfs f0, 0x3c(r3)
    addi r3, r3, 0xc
    bdnz lbl_80156A60
lbl_80156A80:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80156A98
    li r3, 0x0
    b lbl_80156BC8
lbl_80156A98:
    lha r3, 0x24(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x24(r31)
    bgt lbl_80156AB4
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_80156AB4:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_80156BC4
lbl_80156AC0:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80156AD8
    li r3, 0x0
    b lbl_80156BC8
lbl_80156AD8:
    mr r3, r31
    bl fn_8015609C
    lha r3, 0x26(r31)
    cmpwi r3, -0x1
    ble lbl_80156AF4
    subi r0, r3, 0x1
    sth r0, 0x26(r31)
lbl_80156AF4:
    lha r0, 0x26(r31)
    cmpwi r0, 0x0
    bne lbl_80156B08
    li r0, 0xef
    stw r0, 0x4(r31)
lbl_80156B08:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_80156BC4
lbl_80156B14:
    li r3, 0xf0
    li r0, 0x0
    stw r3, 0x4(r31)
    lwz r3, 0x2c(r31)
    sth r3, 0x26(r31)
    stw r0, 0x28(r31)
lbl_80156B2C:
    mr r3, r31
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80156B44
    li r3, 0x0
    b lbl_80156BC8
lbl_80156B44:
    mr r3, r31
    bl fn_8015609C
    lha r4, 0x26(r31)
    lis r3, 0x4330
    lwz r0, 0x2c(r31)
    xoris r4, r4, 0x8000
    stw r3, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027B2E0(r2)
    stw r4, 0x24(r1)
    lfd f0, 0x20(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x30(r31)
    lha r3, 0x26(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x26(r31)
    bge lbl_80156BA8
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_80156BA8:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    beq lbl_80156BC4
lbl_80156BB4:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    stw r0, 0x4(r31)
lbl_80156BC4:
    li r3, 0x0
lbl_80156BC8:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void call_zz_80014968_8() {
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

#else
/* RKO (14/10/26 19:11) — T5.64: C del port de code_8014fdf0.c, escrito desde el asm: creadores de efectos de personaje
 * con el esquema de code_8014cb78.c (una tarea de un pool de tareas, fn_80014F24, y un GObj de dibujo que la lleva como
 * datos de usuario, tipo 0x70, con un liberador) y sus tareas. La tarea muere solo a través de su GObj (fn_801D7E68 en
 * 0xF1), y el liberador la devuelve a su pool: por eso cada creador va con su tarea y su liberador. Los dibujos
 * (fn_80151500, fn_80153BD8…) siguen en stub: no se dibuja nada, pero el efecto vive y acaba como en la consola. */
#include "game/gobj.h"
#include "game/tsk.h"
#include "game/slib.h"
#include "guest/ppcfp.h"
#include "guest/ppcint.h"
#include <string.h>

/* -Warray-bounds de GCC en las cadenas DP() que pueden ser NULL (enlaces, anillos, personaje): falso positivo (ver
 * docs/f5_workflow.md, T5.32) */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"

#define W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)
/* copias lfs/stfs sin aritmética: palabra a palabra (exactas también con NaN y desnormales) */
#define CPY32(d, od, s, os) (W32(d, od) = W32(s, os))

extern u8 lbl_8022342C[];          /* GameState: +0x54 personaje + 0x3E8, +0x58 id de evento, +0x60 parámetro */

void* fn_80014F24(int prio, void* fn, void* pool);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
s32 fn_80148418(void);
s32 fn_80148434(void* chr, void* t);

/* RKO (14/10/26 19:11) — T5.64: el efecto de fn_80151A70 (lo crea fn_800E8374, manejador 0xE de lbl_80212BB0, 0x2A/01
 * de la VM, con un descriptor del script). T (0x80 B del pool lbl_80277350): +0x0 flags (los del descriptor | 0x800),
 * +0x4 estado, +0x8 GObj, +0xC centinela de una lista vacía, +0x18 personaje, +0x1C 0, +0x20 frames de la fase 0 (s16),
 * +0x24 frames transcurridos, +0x28 cuenta atrás (s16; -1 = sin fin), +0x2C id de evento, +0x30 duración, +0x34 frames
 * del desvanecido, +0x38 alfa (1.0), +0x3C..+0x48 cuatro ángulos y +0x4C..+0x58 sus velocidades, +0x5C..+0x78 floats
 * del descriptor y +0x7C su última palabra. Descriptor: +0x0 flags (0x10000: prioridad de dibujo 0xFF), +0x4 prioridad
 * de la tarea, +0x8, +0xC, +0x10 (< 0: sin fin), +0x14, +0x18..+0x44 floats, +0x48 palabra, +0x4C id de evento. */
extern gu32 lbl_80277350;          /* pool de tareas de fn_80151A70 (2 × 0x80 B) */
extern const gf32 lbl_8027B258;    /* -2π */
extern const gf32 lbl_8027B25C;    /* 2π */
extern const gf32 lbl_8027B260;    /* 1.0 */
extern const gf32 lbl_8027B264;    /* 0.0 */

void fn_80151500(void* gobj, int pass);
void fn_80151600(void* tp);
s32 fn_80151714(void* data, u32 msg);
void call_zz_80014968_6(void* data);
void* fn_80151A70(void* chr, void* desc);

/* los cuatro ángulos de T (+0x3C..+0x48): primero las cuatro sumas y después los ajustes, como el asm */
void fn_80151600(void* tp) {
    u8* t = (u8*)tp;
    u32 o;

    for (o = 0x3C; o <= 0x48; o += 4) F32(t, o) = PPC_FADDS(F32(t, o), F32(t, o + 0x10));
    for (o = 0x3C; o <= 0x48; o += 4) {
        if (F32(t, o) < lbl_8027B258.v) F32(t, o) = PPC_FADDS(F32(t, o), lbl_8027B25C.v);
        if (F32(t, o) > lbl_8027B25C.v) F32(t, o) = PPC_FSUBS(F32(t, o), lbl_8027B25C.v);
    }
}

/* tarea de fn_80151A70. Mensajes: 1 → 0xF1 (devuelve 1); 0x800: con el evento 0x3E9, 0xF1 (recibido); si no, solo si
 * va a este personaje (GameState +0x54 = +0x4 del personaje + 0x3E8, con signo) con este id (+0x58 = T+0x2C, sin signo):
 * con +0x60 = 0, estado 1 → 0xEF y 0 → 0xF1; con +0x60 ≠ 0, cuenta atrás = +0x60 y 0xF0 vuelve a 1; recibido → 1. Otros
 * mensajes → 0. Sin mensaje (salvo en 0xF1): fn_80148434 da 1 → 0xEF y 2 → 0xF1. Pasos (en pausa, fn_80148418, no
 * avanzan en 0, 1 ni 0xF0): 0 → cuenta T+0x20 y, al llegar a 0, pasa a 1 en el mismo frame; 1 → ángulos, alfa =
 * transcurridos/duración (1.0 sin duración; sin pasar de 1.0), cuenta atrás hasta 0 → 0xEF y transcurridos + 1;
 * 0xEF → 0xF0 con la cuenta del desvanecido y el evento a 0; 0xF0 → ángulos, alfa = cuenta/desvanecido y, al pasar de
 * 0, 0xF1; 0xF1 → borrar el GObj (el liberador libera T) y -1. Sin mensaje devuelve siempre 0. */
s32 fn_80151714(void* data, u32 msg) {
    u8* t = (u8*)data;
    s32 r;

    if (msg != 0) {
        if (msg & 1) {
            S32(t, 0x4) = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            u32 ev = W32(lbl_8022342C, 0x58);

            if ((s32)ev == 0x3E9) {
                S32(t, 0x4) = 0xF1;
                TskReciveMsg();
                return 1;
            }
            if (W32(t, 0x18) != 0 && S32(lbl_8022342C, 0x54) == (s32)(W32(DP(u8, W32(t, 0x18)), 0x4) + 0x3E8) &&
                ev == W32(t, 0x2C)) {
                r = S32(lbl_8022342C, 0x60);
                if (r == 0) {
                    s32 s = S32(t, 0x4);

                    if (s == 1) {
                        S32(t, 0x4) = 0xEF;
                    } else if (s == 0) {
                        S32(t, 0x4) = 0xF1;
                    }
                } else {
                    S16(t, 0x28) = (s16)r;
                    if (S32(t, 0x4) == 0xF0) S32(t, 0x4) = 1;
                }
                TskReciveMsg();
                return 1;
            }
        }
        return 0;
    }
    if (S32(t, 0x4) != 0xF1) {
        r = fn_80148434(DP(void, W32(t, 0x18)), t);
        if (r == 1) S32(t, 0x4) = 0xEF;
        if (r == 2) S32(t, 0x4) = 0xF1;
    }
    switch (S32(t, 0x4)) {
    case 0:
        if (fn_80148418() != 0) return 0;
        r = S16(t, 0x20) - 1;
        S16(t, 0x20) = (s16)r;
        if ((s16)r <= 0) S32(t, 0x4) = 1;
        if (S32(t, 0x4) == 0) break;
        /* fallthrough */
    case 1:
        if (fn_80148418() != 0) return 0;
        fn_80151600(t);
        if (S32(t, 0x30) > 0) {
            F32(t, 0x38) = PPC_FDIVS((f32)W32(t, 0x24), (f32)S32(t, 0x30));
        } else {
            F32(t, 0x38) = lbl_8027B260.v;
        }
        if (F32(t, 0x38) > lbl_8027B260.v) F32(t, 0x38) = lbl_8027B260.v;
        r = S16(t, 0x28);
        if (r > -1) S16(t, 0x28) = (s16)(r - 1);
        if (S16(t, 0x28) == 0) S32(t, 0x4) = 0xEF;
        W32(t, 0x24) = W32(t, 0x24) + 1;
        if (S32(t, 0x4) == 1) break;
        /* fallthrough */
    case 0xEF:
        S32(t, 0x4) = 0xF0;
        S16(t, 0x28) = (s16)W32(t, 0x34);
        W32(t, 0x2C) = 0;
        /* fallthrough */
    case 0xF0:
        if (fn_80148418() != 0) return 0;
        fn_80151600(t);
        F32(t, 0x38) = PPC_FDIVS((f32)S16(t, 0x28), (f32)S32(t, 0x34));
        r = S16(t, 0x28) - 1;
        S16(t, 0x28) = (s16)r;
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

/* liberador de los datos de usuario del GObj de fn_80151A70: la propia tarea */
void call_zz_80014968_6(void* data) {
    TskFree(data);
}

/* crear el efecto: tarea T (fn_80151714, prioridad = descriptor +0x4) del pool lbl_80277350 (NULL si no queda), GObj
 * 0x4000 (p_link 0) con el dibujo fn_80151500 (gx_link 0xA; prioridad 0xFF con el flag 0x10000 del descriptor, si no 0)
 * y T como datos con el liberador call_zz_80014968_6; T a 0 y su cabecera (ver arriba). Devuelve T. */
void* fn_80151A70(void* chr, void* desc) {
    u8* d = (u8*)desc;
    u8* t;
    HSD_GObj* g;
    u32 o;

    t = (u8*)fn_80014F24((int)W32(d, 0x4), GFNP(fn_80151714), DP(void, lbl_80277350.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x4000, 0, 0);
    if (W32(d, 0x0) & 0x10000) {
        fn_801D8520(g, GFNP(fn_80151500), 0xA, 0xFF);
    } else {
        fn_801D8520(g, GFNP(fn_80151500), 0xA, 0);
    }
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_6), t);
    memset(t, 0, 0x80);
    W32(t, 0xC) = 1;
    W32(t, 0x10) = GADDR(t) + 0xC;
    W32(t, 0x14) = GADDR(t) + 0xC;
    W32(t, 0x8) = GADDR(g);
    if (chr != NULL) W32(t, 0x18) = GADDR(chr);
    W32(t, 0x0) = W32(d, 0x0) | 0x800;
    F32(t, 0x38) = lbl_8027B260.v;
    S16(t, 0x20) = (s16)W32(d, 0x8);
    if (S32(d, 0x10) >= 0) {
        S16(t, 0x28) = (s16)(W32(d, 0x10) + W32(d, 0xC));
    } else {
        S16(t, 0x28) = -1;
    }
    W32(t, 0x30) = W32(d, 0xC);
    W32(t, 0x34) = W32(d, 0x14);
    W32(t, 0x2C) = W32(d, 0x4C);
    W32(t, 0x1C) = 0;
    F32(t, 0x3C) = lbl_8027B264.v;
    F32(t, 0x40) = lbl_8027B264.v;
    F32(t, 0x44) = lbl_8027B264.v;
    F32(t, 0x48) = lbl_8027B264.v;
    for (o = 0; o < 0x30; o += 4) CPY32(t, 0x4C + o, d, 0x18 + o);
    W32(t, 0x7C) = W32(d, 0x48);
    return t;
}
/* RKO (14/10/26 19:36) — T5.64: la tarea fn_80156780 del efecto de fn_80156BFC (code_80156bfc.c), su paso fn_8015609C y
 * su liberador call_zz_80014968_8, desde el asm; el dibujo fn_80155DFC sigue en stub. Una cuerda entre dos huecos de
 * modelo: T (0x35C B del pool lbl_80277358): +0x0 flags, +0x4 estado, +0x8 GObj, +0xC personaje, +0x10 fichero, +0x1C
 * y +0x20 matrices de los huecos, +0x24 frames de la fase 0 (s16), +0x26 cuenta atrás (s16; -1 = sin fin), +0x28 id
 * de evento, +0x2C frames del desvanecido, +0x30 alfa, +0x34 anillo de 32 puntos (0xC B; el 0 es la cabeza), +0x1B4
 * 30 puntos de la curva, +0x320/+0x32C desplazamientos en cada hueco, +0x348 distancia entre los extremos, +0x34C
 * caída por distancia, +0x350 puntos usados del anillo (≤ 0x20). */
extern const gf32 lbl_8027B2D4;    /* 1.0 */
extern const gf32 lbl_8027B2D8;    /* 30.0 */
extern const gf32 lbl_8027B318;    /* 0.5 */
extern const gf32 lbl_8027B31C;    /* 0.1 */
extern const gf64 lbl_8027B320;    /* 15.0 (doble) */

f32 PSVECDistance(const void* a, const void* b);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
f32 fn_80062090(void);
void fn_8015609C(void* tp);
s32 fn_80156780(void* data, u32 msg);
void call_zz_80014968_8(void* data);

/* punto i del anillo de T (desde +0x34, 0xC B), con la dirección en 32 bits como el asm */
#define ROPE_PT(t, i) DP(u8, GADDR(t) + (u32)(i) * 0xCu + 0x34u)
#define CPY3(d, s) (CPY32(d, 0x0, s, 0x0), CPY32(d, 0x4, s, 0x4), CPY32(d, 0x8, s, 0x8))

/* paso de la cuerda: extremos a = +0x1C · +0x320 y b = +0x20 · +0x32C, +0x348 = |a − b|; el anillo se desplaza una
 * posición (1..29 desde el anterior; los que pasan de +0x350 − 1 toman ese, con signo) y la cabeza pasa al punto medio
 * de a y b, bajada 0.1·+0x34C·+0x348 en y y sin bajar del suelo (fn_80062090); si se movió ≥ 15 (doble), el anillo
 * entero (1..29) toma la cabeza. Curva (+0x1B4, 30 puntos): con el flag 0x800000, personaje y (+0x130 & 0x80002 o sin
 * el bit 0 de +0x0), la recta de b a a en pasos de 1/30; si no, tres tramos de 10 puntos de B-spline cuadrática
 * uniforme (u = 0.1·k; pesos ½(1−u)², (1−u)·u + ½ y ½u², en el orden de fmadds del asm) sobre (a, a, c), (a, c, b) y
 * (c, b, b), con c = el último punto usado del anillo o, con el flag 0x02000000, la cabeza reflejada en él. */
void fn_8015609C(void* tp) {
    u8* t = (u8*)tp;
    gf32 a[3], b[3], p0[3], c[3];
    f32 half = lbl_8027B318.v, one = lbl_8027B2D4.v;
    u32 f;
    s32 k, seg;

    PSMTXMultVec(DP(f32, W32(t, 0x1C)), t + 0x320, (void*)a);
    PSMTXMultVec(DP(f32, W32(t, 0x20)), t + 0x32C, (void*)b);
    F32(t, 0x348) = PSVECDistance((void*)a, (void*)b);
    CPY3(p0, t + 0x34);
    for (k = 0x1D; k >= 1; k--) {
        s32 m = (s32)(W32(t, 0x350) - 1);

        CPY3(ROPE_PT(t, k), ROPE_PT(t, k > m ? m : k - 1));
    }
    F32(t, 0x34) = PPC_FMADDS(half, PPC_FSUBS(a[0].v, b[0].v), b[0].v);
    F32(t, 0x38) = PPC_FMADDS(half, PPC_FSUBS(a[1].v, b[1].v), b[1].v);
    F32(t, 0x3C) = PPC_FMADDS(half, PPC_FSUBS(a[2].v, b[2].v), b[2].v);
    F32(t, 0x38) = PPC_FNMSUBS(lbl_8027B31C.v, PPC_FMULS(F32(t, 0x34C), F32(t, 0x348)), F32(t, 0x38));
    if (F32(t, 0x38) < fn_80062090()) F32(t, 0x38) = fn_80062090();
    if ((f64)PSVECDistance(t + 0x34, (void*)p0) >= lbl_8027B320.v) {   /* cror eq, gt, eq: NaN no */
        for (k = 1; k < 0x1E; k++) CPY3(ROPE_PT(t, k), t + 0x34);
    }
    f = W32(t, 0x0);
    if ((f & 0x800000) && W32(t, 0xC) != 0) {
        u8* chr = DP(u8, W32(t, 0xC));

        if ((W32(chr, 0x130) & 0x80002) != 0 || !(W32(chr, 0x0) & 1)) {
            for (k = 0; k < 30; k++) {
                f32 w = PPC_FDIVS((f32)(k + 1), lbl_8027B2D8.v);
                u8* q = t + 0x1B4 + k * 0xC;

                F32(q, 0x0) = PPC_FMADDS(w, PPC_FSUBS(a[0].v, b[0].v), b[0].v);
                F32(q, 0x4) = PPC_FMADDS(w, PPC_FSUBS(a[1].v, b[1].v), b[1].v);
                F32(q, 0x8) = PPC_FMADDS(w, PPC_FSUBS(a[2].v, b[2].v), b[2].v);
            }
            return;
        }
    }
    if (f & 0x02000000) {
        u8* q = ROPE_PT(t, (s32)(W32(t, 0x350) - 1));
        f32 dx = PPC_FSUBS(F32(t, 0x34), F32(q, 0x0));
        f32 dy = PPC_FSUBS(F32(t, 0x38), F32(q, 0x4));
        f32 dz = PPC_FSUBS(F32(t, 0x3C), F32(q, 0x8));

        c[0].v = PPC_FADDS(F32(t, 0x34), dx);
        c[1].v = PPC_FADDS(F32(t, 0x38), dy);
        c[2].v = PPC_FADDS(F32(t, 0x3C), dz);
    } else {
        CPY3(c, ROPE_PT(t, (s32)(W32(t, 0x350) - 1)));
    }
    for (seg = 0; seg < 3; seg++) {
        const gf32* p2 = seg == 2 ? c : a;
        const gf32* p1 = seg == 0 ? a : seg == 1 ? c : b;
        const gf32* pz = seg == 0 ? c : b;

        for (k = 0; k < 10; k++) {
            f32 u = PPC_FMULS(lbl_8027B31C.v, (f32)k);
            f32 v = PPC_FSUBS(one, u);
            f32 w1 = PPC_FMADDS(v, u, half);
            f32 w0 = PPC_FMULS(PPC_FMULS(half, v), v);
            f32 w2 = PPC_FMULS(PPC_FMULS(half, u), u);
            u8* q = t + 0x1B4 + (seg * 10 + k) * 0xC;

            F32(q, 0x0) = PPC_FMADDS(pz[0].v, w2, PPC_FMADDS(p2[0].v, w0, PPC_FMULS(p1[0].v, w1)));
            F32(q, 0x4) = PPC_FMADDS(pz[1].v, w2, PPC_FMADDS(p2[1].v, w0, PPC_FMULS(p1[1].v, w1)));
            F32(q, 0x8) = PPC_FMADDS(pz[2].v, w2, PPC_FMADDS(p2[2].v, w0, PPC_FMULS(p1[2].v, w1)));
        }
    }
}

/* tarea de fn_80156BFC. Mensajes: 1 → 0xF1 (devuelve 1); 0x800: con el evento 0x3E9 y sin el flag 0x200, 0xF1
 * (recibido); si no, solo si va a este personaje (GameState +0x54 = +0x4 del personaje + 0x3E8, con signo) con este id
 * (+0x58 = T+0x28, sin signo): con +0x60 = 0, estado 1 → 0xEF y 0 → 0xF1; con +0x60 ≠ 0, cuenta atrás = +0x60 y 0xF0
 * vuelve a 1; recibido → 1. Otros mensajes → 0. Sin mensaje (salvo en 0xF1): fn_80148434 da 1 → 0xEF y 2 → 0xF1.
 * Pasos: 0 → (antes de mirar la pausa) cabeza del anillo = a − (a − b)·0.5 con a y b las traslaciones de las matrices
 * +0x1C y +0x20, y el anillo entero (1..31) a la cabeza; en pausa (fn_80148418), nada más; cuenta T+0x24 y, al llegar a
 * 0, pasa a 1 en el mismo frame; 1 → (sin pausa) paso de la cuerda y cuenta atrás hasta 0 → 0xEF; 0xEF → 0xF0 con la
 * cuenta del desvanecido y el evento a 0; 0xF0 → (sin pausa) paso, alfa = cuenta/desvanecido y, al pasar de 0, 0xF1;
 * 0xF1 → borrar el GObj (el liberador libera T) y -1. Sin mensaje devuelve siempre 0. */
s32 fn_80156780(void* data, u32 msg) {
    u8* t = (u8*)data;
    s32 r, k;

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
            if (W32(t, 0xC) != 0 && S32(lbl_8022342C, 0x54) == (s32)(W32(DP(u8, W32(t, 0xC)), 0x4) + 0x3E8) &&
                ev == W32(t, 0x28)) {
                r = S32(lbl_8022342C, 0x60);
                if (r == 0) {
                    s32 s = S32(t, 0x4);

                    if (s == 1) {
                        S32(t, 0x4) = 0xEF;
                    } else if (s == 0) {
                        S32(t, 0x4) = 0xF1;
                    }
                } else {
                    S16(t, 0x26) = (s16)r;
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
    case 0: {
        u8* ma = DP(u8, W32(t, 0x1C));
        u8* mb = DP(u8, W32(t, 0x20));
        f32 ax = F32(ma, 0xC), ay = F32(ma, 0x1C), az = F32(ma, 0x2C);
        f32 h = lbl_8027B318.v;

        F32(t, 0x34) = PPC_FSUBS(ax, F32(mb, 0xC));
        F32(t, 0x38) = PPC_FSUBS(ay, F32(mb, 0x1C));
        F32(t, 0x3C) = PPC_FSUBS(az, F32(mb, 0x2C));
        F32(t, 0x34) = PPC_FMULS(F32(t, 0x34), h);
        F32(t, 0x38) = PPC_FMULS(F32(t, 0x38), h);
        F32(t, 0x3C) = PPC_FMULS(F32(t, 0x3C), h);
        F32(t, 0x34) = PPC_FSUBS(ax, F32(t, 0x34));
        F32(t, 0x38) = PPC_FSUBS(ay, F32(t, 0x38));
        F32(t, 0x3C) = PPC_FSUBS(az, F32(t, 0x3C));
        for (k = 1; k < 0x20; k++) CPY3(ROPE_PT(t, k), t + 0x34);
        if (fn_80148418() != 0) return 0;
        r = S16(t, 0x24) - 1;
        S16(t, 0x24) = (s16)r;
        if ((s16)r <= 0) S32(t, 0x4) = 1;
        if (S32(t, 0x4) == 0) break;
    }
        /* fallthrough */
    case 1:
        if (fn_80148418() != 0) return 0;
        fn_8015609C(t);
        r = S16(t, 0x26);
        if (r > -1) S16(t, 0x26) = (s16)(r - 1);
        if (S16(t, 0x26) == 0) S32(t, 0x4) = 0xEF;
        if (S32(t, 0x4) == 1) break;
        /* fallthrough */
    case 0xEF:
        S32(t, 0x4) = 0xF0;
        S16(t, 0x26) = (s16)W32(t, 0x2C);
        W32(t, 0x28) = 0;
        /* fallthrough */
    case 0xF0:
        if (fn_80148418() != 0) return 0;
        fn_8015609C(t);
        F32(t, 0x30) = PPC_FDIVS((f32)S16(t, 0x26), (f32)S32(t, 0x2C));
        r = S16(t, 0x26) - 1;
        S16(t, 0x26) = (s16)r;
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

/* liberador de los datos de usuario del GObj de fn_80156BFC: la propia tarea */
void call_zz_80014968_8(void* data) {
    TskFree(data);
}
/* RKO (14/10/26 19:44) — T5.64: el efecto de fn_80154B18 (lo crea fn_800E6F84 para el manejador de 0x2A/01 de
 * code_800e657c.c), su tarea fn_801543D0 con su paso fn_80153D04 y su liberador fn_80154AA8, desde el asm; el dibujo
 * fn_80153BD8 sigue en stub. Una cinta por nodo que sigue a un hueco del personaje: T (0x50 B del pool lbl_80277364):
 * +0x0 flags, +0x4 estado, +0x8 GObj, +0xC centinela de la lista de nodos {+0xC dueño = 1, +0x10, +0x14 primero}, +0x1C
 * personaje, +0x20 su modelo (+0x110), +0x24 su acción (+0x23C; -1 sin él), +0x28 bloque de los anillos (F_LoadMalloc),
 * +0x2C matriz del hueco, +0x30 nº de nodos (s16), +0x32 puntos del anillo (s16, a·b), +0x34 b (s16), +0x36 frames de
 * la fase 1 (s16), +0x38 cuenta atrás (s16; -1 = sin fin), +0x3C puntero a una palabra de parada (+0x40 por defecto),
 * +0x44 a·b, +0x48 alfa (1.0), +0x4C puntos válidos (s16), +0x4E posición en el anillo (s16). Nodo (dato p de 0x58 B
 * del pool lbl_80277330; lista libre: +0 siguiente; el dato empieza en +4 y su enlace {dueño, anterior, siguiente} en
 * +8): +0x10 desplazamiento, +0x1C/+0x28 cabeza (en el hueco y a +0x54 de distancia del centro), +0x34/+0x40 las dos
 * anteriores, +0x4C/+0x50 los dos anillos (0xC B por punto), +0x54 anchura. */
extern gu32 lbl_80277330;          /* pool de nodos de fn_80154B18 (0x58 B) */
extern gu32 lbl_80277364;          /* pool de tareas de fn_80154B18 (8 × 0x50 B) */
extern const gf32 lbl_8027B2AC;    /* 1.0 */
extern const gf32 lbl_8027B2B0;    /* 0.0 */
extern const gf32 lbl_8027B2C0;    /* 1e-5 */
extern const gf32 lbl_8027B2C4;    /* 0.5 */
extern const gf32 lbl_8027B2C8;    /* 1.8 */

f32 PSVECMag(const void* v);
void fn_80153BD8(void* gobj, int pass);
void fn_80153D04(void* tp);
s32 fn_801543D0(void* data, u32 msg);
void fn_80154AA8(void* data);
void* fn_80154B18(void* chr, s32 n, u32 a, u32 b);

/* punto i del anillo que empieza en la dirección de consola r (0xC B por punto), en 32 bits como el asm */
#define RIB_PT(r, i) DP(u8, (u32)(r) + (u32)(i) * 0xCu)

/* paso de la cinta (estados 2 y 0xF0 con el flag 0x80000): para cada nodo, q = matriz +0x2C · desplazamiento y r = q +
 * +0x54 · la dirección normalizada de q − centro (con +1e-5 en x; si mide 0 se queda la que hubiera en la pila: ver
 * n38); T+0x34 puntos de B-spline cuadrática uniforme (u = k/T+0x34; pesos ½(1−u)², (1−u)·u + ½ y ½u²) entre la cabeza
 * anterior (+0x34/+0x40), la actual (+0x1C/+0x28) y (q, r), escritos en los dos anillos desde la posición T+0x4E (que
 * avanza módulo T+0x32, divw); en 0xF0 con el flag 0x40000 no se escriben. Después (salvo en 0xF0 sin el flag
 * 0x80000), el punto siguiente del anillo B se recoloca a 1.8·+0x54 de q en la dirección de (el último del anillo B +
 * la dirección (normalizada) del último del anillo A a ... ) y el A en q: ver el asm. Al final, la posición avanza
 * T+0x34 y los puntos válidos crecen hasta T+0x32.
 * n38 y last reproducen lo que el asm deja en la pila (r1+0x38) y en r29 entre nodos: con la dirección de longitud 0 se
 * usa la última escrita en esa ranura (de este nodo o del anterior) y, si el bucle de puntos no corre, la última
 * posición del nodo anterior. En la consola, en el primer nodo, sería basura del llamador; aquí 0 (como el arnés de
 * ppcdiff, que arranca la pila y los no volátiles a 0). */
void fn_80153D04(void* tp) {
    u8* t = (u8*)tp;
    u8* m = DP(u8, W32(t, 0x2C));
    f32 one = lbl_8027B2AC.v, zero = lbl_8027B2B0.v, eps = lbl_8027B2C0.v, h = lbl_8027B2C4.v;
    f32 cx = F32(m, 0xC), cy = F32(m, 0x1C), cz = F32(m, 0x2C);
    f32 du = PPC_FDIVS(one, (f32)S16(t, 0x34));
    gf32 n38[3] = {{0}, {0}, {0}};
    s32 last = 0;
    u32 l, o;

    for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
        u8* p = DP(u8, o);
        gf32 q[3], d[3];
        f32 mag, sc, rx, ry, rz, u;
        s32 pos, i;

        PSMTXMultVec(DP(f32, W32(t, 0x2C)), p + 0x10, (void*)q);
        d[0].v = PPC_FADDS(PPC_FSUBS(q[0].v, cx), eps);
        d[1].v = PPC_FSUBS(q[1].v, cy);
        d[2].v = PPC_FSUBS(q[2].v, cz);
        mag = PSVECMag((void*)d);
        if (!(zero == mag)) {
            f32 inv = PPC_FDIVS(one, mag);

            n38[0].v = PPC_FMULS(d[0].v, inv);
            n38[1].v = PPC_FMULS(d[1].v, inv);
            n38[2].v = PPC_FMULS(d[2].v, inv);
        }
        sc = F32(p, 0x54);
        rx = PPC_FADDS(PPC_FMULS(n38[0].v, sc), q[0].v);
        ry = PPC_FADDS(PPC_FMULS(n38[1].v, sc), q[1].v);
        rz = PPC_FADDS(PPC_FMULS(n38[2].v, sc), q[2].v);
        pos = S16(t, 0x4E);
        u = du;
        for (i = 0; i < S16(t, 0x34); i++) {
            f32 v = PPC_FSUBS(one, u);
            f32 wn = PPC_FMULS(PPC_FMULS(u, u), h);
            f32 wm = PPC_FMADDS(v, u, h);
            f32 wo = PPC_FMULS(PPC_FMULS(v, v), h);
            s32 put = S32(t, 0x4) != 0xF0 || !(W32(t, 0x0) & 0x40000);
            f32 x, y, z, mx, my, mz;

            x = PPC_FADDS(PPC_FMULS(F32(p, 0x34), wo), PPC_FMULS(F32(p, 0x1C), wm));
            y = PPC_FADDS(PPC_FMULS(F32(p, 0x38), wo), PPC_FMULS(F32(p, 0x20), wm));
            z = PPC_FADDS(PPC_FMULS(F32(p, 0x3C), wo), PPC_FMULS(F32(p, 0x24), wm));
            if (put) {
                u8* e = RIB_PT(W32(p, 0x4C), pos);

                F32(e, 0x0) = PPC_FADDS(x, PPC_FMULS(q[0].v, wn));
                F32(e, 0x4) = PPC_FADDS(y, PPC_FMULS(q[1].v, wn));
                F32(e, 0x8) = PPC_FADDS(z, PPC_FMULS(q[2].v, wn));
            }
            mx = PPC_FMULS(F32(p, 0x28), wm);
            my = PPC_FMULS(F32(p, 0x2C), wm);
            mz = PPC_FMULS(F32(p, 0x30), wm);
            x = PPC_FADDS(PPC_FMULS(F32(p, 0x40), wo), mx);
            y = PPC_FADDS(PPC_FMULS(F32(p, 0x44), wo), my);
            z = PPC_FADDS(PPC_FMULS(F32(p, 0x48), wo), mz);
            if (put) {
                u8* e = RIB_PT(W32(p, 0x50), pos);

                F32(e, 0x0) = PPC_FADDS(x, PPC_FMULS(rx, wn));
                F32(e, 0x4) = PPC_FADDS(y, PPC_FMULS(ry, wn));
                F32(e, 0x8) = PPC_FADDS(z, PPC_FMULS(rz, wn));
            }
            n38[0].v = mx;
            n38[1].v = my;
            n38[2].v = mz;
            last = pos;
            u = PPC_FADDS(u, du);
            pos = PPC_MODW(pos + 1, S16(t, 0x32));
        }
        if (S32(t, 0x4) != 0xF0 || (W32(t, 0x0) & 0x80000)) {
            u8* a = RIB_PT(W32(p, 0x4C), last);
            u8* b = RIB_PT(W32(p, 0x50), last);
            gf32 v1[3], v2[3];
            f32 m1, m2, m3, k, wx, wy, wz, nx, ny, nz;

            v1[0].v = PPC_FSUBS(q[0].v, F32(a, 0x0));
            v1[1].v = PPC_FSUBS(q[1].v, F32(a, 0x4));
            v1[2].v = PPC_FSUBS(q[2].v, F32(a, 0x8));
            v2[0].v = PPC_FSUBS(rx, F32(b, 0x0));
            v2[1].v = PPC_FSUBS(ry, F32(b, 0x4));
            v2[2].v = PPC_FSUBS(rz, F32(b, 0x8));
            m1 = PSVECMag((void*)v1);
            v2[0].v = PPC_FADDS(v2[0].v, eps);
            m2 = PSVECMag((void*)v2);
            if (!(zero == m2)) {
                f32 inv = PPC_FDIVS(one, m2);

                v1[0].v = PPC_FMULS(v2[0].v, inv);
                v1[1].v = PPC_FMULS(v2[1].v, inv);
                v1[2].v = PPC_FMULS(v2[2].v, inv);
            }
            n38[0].v = PPC_FMULS(v1[0].v, m1);
            n38[1].v = PPC_FMULS(v1[1].v, m1);
            n38[2].v = PPC_FMULS(v1[2].v, m1);
            wx = PPC_FADDS(n38[0].v, F32(b, 0x0));
            wy = PPC_FADDS(n38[1].v, F32(b, 0x4));
            wz = PPC_FADDS(n38[2].v, F32(b, 0x8));
            v1[0].v = PPC_FADDS(PPC_FSUBS(wx, q[0].v), eps);
            v1[1].v = PPC_FSUBS(wy, q[1].v);
            v1[2].v = PPC_FSUBS(wz, q[2].v);
            m3 = PSVECMag((void*)v1);
            if (!(zero == m3)) {
                f32 inv = PPC_FDIVS(one, m3);

                n38[0].v = PPC_FMULS(v1[0].v, inv);
                n38[1].v = PPC_FMULS(v1[1].v, inv);
                n38[2].v = PPC_FMULS(v1[2].v, inv);
            }
            k = PPC_FMULS(lbl_8027B2C8.v, F32(p, 0x54));
            nx = PPC_FADDS(PPC_FMULS(n38[0].v, k), q[0].v);
            ny = PPC_FADDS(PPC_FMULS(n38[1].v, k), q[1].v);
            nz = PPC_FADDS(PPC_FMULS(n38[2].v, k), q[2].v);
            a = RIB_PT(W32(p, 0x4C), pos);
            CPY32(a, 0x0, q, 0x0);
            CPY32(a, 0x4, q, 0x4);
            CPY32(a, 0x8, q, 0x8);
            b = RIB_PT(W32(p, 0x50), pos);
            F32(b, 0x0) = nx;
            F32(b, 0x4) = ny;
            F32(b, 0x8) = nz;
        }
    }
    S16(t, 0x4E) = (s16)PPC_MODW(S16(t, 0x4E) + S16(t, 0x34), S16(t, 0x32));
    {
        s32 c = S16(t, 0x4C);

        if (c < S16(t, 0x32)) {
            S16(t, 0x4C) = (s16)(c + S16(t, 0x34));
            if (S16(t, 0x4C) > S16(t, 0x32)) S16(t, 0x4C) = S16(t, 0x32);
        }
    }
}

/* cabezas de los nodos (estados 1 y 2 de fn_801543D0): q = matriz +0x2C · desplazamiento; dirección de q − centro de
 * la matriz (+1e-5 en x) normalizada en n (si mide 0, la que ya tuviera: lo que el asm deja en r1+0x20); las cabezas
 * pasan a +0x34/+0x40 y las nuevas son q y q + +0x54 · n */
static void ribbon_heads(u8* t, gf32* n) {
    u8* m = DP(u8, W32(t, 0x2C));
    f32 cx = F32(m, 0xC), cy = F32(m, 0x1C), cz = F32(m, 0x2C);
    u32 l, o;

    for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
        u8* p = DP(u8, o);
        gf32 q[3], d[3];
        f32 mag, sc, sx, sy, sz;

        PSMTXMultVec(DP(f32, W32(t, 0x2C)), p + 0x10, (void*)q);
        d[0].v = PPC_FADDS(PPC_FSUBS(q[0].v, cx), lbl_8027B2C0.v);
        d[1].v = PPC_FSUBS(q[1].v, cy);
        d[2].v = PPC_FSUBS(q[2].v, cz);
        mag = PSVECMag((void*)d);
        if (!(lbl_8027B2B0.v == mag)) {
            f32 inv = PPC_FDIVS(lbl_8027B2AC.v, mag);

            n[0].v = PPC_FMULS(d[0].v, inv);
            n[1].v = PPC_FMULS(d[1].v, inv);
            n[2].v = PPC_FMULS(d[2].v, inv);
        }
        sc = F32(p, 0x54);
        sx = PPC_FMULS(n[0].v, sc);
        sy = PPC_FMULS(n[1].v, sc);
        sz = PPC_FMULS(n[2].v, sc);
        CPY32(p, 0x34, p, 0x1C);
        CPY32(p, 0x38, p, 0x20);
        CPY32(p, 0x3C, p, 0x24);
        CPY32(p, 0x40, p, 0x28);
        CPY32(p, 0x44, p, 0x2C);
        CPY32(p, 0x48, p, 0x30);
        CPY32(p, 0x1C, q, 0x0);
        CPY32(p, 0x20, q, 0x4);
        CPY32(p, 0x24, q, 0x8);
        F32(p, 0x28) = PPC_FADDS(sx, q[0].v);
        F32(p, 0x2C) = PPC_FADDS(sy, q[1].v);
        F32(p, 0x30) = PPC_FADDS(sz, q[2].v);
    }
}

/* tarea de fn_80154B18. Mensajes: 1 → 0xF1 (devuelve 1); 0x800 con el evento 0x3E9 → 0xF1 (recibido, 1); otros → 0.
 * Sin mensaje, en los estados ≠ 0 y ≠ 0xF1, fn_80148434 da 1 → 0xEF (no en 0xF0) y 2 → 0xF1. En 1 y 2 (no avanzan en
 * pausa, fn_80148418), si el personaje cambia de modelo (sin el flag 0x10000) o de acción (con el flag 0x20000, con
 * signo), 0xEF; en 0xEF y 0xF0, en pausa, nada. Pasos: 0 → bloque de los anillos (T+0x30 · T+0x32 · 0x18 B; a cada
 * nodo, dos anillos de T+0x32 puntos) y 1 en el mismo frame; 1 → la primera vez, cabezas en el hueco y punto 0 de los
 * anillos; cabezas (ribbon_heads) y, acabados T+0x36 frames, posición 0 y 2; 2 → paso (fn_80153D04), cabezas y cuenta
 * atrás; con ella a 0 o la palabra de parada (T+0x3C) ≠ 0, 0xF0 con la cuenta del desvanecido (T+0x44); 0xEF → 0xF0
 * igual y sigue; 0xF0 → paso (con el flag 0x80000), alfa = cuenta/T+0x44 y, al pasar de 0, 0xF1; 0xF1 → borrar el GObj
 * (el liberador libera T) y -1. Sin mensaje devuelve siempre 0. n20 es lo que el asm deja en r1+0x20 entre nodos (ver
 * ribbon_heads); en la consola empieza con basura del llamador y aquí con 0, como en el arnés de ppcdiff. */
s32 fn_801543D0(void* data, u32 msg) {
    u8* t = (u8*)data;
    gf32 n20[3] = {{0}, {0}, {0}};
    u32 l, o;
    s32 r;

    if (msg != 0) {
        if (msg & 1) {
            S32(t, 0x4) = 0xF1;
            return 1;
        }
        if ((msg & 0x800) && S32(lbl_8022342C, 0x58) == 0x3E9) {
            S32(t, 0x4) = 0xF1;
            TskReciveMsg();
            return 1;
        }
        return 0;
    }
    r = S32(t, 0x4);
    if (r != 0 && r != 0xF1) {
        r = fn_80148434(DP(void, W32(t, 0x1C)), t);
        if (r == 1 && S32(t, 0x4) != 0xF0) S32(t, 0x4) = 0xEF;
        if (r == 2) S32(t, 0x4) = 0xF1;
    }
    r = S32(t, 0x4);
    if (r == 1 || r == 2) {
        u8* c;

        if (fn_80148418() != 0) return 0;
        c = DP(u8, W32(t, 0x1C));
        if (!(W32(t, 0x0) & 0x10000) && W32(t, 0x20) != W32(c, 0x110)) S32(t, 0x4) = 0xEF;
        if ((W32(t, 0x0) & 0x20000) && S32(t, 0x24) != S32(DP(u8, W32(t, 0x1C)), 0x23C)) S32(t, 0x4) = 0xEF;
    } else if (r == 0xEF || r == 0xF0) {
        if (fn_80148418() != 0) return 0;
    }
    switch (S32(t, 0x4)) {
    case 0: {
        u32 cur = GADDR(F_LoadMalloc(lbl_80222BA8, (u32)S16(t, 0x32) * ((u32)S16(t, 0x30) * 0x18u))); /* mullw */

        W32(t, 0x28) = cur;
        for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
            W32(DP(u8, o), 0x4C) = cur;
            cur += (u32)(S16(t, 0x32) * 0xC);
            W32(DP(u8, o), 0x50) = cur;
            cur += (u32)(S16(t, 0x32) * 0xC);
        }
        S32(t, 0x4) = 1;
    }
        /* fallthrough */
    case 1:
        if (S16(t, 0x4E) == 0) {
            for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
                u8* p = DP(u8, o);
                u8* e;

                PSMTXMultVec(DP(f32, W32(t, 0x2C)), p + 0x10, p + 0x1C);
                PSMTXMultVec(DP(f32, W32(t, 0x2C)), p + 0x10, p + 0x28);
                e = DP(u8, W32(p, 0x4C));
                CPY32(e, 0x0, p, 0x1C);
                CPY32(e, 0x4, p, 0x20);
                CPY32(e, 0x8, p, 0x24);
                e = DP(u8, W32(p, 0x50));
                CPY32(e, 0x0, p, 0x28);
                CPY32(e, 0x4, p, 0x2C);
                CPY32(e, 0x8, p, 0x30);
            }
            S16(t, 0x4E) = (s16)(S16(t, 0x4E) + 1);
        }
        ribbon_heads(t, n20);
        r = S16(t, 0x36) - 1;
        S16(t, 0x36) = (s16)r;
        if ((s16)r <= 0) {
            S16(t, 0x4E) = 0;
            S32(t, 0x4) = 2;
        }
        break;
    case 2:
        fn_80153D04(t);
        ribbon_heads(t, n20);
        r = S16(t, 0x38);
        if (r > -1) S16(t, 0x38) = (s16)(r - 1);
        if (S16(t, 0x38) == 0 || S32(DP(u8, W32(t, 0x3C)), 0x0) != 0) {
            S32(t, 0x4) = 0xF0;
            S16(t, 0x38) = (s16)W32(t, 0x44);
        }
        break;
    case 0xEF:
        S32(t, 0x4) = 0xF0;
        S16(t, 0x38) = (s16)W32(t, 0x44);
        /* fallthrough */
    case 0xF0:
        if (W32(t, 0x0) & 0x80000) fn_80153D04(t);
        F32(t, 0x48) = PPC_FDIVS((f32)S16(t, 0x38), (f32)S32(t, 0x44));
        r = S16(t, 0x38) - 1;
        S16(t, 0x38) = (s16)r;
        if ((s16)r < 0) S32(t, 0x4) = 0xF1;
        break;
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x8)));
        S32(t, 0x4) = -1;
        break;
    }
    return 0;
}

/* liberador de los datos de usuario del GObj de fn_80154B18: devuelve cada nodo de la lista (desde el primero, +0x14,
 * hasta el centinela, dueño 1) a la cabeza de la lista libre del pool (bloque = dueño − 4; el pool se relee en cada
 * vuelta, como el asm), libera el bloque de los anillos (+0x28, si lo hay) y la tarea */
void fn_80154AA8(void* data) {
    u8* t = (u8*)data;
    u32 l = W32(t, 0x14);
    u32 o;

    while ((o = W32(DP(u8, l), 0x0)) != 1) {
        u8* pool = DP(u8, lbl_80277330.v);

        W32(DP(u8, o - 4), 0x0) = W32(pool, 0x0);
        W32(pool, 0x0) = o - 4;
        l = W32(DP(u8, l), 0x8);
    }
    if (W32(t, 0x28) != 0) SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, W32(t, 0x28)));
    TskFree(data);
}

/* crear el efecto: tarea T (fn_801543D0, prioridad 0x10) del pool lbl_80277364 (NULL si no queda), a 0, con el
 * centinela vacío; con personaje, +0x1C/+0x20/+0x24 = él, su modelo y su acción; sin él, el flag 0x10000 y +0x24 = -1;
 * +0x32 = a·b (s16), +0x34 = b, +0x44 = a·b, +0x48 = 1.0, +0x3C = T+0x40. Después, hasta n nodos (cmpw) del pool de
 * nodos (para al primer fallo), cada uno a 0 desde su enlace (0x54 B) y añadido al principio de la lista, con +0x30 + 1.
 * Sin nodos, libera T y devuelve NULL (sin GObj). Si no, GObj 0x8000 (p_link 0x1E) con el dibujo fn_80153BD8 (gx_link
 * 0x19, prioridad 0xFF) y T como datos con el liberador fn_80154AA8, y devuelve T. */
void* fn_80154B18(void* chr, s32 n, u32 a, u32 b) {
    u8* t;
    HSD_GObj* g;
    s32 i;
    u32 ab;

    t = (u8*)fn_80014F24(0x10, GFNP(fn_801543D0), DP(void, lbl_80277364.v));
    if (t == NULL) return NULL;
    memset(t, 0, 0x50);
    W32(t, 0xC) = 1;
    W32(t, 0x10) = GADDR(t) + 0xC;
    W32(t, 0x14) = GADDR(t) + 0xC;
    if (chr != NULL) {
        W32(t, 0x1C) = GADDR(chr);
        W32(t, 0x20) = W32(chr, 0x110);
        W32(t, 0x24) = W32(chr, 0x23C);
    } else {
        W32(t, 0x0) = W32(t, 0x0) | 0x10000;
        S32(t, 0x24) = -1;
    }
    ab = a * b;
    S16(t, 0x32) = (s16)ab;
    S16(t, 0x34) = (s16)b;
    W32(t, 0x44) = ab;
    F32(t, 0x48) = lbl_8027B2AC.v;
    W32(t, 0x3C) = GADDR(t) + 0x40;
    for (i = 0; i < n; i++) {
        u8* pool = DP(u8, lbl_80277330.v);
        u32 blk = W32(pool, 0x0);
        u32 p, e;

        if (blk == 0) {
            p = 0;
        } else {
            W32(pool, 0x0) = W32(DP(u8, blk), 0x0);
            p = blk + 4;
        }
        if (p == 0) break;
        e = p + 4;
        memset(DP(void, e), 0, 0x54);
        W32(DP(u8, W32(t, 0x14)), 0x4) = e;
        W32(DP(u8, p), 0x4) = p;
        W32(DP(u8, p), 0x8) = GADDR(t) + 0xC;
        W32(DP(u8, p), 0xC) = W32(t, 0x14);
        W32(t, 0x14) = e;
        S16(t, 0x30) = (s16)(S16(t, 0x30) + 1);
    }
    if (S16(t, 0x30) == 0) {
        TskFree(t);
        return NULL;
    }
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80153BD8), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_80154AA8), t);
    W32(t, 0x8) = GADDR(g);
    return t;
}
/* RKO (14/10/26 20:14) — T5.64: el efecto de fn_80150DEC (lo crea fn_800E6EAC para 0x10/02 de code_800e657c.c), su
 * tarea fn_801509F4 con su paso fn_80150494 y su liberador fn_80150D7C, desde el asm; el dibujo fn_801502A8 (con
 * fn_8014FDF0) sigue en stub. Un rayo en zigzag por nodo que sigue a un hueco: T (0x58 B del pool lbl_80277360): +0x0
 * flags, +0x4 estado, +0x8 GObj, +0xC centinela de los nodos {dueño 1, +0x10, +0x14 primero}, +0x24 personaje, +0x28
 * su +0x4 + 0x3E8, +0x2C su modelo (+0x110), +0x30 bloque de los anillos, +0x34 nº de nodos, +0x38 puntos del anillo
 * (s16), +0x3A pasos de la curva (s16), +0x3C frames de la fase 1 (s16), +0x3E cuenta atrás (s16; -1 sin fin), +0x40
 * id de evento, +0x44 frames del desvanecido (+0x38 / 2), +0x48 alfa (1.0), +0x50 largo del tramo, +0x54 amplitud del
 * zigzag. Nodo (dato p de 0x40 B del pool lbl_8027732C; enlace en p+4): +0x10 desplazamiento, +0x1C cabeza y +0x28 la
 * anterior, +0x34 anillo, +0x38 matriz del hueco, +0x3C puntos válidos (s16), +0x3E posición en el anillo (s16). */
extern gu32 lbl_8027732C;          /* pool de nodos de fn_80150DEC (0x40 B) */
extern gu32 lbl_80277360;          /* pool de tareas de fn_80150DEC (8 × 0x58 B) */
extern const gf32 lbl_8027B1FC;    /* 0.0 */
extern const gf32 lbl_8027B200;    /* 1.0 */
extern const gf32 lbl_8027B218;    /* 0.5 */
extern const gf32 lbl_8027B21C;    /* 65536.0 */
extern const gf32 lbl_8027B220;    /* 90.0 */
extern const gf32 lbl_8027B224;    /* -180.0 */
extern const gf32 lbl_8027B228;    /* 360.0 */

u32 HSD_Rand(void);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
void fn_8010FB5C(f32* m, s32 n, f32* v);
void fn_801102D4(f32* out, f32 a, f32 b);
void fn_801502A8(void* gobj, int pass);
void fn_80150494(void* tp, void* np);
s32 fn_801509F4(void* data, u32 msg);
void fn_80150D7C(void* data);
void* fn_80150DEC(void* chr, s32 n, s32 a, s32 b);

/* azar con signo / 65536 por k (fmuls k·(f32)r y fdivs, como el asm) */
static inline f32 zz_rand(f32 k) {
    return PPC_FDIVS(PPC_FMULS(k, (f32)(s32)HSD_Rand()), lbl_8027B21C.v);
}

/* largo de un tramo: entre la mitad y todo T+0x50 */
static inline f32 zz_step(u8* t) {
    f32 l = F32(t, 0x50), h = PPC_FMULS(l, lbl_8027B218.v);

    return PPC_FADDS(h, zz_rand(PPC_FSUBS(l, h)));
}

/* paso del nodo n: q = matriz del hueco · desplazamiento; T+0x3A puntos s de B-spline cuadrática uniforme (u = k/T+0x3A;
 * pesos ½(1−u)², (1−u)·u + ½ y ½u²) entre la cabeza anterior (+0x28), la actual (+0x1C) y q; desde el último punto del
 * anillo (p) hasta cada s se ponen puntos en zigzag cada tramo (zz_step): avance por la dirección de s − p (n38,
 * normalizada; calculada en el primer tramo de cada s, y si mide 0 se queda la anterior: en la consola, la primera vez,
 * basura de la pila; aquí 0, como el arnés de ppcdiff) más un desvío perpendicular al azar (fn_801102D4(90°, azar en
 * ±180°) girado por fn_8010FB5C(n38) y normalizado) de ±T+0x54; el anillo avanza módulo T+0x38 (divw) y sus puntos
 * válidos crecen hasta T+0x38. Al final, q en la posición del anillo. */
void fn_80150494(void* tp, void* np) {
    u8* t = (u8*)tp;
    u8* n = (u8*)np;
    f32 du = PPC_FDIVS(lbl_8027B200.v, (f32)S16(t, 0x3A)), u = lbl_8027B1FC.v;
    f32 half = lbl_8027B218.v;
    gf32 q[3], p[3], n38[3] = {{0}, {0}, {0}}, m50[12];
    s32 pos, i;

    PSMTXMultVec(DP(f32, W32(n, 0x38)), n + 0x10, (void*)q);
    pos = S16(n, 0x3E);
    {
        u32 r = W32(n, 0x34);

        if (S16(n, 0x3C) != 0) r += (u32)((pos != 0 ? pos : S16(t, 0x38)) - 1) * 0xCu;
        CPY32(p, 0x0, DP(u8, r), 0x0);
        CPY32(p, 0x4, DP(u8, r), 0x4);
        CPY32(p, 0x8, DP(u8, r), 0x8);
    }
    for (i = 0; i < S16(t, 0x3A); i++) {
        f32 v, wm, wn, wo, sx, sy, sz, dist, step;
        gf32 d[3];
        s32 k;

        u = PPC_FADDS(u, du);
        v = PPC_FSUBS(lbl_8027B200.v, u);
        wm = PPC_FMADDS(v, u, half);
        wn = PPC_FMULS(PPC_FMULS(u, u), half);
        wo = PPC_FMULS(PPC_FMULS(v, v), half);
        sx = PPC_FADDS(PPC_FADDS(PPC_FMULS(F32(n, 0x28), wo), PPC_FMULS(F32(n, 0x1C), wm)), PPC_FMULS(q[0].v, wn));
        sy = PPC_FADDS(PPC_FADDS(PPC_FMULS(F32(n, 0x2C), wo), PPC_FMULS(F32(n, 0x20), wm)), PPC_FMULS(q[1].v, wn));
        sz = PPC_FADDS(PPC_FADDS(PPC_FMULS(F32(n, 0x30), wo), PPC_FMULS(F32(n, 0x24), wm)), PPC_FMULS(q[2].v, wn));
        d[0].v = PPC_FSUBS(sx, p[0].v);
        d[1].v = PPC_FSUBS(sy, p[1].v);
        d[2].v = PPC_FSUBS(sz, p[2].v);
        dist = PSVECMag((void*)d);
        step = zz_step(t);
        for (k = 0; dist > step; k++) {
            f32 a, z, vx, vy, vz;
            u8* e;

            if (k == 0) {
                f32 mag = PSVECMag((void*)d);

                if (!(lbl_8027B1FC.v == mag)) {
                    f32 inv = PPC_FDIVS(lbl_8027B200.v, mag);

                    n38[0].v = PPC_FMULS(d[0].v, inv);
                    n38[1].v = PPC_FMULS(d[1].v, inv);
                    n38[2].v = PPC_FMULS(d[2].v, inv);
                }
                fn_8010FB5C((f32*)m50, 1, (f32*)n38);
            }
            fn_801102D4((f32*)d, lbl_8027B220.v, PPC_FADDS(lbl_8027B224.v, zz_rand(lbl_8027B228.v)));
            PSMTXMultVecSR((f32*)m50, (void*)d, (void*)d);
            {
                f32 mag = PSVECMag((void*)d);

                if (!(lbl_8027B1FC.v == mag)) {
                    f32 inv = PPC_FDIVS(lbl_8027B200.v, mag);

                    d[0].v = PPC_FMULS(d[0].v, inv);
                    d[1].v = PPC_FMULS(d[1].v, inv);
                    d[2].v = PPC_FMULS(d[2].v, inv);
                }
            }
            vx = PPC_FMULS(n38[0].v, step);
            vy = PPC_FMULS(n38[1].v, step);
            vz = PPC_FMULS(n38[2].v, step);
            a = F32(t, 0x54);
            z = PPC_FADDS(-a, zz_rand(PPC_FADDS(a, a)));
            dist = PPC_FSUBS(dist, step);
            e = DP(u8, W32(n, 0x34) + (u32)pos * 0xCu);
            F32(e, 0x0) = PPC_FADDS(PPC_FADDS(vx, PPC_FMULS(d[0].v, z)), p[0].v);
            F32(e, 0x4) = PPC_FADDS(PPC_FADDS(vy, PPC_FMULS(d[1].v, z)), p[1].v);
            F32(e, 0x8) = PPC_FADDS(PPC_FADDS(vz, PPC_FMULS(d[2].v, z)), p[2].v);
            e = DP(u8, W32(n, 0x34) + (u32)pos * 0xCu);
            CPY32(p, 0x0, e, 0x0);
            CPY32(p, 0x4, e, 0x4);
            CPY32(p, 0x8, e, 0x8);
            step = zz_step(t);
            pos = PPC_MODW(pos + 1, S16(t, 0x38));
            if (S16(n, 0x3C) < S16(t, 0x38)) S16(n, 0x3C) = (s16)(S16(n, 0x3C) + 1);
        }
    }
    {
        u8* e = DP(u8, W32(n, 0x34) + (u32)pos * 0xCu);

        CPY32(e, 0x0, q, 0x0);
        CPY32(e, 0x4, q, 0x4);
        CPY32(e, 0x8, q, 0x8);
    }
    S16(n, 0x3E) = (s16)pos;
}

/* tarea de fn_80150DEC. Mensajes: 1 → 0xF1 (devuelve 1); 0x800: con el evento 0x3E9, 0xF1 (recibido); si no (salvo en
 * 0xF1), si va a este personaje (GameState +0x54 = T+0x28, con signo) con este id (+0x58 = T+0x40, sin signo): recibido
 * y 0xEF (1). Otros → 0. Sin mensaje (no mira fn_80148434): en 1 y 2, en pausa nada y, si el personaje cambia de modelo
 * (sin el flag 0x10000), 0xEF; en 0xF0, en pausa nada. Pasos: 0 → bloque de los anillos (T+0x34 · T+0x38 · 0xC B), un
 * anillo por nodo, cabeza de cada nodo en su hueco (y +1 en sus +0x3C/+0x3E, como el asm) y 1; 1 → cabezas, punto 0 del
 * anillo y, acabados T+0x3C frames, 2; 2 → cabezas y paso de cada nodo (fn_80150494) y cuenta atrás hasta 0 → 0xEF;
 * 0xEF → 0xF0 con la cuenta del desvanecido; 0xF0 → alfa = cuenta/T+0x44 y, al pasar de 0, 0xF1 en el mismo frame;
 * 0xF1 → borrar el GObj (el liberador libera T) y -1. Sin mensaje devuelve siempre 0. */
s32 fn_801509F4(void* data, u32 msg) {
    u8* t = (u8*)data;
    s32 st, r;
    u32 l, o;

    if (msg != 0) {
        if (msg & 1) {
            S32(t, 0x4) = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            u32 ev = W32(lbl_8022342C, 0x58);

            if ((s32)ev == 0x3E9) {
                S32(t, 0x4) = 0xF1;
                TskReciveMsg();
                return 1;
            }
            if (S32(t, 0x4) != 0xF1 && S32(lbl_8022342C, 0x54) == S32(t, 0x28) && ev == W32(t, 0x40)) {
                TskReciveMsg();
                S32(t, 0x4) = 0xEF;
                return 1;
            }
        }
        return 0;
    }
    st = S32(t, 0x4);
    if (st == 1 || st == 2) {
        if (fn_80148418() != 0) return 0;
        if (!(W32(t, 0x0) & 0x10000) && W32(t, 0x2C) != W32(DP(u8, W32(t, 0x24)), 0x110)) S32(t, 0x4) = 0xEF;
    } else if (st == 0xF0) {
        if (fn_80148418() != 0) return 0;
    }
    switch (S32(t, 0x4)) {
    case 0: {
        u32 cur = GADDR(F_LoadMalloc(lbl_80222BA8, (u32)S16(t, 0x38) * (W32(t, 0x34) * 0xCu))); /* mullw */

        W32(t, 0x30) = cur;
        for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
            W32(DP(u8, o), 0x34) = cur;
            cur += (u32)(S16(t, 0x38) * 0xC);
        }
        for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
            u8* p = DP(u8, o);

            PSMTXMultVec(DP(f32, W32(p, 0x38)), p + 0x10, p + 0x1C);
            S16(p, 0x3C) = (s16)(S16(p, 0x3C) + 1);
            S16(p, 0x3E) = (s16)(S16(p, 0x3E) + 1);
        }
        S32(t, 0x4) = 1;
    }
        /* fallthrough */
    case 1:
        for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
            u8* p = DP(u8, o);
            u8* e;

            CPY32(p, 0x28, p, 0x1C);
            CPY32(p, 0x2C, p, 0x20);
            CPY32(p, 0x30, p, 0x24);
            PSMTXMultVec(DP(f32, W32(p, 0x38)), p + 0x10, p + 0x1C);
            e = DP(u8, W32(p, 0x34));
            CPY32(e, 0x0, p, 0x1C);
            CPY32(e, 0x4, p, 0x20);
            CPY32(e, 0x8, p, 0x24);
        }
        r = S16(t, 0x3C) - 1;
        S16(t, 0x3C) = (s16)r;
        if ((s16)r > 0) break;
        S32(t, 0x4) = 2;
        /* fallthrough */
    case 2:
        for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
            u8* p = DP(u8, o);

            CPY32(p, 0x28, p, 0x1C);
            CPY32(p, 0x2C, p, 0x20);
            CPY32(p, 0x30, p, 0x24);
            PSMTXMultVec(DP(f32, W32(p, 0x38)), p + 0x10, p + 0x1C);
            fn_80150494(t, p);
        }
        r = S16(t, 0x3E);
        if (r > -1) {
            S16(t, 0x3E) = (s16)(r - 1);
            if ((s16)(r - 1) <= 0) S32(t, 0x4) = 0xEF;
        }
        break;
    case 0xEF:
        S32(t, 0x4) = 0xF0;
        S16(t, 0x3E) = (s16)W32(t, 0x44);
        /* fallthrough */
    case 0xF0:
        F32(t, 0x48) = PPC_FDIVS((f32)S16(t, 0x3E), (f32)S32(t, 0x44));
        r = S16(t, 0x3E) - 1;
        S16(t, 0x3E) = (s16)r;
        if ((s16)r >= 0) break;
        S32(t, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x8)));
        S32(t, 0x4) = -1;
        break;
    }
    return 0;
}

/* liberador de los datos de usuario del GObj de fn_80150DEC: cada nodo (desde +0x14 hasta el centinela, dueño 1) a la
 * cabeza de la lista libre del pool de nodos (bloque = dueño − 4; el pool se relee en cada vuelta), el bloque de los
 * anillos (+0x30, si lo hay) y la tarea */
void fn_80150D7C(void* data) {
    u8* t = (u8*)data;
    u32 l = W32(t, 0x14);
    u32 o;

    while ((o = W32(DP(u8, l), 0x0)) != 1) {
        u8* pool = DP(u8, lbl_8027732C.v);

        W32(DP(u8, o - 4), 0x0) = W32(pool, 0x0);
        W32(pool, 0x0) = o - 4;
        l = W32(DP(u8, l), 0x8);
    }
    if (W32(t, 0x30) != 0) SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, W32(t, 0x30)));
    TskFree(data);
}

/* crear el efecto: tarea T (fn_801509F4, prioridad 0x10) del pool lbl_80277360 (NULL si no queda), a 0, con el centinela
 * vacío; con personaje, +0x24/+0x28/+0x2C = él, su +0x4 + 0x3E8 y su modelo; sin él, el flag 0x10000; +0x38/+0x3A = a/b
 * (s16), +0x44 = a/2 (con signo), +0x48 = 1.0. Después, hasta n nodos (cmpw) del pool de nodos (para al primer fallo),
 * cada uno a 0 desde su enlace (0x3C B) y al principio de la lista, con +0x34 + 1. Sin nodos, libera T y devuelve NULL
 * (sin GObj). Si no, GObj 0x8000 (p_link 0x1E) con el dibujo fn_801502A8 (gx_link 0x19, prioridad 0xFF) y T como datos
 * con el liberador fn_80150D7C, y devuelve T. */
void* fn_80150DEC(void* chr, s32 n, s32 a, s32 b) {
    u8* t;
    HSD_GObj* g;
    s32 i;

    t = (u8*)fn_80014F24(0x10, GFNP(fn_801509F4), DP(void, lbl_80277360.v));
    if (t == NULL) return NULL;
    memset(t, 0, 0x58);
    W32(t, 0xC) = 1;
    W32(t, 0x10) = GADDR(t) + 0xC;
    W32(t, 0x14) = GADDR(t) + 0xC;
    if (chr != NULL) {
        W32(t, 0x24) = GADDR(chr);
        W32(t, 0x28) = W32(chr, 0x4) + 0x3E8;
        W32(t, 0x2C) = W32(chr, 0x110);
    } else {
        W32(t, 0x0) = W32(t, 0x0) | 0x10000;
    }
    S16(t, 0x38) = (s16)a;
    S16(t, 0x3A) = (s16)b;
    S32(t, 0x44) = a / 2;
    F32(t, 0x48) = lbl_8027B200.v;
    for (i = 0; i < n; i++) {
        u8* pool = DP(u8, lbl_8027732C.v);
        u32 blk = W32(pool, 0x0);
        u32 p, e;

        if (blk == 0) {
            p = 0;
        } else {
            W32(pool, 0x0) = W32(DP(u8, blk), 0x0);
            p = blk + 4;
        }
        if (p == 0) break;
        e = p + 4;
        memset(DP(void, e), 0, 0x3C);
        W32(DP(u8, W32(t, 0x14)), 0x4) = e;
        W32(DP(u8, p), 0x4) = p;
        W32(DP(u8, p), 0x8) = GADDR(t) + 0xC;
        W32(DP(u8, p), 0xC) = W32(t, 0x14);
        W32(t, 0x14) = e;
        W32(t, 0x34) = W32(t, 0x34) + 1;
    }
    if (W32(t, 0x34) == 0) {
        TskFree(t);
        return NULL;
    }
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_801502A8), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_80150D7C), t);
    W32(t, 0x8) = GADDR(g);
    return t;
}

/* RKO (15/10/26 14:28) — T5.65 (cuerda): los dibujos GX de los efectos de esta TU, desde el asm. Son los callbacks de
 * dibujo (gx_link) de los GObj que crean fn_80156BFC (cuerda: fn_80155DFC), fn_80154B18 (cinta: fn_80153BD8),
 * fn_80151A70 (onda de pantalla: fn_80151500) y fn_80150DEC (rayo: fn_801502A8); con sus tareas ya en C (T5.64) los
 * efectos vivían sin dibujarse. Todos siguen el mismo esquema: estado de GX del efecto (fn_80147F94 con los flags de T y
 * un modo), descriptores de vértice directos en el VAT 0 (posición f32, color RGBA8 y, si la hay, coordenada de textura
 * f32), tiras de triángulos (GXBegin 0x98) escritas en la FIFO de GX (0xCC008000), culling 2 y HSD_StateInvalidate(-1).
 * Las escrituras en la FIFO van por drw_fifo_u8/drw_fifo_f32 (shims nulos: en el port no se dibuja; ppcdiff --fifo las
 * compara con las del asm). Sumas, restas, productos y cocientes con el orden de frA (ppcfp.h), fctiwz con PPC_FCTIWZ y
 * los int → float del asm (xoris + 0x4330…) son las conversiones de C. Las normalizaciones del asm (PSVECMag; fcmpu +
 * beq: si mide 0 no se divide y con NaN sí) dejan el vector como estaba cuando la longitud es 0. */
void GXClearVtxDesc(void);
void GXSetCullMode(s32 mode);
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXLoadTexObj(void* obj, u32 id);
void GXGetProjectionv(f32* p);
void GXGetViewportv(f32* vp);
void GXProject(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);
void HSD_StateInvalidate(int mask);
f32* HSD_CObjGetInvViewingMtxPtr(void* cobj);
void PSMTXCopy(const f32* src, f32* dst);
void* fn_80085B2C(s32 cmd);
u8* fn_8004F570(u8* c);
void fn_800E592C(void* tex, s32 img, s32 tlut, s32 map, s32 wrap);
void fn_80147F94(u32 flags, s32 mode);
void fn_8014FDF0(void* tp, void* np, void* up);
void fn_80150FA0(void* tp);
void fn_80153844(void* tp, void* np, s32 pos);
void fn_80154CD0(void* tp);
void fn_801550BC(void* tp);
void fn_80155530(void* tp);
void fn_80155A3C(void* tp, void* cp, void* pp, void* ap, void* op);
void fn_80155C0C(void* tp, void* ap, void* bp);
void fn_80155DFC(void* gobj, int pass);
extern gu32 lbl_8027703C;          /* tabla de senos (f32; 0x4000 por vuelta) */
extern const gf32 lbl_8027B1F8;    /* 2.0 */
extern const gf32 lbl_8027B204;    /* 0.65 */
extern const gf32 lbl_8027B208;    /* 255.0 */
extern const gf32 lbl_8027B230;    /* 0.05 */
extern const gf32 lbl_8027B234;    /* 10430.378 (0x10000 / 2π) */
extern const gf32 lbl_8027B238;    /* 0.0625 */
extern const gf32 lbl_8027B23C;    /* -0.005 */
extern const gf32 lbl_8027B240;    /* 0.01 */
extern const gf32 lbl_8027B244;    /* 65536.0 */
extern const gf32 lbl_8027B2A8;    /* 255.0 */
extern const gf32 lbl_8027B2D0;    /* 0.0 */
extern const gf32 lbl_8027B2E8;    /* 0.033 */
extern const gf32 lbl_8027B2EC;    /* 640.0 */
extern const gf32 lbl_8027B2F0;    /* 480.0 */
extern const gf32 lbl_8027B2F4;    /* 0.008 */
extern const gf32 lbl_8027B2F8;    /* 360.0 */
extern const gf32 lbl_8027B2FC;    /* 182.04445 (0x10000 / 360) */
extern const gf64 lbl_8027B300;    /* 255.0 (doble) */
extern const gf32 lbl_8027B308;    /* 255.0 */

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void drw_fifo_u8(u8 v) { gxfifo_u8(v); }
static void drw_fifo_f32(f32 v) { gxfifo_f32(v); }

/* seno de la tabla lbl_8027703C con el índice del asm: (k + 2) & 0xFFFC, en bytes */
#define DRW_SIN(k) (DP(gf32, lbl_8027703C.v + (((u32)(k) + 2u) & 0xFFFCu))->v)

/* descriptores de vértice directos: posición (poscnt: 0 = xy, 1 = xyz) f32, color RGBA8 y, con tex, coordenada f32 */
static void drw_vtxfmt(int tex, int poscnt) {
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    if (tex) GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, poscnt, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    if (tex) GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
}

/* personaje que no se dibuja (el efecto que va con él tampoco): +0x130 con 0x80002, sin el bit 0 de +0x0 o con +0x868
 * > 0 (con signo); con bit148, además con el bit 0x400 de +0x148 (el rayo) */
static int drw_chr_hidden(u8* c, int bit148) {
    if (W32(c, 0x130) & 0x80002) return 1;
    if (bit148 && (W32(c, 0x148) & 0x400)) return 1;
    if (!(W32(c, 0x0) & 1)) return 1;
    return S32(c, 0x868) > 0;
}

/* ---- la cuerda de fn_80156BFC (T: ver fn_8015609C) ---- */

/* punto i de la curva de la cuerda (T+0x1B4, 30 puntos de 0xC B) */
#define ROPE_CV(t, i) ((t) + 0x1B4 + (i) * 0xC)

/* color inicial a (RGBA de T+0x354, uno por byte) y paso b por punto: (fctiwz(byte de T+0x358 − a) / 30, división
 * entera con signo como el mulhw del asm), en floats; primero las cuatro de a y después cada b con su a releída */
void fn_80155C0C(void* tp, void* ap, void* bp) {
    u8* t = (u8*)tp;
    gf32* a = (gf32*)ap;
    gf32* b = (gf32*)bp;
    s32 k;

    for (k = 0; k < 4; k++) a[k].v = (f32)((W32(t, 0x354) >> (24 - 8 * k)) & 0xFFu);
    for (k = 0; k < 4; k++) {
        f32 e = (f32)((W32(t, 0x358) >> (24 - 8 * k)) & 0xFFu);

        b[k].v = (f32)(PPC_FCTIWZ(PPC_FSUBS(e, a[k].v)) / 30);
    }
}

/* color o (4 floats) del punto p de la cuerda desde el color a. Con el flag 0x20000, brillo según la dirección de la
 * cámara cam a p: d = normal(p − cam), k = fctiwz(182.04·(360·d.x + 360·d.z)) y cada componente (alfa incluido)
 * a + (fctiwz(frsp(255·|sen k|)) ^ 0xFF), sin pasar de 255 (fcmpo + ble: un NaN se queda). Sin él, el RGB de a (copia
 * lfs/stfs) y alfa = a.a · T+0x30. */
void fn_80155A3C(void* tp, void* cp, void* pp, void* ap, void* op) {
    u8* t = (u8*)tp;
    gf32* c = (gf32*)cp;
    gf32* p = (gf32*)pp;
    gf32* a = (gf32*)ap;
    gf32* o = (gf32*)op;
    s32 k;

    if (W32(t, 0x0) & 0x20000) {
        gf32 d[3];
        f32 m, add;

        d[0].v = PPC_FSUBS(p[0].v, c[0].v);
        d[1].v = PPC_FSUBS(p[1].v, c[1].v);
        d[2].v = PPC_FSUBS(p[2].v, c[2].v);
        m = PSVECMag((void*)d);
        if (!(lbl_8027B2D0.v == m)) {
            f32 inv = PPC_FDIVS(lbl_8027B2D4.v, m);

            d[0].v = PPC_FMULS(d[0].v, inv);
            d[1].v = PPC_FMULS(d[1].v, inv);
            d[2].v = PPC_FMULS(d[2].v, inv);
        }
        k = PPC_FCTIWZ(PPC_FMULS(lbl_8027B2FC.v,
                                 PPC_FMADDS(lbl_8027B2F8.v, d[0].v, PPC_FMULS(lbl_8027B2F8.v, d[2].v))));
        add = (f32)(PPC_FCTIWZ(PPC_FRSP(lbl_8027B300.v * (f64)fabsf(DRW_SIN(k)))) ^ 0xFF);   /* fabs + fmul doble */
        for (k = 0; k < 4; k++) {
            o[k].v = PPC_FADDS(a[k].v, add);
            if (o[k].v > lbl_8027B308.v) o[k].v = lbl_8027B308.v;
        }
    } else {
        CPY32(o, 0x0, a, 0x0);
        CPY32(o, 0x4, a, 0x4);
        CPY32(o, 0x8, a, 0x8);
        o[3].v = PPC_FMULS(a[3].v, F32(t, 0x30));
    }
}

/* desplazamiento d del punto i de la curva: dirección del tramo (P[1] − P[0] en el primero; si no, P[i] − P[i−1]),
 * normalizada, × el eje z de la cámara ax (fmsubs) y por el ancho T+0x340 + i/30 · (T+0x344 − T+0x340) */
static void rope_offset(u8* t, s32 i, const f32* ax, gf32* d) {
    u8* p = ROPE_CV(t, i);
    u8* q = ROPE_CV(t, i == 0 ? 1 : i - 1);
    f32 m, x, y, z, u, w;

    if (i == 0) {
        d[0].v = PPC_FSUBS(F32(q, 0x0), F32(p, 0x0));
        d[1].v = PPC_FSUBS(F32(q, 0x4), F32(p, 0x4));
        d[2].v = PPC_FSUBS(F32(q, 0x8), F32(p, 0x8));
    } else {
        d[0].v = PPC_FSUBS(F32(p, 0x0), F32(q, 0x0));
        d[1].v = PPC_FSUBS(F32(p, 0x4), F32(q, 0x4));
        d[2].v = PPC_FSUBS(F32(p, 0x8), F32(q, 0x8));
    }
    m = PSVECMag((void*)d);
    if (!(lbl_8027B2D0.v == m)) {
        f32 inv = PPC_FDIVS(lbl_8027B2D4.v, m);

        d[0].v = PPC_FMULS(d[0].v, inv);
        d[1].v = PPC_FMULS(d[1].v, inv);
        d[2].v = PPC_FMULS(d[2].v, inv);
    }
    x = d[0].v;
    y = d[1].v;
    z = d[2].v;
    u = PPC_FDIVS((f32)i, lbl_8027B2D8.v);
    w = PPC_FMADDS(u, PPC_FSUBS(F32(t, 0x344), F32(t, 0x340)), F32(t, 0x340));
    d[0].v = PPC_FMULS(PPC_FMSUBS(y, ax[2], PPC_FMULS(z, ax[1])), w);
    d[1].v = PPC_FMULS(PPC_FMSUBS(z, ax[0], PPC_FMULS(x, ax[2])), w);
    d[2].v = PPC_FMULS(PPC_FMSUBS(x, ax[1], PPC_FMULS(y, ax[0])), w);
}

/* un vértice de la cuerda: posición y color c (fctiwz de cada componente; alfa = fctiwz(c.a · T+0x30)) */
static void rope_vtx(u8* t, f32 x, f32 y, f32 z, const gf32* c) {
    drw_fifo_f32(x);
    drw_fifo_f32(y);
    drw_fifo_f32(z);
    drw_fifo_u8((u8)PPC_FCTIWZ(c[0].v));
    drw_fifo_u8((u8)PPC_FCTIWZ(c[1].v));
    drw_fifo_u8((u8)PPC_FCTIWZ(c[2].v));
    drw_fifo_u8((u8)PPC_FCTIWZ(PPC_FMULS(c[3].v, F32(t, 0x30))));
}

/* inversa de la matriz de vista de la cámara actual en m; ax = su columna 2 (eje z de la cámara) */
static void rope_invview(gf32* m, f32* ax) {
    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(HSD_CObjGetCurrent()), (f32*)(void*)m);
    ax[0] = m[2].v;
    ax[1] = m[6].v;
    ax[2] = m[10].v;
}

/* posición de la cámara (columna 3 de la inversa), copia lfs/stfs; el asm la reescribe en cada punto */
#define ROPE_CAM(cam, m) (CPY32(cam, 0x0, m, 0xC), CPY32(cam, 0x4, m, 0x1C), CPY32(cam, 0x8, m, 0x2C))

/* la cuerda sin textura: 30 parejas de vértices P ± d (rope_offset) con el color de fn_80155A3C desde a, que avanza b
 * por punto (fn_80155C0C) */
void fn_80154CD0(void* tp) {
    u8* t = (u8*)tp;
    gf32 m[12], a[4], b[4], col[4], cam[3], d[3];
    f32 ax[3];
    s32 i, k;

    rope_invview(m, ax);
    fn_80155C0C(t, (void*)a, (void*)b);
    GXBegin(0x98, 0, 0x3C);
    for (i = 0; i < 30; i++) {
        u8* p = ROPE_CV(t, i);

        rope_offset(t, i, ax, d);
        ROPE_CAM(cam, m);
        fn_80155A3C(t, (void*)cam, p, (void*)a, (void*)col);
        rope_vtx(t, PPC_FADDS(F32(p, 0x0), d[0].v), PPC_FADDS(F32(p, 0x4), d[1].v), PPC_FADDS(F32(p, 0x8), d[2].v), col);
        rope_vtx(t, PPC_FSUBS(F32(p, 0x0), d[0].v), PPC_FSUBS(F32(p, 0x4), d[1].v), PPC_FSUBS(F32(p, 0x8), d[2].v), col);
        for (k = 0; k < 4; k++) a[k].v = PPC_FADDS(a[k].v, b[k].v);
    }
}

/* la cuerda con la textura del fichero: como fn_80154CD0 y, tras el color, (s, 0) en P + d y (s, 1) en P − d; s empieza
 * en 0 y avanza 0.033 por punto con el flag 0x40000 o, sin él, T+0x338 · la distancia al punto vecino (el siguiente en
 * el primero; si no, el anterior; fmadds) */
void fn_801550BC(void* tp) {
    u8* t = (u8*)tp;
    gf32 m[12], a[4], b[4], col[4], cam[3], d[3];
    f32 ax[3], s;
    s32 i, k;

    rope_invview(m, ax);
    fn_80155C0C(t, (void*)a, (void*)b);
    s = lbl_8027B2D0.v;
    GXBegin(0x98, 0, 0x3C);
    for (i = 0; i < 30; i++) {
        u8* p = ROPE_CV(t, i);

        rope_offset(t, i, ax, d);
        ROPE_CAM(cam, m);
        fn_80155A3C(t, (void*)cam, p, (void*)a, (void*)col);
        rope_vtx(t, PPC_FADDS(F32(p, 0x0), d[0].v), PPC_FADDS(F32(p, 0x4), d[1].v), PPC_FADDS(F32(p, 0x8), d[2].v), col);
        drw_fifo_f32(s);
        drw_fifo_f32(lbl_8027B2D0.v);
        rope_vtx(t, PPC_FSUBS(F32(p, 0x0), d[0].v), PPC_FSUBS(F32(p, 0x4), d[1].v), PPC_FSUBS(F32(p, 0x8), d[2].v), col);
        drw_fifo_f32(s);
        drw_fifo_f32(lbl_8027B2D4.v);
        for (k = 0; k < 4; k++) a[k].v = PPC_FADDS(a[k].v, b[k].v);
        if (W32(t, 0x0) & 0x40000) {
            s = PPC_FADDS(s, lbl_8027B2E8.v);
        } else {
            f32 dist = PSVECDistance(p, ROPE_CV(t, i == 0 ? 1 : i - 1));

            s = PPC_FMADDS(F32(t, 0x338), dist, s);
        }
    }
}

/* la cuerda con la copia de pantalla (fn_80085B2C 0xB): como fn_80154CD0 y, tras el color, la proyección del vértice
 * (GXProject con la matriz de vista de la cámara actual, la proyección y el viewport de GX) entre 640×480; con el flag
 * 0x10000, t − 0.008. HSD_CObjGetCurrent se pide dos veces, como el asm. sx/sy/sz los escribe siempre GXProject; a 0
 * como la pila del arnés de ppcdiff. */
void fn_80155530(void* tp) {
    u8* t = (u8*)tp;
    gf32 vm[12], pm[7], vp[6], m[12], a[4], b[4], col[4], cam[3], d[3];
    gf32 sx = {0}, sy = {0}, sz = {0};
    f32 ax[3];
    s32 i, k, h;

    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])(void*)vm);
    GXGetProjectionv((f32*)(void*)pm);
    GXGetViewportv((f32*)(void*)vp);
    rope_invview(m, ax);
    fn_80155C0C(t, (void*)a, (void*)b);
    GXBegin(0x98, 0, 0x3C);
    for (i = 0; i < 30; i++) {
        u8* p = ROPE_CV(t, i);

        rope_offset(t, i, ax, d);
        ROPE_CAM(cam, m);
        fn_80155A3C(t, (void*)cam, p, (void*)a, (void*)col);
        for (h = 0; h < 2; h++) {
            f32 x, y, z;

            if (h == 0) {
                x = PPC_FADDS(F32(p, 0x0), d[0].v);
                y = PPC_FADDS(F32(p, 0x4), d[1].v);
                z = PPC_FADDS(F32(p, 0x8), d[2].v);
            } else {
                x = PPC_FSUBS(F32(p, 0x0), d[0].v);
                y = PPC_FSUBS(F32(p, 0x4), d[1].v);
                z = PPC_FSUBS(F32(p, 0x8), d[2].v);
            }
            rope_vtx(t, x, y, z, col);
            GXProject(x, y, z, (void*)vm, (const f32*)(void*)pm, (const f32*)(void*)vp, (f32*)(void*)&sx,
                      (f32*)(void*)&sy, (f32*)(void*)&sz);
            drw_fifo_f32(PPC_FDIVS(sx.v, lbl_8027B2EC.v));
            if (W32(t, 0x0) & 0x10000) {
                drw_fifo_f32(PPC_FSUBS(PPC_FDIVS(sy.v, lbl_8027B2F0.v), lbl_8027B2F4.v));
            } else {
                drw_fifo_f32(PPC_FDIVS(sy.v, lbl_8027B2F0.v));
            }
        }
        for (k = 0; k < 4; k++) a[k].v = PPC_FADDS(a[k].v, b[k].v);
    }
}

/* dibujo de la cuerda (GObj de fn_80156BFC; T = sus datos de usuario): nada con T+0x4 = 0 ni, con el flag 0x800000, si
 * su personaje (+0xC) no se dibuja, ni, con 0x01000000, si no se dibuja su acompañante (fn_8004F570). Estado de GX con el
 * modo 9 y, según los flags (releídos): 0x800 → copia de pantalla (GXTexObj de 320×240 RGBA8 en la ranura 0,
 * fn_80155530); 0x1000 → textura T+0x18 del fichero T+0x10 (fn_800E592C, wrap 1, fn_801550BC); si no, sin textura
 * (fn_80154CD0). El pase no se mira. */
void fn_80155DFC(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));
    u32 f;

    (void)pass;
    if (S32(t, 0x4) == 0) return;
    f = W32(t, 0x0);
    if ((f & 0x800000) && W32(t, 0xC) != 0 && drw_chr_hidden(DP(u8, W32(t, 0xC)), 0)) return;
    if ((f & 0x01000000) && W32(t, 0xC) != 0) {
        u8* c = fn_8004F570(DP(u8, W32(t, 0xC)));

        if (c != NULL && drw_chr_hidden(c, 0)) return;
    }
    fn_80147F94(W32(t, 0x0), 9);
    f = W32(t, 0x0);
    if (f & 0x800) {
        u8 obj[0x20] __attribute__((aligned(8)));

        GXInitTexObj(obj, fn_80085B2C(0xB), 0x140, 0xF0, 4, 0, 0, 0);
        GXLoadTexObj(obj, 0);
        drw_vtxfmt(1, 1);
        fn_80155530(t);
    } else if (f & 0x1000) {
        fn_800E592C(DP(void, DP(gu32, W32(t, 0x10) + (W32(t, 0x14) << 2) + 4u)->v), S32(t, 0x18), S32(t, 0x18), 0, 1);
        drw_vtxfmt(1, 1);
        fn_801550BC(t);
    } else {
        drw_vtxfmt(0, 1);
        fn_80154CD0(t);
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* ---- la cinta de fn_80154B18 (T: ver fn_801543D0) ---- */

/* un vértice de la cinta: el punto e de un anillo, blanco con alfa a y coordenada (s, tc) */
static void rib_vtx(u8* e, u8 a, f32 s, f32 tc) {
    drw_fifo_f32(F32(e, 0x0));
    drw_fifo_f32(F32(e, 0x4));
    drw_fifo_f32(F32(e, 0x8));
    drw_fifo_u8(0xFF);
    drw_fifo_u8(0xFF);
    drw_fifo_u8(0xFF);
    drw_fifo_u8(a);
    drw_fifo_f32(s);
    drw_fifo_f32(tc);
}

/* la cinta de un nodo n desde la posición pos de sus anillos (A = +0x4C, B = +0x50; avanza módulo T+0x32, divw): con la
 * imagen 1 del fichero T+0x18, T+0x4C − 2 tramos de 4 vértices (A y B en pos con alfa a0 y s = 1, A y B en pos + 1 con
 * a1 y s = 0; t = 1 en A y 0 en B), con a0/a1 = fctiwz(T+0x48 · 255 · i/(T+0x4C − 2)) en i e i + 1; después, con la
 * imagen 0, un remate de 4 vértices igual en la posición final con los últimos a0/a1. Sin tramos (T+0x4C ≤ 2; su
 * llamador no lo deja pasar), el remate usaría el r31/r30 del llamador: aquí 0, como el arnés de ppcdiff. */
void fn_80153844(void* tp, void* np, s32 pos) {
    u8* t = (u8*)tp;
    u8* n = (u8*)np;
    f32 one = lbl_8027B2AC.v, zero = lbl_8027B2B0.v;
    s32 i, m, nx, a0 = 0, a1 = 0;

    fn_800E592C(DP(void, W32(DP(u8, W32(t, 0x18)), 0x4)), 1, 1, 0, 1);
    GXBegin(0x98, 0, (u16)((u32)(S16(t, 0x4C) - 2) << 2));
    for (i = 0; i < (m = S16(t, 0x4C) - 2); i++) {
        f32 al = F32(t, 0x48);

        a0 = PPC_FCTIWZ(PPC_FMULS(al, PPC_FMULS(lbl_8027B2A8.v, PPC_FDIVS((f32)i, (f32)m))));
        a1 = PPC_FCTIWZ(PPC_FMULS(al, PPC_FMULS(lbl_8027B2A8.v, PPC_FDIVS((f32)(i + 1), (f32)m))));
        rib_vtx(RIB_PT(W32(n, 0x4C), pos), (u8)a0, one, one);
        rib_vtx(RIB_PT(W32(n, 0x50), pos), (u8)a0, one, zero);
        nx = PPC_MODW(pos + 1, S16(t, 0x32));
        rib_vtx(RIB_PT(W32(n, 0x4C), nx), (u8)a1, zero, one);
        rib_vtx(RIB_PT(W32(n, 0x50), nx), (u8)a1, zero, zero);
        pos = PPC_MODW(pos + 1, S16(t, 0x32));
    }
    fn_800E592C(DP(void, W32(DP(u8, W32(t, 0x18)), 0x4)), 0, 0, 0, 1);
    GXBegin(0x98, 0, 4);
    rib_vtx(RIB_PT(W32(n, 0x4C), pos), (u8)a0, one, one);
    rib_vtx(RIB_PT(W32(n, 0x50), pos), (u8)a0, one, zero);
    nx = PPC_MODW(pos + 1, S16(t, 0x32));
    rib_vtx(RIB_PT(W32(n, 0x4C), nx), (u8)a1, zero, one);
    rib_vtx(RIB_PT(W32(n, 0x50), nx), (u8)a1, zero, zero);
}

/* dibujo de la cinta (GObj de fn_80154B18): con T+0x4 > 1 y más de 2 puntos válidos (T+0x4C), estado de GX con el modo
 * 6, posición, color y textura, y cada nodo (fn_80153844) desde (T+0x4E + 1) mod T+0x32 con el anillo lleno (T+0x4C ≥
 * T+0x32) o desde 1 */
void fn_80153BD8(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));
    u32 l, o;
    s32 pos;

    (void)pass;
    if (S32(t, 0x4) <= 1) return;
    if (S16(t, 0x4C) <= 2) return;
    fn_80147F94(W32(t, 0x0), 6);
    drw_vtxfmt(1, 1);
    if (S16(t, 0x4C) < S16(t, 0x32)) {
        pos = 1;
    } else {
        pos = PPC_MODW(S16(t, 0x4E) + 1, S16(t, 0x32));
    }
    for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) fn_80153844(t, DP(void, o), pos);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* ---- la onda de pantalla de fn_80151A70 (T: ver fn_80151714) ---- */

/* ángulo de la tabla de senos: fctiwz(10430.378 · (T+oa · x + T+ob)) */
static s32 wave_ang(u8* t, u32 oa, u32 ob, f32 x) {
    return PPC_FCTIWZ(PPC_FMULS(lbl_8027B234.v, PPC_FMADDS(F32(t, oa), x, F32(t, ob))));
}

/* temblor con el flag 0x20000: −0.005 + 0.01 · azar con signo / 65536 */
static f32 wave_jit(void) {
    return PPC_FADDS(lbl_8027B23C.v, PPC_FDIVS(PPC_FMULS(lbl_8027B240.v, (f32)(s32)HSD_Rand()), lbl_8027B244.v));
}

/* un vértice de la malla: posición de pantalla (x, y), color T+0x7C..+0x7E con alfa fctiwz(T+0x7F · T+0x38) y (s, tc) */
static void wave_vtx(u8* t, s32 x, s32 y, f32 s, f32 tc) {
    drw_fifo_f32((f32)x);
    drw_fifo_f32((f32)y);
    drw_fifo_u8(t[0x7C]);
    drw_fifo_u8(t[0x7D]);
    drw_fifo_u8(t[0x7E]);
    drw_fifo_u8((u8)PPC_FCTIWZ(PPC_FMULS((f32)t[0x7F], F32(t, 0x38))));
    drw_fifo_f32(s);
    drw_fifo_f32(tc);
}

/* la malla de 16 filas × 21 columnas sobre la copia de pantalla (32×30 píxeles por celda; una tira de 42 vértices por
 * fila): en (j, r), s = 0.05·j + T+0x5C·sen(T+0x6C·j + T+0x3C) + T+0x60·sen(T+0x70·r + T+0x40) y t = 0.0625·r +
 * T+0x64·sen(T+0x74·r + T+0x44) + T+0x68·sen(T+0x78·j + T+0x48) (ángulos de wave_ang; fmadds en el orden del asm),
 * con el temblor de wave_jit en s y en t si está el flag 0x20000; arriba la fila r y abajo r + 1 */
void fn_80150FA0(void* tp) {
    u8* t = (u8*)tp;
    s32 r, j;

    for (r = 0; r < 16; r++) {
        GXBegin(0x98, 0, 0x2A);
        for (j = 0; j < 21; j++) {
            f32 fj = (f32)j, fr = (f32)r, fr1 = (f32)(r + 1);
            f32 s0 = PPC_FMULS(lbl_8027B230.v, fj), s, v;
            s32 a1 = wave_ang(t, 0x6C, 0x3C, fj), a4 = wave_ang(t, 0x78, 0x48, fj);

            s = PPC_FMADDS(F32(t, 0x60), DRW_SIN(wave_ang(t, 0x70, 0x40, fr)), PPC_FMADDS(F32(t, 0x5C), DRW_SIN(a1), s0));
            v = PPC_FMADDS(F32(t, 0x68), DRW_SIN(a4),
                           PPC_FMADDS(lbl_8027B238.v, fr, PPC_FMULS(F32(t, 0x64), DRW_SIN(wave_ang(t, 0x74, 0x44, fr)))));
            if (W32(t, 0x0) & 0x20000) {
                s = PPC_FADDS(s, wave_jit());
                v = PPC_FADDS(v, wave_jit());
            }
            wave_vtx(t, 0x20 * j, 0x1E * r, s, v);
            s = PPC_FMADDS(F32(t, 0x60), DRW_SIN(wave_ang(t, 0x70, 0x40, fr1)), PPC_FMADDS(F32(t, 0x5C), DRW_SIN(a1), s0));
            v = PPC_FMADDS(F32(t, 0x68), DRW_SIN(a4),
                           PPC_FMADDS(lbl_8027B238.v, fr1, PPC_FMULS(F32(t, 0x64), DRW_SIN(wave_ang(t, 0x74, 0x44, fr1)))));
            if (W32(t, 0x0) & 0x20000) {
                s = PPC_FADDS(s, wave_jit());
                v = PPC_FADDS(v, wave_jit());
            }
            wave_vtx(t, 0x20 * j, 0x1E * (r + 1), s, v);
        }
    }
}

/* dibujo de la onda (GObj de fn_80151A70): con T+0x4 ≠ 0, estado de GX con el modo 0xB, la copia de pantalla
 * (fn_80085B2C 0xB, 320×240 RGBA8) en la ranura 0, posición xy, color y textura, y la malla (fn_80150FA0) */
void fn_80151500(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));
    u8 obj[0x20] __attribute__((aligned(8)));

    (void)pass;
    if (S32(t, 0x4) == 0) return;
    fn_80147F94(W32(t, 0x0), 0xB);
    GXInitTexObj(obj, fn_80085B2C(0xB), 0x140, 0xF0, 4, 0, 0, 0);
    GXLoadTexObj(obj, 0);
    drw_vtxfmt(1, 0);
    fn_80150FA0(t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* ---- el rayo de fn_80150DEC (T: ver fn_801509F4) ---- */

/* el rayo de un nodo n (anillo +0x34 de T+0x38 puntos; válidos +0x3C, posición +0x3E) visto en la dirección u: con el
 * anillo lleno, n − 1 tramos desde (+0x3E + 1) mod T+0x38; si no, n desde 0; una tira de 2·(tramos + 1) vértices. Por
 * tramo de p (actual) a q (siguiente): dirección e = normal(p − q), m = normal(e × u) (fmsubs) y los bordes p ± m·T+0x4C,
 * blancos con alfa fctiwz(T+0x48 · 255 · i/(+0x3C − 1)) y coordenada (s, 0) / (s, 1). s alterna entre 0 y z: en los
 * tramos pares, z = 0.65·0.65·|p − q|/(2·T+0x4C) entre 0 y 0.65 (fcmpo: NaN se queda) y s = 0, y tras cada tramo s y z
 * se cambian con las restas del asm (z − s, z − (z − s), suma). Remate en el último q con alfa 0. e y m se quedan como
 * estaban si miden 0: e es la ranura r1+0x14 de la pila, donde el asm guarda también el borde B, y m la r1+0x2C (ver
 * BoltStk). Sin tramos, el remate usaría r27 y f27 del llamador (los restaura al salir): aquí 0, como el arnés. */
typedef struct BoltStk {
    gf32 eb[3];   /* r1+0x14: e normalizada y el borde B (al salir, el B del remate) */
    gf32 m[3];    /* r1+0x2C: m (solo se escribe si e × u no mide 0) */
} BoltStk;

/* lo que deja una llamada en esas dos ranuras lo lee la siguiente desde el mismo llamador (el marco cae en el mismo
 * sitio y entre llamadas fn_801502A8 no llama a nada más): fn_801502A8 lleva un BoltStk de nodo en nodo, que empieza
 * a 0 (en la consola, restos de las llamadas a GX de antes; en el arnés, la pila a 0); fn_8014FDF0 suelta empieza con 0 */
static void bolt_draw(u8* t, u8* n, const gf32* u, BoltStk* st) {
    gf32 d[3], c[3];
    gf32* eb = st->eb;
    gf32* m = st->m;
    f32 w2, w, nw, s = 0.0f, z = 0.0f;
    s32 cnt, last, cur, nx = 0, i, k;

    cnt = S16(n, 0x3C);
    if (cnt == S16(t, 0x38)) {
        last = cnt - 1;
        cur = PPC_MODW(S16(n, 0x3E) + 1, S16(t, 0x38));
        GXBegin(0x98, 0, (u16)((u32)cnt << 1));
    } else {
        last = cnt;
        cur = 0;
        GXBegin(0x98, 0, (u16)((u32)(cnt + 1) << 1));
    }
    w2 = PPC_FMULS(lbl_8027B1F8.v, F32(t, 0x4C));
    for (i = 0; i < last; i++) {
        u8* p;
        u8* q;
        f32 mg;
        gf32 a[3];
        u8 al;

        nx = PPC_MODW(cur + 1, S16(t, 0x38));
        p = DP(u8, W32(n, 0x34) + (u32)cur * 0xCu);
        q = DP(u8, W32(n, 0x34) + (u32)nx * 0xCu);
        d[0].v = PPC_FSUBS(F32(p, 0x0), F32(q, 0x0));
        d[1].v = PPC_FSUBS(F32(p, 0x4), F32(q, 0x4));
        d[2].v = PPC_FSUBS(F32(p, 0x8), F32(q, 0x8));
        mg = PSVECMag((void*)d);
        if (!(lbl_8027B1FC.v == mg)) {
            f32 inv = PPC_FDIVS(lbl_8027B200.v, mg);

            for (k = 0; k < 3; k++) eb[k].v = PPC_FMULS(d[k].v, inv);
        }
        c[0].v = PPC_FMSUBS(eb[1].v, u[2].v, PPC_FMULS(eb[2].v, u[1].v));
        c[2].v = PPC_FMSUBS(eb[0].v, u[1].v, PPC_FMULS(eb[1].v, u[0].v));
        c[1].v = PPC_FMSUBS(eb[2].v, u[0].v, PPC_FMULS(eb[0].v, u[2].v));
        mg = PSVECMag((void*)c);
        if (!(lbl_8027B1FC.v == mg)) {
            f32 inv = PPC_FDIVS(lbl_8027B200.v, mg);

            for (k = 0; k < 3; k++) m[k].v = PPC_FMULS(c[k].v, inv);
        }
        w = F32(t, 0x4C);
        nw = -w;   /* fneg */
        p = DP(u8, W32(n, 0x34) + (u32)cur * 0xCu);
        for (k = 0; k < 3; k++) {
            f32 pk = F32(p, 4 * k);

            a[k].v = PPC_FADDS(PPC_FMULS(m[k].v, w), pk);
            eb[k].v = PPC_FADDS(PPC_FMULS(m[k].v, nw), pk);
        }
        cur = nx;
        if ((i & 1) == 0) {
            f32 x = PPC_FMULS(lbl_8027B204.v, PPC_FMULS(lbl_8027B204.v, PPC_FDIVS(PSVECMag((void*)d), w2)));

            s = lbl_8027B1FC.v;
            if (x < s) {
                x = s;
            } else if (x > lbl_8027B204.v) {
                x = lbl_8027B204.v;
            }
            z = PPC_FADDS(s, x);
        }
        al = (u8)PPC_FCTIWZ(PPC_FMULS(F32(t, 0x48), PPC_FMULS(lbl_8027B208.v,
                                                               PPC_FDIVS((f32)i, (f32)(S16(n, 0x3C) - 1)))));
        rib_vtx((u8*)(void*)a, al, s, lbl_8027B1FC.v);
        rib_vtx((u8*)(void*)eb, al, s, lbl_8027B200.v);
        {
            f32 x = PPC_FSUBS(z, s);

            z = PPC_FSUBS(z, x);
            s = PPC_FADDS(x, z);
        }
    }
    w = F32(t, 0x4C);
    nw = -w;
    {
        u8* q = DP(u8, W32(n, 0x34) + (u32)nx * 0xCu);
        gf32 a[3], b[3];

        for (k = 0; k < 3; k++) {
            f32 qk = F32(q, 4 * k);

            a[k].v = PPC_FADDS(PPC_FMULS(m[k].v, w), qk);
            b[k].v = PPC_FADDS(PPC_FMULS(m[k].v, nw), qk);
        }
        rib_vtx((u8*)(void*)a, 0, s, lbl_8027B1FC.v);
        rib_vtx((u8*)(void*)b, 0, s, lbl_8027B200.v);
        memcpy(eb, b, sizeof(b));   /* el asm deja el B del remate en r1+0x14 */
    }
}

void fn_8014FDF0(void* tp, void* np, void* up) {
    BoltStk st;

    memset(&st, 0, sizeof(st));
    bolt_draw((u8*)tp, (u8*)np, (const gf32*)up, &st);
}

/* dibujo del rayo (GObj de fn_80150DEC): pide la cámara actual y, con T+0x4 > 1 (y, con el flag 0x40000, si su
 * personaje T+0x24 se dibuja), estado de GX con el modo 7, u = normal(ojo − interés) de la cámara (WObj +0x24/+0x28,
 * posición en +0xC), la textura T+0x20 de la entrada T+0x1C del fichero T+0x18 (fn_800E592C, wrap 1), posición, color y
 * textura, y el rayo de cada nodo con más de 3 puntos válidos (fn_8014FDF0, con la pila que deja cada llamada para la
 * siguiente: bolt_draw) */
void fn_801502A8(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));
    u8* cobj = (u8*)HSD_CObjGetCurrent();
    gf32 u[3];
    BoltStk st;
    u32 f, l, o;
    f32 mg;

    (void)pass;
    if (S32(t, 0x4) <= 1) return;
    f = W32(t, 0x0);
    if ((f & 0x40000) && W32(t, 0x24) != 0 && drw_chr_hidden(DP(u8, W32(t, 0x24)), 1)) return;
    fn_80147F94(f, 7);
    {
        u8* eye = DP(u8, W32(cobj, 0x24));
        u8* itr = DP(u8, W32(cobj, 0x28));

        u[0].v = PPC_FSUBS(F32(eye, 0xC), F32(itr, 0xC));
        u[1].v = PPC_FSUBS(F32(eye, 0x10), F32(itr, 0x10));
        u[2].v = PPC_FSUBS(F32(eye, 0x14), F32(itr, 0x14));
    }
    mg = PSVECMag((void*)u);
    if (!(lbl_8027B1FC.v == mg)) {
        f32 inv = PPC_FDIVS(lbl_8027B200.v, mg);

        u[0].v = PPC_FMULS(u[0].v, inv);
        u[1].v = PPC_FMULS(u[1].v, inv);
        u[2].v = PPC_FMULS(u[2].v, inv);
    }
    fn_800E592C(DP(void, DP(gu32, W32(t, 0x18) + (W32(t, 0x1C) << 2) + 4u)->v), S32(t, 0x20), S32(t, 0x20), 0, 1);
    drw_vtxfmt(1, 1);
    memset(&st, 0, sizeof(st));
    for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
        if (S16(DP(u8, o), 0x3C) > 3) bolt_draw(t, DP(u8, o), u, &st);   /* fn_8014FDF0 con la pila que deja */
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* RKO (21/10/26 19:40) — T5.71 s2: el efecto de fn_8015376C (lo crea la VM de efectos de code_800e657c.c, que rellena
 * después +0x24…+0x12A4; 4 llamadas como stub en chr_ent_bou_kid, 1 en chr_vs_sik_cho y en la ejecución sin mando), su
 * tarea fn_801533F4 con su paso fn_80152D50 y su liberador call_zz_80014968_7, desde el asm; el dibujo fn_801527C4 (con
 * fn_801523A4…) sigue en stub. Una estela: T (0x12C4 B del pool lbl_8027735C): +0x4 flags (0x40000 inercia, 0x200000
 * avanzar +0x30 con +0x3C, 0x100000 «ya dio un paso este frame»), +0x8 estado, +0xC GObj, +0x10 personaje, +0x24 puntos
 * de los anillos (≤ 0x80), +0x28 pasos por frame, +0x2C matriz del hueco, +0x30 posición y +0x3C su velocidad, tres
 * anillos de 0x80 puntos de 0xC B (+0x48 borde, +0x648 normal, +0xC48 centro), +0x1248 dirección y +0x1254 la anterior,
 * +0x1260 desplazamiento en el hueco, +0x126C velocidad del centro, +0x1280 giro (ángulo de 16 bits en float), +0x1284
 * espera (s16), +0x1288 frames, +0x128C cuenta atrás (s16), +0x1290 id de evento, +0x1294 frames del aparecido, +0x1298
 * frames del desvanecido, +0x129C alfa, +0x12A0 velocidad de giro, +0x12A4 rozamiento. */
extern gu32 lbl_8027735C;          /* pool de tareas de fn_8015376C (0x12C4 B) */
extern const gf64 lbl_8027B268;    /* 2^52 + 2^31 (s32 → float) */
extern const gf32 lbl_8027B270;    /* 0.0 */
extern const gf32 lbl_8027B274;    /* 1.0 */
extern const gf64 lbl_8027B288;    /* 2^52 (u32 → float) */
extern const gf32 lbl_8027B290;    /* 0.75 */
extern const gf32 lbl_8027B294;    /* 65536/360 */
extern const gf32 lbl_8027B298;    /* 360/65536 */
extern const gf32 lbl_8027B29C;    /* 360.0 */
extern const gf32 lbl_8027B2A0;    /* 65536.0 */

void PSMTXIdentity(f32* m);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
f32 PSVECMag(const void* v);
void fn_8010FB5C(f32* m, s32 n, f32* v);
void fn_801100B8(f32* m, s32 n, s32 a);   /* code_8010a6ac.c */
void fn_801527C4(void* gobj, int pass);
void fn_80152D50(void* tp);
s32 fn_801533F4(void* data, u32 msg);
void call_zz_80014968_7(void* data);
void* fn_8015376C(void* chr, u32 flags);

/* copia de 3 palabras (lfs/stfs) de T+os a T+od */
#define TR_CPY3(t, od, os) (CPY32(t, (od), t, (os)), CPY32(t, (od) + 4, t, (os) + 4), CPY32(t, (od) + 8, t, (os) + 8))
/* desplazamiento del punto j del anillo r (dirección en 32 bits, mulli como el asm) */
#define TR_OFF(r, j) ((u32)(r) + (u32)(j) * 0xCu)
#define TR_W(t, o) (DP(gu32, GADDR(t) + (u32)(o))->v)

/* paso de la estela, +0x28 veces por frame (la cuenta se relee): los tres anillos se desplazan una posición (del punto
 * +0x24 − 1 al 1); en el primer paso, el centro nuevo (+0xC48) es el anterior más la velocidad frenada por +0x12A4 (con
 * inercia y estado > 1) o el punto del hueco (+0x30 con el flag 0x200000; si no, la matriz +0x2C por +0x1260), con
 * velocidad = nuevo − anterior; el centro de cada paso k se interpola entre el anterior y ese (k + 1)/+0x28 (fmadds).
 * Dirección +0x1248 = centro − anterior normalizado (si no se movió, la de antes); base de fn_8010FB5C(2, dirección)
 * girada +0x1280 alrededor de z (fn_801100B8): borde = centro + su eje y (rebajado un 75 % hacia el punto 1, fnmsubs) y
 * normal = el eje y. En el primer frame (+0x1288 = 0) el primer paso llena los anillos enteros. El giro avanza
 * 65536/360·+0x12A0/+0x28 (fctiwz) y vuelve 65536 atrás al pasar de 360°; con el flag 0x200000, +0x30 += +0x3C. */
void fn_80152D50(void* tp) {
    u8* t = (u8*)tp;
    f32 one = lbl_8027B274.v, zero = lbl_8027B270.v;
    f32 a0 = 0.0f, a1 = 0.0f, a2 = 0.0f, b0 = 0.0f, b1 = 0.0f, b2 = 0.0f;   /* sp+0x14 y sp+0x8 (del paso 0) */
    s32 k, j;

    for (k = 0; k < S32(t, 0x28); k++) {
        gf32 mx[12] = {{0}};   /* sp+0x2C */
        gf32 v[3];             /* sp+0x20 */
        s32 n = (s32)((u32)S32(t, 0x24) - 1u);

        for (j = n; j > 0; j--) {
            TR_W(t, TR_OFF(0x48, j)) = TR_W(t, TR_OFF(0x48, j - 1));
            TR_W(t, TR_OFF(0x4C, j)) = TR_W(t, TR_OFF(0x4C, j - 1));
            TR_W(t, TR_OFF(0x50, j)) = TR_W(t, TR_OFF(0x50, j - 1));
            TR_W(t, TR_OFF(0x648, j)) = TR_W(t, TR_OFF(0x648, j - 1));
            TR_W(t, TR_OFF(0x64C, j)) = TR_W(t, TR_OFF(0x64C, j - 1));
            TR_W(t, TR_OFF(0x650, j)) = TR_W(t, TR_OFF(0x650, j - 1));
            TR_W(t, TR_OFF(0xC48, j)) = TR_W(t, TR_OFF(0xC48, j - 1));
            TR_W(t, TR_OFF(0xC4C, j)) = TR_W(t, TR_OFF(0xC4C, j - 1));
            TR_W(t, TR_OFF(0xC50, j)) = TR_W(t, TR_OFF(0xC50, j - 1));
        }
        TR_CPY3(t, 0x1254, 0x1248);
        if (k == 0) {
            u32 fl = W32(t, 0x4);

            if ((fl & 0x40000) && S32(t, 0x8) > 1) {
                f32 d = F32(t, 0x12A4);

                F32(t, 0x126C) = PPC_FMULS(F32(t, 0x126C), d);
                F32(t, 0x1270) = PPC_FMULS(F32(t, 0x1270), d);
                F32(t, 0x1274) = PPC_FMULS(F32(t, 0x1274), d);
                F32(t, 0xC48) = PPC_FADDS(F32(t, 0xC48), F32(t, 0x126C));
                F32(t, 0xC4C) = PPC_FADDS(F32(t, 0xC4C), F32(t, 0x1270));
                F32(t, 0xC50) = PPC_FADDS(F32(t, 0xC50), F32(t, 0x1274));
            } else {
                if (fl & 0x200000) {
                    TR_CPY3(t, 0xC48, 0x30);
                } else {
                    PSMTXMultVec(DP(f32, W32(t, 0x2C)), t + 0x1260, t + 0xC48);
                }
                F32(t, 0x126C) = PPC_FSUBS(F32(t, 0xC48), F32(t, 0xC54));
                F32(t, 0x1270) = PPC_FSUBS(F32(t, 0xC4C), F32(t, 0xC58));
                F32(t, 0x1274) = PPC_FSUBS(F32(t, 0xC50), F32(t, 0xC5C));
            }
            a0 = F32(t, 0xC48);
            a1 = F32(t, 0xC4C);
            a2 = F32(t, 0xC50);
            b0 = F32(t, 0xC54);
            b1 = F32(t, 0xC58);
            b2 = F32(t, 0xC5C);
        }
        {
            f32 u = PPC_FDIVS(one, (f32)S32(t, 0x28));
            f32 w = PPC_FMULS(u, (f32)(s32)((u32)k + 1u));

            F32(t, 0xC48) = PPC_FMADDS(w, PPC_FSUBS(a0, b0), b0);
            F32(t, 0xC4C) = PPC_FMADDS(w, PPC_FSUBS(a1, b1), b1);
            F32(t, 0xC50) = PPC_FMADDS(w, PPC_FSUBS(a2, b2), b2);
        }
        if (!(F32(t, 0xC48) == F32(t, 0xC54) && F32(t, 0xC4C) == F32(t, 0xC58) && F32(t, 0xC50) == F32(t, 0xC5C))) {
            f32 m;

            F32(t, 0x1248) = PPC_FSUBS(F32(t, 0xC48), F32(t, 0xC54));
            F32(t, 0x124C) = PPC_FSUBS(F32(t, 0xC4C), F32(t, 0xC58));
            F32(t, 0x1250) = PPC_FSUBS(F32(t, 0xC50), F32(t, 0xC5C));
            m = PSVECMag(t + 0x1248);
            if (zero != m) {
                f32 r = PPC_FDIVS(one, m);

                F32(t, 0x1248) = PPC_FMULS(F32(t, 0x1248), r);
                F32(t, 0x124C) = PPC_FMULS(F32(t, 0x124C), r);
                F32(t, 0x1250) = PPC_FMULS(F32(t, 0x1250), r);
            }
        } else {
            TR_CPY3(t, 0x1248, 0x1254);
        }
        PSMTXIdentity((f32*)(void*)mx);
        fn_8010FB5C((f32*)(void*)mx, 2, (f32*)(void*)(t + 0x1248));
        fn_801100B8((f32*)(void*)mx, 2, PPC_FCTIWZ(F32(t, 0x1280)));
        v[0].v = zero;
        v[1].v = one;
        v[2].v = zero;
        PSMTXMultVecSR((f32*)(void*)mx, (void*)v, (void*)v);
        F32(t, 0x48) = PPC_FADDS(F32(t, 0xC48), v[0].v);
        F32(t, 0x4C) = PPC_FADDS(F32(t, 0xC4C), v[1].v);
        F32(t, 0x50) = PPC_FADDS(F32(t, 0xC50), v[2].v);
        W32(t, 0x648) = ((gu32*)mx)[1].v;
        W32(t, 0x64C) = ((gu32*)mx)[5].v;
        W32(t, 0x650) = ((gu32*)mx)[9].v;
        F32(t, 0x48) = PPC_FNMSUBS(lbl_8027B290.v, PPC_FSUBS(F32(t, 0x48), F32(t, 0x54)), F32(t, 0x48));
        F32(t, 0x4C) = PPC_FNMSUBS(lbl_8027B290.v, PPC_FSUBS(F32(t, 0x4C), F32(t, 0x58)), F32(t, 0x4C));
        F32(t, 0x50) = PPC_FNMSUBS(lbl_8027B290.v, PPC_FSUBS(F32(t, 0x50), F32(t, 0x5C)), F32(t, 0x50));
        if (W32(t, 0x1288) == 0 && k == 0) {
            for (j = 1; j < S32(t, 0x24); j++) {
                TR_W(t, TR_OFF(0x48, j)) = W32(t, 0x48);
                TR_W(t, TR_OFF(0x4C, j)) = W32(t, 0x4C);
                TR_W(t, TR_OFF(0x50, j)) = W32(t, 0x50);
                TR_W(t, TR_OFF(0x648, j)) = W32(t, 0x648);
                TR_W(t, TR_OFF(0x64C, j)) = W32(t, 0x64C);
                TR_W(t, TR_OFF(0x650, j)) = W32(t, 0x650);
                TR_W(t, TR_OFF(0xC48, j)) = W32(t, 0xC48);
                TR_W(t, TR_OFF(0xC4C, j)) = W32(t, 0xC4C);
                TR_W(t, TR_OFF(0xC50, j)) = W32(t, 0xC50);
            }
            TR_CPY3(t, 0x1254, 0x1248);
        }
        {
            f32 sp = F32(t, 0x12A0);

            if (zero != sp) {
                f32 a = F32(t, 0x1280);
                f32 q = PPC_FMULS(lbl_8027B294.v, PPC_FDIVS(sp, (f32)S32(t, 0x28)));

                F32(t, 0x1280) = PPC_FADDS(a, (f32)PPC_FCTIWZ(q));
            }
        }
        {
            f32 a = F32(t, 0x1280);

            if (PPC_FMULS(lbl_8027B298.v, a) >= lbl_8027B29C.v) F32(t, 0x1280) = PPC_FSUBS(a, lbl_8027B2A0.v);
        }
        if (W32(t, 0x4) & 0x200000) {
            F32(t, 0x30) = PPC_FADDS(F32(t, 0x30), F32(t, 0x3C));
            F32(t, 0x34) = PPC_FADDS(F32(t, 0x34), F32(t, 0x40));
            F32(t, 0x38) = PPC_FADDS(F32(t, 0x38), F32(t, 0x44));
        }
    }
}

/* tarea de la estela. Siempre quita el flag 0x100000. Mensajes: bit 0 → 0xF1 y 1; 0x800 (evento de escena) → si el id
 * (GameState+0x58) es 0x3E9, 0xF1; si no, solo si es el del personaje (+0x54 = su +0x4 + 0x3E8) y el de la estela
 * (+0x1290, cmplw): con +0x60 = 0, 0 → 0xF1 y 1 → 0xEF; con +0x60 ≠ 0, cuenta atrás = +0x60 y 0xF0 → 1; en los dos casos
 * se consume el mensaje (TskReciveMsg) y devuelve 1; otro mensaje, 0. Sin mensaje (fn_80148434 decide 0xEF/0xF1 salvo
 * en 0xF1, y fn_80148418 ≠ 0 = en pausa: no avanza): 0 → espera +0x1284 frames y pasa a 1; 1 → paso, alfa = frames /
 * +0x1294 (sin pasar de 1; 1.0 si +0x1294 ≤ 0), cuenta atrás (de -1 no baja) y a 0xEF al llegar a 0, frames + 1 y flag
 * 0x100000; 0xEF → 0xF0 con la cuenta del desvanecido (+0x1298) y el id a 0; 0xF0 → paso (si no lo dio ya), alfa =
 * cuenta / +0x1298 y, al bajar de 0, 0xF1; 0xF1 → borrar el GObj (el liberador libera T). Devuelve 0. */
s32 fn_801533F4(void* data, u32 msg) {
    u8* t = (u8*)data;
    s32 r;

    W32(t, 0x4) &= ~0x100000u;
    if (msg != 0) {
        u8* gs = lbl_8022342C;
        s32 ev;
        u32 c;

        if (msg & 1) {
            S32(t, 0x8) = 0xF1;
            return 1;
        }
        if (!(msg & 0x800)) return 0;
        ev = S32(gs, 0x58);
        if (ev == 0x3E9) {
            S32(t, 0x8) = 0xF1;
            TskReciveMsg();
            return 1;
        }
        c = W32(t, 0x10);
        if (c == 0) return 0;
        if (S32(gs, 0x54) != (s32)(W32(DP(u8, c), 0x4) + 0x3E8u)) return 0;
        if ((u32)ev != W32(t, 0x1290)) return 0;
        r = S32(gs, 0x60);
        if (r == 0) {
            s32 st = S32(t, 0x8);

            if (st == 1) {
                S32(t, 0x8) = 0xEF;
            } else if (st == 0) {
                S32(t, 0x8) = 0xF1;
            }
        } else {
            S16(t, 0x128C) = (s16)r;
            if (S32(t, 0x8) == 0xF0) S32(t, 0x8) = 1;
        }
        TskReciveMsg();
        return 1;
    }
    if (S32(t, 0x8) != 0xF1) {
        r = fn_80148434(DP(void, W32(t, 0x10)), t + 0x4);
        if (r == 1) S32(t, 0x8) = 0xEF;
        if (r == 2) S32(t, 0x8) = 0xF1;
    }
    switch (S32(t, 0x8)) {
    case 0:
        if (fn_80148418() != 0) return 0;
        r = (s16)(S16(t, 0x1284) - 1);
        S16(t, 0x1284) = (s16)r;
        if (r <= 0) S32(t, 0x8) = 1;
        if (S32(t, 0x8) == 0) return 0;
        /* fallthrough */
    case 1:
        if (fn_80148418() != 0) return 0;
        fn_80152D50(t);
        if (S32(t, 0x1294) > 0) {
            F32(t, 0x129C) = PPC_FDIVS((f32)W32(t, 0x1288), (f32)S32(t, 0x1294));
        } else {
            F32(t, 0x129C) = lbl_8027B274.v;
        }
        if (F32(t, 0x129C) > lbl_8027B274.v) F32(t, 0x129C) = lbl_8027B274.v;
        r = S16(t, 0x128C);
        if (r > -1) S16(t, 0x128C) = (s16)(r - 1);
        if (S16(t, 0x128C) == 0) S32(t, 0x8) = 0xEF;
        W32(t, 0x1288) = W32(t, 0x1288) + 1;
        W32(t, 0x4) |= 0x100000;
        if (S32(t, 0x8) == 1) return 0;
        /* fallthrough */
    case 0xEF:
        S32(t, 0x8) = 0xF0;
        S16(t, 0x128C) = (s16)W32(t, 0x1298);
        W32(t, 0x1290) = 0;
        /* fallthrough */
    case 0xF0:
        if (fn_80148418() != 0) return 0;
        if (!(W32(t, 0x4) & 0x100000)) fn_80152D50(t);
        F32(t, 0x129C) = PPC_FDIVS((f32)S16(t, 0x128C), (f32)S32(t, 0x1298));
        r = (s16)(S16(t, 0x128C) - 1);
        S16(t, 0x128C) = (s16)r;
        if (r < 0) S32(t, 0x8) = 0xF1;
        if (S32(t, 0x8) == 0xF0) return 0;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0xC)));
        break;
    }
    return 0;
}

/* liberador de los datos de usuario del GObj de fn_8015376C: la propia tarea */
void call_zz_80014968_7(void* data) {
    TskFree(data);
}

/* crear la estela: tarea T (fn_801533F4, prioridad 0x10) del pool lbl_8027735C (NULL si no queda), GObj 0x8000 (p_link
 * 0x1E) con el dibujo fn_801527C4 (gx_link 0x19, prioridad 0xFF) y T como datos con el liberador call_zz_80014968_7; T a
 * 0, +0xC = GObj, +0x4 = flags, +0x10 = personaje y alfa 1.0. Devuelve T. */
void* fn_8015376C(void* chr, u32 flags) {
    u8* t;
    HSD_GObj* g;

    t = (u8*)fn_80014F24(0x10, GFNP(fn_801533F4), DP(void, lbl_8027735C.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_801527C4), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_7), t);
    memset(t, 0, 0x12C4);
    W32(t, 0xC) = GADDR(g);
    W32(t, 0x4) = flags;
    W32(t, 0x10) = GADDR(chr);
    F32(t, 0x129C) = lbl_8027B274.v;
    return t;
}
/* RKO (21/10/26 20:01) — T5.71 s2: el dibujo de la estela de fn_8015376C (fn_801527C4, 87-348 llamadas como stub en
 * chr_vs_sik_cho, chr_ent_bou_kid y sin mando con su tarea en C) y sus ayudantes, desde el asm; mismo esquema que los
 * dibujos de T5.65 de arriba (drw_vtxfmt, drw_fifo_*). Si el estado (T+0x8) no es 0: estado de GX del efecto
 * (fn_80147F94(flags, 8)) y una tira de triángulos con dos vértices por punto distinto del anillo del borde: A ± B, con
 * A = centro + normal · (T+0x12B0 − dv·j) y B = dirección (centro − borde) · (T+0x12A8 − du·j) (fn_801529D4), color que
 * va de T+0x1278 a T+0x127C (RGBA, un byte por componente; el alfa × T+0x129C) y, según los flags: 0x800 → textura de la
 * pantalla (fn_80085B2C(0xB), 320×240) con coordenadas proyectadas (GXProject / 640 y / 480, + 0.02 con el flag 0x20000;
 * fn_801523A4); 0x1000 → la textura del efecto (fn_800E592C) con u = distancia recorrida por el borde × T+0x12B8 y v = 0/1
 * o ±T+0x12BC·ancho con el flag 0x10000 (fn_80151F7C); si no, solo color (fn_80151C50). Culling 2 y
 * HSD_StateInvalidate(-1). Los int → float del asm son conversiones de C; fctiwz con PPC_FCTIWZ (el byte bajo va a la
 * FIFO). */
extern const gf32 lbl_8027B278;    /* 0.02 */
extern const gf32 lbl_8027B27C;    /* 640.0 */
extern const gf32 lbl_8027B280;    /* 480.0 */
s32 fn_80152CE0(void* tp);
void fn_80152B20(gf32* du, gf32* dv, gf32* col, gf32* dcol, void* tp, s32 n);
void fn_801529D4(gf32* a, gf32* b, void* tp, s32 j, f32 w, f32 h);
void fn_80151C50(void* tp);
void fn_80151F7C(void* tp);
void fn_801523A4(void* tp);

/* ¿el punto j del borde repite el j − 1? (fcmpu de las tres coordenadas: un NaN no repite) */
static int tr_same(u8* t, s32 j) {
    u8* p = DP(u8, GADDR(t) + (u32)j * 0xCu);

    return F32(p, 0x48) == F32(p, 0x3C) && F32(p, 0x4C) == F32(p, 0x40) && F32(p, 0x50) == F32(p, 0x44);
}

/* puntos distintos seguidos del borde: 1 + los que no repiten el anterior (la cuenta +0x24 se lee una vez) */
s32 fn_80152CE0(void* tp) {
    u8* t = (u8*)tp;
    s32 n = S32(t, 0x24), c = 1, j;

    if (n <= 1) return 1;
    for (j = 1; j < n; j++) {
        if (!tr_same(t, j)) c++;
    }
    return c;
}

/* pasos por punto: du = (T+0x12A8 − T+0x12AC) / (T+0x24 − 1) y dv = (T+0x12B0 − T+0x12B4) / (T+0x24 − 1) (la cuenta se
 * relee); color inicial col = los bytes de T+0x1278 y su paso dcol = (inicial − final T+0x127C) / (n − 1), en floats */
void fn_80152B20(gf32* du, gf32* dv, gf32* col, gf32* dcol, void* tp, s32 n) {
    u8* t = (u8*)tp;
    f32 m = (f32)(s32)((u32)n - 1u);
    s32 k;

    du->v = PPC_FDIVS(PPC_FSUBS(F32(t, 0x12A8), F32(t, 0x12AC)), (f32)(s32)(W32(t, 0x24) - 1u));
    dv->v = PPC_FDIVS(PPC_FSUBS(F32(t, 0x12B0), F32(t, 0x12B4)), (f32)(s32)(W32(t, 0x24) - 1u));
    for (k = 0; k < 4; k++) col[k].v = (f32)t[0x1278 + k];
    for (k = 0; k < 4; k++) dcol[k].v = PPC_FDIVS((f32)((s32)t[0x1278 + k] - (s32)t[0x127C + k]), m);
}

/* vértices del punto j: d = centro − borde normalizado (PSVECMag; si mide 0 se queda), a = centro + normal·h y b = d·w */
void fn_801529D4(gf32* a, gf32* b, void* tp, s32 j, f32 w, f32 h) {
    u8* p = DP(u8, GADDR(tp) + (u32)j * 0xCu);
    gf32 d[3];
    f32 m;

    d[0].v = PPC_FSUBS(F32(p, 0xC48), F32(p, 0x48));
    d[1].v = PPC_FSUBS(F32(p, 0xC4C), F32(p, 0x4C));
    d[2].v = PPC_FSUBS(F32(p, 0xC50), F32(p, 0x50));
    m = PSVECMag((void*)d);
    if (lbl_8027B270.v != m) {
        f32 r = PPC_FDIVS(lbl_8027B274.v, m);

        d[0].v = PPC_FMULS(d[0].v, r);
        d[1].v = PPC_FMULS(d[1].v, r);
        d[2].v = PPC_FMULS(d[2].v, r);
    }
    a[0].v = PPC_FMULS(F32(p, 0x648), h);
    a[1].v = PPC_FMULS(F32(p, 0x64C), h);
    a[2].v = PPC_FMULS(F32(p, 0x650), h);
    a[0].v = PPC_FADDS(F32(p, 0xC48), a[0].v);
    a[1].v = PPC_FADDS(F32(p, 0xC4C), a[1].v);
    a[2].v = PPC_FADDS(F32(p, 0xC50), a[2].v);
    b[0].v = PPC_FMULS(d[0].v, w);
    b[1].v = PPC_FMULS(d[1].v, w);
    b[2].v = PPC_FMULS(d[2].v, w);
}

/* posición (3 f32) y color del punto (4 bytes: col − dcol·j con fnmsubs; el alfa × T+0x129C) en la FIFO */
static void tr_vtx(u8* t, const gf32* pos, const gf32* col, const gf32* dcol, f32 jf) {
    drw_fifo_f32(pos[0].v);
    drw_fifo_f32(pos[1].v);
    drw_fifo_f32(pos[2].v);
    drw_fifo_u8((u8)PPC_FCTIWZ(PPC_FNMSUBS(dcol[0].v, jf, col[0].v)));
    drw_fifo_u8((u8)PPC_FCTIWZ(PPC_FNMSUBS(dcol[1].v, jf, col[1].v)));
    drw_fifo_u8((u8)PPC_FCTIWZ(PPC_FNMSUBS(dcol[2].v, jf, col[2].v)));
    drw_fifo_u8((u8)PPC_FCTIWZ(PPC_FMULS(F32(t, 0x129C), PPC_FNMSUBS(dcol[3].v, jf, col[3].v))));
}

/* A ± B del punto j (fn_801529D4 con los anchos de T+0x12A8/T+0x12B0 menos du·j y dv·j) */
static void tr_pair(u8* t, s32 j, f32 jf, f32 du, f32 dv, gf32* pa, gf32* pb) {
    gf32 a[3], b[3];   /* sp+0x3C y sp+0x30 */

    fn_801529D4(a, b, t, j, PPC_FNMSUBS(du, jf, F32(t, 0x12A8)), PPC_FNMSUBS(dv, jf, F32(t, 0x12B0)));
    pa[0].v = PPC_FADDS(a[0].v, b[0].v);
    pa[1].v = PPC_FADDS(a[1].v, b[1].v);
    pa[2].v = PPC_FADDS(a[2].v, b[2].v);
    pb[0].v = PPC_FSUBS(a[0].v, b[0].v);
    pb[1].v = PPC_FSUBS(a[1].v, b[1].v);
    pb[2].v = PPC_FSUBS(a[2].v, b[2].v);
}

/* solo color */
void fn_80151C50(void* tp) {
    u8* t = (u8*)tp;
    gf32 du, dv, col[4], dcol[4];
    s32 n = fn_80152CE0(t), j;

    if (n <= 0) return;
    fn_80152B20(&du, &dv, col, dcol, t, n);
    GXBegin(0x98, 0, (u16)((u32)n << 1));
    for (j = 0; j < S32(t, 0x24); j++) {
        gf32 p1[3], p2[3];
        f32 jf = (f32)j;

        if (j > 0 && tr_same(t, j)) continue;
        tr_pair(t, j, jf, du.v, dv.v, p1, p2);
        tr_vtx(t, p1, col, dcol, jf);
        tr_vtx(t, p2, col, dcol, jf);
    }
}

/* con la textura del efecto: u = Σ distancia entre puntos del borde (desde el j − 1 del anillo, aunque no se dibuje)
 * × T+0x12B8 (fmadds); v = 0 y 1, o ±T+0x12BC·(T+0x12A8 − du·j) con el flag 0x10000 */
void fn_80151F7C(void* tp) {
    u8* t = (u8*)tp;
    gf32 du, dv, col[4], dcol[4];
    s32 n = fn_80152CE0(t), j;
    f32 u;

    if (n <= 0) return;
    fn_80152B20(&du, &dv, col, dcol, t, n);
    GXBegin(0x98, 0, (u16)((u32)n << 1));
    u = lbl_8027B270.v;
    for (j = 0; j < S32(t, 0x24); j++) {
        gf32 p1[3], p2[3];
        f32 jf = (f32)j, v1, v2;

        if (j > 0 && tr_same(t, j)) continue;
        if (j != 0) {
            gf32 q0[3], q1[3];   /* sp+0x54 y sp+0x48: copias lfs/stfs */
            u8* q = DP(u8, GADDR(t) + (u32)(j - 1) * 0xCu + 0x48u);
            u8* r = DP(u8, GADDR(t) + (u32)j * 0xCu + 0x48u);

            CPY32(q0, 0x0, q, 0x0);
            CPY32(q0, 0x4, q, 0x4);
            CPY32(q0, 0x8, q, 0x8);
            CPY32(q1, 0x0, r, 0x0);
            CPY32(q1, 0x4, r, 0x4);
            CPY32(q1, 0x8, r, 0x8);
            u = PPC_FMADDS(F32(t, 0x12B8), PSVECDistance((void*)q0, (void*)q1), u);
        }
        if (W32(t, 0x4) & 0x10000) {
            v1 = PPC_FMULS(F32(t, 0x12BC), PPC_FNMSUBS(du.v, jf, F32(t, 0x12A8)));
            v2 = -v1;
        } else {
            v1 = lbl_8027B270.v;
            v2 = lbl_8027B274.v;
        }
        tr_pair(t, j, jf, du.v, dv.v, p1, p2);
        tr_vtx(t, p1, col, dcol, jf);
        drw_fifo_f32(u);
        drw_fifo_f32(v1);
        tr_vtx(t, p2, col, dcol, jf);
        drw_fifo_f32(u);
        drw_fifo_f32(v2);
    }
}

/* con la textura de la pantalla: cada vértice proyectado (GXProject con la matriz de vista del CObj actual, la proyección
 * y el viewport de GX) da (x / 640 + o, y / 480 + o), con o = 0.02 si el flag 0x20000 */
void fn_801523A4(void* tp) {
    u8* t = (u8*)tp;
    gf32 du, dv, col[4], dcol[4];
    gf32 vm[12] = {{0}}, pm[7] = {{0}}, vp[6] = {{0}};   /* sp+0xE0, sp+0xA0 y sp+0x60 */
    s32 n, j;
    f32 o;

    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32 (*)[4])(void*)vm);
    GXGetProjectionv((f32*)(void*)pm);
    GXGetViewportv((f32*)(void*)vp);
    o = (W32(t, 0x4) & 0x20000) ? lbl_8027B278.v : lbl_8027B270.v;
    n = fn_80152CE0(t);
    if (n <= 0) return;
    fn_80152B20(&du, &dv, col, dcol, t, n);
    GXBegin(0x98, 0, (u16)((u32)n << 1));
    for (j = 0; j < S32(t, 0x24); j++) {
        gf32 p[2][3];
        f32 jf = (f32)j;
        s32 k;

        if (j > 0 && tr_same(t, j)) continue;
        tr_pair(t, j, jf, du.v, dv.v, p[0], p[1]);
        for (k = 0; k < 2; k++) {
            gf32 sx = {0}, sy = {0}, sz = {0};   /* sp+0x10, sp+0xC y sp+0x8 */

            tr_vtx(t, p[k], col, dcol, jf);
            GXProject(p[k][0].v, p[k][1].v, p[k][2].v, (void*)vm, (f32*)(void*)pm, (f32*)(void*)vp, (f32*)(void*)&sx,
                      (f32*)(void*)&sy, (f32*)(void*)&sz);
            drw_fifo_f32(PPC_FADDS(PPC_FDIVS(sx.v, lbl_8027B27C.v), o));
            drw_fifo_f32(PPC_FADDS(PPC_FDIVS(sy.v, lbl_8027B280.v), o));
        }
    }
}

/* dibujo de la estela (callback gx_link del GObj; pass no se lee) */
void fn_801527C4(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));

    (void)pass;
    if (S32(t, 0x8) == 0) return;
    fn_80147F94(W32(t, 0x4), 8);
    if (W32(t, 0x4) & 0x800) {
        gu32 obj[8] = {{0}};   /* sp+0x8: GXTexObj */

        GXInitTexObj((void*)obj, fn_80085B2C(0xB), 0x140, 0xF0, 4, 0, 0, 0);
        GXLoadTexObj((void*)obj, 0);
        drw_vtxfmt(1, 1);
        fn_801523A4(t);
    } else if (W32(t, 0x4) & 0x1000) {
        fn_800E592C(DP(void, W32(DP(u8, W32(t, 0x18) + (W32(t, 0x1C) << 2)), 0x4)), (s32)W32(t, 0x20), (s32)W32(t, 0x20),
                    0, 1);
        drw_vtxfmt(1, 1);
        fn_80151F7C(t);
    } else {
        drw_vtxfmt(0, 1);
        fn_80151C50(t);
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}
#undef TR_CPY3
#undef TR_OFF
#undef TR_W
#pragma GCC diagnostic pop
#endif
