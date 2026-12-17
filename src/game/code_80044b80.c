/* RKO (16/10/26 14:34) — T5.67: game/code_80044b80.c (0x80044B80-0x8004CFAC, G4NJDA; el hueco entre code_80042de8.c y code_8004cfac.c: modo entrenamiento, selección de personajes, menús de combate y pausa; SCON4 parchea 19 puntos (inventory.csv): MatchingFor(G4NJDA); decomp propio desde el asm de GNT4). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void GLIB_DPrintf();
void HSD_ObjDumpStat();
void HSD_VISetConfigure();
void HeapGetLastUnused();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskSendMsg();
void TskSetNextMalloc();
void TskSetPrevMalloc();
void call_HSD_PadRumbleRemoveAll();
void fn_80013324();
void fn_8001397C();
void fn_80013A10();
void fn_80014284();
void fn_80014894();
void fn_800430AC();
void fn_8006B9D4();
void fn_8006BA90();
void fn_8006C448();
void fn_8006F4C4();
void fn_80080A58();
void fn_80082364();
void fn_80082674();
void fn_800828E8();
void fn_80082EDC();
void fn_800878A8();
void fn_80087A28();
void fn_80099DAC();
void fn_800CFFA4();
void fn_800D4248();
void hsdDumpClassStat();
extern u8 jumptable_80208AD4[];
extern u8 jumptable_80208BC0[];
extern u8 jumptable_80208C04[];
extern u8 jumptable_80208C84[];
extern u8 jumptable_80208CA4[];
extern u8 jumptable_80208CC4[];
extern u8 lbl_801FF118[];
extern u8 lbl_801FF494[];
extern u8 lbl_801FF4A4[];
extern u8 lbl_801FFA18[];
extern u8 lbl_801FFA6C[];
extern u8 lbl_802009F8[];
extern u8 lbl_80200A08[];
extern u8 lbl_80208950[];
extern u8 lbl_80211C18[];
extern u8 lbl_80211CB4[];
extern u8 lbl_80211D00[];
extern u8 lbl_80211D4C[];
extern u8 lbl_80211D98[];
extern u8 lbl_80211DE8[];
extern u8 lbl_80211DF8[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222E70[];
extern u8 lbl_80222EB0[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231A8[];
extern u8 lbl_802231E8[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_8024B1C0[];
extern u8 lbl_802769D0[8];
extern u8 lbl_802769D8[8];
extern u8 lbl_802769E0[8];
extern const gf32 lbl_80278A4C;
extern const gf64 lbl_80278A50;
extern const gf64 lbl_80278A58;
extern const gf64 lbl_80278A60;
extern const gf64 lbl_80278A68;
extern const gf64 lbl_80278A7C;
extern const gf64 lbl_80278A84;
extern const u8 lbl_80278A8C[3];
extern const gf64 lbl_80278A90;
extern const u8 lbl_80278A98[5];
extern const u8 lbl_80278AA0[7];
extern const u8 lbl_80278AA8[7];
extern const u8 lbl_80278AB0[7];
extern const u8 lbl_80278AB8[7];
extern const u8 lbl_80278AC0[7];
extern const u8 lbl_80278AC8[7];
extern const u8 lbl_80278AD0[7];
extern const u8 lbl_80278AD8[7];
extern const u8 lbl_80278AE0[7];
extern const u8 lbl_80278AE8[7];
extern const u8 lbl_80278AF0[7];
extern const u8 lbl_80278AF8[7];
extern const u8 lbl_80278B00[7];
extern const u8 lbl_80278B08[7];
extern const u8 lbl_80278B10[7];
extern const u8 lbl_80278B18[7];
extern const u8 lbl_80278B20[7];
extern const u8 lbl_80278B28[7];
extern const u8 lbl_80278B30[7];
extern const u8 lbl_80278B38[7];
extern const u8 lbl_80278B40[7];
extern const u8 lbl_80278B48[7];
extern const u8 lbl_80278B50[7];
extern const u8 lbl_80278B58[7];
extern const u8 lbl_80278B60[7];
extern const u8 lbl_80278B68[7];
extern const u8 lbl_80278B70[7];
extern const u8 lbl_80278B78[7];
extern const u8 lbl_80278B80[7];
extern const u8 lbl_80278B88[7];
extern const u8 lbl_80278B90[7];
extern const u8 lbl_80278B98[7];
extern const u8 lbl_80278BA0[7];
extern const u8 lbl_80278BA8[7];
extern const gf64 lbl_80278BB0;
extern const u8 lbl_80278BB8[6];
extern const gf64 lbl_80278BC0;
extern const u8 lbl_80278BC8[6];
extern const u8 lbl_80278BD0[6];
void memset();
void print_text_to_screen();
void set_text_color();
void set_text_p();
void set_text_position();
void set_text_properties();
void set_text_size();
void sound_queue_add();
void sprintf();
void strlen();
void training_mode_option();
void update_dbg_display_index();
void training_mode_menu_handler();
void training_mode_css_init();
void fn_80045344();
void training_mode_set_defaults();
void camera_task();
void fn_8004572C();
void fn_8004578C();
void fn_800459A4();
void watch_mode_css_init();
void fn_80045F20();
void fn_8004613C();
void fn_8004661C();
void fn_8004666C();
void fn_80046888();
void fn_80046DC8();
void fn_80046E18();
void mission_menu_handler();
void battle_paused_display();
void battle_menu_handler();
void css_init();
void menu_select_strings_task();
void menu_select_strings();
void menu_mission_display();
void fn_80048BF0();
void old_missions_task();
void fn_8004B0DC();
void mission_quit_task();
void fn_8004B454();
void menu_select_quit();
void debug_game_disp();
void fn_8004C1C8();
void fn_8004C380();
void fn_8004C3CC();
void fn_8004C4AC();
void fn_8004C58C();
void fn_8004C8AC();
void fn_8004CA18();
void fn_8004CA64();
void start_menu_debug();

asm void training_mode_menu_handler() {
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
    cmpwi r4, 0x3
    beq lbl_800451E4
    bge lbl_80044BCC
    cmpwi r4, 0x1
    beq lbl_80044C20
    bge lbl_80045184
    cmpwi r4, 0x0
    bge lbl_80044BE4
    b lbl_800452C4
lbl_80044BCC:
    cmpwi r4, 0xf1
    beq lbl_8004526C
    bge lbl_800452C4
    cmpwi r4, 0xf0
    bge lbl_8004525C
    b lbl_800452C4
lbl_80044BE4:
    li r0, 0x0
    lis r4, training_mode_option@ha
    stw r0, 0x24(r28)
    addi r4, r4, training_mode_option@l
    li r5, 0xb
    bl fn_80013A10
    li r3, 0xff
    li r0, 0x0
    stb r3, 0x4(r28)
    stb r0, 0x5(r28)
    stw r28, 0x10(r28)
    lwz r3, 0x1c(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r28)
    b lbl_800452C4
lbl_80044C20:
    lha r0, 0x32(r28)
    cmpwi r0, 0x0
    beq lbl_80044C48
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x0(r3)
    b lbl_80044C60
lbl_80044C48:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x0(r3)
    oris r0, r0, 0x80
    stw r0, 0x0(r3)
lbl_80044C60:
    lha r0, 0x2e(r28)
    cmpwi r0, 0x0
    beq lbl_80044C9C
    lis r4, lbl_802261D8@ha
    lis r3, lbl_802233A8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x221c(r4)
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 10, 8
    stw r0, 0x0(r4)
    lwz r0, 0x4(r3)
    ori r0, r0, 0x4
    stw r0, 0x4(r3)
    b lbl_80044CC8
lbl_80044C9C:
    lis r4, lbl_802261D8@ha
    lis r3, lbl_802233A8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x221c(r4)
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x0(r4)
    oris r0, r0, 0x40
    stw r0, 0x0(r4)
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x4(r3)
lbl_80044CC8:
    lis r3, lbl_80222FB0@ha
    addi r30, r3, lbl_80222FB0@l
    lha r3, 0x2(r30)
    extsh. r0, r3
    bne lbl_80044DF0
    lwz r0, 0x28(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_80044CF4
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_80044DD4
lbl_80044CF4:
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
    li r3, 0x0
    sth r5, 0x4(r4)
    stb r0, 0x7(r28)
    stb r5, 0x2(r28)
    bl fn_800CFFA4
    li r3, 0x1
    bl fn_80014284
    lis r4, lbl_80222EB0@ha
    lis r5, lbl_80222FB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0xe8(r4)
    addi r4, r5, lbl_80222FB0@l
    stw r3, 0x14(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80044D6C
    li r0, 0x3
    stw r0, 0x28(r28)
lbl_80044D6C:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0xa8(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80044D88
    li r0, 0x2
    stw r0, 0x28(r28)
lbl_80044D88:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x68(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80044DA4
    li r0, 0x1
    stw r0, 0x28(r28)
lbl_80044DA4:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80044DC0
    li r0, 0x0
    stw r0, 0x28(r28)
lbl_80044DC0:
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_80044DD4
    subfic r0, r0, -0x1
    stw r0, 0x28(r28)
lbl_80044DD4:
    lis r3, lbl_80222FB0@ha
    lha r4, 0x2(r30)
    addi r3, r3, lbl_80222FB0@l
    lha r0, 0x4(r3)
    xor r0, r4, r0
    sth r0, 0x0(r3)
    b lbl_800452C4
lbl_80044DF0:
    extsh. r0, r3
    ble lbl_80045140
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80044E44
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
lbl_80044E44:
    lis r3, lbl_80222FB0@ha
    li r4, 0x0
    addi r31, r3, lbl_80222FB0@l
    sth r4, 0x4(r31)
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf9
    bne lbl_80044EF8
    stb r4, 0x2(r28)
    lbz r0, 0x7(r28)
    cmplwi r0, 0xa
    bne lbl_80044EA4
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x1
    bne lbl_80044EF8
    li r3, 0xf
    sth r4, 0x2(r30)
    li r0, 0x3
    sth r4, 0x4(r31)
    sth r3, 0x0(r31)
    stw r4, 0x20(r28)
    stw r0, 0x1c(r28)
    b lbl_80044EF8
lbl_80044EA4:
    cmplwi r0, 0xb
    bne lbl_80044EF8
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x0
    bne lbl_80044EF8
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
    b lbl_800452C4
lbl_80044EF8:
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf8
    beq lbl_800452C4
    mr r3, r28
    bl fn_8001397C
    lwz r3, 0x28(r29)
    rlwinm. r0, r3, 0, 22, 22
    bne lbl_80044F34
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_80044F34
    lbz r0, 0x7(r28)
    cmplwi r0, 0x1
    bne lbl_80045038
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80045020
lbl_80044F34:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lis r3, lbl_8022342C@ha
    li r7, -0xa
    li r6, 0x0
    lis r5, lbl_80222FB0@ha
    addi r4, r3, lbl_8022342C@l
    li r0, 0xf
    sth r7, 0x2(r30)
    sth r6, 0x4(r31)
    sth r0, lbl_80222FB0@l(r5)
    stw r6, 0x60(r4)
    lha r3, 0x2c(r28)
    addi r0, r3, 0x11
    stw r6, 0x68(r4)
    stw r0, 0x64(r4)
    lha r0, 0x30(r28)
    cmpwi r0, 0x0
    beq lbl_80044F98
    ori r0, r6, 0x1
    stw r0, 0x68(r4)
lbl_80044F98:
    lha r0, 0x34(r28)
    cmpwi r0, 0x0
    beq lbl_80044FB0
    lwz r0, 0x68(r4)
    ori r0, r0, 0x4
    stw r0, 0x68(r4)
lbl_80044FB0:
    lha r0, 0x38(r28)
    cmpwi r0, 0x0
    beq lbl_80044FC8
    lwz r0, 0x68(r4)
    ori r0, r0, 0x10
    stw r0, 0x68(r4)
lbl_80044FC8:
    lha r0, 0x40(r28)
    cmpwi r0, 0x0
    beq lbl_80044FE0
    lwz r0, 0x68(r4)
    ori r0, r0, 0xc000
    stw r0, 0x68(r4)
lbl_80044FE0:
    lha r0, 0x42(r28)
    cmpwi r0, 0x0
    beq lbl_80044FF8
    lwz r0, 0x68(r4)
    ori r0, r0, 0x8
    stw r0, 0x68(r4)
lbl_80044FF8:
    lha r0, 0x44(r28)
    cmpwi r0, 0x0
    beq lbl_80045010
    lwz r0, 0x68(r4)
    oris r0, r0, 0x8
    stw r0, 0x68(r4)
lbl_80045010:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl TskSendMsg
    b lbl_800452C4
lbl_80045020:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800452C4
lbl_80045038:
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800452C4
    li r0, 0xf8
    stb r0, 0x2(r28)
    lbz r0, 0x7(r28)
    cmpwi r0, 0xa
    beq lbl_800450A8
    bge lbl_80045064
    cmpwi r0, 0x9
    bge lbl_80045070
    b lbl_80045120
lbl_80045064:
    cmpwi r0, 0xc
    bge lbl_80045120
    b lbl_800450F8
lbl_80045070:
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80045128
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
    b lbl_80045128
lbl_800450A8:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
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
    b lbl_80045128
lbl_800450F8:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl menu_select_quit
    b lbl_80045128
lbl_80045120:
    li r0, 0x0
    stb r0, 0x2(r28)
lbl_80045128:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800452C4
lbl_80045140:
    extsh. r0, r3
    bge lbl_80045150
    addi r0, r3, 0x1
    sth r0, 0x2(r30)
lbl_80045150:
    lha r0, 0x2(r30)
    cmpwi r0, 0x0
    bne lbl_80045174
    li r3, -0x1
    bl fn_800CFFA4
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lwz r3, 0x14(r3)
    bl fn_80014284
lbl_80045174:
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800452C4
lbl_80045184:
    lwz r4, 0x20(r28)
    addi r0, r4, 0x1
    stw r0, 0x20(r28)
    lwz r0, 0x20(r28)
    cmpwi r0, 0xa
    ble lbl_800452C4
    lbz r0, 0x7(r28)
    cmplwi r0, 0xa
    bne lbl_800451D8
    bl training_mode_set_defaults
    lis r3, lbl_80222FB0@ha
    li r5, 0x0
    addi r4, r3, lbl_80222FB0@l
    li r0, 0xf
    sth r5, 0x2(r4)
    li r3, 0x1
    sth r0, 0x0(r4)
    bl TskSendMsg
    li r0, 0x1
    stw r0, 0x1c(r28)
    b lbl_800452C4
lbl_800451D8:
    li r0, 0xf0
    stw r0, 0x1c(r28)
    b lbl_800452C4
lbl_800451E4:
    lwz r4, 0x20(r28)
    addi r0, r4, 0x1
    stw r0, 0x20(r28)
    lwz r0, 0x20(r28)
    cmpwi r0, 0xa
    ble lbl_800452C4
    lis r4, lbl_802261D8@ha
    lwzu r0, lbl_802261D8@l(r4)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x0(r4)
    bl training_mode_set_defaults
    li r3, 0x3c
    li r4, 0x100
    li r5, 0x0
    li r6, 0x1
    li r7, 0x7
    bl fn_80099DAC
    li r3, -0x1
    bl fn_800CFFA4
    li r3, 0x1
    bl TskSendMsg
    lis r3, lbl_80222FB0@ha
    li r0, 0x0
    addi r4, r3, lbl_80222FB0@l
    li r3, 0xf
    sth r0, 0x2(r4)
    li r0, 0x1
    sth r3, 0x0(r4)
    stw r0, 0x1c(r28)
    b lbl_800452C4
lbl_8004525C:
    addi r0, r4, 0x1
    li r3, 0x0
    stw r0, 0x1c(r28)
    bl fn_80087A28
lbl_8004526C:
    li r0, -0x1
    lis r3, lbl_802233A8@ha
    stw r0, 0x1c(r28)
    addi r5, r3, lbl_802233A8@l
    lis r6, lbl_8022342C@ha
    lis r3, lbl_80222BA8@ha
    lwz r0, 0x4(r5)
    lis r4, lbl_80222FB0@ha
    lwz r9, 0x24(r28)
    addi r8, r6, lbl_8022342C@l
    ori r0, r0, 0x4
    addi r6, r4, lbl_80222FB0@l
    li r7, 0x0
    stw r9, 0x5c(r8)
    addi r3, r3, lbl_80222BA8@l
    mr r4, r28
    stw r7, 0x8(r6)
    stw r7, 0x10(r6)
    stw r0, 0x4(r5)
    bl SLIB_M_Free__FUlPv
    li r3, -0x1
    b lbl_800452D0
lbl_800452C4:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
lbl_800452D0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void training_mode_css_init() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x48
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r5, training_mode_menu_handler@ha
    lis r4, lbl_80222FB0@ha
    addi r4, r4, lbl_80222FB0@l
    li r0, 0x0
    addi r5, r5, training_mode_menu_handler@l
    stw r3, 0x10(r4)
    stw r5, 0x8(r4)
    stw r0, 0x1c(r3)
    bl training_mode_set_defaults
    lwz r0, 0x14(r1)
    li r3, 0x0
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80045344() {
    nofralloc
    blr
}

asm void training_mode_set_defaults() {
    nofralloc
    li r5, 0x0
    lis r4, lbl_802233A8@ha
    sth r5, 0x2c(r3)
    li r0, 0x1
    addi r4, r4, lbl_802233A8@l
    sth r0, 0x2e(r3)
    sth r0, 0x30(r3)
    sth r0, 0x32(r3)
    sth r5, 0x34(r3)
    sth r5, 0x36(r3)
    sth r5, 0x38(r3)
    sth r5, 0x3a(r3)
    sth r5, 0x3c(r3)
    sth r5, 0x3e(r3)
    sth r0, 0x40(r3)
    sth r5, 0x42(r3)
    sth r5, 0x44(r3)
    lwz r0, 0x4(r4)
    ori r0, r0, 0x4
    stw r0, 0x4(r4)
    blr
}

asm void camera_task() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    cmplwi r4, 0x0
    lis r4, lbl_801FF118@ha
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    mr r31, r3
    stw r30, 0x78(r1)
    stw r29, 0x74(r1)
    addi r29, r4, lbl_801FF118@l
    beq lbl_800453D0
    li r3, 0x0
    b lbl_80045710
lbl_800453D0:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xf0
    beq lbl_80045664
    bge lbl_800453F8
    cmpwi r0, 0x1
    beq lbl_80045458
    bge lbl_8004570C
    cmpwi r0, 0x0
    bge lbl_80045404
    b lbl_8004570C
lbl_800453F8:
    cmpwi r0, 0xf2
    bge lbl_8004570C
    b lbl_800456B8
lbl_80045404:
    li r4, 0x0
    lis r3, lbl_802261D8@ha
    stw r4, 0x4(r31)
    li r0, 0x1
    addi r3, r3, lbl_802261D8@l
    stw r0, 0x0(r31)
    sth r4, 0x10(r31)
    lwz r3, 0x221c(r3)
    cmplwi r3, 0x0
    beq lbl_80045440
    lwz r3, 0x40(r3)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    beq lbl_80045440
    sth r0, 0x10(r31)
lbl_80045440:
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_8004570C
    li r0, 0xf8
    stb r0, 0x2(r3)
    b lbl_8004570C
lbl_80045458:
    addi r3, r1, 0x10
    addi r4, r29, 0x918
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    mr r30, r3
    addi r3, r1, 0x10
    addi r8, r1, 0x8
    li r4, 0x12
    li r5, 0x12
    li r6, 0x0
    li r7, 0x0
    bl fn_80080A58
    lfs f0, lbl_80278A4C(r2)
    addi r0, r30, 0x1
    mulli r0, r0, 0x12
    li r3, 0x0
    fsubs f0, f1, f0
    li r5, 0x58
    li r6, 0xa0
    extsh r7, r0
    fctiwz f0, f0
    li r8, 0x70
    li r9, 0x0
    stfd f0, 0x60(r1)
    lwz r4, 0x64(r1)
    bl fn_80082674
    addi r8, r29, 0x924
    li r3, 0x126
    li r4, 0x60
    li r5, 0x18
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    lha r0, 0x10(r31)
    li r7, -0x1
    cmpwi r0, 0x0
    bne lbl_80045500
    lis r3, 0xff80
    addi r7, r3, 0x20ff
lbl_80045500:
    addi r8, r29, 0x930
    li r3, 0x126
    li r4, 0x76
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    lha r0, 0x10(r31)
    li r7, -0x1
    cmpwi r0, 0x1
    bne lbl_80045534
    lis r3, 0xff80
    addi r7, r3, 0x20ff
lbl_80045534:
    addi r8, r29, 0x93c
    li r3, 0x126
    li r4, 0x8e
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    lha r0, 0x10(r31)
    li r7, -0x1
    cmpwi r0, 0x2
    bne lbl_80045568
    lis r3, 0xff80
    addi r7, r3, 0x20ff
lbl_80045568:
    addi r8, r29, 0x948
    li r3, 0x126
    li r4, 0xa6
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    lwz r4, 0xc(r31)
    lis r3, 0x1
    addi r0, r3, 0x8
    lwz r4, 0x20(r4)
    and. r0, r4, r0
    beq lbl_800455D8
    lha r3, 0x10(r31)
    subi r0, r3, 0x1
    sth r0, 0x10(r31)
    lha r0, 0x10(r31)
    cmpwi r0, 0x0
    bge lbl_800455BC
    li r0, 0x2
    sth r0, 0x10(r31)
lbl_800455BC:
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80045620
lbl_800455D8:
    lis r3, 0x2
    addi r0, r3, 0x4
    and. r0, r4, r0
    beq lbl_80045620
    lha r3, 0x10(r31)
    addi r0, r3, 0x1
    sth r0, 0x10(r31)
    lha r0, 0x10(r31)
    cmpwi r0, 0x2
    ble lbl_80045608
    li r0, 0x0
    sth r0, 0x10(r31)
lbl_80045608:
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80045620:
    lwz r3, 0xc(r31)
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80045640
    li r3, 0x0
    li r0, 0xf0
    stw r3, 0x4(r31)
    stw r0, 0x0(r31)
lbl_80045640:
    lwz r3, 0xc(r31)
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8004570C
    li r3, 0x1
    li r0, 0xf0
    stw r3, 0x4(r31)
    stw r0, 0x0(r31)
    b lbl_8004570C
lbl_80045664:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    bne lbl_8004568C
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800456AC
lbl_8004568C:
    cmpwi r0, 0x1
    bne lbl_800456AC
    li r3, 0x300
    li r4, 0x6
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800456AC:
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
lbl_800456B8:
    li r0, -0x1
    stw r0, 0x0(r31)
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_800456D4
    li r0, 0xf9
    stb r0, 0x2(r3)
lbl_800456D4:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    bne lbl_800456F4
    lis r3, lbl_8022342C@ha
    lha r0, 0x10(r31)
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x5c(r3)
    b lbl_80045704
lbl_800456F4:
    lis r3, lbl_8022342C@ha
    li r0, -0x1
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x5c(r3)
lbl_80045704:
    mr r3, r31
    bl TskFree
lbl_8004570C:
    li r3, 0x0
lbl_80045710:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8004572C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, camera_task@ha
    stw r0, 0x14(r1)
    addi r0, r5, camera_task@l
    li r5, 0x14
    stw r31, 0xc(r1)
    mr r31, r4
    mr r4, r0
    stw r30, 0x8(r1)
    mr r30, r3
    li r3, 0xb
    bl TskSetPrevMalloc
    li r0, 0x0
    stw r0, 0x0(r3)
    stw r31, 0xc(r3)
    stw r30, 0x8(r3)
    li r3, 0x0
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004578C() {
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
    bne lbl_800457C8
    lis r3, 0xff80
    addi r30, r3, 0x20ff
lbl_800457C8:
    subic. r0, r31, 0x100
    li r29, 0x11c
    li r28, 0x60
    beq lbl_800457E4
    mulli r3, r0, 0x12
    li r29, 0xcc
    addi r28, r3, 0x64
lbl_800457E4:
    li r3, 0x12
    li r4, 0x12
    bl set_text_size
    mr r3, r30
    bl set_text_color
    extsh r3, r29
    extsh r4, r28
    bl set_text_position
    cmpwi r31, 0x102
    beq lbl_8004590C
    bge lbl_80045830
    cmpwi r31, 0x100
    beq lbl_8004584C
    bge lbl_800458E8
    cmpwi r31, 0x5
    bge lbl_80045978
    cmpwi r31, 0x1
    bge lbl_80045980
    b lbl_80045978
lbl_80045830:
    cmpwi r31, 0x1ff
    beq lbl_80045980
    bge lbl_80045978
    cmpwi r31, 0x104
    beq lbl_80045954
    bge lbl_80045978
    b lbl_80045930
lbl_8004584C:
    lis r4, lbl_801FFA6C@ha
    addi r3, r1, 0x10
    addi r4, r4, lbl_801FFA6C@l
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
    b lbl_80045980
lbl_800458E8:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A58(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80045980
lbl_8004590C:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A60(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80045980
lbl_80045930:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A7C(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80045980
lbl_80045954:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A68(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80045980
lbl_80045978:
    li r3, 0x1
    b lbl_80045984
lbl_80045980:
    li r3, 0x0
lbl_80045984:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_800459A4() {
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
    beq lbl_80045E2C
    bge lbl_800459E8
    cmpwi r4, 0x0
    beq lbl_80045A00
    bge lbl_80045A3C
    b lbl_80045EA4
lbl_800459E8:
    cmpwi r4, 0xf1
    beq lbl_80045E60
    bge lbl_80045EA4
    cmpwi r4, 0xf0
    bge lbl_80045E50
    b lbl_80045EA4
lbl_80045A00:
    li r0, 0x0
    lis r4, fn_8004578C@ha
    stw r0, 0x24(r28)
    addi r4, r4, fn_8004578C@l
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
    b lbl_80045EA4
lbl_80045A3C:
    lis r3, lbl_80222FB0@ha
    addi r30, r3, lbl_80222FB0@l
    lha r3, 0x2(r30)
    extsh. r0, r3
    bne lbl_80045B64
    lwz r0, 0x28(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_80045A68
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_80045B48
lbl_80045A68:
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
    li r3, 0x0
    sth r5, 0x4(r4)
    stb r0, 0x7(r28)
    stb r5, 0x2(r28)
    bl fn_800CFFA4
    li r3, 0x1
    bl fn_80014284
    lis r4, lbl_80222EB0@ha
    lis r5, lbl_80222FB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0xe8(r4)
    addi r4, r5, lbl_80222FB0@l
    stw r3, 0x14(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80045AE0
    li r0, 0x3
    stw r0, 0x28(r28)
lbl_80045AE0:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0xa8(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80045AFC
    li r0, 0x2
    stw r0, 0x28(r28)
lbl_80045AFC:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x68(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80045B18
    li r0, 0x1
    stw r0, 0x28(r28)
lbl_80045B18:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80045B34
    li r0, 0x0
    stw r0, 0x28(r28)
lbl_80045B34:
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_80045B48
    subfic r0, r0, -0x1
    stw r0, 0x28(r28)
lbl_80045B48:
    lis r3, lbl_80222FB0@ha
    lha r4, 0x2(r30)
    addi r3, r3, lbl_80222FB0@l
    lha r0, 0x4(r3)
    xor r0, r4, r0
    sth r0, 0x0(r3)
    b lbl_80045EA4
lbl_80045B64:
    extsh. r0, r3
    ble lbl_80045DE8
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80045BB8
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
lbl_80045BB8:
    lis r3, lbl_80222FB0@ha
    li r4, 0x0
    addi r31, r3, lbl_80222FB0@l
    sth r4, 0x4(r31)
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf9
    bne lbl_80045C7C
    stb r4, 0x2(r28)
    lbz r0, 0x7(r28)
    cmplwi r0, 0x4
    bne lbl_80045C30
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x0
    bne lbl_80045C7C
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
    b lbl_80045EA4
lbl_80045C30:
    cmplwi r0, 0x3
    bne lbl_80045C7C
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x5c(r3)
    cmpwi r0, -0x1
    beq lbl_80045C7C
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r5, 0x221c(r3)
    cmplwi r5, 0x0
    beq lbl_80045C7C
    lwz r5, 0x40(r5)
    cmplwi r5, 0x0
    beq lbl_80045C7C
    stw r0, 0x14(r5)
    lwz r3, 0x221c(r3)
    lwz r3, 0x40(r3)
    stw r4, 0x48(r3)
lbl_80045C7C:
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf8
    beq lbl_80045EA4
    mr r3, r28
    bl fn_8001397C
    lwz r3, 0x28(r29)
    rlwinm. r0, r3, 0, 22, 22
    bne lbl_80045CB8
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_80045CB8
    lbz r0, 0x7(r28)
    cmplwi r0, 0x1
    bne lbl_80045D08
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80045CF0
lbl_80045CB8:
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
    b lbl_80045EA4
lbl_80045CF0:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80045EA4
lbl_80045D08:
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80045EA4
    li r0, 0xf8
    stb r0, 0x2(r28)
    lbz r0, 0x7(r28)
    cmpwi r0, 0x3
    beq lbl_80045D78
    bge lbl_80045D34
    cmpwi r0, 0x2
    bge lbl_80045D40
    b lbl_80045DC8
lbl_80045D34:
    cmpwi r0, 0x5
    bge lbl_80045DC8
    b lbl_80045DA0
lbl_80045D40:
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80045DD0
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
    b lbl_80045DD0
lbl_80045D78:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl fn_8004572C
    b lbl_80045DD0
lbl_80045DA0:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl menu_select_quit
    b lbl_80045DD0
lbl_80045DC8:
    li r0, 0x0
    stb r0, 0x2(r28)
lbl_80045DD0:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80045EA4
lbl_80045DE8:
    extsh. r0, r3
    bge lbl_80045DF8
    addi r0, r3, 0x1
    sth r0, 0x2(r30)
lbl_80045DF8:
    lha r0, 0x2(r30)
    cmpwi r0, 0x0
    bne lbl_80045E1C
    li r3, -0x1
    bl fn_800CFFA4
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lwz r3, 0x14(r3)
    bl fn_80014284
lbl_80045E1C:
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80045EA4
lbl_80045E2C:
    lwz r3, 0x20(r28)
    addi r0, r3, 0x1
    stw r0, 0x20(r28)
    lwz r0, 0x20(r28)
    cmpwi r0, 0xa
    ble lbl_80045EA4
    li r0, 0xf0
    stw r0, 0x1c(r28)
    b lbl_80045EA4
lbl_80045E50:
    addi r0, r4, 0x1
    li r3, 0x0
    stw r0, 0x1c(r28)
    bl fn_80087A28
lbl_80045E60:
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
    b lbl_80045EB0
lbl_80045EA4:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
lbl_80045EB0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void watch_mode_css_init() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x2c
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r5, fn_800459A4@ha
    lis r4, lbl_80222FB0@ha
    addi r4, r4, lbl_80222FB0@l
    li r0, 0x0
    addi r5, r5, fn_800459A4@l
    stw r3, 0x10(r4)
    stw r5, 0x8(r4)
    stw r0, 0x1c(r3)
    li r3, 0x0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80045F20() {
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
    bne lbl_80045F5C
    lis r3, 0xff80
    addi r30, r3, 0x20ff
lbl_80045F5C:
    subic. r0, r31, 0x100
    li r29, 0x11c
    li r28, 0x60
    beq lbl_80045F78
    mulli r3, r0, 0x12
    li r29, 0xcc
    addi r28, r3, 0x64
lbl_80045F78:
    li r3, 0x12
    li r4, 0x12
    bl set_text_size
    mr r3, r30
    bl set_text_color
    extsh r3, r29
    extsh r4, r28
    bl set_text_position
    cmpwi r31, 0x102
    beq lbl_800460A0
    bge lbl_80045FC4
    cmpwi r31, 0x100
    beq lbl_80045FE0
    bge lbl_8004607C
    cmpwi r31, 0x5
    bge lbl_80046110
    cmpwi r31, 0x1
    bge lbl_80046118
    b lbl_80046110
lbl_80045FC4:
    cmpwi r31, 0x1ff
    beq lbl_80046118
    bge lbl_80046110
    cmpwi r31, 0x104
    beq lbl_800460EC
    bge lbl_80046110
    b lbl_800460C4
lbl_80045FE0:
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
    b lbl_80046118
lbl_8004607C:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A58(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80046118
lbl_800460A0:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A60(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80046118
lbl_800460C4:
    lis r3, lbl_801FF4A4@ha
    mr r4, r28
    addi r8, r3, lbl_801FF4A4@l
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    b lbl_80046118
lbl_800460EC:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A68(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80046118
lbl_80046110:
    li r3, 0x1
    b lbl_8004611C
lbl_80046118:
    li r3, 0x0
lbl_8004611C:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8004613C() {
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
    beq lbl_80046578
    bge lbl_80046180
    cmpwi r4, 0x0
    beq lbl_80046198
    bge lbl_800461D4
    b lbl_800465F0
lbl_80046180:
    cmpwi r4, 0xf1
    beq lbl_800465AC
    bge lbl_800465F0
    cmpwi r4, 0xf0
    bge lbl_8004659C
    b lbl_800465F0
lbl_80046198:
    li r0, 0x0
    lis r4, fn_80045F20@ha
    stw r0, 0x24(r28)
    addi r4, r4, fn_80045F20@l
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
    b lbl_800465F0
lbl_800461D4:
    lis r3, lbl_80222FB0@ha
    addi r30, r3, lbl_80222FB0@l
    lha r3, 0x2(r30)
    extsh. r0, r3
    bne lbl_800462FC
    lwz r0, 0x28(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_80046200
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_800462E0
lbl_80046200:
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
    li r3, 0x0
    sth r5, 0x4(r4)
    stb r0, 0x7(r28)
    stb r5, 0x2(r28)
    bl fn_800CFFA4
    li r3, 0x1
    bl fn_80014284
    lis r4, lbl_80222EB0@ha
    lis r5, lbl_80222FB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0xe8(r4)
    addi r4, r5, lbl_80222FB0@l
    stw r3, 0x14(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80046278
    li r0, 0x3
    stw r0, 0x28(r28)
lbl_80046278:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0xa8(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80046294
    li r0, 0x2
    stw r0, 0x28(r28)
lbl_80046294:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x68(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800462B0
    li r0, 0x1
    stw r0, 0x28(r28)
lbl_800462B0:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800462CC
    li r0, 0x0
    stw r0, 0x28(r28)
lbl_800462CC:
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_800462E0
    subfic r0, r0, -0x1
    stw r0, 0x28(r28)
lbl_800462E0:
    lis r3, lbl_80222FB0@ha
    lha r4, 0x2(r30)
    addi r3, r3, lbl_80222FB0@l
    lha r0, 0x4(r3)
    xor r0, r4, r0
    sth r0, 0x0(r3)
    b lbl_800465F0
lbl_800462FC:
    extsh. r0, r3
    ble lbl_80046534
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80046350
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
lbl_80046350:
    lis r3, lbl_80222FB0@ha
    li r4, 0x0
    addi r31, r3, lbl_80222FB0@l
    sth r4, 0x4(r31)
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf9
    bne lbl_800463C8
    stb r4, 0x2(r28)
    lbz r0, 0x7(r28)
    cmplwi r0, 0x4
    bne lbl_800463C8
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x0
    bne lbl_800463C8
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
    b lbl_800465F0
lbl_800463C8:
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf8
    beq lbl_800465F0
    mr r3, r28
    bl fn_8001397C
    lwz r3, 0x28(r29)
    rlwinm. r0, r3, 0, 22, 22
    bne lbl_80046404
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_80046404
    lbz r0, 0x7(r28)
    cmplwi r0, 0x1
    bne lbl_80046454
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_8004643C
lbl_80046404:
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
    b lbl_800465F0
lbl_8004643C:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800465F0
lbl_80046454:
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800465F0
    li r0, 0xf8
    stb r0, 0x2(r28)
    lbz r0, 0x7(r28)
    cmpwi r0, 0x3
    beq lbl_800464C4
    bge lbl_80046480
    cmpwi r0, 0x2
    bge lbl_8004648C
    b lbl_80046514
lbl_80046480:
    cmpwi r0, 0x5
    bge lbl_80046514
    b lbl_800464EC
lbl_8004648C:
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_8004651C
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
    b lbl_8004651C
lbl_800464C4:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl fn_8004B0DC
    b lbl_8004651C
lbl_800464EC:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl menu_select_quit
    b lbl_8004651C
lbl_80046514:
    li r0, 0x0
    stb r0, 0x2(r28)
lbl_8004651C:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800465F0
lbl_80046534:
    extsh. r0, r3
    bge lbl_80046544
    addi r0, r3, 0x1
    sth r0, 0x2(r30)
lbl_80046544:
    lha r0, 0x2(r30)
    cmpwi r0, 0x0
    bne lbl_80046568
    li r3, -0x1
    bl fn_800CFFA4
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lwz r3, 0x14(r3)
    bl fn_80014284
lbl_80046568:
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800465F0
lbl_80046578:
    lwz r3, 0x20(r28)
    addi r0, r3, 0x1
    stw r0, 0x20(r28)
    lwz r0, 0x20(r28)
    cmpwi r0, 0xa
    ble lbl_800465F0
    li r0, 0xf0
    stw r0, 0x1c(r28)
    b lbl_800465F0
lbl_8004659C:
    addi r0, r4, 0x1
    li r3, 0x0
    stw r0, 0x1c(r28)
    bl fn_80087A28
lbl_800465AC:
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
    b lbl_800465FC
lbl_800465F0:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
lbl_800465FC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8004661C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x2c
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r5, fn_8004613C@ha
    lis r4, lbl_80222FB0@ha
    addi r4, r4, lbl_80222FB0@l
    li r0, 0x0
    addi r5, r5, fn_8004613C@l
    stw r3, 0x10(r4)
    stw r5, 0x8(r4)
    stw r0, 0x1c(r3)
    li r3, 0x0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004666C() {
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
    bne lbl_800466A8
    lis r3, 0xff80
    addi r30, r3, 0x20ff
lbl_800466A8:
    subic. r0, r31, 0x100
    li r29, 0x11c
    li r28, 0x60
    beq lbl_800466C4
    mulli r3, r0, 0x12
    li r29, 0xcc
    addi r28, r3, 0x64
lbl_800466C4:
    li r3, 0x12
    li r4, 0x12
    bl set_text_size
    mr r3, r30
    bl set_text_color
    extsh r3, r29
    extsh r4, r28
    bl set_text_position
    cmpwi r31, 0x102
    beq lbl_800467EC
    bge lbl_80046710
    cmpwi r31, 0x100
    beq lbl_8004672C
    bge lbl_800467C8
    cmpwi r31, 0x5
    bge lbl_8004685C
    cmpwi r31, 0x1
    bge lbl_80046864
    b lbl_8004685C
lbl_80046710:
    cmpwi r31, 0x1ff
    beq lbl_80046864
    bge lbl_8004685C
    cmpwi r31, 0x104
    beq lbl_80046838
    bge lbl_8004685C
    b lbl_80046810
lbl_8004672C:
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
    b lbl_80046864
lbl_800467C8:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A58(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80046864
lbl_800467EC:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A60(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80046864
lbl_80046810:
    lis r3, lbl_801FFA18@ha
    mr r4, r28
    addi r8, r3, lbl_801FFA18@l
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    b lbl_80046864
lbl_80046838:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A68(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80046864
lbl_8004685C:
    li r3, 0x1
    b lbl_80046868
lbl_80046864:
    li r3, 0x0
lbl_80046868:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_80046888() {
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
    beq lbl_80046CEC
    bge lbl_800468CC
    cmpwi r4, 0x0
    beq lbl_800468E4
    bge lbl_80046920
    b lbl_80046D9C
lbl_800468CC:
    cmpwi r4, 0xf1
    beq lbl_80046D58
    bge lbl_80046D9C
    cmpwi r4, 0xf0
    bge lbl_80046D48
    b lbl_80046D9C
lbl_800468E4:
    li r0, 0x0
    lis r4, fn_8004666C@ha
    stw r0, 0x24(r28)
    addi r4, r4, fn_8004666C@l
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
    b lbl_80046D9C
lbl_80046920:
    lis r3, lbl_80222FB0@ha
    addi r30, r3, lbl_80222FB0@l
    lha r3, 0x2(r30)
    extsh. r0, r3
    bne lbl_80046A48
    lwz r0, 0x28(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_8004694C
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_80046A2C
lbl_8004694C:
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
    li r3, 0x0
    sth r5, 0x4(r4)
    stb r0, 0x7(r28)
    stb r5, 0x2(r28)
    bl fn_800CFFA4
    li r3, 0x1
    bl fn_80014284
    lis r4, lbl_80222EB0@ha
    lis r5, lbl_80222FB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0xe8(r4)
    addi r4, r5, lbl_80222FB0@l
    stw r3, 0x14(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800469C4
    li r0, 0x3
    stw r0, 0x28(r28)
lbl_800469C4:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0xa8(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800469E0
    li r0, 0x2
    stw r0, 0x28(r28)
lbl_800469E0:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x68(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800469FC
    li r0, 0x1
    stw r0, 0x28(r28)
lbl_800469FC:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80046A18
    li r0, 0x0
    stw r0, 0x28(r28)
lbl_80046A18:
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_80046A2C
    subfic r0, r0, -0x1
    stw r0, 0x28(r28)
lbl_80046A2C:
    lis r3, lbl_80222FB0@ha
    lha r4, 0x2(r30)
    addi r3, r3, lbl_80222FB0@l
    lha r0, 0x4(r3)
    xor r0, r4, r0
    sth r0, 0x0(r3)
    b lbl_80046D9C
lbl_80046A48:
    extsh. r0, r3
    ble lbl_80046CA8
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80046A9C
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
lbl_80046A9C:
    lis r3, lbl_80222FB0@ha
    li r4, 0x0
    addi r31, r3, lbl_80222FB0@l
    sth r4, 0x4(r31)
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf9
    bne lbl_80046B14
    stb r4, 0x2(r28)
    lbz r0, 0x7(r28)
    cmplwi r0, 0x4
    bne lbl_80046B14
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x0
    bne lbl_80046B14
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
    b lbl_80046D9C
lbl_80046B14:
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf8
    beq lbl_80046D9C
    mr r3, r28
    bl fn_8001397C
    lwz r3, 0x28(r29)
    rlwinm. r0, r3, 0, 22, 22
    bne lbl_80046B50
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_80046B50
    lbz r0, 0x7(r28)
    cmplwi r0, 0x1
    bne lbl_80046BA0
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80046B88
lbl_80046B50:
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
    b lbl_80046D9C
lbl_80046B88:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80046D9C
lbl_80046BA0:
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80046D9C
    li r0, 0xf8
    stb r0, 0x2(r28)
    lbz r0, 0x7(r28)
    cmpwi r0, 0x3
    beq lbl_80046C10
    bge lbl_80046BCC
    cmpwi r0, 0x2
    bge lbl_80046BD8
    b lbl_80046C88
lbl_80046BCC:
    cmpwi r0, 0x5
    bge lbl_80046C88
    b lbl_80046C60
lbl_80046BD8:
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80046C90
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
    b lbl_80046C90
lbl_80046C10:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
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
    b lbl_80046C90
lbl_80046C60:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl menu_select_quit
    b lbl_80046C90
lbl_80046C88:
    li r0, 0x0
    stb r0, 0x2(r28)
lbl_80046C90:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80046D9C
lbl_80046CA8:
    extsh. r0, r3
    bge lbl_80046CB8
    addi r0, r3, 0x1
    sth r0, 0x2(r30)
lbl_80046CB8:
    lha r0, 0x2(r30)
    cmpwi r0, 0x0
    bne lbl_80046CDC
    li r3, -0x1
    bl fn_800CFFA4
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lwz r3, 0x14(r3)
    bl fn_80014284
lbl_80046CDC:
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80046D9C
lbl_80046CEC:
    lwz r3, 0x20(r28)
    addi r0, r3, 0x1
    stw r0, 0x20(r28)
    lwz r0, 0x20(r28)
    cmpwi r0, 0xa
    ble lbl_80046D9C
    lbz r0, 0x7(r28)
    cmplwi r0, 0x3
    bne lbl_80046D3C
    lis r3, lbl_80222FB0@ha
    li r5, 0x0
    addi r4, r3, lbl_80222FB0@l
    li r0, 0xf
    sth r5, 0x2(r4)
    li r3, 0x1
    sth r0, 0x0(r4)
    bl TskSendMsg
    li r0, 0x1
    stw r0, 0x1c(r28)
    b lbl_80046D9C
lbl_80046D3C:
    li r0, 0xf0
    stw r0, 0x1c(r28)
    b lbl_80046D9C
lbl_80046D48:
    addi r0, r4, 0x1
    li r3, 0x0
    stw r0, 0x1c(r28)
    bl fn_80087A28
lbl_80046D58:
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
    b lbl_80046DA8
lbl_80046D9C:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
lbl_80046DA8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80046DC8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x2c
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r5, fn_80046888@ha
    lis r4, lbl_80222FB0@ha
    addi r4, r4, lbl_80222FB0@l
    li r0, 0x0
    addi r5, r5, fn_80046888@l
    stw r3, 0x10(r4)
    stw r5, 0x8(r4)
    stw r0, 0x1c(r3)
    li r3, 0x0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80046E18() {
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
    bne lbl_80046E54
    lis r3, 0xff80
    addi r30, r3, 0x20ff
lbl_80046E54:
    subic. r0, r31, 0x100
    li r29, 0x11c
    li r28, 0x60
    beq lbl_80046E70
    mulli r3, r0, 0x12
    li r29, 0xcc
    addi r28, r3, 0x64
lbl_80046E70:
    li r3, 0x12
    li r4, 0x12
    bl set_text_size
    mr r3, r30
    bl set_text_color
    extsh r3, r29
    extsh r4, r28
    bl set_text_position
    cmpwi r31, 0x102
    beq lbl_80046F98
    bge lbl_80046EBC
    cmpwi r31, 0x100
    beq lbl_80046ED8
    bge lbl_80046F74
    cmpwi r31, 0x5
    bge lbl_80047008
    cmpwi r31, 0x1
    bge lbl_80047010
    b lbl_80047008
lbl_80046EBC:
    cmpwi r31, 0x1ff
    beq lbl_80047010
    bge lbl_80047008
    cmpwi r31, 0x104
    beq lbl_80046FE4
    bge lbl_80047008
    b lbl_80046FBC
lbl_80046ED8:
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
    b lbl_80047010
lbl_80046F74:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A58(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80047010
lbl_80046F98:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A60(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80047010
lbl_80046FBC:
    lis r3, lbl_801FF4A4@ha
    mr r4, r28
    addi r8, r3, lbl_801FF4A4@l
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    b lbl_80047010
lbl_80046FE4:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A68(r2)
    crclr 6
    bl fn_800430AC
    b lbl_80047010
lbl_80047008:
    li r3, 0x1
    b lbl_80047014
lbl_80047010:
    li r3, 0x0
lbl_80047014:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void mission_menu_handler() {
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
    beq lbl_80047470
    bge lbl_80047078
    cmpwi r4, 0x0
    beq lbl_80047090
    bge lbl_800470CC
    b lbl_800474E8
lbl_80047078:
    cmpwi r4, 0xf1
    beq lbl_800474A4
    bge lbl_800474E8
    cmpwi r4, 0xf0
    bge lbl_80047494
    b lbl_800474E8
lbl_80047090:
    li r0, 0x0
    lis r4, fn_80046E18@ha
    stw r0, 0x24(r28)
    addi r4, r4, fn_80046E18@l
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
    b lbl_800474E8
lbl_800470CC:
    lis r3, lbl_80222FB0@ha
    addi r30, r3, lbl_80222FB0@l
    lha r3, 0x2(r30)
    extsh. r0, r3
    bne lbl_800471F4
    lwz r0, 0x28(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_800470F8
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_800471D8
lbl_800470F8:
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
    li r3, 0x0
    sth r5, 0x4(r4)
    stb r0, 0x7(r28)
    stb r5, 0x2(r28)
    bl fn_800CFFA4
    li r3, 0x1
    bl fn_80014284
    lis r4, lbl_80222EB0@ha
    lis r5, lbl_80222FB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0xe8(r4)
    addi r4, r5, lbl_80222FB0@l
    stw r3, 0x14(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80047170
    li r0, 0x3
    stw r0, 0x28(r28)
lbl_80047170:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0xa8(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004718C
    li r0, 0x2
    stw r0, 0x28(r28)
lbl_8004718C:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x68(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800471A8
    li r0, 0x1
    stw r0, 0x28(r28)
lbl_800471A8:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800471C4
    li r0, 0x0
    stw r0, 0x28(r28)
lbl_800471C4:
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_800471D8
    subfic r0, r0, -0x1
    stw r0, 0x28(r28)
lbl_800471D8:
    lis r3, lbl_80222FB0@ha
    lha r4, 0x2(r30)
    addi r3, r3, lbl_80222FB0@l
    lha r0, 0x4(r3)
    xor r0, r4, r0
    sth r0, 0x0(r3)
    b lbl_800474E8
lbl_800471F4:
    extsh. r0, r3
    ble lbl_8004742C
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80047248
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
lbl_80047248:
    lis r3, lbl_80222FB0@ha
    li r4, 0x0
    addi r31, r3, lbl_80222FB0@l
    sth r4, 0x4(r31)
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf9
    bne lbl_800472C0
    stb r4, 0x2(r28)
    lbz r0, 0x7(r28)
    cmplwi r0, 0x4
    bne lbl_800472C0
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x0
    bne lbl_800472C0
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
    b lbl_800474E8
lbl_800472C0:
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf8
    beq lbl_800474E8
    mr r3, r28
    bl fn_8001397C
    lwz r3, 0x28(r29)
    rlwinm. r0, r3, 0, 22, 22
    bne lbl_800472FC
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_800472FC
    lbz r0, 0x7(r28)
    cmplwi r0, 0x1
    bne lbl_8004734C
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80047334
lbl_800472FC:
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
    b lbl_800474E8
lbl_80047334:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800474E8
lbl_8004734C:
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800474E8
    li r0, 0xf8
    stb r0, 0x2(r28)
    lbz r0, 0x7(r28)
    cmpwi r0, 0x3
    beq lbl_800473BC
    bge lbl_80047378
    cmpwi r0, 0x2
    bge lbl_80047384
    b lbl_8004740C
lbl_80047378:
    cmpwi r0, 0x5
    bge lbl_8004740C
    b lbl_800473E4
lbl_80047384:
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80047414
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
    b lbl_80047414
lbl_800473BC:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl fn_80048BF0
    b lbl_80047414
lbl_800473E4:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl menu_select_quit
    b lbl_80047414
lbl_8004740C:
    li r0, 0x0
    stb r0, 0x2(r28)
lbl_80047414:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800474E8
lbl_8004742C:
    extsh. r0, r3
    bge lbl_8004743C
    addi r0, r3, 0x1
    sth r0, 0x2(r30)
lbl_8004743C:
    lha r0, 0x2(r30)
    cmpwi r0, 0x0
    bne lbl_80047460
    li r3, -0x1
    bl fn_800CFFA4
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lwz r3, 0x14(r3)
    bl fn_80014284
lbl_80047460:
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r0, lbl_80222FB0@l(r3)
    b lbl_800474E8
lbl_80047470:
    lwz r3, 0x20(r28)
    addi r0, r3, 0x1
    stw r0, 0x20(r28)
    lwz r0, 0x20(r28)
    cmpwi r0, 0xa
    ble lbl_800474E8
    li r0, 0xf0
    stw r0, 0x1c(r28)
    b lbl_800474E8
lbl_80047494:
    addi r0, r4, 0x1
    li r3, 0x0
    stw r0, 0x1c(r28)
    bl fn_80087A28
lbl_800474A4:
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
    b lbl_800474F4
lbl_800474E8:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
lbl_800474F4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void battle_paused_display() {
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
    bne lbl_80047550
    lis r3, 0xff80
    addi r30, r3, 0x20ff
lbl_80047550:
    subic. r0, r31, 0x100
    li r29, 0x11c
    li r28, 0x60
    beq lbl_8004756C
    mulli r3, r0, 0x12
    li r29, 0xcc
    addi r28, r3, 0x64
lbl_8004756C:
    li r3, 0x12
    li r4, 0x12
    bl set_text_size
    mr r3, r30
    bl set_text_color
    extsh r3, r29
    extsh r4, r28
    bl set_text_position
    cmpwi r31, 0x102
    beq lbl_80047690
    bge lbl_800475B8
    cmpwi r31, 0x100
    beq lbl_800475D0
    bge lbl_8004766C
    cmpwi r31, 0x4
    bge lbl_800476D8
    cmpwi r31, 0x1
    bge lbl_800476E0
    b lbl_800476D8
lbl_800475B8:
    cmpwi r31, 0x1ff
    beq lbl_800476E0
    bge lbl_800476D8
    cmpwi r31, 0x104
    bge lbl_800476D8
    b lbl_800476B4
lbl_800475D0:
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
    li r8, 0x5e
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
    b lbl_800476E0
lbl_8004766C:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A58(r2)
    crclr 6
    bl fn_800430AC
    b lbl_800476E0
lbl_80047690:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A60(r2)
    crclr 6
    bl fn_800430AC
    b lbl_800476E0
lbl_800476B4:
    mr r4, r28
    mr r7, r30
    li r3, 0x126
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80278A68(r2)
    crclr 6
    bl fn_800430AC
    b lbl_800476E0
lbl_800476D8:
    li r3, 0x1
    b lbl_800476E4
lbl_800476E0:
    li r3, 0x0
lbl_800476E4:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void battle_menu_handler() {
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
    beq lbl_80047B0C
    bge lbl_80047748
    cmpwi r4, 0x0
    beq lbl_80047760
    bge lbl_8004779C
    b lbl_80047B84
lbl_80047748:
    cmpwi r4, 0xf1
    beq lbl_80047B40
    bge lbl_80047B84
    cmpwi r4, 0xf0
    bge lbl_80047B30
    b lbl_80047B84
lbl_80047760:
    li r0, 0x0
    lis r4, battle_paused_display@ha
    stw r0, 0x24(r28)
    addi r4, r4, battle_paused_display@l
    li r5, 0x3
    bl fn_80013A10
    li r3, 0xff
    li r0, 0x0
    stb r3, 0x4(r28)
    stb r0, 0x5(r28)
    stw r28, 0x10(r28)
    lwz r3, 0x1c(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r28)
    b lbl_80047B84
lbl_8004779C:
    lis r3, lbl_80222FB0@ha
    addi r30, r3, lbl_80222FB0@l
    lha r3, 0x2(r30)
    extsh. r0, r3
    bne lbl_800478C4
    lwz r0, 0x28(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_800477C8
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_800478A8
lbl_800477C8:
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
    li r3, 0x0
    sth r5, 0x4(r4)
    stb r0, 0x7(r28)
    stb r5, 0x2(r28)
    bl fn_800CFFA4
    li r3, 0x1
    bl fn_80014284
    lis r4, lbl_80222EB0@ha
    lis r5, lbl_80222FB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0xe8(r4)
    addi r4, r5, lbl_80222FB0@l
    stw r3, 0x14(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80047840
    li r0, 0x3
    stw r0, 0x28(r28)
lbl_80047840:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0xa8(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004785C
    li r0, 0x2
    stw r0, 0x28(r28)
lbl_8004785C:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x68(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80047878
    li r0, 0x1
    stw r0, 0x28(r28)
lbl_80047878:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80047894
    li r0, 0x0
    stw r0, 0x28(r28)
lbl_80047894:
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_800478A8
    subfic r0, r0, -0x1
    stw r0, 0x28(r28)
lbl_800478A8:
    lis r3, lbl_80222FB0@ha
    lha r4, 0x2(r30)
    addi r3, r3, lbl_80222FB0@l
    lha r0, 0x4(r3)
    xor r0, r4, r0
    sth r0, 0x0(r3)
    b lbl_80047B84
lbl_800478C4:
    extsh. r0, r3
    ble lbl_80047AC8
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80047918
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
lbl_80047918:
    lis r3, lbl_80222FB0@ha
    li r4, 0x0
    addi r31, r3, lbl_80222FB0@l
    sth r4, 0x4(r31)
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf9
    bne lbl_80047990
    stb r4, 0x2(r28)
    lbz r0, 0x7(r28)
    cmplwi r0, 0x3
    bne lbl_80047990
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x0
    bne lbl_80047990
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
    b lbl_80047B84
lbl_80047990:
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf8
    beq lbl_80047B84
    mr r3, r28
    bl fn_8001397C
    lwz r3, 0x28(r29)
    rlwinm. r0, r3, 0, 22, 22
    bne lbl_800479CC
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_800479CC
    lbz r0, 0x7(r28)
    cmplwi r0, 0x1
    bne lbl_80047A1C
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80047A04
lbl_800479CC:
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
    b lbl_80047B84
lbl_80047A04:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80047B84
lbl_80047A1C:
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_80047B84
    li r0, 0xf8
    stb r0, 0x2(r28)
    lbz r0, 0x7(r28)
    cmpwi r0, 0x3
    beq lbl_80047A80
    bge lbl_80047AA8
    cmpwi r0, 0x2
    bge lbl_80047A48
    b lbl_80047AA8
lbl_80047A48:
    lwz r0, 0x28(r28)
    cmpwi r0, 0x0
    blt lbl_80047AB0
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
    b lbl_80047AB0
lbl_80047A80:
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r28
    mr r4, r29
    bl menu_select_quit
    b lbl_80047AB0
lbl_80047AA8:
    li r0, 0x0
    stb r0, 0x2(r28)
lbl_80047AB0:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80047B84
lbl_80047AC8:
    extsh. r0, r3
    bge lbl_80047AD8
    addi r0, r3, 0x1
    sth r0, 0x2(r30)
lbl_80047AD8:
    lha r0, 0x2(r30)
    cmpwi r0, 0x0
    bne lbl_80047AFC
    li r3, -0x1
    bl fn_800CFFA4
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lwz r3, 0x14(r3)
    bl fn_80014284
lbl_80047AFC:
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r0, lbl_80222FB0@l(r3)
    b lbl_80047B84
lbl_80047B0C:
    lwz r3, 0x20(r28)
    addi r0, r3, 0x1
    stw r0, 0x20(r28)
    lwz r0, 0x20(r28)
    cmpwi r0, 0xa
    ble lbl_80047B84
    li r0, 0xf0
    stw r0, 0x1c(r28)
    b lbl_80047B84
lbl_80047B30:
    addi r0, r4, 0x1
    li r3, 0x0
    stw r0, 0x1c(r28)
    bl fn_80087A28
lbl_80047B40:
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
    b lbl_80047B90
lbl_80047B84:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
lbl_80047B90:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void css_init() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x2c
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x8(r4)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_80047BF8
    lis r5, mission_menu_handler@ha
    lis r4, lbl_80222FB0@ha
    addi r0, r5, mission_menu_handler@l
    addi r4, r4, lbl_80222FB0@l
    stw r0, 0x8(r4)
    b lbl_80047C0C
lbl_80047BF8:
    lis r5, battle_menu_handler@ha
    lis r4, lbl_80222FB0@ha
    addi r0, r5, battle_menu_handler@l
    addi r4, r4, lbl_80222FB0@l
    stw r0, 0x8(r4)
lbl_80047C0C:
    lis r4, lbl_80222FB0@ha
    li r0, 0x0
    addi r4, r4, lbl_80222FB0@l
    stw r3, 0x10(r4)
    stw r0, 0x1c(r3)
    li r3, 0x0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void menu_select_strings_task() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    cmplwi r4, 0x0
    lis r4, lbl_801FF118@ha
    stw r0, 0x84(r1)
    stmw r26, 0x68(r1)
    mr r26, r3
    addi r31, r4, lbl_801FF118@l
    beq lbl_80047C60
    li r3, 0x0
    b lbl_80048600
lbl_80047C60:
    lwz r0, 0x0(r26)
    cmpwi r0, 0xf0
    beq lbl_800484F8
    bge lbl_80047C88
    cmpwi r0, 0x1
    beq lbl_80047D7C
    bge lbl_800485FC
    cmpwi r0, 0x0
    bge lbl_80047C94
    b lbl_800485FC
lbl_80047C88:
    cmpwi r0, 0xf2
    bge lbl_800485FC
    b lbl_800485C8
lbl_80047C94:
    li r0, 0x0
    lis r3, lbl_802261D8@ha
    stw r0, 0x4(r26)
    li r0, 0x1
    addi r3, r3, lbl_802261D8@l
    stw r0, 0x0(r26)
    addi r4, r3, 0x2220
    lwz r0, 0x1c(r26)
    slwi r0, r0, 2
    lwzx r3, r4, r0
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x8
    beq lbl_80047CFC
    bge lbl_80047CF0
    cmpwi r0, 0x2
    beq lbl_80047D48
    bge lbl_80047CE4
    cmpwi r0, 0x1
    bge lbl_80047CFC
    b lbl_80047D48
lbl_80047CE4:
    cmpwi r0, 0x4
    bge lbl_80047D48
    b lbl_80047CFC
lbl_80047CF0:
    cmpwi r0, 0x22
    beq lbl_80047CFC
    b lbl_80047D48
lbl_80047CFC:
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80047D28
    lwz r0, 0x8c4(r3)
    stw r0, 0x10(r26)
    lwz r0, 0x1c(r26)
    slwi r0, r0, 2
    lwzx r3, r4, r0
    lwz r0, 0x8c4(r3)
    stw r0, 0x14(r26)
    b lbl_80047D64
lbl_80047D28:
    lwz r0, 0x8c0(r3)
    stw r0, 0x10(r26)
    lwz r0, 0x1c(r26)
    slwi r0, r0, 2
    lwzx r3, r4, r0
    lwz r0, 0x8c0(r3)
    stw r0, 0x14(r26)
    b lbl_80047D64
lbl_80047D48:
    lwz r0, 0x8c0(r3)
    stw r0, 0x10(r26)
    lwz r0, 0x1c(r26)
    slwi r0, r0, 2
    lwzx r3, r4, r0
    lwz r0, 0x8c0(r3)
    stw r0, 0x14(r26)
lbl_80047D64:
    lwz r3, 0x8(r26)
    cmplwi r3, 0x0
    beq lbl_800485FC
    li r0, 0xf8
    stb r0, 0x2(r3)
    b lbl_800485FC
lbl_80047D7C:
    addi r3, r1, 0x10
    addi r4, r31, 0x960
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    addi r3, r1, 0x10
    addi r8, r1, 0x8
    li r4, 0x12
    li r5, 0x12
    li r6, 0x0
    li r7, 0x0
    bl fn_80080A58
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x9e
    li r7, 0x280
    li r8, 0x1e0
    li r9, 0x0
    bl fn_80082674
    li r3, 0x64
    li r4, 0x21c
    li r5, 0x8c
    li r6, 0x16c
    bl fn_800828E8
    lwz r0, 0x1c(r26)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    slwi r0, r0, 2
    add r3, r3, r0
    lwz r3, 0x2220(r3)
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x8
    beq lbl_80047E3C
    bge lbl_80047E30
    cmpwi r0, 0x2
    beq lbl_80047E58
    bge lbl_80047E24
    cmpwi r0, 0x1
    bge lbl_80047E3C
    b lbl_80047E58
lbl_80047E24:
    cmpwi r0, 0x4
    bge lbl_80047E58
    b lbl_80047E3C
lbl_80047E30:
    cmpwi r0, 0x22
    beq lbl_80047E3C
    b lbl_80047E58
lbl_80047E3C:
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80047E50
    lwz r30, 0x8bc(r3)
    b lbl_80047E5C
lbl_80047E50:
    lwz r30, 0x8b8(r3)
    b lbl_80047E5C
lbl_80047E58:
    lwz r30, 0x8b8(r3)
lbl_80047E5C:
    lwz r4, 0xc(r26)
    lis r3, 0x1
    lwz r5, 0x0(r30)
    addi r0, r3, 0x8
    lwz r4, 0x20(r4)
    addi r30, r30, 0x4
    and. r0, r4, r0
    beq lbl_80047EC8
    lwz r0, 0x10(r26)
    li r3, 0x0
    stw r0, 0x14(r26)
    lwz r4, 0x10(r26)
    subi r0, r4, 0x1
    stw r0, 0x10(r26)
    stw r3, 0x18(r26)
    lwz r0, 0x10(r26)
    cmpwi r0, 0x0
    bge lbl_80047EAC
    stw r3, 0x10(r26)
    b lbl_80047F28
lbl_80047EAC:
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80047F28
lbl_80047EC8:
    lis r3, 0x2
    addi r0, r3, 0x4
    and. r0, r4, r0
    beq lbl_80047F28
    lwz r4, 0x10(r26)
    li r3, 0x0
    subi r0, r5, 0x3
    stw r4, 0x14(r26)
    lwz r4, 0x10(r26)
    addi r4, r4, 0x1
    stw r4, 0x10(r26)
    stw r3, 0x18(r26)
    lwz r3, 0x10(r26)
    cmpw r3, r0
    bne lbl_80047F10
    subi r0, r5, 0x4
    stw r0, 0x10(r26)
    b lbl_80047F28
lbl_80047F10:
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80047F28:
    lwz r3, 0x14(r26)
    lwz r0, 0x10(r26)
    mulli r4, r3, 0x38
    lwz r3, 0x18(r26)
    cmpwi r3, 0x5
    mulli r0, r0, 0x38
    subfic r5, r4, 0x8c
    subfic r6, r0, 0x8c
    bge lbl_80047F54
    addi r0, r3, 0x1
    stw r0, 0x18(r26)
lbl_80047F54:
    lwz r4, 0x18(r26)
    subf r0, r5, r6
    lis r3, 0x6666
    mullw r0, r4, r0
    addi r3, r3, 0x6667
    mulhw r0, r3, r0
    srawi r0, r0, 1
    srwi r3, r0, 31
    add r0, r0, r3
    add r29, r5, r0
    b lbl_800484B0
lbl_80047F80:
    cmpwi r29, 0x6c
    ble lbl_8004800C
    cmpwi r29, 0x18c
    bge lbl_8004800C
    extsh r5, r29
    li r3, 0x0
    li r4, 0x64
    li r6, -0x80
    li r7, 0x1b8
    li r8, 0x18
    li r9, 0x0
    bl fn_80082674
    addi r0, r29, 0x2
    li r3, 0x0
    extsh r5, r0
    li r4, 0x66
    li r6, 0x80
    li r7, 0x1b4
    li r8, 0x14
    li r9, 0x0
    bl fn_80082674
    li r3, 0x10
    bl set_text_properties
    li r3, 0x16
    li r4, 0x16
    bl set_text_size
    li r3, -0x1
    bl set_text_color
    extsh r4, r29
    li r3, 0x69
    bl set_text_position
    mr r3, r30
    bl set_text_p
    li r3, -0x11
    bl fn_80082EDC
lbl_8004800C:
    lwz r3, 0x0(r30)
    clrrwi. r0, r3, 24
    beq lbl_80048038
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_80048038
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_80048038
    clrlwi. r0, r3, 24
    beq lbl_80048038
    addi r30, r30, 0x4
    b lbl_8004800C
lbl_80048038:
    addi r0, r29, 0x18
    addi r30, r30, 0x4
    cmpwi r0, 0x6c
    ble lbl_80048098
    cmpwi r0, 0x18c
    bge lbl_80048098
    extsh r5, r0
    li r3, 0x0
    li r4, 0x64
    li r6, -0x80
    li r7, 0x1b8
    li r8, 0x20
    li r9, 0x0
    bl fn_80082674
    addi r0, r29, 0x1a
    lis r4, 0x1
    extsh r5, r0
    li r3, 0x0
    subi r6, r4, 0x80
    li r4, 0x66
    li r7, 0x1b4
    li r8, 0x1c
    li r9, 0x0
    bl fn_80082674
lbl_80048098:
    addi r0, r29, 0x18
    cmpwi r0, 0x6c
    ble lbl_8004847C
    cmpwi r0, 0x18c
    bge lbl_8004847C
    mr r28, r30
    li r27, 0x0
    b lbl_80048470
lbl_800480B8:
    subi r0, r3, 0x20
    cmplwi r0, 0x3a
    bgt lbl_8004846C
    lis r3, jumptable_80208AD4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208AD4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r27, r27, 0x20
    b lbl_8004846C
    addi r3, r27, 0x77
    addi r0, r29, 0x28
    extsh r4, r3
    li r3, 0xd
    extsh r5, r0
    li r6, 0x0
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    li r10, 0x0
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r3, r27, 0x77
    addi r0, r29, 0x28
    extsh r4, r3
    li r3, 0xd
    extsh r5, r0
    li r6, 0x0
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    li r10, 0x101
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r3, r27, 0x77
    addi r0, r29, 0x28
    extsh r4, r3
    li r3, 0xd
    extsh r5, r0
    li r6, 0x0
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    li r10, 0x303
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r3, r27, 0x77
    addi r0, r29, 0x28
    extsh r4, r3
    li r3, 0xd
    extsh r5, r0
    li r6, 0x0
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    li r10, 0x404
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r3, r27, 0x77
    addi r0, r29, 0x28
    extsh r4, r3
    li r3, 0xd
    extsh r5, r0
    li r6, 0x0
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    lis r10, 0x1
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r3, r27, 0x77
    addi r0, r29, 0x28
    extsh r4, r3
    li r3, 0xd
    extsh r5, r0
    li r6, 0x0
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    li r10, 0x505
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r3, r27, 0x77
    addi r0, r29, 0x28
    extsh r4, r3
    li r3, 0xd
    extsh r5, r0
    li r6, 0x0
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    li r10, 0x606
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r3, r27, 0x6f
    addi r4, r29, 0x1b
    addi r8, r31, 0x99c
    li r5, 0xf
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl print_text_to_screen
    addi r27, r27, 0x5a
    b lbl_8004846C
    addi r4, r27, 0x77
    addi r0, r29, 0x28
    lis r6, 0x1
    li r3, 0xd
    extsh r4, r4
    extsh r5, r0
    addi r6, r6, -0x8000
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    li r10, 0x707
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r4, r27, 0x77
    addi r0, r29, 0x28
    lis r6, 0x1
    li r3, 0xd
    extsh r4, r4
    extsh r5, r0
    subi r6, r6, 0x4000
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    li r10, 0x707
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r3, r27, 0x77
    addi r0, r29, 0x28
    extsh r4, r3
    li r3, 0xd
    extsh r5, r0
    li r6, 0x4000
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    li r10, 0x707
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r3, r27, 0x77
    addi r0, r29, 0x28
    extsh r4, r3
    li r3, 0xd
    extsh r5, r0
    li r6, 0x0
    li r7, -0x1
    li r8, 0x1c
    li r9, 0x1c
    li r10, 0x707
    bl fn_80082364
    addi r27, r27, 0x22
    b lbl_8004846C
    addi r3, r27, 0x6f
    addi r4, r29, 0x1b
    addi r8, r31, 0x9a8
    li r5, 0xf
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl print_text_to_screen
    addi r27, r27, 0x5a
    b lbl_8004846C
    addi r3, r27, 0x6f
    addi r4, r29, 0x1b
    addi r8, r31, 0x9b4
    li r5, 0xf
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl print_text_to_screen
    addi r27, r27, 0x69
    b lbl_8004846C
    addi r3, r27, 0x6f
    addi r4, r29, 0x1b
    addi r8, r31, 0x9c4
    li r5, 0xf
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl print_text_to_screen
    addi r27, r27, 0x69
    b lbl_8004846C
    addi r3, r27, 0x6f
    addi r4, r29, 0x1b
    addi r8, r31, 0x9d4
    li r5, 0xf
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl print_text_to_screen
    addi r27, r27, 0x9b
    b lbl_8004846C
    addi r3, r27, 0x6f
    addi r4, r29, 0x1b
    addi r8, r31, 0x9e8
    li r5, 0xf
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl print_text_to_screen
    addi r27, r27, 0x69
    b lbl_8004846C
    addi r3, r27, 0x6f
    addi r4, r29, 0x1b
    addi r8, r31, 0x9f8
    li r5, 0xf
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl print_text_to_screen
    addi r27, r27, 0x69
    b lbl_8004846C
    addi r3, r27, 0x6f
    addi r4, r29, 0x1b
    li r5, 0xf
    li r6, 0x18
    li r7, -0x1
    la r8, lbl_80278A84(r2)
    crclr 6
    bl print_text_to_screen
    addi r27, r27, 0x3c
lbl_8004846C:
    addi r28, r28, 0x1
lbl_80048470:
    lbz r3, 0x0(r28)
    cmplwi r3, 0x0
    bne lbl_800480B8
lbl_8004847C:
    lwz r3, 0x0(r30)
    clrrwi. r0, r3, 24
    beq lbl_800484A8
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800484A8
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800484A8
    clrlwi. r0, r3, 24
    beq lbl_800484A8
    addi r30, r30, 0x4
    b lbl_8004847C
lbl_800484A8:
    addi r30, r30, 0x4
    addi r29, r29, 0x38
lbl_800484B0:
    lwz r3, 0x0(r30)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_80047F80
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lwz r3, 0xc(r26)
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 22, 23
    beq lbl_800485FC
    li r3, 0x0
    li r0, 0xf0
    stw r3, 0x4(r26)
    stw r0, 0x0(r26)
    b lbl_800485FC
lbl_800484F8:
    lwz r0, 0x1c(r26)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    addi r5, r3, 0x2220
    slwi r0, r0, 2
    lwzx r3, r5, r0
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x8
    beq lbl_80048550
    bge lbl_80048544
    cmpwi r0, 0x2
    beq lbl_8004859C
    bge lbl_80048538
    cmpwi r0, 0x1
    bge lbl_80048550
    b lbl_8004859C
lbl_80048538:
    cmpwi r0, 0x4
    bge lbl_8004859C
    b lbl_80048550
lbl_80048544:
    cmpwi r0, 0x22
    beq lbl_80048550
    b lbl_8004859C
lbl_80048550:
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8004857C
    li r0, 0x0
    stw r0, 0x8c0(r3)
    lwz r0, 0x1c(r26)
    lwz r4, 0x10(r26)
    slwi r0, r0, 2
    lwzx r3, r5, r0
    stw r4, 0x8c4(r3)
    b lbl_800485A4
lbl_8004857C:
    lwz r0, 0x10(r26)
    li r4, 0x0
    stw r0, 0x8c0(r3)
    lwz r0, 0x1c(r26)
    slwi r0, r0, 2
    lwzx r3, r5, r0
    stw r4, 0x8c4(r3)
    b lbl_800485A4
lbl_8004859C:
    lwz r0, 0x10(r26)
    stw r0, 0x8c0(r3)
lbl_800485A4:
    li r3, 0x300
    li r4, 0x6
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lwz r3, 0x0(r26)
    addi r0, r3, 0x1
    stw r0, 0x0(r26)
lbl_800485C8:
    li r0, -0x1
    stw r0, 0x0(r26)
    lwz r3, 0x8(r26)
    cmplwi r3, 0x0
    beq lbl_800485E4
    li r0, 0xf9
    stb r0, 0x2(r3)
lbl_800485E4:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x4(r26)
    addi r4, r3, lbl_8022342C@l
    mr r3, r26
    stw r0, 0x5c(r4)
    bl TskFree
lbl_800485FC:
    li r3, 0x0
lbl_80048600:
    lmw r26, 0x68(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void menu_select_strings() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r6, menu_select_strings_task@ha
    stw r0, 0x24(r1)
    addi r0, r6, menu_select_strings_task@l
    stw r31, 0x1c(r1)
    mr r31, r5
    li r5, 0x20
    stw r30, 0x18(r1)
    mr r30, r4
    mr r4, r0
    stw r29, 0x14(r1)
    mr r29, r3
    li r3, 0xb
    bl TskSetPrevMalloc
    li r0, 0x0
    lis r4, lbl_802261D8@ha
    stw r0, 0x0(r3)
    addi r4, r4, lbl_802261D8@l
    stw r0, 0x10(r3)
    stw r0, 0x14(r3)
    stw r0, 0x18(r3)
    stw r30, 0xc(r3)
    stw r29, 0x8(r3)
    lwz r0, 0x8(r4)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80048698
    mulli r0, r31, 0x2bc
    add r4, r4, r0
    lwz r4, 0x208(r4)
    lwz r0, 0x4(r4)
    stw r0, 0x1c(r3)
    b lbl_8004869C
lbl_80048698:
    stw r31, 0x1c(r3)
lbl_8004869C:
    lwz r0, 0x24(r1)
    li r3, 0x0
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void menu_mission_display() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    cmplwi r4, 0x0
    lis r4, lbl_801FF118@ha
    stw r0, 0xd4(r1)
    stw r31, 0xcc(r1)
    stw r30, 0xc8(r1)
    addi r30, r4, lbl_801FF118@l
    stw r29, 0xc4(r1)
    mr r29, r3
    beq lbl_800486F0
    li r3, 0x0
    b lbl_80048BD4
lbl_800486F0:
    lwz r0, 0x0(r29)
    cmpwi r0, 0xf0
    beq lbl_80048B78
    bge lbl_80048718
    cmpwi r0, 0x1
    beq lbl_8004874C
    bge lbl_80048BD0
    cmpwi r0, 0x0
    bge lbl_80048724
    b lbl_80048BD0
lbl_80048718:
    cmpwi r0, 0xf2
    bge lbl_80048BD0
    b lbl_80048B9C
lbl_80048724:
    li r3, 0x0
    li r0, 0x1
    stw r3, 0x4(r29)
    stw r0, 0x0(r29)
    lwz r3, 0x8(r29)
    cmplwi r3, 0x0
    beq lbl_80048BD0
    li r0, 0xf8
    stb r0, 0x2(r3)
    b lbl_80048BD0
lbl_8004874C:
    addi r3, r1, 0x60
    addi r4, r30, 0xa08
    crclr 6
    bl sprintf
    addi r3, r1, 0x60
    bl strlen
    mr r31, r3
    addi r3, r1, 0x60
    addi r8, r1, 0x8
    li r4, 0x12
    li r5, 0x12
    li r6, 0x0
    li r7, 0x0
    bl fn_80080A58
    addi r3, r31, 0x1
    lis r0, 0x4330
    mulli r4, r3, 0x18
    stw r0, 0xb0(r1)
    lfd f2, lbl_80278A90(r2)
    li r3, 0x0
    li r5, 0x84
    srwi r0, r4, 31
    add r0, r0, r4
    extsh r7, r4
    srawi r0, r0, 1
    li r6, 0xa0
    xoris r0, r0, 0x8000
    li r8, 0x90
    stw r0, 0xb4(r1)
    li r9, 0x0
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xb8(r1)
    lwz r4, 0xbc(r1)
    bl fn_80082674
    addi r3, r1, 0x10
    li r4, 0x0
    li r5, 0x50
    bl memset
    addi r8, r30, 0x38c
    li r3, 0x104
    li r4, 0x90
    li r5, 0x18
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x40(r3)
    cmpwi r0, 0x159
    blt lbl_8004884C
    lis r3, lbl_80208950@ha
    slwi r0, r0, 2
    addi r4, r3, lbl_80208950@l
    addi r3, r1, 0x60
    add r5, r4, r0
    la r4, lbl_80278A8C(r2)
    lwz r5, -0x564(r5)
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_8004884C:
    cmpwi r0, 0x143
    blt lbl_80048868
    addi r3, r1, 0x60
    addi r4, r30, 0xa2c
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_80048868:
    cmpwi r0, 0x11c
    blt lbl_800488A4
    lis r3, lbl_80211DF8@ha
    slwi r0, r0, 1
    addi r4, r3, lbl_80211DF8@l
    addi r3, r1, 0x10
    add r4, r4, r0
    lha r4, -0x238(r4)
    bl fn_800D4248
    addi r3, r1, 0x60
    addi r4, r30, 0xa50
    addi r5, r1, 0x10
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_800488A4:
    cmpwi r0, 0x118
    blt lbl_800488E0
    lis r3, lbl_802769E0@ha
    slwi r0, r0, 1
    addi r4, r3, lbl_802769E0@l
    addi r3, r1, 0x10
    add r4, r4, r0
    lha r4, -0x230(r4)
    bl fn_800D4248
    addi r3, r1, 0x60
    addi r4, r30, 0xa70
    addi r5, r1, 0x10
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_800488E0:
    cmpwi r0, 0x114
    blt lbl_8004891C
    lis r3, lbl_802769D8@ha
    slwi r0, r0, 1
    addi r4, r3, lbl_802769D8@l
    addi r3, r1, 0x10
    add r4, r4, r0
    lha r4, -0x228(r4)
    bl fn_800D4248
    addi r3, r1, 0x60
    addi r4, r30, 0xa80
    addi r5, r1, 0x10
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_8004891C:
    cmpwi r0, 0x111
    blt lbl_80048958
    lis r3, lbl_802769D0@ha
    slwi r0, r0, 1
    addi r4, r3, lbl_802769D0@l
    addi r3, r1, 0x10
    add r4, r4, r0
    lha r4, -0x222(r4)
    bl fn_800D4248
    addi r3, r1, 0x60
    addi r4, r30, 0xa98
    addi r5, r1, 0x10
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_80048958:
    cmpwi r0, 0x110
    blt lbl_80048974
    addi r3, r1, 0x60
    addi r4, r30, 0xab4
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_80048974:
    cmpwi r0, 0x10e
    blt lbl_80048990
    addi r3, r1, 0x60
    addi r4, r30, 0xad8
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_80048990:
    cmpwi r0, 0x10a
    blt lbl_800489CC
    lis r3, lbl_80211DE8@ha
    slwi r0, r0, 2
    addi r4, r3, lbl_80211DE8@l
    addi r3, r1, 0x10
    add r4, r4, r0
    lwz r4, -0x428(r4)
    bl fn_800D4248
    addi r3, r1, 0x60
    addi r4, r30, 0xaf8
    addi r5, r1, 0x10
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_800489CC:
    cmpwi r0, 0xe3
    blt lbl_80048A08
    lis r3, lbl_80211D98@ha
    slwi r0, r0, 1
    addi r4, r3, lbl_80211D98@l
    addi r3, r1, 0x10
    add r4, r4, r0
    lha r4, -0x1c6(r4)
    bl fn_800D4248
    addi r3, r1, 0x60
    addi r4, r30, 0xb18
    addi r5, r1, 0x10
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_80048A08:
    cmpwi r0, 0xbd
    blt lbl_80048A44
    lis r3, lbl_80211D4C@ha
    slwi r0, r0, 1
    addi r4, r3, lbl_80211D4C@l
    addi r3, r1, 0x10
    add r4, r4, r0
    lha r4, -0x17a(r4)
    bl fn_800D4248
    addi r3, r1, 0x60
    addi r4, r30, 0xa70
    addi r5, r1, 0x10
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_80048A44:
    cmpwi r0, 0x97
    blt lbl_80048A80
    lis r3, lbl_80211D00@ha
    slwi r0, r0, 1
    addi r4, r3, lbl_80211D00@l
    addi r3, r1, 0x10
    add r4, r4, r0
    lha r4, -0x12e(r4)
    bl fn_800D4248
    addi r3, r1, 0x60
    addi r4, r30, 0xa80
    addi r5, r1, 0x10
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_80048A80:
    cmpwi r0, 0x71
    blt lbl_80048ABC
    lis r3, lbl_80211CB4@ha
    slwi r0, r0, 1
    addi r4, r3, lbl_80211CB4@l
    addi r3, r1, 0x10
    add r4, r4, r0
    lha r4, -0xe2(r4)
    bl fn_800D4248
    addi r3, r1, 0x60
    addi r4, r30, 0xb28
    addi r5, r1, 0x10
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_80048ABC:
    cmpwi r0, 0x4c
    blt lbl_80048AD8
    addi r3, r1, 0x60
    addi r4, r30, 0xab4
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_80048AD8:
    cmpwi r0, 0x27
    blt lbl_80048AF4
    addi r3, r1, 0x60
    addi r4, r30, 0xb40
    crclr 6
    bl sprintf
    b lbl_80048B28
lbl_80048AF4:
    cmpwi r0, 0x0
    blt lbl_80048B28
    lis r3, lbl_80211C18@ha
    slwi r0, r0, 2
    addi r4, r3, lbl_80211C18@l
    addi r3, r1, 0x10
    lwzx r4, r4, r0
    bl fn_800D4248
    addi r3, r1, 0x60
    addi r4, r30, 0xaf8
    addi r5, r1, 0x10
    crclr 6
    bl sprintf
lbl_80048B28:
    srwi r0, r31, 31
    addi r8, r1, 0x60
    add r0, r0, r31
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    lwz r3, 0xc(r29)
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 22, 23
    beq lbl_80048BD0
    li r3, 0x0
    li r0, 0xf0
    stw r3, 0x4(r29)
    stw r0, 0x0(r29)
    b lbl_80048BD0
lbl_80048B78:
    li r3, 0x300
    li r4, 0x6
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lwz r3, 0x0(r29)
    addi r0, r3, 0x1
    stw r0, 0x0(r29)
lbl_80048B9C:
    li r0, -0x1
    stw r0, 0x0(r29)
    lwz r3, 0x8(r29)
    cmplwi r3, 0x0
    beq lbl_80048BB8
    li r0, 0xf9
    stb r0, 0x2(r3)
lbl_80048BB8:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x4(r29)
    addi r4, r3, lbl_8022342C@l
    mr r3, r29
    stw r0, 0x5c(r4)
    bl TskFree
lbl_80048BD0:
    li r3, 0x0
lbl_80048BD4:
    lwz r0, 0xd4(r1)
    lwz r31, 0xcc(r1)
    lwz r30, 0xc8(r1)
    lwz r29, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_80048BF0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, menu_mission_display@ha
    stw r0, 0x14(r1)
    addi r0, r5, menu_mission_display@l
    li r5, 0x10
    stw r31, 0xc(r1)
    mr r31, r4
    mr r4, r0
    stw r30, 0x8(r1)
    mr r30, r3
    li r3, 0xb
    bl TskSetPrevMalloc
    li r0, 0x0
    stw r0, 0x0(r3)
    stw r31, 0xc(r3)
    stw r30, 0x8(r3)
    li r3, 0x0
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void old_missions_task() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    cmplwi r4, 0x0
    lis r4, lbl_801FF118@ha
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    addi r31, r4, lbl_801FF118@l
    stw r30, 0x78(r1)
    mr r30, r3
    stw r29, 0x74(r1)
    beq lbl_80048C84
    li r3, 0x0
    b lbl_8004B0C0
lbl_80048C84:
    lwz r0, 0x0(r30)
    cmpwi r0, 0xf0
    beq lbl_8004B064
    bge lbl_80048CAC
    cmpwi r0, 0x1
    beq lbl_80048CE0
    bge lbl_8004B0BC
    cmpwi r0, 0x0
    bge lbl_80048CB8
    b lbl_8004B0BC
lbl_80048CAC:
    cmpwi r0, 0xf2
    bge lbl_8004B0BC
    b lbl_8004B088
lbl_80048CB8:
    li r3, 0x0
    li r0, 0x1
    stw r3, 0x4(r30)
    stw r0, 0x0(r30)
    lwz r3, 0x8(r30)
    cmplwi r3, 0x0
    beq lbl_8004B0BC
    li r0, 0xf8
    stb r0, 0x2(r3)
    b lbl_8004B0BC
lbl_80048CE0:
    addi r3, r1, 0x10
    addi r4, r31, 0xa08
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    mr r29, r3
    addi r3, r1, 0x10
    addi r8, r1, 0x8
    li r4, 0x12
    li r5, 0x12
    li r6, 0x0
    li r7, 0x0
    bl fn_80080A58
    addi r3, r29, 0x1
    lis r0, 0x4330
    mulli r4, r3, 0x18
    stw r0, 0x60(r1)
    lfd f2, lbl_80278A90(r2)
    li r3, 0x0
    li r5, 0x84
    srwi r0, r4, 31
    add r0, r0, r4
    extsh r7, r4
    srawi r0, r0, 1
    li r6, 0xa0
    xoris r0, r0, 0x8000
    li r8, 0x90
    stw r0, 0x64(r1)
    li r9, 0x0
    lfd f0, 0x60(r1)
    fsubs f0, f0, f2
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r4, 0x6c(r1)
    bl fn_80082674
    addi r8, r31, 0x38c
    li r3, 0x104
    li r4, 0x90
    li r5, 0x18
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r0, 0x84(r4)
    cmplwi r0, 0x1f
    bgt lbl_8004B040
    lis r3, jumptable_80208C04@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208C04@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_80048DE0
    b lbl_8004B040
lbl_80048DE0:
    lwz r3, 0x221c(r4)
    lwz r0, 0xc(r3)
    cmplwi r0, 0x10
    bgt lbl_8004B040
    lis r3, jumptable_80208BC0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208BC0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r3, r1, 0x10
    addi r4, r31, 0xb5c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xb68
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xb78
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xb8c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xba0
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xbb0
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xbc0
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xbd0
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xbe4
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xbf0
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xbfc
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xc10
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xc24
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xc34
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xc48
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xf0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xc5c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xc6c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xc90
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xca8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xcb4
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    addi r3, r1, 0x10
    addi r4, r31, 0xcc8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_80049458
    bge lbl_80049404
    cmpwi r0, 0x0
    bge lbl_80049410
    b lbl_8004B040
lbl_80049404:
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_800494A0
lbl_80049410:
    addi r3, r1, 0x10
    addi r4, r31, 0xcd8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_80049458:
    addi r3, r1, 0x10
    addi r4, r31, 0xce8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_800494A0:
    addi r3, r1, 0x10
    addi r4, r31, 0xd00
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_80049508
    b lbl_8004B040
lbl_80049508:
    addi r3, r1, 0x10
    addi r4, r31, 0xd34
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x0
    beq lbl_80049574
    blt lbl_8004B040
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_800495BC
lbl_80049574:
    addi r3, r1, 0x10
    addi r4, r31, 0xd60
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_800495BC:
    addi r3, r1, 0x10
    addi r4, r31, 0xd8c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xda8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_800496C0
    bge lbl_8004966C
    cmpwi r0, 0x0
    bge lbl_80049678
    b lbl_8004B040
lbl_8004966C:
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_80049708
lbl_80049678:
    addi r3, r1, 0x10
    addi r4, r31, 0xdcc
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_800496C0:
    addi r3, r1, 0x10
    addi r4, r31, 0xddc
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_80049708:
    addi r3, r1, 0x10
    addi r4, r31, 0xe04
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x0
    beq lbl_80049774
    blt lbl_8004B040
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_800497BC
lbl_80049774:
    addi r3, r1, 0x10
    addi r4, r31, 0xe3c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_800497BC:
    addi r3, r1, 0x10
    addi r4, r31, 0xe5c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xe78
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_80049868
    b lbl_8004B040
lbl_80049868:
    addi r3, r1, 0x10
    addi r4, r31, 0xe98
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xeb0
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xed4
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xf0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_800499B0
    bge lbl_8004995C
    cmpwi r0, 0x0
    bge lbl_80049968
    b lbl_8004B040
lbl_8004995C:
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_80049A3C
lbl_80049968:
    addi r3, r1, 0x10
    addi r4, r31, 0xef4
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_800499B0:
    addi r3, r1, 0x10
    addi r4, r31, 0xef4
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xf10
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_80049A3C:
    addi r3, r1, 0x10
    addi r4, r31, 0xf3c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x0
    beq lbl_80049AA8
    blt lbl_8004B040
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_80049AF0
lbl_80049AA8:
    addi r3, r1, 0x10
    addi r4, r31, 0xdcc
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_80049AF0:
    addi r3, r1, 0x10
    addi r4, r31, 0xf64
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_80049B58
    b lbl_8004B040
lbl_80049B58:
    addi r3, r1, 0x10
    addi r4, r31, 0xf90
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_80049BC0
    b lbl_8004B040
lbl_80049BC0:
    addi r3, r1, 0x10
    addi r4, r31, 0xfb4
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_80049CC4
    bge lbl_80049C2C
    cmpwi r0, 0x0
    bge lbl_80049C38
    b lbl_8004B040
lbl_80049C2C:
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_80049D50
lbl_80049C38:
    addi r3, r1, 0x10
    addi r4, r31, 0xfd4
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xfe8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_80049CC4:
    addi r3, r1, 0x10
    addi r4, r31, 0x1014
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xfe8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_80049D50:
    addi r3, r1, 0x10
    addi r4, r31, 0x1038
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xfe8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_80049DFC
    b lbl_8004B040
lbl_80049DFC:
    addi r3, r1, 0x10
    addi r4, r31, 0x1058
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1070
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x0
    beq lbl_80049EAC
    blt lbl_8004B040
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_80049EF4
lbl_80049EAC:
    addi r3, r1, 0x10
    addi r4, r31, 0x10a0
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_80049EF4:
    addi r3, r1, 0x10
    addi r4, r31, 0x10c8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x10e8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_80049FA0
    b lbl_8004B040
lbl_80049FA0:
    addi r3, r1, 0x10
    addi r4, r31, 0x1118
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x112c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1150
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xf0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004A090
    b lbl_8004B040
lbl_8004A090:
    addi r3, r1, 0x10
    addi r4, r31, 0x1178
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x11a0
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004A13C
    b lbl_8004B040
lbl_8004A13C:
    lwz r3, 0x2228(r4)
    cmplwi r3, 0x0
    beq lbl_8004A1A8
    lwz r0, 0x1c(r3)
    cmpwi r0, 0xd
    bne lbl_8004A1A8
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_8004A1A8
    addi r3, r1, 0x10
    addi r4, r31, 0x11c8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004A1A8:
    addi r3, r1, 0x10
    addi r4, r31, 0x11fc
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_8004A2F0
    bge lbl_8004A214
    cmpwi r0, 0x0
    bge lbl_8004A220
    b lbl_8004B040
lbl_8004A214:
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_8004A3C0
lbl_8004A220:
    addi r3, r1, 0x10
    addi r4, r31, 0x1224
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1238
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1258
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xf0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004A2F0:
    addi r3, r1, 0x10
    addi r4, r31, 0x1224
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1280
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1258
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xf0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004A3C0:
    addi r3, r1, 0x10
    addi r4, r31, 0x1224
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x12a8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1258
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xf0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004A4B0
    b lbl_8004B040
lbl_8004A4B0:
    addi r3, r1, 0x10
    addi r4, r31, 0x12d4
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004A518
    b lbl_8004B040
lbl_8004A518:
    addi r3, r1, 0x10
    addi r4, r31, 0x1304
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1330
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004A5C4
    b lbl_8004B040
lbl_8004A5C4:
    addi r3, r1, 0x10
    addi r4, r31, 0x1118
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1368
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x138c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xf0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_8004A70C
    bge lbl_8004A6B8
    cmpwi r0, 0x0
    bge lbl_8004A6C4
    b lbl_8004B040
lbl_8004A6B8:
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_8004A754
lbl_8004A6C4:
    addi r3, r1, 0x10
    addi r4, r31, 0x13b0
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004A70C:
    addi r3, r1, 0x10
    addi r4, r31, 0x13e0
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004A754:
    addi r3, r1, 0x10
    addi r4, r31, 0x1410
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004A7BC
    b lbl_8004B040
lbl_8004A7BC:
    addi r3, r1, 0x10
    addi r4, r31, 0x1440
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1464
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004A868
    b lbl_8004B040
lbl_8004A868:
    addi r3, r1, 0x10
    addi r4, r31, 0x1118
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_8004A928
    bge lbl_8004A8D4
    cmpwi r0, 0x0
    bge lbl_8004A8E0
    b lbl_8004B040
lbl_8004A8D4:
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_8004A970
lbl_8004A8E0:
    addi r3, r1, 0x10
    addi r4, r31, 0x1490
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004A928:
    addi r3, r1, 0x10
    addi r4, r31, 0x14c4
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004A970:
    addi r3, r1, 0x10
    addi r4, r31, 0x14f8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_8004AA30
    bge lbl_8004A9DC
    cmpwi r0, 0x0
    bge lbl_8004A9E8
    b lbl_8004B040
lbl_8004A9DC:
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_8004AABC
lbl_8004A9E8:
    addi r3, r1, 0x10
    addi r4, r31, 0x1528
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004AA30:
    addi r3, r1, 0x10
    addi r4, r31, 0x1528
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0xf10
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004AABC:
    addi r3, r1, 0x10
    addi r4, r31, 0x1548
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x2
    beq lbl_8004AB70
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004AB28
    b lbl_8004B040
lbl_8004AB28:
    addi r3, r1, 0x10
    addi r4, r31, 0x1574
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004AB70:
    addi r3, r1, 0x10
    addi r4, r31, 0x1574
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1594
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_8004AC74
    bge lbl_8004AC20
    cmpwi r0, 0x0
    bge lbl_8004AC2C
    b lbl_8004B040
lbl_8004AC20:
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_8004ACBC
lbl_8004AC2C:
    addi r3, r1, 0x10
    addi r4, r31, 0x15c8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004AC74:
    addi r3, r1, 0x10
    addi r4, r31, 0x15e8
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004ACBC:
    addi r3, r1, 0x10
    addi r4, r31, 0x1608
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004AD24
    b lbl_8004B040
lbl_8004AD24:
    addi r3, r1, 0x10
    addi r4, r31, 0x1628
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x0
    beq lbl_8004AD90
    blt lbl_8004B040
    cmpwi r0, 0x3
    bge lbl_8004B040
    b lbl_8004AE1C
lbl_8004AD90:
    addi r3, r1, 0x10
    addi r4, r31, 0x1648
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x166c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
lbl_8004AE1C:
    addi r3, r1, 0x10
    addi r4, r31, 0x1648
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1690
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004AEC8
    b lbl_8004B040
lbl_8004AEC8:
    addi r3, r1, 0x10
    addi r4, r31, 0x16ac
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x16c4
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x16ec
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xf0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    b lbl_8004B040
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bge lbl_8004B040
    cmpwi r0, 0x0
    bge lbl_8004AFB8
    b lbl_8004B040
lbl_8004AFB8:
    addi r3, r1, 0x10
    addi r4, r31, 0x1224
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xc0
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r3, r1, 0x10
    addi r4, r31, 0x1704
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    srwi r0, r3, 31
    addi r8, r1, 0x10
    add r0, r0, r3
    li r4, 0xd8
    srawi r0, r0, 1
    li r5, 0x18
    subfic r3, r0, 0x140
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
lbl_8004B040:
    lwz r3, 0xc(r30)
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 22, 23
    beq lbl_8004B0BC
    li r3, 0x0
    li r0, 0xf0
    stw r3, 0x4(r30)
    stw r0, 0x0(r30)
    b lbl_8004B0BC
lbl_8004B064:
    li r3, 0x300
    li r4, 0x6
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lwz r3, 0x0(r30)
    addi r0, r3, 0x1
    stw r0, 0x0(r30)
lbl_8004B088:
    li r0, -0x1
    stw r0, 0x0(r30)
    lwz r3, 0x8(r30)
    cmplwi r3, 0x0
    beq lbl_8004B0A4
    li r0, 0xf9
    stb r0, 0x2(r3)
lbl_8004B0A4:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x4(r30)
    addi r4, r3, lbl_8022342C@l
    mr r3, r30
    stw r0, 0x5c(r4)
    bl TskFree
lbl_8004B0BC:
    li r3, 0x0
lbl_8004B0C0:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8004B0DC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, old_missions_task@ha
    stw r0, 0x14(r1)
    addi r0, r5, old_missions_task@l
    li r5, 0x10
    stw r31, 0xc(r1)
    mr r31, r4
    mr r4, r0
    stw r30, 0x8(r1)
    mr r30, r3
    li r3, 0xb
    bl TskSetPrevMalloc
    li r0, 0x0
    stw r0, 0x0(r3)
    stw r31, 0xc(r3)
    stw r30, 0x8(r3)
    li r3, 0x0
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void mission_quit_task() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    cmplwi r4, 0x0
    lis r4, lbl_801FF118@ha
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    mr r31, r3
    stw r30, 0x78(r1)
    stw r29, 0x74(r1)
    addi r29, r4, lbl_801FF118@l
    beq lbl_8004B170
    li r3, 0x0
    b lbl_8004B438
lbl_8004B170:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xf0
    beq lbl_8004B38C
    bge lbl_8004B198
    cmpwi r0, 0x1
    beq lbl_8004B1D0
    bge lbl_8004B434
    cmpwi r0, 0x0
    bge lbl_8004B1A4
    b lbl_8004B434
lbl_8004B198:
    cmpwi r0, 0xf2
    bge lbl_8004B434
    b lbl_8004B400
lbl_8004B1A4:
    li r3, 0x0
    li r0, 0x1
    stw r3, 0x4(r31)
    sth r0, 0x10(r31)
    stw r0, 0x0(r31)
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_8004B434
    li r0, 0xf8
    stb r0, 0x2(r3)
    b lbl_8004B434
lbl_8004B1D0:
    addi r3, r1, 0x10
    addi r4, r29, 0x172c
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    mr r30, r3
    addi r3, r1, 0x10
    addi r8, r1, 0x8
    li r4, 0x12
    li r5, 0x12
    li r6, 0x0
    li r7, 0x0
    bl fn_80080A58
    addi r3, r30, 0x1
    lis r0, 0x4330
    mulli r4, r3, 0x12
    stw r0, 0x60(r1)
    lfd f2, lbl_80278A90(r2)
    li r3, 0x0
    li r5, 0x58
    srwi r0, r4, 31
    add r0, r0, r4
    extsh r7, r4
    srawi r0, r0, 1
    li r6, 0xa0
    xoris r0, r0, 0x8000
    li r8, 0x5e
    stw r0, 0x64(r1)
    li r9, 0x0
    lfd f0, 0x60(r1)
    fsubs f0, f0, f2
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r4, 0x6c(r1)
    bl fn_80082674
    addi r8, r29, 0x174c
    li r3, 0xa2
    li r4, 0x60
    li r5, 0x18
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    addi r8, r29, 0x1774
    li r3, 0xa2
    li r4, 0x76
    li r5, 0x18
    li r6, 0x18
    li r7, -0x1
    crclr 6
    bl fn_800430AC
    lha r0, 0x10(r31)
    li r7, -0x1
    cmpwi r0, 0x0
    bne lbl_8004B2BC
    lis r3, 0xff80
    addi r7, r3, 0x20ff
lbl_8004B2BC:
    addi r8, r29, 0x179c
    li r3, 0x10e
    li r4, 0x9a
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    lha r0, 0x10(r31)
    li r7, -0x1
    cmpwi r0, 0x0
    beq lbl_8004B2F0
    lis r3, 0xff80
    addi r7, r3, 0x20ff
lbl_8004B2F0:
    addi r8, r29, 0x17ac
    li r3, 0x172
    li r4, 0x9a
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    lwz r4, 0xc(r31)
    lis r3, 0xc
    addi r0, r3, 0x3
    lwz r3, 0x20(r4)
    and. r0, r3, r0
    beq lbl_8004B348
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lha r0, 0x10(r31)
    xori r0, r0, 0x1
    sth r0, 0x10(r31)
lbl_8004B348:
    lwz r3, 0xc(r31)
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8004B368
    lha r3, 0x10(r31)
    li r0, 0xf0
    stw r3, 0x4(r31)
    stw r0, 0x0(r31)
lbl_8004B368:
    lwz r3, 0xc(r31)
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8004B434
    li r3, 0x2
    li r0, 0xf0
    stw r3, 0x4(r31)
    stw r0, 0x0(r31)
    b lbl_8004B434
lbl_8004B38C:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    bne lbl_8004B3B4
    lis r4, lbl_8022342C@ha
    li r3, 0x400
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0xc74(r4)
    ori r0, r0, 0x20
    stw r0, 0xc74(r4)
    bl fn_800878A8
lbl_8004B3B4:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    bne lbl_8004B3DC
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_8004B3F4
lbl_8004B3DC:
    li r3, 0x300
    li r4, 0x6
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_8004B3F4:
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
lbl_8004B400:
    li r0, -0x1
    stw r0, 0x0(r31)
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_8004B41C
    li r0, 0xf9
    stb r0, 0x2(r3)
lbl_8004B41C:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x4(r31)
    addi r4, r3, lbl_8022342C@l
    mr r3, r31
    stw r0, 0x5c(r4)
    bl TskFree
lbl_8004B434:
    li r3, 0x0
lbl_8004B438:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8004B454() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    cmplwi r4, 0x0
    lis r4, lbl_801FF118@ha
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    mr r31, r3
    stw r30, 0x78(r1)
    stw r29, 0x74(r1)
    addi r29, r4, lbl_801FF118@l
    beq lbl_8004B488
    li r3, 0x0
    b lbl_8004B70C
lbl_8004B488:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xf0
    beq lbl_8004B660
    bge lbl_8004B4B0
    cmpwi r0, 0x1
    beq lbl_8004B4E8
    bge lbl_8004B708
    cmpwi r0, 0x0
    bge lbl_8004B4BC
    b lbl_8004B708
lbl_8004B4B0:
    cmpwi r0, 0xf2
    bge lbl_8004B708
    b lbl_8004B6D4
lbl_8004B4BC:
    li r3, 0x0
    li r0, 0x1
    stw r3, 0x4(r31)
    sth r0, 0x10(r31)
    stw r0, 0x0(r31)
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_8004B708
    li r0, 0xf8
    stb r0, 0x2(r3)
    b lbl_8004B708
lbl_8004B4E8:
    addi r3, r1, 0x10
    addi r4, r29, 0x918
    crclr 6
    bl sprintf
    addi r3, r1, 0x10
    bl strlen
    mr r30, r3
    addi r3, r1, 0x10
    addi r8, r1, 0x8
    li r4, 0x12
    li r5, 0x12
    li r6, 0x0
    li r7, 0x0
    bl fn_80080A58
    lfs f0, lbl_80278A4C(r2)
    addi r0, r30, 0x1
    mulli r0, r0, 0x12
    li r3, 0x0
    fsubs f0, f1, f0
    li r5, 0x58
    li r6, 0xa0
    extsh r7, r0
    fctiwz f0, f0
    li r8, 0x3a
    li r9, 0x0
    stfd f0, 0x60(r1)
    lwz r4, 0x64(r1)
    bl fn_80082674
    li r3, 0x126
    li r4, 0x60
    li r5, 0x18
    li r6, 0x18
    li r7, -0x1
    la r8, lbl_80278A68(r2)
    crclr 6
    bl fn_800430AC
    lha r0, 0x10(r31)
    li r7, -0x1
    cmpwi r0, 0x0
    bne lbl_8004B590
    lis r3, 0xff80
    addi r7, r3, 0x20ff
lbl_8004B590:
    addi r8, r29, 0x179c
    li r3, 0x10e
    li r4, 0x76
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    lha r0, 0x10(r31)
    li r7, -0x1
    cmpwi r0, 0x0
    beq lbl_8004B5C4
    lis r3, 0xff80
    addi r7, r3, 0x20ff
lbl_8004B5C4:
    addi r8, r29, 0x17ac
    li r3, 0x172
    li r4, 0x76
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    lwz r4, 0xc(r31)
    lis r3, 0xc
    addi r0, r3, 0x3
    lwz r3, 0x20(r4)
    and. r0, r3, r0
    beq lbl_8004B61C
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lha r0, 0x10(r31)
    xori r0, r0, 0x1
    sth r0, 0x10(r31)
lbl_8004B61C:
    lwz r3, 0xc(r31)
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8004B63C
    lha r3, 0x10(r31)
    li r0, 0xf0
    stw r3, 0x4(r31)
    stw r0, 0x0(r31)
lbl_8004B63C:
    lwz r3, 0xc(r31)
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8004B708
    li r3, 0x2
    li r0, 0xf0
    stw r3, 0x4(r31)
    stw r0, 0x0(r31)
    b lbl_8004B708
lbl_8004B660:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    bne lbl_8004B688
    lis r4, lbl_8022342C@ha
    li r3, 0x400
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0xc74(r4)
    ori r0, r0, 0x20
    stw r0, 0xc74(r4)
    bl fn_800878A8
lbl_8004B688:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    bne lbl_8004B6B0
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_8004B6C8
lbl_8004B6B0:
    li r3, 0x300
    li r4, 0x6
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_8004B6C8:
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
lbl_8004B6D4:
    li r0, -0x1
    stw r0, 0x0(r31)
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_8004B6F0
    li r0, 0xf9
    stb r0, 0x2(r3)
lbl_8004B6F0:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x4(r31)
    addi r4, r3, lbl_8022342C@l
    mr r3, r31
    stw r0, 0x5c(r4)
    bl TskFree
lbl_8004B708:
    li r3, 0x0
lbl_8004B70C:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void menu_select_quit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    addi r3, r5, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8004B774
    lis r4, mission_quit_task@ha
    li r3, 0xb
    addi r4, r4, mission_quit_task@l
    li r5, 0x14
    bl TskSetPrevMalloc
    mr r4, r3
    b lbl_8004B78C
lbl_8004B774:
    lis r4, fn_8004B454@ha
    li r3, 0xb
    addi r4, r4, fn_8004B454@l
    li r5, 0x14
    bl TskSetPrevMalloc
    mr r4, r3
lbl_8004B78C:
    li r0, 0x0
    li r3, 0x0
    stw r0, 0x0(r4)
    stw r31, 0xc(r4)
    stw r30, 0x8(r4)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void debug_game_disp() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_801FF118@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    addi r30, r5, lbl_801FF118@l
    stw r29, 0x14(r1)
    mr r29, r4
    bl fn_8004C4AC
    clrlwi r0, r29, 16
    cmpwi r0, 0x101
    beq lbl_8004B918
    bge lbl_8004B86C
    cmpwi r0, 0x8
    beq lbl_8004BE54
    bge lbl_8004B834
    cmpwi r0, 0x4
    beq lbl_8004BB5C
    bge lbl_8004B824
    cmpwi r0, 0x2
    beq lbl_8004B92C
    bge lbl_8004B9D8
    cmpwi r0, 0x1
    bge lbl_8004B8E4
    b lbl_8004C1A0
lbl_8004B824:
    cmpwi r0, 0x6
    beq lbl_8004BCF4
    bge lbl_8004BDE0
    b lbl_8004BC40
lbl_8004B834:
    cmpwi r0, 0xd
    beq lbl_8004C0B8
    bge lbl_8004B858
    cmpwi r0, 0xb
    beq lbl_8004BFB0
    bge lbl_8004C044
    cmpwi r0, 0xa
    bge lbl_8004BF3C
    b lbl_8004BEC8
lbl_8004B858:
    cmpwi r0, 0x100
    bge lbl_8004B8D4
    cmpwi r0, 0xf
    bge lbl_8004C1A0
    b lbl_8004C12C
lbl_8004B86C:
    cmpwi r0, 0x10a
    beq lbl_8004BF94
    bge lbl_8004B8AC
    cmpwi r0, 0x106
    beq lbl_8004BD30
    bge lbl_8004B89C
    cmpwi r0, 0x104
    beq lbl_8004BB90
    bge lbl_8004BC7C
    cmpwi r0, 0x103
    bge lbl_8004BA0C
    b lbl_8004B960
lbl_8004B89C:
    cmpwi r0, 0x108
    beq lbl_8004BEAC
    bge lbl_8004BF20
    b lbl_8004BE38
lbl_8004B8AC:
    cmpwi r0, 0x10e
    beq lbl_8004C184
    bge lbl_8004B8C8
    cmpwi r0, 0x10c
    beq lbl_8004C09C
    bge lbl_8004C110
    b lbl_8004C028
lbl_8004B8C8:
    cmpwi r0, 0x1ff
    beq lbl_8004C1A8
    b lbl_8004C1A0
lbl_8004B8D4:
    addi r3, r30, 0x17bc
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004B8E4:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C1A8
    addi r3, r31, 0x38
    li r4, 0x0
    li r5, 0xb
    li r6, 0x1
    bl update_dbg_display_index
    mr r3, r31
    bl fn_8004C4AC
    b lbl_8004C1A8
lbl_8004B918:
    lha r4, 0x38(r31)
    addi r3, r30, 0x17cc
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004B92C:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C1A8
    addi r3, r31, 0x3a
    li r4, 0x0
    li r5, 0x3
    li r6, 0x1
    bl update_dbg_display_index
    mr r3, r31
    bl fn_8004C3CC
    b lbl_8004C1A8
lbl_8004B960:
    addi r3, r30, 0x17d8
    crclr 6
    bl GLIB_DPrintf
    lha r0, 0x3a(r31)
    cmpwi r0, 0x2
    beq lbl_8004B9B8
    bge lbl_8004B98C
    cmpwi r0, 0x0
    beq lbl_8004B998
    bge lbl_8004B9A8
    b lbl_8004C1A8
lbl_8004B98C:
    cmpwi r0, 0x4
    bge lbl_8004C1A8
    b lbl_8004B9C8
lbl_8004B998:
    la r3, lbl_80278A98(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004B9A8:
    la r3, lbl_80278AA0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004B9B8:
    la r3, lbl_80278AA8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004B9C8:
    addi r3, r30, 0x17e4
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004B9D8:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C1A8
    addi r3, r31, 0x3c
    li r4, 0x0
    li r5, 0x10
    li r6, 0x1
    bl update_dbg_display_index
    mr r3, r31
    bl fn_8004C3CC
    b lbl_8004C1A8
lbl_8004BA0C:
    addi r3, r30, 0x17f4
    crclr 6
    bl GLIB_DPrintf
    lha r0, 0x3c(r31)
    cmplwi r0, 0x10
    bgt lbl_8004BB4C
    lis r3, jumptable_80208CC4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208CC4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    la r3, lbl_80278AB0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278AB8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278AC0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278AC8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278AD0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278AD8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278AE0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278AE8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278AF0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278AF8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B00(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B08(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B10(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B18(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B20(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B28(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B30(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004BB4C:
    la r3, lbl_80278AB0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004BB5C:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C1A8
    addi r3, r31, 0x3e
    li r4, 0x0
    li r5, 0x7
    li r6, 0x1
    bl update_dbg_display_index
    mr r3, r31
    bl fn_8004C3CC
    b lbl_8004C1A8
lbl_8004BB90:
    addi r3, r30, 0x1800
    crclr 6
    bl GLIB_DPrintf
    lha r0, 0x3e(r31)
    cmplwi r0, 0x7
    bgt lbl_8004C1A8
    lis r3, jumptable_80208CA4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208CA4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    la r3, lbl_80278B38(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B40(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B48(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B50(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B58(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B60(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B68(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B70(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004BC40:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C1A8
    addi r3, r31, 0x24
    li r4, 0x0
    li r5, 0x3
    li r6, 0x1
    bl update_dbg_display_index
    lis r3, lbl_802233A8@ha
    lha r0, 0x24(r31)
    addi r3, r3, lbl_802233A8@l
    sth r0, 0x2e(r3)
    b lbl_8004C1A8
lbl_8004BC7C:
    addi r3, r30, 0x180c
    crclr 6
    bl GLIB_DPrintf
    lha r0, 0x24(r31)
    cmpwi r0, 0x2
    beq lbl_8004BCD4
    bge lbl_8004BCA8
    cmpwi r0, 0x0
    beq lbl_8004BCB4
    bge lbl_8004BCC4
    b lbl_8004C1A8
lbl_8004BCA8:
    cmpwi r0, 0x4
    bge lbl_8004C1A8
    b lbl_8004BCE4
lbl_8004BCB4:
    la r3, lbl_80278A98(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004BCC4:
    la r3, lbl_80278AA0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004BCD4:
    la r3, lbl_80278AA8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004BCE4:
    addi r3, r30, 0x17e4
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004BCF4:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C1A8
    addi r3, r31, 0x26
    li r4, 0x0
    li r5, 0x7
    li r6, 0x1
    bl update_dbg_display_index
    lis r3, lbl_802233A8@ha
    lha r0, 0x26(r31)
    addi r3, r3, lbl_802233A8@l
    sth r0, 0x30(r3)
    b lbl_8004C1A8
lbl_8004BD30:
    addi r3, r30, 0x1800
    crclr 6
    bl GLIB_DPrintf
    lha r0, 0x26(r31)
    cmplwi r0, 0x7
    bgt lbl_8004C1A8
    lis r3, jumptable_80208C84@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208C84@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    la r3, lbl_80278B38(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B78(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B80(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B88(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B90(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278B98(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278BA0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
    la r3, lbl_80278BA8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C1A8
lbl_8004BDE0:
    addi r3, r31, 0x28
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C1A8
    lha r0, 0x28(r31)
    cmpwi r0, 0x0
    beq lbl_8004BE20
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    ori r0, r0, 0x4
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004BE20:
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004BE38:
    addi r3, r30, 0x1818
    crclr 6
    bl GLIB_DPrintf
    lha r4, 0x28(r31)
    mr r3, r31
    bl fn_80013324
    b lbl_8004C1A8
lbl_8004BE54:
    addi r3, r31, 0x2a
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C1A8
    lha r0, 0x2a(r31)
    cmpwi r0, 0x0
    beq lbl_8004BE94
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    ori r0, r0, 0x8
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004BE94:
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 29, 27
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004BEAC:
    addi r3, r30, 0x1824
    crclr 6
    bl GLIB_DPrintf
    lha r4, 0x2a(r31)
    mr r3, r31
    bl fn_80013324
    b lbl_8004C1A8
lbl_8004BEC8:
    addi r3, r31, 0x2c
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C1A8
    lha r0, 0x2c(r31)
    cmpwi r0, 0x0
    beq lbl_8004BF08
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    ori r0, r0, 0x10
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004BF08:
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004BF20:
    addi r3, r30, 0x1830
    crclr 6
    bl GLIB_DPrintf
    lha r4, 0x2c(r31)
    mr r3, r31
    bl fn_80013324
    b lbl_8004C1A8
lbl_8004BF3C:
    addi r3, r31, 0x2e
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C1A8
    lha r0, 0x2e(r31)
    cmpwi r0, 0x0
    beq lbl_8004BF7C
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    ori r0, r0, 0x20
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004BF7C:
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004BF94:
    addi r3, r30, 0x183c
    crclr 6
    bl GLIB_DPrintf
    lha r4, 0x2e(r31)
    mr r3, r31
    bl fn_80013324
    b lbl_8004C1A8
lbl_8004BFB0:
    addi r3, r31, 0x30
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C1A8
    lha r0, 0x30(r31)
    cmpwi r0, 0x0
    beq lbl_8004BFF0
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    ori r0, r0, 0x80
    stw r0, 0x4(r3)
    b lbl_8004C004
lbl_8004BFF0:
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x4(r3)
lbl_8004C004:
    lha r0, 0x30(r31)
    cmpwi r0, 0x0
    beq lbl_8004C01C
    li r3, 0x0
    bl fn_8006BA90
    b lbl_8004C1A8
lbl_8004C01C:
    li r3, 0x0
    bl fn_8006B9D4
    b lbl_8004C1A8
lbl_8004C028:
    addi r3, r30, 0x1848
    crclr 6
    bl GLIB_DPrintf
    lha r4, 0x30(r31)
    mr r3, r31
    bl fn_80013324
    b lbl_8004C1A8
lbl_8004C044:
    addi r3, r31, 0x34
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C1A8
    lha r0, 0x34(r31)
    cmpwi r0, 0x0
    beq lbl_8004C084
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    ori r0, r0, 0x100
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004C084:
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 24, 22
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004C09C:
    addi r3, r30, 0x1854
    crclr 6
    bl GLIB_DPrintf
    lha r4, 0x34(r31)
    mr r3, r31
    bl fn_80013324
    b lbl_8004C1A8
lbl_8004C0B8:
    addi r3, r31, 0x36
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C1A8
    lha r0, 0x36(r31)
    cmpwi r0, 0x0
    beq lbl_8004C0F8
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004C0F8:
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    ori r0, r0, 0x200
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004C110:
    addi r3, r30, 0x1860
    crclr 6
    bl GLIB_DPrintf
    lha r4, 0x36(r31)
    mr r3, r31
    bl fn_80013324
    b lbl_8004C1A8
lbl_8004C12C:
    addi r3, r31, 0x32
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C1A8
    lha r0, 0x32(r31)
    cmpwi r0, 0x0
    beq lbl_8004C16C
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    ori r0, r0, 0x40
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004C16C:
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x4(r3)
    b lbl_8004C1A8
lbl_8004C184:
    addi r3, r30, 0x186c
    crclr 6
    bl GLIB_DPrintf
    lha r4, 0x32(r31)
    mr r3, r31
    bl fn_80013324
    b lbl_8004C1A8
lbl_8004C1A0:
    li r3, 0x1
    b lbl_8004C1AC
lbl_8004C1A8:
    li r3, 0x0
lbl_8004C1AC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8004C1C8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    beq lbl_8004C1EC
    li r3, 0x0
    b lbl_8004C36C
lbl_8004C1EC:
    lwz r4, 0x1c(r31)
    cmpwi r4, 0xf0
    beq lbl_8004C320
    bge lbl_8004C214
    cmpwi r4, 0x1
    beq lbl_8004C2D8
    bge lbl_8004C368
    cmpwi r4, 0x0
    bge lbl_8004C220
    b lbl_8004C368
lbl_8004C214:
    cmpwi r4, 0xf2
    bge lbl_8004C368
    b lbl_8004C328
lbl_8004C220:
    li r0, 0x0
    lis r4, debug_game_disp@ha
    stw r0, 0x20(r31)
    addi r4, r4, debug_game_disp@l
    li r5, 0xe
    bl fn_80013A10
    li r0, 0x1
    lis r3, lbl_802233A8@ha
    stb r0, 0x5(r31)
    addi r4, r3, lbl_802233A8@l
    li r0, 0x0
    stw r31, 0x10(r31)
    lha r3, 0x2e(r4)
    sth r3, 0x24(r31)
    lha r3, 0x30(r4)
    sth r3, 0x26(r31)
    lwz r3, 0x4(r4)
    extrwi r3, r3, 1, 29
    sth r3, 0x28(r31)
    lwz r3, 0x4(r4)
    extrwi r3, r3, 1, 28
    sth r3, 0x2a(r31)
    lwz r3, 0x4(r4)
    extrwi r3, r3, 1, 27
    sth r3, 0x2c(r31)
    lwz r3, 0x4(r4)
    extrwi r3, r3, 1, 26
    sth r3, 0x2e(r31)
    lwz r3, 0x4(r4)
    extrwi r3, r3, 1, 24
    sth r3, 0x30(r31)
    lwz r3, 0x4(r4)
    extrwi r3, r3, 1, 25
    sth r3, 0x32(r31)
    lwz r3, 0x4(r4)
    extrwi r3, r3, 1, 23
    sth r3, 0x34(r31)
    lwz r3, 0x4(r4)
    extrwi r3, r3, 1, 22
    xori r3, r3, 0x1
    sth r3, 0x36(r31)
    sth r0, 0x38(r31)
    lwz r3, 0x1c(r31)
    addi r0, r3, 0x1
    stw r0, 0x1c(r31)
    b lbl_8004C368
lbl_8004C2D8:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004C314
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r3, 0xf0
    li r0, 0x0
    stw r3, 0x1c(r31)
    stw r0, 0x20(r31)
lbl_8004C314:
    mr r3, r31
    bl fn_8001397C
    b lbl_8004C368
lbl_8004C320:
    addi r0, r4, 0x1
    stw r0, 0x1c(r31)
lbl_8004C328:
    li r0, -0x1
    lis r3, lbl_8022342C@ha
    stw r0, 0x1c(r31)
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x54(r4)
    lwz r5, 0x20(r31)
    addi r0, r3, 0x1
    stw r5, 0x5c(r4)
    stw r0, 0x54(r4)
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_8004C360
    li r0, 0x0
    stb r0, 0x2(r3)
lbl_8004C360:
    mr r3, r31
    bl TskFree
lbl_8004C368:
    li r3, 0x0
lbl_8004C36C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004C380() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, fn_8004C1C8@ha
    li r5, 0x40
    stw r0, 0x14(r1)
    addi r4, r4, fn_8004C1C8@l
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0xb
    bl TskSetNextMalloc
    li r0, 0x0
    stw r0, 0x1c(r3)
    stw r31, 0xc(r3)
    li r3, 0x0
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004C3CC() {
    nofralloc
    lha r0, 0x38(r3)
    cmpwi r0, 0x2
    beq lbl_8004C440
    bge lbl_8004C3EC
    cmpwi r0, 0x0
    beq lbl_8004C3F8
    bge lbl_8004C41C
    b lbl_8004C488
lbl_8004C3EC:
    cmpwi r0, 0x4
    bge lbl_8004C488
    b lbl_8004C464
lbl_8004C3F8:
    lis r4, lbl_802233A8@ha
    lha r0, 0x3a(r3)
    addi r4, r4, lbl_802233A8@l
    sth r0, 0x14(r4)
    lha r0, 0x3c(r3)
    sth r0, 0x24(r4)
    lha r0, 0x3e(r3)
    sth r0, 0x1c(r4)
    blr
lbl_8004C41C:
    lis r4, lbl_802233A8@ha
    lha r0, 0x3a(r3)
    addi r4, r4, lbl_802233A8@l
    sth r0, 0x16(r4)
    lha r0, 0x3c(r3)
    sth r0, 0x26(r4)
    lha r0, 0x3e(r3)
    sth r0, 0x1e(r4)
    blr
lbl_8004C440:
    lis r4, lbl_802233A8@ha
    lha r0, 0x3a(r3)
    addi r4, r4, lbl_802233A8@l
    sth r0, 0x18(r4)
    lha r0, 0x3c(r3)
    sth r0, 0x28(r4)
    lha r0, 0x3e(r3)
    sth r0, 0x20(r4)
    blr
lbl_8004C464:
    lis r4, lbl_802233A8@ha
    lha r0, 0x3a(r3)
    addi r4, r4, lbl_802233A8@l
    sth r0, 0x1a(r4)
    lha r0, 0x3c(r3)
    sth r0, 0x2a(r4)
    lha r0, 0x3e(r3)
    sth r0, 0x22(r4)
    blr
lbl_8004C488:
    lis r4, lbl_802233A8@ha
    lha r0, 0x3a(r3)
    addi r4, r4, lbl_802233A8@l
    sth r0, 0x1a(r4)
    lha r0, 0x3c(r3)
    sth r0, 0x2a(r4)
    lha r0, 0x3e(r3)
    sth r0, 0x22(r4)
    blr
}

asm void fn_8004C4AC() {
    nofralloc
    lha r0, 0x38(r3)
    cmpwi r0, 0x2
    beq lbl_8004C520
    bge lbl_8004C4CC
    cmpwi r0, 0x0
    beq lbl_8004C4D8
    bge lbl_8004C4FC
    b lbl_8004C568
lbl_8004C4CC:
    cmpwi r0, 0x4
    bge lbl_8004C568
    b lbl_8004C544
lbl_8004C4D8:
    lis r4, lbl_802233A8@ha
    addi r4, r4, lbl_802233A8@l
    lha r0, 0x14(r4)
    sth r0, 0x3a(r3)
    lha r0, 0x24(r4)
    sth r0, 0x3c(r3)
    lha r0, 0x1c(r4)
    sth r0, 0x3e(r3)
    blr
lbl_8004C4FC:
    lis r4, lbl_802233A8@ha
    addi r4, r4, lbl_802233A8@l
    lha r0, 0x16(r4)
    sth r0, 0x3a(r3)
    lha r0, 0x26(r4)
    sth r0, 0x3c(r3)
    lha r0, 0x1e(r4)
    sth r0, 0x3e(r3)
    blr
lbl_8004C520:
    lis r4, lbl_802233A8@ha
    addi r4, r4, lbl_802233A8@l
    lha r0, 0x18(r4)
    sth r0, 0x3a(r3)
    lha r0, 0x28(r4)
    sth r0, 0x3c(r3)
    lha r0, 0x20(r4)
    sth r0, 0x3e(r3)
    blr
lbl_8004C544:
    lis r4, lbl_802233A8@ha
    addi r4, r4, lbl_802233A8@l
    lha r0, 0x1a(r4)
    sth r0, 0x3a(r3)
    lha r0, 0x2a(r4)
    sth r0, 0x3c(r3)
    lha r0, 0x22(r4)
    sth r0, 0x3e(r3)
    blr
lbl_8004C568:
    lis r4, lbl_802233A8@ha
    addi r4, r4, lbl_802233A8@l
    lha r0, 0x1a(r4)
    sth r0, 0x3a(r3)
    lha r0, 0x2a(r4)
    sth r0, 0x3c(r3)
    lha r0, 0x22(r4)
    sth r0, 0x3e(r3)
    blr
}

asm void fn_8004C58C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_80208950@ha
    stw r0, 0x14(r1)
    clrlwi r0, r4, 16
    cmpwi r0, 0x101
    lis r4, lbl_801FF118@ha
    stw r31, 0xc(r1)
    mr r31, r3
    addi r3, r4, lbl_801FF118@l
    stw r30, 0x8(r1)
    addi r30, r5, lbl_80208950@l
    beq lbl_8004C694
    bge lbl_8004C600
    cmpwi r0, 0x4
    beq lbl_8004C788
    bge lbl_8004C5E8
    cmpwi r0, 0x2
    beq lbl_8004C6B4
    bge lbl_8004C718
    cmpwi r0, 0x1
    bge lbl_8004C640
    b lbl_8004C888
lbl_8004C5E8:
    cmpwi r0, 0x6
    beq lbl_8004C848
    blt lbl_8004C7E8
    cmpwi r0, 0x100
    bge lbl_8004C630
    b lbl_8004C888
lbl_8004C600:
    cmpwi r0, 0x106
    beq lbl_8004C874
    bge lbl_8004C624
    cmpwi r0, 0x104
    beq lbl_8004C7CC
    bge lbl_8004C82C
    cmpwi r0, 0x103
    bge lbl_8004C768
    b lbl_8004C6F8
lbl_8004C624:
    cmpwi r0, 0x1ff
    beq lbl_8004C890
    b lbl_8004C888
lbl_8004C630:
    addi r3, r3, 0x1878
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C890
lbl_8004C640:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C890
    addi r3, r31, 0x24
    li r4, 0x0
    li r5, 0x8
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C890
    lha r5, 0x24(r31)
    lis r3, lbl_802231A8@ha
    addi r4, r3, lbl_802231A8@l
    addi r3, r30, 0x3c
    slwi r0, r5, 2
    stw r5, 0x0(r4)
    lwzx r3, r3, r0
    bl HSD_VISetConfigure
    b lbl_8004C890
lbl_8004C694:
    lha r0, 0x24(r31)
    addi r4, r30, 0x60
    addi r3, r3, 0x1888
    slwi r0, r0, 2
    lwzx r4, r4, r0
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C890
lbl_8004C6B4:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C890
    addi r3, r31, 0x26
    li r4, 0x0
    li r5, 0x2
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C890
    lis r3, lbl_802231A8@ha
    lha r0, 0x26(r31)
    addi r3, r3, lbl_802231A8@l
    stw r0, 0x4(r3)
    b lbl_8004C890
lbl_8004C6F8:
    lha r0, 0x26(r31)
    addi r4, r30, 0x84
    addi r3, r3, 0x1898
    slwi r0, r0, 2
    lwzx r4, r4, r0
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C890
lbl_8004C718:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C890
    addi r3, r31, 0x28
    li r4, 0x0
    li r5, 0x2
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C890
    lis r4, lbl_802231A8@ha
    lis r3, lbl_8024B1C0@ha
    lha r0, 0x28(r31)
    addi r4, r4, lbl_802231A8@l
    addi r3, r3, lbl_8024B1C0@l
    stw r0, 0x8(r4)
    stw r0, 0x44(r3)
    b lbl_8004C890
lbl_8004C768:
    lha r0, 0x28(r31)
    addi r4, r30, 0x90
    addi r3, r3, 0x18a8
    slwi r0, r0, 2
    lwzx r4, r4, r0
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C890
lbl_8004C788:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C890
    addi r3, r31, 0x2c
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C890
    lis r3, lbl_802231A8@ha
    lha r0, 0x2c(r31)
    addi r3, r3, lbl_802231A8@l
    stw r0, 0x34(r3)
    b lbl_8004C890
lbl_8004C7CC:
    addi r3, r3, 0x18b8
    crclr 6
    bl GLIB_DPrintf
    lha r4, 0x2c(r31)
    mr r3, r31
    bl fn_80013324
    b lbl_8004C890
lbl_8004C7E8:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C890
    addi r3, r31, 0x2e
    li r4, 0x0
    li r5, 0x1
    li r6, 0x1
    bl update_dbg_display_index
    cmpwi r3, 0x0
    beq lbl_8004C890
    lis r3, lbl_802231A8@ha
    lha r0, 0x2e(r31)
    addi r3, r3, lbl_802231A8@l
    stw r0, 0x38(r3)
    b lbl_8004C890
lbl_8004C82C:
    addi r3, r3, 0x18c4
    crclr 6
    bl GLIB_DPrintf
    lha r4, 0x2e(r31)
    mr r3, r31
    bl fn_80013324
    b lbl_8004C890
lbl_8004C848:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 28
    bne lbl_8004C890
    addi r3, r31, 0x2a
    li r4, 0x0
    li r5, 0xff
    li r6, 0x1
    bl update_dbg_display_index
    b lbl_8004C890
lbl_8004C874:
    lha r4, 0x2a(r31)
    addi r3, r3, 0x18d0
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004C890
lbl_8004C888:
    li r3, 0x1
    b lbl_8004C894
lbl_8004C890:
    li r3, 0x0
lbl_8004C894:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004C8AC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    beq lbl_8004C8D0
    li r3, 0x0
    b lbl_8004CA04
lbl_8004C8D0:
    lwz r4, 0x1c(r31)
    cmpwi r4, 0xf0
    beq lbl_8004C9B8
    bge lbl_8004C8F8
    cmpwi r4, 0x1
    beq lbl_8004C970
    bge lbl_8004CA00
    cmpwi r4, 0x0
    bge lbl_8004C904
    b lbl_8004CA00
lbl_8004C8F8:
    cmpwi r4, 0xf2
    bge lbl_8004CA00
    b lbl_8004C9C0
lbl_8004C904:
    li r0, 0x0
    lis r4, fn_8004C58C@ha
    stw r0, 0x20(r31)
    addi r4, r4, fn_8004C58C@l
    li r5, 0x6
    bl fn_80013A10
    li r0, 0x1
    lis r3, lbl_802231A8@ha
    stb r0, 0x5(r31)
    addi r4, r3, lbl_802231A8@l
    li r0, 0x0
    stw r31, 0x10(r31)
    lwz r3, 0x0(r4)
    sth r3, 0x24(r31)
    lwz r3, 0x4(r4)
    sth r3, 0x26(r31)
    lwz r3, 0x8(r4)
    sth r3, 0x28(r31)
    lwz r3, 0x34(r4)
    sth r3, 0x2c(r31)
    lwz r3, 0x38(r4)
    sth r3, 0x2e(r31)
    sth r0, 0x2a(r31)
    lwz r3, 0x1c(r31)
    addi r0, r3, 0x1
    stw r0, 0x1c(r31)
    b lbl_8004CA00
lbl_8004C970:
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004C9AC
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r3, 0xf0
    li r0, 0x0
    stw r3, 0x1c(r31)
    stw r0, 0x20(r31)
lbl_8004C9AC:
    mr r3, r31
    bl fn_8001397C
    b lbl_8004CA00
lbl_8004C9B8:
    addi r0, r4, 0x1
    stw r0, 0x1c(r31)
lbl_8004C9C0:
    li r0, -0x1
    lis r3, lbl_8022342C@ha
    stw r0, 0x1c(r31)
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x54(r4)
    lwz r5, 0x20(r31)
    addi r0, r3, 0x1
    stw r5, 0x5c(r4)
    stw r0, 0x54(r4)
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_8004C9F8
    li r0, 0x0
    stb r0, 0x2(r3)
lbl_8004C9F8:
    mr r3, r31
    bl TskFree
lbl_8004CA00:
    li r3, 0x0
lbl_8004CA04:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004CA18() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, fn_8004C8AC@ha
    li r5, 0x30
    stw r0, 0x14(r1)
    addi r4, r4, fn_8004C8AC@l
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0xb
    bl TskSetNextMalloc
    li r0, 0x0
    stw r0, 0x1c(r3)
    stw r31, 0xc(r3)
    li r3, 0x0
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004CA64() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    clrlwi r0, r4, 16
    cmpwi r0, 0x103
    beq lbl_8004CB08
    bge lbl_8004CAAC
    cmpwi r0, 0x100
    beq lbl_8004CAD0
    bge lbl_8004CAA0
    cmpwi r0, 0x7
    bge lbl_8004CB48
    cmpwi r0, 0x1
    bge lbl_8004CB50
    b lbl_8004CB48
lbl_8004CAA0:
    cmpwi r0, 0x102
    bge lbl_8004CAF8
    b lbl_8004CAE4
lbl_8004CAAC:
    cmpwi r0, 0x106
    beq lbl_8004CB38
    bge lbl_8004CAC4
    cmpwi r0, 0x105
    bge lbl_8004CB28
    b lbl_8004CB18
lbl_8004CAC4:
    cmpwi r0, 0x1ff
    beq lbl_8004CB50
    b lbl_8004CB48
lbl_8004CAD0:
    lis r3, lbl_802009F8@ha
    addi r3, r3, lbl_802009F8@l
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004CB50
lbl_8004CAE4:
    lis r3, lbl_80200A08@ha
    addi r3, r3, lbl_80200A08@l
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004CB50
lbl_8004CAF8:
    la r3, lbl_80278BB0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004CB50
lbl_8004CB08:
    la r3, lbl_80278BB8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004CB50
lbl_8004CB18:
    la r3, lbl_80278BC0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004CB50
lbl_8004CB28:
    la r3, lbl_80278BC8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004CB50
lbl_8004CB38:
    la r3, lbl_80278BD0(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_8004CB50
lbl_8004CB48:
    li r3, 0x1
    b lbl_8004CB54
lbl_8004CB50:
    li r3, 0x0
lbl_8004CB54:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void start_menu_debug() {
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
    cmpwi r4, 0xf0
    beq lbl_8004CF34
    bge lbl_8004CBB0
    cmpwi r4, 0x1
    beq lbl_8004CBF8
    bge lbl_8004CF80
    cmpwi r4, 0x0
    bge lbl_8004CBBC
    b lbl_8004CF80
lbl_8004CBB0:
    cmpwi r4, 0xf2
    bge lbl_8004CF80
    b lbl_8004CF3C
lbl_8004CBBC:
    li r0, 0x0
    lis r4, fn_8004CA64@ha
    stw r0, 0x20(r28)
    li r0, -0x1
    addi r4, r4, fn_8004CA64@l
    li r5, 0x6
    stw r0, 0x24(r28)
    bl fn_80013A10
    li r0, 0x1
    stb r0, 0x5(r28)
    stw r28, 0x10(r28)
    lwz r3, 0x1c(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r28)
    b lbl_8004CF80
lbl_8004CBF8:
    lis r3, lbl_80222FB0@ha
    addi r30, r3, lbl_80222FB0@l
    lha r3, 0x2(r30)
    extsh. r0, r3
    bne lbl_8004CCF4
    lwz r0, 0x28(r29)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004CCD8
    li r3, 0x300
    li r4, 0x5
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    addi r4, r3, lbl_80222FB0@l
    li r5, 0x0
    sth r0, 0x2(r30)
    lis r3, lbl_80222EB0@ha
    li r0, 0x1
    sth r5, 0x4(r4)
    addi r3, r3, lbl_80222EB0@l
    stb r0, 0x7(r28)
    stb r5, 0x2(r28)
    lwz r0, 0xe8(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004CC70
    li r0, 0x3
    stw r0, 0x24(r28)
lbl_8004CC70:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0xa8(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004CC8C
    li r0, 0x2
    stw r0, 0x24(r28)
lbl_8004CC8C:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x68(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004CCA8
    li r0, 0x1
    stw r0, 0x24(r28)
lbl_8004CCA8:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004CCC4
    li r0, 0x0
    stw r0, 0x24(r28)
lbl_8004CCC4:
    lwz r0, 0x38(r29)
    cmpwi r0, 0x0
    bge lbl_8004CCD8
    subfic r0, r0, -0x1
    stw r0, 0x24(r28)
lbl_8004CCD8:
    lis r3, lbl_80222FB0@ha
    lha r4, 0x2(r30)
    addi r3, r3, lbl_80222FB0@l
    lha r0, 0x4(r3)
    xor r0, r4, r0
    sth r0, 0x0(r3)
    b lbl_8004CF80
lbl_8004CCF4:
    extsh. r0, r3
    ble lbl_8004CF14
    lwz r0, 0x24(r28)
    cmpwi r0, 0x0
    blt lbl_8004CD48
    lis r3, lbl_80222EB0@ha
    slwi r0, r0, 6
    addi r4, r3, lbl_80222EB0@l
    add r3, r4, r0
    lwz r0, 0x28(r3)
    stw r0, 0x28(r29)
    lwz r0, 0x24(r28)
    slwi r0, r0, 6
    add r3, r4, r0
    lwz r0, 0x20(r3)
    stw r0, 0x20(r29)
    lwz r0, 0x24(r28)
    slwi r0, r0, 6
    add r3, r4, r0
    lwz r0, 0x24(r3)
    stw r0, 0x24(r29)
lbl_8004CD48:
    lis r3, lbl_80222FB0@ha
    li r0, 0x0
    addi r31, r3, lbl_80222FB0@l
    sth r0, 0x4(r31)
    lbz r0, 0x2(r28)
    cmplwi r0, 0xf8
    beq lbl_8004CF80
    lwz r0, 0x24(r29)
    rlwinm. r0, r0, 0, 25, 26
    bne lbl_8004CD78
    mr r3, r28
    bl fn_8001397C
lbl_8004CD78:
    lwz r0, 0x28(r29)
    rlwinm. r3, r0, 0, 19, 19
    beq lbl_8004CDB4
    lwz r0, 0x24(r29)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8004CDB4
    li r3, 0x300
    li r4, 0x6
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r0, 0xf0
    stw r0, 0x1c(r28)
    b lbl_8004CF80
lbl_8004CDB4:
    lbz r0, 0x7(r28)
    cmplwi r0, 0x1
    bne lbl_8004CE2C
    cmplwi r3, 0x0
    beq lbl_8004CE00
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r5, -0x4
    li r4, 0x0
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r5, 0x2(r30)
    sth r4, 0x4(r31)
    sth r0, lbl_80222FB0@l(r3)
    b lbl_8004CF80
lbl_8004CE00:
    lwz r0, 0x20(r29)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8004CE14
    li r0, 0xf
    sth r0, 0x4(r31)
lbl_8004CE14:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_8004CF80
lbl_8004CE2C:
    cmplwi r3, 0x0
    beq lbl_8004CF80
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r0, 0xf8
    stb r0, 0x2(r28)
    lbz r0, 0x7(r28)
    cmpwi r0, 0x4
    beq lbl_8004CE9C
    bge lbl_8004CE74
    cmpwi r0, 0x2
    beq lbl_8004CE84
    bge lbl_8004CE90
    b lbl_8004CEF4
lbl_8004CE74:
    cmpwi r0, 0x6
    beq lbl_8004CED4
    bge lbl_8004CEF4
    b lbl_8004CEB4
lbl_8004CE84:
    mr r3, r28
    bl fn_8004CA18
    b lbl_8004CEFC
lbl_8004CE90:
    mr r3, r28
    bl fn_8004C380
    b lbl_8004CEFC
lbl_8004CE9C:
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl HeapGetLastUnused
    li r0, 0x0
    stb r0, 0x2(r28)
    b lbl_8004CEFC
lbl_8004CEB4:
    bl fn_80014894
    li r3, 0x0
    bl fn_8006F4C4
    li r3, 0x1
    bl fn_8006C448
    li r0, 0x0
    stb r0, 0x2(r28)
    b lbl_8004CEFC
lbl_8004CED4:
    li r3, 0x0
    li r4, 0x1
    li r5, 0x1
    bl hsdDumpClassStat
    bl HSD_ObjDumpStat
    li r0, 0x0
    stb r0, 0x2(r28)
    b lbl_8004CEFC
lbl_8004CEF4:
    li r0, 0x0
    stb r0, 0x2(r28)
lbl_8004CEFC:
    lha r4, 0x2(r30)
    lis r3, lbl_80222FB0@ha
    lha r0, 0x4(r31)
    xor r0, r4, r0
    sth r0, lbl_80222FB0@l(r3)
    b lbl_8004CF80
lbl_8004CF14:
    extsh. r0, r3
    bge lbl_8004CF24
    addi r0, r3, 0x1
    sth r0, 0x2(r30)
lbl_8004CF24:
    lis r3, lbl_80222FB0@ha
    li r0, 0xf
    sth r0, lbl_80222FB0@l(r3)
    b lbl_8004CF80
lbl_8004CF34:
    addi r0, r4, 0x1
    stw r0, 0x1c(r28)
lbl_8004CF3C:
    li r0, -0x1
    lis r5, lbl_8022342C@ha
    stw r0, 0x1c(r28)
    lis r3, lbl_80222BA8@ha
    lis r4, lbl_80222FB0@ha
    addi r6, r5, lbl_8022342C@l
    lwz r7, 0x20(r28)
    addi r5, r4, lbl_80222FB0@l
    li r0, 0x0
    addi r3, r3, lbl_80222BA8@l
    stw r7, 0x5c(r6)
    mr r4, r28
    stw r0, 0x8(r5)
    stw r0, 0x10(r5)
    bl SLIB_M_Free__FUlPv
    li r3, -0x1
    b lbl_8004CF8C
lbl_8004CF80:
    lis r3, lbl_80222FB0@ha
    addi r3, r3, lbl_80222FB0@l
    lha r3, 0x0(r3)
lbl_8004CF8C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (16/10/26 14:54) — T5.67: C del port de code_80044b80.c, escrito desde el asm: las pausas propias del combate normal
 * y del modo entrenamiento (fn_80014740 instala su manejador en lbl_80222FB0 +0x8 con su bloque en +0x10, y fn_80014488 lo
 * llama cada frame con el mando combinado), el texto de la pausa del combate y la confirmación de «salir». Los parches de
 * SCON4 del tramo (docs/scon4/inventory.csv) van bajo SCON4() en su sitio; los ganchos C2 se leen del asm de la cueva de
 * SG4JDA (build/SG4JDA/asm/scon4/exi2_cave.s). */
#include "game/game.h"
#include "game/slib.h"
#include "game/tsk.h"
#include "guest/ppcfp.h"

/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);  /* MSL; las cadenas no llevan % */
size_t strlen(const char* s); _Pragma("GCC diagnostic ignored \"-Warray-bounds\"") /* RKO (04/11/26 20:44) — T5.80 (R): falso positivo de GCC (regla de T5.32) en CU32(DP(u8, CU32(t, 0xC)), off) de fn_8004B454, camera_task y mission_quit_task */

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CU16(c, o) (((gu16*)((u8*)(c) + (o)))->v)
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)
#define CU8(c, o) (((u8*)(c))[o])
/* lbl_80222FB0 (SlibPause, code_80014480.c): +0 valor del frame, +2 paso, +4 bloqueo, +0x8 manejador de la pausa del modo,
 * +0x10 su bloque, +0x14 configuración de mando guardada al pausar (fn_80014284) */
#define SP_U32(o) CU32(&lbl_80222FB0, o)
#define SP_S32(o) CS32(&lbl_80222FB0, o)
#define PAUSE_VALUE() (lbl_80222FB0.value = lbl_80222FB0.step ^ lbl_80222FB0.lock)
/* mandos por puerto (0x40 B): +0x20 y +0x24 botones (0x24: mantenidos), +0x28 pulsados este frame; dirección en u32 */
extern u8 lbl_80222EB0[];
#define PADW(n, o) (DP(gu32, GADDR(lbl_80222EB0) + ((u32)(n) << 6) + (u32)(o))->v)
/* GameState (lbl_8022342C): +0x5C resultado del menú, +0x60/+0x64/+0x68 ajustes del entrenamiento */
#define GS(o) CS32(&lbl_8022342C, o)
/* palabra de flags de la escena (GameCfg.sceneWork, relectura en cada acceso como el asm) */
#define SCENE_FLAGS (DP(gu32, lbl_802261D8.sceneWork)->v)

extern u8 lbl_801FF118[];            /* .rodata: +0x918 11 espacios (caja de «salir»), +0x179C «はい», +0x17AC «いいえ» */
extern u8 lbl_801FF494[];            /* 14 espacios (caja de la pausa) */
extern u8 lbl_802182A8[];            /* SG4JDA: +0x48 " PAUSED BY P59" (+0x54: los dos caracteres del puerto) */
extern gs32 lbl_80276B88[2];         /* SG4JDA: [1] frames con START mantenido («Hold Start to Pause») */
extern const gf32 lbl_80278A4C;      /* 9.0f */
extern const u8 lbl_80278A50[8];     /* «ポーズ» */
extern const u8 lbl_80278A58[8];     /* «再開» */
extern const u8 lbl_80278A60[8];     /* «技表» */
extern const u8 lbl_80278A68[8];     /* «終了» */

s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
void call_HSD_PadRumbleRemoveAll(void);
void fn_800CFFA4(s32 vol);
s32 fn_80014284(int x);
void fn_80099DAC(s32 a, s32 b, s32 c, s32 d, s32 e);
void fn_80087A28(s16 n);
void fn_800878A8(u32 m);
void set_text_size(s32 w, s32 h);
void set_text_color(u32 rgba);
void set_text_position(s32 x, s32 y);
f32 fn_80080A58(const u8* s, s8 adv, s8 lh, u32 flags, u8 font, void* size);
void fn_80082674(s32 tex, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);
void fn_800430AC(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);
/* code_80013324.c (menú de opciones: +0x2 estado, +0x6 opciones, +0x7 cursor, +0x8 función de dibujo, +0x10 su dato) */
void fn_80013A10(void* m, void* draw, s32 n);
void fn_8001397C(void* m);
/* dibujo de cada opción (fn_8001397C la llama con GFNCALL(dato, id); devuelve 1 si la opción no existe) */
s32 training_mode_option(void* b, u32 id);
s32 battle_paused_display(void* b, u32 id);
/* manejadores (fn_80014488) y tareas (TskExec) que se instalan como direcciones de consola */
s32 training_mode_menu_handler(void* blk, int x);
s32 battle_menu_handler(void* blk, int x);
s32 mission_menu_handler(void* blk, int x);
s32 start_menu_debug(void* blk, int x);
s32 fn_8004B454(void* data, int msg);
s32 mission_quit_task(void* data, int msg);
s32 menu_select_strings(void* b, void* pad, s32 port);
s32 menu_select_quit(void* b, void* pad);
void training_mode_set_defaults(void* blk);

/* caja translúcida centrada para un título: el ancho sale de la cadena de espacios fmt (sprintf en 0x50 B de la pila, como
 * el asm) medida con fn_80080A58; x = esa medida - 9 */
static void menu_box(const u8* fmt, s32 y, s32 h) {
    char buf[0x50];
    gf32 size[2];
    s32 n;
    f32 f;

    msl_sprintf(buf, (const char*)fmt);
    n = (s32)strlen(buf);
    f = fn_80080A58((const u8*)buf, 0x12, 0x12, 0, 0, (void*)size);
    fn_80082674(0, PPC_FCTIWZ(PPC_FSUBS(f, lbl_80278A4C.v)), (s16)y, 0xA0, (s16)((n + 1) * 0x12), h, 0);
}

/* pausa del modo entrenamiento (bloque de 0x48 B): +0x1C estado (0 crear el menú de 11 opciones; 1 pausa; 2/3 espera de 10
 * frames tras «reiniciar» o «salir»; 0xF0/0xF1 fin), +0x20 contador, +0x24 resultado para GameState+0x5C, +0x28 puerto que
 * pausó, +0x2C… opciones (s16). En la pausa, A sobre la opción 9 abre la lista de técnicas, la 0xA reinicia y la 0xB pregunta
 * si salir; B, START o A en la 1 cierran y aplican las opciones (GameState +0x60-0x68 y TskSendMsg(0x8000)) */
s32 training_mode_menu_handler(void* blk, int x) {
    u8* b = (u8*)blk;
    u8* pad = DP(u8, (u32)x);
    s16 step;
    u32 t;

    switch (CS32(b, 0x1C)) {
    case 0: /* 0x80044BE4 */
        CS32(b, 0x24) = 0;
        fn_80013A10(b, GFNP(training_mode_option), 0xB);
        CU8(b, 4) = 0xFF;
        CU8(b, 5) = 0;
        CU32(b, 0x10) = GADDR(b);
        CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
        break;
    case 1: /* 0x80044C20: opciones → flags de la escena (0x800000 sin la 0x32, 0x400000 sin la 0x2E) y del HUD */
        if (CS16(b, 0x32) != 0) {
            SCENE_FLAGS &= ~0x00800000u;
        } else {
            SCENE_FLAGS |= 0x00800000u;
        }
        if (CS16(b, 0x2E) != 0) {
            SCENE_FLAGS &= ~0x00400000u;
            lbl_802233A8.flags4 |= 4;
        } else {
            SCENE_FLAGS |= 0x00400000u;
            lbl_802233A8.flags4 &= ~4u;
        }
        step = lbl_80222FB0.step;
        if (step == 0) {
            /* sin pausa: START (o un puerto forzado en +0x38 < 0) la abre */
            if ((CU32(pad, 0x28) & 0x1000) || CS32(pad, 0x38) < 0) {
                sound_queue_add(0x300, 5, 0x7F00, 0, 0);
                call_HSD_PadRumbleRemoveAll();
                lbl_80222FB0.step = 0xF;
                lbl_80222FB0.lock = 0;
                CU8(b, 7) = 1;
                CU8(b, 2) = 0;
                /* SCON4: li r3, 0 → li r3, -1 en +0x1A8 (sin documentar) */
                fn_800CFFA4(SCON4() ? -1 : 0);
                SP_S32(0x14) = fn_80014284(1);
                if (PADW(3, 0x28) & 0x1000) CS32(b, 0x28) = 3;
                if (PADW(2, 0x28) & 0x1000) CS32(b, 0x28) = 2;
                if (PADW(1, 0x28) & 0x1000) CS32(b, 0x28) = 1;
                if (PADW(0, 0x28) & 0x1000) CS32(b, 0x28) = 0;
                if (CS32(pad, 0x38) < 0) CS32(b, 0x28) = ~CS32(pad, 0x38);
            }
            PAUSE_VALUE();
            break;
        }
        if (step > 0) {
            /* en pausa: el menú lo maneja solo el puerto que pausó */
            if (CS32(b, 0x28) >= 0) {
                CU32(pad, 0x28) = PADW(CS32(b, 0x28), 0x28);
                CU32(pad, 0x20) = PADW(CS32(b, 0x28), 0x20);
                CU32(pad, 0x24) = PADW(CS32(b, 0x28), 0x24);
            }
            lbl_80222FB0.lock = 0;
            if (CU8(b, 2) == 0xF9) {
                /* vuelta de la confirmación (GameState+0x5C = respuesta) */
                CU8(b, 2) = 0;
                if (CU8(b, 7) == 0xA) {
                    if (GS(0x5C) == 1) {
                        lbl_80222FB0.step = 0;
                        lbl_80222FB0.lock = 0;
                        lbl_80222FB0.value = 0xF;
                        CS32(b, 0x20) = 0;
                        CS32(b, 0x1C) = 3;
                    }
                } else if (CU8(b, 7) == 0xB) {
                    if (GS(0x5C) == 0) {
                        fn_80099DAC(0x3C, 0x100, 0, 1, 7);
                        fn_800CFFA4(-1);
                        CS32(b, 0x20) = 0;
                        CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
                        break;
                    }
                }
            }
            if (CU8(b, 2) == 0xF8) break;
            fn_8001397C(b);
            t = CU32(pad, 0x28);
            if ((t & 0x200) || (t & 0x1000) || (CU8(b, 7) == 1 && (t & 0x100))) {
                /* cerrar (paso -10) y aplicar las opciones */
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                lbl_80222FB0.step = -10;
                lbl_80222FB0.lock = 0;
                lbl_80222FB0.value = 0xF;
                GS(0x60) = 0;
                GS(0x68) = 0;
                GS(0x64) = CS16(b, 0x2C) + 0x11;
                if (CS16(b, 0x30) != 0) GS(0x68) = 1;
                if (CS16(b, 0x34) != 0) GS(0x68) |= 4;
                if (CS16(b, 0x38) != 0) GS(0x68) |= 0x10;
                if (CS16(b, 0x40) != 0) GS(0x68) |= 0xC000;
                if (CS16(b, 0x42) != 0) GS(0x68) |= 8;
                if (CS16(b, 0x44) != 0) GS(0x68) |= 0x80000;
                TskSendMsg(0x8000);
                break;
            }
            if (CU8(b, 7) == 1) {
                PAUSE_VALUE();
                break;
            }
            if (!(t & 0x100)) break;
            CU8(b, 2) = 0xF8;
            switch (CU8(b, 7)) {
            case 9: /* lista de técnicas del puerto que pausó */
                if (CS32(b, 0x28) >= 0) {
                    sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                    menu_select_strings(b, pad, CS32(b, 0x28));
                }
                break;
            case 0xA: /* reiniciar: fundido y estado 2 */
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                fn_80099DAC(0x3C, 0x100, 0, 1, 7);
                fn_800CFFA4(-1);
                CS32(b, 0x20) = 0;
                CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
                break;
            case 0xB: /* salir: confirmación */
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                menu_select_quit(b, pad);
                break;
            default:
                CU8(b, 2) = 0;
                break;
            }
            PAUSE_VALUE();
            break;
        }
        /* cerrando: el paso negativo vuelve a 0; al llegar, volumen y configuración de mando de antes */
        if (step < 0) lbl_80222FB0.step = step + 1;
        if (lbl_80222FB0.step == 0) {
            fn_800CFFA4(-1);
            fn_80014284(SP_S32(0x14));
        }
        lbl_80222FB0.value = 0xF;
        break;
    case 2: /* 0x80045184: tras 10 frames, reiniciar (opción 0xA) o terminar */
        CS32(b, 0x20) = CS32(b, 0x20) + 1;
        if (CS32(b, 0x20) > 10) {
            if (CU8(b, 7) == 0xA) {
                training_mode_set_defaults(b);
                lbl_80222FB0.step = 0;
                lbl_80222FB0.value = 0xF;
                TskSendMsg(1);
                CS32(b, 0x1C) = 1;
            } else {
                CS32(b, 0x1C) = 0xF0;
            }
        }
        break;
    case 3: /* 0x800451E4: reinicio confirmado */
        CS32(b, 0x20) = CS32(b, 0x20) + 1;
        if (CS32(b, 0x20) > 10) {
            lbl_802261D8.flags &= ~0x20u;
            training_mode_set_defaults(b);
            fn_80099DAC(0x3C, 0x100, 0, 1, 7);
            fn_800CFFA4(-1);
            TskSendMsg(1);
            lbl_80222FB0.step = 0;
            lbl_80222FB0.value = 0xF;
            CS32(b, 0x1C) = 1;
        }
        break;
    case 0xF0: /* 0x8004525C */
        CS32(b, 0x1C) = 0xF1;
        fn_80087A28(0);
        /* fallthrough */
    case 0xF1: { /* 0x8004526C: fin: resultado, pausa sin manejador y bloque liberado */
        u32 f4;

        CS32(b, 0x1C) = -1;
        f4 = lbl_802233A8.flags4;
        GS(0x5C) = CS32(b, 0x24);
        SP_U32(0x8) = 0;
        SP_U32(0x10) = 0;
        lbl_802233A8.flags4 = f4 | 4;
        SLIB_M_Free(GADDR(lbl_80222BA8), b);
        return -1;
    }
    default:
        break;
    }
    return lbl_80222FB0.value;
}

/* modo 3 de fn_80014740: bloque de 0x48 B y manejador training_mode_menu_handler */
void training_mode_css_init(void) {
    u8* b = (u8*)F_LoadMalloc(lbl_80222BA8, 0x48);

    SP_U32(0x10) = GADDR(b);
    SP_U32(0x8) = GFNU(training_mode_menu_handler);
    CS32(b, 0x1C) = 0;
    if (SCON4()) {
        /* «3MC Training Mode is 1v1 Training Mode and 1v1 Training Mode Uses Fight Debug Menu» (gancho C2 en +0x38,
         * scon4_c2_3mc_training_mode_is_1v1_training_mode_a_1): el entrenamiento de スリーマンセル (modo 7) pasa a ser
         * el de 1 contra 1 (6); en los demás, la pausa es la del menú de depuración */
        if ((u32)lbl_802261D8.battleMode == 7) {
            lbl_802261D8.battleMode = 6;
        } else {
            SP_U32(0x8) = GFNU(start_menu_debug);
        }
    }
    training_mode_set_defaults(b);
}

/* RKO (16/10/26 19:43) — T5.68: fin del modo 3 de fn_80014740 (fn_800146CC la llama al acabar el entrenamiento): vacía en el
 * asm (blr) */
void fn_80045344(void) {
}

/* opciones del entrenamiento por defecto (s16 en +0x2C…+0x44) y HUD 2D del cursor del menú */
void training_mode_set_defaults(void* blk) {
    u8* b = (u8*)blk;

    /* SCON4: «Training Mode Default 2P Action: 2P Control» (gancho C2 en +0x8, scon4_c2_training_mode_default_2p_action_2p_contr_1) */
    CS16(b, 0x2C) = SCON4() ? 2 : 0;
    CS16(b, 0x2E) = 1;
    CS16(b, 0x30) = 1;
    /* SCON4: «Training Mode Default Show Inputs: OFF» (+0x1C: sth r0 → sth r5) */
    CS16(b, 0x32) = SCON4() ? 0 : 1;
    CS16(b, 0x34) = 0;
    CS16(b, 0x36) = 0;
    CS16(b, 0x38) = 0;
    CS16(b, 0x3A) = 0;
    CS16(b, 0x3C) = 0;
    CS16(b, 0x3E) = 0;
    /* SCON4: +0x38, sth r0 → sth r5 (sin documentar) */
    CS16(b, 0x40) = SCON4() ? 0 : 1;
    CS16(b, 0x42) = 0;
    CS16(b, 0x44) = 0;
    lbl_802233A8.flags4 |= 4;
}

/* dibujo de las opciones de la pausa del combate (id 0x100 título, 0x101-0x103 opciones, 0x1FF fin; 1-3 existen): la
 * opción del cursor (+0x7) en amarillo. Devuelve 1 si la opción no existe */
s32 battle_paused_display(void* blk, u32 idw) {
    u8* b = (u8*)blk;
    u32 id = idw & 0xFFFF;
    u32 rgba = 0xFFFFFFFFu;
    s32 x;
    s32 y;
    s32 d;

    if ((s32)id == CU8(b, 7) + 0x100) rgba = 0xFF8020FFu;
    d = (s32)id - 0x100;
    x = 0x11C;
    y = 0x60;
    if (d != 0) {
        x = 0xCC;
        y = d * 0x12 + 0x64;
    }
    set_text_size(0x12, 0x12);
    set_text_color(rgba);
    set_text_position((s16)x, (s16)y);
    switch (id) {
    case 0x100:
        menu_box(lbl_801FF494, y - 9, 0x5E);
        /* SCON4: «Display Player Who Paused» (gancho C2 en +0x148, scon4_c2_display_player_who_paused_1): el título es
         * " PAUSED BY Pn" (battle_menu_handler escribe n en +0x54) */
        fn_800430AC(0, y, 0x18, 0x18, rgba, SCON4() ? (char*)lbl_802182A8 + 0x48 : (char*)lbl_80278A50);
        return 0;
    case 0x101:
        fn_800430AC(0x126, y, 0x18, 0x18, rgba, (char*)lbl_80278A58);
        return 0;
    case 0x102:
        fn_800430AC(0x126, y, 0x18, 0x18, rgba, (char*)lbl_80278A60);
        return 0;
    case 0x103:
        fn_800430AC(0x126, y, 0x18, 0x18, rgba, (char*)lbl_80278A68);
        return 0;
    case 1:
    case 2:
    case 3:
    case 0x1FF:
        return 0;
    default:
        return 1;
    }
}

/* «Display Player Who Paused» de SCON4: los dos caracteres del puerto en el título (lbl_802182A8 + 0x54) */
#define PAUSED_BY(v) CU16(lbl_802182A8, 0x54) = (u16)(v)

/* pausa del combate normal (bloque de 0x2C B): como la del entrenamiento con 3 opciones (1 continuar, 2 técnicas, 3 salir),
 * sin opciones que aplicar. SCON4 la abre con START mantenido 20 frames, mira los botones mantenidos de cada puerto y escribe
 * en el título quién pausó (ganchos C2 de inventory.csv en +0xAC…+0x1A0) */
s32 battle_menu_handler(void* blk, int x) {
    u8* b = (u8*)blk;
    u8* pad = DP(u8, (u32)x);
    s16 step;
    u32 t;
    u32 o;

    switch (CS32(b, 0x1C)) {
    case 0: /* 0x80047760 */
        CS32(b, 0x24) = 0;
        fn_80013A10(b, GFNP(battle_paused_display), 3);
        CU8(b, 4) = 0xFF;
        CU8(b, 5) = 0;
        CU32(b, 0x10) = GADDR(b);
        CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
        break;
    case 1: /* 0x8004779C */
        step = lbl_80222FB0.step;
        if (step == 0) {
            if (SCON4()) {
                /* «Hold Start to Pause» (scon4_c2_hold_start_to_pause_1): con START mantenido (+0x24) cuenta frames en
                 * lbl_80276B88[1]; pasados 20, vuelve a 0 y fuerza START pulsado en el puerto 0 */
                if (CU32(pad, 0x24) & 0x1000) {
                    s32 n = lbl_80276B88[1].v;

                    if (n > 0x14) {
                        lbl_80276B88[1].v = 0;
                        PADW(0, 0x28) = 0x1000;
                        t = 0x1000;
                    } else {
                        lbl_80276B88[1].v = n + 1;
                        t = 0;
                    }
                } else {
                    lbl_80276B88[1].v = 0;
                    t = 0;
                }
            } else {
                t = CU32(pad, 0x28);
            }
            if ((t & 0x1000) || CS32(pad, 0x38) < 0) {
                sound_queue_add(0x300, 5, 0x7F00, 0, 0);
                call_HSD_PadRumbleRemoveAll();
                lbl_80222FB0.step = 0xF;
                lbl_80222FB0.lock = 0;
                CU8(b, 7) = 1;
                CU8(b, 2) = 0;
                /* SCON4: li r3, 0 → li r3, -1 en +0xF8 (sin documentar) */
                fn_800CFFA4(SCON4() ? -1 : 0);
                SP_S32(0x14) = fn_80014284(1);
                /* SCON4: botones mantenidos (+0x24) en vez de pulsados (+0x28) y el puerto en el título
                 * (scon4_c2_display_player_who_paused_2…5) */
                o = SCON4() ? 0x24 : 0x28;
                if (PADW(3, o) & 0x1000) {
                    if (SCON4()) PAUSED_BY(0x3420);
                    CS32(b, 0x28) = 3;
                }
                if (PADW(2, o) & 0x1000) {
                    if (SCON4()) PAUSED_BY(0x3320);
                    CS32(b, 0x28) = 2;
                }
                if (PADW(1, o) & 0x1000) {
                    if (SCON4()) PAUSED_BY(0x3220);
                    CS32(b, 0x28) = 1;
                }
                if (PADW(0, o) & 0x1000) {
                    if (SCON4()) PAUSED_BY(0x3120);
                    CS32(b, 0x28) = 0;
                }
                if (CS32(pad, 0x38) < 0) {
                    if (SCON4()) {
                        /* scon4_c2_display_player_who_paused_6: comparaciones encadenadas sobre el valor ya cambiado */
                        u32 s = ~(u32)CS32(pad, 0x38);

                        if ((s32)s == 3) s = 0x3420;
                        if ((s32)s == 2) s = 0x3320;
                        if ((s32)s == 1) s = 0x3220;
                        if ((s32)s == 0) s = 0x3120;
                        PAUSED_BY(s);
                    }
                    CS32(b, 0x28) = ~CS32(pad, 0x38);
                }
            }
            PAUSE_VALUE();
            break;
        }
        if (step > 0) {
            if (CS32(b, 0x28) >= 0) {
                CU32(pad, 0x28) = PADW(CS32(b, 0x28), 0x28);
                CU32(pad, 0x20) = PADW(CS32(b, 0x28), 0x20);
                CU32(pad, 0x24) = PADW(CS32(b, 0x28), 0x24);
            }
            lbl_80222FB0.lock = 0;
            if (CU8(b, 2) == 0xF9) {
                CU8(b, 2) = 0;
                if (CU8(b, 7) == 3 && GS(0x5C) == 0) {
                    fn_80099DAC(0x3C, 0x100, 0, 1, 7);
                    fn_800CFFA4(-1);
                    CS32(b, 0x20) = 0;
                    CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
                    break;
                }
            }
            if (CU8(b, 2) == 0xF8) break;
            fn_8001397C(b);
            t = CU32(pad, 0x28);
            if ((t & 0x200) || (t & 0x1000) || (CU8(b, 7) == 1 && (t & 0x100))) {
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                lbl_80222FB0.step = -10;
                lbl_80222FB0.lock = 0;
                lbl_80222FB0.value = 0xF;
                break;
            }
            if (CU8(b, 7) == 1) {
                PAUSE_VALUE();
                break;
            }
            if (!(t & 0x100)) break;
            CU8(b, 2) = 0xF8;
            switch (CU8(b, 7)) {
            case 2:
                if (CS32(b, 0x28) >= 0) {
                    sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                    menu_select_strings(b, pad, CS32(b, 0x28));
                }
                break;
            case 3:
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                menu_select_quit(b, pad);
                break;
            default:
                CU8(b, 2) = 0;
                break;
            }
            PAUSE_VALUE();
            break;
        }
        if (step < 0) lbl_80222FB0.step = step + 1;
        if (lbl_80222FB0.step == 0) {
            fn_800CFFA4(-1);
            fn_80014284(SP_S32(0x14));
        }
        lbl_80222FB0.value = 0xF;
        break;
    case 2: /* 0x80047B0C */
        CS32(b, 0x20) = CS32(b, 0x20) + 1;
        if (CS32(b, 0x20) > 10) CS32(b, 0x1C) = 0xF0;
        break;
    case 0xF0: /* 0x80047B30 */
        CS32(b, 0x1C) = 0xF1;
        fn_80087A28(0);
        /* fallthrough */
    case 0xF1: /* 0x80047B40 */
        CS32(b, 0x1C) = -1;
        GS(0x5C) = CS32(b, 0x24);
        SP_U32(0x8) = 0;
        SP_U32(0x10) = 0;
        SLIB_M_Free(GADDR(lbl_80222BA8), b);
        return -1;
    default:
        break;
    }
    return lbl_80222FB0.value;
}
#undef PAUSED_BY

/* modo 2 de fn_80014740: bloque de 0x2C B y la pausa del combate (o la de las misiones, con el bit 0x20000000 de
 * GameCfg+0x8) */
void css_init(void) {
    u8* b = (u8*)F_LoadMalloc(lbl_80222BA8, 0x2C);

    if (lbl_802261D8.flags8 & 0x20000000) {
        SP_U32(0x8) = GFNU(mission_menu_handler);
    } else {
        SP_U32(0x8) = GFNU(battle_menu_handler);
    }
    SP_U32(0x10) = GADDR(b);
    CS32(b, 0x1C) = 0;
}

/* RKO (29/10/26 17:15) — T5.78 (P4): dibujo de las opciones de las pausas de las misiones (fn_80046E18) y del modo
 * espectador (fn_8004578C), y la opción 3 de cada una (fn_80048BF0 abre la tarea menu_mission_display; fn_8004572C,
 * camera_task): sin C del port todavía (T5.80); solo se alcanzan con la pausa abierta */
/* RKO (04/11/26 18:43) — T5.80 (P1): ya tienen C del port, al final de la sección (tras debug_game_disp) */
s32 fn_80046E18(void* b, u32 id);
s32 fn_8004578C(void* b, u32 id);
s32 fn_80048BF0(void* b, void* pad);
s32 fn_8004572C(void* b, void* pad);

/* RKO (29/10/26 17:15) — T5.78 (P4): mission_menu_handler (0x80047034, 0x4E0 B), escrita desde el asm: la pausa de las
 * misiones (css_init la instala con el bit 0x20000000 de GameCfg+0x8; bloque de 0x2C B). Es la de battle_menu_handler
 * con 4 opciones (dibujo fn_80046E18: 1 continuar, 2 técnicas, 3 fn_80048BF0, 4 salir; «salir» confirmado con la
 * respuesta 0 en GameState+0x5C pasa al estado 2) y sin ninguno de sus ganchos C2: START pulsado (+0x28) abre la pausa
 * y el puerto que pausó es el último de 3…0 con START pulsado (o ~+0x38 si +0x38 < 0). El único cambio de SCON4 es el
 * argumento de fn_800CFFA4 al abrirla (+0xF8: li r3, 0 → li r3, -1, sin documentar; tools/cmpver.py: 1 palabra) */
s32 mission_menu_handler(void* blk, int x) {
    u8* b = (u8*)blk;
    u8* pad = DP(u8, (u32)x);
    s16 step;
    u32 t;

    switch (CS32(b, 0x1C)) {
    case 0: /* 0x80047090 */
        CS32(b, 0x24) = 0;
        fn_80013A10(b, GFNP(fn_80046E18), 4);
        CU8(b, 4) = 0xFF;
        CU8(b, 5) = 0;
        CU32(b, 0x10) = GADDR(b);
        CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
        break;
    case 1: /* 0x800470CC */
        step = lbl_80222FB0.step;
        if (step == 0) {
            if ((CU32(pad, 0x28) & 0x1000) || CS32(pad, 0x38) < 0) {
                sound_queue_add(0x300, 5, 0x7F00, 0, 0);
                call_HSD_PadRumbleRemoveAll();
                lbl_80222FB0.step = 0xF;
                lbl_80222FB0.lock = 0;
                CU8(b, 7) = 1;
                CU8(b, 2) = 0;
                /* SCON4: li r3, 0 → li r3, -1 en +0xF8 (sin documentar) */
                fn_800CFFA4(SCON4() ? -1 : 0);
                SP_S32(0x14) = fn_80014284(1);
                if (PADW(3, 0x28) & 0x1000) CS32(b, 0x28) = 3;
                if (PADW(2, 0x28) & 0x1000) CS32(b, 0x28) = 2;
                if (PADW(1, 0x28) & 0x1000) CS32(b, 0x28) = 1;
                if (PADW(0, 0x28) & 0x1000) CS32(b, 0x28) = 0;
                if (CS32(pad, 0x38) < 0) CS32(b, 0x28) = ~CS32(pad, 0x38); /* subfic r0, r0, -1 */
            }
            PAUSE_VALUE();
            break;
        }
        if (step > 0) { /* 0x800471FC */
            if (CS32(b, 0x28) >= 0) {
                CU32(pad, 0x28) = PADW(CS32(b, 0x28), 0x28);
                CU32(pad, 0x20) = PADW(CS32(b, 0x28), 0x20);
                CU32(pad, 0x24) = PADW(CS32(b, 0x28), 0x24);
            }
            lbl_80222FB0.lock = 0;
            if (CU8(b, 2) == 0xF9) {
                CU8(b, 2) = 0;
                if (CU8(b, 7) == 4 && GS(0x5C) == 0) {
                    fn_80099DAC(0x3C, 0x100, 0, 1, 7);
                    fn_800CFFA4(-1);
                    CS32(b, 0x20) = 0;
                    CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
                    break;
                }
            }
            if (CU8(b, 2) == 0xF8) break;
            fn_8001397C(b);
            t = CU32(pad, 0x28);
            if ((t & 0x200) || (t & 0x1000) || (CU8(b, 7) == 1 && (t & 0x100))) {
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                lbl_80222FB0.step = -10;
                lbl_80222FB0.lock = 0;
                lbl_80222FB0.value = 0xF;
                break;
            }
            if (CU8(b, 7) == 1) {
                PAUSE_VALUE();
                break;
            }
            if (!(t & 0x100)) break;
            CU8(b, 2) = 0xF8;
            switch (CU8(b, 7)) {
            case 2:
                if (CS32(b, 0x28) >= 0) {
                    sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                    menu_select_strings(b, pad, CS32(b, 0x28));
                }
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
                CU8(b, 2) = 0;
                break;
            }
            PAUSE_VALUE();
            break;
        }
        /* 0x8004742C: cerrándose */
        if (step < 0) lbl_80222FB0.step = step + 1;
        if (lbl_80222FB0.step == 0) {
            fn_800CFFA4(-1);
            fn_80014284(SP_S32(0x14));
        }
        lbl_80222FB0.value = 0xF;
        break;
    case 2: /* 0x80047470 */
        CS32(b, 0x20) = CS32(b, 0x20) + 1;
        if (CS32(b, 0x20) > 10) CS32(b, 0x1C) = 0xF0;
        break;
    case 0xF0: /* 0x80047494 */
        CS32(b, 0x1C) = 0xF1;
        fn_80087A28(0);
        /* fallthrough */
    case 0xF1: /* 0x800474A4 */
        CS32(b, 0x1C) = -1;
        GS(0x5C) = CS32(b, 0x24);
        SP_U32(0x8) = 0;
        SP_U32(0x10) = 0;
        SLIB_M_Free(GADDR(lbl_80222BA8), b);
        return -1;
    default:
        break;
    }
    return lbl_80222FB0.value;
}

/* RKO (29/10/26 17:15) — T5.78 (P4): fn_800459A4 (0x800459A4, 0x52C B), escrita desde el asm: la pausa del modo espectador
 * (Watch Mode de SCON4; watch_mode_css_init la instala; bloque de 0x2C B; igual en SG4JDA). La de mission_menu_handler
 * sin el cambio de SCON4 (fn_800CFFA4(0) al abrirla también en SG4JDA), con el dibujo fn_8004578C y la opción 3
 * fn_8004572C (camera_task). Al volver la respuesta (0xF9) con el cursor en 3 y GameState+0x5C != -1, la copia en
 * +0x14 del objeto +0x40 de la escena (GameCfg.sceneWork, +0x221C; si los dos existen) y le pone +0x48 = 0 */
s32 fn_800459A4(void* blk, int x) {
    u8* b = (u8*)blk;
    u8* pad = DP(u8, (u32)x);
    s16 step;
    u32 t;

    switch (CS32(b, 0x1C)) {
    case 0: /* 0x80045A00 */
        CS32(b, 0x24) = 0;
        fn_80013A10(b, GFNP(fn_8004578C), 4);
        CU8(b, 4) = 0xFF;
        CU8(b, 5) = 0;
        CU32(b, 0x10) = GADDR(b);
        CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
        break;
    case 1:
        step = lbl_80222FB0.step;
        if (step == 0) {
            if ((CU32(pad, 0x28) & 0x1000) || CS32(pad, 0x38) < 0) {
                sound_queue_add(0x300, 5, 0x7F00, 0, 0);
                call_HSD_PadRumbleRemoveAll();
                lbl_80222FB0.step = 0xF;
                lbl_80222FB0.lock = 0;
                CU8(b, 7) = 1;
                CU8(b, 2) = 0;
                fn_800CFFA4(0);
                SP_S32(0x14) = fn_80014284(1);
                if (PADW(3, 0x28) & 0x1000) CS32(b, 0x28) = 3;
                if (PADW(2, 0x28) & 0x1000) CS32(b, 0x28) = 2;
                if (PADW(1, 0x28) & 0x1000) CS32(b, 0x28) = 1;
                if (PADW(0, 0x28) & 0x1000) CS32(b, 0x28) = 0;
                if (CS32(pad, 0x38) < 0) CS32(b, 0x28) = ~CS32(pad, 0x38);
            }
            PAUSE_VALUE();
            break;
        }
        if (step > 0) {
            if (CS32(b, 0x28) >= 0) {
                CU32(pad, 0x28) = PADW(CS32(b, 0x28), 0x28);
                CU32(pad, 0x20) = PADW(CS32(b, 0x28), 0x20);
                CU32(pad, 0x24) = PADW(CS32(b, 0x28), 0x24);
            }
            lbl_80222FB0.lock = 0;
            if (CU8(b, 2) == 0xF9) { /* 0x80045BD4 */
                CU8(b, 2) = 0;
                if (CU8(b, 7) == 4) {
                    if (GS(0x5C) == 0) {
                        fn_80099DAC(0x3C, 0x100, 0, 1, 7);
                        fn_800CFFA4(-1);
                        CS32(b, 0x20) = 0;
                        CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
                        break;
                    }
                } else if (CU8(b, 7) == 3 && GS(0x5C) != -1) { /* 0x80045C30 */
                    u8* sw = DP(u8, lbl_802261D8.sceneWork);

                    if (sw != NULL && CU32(sw, 0x40) != 0) {
                        CS32(DP(u8, CU32(sw, 0x40)), 0x14) = GS(0x5C);
                        sw = DP(u8, lbl_802261D8.sceneWork); /* el asm relee GameCfg+0x221C y +0x40 */
                        CS32(DP(u8, CU32(sw, 0x40)), 0x48) = 0;
                    }
                }
            }
            if (CU8(b, 2) == 0xF8) break;
            fn_8001397C(b);
            t = CU32(pad, 0x28);
            if ((t & 0x200) || (t & 0x1000) || (CU8(b, 7) == 1 && (t & 0x100))) {
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                lbl_80222FB0.step = -10;
                lbl_80222FB0.lock = 0;
                lbl_80222FB0.value = 0xF;
                break;
            }
            if (CU8(b, 7) == 1) {
                PAUSE_VALUE();
                break;
            }
            if (!(t & 0x100)) break;
            CU8(b, 2) = 0xF8;
            switch (CU8(b, 7)) {
            case 2:
                if (CS32(b, 0x28) >= 0) {
                    sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                    menu_select_strings(b, pad, CS32(b, 0x28));
                }
                break;
            case 3:
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                fn_8004572C(b, pad);
                break;
            case 4:
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                menu_select_quit(b, pad);
                break;
            default:
                CU8(b, 2) = 0;
                break;
            }
            PAUSE_VALUE();
            break;
        }
        if (step < 0) lbl_80222FB0.step = step + 1;
        if (lbl_80222FB0.step == 0) {
            fn_800CFFA4(-1);
            fn_80014284(SP_S32(0x14));
        }
        lbl_80222FB0.value = 0xF;
        break;
    case 2:
        CS32(b, 0x20) = CS32(b, 0x20) + 1;
        if (CS32(b, 0x20) > 10) CS32(b, 0x1C) = 0xF0;
        break;
    case 0xF0:
        CS32(b, 0x1C) = 0xF1;
        fn_80087A28(0);
        /* fallthrough */
    case 0xF1:
        CS32(b, 0x1C) = -1;
        GS(0x5C) = CS32(b, 0x24);
        SP_U32(0x8) = 0;
        SP_U32(0x10) = 0;
        SLIB_M_Free(GADDR(lbl_80222BA8), b);
        return -1;
    default:
        break;
    }
    return lbl_80222FB0.value;
}

/* RKO (29/10/26 17:15) — T5.78 (P4): watch_mode_css_init (0x80045ED0, 0x50 B), escrita desde el asm: modo 4 de fn_80014740
 * (Watch Mode de SCON4): bloque de 0x2C B y la pausa fn_800459A4. El asm deja r3 = 0 al salir; fn_80014740 no lo lee */
void watch_mode_css_init(void) {
    u8* b = (u8*)F_LoadMalloc(lbl_80222BA8, 0x2C);

    SP_U32(0x10) = GADDR(b);
    SP_U32(0x8) = GFNU(fn_800459A4);
    CS32(b, 0x1C) = 0;
}
/* tarea de la confirmación de «salir» (0x14 B: +0 estado, +4 respuesta, +8 menú que la abrió, +0xC mando, +0x10 cursor):
 * 0 la prepara (el menú queda en 0xF8); 1 dibuja «終了» con «はい»/«いいえ», cambia con la cruceta o el stick (0xC0003 de
 * +0x20) y acepta con A (+4 = cursor) o cancela con B (+4 = 2); 0xF0/0xF1 avisa al menú (0xF9), deja la respuesta en
 * GameState+0x5C y se libera. «Sí» marca GameState+0xC74 |= 0x20 y fn_800878A8(0x400) */
s32 fn_8004B454(void* data, int msg) {
    u8* t = (u8*)data;
    u32 c;

    if (msg != 0) return 0;
    switch (CS32(t, 0)) {
    case 0: /* 0x8004B4BC */
        CS32(t, 4) = 0;
        CS16(t, 0x10) = 1;
        CS32(t, 0) = 1;
        if (CU32(t, 8) != 0) CU8(DP(u8, CU32(t, 8)), 2) = 0xF8;
        break;
    case 1: /* 0x8004B4E8 */
        menu_box(lbl_801FF118 + 0x918, 0x58, 0x3A);
        fn_800430AC(0x126, 0x60, 0x18, 0x18, 0xFFFFFFFFu, (char*)lbl_80278A68);
        c = 0xFFFFFFFFu;
        if (CS16(t, 0x10) == 0) c = 0xFF8020FFu;
        fn_800430AC(0x10E, 0x76, 0x18, 0x18, c, (char*)lbl_801FF118 + 0x179C);
        c = 0xFFFFFFFFu;
        if (CS16(t, 0x10) != 0) c = 0xFF8020FFu;
        fn_800430AC(0x172, 0x76, 0x18, 0x18, c, (char*)lbl_801FF118 + 0x17AC);
        if (CU32(DP(u8, CU32(t, 0xC)), 0x20) & 0xC0003) {
            sound_queue_add(0x300, 2, 0x7F00, 0, 0);
            CS16(t, 0x10) = CS16(t, 0x10) ^ 1;
        }
        if (CU32(DP(u8, CU32(t, 0xC)), 0x28) & 0x100) {
            CS32(t, 4) = CS16(t, 0x10);
            CS32(t, 0) = 0xF0;
        }
        if (CU32(DP(u8, CU32(t, 0xC)), 0x28) & 0x200) {
            CS32(t, 4) = 2;
            CS32(t, 0) = 0xF0;
        }
        break;
    case 0xF0: /* 0x8004B660 */
        if (CS32(t, 4) == 0) {
            lbl_8022342C.flagsC74 |= 0x20;
            fn_800878A8(0x400);
        }
        if (CS32(t, 4) == 0) {
            sound_queue_add(0x300, 1, 0x7F00, 0, 0);
        } else {
            sound_queue_add(0x300, 6, 0x7F00, 0, 0);
        }
        CS32(t, 0) = CS32(t, 0) + 1;
        /* fallthrough */
    case 0xF1: /* 0x8004B6D4 */
        CS32(t, 0) = -1;
        if (CU32(t, 8) != 0) CU8(DP(u8, CU32(t, 8)), 2) = 0xF9;
        lbl_8022342C.unk5C = CS32(t, 4);
        TskFree(t);
        break;
    default:
        break;
    }
    return 0;
}

/* abre la confirmación de «salir» (la de las misiones con el bit 0x20000000 de GameCfg+0x8) para el menú b y el mando pad */
s32 menu_select_quit(void* b, void* pad) {
    u8* t;

    if (lbl_802261D8.flags8 & 0x20000000) {
        t = (u8*)TskSetPrevMalloc(0xB, GFNP(mission_quit_task), 0x14);
    } else {
        t = (u8*)TskSetPrevMalloc(0xB, GFNP(fn_8004B454), 0x14);
    }
    CS32(t, 0) = 0;
    CU32(t, 0xC) = GADDR(pad);
    CU32(t, 0x8) = GADDR(b);
    return 0;
}
/* RKO (16/10/26 18:16) — T5.68: la pausa de depuración del entrenamiento (start_menu_debug) y sus submenús, desde el asm.
 * Con SCON4(), training_mode_css_init la instala como manejador de la pausa del entrenamiento 1 contra 1 («… Uses Fight
 * Debug Menu»); en GNT4 no la instala nadie más (código de depuración que quedó en el DOL). Bloque de 0x48 B (el de
 * training_mode_css_init): +0x1C estado, +0x20 resultado para GameState+0x5C, +0x24 puerto que pausó (-1 al crear) y el
 * selector de code_80013324.c en +0x0 (6 opciones: CONTINUE, SCREEN, GAME, MEMORY, TASK, GOBJ; dibujo fn_8004CA64). */
extern u8 lbl_802009F8[];            /* "  DEBUG PAUSE\n" */
extern u8 lbl_80200A08[];            /* "CONTINUE\n" */
extern const u8 lbl_80278BB0[8];     /* "SCREEN\n" */
extern const u8 lbl_80278BB8[6];     /* "GAME\n" */
extern const u8 lbl_80278BC0[8];     /* "MEMORY\n" */
extern const u8 lbl_80278BC8[6];     /* "TASK\n" */
extern const u8 lbl_80278BD0[6];     /* "GOBJ\n" */
extern u8 lbl_80208950[];            /* .data: +0x3C modos de vídeo, +0x60/+0x84/+0x90 sus nombres (punteros) */
extern u8 lbl_802231A8[];            /* ajustes de pantalla de depuración: +0x0 modo, +0x4 búfer, +0x8 gamma, +0x34, +0x38 */
extern u8 lbl_8024B1C0[];            /* estado de vídeo de HSD (+0x44 gamma) */
extern u8 lbl_80222E70[];            /* mando combinado del frame (+0x24 mantenidos, +0x28 pulsados) */
void GLIB_DPrintf(const char* fmt, ...);                               /* code_8000e000.c (stub) */
s32 update_dbg_display_index(s16* v, s32 lo, s32 hi, u32 flags);       /* code_80013324.c */
void fn_80013324(void* user, s32 v);                                   /* code_80013324.c: "Off"/"On" */
void HSD_VISetConfigure(void* rm);                                     /* video.c */
MBlock* HeapGetLastUnused(MHeap* h);                                   /* slib_memory.c */
void fn_80014894(void);
void fn_8006F4C4(int verbose);
void* fn_8006C448(int x);
void hsdDumpClassStat(int a, int b, int c);
void HSD_ObjDumpStat(void);
s32 fn_8004CA64(void* user, u32 id);
s32 fn_8004C58C(void* user, u32 id);
s32 debug_game_disp(void* user, u32 id);
s32 fn_8004C8AC(void* data, int msg);
s32 fn_8004C1C8(void* data, int msg);
s32 fn_8004CA18(void* b);
s32 fn_8004C380(void* b);

/* SCON4 «Training Mode Default Show Inputs: OFF» (gancho C2 en start_menu_debug+0x428, el epílogo común:
 * scon4_c2_training_mode_default_show_inputs_off_1): la palabra de flags de la escena (GameCfg.sceneWork → +0x0) pasa a
 * valer r0 | 0x800000 (0x800000 = sin el visor de entradas), con el r0 que deja cada camino del asm: el gancho no la lee
 * antes y pisa los demás bits. Cada `return` de start_menu_debug lleva ese r0 (SMD_R0). */
#define SMD_RET(v, r0) do { if (SCON4()) SCENE_FLAGS = (u32)(r0) | 0x00800000u; return (v); } while (0)
/* r0 del prólogo (mflr) = vuelta del bctrl de fn_80014488, el único que llama al manejador de la pausa */
#define SMD_LR 0x8001453Cu

/* r0 con el que vuelve SLIB_M_Free (hoja de slib_memory.c) al liberar b: el used (+0xC) del bloque siguiente (h+0x0,
 * leído antes de liberar) si no es 0; si no, el tamaño (+0x8) del bloque que se queda con él (el anterior, h+0x4, si
 * estaba libre; si no, el propio h). Solo lo usa el gancho de SCON4 */
static u32 smd_free(u8* b) {
    u32 h = GADDR(b) - 0x20;
    u32 nx;
    u32 pv;
    u32 into;
    u32 used;

    if (!SCON4()) {
        SLIB_M_Free(GADDR(lbl_80222BA8), b);
        return 0;
    }
    nx = DP(gu32, h)->v;
    SLIB_M_Free(GADDR(lbl_80222BA8), b);
    pv = DP(gu32, h + 0x4)->v;
    into = DP(gu32, pv + 0xC)->v == 0 ? pv : h;
    used = DP(gu32, nx + 0xC)->v;
    return used != 0 ? used : DP(gu32, into + 0x8)->v;
}

/* manejador de la pausa de depuración (fn_80014488 lo llama cada frame con el mando combinado): 0 crea el selector; 1
 * abre la pausa con START (paso 0xF; puerto que pausó en +0x24) y, en pausa, START + Z mantenido sale (0xF0), START sobre
 * CONTINUE la cierra (paso -4) y START sobre las demás abre su submenú (2 SCREEN, 3 GAME) o vuelca memoria, tareas o
 * GObj (4-6); 0xF0/0xF1 libera el bloque y quita el manejador. Devuelve el valor de la pausa del frame (-1 al acabar) */
s32 start_menu_debug(void* blk, int x) {
    u8* b = (u8*)blk;
    u8* pad = DP(u8, (u32)x);
    s16 step;
    u32 start;
    u32 r0;

    switch (CS32(b, 0x1C)) {
    case 0: /* 0x8004CBBC */
        CS32(b, 0x20) = 0;
        CS32(b, 0x24) = -1;
        fn_80013A10(b, GFNP(fn_8004CA64), 6);
        CU8(b, 5) = 1;
        CU32(b, 0x10) = GADDR(b);
        CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
        SMD_RET(lbl_80222FB0.value, CS32(b, 0x1C));
    case 1: /* 0x8004CBF8 */
        step = lbl_80222FB0.step;
        if (step == 0) {
            if (CU32(pad, 0x28) & 0x1000) {
                sound_queue_add(0x300, 5, 0x7F00, 0, 0);
                lbl_80222FB0.step = 0xF;
                lbl_80222FB0.lock = 0;
                CU8(b, 7) = 1;
                CU8(b, 2) = 0;
                if (PADW(3, 0x28) & 0x1000) CS32(b, 0x24) = 3;
                if (PADW(2, 0x28) & 0x1000) CS32(b, 0x24) = 2;
                if (PADW(1, 0x28) & 0x1000) CS32(b, 0x24) = 1;
                if (PADW(0, 0x28) & 0x1000) CS32(b, 0x24) = 0;
                if (CS32(pad, 0x38) < 0) CS32(b, 0x24) = ~CS32(pad, 0x38);
            }
            PAUSE_VALUE();
            SMD_RET(lbl_80222FB0.value, (s32)lbl_80222FB0.step ^ (s32)lbl_80222FB0.lock);
        }
        if (step > 0) {
            /* en pausa: el menú lo maneja solo el puerto que pausó */
            if (CS32(b, 0x24) >= 0) {
                CU32(pad, 0x28) = PADW(CS32(b, 0x24), 0x28);
                CU32(pad, 0x20) = PADW(CS32(b, 0x24), 0x20);
                CU32(pad, 0x24) = PADW(CS32(b, 0x24), 0x24);
            }
            lbl_80222FB0.lock = 0;
            if (CU8(b, 2) == 0xF8) SMD_RET(lbl_80222FB0.value, 0xF8);
            if (!(CU32(pad, 0x24) & 0x60)) fn_8001397C(b);
            start = CU32(pad, 0x28) & 0x1000;
            if (start && (CU32(pad, 0x24) & 0x10)) {
                /* START con Z mantenido: salir */
                sound_queue_add(0x300, 6, 0x7F00, 0, 0);
                CS32(b, 0x1C) = 0xF0;
                SMD_RET(lbl_80222FB0.value, 0xF0);
            }
            if (CU8(b, 7) == 1) {
                if (start) {
                    /* CONTINUE: cerrar en 4 frames */
                    sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                    lbl_80222FB0.step = -4;
                    lbl_80222FB0.lock = 0;
                    lbl_80222FB0.value = 0xF;
                    SMD_RET(lbl_80222FB0.value, 0xF);
                }
                if (CU32(pad, 0x20) & 0x10) lbl_80222FB0.lock = 0xF;
                PAUSE_VALUE();
                SMD_RET(lbl_80222FB0.value, (s32)lbl_80222FB0.step ^ (s32)lbl_80222FB0.lock);
            }
            if (!start) SMD_RET(lbl_80222FB0.value, CU8(b, 7));
            sound_queue_add(0x300, 1, 0x7F00, 0, 0);
            CU8(b, 2) = 0xF8;
            switch (CU8(b, 7)) {
            case 2: /* SCREEN */
                fn_8004CA18(b);
                break;
            case 3: /* GAME */
                fn_8004C380(b);
                break;
            case 4: /* MEMORY */
                HeapGetLastUnused((MHeap*)(void*)lbl_80222BA8);
                CU8(b, 2) = 0;
                break;
            case 5: /* TASK */
                fn_80014894();
                fn_8006F4C4(0);
                fn_8006C448(1);
                CU8(b, 2) = 0;
                break;
            case 6: /* GOBJ */
                hsdDumpClassStat(0, 1, 1);
                HSD_ObjDumpStat();
                CU8(b, 2) = 0;
                break;
            default:
                CU8(b, 2) = 0;
                break;
            }
            PAUSE_VALUE();
            SMD_RET(lbl_80222FB0.value, (s32)lbl_80222FB0.step ^ (s32)lbl_80222FB0.lock);
        }
        /* cerrando: el paso negativo vuelve a 0 */
        lbl_80222FB0.step = step + 1;
        lbl_80222FB0.value = 0xF;
        SMD_RET(lbl_80222FB0.value, 0xF);
    case 0xF0: /* 0x8004CF34 */
        CS32(b, 0x1C) = 0xF1;
        /* fallthrough */
    case 0xF1: /* 0x8004CF3C: fin: resultado, pausa sin manejador y bloque liberado */
        CS32(b, 0x1C) = -1;
        GS(0x5C) = CS32(b, 0x20);
        SP_U32(0x8) = 0;
        SP_U32(0x10) = 0;
        r0 = smd_free(b);
        SMD_RET(-1, r0);
    default:
        SMD_RET(lbl_80222FB0.value, SMD_LR);
    }
}

/* dibujo de la pausa de depuración (fn_8001397C: 0x100 título, 0x101-0x106 opciones, 0x1FF fin; 1-6 existen; las
 * demás, 1) */
s32 fn_8004CA64(void* user, u32 idw) {
    (void)user;
    switch (idw & 0xFFFF) {
    case 0x100: GLIB_DPrintf((const char*)lbl_802009F8); return 0;
    case 0x101: GLIB_DPrintf((const char*)lbl_80200A08); return 0;
    case 0x102: GLIB_DPrintf((const char*)lbl_80278BB0); return 0;
    case 0x103: GLIB_DPrintf((const char*)lbl_80278BB8); return 0;
    case 0x104: GLIB_DPrintf((const char*)lbl_80278BC0); return 0;
    case 0x105: GLIB_DPrintf((const char*)lbl_80278BC8); return 0;
    case 0x106: GLIB_DPrintf((const char*)lbl_80278BD0); return 0;
    case 1: case 2: case 3: case 4: case 5: case 6:
    case 0x1FF:
        return 0;
    default:
        return 1;
    }
}

/* tareas de los submenús (0x30 y 0x40 B, prioridad 0xB, al principio): +0xC menú que las abrió (su +0x2 vuelve a 0 al
 * cerrar), +0x1C estado, +0x20 resultado */
s32 fn_8004CA18(void* b) {
    u8* t = (u8*)TskSetNextMalloc(0xB, GFNP(fn_8004C8AC), 0x30);

    CS32(t, 0x1C) = 0;
    CU32(t, 0xC) = GADDR(b);
    return 0;
}

s32 fn_8004C380(void* b) {
    u8* t = (u8*)TskSetNextMalloc(0xB, GFNP(fn_8004C1C8), 0x40);

    CS32(t, 0x1C) = 0;
    CU32(t, 0xC) = GADDR(b);
    return 0;
}

/* cierre común de los dos submenús (0xF0/0xF1): resultado en GameState+0x5C, GameState+0x54 + 1, el menú que lo abrió
 * vuelve a 0 (+0x2) y la tarea se libera */
static void smd_sub_end(u8* t) {
    s32 n;

    CS32(t, 0x1C) = -1;
    n = GS(0x54);
    GS(0x5C) = CS32(t, 0x20);
    GS(0x54) = n + 1;
    if (CU32(t, 0xC) != 0) CU8(DP(u8, CU32(t, 0xC)), 2) = 0;
    TskFree(t);
}

/* paso 1 común: START (mando combinado) cierra con resultado 0; el selector se mueve y dibuja */
static void smd_sub_step(u8* t) {
    if (CU32(lbl_80222E70, 0x28) & 0x1000) {
        sound_queue_add(0x300, 1, 0x7F00, 0, 0);
        CS32(t, 0x1C) = 0xF0;
        CS32(t, 0x20) = 0;
    }
    fn_8001397C(t);
}

/* SCREEN: modo de vídeo (0-8), búfer (0-2), gamma (0-2), Z LIST, Z SORT (0-1) y SNAPSHOT (0-0xFF), con copia en
 * lbl_802231A8 */
s32 fn_8004C8AC(void* data, int msg) {
    u8* t = (u8*)data;

    if (msg != 0) return 0;
    switch (CS32(t, 0x1C)) {
    case 0: /* 0x8004C904 */
        CS32(t, 0x20) = 0;
        fn_80013A10(t, GFNP(fn_8004C58C), 6);
        CU8(t, 5) = 1;
        CU32(t, 0x10) = GADDR(t);
        CS16(t, 0x24) = (s16)CU32(lbl_802231A8, 0x0);
        CS16(t, 0x26) = (s16)CU32(lbl_802231A8, 0x4);
        CS16(t, 0x28) = (s16)CU32(lbl_802231A8, 0x8);
        CS16(t, 0x2C) = (s16)CU32(lbl_802231A8, 0x34);
        CS16(t, 0x2E) = (s16)CU32(lbl_802231A8, 0x38);
        CS16(t, 0x2A) = 0;
        CS32(t, 0x1C) = CS32(t, 0x1C) + 1;
        break;
    case 1: /* 0x8004C970 */
        smd_sub_step(t);
        break;
    case 0xF0: /* 0x8004C9B8 */
        CS32(t, 0x1C) = 0xF1;
        /* fallthrough */
    case 0xF1: /* 0x8004C9C0 */
        smd_sub_end(t);
        break;
    default:
        break;
    }
    return 0;
}

/* GAME: 0xE opciones (dibujo debug_game_disp) con valores de MenuCursor (+0x2E, +0x30 y bits de +0x4) */
s32 fn_8004C1C8(void* data, int msg) {
    u8* t = (u8*)data;
    u8* mc = (u8*)&lbl_802233A8;

    if (msg != 0) return 0;
    switch (CS32(t, 0x1C)) {
    case 0: /* 0x8004C220 */
        CS32(t, 0x20) = 0;
        fn_80013A10(t, GFNP(debug_game_disp), 0xE);
        CU8(t, 5) = 1;
        CU32(t, 0x10) = GADDR(t);
        CS16(t, 0x24) = CS16(mc, 0x2E);
        CS16(t, 0x26) = CS16(mc, 0x30);
        CS16(t, 0x28) = (s16)((CU32(mc, 0x4) >> 2) & 1);
        CS16(t, 0x2A) = (s16)((CU32(mc, 0x4) >> 3) & 1);
        CS16(t, 0x2C) = (s16)((CU32(mc, 0x4) >> 4) & 1);
        CS16(t, 0x2E) = (s16)((CU32(mc, 0x4) >> 5) & 1);
        CS16(t, 0x30) = (s16)((CU32(mc, 0x4) >> 7) & 1);
        CS16(t, 0x32) = (s16)((CU32(mc, 0x4) >> 6) & 1);
        CS16(t, 0x34) = (s16)((CU32(mc, 0x4) >> 8) & 1);
        CS16(t, 0x36) = (s16)(((CU32(mc, 0x4) >> 9) & 1) ^ 1);
        CS16(t, 0x38) = 0;
        CS32(t, 0x1C) = CS32(t, 0x1C) + 1;
        break;
    case 1: /* 0x8004C2D8 */
        smd_sub_step(t);
        break;
    case 0xF0: /* 0x8004C320 */
        CS32(t, 0x1C) = 0xF1;
        /* fallthrough */
    case 0xF1: /* 0x8004C328 */
        smd_sub_end(t);
        break;
    default:
        break;
    }
    return 0;
}

/* dibujo y ajuste de SCREEN (user = la tarea): con un id 1-6 mueve su valor (salvo con la cruceta mantenida en el mando
 * combinado, +0x24 & 0xF) y lo copia a su sitio; con 0x101-0x106 lo escribe. Devuelve 1 si la opción no existe */
#define SMD_NAME(o, i) DP(gu32, GADDR(lbl_80208950) + (o) + ((u32)(s32)(i) << 2))->v
s32 fn_8004C58C(void* user, u32 idw) {
    u8* t = (u8*)user;
    const char* base = (const char*)lbl_801FF118;
    s32 v;

    switch (idw & 0xFFFF) {
    case 0x100: /* "  SCREEN MENU\n" */
        GLIB_DPrintf(base + 0x1878);
        return 0;
    case 1:
        if (CU32(lbl_80222E70, 0x24) & 0xF) return 0;
        if (update_dbg_display_index((s16*)(void*)(t + 0x24), 0, 8, 1) == 0) return 0;
        v = CS16(t, 0x24);
        CS32(lbl_802231A8, 0x0) = v;
        HSD_VISetConfigure(DP(void, SMD_NAME(0x3C, v)));
        return 0;
    case 0x101: /* "RESOLUTION %s\n" */
        GLIB_DPrintf(base + 0x1888, DP(char, SMD_NAME(0x60, CS16(t, 0x24))));
        return 0;
    case 2:
        if (CU32(lbl_80222E70, 0x24) & 0xF) return 0;
        if (update_dbg_display_index((s16*)(void*)(t + 0x26), 0, 2, 1) == 0) return 0;
        CS32(lbl_802231A8, 0x4) = CS16(t, 0x26);
        return 0;
    case 0x102: /* "BUFFER     %s\n" */
        GLIB_DPrintf(base + 0x1898, DP(char, SMD_NAME(0x84, CS16(t, 0x26))));
        return 0;
    case 3:
        if (CU32(lbl_80222E70, 0x24) & 0xF) return 0;
        if (update_dbg_display_index((s16*)(void*)(t + 0x28), 0, 2, 1) == 0) return 0;
        v = CS16(t, 0x28);
        CS32(lbl_802231A8, 0x8) = v;
        CS32(lbl_8024B1C0, 0x44) = v;
        return 0;
    case 0x103: /* "GAMMA      %s\n" */
        GLIB_DPrintf(base + 0x18A8, DP(char, SMD_NAME(0x90, CS16(t, 0x28))));
        return 0;
    case 4:
        if (CU32(lbl_80222E70, 0x24) & 0xF) return 0;
        if (update_dbg_display_index((s16*)(void*)(t + 0x2C), 0, 1, 1) == 0) return 0;
        CS32(lbl_802231A8, 0x34) = CS16(t, 0x2C);
        return 0;
    case 0x104: /* "Z LIST     " + Off/On */
        GLIB_DPrintf(base + 0x18B8);
        fn_80013324(t, CS16(t, 0x2C));
        return 0;
    case 5:
        if (CU32(lbl_80222E70, 0x24) & 0xF) return 0;
        if (update_dbg_display_index((s16*)(void*)(t + 0x2E), 0, 1, 1) == 0) return 0;
        CS32(lbl_802231A8, 0x38) = CS16(t, 0x2E);
        return 0;
    case 0x105: /* "Z SORT     " + Off/On */
        GLIB_DPrintf(base + 0x18C4);
        fn_80013324(t, CS16(t, 0x2E));
        return 0;
    case 6:
        if (CU32(lbl_80222E70, 0x24) & 0xF) return 0;
        update_dbg_display_index((s16*)(void*)(t + 0x2A), 0, 0xFF, 1);
        return 0;
    case 0x106: /* "SNAPSHOT   %d\n" */
        GLIB_DPrintf(base + 0x18D0, (s32)CS16(t, 0x2A));
        return 0;
    case 0x1FF:
        return 0;
    default:
        return 1;
    }
}
#undef SMD_NAME
#undef SMD_RET
#undef SMD_LR
/* RKO (16/10/26 18:28) — T5.68: el «技表» (lista de técnicas) de las pausas, desde el asm: menu_select_strings crea la
 * tarea menu_select_strings_task (0x20 B, prioridad 0xB, al final): +0x0 estado, +0x4 resultado (GameState+0x5C), +0x8
 * menú que la abrió (su +0x2: 0xF8 mientras está abierta, 0xF9 al cerrar), +0xC mando, +0x10 línea elegida, +0x14 la de
 * antes, +0x18 paso del desplazamiento (0-5) y +0x1C hueco del personaje (GameCfg.chr). La lista es la del personaje
 * (chr+0x8B8; chr+0x8BC con el bit 2 de chr+0x854 en los personajes 1, 3, 8 y 0x22, que guardan aparte la línea en
 * chr+0x8C4): número de líneas y, por línea, nombre y órdenes (cadenas alineadas a 4), hasta una palabra 0xFFFFFFFF. */
extern const u8 lbl_80278A84[8];     /* «タメ中» */
void set_text_properties(s32 x);
void set_text_p(const char* s);                                     /* code_8007f7e0.c (stub) */
void fn_80082EDC(s32 x);
void fn_80082364(u16 tex, s16 x, s16 y, s32 rot, u32 rgba, s16 w, s16 h, u32 uv);
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1);
void print_text_to_screen(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);
s32 menu_select_strings_task(void* data, int msg);

/* personaje del hueco t+0x1C (dirección en u32, como el asm) */
#define MSS_CHR(t) DP(u8, DP(gu32, GADDR(&lbl_802261D8) + 0x2220u + ((u32)CS32(t, 0x1C) << 2))->v)

/* personajes con dos listas (la segunda con el bit 2 de chr+0x854) */
static int mss_alt(u8* c) {
    s32 k = CS32(c, 0x1C);

    return (k == 1 || k == 3 || k == 8 || k == 0x22) && (CU32(c, 0x854) & 2);
}

/* salta una cadena alineada a 4 (hasta la palabra con algún byte 0) */
static u32 mss_skip(u32 l) {
    for (;;) {
        u32 w = DP(gu32, l)->v;

        if (!(w & 0xFF000000u) || !(w & 0xFF0000u) || !(w & 0xFF00u) || !(w & 0xFFu)) break;
        l += 4;
    }
    return l + 4;
}

/* órdenes de una línea: botones (A, B, X, Y, Z, R, L: icono de la textura 0xD con su uv), flechas (2, 4, 6, 8: icono 0x707
 * girado), textos (D, J, S, T, K, G, H, I) y espacios (' ', '0') */
static void mss_cmds(u32 p, s32 y) {
    const char* base = (const char*)lbl_801FF118;
    s32 x = 0;
    u8 ch;

#define MSS_ICON(rot, uv) fn_80082364(0xD, (s16)(x + 0x77), (s16)((u32)y + 0x28), (rot), 0xFFFFFFFFu, 0x1C, 0x1C, (uv)); x += 0x22
#define MSS_TEXT(s, adv) print_text_to_screen(x + 0x6F, (s32)((u32)y + 0x1B), 0xF, 0x18, 0xFFFFFFFFu, (char*)(s)); x += (adv)
    for (; (ch = *DP(u8, p)) != 0; p++) {
        switch (ch) {
        case ' ': x += 0x22; break;
        case '0': x += 0x20; break;
        case 'A': MSS_ICON(0, 0); break;
        case 'B': MSS_ICON(0, 0x101); break;
        case 'X': MSS_ICON(0, 0x303); break;
        case 'Y': MSS_ICON(0, 0x404); break;
        case 'Z': MSS_ICON(0, 0x10000); break;
        case 'R': MSS_ICON(0, 0x505); break;
        case 'L': MSS_ICON(0, 0x606); break;
        case '2': MSS_ICON(0x8000, 0x707); break;
        case '4': MSS_ICON(0xC000, 0x707); break;
        case '6': MSS_ICON(0x4000, 0x707); break;
        case '8': MSS_ICON(0, 0x707); break;
        case 'D': MSS_TEXT(base + 0x99C, 0x5A); break;   /* ダッシュ中 */
        case 'J': MSS_TEXT(base + 0x9A8, 0x5A); break;   /* ジャンプ中 */
        case 'S': MSS_TEXT(base + 0x9B4, 0x69); break;   /* 知のかまえへ */
        case 'T': MSS_TEXT(base + 0x9C4, 0x69); break;   /* 知のかまえ中 */
        case 'K': MSS_TEXT(base + 0x9D4, 0x9B); break;   /* 連弾１〜連弾９へ */
        case 'G': MSS_TEXT(base + 0x9E8, 0x69); break;   /* 特殊かまえへ */
        case 'H': MSS_TEXT(base + 0x9F8, 0x69); break;   /* 特殊かまえ中 */
        case 'I': MSS_TEXT(lbl_80278A84, 0x3C); break;   /* タメ中 */
        default: break;
        }
    }
#undef MSS_ICON
#undef MSS_TEXT
}

/* 0 lee la línea guardada del personaje; 1 dibuja la lista (fondo, recorte, líneas visibles entre y = 0x6C y 0x18C con
 * desplazamiento suave en 5 pasos), la mueve con la cruceta o el stick (pulsados: 0x10008 sube, 0x20004 baja) y cierra
 * con A o B; 0xF0 guarda la línea en el personaje y avisa; 0xF1 libera */
s32 menu_select_strings_task(void* data, int msg) {
    u8* t = (u8*)data;
    u8* c;

    if (msg != 0) return 0;
    switch (CS32(t, 0x0)) {
    case 0: /* 0x80047C94 */
        CS32(t, 0x4) = 0;
        CS32(t, 0x0) = 1;
        c = MSS_CHR(t);
        if (mss_alt(c)) {
            CU32(t, 0x10) = CU32(c, 0x8C4);
            CU32(t, 0x14) = CU32(MSS_CHR(t), 0x8C4);
        } else {
            CU32(t, 0x10) = CU32(c, 0x8C0);
            CU32(t, 0x14) = CU32(MSS_CHR(t), 0x8C0);
        }
        if (CU32(t, 0x8) != 0) CU8(DP(u8, CU32(t, 0x8)), 2) = 0xF8;
        break;
    case 1: { /* 0x80047D7C */
        char buf[0x58];
        gf32 size[2];
        u8* pad;
        u32 l;
        u32 bt;
        s32 n;
        s32 y0;
        s32 y1;
        s32 y;
        s32 y2;

        msl_sprintf(buf, (const char*)lbl_801FF118 + 0x960);
        (void)strlen(buf); /* el asm la llama y no usa el resultado */
        fn_80080A58((const u8*)buf, 0x12, 0x12, 0, 0, (void*)size);
        fn_80082674(0, 0, 0, 0x9E, 0x280, 0x1E0, 0);
        fn_800828E8(0x64, 0x21C, 0x8C, 0x16C);
        c = MSS_CHR(t);
        l = mss_alt(c) ? CU32(c, 0x8BC) : CU32(c, 0x8B8);
        pad = DP(u8, CU32(t, 0xC));
        n = DP(gs32, l)->v;
        l += 4;
        bt = CU32(pad, 0x20);
        if (bt & 0x10008) {
            CS32(t, 0x14) = CS32(t, 0x10);
            CS32(t, 0x10) = CS32(t, 0x10) - 1;
            CS32(t, 0x18) = 0;
            if (CS32(t, 0x10) < 0) {
                CS32(t, 0x10) = 0;
            } else {
                sound_queue_add(0x300, 2, 0x7F00, 0, 0);
            }
        } else if (bt & 0x20004) {
            CS32(t, 0x14) = CS32(t, 0x10);
            CS32(t, 0x10) = CS32(t, 0x10) + 1;
            CS32(t, 0x18) = 0;
            if (CS32(t, 0x10) == (s32)((u32)n - 3)) {
                CS32(t, 0x10) = (s32)((u32)n - 4);
            } else {
                sound_queue_add(0x300, 2, 0x7F00, 0, 0);
            }
        }
        /* y de la primera línea: de la de antes a la nueva en 5 pasos (división entera con signo) */
        y0 = (s32)(0x8Cu - (u32)CS32(t, 0x14) * 0x38u);
        y1 = (s32)(0x8Cu - (u32)CS32(t, 0x10) * 0x38u);
        if (CS32(t, 0x18) < 5) CS32(t, 0x18) = CS32(t, 0x18) + 1;
        y = (s32)((u32)y0 + (u32)((s32)((u32)CS32(t, 0x18) * ((u32)y1 - (u32)y0)) / 5));
        while (DP(gu32, l)->v != 0xFFFFFFFFu) {
            if (y > 0x6C && y < 0x18C) {
                fn_80082674(0, 0x64, (s16)y, 0xFFFFFF80u, 0x1B8, 0x18, 0);
                fn_80082674(0, 0x66, (s16)((u32)y + 2), 0x80, 0x1B4, 0x14, 0);
                set_text_properties(0x10);
                set_text_size(0x16, 0x16);
                set_text_color(0xFFFFFFFFu);
                set_text_position(0x69, (s16)y);
                set_text_p(DP(const char, l));
                fn_80082EDC(-0x11);
            }
            l = mss_skip(l);
            y2 = (s32)((u32)y + 0x18);
            if (y2 > 0x6C && y2 < 0x18C) {
                fn_80082674(0, 0x64, (s16)y2, 0xFFFFFF80u, 0x1B8, 0x20, 0);
                fn_80082674(0, 0x66, (s16)((u32)y + 0x1A), 0xFF80, 0x1B4, 0x1C, 0);
                mss_cmds(l, y);
            }
            l = mss_skip(l);
            y = (s32)((u32)y + 0x38);
        }
        fn_800828E8(0, 0x280, 0, 0x1E0);
        if (CU32(DP(u8, CU32(t, 0xC)), 0x28) & 0x300) {
            CS32(t, 0x4) = 0;
            CS32(t, 0x0) = 0xF0;
        }
        break;
    }
    case 0xF0: /* 0x800484F8: la línea vuelve al personaje */
        c = MSS_CHR(t);
        if (CS32(c, 0x1C) == 1 || CS32(c, 0x1C) == 3 || CS32(c, 0x1C) == 8 || CS32(c, 0x1C) == 0x22) {
            if (CU32(c, 0x854) & 2) {
                CU32(c, 0x8C0) = 0;
                CU32(MSS_CHR(t), 0x8C4) = CU32(t, 0x10);
            } else {
                CU32(c, 0x8C0) = CU32(t, 0x10);
                CU32(MSS_CHR(t), 0x8C4) = 0;
            }
        } else {
            CU32(c, 0x8C0) = CU32(t, 0x10);
        }
        sound_queue_add(0x300, 6, 0x7F00, 0, 0);
        CS32(t, 0x0) = CS32(t, 0x0) + 1;
        /* fallthrough */
    case 0xF1: /* 0x800485C8 */
        CS32(t, 0x0) = -1;
        if (CU32(t, 0x8) != 0) CU8(DP(u8, CU32(t, 0x8)), 2) = 0xF9;
        GS(0x5C) = CS32(t, 0x4);
        TskFree(t);
        break;
    default:
        break;
    }
    return 0;
}

/* abre el 技表 del puerto port para el menú b y el mando pad (con el bit 0x40000000 de GameCfg+0x8, el hueco sale de la
 * ficha del puerto: GameCfg + port·0x2BC + 0x208 → +0x4) */
s32 menu_select_strings(void* b, void* pad, s32 port) {
    u8* t = (u8*)TskSetPrevMalloc(0xB, GFNP(menu_select_strings_task), 0x20);

    CS32(t, 0x0) = 0;
    CS32(t, 0x10) = 0;
    CS32(t, 0x14) = 0;
    CS32(t, 0x18) = 0;
    CU32(t, 0xC) = GADDR(pad);
    CU32(t, 0x8) = GADDR(b);
    if (lbl_802261D8.flags8 & 0x40000000) {
        CU32(t, 0x1C) = DP(gu32, DP(gu32, GADDR(&lbl_802261D8) + (u32)port * 0x2BCu + 0x208u)->v + 4)->v;
    } else {
        CS32(t, 0x1C) = port;
    }
    return 0;
}
#undef MSS_CHR
/* RKO (16/10/26 19:01) — T5.68: el submenú GAME de la pausa de depuración (debug_game_disp, el dibujo de fn_8004C1C8), desde
 * el asm. user = la tarea (0x40 B): +0x38 jugador (0-0xB) cuyos ajustes de MenuCursor (+0x14/+0x24/+0x1C + 2·jugador,
 * con el 3 para los jugadores fuera de 0-3) se cargan en +0x3A DISP (0-3), +0x3C MESS (0-0x10) y +0x3E TOUCH (0-7) al
 * empezar cada llamada (fn_8004C4AC) y se guardan al cambiarlos (fn_8004C3CC); +0x24 STAGE (MenuCursor+0x2E) y +0x26
 * su TOUCH (+0x30); +0x28…+0x36 interruptores de los bits de MenuCursor+0x4 (GAUGE 4, EFFECT 8, MOJI 0x10, SHADOW
 * 0x20, LIGHT 0x80 con fn_8006BA90/fn_8006B9D4, CPU 0x40, FOG 0x100 y HIRA 0x200 al revés). Las opciones 1-6 no se
 * mueven con la cruceta mantenida en el mando combinado (+0x24 & 0xF); las demás, sí. */
extern const u8 lbl_80278A98[8];     /* "OFF\n" */
extern const u8 lbl_80278AA0[8];     /* "MODEL\n" */
extern const u8 lbl_80278AA8[8];     /* "PIVOT\n" */
extern const u8 lbl_80278AB0[];       /* "-----\n", y en adelante de 8 en 8 hasta lbl_80278B30 (MESS 0-0x10) */
extern const u8 lbl_80278B38[];       /* "(---)\n", y de 8 en 8 hasta lbl_80278B70 (TOUCH 0-7) */
extern const u8 lbl_80278B78[];       /* "(--R)\n", y de 8 en 8 hasta lbl_80278BA8 (TOUCH del escenario 1-7) */
/* RKO (16/10/26 20:18) — T5.68 (rev-scon4): como su definición en model1.c (s32, sin argumentos; protoxtu: BAJA NARGS).
 * El asm les pasa li r3, 0, pero ninguna de las dos lee r3. */
s32 fn_8006BA90(void);
s32 fn_8006B9D4(void);
void fn_8004C3CC(void* t);
void fn_8004C4AC(void* t);

/* ajustes del jugador +0x38 (0-3; otro valor = 3): MenuCursor +0x14/+0x24/+0x1C + 2·i */
static u32 dgd_slot(u8* t) {
    s32 i = CS16(t, 0x38);

    return (i >= 0 && i < 4) ? (u32)i * 2 : 6;
}

void fn_8004C3CC(void* user) {
    u8* t = (u8*)user;
    u8* mc = (u8*)&lbl_802233A8;
    u32 o = dgd_slot(t);

    CS16(mc, 0x14 + o) = CS16(t, 0x3A);
    CS16(mc, 0x24 + o) = CS16(t, 0x3C);
    CS16(mc, 0x1C + o) = CS16(t, 0x3E);
}

void fn_8004C4AC(void* user) {
    u8* t = (u8*)user;
    u8* mc = (u8*)&lbl_802233A8;
    u32 o = dgd_slot(t);

    CS16(t, 0x3A) = CS16(mc, 0x14 + o);
    CS16(t, 0x3C) = CS16(mc, 0x24 + o);
    CS16(t, 0x3E) = CS16(mc, 0x1C + o);
}

/* DISP/STAGE: 0 OFF, 1 MODEL, 2 PIVOT, 3 MODEL&PIVOT */
static void dgd_disp(const char* base, s32 v) {
    switch (v) {
    case 0: GLIB_DPrintf((const char*)lbl_80278A98); break;
    case 1: GLIB_DPrintf((const char*)lbl_80278AA0); break;
    case 2: GLIB_DPrintf((const char*)lbl_80278AA8); break;
    case 3: GLIB_DPrintf(base + 0x17E4); break;
    default: break;
    }
}

/* interruptor de un bit de MenuCursor+0x4 (inv: el bit se pone con el valor 0) */
static void dgd_bit(u8* t, u32 off, u32 bit, int inv) {
    u8* mc = (u8*)&lbl_802233A8;

    if (update_dbg_display_index((s16*)(void*)(t + off), 0, 1, 1) == 0) return;
    if ((CS16(t, off) != 0) != (inv != 0)) {
        CU32(mc, 0x4) = CU32(mc, 0x4) | bit;
    } else {
        CU32(mc, 0x4) = CU32(mc, 0x4) & ~bit;
    }
}

/* nombre de la opción id - 0x100 de 7 en adelante + "Off"/"On" del valor +off */
static void dgd_switch(u8* t, const char* name, u32 off) {
    GLIB_DPrintf(name);
    fn_80013324(t, CS16(t, off));
}

#define DGD_PAD_HELD() (CU32(lbl_80222E70, 0x24) & 0xF)
s32 debug_game_disp(void* user, u32 idw) {
    u8* t = (u8*)user;
    u8* mc = (u8*)&lbl_802233A8;
    const char* base = (const char*)lbl_801FF118;
    u32 v;

    fn_8004C4AC(t);
    switch (idw & 0xFFFF) {
    case 0x100: /* "  GAME DISP\n" */
        GLIB_DPrintf(base + 0x17BC);
        return 0;
    case 1:
        if (DGD_PAD_HELD()) return 0;
        update_dbg_display_index((s16*)(void*)(t + 0x38), 0, 0xB, 1);
        fn_8004C4AC(t);
        return 0;
    case 0x101: /* "PLAYER  %d\n" */
        GLIB_DPrintf(base + 0x17CC, (s32)CS16(t, 0x38));
        return 0;
    case 2:
        if (DGD_PAD_HELD()) return 0;
        update_dbg_display_index((s16*)(void*)(t + 0x3A), 0, 3, 1);
        fn_8004C3CC(t);
        return 0;
    case 0x102: /* "DISP    " */
        GLIB_DPrintf(base + 0x17D8);
        dgd_disp(base, CS16(t, 0x3A));
        return 0;
    case 3:
        if (DGD_PAD_HELD()) return 0;
        update_dbg_display_index((s16*)(void*)(t + 0x3C), 0, 0x10, 1);
        fn_8004C3CC(t);
        return 0;
    case 0x103: /* "MESS    " + uno de 17 (fuera de rango, el primero) */
        GLIB_DPrintf(base + 0x17F4);
        v = (u32)(s32)CS16(t, 0x3C);
        GLIB_DPrintf((const char*)lbl_80278AB0 + (v > 0x10 ? 0 : v * 8));
        return 0;
    case 4:
        if (DGD_PAD_HELD()) return 0;
        update_dbg_display_index((s16*)(void*)(t + 0x3E), 0, 7, 1);
        fn_8004C3CC(t);
        return 0;
    case 0x104: /* "TOUCH   " + uno de 8 (fuera de rango, nada) */
        GLIB_DPrintf(base + 0x1800);
        v = (u32)(s32)CS16(t, 0x3E);
        if (v <= 7) GLIB_DPrintf((const char*)lbl_80278B38 + v * 8);
        return 0;
    case 5:
        if (DGD_PAD_HELD()) return 0;
        update_dbg_display_index((s16*)(void*)(t + 0x24), 0, 3, 1);
        CS16(mc, 0x2E) = CS16(t, 0x24);
        return 0;
    case 0x105: /* "STAGE   " */
        GLIB_DPrintf(base + 0x180C);
        dgd_disp(base, CS16(t, 0x24));
        return 0;
    case 6:
        if (DGD_PAD_HELD()) return 0;
        update_dbg_display_index((s16*)(void*)(t + 0x26), 0, 7, 1);
        CS16(mc, 0x30) = CS16(t, 0x26);
        return 0;
    case 0x106: /* "TOUCH   " + "(---)" o uno de los 7 de lbl_80278B78 */
        GLIB_DPrintf(base + 0x1800);
        v = (u32)(s32)CS16(t, 0x26);
        if (v == 0) {
            GLIB_DPrintf((const char*)lbl_80278B38);
        } else if (v <= 7) {
            GLIB_DPrintf((const char*)lbl_80278B78 + (v - 1) * 8);
        }
        return 0;
    case 7: dgd_bit(t, 0x28, 0x4, 0); return 0;
    case 0x107: dgd_switch(t, base + 0x1818, 0x28); return 0;   /* GAUGE */
    case 8: dgd_bit(t, 0x2A, 0x8, 0); return 0;
    case 0x108: dgd_switch(t, base + 0x1824, 0x2A); return 0;   /* EFFECT */
    case 9: dgd_bit(t, 0x2C, 0x10, 0); return 0;
    case 0x109: dgd_switch(t, base + 0x1830, 0x2C); return 0;   /* MOJI */
    case 0xA: dgd_bit(t, 0x2E, 0x20, 0); return 0;
    case 0x10A: dgd_switch(t, base + 0x183C, 0x2E); return 0;   /* SHADOW */
    case 0xB: /* LIGHT: además, la luz de la escena */
        if (update_dbg_display_index((s16*)(void*)(t + 0x30), 0, 1, 1) == 0) return 0;
        if (CS16(t, 0x30) != 0) {
            CU32(mc, 0x4) = CU32(mc, 0x4) | 0x80;
        } else {
            CU32(mc, 0x4) = CU32(mc, 0x4) & ~0x80u;
        }
        if (CS16(t, 0x30) != 0) {
            fn_8006BA90();
        } else {
            fn_8006B9D4();
        }
        return 0;
    case 0x10B: dgd_switch(t, base + 0x1848, 0x30); return 0;   /* LIGHT */
    case 0xC: dgd_bit(t, 0x34, 0x100, 0); return 0;
    case 0x10C: dgd_switch(t, base + 0x1854, 0x34); return 0;   /* FOG */
    case 0xD: dgd_bit(t, 0x36, 0x200, 1); return 0;
    case 0x10D: dgd_switch(t, base + 0x1860, 0x36); return 0;   /* HIRA */
    case 0xE: dgd_bit(t, 0x32, 0x40, 0); return 0;
    case 0x10E: dgd_switch(t, base + 0x186C, 0x32); return 0;   /* CPU */
    case 0x1FF:
        return 0;
    default:
        return 1;
    }
}

/* RKO (04/11/26 18:09) — T5.80 (P1): C del port del resto de las pausas de las misiones y del modo espectador, escrito desde el
 * asm. Cuatro manejadores (fn_80014740 los instala en lbl_80222FB0 +0x8, con su bloque de 0x2C B en +0x10): el de las
 * misiones (mission_menu_handler, modo 2 con el bit 0x20000000 de GameCfg+0x8), el del espectador (fn_800459A4, modo 4)
 * y los de los modos 5 y 6 (fn_8004613C y fn_80046888, que solo pide un guion con SEQ_CmdPAUSE 00). Los cuatro dibujan 4
 * opciones (1 continuar, 2 técnicas, 3 la propia de cada uno, 4 salir) y su opción 3 abre una tarea de prioridad 0xB con
 * el menú (+0x8, que pasa a 0xF8 al abrirse y a 0xF9 al cerrarse) y el mando (+0xC): la descripción de la misión
 * (menu_mission_display), la cámara del espectador (camera_task), la de las misiones antiguas (old_missions_task) o, en
 * el modo 6, «Character Select» (fundido y TskSendMsg(1)). El código es el mismo en SG4JDA (tools/cmpver.py); solo
 * cambian los textos de .rodata/.sdata2 (SCON4 los traduce al inglés), que el port lee de la RAM de consola. */
void* memset(void* d, int c, size_t n);
void fn_800D4248(char* dst, s32 n);   /* stg_obj.c: n en cifras de ancho completo (Shift-JIS) */
s32 fn_80045F20(void* b, u32 id);
s32 fn_8004666C(void* b, u32 id);
s32 fn_8004B0DC(void* b, void* pad);
s32 fn_8004613C(void* blk, int x);
s32 fn_80046888(void* blk, int x);
s32 camera_task(void* data, int msg);
s32 menu_mission_display(void* data, int msg);
s32 old_missions_task(void* data, int msg);
extern u8 lbl_801FF4A4[];            /* .rodata: texto de la opción 3 de fn_80046E18/fn_80045F20 («クリア条件») */
extern u8 lbl_801FFA18[];            /* .rodata: «キャラクターセレクト» (opción 3 de fn_8004666C) */
extern u8 lbl_801FFA6C[];            /* .rodata: 10 espacios (caja de la pausa del espectador) */
extern const u8 lbl_80278A7C[8];     /* «カメラ» (opción 3 de fn_8004578C) */
extern const u8 lbl_80278A8C[3];     /* «%s» */
/* tablas de menu_mission_display, indexadas con GameCfg.unk40 menos el primer número de su tramo (ver abajo) */
extern u8 lbl_80211C18[];
extern u8 lbl_80211CB4[];
extern u8 lbl_80211D00[];
extern u8 lbl_80211D4C[];
extern u8 lbl_80211D98[];
extern u8 lbl_80211DE8[];
extern u8 lbl_80211DF8[];
extern u8 lbl_802769D0[];
extern u8 lbl_802769D8[];
extern u8 lbl_802769E0[];

/* dibujo de una opción de las cuatro pausas (fn_8001397C lo llama con GFNCALL(dato, id); id 0x100 título, 0x101-0x104 las
 * opciones; 1-4 y 0x1FF existen sin texto; devuelve 1 si no existe): el de battle_paused_display con una 4.ª opción, la
 * caja del título de 0x70 de alto (cadena de espacios box) y el texto opt3 en la opción 3 */
static s32 pause4_display(void* blk, u32 idw, const u8* box, const char* opt3) {
    u8* b = (u8*)blk;
    u32 id = idw & 0xFFFF;
    u32 rgba = 0xFFFFFFFFu;
    s32 x;
    s32 y;
    s32 d;

    if ((s32)id == CU8(b, 7) + 0x100) rgba = 0xFF8020FFu;
    d = (s32)id - 0x100;
    x = 0x11C;
    y = 0x60;
    if (d != 0) {
        x = 0xCC;
        y = d * 0x12 + 0x64;
    }
    set_text_size(0x12, 0x12);
    set_text_color(rgba);
    set_text_position((s16)x, (s16)y);
    switch (id) {
    case 0x100:
        menu_box(box, y - 9, 0x70);
        fn_800430AC(0, y, 0x18, 0x18, rgba, (char*)lbl_80278A50);
        return 0;
    case 0x101:
        fn_800430AC(0x126, y, 0x18, 0x18, rgba, (char*)lbl_80278A58);
        return 0;
    case 0x102:
        fn_800430AC(0x126, y, 0x18, 0x18, rgba, (char*)lbl_80278A60);
        return 0;
    case 0x103:
        fn_800430AC(0x126, y, 0x18, 0x18, rgba, (char*)opt3);
        return 0;
    case 0x104:
        fn_800430AC(0x126, y, 0x18, 0x18, rgba, (char*)lbl_80278A68);
        return 0;
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x1FF:
        return 0;
    default:
        return 1;
    }
}

/* fn_8004578C (0x8004578C, 0x218 B): opciones de la pausa del espectador (fn_800459A4); la 3, «カメラ» */
s32 fn_8004578C(void* b, u32 id) {
    return pause4_display(b, id, lbl_801FFA6C, (const char*)lbl_80278A7C);
}

/* fn_80045F20 (0x80045F20, 0x21C B): opciones de la pausa del modo 5 (fn_8004613C); la 3, la de las misiones */
s32 fn_80045F20(void* b, u32 id) {
    return pause4_display(b, id, lbl_801FF494, (const char*)lbl_801FF4A4);
}

/* fn_8004666C (0x8004666C, 0x21C B): opciones de la pausa del modo 6 (fn_80046888); la 3, «キャラクターセレクト» */
s32 fn_8004666C(void* b, u32 id) {
    return pause4_display(b, id, lbl_801FF494, (const char*)lbl_801FFA18);
}

/* fn_80046E18 (0x80046E18, 0x21C B): opciones de la pausa de las misiones (mission_menu_handler) */
s32 fn_80046E18(void* b, u32 id) {
    return pause4_display(b, id, lbl_801FF494, (const char*)lbl_801FF4A4);
}

/* opción 3 de las pausas: tarea de prioridad 0xB con su bloque (+0 estado, +0x8 el menú, +0xC el mando) */
static void* pause_subtask(void* fn, u32 size, void* b, void* pad) {
    u8* t = (u8*)TskSetPrevMalloc(0xB, fn, size);

    CS32(t, 0) = 0;
    CU32(t, 0xC) = GADDR(pad);
    CU32(t, 0x8) = GADDR(b);
    return t;
}

/* fn_8004572C (0x8004572C, 0x60 B): opción 3 de la pausa del espectador, la cámara (camera_task, 0x14 B) */
s32 fn_8004572C(void* b, void* pad) {
    pause_subtask(GFNP(camera_task), 0x14, b, pad);
    return 0;
}

/* fn_80048BF0 (0x80048BF0, 0x60 B): opción 3 de la pausa de las misiones, su descripción (menu_mission_display, 0x10 B) */
s32 fn_80048BF0(void* b, void* pad) {
    pause_subtask(GFNP(menu_mission_display), 0x10, b, pad);
    return 0;
}

/* fn_8004B0DC (0x8004B0DC, 0x60 B): opción 3 de la pausa del modo 5, la de las misiones antiguas (old_missions_task, 0x10 B) */
s32 fn_8004B0DC(void* b, void* pad) {
    pause_subtask(GFNP(old_missions_task), 0x10, b, pad);
    return 0;
}

/* fn_8004661C (0x8004661C, 0x50 B) y fn_80046DC8 (0x80046DC8, 0x50 B): modos 5 y 6 de fn_80014740 (los pide un guion con
 * SEQ_CmdPAUSE 00): bloque de 0x2C B y su pausa. Como watch_mode_css_init, el asm deja r3 = 0 y nadie lo lee */
void fn_8004661C(void) {
    u8* b = (u8*)F_LoadMalloc(lbl_80222BA8, 0x2C);

    SP_U32(0x10) = GADDR(b);
    SP_U32(0x8) = GFNU(fn_8004613C);
    CS32(b, 0x1C) = 0;
}

void fn_80046DC8(void) {
    u8* b = (u8*)F_LoadMalloc(lbl_80222BA8, 0x2C);

    SP_U32(0x10) = GADDR(b);
    SP_U32(0x8) = GFNU(fn_80046888);
    CS32(b, 0x1C) = 0;
}

/* fn_8004613C (0x8004613C, 0x4E0 B): la pausa del modo 5. Es mission_menu_handler con el dibujo fn_80045F20 y la opción 3
 * fn_8004B0DC (old_missions_task), y sin el cambio de SCON4: fn_800CFFA4(0) al abrirla en las dos versiones */
s32 fn_8004613C(void* blk, int x) {
    u8* b = (u8*)blk;
    u8* pad = DP(u8, (u32)x);
    s16 step;
    u32 t;

    switch (CS32(b, 0x1C)) {
    case 0: /* 0x80046198 */
        CS32(b, 0x24) = 0;
        fn_80013A10(b, GFNP(fn_80045F20), 4);
        CU8(b, 4) = 0xFF;
        CU8(b, 5) = 0;
        CU32(b, 0x10) = GADDR(b);
        CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
        break;
    case 1:
        step = lbl_80222FB0.step;
        if (step == 0) {
            if ((CU32(pad, 0x28) & 0x1000) || CS32(pad, 0x38) < 0) {
                sound_queue_add(0x300, 5, 0x7F00, 0, 0);
                call_HSD_PadRumbleRemoveAll();
                lbl_80222FB0.step = 0xF;
                lbl_80222FB0.lock = 0;
                CU8(b, 7) = 1;
                CU8(b, 2) = 0;
                fn_800CFFA4(0);
                SP_S32(0x14) = fn_80014284(1);
                if (PADW(3, 0x28) & 0x1000) CS32(b, 0x28) = 3;
                if (PADW(2, 0x28) & 0x1000) CS32(b, 0x28) = 2;
                if (PADW(1, 0x28) & 0x1000) CS32(b, 0x28) = 1;
                if (PADW(0, 0x28) & 0x1000) CS32(b, 0x28) = 0;
                if (CS32(pad, 0x38) < 0) CS32(b, 0x28) = ~CS32(pad, 0x38); /* subfic r0, r0, -1 */
            }
            PAUSE_VALUE();
            break;
        }
        if (step > 0) {
            if (CS32(b, 0x28) >= 0) {
                CU32(pad, 0x28) = PADW(CS32(b, 0x28), 0x28);
                CU32(pad, 0x20) = PADW(CS32(b, 0x28), 0x20);
                CU32(pad, 0x24) = PADW(CS32(b, 0x28), 0x24);
            }
            lbl_80222FB0.lock = 0;
            if (CU8(b, 2) == 0xF9) {
                CU8(b, 2) = 0;
                if (CU8(b, 7) == 4 && GS(0x5C) == 0) {
                    fn_80099DAC(0x3C, 0x100, 0, 1, 7);
                    fn_800CFFA4(-1);
                    CS32(b, 0x20) = 0;
                    CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
                    break;
                }
            }
            if (CU8(b, 2) == 0xF8) break;
            fn_8001397C(b);
            t = CU32(pad, 0x28);
            if ((t & 0x200) || (t & 0x1000) || (CU8(b, 7) == 1 && (t & 0x100))) {
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                lbl_80222FB0.step = -10;
                lbl_80222FB0.lock = 0;
                lbl_80222FB0.value = 0xF;
                break;
            }
            if (CU8(b, 7) == 1) {
                PAUSE_VALUE();
                break;
            }
            if (!(t & 0x100)) break;
            CU8(b, 2) = 0xF8;
            switch (CU8(b, 7)) {
            case 2:
                if (CS32(b, 0x28) >= 0) {
                    sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                    menu_select_strings(b, pad, CS32(b, 0x28));
                }
                break;
            case 3:
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                fn_8004B0DC(b, pad);
                break;
            case 4:
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                menu_select_quit(b, pad);
                break;
            default:
                CU8(b, 2) = 0;
                break;
            }
            PAUSE_VALUE();
            break;
        }
        if (step < 0) lbl_80222FB0.step = step + 1;
        if (lbl_80222FB0.step == 0) {
            fn_800CFFA4(-1);
            fn_80014284(SP_S32(0x14));
        }
        lbl_80222FB0.value = 0xF;
        break;
    case 2:
        CS32(b, 0x20) = CS32(b, 0x20) + 1;
        if (CS32(b, 0x20) > 10) CS32(b, 0x1C) = 0xF0;
        break;
    case 0xF0:
        CS32(b, 0x1C) = 0xF1;
        fn_80087A28(0);
        /* fallthrough */
    case 0xF1:
        CS32(b, 0x1C) = -1;
        GS(0x5C) = CS32(b, 0x24);
        SP_U32(0x8) = 0;
        SP_U32(0x10) = 0;
        SLIB_M_Free(GADDR(lbl_80222BA8), b);
        return -1;
    default:
        break;
    }
    return lbl_80222FB0.value;
}

/* fn_80046888 (0x80046888, 0x540 B): la pausa del modo 6. Es mission_menu_handler con el dibujo fn_8004666C (y fn_800CFFA4(0)
 * al abrirla en las dos versiones), pero la opción 3 («キャラクターセレクト») no abre tarea: funde como «salir» y pasa al
 * estado 2; a los 10 frames, con el cursor en 3, cierra la pausa (paso 0, valor 0xF), manda TskSendMsg(1) y vuelve al
 * estado 1 (con el menú en 0xF8 hasta que START la vuelva a abrir); con el cursor en otra opción, al fin (0xF0) */
s32 fn_80046888(void* blk, int x) {
    u8* b = (u8*)blk;
    u8* pad = DP(u8, (u32)x);
    s16 step;
    u32 t;

    switch (CS32(b, 0x1C)) {
    case 0: /* 0x800468E4 */
        CS32(b, 0x24) = 0;
        fn_80013A10(b, GFNP(fn_8004666C), 4);
        CU8(b, 4) = 0xFF;
        CU8(b, 5) = 0;
        CU32(b, 0x10) = GADDR(b);
        CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
        break;
    case 1:
        step = lbl_80222FB0.step;
        if (step == 0) {
            if ((CU32(pad, 0x28) & 0x1000) || CS32(pad, 0x38) < 0) {
                sound_queue_add(0x300, 5, 0x7F00, 0, 0);
                call_HSD_PadRumbleRemoveAll();
                lbl_80222FB0.step = 0xF;
                lbl_80222FB0.lock = 0;
                CU8(b, 7) = 1;
                CU8(b, 2) = 0;
                fn_800CFFA4(0);
                SP_S32(0x14) = fn_80014284(1);
                if (PADW(3, 0x28) & 0x1000) CS32(b, 0x28) = 3;
                if (PADW(2, 0x28) & 0x1000) CS32(b, 0x28) = 2;
                if (PADW(1, 0x28) & 0x1000) CS32(b, 0x28) = 1;
                if (PADW(0, 0x28) & 0x1000) CS32(b, 0x28) = 0;
                if (CS32(pad, 0x38) < 0) CS32(b, 0x28) = ~CS32(pad, 0x38); /* subfic r0, r0, -1 */
            }
            PAUSE_VALUE();
            break;
        }
        if (step > 0) {
            if (CS32(b, 0x28) >= 0) {
                CU32(pad, 0x28) = PADW(CS32(b, 0x28), 0x28);
                CU32(pad, 0x20) = PADW(CS32(b, 0x28), 0x20);
                CU32(pad, 0x24) = PADW(CS32(b, 0x28), 0x24);
            }
            lbl_80222FB0.lock = 0;
            if (CU8(b, 2) == 0xF9) {
                CU8(b, 2) = 0;
                if (CU8(b, 7) == 4 && GS(0x5C) == 0) {
                    fn_80099DAC(0x3C, 0x100, 0, 1, 7);
                    fn_800CFFA4(-1);
                    CS32(b, 0x20) = 0;
                    CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
                    break;
                }
            }
            if (CU8(b, 2) == 0xF8) break;
            fn_8001397C(b);
            t = CU32(pad, 0x28);
            if ((t & 0x200) || (t & 0x1000) || (CU8(b, 7) == 1 && (t & 0x100))) {
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                lbl_80222FB0.step = -10;
                lbl_80222FB0.lock = 0;
                lbl_80222FB0.value = 0xF;
                break;
            }
            if (CU8(b, 7) == 1) {
                PAUSE_VALUE();
                break;
            }
            if (!(t & 0x100)) break;
            CU8(b, 2) = 0xF8;
            switch (CU8(b, 7)) {
            case 2:
                if (CS32(b, 0x28) >= 0) {
                    sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                    menu_select_strings(b, pad, CS32(b, 0x28));
                }
                break;
            case 3: /* 0x80046AD8 */
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                fn_80099DAC(0x3C, 0x100, 0, 1, 7);
                fn_800CFFA4(-1);
                CS32(b, 0x20) = 0;
                CS32(b, 0x1C) = CS32(b, 0x1C) + 1;
                break;
            case 4:
                sound_queue_add(0x300, 1, 0x7F00, 0, 0);
                menu_select_quit(b, pad);
                break;
            default:
                CU8(b, 2) = 0;
                break;
            }
            PAUSE_VALUE();
            break;
        }
        if (step < 0) lbl_80222FB0.step = step + 1;
        if (lbl_80222FB0.step == 0) {
            fn_800CFFA4(-1);
            fn_80014284(SP_S32(0x14));
        }
        lbl_80222FB0.value = 0xF;
        break;
    case 2: /* 0x80046D10 */
        CS32(b, 0x20) = CS32(b, 0x20) + 1;
        if (CS32(b, 0x20) > 10) {
            if (CU8(b, 7) == 3) {
                lbl_80222FB0.step = 0;
                lbl_80222FB0.value = 0xF;
                TskSendMsg(1);
                CS32(b, 0x1C) = 1;
            } else {
                CS32(b, 0x1C) = 0xF0;
            }
        }
        break;
    case 0xF0:
        CS32(b, 0x1C) = 0xF1;
        fn_80087A28(0);
        /* fallthrough */
    case 0xF1:
        CS32(b, 0x1C) = -1;
        GS(0x5C) = CS32(b, 0x24);
        SP_U32(0x8) = 0;
        SP_U32(0x10) = 0;
        SLIB_M_Free(GADDR(lbl_80222BA8), b);
        return -1;
    default:
        break;
    }
    return lbl_80222FB0.value;
}

/* caja translúcida de las tareas de las opciones 3 y de la confirmación de las misiones: como menu_box, pero de (n+1)·k de
 * ancho y con x = la medida de fn_80080A58 menos la mitad de ese ancho (división con signo, a float con el par
 * 0x4330000080000000 de lbl_80278A90 y fsubs). Escribe la cadena en buf y devuelve su longitud */
static s32 menu_box_half(char* buf, const u8* fmt, s32 y, s32 k, s32 h) {
    gf32 size[2];
    s32 n;
    s32 w;
    f32 f;

    msl_sprintf(buf, (const char*)fmt);
    n = (s32)strlen(buf);
    f = fn_80080A58((const u8*)buf, 0x12, 0x12, 0, 0, (void*)size);
    w = (n + 1) * k;
    fn_80082674(0, PPC_FCTIWZ(PPC_FSUBS(f, (f32)(w / 2))), (s16)y, 0xA0, (s16)w, h, 0);
    return n;
}

/* respuesta de una tarea de opción 3 a su menú (+0x8: 0xF8 abierta, 0xF9 cerrada) */
#define SUB_MENU(t, v) do { if (CU32(t, 8) != 0) CU8(DP(u8, CU32(t, 8)), 2) = (v); } while (0)
/* mando de la tarea (+0xC): +0x20 botones con repetición, +0x28 pulsados este frame */
#define SUB_PAD(t, o) CU32(DP(u8, CU32(t, 0xC)), o)

/* camera_task (0x8004539C, 0x390 B): la cámara del espectador (0x14 B: +0 estado, +4 0 aceptar / 1 cancelar, +0x10 cámara
 * elegida, s16). Empieza en la que guarda el objeto +0x40 de la escena (+0x14; el asm no mira si +0x40 es NULL) si no es
 * 0; arriba/abajo (0x10008/0x20004 de +0x20) cambian entre 0-2 dando la vuelta, A acepta y B cancela (B pisa a A en el
 * mismo frame); al cerrar deja en GameState+0x5C la cámara o -1, que fn_800459A4 copia en el objeto de la escena */
s32 camera_task(void* data, int msg) {
    u8* t = (u8*)data;
    u32 c;
    u32 k;

    if (msg != 0) return 0;
    switch (CS32(t, 0)) {
    case 0: /* 0x80045404 */
        CS32(t, 4) = 0;
        CS32(t, 0) = 1;
        CS16(t, 0x10) = 0;
        if (DP(u8, lbl_802261D8.sceneWork) != NULL) {
            s32 v = CS32(DP(u8, CU32(DP(u8, lbl_802261D8.sceneWork), 0x40)), 0x14);

            if (v != 0) CS16(t, 0x10) = (s16)v;
        }
        SUB_MENU(t, 0xF8);
        break;
    case 1: /* 0x80045458 */
        menu_box(lbl_801FF118 + 0x918, 0x58, 0x70);
        fn_800430AC(0x126, 0x60, 0x18, 0x18, 0xFFFFFFFFu, (char*)lbl_801FF118 + 0x924);
        c = 0xFFFFFFFFu;
        if (CS16(t, 0x10) == 0) c = 0xFF8020FFu;
        fn_800430AC(0x126, 0x76, 0x18, 0x18, c, (char*)lbl_801FF118 + 0x930);
        c = 0xFFFFFFFFu;
        if (CS16(t, 0x10) == 1) c = 0xFF8020FFu;
        fn_800430AC(0x126, 0x8E, 0x18, 0x18, c, (char*)lbl_801FF118 + 0x93C);
        c = 0xFFFFFFFFu;
        if (CS16(t, 0x10) == 2) c = 0xFF8020FFu;
        fn_800430AC(0x126, 0xA6, 0x18, 0x18, c, (char*)lbl_801FF118 + 0x948);
        k = SUB_PAD(t, 0x20);
        if (k & 0x10008) {
            CS16(t, 0x10) = CS16(t, 0x10) - 1;
            if (CS16(t, 0x10) < 0) CS16(t, 0x10) = 2;
            sound_queue_add(0x300, 2, 0x7F00, 0, 0);
        } else if (k & 0x20004) {
            CS16(t, 0x10) = CS16(t, 0x10) + 1;
            if (CS16(t, 0x10) > 2) CS16(t, 0x10) = 0;
            sound_queue_add(0x300, 2, 0x7F00, 0, 0);
        }
        if (SUB_PAD(t, 0x28) & 0x100) {
            CS32(t, 4) = 0;
            CS32(t, 0) = 0xF0;
        }
        if (SUB_PAD(t, 0x28) & 0x200) {
            CS32(t, 4) = 1;
            CS32(t, 0) = 0xF0;
        }
        break;
    case 0xF0: /* 0x80045664 */
        if (CS32(t, 4) == 0) {
            sound_queue_add(0x300, 1, 0x7F00, 0, 0);
        } else if (CS32(t, 4) == 1) {
            sound_queue_add(0x300, 6, 0x7F00, 0, 0);
        }
        CS32(t, 0) = CS32(t, 0) + 1;
        /* fallthrough */
    case 0xF1: /* 0x800456B8 */
        CS32(t, 0) = -1;
        SUB_MENU(t, 0xF9);
        if (CS32(t, 4) == 0) {
            GS(0x5C) = CS16(t, 0x10);
        } else {
            GS(0x5C) = -1;
        }
        TskFree(t);
        break;
    default:
        break;
    }
    return 0;
}

/* texto de una tabla de menu_mission_display: la entrada de la misión m en una tabla cuyo primer elemento es el de la
 * misión m0 (el asm suma m·tam al símbolo y resta m0·tam en el desplazamiento de la carga, en u32) */
#define MMD_S16(tab, m, m0) DP(gs16, GADDR(tab) + ((u32)(m) << 1) - ((u32)(m0) << 1))->v
#define MMD_S32(tab, m, m0) DP(gs32, GADDR(tab) + ((u32)(m) << 2) - ((u32)(m0) << 2))->v

/* menu_mission_display (0x800486BC, 0x534 B): la descripción de la misión GameCfg.unk40 (0x10 B: +0 estado, +4 resultado
 * = 0). Caja de 0x18 por carácter de la cadena de espacios +0xA08, título +0x38C («クリア条件») y una línea elegida por
 * tramos de unk40 (cada tramo, su cadena y, en los que llevan número, la entrada de su tabla en cifras de ancho completo
 * con fn_800D4248; desde 0x159, una cadena de la tabla de punteros lbl_80208950 con «%s»). La línea se centra con la
 * longitud de la cadena de la CAJA (el asm no la vuelve a medir) y, con unk40 < 0, repite esa cadena. A o B la cierran */
s32 menu_mission_display(void* data, int msg) {
    u8* t = (u8*)data;
    char num[0x50];  /* sp+0x10 */
    char buf[0x200]; /* sp+0x60 (0x50 B en el asm; más en el port por si un texto de las tablas no cabe) */
    s32 n;
    s32 m;

    if (msg != 0) return 0;
    switch (CS32(t, 0)) {
    case 0: /* 0x80048724 */
        CS32(t, 4) = 0;
        CS32(t, 0) = 1;
        SUB_MENU(t, 0xF8);
        break;
    case 1: /* 0x8004874C */
        n = menu_box_half(buf, lbl_801FF118 + 0xA08, 0x84, 0x18, 0x90);
        memset(num, 0, 0x50);
        fn_800430AC(0x104, 0x90, 0x18, 0x18, 0xFFFFFFFFu, (char*)lbl_801FF118 + 0x38C);
        m = lbl_802261D8.unk40;
        if (m >= 0x159) {
            msl_sprintf(buf, (const char*)lbl_80278A8C, DP(char, DP(gu32, GADDR(lbl_80208950) + ((u32)m << 2) - 0x564)->v));
        } else if (m >= 0x143) {
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xA2C);
        } else if (m >= 0x11C) {
            fn_800D4248(num, MMD_S16(lbl_80211DF8, m, 0x11C));
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xA50, num);
        } else if (m >= 0x118) {
            fn_800D4248(num, MMD_S16(lbl_802769E0, m, 0x118));
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xA70, num);
        } else if (m >= 0x114) {
            fn_800D4248(num, MMD_S16(lbl_802769D8, m, 0x114));
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xA80, num);
        } else if (m >= 0x111) {
            fn_800D4248(num, MMD_S16(lbl_802769D0, m, 0x111));
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xA98, num);
        } else if (m >= 0x110) {
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xAB4);
        } else if (m >= 0x10E) {
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xAD8);
        } else if (m >= 0x10A) {
            fn_800D4248(num, MMD_S32(lbl_80211DE8, m, 0x10A));
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xAF8, num);
        } else if (m >= 0xE3) {
            fn_800D4248(num, MMD_S16(lbl_80211D98, m, 0xE3));
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xB18, num);
        } else if (m >= 0xBD) {
            fn_800D4248(num, MMD_S16(lbl_80211D4C, m, 0xBD));
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xA70, num);
        } else if (m >= 0x97) {
            fn_800D4248(num, MMD_S16(lbl_80211D00, m, 0x97));
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xA80, num);
        } else if (m >= 0x71) {
            fn_800D4248(num, MMD_S16(lbl_80211CB4, m, 0x71));
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xB28, num);
        } else if (m >= 0x4C) {
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xAB4);
        } else if (m >= 0x27) {
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xB40);
        } else if (m >= 0) {
            fn_800D4248(num, MMD_S32(lbl_80211C18, m, 0));
            msl_sprintf(buf, (const char*)lbl_801FF118 + 0xAF8, num);
        }
        fn_800430AC(0x140 - n / 2, 0xC0, 0x18, 0x18, 0xFFFFFFFFu, buf);
        if (SUB_PAD(t, 0x28) & 0x300) {
            CS32(t, 4) = 0;
            CS32(t, 0) = 0xF0;
        }
        break;
    case 0xF0: /* 0x80048B78 */
        sound_queue_add(0x300, 6, 0x7F00, 0, 0);
        CS32(t, 0) = CS32(t, 0) + 1;
        /* fallthrough */
    case 0xF1: /* 0x80048B9C */
        CS32(t, 0) = -1;
        SUB_MENU(t, 0xF9);
        GS(0x5C) = CS32(t, 4);
        TskFree(t);
        break;
    default:
        break;
    }
    return 0;
}

/* mission_quit_task (0x8004B13C, 0x318 B): la confirmación de «salir» de las misiones (menu_select_quit la abre con el bit
 * 0x20000000 de GameCfg+0x8; 0x14 B como la de fn_8004B454: +4 respuesta, +0x10 cursor, empieza en «いいえ»). Caja de 0x12
 * por carácter centrada en la medida, dos líneas de pregunta, «はい»/«いいえ» con la cruceta o el stick (0xC0003 de +0x20); A
 * acepta (+4 = cursor) y B cancela (+4 = 2). «Sí» marca GameState+0xC74 |= 0x20 y fn_800878A8(0x400) */
s32 mission_quit_task(void* data, int msg) {
    u8* t = (u8*)data;
    char buf[0x50];
    u32 c;

    if (msg != 0) return 0;
    switch (CS32(t, 0)) {
    case 0: /* 0x8004B1A4 */
        CS32(t, 4) = 0;
        CS16(t, 0x10) = 1;
        CS32(t, 0) = 1;
        SUB_MENU(t, 0xF8);
        break;
    case 1: /* 0x8004B1D0 */
        menu_box_half(buf, lbl_801FF118 + 0x172C, 0x58, 0x12, 0x5E);
        fn_800430AC(0xA2, 0x60, 0x18, 0x18, 0xFFFFFFFFu, (char*)lbl_801FF118 + 0x174C);
        fn_800430AC(0xA2, 0x76, 0x18, 0x18, 0xFFFFFFFFu, (char*)lbl_801FF118 + 0x1774);
        c = 0xFFFFFFFFu;
        if (CS16(t, 0x10) == 0) c = 0xFF8020FFu;
        fn_800430AC(0x10E, 0x9A, 0x18, 0x18, c, (char*)lbl_801FF118 + 0x179C);
        c = 0xFFFFFFFFu;
        if (CS16(t, 0x10) != 0) c = 0xFF8020FFu;
        fn_800430AC(0x172, 0x9A, 0x18, 0x18, c, (char*)lbl_801FF118 + 0x17AC);
        if (SUB_PAD(t, 0x20) & 0xC0003) {
            sound_queue_add(0x300, 2, 0x7F00, 0, 0);
            CS16(t, 0x10) = CS16(t, 0x10) ^ 1;
        }
        if (SUB_PAD(t, 0x28) & 0x100) {
            CS32(t, 4) = CS16(t, 0x10);
            CS32(t, 0) = 0xF0;
        }
        if (SUB_PAD(t, 0x28) & 0x200) {
            CS32(t, 4) = 2;
            CS32(t, 0) = 0xF0;
        }
        break;
    case 0xF0: /* 0x8004B38C */
        if (CS32(t, 4) == 0) {
            lbl_8022342C.flagsC74 |= 0x20;
            fn_800878A8(0x400);
        }
        if (CS32(t, 4) == 0) {
            sound_queue_add(0x300, 1, 0x7F00, 0, 0);
        } else {
            sound_queue_add(0x300, 6, 0x7F00, 0, 0);
        }
        CS32(t, 0) = CS32(t, 0) + 1;
        /* fallthrough */
    case 0xF1: /* 0x8004B400 */
        CS32(t, 0) = -1;
        SUB_MENU(t, 0xF9);
        lbl_8022342C.unk5C = CS32(t, 4);
        TskFree(t);
        break;
    default:
        break;
    }
    return 0;
}
/* RKO (04/11/26 18:06) — T5.80 (P1): old_missions_task (0x80048C50, 0x248C B), escrita desde el asm: la tarea que abre
 * fn_8004B0DC (opción 3 de la pausa fn_8004613C; bloque de 0x10 B: +0 estado, +4 respuesta, +8 menú que la abrió, +0xC
 * mando) y que pinta la «クリア条件» (condición de victoria) de la misión en curso. Mensaje != 0 → 0 sin hacer nada. Estado
 * 0: respuesta 0, pasa a 1 y deja el menú en 0xF8; 1: caja de 17 espacios (x = ancho medido − (n+1)·0x18/2, y 0x84, alto
 * 0x90), el título «クリア条件» en (0x104, 0x90) y de 1 a 3 líneas centradas en x = 0x140 − n/2 (y 0xC0/0xD8/0xF0) según la
 * misión (GameCfg+0x84, 0..31; la 0, el tutorial, por el paso de la escena +0xC) y la dificultad (lbl_802231E8+6, s16:
 * 0..2, fuera de rango sin líneas); A o B (0x300 en +0x28 del mando) pasan a 0xF0; 0xF0: sonido 6 y sigue en 0xF1: estado
 * −1, el menú en 0xF9, la respuesta en GameState+0x5C y TskFree. Los textos son los de lbl_801FF118 (en SCON4 traducidos
 * en parte; mismo código) */
/* dificultad de la misión (lha: s16) */
#define OMT_LV CS16(lbl_802231E8, 6)

/* una línea centrada: sprintf de la cadena de lbl_801FF118+off en el búfer de 0x50 B (+0x10 de la pila en el asm), strlen
 * y fn_800430AC(0x140 − n/2 con signo, y, 0x18, 0x18, −1, búfer) */
static void omt_line(char* buf, u32 off, s32 y) {
    s32 n;

    msl_sprintf(buf, (const char*)(lbl_801FF118 + off));
    n = (s32)strlen(buf);
    fn_800430AC(0x140 - n / 2, y, 0x18, 0x18, -1, buf);
}

s32 old_missions_task(void* data, int msg) {
    u8* t = (u8*)data;
    char buf[0x50];
    gf32 size[2];
    u8* c;
    s32 w;
    f32 f;

    if (msg != 0) return 0;
    switch (CS32(t, 0)) {
    case 0: /* 0x80048CB8 */
        CS32(t, 4) = 0;
        CS32(t, 0) = 1;
        if (CU32(t, 8) != 0) CU8(DP(u8, CU32(t, 8)), 2) = 0xF8;
        break;
    case 1: /* 0x80048CE0 */
        msl_sprintf(buf, (const char*)(lbl_801FF118 + 0xA08));
        w = (s32)(((u32)strlen(buf) + 1) * 0x18);
        f = fn_80080A58((const u8*)buf, 0x12, 0x12, 0, 0, (void*)size);
        fn_80082674(0, PPC_FCTIWZ(PPC_FSUBS(f, (f32)(w / 2))), 0x84, 0xA0, (s16)w, 0x90, 0);
        fn_800430AC(0x104, 0x90, 0x18, 0x18, -1, (char*)(lbl_801FF118 + 0x38C));
        switch (CU32(&lbl_802261D8, 0x84)) { /* 0x80048DA8: jumptable_80208C04, 0..31 (cmplwi) */
        case 0:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    /* tutorial: el paso de la escena (GameCfg.sceneWork +0xC; jumptable_80208BC0, 0..16, cmplwi) */
                    switch (CU32(DP(u8, lbl_802261D8.sceneWork), 0xC)) {
                    case 0:
                        omt_line(buf, 0xB5C, 0xC0);
                        omt_line(buf, 0xB68, 0xD8);
                        break;
                    case 1:
                        omt_line(buf, 0xB78, 0xC0);
                        omt_line(buf, 0xB8C, 0xD8);
                        break;
                    case 2:
                        omt_line(buf, 0xBA0, 0xC0);
                        break;
                    case 3:
                        omt_line(buf, 0xBB0, 0xC0);
                        break;
                    case 4:
                        omt_line(buf, 0xBC0, 0xC0);
                        break;
                    case 5:
                        omt_line(buf, 0xBD0, 0xC0);
                        break;
                    case 6:
                        omt_line(buf, 0xBE4, 0xC0);
                        break;
                    case 7:
                        omt_line(buf, 0xBF0, 0xC0);
                        break;
                    case 8:
                        omt_line(buf, 0xBFC, 0xC0);
                        break;
                    case 9:
                        omt_line(buf, 0xC10, 0xC0);
                        break;
                    case 10:
                        omt_line(buf, 0xC24, 0xC0);
                        omt_line(buf, 0xC34, 0xD8);
                        omt_line(buf, 0xC48, 0xF0);
                        break;
                    case 11:
                        omt_line(buf, 0xC5C, 0xC0);
                        break;
                    case 12:
                        omt_line(buf, 0xC6C, 0xC0);
                        break;
                    case 13:
                        omt_line(buf, 0xC90, 0xC0);
                        break;
                    case 14:
                        omt_line(buf, 0xCA8, 0xC0);
                        break;
                    case 15:
                        omt_line(buf, 0xCB4, 0xC0);
                        break;
                    case 16:
                        omt_line(buf, 0xCC8, 0xC0);
                        break;
                    }
                }
            }
            break;
        case 1:
            switch (OMT_LV) {
            case 0:
                omt_line(buf, 0xCD8, 0xC0);
                break;
            case 1:
                omt_line(buf, 0xCE8, 0xC0);
                break;
            case 2:
                omt_line(buf, 0xD00, 0xC0);
                break;
            }
            break;
        case 2:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0xD34, 0xC0);
                }
            }
            break;
        case 3:
            if (OMT_LV != 0) {
                if (OMT_LV >= 0 && OMT_LV < 3) {
                    omt_line(buf, 0xD8C, 0xC0);
                    omt_line(buf, 0xDA8, 0xD8);
                }
            } else {
                omt_line(buf, 0xD60, 0xC0);
            }
            break;
        case 4:
            switch (OMT_LV) {
            case 0:
                omt_line(buf, 0xDCC, 0xC0);
                break;
            case 1:
                omt_line(buf, 0xDDC, 0xC0);
                break;
            case 2:
                omt_line(buf, 0xE04, 0xC0);
                break;
            }
            break;
        case 5:
            if (OMT_LV != 0) {
                if (OMT_LV >= 0 && OMT_LV < 3) {
                    omt_line(buf, 0xE5C, 0xC0);
                    omt_line(buf, 0xE78, 0xD8);
                }
            } else {
                omt_line(buf, 0xE3C, 0xC0);
            }
            break;
        case 6:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0xE98, 0xC0);
                    omt_line(buf, 0xEB0, 0xD8);
                    omt_line(buf, 0xED4, 0xF0);
                }
            }
            break;
        case 7:
            switch (OMT_LV) {
            case 0:
                omt_line(buf, 0xEF4, 0xC0);
                break;
            case 1:
                omt_line(buf, 0xEF4, 0xC0);
                omt_line(buf, 0xF10, 0xD8);
                break;
            case 2:
                omt_line(buf, 0xF3C, 0xC0);
                break;
            }
            break;
        case 8:
            if (OMT_LV != 0) {
                if (OMT_LV >= 0 && OMT_LV < 3) {
                    omt_line(buf, 0xF64, 0xC0);
                }
            } else {
                omt_line(buf, 0xDCC, 0xC0);
            }
            break;
        case 9:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0xF90, 0xC0);
                }
            }
            break;
        case 10:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0xFB4, 0xC0);
                }
            }
            break;
        case 11:
            switch (OMT_LV) {
            case 0:
                omt_line(buf, 0xFD4, 0xC0);
                omt_line(buf, 0xFE8, 0xD8);
                break;
            case 1:
                omt_line(buf, 0x1014, 0xC0);
                omt_line(buf, 0xFE8, 0xD8);
                break;
            case 2:
                omt_line(buf, 0x1038, 0xC0);
                omt_line(buf, 0xFE8, 0xD8);
                break;
            }
            break;
        case 12:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x1058, 0xC0);
                    omt_line(buf, 0x1070, 0xD8);
                }
            }
            break;
        case 13:
            if (OMT_LV != 0) {
                if (OMT_LV >= 0 && OMT_LV < 3) {
                    omt_line(buf, 0x10C8, 0xC0);
                    omt_line(buf, 0x10E8, 0xD8);
                }
            } else {
                omt_line(buf, 0x10A0, 0xC0);
            }
            break;
        case 14:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x1118, 0xC0);
                    omt_line(buf, 0x112C, 0xD8);
                    omt_line(buf, 0x1150, 0xF0);
                }
            }
            break;
        case 15:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x1178, 0xC0);
                    omt_line(buf, 0x11A0, 0xD8);
                }
            }
            break;
        case 16:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                if ((c = DP(u8, lbl_802261D8.chr[2])) != NULL && CS32(c, 0x1C) == 0xD && (CU32(c, 0) & 1)) {
                    omt_line(buf, 0x11C8, 0xC0);
                } else {
                    omt_line(buf, 0x11FC, 0xC0);
                }
            }
            break;
        case 17:
            switch (OMT_LV) {
            case 0:
                omt_line(buf, 0x1224, 0xC0);
                omt_line(buf, 0x1238, 0xD8);
                omt_line(buf, 0x1258, 0xF0);
                break;
            case 1:
                omt_line(buf, 0x1224, 0xC0);
                omt_line(buf, 0x1280, 0xD8);
                omt_line(buf, 0x1258, 0xF0);
                break;
            case 2:
                omt_line(buf, 0x1224, 0xC0);
                omt_line(buf, 0x12A8, 0xD8);
                omt_line(buf, 0x1258, 0xF0);
                break;
            }
            break;
        case 18:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x12D4, 0xC0);
                }
            }
            break;
        case 19:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x1304, 0xC0);
                    omt_line(buf, 0x1330, 0xD8);
                }
            }
            break;
        case 20:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x1118, 0xC0);
                    omt_line(buf, 0x1368, 0xD8);
                    omt_line(buf, 0x138C, 0xF0);
                }
            }
            break;
        case 21:
            switch (OMT_LV) {
            case 0:
                omt_line(buf, 0x13B0, 0xC0);
                break;
            case 1:
                omt_line(buf, 0x13E0, 0xC0);
                break;
            case 2:
                omt_line(buf, 0x1410, 0xC0);
                break;
            }
            break;
        case 22:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x1440, 0xC0);
                    omt_line(buf, 0x1464, 0xD8);
                }
            }
            break;
        case 23:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x1118, 0xC0);
                }
            }
            break;
        case 24:
            switch (OMT_LV) {
            case 0:
                omt_line(buf, 0x1490, 0xC0);
                break;
            case 1:
                omt_line(buf, 0x14C4, 0xC0);
                break;
            case 2:
                omt_line(buf, 0x14F8, 0xC0);
                break;
            }
            break;
        case 25:
            switch (OMT_LV) {
            case 0:
                omt_line(buf, 0x1528, 0xC0);
                break;
            case 1:
                omt_line(buf, 0x1528, 0xC0);
                omt_line(buf, 0xF10, 0xD8);
                break;
            case 2:
                omt_line(buf, 0x1548, 0xC0);
                break;
            }
            break;
        case 26:
            if (OMT_LV != 2) {
                if (OMT_LV < 2) {
                    if (OMT_LV < 0) {

                    } else {
                        omt_line(buf, 0x1574, 0xC0);
                    }
                }
            } else {
                omt_line(buf, 0x1574, 0xC0);
                omt_line(buf, 0x1594, 0xD8);
            }
            break;
        case 27:
            switch (OMT_LV) {
            case 0:
                omt_line(buf, 0x15C8, 0xC0);
                break;
            case 1:
                omt_line(buf, 0x15E8, 0xC0);
                break;
            case 2:
                omt_line(buf, 0x1608, 0xC0);
                break;
            }
            break;
        case 28:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x1628, 0xC0);
                }
            }
            break;
        case 29:
            if (OMT_LV != 0) {
                if (OMT_LV >= 0 && OMT_LV < 3) {
                    omt_line(buf, 0x1648, 0xC0);
                    omt_line(buf, 0x1690, 0xD8);
                }
            } else {
                omt_line(buf, 0x1648, 0xC0);
                omt_line(buf, 0x166C, 0xD8);
            }
            break;
        case 30:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x16AC, 0xC0);
                    omt_line(buf, 0x16C4, 0xD8);
                    omt_line(buf, 0x16EC, 0xF0);
                }
            }
            break;
        case 31:
            if (OMT_LV >= 0 && OMT_LV < 3) {
                {
                    omt_line(buf, 0x1224, 0xC0);
                    omt_line(buf, 0x1704, 0xD8);
                }
            }
            break;
        }
        /* 0x8004B040 */
        if (CU32(DP(u8, CU32(t, 0xC)), 0x28) & 0x300) {
            CS32(t, 4) = 0;
            CS32(t, 0) = 0xF0;
        }
        break;
    case 0xF0: /* 0x8004B064 */
        sound_queue_add(0x300, 6, 0x7F00, 0, 0);
        CS32(t, 0) = CS32(t, 0) + 1;
        /* fallthrough */
    case 0xF1: /* 0x8004B088 */
        CS32(t, 0) = -1;
        if (CU32(t, 8) != 0) CU8(DP(u8, CU32(t, 8)), 2) = 0xF9;
        GS(0x5C) = CS32(t, 4);
        TskFree(t);
        break;
    default:
        break;
    }
    return 0;
}
#undef OMT_LV
#undef DGD_PAD_HELD
#undef CU32
#undef CS32
#undef CU16
#undef CS16
#undef CU8
#undef SP_U32
#undef SP_S32
#undef PAUSE_VALUE
#undef PADW
#undef GS
#undef SCENE_FLAGS
#endif
