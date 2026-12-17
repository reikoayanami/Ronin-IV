/* RKO (27/09/26 14:03) — RKO (27/09/26 14:03) — T5.31: trozo de una TU sin nombre (0x80054AE0-0x8005564C, G4NJDA; la siguiente es chr_init.c): actualización de combate por frame. fn_80054AE4 recorre las 4 listas de equipo (contadores, física, proyectiles, parejas y rivales), fn_80054E84 decide la visibilidad del modelo, chr_update_2 / fn_80055388 actualizan un personaje (chakra, empujes, formas, efectos). En el DOL, su asm original (SG4JDA enlaza el original: SCON4 cambia chr_update+0x220 `li r4, 7` → `li r4, 0`, no documentado; si chr_update se porta, va tras SCON4()); en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void animate_item_on_back_while_running();
void calculate_new_chakra();
void chakra_meter_add();
void damage_handler();
void fn_80017088();
void fn_80017B20();
void fn_80017B98();
void fn_80017CAC();
void fn_80017D98();
void fn_8001B324();
void fn_8002B3C8();
void fn_8002BACC();
void fn_8002C800();
void fn_800380BC();
void fn_80039048();
void fn_800398C4();
void fn_8003995C();
void fn_80039A7C();
void fn_80040CA8();
void fn_80041028();
void fn_800413E4();
void fn_80041D10();
void fn_80042030();
void fn_80042160();
void fn_80042280();
void fn_80042554();
void fn_800427FC();
void fn_80042960();
void fn_80050A04();
void fn_80052EA4();
void fn_80052F80();
void fn_80053584();
void fn_80053680();
void fn_80054104();
void fn_8005466C();
void fn_80054958();
void fn_8005FE04();
void fn_8006324C();
void fn_80065CA4();
void fn_800E6474();
void fn_801074C0();
void fn_8010D9F4();
extern u8 jumptable_80209200[];
void karasu_logic();
extern u8 lbl_802233A8[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
void sound_chr_hit_noise();
void throw_break_check();
void throw_logic();
void update_air_push();
void update_ground_push();
void update_projectiles();
void fn_80054AE0();
void fn_80054AE4();
void fn_80054E84();
void chr_update_2();
void chr_update();
void fn_80055388();

asm void fn_80054AE0() {
    nofralloc
    blr
}

asm void fn_80054AE4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    bl fn_80052F80
    cmpwi r3, 0x0
    beq lbl_80054E38
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_80054E44
    lis r3, lbl_802261C8@ha
    li r28, 0x0
    addi r30, r3, lbl_802261C8@l
    mr r29, r30
lbl_80054B20:
    lwz r3, 0x0(r29)
    lwz r31, 0xc(r3)
    b lbl_80054B8C
lbl_80054B2C:
    lwz r3, 0x0(r31)
    li r4, 0x0
    lwz r0, 0x0(r3)
    ori r0, r0, 0x400
    stw r0, 0x0(r3)
    lwz r3, 0x0(r31)
    bl fn_800398C4
    lwz r3, 0x0(r31)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_80054B88
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80054B88
    lwz r0, 0x86c(r3)
    stw r0, 0x874(r3)
    lwz r3, 0x0(r31)
    lwz r4, 0x86c(r3)
    cmpwi r4, 0x0
    beq lbl_80054B88
    ble lbl_80054B88
    subi r0, r4, 0x1
    stw r0, 0x86c(r3)
lbl_80054B88:
    lwz r31, 0xc(r31)
lbl_80054B8C:
    cmplwi r31, 0x0
    bne lbl_80054B2C
    addi r28, r28, 0x1
    addi r29, r29, 0x4
    cmpwi r28, 0x4
    blt lbl_80054B20
    li r29, 0x0
    mr r28, r30
lbl_80054BAC:
    lwz r3, 0x0(r28)
    lwz r31, 0xc(r3)
    b lbl_80054BC8
lbl_80054BB8:
    lwz r3, 0x0(r31)
    li r4, 0x0
    bl fn_80041028
    lwz r31, 0xc(r31)
lbl_80054BC8:
    cmplwi r31, 0x0
    bne lbl_80054BB8
    addi r29, r29, 0x1
    addi r28, r28, 0x4
    cmpwi r29, 0x4
    blt lbl_80054BAC
    li r29, 0x0
    mr r28, r30
lbl_80054BE8:
    lwz r3, 0x0(r28)
    lwz r31, 0xc(r3)
    b lbl_80054C04
lbl_80054BF4:
    lwz r3, 0x0(r31)
    li r4, 0x0
    bl fn_80040CA8
    lwz r31, 0xc(r31)
lbl_80054C04:
    cmplwi r31, 0x0
    bne lbl_80054BF4
    addi r29, r29, 0x1
    addi r28, r28, 0x4
    cmpwi r29, 0x4
    blt lbl_80054BE8
    mr r3, r27
    li r4, 0x0
    bl fn_80039A7C
    bl fn_801074C0
    bl update_projectiles
    bl fn_8010D9F4
    bl fn_8003995C
    mr r3, r27
    li r4, 0x0
    bl fn_80039048
    mr r3, r27
    li r4, 0x0
    bl fn_800380BC
    li r0, 0x2
    mr r4, r30
    li r6, 0x0
    mtctr r0
lbl_80054C60:
    lwz r3, 0x0(r4)
    lwz r7, 0xc(r3)
    b lbl_80054CAC
lbl_80054C6C:
    lwz r5, 0x0(r7)
    lwz r0, 0x128(r5)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80054C94
    lwz r3, 0x140(r5)
    clrrwi. r0, r3, 31
    bne lbl_80054CA8
    oris r0, r3, 0x8000
    stw r0, 0x140(r5)
    b lbl_80054CA8
lbl_80054C94:
    lwz r3, 0x140(r5)
    clrrwi. r0, r3, 31
    beq lbl_80054CA8
    clrlwi r0, r3, 1
    stw r0, 0x140(r5)
lbl_80054CA8:
    lwz r7, 0xc(r7)
lbl_80054CAC:
    cmplwi r7, 0x0
    bne lbl_80054C6C
    lwzu r3, 0x4(r4)
    lwz r7, 0xc(r3)
    b lbl_80054D00
lbl_80054CC0:
    lwz r5, 0x0(r7)
    lwz r0, 0x128(r5)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80054CE8
    lwz r3, 0x140(r5)
    clrrwi. r0, r3, 31
    bne lbl_80054CFC
    oris r0, r3, 0x8000
    stw r0, 0x140(r5)
    b lbl_80054CFC
lbl_80054CE8:
    lwz r3, 0x140(r5)
    clrrwi. r0, r3, 31
    beq lbl_80054CFC
    clrlwi r0, r3, 1
    stw r0, 0x140(r5)
lbl_80054CFC:
    lwz r7, 0xc(r7)
lbl_80054D00:
    cmplwi r7, 0x0
    bne lbl_80054CC0
    addi r4, r4, 0x4
    addi r6, r6, 0x1
    bdnz lbl_80054C60
    bl fn_8002B3C8
    cmpwi r3, 0x1
    ble lbl_80054E44
    lis r3, lbl_802261D8@ha
    li r29, 0x0
    addi r31, r3, lbl_802261D8@l
lbl_80054D2C:
    lwz r3, 0x0(r30)
    lwz r28, 0xc(r3)
    b lbl_80054E1C
lbl_80054D38:
    lwz r3, 0x0(r28)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_80054D54
    lwz r4, 0x0(r3)
    clrlwi. r0, r4, 31
    bne lbl_80054D5C
lbl_80054D54:
    lwz r28, 0xc(r28)
    b lbl_80054E1C
lbl_80054D5C:
    rlwinm. r0, r4, 0, 7, 7
    beq lbl_80054D78
    lwz r0, 0x40(r3)
    cmplwi r0, 0x0
    beq lbl_80054D78
    lwz r28, 0xc(r28)
    b lbl_80054E1C
lbl_80054D78:
    lwz r0, 0x14(r31)
    cmpwi r0, 0xc
    beq lbl_80054D98
    cmpwi r0, 0xd
    beq lbl_80054D98
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80054DA4
lbl_80054D98:
    mr r4, r29
    li r5, 0x0
    bl fn_80053584
lbl_80054DA4:
    lwz r3, 0x0(r28)
    lwz r4, 0x40(r3)
    bl fn_80052EA4
    lwz r6, 0x0(r28)
    mr r4, r29
    li r5, 0x0
    stw r3, 0x9dc(r6)
    lwz r3, 0x0(r28)
    bl fn_80053680
    lwz r4, 0x0(r28)
    stw r3, 0x40(r4)
    lwz r3, 0x0(r28)
    lwz r4, 0x40(r3)
    bl fn_80052EA4
    lwz r4, 0x0(r28)
    stw r3, 0x9dc(r4)
    lwz r3, 0x0(r28)
    lwz r5, 0x974(r3)
    lwz r4, 0x8(r5)
    cmplwi r4, 0x0
    beq lbl_80054E18
    lwz r0, 0x40(r3)
    lwz r3, 0x0(r4)
    stw r0, 0x40(r3)
    lwz r4, 0x0(r28)
    lwz r3, 0x8(r5)
    lwz r0, 0x9dc(r4)
    lwz r3, 0x0(r3)
    stw r0, 0x9dc(r3)
lbl_80054E18:
    lwz r28, 0xc(r28)
lbl_80054E1C:
    cmplwi r28, 0x0
    bne lbl_80054D38
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x4
    blt lbl_80054D2C
    b lbl_80054E44
lbl_80054E38:
    mr r3, r27
    li r4, 0x0
    bl fn_80041028
lbl_80054E44:
    mr r3, r27
    li r4, 0x0
    bl fn_80054958
    mr r3, r27
    li r4, 0x0
    bl fn_8005466C
    mr r3, r27
    li r4, 0x0
    bl fn_80042030
    mr r3, r27
    bl fn_8001B324
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80054E84() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bne lbl_80054ECC
    lwz r3, 0x110(r31)
    bl fn_80065CA4
    lwz r3, 0x110(r31)
    lwz r3, 0x124(r3)
    cmplwi r3, 0x0
    beq lbl_80054EBC
    bl fn_80065CA4
lbl_80054EBC:
    mr r3, r31
    li r4, 0x0
    bl fn_80042160
    b lbl_80055084
lbl_80054ECC:
    lwz r0, 0x868(r31)
    li r4, 0x0
    cmpwi r0, 0x0
    bne lbl_80054EE8
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80054F18
lbl_80054EE8:
    lwz r3, 0x110(r31)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    lwz r3, 0x110(r31)
    lwz r3, 0x124(r3)
    cmplwi r3, 0x0
    beq lbl_80055024
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    b lbl_80055024
lbl_80054F18:
    lwz r3, 0x110(r31)
    lwz r0, 0x0(r3)
    clrrwi r0, r0, 1
    stw r0, 0x0(r3)
    lwz r3, 0x110(r31)
    lwz r3, 0x124(r3)
    cmplwi r3, 0x0
    beq lbl_80054F44
    lwz r0, 0x0(r3)
    clrrwi r0, r0, 1
    stw r0, 0x0(r3)
lbl_80054F44:
    lwz r0, 0x4(r31)
    cmplwi r0, 0xb
    bgt lbl_80055024
    lis r3, jumptable_80209200@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80209200@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x14(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x16(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x18(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x1a(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x16(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x16(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x16(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x16(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x16(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x16(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x16(r3)
    b lbl_80055024
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r4, 0x16(r3)
lbl_80055024:
    clrlwi. r0, r4, 31
    bne lbl_8005503C
    lwz r3, 0x110(r31)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
lbl_8005503C:
    lis r3, 0x8
    lwz r4, 0x130(r31)
    addi r0, r3, 0x2
    and. r0, r4, r0
    beq lbl_80055060
    lwz r3, 0x110(r31)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
lbl_80055060:
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8005507C
    lwz r3, 0x110(r31)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
lbl_8005507C:
    mr r3, r31
    bl fn_800E6474
lbl_80055084:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void chr_update_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_80055108
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80055108
    li r4, 0x0
    bl fn_8006324C
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    bgt lbl_80055108
    mr r3, r31
    li r4, 0x0
    bl fn_80017088
    mr r3, r31
    li r4, 0x0
    bl calculate_new_chakra
    mr r3, r31
    li r4, 0x0
    bl update_ground_push
    mr r3, r31
    li r4, 0x0
    bl update_air_push
lbl_80055108:
    mr r3, r31
    li r4, 0x0
    bl fn_80042280
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 22, 20
    stw r0, 0x0(r31)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void chr_update() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r24, 0x10(r1)
    mr r25, r3
    lwz r0, 0x868(r3)
    lwz r26, 0x12c(r3)
    cmpwi r0, 0x0
    bne lbl_80055284
    lwz r4, 0x970(r25)
    lis r3, lbl_802261C8@ha
    addi r31, r3, lbl_802261C8@l
    lwz r28, 0xc(r4)
    b lbl_80055204
lbl_8005516C:
    li r29, 0x0
    mr r30, r31
lbl_80055174:
    lwz r3, 0x0(r28)
    lwz r4, 0x0(r30)
    lwz r0, 0x970(r3)
    cmplw r0, r4
    beq lbl_800551F0
    lwz r27, 0xc(r4)
    li r24, 0x1
    b lbl_800551E8
lbl_80055194:
    lwz r3, 0x0(r27)
    lwz r4, 0x0(r28)
    lwz r0, 0x4(r3)
    lwz r3, 0x158(r4)
    slw r5, r24, r0
    and. r0, r3, r5
    bne lbl_800551E4
    or r0, r3, r5
    li r5, 0x0
    stw r0, 0x158(r4)
    lwz r3, 0x0(r28)
    lwz r4, 0x0(r27)
    lwz r0, 0x4(r3)
    lwz r3, 0x158(r4)
    slw r0, r24, r0
    or r0, r3, r0
    stw r0, 0x158(r4)
    lwz r3, 0x0(r28)
    lwz r4, 0x0(r27)
    bl throw_logic
lbl_800551E4:
    lwz r27, 0xc(r27)
lbl_800551E8:
    cmplwi r27, 0x0
    bne lbl_80055194
lbl_800551F0:
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x4
    blt lbl_80055174
    lwz r28, 0xc(r28)
lbl_80055204:
    cmplwi r28, 0x0
    bne lbl_8005516C
    mr r3, r25
    li r4, 0x0
    bl throw_break_check
    mr r3, r25
    li r4, 0x0
    bl damage_handler
    mr r0, r3
    mr r3, r25
    mr r24, r0
    li r4, 0x0
    bl fn_800413E4
    mr r3, r25
    li r4, 0x0
    bl fn_80017B98
    mr r3, r25
    li r4, 0x0
    bl fn_80017B20
    mr r3, r25
    mr r4, r26
    mr r5, r24
    bl sound_chr_hit_noise
    mr r3, r25
    li r4, 0x0
    bl animate_item_on_back_while_running
    mr r3, r25
    li r4, 0x0
    bl fn_80054104
    mr r3, r25
    bl karasu_logic
    b lbl_80055374
lbl_80055284:
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x221c(r4)
    lwz r0, 0x8(r3)
    cmpwi r0, 0x4
    bne lbl_80055374
    lwz r0, 0x8(r4)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80055374
    lwz r3, 0x0(r25)
    clrlwi. r0, r3, 31
    bne lbl_80055374
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_80055374
    lwz r3, 0x1c(r25)
    li r4, 0x1
    cmpwi r3, 0x3
    bne lbl_800552DC
    lwz r0, 0x854(r25)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800552DC
    li r4, 0x0
lbl_800552DC:
    cmpwi r3, 0x8
    bne lbl_800552F4
    lwz r0, 0x854(r25)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800552F4
    li r4, 0x0
lbl_800552F4:
    cmpwi r3, 0x4
    bne lbl_8005530C
    lwz r0, 0x854(r25)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8005530C
    li r4, 0x0
lbl_8005530C:
    cmpwi r4, 0x0
    beq lbl_80055350
    lwz r3, 0x25c(r25)
    lwz r0, 0x260(r25)
    cmpw r3, r0
    bge lbl_80055350
    lwz r3, 0x270(r25)
    addi r0, r3, 0x1
    stw r0, 0x270(r25)
    lwz r0, 0x270(r25)
    cmpwi r0, 0x18
    blt lbl_80055350
    lwz r3, 0x260(r25)
    li r0, 0x0
    subi r3, r3, 0x1
    stw r3, 0x260(r25)
    stw r0, 0x270(r25)
lbl_80055350:
    mr r3, r25
    li r4, 0x7
    bl chakra_meter_add
    lwz r0, 0x154(r25)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80055374
    mr r3, r25
    li r4, 0x1e0
    bl chakra_meter_add
lbl_80055374:
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80055388() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x4
    stw r31, 0xc(r1)
    mr r31, r3
    mr r4, r31
    mtctr r0
lbl_800553A8:
    lwz r3, 0x50(r4)
    cmplwi r3, 0x0
    beq lbl_80055460
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x1d
    beq lbl_80055430
    bge lbl_80055460
    cmpwi r0, 0x3
    beq lbl_800553DC
    b lbl_80055460
lbl_800553DC:
    lwz r0, 0x854(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8005540C
    lwz r3, 0x50(r4)
    lwz r0, 0x4(r3)
    oris r0, r0, 0x18
    stw r0, 0x4(r3)
    lwz r3, 0x50(r4)
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 10, 7
    stw r0, 0x4(r3)
    b lbl_80055460
lbl_8005540C:
    lwz r3, 0x50(r4)
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 13, 10
    stw r0, 0x4(r3)
    lwz r3, 0x50(r4)
    lwz r0, 0x4(r3)
    oris r0, r0, 0xc0
    stw r0, 0x4(r3)
    b lbl_80055460
lbl_80055430:
    lwz r0, 0x854(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80055450
    lwz r3, 0x50(r4)
    lwz r0, 0x4(r3)
    ori r0, r0, 0x1000
    stw r0, 0x4(r3)
    b lbl_80055460
lbl_80055450:
    lwz r3, 0x50(r4)
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 20, 18
    stw r0, 0x4(r3)
lbl_80055460:
    addi r4, r4, 0x30
    bdnz lbl_800553A8
    lwz r0, 0x150(r31)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x150(r31)
    lwz r0, 0x130(r31)
    rlwinm r0, r0, 0, 22, 20
    stw r0, 0x130(r31)
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_800554A4
    lwz r0, 0x130(r31)
    ori r0, r0, 0x400
    stw r0, 0x130(r31)
    lwz r0, 0x148(r31)
    rlwinm r0, r0, 0, 12, 10
    stw r0, 0x148(r31)
lbl_800554A4:
    mr r3, r31
    li r4, 0x0
    bl fn_80041D10
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80055510
    lwz r3, 0xa00(r31)
    cmpwi r3, 0x0
    blt lbl_800554E8
    addi r0, r3, 0xf0
    lis r3, 0x1
    sth r0, 0x800(r31)
    addi r3, r3, -0x8000
    li r0, 0xfff
    stw r3, 0x7fc(r31)
    sth r0, 0x808(r31)
    b lbl_80055504
lbl_800554E8:
    lwz r5, 0x9fc(r31)
    cmpwi r5, 0x0
    blt lbl_80055504
    lwz r4, 0x9f8(r31)
    mr r3, r31
    lwz r6, 0xa04(r31)
    bl fn_80050A04
lbl_80055504:
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0x0(r31)
lbl_80055510:
    lwz r0, 0x870(r31)
    cmpwi r0, 0x0
    beq lbl_8005559C
    stw r0, 0x86c(r31)
    li r4, 0x0
    lis r3, lbl_802261D8@ha
    stw r4, 0x870(r31)
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8005559C
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_8005559C
    lwz r3, 0x34(r31)
    cmplwi r3, 0x0
    beq lbl_8005559C
    lwz r5, 0xc0(r3)
    cmplwi r5, 0x0
    beq lbl_80055578
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_80055578
    lwz r0, 0x86c(r31)
    stw r0, 0x86c(r5)
    stw r4, 0x870(r5)
lbl_80055578:
    lwz r5, 0xc4(r3)
    cmplwi r5, 0x0
    beq lbl_8005559C
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_8005559C
    lwz r0, 0x86c(r31)
    stw r0, 0x86c(r5)
    stw r4, 0x870(r5)
lbl_8005559C:
    mr r3, r31
    li r4, 0x0
    bl fn_8002C800
    mr r0, r3
    mr r3, r31
    mr r4, r0
    bl fn_80042554
    mr r3, r31
    li r4, 0x0
    bl fn_80042960
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    bgt lbl_80055624
    lwz r0, 0x868(r31)
    cmpwi r0, 0x0
    bne lbl_80055624
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80055624
    mr r3, r31
    li r4, 0x0
    bl fn_800427FC
    mr r3, r31
    li r4, 0x0
    bl fn_80017D98
    mr r3, r31
    li r4, 0x0
    bl fn_8002BACC
    mr r3, r31
    li r4, 0x0
    bl fn_8005FE04
    mr r3, r31
    li r4, 0x0
    bl fn_80017CAC
lbl_80055624:
    lwz r3, 0x0(r31)
    li r0, 0x0
    rlwinm r3, r3, 0, 23, 21
    stw r3, 0x0(r31)
    stw r0, 0x158(r31)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
#include "game/chr.h"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)
#define MODEL(c) DP(u8, CU32(c, 0x110))

extern gu32 lbl_802261C8[4];        /* cabezas de las 4 listas de equipo (ChrNode) */
static u8* gcfg_bytes(void) { return (u8*)&lbl_802261D8; }   /* GameCfg por bytes (evita -Warray-bounds) */
static u8* padcfg_bytes(void) { return (u8*)&lbl_802233A8; }
#define GCFG gcfg_bytes()
#define PADCFG padcfg_bytes()
s32 fn_80052F80(void);
void fn_800398C4(void* c, s32 x);
void fn_80041028(void* c, s32 x);
void fn_80040CA8(void* c, s32 x);
void fn_80039A7C(void* c, s32 x);
void fn_801074C0(void);
void update_projectiles(void);
void fn_8010D9F4(void);
void fn_8003995C(void);
void fn_80039048(void* c, s32 x);
void fn_800380BC(void* c, s32 x);
s32 fn_8002B3C8(void);
/* RKO (03/10/26 14:54) — T5.51: la firma era (team, x); el asm pasa (personaje, equipo, 0) y lee r3 y r5 */
void* fn_80053584(void* c, s32 team, s32 x);
s32 fn_80052EA4(void* c, u32 foe);
u32 fn_80053680(void* c, s32 team, s32 x);
void fn_80054958(void* c, s32 x);
void fn_8005466C(void* c, s32 x);
void fn_80042030(void* c, s32 x);
void fn_8001B324(void* c);
void fn_80065CA4(void* m);
void fn_80042160(void* c, s32 x);
void fn_800E6474(void* c);
void fn_8006324C(void* c, s32 x);
void fn_80017088(void* c, s32 x);
void calculate_new_chakra(void* c, s32 x);
void update_ground_push(void* c, s32 x);
void update_air_push(void* c, s32 x);
void fn_80042280(void* c, s32 x);
void fn_80041D10(void* c, s32 x);
void fn_80050A04(void* c, s32 a, s32 b, s32 d);
u32 fn_8002C800(void* c, s32 x);
void fn_80042554(void* c, u32 x);
void fn_80042960(void* c, s32 x);
void fn_800427FC(void* c, s32 x);
void fn_80017D98(void* c, s32 x);
void fn_8002BACC(void* c, s32 x);
void fn_8005FE04(void* c, s32 x);
void fn_80017CAC(void* c, s32 x);

#define FOR_TEAM(t, n) for (n = DP(ChrNode, DP(ChrNode, lbl_802261C8[t].v)->next); n != NULL; n = DP(ChrNode, n->next))

/* actualización de combate de todos los personajes (la llama el script con el personaje a) */
void fn_80054AE4(u8* c) {
    ChrNode* n;
    s32 t;

    if (fn_80052F80() != 0) {
        if (!(CU32(c, 0x0) & 0x400)) {
            for (t = 0; t < 4; t++) {
                FOR_TEAM(t, n) {
                    u8* p = DP(u8, n->chr);

                    CU32(p, 0x0) |= 0x400;
                    fn_800398C4(p, 0);
                    if (CS32(p, 0x868) == 0 && !(CU32(p, 0x150) & 4)) {
                        CS32(p, 0x874) = CS32(p, 0x86C);
                        if (CS32(p, 0x86C) != 0 && CS32(p, 0x86C) > 0) {
                            CS32(p, 0x86C)--;
                        }
                    }
                }
            }
            for (t = 0; t < 4; t++) {
                FOR_TEAM(t, n) fn_80041028(DP(void, n->chr), 0);
            }
            for (t = 0; t < 4; t++) {
                FOR_TEAM(t, n) fn_80040CA8(DP(void, n->chr), 0);
            }
            fn_80039A7C(c, 0);
            fn_801074C0();
            update_projectiles();
            fn_8010D9F4();
            fn_8003995C();
            fn_80039048(c, 0);
            fn_800380BC(c, 0);
            for (t = 0; t < 4; t++) { /* bit 31 de +0x140 = copia del bit 0x100 de +0x128 */
                FOR_TEAM(t, n) {
                    u8* p = DP(u8, n->chr);

                    if (CU32(p, 0x128) & 0x100) {
                        if (!(CU32(p, 0x140) & 0x80000000)) CU32(p, 0x140) |= 0x80000000;
                    } else if (CU32(p, 0x140) & 0x80000000) {
                        CU32(p, 0x140) &= 0x7FFFFFFF;
                    }
                }
            }
            if (fn_8002B3C8() > 1) { /* rivales: el más cercano de otro equipo */
                for (t = 0; t < 4; t++) {
                    FOR_TEAM(t, n) {
                        u8* p = DP(u8, n->chr);
                        u32 f;

                        if (CS32(p, 0x868) != 0 || !((f = CU32(p, 0x0)) & 1)) continue;
                        if ((f & 0x01000000) && CU32(p, 0x40) != 0) continue;
                        if (CS32(GCFG, 0x14) == 0xC || CS32(GCFG, 0x14) == 0xD ||
                            (CU32(GCFG, 0x8) & 0x40000000)) {
                            fn_80053584(p, t, 0);
                        }
                        CS32(p, 0x9DC) = fn_80052EA4(p, CU32(p, 0x40));
                        CU32(p, 0x40) = fn_80053680(p, t, 0);
                        CS32(p, 0x9DC) = fn_80052EA4(p, CU32(p, 0x40));
                        {
                            u8* x = DP(u8, CU32(p, 0x974));
                            u8* q = DP(u8, CU32(x, 0x8));

                            if (q != NULL) {
                                CU32(DP(u8, CU32(q, 0)), 0x40) = CU32(p, 0x40);
                                CS32(DP(u8, CU32(q, 0)), 0x9DC) = CS32(p, 0x9DC);
                            }
                        }
                    }
                }
            }
        }
    } else {
        fn_80041028(c, 0);
    }
    fn_80054958(c, 0);
    fn_8005466C(c, 0);
    fn_80042030(c, 0);
    fn_8001B324(c);
}

/* visibilidad del modelo (bit 0 de sus flags = oculto) */
void fn_80054E84(u8* c, s32 x) {
    s16 vis = 0;
    u8* m;

    if (x == 0) {
        m = MODEL(c);
        fn_80065CA4(m);
        m = MODEL(c);
        if (CU32(m, 0x124) != 0) {
            fn_80065CA4(DP(void, CU32(m, 0x124)));
        }
        fn_80042160(c, 0);
        return;
    }
    if (CS32(c, 0x868) != 0 || (CU32(c, 0x150) & 4)) {
        CU32(MODEL(c), 0x0) |= 1;
        m = DP(u8, CU32(MODEL(c), 0x124));
        if (m != NULL) CU32(m, 0x0) |= 1;
    } else {
        CU32(MODEL(c), 0x0) &= ~1;
        m = DP(u8, CU32(MODEL(c), 0x124));
        if (m != NULL) CU32(m, 0x0) &= ~1;
        switch (CU32(c, 0x4)) { /* máscara de visibilidad por hueco de mando */
        case 0: vis = CS16(PADCFG, 0x14); break;
        case 1: vis = CS16(PADCFG, 0x16); break;
        case 2: vis = CS16(PADCFG, 0x18); break;
        case 3: vis = CS16(PADCFG, 0x1A); break;
        case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            vis = CS16(PADCFG, 0x16);
            break;
        }
    }
    if (!(vis & 1)) CU32(MODEL(c), 0x0) |= 1;
    if (CU32(c, 0x130) & 0x80002) CU32(MODEL(c), 0x0) |= 1;
    if (CU32(c, 0x148) & 0x400) CU32(MODEL(c), 0x0) |= 1;
    fn_800E6474(c);
}

void chr_update_2(u8* c, s32 x) {
    (void)x;
    if (CS32(c, 0x868) == 0 && !(CU32(c, 0x150) & 4)) {
        fn_8006324C(c, 0);
        if (CS32(c, 0x86C) <= 0) {
            fn_80017088(c, 0);
            calculate_new_chakra(c, 0);
            update_ground_push(c, 0);
            update_air_push(c, 0);
        }
    }
    fn_80042280(c, 0);
    CU32(c, 0x0) &= ~0x400;
}

/* RKO (03/10/26 14:54) — T5.51: chr_update (la llama el grupo 0x46/02 de la VM con el personaje c). Prototipos de los
 * callees con callgraph argregs: el asm les pasa r4 = 0, que solo leen fn_80017B20 y chakra_meter_add. */
#include "guest/ppcint.h"
void throw_logic(void* a, void* b);   /* el asm pone r5 = 0, que no lee */
void throw_break_check(void* c);
s32 damage_handler(void* c);
void fn_800413E4(void* c);
void fn_80017B98(void* c);
void fn_80017B20(u8* c, s32 x);
void sound_chr_hit_noise(void* c, u32 f12c, s32 dmg);
void animate_item_on_back_while_running(void* c);
void fn_80054104(void* c);
void karasu_logic(u8* c);
void chakra_meter_add(void* c, s32 x);

/* RKO (03/10/26 14:54) — T5.51: actualización de combate de un personaje.
 * - En combate (+0x868 == 0): para cada personaje a de su equipo y cada b de otro equipo, si el bit «hueco de b» de
 *   a+0x158 está libre, marca a+0x158 y b+0x158 con el hueco del otro y llama a throw_logic(a, b) (agarres, una vez por
 *   pareja y frame). Después, agarres rotos, daño (su retorno va a sound_chr_hit_noise con +0x12C leído al entrar),
 *   física, acciones, objeto a la espalda, fn_80054104 y karasu_logic.
 * - Fuera de combate, en la escena 4 con el bit 0x40000000 de GameCfg+0x8 y el personaje sin los flags 1 ni 0x10:
 *   regenera la vida máxima recuperable (+0x260 baja 1 cada 24 frames mientras +0x25C < +0x260; no en los personajes 3
 *   y 8 con +0x854 & 2 ni en el 4 con +0x854 & 4) y suma chakra: 7 (0 en SCON4, que parchea el `li r4, 7` de
 *   chr_update+0x220) y 0x1E0 más con el bit 8 de +0x154. Todo con relecturas en el orden del asm. */
void chr_update(void* cp) {
    u8* c = cp;
    s32 off = CS32(c, 0x868);
    u32 f12c = CU32(c, 0x12C);

    if (off == 0) {
        ChrNode* a;
        s32 dmg;

        for (a = DP(ChrNode, DP(ChrNode, CU32(c, 0x970))->next); a != NULL; a = DP(ChrNode, a->next)) {
            s32 t;

            for (t = 0; t < 4; t++) {
                u32 head = lbl_802261C8[t].v;
                ChrNode* b;

                if (CU32(DP(u8, a->chr), 0x970) == head) continue;
                for (b = DP(ChrNode, DP(ChrNode, head)->next); b != NULL; b = DP(ChrNode, b->next)) {
                    u8* pb = DP(u8, b->chr);
                    u8* pa = DP(u8, a->chr);
                    u32 bit = PPC_SLW(1, CU32(pb, 0x4));
                    u32 v = CU32(pa, 0x158);

                    if (v & bit) continue;
                    CU32(pa, 0x158) = v | bit;
                    pa = DP(u8, a->chr);
                    pb = DP(u8, b->chr);
                    bit = PPC_SLW(1, CU32(pa, 0x4));
                    CU32(pb, 0x158) = CU32(pb, 0x158) | bit;
                    throw_logic(DP(void, a->chr), DP(void, b->chr));
                }
            }
        }
        throw_break_check(c);
        dmg = damage_handler(c);
        fn_800413E4(c);
        fn_80017B98(c);
        fn_80017B20(c, 0);
        sound_chr_hit_noise(c, f12c, dmg);
        animate_item_on_back_while_running(c);
        fn_80054104(c);
        karasu_logic(c);
        return;
    }
    if (CS32(DP(u8, CU32(GCFG, 0x221C)), 0x8) != 4) return;
    if (!(CU32(GCFG, 0x8) & 0x40000000)) return;
    {
        u32 f = CU32(c, 0x0);
        s32 ch, regen = 1;

        if (f & 1) return;
        if (f & 0x10) return;
        ch = CS32(c, 0x1C);
        if (ch == 3 && (CU32(c, 0x854) & 2)) regen = 0;
        if (ch == 8 && (CU32(c, 0x854) & 2)) regen = 0;
        if (ch == 4 && (CU32(c, 0x854) & 4)) regen = 0;
        if (regen != 0 && CS32(c, 0x25C) < CS32(c, 0x260)) {
            CS32(c, 0x270) = CS32(c, 0x270) + 1;
            if (CS32(c, 0x270) >= 0x18) {
                CS32(c, 0x260) = CS32(c, 0x260) - 1;
                CS32(c, 0x270) = 0;
            }
        }
    }
    chakra_meter_add(c, SCON4() ? 0 : 7);
    if (CU32(c, 0x154) & 8) chakra_meter_add(c, 0x1E0);
}

/* fin de frame del personaje: modelos de las formas ocultos, flags, efectos */
void fn_80055388(u8* c, s32 x) {
    s32 i;

    (void)x;
    for (i = 0; i < 4; i++) {
        u8* m = DP(u8, CU32(c, 0x50 + i * 0x30));

        if (m == NULL) continue;
        CU32(m, 0x0) |= 1;
        switch (CS32(c, 0x1C)) {
        case 3:
            if (CU32(c, 0x854) & 2) {
                CU32(m, 0x4) |= 0x180000;
                CU32(m, 0x4) &= ~0xC00000;
            } else {
                CU32(m, 0x4) &= ~0x180000;
                CU32(m, 0x4) |= 0xC00000;
            }
            break;
        case 0x1D:
            if (CU32(c, 0x854) & 2) CU32(m, 0x4) |= 0x1000;
            else CU32(m, 0x4) &= ~0x1000;
            break;
        }
    }
    CU32(c, 0x150) &= ~0x40;
    CU32(c, 0x130) &= ~0x400;
    if (CU32(c, 0x148) & 0x100000) {
        CU32(c, 0x130) |= 0x400;
        CU32(c, 0x148) &= ~0x100000;
    }
    fn_80041D10(c, 0);
    if (CU32(c, 0x0) & 0x40000000) {
        if (CS32(c, 0xA00) >= 0) {
            CS16(c, 0x800) = (s16)(CS32(c, 0xA00) + 0xF0);
            CU32(c, 0x7FC) = 0x8000;
            CS16(c, 0x808) = 0xFFF;
        } else if (CS32(c, 0x9FC) >= 0) {
            fn_80050A04(c, CS32(c, 0x9F8), CS32(c, 0x9FC), CS32(c, 0xA04));
        }
        CU32(c, 0x0) &= ~0x40000000;
    }
    if (CS32(c, 0x870) != 0) {
        CS32(c, 0x86C) = CS32(c, 0x870);
        CS32(c, 0x870) = 0;
        if ((CU32(GCFG, 0x8) & 0x40000000) && !(CU32(c, 0x0) & 0x20000000)) {
            u8* g = DP(u8, CU32(c, 0x34));

            if (g != NULL) {
                u8* q = DP(u8, CU32(g, 0xC0));

                if (q != NULL && (CU32(q, 0x0) & 1)) {
                    CS32(q, 0x86C) = CS32(c, 0x86C);
                    CS32(q, 0x870) = 0;
                }
                q = DP(u8, CU32(g, 0xC4));
                if (q != NULL && (CU32(q, 0x0) & 1)) {
                    CS32(q, 0x86C) = CS32(c, 0x86C);
                    CS32(q, 0x870) = 0;
                }
            }
        }
    }
    fn_80042554(c, fn_8002C800(c, 0));
    fn_80042960(c, 0);
    if (CS32(c, 0x86C) <= 0 && CS32(c, 0x868) == 0 && !(CU32(c, 0x150) & 4)) {
        fn_800427FC(c, 0);
        fn_80017D98(c, 0);
        fn_8002BACC(c, 0);
        fn_8005FE04(c, 0);
        fn_80017CAC(c, 0);
    }
    CU32(c, 0x0) &= ~0x200;
    CU32(c, 0x158) = 0;
}

/* RKO (29/10/26 11:24) — T5.77 (P2): fn_80054AE0 (0x20/06 de seq9.c), desde el asm: solo blr (el asm le pasa a y b, que no lee) */
void fn_80054AE0(void);

void fn_80054AE0(void) {
}
#endif
