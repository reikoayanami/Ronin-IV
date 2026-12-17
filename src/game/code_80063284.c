/* RKO (04/10/26 08:54) — T5.53: game/code_80063284.c (0x80063284-0x80063D10, G4NJDA; trozo sin nombre en el hueco entre chr_misc.c y scene_draw.c; decomp propio desde el asm de GNT4): agarres y su ruptura (throw_break_check, throw_logic, is_throw_connected, 3 funciones). SCON4 engancha throw_break_check con dos C2 (+0x3C «Remove Port Priority on Throw Breaks», +0x68 «X+Y Does Not Throw Break»; inventory.csv) → MatchingFor(G4NJDA); en el port, if (SCON4()) donde toque. En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_8004189C();
void fn_800419F8();
void fn_80060AA0();
void fn_80061970();
void fn_80063D10();
void fn_8006EA0C();
void get_distance_between_players();
extern const gf64 lbl_80278ED0;
void stats_update_total_num_of_throws();
void stats_update_total_throw_cancel_rate();
void throw_break_check();
void throw_logic();
void is_throw_connected();

asm void throw_break_check() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    lwz r3, 0x128(r3)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_8006336C
    lwz r5, 0x954(r4)
    cmplwi r5, 0x0
    beq lbl_8006336C
    lwz r0, 0x128(r5)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_800633C4
    lwz r0, 0x2f8(r5)
    li r6, 0x0
    cmpwi r0, 0x0
    ble lbl_8006331C
    lis r3, 0x40
    lwz r0, 0x140(r5)
    addi r3, r3, 0xf
    and r3, r3, r0
    subis r0, r3, 0x40
    cmplwi r0, 0xf
    bne lbl_800632EC
    li r6, 0x1
    b lbl_8006331C
lbl_800632EC:
    lhz r0, 0x3c0(r5)
    andi. r0, r0, 0x2230
    bne lbl_80063304
    lwz r0, 0x154(r5)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8006331C
lbl_80063304:
    li r0, 0x0
    stw r0, 0x2f8(r5)
    lwz r0, 0x140(r5)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_8006331C
    li r6, 0x1
lbl_8006331C:
    lwz r0, 0x154(r5)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800633C4
    lwz r0, 0x134(r5)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_800633C4
    cmpwi r6, 0x0
    beq lbl_800633C4
    li r0, 0x0
    li r3, 0x1
    stw r0, 0x2f4(r5)
    stw r0, 0x2f8(r5)
    lwz r0, 0x148(r4)
    oris r0, r0, 0x400
    stw r0, 0x148(r4)
    lwz r0, 0x148(r5)
    oris r0, r0, 0x400
    stw r0, 0x148(r5)
    bl stats_update_total_throw_cancel_rate
    b lbl_800633C4
lbl_8006336C:
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_800633C4
    lwz r3, 0x96c(r4)
    addi r0, r3, 0x1
    stw r0, 0x96c(r4)
    lwz r0, 0x96c(r4)
    cmpwi r0, 0x28
    bge lbl_800633C4
    lwz r3, 0x958(r4)
    cmplwi r3, 0x0
    beq lbl_800633C4
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800633C4
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 8, 8
    bne lbl_800633C4
    li r0, 0x5
    stw r0, 0x2e4(r4)
    lwz r0, 0x148(r4)
    ori r0, r0, 0x100
    stw r0, 0x148(r4)
lbl_800633C4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void throw_logic() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr. r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    stw r28, 0x10(r1)
    beq lbl_80063944
    lwz r0, 0x110(r30)
    cmplwi r0, 0x0
    beq lbl_80063944
    li r3, 0x0
    bl fn_80061970
    cmpwi r3, 0x0
    beq lbl_80063440
    lwz r0, 0x7fc(r29)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8006342C
    mr r3, r29
    bl fn_80060AA0
lbl_8006342C:
    lwz r0, 0x7fc(r30)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_80063440
    mr r3, r30
    bl fn_80060AA0
lbl_80063440:
    lwz r0, 0x7fc(r29)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800635A8
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80063598
    lwz r0, 0x964(r29)
    cmplwi r0, 0x0
    beq lbl_800635A0
    stw r0, 0x954(r29)
    li r4, 0x0
    li r0, -0x1
    lwz r5, 0x954(r29)
    lwz r3, 0x968(r5)
    stw r3, 0x958(r5)
    stw r4, 0x7fc(r29)
    lwz r3, 0x148(r29)
    oris r3, r3, 0x40
    stw r3, 0x148(r29)
    stw r4, 0x86c(r29)
    stw r4, 0x870(r29)
    stw r0, 0x240(r29)
    lwz r3, 0x114(r29)
    bl fn_8006EA0C
    lwz r3, 0x954(r29)
    lis r5, 0x80
    li r4, 0x0
    li r0, -0x1
    stw r5, 0x148(r3)
    lwz r3, 0x954(r29)
    stw r4, 0x86c(r3)
    lwz r3, 0x954(r29)
    stw r4, 0x870(r3)
    lha r4, 0x800(r29)
    lwz r3, 0x954(r29)
    sth r4, 0x80a(r3)
    lwz r3, 0x954(r29)
    stw r0, 0x240(r3)
    lwz r3, 0x954(r29)
    lwz r3, 0x114(r3)
    bl fn_8006EA0C
    lwz r0, 0x14c(r29)
    rlwinm. r0, r0, 0, 13, 14
    beq lbl_800635A0
    lwz r3, 0x970(r29)
    lwz r31, 0xc(r3)
    b lbl_8006358C
lbl_800634FC:
    lwz r4, 0x0(r31)
    cmplw r4, r29
    beq lbl_80063588
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_80063588
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_80063588
    lwz r3, 0x964(r29)
    li r5, 0x0
    li r0, -0x1
    stw r3, 0x954(r4)
    lwz r4, 0x954(r29)
    lwz r3, 0x0(r31)
    lwz r4, 0x968(r4)
    lwz r3, 0x954(r3)
    stw r4, 0x958(r3)
    lwz r3, 0x0(r31)
    stw r5, 0x7fc(r3)
    lwz r4, 0x0(r31)
    lwz r3, 0x148(r4)
    oris r3, r3, 0x40
    stw r3, 0x148(r4)
    lwz r3, 0x0(r31)
    stw r5, 0x86c(r3)
    lwz r3, 0x0(r31)
    stw r5, 0x870(r3)
    lha r4, 0x800(r29)
    lwz r3, 0x0(r31)
    sth r4, 0x800(r3)
    lwz r3, 0x0(r31)
    stw r0, 0x240(r3)
    lwz r3, 0x0(r31)
    lwz r3, 0x114(r3)
    bl fn_8006EA0C
lbl_80063588:
    lwz r31, 0xc(r31)
lbl_8006358C:
    cmplwi r31, 0x0
    bne lbl_800634FC
    b lbl_800635A0
lbl_80063598:
    li r0, -0x1
    sth r0, 0x808(r29)
lbl_800635A0:
    li r0, 0x0
    stw r0, 0x7fc(r29)
lbl_800635A8:
    lwz r0, 0x7fc(r30)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_80063710
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80063700
    lwz r0, 0x964(r30)
    cmplwi r0, 0x0
    beq lbl_80063708
    stw r0, 0x954(r30)
    li r4, 0x0
    li r0, -0x1
    lwz r5, 0x954(r30)
    lwz r3, 0x968(r5)
    stw r3, 0x958(r5)
    stw r4, 0x7fc(r30)
    lwz r3, 0x148(r30)
    oris r3, r3, 0x40
    stw r3, 0x148(r30)
    stw r4, 0x86c(r30)
    stw r4, 0x870(r30)
    stw r0, 0x240(r30)
    lwz r3, 0x114(r30)
    bl fn_8006EA0C
    lwz r3, 0x954(r30)
    lis r5, 0x80
    li r4, 0x0
    li r0, -0x1
    stw r5, 0x148(r3)
    lwz r3, 0x954(r30)
    stw r4, 0x86c(r3)
    lwz r3, 0x954(r30)
    stw r4, 0x870(r3)
    lha r4, 0x800(r30)
    lwz r3, 0x954(r30)
    sth r4, 0x80a(r3)
    lwz r3, 0x954(r30)
    stw r0, 0x240(r3)
    lwz r3, 0x954(r30)
    lwz r3, 0x114(r3)
    bl fn_8006EA0C
    lwz r0, 0x14c(r30)
    rlwinm. r0, r0, 0, 13, 14
    beq lbl_80063708
    lwz r3, 0x970(r30)
    lwz r31, 0xc(r3)
    b lbl_800636F4
lbl_80063664:
    lwz r4, 0x0(r31)
    cmplw r4, r30
    beq lbl_800636F0
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_800636F0
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_800636F0
    lwz r3, 0x964(r30)
    li r5, 0x0
    li r0, -0x1
    stw r3, 0x954(r4)
    lwz r4, 0x954(r30)
    lwz r3, 0x0(r31)
    lwz r4, 0x968(r4)
    lwz r3, 0x954(r3)
    stw r4, 0x958(r3)
    lwz r3, 0x0(r31)
    stw r5, 0x7fc(r3)
    lwz r4, 0x0(r31)
    lwz r3, 0x148(r4)
    oris r3, r3, 0x40
    stw r3, 0x148(r4)
    lwz r3, 0x0(r31)
    stw r5, 0x86c(r3)
    lwz r3, 0x0(r31)
    stw r5, 0x870(r3)
    lha r4, 0x800(r30)
    lwz r3, 0x0(r31)
    sth r4, 0x800(r3)
    lwz r3, 0x0(r31)
    stw r0, 0x240(r3)
    lwz r3, 0x0(r31)
    lwz r3, 0x114(r3)
    bl fn_8006EA0C
lbl_800636F0:
    lwz r31, 0xc(r31)
lbl_800636F4:
    cmplwi r31, 0x0
    bne lbl_80063664
    b lbl_80063708
lbl_80063700:
    li r0, -0x1
    sth r0, 0x808(r30)
lbl_80063708:
    li r0, 0x0
    stw r0, 0x7fc(r30)
lbl_80063710:
    lwz r0, 0x130(r29)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80063944
    lwz r0, 0x128(r29)
    andis. r0, r0, 0x4010
    bne lbl_80063944
    lwz r0, 0x128(r30)
    andis. r0, r0, 0x4010
    bne lbl_80063944
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 5, 6
    bne lbl_80063944
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 5, 6
    bne lbl_80063944
    mr r3, r29
    mr r4, r30
    bl is_throw_connected
    mr r28, r3
    mr r3, r30
    mr r4, r29
    bl is_throw_connected
    mr r31, r3
    or. r0, r28, r31
    beq lbl_80063944
    cmpw r28, r31
    bne lbl_800637BC
    lwz r0, 0x7fc(r29)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_80063794
    lwz r0, 0x148(r29)
    oris r0, r0, 0x60
    stw r0, 0x148(r29)
lbl_80063794:
    lwz r0, 0x7fc(r30)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800637AC
    lwz r0, 0x148(r30)
    oris r0, r0, 0x60
    stw r0, 0x148(r30)
lbl_800637AC:
    li r0, 0x0
    stw r0, 0x7fc(r29)
    stw r0, 0x7fc(r30)
    b lbl_80063944
lbl_800637BC:
    cmpwi r28, 0x0
    beq lbl_80063880
    bge lbl_800637D4
    cmpwi r28, -0x1
    bge lbl_800637E0
    b lbl_80063880
lbl_800637D4:
    cmpwi r28, 0x2
    bge lbl_80063880
    b lbl_800637FC
lbl_800637E0:
    lwz r0, 0x7fc(r29)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_80063880
    lwz r0, 0x148(r29)
    oris r0, r0, 0x60
    stw r0, 0x148(r29)
    b lbl_80063880
lbl_800637FC:
    lwz r4, 0x148(r29)
    li r3, 0x0
    li r0, -0x1
    rlwinm r4, r4, 0, 11, 9
    stw r4, 0x148(r29)
    lwz r4, 0x148(r29)
    oris r4, r4, 0x40
    stw r4, 0x148(r29)
    stw r3, 0x7fc(r29)
    stw r30, 0x954(r29)
    stw r0, 0x240(r29)
    lwz r3, 0x114(r29)
    bl fn_8006EA0C
    mr r4, r29
    li r3, 0x1
    bl stats_update_total_num_of_throws
    lwz r3, 0x2c0(r29)
    li r0, -0x1
    stw r3, 0x88c(r30)
    lwz r4, 0x1b0(r29)
    lwz r3, 0x2b8(r29)
    add r3, r4, r3
    stw r3, 0x890(r30)
    lwz r3, 0x148(r30)
    oris r3, r3, 0x80
    stw r3, 0x148(r30)
    stw r29, 0x958(r30)
    stw r29, 0x95c(r30)
    stw r0, 0x240(r30)
    lha r0, 0x800(r29)
    sth r0, 0x80a(r30)
    lwz r3, 0x114(r30)
    bl fn_8006EA0C
lbl_80063880:
    cmpwi r31, 0x0
    beq lbl_80063944
    bge lbl_80063898
    cmpwi r31, -0x1
    bge lbl_800638A4
    b lbl_80063944
lbl_80063898:
    cmpwi r31, 0x2
    bge lbl_80063944
    b lbl_800638C0
lbl_800638A4:
    lwz r0, 0x7fc(r30)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_80063944
    lwz r0, 0x148(r30)
    oris r0, r0, 0x60
    stw r0, 0x148(r30)
    b lbl_80063944
lbl_800638C0:
    lwz r4, 0x148(r30)
    li r3, 0x0
    li r0, -0x1
    rlwinm r4, r4, 0, 11, 9
    stw r4, 0x148(r30)
    lwz r4, 0x148(r30)
    oris r4, r4, 0x40
    stw r4, 0x148(r30)
    stw r3, 0x7fc(r30)
    stw r29, 0x954(r30)
    stw r0, 0x240(r30)
    lwz r3, 0x114(r30)
    bl fn_8006EA0C
    mr r4, r30
    li r3, 0x1
    bl stats_update_total_num_of_throws
    lwz r3, 0x2c0(r30)
    li r0, -0x1
    stw r3, 0x88c(r29)
    lwz r4, 0x1b0(r30)
    lwz r3, 0x2b8(r30)
    add r3, r4, r3
    stw r3, 0x890(r29)
    lwz r3, 0x148(r29)
    oris r3, r3, 0x80
    stw r3, 0x148(r29)
    stw r30, 0x958(r29)
    stw r30, 0x95c(r29)
    stw r0, 0x240(r29)
    lha r0, 0x800(r30)
    sth r0, 0x80a(r29)
    lwz r3, 0x114(r29)
    bl fn_8006EA0C
lbl_80063944:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void is_throw_connected() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    mr r30, r4
    li r5, 0x0
    bl fn_8004189C
    mr r31, r3
    mr r3, r29
    mr r4, r30
    li r5, 0x0
    bl fn_800419F8
    lha r0, 0x800(r29)
    cmpwi r0, 0x0
    bge lbl_800639BC
    li r3, 0x0
    b lbl_80063CEC
lbl_800639BC:
    lwz r4, 0x7fc(r29)
    cmplwi r4, 0x0
    bne lbl_800639D0
    li r3, 0x0
    b lbl_80063CEC
lbl_800639D0:
    lwz r0, 0x2ec(r29)
    cmpwi r0, 0x0
    ble lbl_800639E4
    li r3, 0x0
    b lbl_80063CEC
lbl_800639E4:
    lwz r0, 0x868(r30)
    cmpwi r0, 0x0
    beq lbl_800639F8
    li r3, 0x0
    b lbl_80063CEC
lbl_800639F8:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80063A18
    lwz r0, 0x150(r30)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80063A18
    li r3, 0x0
    b lbl_80063CEC
lbl_80063A18:
    lwz r0, 0x148(r29)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_80063A2C
    li r3, 0x0
    b lbl_80063CEC
lbl_80063A2C:
    lwz r5, 0x12c(r29)
    rlwinm. r0, r5, 0, 5, 5
    beq lbl_80063A40
    li r3, 0x0
    b lbl_80063CEC
lbl_80063A40:
    lwz r3, 0x128(r29)
    andis. r0, r3, 0xa000
    beq lbl_80063A54
    li r3, 0x0
    b lbl_80063CEC
lbl_80063A54:
    lwz r0, 0x128(r30)
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_80063A80
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 13, 13
    bne lbl_80063A80
    lwz r0, 0x138(r30)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_80063A80
    li r3, 0x0
    b lbl_80063CEC
lbl_80063A80:
    andis. r0, r3, 0x104
    beq lbl_80063A90
    li r3, 0x0
    b lbl_80063CEC
lbl_80063A90:
    rlwinm. r0, r4, 0, 24, 24
    beq lbl_80063AC0
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_80063AB0
    andi. r0, r3, 0x2800
    beq lbl_80063AC0
    li r3, 0x0
    b lbl_80063CEC
lbl_80063AB0:
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80063AC0
    li r3, 0x0
    b lbl_80063CEC
lbl_80063AC0:
    rlwinm. r0, r5, 0, 17, 17
    bne lbl_80063AD0
    li r3, 0x0
    b lbl_80063CEC
lbl_80063AD0:
    rlwinm. r0, r4, 0, 23, 23
    beq lbl_80063B5C
    rlwinm. r0, r5, 0, 13, 13
    bne lbl_80063AE8
    li r3, 0x0
    b lbl_80063CEC
lbl_80063AE8:
    lwz r3, 0x110(r29)
    lfd f2, lbl_80278ED0(r2)
    lwz r3, 0x3c(r3)
    lfs f0, 0x174(r29)
    lwz r3, 0x2c4(r3)
    fadd f2, f2, f0
    lfs f0, 0x60(r3)
    fcmpo cr0, f0, f2
    bge lbl_80063B14
    li r3, 0x0
    b lbl_80063CEC
lbl_80063B14:
    lwz r3, 0x110(r30)
    lwz r3, 0x3c(r3)
    lwz r3, 0x2c4(r3)
    lfs f0, 0x60(r3)
    fcmpo cr0, f0, f2
    bge lbl_80063B34
    li r3, -0x1
    b lbl_80063CEC
lbl_80063B34:
    fabs f31, f1
    mr r3, r30
    bl fn_80063D10
    lfs f2, 0x804(r29)
    frsp f0, f31
    fadds f1, f2, f1
    fcmpo cr0, f0, f1
    ble lbl_80063B5C
    li r3, -0x1
    b lbl_80063CEC
lbl_80063B5C:
    lwz r0, 0x854(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80063B70
    li r3, -0x1
    b lbl_80063CEC
lbl_80063B70:
    lwz r0, 0x2f0(r30)
    cmpwi r0, 0x0
    beq lbl_80063B84
    li r3, -0x1
    b lbl_80063CEC
lbl_80063B84:
    lwz r0, 0x130(r30)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80063B98
    li r3, -0x1
    b lbl_80063CEC
lbl_80063B98:
    lwz r3, 0x148(r29)
    rlwinm. r0, r3, 0, 10, 10
    bne lbl_80063BB4
    rlwinm. r0, r3, 0, 8, 9
    beq lbl_80063BB4
    li r3, -0x1
    b lbl_80063CEC
lbl_80063BB4:
    lwz r3, 0x148(r30)
    rlwinm. r0, r3, 0, 10, 10
    bne lbl_80063BD0
    rlwinm. r0, r3, 0, 8, 9
    beq lbl_80063BD0
    li r3, -0x1
    b lbl_80063CEC
lbl_80063BD0:
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_80063BF0
    lwz r3, 0x128(r30)
    clrrwi. r0, r3, 31
    beq lbl_80063C24
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_80063C24
lbl_80063BF0:
    lwz r0, 0x128(r30)
    clrrwi. r3, r0, 31
    beq lbl_80063C08
    lwz r0, 0x138(r30)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_80063C24
lbl_80063C08:
    cmplwi r3, 0x0
    beq lbl_80063C24
    lwz r0, 0x2b4(r30)
    cmpwi r0, 0x0
    bgt lbl_80063C24
    li r3, -0x1
    b lbl_80063CEC
lbl_80063C24:
    mr r3, r30
    bl fn_80063D10
    lfs f0, 0x804(r29)
    mr r3, r29
    mr r4, r30
    fadds f31, f0, f1
    bl get_distance_between_players
    fcmpo cr0, f1, f31
    ble lbl_80063C50
    li r3, -0x1
    b lbl_80063CEC
lbl_80063C50:
    cmpwi r31, -0xe38
    blt lbl_80063C60
    cmpwi r31, 0xe38
    ble lbl_80063C68
lbl_80063C60:
    li r3, -0x1
    b lbl_80063CEC
lbl_80063C68:
    lwz r3, 0x7fc(r29)
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_80063C9C
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80063C88
    li r3, -0x1
    b lbl_80063CEC
lbl_80063C88:
    lwz r0, 0x128(r30)
    clrlwi. r0, r0, 31
    beq lbl_80063C9C
    li r3, 0x1
    b lbl_80063CEC
lbl_80063C9C:
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_80063CCC
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80063CB8
    li r3, -0x1
    b lbl_80063CEC
lbl_80063CB8:
    lwz r0, 0x128(r30)
    rlwinm. r0, r0, 0, 26, 27
    beq lbl_80063CCC
    li r3, 0x1
    b lbl_80063CEC
lbl_80063CCC:
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80063CE8
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80063CE8
    li r3, 0x1
    b lbl_80063CEC
lbl_80063CE8:
    li r3, -0x1
lbl_80063CEC:
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

#else
/* RKO (04/10/26 09:03) — T5.53: C del port de code_80063284.c, escrito desde el asm de GNT4. Personajes de combate (ChrP,
 * include/game/chr.h) por desplazamiento con CU32/CS32/CS16, como el asm. Los punteros que el asm solo pasa a un callee
 * (sin leerlos) van con GP_RAW, sin comprobar la ventana. */
#include "game/chr.h"
#include <math.h>

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)
#define CU16(c, o) (((gu16*)((u8*)(c) + (o)))->v)
#define CF32(c, o) (((gf32*)((u8*)(c) + (o)))->v)

s32 fn_80061970(void);                                   /* el asm le pasa r3 = 0, que no lee */
void fn_80060AA0(void* c);
s32 fn_8006EA0C(void* p);
void stats_update_total_num_of_throws(s32 n, void* c);
void stats_update_total_throw_cancel_rate(s32 n, void* c);
s32 is_throw_connected(void* a, void* b);
s32 fn_8004189C(void* a, void* b, s32 x);
f32 fn_800419F8(void* a, void* b, s32 x);
f32 fn_80063D10(void);                                   /* el asm le pasa r3 = b, que no lee */
f32 get_distance_between_players(void* a, void* b);
extern const gf64 lbl_80278ED0;                          /* margen de altura (doble) */

/* RKO (04/10/26 09:03) — T5.53: ruptura de agarre, cada frame (chr_update). Con 0x40000000 en +0x128 y rival agarrado
 * en +0x954 (que tenga 0x00100000 en su +0x128): r6 = 1 si el rival, con +0x2F8 > 0, tiene los bits 0x0040000F de
 * +0x140, o si sus botones (+0x3C0: 0x2230) o +0x154 (0x400) ponen +0x2F8 a 0 y tiene 0x00400000 en +0x140. Si r6 y el
 * rival no tiene 0x01000000 en +0x154 ni 0x4 en +0x134: rompe el agarre (+0x2F4/+0x2F8 a 0, 0x04000000 en +0x148 de
 * los dos y la estadística). Sin rival: con 0x00100000 en +0x128, cuenta en +0x96C y, antes de 40 frames, si el
 * agarrador +0x958 tiene 0x8000 en +0x128 y no hay 0x00800000 en +0x148, +0x2E4 = 5 y 0x100 en +0x148.
 * SCON4 (dos C2, inventory.csv):
 *  - +0x3C «Remove Port Priority on Throw Breaks»: si el puerto (+0x4) del llamador es mayor que el del rival y +0x2F8
 *    vale 0x200, el rival pasa a 0x201 (el r0 comparado sigue siendo 0x200). La cueva lee el puerto de r25, que en el
 *    único llamador (chr_update, 0x80055214) es el propio personaje: aquí, c;
 *  - +0x68 «X+Y Does Not Throw Break»: con 0x2200 (X+Y) a la vez en +0x3C0 cuenta como sin botones, y la máscara
 *    pasa de 0x2230 a 0x0230. */
void throw_break_check(void* cp) {
    u8* c = (u8*)cp;
    u32 f = CU32(c, 0x128);

    if ((f & 0x40000000) && CU32(c, 0x954) != 0) {
        u8* r = DP(u8, CU32(c, 0x954));
        s32 brk = 0;
        s32 v;

        if (!(CU32(r, 0x128) & 0x00100000)) return;
        v = CS32(r, 0x2F8);
        if (SCON4()) {
            s32 mine = CS32(c, 0x4);

            if (mine > CS32(r, 0x4) && v == 0x200) CS32(r, 0x2F8) = 0x201;
        }
        if (v > 0) {
            if ((CU32(r, 0x140) & 0x0040000F) == 0x0040000F) {
                brk = 1;
            } else {
                u32 h = CU16(r, 0x3C0);

                if (SCON4()) {
                    if ((h & 0x2200) == 0x2200) h = 0;
                    h &= 0x0230;
                } else {
                    h &= 0x2230;
                }
                if (h != 0 || (CU32(r, 0x154) & 0x400)) {
                    CS32(r, 0x2F8) = 0;
                    if (CU32(r, 0x140) & 0x00400000) brk = 1;
                }
            }
        }
        if (CU32(r, 0x154) & 0x01000000) return;
        if (CU32(r, 0x134) & 0x4) return;
        if (brk == 0) return;
        CS32(r, 0x2F4) = 0;
        CS32(r, 0x2F8) = 0;
        CU32(c, 0x148) |= 0x04000000;
        CU32(r, 0x148) |= 0x04000000;
        stats_update_total_throw_cancel_rate(1, c);
        return;
    }
    if (!(f & 0x00100000)) return;
    CS32(c, 0x96C) = CS32(c, 0x96C) + 1;
    if (CS32(c, 0x96C) >= 0x28) return;
    if (CU32(c, 0x958) == 0) return;
    if (!(CU32(DP(u8, CU32(c, 0x958)), 0x128) & 0x8000)) return;
    if (CU32(c, 0x148) & 0x00800000) return;
    CS32(c, 0x2E4) = 5;
    CU32(c, 0x148) |= 0x100;
}

/* RKO (04/10/26 09:36) — T5.53: ¿conecta el agarre de a sobre b? 0 = a no está agarrando (o no puede), -1 = falla,
 * 1 = conecta. Necesita +0x800 ≥ 0, tipo de agarre en +0x7FC, +0x2EC ≤ 0, b sin +0x868, y que ni a ni b estén en estados
 * que lo impidan (flags de +0x0/+0x150, +0x148, +0x128, +0x12C, +0x138; 0x4000 en +0x12C de a). Con 0x100 en +0x7FC
 * (agarre aéreo), los dos en el aire por encima de +0x174 + margen (y de a, si no 0) y |fn_800419F8| dentro de +0x804 +
 * fn_80063D10(). Después b no protegido (+0x854, +0x2F0, +0x130, +0x148, +0x12C/+0x128/+0x138/+0x2B4), distancia ≤ +0x804 +
 * fn_80063D10(), ángulo fn_8004189C en ±0xE38, y el tipo de agarre (0x200: b con 0x1 en +0x128; 0x400: b con 0x30;
 * 0x800: b con 0x00040000 en +0x12C). fcmpo + bge/ble: con NaN siguen como el asm (bge salta, ble salta). */
s32 is_throw_connected(void* ap, void* bp) {
    u8* a = (u8*)ap;
    u8* b = (u8*)bp;
    s32 ang;
    f32 dz;
    u32 s7, a12c, a128, a148, b148, b128;
    f32 lim;

    ang = fn_8004189C(a, b, 0);
    dz = fn_800419F8(a, b, 0);
    if (CS16(a, 0x800) < 0) return 0;
    s7 = CU32(a, 0x7FC);
    if (s7 == 0) return 0;
    if (CS32(a, 0x2EC) > 0) return 0;
    if (CS32(b, 0x868) != 0) return 0;
    if ((CU32(b, 0x0) & 0x01000000) && (CU32(b, 0x150) & 0x4)) return 0;
    if (CU32(a, 0x148) & 0x00080000) return 0;
    a12c = CU32(a, 0x12C);
    if (a12c & 0x04000000) return 0;
    a128 = CU32(a, 0x128);
    if (a128 & 0xA0000000u) return 0;
    if ((CU32(b, 0x128) & 0x10000000) && !(CU32(b, 0x12C) & 0x00040000) && !(CU32(b, 0x138) & 0x8000)) return 0;
    if (a128 & 0x01040000) return 0;
    if (s7 & 0x80) {
        if (a128 & 0x1000) {
            if (a128 & 0x2800) return 0;
        } else {
            if (a128 & 0x800) return 0;
        }
    }
    if (!(a12c & 0x4000)) return 0;
    if (s7 & 0x100) {
        f64 h;

        if (!(a12c & 0x00040000)) return 0;
        h = lbl_80278ED0.v + (f64)CF32(a, 0x174);
        if ((f64)CF32(DP(u8, CU32(DP(u8, CU32(DP(u8, CU32(a, 0x110)), 0x3C)), 0x2C4)), 0x60) < h) return 0;
        if ((f64)CF32(DP(u8, CU32(DP(u8, CU32(DP(u8, CU32(b, 0x110)), 0x3C)), 0x2C4)), 0x60) < h) return -1;
        {
            f32 ad = fabsf(dz);
            f32 r = fn_80063D10();

            lim = CF32(a, 0x804) + r;
            if (ad > lim) return -1;
        }
    }
    if (CU32(b, 0x854) & 0x20) return -1;
    if (CS32(b, 0x2F0) != 0) return -1;
    if (CU32(b, 0x130) & 0x40000000) return -1;
    a148 = CU32(a, 0x148);
    if (!(a148 & 0x00200000) && (a148 & 0x00C00000)) return -1;
    b148 = CU32(b, 0x148);
    if (!(b148 & 0x00200000) && (b148 & 0x00C00000)) return -1;
    if (CU32(b, 0x12C) & 0x00400000) {
        b128 = CU32(b, 0x128);
        if (!(b128 & 0x80000000u)) goto dist;
        if (!(b128 & 0x00080000)) goto dist;
    }
    b128 = CU32(b, 0x128) & 0x80000000u;
    if (b128 != 0 && (CU32(b, 0x138) & 0x8000)) goto dist;
    if (b128 != 0 && CS32(b, 0x2B4) <= 0) return -1;
dist:
    {
        f32 r = fn_80063D10();

        lim = CF32(a, 0x804) + r;
    }
    if (get_distance_between_players(a, b) > lim) return -1;
    if (ang < -0xE38 || ang > 0xE38) return -1;
    s7 = CU32(a, 0x7FC);
    if (s7 & 0x200) {
        if (CU32(b, 0x12C) & 0x00040000) return -1;
        if (CU32(b, 0x128) & 0x1) return 1;
    }
    if (s7 & 0x400) {
        if (CU32(b, 0x12C) & 0x00040000) return -1;
        if (CU32(b, 0x128) & 0x30) return 1;
    }
    if ((s7 & 0x800) && (CU32(b, 0x12C) & 0x00040000)) return 1;
    return -1;
}

/* RKO (04/10/26 09:03) — T5.53: fin de un agarre con 0x8000 en +0x7FC (bloque de throw_logic, una vez por personaje).
 * Con 0x04000000 en +0x12C: +0x808 = -1. Si no, con compañero de relevo en +0x964: pasa a ser el agarrado (+0x954),
 * que toma su +0x968 en +0x958, y los dos reinician animación (+0x86C/+0x870 a 0, +0x240 = -1, fn_8006EA0C del modelo
 * +0x114); con 0x00060000 en +0x14C, lo mismo para el resto del equipo (+0x970 → nodos +0xC; nodo +0x0 personaje, +0xC
 * siguiente) que no tenga 0x01000000 ni 0x10 en +0x0. Siempre acaba con +0x7FC = 0. El personaje del nodo se relee en
 * cada uso, como el asm. */
static void t553_throw_release(u8* a) {
    if (CU32(a, 0x12C) & 0x04000000) {
        CS16(a, 0x808) = -1;
    } else if (CU32(a, 0x964) != 0) {
        u8* p;

        CU32(a, 0x954) = CU32(a, 0x964);
        p = DP(u8, CU32(a, 0x954));
        CU32(p, 0x958) = CU32(p, 0x968);
        CU32(a, 0x7FC) = 0;
        CU32(a, 0x148) |= 0x00400000;
        CU32(a, 0x86C) = 0;
        CU32(a, 0x870) = 0;
        CS32(a, 0x240) = -1;
        fn_8006EA0C(GP_RAW(void, CU32(a, 0x114)));
        CU32(DP(u8, CU32(a, 0x954)), 0x148) = 0x00800000;
        CU32(DP(u8, CU32(a, 0x954)), 0x86C) = 0;
        CU32(DP(u8, CU32(a, 0x954)), 0x870) = 0;
        {
            s16 h = CS16(a, 0x800);

            CS16(DP(u8, CU32(a, 0x954)), 0x80A) = h;
        }
        CS32(DP(u8, CU32(a, 0x954)), 0x240) = -1;
        fn_8006EA0C(GP_RAW(void, CU32(DP(u8, CU32(a, 0x954)), 0x114)));
        if (CU32(a, 0x14C) & 0x00060000) {
            u8* n;

            for (n = DP(u8, CU32(DP(u8, CU32(a, 0x970)), 0xC)); n != NULL; n = DP(u8, CU32(n, 0xC))) {
                u8* o = DP(u8, CU32(n, 0x0));
                u32 of;
                u32 w;
                s16 h;

                if (o == a) continue;
                of = CU32(o, 0x0);
                if (of & 0x01000000) continue;
                if (of & 0x10) continue;
                CU32(o, 0x954) = CU32(a, 0x964);
                p = DP(u8, CU32(a, 0x954));
                o = DP(u8, CU32(n, 0x0));
                w = CU32(p, 0x968);
                CU32(DP(u8, CU32(o, 0x954)), 0x958) = w;
                CU32(DP(u8, CU32(n, 0x0)), 0x7FC) = 0;
                CU32(DP(u8, CU32(n, 0x0)), 0x148) |= 0x00400000;
                CU32(DP(u8, CU32(n, 0x0)), 0x86C) = 0;
                CU32(DP(u8, CU32(n, 0x0)), 0x870) = 0;
                h = CS16(a, 0x800);
                CS16(DP(u8, CU32(n, 0x0)), 0x800) = h;
                CS32(DP(u8, CU32(n, 0x0)), 0x240) = -1;
                fn_8006EA0C(GP_RAW(void, CU32(DP(u8, CU32(n, 0x0)), 0x114)));
            }
        }
    }
    CU32(a, 0x7FC) = 0;
}

/* RKO (04/10/26 09:03) — T5.53: a agarra a b (resultado k = 1 de is_throw_connected(a, b)): 0x00200000 fuera y
 * 0x00400000 dentro de +0x148, +0x7FC = 0, +0x954 = b, reinicio de animación y estadística; b guarda el ángulo de a
 * (+0x2C0 → +0x88C; +0x1B0 + +0x2B8 → +0x890), 0x00800000 en +0x148, a como agarrador en +0x958/+0x95C, y +0x80A = +0x800
 * de a. k = -1: solo 0x00600000 en +0x148 de a si tiene 0x4000 en +0x7FC. Otros k: nada. */
static void t553_throw_apply(u8* a, u8* b, s32 k) {
    if (k == 0) return;
    if (k >= 0) {
        if (k >= 2) return;
        CU32(a, 0x148) &= ~0x00200000u;
        CU32(a, 0x148) |= 0x00400000;
        CU32(a, 0x7FC) = 0;
        CU32(a, 0x954) = GADDR(b);
        CS32(a, 0x240) = -1;
        fn_8006EA0C(GP_RAW(void, CU32(a, 0x114)));
        stats_update_total_num_of_throws(1, a);
        CU32(b, 0x88C) = CU32(a, 0x2C0);
        CU32(b, 0x890) = CU32(a, 0x1B0) + CU32(a, 0x2B8);
        CU32(b, 0x148) |= 0x00800000;
        CU32(b, 0x958) = GADDR(a);
        CU32(b, 0x95C) = GADDR(a);
        CS32(b, 0x240) = -1;
        CS16(b, 0x80A) = CS16(a, 0x800);
        fn_8006EA0C(GP_RAW(void, CU32(b, 0x114)));
    } else if (k >= -1) {
        if (CU32(a, 0x7FC) & 0x4000) CU32(a, 0x148) |= 0x00600000;
    }
}

/* RKO (04/10/26 09:03) — T5.53: agarres entre a y b (chr_update, por cada par de personajes de equipos distintos).
 * Sin b o sin su modelo (+0x110) no hace nada. Con fn_80061970 (¿pausa/repetición?), fn_80060AA0 a quien no tenga
 * 0x8000 en +0x7FC. Después, el fin de agarre de cada uno (t553_throw_release) y, salvo con 0x10000 en +0x130 de a,
 * 0x40100000 en +0x128 o 0x06000000 en +0x12C de cualquiera: ka = is_throw_connected(a, b), kb = (b, a); iguales y
 * distintos de 0 → los dos sueltan (0x00600000 en +0x148 a quien tenga 0x4000 en +0x7FC, +0x7FC = 0); si no, se aplica
 * cada uno (t553_throw_apply). */
void throw_logic(void* ap, void* bp) {
    u8* a = (u8*)ap;
    u8* b = (u8*)bp;
    s32 ka, kb;

    if (b == NULL) return;
    if (CU32(b, 0x110) == 0) return;
    if (fn_80061970() != 0) {
        if (!(CU32(a, 0x7FC) & 0x8000)) fn_80060AA0(a);
        if (!(CU32(b, 0x7FC) & 0x8000)) fn_80060AA0(b);
    }
    if (CU32(a, 0x7FC) & 0x8000) t553_throw_release(a);
    if (CU32(b, 0x7FC) & 0x8000) t553_throw_release(b);
    if (CU32(a, 0x130) & 0x00010000) return;
    if (CU32(a, 0x128) & 0x40100000) return;
    if (CU32(b, 0x128) & 0x40100000) return;
    if (CU32(a, 0x12C) & 0x06000000) return;
    if (CU32(b, 0x12C) & 0x06000000) return;
    ka = is_throw_connected(a, b);
    kb = is_throw_connected(b, a);
    if ((ka | kb) == 0) return;
    if (ka == kb) {
        if (CU32(a, 0x7FC) & 0x4000) CU32(a, 0x148) |= 0x00600000;
        if (CU32(b, 0x7FC) & 0x4000) CU32(b, 0x148) |= 0x00600000;
        CU32(a, 0x7FC) = 0;
        CU32(b, 0x7FC) = 0;
        return;
    }
    t553_throw_apply(a, b, ka);
    t553_throw_apply(b, a, kb);
}
#endif
