/* RKO (27/09/26 14:44) — RKO (27/09/26 14:44) — T5.35: trozo de una TU sin nombre (0x80052A00-0x80054AE0, G4NJDA; lo sigue chr_upd.c): utilidades de los personajes en combate (recuentos por equipo, rivales, KO y retirada de acompañantes, depuración). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
void PSVECDistance();
void SLIB_M_Free__FUlPv();
void TskSendMsg();
void animation_parse();
void debug_mode_print();
void debug_print_flags();
void debug_print_values_1();
void debug_print_values_2();
void debug_print_values_3();
void fn_8001EA8C();
void fn_8002B510();
void fn_8002B7F8();
void fn_8002B9FC();
void fn_8002C6E0();
void fn_8002C7FC();
void fn_80034808();
void fn_8003756C();
void fn_8003807C();
void fn_8003A0CC();
void fn_8003E10C();
void fn_8003F1EC();
void fn_800407D8();
void fn_800409D8();
void fn_80040B68();
void fn_80042330();
void fn_8004250C();
void fn_8004F03C();
void fn_8004F234();
void fn_8004F550();
void fn_8005FD4C();
void fn_8005FD8C();
void fn_8005FDC8();
void fn_80060A80();
void fn_80060AA0();
void fn_80060ABC();
void fn_80067D14();
void fn_8006BFC4();
void fn_8006C698();
void fn_800722F0();
void fn_8009FC68();
void fn_8009FD8C();
void fn_800D0DC0();
void fn_800E33BC();
extern u8 jumptable_80209140[];
extern u8 jumptable_80209184[];
extern u8 lbl_80200AB0[];
extern u8 lbl_80222BA8[];
extern u8 lbl_802233A8[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80228F28[];
extern const gf64 lbl_80278C28;
extern const gf32 lbl_80278C8C;
extern const gf64 lbl_80278C90;
extern const u8 lbl_80278C98[2];
extern const gf32 lbl_80278C9C;
extern const gf64 lbl_80278CA0;
void movement_set_chr();
void print_mot_flags();
void sound_queue_add();
void fn_80052A00();
void fn_80052B74();
void fn_80052BB0();
void fn_80052C00();
void fn_80052CF4();
void fn_80052D9C();
void fn_80052EA4();
void fn_80052F80();
void fn_80053070();
void fn_800530E0();
void fn_8005312C();
void fn_80053158();
void set_foe_chr_p();
void fn_80053260();
void fn_800533A8();
void fn_80053484();
void fn_80053584();
void fn_80053680();
void fn_80053AC8();
void debug_print_group();
void fn_8005406C();
void fn_80054104();
void fn_8005466C();
void fn_80054958();
void animate_item_on_back_while_running();

asm void fn_80052A00() {
    nofralloc
    lis r5, lbl_802261D8@ha
    li r9, 0x0
    addi r5, r5, lbl_802261D8@l
    lwz r0, 0x14(r5)
    cmpwi r0, 0x12
    beq lbl_80052A1C
    b lbl_80052A50
lbl_80052A1C:
    lwz r0, 0x84(r5)
    cmpwi r0, 0x10
    beq lbl_80052A2C
    b lbl_80052A50
lbl_80052A2C:
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x8
    bne lbl_80052A40
    li r3, 0x0
    blr
lbl_80052A40:
    cmpwi r0, 0x7
    bne lbl_80052A50
    li r3, 0x1
    blr
lbl_80052A50:
    lwz r10, 0x260(r3)
    cmpwi r10, -0x1
    bne lbl_80052A60
    lwz r10, 0x27c(r3)
lbl_80052A60:
    lis r5, lbl_802261D8@ha
    li r0, 0x6
    addi r6, r5, lbl_802261D8@l
    li r8, 0x0
    mtctr r0
lbl_80052A74:
    lwz r7, 0x2220(r6)
    cmplwi r7, 0x0
    beq lbl_80052AE8
    lwz r5, 0x0(r7)
    clrlwi. r0, r5, 31
    beq lbl_80052AE8
    rlwinm. r0, r5, 0, 7, 7
    bne lbl_80052AE8
    cmplw r7, r3
    beq lbl_80052AE8
    cmplwi r4, 0x0
    beq lbl_80052AB0
    lwz r0, 0x970(r7)
    cmplw r4, r0
    bne lbl_80052AE8
lbl_80052AB0:
    lwz r0, 0x260(r7)
    cmpwi r0, -0x1
    bne lbl_80052AC0
    lwz r0, 0x27c(r7)
lbl_80052AC0:
    cmpw r10, r0
    ble lbl_80052AD0
    addi r9, r9, 0x1
    b lbl_80052AE8
lbl_80052AD0:
    blt lbl_80052AE8
    lwz r5, 0x4(r3)
    lwz r0, 0x4(r7)
    cmpw r5, r0
    ble lbl_80052AE8
    addi r9, r9, 0x1
lbl_80052AE8:
    lwz r7, 0x2224(r6)
    addi r6, r6, 0x4
    cmplwi r7, 0x0
    beq lbl_80052B60
    lwz r5, 0x0(r7)
    clrlwi. r0, r5, 31
    beq lbl_80052B60
    rlwinm. r0, r5, 0, 7, 7
    bne lbl_80052B60
    cmplw r7, r3
    beq lbl_80052B60
    cmplwi r4, 0x0
    beq lbl_80052B28
    lwz r0, 0x970(r7)
    cmplw r4, r0
    bne lbl_80052B60
lbl_80052B28:
    lwz r0, 0x260(r7)
    cmpwi r0, -0x1
    bne lbl_80052B38
    lwz r0, 0x27c(r7)
lbl_80052B38:
    cmpw r10, r0
    ble lbl_80052B48
    addi r9, r9, 0x1
    b lbl_80052B60
lbl_80052B48:
    blt lbl_80052B60
    lwz r5, 0x4(r3)
    lwz r0, 0x4(r7)
    cmpw r5, r0
    ble lbl_80052B60
    addi r9, r9, 0x1
lbl_80052B60:
    addi r6, r6, 0x4
    addi r8, r8, 0x1
    bdnz lbl_80052A74
    mr r3, r9
    blr
}

asm void fn_80052B74() {
    nofralloc
    lwz r4, 0x970(r3)
    li r3, 0x0
    lwz r5, 0xc(r4)
    b lbl_80052BA4
lbl_80052B84:
    lwz r4, 0x0(r5)
    lwz r4, 0x0(r4)
    clrlwi. r0, r4, 31
    beq lbl_80052BA0
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_80052BA0
    addi r3, r3, 0x1
lbl_80052BA0:
    lwz r5, 0xc(r5)
lbl_80052BA4:
    cmplwi r5, 0x0
    bne lbl_80052B84
    blr
}

asm void fn_80052BB0() {
    nofralloc
    lwz r4, 0x970(r3)
    li r6, 0x0
    lwz r5, 0xc(r4)
    b lbl_80052BF0
lbl_80052BC0:
    lwz r4, 0x0(r5)
    cmplw r4, r3
    bne lbl_80052BD4
    mr r3, r6
    blr
lbl_80052BD4:
    lwz r4, 0x0(r4)
    clrlwi. r0, r4, 31
    beq lbl_80052BEC
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_80052BEC
    addi r6, r6, 0x1
lbl_80052BEC:
    lwz r5, 0xc(r5)
lbl_80052BF0:
    cmplwi r5, 0x0
    bne lbl_80052BC0
    mr r3, r6
    blr
}

asm void fn_80052C00() {
    nofralloc
    lis r4, lbl_802261C8@ha
    li r6, 0x0
    addi r5, r4, lbl_802261C8@l
    lwz r4, 0x0(r5)
    lwz r4, 0xc(r4)
    cmplwi r4, 0x0
    beq lbl_80052C44
    b lbl_80052C38
lbl_80052C20:
    lwz r0, 0x0(r4)
    cmplw r0, r3
    bne lbl_80052C34
    li r3, 0x0
    blr
lbl_80052C34:
    lwz r4, 0xc(r4)
lbl_80052C38:
    cmplwi r4, 0x0
    bne lbl_80052C20
    li r6, 0x1
lbl_80052C44:
    lwzu r4, 0x4(r5)
    lwz r4, 0xc(r4)
    cmplwi r4, 0x0
    beq lbl_80052C7C
    b lbl_80052C70
lbl_80052C58:
    lwz r0, 0x0(r4)
    cmplw r0, r3
    bne lbl_80052C6C
    mr r3, r6
    blr
lbl_80052C6C:
    lwz r4, 0xc(r4)
lbl_80052C70:
    cmplwi r4, 0x0
    bne lbl_80052C58
    addi r6, r6, 0x1
lbl_80052C7C:
    lwzu r4, 0x4(r5)
    lwz r4, 0xc(r4)
    cmplwi r4, 0x0
    beq lbl_80052CB4
    b lbl_80052CA8
lbl_80052C90:
    lwz r0, 0x0(r4)
    cmplw r0, r3
    bne lbl_80052CA4
    mr r3, r6
    blr
lbl_80052CA4:
    lwz r4, 0xc(r4)
lbl_80052CA8:
    cmplwi r4, 0x0
    bne lbl_80052C90
    addi r6, r6, 0x1
lbl_80052CB4:
    lwz r4, 0x4(r5)
    lwz r4, 0xc(r4)
    cmplwi r4, 0x0
    beq lbl_80052CEC
    b lbl_80052CE0
lbl_80052CC8:
    lwz r0, 0x0(r4)
    cmplw r0, r3
    bne lbl_80052CDC
    mr r3, r6
    blr
lbl_80052CDC:
    lwz r4, 0xc(r4)
lbl_80052CE0:
    cmplwi r4, 0x0
    bne lbl_80052CC8
    addi r6, r6, 0x1
lbl_80052CEC:
    mr r3, r6
    blr
}

asm void fn_80052CF4() {
    nofralloc
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r5, r3, lbl_802261C8@l
    li r8, 0x0
    li r3, 0x0
    mtctr r0
lbl_80052D0C:
    lwz r4, 0x0(r5)
    lwz r7, 0xc(r4)
    b lbl_80052D44
lbl_80052D18:
    lwz r4, 0x0(r7)
    lwz r6, 0x0(r4)
    clrlwi. r0, r6, 31
    beq lbl_80052D40
    lwz r0, 0x130(r4)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_80052D40
    rlwinm. r0, r6, 0, 7, 7
    bne lbl_80052D40
    addi r3, r3, 0x1
lbl_80052D40:
    lwz r7, 0xc(r7)
lbl_80052D44:
    cmplwi r7, 0x0
    bne lbl_80052D18
    lwzu r4, 0x4(r5)
    lwz r7, 0xc(r4)
    b lbl_80052D84
lbl_80052D58:
    lwz r4, 0x0(r7)
    lwz r6, 0x0(r4)
    clrlwi. r0, r6, 31
    beq lbl_80052D80
    lwz r0, 0x130(r4)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_80052D80
    rlwinm. r0, r6, 0, 7, 7
    bne lbl_80052D80
    addi r3, r3, 0x1
lbl_80052D80:
    lwz r7, 0xc(r7)
lbl_80052D84:
    cmplwi r7, 0x0
    bne lbl_80052D58
    addi r5, r5, 0x4
    addi r8, r8, 0x1
    bdnz lbl_80052D0C
    blr
}

asm void fn_80052D9C() {
    nofralloc
    lis r4, lbl_802261D8@ha
    li r0, 0x3
    addi r4, r4, lbl_802261D8@l
    li r8, 0x0
    li r7, 0x0
    mtctr r0
lbl_80052DB4:
    lwz r5, 0x2220(r4)
    cmplwi r5, 0x0
    beq lbl_80052DE8
    lwz r6, 0x0(r5)
    clrlwi. r0, r6, 31
    beq lbl_80052DE8
    rlwinm. r0, r6, 0, 7, 7
    bne lbl_80052DE8
    cmplw r5, r3
    bne lbl_80052DE4
    mr r3, r8
    blr
lbl_80052DE4:
    addi r8, r8, 0x1
lbl_80052DE8:
    lwz r5, 0x2224(r4)
    addi r4, r4, 0x4
    cmplwi r5, 0x0
    beq lbl_80052E20
    lwz r6, 0x0(r5)
    clrlwi. r0, r6, 31
    beq lbl_80052E20
    rlwinm. r0, r6, 0, 7, 7
    bne lbl_80052E20
    cmplw r5, r3
    bne lbl_80052E1C
    mr r3, r8
    blr
lbl_80052E1C:
    addi r8, r8, 0x1
lbl_80052E20:
    lwz r5, 0x2224(r4)
    addi r4, r4, 0x4
    cmplwi r5, 0x0
    beq lbl_80052E58
    lwz r6, 0x0(r5)
    clrlwi. r0, r6, 31
    beq lbl_80052E58
    rlwinm. r0, r6, 0, 7, 7
    bne lbl_80052E58
    cmplw r5, r3
    bne lbl_80052E54
    mr r3, r8
    blr
lbl_80052E54:
    addi r8, r8, 0x1
lbl_80052E58:
    lwz r5, 0x2224(r4)
    addi r4, r4, 0x4
    cmplwi r5, 0x0
    beq lbl_80052E90
    lwz r6, 0x0(r5)
    clrlwi. r0, r6, 31
    beq lbl_80052E90
    rlwinm. r0, r6, 0, 7, 7
    bne lbl_80052E90
    cmplw r5, r3
    bne lbl_80052E8C
    mr r3, r8
    blr
lbl_80052E8C:
    addi r8, r8, 0x1
lbl_80052E90:
    addi r4, r4, 0x4
    addi r7, r7, 0x3
    bdnz lbl_80052DB4
    li r3, -0x1
    blr
}

asm void fn_80052EA4() {
    nofralloc
    lis r5, lbl_802261C8@ha
    li r0, 0x2
    addi r5, r5, lbl_802261C8@l
    li r10, 0x0
    li r9, 0x0
    mtctr r0
lbl_80052EBC:
    lwz r0, 0x970(r3)
    lwz r6, 0x0(r5)
    cmplw r0, r6
    beq lbl_80052F14
    lwz r8, 0xc(r6)
    b lbl_80052F0C
lbl_80052ED4:
    lwz r7, 0x0(r8)
    lwz r6, 0x0(r7)
    rlwinm. r0, r6, 0, 27, 27
    bne lbl_80052F08
    rlwinm. r0, r6, 0, 7, 7
    bne lbl_80052F08
    clrlwi. r0, r6, 31
    beq lbl_80052F08
    cmplw r7, r4
    bne lbl_80052F04
    mr r3, r10
    blr
lbl_80052F04:
    addi r10, r10, 0x1
lbl_80052F08:
    lwz r8, 0xc(r8)
lbl_80052F0C:
    cmplwi r8, 0x0
    bne lbl_80052ED4
lbl_80052F14:
    lwz r0, 0x970(r3)
    lwzu r6, 0x4(r5)
    cmplw r0, r6
    beq lbl_80052F6C
    lwz r8, 0xc(r6)
    b lbl_80052F64
lbl_80052F2C:
    lwz r7, 0x0(r8)
    lwz r6, 0x0(r7)
    rlwinm. r0, r6, 0, 27, 27
    bne lbl_80052F60
    rlwinm. r0, r6, 0, 7, 7
    bne lbl_80052F60
    clrlwi. r0, r6, 31
    beq lbl_80052F60
    cmplw r7, r4
    bne lbl_80052F5C
    mr r3, r10
    blr
lbl_80052F5C:
    addi r10, r10, 0x1
lbl_80052F60:
    lwz r8, 0xc(r8)
lbl_80052F64:
    cmplwi r8, 0x0
    bne lbl_80052F2C
lbl_80052F6C:
    addi r5, r5, 0x4
    addi r9, r9, 0x1
    bdnz lbl_80052EBC
    mr r3, r10
    blr
}

asm void fn_80052F80() {
    nofralloc
    lis r3, lbl_802261C8@ha
    li r7, 0x0
    addi r4, r3, lbl_802261C8@l
    li r6, 0x0
    lwz r3, 0x0(r4)
    lwz r5, 0xc(r3)
    b lbl_80052FB8
lbl_80052F9C:
    lwz r3, 0x0(r5)
    addi r6, r6, 0x1
    lwz r0, 0x110(r3)
    cmplwi r0, 0x0
    beq lbl_80052FB4
    addi r7, r7, 0x1
lbl_80052FB4:
    lwz r5, 0xc(r5)
lbl_80052FB8:
    cmplwi r5, 0x0
    bne lbl_80052F9C
    lwzu r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_80052FE8
lbl_80052FCC:
    lwz r3, 0x0(r5)
    addi r6, r6, 0x1
    lwz r0, 0x110(r3)
    cmplwi r0, 0x0
    beq lbl_80052FE4
    addi r7, r7, 0x1
lbl_80052FE4:
    lwz r5, 0xc(r5)
lbl_80052FE8:
    cmplwi r5, 0x0
    bne lbl_80052FCC
    lwzu r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_80053018
lbl_80052FFC:
    lwz r3, 0x0(r5)
    addi r6, r6, 0x1
    lwz r0, 0x110(r3)
    cmplwi r0, 0x0
    beq lbl_80053014
    addi r7, r7, 0x1
lbl_80053014:
    lwz r5, 0xc(r5)
lbl_80053018:
    cmplwi r5, 0x0
    bne lbl_80052FFC
    lwz r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_80053048
lbl_8005302C:
    lwz r3, 0x0(r5)
    addi r6, r6, 0x1
    lwz r0, 0x110(r3)
    cmplwi r0, 0x0
    beq lbl_80053044
    addi r7, r7, 0x1
lbl_80053044:
    lwz r5, 0xc(r5)
lbl_80053048:
    cmplwi r5, 0x0
    bne lbl_8005302C
    cmpwi r6, 0x1
    bgt lbl_80053060
    li r3, 0x0
    blr
lbl_80053060:
    subf r0, r6, r7
    cntlzw r0, r0
    srwi r3, r0, 5
    blr
}

asm void fn_80053070() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_80053080
    li r3, -0x1
    blr
lbl_80053080:
    lis r4, lbl_802261C8@ha
    lwz r3, 0x970(r3)
    lwzu r0, lbl_802261C8@l(r4)
    cmplw r3, r0
    bne lbl_8005309C
    li r3, 0x0
    blr
lbl_8005309C:
    lwzu r0, 0x4(r4)
    cmplw r3, r0
    bne lbl_800530B0
    li r3, 0x1
    blr
lbl_800530B0:
    lwzu r0, 0x4(r4)
    cmplw r3, r0
    bne lbl_800530C4
    li r3, 0x2
    blr
lbl_800530C4:
    lwz r0, 0x4(r4)
    cmplw r3, r0
    bne lbl_800530D8
    li r3, 0x3
    blr
lbl_800530D8:
    li r3, -0x1
    blr
}

asm void fn_800530E0() {
    nofralloc
    lwz r6, 0xc(r3)
    b lbl_80053120
lbl_800530E8:
    lwz r3, 0x0(r6)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_8005311C
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_8005311C
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8005311C
    cmplw r3, r4
    beq lbl_8005311C
    stw r5, 0x870(r3)
lbl_8005311C:
    lwz r6, 0xc(r6)
lbl_80053120:
    cmplwi r6, 0x0
    bne lbl_800530E8
    blr
}

asm void fn_8005312C() {
    nofralloc
    lwz r5, 0xc(r3)
    b lbl_8005314C
lbl_80053134:
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_80053148
    stw r4, 0x868(r3)
lbl_80053148:
    lwz r5, 0xc(r5)
lbl_8005314C:
    cmplwi r5, 0x0
    bne lbl_80053134
    blr
}

asm void fn_80053158() {
    nofralloc
    lis r3, lbl_802261D8@ha
    li r0, 0x2
    addi r4, r3, lbl_802261D8@l
    li r6, 0x0
    li r3, 0x0
    mtctr r0
lbl_80053170:
    lwz r5, 0x2220(r4)
    cmplwi r5, 0x0
    beq lbl_8005318C
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_8005318C
    addi r3, r3, 0x1
lbl_8005318C:
    lwz r5, 0x2224(r4)
    addi r4, r4, 0x4
    cmplwi r5, 0x0
    beq lbl_800531AC
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_800531AC
    addi r3, r3, 0x1
lbl_800531AC:
    lwz r5, 0x2224(r4)
    addi r4, r4, 0x4
    cmplwi r5, 0x0
    beq lbl_800531CC
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_800531CC
    addi r3, r3, 0x1
lbl_800531CC:
    lwz r5, 0x2224(r4)
    addi r4, r4, 0x4
    cmplwi r5, 0x0
    beq lbl_800531EC
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_800531EC
    addi r3, r3, 0x1
lbl_800531EC:
    lwz r5, 0x2224(r4)
    addi r4, r4, 0x4
    cmplwi r5, 0x0
    beq lbl_8005320C
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_8005320C
    addi r3, r3, 0x1
lbl_8005320C:
    lwz r5, 0x2224(r4)
    addi r4, r4, 0x4
    cmplwi r5, 0x0
    beq lbl_8005322C
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_8005322C
    addi r3, r3, 0x1
lbl_8005322C:
    addi r4, r4, 0x4
    addi r6, r6, 0x5
    bdnz lbl_80053170
    blr
}

asm void set_foe_chr_p() {
    nofralloc
    cmplwi r4, 0x0
    stw r4, 0x40(r3)
    bne lbl_80053254
    li r0, 0x0
    stw r0, 0x3c(r3)
    blr
lbl_80053254:
    lwz r0, 0x38(r4)
    stw r0, 0x3c(r3)
    blr
}

asm void fn_80053260() {
    nofralloc
    lis r5, lbl_802261D8@ha
    li r0, 0x4
    addi r5, r5, lbl_802261D8@l
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    mtctr r0
lbl_8005327C:
    lwz r6, 0x2220(r5)
    cmplwi r6, 0x0
    beq lbl_800532D4
    cmplw r3, r6
    beq lbl_800532D4
    lwz r0, 0x0(r6)
    clrlwi. r0, r0, 31
    beq lbl_800532D4
    lwz r0, 0x40(r6)
    cmplw r3, r0
    bne lbl_800532D4
    cmpwi r4, 0x0
    beq lbl_800532BC
    addi r8, r8, 0x1
    cmpw r8, r4
    blt lbl_800532D4
lbl_800532BC:
    lis r3, lbl_802261D8@ha
    slwi r0, r9, 2
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    lwz r7, 0x2220(r3)
    b lbl_800533A0
lbl_800532D4:
    lwz r6, 0x2224(r5)
    addi r9, r9, 0x1
    addi r5, r5, 0x4
    cmplwi r6, 0x0
    beq lbl_80053334
    cmplw r3, r6
    beq lbl_80053334
    lwz r0, 0x0(r6)
    clrlwi. r0, r0, 31
    beq lbl_80053334
    lwz r0, 0x40(r6)
    cmplw r3, r0
    bne lbl_80053334
    cmpwi r4, 0x0
    beq lbl_8005331C
    addi r8, r8, 0x1
    cmpw r8, r4
    blt lbl_80053334
lbl_8005331C:
    lis r3, lbl_802261D8@ha
    slwi r0, r9, 2
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    lwz r7, 0x2220(r3)
    b lbl_800533A0
lbl_80053334:
    lwz r6, 0x2224(r5)
    addi r9, r9, 0x1
    addi r5, r5, 0x4
    cmplwi r6, 0x0
    beq lbl_80053394
    cmplw r3, r6
    beq lbl_80053394
    lwz r0, 0x0(r6)
    clrlwi. r0, r0, 31
    beq lbl_80053394
    lwz r0, 0x40(r6)
    cmplw r3, r0
    bne lbl_80053394
    cmpwi r4, 0x0
    beq lbl_8005337C
    addi r8, r8, 0x1
    cmpw r8, r4
    blt lbl_80053394
lbl_8005337C:
    lis r3, lbl_802261D8@ha
    slwi r0, r9, 2
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    lwz r7, 0x2220(r3)
    b lbl_800533A0
lbl_80053394:
    addi r5, r5, 0x4
    addi r9, r9, 0x1
    bdnz lbl_8005327C
lbl_800533A0:
    mr r3, r7
    blr
}

asm void fn_800533A8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802261C8@ha
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r4
    addi r4, r5, lbl_802261C8@l
    li r29, 0x0
    li r28, 0x0
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    beq lbl_800533FC
    lwz r0, 0x4(r4)
    cmplwi r0, 0x0
    beq lbl_800533FC
    lwz r0, 0x8(r4)
    cmplwi r0, 0x0
    beq lbl_800533FC
    lwz r0, 0xc(r4)
    cmplwi r0, 0x0
    bne lbl_80053404
lbl_800533FC:
    li r3, 0x0
    b lbl_80053470
lbl_80053404:
    bl fn_80053070
    lis r4, lbl_802261D8@ha
    mr r31, r3
    addi r30, r4, lbl_802261D8@l
    li r27, 0x0
lbl_80053418:
    lwz r3, 0x2220(r30)
    cmplwi r3, 0x0
    beq lbl_8005345C
    bl fn_80053070
    cmpw r31, r3
    beq lbl_8005345C
    cmpwi r26, 0x0
    beq lbl_80053444
    addi r28, r28, 0x1
    cmpw r28, r26
    blt lbl_8005345C
lbl_80053444:
    lis r3, lbl_802261D8@ha
    slwi r0, r27, 2
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    lwz r29, 0x2220(r3)
    b lbl_8005346C
lbl_8005345C:
    addi r27, r27, 0x1
    addi r30, r30, 0x4
    cmpwi r27, 0xc
    blt lbl_80053418
lbl_8005346C:
    mr r3, r29
lbl_80053470:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80053484() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802261C8@ha
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r29, r4
    addi r4, r5, lbl_802261C8@l
    li r31, 0x0
    li r30, 0x0
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    beq lbl_800534D8
    lwz r0, 0x4(r4)
    cmplwi r0, 0x0
    beq lbl_800534D8
    lwz r0, 0x8(r4)
    cmplwi r0, 0x0
    beq lbl_800534D8
    lwz r0, 0xc(r4)
    cmplwi r0, 0x0
    bne lbl_800534E0
lbl_800534D8:
    li r3, 0x0
    b lbl_80053570
lbl_800534E0:
    bl fn_80053070
    lis r4, lbl_802261D8@ha
    mr r28, r3
    addi r27, r4, lbl_802261D8@l
    li r26, 0x0
lbl_800534F4:
    lwz r3, 0x2220(r27)
    cmplwi r3, 0x0
    beq lbl_8005355C
    bl fn_80053070
    cmpw r28, r3
    beq lbl_8005355C
    lwz r4, 0x2220(r27)
    lwz r3, 0x0(r4)
    clrlwi. r0, r3, 31
    beq lbl_8005355C
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_8005355C
    lwz r0, 0x134(r4)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_8005355C
    cmpwi r29, 0x0
    beq lbl_80053544
    addi r30, r30, 0x1
    cmpw r30, r29
    blt lbl_8005355C
lbl_80053544:
    lis r3, lbl_802261D8@ha
    slwi r0, r26, 2
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    lwz r31, 0x2220(r3)
    b lbl_8005356C
lbl_8005355C:
    addi r26, r26, 0x1
    addi r27, r27, 0x4
    cmpwi r26, 0xc
    blt lbl_800534F4
lbl_8005356C:
    mr r3, r31
lbl_80053570:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80053584() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_802261D8@l
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r4, 0x221c(r31)
    cmplwi r4, 0x0
    beq lbl_80053664
    lwz r0, 0x8(r4)
    cmpwi r0, 0x4
    beq lbl_800535C0
    b lbl_80053664
lbl_800535C0:
    cmpwi r5, 0x0
    bne lbl_80053664
    lwz r5, 0x0(r30)
    rlwinm. r0, r5, 0, 7, 7
    bne lbl_80053664
    lwz r4, 0x34(r30)
    lwz r0, 0x94(r4)
    cmpwi r0, 0x2
    bge lbl_80053664
    lhz r0, 0x3c0(r30)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_80053664
    lwz r4, 0x128(r30)
    rlwinm. r0, r4, 0, 16, 16
    beq lbl_80053664
    rlwinm. r0, r4, 0, 11, 11
    bne lbl_80053664
    lwz r0, 0x140(r30)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80053664
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80053664
    rlwinm. r0, r5, 0, 27, 27
    bne lbl_80053664
    lwz r0, 0x28c(r30)
    cmpwi r0, 0x2d00
    blt lbl_80053664
    li r4, -0x2d00
    bl fn_8003F1EC
    lwz r4, 0x221c(r31)
    li r5, 0x3
    li r0, 0xcb
    li r3, 0x100
    stw r5, 0x5c(r4)
    lwz r5, 0x4(r30)
    lwz r4, 0x221c(r31)
    stw r5, 0x60(r4)
    lwz r4, 0x221c(r31)
    stw r0, 0x64(r4)
    bl TskSendMsg
lbl_80053664:
    lwz r0, 0x14(r1)
    mr r3, r30
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80053680() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stmw r25, 0x24(r1)
    lis r6, lbl_802261D8@ha
    lfs f31, lbl_80278C8C(r2)
    addi r6, r6, lbl_802261D8@l
    mr r28, r3
    lwz r3, 0x221c(r6)
    mr r29, r4
    li r30, 0x0
    cmplwi r3, 0x0
    beq lbl_80053888
    lwz r0, 0x8(r3)
    cmpwi r0, 0x5
    bge lbl_80053888
    cmpwi r0, 0x1
    bge lbl_800536D4
    b lbl_80053888
lbl_800536D4:
    lhz r0, 0x3c0(r28)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_80053888
    lwz r0, 0x34(r6)
    cmpwi r0, 0x2
    ble lbl_80053888
    cmpwi r5, 0x0
    bne lbl_80053888
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80053888
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_80053888
    lis r3, lbl_802261C8@ha
    li r25, 0x0
    addi r31, r3, lbl_802261C8@l
    li r26, 0x0
    mr r27, r31
lbl_80053724:
    cmpw r26, r29
    beq lbl_80053738
    lwz r3, 0x0(r27)
    bl fn_8002B510
    add r25, r25, r3
lbl_80053738:
    addi r26, r26, 0x1
    addi r27, r27, 0x4
    cmpwi r26, 0x4
    blt lbl_80053724
    lwz r3, 0x9dc(r28)
    addi r0, r3, 0x1
    stw r0, 0x9dc(r28)
    lwz r0, 0x9dc(r28)
    cmpw r0, r25
    blt lbl_80053768
    li r0, 0x0
    stw r0, 0x9dc(r28)
lbl_80053768:
    cmpwi r25, 0x1
    ble lbl_800537BC
    lwz r0, 0x9dc(r28)
    srwi r3, r0, 31
    clrlwi r0, r0, 31
    xor r0, r0, r3
    subf. r0, r3, r0
    beq lbl_800537A4
    li r3, 0x300
    li r4, 0x225
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800537BC
lbl_800537A4:
    li r3, 0x300
    li r4, 0x226
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800537BC:
    li r0, 0x2
    li r7, 0x0
    li r5, 0x0
    mtctr r0
lbl_800537CC:
    cmpw r5, r29
    beq lbl_80053820
    lwz r3, 0x0(r31)
    lwz r6, 0xc(r3)
    b lbl_80053818
lbl_800537E0:
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r3)
    clrlwi. r0, r4, 31
    beq lbl_80053814
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_80053814
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_80053814
    lwz r0, 0x9dc(r28)
    cmpw r0, r7
    bne lbl_80053810
    b lbl_80053AAC
lbl_80053810:
    addi r7, r7, 0x1
lbl_80053814:
    lwz r6, 0xc(r6)
lbl_80053818:
    cmplwi r6, 0x0
    bne lbl_800537E0
lbl_80053820:
    addi r5, r5, 0x1
    addi r31, r31, 0x4
    cmpw r5, r29
    beq lbl_8005387C
    lwz r3, 0x0(r31)
    lwz r6, 0xc(r3)
    b lbl_80053874
lbl_8005383C:
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r3)
    clrlwi. r0, r4, 31
    beq lbl_80053870
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_80053870
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_80053870
    lwz r0, 0x9dc(r28)
    cmpw r0, r7
    bne lbl_8005386C
    b lbl_80053AAC
lbl_8005386C:
    addi r7, r7, 0x1
lbl_80053870:
    lwz r6, 0xc(r6)
lbl_80053874:
    cmplwi r6, 0x0
    bne lbl_8005383C
lbl_8005387C:
    addi r31, r31, 0x4
    addi r5, r5, 0x1
    bdnz lbl_800537CC
lbl_80053888:
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800538A4
    lwz r3, 0x40(r28)
    cmplwi r3, 0x0
    beq lbl_800538A4
    b lbl_80053AAC
lbl_800538A4:
    lwz r3, 0x110(r28)
    cmplwi r3, 0x0
    beq lbl_800538B8
    addi r4, r1, 0x14
    bl movement_set_chr
lbl_800538B8:
    lwz r5, 0x40(r28)
    li r6, 0x0
    cmplwi r5, 0x0
    beq lbl_80053908
    lwz r3, 0x0(r5)
    clrlwi. r0, r3, 31
    bne lbl_800538DC
    li r6, 0x1
    b lbl_80053908
lbl_800538DC:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80053908
    lis r3, 0x9001
    lwz r4, 0x128(r28)
    subi r0, r3, 0x7df2
    and. r0, r4, r0
    bne lbl_80053908
    lwz r0, 0x12c(r28)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_80053908
    li r6, 0x1
lbl_80053908:
    cmplwi r5, 0x0
    beq lbl_80053918
    cmpwi r6, 0x1
    bne lbl_80053A9C
lbl_80053918:
    lis r3, 0x9001
    lwz r4, 0x128(r28)
    subi r0, r3, 0x7df2
    and. r0, r4, r0
    bne lbl_800539CC
    lwz r0, 0x12c(r28)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_800539CC
    lis r3, lbl_802261C8@ha
    li r31, 0x0
    addi r27, r3, lbl_802261C8@l
lbl_80053944:
    cmpw r31, r29
    beq lbl_800539BC
    lwz r3, 0x0(r27)
    lwz r26, 0xc(r3)
    b lbl_800539B4
lbl_80053958:
    lwz r4, 0x0(r26)
    lwz r3, 0x110(r4)
    cmplwi r3, 0x0
    beq lbl_800539B0
    lwz r4, 0x0(r4)
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_800539B0
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_800539B0
    clrlwi. r0, r4, 31
    beq lbl_800539B0
    addi r4, r1, 0x8
    bl movement_set_chr
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    bl PSVECDistance
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f31, f0
    ble lbl_800539B0
    fmr f31, f0
    lwz r30, 0x0(r26)
lbl_800539B0:
    lwz r26, 0xc(r26)
lbl_800539B4:
    cmplwi r26, 0x0
    bne lbl_80053958
lbl_800539BC:
    addi r31, r31, 0x1
    addi r27, r27, 0x4
    cmpwi r31, 0x4
    blt lbl_80053944
lbl_800539CC:
    lwz r3, 0x40(r28)
    cmplwi r3, 0x0
    beq lbl_80053A08
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_80053A08
    lis r4, 0x9001
    lwz r5, 0x128(r28)
    subi r0, r4, 0x7df2
    and. r0, r5, r0
    bne lbl_80053AAC
    lwz r0, 0x12c(r28)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80053A08
    b lbl_80053AAC
lbl_80053A08:
    cmplwi r30, 0x0
    bne lbl_80053A9C
    lis r3, lbl_802261C8@ha
    li r31, 0x0
    addi r27, r3, lbl_802261C8@l
lbl_80053A1C:
    cmpw r31, r29
    beq lbl_80053A8C
    lwz r3, 0x0(r27)
    lwz r26, 0xc(r3)
    b lbl_80053A84
lbl_80053A30:
    lwz r4, 0x0(r26)
    lwz r3, 0x110(r4)
    cmplwi r3, 0x0
    beq lbl_80053A80
    lwz r4, 0x0(r4)
    clrlwi. r0, r4, 31
    beq lbl_80053A80
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_80053A80
    addi r4, r1, 0x8
    bl movement_set_chr
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    bl PSVECDistance
    fabs f0, f1
    frsp f0, f0
    fcmpo cr0, f31, f0
    ble lbl_80053A80
    fmr f31, f0
    lwz r30, 0x0(r26)
lbl_80053A80:
    lwz r26, 0xc(r26)
lbl_80053A84:
    cmplwi r26, 0x0
    bne lbl_80053A30
lbl_80053A8C:
    addi r31, r31, 0x1
    addi r27, r27, 0x4
    cmpwi r31, 0x4
    blt lbl_80053A1C
lbl_80053A9C:
    cmplwi r30, 0x0
    bne lbl_80053AA8
    lwz r30, 0x40(r28)
lbl_80053AA8:
    mr r3, r30
lbl_80053AAC:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    lmw r25, 0x24(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80053AC8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r3, 0x50(r3)
    lwz r0, 0xe0(r31)
    cmplw r3, r0
    bne lbl_80053B10
    li r0, 0x0
    stw r0, 0xe0(r31)
    stw r0, 0xe8(r31)
    stw r0, 0xec(r31)
    stw r0, 0xf0(r31)
    stw r0, 0xf4(r31)
lbl_80053B10:
    lis r3, lbl_80228F28@ha
    mr r30, r31
    addi r3, r3, lbl_80228F28@l
    li r28, 0x0
    addi r29, r3, 0x30
lbl_80053B24:
    lwz r3, 0x50(r30)
    cmplwi r3, 0x0
    beq lbl_80053B48
    bl fn_800722F0
    lwz r3, 0x50(r30)
    lwz r3, 0x124(r3)
    bl fn_800722F0
    lwz r3, 0x50(r30)
    bl fn_8006BFC4
lbl_80053B48:
    lwz r4, 0x58(r30)
    cmplwi r4, 0x0
    beq lbl_80053B60
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80053B60:
    lwz r3, 0x5c(r30)
    cmplwi r3, 0x0
    beq lbl_80053B74
    mr r4, r29
    bl fn_80067D14
lbl_80053B74:
    lwz r3, 0x60(r30)
    cmplwi r3, 0x0
    beq lbl_80053B88
    mr r4, r29
    bl fn_80067D14
lbl_80053B88:
    lwz r3, 0x64(r30)
    cmplwi r3, 0x0
    beq lbl_80053BA0
    lis r4, lbl_80228F28@ha
    addi r4, r4, lbl_80228F28@l
    bl fn_80067D14
lbl_80053BA0:
    addi r28, r28, 0x1
    addi r30, r30, 0x30
    cmpwi r28, 0x4
    blt lbl_80053B24
    lwz r3, 0x974(r31)
    bl fn_8002B7F8
    mr r3, r31
    bl fn_8003A0CC
    lwz r3, 0x168(r31)
    cmplwi r3, 0x0
    beq lbl_80053BD4
    mr r4, r29
    bl fn_80067D14
lbl_80053BD4:
    lwz r3, 0x34(r31)
    cmplwi r3, 0x0
    beq lbl_80053BE8
    li r0, 0x0
    stw r0, 0x34(r3)
lbl_80053BE8:
    lwz r0, 0x4(r31)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    li r4, 0x0
    slwi r0, r0, 2
    add r3, r3, r0
    stw r4, 0x2220(r3)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void debug_print_group() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    mr r31, r3
    lis r3, lbl_80200AB0@ha
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    addi r28, r3, lbl_80200AB0@l
    lwz r4, 0x4(r31)
    cmpwi r4, 0x0
    bne lbl_80053C68
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x24(r3)
lbl_80053C68:
    cmpwi r4, 0x1
    bne lbl_80053C7C
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x26(r3)
lbl_80053C7C:
    cmpwi r4, 0x2
    bne lbl_80053C90
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x28(r3)
lbl_80053C90:
    cmpwi r4, 0x3
    bne lbl_80053CA4
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x2a(r3)
lbl_80053CA4:
    cmplwi r0, 0x10
    bgt lbl_8005404C
    lis r3, jumptable_80209140@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80209140@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    cmpwi r4, 0x0
    bne lbl_80053CE0
    lis r3, lbl_802261D8@ha
    li r4, 0x0
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    bl fn_8003756C
lbl_80053CE0:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    bne lbl_8005404C
    lis r3, lbl_802261D8@ha
    li r4, 0x0
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r3, 0x40(r3)
    bl fn_8001EA8C
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl fn_80040B68
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl fn_8004250C
    mr r3, r31
    li r4, 0x0
    bl fn_80042330
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl fn_800409D8
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl fn_8005FDC8
    mr r3, r31
    li r4, 0x0
    bl fn_8005FD4C
    mr r3, r31
    li r4, 0x0
    bl fn_8005FD8C
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl fn_8002B9FC
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl debug_print_flags
    mr r3, r31
    li r4, 0x1
    bl debug_print_flags
    mr r3, r31
    li r4, 0x2
    bl debug_print_flags
    mr r3, r31
    li r4, 0x3
    bl debug_print_flags
    mr r3, r31
    li r4, 0x4
    bl debug_print_flags
    mr r3, r31
    li r4, 0x5
    bl debug_print_flags
    mr r3, r31
    li r4, 0x6
    bl debug_print_flags
    mr r3, r31
    li r4, 0x7
    bl debug_print_flags
    mr r3, r31
    li r4, 0x8
    bl debug_print_flags
    mr r3, r31
    li r4, 0x9
    bl debug_print_flags
    mr r3, r31
    li r4, 0xa
    bl debug_print_flags
    mr r3, r31
    li r4, 0xb
    bl debug_print_flags
    mr r3, r31
    li r4, 0xc
    bl debug_print_flags
    lwz r4, 0x0(r31)
    la r3, lbl_80278C90(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r3, 0x114(r31)
    bl print_mot_flags
    lwz r4, 0x86c(r31)
    addi r3, r28, 0x80
    crclr 6
    bl GLIB_DPrintf
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl debug_print_values_3
    mr r3, r31
    li r4, 0x0
    bl debug_print_values_1
    mr r3, r31
    li r4, 0x0
    bl fn_8005406C
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl debug_print_values_2
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl fn_8003E10C
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl fn_8003807C
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl fn_8002C7FC
    b lbl_8005404C
    lwz r3, 0x114(r31)
    bl fn_8006C698
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl debug_mode_print
    b lbl_8005404C
    mr r3, r31
    li r4, 0x0
    bl fn_800407D8
    b lbl_8005404C
    lwz r3, 0x114(r31)
    bl fn_8006C698
    la r3, lbl_80278C98(r2)
    crclr 6
    bl GLIB_DPrintf
    mr r3, r31
    li r4, 0x0
    bl debug_print_values_2
    la r3, lbl_80278C98(r2)
    crclr 6
    bl GLIB_DPrintf
    mr r3, r31
    li r4, 0x0
    bl debug_print_flags
    mr r3, r31
    li r4, 0x1
    bl debug_print_flags
    mr r3, r31
    li r4, 0x2
    bl debug_print_flags
    mr r3, r31
    li r4, 0x3
    bl debug_print_flags
    mr r3, r31
    li r4, 0x4
    bl debug_print_flags
    mr r3, r31
    li r4, 0x5
    bl debug_print_flags
    mr r3, r31
    li r4, 0x6
    bl debug_print_flags
    mr r3, r31
    li r4, 0x7
    bl debug_print_flags
    mr r3, r31
    li r4, 0x8
    bl debug_print_flags
    mr r3, r31
    li r4, 0x9
    bl debug_print_flags
    mr r3, r31
    li r4, 0xa
    bl debug_print_flags
    mr r3, r31
    li r4, 0xb
    bl debug_print_flags
    mr r3, r31
    li r4, 0xc
    bl debug_print_flags
    lwz r4, 0x0(r31)
    la r3, lbl_80278C90(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r3, 0x114(r31)
    bl print_mot_flags
    lwz r4, 0x86c(r31)
    addi r3, r28, 0x80
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x868(r31)
    addi r3, r28, 0x8c
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x7fc(r31)
    addi r3, r28, 0x98
    rlwinm r4, r0, 0, 16, 16
    crclr 6
    bl GLIB_DPrintf
    lwz r3, 0x4(r31)
    li r4, 0x2
    bl fn_800E33BC
    mr r29, r3
    lwz r3, 0x4(r31)
    li r4, 0x1
    bl fn_800E33BC
    mr r30, r3
    lwz r3, 0x4(r31)
    li r4, 0x0
    bl fn_800E33BC
    mr r4, r3
    mr r5, r30
    mr r6, r29
    addi r3, r28, 0xa4
    crclr 6
    bl GLIB_DPrintf
    lwz r3, 0x34(r31)
    cmplwi r3, 0x0
    beq lbl_8005404C
    lwz r4, 0x30(r3)
    addi r3, r28, 0xb8
    crclr 6
    bl GLIB_DPrintf
lbl_8005404C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8005406C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lis r3, lbl_80200AB0@ha
    addi r31, r3, lbl_80200AB0@l
    lwz r4, 0x0(r30)
    lwz r5, 0x4(r30)
    addi r3, r31, 0xc4
    lwz r6, 0x8(r30)
    lwz r7, 0xc(r30)
    lwz r8, 0x10(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x14(r30)
    addi r3, r31, 0xe8
    lwz r5, 0x1c(r30)
    lwz r6, 0x20(r30)
    lwz r7, 0x24(r30)
    lwz r8, 0x2c(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x854(r30)
    addi r3, r31, 0x110
    lwz r5, 0x858(r30)
    lwz r6, 0x85c(r30)
    lwz r7, 0x860(r30)
    lwz r8, 0x864(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80054104() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r3
    lwz r0, 0x99c(r3)
    lwz r31, 0x110(r3)
    cmpwi r0, 0x0
    beq lbl_80054388
    lwz r3, 0x994(r30)
    addi r0, r3, 0x1
    stw r0, 0x994(r30)
    lwz r0, 0x9a0(r30)
    cmpwi r0, 0x0
    beq lbl_8005414C
    cmpwi r0, -0x1
    bne lbl_8005420C
lbl_8005414C:
    lwz r4, 0x994(r30)
    lis r3, 0x4330
    lwz r0, 0x998(r30)
    mulli r4, r4, 0xff
    stw r3, 0x10(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_80278C28(r2)
    stw r0, 0x1c(r1)
    xoris r0, r4, 0x8000
    stw r0, 0x14(r1)
    lbz r4, 0x988(r30)
    stw r3, 0x18(r1)
    lfd f1, 0x10(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f1, f2
    lbz r0, 0x98c(r30)
    fsubs f0, f0, f2
    subf r0, r4, r0
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r5, 0x24(r1)
    mullw r0, r5, r0
    srawi r0, r0, 8
    add r0, r4, r0
    stb r0, 0x990(r30)
    lbz r3, 0x989(r30)
    lbz r0, 0x98d(r30)
    subf r0, r3, r0
    mullw r0, r5, r0
    srawi r0, r0, 8
    add r0, r3, r0
    stb r0, 0x991(r30)
    lbz r3, 0x98a(r30)
    lbz r0, 0x98e(r30)
    subf r0, r3, r0
    mullw r0, r5, r0
    srawi r0, r0, 8
    add r0, r3, r0
    stb r0, 0x992(r30)
    lbz r3, 0x98b(r30)
    lbz r0, 0x98f(r30)
    subf r0, r3, r0
    mullw r0, r5, r0
    srawi r0, r0, 8
    add r0, r3, r0
    stb r0, 0x993(r30)
    b lbl_800542C8
lbl_8005420C:
    lwz r4, 0x994(r30)
    lis r3, 0x4330
    lwz r0, 0x998(r30)
    mulli r4, r4, 0xff
    stw r3, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_80278C28(r2)
    stw r0, 0x1c(r1)
    xoris r0, r4, 0x8000
    stw r0, 0x24(r1)
    lbz r4, 0x98c(r30)
    stw r3, 0x18(r1)
    lfd f1, 0x20(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f1, f2
    lbz r0, 0x988(r30)
    fsubs f0, f0, f2
    subf r0, r4, r0
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
    mullw r0, r5, r0
    srawi r0, r0, 8
    add r0, r4, r0
    stb r0, 0x990(r30)
    lbz r3, 0x98d(r30)
    lbz r0, 0x989(r30)
    subf r0, r3, r0
    mullw r0, r5, r0
    srawi r0, r0, 8
    add r0, r3, r0
    stb r0, 0x991(r30)
    lbz r3, 0x98e(r30)
    lbz r0, 0x98a(r30)
    subf r0, r3, r0
    mullw r0, r5, r0
    srawi r0, r0, 8
    add r0, r3, r0
    stb r0, 0x992(r30)
    lbz r3, 0x98f(r30)
    lbz r0, 0x98b(r30)
    subf r0, r3, r0
    mullw r0, r5, r0
    srawi r0, r0, 8
    add r0, r3, r0
    stb r0, 0x993(r30)
lbl_800542C8:
    lwz r3, 0x994(r30)
    lwz r0, 0x998(r30)
    cmpw r3, r0
    bne lbl_80054374
    lwz r3, 0x99c(r30)
    subi r0, r3, 0x1
    stw r0, 0x99c(r30)
    lwz r0, 0x9a0(r30)
    cmpwi r0, -0x1
    beq lbl_80054310
    li r0, 0x0
    stw r0, 0x994(r30)
    lwz r3, 0x9a0(r30)
    addi r0, r3, 0x1
    stw r0, 0x9a0(r30)
    lwz r0, 0x9a0(r30)
    clrlwi r0, r0, 31
    stw r0, 0x9a0(r30)
lbl_80054310:
    lwz r0, 0x99c(r30)
    cmpwi r0, 0x0
    bne lbl_80054374
    lwz r0, 0x9a0(r30)
    cmpwi r0, -0x1
    bne lbl_80054340
    lwz r0, 0x984(r30)
    mr r3, r31
    addi r4, r1, 0xc
    stw r0, 0xc(r1)
    bl fn_8009FD8C
    b lbl_80054654
lbl_80054340:
    li r0, 0x0
    li r4, -0x1
    stw r0, 0x994(r30)
    li r3, 0x1
    li r0, 0xa
    stw r4, 0x9a0(r30)
    stw r3, 0x99c(r30)
    stw r0, 0x998(r30)
    lwz r0, 0x990(r30)
    stw r0, 0x988(r30)
    lwz r0, 0x984(r30)
    stw r0, 0x98c(r30)
    b lbl_80054654
lbl_80054374:
    lwz r0, 0x990(r30)
    mr r3, r31
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    bl fn_8009FD8C
lbl_80054388:
    lwz r3, 0x124(r31)
    cmplwi r3, 0x0
    beq lbl_80054654
    lwz r0, 0x9d4(r30)
    cmpwi r0, 0x0
    beq lbl_80054654
    lwz r4, 0x9cc(r30)
    addi r0, r4, 0x1
    stw r0, 0x9cc(r30)
    lwz r0, 0x9d8(r30)
    cmpwi r0, 0x0
    beq lbl_800543C0
    cmpwi r0, -0x1
    bne lbl_80054480
lbl_800543C0:
    lwz r5, 0x9cc(r30)
    lis r4, 0x4330
    lwz r0, 0x9d0(r30)
    mulli r5, r5, 0xff
    stw r4, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_80278C28(r2)
    stw r0, 0x1c(r1)
    xoris r0, r5, 0x8000
    stw r0, 0x24(r1)
    lbz r5, 0x9c0(r30)
    stw r4, 0x18(r1)
    lfd f1, 0x20(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f1, f2
    lbz r0, 0x9c4(r30)
    fsubs f0, f0, f2
    subf r0, r5, r0
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r6, 0x14(r1)
    mullw r0, r6, r0
    srawi r0, r0, 8
    add r0, r5, r0
    stb r0, 0x9c8(r30)
    lbz r4, 0x9c1(r30)
    lbz r0, 0x9c5(r30)
    subf r0, r4, r0
    mullw r0, r6, r0
    srawi r0, r0, 8
    add r0, r4, r0
    stb r0, 0x9c9(r30)
    lbz r4, 0x9c2(r30)
    lbz r0, 0x9c6(r30)
    subf r0, r4, r0
    mullw r0, r6, r0
    srawi r0, r0, 8
    add r0, r4, r0
    stb r0, 0x9ca(r30)
    lbz r4, 0x9c3(r30)
    lbz r0, 0x9c7(r30)
    subf r0, r4, r0
    mullw r0, r6, r0
    srawi r0, r0, 8
    add r0, r4, r0
    stb r0, 0x9cb(r30)
    b lbl_8005453C
lbl_80054480:
    lwz r5, 0x9cc(r30)
    lis r4, 0x4330
    lwz r0, 0x9d0(r30)
    mulli r5, r5, 0xff
    stw r4, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_80278C28(r2)
    stw r0, 0x1c(r1)
    xoris r0, r5, 0x8000
    stw r0, 0x24(r1)
    lbz r5, 0x9c4(r30)
    stw r4, 0x18(r1)
    lfd f1, 0x20(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f1, f2
    lbz r0, 0x9c0(r30)
    fsubs f0, f0, f2
    subf r0, r5, r0
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r6, 0x14(r1)
    mullw r0, r6, r0
    srawi r0, r0, 8
    add r0, r5, r0
    stb r0, 0x9c8(r30)
    lbz r4, 0x9c5(r30)
    lbz r0, 0x9c1(r30)
    subf r0, r4, r0
    mullw r0, r6, r0
    srawi r0, r0, 8
    add r0, r4, r0
    stb r0, 0x9c9(r30)
    lbz r4, 0x9c6(r30)
    lbz r0, 0x9c2(r30)
    subf r0, r4, r0
    mullw r0, r6, r0
    srawi r0, r0, 8
    add r0, r4, r0
    stb r0, 0x9ca(r30)
    lbz r4, 0x9c7(r30)
    lbz r0, 0x9c3(r30)
    subf r0, r4, r0
    mullw r0, r6, r0
    srawi r0, r0, 8
    add r0, r4, r0
    stb r0, 0x9cb(r30)
lbl_8005453C:
    lwz r4, 0x9cc(r30)
    lwz r0, 0x9d0(r30)
    cmpw r4, r0
    bne lbl_80054614
    lwz r4, 0x9d4(r30)
    subi r0, r4, 0x1
    stw r0, 0x9d4(r30)
    lwz r0, 0x9d8(r30)
    cmpwi r0, -0x1
    beq lbl_80054584
    li r0, 0x0
    stw r0, 0x9cc(r30)
    lwz r4, 0x9d8(r30)
    addi r0, r4, 0x1
    stw r0, 0x9d8(r30)
    lwz r0, 0x9d8(r30)
    clrlwi r0, r0, 31
    stw r0, 0x9d8(r30)
lbl_80054584:
    lwz r0, 0x9d4(r30)
    cmpwi r0, 0x0
    bne lbl_80054614
    lwz r0, 0x9d8(r30)
    cmpwi r0, -0x1
    bne lbl_800545AC
    lwz r0, 0x0(r30)
    rlwinm r0, r0, 0, 10, 8
    stw r0, 0x0(r30)
    b lbl_800545DC
lbl_800545AC:
    li r0, 0x0
    li r5, -0x1
    stw r0, 0x9cc(r30)
    li r4, 0x1
    li r0, 0xa
    stw r5, 0x9d8(r30)
    stw r4, 0x9d4(r30)
    stw r0, 0x9d0(r30)
    lwz r0, 0x9c8(r30)
    stw r0, 0x9c0(r30)
    lwz r0, 0x984(r30)
    stw r0, 0x9c4(r30)
lbl_800545DC:
    lbz r4, 0x9cb(r30)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    lfd f2, lbl_80278CA0(r2)
    stw r4, 0x24(r1)
    lfs f0, lbl_80278C9C(r2)
    lfd f1, 0x20(r1)
    lbz r4, 0x9c8(r30)
    fsubs f1, f1, f2
    lbz r5, 0x9c9(r30)
    lbz r6, 0x9ca(r30)
    fdivs f1, f1, f0
    bl fn_8009FC68
    b lbl_80054654
lbl_80054614:
    lbz r4, 0x9cb(r30)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    lfd f2, lbl_80278CA0(r2)
    stw r4, 0x24(r1)
    lfs f0, lbl_80278C9C(r2)
    lfd f1, 0x20(r1)
    lbz r4, 0x9c8(r30)
    fsubs f1, f1, f2
    lbz r5, 0x9c9(r30)
    lbz r6, 0x9ca(r30)
    fdivs f1, f1, f0
    bl fn_8009FC68
    lwz r0, 0x0(r30)
    oris r0, r0, 0x40
    stw r0, 0x0(r30)
lbl_80054654:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8005466C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_80054944
    lwz r4, 0x0(r31)
    rlwinm. r0, r4, 0, 7, 7
    beq lbl_80054944
    clrrwi. r0, r4, 31
    beq lbl_800547D8
    bl fn_8004F550
    lwz r0, 0x28c(r3)
    cmpwi r0, 0x0
    bgt lbl_800546F4
    li r0, 0x3
    mr r3, r31
    stw r0, 0x1c(r1)
    addi r5, r1, 0x1c
    li r4, 0x0
    li r6, 0x0
    bl fn_80034808
    mr r3, r31
    bl fn_8002C6E0
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_80060AA0
    mr r3, r31
    bl fn_80060A80
    mr r3, r31
    bl fn_8004F03C
lbl_800546F4:
    mr r3, r31
    bl fn_8004F550
    cmplwi r3, 0x0
    beq lbl_80054778
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    bne lbl_80054778
    lwz r0, 0x0(r31)
    clrlwi. r0, r0, 31
    beq lbl_80054778
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80054778
    li r0, 0x3
    mr r3, r31
    stw r0, 0x18(r1)
    addi r5, r1, 0x18
    li r4, 0x0
    li r6, 0x0
    bl fn_80034808
    mr r3, r31
    bl fn_8002C6E0
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_80060AA0
    mr r3, r31
    bl fn_80060A80
    mr r3, r31
    bl fn_8004F03C
    lwz r3, 0x4(r31)
    li r4, 0x0
    bl fn_800D0DC0
lbl_80054778:
    mr r3, r31
    bl fn_8004F550
    cmplwi r3, 0x0
    beq lbl_800547D8
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800547D8
    li r0, 0x3
    mr r3, r31
    stw r0, 0x14(r1)
    addi r5, r1, 0x14
    li r4, 0x0
    li r6, 0x0
    bl fn_80034808
    mr r3, r31
    bl fn_8002C6E0
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_80060AA0
    mr r3, r31
    bl fn_80060A80
    mr r3, r31
    bl fn_8004F03C
lbl_800547D8:
    lwz r4, 0x150(r31)
    clrlwi. r0, r4, 31
    beq lbl_80054854
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80054804
    lwz r3, 0x128(r31)
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_80054854
    rlwinm. r0, r3, 0, 11, 11
    bne lbl_80054854
lbl_80054804:
    rlwinm. r0, r4, 0, 29, 29
    bne lbl_80054854
    li r0, 0x3
    stw r0, 0x10(r1)
    lwz r0, 0x87c(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80054838
    lwz r4, 0x830(r31)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80054838:
    mr r3, r31
    addi r5, r1, 0x10
    li r4, 0x0
    li r6, 0x0
    bl fn_80034808
    mr r3, r31
    bl fn_8004F03C
lbl_80054854:
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_80054898
    mr r3, r31
    bl fn_8004F550
    cmplwi r3, 0x0
    beq lbl_80054898
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80054890
    lwz r3, 0x128(r3)
    rlwinm. r0, r3, 0, 16, 16
    bne lbl_80054890
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_80054898
lbl_80054890:
    mr r3, r31
    bl fn_8004F03C
lbl_80054898:
    lwz r3, 0x150(r31)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_800548E8
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 12, 12
    bne lbl_800548BC
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_800548E8
lbl_800548BC:
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_800548E8
    li r0, 0x3
    mr r3, r31
    stw r0, 0xc(r1)
    addi r5, r1, 0xc
    li r4, 0x0
    li r6, 0x0
    bl fn_80034808
    mr r3, r31
    bl fn_8004F03C
lbl_800548E8:
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_80054944
    li r0, 0x3
    mr r3, r31
    stw r0, 0x8(r1)
    addi r5, r1, 0x8
    li r4, 0x0
    li r6, 0x0
    bl fn_80034808
    mr r3, r31
    bl fn_8002C6E0
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_80060AA0
    mr r3, r31
    bl fn_80060A80
    mr r3, r31
    bl fn_8004F03C
    lwz r0, 0x150(r31)
    rlwinm r0, r0, 0, 12, 10
    stw r0, 0x150(r31)
lbl_80054944:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80054958() {
    nofralloc
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    bne lbl_80054970
    li r0, 0x1
    stw r0, 0x868(r3)
    blr
lbl_80054970:
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    beqlr
    lis r4, lbl_802261C8@ha
    li r7, 0x0
    addi r5, r4, lbl_802261C8@l
    lwz r4, 0x0(r5)
    lwz r6, 0xc(r4)
    b lbl_800549AC
lbl_80054994:
    lwz r4, 0x0(r6)
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800549A8
    addi r7, r7, 0x1
lbl_800549A8:
    lwz r6, 0xc(r6)
lbl_800549AC:
    cmplwi r6, 0x0
    bne lbl_80054994
    lwzu r4, 0x4(r5)
    lwz r6, 0xc(r4)
    b lbl_800549D8
lbl_800549C0:
    lwz r4, 0x0(r6)
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800549D4
    addi r7, r7, 0x1
lbl_800549D4:
    lwz r6, 0xc(r6)
lbl_800549D8:
    cmplwi r6, 0x0
    bne lbl_800549C0
    lwzu r4, 0x4(r5)
    lwz r6, 0xc(r4)
    b lbl_80054A04
lbl_800549EC:
    lwz r4, 0x0(r6)
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80054A00
    addi r7, r7, 0x1
lbl_80054A00:
    lwz r6, 0xc(r6)
lbl_80054A04:
    cmplwi r6, 0x0
    bne lbl_800549EC
    lwz r4, 0x4(r5)
    lwz r6, 0xc(r4)
    b lbl_80054A30
lbl_80054A18:
    lwz r4, 0x0(r6)
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80054A2C
    addi r7, r7, 0x1
lbl_80054A2C:
    lwz r6, 0xc(r6)
lbl_80054A30:
    cmplwi r6, 0x0
    bne lbl_80054A18
    cmpwi r7, 0x0
    bnelr
    li r0, 0x0
    stw r0, 0x868(r3)
    blr
}

asm void animate_item_on_back_while_running() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r4, 0x1c(r3)
    subi r0, r4, 0x6
    cmplwi r0, 0x1e
    bgt lbl_80054AD0
    lis r4, jumptable_80209184@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80209184@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lis r4, 0x11
    lwz r5, 0x128(r3)
    addi r0, r4, -0x8000
    and. r0, r5, r0
    bne lbl_80054AD0
    lwz r5, 0x114(r3)
    lwz r4, 0x0(r5)
    rlwinm. r0, r4, 0, 22, 22
    bne lbl_80054AAC
    rlwinm. r0, r4, 0, 29, 29
    beq lbl_80054AD0
lbl_80054AAC:
    lwz r0, 0x0(r5)
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0x0(r5)
    lwz r4, 0x114(r3)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x0(r4)
    lwz r3, 0x114(r3)
    bl animation_parse
lbl_80054AD0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
#include "game/chr.h"
#include "game/slib.h"
#include "game/model.h"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
extern gu32 lbl_802261C8[4];        /* cabezas de las 4 listas de equipo */
#define FOR_TEAM(t, n) for (n = DP(ChrNode, DP(ChrNode, lbl_802261C8[t].v)->next); n != NULL; n = DP(ChrNode, n->next))
u8* fn_8004F550(u8* c);
void fn_8004F03C(u8* c);
/* RKO (10/10/26 08:16) — T5.58: el 4.º es un puntero al float (o NULL), como en code_800180e8.c (r7 de fn_80112F00) */
void fn_80034808(u8* c, s32 a, gs32* state, void* f);
void fn_8002C6E0(u8* c);
void fn_80060ABC(u8* c);
void fn_80060AA0(u8* c);
void fn_80060A80(u8* c);
void fn_800D0DC0(s32 slot, s32 x);
/* RKO (10/10/26 08:16) — T5.58: el 5.º de sound_queue_add es un s32 (sound_q.c lo guarda en SoundQ.extra): las
 * direcciones van con GADDR y NULL como 0 (tools/protoxtu.py) */
void sound_queue_add(s32 kind, s32 id, s32 vol, s32 x, s32 extra);

/* ¿hay más de un personaje y todos tienen ya su modelo? */
s32 fn_80052F80(void) {
    s32 n = 0, loaded = 0, t;
    ChrNode* e;

    for (t = 0; t < 4; t++) {
        FOR_TEAM(t, e) {
            n++;
            if (CU32(DP(u8, e->chr), 0x110) != 0) loaded++;
        }
    }
    if (n <= 1) return 0;
    return n == loaded;
}

static void chr_retire(u8* c, s32 full) {
    gs32 st;

    st.v = 3;
    fn_80034808(c, 0, &st, NULL);
    if (full) {
        fn_8002C6E0(c);
        fn_80060ABC(c);
        fn_80060AA0(c);
        fn_80060A80(c);
    }
    fn_8004F03C(c);
}

/* acompañantes (flag 0x01000000): se retiran si su dueño cae, se va o lo piden sus flags */
void fn_8005466C(u8* c, s32 x) {
    u32 f150;

    (void)x;
    if (CS32(c, 0x868) != 0) return;
    if (!(CU32(c, 0x0) & 0x01000000)) return;
    if (CU32(c, 0x0) & 0x80000000) {
        u8* own = fn_8004F550(c);

        if (CS32(own, 0x28C) <= 0) chr_retire(c, 1);
        own = fn_8004F550(c);
        if (own != NULL && !(CU32(own, 0x0) & 1) && (CU32(c, 0x0) & 1) && !(CU32(c, 0x150) & 4)) {
            chr_retire(c, 1);
            fn_800D0DC0(CS32(c, 0x4), 0);
        }
        own = fn_8004F550(c);
        if (own != NULL && (CU32(own, 0x0) & 0x10)) chr_retire(c, 1);
    }
    f150 = CU32(c, 0x150);
    if ((f150 & 1) &&
        ((CU32(c, 0x12C) & 0x04000000) || ((CU32(c, 0x128) & 0x8000) && !(CU32(c, 0x128) & 0x100000))) &&
        !(f150 & 4)) {
        if (!(CU32(c, 0x87C) & 4)) sound_queue_add(0x300, CS32(c, 0x830), 0x7F00, 0, 0);
        chr_retire(c, 0);
    }
    if (CU32(c, 0x150) & 0x20000) {
        u8* own = fn_8004F550(c);

        if (own != NULL && ((CU32(own, 0x12C) & 0x04000000) || (CU32(own, 0x128) & 0x8000) ||
                            (CU32(own, 0x128) & 0x100000))) {
            fn_8004F03C(c);
        }
    }
    f150 = CU32(c, 0x150);
    if ((f150 & 8) && ((CU32(c, 0x148) & 0x80000) || !(CU32(c, 0x12C) & 0x80)) && !(f150 & 4)) chr_retire(c, 0);
    if (CU32(c, 0x150) & 0x100000) {
        chr_retire(c, 1);
        CU32(c, 0x150) &= ~0x100000;
    }
}

/* fuera de combate (+0x868) mientras alguien tenga el flag 8 de +0x148 */
void fn_80054958(u8* c, s32 x) {
    s32 t, k = 0;
    ChrNode* e;

    (void)x;
    if (!(CU32(c, 0x0) & 1)) CS32(c, 0x868) = 1;
    if (CS32(c, 0x868) == 0) return;
    for (t = 0; t < 4; t++) {
        FOR_TEAM(t, e) {
            if (CU32(DP(u8, e->chr), 0x148) & 8) k++;
        }
    }
    if (k == 0) CS32(c, 0x868) = 0;
}

/* RKO (01/10/26 08:43) — T5.46: equipo (0-3) del personaje c según su cabeza de lista (+0x970); -1 sin personaje o si
 * no es ninguna de las 4. c es una dirección de consola (así lo declara seq9.c). */
s32 fn_80053070(s32 a) {
    u32 t;

    if (a == 0) return -1;
    t = CU32(DP(u8, a), 0x970);
    if (t == lbl_802261C8[0].v) return 0;
    if (t == lbl_802261C8[1].v) return 1;
    if (t == lbl_802261C8[2].v) return 2;
    if (t == lbl_802261C8[3].v) return 3;
    return -1;
}

/* RKO (01/10/26 08:43) — T5.46: b-ésimo (desde 1; 0 = el primero) personaje vivo (flag 1), no acompañante, sin el flag
 * 0x200 de +0x134 y de otro equipo que a (chr_p o 0), recorriendo GameCfg.chr[12]; NULL si no hay o faltan listas */
void* fn_80053484(s32 a, s32 b) {
    s32 team, k, n = 0;

    if (lbl_802261C8[0].v == 0 || lbl_802261C8[1].v == 0 || lbl_802261C8[2].v == 0 || lbl_802261C8[3].v == 0) {
        return NULL;
    }
    team = fn_80053070(a);
    for (k = 0; k < 12; k++) {
        u8* c;

        if (lbl_802261D8.chr[k] == 0) continue;
        if (team == fn_80053070((s32)lbl_802261D8.chr[k])) continue;
        c = DP(u8, lbl_802261D8.chr[k]);
        if (!(CU32(c, 0x0) & 1)) continue;
        if (CU32(c, 0x0) & 0x01000000) continue;
        if (CU32(c, 0x134) & 0x200) continue;
        if (b != 0 && ++n < b) continue;
        return DP(void, lbl_802261D8.chr[k]);
    }
    return NULL;
}

/* RKO (01/10/26 08:43) — T5.46: libera lo del personaje: 4 bloques de 0x30 B desde +0x50 (modelo y su submodelo,
 * bloque del heap, 3 nodos de listas de lbl_80228F28), su nodo de equipo, el nodo de +0x168, su enlace en el jugador y
 * su hueco de GameCfg.chr. Si el modelo de +0x50 es el «actual» (+0xE0), vacía +0xE0…+0xF4 antes. */
void fn_800722F0(GameModel* m);
void fn_8006BFC4(void* m);
void fn_80067D14(u8* node, void* list);
ChrNode* fn_8002B7F8(ChrNode* n);
void fn_8003A0CC(void* c);
void fn_80053AC8(void* cp) {
    u8* c = (u8*)cp;
    u8* p = c;
    s32 k;

    if (CU32(c, 0x50) == CU32(c, 0xE0)) {
        CU32(c, 0xE0) = 0;
        CU32(c, 0xE8) = 0;
        CU32(c, 0xEC) = 0;
        CU32(c, 0xF0) = 0;
        CU32(c, 0xF4) = 0;
    }
    for (k = 0; k < 4; k++, p += 0x30) {
        if (CU32(p, 0x50) != 0) {
            fn_800722F0(DP(GameModel, CU32(p, 0x50)));
            fn_800722F0(DP(GameModel, CU32(DP(u8, CU32(p, 0x50)), 0x124)));
            fn_8006BFC4(DP(void, CU32(p, 0x50)));
        }
        if (CU32(p, 0x58) != 0) SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, CU32(p, 0x58)));
        if (CU32(p, 0x5C) != 0) fn_80067D14(DP(u8, CU32(p, 0x5C)), lbl_80228F28 + 0x30);
        if (CU32(p, 0x60) != 0) fn_80067D14(DP(u8, CU32(p, 0x60)), lbl_80228F28 + 0x30);
        if (CU32(p, 0x64) != 0) fn_80067D14(DP(u8, CU32(p, 0x64)), lbl_80228F28);
    }
    fn_8002B7F8(DP(ChrNode, CU32(c, 0x974)));
    fn_8003A0CC(c);
    if (CU32(c, 0x168) != 0) fn_80067D14(DP(u8, CU32(c, 0x168)), lbl_80228F28 + 0x30);
    if (CU32(c, 0x34) != 0) CU32(DP(u8, CU32(c, 0x34)), 0x34) = 0;
    DP(gu32, GADDR(&lbl_802261D8) + 0x2220 + (u32)CS32(c, 0x4) * 4u)->v = 0;
}

/* RKO (01/10/26 08:43) — T5.46: volcados de depuración del personaje (HUD de depuración, nivel de MenuCursor +0x24…
 * +0x2A según su puerto). Solo formatea texto (GLIB_DPrintf) o llama a los volcados de cada parte; con el nivel 0 (el
 * habitual) no hace nada. */
void GLIB_DPrintf(char* fmt, ...);
void fn_8003756C(void* scene, s32 x);
void fn_8001EA8C(void* cam, s32 b);
void fn_80040B68(void* c, s32 x);
void fn_8004250C(void* c, s32 x);
void fn_80042330(void* c, s32 x);
void fn_800409D8(void* c, s32 x);
void fn_8005FDC8(void* c, s32 x);
void fn_8005FD4C(void* c, s32 x);
void fn_8005FD8C(void* c, s32 x);
void fn_8002B9FC(void* c, s32 x);
void debug_print_flags(void* c, s32 k);
void print_mot_flags(void* m);
void debug_print_values_3(void* c, s32 x);
void debug_print_values_1(void* c, s32 x);
void fn_8005406C(void* c, s32 x);
void debug_print_values_2(void* c, s32 x);
void fn_8003E10C(void* c, s32 x);
void fn_8003807C(void* c, s32 x);
void fn_8002C7FC(void* c, s32 x);
void fn_8006C698(void* m);
void debug_mode_print(void* c, s32 x);
void fn_800407D8(void* c, s32 x);
s32 fn_800E33BC(s32 slot, s32 k);
extern char lbl_80278C90[8];   /* "%08X\n"… (formato de los flags) */
extern char lbl_80278C98[2];
extern char lbl_80200AB0[0x140];

#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)

static void dpg_flags(void* c) {
    s32 k;

    for (k = 0; k <= 0xC; k++) debug_print_flags(c, k);
}

void debug_print_group(void* cp, s32 x) {
    u8* c = (u8*)cp;
    u8* fmt = (u8*)lbl_80200AB0;
    u8* cur = (u8*)&lbl_802233A8;
    s32 slot = CS32(c, 0x4);
    u32 sel = 0;

    (void)x;
    if (slot == 0) sel = (u32)(s32)CS16(cur, 0x24);
    if (slot == 1) sel = (u32)(s32)CS16(cur, 0x26);
    if (slot == 2) sel = (u32)(s32)CS16(cur, 0x28);
    if (slot == 3) sel = (u32)(s32)CS16(cur, 0x2A);
    switch (sel) {
    case 1:
        if (slot == 0) fn_8003756C(DP(void, lbl_802261D8.sceneWork), 0);
        if (CS32(c, 0x4) == 1) fn_8001EA8C(DP(void, CU32(DP(u8, lbl_802261D8.sceneWork), 0x40)), 0);
        break;
    case 2:
        fn_80040B68(c, 0);
        break;
    case 3:
        fn_8004250C(c, 0);
        fn_80042330(c, 0);
        break;
    case 4:
        fn_800409D8(c, 0);
        break;
    case 5:
        fn_8005FDC8(c, 0);
        fn_8005FD4C(c, 0);
        fn_8005FD8C(c, 0);
        break;
    case 6:
        fn_8002B9FC(c, 0);
        break;
    case 7:
        dpg_flags(c);
        GLIB_DPrintf(lbl_80278C90, CU32(c, 0x0));
        print_mot_flags(DP(void, CU32(c, 0x114)));
        GLIB_DPrintf((char*)fmt + 0x80, CU32(c, 0x86C));
        break;
    case 8:
        debug_print_values_3(c, 0);
        debug_print_values_1(c, 0);
        fn_8005406C(c, 0);
        break;
    case 9:
        debug_print_values_2(c, 0);
        break;
    case 10:
        fn_8003E10C(c, 0);
        break;
    case 11:
        fn_8003807C(c, 0);
        break;
    case 12:
        fn_8002C7FC(c, 0);
        break;
    case 13:
        fn_8006C698(DP(void, CU32(c, 0x114)));
        break;
    case 14:
        debug_mode_print(c, 0);
        break;
    case 15:
        fn_800407D8(c, 0);
        break;
    case 16: {
        s32 v2, v1, v0;

        fn_8006C698(DP(void, CU32(c, 0x114)));
        GLIB_DPrintf(lbl_80278C98);
        debug_print_values_2(c, 0);
        GLIB_DPrintf(lbl_80278C98);
        dpg_flags(c);
        GLIB_DPrintf(lbl_80278C90, CU32(c, 0x0));
        print_mot_flags(DP(void, CU32(c, 0x114)));
        GLIB_DPrintf((char*)fmt + 0x80, CU32(c, 0x86C));
        GLIB_DPrintf((char*)fmt + 0x8C, CU32(c, 0x868));
        GLIB_DPrintf((char*)fmt + 0x98, CU32(c, 0x7FC) & 0x8000);
        v2 = fn_800E33BC(CS32(c, 0x4), 2);
        v1 = fn_800E33BC(CS32(c, 0x4), 1);
        v0 = fn_800E33BC(CS32(c, 0x4), 0);
        GLIB_DPrintf((char*)fmt + 0xA4, v0, v1, v2);
        if (CU32(c, 0x34) != 0) GLIB_DPrintf((char*)fmt + 0xB8, CU32(DP(u8, CU32(c, 0x34)), 0x30));
        break;
    }
    default:
        break;
    }
}

/* RKO (02/10/26 21:46) — T5.50: fn_80052EA4, índice de foe entre los rivales activos: recorre las 4 listas de equipo
 * salvo la propia (c+0x970) y cuenta los personajes con el bit 1 y sin 0x10 ni 0x01000000 (acompañante) hasta dar con
 * foe; si no está, devuelve cuántos hay. Lo guardan en +0x9DC. */
s32 fn_80052EA4(void* c, u32 foe);

s32 fn_80052EA4(void* c, u32 foe) {
    s32 n = 0, t;
    ChrNode* e;

    for (t = 0; t < 4; t++) {
        if (CU32(c, 0x970) == lbl_802261C8[t].v) continue;
        FOR_TEAM(t, e) {
            u32 f = CU32(DP(u8, e->chr), 0x0);

            if ((f & 0x10) || (f & 0x01000000) || !(f & 1)) continue;
            if (e->chr == foe) return n;
            n++;
        }
    }
    return n;
}

/* RKO (03/10/26 14:45) — T5.51: fn_80053584 y fn_80053680 (rivales, cada frame desde fn_80054AE4 y al crear
 * personajes). Prototipos de los callees deducidos con callgraph argregs. */
#include "guest/ppcfp.h"
#define CU16(c, o) (((gu16*)((u8*)(c) + (o)))->v)
extern const gf32 lbl_80278C8C;   /* 1e9: distancia inicial del rival más cercano */
int TskSendMsg(int msg);           /* tsk.c */
void fn_8003F1EC(void* c, s32 x);  /* battle.c, hoja: chakra (+0x28C) += x */
s32 fn_8004F234(s32 x);
int fn_8002B510(ChrNode* head);    /* chr_obj.c: personajes vivos de una lista de equipo */
void movement_set_chr(void* m, void* v);
f32 PSVECDistance(const void* a, const void* b);

/* RKO (03/10/26 14:45) — T5.51: en el modo de escena 4, sin el flag del parámetro x: si el personaje c (no
 * acompañante, jugador con +0x94 < 2) tiene el bit 0x4000 de +0x3C0, está en el estado 0x8000 de +0x128 (sin
 * 0x100000), sin 0x01000000 en +0x140, sin 0x04000000 en +0x12C, sin el flag 0x10 y con al menos 0x2D00 de chakra
 * (+0x28C), gasta 0x2D00 (fn_8003F1EC) y manda el mensaje 0x100 a las tareas con (3, hueco, 0xCB) en +0x5C…+0x64 de la
 * escena. team (r4) no se lee. Devuelve c. Las tres escrituras releen GameCfg+0x221C, como el asm. */
void* fn_80053584(void* cp, s32 team, s32 x) {
    u8* c = cp;
    u8* sw = DP(u8, lbl_802261D8.sceneWork);
    u32 f;

    (void)team;
    if (sw == NULL) return c;
    if (CS32(sw, 0x8) != 4) return c;
    if (x != 0) return c;
    f = CU32(c, 0x0);
    if (f & 0x01000000) return c;
    if (CS32(DP(u8, CU32(c, 0x34)), 0x94) >= 2) return c;
    if (!(CU16(c, 0x3C0) & 0x4000)) return c;
    if (!(CU32(c, 0x128) & 0x8000)) return c;
    if (CU32(c, 0x128) & 0x100000) return c;
    if (CU32(c, 0x140) & 0x01000000) return c;
    if (CU32(c, 0x12C) & 0x04000000) return c;
    if (f & 0x10) return c;
    if (CS32(c, 0x28C) < 0x2D00) return c;
    fn_8003F1EC(c, -0x2D00);
    CS32(DP(u8, lbl_802261D8.sceneWork), 0x5C) = 3;
    {
        s32 slot = CS32(c, 0x4);

        CS32(DP(u8, lbl_802261D8.sceneWork), 0x60) = slot;
    }
    CS32(DP(u8, lbl_802261D8.sceneWork), 0x64) = 0xCB;
    TskSendMsg(0x100);
    return c;
}

/* RKO (03/10/26 14:45) — T5.51: distancia (fabs y frsp, como el asm) de pc al personaje p del nodo e; si mejora la
 * mejor (fcmpo + ble: solo si best > d, con NaN no), la toma con el personaje del nodo releído tras las llamadas. */
static void chr_nearest(ChrNode* e, u8* p, gf32* pc, f32* best, u32* out) {
    gf32 v[3];                 /* sp+0x08 */
    f32 d;

    movement_set_chr(DP(void, CU32(p, 0x110)), (void*)v);
    d = PPC_FRSP(fabs((f64)PSVECDistance((void*)pc, (void*)v)));
    if (*best > d) {
        *best = d;
        *out = e->chr;
    }
}

/* RKO (03/10/26 14:45) — T5.51: elige el rival (lo guardan en +0x40) del personaje c del equipo team.
 * - Con la escena en los modos 1-4, el bit 0x4000 de +0x3C0, más de 2 personajes «con peso» (GameCfg+0x34), x == 0, c
 *   no acompañante y fn_8004F234(0) == 0: rota +0x9DC (índice del rival elegido a mano) entre los vivos de los otros
 *   equipos, con sonido 0x225/0x226 según su paridad si hay más de uno, y devuelve el de ese índice (vivo, sin 0x10 ni
 *   0x01000000), si lo hay.
 * - Acompañante con rival: ese rival.
 * - Rival que sirve (vivo, y sin 0x10 o con c bloqueado: 0x9000820E de +0x128 o 0x80 de +0x12C): se queda.
 * - Si no: el más cercano de los otros equipos entre los vivos sin 0x10 ni 0x01000000 (solo con c sin bloquear); si
 *   el rival actual vive y c está bloqueado, ese rival; si no hubo candidato, el más cercano entre los vivos no
 *   acompañantes (con 0x10 incluidos).
 * - Si nada encaja, el rival actual (+0x40). */
u32 fn_80053680(void* cp, s32 team, s32 x) {
    u8* c = cp;
    u8* sw = DP(u8, lbl_802261D8.sceneWork);
    f32 best = lbl_80278C8C.v;
    gf32 pc[3] = {{0}, {0}, {0}};   /* sp+0x14; sin modelo, el asm mide desde basura de su pila: aquí, 0 */
    u32 res = 0;
    u32 foe;
    s32 t, bad;
    ChrNode* e;

    if (sw != NULL && CS32(sw, 0x8) < 5 && CS32(sw, 0x8) >= 1 && (CU16(c, 0x3C0) & 0x4000) &&
        lbl_802261D8.unk34 > 2 && x == 0 && !(CU32(c, 0x0) & 0x01000000) && fn_8004F234(0) == 0) {
        s32 n = 0, k = 0;

        for (t = 0; t < 4; t++) {
            if (t != team) n += fn_8002B510(DP(ChrNode, lbl_802261C8[t].v));
        }
        CS32(c, 0x9DC) = CS32(c, 0x9DC) + 1;
        if (CS32(c, 0x9DC) >= n) CS32(c, 0x9DC) = 0;
        if (n > 1) {
            if (CS32(c, 0x9DC) % 2 != 0) {
                sound_queue_add(0x300, 0x225, 0x7F00, 0, 0);
            } else {
                sound_queue_add(0x300, 0x226, 0x7F00, 0, 0);
            }
        }
        for (t = 0; t < 4; t++) {
            if (t == team) continue;
            FOR_TEAM(t, e) {
                u32 f = CU32(DP(u8, e->chr), 0x0);

                if (!(f & 1) || (f & 0x10) || (f & 0x01000000)) continue;
                if (CS32(c, 0x9DC) == k) return e->chr;
                k++;
            }
        }
    }
    if ((CU32(c, 0x0) & 0x01000000) && CU32(c, 0x40) != 0) return CU32(c, 0x40);
    if (CU32(c, 0x110) != 0) movement_set_chr(DP(void, CU32(c, 0x110)), (void*)pc);
    foe = CU32(c, 0x40);
    bad = 0;
    if (foe != 0) {
        u32 f = CU32(DP(u8, foe), 0x0);

        if (!(f & 1)) {
            bad = 1;
        } else if ((f & 0x10) && !(CU32(c, 0x128) & 0x9000820Eu) && !(CU32(c, 0x12C) & 0x80)) {
            bad = 1;
        }
    }
    if (foe != 0 && bad != 1) goto done;
    if (!(CU32(c, 0x128) & 0x9000820Eu) && !(CU32(c, 0x12C) & 0x80)) {
        for (t = 0; t < 4; t++) {
            if (t == team) continue;
            FOR_TEAM(t, e) {
                u8* p = DP(u8, e->chr);
                u32 f;

                if (CU32(p, 0x110) == 0) continue;
                f = CU32(p, 0x0);
                if ((f & 0x10) || (f & 0x01000000) || !(f & 1)) continue;
                chr_nearest(e, p, pc, &best, &res);
            }
        }
    }
    foe = CU32(c, 0x40);
    if (foe != 0 && (CU32(DP(u8, foe), 0x0) & 1)) {
        if (CU32(c, 0x128) & 0x9000820Eu) return foe;
        if (CU32(c, 0x12C) & 0x80) return foe;
    }
    if (res == 0) {
        for (t = 0; t < 4; t++) {
            if (t == team) continue;
            FOR_TEAM(t, e) {
                u8* p = DP(u8, e->chr);
                u32 f;

                if (CU32(p, 0x110) == 0) continue;
                f = CU32(p, 0x0);
                if (!(f & 1) || (f & 0x01000000)) continue;
                chr_nearest(e, p, pc, &best, &res);
            }
        }
    }
done:
    if (res == 0) res = CU32(c, 0x40);
    return res;
}

/* RKO (04/10/26 08:55) — T5.53: recuentos sobre las 4 listas de equipo (lbl_802261C8: centinela → +0xC primer nodo) y
 * sobre GameCfg.chr[12]. «Activo» = bit 1 de +0x0 y sin el 0x01000000 (acompañante). Los llama la colocación de los
 * personajes al empezar el combate (fn_80051D94, code_8004cfac.c) y la cámara (fn_80029964). */
#define CU8(c, o) (*((u8*)(c) + (o)))

/* activos de la lista de equipo de c (+0x970) */
s32 fn_80052B74(u8* c) {
    s32 n = 0;
    ChrNode* e;

    for (e = DP(ChrNode, DP(ChrNode, CU32(c, 0x970))->next); e != NULL; e = DP(ChrNode, e->next)) {
        u32 f = CU32(DP(u8, e->chr), 0x0);

        if ((f & 1) && !(f & 0x01000000)) n++;
    }
    return n;
}

/* puesto de c en su lista de equipo: activos que tiene delante (todos los activos si no está) */
s32 fn_80052BB0(u8* c) {
    s32 n = 0;
    ChrNode* e;

    for (e = DP(ChrNode, DP(ChrNode, CU32(c, 0x970))->next); e != NULL; e = DP(ChrNode, e->next)) {
        u32 f;

        if (e->chr == GA_RAW(c)) return n;
        f = CU32(DP(u8, e->chr), 0x0);
        if ((f & 1) && !(f & 0x01000000)) n++;
    }
    return n;
}

/* lado de c: cuántas listas de equipo no vacías hay antes de la suya (con c NULL o fuera de las listas, cuántas no
 * vacías hay en total; fn_80051D94 lo usa así para saber el formato) */
s32 fn_80052C00(u8* c) {
    s32 r = 0, t;
    ChrNode* e;

    for (t = 0; t < 4; t++) {
        e = DP(ChrNode, DP(ChrNode, lbl_802261C8[t].v)->next);
        if (e == NULL) continue;
        for (; e != NULL; e = DP(ChrNode, e->next)) {
            if (e->chr == GA_RAW(c)) return r;
        }
        r++;
    }
    return r;
}

/* puesto de c entre los activos de GameCfg.chr[12]; -1 si no está o no es activo */
s32 fn_80052D9C(u8* c) {
    s32 n = 0, k;

    for (k = 0; k < 12; k++) {
        u32 p = lbl_802261D8.chr[k];
        u32 f;

        if (p == 0) continue;
        f = CU32(DP(u8, p), 0x0);
        if (!(f & 1) || (f & 0x01000000)) continue;
        if (p == GA_RAW(c)) return n;
        n++;
    }
    return -1;
}

/* personajes vivos (bit 1, acompañantes incluidos) de GameCfg.chr[12] */
s32 fn_80053158(void) {
    s32 n = 0, k;

    for (k = 0; k < 12; k++) {
        u32 p = lbl_802261D8.chr[k];

        if (p != 0 && (CU32(DP(u8, p), 0x0) & 1)) n++;
    }
    return n;
}

/* rival de c (+0x40) y su tarea (+0x3C = foe+0x38, o 0 sin rival). Escribe +0x40 antes de leer foe+0x38, como el asm */
void set_foe_chr_p(void* cp, void* foe) {
    u8* c = cp;

    CU32(c, 0x40) = GA_RAW(foe);
    if (foe == NULL) {
        CU32(c, 0x3C) = 0;
        return;
    }
    CU32(c, 0x3C) = CU32(foe, 0x38);
}

/* RKO (04/10/26 08:55) — T5.53: fn_80054104, fundidos de color del personaje (cada frame desde chr_upd.c).
 * - Color del modelo (+0x99C pasos pendientes): +0x994 cuenta hasta +0x998; +0x990 = mezcla byte a byte de +0x988 a
 *   +0x98C (fase +0x9A0 0 o -1) o al revés (fase 1), con t = fctiwz(cuenta·255 / duración) y (b - a)·t >> 8. Al
 *   llegar al final alterna la fase (salvo la -1) y, si no quedan pasos: con fase -1 aplica +0x984
 *   (fn_8009FD8C) y termina; si no, prepara la vuelta a +0x984 en 10 frames (fase -1) y termina sin aplicar.
 *   Si no, aplica +0x990 y sigue.
 * - Color del gemelo (modelo +0x124; +0x9D4 pasos, +0x9CC/+0x9D0, +0x9C0 → +0x9C4 en +0x9C8, fase +0x9D8): igual,
 *   aplicado con fn_8009FC68(gemelo, R, G, B, A / 255); sin pasos pendientes y con fase -1 quita el flag 0x00400000
 *   de +0x0; mientras dura, lo pone.
 * Los cálculos en simple como el asm: (f32) de enteros (fsubs del truco 2^52), fdivs y PPC_FCTIWZ. */
s32 fn_8009FC68(void* m, u8 r, u8 g, u8 b, f32 k);   /* code_8009a044.c */
void fn_8009FD8C(void* model, void* v);              /* code_8009a044.c: v = color RGBA (4 bytes) */
extern const gf32 lbl_80278C9C;                      /* 255.0 */

static s32 chr_fade_t(s32 n, s32 d) {
    f32 a = (f32)(s32)((u32)n * 0xFFu);
    f32 b = (f32)d;

    return PPC_FCTIWZ(a / b);
}

/* c[dst + i] = a + ((b - a)·t >> 8) para los 4 bytes, con a = c[from + i] y b = c[to + i] (mullw y srawi) */
static void chr_fade_mix(u8* c, u32 dst, u32 from, u32 to, s32 t) {
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 a = CU8(c, from + i);
        s32 b = CU8(c, to + i);

        CU8(c, dst + i) = (u8)(a + ((s32)((u32)(b - a) * (u32)t) >> 8));
    }
}

void fn_80054104(void* cp) {
    u8* c = cp;
    u32 m = CU32(c, 0x110);
    u32 m2;
    s32 t;
    gu32 col;   /* sp+0x08 / sp+0x0C: color que se pasa a fn_8009FD8C */

    if (CS32(c, 0x99C) != 0) {
        s32 ph;

        CS32(c, 0x994) = CS32(c, 0x994) + 1;
        ph = CS32(c, 0x9A0);
        t = chr_fade_t(CS32(c, 0x994), CS32(c, 0x998));
        if (ph == 0 || ph == -1) {
            chr_fade_mix(c, 0x990, 0x988, 0x98C, t);
        } else {
            chr_fade_mix(c, 0x990, 0x98C, 0x988, t);
        }
        if (CS32(c, 0x994) == CS32(c, 0x998)) {
            CS32(c, 0x99C) = CS32(c, 0x99C) - 1;
            if (CS32(c, 0x9A0) != -1) {
                CS32(c, 0x994) = 0;
                CS32(c, 0x9A0) = CS32(c, 0x9A0) + 1;
                CS32(c, 0x9A0) = CS32(c, 0x9A0) & 1;
            }
            if (CS32(c, 0x99C) == 0) {
                if (CS32(c, 0x9A0) == -1) {
                    col.v = CU32(c, 0x984);
                    fn_8009FD8C(DP(void, m), (void*)&col);
                } else {
                    CS32(c, 0x994) = 0;
                    CS32(c, 0x9A0) = -1;
                    CS32(c, 0x99C) = 1;
                    CS32(c, 0x998) = 10;
                    CU32(c, 0x988) = CU32(c, 0x990);
                    CU32(c, 0x98C) = CU32(c, 0x984);
                }
                return;
            }
        }
        col.v = CU32(c, 0x990);
        fn_8009FD8C(DP(void, m), (void*)&col);
    }
    m2 = CU32(DP(u8, m), 0x124);
    if (m2 == 0) return;
    if (CS32(c, 0x9D4) == 0) return;
    CS32(c, 0x9CC) = CS32(c, 0x9CC) + 1;
    {
        s32 ph = CS32(c, 0x9D8);

        t = chr_fade_t(CS32(c, 0x9CC), CS32(c, 0x9D0));
        if (ph == 0 || ph == -1) {
            chr_fade_mix(c, 0x9C8, 0x9C0, 0x9C4, t);
        } else {
            chr_fade_mix(c, 0x9C8, 0x9C4, 0x9C0, t);
        }
    }
    if (CS32(c, 0x9CC) == CS32(c, 0x9D0)) {
        CS32(c, 0x9D4) = CS32(c, 0x9D4) - 1;
        if (CS32(c, 0x9D8) != -1) {
            CS32(c, 0x9CC) = 0;
            CS32(c, 0x9D8) = CS32(c, 0x9D8) + 1;
            CS32(c, 0x9D8) = CS32(c, 0x9D8) & 1;
        }
        if (CS32(c, 0x9D4) == 0) {
            if (CS32(c, 0x9D8) == -1) {
                CU32(c, 0x0) &= ~0x00400000u;
            } else {
                CS32(c, 0x9CC) = 0;
                CS32(c, 0x9D8) = -1;
                CS32(c, 0x9D4) = 1;
                CS32(c, 0x9D0) = 10;
                CU32(c, 0x9C0) = CU32(c, 0x9C8);
                CU32(c, 0x9C4) = CU32(c, 0x984);
            }
            fn_8009FC68(DP(void, m2), CU8(c, 0x9C8), CU8(c, 0x9C9), CU8(c, 0x9CA),
                        (f32)CU8(c, 0x9CB) / lbl_80278C9C.v);
            return;
        }
    }
    fn_8009FC68(DP(void, m2), CU8(c, 0x9C8), CU8(c, 0x9C9), CU8(c, 0x9CA), (f32)CU8(c, 0x9CB) / lbl_80278C9C.v);
    CU32(c, 0x0) |= 0x00400000u;
}

/* RKO (04/10/26 08:55) — T5.53: con los personajes 6, 26, 28, 31, 35 y 36 (+0x1C; tabla de salto
 * jumptable_80209184) y sin 0x00108000 en +0x128: si su MotPlayer (+0x114) tiene el flag 0x200 o el 0x4, los quita
 * (cada uno releyendo +0x114, como el asm) y vuelve a interpretar la animación (animation_parse) */
s32 animation_parse(void* p);   /* model2.c (MotPlayer*) */

void animate_item_on_back_while_running(void* cp) {
    u8* c = cp;
    u8* mp;
    u32 f;

    switch (CS32(c, 0x1C)) {
    case 6:
    case 26:
    case 28:
    case 31:
    case 35:
    case 36:
        break;
    default:
        return;
    }
    if (CU32(c, 0x128) & 0x00108000u) return;
    mp = DP(u8, CU32(c, 0x114));
    f = CU32(mp, 0x0);
    if (!(f & 0x200) && !(f & 0x4)) return;
    CU32(mp, 0x0) = CU32(mp, 0x0) & ~0x200u;
    mp = DP(u8, CU32(c, 0x114));
    CU32(mp, 0x0) = CU32(mp, 0x0) & ~0x4u;
    animation_parse(DP(void, CU32(c, 0x114)));
}

/* RKO (12/10/26 22:05) — T5.63: fn_800530E0 y fn_8005312C, desde el asm (casos 0x15/0x41 y 0x14 del grupo de seq9.c).
 * Recorren la lista de equipo head (primer nodo en head+0xC, siguiente en +0xC, personaje en +0x0; el asm no comprueba el
 * personaje). fn_800530E0: +0x870 = v en los vivos (bit 0 de +0x0) sin el bit 0x400 de +0x130 ni el 4 de +0x150 y que
 * no sean c (cmplw de las direcciones). fn_8005312C: +0x868 = v en los vivos. */
void fn_800530E0(void* head, void* c, s32 v) {
    ChrNode* n;

    for (n = DP(ChrNode, ((ChrNode*)head)->next); n != NULL; n = DP(ChrNode, n->next)) {
        u8* p = DP(u8, n->chr);

        if (!(CU32(p, 0x0) & 1)) continue;
        if (CU32(p, 0x130) & 0x400) continue;
        if (CU32(p, 0x150) & 4) continue;
        if (GA_RAW(p) == GA_RAW(c)) continue; /* c no se desreferencia: comparación en crudo */
        CS32(p, 0x870) = v;
    }
}

void fn_8005312C(void* head, s32 v) {
    ChrNode* n;

    for (n = DP(ChrNode, ((ChrNode*)head)->next); n != NULL; n = DP(ChrNode, n->next)) {
        u8* p = DP(u8, n->chr);

        if (CU32(p, 0x0) & 1) CS32(p, 0x868) = v;
    }
}
/* RKO (15/10/26 21:55) — T5.66: fn_80052CF4, desde el asm: cuántos personajes de las 4 listas de equipo están vivos y
 * en juego (+0x0 bit 0 puesto, sin +0x130 bit 1 y sin +0x0 bit 0x01000000). La piden 0x0B de seq9.c (selección con
 * mando) y el reinicio de posiciones de code_8004cfac.c. */
s32 fn_80052CF4(void) {
    s32 n = 0, t;
    ChrNode* e;

    for (t = 0; t < 4; t++) {
        FOR_TEAM(t, e) {
            u8* c = DP(u8, e->chr);
            u32 f = CU32(c, 0x0);

            if ((f & 1) && !(CU32(c, 0x130) & 2) && !(f & 0x01000000)) n++;
        }
    }
    return n;
}

/* RKO (29/10/26 11:14) — T5.77 (P2): fn_80052A00(c, team) (0x20/24 por fn_800517CC: el puesto en el marcador de 2人で遊ぶ),
 * desde el asm de GNT4 (SCON4 no la parchea; cmpver: igual en las dos versiones). En el modo de combate 18 con el
 * capítulo +0x84 = 0x10, el personaje 8 es el 0 y el 7 el 1. Si no, cuenta los personajes de los 12 huecos de
 * GameCfg.chr (+0x2220) que van por delante de c: activos (bit 0 de +0x0), sin el 0x01000000 (acompañantes), distintos
 * de c y, con team != 0, del equipo team (+0x970), que tienen menos que c en +0x260 (o +0x27C si es -1; con signo)
 * o lo mismo y menos +0x4. */
s32 fn_80052A00(u8* c, u32 team);

s32 fn_80052A00(u8* c, u32 team) {
    u8* g = (u8*)&lbl_802261D8;
    s32 v;
    s32 n = 0;
    s32 k;

    if (CS32(g, 0x14) == 0x12 && CS32(g, 0x84) == 0x10) {
        if (CS32(c, 0x1C) == 8) return 0;
        if (CS32(c, 0x1C) == 7) return 1;
    }
    v = CS32(c, 0x260);
    if (v == -1) v = CS32(c, 0x27C);
    for (k = 0; k < 12; k++) {
        u8* o = DP(u8, CU32(g, 0x2220 + (u32)k * 4u));
        u32 f;
        s32 w;

        if (o == NULL) continue;
        f = CU32(o, 0x0);
        if (!(f & 1) || (f & 0x01000000) || o == c) continue;
        if (team != 0 && CU32(o, 0x970) != team) continue;
        w = CS32(o, 0x260);
        if (w == -1) w = CS32(o, 0x27C);
        if (v > w) n++;
        else if (v == w && CS32(c, 0x4) > CS32(o, 0x4)) n++;
    }
    return n;
}

/* RKO (29/10/26 11:24) — T5.77 (P2): fn_80053260, fn_800533A8 y fn_8005406C, desde el asm de GNT4 (SCON4 no los parchea; cmpver:
 * iguales en las dos versiones).
 *  - fn_80053260(c, n) (0x20/0A de seq9.c): el n-ésimo (desde 1; 0 = el primero) de los 12 huecos de GameCfg.chr
 *    activo (bit 0 de +0x0), distinto de c y cuyo +0x40 es c (sus acompañantes); NULL si no hay.
 *  - fn_800533A8(c, n) (code_8004cfac.c): con las 4 listas de equipo creadas, el n-ésimo hueco ocupado de otro equipo que
 *    c (fn_80053070); NULL si no hay o falta alguna lista. Como fn_80053484, sin mirar flags.
 *  - fn_8005406C(c, x): volcado de depuración (lbl_80200AB0 +0xC4, +0xE8 y +0x110) de +0x0…+0x2C y +0x854…+0x864. */
s32 fn_80053260(void* c, s32 n);
u32 fn_800533A8(u8* c, s32 n);
void fn_8005406C(void* c, s32 x);
void GLIB_DPrintf(char* fmt, ...);
extern char lbl_80200AB0[];

s32 fn_80053260(void* c, s32 n) {
    u32 a = GADDR(c);
    s32 cnt = 0;
    s32 k;

    for (k = 0; k < 12; k++) {
        u32 o = lbl_802261D8.chr[k];

        if (o == 0 || o == a) continue;
        if (!(CU32(DP(u8, o), 0x0) & 1)) continue;
        if (CU32(DP(u8, o), 0x40) != a) continue;
        if (n != 0 && ++cnt < n) continue;
        return (s32)lbl_802261D8.chr[k];
    }
    return 0;
}

u32 fn_800533A8(u8* c, s32 n) {
    s32 team, k, cnt = 0;

    if (lbl_802261C8[0].v == 0 || lbl_802261C8[1].v == 0 || lbl_802261C8[2].v == 0 || lbl_802261C8[3].v == 0) {
        return 0;
    }
    team = fn_80053070((s32)GADDR(c));
    for (k = 0; k < 12; k++) {
        if (lbl_802261D8.chr[k] == 0) continue;
        if (team == fn_80053070((s32)lbl_802261D8.chr[k])) continue;
        if (n != 0 && ++cnt < n) continue;
        return lbl_802261D8.chr[k];
    }
    return 0;
}

void fn_8005406C(void* c, s32 x) {
    (void)x;
    GLIB_DPrintf(lbl_80200AB0 + 0xC4, CU32(c, 0x0), CU32(c, 0x4), CU32(c, 0x8), CU32(c, 0xC), CU32(c, 0x10));
    GLIB_DPrintf(lbl_80200AB0 + 0xE8, CU32(c, 0x14), CU32(c, 0x1C), CU32(c, 0x20), CU32(c, 0x24), CU32(c, 0x2C));
    GLIB_DPrintf(lbl_80200AB0 + 0x110, CU32(c, 0x854), CU32(c, 0x858), CU32(c, 0x85C), CU32(c, 0x860),
                 CU32(c, 0x864));
}
#endif
