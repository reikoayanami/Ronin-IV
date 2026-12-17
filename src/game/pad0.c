/* RKO (27/09/26 15:03) — RKO (27/09/26 15:03) — T5.36: trozo de la TU de mandos (0x80013A4C-0x800143AC, G4NJDA; lo sigue pad.c): vibración, lectura por frame de los 4 mandos desde HSD (lbl_80222EB0, 0x40 B cada uno; lbl_80222E70 = unión de los dos primeros), sticks → 4 direcciones por sectores, reset (A+B+X/Start 30 frames o botón de reset). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_PadFlushQueue();
void HSD_PadRenewCopyStatus();
void HSD_PadRenewMasterStatus();
void HSD_PadRumbleAdd();
void HSD_PadRumbleRemove();
void HSD_PadRumbleRemoveAll();
void OSGetResetSwitchState();
void atan2();
void fn_8000DEC4();
extern u8 lbl_802062C8[];
extern u8 lbl_802062E8[];
extern u8 lbl_80222E44[];
extern u8 lbl_80222E70[];
extern u8 lbl_80222EB0[];
extern u8 lbl_802231E8[];
extern u8 lbl_8022342C[];
extern u8 lbl_8024C7C0[];
extern u8 lbl_8024C7F4[];
extern u8 lbl_8024C904[];
extern u8 lbl_80276930[8];
extern u8 lbl_80276938[8];
extern u8 lbl_80276940[8];
extern u8 lbl_80276948[8];
extern u8 lbl_80277040[4];
extern u8 lbl_80277044[4];
extern const gf64 lbl_80277DC0;
extern const gf32 lbl_80277DC8;
extern const gf64 lbl_80277DD0;
extern const gf64 lbl_80277DD8;
extern const gf32 lbl_80277DE0;
extern const gf32 lbl_80277DE4;
extern const gf32 lbl_80277DE8;
extern const gf32 lbl_80277DEC;
extern const gf32 lbl_80277DF0;
extern const gf32 lbl_80277DF4;
extern const gf32 lbl_80277DF8;
extern const gf64 lbl_80277E00;
extern const gf64 lbl_80277E08;
extern const gf64 lbl_80277E10;
extern const gf64 lbl_80277E18;
void sound_queue_play();
void PadRumbleAdd();
void call_HSD_PadRumbleRemoveAll();
void set_rumble();
void handle_controller_inputs();
void handle_stick_movement();
void initialize_controllers();
void PadFlushQueue();
void fn_80014284();
void fn_80014358();

asm void PadRumbleAdd() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x4
    stw r0, 0x14(r1)
    bge lbl_80013B00
    lis r6, lbl_802231E8@ha
    slwi r0, r3, 1
    addi r6, r6, lbl_802231E8@l
    add r6, r6, r0
    lha r0, 0x1aa(r6)
    cmpwi r0, 0x0
    beq lbl_80013B00
    cmpwi r4, 0x2
    beq lbl_80013AD4
    bge lbl_80013A98
    cmpwi r4, 0x0
    beq lbl_80013AA4
    bge lbl_80013ABC
    b lbl_80013B00
lbl_80013A98:
    cmpwi r4, 0x4
    bge lbl_80013B00
    b lbl_80013AEC
lbl_80013AA4:
    clrlwi r3, r3, 24
    li r4, 0x0
    li r6, 0x0
    la r7, lbl_80276930(r13)
    bl HSD_PadRumbleAdd
    b lbl_80013B00
lbl_80013ABC:
    clrlwi r3, r3, 24
    li r4, 0x1
    li r6, 0x0
    la r7, lbl_80276938(r13)
    bl HSD_PadRumbleAdd
    b lbl_80013B00
lbl_80013AD4:
    clrlwi r3, r3, 24
    li r4, 0x2
    li r6, 0x0
    la r7, lbl_80276940(r13)
    bl HSD_PadRumbleAdd
    b lbl_80013B00
lbl_80013AEC:
    clrlwi r3, r3, 24
    li r4, 0x3
    li r6, 0x0
    la r7, lbl_80276948(r13)
    bl HSD_PadRumbleAdd
lbl_80013B00:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_HSD_PadRumbleRemoveAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl HSD_PadRumbleRemoveAll
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_rumble() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x4
    stw r0, 0x14(r1)
    bge lbl_80013B88
    cmpwi r4, 0x2
    beq lbl_80013B80
    bge lbl_80013B5C
    cmpwi r4, 0x0
    beq lbl_80013B80
    b lbl_80013B88
lbl_80013B5C:
    cmpwi r4, 0x4
    bge lbl_80013B88
    clrlwi r3, r3, 24
    li r4, 0x0
    li r5, 0xa
    li r6, 0x0
    la r7, lbl_80276930(r13)
    bl HSD_PadRumbleAdd
    b lbl_80013B88
lbl_80013B80:
    clrlwi r3, r3, 24
    bl HSD_PadRumbleRemove
lbl_80013B88:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void handle_controller_inputs() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x44(r1)
    addi r4, r3, lbl_8022342C@l
    stmw r26, 0x28(r1)
    lwz r3, 0x34(r4)
    addi r0, r3, 0x1
    stw r0, 0x34(r4)
    bl sound_queue_play
    bl fn_8000DEC4
    bl HSD_PadRenewMasterStatus
    bl HSD_PadRenewCopyStatus
    lis r4, lbl_80222E70@ha
    lis r3, lbl_80222EB0@ha
    addi r28, r4, lbl_80222E70@l
    li r0, 0x0
    addi r27, r3, lbl_80222EB0@l
    lis r5, lbl_8024C7C0@ha
    lis r4, lbl_8022342C@ha
    lis r3, lbl_8024C7F4@ha
    stw r0, 0x2c(r28)
    addi r29, r5, lbl_8024C7C0@l
    addi r30, r4, lbl_8022342C@l
    addi r31, r3, lbl_8024C7F4@l
    stw r0, 0x24(r28)
    li r26, 0x0
    stw r0, 0x28(r28)
    stw r0, 0x20(r28)
    stw r0, 0x38(r28)
lbl_80013C10:
    clrlwi r0, r26, 24
    mulli r4, r0, 0x44
    add r3, r31, r4
    lbz r0, 0x42(r3)
    extsb r0, r0
    stw r0, 0x38(r27)
    lwz r0, 0x38(r27)
    cmpwi r0, 0x0
    bne lbl_80013E0C
    lis r3, lbl_8024C904@ha
    lfs f0, lbl_80277DC8(r2)
    addi r0, r3, lbl_8024C904@l
    add r7, r0, r4
    lwz r0, 0xc(r7)
    lwz r4, 0x0(r7)
    stw r0, 0x20(r27)
    lwz r3, 0x8(r7)
    lwz r5, 0x24(r27)
    lwz r0, 0x10(r7)
    stw r5, 0x1c(r27)
    lfs f2, 0x30(r7)
    stw r4, 0x24(r27)
    lfs f1, 0x34(r7)
    stw r3, 0x28(r27)
    lfs f4, 0x20(r7)
    stw r0, 0x2c(r27)
    lfs f3, 0x24(r7)
    stfs f2, 0x14(r27)
    lfs f2, 0x28(r7)
    stfs f1, 0x18(r27)
    lfs f1, 0x2c(r7)
    stfs f4, 0x4(r27)
    stfs f3, 0x8(r27)
    stfs f2, 0xc(r27)
    stfs f1, 0x10(r27)
    lfs f1, 0x14(r27)
    fcmpo cr0, f1, f0
    ble lbl_80013CB4
    lwz r0, 0x24(r27)
    ori r0, r0, 0x40
    stw r0, 0x24(r27)
lbl_80013CB4:
    lfs f1, 0x18(r27)
    lfs f0, lbl_80277DC8(r2)
    fcmpo cr0, f1, f0
    ble lbl_80013CD0
    lwz r0, 0x24(r27)
    ori r0, r0, 0x20
    stw r0, 0x24(r27)
lbl_80013CD0:
    lbz r6, 0x15(r29)
    lis r5, 0x4330
    lbz r4, 0x18(r7)
    mr r3, r27
    lbz r0, 0x19(r7)
    extsb r6, r6
    extsb r4, r4
    stw r5, 0x8(r1)
    extsb r0, r0
    xoris r6, r6, 0x8000
    xoris r4, r4, 0x8000
    stw r6, 0xc(r1)
    xoris r0, r0, 0x8000
    lfd f4, lbl_80277DC0(r2)
    lfd f0, 0x8(r1)
    stw r4, 0x14(r1)
    fsubs f1, f0, f4
    lfs f2, 0x18(r29)
    stw r5, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0x1c(r1)
    fsubs f3, f0, f4
    stw r5, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f4, f0, f4
    bl handle_stick_movement
    lwz r3, 0x24(r27)
    cmpwi r26, 0x2
    lwz r0, 0x1c(r27)
    xor r0, r0, r3
    and r0, r3, r0
    stw r0, 0x28(r27)
    lwz r3, 0x1c(r27)
    lwz r0, 0x24(r27)
    xor r0, r3, r0
    and r0, r3, r0
    stw r0, 0x2c(r27)
    bge lbl_80013DA8
    lwz r5, 0x20(r28)
    lwz r4, 0x20(r27)
    lwz r3, 0x28(r28)
    lwz r0, 0x28(r27)
    or r7, r5, r4
    lwz r5, 0x24(r28)
    lwz r4, 0x24(r27)
    or r6, r3, r0
    lwz r3, 0x2c(r28)
    lwz r0, 0x2c(r27)
    or r4, r5, r4
    stw r7, 0x20(r28)
    or r0, r3, r0
    stw r6, 0x28(r28)
    stw r4, 0x24(r28)
    stw r0, 0x2c(r28)
lbl_80013DA8:
    lwz r3, 0x3c(r27)
    cmpwi r3, 0x0
    blt lbl_80013DF4
    lwz r0, 0x24(r27)
    andi. r0, r0, 0x1600
    cmplwi r0, 0x1600
    bne lbl_80013DE8
    addi r0, r3, 0x1
    stw r0, 0x3c(r27)
    lwz r0, 0x3c(r27)
    cmpwi r0, 0x1e
    ble lbl_80013E58
    lwz r0, 0xc74(r30)
    ori r0, r0, 0x10
    stw r0, 0xc74(r30)
    b lbl_80013E58
lbl_80013DE8:
    li r0, 0x0
    stw r0, 0x3c(r27)
    b lbl_80013E58
lbl_80013DF4:
    lwz r0, 0x24(r27)
    andi. r0, r0, 0x1600
    bne lbl_80013E58
    li r0, 0x0
    stw r0, 0x3c(r27)
    b lbl_80013E58
lbl_80013E0C:
    li r0, 0x0
    li r3, -0x1
    stw r0, 0x3c(r27)
    lfs f0, lbl_80277DC8(r2)
    stw r0, 0x34(r27)
    stw r0, 0x30(r27)
    stw r0, 0x2c(r27)
    stw r0, 0x24(r27)
    stw r0, 0x28(r27)
    stw r0, 0x20(r27)
    stw r0, 0x1c(r27)
    stw r0, 0x0(r27)
    stfs f0, 0x10(r27)
    stfs f0, 0xc(r27)
    stfs f0, 0x8(r27)
    stfs f0, 0x4(r27)
    stfs f0, 0x18(r27)
    stw r3, 0x38(r28)
    stfs f0, 0x14(r27)
lbl_80013E58:
    addi r26, r26, 0x1
    addi r27, r27, 0x40
    cmpwi r26, 0x4
    blt lbl_80013C10
    lwz r0, 0xc74(r30)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80013E90
    bl OSGetResetSwitchState
    cmpwi r3, 0x0
    bne lbl_80013EA8
    lwz r0, 0xc74(r30)
    ori r0, r0, 0x10
    stw r0, 0xc74(r30)
    b lbl_80013EA8
lbl_80013E90:
    bl OSGetResetSwitchState
    cmpwi r3, 0x0
    beq lbl_80013EA8
    lwz r0, 0xc74(r30)
    ori r0, r0, 0x8
    stw r0, 0xc74(r30)
lbl_80013EA8:
    lmw r26, 0x28(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void handle_stick_movement() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    fmuls f1, f4, f4
    lfs f0, lbl_80277DC8(r2)
    fmr f30, f2
    mr r31, r3
    fmadds f31, f3, f3, f1
    fcmpo cr0, f31, f0
    ble lbl_80013F44
    frsqrte f1, f31
    lfd f5, lbl_80277DD0(r2)
    lfd f2, lbl_80277DD8(r2)
    fmul f0, f1, f1
    fmul f1, f5, f1
    fnmsub f0, f31, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f5, f1
    fnmsub f0, f31, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f5, f1
    fnmsub f0, f31, f0, f2
    fmul f0, f1, f0
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f31, 0x8(r1)
lbl_80013F44:
    lfs f0, lbl_80277DC8(r2)
    fcmpu cr0, f0, f3
    bne lbl_80013F6C
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne lbl_80013F64
    lfs f3, lbl_80277DE0(r2)
    b lbl_80013F7C
lbl_80013F64:
    lfs f3, lbl_80277DE4(r2)
    b lbl_80013F7C
lbl_80013F6C:
    fmr f1, f4
    fmr f2, f3
    bl atan2
    frsp f3, f1
lbl_80013F7C:
    fctiwz f1, f31
    lwz r0, 0x30(r31)
    lis r3, 0x4330
    lfs f2, lbl_80277DE8(r2)
    xoris r4, r0, 0x8000
    lfs f0, lbl_80277DEC(r2)
    stfd f1, 0x18(r1)
    fcmpo cr0, f31, f0
    lfd f1, lbl_80277DC0(r2)
    fmuls f2, f2, f30
    lwz r0, 0x1c(r1)
    stw r4, 0x14(r1)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0x30(r31)
    fsubs f0, f0, f1
    lwz r0, 0x24(r31)
    rlwinm r0, r0, 0, 16, 11
    fsubs f1, f31, f0
    stw r0, 0x24(r31)
    bge lbl_80013FE0
    lwz r0, 0x0(r31)
    clrrwi r0, r0, 1
    stw r0, 0x0(r31)
    b lbl_80014104
lbl_80013FE0:
    lfs f0, lbl_80277DF0(r2)
    fcmpo cr0, f1, f0
    bge lbl_80013FFC
    lwz r0, 0x0(r31)
    clrrwi r0, r0, 1
    stw r0, 0x0(r31)
    b lbl_80014104
lbl_80013FFC:
    lfs f0, lbl_80277DF4(r2)
    fcmpo cr0, f31, f0
    ble lbl_80014014
    lwz r0, 0x0(r31)
    ori r0, r0, 0x1
    stw r0, 0x0(r31)
lbl_80014014:
    lfs f0, lbl_80277DF8(r2)
    fcmpo cr0, f1, f0
    ble lbl_8001402C
    lwz r0, 0x0(r31)
    ori r0, r0, 0x1
    stw r0, 0x0(r31)
lbl_8001402C:
    lwz r0, 0x0(r31)
    clrlwi. r0, r0, 31
    beq lbl_80014104
    lfd f0, lbl_80277E00(r2)
    fadd f0, f0, f2
    fcmpo cr0, f3, f0
    bge lbl_80014054
    lwz r0, 0x24(r31)
    oris r0, r0, 0x4
    stw r0, 0x24(r31)
lbl_80014054:
    lfd f0, lbl_80277E00(r2)
    fsub f0, f0, f2
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_80014088
    lfd f0, lbl_80277E08(r2)
    fadd f0, f0, f2
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80014088
    lwz r0, 0x24(r31)
    oris r0, r0, 0x2
    stw r0, 0x24(r31)
lbl_80014088:
    lfd f0, lbl_80277E08(r2)
    fsub f0, f0, f2
    fcmpo cr0, f3, f0
    ble lbl_800140B4
    lfd f0, lbl_80277E10(r2)
    fadd f0, f0, f2
    fcmpo cr0, f3, f0
    bge lbl_800140B4
    lwz r0, 0x24(r31)
    oris r0, r0, 0x8
    stw r0, 0x24(r31)
lbl_800140B4:
    lfd f0, lbl_80277E10(r2)
    fsub f0, f0, f2
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_800140E8
    lfd f0, lbl_80277E18(r2)
    fadd f0, f0, f2
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_800140E8
    lwz r0, 0x24(r31)
    oris r0, r0, 0x1
    stw r0, 0x24(r31)
lbl_800140E8:
    lfd f0, lbl_80277E18(r2)
    fsub f0, f0, f2
    fcmpo cr0, f3, f0
    ble lbl_80014104
    lwz r0, 0x24(r31)
    oris r0, r0, 0x4
    stw r0, 0x24(r31)
lbl_80014104:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lwz r0, 0x54(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void initialize_controllers() {
    nofralloc
    lis r3, lbl_80222EB0@ha
    lis r4, lbl_80222E70@ha
    addi r3, r3, lbl_80222EB0@l
    li r0, 0x0
    stw r0, 0x3c(r3)
    addi r4, r4, lbl_80222E70@l
    lfs f0, lbl_80277DC8(r2)
    stw r0, 0x34(r3)
    stw r0, 0x30(r3)
    stw r0, 0x2c(r3)
    stw r0, 0x24(r3)
    stw r0, 0x28(r3)
    stw r0, 0x20(r3)
    stw r0, 0x1c(r3)
    stw r0, 0x0(r3)
    stfs f0, 0x18(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x8(r3)
    stfs f0, 0x4(r3)
    stfs f0, 0x10(r3)
    stfs f0, 0xc(r3)
    stw r0, 0x7c(r3)
    stw r0, 0x74(r3)
    stw r0, 0x70(r3)
    stw r0, 0x6c(r3)
    stw r0, 0x64(r3)
    stw r0, 0x68(r3)
    stw r0, 0x60(r3)
    stw r0, 0x5c(r3)
    stw r0, 0x40(r3)
    stfs f0, 0x58(r3)
    stfs f0, 0x54(r3)
    stfs f0, 0x48(r3)
    stfs f0, 0x44(r3)
    stfs f0, 0x50(r3)
    stfs f0, 0x4c(r3)
    stw r0, 0xbc(r3)
    stw r0, 0xb4(r3)
    stw r0, 0xb0(r3)
    stw r0, 0xac(r3)
    stw r0, 0xa4(r3)
    stw r0, 0xa8(r3)
    stw r0, 0xa0(r3)
    stw r0, 0x9c(r3)
    stw r0, 0x80(r3)
    stfs f0, 0x98(r3)
    stfs f0, 0x94(r3)
    stfs f0, 0x88(r3)
    stfs f0, 0x84(r3)
    stfs f0, 0x90(r3)
    stfs f0, 0x8c(r3)
    stw r0, 0xfc(r3)
    stw r0, 0xf4(r3)
    stw r0, 0xf0(r3)
    stw r0, 0xec(r3)
    stw r0, 0xe4(r3)
    stw r0, 0xe8(r3)
    stw r0, 0xe0(r3)
    stw r0, 0xdc(r3)
    stw r0, 0xc0(r3)
    stfs f0, 0xd8(r3)
    stfs f0, 0xd4(r3)
    stfs f0, 0xc8(r3)
    stfs f0, 0xc4(r3)
    stfs f0, 0xd0(r3)
    stfs f0, 0xcc(r3)
    stw r0, 0x2c(r4)
    stw r0, 0x24(r4)
    stw r0, 0x28(r4)
    stw r0, 0x20(r4)
    stw r0, 0x1c(r4)
    stfs f0, 0x18(r4)
    stfs f0, 0x14(r4)
    stfs f0, 0x8(r4)
    stfs f0, 0x4(r4)
    stfs f0, 0x10(r4)
    stfs f0, 0xc(r4)
    blr
}

asm void PadFlushQueue() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x1
    stw r0, 0x14(r1)
    bl HSD_PadFlushQueue
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80014284() {
    nofralloc
    mr. r8, r3
    lwz r3, lbl_80277040(r13)
    bne lbl_80014294
    lwz r8, lbl_80277044(r13)
lbl_80014294:
    cmplwi r8, 0x1
    bne lbl_800142A8
    lis r4, lbl_802062C8@ha
    addi r0, r4, lbl_802062C8@l
    mr r8, r0
lbl_800142A8:
    cmplwi r8, 0x2
    bne lbl_800142BC
    lis r4, lbl_802062E8@ha
    addi r0, r4, lbl_802062E8@l
    mr r8, r0
lbl_800142BC:
    cmplwi r8, 0x3
    bne lbl_800142D0
    lis r4, lbl_80222E44@ha
    addi r0, r4, lbl_80222E44@l
    mr r8, r0
lbl_800142D0:
    stw r8, lbl_80277040(r13)
    lis r4, lbl_8024C7C0@ha
    addi r5, r4, lbl_8024C7C0@l
    lwz r4, 0x4(r8)
    lwz r0, 0x0(r8)
    stw r0, 0xc(r5)
    stw r4, 0x10(r5)
    lbz r4, 0x9(r8)
    lfs f0, 0xc(r8)
    lbz r0, 0x8(r8)
    stb r0, 0x14(r5)
    stb r4, 0x15(r5)
    stfs f0, 0x18(r5)
    lbz r7, 0x13(r8)
    lbz r6, 0x12(r8)
    lbz r4, 0x11(r8)
    lbz r0, 0x10(r8)
    stb r0, 0x1c(r5)
    stb r4, 0x1d(r5)
    stb r6, 0x1e(r5)
    stb r7, 0x1f(r5)
    lbz r0, 0x14(r8)
    stb r0, 0x26(r5)
    lbz r6, 0x1b(r8)
    lbz r4, 0x1a(r8)
    lbz r0, 0x19(r8)
    stb r0, 0x20(r5)
    stb r4, 0x21(r5)
    stb r6, 0x22(r5)
    lbz r0, 0x1c(r8)
    stb r0, 0x27(r5)
    lbz r0, 0x1d(r8)
    stb r0, 0x29(r5)
    blr
}

asm void fn_80014358() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x1
    stw r0, 0x14(r1)
    bne lbl_80014374
    lis r3, lbl_802062C8@ha
    addi r3, r3, lbl_802062C8@l
lbl_80014374:
    cmplwi r3, 0x2
    bne lbl_80014384
    lis r3, lbl_802062E8@ha
    addi r3, r3, lbl_802062E8@l
lbl_80014384:
    cmplwi r3, 0x3
    bne lbl_80014394
    lis r3, lbl_80222E44@ha
    addi r3, r3, lbl_80222E44@l
lbl_80014394:
    stw r3, lbl_80277044(r13)
    bl fn_80014284
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
#include <math.h>
#include "guest/ppcfp.h"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CF32(c, o) (((gf32*)((u8*)(c) + (o)))->v)
extern u8 lbl_80222EB0[];           /* 4 mandos del juego (0x40 B) */
extern u8 lbl_80222E70[];           /* unión de los mandos 0 y 1 */
extern u8 lbl_8022342C[];           /* estado del juego (+0x34 contador de sonido, +0xC74 flags de reset) */
extern u8 lbl_8024C7C0[];           /* parámetros de los mandos de HSD (+0x15 anchura de sector, +0x18 escala) */
extern u8 lbl_8024C7F4[];           /* estado maestro de HSD (0x44 B por mando; +0x42 error) */
extern u8 lbl_8024C904[];           /* estado copiado de HSD (0x44 B por mando) */
extern gf32 lbl_80277DC8;           /* 0.0 */
extern gf64 lbl_80277DD0, lbl_80277DD8;   /* 0.5, 3.0 (Newton) */
extern gf32 lbl_80277DE0, lbl_80277DE4, lbl_80277DE8, lbl_80277DEC, lbl_80277DF0, lbl_80277DF4, lbl_80277DF8;
extern gf64 lbl_80277E00, lbl_80277E08, lbl_80277E10, lbl_80277E18;   /* ±3π/4, ±π/4 */
void sound_queue_play(s32 n);   /* RKO (21/10/26 19:28) — T5.71 s2 (entrada): protoxtu — la definición (sound_q.c) lee solo r3; el r4 del asm es la base del stw */
void fn_8000DEC4(void);
void HSD_PadRenewMasterStatus(void);
void HSD_PadRenewCopyStatus(void);
s32 OSGetResetSwitchState(void);
void HSD_PadFlushQueue(int mode);
/* RKO (21/10/26 22:35) — T5.72 (herramientas): el atan2 de MSL del DOL, bit a bit (port/src/os/msl_math.c), en lugar del de la
 * libm del host, que solo coincidía tras el frsp y no en todas las plataformas (ADR 005) */
f64 msl_atan2(f64 y, f64 x);

/* stick → magnitud (+0x30), bit 1 de +0x0 = inclinado (con histéresis) y direcciones en +0x24 por sectores
 * RKO (16/10/26 18:18) — T5.68 (personajes): corregido desde el asm. La media anchura de sector es 0.5·scale
 * (`fmuls f2, 0.5, f30`, con f30 = el 2.º float); el 1.º (k, la anchura en grados de lbl_8024C7C0+0x15 = 40) llega
 * en f1 y el asm lo pisa sin leerlo (`fmuls f1, f4, f4`). Con 0.5·k·scale (12,2 rad) cualquier inclinación del stick
 * encendía las cuatro direcciones 0xF0000: en los menús toda dirección era «siguiente» y en combate el personaje
 * recibía arriba+abajo+izquierda+derecha. Además, la coma flotante con ppcfp.h (fmuls/fsubs/fctiwz/frsp). */
void handle_stick_movement(u8* p, f32 k, f32 scale, f32 x, f32 y) {
    f32 mag = PPC_FMADDS(x, x, PPC_FMULS(y, y));
    f32 ang, w, d;
    s32 prev;

    (void)k;   /* el asm no lo lee */

    if (mag > lbl_80277DC8.v) { /* sqrtf en línea de MSL */
        f64 r = PPC_FRSQRTE(mag), t;
        int n;

        for (n = 0; n < 3; n++) {
            t = r * r;
            r = lbl_80277DD0.v * r;
            t = -PPC_FMSUB(mag, t, lbl_80277DD8.v);
            r = r * t;
        }
        mag = PPC_FRSP(mag * r);
    }
    if (lbl_80277DC8.v == x) {
        ang = y >= lbl_80277DC8.v ? lbl_80277DE0.v : lbl_80277DE4.v;
    } else {
        ang = PPC_FRSP(msl_atan2(y, x));   /* atan2 de MSL (T5.72: msl_math.c, ya no la libm del host) */
    }
    prev = CS32(p, 0x30);
    w = PPC_FMULS(lbl_80277DE8.v, scale);
    CS32(p, 0x30) = PPC_FCTIWZ(mag);
    d = PPC_FSUBS(mag, (f32)prev);
    CU32(p, 0x24) &= 0xFFF0FFFF;
    if (mag < lbl_80277DEC.v || d < lbl_80277DF0.v) {
        CU32(p, 0x0) &= ~1;
        return;
    }
    if (mag > lbl_80277DF4.v) CU32(p, 0x0) |= 1;
    if (d > lbl_80277DF8.v) CU32(p, 0x0) |= 1;
    if (!(CU32(p, 0x0) & 1)) return;
    if ((f64)ang < lbl_80277E00.v + w) CU32(p, 0x24) |= 0x40000;
    if ((f64)ang >= lbl_80277E00.v - w && (f64)ang <= lbl_80277E08.v + w) CU32(p, 0x24) |= 0x20000;
    if ((f64)ang > lbl_80277E08.v - w && (f64)ang < lbl_80277E10.v + w) CU32(p, 0x24) |= 0x80000;
    if ((f64)ang >= lbl_80277E10.v - w && (f64)ang <= lbl_80277E18.v + w) CU32(p, 0x24) |= 0x10000;
    if ((f64)ang > lbl_80277E18.v - w) CU32(p, 0x24) |= 0x40000;
}

/* lectura por frame de los 4 mandos (botones, pulsados, soltados, gatillos, sticks) y del reset */
void handle_controller_inputs(void) {
    s32 i;
    s32 n = CS32(lbl_8022342C, 0x34);

    CS32(lbl_8022342C, 0x34) = n + 1;
    sound_queue_play(n);
    fn_8000DEC4();
    HSD_PadRenewMasterStatus();
    HSD_PadRenewCopyStatus();
    CU32(lbl_80222E70, 0x2C) = 0;
    CU32(lbl_80222E70, 0x24) = 0;
    CU32(lbl_80222E70, 0x28) = 0;
    CU32(lbl_80222E70, 0x20) = 0;
    CS32(lbl_80222E70, 0x38) = 0;
    for (i = 0; i < 4; i++) {
        u8* p = lbl_80222EB0 + i * 0x40;

        CS32(p, 0x38) = (s8)lbl_8024C7F4[i * 0x44 + 0x42];
        if (CS32(p, 0x38) == 0) {
            u8* h = lbl_8024C904 + i * 0x44;

            CU32(p, 0x20) = CU32(h, 0xC);
            CU32(p, 0x1C) = CU32(p, 0x24);
            CU32(p, 0x24) = CU32(h, 0x0);
            CU32(p, 0x28) = CU32(h, 0x8);
            CU32(p, 0x2C) = CU32(h, 0x10);
            CF32(p, 0x14) = CF32(h, 0x30);
            CF32(p, 0x18) = CF32(h, 0x34);
            CF32(p, 0x4) = CF32(h, 0x20);
            CF32(p, 0x8) = CF32(h, 0x24);
            CF32(p, 0xC) = CF32(h, 0x28);
            CF32(p, 0x10) = CF32(h, 0x2C);
            if (CF32(p, 0x14) > lbl_80277DC8.v) CU32(p, 0x24) |= 0x40;
            if (CF32(p, 0x18) > lbl_80277DC8.v) CU32(p, 0x24) |= 0x20;
            handle_stick_movement(p, (f32)(s8)lbl_8024C7C0[0x15], CF32(lbl_8024C7C0, 0x18), (f32)(s8)h[0x18],
                                  (f32)(s8)h[0x19]);
            CU32(p, 0x28) = CU32(p, 0x24) & (CU32(p, 0x1C) ^ CU32(p, 0x24));
            CU32(p, 0x2C) = CU32(p, 0x1C) & (CU32(p, 0x1C) ^ CU32(p, 0x24));
            if (i < 2) {
                CU32(lbl_80222E70, 0x20) |= CU32(p, 0x20);
                CU32(lbl_80222E70, 0x28) |= CU32(p, 0x28);
                CU32(lbl_80222E70, 0x24) |= CU32(p, 0x24);
                CU32(lbl_80222E70, 0x2C) |= CU32(p, 0x2C);
            }
            if (CS32(p, 0x3C) >= 0) {
                if ((CU32(p, 0x24) & 0x1600) == 0x1600) {
                    CS32(p, 0x3C)++;
                    if (CS32(p, 0x3C) > 0x1E) CU32(lbl_8022342C, 0xC74) |= 0x10;
                } else {
                    CS32(p, 0x3C) = 0;
                }
            } else if (!(CU32(p, 0x24) & 0x1600)) {
                CS32(p, 0x3C) = 0;
            }
        } else {
            CS32(p, 0x3C) = 0;
            CS32(p, 0x34) = 0;
            CS32(p, 0x30) = 0;
            CU32(p, 0x2C) = 0;
            CU32(p, 0x24) = 0;
            CU32(p, 0x28) = 0;
            CU32(p, 0x20) = 0;
            CU32(p, 0x1C) = 0;
            CU32(p, 0x0) = 0;
            CF32(p, 0x10) = lbl_80277DC8.v;
            CF32(p, 0xC) = lbl_80277DC8.v;
            CF32(p, 0x8) = lbl_80277DC8.v;
            CF32(p, 0x4) = lbl_80277DC8.v;
            CF32(p, 0x18) = lbl_80277DC8.v;
            CS32(lbl_80222E70, 0x38) = -1;
            CF32(p, 0x14) = lbl_80277DC8.v;
        }
    }
    if (CU32(lbl_8022342C, 0xC74) & 8) {
        if (OSGetResetSwitchState() == 0) CU32(lbl_8022342C, 0xC74) |= 0x10;
    } else if (OSGetResetSwitchState() != 0) {
        CU32(lbl_8022342C, 0xC74) |= 8;
    }
}

/* RKO (02/10/26 17:47) — T5.48: puesta a cero de los 4 mandos del juego (lbl_80222EB0) y de la unión de los dos
 * primeros (lbl_80222E70; esta sin +0x0/+0x30/+0x34/+0x3C). +0x38 (error) no se toca. */
void initialize_controllers(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        u8* p = lbl_80222EB0 + i * 0x40;

        CS32(p, 0x3C) = 0;
        CS32(p, 0x34) = 0;
        CS32(p, 0x30) = 0;
        CU32(p, 0x2C) = 0;
        CU32(p, 0x24) = 0;
        CU32(p, 0x28) = 0;
        CU32(p, 0x20) = 0;
        CU32(p, 0x1C) = 0;
        CU32(p, 0x0) = 0;
        CF32(p, 0x18) = lbl_80277DC8.v;
        CF32(p, 0x14) = lbl_80277DC8.v;
        CF32(p, 0x8) = lbl_80277DC8.v;
        CF32(p, 0x4) = lbl_80277DC8.v;
        CF32(p, 0x10) = lbl_80277DC8.v;
        CF32(p, 0xC) = lbl_80277DC8.v;
    }
    CU32(lbl_80222E70, 0x2C) = 0;
    CU32(lbl_80222E70, 0x24) = 0;
    CU32(lbl_80222E70, 0x28) = 0;
    CU32(lbl_80222E70, 0x20) = 0;
    CU32(lbl_80222E70, 0x1C) = 0;
    CF32(lbl_80222E70, 0x18) = lbl_80277DC8.v;
    CF32(lbl_80222E70, 0x14) = lbl_80277DC8.v;
    CF32(lbl_80222E70, 0x8) = lbl_80277DC8.v;
    CF32(lbl_80222E70, 0x4) = lbl_80277DC8.v;
    CF32(lbl_80222E70, 0x10) = lbl_80277DC8.v;
    CF32(lbl_80222E70, 0xC) = lbl_80277DC8.v;
}

/* RKO (02/10/26 17:47) — T5.48: vacía la cola de estados de HSD (modo 1). El argumento que pasan m_frame.c y seq4.c
 * no se lee: el asm carga siempre 1. */
void PadFlushQueue(int x) {
    (void)x;
    HSD_PadFlushQueue(1);
}

/* RKO (02/10/26 17:47) — T5.48: elige la configuración del lector de mandos (0 = la guardada en lbl_80277044; 1, 2, 3 =
 * las tablas fijas; otro valor = puntero a una PadConfig de 0x20 B), la reparte en HSD_PadLibData (lbl_8024C7C0) y
 * devuelve la anterior (lbl_80277040). Lecturas y escrituras en el orden del asm. */
extern gu32 lbl_80277040;           /* configuración activa (puntero) */
extern gu32 lbl_80277044;           /* configuración por defecto (puntero; la pone fn_80014358) */
extern u8 lbl_802062C8[];           /* configuración 1 */
extern u8 lbl_802062E8[];           /* configuración 2 */
extern u8 lbl_80222E44[];           /* configuración 3 (PadWork.cfg) */
s32 fn_80014284(int x) {
    u32 c = (u32)x;
    u32 old = lbl_80277040.v;
    u8* s;
    u8* d = lbl_8024C7C0;
    u32 w0, w1;
    u8 b0, b1, b2, b3;

    if (c == 0) c = lbl_80277044.v;
    if (c == 1) c = GADDR(lbl_802062C8);
    if (c == 2) c = GADDR(lbl_802062E8);
    if (c == 3) c = GADDR(lbl_80222E44);
    lbl_80277040.v = c;
    s = DP(u8, c);
    w1 = CU32(s, 0x4);
    w0 = CU32(s, 0x0);
    CU32(d, 0xC) = w0;
    CU32(d, 0x10) = w1;
    b1 = s[0x9];
    w0 = CU32(s, 0xC);              /* lfs/stfs: copia de bits */
    b0 = s[0x8];
    d[0x14] = b0;
    d[0x15] = b1;
    CU32(d, 0x18) = w0;
    b3 = s[0x13];
    b2 = s[0x12];
    b1 = s[0x11];
    b0 = s[0x10];
    d[0x1C] = b0;
    d[0x1D] = b1;
    d[0x1E] = b2;
    d[0x1F] = b3;
    d[0x26] = s[0x14];
    b2 = s[0x1B];
    b1 = s[0x1A];
    b0 = s[0x19];
    d[0x20] = b0;
    d[0x21] = b1;
    d[0x22] = b2;
    d[0x27] = s[0x1C];
    d[0x29] = s[0x1D];
    return (s32)old;
}

/* RKO (02/10/26 17:47) — T5.48: fija la configuración por defecto (1, 2, 3 o puntero) y la aplica. */
void fn_80014358(int cfg) {
    u32 c = (u32)cfg;

    if (c == 1) c = GADDR(lbl_802062C8);
    if (c == 2) c = GADDR(lbl_802062E8);
    if (c == 3) c = GADDR(lbl_80222E44);
    lbl_80277044.v = c;
    fn_80014284((int)c);
}

/* RKO (14/10/26 19:24) — T5.64 (diagnostico): envoltorios de la vibración de HSD (rumble.c), desde el asm.
 * call_HSD_PadRumbleRemoveAll tenía 12 llamadas como stub en la ejecución larga; PadRumbleAdd (chr_act.c) y set_rumble
 * (battle.c) son sus vecinas, con llamadores ya portados */
extern u8 lbl_802231E8[];               /* +0x1AA: s16 por mando, vibración activada (lha) */
extern u8 lbl_80276930[8];              /* guiones de vibración (.sdata) de las clases 0-3 */
extern u8 lbl_80276938[8];
extern u8 lbl_80276940[8];
extern u8 lbl_80276948[8];
s32 HSD_PadRumbleAdd(u8 chan, s32 id, s32 duration, u8 prio, u32 script);
void HSD_PadRumbleRemove(u8 chan);
void HSD_PadRumbleRemoveAll(void);
void PadRumbleAdd(s32 pad, s32 kind, s32 duration);
void call_HSD_PadRumbleRemoveAll(void);
void set_rumble(s32 pad, s32 mode);

/* vibración de clase kind (0-3: id = kind y su guion; otra: nada) durante duration en el mando pad (cmpwi < 4) si lo
 * tiene activado; prioridad 0. La dirección del flag se calcula en 32 bits, como el asm */
void PadRumbleAdd(s32 pad, s32 kind, s32 duration) {
    if (pad >= 4) return;
    if (DP(gs16, GADDR(lbl_802231E8) + 0x1AAu + ((u32)pad << 1))->v == 0) return;
    switch (kind) {
    case 0:
        HSD_PadRumbleAdd((u8)pad, 0, duration, 0, GADDR(lbl_80276930));
        break;
    case 1:
        HSD_PadRumbleAdd((u8)pad, 1, duration, 0, GADDR(lbl_80276938));
        break;
    case 2:
        HSD_PadRumbleAdd((u8)pad, 2, duration, 0, GADDR(lbl_80276940));
        break;
    case 3:
        HSD_PadRumbleAdd((u8)pad, 3, duration, 0, GADDR(lbl_80276948));
        break;
    }
}

void call_HSD_PadRumbleRemoveAll(void) {
    HSD_PadRumbleRemoveAll();
}

/* modo 0 o 2: quitar la vibración del mando pad (< 4); 3: la clase 0 durante 10 frames (sin mirar el flag del mando);
 * otro: nada */
void set_rumble(s32 pad, s32 mode) {
    if (pad >= 4) return;
    switch (mode) {
    case 0:
    case 2:
        HSD_PadRumbleRemove((u8)pad);
        break;
    case 3:
        HSD_PadRumbleAdd((u8)pad, 0, 0xA, 0, GADDR(lbl_80276930));
        break;
    }
}
#endif
