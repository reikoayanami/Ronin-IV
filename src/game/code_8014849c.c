/* RKO (14/10/26 19:03) — T5.64: game/code_8014849c.c (0x8014849C-0x8014CB78, G4NJDA; el hueco entre code_80148418.c y code_8014cb78.c entero; sin parches de SCON4; decomp propio desde el asm de GNT4): creadores de efectos de personaje (fn_80149B60, fn_8014AAB0 y vecinos). En el DOL, su asm original; en el port, C de lo que se alcanza. */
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
void PSVECMag();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskReciveMsg();
void __cvt_fp2unsigned();
void fn_80014F24();
void fn_80085B2C();
void fn_800E42F0();
void fn_800E592C();
void fn_8010FB5C();
void fn_80110274();
void fn_80114AE4();
void fn_80114B0C();
void fn_80147F94();
void fn_80148418();
void fn_80148434();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
extern u8 lbl_8021254C[];
extern u8 lbl_80222BA8[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_8027703C[4];
extern u8 lbl_80277338[4];
extern u8 lbl_8027733C[4];
extern u8 lbl_80277340[4];
extern u8 lbl_80277344[4];
extern u8 lbl_80277370[4];
extern u8 lbl_80277374[4];
extern u8 lbl_80277378[4];
extern const gf32 lbl_8027B0C8;
extern const gf32 lbl_8027B0CC;
extern const gf32 lbl_8027B0D0;
extern const gf32 lbl_8027B0D4;
extern const gf32 lbl_8027B0D8;
extern const gf64 lbl_8027B0E0;
extern const gf32 lbl_8027B0E8;
extern const gf32 lbl_8027B0EC;
extern const gf64 lbl_8027B0F0;
extern const gf32 lbl_8027B0F8;
extern const gf32 lbl_8027B0FC;
extern const gf32 lbl_8027B100;
extern const gf32 lbl_8027B104;
extern const gf32 lbl_8027B108;
extern const gf32 lbl_8027B10C;
extern const gf32 lbl_8027B110;
extern const gf64 lbl_8027B118;
extern const gf64 lbl_8027B120;
extern const gf64 lbl_8027B128;
extern const gf32 lbl_8027B130;
extern const gf32 lbl_8027B134;
extern const gf32 lbl_8027B138;
extern const gf32 lbl_8027B13C;
extern const gf32 lbl_8027B140;
extern const gf32 lbl_8027B144;
extern const gf32 lbl_8027B148;
extern const gf32 lbl_8027B14C;
extern const gf64 lbl_8027B150;
extern const gf32 lbl_8027B158;
extern const gf32 lbl_8027B15C;
extern const gf64 lbl_8027B160;
extern const gf64 lbl_8027B168;
extern const gf64 lbl_8027B170;
extern const gf32 lbl_8027B178;
extern const gf64 lbl_8027B180;
extern const gf32 lbl_8027B188;
extern const gf32 lbl_8027B18C;
void memset();
void fn_8014849C();
void fn_801488D0();
void fn_80148CF4();
void fn_80148F0C();
void fn_8014928C();
void fn_8014981C();
void fn_80149AA8();
void fn_80149B0C();
void fn_80149B60();
void fn_80149CC0();
void fn_8014A0BC();
void fn_8014A394();
void fn_8014A588();
void fn_8014AA68();
void fn_8014AAB0();
void fn_8014AC2C();
void fn_8014B834();
void fn_8014BA0C();
void fn_8014C044();
void fn_8014C0F8();
void fn_8014C3EC();
void fn_8014C924();
void fn_8014C994();

asm void fn_8014849C() {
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
    stfd f25, 0x70(r1)
    psq_st f25, 0x78(r1), 0, 0
    stmw r23, 0x4c(r1)
    mr r30, r3
    mr r31, r4
    lha r3, 0x5a(r3)
    lwz r28, 0x44(r30)
    cmpwi r3, 0x2
    blt lbl_80148884
    lfs f1, lbl_8027B0C8(r2)
    subi r0, r3, 0x1
    lfs f0, 0x70(r30)
    slwi r3, r0, 1
    lwz r26, 0x54(r30)
    addi r0, r3, 0x2
    fmuls f0, f1, f0
    lfs f25, 0x2c(r28)
    lfs f28, 0x60(r30)
    clrlwi r5, r0, 16
    lwz r27, 0x8(r26)
    li r3, 0x98
    fctiwz f0, f0
    li r4, 0x0
    stfd f0, 0x38(r1)
    lwz r25, 0x3c(r1)
    bl GXBegin
    fneg f0, f28
    lfs f1, lbl_8027B0CC(r2)
    lfs f31, lbl_8027B0D0(r2)
    li r23, 0x0
    fmuls f30, f1, f28
    li r24, 0x0
    fmuls f29, f1, f0
    lis r29, 0xcc01
    b lbl_80148788
lbl_80148564:
    lwz r26, 0x0(r26)
    addi r3, r1, 0x8
    lwz r4, 0x0(r27)
    lfs f0, 0xc(r26)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r26)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r26)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_801485D8
    lfs f0, lbl_8027B0D4(r2)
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
lbl_801485D8:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x20
    lfs f5, 0x4(r31)
    lfs f3, 0x0(r31)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x8(r31)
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
    fcmpu cr0, f31, f1
    beq lbl_80148650
    lfs f0, lbl_8027B0D4(r2)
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
lbl_80148650:
    lfs f1, 0x30(r1)
    clrlwi. r0, r23, 31
    lfs f0, 0x34(r1)
    addi r23, r23, 0x1
    lfs f2, 0x2c(r1)
    fmuls f6, f1, f30
    fmuls f5, f0, f30
    fmuls f7, f2, f30
    stfs f6, 0x24(r1)
    fmuls f4, f1, f29
    fmuls f3, f0, f29
    stfs f7, 0x20(r1)
    fmuls f2, f2, f29
    stfs f5, 0x28(r1)
    lfs f1, 0xc(r26)
    stfs f2, 0x14(r1)
    fadds f0, f7, f1
    fadds f1, f2, f1
    stfs f4, 0x18(r1)
    stfs f0, 0x20(r1)
    lfs f0, 0x10(r26)
    stfs f1, 0x14(r1)
    fadds f2, f6, f0
    fadds f0, f4, f0
    stfs f3, 0x1c(r1)
    stfs f2, 0x24(r1)
    lfs f2, 0x14(r26)
    stfs f0, 0x18(r1)
    fadds f1, f5, f2
    fadds f0, f3, f2
    stfs f1, 0x28(r1)
    stfs f0, 0x1c(r1)
    bne lbl_8014870C
    addi r3, r1, 0x8
    bl PSVECMag
    fdivs f0, f1, f28
    lfs f1, 0x90(r28)
    lfs f27, lbl_8027B0D0(r2)
    fmuls f26, f1, f0
    fcmpo cr0, f26, f27
    bge lbl_801486FC
    fmr f26, f27
    b lbl_8014870C
lbl_801486FC:
    lfs f0, lbl_8027B0D4(r2)
    fcmpo cr0, f26, f0
    ble lbl_8014870C
    fmr f26, f0
lbl_8014870C:
    lfs f0, 0x20(r1)
    li r0, 0xff
    lfs f1, 0x14(r1)
    mr r26, r27
    stfs f0, -0x8000(r29)
    addi r24, r24, 0x1
    lfs f0, 0x1c(r1)
    stfs f25, -0x8000(r29)
    lfs f2, 0x28(r1)
    stfs f2, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r25, -0x8000(r29)
    stfs f27, -0x8000(r29)
    lfs f2, lbl_8027B0D0(r2)
    stfs f2, -0x8000(r29)
    stfs f1, -0x8000(r29)
    stfs f25, -0x8000(r29)
    stfs f0, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r25, -0x8000(r29)
    stfs f27, -0x8000(r29)
    fsubs f27, f26, f27
    lfs f0, lbl_8027B0D4(r2)
    fsubs f26, f26, f27
    stfs f0, -0x8000(r29)
    lwz r27, 0x8(r27)
    fadds f27, f27, f26
lbl_80148788:
    lha r3, 0x5a(r30)
    subi r0, r3, 0x1
    cmpw r24, r0
    blt lbl_80148564
    lfs f2, 0x60(r30)
    lis r3, 0xcc01
    lfs f4, lbl_8027B0CC(r2)
    li r0, 0xff
    fneg f0, f2
    lfs f1, 0x2c(r1)
    fmuls f5, f4, f2
    lfs f3, 0x30(r1)
    lfs f2, 0x34(r1)
    fmuls f0, f4, f0
    fmuls f8, f1, f5
    lwz r4, 0x0(r26)
    fmuls f7, f3, f5
    fmuls f6, f2, f5
    stfs f8, 0x20(r1)
    fmuls f1, f1, f0
    fmuls f4, f2, f0
    fmuls f5, f3, f0
    stfs f7, 0x24(r1)
    stfs f6, 0x28(r1)
    lfs f0, 0xc(r4)
    stfs f1, 0x14(r1)
    fadds f3, f8, f0
    fadds f2, f1, f0
    stfs f5, 0x18(r1)
    stfs f3, 0x20(r1)
    lfs f0, 0x10(r4)
    stfs f4, 0x1c(r1)
    fadds f1, f7, f0
    fadds f0, f5, f0
    stfs f2, 0x14(r1)
    stfs f1, 0x24(r1)
    lfs f1, 0x14(r4)
    stfs f0, 0x18(r1)
    fadds f0, f6, f1
    fadds f1, f4, f1
    stfs f0, 0x28(r1)
    stfs f3, -0x8000(r3)
    stfs f25, -0x8000(r3)
    lfs f0, 0x28(r1)
    stfs f1, 0x1c(r1)
    stfs f0, -0x8000(r3)
    stb r0, -0x8000(r3)
    stb r0, -0x8000(r3)
    stb r0, -0x8000(r3)
    stb r25, -0x8000(r3)
    stfs f27, -0x8000(r3)
    lfs f0, lbl_8027B0D0(r2)
    stfs f0, -0x8000(r3)
    stfs f2, -0x8000(r3)
    stfs f25, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stb r0, -0x8000(r3)
    stb r0, -0x8000(r3)
    stb r0, -0x8000(r3)
    stb r25, -0x8000(r3)
    stfs f27, -0x8000(r3)
    lfs f0, lbl_8027B0D4(r2)
    stfs f0, -0x8000(r3)
lbl_80148884:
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
    psq_l f25, 0x78(r1), 0, 0
    lfd f25, 0x70(r1)
    lmw r23, 0x4c(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void fn_801488D0() {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    stw r0, 0xc4(r1)
    stfd f31, 0xb0(r1)
    psq_st f31, 0xb8(r1), 0, 0
    stfd f30, 0xa0(r1)
    psq_st f30, 0xa8(r1), 0, 0
    stfd f29, 0x90(r1)
    psq_st f29, 0x98(r1), 0, 0
    stfd f28, 0x80(r1)
    psq_st f28, 0x88(r1), 0, 0
    stfd f27, 0x70(r1)
    psq_st f27, 0x78(r1), 0, 0
    stmw r23, 0x4c(r1)
    mr r30, r3
    mr r31, r4
    lha r3, 0x5a(r3)
    lwz r28, 0x44(r30)
    cmpwi r3, 0x2
    blt lbl_80148CB8
    lfs f1, lbl_8027B0C8(r2)
    subi r0, r3, 0x1
    lfs f0, 0x70(r30)
    slwi r3, r0, 1
    lwz r26, 0x54(r30)
    addi r0, r3, 0x2
    fmuls f0, f1, f0
    lfs f29, 0x60(r30)
    lwz r27, 0x8(r26)
    clrlwi r5, r0, 16
    li r3, 0x98
    li r4, 0x0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r25, 0x3c(r1)
    bl GXBegin
    lfs f30, lbl_8027B0D0(r2)
    li r23, 0x0
    lfs f31, lbl_8027B0CC(r2)
    li r24, 0x0
    lis r29, 0xcc01
    b lbl_80148BB4
lbl_80148978:
    lwz r26, 0x0(r26)
    addi r3, r1, 0x8
    lwz r4, 0x0(r27)
    lfs f0, 0xc(r26)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r26)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r26)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    fcmpu cr0, f30, f1
    beq lbl_801489EC
    lfs f0, lbl_8027B0D4(r2)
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
lbl_801489EC:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x20
    lfs f5, 0x4(r31)
    lfs f3, 0x0(r31)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x8(r31)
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
    fcmpu cr0, f30, f1
    beq lbl_80148A64
    lfs f0, lbl_8027B0D4(r2)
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
lbl_80148A64:
    lfs f0, 0x60(r30)
    clrlwi. r0, r23, 31
    lfs f2, 0x2c(r1)
    addi r23, r23, 0x1
    fmuls f4, f31, f0
    lfs f3, 0x30(r1)
    lfs f1, 0x34(r1)
    fneg f0, f0
    fmuls f7, f2, f4
    fmuls f6, f3, f4
    fmuls f5, f1, f4
    fmuls f0, f31, f0
    stfs f7, 0x20(r1)
    stfs f6, 0x24(r1)
    fmuls f4, f3, f0
    fmuls f3, f1, f0
    stfs f5, 0x28(r1)
    fmuls f2, f2, f0
    lfs f1, 0xc(r26)
    stfs f4, 0x18(r1)
    fadds f0, f7, f1
    stfs f2, 0x14(r1)
    fadds f1, f2, f1
    stfs f0, 0x20(r1)
    lfs f0, 0x10(r26)
    stfs f1, 0x14(r1)
    fadds f2, f6, f0
    fadds f0, f4, f0
    stfs f3, 0x1c(r1)
    stfs f2, 0x24(r1)
    lfs f2, 0x14(r26)
    stfs f0, 0x18(r1)
    fadds f1, f5, f2
    fadds f0, f3, f2
    stfs f1, 0x28(r1)
    stfs f0, 0x1c(r1)
    bne lbl_80148B30
    addi r3, r1, 0x8
    bl PSVECMag
    fdivs f0, f1, f29
    lfs f1, 0x90(r28)
    lfs f28, lbl_8027B0D0(r2)
    fmuls f27, f1, f0
    fcmpo cr0, f27, f28
    bge lbl_80148B20
    fmr f27, f28
    b lbl_80148B30
lbl_80148B20:
    lfs f0, lbl_8027B0D4(r2)
    fcmpo cr0, f27, f0
    ble lbl_80148B30
    fmr f27, f0
lbl_80148B30:
    lfs f0, 0x20(r1)
    li r0, 0xff
    lfs f2, 0x14(r1)
    mr r26, r27
    stfs f0, -0x8000(r29)
    addi r24, r24, 0x1
    lfs f1, 0x18(r1)
    lfs f3, 0x24(r1)
    lfs f0, 0x1c(r1)
    stfs f3, -0x8000(r29)
    lfs f3, 0x28(r1)
    stfs f3, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r25, -0x8000(r29)
    stfs f28, -0x8000(r29)
    lfs f3, lbl_8027B0D0(r2)
    stfs f3, -0x8000(r29)
    stfs f2, -0x8000(r29)
    stfs f1, -0x8000(r29)
    stfs f0, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r0, -0x8000(r29)
    stb r25, -0x8000(r29)
    stfs f28, -0x8000(r29)
    fsubs f28, f27, f28
    lfs f0, lbl_8027B0D4(r2)
    fsubs f27, f27, f28
    stfs f0, -0x8000(r29)
    lwz r27, 0x8(r27)
    fadds f28, f28, f27
lbl_80148BB4:
    lha r3, 0x5a(r30)
    subi r0, r3, 0x1
    cmpw r24, r0
    blt lbl_80148978
    lfs f2, 0x60(r30)
    lis r4, 0xcc01
    lfs f5, lbl_8027B0CC(r2)
    li r3, 0xff
    fneg f0, f2
    lfs f1, 0x2c(r1)
    fmuls f6, f5, f2
    lfs f2, 0x30(r1)
    lfs f3, 0x34(r1)
    li r0, 0x0
    fmuls f4, f1, f6
    lwz r5, 0x0(r26)
    fmuls f7, f2, f6
    fmuls f6, f3, f6
    stfs f4, 0x20(r1)
    fmuls f0, f5, f0
    stfs f7, 0x24(r1)
    fmuls f1, f1, f0
    stfs f6, 0x28(r1)
    fmuls f2, f2, f0
    fmuls f5, f3, f0
    lfs f0, 0xc(r5)
    stfs f1, 0x14(r1)
    fadds f4, f4, f0
    fadds f3, f1, f0
    stfs f2, 0x18(r1)
    stfs f4, 0x20(r1)
    lfs f1, 0x10(r5)
    stfs f5, 0x1c(r1)
    fadds f0, f7, f1
    fadds f2, f2, f1
    stfs f3, 0x14(r1)
    stfs f0, 0x24(r1)
    lfs f1, 0x14(r5)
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
    stfs f28, -0x8000(r4)
    lfs f0, lbl_8027B0D0(r2)
    stfs f0, -0x8000(r4)
    stfs f3, -0x8000(r4)
    stfs f2, -0x8000(r4)
    stfs f1, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r0, -0x8000(r4)
    stfs f28, -0x8000(r4)
    lfs f0, lbl_8027B0D4(r2)
    stfs f0, -0x8000(r4)
lbl_80148CB8:
    psq_l f31, 0xb8(r1), 0, 0
    lfd f31, 0xb0(r1)
    psq_l f30, 0xa8(r1), 0, 0
    lfd f30, 0xa0(r1)
    psq_l f29, 0x98(r1), 0, 0
    lfd f29, 0x90(r1)
    psq_l f28, 0x88(r1), 0, 0
    lfd f28, 0x80(r1)
    psq_l f27, 0x78(r1), 0, 0
    lfd f27, 0x70(r1)
    lmw r23, 0x4c(r1)
    lwz r0, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void fn_80148CF4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    lwz r30, 0x2c(r3)
    bl HSD_CObjGetCurrent
    lwz r6, 0x40(r30)
    mr r31, r3
    rlwinm. r0, r6, 0, 6, 6
    beq lbl_80148D64
    lwz r5, 0x54(r30)
    cmplwi r5, 0x0
    beq lbl_80148D64
    lis r3, 0x8
    lwz r4, 0x130(r5)
    addi r0, r3, 0x2
    and. r0, r4, r0
    bne lbl_80148EF4
    lwz r0, 0x148(r5)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_80148EF4
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_80148EF4
    lwz r0, 0x868(r5)
    cmpwi r0, 0x0
    bgt lbl_80148EF4
lbl_80148D64:
    mr r3, r6
    li r4, 0x2
    bl fn_80147F94
    lwz r0, 0x4c(r30)
    li r6, 0x0
    lwz r3, 0x48(r30)
    li r7, 0x1
    slwi r0, r0, 2
    lwz r4, 0x50(r30)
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
    lwz r0, 0x40(r30)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80148E4C
    lfs f1, lbl_8027B0D0(r2)
    lfs f0, lbl_8027B0D4(r2)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f1, 0x10(r1)
    lwz r30, 0xc(r30)
    b lbl_80148E3C
lbl_80148E30:
    addi r4, r1, 0x8
    bl fn_8014849C
    lwz r30, 0x8(r30)
lbl_80148E3C:
    lwz r3, 0x0(r30)
    cmplwi r3, 0x1
    bne lbl_80148E30
    b lbl_80148EE4
lbl_80148E4C:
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
    lfs f0, lbl_8027B0D0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80148EC4
    lfs f0, lbl_8027B0D4(r2)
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
lbl_80148EC4:
    lwz r30, 0xc(r30)
    b lbl_80148ED8
lbl_80148ECC:
    addi r4, r1, 0x8
    bl fn_801488D0
    lwz r30, 0x8(r30)
lbl_80148ED8:
    lwz r3, 0x0(r30)
    cmplwi r3, 0x1
    bne lbl_80148ECC
lbl_80148EE4:
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_80148EF4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80148F0C() {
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
    stfd f26, 0x50(r1)
    psq_st f26, 0x58(r1), 0, 0
    stmw r23, 0x2c(r1)
    mr r25, r3
    lwz r0, 0x40(r3)
    addi r26, r25, 0x58
    lwz r27, 0x44(r3)
    cmpwi r0, 0x1
    beq lbl_80148F88
    bge lbl_80148F74
    cmpwi r0, 0x0
    bge lbl_80148F80
    b lbl_80149248
lbl_80148F74:
    cmpwi r0, 0xf0
    beq lbl_801491FC
    b lbl_80149248
lbl_80148F80:
    li r0, 0x1
    stw r0, 0x40(r25)
lbl_80148F88:
    lha r3, 0x2(r26)
    lwz r29, 0x54(r25)
    cmpwi r3, 0x0
    ble lbl_80148FE4
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_80148FD4
lbl_80148FA4:
    lwz r29, 0x8(r29)
    lwz r29, 0x8(r29)
    lwz r29, 0x8(r29)
    lwz r29, 0x8(r29)
    lwz r29, 0x8(r29)
    lwz r29, 0x8(r29)
    lwz r29, 0x8(r29)
    mr r28, r29
    lwz r29, 0x8(r29)
    bdnz lbl_80148FA4
    andi. r3, r3, 0x7
    beq lbl_80148FE4
lbl_80148FD4:
    mtctr r3
lbl_80148FD8:
    mr r28, r29
    lwz r29, 0x8(r29)
    bdnz lbl_80148FD8
lbl_80148FE4:
    bl HSD_Rand
    lwz r4, 0x4(r26)
    clrlwi r3, r3, 16
    lfs f28, lbl_8027B0D0(r2)
    li r31, 0x0
    subi r0, r4, 0x1
    lfs f29, lbl_8027B0CC(r2)
    mullw r0, r0, r3
    lfd f30, lbl_8027B0E0(r2)
    lfs f31, lbl_8027B0D8(r2)
    lis r24, 0x4330
    srawi r0, r0, 16
    addze r3, r0
    addi r30, r3, 0x1
    b lbl_801491F0
lbl_80149020:
    lwz r23, 0x8c(r27)
    bl HSD_Rand
    clrlwi r3, r3, 16
    add r0, r23, r23
    mullw r3, r0, r3
    neg r0, r23
    srawi r3, r3, 16
    addze r3, r3
    add r23, r0, r3
    bl HSD_Rand
    slwi r0, r3, 16
    mr r4, r23
    srawi r0, r0, 16
    addi r3, r1, 0x14
    addze r5, r0
    addi r5, r5, -0x8000
    bl fn_80110274
    addi r3, r25, 0x10
    addi r4, r1, 0x14
    addi r5, r1, 0x8
    bl PSMTXMultVecSR
    addi r3, r1, 0x8
    bl PSVECMag
    fcmpu cr0, f28, f1
    beq lbl_801490B0
    lfs f0, lbl_8027B0D4(r2)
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
lbl_801490B0:
    lfs f27, 0xc(r26)
    fmuls f26, f27, f29
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r24, 0x20(r1)
    fsubs f3, f27, f26
    lfs f2, 0x14(r1)
    stw r0, 0x24(r1)
    lfs f1, 0x18(r1)
    lfd f4, 0x20(r1)
    lfs f0, 0x1c(r1)
    fsubs f4, f4, f30
    fmuls f3, f3, f4
    fdivs f3, f3, f31
    fadds f3, f26, f3
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    lwz r3, 0x0(r28)
    lwz r4, 0x0(r29)
    lfs f0, 0xc(r3)
    fadds f0, f0, f2
    stfs f0, 0xc(r4)
    lfs f1, 0x10(r3)
    lfs f0, 0xc(r1)
    fadds f0, f1, f0
    stfs f0, 0x10(r4)
    lfs f1, 0x14(r3)
    lfs f0, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x14(r4)
    lha r0, 0x2(r26)
    cmpwi r0, 0x1
    ble lbl_80149188
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f3, lbl_8027B0E0(r2)
    stw r0, 0x20(r1)
    lfs f1, lbl_8027B0D8(r2)
    lfd f2, 0x20(r1)
    lfs f0, 0x10(r26)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_80149188
    mr r3, r27
    mr r4, r25
    mr r5, r26
    bl fn_8014928C
lbl_80149188:
    lha r3, 0x2(r26)
    addi r0, r3, 0x1
    sth r0, 0x2(r26)
    extsh r3, r0
    lha r0, 0x0(r26)
    cmpw r3, r0
    blt lbl_801491E4
    li r3, 0xf0
    lis r0, 0x4330
    stw r3, 0x40(r25)
    lfd f1, lbl_8027B0E0(r2)
    lha r3, 0x62(r27)
    stw r0, 0x20(r1)
    stw r3, 0x6c(r25)
    lha r0, 0x64(r27)
    lfs f2, 0x70(r25)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x74(r25)
    b lbl_80149248
lbl_801491E4:
    mr r28, r29
    lwz r29, 0x8(r29)
    addi r31, r31, 0x1
lbl_801491F0:
    cmpw r31, r30
    blt lbl_80149020
    b lbl_80149248
lbl_801491FC:
    lwz r3, 0x6c(r25)
    cmpwi r3, 0x0
    beq lbl_80149210
    subi r0, r3, 0x1
    stw r0, 0x6c(r25)
lbl_80149210:
    lwz r0, 0x6c(r25)
    cmpwi r0, 0x0
    bgt lbl_80149248
    lfs f2, 0x70(r25)
    lfs f1, 0x74(r25)
    lfs f0, lbl_8027B0D0(r2)
    fsubs f1, f2, f1
    stfs f1, 0x70(r25)
    lfs f1, 0x70(r25)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80149248
    mr r3, r25
    bl fn_80149AA8
lbl_80149248:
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
    psq_l f26, 0x58(r1), 0, 0
    lfd f26, 0x50(r1)
    lmw r23, 0x2c(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8014928C() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stmw r26, 0x28(r1)
    lwz r6, lbl_8027733C(r13)
    mr r27, r3
    mr r28, r4
    mr r29, r5
    lwz r3, 0x0(r6)
    li r30, 0x0
    cmplwi r3, 0x0
    bne lbl_801492D4
    li r31, 0x0
    b lbl_801492E0
lbl_801492D4:
    lwz r0, 0x0(r3)
    addi r31, r3, 0x4
    stw r0, 0x0(r6)
lbl_801492E0:
    cmplwi r31, 0x0
    bne lbl_801492F0
    li r3, 0x0
    b lbl_801497F8
lbl_801492F0:
    addi r3, r31, 0x4
    li r4, 0x0
    li r5, 0x74
    bl memset
    li r6, 0x1
    addi r5, r31, 0x4
    stw r6, 0x4(r31)
    addi r4, r31, 0x4c
    addi r3, r27, 0x4
    li r0, 0x0
    stw r5, 0x8(r31)
    cmplwi r28, 0x0
    lfs f0, lbl_8027B0D4(r2)
    stw r5, 0xc(r31)
    stw r6, 0x4c(r31)
    stw r4, 0x50(r31)
    stw r4, 0x54(r31)
    lwz r4, 0xc(r27)
    stw r5, 0x4(r4)
    stw r31, 0x4(r31)
    stw r3, 0x8(r31)
    lwz r3, 0xc(r27)
    stw r3, 0xc(r31)
    stw r5, 0xc(r27)
    stw r0, 0x40(r31)
    stw r27, 0x44(r31)
    stw r28, 0x48(r31)
    stfs f0, 0x70(r31)
    bne lbl_80149564
    lha r28, 0x0(r29)
    srwi r0, r28, 31
    add r0, r0, r28
    srawi r30, r0, 1
    bl HSD_Rand
    clrlwi r3, r3, 16
    subf r0, r30, r28
    mullw r3, r0, r3
    li r0, 0x2
    srawi r3, r3, 16
    addze r3, r3
    add r3, r30, r3
    cmpwi r3, 0x2
    blt lbl_801493A0
    mr r0, r3
lbl_801493A0:
    sth r0, 0x58(r31)
    addi r3, r31, 0x4c
    li r7, 0x0
    lwz r0, 0x4(r29)
    stw r0, 0x5c(r31)
    lfs f0, 0x8(r29)
    stfs f0, 0x60(r31)
    lfs f0, 0xc(r29)
    stfs f0, 0x64(r31)
    lfs f0, 0x10(r29)
    stfs f0, 0x68(r31)
    b lbl_80149424
lbl_801493D0:
    lwz r6, lbl_80277344(r13)
    lwz r4, 0x0(r6)
    cmplwi r4, 0x0
    bne lbl_801493E8
    li r5, 0x0
    b lbl_801493F4
lbl_801493E8:
    lwz r0, 0x0(r4)
    addi r5, r4, 0x4
    stw r0, 0x0(r6)
lbl_801493F4:
    cmplwi r5, 0x0
    bne lbl_80149404
    sth r7, 0x58(r31)
    b lbl_80149430
lbl_80149404:
    lwz r4, 0x54(r31)
    addi r7, r7, 0x1
    stw r5, 0x4(r4)
    stw r5, 0x0(r5)
    stw r3, 0x4(r5)
    lwz r0, 0x54(r31)
    stw r0, 0x8(r5)
    stw r5, 0x54(r31)
lbl_80149424:
    lha r0, 0x58(r31)
    cmpw r7, r0
    blt lbl_801493D0
lbl_80149430:
    cmpwi r7, 0x2
    bge lbl_80149448
    mr r3, r31
    bl fn_80149AA8
    li r3, 0x0
    b lbl_801497F8
lbl_80149448:
    lwz r4, 0x54(r31)
    li r0, 0x1
    lfs f0, 0x28(r27)
    addi r3, r27, 0x34
    lwz r4, 0x0(r4)
    stfs f0, 0xc(r4)
    lfs f0, 0x2c(r27)
    stfs f0, 0x10(r4)
    lfs f0, 0x30(r27)
    stfs f0, 0x14(r4)
    sth r0, 0x5a(r31)
    bl PSVECMag
    lfs f0, lbl_8027B0D0(r2)
    fcmpu cr0, f0, f1
    beq lbl_801494B0
    lfs f2, lbl_8027B0D4(r2)
    lfs f0, 0x34(r27)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x8(r1)
    lfs f0, 0x38(r27)
    fmuls f0, f0, f1
    stfs f0, 0xc(r1)
    lfs f0, 0x3c(r27)
    fmuls f0, f0, f1
    stfs f0, 0x10(r1)
lbl_801494B0:
    addi r3, r31, 0x10
    addi r5, r1, 0x8
    li r4, 0x1
    bl fn_8010FB5C
    bl HSD_Rand
    slwi r0, r3, 16
    lwz r29, 0x84(r27)
    srawi r0, r0, 16
    addze r28, r0
    bl HSD_Rand
    lwz r0, 0x88(r27)
    clrlwi r4, r3, 16
    mr r5, r28
    addi r3, r1, 0x8
    subf r0, r29, r0
    mullw r0, r0, r4
    srawi r0, r0, 16
    addze r0, r0
    add r4, r29, r0
    bl fn_80110274
    addi r4, r1, 0x8
    addi r3, r31, 0x10
    mr r5, r4
    bl PSMTXMultVecSR
    addi r3, r1, 0x8
    bl PSVECMag
    lfs f0, lbl_8027B0D0(r2)
    fcmpu cr0, f0, f1
    beq lbl_80149550
    lfs f0, lbl_8027B0D4(r2)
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
lbl_80149550:
    addi r3, r31, 0x10
    addi r5, r1, 0x8
    li r4, 0x1
    bl fn_8010FB5C
    b lbl_801497F4
lbl_80149564:
    lha r27, 0x0(r29)
    srawi r0, r27, 2
    addze r26, r0
    bl HSD_Rand
    srwi r0, r27, 31
    clrlwi r4, r3, 16
    add r3, r0, r27
    li r0, 0x2
    srawi r3, r3, 1
    subf r3, r26, r3
    mullw r3, r3, r4
    srawi r3, r3, 16
    addze r3, r3
    add r3, r26, r3
    cmpwi r3, 0x2
    blt lbl_801495A8
    mr r0, r3
lbl_801495A8:
    sth r0, 0x58(r31)
    lfs f0, lbl_8027B0E8(r2)
    lwz r0, 0x4(r29)
    stw r0, 0x5c(r31)
    lfs f31, 0x8(r29)
    fmuls f30, f31, f0
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    fsubs f2, f31, f30
    lfd f4, lbl_8027B0E0(r2)
    stw r0, 0x18(r1)
    lfs f1, lbl_8027B0D8(r2)
    lfd f3, 0x18(r1)
    lfs f0, lbl_8027B0E8(r2)
    fsubs f3, f3, f4
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f1, f30, f1
    stfs f1, 0x60(r31)
    lfs f30, 0xc(r29)
    fmuls f31, f30, f0
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    fsubs f2, f30, f31
    lfd f4, lbl_8027B0E0(r2)
    addi r3, r31, 0x4c
    stw r0, 0x20(r1)
    li r7, 0x0
    lfs f0, lbl_8027B0D8(r2)
    lfd f3, 0x20(r1)
    lfs f1, lbl_8027B0EC(r2)
    fsubs f3, f3, f4
    fmuls f2, f2, f3
    fdivs f0, f2, f0
    fadds f0, f31, f0
    stfs f0, 0x64(r31)
    lfs f0, 0x10(r29)
    fmuls f0, f1, f0
    stfs f0, 0x68(r31)
    b lbl_801496AC
lbl_80149658:
    lwz r6, lbl_80277344(r13)
    lwz r4, 0x0(r6)
    cmplwi r4, 0x0
    bne lbl_80149670
    li r5, 0x0
    b lbl_8014967C
lbl_80149670:
    lwz r0, 0x0(r4)
    addi r5, r4, 0x4
    stw r0, 0x0(r6)
lbl_8014967C:
    cmplwi r5, 0x0
    bne lbl_8014968C
    sth r7, 0x58(r31)
    b lbl_801496B8
lbl_8014968C:
    lwz r4, 0x54(r31)
    addi r7, r7, 0x1
    stw r5, 0x4(r4)
    stw r5, 0x0(r5)
    stw r3, 0x4(r5)
    lwz r0, 0x54(r31)
    stw r0, 0x8(r5)
    stw r5, 0x54(r31)
lbl_801496AC:
    lha r0, 0x58(r31)
    cmpw r7, r0
    blt lbl_80149658
lbl_801496B8:
    cmpwi r7, 0x2
    bge lbl_801496D0
    mr r3, r31
    bl fn_80149AA8
    li r3, 0x0
    b lbl_801497F8
lbl_801496D0:
    lha r3, 0x2(r29)
    lwz r4, 0x54(r28)
    subic. r3, r3, 0x1
    ble lbl_8014972C
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_8014971C
lbl_801496EC:
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    mr r30, r4
    lwz r4, 0x8(r4)
    bdnz lbl_801496EC
    andi. r3, r3, 0x7
    beq lbl_8014972C
lbl_8014971C:
    mtctr r3
lbl_80149720:
    mr r30, r4
    lwz r4, 0x8(r4)
    bdnz lbl_80149720
lbl_8014972C:
    lwz r3, 0x54(r31)
    cmplwi r30, 0x0
    lwz r5, 0x0(r4)
    li r0, 0x1
    lwz r4, 0x0(r3)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lfs f0, 0x10(r5)
    stfs f0, 0x10(r4)
    lfs f0, 0x14(r5)
    stfs f0, 0x14(r4)
    sth r0, 0x5a(r31)
    bne lbl_80149770
    mr r3, r31
    bl fn_80149AA8
    li r3, 0x0
    b lbl_801497F8
lbl_80149770:
    lwz r5, 0x0(r30)
    addi r3, r1, 0x8
    lfs f1, 0xc(r4)
    lfs f0, 0xc(r5)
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
    lfs f0, lbl_8027B0D0(r2)
    fcmpu cr0, f0, f1
    beq lbl_801497E4
    lfs f0, lbl_8027B0D4(r2)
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
lbl_801497E4:
    addi r3, r31, 0x10
    addi r5, r1, 0x8
    li r4, 0x1
    bl fn_8010FB5C
lbl_801497F4:
    mr r3, r31
lbl_801497F8:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    lmw r26, 0x28(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8014981C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    mr r30, r3
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    beq lbl_801498D0
    clrlwi. r0, r4, 31
    beq lbl_80149860
    lwz r3, 0x44(r30)
    bl fn_801D7E68
    li r3, 0x1
    b lbl_80149A88
lbl_80149860:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_801498C8
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r4, 0x58(r3)
    cmpwi r4, 0x3e9
    bne lbl_80149890
    lwz r3, 0x44(r30)
    bl fn_801D7E68
    bl TskReciveMsg
    li r3, 0x1
    b lbl_80149A88
lbl_80149890:
    lha r0, 0x5a(r30)
    cmpw r4, r0
    bne lbl_801498C8
    lwz r3, 0x54(r3)
    lha r0, 0x58(r30)
    cmpw r3, r0
    bne lbl_801498C8
    li r0, 0x0
    li r3, 0x1
    sth r0, 0x5c(r30)
    lwz r0, 0x40(r30)
    oris r0, r0, 0x2
    stw r0, 0x40(r30)
    b lbl_80149A88
lbl_801498C8:
    li r3, 0x0
    b lbl_80149A88
lbl_801498D0:
    lwz r0, 0x40(r30)
    rlwinm. r0, r0, 0, 14, 14
    bne lbl_80149910
    lwz r3, 0x54(r30)
    addi r4, r30, 0x40
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_801498FC
    lwz r0, 0x40(r30)
    oris r0, r0, 0x2
    stw r0, 0x40(r30)
lbl_801498FC:
    cmpwi r3, 0x2
    bne lbl_80149910
    lwz r0, 0x40(r30)
    oris r0, r0, 0x2
    stw r0, 0x40(r30)
lbl_80149910:
    addi r3, r30, 0x40
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_80149928
    li r3, 0x0
    b lbl_80149A88
lbl_80149928:
    lwz r3, 0x40(r30)
    rlwinm. r0, r3, 0, 15, 15
    bne lbl_80149974
    oris r0, r3, 0x1
    stw r0, 0x40(r30)
    lwz r0, 0x40(r30)
    rlwinm. r0, r0, 0, 12, 12
    bne lbl_80149958
    lwz r3, 0x7c(r30)
    addi r4, r30, 0x10
    addi r5, r30, 0x28
    bl PSMTXMultVec
lbl_80149958:
    lwz r0, 0x40(r30)
    rlwinm. r0, r0, 0, 11, 11
    bne lbl_80149974
    lwz r3, 0x80(r30)
    addi r4, r30, 0x1c
    addi r5, r30, 0x34
    bl PSMTXMultVecSR
lbl_80149974:
    lwz r3, 0x40(r30)
    rlwinm. r0, r3, 0, 14, 14
    bne lbl_801499F8
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_80149998
    lwz r3, 0x7c(r30)
    addi r4, r30, 0x10
    addi r5, r30, 0x28
    bl PSMTXMultVec
lbl_80149998:
    lwz r0, 0x40(r30)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_801499B4
    lwz r3, 0x80(r30)
    addi r4, r30, 0x1c
    addi r5, r30, 0x34
    bl PSMTXMultVecSR
lbl_801499B4:
    lha r3, 0x66(r30)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x66(r30)
    bge lbl_801499F8
    lha r0, 0x5e(r30)
    li r28, 0x0
    sth r0, 0x66(r30)
    b lbl_801499EC
lbl_801499D8:
    mr r3, r30
    addi r5, r30, 0x68
    li r4, 0x0
    bl fn_8014928C
    addi r28, r28, 0x1
lbl_801499EC:
    lha r0, 0x60(r30)
    cmpw r28, r0
    blt lbl_801499D8
lbl_801499F8:
    lwz r29, 0xc(r30)
    li r28, 0x0
    b lbl_80149A10
lbl_80149A04:
    bl fn_80148F0C
    lwz r29, 0x8(r29)
    addi r28, r28, 0x1
lbl_80149A10:
    lwz r3, 0x0(r29)
    cmplwi r3, 0x1
    bne lbl_80149A04
    lwz r3, 0x40(r30)
    rlwinm. r0, r3, 0, 14, 14
    bne lbl_80149A64
    lha r4, 0x5c(r30)
    extsh. r0, r4
    bne lbl_80149A40
    oris r0, r3, 0x2
    stw r0, 0x40(r30)
    b lbl_80149A64
lbl_80149A40:
    extsh. r0, r4
    bge lbl_80149A50
    li r28, 0x1
    b lbl_80149A64
lbl_80149A50:
    subi r3, r4, 0x1
    extsh. r0, r3
    sth r3, 0x5c(r30)
    ble lbl_80149A64
    li r28, 0x1
lbl_80149A64:
    cmpwi r28, 0x0
    beq lbl_80149A78
    lwz r0, 0x40(r30)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80149A84
lbl_80149A78:
    lwz r3, 0x44(r30)
    bl fn_801D7E68
    li r31, 0x1
lbl_80149A84:
    mr r3, r31
lbl_80149A88:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80149AA8() {
    nofralloc
    lwz r7, 0x54(r3)
    b lbl_80149AD8
lbl_80149AB0:
    lwz r5, 0x4(r4)
    subi r6, r4, 0x4
    lwz r4, 0x8(r4)
    stw r4, 0x8(r5)
    stw r5, 0x4(r4)
    lwz r4, lbl_80277344(r13)
    lwz r0, 0x0(r4)
    stw r0, 0x0(r6)
    stw r6, 0x0(r4)
    lwz r7, 0x8(r7)
lbl_80149AD8:
    lwz r4, 0x0(r7)
    cmplwi r4, 0x1
    bne lbl_80149AB0
    lwz r4, 0x8(r3)
    subi r5, r3, 0x4
    lwz r3, 0xc(r3)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_8027733C(r13)
    lwz r0, 0x0(r3)
    stw r0, 0x0(r5)
    stw r5, 0x0(r3)
    blr
}

asm void fn_80149B0C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r31, 0xc(r3)
    b lbl_80149B34
lbl_80149B2C:
    bl fn_80149AA8
    lwz r31, 0x8(r31)
lbl_80149B34:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x1
    bne lbl_80149B2C
    mr r3, r30
    bl TskFree
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80149B60() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, fn_8014981C@ha
    stw r0, 0x24(r1)
    addi r0, r5, fn_8014981C@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    mr r4, r0
    stw r29, 0x14(r1)
    mr r29, r3
    li r3, 0x10
    lwz r5, lbl_80277374(r13)
    bl fn_80014F24
    mr. r31, r3
    bne lbl_80149BA8
    li r3, 0x0
    b lbl_80149CA4
lbl_80149BA8:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    rlwinm. r0, r30, 0, 7, 7
    mr r30, r3
    beq lbl_80149BE0
    lis r4, fn_80148CF4@ha
    li r5, 0x19
    addi r4, r4, fn_80148CF4@l
    li r6, 0x0
    bl fn_801D8520
    b lbl_80149BF4
lbl_80149BE0:
    lis r4, fn_80148CF4@ha
    li r5, 0x19
    addi r4, r4, fn_80148CF4@l
    li r6, 0xff
    bl fn_801D8520
lbl_80149BF4:
    lis r4, fn_80149B0C@ha
    mr r3, r30
    addi r5, r4, fn_80149B0C@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x94
    bl memset
    li r3, 0x1
    addi r0, r31, 0x4
    stw r3, 0x4(r31)
    cmplwi r29, 0x0
    stw r0, 0x8(r31)
    stw r0, 0xc(r31)
    stw r30, 0x44(r31)
    stw r29, 0x54(r31)
    beq lbl_80149C4C
    lwz r3, 0x14(r29)
    addi r0, r3, 0x1
    sth r0, 0x58(r31)
lbl_80149C4C:
    li r0, 0x0
    lis r3, 0x1
    stw r0, 0x84(r31)
    addi r0, r3, -0x8000
    li r5, 0x2e38
    li r4, 0x10
    stw r0, 0x88(r31)
    li r0, 0x1
    lfs f2, lbl_8027B0F0(r2)
    mr r3, r31
    stw r5, 0x8c(r31)
    lfs f1, lbl_8027B0D0(r2)
    sth r4, 0x64(r31)
    lfs f0, lbl_8027B0D4(r2)
    sth r0, 0x60(r31)
    stfs f2, 0x90(r31)
    stfs f1, 0x10(r31)
    stfs f1, 0x14(r31)
    stfs f1, 0x18(r31)
    stfs f0, 0x1c(r31)
    stfs f1, 0x20(r31)
    stfs f1, 0x24(r31)
lbl_80149CA4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80149CC0() {
    nofralloc
    stwu r1, -0x200(r1)
    mflr r0
    stw r0, 0x204(r1)
    stfd f31, 0x1f0(r1)
    psq_st f31, 0x1f8(r1), 0, 0
    stfd f30, 0x1e0(r1)
    psq_st f30, 0x1e8(r1), 0, 0
    stfd f29, 0x1d0(r1)
    psq_st f29, 0x1d8(r1), 0, 0
    stfd f28, 0x1c0(r1)
    psq_st f28, 0x1c8(r1), 0, 0
    stfd f27, 0x1b0(r1)
    psq_st f27, 0x1b8(r1), 0, 0
    stfd f26, 0x1a0(r1)
    psq_st f26, 0x1a8(r1), 0, 0
    stfd f25, 0x190(r1)
    psq_st f25, 0x198(r1), 0, 0
    stfd f24, 0x180(r1)
    psq_st f24, 0x188(r1), 0, 0
    stfd f23, 0x170(r1)
    psq_st f23, 0x178(r1), 0, 0
    stfd f22, 0x160(r1)
    psq_st f22, 0x168(r1), 0, 0
    stfd f21, 0x150(r1)
    psq_st f21, 0x158(r1), 0, 0
    stmw r27, 0x13c(r1)
    mr r28, r3
    mr r29, r4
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
    lwz r3, 0x0(r28)
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_80149DB0
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_80149D8C
    lwz r3, 0x18(r28)
    li r6, -0x1
    lwz r4, 0x20(r28)
    lwz r3, 0x114(r3)
    lwz r5, 0x14(r29)
    bl fn_80114B0C
    b lbl_80149D98
lbl_80149D8C:
    lwz r3, 0x20(r28)
    lwz r4, 0x14(r29)
    bl fn_80114AE4
lbl_80149D98:
    cmplwi r3, 0x0
    bne lbl_80149DA8
    lwz r3, 0x18(r29)
    b lbl_80149DB4
lbl_80149DA8:
    stw r3, 0x18(r29)
    b lbl_80149DB4
lbl_80149DB0:
    lwz r3, 0x18(r29)
lbl_80149DB4:
    addi r4, r29, 0x20
    addi r5, r1, 0x2c
    bl PSMTXMultVec
    lfs f1, 0x2c(r1)
    addi r3, r1, 0xe8
    lfs f2, 0x30(r1)
    addi r4, r1, 0xa8
    lfs f3, 0x34(r1)
    addi r5, r1, 0x68
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    bl GXProject
    lfs f3, 0x10(r1)
    li r3, 0xa0
    lfs f2, lbl_8027B0F8(r2)
    li r4, 0x0
    lfs f1, 0xc(r1)
    lfs f0, lbl_8027B0FC(r2)
    fdivs f22, f3, f2
    lwz r5, 0x24(r28)
    addi r0, r5, 0x2
    clrlwi r5, r0, 16
    fdivs f21, f1, f0
    bl GXBegin
    lfs f0, 0x2c(r1)
    lis r27, 0x4330
    lis r31, 0xcc01
    stw r27, 0x118(r1)
    lfd f24, lbl_8027B118(r2)
    li r30, 0x0
    stfs f0, -0x8000(r31)
    lfs f1, lbl_8027B100(r2)
    lfs f0, 0x30(r1)
    stw r27, 0x128(r1)
    lfs f25, lbl_8027B104(r2)
    stfs f0, -0x8000(r31)
    lfd f26, lbl_8027B120(r2)
    lfs f0, 0x34(r1)
    lfs f27, lbl_8027B108(r2)
    stfs f0, -0x8000(r31)
    lfs f28, lbl_8027B10C(r2)
    lbz r0, 0x33(r28)
    lfs f0, 0x44(r28)
    stw r0, 0x11c(r1)
    lbz r4, 0x32(r28)
    lfd f2, 0x118(r1)
    lbz r3, 0x31(r28)
    fsubs f2, f2, f24
    lbz r0, 0x30(r28)
    lfs f29, lbl_8027B0F8(r2)
    stb r0, -0x8000(r31)
    fmuls f0, f2, f0
    lfs f30, lbl_8027B0FC(r2)
    stb r3, -0x8000(r31)
    lfs f31, lbl_8027B110(r2)
    fctiwz f0, f0
    stb r4, -0x8000(r31)
    stfd f0, 0x120(r1)
    lwz r0, 0x124(r1)
    stb r0, -0x8000(r31)
    stfs f22, -0x8000(r31)
    stfs f21, -0x8000(r31)
    lwz r0, 0x24(r28)
    stw r0, 0x12c(r1)
    lfd f0, 0x128(r1)
    fsubs f0, f0, f24
    fdivs f23, f1, f0
    b lbl_8014A040
lbl_80149EC8:
    xoris r0, r30, 0x8000
    stw r27, 0x128(r1)
    lwz r7, lbl_8027703C(r13)
    addi r3, r1, 0x38
    stw r0, 0x12c(r1)
    addi r4, r1, 0x14
    addi r5, r1, 0x20
    lfd f0, 0x128(r1)
    fsubs f0, f0, f26
    fmuls f0, f23, f0
    fmuls f0, f25, f0
    fctiwz f0, f0
    stfd f0, 0x120(r1)
    lwz r6, 0x124(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r6, r6, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f3, r7, r6
    lfsx f2, r7, r0
    stfs f2, 0x20(r1)
    stfs f3, 0x24(r1)
    stfs f27, 0x28(r1)
    lfs f1, 0x30(r29)
    lfs f0, 0x2c(r29)
    fmuls f1, f3, f1
    fmuls f0, f2, f0
    stfs f27, 0x1c(r1)
    fmuls f1, f28, f1
    fmuls f0, f28, f0
    stfs f1, 0x18(r1)
    stfs f0, 0x14(r1)
    bl PSMTXMultVecSR
    lfs f1, 0x20(r1)
    addi r3, r1, 0xe8
    lfs f0, 0x2c(r1)
    addi r4, r1, 0xa8
    lfs f4, 0x24(r1)
    addi r5, r1, 0x68
    fadds f1, f1, f0
    lfs f3, 0x30(r1)
    lfs f2, 0x28(r1)
    addi r6, r1, 0x10
    lfs f0, 0x34(r1)
    fadds f3, f4, f3
    fadds f0, f2, f0
    stfs f1, 0x20(r1)
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stfs f3, 0x24(r1)
    stfs f0, 0x28(r1)
    stfs f1, -0x8000(r31)
    lfs f0, 0x24(r1)
    stw r27, 0x118(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x28(r1)
    stfs f0, -0x8000(r31)
    lbz r0, 0x37(r28)
    lfs f0, 0x44(r28)
    stw r0, 0x11c(r1)
    lbz r10, 0x36(r28)
    lfd f2, 0x118(r1)
    lbz r9, 0x35(r28)
    fsubs f2, f2, f24
    lbz r0, 0x34(r28)
    stb r0, -0x8000(r31)
    fmuls f0, f2, f0
    stb r9, -0x8000(r31)
    fctiwz f0, f0
    stb r10, -0x8000(r31)
    stfd f0, 0x130(r1)
    lwz r0, 0x134(r1)
    stb r0, -0x8000(r31)
    lfs f2, 0x24(r1)
    lfs f3, 0x28(r1)
    bl GXProject
    lfs f1, 0x10(r1)
    addi r30, r30, 0x1
    lfs f0, 0xc(r1)
    fdivs f2, f1, f29
    fdivs f1, f0, f30
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    fsubs f0, f2, f22
    fsubs f2, f1, f21
    lfs f1, 0x28(r28)
    lfs f3, 0x2c(r28)
    fsubs f1, f31, f1
    fsubs f3, f31, f3
    fmadds f0, f1, f0, f22
    fmadds f1, f3, f2, f21
    stfs f0, -0x8000(r31)
    stfs f1, -0x8000(r31)
lbl_8014A040:
    lwz r3, 0x24(r28)
    addi r0, r3, 0x1
    cmplw r30, r0
    blt lbl_80149EC8
    psq_l f31, 0x1f8(r1), 0, 0
    lfd f31, 0x1f0(r1)
    psq_l f30, 0x1e8(r1), 0, 0
    lfd f30, 0x1e0(r1)
    psq_l f29, 0x1d8(r1), 0, 0
    lfd f29, 0x1d0(r1)
    psq_l f28, 0x1c8(r1), 0, 0
    lfd f28, 0x1c0(r1)
    psq_l f27, 0x1b8(r1), 0, 0
    lfd f27, 0x1b0(r1)
    psq_l f26, 0x1a8(r1), 0, 0
    lfd f26, 0x1a0(r1)
    psq_l f25, 0x198(r1), 0, 0
    lfd f25, 0x190(r1)
    psq_l f24, 0x188(r1), 0, 0
    lfd f24, 0x180(r1)
    psq_l f23, 0x178(r1), 0, 0
    lfd f23, 0x170(r1)
    psq_l f22, 0x168(r1), 0, 0
    lfd f22, 0x160(r1)
    psq_l f21, 0x158(r1), 0, 0
    lfd f21, 0x150(r1)
    lmw r27, 0x13c(r1)
    lwz r0, 0x204(r1)
    mtlr r0
    addi r1, r1, 0x200
    blr
}

asm void fn_8014A0BC() {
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
    stmw r27, 0x8c(r1)
    mr r28, r3
    mr r29, r4
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0x2c
    bl PSMTXCopy
    lwz r3, 0x0(r28)
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_8014A168
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_8014A144
    lwz r3, 0x18(r28)
    li r6, -0x1
    lwz r4, 0x20(r28)
    lwz r3, 0x114(r3)
    lwz r5, 0x14(r29)
    bl fn_80114B0C
    b lbl_8014A150
lbl_8014A144:
    lwz r3, 0x20(r28)
    lwz r4, 0x14(r29)
    bl fn_80114AE4
lbl_8014A150:
    cmplwi r3, 0x0
    bne lbl_8014A160
    lwz r3, 0x18(r29)
    b lbl_8014A16C
lbl_8014A160:
    stw r3, 0x18(r29)
    b lbl_8014A16C
lbl_8014A168:
    lwz r3, 0x18(r29)
lbl_8014A16C:
    addi r4, r29, 0x20
    addi r5, r1, 0x20
    bl PSMTXMultVec
    lwz r5, 0x24(r28)
    li r3, 0xa0
    li r4, 0x0
    addi r0, r5, 0x2
    clrlwi r5, r0, 16
    bl GXBegin
    lfs f0, 0x20(r1)
    lis r27, 0x4330
    lis r31, 0xcc01
    stw r27, 0x60(r1)
    lfd f27, lbl_8027B118(r2)
    li r30, 0x0
    stfs f0, -0x8000(r31)
    lfs f1, lbl_8027B100(r2)
    lfs f0, 0x24(r1)
    stw r27, 0x70(r1)
    lfs f28, lbl_8027B104(r2)
    stfs f0, -0x8000(r31)
    lfd f29, lbl_8027B120(r2)
    lfs f0, 0x28(r1)
    lfs f30, lbl_8027B108(r2)
    stfs f0, -0x8000(r31)
    lfs f31, lbl_8027B10C(r2)
    lbz r0, 0x33(r28)
    lfs f0, 0x44(r28)
    stw r0, 0x64(r1)
    lbz r4, 0x32(r28)
    lfd f2, 0x60(r1)
    lbz r3, 0x31(r28)
    fsubs f2, f2, f27
    lbz r0, 0x30(r28)
    stb r0, -0x8000(r31)
    fmuls f0, f2, f0
    stb r3, -0x8000(r31)
    fctiwz f0, f0
    stb r4, -0x8000(r31)
    stfd f0, 0x68(r1)
    lwz r0, 0x6c(r1)
    stb r0, -0x8000(r31)
    lwz r0, 0x24(r28)
    stw r0, 0x74(r1)
    lfd f0, 0x70(r1)
    fsubs f0, f0, f27
    fdivs f26, f1, f0
    b lbl_8014A340
lbl_8014A22C:
    xoris r0, r30, 0x8000
    stw r27, 0x70(r1)
    lwz r7, lbl_8027703C(r13)
    addi r3, r1, 0x2c
    stw r0, 0x74(r1)
    addi r4, r1, 0x8
    addi r5, r1, 0x14
    lfd f0, 0x70(r1)
    fsubs f0, f0, f29
    fmuls f0, f26, f0
    fmuls f0, f28, f0
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r6, 0x6c(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r6, r6, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f3, r7, r6
    lfsx f2, r7, r0
    stfs f2, 0x14(r1)
    stfs f3, 0x18(r1)
    stfs f30, 0x1c(r1)
    lfs f1, 0x30(r29)
    lfs f0, 0x2c(r29)
    fmuls f1, f3, f1
    fmuls f0, f2, f0
    stfs f30, 0x10(r1)
    fmuls f1, f31, f1
    fmuls f0, f31, f0
    stfs f1, 0xc(r1)
    stfs f0, 0x8(r1)
    bl PSMTXMultVecSR
    lfs f1, 0x14(r1)
    addi r30, r30, 0x1
    lfs f0, 0x20(r1)
    lfs f3, 0x18(r1)
    fadds f4, f1, f0
    lfs f2, 0x24(r1)
    lfs f1, 0x1c(r1)
    lfs f0, 0x28(r1)
    fadds f2, f3, f2
    stfs f4, 0x14(r1)
    fadds f0, f1, f0
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f4, -0x8000(r31)
    lfs f0, 0x18(r1)
    stw r27, 0x60(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x1c(r1)
    stfs f0, -0x8000(r31)
    lbz r0, 0x37(r28)
    lfs f0, 0x44(r28)
    stw r0, 0x64(r1)
    lbz r4, 0x36(r28)
    lfd f1, 0x60(r1)
    lbz r3, 0x35(r28)
    fsubs f1, f1, f27
    lbz r0, 0x34(r28)
    stb r0, -0x8000(r31)
    fmuls f0, f1, f0
    stb r3, -0x8000(r31)
    fctiwz f0, f0
    stb r4, -0x8000(r31)
    stfd f0, 0x78(r1)
    lwz r0, 0x7c(r1)
    stb r0, -0x8000(r31)
lbl_8014A340:
    lwz r3, 0x24(r28)
    addi r0, r3, 0x1
    cmplw r30, r0
    blt lbl_8014A22C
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
    lmw r27, 0x8c(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_8014A394() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    lwz r31, 0x2c(r3)
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_8014A570
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8014A570
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_8014A410
    lwz r3, 0x18(r31)
    cmplwi r3, 0x0
    beq lbl_8014A410
    lis r4, 0x8
    lwz r5, 0x130(r3)
    addi r0, r4, 0x2
    and. r0, r5, r0
    bne lbl_8014A570
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_8014A570
    bl fn_800E42F0
    cmpwi r3, 0x0
    bne lbl_8014A570
lbl_8014A410:
    lwz r3, 0x0(r31)
    li r4, 0x1
    bl fn_80147F94
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8014A4F4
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
    lwz r30, 0x14(r31)
    b lbl_8014A4E4
lbl_8014A4D8:
    mr r3, r31
    bl fn_80149CC0
    lwz r30, 0x8(r30)
lbl_8014A4E4:
    lwz r4, 0x0(r30)
    cmplwi r4, 0x1
    bne lbl_8014A4D8
    b lbl_8014A560
lbl_8014A4F4:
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
    lwz r30, 0x14(r31)
    b lbl_8014A554
lbl_8014A548:
    mr r3, r31
    bl fn_8014A0BC
    lwz r30, 0x8(r30)
lbl_8014A554:
    lwz r4, 0x0(r30)
    cmplwi r4, 0x1
    bne lbl_8014A548
lbl_8014A560:
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8014A570:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8014A588() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    mr r30, r3
    beq lbl_8014A64C
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8014A62C
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r5, 0x58(r3)
    cmpwi r5, 0x3e9
    bne lbl_8014A5E8
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_8014A5E8
    li r0, 0xf1
    stw r0, 0x4(r30)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_8014AA50
lbl_8014A5E8:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf1
    beq lbl_8014A62C
    lis r3, lbl_8022342C@ha
    lwz r0, 0x1c(r30)
    addi r3, r3, lbl_8022342C@l
    lwz r3, 0x54(r3)
    cmpw r3, r0
    bne lbl_8014A62C
    lwz r0, 0x3c(r30)
    cmplw r5, r0
    bne lbl_8014A62C
    li r0, 0xef
    stw r0, 0x4(r30)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_8014AA50
lbl_8014A62C:
    clrlwi. r0, r4, 31
    beq lbl_8014A644
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_8014AA50
lbl_8014A644:
    li r3, 0x0
    b lbl_8014AA50
lbl_8014A64C:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf1
    beq lbl_8014A690
    lwz r3, 0x18(r30)
    mr r4, r30
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_8014A680
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf0
    beq lbl_8014A680
    li r0, 0xef
    stw r0, 0x4(r30)
lbl_8014A680:
    cmpwi r3, 0x2
    bne lbl_8014A690
    li r0, 0xf1
    stw r0, 0x4(r30)
lbl_8014A690:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf0
    beq lbl_8014A6B4
    bge lbl_8014A6CC
    cmpwi r0, 0x3
    bge lbl_8014A6CC
    cmpwi r0, 0x0
    bge lbl_8014A6B4
    b lbl_8014A6CC
lbl_8014A6B4:
    mr r3, r30
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_8014A6CC
    li r3, 0x0
    b lbl_8014AA50
lbl_8014A6CC:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xef
    beq lbl_8014A9E0
    bge lbl_8014A700
    cmpwi r0, 0x1
    beq lbl_8014A7BC
    bge lbl_8014A6F4
    cmpwi r0, 0x0
    bge lbl_8014A710
    b lbl_8014AA4C
lbl_8014A6F4:
    cmpwi r0, 0x3
    bge lbl_8014AA4C
    b lbl_8014A85C
lbl_8014A700:
    cmpwi r0, 0xf1
    beq lbl_8014AA38
    bge lbl_8014AA4C
    b lbl_8014AA18
lbl_8014A710:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_8014A744
    lwz r4, 0x14(r30)
    lfs f1, lbl_8027B128(r2)
    b lbl_8014A738
lbl_8014A728:
    lfs f0, 0x1c(r3)
    fmuls f0, f0, f1
    stfs f0, 0x1c(r3)
    lwz r4, 0x8(r4)
lbl_8014A738:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_8014A728
lbl_8014A744:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 10, 10
    bne lbl_8014A778
    lwz r4, 0x14(r30)
    b lbl_8014A76C
lbl_8014A758:
    lfs f0, 0x1c(r3)
    stfs f0, 0x2c(r3)
    lfs f0, 0x1c(r3)
    stfs f0, 0x30(r3)
    lwz r4, 0x8(r4)
lbl_8014A76C:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_8014A758
lbl_8014A778:
    lha r3, 0x40(r30)
    extsh. r0, r3
    beq lbl_8014A7B4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f2, lbl_8027B120(r2)
    stw r0, 0x8(r1)
    lfs f3, lbl_8027B128(r2)
    lfd f1, 0x8(r1)
    lfs f0, lbl_8027B108(r2)
    fsubs f1, f1, f2
    fdivs f1, f3, f1
    stfs f1, 0x48(r30)
    stfs f0, 0x44(r30)
lbl_8014A7B4:
    li r0, 0x1
    stw r0, 0x4(r30)
lbl_8014A7BC:
    lwz r3, 0x0(r30)
    rlwinm. r0, r3, 0, 14, 14
    bne lbl_8014A854
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_8014A80C
    lha r3, 0x42(r30)
    lis r0, 0x4330
    lfs f1, 0x4c(r30)
    xoris r3, r3, 0x8000
    lfs f0, 0x50(r30)
    stw r3, 0xc(r1)
    fsubs f2, f1, f0
    lfd f1, lbl_8027B120(r2)
    stw r0, 0x8(r1)
    lfd f0, 0x8(r1)
    fneg f2, f2
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x48(r30)
    b lbl_8014A854
lbl_8014A80C:
    lha r0, 0x40(r30)
    cmpwi r0, 0x0
    beq lbl_8014A84C
    lfs f2, 0x44(r30)
    lfs f1, 0x48(r30)
    lfs f0, lbl_8027B128(r2)
    fadds f1, f2, f1
    stfs f1, 0x44(r30)
    lha r3, 0x40(r30)
    subi r0, r3, 0x1
    sth r0, 0x40(r30)
    lfs f1, 0x44(r30)
    fcmpo cr0, f1, f0
    ble lbl_8014AA4C
    stfs f0, 0x44(r30)
    b lbl_8014AA4C
lbl_8014A84C:
    lfs f0, lbl_8027B128(r2)
    stfs f0, 0x44(r30)
lbl_8014A854:
    li r0, 0x2
    stw r0, 0x4(r30)
lbl_8014A85C:
    lwz r3, 0x0(r30)
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_8014A8EC
    lha r0, 0x42(r30)
    lwz r3, 0x54(r30)
    mulli r0, r0, 0xc
    lfsx f0, r3, r0
    stfs f0, 0x44(r30)
    lha r0, 0x42(r30)
    lwz r3, 0x54(r30)
    mulli r0, r0, 0xc
    add r3, r3, r0
    lfs f1, 0x4(r3)
    bl __cvt_fp2unsigned
    lwz r0, 0x0(r30)
    or r0, r0, r3
    stw r0, 0x0(r30)
    lha r0, 0x42(r30)
    lwz r3, 0x54(r30)
    mulli r0, r0, 0xc
    add r3, r3, r0
    lfs f1, 0x8(r3)
    bl __cvt_fp2unsigned
    lwz r0, 0x0(r30)
    andc r0, r0, r3
    stw r0, 0x0(r30)
    lha r3, 0x42(r30)
    addi r0, r3, 0x1
    sth r0, 0x42(r30)
    extsh r3, r0
    lha r0, 0x40(r30)
    cmpw r3, r0
    blt lbl_8014A9B4
    li r0, 0x0
    sth r0, 0x42(r30)
    b lbl_8014A9B4
lbl_8014A8EC:
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_8014A9B4
    lfs f2, 0x44(r30)
    lfs f1, 0x48(r30)
    lfs f0, lbl_8027B108(r2)
    fadds f1, f2, f1
    stfs f1, 0x44(r30)
    lfs f1, 0x48(r30)
    fcmpo cr0, f1, f0
    bge lbl_8014A964
    lfs f0, 0x44(r30)
    lfs f1, 0x50(r30)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_8014A9B4
    stfs f1, 0x44(r30)
    lis r0, 0x4330
    lfd f1, lbl_8027B120(r2)
    lha r3, 0x40(r30)
    stw r0, 0x8(r1)
    xoris r0, r3, 0x8000
    lfs f3, 0x4c(r30)
    stw r0, 0xc(r1)
    lfs f2, 0x50(r30)
    lfd f0, 0x8(r1)
    fsubs f2, f3, f2
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x48(r30)
    b lbl_8014A9B4
lbl_8014A964:
    lfs f0, 0x44(r30)
    lfs f1, 0x4c(r30)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_8014A9B4
    stfs f1, 0x44(r30)
    lis r0, 0x4330
    lfd f1, lbl_8027B120(r2)
    lha r3, 0x42(r30)
    lfs f2, 0x4c(r30)
    xoris r3, r3, 0x8000
    lfs f0, 0x50(r30)
    stw r3, 0xc(r1)
    fsubs f2, f2, f0
    stw r0, 0x8(r1)
    lfd f0, 0x8(r1)
    fneg f2, f2
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x48(r30)
lbl_8014A9B4:
    lwz r3, 0x38(r30)
    cmplwi r3, 0x0
    beq lbl_8014AA4C
    subi r0, r3, 0x1
    stw r0, 0x38(r30)
    lwz r0, 0x38(r30)
    cmplwi r0, 0x0
    bne lbl_8014AA4C
    li r0, 0xef
    stw r0, 0x4(r30)
    b lbl_8014AA4C
lbl_8014A9E0:
    lfs f2, lbl_8027B128(r2)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    li r0, 0xf0
    lfd f1, lbl_8027B120(r2)
    stfs f2, 0x44(r30)
    lha r3, 0x42(r30)
    xoris r3, r3, 0x8000
    stw r3, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x48(r30)
    stw r0, 0x4(r30)
lbl_8014AA18:
    lfs f2, 0x44(r30)
    lfs f1, 0x48(r30)
    lfs f0, lbl_8027B108(r2)
    fsubs f1, f2, f1
    stfs f1, 0x44(r30)
    lfs f1, 0x44(r30)
    fcmpo cr0, f1, f0
    bgt lbl_8014AA4C
lbl_8014AA38:
    lwz r3, 0x8(r30)
    bl fn_801D7E68
    li r0, -0x1
    li r31, 0x1
    stw r0, 0x4(r30)
lbl_8014AA4C:
    mr r3, r31
lbl_8014AA50:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8014AA68() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r6, 0x14(r3)
    b lbl_8014AA90
lbl_8014AA7C:
    lwz r5, lbl_80277340(r13)
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r4)
    stw r4, 0x0(r5)
    lwz r6, 0x8(r6)
lbl_8014AA90:
    lwz r4, 0x0(r6)
    cmplwi r4, 0x1
    bne lbl_8014AA7C
    bl TskFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8014AAB0() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r8, fn_8014A588@ha
    stw r0, 0x34(r1)
    addi r0, r8, fn_8014A588@l
    stmw r25, 0x14(r1)
    mr r29, r5
    mr r27, r3
    mr r28, r4
    mr r30, r6
    mr r3, r7
    mr r4, r0
    lwz r5, lbl_80277378(r13)
    bl fn_80014F24
    mr. r31, r3
    bne lbl_8014AAF8
    li r3, 0x0
    b lbl_8014AC18
lbl_8014AAF8:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_8014A394@ha
    li r5, 0x19
    addi r4, r4, fn_8014A394@l
    mr r26, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_8014AA68@ha
    mr r3, r26
    addi r5, r4, fn_8014AA68@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x58
    bl memset
    li r3, 0x1
    addi r0, r31, 0xc
    stw r3, 0xc(r31)
    li r25, 0x0
    stw r0, 0x10(r31)
    stw r0, 0x14(r31)
    stw r26, 0x8(r31)
    b lbl_8014ABD0
lbl_8014AB6C:
    lwz r4, lbl_80277340(r13)
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_8014AB84
    li r26, 0x0
    b lbl_8014AB90
lbl_8014AB84:
    lwz r0, 0x0(r3)
    addi r26, r3, 0x4
    stw r0, 0x0(r4)
lbl_8014AB90:
    cmplwi r26, 0x0
    beq lbl_8014ABCC
    addi r3, r26, 0x4
    li r4, 0x0
    li r5, 0x30
    bl memset
    lwz r3, 0x14(r31)
    addi r4, r26, 0x4
    addi r0, r31, 0xc
    stw r4, 0x4(r3)
    stw r26, 0x4(r26)
    stw r0, 0x8(r26)
    lwz r0, 0x14(r31)
    stw r0, 0xc(r26)
    stw r4, 0x14(r31)
lbl_8014ABCC:
    addi r25, r25, 0x1
lbl_8014ABD0:
    cmplw r25, r28
    blt lbl_8014AB6C
    cmplwi r29, 0x0
    stw r27, 0x0(r31)
    beq lbl_8014ABE8
    stw r29, 0x18(r31)
lbl_8014ABE8:
    stw r30, 0x20(r31)
    li r0, 0x10
    lfs f0, lbl_8027B128(r2)
    li r4, 0x0
    stw r0, 0x24(r31)
    li r0, 0x8
    mr r3, r31
    stfs f0, 0x28(r31)
    stfs f0, 0x2c(r31)
    sth r4, 0x40(r31)
    sth r0, 0x42(r31)
    stfs f0, 0x44(r31)
lbl_8014AC18:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8014AC2C() {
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
    stfd f25, 0xe0(r1)
    psq_st f25, 0xe8(r1), 0, 0
    stfd f24, 0xd0(r1)
    psq_st f24, 0xd8(r1), 0, 0
    stmw r23, 0xac(r1)
    mr r27, r4
    mr r26, r3
    lha r0, 0x3e(r4)
    mr r28, r5
    cmpwi r0, 0x2
    blt lbl_8014B7E0
    lha r4, 0x3c(r27)
    cmpw r0, r4
    bne lbl_8014ACB8
    lha r3, 0x40(r27)
    addi r3, r3, 0x1
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r30, r0, r3
    b lbl_8014ACBC
lbl_8014ACB8:
    li r30, 0x0
lbl_8014ACBC:
    addi r3, r1, 0x68
    bl PSMTXIdentity
    lfs f1, lbl_8027B134(r2)
    lfs f0, 0x7c(r26)
    lwz r4, 0x10(r26)
    fmuls f1, f1, f0
    lfs f0, 0x30(r27)
    lfs f3, lbl_8027B130(r2)
    rlwinm. r0, r4, 0, 10, 10
    lfs f2, 0x70(r26)
    fmuls f28, f1, f0
    fmuls f24, f3, f2
    beq lbl_8014AD20
    lha r3, 0x3e(r27)
    lis r0, 0x4330
    stw r0, 0x98(r1)
    subi r0, r3, 0x1
    lfd f2, lbl_8027B150(r2)
    xoris r0, r0, 0x8000
    lfs f0, lbl_8027B138(r2)
    stw r0, 0x9c(r1)
    lfd f1, 0x98(r1)
    fsubs f1, f1, f2
    fmuls f27, f1, f0
    b lbl_8014AD24
lbl_8014AD20:
    lfs f27, lbl_8027B13C(r2)
lbl_8014AD24:
    rlwinm. r0, r4, 0, 11, 11
    beq lbl_8014AD8C
    lwz r3, 0x58(r26)
    addi r4, r26, 0x40
    addi r5, r1, 0x2c
    li r23, 0x0
    lwz r3, 0x0(r3)
    bl PSMTXMultVec
    lwz r3, 0x58(r26)
    addi r4, r26, 0x4c
    addi r5, r1, 0x20
    lwz r3, 0x4(r3)
    bl PSMTXMultVec
    lfs f1, 0x20(r1)
    lfs f0, 0x2c(r1)
    lfs f3, 0x24(r1)
    lfs f2, 0x30(r1)
    fsubs f4, f1, f0
    lfs f1, 0x28(r1)
    lfs f0, 0x34(r1)
    fsubs f2, f3, f2
    stfs f4, 0x14(r1)
    fsubs f0, f1, f0
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8014ADF4
lbl_8014AD8C:
    lwz r4, 0x38(r27)
    slwi r0, r30, 1
    lwz r3, 0x58(r26)
    lhax r23, r4, r0
    slwi r0, r23, 2
    lwzx r4, r3, r0
    add r3, r3, r0
    lfs f2, 0xc(r4)
    stfs f2, 0x2c(r1)
    lfs f1, 0x1c(r4)
    stfs f1, 0x30(r1)
    lfs f4, 0x2c(r4)
    stfs f4, 0x34(r1)
    lwz r3, 0x4(r3)
    lfs f0, 0xc(r3)
    stfs f0, 0x20(r1)
    fsubs f2, f0, f2
    lfs f0, 0x1c(r3)
    stfs f0, 0x24(r1)
    fsubs f1, f0, f1
    lfs f3, 0x2c(r3)
    fsubs f0, f3, f4
    stfs f3, 0x28(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_8014ADF4:
    lfs f1, 0x18(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027B140(r2)
    fadds f0, f1, f0
    stfs f0, 0x18(r1)
    bl PSVECMag
    lfs f0, lbl_8027B144(r2)
    fcmpu cr0, f0, f1
    beq lbl_8014AE44
    lfs f0, lbl_8027B13C(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x5c(r1)
    stfs f1, 0x60(r1)
    stfs f0, 0x64(r1)
lbl_8014AE44:
    lwz r4, 0x58(r26)
    slwi r0, r23, 2
    lfs f6, 0x64(r1)
    addi r3, r1, 0x8
    lwzx r4, r4, r0
    lfs f5, 0x5c(r1)
    lfs f3, 0x4(r4)
    lfs f7, 0x60(r1)
    stfs f3, 0x14(r1)
    fmuls f1, f7, f3
    lfs f2, 0x14(r4)
    stfs f2, 0x18(r1)
    fmuls f0, f6, f2
    fmsubs f4, f5, f2, f1
    lfs f2, 0x24(r4)
    fmuls f1, f5, f2
    stfs f2, 0x1c(r1)
    fmsubs f0, f7, f2, f0
    stfs f4, 0x10(r1)
    fmsubs f1, f6, f3, f1
    stfs f0, 0x8(r1)
    stfs f1, 0xc(r1)
    bl PSVECMag
    lfs f0, lbl_8027B144(r2)
    fcmpu cr0, f0, f1
    beq lbl_8014AED8
    lfs f0, lbl_8027B13C(r2)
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
lbl_8014AED8:
    lfs f2, 0x14(r1)
    slwi r24, r30, 2
    lfs f8, 0x18(r1)
    addi r3, r1, 0x14
    lfs f7, 0x1c(r1)
    li r4, 0x4000
    lfs f6, 0x5c(r1)
    lfs f5, 0x60(r1)
    lfs f4, 0x64(r1)
    lfs f3, 0x8(r1)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    stfs f2, 0x68(r1)
    lfs f2, lbl_8027B148(r2)
    stfs f8, 0x78(r1)
    stfs f7, 0x88(r1)
    stfs f6, 0x6c(r1)
    stfs f5, 0x7c(r1)
    stfs f4, 0x8c(r1)
    stfs f3, 0x70(r1)
    stfs f1, 0x80(r1)
    stfs f0, 0x90(r1)
    lwz r5, 0x24(r27)
    lfs f1, 0x80(r26)
    lfsx f0, r5, r24
    fadds f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r5, 0x9c(r1)
    bl fn_80110274
    addi r3, r1, 0x68
    addi r4, r1, 0x14
    addi r5, r1, 0x8
    bl PSMTXMultVecSR
    addi r3, r1, 0x8
    bl PSVECMag
    lfs f0, lbl_8027B144(r2)
    fcmpu cr0, f0, f1
    beq lbl_8014AFA4
    lfs f0, lbl_8027B13C(r2)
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
lbl_8014AFA4:
    lwz r3, 0x28(r27)
    addi r8, r30, 0x1
    lfs f2, 0x14(r1)
    li r4, 0x0
    lfsx f3, r3, r24
    li r3, 0x98
    lfs f1, 0x18(r1)
    fmuls f10, f2, f3
    lfs f0, 0x1c(r1)
    fmuls f9, f1, f3
    lfs f5, 0x5c(r1)
    fmuls f8, f0, f3
    lfs f4, 0x60(r1)
    stfs f10, 0x8(r1)
    lfs f3, 0x64(r1)
    stfs f9, 0xc(r1)
    lfs f2, 0x2c(r1)
    stfs f8, 0x10(r1)
    lfs f1, 0x30(r1)
    lwz r5, 0x20(r27)
    lfs f0, 0x34(r1)
    lfsx f6, r5, r24
    fmuls f7, f4, f6
    fmuls f5, f5, f6
    fmuls f6, f3, f6
    stfs f7, 0x18(r1)
    fadds f4, f7, f9
    stfs f5, 0x14(r1)
    fadds f5, f5, f10
    fadds f3, f6, f8
    stfs f6, 0x1c(r1)
    fadds f1, f4, f1
    fadds f2, f5, f2
    lha r7, 0x3c(r27)
    fadds f0, f3, f0
    lha r5, 0x3e(r27)
    divw r6, r8, r7
    stfs f5, 0x44(r1)
    subi r0, r5, 0x1
    stfs f4, 0x48(r1)
    slwi r5, r0, 1
    stfs f3, 0x4c(r1)
    mullw r6, r6, r7
    addi r0, r5, 0x2
    stfs f2, 0x38(r1)
    clrlwi r5, r0, 16
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    subf r31, r6, r8
    bl GXBegin
    lfs f30, lbl_8027B144(r2)
    li r29, 0x0
    lfs f29, lbl_8027B148(r2)
    lis r24, 0x4330
    lfd f31, lbl_8027B150(r2)
    lis r25, 0xcc01
    b lbl_8014B5CC
lbl_8014B088:
    lwz r4, 0x38(r27)
    slwi r3, r30, 1
    slwi r0, r31, 1
    lfs f2, 0x38(r1)
    lhax r3, r4, r3
    lhax r0, r4, r0
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    cmpw r3, r0
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    beq lbl_8014B23C
    lwz r4, 0x58(r26)
    slwi r30, r0, 2
    addi r0, r30, 0x4
    lfs f0, lbl_8027B140(r2)
    lwzx r5, r4, r30
    addi r3, r1, 0x14
    lfs f3, 0xc(r5)
    stfs f3, 0x2c(r1)
    lfs f2, 0x1c(r5)
    stfs f2, 0x30(r1)
    lfs f5, 0x2c(r5)
    stfs f5, 0x34(r1)
    lwzx r4, r4, r0
    lfs f1, 0xc(r4)
    stfs f1, 0x20(r1)
    fsubs f3, f1, f3
    lfs f1, 0x1c(r4)
    stfs f1, 0x24(r1)
    fsubs f2, f1, f2
    lfs f4, 0x2c(r4)
    fadds f0, f2, f0
    fsubs f1, f4, f5
    stfs f2, 0x18(r1)
    stfs f4, 0x28(r1)
    stfs f3, 0x14(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl PSVECMag
    lfs f0, lbl_8027B144(r2)
    fcmpu cr0, f0, f1
    beq lbl_8014B164
    lfs f0, lbl_8027B13C(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x5c(r1)
    stfs f1, 0x60(r1)
    stfs f0, 0x64(r1)
lbl_8014B164:
    lwz r4, 0x58(r26)
    addi r3, r1, 0x8
    lfs f6, 0x64(r1)
    lwzx r4, r4, r30
    lfs f5, 0x5c(r1)
    lfs f3, 0x4(r4)
    lfs f7, 0x60(r1)
    stfs f3, 0x14(r1)
    fmuls f1, f7, f3
    lfs f2, 0x14(r4)
    stfs f2, 0x18(r1)
    fmuls f0, f6, f2
    fmsubs f4, f5, f2, f1
    lfs f2, 0x24(r4)
    fmuls f1, f5, f2
    stfs f2, 0x1c(r1)
    fmsubs f0, f7, f2, f0
    stfs f4, 0x10(r1)
    fmsubs f1, f6, f3, f1
    stfs f0, 0x8(r1)
    stfs f1, 0xc(r1)
    bl PSVECMag
    lfs f0, lbl_8027B144(r2)
    fcmpu cr0, f0, f1
    beq lbl_8014B1F4
    lfs f0, lbl_8027B13C(r2)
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
lbl_8014B1F4:
    lfs f8, 0x14(r1)
    lfs f7, 0x18(r1)
    lfs f6, 0x1c(r1)
    lfs f5, 0x5c(r1)
    lfs f4, 0x60(r1)
    lfs f3, 0x64(r1)
    lfs f2, 0x8(r1)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    stfs f8, 0x68(r1)
    stfs f7, 0x78(r1)
    stfs f6, 0x88(r1)
    stfs f5, 0x6c(r1)
    stfs f4, 0x7c(r1)
    stfs f3, 0x8c(r1)
    stfs f2, 0x70(r1)
    stfs f1, 0x80(r1)
    stfs f0, 0x90(r1)
lbl_8014B23C:
    lwz r4, 0x24(r27)
    slwi r23, r31, 2
    lfs f1, 0x80(r26)
    addi r3, r1, 0x14
    lfsx f0, r4, r23
    li r4, 0x4000
    fadds f0, f1, f0
    fmuls f0, f29, f0
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r5, 0x9c(r1)
    bl fn_80110274
    addi r3, r1, 0x68
    addi r4, r1, 0x14
    addi r5, r1, 0x8
    bl PSMTXMultVecSR
    addi r3, r1, 0x8
    bl PSVECMag
    fcmpu cr0, f30, f1
    beq lbl_8014B2B8
    lfs f0, lbl_8027B13C(r2)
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
lbl_8014B2B8:
    lwz r3, 0x28(r27)
    addi r4, r31, 0x1
    lfs f2, 0x14(r1)
    clrlwi. r0, r29, 31
    lfsx f3, r3, r23
    mr r30, r31
    lfs f1, 0x18(r1)
    fmuls f12, f2, f3
    lfs f0, 0x1c(r1)
    fmuls f11, f1, f3
    lfs f1, 0x5c(r1)
    fmuls f10, f0, f3
    lfs f0, 0x60(r1)
    stfs f12, 0x8(r1)
    lfs f6, 0x64(r1)
    stfs f11, 0xc(r1)
    lfs f5, 0x2c(r1)
    stfs f10, 0x10(r1)
    lfs f4, 0x30(r1)
    lwz r3, 0x20(r27)
    lfs f3, 0x34(r1)
    lfsx f9, r3, r23
    lfs f2, 0x44(r1)
    fmuls f8, f1, f9
    lfs f1, 0x48(r1)
    fmuls f7, f0, f9
    lfs f0, 0x4c(r1)
    fmuls f9, f6, f9
    stfs f8, 0x14(r1)
    fadds f8, f8, f12
    stfs f7, 0x18(r1)
    fadds f7, f7, f11
    fadds f6, f9, f10
    stfs f9, 0x1c(r1)
    fadds f5, f8, f5
    fadds f4, f7, f4
    lha r3, 0x3c(r27)
    fadds f3, f6, f3
    fsubs f2, f5, f2
    stfs f8, 0x38(r1)
    divw r0, r4, r3
    fsubs f1, f4, f1
    stfs f7, 0x3c(r1)
    fsubs f0, f3, f0
    stfs f6, 0x40(r1)
    stfs f5, 0x38(r1)
    mullw r0, r0, r3
    stfs f4, 0x3c(r1)
    stfs f3, 0x40(r1)
    stfs f2, 0x14(r1)
    subf r31, r0, r4
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bne lbl_8014B3D0
    addi r3, r1, 0x14
    bl PSVECMag
    fdivs f0, f1, f24
    lfs f1, lbl_8027B14C(r2)
    lfs f26, lbl_8027B144(r2)
    fmuls f0, f1, f0
    fmuls f25, f1, f0
    fcmpo cr0, f25, f26
    bge lbl_8014B3BC
    fmr f1, f26
    b lbl_8014B3CC
lbl_8014B3BC:
    fcmpo cr0, f25, f1
    ble lbl_8014B3C8
    b lbl_8014B3CC
lbl_8014B3C8:
    fmr f1, f25
lbl_8014B3CC:
    fadds f25, f26, f1
lbl_8014B3D0:
    addi r3, r1, 0x14
    bl PSVECMag
    fcmpu cr0, f30, f1
    beq lbl_8014B40C
    lfs f0, lbl_8027B13C(r2)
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
lbl_8014B40C:
    lfs f6, 0x10(r1)
    addi r3, r1, 0x14
    lfs f5, 0x4(r28)
    lfs f3, 0x0(r28)
    lfs f7, 0xc(r1)
    fmuls f0, f6, f5
    lfs f2, 0x8(r28)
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
    fcmpu cr0, f30, f1
    beq lbl_8014B484
    lfs f0, lbl_8027B13C(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
lbl_8014B484:
    xoris r0, r29, 0x8000
    lfs f3, 0x70(r26)
    stw r0, 0x9c(r1)
    lfs f2, 0x50(r1)
    fneg f6, f3
    stw r24, 0x98(r1)
    lfs f1, 0x54(r1)
    fmuls f5, f2, f3
    lfd f0, 0x98(r1)
    fmuls f8, f2, f6
    lfs f4, 0x58(r1)
    fmuls f9, f1, f3
    fsubs f0, f0, f31
    lfs f2, 0x44(r1)
    fmuls f3, f4, f3
    fmuls f7, f1, f6
    lfs f1, 0x48(r1)
    fdivs f10, f0, f27
    lfs f0, 0x4c(r1)
    stfs f5, 0x14(r1)
    stfs f9, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f8, 0x8(r1)
    fmuls f6, f4, f6
    stfs f7, 0xc(r1)
    fadds f5, f5, f2
    fadds f4, f9, f1
    fadds f3, f3, f0
    stfs f6, 0x10(r1)
    fadds f2, f8, f2
    fadds f1, f7, f1
    stfs f5, 0x14(r1)
    fadds f0, f6, f0
    fcmpo cr0, f10, f30
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bge lbl_8014B52C
    fmr f1, f30
    b lbl_8014B540
lbl_8014B52C:
    lfs f1, lbl_8027B13C(r2)
    fcmpo cr0, f10, f1
    ble lbl_8014B53C
    b lbl_8014B540
lbl_8014B53C:
    fmr f1, f10
lbl_8014B540:
    lfs f0, 0x14(r1)
    fmuls f1, f28, f1
    li r0, 0xff
    addi r29, r29, 0x1
    stfs f0, -0x8000(r25)
    fctiwz f1, f1
    lfs f0, 0x18(r1)
    stfs f0, -0x8000(r25)
    lfs f0, 0x1c(r1)
    stfd f1, 0xa0(r1)
    stfs f0, -0x8000(r25)
    lwz r3, 0xa4(r1)
    stb r0, -0x8000(r25)
    stb r0, -0x8000(r25)
    stb r0, -0x8000(r25)
    stb r3, -0x8000(r25)
    stfs f26, -0x8000(r25)
    lfs f0, lbl_8027B144(r2)
    stfs f0, -0x8000(r25)
    lfs f0, 0x8(r1)
    stfs f0, -0x8000(r25)
    lfs f0, 0xc(r1)
    stfs f0, -0x8000(r25)
    lfs f0, 0x10(r1)
    stfs f0, -0x8000(r25)
    stb r0, -0x8000(r25)
    stb r0, -0x8000(r25)
    stb r0, -0x8000(r25)
    stb r3, -0x8000(r25)
    stfs f26, -0x8000(r25)
    fsubs f26, f25, f26
    lfs f0, lbl_8027B13C(r2)
    fsubs f25, f25, f26
    stfs f0, -0x8000(r25)
    fadds f26, f26, f25
lbl_8014B5CC:
    lha r3, 0x3e(r27)
    subi r0, r3, 0x1
    cmpw r29, r0
    blt lbl_8014B088
    lwz r0, 0x10(r26)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_8014B6F0
    lwz r3, 0x58(r26)
    addi r4, r26, 0x4c
    addi r5, r1, 0x2c
    lwz r3, 0x4(r3)
    bl PSMTXMultVec
    lfs f3, 0x70(r26)
    lis r4, 0xcc01
    lfs f1, 0x50(r1)
    li r3, 0xff
    fneg f6, f3
    lfs f0, 0x54(r1)
    lfs f4, 0x58(r1)
    fmuls f5, f1, f3
    fmuls f9, f0, f3
    lfs f2, 0x20(r1)
    fmuls f8, f1, f6
    lfs f1, 0x24(r1)
    fmuls f7, f0, f6
    lfs f0, 0x28(r1)
    fmuls f3, f4, f3
    stfs f5, 0x14(r1)
    fmuls f6, f4, f6
    stfs f9, 0x18(r1)
    fadds f5, f5, f2
    li r0, 0x0
    fadds f4, f9, f1
    stfs f3, 0x1c(r1)
    fadds f3, f3, f0
    stfs f8, 0x8(r1)
    fadds f2, f8, f2
    fadds f1, f7, f1
    stfs f7, 0xc(r1)
    fadds f0, f6, f0
    stfs f6, 0x10(r1)
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f5, -0x8000(r4)
    lfs f0, 0x18(r1)
    stfs f0, -0x8000(r4)
    lfs f0, 0x1c(r1)
    stfs f0, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r0, -0x8000(r4)
    stfs f26, -0x8000(r4)
    lfs f0, lbl_8027B144(r2)
    stfs f0, -0x8000(r4)
    lfs f0, 0x8(r1)
    stfs f0, -0x8000(r4)
    lfs f0, 0xc(r1)
    stfs f0, -0x8000(r4)
    lfs f0, 0x10(r1)
    stfs f0, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r0, -0x8000(r4)
    stfs f26, -0x8000(r4)
    lfs f0, lbl_8027B13C(r2)
    stfs f0, -0x8000(r4)
    b lbl_8014B7E0
lbl_8014B6F0:
    lfs f3, 0x70(r26)
    lis r4, 0xcc01
    lfs f1, 0x50(r1)
    li r3, 0xff
    fneg f6, f3
    lfs f0, 0x54(r1)
    lfs f4, 0x58(r1)
    fmuls f5, f1, f3
    fmuls f9, f0, f3
    lfs f2, 0x38(r1)
    fmuls f8, f1, f6
    lfs f1, 0x3c(r1)
    fmuls f7, f0, f6
    lfs f0, 0x40(r1)
    fmuls f3, f4, f3
    stfs f5, 0x14(r1)
    fmuls f6, f4, f6
    stfs f9, 0x18(r1)
    fadds f5, f5, f2
    li r0, 0x0
    fadds f4, f9, f1
    stfs f3, 0x1c(r1)
    fadds f3, f3, f0
    stfs f8, 0x8(r1)
    fadds f2, f8, f2
    fadds f1, f7, f1
    stfs f7, 0xc(r1)
    fadds f0, f6, f0
    stfs f6, 0x10(r1)
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f5, -0x8000(r4)
    lfs f0, 0x18(r1)
    stfs f0, -0x8000(r4)
    lfs f0, 0x1c(r1)
    stfs f0, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r0, -0x8000(r4)
    stfs f26, -0x8000(r4)
    lfs f0, lbl_8027B144(r2)
    stfs f0, -0x8000(r4)
    lfs f0, 0x8(r1)
    stfs f0, -0x8000(r4)
    lfs f0, 0xc(r1)
    stfs f0, -0x8000(r4)
    lfs f0, 0x10(r1)
    stfs f0, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r3, -0x8000(r4)
    stb r0, -0x8000(r4)
    stfs f26, -0x8000(r4)
    lfs f0, lbl_8027B13C(r2)
    stfs f0, -0x8000(r4)
lbl_8014B7E0:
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
    psq_l f25, 0xe8(r1), 0, 0
    lfd f25, 0xe0(r1)
    psq_l f24, 0xd8(r1), 0, 0
    lfd f24, 0xd0(r1)
    lmw r23, 0xac(r1)
    lwz r0, 0x154(r1)
    mtlr r0
    addi r1, r1, 0x150
    blr
}

asm void fn_8014B834() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    lwz r31, 0x2c(r3)
    bl HSD_CObjGetCurrent
    lwz r5, 0x1c(r31)
    mr r30, r3
    cmplwi r5, 0x0
    beq lbl_8014B898
    lis r3, 0x8
    lwz r4, 0x130(r5)
    addi r0, r3, 0x2
    and. r0, r4, r0
    bne lbl_8014B9F4
    lwz r0, 0x148(r5)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_8014B9F4
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_8014B9F4
    lwz r0, 0x868(r5)
    cmpwi r0, 0x0
    bgt lbl_8014B9F4
lbl_8014B898:
    lwz r3, 0x10(r31)
    li r4, 0x3
    bl fn_80147F94
    lwz r0, 0x2c(r31)
    li r6, 0x0
    lwz r3, 0x28(r31)
    li r7, 0x1
    slwi r0, r0, 2
    lwz r4, 0x30(r31)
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
    lfs f0, lbl_8027B144(r2)
    fcmpu cr0, f0, f1
    beq lbl_8014B9B4
    lfs f0, lbl_8027B13C(r2)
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
lbl_8014B9B4:
    lwz r30, 0xc(r31)
    b lbl_8014B9D8
lbl_8014B9BC:
    lhz r0, 0x0(r4)
    clrlwi. r0, r0, 31
    bne lbl_8014B9D4
    mr r3, r31
    addi r5, r1, 0x8
    bl fn_8014AC2C
lbl_8014B9D4:
    lwz r30, 0x8(r30)
lbl_8014B9D8:
    lwz r4, 0x0(r30)
    cmplwi r4, 0x1
    bne lbl_8014B9BC
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8014B9F4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8014BA0C() {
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
    stfd f26, 0x50(r1)
    psq_st f26, 0x58(r1), 0, 0
    stmw r26, 0x38(r1)
    mr r28, r4
    mr r27, r3
    lhz r0, 0x2(r4)
    cmpwi r0, 0xef
    beq lbl_8014BF90
    bge lbl_8014BA7C
    cmpwi r0, 0x1
    beq lbl_8014BA94
    bge lbl_8014C000
    cmpwi r0, 0x0
    bge lbl_8014BA8C
    b lbl_8014C000
lbl_8014BA7C:
    cmpwi r0, 0xf1
    beq lbl_8014BFF8
    bge lbl_8014C000
    b lbl_8014BFC4
lbl_8014BA8C:
    li r0, 0x1
    sth r0, 0x2(r28)
lbl_8014BA94:
    lwz r0, 0x10(r27)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_8014BB38
    lwz r3, 0x58(r27)
    addi r4, r27, 0x40
    addi r5, r1, 0x14
    lwz r3, 0x0(r3)
    bl PSMTXMultVec
    lwz r3, 0x58(r27)
    addi r4, r27, 0x4c
    addi r5, r1, 0x8
    lwz r3, 0x4(r3)
    bl PSMTXMultVec
    lfs f1, 0x8(r1)
    addi r3, r1, 0x14
    lfs f0, 0x14(r1)
    lfs f3, 0xc(r1)
    lfs f2, 0x18(r1)
    fsubs f4, f1, f0
    lfs f1, 0x10(r1)
    lfs f0, 0x1c(r1)
    fsubs f2, f3, f2
    stfs f4, 0x14(r1)
    fsubs f0, f1, f0
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    stfs f1, 0x18(r28)
    fmr f29, f1
    li r4, 0x0
    lha r0, 0x68(r27)
    lwz r3, 0x20(r28)
    slwi r5, r0, 2
    bl memset
    li r0, 0x0
    sth r0, 0x40(r28)
    sth r0, 0x3e(r28)
    lhz r0, 0x0(r28)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x0(r28)
    b lbl_8014BC30
lbl_8014BB38:
    lwz r4, 0x1c(r28)
    mr r3, r27
    bl fn_8014C044
    lfs f0, 0x18(r28)
    fcmpo cr0, f1, f0
    ble lbl_8014BB58
    fsubs f26, f1, f0
    b lbl_8014BB5C
lbl_8014BB58:
    lfs f26, lbl_8027B144(r2)
lbl_8014BB5C:
    lwz r0, 0x10(r27)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8014BB70
    lfs f0, 0x14(r28)
    b lbl_8014BBB0
lbl_8014BB70:
    lfs f28, 0x14(r28)
    lfs f0, lbl_8027B138(r2)
    fmuls f29, f0, f28
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    fsubs f1, f28, f29
    lfd f3, lbl_8027B150(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_8027B158(r2)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f29, f0
lbl_8014BBB0:
    fmr f27, f0
    lfs f28, lbl_8027B144(r2)
    fmr f29, f0
    b lbl_8014BC10
lbl_8014BBC0:
    lha r3, 0x64(r27)
    lwz r4, 0x1c(r28)
    subi r0, r3, 0x2
    cmplw r4, r0
    bne lbl_8014BBEC
    mr r3, r27
    bl fn_8014C044
    stfs f1, 0x18(r28)
    li r0, 0xef
    sth r0, 0x2(r28)
    b lbl_8014BC18
lbl_8014BBEC:
    stfs f28, 0x18(r28)
    fsubs f27, f27, f26
    mr r3, r27
    lwz r4, 0x1c(r28)
    addi r0, r4, 0x1
    stw r0, 0x1c(r28)
    lwz r4, 0x1c(r28)
    bl fn_8014C044
    fmr f26, f1
lbl_8014BC10:
    fcmpo cr0, f27, f26
    bgt lbl_8014BBC0
lbl_8014BC18:
    lhz r0, 0x2(r28)
    cmplwi r0, 0x1
    bne lbl_8014BC30
    lfs f0, 0x18(r28)
    fadds f0, f0, f27
    stfs f0, 0x18(r28)
lbl_8014BC30:
    lwz r0, 0x10(r27)
    lfs f0, 0x2c(r28)
    rlwinm. r0, r0, 0, 12, 12
    lha r30, 0x40(r28)
    fadds f28, f29, f0
    beq lbl_8014BC50
    lfs f29, 0x74(r27)
    b lbl_8014BC90
lbl_8014BC50:
    lfs f29, 0x74(r27)
    lfs f0, lbl_8027B138(r2)
    fmuls f30, f29, f0
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    fsubs f1, f29, f30
    lfd f3, lbl_8027B150(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_8027B158(r2)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f29, f30, f0
lbl_8014BC90:
    fmr f30, f29
    lfs f31, lbl_8027B15C(r2)
    b lbl_8014BF7C
lbl_8014BC9C:
    lwz r3, 0x38(r28)
    slwi r0, r30, 1
    lwz r5, 0x20(r28)
    slwi r4, r30, 2
    lhax r29, r3, r0
    mr r3, r27
    lfsx f26, r5, r4
    mr r4, r29
    bl fn_8014C044
    fadds f27, f26, f29
    fmr f26, f1
    fcmpo cr0, f27, f26
    ble lbl_8014BD1C
    b lbl_8014BD0C
lbl_8014BCD4:
    lha r3, 0x64(r27)
    addi r29, r29, 0x1
    fmr f30, f26
    subi r0, r3, 0x2
    cmpw r29, r0
    ble lbl_8014BCFC
    fmr f29, f28
    mr r29, r0
    fsubs f30, f27, f26
    b lbl_8014BD14
lbl_8014BCFC:
    mr r3, r27
    mr r4, r29
    bl fn_8014C044
    fadds f26, f26, f1
lbl_8014BD0C:
    fcmpo cr0, f27, f26
    bgt lbl_8014BCD4
lbl_8014BD14:
    fsubs f30, f27, f30
    b lbl_8014BD20
lbl_8014BD1C:
    fmr f30, f27
lbl_8014BD20:
    lha r3, 0x3e(r28)
    mr r31, r30
    lha r0, 0x3c(r28)
    cmpw r3, r0
    bge lbl_8014BD3C
    addi r0, r3, 0x1
    sth r0, 0x3e(r28)
lbl_8014BD3C:
    lha r6, 0x40(r28)
    mr r3, r27
    lha r5, 0x3c(r28)
    mr r4, r29
    addi r6, r6, 0x1
    divw r0, r6, r5
    mullw r0, r0, r5
    subf r0, r0, r6
    sth r0, 0x40(r28)
    lha r30, 0x40(r28)
    lwz r5, 0x38(r28)
    slwi r0, r30, 1
    sthx r29, r5, r0
    bl fn_8014C044
    fcmpo cr0, f1, f31
    bge lbl_8014BDA0
    lwz r3, 0x20(r28)
    slwi r5, r30, 2
    slwi r0, r29, 2
    stfsx f31, r3, r5
    lwz r4, 0x5c(r27)
    lwz r3, 0x28(r28)
    lfsx f0, r4, r0
    stfsx f0, r3, r5
    b lbl_8014BDDC
lbl_8014BDA0:
    lwz r3, 0x20(r28)
    slwi r5, r30, 2
    slwi r0, r29, 2
    stfsx f30, r3, r5
    lwz r3, 0x20(r28)
    lwz r4, 0x5c(r27)
    lfsx f0, r3, r5
    add r4, r4, r0
    lwz r3, 0x28(r28)
    fdivs f1, f0, f1
    lfs f2, 0x0(r4)
    lfs f0, 0x4(r4)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfsx f0, r3, r5
lbl_8014BDDC:
    lwz r0, 0x10(r27)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8014BE8C
    lfs f27, 0x78(r27)
    lfs f0, lbl_8027B138(r2)
    fmuls f26, f0, f27
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    fadds f6, f27, f26
    lfd f1, lbl_8027B168(r2)
    fneg f4, f26
    stw r0, 0x20(r1)
    slwi r4, r30, 2
    lfd f3, lbl_8027B150(r2)
    lfd f2, 0x20(r1)
    fadd f0, f1, f29
    lwz r3, 0x28(r28)
    slwi r0, r31, 2
    fsubs f7, f2, f3
    lfs f5, lbl_8027B158(r2)
    lfsx f2, r3, r4
    lfd f3, lbl_8027B160(r2)
    fdiv f1, f0, f1
    fmuls f0, f6, f7
    fdivs f0, f0, f5
    fadds f0, f4, f0
    fadds f0, f2, f0
    stfsx f0, r3, r4
    lwz r3, 0x28(r28)
    lwz r5, 0x24(r28)
    lfsx f0, r3, r4
    lfs f4, 0x88(r27)
    fdiv f2, f3, f0
    lfsx f0, r5, r0
    fadd f2, f3, f2
    fmul f4, f4, f2
    frsp f4, f4
    fmul f4, f4, f1
    frsp f4, f4
    fadds f0, f4, f0
    stfsx f0, r5, r4
    b lbl_8014BF4C
lbl_8014BE8C:
    lfs f26, 0x78(r27)
    lfs f0, lbl_8027B138(r2)
    fmuls f27, f0, f26
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    fadds f5, f26, f27
    lfd f1, lbl_8027B150(r2)
    fneg f3, f27
    stw r0, 0x20(r1)
    slwi r29, r30, 2
    lwz r3, 0x28(r28)
    lfd f0, 0x20(r1)
    lfs f4, lbl_8027B158(r2)
    fsubs f6, f0, f1
    lfsx f0, r3, r29
    lfd f1, lbl_8027B170(r2)
    lfd f2, lbl_8027B160(r2)
    fmuls f5, f5, f6
    fdivs f4, f5, f4
    fadds f3, f3, f4
    fadds f0, f0, f3
    stfsx f0, r3, r29
    lwz r3, 0x28(r28)
    lwz r26, 0x24(r28)
    lfsx f0, r3, r29
    fdiv f0, f1, f0
    fadd f26, f2, f0
    frsp f26, f26
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r3, 0x4330
    stw r0, 0x2c(r1)
    slwi r0, r31, 2
    lfd f5, lbl_8027B150(r2)
    fadds f3, f26, f26
    stw r3, 0x28(r1)
    fneg f1, f26
    lfs f2, lbl_8027B158(r2)
    lfd f4, 0x28(r1)
    lfsx f0, r26, r0
    fsubs f4, f4, f5
    fmuls f3, f3, f4
    fdivs f2, f3, f2
    fadds f1, f1, f2
    fadds f0, f0, f1
    stfsx f0, r26, r29
lbl_8014BF4C:
    lwz r0, 0x10(r27)
    fsubs f28, f28, f29
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_8014BF7C
    lhz r3, 0x0(r28)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_8014BF88
    fcmpo cr0, f28, f29
    bge lbl_8014BF7C
    ori r0, r3, 0x2
    fmr f29, f28
    sth r0, 0x0(r28)
lbl_8014BF7C:
    fcmpo cr0, f28, f29
    cror eq, gt, eq
    beq lbl_8014BC9C
lbl_8014BF88:
    stfs f28, 0x2c(r28)
    b lbl_8014C000
lbl_8014BF90:
    li r3, 0xf0
    lis r0, 0x4330
    sth r3, 0x2(r28)
    lfd f1, lbl_8027B150(r2)
    lha r3, 0x6a(r27)
    stw r0, 0x28(r1)
    xoris r0, r3, 0x8000
    lfs f2, 0x30(r28)
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x34(r28)
lbl_8014BFC4:
    lfs f2, 0x30(r28)
    lfs f1, 0x34(r28)
    lfs f0, lbl_8027B144(r2)
    fsubs f1, f2, f1
    stfs f1, 0x30(r28)
    lfs f1, 0x30(r28)
    fcmpo cr0, f1, f0
    bge lbl_8014C000
    li r3, 0xf1
    li r0, 0x1
    sth r3, 0x2(r28)
    sth r0, 0x0(r28)
    b lbl_8014C000
lbl_8014BFF8:
    li r0, 0x1
    sth r0, 0x0(r28)
lbl_8014C000:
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
    psq_l f26, 0x58(r1), 0, 0
    lfd f26, 0x50(r1)
    lmw r26, 0x38(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8014C044() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lfs f0, lbl_8027B144(r2)
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    slwi r31, r4, 2
    stw r30, 0x28(r1)
    mr r30, r3
    lwz r3, 0x60(r3)
    lfsx f1, r3, r31
    fcmpu cr0, f0, f1
    beq lbl_8014C078
    b lbl_8014C0E0
lbl_8014C078:
    lwz r4, 0x58(r30)
    addi r3, r1, 0x14
    lwzx r5, r4, r31
    add r4, r4, r31
    lfs f2, 0xc(r5)
    stfs f2, 0x14(r1)
    lfs f1, 0x1c(r5)
    stfs f1, 0x18(r1)
    lfs f5, 0x2c(r5)
    stfs f5, 0x1c(r1)
    lwz r4, 0x4(r4)
    lfs f0, 0xc(r4)
    lfs f4, 0x1c(r4)
    lfs f3, 0x2c(r4)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x8(r1)
    fsubs f0, f3, f5
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lwz r3, 0x60(r30)
    stfsx f1, r3, r31
lbl_8014C0E0:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8014C0F8() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r27, 0x1c(r1)
    mr r28, r3
    lis r3, lbl_80222BA8@ha
    lha r0, 0x66(r28)
    addi r3, r3, lbl_80222BA8@l
    lha r5, 0x68(r28)
    slwi r4, r0, 2
    lha r0, 0x64(r28)
    mullw r5, r5, r4
    lwz r31, 0x38(r28)
    slwi r4, r0, 2
    lwz r30, 0x3c(r28)
    add r0, r4, r4
    add r0, r0, r5
    add r0, r0, r5
    add r0, r0, r5
    add r29, r0, r5
    add r29, r4, r29
    mr r4, r29
    bl F_LoadMalloc
    mr r27, r3
    mr r5, r29
    li r4, 0x0
    bl memset
    stw r27, 0x34(r28)
    lis r0, 0x4330
    lfd f1, lbl_8027B150(r2)
    lha r3, 0x64(r28)
    stw r0, 0x8(r1)
    slwi r0, r3, 2
    lfs f2, lbl_8027B178(r2)
    stw r27, 0x58(r28)
    add r3, r27, r0
    lha r0, 0x64(r28)
    stw r3, 0x5c(r28)
    slwi r0, r0, 2
    add r3, r3, r0
    lha r0, 0x64(r28)
    stw r3, 0x60(r28)
    slwi r0, r0, 2
    add r27, r3, r0
    lha r0, 0x66(r28)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fdivs f31, f2, f0
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f2, lbl_8027B150(r2)
    stw r0, 0x10(r1)
    lfs f1, lbl_8027B158(r2)
    lfd f0, 0x10(r1)
    lwz r6, 0xc(r28)
    fsubs f2, f0, f2
    lfs f0, lbl_8027B13C(r2)
    fmuls f2, f31, f2
    fdivs f1, f2, f1
    b lbl_8014C274
lbl_8014C200:
    li r3, 0x0
    li r0, 0x1
    sth r3, 0x0(r4)
    sth r3, 0x2(r4)
    stw r28, 0x10(r4)
    lha r3, 0x68(r28)
    stw r27, 0x20(r4)
    slwi r3, r3, 2
    add r5, r27, r3
    lha r3, 0x68(r28)
    stw r5, 0x24(r4)
    slwi r3, r3, 2
    add r5, r5, r3
    lha r3, 0x68(r28)
    stw r5, 0x28(r4)
    slwi r3, r3, 2
    add r5, r5, r3
    lha r3, 0x68(r28)
    stw r5, 0x38(r4)
    slwi r3, r3, 2
    add r27, r5, r3
    stfs f0, 0x30(r4)
    lha r3, 0x68(r28)
    sth r3, 0x3c(r4)
    sth r0, 0x3e(r4)
    lwz r3, 0x24(r4)
    stfs f1, 0x0(r3)
    fadds f1, f1, f31
    lwz r6, 0x8(r6)
lbl_8014C274:
    lwz r4, 0x0(r6)
    cmplwi r4, 0x1
    bne lbl_8014C200
    lwz r0, 0x24(r28)
    cmplwi r0, 0x0
    bne lbl_8014C298
    lwz r3, 0x1c(r28)
    lwz r0, 0x110(r3)
    stw r0, 0x24(r28)
lbl_8014C298:
    lwz r0, 0x10(r28)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_8014C2AC
    lfs f31, lbl_8027B13C(r2)
    b lbl_8014C2C4
lbl_8014C2AC:
    lwz r4, 0x1c(r28)
    lis r3, lbl_8021254C@ha
    addi r3, r3, lbl_8021254C@l
    lwz r0, 0x1c(r4)
    slwi r0, r0, 2
    lfsx f31, r3, r0
lbl_8014C2C4:
    li r29, 0x0
    li r27, 0x0
    addi r31, r31, 0x4
    b lbl_8014C3C0
lbl_8014C2D4:
    lwz r3, 0x1c(r28)
    li r6, -0x1
    lwz r4, 0x24(r28)
    lwz r3, 0x114(r3)
    bl fn_80114B0C
    cmplwi r3, 0x0
    beq lbl_8014C354
    lwz r0, 0x10(r28)
    rlwinm. r0, r0, 0, 8, 8
    bne lbl_8014C354
    lwz r4, 0x58(r28)
    stwx r3, r4, r27
    lwz r0, 0x10(r28)
    rlwinm. r0, r0, 0, 9, 9
    bne lbl_8014C32C
    lwz r0, 0x0(r31)
    lwz r3, 0x5c(r28)
    slwi r0, r0, 2
    lfsx f0, r30, r0
    fmuls f0, f31, f0
    stfsx f0, r3, r27
    b lbl_8014C348
lbl_8014C32C:
    lfd f1, lbl_8027B180(r2)
    lfsx f0, r30, r27
    lwz r3, 0x5c(r28)
    fmul f0, f1, f0
    fmul f0, f31, f0
    frsp f0, f0
    stfsx f0, r3, r27
lbl_8014C348:
    addi r29, r29, 0x1
    addi r27, r27, 0x4
    b lbl_8014C3BC
lbl_8014C354:
    lwz r3, 0x24(r28)
    lwz r4, 0x0(r31)
    bl fn_80114AE4
    cmplwi r3, 0x0
    beq lbl_8014C3BC
    lwz r4, 0x58(r28)
    stwx r3, r4, r27
    lwz r0, 0x10(r28)
    rlwinm. r0, r0, 0, 9, 9
    bne lbl_8014C398
    lwz r0, 0x0(r31)
    lwz r3, 0x5c(r28)
    slwi r0, r0, 2
    lfsx f0, r30, r0
    fmuls f0, f31, f0
    stfsx f0, r3, r27
    b lbl_8014C3B4
lbl_8014C398:
    lfd f1, lbl_8027B180(r2)
    lfsx f0, r30, r27
    lwz r3, 0x5c(r28)
    fmul f0, f1, f0
    fmul f0, f31, f0
    frsp f0, f0
    stfsx f0, r3, r27
lbl_8014C3B4:
    addi r29, r29, 0x1
    addi r27, r27, 0x4
lbl_8014C3BC:
    addi r31, r31, 0x4
lbl_8014C3C0:
    lwz r5, 0x0(r31)
    cmpwi r5, 0x0
    bge lbl_8014C2D4
    sth r29, 0x64(r28)
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r27, 0x1c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8014C3EC() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stfd f31, 0x70(r1)
    psq_st f31, 0x78(r1), 0, 0
    stfd f30, 0x60(r1)
    psq_st f30, 0x68(r1), 0, 0
    stfd f29, 0x50(r1)
    psq_st f29, 0x58(r1), 0, 0
    stfd f28, 0x40(r1)
    psq_st f28, 0x48(r1), 0, 0
    stfd f27, 0x30(r1)
    psq_st f27, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    cmplwi r4, 0x0
    mr r31, r3
    beq lbl_8014C524
    clrlwi. r0, r4, 31
    beq lbl_8014C454
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x14(r31)
    b lbl_8014C8DC
lbl_8014C454:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8014C51C
    lwz r5, 0x10(r31)
    rlwinm. r0, r5, 0, 22, 22
    bne lbl_8014C490
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_8014C490
    li r0, 0xf1
    stw r0, 0x14(r31)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_8014C8DC
lbl_8014C490:
    lwz r0, 0x14(r31)
    cmpwi r0, 0xf1
    beq lbl_8014C51C
    lis r3, lbl_8022342C@ha
    lwz r0, 0x20(r31)
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x54(r4)
    cmpw r3, r0
    bne lbl_8014C51C
    lwz r3, 0x58(r4)
    lwz r0, 0x94(r31)
    cmplw r3, r0
    bne lbl_8014C51C
    rlwinm. r0, r5, 0, 15, 15
    beq lbl_8014C4D8
    li r0, 0x2
    stw r0, 0x14(r31)
    b lbl_8014C510
lbl_8014C4D8:
    lwz r5, 0xc(r31)
    li r0, 0xef
    b lbl_8014C504
lbl_8014C4E4:
    lhz r3, 0x0(r4)
    clrlwi. r3, r3, 31
    bne lbl_8014C500
    lhz r3, 0x2(r4)
    cmplwi r3, 0xef
    bge lbl_8014C500
    sth r0, 0x2(r4)
lbl_8014C500:
    lwz r5, 0x8(r5)
lbl_8014C504:
    lwz r4, 0x0(r5)
    cmplwi r4, 0x1
    bne lbl_8014C4E4
lbl_8014C510:
    bl TskReciveMsg
    li r3, 0x1
    b lbl_8014C8DC
lbl_8014C51C:
    li r3, 0x0
    b lbl_8014C8DC
lbl_8014C524:
    lwz r0, 0x14(r31)
    cmpwi r0, 0xf1
    beq lbl_8014C55C
    lwz r3, 0x1c(r31)
    addi r4, r31, 0x10
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_8014C54C
    li r0, 0x2
    stw r0, 0x14(r31)
lbl_8014C54C:
    cmpwi r3, 0x2
    bne lbl_8014C55C
    li r0, 0xf1
    stw r0, 0x14(r31)
lbl_8014C55C:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x3
    bge lbl_8014C59C
    cmpwi r0, 0x1
    bge lbl_8014C574
    b lbl_8014C59C
lbl_8014C574:
    lwz r0, 0x10(r31)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8014C59C
    lwz r3, 0x1c(r31)
    lwz r4, 0x24(r31)
    lwz r0, 0x110(r3)
    cmplw r4, r0
    beq lbl_8014C59C
    li r0, 0xf0
    stw r0, 0x14(r31)
lbl_8014C59C:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x2
    beq lbl_8014C83C
    bge lbl_8014C5BC
    cmpwi r0, 0x0
    beq lbl_8014C5D4
    bge lbl_8014C654
    b lbl_8014C8D8
lbl_8014C5BC:
    cmpwi r0, 0xf1
    beq lbl_8014C8D0
    bge lbl_8014C8D8
    cmpwi r0, 0xf0
    bge lbl_8014C8C8
    b lbl_8014C8D8
lbl_8014C5D4:
    lwz r28, 0xc(r31)
    lis r30, 0x4330
    lfs f29, lbl_8027B138(r2)
    lfd f30, lbl_8027B150(r2)
    lfs f31, lbl_8027B158(r2)
    b lbl_8014C63C
lbl_8014C5EC:
    lwz r0, 0x10(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_8014C604
    lhz r0, 0x0(r29)
    ori r0, r0, 0x1
    sth r0, 0x0(r29)
lbl_8014C604:
    lfs f28, 0x6c(r31)
    fmuls f27, f28, f29
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0x8(r1)
    fsubs f0, f28, f27
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f30
    fmuls f0, f0, f1
    fdivs f0, f0, f31
    fadds f0, f27, f0
    stfs f0, 0x14(r29)
    lwz r28, 0x8(r28)
lbl_8014C63C:
    lwz r29, 0x0(r28)
    cmplwi r29, 0x1
    bne lbl_8014C5EC
    li r0, 0x1
    stw r0, 0x14(r31)
    b lbl_8014C8D8
lbl_8014C654:
    addi r3, r31, 0x10
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_8014C66C
    li r3, 0x0
    b lbl_8014C8DC
lbl_8014C66C:
    lha r0, 0x64(r31)
    li r4, 0x0
    lwz r3, 0x60(r31)
    slwi r5, r0, 2
    bl memset
    lwz r0, 0x10(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_8014C7A4
    lha r3, 0x8e(r31)
    addi r0, r3, 0x1
    sth r0, 0x8e(r31)
    extsh r3, r0
    lha r0, 0x8c(r31)
    cmpw r3, r0
    ble lbl_8014C7A4
    lwz r3, 0xc(r31)
    b lbl_8014C798
lbl_8014C6B0:
    lhz r0, 0x0(r29)
    clrlwi. r0, r0, 31
    beq lbl_8014C794
    li r0, 0x0
    lfs f0, lbl_8027B138(r2)
    sth r0, 0x8e(r31)
    sth r0, 0x0(r29)
    sth r0, 0x2(r29)
    lfs f27, 0x6c(r31)
    fmuls f28, f27, f0
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    fsubs f3, f27, f28
    lfd f4, lbl_8027B150(r2)
    li r4, 0x0
    stw r0, 0x8(r1)
    li r0, 0x1
    lfs f2, lbl_8027B158(r2)
    lfd f0, 0x8(r1)
    lfs f1, lbl_8027B144(r2)
    fsubs f4, f0, f4
    lfs f0, lbl_8027B13C(r2)
    fmuls f3, f3, f4
    fdivs f2, f3, f2
    fadds f2, f28, f2
    stfs f2, 0x14(r29)
    stfs f1, 0x18(r29)
    stw r4, 0x1c(r29)
    stfs f1, 0x2c(r29)
    stfs f0, 0x30(r29)
    sth r0, 0x3e(r29)
    sth r4, 0x40(r29)
    lwz r3, 0x38(r29)
    sth r4, 0x0(r3)
    lwz r3, 0x20(r29)
    stfs f1, 0x0(r3)
    lwz r3, 0x28(r29)
    stfs f1, 0x0(r3)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_8027B150(r2)
    stw r0, 0x10(r1)
    lfs f2, lbl_8027B178(r2)
    lfd f0, 0x10(r1)
    lfs f1, lbl_8027B158(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027B188(r2)
    lwz r3, 0x24(r29)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    stfs f0, 0x0(r3)
    b lbl_8014C7A4
lbl_8014C794:
    lwz r3, 0x8(r3)
lbl_8014C798:
    lwz r29, 0x0(r3)
    cmplwi r29, 0x1
    bne lbl_8014C6B0
lbl_8014C7A4:
    lfs f1, 0x80(r31)
    li r28, 0x0
    lfs f0, 0x84(r31)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lwz r29, 0xc(r31)
    b lbl_8014C7DC
lbl_8014C7C0:
    lhz r0, 0x0(r4)
    clrlwi. r0, r0, 31
    bne lbl_8014C7D8
    mr r3, r31
    bl fn_8014BA0C
    addi r28, r28, 0x1
lbl_8014C7D8:
    lwz r29, 0x8(r29)
lbl_8014C7DC:
    lwz r4, 0x0(r29)
    cmplwi r4, 0x1
    bne lbl_8014C7C0
    lwz r0, 0x10(r31)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_8014C808
    cmpwi r28, 0x0
    bne lbl_8014C830
    li r0, 0xf0
    stw r0, 0x14(r31)
    b lbl_8014C830
lbl_8014C808:
    lwz r3, 0x90(r31)
    cmplwi r3, 0x0
    beq lbl_8014C830
    subi r0, r3, 0x1
    stw r0, 0x90(r31)
    lwz r0, 0x90(r31)
    cmplwi r0, 0x0
    bne lbl_8014C830
    li r0, 0x2
    stw r0, 0x14(r31)
lbl_8014C830:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x1
    beq lbl_8014C8D8
lbl_8014C83C:
    addi r3, r31, 0x10
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_8014C854
    li r3, 0x0
    b lbl_8014C8DC
lbl_8014C854:
    lha r0, 0x64(r31)
    li r4, 0x0
    lwz r3, 0x60(r31)
    slwi r5, r0, 2
    bl memset
    lfs f1, 0x80(r31)
    li r28, 0x0
    lfs f0, 0x84(r31)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lwz r29, 0xc(r31)
    b lbl_8014C8A0
lbl_8014C884:
    lhz r0, 0x0(r4)
    clrlwi. r0, r0, 31
    bne lbl_8014C89C
    mr r3, r31
    bl fn_8014BA0C
    addi r28, r28, 0x1
lbl_8014C89C:
    lwz r29, 0x8(r29)
lbl_8014C8A0:
    lwz r4, 0x0(r29)
    cmplwi r4, 0x1
    bne lbl_8014C884
    cmpwi r28, 0x0
    bne lbl_8014C8BC
    li r0, 0xf0
    stw r0, 0x14(r31)
lbl_8014C8BC:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x2
    beq lbl_8014C8D8
lbl_8014C8C8:
    li r0, 0xf1
    stw r0, 0x14(r31)
lbl_8014C8D0:
    lwz r3, 0x18(r31)
    bl fn_801D7E68
lbl_8014C8D8:
    li r3, 0x0
lbl_8014C8DC:
    psq_l f31, 0x78(r1), 0, 0
    lfd f31, 0x70(r1)
    psq_l f30, 0x68(r1), 0, 0
    lfd f30, 0x60(r1)
    psq_l f29, 0x58(r1), 0, 0
    lfd f29, 0x50(r1)
    psq_l f28, 0x48(r1), 0, 0
    lfd f28, 0x40(r1)
    psq_l f27, 0x38(r1), 0, 0
    lfd f27, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r0, 0x84(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8014C924() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r5, 0xc(r3)
    b lbl_8014C954
lbl_8014C940:
    lwz r4, lbl_80277338(r13)
    lwz r0, 0x0(r4)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r4)
    lwz r5, 0x8(r5)
lbl_8014C954:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x1
    bne lbl_8014C940
    lwz r4, 0x34(r31)
    cmplwi r4, 0x0
    beq lbl_8014C978
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_8014C978:
    mr r3, r31
    bl TskFree
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8014C994() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r11, fn_8014C3EC@ha
    stw r0, 0x34(r1)
    addi r0, r11, fn_8014C3EC@l
    stmw r22, 0x8(r1)
    mr r25, r5
    mr r23, r3
    mr r24, r4
    mr r26, r6
    mr r27, r7
    mr r28, r8
    mr r29, r9
    mr r30, r10
    mr r4, r0
    li r3, 0x10
    lwz r5, lbl_80277370(r13)
    bl fn_80014F24
    mr. r31, r3
    bne lbl_8014C9EC
    li r3, 0x0
    b lbl_8014CB64
lbl_8014C9EC:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_8014B834@ha
    li r5, 0x19
    addi r4, r4, fn_8014B834@l
    mr r22, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_8014C924@ha
    mr r3, r22
    addi r5, r4, fn_8014C924@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x98
    bl memset
    li r4, 0x0
    li r3, 0x1
    stw r4, 0x14(r31)
    addi r0, r31, 0x4
    cmplwi r23, 0x0
    stw r22, 0x18(r31)
    stw r3, 0x4(r31)
    stw r0, 0x8(r31)
    stw r0, 0xc(r31)
    beq lbl_8014CA7C
    stw r23, 0x1c(r31)
    lwz r3, 0x4(r23)
    addi r0, r3, 0x3e8
    stw r0, 0x20(r31)
    b lbl_8014CA84
lbl_8014CA7C:
    stw r4, 0x1c(r31)
    stw r4, 0x20(r31)
lbl_8014CA84:
    stw r30, 0x10(r31)
    srwi r0, r29, 31
    add r3, r0, r29
    lfs f0, lbl_8027B18C(r2)
    stw r25, 0x38(r31)
    srawi r3, r3, 1
    li r0, -0x1
    li r22, 0x0
    stw r26, 0x3c(r31)
    sth r27, 0x64(r31)
    sth r29, 0x68(r31)
    sth r3, 0x6a(r31)
    stw r0, 0x90(r31)
    stfs f0, 0x88(r31)
    stw r24, 0x24(r31)
    b lbl_8014CB34
lbl_8014CAC4:
    lwz r4, lbl_80277338(r13)
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_8014CADC
    li r23, 0x0
    b lbl_8014CAE8
lbl_8014CADC:
    lwz r0, 0x0(r3)
    addi r23, r3, 0x4
    stw r0, 0x0(r4)
lbl_8014CAE8:
    cmplwi r23, 0x0
    beq lbl_8014CB3C
    mr r3, r23
    li r4, 0x0
    li r5, 0x44
    bl memset
    lwz r5, 0x8(r31)
    addi r4, r23, 0x4
    addi r22, r22, 0x1
    lwz r3, 0x8(r5)
    stw r4, 0x4(r3)
    stw r23, 0x4(r23)
    stw r5, 0x8(r23)
    lwz r0, 0x8(r5)
    stw r0, 0xc(r23)
    stw r4, 0x8(r5)
    lha r3, 0x66(r31)
    addi r0, r3, 0x1
    sth r0, 0x66(r31)
lbl_8014CB34:
    cmpw r22, r28
    blt lbl_8014CAC4
lbl_8014CB3C:
    lha r0, 0x66(r31)
    cmpwi r0, 0x0
    bne lbl_8014CB58
    mr r3, r31
    bl TskFree
    li r3, 0x0
    b lbl_8014CB64
lbl_8014CB58:
    mr r3, r31
    bl fn_8014C0F8
    mr r3, r31
lbl_8014CB64:
    lmw r22, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

#else
/* RKO (14/10/26 20:05) — T5.64: C del port de code_8014849c.c, escrito desde el asm: el efecto de rayos ramificados de
 * fn_80149B60 (esquema de code_8014cb78.c: tarea de un pool, fn_80014F24, y GObj de dibujo que la lleva como datos de
 * usuario, tipo 0x70, con un liberador; la tarea muere solo a través de su GObj), su tarea fn_8014981C, las ramas
 * (fn_8014928C crea, fn_80148F0C crece, fn_80149AA8 libera) y el liberador fn_80149B0C. El dibujo fn_80148CF4 (con
 * fn_8014849C y fn_801488D0) tiene C desde T5.65 (al final). */
#include "game/gobj.h"
#include "game/tsk.h"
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
#define CPY32(d, od, s, os) (W32(d, od) = W32(s, os))

extern u8 lbl_8022342C[];          /* GameState: +0x54/+0x58 evento de escena */

void* fn_80014F24(int prio, void* fn, void* pool);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
s32 fn_80148418(void);
s32 fn_80148434(void* chr, void* t);
u32 HSD_Rand(void);
f32 PSVECMag(const void* v);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
void fn_8010FB5C(f32* m, s32 n, f32* v);
void fn_80110274(f32* out, s32 a, s32 b);

/* RKO (14/10/26 20:05) — T5.64: rayos ramificados. Efecto E (0x94 B del pool lbl_80277374): +0x4 centinela de la lista
 * de ramas {+0x4 dueño = 1, +0x8, +0xC primera}, +0x10/+0x1C origen y dirección locales ((0, 0, 0) y (1, 0, 0)), +0x28/
 * +0x34 en el mundo (matrices +0x7C y +0x80; PSMTXMultVec / PSMTXMultVecSR), +0x40 flags, +0x44 GObj, +0x54
 * personaje, +0x58 (s16) su +0x14 + 1, +0x5A (s16) id de evento, +0x5C (s16) cuenta atrás (-1 sin fin), +0x5E periodo
 * de emisión, +0x60 ramas por emisión (1), +0x62 espera del desvanecido, +0x64 sus frames (0x10), +0x66 temporizador
 * de emisión, +0x68 parámetros de rama {+0 s16 puntos, +2 s16, +4 pasos por frame, +8 apertura, +C largo, +10
 * probabilidad de bifurcar}, +0x84/+0x88 rango del ángulo de salida (0, 0x8000), +0x8C apertura (0x2E38), +0x90 0.2.
 * Rama B (0x78 B del pool lbl_8027733C; el dato empieza en +4 del bloque): +0x4 enlace en la lista de E {dueño B,
 * anterior, siguiente}, +0x10 matriz 3×4 de orientación (fn_8010FB5C; la traslación queda a 0), +0x40 estado, +0x44 E,
 * +0x48 rama madre, +0x4C centinela de los puntos {dueño 1, +0x50, +0x54 primero}, +0x58 parámetros (+0x58 puntos,
 * +0x5A puntos usados, +0x5C pasos, +0x60/+0x64/+0x68), +0x6C espera, +0x70 alfa (1.0), +0x74 su paso. Punto (0x18 B
 * del pool lbl_80277344; enlace en +4 del bloque, dueño = él mismo; posición en +0xC del enlace). */
extern gu32 lbl_8027733C;          /* pool de ramas (0x78 B) */
extern gu32 lbl_80277344;          /* pool de puntos (0x18 B) */
extern gu32 lbl_80277374;          /* pool de tareas de fn_80149B60 (0x18 × 0x94 B) */
extern const gf32 lbl_8027B0CC;    /* 0.5 */
extern const gf32 lbl_8027B0D0;    /* 0.0 */
extern const gf32 lbl_8027B0D4;    /* 1.0 */
extern const gf32 lbl_8027B0D8;    /* 65536.0 */
extern const gf32 lbl_8027B0E8;    /* 0.25 */
extern const gf32 lbl_8027B0EC;    /* 0.6 */
extern const gf32 lbl_8027B0F0;    /* 0.2 */

void fn_80148CF4(void* gobj, int pass);
void fn_80148F0C(void* bp);
void* fn_8014928C(void* ep, void* parent, void* prm);
s32 fn_8014981C(void* data, u32 msg);
void fn_80149AA8(void* bp);
void fn_80149B0C(void* data);
void* fn_80149B60(void* chr, u32 flags);

#define LK_U32(a, o) (DP(gu32, (u32)(a) + (o))->v)
#define LK_F32(a, o) (DP(gf32, (u32)(a) + (o))->v)
#define LK_S32(a, o) (DP(gs32, (u32)(a) + (o))->v)

/* (b − a)·(r & 0xFFFF) / 0x10000 + a, con mullw y srawi/addze (división con signo hacia 0) */
static inline s32 bolt_lerp(s32 a, s32 b, u32 r) {
    return a + (s32)((u32)(b - a) * (r & 0xFFFFu)) / 0x10000;
}

/* v / |v| si |v| ≠ 0 (fcmpu: con NaN sí se divide); v en la pila del llamador */
static void bolt_norm(gf32* o, const gf32* v) {
    f32 mag = PSVECMag((const void*)v);

    if (!(lbl_8027B0D0.v == mag)) {
        f32 inv = PPC_FDIVS(lbl_8027B0D4.v, mag);

        o[0].v = PPC_FMULS(v[0].v, inv);
        o[1].v = PPC_FMULS(v[1].v, inv);
        o[2].v = PPC_FMULS(v[2].v, inv);
    }
}

/* liberar la rama B: cada punto (desde +0x54 hasta el centinela, dueño 1) sale de la lista y su bloque (enlace − 4) va
 * a la cabeza de la lista libre del pool de puntos (releído en cada vuelta); después B sale de la lista de su efecto y
 * su bloque (B − 4) va al pool de ramas */
void fn_80149AA8(void* bp) {
    u32 b = GADDR(bp), l = LK_U32(b, 0x54), q;

    while ((q = LK_U32(l, 0x0)) != 1) {
        u32 pv = LK_U32(q, 0x4), nx = LK_U32(q, 0x8), pool = lbl_80277344.v;

        LK_U32(pv, 0x8) = nx;
        LK_U32(nx, 0x4) = pv;
        LK_U32(q - 4, 0x0) = LK_U32(pool, 0x0);
        LK_U32(pool, 0x0) = q - 4;
        l = LK_U32(l, 0x8);
    }
    {
        u32 pv = LK_U32(b, 0x8), nx = LK_U32(b, 0xC), pool = lbl_8027733C.v;

        LK_U32(pv, 0x8) = nx;
        LK_U32(nx, 0x4) = pv;
        LK_U32(b - 4, 0x0) = LK_U32(pool, 0x0);
        LK_U32(pool, 0x0) = b - 4;
    }
}

/* liberador de los datos de usuario del GObj de fn_80149B60: libera cada rama (fn_80149AA8, desde E+0xC; el siguiente se
 * lee tras liberarla, como el asm) y la tarea */
void fn_80149B0C(void* data) {
    u32 l = W32(data, 0xC), o;

    while ((o = LK_U32(l, 0x0)) != 1) {
        fn_80149AA8(DP(void, o));
        l = LK_U32(l, 0x8);
    }
    TskFree(data);
}

/* puntos de la rama: hasta B+0x58 (s16) del pool de puntos, cada uno al principio de la lista (dueño = el propio enlace,
 * anterior = el centinela B+0x4C); si se acaba el pool, B+0x58 = los que hay. Devuelve cuántos. */
static s32 bolt_points(u32 b) {
    s32 i = 0;

    while (i < S16(DP(u8, b), 0x58)) {
        u32 pool = lbl_80277344.v, blk = LK_U32(pool, 0x0), q;

        if (blk == 0) {
            q = 0;
        } else {
            LK_U32(pool, 0x0) = LK_U32(blk, 0x0);
            q = blk + 4;
        }
        if (q == 0) {
            S16(DP(u8, b), 0x58) = (s16)i;
            break;
        }
        i++;
        LK_U32(LK_U32(b, 0x54), 0x4) = q;
        LK_U32(q, 0x0) = q;
        LK_U32(q, 0x4) = b + 0x4C;
        LK_U32(q, 0x8) = LK_U32(b, 0x54);
        LK_U32(b, 0x54) = q;
    }
    return i;
}

/* crear una rama de E: bloque del pool de ramas (NULL si no queda), a 0 desde +4, en la lista de E (al principio) con su
 * centinela de puntos vacío; +0x40 = 0, +0x44 = E, +0x48 = madre, +0x70 = 1.0. Sin madre: puntos al azar entre la mitad
 * y todos los de prm (al menos 2), parámetros de prm, primer punto en el origen de E (+0x28), orientación hacia la
 * dirección de E (+0x34, normalizada; si mide 0 se usa lo que haya en v: en la consola, basura de la pila; aquí 0, como
 * el arnés de ppcdiff) y luego girada al azar (fn_80110274 con el rango E+0x84/+0x88 y un ángulo de 16 bits). Con
 * madre: entre la cuarta parte y la mitad de los puntos, apertura y largo entre ¼ y todo (azar con signo / 65536) y
 * probabilidad 0.6 de la madre; primer punto en el último usado de la madre y orientación desde el anterior (sin
 * anterior, se libera). Con menos de 2 puntos se libera y devuelve NULL. */
void* fn_8014928C(void* ep, void* parent, void* prm) {
    u32 e = GADDR(ep), par = GADDR(parent), m = GADDR(prm);
    u32 pool = lbl_8027733C.v, blk = LK_U32(pool, 0x0), b, prev = 0;
    gf32 v[3] = {{0}, {0}, {0}};
    s32 n;

    if (blk == 0) {
        b = 0;
    } else {
        LK_U32(pool, 0x0) = LK_U32(blk, 0x0);
        b = blk + 4;
    }
    if (b == 0) return NULL;
    memset(DP(void, b + 4), 0, 0x74);
    LK_U32(b, 0x4) = 1;
    LK_U32(b, 0x8) = b + 4;
    LK_U32(b, 0xC) = b + 4;
    LK_U32(b, 0x4C) = 1;
    LK_U32(b, 0x50) = b + 0x4C;
    LK_U32(b, 0x54) = b + 0x4C;
    LK_U32(LK_U32(e, 0xC), 0x4) = b + 4;
    LK_U32(b, 0x4) = b;
    LK_U32(b, 0x8) = e + 4;
    LK_U32(b, 0xC) = LK_U32(e, 0xC);
    LK_U32(e, 0xC) = b + 4;
    LK_U32(b, 0x40) = 0;
    LK_U32(b, 0x44) = e;
    LK_U32(b, 0x48) = par;
    LK_F32(b, 0x70) = lbl_8027B0D4.v;
    if (par == 0) {
        s32 nmax = DP(gs16, m)->v, half = nmax / 2, r1;
        u32 first;

        n = bolt_lerp(half, nmax, HSD_Rand());
        S16(DP(u8, b), 0x58) = (s16)(n < 2 ? 2 : n);
        LK_U32(b, 0x5C) = LK_U32(m, 0x4);
        LK_U32(b, 0x60) = LK_U32(m, 0x8);
        LK_U32(b, 0x64) = LK_U32(m, 0xC);
        LK_U32(b, 0x68) = LK_U32(m, 0x10);
        if (bolt_points(b) < 2) {
            fn_80149AA8(DP(void, b));
            return NULL;
        }
        first = LK_U32(LK_U32(b, 0x54), 0x0);
        LK_U32(first, 0xC) = LK_U32(e, 0x28);
        LK_U32(first, 0x10) = LK_U32(e, 0x2C);
        LK_U32(first, 0x14) = LK_U32(e, 0x30);
        S16(DP(u8, b), 0x5A) = 1;
        bolt_norm(v, DP(gf32, e + 0x34));
        fn_8010FB5C(DP(f32, b + 0x10), 1, (f32*)v);
        r1 = (s32)(s16)HSD_Rand();
        {
            s32 a = bolt_lerp(LK_U32(e, 0x84), LK_U32(e, 0x88), HSD_Rand());

            fn_80110274((f32*)v, a, r1);
        }
        PSMTXMultVecSR(DP(f32, b + 0x10), (void*)v, (void*)v);
        bolt_norm(v, v);
        fn_8010FB5C(DP(f32, b + 0x10), 1, (f32*)v);
        return DP(void, b);
    }
    {
        s32 nmax = DP(gs16, m)->v, q4 = nmax / 4, k;
        f32 f, g;
        u32 l, first, src;

        n = bolt_lerp(q4, nmax / 2, HSD_Rand());
        S16(DP(u8, b), 0x58) = (s16)(n < 2 ? 2 : n);
        LK_U32(b, 0x5C) = LK_U32(m, 0x4);
        f = LK_F32(m, 0x8);
        g = PPC_FMULS(f, lbl_8027B0E8.v);
        LK_F32(b, 0x60) = PPC_FADDS(g, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(f, g), (f32)(s32)HSD_Rand()), lbl_8027B0D8.v));
        f = LK_F32(m, 0xC);
        g = PPC_FMULS(f, lbl_8027B0E8.v);
        LK_F32(b, 0x64) = PPC_FADDS(g, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(f, g), (f32)(s32)HSD_Rand()), lbl_8027B0D8.v));
        LK_F32(b, 0x68) = PPC_FMULS(lbl_8027B0EC.v, LK_F32(m, 0x10));
        if (bolt_points(b) < 2) {
            fn_80149AA8(DP(void, b));
            return NULL;
        }
        k = DP(gs16, m + 2)->v - 1;
        l = LK_U32(par, 0x54);
        for (; k > 0; k--) {
            prev = l;
            l = LK_U32(l, 0x8);
        }
        first = LK_U32(LK_U32(b, 0x54), 0x0);
        src = LK_U32(l, 0x0);
        LK_U32(first, 0xC) = LK_U32(src, 0xC);
        LK_U32(first, 0x10) = LK_U32(src, 0x10);
        LK_U32(first, 0x14) = LK_U32(src, 0x14);
        S16(DP(u8, b), 0x5A) = 1;
        if (prev == 0) {
            fn_80149AA8(DP(void, b));
            return NULL;
        }
        src = LK_U32(prev, 0x0);
        v[0].v = PPC_FSUBS(LK_F32(first, 0xC), LK_F32(src, 0xC));
        v[1].v = PPC_FSUBS(LK_F32(first, 0x10), LK_F32(src, 0x10));
        v[2].v = PPC_FSUBS(LK_F32(first, 0x14), LK_F32(src, 0x14));
        bolt_norm(v, v);
        fn_8010FB5C(DP(f32, b + 0x10), 1, (f32*)v);
        return DP(void, b);
    }
}
/* crecer la rama B (estado 1; 0 pasa a 1): entre 1 y B+0x5C pasos al azar; en cada uno, el punto siguiente (B+0x5A) =
 * el actual + una dirección al azar (fn_80110274 con ±E+0x8C y un ángulo de 16 bits − 0x8000, girada por la orientación
 * de B y normalizada; si mide 0, la de fn_80110274) por un largo entre la mitad y todo B+0x64; con más de un punto,
 * bifurca (fn_8014928C con B de madre) si azar/65536 < B+0x68. Al usar todos los puntos, 0xF0 con la espera E+0x62 y el
 * paso del alfa B+0x70 / E+0x64. 0xF0: espera y luego el alfa baja; al llegar a ≤ 0 (fcmpo + cror lt|eq: NaN no) se
 * libera la rama. Sin puntos usados (B+0x5A ≤ 0), el asm usaría el r28 del llamador como enlace (la consola fallaría):
 * aquí 0, que también falla (DP). */
void fn_80148F0C(void* bp) {
    u32 b = GADDR(bp), e = LK_U32(b, 0x44), l, prev = 0;
    s32 n, steps, i;

    switch (LK_S32(b, 0x40)) {
    case 0:
        LK_U32(b, 0x40) = 1;
        /* fallthrough */
    case 1:
        n = S16(DP(u8, b), 0x5A);
        l = LK_U32(b, 0x54);
        for (i = 0; i < n; i++) {
            prev = l;
            l = LK_U32(l, 0x8);
        }
        steps = bolt_lerp(0, (s32)(LK_U32(b, 0x5C) - 1), HSD_Rand()) + 1;
        for (i = 0; i < steps; i++) {
            gf32 d[3], v[3];
            s32 sp = LK_S32(e, 0x8C), a, c;
            f32 len, half, h;
            u32 pa, pb;

            a = bolt_lerp(-sp, sp, HSD_Rand());
            c = (s32)(s16)HSD_Rand() - 0x8000;
            fn_80110274((f32*)d, a, c);
            PSMTXMultVecSR(DP(f32, b + 0x10), (void*)d, (void*)v);
            bolt_norm(d, v);
            len = LK_F32(b, 0x64);
            half = PPC_FMULS(len, lbl_8027B0CC.v);
            h = PPC_FADDS(half, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(len, half), (f32)(s32)HSD_Rand()), lbl_8027B0D8.v));
            v[0].v = PPC_FMULS(d[0].v, h);
            v[1].v = PPC_FMULS(d[1].v, h);
            v[2].v = PPC_FMULS(d[2].v, h);
            pa = LK_U32(prev, 0x0);
            pb = LK_U32(l, 0x0);
            LK_F32(pb, 0xC) = PPC_FADDS(LK_F32(pa, 0xC), v[0].v);
            LK_F32(pb, 0x10) = PPC_FADDS(LK_F32(pa, 0x10), v[1].v);
            LK_F32(pb, 0x14) = PPC_FADDS(LK_F32(pa, 0x14), v[2].v);
            if (S16(DP(u8, b), 0x5A) > 1) {
                f32 f = PPC_FDIVS((f32)(s32)HSD_Rand(), lbl_8027B0D8.v);

                if (f < LK_F32(b, 0x68)) fn_8014928C(DP(void, e), DP(void, b), DP(void, b + 0x58));
            }
            S16(DP(u8, b), 0x5A) = (s16)(S16(DP(u8, b), 0x5A) + 1);
            if (S16(DP(u8, b), 0x5A) >= S16(DP(u8, b), 0x58)) {
                LK_U32(b, 0x40) = 0xF0;
                LK_S32(b, 0x6C) = S16(DP(u8, e), 0x62);
                LK_F32(b, 0x74) = PPC_FDIVS(LK_F32(b, 0x70), (f32)S16(DP(u8, e), 0x64));
                return;
            }
            prev = l;
            l = LK_U32(l, 0x8);
        }
        break;
    case 0xF0:
        if (LK_S32(b, 0x6C) != 0) LK_U32(b, 0x6C) = LK_U32(b, 0x6C) - 1;
        if (LK_S32(b, 0x6C) <= 0) {
            LK_F32(b, 0x70) = PPC_FSUBS(LK_F32(b, 0x70), LK_F32(b, 0x74));
            if (LK_F32(b, 0x70) <= lbl_8027B0D0.v) fn_80149AA8(DP(void, b));
        }
        break;
    }
}

/* tarea de fn_80149B60. Mensajes: 1 → borrar el GObj (el liberador libera las ramas y E) y devolver 1; 0x800: con el
 * evento 0x3E9, lo mismo (recibido); si es para este efecto (GameState +0x58 = E+0x5A y +0x54 = E+0x58, s16 con signo),
 * cuenta atrás a 0 y fin de la emisión (flag 0x20000) y 1; otros → 0. Sin mensaje: sin el flag 0x20000, fn_80148434
 * (con E+0x40) da 1 o 2 → 0x20000; en pausa (fn_80148418), nada. La primera vez (sin 0x10000) se calculan origen y
 * dirección en el mundo (salvo con 0x80000/0x100000); emitiendo (sin 0x20000), se recalculan con 0x200000/0x400000 y
 * cada E+0x5E frames salen E+0x60 ramas (fn_8014928C con los parámetros E+0x68). Después crece cada rama
 * (fn_80148F0C; el siguiente enlace se lee tras ella) y, emitiendo, la cuenta atrás E+0x5C (0: fin de la emisión; < 0:
 * sin fin). Si no queda ninguna rama (y no se emite) o con el flag 0x40000, se borra el GObj y devuelve 1. */
s32 fn_8014981C(void* data, u32 msg) {
    u8* t = (u8*)data;
    s32 r, n, i;
    u32 l, o;

    if (msg != 0) {
        if (msg & 1) {
            fn_801D7E68(DP(HSD_GObj, W32(t, 0x44)));
            return 1;
        }
        if (msg & 0x800) {
            s32 ev = S32(lbl_8022342C, 0x58);

            if (ev == 0x3E9) {
                fn_801D7E68(DP(HSD_GObj, W32(t, 0x44)));
                TskReciveMsg();
                return 1;
            }
            if (ev == S16(t, 0x5A) && S32(lbl_8022342C, 0x54) == S16(t, 0x58)) {
                S16(t, 0x5C) = 0;
                W32(t, 0x40) = W32(t, 0x40) | 0x20000;
                return 1;
            }
        }
        return 0;
    }
    if (!(W32(t, 0x40) & 0x20000)) {
        r = fn_80148434(DP(void, W32(t, 0x54)), t + 0x40);
        if (r == 1) W32(t, 0x40) = W32(t, 0x40) | 0x20000;
        if (r == 2) W32(t, 0x40) = W32(t, 0x40) | 0x20000;
    }
    if (fn_80148418() != 0) return 0;
    if (!(W32(t, 0x40) & 0x10000)) {
        W32(t, 0x40) = W32(t, 0x40) | 0x10000;
        if (!(W32(t, 0x40) & 0x80000)) PSMTXMultVec(DP(f32, W32(t, 0x7C)), t + 0x10, t + 0x28);
        if (!(W32(t, 0x40) & 0x100000)) PSMTXMultVecSR(DP(f32, W32(t, 0x80)), t + 0x1C, t + 0x34);
    }
    if (!(W32(t, 0x40) & 0x20000)) {
        if (W32(t, 0x40) & 0x200000) PSMTXMultVec(DP(f32, W32(t, 0x7C)), t + 0x10, t + 0x28);
        if (W32(t, 0x40) & 0x400000) PSMTXMultVecSR(DP(f32, W32(t, 0x80)), t + 0x1C, t + 0x34);
        r = S16(t, 0x66) - 1;
        S16(t, 0x66) = (s16)r;
        if ((s16)r < 0) {
            S16(t, 0x66) = S16(t, 0x5E);
            for (i = 0; i < S16(t, 0x60); i++) fn_8014928C(t, NULL, t + 0x68);
        }
    }
    n = 0;
    for (l = W32(t, 0xC); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) {
        fn_80148F0C(DP(void, o));
        n++;
    }
    if (!(W32(t, 0x40) & 0x20000)) {
        s32 c = S16(t, 0x5C);

        if (c == 0) {
            W32(t, 0x40) = W32(t, 0x40) | 0x20000;
        } else if (c < 0) {
            n = 1;
        } else {
            S16(t, 0x5C) = (s16)(c - 1);
            if ((s16)(c - 1) > 0) n = 1;
        }
    }
    if (n == 0 || (W32(t, 0x40) & 0x40000)) {
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x44)));
        return 1;
    }
    return 0;
}

/* crear el efecto: tarea E (fn_8014981C, prioridad 0x10) del pool lbl_80277374 (NULL si no queda), GObj 0x8000 (p_link
 * 0x1E) con el dibujo fn_80148CF4 (gx_link 0x19; prioridad 0 con el flag 0x01000000, si no 0xFF) y E como datos con el
 * liberador fn_80149B0C; E a 0 con la cabecera de arriba (+0x58 solo con personaje). Devuelve E. */
void* fn_80149B60(void* chr, u32 flags) {
    u8* t;
    HSD_GObj* g;

    t = (u8*)fn_80014F24(0x10, GFNP(fn_8014981C), DP(void, lbl_80277374.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    if (flags & 0x01000000) {
        fn_801D8520(g, GFNP(fn_80148CF4), 0x19, 0);
    } else {
        fn_801D8520(g, GFNP(fn_80148CF4), 0x19, 0xFF);
    }
    fn_801D8F38(g, 0x70, GFNP(fn_80149B0C), t);
    memset(t, 0, 0x94);
    W32(t, 0x4) = 1;
    W32(t, 0x8) = GADDR(t) + 4;
    W32(t, 0xC) = GADDR(t) + 4;
    W32(t, 0x44) = GADDR(g);
    W32(t, 0x54) = GADDR(chr);
    if (chr != NULL) S16(t, 0x58) = (s16)(W32(chr, 0x14) + 1);
    W32(t, 0x84) = 0;
    W32(t, 0x88) = 0x8000;
    W32(t, 0x8C) = 0x2E38;
    S16(t, 0x64) = 0x10;
    S16(t, 0x60) = 1;
    F32(t, 0x90) = lbl_8027B0F0.v;
    F32(t, 0x10) = lbl_8027B0D0.v;
    F32(t, 0x14) = lbl_8027B0D0.v;
    F32(t, 0x18) = lbl_8027B0D0.v;
    F32(t, 0x1C) = lbl_8027B0D4.v;
    F32(t, 0x20) = lbl_8027B0D0.v;
    F32(t, 0x24) = lbl_8027B0D0.v;
    return t;
}
/* RKO (14/10/26 20:20) — T5.64: el efecto de fn_8014AAB0 (lo crea fn_800E7FD4 para 0x10/02 de code_800e657c.c), su
 * tarea fn_8014A588 y su liberador fn_8014AA68, desde el asm; el dibujo fn_8014A394 (con fn_80149CC0 y fn_8014A0BC)
 * tiene C desde T5.65 (al final). T (0x58 B del pool lbl_80277378): +0x0 flags, +0x4 estado, +0x8 GObj, +0xC centinela
 * de los nodos {dueño 1, +0x10, +0x14 primero}, +0x18 personaje, +0x1C su +0x4 + 0x3E8 (lo pone el llamador), +0x20
 * modelo, +0x24 = 0x10, +0x28/+0x2C = 1.0, +0x38 duración (0 = sin fin), +0x3C id de evento, +0x40 frames de la entrada
 * / tamaño de la tabla (s16), +0x42 frames de la salida / posición en la tabla (s16; 8), +0x44 alfa (1.0) y +0x48 su
 * paso, +0x4C/+0x50 alfas máximo y mínimo del parpadeo, +0x54 tabla de pasos {alfa, flags a poner, flags a quitar}
 * (floats). Nodo (0x34 B del pool lbl_80277340; enlace en p+4): +0x1C escala y +0x2C/+0x30 copias. */
extern gu32 lbl_80277340;          /* pool de nodos de fn_8014AAB0 (0x34 B) */
extern gu32 lbl_80277378;          /* pool de tareas de fn_8014AAB0 (0x20 × 0x58 B) */
extern const gf32 lbl_8027B108;    /* 0.0 */
extern const gf32 lbl_8027B128;    /* 1.0 */

void fn_8014A394(void* gobj, int pass);
s32 fn_8014A588(void* data, u32 msg);
void fn_8014AA68(void* data);
void* fn_8014AAB0(u32 flags, u32 n, void* chr, void* mdl, u32 prio);

/* tarea de fn_8014AAB0. Mensajes 0x800: con el evento 0x3E9 y sin el flag 0x200, 0xF1 (recibido, 1); si no (salvo en
 * 0xF1), si va a este personaje (GameState +0x54 = T+0x1C, con signo) con este id (+0x58 = T+0x3C, sin signo), 0xEF
 * (recibido, 1). Después, con el bit 0 del mensaje, 0xF1 (1); otros → 0. Sin mensaje (salvo en 0xF1): fn_80148434 da 1 →
 * 0xEF (no en 0xF0) y 2 → 0xF1; en 0..2 y 0xF0, en pausa (fn_80148418), nada. Pasos: 0 → escala de los nodos por 1.0 (con
 * el flag 0x100000) y copias (sin 0x200000), entrada en +0x40 frames (paso = 1/+0x40, alfa 0) y 1; 1 → sin el flag
 * 0x20000: con 0x10000, paso del parpadeo −(máx − mín)/+0x42 y 2; si no, entrada (alfa += paso hasta 1.0, cuenta +0x40;
 * acabada, alfa 1.0 y 2); 2 → con 0x20000, el paso +0x42 de la tabla +0x54 (alfa y flags, con __cvt_fp2unsigned), que
 * vuelve a 0 al llegar a +0x40; con 0x10000, parpadeo entre mín y máx (fcmpo + cror: NaN no rebota); duración +0x38 (sin
 * signo) hasta 0 → 0xEF; 0xEF → 0xF0 con alfa 1.0 y paso 1/+0x42; 0xF0 → alfa −= paso y, si no queda > 0 (también con
 * NaN), 0xF1; 0xF1 → borrar el GObj (el liberador libera T), -1 y devuelve 1. */
s32 fn_8014A588(void* data, u32 msg) {
    u8* t = (u8*)data;
    s32 r;
    u32 l, o;

    if (msg != 0) {
        if (msg & 0x800) {
            u32 ev = W32(lbl_8022342C, 0x58);

            if ((s32)ev == 0x3E9 && !(W32(t, 0x0) & 0x200)) {
                S32(t, 0x4) = 0xF1;
                TskReciveMsg();
                return 1;
            }
            if (S32(t, 0x4) != 0xF1 && S32(lbl_8022342C, 0x54) == S32(t, 0x1C) && ev == W32(t, 0x3C)) {
                S32(t, 0x4) = 0xEF;
                TskReciveMsg();
                return 1;
            }
        }
        if (msg & 1) {
            S32(t, 0x4) = 0xF1;
            return 1;
        }
        return 0;
    }
    if (S32(t, 0x4) != 0xF1) {
        r = fn_80148434(DP(void, W32(t, 0x18)), t);
        if (r == 1 && S32(t, 0x4) != 0xF0) S32(t, 0x4) = 0xEF;
        if (r == 2) S32(t, 0x4) = 0xF1;
    }
    r = S32(t, 0x4);
    if ((r >= 0 && r < 3) || r == 0xF0) {
        if (fn_80148418() != 0) return 0;
    }
    switch (S32(t, 0x4)) {
    case 0:
        if (W32(t, 0x0) & 0x100000) {
            for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8))
                F32(DP(u8, o), 0x1C) = PPC_FMULS(F32(DP(u8, o), 0x1C), lbl_8027B128.v);
        }
        if (!(W32(t, 0x0) & 0x200000)) {
            for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
                CPY32(DP(u8, o), 0x2C, DP(u8, o), 0x1C);
                CPY32(DP(u8, o), 0x30, DP(u8, o), 0x1C);
            }
        }
        if (S16(t, 0x40) != 0) {
            F32(t, 0x48) = PPC_FDIVS(lbl_8027B128.v, (f32)S16(t, 0x40));
            F32(t, 0x44) = lbl_8027B108.v;
        }
        S32(t, 0x4) = 1;
        /* fallthrough */
    case 1: {
        u32 f = W32(t, 0x0);

        if (!(f & 0x20000)) {
            if (f & 0x10000) {
                F32(t, 0x48) = PPC_FDIVS(-PPC_FSUBS(F32(t, 0x4C), F32(t, 0x50)), (f32)S16(t, 0x42));
            } else if (S16(t, 0x40) != 0) {
                F32(t, 0x44) = PPC_FADDS(F32(t, 0x44), F32(t, 0x48));
                S16(t, 0x40) = (s16)(S16(t, 0x40) - 1);
                if (F32(t, 0x44) > lbl_8027B128.v) F32(t, 0x44) = lbl_8027B128.v;
                return 0;
            } else {
                F32(t, 0x44) = lbl_8027B128.v;
            }
        }
        S32(t, 0x4) = 2;
    }
        /* fallthrough */
    case 2: {
        u32 f = W32(t, 0x0);

        if (f & 0x20000) {
            u8* e = DP(u8, W32(t, 0x54) + (u32)(S16(t, 0x42) * 0xC));

            F32(t, 0x44) = F32(e, 0x0);
            e = DP(u8, W32(t, 0x54) + (u32)(S16(t, 0x42) * 0xC));
            W32(t, 0x0) = W32(t, 0x0) | PPC_FP2U(F32(e, 0x4));
            e = DP(u8, W32(t, 0x54) + (u32)(S16(t, 0x42) * 0xC));
            W32(t, 0x0) = W32(t, 0x0) & ~PPC_FP2U(F32(e, 0x8));
            S16(t, 0x42) = (s16)(S16(t, 0x42) + 1);
            if (S16(t, 0x42) >= S16(t, 0x40)) S16(t, 0x42) = 0;
        } else if (f & 0x10000) {
            F32(t, 0x44) = PPC_FADDS(F32(t, 0x44), F32(t, 0x48));
            if (F32(t, 0x48) < lbl_8027B108.v) {
                if (F32(t, 0x44) <= F32(t, 0x50)) {
                    F32(t, 0x44) = F32(t, 0x50);
                    F32(t, 0x48) = PPC_FDIVS(PPC_FSUBS(F32(t, 0x4C), F32(t, 0x50)), (f32)S16(t, 0x40));
                }
            } else if (F32(t, 0x44) >= F32(t, 0x4C)) {
                F32(t, 0x44) = F32(t, 0x4C);
                F32(t, 0x48) = PPC_FDIVS(-PPC_FSUBS(F32(t, 0x4C), F32(t, 0x50)), (f32)S16(t, 0x42));
            }
        }
        if (W32(t, 0x38) != 0) {
            W32(t, 0x38) = W32(t, 0x38) - 1;
            if (W32(t, 0x38) == 0) S32(t, 0x4) = 0xEF;
        }
        return 0;
    }
    case 0xEF:
        F32(t, 0x44) = lbl_8027B128.v;
        F32(t, 0x48) = PPC_FDIVS(lbl_8027B128.v, (f32)S16(t, 0x42));
        S32(t, 0x4) = 0xF0;
        /* fallthrough */
    case 0xF0:
        F32(t, 0x44) = PPC_FSUBS(F32(t, 0x44), F32(t, 0x48));
        if (F32(t, 0x44) > lbl_8027B108.v) return 0;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x8)));
        S32(t, 0x4) = -1;
        return 1;
    }
    return 0;
}

/* liberador de los datos de usuario del GObj de fn_8014AAB0: cada nodo (desde +0x14 hasta el centinela, dueño 1) a la
 * cabeza de la lista libre del pool de nodos (bloque = dueño − 4; el pool se relee en cada vuelta) y la tarea */
void fn_8014AA68(void* data) {
    u32 l = W32(data, 0x14), o;

    while ((o = LK_U32(l, 0x0)) != 1) {
        u32 pool = lbl_80277340.v;

        LK_U32(o - 4, 0x0) = LK_U32(pool, 0x0);
        LK_U32(pool, 0x0) = o - 4;
        l = LK_U32(l, 0x8);
    }
    TskFree(data);
}

/* crear el efecto: tarea T (fn_8014A588, prioridad prio) del pool lbl_80277378 (NULL si no queda), GObj 0x8000 (p_link
 * 0x1E) con el dibujo fn_8014A394 (gx_link 0x19, prioridad 0xFF) y T como datos con el liberador fn_8014AA68; T a 0 con
 * el centinela vacío; n intentos (cmplw) de sacar un nodo del pool de nodos (los que fallan se saltan), cada uno a 0
 * desde su enlace (0x30 B) y al principio de la lista; +0x0 flags, +0x18 personaje (si lo hay), +0x20 modelo, +0x24 =
 * 0x10, +0x28/+0x2C/+0x44 = 1.0, +0x40 = 0 y +0x42 = 8. Devuelve T. */
void* fn_8014AAB0(u32 flags, u32 n, void* chr, void* mdl, u32 prio) {
    u8* t;
    HSD_GObj* g;
    u32 i;

    t = (u8*)fn_80014F24((int)prio, GFNP(fn_8014A588), DP(void, lbl_80277378.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_8014A394), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_8014AA68), t);
    memset(t, 0, 0x58);
    W32(t, 0xC) = 1;
    W32(t, 0x10) = GADDR(t) + 0xC;
    W32(t, 0x14) = GADDR(t) + 0xC;
    W32(t, 0x8) = GADDR(g);
    for (i = 0; i < n; i++) {
        u32 pool = lbl_80277340.v, blk = LK_U32(pool, 0x0), p;

        if (blk == 0) {
            p = 0;
        } else {
            LK_U32(pool, 0x0) = LK_U32(blk, 0x0);
            p = blk + 4;
        }
        if (p != 0) {
            u32 e = p + 4;

            memset(DP(void, e), 0, 0x30);
            LK_U32(W32(t, 0x14), 0x4) = e;
            LK_U32(p, 0x4) = p;
            LK_U32(p, 0x8) = GADDR(t) + 0xC;
            LK_U32(p, 0xC) = W32(t, 0x14);
            W32(t, 0x14) = e;
        }
    }
    W32(t, 0x0) = flags;
    if (chr != NULL) W32(t, 0x18) = GADDR(chr);
    W32(t, 0x20) = GADDR(mdl);
    W32(t, 0x24) = 0x10;
    F32(t, 0x28) = lbl_8027B128.v;
    F32(t, 0x2C) = lbl_8027B128.v;
    S16(t, 0x40) = 0;
    S16(t, 0x42) = 8;
    F32(t, 0x44) = lbl_8027B128.v;
    return t;
}

/* RKO (15/10/26 15:19) — T5.65: el dibujo de los rayos de fn_80149B60 (fn_80148CF4, gx_link 0x19) con sus cintas
 * (fn_8014849C y fn_801488D0), desde el asm (fn_80148CF4 era un stub).
 * fn_80148CF4 (GObj, pase; el pase no se mira): E = GObj +0x2C y la cámara actual (se pide siempre). Con el flag
 * 0x02000000 y personaje (E+0x54), no dibuja si el personaje tiene 0x80002 en +0x130, 0x400 en +0x148, no tiene el bit
 * 0 de +0 o +0x868 > 0 (con signo). Estado de GX de los efectos (fn_80147F94 con los flags leídos al entrar y el modo
 * 2), la textura del efecto (fn_800E592C: entrada E+0x4C de la tabla E+0x48, punteros desde +4; imagen = paleta =
 * E+0x50) y VAT 0 = posición f32 xyz, color RGBA8 y una coordenada f32 st. Con el flag 0x00800000, las cintas planas
 * (fn_8014849C) con la normal (0, 1, 0); si no, las cintas en 3D (fn_801488D0) de cara a la dirección de vista
 * normal(ojo − interés) (WObj +0x24/+0x28 de la cámara, posición en +0xC; con |v| = 0, fcmpu + beq, sin normalizar).
 * Una cinta por rama (lista desde E+0xC). Después, culling 2 y HSD_StateInvalidate(-1).
 * Cinta de la rama B (con al menos 2 puntos usados, B+0x5A, lha): una tira (0x98, 2·n vértices) con dos vértices por
 * punto: para cada punto a y el siguiente b, d = b − a; t = normal(d) (si |d| = 0 se queda el t anterior: el borde B
 * anterior, o en el primero la pila sin escribir, aquí 0; en la consola, desde la segunda rama, lo que dejó la rama
 * anterior); m = normal(t × v) (igual: si mide 0, la anterior, y en el primero 0);
 * bordes a ± m·(ancho B+0x60)/2. Color blanco con alfa fctiwz(255·B+0x70). Coordenada s: en los segmentos pares 0 y en
 * los impares u = E+0x90·|d|/ancho (del segmento par anterior; entre 0 y 1, fcmpo: NaN pasa), con la secuencia de
 * restas y sumas del asm (s ← u − s; u ← u − s; s ← s + u); t = 0 en un borde y 1 en el otro. El último punto lleva la
 * misma m. fn_8014849C pone la altura E+0x2C en todos los vértices (cinta plana); fn_801488D0 la posición 3D, relee el
 * ancho en cada punto para los bordes y deja el alfa a 0 en el último par. Sumas, productos y cocientes con el orden de
 * frA. */
void GXBegin(int type, int vtxfmt, u16 nverts);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac);
void GXSetCullMode(s32 mode);
void HSD_StateInvalidate(int mask);
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXLoadTexObj(void* obj, u32 id);
void GXGetProjectionv(f32* p);
void GXGetViewportv(f32* vp);
void GXProject(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);
f32* HSD_CObjGetInvViewingMtxPtr(void* cobj);
void PSMTXCopy(const f32* src, f32* dst);
void fn_80147F94(u32 flags, s32 mode);                                  /* code_80145bb4.c */
void fn_800E592C(void* tex, s32 img, s32 tlut, s32 map, s32 wrap);     /* eft_main.c */
void* fn_80085B2C(s32 cmd);                                             /* code_800854d0.c */
s32 fn_800E42F0(void* cp);                                              /* code_800d9434.c */
void* fn_80114AE4(void* mp, s32 i);                                     /* code_8010a6ac.c */
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt);                  /* code_8010a6ac.c */
void fn_8014849C(void* bp, void* vp);
void fn_801488D0(void* bp, void* vp);
extern const gf32 lbl_8027B0C8;    /* 255.0 */
extern gu32 lbl_8027703C;          /* tabla de senos (0x4000 por vuelta; coseno = +0x1000) */

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void bolt_fifo_u8(u8 v) { gxfifo_u8(v); }
static void bolt_fifo_f32(f32 v) { gxfifo_f32(v); }

/* un vértice de la cinta: posición, blanco con alfa a y coordenada (s, tt) */
static void bolt_vtx(f32 x, f32 y, f32 z, u8 a, f32 s, f32 tt) {
    bolt_fifo_f32(x);
    bolt_fifo_f32(y);
    bolt_fifo_f32(z);
    bolt_fifo_u8(0xFF);
    bolt_fifo_u8(0xFF);
    bolt_fifo_u8(0xFF);
    bolt_fifo_u8(a);
    bolt_fifo_f32(s);
    bolt_fifo_f32(tt);
}

/* d = b − a (sp+0x8), t = normal(d) (sp+0x14; si |d| = 0 no se toca), c = t × v (sp+0x20) y m = normal(c) (sp+0x2C; si
 * |c| = 0 no se toca) */
static void bolt_frame(u32 pa, u32 pb, const gf32* v, gf32* d, gf32* tn, gf32* m) {
    gf32 c[3];
    f32 mag, q, x;

    d[0].v = PPC_FSUBS(LK_F32(pb, 0xC), LK_F32(pa, 0xC));
    d[1].v = PPC_FSUBS(LK_F32(pb, 0x10), LK_F32(pa, 0x10));
    d[2].v = PPC_FSUBS(LK_F32(pb, 0x14), LK_F32(pa, 0x14));
    mag = PSVECMag((const void*)d);
    if (!(lbl_8027B0D0.v == mag)) {
        q = PPC_FDIVS(lbl_8027B0D4.v, mag);
        tn[0].v = PPC_FMULS(d[0].v, q);
        tn[1].v = PPC_FMULS(d[1].v, q);
        tn[2].v = PPC_FMULS(d[2].v, q);
    }
    x = PPC_FMULS(tn[2].v, v[1].v);
    c[0].v = PPC_FMSUBS(tn[1].v, v[2].v, x);
    x = PPC_FMULS(tn[1].v, v[0].v);
    c[2].v = PPC_FMSUBS(tn[0].v, v[1].v, x);
    x = PPC_FMULS(tn[0].v, v[2].v);
    c[1].v = PPC_FMSUBS(tn[2].v, v[0].v, x);
    mag = PSVECMag((const void*)c);
    if (!(lbl_8027B0D0.v == mag)) {
        q = PPC_FDIVS(lbl_8027B0D4.v, mag);
        m[0].v = PPC_FMULS(c[0].v, q);
        m[1].v = PPC_FMULS(c[1].v, q);
        m[2].v = PPC_FMULS(c[2].v, q);
    }
}

/* bordes de la cinta en el punto p: A = m·hw + p y B = m·nhw + p (B queda en tn, como el asm en sp+0x14) */
static void bolt_edges(u32 p, const gf32* m, f32 hw, f32 nhw, gf32* ea, gf32* tn) {
    f32 a0 = PPC_FMULS(m[0].v, hw), a1 = PPC_FMULS(m[1].v, hw), a2 = PPC_FMULS(m[2].v, hw);
    f32 b0 = PPC_FMULS(m[0].v, nhw), b1 = PPC_FMULS(m[1].v, nhw), b2 = PPC_FMULS(m[2].v, nhw);

    ea[0].v = PPC_FADDS(a0, LK_F32(p, 0xC));
    tn[0].v = PPC_FADDS(b0, LK_F32(p, 0xC));
    ea[1].v = PPC_FADDS(a1, LK_F32(p, 0x10));
    tn[1].v = PPC_FADDS(b1, LK_F32(p, 0x10));
    ea[2].v = PPC_FADDS(a2, LK_F32(p, 0x14));
    tn[2].v = PPC_FADDS(b2, LK_F32(p, 0x14));
}

/* en los segmentos pares: s = 0 y u = E+0x90·|d|/w entre 0 y 1 (fcmpo + bge / ble: NaN no se recorta) */
static void bolt_texu(u32 e, const gf32* d, f32 w, f32* s, f32* u) {
    f32 r = PPC_FDIVS(PSVECMag((const void*)d), w);

    *u = PPC_FMULS(LK_F32(e, 0x90), r);
    *s = lbl_8027B0D0.v;
    if (*u < *s) {
        *u = *s;
    } else if (*u > lbl_8027B0D4.v) {
        *u = lbl_8027B0D4.v;
    }
}

/* tras cada par: s ← u − s; u ← u − s; s ← s + u (fsubs, fsubs, fadds) */
static void bolt_texswap(f32* s, f32* u) {
    *s = PPC_FSUBS(*u, *s);
    *u = PPC_FSUBS(*u, *s);
    *s = PPC_FADDS(*s, *u);
}

void fn_8014849C(void* bp, void* vp) {
    u32 b = GADDR(bp), e, l, nx;
    const gf32* v = (const gf32*)vp;
    gf32 d[3], tn[3] = {{0}, {0}, {0}}, ea[3], m[3] = {{0}, {0}, {0}};   /* sp+0x8, +0x14, +0x20 y +0x2C */
    f32 w, hw, nhw, y0, s = 0.0f, u = 0.0f;
    u8 a;
    s32 i, par = 0;

    if (S16(DP(u8, b), 0x5A) < 2) return;
    e = LK_U32(b, 0x44);
    a = (u8)PPC_FCTIWZ(PPC_FMULS(lbl_8027B0C8.v, LK_F32(b, 0x70)));
    y0 = LK_F32(e, 0x2C);
    w = LK_F32(b, 0x60);
    l = LK_U32(b, 0x54);
    nx = LK_U32(l, 0x8);
    GXBegin(0x98, 0, (u16)(((u32)(S16(DP(u8, b), 0x5A) - 1) << 1) + 2));
    hw = PPC_FMULS(lbl_8027B0CC.v, w);
    nhw = PPC_FMULS(lbl_8027B0CC.v, -w);
    for (i = 0; i < S16(DP(u8, b), 0x5A) - 1; i++) {
        u32 pa = LK_U32(l, 0x0), pb = LK_U32(nx, 0x0);

        bolt_frame(pa, pb, v, d, tn, m);
        bolt_edges(pa, m, hw, nhw, ea, tn);
        if (!(par & 1)) bolt_texu(e, d, w, &s, &u);
        par++;
        bolt_vtx(ea[0].v, y0, ea[2].v, a, s, lbl_8027B0D0.v);
        bolt_vtx(tn[0].v, y0, tn[2].v, a, s, lbl_8027B0D4.v);
        bolt_texswap(&s, &u);
        l = nx;
        nx = LK_U32(nx, 0x8);
    }
    w = LK_F32(b, 0x60);
    bolt_edges(LK_U32(l, 0x0), m, PPC_FMULS(lbl_8027B0CC.v, w), PPC_FMULS(lbl_8027B0CC.v, -w), ea, tn);
    bolt_vtx(ea[0].v, y0, ea[2].v, a, s, lbl_8027B0D0.v);
    bolt_vtx(tn[0].v, y0, tn[2].v, a, s, lbl_8027B0D4.v);
}

void fn_801488D0(void* bp, void* vp) {
    u32 b = GADDR(bp), e, l, nx;
    const gf32* v = (const gf32*)vp;
    gf32 d[3], tn[3] = {{0}, {0}, {0}}, ea[3], m[3] = {{0}, {0}, {0}};   /* sp+0x8, +0x14, +0x20 y +0x2C */
    f32 w, wi, s = 0.0f, u = 0.0f;
    u8 a;
    s32 i, par = 0;

    if (S16(DP(u8, b), 0x5A) < 2) return;
    e = LK_U32(b, 0x44);
    a = (u8)PPC_FCTIWZ(PPC_FMULS(lbl_8027B0C8.v, LK_F32(b, 0x70)));
    w = LK_F32(b, 0x60);
    l = LK_U32(b, 0x54);
    nx = LK_U32(l, 0x8);
    GXBegin(0x98, 0, (u16)(((u32)(S16(DP(u8, b), 0x5A) - 1) << 1) + 2));
    for (i = 0; i < S16(DP(u8, b), 0x5A) - 1; i++) {
        u32 pa = LK_U32(l, 0x0), pb = LK_U32(nx, 0x0);

        bolt_frame(pa, pb, v, d, tn, m);
        wi = LK_F32(b, 0x60);
        bolt_edges(pa, m, PPC_FMULS(lbl_8027B0CC.v, wi), PPC_FMULS(lbl_8027B0CC.v, -wi), ea, tn);
        if (!(par & 1)) bolt_texu(e, d, w, &s, &u);
        par++;
        bolt_vtx(ea[0].v, ea[1].v, ea[2].v, a, s, lbl_8027B0D0.v);
        bolt_vtx(tn[0].v, tn[1].v, tn[2].v, a, s, lbl_8027B0D4.v);
        bolt_texswap(&s, &u);
        l = nx;
        nx = LK_U32(nx, 0x8);
    }
    wi = LK_F32(b, 0x60);
    bolt_edges(LK_U32(l, 0x0), m, PPC_FMULS(lbl_8027B0CC.v, wi), PPC_FMULS(lbl_8027B0CC.v, -wi), ea, tn);
    bolt_vtx(ea[0].v, ea[1].v, ea[2].v, 0, s, lbl_8027B0D0.v);
    bolt_vtx(tn[0].v, tn[1].v, tn[2].v, 0, s, lbl_8027B0D4.v);
}

void fn_80148CF4(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));
    u8* cobj = (u8*)HSD_CObjGetCurrent();
    u32 f = W32(t, 0x40), l, o;
    gf32 v[3];   /* sp+0x8 */

    (void)pass;
    if ((f & 0x02000000) && W32(t, 0x54) != 0) {
        u8* c = DP(u8, W32(t, 0x54));

        if (W32(c, 0x130) & 0x80002) return;
        if (W32(c, 0x148) & 0x400) return;
        if (!(W32(c, 0x0) & 1)) return;
        if (S32(c, 0x868) > 0) return;
    }
    fn_80147F94(f, 2);
    fn_800E592C(DP(void, LK_U32(W32(t, 0x48) + (W32(t, 0x4C) << 2), 0x4)), S32(t, 0x50), S32(t, 0x50), 0, 1);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    if (W32(t, 0x40) & 0x00800000) {
        v[0].v = lbl_8027B0D0.v;
        v[1].v = lbl_8027B0D4.v;
        v[2].v = lbl_8027B0D0.v;
        for (l = W32(t, 0xC); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) fn_8014849C(DP(void, o), (void*)v);
    } else {
        u32 eye = W32(cobj, 0x24), itr = W32(cobj, 0x28);
        f32 mag;

        v[0].v = PPC_FSUBS(LK_F32(eye, 0xC), LK_F32(itr, 0xC));
        v[1].v = PPC_FSUBS(LK_F32(eye, 0x10), LK_F32(itr, 0x10));
        v[2].v = PPC_FSUBS(LK_F32(eye, 0x14), LK_F32(itr, 0x14));
        mag = PSVECMag((const void*)v);
        if (!(lbl_8027B0D0.v == mag)) {
            f32 q = PPC_FDIVS(lbl_8027B0D4.v, mag);

            v[0].v = PPC_FMULS(v[0].v, q);
            v[1].v = PPC_FMULS(v[1].v, q);
            v[2].v = PPC_FMULS(v[2].v, q);
        }
        for (l = W32(t, 0xC); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) fn_801488D0(DP(void, o), (void*)v);
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* RKO (15/10/26 15:19) — T5.65: el dibujo del efecto de fn_8014AAB0 (fn_8014A394, gx_link 0x19) con sus discos
 * (fn_80149CC0 con la copia de pantalla y fn_8014A0BC sin ella), desde el asm (fn_8014A394 era un stub).
 * fn_8014A394 (GObj, pase; el pase no se mira): T = GObj +0x2C; nada si T+0x4 = 0 o sin el bit 0x8 de lbl_802233A8+0x4
 * (MenuCursor: flags de depuración). Con el flag 0x00400000 y personaje (T+0x18), tampoco si tiene 0x80002 en +0x130,
 * no tiene el bit 0 de +0 o fn_800E42F0(personaje) ≠ 0. Estado de GX de los efectos (fn_80147F94 con T+0 y el modo 1)
 * y, con el flag 0x800, la copia de pantalla (fn_80085B2C(0xB), 320×240, RGBA8) en el mapa 0, VAT 0 = posición, color y
 * una coordenada, y un disco con textura por nodo (fn_80149CC0); sin él, VAT de posición y color y fn_8014A0BC. Nodos
 * desde T+0x14. Después, culling 2 y HSD_StateInvalidate(-1).
 * Disco del nodo N (T, N): matriz = la de N+0x18 o, con el flag 0x40000, la del hueco N+0x14 (con 0x80000, fn_80114B0C
 * con el +0x114 del personaje y el modelo T+0x20; si no, fn_80114AE4 del modelo; si sale NULL, la de N+0x18, y si no,
 * se guarda en N+0x18); centro c = matriz · N+0x20. Abanico (0xA0, T+0x24 + 2 vértices): el centro con el color T+0x30
 * (alfa fctiwz(T+0x33 · T+0x44)) y, para i = 0..n (n = T+0x24, cmplw), el borde (ángulo fctiwz(182.04·(360/n · i)),
 * vector (0.5·cos·N+0x2C, 0.5·sin·N+0x30, 0) girado por la inversa de la vista y sumado a c) con el color T+0x34 (alfa
 * T+0x37 · T+0x44). Con textura: coordenada del centro = su proyección / 640×480 (s0, t0) y la del borde = (2 −
 * T+0x28)·(s − s0) + s0 y (2 − T+0x2C)·(t − t0) + t0. Antes de cada PSMTXMultVecSR el asm deja en la salida (cos, sin,
 * 0): se reproduce. */
extern u8 lbl_802233A8[];          /* MenuCursor: +0x4 flags de depuración (0x8: dibujar estos efectos) */
extern const gf32 lbl_8027B0F8;    /* 640.0 */
extern const gf32 lbl_8027B0FC;    /* 480.0 */
extern const gf32 lbl_8027B100;    /* 360.0 */
extern const gf32 lbl_8027B104;    /* 182.044449 */
extern const gf32 lbl_8027B10C;    /* 0.5 */
extern const gf32 lbl_8027B110;    /* 2.0 */
void fn_80149CC0(void* tp, void* np);
void fn_8014A0BC(void* tp, void* np);

/* seno y coseno de la tabla: índice (a + 2) >> 2 con signo, rlwinm 2,16,29 */
#define GL_SIN(tb, a) (DP(gf32, (tb) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))->v)
#define GL_COS(tb, a) (DP(gf32, (tb) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))->v)

/* matriz del nodo (ver arriba) */
static u32 glow_mtx(u8* t, u32 nd) {
    u32 f = W32(t, 0x0), mt;

    if (!(f & 0x40000)) return LK_U32(nd, 0x18);
    if (f & 0x80000) {
        u32 q = W32(DP(u8, W32(t, 0x18)), 0x114);

        mt = GADDR(fn_80114B0C(DP(void, q), DP(void, W32(t, 0x20)), LK_S32(nd, 0x14), -1));
    } else {
        mt = GADDR(fn_80114AE4(DP(void, W32(t, 0x20)), LK_S32(nd, 0x14)));
    }
    if (mt == 0) return LK_U32(nd, 0x18);
    LK_U32(nd, 0x18) = mt;
    return mt;
}

/* color de 3 bytes y alfa fctiwz(T[ca + 3] · T+0x44) */
static void glow_color(u8* t, u32 ca) {
    bolt_fifo_u8(t[ca]);
    bolt_fifo_u8(t[ca + 1]);
    bolt_fifo_u8(t[ca + 2]);
    bolt_fifo_u8((u8)PPC_FCTIWZ(PPC_FMULS((f32)t[ca + 3], F32(t, 0x44))));
}

/* borde i: (0.5·cos·N+0x2C, 0.5·sin·N+0x30, 0) girado por inv y sumado a c, en o */
static void glow_edge(u32 nd, const gf32* inv, const gf32* c, f32 step, u32 i, gf32* o) {
    gf32 v[3];
    s32 ang = PPC_FCTIWZ(PPC_FMULS(lbl_8027B104.v, PPC_FMULS(step, (f32)(s32)i)));
    u32 tb = lbl_8027703C.v;
    f32 sn = GL_SIN(tb, ang), cs = GL_COS(tb, ang);

    o[0].v = cs;
    o[1].v = sn;
    ((gu32*)o)[2].v = ((const gu32*)&lbl_8027B108)->v;   /* lfs/stfs: bits */
    v[1].v = PPC_FMULS(lbl_8027B10C.v, PPC_FMULS(sn, LK_F32(nd, 0x30)));
    v[0].v = PPC_FMULS(lbl_8027B10C.v, PPC_FMULS(cs, LK_F32(nd, 0x2C)));
    ((gu32*)v)[2].v = ((const gu32*)&lbl_8027B108)->v;
    PSMTXMultVecSR((const f32*)(const void*)inv, (void*)v, (void*)o);
    o[0].v = PPC_FADDS(o[0].v, c[0].v);
    o[1].v = PPC_FADDS(o[1].v, c[1].v);
    o[2].v = PPC_FADDS(o[2].v, c[2].v);
}

void fn_80149CC0(void* tp, void* np) {
    u8* t = (u8*)tp;
    u32 nd = GADDR(np), i;
    gf32 mtx[12], pm[7], vp[6], inv[12], c[3], o[3], sx, sy, sz;   /* sp+0xE8, +0xA8, +0x68, +0x38, +0x2C, +0x20 */
    f32 s0, t0, step;

    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])(void*)mtx);
    GXGetProjectionv((f32*)(void*)pm);
    GXGetViewportv((f32*)(void*)vp);
    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(HSD_CObjGetCurrent()), (f32*)(void*)inv);
    PSMTXMultVec(DP(f32, glow_mtx(t, nd)), DP(void, nd + 0x20), (void*)c);
    GXProject(c[0].v, c[1].v, c[2].v, (const void*)mtx, (const f32*)(void*)pm, (const f32*)(void*)vp,
              (f32*)(void*)&sx, (f32*)(void*)&sy, (f32*)(void*)&sz);
    s0 = PPC_FDIVS(sx.v, lbl_8027B0F8.v);
    t0 = PPC_FDIVS(sy.v, lbl_8027B0FC.v);
    GXBegin(0xA0, 0, (u16)(W32(t, 0x24) + 2));
    bolt_fifo_f32(c[0].v);
    bolt_fifo_f32(c[1].v);
    bolt_fifo_f32(c[2].v);
    glow_color(t, 0x30);
    bolt_fifo_f32(s0);
    bolt_fifo_f32(t0);
    step = PPC_FDIVS(lbl_8027B100.v, (f32)W32(t, 0x24));
    for (i = 0; i < W32(t, 0x24) + 1; i++) {
        f32 s, q;

        glow_edge(nd, inv, c, step, i, o);
        bolt_fifo_f32(o[0].v);
        bolt_fifo_f32(o[1].v);
        bolt_fifo_f32(o[2].v);
        glow_color(t, 0x34);
        GXProject(o[0].v, o[1].v, o[2].v, (const void*)mtx, (const f32*)(void*)pm, (const f32*)(void*)vp,
                  (f32*)(void*)&sx, (f32*)(void*)&sy, (f32*)(void*)&sz);
        s = PPC_FDIVS(sx.v, lbl_8027B0F8.v);
        q = PPC_FDIVS(sy.v, lbl_8027B0FC.v);
        o[0].v = s;
        o[1].v = q;
        bolt_fifo_f32(PPC_FMADDS(PPC_FSUBS(lbl_8027B110.v, F32(t, 0x28)), PPC_FSUBS(s, s0), s0));
        bolt_fifo_f32(PPC_FMADDS(PPC_FSUBS(lbl_8027B110.v, F32(t, 0x2C)), PPC_FSUBS(q, t0), t0));
    }
}

void fn_8014A0BC(void* tp, void* np) {
    u8* t = (u8*)tp;
    u32 nd = GADDR(np), i;
    gf32 inv[12], c[3], o[3];   /* sp+0x2C, +0x20 y +0x14 */
    f32 step;

    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(HSD_CObjGetCurrent()), (f32*)(void*)inv);
    PSMTXMultVec(DP(f32, glow_mtx(t, nd)), DP(void, nd + 0x20), (void*)c);
    GXBegin(0xA0, 0, (u16)(W32(t, 0x24) + 2));
    bolt_fifo_f32(c[0].v);
    bolt_fifo_f32(c[1].v);
    bolt_fifo_f32(c[2].v);
    glow_color(t, 0x30);
    step = PPC_FDIVS(lbl_8027B100.v, (f32)W32(t, 0x24));
    for (i = 0; i < W32(t, 0x24) + 1; i++) {
        glow_edge(nd, inv, c, step, i, o);
        bolt_fifo_f32(o[0].v);
        bolt_fifo_f32(o[1].v);
        bolt_fifo_f32(o[2].v);
        glow_color(t, 0x34);
    }
}

void fn_8014A394(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));
    u32 l, o;

    (void)pass;
    if (S32(t, 0x4) == 0) return;
    if (!(W32(lbl_802233A8, 0x4) & 0x8)) return;
    if ((W32(t, 0x0) & 0x00400000) && W32(t, 0x18) != 0) {
        u8* c = DP(u8, W32(t, 0x18));

        if (W32(c, 0x130) & 0x80002) return;
        if (!(W32(c, 0x0) & 1)) return;
        if (fn_800E42F0(c) != 0) return;
    }
    fn_80147F94(W32(t, 0x0), 1);
    if (W32(t, 0x0) & 0x800) {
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
        for (l = W32(t, 0x14); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) fn_80149CC0(t, DP(void, o));
    } else {
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        for (l = W32(t, 0x14); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) fn_8014A0BC(t, DP(void, o));
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}
#undef GL_SIN
#undef GL_COS

/* RKO (15/10/26 20:00) — T5.66: el efecto de fn_8014C994 (lo crea fn_800E7408 de code_800e657c.c, efectos en cadena del
 * personaje), desde el asm: el creador fn_8014C994, su preparación fn_8014C0F8, la tarea fn_8014C3EC con el paso por nodo
 * fn_8014BA0C y el largo de tramo fn_8014C044, y el liberador fn_8014C924. El dibujo fn_8014B834 (con fn_8014AC2C, 3 KB
 * de vértices) sigue en stub: sin él no se ve, pero el estado avanza igual.
 *  - T (0x98 B del pool lbl_80277370; tarea de prioridad 0x10): +0x4 centinela de los nodos {dueño 1, +0x8, +0xC; se
 *    recorre desde +0xC por el +0x8 de cada enlace}, +0x10 flags, +0x14 estado (0, 1, 2, 0xF0, 0xF1), +0x18 GObj (0x8000,
 *    p_link 0x1E, dibujo fn_8014B834 en gx_link 0x19, prioridad 0xFF; T como datos con el liberador fn_8014C924), +0x1C
 *    personaje c, +0x20 c+0x4 + 0x3E8 (0 sin personaje), +0x24 modelo (sin él, c+0x110), +0x28..+0x30 y +0x6C..+0x7C, +0x8C
 *    y +0x90/+0x94 los pone el llamador, +0x34 bloque de F_LoadMalloc, +0x38 lista {nº de huecos, huecos ≥ 0, final < 0},
 *    +0x3C tabla de escalas por hueco, +0x58 matrices de los huecos, +0x5C sus escalas, +0x60 caché de largos de tramo
 *    (0 = sin calcular; se borra cada frame), +0x64 (s16) nº de huecos (luego, los encontrados), +0x66 (s16) nº de nodos,
 *    +0x68 (s16) largo del historial de cada nodo y +0x6A su mitad, +0x6C velocidad, +0x74 paso, +0x78 desvío, +0x80 fase
 *    (+= +0x84 cada frame), +0x88 = 16.0, +0x8C (s16) espera de reaparición y +0x8E su cuenta, +0x90 duración (−1), +0x94
 *    id de evento.
 *  - Nodo N (0x44 B del pool lbl_80277338; el dato empieza en +4 del bloque y su enlace en N+4): +0x0 (u16) flags (bit 0
 *    muerto, bit 1 tope), +0x2 (u16) estado (0 → 1 avanzando, 0xEF → 0xF0 desvaneciéndose → 0xF1 muerto), +0x10 T, +0x14
 *    velocidad, +0x18 avance dentro del tramo +0x1C, +0x20/+0x24/+0x28 historiales de floats (largo, ángulo, escala) y
 *    +0x38 de s16 (tramo), +0x2C acumulado, +0x30 alfa y +0x34 su paso, +0x3C (s16) largo del historial, +0x3E usados,
 *    +0x40 posición en el anillo.
 * El bloque que reserva fn_8014C0F8 (+0x34) lo libera fn_8014C924 (SLIB_M_Free si no es 0), con los nodos (al pool) y la
 * tarea. Si no sale ningún nodo, fn_8014C994 libera la tarea y deja vivo el GObj con ella como datos (también en el asm). */
extern gu32 lbl_80277338;          /* pool de nodos de fn_8014C994 (0x44 B) */
extern gu32 lbl_80277370;          /* pool de tareas de fn_8014C994 (0x98 B) */
extern u8 lbl_80222BA8[];          /* pool de F_LoadMalloc */
extern u8 lbl_8021254C[];          /* .data: escala por personaje (f32, índice c+0x1C) */
extern const gf32 lbl_8027B138;    /* 0.5 */
extern const gf32 lbl_8027B13C;    /* 1.0 */
extern const gf32 lbl_8027B144;    /* 0.0 */
extern const gf32 lbl_8027B158;    /* 65536.0 */
extern const gf32 lbl_8027B15C;    /* 0.01 */
extern const gf64 lbl_8027B160;    /* 1.0 */
extern const gf64 lbl_8027B168;    /* 0.6 */
extern const gf64 lbl_8027B170;    /* 80.0 */
extern const gf32 lbl_8027B178;    /* 360.0 */
extern const gf64 lbl_8027B180;    /* 0.1 */
extern const gf32 lbl_8027B188;    /* -180.0 */
extern const gf32 lbl_8027B18C;    /* 16.0 */

void* F_LoadMalloc(void* pool, u32 size);
void SLIB_M_Free__FUlPv(unsigned long pool, void* block);
void fn_8014B834(void* gobj, int pass);   /* dibujo (C desde T5.67, al final) */
void fn_8014BA0C(void* tp, void* np);
f32 fn_8014C044(void* tp, s32 i);
void fn_8014C0F8(void* tp);
s32 fn_8014C3EC(void* data, u32 msg);
void fn_8014C924(void* data);
void* fn_8014C994(void* chr, void* mdl, void* list, void* tbl, u32 first, u32 a, u32 b, u32 flags);

#define CN_U16(p, o)  (((gu16*)((u8*)(p) + (o)))->v)
#define CN_S16A(a)    (DP(gs16, (u32)(a))->v)
#define CN_U16A(a)    (DP(gu16, (u32)(a))->v)
#define CN_RAND()     ((f32)(s32)HSD_Rand())    /* xoris 0x8000 + 0x4330…: con signo */

/* fmul/fadd/fdiv en doble con el NaN de frA (Gekko) */
static f64 cn_dmul(f64 a, f64 c) { return ppcfp_nan2(a * c, a, c); }
static f64 cn_dadd(f64 a, f64 b) { return ppcfp_nan2(a + b, a, b); }
static f64 cn_ddiv(f64 a, f64 b) { return ppcfp_nan2(a / b, a, b); }

/* lo + (hi − lo)·azar/65536: lo y hi ya leídos; fsubs, fmuls, fdivs y fadds en ese orden */
static f32 cn_rand_range(f32 lo, f32 hi) {
    f32 r = CN_RAND();

    return PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(hi, lo), r), lbl_8027B158.v));
}

/* largo del tramo i (de la matriz i a la i+1; traslaciones +0xC/+0x1C/+0x2C): de la caché T+0x60 si no es 0.0 (fcmpu:
 * -0.0 también recalcula y NaN no); si no, PSVECMag de la diferencia, que se guarda */
f32 fn_8014C044(void* tp, s32 i) {
    u8* t = (u8*)tp;
    u32 off = (u32)i << 2;
    f32 v = LK_F32(W32(t, 0x60) + off, 0);

    if (lbl_8027B144.v == v) {
        u32 ms = W32(t, 0x58) + off;
        u32 a = LK_U32(ms, 0x0), b;
        gf32 d[3];
        f32 ax = LK_F32(a, 0xC), ay = LK_F32(a, 0x1C), az = LK_F32(a, 0x2C);

        b = LK_U32(ms, 0x4);
        d[0].v = PPC_FSUBS(LK_F32(b, 0xC), ax);
        d[1].v = PPC_FSUBS(LK_F32(b, 0x1C), ay);
        d[2].v = PPC_FSUBS(LK_F32(b, 0x2C), az);
        v = PSVECMag((const void*)d);
        LK_F32(W32(t, 0x60) + off, 0) = v;
    }
    return v;
}

/* reservar y repartir: bloque de 12·n + 16·nodos·largo B (n = T+0x64, s16; en 32 bits, como el asm) a 0 en +0x34; +0x58
 * matrices, +0x5C escalas y +0x60 caché (n palabras cada una, releyendo +0x64); a cada nodo, sus cuatro historiales
 * (largo releído de +0x68), alfa 1.0, +0x3C = largo, +0x3E = 1 y el primer ángulo: inicio al azar (360/nodos ·
 * azar/65536) y 360/nodos más por nodo. Sin modelo, el de c+0x110. Después, cada hueco de la lista (+0x38, desde la
 * segunda palabra hasta una negativa): matriz con fn_80114B0C (c+0x114, modelo, hueco, −1), o con fn_80114AE4 (modelo,
 * hueco) si sale NULL o con el flag 0x800000; las que salen se guardan con su escala: con 0x400000, 1.0·0.1·tabla[k]
 * (k = las ya guardadas, como el asm) en doble; si no, escala del personaje (lbl_8021254C[c+0x1C]) · tabla[hueco]. Al
 * final +0x64 = las guardadas. */
void fn_8014C0F8(void* tp) {
    u8* t = (u8*)tp;
    s32 n66 = S16(t, 0x66), n68 = S16(t, 0x68), n64 = S16(t, 0x64);
    u32 p = W32(t, 0x38), tb = W32(t, 0x3C);
    u32 r4 = (u32)n64 << 2, r5 = (u32)n68 * ((u32)n66 << 2);
    u32 size = r4 + (r4 + r4 + r5 + r5 + r5 + r5);
    u32 blk, cur, l, nd, id, k, cnt;
    f32 step, ang, sc;
    void* m;

    blk = GA_RAW(F_LoadMalloc(lbl_80222BA8, size));
    memset(DP(void, blk), 0, size);
    W32(t, 0x34) = blk;
    W32(t, 0x58) = blk;
    cur = blk + ((u32)S16(t, 0x64) << 2);
    W32(t, 0x5C) = cur;
    cur += (u32)S16(t, 0x64) << 2;
    W32(t, 0x60) = cur;
    cur += (u32)S16(t, 0x64) << 2;
    step = PPC_FDIVS(lbl_8027B178.v, (f32)(s32)S16(t, 0x66));
    ang = PPC_FDIVS(PPC_FMULS(step, CN_RAND()), lbl_8027B158.v);
    for (l = W32(t, 0xC); (nd = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) {
        u32 q;

        CN_U16(DP(u8, nd), 0x0) = 0;
        CN_U16(DP(u8, nd), 0x2) = 0;
        LK_U32(nd, 0x10) = GADDR(t);
        LK_U32(nd, 0x20) = cur;
        q = cur + ((u32)S16(t, 0x68) << 2);
        LK_U32(nd, 0x24) = q;
        q += (u32)S16(t, 0x68) << 2;
        LK_U32(nd, 0x28) = q;
        q += (u32)S16(t, 0x68) << 2;
        LK_U32(nd, 0x38) = q;
        cur = q + ((u32)S16(t, 0x68) << 2);
        LK_F32(nd, 0x30) = lbl_8027B13C.v;
        CN_U16(DP(u8, nd), 0x3C) = (u16)S16(t, 0x68);
        CN_U16(DP(u8, nd), 0x3E) = 1;
        LK_F32(LK_U32(nd, 0x24), 0x0) = ang;
        ang = PPC_FADDS(ang, step);
    }
    if (W32(t, 0x24) == 0) W32(t, 0x24) = W32(DP(u8, W32(t, 0x1C)), 0x110);
    if (W32(t, 0x10) & 0x400000) {
        sc = lbl_8027B13C.v;
    } else {
        sc = DP(gf32, GADDR(lbl_8021254C) + (W32(DP(u8, W32(t, 0x1C)), 0x1C) << 2))->v;
    }
    cnt = 0;
    k = 0;
    for (p += 4; (s32)(id = LK_U32(p, 0x0)) >= 0; p += 4) {
        u8* c = DP(u8, W32(t, 0x1C));

        m = fn_80114B0C(DP(void, W32(c, 0x114)), DP(void, W32(t, 0x24)), (s32)id, -1);
        if (m == NULL || (W32(t, 0x10) & 0x800000)) {
            m = fn_80114AE4(DP(void, W32(t, 0x24)), (s32)LK_U32(p, 0x0));
            if (m == NULL) continue;
        }
        LK_U32(W32(t, 0x58) + k, 0x0) = GA_RAW(m);
        if (!(W32(t, 0x10) & 0x400000)) {
            LK_F32(W32(t, 0x5C) + k, 0x0) = PPC_FMULS(sc, LK_F32(tb + (LK_U32(p, 0x0) << 2), 0x0));
        } else {
            f32 x = LK_F32(tb + k, 0x0);

            LK_F32(W32(t, 0x5C) + k, 0x0) = PPC_FRSP(cn_dmul(sc, cn_dmul(lbl_8027B180.v, x)));
        }
        cnt++;
        k += 4;
    }
    S16(t, 0x64) = (s16)cnt;
}

/* paso de un nodo (fn_8014C3EC, en los estados 1 y 2 de T, para los nodos vivos). Estado 0 → 1 y sigue:
 *  - con el flag 0x100000 (tramo fijo): largo entre las matrices 0 y 1 llevando T+0x40 y T+0x4C (PSMTXMultVec, resta y
 *    PSVECMag) en +0x18 y como paso; historial de largos a 0 y +0x40/+0x3E a 0, sin el bit 1;
 *  - si no, avance: lo que queda del tramo (largo − +0x18; 0 si no es mayor) y un paso (+0x14, o al azar entre su mitad
 *    y él sin el flag 0x80000); mientras el paso supere lo que queda, siguiente tramo (+0x1C + 1, +0x18 = 0); en el
 *    penúltimo (n − 2, cmplw) +0x18 = su largo y 0xEF. Si sigue en 1, +0x18 += lo que sobra.
 * Después, desde el acumulado +0x2C + el paso, se añaden al anillo +0x38/+0x20/+0x24/+0x28 entradas (paso T+0x74, o al
 * azar entre su mitad y él) hasta que el acumulado baje del paso: cada una busca el tramo donde cae (sin pasar de n − 2),
 * guarda el tramo, el largo dentro de él (≥ 0.01; si no, 0.01 y la escala del tramo), la escala interpolada (fmadds) más
 * un desvío al azar ±T+0x78/2·…, y el ángulo: el de la entrada anterior + un giro (con 0x80000, T+0x88·(1 + 1/escala)·
 * (0.6 + paso)/0.6 en doble; si no, ±(1 + 80/escala) al azar). Con 0x100000 el bucle acaba al marcar el bit 1 (cuando el
 * acumulado baja del paso, que pasa a ser él). +0x2C = el acumulado. 0xEF → 0xF0 con paso del alfa = +0x30 / T+0x6A;
 * 0xF0: alfa −= paso y, si queda < 0 (fcmpo + bge: NaN no), 0xF1 y muerto; 0xF1: muerto. Las comparaciones de floats
 * siguen los fcmpo del asm (con NaN, falsas). */
void fn_8014BA0C(void* tp, void* np) {
    u8* t = (u8*)tp;
    u8* nd = (u8*)np;
    f32 f26, f27, f28, f29, f30, f31;
    s32 r29, r30, r31;

    switch (CN_U16(nd, 0x2)) {
    case 0:
        CN_U16(nd, 0x2) = 1;
        break;
    case 1:
        break;
    case 0xEF:
        CN_U16(nd, 0x2) = 0xF0;
        F32(nd, 0x34) = PPC_FDIVS(F32(nd, 0x30), (f32)(s32)S16(t, 0x6A));
        /* fallthrough */
    case 0xF0:
        F32(nd, 0x30) = PPC_FSUBS(F32(nd, 0x30), F32(nd, 0x34));
        if (F32(nd, 0x30) < lbl_8027B144.v) {
            CN_U16(nd, 0x2) = 0xF1;
            CN_U16(nd, 0x0) = 1;
        }
        return;
    case 0xF1:
        CN_U16(nd, 0x0) = 1;
        return;
    default:
        return;
    }
    if (W32(t, 0x10) & 0x100000) {
        gf32 a[3], b[3];   /* sp+0x14 y sp+0x8 */

        PSMTXMultVec(DP(f32, LK_U32(W32(t, 0x58), 0x0)), t + 0x40, (void*)a);
        PSMTXMultVec(DP(f32, LK_U32(W32(t, 0x58), 0x4)), t + 0x4C, (void*)b);
        a[0].v = PPC_FSUBS(b[0].v, a[0].v);
        a[1].v = PPC_FSUBS(b[1].v, a[1].v);
        a[2].v = PPC_FSUBS(b[2].v, a[2].v);
        f29 = PSVECMag((const void*)a);
        F32(nd, 0x18) = f29;
        memset(DP(void, W32(nd, 0x20)), 0, (u32)S16(t, 0x68) << 2);
        CN_U16(nd, 0x40) = 0;
        CN_U16(nd, 0x3E) = 0;
        CN_U16(nd, 0x0) = CN_U16(nd, 0x0) & ~2u;
    } else {
        f32 f1 = fn_8014C044(t, (s32)W32(nd, 0x1C)), f0 = F32(nd, 0x18);

        if (f1 > f0) {
            f26 = PPC_FSUBS(f1, f0);
        } else {
            f26 = lbl_8027B144.v;
        }
        if (W32(t, 0x10) & 0x80000) {
            f0 = F32(nd, 0x14);
        } else {
            f32 v = F32(nd, 0x14), h = PPC_FMULS(lbl_8027B138.v, v);

            f0 = cn_rand_range(h, v);
        }
        f27 = f0;
        f28 = lbl_8027B144.v;
        f29 = f0;
        while (f27 > f26) {
            if (W32(nd, 0x1C) == (u32)(S16(t, 0x64) - 2)) {
                F32(nd, 0x18) = fn_8014C044(t, (s32)W32(nd, 0x1C));
                CN_U16(nd, 0x2) = 0xEF;
                break;
            }
            F32(nd, 0x18) = f28;
            f27 = PPC_FSUBS(f27, f26);
            W32(nd, 0x1C) = W32(nd, 0x1C) + 1;
            f26 = fn_8014C044(t, (s32)W32(nd, 0x1C));
        }
        if (CN_U16(nd, 0x2) == 1) F32(nd, 0x18) = PPC_FADDS(F32(nd, 0x18), f27);
    }
    {
        f32 f0 = F32(nd, 0x2C);

        r30 = S16(nd, 0x40);
        f28 = PPC_FADDS(f29, f0);
    }
    if (W32(t, 0x10) & 0x80000) {
        f29 = F32(t, 0x74);
    } else {
        f32 v = F32(t, 0x74), h = PPC_FMULS(v, lbl_8027B138.v);

        f29 = cn_rand_range(h, v);
    }
    f30 = f29;
    f31 = lbl_8027B15C.v;
    while (f28 >= f29) {
        f32 f1;
        u32 o30, o31;

        r29 = CN_S16A(W32(nd, 0x38) + ((u32)r30 << 1));
        f26 = LK_F32(W32(nd, 0x20) + ((u32)r30 << 2), 0x0);
        f1 = fn_8014C044(t, r29);
        f27 = PPC_FADDS(f26, f29);
        f26 = f1;
        if (f27 > f26) {
            for (;;) {
                s32 lim = S16(t, 0x64) - 2;

                r29++;
                f30 = f26;
                if (r29 > lim) {
                    f29 = f28;
                    r29 = lim;
                    f30 = PPC_FSUBS(f27, f26);
                    break;
                }
                f26 = PPC_FADDS(f26, fn_8014C044(t, r29));
                if (!(f27 > f26)) break;
            }
            f30 = PPC_FSUBS(f27, f30);
        } else {
            f30 = f27;
        }
        r31 = r30;
        if (S16(nd, 0x3E) < S16(nd, 0x3C)) S16(nd, 0x3E) = (s16)(S16(nd, 0x3E) + 1);
        S16(nd, 0x40) = (s16)PPC_MODW(S16(nd, 0x40) + 1, S16(nd, 0x3C));
        r30 = S16(nd, 0x40);
        CN_S16A(W32(nd, 0x38) + ((u32)r30 << 1)) = (s16)r29;
        o30 = (u32)r30 << 2;
        o31 = (u32)r31 << 2;
        f1 = fn_8014C044(t, r29);
        if (f1 < f31) {
            LK_F32(W32(nd, 0x20) + o30, 0x0) = f31;
            LK_U32(W32(nd, 0x28) + o30, 0x0) = LK_U32(W32(t, 0x5C) + ((u32)r29 << 2), 0x0);
        } else {
            u32 sp;
            f32 f0, q;

            LK_F32(W32(nd, 0x20) + o30, 0x0) = f30;
            f0 = LK_F32(W32(nd, 0x20) + o30, 0x0);
            sp = W32(t, 0x5C) + ((u32)r29 << 2);
            q = PPC_FDIVS(f0, f1);
            LK_F32(W32(nd, 0x28) + o30, 0x0) =
                PPC_FMADDS(q, PPC_FSUBS(LK_F32(sp, 0x4), LK_F32(sp, 0x0)), LK_F32(sp, 0x0));
        }
        if (W32(t, 0x10) & 0x80000) {
            f32 j = F32(t, 0x78), h = PPC_FMULS(lbl_8027B138.v, j), w, r, s, a;
            f64 k;

            r = CN_RAND();
            w = PPC_FADDS(j, h);
            k = cn_ddiv(cn_dadd(lbl_8027B168.v, f29), lbl_8027B168.v);
            s = LK_F32(W32(nd, 0x28) + o30, 0x0);
            LK_F32(W32(nd, 0x28) + o30, 0x0) =
                PPC_FADDS(s, PPC_FADDS(-h, PPC_FDIVS(PPC_FMULS(w, r), lbl_8027B158.v)));
            s = LK_F32(W32(nd, 0x28) + o30, 0x0);
            a = PPC_FRSP(cn_dmul(F32(t, 0x88), cn_dadd(lbl_8027B160.v, cn_ddiv(lbl_8027B160.v, s))));
            a = PPC_FRSP(cn_dmul(a, k));
            {
                u32 an = W32(nd, 0x24);

                LK_F32(an + o30, 0x0) = PPC_FADDS(a, LK_F32(an + o31, 0x0));
            }
        } else {
            f32 j = F32(t, 0x78), h = PPC_FMULS(lbl_8027B138.v, j), w, r, s, g;
            u32 an;

            r = CN_RAND();
            w = PPC_FADDS(j, h);
            s = LK_F32(W32(nd, 0x28) + o30, 0x0);
            LK_F32(W32(nd, 0x28) + o30, 0x0) =
                PPC_FADDS(s, PPC_FADDS(-h, PPC_FDIVS(PPC_FMULS(w, r), lbl_8027B158.v)));
            an = W32(nd, 0x24);
            s = LK_F32(W32(nd, 0x28) + o30, 0x0);
            g = PPC_FRSP(cn_dadd(lbl_8027B160.v, cn_ddiv(lbl_8027B170.v, s)));
            r = CN_RAND();
            LK_F32(an + o30, 0x0) = PPC_FADDS(LK_F32(an + o31, 0x0),
                                              PPC_FADDS(-g, PPC_FDIVS(PPC_FMULS(PPC_FADDS(g, g), r),
                                                                      lbl_8027B158.v)));
        }
        f28 = PPC_FSUBS(f28, f29);
        if (W32(t, 0x10) & 0x100000) {
            u16 h = CN_U16(nd, 0x0);

            if (h & 2) break;
            if (f28 < f29) {
                CN_U16(nd, 0x0) = (u16)(h | 2);
                f29 = f28;
            }
        }
    }
    F32(nd, 0x2C) = f28;
}

/* tarea de fn_8014C994. Mensajes: bit 0 → 0xF1 y 1; 0x800: sin el flag 0x200 y con el evento 0x3E9, 0xF1 (recibido, 1);
 * si no y fuera de 0xF1, si va a este personaje (GameState +0x54 = T+0x20) con este id (+0x58 = T+0x94, cmplw): con el
 * flag 0x10000, estado 2; sin él, cada nodo vivo con estado < 0xEF pasa a 0xEF; recibido y 1. Otros → 0. Sin mensaje:
 * fuera de 0xF1, fn_80148434 (c, T+0x10) da 1 → 2 y 2 → 0xF1; en 1..2, con el flag 0x40000 y el modelo T+0x24 ≠
 * c+0x110, 0xF0. Estados: 0 → velocidad de cada nodo al azar entre T+0x6C/2 y T+0x6C (con 0x10000, muertos todos: salen
 * por reaparición) y 1; 1 → en pausa (fn_80148418) nada; caché de largos a 0; con 0x10000, cada T+0x8C frames reaparece
 * el primer nodo muerto (a 0 y ángulo al azar en ±180); fase += paso; fn_8014BA0C de los vivos; sin 0x10000, ninguno vivo
 * → 0xF0; con él, la duración +0x90 (si no es 0) baja y al llegar a 0 → 2. Si cambia de 1, en el mismo frame hace lo de
 * 2: en pausa nada; caché a 0, fase, fn_8014BA0C de los vivos y, sin ninguno, 0xF0; si no sigue en 2, 0xF1 y borrar el
 * GObj (el liberador libera T). 0xF0 → 0xF1 y borrar; 0xF1 → borrar. Devuelve 0 (también tras borrar, como el asm). */
s32 fn_8014C3EC(void* data, u32 msg) {
    u8* t = (u8*)data;
    u32 l, o;
    s32 n;

    if (msg != 0) {
        if (msg & 1) {
            S32(t, 0x14) = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            u32 f = W32(t, 0x10);

            if (!(f & 0x200) && S32(lbl_8022342C, 0x58) == 0x3E9) {
                S32(t, 0x14) = 0xF1;
                TskReciveMsg();
                return 1;
            }
            if (S32(t, 0x14) != 0xF1 && S32(lbl_8022342C, 0x54) == S32(t, 0x20) &&
                W32(lbl_8022342C, 0x58) == W32(t, 0x94)) {
                if (f & 0x10000) {
                    S32(t, 0x14) = 2;
                } else {
                    for (l = W32(t, 0xC); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) {
                        if (!(CN_U16A(o) & 1) && CN_U16A(o + 2) < 0xEF) CN_U16A(o + 2) = 0xEF;
                    }
                }
                TskReciveMsg();
                return 1;
            }
        }
        return 0;
    }
    if (S32(t, 0x14) != 0xF1) {
        s32 r = fn_80148434(DP(void, W32(t, 0x1C)), t + 0x10);

        if (r == 1) S32(t, 0x14) = 2;
        if (r == 2) S32(t, 0x14) = 0xF1;
    }
    if (S32(t, 0x14) < 3 && S32(t, 0x14) >= 1) {
        if ((W32(t, 0x10) & 0x40000) && W32(t, 0x24) != W32(DP(u8, W32(t, 0x1C)), 0x110)) S32(t, 0x14) = 0xF0;
    }
    switch (S32(t, 0x14)) {
    case 0:
        for (l = W32(t, 0xC); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) {
            u8* nd = DP(u8, o);
            f32 v, h;

            if (W32(t, 0x10) & 0x10000) CN_U16(nd, 0x0) = (u16)(CN_U16(nd, 0x0) | 1);
            v = F32(t, 0x6C);
            h = PPC_FMULS(v, lbl_8027B138.v);
            F32(nd, 0x14) = cn_rand_range(h, v);
        }
        S32(t, 0x14) = 1;
        return 0;
    case 1:
        if (fn_80148418() != 0) return 0;
        memset(DP(void, W32(t, 0x60)), 0, (u32)S16(t, 0x64) << 2);
        if (W32(t, 0x10) & 0x10000) {
            s16 c = (s16)(S16(t, 0x8E) + 1);

            S16(t, 0x8E) = c;
            if (c > S16(t, 0x8C)) {
                for (l = W32(t, 0xC); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) {
                    u8* nd = DP(u8, o);
                    f32 v, h;

                    if (!(CN_U16(nd, 0x0) & 1)) continue;
                    S16(t, 0x8E) = 0;
                    CN_U16(nd, 0x0) = 0;
                    CN_U16(nd, 0x2) = 0;
                    v = F32(t, 0x6C);
                    h = PPC_FMULS(v, lbl_8027B138.v);
                    F32(nd, 0x14) = cn_rand_range(h, v);
                    F32(nd, 0x18) = lbl_8027B144.v;
                    W32(nd, 0x1C) = 0;
                    F32(nd, 0x2C) = lbl_8027B144.v;
                    F32(nd, 0x30) = lbl_8027B13C.v;
                    CN_U16(nd, 0x3E) = 1;
                    CN_U16(nd, 0x40) = 0;
                    CN_U16A(W32(nd, 0x38)) = 0;
                    LK_F32(W32(nd, 0x20), 0x0) = lbl_8027B144.v;
                    LK_F32(W32(nd, 0x28), 0x0) = lbl_8027B144.v;
                    {
                        f32 r = CN_RAND();

                        LK_F32(W32(nd, 0x24), 0x0) = PPC_FADDS(
                            lbl_8027B188.v, PPC_FDIVS(PPC_FMULS(lbl_8027B178.v, r), lbl_8027B158.v));
                    }
                    break;
                }
            }
        }
        F32(t, 0x80) = PPC_FADDS(F32(t, 0x80), F32(t, 0x84));
        n = 0;
        for (l = W32(t, 0xC); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) {
            if (!(CN_U16A(o) & 1)) {
                fn_8014BA0C(t, DP(void, o));
                n++;
            }
        }
        if (!(W32(t, 0x10) & 0x10000)) {
            if (n == 0) S32(t, 0x14) = 0xF0;
        } else {
            u32 d = W32(t, 0x90);

            if (d != 0) {
                W32(t, 0x90) = d - 1;
                if (W32(t, 0x90) == 0) S32(t, 0x14) = 2;
            }
        }
        if (S32(t, 0x14) == 1) return 0;
        /* lo de 2 en el mismo frame */
        /* fallthrough */
    case 2:
        if (fn_80148418() != 0) return 0;
        memset(DP(void, W32(t, 0x60)), 0, (u32)S16(t, 0x64) << 2);
        F32(t, 0x80) = PPC_FADDS(F32(t, 0x80), F32(t, 0x84));
        n = 0;
        for (l = W32(t, 0xC); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) {
            if (!(CN_U16A(o) & 1)) {
                fn_8014BA0C(t, DP(void, o));
                n++;
            }
        }
        if (n == 0) S32(t, 0x14) = 0xF0;
        if (S32(t, 0x14) == 2) return 0;
        /* fallthrough */
    case 0xF0:
        S32(t, 0x14) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x18)));
        return 0;
    default:
        return 0;
    }
}

/* liberador de los datos de usuario del GObj de fn_8014C994: cada nodo (desde +0xC hasta el centinela) a la cabeza de la
 * lista libre del pool de nodos (bloque = dueño − 4; el pool se relee en cada vuelta), el bloque de fn_8014C0F8 (+0x34,
 * si no es 0) y la tarea */
void fn_8014C924(void* data) {
    u32 l = W32(data, 0xC), o;

    while ((o = LK_U32(l, 0x0)) != 1) {
        u32 pool = lbl_80277338.v;

        LK_U32(o - 4, 0x0) = LK_U32(pool, 0x0);
        LK_U32(pool, 0x0) = o - 4;
        l = LK_U32(l, 0x8);
    }
    if (W32(data, 0x34) != 0) SLIB_M_Free__FUlPv(GADDR(lbl_80222BA8), DP(void, W32(data, 0x34)));
    TskFree(data);
}

/* crear el efecto: tarea T (fn_8014C3EC, prioridad 0x10) del pool lbl_80277370 (NULL si no queda), GObj 0x8000 (p_link
 * 0x1E) con el dibujo fn_8014B834 (gx_link 0x19, prioridad 0xFF) y T como datos con el liberador fn_8014C924; T a 0 con
 * la cabecera de arriba; hasta a nodos (cmpw) del pool de nodos, cada uno a 0 (0x44 B) y al final de la lista (+0x66 + 1;
 * se para al acabarse el pool). Sin nodos, TskFree(T) y NULL; si no, fn_8014C0F8 y devuelve T. */
void* fn_8014C994(void* chr, void* mdl, void* list, void* tbl, u32 first, u32 a, u32 b, u32 flags) {
    u8* t;
    HSD_GObj* g;
    s32 i;

    t = (u8*)fn_80014F24(0x10, GFNP(fn_8014C3EC), DP(void, lbl_80277370.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_8014B834), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_8014C924), t);
    memset(t, 0, 0x98);
    W32(t, 0x14) = 0;
    W32(t, 0x18) = GADDR(g);
    W32(t, 0x4) = 1;
    W32(t, 0x8) = GADDR(t) + 4;
    W32(t, 0xC) = GADDR(t) + 4;
    if (chr != NULL) {
        W32(t, 0x1C) = GADDR(chr);
        W32(t, 0x20) = W32(chr, 0x4) + 0x3E8;
    } else {
        W32(t, 0x1C) = 0;
        W32(t, 0x20) = 0;
    }
    W32(t, 0x10) = flags;
    W32(t, 0x38) = GADDR(list);
    W32(t, 0x3C) = GADDR(tbl);
    S16(t, 0x64) = (s16)first;
    S16(t, 0x68) = (s16)b;
    S16(t, 0x6A) = (s16)((s32)b / 2);
    S32(t, 0x90) = -1;
    F32(t, 0x88) = lbl_8027B18C.v;
    W32(t, 0x24) = GADDR(mdl);
    for (i = 0; i < (s32)a;) {
        u32 pool = lbl_80277338.v, blk = LK_U32(pool, 0x0), n, p;

        if (blk == 0) {
            n = 0;
        } else {
            n = blk + 4;
            LK_U32(pool, 0x0) = LK_U32(blk, 0x0);
        }
        if (n == 0) break;
        memset(DP(void, n), 0, 0x44);
        p = W32(t, 0x8);
        i++;
        LK_U32(LK_U32(p, 0x8), 0x4) = n + 4;
        LK_U32(n, 0x4) = n;
        LK_U32(n, 0x8) = p;
        LK_U32(n, 0xC) = LK_U32(p, 0x8);
        LK_U32(p, 0x8) = n + 4;
        S16(t, 0x66) = (s16)(S16(t, 0x66) + 1);
    }
    if (S16(t, 0x66) == 0) {
        TskFree(t);
        return NULL;
    }
    fn_8014C0F8(t);
    return t;
}

/* RKO (16/10/26 14:44) — T5.67: el dibujo del efecto de fn_8014C994 (fn_8014B834, gx_link 0x19; 2904 llamadas como stub
 * en la ejecución larga sin mando) y su cinta por nodo (fn_8014AC2C), desde el asm.
 * fn_8014B834 (GObj, pase; el pase no se mira): T = GObj +0x2C y la cámara actual (se pide siempre). Con personaje
 * (T+0x1C; aquí sin mirar flags), no dibuja si tiene 0x80002 en +0x130, 0x400 en +0x148, no tiene el bit 0 de +0 o
 * +0x868 > 0 (con signo). Estado de GX de los efectos (fn_80147F94 con T+0x10 y el modo 3), la textura (fn_800E592C:
 * entrada T+0x2C de la tabla T+0x28, punteros desde +4; imagen = paleta = T+0x30) y VAT 0 = posición f32 xyz, color
 * RGBA8 y una coordenada f32 st. Dirección de vista v = normal(ojo − interés) (WObj +0x24/+0x28 de la cámara, posición
 * en +0xC; con |v| = 0, fcmpu + beq, sin normalizar). Una cinta por nodo vivo (bit 0 de su +0 a 0; lista desde T+0xC).
 * Después, culling 2 y HSD_StateInvalidate(-1).
 * Cinta del nodo N (T, N, v), con al menos 2 entradas en su anillo (N+0x3E, lha): el anillo (N+0x38 tramo s16, N+0x20
 * largo dentro del tramo, N+0x24 ángulo, N+0x28 radio; N+0x3C su tamaño, N+0x40 la última) se recorre desde la más
 * vieja ((N+0x40 + 1) mod tamaño si está lleno; si no, 0; divw de Gekko). Marco del tramo s: a y b = traslaciones de
 * las matrices s y s+1 de T+0x58 (+0xC/+0x1C/+0x2C); con el flag 0x100000 (tramo fijo), el primero sale de las matrices
 * 0 y 1 llevando T+0x40 y T+0x4C (PSMTXMultVec); d = b − a con 0.00001 sumado a la y; t = normal(d); y = segunda columna
 * de la matriz s (+0x4/+0x14/+0x24); c = normal(t × y); M = identidad con las columnas (y, t, c). Cada entrada e: punto
 * p = a + t·largo + r·radio, con r = normal(M·fn_80110274(0x4000, fctiwz(182.04·(T+0x80 + ángulo)))) (si mide 0, el
 * vector sin girar). El marco se rehace solo cuando cambia el tramo. Tira (0x98, 2·n vértices): por cada par de
 * entradas, d = p_nueva − p_vieja, w = normal(normal(d) × v) (si |d| = 0 se usa r·radio; si |w| = 0, la w anterior, y en
 * la primera la pila sin escribir: ver RingStk) y los bordes p_vieja ± w·(T+0x70) con alfa fctiwz(255·T+0x7C·N+0x30·k/f)
 * (k/f entre 0 y 1, fcmpo: NaN pasa; f = (n − 1)/2 con el flag 0x200000, si no 1). Coordenada s: en los pares pares,
 * s = 0 y u = 0 + 0.65·0.65·|d|/(2·T+0x70) entre 0 y 0.65 (fcmpo: NaN pasa); tras cada par, la secuencia de restas y
 * sumas del asm (s ← u − s; u ← u − s; s ← s + u); t = 0 en un borde y 1 en el otro. El par final, con alfa 0 y la
 * última w: en la última p o, con el flag 0x100000, en b (el asm vuelve a pedir PSMTXMultVec de la matriz 1 con T+0x4C
 * pero lo escribe en a y dibuja con b: se reproduce). Sumas, productos y cocientes con el orden de frA del asm. */
void fn_8014AC2C(void* tp, void* np, void* vp);
void PSMTXIdentity(f32* m);
extern const gf32 lbl_8027B130;    /* 2.0 */
extern const gf32 lbl_8027B134;    /* 255.0 */
extern const gf32 lbl_8027B140;    /* 0.00001 */
extern const gf32 lbl_8027B148;    /* 182.04445 */
extern const gf32 lbl_8027B14C;    /* 0.65 */

/* o = a × b con los fmuls/fmsubs del asm (x = a.y·b.z − a.z·b.y, …) */
static void ring_cross(gf32* o, const gf32* a, const gf32* b) {
    f32 x = PPC_FMSUBS(a[1].v, b[2].v, PPC_FMULS(a[2].v, b[1].v));
    f32 y = PPC_FMSUBS(a[2].v, b[0].v, PPC_FMULS(a[0].v, b[2].v));
    f32 z = PPC_FMSUBS(a[0].v, b[1].v, PPC_FMULS(a[1].v, b[0].v));

    o[0].v = x;
    o[1].v = y;
    o[2].v = z;
}

/* o = v / |v| si |v| ≠ 0 (fcmpu: con NaN sí se divide); si no, o no se toca */
static void ring_norm(gf32* o, const gf32* v) {
    f32 mag = PSVECMag((const void*)v);

    if (!(lbl_8027B144.v == mag)) {
        f32 inv = PPC_FDIVS(lbl_8027B13C.v, mag);

        o[0].v = PPC_FMULS(v[0].v, inv);
        o[1].v = PPC_FMULS(v[1].v, inv);
        o[2].v = PPC_FMULS(v[2].v, inv);
    }
}

/* marco del tramo: t = normal(d) (d.y += 0.00001 antes), y = segunda columna de la matriz ms, c = normal(t × y) y M con
 * las columnas (y, t, c) (la traslación sigue a 0, de la identidad) */
static void ring_frame(gf32* m, gf32* tn, gf32* d, u32 ms) {
    gf32 y[3], c[3];

    d[1].v = PPC_FADDS(d[1].v, lbl_8027B140.v);
    ring_norm(tn, d);
    y[0].v = LK_F32(ms, 0x4);
    y[1].v = LK_F32(ms, 0x14);
    y[2].v = LK_F32(ms, 0x24);
    ring_cross(c, tn, y);
    ring_norm(c, c);
    m[0].v = y[0].v;
    m[4].v = y[1].v;
    m[8].v = y[2].v;
    m[1].v = tn[0].v;
    m[5].v = tn[1].v;
    m[9].v = tn[2].v;
    m[2].v = c[0].v;
    m[6].v = c[1].v;
    m[10].v = c[2].v;
}

/* a y b = traslaciones de las matrices s y s+1 de T+0x58; d = b − a */
static void ring_seg(u8* t, s32 s, gf32* a, gf32* b, gf32* d) {
    u32 ms = W32(t, 0x58) + ((u32)s << 2);
    u32 ma = LK_U32(ms, 0x0), mb = LK_U32(ms, 0x4);

    a[0].v = LK_F32(ma, 0xC);
    a[1].v = LK_F32(ma, 0x1C);
    a[2].v = LK_F32(ma, 0x2C);
    b[0].v = LK_F32(mb, 0xC);
    b[1].v = LK_F32(mb, 0x1C);
    b[2].v = LK_F32(mb, 0x2C);
    d[0].v = PPC_FSUBS(b[0].v, a[0].v);
    d[1].v = PPC_FSUBS(b[1].v, a[1].v);
    d[2].v = PPC_FSUBS(b[2].v, a[2].v);
}

/* r·radio de la entrada e: r = normal(M·fn_80110274(0x4000, ángulo)) o, si mide 0, el vector sin girar */
static void ring_radius(u8* t, u8* nd, const gf32* m, s32 e, gf32* rv) {
    gf32 rot[3], q[3];
    u32 off = (u32)e << 2;
    f32 r;

    fn_80110274((f32*)(void*)rot, 0x4000,
                PPC_FCTIWZ(PPC_FMULS(lbl_8027B148.v, PPC_FADDS(F32(t, 0x80), LK_F32(W32(nd, 0x24) + off, 0x0)))));
    PSMTXMultVecSR((const f32*)(const void*)m, (const void*)rot, (void*)q);
    ring_norm(rot, q);
    r = LK_F32(W32(nd, 0x28) + off, 0x0);
    rv[0].v = PPC_FMULS(rot[0].v, r);
    rv[1].v = PPC_FMULS(rot[1].v, r);
    rv[2].v = PPC_FMULS(rot[2].v, r);
}

/* p = (t·largo + r·radio) + a, con el largo de la entrada e */
static void ring_point(u8* nd, s32 e, const gf32* tn, const gf32* rv, const gf32* a, gf32* p) {
    f32 s = LK_F32(W32(nd, 0x20) + ((u32)e << 2), 0x0);

    p[0].v = PPC_FADDS(PPC_FADDS(PPC_FMULS(tn[0].v, s), rv[0].v), a[0].v);
    p[1].v = PPC_FADDS(PPC_FADDS(PPC_FMULS(tn[1].v, s), rv[1].v), a[1].v);
    p[2].v = PPC_FADDS(PPC_FADDS(PPC_FMULS(tn[2].v, s), rv[2].v), a[2].v);
}

/* los dos vértices del borde en o: o ± w·hw, alfa al, coordenada s y t = 0 / 1 */
static void ring_pair(const gf32* w, f32 hw, const gf32* o, u8 al, f32 s) {
    f32 nhw = -hw;
    f32 ax = PPC_FADDS(PPC_FMULS(w[0].v, hw), o[0].v), ay = PPC_FADDS(PPC_FMULS(w[1].v, hw), o[1].v);
    f32 az = PPC_FADDS(PPC_FMULS(w[2].v, hw), o[2].v);
    f32 bx = PPC_FADDS(PPC_FMULS(w[0].v, nhw), o[0].v), by = PPC_FADDS(PPC_FMULS(w[1].v, nhw), o[1].v);
    f32 bz = PPC_FADDS(PPC_FMULS(w[2].v, nhw), o[2].v);

    bolt_vtx(ax, ay, az, al, s, lbl_8027B144.v);
    bolt_vtx(bx, by, bz, al, s, lbl_8027B13C.v);
}

/* t (r1+0x5C) y w (r1+0x50) solo se escriben si su vector no mide 0, y el asm los lee igual: lo que deja una cinta lo lee
 * la siguiente desde fn_8014B834 (el marco cae en el mismo sitio y entre llamadas no se llama a nada más), así que
 * fn_8014B834 lleva un RingStk de nodo en nodo que empieza a 0 (en la consola, restos de las llamadas a GX de antes; en
 * el arnés, la pila a 0) y fn_8014AC2C suelta empieza con 0 (mismo esquema que BoltStk en code_8014fdf0.c) */
typedef struct RingStk {
    gf32 tn[3];   /* r1+0x5C */
    gf32 w[3];    /* r1+0x50 */
} RingStk;

static void ring_draw(u8* t, u8* nd, const gf32* v, RingStk* st) {
    gf32 m[12];               /* sp+0x68 */
    gf32 a[3], b[3];          /* sp+0x2C, sp+0x20 */
    gf32 d[3], q[3];          /* sp+0x14, sp+0x8 */
    gf32* tn = st->tn;
    gf32* w = st->w;
    gf32 rv[3], p[3], o[3];   /* r·radio (sp+0x8), punto nuevo (sp+0x38) y viejo (sp+0x44) */
    f32 alpha, hw2, f, x, s = 0.0f, u = 0.0f;
    s32 n = S16(nd, 0x3E), size, cur, nxt, seg, k;

    if (n < 2) return;
    size = S16(nd, 0x3C);
    cur = (n == size) ? PPC_MODW(S16(nd, 0x40) + 1, size) : 0;
    PSMTXIdentity((f32*)(void*)m);
    alpha = PPC_FMULS(PPC_FMULS(lbl_8027B134.v, F32(t, 0x7C)), F32(nd, 0x30));
    hw2 = PPC_FMULS(lbl_8027B130.v, F32(t, 0x70));
    if (W32(t, 0x10) & 0x200000) {
        f = PPC_FMULS((f32)(s32)(S16(nd, 0x3E) - 1), lbl_8027B138.v);
    } else {
        f = lbl_8027B13C.v;
    }
    if (W32(t, 0x10) & 0x100000) {
        u32 ms = W32(t, 0x58);

        seg = 0;
        PSMTXMultVec(DP(f32, LK_U32(ms, 0x0)), t + 0x40, (void*)a);
        PSMTXMultVec(DP(f32, LK_U32(ms, 0x4)), t + 0x4C, (void*)b);
        d[0].v = PPC_FSUBS(b[0].v, a[0].v);
        d[1].v = PPC_FSUBS(b[1].v, a[1].v);
        d[2].v = PPC_FSUBS(b[2].v, a[2].v);
    } else {
        seg = DP(gs16, W32(nd, 0x38) + ((u32)cur << 1))->v;
        ring_seg(t, seg, a, b, d);
    }
    ring_frame(m, tn, d, LK_U32(W32(t, 0x58) + ((u32)seg << 2), 0x0));
    ring_radius(t, nd, m, cur, rv);
    ring_point(nd, cur, tn, rv, a, p);
    nxt = PPC_MODW(cur + 1, S16(nd, 0x3C));
    GXBegin(0x98, 0, (u16)(((u32)(S16(nd, 0x3E) - 1) << 1) + 2));
    for (k = 0; k < S16(nd, 0x3E) - 1; k++) {
        u32 tab = W32(nd, 0x38);
        s32 so = DP(gs16, tab + ((u32)cur << 1))->v, sn = DP(gs16, tab + ((u32)nxt << 1))->v;
        u8 al;

        o[0].v = p[0].v;
        o[1].v = p[1].v;
        o[2].v = p[2].v;
        if (so != sn) {
            ring_seg(t, sn, a, b, d);
            ring_frame(m, tn, d, LK_U32(W32(t, 0x58) + ((u32)sn << 2), 0x0));
        }
        ring_radius(t, nd, m, nxt, rv);
        cur = nxt;
        ring_point(nd, nxt, tn, rv, a, p);
        d[0].v = PPC_FSUBS(p[0].v, o[0].v);
        d[1].v = PPC_FSUBS(p[1].v, o[1].v);
        d[2].v = PPC_FSUBS(p[2].v, o[2].v);
        nxt = PPC_MODW(nxt + 1, S16(nd, 0x3C));
        if (!(k & 1)) {
            f32 g = PPC_FMULS(lbl_8027B14C.v, PPC_FMULS(lbl_8027B14C.v, PPC_FDIVS(PSVECMag((const void*)d), hw2)));

            s = lbl_8027B144.v;
            if (g < s) {
                x = s;
            } else if (g > lbl_8027B14C.v) {
                x = lbl_8027B14C.v;
            } else {
                x = g;
            }
            u = PPC_FADDS(s, x);
        }
        /* q = normal(d) o, si |d| = 0, r·radio (lo que quedaba en sp+0x8) */
        q[0].v = rv[0].v;
        q[1].v = rv[1].v;
        q[2].v = rv[2].v;
        ring_norm(q, d);
        ring_cross(d, q, v);
        ring_norm(w, d);
        x = PPC_FDIVS((f32)k, f);
        if (x < lbl_8027B144.v) {
            x = lbl_8027B144.v;
        } else if (x > lbl_8027B13C.v) {
            x = lbl_8027B13C.v;
        }
        al = (u8)PPC_FCTIWZ(PPC_FMULS(alpha, x));
        ring_pair(w, F32(t, 0x70), o, al, s);
        s = PPC_FSUBS(u, s);
        u = PPC_FSUBS(u, s);
        s = PPC_FADDS(s, u);
    }
    if (W32(t, 0x10) & 0x100000) {
        PSMTXMultVec(DP(f32, LK_U32(W32(t, 0x58), 0x4)), t + 0x4C, (void*)a);
        ring_pair(w, F32(t, 0x70), b, 0, s);
    } else {
        ring_pair(w, F32(t, 0x70), p, 0, s);
    }
}

void fn_8014AC2C(void* tp, void* np, void* vp) {
    RingStk st;

    memset(&st, 0, sizeof(st));
    ring_draw((u8*)tp, (u8*)np, (const gf32*)vp, &st);
}

void fn_8014B834(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));
    u8* cobj = (u8*)HSD_CObjGetCurrent();
    u32 l, o;
    gf32 v[3];   /* sp+0x8 */
    RingStk st;

    (void)pass;
    memset(&st, 0, sizeof(st));
    if (W32(t, 0x1C) != 0) {
        u8* c = DP(u8, W32(t, 0x1C));

        if (W32(c, 0x130) & 0x80002) return;
        if (W32(c, 0x148) & 0x400) return;
        if (!(W32(c, 0x0) & 1)) return;
        if (S32(c, 0x868) > 0) return;
    }
    fn_80147F94(W32(t, 0x10), 3);
    fn_800E592C(DP(void, LK_U32(W32(t, 0x28) + (W32(t, 0x2C) << 2), 0x4)), S32(t, 0x30), S32(t, 0x30), 0, 1);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    {
        u32 eye = W32(cobj, 0x24), itr = W32(cobj, 0x28);

        v[0].v = PPC_FSUBS(LK_F32(eye, 0xC), LK_F32(itr, 0xC));
        v[1].v = PPC_FSUBS(LK_F32(eye, 0x10), LK_F32(itr, 0x10));
        v[2].v = PPC_FSUBS(LK_F32(eye, 0x14), LK_F32(itr, 0x14));
    }
    ring_norm(v, v);
    for (l = W32(t, 0xC); (o = LK_U32(l, 0x0)) != 1; l = LK_U32(l, 0x8)) {
        if (!(CN_U16A(o) & 1)) ring_draw(t, DP(u8, o), v, &st);   /* fn_8014AC2C con la pila de la anterior */
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}
#undef CN_U16
#undef CN_S16A
#undef CN_U16A
#undef CN_RAND

#pragma GCC diagnostic pop
#endif
