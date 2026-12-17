/* RKO (30/09/26 22:36) — T5.45: trozo de sysdolphin/baselib/fobj.c (0x801B5D08-0x801B7A54, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): FObj (curvas de animación: borrado, petición/parada, carga de datos de claves, intérprete, carga, reserva/liberación). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_ObjAlloc();
void HSD_ObjFree();
void __assert();
void _restgpr_22();
void _restgpr_23();
void _savegpr_22();
void _savegpr_23();
extern u8 lbl_80219D10[];
extern u8 lbl_80219D28[];
extern u8 lbl_8024B128[];
extern u8 lbl_80276CD8[7];
extern u8 lbl_80276CE0[4];
extern const gf32 lbl_8027BFD0;
extern const gf64 lbl_8027BFD8;
extern const gf64 lbl_8027BFE0;
extern const gf64 lbl_8027BFE8;
extern const gf64 lbl_8027BFF0;
void memset();
void splGetHelmite();
void HSD_FObjRemove();
void HSD_FObjRemoveAll();
void HSD_FObjReqAnimAll();
void HSD_FObjStopAnimAll();
void FObjLoadData();
void HSD_FObjInterpretAnim();
void HSD_FObjInterpretAnimAll();
void HSD_FObjLoadDesc();
void HSD_FObjAlloc();
void HSD_FObjFree();

asm void HSD_FObjRemove() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_801B5D20
    bl HSD_FObjFree
lbl_801B5D20:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_FObjRemoveAll() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_23
    mr. r23, r3
    beq lbl_801B5E3C
    lwz r31, 0x0(r23)
    cmplwi r31, 0x0
    beq lbl_801B5E2C
    lwz r30, 0x0(r31)
    cmplwi r30, 0x0
    beq lbl_801B5E1C
    lwz r29, 0x0(r30)
    cmplwi r29, 0x0
    beq lbl_801B5E0C
    lwz r28, 0x0(r29)
    cmplwi r28, 0x0
    beq lbl_801B5DFC
    lwz r27, 0x0(r28)
    cmplwi r27, 0x0
    beq lbl_801B5DEC
    lwz r26, 0x0(r27)
    cmplwi r26, 0x0
    beq lbl_801B5DDC
    lwz r25, 0x0(r26)
    cmplwi r25, 0x0
    beq lbl_801B5DCC
    lwz r24, 0x0(r25)
    cmplwi r24, 0x0
    beq lbl_801B5DBC
    lwz r3, 0x0(r24)
    bl HSD_FObjRemoveAll
    mr r3, r24
    bl HSD_FObjRemove
lbl_801B5DBC:
    cmplwi r25, 0x0
    beq lbl_801B5DCC
    mr r3, r25
    bl HSD_FObjFree
lbl_801B5DCC:
    cmplwi r26, 0x0
    beq lbl_801B5DDC
    mr r3, r26
    bl HSD_FObjFree
lbl_801B5DDC:
    cmplwi r27, 0x0
    beq lbl_801B5DEC
    mr r3, r27
    bl HSD_FObjFree
lbl_801B5DEC:
    cmplwi r28, 0x0
    beq lbl_801B5DFC
    mr r3, r28
    bl HSD_FObjFree
lbl_801B5DFC:
    cmplwi r29, 0x0
    beq lbl_801B5E0C
    mr r3, r29
    bl HSD_FObjFree
lbl_801B5E0C:
    cmplwi r30, 0x0
    beq lbl_801B5E1C
    mr r3, r30
    bl HSD_FObjFree
lbl_801B5E1C:
    cmplwi r31, 0x0
    beq lbl_801B5E2C
    mr r3, r31
    bl HSD_FObjFree
lbl_801B5E2C:
    cmplwi r23, 0x0
    beq lbl_801B5E3C
    mr r3, r23
    bl HSD_FObjFree
lbl_801B5E3C:
    addi r11, r1, 0x30
    bl _restgpr_23
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_FObjReqAnimAll() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x10(r1)
    beq lbl_801B5EF0
    b lbl_801B5EE8
lbl_801B5E64:
    cmplwi r3, 0x0
    beq lbl_801B5EE4
    lwz r5, 0x8(r3)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    li r4, 0x0
    lfd f3, lbl_8027BFD8(r2)
    stw r5, 0x4(r3)
    lfs f0, lbl_8027BFD0(r2)
    lha r0, 0x18(r3)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f2, 0x8(r1)
    fsubs f2, f2, f3
    fadds f2, f2, f1
    stfs f2, 0x1c(r3)
    stb r4, 0x11(r3)
    stb r4, 0x12(r3)
    lbz r0, 0x10(r3)
    rlwinm r0, r0, 0, 26, 24
    stb r0, 0x10(r3)
    sth r4, 0x16(r3)
    sth r4, 0x1a(r3)
    stfs f0, 0x20(r3)
    stfs f0, 0x24(r3)
    stfs f0, 0x28(r3)
    stfs f0, 0x2c(r3)
    beq lbl_801B5EE4
    lbz r0, 0x10(r3)
    rlwinm r0, r0, 0, 24, 27
    ori r0, r0, 0x1
    stb r0, 0x10(r3)
lbl_801B5EE4:
    lwz r3, 0x0(r3)
lbl_801B5EE8:
    cmplwi r3, 0x0
    bne lbl_801B5E64
lbl_801B5EF0:
    addi r1, r1, 0x10
    blr
}

asm void HSD_FObjStopAnimAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    mr r31, r5
    stw r30, 0x10(r1)
    mr r30, r4
    stw r29, 0xc(r1)
    mr r29, r3
    b lbl_801B5F68
lbl_801B5F28:
    cmplwi r29, 0x0
    beq lbl_801B5F64
    lbz r0, 0x12(r29)
    cmplwi r0, 0x6
    bne lbl_801B5F50
    fmr f1, f31
    mr r3, r29
    mr r4, r30
    mr r5, r31
    bl HSD_FObjInterpretAnim
lbl_801B5F50:
    cmplwi r29, 0x0
    beq lbl_801B5F64
    lbz r0, 0x10(r29)
    rlwinm r0, r0, 0, 24, 27
    stb r0, 0x10(r29)
lbl_801B5F64:
    lwz r29, 0x0(r29)
lbl_801B5F68:
    cmplwi r29, 0x0
    bne lbl_801B5F28
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    lwz r29, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void FObjLoadData() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    stw r30, 0x38(r1)
    lwz r4, 0x8(r3)
    lwz r3, 0x4(r3)
    lwz r0, 0xc(r31)
    subf r3, r4, r3
    cmplw r3, r0
    blt lbl_801B5FC8
    li r3, 0x6
    b lbl_801B7048
lbl_801B5FC8:
    lbz r0, 0x11(r31)
    stb r0, 0x12(r31)
    lhz r0, 0x16(r31)
    cmplwi r0, 0x0
    bne lbl_801B6040
    lwz r3, 0x4(r31)
    li r4, 0x3
    lbz r0, 0x0(r3)
    clrlwi r0, r0, 28
    stb r0, 0x11(r31)
    lwz r3, 0x4(r31)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lbz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 24, 24
    extrwi r3, r3, 3, 25
    addi r5, r3, 0x1
    bne lbl_801B6014
    b lbl_801B603C
lbl_801B6014:
    lwz r3, 0x4(r31)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lbz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 24, 24
    clrlwi r3, r3, 25
    slw r0, r3, r4
    addi r4, r4, 0x7
    add r5, r5, r0
    bne lbl_801B6014
lbl_801B603C:
    sth r5, 0x16(r31)
lbl_801B6040:
    lhz r3, 0x16(r31)
    subi r0, r3, 0x1
    sth r0, 0x16(r31)
    lbz r0, 0x11(r31)
    cmpwi r0, 0x4
    beq lbl_801B6798
    bge lbl_801B6074
    cmpwi r0, 0x2
    beq lbl_801B62E4
    bge lbl_801B6544
    cmpwi r0, 0x1
    bge lbl_801B6084
    b lbl_801B7044
lbl_801B6074:
    cmpwi r0, 0x6
    beq lbl_801B6DC8
    bge lbl_801B7044
    b lbl_801B6B98
lbl_801B6084:
    cmplwi r31, 0x0
    bne lbl_801B6094
    li r30, 0x0
    b lbl_801B609C
lbl_801B6094:
    lbz r0, 0x10(r31)
    clrlwi r30, r0, 28
lbl_801B609C:
    subi r3, r30, 0x1
    li r4, 0x1
    subfic r0, r3, 0x1
    orc r3, r4, r3
    srwi r0, r0, 1
    subf r0, r0, r3
    srwi. r0, r0, 31
    bne lbl_801B60C0
    li r4, 0x0
lbl_801B60C0:
    cmpwi r4, 0x0
    bne lbl_801B60DC
    lis r4, lbl_80219D28@ha
    la r3, lbl_80276CD8(r13)
    addi r5, r4, lbl_80219D28@l
    li r4, 0x17f
    bl __assert
lbl_801B60DC:
    lfs f0, 0x24(r31)
    stfs f0, 0x20(r31)
    lbz r3, 0x14(r31)
    cmplwi r3, 0x0
    bne lbl_801B6158
    lwz r3, 0x4(r31)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lwz r4, 0x4(r31)
    lbz r5, 0x0(r3)
    addi r0, r4, 0x1
    stw r0, 0x4(r31)
    lwz r3, 0x4(r31)
    lbz r4, 0x0(r4)
    addi r0, r3, 0x1
    stw r5, 0x20(r1)
    rlwimi r5, r4, 8, 16, 23
    stw r0, 0x4(r31)
    mr r4, r5
    lbz r0, 0x0(r3)
    lwz r3, 0x4(r31)
    rlwimi r4, r0, 16, 8, 15
    stw r5, 0x20(r1)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lbz r0, 0x0(r3)
    stw r4, 0x20(r1)
    rlwimi r4, r0, 24, 0, 7
    stw r4, 0x20(r1)
    lfs f0, 0x20(r1)
    b lbl_801B6294
lbl_801B6158:
    rlwinm r0, r3, 0, 24, 26
    clrlwi r3, r3, 27
    cmpwi r0, 0x60
    li r4, 0x1
    slw r5, r4, r3
    beq lbl_801B6198
    bge lbl_801B618C
    cmpwi r0, 0x40
    beq lbl_801B6234
    bge lbl_801B626C
    cmpwi r0, 0x20
    beq lbl_801B61F8
    b lbl_801B626C
lbl_801B618C:
    cmpwi r0, 0x80
    beq lbl_801B61CC
    b lbl_801B626C
lbl_801B6198:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFD8(r2)
    extsb r3, r3
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6274
lbl_801B61CC:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFE0(r2)
    stw r3, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r0, 0x4(r31)
    fsubs f2, f0, f1
    b lbl_801B6274
lbl_801B61F8:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    extsb r4, r4
    lfd f1, lbl_8027BFD8(r2)
    rlwimi r3, r4, 8, 0, 23
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6274
lbl_801B6234:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    rlwimi r3, r4, 8, 16, 23
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6274
lbl_801B626C:
    lfs f0, lbl_8027BFD0(r2)
    b lbl_801B6294
lbl_801B6274:
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
lbl_801B6294:
    stfs f0, 0x24(r31)
    lbz r0, 0x12(r31)
    cmplwi r0, 0x5
    beq lbl_801B62B4
    lfs f1, 0x2c(r31)
    lfs f0, lbl_8027BFD0(r2)
    stfs f1, 0x28(r31)
    stfs f0, 0x2c(r31)
lbl_801B62B4:
    subi r3, r30, 0x1
    subfic r0, r30, 0x1
    nor r0, r3, r0
    cmplwi r31, 0x0
    srawi r3, r0, 31
    addi r3, r3, 0x4
    beq lbl_801B7048
    lbz r4, 0x10(r31)
    clrlwi r0, r3, 28
    rlwimi r0, r4, 0, 24, 27
    stb r0, 0x10(r31)
    b lbl_801B7048
lbl_801B62E4:
    cmplwi r31, 0x0
    bne lbl_801B62F4
    li r30, 0x0
    b lbl_801B62FC
lbl_801B62F4:
    lbz r0, 0x10(r31)
    clrlwi r30, r0, 28
lbl_801B62FC:
    subi r3, r30, 0x1
    li r4, 0x1
    subfic r0, r3, 0x1
    orc r3, r4, r3
    srwi r0, r0, 1
    subf r0, r0, r3
    srwi. r0, r0, 31
    bne lbl_801B6320
    li r4, 0x0
lbl_801B6320:
    cmpwi r4, 0x0
    bne lbl_801B633C
    lis r4, lbl_80219D28@ha
    la r3, lbl_80276CD8(r13)
    addi r5, r4, lbl_80219D28@l
    li r4, 0x193
    bl __assert
lbl_801B633C:
    lfs f0, 0x24(r31)
    stfs f0, 0x20(r31)
    lbz r3, 0x14(r31)
    cmplwi r3, 0x0
    bne lbl_801B63B8
    lwz r3, 0x4(r31)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lwz r4, 0x4(r31)
    lbz r5, 0x0(r3)
    addi r0, r4, 0x1
    stw r0, 0x4(r31)
    lwz r3, 0x4(r31)
    lbz r4, 0x0(r4)
    addi r0, r3, 0x1
    stw r5, 0x1c(r1)
    rlwimi r5, r4, 8, 16, 23
    stw r0, 0x4(r31)
    mr r4, r5
    lbz r0, 0x0(r3)
    lwz r3, 0x4(r31)
    rlwimi r4, r0, 16, 8, 15
    stw r5, 0x1c(r1)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lbz r0, 0x0(r3)
    stw r4, 0x1c(r1)
    rlwimi r4, r0, 24, 0, 7
    stw r4, 0x1c(r1)
    lfs f0, 0x1c(r1)
    b lbl_801B64F4
lbl_801B63B8:
    rlwinm r0, r3, 0, 24, 26
    clrlwi r3, r3, 27
    cmpwi r0, 0x60
    li r4, 0x1
    slw r5, r4, r3
    beq lbl_801B63F8
    bge lbl_801B63EC
    cmpwi r0, 0x40
    beq lbl_801B6494
    bge lbl_801B64CC
    cmpwi r0, 0x20
    beq lbl_801B6458
    b lbl_801B64CC
lbl_801B63EC:
    cmpwi r0, 0x80
    beq lbl_801B642C
    b lbl_801B64CC
lbl_801B63F8:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFD8(r2)
    extsb r3, r3
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B64D4
lbl_801B642C:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFE0(r2)
    stw r3, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r0, 0x4(r31)
    fsubs f2, f0, f1
    b lbl_801B64D4
lbl_801B6458:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    extsb r4, r4
    lfd f1, lbl_8027BFD8(r2)
    rlwimi r3, r4, 8, 0, 23
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B64D4
lbl_801B6494:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    rlwimi r3, r4, 8, 16, 23
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B64D4
lbl_801B64CC:
    lfs f0, lbl_8027BFD0(r2)
    b lbl_801B64F4
lbl_801B64D4:
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
lbl_801B64F4:
    stfs f0, 0x24(r31)
    lbz r0, 0x12(r31)
    cmplwi r0, 0x5
    beq lbl_801B6514
    lfs f1, 0x2c(r31)
    lfs f0, lbl_8027BFD0(r2)
    stfs f1, 0x28(r31)
    stfs f0, 0x2c(r31)
lbl_801B6514:
    subi r3, r30, 0x1
    subfic r0, r30, 0x1
    nor r0, r3, r0
    cmplwi r31, 0x0
    srawi r3, r0, 31
    addi r3, r3, 0x4
    beq lbl_801B7048
    lbz r4, 0x10(r31)
    clrlwi r0, r3, 28
    rlwimi r0, r4, 0, 24, 27
    stb r0, 0x10(r31)
    b lbl_801B7048
lbl_801B6544:
    cmplwi r31, 0x0
    bne lbl_801B6554
    li r30, 0x0
    b lbl_801B655C
lbl_801B6554:
    lbz r0, 0x10(r31)
    clrlwi r30, r0, 28
lbl_801B655C:
    subi r3, r30, 0x1
    li r4, 0x1
    subfic r0, r3, 0x1
    orc r3, r4, r3
    srwi r0, r0, 1
    subf r0, r0, r3
    srwi. r0, r0, 31
    bne lbl_801B6580
    li r4, 0x0
lbl_801B6580:
    cmpwi r4, 0x0
    bne lbl_801B659C
    lis r4, lbl_80219D28@ha
    la r3, lbl_80276CD8(r13)
    addi r5, r4, lbl_80219D28@l
    li r4, 0x1a7
    bl __assert
lbl_801B659C:
    lfs f0, 0x24(r31)
    stfs f0, 0x20(r31)
    lfs f0, 0x2c(r31)
    stfs f0, 0x28(r31)
    lbz r3, 0x14(r31)
    cmplwi r3, 0x0
    bne lbl_801B6620
    lwz r3, 0x4(r31)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lwz r4, 0x4(r31)
    lbz r5, 0x0(r3)
    addi r0, r4, 0x1
    stw r0, 0x4(r31)
    lwz r3, 0x4(r31)
    lbz r4, 0x0(r4)
    addi r0, r3, 0x1
    stw r5, 0x18(r1)
    rlwimi r5, r4, 8, 16, 23
    stw r0, 0x4(r31)
    mr r4, r5
    lbz r0, 0x0(r3)
    lwz r3, 0x4(r31)
    rlwimi r4, r0, 16, 8, 15
    stw r5, 0x18(r1)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lbz r0, 0x0(r3)
    stw r4, 0x18(r1)
    rlwimi r4, r0, 24, 0, 7
    stw r4, 0x18(r1)
    lfs f0, 0x18(r1)
    b lbl_801B675C
lbl_801B6620:
    rlwinm r0, r3, 0, 24, 26
    clrlwi r3, r3, 27
    cmpwi r0, 0x60
    li r4, 0x1
    slw r5, r4, r3
    beq lbl_801B6660
    bge lbl_801B6654
    cmpwi r0, 0x40
    beq lbl_801B66FC
    bge lbl_801B6734
    cmpwi r0, 0x20
    beq lbl_801B66C0
    b lbl_801B6734
lbl_801B6654:
    cmpwi r0, 0x80
    beq lbl_801B6694
    b lbl_801B6734
lbl_801B6660:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFD8(r2)
    extsb r3, r3
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B673C
lbl_801B6694:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFE0(r2)
    stw r3, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r0, 0x4(r31)
    fsubs f2, f0, f1
    b lbl_801B673C
lbl_801B66C0:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    extsb r4, r4
    lfd f1, lbl_8027BFD8(r2)
    rlwimi r3, r4, 8, 0, 23
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B673C
lbl_801B66FC:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    rlwimi r3, r4, 8, 16, 23
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B673C
lbl_801B6734:
    lfs f0, lbl_8027BFD0(r2)
    b lbl_801B675C
lbl_801B673C:
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
lbl_801B675C:
    stfs f0, 0x24(r31)
    subi r3, r30, 0x1
    subfic r0, r30, 0x1
    lfs f0, lbl_8027BFD0(r2)
    nor r0, r3, r0
    cmplwi r31, 0x0
    srawi r3, r0, 31
    stfs f0, 0x2c(r31)
    addi r3, r3, 0x4
    beq lbl_801B7048
    lbz r4, 0x10(r31)
    clrlwi r0, r3, 28
    rlwimi r0, r4, 0, 24, 27
    stb r0, 0x10(r31)
    b lbl_801B7048
lbl_801B6798:
    cmplwi r31, 0x0
    bne lbl_801B67A8
    li r30, 0x0
    b lbl_801B67B0
lbl_801B67A8:
    lbz r0, 0x10(r31)
    clrlwi r30, r0, 28
lbl_801B67B0:
    subi r3, r30, 0x1
    li r4, 0x1
    subfic r0, r3, 0x1
    orc r3, r4, r3
    srwi r0, r0, 1
    subf r0, r0, r3
    srwi. r0, r0, 31
    bne lbl_801B67D4
    li r4, 0x0
lbl_801B67D4:
    cmpwi r4, 0x0
    bne lbl_801B67F0
    lis r4, lbl_80219D28@ha
    la r3, lbl_80276CD8(r13)
    addi r5, r4, lbl_80219D28@l
    li r4, 0x1b9
    bl __assert
lbl_801B67F0:
    lfs f0, 0x24(r31)
    stfs f0, 0x20(r31)
    lbz r3, 0x14(r31)
    cmplwi r3, 0x0
    bne lbl_801B686C
    lwz r3, 0x4(r31)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lwz r4, 0x4(r31)
    lbz r5, 0x0(r3)
    addi r0, r4, 0x1
    stw r0, 0x4(r31)
    lwz r3, 0x4(r31)
    lbz r4, 0x0(r4)
    addi r0, r3, 0x1
    stw r5, 0x14(r1)
    rlwimi r5, r4, 8, 16, 23
    stw r0, 0x4(r31)
    mr r4, r5
    lbz r0, 0x0(r3)
    lwz r3, 0x4(r31)
    rlwimi r4, r0, 16, 8, 15
    stw r5, 0x14(r1)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lbz r0, 0x0(r3)
    stw r4, 0x14(r1)
    rlwimi r4, r0, 24, 0, 7
    stw r4, 0x14(r1)
    lfs f0, 0x14(r1)
    b lbl_801B69A8
lbl_801B686C:
    rlwinm r0, r3, 0, 24, 26
    clrlwi r3, r3, 27
    cmpwi r0, 0x60
    li r4, 0x1
    slw r5, r4, r3
    beq lbl_801B68AC
    bge lbl_801B68A0
    cmpwi r0, 0x40
    beq lbl_801B6948
    bge lbl_801B6980
    cmpwi r0, 0x20
    beq lbl_801B690C
    b lbl_801B6980
lbl_801B68A0:
    cmpwi r0, 0x80
    beq lbl_801B68E0
    b lbl_801B6980
lbl_801B68AC:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFD8(r2)
    extsb r3, r3
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6988
lbl_801B68E0:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFE0(r2)
    stw r3, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r0, 0x4(r31)
    fsubs f2, f0, f1
    b lbl_801B6988
lbl_801B690C:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    extsb r4, r4
    lfd f1, lbl_8027BFD8(r2)
    rlwimi r3, r4, 8, 0, 23
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6988
lbl_801B6948:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    rlwimi r3, r4, 8, 16, 23
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6988
lbl_801B6980:
    lfs f0, lbl_8027BFD0(r2)
    b lbl_801B69A8
lbl_801B6988:
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
lbl_801B69A8:
    stfs f0, 0x24(r31)
    lfs f0, 0x2c(r31)
    stfs f0, 0x28(r31)
    lbz r3, 0x15(r31)
    cmplwi r3, 0x0
    bne lbl_801B6A28
    lwz r3, 0x4(r31)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lwz r4, 0x4(r31)
    lbz r5, 0x0(r3)
    addi r0, r4, 0x1
    stw r0, 0x4(r31)
    lwz r3, 0x4(r31)
    lbz r4, 0x0(r4)
    addi r0, r3, 0x1
    stw r5, 0x10(r1)
    rlwimi r5, r4, 8, 16, 23
    stw r0, 0x4(r31)
    mr r4, r5
    lbz r0, 0x0(r3)
    lwz r3, 0x4(r31)
    rlwimi r4, r0, 16, 8, 15
    stw r5, 0x10(r1)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lbz r0, 0x0(r3)
    stw r4, 0x10(r1)
    rlwimi r4, r0, 24, 0, 7
    stw r4, 0x10(r1)
    lfs f0, 0x10(r1)
    b lbl_801B6B64
lbl_801B6A28:
    rlwinm r0, r3, 0, 24, 26
    clrlwi r3, r3, 27
    cmpwi r0, 0x60
    li r4, 0x1
    slw r5, r4, r3
    beq lbl_801B6A68
    bge lbl_801B6A5C
    cmpwi r0, 0x40
    beq lbl_801B6B04
    bge lbl_801B6B3C
    cmpwi r0, 0x20
    beq lbl_801B6AC8
    b lbl_801B6B3C
lbl_801B6A5C:
    cmpwi r0, 0x80
    beq lbl_801B6A9C
    b lbl_801B6B3C
lbl_801B6A68:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFD8(r2)
    extsb r3, r3
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6B44
lbl_801B6A9C:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFE0(r2)
    stw r3, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r0, 0x4(r31)
    fsubs f2, f0, f1
    b lbl_801B6B44
lbl_801B6AC8:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    extsb r4, r4
    lfd f1, lbl_8027BFD8(r2)
    rlwimi r3, r4, 8, 0, 23
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6B44
lbl_801B6B04:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    rlwimi r3, r4, 8, 16, 23
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6B44
lbl_801B6B3C:
    lfs f0, lbl_8027BFD0(r2)
    b lbl_801B6B64
lbl_801B6B44:
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
lbl_801B6B64:
    subi r3, r30, 0x1
    subfic r0, r30, 0x1
    nor r0, r3, r0
    cmplwi r31, 0x0
    srawi r3, r0, 31
    stfs f0, 0x2c(r31)
    addi r3, r3, 0x4
    beq lbl_801B7048
    lbz r4, 0x10(r31)
    clrlwi r0, r3, 28
    rlwimi r0, r4, 0, 24, 27
    stb r0, 0x10(r31)
    b lbl_801B7048
lbl_801B6B98:
    cmplwi r31, 0x0
    bne lbl_801B6BA8
    li r3, 0x0
    b lbl_801B6BB0
lbl_801B6BA8:
    lbz r0, 0x10(r31)
    clrlwi r3, r0, 28
lbl_801B6BB0:
    subi r3, r3, 0x1
    li r4, 0x1
    subfic r0, r3, 0x1
    orc r3, r4, r3
    srwi r0, r0, 1
    subf r0, r0, r3
    srwi. r0, r0, 31
    bne lbl_801B6BD4
    li r4, 0x0
lbl_801B6BD4:
    cmpwi r4, 0x0
    bne lbl_801B6BF0
    lis r4, lbl_80219D28@ha
    la r3, lbl_80276CD8(r13)
    addi r5, r4, lbl_80219D28@l
    li r4, 0x1cc
    bl __assert
lbl_801B6BF0:
    lfs f0, 0x2c(r31)
    stfs f0, 0x28(r31)
    lbz r3, 0x15(r31)
    cmplwi r3, 0x0
    bne lbl_801B6C6C
    lwz r3, 0x4(r31)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lwz r4, 0x4(r31)
    lbz r5, 0x0(r3)
    addi r0, r4, 0x1
    stw r0, 0x4(r31)
    lwz r3, 0x4(r31)
    lbz r4, 0x0(r4)
    addi r0, r3, 0x1
    stw r5, 0xc(r1)
    rlwimi r5, r4, 8, 16, 23
    stw r0, 0x4(r31)
    mr r4, r5
    lbz r0, 0x0(r3)
    lwz r3, 0x4(r31)
    rlwimi r4, r0, 16, 8, 15
    stw r5, 0xc(r1)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lbz r0, 0x0(r3)
    stw r4, 0xc(r1)
    rlwimi r4, r0, 24, 0, 7
    stw r4, 0xc(r1)
    lfs f0, 0xc(r1)
    b lbl_801B6DA8
lbl_801B6C6C:
    rlwinm r0, r3, 0, 24, 26
    clrlwi r3, r3, 27
    cmpwi r0, 0x60
    li r4, 0x1
    slw r5, r4, r3
    beq lbl_801B6CAC
    bge lbl_801B6CA0
    cmpwi r0, 0x40
    beq lbl_801B6D48
    bge lbl_801B6D80
    cmpwi r0, 0x20
    beq lbl_801B6D0C
    b lbl_801B6D80
lbl_801B6CA0:
    cmpwi r0, 0x80
    beq lbl_801B6CE0
    b lbl_801B6D80
lbl_801B6CAC:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFD8(r2)
    extsb r3, r3
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6D88
lbl_801B6CE0:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFE0(r2)
    stw r3, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r0, 0x4(r31)
    fsubs f2, f0, f1
    b lbl_801B6D88
lbl_801B6D0C:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    extsb r4, r4
    lfd f1, lbl_8027BFD8(r2)
    rlwimi r3, r4, 8, 0, 23
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6D88
lbl_801B6D48:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    rlwimi r3, r4, 8, 16, 23
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6D88
lbl_801B6D80:
    lfs f0, lbl_8027BFD0(r2)
    b lbl_801B6DA8
lbl_801B6D88:
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
lbl_801B6DA8:
    cmplwi r31, 0x0
    stfs f0, 0x2c(r31)
    bne lbl_801B6DBC
    li r3, 0x0
    b lbl_801B7048
lbl_801B6DBC:
    lbz r0, 0x10(r31)
    clrlwi r3, r0, 28
    b lbl_801B7048
lbl_801B6DC8:
    cmplwi r31, 0x0
    bne lbl_801B6DD8
    li r30, 0x0
    b lbl_801B6DE0
lbl_801B6DD8:
    lbz r0, 0x10(r31)
    clrlwi r30, r0, 28
lbl_801B6DE0:
    subi r3, r30, 0x1
    li r4, 0x1
    subfic r0, r3, 0x1
    orc r3, r4, r3
    srwi r0, r0, 1
    subf r0, r0, r3
    srwi. r0, r0, 31
    bne lbl_801B6E04
    li r4, 0x0
lbl_801B6E04:
    cmpwi r4, 0x0
    bne lbl_801B6E20
    lis r4, lbl_80219D28@ha
    la r3, lbl_80276CD8(r13)
    addi r5, r4, lbl_80219D28@l
    li r4, 0x1e9
    bl __assert
lbl_801B6E20:
    lbz r0, 0x10(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801B6E54
    lbz r0, 0x11(r31)
    stb r0, 0x12(r31)
    lbz r0, 0x10(r31)
    rlwinm r0, r0, 0, 26, 24
    stb r0, 0x10(r31)
    lbz r0, 0x10(r31)
    ori r0, r0, 0x80
    stb r0, 0x10(r31)
    lfs f0, 0x24(r31)
    stfs f0, 0x20(r31)
lbl_801B6E54:
    lbz r3, 0x14(r31)
    cmplwi r3, 0x0
    bne lbl_801B6EC8
    lwz r3, 0x4(r31)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lwz r4, 0x4(r31)
    lbz r5, 0x0(r3)
    addi r0, r4, 0x1
    stw r0, 0x4(r31)
    lwz r3, 0x4(r31)
    lbz r4, 0x0(r4)
    addi r0, r3, 0x1
    stw r5, 0x8(r1)
    rlwimi r5, r4, 8, 16, 23
    stw r0, 0x4(r31)
    mr r4, r5
    lbz r0, 0x0(r3)
    lwz r3, 0x4(r31)
    rlwimi r4, r0, 16, 8, 15
    stw r5, 0x8(r1)
    addi r0, r3, 0x1
    stw r0, 0x4(r31)
    lbz r0, 0x0(r3)
    stw r4, 0x8(r1)
    rlwimi r4, r0, 24, 0, 7
    stw r4, 0x8(r1)
    lfs f0, 0x8(r1)
    b lbl_801B7004
lbl_801B6EC8:
    rlwinm r0, r3, 0, 24, 26
    clrlwi r3, r3, 27
    cmpwi r0, 0x60
    li r4, 0x1
    slw r5, r4, r3
    beq lbl_801B6F08
    bge lbl_801B6EFC
    cmpwi r0, 0x40
    beq lbl_801B6FA4
    bge lbl_801B6FDC
    cmpwi r0, 0x20
    beq lbl_801B6F68
    b lbl_801B6FDC
lbl_801B6EFC:
    cmpwi r0, 0x80
    beq lbl_801B6F3C
    b lbl_801B6FDC
lbl_801B6F08:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFD8(r2)
    extsb r3, r3
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6FE4
lbl_801B6F3C:
    lwz r4, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r3, 0x0(r4)
    addi r0, r4, 0x1
    lfd f1, lbl_8027BFE0(r2)
    stw r3, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r0, 0x4(r31)
    fsubs f2, f0, f1
    b lbl_801B6FE4
lbl_801B6F68:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    extsb r4, r4
    lfd f1, lbl_8027BFD8(r2)
    rlwimi r3, r4, 8, 0, 23
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6FE4
lbl_801B6FA4:
    lwz r3, 0x4(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    lbz r4, 0x1(r3)
    addi r0, r3, 0x2
    lbz r3, 0x0(r3)
    rlwimi r3, r4, 8, 16, 23
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x4(r31)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f1
    b lbl_801B6FE4
lbl_801B6FDC:
    lfs f0, lbl_8027BFD0(r2)
    b lbl_801B7004
lbl_801B6FE4:
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfd f1, lbl_8027BFD8(r2)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
lbl_801B7004:
    stfs f0, 0x24(r31)
    subi r3, r30, 0x1
    subfic r0, r30, 0x1
    cmplwi r31, 0x0
    lbz r4, 0x10(r31)
    nor r0, r3, r0
    srawi r3, r0, 31
    ori r0, r4, 0x40
    stb r0, 0x10(r31)
    addi r3, r3, 0x4
    beq lbl_801B7048
    lbz r4, 0x10(r31)
    clrlwi r0, r3, 28
    rlwimi r0, r4, 0, 24, 27
    stb r0, 0x10(r31)
    b lbl_801B7048
lbl_801B7044:
    li r3, 0x0
lbl_801B7048:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void HSD_FObjInterpretAnim() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    mr. r29, r3
    lfs f31, lbl_8027BFD0(r2)
    mr r30, r4
    mr r31, r5
    beq lbl_801B70AC
    bne lbl_801B70A0
    li r0, 0x0
    b lbl_801B70B0
lbl_801B70A0:
    lbz r0, 0x10(r29)
    clrlwi r0, r0, 28
    b lbl_801B70B0
lbl_801B70AC:
    li r0, 0x0
lbl_801B70B0:
    cmplwi r0, 0x0
    mr r3, r0
    beq lbl_801B7710
    lfs f2, 0x1c(r29)
    lfd f0, lbl_8027BFF0(r2)
    fadds f1, f2, f1
    stfs f1, 0x1c(r29)
    lfs f1, 0x1c(r29)
    fcmpo cr0, f1, f0
    blt lbl_801B7710
lbl_801B70D8:
    cmpwi r3, 0x4
    beq lbl_801B750C
    bge lbl_801B70FC
    cmpwi r3, 0x0
    beq lbl_801B7710
    blt lbl_801B70D8
    cmpwi r3, 0x3
    bge lbl_801B72D8
    b lbl_801B72CC
lbl_801B70FC:
    cmpwi r3, 0x6
    beq lbl_801B710C
    bge lbl_801B70D8
    b lbl_801B76F0
lbl_801B710C:
    lfs f0, 0x1c(r29)
    fadds f0, f0, f31
    stfs f0, 0x1c(r29)
    lbz r0, 0x10(r29)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801B714C
    lbz r0, 0x11(r29)
    stb r0, 0x12(r29)
    lbz r0, 0x10(r29)
    rlwinm r0, r0, 0, 26, 24
    stb r0, 0x10(r29)
    lbz r0, 0x10(r29)
    ori r0, r0, 0x80
    stb r0, 0x10(r29)
    lfs f0, 0x24(r29)
    stfs f0, 0x20(r29)
lbl_801B714C:
    cmplwi r31, 0x0
    beq lbl_801B7710
    lbz r0, 0x12(r29)
    cmpwi r0, 0x2
    beq lbl_801B71E0
    bge lbl_801B7170
    cmpwi r0, 0x1
    bge lbl_801B71A0
    b lbl_801B72B0
lbl_801B7170:
    cmpwi r0, 0x6
    beq lbl_801B7180
    bge lbl_801B72B0
    b lbl_801B7258
lbl_801B7180:
    lbz r3, 0x10(r29)
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_801B7710
    lfs f0, 0x20(r29)
    clrlwi r0, r3, 25
    stfs f0, 0x20(r1)
    stb r0, 0x10(r29)
    b lbl_801B72B0
lbl_801B71A0:
    lhz r3, 0x1a(r29)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    lfd f1, lbl_8027BFE0(r2)
    stw r3, 0x34(r1)
    lfs f2, 0x1c(r29)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_801B71D4
    lfs f0, 0x24(r29)
    b lbl_801B71D8
lbl_801B71D4:
    lfs f0, 0x20(r29)
lbl_801B71D8:
    stfs f0, 0x20(r1)
    b lbl_801B72B0
lbl_801B71E0:
    lbz r3, 0x10(r29)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_801B7240
    rlwinm r0, r3, 0, 27, 25
    stb r0, 0x10(r29)
    lhz r3, 0x1a(r29)
    cmplwi r3, 0x0
    beq lbl_801B7230
    lis r0, 0x4330
    stw r3, 0x34(r1)
    lfs f3, 0x24(r29)
    stw r0, 0x30(r1)
    lfs f2, 0x20(r29)
    lfd f1, lbl_8027BFE0(r2)
    lfd f0, 0x30(r1)
    fsubs f2, f3, f2
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x28(r29)
    b lbl_801B7240
lbl_801B7230:
    lfs f0, lbl_8027BFD0(r2)
    stfs f0, 0x28(r29)
    lfs f0, 0x24(r29)
    stfs f0, 0x20(r29)
lbl_801B7240:
    lfs f2, 0x28(r29)
    lfs f1, 0x1c(r29)
    lfs f0, 0x20(r29)
    fmadds f0, f2, f1, f0
    stfs f0, 0x20(r1)
    b lbl_801B72B0
lbl_801B7258:
    lhz r3, 0x1a(r29)
    cmplwi r3, 0x0
    beq lbl_801B72A8
    lis r0, 0x4330
    stw r3, 0x34(r1)
    lfd f1, lbl_8027BFE0(r2)
    stw r0, 0x30(r1)
    lfd f6, lbl_8027BFE8(r2)
    lfd f0, 0x30(r1)
    lfs f2, 0x1c(r29)
    fsub f0, f0, f1
    lfs f3, 0x20(r29)
    lfs f4, 0x24(r29)
    lfs f5, 0x28(r29)
    fdiv f1, f6, f0
    lfs f6, 0x2c(r29)
    frsp f1, f1
    bl splGetHelmite
    stfs f1, 0x20(r1)
    b lbl_801B72B0
lbl_801B72A8:
    lfs f0, 0x24(r29)
    stfs f0, 0x20(r1)
lbl_801B72B0:
    mr r12, r31
    mr r3, r30
    addi r5, r1, 0x20
    lbz r4, 0x13(r29)
    mtctr r12
    bctrl
    b lbl_801B7710
lbl_801B72CC:
    mr r3, r29
    bl FObjLoadData
    b lbl_801B70D8
lbl_801B72D8:
    lbz r4, 0x10(r29)
    rlwinm. r3, r4, 0, 24, 24
    beq lbl_801B7458
    cmplwi r31, 0x0
    beq lbl_801B7458
    lbz r0, 0x12(r29)
    cmpwi r0, 0x2
    beq lbl_801B7374
    bge lbl_801B7308
    cmpwi r0, 0x1
    bge lbl_801B7334
    b lbl_801B7440
lbl_801B7308:
    cmpwi r0, 0x6
    beq lbl_801B7318
    bge lbl_801B7440
    b lbl_801B73E8
lbl_801B7318:
    cmpwi r3, 0x0
    beq lbl_801B7458
    lfs f0, 0x20(r29)
    clrlwi r0, r4, 25
    stfs f0, 0x14(r1)
    stb r0, 0x10(r29)
    b lbl_801B7440
lbl_801B7334:
    lhz r3, 0x1a(r29)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    lfd f1, lbl_8027BFE0(r2)
    stw r3, 0x34(r1)
    lfs f2, 0x1c(r29)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_801B7368
    lfs f0, 0x24(r29)
    b lbl_801B736C
lbl_801B7368:
    lfs f0, 0x20(r29)
lbl_801B736C:
    stfs f0, 0x14(r1)
    b lbl_801B7440
lbl_801B7374:
    rlwinm. r0, r4, 0, 26, 26
    beq lbl_801B73D0
    rlwinm r0, r4, 0, 27, 25
    stb r0, 0x10(r29)
    lhz r3, 0x1a(r29)
    cmplwi r3, 0x0
    beq lbl_801B73C0
    lis r0, 0x4330
    stw r3, 0x34(r1)
    lfs f3, 0x24(r29)
    stw r0, 0x30(r1)
    lfs f2, 0x20(r29)
    lfd f1, lbl_8027BFE0(r2)
    lfd f0, 0x30(r1)
    fsubs f2, f3, f2
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x28(r29)
    b lbl_801B73D0
lbl_801B73C0:
    lfs f0, lbl_8027BFD0(r2)
    stfs f0, 0x28(r29)
    lfs f0, 0x24(r29)
    stfs f0, 0x20(r29)
lbl_801B73D0:
    lfs f2, 0x28(r29)
    lfs f1, 0x1c(r29)
    lfs f0, 0x20(r29)
    fmadds f0, f2, f1, f0
    stfs f0, 0x14(r1)
    b lbl_801B7440
lbl_801B73E8:
    lhz r3, 0x1a(r29)
    cmplwi r3, 0x0
    beq lbl_801B7438
    lis r0, 0x4330
    stw r3, 0x34(r1)
    lfd f1, lbl_8027BFE0(r2)
    stw r0, 0x30(r1)
    lfd f6, lbl_8027BFE8(r2)
    lfd f0, 0x30(r1)
    lfs f2, 0x1c(r29)
    fsub f0, f0, f1
    lfs f3, 0x20(r29)
    lfs f4, 0x24(r29)
    lfs f5, 0x28(r29)
    fdiv f1, f6, f0
    lfs f6, 0x2c(r29)
    frsp f1, f1
    bl splGetHelmite
    stfs f1, 0x14(r1)
    b lbl_801B7440
lbl_801B7438:
    lfs f0, 0x24(r29)
    stfs f0, 0x14(r1)
lbl_801B7440:
    mr r12, r31
    mr r3, r30
    addi r5, r1, 0x14
    lbz r4, 0x13(r29)
    mtctr r12
    bctrl
lbl_801B7458:
    cmplwi r29, 0x0
    bne lbl_801B7468
    li r0, 0x0
    b lbl_801B7470
lbl_801B7468:
    lbz r0, 0x10(r29)
    clrlwi r0, r0, 28
lbl_801B7470:
    cmplwi r0, 0x3
    beq lbl_801B748C
    lis r4, lbl_80219D10@ha
    la r3, lbl_80276CD8(r13)
    addi r5, r4, lbl_80219D10@l
    li r4, 0x16c
    bl __assert
lbl_801B748C:
    lwz r4, 0x8(r29)
    lwz r3, 0x4(r29)
    lwz r0, 0xc(r29)
    subf r3, r4, r3
    cmplw r3, r0
    blt lbl_801B74AC
    li r3, 0x6
    b lbl_801B70D8
lbl_801B74AC:
    li r5, 0x0
    mr r4, r5
lbl_801B74B4:
    lwz r3, 0x4(r29)
    addi r0, r3, 0x1
    stw r0, 0x4(r29)
    lbz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 24, 24
    clrlwi r3, r3, 25
    slw r0, r3, r4
    addi r4, r4, 0x7
    or r5, r5, r0
    bne lbl_801B74B4
    sth r5, 0x1a(r29)
    cmplwi r29, 0x0
    lbz r0, 0x10(r29)
    ori r0, r0, 0x20
    stb r0, 0x10(r29)
    beq lbl_801B7504
    lbz r0, 0x10(r29)
    rlwinm r0, r0, 0, 24, 27
    ori r0, r0, 0x2
    stb r0, 0x10(r29)
lbl_801B7504:
    li r3, 0x2
    b lbl_801B70D8
lbl_801B750C:
    lhz r5, 0x1a(r29)
    lis r4, 0x4330
    stw r4, 0x30(r1)
    lfd f5, lbl_8027BFE0(r2)
    stw r5, 0x34(r1)
    lfs f2, 0x1c(r29)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f5
    fcmpo cr0, f0, f2
    cror eq, lt, eq
    bne lbl_801B7580
    stw r5, 0x3c(r1)
    cmplwi r29, 0x0
    li r3, 0x3
    stw r4, 0x38(r1)
    lfd f0, 0x38(r1)
    stw r5, 0x34(r1)
    fsubs f0, f0, f5
    stw r4, 0x30(r1)
    fsubs f0, f2, f0
    lfd f1, 0x30(r1)
    fsubs f31, f1, f5
    stfs f0, 0x1c(r29)
    beq lbl_801B70D8
    lbz r4, 0x10(r29)
    clrlwi r0, r3, 28
    rlwimi r0, r4, 0, 24, 27
    stb r0, 0x10(r29)
    b lbl_801B70D8
lbl_801B7580:
    cmplwi r31, 0x0
    beq lbl_801B76D4
    lbz r0, 0x12(r29)
    cmpwi r0, 0x2
    beq lbl_801B7604
    bge lbl_801B75A4
    cmpwi r0, 0x1
    bge lbl_801B75D4
    b lbl_801B76BC
lbl_801B75A4:
    cmpwi r0, 0x6
    beq lbl_801B75B4
    bge lbl_801B76BC
    b lbl_801B7674
lbl_801B75B4:
    lbz r3, 0x10(r29)
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_801B76D4
    lfs f0, 0x20(r29)
    clrlwi r0, r3, 25
    stfs f0, 0x8(r1)
    stb r0, 0x10(r29)
    b lbl_801B76BC
lbl_801B75D4:
    stw r5, 0x3c(r1)
    stw r4, 0x38(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f5
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_801B75F8
    lfs f0, 0x24(r29)
    b lbl_801B75FC
lbl_801B75F8:
    lfs f0, 0x20(r29)
lbl_801B75FC:
    stfs f0, 0x8(r1)
    b lbl_801B76BC
lbl_801B7604:
    lbz r3, 0x10(r29)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_801B765C
    rlwinm r0, r3, 0, 27, 25
    stb r0, 0x10(r29)
    lhz r0, 0x1a(r29)
    cmplwi r0, 0x0
    beq lbl_801B764C
    stw r0, 0x3c(r1)
    lfs f2, 0x24(r29)
    stw r4, 0x38(r1)
    lfs f1, 0x20(r29)
    lfd f0, 0x38(r1)
    fsubs f1, f2, f1
    fsubs f0, f0, f5
    fdivs f0, f1, f0
    stfs f0, 0x28(r29)
    b lbl_801B765C
lbl_801B764C:
    lfs f0, lbl_8027BFD0(r2)
    stfs f0, 0x28(r29)
    lfs f0, 0x24(r29)
    stfs f0, 0x20(r29)
lbl_801B765C:
    lfs f2, 0x28(r29)
    lfs f1, 0x1c(r29)
    lfs f0, 0x20(r29)
    fmadds f0, f2, f1, f0
    stfs f0, 0x8(r1)
    b lbl_801B76BC
lbl_801B7674:
    cmplwi r5, 0x0
    beq lbl_801B76B4
    stw r5, 0x3c(r1)
    lfd f1, lbl_8027BFE8(r2)
    stw r4, 0x38(r1)
    lfs f3, 0x20(r29)
    lfd f0, 0x38(r1)
    lfs f4, 0x24(r29)
    fsub f0, f0, f5
    lfs f5, 0x28(r29)
    lfs f6, 0x2c(r29)
    fdiv f1, f1, f0
    frsp f1, f1
    bl splGetHelmite
    stfs f1, 0x8(r1)
    b lbl_801B76BC
lbl_801B76B4:
    lfs f0, 0x24(r29)
    stfs f0, 0x8(r1)
lbl_801B76BC:
    mr r12, r31
    mr r3, r30
    addi r5, r1, 0x8
    lbz r4, 0x13(r29)
    mtctr r12
    bctrl
lbl_801B76D4:
    cmplwi r29, 0x0
    beq lbl_801B7710
    lbz r0, 0x10(r29)
    rlwinm r0, r0, 0, 24, 27
    ori r0, r0, 0x5
    stb r0, 0x10(r29)
    b lbl_801B7710
lbl_801B76F0:
    cmplwi r29, 0x0
    li r3, 0x4
    beq lbl_801B70D8
    lbz r4, 0x10(r29)
    clrlwi r0, r3, 28
    rlwimi r0, r4, 0, 24, 27
    stb r0, 0x10(r29)
    b lbl_801B70D8
lbl_801B7710:
    psq_l f31, 0x58(r1), 0, 0
    lwz r0, 0x64(r1)
    lfd f31, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void HSD_FObjInterpretAnimAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    mr r31, r3
    stw r30, 0x10(r1)
    mr r30, r5
    stw r29, 0xc(r1)
    mr r29, r4
    b lbl_801B777C
lbl_801B7764:
    fmr f1, f31
    mr r3, r31
    mr r4, r29
    mr r5, r30
    bl HSD_FObjInterpretAnim
    lwz r31, 0x0(r31)
lbl_801B777C:
    cmplwi r31, 0x0
    bne lbl_801B7764
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    lwz r29, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_FObjLoadDesc() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    addi r11, r1, 0x40
    bl _savegpr_22
    mr. r31, r3
    beq lbl_801B79B0
    bl HSD_FObjAlloc
    lwz r29, 0x0(r31)
    mr r23, r3
    cmplwi r29, 0x0
    beq lbl_801B795C
    bl HSD_FObjAlloc
    lwz r27, 0x0(r29)
    mr r30, r3
    cmplwi r27, 0x0
    beq lbl_801B790C
    bl HSD_FObjAlloc
    lwz r25, 0x0(r27)
    mr r28, r3
    cmplwi r25, 0x0
    beq lbl_801B78BC
    bl HSD_FObjAlloc
    lwz r24, 0x0(r25)
    mr r26, r3
    cmplwi r24, 0x0
    beq lbl_801B786C
    bl HSD_FObjAlloc
    mr r22, r3
    lwz r3, 0x0(r24)
    bl HSD_FObjLoadDesc
    stw r3, 0x0(r22)
    li r0, 0x0
    lfs f0, 0x8(r24)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    sth r3, 0x18(r22)
    lbz r3, 0xc(r24)
    stb r3, 0x13(r22)
    lbz r3, 0xd(r24)
    stb r3, 0x14(r22)
    lbz r3, 0xe(r24)
    stb r3, 0x15(r22)
    lwz r3, 0x10(r24)
    stw r3, 0x8(r22)
    lwz r3, 0x4(r24)
    stw r3, 0xc(r22)
    stb r0, 0x10(r22)
    b lbl_801B7870
lbl_801B786C:
    li r22, 0x0
lbl_801B7870:
    stw r22, 0x0(r26)
    li r0, 0x0
    lfs f0, 0x8(r25)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    sth r3, 0x18(r26)
    lbz r3, 0xc(r25)
    stb r3, 0x13(r26)
    lbz r3, 0xd(r25)
    stb r3, 0x14(r26)
    lbz r3, 0xe(r25)
    stb r3, 0x15(r26)
    lwz r3, 0x10(r25)
    stw r3, 0x8(r26)
    lwz r3, 0x4(r25)
    stw r3, 0xc(r26)
    stb r0, 0x10(r26)
    b lbl_801B78C0
lbl_801B78BC:
    li r26, 0x0
lbl_801B78C0:
    stw r26, 0x0(r28)
    li r0, 0x0
    lfs f0, 0x8(r27)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    sth r3, 0x18(r28)
    lbz r3, 0xc(r27)
    stb r3, 0x13(r28)
    lbz r3, 0xd(r27)
    stb r3, 0x14(r28)
    lbz r3, 0xe(r27)
    stb r3, 0x15(r28)
    lwz r3, 0x10(r27)
    stw r3, 0x8(r28)
    lwz r3, 0x4(r27)
    stw r3, 0xc(r28)
    stb r0, 0x10(r28)
    b lbl_801B7910
lbl_801B790C:
    li r28, 0x0
lbl_801B7910:
    stw r28, 0x0(r30)
    li r0, 0x0
    lfs f0, 0x8(r29)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    sth r3, 0x18(r30)
    lbz r3, 0xc(r29)
    stb r3, 0x13(r30)
    lbz r3, 0xd(r29)
    stb r3, 0x14(r30)
    lbz r3, 0xe(r29)
    stb r3, 0x15(r30)
    lwz r3, 0x10(r29)
    stw r3, 0x8(r30)
    lwz r3, 0x4(r29)
    stw r3, 0xc(r30)
    stb r0, 0x10(r30)
    b lbl_801B7960
lbl_801B795C:
    li r30, 0x0
lbl_801B7960:
    stw r30, 0x0(r23)
    li r0, 0x0
    mr r3, r23
    lfs f0, 0x8(r31)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r4, 0xc(r1)
    sth r4, 0x18(r23)
    lbz r4, 0xc(r31)
    stb r4, 0x13(r23)
    lbz r4, 0xd(r31)
    stb r4, 0x14(r23)
    lbz r4, 0xe(r31)
    stb r4, 0x15(r23)
    lwz r4, 0x10(r31)
    stw r4, 0x8(r23)
    lwz r4, 0x4(r31)
    stw r4, 0xc(r23)
    stb r0, 0x10(r23)
    b lbl_801B79B4
lbl_801B79B0:
    li r3, 0x0
lbl_801B79B4:
    addi r11, r1, 0x40
    bl _restgpr_22
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void HSD_FObjAlloc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8024B128@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8024B128@l
    stw r31, 0xc(r1)
    bl HSD_ObjAlloc
    mr. r31, r3
    bne lbl_801B7A00
    la r3, lbl_80276CD8(r13)
    li r4, 0x2f3
    la r5, lbl_80276CE0(r13)
    bl __assert
lbl_801B7A00:
    mr r3, r31
    li r4, 0x0
    li r5, 0x30
    bl memset
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_FObjFree() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8024B128@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_8024B128@l
    bl HSD_ObjFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (30/09/26 22:49) — T5.45: C del port de las FObj (curvas de animación de HSD). Transcrito del asm de GNT4:
 * - las funciones «All» y HSD_FObjLoadDesc/RemoveAll, que el asm desenrolla o lleva en línea, van como bucles o
 *   recursión con el mismo orden de lecturas, reservas y liberaciones;
 * - FObjLoadData decodifica un paquete de claves (valores en LE, escalados con 1 << frac) con la semántica de Gekko:
 *   conversiones enteras exactas, fdivs en simple y desplazamientos con PPC_SLW (los varint pueden pasar de 32);
 * - HSD_FObjInterpretAnim es la máquina de estados del asm (FOBJ_STATE_MASK en flags); un estado 7-15 hace que el
 *   asm vuelva a comparar sin fin (se cuelga) y el C hace lo mismo. */
#include "sysdolphin/fobj.h"
#include "sysdolphin/objalloc.h"
#include "guest/ppcfp.h"
#include "guest/ppcint.h"

extern HSD_ObjAllocData lbl_8024B128;  /* reserva de FObj (0x30 B) */
extern char lbl_80276CD8[7];           /* "fobj.c" */
extern char lbl_80276CE0[4];           /* aserto de HSD_FObjAlloc */
extern char lbl_80219D10[];            /* aserto de HSD_FObjInterpretAnim (estado 3) */
extern char lbl_80219D28[];            /* aserto de FObjLoadData (estado 1 o 2) */
void __assert(char* file, int line, char* cond);
void* memset(void* p, int c, GSIZE n);

s32 FObjLoadData(HSD_FObj* fobj);

HSD_FObj* HSD_FObjAlloc(void) {
    HSD_FObj* fobj = (HSD_FObj*)HSD_ObjAlloc(&lbl_8024B128);

    if (fobj == NULL) {
        __assert(lbl_80276CD8, 0x2F3, lbl_80276CE0);
    }
    memset(fobj, 0, sizeof(HSD_FObj));
    return fobj;
}

void HSD_FObjFree(HSD_FObj* fobj) {
    HSD_ObjFree(&lbl_8024B128, (void*)fobj);
}

void HSD_FObjRemove(HSD_FObj* fobj) {
    if (fobj != NULL) {
        HSD_FObjFree(fobj);
    }
}

/* el asm desenrolla ocho niveles: lee toda la cadena de next antes de liberar y libera de la cola a la cabeza */
void HSD_FObjRemoveAll(HSD_FObj* fobj) {
    if (fobj != NULL) {
        HSD_FObjRemoveAll(DP(HSD_FObj, fobj->next));
        HSD_FObjRemove(fobj);
    }
}

/* reserva primero la FObj de este descriptor y después baja al siguiente, como el asm desenrollado */
HSD_FObj* HSD_FObjLoadDesc(HSD_FObjDesc* desc) {
    HSD_FObj* fobj;

    if (desc == NULL) {
        return NULL;
    }
    fobj = HSD_FObjAlloc();
    DP_SET(fobj->next, HSD_FObjLoadDesc(DP(HSD_FObjDesc, desc->next)));
    fobj->startframe = (s16)PPC_FCTIWZ(desc->startframe);
    fobj->obj_type = desc->type;
    fobj->frac_value = desc->frac_value;
    fobj->frac_slope = desc->frac_slope;
    fobj->ad_head = desc->ad;
    fobj->length = desc->length;
    fobj->flags = 0;
    return fobj;
}

static void FObjSetState(HSD_FObj* fobj, u32 state) {
    fobj->flags = (fobj->flags & 0xF0) | (state & FOBJ_STATE_MASK);
}

/* HSD_FObjReqAnim en línea */
void HSD_FObjReqAnimAll(HSD_FObj* fobj, f32 startframe) {
    for (; fobj != NULL; fobj = DP(HSD_FObj, fobj->next)) {
        fobj->ad = fobj->ad_head;
        fobj->time = (f32)fobj->startframe + startframe;
        fobj->op = 0;
        fobj->op_intrp = 0;
        fobj->flags &= ~FOBJ_KEY_PEND;
        fobj->nb_pack = 0;
        fobj->fterm = 0;
        fobj->p0 = 0.0f;
        fobj->p1 = 0.0f;
        fobj->d0 = 0.0f;
        fobj->d1 = 0.0f;
        FObjSetState(fobj, 1);
    }
}

/* HSD_FObjStopAnim en línea: si la curva está en una clave, se aplica antes de parar */
void HSD_FObjStopAnimAll(HSD_FObj* fobj, void* obj, HSD_ObjUpdateFunc obj_update, f32 rate) {
    for (; fobj != NULL; fobj = DP(HSD_FObj, fobj->next)) {
        if (fobj->op_intrp == HSD_A_OP_KEY) {
            HSD_FObjInterpretAnim(fobj, obj, obj_update, rate);
        }
        FObjSetState(fobj, 0);
    }
}

/* byte del flujo de claves y avance del cursor (el asm guarda ad antes de leer cada byte) */
static u8 FObjReadByte(HSD_FObj* fobj) {
    u32 ad = fobj->ad;

    fobj->ad = ad + 1;
    return *DP(u8, ad);
}

/* un valor del flujo en el formato frac (en línea en el asm, una copia por caso) */
static f32 FObjParseValue(HSD_FObj* fobj, u8 frac) {
    f32 v;
    u32 bits;
    u32 ad;

    if (frac == 0) { /* float en little-endian, byte a byte */
        bits = FObjReadByte(fobj);
        bits |= (u32)FObjReadByte(fobj) << 8;
        bits |= (u32)FObjReadByte(fobj) << 16;
        bits |= (u32)FObjReadByte(fobj) << 24;
        memcpy(&v, &bits, 4);
        return v;
    }
    ad = fobj->ad;
    switch (frac & 0xE0) {
    case 0x60: /* s8 */
        fobj->ad = ad + 1;
        v = (f32)(s8)*DP(u8, ad);
        break;
    case 0x80: /* u8 */
        fobj->ad = ad + 1;
        v = (f32)*DP(u8, ad);
        break;
    case 0x20: /* s16 LE */
        fobj->ad = ad + 2;
        v = (f32)(s16)(*DP(u8, ad) | (*DP(u8, ad + 1) << 8));
        break;
    case 0x40: /* u16 LE */
        fobj->ad = ad + 2;
        v = (f32)(u16)(*DP(u8, ad) | (*DP(u8, ad + 1) << 8));
        break;
    default:
        return 0.0f;
    }
    return v / (f32)(s32)(1u << (frac & 0x1F));
}

/* aserto de FObjLoadData: estado 1 o 2 */
static void FObjAssertLoad(u32 state, int line) {
    if (!(state - 1 <= 1)) {
        __assert(lbl_80276CD8, line, lbl_80219D28);
    }
}

/* estado que deja FObjLoadData tras cargar una clave: 3 (leer duración) si venía de 1, si no 4 */
static s32 FObjLoadedState(HSD_FObj* fobj, u32 state) {
    s32 next = state == 1 ? 3 : 4;

    FObjSetState(fobj, next);
    return next;
}

s32 FObjLoadData(HSD_FObj* fobj) {
    u32 state;

    if (fobj->ad - fobj->ad_head >= fobj->length) {
        return 6;
    }
    fobj->op_intrp = fobj->op;
    if (fobj->nb_pack == 0) {
        u32 n;
        u32 shift = 3;
        u8 b;

        fobj->op = *DP(u8, fobj->ad) & 0xF;
        b = FObjReadByte(fobj);
        n = ((b >> 4) & 7) + 1;
        while (b & 0x80) {
            b = FObjReadByte(fobj);
            n += PPC_SLW(b & 0x7F, shift);
            shift += 7;
        }
        fobj->nb_pack = n;
    }
    fobj->nb_pack--;
    switch (fobj->op) {
    case HSD_A_OP_CON:
    case HSD_A_OP_LIN:
        state = fobj->flags & FOBJ_STATE_MASK;
        FObjAssertLoad(state, fobj->op == HSD_A_OP_CON ? 0x17F : 0x193);
        fobj->p0 = fobj->p1;
        fobj->p1 = FObjParseValue(fobj, fobj->frac_value);
        if (fobj->op_intrp != HSD_A_OP_SLP) {
            fobj->d0 = fobj->d1;
            fobj->d1 = 0.0f;
        }
        return FObjLoadedState(fobj, state);
    case HSD_A_OP_SPL0:
        state = fobj->flags & FOBJ_STATE_MASK;
        FObjAssertLoad(state, 0x1A7);
        fobj->p0 = fobj->p1;
        fobj->d0 = fobj->d1;
        fobj->p1 = FObjParseValue(fobj, fobj->frac_value);
        fobj->d1 = 0.0f;
        return FObjLoadedState(fobj, state);
    case HSD_A_OP_SPL:
        state = fobj->flags & FOBJ_STATE_MASK;
        FObjAssertLoad(state, 0x1B9);
        fobj->p0 = fobj->p1;
        fobj->p1 = FObjParseValue(fobj, fobj->frac_value);
        fobj->d0 = fobj->d1;
        fobj->d1 = FObjParseValue(fobj, fobj->frac_slope);
        return FObjLoadedState(fobj, state);
    case HSD_A_OP_SLP:
        FObjAssertLoad(fobj->flags & FOBJ_STATE_MASK, 0x1CC);
        fobj->d0 = fobj->d1;
        fobj->d1 = FObjParseValue(fobj, fobj->frac_slope);
        return fobj->flags & FOBJ_STATE_MASK;
    case HSD_A_OP_KEY:
        state = fobj->flags & FOBJ_STATE_MASK;
        FObjAssertLoad(state, 0x1E9);
        if (fobj->flags & FOBJ_KEY_PEND) {
            fobj->op_intrp = fobj->op;
            fobj->flags &= ~FOBJ_KEY_PEND;
            fobj->flags |= FOBJ_KEY_VALUE;
            fobj->p0 = fobj->p1;
        }
        fobj->p1 = FObjParseValue(fobj, fobj->frac_value);
        fobj->flags |= FOBJ_KEY_PEND;
        return FObjLoadedState(fobj, state);
    default:
        return 0;
    }
}

/* valor interpolado según op_intrp (tres copias en línea en el asm); 0 si no hay valor que entregar (clave ya
 * entregada). El caso por defecto (op_intrp 0 o > 6) no escribe *val: el original entrega lo que haya en su hueco de
 * la pila (uno distinto por estado: 0x8, 0x14 y 0x20(r1)); el port usa un gf32 por estado, a 0 al entrar. */
static int FObjGetValue(HSD_FObj* fobj, gf32* val) {
    switch (fobj->op_intrp) {
    case HSD_A_OP_CON:
        val->v = fobj->time >= (f32)fobj->fterm ? fobj->p1 : fobj->p0;
        break;
    case HSD_A_OP_LIN:
        if (fobj->flags & FOBJ_FTERM_NEW) {
            fobj->flags &= ~FOBJ_FTERM_NEW;
            if (fobj->fterm != 0) {
                fobj->d0 = (fobj->p1 - fobj->p0) / (f32)fobj->fterm;
            } else {
                fobj->d0 = 0.0f;
                fobj->p0 = fobj->p1;
            }
        }
        val->v = PPC_FMADDS(fobj->d0, fobj->time, fobj->p0);
        break;
    case HSD_A_OP_SPL0:
    case HSD_A_OP_SPL:
    case HSD_A_OP_SLP:
        if (fobj->fterm != 0) {
            val->v = splGetHelmite(PPC_FRSP(1.0 / (f64)fobj->fterm), fobj->time, fobj->p0, fobj->p1, fobj->d0,
                                   fobj->d1);
        } else {
            val->v = fobj->p1;
        }
        break;
    case HSD_A_OP_KEY:
        if (!(fobj->flags & FOBJ_KEY_VALUE)) {
            return 0;
        }
        val->v = fobj->p0;
        fobj->flags &= ~FOBJ_KEY_VALUE;
        break;
    default:
        break;
    }
    return 1;
}

void HSD_FObjInterpretAnim(HSD_FObj* fobj, void* obj, HSD_ObjUpdateFunc obj_update, f32 rate) {
    f32 frame = 0.0f;
    s32 state;
    gf32 val3, val4, val6; /* huecos de la pila del asm para los estados 3, 4 y 6 */

    val3.v = val4.v = val6.v = 0.0f;
    if (fobj == NULL) {
        return;
    }
    state = fobj->flags & FOBJ_STATE_MASK;
    if (state == 0) {
        return;
    }
    fobj->time = fobj->time + rate;
    if (fobj->time < 0.0) {
        return;
    }
    for (;;) {
        switch (state) {
        case 0:
            return;
        case 1:
        case 2: /* cargar la siguiente clave */
            state = FObjLoadData(fobj);
            break;
        case 3: /* entregar el valor final del tramo y leer la duración del siguiente */
            if ((fobj->flags & FOBJ_KEY_VALUE) && obj_update != NULL && FObjGetValue(fobj, &val3)) {
                GFNCALL(HSD_ObjUpdateFunc, GA_RAW(obj_update))(obj, fobj->obj_type, (void*)&val3);
            }
            if ((fobj->flags & FOBJ_STATE_MASK) != 3) {
                __assert(lbl_80276CD8, 0x16C, lbl_80219D10);
            }
            if (fobj->ad - fobj->ad_head >= fobj->length) {
                state = 6;
                break;
            }
            {
                u32 v = 0;
                u32 shift = 0;
                u8 b;

                do {
                    b = FObjReadByte(fobj);
                    v |= PPC_SLW(b & 0x7F, shift);
                    shift += 7;
                } while (b & 0x80);
                fobj->fterm = v;
            }
            fobj->flags |= FOBJ_FTERM_NEW;
            FObjSetState(fobj, 2);
            state = 2;
            break;
        case 4: /* avanzar dentro del tramo */
            if ((f32)fobj->fterm <= fobj->time) {
                fobj->time = fobj->time - (f32)fobj->fterm;
                frame = (f32)fobj->fterm;
                FObjSetState(fobj, 3);
                state = 3;
                break;
            }
            if (obj_update != NULL && FObjGetValue(fobj, &val4)) {
                GFNCALL(HSD_ObjUpdateFunc, GA_RAW(obj_update))(obj, fobj->obj_type, (void*)&val4);
            }
            FObjSetState(fobj, 5);
            return;
        case 5:
            FObjSetState(fobj, 4);
            state = 4;
            break;
        case 6: /* fin del flujo */
            fobj->time = fobj->time + frame;
            if (fobj->flags & FOBJ_KEY_PEND) {
                fobj->op_intrp = fobj->op;
                fobj->flags &= ~FOBJ_KEY_PEND;
                fobj->flags |= FOBJ_KEY_VALUE;
                fobj->p0 = fobj->p1;
            }
            if (obj_update != NULL && FObjGetValue(fobj, &val6)) {
                GFNCALL(HSD_ObjUpdateFunc, GA_RAW(obj_update))(obj, fobj->obj_type, (void*)&val6);
            }
            return;
        default: /* estado inválido: el asm vuelve a la comparación sin fin */
            break;
        }
    }
}

void HSD_FObjInterpretAnimAll(HSD_FObj* fobj, void* obj, HSD_ObjUpdateFunc obj_update, f32 rate) {
    for (; fobj != NULL; fobj = DP(HSD_FObj, fobj->next)) {
        HSD_FObjInterpretAnim(fobj, obj, obj_update, rate);
    }
}
#endif
