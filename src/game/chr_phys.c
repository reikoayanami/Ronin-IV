/* RKO (27/09/26 14:09) — RKO (27/09/26 14:09) — T5.32: trozo de una TU sin nombre (0x800407D8-0x80042B30, G4NJDA; va detrás de chr_file.c): física del personaje. Empujes en tierra y aire (velocidad + aceleración con la tabla de senos, recortada), gravedad y suelo, posición de mundo (+0x19C) y orientación (+0x1B0) desde el modelo, ángulo y distancia al centro del escenario, reinicio. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
void MATH_atan2();
void PSVECDistance();
void PSVECMag();
void correct_forward_movement_towards_opponent();
void fn_8001D6E8();
void fn_8002C6E0();
void fn_8002C71C();
void fn_80042B30();
void fn_80042B58();
void fn_80042BAC();
void fn_80042C40();
void fn_80060A80();
void fn_80060AA0();
void fn_80060ABC();
void fn_80060AF4();
void fn_80062050();
void fn_80062090();
void fn_800651D8();
void fn_800654B4();
void fn_80065500();
void fn_800655C4();
void fn_800D0E68();
extern u8 jumptable_80208920[];
extern u8 lbl_801FEF98[];
extern u8 lbl_801FF0F8[];
extern u8 lbl_80224B58[];
extern u8 lbl_802261D8[];
extern u8 lbl_8027703C[4];
extern const gf32 lbl_80278990;
extern const gf64 lbl_80278994;
extern const gf64 lbl_8027899C;
extern const u8 lbl_802789A4[7];
extern const gf64 lbl_802789AC;
extern const gf32 lbl_802789B4;
extern const gf64 lbl_802789B8;
extern const gf32 lbl_802789C0;
extern const gf64 lbl_802789C8;
extern const gf64 lbl_802789D0;
extern const gf64 lbl_802789D8;
extern const gf64 lbl_802789E0;
extern const gf32 lbl_802789E8;
extern const gf32 lbl_802789EC;
extern const gf32 lbl_802789F0;
extern const gf32 lbl_802789F4;
extern const gf32 lbl_802789F8;
extern const gf64 lbl_80278A00;
extern const gf64 lbl_80278A08;
extern const gf64 lbl_80278A10;
extern const u8 lbl_80278A18[2];
void movement_set_chr();
void fn_800407D8();
void fn_800409D8();
void fn_80040B68();
void fn_80040CA8();
void update_ground_push();
void fn_80041028();
void update_air_push();
void fn_800413E4();
void fn_80041790();
void fn_8004189C();
void fn_800419F8();
void fn_80041B18();
void fn_80041D10();
void fn_80041FC0();
void fn_80041FF8();
void fn_80042030();
void fn_80042160();
void fn_800421C4();
void fn_80042254();
void fn_80042280();
void reset_chr_physics();
void fn_80042330();
void fn_8004250C();
void fn_80042554();
void fn_800427FC();
void fn_80042960();
void fn_80042AC4();

asm void fn_800407D8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    la r3, lbl_80278990(r2)
    stw r30, 0x8(r1)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x110(r31)
    lis r3, lbl_801FEF98@ha
    addi r3, r3, lbl_801FEF98@l
    lfs f1, 0xa0(r30)
    lfs f2, 0xa4(r30)
    lfs f3, 0xa8(r30)
    lfs f4, 0xac(r30)
    crset 6
    bl GLIB_DPrintf
    lis r3, lbl_801FEF98@ha
    lfs f1, 0xb0(r30)
    lfs f2, 0xb4(r30)
    addi r3, r3, lbl_801FEF98@l
    lfs f3, 0xb8(r30)
    lfs f4, 0xbc(r30)
    crset 6
    bl GLIB_DPrintf
    lis r3, lbl_801FEF98@ha
    lfs f1, 0xc0(r30)
    lfs f2, 0xc4(r30)
    addi r3, r3, lbl_801FEF98@l
    lfs f3, 0xc8(r30)
    lfs f4, 0xcc(r30)
    crset 6
    bl GLIB_DPrintf
    la r3, lbl_80278994(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x110(r31)
    lis r3, lbl_801FEF98@ha
    addi r3, r3, lbl_801FEF98@l
    lfs f1, 0xd0(r30)
    lfs f2, 0xd4(r30)
    lfs f3, 0xd8(r30)
    lfs f4, 0xdc(r30)
    crset 6
    bl GLIB_DPrintf
    lis r3, lbl_801FEF98@ha
    lfs f1, 0xe0(r30)
    lfs f2, 0xe4(r30)
    addi r3, r3, lbl_801FEF98@l
    lfs f3, 0xe8(r30)
    lfs f4, 0xec(r30)
    crset 6
    bl GLIB_DPrintf
    lis r3, lbl_801FEF98@ha
    lfs f1, 0xf0(r30)
    lfs f2, 0xf4(r30)
    addi r3, r3, lbl_801FEF98@l
    lfs f3, 0xf8(r30)
    lfs f4, 0xfc(r30)
    crset 6
    bl GLIB_DPrintf
    la r3, lbl_8027899C(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x110(r31)
    lis r3, lbl_801FEF98@ha
    addi r3, r3, lbl_801FEF98@l
    lwz r4, 0x3c(r4)
    lwz r30, 0xa8(r4)
    lfs f1, 0x44(r30)
    lfs f2, 0x48(r30)
    lfs f3, 0x4c(r30)
    lfs f4, 0x50(r30)
    crset 6
    bl GLIB_DPrintf
    lis r3, lbl_801FEF98@ha
    lfs f1, 0x54(r30)
    lfs f2, 0x58(r30)
    addi r3, r3, lbl_801FEF98@l
    lfs f3, 0x5c(r30)
    lfs f4, 0x60(r30)
    crset 6
    bl GLIB_DPrintf
    lis r3, lbl_801FEF98@ha
    lfs f1, 0x64(r30)
    lfs f2, 0x68(r30)
    addi r3, r3, lbl_801FEF98@l
    lfs f3, 0x6c(r30)
    lfs f4, 0x70(r30)
    crset 6
    bl GLIB_DPrintf
    la r3, lbl_802789A4(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x110(r31)
    lis r3, lbl_801FEF98@ha
    addi r3, r3, lbl_801FEF98@l
    lwz r4, 0x3c(r4)
    lwz r31, 0x2c4(r4)
    lfs f1, 0x44(r31)
    lfs f2, 0x48(r31)
    lfs f3, 0x4c(r31)
    lfs f4, 0x50(r31)
    crset 6
    bl GLIB_DPrintf
    lis r3, lbl_801FEF98@ha
    lfs f1, 0x54(r31)
    lfs f2, 0x58(r31)
    addi r3, r3, lbl_801FEF98@l
    lfs f3, 0x5c(r31)
    lfs f4, 0x60(r31)
    crset 6
    bl GLIB_DPrintf
    lis r3, lbl_801FEF98@ha
    lfs f1, 0x64(r31)
    lfs f2, 0x68(r31)
    addi r3, r3, lbl_801FEF98@l
    lfs f3, 0x6c(r31)
    lfs f4, 0x70(r31)
    crset 6
    bl GLIB_DPrintf
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800409D8() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    lis r3, lbl_801FEF98@ha
    stw r30, 0x38(r1)
    addi r30, r3, lbl_801FEF98@l
    la r3, lbl_802789AC(r2)
    lwz r4, 0x1cc(r31)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x1d0(r31)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    addi r3, r30, 0x1c
    xoris r0, r4, 0x8000
    lfd f1, lbl_802789B8(r2)
    stw r0, 0xc(r1)
    lfs f4, lbl_802789B4(r2)
    lfd f0, 0x8(r1)
    lfs f2, 0x1d4(r31)
    fsubs f0, f0, f1
    lfs f3, 0x1d8(r31)
    fmuls f1, f4, f0
    crset 6
    bl GLIB_DPrintf
    lwz r4, 0x1f0(r31)
    lis r0, 0x4330
    stw r0, 0x10(r1)
    addi r3, r30, 0x3c
    xoris r0, r4, 0x8000
    lfd f1, lbl_802789B8(r2)
    stw r0, 0x14(r1)
    lfs f4, lbl_802789B4(r2)
    lfd f0, 0x10(r1)
    lfs f2, 0x1f4(r31)
    fsubs f0, f0, f1
    lfs f3, 0x1f8(r31)
    fmuls f1, f4, f0
    crset 6
    bl GLIB_DPrintf
    lwz r4, 0x1e4(r31)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    addi r3, r30, 0x5c
    xoris r0, r4, 0x8000
    lfd f1, lbl_802789B8(r2)
    stw r0, 0x1c(r1)
    lfs f4, lbl_802789B4(r2)
    lfd f0, 0x18(r1)
    lfs f2, 0x1e8(r31)
    fsubs f0, f0, f1
    lfs f3, 0x1ec(r31)
    fmuls f1, f4, f0
    crset 6
    bl GLIB_DPrintf
    lfs f1, 0x1dc(r31)
    addi r3, r30, 0x7c
    lfs f2, 0x1e0(r31)
    crset 6
    bl GLIB_DPrintf
    lwz r4, 0x1fc(r31)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    addi r3, r30, 0x94
    xoris r0, r4, 0x8000
    lfd f2, lbl_802789B8(r2)
    stw r0, 0x24(r1)
    lfs f3, lbl_802789B4(r2)
    lfd f1, 0x20(r1)
    lfs f0, 0x200(r31)
    fsubs f1, f1, f2
    lwz r4, 0x208(r31)
    fmuls f2, f3, f0
    fmuls f1, f3, f1
    crset 6
    bl GLIB_DPrintf
    lwz r4, 0x22c(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    addi r3, r30, 0xb0
    xoris r0, r4, 0x8000
    lfd f1, lbl_802789B8(r2)
    stw r0, 0x2c(r1)
    lfs f5, lbl_802789B4(r2)
    lfd f0, 0x28(r1)
    lfs f2, 0x20c(r31)
    fsubs f0, f0, f1
    lfs f3, 0x210(r31)
    lfs f4, 0x214(r31)
    fmuls f1, f5, f0
    crset 6
    bl GLIB_DPrintf
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80040B68() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r4, 0x4330
    lfd f5, lbl_802789B8(r2)
    stw r0, 0x44(r1)
    lis r5, lbl_801FEF98@ha
    lfs f6, lbl_802789B4(r2)
    stw r31, 0x3c(r1)
    addi r31, r5, lbl_801FEF98@l
    stw r30, 0x38(r1)
    mr r30, r3
    lwz r3, 0x1ac(r3)
    lwz r0, 0x1b0(r30)
    xoris r3, r3, 0x8000
    stw r4, 0x8(r1)
    xoris r0, r0, 0x8000
    lfs f1, 0x19c(r30)
    stw r3, 0xc(r1)
    addi r3, r31, 0xd4
    lfs f2, 0x1a0(r30)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f3, f0, f5
    stw r4, 0x10(r1)
    lfd f0, 0x10(r1)
    fmuls f4, f6, f3
    lfs f3, 0x1a4(r30)
    fsubs f0, f0, f5
    fmuls f5, f6, f0
    crset 6
    bl GLIB_DPrintf
    li r3, 0x0
    bl fn_80062090
    fmr f2, f1
    lfs f1, 0x174(r30)
    addi r3, r31, 0x100
    crset 6
    bl GLIB_DPrintf
    lwz r5, 0x1bc(r30)
    lis r4, 0x4330
    lwz r0, 0x1c0(r30)
    addi r3, r31, 0x120
    xoris r5, r5, 0x8000
    stw r4, 0x18(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_802789B8(r2)
    stw r5, 0x1c(r1)
    lfs f5, lbl_802789B4(r2)
    lfd f0, 0x18(r1)
    stw r0, 0x24(r1)
    fsubs f1, f0, f2
    lfs f3, 0x1c4(r30)
    stw r4, 0x20(r1)
    lfs f4, 0x1c8(r30)
    lfd f0, 0x20(r1)
    fmuls f1, f5, f1
    fsubs f0, f0, f2
    fmuls f2, f5, f0
    crset 6
    bl GLIB_DPrintf
    lwz r4, 0x1b4(r30)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    addi r3, r31, 0x144
    xoris r0, r4, 0x8000
    lfd f1, lbl_802789B8(r2)
    stw r0, 0x2c(r1)
    lfs f3, lbl_802789B4(r2)
    lfd f0, 0x28(r1)
    lfs f2, 0x1b8(r30)
    fsubs f0, f0, f1
    fmuls f1, f3, f0
    crset 6
    bl GLIB_DPrintf
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80040CA8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    lwz r3, 0x148(r3)
    rlwinm. r0, r3, 0, 13, 14
    beq lbl_80040D58
    rlwinm r0, r3, 0, 15, 13
    stw r0, 0x148(r31)
    lwz r3, 0x128(r31)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_80040CF0
    lwz r0, 0x954(r31)
    cmplwi r0, 0x0
    beq lbl_80040CF0
    mr r5, r0
    b lbl_80040D10
lbl_80040CF0:
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_80040D0C
    lwz r0, 0x958(r31)
    cmplwi r0, 0x0
    beq lbl_80040D0C
    mr r5, r0
    b lbl_80040D10
lbl_80040D0C:
    lwz r5, 0x40(r31)
lbl_80040D10:
    lwz r3, 0x110(r31)
    addi r4, r1, 0x14
    lwz r5, 0x110(r5)
    lfs f0, 0xcc(r3)
    lfs f1, 0xcc(r5)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0xac(r5)
    lfs f0, 0xac(r3)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0xbc(r5)
    lfs f0, 0xbc(r3)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl fn_80065500
    lwz r3, 0x110(r31)
    bl fn_800651D8
lbl_80040D58:
    lwz r3, 0x148(r31)
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_80040DE4
    rlwinm r0, r3, 0, 25, 23
    stw r0, 0x148(r31)
    lwz r3, 0x128(r31)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_80040D88
    lwz r4, 0x954(r31)
    cmplwi r4, 0x0
    beq lbl_80040D88
    b lbl_80040DA4
lbl_80040D88:
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_80040DA0
    lwz r4, 0x958(r31)
    cmplwi r4, 0x0
    beq lbl_80040DA0
    b lbl_80040DA4
lbl_80040DA0:
    lwz r4, 0x40(r31)
lbl_80040DA4:
    lwz r5, 0x110(r4)
    addi r4, r1, 0x8
    lwz r3, 0x110(r31)
    lwz r5, 0x3c(r5)
    lfs f0, 0xcc(r3)
    lwz r5, 0x2c4(r5)
    lfs f1, 0x50(r5)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x70(r5)
    lfs f0, 0xbc(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80065500
    lwz r3, 0x110(r31)
    bl fn_800651D8
lbl_80040DE4:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void update_ground_push() {
    nofralloc
    lfs f2, 0x1d4(r3)
    lfs f0, lbl_802789C0(r2)
    lwz r4, 0x1ac(r3)
    lwz r0, 0x1d0(r3)
    fcmpo cr0, f2, f0
    add r4, r4, r0
    ble lbl_80040EC0
    addi r0, r4, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r5, r0, 2
    lfs f0, 0x20c(r3)
    rlwinm r0, r5, 2, 16, 29
    lfd f3, lbl_802789C8(r2)
    lfsx f1, r4, r0
    addi r0, r5, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fneg f1, f1
    fmadds f0, f2, f1, f0
    stfs f0, 0x20c(r3)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0x1d4(r3)
    lfsx f1, r4, r0
    lfs f0, 0x214(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x214(r3)
    lwz r0, 0x1cc(r3)
    ori r0, r0, 0x1
    stw r0, 0x1cc(r3)
    lfs f1, 0x1d4(r3)
    lfs f0, 0x1d8(r3)
    fadds f0, f1, f0
    stfs f0, 0x1d4(r3)
    lfs f0, 0x1d4(r3)
    fcmpo cr0, f0, f3
    bge lbl_80040E88
    b lbl_80040E9C
lbl_80040E88:
    lfd f3, lbl_802789D0(r2)
    fcmpo cr0, f0, f3
    ble lbl_80040E98
    b lbl_80040E9C
lbl_80040E98:
    fmr f3, f0
lbl_80040E9C:
    frsp f1, f3
    lfs f0, lbl_802789C0(r2)
    stfs f1, 0x1d4(r3)
    lfs f1, 0x1d4(r3)
    fcmpo cr0, f1, f0
    bge lbl_80040F6C
    stfs f0, 0x1d8(r3)
    stfs f0, 0x1d4(r3)
    b lbl_80040F6C
lbl_80040EC0:
    bge lbl_80040F6C
    addi r0, r4, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r5, r0, 2
    lfs f0, 0x20c(r3)
    rlwinm r0, r5, 2, 16, 29
    lfd f3, lbl_802789C8(r2)
    lfsx f1, r4, r0
    addi r0, r5, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fneg f1, f1
    fmadds f0, f2, f1, f0
    stfs f0, 0x20c(r3)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0x1d4(r3)
    lfsx f1, r4, r0
    lfs f0, 0x214(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x214(r3)
    lwz r0, 0x1cc(r3)
    ori r0, r0, 0x1
    stw r0, 0x1cc(r3)
    lfs f1, 0x1d4(r3)
    lfs f0, 0x1d8(r3)
    fadds f0, f1, f0
    stfs f0, 0x1d4(r3)
    lfs f0, 0x1d4(r3)
    fcmpo cr0, f0, f3
    bge lbl_80040F38
    b lbl_80040F4C
lbl_80040F38:
    lfd f3, lbl_802789D0(r2)
    fcmpo cr0, f0, f3
    ble lbl_80040F48
    b lbl_80040F4C
lbl_80040F48:
    fmr f3, f0
lbl_80040F4C:
    frsp f1, f3
    lfs f0, lbl_802789C0(r2)
    stfs f1, 0x1d4(r3)
    lfs f1, 0x1d4(r3)
    fcmpo cr0, f1, f0
    ble lbl_80040F6C
    stfs f0, 0x1d8(r3)
    stfs f0, 0x1d4(r3)
lbl_80040F6C:
    lwz r0, 0x128(r3)
    andis. r0, r0, 0x4010
    bnelr
    lfs f2, 0x1f4(r3)
    lfs f0, lbl_802789C0(r2)
    fcmpo cr0, f2, f0
    blelr
    lwz r4, 0x1f0(r3)
    lwz r5, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f0, 0x20c(r3)
    rlwinm r0, r0, 0, 16, 29
    lfd f3, lbl_802789C8(r2)
    lfsx f1, r5, r0
    fneg f1, f1
    fmadds f0, f2, f1, f0
    stfs f0, 0x20c(r3)
    lwz r4, 0x1f0(r3)
    lwz r5, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f2, 0x1f4(r3)
    srawi r4, r0, 2
    lfs f0, 0x214(r3)
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r5, r0
    fmadds f0, f2, f1, f0
    stfs f0, 0x214(r3)
    lwz r0, 0x1cc(r3)
    ori r0, r0, 0x1
    stw r0, 0x1cc(r3)
    lfs f1, 0x1f4(r3)
    lfs f0, 0x1f8(r3)
    fmuls f0, f1, f0
    stfs f0, 0x1f4(r3)
    lfs f0, 0x1f4(r3)
    fcmpo cr0, f0, f3
    bge lbl_80041008
    b lbl_8004101C
lbl_80041008:
    lfd f3, lbl_802789D0(r2)
    fcmpo cr0, f0, f3
    ble lbl_80041018
    b lbl_8004101C
lbl_80041018:
    fmr f3, f0
lbl_8004101C:
    frsp f0, f3
    stfs f0, 0x1f4(r3)
    blr
}

asm void fn_80041028() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    lwz r0, 0x130(r3)
    mr r31, r3
    lfs f2, 0x1a0(r3)
    rlwinm. r0, r0, 0, 23, 23
    lfs f3, 0x1dc(r3)
    lfs f4, 0x1e0(r3)
    lfs f31, 0x174(r3)
    bne lbl_80041164
    lwz r0, 0x12c(r31)
    rlwinm r0, r0, 0, 25, 22
    stw r0, 0x12c(r31)
    lwz r0, 0x854(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800410A4
    lwz r3, 0x110(r31)
    fsubs f0, f2, f31
    lwz r3, 0x3c(r3)
    fabs f1, f0
    lwz r3, 0xa80(r3)
    lfs f5, 0x60(r3)
    fsubs f0, f5, f31
    fabs f0, f0
    fcmpo cr0, f0, f1
    bge lbl_800410A4
    fmr f2, f5
lbl_800410A4:
    fsubs f1, f2, f31
    lfd f0, lbl_802789D8(r2)
    fcmpo cr0, f1, f0
    bge lbl_800410D4
    lfd f0, lbl_802789E0(r2)
    fcmpo cr0, f1, f0
    ble lbl_800410D4
    lfs f0, lbl_802789C0(r2)
    fcmpu cr0, f0, f4
    bne lbl_800410D4
    fcmpu cr0, f0, f3
    beq lbl_80041164
lbl_800410D4:
    fadds f1, f2, f3
    lfs f0, lbl_802789E8(r2)
    lwz r0, 0x12c(r31)
    fsubs f0, f1, f0
    ori r0, r0, 0x80
    stw r0, 0x12c(r31)
    fcmpo cr0, f0, f31
    bge lbl_8004114C
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_8004114C
    lwz r0, 0x12c(r31)
    addi r4, r1, 0x8
    lfs f0, lbl_802789C0(r2)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x12c(r31)
    lwz r0, 0x148(r31)
    oris r0, r0, 0x8
    stw r0, 0x148(r31)
    stfs f0, 0x1e0(r31)
    stfs f0, 0x1dc(r31)
    lwz r3, 0x110(r31)
    bl movement_set_chr
    stfs f31, 0xc(r1)
    addi r4, r1, 0x8
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lwz r3, 0x110(r31)
    bl fn_800651D8
    b lbl_80041164
lbl_8004114C:
    lfs f0, lbl_802789C0(r2)
    fcmpo cr0, f3, f0
    bge lbl_80041164
    lwz r0, 0x12c(r31)
    ori r0, r0, 0x100
    stw r0, 0x12c(r31)
lbl_80041164:
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void update_air_push() {
    nofralloc
    stwu r1, -0x10(r1)
    lfd f3, lbl_802789D8(r2)
    lfs f1, 0x1a0(r3)
    lfs f0, 0x174(r3)
    lfs f2, 0x1e0(r3)
    fsubs f4, f1, f0
    lfs f1, 0x1dc(r3)
    lfs f0, lbl_802789C0(r2)
    fcmpo cr0, f4, f3
    bge lbl_800411C4
    lfd f3, lbl_802789E0(r2)
    fcmpo cr0, f4, f3
    ble lbl_800411C4
    fcmpu cr0, f0, f2
    bne lbl_800411C4
    fcmpu cr0, f0, f1
    beq lbl_800413DC
lbl_800411C4:
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 18, 18
    bne lbl_8004130C
    lfs f3, lbl_802789C0(r2)
    fcmpu cr0, f3, f1
    bne lbl_800411E4
    fcmpu cr0, f3, f2
    beq lbl_8004130C
lbl_800411E4:
    lwz r4, 0x1e4(r3)
    lwz r0, 0x22c(r3)
    lwz r5, 0x1ac(r3)
    add r4, r0, r4
    lwz r6, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f6, 0x1e8(r3)
    add r0, r5, r0
    lfs f4, 0x20c(r3)
    srawi r4, r0, 2
    lfs f3, lbl_802789C0(r2)
    rlwinm r0, r4, 2, 16, 29
    lfsx f5, r6, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fneg f5, f5
    fmadds f4, f6, f5, f4
    stfs f4, 0x20c(r3)
    lwz r4, lbl_8027703C(r13)
    lfs f6, 0x1e8(r3)
    lfsx f5, r4, r0
    lfs f4, 0x214(r3)
    fmadds f4, f6, f5, f4
    stfs f4, 0x214(r3)
    lwz r0, 0x1cc(r3)
    ori r0, r0, 0x1
    stw r0, 0x1cc(r3)
    lfs f5, 0x1e8(r3)
    fcmpo cr0, f5, f3
    ble lbl_800412B4
    lfs f3, 0x1ec(r3)
    lfd f4, lbl_802789C8(r2)
    fadds f3, f5, f3
    stfs f3, 0x1e8(r3)
    lfs f3, 0x1e8(r3)
    fcmpo cr0, f3, f4
    bge lbl_8004127C
    b lbl_80041290
lbl_8004127C:
    lfd f4, lbl_802789D0(r2)
    fcmpo cr0, f3, f4
    ble lbl_8004128C
    b lbl_80041290
lbl_8004128C:
    fmr f4, f3
lbl_80041290:
    frsp f4, f4
    lfs f3, lbl_802789C0(r2)
    stfs f4, 0x1e8(r3)
    lfs f4, 0x1e8(r3)
    fcmpo cr0, f4, f3
    bge lbl_8004130C
    stfs f3, 0x1ec(r3)
    stfs f3, 0x1e8(r3)
    b lbl_8004130C
lbl_800412B4:
    ble lbl_8004130C
    lfs f3, 0x1ec(r3)
    lfd f4, lbl_802789C8(r2)
    fadds f3, f5, f3
    stfs f3, 0x1e8(r3)
    lfs f3, 0x1e8(r3)
    fcmpo cr0, f3, f4
    bge lbl_800412D8
    b lbl_800412EC
lbl_800412D8:
    lfd f4, lbl_802789D0(r2)
    fcmpo cr0, f3, f4
    ble lbl_800412E8
    b lbl_800412EC
lbl_800412E8:
    fmr f4, f3
lbl_800412EC:
    frsp f4, f4
    lfs f3, lbl_802789C0(r2)
    stfs f4, 0x1e8(r3)
    lfs f4, 0x1e8(r3)
    fcmpo cr0, f4, f3
    ble lbl_8004130C
    stfs f3, 0x1ec(r3)
    stfs f3, 0x1e8(r3)
lbl_8004130C:
    lwz r4, 0x130(r3)
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_80041360
    lfs f3, lbl_802789C0(r2)
    fcmpo cr0, f1, f3
    cror eq, lt, eq
    bne lbl_80041360
    lwz r4, 0x238(r3)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    fmr f0, f1
    xoris r0, r4, 0x8000
    lfd f5, lbl_802789B8(r2)
    stw r0, 0xc(r1)
    lfs f3, lbl_802789EC(r2)
    lfd f4, 0x8(r1)
    fsubs f4, f4, f5
    fmuls f2, f2, f4
    fmadds f1, f2, f3, f1
    stfs f1, 0x1dc(r3)
    b lbl_800413B8
lbl_80041360:
    rlwinm. r0, r4, 0, 19, 19
    bne lbl_800413B8
    lfs f3, lbl_802789C0(r2)
    fcmpo cr0, f1, f3
    ble lbl_800413B8
    lwz r4, 0x238(r3)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    fmr f0, f1
    xoris r0, r4, 0x8000
    lfd f6, lbl_802789B8(r2)
    stw r0, 0xc(r1)
    lfs f4, lbl_802789EC(r2)
    lfd f5, 0x8(r1)
    lfd f3, lbl_802789D0(r2)
    fsubs f5, f5, f6
    fmuls f2, f2, f5
    fmadds f1, f2, f4, f1
    fcmpo cr0, f1, f3
    ble lbl_800413B4
    lfs f1, lbl_802789F0(r2)
lbl_800413B4:
    stfs f1, 0x1dc(r3)
lbl_800413B8:
    lfs f1, lbl_802789C0(r2)
    fcmpu cr0, f1, f0
    beq lbl_800413DC
    lfs f1, 0x210(r3)
    fadds f0, f1, f0
    stfs f0, 0x210(r3)
    lwz r0, 0x1cc(r3)
    ori r0, r0, 0x1
    stw r0, 0x1cc(r3)
lbl_800413DC:
    addi r1, r1, 0x10
    blr
}

asm void fn_800413E4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    lwz r0, 0x150(r3)
    lwz r4, 0x1bc(r3)
    rlwinm. r0, r0, 0, 15, 15
    lwz r29, 0x40(r3)
    beq lbl_80041440
    lwz r5, 0x974(r31)
    lwz r5, 0x4(r5)
    cmplwi r5, 0x0
    beq lbl_80041440
    lwz r29, 0x0(r5)
    li r5, 0x0
    lwz r4, 0x40(r29)
    bl fn_80041790
    lwz r29, 0x40(r29)
    mr r4, r3
lbl_80041440:
    srawi r3, r4, 31
    lis r5, 0xffb0
    xor r0, r3, r4
    lwz r6, 0x12c(r31)
    subi r5, r5, 0x401
    subf r0, r3, r0
    and r3, r6, r5
    cmpwi r0, 0x4000
    stw r3, 0x12c(r31)
    ble lbl_80041474
    lwz r0, 0x12c(r31)
    oris r0, r0, 0x40
    stw r0, 0x12c(r31)
lbl_80041474:
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800414A8
    lwz r3, 0x974(r31)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_800414B8
    lwz r29, 0x0(r3)
    mr r3, r31
    bl fn_80041FC0
    lwz r29, 0x40(r29)
    mr r4, r3
    b lbl_800414B8
lbl_800414A8:
    lwz r4, 0x1bc(r31)
    mr r3, r31
    bl fn_80041FC0
    mr r4, r3
lbl_800414B8:
    srawi r3, r4, 31
    xor r0, r3, r4
    subf r0, r3, r0
    cmpwi r0, 0x3555
    ble lbl_800414D8
    lwz r0, 0x12c(r31)
    ori r0, r0, 0x400
    stw r0, 0x12c(r31)
lbl_800414D8:
    srawi r3, r4, 31
    xor r0, r3, r4
    subf r0, r3, r0
    cmpwi r0, 0x5555
    ble lbl_800414F8
    lwz r0, 0x12c(r31)
    oris r0, r0, 0x10
    stw r0, 0x12c(r31)
lbl_800414F8:
    cmplwi r29, 0x0
    beq lbl_80041774
    lwz r4, 0x1bc(r31)
    mr r3, r31
    bl fn_80041FC0
    lwz r0, 0x130(r29)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80041724
    lwz r5, 0x12c(r31)
    rlwinm. r0, r5, 0, 14, 14
    beq lbl_800415E0
    lwz r4, 0x238(r31)
    rlwinm. r0, r5, 0, 4, 4
    mulli r0, r4, 0xb60
    srawi r0, r0, 8
    addze r6, r0
    beq lbl_80041594
    srawi r5, r3, 31
    lwz r0, 0x1fc(r31)
    xor r4, r5, r3
    subf r4, r5, r4
    cmpw r4, r0
    bgt lbl_80041560
    lwz r0, 0x1cc(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80041724
lbl_80041560:
    addi r0, r3, -0x8000
    neg r3, r6
    slwi r0, r0, 16
    srawi r0, r0, 16
    cmpw r0, r3
    bge lbl_8004157C
    b lbl_8004158C
lbl_8004157C:
    cmpw r0, r6
    ble lbl_80041588
    mr r0, r6
lbl_80041588:
    mr r3, r0
lbl_8004158C:
    mr r30, r3
    b lbl_80041724
lbl_80041594:
    srawi r5, r3, 31
    lwz r0, 0x1fc(r31)
    xor r4, r5, r3
    subf r4, r5, r4
    cmpw r4, r0
    blt lbl_800415B8
    lwz r0, 0x1cc(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80041724
lbl_800415B8:
    neg r0, r6
    cmpw r3, r0
    bge lbl_800415C8
    b lbl_800415D8
lbl_800415C8:
    cmpw r3, r6
    ble lbl_800415D4
    mr r3, r6
lbl_800415D4:
    mr r0, r3
lbl_800415D8:
    mr r30, r0
    b lbl_80041724
lbl_800415E0:
    lwz r4, 0x130(r31)
    rlwinm. r0, r4, 0, 6, 6
    beq lbl_80041680
    lwz r0, 0x238(r31)
    mulli r0, r0, 0x222
    srawi r0, r0, 8
    addze r5, r0
    srawi r4, r3, 31
    xor r0, r4, r3
    subf r0, r4, r0
    cmpwi r0, 0x2aaa
    bgt lbl_80041638
    neg r0, r5
    cmpw r3, r0
    bge lbl_80041620
    b lbl_80041630
lbl_80041620:
    cmpw r3, r5
    ble lbl_8004162C
    mr r3, r5
lbl_8004162C:
    mr r0, r3
lbl_80041630:
    mr r30, r0
    b lbl_80041724
lbl_80041638:
    srawi r4, r3, 31
    xor r0, r4, r3
    subf r0, r4, r0
    cmpwi r0, 0x5555
    blt lbl_80041724
    addi r0, r3, -0x8000
    neg r3, r5
    slwi r0, r0, 16
    srawi r0, r0, 16
    cmpw r0, r3
    bge lbl_80041668
    b lbl_80041678
lbl_80041668:
    cmpw r0, r5
    ble lbl_80041674
    mr r0, r5
lbl_80041674:
    mr r3, r0
lbl_80041678:
    mr r30, r3
    b lbl_80041724
lbl_80041680:
    rlwinm. r0, r4, 0, 4, 4
    beq lbl_80041724
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_80041724
    lwz r0, 0x238(r31)
    mulli r0, r0, 0x5b0
    srawi r0, r0, 8
    addze r5, r0
    srawi r4, r3, 31
    xor r0, r4, r3
    subf r0, r4, r0
    cmpwi r0, 0x2aaa
    bgt lbl_800416E0
    neg r0, r5
    cmpw r3, r0
    bge lbl_800416C8
    b lbl_800416D8
lbl_800416C8:
    cmpw r3, r5
    ble lbl_800416D4
    mr r3, r5
lbl_800416D4:
    mr r0, r3
lbl_800416D8:
    mr r30, r0
    b lbl_80041724
lbl_800416E0:
    srawi r4, r3, 31
    xor r0, r4, r3
    subf r0, r4, r0
    cmpwi r0, 0x5555
    blt lbl_80041724
    addi r0, r3, -0x8000
    neg r3, r5
    slwi r0, r0, 16
    srawi r0, r0, 16
    cmpw r0, r3
    bge lbl_80041710
    b lbl_80041720
lbl_80041710:
    cmpw r0, r5
    ble lbl_8004171C
    mr r0, r5
lbl_8004171C:
    mr r3, r0
lbl_80041720:
    mr r30, r3
lbl_80041724:
    lwz r3, 0x208(r31)
    cmpwi r3, 0x0
    beq lbl_8004175C
    lwz r0, 0x238(r31)
    subf r0, r0, r3
    stw r0, 0x208(r31)
    lwz r0, 0x208(r31)
    cmpwi r0, 0x0
    bgt lbl_8004175C
    li r0, 0x0
    stw r0, 0x208(r31)
    lwz r0, 0x12c(r31)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x12c(r31)
lbl_8004175C:
    cmpwi r30, 0x0
    beq lbl_80041774
    stw r30, 0x22c(r31)
    lwz r0, 0x1cc(r31)
    ori r0, r0, 0x2
    stw r0, 0x1cc(r31)
lbl_80041774:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80041790() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr. r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    beq lbl_800417C0
    lwz r0, 0x110(r31)
    cmplwi r0, 0x0
    bne lbl_800417C0
    li r31, 0x0
lbl_800417C0:
    lis r4, lbl_802261D8@ha
    lis r3, 0x8000
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x8(r4)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_800417EC
    bl fn_800D0E68
    cmpwi r3, 0x0
    beq lbl_800417EC
    li r31, 0x0
lbl_800417EC:
    cmplwi r31, 0x0
    beq lbl_80041810
    lfs f0, 0x19c(r31)
    stfs f0, 0x8(r1)
    lfs f0, 0x1a0(r31)
    stfs f0, 0xc(r1)
    lfs f0, 0x1a4(r31)
    stfs f0, 0x10(r1)
    b lbl_8004183C
lbl_80041810:
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0xc(r3)
    li r3, 0x0
    stfs f0, 0x8(r1)
    bl fn_80062090
    stfs f1, 0xc(r1)
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0x2c(r3)
    stfs f0, 0x10(r1)
lbl_8004183C:
    lfs f2, 0x19c(r30)
    addi r3, r1, 0x8
    lfs f0, 0x8(r1)
    lfs f1, 0xc(r1)
    fsubs f2, f2, f0
    lfs f0, 0x10(r1)
    stfs f2, 0x8(r1)
    lfs f2, 0x1a0(r30)
    fsubs f1, f2, f1
    stfs f1, 0xc(r1)
    lfs f1, 0x1a4(r30)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    lwz r0, 0x1b0(r30)
    subf r0, r0, r3
    slwi r0, r0, 16
    srawi r3, r0, 16
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8004189C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr. r31, r4
    stw r30, 0x28(r1)
    mr r30, r3
    stw r29, 0x24(r1)
    mr r29, r5
    beq lbl_800418D4
    lwz r0, 0x110(r31)
    cmplwi r0, 0x0
    bne lbl_800418D4
    li r31, 0x0
lbl_800418D4:
    lis r4, lbl_802261D8@ha
    lis r3, 0x8000
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x8(r4)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_80041900
    bl fn_800D0E68
    cmpwi r3, 0x0
    beq lbl_80041900
    li r31, 0x0
lbl_80041900:
    cmpwi r29, 0x0
    bne lbl_80041944
    lis r3, 0x1
    lwz r4, 0x150(r30)
    addi r0, r3, 0x4000
    and. r0, r4, r0
    beq lbl_80041944
    lis r3, 0x8001
    lwz r4, 0x128(r30)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    bne lbl_80041944
    lwz r3, 0x974(r30)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_80041944
    lwz r31, 0x0(r3)
lbl_80041944:
    cmplwi r31, 0x0
    beq lbl_80041968
    lfs f0, 0x19c(r31)
    stfs f0, 0x8(r1)
    lfs f0, 0x1a0(r31)
    stfs f0, 0xc(r1)
    lfs f0, 0x1a4(r31)
    stfs f0, 0x10(r1)
    b lbl_80041994
lbl_80041968:
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0xc(r3)
    li r3, 0x0
    stfs f0, 0x8(r1)
    bl fn_80062090
    stfs f1, 0xc(r1)
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0x2c(r3)
    stfs f0, 0x10(r1)
lbl_80041994:
    lfs f2, 0x19c(r30)
    addi r3, r1, 0x8
    lfs f0, 0x8(r1)
    lfs f1, 0xc(r1)
    fsubs f2, f2, f0
    lfs f0, 0x10(r1)
    stfs f2, 0x8(r1)
    lfs f2, 0x1a0(r30)
    fsubs f1, f2, f1
    stfs f1, 0xc(r1)
    lfs f1, 0x1a4(r30)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    lwz r0, 0x1b0(r30)
    subf r0, r0, r3
    slwi r0, r0, 16
    srawi r3, r0, 16
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800419F8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr. r31, r4
    stw r30, 0x28(r1)
    mr r30, r3
    stw r29, 0x24(r1)
    mr r29, r5
    beq lbl_80041A30
    lwz r0, 0x110(r31)
    cmplwi r0, 0x0
    bne lbl_80041A30
    li r31, 0x0
lbl_80041A30:
    lis r4, lbl_802261D8@ha
    lis r3, 0x8000
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x8(r4)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_80041A5C
    bl fn_800D0E68
    cmpwi r3, 0x0
    beq lbl_80041A5C
    li r31, 0x0
lbl_80041A5C:
    cmpwi r29, 0x0
    bne lbl_80041AA0
    lis r3, 0x1
    lwz r4, 0x150(r30)
    addi r0, r3, 0x4000
    and. r0, r4, r0
    beq lbl_80041AA0
    lis r3, 0x8001
    lwz r4, 0x128(r30)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    bne lbl_80041AA0
    lwz r3, 0x974(r30)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_80041AA0
    lwz r31, 0x0(r3)
lbl_80041AA0:
    cmplwi r31, 0x0
    beq lbl_80041AC4
    lfs f2, 0x19c(r31)
    lfs f1, 0x1a0(r31)
    lfs f0, 0x1a4(r31)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80041AF0
lbl_80041AC4:
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0xc(r3)
    li r3, 0x0
    stfs f0, 0x8(r1)
    bl fn_80062090
    stfs f1, 0xc(r1)
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0x2c(r3)
    stfs f0, 0x10(r1)
lbl_80041AF0:
    lfs f1, 0x1a0(r30)
    lfs f0, 0xc(r1)
    fsubs f1, f1, f0
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80041B18() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr. r31, r4
    stw r30, 0x48(r1)
    mr r30, r3
    stw r29, 0x44(r1)
    mr r29, r5
    beq lbl_80041B50
    lwz r0, 0x110(r31)
    cmplwi r0, 0x0
    bne lbl_80041B50
    li r31, 0x0
lbl_80041B50:
    lis r4, lbl_802261D8@ha
    lis r3, 0x8000
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x8(r4)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_80041B7C
    bl fn_800D0E68
    cmpwi r3, 0x0
    beq lbl_80041B7C
    li r31, 0x0
lbl_80041B7C:
    cmpwi r29, 0x0
    bne lbl_80041BC0
    lis r3, 0x1
    lwz r4, 0x150(r30)
    addi r0, r3, 0x4000
    and. r0, r4, r0
    beq lbl_80041BC0
    lis r3, 0x8001
    lwz r4, 0x128(r30)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    bne lbl_80041BC0
    lwz r3, 0x974(r30)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_80041BC0
    lwz r31, 0x0(r3)
lbl_80041BC0:
    cmplwi r31, 0x0
    beq lbl_80041C34
    lwz r3, 0x110(r31)
    lfs f3, lbl_802789F4(r2)
    lwz r3, 0x3c(r3)
    lwz r4, 0x4e0(r3)
    lwz r3, 0x2c4(r3)
    lfs f9, 0x50(r4)
    lfs f6, 0x50(r3)
    lfs f8, 0x60(r4)
    lfs f5, 0x60(r3)
    fsubs f0, f9, f6
    lfs f7, 0x70(r4)
    lfs f4, 0x70(r3)
    fsubs f1, f8, f5
    fmadds f2, f3, f0, f6
    stfs f9, 0x2c(r1)
    fsubs f0, f7, f4
    fmadds f1, f3, f1, f5
    stfs f8, 0x30(r1)
    fmadds f0, f3, f0, f4
    stfs f7, 0x34(r1)
    stfs f6, 0x20(r1)
    stfs f5, 0x24(r1)
    stfs f4, 0x28(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80041C74
lbl_80041C34:
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0xc(r3)
    li r3, 0x0
    stfs f0, 0x2c(r1)
    bl fn_80062090
    stfs f1, 0x30(r1)
    li r3, 0x0
    bl fn_80062050
    lfs f2, 0x2c(r3)
    lfs f1, 0x2c(r1)
    lfs f0, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f2, 0x10(r1)
lbl_80041C74:
    lwz r5, 0x110(r30)
    addi r3, r1, 0x14
    lfs f4, lbl_802789F4(r2)
    addi r4, r1, 0x8
    lwz r5, 0x3c(r5)
    lfs f0, lbl_802789C0(r2)
    lwz r6, 0x4e0(r5)
    lwz r5, 0x2c4(r5)
    lfs f9, 0x60(r6)
    lfs f6, 0x60(r5)
    lfs f10, 0x50(r6)
    lfs f7, 0x50(r5)
    fsubs f1, f9, f6
    lfs f8, 0x70(r6)
    lfs f5, 0x70(r5)
    fsubs f3, f10, f7
    fmadds f2, f4, f1, f6
    stfs f10, 0x2c(r1)
    fsubs f1, f8, f5
    fmadds f3, f4, f3, f7
    stfs f9, 0x30(r1)
    fmadds f1, f4, f1, f5
    stfs f2, 0x18(r1)
    stfs f8, 0x34(r1)
    stfs f7, 0x20(r1)
    stfs f6, 0x24(r1)
    stfs f5, 0x28(r1)
    stfs f3, 0x14(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x18(r1)
    bl PSVECDistance
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80041D10() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stw r31, 0x6c(r1)
    stw r30, 0x68(r1)
    mr r30, r3
    stw r29, 0x64(r1)
    mr r29, r4
    lwz r31, 0x40(r3)
    cmplwi r31, 0x0
    beq lbl_80041D4C
    lwz r0, 0x110(r31)
    cmplwi r0, 0x0
    bne lbl_80041D4C
    li r31, 0x0
lbl_80041D4C:
    lis r4, lbl_802261D8@ha
    lis r3, 0x8000
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x8(r4)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_80041D78
    bl fn_800D0E68
    cmpwi r3, 0x0
    beq lbl_80041D78
    li r31, 0x0
lbl_80041D78:
    cmpwi r29, 0x0
    bne lbl_80041DBC
    lis r3, 0x1
    lwz r4, 0x150(r30)
    addi r0, r3, 0x4000
    and. r0, r4, r0
    beq lbl_80041DBC
    lis r3, 0x8001
    lwz r4, 0x128(r30)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    bne lbl_80041DBC
    lwz r3, 0x974(r30)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_80041DBC
    lwz r31, 0x0(r3)
lbl_80041DBC:
    lwz r4, 0x1cc(r30)
    li r0, 0x0
    lfs f0, lbl_802789C0(r2)
    li r3, 0x0
    clrrwi r4, r4, 2
    stw r4, 0x1cc(r30)
    stw r0, 0x22c(r30)
    stfs f0, 0x20c(r30)
    stfs f0, 0x210(r30)
    stfs f0, 0x214(r30)
    bl fn_80062050
    lfs f0, 0xc(r3)
    li r3, 0x0
    stfs f0, 0x14(r1)
    bl fn_80062090
    stfs f1, 0x18(r1)
    li r3, 0x0
    bl fn_80062050
    lfs f2, 0x2c(r3)
    cmplwi r31, 0x0
    stfs f2, 0x1c(r1)
    beq lbl_80041E98
    lwz r3, 0x110(r31)
    lfs f3, lbl_802789F4(r2)
    lwz r3, 0x3c(r3)
    lwz r4, 0x4e0(r3)
    lwz r3, 0x2c4(r3)
    lfs f9, 0x50(r4)
    lfs f6, 0x50(r3)
    lfs f8, 0x60(r4)
    lfs f5, 0x60(r3)
    fsubs f0, f9, f6
    lfs f7, 0x70(r4)
    lfs f4, 0x70(r3)
    fsubs f1, f8, f5
    fmadds f2, f3, f0, f6
    stfs f9, 0x50(r1)
    fsubs f0, f7, f4
    fmadds f1, f3, f1, f5
    stfs f8, 0x54(r1)
    fmadds f0, f3, f0, f4
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    lfs f2, 0x19c(r31)
    lfs f1, 0x1a0(r31)
    lfs f0, 0x1a4(r31)
    stfs f7, 0x58(r1)
    stfs f6, 0x44(r1)
    stfs f5, 0x48(r1)
    stfs f4, 0x4c(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_80041EB8
lbl_80041E98:
    lfs f1, 0x14(r1)
    lfs f0, 0x18(r1)
    stfs f1, 0x2c(r1)
    stfs f0, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    stfs f2, 0x28(r1)
lbl_80041EB8:
    lwz r4, 0x110(r30)
    addi r3, r1, 0x8
    lfs f6, lbl_802789F4(r2)
    lwz r4, 0x3c(r4)
    lfs f2, 0x20(r1)
    lwz r5, 0x4e0(r4)
    lwz r4, 0x2c4(r4)
    lfs f12, 0x50(r5)
    lfs f9, 0x50(r4)
    lfs f11, 0x60(r5)
    lfs f8, 0x60(r4)
    fsubs f0, f12, f9
    lfs f10, 0x70(r5)
    lfs f7, 0x70(r4)
    fsubs f4, f11, f8
    fmadds f5, f6, f0, f9
    lfs f1, 0x24(r1)
    fsubs f3, f10, f7
    lfs f0, 0x28(r1)
    fmadds f4, f6, f4, f8
    stfs f5, 0x38(r1)
    fmadds f3, f6, f3, f7
    stfs f4, 0x3c(r1)
    stfs f3, 0x40(r1)
    lfs f3, 0x19c(r30)
    stfs f12, 0x50(r1)
    fsubs f2, f3, f2
    stfs f11, 0x54(r1)
    stfs f2, 0x8(r1)
    lfs f2, 0x1a0(r30)
    stfs f10, 0x58(r1)
    fsubs f1, f2, f1
    stfs f9, 0x44(r1)
    stfs f1, 0xc(r1)
    lfs f1, 0x1a4(r30)
    stfs f8, 0x48(r1)
    fsubs f0, f1, f0
    stfs f7, 0x4c(r1)
    stfs f0, 0x10(r1)
    bl fn_80042254
    lwz r0, 0x1b0(r30)
    subf r0, r0, r3
    addi r3, r1, 0x8
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x1bc(r30)
    bl fn_800421C4
    stw r3, 0x1c0(r30)
    addi r3, r1, 0x38
    lfs f1, 0x24(r1)
    addi r4, r1, 0x2c
    lfs f2, 0x1a0(r30)
    lfs f0, lbl_802789C0(r2)
    fsubs f1, f2, f1
    stfs f1, 0x1c8(r30)
    stfs f0, 0x30(r1)
    stfs f0, 0x3c(r1)
    bl PSVECDistance
    stfs f1, 0x1c4(r30)
    lwz r0, 0x74(r1)
    lwz r31, 0x6c(r1)
    lwz r30, 0x68(r1)
    lwz r29, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_80041FC0() {
    nofralloc
    stwu r1, -0x10(r1)
    lfs f1, lbl_802789F8(r2)
    lwz r3, 0x110(r3)
    lwz r3, 0x3c(r3)
    lfs f0, 0x30(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    subf r0, r0, r4
    slwi r0, r0, 16
    srawi r3, r0, 16
    addi r1, r1, 0x10
    blr
}

asm void fn_80041FF8() {
    nofralloc
    stwu r1, -0x10(r1)
    lfs f1, lbl_802789F8(r2)
    lwz r3, 0x110(r3)
    lwz r3, 0x3c(r3)
    lfs f0, 0x30(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    add r0, r4, r0
    slwi r0, r0, 16
    srawi r3, r0, 16
    addi r1, r1, 0x10
    blr
}

asm void fn_80042030() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0xc(r3)
    li r3, 0x0
    stfs f0, 0x8(r1)
    bl fn_80062090
    stfs f1, 0xc(r1)
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0x2c(r3)
    addi r4, r31, 0x19c
    lwz r3, 0x110(r31)
    stfs f0, 0x10(r1)
    bl movement_set_chr
    lwz r3, 0x110(r31)
    bl fn_800654B4
    stw r3, 0x1b0(r31)
    mr r3, r31
    lwz r4, 0x1b0(r31)
    bl fn_80041FF8
    stw r3, 0x1ac(r31)
    addi r3, r1, 0x14
    lfs f0, 0x8(r1)
    lfs f2, 0x19c(r31)
    lfs f1, 0xc(r1)
    fsubs f2, f2, f0
    lfs f0, 0x10(r1)
    stfs f2, 0x14(r1)
    lfs f2, 0x1a0(r31)
    fsubs f1, f2, f1
    stfs f1, 0x18(r1)
    lfs f1, 0x1a4(r31)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl fn_80042254
    lwz r0, 0x1b0(r31)
    subf r0, r0, r3
    addi r3, r1, 0x14
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x1b4(r31)
    bl PSVECMag
    stfs f1, 0x1b8(r31)
    lfd f0, lbl_80278A00(r2)
    lwz r3, 0x110(r31)
    lfs f1, 0x174(r31)
    lwz r3, 0x3c(r3)
    lwz r0, 0x12c(r31)
    fadd f0, f0, f1
    lwz r5, 0x2c4(r3)
    lwz r4, 0xeb8(r3)
    rlwinm r0, r0, 0, 14, 12
    lwz r3, 0xc9c(r3)
    lfs f1, 0x60(r5)
    lfs f2, 0x60(r4)
    lfs f3, 0x60(r3)
    fcmpo cr0, f1, f0
    stw r0, 0x12c(r31)
    ble lbl_8004214C
    fcmpo cr0, f2, f0
    ble lbl_8004214C
    fcmpo cr0, f3, f0
    ble lbl_8004214C
    lwz r0, 0x12c(r31)
    oris r0, r0, 0x4
    stw r0, 0x12c(r31)
lbl_8004214C:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80042160() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r4, r1, 0x8
    stw r31, 0x1c(r1)
    mr r31, r3
    lwz r3, 0x110(r3)
    bl movement_set_chr
    lfs f1, 0x8(r1)
    lfs f0, 0x19c(r31)
    fsubs f0, f1, f0
    stfs f0, 0x21c(r31)
    lfs f1, 0xc(r1)
    lfs f0, 0x1a0(r31)
    fsubs f0, f1, f0
    stfs f0, 0x220(r31)
    lfs f1, 0x10(r1)
    lfs f0, 0x1a4(r31)
    fsubs f0, f1, f0
    stfs f0, 0x224(r31)
    lwz r31, 0x1c(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800421C4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lfs f0, 0x0(r3)
    lfs f1, 0x8(r3)
    fmuls f2, f0, f0
    lfs f0, lbl_802789C0(r2)
    fmuls f1, f1, f1
    fadds f2, f2, f1
    fcmpo cr0, f2, f0
    ble lbl_8004223C
    frsqrte f1, f2
    lfd f4, lbl_80278A08(r2)
    lfd f3, lbl_80278A10(r2)
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f0, f1, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f2, 0x8(r1)
lbl_8004223C:
    lfs f1, 0x4(r3)
    bl MATH_atan2
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80042254() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lfs f0, 0x8(r3)
    lfs f1, 0x0(r3)
    fneg f2, f0
    bl MATH_atan2
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80042280() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    addi r4, r31, 0x20c
    lwz r3, 0x110(r3)
    bl fn_80065500
    lwz r3, 0x110(r31)
    lwz r4, 0x22c(r31)
    bl correct_forward_movement_towards_opponent
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void reset_chr_physics() {
    nofralloc
    li r0, 0x0
    lfs f0, lbl_802789C0(r2)
    stw r0, 0x1cc(r3)
    stw r0, 0x1d0(r3)
    stfs f0, 0x1d4(r3)
    stfs f0, 0x1d8(r3)
    stfs f0, 0x1dc(r3)
    stfs f0, 0x1e0(r3)
    stw r0, 0x1e4(r3)
    stfs f0, 0x1e8(r3)
    stfs f0, 0x1ec(r3)
    stw r0, 0x1f0(r3)
    stfs f0, 0x1f4(r3)
    stfs f0, 0x1f8(r3)
    stw r0, 0x1fc(r3)
    stfs f0, 0x200(r3)
    stfs f0, 0x204(r3)
    stw r0, 0x208(r3)
    stfs f0, 0x20c(r3)
    stfs f0, 0x210(r3)
    stfs f0, 0x214(r3)
    stfs f0, 0x218(r3)
    stfs f0, 0x21c(r3)
    stfs f0, 0x220(r3)
    stfs f0, 0x224(r3)
    stfs f0, 0x228(r3)
    stw r0, 0x22c(r3)
    blr
}

asm void fn_80042330() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    addi r31, r3, 0x30c
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    li r29, 0x0
    lha r3, 0x3b4(r3)
    addi r30, r3, 0x1
    slwi r0, r30, 28
    srwi r3, r30, 31
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r30, r0, r3
lbl_8004236C:
    slwi r3, r30, 1
    addi r0, r3, 0x88
    lhzx r3, r31, r0
    clrlwi r3, r3, 28
    cmplwi r3, 0xa
    bgt lbl_80042408
    lis r4, jumptable_80208920@ha
    slwi r3, r3, 2
    addi r4, r4, jumptable_80208920@l
    lwzx r3, r4, r3
    mtctr r3
    bctr
    li r3, 0x2d
    stb r3, 0x8(r1)
    b lbl_80042410
    li r3, 0x36
    stb r3, 0x8(r1)
    b lbl_80042410
    li r3, 0x34
    stb r3, 0x8(r1)
    b lbl_80042410
    li r3, 0x38
    stb r3, 0x8(r1)
    b lbl_80042410
    li r3, 0x32
    stb r3, 0x8(r1)
    b lbl_80042410
    li r3, 0x39
    stb r3, 0x8(r1)
    b lbl_80042410
    li r3, 0x33
    stb r3, 0x8(r1)
    b lbl_80042410
    li r3, 0x37
    stb r3, 0x8(r1)
    b lbl_80042410
    li r3, 0x31
    stb r3, 0x8(r1)
    b lbl_80042410
lbl_80042408:
    li r3, 0x58
    stb r3, 0x8(r1)
lbl_80042410:
    lhzx r3, r31, r0
    rlwinm. r3, r3, 0, 27, 27
    beq lbl_80042428
    li r3, 0x50
    stb r3, 0x9(r1)
    b lbl_80042430
lbl_80042428:
    li r3, 0x2d
    stb r3, 0x9(r1)
lbl_80042430:
    lhzx r3, r31, r0
    rlwinm. r3, r3, 0, 26, 26
    beq lbl_80042448
    li r3, 0x4b
    stb r3, 0xa(r1)
    b lbl_80042450
lbl_80042448:
    li r3, 0x2d
    stb r3, 0xa(r1)
lbl_80042450:
    lhzx r3, r31, r0
    rlwinm. r3, r3, 0, 25, 25
    beq lbl_80042468
    li r3, 0x42
    stb r3, 0xb(r1)
    b lbl_80042470
lbl_80042468:
    li r3, 0x2d
    stb r3, 0xb(r1)
lbl_80042470:
    lhzx r0, r31, r0
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80042488
    li r0, 0x47
    stb r0, 0xc(r1)
    b lbl_80042490
lbl_80042488:
    li r0, 0x2d
    stb r0, 0xc(r1)
lbl_80042490:
    li r3, 0x20
    li r0, 0x0
    stb r3, 0xd(r1)
    addi r3, r1, 0x8
    stb r0, 0xe(r1)
    crclr 6
    bl GLIB_DPrintf
    cmpwi r29, 0x7
    bne lbl_800424C0
    la r3, lbl_80278A18(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_800424C0:
    addi r30, r30, 0x1
    addi r29, r29, 0x1
    slwi r0, r30, 28
    srwi r3, r30, 31
    cmpwi r29, 0x10
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r30, r0, r3
    blt lbl_8004236C
    la r3, lbl_80278A18(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8004250C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r9, r3
    lis r3, lbl_801FF0F8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_801FF0F8@l
    lhz r4, 0x3be(r9)
    lhz r5, 0x3c0(r9)
    lhz r6, 0x3c4(r9)
    lhz r7, 0x3c6(r9)
    lhz r8, 0x3c8(r9)
    lhz r9, 0x3ca(r9)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80042554() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    li r3, 0x0
    bl fn_8001D6E8
    lwz r0, 0x18(r28)
    li r4, 0x3
    cmpwi r0, 0x4
    bge lbl_8004259C
    mr r4, r0
lbl_8004259C:
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_80042684
    lwz r0, 0x12c(r28)
    mr r30, r29
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_800425C4
    lwz r0, 0x130(r28)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800425D0
lbl_800425C4:
    lwz r0, 0x1ac(r28)
    add r3, r3, r0
    b lbl_800425D8
lbl_800425D0:
    lwz r0, 0x1b0(r28)
    add r3, r3, r0
lbl_800425D8:
    lwz r0, 0x148(r28)
    slwi r3, r3, 16
    srawi r3, r3, 16
    srwi r3, r3, 31
    rlwinm. r0, r0, 0, 18, 18
    xori r3, r3, 0x1
    mr r31, r3
    beq lbl_80042604
    cntlzw r0, r3
    srwi r0, r0, 5
    mr r31, r0
lbl_80042604:
    stw r31, 0x878(r28)
    lwz r0, 0x10(r28)
    cmpwi r0, 0x0
    bne lbl_80042684
    lis r3, lbl_80224B58@ha
    slwi r4, r4, 4
    addi r0, r3, lbl_80224B58@l
    mr r3, r28
    add r4, r0, r4
    mr r5, r29
    addi r4, r4, 0x162c
    bl fn_80042C40
    cmpwi r31, 0x0
    mr r30, r3
    beq lbl_80042660
    rlwinm. r0, r30, 0, 30, 30
    clrrwi r29, r30, 2
    beq lbl_80042650
    ori r29, r29, 0x1
lbl_80042650:
    clrlwi. r0, r30, 31
    beq lbl_8004265C
    ori r29, r29, 0x2
lbl_8004265C:
    mr r30, r29
lbl_80042660:
    lwz r0, 0x130(r28)
    rlwinm. r0, r0, 0, 9, 9
    bne lbl_80042684
    lwz r0, 0x124(r28)
    clrlwi. r0, r0, 31
    bne lbl_80042680
    rlwinm. r0, r30, 0, 30, 30
    beq lbl_80042684
lbl_80042680:
    ori r30, r30, 0x400
lbl_80042684:
    lwz r0, 0x2a4(r28)
    cmpwi r0, 0x0
    ble lbl_80042730
    lwz r0, 0x2a0(r28)
    mr r4, r30
    cmpwi r0, 0x1
    beq lbl_800426E8
    bge lbl_80042720
    cmpwi r0, 0x0
    bge lbl_800426B0
    b lbl_80042720
lbl_800426B0:
    rlwinm. r0, r30, 0, 30, 30
    clrrwi r4, r30, 4
    beq lbl_800426C0
    ori r4, r4, 0x1
lbl_800426C0:
    clrlwi. r0, r30, 31
    beq lbl_800426CC
    ori r4, r4, 0x2
lbl_800426CC:
    rlwinm. r0, r30, 0, 29, 29
    beq lbl_800426D8
    ori r4, r4, 0x8
lbl_800426D8:
    rlwinm. r0, r30, 0, 28, 28
    beq lbl_80042720
    ori r4, r4, 0x4
    b lbl_80042720
lbl_800426E8:
    rlwinm. r0, r30, 0, 27, 27
    li r3, -0x2231
    and r4, r30, r3
    beq lbl_800426FC
    ori r4, r4, 0x20
lbl_800426FC:
    rlwinm. r0, r30, 0, 26, 26
    beq lbl_80042708
    ori r4, r4, 0x10
lbl_80042708:
    rlwinm. r0, r30, 0, 22, 22
    beq lbl_80042714
    ori r4, r4, 0x2000
lbl_80042714:
    rlwinm. r0, r30, 0, 18, 18
    beq lbl_80042720
    ori r4, r4, 0x200
lbl_80042720:
    lwz r3, 0x2a4(r28)
    mr r30, r4
    subi r0, r3, 0x1
    stw r0, 0x2a4(r28)
lbl_80042730:
    lwz r0, 0x124(r28)
    clrlwi. r0, r0, 31
    beq lbl_80042748
    rlwinm. r0, r30, 0, 30, 30
    beq lbl_80042748
    ori r30, r30, 0x80
lbl_80042748:
    lwz r3, 0x130(r28)
    clrrwi. r0, r3, 31
    beq lbl_8004275C
    li r0, -0x5810
    and r30, r30, r0
lbl_8004275C:
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_80042768
    andi. r30, r30, 0x580f
lbl_80042768:
    cmpwi r31, 0x0
    beq lbl_80042774
    ori r30, r30, 0x100
lbl_80042774:
    lwz r4, 0x44(r28)
    cmplwi r4, 0x0
    beq lbl_8004279C
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_8004279C
    rlwinm r3, r3, 0, 13, 11
    li r0, -0x7a80
    stw r3, 0x0(r4)
    and r30, r30, r0
lbl_8004279C:
    lhz r0, 0x3be(r28)
    sth r0, 0x3bc(r28)
    sth r30, 0x3be(r28)
    lhz r0, 0x3bc(r28)
    xor r0, r30, r0
    and r0, r30, r0
    sth r0, 0x3c0(r28)
    lhz r0, 0x3bc(r28)
    xor r0, r30, r0
    and r0, r30, r0
    srwi r0, r0, 16
    sth r0, 0x3c2(r28)
    lhz r3, 0x3bc(r28)
    xor r0, r30, r3
    and r0, r3, r0
    sth r0, 0x3c4(r28)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800427FC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, 0x30c
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lhz r0, 0x3be(r3)
    lhz r3, 0x3c0(r3)
    andi. r4, r0, 0x227f
    lha r0, 0xac(r31)
    andi. r3, r3, 0x227f
    cmpwi r0, 0x3c
    clrlwi r30, r4, 16
    clrlwi r29, r3, 16
    blt lbl_8004284C
    cmplwi r29, 0x0
    beq lbl_8004284C
    mr r3, r31
    bl fn_80042B58
lbl_8004284C:
    cmplwi r29, 0x0
    beq lbl_80042860
    li r0, 0x0
    sth r0, 0xac(r31)
    b lbl_80042874
lbl_80042860:
    lha r3, 0xac(r31)
    cmpwi r3, 0x3c
    bgt lbl_80042874
    addi r0, r3, 0x1
    sth r0, 0xac(r31)
lbl_80042874:
    lha r3, 0xa8(r31)
    andi. r0, r29, 0x227f
    slwi r0, r3, 28
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r0, r0, r3
    sth r0, 0xa8(r31)
    lha r3, 0xaa(r31)
    slwi r0, r3, 28
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r0, r0, r3
    sth r0, 0xaa(r31)
    bne lbl_800428D8
    clrlwi. r4, r30, 28
    beq lbl_80042944
    lha r0, 0xaa(r31)
    slwi r0, r0, 1
    add r3, r31, r0
    lhz r0, 0x88(r3)
    clrlwi r0, r0, 28
    cmpw r0, r4
    beq lbl_80042944
lbl_800428D8:
    lha r3, 0xaa(r31)
    addi r0, r3, 0x1
    sth r0, 0xaa(r31)
    lha r3, 0xaa(r31)
    slwi r0, r3, 28
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r0, r0, r3
    sth r0, 0xaa(r31)
    lha r0, 0xaa(r31)
    lha r3, 0xa8(r31)
    cmpw r0, r3
    bne lbl_80042934
    addi r0, r3, 0x1
    sth r0, 0xa8(r31)
    lha r3, 0xa8(r31)
    slwi r0, r3, 28
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r0, r0, r3
    sth r0, 0xa8(r31)
lbl_80042934:
    lha r0, 0xaa(r31)
    slwi r0, r0, 1
    add r3, r31, r0
    sth r30, 0x88(r3)
lbl_80042944:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80042960() {
    nofralloc
    lwz r4, 0x0(r3)
    addi r5, r3, 0x30c
    li r0, 0x0
    li r6, 0x0
    rlwinm. r4, r4, 0, 27, 27
    li r7, 0x0
    beq lbl_800429A4
    li r0, 0x0
    sth r0, 0x3c0(r3)
    sth r0, 0x3c4(r3)
    sth r0, 0x3c2(r3)
    sth r0, 0x3be(r3)
    sth r0, 0x3bc(r3)
    sth r0, 0x3c8(r3)
    sth r0, 0x3c6(r3)
    sth r0, 0x3ca(r3)
    blr
lbl_800429A4:
    li r9, 0x10
    mr r4, r5
    li r8, 0x0
    mtctr r9
lbl_800429B4:
    li r10, 0x1
    lhz r9, 0x3c0(r3)
    slw r11, r10, r8
    and. r9, r9, r11
    beq lbl_800429F8
    lwz r10, 0x40(r4)
    lwz r9, 0x80(r5)
    cmplw r10, r9
    bgt lbl_800429E8
    cmplwi r10, 0xc
    bge lbl_800429E8
    or r0, r0, r11
    clrlwi r0, r0, 16
lbl_800429E8:
    li r9, 0x0
    stw r9, 0x40(r4)
    stw r9, 0x0(r4)
    b lbl_80042A48
lbl_800429F8:
    lhz r9, 0x3be(r3)
    and. r9, r9, r11
    beq lbl_80042A34
    lwz r9, 0x0(r4)
    addi r9, r9, 0x1
    stw r9, 0x0(r4)
    lwz r9, 0x0(r4)
    cmplwi r9, 0x10
    bgt lbl_80042A3C
    lhz r9, 0x3c8(r3)
    and. r9, r9, r11
    beq lbl_80042A3C
    or r0, r0, r11
    clrlwi r0, r0, 16
    b lbl_80042A3C
lbl_80042A34:
    li r9, 0x0
    stw r9, 0x0(r4)
lbl_80042A3C:
    lwz r9, 0x40(r4)
    addi r9, r9, 0x1
    stw r9, 0x40(r4)
lbl_80042A48:
    lwz r9, 0x40(r4)
    cmplwi r9, 0x4
    bgt lbl_80042A5C
    or r6, r6, r11
    clrlwi r6, r6, 16
lbl_80042A5C:
    lwz r9, 0x0(r4)
    cmplwi r9, 0x3
    blt lbl_80042A70
    or r7, r7, r11
    clrlwi r7, r7, 16
lbl_80042A70:
    addi r4, r4, 0x4
    addi r8, r8, 0x1
    bdnz lbl_800429B4
    lwz r4, 0x84(r5)
    cmplwi r4, 0x3e8
    bge lbl_80042A90
    addi r4, r4, 0x1
    stw r4, 0x84(r5)
lbl_80042A90:
    lhz r4, 0x3c0(r3)
    cmplwi r4, 0x0
    beq lbl_80042AA8
    li r4, 0x0
    stw r4, 0x80(r5)
    b lbl_80042AB4
lbl_80042AA8:
    lwz r4, 0x80(r5)
    addi r4, r4, 0x1
    stw r4, 0x80(r5)
lbl_80042AB4:
    sth r7, 0x3ca(r3)
    sth r6, 0x3c6(r3)
    sth r0, 0x3c8(r3)
    blr
}

asm void fn_80042AC4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80042B30
    addi r3, r31, 0x30c
    bl fn_80042BAC
    addi r3, r31, 0x30c
    bl fn_80042B58
    mr r3, r31
    bl fn_8002C6E0
    addi r3, r31, 0x558
    bl fn_8002C71C
    mr r3, r31
    bl fn_80060ABC
    addi r3, r31, 0x3cc
    bl fn_80060AF4
    mr r3, r31
    bl fn_80060AA0
    mr r3, r31
    bl fn_80060A80
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* GCC ve la rama NULL de DP() en las cadenas modelo → huecos → JObj y avisa de -Warray-bounds (en la consola esos
 * punteros siempre existen); falso positivo */
#pragma GCC diagnostic ignored "-Warray-bounds"
/* RKO (21/10/26 19:28) — T5.71 s2 (entrada): ppcdiff de toda la parte del port con las opciones de hoy; los + - * de C
 * plano con floats pasan a ppcfp.h con los operandos del asm (frA primero, como el NaN que elige Gekko) */
#include "game/slib.h"
#include "guest/ppcfp.h"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CF32(c, o) (((gf32*)((u8*)(c) + (o)))->v)
#define MODEL(c) DP(u8, CU32(c, 0x110))
/* JObj del hueco n del modelo (huecos de 0xB4 B en modelo+0x3C; jobj en +0xA8) y su traslación de mundo */
#define SLOTJ(m, n) DP(u8, CU32(DP(u8, CU32(m, 0x3C)), (n) * 0xB4 + 0xA8))
#define JX(j) CF32(j, 0x50)
#define JY(j) CF32(j, 0x60)
#define JZ(j) CF32(j, 0x70)

extern GPTR(f32) lbl_8027703C;      /* tabla de senos (0x4000 por vuelta) */
#define SIN16(i) (((gf32*)GVP(f32, lbl_8027703C))[(i) & 0x3FFF].v)
extern gf32 lbl_802789C0;           /* 0.0 */
extern gf64 lbl_802789C8;           /* -100.0 */
extern gf64 lbl_802789D0;           /* 100.0 */
extern gf64 lbl_802789D8;           /* 0.05 */
extern gf64 lbl_802789E0;           /* -0.05 */
extern gf32 lbl_802789E8;           /* 1e-4 */
extern gf32 lbl_802789EC;           /* 1/256 */
extern gf32 lbl_802789F0;           /* 100.0 */
extern gf32 lbl_802789F4;           /* 0.5 */
extern gf32 lbl_802789F8;           /* 65536/360 */
extern gf64 lbl_80278A00;           /* 4.0 */
extern gf64 lbl_80278A08;           /* 0.5 */
extern gf64 lbl_80278A10;           /* 3.0 */
extern u8 lbl_802261D8[];           /* GameCfg (en bytes) */
extern u8 lbl_80224B58[];

void movement_set_chr(void* m, void* v);
void fn_800655C4(void* m, void* v);
void fn_80065500(void* m, void* v);
void fn_800651D8(void* m);
s32 fn_800654B4(void* m);
void correct_forward_movement_towards_opponent(void* m, s32 x);
void* fn_80062050(void);
f32 fn_80062090(void);
s32 MATH_atan2(f32 y, f32 x);
f32 PSVECMag(const void* v);
f32 PSVECDistance(const void* a, const void* b);
s32 fn_800D0E68(void);
s32 fn_8001D6E8(s32 i);
u32 fn_80042C40(void* c, void* pad, u32 raw);   /* RKO (16/10/26 18:31) — T5.68 (framedata, propuesta): u32 como la definición (code_80042c40.c) */
/* RKO (04/10/26 10:47) — T5.53: fn_80042B30 lee r3 (el personaje: pone a 0 sus +0x3BC…+0x3CA); antes se declaraba
 * sin argumentos y solo funcionaba mientras era un stub (ahora tiene C en code_80042b30.c). */
void fn_80042B30(void* c);
void fn_80042BAC(void* p);
void fn_80042B58(void* p);
void fn_8002C6E0(void* c);
void fn_8002C71C(void* p);
void fn_80060ABC(void* c);
void fn_80060AF4(void* p);
void fn_80060AA0(void* c);
void fn_80060A80(void* c);

static f32 clamp100(f32 x) {
    f64 v = lbl_802789C8.v;

    if (!((f64)x < v)) {
        v = lbl_802789D0.v;
        if (!((f64)x > v)) v = x;
    }
    return PPC_FRSP(v);
}

/* pareja activa (+0x954/+0x958 según +0x128) o el rival (+0x40) */
static u8* partner_or_foe(u8* c) {
    u32 f = CU32(c, 0x128);

    if ((f & 0x40000000) && CU32(c, 0x954) != 0) return DP(u8, CU32(c, 0x954));
    if ((f & 0x100000) && CU32(c, 0x958) != 0) return DP(u8, CU32(c, 0x958));
    return DP(u8, CU32(c, 0x40));
}

/* girar el modelo hacia la pareja/rival cuando lo piden los flags 0x60000 / 0x80 de +0x148 */
void fn_80040CA8(u8* c, s32 x) {
    gf32 v[3];
    u8* o;
    u8* m;

    (void)x;
    if (CU32(c, 0x148) & 0x60000) {
        CU32(c, 0x148) &= ~0x20000;
        o = partner_or_foe(c);
        m = MODEL(c);
        v[0].v = PPC_FSUBS(CF32(MODEL(o), 0xCC), CF32(m, 0xCC));
        v[1].v = PPC_FSUBS(CF32(MODEL(o), 0xAC), CF32(m, 0xAC));
        v[2].v = PPC_FSUBS(CF32(MODEL(o), 0xBC), CF32(m, 0xBC));
        fn_80065500(m, (void*)v);
        fn_800651D8(MODEL(c));
    }
    if (CU32(c, 0x148) & 0x80) {
        u8* j;

        CU32(c, 0x148) &= ~0x80;
        o = partner_or_foe(c);
        m = MODEL(c);
        j = SLOTJ(MODEL(o), 3);
        v[0].v = PPC_FSUBS(JX(j), CF32(m, 0xCC));
        /* RKO (21/10/26 19:27) — T5.71 s2 (entrada): el asm no escribe la y de este vector (sp+0xC, basura del llamante:
         * en chr_upd suele ser lo que dejó ahí el fn_80041028 anterior) y fn_80065500 la suma a la raíz. En C valía la y del
         * primer bloque o basura del host (un NaN movería el modelo): se fija 0, como el r30 de 0x21/17 (f5_workflow) */
        v[1].v = lbl_802789C0.v;
        v[2].v = PPC_FSUBS(JZ(j), CF32(m, 0xBC));
        fn_80065500(m, (void*)v);
        fn_800651D8(MODEL(c));
    }
}

/* empujes en el suelo: +0x1D4 velocidad (con aceleración +0x1D8) en la dirección +0x1AC + +0x1D0, y +0x1F4 (con
 * factor +0x1F8) en la dirección +0x1F0; acumulan en el desplazamiento del frame (+0x20C x, +0x214 z) */
void update_ground_push(u8* c, s32 x) {
    f32 v = CF32(c, 0x1D4);
    s32 ang = CS32(c, 0x1AC) + CS32(c, 0x1D0);
    s32 i;

    (void)x;
    if (v > lbl_802789C0.v || v < lbl_802789C0.v) {
        s32 pos = v > lbl_802789C0.v;

        i = (ang + 2) >> 2;
        CF32(c, 0x20C) = PPC_FMADDS(v, -SIN16(i), CF32(c, 0x20C));
        CF32(c, 0x214) = PPC_FMADDS(CF32(c, 0x1D4), SIN16(i + 0x1000), CF32(c, 0x214));
        CU32(c, 0x1CC) |= 1;
        CF32(c, 0x1D4) = PPC_FADDS(CF32(c, 0x1D4), CF32(c, 0x1D8));
        CF32(c, 0x1D4) = clamp100(CF32(c, 0x1D4));
        if (pos ? CF32(c, 0x1D4) < lbl_802789C0.v : CF32(c, 0x1D4) > lbl_802789C0.v) {
            CF32(c, 0x1D8) = lbl_802789C0.v;
            CF32(c, 0x1D4) = lbl_802789C0.v;
        }
    }
    if (!(CU32(c, 0x128) & 0x40100000)) {
        v = CF32(c, 0x1F4);
        if (v > lbl_802789C0.v) {
            i = (CS32(c, 0x1F0) + 2) >> 2;
            CF32(c, 0x20C) = PPC_FMADDS(v, -SIN16(i), CF32(c, 0x20C));
            CF32(c, 0x214) = PPC_FMADDS(CF32(c, 0x1F4), SIN16(i + 0x1000), CF32(c, 0x214));
            CU32(c, 0x1CC) |= 1;
            CF32(c, 0x1F4) = PPC_FMULS(CF32(c, 0x1F4), CF32(c, 0x1F8));
            CF32(c, 0x1F4) = clamp100(CF32(c, 0x1F4));
        }
    }
}

/* aterrizaje: si toca el suelo (+0x174) baja al suelo y quita la velocidad vertical
 * RKO (21/10/26 19:20) — T5.71 s2 (entrada): ppcdiff (casos 3, 8 y 23) — tras bajar al suelo el asm sale (b al epílogo,
 * 0x80041148); el C seguía y ponía también 0x100 en +0x12C si caía (dy < 0). Floats con ppcfp.h; y, dy, g y el suelo se
 * leen al entrar, como el asm (f2, f3, f4, f31). */
void fn_80041028(u8* c, s32 x) {
    f32 y = CF32(c, 0x1A0);
    f32 dy = CF32(c, 0x1DC);
    f32 g = CF32(c, 0x1E0);
    f32 floor = CF32(c, 0x174);
    f32 d;

    (void)x;   /* el asm no lee r4 */
    if (CU32(c, 0x130) & 0x100) return;
    CU32(c, 0x12C) &= ~0x180;
    if (CU32(c, 0x854) & 0x80) {
        f32 dc = fabsf(PPC_FSUBS(y, floor));
        f32 fy = JY(SLOTJ(MODEL(c), 14));

        if (fabsf(PPC_FSUBS(fy, floor)) < dc) y = fy;   /* fcmpo + bge: con NaN no cambia */
    }
    d = PPC_FSUBS(y, floor);
    if ((f64)d < lbl_802789D8.v && (f64)d > lbl_802789E0.v && lbl_802789C0.v == g && lbl_802789C0.v == dy) return;
    CU32(c, 0x12C) |= 0x80;
    if (PPC_FSUBS(PPC_FADDS(y, dy), lbl_802789E8.v) < floor && !(CU32(c, 0x128) & 0x01000000)) {
        gf32 p[3];

        CU32(c, 0x12C) &= ~0x80;
        CU32(c, 0x148) |= 0x80000;
        CF32(c, 0x1E0) = lbl_802789C0.v;
        CF32(c, 0x1DC) = lbl_802789C0.v;
        movement_set_chr(MODEL(c), (void*)p);
        p[1].v = floor;
        fn_800655C4(MODEL(c), (void*)p);
        fn_800651D8(MODEL(c));
        return;
    }
    if (dy < lbl_802789C0.v) CU32(c, 0x12C) |= 0x100;
}

/* en el aire: empuje +0x1E8 (dirección +0x1AC + +0x22C + +0x1E4) y gravedad (+0x1E0 · +0x238 / 256) sobre +0x1DC */
void update_air_push(u8* c, s32 x) {
    f32 g = CF32(c, 0x1E0);
    f32 d = PPC_FSUBS(CF32(c, 0x1A0), CF32(c, 0x174));
    f32 dy = CF32(c, 0x1DC);
    f32 add = lbl_802789C0.v;

    (void)x;
    if ((f64)d < lbl_802789D8.v && (f64)d > lbl_802789E0.v && add == g && add == dy) return;
    if (!(CU32(c, 0x130) & 0x2000) && (lbl_802789C0.v != dy || lbl_802789C0.v != g)) {
        s32 i = (CS32(c, 0x1AC) + (CS32(c, 0x22C) + CS32(c, 0x1E4) + 2)) >> 2;
        f32 v;

        CF32(c, 0x20C) = PPC_FMADDS(CF32(c, 0x1E8), -SIN16(i), CF32(c, 0x20C));
        CF32(c, 0x214) = PPC_FMADDS(CF32(c, 0x1E8), SIN16(i + 0x1000), CF32(c, 0x214));
        CU32(c, 0x1CC) |= 1;
        v = CF32(c, 0x1E8);
        if (v > lbl_802789C0.v) { /* (el original repite la rama con la misma condición: la de v < 0 no se ejecuta) */
            CF32(c, 0x1E8) = PPC_FADDS(v, CF32(c, 0x1EC));
            CF32(c, 0x1E8) = clamp100(CF32(c, 0x1E8));
            if (CF32(c, 0x1E8) < lbl_802789C0.v) {
                CF32(c, 0x1EC) = lbl_802789C0.v;
                CF32(c, 0x1E8) = lbl_802789C0.v;
            }
        }
    }
    if (!(CU32(c, 0x130) & 0x800) && dy <= lbl_802789C0.v) {
        add = dy;
        CF32(c, 0x1DC) = PPC_FMADDS(PPC_FMULS(g, (f32)CS32(c, 0x238)), lbl_802789EC.v, dy);
    } else if (!(CU32(c, 0x130) & 0x1000) && dy > lbl_802789C0.v) {
        f32 n;

        add = dy;
        n = PPC_FMADDS(PPC_FMULS(g, (f32)CS32(c, 0x238)), lbl_802789EC.v, dy);
        if ((f64)n > lbl_802789D0.v) n = lbl_802789F0.v;
        CF32(c, 0x1DC) = n;
    }
    if (lbl_802789C0.v != add) {
        CF32(c, 0x210) = PPC_FADDS(CF32(c, 0x210), add);
        CU32(c, 0x1CC) |= 1;
    }
}

/* ángulo de un vector en el plano XZ (0x10000 por vuelta) */
s32 fn_80042254(gf32* v) {
    return MATH_atan2(v[0].v, -v[2].v);
}

/* sqrtf en línea de MSL: frsqrte y 3 pasos de Newton en doble */
static f32 msl_sqrtf(f32 x) {
    if (x > lbl_802789C0.v) {
        f64 half = lbl_80278A08.v, three = lbl_80278A10.v;
        f64 r = PPC_FRSQRTE(x);
        f64 t;
        int k;

        for (k = 0; k < 3; k++) {
            t = r * r;
            r = half * r;
            t = -PPC_FMSUB(x, t, three);
            r = r * t;
        }
        return PPC_FRSP(x * r);
    }
    return x;
}

/* inclinación: atan2(y, |xz|) */
s32 fn_800421C4(gf32* v) {
    f32 sq = PPC_FADDS(PPC_FMULS(v[0].v, v[0].v), PPC_FMULS(v[2].v, v[2].v));

    return MATH_atan2(v[1].v, msl_sqrtf(sq));
}

/* RKO (21/10/26 19:18) — T5.71 s2 (entrada): ppcdiff (caso 558) — fmuls + fctiwz con ppcfp.h: fuera de rango, fctiwz satura
 * a 0x7FFFFFFF/0x80000000 y el (s32) de C da siempre 0x80000000 en x86 */
s32 fn_80041FC0(u8* c, s32 a) {
    return (s16)(a - PPC_FCTIWZ(PPC_FMULS(lbl_802789F8.v, CF32(DP(u8, CU32(MODEL(c), 0x3C)), 0x30))));
}

s16 fn_80041FF8(u8* c, s32 a) {
    return (s16)(a + PPC_FCTIWZ(PPC_FMULS(lbl_802789F8.v, CF32(DP(u8, CU32(MODEL(c), 0x3C)), 0x30))));
}

/* RKO (09/10/26 18:33) — T5.56: fn_80041B18, distancia horizontal (sin y) entre el punto medio de los huesos 6 y 3 de c
 * y el del otro personaje o (como fn_80041D10, que la calcula para el rival de +0x40). o se descarta sin modelo
 * (+0x110) o con una repetición en curso (GameCfg+0x8 & 0x8000000C y fn_800D0E68); con x == 0, el 0x14000 de +0x150 y
 * sin 0x80008000 en +0x128, lo sustituye el primero de la lista de (c+0x974)+0x4 si la hay. Sin o, desde el centro del
 * escenario (fn_80062050 +0xC, fn_80062090, fn_80062050 +0x2C, en ese orden). Devuelve float (f1 de PSVECDistance). */
f32 fn_80041B18(void* cp, void* op, s32 x);

f32 fn_80041B18(void* cp, void* op, s32 x) {
    u8* c = (u8*)cp;
    u8* o = (u8*)op;
    gf32 om[3], mm[3];
    u8* a;
    u8* b;

    if (o != NULL && CU32(o, 0x110) == 0) o = NULL;
    if ((CU32(lbl_802261D8, 0x8) & 0x8000000C) && fn_800D0E68() != 0) o = NULL;
    if (x == 0 && (CU32(c, 0x150) & 0x14000) && !(CU32(c, 0x128) & 0x80008000)) {
        u8* q = DP(u8, CU32(DP(u8, CU32(c, 0x974)), 0x4));

        if (q != NULL) o = DP(u8, CU32(q, 0));
    }
    if (o != NULL) {
        a = SLOTJ(MODEL(o), 6);
        b = SLOTJ(MODEL(o), 3);
        om[0].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JX(a), JX(b)), JX(b));
        om[1].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JY(a), JY(b)), JY(b));
        om[2].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JZ(a), JZ(b)), JZ(b));
    } else {
        om[0].v = CF32(fn_80062050(), 0xC);
        om[1].v = fn_80062090();
        om[2].v = CF32(fn_80062050(), 0x2C);
    }
    a = SLOTJ(MODEL(c), 6);
    b = SLOTJ(MODEL(c), 3);
    mm[0].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JX(a), JX(b)), JX(b));
    mm[1].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JY(a), JY(b)), JY(b));
    mm[2].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JZ(a), JZ(b)), JZ(b));
    om[1].v = lbl_802789C0.v;
    mm[1].v = lbl_802789C0.v;
    return PSVECDistance((const void*)mm, (const void*)om);
}

/* referencias del frame: rival (o pareja), punto medio de los huesos 6 y 3 de cada uno, ángulo, inclinación y
 * distancia horizontal al rival */
void fn_80041D10(u8* c, s32 x) {
    u8* o = DP(u8, CU32(c, 0x40));
    gf32 d[3], ctr[3], om[3], mm[3];
    f32 cx, cy, cz;
    u8* a;
    u8* b;

    if (o != NULL && CU32(o, 0x110) == 0) o = NULL;
    if ((CU32(lbl_802261D8, 0x8) & 0x8000000C) && fn_800D0E68() != 0) o = NULL;
    if (x == 0 && (CU32(c, 0x150) & 0x14000) && !(CU32(c, 0x128) & 0x80008000)) {
        u8* q = DP(u8, CU32(DP(u8, CU32(c, 0x974)), 0x4));

        if (q != NULL) o = DP(u8, CU32(q, 0));
    }
    CU32(c, 0x1CC) &= ~3;
    CS32(c, 0x22C) = 0;
    CF32(c, 0x20C) = lbl_802789C0.v;
    CF32(c, 0x210) = lbl_802789C0.v;
    CF32(c, 0x214) = lbl_802789C0.v;
    cx = CF32(fn_80062050(), 0xC);
    cy = fn_80062090();
    cz = CF32(fn_80062050(), 0x2C);
    if (o != NULL) {
        a = SLOTJ(MODEL(o), 6);
        b = SLOTJ(MODEL(o), 3);
        om[0].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JX(a), JX(b)), JX(b));
        om[1].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JY(a), JY(b)), JY(b));
        om[2].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JZ(a), JZ(b)), JZ(b));
        ctr[0].v = CF32(o, 0x19C);
        ctr[1].v = CF32(o, 0x1A0);
        ctr[2].v = CF32(o, 0x1A4);
    } else {
        om[0].v = cx;
        om[1].v = cy;
        om[2].v = cz;
        ctr[0].v = cx;
        ctr[1].v = cy;
        ctr[2].v = cz;
    }
    a = SLOTJ(MODEL(c), 6);
    b = SLOTJ(MODEL(c), 3);
    mm[0].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JX(a), JX(b)), JX(b));
    mm[1].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JY(a), JY(b)), JY(b));
    mm[2].v = PPC_FMADDS(lbl_802789F4.v, PPC_FSUBS(JZ(a), JZ(b)), JZ(b));
    d[0].v = PPC_FSUBS(CF32(c, 0x19C), ctr[0].v);
    d[1].v = PPC_FSUBS(CF32(c, 0x1A0), ctr[1].v);
    d[2].v = PPC_FSUBS(CF32(c, 0x1A4), ctr[2].v);
    CS32(c, 0x1BC) = (s16)(fn_80042254(d) - CS32(c, 0x1B0));
    CS32(c, 0x1C0) = fn_800421C4(d);
    CF32(c, 0x1C8) = PPC_FSUBS(CF32(c, 0x1A0), ctr[1].v);
    om[1].v = lbl_802789C0.v;
    mm[1].v = lbl_802789C0.v;
    CF32(c, 0x1C4) = PSVECDistance((const void*)mm, (const void*)om);
}

/* posición y orientación del frame desde el modelo; ángulo y distancia al centro del escenario; ¿los tres huesos de
 * apoyo (3, 20, 17) por encima del suelo + 4? */
void fn_80042030(u8* c, s32 x) {
    gf32 d[3];
    f32 cx, cy, cz;
    f64 lim;
    u8* m;

    (void)x;
    cx = CF32(fn_80062050(), 0xC);
    cy = fn_80062090();
    cz = CF32(fn_80062050(), 0x2C);
    movement_set_chr(MODEL(c), (u8*)c + 0x19C);
    CS32(c, 0x1B0) = fn_800654B4(MODEL(c));
    CS32(c, 0x1AC) = fn_80041FF8(c, CS32(c, 0x1B0));
    d[0].v = PPC_FSUBS(CF32(c, 0x19C), cx);
    d[1].v = PPC_FSUBS(CF32(c, 0x1A0), cy);
    d[2].v = PPC_FSUBS(CF32(c, 0x1A4), cz);
    CS32(c, 0x1B4) = (s16)(fn_80042254(d) - CS32(c, 0x1B0));
    CF32(c, 0x1B8) = PSVECMag((const void*)d);
    m = MODEL(c);
    /* RKO (21/10/26 19:27) — T5.71 s2 (entrada): el asm suma en doble (fadd, sin frsp) y compara los huesos con ese doble */
    lim = lbl_80278A00.v + (f64)CF32(c, 0x174);
    CU32(c, 0x12C) &= ~0x40000;
    if ((f64)JY(SLOTJ(m, 3)) > lim && (f64)JY(SLOTJ(m, 20)) > lim && (f64)JY(SLOTJ(m, 17)) > lim) {
        CU32(c, 0x12C) |= 0x40000;
    }
}

/* desplazamiento de la animación (posición del modelo − posición del frame) */
void fn_80042160(u8* c, s32 x) {
    gf32 p[3];

    (void)x;
    movement_set_chr(MODEL(c), (void*)p);
    CF32(c, 0x21C) = PPC_FSUBS(p[0].v, CF32(c, 0x19C));
    CF32(c, 0x220) = PPC_FSUBS(p[1].v, CF32(c, 0x1A0));
    CF32(c, 0x224) = PPC_FSUBS(p[2].v, CF32(c, 0x1A4));
}

/* aplicar el desplazamiento del frame al modelo */
void fn_80042280(u8* c, s32 x) {
    (void)x;
    fn_80065500(MODEL(c), (u8*)c + 0x20C);
    correct_forward_movement_towards_opponent(MODEL(c), CS32(c, 0x22C));
}

void reset_chr_physics(u8* c, s32 x) {
    s32 o;

    (void)x;
    CU32(c, 0x1CC) = 0;
    CU32(c, 0x1D0) = 0;
    for (o = 0x1D4; o <= 0x228; o += 4) {
        CF32(c, o) = lbl_802789C0.v;
    }
    CU32(c, 0x1E4) = 0;
    CU32(c, 0x1F0) = 0;
    CU32(c, 0x1FC) = 0;
    CU32(c, 0x208) = 0;
    CU32(c, 0x22C) = 0;
}

/* mando del personaje: botones del frame (en espejo si mira a la izquierda), pulsados, soltados
 * RKO (16/10/26 18:31) — T5.68 (framedata, propuesta): raw es la palabra entera (u32), como en el asm (r4 → r29 → r5 de
 * fn_80042C40) y en la declaración de chr_upd.c: con u16 se perdían las direcciones del stick (0x10000-0x80000) y el
 * jugador humano no podía andar, saltar ni hacer golpes con dirección. */
void fn_80042554(u8* c, u32 raw) {
    u32 facing = 0;
    u32 b = 0;
    s32 cam = fn_8001D6E8(0);
    s32 k = CS32(c, 0x18) < 4 ? CS32(c, 0x18) : 3;
    u32 prev;

    if (!(CU32(c, 0x0) & 0x10)) {
        s32 a;

        b = raw;
        a = cam + ((CU32(c, 0x12C) & 0x40) || (CU32(c, 0x130) & 0x10) ? CS32(c, 0x1AC) : CS32(c, 0x1B0));
        facing = ((u32)(s32)(s16)a >> 31) ^ 1;   /* RKO (16/10/26 18:52) — T5.68 (framedata, propuesta): signo del s16, como el asm (slwi 16 + srawi 16 + srwi 31) */
        if (CU32(c, 0x148) & 0x2000) facing = facing == 0;
        CU32(c, 0x878) = facing;
        if (CS32(c, 0x10) == 0) {
            b = fn_80042C40(c, lbl_80224B58 + k * 0x10 + 0x162C, raw);
            if (facing) {
                u32 n = b & ~3;

                if (b & 2) n |= 1;
                if (b & 1) n |= 2;
                b = n;
            }
            if (!(CU32(c, 0x130) & 0x400000) && ((CU32(c, 0x124) & 1) || (b & 2))) b |= 0x400;
        }
    }
    if (CS32(c, 0x2A4) > 0) { /* mandos cruzados temporales */
        u32 n = b;

        switch (CS32(c, 0x2A0)) {
        case 0:
            n = b & ~0xF;
            if (b & 2) n |= 1;
            if (b & 1) n |= 2;
            if (b & 4) n |= 8;
            if (b & 8) n |= 4;
            break;
        case 1:
            n = b & ~0x2230;
            if (b & 0x10) n |= 0x20;
            if (b & 0x20) n |= 0x10;
            if (b & 0x200) n |= 0x2000;
            if (b & 0x2000) n |= 0x200;
            break;
        }
        b = n;
        CS32(c, 0x2A4)--;
    }
    if ((CU32(c, 0x124) & 1) && (b & 2)) b |= 0x80;
    if (CU32(c, 0x130) & 0x80000000) b &= ~0x580F;
    if (CU32(c, 0x130) & 0x20000) b &= 0x580F;
    if (facing) b |= 0x100;
    if (CU32(c, 0x44) != 0) {
        gu32* f = DP(gu32, CU32(c, 0x44));

        if (f->v & 0x80000) {
            f->v &= ~0x80000;
            b &= ~0x7A7F;
        }
    }
    prev = ((gu16*)(c + 0x3BE))->v;
    ((gu16*)(c + 0x3BC))->v = (u16)prev;
    ((gu16*)(c + 0x3BE))->v = (u16)b;
    ((gs16*)(c + 0x3C0))->v = (s16)(b & (b ^ ((gu16*)(c + 0x3BC))->v));
    ((gs16*)(c + 0x3C2))->v = (s16)((b & (b ^ ((gu16*)(c + 0x3BC))->v)) >> 16);
    ((gs16*)(c + 0x3C4))->v = (s16)(((gu16*)(c + 0x3BC))->v & (b ^ ((gu16*)(c + 0x3BC))->v));
}

/* historial de direcciones y botones (anillo de 16 en +0x394, índices +0x3B4/+0x3B6, frames sin pulsar +0x3B8) */
void fn_800427FC(u8* c, s32 x) {
    u8* h = c + 0x30C;
    u32 pressed = ((gu16*)(c + 0x3C0))->v & 0x227F;
    u32 held = ((gu16*)(c + 0x3BE))->v & 0x227F;
#define HS16(o) (((gs16*)(h + (o)))->v)

    (void)x;
    if (HS16(0xAC) >= 0x3C && pressed != 0) fn_80042B58(h);
    if (pressed != 0) {
        HS16(0xAC) = 0;
    } else if (HS16(0xAC) <= 0x3C) {
        HS16(0xAC)++;
    }
    HS16(0xA8) = HS16(0xA8) % 16;
    HS16(0xAA) = HS16(0xAA) % 16;
    if ((pressed & 0x227F) || ((held & 0xF) != 0 && (((gu16*)(h + 0x88))[HS16(0xAA)].v & 0xF) != (held & 0xF))) {
        HS16(0xAA)++;
        HS16(0xAA) = HS16(0xAA) % 16;
        if (HS16(0xAA) == HS16(0xA8)) {
            HS16(0xA8)++;
            HS16(0xA8) = HS16(0xA8) % 16;
        }
        ((gu16*)(h + 0x88))[HS16(0xAA)].v = (u16)held;
    }
#undef HS16
}

/* por botón: frames pulsado (+0x30C) y desde que se soltó (+0x34C) → dobles pulsaciones, mantenidos
 * RKO (21/10/26 19:21) — T5.71 s2 (entrada): ppcdiff (casos 0, 5 y 6) — con el bit 0x10 de +0x0 el asm pone a 0 los ocho
 * u16 del mando y sale (blr en 0x800429A0); el C seguía con el bucle: ponía a 0 los contadores de pulsado, sumaba los de
 * soltado y reescribía +0x3C6/+0x3C8/+0x3CA. */
void fn_80042960(u8* c, s32 x) {
    u8* h = c + 0x30C;
    u32 dbl = 0, fresh = 0, longp = 0;
    s32 i;

    (void)x;
    if (CU32(c, 0x0) & 0x10) {
        ((gu16*)(c + 0x3C0))->v = 0;
        ((gu16*)(c + 0x3C4))->v = 0;
        ((gu16*)(c + 0x3C2))->v = 0;
        ((gu16*)(c + 0x3BE))->v = 0;
        ((gu16*)(c + 0x3BC))->v = 0;
        ((gu16*)(c + 0x3C8))->v = 0;
        ((gu16*)(c + 0x3C6))->v = 0;
        ((gu16*)(c + 0x3CA))->v = 0;
        return;
    }
    for (i = 0; i < 16; i++) {
        u32 bit = 1u << i;
        gu32* hold = (gu32*)(h + i * 4);
        gu32* rel = (gu32*)(h + 0x40 + i * 4);

        if (((gu16*)(c + 0x3C0))->v & bit) {
            if (rel->v <= CU32(h, 0x80) && rel->v < 0xC) dbl |= bit;
            rel->v = 0;
            hold->v = 0;
        } else {
            if (((gu16*)(c + 0x3BE))->v & bit) {
                hold->v++;
                if (hold->v <= 0x10 && (((gu16*)(c + 0x3C8))->v & bit)) dbl |= bit;
            } else {
                hold->v = 0;
            }
            rel->v++;
        }
        if (rel->v <= 4) fresh |= bit;
        if (hold->v >= 3) longp |= bit;
    }
    if (CU32(h, 0x84) < 0x3E8) CU32(h, 0x84)++;
    if (((gu16*)(c + 0x3C0))->v != 0) {
        CU32(h, 0x80) = 0;
    } else {
        CU32(h, 0x80)++;
    }
    ((gu16*)(c + 0x3CA))->v = (u16)longp;
    ((gu16*)(c + 0x3C6))->v = (u16)fresh;
    ((gu16*)(c + 0x3C8))->v = (u16)dbl;
}

/* reiniciar el mando y los historiales del personaje (chr_init) */
void fn_80042AC4(u8* c, s32 x) {
    (void)x;
    fn_80042B30(c);   /* el asm deja c en r3 (mr r31, r3; bl fn_80042B30) */
    fn_80042BAC(c + 0x30C);
    fn_80042B58(c + 0x30C);
    fn_8002C6E0(c);
    fn_8002C71C(c + 0x558);
    fn_80060ABC(c);
    fn_80060AF4(c + 0x3CC);
    fn_80060AA0(c);
    fn_80060A80(c);
}

/* RKO (04/10/26 08:59) — T5.53: fn_80041790 y fn_800413E4, desde el asm. Valores absolutos, negaciones y productos en
 * u32 como la consola (abs(INT_MIN) = INT_MIN, sin desbordes con signo de C). */
s32 fn_80041790(u8* c, u8* t);
#define PH_ABS(x) ((s32)(((u32)(x) ^ (u32)((s32)(x) >> 31)) - (u32)((s32)(x) >> 31)))

/* ángulo (s16) de la dirección «t → c» en el plano, relativo a la orientación de c (+0x1B0); si t no existe, no
 * tiene modelo o hay una repetición en curso (GameCfg+0x8 & 0x8000000C y fn_800D0E68), desde el centro del escenario.
 * El asm pone r5 = 0, que no se lee. */
s32 fn_80041790(u8* c, u8* t) {
    gf32 v[3];
    f32 a0, a1, a2;

    if (t != NULL && CU32(t, 0x110) == 0) t = NULL;
    if ((CU32(lbl_802261D8, 0x8) & 0x8000000C) && fn_800D0E68() != 0) t = NULL;
    if (t != NULL) {
        ((gu32*)v)[0].v = CU32(t, 0x19C);
        ((gu32*)v)[1].v = CU32(t, 0x1A0);
        ((gu32*)v)[2].v = CU32(t, 0x1A4);
    } else {
        v[0].v = CF32(fn_80062050(), 0xC);
        v[1].v = fn_80062090();
        v[2].v = CF32(fn_80062050(), 0x2C);
    }
    a0 = v[0].v;
    a1 = v[1].v;
    a2 = v[2].v;
    v[0].v = PPC_FSUBS(CF32(c, 0x19C), a0);
    v[1].v = PPC_FSUBS(CF32(c, 0x1A0), a1);
    v[2].v = PPC_FSUBS(CF32(c, 0x1A4), a2);
    return (s16)(u16)((u32)fn_80042254(v) - (u32)CS32(c, 0x1B0));
}

/* v < -lim → -lim; si no, min(v, lim) (el orden de las comparaciones del asm; lim puede ser negativo) */
static s32 ph_clamp(s32 v, s32 lim) {
    s32 lo = (s32)(0u - (u32)lim);

    if (v < lo) return lo;
    if (v > lim) return lim;
    return v;
}

/* Por frame: flags de orientación respecto al rival en +0x12C (0x400000 de espaldas, 0x400 / 0x100000 de lado o
 * detrás; con el bit 0x10000 de +0x150, respecto al rival del dueño) y corrección de giro +0x22C (con el bit 2 de
 * +0x1CC) recortada por la velocidad +0x238: seguimiento (0x20000 en +0x12C, de frente o de espaldas con 0x08000000),
 * 0x02000000 de +0x130, o 0x08000000 de +0x130 si el rival tiene 0x02000000 en +0x128. +0x208 se descuenta con +0x238
 * y al acabar quita el 0x20000. */
void fn_800413E4(u8* c) {
    s32 out = 0;
    s32 a = CS32(c, 0x1BC);
    u32 foe = CU32(c, 0x40);
    s32 r, lim;
    u32 q, w;

    if (CU32(c, 0x150) & 0x10000) {
        q = CU32(DP(u8, CU32(c, 0x974)), 0x4);
        if (q != 0) {
            u8* own = DP(u8, CU32(DP(u8, q), 0x0));

            a = fn_80041790(c, DP(u8, CU32(own, 0x40)));
            foe = CU32(own, 0x40);
        }
    }
    CU32(c, 0x12C) &= 0xFFAFFBFF;
    if (PH_ABS(a) > 0x4000) CU32(c, 0x12C) |= 0x00400000;
    if (CU32(c, 0x150) & 0x10000) {
        q = CU32(DP(u8, CU32(c, 0x974)), 0x4);
        if (q != 0) {
            u8* own = DP(u8, CU32(DP(u8, q), 0x0));

            a = fn_80041FC0(c, a);
            foe = CU32(own, 0x40);
        }
    } else {
        a = fn_80041FC0(c, CS32(c, 0x1BC));
    }
    if (PH_ABS(a) > 0x3555) CU32(c, 0x12C) |= 0x400;
    if (PH_ABS(a) > 0x5555) CU32(c, 0x12C) |= 0x00100000;
    if (foe == 0) return;
    r = fn_80041FC0(c, CS32(c, 0x1BC));
    if (!(CU32(DP(u8, foe), 0x130) & 0x04000000)) {
        w = CU32(c, 0x12C);
        if (w & 0x20000) {
            lim = (s32)((u32)CS32(c, 0x238) * 0xB60u) / 256;
            if (w & 0x08000000) {
                if (PH_ABS(r) > CS32(c, 0x1FC) || (CU32(c, 0x1CC) & 4)) {
                    out = ph_clamp((s16)(u16)((u32)r - 0x8000u), lim);
                }
            } else {
                if (PH_ABS(r) < CS32(c, 0x1FC) || (CU32(c, 0x1CC) & 4)) out = ph_clamp(r, lim);
            }
        } else {
            u32 g = CU32(c, 0x130);

            lim = 0;
            if (g & 0x02000000) {
                lim = (s32)((u32)CS32(c, 0x238) * 0x222u) / 256;
            } else if ((g & 0x08000000) && (CU32(DP(u8, foe), 0x128) & 0x02000000)) {
                lim = (s32)((u32)CS32(c, 0x238) * 0x5B0u) / 256;
            } else {
                g = 0;
            }
            if (g != 0) {
                if (PH_ABS(r) <= 0x2AAA) out = ph_clamp(r, lim);
                else if (PH_ABS(r) >= 0x5555) out = ph_clamp((s16)(u16)((u32)r - 0x8000u), lim);
            }
        }
    }
    r = CS32(c, 0x208);
    if (r != 0) {
        CS32(c, 0x208) = (s32)((u32)r - (u32)CS32(c, 0x238));
        if (CS32(c, 0x208) <= 0) {
            CS32(c, 0x208) = 0;
            CU32(c, 0x12C) &= ~0x20000u;
        }
    }
    if (out != 0) {
        CS32(c, 0x22C) = out;
        CU32(c, 0x1CC) |= 2;
    }
}
#undef PH_ABS

/* RKO (08/10/26 13:33) — T5.54: fn_8004189C y fn_800419F8, desde el asm. Objetivo de c como en fn_80041790 (t sin
 * modelo +0x110, o repetición en curso: ninguno) y, con x == 0, el bit 0x14000 de +0x150 y sin 0x80008000 en +0x128,
 * el dueño de c (((c+0x974)+0x4)+0x0) si (c+0x974)+0x4 existe. Sin objetivo, el centro del escenario. */
static u8* ph_target(u8* c, u8* t, s32 x) {
    if (t != NULL && CU32(t, 0x110) == 0) t = NULL;
    if ((CU32(lbl_802261D8, 0x8) & 0x8000000C) && fn_800D0E68() != 0) t = NULL;
    if (x == 0 && (CU32(c, 0x150) & 0x14000) && !(CU32(c, 0x128) & 0x80008000)) {
        u8* q = DP(u8, CU32(DP(u8, CU32(c, 0x974)), 0x4));

        if (q != NULL) t = DP(u8, CU32(q, 0x0));
    }
    return t;
}

/* posición del objetivo (copia de bits, lfs/stfs) o centro del escenario (fn_80062050 +0xC, fn_80062090,
 * fn_80062050 +0x2C, en ese orden) */
static void ph_target_pos(u8* t, gf32* v) {
    if (t != NULL) {
        ((gu32*)v)[0].v = CU32(t, 0x19C);
        ((gu32*)v)[1].v = CU32(t, 0x1A0);
        ((gu32*)v)[2].v = CU32(t, 0x1A4);
    } else {
        v[0].v = CF32(fn_80062050(), 0xC);
        v[1].v = fn_80062090();
        v[2].v = CF32(fn_80062050(), 0x2C);
    }
}

/* ángulo (s16) de la dirección «objetivo → c» en el plano, relativo a la orientación de c (+0x1B0) */
s32 fn_8004189C(u8* c, u8* t, s32 x) {
    gf32 v[3];
    f32 a0, a1, a2;

    ph_target_pos(ph_target(c, t, x), v);
    a0 = v[0].v;
    a1 = v[1].v;
    a2 = v[2].v;
    v[0].v = PPC_FSUBS(CF32(c, 0x19C), a0);
    v[1].v = PPC_FSUBS(CF32(c, 0x1A0), a1);
    v[2].v = PPC_FSUBS(CF32(c, 0x1A4), a2);
    return (s16)(u16)((u32)fn_80042254(v) - (u32)CS32(c, 0x1B0));
}

/* altura de c sobre el objetivo (c+0x1A0 - y del objetivo o del centro del escenario) */
f32 fn_800419F8(u8* c, u8* t, s32 x) {
    gf32 v[3];

    ph_target_pos(ph_target(c, t, x), v);
    return PPC_FSUBS(CF32(c, 0x1A0), v[1].v);
}

/* RKO (29/10/26 11:23) — T5.77 (P2): volcados de depuración del personaje (grupos de debug_print_group de chr_util.c; sin uso en
 * los guiones), desde el asm de GNT4 (SCON4 no los parchea; cmpver: iguales en las dos versiones). Solo GLIB_DPrintf con
 * los textos del DOL (lbl_801FEF98…); los floats van promovidos a doble como en el asm (crset 6) y los ángulos en
 * enteros salen como (f32)x · lbl_802789B4 (360/65536, fmuls). x no se lee en ninguno.
 *  - fn_800407D8: «LM» y las matrices 3x4 del modelo (+0x110: +0xA0 y +0xD0), del hueco +0xA8 y del +0x2C4 de +0x3C.
 *  - fn_800409D8: FLAG +0x1CC y los movimientos M/D/J/Y/R y ROLL/MOVE (+0x1D0…+0x22C).
 *  - fn_80040B68: POS/DIR/ROT, FLOOR (fn_80062090), TDIR/DIST y CDIR/DIST (+0x174…+0x1C8).
 *  - fn_80042330: las 16 últimas entradas (u16 en +0x394, índice desde (+0x3B4 + 1) % 16 con signo): dirección en
 *    notación numérica (bits 0-3, jumptable_80208920; X fuera de las 11) y P/K/B/G (bits 4, 5, 6 y 9) o '-'; el texto
 *    va en la pila (GLIB_DPrintf(buf)), con un salto de línea tras la 8.ª y al final.
 *  - fn_8004250C: los seis u16 de botones +0x3BE, +0x3C0, +0x3C4, +0x3C6, +0x3C8 y +0x3CA. */
void GLIB_DPrintf(char* fmt, ...);
extern char lbl_801FEF98[];         /* textos de los volcados (.data) */
extern char lbl_801FF0F8[];
extern char lbl_80278990[];         /* .sdata2: «LM\n», «TSR_LM\n», «J_MOVE\n», «J_HIP\n», «FLAG%x\n», «\n» */
extern char lbl_80278994[];
extern char lbl_8027899C[];
extern char lbl_802789A4[];
extern char lbl_802789AC[];
extern char lbl_80278A18[];
extern const gf32 lbl_802789B4;     /* 360/65536 */
void fn_800407D8(void* c, s32 x);
void fn_800409D8(void* c, s32 x);
void fn_80040B68(void* c, s32 x);
void fn_80042330(void* c, s32 x);
void fn_8004250C(void* c, s32 x);

#define DPH_ANG(c, o) ((f64)PPC_FMULS(lbl_802789B4.v, (f32)CS32((c), (o))))
#define DPH_F(c, o) ((f64)CF32((c), (o)))

static void dph_mtx(u8* m) {
    GLIB_DPrintf(lbl_801FEF98, DPH_F(m, 0x0), DPH_F(m, 0x4), DPH_F(m, 0x8), DPH_F(m, 0xC));
    GLIB_DPrintf(lbl_801FEF98, DPH_F(m, 0x10), DPH_F(m, 0x14), DPH_F(m, 0x18), DPH_F(m, 0x1C));
    GLIB_DPrintf(lbl_801FEF98, DPH_F(m, 0x20), DPH_F(m, 0x24), DPH_F(m, 0x28), DPH_F(m, 0x2C));
}

void fn_800407D8(void* c, s32 x) {
    (void)x;
    GLIB_DPrintf(lbl_80278990);
    dph_mtx(DP(u8, CU32(c, 0x110) + 0xA0u));
    GLIB_DPrintf(lbl_80278994);
    dph_mtx(DP(u8, CU32(c, 0x110) + 0xD0u));
    GLIB_DPrintf(lbl_8027899C);
    dph_mtx(DP(u8, CU32(DP(u8, CU32(DP(u8, CU32(c, 0x110)), 0x3C)), 0xA8) + 0x44u));
    GLIB_DPrintf(lbl_802789A4);
    dph_mtx(DP(u8, CU32(DP(u8, CU32(DP(u8, CU32(c, 0x110)), 0x3C)), 0x2C4) + 0x44u));
}

void fn_800409D8(void* c, s32 x) {
    (void)x;
    GLIB_DPrintf(lbl_802789AC, CU32(c, 0x1CC));
    GLIB_DPrintf(lbl_801FEF98 + 0x1C, DPH_ANG(c, 0x1D0), DPH_F(c, 0x1D4), DPH_F(c, 0x1D8));
    GLIB_DPrintf(lbl_801FEF98 + 0x3C, DPH_ANG(c, 0x1F0), DPH_F(c, 0x1F4), DPH_F(c, 0x1F8));
    GLIB_DPrintf(lbl_801FEF98 + 0x5C, DPH_ANG(c, 0x1E4), DPH_F(c, 0x1E8), DPH_F(c, 0x1EC));
    GLIB_DPrintf(lbl_801FEF98 + 0x7C, DPH_F(c, 0x1DC), DPH_F(c, 0x1E0));
    GLIB_DPrintf(lbl_801FEF98 + 0x94, DPH_ANG(c, 0x1FC), (f64)PPC_FMULS(lbl_802789B4.v, CF32(c, 0x200)),
                 CU32(c, 0x208));
    GLIB_DPrintf(lbl_801FEF98 + 0xB0, DPH_ANG(c, 0x22C), DPH_F(c, 0x20C), DPH_F(c, 0x210), DPH_F(c, 0x214));
}

void fn_80040B68(void* c, s32 x) {
    f32 y;

    (void)x;
    GLIB_DPrintf(lbl_801FEF98 + 0xD4, DPH_F(c, 0x19C), DPH_F(c, 0x1A0), DPH_F(c, 0x1A4), DPH_ANG(c, 0x1AC),
                 DPH_ANG(c, 0x1B0));
    y = fn_80062090();
    GLIB_DPrintf(lbl_801FEF98 + 0x100, DPH_F(c, 0x174), (f64)y);
    GLIB_DPrintf(lbl_801FEF98 + 0x120, DPH_ANG(c, 0x1BC), DPH_ANG(c, 0x1C0), DPH_F(c, 0x1C4), DPH_F(c, 0x1C8));
    GLIB_DPrintf(lbl_801FEF98 + 0x144, DPH_ANG(c, 0x1B4), DPH_F(c, 0x1B8));
}

void fn_80042330(void* c, s32 x) {
    s32 idx = (s32)((gs16*)((u8*)c + 0x3B4))->v + 1;
    s32 i;

    (void)x;
    idx %= 16;
    for (i = 0; i < 16; i++) {
        u32 h = ((gu16*)((u8*)c + 0x394 + idx * 2))->v;
        char buf[8];

        switch (h & 0xF) {
        case 0: buf[0] = 0x2D; break;
        case 1: buf[0] = 0x36; break;
        case 2: buf[0] = 0x34; break;
        case 4: buf[0] = 0x38; break;
        case 5: buf[0] = 0x39; break;
        case 6: buf[0] = 0x37; break;
        case 8: buf[0] = 0x32; break;
        case 9: buf[0] = 0x33; break;
        case 10: buf[0] = 0x31; break;
        default: buf[0] = 0x58; break;
        }
        buf[1] = (h & 0x10) ? 0x50 : 0x2D;
        buf[2] = (h & 0x20) ? 0x4B : 0x2D;
        buf[3] = (h & 0x40) ? 0x42 : 0x2D;
        buf[4] = (h & 0x200) ? 0x47 : 0x2D;
        buf[5] = 0x20;
        buf[6] = 0;
        GLIB_DPrintf(buf);
        if (i == 7) GLIB_DPrintf(lbl_80278A18);
        idx = (idx + 1) % 16;
    }
    GLIB_DPrintf(lbl_80278A18);
}

void fn_8004250C(void* c, s32 x) {
    (void)x;
    GLIB_DPrintf(lbl_801FF0F8, (u32)((gu16*)((u8*)c + 0x3BE))->v, (u32)((gu16*)((u8*)c + 0x3C0))->v,
                 (u32)((gu16*)((u8*)c + 0x3C4))->v, (u32)((gu16*)((u8*)c + 0x3C6))->v,
                 (u32)((gu16*)((u8*)c + 0x3C8))->v, (u32)((gu16*)((u8*)c + 0x3CA))->v);
}
#undef DPH_F
#undef DPH_ANG
#endif
