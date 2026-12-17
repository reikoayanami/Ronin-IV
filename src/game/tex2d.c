/* RKO (27/09/26 15:25) — T5.38: trozo sin nombre (0x80083E70-0x800851A8, G4NJDA; entre el sistema de texto y texture.c): primitivas de dibujo 2D (un «tpl» de cuadro con textura, color, alfa, posición, escala, giro; handle_tex_obj lo dibuja con GX). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXBegin();
void GXLoadPosMtxImm();
void HSD_CObjGetFar();
void HSD_CObjGetViewingMtx();
void PSMTXConcat();
void PSMTXIdentity();
void PSMTXRotRad();
void PSMTXScale();
void clear_next_text_buffer_byte();
void fn_80085578();
void fn_80085838();
void fn_80085D44();
void fn_800880B8();
void fn_800880D4();
void get_texture_by_id();
extern u8 lbl_8022342C[];
extern u8 lbl_8022B140[];
extern u8 lbl_8022B150[];
extern u8 lbl_8022B168[];
extern u8 lbl_802770F0[4];
extern u8 lbl_802770FC[4];
extern u8 lbl_80277108[4];
extern u8 lbl_80277120[4];
extern const gf64 lbl_802792B8;
extern const gf32 lbl_802792C0;
extern const gf32 lbl_802792E0;
extern const gf32 lbl_80279300;
extern const gf32 lbl_80279304;
void fn_80083E70();
void fn_80083F4C();
void fn_80083F74();
void fn_80083F98();
void fn_80084004();
void fn_8008419C();
void fn_800841C4();
void fn_800841F8();
void fn_80084218();
void fn_8008422C();
void fn_80084280();
void fn_800842DC();
void fn_800842F8();
void fn_80084358();
void fn_800843B0();
void fn_8008440C();
void fn_80084474();
void fn_80084480();
void handle_tex_obj();
void fn_800849B4();
void do_nothing();
void fn_800849BC();
void fn_800849C0();
void fn_800849CC();
void fn_800849F4();
void fn_80084A7C();
void fn_80084AB0();
void set_alpha();
void set_rgb();
void set_rgba();
void set_tex_stretch();
void fn_80084B8C();
void fn_80084BB4();
void fn_80084BE4();
void fn_80084C0C();
void fn_80084C34();
void fn_80084C5C();
void fn_80084C84();
void init_tpl3();
void init_tpl2();
void init_tpl();
void fn_80084DA0();
void fn_80084E64();
void fn_80084EC8();
void _set_alpha();
void _set_rgb();
void _set_rgba();
void _set_tex_stretch();
void fn_80084F38();
void fn_80084F48();
void fn_80084F5C();
void fn_80084F74();
void fn_80084F8C();
void fn_80084F9C();
void fn_80084FAC();
void set_tex_id();
void fn_80084FD4();
void fn_80085010();
void init_hsd_texture_obj();
void fn_8008515C();

asm void fn_80083E70() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x0
    li r5, 0x4
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x80
    bl GXBegin
    lbz r4, 0x1(r31)
    lis r3, 0xcc01
    lbz r0, 0x0(r31)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lwz r0, 0x8(r31)
    stw r0, -0x8000(r3)
    lbz r4, 0xd(r31)
    lbz r0, 0xc(r31)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lbz r4, 0x3(r31)
    lbz r0, 0x2(r31)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lwz r0, 0x8(r31)
    stw r0, -0x8000(r3)
    lbz r4, 0xf(r31)
    lbz r0, 0xe(r31)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lbz r4, 0x5(r31)
    lbz r0, 0x4(r31)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lwz r0, 0x8(r31)
    stw r0, -0x8000(r3)
    lbz r4, 0x11(r31)
    lbz r0, 0x10(r31)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lbz r4, 0x7(r31)
    lbz r0, 0x6(r31)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lwz r0, 0x8(r31)
    stw r0, -0x8000(r3)
    lbz r4, 0x13(r31)
    lbz r0, 0x12(r31)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80083F4C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, -0x1
    clrlwi r3, r3, 24
    stw r0, 0x14(r1)
    bl fn_80085578
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80083F74() {
    nofralloc
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beqlr
    stb r3, 0x35(r6)
    lwz r3, lbl_80277108(r13)
    stb r4, 0x36(r3)
    lwz r3, lbl_80277108(r13)
    stb r5, 0x37(r3)
    blr
}

asm void fn_80083F98() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80083FF4
    clrlwi r0, r3, 24
    cmplwi r0, 0x2
    blt lbl_80083FC0
    li r3, 0x0
lbl_80083FC0:
    stb r3, 0x33(r4)
    lis r4, lbl_8022B150@ha
    rlwinm r0, r3, 2, 22, 29
    lwz r7, lbl_80277108(r13)
    addi r3, r4, lbl_8022B150@l
    lwzx r3, r3, r0
    li r4, 0x10
    lbz r5, 0x35(r7)
    lbz r6, 0x36(r7)
    lbz r7, 0x37(r7)
    bl fn_80085D44
    li r0, 0x0
    stw r0, lbl_80277120(r13)
lbl_80083FF4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084004() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_8008418C
    lwz r9, 0x20(r4)
    cmplwi r9, 0x0
    beq lbl_8008418C
    lbz r0, 0x33(r4)
    lis r4, lbl_8022B150@ha
    addi r8, r4, lbl_8022B150@l
    slwi r6, r0, 2
    add r4, r8, r6
    lbz r0, 0xb(r4)
    cmplwi r0, 0x0
    beq lbl_800840D0
    li r5, 0x0
    li r0, 0x80
    stb r5, 0x12(r9)
    clrlwi r6, r3, 24
    li r4, 0x10
    lwz r3, lbl_80277108(r13)
    lwz r3, 0x20(r3)
    stb r5, 0xc(r3)
    lwz r3, lbl_80277108(r13)
    lwz r3, 0x20(r3)
    stb r5, 0xf(r3)
    lwz r3, lbl_80277108(r13)
    lwz r3, 0x20(r3)
    stb r5, 0xd(r3)
    lwz r3, lbl_80277108(r13)
    lwz r3, 0x20(r3)
    stb r0, 0x10(r3)
    lwz r3, lbl_80277108(r13)
    lwz r3, 0x20(r3)
    stb r0, 0xe(r3)
    lwz r3, lbl_80277108(r13)
    lwz r3, 0x20(r3)
    stb r0, 0x13(r3)
    lwz r3, lbl_80277108(r13)
    lwz r3, 0x20(r3)
    stb r0, 0x11(r3)
    lwz r3, lbl_80277108(r13)
    lbz r0, 0x33(r3)
    lbz r5, 0x35(r3)
    slwi r0, r0, 2
    lbz r7, 0x37(r3)
    lwzx r3, r8, r0
    bl fn_80085D44
    b lbl_8008418C
lbl_800840D0:
    lbz r4, 0xa(r4)
    clrlwi r7, r3, 24
    addi r10, r8, 0x8
    addi r3, r8, 0x9
    divw r5, r7, r4
    lbzx r0, r10, r6
    mullw r4, r5, r4
    clrlwi r6, r5, 24
    addi r5, r6, 0x1
    subf r4, r4, r7
    clrlwi r4, r4, 24
    mullw r0, r4, r0
    addi r7, r4, 0x1
    stb r0, 0x12(r9)
    lwz r4, lbl_80277108(r13)
    lwz r4, 0x20(r4)
    stb r0, 0xc(r4)
    lwz r4, lbl_80277108(r13)
    lbz r0, 0x33(r4)
    lwz r4, 0x20(r4)
    slwi r0, r0, 2
    lbzx r0, r10, r0
    mullw r0, r7, r0
    stb r0, 0x10(r4)
    lwz r4, lbl_80277108(r13)
    lwz r4, 0x20(r4)
    stb r0, 0xe(r4)
    lwz r4, lbl_80277108(r13)
    lbz r0, 0x33(r4)
    lwz r4, 0x20(r4)
    slwi r0, r0, 2
    lbzx r0, r3, r0
    mullw r0, r6, r0
    stb r0, 0xf(r4)
    lwz r4, lbl_80277108(r13)
    lwz r4, 0x20(r4)
    stb r0, 0xd(r4)
    lwz r4, lbl_80277108(r13)
    lbz r0, 0x33(r4)
    lwz r4, 0x20(r4)
    slwi r0, r0, 2
    lbzx r0, r3, r0
    mullw r0, r5, r0
    stb r0, 0x13(r4)
    lwz r3, lbl_80277108(r13)
    lwz r3, 0x20(r3)
    stb r0, 0x11(r3)
lbl_8008418C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008419C() {
    nofralloc
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beqlr
    lwz r4, 0x20(r4)
    cmplwi r4, 0x0
    beqlr
    lwz r0, 0x8(r4)
    rlwimi r3, r0, 0, 0, 23
    stw r3, 0x8(r4)
    blr
}

asm void fn_800841C4() {
    nofralloc
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beqlr
    lwz r6, 0x20(r6)
    cmplwi r6, 0x0
    beqlr
    rlwinm r0, r4, 16, 8, 15
    lwz r4, 0x8(r6)
    rlwimi r0, r3, 24, 0, 7
    rlwimi r0, r5, 8, 16, 23
    rlwimi r0, r4, 0, 24, 31
    stw r0, 0x8(r6)
    blr
}

asm void fn_800841F8() {
    nofralloc
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beqlr
    lwz r4, 0x20(r4)
    cmplwi r4, 0x0
    beqlr
    stw r3, 0x8(r4)
    blr
}

asm void fn_80084218() {
    nofralloc
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beqlr
    stb r3, 0x32(r4)
    blr
}

asm void fn_8008422C() {
    nofralloc
    lwz r5, lbl_80277108(r13)
    cmplwi r5, 0x0
    beqlr
    lwz r5, 0x20(r5)
    cmplwi r5, 0x0
    beq lbl_8008426C
    stb r3, 0x4(r5)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x20(r5)
    stb r3, 0x2(r5)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x20(r5)
    stb r4, 0x7(r5)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x20(r5)
    stb r4, 0x5(r5)
lbl_8008426C:
    lwz r5, lbl_80277108(r13)
    stb r3, 0x30(r5)
    lwz r3, lbl_80277108(r13)
    stb r4, 0x31(r3)
    blr
}

asm void fn_80084280() {
    nofralloc
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beqlr
    lwz r6, 0x20(r6)
    cmplwi r6, 0x0
    beq lbl_800842C0
    stb r3, 0x4(r6)
    lwz r6, lbl_80277108(r13)
    lwz r6, 0x20(r6)
    stb r3, 0x2(r6)
    lwz r6, lbl_80277108(r13)
    lwz r6, 0x20(r6)
    stb r4, 0x7(r6)
    lwz r6, lbl_80277108(r13)
    lwz r6, 0x20(r6)
    stb r4, 0x5(r6)
lbl_800842C0:
    lwz r6, lbl_80277108(r13)
    stb r3, 0x30(r6)
    lwz r3, lbl_80277108(r13)
    stb r4, 0x31(r3)
    lwz r3, lbl_80277108(r13)
    stb r5, 0x32(r3)
    blr
}

asm void fn_800842DC() {
    nofralloc
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beqlr
    lwz r0, 0x8(r4)
    or r0, r0, r3
    stw r0, 0x8(r4)
    blr
}

asm void fn_800842F8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r5, lbl_80277108(r13)
    cmplwi r5, 0x0
    beq lbl_80084348
    lwz r4, 0x8(r5)
    rlwinm. r0, r4, 0, 26, 27
    beq lbl_80084340
    and r0, r4, r3
    stw r0, 0x8(r5)
    lwz r3, lbl_80277108(r13)
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 26, 27
    bne lbl_80084348
    lbz r3, 0x33(r3)
    bl fn_80083F98
    b lbl_80084348
lbl_80084340:
    and r0, r4, r3
    stw r0, 0x8(r5)
lbl_80084348:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084358() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_800843A0
    lwz r0, 0x8(r4)
    rlwinm. r0, r0, 0, 26, 27
    beq lbl_8008439C
    stw r3, 0x8(r4)
    lwz r3, lbl_80277108(r13)
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 26, 27
    bne lbl_800843A0
    lbz r3, 0x33(r3)
    bl fn_80083F98
    b lbl_800843A0
lbl_8008439C:
    stw r3, 0x8(r4)
lbl_800843A0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800843B0() {
    nofralloc
    lwz r0, lbl_80277108(r13)
    cmplwi r0, 0x0
    beqlr
    clrlwi r0, r3, 24
    cmplwi r0, 0x2
    blt lbl_800843CC
    li r3, 0x0
lbl_800843CC:
    extrwi r10, r5, 8, 8
    li r8, 0x80
    divw r7, r8, r10
    extrwi r0, r5, 8, 16
    lis r9, lbl_8022B150@ha
    rlwinm r11, r3, 2, 22, 29
    addi r3, r9, lbl_8022B150@l
    stwx r4, r3, r11
    add r3, r3, r11
    divw r0, r8, r0
    stb r7, 0x8(r3)
    stb r0, 0x9(r3)
    stb r10, 0xa(r3)
    stb r5, 0xb(r3)
    stw r6, 0x10(r3)
    blr
}

asm void fn_8008440C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80084464
    lwz r3, 0x8(r4)
    li r0, 0x0
    clrlwi r3, r3, 1
    stw r3, 0x8(r4)
    lwz r4, lbl_80277108(r13)
    lwz r3, 0x28(r4)
    stw r3, 0x2c(r4)
    lwz r3, lbl_80277108(r13)
    lfs f0, 0x14(r3)
    stfs f0, 0xc(r3)
    lwz r3, lbl_80277108(r13)
    lfs f0, 0x18(r3)
    stfs f0, 0x10(r3)
    lwz r3, lbl_80277108(r13)
    stw r0, 0x1c(r3)
    bl clear_next_text_buffer_byte
lbl_80084464:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084474() {
    nofralloc
    li r0, 0x0
    stw r0, lbl_80277108(r13)
    blr
}

asm void fn_80084480() {
    nofralloc
    li r0, 0x0
    stw r0, lbl_80277108(r13)
    blr
}

asm void handle_tex_obj() {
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
    stmw r27, 0x8c(r1)
    mr. r27, r3
    mr r28, r4
    beq lbl_80084960
    cmplwi r28, 0x0
    beq lbl_80084960
    lbz r0, 0x8(r27)
    cmplwi r0, 0x0
    beq lbl_80084504
    bl fn_800849B4
    b lbl_80084960
lbl_80084504:
    lhz r3, 0x10(r27)
    bl get_texture_by_id
    cmplwi r3, 0x0
    beq lbl_8008453C
    lwz r4, 0x0(r3)
    lbz r5, 0x21(r27)
    subfc r0, r4, r5
    addze r0, r4
    subf r0, r0, r4
    andc r31, r5, r0
    extsh r0, r31
    slwi r4, r0, 2
    addi r0, r4, 0x4
    lwzx r29, r3, r0
lbl_8008453C:
    lha r4, 0x12(r27)
    extsh. r0, r4
    bne lbl_80084564
    cmplwi r3, 0x0
    beq lbl_80084564
    lwz r0, 0xc(r29)
    extsh r0, r0
    slwi r0, r0, 5
    extsh r30, r0
    b lbl_8008456C
lbl_80084564:
    slwi r0, r4, 5
    extsh r30, r0
lbl_8008456C:
    lha r4, 0x14(r27)
    extsh. r0, r4
    bne lbl_80084594
    cmplwi r3, 0x0
    beq lbl_80084594
    lwz r0, 0x10(r29)
    extsh r0, r0
    slwi r0, r0, 5
    extsh r29, r0
    b lbl_8008459C
lbl_80084594:
    slwi r0, r4, 5
    extsh r29, r0
lbl_8008459C:
    lfs f1, 0x24(r27)
    lfs f0, lbl_802792C0(r2)
    fcmpu cr0, f1, f0
    beq lbl_80084960
    extsh. r0, r30
    beq lbl_80084960
    extsh. r0, r29
    beq lbl_80084960
    lbz r4, 0x9(r27)
    extsh r5, r31
    lbz r6, 0x22(r27)
    lbz r7, 0x23(r27)
    bl fn_80085D44
    lwz r0, 0x4(r27)
    clrlwi r3, r0, 16
    bl fn_80085838
    lwz r0, 0x4(r27)
    clrlwi. r3, r0, 24
    beq lbl_800845F4
    li r4, -0x1
    bl fn_80085578
    b lbl_8008460C
lbl_800845F4:
    lwz r0, lbl_802770F0(r13)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8008460C
    li r3, 0x16
    li r4, 0x1
    bl fn_80085578
lbl_8008460C:
    addi r3, r1, 0x8
    bl PSMTXIdentity
    addi r3, r1, 0x38
    bl PSMTXIdentity
    lwz r3, 0x4(r27)
    rlwinm. r0, r3, 0, 20, 22
    beq lbl_800846E4
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_80084664
    lfs f1, 0x28(r27)
    lfs f0, lbl_802792C0(r2)
    fcmpu cr0, f1, f0
    beq lbl_80084664
    lfs f0, lbl_80279304(r2)
    addi r3, r1, 0x8
    li r4, 0x78
    fmuls f1, f0, f1
    bl PSMTXRotRad
    addi r3, r1, 0x38
    addi r4, r1, 0x8
    mr r5, r3
    bl PSMTXConcat
lbl_80084664:
    lwz r0, 0x4(r27)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_800846A4
    lfs f1, 0x2c(r27)
    lfs f0, lbl_802792C0(r2)
    fcmpu cr0, f1, f0
    beq lbl_800846A4
    lfs f0, lbl_80279304(r2)
    addi r3, r1, 0x8
    li r4, 0x79
    fmuls f1, f0, f1
    bl PSMTXRotRad
    addi r3, r1, 0x38
    addi r4, r1, 0x8
    mr r5, r3
    bl PSMTXConcat
lbl_800846A4:
    lwz r0, 0x4(r27)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_800846E4
    lfs f1, 0x30(r27)
    lfs f0, lbl_802792C0(r2)
    fcmpu cr0, f1, f0
    beq lbl_800846E4
    lfs f0, lbl_80279304(r2)
    addi r3, r1, 0x8
    li r4, 0x7a
    fmuls f1, f0, f1
    bl PSMTXRotRad
    addi r3, r1, 0x38
    addi r4, r1, 0x8
    mr r5, r3
    bl PSMTXConcat
lbl_800846E4:
    lfs f0, lbl_80279300(r2)
    lfs f1, 0x24(r27)
    fcmpu cr0, f0, f1
    beq lbl_80084714
    fmr f2, f1
    addi r3, r1, 0x8
    fmr f3, f1
    bl PSMTXScale
    addi r3, r1, 0x38
    addi r4, r1, 0x8
    mr r5, r3
    bl PSMTXConcat
lbl_80084714:
    mr r3, r28
    addi r4, r1, 0x8
    bl HSD_CObjGetViewingMtx
    lwz r0, 0x4(r27)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800847A0
    mr r3, r28
    bl HSD_CObjGetFar
    lha r0, 0xe(r27)
    lis r5, 0x4330
    lfs f0, lbl_802792E0(r2)
    addi r3, r1, 0x38
    xoris r0, r0, 0x8000
    lha r6, 0xa(r27)
    lha r4, 0xc(r27)
    fsubs f0, f1, f0
    stw r0, 0x7c(r1)
    xoris r6, r6, 0x8000
    xoris r0, r4, 0x8000
    lfd f4, lbl_802792B8(r2)
    stw r5, 0x78(r1)
    fneg f1, f0
    lfd f0, 0x78(r1)
    stw r6, 0x6c(r1)
    fsubs f0, f0, f4
    stw r5, 0x68(r1)
    lfd f2, 0x68(r1)
    fadds f3, f1, f0
    stw r0, 0x74(r1)
    fsubs f1, f2, f4
    stw r5, 0x70(r1)
    lfd f0, 0x70(r1)
    fsubs f2, f0, f4
    bl fn_800880D4
    b lbl_800847F8
lbl_800847A0:
    lha r6, 0xa(r27)
    lis r5, 0x4330
    lha r4, 0xc(r27)
    addi r3, r1, 0x38
    lha r0, 0xe(r27)
    xoris r6, r6, 0x8000
    xoris r4, r4, 0x8000
    stw r6, 0x7c(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_802792B8(r2)
    stw r5, 0x78(r1)
    lfd f0, 0x78(r1)
    stw r4, 0x74(r1)
    fsubs f1, f0, f3
    stw r5, 0x70(r1)
    lfd f0, 0x70(r1)
    stw r0, 0x6c(r1)
    fsubs f2, f0, f3
    stw r5, 0x68(r1)
    lfd f0, 0x68(r1)
    fsubs f3, f0, f3
    bl fn_800880D4
lbl_800847F8:
    addi r3, r1, 0x8
    addi r4, r1, 0x38
    mr r5, r3
    bl PSMTXConcat
    addi r3, r1, 0x8
    addi r4, r1, 0x38
    bl fn_800880B8
    addi r3, r1, 0x38
    li r4, 0x0
    bl GXLoadPosMtxImm
    lwz r4, 0x4(r27)
    rlwinm. r0, r4, 0, 15, 15
    beq lbl_80084840
    mr r31, r30
    mr r28, r29
    li r29, 0x0
    li r30, 0x0
    b lbl_80084894
lbl_80084840:
    rlwinm. r0, r4, 0, 23, 23
    beq lbl_8008488C
    extsh r5, r30
    extsh r6, r29
    srwi r0, r5, 31
    add r3, r0, r5
    srwi r0, r6, 31
    srawi r3, r3, 1
    add r0, r0, r6
    srawi r0, r0, 1
    neg r3, r3
    neg r0, r0
    extsh r31, r3
    extsh r28, r0
    add r3, r31, r5
    add r0, r28, r6
    extsh r30, r3
    extsh r29, r0
    b lbl_80084894
lbl_8008488C:
    li r28, 0x0
    li r31, 0x0
lbl_80084894:
    rlwinm. r0, r4, 0, 19, 19
    beq lbl_800848CC
    lwz r3, 0x1c(r27)
    cmplwi r3, 0x0
    beq lbl_800848CC
    lfs f31, 0x0(r3)
    lfs f30, 0x4(r3)
    lfs f29, 0x8(r3)
    lfs f28, 0xc(r3)
    lfs f27, 0x10(r3)
    lfs f26, 0x14(r3)
    lfs f25, 0x18(r3)
    lfs f24, 0x1c(r3)
    b lbl_800848EC
lbl_800848CC:
    lfs f31, lbl_802792C0(r2)
    lfs f29, lbl_80279300(r2)
    fmr f30, f31
    fmr f28, f31
    fmr f27, f29
    fmr f26, f29
    fmr f25, f31
    fmr f24, f29
lbl_800848EC:
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    lis r3, 0xcc01
    sth r31, -0x8000(r3)
    sth r28, -0x8000(r3)
    lwz r0, 0x18(r27)
    stw r0, -0x8000(r3)
    stfs f31, -0x8000(r3)
    stfs f30, -0x8000(r3)
    sth r30, -0x8000(r3)
    sth r28, -0x8000(r3)
    lwz r0, 0x18(r27)
    stw r0, -0x8000(r3)
    stfs f29, -0x8000(r3)
    stfs f28, -0x8000(r3)
    sth r30, -0x8000(r3)
    sth r29, -0x8000(r3)
    lwz r0, 0x18(r27)
    stw r0, -0x8000(r3)
    stfs f27, -0x8000(r3)
    stfs f26, -0x8000(r3)
    sth r31, -0x8000(r3)
    sth r29, -0x8000(r3)
    lwz r0, 0x18(r27)
    stw r0, -0x8000(r3)
    stfs f25, -0x8000(r3)
    stfs f24, -0x8000(r3)
lbl_80084960:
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
    lmw r27, 0x8c(r1)
    lwz r0, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_800849B4() {
    nofralloc
    blr
}

asm void do_nothing() {
    nofralloc
    blr
}

asm void fn_800849BC() {
    nofralloc
    blr
}

asm void fn_800849C0() {
    nofralloc
    li r0, 0x0
    stw r0, lbl_802770FC(r13)
    blr
}

asm void fn_800849CC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, lbl_802770FC(r13)
    bl fn_80084DA0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800849F4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    mr r31, r3
    mr r4, r31
    lwz r3, lbl_802770FC(r13)
    bl fn_80084F5C
    rlwinm. r0, r31, 0, 22, 22
    beq lbl_80084A34
    fmr f1, f31
    lwz r3, lbl_802770FC(r13)
    li r4, 0x78
    bl fn_80084E64
lbl_80084A34:
    rlwinm. r0, r31, 0, 21, 21
    beq lbl_80084A4C
    fmr f1, f31
    lwz r3, lbl_802770FC(r13)
    li r4, 0x79
    bl fn_80084E64
lbl_80084A4C:
    rlwinm. r0, r31, 0, 20, 20
    beq lbl_80084A64
    fmr f1, f31
    lwz r3, lbl_802770FC(r13)
    li r4, 0x7a
    bl fn_80084E64
lbl_80084A64:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80084A7C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x7a
    stw r0, 0x14(r1)
    lwz r3, lbl_802770FC(r13)
    bl fn_80084E64
    lwz r3, lbl_802770FC(r13)
    li r4, 0x800
    bl fn_80084F5C
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084AB0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802770FC(r13)
    bl fn_80084EC8
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_alpha() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, lbl_802770FC(r13)
    bl _set_alpha
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_rgb() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r7, r3
    mr r6, r5
    stw r0, 0x14(r1)
    mr r0, r4
    mr r4, r7
    lwz r3, lbl_802770FC(r13)
    mr r5, r0
    bl _set_rgb
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_rgba() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, lbl_802770FC(r13)
    bl _set_rgba
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_tex_stretch() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r5, r4
    stw r0, 0x14(r1)
    mr r0, r3
    mr r4, r0
    lwz r3, lbl_802770FC(r13)
    bl _set_tex_stretch
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084B8C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, lbl_802770FC(r13)
    bl fn_80084F38
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084BB4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r5, r4
    stw r0, 0x14(r1)
    mr r0, r3
    mr r4, r0
    lwz r3, lbl_802770FC(r13)
    bl fn_80084F48
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084BE4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, lbl_802770FC(r13)
    bl fn_80084F9C
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084C0C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, lbl_802770FC(r13)
    bl fn_80084F5C
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084C34() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, lbl_802770FC(r13)
    bl fn_80084F74
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084C5C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, lbl_802770FC(r13)
    bl fn_80084F8C
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084C84() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r7, r3
    mr r6, r5
    stw r0, 0x14(r1)
    mr r0, r4
    mr r4, r7
    lwz r3, lbl_802770FC(r13)
    mr r5, r0
    bl fn_80084FAC
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void init_tpl3() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    mr r3, r4
    li r4, 0x0
    bl init_hsd_texture_obj
    stw r3, lbl_802770FC(r13)
    mr r4, r31
    bl set_tex_id
    lwz r3, lbl_802770FC(r13)
    lis r4, 0x1
    bl fn_80084F8C
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void init_tpl2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    mr r3, r4
    li r4, 0x0
    bl init_hsd_texture_obj
    stw r3, lbl_802770FC(r13)
    mr r4, r31
    bl set_tex_id
    lwz r3, lbl_802770FC(r13)
    li r4, 0x100
    bl fn_80084F8C
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void init_tpl() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    mr r3, r4
    li r4, 0x0
    bl init_hsd_texture_obj
    stw r3, lbl_802770FC(r13)
    mr r4, r31
    bl set_tex_id
    lwz r3, lbl_802770FC(r13)
    li r4, 0x0
    bl fn_80084F8C
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084DA0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_80084E4C
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_80084E48
    li r3, 0x20
    li r4, 0x0
    bl fn_8008515C
    stw r3, 0x1c(r30)
    lwz r3, 0x1c(r30)
    cmplwi r3, 0x0
    beq lbl_80084E4C
    lfs f0, 0x0(r31)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r31)
    lwz r3, 0x1c(r30)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r31)
    lwz r3, 0x1c(r30)
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r31)
    lwz r3, 0x1c(r30)
    stfs f0, 0xc(r3)
    lfs f0, 0x10(r31)
    lwz r3, 0x1c(r30)
    stfs f0, 0x10(r3)
    lfs f0, 0x14(r31)
    lwz r3, 0x1c(r30)
    stfs f0, 0x14(r3)
    lfs f0, 0x18(r31)
    lwz r3, 0x1c(r30)
    stfs f0, 0x18(r3)
    lfs f0, 0x1c(r31)
    lwz r3, 0x1c(r30)
    stfs f0, 0x1c(r3)
    b lbl_80084E4C
lbl_80084E48:
    stw r31, 0x1c(r30)
lbl_80084E4C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80084E64() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    extsb r0, r4
    cmpwi r0, 0x78
    beq lbl_80084EB0
    bge lbl_80084EA0
    cmpwi r0, 0x59
    beq lbl_80084EB8
    bge lbl_80084E94
    cmpwi r0, 0x58
    bge lbl_80084EB0
    blr
lbl_80084E94:
    cmpwi r0, 0x5b
    bgelr
    b lbl_80084EC0
lbl_80084EA0:
    cmpwi r0, 0x7a
    beq lbl_80084EC0
    bgelr
    b lbl_80084EB8
lbl_80084EB0:
    stfs f1, 0x28(r3)
    blr
lbl_80084EB8:
    stfs f1, 0x2c(r3)
    blr
lbl_80084EC0:
    stfs f1, 0x30(r3)
    blr
}

asm void fn_80084EC8() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stfs f1, 0x24(r3)
    blr
}

asm void _set_alpha() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r0, 0x18(r3)
    rlwimi r4, r0, 0, 0, 23
    stw r4, 0x18(r3)
    blr
}

asm void _set_rgb() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    rlwinm r0, r5, 16, 8, 15
    lwz r5, 0x18(r3)
    rlwimi r0, r4, 24, 0, 7
    rlwimi r0, r6, 8, 16, 23
    rlwimi r0, r5, 0, 24, 31
    stw r0, 0x18(r3)
    blr
}

asm void _set_rgba() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stw r4, 0x18(r3)
    blr
}

asm void _set_tex_stretch() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    sth r4, 0x12(r3)
    sth r5, 0x14(r3)
    blr
}

asm void fn_80084F38() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    sth r4, 0xe(r3)
    blr
}

asm void fn_80084F48() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    sth r4, 0xa(r3)
    sth r5, 0xc(r3)
    blr
}

asm void fn_80084F5C() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r0, 0x4(r3)
    or r0, r0, r4
    stw r0, 0x4(r3)
    blr
}

asm void fn_80084F74() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r0, 0x4(r3)
    and r0, r0, r4
    stw r0, 0x4(r3)
    blr
}

asm void fn_80084F8C() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stw r4, 0x4(r3)
    blr
}

asm void fn_80084F9C() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stb r4, 0x9(r3)
    blr
}

asm void fn_80084FAC() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stb r4, 0x21(r3)
    stb r5, 0x22(r3)
    stb r6, 0x23(r3)
    blr
}

asm void set_tex_id() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    sth r4, 0x10(r3)
    blr
}

asm void fn_80084FD4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
lbl_80084FE8:
    mr r3, r31
    bl fn_80085010
    addi r31, r31, 0x1
    cmpwi r31, 0x8
    blt lbl_80084FE8
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80085010() {
    nofralloc
    cmplwi r3, 0x7
    ble lbl_8008501C
    li r3, 0x7
lbl_8008501C:
    lis r4, lbl_8022B168@ha
    slwi r3, r3, 2
    addi r0, r4, lbl_8022B168@l
    li r4, 0x0
    add r3, r0, r3
    stw r4, 0x2c(r3)
    stw r4, 0xc(r3)
    blr
}

asm void init_hsd_texture_obj() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r5, r5, lbl_8022342C@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r0, 0x3c(r5)
    cmpwi r0, 0x0
    beq lbl_80085074
    li r3, 0x0
    b lbl_80085140
lbl_80085074:
    cmplwi r3, 0x7
    ble lbl_80085080
    li r3, 0x7
lbl_80085080:
    lis r4, lbl_8022B168@ha
    slwi r30, r3, 2
    addi r0, r4, lbl_8022B168@l
    add r31, r0, r30
    lwzu r0, 0x2c(r31)
    cmplwi r0, 0x0
    beq lbl_800850B4
    li r3, 0x34
    li r4, 0x1
    bl fn_8008515C
    lwz r4, 0x0(r31)
    stw r3, 0x0(r4)
    b lbl_800850D0
lbl_800850B4:
    li r3, 0x34
    li r4, 0x1
    bl fn_8008515C
    lis r4, lbl_8022B168@ha
    addi r0, r4, lbl_8022B168@l
    add r4, r0, r30
    stw r3, 0xc(r4)
lbl_800850D0:
    cmplwi r3, 0x0
    beq lbl_80085140
    stw r3, 0x0(r31)
    li r4, 0x0
    cmplwi r29, 0x0
    stw r4, 0x0(r3)
    stw r4, 0x4(r3)
    stb r4, 0x8(r3)
    bne lbl_80085140
    stb r4, 0x9(r3)
    li r0, -0x1
    lfs f1, lbl_80279300(r2)
    sth r4, 0xe(r3)
    lfs f0, lbl_802792C0(r2)
    sth r4, 0xc(r3)
    sth r4, 0xa(r3)
    sth r4, 0x10(r3)
    sth r4, 0x14(r3)
    sth r4, 0x12(r3)
    stw r0, 0x18(r3)
    stw r4, 0x1c(r3)
    stb r4, 0x23(r3)
    stb r4, 0x22(r3)
    stb r4, 0x21(r3)
    stfs f1, 0x24(r3)
    stfs f0, 0x28(r3)
    stfs f0, 0x2c(r3)
    stfs f0, 0x30(r3)
lbl_80085140:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8008515C() {
    nofralloc
    lis r5, lbl_8022B140@ha
    addi r5, r5, lbl_8022B140@l
    lwz r6, 0x4(r5)
    lwz r0, 0x0(r5)
    add r3, r6, r3
    subf r0, r0, r3
    cmplwi r0, 0x8000
    ble lbl_80085184
    li r3, 0x0
    blr
lbl_80085184:
    cmplwi r4, 0x0
    stw r3, 0x4(r5)
    mr r3, r6
    stw r0, 0x8(r5)
    beqlr
    lwz r4, 0xc(r5)
    addi r0, r4, 0x1
    stw r0, 0xc(r5)
    blr
}

#else
/* RKO (27/09/26 15:28) — T5.38: C del port, escrito desde el asm. El dibujo con GX (handle_tex_obj, fn_80083E70) queda para F7. */
#include "game/game.h"

/* objeto 2D (0x34 B, del búfer lbl_8022B140): uno por cuadro a dibujar este frame, encadenado en su capa */
typedef struct DISC_STRUCT TexObj {
    u32 next;                  /* 0x00 siguiente de la capa */
    u32 flags;                 /* 0x04 0x100 centrado, 0x200/0x400/0x800 giro x/y/z, 0x1000 uv propias, 0x2000 copiar uv,
                                *      0x4000 z desde el plano lejano, 0x10000 esquina */
    u8 hidden;                 /* 0x08 */
    u8 blend;                  /* 0x09 */
    s16 x, y, z;               /* 0x0A */
    s16 tex_id;                /* 0x10 */
    s16 w, h;                  /* 0x12 0 = tamaño de la textura */
    u8 pad16[2];
    u32 rgba;                  /* 0x18 */
    u32 uv;                    /* 0x1C 8 floats */
    u8 pad20;
    u8 tex_idx;                /* 0x21 */
    u8 unk22, unk23;           /* 0x22 */
    f32 scale;                 /* 0x24 */
    f32 rot[3];                /* 0x28 */
} TexObj;
GMEM_ASSERT_SIZE(TexObj, 0x34);

typedef struct DISC_STRUCT Tex2dBuf {
    u32 base, cur, used, count;
} Tex2dBuf;

extern Tex2dBuf lbl_8022B140;       /* búfer de 0x8000 B */
extern u8 lbl_8022B150[];           /* 2 fuentes: tex[2] +0, (ancho, alto, columnas, sin rejilla)[2] +8, extra[2] +0x10 */
extern u8 lbl_8022B168[];           /* registro de texturas: capas head[8] +0xC, tail[8] +0x2C */
extern gu32 lbl_802770FC;           /* objeto 2D en curso */
extern gu32 lbl_80277108;           /* texto en curso */
extern gs32 lbl_80277120;
extern gf32 lbl_80279300;           /* 1.0 */
extern gf32 lbl_802792C0;           /* 0.0 */
void fn_80085578(u8 a, s32 b);
void fn_80085D44(u32 tex, s32 a, u8 r, u8 g, u8 b);
void clear_next_text_buffer_byte(void* t);

#define CUR() DP(TexObj, lbl_802770FC.v)
#define TXT() DP(u8, lbl_80277108.v)
#define B8(p, o) (((u8*)(p))[o])
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define QUAD() DP(u8, U32(TXT(), 0x20))
#define FONT(i) (lbl_8022B150 + (i) * 4)

void* fn_8008515C(s32 size, u32 count);
TexObj* init_hsd_texture_obj(u32 layer, u32 keep);

void fn_80083F4C(u8 a) { fn_80085578(a, -1); }

void fn_80083F74(u8 r, u8 g, u8 b) {
    if (TXT() == NULL) return;
    B8(TXT(), 0x35) = r;
    B8(TXT(), 0x36) = g;
    B8(TXT(), 0x37) = b;
}

/* fuente del texto en curso (0 o 1) */
void fn_80083F98(u8 font) {
    if (TXT() == NULL) return;
    if (font >= 2) font = 0;
    B8(TXT(), 0x33) = font;
    fn_80085D44(U32(FONT(font), 0), 0x10, B8(TXT(), 0x35), B8(TXT(), 0x36), B8(TXT(), 0x37));
    lbl_80277120.v = 0;
}

/* uv del carácter c en la rejilla de la fuente */
void fn_80084004(u8 c) {
    u8 *q, *f;

    if (TXT() == NULL || (q = QUAD()) == NULL) return;
    f = FONT(B8(TXT(), 0x33));
    if (f[0xB] != 0) {
        q[0x12] = q[0xC] = q[0xF] = q[0xD] = 0;
        q[0x10] = q[0xE] = q[0x13] = q[0x11] = 0x80;
        fn_80085D44(U32(FONT(B8(TXT(), 0x33)), 0), 0x10, B8(TXT(), 0x35), c, B8(TXT(), 0x37));
        return;
    }
    {
        s32 cols = f[0xA];
        s32 row = (s32)c / cols;
        u8 col = (u8)(c - row * cols);
        u8 r = (u8)row;

        f = FONT(B8(TXT(), 0x33));
        q[0x12] = q[0xC] = (u8)(col * f[8]);
        q[0x10] = q[0xE] = (u8)((col + 1) * f[8]);
        q[0xF] = q[0xD] = (u8)(r * f[9]);
        q[0x13] = q[0x11] = (u8)((r + 1) * f[9]);
    }
}

void fn_8008419C(s32 a) {
    if (TXT() != NULL && QUAD() != NULL) U32(QUAD(), 8) = (a & 0xFF) | (U32(QUAD(), 8) & 0xFFFFFF00);
}

void fn_800841C4(s32 r, s32 g, s32 b) {
    if (TXT() != NULL && QUAD() != NULL)
        U32(QUAD(), 8) = ((u32)r << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (U32(QUAD(), 8) & 0xFF);
}

void fn_800841F8(u32 rgba) {
    if (TXT() != NULL && QUAD() != NULL) U32(QUAD(), 8) = rgba;
}

void fn_80084218(u8 a) {
    if (TXT() != NULL) B8(TXT(), 0x32) = a;
}

void fn_8008422C(u8 a, u8 b) {
    if (TXT() == NULL) return;
    if (QUAD() != NULL) {
        B8(QUAD(), 4) = a;
        B8(QUAD(), 2) = a;
        B8(QUAD(), 7) = b;
        B8(QUAD(), 5) = b;
    }
    B8(TXT(), 0x30) = a;
    B8(TXT(), 0x31) = b;
}

void fn_80084280(u8 a, u8 b, u8 c) {
    if (TXT() == NULL) return;
    if (QUAD() != NULL) {
        B8(QUAD(), 4) = a;
        B8(QUAD(), 2) = a;
        B8(QUAD(), 7) = b;
        B8(QUAD(), 5) = b;
    }
    B8(TXT(), 0x30) = a;
    B8(TXT(), 0x31) = b;
    B8(TXT(), 0x32) = c;
}

void fn_800842DC(s32 f) {
    if (TXT() != NULL) U32(TXT(), 8) |= f;
}

/* máscara de flags del texto; al apagar 0x30 vuelve a la fuente */
void fn_800842F8(s32 mask) {
    if (TXT() == NULL) return;
    if (U32(TXT(), 8) & 0x30) {
        U32(TXT(), 8) &= mask;
        if (!(U32(TXT(), 8) & 0x30)) fn_80083F98(B8(TXT(), 0x33));
    } else {
        U32(TXT(), 8) &= mask;
    }
}

void fn_80084358(s32 f) {
    if (TXT() == NULL) return;
    if (U32(TXT(), 8) & 0x30) {
        U32(TXT(), 8) = f;
        if (!(U32(TXT(), 8) & 0x30)) fn_80083F98(B8(TXT(), 0x33));
    } else {
        U32(TXT(), 8) = f;
    }
}

/* fuente i: textura, rejilla (flags: columnas << 16 | filas << 8 | sin rejilla) y extra */
void fn_800843B0(s32 idx, void* tex, u32 flags, void* extra) {
    u8 i = (u8)idx;
    u8* f;
    s32 cols, rows;

    if (TXT() == NULL) return;
    if (i >= 2) i = 0;
    cols = (flags >> 16) & 0xFF;
    rows = (flags >> 8) & 0xFF;
    f = FONT(i);
    U32(f, 0) = GADDR(tex);
    f[8] = (u8)(0x80 / cols);
    f[9] = (u8)(0x80 / rows);
    f[0xA] = (u8)cols;
    f[0xB] = (u8)flags;
    U32(f, 0x10) = GADDR(extra);
}

/* reiniciar el texto en curso (cada escena) */
void fn_8008440C(void) {
    u8* t = TXT();

    if (t == NULL) return;
    U32(t, 8) &= 0x7FFFFFFF;
    U32(t, 0x2C) = U32(t, 0x28);
    ((gf32*)(t + 0xC))->v = ((gf32*)(t + 0x14))->v;
    ((gf32*)(t + 0x10))->v = ((gf32*)(t + 0x18))->v;
    U32(t, 0x1C) = 0;
    clear_next_text_buffer_byte(t);
}

void fn_80084474(void) { lbl_80277108.v = 0; }
void fn_80084480(void) { lbl_80277108.v = 0; }

/* RKO (04/10/26 09:18) — T5.53: handle_tex_obj, dibujo de un objeto 2D con GX, desde el asm:
 *   1. Oculto (+0x8): fn_800849B4 (vacía). Textura del registro por tex_id (lhz); entrada tex_idx (0 si no existe).
 *      Tamaño w/h del objeto o, si es 0, el de la entrada (palabras +0xC/+0x10 con extsh), en 1/32 de píxel (<< 5).
 *      Escala 0 (fcmpu: NaN dibuja) o tamaño 0: nada.
 *   2. Textura y TEV (fn_80085D44, fn_80085838 con los 16 bits bajos de flags), mezcla: byte bajo de flags, o
 *      fn_80085578(0x16, 1) si nadie la fijó (bit 0x80 de lbl_802770F0).
 *   3. Matriz: giros x/y/z (flags 0x200/0x400/0x800, ángulo ≠ 0, en grados × lbl_80279304 con fmuls), escala ≠ 1,
 *      traslación (x, y, z) o, con 0x4000, z = z - (lejano - 128) del CObj; vista del CObj por delante.
 *   4. Cuadro de 4 vértices (GX_QUADS, formato 0): posición s16, color u32 (rgba, releído) y uv f32. Esquina en el
 *      origen (flags 0x10000, con los vértices al revés), centrado (0x100, mitades con división entera) o desde 0.
 *      uv propias con 0x1000 y puntero; si no, (0,0) (1,0) (1,1) (0,1).
 * La FIFO de GX (0xCC008000) no existe en el port: las escrituras van a tex2d_fifo_* (sin efecto hasta F7). Sin
 * textura, el asm pasa a fn_80085D44 el r31 del llamador como índice (no lo usa con tex = 0): aquí, 0.
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.7 los tex2d_fifo_* llaman a gxfifo_* y escriben la FIFO del port
 * (include/guest/gxfifo.h), que leen gxdec, el volcado .dff (SCON4_GXFIFO_DFF) y dffview; ya no van «sin efecto». */
#include "guest/ppcfp.h"
struct HSD_CObj;
extern gu32 lbl_802770F0;           /* estado GX sucio del dibujo 2D (code_800854d0.c) */
extern const gf32 lbl_80279304;     /* grados → radianes */
extern const gf32 lbl_802792E0;     /* 128.0 */
void* get_texture_by_id(u16 id);
void fn_80085838(u16 x);
void PSMTXIdentity(f32* m);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXScale(f32* m, f32 x, f32 y, f32 z);
void PSMTXRotRad(f32* m, char axis, f32 rad);
void HSD_CObjGetViewingMtx(void* c, f32* m);
f32 HSD_CObjGetFar(struct HSD_CObj* c);
void fn_800880D4(f32* m, f32 x, f32 y, f32 z);
void fn_800880B8(f32* src, f32* dst);
void GXLoadPosMtxImm(f32 (*mtx)[4], u32 id);
void GXBegin(int type, int vtxfmt, u16 nverts);
void fn_800849B4(void);

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void tex2d_fifo_s16(s16 v) { gxfifo_s16(v); }
static void tex2d_fifo_u32(u32 v) { gxfifo_u32(v); }
static void tex2d_fifo_f32(f32 v) { gxfifo_f32(v); }

static void tex2d_vtx(TexObj* o, s16 x, s16 y, f32 s, f32 t) {
    tex2d_fifo_s16(x);
    tex2d_fifo_s16(y);
    tex2d_fifo_u32(o->rgba);
    tex2d_fifo_f32(s);
    tex2d_fifo_f32(t);
}

void handle_tex_obj(TexObj* o, void* cobj) {
    u8* tx;
    u32 ent = 0;                    /* r29: la entrada solo se lee si hace falta su tamaño */
    u32 sel = 0;                    /* r31 */
    s16 w, h;                       /* r30, r29 */
    s16 xa, ya, xb, yb;             /* r31, r28, r30, r29 al dibujar */
    f32 uv[8];
    f32 m[3][4] __attribute__((aligned(8)));   /* sp+0x8 */
    f32 v[3][4] __attribute__((aligned(8)));   /* sp+0x38 */
    u32 fl;

    if (o == NULL || cobj == NULL) return;
    if (o->hidden != 0) {
        fn_800849B4();
        return;
    }
    tx = (u8*)get_texture_by_id((u16)o->tex_id);
    if (tx != NULL) {
        u32 n = U32(tx, 0);

        sel = (u32)o->tex_idx < n ? (u32)o->tex_idx : 0;
        ent = U32(tx, (s32)(s16)sel * 4 + 4);
    }
    if (o->w == 0 && tx != NULL) w = (s16)((u32)(s32)(s16)U32(DP(u8, ent), 0xC) << 5);
    else w = (s16)((u32)(s32)o->w << 5);
    if (o->h == 0 && tx != NULL) h = (s16)((u32)(s32)(s16)U32(DP(u8, ent), 0x10) << 5);
    else h = (s16)((u32)(s32)o->h << 5);
    if (o->scale == lbl_802792C0.v) return;
    if (w == 0 || h == 0) return;
    fn_80085D44(GADDR(tx), o->blend, (u8)(s16)sel, o->unk22, o->unk23);
    fn_80085838((u16)o->flags);
    if ((o->flags & 0xFF) != 0) {
        fn_80085578((u8)o->flags, -1);
    } else if (!(lbl_802770F0.v & 0x80)) {
        fn_80085578(0x16, 1);
    }
    PSMTXIdentity(&m[0][0]);
    PSMTXIdentity(&v[0][0]);
    if (o->flags & 0xE00) {
        if ((o->flags & 0x200) && o->rot[0] != lbl_802792C0.v) {
            PSMTXRotRad(&m[0][0], 'x', PPC_FMULS(lbl_80279304.v, o->rot[0]));
            PSMTXConcat(&v[0][0], &m[0][0], &v[0][0]);
        }
        if ((o->flags & 0x400) && o->rot[1] != lbl_802792C0.v) {
            PSMTXRotRad(&m[0][0], 'y', PPC_FMULS(lbl_80279304.v, o->rot[1]));
            PSMTXConcat(&v[0][0], &m[0][0], &v[0][0]);
        }
        if ((o->flags & 0x800) && o->rot[2] != lbl_802792C0.v) {
            PSMTXRotRad(&m[0][0], 'z', PPC_FMULS(lbl_80279304.v, o->rot[2]));
            PSMTXConcat(&v[0][0], &m[0][0], &v[0][0]);
        }
    }
    if (lbl_80279300.v != o->scale) {
        f32 s = o->scale;

        PSMTXScale(&m[0][0], s, s, s);
        PSMTXConcat(&v[0][0], &m[0][0], &v[0][0]);
    }
    HSD_CObjGetViewingMtx(cobj, &m[0][0]);
    if (o->flags & 0x4000) {
        f32 d = HSD_CObjGetFar((struct HSD_CObj*)cobj) - lbl_802792E0.v;
        f32 nd = -d;

        fn_800880D4(&v[0][0], (f32)o->x, (f32)o->y, nd + (f32)o->z);
    } else {
        fn_800880D4(&v[0][0], (f32)o->x, (f32)o->y, (f32)o->z);
    }
    PSMTXConcat(&m[0][0], &v[0][0], &m[0][0]);
    fn_800880B8(&m[0][0], &v[0][0]);
    GXLoadPosMtxImm(v, 0);
    fl = o->flags;
    if (fl & 0x10000) {
        xa = w;
        ya = h;
        yb = 0;
        xb = 0;
    } else if (fl & 0x100) {
        s32 hw = -((s32)w / 2), hh = -((s32)h / 2);

        xa = (s16)hw;
        ya = (s16)hh;
        xb = (s16)(xa + w);
        yb = (s16)(ya + h);
    } else {
        ya = 0;
        xa = 0;
        xb = w;
        yb = h;
    }
    if ((fl & 0x1000) && o->uv != 0) {
        const gf32* u = DP(const gf32, o->uv);
        s32 k;

        for (k = 0; k < 8; k++) uv[k] = u[k].v;
    } else {
        uv[0] = lbl_802792C0.v;
        uv[2] = lbl_80279300.v;
        uv[1] = uv[0];
        uv[3] = uv[0];
        uv[4] = uv[2];
        uv[5] = uv[2];
        uv[6] = uv[0];
        uv[7] = uv[2];
    }
    GXBegin(0x80, 0, 4);
    tex2d_vtx(o, xa, ya, uv[0], uv[1]);
    tex2d_vtx(o, xb, ya, uv[2], uv[3]);
    tex2d_vtx(o, xb, yb, uv[4], uv[5]);
    tex2d_vtx(o, xa, yb, uv[6], uv[7]);
}

/* RKO (08/10/26 14:07) — T5.54: fn_80083E70, el cuadro de un glifo (lo dibujan fn_80080D68 y el texto de
 * code_8007f7e0.c), desde el asm: GX_QUADS (0x80) con el formato 0 y 4 vértices; cada uno lleva su posición (2 bytes de
 * +0/+2/+4/+6), el color u32 de +0x8 (el asm lo relee en cada vértice) y su coordenada de textura (2 bytes de
 * +0xC/+0xE/+0x10/+0x12). Todo va a la FIFO (tex2d_fifo_*; desde T7.7, al escritor de guest/gxfifo.h). */
static void tex2d_fifo_u8(u8 v) { gxfifo_u8(v); }

void fn_80083E70(void* v) {
    u8* q = (u8*)v;
    s32 i;

    GXBegin(0x80, 0, 4);
    for (i = 0; i < 4; i++) {
        tex2d_fifo_u8(q[2 * i]);
        tex2d_fifo_u8(q[2 * i + 1]);
        tex2d_fifo_u32(((gu32*)(q + 8))->v);
        tex2d_fifo_u8(q[0xC + 2 * i]);
        tex2d_fifo_u8(q[0xD + 2 * i]);
    }
}

void fn_800849B4(void) {}
void do_nothing(void) {}
void fn_800849BC(void) {}
void fn_800849C0(void) { lbl_802770FC.v = 0; }

void fn_80084DA0(TexObj* o, void* uv);
void fn_80084E64(TexObj* o, s8 axis, f32 v);
void fn_80084EC8(TexObj* o, f32 v);
void _set_alpha(TexObj* o, s32 a);
void _set_rgb(TexObj* o, s32 r, s32 g, s32 b);
void _set_rgba(TexObj* o, u32 c);
void _set_tex_stretch(TexObj* o, s16 w, s16 h);
void fn_80084F38(TexObj* o, s16 z);
void fn_80084F48(TexObj* o, s16 x, s16 y);
void fn_80084F5C(TexObj* o, s32 f);
void fn_80084F74(TexObj* o, s32 f);
void fn_80084F8C(TexObj* o, s32 f);
void fn_80084F9C(TexObj* o, u8 b);
void fn_80084FAC(TexObj* o, u8 a, u8 b, u8 c);
void set_tex_id(TexObj* o, s16 id);

/* API sobre el objeto en curso */
void fn_800849CC(void* uv) { fn_80084DA0(CUR(), uv); }

void fn_800849F4(s32 f, f32 v) {
    fn_80084F5C(CUR(), f);
    if (f & 0x200) fn_80084E64(CUR(), 0x78, v);
    if (f & 0x400) fn_80084E64(CUR(), 0x79, v);
    if (f & 0x800) fn_80084E64(CUR(), 0x7A, v);
}

void fn_80084A7C(f32 v) {
    fn_80084E64(CUR(), 0x7A, v);
    fn_80084F5C(CUR(), 0x800);
}

void fn_80084AB0(f32 v) { fn_80084EC8(CUR(), v); }
void set_alpha(s32 a) { _set_alpha(CUR(), a); }
void set_rgb(s32 r, s32 g, s32 b) { _set_rgb(CUR(), r, g, b); }
void set_rgba(u32 c) { _set_rgba(CUR(), c); }
void set_tex_stretch(s32 w, s32 h) { _set_tex_stretch(CUR(), (s16)w, (s16)h); }
void fn_80084B8C(s32 z) { fn_80084F38(CUR(), (s16)z); }
void fn_80084BB4(s32 x, s32 y) { fn_80084F48(CUR(), (s16)x, (s16)y); }
void fn_80084BE4(s32 b) { fn_80084F9C(CUR(), (u8)b); }
void fn_80084C0C(s32 f) { fn_80084F5C(CUR(), f); }
void fn_80084C34(s32 f) { fn_80084F74(CUR(), f); }
void fn_80084C5C(s32 f) { fn_80084F8C(CUR(), f); }
void fn_80084C84(s32 a, s32 b, s32 c) { fn_80084FAC(CUR(), (u8)a, (u8)b, (u8)c); }

/* nuevo objeto en curso en la capa `layer` con la textura id: esquina (tpl3), centrado (tpl2) o sin flags (tpl) */
void init_tpl3(s32 id, u32 layer) {
    DP_SET(lbl_802770FC.v, init_hsd_texture_obj(layer, 0));
    set_tex_id(CUR(), (s16)id);
    fn_80084F8C(CUR(), 0x10000);
}

void init_tpl2(s32 id, u8 layer) {
    DP_SET(lbl_802770FC.v, init_hsd_texture_obj(layer, 0));
    set_tex_id(CUR(), (s16)id);
    fn_80084F8C(CUR(), 0x100);
}

void init_tpl(s32 id, u32 layer) {
    DP_SET(lbl_802770FC.v, init_hsd_texture_obj(layer, 0));
    set_tex_id(CUR(), (s16)id);
    fn_80084F8C(CUR(), 0);
}

/* uv propias: con 0x2000 se copian al búfer del frame; si no, se guarda el puntero */
void fn_80084DA0(TexObj* o, void* uv) {
    if (o == NULL) return;
    if (o->flags & 0x2000) {
        gf32* d = (gf32*)fn_8008515C(0x20, 0);
        s32 k;

        DP_SET(o->uv, d);
        if (d == NULL) return;
        for (k = 0; k < 8; k++) d[k].v = ((gf32*)uv)[k].v;
    } else {
        DP_SET(o->uv, uv);
    }
}

void fn_80084E64(TexObj* o, s8 axis, f32 v) {
    if (o == NULL) return;
    switch (axis) {
    case 0x78: case 0x58: o->rot[0] = v; break;
    case 0x79: case 0x59: o->rot[1] = v; break;
    case 0x7A: case 0x5A: o->rot[2] = v; break;
    }
}

void fn_80084EC8(TexObj* o, f32 v) {
    if (o != NULL) o->scale = v;
}

void _set_alpha(TexObj* o, s32 a) {
    if (o != NULL) o->rgba = (a & 0xFF) | (o->rgba & 0xFFFFFF00);
}

void _set_rgb(TexObj* o, s32 r, s32 g, s32 b) {
    if (o != NULL) o->rgba = ((u32)r << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (o->rgba & 0xFF);
}

void _set_rgba(TexObj* o, u32 c) {
    if (o != NULL) o->rgba = c;
}

void _set_tex_stretch(TexObj* o, s16 w, s16 h) {
    if (o == NULL) return;
    o->w = w;
    o->h = h;
}

void fn_80084F38(TexObj* o, s16 z) {
    if (o != NULL) o->z = z;
}

void fn_80084F48(TexObj* o, s16 x, s16 y) {
    if (o == NULL) return;
    o->x = x;
    o->y = y;
}

void fn_80084F5C(TexObj* o, s32 f) {
    if (o != NULL) o->flags |= f;
}

void fn_80084F74(TexObj* o, s32 f) {
    if (o != NULL) o->flags &= f;
}

void fn_80084F8C(TexObj* o, s32 f) {
    if (o != NULL) o->flags = f;
}

void fn_80084F9C(TexObj* o, u8 b) {
    if (o != NULL) o->blend = b;
}

void fn_80084FAC(TexObj* o, u8 a, u8 b, u8 c) {
    if (o == NULL) return;
    o->tex_idx = a;
    o->unk22 = b;
    o->unk23 = c;
}

void set_tex_id(TexObj* o, s16 id) {
    if (o != NULL) o->tex_id = id;
}

void fn_80085010(u32 layer);

/* vaciar las 8 capas (cada frame, tras dibujarlas) */
void fn_80084FD4(void) {
    s32 i;

    for (i = 0; i < 8; i++) fn_80085010(i);
}

void fn_80085010(u32 layer) {
    if (layer > 7) layer = 7;
    U32(lbl_8022B168, 0x2C + layer * 4) = 0;
    U32(lbl_8022B168, 0xC + layer * 4) = 0;
}

/* nuevo objeto al final de la capa (NULL si se están recuperando frames de mando o no cabe) */
TexObj* init_hsd_texture_obj(u32 layer, u32 keep) {
    TexObj* o;
    gu32* tail;

    if (lbl_8022342C.padQueue != 0) return NULL;
    if (layer > 7) layer = 7;
    tail = (gu32*)(lbl_8022B168 + 0x2C + layer * 4);
    o = (TexObj*)fn_8008515C(0x34, 1);
    if (tail->v != 0) {
        DP(TexObj, tail->v)->next = GADDR(o);
    } else {
        U32(lbl_8022B168, 0xC + layer * 4) = GADDR(o);
    }
    if (o == NULL) return NULL;
    tail->v = GADDR(o);
    o->next = 0;
    o->flags = 0;
    o->hidden = 0;
    if (keep == 0) {
        o->blend = 0;
        o->z = 0;
        o->y = 0;
        o->x = 0;
        o->tex_id = 0;
        o->h = 0;
        o->w = 0;
        o->rgba = 0xFFFFFFFF;
        o->uv = 0;
        o->unk23 = 0;
        o->unk22 = 0;
        o->tex_idx = 0;
        o->scale = lbl_80279300.v;
        o->rot[0] = lbl_802792C0.v;
        o->rot[1] = lbl_802792C0.v;
        o->rot[2] = lbl_802792C0.v;
    }
    return o;
}

/* reservar del búfer del frame (0x8000 B); count cuenta objetos */
void* fn_8008515C(s32 size, u32 count) {
    u32 p = lbl_8022B140.cur;
    u32 end = p + size;
    u32 used = end - lbl_8022B140.base;

    if (used > 0x8000) return NULL;
    lbl_8022B140.cur = end;
    lbl_8022B140.used = used;
    if (count != 0) lbl_8022B140.count++;
    return DP(void, p);
}
#endif
