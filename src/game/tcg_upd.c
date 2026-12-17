/* RKO (29/09/26 20:49) — T5.40: trozo de tcg_cell.c (0x80096B9C-0x800992B4, G4NJDA): TCG_UpdateCellData (0x2574 B, C++ en el DOL: actualizar y dibujar las celdas TCG de los menús cada frame) y fn_80099110. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void css_update_values();
void fn_800430AC();
void fn_800849C0();
void fn_800849F4();
void fn_80084AB0();
void fn_80084BB4();
void fn_80084C0C();
void fn_80084C84();
void fn_80090D70();
void fn_8009A420();
void fn_8009BB8C();
void fn_8009BF84();
void fn_8009C328();
void fn_8009C490();
void fn_8009CFB8();
void fn_8009DB6C();
void fn_8009DC7C();
void fn_8009DD34();
void fn_8009E29C();
void fn_8009E2A0();
void fn_8009EB94();
void fn_8009ECEC();
void fn_8009EE08();
void fn_8009EF24();
void fn_8009EFE4();
void fn_8009F0A4();
void fn_8009F178();
void fn_8009F24C();
void fn_800CC4F4();
void fn_800D6A94();
void fn_800D7138();
void fn_800D7380();
void fn_800D868C();
void fn_800D874C();
void fn_800D8818();
void fn_800D8904();
void fn_800D8B98();
void fn_800D8D50();
void fn_800DA1B4();
void fn_800E15E8();
void fn_800E1878();
void fn_80158348();
void fn_801583E8();
void fn_80158710();
void fn_80159B90();
void fn_80159D70();
void fn_80159FAC();
void fn_8015A314();
void fn_8015A574();
void fn_8015AE80();
void fn_8015BBCC();
void fn_8015EABC();
void fn_8015EB18();
void get_texture_by_id();
void init_tpl();
void init_tpl2();
void init_tpl3();
extern u8 jumptable_8020D1A4[];
extern u8 jumptable_8020D268[];
extern u8 jumptable_8020D2BC[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802233A8[];
extern u8 lbl_802261D8[];
extern u8 lbl_8027703C[4];
extern u8 lbl_80277198[8];
extern const gf32 lbl_802793A0;
extern const gf32 lbl_802793A4;
extern const gf32 lbl_802793A8;
extern const gf32 lbl_802793AC;
extern const gf64 lbl_802793C0;
extern const gf32 lbl_802793C8;
extern const gf32 lbl_802793CC;
extern const gf32 lbl_802793D0;
extern const gf32 lbl_802793D4;
extern const gf32 lbl_802793D8;
extern const gf32 lbl_802793DC;
extern const gf32 lbl_802793E0;
extern const gf32 lbl_802793E4;
extern const gf32 lbl_802793E8;
extern const u8 lbl_802793EC[3];
extern const gf64 lbl_802793F0;
void print_save_data_stats();
void print_score_attack_score();
void print_shift_jis();
void print_shop_text();
void print_text_to_screen();
void set_rgba();
void set_tex_stretch();
void TCG_UpdateCellData__FP12_TCGCELLDATAUiiUl();
void fn_80099110();

asm void TCG_UpdateCellData__FP12_TCGCELLDATAUiiUl() {
    nofralloc
    stwu r1, -0x3b0(r1)
    mflr r0
    stw r0, 0x3b4(r1)
    stfd f31, 0x3a0(r1)
    psq_st f31, 0x3a8(r1), 0, 0
    stfd f30, 0x390(r1)
    psq_st f30, 0x398(r1), 0, 0
    stfd f29, 0x380(r1)
    psq_st f29, 0x388(r1), 0, 0
    stmw r21, 0x354(r1)
    li r25, 0x0
    lis r5, lbl_802233A8@ha
    lis r4, lbl_802261D8@ha
    mr r30, r3
    mr r24, r25
    addi r26, r5, lbl_802233A8@l
    addi r27, r4, lbl_802261D8@l
    li r31, 0x0
    b lbl_800990D4
lbl_80096BE8:
    lwz r0, 0x8(r4)
    add r3, r0, r25
    stw r3, 0x1c(r1)
    lwz r0, 0x14(r4)
    add r0, r0, r24
    stw r0, 0x18(r1)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    bne lbl_800990C8
    lwz r4, 0x14(r30)
    lwz r0, 0x8(r4)
    clrlwi. r0, r0, 31
    beq lbl_80096C2C
    lis r4, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r4)
    cmpwi r0, 0x0
    bne lbl_800983AC
lbl_80096C2C:
    lwz r0, 0xa4(r3)
    cmpwi r0, 0x2
    beq lbl_80096D40
    bge lbl_80096C48
    cmpwi r0, 0x1
    bge lbl_80096C54
    b lbl_80096F2C
lbl_80096C48:
    cmpwi r0, 0x4
    bge lbl_80096F2C
    b lbl_80096E38
lbl_80096C54:
    lwz r4, 0xa8(r3)
    lwz r0, 0xac(r3)
    cmpw r4, r0
    bge lbl_80096C70
    addi r0, r4, 0x1
    stw r0, 0xa8(r3)
    b lbl_80096C7C
lbl_80096C70:
    li r0, 0x0
    stw r0, 0xa4(r3)
    b lbl_80096F2C
lbl_80096C7C:
    lwz r3, 0x1c(r1)
    lwz r8, 0xb0(r3)
    lwz r0, 0xb4(r3)
    lwz r5, 0xa8(r3)
    subf r4, r8, r0
    lwz r0, 0xb8(r3)
    mullw r5, r5, r4
    lwz r4, 0xac(r3)
    stw r0, 0x14(r1)
    lwz r0, 0xbc(r3)
    lbz r11, 0x14(r1)
    stw r0, 0x10(r1)
    divw r6, r5, r4
    lbz r4, 0x10(r1)
    lbz r0, 0x15(r1)
    lbz r5, 0x11(r1)
    subf r7, r11, r4
    lbz r4, 0x16(r1)
    add r6, r8, r6
    subf r9, r0, r5
    mullw r10, r6, r7
    lbz r7, 0x12(r1)
    lbz r5, 0x17(r1)
    subf r8, r4, r7
    lbz r7, 0x13(r1)
    subf r7, r5, r7
    srawi r10, r10, 8
    addze r10, r10
    mullw r9, r6, r9
    add r10, r11, r10
    stb r10, 0xc0(r3)
    lwz r3, 0x1c(r1)
    srawi r9, r9, 8
    addze r9, r9
    add r9, r0, r9
    mullw r0, r6, r8
    stb r9, 0xc1(r3)
    lwz r3, 0x1c(r1)
    srawi r0, r0, 8
    addze r0, r0
    add r4, r4, r0
    mullw r0, r6, r7
    stb r4, 0xc2(r3)
    lwz r3, 0x1c(r1)
    srawi r0, r0, 8
    addze r0, r0
    add r0, r5, r0
    stb r0, 0xc3(r3)
    b lbl_80096F2C
lbl_80096D40:
    lwz r4, 0xa8(r3)
    lwz r0, 0xac(r3)
    cmpw r4, r0
    bge lbl_80096D5C
    addi r0, r4, 0x1
    stw r0, 0xa8(r3)
    b lbl_80096D74
lbl_80096D5C:
    li r4, 0x3
    li r0, 0x0
    stw r4, 0xa4(r3)
    lwz r3, 0x1c(r1)
    stw r0, 0xa8(r3)
    b lbl_80096F2C
lbl_80096D74:
    lwz r3, 0x1c(r1)
    lwz r8, 0xb0(r3)
    lwz r0, 0xb4(r3)
    lwz r5, 0xa8(r3)
    subf r4, r8, r0
    lwz r0, 0xb8(r3)
    mullw r5, r5, r4
    lwz r4, 0xac(r3)
    stw r0, 0x14(r1)
    lwz r0, 0xbc(r3)
    lbz r11, 0x14(r1)
    stw r0, 0x10(r1)
    divw r6, r5, r4
    lbz r4, 0x10(r1)
    lbz r0, 0x15(r1)
    lbz r5, 0x11(r1)
    subf r7, r11, r4
    lbz r4, 0x16(r1)
    add r6, r8, r6
    subf r9, r0, r5
    mullw r10, r6, r7
    lbz r7, 0x12(r1)
    lbz r5, 0x17(r1)
    subf r8, r4, r7
    lbz r7, 0x13(r1)
    subf r7, r5, r7
    srawi r10, r10, 8
    addze r10, r10
    mullw r9, r6, r9
    add r10, r11, r10
    stb r10, 0xc0(r3)
    lwz r3, 0x1c(r1)
    srawi r9, r9, 8
    addze r9, r9
    add r9, r0, r9
    mullw r0, r6, r8
    stb r9, 0xc1(r3)
    lwz r3, 0x1c(r1)
    srawi r0, r0, 8
    addze r0, r0
    add r4, r4, r0
    mullw r0, r6, r7
    stb r4, 0xc2(r3)
    lwz r3, 0x1c(r1)
    srawi r0, r0, 8
    addze r0, r0
    add r0, r5, r0
    stb r0, 0xc3(r3)
    b lbl_80096F2C
lbl_80096E38:
    lwz r4, 0xa8(r3)
    lwz r0, 0xac(r3)
    cmpw r4, r0
    bge lbl_80096E54
    addi r0, r4, 0x1
    stw r0, 0xa8(r3)
    b lbl_80096E6C
lbl_80096E54:
    li r4, 0x2
    li r0, 0x0
    stw r4, 0xa4(r3)
    lwz r3, 0x1c(r1)
    stw r0, 0xa8(r3)
    b lbl_80096F2C
lbl_80096E6C:
    lwz r3, 0x1c(r1)
    lwz r8, 0xb0(r3)
    lwz r0, 0xb4(r3)
    lwz r5, 0xa8(r3)
    subf r4, r8, r0
    lwz r0, 0xbc(r3)
    mullw r5, r5, r4
    lwz r4, 0xac(r3)
    stw r0, 0x14(r1)
    lwz r0, 0xb8(r3)
    lbz r11, 0x14(r1)
    stw r0, 0x10(r1)
    divw r6, r5, r4
    lbz r4, 0x10(r1)
    lbz r0, 0x15(r1)
    lbz r5, 0x11(r1)
    subf r7, r11, r4
    lbz r4, 0x16(r1)
    add r6, r8, r6
    subf r9, r0, r5
    mullw r10, r6, r7
    lbz r7, 0x12(r1)
    lbz r5, 0x17(r1)
    subf r8, r4, r7
    lbz r7, 0x13(r1)
    subf r7, r5, r7
    srawi r10, r10, 8
    addze r10, r10
    mullw r9, r6, r9
    add r10, r11, r10
    stb r10, 0xc0(r3)
    lwz r3, 0x1c(r1)
    srawi r9, r9, 8
    addze r9, r9
    add r9, r0, r9
    mullw r0, r6, r8
    stb r9, 0xc1(r3)
    lwz r3, 0x1c(r1)
    srawi r0, r0, 8
    addze r0, r0
    add r4, r4, r0
    mullw r0, r6, r7
    stb r4, 0xc2(r3)
    lwz r3, 0x1c(r1)
    srawi r0, r0, 8
    addze r0, r0
    add r0, r5, r0
    stb r0, 0xc3(r3)
lbl_80096F2C:
    lwz r3, 0x1c(r1)
    lwz r0, 0x1c(r3)
    cmplwi r0, 0x0
    beq lbl_800978AC
    li r4, 0x0
    li r5, 0x0
lbl_80096F44:
    lwz r3, 0x1c(r1)
    lwz r0, 0x1c(r3)
    srw r6, r0, r4
    clrlwi. r6, r6, 31
    beq lbl_8009789C
    cmplwi r4, 0x10
    bgt lbl_8009789C
    lis r6, jumptable_8020D2BC@ha
    addi r6, r6, jumptable_8020D2BC@l
    lwzx r6, r6, r5
    mtctr r6
    bctr
    lwz r7, 0x28(r3)
    lwz r6, 0x2c(r3)
    cmpw r7, r6
    bge lbl_80097038
    addi r0, r7, 0x1
    lis r6, 0x4330
    stw r0, 0x28(r3)
    lfd f3, lbl_802793C0(r2)
    lwz r7, 0x1c(r1)
    stw r6, 0x320(r1)
    lwz r3, 0x28(r7)
    lwz r0, 0x2c(r7)
    xoris r3, r3, 0x8000
    lfs f4, 0x44(r7)
    stw r3, 0x324(r1)
    xoris r0, r0, 0x8000
    lfs f0, 0x4c(r7)
    lfd f2, 0x320(r1)
    stw r0, 0x32c(r1)
    fsubs f1, f0, f4
    fsubs f2, f2, f3
    stw r6, 0x328(r1)
    lfd f0, 0x328(r1)
    fmuls f1, f2, f1
    stw r6, 0x330(r1)
    fsubs f0, f0, f3
    stw r6, 0x338(r1)
    fdivs f0, f1, f0
    fadds f0, f4, f0
    stfs f0, 0x34(r7)
    lwz r6, 0x1c(r1)
    lwz r3, 0x28(r6)
    lwz r0, 0x2c(r6)
    xoris r3, r3, 0x8000
    lfs f4, 0x48(r6)
    stw r3, 0x334(r1)
    xoris r0, r0, 0x8000
    lfs f0, 0x50(r6)
    lfd f2, 0x330(r1)
    stw r0, 0x33c(r1)
    fsubs f1, f0, f4
    fsubs f2, f2, f3
    lfd f0, 0x338(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fdivs f0, f1, f0
    fadds f0, f4, f0
    stfs f0, 0x38(r6)
    b lbl_8009789C
lbl_80097038:
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x1c(r3)
    b lbl_8009789C
    lwz r7, 0x28(r3)
    lwz r6, 0x2c(r3)
    cmpw r7, r6
    bge lbl_80097118
    addi r6, r7, 0x1
    lis r0, 0x4
    stw r6, 0x28(r3)
    lwz r7, 0x1c(r1)
    lwz r3, 0x28(r7)
    lwz r6, 0x2c(r7)
    mullw r8, r3, r3
    mullw r9, r6, r6
    b lbl_80097080
lbl_80097078:
    srawi r8, r8, 1
    srawi r9, r9, 1
lbl_80097080:
    cmpw r9, r0
    bgt lbl_80097078
    lis r3, 0x4330
    xoris r6, r8, 0x8000
    stw r6, 0x33c(r1)
    xoris r0, r9, 0x8000
    lfs f3, 0x44(r7)
    stw r3, 0x338(r1)
    lfs f0, 0x4c(r7)
    lfd f4, lbl_802793C0(r2)
    lfd f2, 0x338(r1)
    fsubs f1, f0, f3
    stw r0, 0x334(r1)
    fsubs f2, f2, f4
    stw r3, 0x330(r1)
    lfd f0, 0x330(r1)
    fmuls f1, f2, f1
    stw r6, 0x32c(r1)
    fsubs f0, f0, f4
    stw r3, 0x328(r1)
    fdivs f2, f1, f0
    lfd f1, 0x328(r1)
    stw r0, 0x324(r1)
    stw r3, 0x320(r1)
    lfd f0, 0x320(r1)
    fadds f3, f3, f2
    fsubs f2, f1, f4
    fsubs f0, f0, f4
    stfs f3, 0x34(r7)
    lwz r3, 0x1c(r1)
    lfs f3, 0x48(r3)
    lfs f1, 0x50(r3)
    fsubs f1, f1, f3
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    fadds f0, f3, f0
    stfs f0, 0x38(r3)
    b lbl_8009789C
lbl_80097118:
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x1c(r3)
    b lbl_8009789C
    lwz r7, 0x28(r3)
    lwz r6, 0x2c(r3)
    cmpw r7, r6
    bge lbl_800971FC
    addi r6, r7, 0x1
    lis r0, 0x4
    stw r6, 0x28(r3)
    lwz r7, 0x1c(r1)
    lwz r6, 0x2c(r7)
    lwz r3, 0x28(r7)
    mullw r8, r6, r6
    subf r6, r3, r6
    mullw r6, r6, r6
    b lbl_80097164
lbl_8009715C:
    srawi r6, r6, 1
    srawi r8, r8, 1
lbl_80097164:
    cmpw r8, r0
    bgt lbl_8009715C
    lis r3, 0x4330
    xoris r6, r6, 0x8000
    stw r6, 0x33c(r1)
    xoris r0, r8, 0x8000
    lfs f3, 0x4c(r7)
    stw r3, 0x338(r1)
    lfs f0, 0x44(r7)
    lfd f4, lbl_802793C0(r2)
    lfd f2, 0x338(r1)
    fsubs f1, f0, f3
    stw r0, 0x334(r1)
    fsubs f2, f2, f4
    stw r3, 0x330(r1)
    lfd f0, 0x330(r1)
    fmuls f1, f2, f1
    stw r6, 0x32c(r1)
    fsubs f0, f0, f4
    stw r3, 0x328(r1)
    fdivs f2, f1, f0
    lfd f1, 0x328(r1)
    stw r0, 0x324(r1)
    stw r3, 0x320(r1)
    lfd f0, 0x320(r1)
    fadds f3, f3, f2
    fsubs f2, f1, f4
    fsubs f0, f0, f4
    stfs f3, 0x34(r7)
    lwz r3, 0x1c(r1)
    lfs f3, 0x50(r3)
    lfs f1, 0x48(r3)
    fsubs f1, f1, f3
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    fadds f0, f3, f0
    stfs f0, 0x38(r3)
    b lbl_8009789C
lbl_800971FC:
    rlwinm r0, r0, 0, 29, 27
    stw r0, 0x1c(r3)
    b lbl_8009789C
    lfs f1, 0x34(r3)
    lfs f0, 0x5c(r3)
    fadds f0, f1, f0
    stfs f0, 0x34(r3)
    lwz r3, 0x1c(r1)
    lfs f1, 0x38(r3)
    lfs f0, 0x60(r3)
    fadds f0, f1, f0
    stfs f0, 0x38(r3)
    lwz r3, 0x1c(r1)
    lfs f1, 0x34(r3)
    lfs f2, 0x44(r3)
    fcmpo cr0, f1, f2
    cror eq, lt, eq
    bne lbl_80097254
    lfs f0, 0x4c(r3)
    fsubs f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x34(r3)
lbl_80097254:
    lwz r3, 0x1c(r1)
    lfs f1, 0x34(r3)
    lfs f2, 0x4c(r3)
    fcmpo cr0, f1, f2
    ble lbl_80097278
    lfs f0, 0x44(r3)
    fsubs f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x34(r3)
lbl_80097278:
    lwz r3, 0x1c(r1)
    lfs f1, 0x38(r3)
    lfs f2, 0x48(r3)
    fcmpo cr0, f1, f2
    cror eq, lt, eq
    bne lbl_800972A0
    lfs f0, 0x50(r3)
    fsubs f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x38(r3)
lbl_800972A0:
    lwz r3, 0x1c(r1)
    lfs f1, 0x38(r3)
    lfs f2, 0x50(r3)
    fcmpo cr0, f1, f2
    ble lbl_8009789C
    lfs f0, 0x48(r3)
    fsubs f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x38(r3)
    b lbl_8009789C
    lfs f0, 0x34(r3)
    lfs f4, 0x4c(r3)
    lfs f1, 0x30(r3)
    fsubs f5, f0, f4
    lfs f3, 0x38(r3)
    lfs f2, 0x50(r3)
    lfs f0, lbl_802793CC(r2)
    fmadds f1, f5, f1, f4
    fsubs f3, f3, f2
    stfs f1, 0x34(r3)
    lwz r3, 0x1c(r1)
    lfs f2, 0x30(r3)
    lfs f1, 0x50(r3)
    fmadds f1, f3, f2, f1
    stfs f1, 0x38(r3)
    lwz r3, 0x1c(r1)
    lfs f3, 0x4c(r3)
    lfs f1, 0x34(r3)
    lfs f2, 0x50(r3)
    fsubs f3, f3, f1
    lfs f1, 0x38(r3)
    fsubs f1, f2, f1
    fcmpo cr0, f3, f0
    ble lbl_8009732C
    fmr f3, f0
lbl_8009732C:
    lfs f0, lbl_802793D0(r2)
    fcmpo cr0, f3, f0
    bge lbl_8009733C
    fmr f3, f0
lbl_8009733C:
    lfs f0, lbl_802793CC(r2)
    fcmpo cr0, f1, f0
    ble lbl_8009734C
    fmr f1, f0
lbl_8009734C:
    lfs f0, lbl_802793D0(r2)
    fcmpo cr0, f1, f0
    bge lbl_8009735C
    fmr f1, f0
lbl_8009735C:
    lfs f0, 0x34(r3)
    fadds f0, f0, f3
    stfs f0, 0x34(r3)
    lwz r3, 0x1c(r1)
    lfs f0, 0x38(r3)
    fadds f0, f0, f1
    stfs f0, 0x38(r3)
    b lbl_8009789C
    lwz r7, 0x28(r3)
    lwz r6, 0x2c(r3)
    cmpw r7, r6
    bge lbl_80097434
    addi r0, r7, 0x1
    lis r6, 0x4330
    stw r0, 0x28(r3)
    lfd f5, lbl_802793C0(r2)
    lwz r7, 0x1c(r1)
    stw r6, 0x338(r1)
    lwz r3, 0x2c(r7)
    lwz r0, 0x28(r7)
    xoris r3, r3, 0x8000
    lfs f6, lbl_802793D4(r2)
    stw r3, 0x33c(r1)
    xoris r0, r0, 0x8000
    lfs f0, lbl_802793D8(r2)
    lfd f1, 0x338(r1)
    stw r0, 0x334(r1)
    fsubs f3, f1, f5
    lfs f1, 0x54(r7)
    stw r6, 0x330(r1)
    lfs f2, 0x44(r7)
    fdivs f7, f6, f3
    lfd f4, 0x330(r1)
    lfs f3, 0x4c(r7)
    fsubs f4, f4, f5
    fmuls f7, f7, f4
    fsubs f4, f6, f7
    fmuls f6, f7, f7
    fmuls f0, f0, f4
    fmuls f5, f4, f4
    fmuls f4, f0, f7
    fmuls f0, f1, f4
    fmadds f0, f2, f5, f0
    fmadds f0, f3, f6, f0
    stfs f0, 0x34(r7)
    lwz r3, 0x1c(r1)
    lfs f0, 0x58(r3)
    lfs f1, 0x48(r3)
    fmuls f0, f0, f4
    lfs f2, 0x50(r3)
    fmadds f0, f1, f5, f0
    fmadds f0, f2, f6, f0
    stfs f0, 0x38(r3)
    b lbl_8009789C
lbl_80097434:
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x1c(r3)
    b lbl_8009789C
    lwz r7, 0x28(r3)
    lwz r6, 0x2c(r3)
    cmpw r7, r6
    bge lbl_80097558
    addi r6, r7, 0x1
    lis r0, 0x4
    stw r6, 0x28(r3)
    lwz r6, 0x1c(r1)
    lwz r3, 0x28(r6)
    lwz r6, 0x2c(r6)
    mullw r7, r3, r3
    mullw r8, r6, r6
    b lbl_8009747C
lbl_80097474:
    srawi r7, r7, 1
    srawi r8, r8, 1
lbl_8009747C:
    cmpw r8, r0
    bgt lbl_80097474
    lis r3, 0x4330
    xoris r6, r7, 0x8000
    lwz r7, 0x18(r1)
    xoris r0, r8, 0x8000
    stw r6, 0x33c(r1)
    lfs f3, 0x1c(r7)
    stw r3, 0x338(r1)
    lfs f0, 0x28(r7)
    lfd f5, lbl_802793C0(r2)
    lfd f2, 0x338(r1)
    fsubs f1, f0, f3
    stw r0, 0x334(r1)
    fsubs f2, f2, f5
    stw r3, 0x330(r1)
    lfd f0, 0x330(r1)
    fmuls f1, f2, f1
    stw r6, 0x32c(r1)
    fsubs f0, f0, f5
    stw r3, 0x328(r1)
    fdivs f2, f1, f0
    lfd f0, 0x328(r1)
    stw r0, 0x324(r1)
    stw r3, 0x320(r1)
    lfd f1, 0x320(r1)
    stw r6, 0x344(r1)
    fadds f2, f3, f2
    stw r3, 0x340(r1)
    fsubs f4, f0, f5
    lfd f0, 0x340(r1)
    fsubs f1, f1, f5
    stfs f2, 0x4(r7)
    fsubs f2, f0, f5
    lwz r6, 0x18(r1)
    stw r0, 0x34c(r1)
    lfs f6, 0x20(r6)
    lfs f0, 0x2c(r6)
    stw r3, 0x348(r1)
    fsubs f3, f0, f6
    lfd f0, 0x348(r1)
    fmuls f3, f4, f3
    fsubs f0, f0, f5
    fdivs f1, f3, f1
    fadds f1, f6, f1
    stfs f1, 0x8(r6)
    lwz r3, 0x18(r1)
    lfs f3, 0x24(r3)
    lfs f1, 0x30(r3)
    fsubs f1, f1, f3
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    fadds f0, f3, f0
    stfs f0, 0xc(r3)
    b lbl_8009789C
lbl_80097558:
    rlwinm r0, r0, 0, 24, 22
    stw r0, 0x1c(r3)
    b lbl_8009789C
    lwz r7, 0x28(r3)
    lwz r6, 0x2c(r3)
    cmpw r7, r6
    bge lbl_80097684
    addi r0, r7, 0x1
    lis r6, 0x4330
    stw r0, 0x28(r3)
    lfd f3, lbl_802793C0(r2)
    lwz r8, 0x1c(r1)
    lwz r7, 0x18(r1)
    lwz r3, 0x28(r8)
    lwz r0, 0x2c(r8)
    xoris r3, r3, 0x8000
    stw r6, 0x348(r1)
    xoris r0, r0, 0x8000
    lfs f4, 0x1c(r7)
    stw r3, 0x34c(r1)
    lfs f0, 0x28(r7)
    lfd f2, 0x348(r1)
    stw r0, 0x344(r1)
    fsubs f1, f0, f4
    fsubs f2, f2, f3
    stw r6, 0x340(r1)
    lfd f0, 0x340(r1)
    fmuls f1, f2, f1
    stw r6, 0x338(r1)
    fsubs f0, f0, f3
    stw r6, 0x330(r1)
    fdivs f0, f1, f0
    stw r6, 0x328(r1)
    stw r6, 0x320(r1)
    fadds f0, f4, f0
    stfs f0, 0x4(r7)
    lwz r7, 0x1c(r1)
    lwz r6, 0x18(r1)
    lwz r3, 0x28(r7)
    lwz r0, 0x2c(r7)
    xoris r3, r3, 0x8000
    lfs f4, 0x20(r6)
    stw r3, 0x33c(r1)
    xoris r0, r0, 0x8000
    lfs f0, 0x2c(r6)
    lfd f2, 0x338(r1)
    stw r0, 0x334(r1)
    fsubs f1, f0, f4
    fsubs f2, f2, f3
    lfd f0, 0x330(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fdivs f0, f1, f0
    fadds f0, f4, f0
    stfs f0, 0x8(r6)
    lwz r7, 0x1c(r1)
    lwz r6, 0x18(r1)
    lwz r3, 0x28(r7)
    lwz r0, 0x2c(r7)
    xoris r3, r3, 0x8000
    lfs f4, 0x24(r6)
    stw r3, 0x32c(r1)
    xoris r0, r0, 0x8000
    lfs f0, 0x30(r6)
    lfd f2, 0x328(r1)
    stw r0, 0x324(r1)
    fsubs f1, f0, f4
    fsubs f2, f2, f3
    lfd f0, 0x320(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fdivs f0, f1, f0
    fadds f0, f4, f0
    stfs f0, 0xc(r6)
    b lbl_8009789C
lbl_80097684:
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x1c(r3)
    b lbl_8009789C
    lwz r7, 0x28(r3)
    lwz r6, 0x2c(r3)
    cmpw r7, r6
    bge lbl_800977AC
    addi r6, r7, 0x1
    lis r0, 0x4
    stw r6, 0x28(r3)
    lwz r3, 0x1c(r1)
    lwz r6, 0x2c(r3)
    lwz r3, 0x28(r3)
    mullw r8, r6, r6
    subf r6, r3, r6
    mullw r6, r6, r6
    b lbl_800976D0
lbl_800976C8:
    srawi r6, r6, 1
    srawi r8, r8, 1
lbl_800976D0:
    cmpw r8, r0
    bgt lbl_800976C8
    lis r3, 0x4330
    xoris r6, r6, 0x8000
    lwz r7, 0x18(r1)
    xoris r0, r8, 0x8000
    stw r6, 0x34c(r1)
    lfs f3, 0x28(r7)
    stw r3, 0x348(r1)
    lfs f0, 0x1c(r7)
    lfd f5, lbl_802793C0(r2)
    lfd f2, 0x348(r1)
    fsubs f1, f0, f3
    stw r0, 0x344(r1)
    fsubs f2, f2, f5
    stw r3, 0x340(r1)
    lfd f0, 0x340(r1)
    fmuls f1, f2, f1
    stw r6, 0x33c(r1)
    fsubs f0, f0, f5
    stw r3, 0x338(r1)
    fdivs f2, f1, f0
    lfd f0, 0x338(r1)
    stw r0, 0x334(r1)
    stw r3, 0x330(r1)
    lfd f1, 0x330(r1)
    stw r6, 0x32c(r1)
    fadds f2, f3, f2
    stw r3, 0x328(r1)
    fsubs f4, f0, f5
    lfd f0, 0x328(r1)
    fsubs f1, f1, f5
    stfs f2, 0x4(r7)
    fsubs f2, f0, f5
    lwz r6, 0x18(r1)
    stw r0, 0x324(r1)
    lfs f6, 0x2c(r6)
    lfs f0, 0x20(r6)
    stw r3, 0x320(r1)
    fsubs f3, f0, f6
    lfd f0, 0x320(r1)
    fmuls f3, f4, f3
    fsubs f0, f0, f5
    fdivs f1, f3, f1
    fadds f1, f6, f1
    stfs f1, 0x8(r6)
    lwz r3, 0x18(r1)
    lfs f3, 0x30(r3)
    lfs f1, 0x24(r3)
    fsubs f1, f1, f3
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    fadds f0, f3, f0
    stfs f0, 0xc(r3)
    b lbl_8009789C
lbl_800977AC:
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0x1c(r3)
    b lbl_8009789C
    lwz r7, 0x28(r3)
    lwz r6, 0x2c(r3)
    cmpw r7, r6
    bge lbl_80097894
    addi r0, r7, 0x1
    lis r6, 0x4330
    stw r0, 0x28(r3)
    lfd f5, lbl_802793C0(r2)
    lwz r7, 0x1c(r1)
    lwz r8, 0x18(r1)
    lwz r3, 0x2c(r7)
    lwz r0, 0x28(r7)
    xoris r3, r3, 0x8000
    stw r6, 0x348(r1)
    xoris r0, r0, 0x8000
    lfs f6, lbl_802793D4(r2)
    stw r3, 0x34c(r1)
    lfs f0, lbl_802793D8(r2)
    lfd f1, 0x348(r1)
    stw r0, 0x344(r1)
    fsubs f3, f1, f5
    lfs f1, 0x34(r8)
    stw r6, 0x340(r1)
    lfs f2, 0x1c(r8)
    fdivs f7, f6, f3
    lfd f4, 0x340(r1)
    lfs f3, 0x28(r8)
    fsubs f4, f4, f5
    fmuls f7, f7, f4
    fsubs f4, f6, f7
    fmuls f6, f7, f7
    fmuls f0, f0, f4
    fmuls f5, f4, f4
    fmuls f4, f0, f7
    fmuls f0, f1, f4
    fmadds f0, f2, f5, f0
    fmadds f0, f3, f6, f0
    stfs f0, 0x4(r8)
    lwz r3, 0x18(r1)
    lfs f0, 0x38(r3)
    lfs f1, 0x20(r3)
    fmuls f0, f0, f4
    lfs f2, 0x2c(r3)
    fmadds f0, f1, f5, f0
    fmadds f0, f2, f6, f0
    stfs f0, 0x8(r3)
    lwz r3, 0x18(r1)
    lfs f0, 0x3c(r3)
    lfs f1, 0x24(r3)
    fmuls f0, f0, f4
    lfs f2, 0x30(r3)
    fmadds f0, f1, f5, f0
    fmadds f0, f2, f6, f0
    stfs f0, 0xc(r3)
    b lbl_8009789C
lbl_80097894:
    rlwinm r0, r0, 0, 22, 20
    stw r0, 0x1c(r3)
lbl_8009789C:
    addi r4, r4, 0x1
    addi r5, r5, 0x4
    cmpwi r4, 0xb
    blt lbl_80096F44
lbl_800978AC:
    lwz r3, 0x1c(r1)
    lwz r0, 0x20(r3)
    cmplwi r0, 0x0
    beq lbl_800983AC
    li r28, 0x0
    li r21, 0x0
lbl_800978C4:
    lwz r4, 0x1c(r1)
    lwz r0, 0x20(r4)
    srw r0, r0, r28
    clrlwi. r0, r0, 31
    beq lbl_8009839C
    cmplwi r28, 0x14
    bgt lbl_8009839C
    lis r3, jumptable_8020D268@ha
    addi r3, r3, jumptable_8020D268@l
    lwzx r0, r3, r21
    mtctr r0
    bctr
    lwz r3, 0x78(r4)
    lwz r0, 0x80(r4)
    cmpw r3, r0
    bge lbl_8009790C
    addi r0, r3, 0x1
    stw r0, 0x78(r4)
lbl_8009790C:
    lwz r5, 0x1c(r1)
    lwz r6, 0x88(r5)
    lwz r0, 0x90(r5)
    lwz r4, 0x78(r5)
    subf r3, r6, r0
    lwz r0, 0x80(r5)
    mullw r3, r4, r3
    divw r0, r3, r0
    add r0, r6, r0
    stw r0, 0x98(r5)
    lwz r3, 0x1c(r1)
    lwz r0, 0x98(r3)
    stw r0, 0x9c(r3)
    b lbl_8009839C
    lwz r3, 0x78(r4)
    lwz r0, 0x80(r4)
    cmpw r3, r0
    bge lbl_8009795C
    addi r0, r3, 0x1
    stw r0, 0x78(r4)
lbl_8009795C:
    lwz r5, 0x1c(r1)
    lwz r6, 0x88(r5)
    lwz r0, 0x90(r5)
    lwz r4, 0x78(r5)
    subf r3, r6, r0
    lwz r0, 0x80(r5)
    mullw r3, r4, r3
    divw r0, r3, r0
    add r0, r6, r0
    stw r0, 0x98(r5)
    b lbl_8009839C
    lwz r3, 0x7c(r4)
    lwz r0, 0x84(r4)
    cmpw r3, r0
    bge lbl_800979A0
    addi r0, r3, 0x1
    stw r0, 0x7c(r4)
lbl_800979A0:
    lwz r5, 0x1c(r1)
    lwz r6, 0x8c(r5)
    lwz r0, 0x94(r5)
    lwz r4, 0x7c(r5)
    subf r3, r6, r0
    lwz r0, 0x84(r5)
    mullw r3, r4, r3
    divw r0, r3, r0
    add r0, r6, r0
    stw r0, 0x9c(r5)
    b lbl_8009839C
    lwz r3, 0x78(r4)
    lwz r0, 0x80(r4)
    cmpw r3, r0
    bge lbl_800979E4
    addi r0, r3, 0x1
    stw r0, 0x78(r4)
lbl_800979E4:
    lwz r5, 0x1c(r1)
    lwz r6, 0x88(r5)
    lwz r0, 0x90(r5)
    lwz r4, 0x78(r5)
    subf r3, r6, r0
    lwz r0, 0x80(r5)
    mullw r3, r4, r3
    divw r0, r3, r0
    add r0, r6, r0
    stw r0, 0x98(r5)
    lwz r3, 0x1c(r1)
    lwz r0, 0x98(r3)
    stw r0, 0x9c(r3)
    lwz r4, 0x1c(r1)
    lwz r3, 0x78(r4)
    lwz r0, 0x80(r4)
    cmpw r3, r0
    bge lbl_80097A90
    addi r3, r3, 0x1
    lis r0, 0x4
    stw r3, 0x78(r4)
    lwz r4, 0x1c(r1)
    lwz r5, 0x80(r4)
    lwz r3, 0x78(r4)
    mullw r6, r5, r5
    subf r5, r3, r5
    mullw r5, r5, r5
    b lbl_80097A5C
lbl_80097A54:
    srawi r5, r5, 1
    srawi r6, r6, 1
lbl_80097A5C:
    cmpw r6, r0
    bgt lbl_80097A54
    lwz r3, 0x90(r4)
    lwz r0, 0x88(r4)
    subf r0, r3, r0
    mullw r0, r5, r0
    divw r0, r0, r6
    add r0, r3, r0
    stw r0, 0x98(r4)
    lwz r3, 0x1c(r1)
    lwz r0, 0x9c(r3)
    stw r0, 0x98(r3)
    b lbl_8009839C
lbl_80097A90:
    lwz r0, 0x20(r4)
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x20(r4)
    b lbl_8009839C
    lwz r3, 0x78(r4)
    lwz r0, 0x80(r4)
    cmpw r3, r0
    bge lbl_80097AB8
    addi r0, r3, 0x1
    stw r0, 0x78(r4)
lbl_80097AB8:
    lwz r5, 0x1c(r1)
    lwz r6, 0x88(r5)
    lwz r0, 0x90(r5)
    lwz r4, 0x78(r5)
    subf r3, r6, r0
    lwz r0, 0x80(r5)
    mullw r3, r4, r3
    divw r0, r3, r0
    add r0, r6, r0
    stw r0, 0x98(r5)
    lwz r3, 0x1c(r1)
    lwz r0, 0x98(r3)
    stw r0, 0x9c(r3)
    lwz r4, 0x1c(r1)
    lwz r3, 0x78(r4)
    lwz r0, 0x80(r4)
    cmpw r3, r0
    bge lbl_80097B60
    addi r3, r3, 0x1
    lis r0, 0x4
    stw r3, 0x78(r4)
    lwz r4, 0x1c(r1)
    lwz r3, 0x78(r4)
    lwz r5, 0x80(r4)
    mullw r6, r3, r3
    mullw r5, r5, r5
    b lbl_80097B2C
lbl_80097B24:
    srawi r6, r6, 1
    srawi r5, r5, 1
lbl_80097B2C:
    cmpw r5, r0
    bgt lbl_80097B24
    lwz r3, 0x88(r4)
    lwz r0, 0x90(r4)
    subf r0, r3, r0
    mullw r0, r6, r0
    divw r0, r0, r5
    add r0, r3, r0
    stw r0, 0x98(r4)
    lwz r3, 0x1c(r1)
    lwz r0, 0x98(r3)
    stw r0, 0x9c(r3)
    b lbl_8009839C
lbl_80097B60:
    lwz r0, 0x20(r4)
    rlwinm r0, r0, 0, 13, 11
    stw r0, 0x20(r4)
    b lbl_8009839C
    lwz r5, 0x80(r4)
    lwz r3, 0x78(r4)
    srwi r0, r5, 31
    add r0, r0, r5
    srawi r0, r0, 1
    cmpw r3, r0
    bge lbl_80097BC8
    addi r3, r3, 0x1
    stw r3, 0x78(r4)
    lwz r5, 0x1c(r1)
    lwz r6, 0x88(r5)
    lwz r3, 0x90(r5)
    lwz r4, 0x78(r5)
    subf r3, r6, r3
    mullw r3, r4, r3
    divw r0, r3, r0
    add r0, r6, r0
    stw r0, 0x98(r5)
    lwz r3, 0x1c(r1)
    lwz r0, 0x98(r3)
    stw r0, 0x9c(r3)
    b lbl_8009839C
lbl_80097BC8:
    bne lbl_80097BF4
    lwz r5, 0x90(r4)
    lwz r3, 0x88(r4)
    stw r3, 0x90(r4)
    lwz r3, 0x1c(r1)
    stw r5, 0x88(r3)
    lwz r4, 0x1c(r1)
    lwz r3, 0x78(r4)
    addi r3, r3, 0x1
    stw r3, 0x78(r4)
    b lbl_80097C5C
lbl_80097BF4:
    cmpw r3, r5
    bge lbl_80097C08
    addi r3, r3, 0x1
    stw r3, 0x78(r4)
    b lbl_80097C5C
lbl_80097C08:
    lwz r6, 0x90(r4)
    li r5, 0x1
    lwz r3, 0x88(r4)
    stw r3, 0x90(r4)
    lwz r3, 0x1c(r1)
    stw r6, 0x88(r3)
    lwz r3, 0x1c(r1)
    stw r5, 0x78(r3)
    lwz r5, 0x1c(r1)
    lwz r6, 0x88(r5)
    lwz r3, 0x90(r5)
    lwz r4, 0x78(r5)
    subf r3, r6, r3
    mullw r3, r4, r3
    divw r0, r3, r0
    add r0, r6, r0
    stw r0, 0x98(r5)
    lwz r3, 0x1c(r1)
    lwz r0, 0x98(r3)
    stw r0, 0x9c(r3)
    b lbl_8009839C
lbl_80097C5C:
    lwz r6, 0x1c(r1)
    lwz r3, 0x78(r6)
    lwz r7, 0x88(r6)
    lwz r5, 0x90(r6)
    subf r4, r0, r3
    lwz r3, 0x80(r6)
    subf r5, r7, r5
    mullw r4, r5, r4
    subf r0, r0, r3
    divw r0, r4, r0
    add r0, r7, r0
    stw r0, 0x98(r6)
    lwz r3, 0x1c(r1)
    lwz r0, 0x98(r3)
    stw r0, 0x9c(r3)
    b lbl_8009839C
    lwz r5, 0x80(r4)
    lwz r3, 0x78(r4)
    srwi r0, r5, 31
    add r0, r0, r5
    srawi r0, r0, 1
    cmpw r3, r0
    bge lbl_80097CEC
    addi r5, r3, 0x1
    li r3, 0x0
    stw r5, 0x78(r4)
    lwz r6, 0x1c(r1)
    lwz r7, 0x88(r6)
    lwz r4, 0x90(r6)
    lwz r5, 0x78(r6)
    subf r4, r7, r4
    mullw r4, r5, r4
    divw r4, r4, r0
    add r4, r7, r4
    stw r4, 0x98(r6)
    b lbl_80097D7C
lbl_80097CEC:
    bne lbl_80097D1C
    lwz r6, 0x90(r4)
    li r3, 0x1
    lwz r5, 0x88(r4)
    stw r5, 0x90(r4)
    lwz r4, 0x1c(r1)
    stw r6, 0x88(r4)
    lwz r5, 0x1c(r1)
    lwz r4, 0x78(r5)
    addi r4, r4, 0x1
    stw r4, 0x78(r5)
    b lbl_80097D7C
lbl_80097D1C:
    cmpw r3, r5
    bge lbl_80097D34
    addi r5, r3, 0x1
    li r3, 0x1
    stw r5, 0x78(r4)
    b lbl_80097D7C
lbl_80097D34:
    lwz r7, 0x90(r4)
    li r5, 0x1
    lwz r6, 0x88(r4)
    li r3, 0x0
    stw r6, 0x90(r4)
    lwz r4, 0x1c(r1)
    stw r7, 0x88(r4)
    lwz r4, 0x1c(r1)
    stw r5, 0x78(r4)
    lwz r6, 0x1c(r1)
    lwz r7, 0x88(r6)
    lwz r4, 0x90(r6)
    lwz r5, 0x78(r6)
    subf r4, r7, r4
    mullw r4, r5, r4
    divw r4, r4, r0
    add r4, r7, r4
    stw r4, 0x98(r6)
lbl_80097D7C:
    cmpwi r3, 0x0
    beq lbl_80097DB4
    lwz r6, 0x1c(r1)
    lwz r3, 0x78(r6)
    lwz r7, 0x88(r6)
    lwz r5, 0x90(r6)
    subf r4, r0, r3
    lwz r3, 0x80(r6)
    subf r5, r7, r5
    mullw r4, r5, r4
    subf r0, r0, r3
    divw r0, r4, r0
    add r0, r7, r0
    stw r0, 0x98(r6)
lbl_80097DB4:
    lwz r6, 0x1c(r1)
    lwz r4, 0x84(r6)
    lwz r3, 0x7c(r6)
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r0, r0, 1
    cmpw r3, r0
    bge lbl_80097E08
    addi r4, r3, 0x1
    li r3, 0x0
    stw r4, 0x7c(r6)
    lwz r6, 0x1c(r1)
    lwz r7, 0x8c(r6)
    lwz r4, 0x94(r6)
    lwz r5, 0x7c(r6)
    subf r4, r7, r4
    mullw r4, r5, r4
    divw r4, r4, r0
    add r4, r7, r4
    stw r4, 0x9c(r6)
    b lbl_80097E98
lbl_80097E08:
    bne lbl_80097E38
    lwz r5, 0x94(r6)
    li r3, 0x1
    lwz r4, 0x8c(r6)
    stw r4, 0x94(r6)
    lwz r4, 0x1c(r1)
    stw r5, 0x8c(r4)
    lwz r5, 0x1c(r1)
    lwz r4, 0x7c(r5)
    addi r4, r4, 0x1
    stw r4, 0x7c(r5)
    b lbl_80097E98
lbl_80097E38:
    cmpw r3, r4
    bge lbl_80097E50
    addi r4, r3, 0x1
    li r3, 0x1
    stw r4, 0x7c(r6)
    b lbl_80097E98
lbl_80097E50:
    lwz r7, 0x94(r6)
    li r5, 0x1
    lwz r4, 0x8c(r6)
    li r3, 0x0
    stw r4, 0x94(r6)
    lwz r4, 0x1c(r1)
    stw r7, 0x8c(r4)
    lwz r4, 0x1c(r1)
    stw r5, 0x7c(r4)
    lwz r6, 0x1c(r1)
    lwz r7, 0x8c(r6)
    lwz r4, 0x94(r6)
    lwz r5, 0x7c(r6)
    subf r4, r7, r4
    mullw r4, r5, r4
    divw r4, r4, r0
    add r4, r7, r4
    stw r4, 0x9c(r6)
lbl_80097E98:
    cmpwi r3, 0x0
    beq lbl_8009839C
    lwz r6, 0x1c(r1)
    lwz r3, 0x7c(r6)
    lwz r7, 0x8c(r6)
    lwz r5, 0x94(r6)
    subf r4, r0, r3
    lwz r3, 0x84(r6)
    subf r5, r7, r5
    mullw r4, r5, r4
    subf r0, r0, r3
    divw r0, r4, r0
    add r0, r7, r0
    stw r0, 0x9c(r6)
    b lbl_8009839C
    lfs f2, 0x68(r4)
    lfs f0, lbl_802793A4(r2)
    fcmpu cr0, f2, f0
    beq lbl_8009839C
    lfs f0, 0x64(r4)
    lfs f1, lbl_802793A8(r2)
    fadds f2, f0, f2
    lfs f0, lbl_802793AC(r2)
    stfs f2, 0x64(r4)
    lwz r3, 0x1c(r1)
    lfs f2, 0x64(r3)
    b lbl_80097F08
lbl_80097F04:
    fadds f2, f2, f1
lbl_80097F08:
    fcmpo cr0, f2, f0
    blt lbl_80097F04
    lfs f0, lbl_802793A8(r2)
    b lbl_80097F1C
lbl_80097F18:
    fsubs f2, f2, f0
lbl_80097F1C:
    fcmpo cr0, f2, f0
    bgt lbl_80097F18
    stfs f2, 0x64(r3)
    b lbl_8009839C
    lwz r0, 0x14(r4)
    cmpwi r0, 0x6
    beq lbl_80097F68
    bge lbl_80097F70
    cmpwi r0, 0x0
    beq lbl_80097F48
    b lbl_80097F70
lbl_80097F48:
    lwz r5, 0x14(r30)
    mr r3, r30
    lwz r0, 0xa0(r4)
    lwz r6, 0x5c(r5)
    lwz r5, 0xec(r4)
    add r4, r6, r0
    bl fn_8009A420
    b lbl_8009839C
lbl_80097F68:
    mr r3, r4
    bl fn_8009E2A0
lbl_80097F70:
    addi r3, r1, 0x1c
    addi r4, r1, 0x18
    bl fn_800D8D50
    b lbl_8009839C
    lfs f1, 0xd4(r4)
    lfs f0, 0xdc(r4)
    lfs f2, lbl_802793C8(r2)
    fadds f0, f1, f0
    stfs f0, 0xd4(r4)
    lwz r3, 0x1c(r1)
    lfs f1, 0xd8(r3)
    lfs f0, 0xe0(r3)
    fadds f0, f1, f0
    stfs f0, 0xd8(r3)
    lwz r5, 0x1c(r1)
    lwz r4, lbl_8027703C(r13)
    lfs f0, 0xd4(r5)
    lfs f1, 0xcc(r5)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x348(r1)
    lwz r3, 0x34c(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0xc4(r5)
    lwz r5, 0x1c(r1)
    lwz r4, lbl_8027703C(r13)
    lfs f0, 0xd8(r5)
    lfs f1, 0xd0(r5)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x340(r1)
    lwz r3, 0x344(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0xc8(r5)
    lwz r3, 0x1c(r1)
    lfs f1, 0xcc(r3)
    lfs f0, 0xe4(r3)
    fmuls f0, f1, f0
    stfs f0, 0xcc(r3)
    lwz r3, 0x1c(r1)
    lfs f1, 0xd0(r3)
    lfs f0, 0xe8(r3)
    fmuls f0, f1, f0
    stfs f0, 0xd0(r3)
    b lbl_8009839C
    lfs f1, 0xd4(r4)
    lfs f0, 0xdc(r4)
    lfs f2, lbl_802793C8(r2)
    fadds f0, f1, f0
    stfs f0, 0xd4(r4)
    lwz r3, 0x1c(r1)
    lfs f1, 0xd8(r3)
    lfs f0, 0xe0(r3)
    fadds f0, f1, f0
    stfs f0, 0xd8(r3)
    lwz r5, 0x1c(r1)
    lwz r4, lbl_8027703C(r13)
    lfs f0, 0xd4(r5)
    lfs f1, 0xcc(r5)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x348(r1)
    lwz r3, 0x34c(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0xc4(r5)
    lwz r5, 0x1c(r1)
    lwz r4, lbl_8027703C(r13)
    lfs f0, 0xd8(r5)
    lfs f1, 0xd0(r5)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x340(r1)
    lwz r3, 0x344(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0xc8(r5)
    lwz r3, 0x1c(r1)
    lfs f1, 0xcc(r3)
    lfs f0, 0xe4(r3)
    fmuls f0, f1, f0
    stfs f0, 0xcc(r3)
    lwz r3, 0x1c(r1)
    lfs f1, 0xd0(r3)
    lfs f0, 0xe8(r3)
    fmuls f0, f1, f0
    stfs f0, 0xd0(r3)
    b lbl_8009839C
    lfs f2, 0xd4(r4)
    lfs f0, 0xdc(r4)
    lfs f1, lbl_802793C8(r2)
    fadds f0, f2, f0
    stfs f0, 0xd4(r4)
    lwz r5, 0x1c(r1)
    lwz r4, lbl_8027703C(r13)
    lfs f0, 0xd4(r5)
    lfs f2, 0xcc(r5)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x348(r1)
    lwz r3, 0x34c(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f2, f0
    stfs f0, 0xc4(r5)
    lwz r3, 0x1c(r1)
    lfs f1, 0xcc(r3)
    lfs f0, 0xe4(r3)
    fmuls f0, f1, f0
    stfs f0, 0xcc(r3)
    b lbl_8009839C
    lwz r3, 0x70(r4)
    lwz r0, 0x74(r4)
    cmpw r3, r0
    bge lbl_8009839C
    addi r0, r3, 0x1
    lis r3, 0x4330
    stw r0, 0x70(r4)
    lfd f5, lbl_802793C0(r2)
    lwz r5, 0x1c(r1)
    stw r3, 0x348(r1)
    lwz r4, 0x70(r5)
    lwz r0, 0x74(r5)
    xoris r4, r4, 0x8000
    lfs f6, 0x68(r5)
    stw r4, 0x34c(r1)
    xoris r0, r0, 0x8000
    lfs f0, 0x6c(r5)
    lfd f1, 0x348(r1)
    stw r0, 0x344(r1)
    fsubs f3, f0, f6
    fsubs f4, f1, f5
    lfs f1, lbl_802793A8(r2)
    stw r3, 0x340(r1)
    lfs f0, lbl_802793AC(r2)
    lfd f2, 0x340(r1)
    fmuls f3, f4, f3
    fsubs f2, f2, f5
    fdivs f2, f3, f2
    fadds f2, f6, f2
    stfs f2, 0x64(r5)
    lwz r3, 0x1c(r1)
    lfs f2, 0x64(r3)
    b lbl_800981E0
lbl_800981DC:
    fadds f2, f2, f1
lbl_800981E0:
    fcmpo cr0, f2, f0
    blt lbl_800981DC
    lfs f0, lbl_802793A8(r2)
    b lbl_800981F4
lbl_800981F0:
    fsubs f2, f2, f0
lbl_800981F4:
    fcmpo cr0, f2, f0
    bgt lbl_800981F0
    stfs f2, 0x64(r3)
    b lbl_8009839C
    lwz r3, 0x70(r4)
    lwz r0, 0x74(r4)
    cmpw r3, r0
    bge lbl_8009839C
    addi r3, r3, 0x1
    lis r0, 0x4
    stw r3, 0x70(r4)
    lwz r4, 0x1c(r1)
    lwz r3, 0x70(r4)
    lwz r5, 0x74(r4)
    mullw r6, r3, r3
    mullw r5, r5, r5
    b lbl_80098240
lbl_80098238:
    srawi r6, r6, 1
    srawi r5, r5, 1
lbl_80098240:
    cmpw r5, r0
    bgt lbl_80098238
    lis r3, 0x4330
    xoris r0, r6, 0x8000
    stw r0, 0x34c(r1)
    xoris r0, r5, 0x8000
    lfs f6, 0x68(r4)
    stw r3, 0x348(r1)
    lfs f0, 0x6c(r4)
    lfd f5, lbl_802793C0(r2)
    lfd f1, 0x348(r1)
    fsubs f3, f0, f6
    stw r0, 0x344(r1)
    fsubs f4, f1, f5
    lfs f1, lbl_802793A8(r2)
    stw r3, 0x340(r1)
    lfs f0, lbl_802793AC(r2)
    lfd f2, 0x340(r1)
    fmuls f3, f4, f3
    fsubs f2, f2, f5
    fdivs f2, f3, f2
    fadds f2, f6, f2
    stfs f2, 0x64(r4)
    lwz r3, 0x1c(r1)
    lfs f2, 0x64(r3)
    b lbl_800982AC
lbl_800982A8:
    fadds f2, f2, f1
lbl_800982AC:
    fcmpo cr0, f2, f0
    blt lbl_800982A8
    lfs f0, lbl_802793A8(r2)
    b lbl_800982C0
lbl_800982BC:
    fsubs f2, f2, f0
lbl_800982C0:
    fcmpo cr0, f2, f0
    bgt lbl_800982BC
    stfs f2, 0x64(r3)
    b lbl_8009839C
    lwz r3, 0x70(r4)
    lwz r0, 0x74(r4)
    cmpw r3, r0
    bge lbl_8009839C
    addi r3, r3, 0x1
    lis r0, 0x4
    stw r3, 0x70(r4)
    lwz r4, 0x1c(r1)
    lwz r5, 0x74(r4)
    lwz r3, 0x70(r4)
    mullw r6, r5, r5
    subf r5, r3, r5
    mullw r5, r5, r5
    b lbl_80098310
lbl_80098308:
    srawi r5, r5, 1
    srawi r6, r6, 1
lbl_80098310:
    cmpw r6, r0
    bgt lbl_80098308
    lis r3, 0x4330
    xoris r0, r5, 0x8000
    stw r0, 0x34c(r1)
    xoris r0, r6, 0x8000
    lfs f6, 0x6c(r4)
    stw r3, 0x348(r1)
    lfs f0, 0x68(r4)
    lfd f5, lbl_802793C0(r2)
    lfd f1, 0x348(r1)
    fsubs f3, f0, f6
    stw r0, 0x344(r1)
    fsubs f4, f1, f5
    lfs f1, lbl_802793A8(r2)
    stw r3, 0x340(r1)
    lfs f0, lbl_802793AC(r2)
    lfd f2, 0x340(r1)
    fmuls f3, f4, f3
    fsubs f2, f2, f5
    fdivs f2, f3, f2
    fadds f2, f6, f2
    stfs f2, 0x64(r4)
    lwz r3, 0x1c(r1)
    lfs f2, 0x64(r3)
    b lbl_8009837C
lbl_80098378:
    fadds f2, f2, f1
lbl_8009837C:
    fcmpo cr0, f2, f0
    blt lbl_80098378
    lfs f0, lbl_802793A8(r2)
    b lbl_80098390
lbl_8009838C:
    fsubs f2, f2, f0
lbl_80098390:
    fcmpo cr0, f2, f0
    bgt lbl_8009838C
    stfs f2, 0x64(r3)
lbl_8009839C:
    addi r28, r28, 0x1
    addi r21, r21, 0x4
    cmpwi r28, 0x15
    blt lbl_800978C4
lbl_800983AC:
    lwz r5, 0x1c(r1)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800990C8
    lwz r4, 0x4(r26)
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_800983D8
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_800990C8
lbl_800983D8:
    rlwinm. r0, r4, 0, 29, 29
    bne lbl_800983F0
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_800990C8
lbl_800983F0:
    lwz r0, 0x18(r5)
    cmpwi r0, -0x1
    beq lbl_800984A4
    mulli r3, r0, 0xf4
    lwz r4, lbl_80277198(r13)
    lfs f1, 0x34(r5)
    lwz r4, 0x8(r4)
    addi r0, r3, 0x3c
    lfsx f0, r4, r0
    fadds f0, f1, f0
    stfs f0, 0x3c(r5)
    lwz r5, 0x1c(r1)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x18(r5)
    lwz r4, 0x8(r3)
    mulli r3, r0, 0xf4
    lfs f1, 0x38(r5)
    addi r0, r3, 0x40
    lfsx f0, r4, r0
    fadds f0, f1, f0
    stfs f0, 0x40(r5)
    lwz r4, 0x1c(r1)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x18(r4)
    lwz r3, 0x8(r3)
    mulli r0, r0, 0xf4
    add r3, r3, r0
    lwz r0, 0x20(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800984B8
    lfs f1, 0x3c(r4)
    lfs f0, 0xc4(r3)
    fadds f0, f1, f0
    stfs f0, 0x3c(r4)
    lwz r5, 0x1c(r1)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x18(r5)
    lwz r4, 0x8(r3)
    mulli r3, r0, 0xf4
    lfs f1, 0x40(r5)
    addi r0, r3, 0xc8
    lfsx f0, r4, r0
    fadds f0, f1, f0
    stfs f0, 0x40(r5)
    b lbl_800984B8
lbl_800984A4:
    lfs f0, 0x34(r5)
    stfs f0, 0x3c(r5)
    lwz r3, 0x1c(r1)
    lfs f0, 0x38(r3)
    stfs f0, 0x40(r3)
lbl_800984B8:
    lwz r3, 0x1c(r1)
    lwz r0, 0x4(r3)
    cmpwi r0, -0x1
    bne lbl_800984D4
    lwz r0, 0x20(r3)
    andi. r0, r0, 0x8e0
    beq lbl_80098D04
lbl_800984D4:
    lwz r4, 0x20(r3)
    lfs f29, lbl_802793A4(r2)
    rlwinm. r0, r4, 0, 23, 23
    beq lbl_8009850C
    lfs f1, 0x3c(r3)
    lfs f0, 0xc4(r3)
    fadds f0, f1, f0
    stfs f0, 0x3c(r3)
    lwz r3, 0x1c(r1)
    lfs f1, 0x40(r3)
    lfs f0, 0xc8(r3)
    fadds f0, f1, f0
    stfs f0, 0x40(r3)
    b lbl_8009852C
lbl_8009850C:
    rlwinm. r0, r4, 0, 22, 22
    beq lbl_80098520
    lfs f31, 0xc4(r3)
    lfs f30, 0xc8(r3)
    b lbl_8009852C
lbl_80098520:
    rlwinm. r0, r4, 0, 21, 21
    beq lbl_8009852C
    lfs f29, 0xc4(r3)
lbl_8009852C:
    lwz r5, 0x1c(r1)
    lwz r0, 0x20(r5)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8009858C
    lwz r4, 0x98(r5)
    lis r3, 0x4330
    lwz r0, 0x9c(r5)
    xoris r4, r4, 0x8000
    stw r3, 0x348(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_802793C0(r2)
    stw r4, 0x34c(r1)
    lfs f1, lbl_802793A0(r2)
    lfd f0, 0x348(r1)
    stw r0, 0x344(r1)
    fsubs f2, f0, f3
    stw r3, 0x340(r1)
    lfd f0, 0x340(r1)
    fadds f2, f2, f31
    fsubs f0, f0, f3
    fdivs f31, f2, f1
    fadds f0, f0, f30
    fdivs f30, f0, f1
    b lbl_800985D0
lbl_8009858C:
    lwz r4, 0x98(r5)
    lis r3, 0x4330
    lwz r0, 0x9c(r5)
    xoris r4, r4, 0x8000
    stw r3, 0x348(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_802793C0(r2)
    stw r4, 0x34c(r1)
    lfs f1, lbl_802793A0(r2)
    lfd f0, 0x348(r1)
    stw r0, 0x344(r1)
    fsubs f2, f0, f3
    stw r3, 0x340(r1)
    lfd f0, 0x340(r1)
    fdivs f31, f2, f1
    fsubs f0, f0, f3
    fdivs f30, f0, f1
lbl_800985D0:
    lwz r3, 0x18(r5)
    cmpwi r3, -0x1
    beq lbl_80098604
    lwz r0, 0x1c(r5)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_80098604
    mulli r3, r3, 0xf4
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    addi r0, r3, 0x64
    lfsx f0, r4, r0
    fadds f0, f29, f0
    stfs f0, 0x64(r5)
lbl_80098604:
    lwz r10, 0x1c(r1)
    lwz r0, 0x20(r10)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80098B84
    lwz r0, 0x14(r10)
    cmplwi r0, 0x30
    bgt lbl_80098B70
    lis r3, jumptable_8020D1A4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020D1A4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lfs f0, lbl_802793DC(r2)
    li r0, 0x0
    stw r0, 0x8(r1)
    mr r3, r30
    fmuls f1, f0, f31
    addi r8, r10, 0xc0
    fmuls f0, f0, f30
    lfs f3, 0x3c(r10)
    lfs f2, 0x40(r10)
    fctiwz f3, f3
    fctiwz f2, f2
    lwz r4, 0x14(r30)
    fctiwz f1, f1
    lwz r0, 0xa0(r10)
    fctiwz f0, f0
    stfd f3, 0x348(r1)
    lwz r5, 0x5c(r4)
    stfd f2, 0x340(r1)
    lwz r4, 0x34c(r1)
    add r9, r5, r0
    stfd f1, 0x338(r1)
    lwz r5, 0x344(r1)
    stfd f0, 0x330(r1)
    lwz r6, 0x33c(r1)
    lwz r7, 0x334(r1)
    lwz r10, 0xec(r10)
    bl print_shift_jis
    b lbl_80098B84
    lfs f1, 0x3c(r10)
    lfs f0, 0x40(r10)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x348(r1)
    stfd f0, 0x340(r1)
    lwz r3, 0x34c(r1)
    lwz r4, 0x344(r1)
    bl fn_800CC4F4
    lfs f1, lbl_802793E0(r2)
    lfs f0, lbl_802793E4(r2)
    fmuls f1, f1, f31
    fmuls f0, f0, f30
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x338(r1)
    stfd f0, 0x330(r1)
    lwz r3, 0x33c(r1)
    lwz r4, 0x334(r1)
    bl fn_800CC4F4
    b lbl_80098B84
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_80099110
    b lbl_80098B84
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009F24C
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009F178
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009F0A4
    b lbl_800990C8
    mr r3, r10
    bl fn_8009E29C
    b lbl_80098B84
    lwz r3, 0x221c(r27)
    cmplwi r3, 0x0
    beq lbl_80098B84
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 8, 8
    bne lbl_800990C8
    b lbl_80098B84
    lfs f0, lbl_802793E8(r2)
    la r8, lbl_802793EC(r2)
    lfs f3, 0x3c(r10)
    fmuls f1, f0, f31
    lfs f2, 0x40(r10)
    fmuls f0, f0, f30
    lwz r3, lbl_80277198(r13)
    fctiwz f3, f3
    lwz r0, 0xec(r10)
    fctiwz f2, f2
    lwz r9, 0x0(r3)
    fctiwz f1, f1
    stfd f3, 0x348(r1)
    fctiwz f0, f0
    slwi r0, r0, 2
    stfd f2, 0x340(r1)
    lwz r3, 0x34c(r1)
    stfd f1, 0x338(r1)
    lwz r4, 0x344(r1)
    stfd f0, 0x330(r1)
    lwz r5, 0x33c(r1)
    lwz r6, 0x334(r1)
    lwz r7, 0xc0(r10)
    lwzx r9, r9, r0
    crclr 6
    bl print_text_to_screen
    b lbl_80098B84
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl print_score_attack_score
    b lbl_80098B84
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009DD34
    b lbl_80098B84
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009EFE4
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009EF24
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    mr r4, r31
    bl fn_8009EB94
    b lbl_800990C8
    fmr f1, f31
    mr r3, r10
    fmr f2, f30
    mr r4, r30
    fmr f3, f29
    bl fn_8009EE08
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009DC7C
    b lbl_80098B84
    fmr f1, f31
    mr r3, r10
    fmr f2, f30
    mr r4, r30
    fmr f3, f29
    bl fn_8009ECEC
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_800DA1B4
    b lbl_80098B84
    mr r3, r10
    bl fn_8009DB6C
    b lbl_80098B84
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl print_shop_text
    b lbl_80098B84
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_800D8904
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009CFB8
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl print_save_data_stats
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009C490
    b lbl_80098B84
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009C328
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009BF84
    b lbl_80098B84
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_8009BB8C
    b lbl_80098B84
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_800D874C
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_800D868C
    b lbl_800990C8
    lfs f0, 0x64(r10)
    mr r3, r10
    lwz r4, lbl_80277198(r13)
    fadds f1, f0, f29
    lwz r4, 0x8(r4)
    bl fn_800E1878
    b lbl_800990C8
    lfs f0, 0x64(r10)
    mr r3, r10
    lwz r4, lbl_80277198(r13)
    fadds f1, f0, f29
    lwz r4, 0x8(r4)
    bl fn_800E15E8
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    lwz r4, lbl_80277198(r13)
    fmr f2, f30
    fadds f3, f0, f29
    mr r3, r10
    lwz r4, 0x8(r4)
    bl fn_800D8818
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_800D7380
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_800D7138
    b lbl_800990C8
    lfs f0, 0x64(r10)
    fmr f1, f31
    fmr f2, f30
    mr r3, r10
    fadds f3, f0, f29
    bl fn_800D6A94
    b lbl_800990C8
    mr r3, r10
    bl fn_8015EB18
    b lbl_800990C8
    mr r3, r10
    bl fn_8015EABC
    b lbl_800990C8
    mr r3, r10
    bl fn_8015AE80
    b lbl_800990C8
    mr r3, r10
    bl fn_8015A574
    b lbl_800990C8
    mr r3, r10
    bl fn_8015BBCC
    b lbl_800990C8
    mr r3, r10
    bl fn_80159B90
    b lbl_800990C8
    mr r3, r10
    bl fn_8015A314
    b lbl_800990C8
    mr r3, r10
    bl css_update_values
    b lbl_800990C8
    mr r3, r10
    bl fn_80159D70
    b lbl_800990C8
    addi r3, r1, 0x1c
    bl fn_80158710
    b lbl_800990C8
    mr r3, r10
    bl fn_80159FAC
    b lbl_800990C8
    mr r3, r10
    bl fn_801583E8
    b lbl_800990C8
    mr r3, r10
    bl fn_80158348
    b lbl_800990C8
lbl_80098B70:
    addi r3, r1, 0x1c
    addi r4, r1, 0x18
    bl fn_800D8B98
    cmpwi r3, 0x0
    bne lbl_800990C8
lbl_80098B84:
    lwz r5, 0x1c(r1)
    lwz r3, 0x20(r5)
    andi. r0, r3, 0x8c0
    beq lbl_80098D04
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_80098C10
    lwz r3, 0x14(r30)
    addi r4, r1, 0x220
    lwz r0, 0xa0(r5)
    lwz r3, 0x5c(r3)
    add r3, r3, r0
    bl fn_80090D70
    lfs f0, lbl_802793F0(r2)
    addi r8, r1, 0x220
    lwz r3, 0x1c(r1)
    fmuls f1, f0, f31
    fmuls f0, f0, f30
    lfs f3, 0x3c(r3)
    lfs f2, 0x40(r3)
    fctiwz f3, f3
    lwz r7, 0xc0(r3)
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f3, 0x348(r1)
    stfd f2, 0x340(r1)
    lwz r3, 0x34c(r1)
    stfd f1, 0x338(r1)
    lwz r4, 0x344(r1)
    stfd f0, 0x330(r1)
    lwz r5, 0x33c(r1)
    lwz r6, 0x334(r1)
    crclr 6
    bl print_text_to_screen
    b lbl_80098D04
lbl_80098C10:
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_80098C8C
    lwz r3, 0x14(r30)
    addi r4, r1, 0x120
    lwz r0, 0xa0(r5)
    lwz r3, 0x5c(r3)
    add r3, r3, r0
    bl fn_80090D70
    lfs f0, lbl_802793F0(r2)
    addi r8, r1, 0x120
    lwz r3, 0x1c(r1)
    fmuls f1, f0, f31
    fmuls f0, f0, f30
    lfs f3, 0x3c(r3)
    lfs f2, 0x40(r3)
    fctiwz f3, f3
    lwz r7, 0xc0(r3)
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f3, 0x348(r1)
    stfd f2, 0x340(r1)
    lwz r3, 0x34c(r1)
    stfd f1, 0x338(r1)
    lwz r4, 0x344(r1)
    stfd f0, 0x330(r1)
    lwz r5, 0x33c(r1)
    lwz r6, 0x334(r1)
    crclr 6
    bl print_text_to_screen
    b lbl_80098D04
lbl_80098C8C:
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80098D04
    lwz r3, 0x14(r30)
    addi r4, r1, 0x20
    lwz r0, 0xa0(r5)
    lwz r3, 0x5c(r3)
    add r3, r3, r0
    bl fn_80090D70
    lfs f0, lbl_802793F0(r2)
    addi r8, r1, 0x20
    lwz r3, 0x1c(r1)
    fmuls f1, f0, f31
    fmuls f0, f0, f30
    lfs f3, 0x3c(r3)
    lfs f2, 0x40(r3)
    fctiwz f3, f3
    lwz r7, 0xc0(r3)
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f3, 0x348(r1)
    stfd f2, 0x340(r1)
    lwz r3, 0x34c(r1)
    stfd f1, 0x338(r1)
    lwz r4, 0x344(r1)
    stfd f0, 0x330(r1)
    lwz r5, 0x33c(r1)
    lwz r6, 0x334(r1)
    crclr 6
    bl fn_800430AC
lbl_80098D04:
    lwz r3, 0x1c(r1)
    lwz r0, 0x4(r3)
    cmpwi r0, -0x1
    beq lbl_800990C8
    srwi r23, r0, 24
    extrwi r21, r0, 8, 8
    mr r3, r23
    clrlwi r22, r0, 16
    bl get_texture_by_id
    lwz r4, 0x1c(r1)
    slwi r5, r21, 2
    addi r0, r5, 0x4
    lwz r7, 0x10(r4)
    lwzx r5, r3, r0
    lwz r3, 0x8(r4)
    rlwinm. r0, r7, 0, 28, 28
    lwz r6, 0xc(r5)
    srawi r0, r3, 31
    lwz r5, 0x10(r5)
    xor r4, r0, r3
    extsh r28, r6
    extsh r29, r5
    subf r4, r0, r4
    beq lbl_80098D70
    mr r3, r23
    bl init_tpl3
    b lbl_80098D8C
lbl_80098D70:
    rlwinm. r0, r7, 0, 29, 29
    beq lbl_80098D84
    mr r3, r23
    bl init_tpl
    b lbl_80098D8C
lbl_80098D84:
    mr r3, r23
    bl init_tpl2
lbl_80098D8C:
    lwz r4, 0x1c(r1)
    li r3, 0x4000
    lwz r5, 0xc(r4)
    lwz r4, 0x8(r4)
    rlwinm. r0, r5, 0, 21, 21
    srawi r0, r4, 31
    and r3, r3, r0
    beq lbl_80098DB0
    ori r3, r3, 0x8000
lbl_80098DB0:
    rlwinm r0, r5, 0, 22, 23
    cmpwi r0, 0x200
    beq lbl_80098DE4
    bge lbl_80098DCC
    cmpwi r0, 0x100
    beq lbl_80098DD8
    b lbl_80098DFC
lbl_80098DCC:
    cmpwi r0, 0x300
    beq lbl_80098DF0
    b lbl_80098DFC
lbl_80098DD8:
    ori r3, r3, 0x26
    bl fn_80084C0C
    b lbl_80098E00
lbl_80098DE4:
    ori r3, r3, 0x46
    bl fn_80084C0C
    b lbl_80098E00
lbl_80098DF0:
    ori r3, r3, 0x36
    bl fn_80084C0C
    b lbl_80098E00
lbl_80098DFC:
    bl fn_80084C0C
lbl_80098E00:
    lwz r5, 0x1c(r1)
    mr r3, r21
    clrlwi r4, r22, 24
    lwz r0, 0xc(r5)
    clrlwi r5, r0, 24
    bl fn_80084C84
    lwz r3, 0x1c(r1)
    lfs f1, 0x3c(r3)
    lfs f0, 0x40(r3)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x348(r1)
    stfd f0, 0x340(r1)
    lwz r3, 0x34c(r1)
    lwz r4, 0x344(r1)
    bl fn_80084BB4
    fcmpu cr0, f31, f30
    bne lbl_80098ED4
    lwz r3, 0x1c(r1)
    lwz r0, 0x10(r3)
    clrlwi r0, r0, 30
    cmpwi r0, 0x2
    beq lbl_80098EA0
    bge lbl_80098E70
    cmpwi r0, 0x0
    beq lbl_80098E7C
    bge lbl_80098E8C
    b lbl_80098EC8
lbl_80098E70:
    cmpwi r0, 0x4
    bge lbl_80098EC8
    b lbl_80098EB4
lbl_80098E7C:
    mr r3, r28
    mr r4, r29
    bl set_tex_stretch
    b lbl_80098EC8
lbl_80098E8C:
    neg r0, r28
    mr r4, r29
    extsh r3, r0
    bl set_tex_stretch
    b lbl_80098EC8
lbl_80098EA0:
    neg r0, r29
    mr r3, r28
    extsh r4, r0
    bl set_tex_stretch
    b lbl_80098EC8
lbl_80098EB4:
    neg r3, r28
    neg r0, r29
    extsh r3, r3
    extsh r4, r0
    bl set_tex_stretch
lbl_80098EC8:
    fmr f1, f31
    bl fn_80084AB0
    b lbl_80099074
lbl_80098ED4:
    lwz r3, 0x1c(r1)
    lwz r0, 0x10(r3)
    clrlwi r0, r0, 30
    cmpwi r0, 0x2
    beq lbl_80098FBC
    bge lbl_80098EFC
    cmpwi r0, 0x0
    beq lbl_80098F08
    bge lbl_80098F60
    b lbl_80099074
lbl_80098EFC:
    cmpwi r0, 0x4
    bge lbl_80099074
    b lbl_80099018
lbl_80098F08:
    lis r3, 0x4330
    xoris r4, r28, 0x8000
    xoris r0, r29, 0x8000
    stw r4, 0x34c(r1)
    lfd f2, lbl_802793C0(r2)
    stw r3, 0x348(r1)
    lfd f0, 0x348(r1)
    stw r0, 0x33c(r1)
    fsubs f1, f0, f2
    stw r3, 0x338(r1)
    lfd f0, 0x338(r1)
    fmuls f1, f1, f31
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f30
    stfd f1, 0x340(r1)
    fctiwz f0, f0
    lwz r3, 0x344(r1)
    stfd f0, 0x330(r1)
    lwz r4, 0x334(r1)
    bl set_tex_stretch
    b lbl_80099074
lbl_80098F60:
    neg r0, r28
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    xoris r0, r29, 0x8000
    stw r4, 0x34c(r1)
    lfd f2, lbl_802793C0(r2)
    stw r3, 0x348(r1)
    lfd f0, 0x348(r1)
    stw r0, 0x33c(r1)
    fsubs f1, f0, f2
    stw r3, 0x338(r1)
    lfd f0, 0x338(r1)
    fmuls f1, f1, f31
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f30
    stfd f1, 0x340(r1)
    fctiwz f0, f0
    lwz r3, 0x344(r1)
    stfd f0, 0x330(r1)
    lwz r4, 0x334(r1)
    bl set_tex_stretch
    b lbl_80099074
lbl_80098FBC:
    neg r0, r29
    lis r3, 0x4330
    xoris r4, r28, 0x8000
    stw r3, 0x348(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_802793C0(r2)
    stw r4, 0x34c(r1)
    lfd f0, 0x348(r1)
    stw r0, 0x33c(r1)
    fsubs f1, f0, f2
    stw r3, 0x338(r1)
    lfd f0, 0x338(r1)
    fmuls f1, f1, f31
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f30
    stfd f1, 0x340(r1)
    fctiwz f0, f0
    lwz r3, 0x344(r1)
    stfd f0, 0x330(r1)
    lwz r4, 0x334(r1)
    bl set_tex_stretch
    b lbl_80099074
lbl_80099018:
    neg r4, r28
    neg r0, r29
    lis r3, 0x4330
    lfd f2, lbl_802793C0(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x34c(r1)
    stw r3, 0x348(r1)
    lfd f0, 0x348(r1)
    stw r0, 0x33c(r1)
    fsubs f1, f0, f2
    stw r3, 0x338(r1)
    lfd f0, 0x338(r1)
    fmuls f1, f1, f31
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f30
    stfd f1, 0x340(r1)
    fctiwz f0, f0
    lwz r3, 0x344(r1)
    stfd f0, 0x330(r1)
    lwz r4, 0x334(r1)
    bl set_tex_stretch
lbl_80099074:
    lwz r3, 0x1c(r1)
    lfs f2, lbl_802793A8(r2)
    lfs f1, 0x64(r3)
    lfs f0, lbl_802793AC(r2)
    fadds f1, f1, f29
    b lbl_80099090
lbl_8009908C:
    fadds f1, f1, f2
lbl_80099090:
    fcmpo cr0, f1, f0
    blt lbl_8009908C
    lfs f0, lbl_802793A8(r2)
    b lbl_800990A4
lbl_800990A0:
    fsubs f1, f1, f0
lbl_800990A4:
    fcmpo cr0, f1, f0
    bgt lbl_800990A0
    fmr f29, f1
    li r3, 0x800
    bl fn_800849F4
    lwz r3, 0x1c(r1)
    lwz r3, 0xc0(r3)
    bl set_rgba
    bl fn_800849C0
lbl_800990C8:
    addi r25, r25, 0xf4
    addi r24, r24, 0x68
    addi r31, r31, 0x1
lbl_800990D4:
    lwz r4, lbl_80277198(r13)
    lwz r0, 0xc(r4)
    cmplw r31, r0
    blt lbl_80096BE8
    psq_l f31, 0x3a8(r1), 0, 0
    lfd f31, 0x3a0(r1)
    psq_l f30, 0x398(r1), 0, 0
    lfd f30, 0x390(r1)
    psq_l f29, 0x388(r1), 0, 0
    lfd f29, 0x380(r1)
    lmw r21, 0x354(r1)
    lwz r0, 0x3b4(r1)
    mtlr r0
    addi r1, r1, 0x3b0
    blr
}

asm void fn_80099110() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stfd f29, 0x30(r1)
    psq_st f29, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    lwz r4, 0x8(r3)
    mr r31, r3
    fmr f29, f1
    li r3, 0x0
    srawi r0, r4, 31
    fmr f30, f2
    xor r4, r0, r4
    fmr f31, f3
    subf r4, r0, r4
    bl init_tpl2
    lwz r0, 0xc(r31)
    li r3, 0x4000
    lwz r4, 0x8(r31)
    rlwinm r0, r0, 0, 22, 23
    cmpwi r0, 0x200
    srawi r4, r4, 31
    and r3, r3, r4
    beq lbl_800991A8
    bge lbl_80099190
    cmpwi r0, 0x100
    beq lbl_8009919C
    b lbl_800991C0
lbl_80099190:
    cmpwi r0, 0x300
    beq lbl_800991B4
    b lbl_800991C0
lbl_8009919C:
    ori r3, r3, 0x26
    bl fn_80084C0C
    b lbl_800991C4
lbl_800991A8:
    ori r3, r3, 0x46
    bl fn_80084C0C
    b lbl_800991C4
lbl_800991B4:
    ori r3, r3, 0x36
    bl fn_80084C0C
    b lbl_800991C4
lbl_800991C0:
    bl fn_80084C0C
lbl_800991C4:
    lfs f1, 0x3c(r31)
    lfs f0, 0x40(r31)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r3, 0xc(r1)
    lwz r4, 0x14(r1)
    bl fn_80084BB4
    fcmpu cr0, f29, f30
    bne lbl_80099210
    lwz r3, 0xec(r31)
    lwz r0, 0xf0(r31)
    extsh r3, r3
    extsh r4, r0
    bl set_tex_stretch
    fmr f1, f29
    bl fn_80084AB0
    b lbl_8009926C
lbl_80099210:
    lwz r4, 0xec(r31)
    lis r3, 0x4330
    lwz r0, 0xf0(r31)
    xoris r4, r4, 0x8000
    stw r3, 0x10(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_802793C0(r2)
    stw r4, 0x14(r1)
    lfd f0, 0x10(r1)
    stw r0, 0x1c(r1)
    fsubs f1, f0, f2
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    fmuls f1, f1, f29
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f30
    stfd f1, 0x8(r1)
    fctiwz f0, f0
    lwz r3, 0xc(r1)
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl set_tex_stretch
lbl_8009926C:
    lfs f0, 0x64(r31)
    li r3, 0x800
    fadds f1, f0, f31
    bl fn_800849F4
    lwz r3, 0xc0(r31)
    bl set_rgba
    bl fn_800849C0
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    psq_l f29, 0x38(r1), 0, 0
    lfd f29, 0x30(r1)
    lwz r0, 0x64(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

#else
/* RKO (29/09/26 21:13) — T5.40: C del port, escrito desde el asm. Cada frame y por celda: animación de color (unkA4),
 * movimiento (bits de unk1C), escala/giro/texto/oscilación (bits de unk20); después, posición en pantalla (con la del
 * padre), tipo especial (unk14, bit 0x20), texto (bits 0x40/0x80/0x800) y objeto 2D de la textura (unk4). */
#include "game/tcgseq.h"
#include "game/game.h"
#include "game/slib.h"
#include "guest/ppcfp.h"
#include <stdio.h>   /* RKO (29/10/26 17:12) — T5.78 (P3): aviso de tcg_tex */

/* TcgExtra (zona extra de cada celda, CD()->extra): en game/tcgseq.h desde T5.42 */
_Static_assert(__builtin_offsetof(TcgCell, unk28) == 0x28 && __builtin_offsetof(TcgCell, unk3C) == 0x3C &&
                   __builtin_offsetof(TcgCell, unk68) == 0x68 && __builtin_offsetof(TcgCell, unkA0) == 0xA0 &&
                   __builtin_offsetof(TcgCell, unkA8) == 0xA8 && __builtin_offsetof(TcgCell, unkC4) == 0xC4 &&
                   __builtin_offsetof(TcgCell, unkEC) == 0xEC,
               "campos de TcgCell fuera de su sitio");

extern const gf32 lbl_802793A0;   /* 100.0 (escala en %) */
extern const gf32 lbl_802793A4;   /* 0.0 */
extern const gf32 lbl_802793A8;   /* 720.0 */
extern const gf32 lbl_802793AC;   /* -720.0 */
extern const gf32 lbl_802793C8;   /* 182.04 = 0x10000 / 360 */
extern const gf32 lbl_802793CC;   /* 0.25 */
extern const gf32 lbl_802793D0;   /* -0.25 */
extern const gf32 lbl_802793D4;   /* 1.0 */
extern const gf32 lbl_802793D8;   /* 2.0 */
extern const gf32 lbl_802793DC;   /* 25.0 */
extern const gf32 lbl_802793E0;   /* 640.0 */
extern const gf32 lbl_802793E4;   /* 480.0 */
extern const gf32 lbl_802793E8;   /* 16.0 */
extern char lbl_802793EC[];       /* "%d" */
extern const gf32 lbl_802793F0;   /* 24.0 (float; el objeto mide 8 B) */
extern GPTR(f32) lbl_8027703C;    /* seno: 0x4000 entradas por vuelta (MATH_Init) */

/* primitivas 2D (tex2d.c), texturas (texture.c) y vídeo (movie_sub_HVQM.c): misma firma que allí */
void* get_texture_by_id(u16 id);
void init_tpl(s32 id, u32 layer);
void init_tpl2(s32 id, u8 layer);
void init_tpl3(s32 id, u32 layer);
void fn_80084C0C(s32 f);
void fn_80084C84(s32 a, s32 b, s32 c);
void fn_80084BB4(s32 x, s32 y);
void set_tex_stretch(s32 w, s32 h);
void fn_80084AB0(f32 v);
void fn_800849F4(s32 f, f32 v);
void set_rgba(u32 c);
void fn_800849C0(void);
void fn_800CC4F4(s32 a, s32 b);
/* texto (sin portar) */
void fn_80090D70(void* src, char* dst);   /* texto del script (u32 por carácter, fin 0x1A) → cadena */
void print_text_to_screen(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);
void fn_800430AC(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);
void print_shift_jis(void* seq, s32 x, s32 y, s32 w, s32 h, void* rgba, void* text, s32 off, s32 unused);
void fn_8009A420(void* seq, void* text, s32 off);   /* avance del texto (estado en script + off) */
/* tipos especiales (sin portar). fn_800D8D50/fn_800D8B98/fn_80158710 reciben la DIRECCIÓN de las locales celda y
 * zona extra (TcgCell** / TcgExtra**, punteros de host): pueden cambiarlas y el resto de la celda usa las nuevas */
void fn_80099110(TcgCell* c, f32 sx, f32 sy, f32 rot);
void fn_8009E29C(void* c);
void fn_8009E2A0(void* c);
void fn_800D8D50(void* pc, void* pe);
s32 fn_800D8B98(void* pc, void* pe);
void fn_80158710(void* pc);
void fn_8009EB94(void* c, u32 i, f32 sx, f32 sy, f32 rot);
void fn_8009ECEC(void* c, void* seq, f32 sx, f32 sy, f32 rot);
void fn_8009EE08(void* c, void* seq, f32 sx, f32 sy, f32 rot);
void fn_800D8818(void* c, void* cells, f32 sx, f32 sy, f32 rot);
void fn_800E15E8(void* c, void* cells, f32 rot);
void fn_800E1878(void* c, void* cells, f32 rot);
void fn_8009F24C(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009F178(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009F0A4(void* c, f32 sx, f32 sy, f32 rot);
void print_score_attack_score(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009DD34(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009EFE4(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009EF24(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009DC7C(void* c, f32 sx, f32 sy, f32 rot);
void fn_800DA1B4(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009DB6C(void* c);
void print_shop_text(void* c, f32 sx, f32 sy, f32 rot);
void fn_800D8904(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009CFB8(void* c, f32 sx, f32 sy, f32 rot);
void print_save_data_stats(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009C490(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009C328(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009BF84(void* c, f32 sx, f32 sy, f32 rot);
void fn_8009BB8C(void* c, f32 sx, f32 sy, f32 rot);
void fn_800D874C(void* c, f32 sx, f32 sy, f32 rot);
void fn_800D868C(void* c, f32 sx, f32 sy, f32 rot);
void fn_800D7380(void* c, f32 sx, f32 sy, f32 rot);
void fn_800D7138(void* c, f32 sx, f32 sy, f32 rot);
void fn_800D6A94(void* c, f32 sx, f32 sy, f32 rot);
void fn_8015EB18(void* c);
void fn_8015EABC(void* c);
void fn_8015AE80(void* c);
void fn_8015A574(void* c);
void fn_8015BBCC(void* c);
void fn_80159B90(void* c);
void fn_8015A314(void* c);
void css_update_values(void* c);
void fn_80159D70(void* c);
void fn_80159FAC(void* c);
void fn_801583E8(void* c);
void fn_80158348(void* c);

#define CD() GVP(_TCGCELLDATA, lbl_80277198)
#define CELLS() DP(TcgCell, CD()->cells)
/* texto de la celda: script + unkA0 (el registro global SG_SEQ + 8 es _SEQ_T.script) */
#define TEXT(seq, c) DP(void, DP(SREG_T, (seq)->reg)->r[SG_SEQ + 8] + (c)->unkA0)
/* seno de `a` grados: índice 0x10000/360 · a redondeado a una entrada (4 B) de la tabla */
#define SIN(a) (((gf32*)((u8*)GVP(f32, lbl_8027703C) + ((PPC_FCTIWZ(lbl_802793C8.v * (a)) + 2) & 0xFFFC)))->v)

/* divw de Gekko: /0 y 0x80000000/-1 no paran la consola (-1 si el dividendo es negativo, si no 0: la semántica de
 * Dolphin, Interpreter_Integer.cpp); en x86 darían SIGFPE */
static s32 gekko_divw(s32 a, s32 b) {
    if (b == 0 || (a == (s32)0x80000000 && b == -1)) {
        return a < 0 ? -1 : 0;
    }
    return a / b;
}

/* ángulo a [-720, 720] */
static f32 wrap720(f32 a) {
    while (a < lbl_802793AC.v) {
        a += lbl_802793A8.v;
    }
    while (a > lbl_802793A8.v) {
        a -= lbl_802793A8.v;
    }
    return a;
}

/* color unkC0 de `a` a `b` (RGBA, byte a byte) con la mezcla unkB0 → unkB4 (sobre 256) en el frame unkA8 de unkAC */
static void tcg_color_step(TcgCell* c, u32 a, u32 b) {
    s32 t = c->unkB0 + gekko_divw(c->unkA8 * (c->unkB4 - c->unkB0), c->unkAC);
    u8* d = (u8*)c + 0xC0;
    s32 k;

    for (k = 0; k < 4; k++) {
        s32 ca = (a >> (24 - k * 8)) & 0xFF;
        s32 cb = (b >> (24 - k * 8)) & 0xFF;

        d[k] = (u8)(ca + t * (cb - ca) / 256);
    }
}

/* animación de color (unkA4): 1 = de A a B y se para; 2 = de A a B y pasa a 3; 3 = de B a A y vuelve a 2 */
static void tcg_color(TcgCell* c) {
    switch (c->unkA4) {
    case 1:
        if (c->unkA8 < c->unkAC) {
            c->unkA8++;
            tcg_color_step(c, c->unkB8, c->unkBC);
        } else {
            c->unkA4 = 0;
        }
        break;
    case 2:
        if (c->unkA8 < c->unkAC) {
            c->unkA8++;
            tcg_color_step(c, c->unkB8, c->unkBC);
        } else {
            c->unkA4 = 3;
            c->unkA8 = 0;
        }
        break;
    case 3:
        if (c->unkA8 < c->unkAC) {
            c->unkA8++;
            tcg_color_step(c, c->unkBC, c->unkB8);
        } else {
            c->unkA4 = 2;
            c->unkA8 = 0;
        }
        break;
    }
}

/* movimiento (bits 1-10 de unk1C) en unk2C frames (frame en curso unk28); los que tienen duración (1-3, 6-10) se
 * apagan al acabar. Las curvas con cuadrados los parten por 2 hasta que n² ≤ 0x40000 */
static void tcg_move(TcgCell* c, TcgExtra* e) {
    s32 bit;
    s32 a;
    s32 b;
    s32 k;
    f32 t;
    f32 u;
    f32 t2;
    f32 u2;
    f32 m;
    f32 dx;
    f32 dy;

    for (bit = 0; bit < 11; bit++) {
        if (!(((u32)c->unk1C >> bit) & 1)) {
            continue;
        }
        switch (bit) {
        case 1: /* lineal de 44/48 a 4C/50 */
            if (c->unk28 < c->unk2C) {
                c->unk28++;
                c->x = c->unk44 + ((f32)c->unk28 * (c->unk4C - c->unk44)) / (f32)c->unk2C;
                c->y = c->unk48 + ((f32)c->unk28 * (c->unk50 - c->unk48)) / (f32)c->unk2C;
            } else {
                c->unk1C &= ~2;
            }
            break;
        case 2: /* acelerando: (t/n)² */
            if (c->unk28 < c->unk2C) {
                c->unk28++;
                a = c->unk28 * c->unk28;
                b = c->unk2C * c->unk2C;
                while (b > 0x40000) {
                    a >>= 1;
                    b >>= 1;
                }
                c->x = c->unk44 + ((f32)a * (c->unk4C - c->unk44)) / (f32)b;
                c->y = c->unk48 + ((f32)a * (c->unk50 - c->unk48)) / (f32)b;
            } else {
                c->unk1C &= ~4;
            }
            break;
        case 3: /* frenando: desde el destino con ((n - t)/n)² */
            if (c->unk28 < c->unk2C) {
                c->unk28++;
                b = c->unk2C * c->unk2C;
                a = c->unk2C - c->unk28;
                a *= a;
                while (b > 0x40000) {
                    a >>= 1;
                    b >>= 1;
                }
                c->x = c->unk4C + ((f32)a * (c->unk44 - c->unk4C)) / (f32)b;
                c->y = c->unk50 + ((f32)a * (c->unk48 - c->unk50)) / (f32)b;
            } else {
                c->unk1C &= ~8;
            }
            break;
        case 4: /* velocidad 5C/60; al pasar un borde (44/48 y 4C/50) aparece por el otro */
            c->x = c->x + c->unk5C;
            c->y = c->y + c->unk60;
            if (c->x <= c->unk44) {
                c->x = c->x + (c->unk4C - c->unk44);
            }
            if (c->x > c->unk4C) {
                c->x = c->x + (c->unk44 - c->unk4C);
            }
            if (c->y <= c->unk48) {
                c->y = c->y + (c->unk50 - c->unk48);
            }
            if (c->y > c->unk50) {
                c->y = c->y + (c->unk48 - c->unk50);
            }
            break;
        case 5: /* acercamiento: (p - destino)·unk30 + destino y otro paso hacia el destino de ±0.25 como mucho */
            c->x = PPC_FMADDS(c->x - c->unk4C, c->unk30, c->unk4C);
            c->y = PPC_FMADDS(c->y - c->unk50, c->unk30, c->unk50);
            dx = c->unk4C - c->x;
            dy = c->unk50 - c->y;
            if (dx > lbl_802793CC.v) {
                dx = lbl_802793CC.v;
            }
            if (dx < lbl_802793D0.v) {
                dx = lbl_802793D0.v;
            }
            if (dy > lbl_802793CC.v) {
                dy = lbl_802793CC.v;
            }
            if (dy < lbl_802793D0.v) {
                dy = lbl_802793D0.v;
            }
            c->x = c->x + dx;
            c->y = c->y + dy;
            break;
        case 6: /* Bézier cuadrática 44/48 → 54/58 → 4C/50 */
            if (c->unk28 < c->unk2C) {
                c->unk28++;
                t = (lbl_802793D4.v / (f32)c->unk2C) * (f32)c->unk28;
                u = lbl_802793D4.v - t;
                t2 = t * t;
                m = (lbl_802793D8.v * u) * t;
                u2 = u * u;
                c->x = PPC_FMADDS(c->unk4C, t2, PPC_FMADDS(c->unk44, u2, c->unk54 * m));
                c->y = PPC_FMADDS(c->unk50, t2, PPC_FMADDS(c->unk48, u2, c->unk58 * m));
            } else {
                c->unk1C &= ~0x40;
            }
            break;
        case 7: /* punto 3D de la zona extra: lineal */
            if (c->unk28 < c->unk2C) {
                c->unk28++;
                for (k = 0; k < 3; k++) {
                    e->pos[k] = e->from[k] + ((f32)c->unk28 * (e->to[k] - e->from[k])) / (f32)c->unk2C;
                }
            } else {
                c->unk1C &= ~0x80;
            }
            break;
        case 8: /* punto 3D: acelerando */
            if (c->unk28 < c->unk2C) {
                c->unk28++;
                a = c->unk28 * c->unk28;
                b = c->unk2C * c->unk2C;
                while (b > 0x40000) {
                    a >>= 1;
                    b >>= 1;
                }
                for (k = 0; k < 3; k++) {
                    e->pos[k] = e->from[k] + ((f32)a * (e->to[k] - e->from[k])) / (f32)b;
                }
            } else {
                c->unk1C &= ~0x100;
            }
            break;
        case 9: /* punto 3D: frenando */
            if (c->unk28 < c->unk2C) {
                c->unk28++;
                b = c->unk2C * c->unk2C;
                a = c->unk2C - c->unk28;
                a *= a;
                while (b > 0x40000) {
                    a >>= 1;
                    b >>= 1;
                }
                for (k = 0; k < 3; k++) {
                    e->pos[k] = e->to[k] + ((f32)a * (e->from[k] - e->to[k])) / (f32)b;
                }
            } else {
                c->unk1C &= ~0x200;
            }
            break;
        case 10: /* punto 3D: Bézier */
            if (c->unk28 < c->unk2C) {
                c->unk28++;
                t = (lbl_802793D4.v / (f32)c->unk2C) * (f32)c->unk28;
                u = lbl_802793D4.v - t;
                t2 = t * t;
                m = (lbl_802793D8.v * u) * t;
                u2 = u * u;
                for (k = 0; k < 3; k++) {
                    e->pos[k] = PPC_FMADDS(e->to[k], t2, PPC_FMADDS(e->from[k], u2, e->ctrl[k] * m));
                }
            } else {
                c->unk1C &= ~0x400;
            }
            break;
        }
    }
}

/* bits de unk20: escala en % (1-3, 17-20; de 88/8C a 90/94 en 80/84 frames → 98/9C), giro (4, 12-14 → 64), tipo
 * especial (5) y oscilaciones (8-10 → C4/C8). La celda se relee en cada bit: fn_800D8D50 puede cambiarla */
static void tcg_anim(_SEQ_T* seq, TcgCell** pc, TcgExtra** pe) {
    TcgCell* c;
    s32 bit;
    s32 a;
    s32 b;
    s32 n;
    s32 t;
    s32 h;
    s32 s;
    s32 f;

    for (bit = 0; bit < 21; bit++) {
        c = *pc;
        if (!(((u32)c->unk20 >> bit) & 1)) {
            continue;
        }
        switch (bit) {
        case 1: /* escala x e y, lineal */
            if (c->unk78 < c->unk80) {
                c->unk78++;
            }
            c->unk98 = c->unk88 + gekko_divw(c->unk78 * (c->unk90 - c->unk88), c->unk80);
            c->unk9C = c->unk98;
            break;
        case 2: /* solo x */
            if (c->unk78 < c->unk80) {
                c->unk78++;
            }
            c->unk98 = c->unk88 + gekko_divw(c->unk78 * (c->unk90 - c->unk88), c->unk80);
            break;
        case 3: /* solo y */
            if (c->unk7C < c->unk84) {
                c->unk7C++;
            }
            c->unk9C = c->unk8C + gekko_divw(c->unk7C * (c->unk94 - c->unk8C), c->unk84);
            break;
        case 4: /* giro de unk68 grados por frame */
            if (c->unk68 != lbl_802793A4.v) {
                c->unk64 = c->unk64 + c->unk68;
                c->unk64 = wrap720(c->unk64);
            }
            break;
        case 5: /* tipo especial: avance del texto (tipo 0) o su actualización */
            switch (c->unk14) {
            case 0:
                fn_8009A420((void*)seq, TEXT(seq, c), c->unkEC);
                break;
            case 6:
                fn_8009E2A0((void*)c);
                /* fallthrough */
            default:
                fn_800D8D50(pc, pe);
                break;
            }
            break;
        case 8: /* oscilación de la posición */
        case 9: /* oscilación de la escala (mismo cálculo) */
            c->unkD4 = c->unkD4 + c->unkDC;
            c->unkD8 = c->unkD8 + c->unkE0;
            c->unkC4 = c->unkCC * SIN(c->unkD4);
            c->unkC8 = c->unkD0 * SIN(c->unkD8);
            c->unkCC = c->unkCC * c->unkE4;
            c->unkD0 = c->unkD0 * c->unkE8;
            break;
        case 10: /* oscilación del giro (solo x) */
            c->unkD4 = c->unkD4 + c->unkDC;
            c->unkC4 = c->unkCC * SIN(c->unkD4);
            c->unkCC = c->unkCC * c->unkE4;
            break;
        case 12: /* giro lineal de 68 a 6C en 74 frames (sin apagar el bit) */
            if (c->unk70 < c->unk74) {
                c->unk70++;
                c->unk64 = c->unk68 + ((f32)c->unk70 * (c->unk6C - c->unk68)) / (f32)c->unk74;
                c->unk64 = wrap720(c->unk64);
            }
            break;
        case 13: /* giro acelerando */
            if (c->unk70 < c->unk74) {
                c->unk70++;
                a = c->unk70 * c->unk70;
                b = c->unk74 * c->unk74;
                while (b > 0x40000) {
                    a >>= 1;
                    b >>= 1;
                }
                c->unk64 = c->unk68 + ((f32)a * (c->unk6C - c->unk68)) / (f32)b;
                c->unk64 = wrap720(c->unk64);
            }
            break;
        case 14: /* giro frenando */
            if (c->unk70 < c->unk74) {
                c->unk70++;
                b = c->unk74 * c->unk74;
                a = c->unk74 - c->unk70;
                a *= a;
                while (b > 0x40000) {
                    a >>= 1;
                    b >>= 1;
                }
                c->unk64 = c->unk6C + ((f32)a * (c->unk68 - c->unk6C)) / (f32)b;
                c->unk64 = wrap720(c->unk64);
            }
            break;
        case 17: /* escala x e y de ida y vuelta: de 88 a 90 en la mitad de los frames; en la mitad cambia los
                  * extremos y sigue; al final vuelve a empezar */
            n = c->unk80;
            t = c->unk78;
            h = n / 2;
            if (t < h) {
                c->unk78 = t + 1;
                c->unk98 = c->unk88 + gekko_divw(c->unk78 * (c->unk90 - c->unk88), h);
                c->unk9C = c->unk98;
                break;
            }
            if (t == h) {
                s = c->unk90;
                c->unk90 = c->unk88;
                c->unk88 = s;
                c->unk78 = c->unk78 + 1;
            } else if (t < n) {
                c->unk78 = t + 1;
            } else {
                s = c->unk90;
                c->unk90 = c->unk88;
                c->unk88 = s;
                c->unk78 = 1;
                c->unk98 = c->unk88 + gekko_divw(c->unk78 * (c->unk90 - c->unk88), h);
                c->unk9C = c->unk98;
                break;
            }
            c->unk98 = c->unk88 + gekko_divw((c->unk90 - c->unk88) * (c->unk78 - h), c->unk80 - h);
            c->unk9C = c->unk98;
            break;
        case 18: /* escala x e y lineal y, si no ha acabado, otro frame frenando cuyo valor se pisa con 9C (así en
                  * el original: avanza 2 frames por frame) */
            if (c->unk78 < c->unk80) {
                c->unk78++;
            }
            c->unk98 = c->unk88 + gekko_divw(c->unk78 * (c->unk90 - c->unk88), c->unk80);
            c->unk9C = c->unk98;
            if (c->unk78 < c->unk80) {
                c->unk78++;
                b = c->unk80 * c->unk80;
                a = c->unk80 - c->unk78;
                a *= a;
                while (b > 0x40000) {
                    a >>= 1;
                    b >>= 1;
                }
                c->unk98 = c->unk90 + gekko_divw(a * (c->unk88 - c->unk90), b);
                c->unk98 = c->unk9C;
            } else {
                c->unk20 &= ~0x40000;
            }
            break;
        case 19: /* igual con el segundo frame acelerando (este sí se queda) */
            if (c->unk78 < c->unk80) {
                c->unk78++;
            }
            c->unk98 = c->unk88 + gekko_divw(c->unk78 * (c->unk90 - c->unk88), c->unk80);
            c->unk9C = c->unk98;
            if (c->unk78 < c->unk80) {
                c->unk78++;
                a = c->unk78 * c->unk78;
                b = c->unk80 * c->unk80;
                while (b > 0x40000) {
                    a >>= 1;
                    b >>= 1;
                }
                c->unk98 = c->unk88 + gekko_divw(a * (c->unk90 - c->unk88), b);
                c->unk9C = c->unk98;
            } else {
                c->unk20 &= ~0x80000;
            }
            break;
        case 20: /* ida y vuelta como el bit 17, x (78/80/88/90 → 98) e y (7C/84/8C/94 → 9C) por separado */
            n = c->unk80;
            t = c->unk78;
            h = n / 2;
            if (t < h) {
                f = 0;
                c->unk78 = t + 1;
                c->unk98 = c->unk88 + gekko_divw(c->unk78 * (c->unk90 - c->unk88), h);
            } else if (t == h) {
                f = 1;
                s = c->unk90;
                c->unk90 = c->unk88;
                c->unk88 = s;
                c->unk78 = c->unk78 + 1;
            } else if (t < n) {
                f = 1;
                c->unk78 = t + 1;
            } else {
                f = 0;
                s = c->unk90;
                c->unk90 = c->unk88;
                c->unk88 = s;
                c->unk78 = 1;
                c->unk98 = c->unk88 + gekko_divw(c->unk78 * (c->unk90 - c->unk88), h);
            }
            if (f != 0) {
                c->unk98 = c->unk88 + gekko_divw((c->unk90 - c->unk88) * (c->unk78 - h), c->unk80 - h);
            }
            n = c->unk84;
            t = c->unk7C;
            h = n / 2;
            if (t < h) {
                f = 0;
                c->unk7C = t + 1;
                c->unk9C = c->unk8C + gekko_divw(c->unk7C * (c->unk94 - c->unk8C), h);
            } else if (t == h) {
                f = 1;
                s = c->unk94;
                c->unk94 = c->unk8C;
                c->unk8C = s;
                c->unk7C = c->unk7C + 1;
            } else if (t < n) {
                f = 1;
                c->unk7C = t + 1;
            } else {
                f = 0;
                s = c->unk94;
                c->unk94 = c->unk8C;
                c->unk8C = s;
                c->unk7C = 1;
                c->unk9C = c->unk8C + gekko_divw(c->unk7C * (c->unk94 - c->unk8C), h);
            }
            if (f != 0) {
                c->unk9C = c->unk8C + gekko_divw((c->unk94 - c->unk8C) * (c->unk7C - h), c->unk84 - h);
            }
            break;
        }
    }
}

/* tipo especial (unk14, con el bit 0x20 de unk20). Devuelve 1 si la celda sigue con el texto y la textura, 0 si se
 * pasa a la siguiente. rot = giro extra de la oscilación (se suma a unk64) */
static int tcg_special(_SEQ_T* seq, TcgCell** pc, TcgExtra** pe, u32 i, f32 sx, f32 sy, f32 rot) {
    TcgCell* c = *pc;
    void* v = (void*)c;

    switch (c->unk14) {
    case 0: /* texto Shift-JIS del script (25 puntos por la escala) */
        print_shift_jis((void*)seq, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), PPC_FCTIWZ(lbl_802793DC.v * sx),
                        PPC_FCTIWZ(lbl_802793DC.v * sy), (u8*)c + 0xC0, TEXT(seq, c), c->unkEC, 0);
        return 1;
    case 1: /* rectángulo del vídeo: posición y tamaño (640 × 480 por la escala) */
        fn_800CC4F4(PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40));
        fn_800CC4F4(PPC_FCTIWZ(lbl_802793E0.v * sx), PPC_FCTIWZ(lbl_802793E4.v * sy));
        return 1;
    case 2: /* rectángulo sin textura */
        fn_80099110(c, sx, sy, c->unk64 + rot);
        return 1;
    case 3:
        fn_8009F24C(v, sx, sy, c->unk64 + rot);
        return 0;
    case 4:
        fn_8009F178(v, sx, sy, c->unk64 + rot);
        return 0;
    case 5:
        fn_8009F0A4(v, sx, sy, c->unk64 + rot);
        return 0;
    case 6:
        fn_8009E29C(v);
        return 1;
    case 7: /* oculta si la escena (GameCfg.sceneWork) tiene 0x800000 */
        if (lbl_802261D8.sceneWork != 0 && (DP(gu32, lbl_802261D8.sceneWork)->v & 0x800000)) {
            return 0;
        }
        return 1;
    case 8: /* número: variable unkEC del script con "%d" (16 puntos por la escala) */
        print_text_to_screen(PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), PPC_FCTIWZ(lbl_802793E8.v * sx),
                             PPC_FCTIWZ(lbl_802793E8.v * sy), c->unkC0, lbl_802793EC,
                             DP(gs32, CD()->tex)[c->unkEC].v);
        return 1;
    case 9:
        print_score_attack_score(v, sx, sy, c->unk64 + rot);
        return 1;
    case 10:
        fn_8009DD34(v, sx, sy, c->unk64 + rot);
        return 1;
    case 11:
        fn_8009EFE4(v, sx, sy, c->unk64 + rot);
        return 0;
    case 12:
        fn_8009EF24(v, sx, sy, c->unk64 + rot);
        return 0;
    case 13: /* recibe el índice de la celda */
        fn_8009EB94(v, i, sx, sy, c->unk64 + rot);
        return 0;
    case 14: /* reciben el script y el giro de la oscilación solo */
        fn_8009EE08(v, (void*)seq, sx, sy, rot);
        return 0;
    case 15:
        fn_8009DC7C(v, sx, sy, c->unk64 + rot);
        return 1;
    case 16:
        fn_8009ECEC(v, (void*)seq, sx, sy, rot);
        return 0;
    case 17:
        fn_800DA1B4(v, sx, sy, c->unk64 + rot);
        return 1;
    case 18:
        fn_8009DB6C(v);
        return 1;
    case 19:
        print_shop_text(v, sx, sy, c->unk64 + rot);
        return 1;
    case 20:
        fn_800D8904(v, sx, sy, c->unk64 + rot);
        return 0;
    case 21:
        fn_8009CFB8(v, sx, sy, c->unk64 + rot);
        return 0;
    case 22:
        print_save_data_stats(v, sx, sy, c->unk64 + rot);
        return 0;
    case 23:
        fn_8009C490(v, sx, sy, c->unk64 + rot);
        return 1;
    case 24:
        fn_8009C328(v, sx, sy, c->unk64 + rot);
        return 0;
    case 25:
        fn_8009BF84(v, sx, sy, c->unk64 + rot);
        return 1;
    case 26:
        fn_8009BB8C(v, sx, sy, c->unk64 + rot);
        return 1;
    case 27:
        fn_800D874C(v, sx, sy, c->unk64 + rot);
        return 0;
    case 28:
        fn_800D868C(v, sx, sy, c->unk64 + rot);
        return 0;
    case 29: /* nada */
        return 0;
    case 30: /* reciben todas las celdas */
        fn_800E1878(v, (void*)CELLS(), c->unk64 + rot);
        return 0;
    case 31:
        fn_800E15E8(v, (void*)CELLS(), c->unk64 + rot);
        return 0;
    case 32:
        fn_800D8818(v, (void*)CELLS(), sx, sy, c->unk64 + rot);
        return 0;
    case 33:
        fn_800D7380(v, sx, sy, c->unk64 + rot);
        return 0;
    case 34:
        fn_800D7138(v, sx, sy, c->unk64 + rot);
        return 0;
    case 35:
        fn_800D6A94(v, sx, sy, c->unk64 + rot);
        return 0;
    case 36:
        fn_8015EB18(v);
        return 0;
    case 37:
        fn_8015EABC(v);
        return 0;
    case 38:
        fn_8015AE80(v);
        return 0;
    case 39:
        fn_8015A574(v);
        return 0;
    case 40:
        fn_8015BBCC(v);
        return 0;
    case 41:
        fn_80159B90(v);
        return 0;
    case 42:
        fn_8015A314(v);
        return 0;
    case 43:
        css_update_values(v);
        return 0;
    case 44:
        fn_80159D70(v);
        return 0;
    case 45: /* recibe la dirección de la local celda */
        fn_80158710(pc);
        return 0;
    case 46:
        fn_80159FAC(v);
        return 0;
    case 47:
        fn_801583E8(v);
        return 0;
    case 48:
        fn_80158348(v);
        return 0;
    }
    /* > 48 (o negativo: el original compara sin signo) */
    return fn_800D8B98(pc, pe) == 0;
}

/* texto de la celda (bits 0x40/0x80/0x800 de unk20): el del script (script + unkA0) a 24 puntos por la escala */
static void tcg_text(_SEQ_T* seq, TcgCell* c, f32 sx, f32 sy) {
    /* en el original, sp+0x20..0x354 (búferes en 0x20/0x120/0x220 y huecos de fctiwz): fn_80090D70 no tiene
     * límite, así que se reserva todo ese espacio contiguo (0x334 B, lo que aguanta el camino 0x800) */
    char buf[0x334];
    u32 f = (u32)c->unk20;

    if (f & 0xC0) { /* 0x40 y 0x80 hacen lo mismo (en el original, cada uno con su búfer en la pila) */
        fn_80090D70(TEXT(seq, c), buf);
        print_text_to_screen(PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), PPC_FCTIWZ(lbl_802793F0.v * sx),
                             PPC_FCTIWZ(lbl_802793F0.v * sy), c->unkC0, buf);
    } else if (f & 0x800) {
        fn_80090D70(TEXT(seq, c), buf);
        fn_800430AC(PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), PPC_FCTIWZ(lbl_802793F0.v * sx),
                    PPC_FCTIWZ(lbl_802793F0.v * sy), c->unkC0, buf);
    }
}

/* flags del objeto 2D en curso: fl (capa negativa → 0x4000…) y la mezcla de los bits 0x300 de unkC */
static void tcg_flags(TcgCell* c, s32 fl) {
    switch (c->unkC & 0x300) {
    case 0x100:
        fl |= 0x26;
        break;
    case 0x200:
        fl |= 0x46;
        break;
    case 0x300:
        fl |= 0x36;
        break;
    }
    fn_80084C0C(fl);
}

/* RKO (30/10/26 08:04) — T5.79 (P2): el r29 de TCG_UpdateCellData, que lee fn_800D2098 (code_800cf300.c, niveles 3-4 de la barra)
 * a través de fn_800D8B98 sin tocarlo. TCG_UpdateCellData lo guarda (stmw r21) y solo lo escribe en 0x80098D58
 * (extsh r29, r5: el alto, s16, de la imagen de la última celda con textura del bucle); hasta entonces vale el r29 de su
 * único llamador, TCGSEQ_Task (0x80090DFC, mr r29, r3: la tarea, que pasa &tarea->seq = tarea + 8). Como seq_exec_r26
 * (seq_main.c): lo pone TCG_UpdateCellData al entrar, tcg_tex al leer la imagen, y se repone al salir (lmw).
 * Comprobado con build/t578/p5/origen.py fn_800D2098 r29 --en 0x800D2180. */
u32 tcg_upd_r29;

/* textura de la celda (unk4 = id << 24 | imagen << 16 | dato): objeto 2D en la capa |unk8| con el tamaño de la
 * imagen (espejo por los bits 1/2 de unk10), la escala, el giro unk64 + rot y el color unkC0 */
static void tcg_tex(TcgCell* c, f32 sx, f32 sy, f32 rot) {
    u32 ref;
    u32 id;
    u32 img;
    u32 lo;
    u8* tex;
    u8* im;
    s16 w;
    s16 h;
    s32 fl;

    if (c->unk4 == -1) {
        return;
    }
    ref = (u32)c->unk4;
    id = ref >> 24;
    img = (ref >> 16) & 0xFF;
    lo = ref & 0xFFFF;
    tex = (u8*)get_texture_by_id(id);
    if (tex == NULL) {
        /* port: la consola leería la imagen en 4 + 4·img y caería; pasa mientras el cargador de la textura siga en
         * stub. Se salta el dibujo (el DOL no cambia) */
        return;
    }
    /* RKO (29/10/26 17:12) — T5.78 (P3): imagen que no es una dirección de la consola. Pasa con un DATO de SCON4: ki/m_viewer.seq
     * (Extra → Unlocked Items, igual en las dos ISO) pone en la celda 4 la textura 55 = omake/0010.txg de fpack/gall0000.fpk
     * con la imagen 11, y SCON4 cambió ese .txg por uno de 5 imágenes (en G4NJDA tiene 15): la consola lee como puntero la
     * palabra 12 de la cabecera (0x3A, el alto de la imagen 0) y luego 0x46 y 0x4A, que no están mapeadas. Dolphin sin MMU
     * devuelve 0 en esas lecturas (y avisa «Invalid read»): ancho y alto 0, y el dibujo 2D (handle_tex_obj) pinta entonces la
     * imagen 0 a su tamaño. El port hace lo mismo y avisa una vez; el DOL no cambia (en el hardware sería una excepción DSI) */
    {
        u32 ia = ((gu32*)(tex + 4 + img * 4))->v;   /* imagen: ancho en +0xC, alto en +0x10 */

        if (ia == 0 || !GMEM_IN_WINDOW(ia)) {
            static int avisado;

            if (!avisado) {
                avisado = 1;
                fprintf(stderr, "tcg_tex: la imagen %u de la textura %u no es una dirección (0x%x): ancho y alto 0, como Dolphin "
                                "(dato de SCON4: omake/0010.txg tiene 5 imágenes)\n", img, id, ia);
            }
            w = 0;
            h = 0;
        } else {
            im = DP(u8, ia);
            w = (s16)((gs32*)(im + 0xC))->v;
            h = (s16)((gs32*)(im + 0x10))->v;
        }
    }
    tcg_upd_r29 = (u32)(s32)h;  /* extsh r29, r5 (0x80098D58) */
    if (c->unk10 & 8) {
        init_tpl3(id, c->unk8 < 0 ? -c->unk8 : c->unk8);
    } else if (c->unk10 & 4) {
        init_tpl(id, c->unk8 < 0 ? -c->unk8 : c->unk8);
    } else {
        init_tpl2(id, c->unk8 < 0 ? -c->unk8 : c->unk8);
    }
    fl = c->unk8 < 0 ? 0x4000 : 0;
    if (c->unkC & 0x400) {
        fl |= 0x8000;
    }
    tcg_flags(c, fl);
    fn_80084C84(img, lo & 0xFF, c->unkC & 0xFF);
    fn_80084BB4(PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40));
    if (sx == sy) { /* escala uniforme: tamaño de la imagen y escala aparte */
        switch (c->unk10 & 3) {
        case 0:
            set_tex_stretch(w, h);
            break;
        case 1:
            set_tex_stretch((s16)-w, h);
            break;
        case 2:
            set_tex_stretch(w, (s16)-h);
            break;
        case 3:
            set_tex_stretch((s16)-w, (s16)-h);
            break;
        }
        fn_80084AB0(sx);
    } else {
        switch (c->unk10 & 3) {
        case 0:
            set_tex_stretch(PPC_FCTIWZ((f32)w * sx), PPC_FCTIWZ((f32)h * sy));
            break;
        case 1:
            set_tex_stretch(PPC_FCTIWZ((f32)-w * sx), PPC_FCTIWZ((f32)h * sy));
            break;
        case 2:
            set_tex_stretch(PPC_FCTIWZ((f32)w * sx), PPC_FCTIWZ((f32)-h * sy));
            break;
        case 3:
            set_tex_stretch(PPC_FCTIWZ((f32)-w * sx), PPC_FCTIWZ((f32)-h * sy));
            break;
        }
    }
    rot = wrap720(c->unk64 + rot);
    fn_800849F4(0x800, rot);
    set_rgba(c->unkC0);
    fn_800849C0();
}

/* la firma del mapa ((_TCGCELLDATA*, Ui, i, Ul)) no es la real: solo usa r3 = &tarea->seq (TCGSEQ_Task); las celdas
 * son las de la celda en curso (lbl_80277198) */
void TCG_UpdateCellData(_SEQ_T* seq) {
    TcgCell* c;                /* sp1C y sp18 del original: fn_800D8D50, fn_800D8B98 y fn_80158710 reciben */
    TcgExtra* e;               /* su dirección */
    u32 i;
    u32 fl;
    s32 p;
    f32 rot = 0.0f;            /* f29 */
    f32 sx = 0.0f;             /* f31/f30: pasan de una celda a la siguiente (con 0x100 y 0x200 a la vez, */
    f32 sy = 0.0f;             /*   suma la de la anterior; en la 1.ª celda, la consola usa la del llamador) */
    u32 r29_0 = tcg_upd_r29;   /* stmw r21 / lmw r21: el r29 del llamador */

    tcg_upd_r29 = GADDR(seq) - 8u;  /* TCGSEQ_Task: r29 = la tarea (seq = tarea + 8) */
    for (i = 0; i < CD()->ncell; i++) {
        c = &CELLS()[i];
        e = &DP(TcgExtra, CD()->extra)[i];
        if (c->unk0 & 1) {
            continue;
        }
        /* animaciones (quietas durante la pausa si el script se para con ella) */
        if (!(DP(SREG_T, seq->reg)->r[SG_FLAGS] & 1) || lbl_80222FB0.value == 0) {
            tcg_color(c);
            if (c->unk1C != 0) {
                tcg_move(c, e);
            }
            if (c->unk20 != 0) {
                tcg_anim(seq, &c, &e);
            }
        }
        /* dibujo: con los bits 0x10/4 del conjunto (CD()->unk10), solo si flags4 del menú también los tiene */
        if (c->unk0 & 2) {
            continue;
        }
        fl = lbl_802233A8.flags4;
        if (!(fl & 0x10) && (CD()->unk10 & 0x10)) {
            continue;
        }
        if (!(fl & 4) && (CD()->unk10 & 4)) {
            continue;
        }
        /* posición en pantalla: la propia + la del padre (+ su oscilación con 0x100) */
        p = c->unk18;
        if (p != -1) {
            c->unk3C = c->x + CELLS()[p].unk3C;
            c->unk40 = c->y + CELLS()[c->unk18].unk40;
            if (CELLS()[c->unk18].unk20 & 0x100) {
                c->unk3C = c->unk3C + CELLS()[c->unk18].unkC4;
                c->unk40 = c->unk40 + CELLS()[c->unk18].unkC8;
            }
        } else {
            c->unk3C = c->x;
            c->unk40 = c->y;
        }
        if (c->unk4 != -1 || (c->unk20 & 0x8E0)) {
            /* la oscilación va a la posición (0x100), a la escala (0x200) o al giro (0x400) */
            fl = (u32)c->unk20;
            rot = lbl_802793A4.v;
            if (fl & 0x100) {
                c->unk3C = c->unk3C + c->unkC4;
                c->unk40 = c->unk40 + c->unkC8;
            } else if (fl & 0x200) {
                sx = c->unkC4;
                sy = c->unkC8;
            } else if (fl & 0x400) {
                rot = c->unkC4;
            }
            if (c->unk20 & 0x200) {
                sx = ((f32)c->unk98 + sx) / lbl_802793A0.v;
                sy = ((f32)c->unk9C + sy) / lbl_802793A0.v;
            } else {
                sx = (f32)c->unk98 / lbl_802793A0.v;
                sy = (f32)c->unk9C / lbl_802793A0.v;
            }
            p = c->unk18;
            if (p != -1 && (c->unk1C & 0x10000)) { /* giro del padre */
                c->unk64 = rot + CELLS()[p].unk64;
            }
            if ((c->unk20 & 0x20) && !tcg_special(seq, &c, &e, i, sx, sy, rot)) {
                continue;
            }
            tcg_text(seq, c, sx, sy);
        }
        tcg_tex(c, sx, sy, rot);
    }
    tcg_upd_r29 = r29_0;
}

/* tipo especial 2: rectángulo sin textura (id 0) de unkEC × unkF0 en la capa |unk8| */
void fn_80099110(TcgCell* c, f32 sx, f32 sy, f32 rot) {
    init_tpl2(0, c->unk8 < 0 ? -c->unk8 : c->unk8);
    tcg_flags(c, c->unk8 < 0 ? 0x4000 : 0);
    fn_80084BB4(PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40));
    if (sx == sy) {
        set_tex_stretch((s16)c->unkEC, (s16)c->unkF0);
        fn_80084AB0(sx);
    } else {
        set_tex_stretch(PPC_FCTIWZ((f32)c->unkEC * sx), PPC_FCTIWZ((f32)c->unkF0 * sy));
    }
    fn_800849F4(0x800, c->unk64 + rot);
    set_rgba(c->unkC0);
    fn_800849C0();
}
#endif
