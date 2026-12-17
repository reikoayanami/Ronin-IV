/* RKO (01/10/26 07:50) — T5.46: sysdolphin/baselib/fog.c (0x801CA3FC-0x801CACB4, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): niebla de HSD (Fog y FogAdj: aplicar a GX, carga de descriptores, color, animación y clases). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXGetProjectionv();
void GXGetViewportv();
void GXInitFogAdjTable();
void GXSetFog();
void GXSetFogRangeAdj();
void HSD_AObjRemove();
void HSD_CObjGetCurrent();
void HSD_CObjGetFar();
void HSD_CObjGetNear();
void HSD_Panic();
void __assert();
void hsdInitClassInfo();
void hsdNew();
extern u8 jumptable_8021AB04[];
extern u8 lbl_8021AA68[];
extern u8 lbl_8021AAA8[];
extern u8 lbl_8021AAE4[];
extern u8 lbl_8021AB5C[];
extern u8 lbl_8021ACA0[];
extern u8 lbl_80276E80[6];
extern u8 lbl_80276E88[4];
extern u8 lbl_80276E8C[4];
extern u8 lbl_80276E90[4];
extern u8 lbl_80276E94[8];
extern const gf32 lbl_8027C208;
extern const gf32 lbl_8027C20C;
extern const gf32 lbl_8027C210;
extern const gf32 lbl_8027C214;
extern const gf32 lbl_8027C218;
extern const gf64 lbl_8027C220;
extern const gf32 lbl_8027C228;
extern u8 lbl_8027C568[8];
void memcpy();
void memset();
void HSD_FogSet();
void HSD_FogLoadDesc();
void HSD_FogInit();
void HSD_FogGetColor();
void HSD_FogAdjLoadDesc();
void HSD_FogAdjInit();
void HSD_FogAdjGetFlags();
void FogUpdateFunc();
void FogRelease();
void FogInfoInit();
void FogAdjInfoInit();

asm void HSD_FogSet() {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    stw r0, 0xe4(r1)
    stfd f31, 0xd0(r1)
    psq_st f31, 0xd8(r1), 0, 0
    stw r31, 0xcc(r1)
    stw r30, 0xc8(r1)
    stw r29, 0xc4(r1)
    stw r28, 0xc0(r1)
    mr. r28, r3
    bne lbl_801CA450
    lfs f1, lbl_8027C208(r2)
    addi r4, r1, 0xc
    lwz r0, lbl_8027C568(r2)
    li r3, 0x0
    fmr f2, f1
    fmr f3, f1
    stw r0, 0xc(r1)
    fmr f4, f1
    bl GXSetFog
    b lbl_801CA690
lbl_801CA450:
    bl HSD_CObjGetCurrent
    mr. r30, r3
    bne lbl_801CA470
    lis r4, lbl_8021AAE4@ha
    la r3, lbl_80276E80(r13)
    addi r5, r4, lbl_8021AAE4@l
    li r4, 0x58
    bl HSD_Panic
lbl_801CA470:
    lwz r0, 0x18(r28)
    mr r3, r30
    stw r0, 0x8(r1)
    bl HSD_CObjGetFar
    fmr f31, f1
    mr r3, r30
    bl HSD_CObjGetNear
    fmr f3, f1
    lwz r3, 0x8(r28)
    fmr f4, f31
    lfs f1, 0x10(r28)
    lfs f2, 0x14(r28)
    addi r4, r1, 0x8
    bl GXSetFog
    cmplwi r28, 0x0
    beq lbl_801CA4B8
    lwz r30, 0xc(r28)
    b lbl_801CA4BC
lbl_801CA4B8:
    li r30, 0x0
lbl_801CA4BC:
    mr r3, r30
    bl HSD_FogAdjGetFlags
    cmplwi r30, 0x0
    mr r31, r3
    beq lbl_801CA680
    clrlwi. r0, r31, 29
    beq lbl_801CA680
    addi r3, r1, 0x2c
    bl GXGetViewportv
    clrlwi. r0, r31, 31
    beq lbl_801CA544
    cmplwi r30, 0x0
    lfs f4, 0x2c(r1)
    lfs f3, 0x34(r1)
    beq lbl_801CA500
    lha r3, 0xc(r30)
    b lbl_801CA504
lbl_801CA500:
    li r3, -0x1
lbl_801CA504:
    addi r3, r3, 0x140
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x98(r1)
    lfd f2, lbl_8027C220(r2)
    stw r3, 0x9c(r1)
    lfs f0, lbl_8027C20C(r2)
    lfd f1, 0x98(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fdivs f0, f1, f0
    fadds f0, f4, f0
    fctiwz f0, f0
    stfd f0, 0xa0(r1)
    lwz r29, 0xa4(r1)
    b lbl_801CA560
lbl_801CA544:
    lfs f2, 0x34(r1)
    lfs f1, lbl_8027C210(r2)
    lfs f0, 0x2c(r1)
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0xa8(r1)
    lwz r29, 0xac(r1)
lbl_801CA560:
    rlwinm. r0, r31, 0, 30, 30
    beq lbl_801CA580
    cmplwi r30, 0x0
    beq lbl_801CA578
    lhz r28, 0xe(r30)
    b lbl_801CA590
lbl_801CA578:
    li r28, -0x1
    b lbl_801CA590
lbl_801CA580:
    lfs f0, 0x34(r1)
    fctiwz f0, f0
    stfd f0, 0xb0(r1)
    lwz r28, 0xb4(r1)
lbl_801CA590:
    rlwinm. r0, r31, 0, 29, 29
    beq lbl_801CA5B0
    cmplwi r30, 0x0
    beq lbl_801CA5A8
    addi r30, r30, 0x10
    b lbl_801CA65C
lbl_801CA5A8:
    li r30, 0x0
    b lbl_801CA65C
lbl_801CA5B0:
    addi r30, r1, 0x58
    li r4, 0x0
    mr r3, r30
    li r5, 0x40
    bl memset
    addi r3, r1, 0x10
    bl GXGetProjectionv
    lfs f0, 0x10(r1)
    fctiwz f0, f0
    stfd f0, 0xb0(r1)
    lwz r0, 0xb4(r1)
    cmpwi r0, 0x0
    beq lbl_801CA5E8
    b lbl_801CA624
lbl_801CA5E8:
    lfs f6, 0x14(r1)
    lfs f5, 0x18(r1)
    lfs f4, 0x1c(r1)
    lfs f3, 0x20(r1)
    lfs f2, 0x24(r1)
    lfs f1, 0x28(r1)
    lfs f0, lbl_8027C214(r2)
    stfs f6, 0x58(r1)
    stfs f5, 0x60(r1)
    stfs f4, 0x6c(r1)
    stfs f3, 0x70(r1)
    stfs f2, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x90(r1)
    b lbl_801CA65C
lbl_801CA624:
    lfs f6, 0x14(r1)
    lfs f5, 0x18(r1)
    lfs f4, 0x1c(r1)
    lfs f3, 0x20(r1)
    lfs f2, 0x24(r1)
    lfs f1, 0x28(r1)
    lfs f0, lbl_8027C218(r2)
    stfs f6, 0x58(r1)
    stfs f5, 0x64(r1)
    stfs f4, 0x6c(r1)
    stfs f3, 0x74(r1)
    stfs f2, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x94(r1)
lbl_801CA65C:
    mr r5, r30
    addi r3, r1, 0x44
    clrlwi r4, r28, 16
    bl GXInitFogAdjTable
    clrlwi r4, r29, 16
    addi r5, r1, 0x44
    li r3, 0x1
    bl GXSetFogRangeAdj
    b lbl_801CA690
lbl_801CA680:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl GXSetFogRangeAdj
lbl_801CA690:
    psq_l f31, 0xd8(r1), 0, 0
    lwz r0, 0xe4(r1)
    lfd f31, 0xd0(r1)
    lwz r31, 0xcc(r1)
    lwz r30, 0xc8(r1)
    lwz r29, 0xc4(r1)
    lwz r28, 0xc0(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void HSD_FogLoadDesc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8021AA68@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    addi r3, r4, lbl_8021AA68@l
    bl hsdNew
    mr. r31, r3
    bne lbl_801CA6F4
    la r3, lbl_80276E80(r13)
    li r4, 0xa1
    la r5, lbl_80276E88(r13)
    bl __assert
lbl_801CA6F4:
    cmplwi r31, 0x0
    bne lbl_801CA70C
    la r3, lbl_80276E80(r13)
    li r4, 0xae
    la r5, lbl_80276E88(r13)
    bl __assert
lbl_801CA70C:
    mr r3, r31
    mr r4, r30
    bl HSD_FogInit
    lwz r3, 0x4(r30)
    cmplwi r3, 0x0
    beq lbl_801CA72C
    bl HSD_FogAdjLoadDesc
    stw r3, 0xc(r31)
lbl_801CA72C:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_FogInit() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr. r31, r3
    beq lbl_801CA7C0
    cmplwi r4, 0x0
    beq lbl_801CA78C
    lwz r0, 0x0(r4)
    stw r0, 0x8(r31)
    lfs f0, 0x8(r4)
    stfs f0, 0x10(r31)
    lfs f0, 0xc(r4)
    stfs f0, 0x14(r31)
    lwz r0, 0x10(r4)
    stw r0, 0x18(r31)
    b lbl_801CA7C0
lbl_801CA78C:
    addi r3, r1, 0x8
    bl GXGetViewportv
    li r3, 0x2
    li r0, 0xff
    stw r3, 0x8(r31)
    lfs f0, 0x18(r1)
    stfs f0, 0x10(r31)
    lfs f0, 0x1c(r1)
    stfs f0, 0x14(r31)
    stb r0, 0x18(r31)
    stb r0, 0x19(r31)
    stb r0, 0x1a(r31)
    stb r0, 0x1b(r31)
lbl_801CA7C0:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_FogGetColor() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x10(r1)
    beq lbl_801CA7EC
    lwz r0, 0x18(r3)
    stw r0, 0x8(r1)
    b lbl_801CA7F4
lbl_801CA7EC:
    lwz r0, lbl_80276E8C(r13)
    stw r0, 0x8(r1)
lbl_801CA7F4:
    lwz r3, 0x8(r1)
    addi r1, r1, 0x10
    blr
}

asm void HSD_FogAdjLoadDesc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8021AAA8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    addi r3, r4, lbl_8021AAA8@l
    bl hsdNew
    mr. r31, r3
    bne lbl_801CA83C
    la r3, lbl_80276E80(r13)
    li r4, 0xf9
    la r5, lbl_80276E90(r13)
    bl __assert
lbl_801CA83C:
    cmplwi r31, 0x0
    bne lbl_801CA854
    la r3, lbl_80276E80(r13)
    li r4, 0x109
    la r5, lbl_80276E90(r13)
    bl __assert
lbl_801CA854:
    mr r3, r31
    mr r4, r30
    bl HSD_FogAdjInit
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_FogAdjInit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr. r7, r3
    mr r6, r4
    stw r0, 0x14(r1)
    beq lbl_801CA8E8
    cmplwi r6, 0x0
    beq lbl_801CA8C8
    lwz r0, 0x0(r6)
    addi r3, r7, 0x10
    addi r4, r6, 0x8
    li r5, 0x40
    stw r0, 0x8(r7)
    lhz r0, 0x6(r6)
    sth r0, 0xe(r7)
    lhz r0, 0x4(r6)
    sth r0, 0xc(r7)
    bl memcpy
    b lbl_801CA8E8
lbl_801CA8C8:
    li r0, 0x0
    addi r3, r7, 0x10
    stw r0, 0x8(r7)
    li r4, 0x0
    li r5, 0x40
    sth r0, 0xe(r7)
    sth r0, 0xc(r7)
    bl memset
lbl_801CA8E8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_FogAdjGetFlags() {
    nofralloc
    cmplwi r3, 0x0
    beq lbl_801CA908
    lwz r3, 0x8(r3)
    blr
lbl_801CA908:
    li r3, 0x0
    blr
}

asm void FogUpdateFunc() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x10(r1)
    beq lbl_801CAB38
    cmplwi r4, 0x15
    bgt lbl_801CAB38
    lis r6, jumptable_8021AB04@ha
    slwi r0, r4, 2
    addi r4, r6, jumptable_8021AB04@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lfs f0, 0x0(r5)
    stfs f0, 0x10(r3)
    b lbl_801CAB38
    lfs f0, 0x0(r5)
    stfs f0, 0x14(r3)
    b lbl_801CAB38
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027C208(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801CA96C
    b lbl_801CA984
lbl_801CA96C:
    lfs f1, lbl_8027C218(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801CA980
    b lbl_801CA984
lbl_801CA980:
    fmr f1, f0
lbl_801CA984:
    lfs f0, lbl_8027C228(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x18(r3)
    b lbl_801CAB38
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027C208(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801CA9B8
    b lbl_801CA9D0
lbl_801CA9B8:
    lfs f1, lbl_8027C218(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801CA9CC
    b lbl_801CA9D0
lbl_801CA9CC:
    fmr f1, f0
lbl_801CA9D0:
    lfs f0, lbl_8027C228(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x19(r3)
    b lbl_801CAB38
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027C208(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801CAA04
    b lbl_801CAA1C
lbl_801CAA04:
    lfs f1, lbl_8027C218(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801CAA18
    b lbl_801CAA1C
lbl_801CAA18:
    fmr f1, f0
lbl_801CAA1C:
    lfs f0, lbl_8027C228(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x1a(r3)
    b lbl_801CAB38
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027C208(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801CAA50
    b lbl_801CAA68
lbl_801CAA50:
    lfs f1, lbl_8027C218(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801CAA64
    b lbl_801CAA68
lbl_801CAA64:
    fmr f1, f0
lbl_801CAA68:
    lfs f0, lbl_8027C228(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x1b(r3)
    b lbl_801CAB38
    lfs f0, 0x0(r5)
    cmplwi r3, 0x0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    beq lbl_801CAAA4
    lwz r3, 0xc(r3)
    b lbl_801CAAA8
lbl_801CAAA4:
    li r3, 0x0
lbl_801CAAA8:
    cmplwi r3, 0x0
    beq lbl_801CAB38
    cmpwi r0, -0x140
    bgt lbl_801CAAC4
    li r0, -0x140
    sth r0, 0xc(r3)
    b lbl_801CAB38
lbl_801CAAC4:
    cmpwi r0, 0x140
    blt lbl_801CAAD8
    li r0, 0x140
    sth r0, 0xc(r3)
    b lbl_801CAB38
lbl_801CAAD8:
    sth r0, 0xc(r3)
    b lbl_801CAB38
    lfs f0, 0x0(r5)
    cmplwi r3, 0x0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    beq lbl_801CAB00
    lwz r3, 0xc(r3)
    b lbl_801CAB04
lbl_801CAB00:
    li r3, 0x0
lbl_801CAB04:
    cmplwi r3, 0x0
    beq lbl_801CAB38
    cmpwi r0, 0x0
    bgt lbl_801CAB20
    li r0, 0x0
    sth r0, 0xe(r3)
    b lbl_801CAB38
lbl_801CAB20:
    cmpwi r0, 0x280
    blt lbl_801CAB34
    li r0, 0x280
    sth r0, 0xe(r3)
    b lbl_801CAB38
lbl_801CAB34:
    sth r0, 0xe(r3)
lbl_801CAB38:
    addi r1, r1, 0x10
    blr
}

asm void FogRelease() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r31, 0xc(r3)
    cmplwi r31, 0x0
    beq lbl_801CABD0
    lis r3, 0x1
    lhz r4, 0x4(r31)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801CAB88
    b lbl_801CAB98
lbl_801CAB88:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r31)
    srwi r0, r0, 5
lbl_801CAB98:
    cmpwi r0, 0x0
    beq lbl_801CABD0
    cmplwi r31, 0x0
    beq lbl_801CABD0
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801CABD0:
    lwz r3, 0x1c(r30)
    bl HSD_AObjRemove
    lis r4, lbl_8021AA68@ha
    mr r3, r30
    addi r4, r4, lbl_8021AA68@l
    lwz r4, 0x14(r4)
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void FogInfoInit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8021AA68@ha
    lis r4, lbl_8021ACA0@ha
    lis r5, lbl_8021AB5C@ha
    stw r0, 0x14(r1)
    la r6, lbl_80276E94(r13)
    addi r3, r3, lbl_8021AA68@l
    addi r4, r4, lbl_8021ACA0@l
    addi r5, r5, lbl_8021AB5C@l
    li r7, 0x40
    li r8, 0x20
    bl hsdInitClassInfo
    lis r5, FogRelease@ha
    lis r4, lbl_8021AA68@ha
    lis r3, FogUpdateFunc@ha
    addi r5, r5, FogRelease@l
    addi r4, r4, lbl_8021AA68@l
    addi r0, r3, FogUpdateFunc@l
    stw r5, 0x30(r4)
    stw r0, 0x3c(r4)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void FogAdjInfoInit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8021AA68@ha
    lis r3, lbl_8021ACA0@ha
    addi r6, r4, lbl_8021AA68@l
    stw r0, 0x14(r1)
    addi r4, r3, lbl_8021ACA0@l
    li r7, 0x3c
    li r8, 0x54
    addi r3, r6, 0x40
    addi r5, r6, 0xf4
    addi r6, r6, 0x10c
    bl hsdInitClassInfo
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (01/10/26 08:34) — T5.46: C del port de la niebla de HSD: clases hsdFog (lbl_8021AA68, objeto 0x20) y hsdFogAdj
 * (lbl_8021AAA8, objeto 0x54), carga desde descriptor, color, animación (FogUpdateFunc) y HSD_FogSet, que programa
 * GXSetFog con near/far de la cámara actual y, si la FogAdj lo pide, la tabla de ajuste por distancia (centro y ancho
 * desde el viewport o la FogAdj; matriz de proyección de GX o la propia). GX* son stubs UNIMPL (render en F7). */
#include "sysdolphin/jobj.h"       /* HSD_Obj, HSD_ObjInfo, HSD_ClassInfo */
#include "sysdolphin/initialize.h" /* GXColor */
#include "guest/ppcfp.h"

#pragma GCC diagnostic ignored "-Wscalar-storage-order"

typedef struct DISC_STRUCT HSD_FogAdj {
    HSD_Obj object;      /* 0x00 */
    u32 flags;           /* 0x08 1 = centro propio, 2 = ancho propio, 4 = matriz propia */
    s16 center;          /* 0x0C */
    u16 width;           /* 0x0E */
    f32 mtx[4][4];       /* 0x10 */
} HSD_FogAdj;
GMEM_ASSERT_SIZE(HSD_FogAdj, 0x50);

typedef struct DISC_STRUCT HSD_Fog {
    HSD_Obj object;                /* 0x00 */
    u32 type;                      /* 0x08 GXFogType */
    DISC_PTR(HSD_FogAdj) fog_adj;  /* 0x0C */
    f32 start;                     /* 0x10 */
    f32 end;                       /* 0x14 */
    GXColor color;                 /* 0x18 */
    DISC_PTR(void) aobj;           /* 0x1C */
} HSD_Fog;
GMEM_ASSERT_SIZE(HSD_Fog, 0x20);

typedef struct DISC_STRUCT HSD_FogDesc {
    u32 type;                      /* 0x00 */
    DISC_PTR(void) fogadjdesc;     /* 0x04 */
    f32 start;                     /* 0x08 */
    f32 end;                       /* 0x0C */
    GXColor color;                 /* 0x10 */
} HSD_FogDesc;

typedef struct DISC_STRUCT HSD_FogAdjDesc {
    u32 flags;                     /* 0x00 */
    u16 center;                    /* 0x04 */
    u16 width;                     /* 0x06 */
    f32 mtx[4][4];                 /* 0x08 */
} HSD_FogAdjDesc;

typedef struct DISC_STRUCT HSD_FogInfo {
    HSD_ClassInfo parent;          /* 0x00 */
    gmem_u32 update;               /* 0x3C FogUpdateFunc */
} HSD_FogInfo;
GMEM_ASSERT_SIZE(HSD_FogInfo, 0x40);

extern HSD_FogInfo lbl_8021AA68;    /* hsdFog */
extern HSD_ClassInfo lbl_8021AAA8;  /* hsdFogAdj (= lbl_8021AA68 + 0x40) */
extern HSD_ClassInfo lbl_8021ACA0;  /* hsdObj */
extern char lbl_8021AB5C[];         /* "sysdolphin_base_library" (= lbl_8021AA68 + 0xF4) */
extern char lbl_8021AAE4[];         /* "You must specify CObj first.\n" */
extern char lbl_80276E80[];         /* "fog.c" */
extern char lbl_80276E88[];         /* "fog" */
extern gu32 lbl_80276E8C;           /* color por defecto (0) */
extern char lbl_80276E90[];         /* "adj" */
extern char lbl_80276E94[];         /* "hsd_fog" */
extern gu32 lbl_8027C568;           /* color de la niebla apagada (.sbss2) */
extern const gf32 lbl_8027C208;     /* 0 */
extern const gf32 lbl_8027C20C;     /* 640 */
extern const gf32 lbl_8027C210;     /* 0.5 */
extern const gf32 lbl_8027C214;     /* -1 */
extern const gf32 lbl_8027C218;     /* 1 */
extern const gf32 lbl_8027C228;     /* 255 */

void __assert(char* file, int line, char* cond);
void HSD_Panic(char* file, int line, char* msg);
void* HSD_CObjGetCurrent(void);
f32 HSD_CObjGetNear(void* cobj); /* cobj.c: HSD_CObj* (tipo local de cobj.c) */
f32 HSD_CObjGetFar(void* cobj);
void GXSetFog(u32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void GXGetViewportv(void* vp);
void GXGetProjectionv(void* p);
void GXInitFogAdjTable(void* table, u16 width, const void* projmtx);
void GXSetFogRangeAdj(u8 enable, u16 center, void* table);

HSD_FogAdj* HSD_FogAdjLoadDesc(HSD_FogAdjDesc* desc);
void HSD_FogInit(HSD_Fog* fog, HSD_FogDesc* desc);
void HSD_FogAdjInit(HSD_FogAdj* adj, HSD_FogAdjDesc* desc);
u32 HSD_FogAdjGetFlags(HSD_FogAdj* adj);
void FogUpdateFunc(void* obj, u32 type, void* val);
void FogRelease(void* obj);

/* aplicar la niebla a GX (NULL = apagada) */
void HSD_FogSet(HSD_Fog* fog) {
    void* cobj;
    GXColor color;
    f32 far_, near_;
    HSD_FogAdj* adj;
    u32 flags;

    if (fog == NULL) {
        GXColor off;

        *(gu32*)&off = lbl_8027C568;
        GXSetFog(0, lbl_8027C208.v, lbl_8027C208.v, lbl_8027C208.v, lbl_8027C208.v, off);
        return;
    }
    cobj = HSD_CObjGetCurrent();
    if (cobj == NULL) HSD_Panic(lbl_80276E80, 0x58, lbl_8021AAE4);
    color = fog->color;
    far_ = HSD_CObjGetFar(cobj);
    near_ = HSD_CObjGetNear(cobj);
    GXSetFog(fog->type, fog->start, fog->end, near_, far_, color);
    adj = fog != NULL ? DP(HSD_FogAdj, fog->fog_adj) : NULL;
    flags = HSD_FogAdjGetFlags(adj);
    if (adj != NULL && (flags & 7)) {
        gf32 vp[6], proj[7], mtx[4][4];
        u16 table[10];
        void* m;
        s32 center, width;

        /* a cero antes de GXGetViewportv/GXGetProjectionv: mientras sean stubs UNIMPL en el port no escriben nada */
        memset(vp, 0, sizeof(vp));
        memset(proj, 0, sizeof(proj));
        GXGetViewportv((void*)vp);
        if (flags & 1) {
            s32 c = (adj != NULL ? adj->center : -1) + 320;
            f32 x = PPC_FMULS(vp[2].v, (f32)c);

            x = x / lbl_8027C20C.v;
            center = PPC_FCTIWZ(vp[0].v + x);
        } else {
            center = PPC_FCTIWZ(PPC_FMADDS(vp[2].v, lbl_8027C210.v, vp[0].v));
        }
        if (flags & 2) width = adj != NULL ? adj->width : -1;
        else width = PPC_FCTIWZ(vp[2].v);
        if (flags & 4) {
            m = adj != NULL ? (void*)adj->mtx : NULL;
        } else {
            memset(mtx, 0, 0x40);
            GXGetProjectionv((void*)proj);
            if (PPC_FCTIWZ(proj[0].v) == 0) { /* perspectiva */
                mtx[0][0].v = proj[1].v;
                mtx[0][2].v = proj[2].v;
                mtx[1][1].v = proj[3].v;
                mtx[1][2].v = proj[4].v;
                mtx[2][2].v = proj[5].v;
                mtx[2][3].v = proj[6].v;
                mtx[3][2].v = lbl_8027C214.v;
            } else {                          /* ortográfica */
                mtx[0][0].v = proj[1].v;
                mtx[0][3].v = proj[2].v;
                mtx[1][1].v = proj[3].v;
                mtx[1][3].v = proj[4].v;
                mtx[2][2].v = proj[5].v;
                mtx[2][3].v = proj[6].v;
                mtx[3][3].v = lbl_8027C218.v;
            }
            m = (void*)mtx;
        }
        GXInitFogAdjTable((void*)table, (u16)width, m);
        GXSetFogRangeAdj(1, (u16)center, (void*)table);
    } else {
        GXSetFogRangeAdj(0, 0, NULL);
    }
}

HSD_Fog* HSD_FogLoadDesc(HSD_FogDesc* desc) {
    HSD_Fog* fog = (HSD_Fog*)hsdNew(&lbl_8021AA68.parent);

    if (fog == NULL) __assert(lbl_80276E80, 0xA1, lbl_80276E88);
    if (fog == NULL) __assert(lbl_80276E80, 0xAE, lbl_80276E88);
    HSD_FogInit(fog, desc);
    if (desc->fogadjdesc != 0) DP_SET(fog->fog_adj, HSD_FogAdjLoadDesc(DP(HSD_FogAdjDesc, desc->fogadjdesc)));
    return fog;
}

/* desde el descriptor o, sin él, exponencial (2) entre near y far del viewport y blanca */
void HSD_FogInit(HSD_Fog* fog, HSD_FogDesc* desc) {
    if (fog == NULL) return;
    if (desc != NULL) {
        fog->type = desc->type;
        fog->start = desc->start;
        fog->end = desc->end;
        *(gu32*)&fog->color = *(gu32*)&desc->color;
    } else {
        gf32 vp[6];

        memset(vp, 0, sizeof(vp)); /* GXGetViewportv sigue como stub UNIMPL en el port */
        GXGetViewportv((void*)vp);
        fog->type = 2;
        fog->start = vp[4].v;
        fog->end = vp[5].v;
        fog->color.r = 0xFF;
        fog->color.g = 0xFF;
        fog->color.b = 0xFF;
        fog->color.a = 0xFF;
    }
}

/* GXColor por valor en r3 (0xRRGGBBAA); con NULL, el color por defecto */
u32 HSD_FogGetColor(HSD_Fog* fog) {
    if (fog != NULL) return ((gu32*)&fog->color)->v;
    return lbl_80276E8C.v;
}

HSD_FogAdj* HSD_FogAdjLoadDesc(HSD_FogAdjDesc* desc) {
    HSD_FogAdj* adj = (HSD_FogAdj*)hsdNew(&lbl_8021AAA8);

    if (adj == NULL) __assert(lbl_80276E80, 0xF9, lbl_80276E90);
    if (adj == NULL) __assert(lbl_80276E80, 0x109, lbl_80276E90);
    HSD_FogAdjInit(adj, desc);
    return adj;
}

void HSD_FogAdjInit(HSD_FogAdj* adj, HSD_FogAdjDesc* desc) {
    if (adj == NULL) return;
    if (desc != NULL) {
        adj->flags = desc->flags;
        adj->width = desc->width;
        adj->center = (s16)desc->center;
        memcpy(adj->mtx, desc->mtx, 0x40);
    } else {
        adj->flags = 0;
        adj->width = 0;
        adj->center = 0;
        memset(adj->mtx, 0, 0x40);
    }
}

u32 HSD_FogAdjGetFlags(HSD_FogAdj* adj) {
    if (adj != NULL) return adj->flags;
    return 0;
}

/* canal de color de la animación: [0, 1] → byte (fctiwz de 255·c; NaN → 0) */
static u8 fog_color_byte(f32 v) {
    f32 c;

    if (v <= lbl_8027C208.v) c = lbl_8027C208.v;
    else if (v >= lbl_8027C218.v) c = lbl_8027C218.v;
    else c = v;
    return (u8)PPC_FCTIWZ(PPC_FMULS(lbl_8027C228.v, c));
}

/* animación de la niebla: 1 inicio, 2 fin, 5-8 color RGBA, 20 centro de la FogAdj ([-320, 320]), 21 su ancho ([0, 640]) */
void FogUpdateFunc(void* obj, u32 type, void* val) {
    HSD_Fog* fog = (HSD_Fog*)obj;
    f32 v;
    s32 i;
    HSD_FogAdj* adj;

    if (fog == NULL) return;
    switch (type) {
    case 1:
        fog->start = ((gf32*)val)->v;
        break;
    case 2:
        fog->end = ((gf32*)val)->v;
        break;
    case 5:
        v = ((gf32*)val)->v;
        fog->color.r = fog_color_byte(v);
        break;
    case 6:
        v = ((gf32*)val)->v;
        fog->color.g = fog_color_byte(v);
        break;
    case 7:
        v = ((gf32*)val)->v;
        fog->color.b = fog_color_byte(v);
        break;
    case 8:
        v = ((gf32*)val)->v;
        fog->color.a = fog_color_byte(v);
        break;
    case 20:
        i = PPC_FCTIWZ(((gf32*)val)->v);
        adj = fog != NULL ? DP(HSD_FogAdj, fog->fog_adj) : NULL;
        if (adj == NULL) break;
        if (i <= -320) adj->center = -320;
        else if (i >= 320) adj->center = 320;
        else adj->center = (s16)i;
        break;
    case 21:
        i = PPC_FCTIWZ(((gf32*)val)->v);
        adj = fog != NULL ? DP(HSD_FogAdj, fog->fog_adj) : NULL;
        if (adj == NULL) break;
        if (i <= 0) adj->width = 0;
        else if (i >= 640) adj->width = 640;
        else adj->width = (u16)i;
        break;
    default:
        break;
    }
}

/* inline de object.h: soltar una referencia (0xFFFF = sin cuenta: cuenta como la última); a cero, release + destroy */
static void fog_obj_unref(void* p) {
    HSD_Obj* o = (HSD_Obj*)p;
    u16 rc;
    s32 dead;

    if (o == NULL) return;
    rc = o->ref_count;
    if (rc == HSD_OBJ_NOREF) {
        dead = 1;
    } else {
        o->ref_count = (u16)(rc - 1);
        dead = rc == 0;
    }
    if (dead && o != NULL) {
        GFNCALL(void (*)(void*), DP(HSD_ClassInfo, o->class_info)->release)(o);
        GFNCALL(void (*)(void*), DP(HSD_ClassInfo, o->class_info)->destroy)(o);
    }
}

void FogRelease(void* obj) {
    HSD_Fog* fog = (HSD_Fog*)obj;

    fog_obj_unref(DP(void, fog->fog_adj));
    HSD_AObjRemove(DP(void, fog->aobj));
    GFNCALL(void (*)(void*), DP(HSD_ClassInfo, lbl_8021AA68.parent.parent)->release)(fog);
}

void FogInfoInit(void) {
    hsdInitClassInfo(&lbl_8021AA68.parent, &lbl_8021ACA0, lbl_8021AB5C, lbl_80276E94, sizeof(HSD_FogInfo),
                     sizeof(HSD_Fog));
    lbl_8021AA68.parent.release = GFNU(FogRelease);
    lbl_8021AA68.update = GFNU(FogUpdateFunc);
}

void FogAdjInfoInit(void) {
    hsdInitClassInfo(&lbl_8021AAA8, &lbl_8021ACA0, GP_RAW(char, GA_RAW(&lbl_8021AA68) + 0xF4),
                     GP_RAW(char, GA_RAW(&lbl_8021AA68) + 0x10C), 0x3C, 0x54);
}
#endif
