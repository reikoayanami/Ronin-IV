/* RKO (08/10/26 13:50) — T5.54: game/code_80042de8.c (0x80042DE8-0x80044B80, G4NJDA; primer tramo del hueco entre code_80042c40.c y code_8004cfac.c, hasta training_mode_menu_handler, la primera función con parches de SCON4; sin parches en el tramo; decomp propio desde el asm de GNT4): fn_80042DE8, preparación de menús (fn_800436D0, fn_80043F20), opciones del modo entrenamiento (training_mode_option y vecinas) y print_text_to_screen (12 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void SLIB_M_Free__FUlPv();
void TskSendMsg();
void call_HSD_PadRumbleRemoveAll();
void fn_80013374();
void fn_8001397C();
void fn_80013A10();
void fn_80014284();
void fn_80037634();
void fn_80048BF0();
void fn_80080A58();
void fn_80082674();
void fn_800827DC();
void fn_80082EDC();
void fn_80087A28();
void fn_80099DAC();
void fn_800CFFA4();
void get_options_unlocked();
extern u8 jumptable_80208A4C[];
extern u8 jumptable_80208A78[];
extern u8 jumptable_80208AA8[];
extern u8 lbl_801FF118[];
extern u8 lbl_801FF494[];
extern u8 lbl_801FF4A4[];
extern u8 lbl_80208910[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222EB0[];
extern u8 lbl_80222FB0[];
extern u8 lbl_8022342C[];
extern u8 lbl_80224B58[];
extern u8 lbl_802261D8[];
extern u8 lbl_80277088[8];
extern const gf32 lbl_80278A4C;
extern const gf64 lbl_80278A50;
extern const gf64 lbl_80278A58;
extern const gf64 lbl_80278A60;
extern const gf64 lbl_80278A68;
extern const gf32 lbl_80278A70;
extern const gf64 lbl_80278A74;
void menu_select_quit();
void menu_select_strings();
void set_text();
void set_text_color();
void set_text_position();
void set_text_position_2();
void set_text_properties();
void set_text_size();
void sound_queue_add();
void sprintf();
void strcat();
void strlen();
void vsprintf();
void fn_80042DE8();
void fn_80042E4C();
void fn_80042E90();
void fn_800430AC();
void fn_8004318C();
void fn_800436D0();
void fn_80043720();
void fn_80043954();
void fn_80043F20();
void training_mode_option_description();
void training_mode_option();
void print_text_to_screen();

asm void fn_80042DE8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80224B58@ha
    lis r3, lbl_80208910@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_80224B58@l
    stw r30, 0x18(r1)
    addi r30, r3, lbl_80208910@l
    stw r29, 0x14(r1)
    li r29, 0x0
lbl_80042E14:
    mr r4, r30
    addi r3, r31, 0x162c
    bl fn_80042E4C
    addi r29, r29, 0x1
    addi r31, r31, 0x10
    cmpwi r29, 0x4
    blt lbl_80042E14
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80042E4C() {
    nofralloc
    lhz r0, 0x0(r4)
    sth r0, 0x0(r3)
    lhz r0, 0x2(r4)
    sth r0, 0x2(r3)
    lhz r0, 0x4(r4)
    sth r0, 0x4(r3)
    lhz r0, 0x6(r4)
    sth r0, 0x6(r3)
    lhz r0, 0x8(r4)
    sth r0, 0x8(r3)
    lhz r0, 0xa(r4)
    sth r0, 0xa(r3)
    lhz r0, 0xc(r4)
    sth r0, 0xc(r3)
    lhz r0, 0xe(r4)
    sth r0, 0xe(r3)
    blr
}

asm void fn_80042E90() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    clrlwi r31, r4, 16
    stw r30, 0x78(r1)
    li r30, -0x1
    stw r29, 0x74(r1)
    stw r28, 0x70(r1)
    lbz r3, 0x7(r3)
    addi r0, r3, 0x100
    cmpw r31, r0
    bne lbl_80042ECC
    lis r3, 0xff80
    addi r30, r3, 0x20ff
lbl_80042ECC:
    subic. r0, r31, 0x100
    li r29, 0x11c
    li r28, 0x60
    beq lbl_80042EE8
    mulli r3, r0, 0x12
    li r29, 0xcc
    addi r28, r3, 0x64
lbl_80042EE8:
    li r3, 0x12
    li r4, 0x12
    bl set_text_size
    mr r3, r30
    bl set_text_color
    extsh r3, r29
    extsh r4, r28
    bl set_text_position
    cmpwi r31, 0x102
    beq lbl_80043010
    bge lbl_80042F34
    cmpwi r31, 0x100
    beq lbl_80042F50
    bge lbl_80042FEC
    cmpwi r31, 0x5
    bge lbl_80043080
    cmpwi r31, 0x1
    bge lbl_80043088
    b lbl_80043080
lbl_80042F34:
    cmpwi r31, 0x1ff
    beq lbl_80043088
    bge lbl_80043080
    cmpwi r31, 0x104
    beq lbl_8004305C
    bge lbl_80043080
    b lbl_80043034
lbl_80042F50:
    lis r4, lbl_801FF494@ha
    addi r3, r1, 0x10
    addi r4, r4, lbl_801FF494@l
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    mr r31, r3
    addi r3, r1, 0x10
    addi r8, r1, 0x8
    li r4, 0x12
    li r5, 0x12
    li r6, 0x0
    li r7, 0x0
    bl fn_80080A58
    lfs f0, lbl_80278A4C(r2)
    addi r0, r31, 0x1
    mulli r0, r0, 0x12
    subi r4, r28, 0x9
    fsubs f0, f1, f0
    li r3, 0x0
    extsh r5, r4
    extsh r7, r0
    fctiwz f0, f0
    li r6, 0xa0
    li r8, 0x70
    li r9, 0x0
    stfd f0, 0x60(r1)
    lwz r4, 0x64(r1)
    bl fn_80082674
    mr r4, r28
    mr r7, r30
    li r3, 0x0
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A50(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80043088
lbl_80042FEC:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A58(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80043088
lbl_80043010:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A60(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80043088
lbl_80043034:
    lis r3, lbl_801FF4A4@ha
    mr r4, r28
    addi r8, r3, lbl_801FF4A4@l
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    b lbl_80043088
lbl_8004305C:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A68(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80043088
lbl_80043080:
    li r3, 0x1
    b lbl_8004308C
lbl_80043088:
    li r3, 0x0
lbl_8004308C:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_800430AC() {
    nofralloc
    stwu r1, -0x490(r1)
    mflr r0
    stw r0, 0x494(r1)
    stmw r26, 0x478(r1)
    mr r26, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    mr r30, r7
    bne cr1, lbl_800430F4
    stfd f1, 0x28(r1)
    stfd f2, 0x30(r1)
    stfd f3, 0x38(r1)
    stfd f4, 0x40(r1)
    stfd f5, 0x48(r1)
    stfd f6, 0x50(r1)
    stfd f7, 0x58(r1)
    stfd f8, 0x60(r1)
lbl_800430F4:
    addi r11, r1, 0x498
    addi r0, r1, 0x8
    lis r12, 0x600
    stw r3, 0x8(r1)
    addi r31, r1, 0x68
    addi r3, r1, 0x74
    stw r4, 0xc(r1)
    mr r4, r8
    stw r5, 0x10(r1)
    mr r5, r31
    stw r6, 0x14(r1)
    stw r7, 0x18(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x20(r1)
    stw r10, 0x24(r1)
    stw r12, 0x68(r1)
    stw r11, 0x6c(r1)
    stw r0, 0x70(r1)
    bl vsprintf
    mr r3, r30
    bl set_text_color
    li r3, 0x13
    bl set_text_properties
    clrlwi r3, r28, 24
    clrlwi r4, r29, 24
    bl set_text_size
    extsh r3, r26
    extsh r4, r27
    bl set_text_position
    addi r3, r1, 0x74
    bl set_text
    li r3, -0x14
    bl fn_80082EDC
    lmw r26, 0x478(r1)
    lwz r0, 0x494(r1)
    mtlr r0
    addi r1, r1, 0x490
    blr
}

asm void fn_8004318C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r4, 0x1c(r3)
    cmpwi r4, 0x2
    beq lbl_8004362C
    bge lbl_800431D0
    cmpwi r4, 0x0
    beq lbl_800431E8
    bge lbl_80043224
    b lbl_800436A4
lbl_800431D0:
    cmpwi r4, 0xf1
    beq lbl_80043660
    bge lbl_800436A4
    cmpwi r4, 0xf0
    bge lbl_80043650
    b lbl_800436A4
lbl_800431E8:
    li r0, 0x0
    lis r4, fn_80042E90@ha
    stw r0, 0x24(r28)
    addi r4, r4, fn_80042E90@l
    li r5, 0x4
    bl fn_80013A10
    li r3, 0xff
    li r0, 0x0
    stb r3, 0x4(r28)
    stb r0, 0x5(r28)
    stw r28, 0x10(r28)
    lwz r3, 0x1c(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r28)
    b lbl_800436A4
lbl_80043224:
    lis r3, lbl_80222FB0@ha
    addi r30, r3, lbl_80222FB0@l
    lha r3, 0x2(r30)
    extsh. r0, r3
    bne lbl_80043374
    lwz r0, 0x28(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_80043250
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_80043340
lbl_80043250:
    li r3, 0x300
    li r4, 0x5
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    bl call_HSD_PadRumbleRemoveAll
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    addi r4, r3, lbl_80222FB0@l
    li r5, 0x0
    sth r0, 0x2(r30)
    li r0, 0x1
    lis r3, lbl_802261D8@ha
    sth r5, 0x4(r4)
    stb r0, 0x7(r28)
    stb r5, 0x2(r28)
    lwz r0, lbl_802261D8@l(r3)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_800432A8
    li r3, 0x0
    bl fn_800CFFA4
lbl_800432A8:
    li r3, 0x1
    bl fn_80014284
    lis r4, lbl_80222EB0@ha
    lis r5, lbl_80222FB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0xe8(r4)
    addi r4, r5, lbl_80222FB0@l
    stw r3, 0x14(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800432D8
    li r0, 0x3
    stw r0, 0x28(r28)
lbl_800432D8:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0xa8(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800432F4
    li r0, 0x2
    stw r0, 0x28(r28)
lbl_800432F4:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x68(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80043310
    li r0, 0x1
    stw r0, 0x28(r28)
lbl_80043310:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004332C
    li r0, 0x0
    stw r0, 0x28(r28)
lbl_8004332C:
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_80043340
    subfic r0, r0, -0x1
    stw r0, 0x28(r28)
lbl_80043340:
    lis r3, lbl_802261D8@ha
    lwz r0, lbl_802261D8@l(r3)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80043358
    li r0, -0x1
    stw r0, 0x28(r28)
lbl_80043358:
    lis r3, lbl_80222FB0@ha
    lha r4, 0x2(r30)
    addi r3, r3, lbl_80222FB0@l
    lha r0, 0x4(r3)
    xor r0, r4, r0
    sth r0, 0x0(r3)
    b lbl_800436A4
lbl_80043374:
    extsh. r0, r3
    ble lbl_800435E8
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_800433C8
    lis r3, lbl_80222EB0@ha
    slwi r0, r0, 6
    addi r4, r3, lbl_80222EB0@l
    add r3, r4, r0
    lwz r0, 0x28(r3)
    stw r0, 0x28(r29)
    lwz r0, 0x28(r28)
    slwi r0, r0, 6
    add r3, r4, r0
    lwz r0, 0x20(r3)
    stw r0, 0x20(r29)
    lwz r0, 0x28(r28)
    slwi r0, r0, 6
    add r3, r4, r0
    lwz r0, 0x24(r3)
    stw r0, 0x24(r29)
lbl_800433C8:
    lis r3, lbl_80222FB0@ha
    li r4, 0x0
    addi r31, r3, lbl_80222FB0@l
    sth r4, 0x4(r31)
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf9
    bne lbl_80043440
    stb r4, 0x2(r28)
    lbz r0, 0x7(r28)
    cmplwi r0, 0x4
    bne lbl_80043440
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x0
    bne lbl_80043440
    li r3, 0x3c
    li r4, 0x100
    li r5, 0x0
    li r6, 0x1
    li r7, 0x7
    bl fn_80099DAC
    li r3, -0x1
    bl fn_800CFFA4
    li r0, 0x0
    stw r0, 0x20(r28)
    lwz r3, 0x1c(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r28)
    b lbl_800436A4
lbl_80043440:
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf8
    beq lbl_800436A4
    mr r3, r28
    bl fn_8001397C
    lwz r3, 0x28(r29)
    rlwinm. r0, r3, 0, 22, 22
    bne lbl_8004347C
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_8004347C
    lbz r0, 0x7(r28)
    cmplwi r0, 0x1
    bne lbl_800434CC
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800434B4
lbl_8004347C:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r5, -0xa
    li r4, 0x0
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r5, 0x2(r30)
    sth r4, 0x4(r31)
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800436A4
lbl_800434B4:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800436A4
lbl_800434CC:
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800436A4
    li r0, 0xf8
    stb r0, 0x2(r28)
    lbz r0, 0x7(r28)
    cmpwi r0, 0x3
    beq lbl_80043578
    bge lbl_800434F8
    cmpwi r0, 0x2
    bge lbl_80043504
    b lbl_800435C8
lbl_800434F8:
    cmpwi r0, 0x5
    bge lbl_800435C8
    b lbl_800435A0
lbl_80043504:
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_8004353C
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lwz r5, 0x28(r28)
    mr r3, r28
    mr r4, r29
    bl menu_select_strings
    b lbl_800435D0
lbl_8004353C:
    lis r3, lbl_802261D8@ha
    lwz r0, lbl_802261D8@l(r3)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_800435D0
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    li r5, 0x0
    bl menu_select_strings
    b lbl_800435D0
lbl_80043578:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl fn_80048BF0
    b lbl_800435D0
lbl_800435A0:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl menu_select_quit
    b lbl_800435D0
lbl_800435C8:
    li r0, 0x0
    stb r0, 0x2(r28)
lbl_800435D0:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800436A4
lbl_800435E8:
    extsh. r0, r3
    bge lbl_800435F8
    addi r0, r3, 0x1
    sth r0, 0x2(r30)
lbl_800435F8:
    lha r0, 0x2(r30)
    cmpwi r0, 0x0
    bne lbl_8004361C
    li r3, -0x1
    bl fn_800CFFA4
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lwz r3, 0x14(r3)
    bl fn_80014284
lbl_8004361C:
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800436A4
lbl_8004362C:
    lwz r3, 0x20(r28)
    addi r0, r3, 0x1
    stw r0, 0x20(r28)
    lwz r0, 0x20(r28)
    cmpwi r0, 0xa
    ble lbl_800436A4
    li r0, 0xf0
    stw r0, 0x1c(r28)
    b lbl_800436A4
lbl_80043650:
    addi r0, r4, 0x1
    li r3, 0x0
    stw r0, 0x1c(r28)
    bl fn_80087A28
lbl_80043660:
    li r0, -0x1
    lis r5, lbl_8022342C@ha
    stw r0, 0x1c(r28)
    lis r3, lbl_80222BA8@ha
    lis r4, lbl_80222FB0@ha
    addi r6, r5, lbl_8022342C@l
    lwz r7, 0x24(r28)
    addi r5, r4, lbl_80222FB0@l
    li r0, 0x0
    addi r3, r3, lbl_80222BA8@l
    stw r7, 0x5c(r6)
    mr r4, r28
    stw r0, 0x8(r5)
    stw r0, 0x10(r5)
    bl SLIB_M_Free__FUlPv
    li r3, -0x1
    b lbl_800436B0
lbl_800436A4:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
lbl_800436B0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800436D0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x2c
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r5, fn_8004318C@ha
    lis r4, lbl_80222FB0@ha
    addi r4, r4, lbl_80222FB0@l
    li r0, 0x0
    addi r5, r5, fn_8004318C@l
    stw r3, 0x10(r4)
    stw r5, 0x8(r4)
    stw r0, 0x1c(r3)
    li r3, 0x0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80043720() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    lis r5, lbl_801FF118@ha
    stw r0, 0x84(r1)
    stmw r27, 0x6c(r1)
    clrlwi r30, r4, 16
    li r29, -0x1
    addi r31, r5, lbl_801FF118@l
    lbz r3, 0x7(r3)
    addi r0, r3, 0x100
    cmpw r30, r0
    bne lbl_80043758
    lis r3, 0xff80
    addi r29, r3, 0x20ff
lbl_80043758:
    subic. r0, r30, 0x100
    li r28, 0x11c
    li r27, 0x60
    beq lbl_80043774
    mulli r3, r0, 0x12
    li r28, 0xcc
    addi r27, r3, 0x64
lbl_80043774:
    li r3, 0x12
    li r4, 0x12
    bl set_text_size
    mr r3, r29
    bl set_text_color
    extsh r3, r28
    extsh r4, r27
    bl set_text_position
    cmpwi r30, 0x103
    beq lbl_800438C8
    bge lbl_800437CC
    cmpwi r30, 0x100
    beq lbl_800437E8
    bge lbl_800437C0
    cmpwi r30, 0x6
    bge lbl_80043934
    cmpwi r30, 0x1
    bge lbl_8004393C
    b lbl_80043934
lbl_800437C0:
    cmpwi r30, 0x102
    bge lbl_800438A4
    b lbl_80043880
lbl_800437CC:
    cmpwi r30, 0x1ff
    beq lbl_8004393C
    bge lbl_80043934
    cmpwi r30, 0x105
    beq lbl_80043910
    bge lbl_80043934
    b lbl_800438EC
lbl_800437E8:
    addi r3, r1, 0x10
    addi r4, r31, 0x37c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    mr r31, r3
    addi r3, r1, 0x10
    addi r8, r1, 0x8
    li r4, 0x12
    li r5, 0x12
    li r6, 0x0
    li r7, 0x0
    bl fn_80080A58
    lfs f0, lbl_80278A4C(r2)
    addi r0, r31, 0x1
    mulli r0, r0, 0x12
    subi r4, r27, 0x9
    fsubs f0, f1, f0
    li r3, 0x0
    extsh r5, r4
    extsh r7, r0
    fctiwz f0, f0
    li r6, 0xa0
    li r8, 0x82
    li r9, 0x0
    stfd f0, 0x60(r1)
    lwz r4, 0x64(r1)
    bl fn_80082674
    mr r4, r27
    mr r7, r29
    li r3, 0x0
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A50(r2)
    crclr 6
    bl fn_800430AC
    b lbl_8004393C
lbl_80043880:
    mr r4, r27
    mr r7, r29
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A58(r2)
    crclr 6
    bl fn_800430AC
    b lbl_8004393C
lbl_800438A4:
    mr r4, r27
    mr r7, r29
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A60(r2)
    crclr 6
    bl fn_800430AC
    b lbl_8004393C
lbl_800438C8:
    mr r4, r27
    mr r7, r29
    addi r8, r31, 0x398
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    b lbl_8004393C
lbl_800438EC:
    mr r4, r27
    mr r7, r29
    addi r8, r31, 0x38c
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    b lbl_8004393C
lbl_80043910:
    mr r4, r27
    mr r7, r29
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A68(r2)
    crclr 6
    bl fn_800430AC
    b lbl_8004393C
lbl_80043934:
    li r3, 0x1
    b lbl_80043940
lbl_8004393C:
    li r3, 0x0
lbl_80043940:
    lmw r27, 0x6c(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_80043954() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r4, 0x1c(r3)
    cmpwi r4, 0x2
    beq lbl_80043E7C
    bge lbl_80043998
    cmpwi r4, 0x0
    beq lbl_800439B0
    bge lbl_800439EC
    b lbl_80043EF4
lbl_80043998:
    cmpwi r4, 0xf1
    beq lbl_80043EB0
    bge lbl_80043EF4
    cmpwi r4, 0xf0
    bge lbl_80043EA0
    b lbl_80043EF4
lbl_800439B0:
    li r0, 0x0
    lis r4, fn_80043720@ha
    stw r0, 0x24(r28)
    addi r4, r4, fn_80043720@l
    li r5, 0x5
    bl fn_80013A10
    li r3, 0xff
    li r0, 0x0
    stb r3, 0x4(r28)
    stb r0, 0x5(r28)
    stw r28, 0x10(r28)
    lwz r3, 0x1c(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r28)
    b lbl_80043EF4
lbl_800439EC:
    lis r3, lbl_80222FB0@ha
    addi r30, r3, lbl_80222FB0@l
    lha r3, 0x2(r30)
    extsh. r0, r3
    bne lbl_80043B3C
    lwz r0, 0x28(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_80043A18
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_80043B08
lbl_80043A18:
    li r3, 0x300
    li r4, 0x5
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    bl call_HSD_PadRumbleRemoveAll
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    addi r4, r3, lbl_80222FB0@l
    li r5, 0x0
    sth r0, 0x2(r30)
    li r0, 0x1
    lis r3, lbl_802261D8@ha
    sth r5, 0x4(r4)
    stb r0, 0x7(r28)
    stb r5, 0x2(r28)
    lwz r0, lbl_802261D8@l(r3)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_80043A70
    li r3, 0x0
    bl fn_800CFFA4
lbl_80043A70:
    li r3, 0x1
    bl fn_80014284
    lis r4, lbl_80222EB0@ha
    lis r5, lbl_80222FB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0xe8(r4)
    addi r4, r5, lbl_80222FB0@l
    stw r3, 0x14(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80043AA0
    li r0, 0x3
    stw r0, 0x28(r28)
lbl_80043AA0:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0xa8(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80043ABC
    li r0, 0x2
    stw r0, 0x28(r28)
lbl_80043ABC:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x68(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80043AD8
    li r0, 0x1
    stw r0, 0x28(r28)
lbl_80043AD8:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80043AF4
    li r0, 0x0
    stw r0, 0x28(r28)
lbl_80043AF4:
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_80043B08
    subfic r0, r0, -0x1
    stw r0, 0x28(r28)
lbl_80043B08:
    lis r3, lbl_802261D8@ha
    lwz r0, lbl_802261D8@l(r3)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80043B20
    li r0, -0x1
    stw r0, 0x28(r28)
lbl_80043B20:
    lis r3, lbl_80222FB0@ha
    lha r4, 0x2(r30)
    addi r3, r3, lbl_80222FB0@l
    lha r0, 0x4(r3)
    xor r0, r4, r0
    sth r0, 0x0(r3)
    b lbl_80043EF4
lbl_80043B3C:
    extsh. r0, r3
    ble lbl_80043E38
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80043B90
    lis r3, lbl_80222EB0@ha
    slwi r0, r0, 6
    addi r4, r3, lbl_80222EB0@l
    add r3, r4, r0
    lwz r0, 0x28(r3)
    stw r0, 0x28(r29)
    lwz r0, 0x28(r28)
    slwi r0, r0, 6
    add r3, r4, r0
    lwz r0, 0x20(r3)
    stw r0, 0x20(r29)
    lwz r0, 0x28(r28)
    slwi r0, r0, 6
    add r3, r4, r0
    lwz r0, 0x24(r3)
    stw r0, 0x24(r29)
lbl_80043B90:
    lis r3, lbl_80222FB0@ha
    li r4, 0x0
    addi r31, r3, lbl_80222FB0@l
    sth r4, 0x4(r31)
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf9
    bne lbl_80043C08
    stb r4, 0x2(r28)
    lbz r0, 0x7(r28)
    cmplwi r0, 0x5
    bne lbl_80043C08
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x0
    bne lbl_80043C08
    li r3, 0x3c
    li r4, 0x100
    li r5, 0x0
    li r6, 0x1
    li r7, 0x7
    bl fn_80099DAC
    li r3, -0x1
    bl fn_800CFFA4
    li r0, 0x0
    stw r0, 0x20(r28)
    lwz r3, 0x1c(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r28)
    b lbl_80043EF4
lbl_80043C08:
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf8
    beq lbl_80043EF4
    mr r3, r28
    bl fn_8001397C
    lwz r3, 0x28(r29)
    rlwinm. r0, r3, 0, 22, 22
    bne lbl_80043C44
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_80043C44
    lbz r0, 0x7(r28)
    cmplwi r0, 0x1
    bne lbl_80043C94
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80043C7C
lbl_80043C44:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r5, -0xa
    li r4, 0x0
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r5, 0x2(r30)
    sth r4, 0x4(r31)
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80043EF4
lbl_80043C7C:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80043EF4
lbl_80043C94:
    cmplwi r0, 0x3
    bne lbl_80043D1C
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80043EF4
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r3, 0x9
    bl fn_80037634
    lis r4, lbl_8022342C@ha
    lis r3, 0x1
    addi r4, r4, lbl_8022342C@l
    li r5, 0x3
    li r0, 0x0
    stw r5, 0x60(r4)
    addi r3, r3, -0x8000
    stw r0, 0x64(r4)
    bl TskSendMsg
    lis r3, lbl_80222FB0@ha
    li r0, 0x0
    addi r4, r3, lbl_80222FB0@l
    sth r0, 0x2(r30)
    li r3, -0x1
    sth r0, 0x4(r31)
    sth r0, 0x0(r4)
    bl fn_800CFFA4
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lwz r3, 0x14(r3)
    bl fn_80014284
    b lbl_80043EF4
lbl_80043D1C:
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80043EF4
    li r0, 0xf8
    stb r0, 0x2(r28)
    lbz r0, 0x7(r28)
    cmpwi r0, 0x4
    beq lbl_80043DC8
    bge lbl_80043D48
    cmpwi r0, 0x2
    beq lbl_80043D54
    b lbl_80043E18
lbl_80043D48:
    cmpwi r0, 0x6
    bge lbl_80043E18
    b lbl_80043DF0
lbl_80043D54:
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80043D8C
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lwz r5, 0x28(r28)
    mr r3, r28
    mr r4, r29
    bl menu_select_strings
    b lbl_80043E20
lbl_80043D8C:
    lis r3, lbl_802261D8@ha
    lwz r0, lbl_802261D8@l(r3)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80043E20
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    li r5, 0x0
    bl menu_select_strings
    b lbl_80043E20
lbl_80043DC8:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl fn_80048BF0
    b lbl_80043E20
lbl_80043DF0:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl menu_select_quit
    b lbl_80043E20
lbl_80043E18:
    li r0, 0x0
    stb r0, 0x2(r28)
lbl_80043E20:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80043EF4
lbl_80043E38:
    extsh. r0, r3
    bge lbl_80043E48
    addi r0, r3, 0x1
    sth r0, 0x2(r30)
lbl_80043E48:
    lha r0, 0x2(r30)
    cmpwi r0, 0x0
    bne lbl_80043E6C
    li r3, -0x1
    bl fn_800CFFA4
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lwz r3, 0x14(r3)
    bl fn_80014284
lbl_80043E6C:
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80043EF4
lbl_80043E7C:
    lwz r3, 0x20(r28)
    addi r0, r3, 0x1
    stw r0, 0x20(r28)
    lwz r0, 0x20(r28)
    cmpwi r0, 0xa
    ble lbl_80043EF4
    li r0, 0xf0
    stw r0, 0x1c(r28)
    b lbl_80043EF4
lbl_80043EA0:
    addi r0, r4, 0x1
    li r3, 0x0
    stw r0, 0x1c(r28)
    bl fn_80087A28
lbl_80043EB0:
    li r0, -0x1
    lis r5, lbl_8022342C@ha
    stw r0, 0x1c(r28)
    lis r3, lbl_80222BA8@ha
    lis r4, lbl_80222FB0@ha
    addi r6, r5, lbl_8022342C@l
    lwz r7, 0x24(r28)
    addi r5, r4, lbl_80222FB0@l
    li r0, 0x0
    addi r3, r3, lbl_80222BA8@l
    stw r7, 0x5c(r6)
    mr r4, r28
    stw r0, 0x8(r5)
    stw r0, 0x10(r5)
    bl SLIB_M_Free__FUlPv
    li r3, -0x1
    b lbl_80043F00
lbl_80043EF4:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
lbl_80043F00:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80043F20() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x2c
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r5, fn_80043954@ha
    lis r4, lbl_80222FB0@ha
    addi r4, r4, lbl_80222FB0@l
    li r0, 0x0
    addi r5, r5, fn_80043954@l
    stw r3, 0x10(r4)
    stw r5, 0x8(r4)
    stw r0, 0x1c(r3)
    li r3, 0x0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void training_mode_option_description() {
    nofralloc
    stwu r1, -0x210(r1)
    mflr r0
    lis r5, lbl_801FF118@ha
    stw r0, 0x214(r1)
    li r0, 0x0
    stw r31, 0x20c(r1)
    addi r31, r5, lbl_801FF118@l
    stb r0, 0x8(r1)
    lbz r0, 0x7(r3)
    cmplwi r0, 0xb
    bgt lbl_8004412C
    lis r3, jumptable_80208A78@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208A78@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r3, r1, 0x8
    addi r4, r31, 0x3a4
    bl strcat
    b lbl_8004412C
    cmplwi r4, 0xa
    bgt lbl_8004412C
    lis r3, jumptable_80208A4C@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_80208A4C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r3, r1, 0x8
    addi r4, r31, 0x3bc
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x3d8
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x3f8
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x424
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x450
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x480
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x4b4
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x4d8
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x4fc
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x520
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x544
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x568
    bl strcat
    addi r3, r1, 0x8
    addi r4, r31, 0x598
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x5c8
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x5f4
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x624
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x650
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x678
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x6a4
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x6cc
    bl strcat
    b lbl_8004412C
    addi r3, r1, 0x8
    addi r4, r31, 0x6f4
    bl strcat
lbl_8004412C:
    li r3, 0x20
    li r4, 0x168
    bl set_text_position_2
    li r3, 0x18
    li r4, 0x18
    bl set_text_size
    li r3, 0x0
    li r4, 0x0
    li r5, 0x15c
    li r6, 0xa0
    li r7, 0x280
    li r8, 0x48
    li r9, 0x0
    bl fn_80082674
    li r3, -0x1
    bl set_text_color
    li r3, 0x13
    bl set_text_properties
    addi r3, r1, 0x8
    bl set_text
    li r3, -0x14
    bl fn_80082EDC
    bl fn_800827DC
    lwz r0, 0x214(r1)
    lwz r31, 0x20c(r1)
    mtlr r0
    addi r1, r1, 0x210
    blr
}

asm void training_mode_option() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, lbl_801FF118@ha
    stw r0, 0x34(r1)
    stmw r27, 0x1c(r1)
    mr r31, r3
    addi r30, r5, lbl_801FF118@l
    clrlwi r29, r4, 16
    addi r28, r30, 0x720
    lbz r3, 0x7(r3)
    addi r0, r3, 0x100
    cmpw r29, r0
    bne lbl_800441E0
    lis r3, 0xff80
    li r0, 0x1
    addi r27, r3, 0x20ff
    b lbl_800441E8
lbl_800441E0:
    li r27, -0x1
    li r0, 0x0
lbl_800441E8:
    cmpwi r0, 0x0
    beq lbl_80044200
    lha r4, 0x2c(r31)
    mr r3, r31
    li r5, 0x0
    bl training_mode_option_description
lbl_80044200:
    cmpwi r29, 0x102
    beq lbl_80044434
    bge lbl_80044268
    cmpwi r29, 0x6
    beq lbl_80044808
    bge lbl_80044240
    cmpwi r29, 0x3
    beq lbl_80044604
    bge lbl_80044234
    cmpwi r29, 0x1
    beq lbl_80044A88
    bge lbl_8004434C
    b lbl_80044A80
lbl_80044234:
    cmpwi r29, 0x5
    bge lbl_8004475C
    b lbl_800446B0
lbl_80044240:
    cmpwi r29, 0xc
    bge lbl_80044258
    cmpwi r29, 0x8
    beq lbl_80044960
    bge lbl_80044A88
    b lbl_800448B4
lbl_80044258:
    cmpwi r29, 0x100
    beq lbl_800442B8
    bge lbl_80044328
    b lbl_80044A80
lbl_80044268:
    cmpwi r29, 0x109
    beq lbl_80044A0C
    bge lbl_8004429C
    cmpwi r29, 0x106
    beq lbl_80044830
    bge lbl_80044290
    cmpwi r29, 0x104
    beq lbl_800446D8
    bge lbl_80044784
    b lbl_8004462C
lbl_80044290:
    cmpwi r29, 0x108
    bge lbl_80044988
    b lbl_800448DC
lbl_8004429C:
    cmpwi r29, 0x1ff
    beq lbl_80044A78
    bge lbl_80044A80
    cmpwi r29, 0x10b
    beq lbl_80044A54
    bge lbl_80044A80
    b lbl_80044A30
lbl_800442B8:
    mr r3, r28
    bl strlen
    mr r31, r3
    mr r3, r28
    addi r8, r1, 0x8
    li r4, 0x12
    li r5, 0x12
    li r6, 0x0
    li r7, 0x0
    bl fn_80080A58
    lfs f2, lbl_80278A4C(r2)
    addi r0, r31, 0x1
    mulli r4, r0, 0x12
    lfs f0, lbl_80278A70(r2)
    fsubs f1, f1, f2
    li r3, 0x0
    li r5, 0x1b
    addi r0, r4, 0x5
    fsubs f0, f1, f0
    extsh r7, r0
    li r6, 0xa0
    li r8, 0x120
    li r9, 0x0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r4, 0x14(r1)
    bl fn_80082674
    b lbl_80044A88
lbl_80044328:
    mr r7, r27
    li r3, 0x4e
    li r4, 0x24
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A58(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80044A88
lbl_8004434C:
    li r3, 0x8
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800443C8
    addi r3, r31, 0x2c
    li r4, 0x0
    li r5, 0xa
    li r6, 0x1
    bl fn_80013374
    cmpwi r3, 0x0
    beq lbl_80044A88
    mulli r0, r3, 0x6
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    stw r0, lbl_80277088(r13)
    lwz r4, 0x2220(r3)
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    beq lbl_800443A8
    lha r3, 0x2c(r31)
    addi r0, r3, 0x11
    stw r0, 0x10(r4)
    b lbl_80044A88
lbl_800443A8:
    lwz r4, 0x2224(r3)
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    beq lbl_80044A88
    lha r3, 0x2c(r31)
    addi r0, r3, 0x11
    stw r0, 0x10(r4)
    b lbl_80044A88
lbl_800443C8:
    addi r3, r31, 0x2c
    li r4, 0x0
    li r5, 0x9
    li r6, 0x1
    bl fn_80013374
    cmpwi r3, 0x0
    beq lbl_80044A88
    mulli r0, r3, 0x6
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    stw r0, lbl_80277088(r13)
    lwz r4, 0x2220(r3)
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    beq lbl_80044414
    lha r3, 0x2c(r31)
    addi r0, r3, 0x11
    stw r0, 0x10(r4)
    b lbl_80044A88
lbl_80044414:
    lwz r4, 0x2224(r3)
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    beq lbl_80044A88
    lha r3, 0x2c(r31)
    addi r0, r3, 0x11
    stw r0, 0x10(r4)
    b lbl_80044A88
lbl_80044434:
    mr r7, r27
    addi r8, r30, 0x73c
    li r3, 0x4e
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lha r0, 0x2c(r31)
    cmplwi r0, 0xa
    bgt lbl_80044A88
    lis r3, jumptable_80208AA8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208AA8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r7, r27
    addi r8, r30, 0x748
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
    mr r7, r27
    addi r8, r30, 0x764
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
    mr r7, r27
    addi r8, r30, 0x780
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
    mr r7, r27
    addi r8, r30, 0x79c
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
    mr r7, r27
    addi r8, r30, 0x7b8
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
    mr r7, r27
    addi r8, r30, 0x7d4
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
    mr r7, r27
    addi r8, r30, 0x7f0
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
    mr r7, r27
    addi r8, r30, 0x80c
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
    mr r7, r27
    addi r8, r30, 0x828
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
    mr r7, r27
    addi r8, r30, 0x844
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
    mr r7, r27
    addi r8, r30, 0x860
    li r3, 0xf0
    li r4, 0x3c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_80044604:
    addi r3, r31, 0x38
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl fn_80013374
    cmpwi r3, 0x0
    beq lbl_80044A88
    mulli r0, r3, 0x6
    stw r0, lbl_80277088(r13)
    b lbl_80044A88
lbl_8004462C:
    mr r7, r27
    addi r8, r30, 0x87c
    li r3, 0x4e
    li r4, 0x54
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lha r0, 0x38(r31)
    cmpwi r0, 0x1
    beq lbl_8004468C
    bge lbl_80044A88
    cmpwi r0, 0x0
    bge lbl_80044668
    b lbl_80044A88
lbl_80044668:
    mr r7, r27
    addi r8, r30, 0x890
    li r3, 0xf0
    li r4, 0x54
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_8004468C:
    mr r7, r27
    addi r8, r30, 0x8ac
    li r3, 0xf0
    li r4, 0x54
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_800446B0:
    addi r3, r31, 0x42
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl fn_80013374
    cmpwi r3, 0x0
    beq lbl_80044A88
    mulli r0, r3, 0x6
    stw r0, lbl_80277088(r13)
    b lbl_80044A88
lbl_800446D8:
    mr r7, r27
    addi r8, r30, 0x8c8
    li r3, 0x4e
    li r4, 0x6c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lha r0, 0x42(r31)
    cmpwi r0, 0x1
    beq lbl_80044738
    bge lbl_80044A88
    cmpwi r0, 0x0
    bge lbl_80044714
    b lbl_80044A88
lbl_80044714:
    mr r7, r27
    addi r8, r30, 0x890
    li r3, 0xf0
    li r4, 0x6c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_80044738:
    mr r7, r27
    addi r8, r30, 0x8ac
    li r3, 0xf0
    li r4, 0x6c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_8004475C:
    addi r3, r31, 0x40
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl fn_80013374
    cmpwi r3, 0x0
    beq lbl_80044A88
    mulli r0, r3, 0x6
    stw r0, lbl_80277088(r13)
    b lbl_80044A88
lbl_80044784:
    mr r7, r27
    addi r8, r30, 0x8d4
    li r3, 0x4e
    li r4, 0x84
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lha r0, 0x40(r31)
    cmpwi r0, 0x1
    beq lbl_800447E4
    bge lbl_80044A88
    cmpwi r0, 0x0
    bge lbl_800447C0
    b lbl_80044A88
lbl_800447C0:
    mr r7, r27
    addi r8, r30, 0x890
    li r3, 0xf0
    li r4, 0x84
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_800447E4:
    mr r7, r27
    addi r8, r30, 0x8ac
    li r3, 0xf0
    li r4, 0x84
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_80044808:
    addi r3, r31, 0x30
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl fn_80013374
    cmpwi r3, 0x0
    beq lbl_80044A88
    mulli r0, r3, 0x6
    stw r0, lbl_80277088(r13)
    b lbl_80044A88
lbl_80044830:
    mr r7, r27
    li r3, 0x4e
    li r4, 0x9c
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A74(r2)
    crclr 6
    bl print_text_to_screen
    lha r0, 0x30(r31)
    cmpwi r0, 0x1
    beq lbl_80044890
    bge lbl_80044A88
    cmpwi r0, 0x0
    bge lbl_8004486C
    b lbl_80044A88
lbl_8004486C:
    mr r7, r27
    addi r8, r30, 0x8ac
    li r3, 0xf0
    li r4, 0x9c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_80044890:
    mr r7, r27
    addi r8, r30, 0x890
    li r3, 0xf0
    li r4, 0x9c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_800448B4:
    addi r3, r31, 0x2e
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl fn_80013374
    cmpwi r3, 0x0
    beq lbl_80044A88
    mulli r0, r3, 0x6
    stw r0, lbl_80277088(r13)
    b lbl_80044A88
lbl_800448DC:
    mr r7, r27
    addi r8, r30, 0x8e4
    li r3, 0x4e
    li r4, 0xb4
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lha r0, 0x2e(r31)
    cmpwi r0, 0x1
    beq lbl_8004493C
    bge lbl_80044A88
    cmpwi r0, 0x0
    bge lbl_80044918
    b lbl_80044A88
lbl_80044918:
    mr r7, r27
    addi r8, r30, 0x890
    li r3, 0xf0
    li r4, 0xb4
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_8004493C:
    mr r7, r27
    addi r8, r30, 0x8ac
    li r3, 0xf0
    li r4, 0xb4
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_80044960:
    addi r3, r31, 0x32
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl fn_80013374
    cmpwi r3, 0x0
    beq lbl_80044A88
    mulli r0, r3, 0x6
    stw r0, lbl_80277088(r13)
    b lbl_80044A88
lbl_80044988:
    mr r7, r27
    addi r8, r30, 0x8f0
    li r3, 0x4e
    li r4, 0xcc
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lha r0, 0x32(r31)
    cmpwi r0, 0x1
    beq lbl_800449E8
    bge lbl_80044A88
    cmpwi r0, 0x0
    bge lbl_800449C4
    b lbl_80044A88
lbl_800449C4:
    mr r7, r27
    addi r8, r30, 0x890
    li r3, 0xf0
    li r4, 0xcc
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_800449E8:
    mr r7, r27
    addi r8, r30, 0x8ac
    li r3, 0xf0
    li r4, 0xcc
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    b lbl_80044A88
lbl_80044A0C:
    mr r7, r27
    li r3, 0x4e
    li r4, 0xe4
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A60(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80044A88
lbl_80044A30:
    mr r7, r27
    addi r8, r30, 0x900
    li r3, 0x4e
    li r4, 0xfc
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    b lbl_80044A88
lbl_80044A54:
    mr r7, r27
    li r3, 0x4e
    li r4, 0x114
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A68(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80044A88
lbl_80044A78:
    bl fn_800827DC
    b lbl_80044A88
lbl_80044A80:
    li r3, 0x1
    b lbl_80044A8C
lbl_80044A88:
    li r3, 0x0
lbl_80044A8C:
    lmw r27, 0x1c(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void print_text_to_screen() {
    nofralloc
    stwu r1, -0x490(r1)
    mflr r0
    stw r0, 0x494(r1)
    stmw r26, 0x478(r1)
    mr r26, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    mr r30, r7
    bne cr1, lbl_80044AE8
    stfd f1, 0x28(r1)
    stfd f2, 0x30(r1)
    stfd f3, 0x38(r1)
    stfd f4, 0x40(r1)
    stfd f5, 0x48(r1)
    stfd f6, 0x50(r1)
    stfd f7, 0x58(r1)
    stfd f8, 0x60(r1)
lbl_80044AE8:
    addi r11, r1, 0x498
    addi r0, r1, 0x8
    lis r12, 0x600
    stw r3, 0x8(r1)
    addi r31, r1, 0x68
    addi r3, r1, 0x74
    stw r4, 0xc(r1)
    mr r4, r8
    stw r5, 0x10(r1)
    mr r5, r31
    stw r6, 0x14(r1)
    stw r7, 0x18(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x20(r1)
    stw r10, 0x24(r1)
    stw r12, 0x68(r1)
    stw r11, 0x6c(r1)
    stw r0, 0x70(r1)
    bl vsprintf
    mr r3, r30
    bl set_text_color
    li r3, 0x11
    bl set_text_properties
    clrlwi r3, r28, 24
    clrlwi r4, r29, 24
    bl set_text_size
    extsh r3, r26
    extsh r4, r27
    bl set_text_position
    addi r3, r1, 0x74
    bl set_text
    li r3, -0x12
    bl fn_80082EDC
    lmw r26, 0x478(r1)
    lwz r0, 0x494(r1)
    mtlr r0
    addi r1, r1, 0x490
    blr
}

#else
/* RKO (08/10/26 14:38) — T5.54: C del port de lo que alcanza el arranque: la configuración de botones por defecto y la
 * preparación de las pausas propias de los modos 7 y 8 de fn_80014740. Los manejadores que instalan (fn_8004318C y
 * fn_80043954, menús de pausa) y las opciones del modo entrenamiento siguen sin C del port.
 * RKO (04/11/26 19:53) — T5.80 (P2): ya tienen C todos (las opciones, desde T5.68; las dos pausas y su dibujo, al final). */
#include "game/game.h"
#include "game/slib.h"

#define SP_U32(o) (((gu32*)((u8*)&lbl_80222FB0 + (o)))->v)

extern const gu16 lbl_80208910[8];  /* botones por defecto: 0x10, 0x20, 0x2000, 0x200, 0x800, 0x1000, 0x4000, 0 */
s32 fn_8004318C(void* work, int pad);   /* manejadores de pausa (fn_80014488 los llama con GFNCALL y lee 32 bits) */
s32 fn_80043954(void* work, int pad);
void fn_80042E4C(void* dst, const void* src);

/* configuración de botones por defecto de los 4 puertos (datos guardados +0x162C, 0x10 B por puerto) */
void fn_80042DE8(void) {
    s32 i;

    for (i = 0; i < 4; i++) fn_80042E4C(lbl_80224B58 + 0x162C + i * 0x10, (const void*)lbl_80208910);
}

/* copia de una configuración de botones (8 medias palabras) */
void fn_80042E4C(void* dst, const void* src) {
    gu16* d = (gu16*)dst;
    const gu16* s = (const gu16*)src;

    d[0].v = s[0].v;
    d[1].v = s[1].v;
    d[2].v = s[2].v;
    d[3].v = s[3].v;
    d[4].v = s[4].v;
    d[5].v = s[5].v;
    d[6].v = s[6].v;
    d[7].v = s[7].v;
}

/* modo 8 de fn_80014740: bloque de trabajo de 0x2C B y manejador de pausa fn_8004318C */
s32 fn_800436D0(void) {
    u8* w = (u8*)F_LoadMalloc(lbl_80222BA8, 0x2C);

    SP_U32(0x10) = GADDR(w);
    SP_U32(0x8) = GFNU(fn_8004318C);
    ((gu32*)(w + 0x1C))->v = 0;
    return 0;
}

/* modo 7 de fn_80014740: lo mismo con el manejador fn_80043954 */
s32 fn_80043F20(void) {
    u8* w = (u8*)F_LoadMalloc(lbl_80222BA8, 0x2C);

    SP_U32(0x10) = GADDR(w);
    SP_U32(0x8) = GFNU(fn_80043954);
    ((gu32*)(w + 0x1C))->v = 0;
    return 0;
}

/* RKO (15/10/26 21:07) — T5.66: texto con formato en la pantalla (dos variantes que solo cambian las propiedades y la
 * orden 0x90 del final), desde el asm: vsprintf en 0x404 B de la pila (r1+0x74 hasta los registros guardados en
 * r1+0x478; sin tope, como el asm) y las órdenes del búfer de texto de code_8007f7e0.c: color, propiedades, tamaño
 * (w, h de 1 B), posición (x, y de 2 B), la cadena y la orden 0x90. El vsprintf es el del host (como el sprintf de
 * chr_file.c y code_800cf300.c).
 * RKO (21/10/26 23:03) — T5.72 (texto): el vsprintf ya es el de MSL (msl_vsprintf, port/src/os/osreport.c); con el del
 * host, %s NULL daba «(null)» y %f/%e/%g, los formatos erróneos y la anchura > 509 salían distintos. */
#include <stdarg.h>
int msl_vsprintf(char* s, const char* fmt, va_list ap);
void set_text_color(u32 rgba);
void set_text_properties(s32 x);
void set_text_size(s32 w, s32 h);
void set_text_position(s32 x, s32 y);
void set_text(char* s);
void fn_80082EDC(s32 x);

static void ptext(s32 x, s32 y, s32 w, s32 h, u32 rgba, s32 prop, s32 end, char* fmt, va_list ap) {
    char buf[0x404];

    msl_vsprintf(buf, fmt, ap);
    set_text_color(rgba);
    set_text_properties(prop);
    set_text_size((u8)w, (u8)h);
    set_text_position((s16)x, (s16)y);
    set_text(buf);
    fn_80082EDC(end);
}

/* propiedades 0x11 y orden 0x90 con -0x12 */
void print_text_to_screen(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    ptext(x, y, w, h, rgba, 0x11, -0x12, fmt, ap);
    va_end(ap);
}

/* propiedades 0x13 y orden 0x90 con -0x14 */
void fn_800430AC(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    ptext(x, y, w, h, rgba, 0x13, -0x14, fmt, ap);
    va_end(ap);
}

/* RKO (16/10/26 18:19) — T5.68: opciones de la pausa del modo entrenamiento (el callback de fn_80013A10 que instala
 * training_mode_menu_handler, code_80044b80.c, con 11 opciones; fn_8001397C lo llama con la elegida 1-11 y fn_800138D4
 * con 0x100, 0x100 + i y 0x1FF), desde el asm de GNT4 (sin parches de SCON4 en 0x80043F70-0x80044AA0). No es solo dibujo:
 * con la elegida 2-8, fn_80013374 mueve con izquierda/derecha (0x80002/0x40001 del mando combinado) su opción s16 del
 * bloque: 2 → +0x2C (0-10 con el desbloqueo 8 de get_options_unlocked, si no 0-9; al cambiar, chr+0x10 = valor + 0x11 en
 * el primer personaje con chr+0x10 ≠ 0 de GameCfg.chr[0], chr[1]), 3 → +0x38, 4 → +0x42, 5 → +0x40, 6 → +0x30, 7 → +0x2E
 * y 8 → +0x32 (0-1); y con cada cambio lbl_80277088 = ±6 (±1 · 6). 1 y 9-11 no hacen nada (0); 0 y los ids sin opción
 * devuelven 1. Dibujo: 0x100 caja del título (ancho de lbl_801FF118+0x720 con fn_80080A58), 0x101-0x10B el nombre de
 * cada opción en (0x4E, 0x24 + 0x18·k) y su valor en x = 0xF0 (0x102: 11 textos de 0x1C B desde +0x748; las de 0-1: +0x890
 * y +0x8AC, al revés en 0x106), en 0xFF8020FF la de la elegida (que además dibuja su descripción) y si no en blanco; 0x1FF
 * cierra la caja (fn_800827DC). training_mode_option_description: un texto de lbl_801FF118 según la elegida +0x7 (en la
 * 2, según el valor de +0x2C, 0-10 sin signo; la 3 junta dos) en una caja de 640 × 72 en y = 0x15C. */
#include <string.h>
#include "guest/ppcfp.h"
#define TO_U8(p, o)  (((gu8*)((u8*)(p) + (o)))->v)
#define TO_S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define TO_S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
extern u8 lbl_801FF118[];          /* .rodata: textos de la pausa del entrenamiento */
extern u8 lbl_80277088[8];         /* .sbss: +0x0 = ±6 al cambiar una opción */
extern char lbl_80278A58[8];       /* .sdata2: «再開» */
extern char lbl_80278A60[8];       /* .sdata2: «技表» */
extern char lbl_80278A68[8];       /* .sdata2: «終了» */
extern char lbl_80278A74[8];       /* .sdata2: «防御» */
extern const gf32 lbl_80278A4C;    /* 9.0 */
extern const gf32 lbl_80278A70;    /* 5.0 */
u32 get_options_unlocked(u32 m);
s32 fn_80013374(s16* v, s32 lo, s32 hi, u32 flags);
f32 fn_80080A58(const u8* s, s8 adv, s8 lh, u32 flags, u8 font, void* size);
void fn_80082674(s32 tex, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);
void fn_800827DC(void);
void set_text_position_2(s32 x, s32 y);
void training_mode_option_description(void* blk, s32 v, s32 x);
s32 training_mode_option(void* blk, u32 id);

/* textos de la opción 2 según su valor (jumptable_80208A4C) */
static const u16 tmo_desc2[11] = {0x3BC, 0x3D8, 0x3F8, 0x424, 0x450, 0x480, 0x4B4, 0x4D8, 0x4FC, 0x520, 0x544};

void training_mode_option_description(void* blk, s32 v, s32 x) {
    u8* b = (u8*)blk;
    char* t = (char*)lbl_801FF118;
    char buf[0x204];

    (void)x; /* el asm no lee r5 */
    buf[0] = 0;
    switch (TO_U8(b, 0x7)) {
    case 1: strcat(buf, t + 0x3A4); break;
    case 2:
        if ((u32)v <= 10) strcat(buf, t + tmo_desc2[v]);
        break;
    case 3:
        strcat(buf, t + 0x568);
        strcat(buf, t + 0x598);
        break;
    case 4: strcat(buf, t + 0x5C8); break;
    case 5: strcat(buf, t + 0x5F4); break;
    case 6: strcat(buf, t + 0x624); break;
    case 7: strcat(buf, t + 0x650); break;
    case 8: strcat(buf, t + 0x678); break;
    case 9: strcat(buf, t + 0x6A4); break;
    case 10: strcat(buf, t + 0x6CC); break;
    case 11: strcat(buf, t + 0x6F4); break;
    default: break;
    }
    set_text_position_2(0x20, 0x168);
    set_text_size(0x18, 0x18);
    fn_80082674(0, 0, 0x15C, 0xA0, 0x280, 0x48, 0);
    set_text_color(0xFFFFFFFFu);
    set_text_properties(0x13);
    set_text(buf);
    fn_80082EDC(-0x14);
    fn_800827DC();
}

/* una opción de dos valores: 0 → t0, 1 → t1 (lha; otro valor, nada) */
static void tmo_onoff(s32 y, u32 c, s32 v, char* t0, char* t1) {
    if (v == 1) {
        print_text_to_screen(0xF0, y, 0x18, 0x18, c, t1);
    } else if (v == 0) {
        print_text_to_screen(0xF0, y, 0x18, 0x18, c, t0);
    }
}

/* mover la opción s16 de +off en [0, hi]; con cambio, lbl_80277088 = ±6 */
static s32 tmo_move(u8* b, u32 off, s32 hi) {
    s32 r = fn_80013374((s16*)(void*)(b + off), 0, hi, 1);

    if (r != 0) ((gs32*)lbl_80277088)->v = r * 6;
    return r;
}

s32 training_mode_option(void* blk, u32 id) {
    u8* b = (u8*)blk;
    char* t = (char*)lbl_801FF118;
    u32 k = id & 0xFFFF;
    u32 c;
    s32 v;

    if ((s32)k == (s32)TO_U8(b, 0x7) + 0x100) {
        c = 0xFF8020FFu;
        training_mode_option_description(b, TO_S16(b, 0x2C), 0);
    } else {
        c = 0xFFFFFFFFu;
    }
    switch (k) {
    case 1:
    case 9:
    case 10:
    case 11:
        break;
    case 2: {
        s32 r;

        if (get_options_unlocked(8) != 0) {
            r = tmo_move(b, 0x2C, 10);
        } else {
            r = tmo_move(b, 0x2C, 9);
        }
        if (r != 0) {
            u8* ch = DP(u8, lbl_802261D8.chr[0]);

            if (TO_S32(ch, 0x10) != 0) {
                TO_S32(ch, 0x10) = TO_S16(b, 0x2C) + 0x11;
            } else {
                ch = DP(u8, lbl_802261D8.chr[1]);
                if (TO_S32(ch, 0x10) != 0) TO_S32(ch, 0x10) = TO_S16(b, 0x2C) + 0x11;
            }
        }
        break;
    }
    case 3: tmo_move(b, 0x38, 1); break;
    case 4: tmo_move(b, 0x42, 1); break;
    case 5: tmo_move(b, 0x40, 1); break;
    case 6: tmo_move(b, 0x30, 1); break;
    case 7: tmo_move(b, 0x2E, 1); break;
    case 8: tmo_move(b, 0x32, 1); break;
    case 0x100: {
        gf32 size[2];
        s32 n = (s32)strlen(t + 0x720);
        f32 f = fn_80080A58((const u8*)t + 0x720, 0x12, 0x12, 0, 0, (void*)size);

        fn_80082674(0, PPC_FCTIWZ(PPC_FSUBS(PPC_FSUBS(f, lbl_80278A4C.v), lbl_80278A70.v)), 0x1B, 0xA0,
                    (s16)((u32)(n + 1) * 0x12 + 5), 0x120, 0);
        break;
    }
    case 0x101:
        fn_800430AC(0x4E, 0x24, 0x18, 0x18, c, lbl_80278A58);
        break;
    case 0x102:
        print_text_to_screen(0x4E, 0x3C, 0x18, 0x18, c, t + 0x73C);
        v = TO_S16(b, 0x2C);
        if ((u32)v <= 10) print_text_to_screen(0xF0, 0x3C, 0x18, 0x18, c, t + 0x748 + v * 0x1C);
        break;
    case 0x103:
        print_text_to_screen(0x4E, 0x54, 0x18, 0x18, c, t + 0x87C);
        tmo_onoff(0x54, c, TO_S16(b, 0x38), t + 0x890, t + 0x8AC);
        break;
    case 0x104:
        print_text_to_screen(0x4E, 0x6C, 0x18, 0x18, c, t + 0x8C8);
        tmo_onoff(0x6C, c, TO_S16(b, 0x42), t + 0x890, t + 0x8AC);
        break;
    case 0x105:
        print_text_to_screen(0x4E, 0x84, 0x18, 0x18, c, t + 0x8D4);
        tmo_onoff(0x84, c, TO_S16(b, 0x40), t + 0x890, t + 0x8AC);
        break;
    case 0x106:
        print_text_to_screen(0x4E, 0x9C, 0x18, 0x18, c, lbl_80278A74);
        tmo_onoff(0x9C, c, TO_S16(b, 0x30), t + 0x8AC, t + 0x890);
        break;
    case 0x107:
        print_text_to_screen(0x4E, 0xB4, 0x18, 0x18, c, t + 0x8E4);
        tmo_onoff(0xB4, c, TO_S16(b, 0x2E), t + 0x890, t + 0x8AC);
        break;
    case 0x108:
        print_text_to_screen(0x4E, 0xCC, 0x18, 0x18, c, t + 0x8F0);
        tmo_onoff(0xCC, c, TO_S16(b, 0x32), t + 0x890, t + 0x8AC);
        break;
    case 0x109:
        fn_800430AC(0x4E, 0xE4, 0x18, 0x18, c, lbl_80278A60);
        break;
    case 0x10A:
        fn_800430AC(0x4E, 0xFC, 0x18, 0x18, c, t + 0x900);
        break;
    case 0x10B:
        fn_800430AC(0x4E, 0x114, 0x18, 0x18, c, lbl_80278A68);
        break;
    case 0x1FF:
        fn_800827DC();
        break;
    default: /* 0, 0xC-0xFF, 0x10C-0x1FE y > 0x1FF */
        return 1;
    }
    return 0;
}
#undef TO_U8
#undef TO_S16
#undef TO_S32

/* RKO (04/11/26 18:12) — T5.80 (P2): las pausas propias de los modos 8 (fn_8004318C, la instala fn_800436D0) y 7 (fn_80043954,
 * fn_80043F20) de fn_80014740 y el dibujo de sus opciones (fn_80042E90 con 4, fn_80043720 con 5), desde el asm (sin
 * parches de SCON4 en el código; en SG4JDA cambian los textos de .rodata/.sdata2, que se leen de la RAM de consola). Son
 * la pausa de las misiones (mission_menu_handler, code_80044b80.c) con dos diferencias: el bit 0x800 de GameCfg.flags
 * (lbl_802261D8) deja el puerto que pausó a -1 en cada frame sin pausa (y entonces «técnicas» muestra las del puerto 0) y
 * no baja el volumen al abrirla (fn_800CFFA4(0)); y la del modo 7 tiene una opción 3 que reinicia (fn_80037634(9),
 * GameState +0x60 = 3, +0x64 = 0 y TskSendMsg(0x8000)) y cierra la pausa en el acto. Bloque de 0x2C B: +0x1C estado (0
 * crear el menú; 1 pausa; 2 espera de 10 frames tras «salir»; 0xF0/0xF1 fin), +0x20 contador, +0x24 resultado para
 * GameState+0x5C, +0x28 puerto que pausó. */
int msl_sprintf(char* s, const char* fmt, ...);
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
void call_HSD_PadRumbleRemoveAll(void);
void fn_800CFFA4(s32 vol);
s32 fn_80014284(int x);
void fn_80099DAC(s32 a, s32 b, s32 c, s32 d, s32 e);
void fn_80087A28(s16 n);
void fn_80037634(s32 x);
int TskSendMsg(int msg);
/* code_80013324.c (menú de opciones: +0x2 estado, +0x6 opciones, +0x7 cursor, +0x8 función de dibujo, +0x10 su dato) */
void fn_80013A10(void* m, void* draw, s32 n);
void fn_8001397C(void* m);
/* code_80044b80.c */
s32 menu_select_strings(void* b, void* pad, s32 port);
s32 menu_select_quit(void* b, void* pad);
s32 fn_80048BF0(void* b, void* pad);
s32 fn_80042E90(void* blk, u32 id);
s32 fn_80043720(void* blk, u32 id);
extern u8 lbl_801FF494[];          /* .rodata: 14 espacios (caja de la pausa de 4 opciones) */
extern u8 lbl_801FF4A4[];          /* .rodata: la opción 3 de la pausa de 4 opciones */
extern char lbl_80278A50[8];       /* .sdata2: «ポーズ» */
/* mandos por puerto (0x40 B): +0x20 y +0x24 botones (0x24: mantenidos), +0x28 pulsados este frame; dirección en u32 */
extern u8 lbl_80222EB0[];
#define PZ_PADW(n, o) (DP(gu32, GADDR(lbl_80222EB0) + ((u32)(n) << 6) + (u32)(o))->v)
#define PZ_U32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define PZ_S32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define PZ_GS(o) PZ_S32(&lbl_8022342C, o)
#define PZ_VALUE() (lbl_80222FB0.value = lbl_80222FB0.step ^ lbl_80222FB0.lock)

/* caja translúcida del título: el ancho sale de la cadena de espacios fmt (sprintf en 0x50 B de la pila, como el asm)
 * medida con fn_80080A58 (x = esa medida - 9), en y - 9 y de alto h */
static void pz_box(const char* fmt, s32 y, s32 h) {
    char buf[0x50];
    gf32 size[2];
    s32 n;
    f32 f;

    msl_sprintf(buf, fmt);
    n = (s32)strlen(buf);
    f = fn_80080A58((const u8*)buf, 0x12, 0x12, 0, 0, (void*)size);
    fn_80082674(0, PPC_FCTIWZ(PPC_FSUBS(f, lbl_80278A4C.v)), (s16)(y - 9), 0xA0, (s16)((n + 1) * 0x12), h, 0);
}

/* dibujo de las opciones de la pausa del modo 8 (fn_8001397C la llama con GFNCALL(dato, id)): la elegida (+0x7) en
 * 0xFF8020FF y las demás en blanco; 0x100 el título en (0x11C, 0x60) con su caja, 0x101-0x104 en (0xCC, 0x64 + 0x12·k):
 * 再開, 技表, la opción 3 (lbl_801FF4A4) y 終了 (los textos, en x = 0x126). El tamaño, el color y la posición del texto se
 * ponen antes de mirar el id (también para los que no existen). 1-4 y 0x1FF no hacen nada (0); el resto devuelve 1 */
s32 fn_80042E90(void* blk, u32 id) {
    u8* b = (u8*)blk;
    u32 k = id & 0xFFFF;
    u32 c = 0xFFFFFFFFu;
    s32 x = 0x11C;
    s32 y = 0x60;

    if ((s32)k == (s32)b[7] + 0x100) c = 0xFF8020FFu;
    if (k != 0x100) {
        x = 0xCC;
        y = (s32)(k - 0x100) * 0x12 + 0x64;
    }
    set_text_size(0x12, 0x12);
    set_text_color(c);
    set_text_position((s16)x, (s16)y);
    switch (k) {
    case 0x100:
        pz_box((const char*)lbl_801FF494, y, 0x70);
        fn_800430AC(0, y, 0x18, 0x18, c, lbl_80278A50);
        break;
    case 0x101: fn_800430AC(0x126, y, 0x18, 0x18, c, lbl_80278A58); break;
    case 0x102: fn_800430AC(0x126, y, 0x18, 0x18, c, lbl_80278A60); break;
    case 0x103: fn_800430AC(0x126, y, 0x18, 0x18, c, (char*)lbl_801FF4A4); break;
    case 0x104: fn_800430AC(0x126, y, 0x18, 0x18, c, lbl_80278A68); break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x1FF:
        break;
    default:
        return 1;
    }
    return 0;
}

/* lo mismo para la pausa del modo 7 con 5 opciones (0x101-0x105: 再開, 技表, lbl_801FF118 + 0x398, + 0x38C y 終了), el
 * título de lbl_801FF118 + 0x37C y la caja de 0x82 de alto */
s32 fn_80043720(void* blk, u32 id) {
    u8* b = (u8*)blk;
    char* t = (char*)lbl_801FF118;
    u32 k = id & 0xFFFF;
    u32 c = 0xFFFFFFFFu;
    s32 x = 0x11C;
    s32 y = 0x60;

    if ((s32)k == (s32)b[7] + 0x100) c = 0xFF8020FFu;
    if (k != 0x100) {
        x = 0xCC;
        y = (s32)(k - 0x100) * 0x12 + 0x64;
    }
    set_text_size(0x12, 0x12);
    set_text_color(c);
    set_text_position((s16)x, (s16)y);
    switch (k) {
    case 0x100:
        pz_box(t + 0x37C, y, 0x82);
        fn_800430AC(0, y, 0x18, 0x18, c, lbl_80278A50);
        break;
    case 0x101: fn_800430AC(0x126, y, 0x18, 0x18, c, lbl_80278A58); break;
    case 0x102: fn_800430AC(0x126, y, 0x18, 0x18, c, lbl_80278A60); break;
    case 0x103: fn_800430AC(0x126, y, 0x18, 0x18, c, t + 0x398); break;
    case 0x104: fn_800430AC(0x126, y, 0x18, 0x18, c, t + 0x38C); break;
    case 0x105: fn_800430AC(0x126, y, 0x18, 0x18, c, lbl_80278A68); break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 0x1FF:
        break;
    default:
        return 1;
    }
    return 0;
}

/* lo común de las dos pausas al abrirla: START (+0x28 & 0x1000) o un puerto forzado (+0x38 < 0); sonido, sin vibración,
 * paso 0xF, cursor en la 1, volumen (salvo con el bit 0x800 de GameCfg.flags), configuración de mando guardada y el
 * puerto que pausó (el último de 3…0 con START pulsado, o ~+0x38). Después, con el bit 0x800, el puerto a -1 (también
 * sin abrirla) y el valor de la pausa */
static void pz_abrir(u8* b, u8* pad) {
    if ((PZ_U32(pad, 0x28) & 0x1000) || PZ_S32(pad, 0x38) < 0) {
        sound_queue_add(0x300, 5, 0x7F00, 0, 0);
        call_HSD_PadRumbleRemoveAll();
        lbl_80222FB0.step = 0xF;
        lbl_80222FB0.lock = 0;
        b[7] = 1;
        b[2] = 0;
        if (!(lbl_802261D8.flags & 0x800)) fn_800CFFA4(0);
        SP_U32(0x14) = (u32)fn_80014284(1);
        if (PZ_PADW(3, 0x28) & 0x1000) PZ_S32(b, 0x28) = 3;
        if (PZ_PADW(2, 0x28) & 0x1000) PZ_S32(b, 0x28) = 2;
        if (PZ_PADW(1, 0x28) & 0x1000) PZ_S32(b, 0x28) = 1;
        if (PZ_PADW(0, 0x28) & 0x1000) PZ_S32(b, 0x28) = 0;
        if (PZ_S32(pad, 0x38) < 0) PZ_S32(b, 0x28) = ~PZ_S32(pad, 0x38); /* subfic r0, r0, -1 */
    }
    if (lbl_802261D8.flags & 0x800) PZ_S32(b, 0x28) = -1;
    PZ_VALUE();
}

/* en pausa, antes de mover el cursor: el menú lo maneja solo el puerto que pausó; vuelta de la confirmación de «salir»
 * (opción q con GameState+0x5C = 0: fundido, volumen y estado 2). Devuelve 1 si el frame acaba ahí */
static s32 pz_entrada(u8* b, u8* pad, u32 q) {
    if (PZ_S32(b, 0x28) >= 0) {
        PZ_U32(pad, 0x28) = PZ_PADW(PZ_S32(b, 0x28), 0x28);
        PZ_U32(pad, 0x20) = PZ_PADW(PZ_S32(b, 0x28), 0x20);
        PZ_U32(pad, 0x24) = PZ_PADW(PZ_S32(b, 0x28), 0x24);
    }
    lbl_80222FB0.lock = 0;
    if (b[2] == 0xF9) {
        b[2] = 0;
        if (b[7] == q && PZ_GS(0x5C) == 0) {
            fn_80099DAC(0x3C, 0x100, 0, 1, 7);
            fn_800CFFA4(-1);
            PZ_S32(b, 0x20) = 0;
            PZ_S32(b, 0x1C) = PZ_S32(b, 0x1C) + 1;
            return 1;
        }
    }
    if (b[2] == 0xF8) return 1;
    return 0;
}

/* técnicas (opción 2): las del puerto que pausó; sin puerto, las del 0 solo con el bit 0x800 de GameCfg.flags */
static void pz_tecnicas(u8* b, u8* pad) {
    if (PZ_S32(b, 0x28) >= 0) {
        sound_queue_add(0x300, 1, 0x7F00, 0, 0);
        menu_select_strings(b, pad, PZ_S32(b, 0x28));
    } else if (lbl_802261D8.flags & 0x800) {
        sound_queue_add(0x300, 1, 0x7F00, 0, 0);
        menu_select_strings(b, pad, 0);
    }
}

/* cerrando: el paso negativo vuelve a 0; al llegar, volumen y configuración de mando de antes */
static void pz_cerrando(s16 step) {
    if (step < 0) lbl_80222FB0.step = step + 1;
    if (lbl_80222FB0.step == 0) {
        fn_800CFFA4(-1);
        fn_80014284((int)SP_U32(0x14));
    }
    lbl_80222FB0.value = 0xF;
}

/* fin: resultado, pausa sin manejador y bloque liberado */
static s32 pz_fin(u8* b) {
    PZ_S32(b, 0x1C) = -1;
    PZ_GS(0x5C) = PZ_S32(b, 0x24);
    SP_U32(0x8) = 0;
    SP_U32(0x10) = 0;
    SLIB_M_Free(GADDR(lbl_80222BA8), b);
    return -1;
}

/* pausa del modo 8: 4 opciones (1 continuar, 2 técnicas, 3 fn_80048BF0, 4 salir); B, START o A en la 1 la cierran */
s32 fn_8004318C(void* work, int x) {
    u8* b = (u8*)work;
    u8* pad = DP(u8, (u32)x);
    s16 step;
    u32 t;

    switch (PZ_S32(b, 0x1C)) {
    case 0: /* 0x800431E8 */
        PZ_S32(b, 0x24) = 0;
        fn_80013A10(b, GFNP(fn_80042E90), 4);
        b[4] = 0xFF;
        b[5] = 0;
        PZ_U32(b, 0x10) = GADDR(b);
        PZ_S32(b, 0x1C) = PZ_S32(b, 0x1C) + 1;
        break;
    case 1: /* 0x80043224 */
        step = lbl_80222FB0.step;
        if (step == 0) {
            pz_abrir(b, pad);
            break;
        }
        if (step > 0) { /* 0x80043374 */
            if (pz_entrada(b, pad, 4)) break;
            fn_8001397C(b);
            t = PZ_U32(pad, 0x28);
            if ((t & 0x200) || (t & 0x1000) || (b[7] == 1 && (t & 0x100))) {
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                lbl_80222FB0.step = -10;
                lbl_80222FB0.lock = 0;
                lbl_80222FB0.value = 0xF;
                break;
            }
            if (b[7] == 1) {
                PZ_VALUE();
                break;
            }
            if (!(t & 0x100)) break;
            b[2] = 0xF8;
            switch (b[7]) {
            case 2:
                pz_tecnicas(b, pad);
                break;
            case 3:
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                fn_80048BF0(b, pad);
                break;
            case 4:
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                menu_select_quit(b, pad);
                break;
            default:
                b[2] = 0;
                break;
            }
            PZ_VALUE();
            break;
        }
        pz_cerrando(step); /* 0x800435E8 */
        break;
    case 2: /* 0x8004362C */
        PZ_S32(b, 0x20) = PZ_S32(b, 0x20) + 1;
        if (PZ_S32(b, 0x20) > 10) PZ_S32(b, 0x1C) = 0xF0;
        break;
    case 0xF0: /* 0x80043650 */
        PZ_S32(b, 0x1C) = 0xF1;
        fn_80087A28(0);
        /* fallthrough */
    case 0xF1: /* 0x80043660 */
        return pz_fin(b);
    default:
        break;
    }
    return lbl_80222FB0.value;
}

/* pausa del modo 7: 5 opciones (1 continuar, 2 técnicas, 3 reiniciar, 4 fn_80048BF0, 5 salir). La 3, con A, reinicia en
 * el acto: fn_80037634(9), GameState +0x60 = 3 y +0x64 = 0, TskSendMsg(0x8000), pausa a 0 (paso, bloqueo y valor),
 * volumen y configuración de mando de antes (y no recalcula el valor de la pausa) */
s32 fn_80043954(void* work, int x) {
    u8* b = (u8*)work;
    u8* pad = DP(u8, (u32)x);
    s16 step;
    u32 t;

    switch (PZ_S32(b, 0x1C)) {
    case 0: /* 0x800439B0 */
        PZ_S32(b, 0x24) = 0;
        fn_80013A10(b, GFNP(fn_80043720), 5);
        b[4] = 0xFF;
        b[5] = 0;
        PZ_U32(b, 0x10) = GADDR(b);
        PZ_S32(b, 0x1C) = PZ_S32(b, 0x1C) + 1;
        break;
    case 1: /* 0x800439EC */
        step = lbl_80222FB0.step;
        if (step == 0) {
            pz_abrir(b, pad);
            break;
        }
        if (step > 0) { /* 0x80043B3C */
            if (pz_entrada(b, pad, 5)) break;
            fn_8001397C(b);
            t = PZ_U32(pad, 0x28);
            if ((t & 0x200) || (t & 0x1000) || (b[7] == 1 && (t & 0x100))) {
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                lbl_80222FB0.step = -10;
                lbl_80222FB0.lock = 0;
                lbl_80222FB0.value = 0xF;
                break;
            }
            if (b[7] == 1) {
                PZ_VALUE();
                break;
            }
            if (b[7] == 3) { /* 0x80043C94 */
                if (!(t & 0x100)) break;
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                fn_80037634(9);
                PZ_GS(0x60) = 3;
                PZ_GS(0x64) = 0;
                TskSendMsg(0x8000);
                lbl_80222FB0.step = 0;
                lbl_80222FB0.lock = 0;
                lbl_80222FB0.value = 0;
                fn_800CFFA4(-1);
                fn_80014284((int)SP_U32(0x14));
                break;
            }
            if (!(t & 0x100)) break;
            b[2] = 0xF8;
            switch (b[7]) {
            case 2:
                pz_tecnicas(b, pad);
                break;
            case 4:
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                fn_80048BF0(b, pad);
                break;
            case 5:
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                menu_select_quit(b, pad);
                break;
            default:
                b[2] = 0;
                break;
            }
            PZ_VALUE();
            break;
        }
        pz_cerrando(step); /* 0x80043E38 */
        break;
    case 2: /* 0x80043E7C */
        PZ_S32(b, 0x20) = PZ_S32(b, 0x20) + 1;
        if (PZ_S32(b, 0x20) > 10) PZ_S32(b, 0x1C) = 0xF0;
        break;
    case 0xF0: /* 0x80043EA0 */
        PZ_S32(b, 0x1C) = 0xF1;
        fn_80087A28(0);
        /* fallthrough */
    case 0xF1: /* 0x80043EB0 */
        return pz_fin(b);
    default:
        break;
    }
    return lbl_80222FB0.value;
}
#undef PZ_PADW
#undef PZ_U32
#undef PZ_S32
#undef PZ_GS
#undef PZ_VALUE
#endif
