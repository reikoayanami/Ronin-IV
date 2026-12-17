/* RKO (08/10/26 13:50) — T5.54: game/code_8000e000.c (0x8000E000-0x8000E744, G4NJDA; trozo sin nombre en el hueco entre dbgline.c y slib_res.c, sin parches de SCON4; decomp propio desde el asm de GNT4): impresión de depuración (GLIB_DPrintf, fn_8000E654, fn_8000E6A0 y vecinas, 10 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void SLIB_M_Free__FUlPv();
extern u8 lbl_802229E0[];
extern u8 lbl_80222BA8[];
extern const gf64 lbl_80277CD0;
extern const gf32 lbl_80277CD8;
extern const gf32 lbl_80277CDC;
extern const u8 lbl_80277CE0[3];
extern const u8 lbl_80277CE4[3];
extern const gf32 lbl_80277CE8;
extern const gf32 lbl_80277CEC;
void vsprintf();
void fn_8000E000();
void fn_8000E13C();
void fn_8000E298();
void GLIB_DPrintf();
void fn_8000E540();
void fn_8000E554();
void fn_8000E570();
void fn_8000E608();
void fn_8000E654();
void fn_8000E6A0();

asm void fn_8000E000() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    bne cr1, lbl_8000E038
    stfd f1, 0x28(r1)
    stfd f2, 0x30(r1)
    stfd f3, 0x38(r1)
    stfd f4, 0x40(r1)
    stfd f5, 0x48(r1)
    stfd f6, 0x50(r1)
    stfd f7, 0x58(r1)
    stfd f8, 0x60(r1)
lbl_8000E038:
    lis r11, lbl_802229E0@ha
    stw r3, 0x8(r1)
    addi r30, r11, lbl_802229E0@l
    lwz r11, 0xc(r30)
    lwz r12, 0x8(r30)
    subi r0, r11, 0x1
    stw r4, 0xc(r1)
    cmpw r12, r0
    stw r5, 0x10(r1)
    stw r6, 0x14(r1)
    stw r7, 0x18(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x20(r1)
    stw r10, 0x24(r1)
    blt lbl_8000E07C
    li r3, -0x1
    b lbl_8000E124
lbl_8000E07C:
    cmpwi r12, 0x0
    beq lbl_8000E08C
    lwz r5, 0x14(r30)
    stw r5, -0x9c(r5)
lbl_8000E08C:
    lis r6, lbl_802229E0@ha
    li r8, 0x0
    addi r31, r6, lbl_802229E0@l
    addi r0, r1, 0x8
    lwz r9, 0x14(r31)
    addi r6, r1, 0x98
    lis r7, 0x202
    addi r5, r1, 0x68
    stw r8, 0x0(r9)
    stw r8, 0x4(r9)
    lfs f0, 0x18(r31)
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r8, 0x7c(r1)
    stw r8, 0x8(r9)
    lfs f0, 0x1c(r31)
    fctiwz f0, f0
    stfd f0, 0x80(r1)
    lwz r8, 0x84(r1)
    stw r8, 0xc(r9)
    stw r3, 0x10(r9)
    addi r3, r9, 0x1c
    stfs f1, 0x14(r9)
    stfs f2, 0x18(r9)
    stw r7, 0x68(r1)
    stw r6, 0x6c(r1)
    stw r0, 0x70(r1)
    bl vsprintf
    lwz r5, 0x8(r30)
    li r3, 0x0
    lfs f0, lbl_80277CD8(r2)
    lwz r4, 0x14(r31)
    addi r0, r5, 0x1
    stw r0, 0x8(r30)
    addi r0, r4, 0x9c
    stw r0, 0x14(r31)
    stfs f0, 0x18(r31)
    stfs f0, 0x1c(r31)
lbl_8000E124:
    lwz r0, 0x94(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_8000E13C() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    bne cr1, lbl_8000E174
    stfd f1, 0x28(r1)
    stfd f2, 0x30(r1)
    stfd f3, 0x38(r1)
    stfd f4, 0x40(r1)
    stfd f5, 0x48(r1)
    stfd f6, 0x50(r1)
    stfd f7, 0x58(r1)
    stfd f8, 0x60(r1)
lbl_8000E174:
    lis r11, lbl_802229E0@ha
    stw r3, 0x8(r1)
    addi r30, r11, lbl_802229E0@l
    lwz r11, 0xc(r30)
    lwz r12, 0x8(r30)
    subi r0, r11, 0x1
    stw r4, 0xc(r1)
    cmpw r12, r0
    stw r5, 0x10(r1)
    stw r6, 0x14(r1)
    stw r7, 0x18(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x20(r1)
    stw r10, 0x24(r1)
    blt lbl_8000E1B8
    li r3, -0x1
    b lbl_8000E280
lbl_8000E1B8:
    cmpwi r12, 0x0
    beq lbl_8000E1C8
    lwz r4, 0x14(r30)
    stw r4, -0x9c(r4)
lbl_8000E1C8:
    lis r4, lbl_802229E0@ha
    li r8, 0x0
    addi r31, r4, lbl_802229E0@l
    addi r6, r1, 0x98
    lwz r9, 0x14(r31)
    mr r4, r3
    addi r0, r1, 0x8
    lis r7, 0x102
    stw r8, 0x0(r9)
    addi r5, r1, 0x68
    addi r3, r9, 0x1c
    stw r8, 0x4(r9)
    lfs f0, 0x18(r31)
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r8, 0x7c(r1)
    stw r8, 0x8(r9)
    lfs f0, 0x1c(r31)
    fctiwz f0, f0
    stfd f0, 0x80(r1)
    lwz r8, 0x84(r1)
    stw r8, 0xc(r9)
    lbz r8, 0x31(r31)
    stb r8, 0x10(r9)
    lbz r8, 0x32(r31)
    stb r8, 0x11(r9)
    lbz r8, 0x33(r31)
    stb r8, 0x12(r9)
    lbz r8, 0x34(r31)
    stb r8, 0x13(r9)
    stfs f1, 0x14(r9)
    stfs f2, 0x18(r9)
    stw r7, 0x68(r1)
    stw r6, 0x6c(r1)
    stw r0, 0x70(r1)
    bl vsprintf
    lwz r5, 0x8(r30)
    li r3, 0x0
    lfs f0, lbl_80277CD8(r2)
    lwz r4, 0x14(r31)
    addi r0, r5, 0x1
    stw r0, 0x8(r30)
    addi r0, r4, 0x9c
    stw r0, 0x14(r31)
    stfs f0, 0x18(r31)
    stfs f0, 0x1c(r31)
lbl_8000E280:
    lwz r0, 0x94(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_8000E298() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    bne cr1, lbl_8000E2D0
    stfd f1, 0x28(r1)
    stfd f2, 0x30(r1)
    stfd f3, 0x38(r1)
    stfd f4, 0x40(r1)
    stfd f5, 0x48(r1)
    stfd f6, 0x50(r1)
    stfd f7, 0x58(r1)
    stfd f8, 0x60(r1)
lbl_8000E2D0:
    lis r11, lbl_802229E0@ha
    stw r3, 0x8(r1)
    addi r30, r11, lbl_802229E0@l
    lwz r11, 0xc(r30)
    lwz r12, 0x8(r30)
    subi r0, r11, 0x1
    stw r4, 0xc(r1)
    cmpw r12, r0
    stw r5, 0x10(r1)
    stw r6, 0x14(r1)
    stw r7, 0x18(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x20(r1)
    stw r10, 0x24(r1)
    blt lbl_8000E314
    li r3, -0x1
    b lbl_8000E3C4
lbl_8000E314:
    cmpwi r12, 0x0
    beq lbl_8000E324
    lwz r5, 0x14(r30)
    stw r5, -0x9c(r5)
lbl_8000E324:
    lis r6, lbl_802229E0@ha
    li r8, 0x0
    addi r31, r6, lbl_802229E0@l
    addi r0, r1, 0x8
    lwz r9, 0x14(r31)
    addi r6, r1, 0x98
    lis r7, 0x200
    addi r5, r1, 0x68
    stw r8, 0x0(r9)
    stw r8, 0x4(r9)
    lfs f0, 0x18(r31)
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r8, 0x7c(r1)
    stw r8, 0x8(r9)
    lfs f0, 0x1c(r31)
    fctiwz f0, f0
    stfd f0, 0x80(r1)
    lwz r8, 0x84(r1)
    stw r8, 0xc(r9)
    stw r3, 0x10(r9)
    addi r3, r9, 0x1c
    lfs f0, 0x28(r31)
    stfs f0, 0x14(r9)
    lfs f0, 0x2c(r31)
    stfs f0, 0x18(r9)
    stw r7, 0x68(r1)
    stw r6, 0x6c(r1)
    stw r0, 0x70(r1)
    bl vsprintf
    lwz r5, 0x8(r30)
    li r3, 0x0
    lfs f0, lbl_80277CD8(r2)
    lwz r4, 0x14(r31)
    addi r0, r5, 0x1
    stw r0, 0x8(r30)
    addi r0, r4, 0x9c
    stw r0, 0x14(r31)
    stfs f0, 0x18(r31)
    stfs f0, 0x1c(r31)
lbl_8000E3C4:
    lwz r0, 0x94(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void GLIB_DPrintf() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    bne cr1, lbl_8000E414
    stfd f1, 0x28(r1)
    stfd f2, 0x30(r1)
    stfd f3, 0x38(r1)
    stfd f4, 0x40(r1)
    stfd f5, 0x48(r1)
    stfd f6, 0x50(r1)
    stfd f7, 0x58(r1)
    stfd f8, 0x60(r1)
lbl_8000E414:
    lis r11, lbl_802229E0@ha
    stw r3, 0x8(r1)
    addi r30, r11, lbl_802229E0@l
    lwz r11, 0xc(r30)
    lwz r12, 0x8(r30)
    subi r0, r11, 0x1
    stw r4, 0xc(r1)
    cmpw r12, r0
    stw r5, 0x10(r1)
    stw r6, 0x14(r1)
    stw r7, 0x18(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x20(r1)
    stw r10, 0x24(r1)
    blt lbl_8000E458
    li r3, -0x1
    b lbl_8000E528
lbl_8000E458:
    cmpwi r12, 0x0
    beq lbl_8000E468
    lwz r4, 0x14(r30)
    stw r4, -0x9c(r4)
lbl_8000E468:
    lis r4, lbl_802229E0@ha
    li r8, 0x0
    addi r31, r4, lbl_802229E0@l
    addi r6, r1, 0x98
    lwz r9, 0x14(r31)
    mr r4, r3
    addi r0, r1, 0x8
    lis r7, 0x100
    stw r8, 0x0(r9)
    addi r5, r1, 0x68
    addi r3, r9, 0x1c
    stw r8, 0x4(r9)
    lfs f0, 0x18(r31)
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r8, 0x7c(r1)
    stw r8, 0x8(r9)
    lfs f0, 0x1c(r31)
    fctiwz f0, f0
    stfd f0, 0x80(r1)
    lwz r8, 0x84(r1)
    stw r8, 0xc(r9)
    lbz r8, 0x31(r31)
    stb r8, 0x10(r9)
    lbz r8, 0x32(r31)
    stb r8, 0x11(r9)
    lbz r8, 0x33(r31)
    stb r8, 0x12(r9)
    lbz r8, 0x34(r31)
    stb r8, 0x13(r9)
    lfs f0, 0x28(r31)
    stfs f0, 0x14(r9)
    lfs f0, 0x2c(r31)
    stfs f0, 0x18(r9)
    stw r7, 0x68(r1)
    stw r6, 0x6c(r1)
    stw r0, 0x70(r1)
    bl vsprintf
    lwz r5, 0x8(r30)
    li r3, 0x0
    lfs f0, lbl_80277CD8(r2)
    lwz r4, 0x14(r31)
    addi r0, r5, 0x1
    stw r0, 0x8(r30)
    addi r0, r4, 0x9c
    stw r0, 0x14(r31)
    stfs f0, 0x18(r31)
    stfs f0, 0x1c(r31)
lbl_8000E528:
    lwz r0, 0x94(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_8000E540() {
    nofralloc
    lis r3, lbl_802229E0@ha
    addi r3, r3, lbl_802229E0@l
    stfs f1, 0x28(r3)
    stfs f2, 0x2c(r3)
    blr
}

asm void fn_8000E554() {
    nofralloc
    lis r7, lbl_802229E0@ha
    addi r7, r7, lbl_802229E0@l
    stb r3, 0x31(r7)
    stb r4, 0x32(r7)
    stb r5, 0x33(r7)
    stb r6, 0x34(r7)
    blr
}

asm void fn_8000E570() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r5, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    beq lbl_8000E5A4
    la r3, lbl_80277CE0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8000E5F0
lbl_8000E5A4:
    la r3, lbl_80277CE4(r2)
    crclr 6
    bl GLIB_DPrintf
    lis r4, 0x4330
    xoris r3, r30, 0x8000
    xoris r0, r31, 0x8000
    stw r3, 0xc(r1)
    lis r3, lbl_802229E0@ha
    lfd f2, lbl_80277CD0(r2)
    stw r4, 0x8(r1)
    addi r3, r3, lbl_802229E0@l
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r4, 0x10(r1)
    lfd f0, 0x10(r1)
    stfs f1, 0x18(r3)
    fsubs f0, f0, f2
    stfs f0, 0x1c(r3)
lbl_8000E5F0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8000E608() {
    nofralloc
    stwu r1, -0x20(r1)
    lis r5, 0x4330
    xoris r3, r3, 0x8000
    xoris r0, r4, 0x8000
    stw r3, 0xc(r1)
    lis r3, lbl_802229E0@ha
    lfd f2, lbl_80277CD0(r2)
    addi r3, r3, lbl_802229E0@l
    stw r5, 0x8(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r5, 0x10(r1)
    lfd f0, 0x10(r1)
    stfs f1, 0x18(r3)
    fsubs f0, f0, f2
    stfs f0, 0x1c(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_8000E654() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802229E0@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_802229E0@l
    lwz r4, 0x10(r31)
    cmplwi r4, 0x0
    beq lbl_8000E684
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_8000E684:
    li r0, 0x0
    stw r0, 0x10(r31)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8000E6A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r7, r4
    lis r4, lbl_802229E0@ha
    stw r0, 0x14(r1)
    addi r6, r4, lbl_802229E0@l
    li r0, 0x0
    lis r5, lbl_80222BA8@ha
    stw r3, 0x4(r6)
    mulli r4, r7, 0x9c
    addi r3, r5, lbl_80222BA8@l
    stw r0, 0x0(r6)
    stw r7, 0xc(r6)
    bl F_LoadMalloc
    lis r4, lbl_802229E0@ha
    lfs f3, lbl_80277CDC(r2)
    addi r6, r4, lbl_802229E0@l
    li r4, 0xff
    lfs f1, lbl_80277CEC(r2)
    li r5, 0xc
    lfs f0, lbl_80277CD8(r2)
    li r0, 0x0
    lfs f2, lbl_80277CE8(r2)
    stw r3, 0x10(r6)
    stfs f3, 0x20(r6)
    stfs f2, 0x24(r6)
    stfs f1, 0x28(r6)
    stfs f1, 0x2c(r6)
    stb r5, 0x30(r6)
    stb r4, 0x31(r6)
    stb r4, 0x32(r6)
    stb r4, 0x33(r6)
    stb r4, 0x34(r6)
    stw r3, 0x14(r6)
    stw r0, 0x8(r6)
    stfs f0, 0x18(r6)
    stfs f0, 0x1c(r6)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (08/10/26 14:00) — T5.54: C del port. lbl_802229E0 (0x38 B, la comparte dbgline.c) es el gestor de los textos de
 * depuración: +0x4 parámetro de fn_8000E6A0, +0x8 entradas usadas, +0xC máximo, +0x10 bloque de entradas (F_LoadMalloc),
 * +0x14 siguiente entrada libre, +0x18/+0x1C posición del próximo texto (10000.0 = sin fijar), +0x20/+0x24 (0.0, 24.0),
 * +0x28/+0x2C tamaño (12.0), +0x30 byte 0xC y +0x31…+0x34 color RGBA. Cada entrada mide 0x9C (+0x1C el texto).
 * Las funciones de impresión (fn_8000E000, fn_8000E13C, fn_8000E298 y GLIB_DPrintf, variádicas con vsprintf) siguen
 * sin C del port (GLIB_DPrintf ya lo tiene desde T5.71 s2, al final). */
#include "game/slib.h"

extern u8 lbl_802229E0[];
extern const gf32 lbl_80277CD8;     /* 10000.0: posición sin fijar */
extern const gf32 lbl_80277CDC;     /* 0.0 */
extern const gf32 lbl_80277CE8;     /* 24.0 */
extern const gf32 lbl_80277CEC;     /* 12.0: tamaño por defecto */
#define DT_U32(o) (((gu32*)(lbl_802229E0 + (o)))->v)
#define DT_S32(o) (((gs32*)(lbl_802229E0 + (o)))->v)
#define DT_F32(o) (((gf32*)(lbl_802229E0 + (o)))->v)

/* tamaño de los textos siguientes */
void fn_8000E540(f32 w, f32 h) {
    DT_F32(0x28) = w;
    DT_F32(0x2C) = h;
}

/* color RGBA de los textos siguientes */
void fn_8000E554(u8 r, u8 g, u8 b, u8 a) {
    lbl_802229E0[0x31] = r;
    lbl_802229E0[0x32] = g;
    lbl_802229E0[0x33] = b;
    lbl_802229E0[0x34] = a;
}

/* posición del próximo texto */
void fn_8000E608(s32 x, s32 y) {
    DT_F32(0x18) = (f32)x;
    DT_F32(0x1C) = (f32)y;
}

/* liberar el bloque de entradas */
void fn_8000E654(void) {
    if (DT_U32(0x10) != 0) SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, DT_U32(0x10)));
    DT_U32(0x10) = 0;
}

/* crear el gestor con sitio para n entradas de 0x9C B */
void fn_8000E6A0(s32 a, s32 n) {
    u32 p;

    DT_S32(0x4) = a;
    DT_U32(0x0) = 0;
    DT_S32(0xC) = n;
    p = GADDR(F_LoadMalloc(lbl_80222BA8, (u32)n * 0x9C));
    DT_U32(0x10) = p;
    DT_F32(0x20) = lbl_80277CDC.v;
    DT_F32(0x24) = lbl_80277CE8.v;
    DT_F32(0x28) = lbl_80277CEC.v;
    DT_F32(0x2C) = lbl_80277CEC.v;
    lbl_802229E0[0x30] = 0xC;
    lbl_802229E0[0x31] = 0xFF;
    lbl_802229E0[0x32] = 0xFF;
    lbl_802229E0[0x33] = 0xFF;
    lbl_802229E0[0x34] = 0xFF;
    DT_U32(0x14) = p;
    DT_S32(0x8) = 0;
    DT_F32(0x18) = lbl_80277CD8.v;
    DT_F32(0x1C) = lbl_80277CD8.v;
}

/* RKO (21/10/26 19:38) — T5.71 s2: GLIB_DPrintf (34 626 llamadas como stub en sg4_entreno: los textos de la pausa de
 * depuración de SCON4 y sus submenús), desde el asm. Si queda sitio (usadas < máximo - 1, con signo; si no, -1), enlaza la
 * entrada anterior con esta (+0x0 de la anterior, salvo con 0 usadas), escribe la cabecera de la nueva (+0x0/+0x4 a 0,
 * posición +0x18/+0x1C con fctiwz en +0x8/+0xC, color +0x31…+0x34 en +0x10…+0x13, tamaño +0x28/+0x2C en +0x14/+0x18) y el
 * texto en +0x1C con vsprintf (sin tope, como el asm), cuenta la entrada, avanza +0x14 en 0x9C y deja la posición sin fijar
 * (10000.0). Devuelve 0. El vsprintf es el del host, como en print_text_to_screen (code_80042de8.c): los %s llegan como
 * punteros del host.
 * RKO (21/10/26 22:58) — T5.72: el vsprintf ya es el de MSL (msl_vsprintf, port/src/os/osreport.c): con el del host, %s NULL
 * daba «(null)» (MSL, nada), y %f, %e, %g, los formatos erróneos y la anchura > 509 salían distintos. Los argumentos
 * siguen llegando con los tipos del port (punteros del host para %s). */
#include <stdarg.h>
#include "guest/ppcfp.h"
int msl_vsprintf(char* s, const char* fmt, va_list ap);
int GLIB_DPrintf(const char* fmt, ...);

int GLIB_DPrintf(const char* fmt, ...) {
    va_list ap;
    u32 e;

    if (DT_S32(0x8) >= (s32)((u32)DT_S32(0xC) - 1u)) return -1;
    if (DT_S32(0x8) != 0) {
        e = DT_U32(0x14);
        DP(gu32, e - 0x9C)->v = e;
    }
    e = DT_U32(0x14);
    DP(gu32, e + 0x0)->v = 0;
    DP(gu32, e + 0x4)->v = 0;
    DP(gs32, e + 0x8)->v = PPC_FCTIWZ(DT_F32(0x18));
    DP(gs32, e + 0xC)->v = PPC_FCTIWZ(DT_F32(0x1C));
    DP(gu8, e + 0x10)->v = lbl_802229E0[0x31];
    DP(gu8, e + 0x11)->v = lbl_802229E0[0x32];
    DP(gu8, e + 0x12)->v = lbl_802229E0[0x33];
    DP(gu8, e + 0x13)->v = lbl_802229E0[0x34];
    DP(gf32, e + 0x14)->v = DT_F32(0x28);
    DP(gf32, e + 0x18)->v = DT_F32(0x2C);
    va_start(ap, fmt);
    msl_vsprintf(DP(char, e + 0x1C), fmt, ap);
    va_end(ap);
    DT_S32(0x8) = DT_S32(0x8) + 1;
    DT_U32(0x14) = DT_U32(0x14) + 0x9C;
    DT_F32(0x18) = lbl_80277CD8.v;
    DT_F32(0x1C) = lbl_80277CD8.v;
    return 0;
}

/* RKO (04/11/26 18:40) — T5.80 (P3): las tres variantes de GLIB_DPrintf y fn_8000E570, desde el asm (iguales en G4NJDA y SG4JDA). Mismo
 * gestor y misma forma que GLIB_DPrintf (arriba): sitio si usadas < máximo − 1 (con signo; si no, −1), enlace desde la entrada
 * anterior, cabecera, texto en +0x1C con el vsprintf de MSL (sin tope), una entrada más y la posición sin fijar (10000.0).
 * Cambian el color (+0x10…+0x13) y el tamaño (+0x14/+0x18) de la cabecera: fn_8000E000 los toma de los argumentos (el color
 * como palabra RGBA, stw), fn_8000E13C solo el tamaño (el color, del gestor) y fn_8000E298 solo el color (el tamaño, del
 * gestor). Los registros de la va_list del asm (2/2, 1/2 y 2/0 enteros/floats con nombre) dicen qué argumentos tienen nombre.
 * Las tres las llama la VM (seq.c, grupo 0x19 = SEQ_CmdPRT: el texto de depuración de los scripts).
 * RKO (04/11/26 19:15) — T5.80 (P3): prototipos con el orden de seq.c (el color k, la posición x/y y el formato; protoxtu): el
 * código x86 es el mismo (enteros y floats con nombre van en bancos de registros distintos; objdump igual) */
s32 fn_8000E000(s32 k, f32 w, f32 h, char* fmt, ...);
s32 fn_8000E13C(f32 w, f32 h, char* fmt, ...);
s32 fn_8000E298(s32 k, char* fmt, ...);
void fn_8000E570(s32 x, s32 y, s32 flag);
extern const char lbl_80277CE0[];   /* "#l" */
extern const char lbl_80277CE4[];   /* "#s" */

/* la entrada nueva (ya enlazada) con la posición: +0x0/+0x4 a 0, +0x8/+0xC = fctiwz de la posición */
static u32 dp_entry(void) {
    u32 e;

    if (DT_S32(0x8) != 0) {
        e = DT_U32(0x14);
        DP(gu32, e - 0x9C)->v = e;
    }
    e = DT_U32(0x14);
    DP(gu32, e + 0x0)->v = 0;
    DP(gu32, e + 0x4)->v = 0;
    DP(gs32, e + 0x8)->v = PPC_FCTIWZ(DT_F32(0x18));
    DP(gs32, e + 0xC)->v = PPC_FCTIWZ(DT_F32(0x1C));
    return e;
}

/* cuenta la entrada, avanza +0x14 y deja la posición sin fijar */
static int dp_done(void) {
    DT_S32(0x8) = DT_S32(0x8) + 1;
    DT_U32(0x14) = DT_U32(0x14) + 0x9C;
    DT_F32(0x18) = lbl_80277CD8.v;
    DT_F32(0x1C) = lbl_80277CD8.v;
    return 0;
}

s32 fn_8000E000(s32 k, f32 w, f32 h, char* fmt, ...) {
    va_list ap;
    u32 e;

    if (DT_S32(0x8) >= (s32)((u32)DT_S32(0xC) - 1u)) return -1;
    e = dp_entry();
    DP(gu32, e + 0x10)->v = (u32)k;
    DP(gf32, e + 0x14)->v = w;
    DP(gf32, e + 0x18)->v = h;
    va_start(ap, fmt);
    msl_vsprintf(DP(char, e + 0x1C), fmt, ap);
    va_end(ap);
    return dp_done();
}

s32 fn_8000E13C(f32 w, f32 h, char* fmt, ...) {
    va_list ap;
    u32 e;

    if (DT_S32(0x8) >= (s32)((u32)DT_S32(0xC) - 1u)) return -1;
    e = dp_entry();
    DP(gu8, e + 0x10)->v = lbl_802229E0[0x31];
    DP(gu8, e + 0x11)->v = lbl_802229E0[0x32];
    DP(gu8, e + 0x12)->v = lbl_802229E0[0x33];
    DP(gu8, e + 0x13)->v = lbl_802229E0[0x34];
    DP(gf32, e + 0x14)->v = w;
    DP(gf32, e + 0x18)->v = h;
    va_start(ap, fmt);
    msl_vsprintf(DP(char, e + 0x1C), fmt, ap);
    va_end(ap);
    return dp_done();
}

s32 fn_8000E298(s32 k, char* fmt, ...) {
    va_list ap;
    u32 e;

    if (DT_S32(0x8) >= (s32)((u32)DT_S32(0xC) - 1u)) return -1;
    e = dp_entry();
    DP(gu32, e + 0x10)->v = (u32)k;
    DP(gf32, e + 0x14)->v = DT_F32(0x28);
    DP(gf32, e + 0x18)->v = DT_F32(0x2C);
    va_start(ap, fmt);
    msl_vsprintf(DP(char, e + 0x1C), fmt, ap);
    va_end(ap);
    return dp_done();
}

/* con flag, el texto "#l" (GLIB_DPrintf); si no, "#s" y la posición del próximo texto (x, y) pasada a float (un redondeo) */
void fn_8000E570(s32 x, s32 y, s32 flag) {
    if (flag != 0) {
        GLIB_DPrintf(lbl_80277CE0);
        return;
    }
    GLIB_DPrintf(lbl_80277CE4);
    DT_F32(0x18) = (f32)x;
    DT_F32(0x1C) = (f32)y;
}
#endif
