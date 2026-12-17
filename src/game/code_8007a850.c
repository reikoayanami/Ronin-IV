/* RKO (01/10/26 08:05) — T5.46: game/code_8007a850.c (0x8007A850-0x8007F5B0, G4NJDA; trozo sin nombre en el hueco entre vecutil.c y txtscr.c): fn_8007BAA4, fn_8007C440, fn_8007C558 y vecinas (42 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void DCFlushRange();
void F_LoadMalloc();
void GObj_CreateProcWithCallback();
void GXBegin();
void GXInitTexObj();
void GXInitTexObjLOD();
void GXLoadPosMtxImm();
void GXLoadTexMtxImm();
void GXLoadTexObj();
void GXSetCurrentMtx();
void GXSetLineWidth();
void GXSetNumTevStages();
void GXSetNumTexGens();
void GXSetTevDirect();
void GXSetTevOrder();
void GXSetTevSwapMode();
void GXSetTevSwapModeTable();
void GXSetTexCoordGen2();
void HSD_CObjGetCurrent();
void HSD_CObjGetViewingMtx();
void HSD_CObjGetViewingMtxPtr();
void HSD_StateInvalidate();
void OSGetFontEncode();
void OSGetFontTexel();
void OSGetFontTexture();
void OSInitFont();
void OSLoadFont();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXRotRad();
void PSMTXScale();
void PSQUATScale();
void PSVECAdd();
void SLIB_M_Free__FUlPv();
void fn_80066ECC();
void fn_80075F90();
void fn_800761C4();
void fn_8007F648();
void fn_8007F694();
void fn_8007F944();
void fn_8008515C();
void fn_800854D0();
void fn_80085578();
void fn_80085838();
void fn_80085890();
void fn_80085D44();
void fn_80086910();
void fn_80087B3C();
void fn_800880D4();
void fn_800880E4();
void fn_80088248();
void fn_8008837C();
void fn_801D7D88();
void fn_801D8520();
void fn_801D8F38();
void fog_disable();
void get_texture_by_id();
extern u8 jumptable_8020BD18[];
extern u8 jumptable_8020BD38[];
extern u8 lbl_8020ADA4[];
extern u8 lbl_8020AE84[];
extern u8 lbl_8020AEE4[];
extern u8 lbl_8020AF38[];
extern u8 lbl_80222BA8[];
extern u8 lbl_8022342C[];
extern u8 lbl_80276960[8];
extern u8 lbl_8027703C[4];
extern u8 lbl_802770F0[4];
extern u8 lbl_80277104[4];
extern u8 lbl_80277108[4];
extern u8 lbl_8027710C[4];
extern u8 lbl_80277110[4];
extern u8 lbl_80277114[4];
extern u8 lbl_80277118[4];
extern u8 lbl_8027711C[4];
extern u8 lbl_80277120[4];
extern u8 lbl_80277130[4];
extern const gf32 lbl_802792B0;
extern const gf64 lbl_802792B8;
extern const gf32 lbl_802792C0;
extern const gf32 lbl_802792C4;
extern const gf32 lbl_802792C8;
extern const gf32 lbl_802792CC;
extern const gf32 lbl_802792D0;
extern const gf64 lbl_802792D8;
extern const gf32 lbl_802792E0;
extern const gf64 lbl_802792E8;
extern const gf32 lbl_802792F0;
extern const gf32 lbl_802792F4;
extern const gf32 lbl_802792F8;
extern const gf32 lbl_802792FC;
extern const gf32 lbl_80279300;
extern const gf32 lbl_80279304;
extern const gf32 lbl_80279308;
void memset();
void fn_8007A850();
void fn_8007A8B8();
void fn_8007AB10();
void fn_8007ABBC();
void fn_8007AC20();
void fn_8007AF1C();
void fn_8007B478();
void fn_8007B5A4();
void fn_8007B6E0();
void fn_8007B80C();
void fn_8007B88C();
void fn_8007B890();
void fn_8007BA90();
void fn_8007BAA4();
void fn_8007BAB4();
void fn_8007BCD8();
void fn_8007BD98();
void fn_8007BE44();
void fn_8007BE7C();
void fn_8007C2C8();
void fn_8007C40C();
void fn_8007C440();
void fn_8007C558();
void fn_8007C638();
void fn_8007C924();
void fn_8007CCC8();
void fn_8007CEA8();
void fn_8007D0B0();
void fn_8007D2B8();
void fn_8007D860();
void fn_8007D978();
void fn_8007DA6C();
void fn_8007DE48();
void fn_8007DEE4();
void fn_8007E478();
void fn_8007EA0C();
void fn_8007ECD8();
void fn_8007EF7C();
void fn_8007F378();
void fn_8007F410();
void fn_8007F490();
void fn_8007F590();

asm void fn_8007A850() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lbz r0, 0x0(r3)
    cmplwi r0, 0x80
    blt lbl_8007A878
    cmplwi r0, 0x9f
    ble lbl_8007A880
lbl_8007A878:
    cmplwi r0, 0xe0
    blt lbl_8007A894
lbl_8007A880:
    mr r3, r31
    addi r5, r1, 0x8
    bl fn_8007AB10
    addi r3, r31, 0x2
    b lbl_8007A8A4
lbl_8007A894:
    mr r3, r31
    addi r5, r1, 0x8
    bl fn_8007ABBC
    addi r3, r31, 0x1
lbl_8007A8A4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8007A8B8() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stw r31, 0x6c(r1)
    mr r31, r6
    stw r30, 0x68(r1)
    mr r30, r4
    stw r29, 0x64(r1)
    mr r29, r3
    lbz r0, 0x0(r3)
    cmplwi r0, 0x80
    blt lbl_8007A8F0
    cmplwi r0, 0x9f
    ble lbl_8007A8F8
lbl_8007A8F0:
    cmplwi r0, 0xe0
    blt lbl_8007A9F8
lbl_8007A8F8:
    mr r3, r29
    mr r4, r5
    addi r5, r1, 0x8
    bl fn_8007AB10
    stw r3, 0x0(r30)
    lis r0, 0x4330
    lis r3, 0x30c3
    lfd f2, lbl_802792B8(r2)
    lwz r7, 0x8(r1)
    addi r4, r3, 0xc31
    stw r0, 0x10(r1)
    addi r3, r29, 0x2
    mulhw r6, r4, r7
    lfs f4, lbl_802792B0(r2)
    stw r0, 0x18(r1)
    srawi r4, r6, 2
    srwi r5, r4, 31
    srawi r0, r6, 2
    add r4, r4, r5
    mulli r5, r4, 0x15
    srwi r4, r0, 31
    add r0, r0, r4
    subf r4, r5, r7
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x10(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fmuls f1, f4, f1
    fmuls f0, f4, f0
    fctiwz f3, f1
    fctiwz f2, f0
    fadds f1, f4, f1
    stfd f3, 0x20(r1)
    fadds f0, f4, f0
    fctiwz f1, f1
    stfd f2, 0x28(r1)
    lwz r4, 0x24(r1)
    fctiwz f0, f0
    lwz r0, 0x2c(r1)
    stb r4, 0x0(r31)
    stfd f1, 0x30(r1)
    stfd f2, 0x38(r1)
    lwz r4, 0x34(r1)
    stb r0, 0x1(r31)
    lwz r0, 0x3c(r1)
    stb r4, 0x2(r31)
    stfd f1, 0x40(r1)
    stfd f0, 0x48(r1)
    lwz r4, 0x44(r1)
    stb r0, 0x3(r31)
    lwz r0, 0x4c(r1)
    stb r4, 0x4(r31)
    stfd f3, 0x50(r1)
    stfd f0, 0x58(r1)
    lwz r4, 0x54(r1)
    stb r0, 0x5(r31)
    lwz r0, 0x5c(r1)
    stb r4, 0x6(r31)
    stb r0, 0x7(r31)
    b lbl_8007AAF4
lbl_8007A9F8:
    mr r3, r29
    mr r4, r5
    addi r5, r1, 0x8
    bl fn_8007ABBC
    stw r3, 0x0(r30)
    lis r0, 0x4330
    lis r3, 0x30c3
    lfd f2, lbl_802792B8(r2)
    lwz r7, 0x8(r1)
    addi r4, r3, 0xc31
    stw r0, 0x58(r1)
    addi r3, r29, 0x1
    mulhw r6, r4, r7
    lfs f4, lbl_802792B0(r2)
    stw r0, 0x50(r1)
    srawi r4, r6, 2
    srwi r5, r4, 31
    srawi r0, r6, 2
    add r4, r4, r5
    mulli r5, r4, 0x15
    srwi r4, r0, 31
    add r0, r0, r4
    subf r4, r5, r7
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x5c(r1)
    stw r0, 0x54(r1)
    lfd f1, 0x58(r1)
    lfd f0, 0x50(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fmuls f1, f4, f1
    fmuls f0, f4, f0
    fctiwz f3, f1
    fctiwz f2, f0
    fadds f1, f4, f1
    stfd f3, 0x48(r1)
    fadds f0, f4, f0
    fctiwz f1, f1
    stfd f2, 0x40(r1)
    lwz r4, 0x4c(r1)
    fctiwz f0, f0
    lwz r0, 0x44(r1)
    stb r4, 0x0(r31)
    stfd f1, 0x38(r1)
    stfd f2, 0x30(r1)
    lwz r4, 0x3c(r1)
    stb r0, 0x1(r31)
    lwz r0, 0x34(r1)
    stb r4, 0x2(r31)
    stfd f1, 0x28(r1)
    stfd f0, 0x20(r1)
    lwz r4, 0x2c(r1)
    stb r0, 0x3(r31)
    lwz r0, 0x24(r1)
    stb r4, 0x4(r31)
    stfd f3, 0x18(r1)
    stfd f0, 0x10(r1)
    lwz r4, 0x1c(r1)
    stb r0, 0x5(r31)
    lwz r0, 0x14(r1)
    stb r4, 0x6(r31)
    stb r0, 0x7(r31)
lbl_8007AAF4:
    lwz r0, 0x74(r1)
    lwz r31, 0x6c(r1)
    lwz r30, 0x68(r1)
    lwz r29, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_8007AB10() {
    nofralloc
    lis r6, lbl_8020AF38@ha
    li r8, 0x0
    addi r6, r6, lbl_8020AF38@l
    mr r9, r6
    b lbl_8007AB50
lbl_8007AB24:
    lhz r0, 0x0(r3)
    cmplw r7, r0
    bne lbl_8007AB48
    lbz r0, 0x2(r9)
    li r3, 0x0
    extsb r0, r0
    stw r0, 0x0(r4)
    stw r8, 0x0(r5)
    blr
lbl_8007AB48:
    addi r8, r8, 0x1
    addi r9, r9, 0x4
lbl_8007AB50:
    lhz r7, 0x0(r9)
    cmplwi r7, 0x0
    bne lbl_8007AB24
    addi r6, r6, 0x6e8
    li r8, 0x0
    mr r9, r6
    b lbl_8007AB98
lbl_8007AB6C:
    lhz r0, 0x0(r3)
    cmplw r7, r0
    bne lbl_8007AB90
    lbz r0, 0x2(r9)
    li r3, 0x1
    extsb r0, r0
    stw r0, 0x0(r4)
    stw r8, 0x0(r5)
    blr
lbl_8007AB90:
    addi r8, r8, 0x1
    addi r9, r9, 0x4
lbl_8007AB98:
    lhz r7, 0x0(r9)
    cmplwi r7, 0x0
    bne lbl_8007AB6C
    li r3, 0x18
    li r0, 0x0
    stw r3, 0x0(r4)
    li r3, 0x0
    stw r0, 0x0(r5)
    blr
}

asm void fn_8007ABBC() {
    nofralloc
    lis r6, lbl_8020AEE4@ha
    li r7, 0x0
    addi r0, r6, lbl_8020AEE4@l
    mr r8, r0
    b lbl_8007ABFC
lbl_8007ABD0:
    lbz r0, 0x0(r3)
    cmplw r6, r0
    bne lbl_8007ABF4
    lbz r0, 0x1(r8)
    li r3, 0x0
    extsb r0, r0
    stw r0, 0x0(r4)
    stw r7, 0x0(r5)
    blr
lbl_8007ABF4:
    addi r7, r7, 0x1
    addi r8, r8, 0x2
lbl_8007ABFC:
    lbz r6, 0x0(r8)
    cmplwi r6, 0x0
    bne lbl_8007ABD0
    li r3, 0x10
    li r0, 0x0
    stw r3, 0x0(r4)
    li r3, 0x0
    stw r0, 0x0(r5)
    blr
}

asm void fn_8007AC20() {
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
    stw r31, 0x6c(r1)
    stw r30, 0x68(r1)
    stw r29, 0x64(r1)
    lfs f0, lbl_802792C0(r2)
    li r0, 0x0
    lwz r8, lbl_80277110(r13)
    addi r9, r1, 0xc
    lwz r30, lbl_80277108(r13)
    fmr f29, f0
    fmr f30, f0
    cmplwi r8, 0x0
    stw r0, 0xc(r1)
    mr r29, r7
    li r31, 0x1
    stw r0, 0x10(r1)
    stw r6, 0x14(r1)
    stfs f0, 0x24(r1)
    stfs f0, 0x20(r1)
    stfs f0, 0x1c(r1)
    stfs f0, 0x18(r1)
    stw r0, 0x28(r1)
    stw r0, 0x2c(r1)
    stw r0, 0x30(r1)
    stw r0, 0x34(r1)
    stw r0, 0x38(r1)
    stb r4, 0x3c(r1)
    stb r5, 0x3d(r1)
    stb r0, 0x3e(r1)
    stb r0, 0x3f(r1)
    stw r9, lbl_80277108(r13)
    beq lbl_8007AD0C
    clrlwi r0, r4, 24
    lis r4, 0x4330
    extsb r5, r0
    lhz r0, 0xc(r8)
    xoris r5, r5, 0x8000
    stw r4, 0x48(r1)
    lfd f2, lbl_802792B8(r2)
    stw r5, 0x4c(r1)
    lfd f1, lbl_802792D8(r2)
    lfd f0, 0x48(r1)
    stw r0, 0x54(r1)
    fsubs f2, f0, f2
    stw r4, 0x50(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f1
    fdivs f28, f2, f0
    b lbl_8007AD38
lbl_8007AD0C:
    clrlwi r4, r4, 24
    lis r0, 0x4330
    extsb r4, r4
    stw r0, 0x58(r1)
    xoris r0, r4, 0x8000
    lfd f2, lbl_802792B8(r2)
    stw r0, 0x5c(r1)
    lfs f0, lbl_802792C4(r2)
    lfd f1, 0x58(r1)
    fsubs f1, f1, f2
    fdivs f28, f1, f0
lbl_8007AD38:
    lfs f0, lbl_802792C8(r2)
    fmuls f31, f0, f28
    b lbl_8007AEA0
lbl_8007AD44:
    lfs f0, 0x18(r1)
    fcmpo cr0, f30, f0
    bge lbl_8007AD54
    fmr f30, f0
lbl_8007AD54:
    clrlwi r0, r0, 24
    cmpwi r0, 0xd
    beq lbl_8007AD7C
    bge lbl_8007AD70
    cmpwi r0, 0xa
    beq lbl_8007AD7C
    b lbl_8007ADCC
lbl_8007AD70:
    cmpwi r0, 0x20
    beq lbl_8007AE4C
    b lbl_8007ADCC
lbl_8007AD7C:
    lbz r4, 0x3d(r1)
    lis r0, 0x4330
    lfs f3, 0x20(r1)
    extsb r4, r4
    stw r0, 0x58(r1)
    xoris r0, r4, 0x8000
    lfd f1, lbl_802792B8(r2)
    stw r0, 0x5c(r1)
    lfs f2, 0x1c(r1)
    lfd f0, 0x58(r1)
    stfs f3, 0x18(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    fcmpo cr0, f29, f0
    stfs f0, 0x1c(r1)
    bge lbl_8007ADC0
    fmr f29, f0
lbl_8007ADC0:
    li r31, 0x0
    addi r3, r3, 0x1
    b lbl_8007AEA0
lbl_8007ADCC:
    addi r4, r1, 0x8
    bl fn_8007A850
    lwz r0, 0x14(r1)
    lfs f2, 0x18(r1)
    clrlwi. r0, r0, 31
    beq lbl_8007AE18
    lwz r4, 0x8(r1)
    lis r0, 0x4330
    stw r0, 0x58(r1)
    xoris r0, r4, 0x8000
    lfd f1, lbl_802792B8(r2)
    stw r0, 0x5c(r1)
    lfd f0, 0x58(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f28
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r0, 0x54(r1)
    b lbl_8007AE20
lbl_8007AE18:
    lbz r0, 0x3c(r1)
    extsb r0, r0
lbl_8007AE20:
    extsh r4, r0
    lis r0, 0x4330
    xoris r4, r4, 0x8000
    stw r0, 0x48(r1)
    lfd f1, lbl_802792B8(r2)
    stw r4, 0x4c(r1)
    lfd f0, 0x48(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0x18(r1)
    b lbl_8007AEA0
lbl_8007AE4C:
    lwz r0, 0x14(r1)
    lfs f2, 0x18(r1)
    clrlwi. r0, r0, 31
    beq lbl_8007AE6C
    fctiwz f0, f31
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    b lbl_8007AE74
lbl_8007AE6C:
    lbz r0, 0x3c(r1)
    extsb r0, r0
lbl_8007AE74:
    extsh r4, r0
    lis r0, 0x4330
    xoris r4, r4, 0x8000
    stw r0, 0x50(r1)
    lfd f1, lbl_802792B8(r2)
    addi r3, r3, 0x1
    stw r4, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0x18(r1)
lbl_8007AEA0:
    lbz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_8007AEB4
    cmpwi r31, 0x0
    bne lbl_8007AD44
lbl_8007AEB4:
    lfs f0, 0x18(r1)
    fcmpo cr0, f30, f0
    bge lbl_8007AEC4
    fmr f30, f0
lbl_8007AEC4:
    lfs f0, lbl_802792CC(r2)
    stw r30, lbl_80277108(r13)
    fsubs f1, f0, f30
    lfs f0, lbl_802792D0(r2)
    stfs f30, 0x0(r29)
    fmuls f1, f1, f0
    stfs f29, 0x4(r29)
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    psq_l f28, 0x78(r1), 0, 0
    lfd f28, 0x70(r1)
    lwz r31, 0x6c(r1)
    lwz r30, 0x68(r1)
    lwz r0, 0xb4(r1)
    lwz r29, 0x64(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8007AF1C() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stfd f30, 0x100(r1)
    psq_st f30, 0x108(r1), 0, 0
    stmw r27, 0xec(r1)
    mr r28, r3
    mr r29, r4
    mr r27, r5
    li r3, 0x0
    bl GXSetCurrentMtx
    mr r3, r27
    addi r4, r1, 0x34
    bl HSD_CObjGetViewingMtx
    lwz r5, lbl_80277110(r13)
    li r31, 0x1
    cmplwi r5, 0x0
    beq lbl_8007AFB0
    lbz r4, 0x30(r28)
    lis r3, 0x4330
    lhz r0, 0xc(r5)
    extsb r4, r4
    stw r3, 0x68(r1)
    xoris r4, r4, 0x8000
    lfd f2, lbl_802792B8(r2)
    stw r4, 0x6c(r1)
    lfd f1, lbl_802792D8(r2)
    lfd f0, 0x68(r1)
    stw r0, 0x74(r1)
    fsubs f2, f0, f2
    stw r3, 0x70(r1)
    lfd f0, 0x70(r1)
    fsubs f0, f0, f1
    fdivs f30, f2, f0
    b lbl_8007AFDC
lbl_8007AFB0:
    lbz r3, 0x30(r28)
    lis r0, 0x4330
    stw r0, 0x78(r1)
    extsb r0, r3
    lfd f2, lbl_802792B8(r2)
    xoris r0, r0, 0x8000
    lfs f0, lbl_802792C4(r2)
    stw r0, 0x7c(r1)
    lfd f1, 0x78(r1)
    fsubs f1, f1, f2
    fdivs f30, f1, f0
lbl_8007AFDC:
    lfs f0, lbl_802792C8(r2)
    fmuls f31, f0, f30
    b lbl_8007B448
lbl_8007AFE8:
    lwz r6, 0x8(r28)
    rlwinm. r0, r6, 0, 30, 30
    beq lbl_8007B018
    clrlwi. r0, r31, 24
    beq lbl_8007B018
    lbz r4, 0x30(r28)
    mr r3, r29
    lbz r5, 0x31(r28)
    addi r7, r1, 0x2c
    bl fn_8007AC20
    stfs f1, 0xc(r28)
    li r31, 0x0
lbl_8007B018:
    cmpwi r27, 0xd
    beq lbl_8007B03C
    bge lbl_8007B030
    cmpwi r27, 0xa
    beq lbl_8007B03C
    b lbl_8007B080
lbl_8007B030:
    cmpwi r27, 0x20
    beq lbl_8007B3F4
    b lbl_8007B080
lbl_8007B03C:
    lfs f0, 0x14(r28)
    lis r0, 0x4330
    stw r0, 0x78(r1)
    li r31, 0x1
    lfd f1, lbl_802792B8(r2)
    addi r29, r29, 0x1
    stfs f0, 0xc(r28)
    lbz r0, 0x31(r28)
    lfs f2, 0x10(r28)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x7c(r1)
    lfd f0, 0x78(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0x10(r28)
    b lbl_8007B448
lbl_8007B080:
    lfs f0, 0xc(r28)
    lis r0, 0x4330
    stw r0, 0x78(r1)
    addi r3, r1, 0x34
    lfd f2, lbl_802792B8(r2)
    li r4, 0x0
    stfs f0, 0x40(r1)
    lfs f0, lbl_802792E0(r2)
    lfs f1, 0x10(r28)
    stfs f1, 0x50(r1)
    lbz r0, 0x32(r28)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x7c(r1)
    lfd f1, 0x78(r1)
    fsubs f1, f1, f2
    fsubs f0, f1, f0
    stfs f0, 0x60(r1)
    bl GXLoadPosMtxImm
    lwz r0, lbl_8027710C(r13)
    clrlwi. r0, r0, 28
    beq lbl_8007B180
    lwz r3, lbl_80277114(r13)
    cmplwi r3, 0x0
    beq lbl_8007B370
    lwz r0, lbl_80277130(r13)
    li r4, 0x0
    lwz r5, lbl_8027711C(r13)
    clrlwi r0, r0, 24
    mullw r0, r5, r0
    add r3, r3, r0
    bl memset
    lwz r0, lbl_80277130(r13)
    mr r3, r29
    lwz r4, lbl_8027711C(r13)
    addi r7, r1, 0x18
    clrlwi r0, r0, 24
    lwz r8, lbl_80277114(r13)
    mullw r0, r4, r0
    li r5, 0x0
    li r6, 0x6
    add r4, r8, r0
    bl OSGetFontTexel
    lwz r0, lbl_80277130(r13)
    mr r29, r3
    lwz r4, lbl_8027711C(r13)
    clrlwi r0, r0, 24
    lwz r3, lbl_80277114(r13)
    mullw r0, r4, r0
    li r4, 0x0
    add r3, r3, r0
    bl fn_8007B6E0
    lwz r0, lbl_80277130(r13)
    lwz r4, lbl_8027711C(r13)
    clrlwi r0, r0, 24
    lwz r3, lbl_80277114(r13)
    mullw r0, r4, r0
    add r3, r3, r0
    bl DCFlushRange
    lwz r3, lbl_80277130(r13)
    li r30, 0x0
    addi r0, r3, 0x1
    stw r0, lbl_80277130(r13)
    b lbl_8007B370
lbl_8007B180:
    lwz r0, lbl_80277110(r13)
    cmplwi r0, 0x0
    beq lbl_8007B308
    mr r3, r29
    addi r4, r1, 0x14
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    addi r7, r1, 0x18
    bl OSGetFontTexture
    lwz r0, 0x10(r1)
    lis r7, 0x4330
    lwz r5, lbl_80277110(r13)
    mr r29, r3
    xoris r8, r0, 0x8000
    stw r7, 0x78(r1)
    lhz r9, 0x1e(r5)
    li r4, 0x0
    stw r8, 0x7c(r1)
    lfd f4, lbl_802792B8(r2)
    lfd f0, 0x78(r1)
    stw r9, 0x74(r1)
    lfd f5, lbl_802792D8(r2)
    fsubs f1, f0, f4
    stw r7, 0x70(r1)
    lhz r10, 0x20(r5)
    lfd f0, 0x70(r1)
    lhz r0, 0x10(r5)
    fsubs f0, f0, f5
    lhz r6, 0x12(r5)
    lwz r3, 0xc(r1)
    stw r7, 0x68(r1)
    xoris r5, r3, 0x8000
    fdivs f3, f1, f0
    stw r5, 0x6c(r1)
    lfs f6, lbl_802792E0(r2)
    lfd f2, 0x68(r1)
    stw r10, 0x84(r1)
    lwz r3, 0x14(r1)
    stw r7, 0x80(r1)
    fsubs f4, f2, f4
    fmuls f7, f6, f3
    lfd f0, 0x80(r1)
    stw r0, 0x8c(r1)
    fsubs f2, f0, f5
    fctiwz f0, f7
    stw r7, 0x88(r1)
    fdivs f2, f4, f2
    lfd f1, 0x88(r1)
    stfd f0, 0xa8(r1)
    stfd f0, 0xd8(r1)
    lwz r5, 0xac(r1)
    stw r9, 0x94(r1)
    stw r7, 0x90(r1)
    fsubs f3, f1, f5
    fmuls f4, f6, f2
    lwz r0, 0xdc(r1)
    lfd f1, 0x90(r1)
    stw r6, 0x9c(r1)
    fsubs f0, f1, f5
    stw r7, 0x98(r1)
    fdivs f3, f3, f0
    lfd f2, 0x98(r1)
    stw r10, 0xa4(r1)
    stw r7, 0xa0(r1)
    lfd f1, 0xa0(r1)
    stb r0, 0x2a(r1)
    fctiwz f0, f4
    stb r5, 0x24(r1)
    fmuls f3, f6, f3
    fsubs f2, f2, f5
    fsubs f1, f1, f5
    stfd f0, 0xb0(r1)
    fadds f3, f7, f3
    stfd f0, 0xc0(r1)
    fdivs f1, f2, f1
    lwz r5, 0xb4(r1)
    lwz r0, 0xc4(r1)
    stb r5, 0x25(r1)
    stb r0, 0x27(r1)
    fctiwz f0, f3
    fmuls f1, f6, f1
    stfd f0, 0xb8(r1)
    fadds f1, f4, f1
    stfd f0, 0xc8(r1)
    lwz r0, 0xbc(r1)
    fctiwz f0, f1
    lwz r6, 0xcc(r1)
    stb r0, 0x26(r1)
    stfd f0, 0xd0(r1)
    stfd f0, 0xe0(r1)
    lwz r5, 0xd4(r1)
    lwz r0, 0xe4(r1)
    stb r6, 0x28(r1)
    stb r5, 0x29(r1)
    stb r0, 0x2b(r1)
    bl fn_8007B5A4
    addi r30, r1, 0x24
    b lbl_8007B370
lbl_8007B308:
    mr r3, r29
    addi r4, r1, 0x8
    addi r5, r1, 0x18
    addi r6, r1, 0x1c
    bl fn_8007A8B8
    lwz r30, 0x8(r1)
    mr r29, r3
    cmpwi r30, 0x0
    bne lbl_8007B34C
    li r3, 0xc
    bl get_texture_by_id
    mr r6, r30
    mr r7, r30
    li r4, 0x0
    li r5, 0x0
    bl fn_80085D44
    b lbl_8007B36C
lbl_8007B34C:
    subi r30, r30, 0x1
    li r3, 0xf
    bl get_texture_by_id
    mr r6, r30
    mr r7, r30
    li r4, 0x0
    li r5, 0x0
    bl fn_80085D44
lbl_8007B36C:
    addi r30, r1, 0x1c
lbl_8007B370:
    lwz r3, 0x20(r28)
    mr r4, r30
    bl fn_8007B478
    lwz r0, 0x8(r28)
    lfs f2, 0xc(r28)
    clrlwi. r0, r0, 31
    beq lbl_8007B3C0
    lwz r3, 0x18(r1)
    lis r0, 0x4330
    stw r0, 0xe0(r1)
    xoris r0, r3, 0x8000
    lfd f1, lbl_802792B8(r2)
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f30
    fctiwz f0, f0
    stfd f0, 0xd8(r1)
    lwz r0, 0xdc(r1)
    b lbl_8007B3C8
lbl_8007B3C0:
    lbz r0, 0x30(r28)
    extsb r0, r0
lbl_8007B3C8:
    extsh r3, r0
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0xd0(r1)
    lfd f1, lbl_802792B8(r2)
    stw r3, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0xc(r28)
    b lbl_8007B448
lbl_8007B3F4:
    lwz r0, 0x8(r28)
    lfs f2, 0xc(r28)
    clrlwi. r0, r0, 31
    beq lbl_8007B414
    fctiwz f0, f31
    stfd f0, 0xe0(r1)
    lwz r0, 0xe4(r1)
    b lbl_8007B41C
lbl_8007B414:
    lbz r0, 0x30(r28)
    extsb r0, r0
lbl_8007B41C:
    extsh r3, r0
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0xd8(r1)
    lfd f1, lbl_802792B8(r2)
    addi r29, r29, 0x1
    stw r3, 0xdc(r1)
    lfd f0, 0xd8(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0xc(r28)
lbl_8007B448:
    lbz r27, 0x0(r29)
    cmplwi r27, 0x0
    bne lbl_8007AFE8
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    psq_l f30, 0x108(r1), 0, 0
    lfd f30, 0x100(r1)
    lmw r27, 0xec(r1)
    lwz r0, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_8007B478() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r5, 0x4
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    li r4, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    li r3, 0x80
    bl GXBegin
    lwz r0, lbl_8027710C(r13)
    mr r5, r30
    mr r7, r31
    la r6, lbl_80276960(r13)
    clrlwi. r0, r0, 28
    lis r3, 0xcc01
    beq lbl_8007B528
    li r0, 0x2
    mtctr r0
lbl_8007B4C8:
    lbz r4, 0x1(r5)
    lbz r0, 0x0(r5)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lwz r0, 0x8(r30)
    stw r0, -0x8000(r3)
    lbz r0, 0x0(r6)
    stb r0, -0x8000(r3)
    lbz r0, 0x1(r6)
    stb r0, -0x8000(r3)
    lbz r4, 0x3(r5)
    lbz r0, 0x2(r5)
    addi r5, r5, 0x4
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lwz r0, 0x8(r30)
    stw r0, -0x8000(r3)
    lbz r0, 0x2(r6)
    stb r0, -0x8000(r3)
    lbz r0, 0x3(r6)
    addi r6, r6, 0x4
    stb r0, -0x8000(r3)
    bdnz lbl_8007B4C8
    b lbl_8007B58C
lbl_8007B528:
    li r0, 0x2
    mtctr r0
lbl_8007B530:
    lbz r4, 0x1(r5)
    lbz r0, 0x0(r5)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lwz r0, 0x8(r30)
    stw r0, -0x8000(r3)
    lbz r4, 0x1(r7)
    lbz r0, 0x0(r7)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lbz r4, 0x3(r5)
    lbz r0, 0x2(r5)
    addi r5, r5, 0x4
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lwz r0, 0x8(r30)
    stw r0, -0x8000(r3)
    lbz r4, 0x3(r7)
    lbz r0, 0x2(r7)
    addi r7, r7, 0x4
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    bdnz lbl_8007B530
lbl_8007B58C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007B5A4() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stw r31, 0x5c(r1)
    mr r31, r4
    stw r30, 0x58(r1)
    mr r30, r3
    lwz r0, lbl_80277120(r13)
    cmplw r0, r30
    beq lbl_8007B6C8
    lwz r0, lbl_80277110(r13)
    stw r30, lbl_80277120(r13)
    cmplwi r0, 0x0
    beq lbl_8007B69C
    li r3, 0x1
    bl GXSetNumTexGens
    addi r3, r1, 0x28
    bl PSMTXIdentity
    addi r3, r1, 0x28
    li r4, 0x1e
    li r5, 0x1
    bl GXLoadTexMtxImm
    li r3, 0x0
    li r4, 0x1
    li r5, 0x4
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    lwz r7, lbl_80277110(r13)
    mr r4, r30
    addi r3, r1, 0x8
    li r8, 0x0
    lhz r5, 0x1e(r7)
    li r9, 0x0
    lhz r6, 0x20(r7)
    li r10, 0x0
    lhz r7, 0x18(r7)
    bl GXInitTexObj
    lfs f1, lbl_802792C0(r2)
    addi r3, r1, 0x8
    li r4, 0x5
    li r5, 0x1
    fmr f2, f1
    li r6, 0x0
    fmr f3, f1
    li r7, 0x0
    li r8, 0x0
    bl GXInitTexObjLOD
    addi r3, r1, 0x8
    li r4, 0x0
    bl GXLoadTexObj
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    mr r3, r31
    bl fn_80085890
    b lbl_8007B6C8
lbl_8007B69C:
    li r3, 0x0
    bl GXSetNumTexGens
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0xff
    li r5, 0xff
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0xf
    bl fn_80085890
lbl_8007B6C8:
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8007B6E0() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stw r31, 0x5c(r1)
    mr r31, r4
    stw r30, 0x58(r1)
    mr r30, r3
    lwz r0, lbl_80277110(r13)
    cmplwi r0, 0x0
    beq lbl_8007B7C8
    li r3, 0x1
    bl GXSetNumTexGens
    addi r3, r1, 0x28
    bl PSMTXIdentity
    addi r3, r1, 0x28
    li r4, 0x1e
    li r5, 0x1
    bl GXLoadTexMtxImm
    li r3, 0x0
    li r4, 0x1
    li r5, 0x4
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    lwz r7, lbl_80277110(r13)
    mr r4, r30
    addi r3, r1, 0x8
    li r8, 0x0
    lhz r5, 0x10(r7)
    li r9, 0x0
    lhz r6, 0x12(r7)
    li r10, 0x0
    lhz r7, 0x18(r7)
    bl GXInitTexObj
    lfs f1, lbl_802792C0(r2)
    addi r3, r1, 0x8
    li r4, 0x5
    li r5, 0x1
    fmr f2, f1
    li r6, 0x0
    fmr f3, f1
    li r7, 0x0
    li r8, 0x0
    bl GXInitTexObjLOD
    addi r3, r1, 0x8
    li r4, 0x0
    bl GXLoadTexObj
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    mr r3, r31
    bl fn_80085890
    b lbl_8007B7F4
lbl_8007B7C8:
    li r3, 0x0
    bl GXSetNumTexGens
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0xff
    li r5, 0xff
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0xf
    bl fn_80085890
lbl_8007B7F4:
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8007B80C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_8027710C(r13)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8007B878
    lwz r4, lbl_80277110(r13)
    cmplwi r4, 0x0
    beq lbl_8007B844
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_80277110(r13)
lbl_8007B844:
    lwz r4, lbl_80277114(r13)
    cmplwi r4, 0x0
    beq lbl_8007B864
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_80277114(r13)
lbl_8007B864:
    lwz r0, lbl_8027710C(r13)
    li r3, 0x0
    rlwinm r0, r0, 0, 28, 25
    stw r0, lbl_8027710C(r13)
    b lbl_8007B87C
lbl_8007B878:
    li r3, 0x1
lbl_8007B87C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007B88C() {
    nofralloc
    blr
}

asm void fn_8007B890() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_8007B80C
    lwz r3, lbl_8027710C(r13)
    rlwinm. r0, r3, 0, 25, 27
    bne lbl_8007BA7C
    clrrwi r0, r3, 4
    cmpwi r31, 0x0
    stw r0, lbl_8027710C(r13)
    or r0, r0, r31
    stw r0, lbl_8027710C(r13)
    beq lbl_8007B9F8
    bl OSGetFontEncode
    clrlwi r0, r3, 16
    cmplwi r0, 0x1
    bne lbl_8007B910
    lis r3, lbl_80222BA8@ha
    lis r4, 0x9
    addi r3, r3, lbl_80222BA8@l
    addi r4, r4, 0xee4
    bl F_LoadMalloc
    lis r4, 0x5
    lis r5, lbl_80222BA8@ha
    stw r3, lbl_80277110(r13)
    addi r3, r5, lbl_80222BA8@l
    subi r4, r4, 0x3000
    bl F_LoadMalloc
    mr r31, r3
    b lbl_8007B93C
lbl_8007B910:
    lis r3, lbl_80222BA8@ha
    lis r4, 0x1
    addi r3, r3, lbl_80222BA8@l
    addi r4, r4, 0x120
    bl F_LoadMalloc
    lis r4, lbl_80222BA8@ha
    stw r3, lbl_80277110(r13)
    addi r3, r4, lbl_80222BA8@l
    li r4, 0x3000
    bl F_LoadMalloc
    mr r31, r3
lbl_8007B93C:
    lwz r3, lbl_80277110(r13)
    cmplwi r3, 0x0
    beq lbl_8007B9B8
    cmplwi r31, 0x0
    beq lbl_8007B9B8
    mr r4, r31
    bl OSLoadFont
    lwz r5, lbl_80277110(r13)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lhz r4, 0x10(r5)
    lhz r0, 0x12(r5)
    srwi r4, r4, 1
    mullw r0, r4, r0
    slwi r4, r0, 8
    stw r0, lbl_8027711C(r13)
    stw r4, lbl_80277118(r13)
    bl F_LoadMalloc
    cmplwi r3, 0x0
    stw r3, lbl_80277114(r13)
    bne lbl_8007B9AC
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277110(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_80277110(r13)
    b lbl_8007B9B8
lbl_8007B9AC:
    lwz r0, lbl_8027710C(r13)
    ori r0, r0, 0x20
    stw r0, lbl_8027710C(r13)
lbl_8007B9B8:
    cmplwi r31, 0x0
    bne lbl_8007B9E4
    lwz r4, lbl_80277110(r13)
    cmplwi r4, 0x0
    beq lbl_8007BA7C
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_80277110(r13)
    b lbl_8007BA7C
lbl_8007B9E4:
    lis r3, lbl_80222BA8@ha
    mr r4, r31
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    b lbl_8007BA7C
lbl_8007B9F8:
    li r0, 0x0
    stw r0, lbl_80277114(r13)
    bl OSGetFontEncode
    clrlwi r0, r3, 16
    cmplwi r0, 0x1
    bne lbl_8007BA28
    lis r3, lbl_80222BA8@ha
    lis r4, 0x12
    addi r3, r3, lbl_80222BA8@l
    addi r4, r4, 0xf00
    bl F_LoadMalloc
    b lbl_8007BA3C
lbl_8007BA28:
    lis r3, lbl_80222BA8@ha
    lis r4, 0x2
    addi r3, r3, lbl_80222BA8@l
    addi r4, r4, 0x120
    bl F_LoadMalloc
lbl_8007BA3C:
    cmplwi r3, 0x0
    stw r3, lbl_80277110(r13)
    beq lbl_8007BA7C
    bl OSInitFont
    cmpwi r3, 0x0
    bne lbl_8007BA70
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277110(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_80277110(r13)
    b lbl_8007BA7C
lbl_8007BA70:
    lwz r0, lbl_8027710C(r13)
    ori r0, r0, 0x10
    stw r0, lbl_8027710C(r13)
lbl_8007BA7C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007BA90() {
    nofralloc
    lwz r4, lbl_8027710C(r13)
    clrrwi r0, r3, 6
    or r0, r4, r0
    stw r0, lbl_8027710C(r13)
    blr
}

asm void fn_8007BAA4() {
    nofralloc
    lwz r0, lbl_8027710C(r13)
    rlwimi r3, r0, 0, 26, 31
    stw r3, lbl_8027710C(r13)
    blr
}

asm void fn_8007BAB4() {
    nofralloc
    stwu r1, -0x1a0(r1)
    mflr r0
    stw r0, 0x1a4(r1)
    stfd f31, 0x190(r1)
    psq_st f31, 0x198(r1), 0, 0
    stw r31, 0x18c(r1)
    stw r30, 0x188(r1)
    stw r29, 0x184(r1)
    stw r28, 0x180(r1)
    li r8, 0x11
    mr r31, r6
    slwi r6, r8, 2
    addi r7, r1, 0x40
    subfic r0, r8, 0x12
    mr r29, r3
    mr r30, r4
    fmr f31, f1
    stw r5, 0x40(r1)
    add r7, r7, r6
    stw r31, 0x44(r1)
    stw r31, 0x48(r1)
    stw r31, 0x4c(r1)
    stw r31, 0x50(r1)
    stw r31, 0x54(r1)
    stw r31, 0x58(r1)
    stw r31, 0x5c(r1)
    stw r31, 0x60(r1)
    stw r31, 0x64(r1)
    stw r31, 0x68(r1)
    stw r31, 0x6c(r1)
    stw r31, 0x70(r1)
    stw r31, 0x74(r1)
    stw r31, 0x78(r1)
    stw r31, 0x7c(r1)
    stw r31, 0x80(r1)
    mtctr r0
    cmpwi r8, 0x12
    bge lbl_8007BB58
lbl_8007BB4C:
    stw r31, 0x0(r7)
    addi r7, r7, 0x4
    bdnz lbl_8007BB4C
lbl_8007BB58:
    addi r3, r1, 0x88
    bl fn_8008837C
    lfs f7, lbl_802792C0(r2)
    addi r28, r1, 0x88
    li r0, 0x11
    lwz r6, lbl_8027703C(r13)
    fmr f3, f7
    mr r5, r28
    lfd f6, lbl_802792E8(r2)
    lis r4, 0x4330
    lfs f5, lbl_802792F0(r2)
    lfd f4, lbl_802792B8(r2)
    lfs f1, lbl_802792F4(r2)
    lfs f0, lbl_802792F8(r2)
    mtctr r0
lbl_8007BB94:
    fctiwz f2, f7
    stw r4, 0x168(r1)
    fcmpo cr0, f7, f1
    stfd f2, 0x160(r1)
    lwz r0, 0x164(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x16c(r1)
    lfd f2, 0x168(r1)
    fsubs f2, f2, f4
    fmuls f2, f5, f2
    fctiwz f2, f2
    stfd f2, 0x170(r1)
    lwz r3, 0x174(r1)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    rlwinm r0, r3, 2, 16, 29
    lfsx f2, r6, r0
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fmul f2, f6, f2
    frsp f2, f2
    stfs f2, 0xc(r5)
    stfs f3, 0x10(r5)
    lfsx f2, r6, r0
    fmul f2, f6, f2
    frsp f2, f2
    stfs f2, 0x14(r5)
    cror eq, gt, eq
    bne lbl_8007BC0C
    fsubs f7, f7, f1
lbl_8007BC0C:
    fadds f7, f7, f0
    addi r5, r5, 0xc
    bdnz lbl_8007BB94
    mr r3, r30
    addi r4, r1, 0x10
    bl PSMTXCopy
    lfs f0, 0x2c(r1)
    li r30, 0x0
    fadds f0, f0, f31
    stfs f0, 0x2c(r1)
lbl_8007BC34:
    mr r4, r28
    mr r5, r28
    addi r3, r1, 0x10
    bl PSMTXMultVec
    addi r30, r30, 0x1
    addi r28, r28, 0xc
    cmpwi r30, 0x12
    blt lbl_8007BC34
    li r0, 0x216
    addi r3, r1, 0x88
    stw r0, 0x8(r1)
    addi r4, r1, 0x40
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x12
    li r9, 0x0
    li r10, 0x0
    bl fn_8007DEE4
    li r28, 0x0
lbl_8007BC84:
    addi r0, r28, 0x1
    addi r4, r1, 0x88
    mulli r0, r0, 0xc
    mr r3, r29
    mr r5, r4
    mr r6, r31
    add r5, r5, r0
    bl fn_8007C40C
    addi r28, r28, 0x1
    cmpwi r28, 0x10
    blt lbl_8007BC84
    psq_l f31, 0x198(r1), 0, 0
    lwz r0, 0x1a4(r1)
    lfd f31, 0x190(r1)
    lwz r31, 0x18c(r1)
    lwz r30, 0x188(r1)
    lwz r29, 0x184(r1)
    lwz r28, 0x180(r1)
    mtlr r0
    addi r1, r1, 0x1a0
    blr
}

asm void fn_8007BCD8() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x58(r1)
    fmr f31, f2
    stfd f30, 0x50(r1)
    fmr f30, f1
    stmw r27, 0x3c(r1)
    addi r30, r1, 0x10
    mr r27, r4
    mr r28, r5
    mr r31, r30
    li r29, 0x0
lbl_8007BD0C:
    mr r3, r31
    bl fn_8008837C
    addi r29, r29, 0x1
    addi r31, r31, 0xc
    cmplwi r29, 0x3
    blt lbl_8007BD0C
    stfs f30, 0x24(r1)
    li r31, 0x0
    stfs f31, 0x2c(r1)
lbl_8007BD30:
    mr r3, r27
    mr r4, r30
    mr r5, r30
    bl PSMTXMultVec
    addi r31, r31, 0x1
    addi r30, r30, 0xc
    cmplwi r31, 0x3
    blt lbl_8007BD30
    li r0, 0x300
    mr r4, r28
    stw r0, 0x8(r1)
    addi r3, r1, 0x10
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x3
    li r9, 0x0
    li r10, 0x0
    bl fn_8007E478
    lfd f31, 0x58(r1)
    lfd f30, 0x50(r1)
    lmw r27, 0x3c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8007BD98() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x58(r1)
    fmr f31, f2
    stfd f30, 0x50(r1)
    fmr f30, f1
    stmw r27, 0x3c(r1)
    addi r30, r1, 0x8
    mr r27, r4
    mr r28, r5
    mr r31, r30
    li r29, 0x0
lbl_8007BDCC:
    mr r3, r31
    bl fn_8008837C
    addi r29, r29, 0x1
    addi r31, r31, 0xc
    cmplwi r29, 0x4
    blt lbl_8007BDCC
    stfs f30, 0x1c(r1)
    li r31, 0x0
    stfs f31, 0x24(r1)
lbl_8007BDF0:
    mr r3, r27
    mr r4, r30
    mr r5, r30
    bl PSMTXMultVec
    addi r31, r31, 0x1
    addi r30, r30, 0xc
    cmplwi r31, 0x4
    blt lbl_8007BDF0
    mr r4, r28
    addi r3, r1, 0x8
    li r5, 0x4
    li r6, 0x6
    li r7, 0x300
    bl fn_8007EF7C
    lfd f31, 0x58(r1)
    lfd f30, 0x50(r1)
    lmw r27, 0x3c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8007BE44() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r3, r4
    li r6, 0x6
    stw r0, 0x14(r1)
    mr r0, r5
    li r5, 0x20
    li r7, 0x17
    mr r4, r0
    bl fn_8007DE48
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007BE7C() {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stmw r21, 0xc4(r1)
    mr r21, r4
    mr r30, r7
    mr r31, r8
    addi r27, r1, 0x4c
    addi r25, r1, 0x58
    addi r23, r1, 0x64
    addi r28, r1, 0x88
    addi r26, r1, 0x94
    addi r24, r1, 0xa0
    addi r29, r1, 0x40
    li r22, 0x0
    lfs f4, 0x0(r5)
    stfs f4, 0x40(r1)
    lfs f3, 0x4(r5)
    stfs f3, 0x44(r1)
    lfs f0, 0x8(r5)
    stfs f0, 0x48(r1)
    lfs f2, 0x0(r6)
    stfs f2, 0x4c(r1)
    stfs f3, 0x50(r1)
    stfs f0, 0x54(r1)
    stfs f2, 0x58(r1)
    lfs f1, 0x4(r6)
    stfs f1, 0x5c(r1)
    stfs f0, 0x60(r1)
    stfs f4, 0x64(r1)
    stfs f1, 0x68(r1)
    stfs f0, 0x6c(r1)
    stfs f4, 0x70(r1)
    stfs f3, 0x74(r1)
    stfs f0, 0x78(r1)
    stfs f4, 0x7c(r1)
    stfs f3, 0x80(r1)
    lfs f0, 0x8(r6)
    stfs f0, 0x84(r1)
    stfs f2, 0x88(r1)
    stfs f3, 0x8c(r1)
    stfs f0, 0x90(r1)
    stfs f2, 0x94(r1)
    stfs f1, 0x98(r1)
    stfs f0, 0x9c(r1)
    stfs f4, 0xa0(r1)
    stfs f1, 0xa4(r1)
    stfs f0, 0xa8(r1)
    stfs f4, 0xac(r1)
    stfs f3, 0xb0(r1)
    stfs f0, 0xb4(r1)
lbl_8007BF48:
    mr r3, r21
    mr r4, r29
    mr r5, r29
    bl PSMTXMultVec
    addi r22, r22, 0x1
    addi r29, r29, 0xc
    cmplwi r22, 0xa
    blt lbl_8007BF48
    mr r4, r30
    addi r3, r1, 0x40
    li r5, 0xa
    li r6, 0x6
    li r7, 0x317
    bl fn_8007EF7C
    mr r3, r27
    mr r4, r28
    mr r5, r30
    mr r6, r30
    li r7, 0x6
    li r8, 0x317
    bl fn_8007F378
    mr r3, r25
    mr r4, r26
    mr r5, r30
    mr r6, r30
    li r7, 0x6
    li r8, 0x317
    bl fn_8007F378
    mr r3, r23
    mr r4, r24
    mr r5, r30
    mr r6, r30
    li r7, 0x6
    li r8, 0x317
    bl fn_8007F378
    clrrwi r3, r30, 8
    extrwi r0, r30, 6, 24
    or r30, r3, r0
    b lbl_8007C2AC
lbl_8007BFE4:
    rlwinm. r0, r31, 0, 13, 13
    beq lbl_8007C054
    lfs f11, 0x7c(r1)
    rlwinm r31, r31, 0, 14, 12
    lfs f10, 0x80(r1)
    lfs f9, 0x84(r1)
    lfs f8, 0x88(r1)
    lfs f7, 0x8c(r1)
    lfs f6, 0x90(r1)
    lfs f5, 0xa0(r1)
    lfs f4, 0xa4(r1)
    lfs f3, 0xa8(r1)
    lfs f2, 0x94(r1)
    lfs f1, 0x98(r1)
    lfs f0, 0x9c(r1)
    stfs f11, 0x10(r1)
    stfs f10, 0x14(r1)
    stfs f9, 0x18(r1)
    stfs f8, 0x1c(r1)
    stfs f7, 0x20(r1)
    stfs f6, 0x24(r1)
    stfs f5, 0x28(r1)
    stfs f4, 0x2c(r1)
    stfs f3, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    b lbl_8007C280
lbl_8007C054:
    rlwinm. r0, r31, 0, 14, 14
    beq lbl_8007C0C4
    lfs f11, 0x40(r1)
    rlwinm r31, r31, 0, 15, 13
    lfs f10, 0x44(r1)
    lfs f9, 0x48(r1)
    lfs f8, 0x7c(r1)
    lfs f7, 0x80(r1)
    lfs f6, 0x84(r1)
    lfs f5, 0x64(r1)
    lfs f4, 0x68(r1)
    lfs f3, 0x6c(r1)
    lfs f2, 0xa0(r1)
    lfs f1, 0xa4(r1)
    lfs f0, 0xa8(r1)
    stfs f11, 0x10(r1)
    stfs f10, 0x14(r1)
    stfs f9, 0x18(r1)
    stfs f8, 0x1c(r1)
    stfs f7, 0x20(r1)
    stfs f6, 0x24(r1)
    stfs f5, 0x28(r1)
    stfs f4, 0x2c(r1)
    stfs f3, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    b lbl_8007C280
lbl_8007C0C4:
    rlwinm. r0, r31, 0, 15, 15
    beq lbl_8007C134
    lfs f11, 0x40(r1)
    rlwinm r31, r31, 0, 16, 14
    lfs f10, 0x44(r1)
    lfs f9, 0x48(r1)
    lfs f8, 0x4c(r1)
    lfs f7, 0x50(r1)
    lfs f6, 0x54(r1)
    lfs f5, 0x64(r1)
    lfs f4, 0x68(r1)
    lfs f3, 0x6c(r1)
    lfs f2, 0x58(r1)
    lfs f1, 0x5c(r1)
    lfs f0, 0x60(r1)
    stfs f11, 0x10(r1)
    stfs f10, 0x14(r1)
    stfs f9, 0x18(r1)
    stfs f8, 0x1c(r1)
    stfs f7, 0x20(r1)
    stfs f6, 0x24(r1)
    stfs f5, 0x28(r1)
    stfs f4, 0x2c(r1)
    stfs f3, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    b lbl_8007C280
lbl_8007C134:
    rlwinm. r0, r31, 0, 12, 12
    beq lbl_8007C1A4
    lfs f11, 0x4c(r1)
    rlwinm r31, r31, 0, 13, 11
    lfs f10, 0x50(r1)
    lfs f9, 0x54(r1)
    lfs f8, 0x88(r1)
    lfs f7, 0x8c(r1)
    lfs f6, 0x90(r1)
    lfs f5, 0x58(r1)
    lfs f4, 0x5c(r1)
    lfs f3, 0x60(r1)
    lfs f2, 0x94(r1)
    lfs f1, 0x98(r1)
    lfs f0, 0x9c(r1)
    stfs f11, 0x10(r1)
    stfs f10, 0x14(r1)
    stfs f9, 0x18(r1)
    stfs f8, 0x1c(r1)
    stfs f7, 0x20(r1)
    stfs f6, 0x24(r1)
    stfs f5, 0x28(r1)
    stfs f4, 0x2c(r1)
    stfs f3, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    b lbl_8007C280
lbl_8007C1A4:
    rlwinm. r0, r31, 0, 10, 10
    beq lbl_8007C214
    lfs f11, 0x64(r1)
    rlwinm r31, r31, 0, 11, 9
    lfs f10, 0x68(r1)
    lfs f9, 0x6c(r1)
    lfs f8, 0x58(r1)
    lfs f7, 0x5c(r1)
    lfs f6, 0x60(r1)
    lfs f5, 0xa0(r1)
    lfs f4, 0xa4(r1)
    lfs f3, 0xa8(r1)
    lfs f2, 0x94(r1)
    lfs f1, 0x98(r1)
    lfs f0, 0x9c(r1)
    stfs f11, 0x10(r1)
    stfs f10, 0x14(r1)
    stfs f9, 0x18(r1)
    stfs f8, 0x1c(r1)
    stfs f7, 0x20(r1)
    stfs f6, 0x24(r1)
    stfs f5, 0x28(r1)
    stfs f4, 0x2c(r1)
    stfs f3, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    b lbl_8007C280
lbl_8007C214:
    rlwinm. r0, r31, 0, 11, 11
    beq lbl_8007C280
    lfs f11, 0x40(r1)
    rlwinm r31, r31, 0, 12, 10
    lfs f10, 0x44(r1)
    lfs f9, 0x48(r1)
    lfs f8, 0x4c(r1)
    lfs f7, 0x50(r1)
    lfs f6, 0x54(r1)
    lfs f5, 0x7c(r1)
    lfs f4, 0x80(r1)
    lfs f3, 0x84(r1)
    lfs f2, 0x88(r1)
    lfs f1, 0x8c(r1)
    lfs f0, 0x90(r1)
    stfs f11, 0x10(r1)
    stfs f10, 0x14(r1)
    stfs f9, 0x18(r1)
    stfs f8, 0x1c(r1)
    stfs f7, 0x20(r1)
    stfs f6, 0x24(r1)
    stfs f5, 0x28(r1)
    stfs f4, 0x2c(r1)
    stfs f3, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
lbl_8007C280:
    li r0, 0x317
    mr r4, r30
    stw r0, 0x8(r1)
    addi r3, r1, 0x10
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x4
    li r9, 0x0
    li r10, 0x0
    bl fn_8007E478
lbl_8007C2AC:
    rlwinm. r0, r31, 0, 10, 15
    bne lbl_8007BFE4
    lmw r21, 0xc4(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_8007C2C8() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    mr r31, r4
    fmr f31, f1
    lfs f0, 0xc(r4)
    mr r3, r31
    addi r5, r1, 0x20
    li r4, 0x78
    stfs f0, 0x2c(r1)
    lfs f0, 0x1c(r31)
    stfs f0, 0x30(r1)
    lfs f0, 0x2c(r31)
    stfs f0, 0x34(r1)
    bl fn_80088248
    mr r3, r31
    addi r5, r1, 0x14
    li r4, 0x79
    bl fn_80088248
    mr r3, r31
    addi r5, r1, 0x8
    li r4, 0x7a
    bl fn_80088248
    fmr f1, f31
    addi r3, r1, 0x20
    mr r4, r3
    bl PSQUATScale
    fmr f1, f31
    addi r3, r1, 0x14
    mr r4, r3
    bl PSQUATScale
    fmr f1, f31
    addi r3, r1, 0x8
    mr r4, r3
    bl PSQUATScale
    addi r3, r1, 0x20
    addi r4, r1, 0x2c
    mr r5, r3
    bl PSVECAdd
    addi r3, r1, 0x14
    addi r4, r1, 0x2c
    mr r5, r3
    bl PSVECAdd
    addi r3, r1, 0x8
    addi r4, r1, 0x2c
    mr r5, r3
    bl PSVECAdd
    lis r5, 0xff00
    addi r3, r1, 0x2c
    addi r4, r1, 0x20
    lis r6, 0xff00
    addi r5, r5, 0xff
    li r7, 0x6
    li r8, 0x17
    bl fn_8007F378
    lis r5, 0xff
    addi r3, r1, 0x2c
    addi r4, r1, 0x14
    lis r6, 0xff
    addi r5, r5, 0xff
    li r7, 0x6
    li r8, 0x17
    bl fn_8007F378
    lis r6, 0x1
    addi r3, r1, 0x2c
    addi r4, r1, 0x8
    li r7, 0x6
    subi r5, r6, 0x1
    subi r6, r6, 0x100
    li r8, 0x17
    bl fn_8007F378
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8007C40C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r3, r4
    mr r4, r5
    stw r0, 0x14(r1)
    li r7, 0x6
    mr r5, r6
    li r8, 0x17
    bl fn_8007F378
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007C440() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_8020ADA4@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    addi r31, r4, lbl_8020ADA4@l
    lwz r0, 0x0(r31)
    cmplwi r0, 0x0
    beq lbl_8007C544
    lwz r29, 0x20(r3)
    li r30, 0x0
    lwz r28, 0x24(r3)
    b lbl_8007C530
lbl_8007C474:
    li r0, 0x1
    li r4, 0x0
    and r3, r28, r0
    and r0, r29, r4
    xor r3, r3, r4
    xor r0, r0, r4
    or. r0, r3, r0
    beq lbl_8007C518
    li r3, 0x1
    bl fn_8007F590
    cmpwi r3, 0x0
    beq lbl_8007C4F0
    lwz r0, 0x8(r31)
    cmpw r30, r0
    bne lbl_8007C518
    lwz r0, 0xc(r31)
    cmplwi r0, 0x0
    beq lbl_8007C518
    bl HSD_CObjGetCurrent
    mr r0, r3
    lwz r3, 0xc(r31)
    mr r27, r0
    bl fn_8007F944
    lis r3, lbl_8020ADA4@ha
    li r4, 0x2
    addi r3, r3, lbl_8020ADA4@l
    lwz r3, 0x0(r3)
    bl fn_8007C638
    mr r3, r27
    bl fn_8007F944
    b lbl_8007C518
lbl_8007C4F0:
    lwz r0, 0x4(r31)
    cmpw r30, r0
    bne lbl_8007C518
    lis r3, lbl_8020ADA4@ha
    li r4, 0x2
    addi r3, r3, lbl_8020ADA4@l
    lwz r3, 0x0(r3)
    bl fn_8007C638
    bl HSD_CObjGetCurrent
    stw r3, 0xc(r31)
lbl_8007C518:
    rotrwi r3, r28, 1
    srwi r0, r29, 1
    rlwimi r3, r29, 31, 0, 0
    addi r30, r30, 0x1
    mr r28, r3
    mr r29, r0
lbl_8007C530:
    li r0, 0x0
    xor r3, r28, r0
    xor r0, r29, r0
    or. r0, r3, r0
    bne lbl_8007C474
lbl_8007C544:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8007C558() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, lbl_80277104(r13)
    cmplwi r0, 0x0
    bne lbl_8007C61C
    lis r3, 0x1
    li r4, 0x28
    subi r3, r3, 0x5000
    li r5, 0xff
    bl fn_801D7D88
    lis r4, lbl_80222BA8@ha
    mr r30, r3
    addi r0, r4, lbl_80222BA8@l
    li r4, 0x14
    mr r3, r0
    bl F_LoadMalloc
    mr r31, r3
    bl fn_8007F694
    lis r4, fn_8007F648@ha
    mr r3, r30
    addi r5, r4, fn_8007F648@l
    mr r6, r31
    li r4, 0xe2
    bl fn_801D8F38
    cmplwi r29, 0x0
    beq lbl_8007C5F0
    lis r4, lbl_8020ADA4@ha
    stwu r30, lbl_8020ADA4@l(r4)
    li r3, 0x19
    li r0, 0xa
    stw r3, 0x4(r4)
    stw r0, 0x8(r4)
    b lbl_8007C608
lbl_8007C5F0:
    lis r4, fn_8007C638@ha
    mr r3, r30
    addi r4, r4, fn_8007C638@l
    li r5, 0x19
    li r6, 0xf7
    bl fn_801D8520
lbl_8007C608:
    lis r4, fn_80087B3C@ha
    mr r3, r30
    addi r4, r4, fn_80087B3C@l
    li r5, 0x0
    bl GObj_CreateProcWithCallback
lbl_8007C61C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8007C638() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x2
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    bne lbl_8007C908
    lis r4, lbl_8020AE84@ha
    lwz r29, 0x2c(r3)
    addi r3, r4, lbl_8020AE84@l
    bl fn_80086910
    li r3, 0x0
    bl GXSetCurrentMtx
    li r3, 0x1
    bl fn_8007F590
    cmpwi r3, 0x0
    beq lbl_8007C69C
    lis r3, lbl_8020ADA4@ha
    addi r3, r3, lbl_8020ADA4@l
    lwz r3, 0xc(r3)
    bl HSD_CObjGetViewingMtxPtr
    lwz r31, 0xc(r29)
    mr r29, r3
    b lbl_8007C6AC
lbl_8007C69C:
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetViewingMtxPtr
    lwz r31, 0x4(r29)
    mr r29, r3
lbl_8007C6AC:
    li r30, 0x0
    b lbl_8007C88C
lbl_8007C6B4:
    lbz r0, 0x6(r31)
    cmplwi r0, 0x0
    beq lbl_8007C884
    lhz r3, 0x4(r31)
    bl fn_80085838
    lhz r0, 0x4(r31)
    clrlwi. r3, r0, 24
    beq lbl_8007C6E0
    li r4, -0x1
    bl fn_80085578
    b lbl_8007C6F8
lbl_8007C6E0:
    lwz r0, lbl_802770F0(r13)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8007C6F8
    li r3, 0x14
    li r4, 0x1
    bl fn_80085578
lbl_8007C6F8:
    lbz r0, 0x6(r31)
    cmplwi r0, 0x7
    bgt lbl_8007C884
    lis r3, jumptable_8020BD18@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020BD18@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r31
    mr r4, r29
    mr r5, r30
    bl fn_8007D978
    b lbl_8007C884
    mr r3, r31
    mr r4, r29
    mr r5, r30
    bl fn_8007D860
    b lbl_8007C884
    lhz r0, 0x26(r31)
    cmplwi r0, 0x0
    bne lbl_8007C760
    lbz r0, 0x7(r31)
    rlwinm. r0, r0, 0, 24, 27
    beq lbl_8007C760
    bl fog_disable
lbl_8007C760:
    mr r3, r31
    mr r4, r29
    mr r5, r30
    bl fn_8007D2B8
    lhz r0, 0x26(r31)
    cmplwi r0, 0x0
    bne lbl_8007C884
    lbz r0, 0x7(r31)
    rlwinm. r0, r0, 0, 24, 27
    beq lbl_8007C884
    bl fn_80066ECC
    b lbl_8007C884
    lhz r0, 0x16(r31)
    cmplwi r0, 0x0
    bne lbl_8007C7AC
    lbz r0, 0x7(r31)
    rlwinm. r0, r0, 0, 24, 27
    beq lbl_8007C7AC
    bl fog_disable
lbl_8007C7AC:
    mr r3, r31
    mr r4, r29
    mr r5, r30
    bl fn_8007D0B0
    lhz r0, 0x16(r31)
    cmplwi r0, 0x0
    bne lbl_8007C884
    lbz r0, 0x7(r31)
    rlwinm. r0, r0, 0, 24, 27
    beq lbl_8007C884
    bl fn_80066ECC
    b lbl_8007C884
    lhz r0, 0x16(r31)
    cmplwi r0, 0x0
    bne lbl_8007C7F8
    lbz r0, 0x7(r31)
    rlwinm. r0, r0, 0, 24, 27
    beq lbl_8007C7F8
    bl fog_disable
lbl_8007C7F8:
    mr r3, r31
    mr r4, r29
    mr r5, r30
    bl fn_8007CEA8
    lhz r0, 0x16(r31)
    cmplwi r0, 0x0
    bne lbl_8007C884
    lbz r0, 0x7(r31)
    rlwinm. r0, r0, 0, 24, 27
    beq lbl_8007C884
    bl fn_80066ECC
    b lbl_8007C884
    mr r3, r31
    mr r4, r29
    mr r5, r30
    bl fn_8007CCC8
    b lbl_8007C884
    lhz r0, 0x26(r31)
    cmplwi r0, 0x0
    bne lbl_8007C858
    lbz r0, 0x7(r31)
    rlwinm. r0, r0, 0, 24, 27
    beq lbl_8007C858
    bl fog_disable
lbl_8007C858:
    mr r3, r31
    mr r4, r29
    mr r5, r30
    bl fn_8007C924
    lhz r0, 0x26(r31)
    cmplwi r0, 0x0
    bne lbl_8007C884
    lbz r0, 0x7(r31)
    rlwinm. r0, r0, 0, 24, 27
    beq lbl_8007C884
    bl fn_80066ECC
lbl_8007C884:
    lbz r30, 0x6(r31)
    lwz r31, 0x0(r31)
lbl_8007C88C:
    cmplwi r31, 0x0
    bne lbl_8007C6B4
    li r3, -0x1
    bl HSD_StateInvalidate
    lwz r3, lbl_802770F0(r13)
    li r0, -0x91
    and r3, r3, r0
    rlwinm. r0, r3, 0, 26, 26
    stw r3, lbl_802770F0(r13)
    beq lbl_8007C8E8
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    li r6, 0x2
    li r7, 0x3
    bl GXSetTevSwapModeTable
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 27, 25
    stw r0, lbl_802770F0(r13)
lbl_8007C8E8:
    lwz r0, lbl_802770F0(r13)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8007C908
    li r3, 0x0
    bl GXSetTevDirect
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 26, 24
    stw r0, lbl_802770F0(r13)
lbl_8007C908:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8007C924() {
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
    stw r31, 0x9c(r1)
    stw r30, 0x98(r1)
    stw r29, 0x94(r1)
    stw r28, 0x90(r1)
    lfs f28, lbl_802792C0(r2)
    mr r28, r3
    lwz r30, 0x14(r3)
    mr r31, r4
    fmr f27, f28
    lwz r29, 0x18(r3)
    lhz r3, 0x26(r3)
    bl get_texture_by_id
    lbz r4, 0x7(r28)
    lbz r5, 0x29(r28)
    lbz r6, 0x2a(r28)
    lbz r7, 0x2b(r28)
    bl fn_80085D44
    addi r3, r1, 0x14
    bl PSMTXIdentity
    lfs f1, 0x8(r28)
    addi r3, r1, 0x14
    lfs f2, 0xc(r28)
    lfs f3, 0x10(r28)
    bl fn_800880D4
    addi r4, r1, 0x14
    mr r3, r31
    mr r5, r4
    bl PSMTXConcat
    addi r3, r1, 0x44
    bl PSMTXIdentity
    lfs f2, 0x20(r1)
    addi r3, r1, 0x44
    lfs f1, 0x30(r1)
    li r4, 0x0
    lfs f0, 0x40(r1)
    stfs f2, 0x50(r1)
    stfs f1, 0x60(r1)
    stfs f0, 0x70(r1)
    bl GXLoadPosMtxImm
    lbz r4, 0x24(r28)
    lis r3, 0x4330
    lhz r0, 0x4(r28)
    stw r4, 0x7c(r1)
    lfd f1, lbl_802792D8(r2)
    rlwinm. r0, r0, 0, 21, 21
    stw r3, 0x78(r1)
    lfs f2, lbl_802792F4(r2)
    lfd f0, 0x78(r1)
    lfs f31, 0x20(r28)
    fsubs f0, f0, f1
    fdivs f29, f2, f0
    beq lbl_8007CA58
    cmplwi r29, 0x0
    lfs f30, lbl_802792C0(r2)
    beq lbl_8007CA4C
    lfs f2, 0x1c(r28)
    lfs f1, 0x0(r29)
    lfs f0, 0x4(r29)
    fmuls f28, f2, f1
    fmuls f27, f2, f0
    b lbl_8007CA58
lbl_8007CA4C:
    lfs f0, 0x1c(r28)
    fmr f28, f0
    fmr f27, f0
lbl_8007CA58:
    addi r0, r4, 0x2
    li r3, 0xa0
    clrlwi r5, r0, 16
    li r4, 0x0
    bl GXBegin
    li r31, 0x0
    b lbl_8007CC70
lbl_8007CA74:
    cmpwi r31, 0x0
    beq lbl_8007CB14
    fctiwz f1, f31
    lis r0, 0x4330
    stw r0, 0x80(r1)
    fadds f31, f31, f29
    lfs f0, lbl_802792F4(r2)
    lis r3, 0xcc01
    stfd f1, 0x78(r1)
    fcmpo cr0, f31, f0
    lfd f2, lbl_802792B8(r2)
    lwz r0, 0x7c(r1)
    lfs f3, lbl_802792F0(r2)
    xoris r0, r0, 0x8000
    lwz r5, lbl_8027703C(r13)
    stw r0, 0x84(r1)
    lfs f4, 0x1c(r28)
    lfd f1, 0x80(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fctiwz f1, f1
    stfd f1, 0x88(r1)
    lwz r4, 0x8c(r1)
    addi r0, r4, 0x2
    srawi r6, r0, 2
    rlwinm r0, r6, 2, 16, 29
    lfsx f1, r5, r0
    addi r4, r6, 0x1000
    rlwinm r0, r4, 2, 16, 29
    lfsx f2, r5, r0
    fmuls f1, f4, f1
    fmuls f2, f4, f2
    stfs f1, -0x8000(r3)
    stfs f2, -0x8000(r3)
    lfs f1, lbl_802792C0(r2)
    stfs f1, -0x8000(r3)
    cror eq, gt, eq
    bne lbl_8007CB30
    fsubs f31, f31, f0
    b lbl_8007CB30
lbl_8007CB14:
    lfs f0, lbl_802792C0(r2)
    lis r3, 0xcc01
    stfs f0, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
lbl_8007CB30:
    lhz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8007CB50
    lwz r0, 0x0(r30)
    lis r3, 0xcc01
    addi r30, r30, 0x4
    stw r0, -0x8000(r3)
    b lbl_8007CB58
lbl_8007CB50:
    lis r3, 0xcc01
    stw r30, -0x8000(r3)
lbl_8007CB58:
    lhz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8007CC34
    cmpwi r31, 0x0
    beq lbl_8007CBEC
    fctiwz f1, f30
    lis r0, 0x4330
    stw r0, 0x80(r1)
    fadds f30, f30, f29
    lfs f0, lbl_802792F4(r2)
    stfd f1, 0x88(r1)
    lfd f2, lbl_802792B8(r2)
    fcmpo cr0, f30, f0
    lwz r0, 0x8c(r1)
    lfs f3, lbl_802792F0(r2)
    xoris r0, r0, 0x8000
    lwz r4, lbl_8027703C(r13)
    stw r0, 0x84(r1)
    lfd f1, 0x80(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fctiwz f1, f1
    stfd f1, 0x78(r1)
    lwz r3, 0x7c(r1)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r4, r3
    lfsx f2, r4, r0
    fmuls f1, f28, f1
    fmuls f2, f27, f2
    cror eq, gt, eq
    bne lbl_8007CBF4
    fsubs f30, f30, f0
    b lbl_8007CBF4
lbl_8007CBEC:
    lfs f2, lbl_802792C0(r2)
    fmr f1, f2
lbl_8007CBF4:
    lfs f3, lbl_802792C0(r2)
    addi r3, r1, 0x44
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl fn_800854D0
    lfs f2, 0x10(r1)
    lis r3, 0xcc01
    lfs f1, lbl_802792CC(r2)
    lfs f0, lbl_802792FC(r2)
    fdivs f1, f2, f1
    stfs f1, -0x8000(r3)
    lfs f1, 0xc(r1)
    fdivs f0, f1, f0
    stfs f0, -0x8000(r3)
    b lbl_8007CC6C
lbl_8007CC34:
    cmplwi r29, 0x0
    beq lbl_8007CC58
    lfs f1, 0x4(r29)
    lis r3, 0xcc01
    lfs f0, 0x0(r29)
    addi r29, r29, 0x8
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    b lbl_8007CC6C
lbl_8007CC58:
    lfs f0, lbl_802792C0(r2)
    lis r3, 0xcc01
    stfs f0, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
lbl_8007CC6C:
    addi r31, r31, 0x1
lbl_8007CC70:
    lbz r3, 0x24(r28)
    addi r0, r3, 0x2
    cmpw r31, r0
    blt lbl_8007CA74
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
    lwz r31, 0x9c(r1)
    lwz r30, 0x98(r1)
    lwz r29, 0x94(r1)
    lwz r0, 0xf4(r1)
    lwz r28, 0x90(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_8007CCC8() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    clrlwi r0, r5, 24
    mr r31, r3
    cmplwi r0, 0x1
    mr r30, r4
    beq lbl_8007CD20
    cmplwi r0, 0x2
    beq lbl_8007CD20
    cmplwi r0, 0x6
    beq lbl_8007CD20
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl fn_80085D44
lbl_8007CD20:
    addi r3, r1, 0x8
    bl PSMTXIdentity
    lfs f1, 0x8(r31)
    addi r3, r1, 0x8
    lfs f2, 0xc(r31)
    lfs f3, 0x10(r31)
    bl fn_800880D4
    addi r4, r1, 0x8
    mr r3, r30
    mr r5, r4
    bl PSMTXConcat
    addi r3, r1, 0x38
    bl PSMTXIdentity
    lfs f2, 0x14(r1)
    addi r3, r1, 0x38
    lfs f1, 0x24(r1)
    li r4, 0x0
    lfs f0, 0x34(r1)
    stfs f2, 0x44(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x64(r1)
    bl GXLoadPosMtxImm
    lbz r3, 0x7(r31)
    li r4, 0x5
    bl GXSetLineWidth
    lbz r4, 0x1c(r31)
    lis r0, 0x4330
    stw r0, 0x68(r1)
    li r3, 0xb0
    addi r0, r4, 0x1
    lfd f1, lbl_802792D8(r2)
    stw r4, 0x6c(r1)
    clrlwi r5, r0, 16
    lfs f2, lbl_802792F4(r2)
    li r4, 0x0
    lfd f0, 0x68(r1)
    fsubs f0, f0, f1
    fdivs f31, f2, f0
    bl GXBegin
    lfs f6, lbl_802792C0(r2)
    li r7, 0x0
    lwz r6, lbl_8027703C(r13)
    lis r5, 0x4330
    lfs f4, lbl_802792F0(r2)
    lis r4, 0xcc01
    lfd f3, lbl_802792B8(r2)
    lfs f0, lbl_802792F4(r2)
    b lbl_8007CE78
lbl_8007CDE0:
    fctiwz f1, f6
    stw r5, 0x70(r1)
    lfs f5, 0x18(r31)
    fcmpo cr0, f6, f0
    stfd f1, 0x68(r1)
    lwz r0, 0x6c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x74(r1)
    lfd f1, 0x70(r1)
    fsubs f1, f1, f3
    fmuls f1, f4, f1
    fctiwz f1, f1
    stfd f1, 0x78(r1)
    lwz r3, 0x7c(r1)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    rlwinm r0, r3, 2, 16, 29
    lfsx f1, r6, r0
    addi r3, r3, 0x1000
    rlwinm r0, r3, 2, 16, 29
    lfsx f2, r6, r0
    fmuls f1, f5, f1
    fmuls f2, f5, f2
    stfs f1, -0x8000(r4)
    stfs f2, -0x8000(r4)
    lfs f1, lbl_802792C0(r2)
    stfs f1, -0x8000(r4)
    lwz r0, 0x14(r31)
    stw r0, -0x8000(r4)
    lfs f1, lbl_802792C0(r2)
    stfs f1, -0x8000(r4)
    lfs f1, lbl_802792C0(r2)
    stfs f1, -0x8000(r4)
    cror eq, gt, eq
    bne lbl_8007CE70
    fsubs f6, f6, f0
lbl_8007CE70:
    fadds f6, f6, f31
    addi r7, r7, 0x1
lbl_8007CE78:
    lbz r3, 0x1c(r31)
    addi r0, r3, 0x1
    cmplw r7, r0
    blt lbl_8007CDE0
    psq_l f31, 0x98(r1), 0, 0
    lwz r0, 0xa4(r1)
    lfd f31, 0x90(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8007CEA8() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r26, 0x88(r1)
    mr r28, r3
    mr r26, r4
    lwz r31, 0x8(r3)
    lwz r30, 0xc(r3)
    lwz r29, 0x10(r3)
    lhz r3, 0x16(r3)
    bl get_texture_by_id
    lbz r4, 0x7(r28)
    lbz r5, 0x19(r28)
    lbz r6, 0x1a(r28)
    lbz r7, 0x1b(r28)
    bl fn_80085D44
    lwz r0, 0x1c(r28)
    cmplwi r0, 0x0
    bne lbl_8007CF00
    lwz r0, 0x20(r28)
    cmplwi r0, 0x0
    beq lbl_8007CF50
lbl_8007CF00:
    addi r3, r1, 0x54
    bl PSMTXIdentity
    lwz r4, 0x1c(r28)
    cmplwi r4, 0x0
    beq lbl_8007CF28
    addi r3, r1, 0x14
    bl fn_800761C4
    addi r3, r1, 0x14
    addi r4, r1, 0x54
    bl fn_80075F90
lbl_8007CF28:
    lwz r3, 0x20(r28)
    cmplwi r3, 0x0
    beq lbl_8007CF3C
    addi r4, r1, 0x54
    bl fn_800880E4
lbl_8007CF3C:
    addi r4, r1, 0x54
    mr r3, r26
    mr r5, r4
    bl PSMTXConcat
    b lbl_8007CF5C
lbl_8007CF50:
    mr r3, r26
    addi r4, r1, 0x54
    bl PSMTXCopy
lbl_8007CF5C:
    addi r3, r1, 0x54
    li r4, 0x0
    bl GXLoadPosMtxImm
    lhz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8007CFA0
    cmplwi r29, 0x0
    beq lbl_8007CFA0
    lfs f1, lbl_80279300(r2)
    addi r3, r1, 0x24
    lfs f2, 0x4(r29)
    lfs f3, 0x0(r29)
    bl PSMTXScale
    addi r3, r1, 0x54
    addi r4, r1, 0x24
    mr r5, r3
    bl PSMTXConcat
lbl_8007CFA0:
    lhz r5, 0x14(r28)
    li r3, 0xa0
    li r4, 0x0
    bl GXBegin
    li r26, 0x0
    lis r27, 0xcc01
    b lbl_8007D090
lbl_8007CFBC:
    lfs f2, 0x8(r31)
    lfs f1, 0x4(r31)
    lfs f0, 0x0(r31)
    stfs f0, -0x8000(r27)
    stfs f1, -0x8000(r27)
    stfs f2, -0x8000(r27)
    lhz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8007CFF4
    lwz r0, 0x0(r30)
    lis r3, 0xcc01
    addi r30, r30, 0x4
    stw r0, -0x8000(r3)
    b lbl_8007CFFC
lbl_8007CFF4:
    lis r3, 0xcc01
    stw r30, -0x8000(r3)
lbl_8007CFFC:
    lhz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8007D050
    lfs f1, 0x0(r31)
    addi r3, r1, 0x54
    lfs f2, 0x4(r31)
    addi r4, r1, 0x10
    lfs f3, 0x8(r31)
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl fn_800854D0
    lfs f2, 0x10(r1)
    lis r3, 0xcc01
    lfs f1, lbl_802792CC(r2)
    lfs f0, lbl_802792FC(r2)
    fdivs f1, f2, f1
    stfs f1, -0x8000(r3)
    lfs f1, 0xc(r1)
    fdivs f0, f1, f0
    stfs f0, -0x8000(r3)
    b lbl_8007D088
lbl_8007D050:
    cmplwi r29, 0x0
    beq lbl_8007D074
    lfs f1, 0x4(r29)
    lis r3, 0xcc01
    lfs f0, 0x0(r29)
    addi r29, r29, 0x8
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    b lbl_8007D088
lbl_8007D074:
    lfs f0, lbl_802792C0(r2)
    lis r3, 0xcc01
    stfs f0, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
lbl_8007D088:
    addi r31, r31, 0xc
    addi r26, r26, 0x1
lbl_8007D090:
    lhz r0, 0x14(r28)
    cmplw r26, r0
    blt lbl_8007CFBC
    lmw r26, 0x88(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8007D0B0() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r26, 0x88(r1)
    mr r28, r3
    mr r26, r4
    lwz r31, 0x8(r3)
    lwz r30, 0xc(r3)
    lwz r29, 0x10(r3)
    lhz r3, 0x16(r3)
    bl get_texture_by_id
    lbz r4, 0x7(r28)
    lbz r5, 0x19(r28)
    lbz r6, 0x1a(r28)
    lbz r7, 0x1b(r28)
    bl fn_80085D44
    lwz r0, 0x1c(r28)
    cmplwi r0, 0x0
    bne lbl_8007D108
    lwz r0, 0x20(r28)
    cmplwi r0, 0x0
    beq lbl_8007D158
lbl_8007D108:
    addi r3, r1, 0x54
    bl PSMTXIdentity
    lwz r4, 0x1c(r28)
    cmplwi r4, 0x0
    beq lbl_8007D130
    addi r3, r1, 0x14
    bl fn_800761C4
    addi r3, r1, 0x14
    addi r4, r1, 0x54
    bl fn_80075F90
lbl_8007D130:
    lwz r3, 0x20(r28)
    cmplwi r3, 0x0
    beq lbl_8007D144
    addi r4, r1, 0x54
    bl fn_800880E4
lbl_8007D144:
    addi r4, r1, 0x54
    mr r3, r26
    mr r5, r4
    bl PSMTXConcat
    b lbl_8007D164
lbl_8007D158:
    mr r3, r26
    addi r4, r1, 0x54
    bl PSMTXCopy
lbl_8007D164:
    addi r3, r1, 0x54
    li r4, 0x0
    bl GXLoadPosMtxImm
    lhz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8007D1A8
    cmplwi r29, 0x0
    beq lbl_8007D1A8
    lfs f1, lbl_80279300(r2)
    addi r3, r1, 0x24
    lfs f2, 0x4(r29)
    lfs f3, 0x0(r29)
    bl PSMTXScale
    addi r3, r1, 0x54
    addi r4, r1, 0x24
    mr r5, r3
    bl PSMTXConcat
lbl_8007D1A8:
    lhz r5, 0x14(r28)
    li r3, 0x98
    li r4, 0x0
    bl GXBegin
    li r26, 0x0
    lis r27, 0xcc01
    b lbl_8007D298
lbl_8007D1C4:
    lfs f2, 0x8(r31)
    lfs f1, 0x4(r31)
    lfs f0, 0x0(r31)
    stfs f0, -0x8000(r27)
    stfs f1, -0x8000(r27)
    stfs f2, -0x8000(r27)
    lhz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8007D1FC
    lwz r0, 0x0(r30)
    lis r3, 0xcc01
    addi r30, r30, 0x4
    stw r0, -0x8000(r3)
    b lbl_8007D204
lbl_8007D1FC:
    lis r3, 0xcc01
    stw r30, -0x8000(r3)
lbl_8007D204:
    lhz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8007D258
    lfs f1, 0x0(r31)
    addi r3, r1, 0x54
    lfs f2, 0x4(r31)
    addi r4, r1, 0x10
    lfs f3, 0x8(r31)
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl fn_800854D0
    lfs f2, 0x10(r1)
    lis r3, 0xcc01
    lfs f1, lbl_802792CC(r2)
    lfs f0, lbl_802792FC(r2)
    fdivs f1, f2, f1
    stfs f1, -0x8000(r3)
    lfs f1, 0xc(r1)
    fdivs f0, f1, f0
    stfs f0, -0x8000(r3)
    b lbl_8007D290
lbl_8007D258:
    cmplwi r29, 0x0
    beq lbl_8007D27C
    lfs f1, 0x4(r29)
    lis r3, 0xcc01
    lfs f0, 0x0(r29)
    addi r29, r29, 0x8
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    b lbl_8007D290
lbl_8007D27C:
    lfs f0, lbl_802792C0(r2)
    lis r3, 0xcc01
    stfs f0, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
lbl_8007D290:
    addi r31, r31, 0xc
    addi r26, r26, 0x1
lbl_8007D298:
    lhz r0, 0x14(r28)
    cmplw r26, r0
    blt lbl_8007D1C4
    lmw r26, 0x88(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8007D2B8() {
    nofralloc
    stwu r1, -0x140(r1)
    mflr r0
    stw r0, 0x144(r1)
    stfd f31, 0x130(r1)
    psq_st f31, 0x138(r1), 0, 0
    stfd f30, 0x120(r1)
    psq_st f30, 0x128(r1), 0, 0
    stfd f29, 0x110(r1)
    psq_st f29, 0x118(r1), 0, 0
    stfd f28, 0x100(r1)
    psq_st f28, 0x108(r1), 0, 0
    stw r31, 0xfc(r1)
    stw r30, 0xf8(r1)
    mr r31, r3
    mr r30, r4
    lhz r3, 0x26(r3)
    bl get_texture_by_id
    lbz r4, 0x7(r31)
    lbz r5, 0x29(r31)
    lbz r6, 0x2a(r31)
    lbz r7, 0x2b(r31)
    bl fn_80085D44
    addi r3, r1, 0x2c
    bl PSMTXIdentity
    lfs f1, 0x8(r31)
    addi r3, r1, 0x2c
    lfs f2, 0xc(r31)
    lfs f3, 0x10(r31)
    bl fn_800880D4
    addi r4, r1, 0x2c
    mr r3, r30
    mr r5, r4
    bl PSMTXConcat
    addi r3, r1, 0x8c
    bl PSMTXIdentity
    addi r3, r1, 0xbc
    bl PSMTXIdentity
    addi r3, r1, 0x5c
    bl PSMTXIdentity
    lhz r3, 0x24(r31)
    rlwinm. r0, r3, 0, 24, 26
    beq lbl_8007D410
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8007D398
    lfs f0, 0x4(r30)
    stfs f0, 0x90(r1)
    lfs f0, 0x8(r30)
    stfs f0, 0x94(r1)
    lfs f0, 0x14(r30)
    stfs f0, 0xa0(r1)
    lfs f0, 0x18(r30)
    stfs f0, 0xa4(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0xb0(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0xb4(r1)
lbl_8007D398:
    lhz r3, 0x24(r31)
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_8007D3D8
    lfs f0, 0x0(r30)
    stfs f0, 0x8c(r1)
    lfs f0, 0x8(r30)
    stfs f0, 0x94(r1)
    lfs f0, 0x10(r30)
    stfs f0, 0x9c(r1)
    lfs f0, 0x18(r30)
    stfs f0, 0xa4(r1)
    lfs f0, 0x20(r30)
    stfs f0, 0xac(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0xb4(r1)
    b lbl_8007D410
lbl_8007D3D8:
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_8007D410
    lfs f0, 0x0(r30)
    stfs f0, 0x8c(r1)
    lfs f0, 0x4(r30)
    stfs f0, 0x90(r1)
    lfs f0, 0x10(r30)
    stfs f0, 0x9c(r1)
    lfs f0, 0x14(r30)
    stfs f0, 0xa0(r1)
    lfs f0, 0x20(r30)
    stfs f0, 0xac(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0xb0(r1)
lbl_8007D410:
    lfs f2, 0x2c(r31)
    lfs f1, lbl_802792C0(r2)
    fcmpu cr0, f2, f1
    bne lbl_8007D438
    lfs f0, 0x30(r31)
    fcmpu cr0, f0, f1
    bne lbl_8007D438
    lfs f0, 0x34(r31)
    fcmpu cr0, f0, f1
    beq lbl_8007D4E4
lbl_8007D438:
    lhz r3, 0x24(r31)
    rlwinm. r0, r3, 0, 28, 30
    beq lbl_8007D4E4
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8007D474
    fneg f0, f2
    lfs f1, lbl_80279304(r2)
    addi r3, r1, 0xbc
    li r4, 0x78
    fmuls f1, f1, f0
    bl PSMTXRotRad
    addi r3, r1, 0x5c
    addi r4, r1, 0xbc
    mr r5, r3
    bl PSMTXConcat
lbl_8007D474:
    lhz r0, 0x24(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8007D4AC
    lfs f0, 0x30(r31)
    addi r3, r1, 0xbc
    lfs f1, lbl_80279304(r2)
    li r4, 0x79
    fneg f0, f0
    fmuls f1, f1, f0
    bl PSMTXRotRad
    addi r3, r1, 0x5c
    addi r4, r1, 0xbc
    mr r5, r3
    bl PSMTXConcat
lbl_8007D4AC:
    lhz r0, 0x24(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8007D4E4
    lfs f0, 0x34(r31)
    addi r3, r1, 0xbc
    lfs f1, lbl_80279304(r2)
    li r4, 0x7a
    fneg f0, f0
    fmuls f1, f1, f0
    bl PSMTXRotRad
    addi r3, r1, 0x5c
    addi r4, r1, 0xbc
    mr r5, r3
    bl PSMTXConcat
lbl_8007D4E4:
    addi r4, r1, 0x5c
    addi r3, r1, 0x8c
    mr r5, r4
    bl PSMTXConcat
    lfs f2, 0x38(r1)
    addi r3, r1, 0x5c
    lfs f1, 0x48(r1)
    li r4, 0x0
    lfs f0, 0x58(r1)
    stfs f2, 0x68(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x88(r1)
    bl GXLoadPosMtxImm
    lhz r3, 0x24(r31)
    lfs f0, 0x18(r31)
    clrlwi. r0, r3, 31
    lfs f29, 0x14(r31)
    fneg f28, f0
    beq lbl_8007D550
    lfs f0, lbl_80279308(r2)
    lfs f1, lbl_802792D0(r2)
    fdivs f30, f28, f0
    fmuls f0, f29, f1
    fadds f28, f30, f28
    fneg f31, f0
    fadds f29, f31, f29
    b lbl_8007D558
lbl_8007D550:
    lfs f30, lbl_802792C0(r2)
    fmr f31, f30
lbl_8007D558:
    lhz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8007D6D8
    fmr f1, f31
    lfs f3, lbl_802792C0(r2)
    fmr f2, f30
    addi r3, r1, 0x5c
    addi r4, r1, 0x28
    addi r5, r1, 0x24
    addi r6, r1, 0x8
    bl fn_800854D0
    fmr f1, f29
    lfs f3, lbl_802792C0(r2)
    fmr f2, f30
    addi r3, r1, 0x5c
    addi r4, r1, 0x20
    addi r5, r1, 0x1c
    addi r6, r1, 0x8
    bl fn_800854D0
    fmr f1, f29
    lfs f3, lbl_802792C0(r2)
    fmr f2, f28
    addi r3, r1, 0x5c
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    addi r6, r1, 0x8
    bl fn_800854D0
    fmr f1, f31
    lfs f3, lbl_802792C0(r2)
    fmr f2, f28
    addi r3, r1, 0x5c
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl fn_800854D0
    lfs f0, 0x28(r1)
    lfs f10, lbl_802792CC(r2)
    lfs f5, 0x20(r1)
    lfs f3, 0x18(r1)
    fdivs f9, f0, f10
    lfs f1, 0x10(r1)
    lfs f6, 0x24(r1)
    lfs f8, lbl_802792FC(r2)
    lfs f4, 0x1c(r1)
    lfs f2, 0x14(r1)
    lfs f0, 0xc(r1)
    fdivs f7, f6, f8
    stfs f9, 0x28(r1)
    fdivs f6, f5, f10
    stfs f7, 0x24(r1)
    fdivs f5, f4, f8
    stfs f6, 0x20(r1)
    fdivs f4, f3, f10
    stfs f5, 0x1c(r1)
    fdivs f3, f2, f8
    stfs f4, 0x18(r1)
    fdivs f2, f1, f10
    stfs f3, 0x14(r1)
    fdivs f1, f0, f8
    stfs f2, 0x10(r1)
    stfs f1, 0xc(r1)
    lwz r3, 0x20(r31)
    cmplwi r3, 0x0
    beq lbl_8007D774
    lfs f0, 0x0(r3)
    fmuls f0, f9, f0
    stfs f0, 0x28(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x4(r3)
    fmuls f0, f7, f0
    stfs f0, 0x24(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x0(r3)
    fmuls f0, f6, f0
    stfs f0, 0x20(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x4(r3)
    fmuls f0, f5, f0
    stfs f0, 0x1c(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x0(r3)
    fmuls f0, f4, f0
    stfs f0, 0x18(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x4(r3)
    fmuls f0, f3, f0
    stfs f0, 0x14(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x0(r3)
    fmuls f0, f2, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x4(r3)
    fmuls f0, f1, f0
    stfs f0, 0xc(r1)
    b lbl_8007D774
lbl_8007D6D8:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8007D74C
    lwz r3, 0x20(r31)
    cmplwi r3, 0x0
    beq lbl_8007D74C
    lfs f0, 0x0(r3)
    stfs f0, 0x28(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x4(r3)
    stfs f0, 0x24(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x8(r3)
    stfs f0, 0x20(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0xc(r3)
    stfs f0, 0x1c(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x10(r3)
    stfs f0, 0x18(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x14(r3)
    stfs f0, 0x14(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x18(r3)
    stfs f0, 0x10(r1)
    lwz r3, 0x20(r31)
    lfs f0, 0x1c(r3)
    stfs f0, 0xc(r1)
    b lbl_8007D774
lbl_8007D74C:
    lfs f1, lbl_802792C0(r2)
    lfs f0, lbl_80279300(r2)
    stfs f1, 0x28(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x20(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x14(r1)
    stfs f1, 0x10(r1)
    stfs f0, 0xc(r1)
lbl_8007D774:
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    lis r3, 0xcc01
    stfs f31, -0x8000(r3)
    stfs f30, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
    lwz r0, 0x1c(r31)
    stw r0, -0x8000(r3)
    lfs f0, 0x28(r1)
    stfs f0, -0x8000(r3)
    lfs f0, 0x24(r1)
    stfs f0, -0x8000(r3)
    stfs f29, -0x8000(r3)
    stfs f30, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
    lwz r0, 0x1c(r31)
    stw r0, -0x8000(r3)
    lfs f0, 0x20(r1)
    stfs f0, -0x8000(r3)
    lfs f0, 0x1c(r1)
    stfs f0, -0x8000(r3)
    stfs f29, -0x8000(r3)
    stfs f28, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
    lwz r0, 0x1c(r31)
    stw r0, -0x8000(r3)
    lfs f0, 0x18(r1)
    stfs f0, -0x8000(r3)
    lfs f0, 0x14(r1)
    stfs f0, -0x8000(r3)
    stfs f31, -0x8000(r3)
    stfs f28, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
    lwz r0, 0x1c(r31)
    stw r0, -0x8000(r3)
    lfs f0, 0x10(r1)
    stfs f0, -0x8000(r3)
    lfs f0, 0xc(r1)
    stfs f0, -0x8000(r3)
    psq_l f31, 0x138(r1), 0, 0
    lfd f31, 0x130(r1)
    psq_l f30, 0x128(r1), 0, 0
    lfd f30, 0x120(r1)
    psq_l f29, 0x118(r1), 0, 0
    lfd f29, 0x110(r1)
    psq_l f28, 0x108(r1), 0, 0
    lfd f28, 0x100(r1)
    lwz r31, 0xfc(r1)
    lwz r0, 0x144(r1)
    lwz r30, 0xf8(r1)
    mtlr r0
    addi r1, r1, 0x140
    blr
}

asm void fn_8007D860() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    clrlwi r0, r5, 24
    cmplwi r0, 0x1
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r31, 0x8(r3)
    lwz r30, 0xc(r3)
    beq lbl_8007D8C0
    cmplwi r0, 0x2
    beq lbl_8007D8C0
    cmplwi r0, 0x6
    beq lbl_8007D8C0
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl fn_80085D44
lbl_8007D8C0:
    mr r3, r29
    li r4, 0x0
    bl GXLoadPosMtxImm
    lbz r3, 0x7(r28)
    li r4, 0x5
    bl GXSetLineWidth
    lhz r5, 0x10(r28)
    li r3, 0xb0
    li r4, 0x0
    bl GXBegin
    li r5, 0x0
    lis r4, 0xcc01
    b lbl_8007D94C
lbl_8007D8F4:
    lfs f2, 0x8(r31)
    lfs f1, 0x4(r31)
    lfs f0, 0x0(r31)
    addi r31, r31, 0xc
    stfs f0, -0x8000(r4)
    stfs f1, -0x8000(r4)
    stfs f2, -0x8000(r4)
    lhz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8007D930
    lwz r0, 0x0(r30)
    lis r3, 0xcc01
    addi r30, r30, 0x4
    stw r0, -0x8000(r3)
    b lbl_8007D938
lbl_8007D930:
    lis r3, 0xcc01
    stw r30, -0x8000(r3)
lbl_8007D938:
    lfs f0, lbl_802792C0(r2)
    addi r5, r5, 0x1
    stfs f0, -0x8000(r4)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r4)
lbl_8007D94C:
    lhz r0, 0x10(r28)
    cmplw r5, r0
    blt lbl_8007D8F4
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8007D978() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    clrlwi r0, r5, 24
    cmplwi r0, 0x1
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_8007D9C8
    cmplwi r0, 0x2
    beq lbl_8007D9C8
    cmplwi r0, 0x6
    beq lbl_8007D9C8
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl fn_80085D44
lbl_8007D9C8:
    mr r3, r31
    li r4, 0x0
    bl GXLoadPosMtxImm
    lbz r3, 0x7(r30)
    li r4, 0x5
    bl GXSetLineWidth
    li r3, 0xa8
    li r4, 0x0
    li r5, 0x2
    bl GXBegin
    lfs f2, 0x10(r30)
    lis r3, 0xcc01
    lfs f1, 0xc(r30)
    lfs f0, 0x8(r30)
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stfs f2, -0x8000(r3)
    lwz r0, 0x20(r30)
    stw r0, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
    lfs f2, 0x1c(r30)
    lfs f1, 0x18(r30)
    lfs f0, 0x14(r30)
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stfs f2, -0x8000(r3)
    lwz r0, 0x24(r30)
    stw r0, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
    lfs f0, lbl_802792C0(r2)
    stfs f0, -0x8000(r3)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007DA6C() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stmw r18, 0x8(r1)
    fmr f30, f1
    mr r18, r3
    fmr f31, f2
    mr r23, r4
    mr r24, r5
    mr r25, r6
    mr r26, r7
    mr r27, r8
    mr r28, r9
    li r3, 0x7
    bl fn_8007F490
    mr. r29, r3
    beq lbl_8007DE20
    lfs f0, 0x0(r18)
    rlwinm. r0, r28, 0, 22, 22
    clrlwi r31, r28, 16
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r18)
    stfs f0, 0xc(r29)
    lfs f0, 0x8(r18)
    stfs f0, 0x10(r29)
    beq lbl_8007DDF0
    rlwinm. r0, r31, 0, 23, 23
    bne lbl_8007DC14
    clrlwi r3, r25, 24
    li r4, 0x0
    addi r30, r3, 0x2
    slwi r3, r30, 2
    bl fn_8008515C
    stw r3, 0x14(r29)
    lwz r0, 0x14(r29)
    cmplwi r0, 0x0
    bne lbl_8007DB20
    li r0, 0x0
    mr r3, r29
    stb r0, 0x6(r29)
    b lbl_8007DE24
lbl_8007DB20:
    cmplwi r30, 0x0
    li r5, 0x0
    ble lbl_8007DC18
    cmplwi r30, 0x8
    subi r6, r30, 0x8
    ble lbl_8007DBE0
    addi r0, r6, 0x7
    mr r3, r23
    srwi r0, r0, 3
    li r4, 0x0
    mtctr r0
    cmplwi r6, 0x0
    ble lbl_8007DBE0
lbl_8007DB54:
    lwz r0, 0x0(r3)
    addi r11, r4, 0x4
    lwz r6, 0x14(r29)
    addi r10, r4, 0x8
    addi r9, r4, 0xc
    addi r8, r4, 0x10
    stwx r0, r6, r4
    addi r7, r4, 0x14
    addi r6, r4, 0x18
    addi r0, r4, 0x1c
    lwz r18, 0x4(r3)
    addi r4, r4, 0x20
    lwz r12, 0x14(r29)
    addi r5, r5, 0x8
    stwx r18, r12, r11
    lwz r12, 0x8(r3)
    lwz r11, 0x14(r29)
    stwx r12, r11, r10
    lwz r11, 0xc(r3)
    lwz r10, 0x14(r29)
    stwx r11, r10, r9
    lwz r10, 0x10(r3)
    lwz r9, 0x14(r29)
    stwx r10, r9, r8
    lwz r9, 0x14(r3)
    lwz r8, 0x14(r29)
    stwx r9, r8, r7
    lwz r8, 0x18(r3)
    lwz r7, 0x14(r29)
    stwx r8, r7, r6
    lwz r7, 0x1c(r3)
    addi r3, r3, 0x20
    lwz r6, 0x14(r29)
    stwx r7, r6, r0
    bdnz lbl_8007DB54
lbl_8007DBE0:
    slwi r6, r5, 2
    subf r0, r5, r30
    add r4, r23, r6
    mtctr r0
    cmplw r5, r30
    bge lbl_8007DC18
lbl_8007DBF8:
    lwz r0, 0x0(r4)
    addi r4, r4, 0x4
    lwz r3, 0x14(r29)
    stwx r0, r3, r6
    addi r6, r6, 0x4
    bdnz lbl_8007DBF8
    b lbl_8007DC18
lbl_8007DC14:
    stw r23, 0x14(r29)
lbl_8007DC18:
    cmplwi r24, 0x0
    beq lbl_8007DDE4
    rlwinm. r0, r31, 0, 21, 21
    li r31, 0x1
    bne lbl_8007DC34
    clrlwi r3, r25, 24
    addi r31, r3, 0x2
lbl_8007DC34:
    slwi r3, r31, 3
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0x18(r29)
    lwz r0, 0x18(r29)
    cmplwi r0, 0x0
    bne lbl_8007DC60
    li r0, 0x0
    mr r3, r29
    stb r0, 0x6(r29)
    b lbl_8007DE24
lbl_8007DC60:
    cmplwi r31, 0x0
    li r5, 0x0
    ble lbl_8007DDF8
    cmplwi r31, 0x8
    subi r6, r31, 0x8
    ble lbl_8007DDA0
    addi r0, r6, 0x7
    mr r3, r24
    srwi r0, r0, 3
    mr r4, r5
    mtctr r0
    cmplwi r6, 0x0
    ble lbl_8007DDA0
lbl_8007DC94:
    lfs f0, 0x0(r3)
    addi r0, r4, 0x4
    lwz r6, 0x18(r29)
    addi r19, r4, 0x8
    addi r20, r4, 0xc
    addi r21, r4, 0x10
    stfsx f0, r6, r4
    addi r22, r4, 0x14
    addi r30, r4, 0x18
    addi r23, r4, 0x1c
    lfs f0, 0x4(r3)
    addi r12, r4, 0x20
    lwz r6, 0x18(r29)
    addi r11, r4, 0x24
    addi r10, r4, 0x28
    addi r9, r4, 0x2c
    stfsx f0, r6, r0
    addi r8, r4, 0x30
    addi r7, r4, 0x34
    addi r6, r4, 0x38
    lfs f0, 0x8(r3)
    addi r0, r4, 0x3c
    lwz r18, 0x18(r29)
    addi r4, r4, 0x40
    addi r5, r5, 0x8
    stfsx f0, r18, r19
    lfs f0, 0xc(r3)
    lwz r19, 0x18(r29)
    stfsx f0, r19, r20
    lfs f0, 0x10(r3)
    lwz r20, 0x18(r29)
    stfsx f0, r20, r21
    lfs f0, 0x14(r3)
    lwz r21, 0x18(r29)
    stfsx f0, r21, r22
    lfs f0, 0x18(r3)
    lwz r22, 0x18(r29)
    stfsx f0, r22, r30
    lfs f0, 0x1c(r3)
    lwz r30, 0x18(r29)
    stfsx f0, r30, r23
    lfs f0, 0x20(r3)
    lwz r23, 0x18(r29)
    stfsx f0, r23, r12
    lfs f0, 0x24(r3)
    lwz r12, 0x18(r29)
    stfsx f0, r12, r11
    lfs f0, 0x28(r3)
    lwz r11, 0x18(r29)
    stfsx f0, r11, r10
    lfs f0, 0x2c(r3)
    lwz r10, 0x18(r29)
    stfsx f0, r10, r9
    lfs f0, 0x30(r3)
    lwz r9, 0x18(r29)
    stfsx f0, r9, r8
    lfs f0, 0x34(r3)
    lwz r8, 0x18(r29)
    stfsx f0, r8, r7
    lfs f0, 0x38(r3)
    lwz r7, 0x18(r29)
    stfsx f0, r7, r6
    lfs f0, 0x3c(r3)
    addi r3, r3, 0x40
    lwz r6, 0x18(r29)
    stfsx f0, r6, r0
    bdnz lbl_8007DC94
lbl_8007DDA0:
    slwi r6, r5, 3
    subf r0, r5, r31
    add r4, r24, r6
    mtctr r0
    cmplw r5, r31
    bge lbl_8007DDF8
lbl_8007DDB8:
    lfs f0, 0x0(r4)
    addi r0, r6, 0x4
    lwz r3, 0x18(r29)
    stfsx f0, r3, r6
    addi r6, r6, 0x8
    lfs f0, 0x4(r4)
    addi r4, r4, 0x8
    lwz r3, 0x18(r29)
    stfsx f0, r3, r0
    bdnz lbl_8007DDB8
    b lbl_8007DDF8
lbl_8007DDE4:
    li r0, 0x0
    stw r0, 0x18(r29)
    b lbl_8007DDF8
lbl_8007DDF0:
    stw r23, 0x14(r29)
    stw r24, 0x18(r29)
lbl_8007DDF8:
    stfs f30, 0x1c(r29)
    srwi r0, r26, 24
    mr r3, r29
    stfs f31, 0x20(r29)
    stb r25, 0x24(r29)
    sth r26, 0x26(r29)
    stw r27, 0x28(r29)
    sth r28, 0x4(r29)
    stb r0, 0x7(r29)
    bl fn_8007F410
lbl_8007DE20:
    mr r3, r29
lbl_8007DE24:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    lmw r18, 0x8(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8007DE48() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stmw r26, 0x8(r1)
    fmr f31, f1
    mr r26, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    mr r30, r7
    li r3, 0x6
    bl fn_8007F490
    mr. r31, r3
    beq lbl_8007DEC4
    lfs f0, 0x0(r26)
    li r0, 0x0
    stfs f0, 0x8(r31)
    lfs f0, 0x4(r26)
    stfs f0, 0xc(r31)
    lfs f0, 0x8(r26)
    stfs f0, 0x10(r31)
    stw r27, 0x14(r31)
    stfs f31, 0x18(r31)
    stb r28, 0x1c(r31)
    stb r29, 0x7(r31)
    sth r30, 0x4(r31)
    stb r0, 0x1d(r31)
    sth r0, 0x1e(r31)
    bl fn_8007F410
lbl_8007DEC4:
    mr r3, r31
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    lmw r26, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8007DEE4() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    lhz r0, 0x7a(r1)
    stmw r14, 0x28(r1)
    mr r29, r5
    mr r14, r6
    stw r3, 0x8(r1)
    li r3, 0x5
    stw r4, 0xc(r1)
    stw r7, 0x10(r1)
    sth r8, 0x14(r1)
    stw r9, 0x18(r1)
    stw r10, 0x1c(r1)
    bl fn_8007F490
    mr. r30, r3
    beq lbl_8007E460
    lhz r0, 0x7a(r1)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8007E410
    lhz r31, 0x14(r1)
    li r4, 0x0
    mulli r3, r31, 0xc
    bl fn_8008515C
    stw r3, 0x8(r30)
    lwz r0, 0x8(r30)
    cmplwi r0, 0x0
    bne lbl_8007DF64
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007E464
lbl_8007DF64:
    cmplwi r31, 0x0
    li r6, 0x0
    ble lbl_8007E178
    cmplwi r31, 0x8
    subi r3, r31, 0x8
    ble lbl_8007E124
    addi r0, r3, 0x7
    lwz r4, 0x8(r1)
    srwi r0, r0, 3
    li r5, 0x0
    mtctr r0
    cmplwi r3, 0x0
    ble lbl_8007E124
lbl_8007DF98:
    lfs f0, 0x0(r4)
    addi r3, r5, 0x4
    lwz r7, 0x8(r30)
    addi r0, r5, 0x8
    addi r15, r5, 0xc
    addi r16, r5, 0x10
    stfsx f0, r7, r5
    addi r17, r5, 0x14
    addi r18, r5, 0x18
    addi r19, r5, 0x1c
    lfs f0, 0x4(r4)
    addi r20, r5, 0x20
    lwz r7, 0x8(r30)
    addi r21, r5, 0x24
    addi r22, r5, 0x28
    addi r23, r5, 0x2c
    stfsx f0, r7, r3
    addi r24, r5, 0x30
    addi r25, r5, 0x34
    addi r26, r5, 0x38
    lfs f0, 0x8(r4)
    addi r27, r5, 0x3c
    lwz r3, 0x8(r30)
    addi r28, r5, 0x40
    addi r12, r5, 0x44
    addi r11, r5, 0x48
    stfsx f0, r3, r0
    addi r10, r5, 0x4c
    addi r9, r5, 0x50
    addi r8, r5, 0x54
    lfs f0, 0xc(r4)
    addi r7, r5, 0x58
    lwz r3, 0x8(r30)
    addi r0, r5, 0x5c
    addi r6, r6, 0x8
    addi r5, r5, 0x60
    stfsx f0, r3, r15
    lfs f0, 0x10(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r16
    lfs f0, 0x14(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r17
    lfs f0, 0x18(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r18
    lfs f0, 0x1c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r19
    lfs f0, 0x20(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r20
    lfs f0, 0x24(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r21
    lfs f0, 0x28(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r22
    lfs f0, 0x2c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r23
    lfs f0, 0x30(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r24
    lfs f0, 0x34(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r25
    lfs f0, 0x38(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r26
    lfs f0, 0x3c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r27
    lfs f0, 0x40(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r28
    lfs f0, 0x44(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r12
    lfs f0, 0x48(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r11
    lfs f0, 0x4c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r10
    lfs f0, 0x50(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r9
    lfs f0, 0x54(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r8
    lfs f0, 0x58(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r7
    lfs f0, 0x5c(r4)
    addi r4, r4, 0x60
    lwz r3, 0x8(r30)
    stfsx f0, r3, r0
    bdnz lbl_8007DF98
lbl_8007E124:
    mulli r7, r6, 0xc
    lwz r0, 0x8(r1)
    subf r3, r6, r31
    add r5, r0, r7
    mtctr r3
    cmplw r6, r31
    bge lbl_8007E178
lbl_8007E140:
    lfs f0, 0x0(r5)
    addi r3, r7, 0x4
    lwz r4, 0x8(r30)
    addi r0, r7, 0x8
    stfsx f0, r4, r7
    addi r7, r7, 0xc
    lfs f0, 0x4(r5)
    lwz r4, 0x8(r30)
    stfsx f0, r4, r3
    lfs f0, 0x8(r5)
    addi r5, r5, 0xc
    lwz r3, 0x8(r30)
    stfsx f0, r3, r0
    bdnz lbl_8007E140
lbl_8007E178:
    lhz r0, 0x7a(r1)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8007E2A8
    slwi r3, r31, 2
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0xc(r30)
    lwz r0, 0xc(r30)
    cmplwi r0, 0x0
    bne lbl_8007E1B0
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007E464
lbl_8007E1B0:
    cmplwi r31, 0x0
    li r5, 0x0
    ble lbl_8007E2B0
    cmplwi r31, 0x8
    subi r6, r31, 0x8
    ble lbl_8007E270
    addi r0, r6, 0x7
    lwz r3, 0xc(r1)
    srwi r0, r0, 3
    mr r4, r5
    mtctr r0
    cmplwi r6, 0x0
    ble lbl_8007E270
lbl_8007E1E4:
    lwz r0, 0x0(r3)
    addi r11, r4, 0x4
    lwz r6, 0xc(r30)
    addi r10, r4, 0x8
    addi r9, r4, 0xc
    addi r8, r4, 0x10
    stwx r0, r6, r4
    addi r7, r4, 0x14
    addi r6, r4, 0x18
    addi r0, r4, 0x1c
    lwz r15, 0x4(r3)
    addi r4, r4, 0x20
    lwz r12, 0xc(r30)
    addi r5, r5, 0x8
    stwx r15, r12, r11
    lwz r12, 0x8(r3)
    lwz r11, 0xc(r30)
    stwx r12, r11, r10
    lwz r11, 0xc(r3)
    lwz r10, 0xc(r30)
    stwx r11, r10, r9
    lwz r10, 0x10(r3)
    lwz r9, 0xc(r30)
    stwx r10, r9, r8
    lwz r9, 0x14(r3)
    lwz r8, 0xc(r30)
    stwx r9, r8, r7
    lwz r8, 0x18(r3)
    lwz r7, 0xc(r30)
    stwx r8, r7, r6
    lwz r7, 0x1c(r3)
    addi r3, r3, 0x20
    lwz r6, 0xc(r30)
    stwx r7, r6, r0
    bdnz lbl_8007E1E4
lbl_8007E270:
    lwz r0, 0xc(r1)
    slwi r6, r5, 2
    subf r3, r5, r31
    add r4, r0, r6
    mtctr r3
    cmplw r5, r31
    bge lbl_8007E2B0
lbl_8007E28C:
    lwz r0, 0x0(r4)
    addi r4, r4, 0x4
    lwz r3, 0xc(r30)
    stwx r0, r3, r6
    addi r6, r6, 0x4
    bdnz lbl_8007E28C
    b lbl_8007E2B0
lbl_8007E2A8:
    lwz r0, 0xc(r1)
    stw r0, 0xc(r30)
lbl_8007E2B0:
    cmplwi r29, 0x0
    beq lbl_8007E344
    li r3, 0x20
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0x10(r30)
    lwz r3, 0x10(r30)
    cmplwi r3, 0x0
    bne lbl_8007E2E4
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007E464
lbl_8007E2E4:
    lfs f0, 0x0(r29)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0xc(r3)
    lfs f0, 0x10(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x10(r3)
    lfs f0, 0x14(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x14(r3)
    lfs f0, 0x18(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x18(r3)
    lfs f0, 0x1c(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x1c(r3)
    b lbl_8007E34C
lbl_8007E344:
    li r0, 0x0
    stw r0, 0x10(r30)
lbl_8007E34C:
    cmplwi r14, 0x0
    beq lbl_8007E3A4
    li r3, 0x10
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0x1c(r30)
    lwz r3, 0x1c(r30)
    cmplwi r3, 0x0
    bne lbl_8007E380
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007E464
lbl_8007E380:
    lfs f0, 0x0(r14)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r14)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r14)
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r14)
    stfs f0, 0xc(r3)
    b lbl_8007E3AC
lbl_8007E3A4:
    li r0, 0x0
    stw r0, 0x1c(r30)
lbl_8007E3AC:
    lwz r0, 0x10(r1)
    cmplwi r0, 0x0
    beq lbl_8007E404
    li r3, 0xc
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0x20(r30)
    lwz r4, 0x20(r30)
    cmplwi r4, 0x0
    bne lbl_8007E3E4
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007E464
lbl_8007E3E4:
    lwz r3, 0x10(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0x0(r4)
    lfs f0, 0x4(r3)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r3)
    stfs f0, 0x8(r4)
    b lbl_8007E430
lbl_8007E404:
    li r0, 0x0
    stw r0, 0x20(r30)
    b lbl_8007E430
lbl_8007E410:
    lwz r0, 0x8(r1)
    stw r0, 0x8(r30)
    lwz r0, 0xc(r1)
    stw r0, 0xc(r30)
    lwz r0, 0x10(r1)
    stw r29, 0x10(r30)
    stw r14, 0x1c(r30)
    stw r0, 0x20(r30)
lbl_8007E430:
    lhz r0, 0x14(r1)
    mr r3, r30
    sth r0, 0x14(r30)
    lwz r0, 0x18(r1)
    srwi r4, r0, 24
    sth r0, 0x16(r30)
    lwz r0, 0x1c(r1)
    stw r0, 0x18(r30)
    lhz r0, 0x7a(r1)
    sth r0, 0x4(r30)
    stb r4, 0x7(r30)
    bl fn_8007F410
lbl_8007E460:
    mr r3, r30
lbl_8007E464:
    lmw r14, 0x28(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_8007E478() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    lhz r0, 0x7a(r1)
    stmw r14, 0x28(r1)
    mr r29, r5
    mr r14, r6
    stw r3, 0x8(r1)
    li r3, 0x4
    stw r4, 0xc(r1)
    stw r7, 0x10(r1)
    sth r8, 0x14(r1)
    stw r9, 0x18(r1)
    stw r10, 0x1c(r1)
    bl fn_8007F490
    mr. r30, r3
    beq lbl_8007E9F4
    lhz r0, 0x7a(r1)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8007E9A4
    lhz r31, 0x14(r1)
    li r4, 0x0
    mulli r3, r31, 0xc
    bl fn_8008515C
    stw r3, 0x8(r30)
    lwz r0, 0x8(r30)
    cmplwi r0, 0x0
    bne lbl_8007E4F8
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007E9F8
lbl_8007E4F8:
    cmplwi r31, 0x0
    li r6, 0x0
    ble lbl_8007E70C
    cmplwi r31, 0x8
    subi r3, r31, 0x8
    ble lbl_8007E6B8
    addi r0, r3, 0x7
    lwz r4, 0x8(r1)
    srwi r0, r0, 3
    li r5, 0x0
    mtctr r0
    cmplwi r3, 0x0
    ble lbl_8007E6B8
lbl_8007E52C:
    lfs f0, 0x0(r4)
    addi r3, r5, 0x4
    lwz r7, 0x8(r30)
    addi r0, r5, 0x8
    addi r15, r5, 0xc
    addi r16, r5, 0x10
    stfsx f0, r7, r5
    addi r17, r5, 0x14
    addi r18, r5, 0x18
    addi r19, r5, 0x1c
    lfs f0, 0x4(r4)
    addi r20, r5, 0x20
    lwz r7, 0x8(r30)
    addi r21, r5, 0x24
    addi r22, r5, 0x28
    addi r23, r5, 0x2c
    stfsx f0, r7, r3
    addi r24, r5, 0x30
    addi r25, r5, 0x34
    addi r26, r5, 0x38
    lfs f0, 0x8(r4)
    addi r27, r5, 0x3c
    lwz r3, 0x8(r30)
    addi r28, r5, 0x40
    addi r12, r5, 0x44
    addi r11, r5, 0x48
    stfsx f0, r3, r0
    addi r10, r5, 0x4c
    addi r9, r5, 0x50
    addi r8, r5, 0x54
    lfs f0, 0xc(r4)
    addi r7, r5, 0x58
    lwz r3, 0x8(r30)
    addi r0, r5, 0x5c
    addi r6, r6, 0x8
    addi r5, r5, 0x60
    stfsx f0, r3, r15
    lfs f0, 0x10(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r16
    lfs f0, 0x14(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r17
    lfs f0, 0x18(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r18
    lfs f0, 0x1c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r19
    lfs f0, 0x20(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r20
    lfs f0, 0x24(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r21
    lfs f0, 0x28(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r22
    lfs f0, 0x2c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r23
    lfs f0, 0x30(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r24
    lfs f0, 0x34(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r25
    lfs f0, 0x38(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r26
    lfs f0, 0x3c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r27
    lfs f0, 0x40(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r28
    lfs f0, 0x44(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r12
    lfs f0, 0x48(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r11
    lfs f0, 0x4c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r10
    lfs f0, 0x50(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r9
    lfs f0, 0x54(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r8
    lfs f0, 0x58(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r7
    lfs f0, 0x5c(r4)
    addi r4, r4, 0x60
    lwz r3, 0x8(r30)
    stfsx f0, r3, r0
    bdnz lbl_8007E52C
lbl_8007E6B8:
    mulli r7, r6, 0xc
    lwz r0, 0x8(r1)
    subf r3, r6, r31
    add r5, r0, r7
    mtctr r3
    cmplw r6, r31
    bge lbl_8007E70C
lbl_8007E6D4:
    lfs f0, 0x0(r5)
    addi r3, r7, 0x4
    lwz r4, 0x8(r30)
    addi r0, r7, 0x8
    stfsx f0, r4, r7
    addi r7, r7, 0xc
    lfs f0, 0x4(r5)
    lwz r4, 0x8(r30)
    stfsx f0, r4, r3
    lfs f0, 0x8(r5)
    addi r5, r5, 0xc
    lwz r3, 0x8(r30)
    stfsx f0, r3, r0
    bdnz lbl_8007E6D4
lbl_8007E70C:
    lhz r0, 0x7a(r1)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8007E83C
    slwi r3, r31, 2
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0xc(r30)
    lwz r0, 0xc(r30)
    cmplwi r0, 0x0
    bne lbl_8007E744
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007E9F8
lbl_8007E744:
    cmplwi r31, 0x0
    li r5, 0x0
    ble lbl_8007E844
    cmplwi r31, 0x8
    subi r6, r31, 0x8
    ble lbl_8007E804
    addi r0, r6, 0x7
    lwz r3, 0xc(r1)
    srwi r0, r0, 3
    mr r4, r5
    mtctr r0
    cmplwi r6, 0x0
    ble lbl_8007E804
lbl_8007E778:
    lwz r0, 0x0(r3)
    addi r11, r4, 0x4
    lwz r6, 0xc(r30)
    addi r10, r4, 0x8
    addi r9, r4, 0xc
    addi r8, r4, 0x10
    stwx r0, r6, r4
    addi r7, r4, 0x14
    addi r6, r4, 0x18
    addi r0, r4, 0x1c
    lwz r15, 0x4(r3)
    addi r4, r4, 0x20
    lwz r12, 0xc(r30)
    addi r5, r5, 0x8
    stwx r15, r12, r11
    lwz r12, 0x8(r3)
    lwz r11, 0xc(r30)
    stwx r12, r11, r10
    lwz r11, 0xc(r3)
    lwz r10, 0xc(r30)
    stwx r11, r10, r9
    lwz r10, 0x10(r3)
    lwz r9, 0xc(r30)
    stwx r10, r9, r8
    lwz r9, 0x14(r3)
    lwz r8, 0xc(r30)
    stwx r9, r8, r7
    lwz r8, 0x18(r3)
    lwz r7, 0xc(r30)
    stwx r8, r7, r6
    lwz r7, 0x1c(r3)
    addi r3, r3, 0x20
    lwz r6, 0xc(r30)
    stwx r7, r6, r0
    bdnz lbl_8007E778
lbl_8007E804:
    lwz r0, 0xc(r1)
    slwi r6, r5, 2
    subf r3, r5, r31
    add r4, r0, r6
    mtctr r3
    cmplw r5, r31
    bge lbl_8007E844
lbl_8007E820:
    lwz r0, 0x0(r4)
    addi r4, r4, 0x4
    lwz r3, 0xc(r30)
    stwx r0, r3, r6
    addi r6, r6, 0x4
    bdnz lbl_8007E820
    b lbl_8007E844
lbl_8007E83C:
    lwz r0, 0xc(r1)
    stw r0, 0xc(r30)
lbl_8007E844:
    cmplwi r29, 0x0
    beq lbl_8007E8D8
    li r3, 0x20
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0x10(r30)
    lwz r3, 0x10(r30)
    cmplwi r3, 0x0
    bne lbl_8007E878
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007E9F8
lbl_8007E878:
    lfs f0, 0x0(r29)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0xc(r3)
    lfs f0, 0x10(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x10(r3)
    lfs f0, 0x14(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x14(r3)
    lfs f0, 0x18(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x18(r3)
    lfs f0, 0x1c(r29)
    lwz r3, 0x10(r30)
    stfs f0, 0x1c(r3)
    b lbl_8007E8E0
lbl_8007E8D8:
    li r0, 0x0
    stw r0, 0x10(r30)
lbl_8007E8E0:
    cmplwi r14, 0x0
    beq lbl_8007E938
    li r3, 0x10
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0x1c(r30)
    lwz r3, 0x1c(r30)
    cmplwi r3, 0x0
    bne lbl_8007E914
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007E9F8
lbl_8007E914:
    lfs f0, 0x0(r14)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r14)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r14)
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r14)
    stfs f0, 0xc(r3)
    b lbl_8007E940
lbl_8007E938:
    li r0, 0x0
    stw r0, 0x1c(r30)
lbl_8007E940:
    lwz r0, 0x10(r1)
    cmplwi r0, 0x0
    beq lbl_8007E998
    li r3, 0xc
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0x20(r30)
    lwz r4, 0x20(r30)
    cmplwi r4, 0x0
    bne lbl_8007E978
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007E9F8
lbl_8007E978:
    lwz r3, 0x10(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0x0(r4)
    lfs f0, 0x4(r3)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r3)
    stfs f0, 0x8(r4)
    b lbl_8007E9C4
lbl_8007E998:
    li r0, 0x0
    stw r0, 0x20(r30)
    b lbl_8007E9C4
lbl_8007E9A4:
    lwz r0, 0x8(r1)
    stw r0, 0x8(r30)
    lwz r0, 0xc(r1)
    stw r0, 0xc(r30)
    lwz r0, 0x10(r1)
    stw r29, 0x10(r30)
    stw r14, 0x1c(r30)
    stw r0, 0x20(r30)
lbl_8007E9C4:
    lhz r0, 0x14(r1)
    mr r3, r30
    sth r0, 0x14(r30)
    lwz r0, 0x18(r1)
    srwi r4, r0, 24
    sth r0, 0x16(r30)
    lwz r0, 0x1c(r1)
    stw r0, 0x18(r30)
    lhz r0, 0x7a(r1)
    sth r0, 0x4(r30)
    stb r4, 0x7(r30)
    bl fn_8007F410
lbl_8007E9F4:
    mr r3, r30
lbl_8007E9F8:
    lmw r14, 0x28(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_8007EA0C() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stfd f29, 0x40(r1)
    psq_st f29, 0x48(r1), 0, 0
    stmw r18, 0x8(r1)
    fmr f29, f1
    mr r25, r3
    fmr f30, f2
    mr r21, r4
    fmr f31, f3
    mr r20, r5
    mr r19, r6
    mr r26, r7
    mr r27, r8
    mr r28, r9
    mr r18, r10
    li r3, 0x3
    bl fn_8007F490
    mr. r29, r3
    beq lbl_8007ECA8
    lfs f0, 0x0(r21)
    rlwinm. r0, r18, 0, 22, 22
    clrlwi r30, r18, 16
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r21)
    stfs f0, 0xc(r29)
    lfs f0, 0x8(r21)
    stfs f0, 0x10(r29)
    lfs f0, 0x0(r20)
    stfs f0, 0x14(r29)
    lfs f0, 0x4(r20)
    stfs f0, 0x18(r29)
    stw r19, 0x1c(r29)
    beq lbl_8007EC70
    cmplwi r28, 0x0
    beq lbl_8007EC70
    rlwinm. r0, r30, 0, 21, 21
    li r31, 0x4
    beq lbl_8007EAC0
    li r31, 0x1
lbl_8007EAC0:
    slwi r3, r31, 3
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0x20(r29)
    lwz r0, 0x20(r29)
    cmplwi r0, 0x0
    bne lbl_8007EAEC
    li r0, 0x0
    mr r3, r29
    stb r0, 0x6(r29)
    b lbl_8007ECAC
lbl_8007EAEC:
    cmplwi r31, 0x0
    li r5, 0x0
    ble lbl_8007EC78
    cmplwi r31, 0x8
    subi r6, r31, 0x8
    ble lbl_8007EC2C
    addi r0, r6, 0x7
    mr r3, r28
    srwi r0, r0, 3
    li r4, 0x0
    mtctr r0
    cmplwi r6, 0x0
    ble lbl_8007EC2C
lbl_8007EB20:
    lfs f0, 0x0(r3)
    addi r0, r4, 0x4
    lwz r6, 0x20(r29)
    addi r19, r4, 0x8
    addi r20, r4, 0xc
    addi r21, r4, 0x10
    stfsx f0, r6, r4
    addi r22, r4, 0x14
    addi r23, r4, 0x18
    addi r24, r4, 0x1c
    lfs f0, 0x4(r3)
    addi r12, r4, 0x20
    lwz r6, 0x20(r29)
    addi r11, r4, 0x24
    addi r10, r4, 0x28
    addi r9, r4, 0x2c
    stfsx f0, r6, r0
    addi r8, r4, 0x30
    addi r7, r4, 0x34
    addi r6, r4, 0x38
    lfs f0, 0x8(r3)
    addi r0, r4, 0x3c
    lwz r18, 0x20(r29)
    addi r4, r4, 0x40
    addi r5, r5, 0x8
    stfsx f0, r18, r19
    lfs f0, 0xc(r3)
    lwz r19, 0x20(r29)
    stfsx f0, r19, r20
    lfs f0, 0x10(r3)
    lwz r20, 0x20(r29)
    stfsx f0, r20, r21
    lfs f0, 0x14(r3)
    lwz r21, 0x20(r29)
    stfsx f0, r21, r22
    lfs f0, 0x18(r3)
    lwz r22, 0x20(r29)
    stfsx f0, r22, r23
    lfs f0, 0x1c(r3)
    lwz r23, 0x20(r29)
    stfsx f0, r23, r24
    lfs f0, 0x20(r3)
    lwz r24, 0x20(r29)
    stfsx f0, r24, r12
    lfs f0, 0x24(r3)
    lwz r12, 0x20(r29)
    stfsx f0, r12, r11
    lfs f0, 0x28(r3)
    lwz r11, 0x20(r29)
    stfsx f0, r11, r10
    lfs f0, 0x2c(r3)
    lwz r10, 0x20(r29)
    stfsx f0, r10, r9
    lfs f0, 0x30(r3)
    lwz r9, 0x20(r29)
    stfsx f0, r9, r8
    lfs f0, 0x34(r3)
    lwz r8, 0x20(r29)
    stfsx f0, r8, r7
    lfs f0, 0x38(r3)
    lwz r7, 0x20(r29)
    stfsx f0, r7, r6
    lfs f0, 0x3c(r3)
    addi r3, r3, 0x40
    lwz r6, 0x20(r29)
    stfsx f0, r6, r0
    bdnz lbl_8007EB20
lbl_8007EC2C:
    slwi r6, r5, 3
    subf r0, r5, r31
    add r4, r28, r6
    mtctr r0
    cmplw r5, r31
    bge lbl_8007EC78
lbl_8007EC44:
    lfs f0, 0x0(r4)
    addi r0, r6, 0x4
    lwz r3, 0x20(r29)
    stfsx f0, r3, r6
    addi r6, r6, 0x8
    lfs f0, 0x4(r4)
    addi r4, r4, 0x8
    lwz r3, 0x20(r29)
    stfsx f0, r3, r0
    bdnz lbl_8007EC44
    b lbl_8007EC78
lbl_8007EC70:
    li r0, 0x0
    stw r0, 0x20(r29)
lbl_8007EC78:
    sth r25, 0x24(r29)
    rlwinm r4, r30, 0, 24, 22
    srwi r0, r26, 24
    mr r3, r29
    sth r26, 0x26(r29)
    stw r27, 0x28(r29)
    stfs f29, 0x2c(r29)
    stfs f30, 0x30(r29)
    stfs f31, 0x34(r29)
    sth r4, 0x4(r29)
    stb r0, 0x7(r29)
    bl fn_8007F410
lbl_8007ECA8:
    mr r3, r29
lbl_8007ECAC:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    psq_l f29, 0x48(r1), 0, 0
    lfd f29, 0x40(r1)
    lmw r18, 0x8(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_8007ECD8() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stmw r18, 0x8(r1)
    fmr f31, f1
    mr r25, r3
    mr r21, r4
    mr r20, r5
    mr r19, r6
    mr r26, r7
    mr r27, r8
    mr r28, r9
    mr r18, r10
    li r3, 0x3
    bl fn_8007F490
    mr. r29, r3
    beq lbl_8007EF5C
    lfs f0, 0x0(r21)
    rlwinm. r0, r18, 0, 22, 22
    clrlwi r30, r18, 16
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r21)
    stfs f0, 0xc(r29)
    lfs f0, 0x8(r21)
    stfs f0, 0x10(r29)
    lfs f0, 0x0(r20)
    stfs f0, 0x14(r29)
    lfs f0, 0x4(r20)
    stfs f0, 0x18(r29)
    stw r19, 0x1c(r29)
    beq lbl_8007EF24
    cmplwi r28, 0x0
    beq lbl_8007EF24
    rlwinm. r0, r30, 0, 21, 21
    li r31, 0x4
    beq lbl_8007ED74
    li r31, 0x1
lbl_8007ED74:
    slwi r3, r31, 3
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0x20(r29)
    lwz r0, 0x20(r29)
    cmplwi r0, 0x0
    bne lbl_8007EDA0
    li r0, 0x0
    mr r3, r29
    stb r0, 0x6(r29)
    b lbl_8007EF60
lbl_8007EDA0:
    cmplwi r31, 0x0
    li r5, 0x0
    ble lbl_8007EF2C
    cmplwi r31, 0x8
    subi r6, r31, 0x8
    ble lbl_8007EEE0
    addi r0, r6, 0x7
    mr r3, r28
    srwi r0, r0, 3
    li r4, 0x0
    mtctr r0
    cmplwi r6, 0x0
    ble lbl_8007EEE0
lbl_8007EDD4:
    lfs f0, 0x0(r3)
    addi r0, r4, 0x4
    lwz r6, 0x20(r29)
    addi r19, r4, 0x8
    addi r20, r4, 0xc
    addi r21, r4, 0x10
    stfsx f0, r6, r4
    addi r22, r4, 0x14
    addi r23, r4, 0x18
    addi r24, r4, 0x1c
    lfs f0, 0x4(r3)
    addi r12, r4, 0x20
    lwz r6, 0x20(r29)
    addi r11, r4, 0x24
    addi r10, r4, 0x28
    addi r9, r4, 0x2c
    stfsx f0, r6, r0
    addi r8, r4, 0x30
    addi r7, r4, 0x34
    addi r6, r4, 0x38
    lfs f0, 0x8(r3)
    addi r0, r4, 0x3c
    lwz r18, 0x20(r29)
    addi r4, r4, 0x40
    addi r5, r5, 0x8
    stfsx f0, r18, r19
    lfs f0, 0xc(r3)
    lwz r19, 0x20(r29)
    stfsx f0, r19, r20
    lfs f0, 0x10(r3)
    lwz r20, 0x20(r29)
    stfsx f0, r20, r21
    lfs f0, 0x14(r3)
    lwz r21, 0x20(r29)
    stfsx f0, r21, r22
    lfs f0, 0x18(r3)
    lwz r22, 0x20(r29)
    stfsx f0, r22, r23
    lfs f0, 0x1c(r3)
    lwz r23, 0x20(r29)
    stfsx f0, r23, r24
    lfs f0, 0x20(r3)
    lwz r24, 0x20(r29)
    stfsx f0, r24, r12
    lfs f0, 0x24(r3)
    lwz r12, 0x20(r29)
    stfsx f0, r12, r11
    lfs f0, 0x28(r3)
    lwz r11, 0x20(r29)
    stfsx f0, r11, r10
    lfs f0, 0x2c(r3)
    lwz r10, 0x20(r29)
    stfsx f0, r10, r9
    lfs f0, 0x30(r3)
    lwz r9, 0x20(r29)
    stfsx f0, r9, r8
    lfs f0, 0x34(r3)
    lwz r8, 0x20(r29)
    stfsx f0, r8, r7
    lfs f0, 0x38(r3)
    lwz r7, 0x20(r29)
    stfsx f0, r7, r6
    lfs f0, 0x3c(r3)
    addi r3, r3, 0x40
    lwz r6, 0x20(r29)
    stfsx f0, r6, r0
    bdnz lbl_8007EDD4
lbl_8007EEE0:
    slwi r6, r5, 3
    subf r0, r5, r31
    add r4, r28, r6
    mtctr r0
    cmplw r5, r31
    bge lbl_8007EF2C
lbl_8007EEF8:
    lfs f0, 0x0(r4)
    addi r0, r6, 0x4
    lwz r3, 0x20(r29)
    stfsx f0, r3, r6
    addi r6, r6, 0x8
    lfs f0, 0x4(r4)
    addi r4, r4, 0x8
    lwz r3, 0x20(r29)
    stfsx f0, r3, r0
    bdnz lbl_8007EEF8
    b lbl_8007EF2C
lbl_8007EF24:
    li r0, 0x0
    stw r0, 0x20(r29)
lbl_8007EF2C:
    sth r25, 0x24(r29)
    rlwinm r4, r30, 0, 24, 22
    srwi r0, r26, 24
    mr r3, r29
    sth r26, 0x26(r29)
    stw r27, 0x28(r29)
    stfs f31, 0x2c(r29)
    stfs f31, 0x30(r29)
    stfs f31, 0x34(r29)
    sth r4, 0x4(r29)
    stb r0, 0x7(r29)
    bl fn_8007F410
lbl_8007EF5C:
    mr r3, r29
lbl_8007EF60:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    lmw r18, 0x8(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8007EF7C() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stmw r14, 0x18(r1)
    mr r14, r3
    mr r29, r4
    li r3, 0x2
    sth r5, 0x8(r1)
    stb r6, 0xa(r1)
    sth r7, 0xc(r1)
    bl fn_8007F490
    mr. r30, r3
    beq lbl_8007F360
    lhz r0, 0xc(r1)
    rlwinm. r3, r0, 0, 22, 22
    clrlwi r0, r0, 16
    stw r0, 0x10(r1)
    beq lbl_8007F338
    lhz r31, 0x8(r1)
    li r4, 0x0
    mulli r3, r31, 0xc
    bl fn_8008515C
    stw r3, 0x8(r30)
    lwz r0, 0x8(r30)
    cmplwi r0, 0x0
    bne lbl_8007EFF4
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007F364
lbl_8007EFF4:
    cmplwi r31, 0x0
    li r6, 0x0
    ble lbl_8007F204
    cmplwi r31, 0x8
    subi r3, r31, 0x8
    ble lbl_8007F1B4
    addi r0, r3, 0x7
    mr r4, r14
    srwi r0, r0, 3
    li r5, 0x0
    mtctr r0
    cmplwi r3, 0x0
    ble lbl_8007F1B4
lbl_8007F028:
    lfs f0, 0x0(r4)
    addi r3, r5, 0x4
    lwz r7, 0x8(r30)
    addi r0, r5, 0x8
    addi r15, r5, 0xc
    addi r16, r5, 0x10
    stfsx f0, r7, r5
    addi r17, r5, 0x14
    addi r18, r5, 0x18
    addi r19, r5, 0x1c
    lfs f0, 0x4(r4)
    addi r20, r5, 0x20
    lwz r7, 0x8(r30)
    addi r21, r5, 0x24
    addi r22, r5, 0x28
    addi r23, r5, 0x2c
    stfsx f0, r7, r3
    addi r24, r5, 0x30
    addi r25, r5, 0x34
    addi r26, r5, 0x38
    lfs f0, 0x8(r4)
    addi r27, r5, 0x3c
    lwz r3, 0x8(r30)
    addi r28, r5, 0x40
    addi r12, r5, 0x44
    addi r11, r5, 0x48
    stfsx f0, r3, r0
    addi r10, r5, 0x4c
    addi r9, r5, 0x50
    addi r8, r5, 0x54
    lfs f0, 0xc(r4)
    addi r7, r5, 0x58
    lwz r3, 0x8(r30)
    addi r0, r5, 0x5c
    addi r5, r5, 0x60
    addi r6, r6, 0x8
    stfsx f0, r3, r15
    lfs f0, 0x10(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r16
    lfs f0, 0x14(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r17
    lfs f0, 0x18(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r18
    lfs f0, 0x1c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r19
    lfs f0, 0x20(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r20
    lfs f0, 0x24(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r21
    lfs f0, 0x28(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r22
    lfs f0, 0x2c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r23
    lfs f0, 0x30(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r24
    lfs f0, 0x34(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r25
    lfs f0, 0x38(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r26
    lfs f0, 0x3c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r27
    lfs f0, 0x40(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r28
    lfs f0, 0x44(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r12
    lfs f0, 0x48(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r11
    lfs f0, 0x4c(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r10
    lfs f0, 0x50(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r9
    lfs f0, 0x54(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r8
    lfs f0, 0x58(r4)
    lwz r3, 0x8(r30)
    stfsx f0, r3, r7
    lfs f0, 0x5c(r4)
    addi r4, r4, 0x60
    lwz r3, 0x8(r30)
    stfsx f0, r3, r0
    bdnz lbl_8007F028
lbl_8007F1B4:
    mulli r7, r6, 0xc
    subf r0, r6, r31
    add r5, r14, r7
    mtctr r0
    cmplw r6, r31
    bge lbl_8007F204
lbl_8007F1CC:
    lfs f0, 0x0(r5)
    addi r3, r7, 0x4
    lwz r4, 0x8(r30)
    addi r0, r7, 0x8
    stfsx f0, r4, r7
    addi r7, r7, 0xc
    lfs f0, 0x4(r5)
    lwz r4, 0x8(r30)
    stfsx f0, r4, r3
    lfs f0, 0x8(r5)
    addi r5, r5, 0xc
    lwz r3, 0x8(r30)
    stfsx f0, r3, r0
    bdnz lbl_8007F1CC
lbl_8007F204:
    lwz r0, 0x10(r1)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8007F330
    slwi r3, r31, 2
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0xc(r30)
    lwz r0, 0xc(r30)
    cmplwi r0, 0x0
    bne lbl_8007F23C
    li r0, 0x0
    mr r3, r30
    stb r0, 0x6(r30)
    b lbl_8007F364
lbl_8007F23C:
    cmplwi r31, 0x0
    li r5, 0x0
    ble lbl_8007F340
    cmplwi r31, 0x8
    subi r6, r31, 0x8
    ble lbl_8007F2FC
    addi r0, r6, 0x7
    mr r3, r29
    srwi r0, r0, 3
    mr r4, r5
    mtctr r0
    cmplwi r6, 0x0
    ble lbl_8007F2FC
lbl_8007F270:
    lwz r0, 0x0(r3)
    addi r11, r4, 0x4
    lwz r6, 0xc(r30)
    addi r10, r4, 0x8
    addi r9, r4, 0xc
    addi r8, r4, 0x10
    stwx r0, r6, r4
    addi r7, r4, 0x14
    addi r6, r4, 0x18
    addi r0, r4, 0x1c
    lwz r14, 0x4(r3)
    addi r4, r4, 0x20
    lwz r12, 0xc(r30)
    addi r5, r5, 0x8
    stwx r14, r12, r11
    lwz r12, 0x8(r3)
    lwz r11, 0xc(r30)
    stwx r12, r11, r10
    lwz r11, 0xc(r3)
    lwz r10, 0xc(r30)
    stwx r11, r10, r9
    lwz r10, 0x10(r3)
    lwz r9, 0xc(r30)
    stwx r10, r9, r8
    lwz r9, 0x14(r3)
    lwz r8, 0xc(r30)
    stwx r9, r8, r7
    lwz r8, 0x18(r3)
    lwz r7, 0xc(r30)
    stwx r8, r7, r6
    lwz r7, 0x1c(r3)
    addi r3, r3, 0x20
    lwz r6, 0xc(r30)
    stwx r7, r6, r0
    bdnz lbl_8007F270
lbl_8007F2FC:
    slwi r6, r5, 2
    subf r0, r5, r31
    add r4, r29, r6
    mtctr r0
    cmplw r5, r31
    bge lbl_8007F340
lbl_8007F314:
    lwz r0, 0x0(r4)
    addi r4, r4, 0x4
    lwz r3, 0xc(r30)
    stwx r0, r3, r6
    addi r6, r6, 0x4
    bdnz lbl_8007F314
    b lbl_8007F340
lbl_8007F330:
    stw r29, 0xc(r30)
    b lbl_8007F340
lbl_8007F338:
    stw r14, 0x8(r30)
    stw r29, 0xc(r30)
lbl_8007F340:
    lhz r0, 0x8(r1)
    mr r3, r30
    sth r0, 0x10(r30)
    lbz r0, 0xa(r1)
    stb r0, 0x7(r30)
    lhz r0, 0xc(r1)
    sth r0, 0x4(r30)
    bl fn_8007F410
lbl_8007F360:
    mr r3, r30
lbl_8007F364:
    lmw r14, 0x18(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8007F378() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r25, r3
    mr r26, r4
    mr r27, r5
    mr r28, r6
    mr r29, r7
    mr r30, r8
    li r3, 0x1
    bl fn_8007F490
    mr. r31, r3
    beq lbl_8007F3F8
    lfs f0, 0x0(r25)
    rlwinm r0, r30, 0, 24, 21
    stfs f0, 0x8(r31)
    lfs f0, 0x4(r25)
    stfs f0, 0xc(r31)
    lfs f0, 0x8(r25)
    stfs f0, 0x10(r31)
    lfs f0, 0x0(r26)
    stfs f0, 0x14(r31)
    lfs f0, 0x4(r26)
    stfs f0, 0x18(r31)
    lfs f0, 0x8(r26)
    stfs f0, 0x1c(r31)
    stw r27, 0x20(r31)
    stw r28, 0x24(r31)
    stb r29, 0x7(r31)
    sth r0, 0x4(r31)
    bl fn_8007F410
lbl_8007F3F8:
    mr r3, r31
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8007F410() {
    nofralloc
    lwz r4, lbl_80277104(r13)
    cmplwi r4, 0x0
    beqlr
    cmplwi r3, 0x0
    beqlr
    lwz r0, 0x0(r4)
    clrlwi. r0, r0, 31
    beq lbl_8007F460
    lwz r0, 0xc(r4)
    cmplwi r0, 0x0
    beq lbl_8007F450
    lwz r4, 0x10(r4)
    stw r3, 0x0(r4)
    lwz r4, lbl_80277104(r13)
    stw r3, 0x10(r4)
    blr
lbl_8007F450:
    stw r3, 0x10(r4)
    lwz r4, lbl_80277104(r13)
    stw r3, 0xc(r4)
    blr
lbl_8007F460:
    lwz r0, 0x4(r4)
    cmplwi r0, 0x0
    beq lbl_8007F480
    lwz r4, 0x8(r4)
    stw r3, 0x0(r4)
    lwz r4, lbl_80277104(r13)
    stw r3, 0x8(r4)
    blr
lbl_8007F480:
    stw r3, 0x8(r4)
    lwz r4, lbl_80277104(r13)
    stw r3, 0x4(r4)
    blr
}

asm void fn_8007F490() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x0
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    beq lbl_8007F4C4
    li r3, 0x0
    b lbl_8007F57C
lbl_8007F4C4:
    lwz r0, lbl_80277104(r13)
    cmplwi r0, 0x0
    beq lbl_8007F57C
    clrlwi r0, r31, 24
    cmplwi r0, 0x7
    bgt lbl_8007F560
    lis r4, jumptable_8020BD38@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_8020BD38@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r3, 0x28
    li r4, 0x1
    bl fn_8008515C
    b lbl_8007F560
    li r3, 0x14
    li r4, 0x1
    bl fn_8008515C
    b lbl_8007F560
    li r3, 0x38
    li r4, 0x1
    bl fn_8008515C
    b lbl_8007F560
    li r3, 0x24
    li r4, 0x1
    bl fn_8008515C
    b lbl_8007F560
    li r3, 0x24
    li r4, 0x1
    bl fn_8008515C
    b lbl_8007F560
    li r3, 0x20
    li r4, 0x1
    bl fn_8008515C
    b lbl_8007F560
    li r3, 0x2c
    li r4, 0x1
    bl fn_8008515C
lbl_8007F560:
    cmplwi r3, 0x0
    beq lbl_8007F57C
    li r0, 0x0
    stw r0, 0x0(r3)
    sth r0, 0x4(r3)
    stb r31, 0x6(r3)
    stb r0, 0x7(r3)
lbl_8007F57C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007F590() {
    nofralloc
    lwz r4, lbl_80277104(r13)
    cmplwi r4, 0x0
    beq lbl_8007F5A8
    lwz r0, 0x0(r4)
    and r3, r0, r3
    blr
lbl_8007F5A8:
    li r3, 0x0
    blr
}

#else
/* RKO (01/10/26 08:24) — T5.46: C del port del dibujo 2D desde las cámaras (0x8007A850-0x8007F5B0), escrito desde el
 * asm: fn_8007BA90/fn_8007BAA4 (bits altos de lbl_8027710C), fn_8007C440 (pase 2D dentro del callback de una
 * cámara), fn_8007C558 (GObj de la pantalla de texto con dibujo fn_8007C638) y fn_8007F590. Lo de GX (fn_8007C638 y
 * vecinas) queda para F7. lbl_8020ADA4 (4 palabras): +0 GObj 2D que dibujan las cámaras, +4 gx_link de la cámara que
 * lo dibuja en modo normal, +8 el del modo con CObj propio, +0xC ese CObj. */
#include "game/game.h"
#include "game/gobj.h"
#include "game/slib.h"
#include "guest/ppcfp.h" /* RKO (02/10/26 18:22) — T5.48: fn_8007CCC8 */

extern gu32 lbl_8027710C;           /* 0xF = modo de fuente, 0x10 fuente de la IPL (ROM), 0x20 fuente cargada, 0x100 conservarla */
extern gu32 lbl_80277110;           /* datos de la fuente (cabecera OSFontHeader) */
extern gu32 lbl_80277114;           /* texturas de la fuente cargada */
extern gu32 lbl_80277118;           /* su tamaño */
extern gu32 lbl_8027711C;           /* nº de celdas (ancho/2 x alto de la hoja) */
u16 OSGetFontEncode(void);
s32 OSInitFont(void* font);
s32 OSLoadFont(void* font, void* tmp);
extern gu32 lbl_80277104;           /* pantalla de texto en curso (0x14 B; +0 flags) */
extern u8 lbl_8020ADA4[];
void* HSD_CObjGetCurrent(void);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_8007F694(u8* p);
void fn_8007F648(void* p);
void fn_8007F944(void* cobj);
void fn_80087B3C(void* gobj);

s32 fn_8007B80C(void);
void fn_8007B890(s32 x);
void fn_8007BA90(s32 x);
void fn_8007BAA4(int x);
void fn_8007C440(void* gobj);
void fn_8007C558(s32 x);
void fn_8007C638(void* gobj, int pass);
s32 fn_8007F590(s32 mask);

#define ADA4(o) (((gu32*)(lbl_8020ADA4 + (o)))->v)

#define FONT_FREE(g)                                                    \
    do {                                                                \
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, (g).v));      \
        (g).v = 0;                                                      \
    } while (0)

/* RKO (01/10/26 08:51) — T5.46: liberar la fuente del sistema (salvo con el flag 0x100: devuelve 1) y quitar los
 * flags 0x10/0x20 */
s32 fn_8007B80C(void) {
    if (lbl_8027710C.v & 0x100) return 1;
    if (lbl_80277110.v != 0) FONT_FREE(lbl_80277110);
    if (lbl_80277114.v != 0) FONT_FREE(lbl_80277114);
    lbl_8027710C.v &= ~0x30u;
    return 0;
}

/* RKO (01/10/26 08:51) — T5.46: cargar la fuente del sistema en el modo x (bits 3-0 de lbl_8027710C): con x != 0,
 * OSLoadFont + hoja de texturas (flag 0x20); con 0, la fuente de la IPL con OSInitFont (flag 0x10). Tamaños según la
 * codificación (1 = SJIS). Sin hacer nada si ya hay una fuente (bits 0x70). */
void fn_8007B890(s32 x) {
    fn_8007B80C();
    if (lbl_8027710C.v & 0x70) return;
    lbl_8027710C.v &= ~0xFu;
    lbl_8027710C.v |= (u32)x;
    if (x != 0) {
        void* tmp;

        if (OSGetFontEncode() == 1) {
            lbl_80277110.v = GADDR(F_LoadMalloc(lbl_80222BA8, 0x90EE4));
            tmp = F_LoadMalloc(lbl_80222BA8, 0x4D000);
        } else {
            lbl_80277110.v = GADDR(F_LoadMalloc(lbl_80222BA8, 0x10120));
            tmp = F_LoadMalloc(lbl_80222BA8, 0x3000);
        }
        if (lbl_80277110.v != 0 && tmp != NULL) {
            u8* f;
            u32 n;
            void* tex;

            OSLoadFont(DP(void, lbl_80277110.v), tmp);
            f = DP(u8, lbl_80277110.v);
            n = (u32)(((gu16*)(f + 0x10))->v >> 1) * ((gu16*)(f + 0x12))->v;
            lbl_8027711C.v = n;
            lbl_80277118.v = n << 8;
            tex = F_LoadMalloc(lbl_80222BA8, n << 8);
            lbl_80277114.v = GADDR(tex);
            if (tex == NULL) {
                FONT_FREE(lbl_80277110);
            } else {
                lbl_8027710C.v |= 0x20;
            }
        }
        if (tmp == NULL) {
            if (lbl_80277110.v != 0) FONT_FREE(lbl_80277110);
        } else {
            SLIB_M_Free(GADDR(lbl_80222BA8), tmp);
        }
    } else {
        void* font;

        lbl_80277114.v = 0;
        if (OSGetFontEncode() == 1) {
            font = F_LoadMalloc(lbl_80222BA8, 0x120F00);
        } else {
            font = F_LoadMalloc(lbl_80222BA8, 0x20120);
        }
        lbl_80277110.v = GADDR(font);
        if (font == NULL) return;
        if (OSInitFont(font) == 0) {
            FONT_FREE(lbl_80277110);
        } else {
            lbl_8027710C.v |= 0x10;
        }
    }
}

/* lbl_8027710C |= bits 31-6 de x */
void fn_8007BA90(s32 x) { lbl_8027710C.v |= (u32)x & ~0x3Fu; }

/* bits 31-6 de lbl_8027710C = los de x (conserva los 6 bajos) */
void fn_8007BAA4(int x) { lbl_8027710C.v = ((u32)x & ~0x3Fu) | (lbl_8027710C.v & 0x3F); }

/* pase 2D desde el callback GX de una cámara: para cada gx_link i que dibuja la cámara (bits de gxlink_prios, del
 * bajo al alto), si la pantalla de texto tiene el flag 1 y i es el gx_link del modo con CObj propio, dibuja el GObj 2D
 * con ese CObj y restaura el actual; si no, en el gx_link normal lo dibuja y guarda el CObj actual. */
void fn_8007C440(void* gobj) {
    HSD_GObj* g = (HSD_GObj*)gobj;
    u64 mask;
    s32 i;

    if (ADA4(0) == 0) return;
    mask = g->gxlink_prios;
    for (i = 0; mask != 0; i++, mask >>= 1) {
        if (!(mask & 1)) continue;
        if (fn_8007F590(1) != 0) {
            if (i == (s32)ADA4(8) && ADA4(0xC) != 0) {
                void* cur = HSD_CObjGetCurrent();

                fn_8007F944(DP(void, ADA4(0xC)));
                fn_8007C638(DP(void, ADA4(0)), 2);
                fn_8007F944(cur);
            }
        } else if (i == (s32)ADA4(4)) {
            fn_8007C638(DP(void, ADA4(0)), 2);
            ADA4(0xC) = GADDR(HSD_CObjGetCurrent());
        }
    }
}

/* GObj de la pantalla de texto (clase 0xB000, p_link 0x28) con sus datos de 0x14 B; con x != 0 lo dibujan las
 * cámaras (fn_8007C440, gx_link 0x19 o 0xA), si no, su propio gx_link 0x19 */
void fn_8007C558(s32 x) {
    HSD_GObj* g;
    void* d;

    if (lbl_80277104.v != 0) return;
    g = fn_801D7D88(0xB000, 0x28, 0xFF);
    d = F_LoadMalloc(lbl_80222BA8, 0x14);
    fn_8007F694((u8*)d);
    fn_801D8F38(g, 0xE2, GFNP(fn_8007F648), d);
    if (x != 0) {
        ADA4(0) = GADDR(g);
        ADA4(4) = 0x19;
        ADA4(8) = 0xA;
    } else {
        fn_801D8520(g, GFNP(fn_8007C638), 0x19, 0xF7);
    }
    GObj_CreateProcWithCallback(g, GFNP(fn_80087B3C), 0);
}

/* RKO (02/10/26 18:08) — T5.48: dibujo por frame de la pantalla de texto (callback GX de fn_8007C558 y pase 2D de
 * fn_8007C440), escrito desde el asm. Primitivas de la lista de la pantalla (+4, o +0xC en el modo con CObj propio):
 * +0 siguiente, +4 u16 (byte bajo: modo de mezcla de fn_80085578), +6 tipo (1-7; 0 = nada), +7 bits 0xF0 = sin
 * niebla, +0x16/+0x26 textura (0 = sin textura: con los bits 0xF0, la niebla se quita durante el dibujo) */
extern u8 lbl_8020AE84[];           /* descriptor de vértices de las primitivas (0x60 B) para fn_80086910 */
extern gu32 lbl_802770F0;           /* estado GX sucio: 0x20 tabla de swap, 0x40 TEV indirecto, 0x80 mezcla fijada */
struct HSD_CObj;
f32* HSD_CObjGetViewingMtxPtr(struct HSD_CObj* c);
void fn_80086910(void* desc);
void HSD_StateInvalidate(int what);
void GXSetTevSwapModeTable(int id, int r, int g, int b, int a);
void GXSetTevSwapMode(int stage, int ras_sel, int tex_sel);
void GXSetTevDirect(int stage);
void fn_80085838(u16 x);
void fn_80085578(u8 a, s32 b);
void fog_disable(void);
void fn_80066ECC(void);
void fn_8007C924(u8* o, f32* mtx);
void fn_8007CCC8(u8* o, f32* mtx, u8 prev);
void fn_8007CEA8(u8* o, f32* mtx);
void fn_8007D0B0(u8* o, f32* mtx);
void fn_8007D2B8(u8* o, f32* mtx);
void fn_8007D860(u8* o, f32* mtx, u8 prev);
void fn_8007D978(u8* o, f32* mtx, u8 prev);

#define B8(p, o)   (((u8*)(p))[o])
#define U16(p, o)  (((gu16*)((u8*)(p) + (o)))->v)
#define U32(p, o)  (((gu32*)((u8*)(p) + (o)))->v)

/* RKO (02/10/26 18:08) — T5.48: dibujo de una primitiva que puede ir sin textura (campo tex): sin textura y con los
 * bits 0xF0 de +7, sin niebla mientras se dibuja (las dos condiciones se releen tras dibujar, como el asm) */
#define PRIM_NOFOG(o, tex, call)                                       \
    do {                                                               \
        if (U16(o, tex) == 0 && (B8(o, 7) & 0xF0)) fog_disable();      \
        call;                                                          \
        if (U16(o, tex) == 0 && (B8(o, 7) & 0xF0)) fn_80066ECC();      \
    } while (0)

/* RKO (02/10/26 18:08) — T5.48: callback GX de la pantalla de texto: en el pase 2, con el descriptor de vértices de
 * las primitivas y la matriz 0, dibuja su lista con la matriz de vista del CObj actual (o la del CObj guardado en
 * lbl_8020ADA4+0xC y la lista +0xC con el flag 1 de la pantalla); cada primitiva fija su mezcla (fn_80085838 y
 * fn_80085578) y se dibuja según su tipo, con el tipo de la anterior; al final, el estado GX como fn_80080624 */
void fn_8007C638(void* gobj, int pass) {
    u8* d;
    u8* o;
    f32* mtx;
    u8 prev;

    if ((u32)pass != 2) return;
    d = DP(u8, ((HSD_GObj*)gobj)->user_data);
    fn_80086910(lbl_8020AE84);
    GXSetCurrentMtx(0);
    if (fn_8007F590(1) != 0) {
        mtx = HSD_CObjGetViewingMtxPtr(DP(struct HSD_CObj, ADA4(0xC)));
        o = DP(u8, U32(d, 0xC));
    } else {
        mtx = HSD_CObjGetViewingMtxPtr((struct HSD_CObj*)HSD_CObjGetCurrent());
        o = DP(u8, U32(d, 4));
    }
    for (prev = 0; o != NULL; prev = B8(o, 6), o = DP(u8, U32(o, 0))) {
        if (B8(o, 6) == 0) continue;
        fn_80085838(U16(o, 4));
        if ((u8)U16(o, 4) != 0) {
            fn_80085578((u8)U16(o, 4), -1);
        } else if (!(lbl_802770F0.v & 0x80)) {
            fn_80085578(0x14, 1);
        }
        switch (B8(o, 6)) {
        case 1: fn_8007D978(o, mtx, prev); break;
        case 2: fn_8007D860(o, mtx, prev); break;
        case 3: PRIM_NOFOG(o, 0x26, fn_8007D2B8(o, mtx)); break;
        case 4: PRIM_NOFOG(o, 0x16, fn_8007D0B0(o, mtx)); break;
        case 5: PRIM_NOFOG(o, 0x16, fn_8007CEA8(o, mtx)); break;
        case 6: fn_8007CCC8(o, mtx, prev); break;
        case 7: PRIM_NOFOG(o, 0x26, fn_8007C924(o, mtx)); break;
        default: break;
        }
    }
    HSD_StateInvalidate(-1);
    lbl_802770F0.v &= ~0x90u;
    if (lbl_802770F0.v & 0x20) {
        GXSetTevSwapModeTable(0, 0, 1, 2, 3);
        GXSetTevSwapMode(0, 0, 0);
        lbl_802770F0.v &= ~0x20u;
    }
    if (lbl_802770F0.v & 0x40) {
        GXSetTevDirect(0);
        lbl_802770F0.v &= ~0x40u;
    }
}

/* RKO (02/10/26 18:22) — T5.48: primitivas de la pantalla de texto (líneas y círculos), escritas desde el asm. La FIFO
 * de GX (0xCC008000) no existe en el port: como shape_fifo_* de pobj3.c, las escrituras van a prim2d_fifo_* (desde
 * T7.7, al escritor de guest/gxfifo.h), débiles para que ppcdiff pueda sustituirlas y comparar lo escrito. Vértice:
 * posición 3 f32, color u32 y uv 2 f32. */
extern gu32 lbl_8027703C;           /* tabla de senos (f32; coseno = +0x1000 entradas) */
extern const gf32 lbl_802792C0;     /* 0.0 */
extern const gf32 lbl_802792F0;     /* escala de ángulo a índice de la tabla */
extern const gf32 lbl_802792F4;     /* vuelta completa */
void fn_80085D44(u32 tex, s32 a, u8 r, u8 g, u8 b);
void GXSetLineWidth(u8 width, u32 tex_offsets);
void PSMTXIdentity(f32* m);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void fn_800880D4(f32* m, f32 x, f32 y, f32 z);

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
__attribute__((weak)) void prim2d_fifo_f32(f32 v) { gxfifo_f32(v); }
__attribute__((weak)) void prim2d_fifo_u32(u32 v) { gxfifo_u32(v); }

#define F32(p, o)  (((gf32*)((u8*)(p) + (o)))->v)

static void prim2d_pos3(f32 x, f32 y, f32 z) {
    prim2d_fifo_f32(x);
    prim2d_fifo_f32(y);
    prim2d_fifo_f32(z);
}

/* uv (0, 0) de las primitivas sin textura (dos lecturas de lbl_802792C0, como el asm) */
static void prim2d_uv0(void) {
    prim2d_fifo_f32(lbl_802792C0.v);
    prim2d_fifo_f32(lbl_802792C0.v);
}

/* sin textura salvo detrás de otra primitiva sin textura (tipos 1, 2 y 6) */
static void prim2d_notex(u8 prev) {
    if (prev != 1 && prev != 2 && prev != 6) fn_80085D44(0, 0, 0, 0, 0);
}

/* RKO (02/10/26 18:22) — T5.48: tipo 1: un segmento (+8 y +0x14: extremos; +0x20/+0x24: colores; +7 grosor) */
void fn_8007D978(u8* o, f32* mtx, u8 prev) {
    prim2d_notex(prev);
    GXLoadPosMtxImm((f32(*)[4])mtx, 0);
    GXSetLineWidth(o[7], 5);
    GXBegin(0xA8, 0, 2);
    prim2d_pos3(F32(o, 8), F32(o, 0xC), F32(o, 0x10));
    prim2d_fifo_u32(U32(o, 0x20));
    prim2d_uv0();
    prim2d_pos3(F32(o, 0x14), F32(o, 0x18), F32(o, 0x1C));
    prim2d_fifo_u32(U32(o, 0x24));
    prim2d_uv0();
}

/* RKO (02/10/26 18:22) — T5.48: tipo 2: tira de líneas de +0x10 vértices (posiciones en +8, 0xC B cada una; colores
 * en +0xC: tabla u32 o, con el bit 0x100 de +4, un solo color guardado en el propio campo) */
void fn_8007D860(u8* o, f32* mtx, u8 prev) {
    u32 pos = U32(o, 8);
    u32 col = U32(o, 0xC);
    u32 i;

    prim2d_notex(prev);
    GXLoadPosMtxImm((f32(*)[4])mtx, 0);
    GXSetLineWidth(o[7], 5);
    GXBegin(0xB0, 0, U16(o, 0x10));
    for (i = 0; i < U16(o, 0x10); i++) {
        u8* p = DP(u8, pos);

        prim2d_pos3(F32(p, 0), F32(p, 4), F32(p, 8));
        pos += 0xC;
        if (!(U16(o, 4) & 0x100)) {
            prim2d_fifo_u32(U32(DP(u8, col), 0));
            col += 4;
        } else {
            prim2d_fifo_u32(col);
        }
        prim2d_uv0();
    }
}

/* RKO (02/10/26 18:22) — T5.48: tipo 6: circunferencia de +0x1C segmentos (centro +8, radio +0x18, color +0x14), con
 * la matriz de vista trasladada al centro (solo la traslación de mtx · T); el ángulo avanza vuelta/n y da la vuelta
 * al pasar de lbl_802792F4; seno/coseno de la tabla lbl_8027703C con índice (k + 2) >> 2 */
void fn_8007CCC8(u8* o, f32* mtx, u8 prev) {
    gf32 m1[12], m2[12];
    f32 step, a;
    u32 i;

    prim2d_notex(prev);
    PSMTXIdentity((f32*)m1);
    fn_800880D4((f32*)m1, F32(o, 8), F32(o, 0xC), F32(o, 0x10));
    PSMTXConcat(mtx, (f32*)m1, (f32*)m1);
    PSMTXIdentity((f32*)m2);
    m2[3].v = m1[3].v;
    m2[7].v = m1[7].v;
    m2[11].v = m1[11].v;
    GXLoadPosMtxImm((f32(*)[4])m2, 0);
    GXSetLineWidth(o[7], 5);
    step = lbl_802792F4.v / (f32)o[0x1C];
    GXBegin(0xB0, 0, (u16)(o[0x1C] + 1));
    a = lbl_802792C0.v;
    for (i = 0; i < (u32)o[0x1C] + 1; i++) {
        f32 r = F32(o, 0x18);
        s32 k = PPC_FCTIWZ(PPC_FMULS(lbl_802792F0.v, (f32)PPC_FCTIWZ(a)));
        u8* tab = DP(u8, lbl_8027703C.v);
        f32 s, c;
        s32 wrap = a >= lbl_802792F4.v;

        k = (s32)((u32)k + 2u) >> 2; /* addi + srawi */
        s = F32(tab, ((u32)k << 2) & 0xFFFC);
        c = F32(tab, (((u32)k + 0x1000u) << 2) & 0xFFFC);
        prim2d_fifo_f32(PPC_FMULS(r, s));
        prim2d_fifo_f32(PPC_FMULS(r, c));
        prim2d_fifo_f32(lbl_802792C0.v);
        prim2d_fifo_u32(U32(o, 0x14));
        prim2d_uv0();
        if (wrap) a = a - lbl_802792F4.v;
        a = a + step;
    }
}

/* RKO (02/10/26 18:26) — T5.48: tipos 4 y 5: tira (GX 0x98) o abanico (0xA0) de triángulos con textura +0x16 (mezcla
 * +7, color +0x19-0x1B) de +0x14
 * vértices: posiciones +8 (0xC B), colores +0xC (como el tipo 2), uv +0x10 (2 f32; NULL = (0, 0)); giro (+0x1C) y
 * traslación (+0x20) opcionales sobre la matriz de vista; con el bit 0x400 de +4, uv proyectadas a pantalla
 * (fn_800854D0 / (lbl_802792CC, lbl_802792FC)) tras escalar la matriz por (1, uv[1], uv[0]) */
extern const gf32 lbl_802792CC;     /* ancho de pantalla */
extern const gf32 lbl_802792FC;     /* alto de pantalla */
extern const gf32 lbl_80279300;     /* 1.0 */
void* get_texture_by_id(u16 id);
void fn_800761C4(f32* out, f32* in);
void fn_80075F90(f32* q, f32* m);
void fn_800880E4(f32* v, f32* m);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXScale(f32* m, f32 x, f32 y, f32 z);
void fn_800854D0(f32* m, f32* sx, f32* sy, f32* sz, f32 x, f32 y, f32 z);

static void prim2d_mesh(u8* o, f32* mtx, u8 prim) {
    gf32 q[4], s[12], m[12];
    gf32 sx = {0}, sy = {0}, sz = {0}; /* fn_800854D0 (GXProject) los escribe siempre; a 0 solo por determinismo */
    u32 pos = U32(o, 8);
    u32 col = U32(o, 0xC);
    u32 uv = U32(o, 0x10);
    u32 i;

    fn_80085D44(GADDR(get_texture_by_id(U16(o, 0x16))), o[7], o[0x19], o[0x1A], o[0x1B]);
    if (U32(o, 0x1C) != 0 || U32(o, 0x20) != 0) {
        PSMTXIdentity((f32*)m);
        if (U32(o, 0x1C) != 0) {
            fn_800761C4((f32*)q, DP(f32, U32(o, 0x1C)));
            fn_80075F90((f32*)q, (f32*)m);
        }
        if (U32(o, 0x20) != 0) fn_800880E4(DP(f32, U32(o, 0x20)), (f32*)m);
        PSMTXConcat(mtx, (f32*)m, (f32*)m);
    } else {
        PSMTXCopy(mtx, (f32*)m);
    }
    GXLoadPosMtxImm((f32(*)[4])m, 0);
    if ((U16(o, 4) & 0x400) && uv != 0) {
        u8* t = DP(u8, uv);

        PSMTXScale((f32*)s, lbl_80279300.v, F32(t, 4), F32(t, 0));
        PSMTXConcat((f32*)m, (f32*)s, (f32*)m);
    }
    GXBegin(prim, 0, U16(o, 0x14));
    for (i = 0; i < U16(o, 0x14); i++) {
        u8* p = DP(u8, pos);

        prim2d_pos3(F32(p, 0), F32(p, 4), F32(p, 8));
        if (!(U16(o, 4) & 0x100)) {
            prim2d_fifo_u32(U32(DP(u8, col), 0));
            col += 4;
        } else {
            prim2d_fifo_u32(col);
        }
        if (U16(o, 4) & 0x400) {
            fn_800854D0((f32*)m, (f32*)&sx, (f32*)&sy, (f32*)&sz, F32(p, 0), F32(p, 4), F32(p, 8));
            prim2d_fifo_f32(sx.v / lbl_802792CC.v);
            prim2d_fifo_f32(sy.v / lbl_802792FC.v);
        } else if (uv != 0) {
            u8* t = DP(u8, uv);
            f32 v1 = F32(t, 4);

            prim2d_fifo_f32(F32(t, 0));
            prim2d_fifo_f32(v1);
            uv += 8;
        } else {
            prim2d_uv0();
        }
        pos += 0xC;
    }
}

/* RKO (02/10/26 18:31) — T5.48: tipo 4 (tira) y tipo 5 (abanico); mismo asm salvo la primitiva de GXBegin */
void fn_8007D0B0(u8* o, f32* mtx) { prim2d_mesh(o, mtx, 0x98); }

void fn_8007CEA8(u8* o, f32* mtx) { prim2d_mesh(o, mtx, 0xA0); }

/* RKO (02/10/26 18:37) — T5.48: índice de seno de la tabla lbl_8027703C para el ángulo a (como fn_8007CCC8):
 * (fctiwz(escala · (f32)fctiwz(a)) + 2) >> 2 */
static s32 prim2d_angle(f32 a) {
    s32 k = PPC_FCTIWZ(PPC_FMULS(lbl_802792F0.v, (f32)PPC_FCTIWZ(a)));

    return (s32)((u32)k + 2u) >> 2;
}

static f32 prim2d_sin(s32 k) { return F32(DP(u8, lbl_8027703C.v), ((u32)k << 2) & 0xFFFC); }
static f32 prim2d_cos(s32 k) { return F32(DP(u8, lbl_8027703C.v), (((u32)k + 0x1000u) << 2) & 0xFFFC); }

/* RKO (02/10/26 18:37) — T5.48: tipo 7: círculo relleno con textura +0x26 (mezcla +7, color +0x29-0x2B): abanico de
 * centro + (+0x24) + 1 vértices de radio +0x1C desde el ángulo +0x20, trasladado al centro +8 como fn_8007CCC8;
 * colores +0x14 (como el tipo 2) y uv +0x18 (2 f32; NULL = (0, 0)); con el bit 0x400 de +4, uv proyectadas de un
 * círculo de radios (r·uv[0], r·uv[1]) (o r si no hay uv) que gira a la vez desde 0 */
void fn_8007C924(u8* o, f32* mtx) {
    gf32 m1[12], m2[12];
    gf32 sx = {0}, sy = {0}, sz = {0}; /* fn_800854D0 (GXProject) los escribe siempre; a 0 solo por determinismo */
    u32 col = U32(o, 0x14);
    u32 uv = U32(o, 0x18);
    f32 rx = lbl_802792C0.v, ry = rx, a, b = 0.0f, step;
    u8 n;
    s32 i;

    fn_80085D44(GADDR(get_texture_by_id(U16(o, 0x26))), o[7], o[0x29], o[0x2A], o[0x2B]);
    PSMTXIdentity((f32*)m1);
    fn_800880D4((f32*)m1, F32(o, 8), F32(o, 0xC), F32(o, 0x10));
    PSMTXConcat(mtx, (f32*)m1, (f32*)m1);
    PSMTXIdentity((f32*)m2);
    m2[3].v = m1[3].v;
    m2[7].v = m1[7].v;
    m2[11].v = m1[11].v;
    GXLoadPosMtxImm((f32(*)[4])m2, 0);
    n = o[0x24];
    a = F32(o, 0x20);
    step = lbl_802792F4.v / (f32)n;
    if (U16(o, 4) & 0x400) {
        b = lbl_802792C0.v;
        if (uv != 0) {
            u8* t = DP(u8, uv);

            rx = PPC_FMULS(F32(o, 0x1C), F32(t, 0));
            ry = PPC_FMULS(F32(o, 0x1C), F32(t, 4));
        } else {
            rx = F32(o, 0x1C);
            ry = rx;
        }
    }
    GXBegin(0xA0, 0, (u16)(n + 2));
    for (i = 0; i < (s32)o[0x24] + 2; i++) {
        if (i != 0) {
            s32 k = prim2d_angle(a);
            s32 wrap;
            f32 r;

            a = a + step;
            wrap = a >= lbl_802792F4.v;
            r = F32(o, 0x1C);
            prim2d_fifo_f32(PPC_FMULS(r, prim2d_sin(k)));
            prim2d_fifo_f32(PPC_FMULS(r, prim2d_cos(k)));
            prim2d_fifo_f32(lbl_802792C0.v);
            if (wrap) a = a - lbl_802792F4.v;
        } else {
            prim2d_pos3(lbl_802792C0.v, lbl_802792C0.v, lbl_802792C0.v);
        }
        if (!(U16(o, 4) & 0x100)) {
            prim2d_fifo_u32(U32(DP(u8, col), 0));
            col += 4;
        } else {
            prim2d_fifo_u32(col);
        }
        if (U16(o, 4) & 0x400) {
            f32 u, v;

            if (i != 0) {
                s32 k = prim2d_angle(b);
                s32 wrap;

                b = b + step;
                wrap = b >= lbl_802792F4.v;
                u = PPC_FMULS(rx, prim2d_sin(k));
                v = PPC_FMULS(ry, prim2d_cos(k));
                if (wrap) b = b - lbl_802792F4.v;
            } else {
                u = lbl_802792C0.v;
                v = u;
            }
            fn_800854D0((f32*)m2, (f32*)&sx, (f32*)&sy, (f32*)&sz, u, v, lbl_802792C0.v);
            prim2d_fifo_f32(sx.v / lbl_802792CC.v);
            prim2d_fifo_f32(sy.v / lbl_802792FC.v);
        } else if (uv != 0) {
            u8* t = DP(u8, uv);
            f32 v1 = F32(t, 4);

            prim2d_fifo_f32(F32(t, 0));
            prim2d_fifo_f32(v1);
            uv += 8;
        } else {
            prim2d_uv0();
        }
    }
}

/* RKO (12/10/26 22:05) — T5.63: tipo 3, desde el asm: cuadro con textura +0x26 (mezcla +7, color +0x29-0x2B) de ancho
 * +0x14 y alto +0x18 en el plano z = 0 (esquina en el origen y hacia -y; con el bit 1 de +0x24, centrado), color +0x1C
 * en los 4 vértices. Matriz: la vista trasladada al centro +8 (como fn_8007CCC8) con, según los bits de +0x24, columnas
 * de la vista copiadas a una identidad (0x20: las de y y z, 0x40: x y z, 0x80: x e y; carteles que miran a la cámara)
 * y giros en x/y/z (bits 2/4/8) de -lbl_80279304·(+0x2C/+0x30/+0x34) grados si alguno de los tres no es 0; sólo la
 * traslación sale de la vista trasladada. Uv: con el bit 0x400 de +4, las esquinas proyectadas a pantalla
 * (fn_800854D0 / (lbl_802792CC, lbl_802792FC)), escaladas por la tabla +0x20 (2 f32) si la hay; si no, con el bit 0x10
 * de +0x24 y la tabla +0x20, sus 4 pares; si no, (0,0) (1,0) (1,1) (0,1). Era el stub más llamado de la ejecución
 * larga (57 344 llamadas desde fn_8007C638, tipo 3 de la lista de la pantalla de texto). */
extern const gf32 lbl_802792D0;     /* 0.5 */
extern const gf32 lbl_80279304;     /* grados → radianes (0.017453292) */
extern const gf32 lbl_80279308;     /* -2.0 */
void PSMTXRotRad(f32* m, char axis, f32 rad);

void fn_8007D2B8(u8* o, f32* mtx) {
    gf32 mt[12], m[12], mb[12], mr[12]; /* 0x2C traslación, 0x5C resultado, 0x8C cartel, 0xBC giro */
    gf32 u[4], v[4], sz = {0};          /* uv de las esquinas (0x28/0x24 … 0x10/0xC) y la z de fn_800854D0 (no se usa) */
    f32 x0, x1, y0, y1, h;
    u16 f;
    u32 i;

    fn_80085D44(GADDR(get_texture_by_id(U16(o, 0x26))), o[7], o[0x29], o[0x2A], o[0x2B]);
    PSMTXIdentity((f32*)mt);
    fn_800880D4((f32*)mt, F32(o, 8), F32(o, 0xC), F32(o, 0x10));
    PSMTXConcat(mtx, (f32*)mt, (f32*)mt);
    PSMTXIdentity((f32*)mb);
    PSMTXIdentity((f32*)mr);
    PSMTXIdentity((f32*)m);
    if (U16(o, 0x24) & 0xE0) {
        if (U16(o, 0x24) & 0x20) {
            mb[1].v = F32(mtx, 0x4);
            mb[2].v = F32(mtx, 0x8);
            mb[5].v = F32(mtx, 0x14);
            mb[6].v = F32(mtx, 0x18);
            mb[9].v = F32(mtx, 0x24);
            mb[10].v = F32(mtx, 0x28);
        }
        f = U16(o, 0x24);
        if (f & 0x40) {
            mb[0].v = F32(mtx, 0x0);
            mb[2].v = F32(mtx, 0x8);
            mb[4].v = F32(mtx, 0x10);
            mb[6].v = F32(mtx, 0x18);
            mb[8].v = F32(mtx, 0x20);
            mb[10].v = F32(mtx, 0x28);
        } else if (f & 0x80) {
            mb[0].v = F32(mtx, 0x0);
            mb[1].v = F32(mtx, 0x4);
            mb[4].v = F32(mtx, 0x10);
            mb[5].v = F32(mtx, 0x14);
            mb[8].v = F32(mtx, 0x20);
            mb[9].v = F32(mtx, 0x24);
        }
    }
    /* fcmpu + bne: un NaN cuenta como distinto de 0, como el != de C */
    if (F32(o, 0x2C) != lbl_802792C0.v || F32(o, 0x30) != lbl_802792C0.v || F32(o, 0x34) != lbl_802792C0.v) {
        if (U16(o, 0x24) & 0xE) {
            if (U16(o, 0x24) & 2) {
                PSMTXRotRad((f32*)mr, 'x', PPC_FMULS(lbl_80279304.v, -F32(o, 0x2C)));
                PSMTXConcat((f32*)m, (f32*)mr, (f32*)m);
            }
            if (U16(o, 0x24) & 4) {
                PSMTXRotRad((f32*)mr, 'y', PPC_FMULS(lbl_80279304.v, -F32(o, 0x30)));
                PSMTXConcat((f32*)m, (f32*)mr, (f32*)m);
            }
            if (U16(o, 0x24) & 8) {
                PSMTXRotRad((f32*)mr, 'z', PPC_FMULS(lbl_80279304.v, -F32(o, 0x34)));
                PSMTXConcat((f32*)m, (f32*)mr, (f32*)m);
            }
        }
    }
    PSMTXConcat((f32*)mb, (f32*)m, (f32*)m);
    m[3].v = mt[3].v;
    m[7].v = mt[7].v;
    m[11].v = mt[11].v;
    GXLoadPosMtxImm((f32(*)[4])m, 0);
    f = U16(o, 0x24);
    h = -F32(o, 0x18);
    x1 = F32(o, 0x14);
    if (f & 1) {
        f32 t;

        y0 = PPC_FDIVS(h, lbl_80279308.v);
        t = PPC_FMULS(x1, lbl_802792D0.v);
        y1 = PPC_FADDS(y0, h);
        x0 = -t;
        x1 = PPC_FADDS(x0, x1);
    } else {
        y0 = lbl_802792C0.v;
        x0 = y0;
        y1 = h;
    }
    if (U16(o, 4) & 0x400) {
        fn_800854D0((f32*)m, (f32*)&u[0], (f32*)&v[0], (f32*)&sz, x0, y0, lbl_802792C0.v);
        fn_800854D0((f32*)m, (f32*)&u[1], (f32*)&v[1], (f32*)&sz, x1, y0, lbl_802792C0.v);
        fn_800854D0((f32*)m, (f32*)&u[2], (f32*)&v[2], (f32*)&sz, x1, y1, lbl_802792C0.v);
        fn_800854D0((f32*)m, (f32*)&u[3], (f32*)&v[3], (f32*)&sz, x0, y1, lbl_802792C0.v);
        for (i = 0; i < 4; i++) {
            u[i].v = PPC_FDIVS(u[i].v, lbl_802792CC.v);
            v[i].v = PPC_FDIVS(v[i].v, lbl_802792FC.v);
        }
        if (U32(o, 0x20) != 0) {
            for (i = 0; i < 4; i++) {
                u[i].v = PPC_FMULS(u[i].v, F32(DP(u8, U32(o, 0x20)), 0));
                v[i].v = PPC_FMULS(v[i].v, F32(DP(u8, U32(o, 0x20)), 4));
            }
        }
    } else if ((f & 0x10) && U32(o, 0x20) != 0) {
        for (i = 0; i < 4; i++) { /* lfs/stfs: copia de bits */
            ((gu32*)u)[i].v = U32(DP(u8, U32(o, 0x20)), i * 8);
            ((gu32*)v)[i].v = U32(DP(u8, U32(o, 0x20)), i * 8 + 4);
        }
    } else {
        u[0].v = lbl_802792C0.v;
        v[0].v = lbl_802792C0.v;
        u[1].v = lbl_80279300.v;
        v[1].v = lbl_802792C0.v;
        u[2].v = lbl_80279300.v;
        v[2].v = lbl_80279300.v;
        u[3].v = lbl_802792C0.v;
        v[3].v = lbl_80279300.v;
    }
    GXBegin(0x80, 0, 4);
    prim2d_pos3(x0, y0, lbl_802792C0.v);
    prim2d_fifo_u32(U32(o, 0x1C));
    prim2d_fifo_f32(u[0].v);
    prim2d_fifo_f32(v[0].v);
    prim2d_pos3(x1, y0, lbl_802792C0.v);
    prim2d_fifo_u32(U32(o, 0x1C));
    prim2d_fifo_f32(u[1].v);
    prim2d_fifo_f32(v[1].v);
    prim2d_pos3(x1, y1, lbl_802792C0.v);
    prim2d_fifo_u32(U32(o, 0x1C));
    prim2d_fifo_f32(u[2].v);
    prim2d_fifo_f32(v[2].v);
    prim2d_pos3(x0, y1, lbl_802792C0.v);
    prim2d_fifo_u32(U32(o, 0x1C));
    prim2d_fifo_f32(u[3].v);
    prim2d_fifo_f32(v[3].v);
}

/* flags de la pantalla de texto en curso & mask (0 sin pantalla) */
s32 fn_8007F590(s32 mask) {
    if (lbl_80277104.v == 0) return 0;
    return (s32)(((gu32*)DP(u8, lbl_80277104.v))->v & (u32)mask);
}

/* RKO (03/10/26 14:46) — T5.51: alta de primitivas en la pantalla de texto, escrita desde el asm: fn_8007F490 (crear
 * una del tipo dado), fn_8007F410 (encadenarla al final de la lista que se dibuja) y fn_8007DA6C (círculo relleno,
 * tipo 7; lo llama el grupo 0x21/17 para los efectos en la posición de un hueso). Lista de la pantalla
 * (lbl_80277104): +4/+8 primera/última en el modo normal, +0xC/+0x10 en el modo con CObj propio (flag 1). */
void* fn_8008515C(s32 size, u32 count);
void* fn_8007F490(s32 type);
void fn_8007F410(void* o);
void* fn_8007DA6C(f32* center, void* colors, void* uv, s32 nseg, u32 tex, s32 rgb, u32 flags, f32 radius, f32 angle);

/* RKO (03/10/26 14:46) — T5.51: primitiva nueva del tipo (u8) type, 1-7, con 0x28/0x14/0x38/0x24/0x24/0x20/0x2C B (la
 * tabla de salto 8020BD38), +0 siguiente y +4 a 0, +6 el tipo y +7 a 0. NULL con lbl_8022342C+0x3C ≠ 0, sin pantalla de
 * texto, con el tipo 0 o > 7 o sin memoria. */
void* fn_8007F490(s32 type) {
    static const u8 size[8] = {0, 0x28, 0x14, 0x38, 0x24, 0x24, 0x20, 0x2C};
    u8 t = (u8)type;
    u8* p;

    if (lbl_8022342C.padQueue != 0) return NULL;
    if (lbl_80277104.v == 0) return NULL;
    if (t == 0 || t > 7) return NULL;
    p = (u8*)fn_8008515C(size[t], 1);
    if (p == NULL) return NULL;
    U32(p, 0) = 0;
    U16(p, 4) = 0;
    p[6] = t;
    p[7] = 0;
    return p;
}

/* RKO (03/10/26 14:46) — T5.51: añadir la primitiva o al final de la lista de la pantalla de texto en curso (la del
 * modo con CObj propio con el flag 1). Sin pantalla o con o NULL, nada. Tras enlazarla relee lbl_80277104, como el asm. */
void fn_8007F410(void* o) {
    u32 a = GADDR(o);
    u8* s;

    if (lbl_80277104.v == 0) return;
    if (a == 0) return;
    s = DP(u8, lbl_80277104.v);
    if (U32(s, 0) & 1) {
        if (U32(s, 0xC) != 0) {
            U32(DP(u8, U32(s, 0x10)), 0) = a;
            U32(DP(u8, lbl_80277104.v), 0x10) = a;
        } else {
            U32(s, 0x10) = a;
            U32(DP(u8, lbl_80277104.v), 0xC) = a;
        }
    } else {
        if (U32(s, 4) != 0) {
            U32(DP(u8, U32(s, 8)), 0) = a;
            U32(DP(u8, lbl_80277104.v), 8) = a;
        } else {
            U32(s, 8) = a;
            U32(DP(u8, lbl_80277104.v), 4) = a;
        }
    }
}

/* RKO (03/10/26 14:46) — T5.51: círculo relleno (tipo 7, lo dibuja fn_8007C924): centro +8 (copia de center), radio
 * +0x1C, ángulo inicial +0x20, nseg segmentos (+0x24, u8), textura (u16) de tex en +0x26 y su byte alto (mezcla) en +7,
 * color rgb en +0x28 (bytes +0x29-0x2B), flags (u16) en +4 y tablas de colores +0x14 y uv +0x18. Con el bit 0x200 de
 * flags, las tablas se copian a bloques propios (fn_8008515C): nseg + 2 colores (u32) salvo con 0x100 (un solo color
 * en el propio campo: se guarda tal cual), y nseg + 2 pares uv (1 con 0x400; uv NULL = sin tabla); si falta memoria, la
 * primitiva se queda con tipo 0, sin encadenar. Sin el bit 0x200 guarda los dos valores tal cual (GA_RAW: con 0x100,
 * colors es un color). Copias de palabras (lfs/stfs no tocan los bits), releyendo el destino en cada una como el asm.
 * Devuelve la primitiva (NULL si fn_8007F490 no la crea). */
void* fn_8007DA6C(f32* center, void* colors, void* uv, s32 nseg, u32 tex, s32 rgb, u32 flags, f32 radius, f32 angle) {
    u8* o = (u8*)fn_8007F490(7);
    u32 k = flags & 0xFFFF;
    u32 n, i;

    if (o == NULL) return NULL;
    U32(o, 8) = U32(center, 0);
    U32(o, 0xC) = U32(center, 4);
    U32(o, 0x10) = U32(center, 8);
    if (flags & 0x200) {
        if (!(k & 0x100)) {
            n = (u32)(u8)nseg + 2;
            U32(o, 0x14) = GADDR(fn_8008515C((s32)(n << 2), 0));
            if (U32(o, 0x14) == 0) {
                o[6] = 0;
                return o;
            }
            for (i = 0; i < n; i++) {
                u32 v = U32(colors, i << 2);

                U32(DP(u8, U32(o, 0x14)), i << 2) = v;
            }
        } else {
            U32(o, 0x14) = GA_RAW(colors);
        }
        if (uv != NULL) {
            n = (k & 0x400) ? 1 : (u32)(u8)nseg + 2;
            U32(o, 0x18) = GADDR(fn_8008515C((s32)(n << 3), 0));
            if (U32(o, 0x18) == 0) {
                o[6] = 0;
                return o;
            }
            for (i = 0; i < n << 1; i++) {
                u32 v = U32(uv, i << 2);

                U32(DP(u8, U32(o, 0x18)), i << 2) = v;
            }
        } else {
            U32(o, 0x18) = 0;
        }
    } else {
        U32(o, 0x14) = GA_RAW(colors);
        U32(o, 0x18) = GA_RAW(uv);
    }
    F32(o, 0x1C) = radius;
    F32(o, 0x20) = angle;
    o[0x24] = (u8)nseg;
    U16(o, 0x26) = (u16)tex;
    U32(o, 0x28) = (u32)rgb;
    U16(o, 4) = (u16)flags;
    o[7] = (u8)(tex >> 24);
    fn_8007F410(o);
    return o;
}

/* RKO (29/10/26 18:35) — T5.78 (P4): fn_8007E478 (0x8007E478, 0x594 B), escrita desde el asm: alta de una primitiva de tipo 4
 * (0x24 B, fn_8007F490) en la pantalla de texto, como fn_8007DA6C/fn_8007ECD8: +8 vértices v (3 floats cada uno), +0xC
 * colores c (una palabra cada uno), +0x10 bloque uv de 8 palabras, +0x1C bloque x de 4 y +0x20 bloque y de 3 (x e y son
 * direcciones de consola; los dos llamadores del port pasan 0), +0x14 n (u16), +0x16 tex (u16) y +7 su byte alto, +0x18
 * b y +4 flags (u16: el 9.º argumento va en la pila y el asm lee su media palabra baja). Con el bit 0x200 de flags los
 * datos se copian a bloques propios (fn_8008515C): los n vértices, los n colores (con 0x100, c se guarda tal cual: es un
 * color) y los bloques uv, x e y si no son NULL (NULL: 0); si falta memoria, la primitiva se queda con tipo 0 y se
 * devuelve sin encadenar. Sin el bit, los cinco punteros tal cual. Copias de palabras (lfs/stfs no tocan los bits),
 * releyendo el destino en cada una salvo en los bloques x e y, como el asm (que copia de 8 en 8). Devuelve la dirección de
 * la primitiva (0 si fn_8007F490 no la crea); la llaman Nin's Files (fn_8009DD34) y el 0x33/18 de la VM. */
/* RKO (30/10/26 08:26) — T5.79 (P3): el cuerpo de fn_8007E478 pasa a prim2d_poly(tipo, …): fn_8007DEE4 tiene el mismo asm con
 * el tipo 5 (el diff de los dos asm es solo el «li r3, 4/5» de fn_8007F490) */
static u32 prim2d_poly(u8 type, void* v, void* c, void* uv, s32 x, s32 y, s32 n, u32 tex, u32 b, s32 flags) {
    u8* o = (u8*)fn_8007F490(type);
    u32 k = (u32)flags & 0xFFFF;
    u32 m = (u32)n & 0xFFFF;
    u32 i;

    if (o == NULL) return 0;
    if (k & 0x200) {
        U32(o, 0x8) = GADDR(fn_8008515C((s32)(m * 0xC), 0));
        if (U32(o, 0x8) == 0) {
            o[6] = 0;
            return GADDR(o);
        }
        for (i = 0; i < m * 3; i++) {
            u32 w = U32(v, i << 2);

            U32(DP(u8, U32(o, 0x8)), i << 2) = w;
        }
        if (!(k & 0x100)) {
            U32(o, 0xC) = GADDR(fn_8008515C((s32)(m << 2), 0));
            if (U32(o, 0xC) == 0) {
                o[6] = 0;
                return GADDR(o);
            }
            for (i = 0; i < m; i++) {
                u32 w = U32(c, i << 2);

                U32(DP(u8, U32(o, 0xC)), i << 2) = w;
            }
        } else {
            U32(o, 0xC) = GA_RAW(c);
        }
        if (uv != NULL) {
            U32(o, 0x10) = GADDR(fn_8008515C(0x20, 0));
            if (U32(o, 0x10) == 0) {
                o[6] = 0;
                return GADDR(o);
            }
            for (i = 0; i < 8; i++) {
                u32 w = U32(uv, i << 2);

                U32(DP(u8, U32(o, 0x10)), i << 2) = w;
            }
        } else {
            U32(o, 0x10) = 0;
        }
        if (x != 0) {
            u8* d;

            U32(o, 0x1C) = GADDR(fn_8008515C(0x10, 0));
            d = DP(u8, U32(o, 0x1C));
            if (d == NULL) {
                o[6] = 0;
                return GADDR(o);
            }
            for (i = 0; i < 4; i++) U32(d, i << 2) = U32(DP(u8, (u32)x), i << 2);
        } else {
            U32(o, 0x1C) = 0;
        }
        if (y != 0) {
            u8* d;

            U32(o, 0x20) = GADDR(fn_8008515C(0xC, 0));
            d = DP(u8, U32(o, 0x20));
            if (d == NULL) {
                o[6] = 0;
                return GADDR(o);
            }
            for (i = 0; i < 3; i++) U32(d, i << 2) = U32(DP(u8, (u32)y), i << 2);
        } else {
            U32(o, 0x20) = 0;
        }
    } else {
        U32(o, 0x8) = GA_RAW(v);
        U32(o, 0xC) = GA_RAW(c);
        U32(o, 0x10) = GA_RAW(uv);
        U32(o, 0x1C) = (u32)x;
        U32(o, 0x20) = (u32)y;
    }
    U16(o, 0x14) = (u16)m;
    U16(o, 0x16) = (u16)tex;
    U32(o, 0x18) = b;
    U16(o, 0x4) = (u16)k;
    o[7] = (u8)(tex >> 24);
    fn_8007F410(o);
    return GADDR(o);
}

u32 fn_8007E478(void* v, void* c, void* uv, s32 x, s32 y, s32 n, u32 tex, u32 b, s32 flags) {
    return prim2d_poly(4, v, c, uv, x, y, n, tex, b, flags);
}

/* RKO (30/10/26 08:26) — T5.79 (P3): fn_8007DEE4, la misma primitiva con el tipo 5 (la llaman el 0x33/19 de la VM y
 * fn_8007BAB4) */
u32 fn_8007DEE4(void* v, void* c, void* uv, s32 x, s32 y, s32 n, u32 tex, u32 b, s32 flags) {
    return prim2d_poly(5, v, c, uv, x, y, n, tex, b, flags);
}
/* RKO (04/10/26 11:53) — T5.53: texto con la fuente del sistema, escrito desde el asm: fn_8007AF1C (la que llama
 * read_text_opcode en las órdenes 0x81/0x82 si el texto tiene los bits 0x30 de +8) y sus ayudantes de la TU. Texto t
 * (0x38 B, ver fn_80083D88 en code_8007f7e0.c): +8 flags (0x1 avance proporcional, 0x2 centrar la primera línea),
 * +0xC/+0x10 pluma x/y, +0x14 x de inicio de línea, +0x20 plantilla del cuadro de un carácter (4 vértices de 2 B y el
 * color en +8), +0x30 tamaño, +0x31 interlineado y +0x32 profundidad (s8). Tres fuentes: la del IPL cargada con
 * OSLoadFont (modo ≠ 0 en lbl_8027710C: cada carácter se expande a una celda de lbl_80277114), la del IPL con
 * OSInitFont (modo 0, hoja de texturas de la ROM) y, sin ninguna (lbl_80277110 = 0), la del juego (texturas 0xC/0xF:
 * celdas de 6x6 en hojas de 21 columnas). Las salidas por puntero son palabras de consola (big-endian), como en el
 * asm; las de las funciones del SO, también (como GXGetScissor en gx.c). */
extern gu32 lbl_80277120;           /* imagen de la hoja cargada en GX por fn_8007B5A4 (no la recarga si se repite) */
extern gu32 lbl_80277130;           /* siguiente celda de lbl_80277114 (byte bajo; sube de uno en uno) */
extern u8 lbl_80276960[];           /* uv fijas del cuadro con la fuente cargada: (0,0) (0x80,0) (0x80,0x80) (0,0x80) */
extern u8 lbl_8020AF38[];           /* caracteres de 2 B: código u16, ancho s8, relleno; dos tablas (la de la textura
                                     * 0xF en +0x6E8), cada una terminada en código 0 */
extern u8 lbl_8020AEE4[];           /* caracteres de 1 B: código, ancho s8; terminada en 0 */
extern const gf32 lbl_802792B0;     /* 6.0: lado de la celda de la fuente del juego */
extern const gf32 lbl_802792C4;     /* 24.0: alto de la fuente del juego */
extern const gf32 lbl_802792C8;     /* 10.0: avance del espacio proporcional, en unidades de la escala */
extern const gf32 lbl_802792D0;     /* 0.5 */
extern const gf32 lbl_802792E0;     /* 128.0: z de la pluma / lado de las uv del cuadro */
char* OSGetFontTexel(const char* string, void* image, s32 pos, s32 stride, s32* width);
char* OSGetFontTexture(const char* string, void** image, s32* x, s32* y, s32* width);
void GXSetNumTexGens(u8 n);
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type);
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx);
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXInitTexObjLOD(void* obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp,
                     u8 edge_lod, u32 max_aniso);
void GXLoadTexObj(void* obj, u32 id);
void GXSetNumTevStages(u8 n);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void fn_80085890(u32 m);

u8* fn_8007A850(u8* p, gs32* width);
u8* fn_8007A8B8(u8* p, gs32* sel, gs32* width, u8* uv);
s32 fn_8007AB10(u8* p, gs32* width, gs32* idx);
s32 fn_8007ABBC(u8* p, gs32* width, gs32* idx);
f32 fn_8007AC20(u8* p, u8 size, u8 lead, u32 flags, gf32* box);
void fn_8007AF1C(void* t, u8* p, void* cobj);
void fn_8007B478(u32 q, u8* uv);
void fn_8007B5A4(u32 img, u32 m);
void fn_8007B6E0(u32 img, u32 m);
void fn_8007B88C(void);

__attribute__((weak)) void prim2d_fifo_u8(u8 v) { gxfifo_u8(v); }

/* primer byte de un carácter de 2 B (Shift-JIS): 0x80-0x9F o desde 0xE0 */
static int sjis_lead(u8 c) { return (c >= 0x80 && c <= 0x9F) || c >= 0xE0; }

/* esquinas de un cuadro en el orden de fn_8007B478: (u0,v0) (u1,v0) (u1,v1) (u0,v1), un byte cada coordenada */
static void quad_uv(u8* uv, s32 u0, s32 v0, s32 u1, s32 v1) {
    uv[0] = (u8)u0;
    uv[1] = (u8)v0;
    uv[2] = (u8)u1;
    uv[3] = (u8)v0;
    uv[4] = (u8)u1;
    uv[5] = (u8)v1;
    uv[6] = (u8)u0;
    uv[7] = (u8)v1;
}

/* RKO (04/10/26 11:53) — T5.53: carácter de 2 B en p (u16): busca el código en la primera tabla de lbl_8020AF38
 * (devuelve 0) y luego en la segunda (devuelve 1); *width = su ancho e *idx = su posición en la tabla. Sin encontrarlo,
 * ancho 0x18, índice 0 y 0. El código de p se relee en cada comparación, como el asm. */
s32 fn_8007AB10(u8* p, gs32* width, gs32* idx) {
    s32 k;

    for (k = 0; k < 2; k++) {
        u8* e = lbl_8020AF38 + k * 0x6E8;
        u32 i;

        for (i = 0; U16(e, 0) != 0; i++, e += 4) {
            /* RKO (24/11/26 13:26) — T8.26 (A): el carácter de la cadena, byte a byte en BE: la cadena no está alineada (UBSan: un gu16 en
             * dirección impar; la consola hace lhz desalineado, que Gekko admite) y el valor es el mismo */
            if (U16(e, 0) == (u16)(p[0] << 8 | p[1])) {
                width->v = (s8)e[2];
                idx->v = (s32)i;
                return k;
            }
        }
    }
    width->v = 0x18;
    idx->v = 0;
    return 0;
}

/* RKO (04/10/26 11:53) — T5.53: carácter de 1 B: lo mismo con lbl_8020AEE4 (sin encontrarlo, ancho 0x10). Devuelve
 * siempre 0 (la textura 0xC). */
s32 fn_8007ABBC(u8* p, gs32* width, gs32* idx) {
    u8* e;
    u32 i;

    for (i = 0, e = lbl_8020AEE4; e[0] != 0; i++, e += 2) {
        if (e[0] == p[0]) {
            width->v = (s8)e[1];
            idx->v = (s32)i;
            return 0;
        }
    }
    width->v = 0x10;
    idx->v = 0;
    return 0;
}

/* RKO (04/10/26 11:53) — T5.53: ancho (*width) del carácter de p; devuelve el siguiente (p + 2 o p + 1) */
u8* fn_8007A850(u8* p, gs32* width) {
    gs32 idx;

    if (sjis_lead(p[0])) {
        fn_8007AB10(p, width, &idx);
        return p + 2;
    }
    fn_8007ABBC(p, width, &idx);
    return p + 1;
}

/* RKO (04/10/26 11:53) — T5.53: carácter de la fuente del juego en p: *sel = hoja (0: textura 0xC; 1: 0xF, la de la
 * segunda tabla), *width su ancho y uv[8] su celda (índice i: columna i % 21, fila i / 21, lado 6) con quad_uv. *sel se
 * escribe antes que uv, como el asm. Devuelve el carácter siguiente. */
u8* fn_8007A8B8(u8* p, gs32* sel, gs32* width, u8* uv) {
    gs32 idx;
    u8* next;
    f32 u, v;

    if (sjis_lead(p[0])) {
        sel->v = fn_8007AB10(p, width, &idx);
        next = p + 2;
    } else {
        sel->v = fn_8007ABBC(p, width, &idx);
        next = p + 1;
    }
    u = PPC_FMULS(lbl_802792B0.v, (f32)(idx.v % 21));
    v = PPC_FMULS(lbl_802792B0.v, (f32)(idx.v / 21));
    quad_uv(uv, PPC_FCTIWZ(u), PPC_FCTIWZ(v), PPC_FCTIWZ(lbl_802792B0.v + u), PPC_FCTIWZ(lbl_802792B0.v + v));
    return next;
}

/* RKO (04/10/26 11:53) — T5.53: medida de la primera línea de p (hasta el 0 o el primer salto 0xA/0xD) con el tamaño
 * size y el interlineado lead (s8) y las flags del texto: box = (ancho máximo, alto: lead si hay salto, si no 0);
 * devuelve la x que la centra en 640 de ancho, (640 - ancho) · 0.5. Avance de cada carácter: el tamaño, o con el flag
 * 1, fctiwz(ancho · escala) (espacio: fctiwz(10 · escala)), con escala = size / alto de la fuente (24 sin fuente del
 * IPL); se suma en s16. Los máximos con fcmpo + bge (con NaN se toma el nuevo). El asm hace que lbl_80277108 apunte a
 * un texto falso de la pila mientras mide y lo restaura al acabar; nada lo lee entretanto, así que el C no lo toca. */
f32 fn_8007AC20(u8* p, u8 size, u8 lead, u32 flags, gf32* box) {
    gs32 cw;
    f32 scale, space, x, y, maxx, maxy;
    s32 first = 1, w;
    u8 c;

    if (lbl_80277110.v != 0) {
        scale = (f32)(s8)size / (f32)U16(DP(u8, lbl_80277110.v), 0xC);
    } else {
        scale = (f32)(s8)size / lbl_802792C4.v;
    }
    space = PPC_FMULS(lbl_802792C8.v, scale);
    x = y = maxx = maxy = lbl_802792C0.v;
    while ((c = *p) != 0 && first) {
        if (!(maxx >= x)) maxx = x;
        if (c == 0xA || c == 0xD) {
            x = lbl_802792C0.v; /* el inicio de línea del texto falso */
            y = y + (f32)(s8)lead;
            if (!(maxy >= y)) maxy = y;
            first = 0;
            p++;
            continue;
        }
        if (c == 0x20) {
            w = (flags & 1) ? PPC_FCTIWZ(space) : (s8)size;
            p++;
        } else {
            p = fn_8007A850(p, &cw);
            w = (flags & 1) ? PPC_FCTIWZ(PPC_FMULS((f32)cw.v, scale)) : (s8)size;
        }
        x = x + (f32)(s16)w;
    }
    if (!(maxx >= x)) maxx = x;
    box[0].v = maxx;
    box[1].v = maxy;
    return PPC_FMULS(lbl_802792CC.v - maxx, lbl_802792D0.v);
}

/* RKO (04/10/26 11:53) — T5.53: textura del cuadro: la hoja img (GX_TEXMAP0, matriz de textura identidad 0x1E) con el
 * tamaño de la cabecera de la fuente (+wo/+ho; formato +0x18) y el modo m de fn_80085890; sin fuente del IPL, sin
 * textura (modo 0xF). La cabecera se lee después de las llamadas de GX, como el asm. */
static void font_tex(u32 img, u32 wo, u32 ho, u32 m) {
    u8 obj[0x20] __attribute__((aligned(8)));
    gf32 mtx[12];
    u8* f;

    if (lbl_80277110.v == 0) {
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        fn_80085890(0xF);
        return;
    }
    GXSetNumTexGens(1);
    PSMTXIdentity((f32*)mtx);
    GXLoadTexMtxImm((f32*)mtx, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    f = DP(u8, lbl_80277110.v);
    GXInitTexObj(obj, GP_RAW(void, img), U16(f, wo), U16(f, ho), U16(f, 0x18), 0, 0, 0);
    GXInitTexObjLOD(obj, 5, 1, lbl_802792C0.v, lbl_802792C0.v, lbl_802792C0.v, 0, 0, 0);
    GXLoadTexObj(obj, 0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    fn_80085890(m);
}

/* RKO (04/10/26 11:53) — T5.53: hoja de la fuente del IPL (tamaño de hoja +0x1E/+0x20), salvo si es la misma que la
 * última (lbl_80277120) */
void fn_8007B5A4(u32 img, u32 m) {
    if (lbl_80277120.v == img) return;
    lbl_80277120.v = img;
    font_tex(img, 0x1E, 0x20, m);
}

/* RKO (04/10/26 11:53) — T5.53: celda de la fuente cargada (tamaño de celda +0x10/+0x12), siempre */
void fn_8007B6E0(u32 img, u32 m) { font_tex(img, 0x10, 0x12, m); }

/* RKO (04/10/26 11:53) — T5.53: cuadro de un carácter (GX_QUADS, 4 vértices; plantilla q = +0x20 del texto): por
 * vértice, posición (2 B de q), color (la palabra q+8) y uv (2 B): las fijas de lbl_80276960 con la fuente cargada
 * (modo ≠ 0), si no las de uv. Al FIFO de GX como fn_8007D978 (prim2d_fifo_*: sin efecto hasta F7).
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.7 los prim2d_fifo_* llaman a gxfifo_* y escriben la FIFO del port
 * (include/guest/gxfifo.h), que leen gxdec, el volcado .dff (SCON4_GXFIFO_DFF) y dffview; ya no van «sin efecto». */
void fn_8007B478(u32 q, u8* uv) {
    const u8* st;
    u8* v;
    u32 i;

    GXBegin(0x80, 0, 4);
    v = DP(u8, q);
    st = (lbl_8027710C.v & 0xF) ? lbl_80276960 : uv;
    for (i = 0; i < 4; i++) {
        prim2d_fifo_u8(v[2 * i]);
        prim2d_fifo_u8(v[2 * i + 1]);
        prim2d_fifo_u32(U32(v, 8));
        prim2d_fifo_u8(st[2 * i]);
        prim2d_fifo_u8(st[2 * i + 1]);
    }
}

/* RKO (04/10/26 11:53) — T5.53: vacía (solo blr; read_text_opcode la llama tras cargar la fuente) */
void fn_8007B88C(void) {}

/* celda (u8) lbl_80277130 de las texturas de la fuente cargada, de lbl_8027711C B; el asm la recalcula de los
 * globales en cada uso (memset podría pisarlos) */
#define FONT_CELL() (lbl_80277114.v + lbl_8027711C.v * (u8)lbl_80277130.v)

/* RKO (04/10/26 11:53) — T5.53: dibujar la cadena p (hasta el 0) con la fuente del sistema, con la matriz de vista de
 * cobj y la pluma del texto t. Con el flag 2, la primera línea se centra antes de su primer carácter (fn_8007AC20; un
 * salto lo rearma); 0xA/0xD vuelven a x de inicio y bajan el interlineado; el espacio avanza sin dibujar. Cada
 * carácter: matriz de vista con la traslación (x, y, profundidad - 128), su textura y uv (según la fuente, ver arriba)
 * y el cuadro de fn_8007B478; luego avanza como en fn_8007AC20 (con el ancho que da la fuente). Las salidas de la
 * fuente (ancho, hoja, posición e imagen en la ROM) viven fuera del bucle como en la pila del asm: con la fuente
 * cargada pero sin celdas (lbl_80277114 = 0) se reusa el ancho anterior, y la uv del cuadro queda la de antes. */
void fn_8007AF1C(void* t, u8* p, void* cobj) {
    gf32 mtx[12];
    gf32 box[2];
    gs32 sel = {0}, fx = {0}, fy = {0}, width = {0};
    gu32 img = {0};
    u8 uv[8], uv2[8];
    u8* uvp = NULL;
    f32 scale, space;
    s32 first = 1, w;
    u8 c;

    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(cobj, (f32(*)[4])mtx);
    if (lbl_80277110.v != 0) {
        scale = (f32)(s8)B8(t, 0x30) / (f32)U16(DP(u8, lbl_80277110.v), 0xC);
    } else {
        scale = (f32)(s8)B8(t, 0x30) / lbl_802792C4.v;
    }
    space = PPC_FMULS(lbl_802792C8.v, scale);
    while ((c = *p) != 0) {
        u32 flags = U32(t, 8);
        f32 px;

        if ((flags & 2) && first) {
            F32(t, 0xC) = fn_8007AC20(p, B8(t, 0x30), B8(t, 0x31), flags, box);
            first = 0;
        }
        if (c == 0xA || c == 0xD) {
            F32(t, 0xC) = F32(t, 0x14);
            first = 1;
            p++;
            F32(t, 0x10) = F32(t, 0x10) + (f32)(s8)B8(t, 0x31);
            continue;
        }
        if (c == 0x20) {
            flags = U32(t, 8);
            px = F32(t, 0xC);
            w = (flags & 1) ? PPC_FCTIWZ(space) : (s8)B8(t, 0x30);
            p++;
            F32(t, 0xC) = px + (f32)(s16)w;
            continue;
        }
        mtx[3].v = F32(t, 0xC);
        mtx[7].v = F32(t, 0x10);
        mtx[11].v = (f32)(s8)B8(t, 0x32) - lbl_802792E0.v;
        GXLoadPosMtxImm((f32(*)[4])mtx, 0);
        if (lbl_8027710C.v & 0xF) {
            if (lbl_80277114.v != 0) {
                memset(DP(void, FONT_CELL()), 0, lbl_8027711C.v);
                p = (u8*)OSGetFontTexel((const char*)p, GP_RAW(void, FONT_CELL()), 0, 6, (s32*)(void*)&width);
                fn_8007B6E0(FONT_CELL(), 0);
                DCFlushRange(GP_RAW(void, FONT_CELL()), lbl_8027711C.v);
                lbl_80277130.v++;
                uvp = NULL;
            }
        } else if (lbl_80277110.v != 0) {
            u8* f;
            f32 u0, v0, u1, v1;

            p = (u8*)OSGetFontTexture((const char*)p, (void**)(void*)&img, (s32*)(void*)&fx, (s32*)(void*)&fy,
                                      (s32*)(void*)&width);
            f = DP(u8, lbl_80277110.v);
            u0 = PPC_FMULS(lbl_802792E0.v, (f32)fx.v / (f32)U16(f, 0x1E));
            v0 = PPC_FMULS(lbl_802792E0.v, (f32)fy.v / (f32)U16(f, 0x20));
            u1 = u0 + PPC_FMULS(lbl_802792E0.v, (f32)U16(f, 0x10) / (f32)U16(f, 0x1E));
            v1 = v0 + PPC_FMULS(lbl_802792E0.v, (f32)U16(f, 0x12) / (f32)U16(f, 0x20));
            quad_uv(uv2, PPC_FCTIWZ(u0), PPC_FCTIWZ(v0), PPC_FCTIWZ(u1), PPC_FCTIWZ(v1));
            fn_8007B5A4(img.v, 0);
            uvp = uv2;
        } else {
            p = fn_8007A8B8(p, &sel, &width, uv);
            if (sel.v == 0) {
                fn_80085D44(GADDR(get_texture_by_id(0xC)), 0, 0, 0, 0);
            } else {
                fn_80085D44(GADDR(get_texture_by_id(0xF)), 0, 0, (u8)(sel.v - 1), (u8)(sel.v - 1));
            }
            uvp = uv;
        }
        fn_8007B478(U32(t, 0x20), uvp);
        flags = U32(t, 8);
        px = F32(t, 0xC);
        w = (flags & 1) ? PPC_FCTIWZ(PPC_FMULS((f32)width.v, scale)) : (s8)B8(t, 0x30);
        F32(t, 0xC) = px + (f32)(s16)w;
    }
}
/* RKO (12/10/26 17:42) — T5.62 (mixtoB; bloque para code_8007a850.c, a empalmar antes del #endif final): fn_8007ECD8,
 * desde el asm: alta de una primitiva de tipo 3 (0x38 B, fn_8007F490) en la pantalla de texto, como fn_8007DA6C para el
 * círculo: +8/+0xC/+0x10 = pos[0..2], +0x14/+0x18 = escala[0..1], +0x1C = color; con el bit 0x200 de flags y uv ≠ NULL,
 * copia de 1 par uv (con 0x400) o 4 a un bloque propio (fn_8008515C(n·8, 0)) en +0x20 (sin memoria: tipo 0 y se
 * devuelve sin encadenar); si no, +0x20 = 0. Después +0x24 = a (u16), +0x26 = tex (u16), +7 = tex >> 24, +0x28 = b,
 * +0x2C/+0x30/+0x34 = z, +4 = flags (u16) sin el bit 0x100, y se encadena (fn_8007F410). Devuelve la primitiva (NULL si
 * fn_8007F490 no la crea). Copias de palabras (lfs/stfs no tocan los bits), releyendo el destino en cada una como el
 * asm. La llaman fn_8009D1CC (texto de depuración de los equipos, code_8009a044.c) y el grupo 0x33 de la VM. */
void* fn_8007ECD8(s32 a, void* pos, void* scale, u32 color, u32 tex, u32 b, void* uv, u32 flags, f32 z) {
    u8* o = (u8*)fn_8007F490(3);
    u32 k = flags & 0xFFFF;

    if (o == NULL) return NULL;
    U32(o, 0x8) = U32(pos, 0x0);
    U32(o, 0xC) = U32(pos, 0x4);
    U32(o, 0x10) = U32(pos, 0x8);
    U32(o, 0x14) = U32(scale, 0x0);
    U32(o, 0x18) = U32(scale, 0x4);
    U32(o, 0x1C) = color;
    if ((flags & 0x200) && uv != NULL) {
        u32 n = (k & 0x400) ? 1 : 4;
        u32 i;

        U32(o, 0x20) = GADDR(fn_8008515C((s32)(n << 3), 0));
        if (U32(o, 0x20) == 0) {
            o[6] = 0;
            return o;
        }
        for (i = 0; i < n << 1; i++) {
            u32 v = U32(uv, i << 2);

            U32(DP(u8, U32(o, 0x20)), i << 2) = v;
        }
    } else {
        U32(o, 0x20) = 0;
    }
    U16(o, 0x24) = (u16)a;
    U16(o, 0x26) = (u16)tex;
    U32(o, 0x28) = b;
    F32(o, 0x2C) = z;
    F32(o, 0x30) = z;
    F32(o, 0x34) = z;
    U16(o, 0x4) = (u16)(k & ~0x100u);
    o[7] = (u8)(tex >> 24);
    fn_8007F410(o);
    return o;
}

/* RKO (30/10/26 08:27) — T5.79 (P3): las primitivas de depuración que quedaban sin C del port, desde el asm: altas en la
 * pantalla de texto (fn_8007F378 segmento, tipo 1; fn_8007EF7C tira de vértices, tipo 2; fn_8007DE48 esfera, tipo 6;
 * fn_8007EA0C imagen 3D, tipo 3 con tres floats) y las figuras que se montan con ellas (fn_8007BE44 esfera de 32
 * segmentos, fn_8007C40C segmento de un color, fn_8007BCD8 triángulo, fn_8007BD98 cuadrilátero, fn_8007BAB4 disco de
 * 17 puntos, fn_8007BE7C caja con sus caras, fn_8007C2C8 ejes de una matriz). Ningún guion las alcanza (grupo 0x33 y
 * los dibujos de depuración de colisiones y cámara). Copias de palabras (lfs/stfs no tocan los bits), como
 * fn_8007DA6C; los vértices locales son vectores de consola (big-endian) que se pasan a las PSMTX/PSVEC del port. */
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void PSVECAdd(const void* va, const void* vb, void* vd);
void PSQUATScale(const void* src, void* dst, f32 s);   /* mtx.c: es el PSVECScale de tp */
void fn_8008837C(void* v);                            /* vec4.c: (0, 0, 0) */
void fn_80088248(f32* mtx, s32 axis, f32* out);       /* code_80088130.c: columna 'x'/'y'/'z' */
extern const gf64 lbl_802792E8;     /* 5.0 (doble): radio del disco */
extern const gf32 lbl_802792F8;     /* 22.5: paso del disco */
u32 fn_8007F378(void* v, void* v2, u32 c0, u32 c1, s32 n, s32 flags);
u32 fn_8007EF7C(void* v, void* c, s32 n, s32 tex, s32 flags);
u32 fn_8007DE48(void* v, u32 c, s32 n, s32 tex, s32 flags, f32 f);
u32 fn_8007BE44(s32 a, f32* v, u32 color, f32 r);
u32 fn_8007C40C(s32 a, f32* v0, f32* v1, u32 color);
void fn_8007BCD8(s32 a, f32* m, u32 color, f32 x, f32 y);
void fn_8007BD98(s32 a, f32* m, u32 color, f32 x, f32 y);
void fn_8007BAB4(s32 a, f32* m, u32 c1, u32 c2, f32 x);
void fn_8007BE7C(s32 a, f32* m, f32* p0, f32* p1, u32 color, u32 faces);
void fn_8007C2C8(s32 a, f32* m, f32 s);
void fn_8007EA0C(u16 a, void* pos, void* scale, u32 color, s32 tex, u32 b, s32 uv, s32 flags, f32 x, f32 y, f32 z);

/* segmento (tipo 1, 0x28 B): +8 v[0..2], +0x14 v2[0..2], +0x20/+0x24 colores de los extremos, +7 n (u8) y +4 flags
 * (u16) sin los bits 0x300 (nunca copia a bloques propios); devuelve la primitiva (0 si fn_8007F490 no la crea) */
u32 fn_8007F378(void* v, void* v2, u32 c0, u32 c1, s32 n, s32 flags) {
    u8* o = (u8*)fn_8007F490(1);

    if (o == NULL) return 0;
    U32(o, 0x8) = U32(v, 0x0);
    U32(o, 0xC) = U32(v, 0x4);
    U32(o, 0x10) = U32(v, 0x8);
    U32(o, 0x14) = U32(v2, 0x0);
    U32(o, 0x18) = U32(v2, 0x4);
    U32(o, 0x1C) = U32(v2, 0x8);
    U32(o, 0x20) = c0;
    U32(o, 0x24) = c1;
    o[7] = (u8)n;
    U16(o, 0x4) = (u16)((u32)flags & ~0x300u);
    fn_8007F410(o);
    return GADDR(o);
}

/* tira de n (u16) vértices (tipo 2, 0x14 B): +8 vértices (3 floats cada uno), +0xC colores (uno por vértice), +0x10 n,
 * +7 tex (u8) y +4 flags (u16). Con el bit 0x200 los datos se copian a bloques propios (fn_8008515C): los vértices y,
 * sin 0x100, los colores (con 0x100, c es un color y se guarda tal cual); sin memoria, la primitiva se queda con tipo 0
 * y se devuelve sin encadenar. Sin el bit, los dos punteros tal cual. El destino se relee en cada palabra (como el asm,
 * que copia de 8 en 8). */
u32 fn_8007EF7C(void* v, void* c, s32 n, s32 tex, s32 flags) {
    u8* o = (u8*)fn_8007F490(2);
    u32 m = (u32)n & 0xFFFF;
    u32 k = (u32)flags & 0xFFFF;
    u32 i;

    if (o == NULL) return 0;
    if (k & 0x200) {
        U32(o, 0x8) = GADDR(fn_8008515C((s32)(m * 0xC), 0));
        if (U32(o, 0x8) == 0) {
            o[6] = 0;
            return GADDR(o);
        }
        for (i = 0; i < m * 3; i++) {
            u32 w = U32(v, i << 2);

            U32(DP(u8, U32(o, 0x8)), i << 2) = w;
        }
        if (!(k & 0x100)) {
            U32(o, 0xC) = GADDR(fn_8008515C((s32)(m << 2), 0));
            if (U32(o, 0xC) == 0) {
                o[6] = 0;
                return GADDR(o);
            }
            for (i = 0; i < m; i++) {
                u32 w = U32(c, i << 2);

                U32(DP(u8, U32(o, 0xC)), i << 2) = w;
            }
        } else {
            U32(o, 0xC) = GA_RAW(c);
        }
    } else {
        U32(o, 0x8) = GA_RAW(v);
        U32(o, 0xC) = GA_RAW(c);
    }
    U16(o, 0x10) = (u16)m;
    o[7] = (u8)tex;
    U16(o, 0x4) = (u16)k;
    fn_8007F410(o);
    return GADDR(o);
}

/* esfera (tipo 6, 0x20 B): +8 centro, +0x14 color, +0x18 radio f, +0x1C n segmentos (u8), +7 tex (u8), +4 flags (u16) y
 * +0x1D/+0x1E a 0 */
u32 fn_8007DE48(void* v, u32 c, s32 n, s32 tex, s32 flags, f32 f) {
    u8* o = (u8*)fn_8007F490(6);

    if (o == NULL) return 0;
    U32(o, 0x8) = U32(v, 0x0);
    U32(o, 0xC) = U32(v, 0x4);
    U32(o, 0x10) = U32(v, 0x8);
    U32(o, 0x14) = c;
    F32(o, 0x18) = f;
    o[0x1C] = (u8)n;
    o[7] = (u8)tex;
    U16(o, 0x4) = (u16)flags;
    o[0x1D] = 0;
    U16(o, 0x1E) = 0;
    fn_8007F410(o);
    return GADDR(o);
}

/* esfera de radio r en v (32 segmentos, tex 6, flags 0x17); el a de los llamadores no se lee */
u32 fn_8007BE44(s32 a, f32* v, u32 color, f32 r) {
    (void)a;
    return fn_8007DE48(v, color, 0x20, 6, 0x17, r);
}

/* segmento de v0 a v1 con el mismo color en los dos extremos (el asm deja color también en r6) */
u32 fn_8007C40C(s32 a, f32* v0, f32* v1, u32 color) {
    (void)a;
    return fn_8007F378(v0, v1, color, color, 6, 0x17);
}

/* triángulo (0, 0, 0), (0, 0, x), (0, y, 0) por la matriz m: fn_8007E478 con un color (flags 0x300) */
void fn_8007BCD8(s32 a, f32* m, u32 color, f32 x, f32 y) {
    gf32 v[9];   /* sp+0x10 */
    s32 i;

    (void)a;
    for (i = 0; i < 3; i++) fn_8008837C((void*)&v[i * 3]);
    v[5].v = x;
    v[7].v = y;
    for (i = 0; i < 3; i++) PSMTXMultVec(m, (const void*)&v[i * 3], (void*)&v[i * 3]);
    fn_8007E478((void*)v, GP_RAW(void, color), NULL, 0, 0, 3, 0, 0, 0x300);
}

/* tira de 4 vértices (0, 0, 0), (0, 0, x), (0, y, 0), (0, 0, 0) por la matriz m: fn_8007EF7C con un color (flags 0x300) */
void fn_8007BD98(s32 a, f32* m, u32 color, f32 x, f32 y) {
    gf32 v[12];   /* sp+0x8 */
    s32 i;

    (void)a;
    for (i = 0; i < 4; i++) fn_8008837C((void*)&v[i * 3]);
    v[5].v = x;
    v[7].v = y;
    for (i = 0; i < 4; i++) PSMTXMultVec(m, (const void*)&v[i * 3], (void*)&v[i * 3]);
    fn_8007EF7C((void*)v, GP_RAW(void, color), 4, 6, 0x300);
}

/* disco: centro (0, 0, 0) con color c1 y 17 puntos de radio 5 en el plano y = 0 (ángulos desde 0 de 22,5 en 22,5, con
 * la vuelta a 360 como fn_8007CCC8) con color c2, por la matriz m con su traslación y + x; polígono de 18 vértices
 * (fn_8007DEE4, flags 0x216: copia a bloques propios) y 16 radios del centro a los puntos 1-16 (fn_8007C40C con c2) */
void fn_8007BAB4(s32 a, f32* m, u32 c1, u32 c2, f32 x) {
    gu32 col[18];     /* sp+0x40 */
    gf32 v[18 * 3];   /* sp+0x88 */
    gf32 mtx[12];     /* sp+0x10 */
    f32 ang = lbl_802792C0.v;
    f32 y0 = lbl_802792C0.v;
    s32 i;

    col[0].v = c1;
    for (i = 1; i < 18; i++) col[i].v = c2;
    fn_8008837C((void*)&v[0]);
    for (i = 1; i < 18; i++) {
        s32 k = prim2d_angle(ang);
        s32 wrap = ang >= lbl_802792F4.v;   /* fcmpo + cror: con NaN no */

        v[i * 3 + 0].v = PPC_FRSP(lbl_802792E8.v * (f64)prim2d_sin(k));
        v[i * 3 + 1].v = y0;
        v[i * 3 + 2].v = PPC_FRSP(lbl_802792E8.v * (f64)prim2d_cos(k));
        if (wrap) ang = PPC_FSUBS(ang, lbl_802792F4.v);
        ang = PPC_FADDS(ang, lbl_802792F8.v);
    }
    PSMTXCopy(m, (f32*)mtx);
    mtx[7].v = PPC_FADDS(mtx[7].v, x);
    for (i = 0; i < 18; i++) PSMTXMultVec((const f32*)mtx, (const void*)&v[i * 3], (void*)&v[i * 3]);
    fn_8007DEE4((void*)v, (void*)col, NULL, 0, 0, 0x12, 0, 0, 0x216);
    for (i = 0; i < 16; i++) fn_8007C40C(a, (f32*)(void*)&v[0], (f32*)(void*)&v[(i + 1) * 3], c2);
}

/* caja de p0 (mínimo) a p1 (máximo) por la matriz m: aristas con una tira de 10 vértices (fn_8007EF7C) y 3 segmentos
 * (fn_8007F378), todo con flags 0x317; después, una cara (fn_8007E478, 4 vértices) por cada bit de faces & 0x3F0000, en
 * el orden 0x40000, 0x20000, 0x10000, 0x80000, 0x200000, 0x100000, con el alfa del color / 4. En el asm faces es el r8
 * que deja el llamador (fn_800676DC: los flags de la restricción); el a no se lee. */
void fn_8007BE7C(s32 a, f32* m, f32* p0, f32* p1, u32 color, u32 faces) {
    static const u8 face[6][4] = {{5, 6, 8, 7}, {0, 5, 3, 8}, {0, 1, 3, 2}, {1, 6, 2, 7}, {3, 2, 8, 7}, {0, 1, 5, 6}};
    static const u32 bit[6] = {0x40000, 0x20000, 0x10000, 0x80000, 0x200000, 0x100000};
    gu32 v[30];   /* sp+0x40: 10 vértices */
    gu32 q[12];   /* sp+0x10: la cara */
    u32 x0 = U32(p0, 0x0), y0 = U32(p0, 0x4), z0 = U32(p0, 0x8);
    u32 x1 = U32(p1, 0x0), y1 = U32(p1, 0x4), z1 = U32(p1, 0x8);
    static const u8 vx[10] = {0, 1, 1, 0, 0, 0, 1, 1, 0, 0};
    static const u8 vy[10] = {0, 0, 1, 1, 0, 0, 0, 1, 1, 0};
    static const u8 vz[10] = {0, 0, 0, 0, 0, 1, 1, 1, 1, 1};
    u32 c2;
    s32 i, j;

    (void)a;
    for (i = 0; i < 10; i++) {
        v[i * 3 + 0].v = vx[i] ? x1 : x0;
        v[i * 3 + 1].v = vy[i] ? y1 : y0;
        v[i * 3 + 2].v = vz[i] ? z1 : z0;
    }
    for (i = 0; i < 10; i++) PSMTXMultVec(m, (const void*)&v[i * 3], (void*)&v[i * 3]);
    fn_8007EF7C((void*)v, GP_RAW(void, color), 10, 6, 0x317);
    fn_8007F378((void*)&v[3], (void*)&v[18], color, color, 6, 0x317);
    fn_8007F378((void*)&v[6], (void*)&v[21], color, color, 6, 0x317);
    fn_8007F378((void*)&v[9], (void*)&v[24], color, color, 6, 0x317);
    c2 = (color & ~0xFFu) | ((color >> 2) & 0x3F);
    while (faces & 0x003F0000) {
        for (i = 0; !(faces & bit[i]); i++) {}
        faces &= ~bit[i];
        for (j = 0; j < 4; j++) {
            q[j * 3 + 0].v = v[face[i][j] * 3 + 0].v;
            q[j * 3 + 1].v = v[face[i][j] * 3 + 1].v;
            q[j * 3 + 2].v = v[face[i][j] * 3 + 2].v;
        }
        fn_8007E478((void*)q, GP_RAW(void, c2), NULL, 0, 0, 4, 0, 0, 0x317);
    }
}

/* ejes de la matriz m desde su traslación o: las columnas x, y, z (fn_80088248) por s (PSQUATScale, que es PSVECScale)
 * más o, como segmentos rojo, verde y azul (alfa 0xFF en o y 0 en la punta) */
void fn_8007C2C8(s32 a, f32* m, f32 s) {
    gu32 o[3];    /* sp+0x2C */
    gf32 ax[3];   /* sp+0x20 */
    gf32 ay[3];   /* sp+0x14 */
    gf32 az[3];   /* sp+0x8 */

    (void)a;
    o[0].v = U32(m, 0xC);
    o[1].v = U32(m, 0x1C);
    o[2].v = U32(m, 0x2C);
    fn_80088248(m, 0x78, (f32*)(void*)ax);
    fn_80088248(m, 0x79, (f32*)(void*)ay);
    fn_80088248(m, 0x7A, (f32*)(void*)az);
    PSQUATScale((const void*)ax, (void*)ax, s);
    PSQUATScale((const void*)ay, (void*)ay, s);
    PSQUATScale((const void*)az, (void*)az, s);
    PSVECAdd((const void*)ax, (const void*)o, (void*)ax);
    PSVECAdd((const void*)ay, (const void*)o, (void*)ay);
    PSVECAdd((const void*)az, (const void*)o, (void*)az);
    fn_8007F378((void*)o, (void*)ax, 0xFF0000FF, 0xFF000000, 6, 0x17);
    fn_8007F378((void*)o, (void*)ay, 0x00FF00FF, 0x00FF0000, 6, 0x17);
    fn_8007F378((void*)o, (void*)az, 0x0000FFFF, 0x0000FF00, 6, 0x17);
}

/* imagen 3D (tipo 3, 0x38 B): el asm de fn_8007ECD8 con tres floats distintos en +0x2C/+0x30/+0x34 (x, y, z). Los tipos
 * siguen a la declaración de su único llamador (fn_800E0AF8, code_800d9434.c): el 7.º argumento (uv) es una dirección de
 * consola, y no devuelve nada (el asm deja la primitiva en r3, pero nadie la lee). */
void fn_8007EA0C(u16 a, void* pos, void* scale, u32 color, s32 tex, u32 b, s32 uv, s32 flags, f32 x, f32 y, f32 z) {
    u8* o = (u8*)fn_8007F490(3);
    u32 k = (u32)flags & 0xFFFF;

    if (o == NULL) return;
    U32(o, 0x8) = U32(pos, 0x0);
    U32(o, 0xC) = U32(pos, 0x4);
    U32(o, 0x10) = U32(pos, 0x8);
    U32(o, 0x14) = U32(scale, 0x0);
    U32(o, 0x18) = U32(scale, 0x4);
    U32(o, 0x1C) = color;
    if ((flags & 0x200) && uv != 0) {
        u32 n = (k & 0x400) ? 1 : 4;
        u32 i;

        U32(o, 0x20) = GADDR(fn_8008515C((s32)(n << 3), 0));
        if (U32(o, 0x20) == 0) {
            o[6] = 0;
            return;
        }
        for (i = 0; i < n << 1; i++) {
            u32 w = U32(DP(u8, (u32)uv), i << 2);

            U32(DP(u8, U32(o, 0x20)), i << 2) = w;
        }
    } else {
        U32(o, 0x20) = 0;
    }
    U16(o, 0x24) = a;
    U16(o, 0x26) = (u16)tex;
    U32(o, 0x28) = b;
    F32(o, 0x2C) = x;
    F32(o, 0x30) = y;
    F32(o, 0x34) = z;
    U16(o, 0x4) = (u16)(k & ~0x100u);
    o[7] = (u8)((u32)tex >> 24);
    fn_8007F410(o);
}
#endif
