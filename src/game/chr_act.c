/* RKO (27/09/26 14:31) — RKO (27/09/26 14:31) — T5.34: trozo de una TU sin nombre (0x80016B4C-0x800180E8, G4NJDA): acciones y golpes del combate. Cajas de golpe (temporizador, ángulo, potencia/daño/guardia), retroceso, curvas de función del empuje, check_new_action (máquina de estados: +0x23C acción pedida, +0x240 actual, +0x248 por defecto) y actualizaciones por frame de acción, parejas y rivales. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void PadRumbleAdd();
void TskSendMsg();
void fn_8003A1B4();
void fn_8003D2D4();
void fn_80060AA0();
void fn_80060ABC();
void fn_80061E14();
void fn_80062090();
void fn_800655C4();
void fn_8010D938();
void get_chr_action();
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80277050[8];
extern const gf32 lbl_802783E0;
extern const gf32 lbl_802783E4;
extern const gf32 lbl_802783E8;
extern const gf32 lbl_8027847C;
extern const gf32 lbl_80278480;
extern const gf32 lbl_80278484;
extern const gf32 lbl_80278488;
extern const gf32 lbl_8027848C;
extern const gf64 lbl_80278490;
extern const gf64 lbl_80278498;
extern const gf64 lbl_802784A0;
extern const gf32 lbl_802784A8;
void reset_chr_physics();
void sndFXCheck();
void sndFXCtrl();
void sndFXKeyOff();
void sound_queue_add();
void unused_7();
void fn_80016B4C();
void set_hitbox_timer();
void set_ang_dir();
void set_pow_dmg_grd();
void modify_attack_power();
void set_attack_power();
void fn_80017088();
void set_timer_decrement();
void rev2_knockback_modify();
void set_rev2();
void set_rev();
void fn_80017610();
void fn_80017664();
void set_knockback_function_curve();
void set_knockback_function_curve_2();
void reset_knockback_function_curve();
void check_new_action();
void fn_80017B20();
void fn_80017B98();
void fn_80017CAC();
void fn_80017D7C();
void fn_80017D98();
void damage_rumble_if_not_cpu();
void fn_80017E9C();
void fn_80017FCC();

asm void fn_80016B4C() {
    nofralloc
    li r0, -0x1
    stw r0, 0x818(r3)
    stw r0, 0x81c(r3)
    stw r0, 0x820(r3)
    stw r0, 0x824(r3)
    blr
}

asm void set_hitbox_timer() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    li r0, -0x1
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    mr r30, r6
    stw r29, 0x14(r1)
    mr r29, r5
    stw r28, 0x10(r1)
    mr r28, r4
    stw r0, 0x15c(r3)
    bl fn_8003A1B4
    cmpwi r28, 0x0
    bne lbl_80016BB0
    li r0, 0x0
    stw r0, 0x2b4(r31)
    b lbl_80016BB8
lbl_80016BB0:
    li r0, -0x1
    stw r0, 0x2b4(r31)
lbl_80016BB8:
    cmpwi r29, 0x0
    bge lbl_80016BD4
    mr r3, r31
    bl unused_7
    li r0, -0x1
    stw r0, 0x2b0(r31)
    b lbl_80016C18
lbl_80016BD4:
    slwi r0, r29, 8
    stw r0, 0x2b0(r31)
    lwz r0, 0x2b0(r31)
    cmpwi r0, 0x0
    bne lbl_80016C18
    lwz r4, 0x148(r31)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    li r0, 0x0
    ori r4, r4, 0x800
    stw r4, 0x148(r31)
    lwz r4, 0x221c(r3)
    lwz r3, 0x34(r4)
    addi r3, r3, 0x1
    stw r3, 0x34(r4)
    stw r3, 0x8cc(r31)
    stw r0, 0x15c(r31)
lbl_80016C18:
    cmpwi r30, 0x0
    bge lbl_80016C2C
    li r0, -0x1
    stw r0, 0x2ac(r31)
    b lbl_80016C34
lbl_80016C2C:
    slwi r0, r30, 8
    stw r0, 0x2ac(r31)
lbl_80016C34:
    lwz r0, 0x2b0(r31)
    stw r0, 0x83c(r31)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void set_ang_dir() {
    nofralloc
    stw r4, 0x2c0(r3)
    lwz r4, 0x114(r3)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80016C84
    neg r0, r5
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x2b8(r3)
    blr
lbl_80016C84:
    slwi r0, r5, 16
    srawi r0, r0, 16
    stw r0, 0x2b8(r3)
    blr
}

asm void set_pow_dmg_grd() {
    nofralloc
    cmpwi r4, 0x3
    stwu r1, -0x20(r1)
    beq lbl_80016DBC
    bge lbl_80016E04
    cmpwi r4, 0x0
    bge lbl_80016CB4
    b lbl_80016E04
    b lbl_80016E04
lbl_80016CB4:
    xoris r0, r5, 0x8000
    lis r4, 0x4330
    stw r0, 0xc(r1)
    lwz r0, 0x128(r3)
    stw r4, 0x8(r1)
    lfd f2, lbl_80278490(r2)
    rlwinm. r0, r0, 0, 1, 1
    lfd f1, 0x8(r1)
    lfs f0, 0x2c4(r3)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
    bne lbl_80016E04
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_80016E04
    lwz r4, 0x154(r3)
    lfs f2, lbl_8027847C(r2)
    clrlwi. r0, r4, 31
    beq lbl_80016D14
    lfs f0, lbl_80278480(r2)
    fadds f2, f2, f0
lbl_80016D14:
    rlwinm. r0, r4, 0, 30, 30
    beq lbl_80016D24
    lfs f0, lbl_802783E0(r2)
    fadds f2, f2, f0
lbl_80016D24:
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x22
    bne lbl_80016D44
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80016D44
    lfs f0, lbl_80278484(r2)
    fadds f2, f2, f0
lbl_80016D44:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x8(r4)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80016D8C
    lwz r4, 0x34(r3)
    cmplwi r4, 0x0
    beq lbl_80016D8C
    lwz r0, 0x94(r4)
    cmpwi r0, 0x1
    bne lbl_80016D7C
    lfs f0, lbl_80278488(r2)
    fadds f2, f2, f0
    b lbl_80016D8C
lbl_80016D7C:
    cmpwi r0, 0x2
    bne lbl_80016D8C
    lfs f0, lbl_80278480(r2)
    fadds f2, f2, f0
lbl_80016D8C:
    xoris r4, r5, 0x8000
    lis r0, 0x4330
    stw r4, 0x14(r1)
    lfd f1, lbl_80278490(r2)
    stw r0, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r5, 0xc(r1)
    b lbl_80016E04
lbl_80016DBC:
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80016E04
    lwz r0, 0x154(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80016E04
    xoris r4, r5, 0x8000
    lis r0, 0x4330
    stw r4, 0x14(r1)
    lfd f2, lbl_80278490(r2)
    stw r0, 0x10(r1)
    lfs f0, lbl_8027848C(r2)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r5, 0xc(r1)
lbl_80016E04:
    lwz r0, 0x154(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80016E40
    xoris r4, r5, 0x8000
    lis r0, 0x4330
    stw r4, 0x14(r1)
    lfd f2, lbl_80278490(r2)
    stw r0, 0x10(r1)
    lfs f0, lbl_802783E0(r2)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r5, 0xc(r1)
lbl_80016E40:
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x8
    bne lbl_80016E90
    lwz r4, 0x0(r3)
    rlwinm. r0, r4, 0, 7, 7
    beq lbl_80016E90
    clrrwi. r0, r4, 31
    beq lbl_80016E90
    xoris r4, r5, 0x8000
    lis r0, 0x4330
    stw r4, 0x14(r1)
    lfd f2, lbl_80278490(r2)
    stw r0, 0x10(r1)
    lfs f0, lbl_802783E0(r2)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r5, 0xc(r1)
lbl_80016E90:
    stw r5, 0x2bc(r3)
    stw r6, 0x2c8(r3)
    stw r7, 0x29c(r3)
    lha r0, 0x7e0(r3)
    add r0, r0, r5
    sth r0, 0x7e0(r3)
    lwz r4, 0x138(r3)
    rlwinm. r0, r4, 0, 3, 3
    beq lbl_80016F68
    rlwinm r0, r4, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_80016EF0
    bge lbl_80016ED0
    cmpwi r0, 0x8
    beq lbl_80016EDC
    b lbl_80016F18
lbl_80016ED0:
    cmpwi r0, 0x20
    beq lbl_80016F04
    b lbl_80016F18
lbl_80016EDC:
    li r4, 0x206
    li r0, 0x209
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80016EF0:
    li r4, 0x207
    li r0, 0x20a
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80016F04:
    li r4, 0x208
    li r0, 0x20b
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80016F18:
    lwz r0, 0x2bc(r3)
    cmpwi r0, 0x19
    ble lbl_80016F38
    li r4, 0x208
    li r0, 0x20b
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80016F38:
    cmpwi r0, 0x14
    ble lbl_80016F54
    li r4, 0x207
    li r0, 0x20a
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80016F54:
    li r4, 0x206
    li r0, 0x209
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80016F68:
    rlwinm r0, r4, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_80016FA4
    bge lbl_80016F84
    cmpwi r0, 0x8
    beq lbl_80016F90
    b lbl_80016FCC
lbl_80016F84:
    cmpwi r0, 0x20
    beq lbl_80016FB8
    b lbl_80016FCC
lbl_80016F90:
    li r4, 0x200
    li r0, 0x203
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80016FA4:
    li r4, 0x201
    li r0, 0x204
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80016FB8:
    li r4, 0x202
    li r0, 0x205
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80016FCC:
    lwz r0, 0x2bc(r3)
    cmpwi r0, 0x19
    ble lbl_80016FEC
    li r4, 0x202
    li r0, 0x205
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80016FEC:
    cmpwi r0, 0x14
    ble lbl_80017008
    li r4, 0x201
    li r0, 0x204
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
    b lbl_80017018
lbl_80017008:
    li r4, 0x200
    li r0, 0x203
    stw r4, 0x838(r3)
    stw r0, 0x834(r3)
lbl_80017018:
    addi r1, r1, 0x20
    blr
}

asm void modify_attack_power() {
    nofralloc
    lfs f2, 0x2c4(r3)
    lfs f0, lbl_8027848C(r2)
    fadds f1, f2, f1
    stfs f1, 0x2c4(r3)
    lfs f1, 0x2c4(r3)
    fcmpo cr0, f1, f0
    ble lbl_80017040
    stfs f0, 0x2c4(r3)
lbl_80017040:
    lfs f1, 0x2c4(r3)
    lfs f0, lbl_802783E0(r2)
    fcmpo cr0, f1, f0
    bgelr
    stfs f0, 0x2c4(r3)
    blr
}

asm void set_attack_power() {
    nofralloc
    stfs f1, 0x2c4(r3)
    lfs f0, lbl_8027848C(r2)
    lfs f1, 0x2c4(r3)
    fcmpo cr0, f1, f0
    ble lbl_80017070
    stfs f0, 0x2c4(r3)
lbl_80017070:
    lfs f1, 0x2c4(r3)
    lfs f0, lbl_802783E0(r2)
    fcmpo cr0, f1, f0
    bgelr
    stfs f0, 0x2c4(r3)
    blr
}

asm void fn_80017088() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lfd f2, lbl_80278490(r2)
    stw r0, 0x24(r1)
    lis r0, 0x4330
    lfd f3, lbl_80278498(r2)
    stw r31, 0x1c(r1)
    mr r31, r3
    lfd f1, lbl_802784A0(r2)
    lwz r3, 0x238(r3)
    stw r0, 0x8(r1)
    xoris r0, r3, 0x8000
    lwz r3, 0x114(r31)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f2, f0, f2
    lfs f0, lbl_802783E8(r2)
    fmul f2, f3, f2
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0x10(r3)
    lfs f2, 0x120(r31)
    fcmpu cr0, f0, f2
    beq lbl_80017124
    lfs f1, 0x118(r31)
    lfs f0, lbl_802784A8(r2)
    lwz r3, 0x114(r31)
    fsubs f0, f1, f0
    lfs f1, 0xc(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80017124
    lfs f0, 0x11c(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80017124
    lfs f0, 0x10(r3)
    fmuls f0, f0, f2
    stfs f0, 0x10(r3)
lbl_80017124:
    lwz r3, 0x258(r31)
    lwz r0, 0x238(r31)
    add r0, r3, r0
    stw r0, 0x258(r31)
    lwz r3, 0x2a8(r31)
    lwz r0, 0x238(r31)
    add r0, r3, r0
    stw r0, 0x2a8(r31)
    lwz r3, 0x2b0(r31)
    cmpwi r3, 0x0
    ble lbl_800171A0
    lwz r0, 0x238(r31)
    subf r0, r0, r3
    stw r0, 0x2b0(r31)
    lwz r3, 0x2b0(r31)
    lwz r0, 0x238(r31)
    cmpw r3, r0
    bge lbl_800171A0
    li r0, 0x0
    lis r3, lbl_802261D8@ha
    stw r0, 0x2b0(r31)
    addi r3, r3, lbl_802261D8@l
    stw r0, 0x15c(r31)
    lwz r4, 0x221c(r3)
    lwz r3, 0x34(r4)
    addi r0, r3, 0x1
    stw r0, 0x34(r4)
    stw r0, 0x8cc(r31)
    lwz r0, 0x148(r31)
    ori r0, r0, 0x800
    stw r0, 0x148(r31)
lbl_800171A0:
    lwz r3, 0x2ac(r31)
    cmpwi r3, 0x0
    ble lbl_800171D4
    lwz r0, 0x238(r31)
    subf r0, r0, r3
    stw r0, 0x2ac(r31)
    lwz r0, 0x2ac(r31)
    cmpwi r0, 0x0
    bgt lbl_800171D4
    li r3, 0x0
    li r0, -0x1
    stw r3, 0x2ac(r31)
    stw r0, 0x15c(r31)
lbl_800171D4:
    lwz r0, 0x2b0(r31)
    cmpwi r0, 0x0
    bne lbl_80017204
    lwz r0, 0x2ac(r31)
    cmpwi r0, 0x0
    bne lbl_80017204
    lwz r3, 0x2b4(r31)
    cmpwi r3, 0x0
    blt lbl_80017204
    lwz r0, 0x238(r31)
    add r0, r3, r0
    stw r0, 0x2b4(r31)
lbl_80017204:
    lwz r0, 0x2f0(r31)
    cmpwi r0, 0x0
    ble lbl_80017244
    li r0, -0x1
    stw r0, 0x160(r31)
    lwz r3, 0x238(r31)
    lwz r0, 0x2f0(r31)
    subf. r0, r3, r0
    stw r0, 0x2f0(r31)
    ble lbl_80017238
    lwz r0, 0x23c(r31)
    cmpwi r0, 0x1
    beq lbl_80017244
lbl_80017238:
    li r0, 0x0
    stw r0, 0x2f0(r31)
    stw r0, 0x160(r31)
lbl_80017244:
    lwz r0, 0x138(r31)
    clrrwi. r0, r0, 31
    beq lbl_8001727C
    lwz r0, 0x2ac(r31)
    cmpwi r0, 0xc00
    bge lbl_8001727C
    lwz r3, 0x2b4(r31)
    lwz r0, 0x238(r31)
    cmpw r3, r0
    bgt lbl_8001727C
    lwz r0, 0x148(r31)
    ori r0, r0, 0x4000
    stw r0, 0x148(r31)
    b lbl_80017288
lbl_8001727C:
    lwz r0, 0x148(r31)
    rlwinm r0, r0, 0, 18, 16
    stw r0, 0x148(r31)
lbl_80017288:
    lwz r3, 0x2f4(r31)
    cmpwi r3, 0x0
    ble lbl_800172DC
    lhz r0, 0x3c0(r31)
    andi. r0, r0, 0x227f
    beq lbl_800172B0
    lwz r0, 0x238(r31)
    slwi r0, r0, 1
    subf r0, r0, r3
    stw r0, 0x2f4(r31)
lbl_800172B0:
    lwz r3, 0x238(r31)
    lwz r0, 0x2f4(r31)
    subf. r0, r3, r0
    stw r0, 0x2f4(r31)
    bgt lbl_800172CC
    li r0, 0x0
    stw r0, 0x2f4(r31)
lbl_800172CC:
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_80060AA0
lbl_800172DC:
    lwz r3, 0x83c(r31)
    cmpwi r3, 0x0
    ble lbl_80017360
    lwz r0, 0x238(r31)
    subf. r0, r0, r3
    stw r0, 0x83c(r31)
    bgt lbl_80017360
    li r0, 0x0
    stw r0, 0x83c(r31)
    lwz r4, 0x838(r31)
    cmpwi r4, 0x0
    blt lbl_80017360
    lwz r0, 0x128(r31)
    clrrwi. r0, r0, 31
    beq lbl_80017360
    rlwinm r0, r4, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_8001734C
    lwz r7, 0x844(r31)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r7, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r4, r0
    bl sound_queue_add
    b lbl_80017360
lbl_8001734C:
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80017360:
    lwz r3, 0x82c(r31)
    cmpwi r3, 0x0
    ble lbl_8001741C
    lwz r0, 0x238(r31)
    subf. r0, r0, r3
    stw r0, 0x82c(r31)
    bgt lbl_8001741C
    li r0, 0x0
    stw r0, 0x82c(r31)
    lwz r0, 0x828(r31)
    cmpwi r0, 0x0
    blt lbl_8001741C
    lwz r3, 0x840(r31)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    beq lbl_800173C8
    bl sndFXCheck
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    beq lbl_800173C8
    lwz r3, 0x840(r31)
    li r4, 0x7
    li r5, 0x0
    bl sndFXCtrl
    lwz r3, 0x840(r31)
    bl sndFXKeyOff
lbl_800173C8:
    li r0, -0x1
    stw r0, 0x840(r31)
    lwz r4, 0x828(r31)
    rlwinm r0, r4, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_80017408
    lwz r6, 0x844(r31)
    addi r7, r31, 0x840
    li r3, 0x300
    li r5, 0x7f00
    subi r0, r6, 0xb
    li r6, 0x0
    slwi r0, r0, 8
    add r4, r4, r0
    bl sound_queue_add
    b lbl_8001741C
lbl_80017408:
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_8001741C:
    lwz r3, 0x840(r31)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    beq lbl_80017444
    bl sndFXCheck
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_80017444
    li r0, -0x1
    stw r0, 0x840(r31)
lbl_80017444:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void set_timer_decrement() {
    nofralloc
    lwz r5, 0x128(r3)
    li r6, 0x100
    clrrwi. r0, r5, 31
    beq lbl_80017480
    rlwinm. r0, r5, 0, 1, 1
    bne lbl_80017480
    lwz r0, 0x23c(r3)
    cmpwi r0, 0xce
    beq lbl_80017480
    lwz r6, 0x85c(r3)
lbl_80017480:
    cmpwi r4, 0x0
    beq lbl_8001748C
    mr r6, r4
lbl_8001748C:
    stw r6, 0x238(r3)
    lwz r3, 0x38(r3)
    lwz r3, 0x1c(r3)
    stw r6, 0x2c(r3)
    blr
}

asm void rev2_knockback_modify() {
    nofralloc
    stwu r1, -0x30(r1)
    lwz r5, 0x40(r3)
    lwz r8, 0x114(r3)
    lwz r0, 0x2d4(r5)
    lwz r9, 0x114(r5)
    cmpwi r0, 0x0
    blt lbl_800175DC
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x10
    stw r0, 0x12c(r3)
    lwz r6, 0x40(r3)
    lwz r7, 0x2d4(r6)
    cmpwi r7, 0x0
    bne lbl_80017584
    lwz r5, 0x1c(r9)
    lfs f2, lbl_802783E4(r2)
    lfs f1, 0xc(r5)
    lfs f0, lbl_802783E8(r2)
    fmuls f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_8001750C
    lfs f0, lbl_802783E0(r2)
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r5, 0xc(r1)
    b lbl_80017520
lbl_8001750C:
    lfs f0, lbl_802783E0(r2)
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
lbl_80017520:
    subic. r0, r5, 0x1
    bge lbl_8001752C
    li r0, 0x0
lbl_8001752C:
    lfs f2, lbl_802783E4(r2)
    lfs f1, 0xc(r9)
    lfs f0, lbl_802783E8(r2)
    fmuls f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_8001755C
    lfs f0, lbl_802783E0(r2)
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r5, 0x1c(r1)
    b lbl_80017570
lbl_8001755C:
    lfs f0, lbl_802783E0(r2)
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r5, 0x24(r1)
lbl_80017570:
    subic. r5, r5, 0x1
    bge lbl_8001757C
    li r5, 0x0
lbl_8001757C:
    subf r5, r5, r0
    addi r7, r5, 0x1
lbl_80017584:
    lwz r5, 0x2d0(r6)
    add r7, r4, r7
    lis r0, 0x4330
    lfs f3, 0xc(r8)
    add r7, r5, r7
    stw r0, 0x20(r1)
    xoris r0, r7, 0x8000
    lfd f2, lbl_80278490(r2)
    stw r0, 0x24(r1)
    lfs f0, lbl_802783E4(r2)
    lfd f1, 0x20(r1)
    stfs f3, 0x118(r3)
    fsubs f1, f1, f2
    lwz r4, 0x1c(r8)
    fdivs f0, f1, f0
    lfs f1, 0xc(r4)
    stfs f1, 0x11c(r3)
    lfs f2, 0x11c(r3)
    lfs f1, 0x118(r3)
    fsubs f1, f2, f1
    fdivs f0, f1, f0
    stfs f0, 0x120(r3)
lbl_800175DC:
    addi r1, r1, 0x30
    blr
}

asm void set_rev2() {
    nofralloc
    cmpwi r4, 0x0
    bge lbl_800175F8
    li r0, -0x1
    stw r0, 0x2d4(r3)
    blr
lbl_800175F8:
    slwi r0, r4, 8
    stw r0, 0x2d4(r3)
    blr
}

asm void set_rev() {
    nofralloc
    slwi r0, r4, 8
    stw r0, 0x2d0(r3)
    blr
}

asm void fn_80017610() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    li r0, 0x15
    stw r31, 0xc(r1)
    addi r31, r4, lbl_802261D8@l
    lwz r4, 0x221c(r31)
    stw r0, 0x5c(r4)
    lwz r0, 0x4(r3)
    li r3, 0x100
    lwz r4, 0x221c(r31)
    stw r0, 0x60(r4)
    bl TskSendMsg
    lwz r3, 0x221c(r31)
    lwz r0, 0x14(r1)
    lwz r3, 0x5c(r3)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80017664() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r6, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r7, r6, lbl_802261D8@l
    li r0, 0x14
    lwz r6, 0x221c(r7)
    stw r0, 0x5c(r6)
    lwz r0, 0x4(r3)
    li r3, 0x100
    lwz r6, 0x221c(r7)
    stw r0, 0x60(r6)
    lwz r6, 0x221c(r7)
    stw r4, 0x64(r6)
    lwz r4, 0x221c(r7)
    stw r5, 0x68(r4)
    bl TskSendMsg
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_knockback_function_curve() {
    nofralloc
    stwu r1, -0x10(r1)
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8001770C
    xoris r4, r4, 0x8000
    lis r0, 0x4330
    stw r4, 0xc(r1)
    lfd f4, lbl_80278490(r2)
    stw r0, 0x8(r1)
    lfs f0, lbl_802783E4(r2)
    lfd f3, 0x8(r1)
    stfs f1, 0x118(r3)
    fsubs f1, f3, f4
    stfs f2, 0x11c(r3)
    fdivs f0, f1, f0
    lfs f2, 0x11c(r3)
    lfs f1, 0x118(r3)
    fsubs f1, f2, f1
    fadds f0, f0, f1
    fdivs f0, f1, f0
    stfs f0, 0x120(r3)
lbl_8001770C:
    addi r1, r1, 0x10
    blr
}

asm void set_knockback_function_curve_2() {
    nofralloc
    stwu r1, -0x10(r1)
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_80017764
    xoris r4, r4, 0x8000
    lis r0, 0x4330
    stw r4, 0xc(r1)
    lfd f4, lbl_80278490(r2)
    stw r0, 0x8(r1)
    lfs f0, lbl_802783E4(r2)
    lfd f3, 0x8(r1)
    stfs f1, 0x118(r3)
    fsubs f1, f3, f4
    stfs f2, 0x11c(r3)
    fdivs f0, f1, f0
    lfs f2, 0x11c(r3)
    lfs f1, 0x118(r3)
    fsubs f1, f2, f1
    fdivs f0, f1, f0
    stfs f0, 0x120(r3)
lbl_80017764:
    addi r1, r1, 0x10
    blr
}

asm void reset_knockback_function_curve() {
    nofralloc
    lfs f0, lbl_802783E8(r2)
    stfs f0, 0x118(r3)
    stfs f0, 0x11c(r3)
    stfs f0, 0x120(r3)
    blr
}

asm void check_new_action() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lwz r4, 0x0(r3)
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_800177C0
    lis r3, 0xfe00
    subi r0, r3, 0x801
    and r0, r4, r0
    stw r0, 0x0(r31)
    lwz r0, 0x248(r31)
    stw r0, 0x23c(r31)
lbl_800177C0:
    lwz r4, 0x0(r31)
    rlwinm. r0, r4, 0, 19, 19
    beq lbl_800177F0
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_800177F0
    lis r3, 0xfe00
    subi r0, r3, 0x1001
    and r0, r4, r0
    stw r0, 0x0(r31)
    lwz r0, 0x248(r31)
    stw r0, 0x23c(r31)
lbl_800177F0:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 6, 6
    beq lbl_800178C8
    rlwinm r0, r3, 0, 7, 5
    li r30, 0x0
    stw r0, 0x0(r31)
    li r29, 0x0
    lwz r0, 0x140(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8001781C
    li r29, 0x1
lbl_8001781C:
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80017834
    mr r3, r31
    li r4, 0x0
    bl fn_80017E9C
lbl_80017834:
    lwz r0, 0x148(r31)
    andis. r0, r0, 0x8c0
    bne lbl_800178C8
    lwz r3, 0x128(r31)
    andis. r0, r3, 0x4010
    bne lbl_800178C8
    cmplwi r29, 0x0
    bne lbl_800178C8
    lwz r4, 0x150(r31)
    clrrwi r6, r3, 31
    rlwinm. r5, r4, 0, 23, 23
    bne lbl_8001786C
    rlwinm r0, r3, 0, 14, 16
    or r6, r6, r0
lbl_8001786C:
    rlwinm. r0, r4, 0, 27, 27
    beq lbl_80017878
    oris r30, r30, 0x8000
lbl_80017878:
    rlwinm. r0, r4, 0, 26, 26
    beq lbl_80017888
    oris r30, r30, 0x3
    ori r30, r30, 0x8000
lbl_80017888:
    and. r0, r6, r30
    bne lbl_800178C8
    rlwinm. r0, r3, 0, 11, 11
    bne lbl_800178C8
    cmplwi r5, 0x0
    beq lbl_800178AC
    mr r3, r31
    li r4, 0x0
    bl fn_80017E9C
lbl_800178AC:
    lwz r3, 0x248(r31)
    li r0, -0x1
    stw r3, 0x23c(r31)
    stw r0, 0x240(r31)
    lwz r0, 0x150(r31)
    ori r0, r0, 0x40
    stw r0, 0x150(r31)
lbl_800178C8:
    lwz r3, 0x23c(r31)
    cmpwi r3, 0x0
    bge lbl_800178DC
    li r3, 0x0
    b lbl_80017B04
lbl_800178DC:
    lwz r0, 0x240(r31)
    cmpw r3, r0
    beq lbl_80017B00
    cmpwi r3, 0xa0
    blt lbl_80017924
    lis r3, 0xf000
    lwz r4, 0x12c(r31)
    subi r0, r3, 0x4004
    and r0, r4, r0
    stw r0, 0x12c(r31)
    lwz r0, 0x87c(r31)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x87c(r31)
    lwz r3, 0x23c(r31)
    subi r0, r3, 0xa0
    clrlwi r0, r0, 20
    stw r0, 0x250(r31)
    b lbl_80017944
lbl_80017924:
    lis r3, 0x8000
    lwz r4, 0x128(r31)
    addi r0, r3, 0x408
    and. r0, r4, r0
    bne lbl_80017944
    lwz r0, 0x14c(r31)
    rlwinm r0, r0, 0, 3, 1
    stw r0, 0x14c(r31)
lbl_80017944:
    lwz r0, 0x12c(r31)
    clrrwi. r0, r0, 31
    beq lbl_8001795C
    lwz r0, 0x14c(r31)
    oris r0, r0, 0x2000
    stw r0, 0x14c(r31)
lbl_8001795C:
    lwz r5, 0x87c(r31)
    li r0, -0x24
    lis r4, 0x7ffc
    lis r3, 0xa602
    and r0, r5, r0
    stw r0, 0x87c(r31)
    addi r0, r3, 0x2000
    addi r4, r4, 0x7fc7
    lwz r3, 0x12c(r31)
    and r3, r3, r4
    stw r3, 0x12c(r31)
    lwz r3, 0x14c(r31)
    and r0, r3, r0
    stw r0, 0x14c(r31)
    lwz r0, 0x138(r31)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x138(r31)
    lwz r0, 0x13c(r31)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x13c(r31)
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 4, 4
    beq lbl_800179F0
    lis r3, 0xd0c8
    lwz r4, 0x130(r31)
    subi r3, r3, 0x41d2
    li r0, -0xe80
    and r3, r4, r3
    stw r3, 0x130(r31)
    lwz r3, 0x134(r31)
    and r0, r3, r0
    stw r0, 0x134(r31)
    lwz r0, 0x130(r31)
    oris r0, r0, 0x4000
    ori r0, r0, 0x4
    stw r0, 0x130(r31)
    b lbl_80017A38
lbl_800179F0:
    lwz r0, 0x0(r31)
    clrlwi. r0, r0, 31
    bne lbl_80017A14
    lis r3, 0xd0c8
    lwz r4, 0x130(r31)
    subi r0, r3, 0x41d2
    and r0, r4, r0
    stw r0, 0x130(r31)
    b lbl_80017A28
lbl_80017A14:
    lis r3, 0x90c8
    lwz r4, 0x130(r31)
    subi r0, r3, 0x41d6
    and r0, r4, r0
    stw r0, 0x130(r31)
lbl_80017A28:
    lwz r3, 0x134(r31)
    li r0, -0xe80
    and r0, r3, r0
    stw r0, 0x134(r31)
lbl_80017A38:
    lis r3, 0xf7ec
    lwz r4, 0x148(r31)
    subi r0, r3, 0x2211
    and r0, r4, r0
    stw r0, 0x148(r31)
    lwz r3, 0x854(r31)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_80017A60
    ori r0, r3, 0x200
    stw r0, 0x854(r31)
lbl_80017A60:
    lwz r0, 0x854(r31)
    mr r3, r31
    li r4, 0x2
    li r5, 0x0
    rlwinm r0, r0, 0, 21, 19
    stw r0, 0x854(r31)
    bl fn_8003D2D4
    lwz r3, 0x23c(r31)
    cmpwi r3, 0x2000
    blt lbl_80017A94
    subi r0, r3, 0x2000
    stw r0, 0x23c(r31)
    b lbl_80017AA8
lbl_80017A94:
    cmpwi r3, 0x1000
    blt lbl_80017AA8
    lwz r0, 0x130(r31)
    oris r0, r0, 0x1000
    stw r0, 0x130(r31)
lbl_80017AA8:
    mr r3, r31
    li r4, 0x0
    bl reset_knockback_function_curve
    lfs f0, lbl_802783E8(r2)
    li r0, -0x1
    mr r3, r31
    stfs f0, 0x1d4(r31)
    stfs f0, 0x1d8(r31)
    stw r0, 0x15c(r31)
    stw r0, 0x2b4(r31)
    bl fn_8003A1B4
    li r4, 0x0
    li r0, -0x1
    stw r4, 0x160(r31)
    li r3, 0x1
    stw r4, 0x2b0(r31)
    stw r4, 0x2ac(r31)
    stw r4, 0x2a8(r31)
    stw r4, 0x258(r31)
    stw r4, 0x2d0(r31)
    stw r0, 0x2d4(r31)
    b lbl_80017B04
lbl_80017B00:
    li r3, 0x0
lbl_80017B04:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80017B20() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    mr r31, r3
    stw r0, lbl_80277050(r13)
    bl get_chr_action
    cmpwi r3, 0x0
    clrlwi r4, r3, 18
    blt lbl_80017B84
    lwz r0, 0x23c(r31)
    cmpw r0, r4
    beq lbl_80017B84
    rlwinm. r0, r3, 0, 16, 16
    stw r4, 0x23c(r31)
    beq lbl_80017B78
    lwz r0, 0x12c(r31)
    ori r0, r0, 0x40
    stw r0, 0x12c(r31)
    b lbl_80017B84
lbl_80017B78:
    lwz r0, 0x12c(r31)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x12c(r31)
lbl_80017B84:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80017B98() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, 0xf000
    stw r0, 0x14(r1)
    subi r0, r4, 0x5a04
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r5, 0x148(r3)
    rlwinm r4, r5, 0, 21, 19
    stw r4, 0x148(r3)
    lwz r4, 0x12c(r3)
    and r0, r4, r0
    stw r0, 0x12c(r3)
    lwz r0, 0x87c(r3)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x87c(r3)
    bl fn_8010D938
    cmpwi r3, 0x0
    beq lbl_80017BF0
    lwz r0, 0x12c(r31)
    ori r0, r0, 0x1000
    stw r0, 0x12c(r31)
lbl_80017BF0:
    lis r3, lbl_802261C8@ha
    li r0, 0x4
    addi r4, r3, lbl_802261C8@l
    mtctr r0
lbl_80017C00:
    lwz r0, 0x970(r31)
    lwz r3, 0x0(r4)
    cmplw r0, r3
    beq lbl_80017C90
    lwz r6, 0xc(r3)
    b lbl_80017C88
lbl_80017C18:
    lwz r3, 0x0(r6)
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_80017C34
    lwz r0, 0x12c(r31)
    ori r0, r0, 0x1000
    stw r0, 0x12c(r31)
lbl_80017C34:
    lwz r3, 0x0(r6)
    lwz r5, 0x128(r3)
    rlwinm. r0, r5, 0, 14, 15
    beq lbl_80017C60
    lis r3, 0x4
    addi r0, r3, 0x800
    and. r0, r5, r0
    bne lbl_80017C60
    lwz r0, 0x12c(r31)
    ori r0, r0, 0xa00
    stw r0, 0x12c(r31)
lbl_80017C60:
    lwz r3, 0x0(r6)
    lwz r3, 0x128(r3)
    rlwinm. r0, r3, 0, 4, 4
    beq lbl_80017C84
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_80017C84
    lwz r0, 0x12c(r31)
    ori r0, r0, 0x200
    stw r0, 0x12c(r31)
lbl_80017C84:
    lwz r6, 0xc(r6)
lbl_80017C88:
    cmplwi r6, 0x0
    bne lbl_80017C18
lbl_80017C90:
    addi r4, r4, 0x4
    bdnz lbl_80017C00
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80017CAC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80017D64
    lwz r6, 0x110(r31)
    addi r3, r1, 0xc
    addi r4, r1, 0x8
    li r5, 0x1
    lwz r6, 0x3c(r6)
    lwz r6, 0x42c(r6)
    lfs f0, 0x50(r6)
    stfs f0, 0xc(r1)
    lfs f0, 0x60(r6)
    stfs f0, 0x10(r1)
    lfs f0, 0x70(r6)
    stfs f0, 0x14(r1)
    bl fn_80061E14
    lwz r4, 0x0(r31)
    rlwinm. r0, r3, 0, 19, 19
    rlwinm r0, r4, 0, 17, 11
    stw r0, 0x0(r31)
    beq lbl_80017D28
    lwz r0, 0x0(r31)
    ori r0, r0, 0x8000
    stw r0, 0x0(r31)
lbl_80017D28:
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_80017D3C
    lwz r0, 0x0(r31)
    oris r0, r0, 0x8
    stw r0, 0x0(r31)
lbl_80017D3C:
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_80017D50
    lwz r0, 0x0(r31)
    oris r0, r0, 0x4
    stw r0, 0x0(r31)
lbl_80017D50:
    rlwinm. r0, r3, 0, 17, 17
    beq lbl_80017D64
    lwz r0, 0x0(r31)
    oris r0, r0, 0x2
    stw r0, 0x0(r31)
lbl_80017D64:
    lwz r0, 0x24(r1)
    li r3, 0x0
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80017D7C() {
    nofralloc
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 17, 10
    stw r0, 0x0(r3)
    lwz r0, 0x12c(r3)
    rlwinm r0, r0, 0, 13, 11
    stw r0, 0x12c(r3)
    blr
}

asm void fn_80017D98() {
    nofralloc
    lha r4, 0x556(r3)
    cmpwi r4, 0x0
    beq lbl_80017DC0
    subi r0, r4, 0x1
    sth r0, 0x556(r3)
    lha r0, 0x556(r3)
    cmpwi r0, 0x0
    bne lbl_80017DC0
    li r0, -0x1
    sth r0, 0x554(r3)
lbl_80017DC0:
    lha r4, 0x812(r3)
    cmpwi r4, 0x0
    beq lbl_80017DE8
    subi r0, r4, 0x1
    sth r0, 0x812(r3)
    lha r0, 0x812(r3)
    cmpwi r0, 0x0
    bne lbl_80017DE8
    li r0, -0x1
    sth r0, 0x810(r3)
lbl_80017DE8:
    lha r4, 0x802(r3)
    cmpwi r4, 0x0
    beq lbl_80017E20
    lwz r0, 0x7fc(r3)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_80017E20
    subi r0, r4, 0x1
    sth r0, 0x802(r3)
    lha r0, 0x802(r3)
    cmpwi r0, 0x0
    bne lbl_80017E20
    li r0, -0x1
    sth r0, 0x800(r3)
    sth r0, 0x808(r3)
lbl_80017E20:
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    bne lbl_80017E50
    lha r4, 0x7f4(r3)
    lha r0, 0x7f6(r3)
    cmpw r4, r0
    beq lbl_80017E50
    li r4, 0x0
    li r0, -0x1
    sth r4, 0x7f6(r3)
    sth r4, 0x7f4(r3)
    sth r0, 0x7f8(r3)
lbl_80017E50:
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    bnelr
    lwz r0, 0x130(r3)
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x130(r3)
    blr
}

asm void damage_rumble_if_not_cpu() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0x10(r3)
    cmpwi r0, 0x0
    bne lbl_80017E8C
    lwz r3, 0x18(r3)
    bl PadRumbleAdd
lbl_80017E8C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80017E9C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    li r8, 0x0
    li r6, 0x100
    stw r0, 0x24(r1)
    li r5, -0x1
    li r0, 0x1e00
    li r4, 0x0
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r8, 0x128(r3)
    stw r8, 0x12c(r3)
    stw r8, 0x130(r3)
    stw r8, 0x134(r3)
    stw r8, 0x138(r3)
    stw r8, 0x13c(r3)
    stw r8, 0x140(r3)
    stw r8, 0x144(r3)
    stw r8, 0x148(r3)
    stw r8, 0x14c(r3)
    stw r8, 0x87c(r3)
    lwz r7, 0x150(r3)
    rlwinm r7, r7, 0, 15, 13
    stw r7, 0x150(r3)
    stw r6, 0x238(r3)
    stw r5, 0x244(r3)
    stw r5, 0x24c(r3)
    stw r5, 0x250(r3)
    stw r5, 0x254(r3)
    stw r5, 0x254(r3)
    stw r8, 0x258(r3)
    stw r8, 0x2a8(r3)
    stw r8, 0x2ac(r3)
    stw r8, 0x2b0(r3)
    stw r8, 0x2b4(r3)
    stw r8, 0x2b8(r3)
    stw r8, 0x2bc(r3)
    stw r8, 0x2c0(r3)
    stw r8, 0x2c8(r3)
    stw r8, 0x2d0(r3)
    stw r8, 0x2d4(r3)
    stw r5, 0x2a0(r3)
    stw r8, 0x2a4(r3)
    stw r8, 0x2d8(r3)
    stw r8, 0x2dc(r3)
    stw r8, 0x2e0(r3)
    stw r8, 0x2e4(r3)
    stw r8, 0x2e8(r3)
    stw r0, 0x2ec(r3)
    stw r8, 0x2f0(r3)
    stw r8, 0x2f4(r3)
    stw r8, 0x2f8(r3)
    stw r8, 0x2fc(r3)
    stw r8, 0x300(r3)
    stw r8, 0x304(r3)
    stw r8, 0x308(r3)
    stw r8, 0x86c(r3)
    stw r8, 0x870(r3)
    stw r8, 0x888(r3)
    bl reset_chr_physics
    lfs f0, 0x19c(r31)
    addi r4, r1, 0x8
    stfs f0, 0x8(r1)
    lfs f0, 0x1a0(r31)
    stfs f0, 0xc(r1)
    lfs f0, 0x1a4(r31)
    stfs f0, 0x10(r1)
    lfs f0, 0x174(r31)
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80017FCC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, 0x0
    li r5, 0x100
    stw r0, 0x14(r1)
    li r4, -0x1
    li r0, 0x1e00
    stw r31, 0xc(r1)
    mr r31, r3
    stw r6, 0x128(r3)
    stw r6, 0x12c(r3)
    li r3, 0x0
    stw r6, 0x130(r31)
    stw r6, 0x134(r31)
    stw r6, 0x138(r31)
    stw r6, 0x13c(r31)
    stw r6, 0x140(r31)
    stw r6, 0x144(r31)
    stw r6, 0x148(r31)
    stw r6, 0x14c(r31)
    stw r6, 0x87c(r31)
    stw r5, 0x238(r31)
    stw r4, 0x23c(r31)
    stw r4, 0x240(r31)
    stw r4, 0x244(r31)
    stw r4, 0x24c(r31)
    stw r4, 0x250(r31)
    stw r4, 0x254(r31)
    stw r4, 0x254(r31)
    stw r6, 0x258(r31)
    stw r6, 0x2a8(r31)
    stw r6, 0x2ac(r31)
    stw r6, 0x2b0(r31)
    stw r6, 0x2b4(r31)
    stw r6, 0x2b8(r31)
    stw r6, 0x2bc(r31)
    stw r6, 0x2c0(r31)
    stw r6, 0x2c8(r31)
    stw r6, 0x2d0(r31)
    stw r6, 0x2d4(r31)
    stw r6, 0x2d8(r31)
    stw r6, 0x2dc(r31)
    stw r6, 0x2e0(r31)
    stw r6, 0x2e4(r31)
    stw r6, 0x2e8(r31)
    stw r0, 0x2ec(r31)
    stw r6, 0x2f0(r31)
    stw r6, 0x2f4(r31)
    stw r6, 0x2f8(r31)
    stw r6, 0x2fc(r31)
    stw r6, 0x300(r31)
    stw r6, 0x304(r31)
    stw r6, 0x308(r31)
    stw r4, 0x2a0(r31)
    stw r6, 0x2a4(r31)
    bl fn_80062090
    stfs f1, 0x174(r31)
    li r4, 0x208
    li r0, 0x100
    mr r3, r31
    stw r4, 0x858(r31)
    li r4, 0x0
    stw r0, 0x85c(r31)
    stw r0, 0x860(r31)
    stw r0, 0x864(r31)
    bl fn_80017D7C
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* GCC ve la rama NULL de DP() en las cadenas modelo → huecos → JObj (-Warray-bounds); falso positivo */
#pragma GCC diagnostic ignored "-Warray-bounds"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)
#define CF32(c, o) (((gf32*)((u8*)(c) + (o)))->v)

extern u8 lbl_802261D8[];           /* GameCfg (en bytes) */
extern gf32 lbl_802783E8;           /* 0.0 */
extern gs32 lbl_80277050;
extern gf64 lbl_80278498;           /* 1/60 */
extern gf64 lbl_802784A0;           /* 1/256 */
extern gf32 lbl_802784A8;           /* 1e-4 */
void fn_8003D2D4(void* c, s32 a, s32 b);
void fn_8003A1B4(void* c);
void fn_80060ABC(void* c);
void fn_80060AA0(void* c);
/* RKO (10/10/26 08:16) — T5.58: el 5.º de sound_queue_add es un s32 (sound_q.c lo guarda en SoundQ.extra): las
 * direcciones van con GADDR y NULL como 0 (tools/protoxtu.py) */
void sound_queue_add(s32 kind, s32 id, s32 vol, s32 x, s32 extra);
s32 sndFXCheck(s32 h);
void sndFXCtrl(s32 h, s32 a, s32 b);
void sndFXKeyOff(s32 h);
s32 fn_80061E14(gf32* pos, void* out, s32 x);
f32 fn_80062090(void);
void reset_chr_physics(void* c, s32 x);
void fn_800655C4(void* m, void* v);
s32 get_chr_action(void* c);

void fn_80016B4C(u8* c) {
    CS32(c, 0x818) = -1;
    CS32(c, 0x81C) = -1;
    CS32(c, 0x820) = -1;
    CS32(c, 0x824) = -1;
}

void reset_knockback_function_curve(u8* c, s32 x) {
    (void)x;
    CF32(c, 0x118) = lbl_802783E8.v;
    CF32(c, 0x11C) = lbl_802783E8.v;
    CF32(c, 0x120) = lbl_802783E8.v;
}

void fn_80017E9C(u8* c, s32 x);

/* ¿empieza una acción nueva? (+0x23C pedida ≠ +0x240 actual): limpia los flags de la acción anterior → 1 */
s32 check_new_action(u8* c, s32 x) {
    (void)x;
    if (CU32(c, 0x0) & 0x800) {
        CU32(c, 0x0) &= 0xFDFFF7FF;
        CS32(c, 0x23C) = CS32(c, 0x248);
    }
    if ((CU32(c, 0x0) & 0x1000) && (CU32(c, 0x12C) & 0x10000000)) {
        CU32(c, 0x0) &= 0xFDFFEFFF;
        CS32(c, 0x23C) = CS32(c, 0x248);
    }
    if (CU32(c, 0x0) & 0x02000000) { /* volver a la acción por defecto si nada lo impide */
        u32 blocked = 0;
        u32 frozen = 0;

        CU32(c, 0x0) &= ~0x02000000;
        if (CU32(c, 0x140) & 0x01000000) frozen = 1;
        if (CU32(c, 0x150) & 4) fn_80017E9C(c, 0);
        if (!(CU32(c, 0x148) & 0x08C00000)) {
            u32 f128 = CU32(c, 0x128);

            if (!(f128 & 0x40100000) && frozen == 0) {
                u32 f150 = CU32(c, 0x150);
                u32 st = f128 & 0x80000000;
                u32 alt = f150 & 0x100;

                if (alt == 0) st |= f128 & 0x38000;
                if (f150 & 0x10) blocked = 0x80000000;
                if (f150 & 0x20) blocked |= 0x30000 | 0x8000;
                if (!(st & blocked) && !(f128 & 0x100000)) {
                    if (alt != 0) fn_80017E9C(c, 0);
                    CS32(c, 0x23C) = CS32(c, 0x248);
                    CS32(c, 0x240) = -1;
                    CU32(c, 0x150) |= 0x40;
                }
            }
        }
    }
    if (CS32(c, 0x23C) < 0) return 0;
    if (CS32(c, 0x23C) == CS32(c, 0x240)) return 0;
    if (CS32(c, 0x23C) >= 0xA0) {
        CU32(c, 0x12C) &= 0xEFFFBFFC;
        CU32(c, 0x87C) &= ~0x10;
        CS32(c, 0x250) = (CS32(c, 0x23C) - 0xA0) & 0xFFF;
    } else if (!(CU32(c, 0x128) & 0x80000408)) {
        CU32(c, 0x14C) &= ~0x20000000;
    }
    if (CU32(c, 0x12C) & 0x80000000) CU32(c, 0x14C) |= 0x20000000;
    CU32(c, 0x87C) &= ~0x23;
    CU32(c, 0x12C) &= 0x7FFC7FC7;
    CU32(c, 0x14C) &= 0xA6022000;
    CU32(c, 0x138) &= ~4;
    CU32(c, 0x13C) &= ~0x20;
    if (CU32(c, 0x148) & 0x08000000) {
        CU32(c, 0x130) &= 0xD0C7BE2E;
        CU32(c, 0x134) &= ~0xE7F;
        CU32(c, 0x130) |= 0x40000000 | 4;
    } else {
        if (!(CU32(c, 0x0) & 1)) CU32(c, 0x130) &= 0xD0C7BE2E;
        else CU32(c, 0x130) &= 0x90C7BE2A;
        CU32(c, 0x134) &= ~0xE7F;
    }
    CU32(c, 0x148) &= 0xF7EBDDEF;
    if (CU32(c, 0x854) & 0x400) CU32(c, 0x854) |= 0x200;
    CU32(c, 0x854) &= ~0x800;
    fn_8003D2D4(c, 2, 0);
    if (CS32(c, 0x23C) >= 0x2000) {
        CS32(c, 0x23C) -= 0x2000;
    } else if (CS32(c, 0x23C) >= 0x1000) {
        CU32(c, 0x130) |= 0x10000000;
    }
    reset_knockback_function_curve(c, 0);
    CF32(c, 0x1D4) = lbl_802783E8.v;
    CF32(c, 0x1D8) = lbl_802783E8.v;
    CS32(c, 0x15C) = -1;
    CS32(c, 0x2B4) = -1;
    fn_8003A1B4(c);
    CS32(c, 0x160) = 0;
    CS32(c, 0x2B0) = 0;
    CS32(c, 0x2AC) = 0;
    CS32(c, 0x2A8) = 0;
    CS32(c, 0x258) = 0;
    CS32(c, 0x2D0) = 0;
    CS32(c, 0x2D4) = -1;
    return 1;
}

/* acción pedida por el mando (tabla de comandos) */
void fn_80017B20(u8* c, s32 x) {
    s32 a;

    (void)x;
    lbl_80277050.v = 0;
    a = get_chr_action(c);
    if (a >= 0 && CS32(c, 0x23C) != (a & 0x3FFF)) {
        CS32(c, 0x23C) = a & 0x3FFF;
        /* RKO (10/12/26 16:19) — T9.18a (C): faltaba el «else» del asm (lbl_80017B78): el bit 0x40 de +0x12C (acción encadenada,
         * get_chr_action con 0x8000) se ponía y se quitaba en seguida. Sin él, el j.B (224) que Kankurou encadena tras 5B>5B>5B
         * no salta (y = 0) y nunca aterriza: se quedaba congelado en 224 (build/bugs/kankuro_bbbb, comparado con Dolphin). */
        if (a & 0x8000) CU32(c, 0x12C) |= 0x40;
        else CU32(c, 0x12C) &= ~0x40;
    }
}

static void fx_sound(u8* c, s32 id, void* h) {
    if ((id & 0xF00) == 0xB00) {
        sound_queue_add(0x300, id + ((CS32(c, 0x844) - 0xB) << 8), 0x7F00, 0, (s32)GADDR(h));
    } else {
        sound_queue_add(0x30A, id, 0x7F00, 0, 0);
    }
}

/* temporizadores de la acción por frame (+0x238 = velocidad, 0x100 = 1 frame) y velocidad del movimiento */
void fn_80017088(u8* c, s32 x) {
    u8* mp = DP(u8, CU32(c, 0x114));
    f32 k;

    (void)x;
    CF32(mp, 0x10) = (f32)(lbl_80278498.v * (f64)(f32)CS32(c, 0x238) * lbl_802784A0.v);
    k = CF32(c, 0x120);
    if (lbl_802783E8.v != k) {
        f32 fr = CF32(mp, 0xC);

        if (fr >= CF32(c, 0x118) - lbl_802784A8.v && fr <= CF32(c, 0x11C)) {
            CF32(mp, 0x10) = CF32(mp, 0x10) * k;
        }
    }
    CS32(c, 0x258) += CS32(c, 0x238);
    CS32(c, 0x2A8) += CS32(c, 0x238);
    if (CS32(c, 0x2B0) > 0) {
        CS32(c, 0x2B0) -= CS32(c, 0x238);
        if (CS32(c, 0x2B0) < CS32(c, 0x238)) {
            u8* st = DP(u8, CU32(lbl_802261D8, 0x221C));

            CS32(c, 0x2B0) = 0;
            CS32(c, 0x15C) = 0;
            CS32(st, 0x34) += 1;
            CS32(c, 0x8CC) = CS32(st, 0x34);
            CU32(c, 0x148) |= 0x800;
        }
    }
    if (CS32(c, 0x2AC) > 0) {
        CS32(c, 0x2AC) -= CS32(c, 0x238);
        if (CS32(c, 0x2AC) <= 0) {
            CS32(c, 0x2AC) = 0;
            CS32(c, 0x15C) = -1;
        }
    }
    if (CS32(c, 0x2B0) == 0 && CS32(c, 0x2AC) == 0 && CS32(c, 0x2B4) >= 0) {
        CS32(c, 0x2B4) += CS32(c, 0x238);
    }
    if (CS32(c, 0x2F0) > 0) {
        CS32(c, 0x160) = -1;
        CS32(c, 0x2F0) -= CS32(c, 0x238);
        if (CS32(c, 0x2F0) <= 0 || CS32(c, 0x23C) != 1) {
            CS32(c, 0x2F0) = 0;
            CS32(c, 0x160) = 0;
        }
    }
    if ((CU32(c, 0x138) & 0x80000000) && CS32(c, 0x2AC) < 0xC00 && CS32(c, 0x2B4) <= CS32(c, 0x238)) {
        CU32(c, 0x148) |= 0x4000;
    } else {
        CU32(c, 0x148) &= ~0x4000;
    }
    if (CS32(c, 0x2F4) > 0) {
        if (((gu16*)(c + 0x3C0))->v & 0x227F) CS32(c, 0x2F4) -= CS32(c, 0x238) * 2;
        CS32(c, 0x2F4) -= CS32(c, 0x238);
        if (CS32(c, 0x2F4) <= 0) CS32(c, 0x2F4) = 0;
        fn_80060ABC(c);
        fn_80060AA0(c);
    }
    if (CS32(c, 0x83C) > 0) {
        CS32(c, 0x83C) -= CS32(c, 0x238);
        if (CS32(c, 0x83C) <= 0) {
            CS32(c, 0x83C) = 0;
            if (CS32(c, 0x838) >= 0 && (CU32(c, 0x128) & 0x80000000)) fx_sound(c, CS32(c, 0x838), NULL);
        }
    }
    if (CS32(c, 0x82C) > 0) {
        CS32(c, 0x82C) -= CS32(c, 0x238);
        if (CS32(c, 0x82C) <= 0) {
            CS32(c, 0x82C) = 0;
            if (CS32(c, 0x828) >= 0) {
                if (CS32(c, 0x840) != -1 && sndFXCheck(CS32(c, 0x840)) != -1) {
                    sndFXCtrl(CS32(c, 0x840), 7, 0);
                    sndFXKeyOff(CS32(c, 0x840));
                }
                CS32(c, 0x840) = -1;
                fx_sound(c, CS32(c, 0x828), c + 0x840);
            }
        }
    }
    if (CS32(c, 0x840) != -1 && sndFXCheck(CS32(c, 0x840)) == -1) CS32(c, 0x840) = -1;
}

/* colisión con el escenario del hueso 5 (con el flag 4 del modo): flags de suelo/pared en +0x0 */
s32 fn_80017CAC(u8* c, s32 x) {
    (void)x;
    if (CU32(lbl_802261D8, 0x8) & 4) {
        u8* j = DP(u8, CU32(DP(u8, CU32(DP(u8, CU32(c, 0x110)), 0x3C)), 0x42C));
        gf32 pos[3];
        u8 out[0x10];
        s32 r;

        pos[0].v = CF32(j, 0x50);
        pos[1].v = CF32(j, 0x60);
        pos[2].v = CF32(j, 0x70);
        r = fn_80061E14(pos, out, 1);
        CU32(c, 0x0) &= 0xFFF07FFF;
        if (r & 0x1000) CU32(c, 0x0) |= 0x8000;
        if (r & 0x40000000) CU32(c, 0x0) |= 0x80000;
        if (r & 0x8000) CU32(c, 0x0) |= 0x40000;
        if (r & 0x4000) CU32(c, 0x0) |= 0x20000;
    }
    return 0;
}

void fn_80017D7C(u8* c, s32 x) {
    (void)x;
    CU32(c, 0x0) &= 0xFFE07FFF;
    CU32(c, 0x12C) &= ~0x80000;
}

/* temporizadores de estados (efectos de +0x554, +0x810, +0x800) */
void fn_80017D98(u8* c, s32 x) {
    (void)x;
    if (CS16(c, 0x556) != 0) {
        CS16(c, 0x556)--;
        if (CS16(c, 0x556) == 0) CS16(c, 0x554) = -1;
    }
    if (CS16(c, 0x812) != 0) {
        CS16(c, 0x812)--;
        if (CS16(c, 0x812) == 0) CS16(c, 0x810) = -1;
    }
    if (CS16(c, 0x802) != 0 && !(CU32(c, 0x7FC) & 0x8000)) {
        CS16(c, 0x802)--;
        if (CS16(c, 0x802) == 0) {
            CS16(c, 0x800) = -1;
            CS16(c, 0x808) = -1;
        }
    }
    if (!(CU32(c, 0x128) & 0x80000000) && CS16(c, 0x7F4) != CS16(c, 0x7F6)) {
        CS16(c, 0x7F6) = 0;
        CS16(c, 0x7F4) = 0;
        CS16(c, 0x7F8) = -1;
    }
    if (!(CU32(c, 0x128) & 0x80000000)) CU32(c, 0x130) &= ~0x40000;
}

static void act_clear_common(u8* c) {
    s32 o;

    for (o = 0x128; o <= 0x14C; o += 4) CU32(c, o) = 0;
    CU32(c, 0x87C) = 0;
}

static void act_clear_timers(u8* c) {
    CS32(c, 0x244) = -1;
    CS32(c, 0x24C) = -1;
    CS32(c, 0x250) = -1;
    CS32(c, 0x254) = -1;
    CS32(c, 0x258) = 0;
    CS32(c, 0x2A8) = 0;
    CS32(c, 0x2AC) = 0;
    CS32(c, 0x2B0) = 0;
    CS32(c, 0x2B4) = 0;
    CS32(c, 0x2B8) = 0;
    CS32(c, 0x2BC) = 0;
    CS32(c, 0x2C0) = 0;
    CS32(c, 0x2C8) = 0;
    CS32(c, 0x2D0) = 0;
    CS32(c, 0x2D4) = 0;
}

static void act_clear_tail(u8* c) {
    s32 o;

    for (o = 0x2D8; o <= 0x2E8; o += 4) CS32(c, o) = 0;
    CS32(c, 0x2EC) = 0x1E00;
    for (o = 0x2F0; o <= 0x308; o += 4) CS32(c, o) = 0;
}

/* reiniciar el estado de combate (y volver a poner el modelo en su sitio a la altura del suelo) */
void fn_80017E9C(u8* c, s32 x) {
    gf32 p[3];

    (void)x;
    act_clear_common(c);
    CU32(c, 0x150) &= ~0x20000;
    CS32(c, 0x238) = 0x100;
    act_clear_timers(c);
    CS32(c, 0x2A0) = -1;
    CS32(c, 0x2A4) = 0;
    act_clear_tail(c);
    CS32(c, 0x86C) = 0;
    CS32(c, 0x870) = 0;
    CS32(c, 0x888) = 0;
    reset_chr_physics(c, -1);
    p[0].v = CF32(c, 0x19C);
    p[1].v = CF32(c, 0x174);
    p[2].v = CF32(c, 0x1A4);
    fn_800655C4(DP(void, CU32(c, 0x110)), (void*)p);
}

/* estado de combate inicial (chr_init) */
void fn_80017FCC(u8* c, s32 x) {
    (void)x;
    act_clear_common(c);
    CS32(c, 0x238) = 0x100;
    CS32(c, 0x23C) = -1;
    CS32(c, 0x240) = -1;
    act_clear_timers(c);
    act_clear_tail(c);
    CS32(c, 0x2A0) = -1;
    CS32(c, 0x2A4) = 0;
    CF32(c, 0x174) = fn_80062090();
    CS32(c, 0x858) = 0x208;
    CS32(c, 0x85C) = 0x100;
    CS32(c, 0x860) = 0x100;
    CS32(c, 0x864) = 0x100;
    fn_80017D7C(c, 0);
}

/* velocidad de la acción (+0x238; 0x100 = normal): la del estado de golpe (+0x85C) o la pedida */
void set_timer_decrement(u8* c, s32 v) {
    u32 f = CU32(c, 0x128);
    s32 t = 0x100;

    if ((f & 0x80000000) && !(f & 0x40000000) && CS32(c, 0x23C) != 0xCE) t = CS32(c, 0x85C);
    if (v != 0) t = v;
    CS32(c, 0x238) = t;
    CS32(DP(u8, CU32(DP(u8, CU32(c, 0x38)), 0x1C)), 0x2C) = t;
}

/* RKO (04/10/26 08:59) — T5.53: fn_80017B98, desde el asm. Por frame, flags de amenaza en +0x12C: quita 0x800 de
 * +0x148, 0x10005A03 de +0x12C y 0x10 de +0x87C; 0x1000 si fn_8010D938 o si un personaje de otro equipo tiene el bit
 * 0x80000000 de +0x128; 0xA00 si tiene 0x30000 sin 0x40800, y 0x200 si tiene 0x08000000 sin 0x40000. Recorre las 4
 * listas de equipo (centinela → +0xC) menos la suya (+0x970) y relee el nodo y su +0x128 en cada prueba, como el asm. */
s32 fn_8010D938(void* c);
extern gu32 lbl_802261C8[4];        /* centinelas de las 4 listas de equipo (ChrNode) */

void fn_80017B98(u8* c) {
    s32 t;

    CU32(c, 0x148) &= ~0x800u;
    CU32(c, 0x12C) &= 0xEFFFA5FC;
    CU32(c, 0x87C) &= ~0x10u;
    if (fn_8010D938(c) != 0) CU32(c, 0x12C) |= 0x1000;
    for (t = 0; t < 4; t++) {
        u32 head = lbl_802261C8[t].v;
        u32 n;

        if (CU32(c, 0x970) == head) continue;
        for (n = CU32(DP(u8, head), 0xC); n != 0; n = CU32(DP(u8, n), 0xC)) {
            u32 w;

            if (CU32(DP(u8, CU32(DP(u8, n), 0x0)), 0x128) & 0x80000000) CU32(c, 0x12C) |= 0x1000;
            w = CU32(DP(u8, CU32(DP(u8, n), 0x0)), 0x128);
            if ((w & 0x30000) && !(w & 0x40800)) CU32(c, 0x12C) |= 0xA00;
            w = CU32(DP(u8, CU32(DP(u8, n), 0x0)), 0x128);
            if ((w & 0x08000000) && !(w & 0x40000)) CU32(c, 0x12C) |= 0x200;
        }
    }
}

/* RKO (09/10/26 22:08) — T5.58: set_hitbox_timer, set_ang_dir y set_pow_dmg_grd, desde el asm (grupo 0x21 de la VM:
 * 0x07, 0x06 y 0x05; set_pow_dmg_grd también desde seq10.c). Parámetros del golpe que pone el script por frame. */
#include "guest/ppcfp.h"

void unused_7(void* c);                 /* blr del DOL (code_80033cd0.c) */
extern gf32 lbl_8027847C;               /* 1.0 */
extern gf32 lbl_80278480;               /* 0.25 */
extern gf32 lbl_802783E0;               /* 0.5 */
extern gf32 lbl_80278484;               /* 0.2 */
extern gf32 lbl_80278488;               /* 0.125 */
extern gf32 lbl_8027848C;               /* 1.5 */

/* temporizadores del golpe (en frames; ×0x100 = unidades de +0x238): +0x2B0 hasta que se activa (t0 < 0: -1, sin
 * temporizador) y +0x2AC cuánto dura (t1 < 0: -1). Con kind 0, +0x2B4 = 0 (cuenta desde el final); si no, -1. Un
 * t0 que da 0 activa el golpe ya: bit 0x800 de +0x148 y número de golpe nuevo (GameCfg+0x221C → +0x34) en +0x8CC,
 * con +0x15C = 0. +0x83C = +0x2B0 (releído, como el asm). */
void set_hitbox_timer(void* cp, s32 kind, s32 t0, s32 t1) {
    u8* c = (u8*)cp;

    CS32(c, 0x15C) = -1;
    fn_8003A1B4(c);
    CS32(c, 0x2B4) = kind == 0 ? 0 : -1;
    if (t0 < 0) {
        unused_7(c);
        CS32(c, 0x2B0) = -1;
    } else {
        CS32(c, 0x2B0) = (s32)((u32)t0 << 8);
        if (CS32(c, 0x2B0) == 0) {
            u8* st;
            s32 n;

            CU32(c, 0x148) |= 0x800;
            st = DP(u8, CU32(lbl_802261D8, 0x221C));
            n = CS32(st, 0x34) + 1;
            CS32(st, 0x34) = n;
            CS32(c, 0x8CC) = n;
            CS32(c, 0x15C) = 0;
        }
    }
    CS32(c, 0x2AC) = t1 < 0 ? -1 : (s32)((u32)t1 << 8);
    CS32(c, 0x83C) = CS32(c, 0x2B0);
}

/* ángulo +0x2C0 y dirección +0x2B8 del golpe; con el bit 4 (espejo) de c+0x114 → +0x0, la dirección cambia de signo.
 * Las dos se guardan como s16 extendido (slwi 16 + srawi 16). */
void set_ang_dir(void* cp, s32 ang, s32 dir) {
    u8* c = (u8*)cp;

    CS32(c, 0x2C0) = ang;
    if (CU32(DP(u8, CU32(c, 0x114)), 0x0) & 4) CS32(c, 0x2B8) = (s16)(0u - (u32)dir);
    else CS32(c, 0x2B8) = (s16)dir;
}

/* potencia +0x2BC, daño +0x2C8 y guardia +0x29C del golpe. Tipos 0-2: potencia × multiplicador +0x2C4 y, salvo con
 * el bit 0x40000000 de +0x128 o el 2 de +0x138, × (1 + 0.25 con el bit 1 de +0x154, + 0.5 con el 2, + 0.2 si es el
 * personaje 0x22 con el bit 2 de +0x854, + 0.125/0.25 con el bit 0x40000000 de GameCfg+0x8 según el +0x94 del
 * PlayerCfg). Tipo 3: × 1.5 con el bit 2 de +0x138 y el 0x10 de +0x154. Después, × 0.5 con el bit 0x40000000 de
 * +0x154 y otra vez × 0.5 si es el personaje 8 con los bits 0x01000000 y 0x80000000 de +0x0. Cada producto, en simple
 * (fmuls) y truncado (fctiwz). +0x7E0 (s16) acumula la potencia. Sonidos del golpe en +0x838/+0x834 según la fuerza
 * (+0x138 & 0x38: 8, 0x10, 0x20; si no, por la potencia releída: > 0x19, > 0x14); con el bit 0x10000000 de +0x138,
 * 0x206-0x208/0x209-0x20B, y si no 0x200-0x202/0x203-0x205. */
void set_pow_dmg_grd(void* cp, s32 kind, s32 pow, s32 dmg, s32 grd) {
    u8* c = (u8*)cp;
    s32 v = pow;
    u32 f138;
    s32 a;

    switch (kind) {
    case 0:
    case 1:
    case 2: {
        u32 f154;
        f32 k;

        v = PPC_FCTIWZ(PPC_FMULS((f32)pow, CF32(c, 0x2C4)));
        if (CU32(c, 0x128) & 0x40000000) break;
        if (CU32(c, 0x138) & 2) break;
        f154 = CU32(c, 0x154);
        k = lbl_8027847C.v;
        if (f154 & 1) k = k + lbl_80278480.v;
        if (f154 & 2) k = k + lbl_802783E0.v;
        if (CS32(c, 0x1C) == 0x22 && (CU32(c, 0x854) & 2)) k = k + lbl_80278484.v;
        if ((CU32(lbl_802261D8, 0x8) & 0x40000000) && CU32(c, 0x34) != 0) {
            s32 t = CS32(DP(u8, CU32(c, 0x34)), 0x94);

            if (t == 1) k = k + lbl_80278488.v;
            else if (t == 2) k = k + lbl_80278480.v;
        }
        v = PPC_FCTIWZ(PPC_FMULS((f32)v, k));
        break;
    }
    case 3:
        if ((CU32(c, 0x138) & 2) && (CU32(c, 0x154) & 0x10)) v = PPC_FCTIWZ(PPC_FMULS((f32)pow, lbl_8027848C.v));
        break;
    }
    if (CU32(c, 0x154) & 0x40000000) v = PPC_FCTIWZ(PPC_FMULS((f32)v, lbl_802783E0.v));
    if (CS32(c, 0x1C) == 8 && (CU32(c, 0x0) & 0x01000000) && (CU32(c, 0x0) & 0x80000000)) {
        v = PPC_FCTIWZ(PPC_FMULS((f32)v, lbl_802783E0.v));
    }
    CS32(c, 0x2BC) = v;
    CS32(c, 0x2C8) = dmg;
    CS32(c, 0x29C) = grd;
    CS16(c, 0x7E0) = (s16)(CS16(c, 0x7E0) + v);
    f138 = CU32(c, 0x138);
    switch (f138 & 0x38) {
    case 0x08: a = 0; break;
    case 0x10: a = 1; break;
    case 0x20: a = 2; break;
    default:
        if (CS32(c, 0x2BC) > 0x19) a = 2;
        else if (CS32(c, 0x2BC) > 0x14) a = 1;
        else a = 0;
        break;
    }
    if (f138 & 0x10000000) a += 6;
    CS32(c, 0x838) = 0x200 + a;
    CS32(c, 0x834) = 0x203 + a;
}

/* RKO (09/10/26 22:38) — T5.58: fn_80017664 y damage_rumble_if_not_cpu, desde el asm (stubs alcanzados de este fichero). */
int TskSendMsg(int msg);
void PadRumbleAdd(s32 pad, s32 a, s32 b);

/* mensaje 0x100 a las tareas con el bloque de GameCfg+0x221C: +0x5C = 0x14, +0x60 = c+0x4, +0x64 = x, +0x68 = y (el
 * asm relee GameCfg+0x221C antes de cada escritura). Lo llaman el fin de combate y los golpes (x = -0xA, -0x100…). */
void fn_80017664(void* cp, s32 x, s32 y) {
    u8* c = (u8*)cp;

    CS32(DP(u8, CU32(lbl_802261D8, 0x221C)), 0x5C) = 0x14;
    CU32(DP(u8, CU32(lbl_802261D8, 0x221C)), 0x60) = CU32(c, 0x4);
    CS32(DP(u8, CU32(lbl_802261D8, 0x221C)), 0x64) = x;
    CS32(DP(u8, CU32(lbl_802261D8, 0x221C)), 0x68) = y;
    TskSendMsg(0x100);
}

/* vibración del mando del personaje (+0x18) si no lo lleva la CPU (+0x10 == 0); a y b pasan tal cual */
void damage_rumble_if_not_cpu(u8* c, s32 a, s32 b) {
    if (CS32(c, 0x10) == 0) PadRumbleAdd(CS32(c, 0x18), a, b);
}

/* RKO (12/10/26 22:05) — T5.63: rev2_knockback_modify, set_knockback_function_curve y set_knockback_function_curve_2, desde
 * el asm. Curva de función del empuje: +0x118 valor inicial, +0x11C final y +0x120 la pendiente por frame (diferencia /
 * (n/60), n en frames; la versión 1 suma la diferencia al divisor). El bit 0x10 de +0x12C la bloquea (las dos «set» no
 * hacen nada con él; rev2_knockback_modify lo pone). Las llaman los casos 0x15 del grupo 0x24 (seq12.c).
 * rev2_knockback_modify(c, x): con el rival (+0x40) en retroceso (+0x2D4 ≥ 0): bloquea la curva y, con +0x2D4 = 0, cuenta
 * los frames que le quedan a la animación del rival (fin y frame actual de su reproductor +0x114, redondeo de 60·t − 1 con
 * mínimo 0, como fn_800B7D1C) + 1; n = rival+0x2D0 + x + eso (o + el +0x2D4 no nulo); curva desde el frame actual del
 * propio reproductor hasta el fin de su animación en n frames. El +0x40 y su +0x2D4 se releen tras la escritura de +0x12C,
 * como el asm; los dos +0x114 se leen antes. */
extern gf32 lbl_802783E4;               /* 60.0 */

/* frames que faltan: round(60·t) − 1, como mínimo 0 (fcmpo + ble: con NaN resta 0.5) */
static s32 kb_frames(f32 t) {
    f32 x = PPC_FMULS(lbl_802783E4.v, t);
    s32 n;

    if (x > lbl_802783E8.v) n = PPC_FCTIWZ(PPC_FADDS(lbl_802783E0.v, x));
    else n = PPC_FCTIWZ(PPC_FSUBS(x, lbl_802783E0.v));
    n = (s32)((u32)n - 1u);
    return n < 0 ? 0 : n;
}

void rev2_knockback_modify(u8* c, s32 x) {
    u8* o = DP(u8, CU32(c, 0x40));
    u32 mp = CU32(c, 0x114);
    u32 om = CU32(o, 0x114);
    u32 n;
    f32 k;

    if (CS32(o, 0x2D4) < 0) return;
    CU32(c, 0x12C) |= 0x10;
    o = DP(u8, CU32(c, 0x40));
    n = CU32(o, 0x2D4);
    if (n == 0) {
        s32 e = kb_frames(CF32(DP(u8, CU32(DP(u8, om), 0x1C)), 0xC));
        s32 f = kb_frames(CF32(DP(u8, om), 0xC));

        n = (u32)e - (u32)f + 1u;
    }
    n = CU32(o, 0x2D0) + ((u32)x + n);
    CF32(c, 0x118) = CF32(DP(u8, mp), 0xC);
    k = PPC_FDIVS((f32)(s32)n, lbl_802783E4.v);
    CF32(c, 0x11C) = CF32(DP(u8, CU32(DP(u8, mp), 0x1C)), 0xC);
    CF32(c, 0x120) = PPC_FDIVS(PPC_FSUBS(CF32(c, 0x11C), CF32(c, 0x118)), k);
}

void set_knockback_function_curve(u8* c, s32 x, f32 a, f32 b) {
    f32 k, d;

    if (CU32(c, 0x12C) & 0x10) return;
    CF32(c, 0x118) = a;
    CF32(c, 0x11C) = b;
    k = PPC_FDIVS((f32)x, lbl_802783E4.v);
    d = PPC_FSUBS(CF32(c, 0x11C), CF32(c, 0x118));
    CF32(c, 0x120) = PPC_FDIVS(d, PPC_FADDS(k, d));
}

void set_knockback_function_curve_2(u8* c, s32 x, f32 a, f32 b) {
    f32 k;

    if (CU32(c, 0x12C) & 0x10) return;
    CF32(c, 0x118) = a;
    CF32(c, 0x11C) = b;
    k = PPC_FDIVS((f32)x, lbl_802783E4.v);
    CF32(c, 0x120) = PPC_FDIVS(PPC_FSUBS(CF32(c, 0x11C), CF32(c, 0x118)), k);
}

/* RKO (15/10/26 19:52) — T5.66: modify_attack_power (1 llamada como stub, desde 0x21/20 de seq12.c), desde el asm:
 * +0x2C4 += v (fadds con frA = el valor viejo) y se recorta a [0.5, 1.5]. Las comparaciones son fcmpo + ble/bge: con
 * NaN no se recorta (el bloque bajo un ble solo corre si a > b, el de un bge solo si a < b). Cada paso relee el campo. */
void modify_attack_power(void* c, f32 v) {
    CF32(c, 0x2C4) = PPC_FADDS(CF32(c, 0x2C4), v);
    if (CF32(c, 0x2C4) > lbl_8027848C.v) CF32(c, 0x2C4) = lbl_8027848C.v;
    if (CF32(c, 0x2C4) < lbl_802783E0.v) CF32(c, 0x2C4) = lbl_802783E0.v;
}

/* RKO (29/10/26 11:20) — T5.77 (P2): C del port de set_attack_power, set_rev, set_rev2 y fn_80017610, desde el asm de GNT4 (SCON4
 * no los parchea; cmpver: iguales en las dos versiones).
 *  - set_attack_power(c, v): +0x2C4 = v acotado a [lbl_802783E0, lbl_8027848C] (fcmpo + ble/bge: con NaN se queda v).
 *  - set_rev(c, x): +0x2D0 = x << 8. set_rev2(c, x): +0x2D4 = x << 8, o -1 con x < 0.
 *  - fn_80017610(c) (grupo 0x25 de seq12.c): evento 0x15 del escenario (GameCfg+0x221C: +0x5C = 0x15, +0x60 = +0x4
 *    de c) y mensaje 0x100 a las tareas; devuelve el +0x5C del escenario releído tras el mensaje. */
void set_attack_power(void* c, f32 v);
void set_rev(void* c, s32 x);
void set_rev2(void* c, s32 x);
s32 fn_80017610(void* c);

void set_attack_power(void* c, f32 v) {
    CF32(c, 0x2C4) = v;
    if (CF32(c, 0x2C4) > lbl_8027848C.v) CF32(c, 0x2C4) = lbl_8027848C.v;
    if (CF32(c, 0x2C4) < lbl_802783E0.v) CF32(c, 0x2C4) = lbl_802783E0.v;
}

void set_rev(void* c, s32 x) {
    CU32(c, 0x2D0) = (u32)x << 8;
}

void set_rev2(void* c, s32 x) {
    if (x < 0)
        CS32(c, 0x2D4) = -1;
    else
        CU32(c, 0x2D4) = (u32)x << 8;
}

s32 fn_80017610(void* c) {
    CS32(DP(u8, CU32(lbl_802261D8, 0x221C)), 0x5C) = 0x15;
    CU32(DP(u8, CU32(lbl_802261D8, 0x221C)), 0x60) = CU32(c, 0x4);
    TskSendMsg(0x100);
    return CS32(DP(u8, CU32(lbl_802261D8, 0x221C)), 0x5C);
}
#endif
