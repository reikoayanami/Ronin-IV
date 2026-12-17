/* RKO (27/09/26 15:49) — T5.39: trozo de m_game.c (0x8000B830-0x8000C978, G4NJDA): la tarea de partida que crea GAME_Main (fn_8000B830: máquina de estados por escenas), fn_8000C794 y GAME_UpdateTotalMatches. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void FPACK_Close__Fi();
void FPACK_OpenHead();
void HSD_Rand();
void SLIB_FdbSetAutoCache__FUi();
void TskFree();
void TskSendMsg();
void TskSetPrevMalloc();
void call_zz_8005d1d0_1();
void call_zz_8005d218_1();
void fn_8002AB2C();
void fn_8002AD30();
void fn_80031120();
void fn_8005D080();
void fn_8005D2F4();
void fn_8005D328();
void fn_8005D33C();
void fn_800704A4();
void fn_800710B0();
void fn_800849C0();
void fn_80084BB4();
void fn_80084C84();
void fn_80099DAC();
void fn_800E0C10();
void get_texture_by_id();
void init_tpl2();
extern u8 lbl_801FD840[];
extern u8 lbl_801FD854[];
extern u8 lbl_80209640[];
extern u8 lbl_80209684[];
extern u8 lbl_80222E70[];
extern u8 lbl_802231E8[];
extern u8 lbl_8022342C[];
extern u8 lbl_80224B58[];
extern u8 lbl_802261D8[];
void load_texture();
void memset();
void save_update_total_matches();
void seq_init_choice();
void seq_init_game00();
void set_loaded_texture_bytes();
void set_rgba();
void sound_queue_add();
void fn_8000B830();
void fn_8000C794();
void GAME_UpdateTotalMatches();

asm void fn_8000B830() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0xa4(r1)
    stmw r23, 0x7c(r1)
    mr r31, r3
    beq lbl_8000B86C
    clrlwi. r0, r4, 31
    beq lbl_8000B864
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r31)
    b lbl_8000C780
lbl_8000B864:
    li r3, 0x0
    b lbl_8000C780
lbl_8000B86C:
    lwz r3, 0x0(r31)
    cmpwi r3, 0xa
    beq lbl_8000C700
    bge lbl_8000B8AC
    cmpwi r3, 0x4
    beq lbl_8000BF5C
    bge lbl_8000B8A0
    cmpwi r3, 0x1
    beq lbl_8000C678
    bge lbl_8000C77C
    cmpwi r3, 0x0
    bge lbl_8000B8D4
    b lbl_8000C77C
lbl_8000B8A0:
    cmpwi r3, 0x9
    bge lbl_8000C6F4
    b lbl_8000C77C
lbl_8000B8AC:
    cmpwi r3, 0xf0
    beq lbl_8000C724
    bge lbl_8000B8C8
    cmpwi r3, 0xc
    beq lbl_8000C71C
    bge lbl_8000C77C
    b lbl_8000C70C
lbl_8000B8C8:
    cmpwi r3, 0xf2
    bge lbl_8000C77C
    b lbl_8000C730
lbl_8000B8D4:
    addi r3, r1, 0x5c
    li r4, -0x1
    li r5, 0x18
    bl memset
    addi r3, r1, 0x44
    li r4, 0x0
    li r5, 0x18
    bl memset
    lis r3, lbl_802261D8@ha
    li r5, 0x1
    addi r29, r3, lbl_802261D8@l
    li r4, 0x3
    li r3, 0x9f
    li r0, 0x0
    stw r5, 0x0(r29)
    stw r5, 0x14(r29)
    stw r4, 0x18(r29)
    stw r3, 0x98(r29)
    stw r0, 0x8(r29)
    bl HSD_Rand
    lis r4, 0x8081
    subi r0, r4, 0x7f7f
    mulhw r0, r0, r3
    add r0, r0, r3
    srawi r0, r0, 7
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0xff
    subf r0, r0, r3
    cmpwi r0, 0xa0
    bgt lbl_8000BBE8
    lis r3, lbl_80209640@ha
    addi r26, r3, lbl_80209640@l
lbl_8000B958:
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x21
    rlwinm r0, r0, 17, 15, 30
    lhax r23, r26, r0
    mr r3, r23
    bl call_zz_8005d1d0_1
    cmpwi r3, 0x0
    beq lbl_8000B958
    addi r28, r1, 0x5c
    lis r3, lbl_80209684@ha
    mr r27, r28
    li r24, 0x0
    addi r26, r3, lbl_80209684@l
lbl_8000B990:
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x2f
    rlwinm r0, r0, 17, 15, 30
    lhax r0, r26, r0
    stw r0, 0x0(r27)
    lwz r3, 0x0(r27)
    bl call_zz_8005d218_1
    cmpwi r3, 0x0
    beq lbl_8000B990
    mr r4, r28
    li r5, 0x1
    mtctr r24
    cmpwi r24, 0x0
    ble lbl_8000B9EC
lbl_8000B9CC:
    lwz r3, 0x0(r27)
    lwz r0, 0x0(r4)
    cmpw r3, r0
    bne lbl_8000B9E4
    li r5, 0x0
    b lbl_8000B9EC
lbl_8000B9E4:
    addi r4, r4, 0x4
    bdnz lbl_8000B9CC
lbl_8000B9EC:
    cmpwi r5, 0x0
    beq lbl_8000B990
    addi r24, r24, 0x1
    addi r27, r27, 0x4
    cmpwi r24, 0x6
    blt lbl_8000B990
    lis r4, lbl_802261D8@ha
    lwz r3, 0x5c(r1)
    addi r4, r4, lbl_802261D8@l
    stw r23, 0x80(r4)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x10c(r4)
    lwz r3, 0x60(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x110(r4)
    lwz r3, 0x64(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x114(r4)
    lwz r3, 0x68(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x118(r4)
    lwz r3, 0x6c(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x11c(r4)
    lwz r3, 0x70(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    lwz r8, 0x44(r1)
    addi r9, r4, lbl_802261D8@l
    lwz r7, 0x48(r1)
    lwz r6, 0x4c(r1)
    lwz r5, 0x50(r1)
    lwz r4, 0x54(r1)
    lwz r0, 0x58(r1)
    stw r3, 0x120(r9)
    lwz r3, 0x5c(r1)
    stw r8, 0x124(r9)
    stw r7, 0x128(r9)
    stw r6, 0x12c(r9)
    stw r5, 0x130(r9)
    stw r4, 0x134(r9)
    stw r0, 0x138(r9)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x1e4(r4)
    lwz r3, 0x64(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x1e8(r4)
    lwz r3, 0x6c(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x1ec(r4)
    lwz r3, 0x60(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x4a0(r4)
    lwz r3, 0x68(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x4a4(r4)
    lwz r3, 0x70(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    lwz r8, 0x44(r1)
    addi r9, r4, lbl_802261D8@l
    lwz r7, 0x4c(r1)
    lwz r6, 0x54(r1)
    lwz r5, 0x48(r1)
    lwz r4, 0x50(r1)
    lwz r0, 0x58(r1)
    stw r3, 0x4a8(r9)
    lwz r3, 0x5c(r1)
    stw r8, 0x1f0(r9)
    stw r7, 0x1f4(r9)
    stw r6, 0x1f8(r9)
    stw r5, 0x4ac(r9)
    stw r4, 0x4b0(r9)
    stw r0, 0x4b4(r9)
    bl fn_8005D328
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x1fc(r4)
    lwz r3, 0x64(r1)
    bl fn_8005D328
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x200(r4)
    lwz r3, 0x6c(r1)
    bl fn_8005D328
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x204(r4)
    lwz r3, 0x60(r1)
    bl fn_8005D328
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x4b8(r4)
    lwz r3, 0x68(r1)
    bl fn_8005D328
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x4bc(r4)
    lwz r3, 0x70(r1)
    bl fn_8005D328
    lwz r0, 0x8(r29)
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    oris r0, r0, 0x4000
    stw r3, 0x4c0(r4)
    stw r0, 0x8(r29)
    b lbl_8000BE84
lbl_8000BBE8:
    cmpwi r0, 0xd0
    bgt lbl_8000BD50
    lis r3, lbl_80209640@ha
    addi r26, r3, lbl_80209640@l
lbl_8000BBF8:
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x21
    rlwinm r0, r0, 17, 15, 30
    lhax r30, r26, r0
    mr r3, r30
    bl call_zz_8005d1d0_1
    cmpwi r3, 0x0
    beq lbl_8000BBF8
    addi r29, r1, 0x5c
    lis r3, lbl_80209684@ha
    mr r28, r29
    li r25, 0x0
    addi r26, r3, lbl_80209684@l
lbl_8000BC30:
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x2f
    rlwinm r0, r0, 17, 15, 30
    lhax r0, r26, r0
    stw r0, 0x0(r28)
    lwz r3, 0x0(r28)
    bl call_zz_8005d218_1
    cmpwi r3, 0x0
    beq lbl_8000BC30
    mr r27, r29
    li r24, 0x1
    li r23, 0x0
    b lbl_8000BC9C
lbl_8000BC68:
    lwz r3, 0x0(r28)
    lwz r4, 0x0(r27)
    cmpw r3, r4
    bne lbl_8000BC80
    li r24, 0x0
    b lbl_8000BCA4
lbl_8000BC80:
    bl fn_8005D080
    cmpwi r3, 0x0
    bne lbl_8000BC94
    li r24, 0x0
    b lbl_8000BCA4
lbl_8000BC94:
    addi r27, r27, 0x4
    addi r23, r23, 0x1
lbl_8000BC9C:
    cmpw r23, r25
    blt lbl_8000BC68
lbl_8000BCA4:
    cmpwi r24, 0x0
    beq lbl_8000BC30
    addi r25, r25, 0x1
    addi r28, r28, 0x4
    cmpwi r25, 0x4
    blt lbl_8000BC30
    lis r4, lbl_802261D8@ha
    lwz r3, 0x5c(r1)
    addi r4, r4, lbl_802261D8@l
    stw r30, 0x80(r4)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x10c(r4)
    lwz r3, 0x60(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x110(r4)
    lwz r3, 0x64(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x114(r4)
    lwz r3, 0x68(r1)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    lwz r6, 0x44(r1)
    addi r8, r4, lbl_802261D8@l
    li r7, 0x0
    lwz r5, 0x48(r1)
    lwz r4, 0x4c(r1)
    lwz r0, 0x50(r1)
    stw r3, 0x118(r8)
    stw r7, 0x11c(r8)
    stw r7, 0x120(r8)
    stw r6, 0x124(r8)
    stw r5, 0x128(r8)
    stw r4, 0x12c(r8)
    stw r0, 0x130(r8)
    stw r7, 0x134(r8)
    stw r7, 0x138(r8)
    b lbl_8000BE84
lbl_8000BD50:
    lis r3, lbl_80209640@ha
    addi r26, r3, lbl_80209640@l
lbl_8000BD58:
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x21
    rlwinm r0, r0, 17, 15, 30
    lhax r30, r26, r0
    mr r3, r30
    bl call_zz_8005d1d0_1
    cmpwi r3, 0x0
    beq lbl_8000BD58
    addi r29, r1, 0x5c
    lis r3, lbl_80209684@ha
    mr r28, r29
    li r25, 0x0
    addi r26, r3, lbl_80209684@l
lbl_8000BD90:
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x2f
    rlwinm r0, r0, 17, 15, 30
    lhax r0, r26, r0
    stw r0, 0x0(r28)
    lwz r3, 0x0(r28)
    bl call_zz_8005d218_1
    cmpwi r3, 0x0
    beq lbl_8000BD90
    mr r27, r29
    li r24, 0x1
    li r23, 0x0
    b lbl_8000BDFC
lbl_8000BDC8:
    lwz r3, 0x0(r28)
    lwz r4, 0x0(r27)
    cmpw r3, r4
    bne lbl_8000BDE0
    li r24, 0x0
    b lbl_8000BE04
lbl_8000BDE0:
    bl fn_8005D080
    cmpwi r3, 0x0
    bne lbl_8000BDF4
    li r24, 0x0
    b lbl_8000BE04
lbl_8000BDF4:
    addi r27, r27, 0x4
    addi r23, r23, 0x1
lbl_8000BDFC:
    cmpw r23, r25
    blt lbl_8000BDC8
lbl_8000BE04:
    cmpwi r24, 0x0
    beq lbl_8000BD90
    addi r25, r25, 0x1
    addi r28, r28, 0x4
    cmpwi r25, 0x2
    blt lbl_8000BD90
    lis r4, lbl_802261D8@ha
    lwz r3, 0x5c(r1)
    addi r4, r4, lbl_802261D8@l
    stw r30, 0x80(r4)
    bl fn_8005D33C
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x10c(r4)
    lwz r3, 0x60(r1)
    bl fn_8005D33C
    lis r5, lbl_802261D8@ha
    lwz r4, 0x44(r1)
    addi r6, r5, lbl_802261D8@l
    li r5, 0x0
    lwz r0, 0x48(r1)
    stw r3, 0x110(r6)
    stw r5, 0x114(r6)
    stw r5, 0x118(r6)
    stw r5, 0x11c(r6)
    stw r5, 0x120(r6)
    stw r4, 0x124(r6)
    stw r0, 0x128(r6)
    stw r5, 0x12c(r6)
    stw r5, 0x130(r6)
    stw r5, 0x134(r6)
    stw r5, 0x138(r6)
lbl_8000BE84:
    lis r3, lbl_802261D8@ha
    li r5, 0x0
    addi r4, r3, lbl_802261D8@l
    stw r5, 0x13c(r4)
    lwz r0, 0x10c(r4)
    cmpwi r0, 0x0
    ble lbl_8000BEA8
    addi r0, r5, 0x1
    stw r0, 0x13c(r4)
lbl_8000BEA8:
    addi r5, r4, 0x4
    lwz r0, 0x110(r4)
    cmpwi r0, 0x0
    ble lbl_8000BEC4
    lwz r3, 0x13c(r4)
    addi r0, r3, 0x1
    stw r0, 0x13c(r4)
lbl_8000BEC4:
    lwz r0, 0x110(r5)
    addi r5, r5, 0x4
    cmpwi r0, 0x0
    ble lbl_8000BEE0
    lwz r3, 0x13c(r4)
    addi r0, r3, 0x1
    stw r0, 0x13c(r4)
lbl_8000BEE0:
    lwz r0, 0x110(r5)
    addi r5, r5, 0x4
    cmpwi r0, 0x0
    ble lbl_8000BEFC
    lwz r3, 0x13c(r4)
    addi r0, r3, 0x1
    stw r0, 0x13c(r4)
lbl_8000BEFC:
    lwz r0, 0x110(r5)
    addi r5, r5, 0x4
    cmpwi r0, 0x0
    ble lbl_8000BF18
    lwz r3, 0x13c(r4)
    addi r0, r3, 0x1
    stw r0, 0x13c(r4)
lbl_8000BF18:
    lwz r0, 0x110(r5)
    cmpwi r0, 0x0
    ble lbl_8000BF30
    lwz r3, 0x13c(r4)
    addi r0, r3, 0x1
    stw r0, 0x13c(r4)
lbl_8000BF30:
    li r3, 0x2
    bl seq_init_choice
    li r4, 0x0
    lis r3, lbl_8022342C@ha
    stw r4, 0x8(r31)
    li r0, 0x4
    addi r3, r3, lbl_8022342C@l
    stw r4, 0xc(r31)
    stw r0, 0x0(r31)
    stw r4, 0x1f0(r3)
    b lbl_8000C77C
lbl_8000BF5C:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x1f0(r3)
    cmpwi r0, 0x0
    beq lbl_8000C77C
    lis r3, lbl_802261D8@ha
    li r4, 0x0
    addi r29, r3, lbl_802261D8@l
    stw r4, 0x40(r1)
    lwz r0, 0x13c(r29)
    cmpwi r0, 0x5
    blt lbl_8000C2EC
    li r0, 0x1
    addi r28, r29, 0x14c
    stw r4, 0x3fc(r29)
    mr r3, r28
    stw r0, 0x6b8(r29)
    bl fn_800E0C10
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x214(r4)
    addi r29, r4, 0x408
    mr r3, r29
    bl fn_800E0C10
    lis r4, lbl_802261D8@ha
    li r5, 0x4
    addi r30, r4, lbl_802261D8@l
    li r4, 0x3
    stw r3, 0x4d0(r30)
    li r0, 0x2
    lwz r3, 0x1f4(r30)
    stw r3, 0x8(r1)
    lwz r3, 0x200(r30)
    stw r3, 0xc(r1)
    lwz r3, 0x4a4(r30)
    stw r3, 0x10(r1)
    lwz r3, 0x4b0(r30)
    stw r3, 0x14(r1)
    lwz r3, 0x4bc(r30)
    stw r3, 0x18(r1)
    lwz r3, 0x1ec(r30)
    stw r3, 0x1c(r1)
    lwz r3, 0x1f8(r30)
    stw r3, 0x20(r1)
    lwz r3, 0x204(r30)
    stw r3, 0x24(r1)
    lwz r3, 0x4a8(r30)
    stw r3, 0x28(r1)
    lwz r3, 0x4b4(r30)
    stw r3, 0x2c(r1)
    lwz r3, 0x4c0(r30)
    stw r3, 0x30(r1)
    stw r5, 0x34(r1)
    stw r4, 0x38(r1)
    stw r0, 0x3c(r1)
    lwz r3, 0x80(r30)
    lwz r4, 0x1e4(r30)
    lwz r5, 0x1f0(r30)
    lwz r6, 0x1fc(r30)
    lwz r7, 0x4a0(r30)
    lwz r8, 0x4ac(r30)
    lwz r9, 0x4b8(r30)
    lwz r10, 0x1e8(r30)
    bl fn_80031120
    li r3, 0x0
    bl seq_init_game00
    li r6, 0x0
    li r5, 0x80
    stw r6, 0x8(r1)
    addi r0, r1, 0x40
    li r3, 0x0
    li r4, 0x0
    stw r5, 0xc(r1)
    li r5, 0x10
    li r8, 0x0
    li r9, 0x64
    stw r0, 0x10(r1)
    stw r6, 0x14(r1)
    lwz r6, 0x1e4(r30)
    lwz r7, 0x1f0(r30)
    lwz r10, 0x1fc(r30)
    bl fn_8002AB2C
    li r6, 0x0
    li r5, 0x80
    stw r6, 0x8(r1)
    addi r0, r1, 0x40
    li r3, 0x1
    li r4, 0x1
    stw r5, 0xc(r1)
    li r5, 0x10
    li r8, 0x0
    li r9, 0x64
    stw r0, 0x10(r1)
    stw r6, 0x14(r1)
    lwz r6, 0x4a0(r30)
    lwz r7, 0x4ac(r30)
    lwz r10, 0x4b8(r30)
    bl fn_8002AB2C
    li r6, 0x0
    li r5, 0x80
    stw r6, 0x8(r1)
    addi r0, r1, 0x40
    li r3, 0x0
    li r4, 0x2
    stw r5, 0xc(r1)
    li r5, 0x10
    li r8, 0x0
    li r9, 0x64
    stw r0, 0x10(r1)
    stw r6, 0x14(r1)
    lwz r6, 0x1e8(r30)
    lwz r7, 0x1f4(r30)
    lwz r10, 0x200(r30)
    bl fn_8002AD30
    li r6, 0x0
    li r5, 0x80
    stw r6, 0x8(r1)
    addi r0, r1, 0x40
    li r3, 0x1
    li r4, 0x3
    stw r5, 0xc(r1)
    li r5, 0x10
    li r8, 0x0
    li r9, 0x64
    stw r0, 0x10(r1)
    stw r6, 0x14(r1)
    lwz r6, 0x4a4(r30)
    lwz r7, 0x4b0(r30)
    lwz r10, 0x4bc(r30)
    bl fn_8002AD30
    li r6, 0x0
    li r5, 0x80
    stw r6, 0x8(r1)
    addi r0, r1, 0x40
    li r3, 0x0
    li r4, 0x4
    stw r5, 0xc(r1)
    li r5, 0x10
    li r8, 0x0
    li r9, 0x64
    stw r0, 0x10(r1)
    stw r6, 0x14(r1)
    lwz r6, 0x1ec(r30)
    lwz r7, 0x1f8(r30)
    lwz r10, 0x204(r30)
    bl fn_8002AD30
    li r6, 0x0
    li r5, 0x80
    stw r6, 0x8(r1)
    addi r0, r1, 0x40
    li r3, 0x1
    li r4, 0x5
    stw r5, 0xc(r1)
    li r5, 0x10
    li r8, 0x0
    li r9, 0x64
    stw r0, 0x10(r1)
    stw r6, 0x14(r1)
    lwz r6, 0x4a8(r30)
    lwz r7, 0x4b4(r30)
    lwz r10, 0x4c0(r30)
    bl fn_8002AD30
    lis r3, lbl_802261D8@ha
    li r6, 0x0
    addi r3, r3, lbl_802261D8@l
    li r5, 0x1
    lwz r7, 0x2220(r3)
    li r0, 0x2
    lwz r4, 0x2224(r3)
    stw r7, 0x180(r3)
    stw r4, 0x43c(r3)
    stw r6, 0x1e0(r3)
    stw r6, 0x49c(r3)
    stw r6, 0x18(r7)
    lwz r4, 0x2220(r3)
    stw r6, 0x9f8(r4)
    lwz r4, 0x2220(r3)
    stw r28, 0x34(r4)
    lwz r4, 0x2228(r3)
    stw r5, 0x9f8(r4)
    lwz r4, 0x2230(r3)
    stw r0, 0x9f8(r4)
    lwz r4, 0x2224(r3)
    stw r5, 0x18(r4)
    lwz r4, 0x2224(r3)
    stw r6, 0x9f8(r4)
    lwz r4, 0x2224(r3)
    stw r29, 0x34(r4)
    lwz r4, 0x222c(r3)
    stw r5, 0x9f8(r4)
    lwz r4, 0x2234(r3)
    stw r0, 0x9f8(r4)
    lwz r8, 0x2220(r3)
    lwz r7, 0x2228(r3)
    lwz r6, 0x2230(r3)
    lwz r5, 0x2224(r3)
    lwz r4, 0x222c(r3)
    lwz r0, 0x2234(r3)
    stw r8, 0x208(r3)
    stw r7, 0x20c(r3)
    stw r6, 0x210(r3)
    stw r5, 0x4c4(r3)
    stw r4, 0x4c8(r3)
    stw r0, 0x4cc(r3)
    lwz r0, 0x124(r8)
    ori r0, r0, 0x2
    stw r0, 0x124(r8)
    lwz r4, 0x2224(r3)
    lwz r0, 0x124(r4)
    ori r0, r0, 0x2
    stw r0, 0x124(r4)
    lwz r4, 0x2228(r3)
    lwz r0, 0x124(r4)
    ori r0, r0, 0x2
    stw r0, 0x124(r4)
    lwz r4, 0x222c(r3)
    lwz r0, 0x124(r4)
    ori r0, r0, 0x2
    stw r0, 0x124(r4)
    lwz r4, 0x2230(r3)
    lwz r0, 0x124(r4)
    ori r0, r0, 0x2
    stw r0, 0x124(r4)
    lwz r3, 0x2234(r3)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    b lbl_8000C650
lbl_8000C2EC:
    cmpwi r0, 0x3
    blt lbl_8000C50C
    lwz r3, 0x118(r29)
    bl fn_8005D2F4
    mr r26, r3
    lwz r3, 0x114(r29)
    bl fn_8005D2F4
    mr r27, r3
    lwz r3, 0x110(r29)
    bl fn_8005D2F4
    mr r28, r3
    lwz r3, 0x10c(r29)
    bl fn_8005D2F4
    lis r4, lbl_802261D8@ha
    mr r6, r3
    addi r30, r4, lbl_802261D8@l
    li r0, 0x2
    lwz r5, 0x12c(r30)
    li r4, -0x1
    mr r9, r28
    stw r5, 0x8(r1)
    stw r27, 0xc(r1)
    lwz r3, 0x118(r29)
    stw r3, 0x10(r1)
    lwz r3, 0x130(r30)
    stw r3, 0x14(r1)
    stw r26, 0x18(r1)
    stw r4, 0x1c(r1)
    stw r4, 0x20(r1)
    stw r4, 0x24(r1)
    stw r4, 0x28(r1)
    stw r4, 0x2c(r1)
    stw r4, 0x30(r1)
    stw r4, 0x34(r1)
    stw r0, 0x38(r1)
    stw r0, 0x3c(r1)
    lwz r3, 0x80(r30)
    lwz r4, 0x10c(r29)
    lwz r5, 0x124(r30)
    lwz r7, 0x110(r29)
    lwz r8, 0x128(r30)
    lwz r10, 0x114(r29)
    bl fn_80031120
    li r3, 0x0
    bl seq_init_game00
    lwz r3, 0x10c(r29)
    bl fn_8005D2F4
    li r6, 0x0
    mr r10, r3
    stw r6, 0x8(r1)
    li r4, 0x80
    addi r0, r1, 0x40
    li r3, 0x0
    stw r4, 0xc(r1)
    li r4, 0x0
    li r5, 0x10
    li r8, 0x0
    stw r0, 0x10(r1)
    li r9, 0x64
    stw r6, 0x14(r1)
    lwz r6, 0x10c(r29)
    lwz r7, 0x124(r30)
    bl fn_8002AB2C
    lwz r3, 0x110(r29)
    bl fn_8005D2F4
    li r6, 0x0
    mr r10, r3
    stw r6, 0x8(r1)
    li r4, 0x80
    addi r0, r1, 0x40
    li r3, 0x1
    stw r4, 0xc(r1)
    li r4, 0x1
    li r5, 0x10
    li r8, 0x0
    stw r0, 0x10(r1)
    li r9, 0x64
    stw r6, 0x14(r1)
    lwz r6, 0x110(r29)
    lwz r7, 0x128(r30)
    bl fn_8002AB2C
    lwz r3, 0x114(r29)
    bl fn_8005D2F4
    li r6, 0x0
    mr r10, r3
    stw r6, 0x8(r1)
    li r4, 0x80
    addi r0, r1, 0x40
    li r3, 0x2
    stw r4, 0xc(r1)
    li r4, 0x2
    li r5, 0x10
    li r8, 0x0
    stw r0, 0x10(r1)
    li r9, 0x64
    stw r6, 0x14(r1)
    lwz r6, 0x114(r29)
    lwz r7, 0x12c(r30)
    bl fn_8002AB2C
    lwz r3, 0x118(r29)
    bl fn_8005D2F4
    li r6, 0x0
    mr r10, r3
    stw r6, 0x8(r1)
    li r4, 0x80
    addi r0, r1, 0x40
    li r3, 0x3
    stw r4, 0xc(r1)
    li r4, 0x3
    li r5, 0x10
    li r8, 0x0
    stw r0, 0x10(r1)
    li r9, 0x64
    stw r6, 0x14(r1)
    lwz r6, 0x118(r29)
    lwz r7, 0x130(r30)
    bl fn_8002AB2C
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x2220(r4)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2224(r4)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2228(r4)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x222c(r4)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    b lbl_8000C650
lbl_8000C50C:
    lwz r3, 0x110(r29)
    bl fn_8005D2F4
    mr r30, r3
    lwz r3, 0x10c(r29)
    bl fn_8005D2F4
    li r7, -0x1
    lis r4, lbl_802261D8@ha
    stw r7, 0x8(r1)
    li r5, 0x1
    li r0, 0x2
    addi r28, r4, lbl_802261D8@l
    stw r7, 0xc(r1)
    mr r6, r3
    mr r9, r30
    li r10, -0x1
    stw r7, 0x10(r1)
    stw r7, 0x14(r1)
    stw r7, 0x18(r1)
    stw r7, 0x1c(r1)
    stw r7, 0x20(r1)
    stw r7, 0x24(r1)
    stw r7, 0x28(r1)
    stw r7, 0x2c(r1)
    stw r7, 0x30(r1)
    stw r7, 0x34(r1)
    stw r5, 0x38(r1)
    stw r0, 0x3c(r1)
    lwz r3, 0x80(r28)
    lwz r4, 0x10c(r29)
    lwz r5, 0x124(r28)
    lwz r7, 0x110(r29)
    lwz r8, 0x128(r28)
    bl fn_80031120
    li r3, 0x0
    bl seq_init_game00
    lwz r3, 0x10c(r29)
    bl fn_8005D2F4
    li r6, 0x0
    mr r10, r3
    stw r6, 0x8(r1)
    li r4, 0x80
    addi r0, r1, 0x40
    li r3, 0x0
    stw r4, 0xc(r1)
    li r4, 0x0
    li r5, 0x10
    li r8, 0x0
    stw r0, 0x10(r1)
    li r9, 0x64
    stw r6, 0x14(r1)
    lwz r6, 0x10c(r29)
    lwz r7, 0x124(r28)
    bl fn_8002AB2C
    lwz r3, 0x110(r29)
    bl fn_8005D2F4
    li r6, 0x0
    mr r10, r3
    stw r6, 0x8(r1)
    li r4, 0x80
    addi r0, r1, 0x40
    li r3, 0x1
    stw r4, 0xc(r1)
    li r4, 0x1
    li r5, 0x10
    li r8, 0x0
    stw r0, 0x10(r1)
    li r9, 0x64
    stw r6, 0x14(r1)
    lwz r6, 0x110(r29)
    lwz r7, 0x128(r28)
    bl fn_8002AB2C
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x2220(r4)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2224(r4)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
lbl_8000C650:
    li r0, 0x1
    lis r3, fn_8000C794@ha
    stw r0, 0x0(r31)
    addi r4, r3, fn_8000C794@l
    li r3, 0x5
    li r5, 0x10
    bl TskSetPrevMalloc
    li r0, 0x0
    stw r0, 0x0(r3)
    b lbl_8000C77C
lbl_8000C678:
    lwz r4, 0x8(r31)
    lis r3, lbl_802261D8@ha
    addi r0, r4, 0x1
    stw r0, 0x8(r31)
    lwz r0, lbl_802261D8@l(r3)
    andi. r0, r0, 0x81
    bne lbl_8000C77C
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    lwz r0, 0xc(r31)
    cmpwi r0, 0x1e
    ble lbl_8000C77C
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8000C77C
    li r0, 0x9
    lis r3, lbl_8022342C@ha
    stw r0, 0x0(r31)
    addi r4, r3, lbl_8022342C@l
    li r0, 0x3
    li r3, 0x1e
    stw r0, 0x44(r4)
    li r4, 0x100
    li r5, 0x0
    li r6, 0x1
    li r7, 0x7
    bl fn_80099DAC
    b lbl_8000C77C
lbl_8000C6F4:
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    b lbl_8000C77C
lbl_8000C700:
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    b lbl_8000C77C
lbl_8000C70C:
    addi r0, r3, 0x1
    li r3, 0x1
    stw r0, 0x0(r31)
    bl TskSendMsg
lbl_8000C71C:
    li r0, 0xf0
    stw r0, 0x0(r31)
lbl_8000C724:
    li r0, 0xf1
    stw r0, 0x0(r31)
    b lbl_8000C77C
lbl_8000C730:
    li r3, 0x203
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x44(r3)
    cmpwi r0, 0x3
    beq lbl_8000C764
    li r0, 0x1
    stw r0, 0x44(r3)
lbl_8000C764:
    lis r3, lbl_8022342C@ha
    li r0, -0x1
    addi r4, r3, lbl_8022342C@l
    mr r3, r31
    stw r0, 0x4c(r4)
    bl TskFree
lbl_8000C77C:
    li r3, 0x0
lbl_8000C780:
    lmw r23, 0x7c(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8000C794() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_8000C7D4
    clrlwi. r0, r4, 31
    beq lbl_8000C7CC
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r30)
    b lbl_8000C920
lbl_8000C7CC:
    li r3, 0x0
    b lbl_8000C920
lbl_8000C7D4:
    lwz r0, 0x0(r30)
    cmpwi r0, 0x1
    beq lbl_8000C85C
    bge lbl_8000C7F0
    cmpwi r0, 0x0
    bge lbl_8000C804
    b lbl_8000C91C
lbl_8000C7F0:
    cmpwi r0, 0xf2
    bge lbl_8000C91C
    cmpwi r0, 0xf0
    bge lbl_8000C8F0
    b lbl_8000C91C
lbl_8000C804:
    li r3, 0x1000
    bl SLIB_FdbSetAutoCache__FUi
    lis r3, lbl_801FD840@ha
    li r4, 0x0
    addi r3, r3, lbl_801FD840@l
    bl FPACK_OpenHead
    lis r4, lbl_801FD854@ha
    mr r31, r3
    addi r0, r4, lbl_801FD854@l
    li r4, 0x800
    mr r3, r0
    bl fn_800710B0
    li r4, 0x32
    bl load_texture
    mr r3, r31
    bl FPACK_Close__Fi
    li r3, 0x0
    bl SLIB_FdbSetAutoCache__FUi
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x0(r30)
    stw r0, 0xc(r30)
lbl_8000C85C:
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8000C91C
    lwz r3, 0xc(r30)
    addi r0, r3, 0x1
    stw r0, 0xc(r30)
    lwz r0, 0xc(r30)
    cmpwi r0, 0x1e
    ble lbl_8000C91C
    lis r3, 0x8889
    lwz r4, 0x24(r4)
    subi r0, r3, 0x7777
    mulhw r0, r0, r4
    add r0, r0, r4
    srawi r0, r0, 5
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0x3c
    subf r0, r0, r4
    cmpwi r0, 0x1e
    ble lbl_8000C91C
    li r3, 0x32
    li r4, 0x5
    bl init_tpl2
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    li r3, 0x140
    li r4, 0xf0
    bl fn_80084BB4
    li r3, -0x1
    bl set_rgba
    bl fn_800849C0
    b lbl_8000C91C
lbl_8000C8F0:
    li r3, 0x32
    bl get_texture_by_id
    cmplwi r3, 0x0
    beq lbl_8000C908
    li r4, 0x8
    bl fn_800704A4
lbl_8000C908:
    li r3, 0x0
    li r4, 0x32
    bl set_loaded_texture_bytes
    mr r3, r30
    bl TskFree
lbl_8000C91C:
    li r3, 0x0
lbl_8000C920:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void GAME_UpdateTotalMatches() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80224B58@ha
    lis r3, lbl_802231E8@ha
    stw r0, 0x14(r1)
    addi r5, r4, lbl_80224B58@l
    addi r3, r3, lbl_802231E8@l
    lwz r4, 0x160c(r5)
    lwz r3, 0x24(r3)
    addi r0, r4, 0x1
    stw r0, 0x160c(r5)
    bl save_update_total_matches
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (27/09/26 15:53) — T5.39: C del port del modo demo (attract), escrito desde el asm. */
#include <string.h>
#include "game/game.h"
#include "game/slib.h"
#include "game/tsk.h"

#define CFG32(o) (((gs32*)((u8*)&lbl_802261D8 + (o)))->v)
#define CHRP(o) DP(u8, ((gu32*)((u8*)&lbl_802261D8 + (o)))->v)
#define GS32(o) (((gs32*)((u8*)&lbl_8022342C + (o)))->v)
#define T32(o) (((gs32*)(t + (o)))->v)

extern gs16 lbl_80209640[0x22];     /* escenarios del modo demo */
extern gs16 lbl_80209684[0x46];     /* personajes del modo demo */
extern u8 lbl_80222E70[];           /* mando del juego 0 (+0x28 pulsados) */
extern u8 lbl_80224B58[];
extern u8 lbl_802231E8[];
extern char lbl_801FD840[], lbl_801FD854[];
u32 HSD_Rand(void);
s32 call_zz_8005d1d0_1(s32 stage);
s32 call_zz_8005d218_1(s32 chr);
s32 fn_8005D080(s32 a, s32 b);
s32 fn_8005D2F4(s32 c);
s32 fn_8005D328(s32 c);
s32 fn_8005D33C(s32 c);
void seq_init_choice(int i);
void seq_init_game00(void);   /* el asm carga r3 = 0 antes de llamarla, pero no lo lee */
s32 fn_800E0C10(void* p);
void fn_80031120(s32 a, s32 b, s32 c, s32 flags, s32 d, s32 e, s32 m1, s32 m2, s32 s0, s32 s1, s32 s2, s32 s3,
                 s32 s4, s32 s5, s32 s6, s32 s7, s32 s8, s32 s9, s32 s10, s32 s11, s32 s12, s32 f);
void* fn_8002AB2C(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                  s32 unk980, s32* cnt, s32 unkC);
void* fn_8002AD30(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                  s32 unk980, s32* cnt, s32 unkC);
void fn_80099DAC(s32 a, s32 b, s32 c, s32 d, s32 e);
void sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
void* fn_800710B0(char* path, u32 flags);
s32 load_texture(void* data, u16 id);
void* get_texture_by_id(u16 id);
int fn_800704A4(void* res, u32 types);
void set_loaded_texture_bytes(void* data, u16 id);
void init_tpl2(s32 id, u8 layer);
void fn_80084C84(s32 a, s32 b, s32 c);
void fn_80084BB4(s32 x, s32 y);
void set_rgba(u32 c);
void fn_800849C0(void);
void save_update_total_matches(s32 a, s32 b, void* p);
s32 fn_8000C794(u8* t, u32 msg);

static s32 demo_stage(void) {
    s16 s;

    do {
        s = lbl_80209640[((HSD_Rand() & 0xFFFF) * 0x21) >> 16].v;
    } while (call_zz_8005d1d0_1(s) == 0);
    return s;
}

/* n personajes distintos (y, si compat, compatibles entre sí) en c[] */
static void demo_chars(s32* c, s32 n, s32 compat) {
    s32 i, k;

    for (i = 0; i < n; i++) {
        s32 ok;

        do {
            do {
                c[i] = lbl_80209684[((HSD_Rand() & 0xFFFF) * 0x2F) >> 16].v;
            } while (call_zz_8005d218_1(c[i]) == 0);
            ok = 1;
            for (k = 0; k < i; k++) {
                if (c[i] == c[k] || (compat && fn_8005D080(c[i], c[k]) == 0)) {
                    ok = 0;
                    break;
                }
            }
        } while (!ok);
    }
}

/* tarea del modo demo: combate CPU contra CPU con personajes y escenario al azar hasta que se pulsa START */
s32 fn_8000B830(u8* t, u32 msg) {
    s32 st;

    if (msg != 0) {
        if (msg & 1) {
            T32(0) = 0xF0;
            return 1;
        }
        return 0;
    }
    st = T32(0);
    switch (st) {
    case 0: {
        s32 c[6], z[6], r, i;

        memset(c, 0xFF, sizeof(c));
        memset(z, 0, sizeof(z));
        CFG32(0x0) = 1;
        CFG32(0x14) = 1;
        CFG32(0x18) = 3;
        CFG32(0x98) = 0x9F;
        CFG32(0x8) = 0;
        r = (s32)HSD_Rand() % 255;
        if (r <= 0xA0) {   /* 3 contra 3 */
            s32 s = demo_stage();

            demo_chars(c, 6, 0);
            CFG32(0x80) = s;
            for (i = 0; i < 6; i++) CFG32(0x10C + i * 4) = fn_8005D33C(c[i]);
            for (i = 0; i < 6; i++) CFG32(0x124 + i * 4) = z[i];
            CFG32(0x1E4) = fn_8005D33C(c[0]);
            CFG32(0x1E8) = fn_8005D33C(c[2]);
            CFG32(0x1EC) = fn_8005D33C(c[4]);
            CFG32(0x4A0) = fn_8005D33C(c[1]);
            CFG32(0x4A4) = fn_8005D33C(c[3]);
            CFG32(0x4A8) = fn_8005D33C(c[5]);
            CFG32(0x1F0) = z[0];
            CFG32(0x1F4) = z[2];
            CFG32(0x1F8) = z[4];
            CFG32(0x4AC) = z[1];
            CFG32(0x4B0) = z[3];
            CFG32(0x4B4) = z[5];
            CFG32(0x1FC) = fn_8005D328(c[0]);
            CFG32(0x200) = fn_8005D328(c[2]);
            CFG32(0x204) = fn_8005D328(c[4]);
            CFG32(0x4B8) = fn_8005D328(c[1]);
            CFG32(0x4BC) = fn_8005D328(c[3]);
            CFG32(0x4C0) = fn_8005D328(c[5]);
            CFG32(0x8) |= 0x40000000;
        } else if (r <= 0xD0) {   /* 4 */
            s32 s = demo_stage();

            demo_chars(c, 4, 1);
            CFG32(0x80) = s;
            for (i = 0; i < 4; i++) CFG32(0x10C + i * 4) = fn_8005D33C(c[i]);
            CFG32(0x11C) = 0;
            CFG32(0x120) = 0;
            for (i = 0; i < 4; i++) CFG32(0x124 + i * 4) = z[i];
            CFG32(0x134) = 0;
            CFG32(0x138) = 0;
        } else {   /* 2 */
            s32 s = demo_stage();

            demo_chars(c, 2, 1);
            CFG32(0x80) = s;
            CFG32(0x10C) = fn_8005D33C(c[0]);
            CFG32(0x110) = fn_8005D33C(c[1]);
            for (i = 0x114; i <= 0x120; i += 4) CFG32(i) = 0;
            CFG32(0x124) = z[0];
            CFG32(0x128) = z[1];
            for (i = 0x12C; i <= 0x138; i += 4) CFG32(i) = 0;
        }
        CFG32(0x13C) = 0;
        for (i = 0; i < 6; i++) {
            if (CFG32(0x10C + i * 4) > 0) CFG32(0x13C) = CFG32(0x13C) + 1;
        }
        seq_init_choice(2);
        T32(8) = 0;
        T32(0xC) = 0;
        T32(0) = 4;
        GS32(0x1F0) = 0;
        break;
    }
    case 4: {
        s32 cnt = 0;   /* sp40: el contador que devuelven las altas (RAM del host: solo lo tocan en C) */

        if (GS32(0x1F0) == 0) break;
        if (CFG32(0x13C) >= 5) {
            u8* g = (u8*)&lbl_802261D8;
            s32 k;

            CFG32(0x3FC) = 0;
            CFG32(0x6B8) = 1;
            CFG32(0x214) = fn_800E0C10(g + 0x14C);
            CFG32(0x4D0) = fn_800E0C10(g + 0x408);
            fn_80031120(CFG32(0x80), CFG32(0x1E4), CFG32(0x1F0), CFG32(0x1FC), CFG32(0x4A0), CFG32(0x4AC),
                        CFG32(0x4B8), CFG32(0x1E8), CFG32(0x1F4), CFG32(0x200), CFG32(0x4A4), CFG32(0x4B0),
                        CFG32(0x4BC), CFG32(0x1EC), CFG32(0x1F8), CFG32(0x204), CFG32(0x4A8), CFG32(0x4B4),
                        CFG32(0x4C0), 4, 3, 2);
            seq_init_game00();
            fn_8002AB2C(0, 0, 0x10, CFG32(0x1E4), CFG32(0x1F0), 0, 0x64, CFG32(0x1FC), 0, 0x80, &cnt, 0);
            fn_8002AB2C(1, 1, 0x10, CFG32(0x4A0), CFG32(0x4AC), 0, 0x64, CFG32(0x4B8), 0, 0x80, &cnt, 0);
            fn_8002AD30(0, 2, 0x10, CFG32(0x1E8), CFG32(0x1F4), 0, 0x64, CFG32(0x200), 0, 0x80, &cnt, 0);
            fn_8002AD30(1, 3, 0x10, CFG32(0x4A4), CFG32(0x4B0), 0, 0x64, CFG32(0x4BC), 0, 0x80, &cnt, 0);
            fn_8002AD30(0, 4, 0x10, CFG32(0x1EC), CFG32(0x1F8), 0, 0x64, CFG32(0x204), 0, 0x80, &cnt, 0);
            fn_8002AD30(1, 5, 0x10, CFG32(0x4A8), CFG32(0x4B4), 0, 0x64, CFG32(0x4C0), 0, 0x80, &cnt, 0);
            /* equipo 0 = huecos 0, 2, 4 y equipo 1 = 1, 3, 5: líder, orden y datos de equipo */
            CFG32(0x180) = CFG32(0x2220);
            CFG32(0x43C) = CFG32(0x2224);
            CFG32(0x1E0) = 0;
            CFG32(0x49C) = 0;
            ((gs32*)(CHRP(0x2220) + 0x18))->v = 0;
            ((gs32*)(CHRP(0x2220) + 0x9F8))->v = 0;
            ((gu32*)(CHRP(0x2220) + 0x34))->v = GADDR(g + 0x14C);
            ((gs32*)(CHRP(0x2228) + 0x9F8))->v = 1;
            ((gs32*)(CHRP(0x2230) + 0x9F8))->v = 2;
            ((gs32*)(CHRP(0x2224) + 0x18))->v = 1;
            ((gs32*)(CHRP(0x2224) + 0x9F8))->v = 0;
            ((gu32*)(CHRP(0x2224) + 0x34))->v = GADDR(g + 0x408);
            ((gs32*)(CHRP(0x222C) + 0x9F8))->v = 1;
            ((gs32*)(CHRP(0x2234) + 0x9F8))->v = 2;
            CFG32(0x208) = CFG32(0x2220);
            CFG32(0x20C) = CFG32(0x2228);
            CFG32(0x210) = CFG32(0x2230);
            CFG32(0x4C4) = CFG32(0x2224);
            CFG32(0x4C8) = CFG32(0x222C);
            CFG32(0x4CC) = CFG32(0x2234);
            for (k = 0; k < 6; k++) ((gu32*)(CHRP(0x2220 + k * 4) + 0x124))->v |= 2;
        } else if (CFG32(0x13C) >= 3) {
            s32 f3 = fn_8005D2F4(CFG32(0x118)), f2 = fn_8005D2F4(CFG32(0x114)), f1 = fn_8005D2F4(CFG32(0x110));
            s32 f0 = fn_8005D2F4(CFG32(0x10C)), k;

            fn_80031120(CFG32(0x80), CFG32(0x10C), CFG32(0x124), f0, CFG32(0x110), CFG32(0x128), f1, CFG32(0x114),
                        CFG32(0x12C), f2, CFG32(0x118), CFG32(0x130), f3, -1, -1, -1, -1, -1, -1, -1, 2, 2);
            seq_init_game00();
            for (k = 0; k < 4; k++)
                fn_8002AB2C(k, k, 0x10, CFG32(0x10C + k * 4), CFG32(0x124 + k * 4), 0, 0x64,
                            fn_8005D2F4(CFG32(0x10C + k * 4)), 0, 0x80, &cnt, 0);
            for (k = 0; k < 4; k++) ((gu32*)(CHRP(0x2220 + k * 4) + 0x124))->v |= 2;
        } else {
            s32 f1 = fn_8005D2F4(CFG32(0x110)), f0 = fn_8005D2F4(CFG32(0x10C)), k;

            fn_80031120(CFG32(0x80), CFG32(0x10C), CFG32(0x124), f0, CFG32(0x110), CFG32(0x128), f1, -1, -1, -1, -1,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, 1, 2);
            seq_init_game00();
            for (k = 0; k < 2; k++)
                fn_8002AB2C(k, k, 0x10, CFG32(0x10C + k * 4), CFG32(0x124 + k * 4), 0, 0x64,
                            fn_8005D2F4(CFG32(0x10C + k * 4)), 0, 0x80, &cnt, 0);
            for (k = 0; k < 2; k++) ((gu32*)(CHRP(0x2220 + k * 4) + 0x124))->v |= 2;
        }
        T32(0) = 1;
        ((gu32*)TskSetPrevMalloc(5, GFNP(fn_8000C794), 0x10))->v = 0;
        break;
    }
    case 1:
        T32(8) = T32(8) + 1;
        if (!(CFG32(0x0) & 0x81)) {
            T32(0xC) = T32(0xC) + 1;
            if (T32(0xC) > 0x1E && (((gu32*)(lbl_80222E70 + 0x28))->v & 0x1000)) {   /* START */
                T32(0) = 9;
                GS32(0x44) = 3;
                fn_80099DAC(0x1E, 0x100, 0, 1, 7);
            }
        }
        break;
    case 9:
    case 0xA:
        T32(0) = st + 1;
        break;
    case 0xB:
        T32(0) = st + 1;
        TskSendMsg(1);
        /* fallthrough */
    case 0xC:
        T32(0) = 0xF0;
        /* fallthrough */
    case 0xF0:
        T32(0) = 0xF1;
        break;
    case 0xF1:
        sound_queue_add(0x203, 0, 0, 0, 0);
        if (GS32(0x44) != 3) GS32(0x44) = 1;
        GS32(0x4C) = -1;
        TskFree(t);
        break;
    }
    return 0;
}

/* «PRESS START» del modo demo: textura 0x32 del cmn, parpadeo cada segundo tras 30 frames */
s32 fn_8000C794(u8* t, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            T32(0) = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (T32(0)) {
    case 0: {
        int h;

        SLIB_FdbSetAutoCache(0x1000);
        h = FPACK_OpenHead(lbl_801FD840, 0);
        load_texture(fn_800710B0(lbl_801FD854, 0x800), 0x32);
        FPACK_Close(h);
        SLIB_FdbSetAutoCache(0);
        T32(0) = 1;
        T32(0xC) = 0;
    }
        /* fallthrough */
    case 1:
        if (!(CFG32(0x0) & 0x80)) {
            T32(0xC) = T32(0xC) + 1;
            if (T32(0xC) > 0x1E && CFG32(0x24) % 60 > 0x1E) {
                init_tpl2(0x32, 5);
                fn_80084C84(1, 0, 0);
                fn_80084BB4(0x140, 0xF0);
                set_rgba(0xFFFFFFFF);
                fn_800849C0();
            }
        }
        break;
    case 0xF0:
    case 0xF1: {
        void* tex = get_texture_by_id(0x32);

        if (tex != NULL) fn_800704A4(tex, 8);
        set_loaded_texture_bytes(NULL, 0x32);
        TskFree(t);
        break;
    }
    }
    return 0;
}

void GAME_UpdateTotalMatches(void) {
    gs32* n = (gs32*)(lbl_80224B58 + 0x160C);
    s32 old = n->v;

    n->v = old + 1;
    save_update_total_matches(((gs32*)(lbl_802231E8 + 0x24))->v, old, lbl_80224B58);
}
#endif
