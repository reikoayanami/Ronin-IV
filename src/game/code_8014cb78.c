/* RKO (09/10/26 22:08) — T5.58: game/code_8014cb78.c (0x8014CB78-0x8014FDF0, G4NJDA; tramo del hueco entre code_8010a6ac.c y PPCArch.c con dos efectos de personaje enteros: dibujo, tarea, liberador y creador; sin parches de SCON4 en el tramo; decomp propio desde el asm de GNT4): fn_8014E818 (con su tarea fn_8014E17C, su dibujo fn_8014DC18 y su liberador fn_8014E7D0) y fn_8014FCA0 (con su liberador call_zz_80014968_5), 16 funciones. En el DOL, su asm original; en el port, C de lo que se alcanza. */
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
void HSD_StateInvalidate();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXMultVecSR();
void PSVECDistance();
void PSVECMag();
void TskFree();
void TskReciveMsg();
void fn_80014F24();
void fn_80085B2C();
void fn_800E592C();
void fn_80147F94();
void fn_80148418();
void fn_80148434();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
extern u8 lbl_8022342C[];
extern u8 lbl_8027703C[4];
extern u8 lbl_80277334[4];
extern u8 lbl_80277368[4];
extern u8 lbl_8027737C[4];
extern const gf32 lbl_8027B190;
extern const gf64 lbl_8027B198;
extern const gf64 lbl_8027B1A0;
extern const gf32 lbl_8027B1A8;
extern const gf32 lbl_8027B1AC;
extern const gf32 lbl_8027B1B0;
extern const gf32 lbl_8027B1B4;
extern const gf32 lbl_8027B1B8;
extern const gf32 lbl_8027B1BC;
extern const gf32 lbl_8027B1C0;
extern const gf32 lbl_8027B1C4;
extern const gf32 lbl_8027B1C8;
extern const gf64 lbl_8027B1D0;
extern const gf64 lbl_8027B1D8;
extern const gf32 lbl_8027B1E0;
extern const gf32 lbl_8027B1E4;
extern const gf32 lbl_8027B1E8;
extern const gf32 lbl_8027B1EC;
extern const gf64 lbl_8027B1F0;
void memset();
void fn_8014CB78();
void fn_8014CF80();
void fn_8014D41C();
void fn_8014DC18();
void fn_8014DF4C();
void fn_8014E17C();
void fn_8014E7D0();
void fn_8014E818();
void fn_8014E9E8();
void fn_8014EC4C();
void fn_8014F010();
void fn_8014F2D4();
void fn_8014F6F8();
void fn_8014F880();
void call_zz_80014968_5();
void fn_8014FCA0();

asm void fn_8014CB78() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r23, 0x5c(r1)
    mr r23, r3
    lha r0, 0x38(r3)
    lha r4, 0x36(r3)
    cmpw r0, r4
    bne lbl_8014CBB4
    lha r3, 0x3a(r23)
    addi r3, r3, 0x1
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r25, r0, r3
    b lbl_8014CBB8
lbl_8014CBB4:
    li r25, 0x1
lbl_8014CBB8:
    lha r3, 0x3e(r23)
    lwz r29, 0x14(r23)
    cmpwi r3, 0x0
    mr r4, r29
    ble lbl_8014CC10
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_8014CC04
lbl_8014CBD8:
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    bdnz lbl_8014CBD8
    andi. r3, r3, 0x7
    beq lbl_8014CC10
lbl_8014CC04:
    mtctr r3
lbl_8014CC08:
    lwz r4, 0x8(r4)
    bdnz lbl_8014CC08
lbl_8014CC10:
    lwz r26, 0x0(r4)
    li r30, 0x0
    lis r31, 0xcc01
    b lbl_8014CF5C
lbl_8014CC20:
    lwz r5, 0x8(r29)
    mr r24, r25
    lha r0, 0x38(r23)
    li r3, 0x98
    lwz r27, 0x0(r5)
    li r4, 0x0
    lwz r28, 0x0(r29)
    rlwinm r5, r0, 1, 16, 30
    bl GXBegin
    li r4, 0x0
    b lbl_8014CF48
lbl_8014CC4C:
    lwz r0, 0x0(r23)
    rlwinm. r5, r0, 0, 5, 5
    beq lbl_8014CD00
    srwi r5, r3, 31
    add r5, r5, r3
    srawi r5, r5, 1
    cmpw r4, r5
    bge lbl_8014CCA8
    subi r5, r5, 0x1
    lis r6, 0x4330
    xoris r7, r4, 0x8000
    stw r6, 0x20(r1)
    xoris r5, r5, 0x8000
    lfd f2, lbl_8027B198(r2)
    stw r7, 0x24(r1)
    lfd f0, 0x20(r1)
    stw r5, 0x2c(r1)
    fsubs f1, f0, f2
    stw r6, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f2, f1, f0
    b lbl_8014CCEC
lbl_8014CCA8:
    subf r7, r5, r4
    subi r5, r5, 0x1
    lis r6, 0x4330
    lfd f2, lbl_8027B198(r2)
    xoris r7, r7, 0x8000
    xoris r5, r5, 0x8000
    stw r7, 0x34(r1)
    lfs f3, lbl_8027B190(r2)
    stw r6, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r5, 0x3c(r1)
    fsubs f1, f0, f2
    stw r6, 0x38(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsubs f2, f3, f0
lbl_8014CCEC:
    lfs f1, lbl_8027B190(r2)
    lfs f0, 0x54(r23)
    fsubs f0, f1, f0
    fmadds f0, f2, f0, f1
    b lbl_8014CD4C
lbl_8014CD00:
    subi r5, r3, 0x1
    lis r6, 0x4330
    xoris r7, r4, 0x8000
    stw r6, 0x38(r1)
    xoris r5, r5, 0x8000
    lfd f3, lbl_8027B198(r2)
    stw r7, 0x3c(r1)
    lfs f4, lbl_8027B190(r2)
    lfd f0, 0x38(r1)
    stw r5, 0x34(r1)
    fsubs f2, f0, f3
    lfs f0, 0x54(r23)
    stw r6, 0x30(r1)
    fsubs f1, f4, f0
    lfd f0, 0x30(r1)
    fsubs f0, f0, f3
    fdivs f0, f2, f0
    fsubs f0, f4, f0
    fmuls f0, f0, f1
lbl_8014CD4C:
    rlwinm. r5, r0, 0, 13, 13
    beq lbl_8014CDE8
    subi r5, r3, 0x1
    lis r8, 0x4330
    xoris r7, r4, 0x8000
    lbz r9, 0x33b(r28)
    xoris r6, r5, 0x8000
    stw r7, 0x34(r1)
    lbz r5, 0x33b(r27)
    stw r8, 0x30(r1)
    lfd f3, lbl_8027B198(r2)
    lfd f1, 0x30(r1)
    stw r6, 0x2c(r1)
    fsubs f2, f1, f3
    lfd f4, lbl_8027B1A0(r2)
    stw r8, 0x28(r1)
    lfs f5, 0x4c(r23)
    lfd f1, 0x28(r1)
    stw r9, 0x3c(r1)
    fsubs f1, f1, f3
    stw r8, 0x38(r1)
    fdivs f3, f2, f1
    lfd f2, 0x38(r1)
    stw r5, 0x44(r1)
    stw r8, 0x40(r1)
    lfd f1, 0x40(r1)
    fsubs f2, f2, f4
    fsubs f1, f1, f4
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f2, f5, f2
    fmuls f1, f5, f1
    fctiwz f2, f2
    fctiwz f1, f1
    stfd f2, 0x20(r1)
    stfd f1, 0x48(r1)
    lwz r8, 0x24(r1)
    lwz r9, 0x4c(r1)
    b lbl_8014CE3C
lbl_8014CDE8:
    lbz r7, 0x33b(r28)
    lis r6, 0x4330
    lbz r5, 0x33b(r27)
    stw r7, 0x4c(r1)
    lfd f3, lbl_8027B1A0(r2)
    stw r6, 0x48(r1)
    lfs f4, 0x4c(r23)
    lfd f1, 0x48(r1)
    stw r5, 0x3c(r1)
    fsubs f2, f1, f3
    stw r6, 0x38(r1)
    lfd f1, 0x38(r1)
    fmuls f2, f2, f4
    fsubs f1, f1, f3
    fctiwz f2, f2
    fmuls f1, f1, f4
    stfd f2, 0x40(r1)
    fctiwz f1, f1
    lwz r8, 0x44(r1)
    stfd f1, 0x30(r1)
    lwz r9, 0x34(r1)
lbl_8014CE3C:
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_8014CE58
    subi r0, r3, 0x1
    cmpw r4, r0
    blt lbl_8014CE58
    li r9, 0x0
    li r8, 0x0
lbl_8014CE58:
    mulli r3, r24, 0xc
    addi r5, r24, 0x1
    addi r4, r4, 0x1
    addi r6, r3, 0x34
    add r6, r28, r6
    addi r7, r3, 0x34
    add r7, r26, r7
    lfs f4, 0x0(r6)
    lfs f3, 0x0(r7)
    addi r3, r3, 0x34
    lfs f6, 0x4(r6)
    add r3, r27, r3
    fsubs f1, f3, f4
    lfs f7, 0x4(r7)
    lfs f9, 0x8(r6)
    fsubs f2, f7, f6
    lfs f5, 0x8(r7)
    fmadds f8, f0, f1, f4
    fsubs f1, f5, f9
    lfs f10, 0x0(r3)
    fmadds f6, f0, f2, f6
    lfs f11, 0x4(r3)
    fsubs f3, f3, f10
    lfs f12, 0x8(r3)
    fmadds f4, f0, f1, f9
    stfs f8, 0x14(r1)
    fsubs f2, f7, f11
    stfs f8, -0x8000(r31)
    fmadds f3, f0, f3, f10
    fsubs f1, f5, f12
    stfs f6, -0x8000(r31)
    fmadds f2, f0, f2, f11
    stfs f4, -0x8000(r31)
    fmadds f0, f0, f1, f12
    lbz r6, 0x33a(r28)
    lbz r3, 0x339(r28)
    lbz r0, 0x338(r28)
    stfs f6, 0x18(r1)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r8, -0x8000(r31)
    stfs f3, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f0, -0x8000(r31)
    lbz r6, 0x33a(r27)
    lbz r3, 0x339(r27)
    lbz r0, 0x338(r27)
    stfs f4, 0x1c(r1)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r9, -0x8000(r31)
    lha r3, 0x36(r23)
    stfs f3, 0x8(r1)
    divw r0, r5, r3
    stfs f2, 0xc(r1)
    stfs f0, 0x10(r1)
    mullw r0, r0, r3
    subf r24, r0, r5
lbl_8014CF48:
    lha r3, 0x38(r23)
    cmpw r4, r3
    blt lbl_8014CC4C
    lwz r29, 0x8(r29)
    addi r30, r30, 0x1
lbl_8014CF5C:
    lha r3, 0x34(r23)
    subi r0, r3, 0x1
    cmpw r30, r0
    blt lbl_8014CC20
    lmw r23, 0x5c(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8014CF80() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stmw r22, 0x58(r1)
    mr r22, r3
    lha r0, 0x38(r3)
    lha r4, 0x36(r3)
    cmpw r0, r4
    bne lbl_8014CFC4
    lha r3, 0x3a(r22)
    addi r3, r3, 0x1
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r24, r0, r3
    b lbl_8014CFC8
lbl_8014CFC4:
    li r24, 0x1
lbl_8014CFC8:
    lha r3, 0x3e(r22)
    lwz r28, 0x14(r22)
    cmpwi r3, 0x0
    mr r4, r28
    ble lbl_8014D020
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_8014D014
lbl_8014CFE8:
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    bdnz lbl_8014CFE8
    andi. r3, r3, 0x7
    beq lbl_8014D020
lbl_8014D014:
    mtctr r3
lbl_8014D018:
    lwz r4, 0x8(r4)
    bdnz lbl_8014D018
lbl_8014D020:
    lwz r25, 0x0(r4)
    li r29, 0x0
    lfd f31, lbl_8027B198(r2)
    lis r30, 0xcc01
    lis r31, 0x4330
    b lbl_8014D3F0
lbl_8014D038:
    lwz r5, 0x8(r28)
    mr r23, r24
    lha r0, 0x38(r22)
    li r3, 0x98
    lwz r26, 0x0(r5)
    li r4, 0x0
    lwz r27, 0x0(r28)
    rlwinm r5, r0, 1, 16, 30
    bl GXBegin
    li r5, 0x0
    b lbl_8014D3DC
lbl_8014D064:
    lwz r0, 0x0(r22)
    rlwinm. r4, r0, 0, 5, 5
    beq lbl_8014D118
    srwi r4, r3, 31
    add r4, r4, r3
    srawi r4, r4, 1
    cmpw r5, r4
    bge lbl_8014D0C0
    subi r4, r4, 0x1
    lis r6, 0x4330
    xoris r7, r5, 0x8000
    stw r6, 0x20(r1)
    xoris r4, r4, 0x8000
    lfd f2, lbl_8027B198(r2)
    stw r7, 0x24(r1)
    lfd f0, 0x20(r1)
    stw r4, 0x2c(r1)
    fsubs f1, f0, f2
    stw r6, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f2, f1, f0
    b lbl_8014D104
lbl_8014D0C0:
    subf r7, r4, r5
    subi r4, r4, 0x1
    lis r6, 0x4330
    lfd f2, lbl_8027B198(r2)
    xoris r7, r7, 0x8000
    xoris r4, r4, 0x8000
    stw r7, 0x34(r1)
    lfs f3, lbl_8027B190(r2)
    stw r6, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r4, 0x3c(r1)
    fsubs f1, f0, f2
    stw r6, 0x38(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsubs f2, f3, f0
lbl_8014D104:
    lfs f1, lbl_8027B190(r2)
    lfs f0, 0x54(r22)
    fsubs f0, f1, f0
    fmadds f0, f2, f0, f1
    b lbl_8014D164
lbl_8014D118:
    subi r4, r3, 0x1
    lis r6, 0x4330
    xoris r7, r5, 0x8000
    stw r6, 0x38(r1)
    xoris r4, r4, 0x8000
    lfd f3, lbl_8027B198(r2)
    stw r7, 0x3c(r1)
    lfs f4, lbl_8027B190(r2)
    lfd f0, 0x38(r1)
    stw r4, 0x34(r1)
    fsubs f2, f0, f3
    lfs f0, 0x54(r22)
    stw r6, 0x30(r1)
    fsubs f1, f4, f0
    lfd f0, 0x30(r1)
    fsubs f0, f0, f3
    fdivs f0, f2, f0
    fsubs f0, f4, f0
    fmuls f0, f0, f1
lbl_8014D164:
    rlwinm. r4, r0, 0, 13, 13
    beq lbl_8014D200
    subi r4, r3, 0x1
    lis r8, 0x4330
    xoris r7, r5, 0x8000
    lbz r9, 0x33b(r27)
    xoris r6, r4, 0x8000
    stw r7, 0x34(r1)
    lbz r4, 0x33b(r26)
    stw r8, 0x30(r1)
    lfd f3, lbl_8027B198(r2)
    lfd f1, 0x30(r1)
    stw r6, 0x2c(r1)
    fsubs f2, f1, f3
    lfd f4, lbl_8027B1A0(r2)
    stw r8, 0x28(r1)
    lfs f5, 0x4c(r22)
    lfd f1, 0x28(r1)
    stw r9, 0x3c(r1)
    fsubs f1, f1, f3
    stw r8, 0x38(r1)
    fdivs f3, f2, f1
    lfd f2, 0x38(r1)
    stw r4, 0x44(r1)
    stw r8, 0x40(r1)
    lfd f1, 0x40(r1)
    fsubs f2, f2, f4
    fsubs f1, f1, f4
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f2, f5, f2
    fmuls f1, f5, f1
    fctiwz f2, f2
    fctiwz f1, f1
    stfd f2, 0x20(r1)
    stfd f1, 0x48(r1)
    lwz r10, 0x24(r1)
    lwz r4, 0x4c(r1)
    b lbl_8014D254
lbl_8014D200:
    lbz r7, 0x33b(r27)
    lis r6, 0x4330
    lbz r4, 0x33b(r26)
    stw r7, 0x4c(r1)
    lfd f3, lbl_8027B1A0(r2)
    stw r6, 0x48(r1)
    lfs f4, 0x4c(r22)
    lfd f1, 0x48(r1)
    stw r4, 0x3c(r1)
    fsubs f2, f1, f3
    stw r6, 0x38(r1)
    lfd f1, 0x38(r1)
    fmuls f2, f2, f4
    fsubs f1, f1, f3
    fctiwz f2, f2
    fmuls f1, f1, f4
    stfd f2, 0x40(r1)
    fctiwz f1, f1
    lwz r10, 0x44(r1)
    stfd f1, 0x30(r1)
    lwz r4, 0x34(r1)
lbl_8014D254:
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_8014D270
    subi r0, r3, 0x1
    cmpw r5, r0
    blt lbl_8014D270
    li r4, 0x0
    li r10, 0x0
lbl_8014D270:
    mulli r3, r23, 0xc
    xoris r7, r5, 0x8000
    stw r7, 0x4c(r1)
    addi r6, r23, 0x1
    addi r5, r5, 0x1
    addi r8, r3, 0x34
    add r8, r27, r8
    addi r9, r3, 0x34
    add r9, r25, r9
    lfs f6, 0x0(r8)
    lfs f3, 0x0(r9)
    addi r3, r3, 0x34
    lfs f7, 0x4(r8)
    add r3, r26, r3
    fsubs f1, f3, f6
    lfs f5, 0x4(r9)
    lfs f9, 0x8(r8)
    fsubs f2, f5, f7
    lfs f4, 0x8(r9)
    fmadds f8, f0, f1, f6
    lfs f10, 0x0(r3)
    fsubs f1, f4, f9
    fmadds f7, f0, f2, f7
    lfs f11, 0x4(r3)
    fsubs f3, f3, f10
    lfs f12, 0x8(r3)
    fmadds f6, f0, f1, f9
    fsubs f2, f5, f11
    stfs f8, -0x8000(r30)
    fsubs f1, f4, f12
    fmadds f5, f0, f3, f10
    stfs f7, -0x8000(r30)
    fmadds f4, f0, f2, f11
    fmadds f3, f0, f1, f12
    stfs f6, -0x8000(r30)
    lbz r8, 0x33a(r27)
    lbz r3, 0x339(r27)
    lbz r0, 0x338(r27)
    stw r31, 0x48(r1)
    stb r0, -0x8000(r30)
    lfd f0, 0x48(r1)
    stb r3, -0x8000(r30)
    fsubs f2, f0, f31
    stb r8, -0x8000(r30)
    stb r10, -0x8000(r30)
    lha r3, 0x38(r22)
    stw r31, 0x40(r1)
    subi r0, r3, 0x1
    lfs f9, 0x33c(r27)
    xoris r0, r0, 0x8000
    stw r7, 0x3c(r1)
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    stw r31, 0x38(r1)
    fsubs f1, f0, f31
    lfd f0, 0x38(r1)
    stw r31, 0x30(r1)
    fdivs f1, f2, f1
    stfs f8, 0x14(r1)
    stfs f7, 0x18(r1)
    stfs f6, 0x1c(r1)
    stfs f5, 0x8(r1)
    stfs f4, 0xc(r1)
    stfs f1, -0x8000(r30)
    fsubs f1, f0, f31
    stfs f9, -0x8000(r30)
    stfs f5, -0x8000(r30)
    stfs f4, -0x8000(r30)
    stfs f3, -0x8000(r30)
    lbz r7, 0x33a(r26)
    lbz r3, 0x339(r26)
    lbz r0, 0x338(r26)
    stfs f3, 0x10(r1)
    stb r0, -0x8000(r30)
    stb r3, -0x8000(r30)
    stb r7, -0x8000(r30)
    stb r4, -0x8000(r30)
    lha r3, 0x38(r22)
    lfs f2, 0x33c(r26)
    subi r0, r3, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f31
    fdivs f0, f1, f0
    stfs f0, -0x8000(r30)
    stfs f2, -0x8000(r30)
    lha r3, 0x36(r22)
    divw r0, r6, r3
    mullw r0, r0, r3
    subf r23, r0, r6
lbl_8014D3DC:
    lha r3, 0x38(r22)
    cmpw r5, r3
    blt lbl_8014D064
    lwz r28, 0x8(r28)
    addi r29, r29, 0x1
lbl_8014D3F0:
    lha r3, 0x34(r22)
    subi r0, r3, 0x1
    cmpw r29, r0
    blt lbl_8014D038
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    lmw r22, 0x58(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_8014D41C() {
    nofralloc
    stwu r1, -0x1c0(r1)
    mflr r0
    stw r0, 0x1c4(r1)
    stfd f31, 0x1b0(r1)
    psq_st f31, 0x1b8(r1), 0, 0
    stfd f30, 0x1a0(r1)
    psq_st f30, 0x1a8(r1), 0, 0
    stfd f29, 0x190(r1)
    psq_st f29, 0x198(r1), 0, 0
    stfd f28, 0x180(r1)
    psq_st f28, 0x188(r1), 0, 0
    stfd f27, 0x170(r1)
    psq_st f27, 0x178(r1), 0, 0
    stfd f26, 0x160(r1)
    psq_st f26, 0x168(r1), 0, 0
    stmw r15, 0x11c(r1)
    mr r24, r3
    bl HSD_CObjGetCurrent
    addi r4, r1, 0xac
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x6c
    bl GXGetProjectionv
    addi r3, r1, 0x2c
    bl GXGetViewportv
    lha r0, 0x38(r24)
    lha r4, 0x36(r24)
    cmpw r0, r4
    bne lbl_8014D4A4
    lha r3, 0x3a(r24)
    addi r3, r3, 0x1
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r15, r0, r3
    b lbl_8014D4A8
lbl_8014D4A4:
    li r15, 0x1
lbl_8014D4A8:
    lha r3, 0x3e(r24)
    lwz r16, 0x14(r24)
    cmpwi r3, 0x0
    mr r4, r16
    ble lbl_8014D500
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_8014D4F4
lbl_8014D4C8:
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    lwz r4, 0x8(r4)
    bdnz lbl_8014D4C8
    andi. r3, r3, 0x7
    beq lbl_8014D500
lbl_8014D4F4:
    mtctr r3
lbl_8014D4F8:
    lwz r4, 0x8(r4)
    bdnz lbl_8014D4F8
lbl_8014D500:
    lwz r17, 0x0(r4)
    addi r18, r1, 0x28
    lfs f29, lbl_8027B1B0(r2)
    addi r22, r1, 0x24
    lfs f30, lbl_8027B1B4(r2)
    addi r21, r1, 0x1c
    lfs f31, lbl_8027B1B8(r2)
    addi r20, r1, 0x18
    li r31, 0x0
    lis r23, 0xcc01
    b lbl_8014DBC4
lbl_8014D52C:
    lwz r5, 0x8(r16)
    mr r26, r15
    lha r0, 0x38(r24)
    li r3, 0x98
    lwz r29, 0x0(r5)
    li r4, 0x0
    lwz r30, 0x0(r16)
    rlwinm r5, r0, 1, 16, 30
    bl GXBegin
    li r25, 0x0
    b lbl_8014DBB0
lbl_8014D558:
    lwz r0, 0x0(r24)
    rlwinm. r4, r0, 0, 5, 5
    beq lbl_8014D60C
    srwi r4, r3, 31
    add r4, r4, r3
    srawi r4, r4, 1
    cmpw r25, r4
    bge lbl_8014D5B4
    subi r4, r4, 0x1
    lis r5, 0x4330
    xoris r6, r25, 0x8000
    stw r5, 0xe0(r1)
    xoris r4, r4, 0x8000
    lfd f2, lbl_8027B198(r2)
    stw r6, 0xe4(r1)
    lfd f0, 0xe0(r1)
    stw r4, 0xec(r1)
    fsubs f1, f0, f2
    stw r5, 0xe8(r1)
    lfd f0, 0xe8(r1)
    fsubs f0, f0, f2
    fdivs f2, f1, f0
    b lbl_8014D5F8
lbl_8014D5B4:
    subf r6, r4, r25
    subi r4, r4, 0x1
    lis r5, 0x4330
    lfd f2, lbl_8027B198(r2)
    xoris r6, r6, 0x8000
    xoris r4, r4, 0x8000
    stw r6, 0xf4(r1)
    lfs f3, lbl_8027B190(r2)
    stw r5, 0xf0(r1)
    lfd f0, 0xf0(r1)
    stw r4, 0xfc(r1)
    fsubs f1, f0, f2
    stw r5, 0xf8(r1)
    lfd f0, 0xf8(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsubs f2, f3, f0
lbl_8014D5F8:
    lfs f1, lbl_8027B190(r2)
    lfs f0, 0x54(r24)
    fsubs f0, f1, f0
    fmadds f28, f2, f0, f1
    b lbl_8014D658
lbl_8014D60C:
    subi r4, r3, 0x1
    lis r5, 0x4330
    xoris r6, r25, 0x8000
    stw r5, 0xf8(r1)
    xoris r4, r4, 0x8000
    lfd f3, lbl_8027B198(r2)
    stw r6, 0xfc(r1)
    lfs f4, lbl_8027B190(r2)
    lfd f0, 0xf8(r1)
    stw r4, 0xf4(r1)
    fsubs f2, f0, f3
    lfs f0, 0x54(r24)
    stw r5, 0xf0(r1)
    fsubs f0, f4, f0
    lfd f1, 0xf0(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fsubs f28, f4, f1
    fmuls f28, f28, f0
lbl_8014D658:
    rlwinm. r4, r0, 0, 13, 13
    beq lbl_8014D6F4
    subi r4, r3, 0x1
    lis r7, 0x4330
    xoris r6, r25, 0x8000
    lbz r8, 0x33b(r30)
    xoris r5, r4, 0x8000
    stw r6, 0xf4(r1)
    lbz r4, 0x33b(r29)
    stw r7, 0xf0(r1)
    lfd f2, lbl_8027B198(r2)
    lfd f0, 0xf0(r1)
    stw r5, 0xec(r1)
    fsubs f1, f0, f2
    lfd f3, lbl_8027B1A0(r2)
    stw r7, 0xe8(r1)
    lfs f4, 0x4c(r24)
    lfd f0, 0xe8(r1)
    stw r8, 0xfc(r1)
    fsubs f0, f0, f2
    stw r7, 0xf8(r1)
    fdivs f2, f1, f0
    lfd f1, 0xf8(r1)
    stw r4, 0x104(r1)
    stw r7, 0x100(r1)
    lfd f0, 0x100(r1)
    fsubs f1, f1, f3
    fsubs f0, f0, f3
    fmuls f1, f1, f2
    fmuls f0, f0, f2
    fmuls f1, f4, f1
    fmuls f0, f4, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0xe0(r1)
    stfd f0, 0x108(r1)
    lwz r28, 0xe4(r1)
    lwz r27, 0x10c(r1)
    b lbl_8014D748
lbl_8014D6F4:
    lbz r6, 0x33b(r30)
    lis r5, 0x4330
    lbz r4, 0x33b(r29)
    stw r6, 0x10c(r1)
    lfd f2, lbl_8027B1A0(r2)
    stw r5, 0x108(r1)
    lfs f3, 0x4c(r24)
    lfd f0, 0x108(r1)
    stw r4, 0xfc(r1)
    fsubs f1, f0, f2
    stw r5, 0xf8(r1)
    lfd f0, 0xf8(r1)
    fmuls f1, f1, f3
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f3
    stfd f1, 0x100(r1)
    fctiwz f0, f0
    lwz r28, 0x104(r1)
    stfd f0, 0xf0(r1)
    lwz r27, 0xf4(r1)
lbl_8014D748:
    rlwinm. r4, r0, 0, 14, 14
    beq lbl_8014D764
    subi r3, r3, 0x1
    cmpw r25, r3
    blt lbl_8014D764
    li r27, 0x0
    li r28, 0x0
lbl_8014D764:
    rlwinm. r3, r0, 0, 9, 9
    beq lbl_8014D778
    lfs f27, lbl_8027B1A8(r2)
    fmr f26, f27
    b lbl_8014D8E8
lbl_8014D778:
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8014D8E0
    cmpwi r25, 0x0
    bne lbl_8014D7E4
    mulli r0, r26, 0xc
    mr r7, r22
    mr r8, r18
    addi r3, r1, 0xac
    add r19, r30, r0
    addi r4, r1, 0x6c
    lfs f1, 0x34(r19)
    addi r5, r1, 0x2c
    lfs f2, 0x38(r19)
    addi r6, r1, 0x20
    lfs f3, 0x3c(r19)
    bl GXProject
    lfs f1, 0x40(r19)
    mr r7, r20
    lfs f2, 0x44(r19)
    mr r8, r21
    lfs f3, 0x48(r19)
    addi r3, r1, 0xac
    addi r4, r1, 0x6c
    addi r5, r1, 0x2c
    addi r6, r1, 0x14
    bl GXProject
    b lbl_8014D83C
lbl_8014D7E4:
    mulli r0, r26, 0xc
    mr r7, r22
    mr r8, r18
    addi r3, r1, 0xac
    add r19, r30, r0
    addi r4, r1, 0x6c
    lfs f1, 0x28(r19)
    addi r5, r1, 0x2c
    lfs f2, 0x2c(r19)
    addi r6, r1, 0x20
    lfs f3, 0x30(r19)
    bl GXProject
    lfs f1, 0x34(r19)
    mr r7, r20
    lfs f2, 0x38(r19)
    mr r8, r21
    lfs f3, 0x3c(r19)
    addi r3, r1, 0xac
    addi r4, r1, 0x6c
    addi r5, r1, 0x2c
    addi r6, r1, 0x14
    bl GXProject
lbl_8014D83C:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x20
    lfs f0, 0x20(r1)
    lfs f3, 0x18(r1)
    lfs f2, 0x24(r1)
    fsubs f4, f1, f0
    lfs f1, 0x1c(r1)
    lfs f0, 0x28(r1)
    fsubs f2, f3, f2
    stfs f4, 0x20(r1)
    fsubs f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_8027B1AC(r2)
    fcmpu cr0, f0, f1
    beq lbl_8014D8AC
    lfs f0, lbl_8027B190(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_8014D8AC:
    lfs f0, 0x20(r1)
    lfs f3, lbl_8027B1A8(r2)
    lfs f1, 0x24(r1)
    fmuls f2, f0, f3
    lfs f0, 0x28(r1)
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    fmr f27, f2
    stfs f2, 0x20(r1)
    fmr f26, f1
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_8014D8E8
lbl_8014D8E0:
    lfs f27, lbl_8027B1AC(r2)
    fmr f26, f27
lbl_8014D8E8:
    mulli r5, r26, 0xc
    addi r3, r1, 0x20
    addi r4, r1, 0x14
    addi r6, r5, 0x34
    mr r7, r6
    addi r5, r5, 0x34
    add r6, r30, r6
    add r7, r17, r7
    lfs f1, 0x0(r6)
    lfs f3, 0x0(r7)
    add r5, r29, r5
    fsubs f0, f3, f1
    fmadds f0, f28, f0, f1
    stfs f0, 0x20(r1)
    lfs f1, 0x4(r6)
    lfs f2, 0x4(r7)
    fsubs f0, f2, f1
    fmadds f0, f28, f0, f1
    stfs f0, 0x24(r1)
    lfs f4, 0x8(r6)
    lfs f1, 0x8(r7)
    fsubs f0, f1, f4
    fmadds f0, f28, f0, f4
    stfs f0, 0x28(r1)
    lfs f4, 0x0(r5)
    fsubs f0, f3, f4
    fmadds f0, f28, f0, f4
    stfs f0, 0x14(r1)
    lfs f3, 0x4(r5)
    fsubs f0, f2, f3
    fmadds f0, f28, f0, f3
    stfs f0, 0x18(r1)
    lfs f2, 0x8(r5)
    fsubs f0, f1, f2
    fmadds f0, f28, f0, f2
    stfs f0, 0x1c(r1)
    bl PSVECDistance
    lfs f2, 0x20(r1)
    fdivs f28, f1, f29
    addi r3, r1, 0xac
    addi r4, r1, 0x6c
    stfs f2, -0x8000(r23)
    addi r5, r1, 0x2c
    addi r6, r1, 0x10
    lfs f0, 0x0(r22)
    fmr f1, f2
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    stfs f0, -0x8000(r23)
    lfs f0, 0x0(r18)
    stfs f0, -0x8000(r23)
    lbz r10, 0x33a(r30)
    lbz r9, 0x339(r30)
    lbz r0, 0x338(r30)
    stb r0, -0x8000(r23)
    stb r9, -0x8000(r23)
    stb r10, -0x8000(r23)
    stb r28, -0x8000(r23)
    lfs f2, 0x0(r22)
    lfs f3, 0x0(r18)
    bl GXProject
    lwz r0, 0x0(r24)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8014DA6C
    lha r3, 0x38(r24)
    lis r5, 0x4330
    lha r4, 0x34(r24)
    xoris r0, r25, 0x8000
    subi r3, r3, 0x1
    xoris r6, r31, 0x8000
    xoris r3, r3, 0x8000
    xoris r4, r4, 0x8000
    stw r3, 0xfc(r1)
    lis r3, 0xcc01
    lfd f4, lbl_8027B198(r2)
    stw r5, 0xf8(r1)
    lfs f1, lbl_8027B190(r2)
    lfd f0, 0xf8(r1)
    stw r4, 0x104(r1)
    fsubs f0, f0, f4
    stw r5, 0x100(r1)
    lfd f2, 0x100(r1)
    fdivs f1, f1, f0
    stw r0, 0xf4(r1)
    stw r5, 0xf0(r1)
    lfd f0, 0xf0(r1)
    stw r6, 0x10c(r1)
    stw r5, 0x108(r1)
    fsubs f2, f2, f4
    lfd f3, 0x108(r1)
    fsubs f0, f0, f4
    fsubs f3, f3, f4
    fdivs f2, f28, f2
    fmuls f0, f1, f0
    fmuls f1, f3, f2
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
lbl_8014DA6C:
    lfs f0, 0x10(r1)
    addi r3, r1, 0xac
    addi r4, r1, 0x6c
    addi r5, r1, 0x2c
    fdivs f0, f0, f30
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    fadds f0, f0, f27
    stfs f0, -0x8000(r23)
    lfs f0, 0xc(r1)
    fdivs f0, f0, f31
    fadds f0, f0, f26
    stfs f0, -0x8000(r23)
    lfs f1, 0x14(r1)
    stfs f1, -0x8000(r23)
    lfs f0, 0x0(r20)
    stfs f0, -0x8000(r23)
    lfs f0, 0x0(r21)
    stfs f0, -0x8000(r23)
    lbz r10, 0x33a(r29)
    lbz r9, 0x339(r29)
    lbz r0, 0x338(r29)
    stb r0, -0x8000(r23)
    stb r9, -0x8000(r23)
    stb r10, -0x8000(r23)
    stb r27, -0x8000(r23)
    lfs f2, 0x0(r20)
    lfs f3, 0x0(r21)
    bl GXProject
    lwz r0, 0x0(r24)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8014DB78
    lha r3, 0x38(r24)
    lis r5, 0x4330
    lha r4, 0x34(r24)
    xoris r0, r25, 0x8000
    subi r3, r3, 0x1
    addi r6, r31, 0x1
    xoris r3, r3, 0x8000
    xoris r4, r4, 0x8000
    stw r3, 0xfc(r1)
    xoris r6, r6, 0x8000
    lfd f4, lbl_8027B198(r2)
    lis r3, 0xcc01
    stw r5, 0xf8(r1)
    lfs f1, lbl_8027B190(r2)
    lfd f0, 0xf8(r1)
    stw r4, 0x104(r1)
    fsubs f0, f0, f4
    stw r5, 0x100(r1)
    lfd f2, 0x100(r1)
    fdivs f1, f1, f0
    stw r0, 0xf4(r1)
    stw r5, 0xf0(r1)
    lfd f0, 0xf0(r1)
    stw r6, 0x10c(r1)
    stw r5, 0x108(r1)
    fsubs f2, f2, f4
    lfd f3, 0x108(r1)
    fsubs f0, f0, f4
    fsubs f3, f3, f4
    fdivs f2, f28, f2
    fmuls f0, f1, f0
    fmuls f1, f3, f2
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
lbl_8014DB78:
    lfs f0, 0x10(r1)
    addi r4, r26, 0x1
    addi r25, r25, 0x1
    fdivs f0, f0, f30
    fadds f0, f0, f27
    stfs f0, -0x8000(r23)
    lfs f0, 0xc(r1)
    fdivs f0, f0, f31
    fadds f0, f0, f26
    stfs f0, -0x8000(r23)
    lha r3, 0x36(r24)
    divw r0, r4, r3
    mullw r0, r0, r3
    subf r26, r0, r4
lbl_8014DBB0:
    lha r3, 0x38(r24)
    cmpw r25, r3
    blt lbl_8014D558
    lwz r16, 0x8(r16)
    addi r31, r31, 0x1
lbl_8014DBC4:
    lha r3, 0x34(r24)
    subi r0, r3, 0x1
    cmpw r31, r0
    blt lbl_8014D52C
    psq_l f31, 0x1b8(r1), 0, 0
    lfd f31, 0x1b0(r1)
    psq_l f30, 0x1a8(r1), 0, 0
    lfd f30, 0x1a0(r1)
    psq_l f29, 0x198(r1), 0, 0
    lfd f29, 0x190(r1)
    psq_l f28, 0x188(r1), 0, 0
    lfd f28, 0x180(r1)
    psq_l f27, 0x178(r1), 0, 0
    lfd f27, 0x170(r1)
    psq_l f26, 0x168(r1), 0, 0
    lfd f26, 0x160(r1)
    lmw r15, 0x11c(r1)
    lwz r0, 0x1c4(r1)
    mtlr r0
    addi r1, r1, 0x1c0
    blr
}

asm void fn_8014DC18() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    cmplwi r4, 0x2
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    lwz r31, 0x2c(r3)
    bne lbl_8014DF38
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_8014DF38
    lha r0, 0x38(r31)
    cmpwi r0, 0x1
    blt lbl_8014DF38
    lwz r3, 0x0(r31)
    li r4, 0x5
    bl fn_80147F94
    lwz r3, 0x0(r31)
    rlwinm. r4, r3, 0, 20, 20
    beq lbl_8014DD6C
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_8014DD6C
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
    li r3, 0xb
    bl fn_80085B2C
    mr r4, r3
    addi r3, r1, 0x28
    li r5, 0x140
    li r6, 0xf0
    li r7, 0x4
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl GXInitTexObj
    addi r3, r1, 0x28
    li r4, 0x1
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
    li r3, 0xe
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
    li r3, 0x0
    li r4, 0xe
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    mr r3, r31
    bl fn_8014D41C
    b lbl_8014DF28
lbl_8014DD6C:
    cmplwi r4, 0x0
    beq lbl_8014DE28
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
    bl fn_8014D41C
    b lbl_8014DF28
lbl_8014DE28:
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_8014DED4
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
    bl fn_8014CF80
    b lbl_8014DF28
lbl_8014DED4:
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
    bl fn_8014CB78
lbl_8014DF28:
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8014DF38:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8014DF4C() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stfd f30, 0x70(r1)
    psq_st f30, 0x78(r1), 0, 0
    stfd f29, 0x60(r1)
    psq_st f29, 0x68(r1), 0, 0
    stfd f28, 0x50(r1)
    psq_st f28, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    mr r29, r3
    lis r3, 0x4330
    lha r5, 0x3c(r29)
    mr r30, r4
    lwz r0, 0x4(r29)
    xoris r4, r5, 0x8000
    stw r3, 0x38(r1)
    lfd f1, lbl_8027B198(r2)
    cmpwi r0, 0x1
    stw r4, 0x3c(r1)
    lfs f2, lbl_8027B190(r2)
    lfd f0, 0x38(r1)
    lha r31, 0x3a(r29)
    fsubs f0, f0, f1
    fdivs f31, f2, f0
    fmr f30, f31
    bne lbl_8014DFDC
    lwz r3, 0x334(r30)
    addi r4, r30, 0x10
    addi r5, r1, 0x2c
    bl PSMTXMultVec
    b lbl_8014DFF4
lbl_8014DFDC:
    lfs f0, 0x1c(r30)
    stfs f0, 0x2c(r1)
    lfs f0, 0x20(r30)
    stfs f0, 0x30(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0x34(r1)
lbl_8014DFF4:
    lfs f12, lbl_8027B190(r2)
    li r5, 0x0
    lfs f11, lbl_8027B1BC(r2)
    b lbl_8014E0E0
lbl_8014E004:
    fsubs f1, f12, f30
    mulli r3, r31, 0xc
    fmuls f0, f30, f30
    lfs f7, 0x28(r30)
    lfs f2, 0x1c(r30)
    addi r4, r31, 0x1
    fmuls f4, f1, f1
    addi r3, r3, 0x34
    fmadds f29, f1, f30, f11
    lfs f1, 0x20(r30)
    fmuls f28, f0, f11
    lfs f3, 0x24(r30)
    fmuls f13, f4, f11
    lfs f4, 0x2c(r30)
    fmuls f5, f2, f29
    lfs f2, 0x2c(r1)
    fmuls f9, f1, f29
    lfs f6, 0x30(r30)
    fmuls f8, f7, f13
    lfs f0, 0x30(r1)
    fmuls f10, f4, f13
    lfs f1, 0x34(r1)
    fmuls f7, f2, f28
    stfs f5, 0x14(r1)
    fmuls f2, f6, f13
    stfs f8, 0x20(r1)
    fadds f4, f8, f5
    add r3, r30, r3
    fmuls f8, f3, f29
    stfs f10, 0x24(r1)
    fmuls f6, f0, f28
    stfs f2, 0x28(r1)
    fadds f3, f10, f9
    addi r5, r5, 0x1
    fmuls f5, f1, f28
    stfs f9, 0x18(r1)
    fadds f0, f4, f7
    stfs f8, 0x1c(r1)
    fadds f2, f2, f8
    fadds f1, f3, f6
    stfs f7, 0x8(r1)
    fadds f30, f30, f31
    stfs f0, 0x0(r3)
    fadds f0, f2, f5
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
    lha r3, 0x36(r29)
    stfs f6, 0xc(r1)
    divw r0, r4, r3
    stfs f5, 0x10(r1)
    stfs f4, 0x20(r1)
    stfs f3, 0x24(r1)
    stfs f2, 0x28(r1)
    mullw r0, r0, r3
    subf r31, r0, r4
lbl_8014E0E0:
    lha r0, 0x3c(r29)
    cmpw r5, r0
    blt lbl_8014E004
    mulli r3, r31, 0xc
    lfs f0, 0x2c(r1)
    addi r3, r3, 0x34
    add r3, r30, r3
    stfs f0, 0x0(r3)
    lfs f0, 0x30(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x34(r1)
    stfs f0, 0x8(r3)
    lfs f0, 0x1c(r30)
    stfs f0, 0x28(r30)
    lfs f0, 0x20(r30)
    stfs f0, 0x2c(r30)
    lfs f0, 0x24(r30)
    stfs f0, 0x30(r30)
    lfs f0, 0x2c(r1)
    stfs f0, 0x1c(r30)
    lfs f0, 0x30(r1)
    stfs f0, 0x20(r30)
    lfs f0, 0x34(r1)
    stfs f0, 0x24(r30)
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    psq_l f29, 0x68(r1), 0, 0
    lfd f29, 0x60(r1)
    psq_l f28, 0x58(r1), 0, 0
    lfd f28, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r0, 0x94(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_8014E17C() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stmw r27, 0x3c(r1)
    cmplwi r4, 0x0
    mr r30, r3
    li r31, 0x0
    beq lbl_8014E29C
    clrlwi. r0, r4, 31
    beq lbl_8014E1BC
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_8014E7B4
lbl_8014E1BC:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8014E294
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_8014E1F8
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_8014E1F8
    li r0, 0xf1
    stw r0, 0x4(r30)
    bl TskReciveMsg
    li r3, 0x1
    b lbl_8014E7B4
lbl_8014E1F8:
    lwz r3, 0x24(r30)
    cmplwi r3, 0x0
    beq lbl_8014E294
    lis r4, lbl_8022342C@ha
    lwz r3, 0x4(r3)
    addi r5, r4, lbl_8022342C@l
    lwz r4, 0x54(r5)
    addi r0, r3, 0x3e8
    cmpw r4, r0
    bne lbl_8014E294
    lwz r3, 0x58(r5)
    lwz r0, 0x44(r30)
    cmplw r3, r0
    bne lbl_8014E294
    lwz r0, 0x60(r5)
    cmpwi r0, 0x0
    bne lbl_8014E270
    lwz r0, 0x4(r30)
    cmpwi r0, 0x1
    beq lbl_8014E264
    bge lbl_8014E288
    cmpwi r0, 0x0
    bge lbl_8014E258
    b lbl_8014E288
lbl_8014E258:
    li r0, 0xf1
    stw r0, 0x4(r30)
    b lbl_8014E288
lbl_8014E264:
    li r0, 0xef
    stw r0, 0x4(r30)
    b lbl_8014E288
lbl_8014E270:
    sth r0, 0x42(r30)
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf0
    bne lbl_8014E288
    li r0, 0x1
    stw r0, 0x4(r30)
lbl_8014E288:
    bl TskReciveMsg
    li r3, 0x1
    b lbl_8014E7B4
lbl_8014E294:
    li r3, 0x0
    b lbl_8014E7B4
lbl_8014E29C:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf1
    beq lbl_8014E2D4
    lwz r3, 0x24(r30)
    mr r4, r30
    bl fn_80148434
    cmpwi r3, 0x1
    bne lbl_8014E2C4
    li r0, 0xef
    stw r0, 0x4(r30)
lbl_8014E2C4:
    cmpwi r3, 0x2
    bne lbl_8014E2D4
    li r0, 0xf1
    stw r0, 0x4(r30)
lbl_8014E2D4:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x1
    beq lbl_8014E374
    bge lbl_8014E2F0
    cmpwi r0, 0x0
    bge lbl_8014E2FC
    b lbl_8014E3F8
lbl_8014E2F0:
    cmpwi r0, 0xf0
    beq lbl_8014E3E0
    b lbl_8014E3F8
lbl_8014E2FC:
    mr r3, r30
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_8014E314
    li r3, 0x0
    b lbl_8014E7B4
lbl_8014E314:
    lha r0, 0x3a(r30)
    cmpwi r0, 0x0
    bne lbl_8014E3F8
    lwz r5, 0x0(r30)
    rlwinm. r0, r5, 0, 11, 11
    bne lbl_8014E34C
    lwz r3, 0x24(r30)
    lwz r4, 0x28(r30)
    lwz r0, 0x110(r3)
    cmplw r4, r0
    beq lbl_8014E34C
    li r0, 0xf1
    stw r0, 0x4(r30)
    b lbl_8014E3F8
lbl_8014E34C:
    rlwinm. r0, r5, 0, 6, 6
    beq lbl_8014E3F8
    lwz r3, 0x24(r30)
    lwz r4, 0x2c(r30)
    lwz r0, 0x23c(r3)
    cmpw r4, r0
    beq lbl_8014E3F8
    li r0, 0xf1
    stw r0, 0x4(r30)
    b lbl_8014E3F8
lbl_8014E374:
    mr r3, r30
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_8014E38C
    li r3, 0x0
    b lbl_8014E7B4
lbl_8014E38C:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 11, 11
    bne lbl_8014E3B4
    lwz r3, 0x24(r30)
    lwz r4, 0x28(r30)
    lwz r0, 0x110(r3)
    cmplw r4, r0
    beq lbl_8014E3B4
    li r0, 0xef
    stw r0, 0x4(r30)
lbl_8014E3B4:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_8014E3F8
    lwz r3, 0x24(r30)
    lwz r4, 0x2c(r30)
    lwz r0, 0x23c(r3)
    cmpw r4, r0
    beq lbl_8014E3F8
    li r0, 0xef
    stw r0, 0x4(r30)
    b lbl_8014E3F8
lbl_8014E3E0:
    mr r3, r30
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_8014E3F8
    li r3, 0x0
    b lbl_8014E7B4
lbl_8014E3F8:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xef
    beq lbl_8014E6A8
    bge lbl_8014E420
    cmpwi r0, 0x1
    beq lbl_8014E60C
    bge lbl_8014E7B0
    cmpwi r0, 0x0
    bge lbl_8014E430
    b lbl_8014E7B0
lbl_8014E420:
    cmpwi r0, 0xf1
    beq lbl_8014E79C
    bge lbl_8014E7B0
    b lbl_8014E6C0
lbl_8014E430:
    lha r3, 0x3a(r30)
    cmpwi r3, 0x0
    bne lbl_8014E5A4
    addi r0, r3, 0x1
    sth r0, 0x3a(r30)
    lwz r27, 0x14(r30)
    b lbl_8014E470
lbl_8014E44C:
    lwz r3, 0x334(r29)
    addi r4, r29, 0x10
    addi r5, r29, 0x1c
    bl PSMTXMultVec
    lwz r3, 0x334(r29)
    addi r4, r29, 0x10
    addi r5, r29, 0x28
    bl PSMTXMultVec
    lwz r27, 0x8(r27)
lbl_8014E470:
    lwz r29, 0x0(r27)
    cmplwi r29, 0x1
    bne lbl_8014E44C
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_8014E5A4
    lwz r28, 0x14(r30)
    li r27, 0x0
    lfs f31, lbl_8027B1AC(r2)
    lwz r3, 0x0(r28)
    lwz r3, 0x334(r3)
    lfs f0, 0xc(r3)
    stfs f0, 0x14(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x18(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x1c(r1)
    b lbl_8014E56C
lbl_8014E4B8:
    clrlwi. r0, r27, 31
    beq lbl_8014E510
    lwz r4, 0x334(r29)
    addi r3, r1, 0x8
    lfs f0, 0x8(r1)
    lfs f2, 0xc(r4)
    lfs f1, 0xc(r1)
    stfs f2, 0x14(r1)
    fsubs f2, f0, f2
    lfs f0, 0x10(r1)
    lfs f3, 0x1c(r4)
    stfs f3, 0x18(r1)
    fsubs f1, f1, f3
    lfs f3, 0x2c(r4)
    fsubs f0, f0, f3
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSVECMag
    stfs f1, 0x33c(r29)
    b lbl_8014E55C
lbl_8014E510:
    lwz r4, 0x334(r29)
    addi r3, r1, 0x14
    lfs f0, 0x14(r1)
    lfs f2, 0xc(r4)
    lfs f1, 0x18(r1)
    stfs f2, 0x8(r1)
    fsubs f2, f0, f2
    lfs f0, 0x1c(r1)
    lfs f3, 0x1c(r4)
    stfs f3, 0xc(r1)
    fsubs f1, f1, f3
    lfs f3, 0x2c(r4)
    fsubs f0, f0, f3
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    stfs f1, 0x33c(r29)
lbl_8014E55C:
    lfs f0, 0x33c(r29)
    addi r27, r27, 0x1
    lwz r28, 0x8(r28)
    fadds f31, f31, f0
lbl_8014E56C:
    lwz r29, 0x0(r28)
    cmplwi r29, 0x1
    bne lbl_8014E4B8
    lfs f1, lbl_8027B1AC(r2)
    lwz r4, 0x14(r30)
    b lbl_8014E598
lbl_8014E584:
    lfs f0, 0x33c(r3)
    fadds f1, f1, f0
    fdivs f0, f1, f31
    stfs f0, 0x33c(r3)
    lwz r4, 0x8(r4)
lbl_8014E598:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_8014E584
lbl_8014E5A4:
    lwz r29, 0x14(r30)
    b lbl_8014E5D8
lbl_8014E5AC:
    lfs f0, 0x1c(r3)
    addi r4, r3, 0x10
    addi r5, r3, 0x1c
    stfs f0, 0x28(r3)
    lfs f0, 0x20(r3)
    stfs f0, 0x2c(r3)
    lfs f0, 0x24(r3)
    stfs f0, 0x30(r3)
    lwz r3, 0x334(r3)
    bl PSMTXMultVec
    lwz r29, 0x8(r29)
lbl_8014E5D8:
    lwz r3, 0x0(r29)
    cmplwi r3, 0x1
    bne lbl_8014E5AC
    lha r3, 0x40(r30)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x40(r30)
    bgt lbl_8014E7B0
    li r3, 0x0
    li r0, 0x1
    sth r3, 0x3a(r30)
    stw r0, 0x4(r30)
    b lbl_8014E7B0
lbl_8014E60C:
    lwz r29, 0x14(r30)
    b lbl_8014E620
lbl_8014E614:
    mr r3, r30
    bl fn_8014DF4C
    lwz r29, 0x8(r29)
lbl_8014E620:
    lwz r4, 0x0(r29)
    cmplwi r4, 0x1
    bne lbl_8014E614
    lha r4, 0x3a(r30)
    lha r0, 0x3c(r30)
    lha r3, 0x36(r30)
    add r4, r4, r0
    divw r0, r4, r3
    mullw r0, r0, r3
    subf r0, r0, r4
    sth r0, 0x3a(r30)
    lha r3, 0x38(r30)
    lha r0, 0x36(r30)
    cmpw r3, r0
    bge lbl_8014E67C
    lha r0, 0x3c(r30)
    add r0, r3, r0
    sth r0, 0x38(r30)
    lha r0, 0x38(r30)
    lha r3, 0x36(r30)
    cmpw r0, r3
    ble lbl_8014E67C
    sth r3, 0x38(r30)
lbl_8014E67C:
    lha r3, 0x42(r30)
    cmpwi r3, -0x1
    ble lbl_8014E690
    subi r0, r3, 0x1
    sth r0, 0x42(r30)
lbl_8014E690:
    lha r0, 0x42(r30)
    cmpwi r0, 0x0
    bne lbl_8014E7B0
    li r0, 0xef
    stw r0, 0x4(r30)
    b lbl_8014E7B0
lbl_8014E6A8:
    li r3, 0xf0
    li r0, 0x0
    stw r3, 0x4(r30)
    lwz r3, 0x48(r30)
    sth r3, 0x42(r30)
    stw r0, 0x44(r30)
lbl_8014E6C0:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 10, 10
    bne lbl_8014E73C
    lwz r29, 0x14(r30)
    b lbl_8014E6E0
lbl_8014E6D4:
    mr r3, r30
    bl fn_8014DF4C
    lwz r29, 0x8(r29)
lbl_8014E6E0:
    lwz r4, 0x0(r29)
    cmplwi r4, 0x1
    bne lbl_8014E6D4
    lha r4, 0x3a(r30)
    lha r0, 0x3c(r30)
    lha r3, 0x36(r30)
    add r4, r4, r0
    divw r0, r4, r3
    mullw r0, r0, r3
    subf r0, r0, r4
    sth r0, 0x3a(r30)
    lha r3, 0x38(r30)
    lha r0, 0x36(r30)
    cmpw r3, r0
    bge lbl_8014E73C
    lha r0, 0x3c(r30)
    add r0, r3, r0
    sth r0, 0x38(r30)
    lha r0, 0x38(r30)
    lha r3, 0x36(r30)
    cmpw r0, r3
    ble lbl_8014E73C
    sth r3, 0x38(r30)
lbl_8014E73C:
    lha r4, 0x42(r30)
    lis r3, 0x4330
    lwz r0, 0x48(r30)
    xoris r4, r4, 0x8000
    stw r3, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027B198(r2)
    stw r4, 0x24(r1)
    lfd f0, 0x20(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x4c(r30)
    lha r3, 0x42(r30)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x42(r30)
    bge lbl_8014E7B0
    li r0, 0xf1
    stw r0, 0x4(r30)
    b lbl_8014E7B0
lbl_8014E79C:
    lwz r3, 0x8(r30)
    bl fn_801D7E68
    li r0, -0x1
    li r31, 0x1
    stw r0, 0x4(r30)
lbl_8014E7B0:
    mr r3, r31
lbl_8014E7B4:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    lmw r27, 0x3c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8014E7D0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r6, 0x14(r3)
    b lbl_8014E7F8
lbl_8014E7E4:
    lwz r5, lbl_80277334(r13)
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r4)
    stw r4, 0x0(r5)
    lwz r6, 0x8(r6)
lbl_8014E7F8:
    lwz r4, 0x0(r6)
    cmplwi r4, 0x1
    bne lbl_8014E7E4
    bl TskFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8014E818() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r8, fn_8014E17C@ha
    stw r0, 0x34(r1)
    addi r0, r8, fn_8014E17C@l
    stmw r25, 0x14(r1)
    mr r30, r5
    mr r25, r3
    mr r26, r4
    mr r27, r6
    mr r28, r7
    mr r4, r0
    li r3, 0x10
    lwz r5, lbl_80277368(r13)
    bl fn_80014F24
    mr. r31, r3
    bne lbl_8014E864
    li r3, 0x0
    b lbl_8014E9D4
lbl_8014E864:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_8014DC18@ha
    li r5, 0x19
    addi r4, r4, fn_8014DC18@l
    mr r29, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_8014E7D0@ha
    mr r3, r29
    addi r5, r4, fn_8014E7D0@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x58
    bl memset
    stw r29, 0x8(r31)
    li r3, 0x1
    addi r0, r31, 0xc
    cmplwi r25, 0x0
    stw r26, 0x0(r31)
    stw r3, 0xc(r31)
    stw r0, 0x10(r31)
    stw r0, 0x14(r31)
    beq lbl_8014E8F4
    stw r25, 0x24(r31)
    lwz r0, 0x110(r25)
    stw r0, 0x28(r31)
    lwz r0, 0x23c(r25)
    stw r0, 0x2c(r31)
    b lbl_8014E8FC
lbl_8014E8F4:
    li r0, -0x1
    stw r0, 0x2c(r31)
lbl_8014E8FC:
    mullw r0, r27, r28
    lfs f0, lbl_8027B190(r2)
    sth r0, 0x36(r31)
    sth r28, 0x3c(r31)
    stfs f0, 0x54(r31)
    stfs f0, 0x4c(r31)
    lha r0, 0x36(r31)
    stw r0, 0x48(r31)
    lwz r0, 0x24(r31)
    cmplwi r0, 0x0
    bne lbl_8014E934
    lwz r0, 0x0(r31)
    oris r0, r0, 0x10
    stw r0, 0x0(r31)
lbl_8014E934:
    li r28, 0x0
    b lbl_8014E9AC
lbl_8014E93C:
    lwz r4, lbl_80277334(r13)
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_8014E954
    li r29, 0x0
    b lbl_8014E960
lbl_8014E954:
    lwz r0, 0x0(r3)
    addi r29, r3, 0x4
    stw r0, 0x0(r4)
lbl_8014E960:
    cmplwi r29, 0x0
    beq lbl_8014E9B4
    addi r3, r29, 0x4
    li r4, 0x0
    li r5, 0x33c
    bl memset
    lwz r5, 0x10(r31)
    addi r4, r29, 0x4
    addi r28, r28, 0x1
    lwz r3, 0x8(r5)
    stw r4, 0x4(r3)
    stw r29, 0x4(r29)
    stw r5, 0x8(r29)
    lwz r0, 0x8(r5)
    stw r0, 0xc(r29)
    stw r4, 0x8(r5)
    lha r3, 0x34(r31)
    addi r0, r3, 0x1
    sth r0, 0x34(r31)
lbl_8014E9AC:
    cmpw r28, r30
    blt lbl_8014E93C
lbl_8014E9B4:
    lha r0, 0x34(r31)
    cmpwi r0, 0x0
    bne lbl_8014E9D0
    mr r3, r31
    bl TskFree
    li r3, 0x0
    b lbl_8014E9D4
lbl_8014E9D0:
    mr r3, r31
lbl_8014E9D4:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8014E9E8() {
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
    stmw r26, 0x58(r1)
    lwz r5, 0x94(r3)
    mr r28, r3
    lis r8, 0x4330
    lbz r7, 0x9f(r28)
    stw r5, 0x34(r1)
    addi r0, r5, 0x1
    lbz r6, 0xa3(r28)
    li r3, 0x98
    stw r8, 0x30(r1)
    li r4, 0x0
    lfd f2, lbl_8027B1D0(r2)
    rlwinm r5, r0, 1, 16, 30
    lfd f0, 0x30(r1)
    lfs f1, lbl_8027B1C0(r2)
    fsubs f0, f0, f2
    stw r7, 0x3c(r1)
    lfs f3, 0x44(r28)
    stw r8, 0x38(r1)
    fdivs f28, f1, f0
    lfd f1, 0x38(r1)
    stw r6, 0x4c(r1)
    stw r8, 0x48(r1)
    lfd f0, 0x48(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x40(r1)
    stfd f0, 0x50(r1)
    lwz r31, 0x44(r1)
    lwz r30, 0x54(r1)
    bl GXBegin
    lfs f29, lbl_8027B1C4(r2)
    li r29, 0x0
    lfd f30, lbl_8027B1D8(r2)
    lis r26, 0x4330
    lfs f31, lbl_8027B1C8(r2)
    lis r27, 0xcc01
    b lbl_8014EC08
lbl_8014EABC:
    xoris r0, r29, 0x8000
    lfs f4, 0x14(r28)
    stw r0, 0x54(r1)
    addi r3, r28, 0x50
    lwz r7, lbl_8027703C(r13)
    fmuls f1, f31, f4
    stw r26, 0x50(r1)
    addi r4, r1, 0x8
    addi r5, r1, 0x14
    lfd f0, 0x50(r1)
    stfs f31, 0x24(r1)
    fsubs f0, f0, f30
    fmuls f0, f28, f0
    fmuls f0, f29, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r6, 0x4c(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r6, r6, 2, 16, 29
    lfsx f2, r7, r6
    rlwinm r0, r0, 2, 16, 29
    lfsx f3, r7, r0
    fmuls f0, f2, f4
    stfs f2, 0x28(r1)
    fmuls f2, f3, f4
    stfs f1, 0xc(r1)
    stfs f2, 0x8(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x1c(r28)
    stfs f3, 0x20(r1)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    bl PSMTXMultVec
    lfs f0, 0x14(r1)
    frsp f1, f31
    lfs f2, 0x20(r1)
    addi r3, r28, 0x50
    stfs f0, -0x8000(r27)
    addi r4, r1, 0x8
    lfs f0, 0x28(r1)
    lfs f3, 0x18(r1)
    addi r5, r1, 0x14
    stfs f3, -0x8000(r27)
    lfs f3, 0x1c(r1)
    stfs f3, -0x8000(r27)
    lbz r7, 0x9e(r28)
    lbz r6, 0x9d(r28)
    lbz r0, 0x9c(r28)
    stb r0, -0x8000(r27)
    stb r6, -0x8000(r27)
    stb r7, -0x8000(r27)
    stb r31, -0x8000(r27)
    lfs f4, 0x14(r28)
    lfs f3, 0x18(r28)
    fadds f4, f4, f3
    fmuls f3, f2, f4
    fmuls f2, f1, f4
    fmuls f0, f0, f4
    stfs f3, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f0, 0x10(r1)
    lfs f1, 0x1c(r28)
    lfs f0, 0x20(r28)
    fadds f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xc(r1)
    bl PSMTXMultVec
    lfs f0, 0x14(r1)
    addi r29, r29, 0x1
    stfs f0, -0x8000(r27)
    lfs f0, 0x18(r1)
    stfs f0, -0x8000(r27)
    lfs f0, 0x1c(r1)
    stfs f0, -0x8000(r27)
    lbz r4, 0xa2(r28)
    lbz r3, 0xa1(r28)
    lbz r0, 0xa0(r28)
    stb r0, -0x8000(r27)
    stb r3, -0x8000(r27)
    stb r4, -0x8000(r27)
    stb r30, -0x8000(r27)
lbl_8014EC08:
    lwz r3, 0x94(r28)
    addi r0, r3, 0x1
    cmplw r29, r0
    blt lbl_8014EABC
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    psq_l f28, 0x78(r1), 0, 0
    lfd f28, 0x70(r1)
    lmw r26, 0x58(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8014EC4C() {
    nofralloc
    stwu r1, -0x1b0(r1)
    mflr r0
    stw r0, 0x1b4(r1)
    stfd f31, 0x1a0(r1)
    psq_st f31, 0x1a8(r1), 0, 0
    stfd f30, 0x190(r1)
    psq_st f30, 0x198(r1), 0, 0
    stfd f29, 0x180(r1)
    psq_st f29, 0x188(r1), 0, 0
    stfd f28, 0x170(r1)
    psq_st f28, 0x178(r1), 0, 0
    stfd f27, 0x160(r1)
    psq_st f27, 0x168(r1), 0, 0
    stfd f26, 0x150(r1)
    psq_st f26, 0x158(r1), 0, 0
    stfd f25, 0x140(r1)
    psq_st f25, 0x148(r1), 0, 0
    stfd f24, 0x130(r1)
    psq_st f24, 0x138(r1), 0, 0
    stmw r26, 0x118(r1)
    mr r28, r3
    bl HSD_CObjGetCurrent
    addi r4, r1, 0xb8
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x78
    bl GXGetProjectionv
    addi r3, r1, 0x38
    bl GXGetViewportv
    lfs f1, 0x5c(r28)
    addi r3, r1, 0xb8
    addi r4, r1, 0x78
    addi r5, r1, 0x38
    stfs f1, 0x20(r1)
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    lfs f2, 0x6c(r28)
    stfs f2, 0x24(r1)
    lfs f3, 0x7c(r28)
    stfs f3, 0x28(r1)
    bl GXProject
    lwz r4, 0x94(r28)
    lis r8, 0x4330
    lbz r7, 0x9f(r28)
    li r3, 0x98
    stw r4, 0xec(r1)
    addi r0, r4, 0x1
    lbz r6, 0xa3(r28)
    rlwinm r5, r0, 1, 16, 30
    stw r8, 0xe8(r1)
    li r4, 0x0
    lfd f3, lbl_8027B1D0(r2)
    lfd f0, 0xe8(r1)
    lfs f5, 0x10(r1)
    lfs f1, lbl_8027B1E0(r2)
    fsubs f2, f0, f3
    lfs f4, lbl_8027B1C0(r2)
    fdivs f26, f5, f1
    lfs f6, 0xc(r1)
    lfs f5, lbl_8027B1E4(r2)
    stw r7, 0xf4(r1)
    lfs f7, 0x44(r28)
    stw r8, 0xf0(r1)
    lfd f0, 0xf0(r1)
    fdivs f25, f6, f5
    stw r6, 0x104(r1)
    stw r8, 0x100(r1)
    fsubs f1, f0, f3
    lfd f0, 0x100(r1)
    fdivs f24, f4, f2
    fsubs f0, f0, f3
    fmuls f1, f1, f7
    fmuls f0, f0, f7
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0xf8(r1)
    stfd f0, 0x108(r1)
    lwz r31, 0xfc(r1)
    lwz r30, 0x10c(r1)
    bl GXBegin
    lfs f27, lbl_8027B1C4(r2)
    li r29, 0x0
    lfd f28, lbl_8027B1D8(r2)
    lis r26, 0x4330
    lfs f29, lbl_8027B1C8(r2)
    lis r27, 0xcc01
    lfs f30, lbl_8027B1E0(r2)
    lfs f31, lbl_8027B1E4(r2)
    b lbl_8014EFAC
lbl_8014EDB0:
    xoris r0, r29, 0x8000
    lfs f4, 0x14(r28)
    stw r0, 0x10c(r1)
    addi r3, r28, 0x50
    lwz r7, lbl_8027703C(r13)
    fmuls f1, f29, f4
    stw r26, 0x108(r1)
    addi r4, r1, 0x14
    addi r5, r1, 0x20
    lfd f0, 0x108(r1)
    stfs f29, 0x30(r1)
    fsubs f0, f0, f28
    fmuls f0, f24, f0
    fmuls f0, f27, f0
    fctiwz f0, f0
    stfd f0, 0x100(r1)
    lwz r6, 0x104(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r6, r6, 2, 16, 29
    lfsx f2, r7, r6
    rlwinm r0, r0, 2, 16, 29
    lfsx f3, r7, r0
    fmuls f0, f2, f4
    stfs f2, 0x34(r1)
    fmuls f2, f3, f4
    stfs f1, 0x18(r1)
    stfs f2, 0x14(r1)
    stfs f0, 0x1c(r1)
    lfs f0, 0x1c(r28)
    stfs f3, 0x2c(r1)
    fadds f0, f1, f0
    stfs f0, 0x18(r1)
    bl PSMTXMultVec
    lfs f1, 0x20(r1)
    addi r3, r1, 0xb8
    addi r4, r1, 0x78
    addi r5, r1, 0x38
    stfs f1, -0x8000(r27)
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    lfs f0, 0x24(r1)
    stfs f0, -0x8000(r27)
    lfs f0, 0x28(r1)
    stfs f0, -0x8000(r27)
    lbz r10, 0x9e(r28)
    lbz r9, 0x9d(r28)
    lbz r0, 0x9c(r28)
    stb r0, -0x8000(r27)
    stb r9, -0x8000(r27)
    stb r10, -0x8000(r27)
    stb r31, -0x8000(r27)
    lfs f2, 0x24(r1)
    lfs f3, 0x28(r1)
    bl GXProject
    lfs f0, 0x10(r1)
    frsp f1, f29
    lfs f3, 0xc(r1)
    addi r3, r28, 0x50
    fdivs f5, f0, f30
    lfs f2, 0x2c(r1)
    lfs f0, 0x34(r1)
    addi r4, r1, 0x14
    addi r5, r1, 0x20
    fdivs f4, f3, f31
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    fsubs f3, f5, f26
    fsubs f4, f4, f25
    lfs f5, 0x98(r28)
    fmadds f3, f5, f3, f26
    fmadds f4, f5, f4, f25
    stfs f3, -0x8000(r27)
    stfs f4, -0x8000(r27)
    lfs f4, 0x14(r28)
    lfs f3, 0x18(r28)
    fadds f4, f4, f3
    fmuls f3, f2, f4
    fmuls f2, f1, f4
    fmuls f0, f0, f4
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    lfs f1, 0x1c(r28)
    lfs f0, 0x20(r28)
    fadds f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x18(r1)
    bl PSMTXMultVec
    lfs f1, 0x20(r1)
    addi r3, r1, 0xb8
    addi r4, r1, 0x78
    addi r5, r1, 0x38
    stfs f1, -0x8000(r27)
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    lfs f0, 0x24(r1)
    stfs f0, -0x8000(r27)
    lfs f0, 0x28(r1)
    stfs f0, -0x8000(r27)
    lbz r10, 0xa2(r28)
    lbz r9, 0xa1(r28)
    lbz r0, 0xa0(r28)
    stb r0, -0x8000(r27)
    stb r9, -0x8000(r27)
    stb r10, -0x8000(r27)
    stb r30, -0x8000(r27)
    lfs f2, 0x24(r1)
    lfs f3, 0x28(r1)
    bl GXProject
    lfs f1, 0x10(r1)
    addi r29, r29, 0x1
    lfs f0, 0xc(r1)
    fdivs f2, f1, f30
    fdivs f1, f0, f31
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    fsubs f0, f2, f26
    fsubs f1, f1, f25
    lfs f2, 0x98(r28)
    fmadds f0, f2, f0, f26
    fmadds f1, f2, f1, f25
    stfs f0, -0x8000(r27)
    stfs f1, -0x8000(r27)
lbl_8014EFAC:
    lwz r3, 0x94(r28)
    addi r0, r3, 0x1
    cmplw r29, r0
    blt lbl_8014EDB0
    psq_l f31, 0x1a8(r1), 0, 0
    lfd f31, 0x1a0(r1)
    psq_l f30, 0x198(r1), 0, 0
    lfd f30, 0x190(r1)
    psq_l f29, 0x188(r1), 0, 0
    lfd f29, 0x180(r1)
    psq_l f28, 0x178(r1), 0, 0
    lfd f28, 0x170(r1)
    psq_l f27, 0x168(r1), 0, 0
    lfd f27, 0x160(r1)
    psq_l f26, 0x158(r1), 0, 0
    lfd f26, 0x150(r1)
    psq_l f25, 0x148(r1), 0, 0
    lfd f25, 0x140(r1)
    psq_l f24, 0x138(r1), 0, 0
    lfd f24, 0x130(r1)
    lmw r26, 0x118(r1)
    lwz r0, 0x1b4(r1)
    mtlr r0
    addi r1, r1, 0x1b0
    blr
}

asm void fn_8014F010() {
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
    stmw r26, 0x88(r1)
    mr r28, r3
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetInvViewingMtxPtr
    addi r4, r1, 0x2c
    bl PSMTXCopy
    lwz r4, 0x94(r28)
    lis r8, 0x4330
    lbz r7, 0x9f(r28)
    li r3, 0x98
    stw r4, 0x64(r1)
    addi r0, r4, 0x1
    lbz r6, 0xa3(r28)
    rlwinm r5, r0, 1, 16, 30
    stw r8, 0x60(r1)
    li r4, 0x0
    lfd f2, lbl_8027B1D0(r2)
    lfd f0, 0x60(r1)
    lfs f1, lbl_8027B1C0(r2)
    fsubs f0, f0, f2
    stw r7, 0x6c(r1)
    lfs f3, 0x44(r28)
    stw r8, 0x68(r1)
    fdivs f28, f1, f0
    lfd f1, 0x68(r1)
    stw r6, 0x7c(r1)
    stw r8, 0x78(r1)
    lfd f0, 0x78(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x70(r1)
    stfd f0, 0x80(r1)
    lwz r31, 0x74(r1)
    lwz r30, 0x84(r1)
    bl GXBegin
    lfs f29, lbl_8027B1C4(r2)
    li r29, 0x0
    lfd f30, lbl_8027B1D8(r2)
    lis r26, 0x4330
    lfs f31, lbl_8027B1C8(r2)
    lis r27, 0xcc01
    b lbl_8014F290
lbl_8014F0F4:
    xoris r0, r29, 0x8000
    lfs f4, 0x14(r28)
    stw r0, 0x84(r1)
    addi r3, r1, 0x2c
    lwz r7, lbl_8027703C(r13)
    fmuls f0, f31, f4
    stw r26, 0x80(r1)
    addi r4, r1, 0x8
    addi r5, r1, 0x14
    lfd f1, 0x80(r1)
    stfs f31, 0x28(r1)
    fsubs f1, f1, f30
    fmuls f1, f28, f1
    fmuls f1, f29, f1
    fctiwz f1, f1
    stfd f1, 0x78(r1)
    lwz r6, 0x7c(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r6, r6, 2, 16, 29
    lfsx f2, r7, r6
    rlwinm r0, r0, 2, 16, 29
    lfsx f3, r7, r0
    fmuls f1, f2, f4
    stfs f2, 0x24(r1)
    fmuls f2, f3, f4
    stfs f3, 0x20(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSMTXMultVecSR
    lfs f2, 0x5c(r28)
    addi r3, r1, 0x2c
    lfs f0, 0x14(r1)
    addi r4, r1, 0x8
    stfs f2, 0x8(r1)
    addi r5, r1, 0x14
    fadds f5, f0, f2
    lfs f1, 0x18(r1)
    lfs f2, 0x6c(r28)
    lfs f0, 0x1c(r1)
    stfs f2, 0xc(r1)
    fadds f4, f1, f2
    lfs f2, 0x20(r1)
    lfs f6, 0x7c(r28)
    lfs f1, 0x24(r1)
    fadds f3, f0, f6
    stfs f6, 0x10(r1)
    frsp f0, f31
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f5, -0x8000(r27)
    lfs f3, 0x18(r1)
    stfs f3, -0x8000(r27)
    lfs f3, 0x1c(r1)
    stfs f3, -0x8000(r27)
    lbz r7, 0x9e(r28)
    lbz r6, 0x9d(r28)
    lbz r0, 0x9c(r28)
    stb r0, -0x8000(r27)
    stb r6, -0x8000(r27)
    stb r7, -0x8000(r27)
    stb r31, -0x8000(r27)
    lfs f4, 0x14(r28)
    lfs f3, 0x18(r28)
    fadds f3, f4, f3
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSMTXMultVecSR
    lfs f2, 0x5c(r28)
    addi r29, r29, 0x1
    lfs f0, 0x14(r1)
    stfs f2, 0x8(r1)
    fadds f2, f0, f2
    lfs f1, 0x18(r1)
    lfs f3, 0x6c(r28)
    lfs f0, 0x1c(r1)
    stfs f3, 0xc(r1)
    fadds f1, f1, f3
    lfs f3, 0x7c(r28)
    fadds f0, f0, f3
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f2, -0x8000(r27)
    lfs f0, 0x18(r1)
    stfs f0, -0x8000(r27)
    lfs f0, 0x1c(r1)
    stfs f0, -0x8000(r27)
    lbz r4, 0xa2(r28)
    lbz r3, 0xa1(r28)
    lbz r0, 0xa0(r28)
    stb r0, -0x8000(r27)
    stb r3, -0x8000(r27)
    stb r4, -0x8000(r27)
    stb r30, -0x8000(r27)
lbl_8014F290:
    lwz r3, 0x94(r28)
    addi r0, r3, 0x1
    cmplw r29, r0
    blt lbl_8014F0F4
    psq_l f31, 0xd8(r1), 0, 0
    lfd f31, 0xd0(r1)
    psq_l f30, 0xc8(r1), 0, 0
    lfd f30, 0xc0(r1)
    psq_l f29, 0xb8(r1), 0, 0
    lfd f29, 0xb0(r1)
    psq_l f28, 0xa8(r1), 0, 0
    lfd f28, 0xa0(r1)
    lmw r26, 0x88(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void fn_8014F2D4() {
    nofralloc
    stwu r1, -0x1e0(r1)
    mflr r0
    stw r0, 0x1e4(r1)
    stfd f31, 0x1d0(r1)
    psq_st f31, 0x1d8(r1), 0, 0
    stfd f30, 0x1c0(r1)
    psq_st f30, 0x1c8(r1), 0, 0
    stfd f29, 0x1b0(r1)
    psq_st f29, 0x1b8(r1), 0, 0
    stfd f28, 0x1a0(r1)
    psq_st f28, 0x1a8(r1), 0, 0
    stfd f27, 0x190(r1)
    psq_st f27, 0x198(r1), 0, 0
    stfd f26, 0x180(r1)
    psq_st f26, 0x188(r1), 0, 0
    stfd f25, 0x170(r1)
    psq_st f25, 0x178(r1), 0, 0
    stfd f24, 0x160(r1)
    psq_st f24, 0x168(r1), 0, 0
    stmw r26, 0x148(r1)
    mr r28, r3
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
    lfs f1, 0x5c(r28)
    addi r3, r1, 0xe8
    addi r4, r1, 0xa8
    addi r5, r1, 0x68
    stfs f1, 0x20(r1)
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    lfs f2, 0x6c(r28)
    stfs f2, 0x24(r1)
    lfs f3, 0x7c(r28)
    stfs f3, 0x28(r1)
    bl GXProject
    lwz r4, 0x94(r28)
    lis r8, 0x4330
    lbz r7, 0x9f(r28)
    li r3, 0x98
    stw r4, 0x11c(r1)
    addi r0, r4, 0x1
    lbz r6, 0xa3(r28)
    rlwinm r5, r0, 1, 16, 30
    stw r8, 0x118(r1)
    li r4, 0x0
    lfd f3, lbl_8027B1D0(r2)
    lfd f0, 0x118(r1)
    lfs f5, 0x10(r1)
    lfs f1, lbl_8027B1E0(r2)
    fsubs f2, f0, f3
    lfs f4, lbl_8027B1C0(r2)
    fdivs f25, f5, f1
    lfs f6, 0xc(r1)
    lfs f5, lbl_8027B1E4(r2)
    stw r7, 0x124(r1)
    lfs f7, 0x44(r28)
    stw r8, 0x120(r1)
    lfd f0, 0x120(r1)
    fdivs f24, f6, f5
    stw r6, 0x134(r1)
    stw r8, 0x130(r1)
    fsubs f1, f0, f3
    lfd f0, 0x130(r1)
    fdivs f26, f4, f2
    fsubs f0, f0, f3
    fmuls f1, f1, f7
    fmuls f0, f0, f7
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x128(r1)
    stfd f0, 0x138(r1)
    lwz r31, 0x12c(r1)
    lwz r30, 0x13c(r1)
    bl GXBegin
    lfs f27, lbl_8027B1C4(r2)
    li r29, 0x0
    lfd f28, lbl_8027B1D8(r2)
    lis r26, 0x4330
    lfs f29, lbl_8027B1C8(r2)
    lis r27, 0xcc01
    lfs f30, lbl_8027B1E0(r2)
    lfs f31, lbl_8027B1E4(r2)
    b lbl_8014F694
lbl_8014F448:
    xoris r0, r29, 0x8000
    lfs f4, 0x14(r28)
    stw r0, 0x13c(r1)
    addi r3, r1, 0x38
    lwz r7, lbl_8027703C(r13)
    fmuls f0, f29, f4
    stw r26, 0x138(r1)
    addi r4, r1, 0x14
    addi r5, r1, 0x20
    lfd f1, 0x138(r1)
    stfs f29, 0x34(r1)
    fsubs f1, f1, f28
    fmuls f1, f26, f1
    fmuls f1, f27, f1
    fctiwz f1, f1
    stfd f1, 0x130(r1)
    lwz r6, 0x134(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r6, r6, 2, 16, 29
    lfsx f2, r7, r6
    rlwinm r0, r0, 2, 16, 29
    lfsx f3, r7, r0
    fmuls f1, f2, f4
    stfs f2, 0x30(r1)
    fmuls f2, f3, f4
    stfs f3, 0x2c(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSMTXMultVecSR
    lfs f1, 0x5c(r28)
    addi r3, r1, 0xe8
    lfs f0, 0x20(r1)
    addi r4, r1, 0xa8
    stfs f1, 0x14(r1)
    addi r5, r1, 0x68
    fadds f1, f0, f1
    lfs f2, 0x24(r1)
    lfs f3, 0x6c(r28)
    addi r6, r1, 0x10
    lfs f0, 0x28(r1)
    addi r7, r1, 0xc
    stfs f3, 0x18(r1)
    fadds f2, f2, f3
    addi r8, r1, 0x8
    lfs f3, 0x7c(r28)
    fadds f0, f0, f3
    stfs f3, 0x1c(r1)
    stfs f1, 0x20(r1)
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    stfs f1, -0x8000(r27)
    lfs f0, 0x24(r1)
    stfs f0, -0x8000(r27)
    lfs f0, 0x28(r1)
    stfs f0, -0x8000(r27)
    lbz r10, 0x9e(r28)
    lbz r9, 0x9d(r28)
    lbz r0, 0x9c(r28)
    stb r0, -0x8000(r27)
    stb r9, -0x8000(r27)
    stb r10, -0x8000(r27)
    stb r31, -0x8000(r27)
    lfs f2, 0x24(r1)
    lfs f3, 0x28(r1)
    bl GXProject
    lfs f0, 0x10(r1)
    addi r3, r1, 0x38
    lfs f3, 0xc(r1)
    addi r4, r1, 0x14
    fdivs f5, f0, f30
    lfs f2, 0x2c(r1)
    lfs f1, 0x30(r1)
    addi r5, r1, 0x20
    fdivs f4, f3, f31
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    fsubs f3, f5, f25
    fsubs f4, f4, f24
    lfs f5, 0x98(r28)
    frsp f0, f29
    fmadds f3, f5, f3, f25
    fmadds f4, f5, f4, f24
    stfs f3, -0x8000(r27)
    stfs f4, -0x8000(r27)
    lfs f4, 0x14(r28)
    lfs f3, 0x18(r28)
    fadds f3, f4, f3
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSMTXMultVecSR
    lfs f1, 0x5c(r28)
    addi r3, r1, 0xe8
    lfs f0, 0x20(r1)
    addi r4, r1, 0xa8
    stfs f1, 0x14(r1)
    addi r5, r1, 0x68
    fadds f1, f0, f1
    lfs f2, 0x24(r1)
    lfs f3, 0x6c(r28)
    addi r6, r1, 0x10
    lfs f0, 0x28(r1)
    addi r7, r1, 0xc
    stfs f3, 0x18(r1)
    fadds f2, f2, f3
    addi r8, r1, 0x8
    lfs f3, 0x7c(r28)
    fadds f0, f0, f3
    stfs f3, 0x1c(r1)
    stfs f1, 0x20(r1)
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    stfs f1, -0x8000(r27)
    lfs f0, 0x24(r1)
    stfs f0, -0x8000(r27)
    lfs f0, 0x28(r1)
    stfs f0, -0x8000(r27)
    lbz r10, 0xa2(r28)
    lbz r9, 0xa1(r28)
    lbz r0, 0xa0(r28)
    stb r0, -0x8000(r27)
    stb r9, -0x8000(r27)
    stb r10, -0x8000(r27)
    stb r30, -0x8000(r27)
    lfs f2, 0x24(r1)
    lfs f3, 0x28(r1)
    bl GXProject
    lfs f1, 0x10(r1)
    addi r29, r29, 0x1
    lfs f0, 0xc(r1)
    fdivs f2, f1, f30
    fdivs f1, f0, f31
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    fsubs f0, f2, f25
    fsubs f1, f1, f24
    lfs f2, 0x98(r28)
    fmadds f0, f2, f0, f25
    fmadds f1, f2, f1, f24
    stfs f0, -0x8000(r27)
    stfs f1, -0x8000(r27)
lbl_8014F694:
    lwz r3, 0x94(r28)
    addi r0, r3, 0x1
    cmplw r29, r0
    blt lbl_8014F448
    psq_l f31, 0x1d8(r1), 0, 0
    lfd f31, 0x1d0(r1)
    psq_l f30, 0x1c8(r1), 0, 0
    lfd f30, 0x1c0(r1)
    psq_l f29, 0x1b8(r1), 0, 0
    lfd f29, 0x1b0(r1)
    psq_l f28, 0x1a8(r1), 0, 0
    lfd f28, 0x1a0(r1)
    psq_l f27, 0x198(r1), 0, 0
    lfd f27, 0x190(r1)
    psq_l f26, 0x188(r1), 0, 0
    lfd f26, 0x180(r1)
    psq_l f25, 0x178(r1), 0, 0
    lfd f25, 0x170(r1)
    psq_l f24, 0x168(r1), 0, 0
    lfd f24, 0x160(r1)
    lmw r26, 0x148(r1)
    lwz r0, 0x1e4(r1)
    mtlr r0
    addi r1, r1, 0x1e0
    blr
}

asm void fn_8014F6F8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    li r4, 0x0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    lwz r31, 0x2c(r3)
    lwz r3, 0x4(r31)
    bl fn_80147F94
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8014F7F0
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
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_8014F7E4
    mr r3, r31
    bl fn_8014F2D4
    b lbl_8014F85C
lbl_8014F7E4:
    mr r3, r31
    bl fn_8014EC4C
    b lbl_8014F85C
lbl_8014F7F0:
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
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_8014F854
    mr r3, r31
    bl fn_8014F010
    b lbl_8014F85C
lbl_8014F854:
    mr r3, r31
    bl fn_8014E9E8
lbl_8014F85C:
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8014F880() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    li r31, 0x0
    stw r30, 0x28(r1)
    mr r30, r3
    beq lbl_8014F8F4
    clrlwi. r0, r4, 31
    beq lbl_8014F8BC
    lwz r3, 0xc(r30)
    bl fn_801D7E68
    li r3, 0x1
    b lbl_8014FC68
lbl_8014F8BC:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8014F8EC
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_8014F8EC
    lwz r3, 0xc(r30)
    bl fn_801D7E68
    bl TskReciveMsg
    li r3, 0x1
    b lbl_8014FC68
lbl_8014F8EC:
    li r3, 0x0
    b lbl_8014FC68
lbl_8014F8F4:
    addi r3, r30, 0x4
    bl fn_80148418
    cmpwi r3, 0x0
    beq lbl_8014F90C
    li r3, 0x0
    b lbl_8014FC68
lbl_8014F90C:
    lwz r0, 0x8(r30)
    cmpwi r0, 0x1
    beq lbl_8014FB58
    bge lbl_8014F928
    cmpwi r0, 0x0
    bge lbl_8014F93C
    b lbl_8014FC64
lbl_8014F928:
    cmpwi r0, 0xf2
    bge lbl_8014FC64
    cmpwi r0, 0xf0
    bge lbl_8014FC50
    b lbl_8014FC64
lbl_8014F93C:
    lwz r3, 0x10(r30)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    li r0, 0x2
    xoris r3, r3, 0x8000
    lfs f3, 0x24(r30)
    stw r3, 0x24(r1)
    addi r3, r30, 0x34
    lfs f2, 0x14(r30)
    addi r4, r1, 0x14
    lfs f1, 0x28(r30)
    addi r5, r30, 0x24
    lfs f0, 0x18(r30)
    fsubs f5, f3, f2
    lfs f3, 0x2c(r30)
    li r6, 0x0
    lfs f2, 0x1c(r30)
    fsubs f4, f1, f0
    lfs f1, 0x30(r30)
    lfs f0, 0x20(r30)
    fsubs f2, f3, f2
    lfd f3, lbl_8027B1D8(r2)
    fsubs f1, f1, f0
    lfd f0, 0x20(r1)
    stfs f5, 0x14(r1)
    fsubs f0, f0, f3
    lfs f5, lbl_8027B1C8(r2)
    stfs f4, 0x18(r1)
    lfs f3, lbl_8027B1F0(r2)
    stfs f2, 0x1c(r1)
    stfs f1, 0x20(r1)
    mtctr r0
lbl_8014F9BC:
    lfs f6, 0x0(r3)
    fcmpu cr0, f6, f5
    beq lbl_8014FA20
    lfs f2, lbl_8027B1E8(r2)
    fabs f7, f6
    lfs f1, lbl_8027B1EC(r2)
    fdivs f4, f2, f0
    lfs f2, 0x0(r4)
    fdivs f1, f1, f0
    fmuls f2, f4, f2
    fmuls f2, f2, f1
    fabs f1, f2
    fcmpo cr0, f7, f1
    ble lbl_8014FA10
    fcmpo cr0, f6, f5
    bge lbl_8014FA08
    fneg f1, f2
    stfs f1, 0x0(r3)
    b lbl_8014FA20
lbl_8014FA08:
    stfs f2, 0x0(r3)
    b lbl_8014FA20
lbl_8014FA10:
    fcmpo cr0, f6, f5
    bge lbl_8014FA20
    fneg f1, f6
    stfs f1, 0x0(r3)
lbl_8014FA20:
    lfs f1, 0x0(r4)
    lfs f2, 0x0(r3)
    fdivs f1, f1, f0
    fmuls f2, f3, f2
    fnmsubs f1, f2, f0, f1
    stfs f1, 0x0(r5)
    lfs f6, 0x4(r3)
    fcmpu cr0, f6, f5
    beq lbl_8014FA9C
    lfs f2, lbl_8027B1E8(r2)
    fabs f7, f6
    lfs f1, lbl_8027B1EC(r2)
    fdivs f4, f2, f0
    lfs f2, 0x4(r4)
    fdivs f1, f1, f0
    fmuls f2, f4, f2
    fmuls f2, f2, f1
    fabs f1, f2
    fcmpo cr0, f7, f1
    ble lbl_8014FA8C
    fcmpo cr0, f6, f5
    bge lbl_8014FA84
    fneg f1, f2
    stfs f1, 0x4(r3)
    b lbl_8014FA9C
lbl_8014FA84:
    stfs f2, 0x4(r3)
    b lbl_8014FA9C
lbl_8014FA8C:
    fcmpo cr0, f6, f5
    bge lbl_8014FA9C
    fneg f1, f6
    stfs f1, 0x4(r3)
lbl_8014FA9C:
    lfs f1, 0x4(r4)
    addi r4, r4, 0x8
    lfs f2, 0x4(r3)
    addi r3, r3, 0x8
    fdivs f1, f1, f0
    addi r6, r6, 0x1
    fmuls f2, f3, f2
    fnmsubs f1, f2, f0, f1
    stfs f1, 0x4(r5)
    addi r5, r5, 0x8
    bdnz lbl_8014F9BC
    lfs f2, 0x48(r30)
    lfs f1, 0x44(r30)
    lfs f4, 0x4c(r30)
    lfs f3, lbl_8027B1C8(r2)
    fsubs f6, f2, f1
    fcmpu cr0, f4, f3
    beq lbl_8014FB38
    lfs f2, lbl_8027B1E8(r2)
    fabs f5, f4
    lfs f1, lbl_8027B1EC(r2)
    fdivs f2, f2, f0
    fdivs f1, f1, f0
    fmuls f2, f6, f2
    fmuls f2, f2, f1
    fabs f1, f2
    fcmpo cr0, f5, f1
    ble lbl_8014FB28
    fcmpo cr0, f4, f3
    bge lbl_8014FB20
    fneg f1, f2
    stfs f1, 0x4c(r30)
    b lbl_8014FB38
lbl_8014FB20:
    stfs f2, 0x4c(r30)
    b lbl_8014FB38
lbl_8014FB28:
    fcmpo cr0, f6, f3
    bge lbl_8014FB38
    fneg f1, f4
    stfs f1, 0x4c(r30)
lbl_8014FB38:
    fdivs f1, f6, f0
    lfs f3, lbl_8027B1F0(r2)
    lfs f2, 0x4c(r30)
    li r0, 0x1
    fmuls f2, f3, f2
    fnmsubs f0, f2, f0, f1
    stfs f0, 0x48(r30)
    stw r0, 0x8(r30)
lbl_8014FB58:
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_8014FB94
    lwz r3, 0x80(r30)
    cmplwi r3, 0x0
    beq lbl_8014FB94
    addi r4, r30, 0x84
    addi r5, r1, 0x8
    bl PSMTXMultVec
    lfs f0, 0x8(r1)
    stfs f0, 0x5c(r30)
    lfs f0, 0xc(r1)
    stfs f0, 0x6c(r30)
    lfs f0, 0x10(r1)
    stfs f0, 0x7c(r30)
lbl_8014FB94:
    lfs f1, 0x14(r30)
    lfs f0, 0x24(r30)
    fadds f0, f1, f0
    stfs f0, 0x14(r30)
    lfs f1, 0x18(r30)
    lfs f0, 0x28(r30)
    fadds f0, f1, f0
    stfs f0, 0x18(r30)
    lfs f1, 0x1c(r30)
    lfs f0, 0x2c(r30)
    fadds f0, f1, f0
    stfs f0, 0x1c(r30)
    lfs f1, 0x20(r30)
    lfs f0, 0x30(r30)
    fadds f0, f1, f0
    stfs f0, 0x20(r30)
    lfs f1, 0x24(r30)
    lfs f0, 0x34(r30)
    fadds f0, f1, f0
    stfs f0, 0x24(r30)
    lfs f1, 0x28(r30)
    lfs f0, 0x38(r30)
    fadds f0, f1, f0
    stfs f0, 0x28(r30)
    lfs f1, 0x2c(r30)
    lfs f0, 0x3c(r30)
    fadds f0, f1, f0
    stfs f0, 0x2c(r30)
    lfs f1, 0x30(r30)
    lfs f0, 0x40(r30)
    fadds f0, f1, f0
    stfs f0, 0x30(r30)
    lfs f1, 0x44(r30)
    lfs f0, 0x48(r30)
    fadds f0, f1, f0
    stfs f0, 0x44(r30)
    lfs f1, 0x48(r30)
    lfs f0, 0x4c(r30)
    fadds f0, f1, f0
    stfs f0, 0x48(r30)
    lwz r3, 0x10(r30)
    subic. r0, r3, 0x1
    stw r0, 0x10(r30)
    bgt lbl_8014FC64
    li r0, 0xf0
    stw r0, 0x8(r30)
    b lbl_8014FC64
lbl_8014FC50:
    lwz r3, 0xc(r30)
    bl fn_801D7E68
    li r0, -0x1
    li r31, 0x1
    stw r0, 0x8(r30)
lbl_8014FC64:
    mr r3, r31
lbl_8014FC68:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void call_zz_80014968_5() {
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

asm void fn_8014FCA0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r6, fn_8014F880@ha
    stw r0, 0x24(r1)
    addi r0, r6, fn_8014F880@l
    stmw r27, 0xc(r1)
    mr r29, r5
    mr r27, r3
    mr r28, r4
    mr r4, r0
    li r3, 0x10
    lwz r5, lbl_8027737C(r13)
    bl fn_80014F24
    mr. r30, r3
    bne lbl_8014FCE4
    li r3, 0x0
    b lbl_8014FDDC
lbl_8014FCE4:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_8014F6F8@ha
    li r5, 0x19
    addi r4, r4, fn_8014F6F8@l
    mr r31, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, call_zz_80014968_5@ha
    mr r3, r31
    addi r5, r4, call_zz_80014968_5@l
    mr r6, r30
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r30
    li r4, 0x0
    li r5, 0xa4
    bl memset
    stw r31, 0xc(r30)
    li r6, 0x0
    lfs f0, lbl_8027B1EC(r2)
    li r5, 0x1
    stw r27, 0x4(r30)
    li r4, 0x14
    li r0, -0x1
    addi r3, r30, 0x50
    stw r6, 0x8(r30)
    lfs f1, 0x0(r28)
    stfs f1, 0x14(r30)
    lfs f1, 0x4(r28)
    stfs f1, 0x18(r30)
    lfs f1, 0x8(r28)
    stfs f1, 0x1c(r30)
    lfs f1, 0xc(r28)
    stfs f1, 0x20(r30)
    lfs f1, 0x0(r29)
    stfs f1, 0x24(r30)
    lfs f1, 0x4(r29)
    stfs f1, 0x28(r30)
    lfs f1, 0x8(r29)
    stfs f1, 0x2c(r30)
    lfs f1, 0xc(r29)
    stfs f1, 0x30(r30)
    stfs f0, 0x44(r30)
    stw r5, 0x90(r30)
    stw r4, 0x94(r30)
    stfs f0, 0x98(r30)
    stw r0, 0x9c(r30)
    stw r0, 0xa0(r30)
    bl PSMTXIdentity
    lfs f1, lbl_8027B1EC(r2)
    mr r3, r30
    lfs f0, lbl_8027B1C8(r2)
    stfs f1, 0x50(r30)
    stfs f0, 0x60(r30)
    stfs f0, 0x70(r30)
    stfs f0, 0x5c(r30)
    stfs f0, 0x6c(r30)
    stfs f0, 0x7c(r30)
lbl_8014FDDC:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (09/10/26 22:27) — T5.58: C del port de code_8014cb78.c, escrito desde el asm. Dos efectos de personaje con el
 * esquema de los de code_80103550.c: una tarea de un pool de tareas (fn_80014F24, prioridad 0x10) y un GObj 0x8000 (p_link
 * 0x1E, gx_link 0x19) que la lleva como datos de usuario (tipo 0x70) con un liberador. La tarea muere solo a través de su
 * GObj: en 0xF1 lo borra (fn_801D7E68) y el liberador la devuelve a su pool. Si el liberador fuera stub, la tarea
 * sobreviviría al GObj y lo volvería a borrar ya reasignado (la doble liberación de T5.54): por eso van con su creador.
 *  - fn_8014E818 (creador; lo llama fn_800E7170, 0x2A/01 de la VM), su tarea fn_8014E17C, su dibujo fn_8014DC18 y su
 *    liberador fn_8014E7D0. T (0x58 B): +0x0 flags, +0x4 estado, +0x8 GObj, +0xC centinela de los nodos {+0xC dueño = 1,
 *    +0x10 último, +0x14 primero}, +0x24 personaje, +0x28 su modelo (+0x110), +0x2C su acción (+0x23C; -1 sin él),
 *    +0x34 nº de nodos (s16), +0x36 a·b y +0x3C b (s16), +0x48 = +0x36, +0x4C y +0x54 = 1.0. Nodos de 0x340 B del pool
 *    lbl_80277334 (lista libre: +0 siguiente; el dato empieza en +4 y su enlace {dueño, anterior, siguiente} en +8).
 *  - fn_8014FCA0 (creador) y su liberador call_zz_80014968_5 (envoltorio de TskFree).
 * Los dibujos (fn_8014DC18 y sus fn_8014CB78/CF80/D41C) tienen C desde T5.59; la tarea de fn_8014FCA0, aún no. */
#include "game/gobj.h"
#include "game/tsk.h"
#include <string.h>

extern gu32 lbl_80277334;          /* pool de nodos de fn_8014E818 (cabeza de la lista libre en +0) */
extern gu32 lbl_80277368;          /* pool de tareas de fn_8014E818 */
extern const gf32 lbl_8027B190;    /* 1.0 */

void* fn_80014F24(int prio, void* fn, void* pool);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void fn_8014DC18(void* gobj, int pass);
s32 fn_8014E17C(void* data, int msg);
void fn_8014E7D0(void* data);
void* fn_8014E818(void* chr, u32 flags, s32 n, u32 a, u32 b);
void call_zz_80014968_5(void* data);

#define W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)

/* RKO (10/10/26 13:55) — T5.59: la estela de fn_8014E818 sin textura (fn_8014CB78) y con la textura del efecto
 * (fn_8014CF80), desde el asm; las dibuja fn_8014DC18. Una tira de triángulos (GXBegin 0x98, VAT 0) por cada pareja de
 * nodos seguidos de la lista de T (enlaces desde T+0x14: +0 nodo, +8 siguiente; T+0x34 nodos, s16), con 2·T+0x38
 * vértices: para cada punto i del anillo (desde la posición T+0x3A + 1 si el anillo está lleno, T+0x38 = T+0x36; si
 * no, desde 1; avanza módulo T+0x36 con divw), un vértice del nodo a y otro del siguiente b, cada uno con su punto
 * acercado al del nodo «adelantado» c (T+0x3E enlaces por delante del primero) con el peso w:
 *  - con 0x04000000 en T+0x0, w = u·(1 − T+0x54) + 1, con u de 0 a 1 en la primera mitad y de 1 a 0 en la segunda;
 *  - si no, w = (1 − i/(n−1))·(1 − T+0x54);
 * color = RGB del nodo (+0x338) y alfa = fctiwz(T+0x4C · +0x33B), por i/(n−1) con 0x40000; 0 en el último punto con
 * 0x20000. Con textura (fn_8014CF80), tras el color s = i/(n−1) y t = +0x33C del nodo. Las sumas y productos con el
 * orden de frA (NaN como Gekko); los int → float del asm (0x4330…) son las conversiones de C. */
#include "guest/ppcfp.h"
#include "guest/ppcint.h"

void GXBegin(int type, int vtxfmt, u16 nverts);
void fn_8014CB78(void* t);
void fn_8014CF80(void* t);

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void trail_fifo_u8(u8 v) { gxfifo_u8(v); }
static void trail_fifo_f32(f32 v) { gxfifo_f32(v); }

#define TR_U32(a, o) (DP(gu32, (u32)(a) + (u32)(o))->v)
#define TR_U8(a, o) (DP(gu8, (u32)(a) + (u32)(o))->v)
#define TR_F32(a, o) (DP(gf32, (u32)(a) + (u32)(o))->v)
/* punto k del anillo del nodo n (0xC B desde +0x34), en 32 bits como el asm */
#define TR_PT(n, k) ((u32)(n) + (u32)(k) * 0xCu + 0x34u)

/* un vértice: posición p + w·(c − p), color del nodo con alfa a y, con textura, (s, nodo+0x33C) */
static void trail_vtx(u32 node, u32 p, u32 c, f32 w, s32 a, s32 tex, f32 s) {
    f32 px = TR_F32(p, 0), py = TR_F32(p, 4), pz = TR_F32(p, 8);

    trail_fifo_f32(PPC_FMADDS(w, TR_F32(c, 0) - px, px));
    trail_fifo_f32(PPC_FMADDS(w, TR_F32(c, 4) - py, py));
    trail_fifo_f32(PPC_FMADDS(w, TR_F32(c, 8) - pz, pz));
    trail_fifo_u8(TR_U8(node, 0x338));
    trail_fifo_u8(TR_U8(node, 0x339));
    trail_fifo_u8(TR_U8(node, 0x33A));
    trail_fifo_u8((u8)a);
    if (tex) {
        trail_fifo_f32(s);
        trail_fifo_f32(TR_F32(node, 0x33C));
    }
}

/* peso w del punto i de n hacia el nodo adelantado (ver arriba) */
static f32 trail_weight(u8* t, u32 f, s32 i, s32 n) {
    f32 one = lbl_8027B190.v;

    if (f & 0x04000000) {
        s32 h = n / 2;
        f32 u;

        if (i < h) {
            u = (f32)i / (f32)(h - 1);
        } else {
            u = one - (f32)(i - h) / (f32)(h - 1);
        }
        return PPC_FMADDS(u, one - F32(t, 0x54), one);
    }
    return PPC_FMULS(one - (f32)i / (f32)(n - 1), one - F32(t, 0x54));
}

/* alfas de los nodos a y b en el punto i de n: fctiwz(T+0x4C · +0x33B) (por i/(n−1) con 0x40000); 0 en el último con
 * 0x20000 */
static void trail_alpha(u8* t, u32 f, s32 i, s32 n, u32 a, u32 b, s32* aa, s32* ab) {
    if (f & 0x40000) {
        f32 q = (f32)i / (f32)(n - 1);
        f32 xa = PPC_FMULS((f32)TR_U8(a, 0x33B), q);
        f32 xb = PPC_FMULS((f32)TR_U8(b, 0x33B), q);

        *aa = PPC_FCTIWZ(PPC_FMULS(F32(t, 0x4C), xa));
        *ab = PPC_FCTIWZ(PPC_FMULS(F32(t, 0x4C), xb));
    } else {
        *aa = PPC_FCTIWZ(PPC_FMULS((f32)TR_U8(a, 0x33B), F32(t, 0x4C)));
        *ab = PPC_FCTIWZ(PPC_FMULS((f32)TR_U8(b, 0x33B), F32(t, 0x4C)));
    }
    if ((f & 0x20000) && i >= n - 1) {
        *ab = 0;
        *aa = 0;
    }
}

/* primer punto del anillo (T+0x3A + 1 módulo T+0x36 si está lleno; si no, 1) y nodo adelantado (T+0x3E enlaces por
 * delante del primero, T+0x14) */
static s32 trail_start(u8* t, u32* ahead) {
    s32 start, skip;
    u32 l;

    if (S16(t, 0x38) == S16(t, 0x36)) {
        start = PPC_MODW(S16(t, 0x3A) + 1, S16(t, 0x36));
    } else {
        start = 1;
    }
    skip = S16(t, 0x3E);
    l = W32(t, 0x14);
    if (skip > 0) {
        s32 j;

        for (j = 0; j < skip; j++) l = TR_U32(l, 0x8);
    }
    *ahead = TR_U32(l, 0x0);
    return start;
}

static void eft_trail_draw(u8* t, s32 tex) {
    s32 start, seg;
    u32 link, ahead;

    start = trail_start(t, &ahead);
    link = W32(t, 0x14);
    for (seg = 0; seg < S16(t, 0x34) - 1; seg++) {
        u32 b = TR_U32(TR_U32(link, 0x8), 0x0);
        u32 a = TR_U32(link, 0x0);
        s32 k = start;
        s32 i;

        GXBegin(0x98, 0, (u16)((u32)S16(t, 0x38) << 1));
        for (i = 0; i < S16(t, 0x38); i++) {
            s32 n = S16(t, 0x38);
            u32 f = W32(t, 0x0);
            f32 w, s = 0.0f;
            s32 aa, ab;

            w = trail_weight(t, f, i, n);
            trail_alpha(t, f, i, n, a, b, &aa, &ab);
            if (tex) s = (f32)i / (f32)(n - 1);
            trail_vtx(a, TR_PT(a, k), TR_PT(ahead, k), w, aa, tex, s);
            trail_vtx(b, TR_PT(b, k), TR_PT(ahead, k), w, ab, tex, s);
            k = PPC_MODW(k + 1, S16(t, 0x36));
        }
        link = TR_U32(link, 0x8);
    }
}

void fn_8014CB78(void* t) {
    eft_trail_draw((u8*)t, 0);
}

void fn_8014CF80(void* t) {
    eft_trail_draw((u8*)t, 1);
}

/* RKO (10/10/26 14:21) — T5.59: la estela con la copia de pantalla (fn_8014D41C), desde el asm; la dibuja fn_8014DC18
 * con 0x800 en T+0x0. Como fn_8014CB78, pero cada vértice (posición ya acercada al nodo adelantado) lleva, tras el
 * color, con 0x01000000 una coordenada (i/(n−1), tramo·d/T+0x34, con d = distancia entre los dos vértices / 10) y
 * siempre la de la copia de pantalla: su proyección (GXProject con la cámara actual, la proyección y el viewport de GX)
 * entre 640×480 más un desplazamiento: 0.01 en x e y con 0x400000; con 0x800000, 0.01 por la dirección en pantalla
 * del anillo del nodo a (del punto k al k+1 en el primero; si no, del k−1 al k; normalizada salvo longitud 0, con NaN
 * sí); si no, 0. GXProject escribe en la pila (x en r1+0x10, y en +0xC, z en +0x8) y el asm reutiliza los vectores de
 * los vértices (r1+0x20 y r1+0x14) para la dirección. */
extern const gf32 lbl_8027B1A8;  /* 0.01 */
extern const gf32 lbl_8027B1B0;  /* 10.0 */
extern const gf32 lbl_8027B1B4;  /* 640.0 */
extern const gf32 lbl_8027B1B8;  /* 480.0 */
extern const gf32 lbl_8027B1AC;  /* 0.0 */
void GXGetProjectionv(f32* p);
void GXGetViewportv(f32* vp);
void GXProject(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);
f32 PSVECMag(const void* v);
f32 PSVECDistance(const void* va, const void* vb);
void fn_8014D41C(void* tp);

/* fadds con el NaN de frA */
static inline f32 trail_fadds(f32 a, f32 b) { return isnan(a) ? a + a : a + b; }

/* proyectar el punto p (3 floats en RAM de consola) a pantalla en o[0..2] */
static void trail_project(u32 p, const gf32* m, const gf32* pm, const gf32* vp, gf32* o) {
    GXProject(TR_F32(p, 0), TR_F32(p, 4), TR_F32(p, 8), (const void*)m, (const f32*)pm, (const f32*)vp,
              (f32*)(void*)&o[0], (f32*)(void*)&o[1], (f32*)(void*)&o[2]);
}

void fn_8014D41C(void* tp) {
    u8* t = (u8*)tp;
    gf32 mtx[12], proj[7], vp[6];
    gf32 va[3], vb[3], sx, sy, sz;
    f32 one = lbl_8027B190.v;
    s32 start, seg;
    u32 link, ahead;

    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])(void*)mtx);
    GXGetProjectionv((f32*)(void*)proj);
    GXGetViewportv((f32*)(void*)vp);
    start = trail_start(t, &ahead);
    link = W32(t, 0x14);
    for (seg = 0; seg < S16(t, 0x34) - 1; seg++) {
        u32 b = TR_U32(TR_U32(link, 0x8), 0x0);
        u32 a = TR_U32(link, 0x0);
        s32 k = start;
        s32 i;

        GXBegin(0x98, 0, (u16)((u32)S16(t, 0x38) << 1));
        for (i = 0; i < S16(t, 0x38); i++) {
            s32 n = S16(t, 0x38);
            u32 f = W32(t, 0x0);
            f32 w, d, offx, offy;
            s32 aa, ab;

            w = trail_weight(t, f, i, n);
            trail_alpha(t, f, i, n, a, b, &aa, &ab);
            if (f & 0x400000) {
                offx = lbl_8027B1A8.v;
                offy = offx;
            } else if (f & 0x800000) {
                u32 r = a + (u32)k * 0xCu;

                if (i == 0) {
                    trail_project(r + 0x34u, mtx, proj, vp, va);
                    trail_project(r + 0x40u, mtx, proj, vp, vb);
                } else {
                    trail_project(r + 0x28u, mtx, proj, vp, va);
                    trail_project(r + 0x34u, mtx, proj, vp, vb);
                }
                va[0].v = vb[0].v - va[0].v;
                va[1].v = vb[1].v - va[1].v;
                va[2].v = vb[2].v - va[2].v;
                d = PSVECMag((void*)va);
                if (!(lbl_8027B1AC.v == d)) {   /* fcmpu + beq: con NaN se normaliza */
                    f32 q = one / d;

                    va[0].v = PPC_FMULS(va[0].v, q);
                    va[1].v = PPC_FMULS(va[1].v, q);
                    va[2].v = PPC_FMULS(va[2].v, q);
                }
                offx = PPC_FMULS(va[0].v, lbl_8027B1A8.v);
                offy = PPC_FMULS(va[1].v, lbl_8027B1A8.v);
            } else {
                offx = lbl_8027B1AC.v;
                offy = offx;
            }
            {
                u32 pa = TR_PT(a, k), pc = TR_PT(ahead, k), pb = TR_PT(b, k);
                f32 cx = TR_F32(pc, 0), cy = TR_F32(pc, 4), cz = TR_F32(pc, 8), p0;

                p0 = TR_F32(pa, 0);
                va[0].v = PPC_FMADDS(w, cx - p0, p0);
                p0 = TR_F32(pa, 4);
                va[1].v = PPC_FMADDS(w, cy - p0, p0);
                p0 = TR_F32(pa, 8);
                va[2].v = PPC_FMADDS(w, cz - p0, p0);
                p0 = TR_F32(pb, 0);
                vb[0].v = PPC_FMADDS(w, cx - p0, p0);
                p0 = TR_F32(pb, 4);
                vb[1].v = PPC_FMADDS(w, cy - p0, p0);
                p0 = TR_F32(pb, 8);
                vb[2].v = PPC_FMADDS(w, cz - p0, p0);
            }
            d = PSVECDistance((void*)va, (void*)vb) / lbl_8027B1B0.v;
            trail_fifo_f32(va[0].v);
            trail_fifo_f32(va[1].v);
            trail_fifo_f32(va[2].v);
            trail_fifo_u8(TR_U8(a, 0x338));
            trail_fifo_u8(TR_U8(a, 0x339));
            trail_fifo_u8(TR_U8(a, 0x33A));
            trail_fifo_u8((u8)aa);
            GXProject(va[0].v, va[1].v, va[2].v, (void*)mtx, (const f32*)proj, (const f32*)vp, (f32*)(void*)&sx,
                      (f32*)(void*)&sy, (f32*)(void*)&sz);
            if (W32(t, 0x0) & 0x01000000) {
                f32 q = PPC_FMULS(one / (f32)(S16(t, 0x38) - 1), (f32)i);

                trail_fifo_f32(q);
                trail_fifo_f32(PPC_FMULS((f32)seg, d / (f32)S16(t, 0x34)));
            }
            trail_fifo_f32(trail_fadds(sx.v / lbl_8027B1B4.v, offx));
            trail_fifo_f32(trail_fadds(sy.v / lbl_8027B1B8.v, offy));
            trail_fifo_f32(vb[0].v);
            trail_fifo_f32(vb[1].v);
            trail_fifo_f32(vb[2].v);
            trail_fifo_u8(TR_U8(b, 0x338));
            trail_fifo_u8(TR_U8(b, 0x339));
            trail_fifo_u8(TR_U8(b, 0x33A));
            trail_fifo_u8((u8)ab);
            GXProject(vb[0].v, vb[1].v, vb[2].v, (void*)mtx, (const f32*)proj, (const f32*)vp, (f32*)(void*)&sx,
                      (f32*)(void*)&sy, (f32*)(void*)&sz);
            if (W32(t, 0x0) & 0x01000000) {
                f32 q = PPC_FMULS(one / (f32)(S16(t, 0x38) - 1), (f32)i);

                trail_fifo_f32(q);
                trail_fifo_f32(PPC_FMULS((f32)(seg + 1), d / (f32)S16(t, 0x34)));
            }
            trail_fifo_f32(trail_fadds(sx.v / lbl_8027B1B4.v, offx));
            trail_fifo_f32(trail_fadds(sy.v / lbl_8027B1B8.v, offy));
            k = PPC_MODW(k + 1, S16(t, 0x36));
        }
        link = TR_U32(link, 0x8);
    }
}

/* RKO (10/10/26 13:29) — T5.59: el dibujo de fn_8014E818 (fn_8014DC18), desde el asm. Solo en el pase 2 y con el efecto
 * en marcha (T+0x4 ≠ 0) y algún punto en el anillo (T+0x38 ≥ 1, s16): estado de GX del efecto (fn_80147F94 con los flags
 * T+0x0 y el modo 5) y una de cuatro variantes según los flags:
 *  - 0x800 y 0x01000000: textura del efecto (fn_800E592C: T+0x18 → entrada T+0x1C de la tabla en +4, imagen y paleta
 *    T+0x20) y la copia de pantalla (fn_80085B2C(0xB), 320×240, RGBA8) en el mapa 1; posición, color y dos coordenadas
 *    de textura → fn_8014D41C;
 *  - 0x800 solo: la copia de pantalla en el mapa 0; posición, color y una coordenada → fn_8014D41C;
 *  - 0x10000: la textura del efecto; posición, color y una coordenada → fn_8014CF80;
 *  - si no: posición y color → fn_8014CB78.
 * Después, culling 2 (GX_CULL_BACK) y HSD_StateInvalidate(-1). Formatos de vértice del VAT 0: posición f32 xyz, color
 * RGBA8, coordenadas f32 st. El GObj +0x2C se lee antes de mirar el pase, como el asm (sin desreferenciarlo). */
void fn_80147F94(u32 flags, s32 mode);                                  /* hueco: estado de GX de los efectos */
void fn_800E592C(void* tex, s32 img, s32 tlut, s32 map, s32 wrap);     /* eft_main.c */
void* fn_80085B2C(s32 cmd);                                             /* code_800854d0.c */
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXLoadTexObj(void* obj, u32 id);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac);
void GXSetCullMode(s32 mode);
void HSD_StateInvalidate(int mask);
void fn_8014CB78(void* t);
void fn_8014CF80(void* t);
void fn_8014D41C(void* t);

/* textura del efecto: entrada T+0x1C de la tabla T+0x18 (punteros desde +4), imagen = paleta = T+0x20 */
static void eft_draw_tex(u8* t) {
    u32 tab = W32(t, 0x18) + ((u32)W32(t, 0x1C) << 2);

    fn_800E592C(DP(void, (DP(gu32, tab + 4u))->v), S32(t, 0x20), S32(t, 0x20), 0, 1);
}

void fn_8014DC18(void* gobj, int pass) {
    u32 ta = W32(gobj, 0x2C);
    u8* t;
    u32 f;

    if ((u32)pass != 2) return;
    t = DP(u8, ta);
    if (S32(t, 0x4) == 0) return;
    if (S16(t, 0x38) < 1) return;
    fn_80147F94(W32(t, 0x0), 5);
    f = W32(t, 0x0);
    if ((f & 0x800) && (f & 0x01000000)) {
        u8 obj[0x20] __attribute__((aligned(8)));

        eft_draw_tex(t);
        GXInitTexObj(obj, fn_80085B2C(0xB), 0x140, 0xF0, 4, 0, 0, 0);
        GXLoadTexObj(obj, 1);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxDesc(0xE, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xE, 1, 4, 0);
        fn_8014D41C(t);
    } else if (f & 0x800) {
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
        fn_8014D41C(t);
    } else if (f & 0x10000) {
        eft_draw_tex(t);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        fn_8014CF80(t);
    } else {
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        fn_8014CB78(t);
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* RKO (09/10/26 22:48) — T5.58: la tarea de fn_8014E818 (fn_8014E17C) y su paso por nodo (fn_8014DF4C), desde el asm.
 * Sin la tarea, el efecto no acababa nunca: no borraba su GObj y al cerrar la escena fn_800E5BC4 libera los pools con
 * la tarea aún enlazada. Nodo (dato p de 0x340 B): +0x10 desplazamiento, +0x1C último punto y +0x28 el anterior, +0x34
 * anillo de puntos (0xC B cada uno), +0x334 matriz del hueco, +0x33C distancia acumulada normalizada. T además: +0x38
 * puntos válidos del anillo, +0x3A posición en el anillo, +0x40 frames de la fase 0, +0x42 cuenta atrás (-1 = sin fin),
 * +0x44 id de evento, +0x48 frames del desvanecido, +0x4C alfa. Sumas y productos con el orden de frA (NaN como Gekko). */
#include "guest/ppcfp.h"
#include "guest/ppcint.h"
#include <math.h>

extern u8 lbl_8022342C[];          /* GameState: +0x54 personaje + 0x3E8, +0x58 id de evento, +0x60 parámetro */
extern const gf32 lbl_8027B1AC;    /* 0.0 */
extern const gf32 lbl_8027B1BC;    /* 0.5: peso de la B-spline cuadrática uniforme */

void PSMTXMultVec(const f32* m, const void* src, void* dst);
f32 PSVECMag(const void* v);
s32 fn_80148418(void);
s32 fn_80148434(void* chr, void* t);
void fn_8014DF4C(void* tp, void* np);

static inline f32 eft_fadds(f32 a, f32 b) { return isnan(a) ? a + a : a + b; }

/* copias lfs/stfs sin aritmética: palabra a palabra */
#define CPY32(d, od, s, os) (W32(d, od) = W32(s, os))

/* paso del nodo n de T: punto nuevo p (estado 1: la matriz +0x334 por el desplazamiento +0x10; si no, el último, +0x1C)
 * y b = T+0x3C puntos de B-spline cuadrática uniforme entre el anterior (+0x28), el último (+0x1C) y p, en u = du, 2·du…
 * (du = 1/b; pesos (1-u)²/2, (1-u)·u + 1/2 y u²/2), escritos en el anillo desde la posición T+0x3A, que avanza módulo T+0x36
 * (divw; las direcciones en 32 bits, también con posiciones negativas). Después p va a la posición siguiente y se desplaza
 * la historia. Cada vuelta lee el nodo antes de escribir el punto y relee T+0x36 y T+0x3C después, como el asm. */
void fn_8014DF4C(void* tp, void* np) {
    u8* t = (u8*)tp;
    u8* n = (u8*)np;
    f32 du, u;
    s32 k, i;
    gf32 p[3];
    u8* q;

    du = lbl_8027B190.v / (f32)S16(t, 0x3C);
    k = S16(t, 0x3A);
    u = du;
    if (S32(t, 0x4) == 1) {
        PSMTXMultVec(DP(f32, W32(n, 0x334)), n + 0x10, (void*)p);
    } else {
        CPY32(p, 0x0, n, 0x1C);
        CPY32(p, 0x4, n, 0x20);
        CPY32(p, 0x8, n, 0x24);
    }
    for (i = 0; i < S16(t, 0x3C); i++) {
        f32 w = lbl_8027B190.v - u;
        f32 a0 = PPC_FMULS(PPC_FMULS(u, u), lbl_8027B1BC.v);
        f32 a1 = PPC_FMADDS(w, u, lbl_8027B1BC.v);
        f32 a2 = PPC_FMULS(PPC_FMULS(w, w), lbl_8027B1BC.v);
        f32 x2 = PPC_FMULS(F32(n, 0x28), a2), y2 = PPC_FMULS(F32(n, 0x2C), a2), z2 = PPC_FMULS(F32(n, 0x30), a2);
        f32 x1 = PPC_FMULS(F32(n, 0x1C), a1), y1 = PPC_FMULS(F32(n, 0x20), a1), z1 = PPC_FMULS(F32(n, 0x24), a1);
        f32 x0 = PPC_FMULS(p[0].v, a0), y0 = PPC_FMULS(p[1].v, a0), z0 = PPC_FMULS(p[2].v, a0);

        q = DP(u8, GADDR(n) + (u32)k * 0xC + 0x34);
        F32(q, 0x0) = eft_fadds(eft_fadds(x2, x1), x0);
        F32(q, 0x4) = eft_fadds(eft_fadds(y2, y1), y0);
        F32(q, 0x8) = eft_fadds(eft_fadds(z2, z1), z0);
        u = eft_fadds(u, du);
        k = PPC_MODW(k + 1, S16(t, 0x36));
    }
    q = DP(u8, GADDR(n) + (u32)k * 0xC + 0x34);
    CPY32(q, 0x0, p, 0x0);
    CPY32(q, 0x4, p, 0x4);
    CPY32(q, 0x8, p, 0x8);
    CPY32(n, 0x28, n, 0x1C);
    CPY32(n, 0x2C, n, 0x20);
    CPY32(n, 0x30, n, 0x24);
    CPY32(n, 0x1C, p, 0x0);
    CPY32(n, 0x20, p, 0x4);
    CPY32(n, 0x24, p, 0x8);
}

/* avance de T+0x3A (módulo T+0x36) y de los puntos válidos T+0x38 (+ T+0x3C, sin pasar de T+0x36) tras pasar cada nodo
 * por fn_8014DF4C (estados 1 y 0xF0 sin el flag 0x200000) */
static void eft_trail_step(u8* t) {
    u32 l;
    u32 o;
    s32 m;

    for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) fn_8014DF4C(t, DP(void, o));
    S16(t, 0x3A) = (s16)PPC_MODW(S16(t, 0x3A) + S16(t, 0x3C), S16(t, 0x36));
    m = S16(t, 0x38);
    if (m < S16(t, 0x36)) {
        S16(t, 0x38) = (s16)(m + S16(t, 0x3C));
        if (S16(t, 0x38) > S16(t, 0x36)) S16(t, 0x38) = S16(t, 0x36);
    }
}

/* tarea de fn_8014E818. Mensajes: 1 → 0xF1; 0x800: sin el flag 0x200 y con el evento 0x3E9, 0xF1 (recibido); si no, solo
 * si va a este personaje (GameState +0x54 = +0x4 del personaje + 0x3E8, comparación con signo) con este id (+0x58 = T+0x44,
 * sin signo): con +0x60 = 0, estado 1 → 0xEF y 0 → 0xF1 (otros, nada); con +0x60 ≠ 0, cuenta atrás = +0x60 y 0xF0 vuelve a
 * 1; recibido → 1. Otros mensajes → 0.
 * Sin mensaje (salvo en 0xF1): fn_80148434 da 1 → 0xEF y 2 → 0xF1. Comprobaciones (en pausa, fn_80148418, no avanza en 0,
 * 1 ni 0xF0): en 0 (con +0x3A = 0) y en 1, si el personaje cambia de modelo (sin el flag 0x100000) o de acción (con el
 * flag 0x2000000), 0xF1 en 0 y 0xEF en 1. Pasos: 0 → primera vez, puntos iniciales y, con el flag 0x10000, distancias
 * acumuladas entre las matrices de los nodos (dos vectores alternos, como el asm); después, la historia de cada nodo y,
 * acabados T+0x40 frames, 1; 1 → rastro (eft_trail_step) y cuenta atrás +0x42 hasta 0 → 0xEF; 0xEF → 0xF0 con la cuenta
 * del desvanecido (+0x48) y el evento a 0; 0xF0 → rastro (sin el flag 0x200000), alfa = cuenta/+0x48 y, al pasar de 0,
 * 0xF1; 0xF1 → borrar el GObj (el liberador libera T), -1 y devolver 1. */
s32 fn_8014E17C(void* data, int msg) {
    u8* t = (u8*)data;
    s32 ret = 0;
    s32 r;
    u32 f, l, o;

    if (msg != 0) {
        u8* c;

        if (msg & 1) {
            S32(t, 0x4) = 0xF1;
            return 1;
        }
        if (!(msg & 0x800)) return 0;
        if (!(W32(t, 0x0) & 0x200) && S32(lbl_8022342C, 0x58) == 0x3E9) {
            S32(t, 0x4) = 0xF1;
            TskReciveMsg();
            return 1;
        }
        if (W32(t, 0x24) == 0) return 0;
        c = DP(u8, W32(t, 0x24));
        if (S32(lbl_8022342C, 0x54) != (s32)(W32(c, 0x4) + 0x3E8)) return 0;
        if (W32(lbl_8022342C, 0x58) != W32(t, 0x44)) return 0;
        r = S32(lbl_8022342C, 0x60);
        if (r == 0) {
            s32 s = S32(t, 0x4);

            if (s == 1) {
                S32(t, 0x4) = 0xEF;
            } else if (s == 0) {
                S32(t, 0x4) = 0xF1;
            }
        } else {
            S16(t, 0x42) = (s16)r;
            if (S32(t, 0x4) == 0xF0) S32(t, 0x4) = 1;
        }
        TskReciveMsg();
        return 1;
    }
    if (S32(t, 0x4) != 0xF1) {
        r = fn_80148434(DP(void, W32(t, 0x24)), t);
        if (r == 1) S32(t, 0x4) = 0xEF;
        if (r == 2) S32(t, 0x4) = 0xF1;
    }
    switch (S32(t, 0x4)) {
    case 0:
        if (fn_80148418() != 0) return 0;
        if (S16(t, 0x3A) != 0) break;
        f = W32(t, 0x0);
        if (!(f & 0x100000) && W32(t, 0x28) != W32(DP(u8, W32(t, 0x24)), 0x110)) {
            S32(t, 0x4) = 0xF1;
            break;
        }
        if ((f & 0x2000000) && S32(t, 0x2C) != S32(DP(u8, W32(t, 0x24)), 0x23C)) S32(t, 0x4) = 0xF1;
        break;
    case 1:
        if (fn_80148418() != 0) return 0;
        if (!(W32(t, 0x0) & 0x100000) && W32(t, 0x28) != W32(DP(u8, W32(t, 0x24)), 0x110)) S32(t, 0x4) = 0xEF;
        if ((W32(t, 0x0) & 0x2000000) && S32(t, 0x2C) != S32(DP(u8, W32(t, 0x24)), 0x23C)) S32(t, 0x4) = 0xEF;
        break;
    case 0xF0:
        if (fn_80148418() != 0) return 0;
        break;
    }

    switch (S32(t, 0x4)) {
    case 0:
        if (S16(t, 0x3A) == 0) {
            S16(t, 0x3A) = 1;
            for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
                u8* p = DP(u8, o);

                PSMTXMultVec(DP(f32, W32(p, 0x334)), p + 0x10, p + 0x1C);
                PSMTXMultVec(DP(f32, W32(p, 0x334)), p + 0x10, p + 0x28);
            }
            if (W32(t, 0x0) & 0x10000) {
                gf32 a[3], b[3];
                f32 sum = lbl_8027B1AC.v, acc;
                u8* m;
                s32 j = 0;

                l = W32(t, 0x14);
                m = DP(u8, W32(DP(u8, W32(DP(u8, l), 0x0)), 0x334));
                CPY32(b, 0x0, m, 0xC);
                CPY32(b, 0x4, m, 0x1C);
                CPY32(b, 0x8, m, 0x2C);
                for (; (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
                    u8* p = DP(u8, o);
                    f32 x, y, z;

                    m = DP(u8, W32(p, 0x334));
                    if (j & 1) { /* a = a - pos y b = pos; |a| */
                        x = a[0].v - F32(m, 0xC);
                        CPY32(b, 0x0, m, 0xC);
                        y = a[1].v - F32(m, 0x1C);
                        CPY32(b, 0x4, m, 0x1C);
                        z = a[2].v - F32(m, 0x2C);
                        CPY32(b, 0x8, m, 0x2C);
                        a[0].v = x;
                        a[1].v = y;
                        a[2].v = z;
                        F32(p, 0x33C) = PSVECMag((void*)a);
                    } else { /* b = b - pos y a = pos; |b| */
                        x = b[0].v - F32(m, 0xC);
                        CPY32(a, 0x0, m, 0xC);
                        y = b[1].v - F32(m, 0x1C);
                        CPY32(a, 0x4, m, 0x1C);
                        z = b[2].v - F32(m, 0x2C);
                        CPY32(a, 0x8, m, 0x2C);
                        b[0].v = x;
                        b[1].v = y;
                        b[2].v = z;
                        F32(p, 0x33C) = PSVECMag((void*)b);
                    }
                    j++;
                    sum = eft_fadds(sum, F32(p, 0x33C));
                }
                acc = lbl_8027B1AC.v;
                for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
                    u8* p = DP(u8, o);

                    acc = eft_fadds(acc, F32(p, 0x33C));
                    F32(p, 0x33C) = acc / sum;
                }
            }
        }
        for (l = W32(t, 0x14); (o = W32(DP(u8, l), 0x0)) != 1; l = W32(DP(u8, l), 0x8)) {
            u8* p = DP(u8, o);

            CPY32(p, 0x28, p, 0x1C);
            CPY32(p, 0x2C, p, 0x20);
            CPY32(p, 0x30, p, 0x24);
            PSMTXMultVec(DP(f32, W32(p, 0x334)), p + 0x10, p + 0x1C);
        }
        r = S16(t, 0x40) - 1;
        S16(t, 0x40) = (s16)r;
        if ((s16)r <= 0) {
            S16(t, 0x3A) = 0;
            S32(t, 0x4) = 1;
        }
        break;
    case 1:
        eft_trail_step(t);
        r = S16(t, 0x42);
        if (r > -1) S16(t, 0x42) = (s16)(r - 1);
        if (S16(t, 0x42) == 0) S32(t, 0x4) = 0xEF;
        break;
    case 0xEF:
        S32(t, 0x4) = 0xF0;
        S16(t, 0x42) = (s16)W32(t, 0x48);
        W32(t, 0x44) = 0;
        /* fallthrough */
    case 0xF0:
        if (!(W32(t, 0x0) & 0x200000)) eft_trail_step(t);
        F32(t, 0x4C) = (f32)S16(t, 0x42) / (f32)S32(t, 0x48);
        r = S16(t, 0x42) - 1;
        S16(t, 0x42) = (s16)r;
        if ((s16)r < 0) S32(t, 0x4) = 0xF1;
        break;
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x8)));
        S32(t, 0x4) = -1;
        ret = 1;
        break;
    }
    return ret;
}

/* liberador de los datos de usuario del GObj de fn_8014E818: devuelve cada nodo de la lista de T (del primero, +0x14,
 * hasta el centinela, dueño 1) a la cabeza de la lista libre del pool (bloque = dueño - 4; el pool se relee en cada
 * vuelta, como el asm) y libera la tarea */
void fn_8014E7D0(void* data) {
    u8* t = (u8*)data;
    u32 l = W32(t, 0x14);
    u32 o;

    while ((o = W32(DP(u8, l), 0x0)) != 1) {
        u8* pool = DP(u8, lbl_80277334.v);

        W32(DP(u8, o - 4), 0x0) = W32(pool, 0x0);
        W32(pool, 0x0) = o - 4;
        l = W32(DP(u8, l), 0x8);
    }
    TskFree(data);
}

/* crear el efecto: tarea T (fn_8014E17C), GObj de dibujo (fn_8014DC18) con T como datos y fn_8014E7D0 como liberador;
 * T a 0 y su cabecera (ver arriba); sin personaje, +0x2C = -1 y el flag 0x100000. Después, hasta n nodos (cmpw: n ≤ 0,
 * ninguno) sacados del pool (para al primer fallo): cada uno a 0 desde su enlace (0x33C B) y añadido tras el último
 * (el asm escribe primero el anterior del siguiente y relee el siguiente del último), con +0x34 + 1. Sin nodos, libera
 * T (el GObj queda con T como datos, como en el asm) y devuelve NULL; si no, T. */
void* fn_8014E818(void* chr, u32 flags, s32 n, u32 a, u32 b) {
    u8* t;
    HSD_GObj* g;
    s32 i;

    t = (u8*)fn_80014F24(0x10, GFNP(fn_8014E17C), DP(void, lbl_80277368.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_8014DC18), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_8014E7D0), t);
    memset(t, 0, 0x58);
    W32(t, 0x8) = GADDR(g);
    W32(t, 0x0) = flags;
    W32(t, 0xC) = 1;
    W32(t, 0x10) = GADDR(t) + 0xC;
    W32(t, 0x14) = GADDR(t) + 0xC;
    if (chr != NULL) {
        W32(t, 0x24) = GADDR(chr);
        W32(t, 0x28) = W32(chr, 0x110);
        W32(t, 0x2C) = W32(chr, 0x23C);
    } else {
        S32(t, 0x2C) = -1;
    }
    S16(t, 0x36) = (s16)(a * b);
    S16(t, 0x3C) = (s16)b;
    F32(t, 0x54) = lbl_8027B190.v;
    F32(t, 0x4C) = lbl_8027B190.v;
    S32(t, 0x48) = S16(t, 0x36);
    if (W32(t, 0x24) == 0) W32(t, 0x0) = W32(t, 0x0) | 0x100000;
    for (i = 0; i < n; i++) {
        u8* pool = DP(u8, lbl_80277334.v);
        u32 blk = W32(pool, 0x0);
        u32 p, e, last;

        if (blk == 0) {
            p = 0;
        } else {
            W32(pool, 0x0) = W32(DP(u8, blk), 0x0);
            p = blk + 4;
        }
        if (p == 0) break;
        e = p + 4;
        memset(DP(void, e), 0, 0x33C);
        last = W32(t, 0x10);
        W32(DP(u8, W32(DP(u8, last), 0x8)), 0x4) = e;
        W32(DP(u8, p), 0x4) = p;
        W32(DP(u8, p), 0x8) = last;
        W32(DP(u8, p), 0xC) = W32(DP(u8, last), 0x8);
        W32(DP(u8, last), 0x8) = e;
        S16(t, 0x34) = (s16)(S16(t, 0x34) + 1);
    }
    if (S16(t, 0x34) == 0) {
        TskFree(t);
        return NULL;
    }
    return t;
}

/* liberador de los datos de usuario del GObj de fn_8014FCA0: la propia tarea */
void call_zz_80014968_5(void* data) {
    TskFree(data);
}

/* RKO (14/10/26 19:11) — T5.64: fn_8014FCA0 (creador) y su tarea fn_8014F880, desde el asm; su dibujo fn_8014F6F8 tiene
 * C desde T5.65 (al final). Un efecto que va de un estado a otro en T+0x10 frames con aceleración constante. T (0xA4 B
 * del pool lbl_8027737C): +0x4 flags, +0x8 estado, +0xC GObj, +0x10 frames (lo pone el llamador), +0x14..+0x20 valor
 * actual (4 floats), +0x24..+0x30 el objetivo y luego la velocidad, +0x34..+0x40 aceleraciones (las pone el llamador;
 * la tarea las ajusta), +0x44 ángulo (1.0) con +0x48 objetivo/velocidad y +0x4C aceleración, +0x50 matriz 3×4
 * (identidad), +0x80 matriz del hueco (con el flag 0x20000, su traslación = +0x80 · +0x84), +0x90 = 1, +0x94 = 0x14,
 * +0x98 = 1.0, +0x9C/+0xA0 = -1. */
extern gu32 lbl_8027737C;          /* pool de tareas de fn_8014FCA0 (0x10 × 0xA4 B) */
extern const gf32 lbl_8027B1C8;    /* 0.0 */
extern const gf32 lbl_8027B1E8;    /* 2.0 */
extern const gf32 lbl_8027B1EC;    /* 1.0 */
extern const gf32 lbl_8027B1F0;    /* 0.5 */

void PSMTXIdentity(f32* m);
void fn_8014F6F8(void* gobj, int pass);
s32 fn_8014F880(void* data, u32 msg);
void* fn_8014FCA0(u32 flags, void* from, void* to);

/* aceleración a (T+oa) y velocidad inicial (T+ov, que antes guarda la distancia total d) para ir en n frames: si a ≠ 0
 * (fcmpu: también con NaN), lím = 2/n·d·1/n (en el ángulo, d·2/n·1/n: otro orden de operandos, como el asm); si
 * |a| > |lím|, a = lím (−lím si a < 0); si no, a < 0 pasa a −a, mirando el signo de s (la propia a; en el ángulo, la
 * distancia, como el asm). Velocidad = d/n − 0.5·a·n (fnmsubs). */
static void eft_ease(u8* t, u32 oa, u32 ov, f32 d, f32 s, f32 n, s32 ang) {
    f32 a = F32(t, oa);

    if (!(a == lbl_8027B1C8.v)) {
        f32 two = PPC_FDIVS(lbl_8027B1E8.v, n);
        f32 lim = ang ? PPC_FMULS(d, two) : PPC_FMULS(two, d);

        lim = PPC_FMULS(lim, PPC_FDIVS(lbl_8027B1EC.v, n));

        if (fabsf(a) > fabsf(lim)) {
            if (a < lbl_8027B1C8.v) {
                F32(t, oa) = -lim;
            } else {
                F32(t, oa) = lim;
            }
        } else if (s < lbl_8027B1C8.v) {
            F32(t, oa) = -a;
        }
    }
    F32(t, ov) = PPC_FNMSUBS(PPC_FMULS(lbl_8027B1F0.v, F32(t, oa)), n, PPC_FDIVS(d, n));
}

/* tarea de fn_8014FCA0. Mensajes: 1 → borrar el GObj (el liberador libera T) y devolver 1; 0x800 con el evento 0x3E9 →
 * lo mismo, recibido; otros → 0. En pausa (fn_80148418), nada. Estados: 0 → velocidades y aceleraciones para llegar
 * de +0x14 a +0x24 en +0x10 frames (cuatro componentes, en orden x0, x1 por pareja como el asm, con la distancia en la
 * pila) y del ángulo +0x44 a +0x48; pasa a 1 y sigue; 1 → (con el flag 0x20000 y matriz en +0x80) traslación de +0x50 =
 * +0x80 · +0x84; valor += velocidad, velocidad += aceleración (también el ángulo) y, acabados los frames, 0xF0;
 * 0xF0/0xF1 → borrar el GObj, -1 y devolver 1; otros, 0. */
s32 fn_8014F880(void* data, u32 msg) {
    u8* t = (u8*)data;
    s32 i;

    if (msg != 0) {
        if (msg & 1) {
            fn_801D7E68(DP(HSD_GObj, W32(t, 0xC)));
            return 1;
        }
        if ((msg & 0x800) && S32(lbl_8022342C, 0x58) == 0x3E9) {
            fn_801D7E68(DP(HSD_GObj, W32(t, 0xC)));
            TskReciveMsg();
            return 1;
        }
        return 0;
    }
    if (fn_80148418() != 0) return 0;
    switch (S32(t, 0x8)) {
    case 0: {
        gf32 d[4];
        f32 n = (f32)S32(t, 0x10), da;

        for (i = 0; i < 4; i++) d[i].v = PPC_FSUBS(F32(t, 0x24 + 4 * i), F32(t, 0x14 + 4 * i));
        for (i = 0; i < 4; i++) eft_ease(t, 0x34 + 4 * i, 0x24 + 4 * i, d[i].v, F32(t, 0x34 + 4 * i), n, 0);
        da = PPC_FSUBS(F32(t, 0x48), F32(t, 0x44));
        eft_ease(t, 0x4C, 0x48, da, da, n, 1);
        S32(t, 0x8) = 1;
    }
        /* fallthrough */
    case 1:
        if ((W32(t, 0x4) & 0x20000) && W32(t, 0x80) != 0) {
            gf32 v[3];

            PSMTXMultVec(DP(f32, W32(t, 0x80)), t + 0x84, (void*)v);
            F32(t, 0x5C) = v[0].v;
            F32(t, 0x6C) = v[1].v;
            F32(t, 0x7C) = v[2].v;
        }
        for (i = 0; i < 8; i++) F32(t, 0x14 + 4 * i) = PPC_FADDS(F32(t, 0x14 + 4 * i), F32(t, 0x24 + 4 * i));
        F32(t, 0x44) = PPC_FADDS(F32(t, 0x44), F32(t, 0x48));
        F32(t, 0x48) = PPC_FADDS(F32(t, 0x48), F32(t, 0x4C));
        W32(t, 0x10) = W32(t, 0x10) - 1;   /* subic.: en 32 bits */
        if (S32(t, 0x10) <= 0) S32(t, 0x8) = 0xF0;
        return 0;
    case 0xF0:
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0xC)));
        S32(t, 0x8) = -1;
        return 1;
    }
    return 0;
}

/* crear el efecto: tarea T (fn_8014F880, prioridad 0x10) del pool lbl_8027737C (NULL si no queda), GObj 0x8000
 * (p_link 0x1E) con el dibujo fn_8014F6F8 (gx_link 0x19, prioridad 0xFF) y T como datos con el liberador
 * call_zz_80014968_5; T a 0 y su cabecera (ver arriba; from y to son 4 floats). Devuelve T. */
void* fn_8014FCA0(u32 flags, void* from, void* to) {
    u8* t;
    HSD_GObj* g;
    s32 i;

    t = (u8*)fn_80014F24(0x10, GFNP(fn_8014F880), DP(void, lbl_8027737C.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_8014F6F8), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_5), t);
    memset(t, 0, 0xA4);
    W32(t, 0xC) = GADDR(g);
    W32(t, 0x4) = flags;
    W32(t, 0x8) = 0;
    for (i = 0; i < 4; i++) W32(t, 0x14 + 4 * i) = W32(from, 4 * i);
    for (i = 0; i < 4; i++) W32(t, 0x24 + 4 * i) = W32(to, 4 * i);
    F32(t, 0x44) = lbl_8027B1EC.v;
    W32(t, 0x90) = 1;
    W32(t, 0x94) = 0x14;
    F32(t, 0x98) = lbl_8027B1EC.v;
    S32(t, 0x9C) = -1;
    S32(t, 0xA0) = -1;
    PSMTXIdentity((f32*)(t + 0x50));
    F32(t, 0x50) = lbl_8027B1EC.v;
    F32(t, 0x60) = lbl_8027B1C8.v;
    F32(t, 0x70) = lbl_8027B1C8.v;
    F32(t, 0x5C) = lbl_8027B1C8.v;
    F32(t, 0x6C) = lbl_8027B1C8.v;
    F32(t, 0x7C) = lbl_8027B1C8.v;
    return t;
}
/* RKO (15/10/26 14:55) — T5.65: el dibujo del efecto de fn_8014FCA0 (fn_8014F6F8, gx_link 0x19) y sus cuatro anillos
 * (fn_8014E9E8, fn_8014EC4C, fn_8014F010 y fn_8014F2D4), desde el asm (fn_8014F6F8 era un stub). T: +0x4 flags, +0x14
 * radio interior, +0x18 ancho, +0x1C altura y +0x20 su incremento hacia fuera, +0x44 alfa, +0x50 matriz 3×4 (su
 * traslación en +0x5C/+0x6C/+0x7C), +0x94 sectores n (u32), +0x98 escala de la textura, +0x9C/+0xA0 colores RGBA del
 * borde interior y del exterior.
 * fn_8014F6F8 (GObj, pase; el pase no se mira): estado de GX de los efectos (fn_80147F94 con los flags T+0x4 y el modo
 * 0) y, con el flag 0x800, la copia de pantalla (fn_80085B2C(0xB), 320×240, RGBA8) en el mapa 0 y VAT 0 = posición f32
 * xyz, color RGBA8 y una coordenada f32 st; sin él, solo posición y color. Con el flag 0x10000 el anillo mira a la
 * cámara (vectores girados por la inversa de la vista, PSMTXMultVecSR, y sumados a la traslación de +0x50); sin él, en
 * el plano xz de la matriz +0x50 (PSMTXMultVec): 0x800|0x10000 → fn_8014F2D4, 0x800 → fn_8014EC4C, 0x10000 →
 * fn_8014F010 y si no fn_8014E9E8. Después, culling 2 y HSD_StateInvalidate(-1).
 * Los anillos: una tira de triángulos (0x98, 2·(n + 1) vértices); para i = 0..n (cmplw), ángulo fctiwz(182.04 ·
 * (360/n · i)) (tabla de senos lbl_8027703C), un vértice interior a radio +0x14 con el color +0x9C y alfa fctiwz(+0x9F
 * · +0x44) y uno exterior a radio +0x14 + +0x18 con el color +0xA0 y alfa fctiwz(+0xA3 · +0x44). En el plano: (cos·r,
 * 0·r + +0x1C, sin·r), y por fuera 0·r + (+0x1C + +0x20); de cara: (cos·r, sin·r, 0·r) y luego + traslación. Con
 * textura, la coordenada = c + +0x98·(proyección/640×480 − c), con c la proyección de la traslación (GXProject con la
 * vista, la proyección y el viewport actuales). Sumas, productos y cocientes con el orden de frA. */
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
void PSMTXCopy(const f32* src, f32* dst);
f32* HSD_CObjGetInvViewingMtxPtr(void* cobj);
void fn_8014E9E8(void* tp);
void fn_8014EC4C(void* tp);
void fn_8014F010(void* tp);
void fn_8014F2D4(void* tp);
extern gu32 lbl_8027703C;          /* tabla de senos (0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027B1C0;    /* 360.0 */
extern const gf32 lbl_8027B1C4;    /* 182.044449 (0x10000/360) */
extern const gf32 lbl_8027B1E0;    /* 640.0 */
extern const gf32 lbl_8027B1E4;    /* 480.0 */

/* seno y coseno de la tabla: índice (a + 2) >> 2 con signo, rlwinm 2,16,29 */
#define RG_SIN(tb, a) (DP(gf32, (tb) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))->v)
#define RG_COS(tb, a) (DP(gf32, (tb) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))->v)

/* cabecera común: paso angular 360/n (n sin signo), alfas de los dos bordes y GXBegin de la tira */
static f32 ring_begin(u8* t, u8* a0, u8* a1) {
    f32 step = PPC_FDIVS(lbl_8027B1C0.v, (f32)W32(t, 0x94));

    *a0 = (u8)PPC_FCTIWZ(PPC_FMULS((f32)t[0x9F], F32(t, 0x44)));
    *a1 = (u8)PPC_FCTIWZ(PPC_FMULS((f32)t[0xA3], F32(t, 0x44)));
    return step;
}

/* ángulo del sector i (contador sin signo, convertido con signo como el asm: xoris + 0x4330…80000000) */
static s32 ring_angle(f32 step, u32 i) {
    return PPC_FCTIWZ(PPC_FMULS(lbl_8027B1C4.v, PPC_FMULS(step, (f32)(s32)i)));
}

/* posición y color de un vértice (o = posición ya calculada) */
static void ring_vtx(const gf32* o, u8* t, u32 col, u8 a) {
    trail_fifo_f32(o[0].v);
    trail_fifo_f32(o[1].v);
    trail_fifo_f32(o[2].v);
    trail_fifo_u8(t[col]);
    trail_fifo_u8(t[col + 1]);
    trail_fifo_u8(t[col + 2]);
    trail_fifo_u8(a);
}

/* coordenada de la copia de pantalla: c + T+0x98·(proyección de o / 640×480 − c); deja en o[0], o[1] la proyección
 * escalada, como el asm (sp+0x20/+0x24) */
static void ring_tex(u8* t, gf32* o, const gf32* mtx, const gf32* pm, const gf32* vp, f32 s0, f32 t0) {
    gf32 sx, sy, sz;
    f32 s, q;

    GXProject(o[0].v, o[1].v, o[2].v, (const void*)mtx, (const f32*)(const void*)pm, (const f32*)(const void*)vp,
              (f32*)(void*)&sx, (f32*)(void*)&sy, (f32*)(void*)&sz);
    s = PPC_FDIVS(sx.v, lbl_8027B1E0.v);
    q = PPC_FDIVS(sy.v, lbl_8027B1E4.v);
    o[0].v = s;
    o[1].v = q;
    trail_fifo_f32(PPC_FMADDS(F32(t, 0x98), PPC_FSUBS(s, s0), s0));
    trail_fifo_f32(PPC_FMADDS(F32(t, 0x98), PPC_FSUBS(q, t0), t0));
}

/* vértice interior en el plano de +0x50: v = (cos·r, 0·r + +0x1C, sin·r); devuelve cos y sin en cs/sn */
static void ring_flat_in(u8* t, f32 step, u32 i, gf32* o, f32* cs, f32* sn) {
    gf32 v[3];
    f32 r = F32(t, 0x14), y = PPC_FMULS(lbl_8027B1C8.v, r);
    s32 ang = ring_angle(step, i);
    u32 tb = lbl_8027703C.v;

    *sn = RG_SIN(tb, ang);
    *cs = RG_COS(tb, ang);
    v[0].v = PPC_FMULS(*cs, r);
    v[2].v = PPC_FMULS(*sn, r);
    v[1].v = PPC_FADDS(y, F32(t, 0x1C));
    PSMTXMultVec((const f32*)(t + 0x50), (void*)v, (void*)o);
}

/* vértice exterior en el plano: r = +0x14 + +0x18; v = (cos·r, 0·r + (+0x1C + +0x20), sin·r) */
static void ring_flat_out(u8* t, f32 cs, f32 sn, gf32* o) {
    gf32 v[3];
    f32 r = PPC_FADDS(F32(t, 0x14), F32(t, 0x18)), y;

    v[0].v = PPC_FMULS(cs, r);
    y = PPC_FMULS(lbl_8027B1C8.v, r);
    v[2].v = PPC_FMULS(sn, r);
    v[1].v = PPC_FADDS(y, PPC_FADDS(F32(t, 0x1C), F32(t, 0x20)));
    PSMTXMultVec((const f32*)(t + 0x50), (void*)v, (void*)o);
}

/* vértice de cara a la cámara: v = (cos·r, sin·r, 0·r) girado por inv y sumado a la traslación de +0x50 */
static void ring_face(u8* t, const gf32* inv, f32 cs, f32 sn, f32 r, gf32* o) {
    gf32 v[3];

    v[0].v = PPC_FMULS(cs, r);
    v[1].v = PPC_FMULS(sn, r);
    v[2].v = PPC_FMULS(lbl_8027B1C8.v, r);
    PSMTXMultVecSR((const f32*)(const void*)inv, (void*)v, (void*)o);
    o[0].v = PPC_FADDS(o[0].v, F32(t, 0x5C));
    o[1].v = PPC_FADDS(o[1].v, F32(t, 0x6C));
    o[2].v = PPC_FADDS(o[2].v, F32(t, 0x7C));
}

/* proyección de la traslación de +0x50 entre 640×480 */
static void ring_center(u8* t, const gf32* mtx, const gf32* pm, const gf32* vp, f32* s0, f32* t0) {
    gf32 sx, sy, sz;

    GXProject(F32(t, 0x5C), F32(t, 0x6C), F32(t, 0x7C), (const void*)mtx, (const f32*)(const void*)pm,
              (const f32*)(const void*)vp, (f32*)(void*)&sx, (f32*)(void*)&sy, (f32*)(void*)&sz);
    *s0 = PPC_FDIVS(sx.v, lbl_8027B1E0.v);
    *t0 = PPC_FDIVS(sy.v, lbl_8027B1E4.v);
}

/* anillo en el plano, sin textura */
void fn_8014E9E8(void* tp) {
    u8* t = (u8*)tp;
    gf32 o[3];
    u8 a0, a1;
    f32 step = ring_begin(t, &a0, &a1), cs, sn;
    u32 i;

    GXBegin(0x98, 0, (u16)((W32(t, 0x94) + 1) << 1));
    for (i = 0; i < W32(t, 0x94) + 1; i++) {
        ring_flat_in(t, step, i, o, &cs, &sn);
        ring_vtx(o, t, 0x9C, a0);
        ring_flat_out(t, cs, sn, o);
        ring_vtx(o, t, 0xA0, a1);
    }
}

/* anillo en el plano, con la copia de pantalla */
void fn_8014EC4C(void* tp) {
    u8* t = (u8*)tp;
    gf32 mtx[12], pm[7], vp[6], o[3];
    f32 s0, t0, step, cs, sn;
    u8 a0, a1;
    u32 i;

    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])(void*)mtx);
    GXGetProjectionv((f32*)(void*)pm);
    GXGetViewportv((f32*)(void*)vp);
    ring_center(t, mtx, pm, vp, &s0, &t0);
    step = ring_begin(t, &a0, &a1);
    GXBegin(0x98, 0, (u16)((W32(t, 0x94) + 1) << 1));
    for (i = 0; i < W32(t, 0x94) + 1; i++) {
        ring_flat_in(t, step, i, o, &cs, &sn);
        ring_vtx(o, t, 0x9C, a0);
        ring_tex(t, o, mtx, pm, vp, s0, t0);
        ring_flat_out(t, cs, sn, o);
        ring_vtx(o, t, 0xA0, a1);
        ring_tex(t, o, mtx, pm, vp, s0, t0);
    }
}

/* anillo de cara a la cámara, sin textura */
void fn_8014F010(void* tp) {
    u8* t = (u8*)tp;
    gf32 inv[12], o[3];
    f32 step, cs, sn;
    u8 a0, a1;
    u32 i;

    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(HSD_CObjGetCurrent()), (f32*)(void*)inv);
    step = ring_begin(t, &a0, &a1);
    GXBegin(0x98, 0, (u16)((W32(t, 0x94) + 1) << 1));
    for (i = 0; i < W32(t, 0x94) + 1; i++) {
        s32 ang = ring_angle(step, i);
        u32 tb = lbl_8027703C.v;

        sn = RG_SIN(tb, ang);
        cs = RG_COS(tb, ang);
        ring_face(t, inv, cs, sn, F32(t, 0x14), o);
        ring_vtx(o, t, 0x9C, a0);
        ring_face(t, inv, cs, sn, PPC_FADDS(F32(t, 0x14), F32(t, 0x18)), o);
        ring_vtx(o, t, 0xA0, a1);
    }
}

/* anillo de cara a la cámara, con la copia de pantalla */
void fn_8014F2D4(void* tp) {
    u8* t = (u8*)tp;
    gf32 mtx[12], pm[7], vp[6], inv[12], o[3];
    f32 s0, t0, step, cs, sn;
    u8 a0, a1;
    u32 i;

    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])(void*)mtx);
    GXGetProjectionv((f32*)(void*)pm);
    GXGetViewportv((f32*)(void*)vp);
    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(HSD_CObjGetCurrent()), (f32*)(void*)inv);
    ring_center(t, mtx, pm, vp, &s0, &t0);
    step = ring_begin(t, &a0, &a1);
    GXBegin(0x98, 0, (u16)((W32(t, 0x94) + 1) << 1));
    for (i = 0; i < W32(t, 0x94) + 1; i++) {
        s32 ang = ring_angle(step, i);
        u32 tb = lbl_8027703C.v;

        sn = RG_SIN(tb, ang);
        cs = RG_COS(tb, ang);
        ring_face(t, inv, cs, sn, F32(t, 0x14), o);
        ring_vtx(o, t, 0x9C, a0);
        ring_tex(t, o, mtx, pm, vp, s0, t0);
        ring_face(t, inv, cs, sn, PPC_FADDS(F32(t, 0x14), F32(t, 0x18)), o);
        ring_vtx(o, t, 0xA0, a1);
        ring_tex(t, o, mtx, pm, vp, s0, t0);
    }
}

void fn_8014F6F8(void* gobj, int pass) {
    u8* t = DP(u8, W32(gobj, 0x2C));

    (void)pass;
    fn_80147F94(W32(t, 0x4), 0);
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
        if (W32(t, 0x4) & 0x10000)
            fn_8014F2D4(t);
        else
            fn_8014EC4C(t);
    } else {
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        if (W32(t, 0x4) & 0x10000)
            fn_8014F010(t);
        else
            fn_8014E9E8(t);
    }
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}
#undef RG_SIN
#undef RG_COS
#endif
