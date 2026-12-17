/* RKO (04/10/26 08:54) — T5.53: game/code_80033cd0.c (0x80033CD0-0x80037664, G4NJDA; trozo sin nombre en el hueco entre battle_init.c y seq_game.c, sin parches de SCON4; decomp propio desde el asm de GNT4): valores de menú y entrada de escenas (menu_values_init, seq_init_m_entry, unused_1-8 y vecinas, 38 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
void HSD_Rand();
void TskExecFunc();
void TskSendMsg();
void TskSetPrevMalloc();
void fn_8000B04C();
void fn_8000B064();
void fn_8000B07C();
void fn_8001B888();
void fn_8001B924();
void fn_80029B10();
void fn_8002B6D8();
void fn_8002D464();
void fn_8002D648();
void fn_8002D7A0();
void fn_8002D95C();
void fn_8002DB54();
void fn_8002E03C();
void fn_8004DB7C();
void fn_8004E8F4();
void fn_8004E9F0();
void fn_8004F234();
void fn_8004F460();
void fn_8005114C();
void fn_800593FC();
void fn_8005A9A4();
void fn_8005AC08();
void fn_800CE79C();
void fn_800CE7AC();
void fn_800E26B0();
void fn_800E2E1C();
void fn_800E3100();
void fn_80112F00();
extern u8 jumptable_802082EC[];
extern u8 jumptable_8020833C[];
extern u8 jumptable_80208398[];
extern u8 jumptable_802083FC[];
extern u8 jumptable_80208450[];
extern u8 jumptable_802084C4[];
extern u8 jumptable_8020852C[];
extern u8 jumptable_80208578[];
extern u8 lbl_801FE6C0[];
extern u8 lbl_801FE6D0[];
extern u8 lbl_801FE700[];
extern u8 lbl_802231E8[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80228500[];
extern u8 lbl_80277078[8];
extern u8 lbl_80277080[8];
extern const gf32 lbl_80278728;
extern const gf64 lbl_80278730;
void seq_init();
void sound_queue_add();
void stats_update_fastest_win_time();
void fn_80033CD0();
void fn_80033F80();
void fn_8003409C();
void fn_800342CC();
void fn_80034320();
void fn_800343F0();
void fn_800345E4();
void menu_values_init();
void fn_80034768();
void fn_80034808();
void unused_1();
void unused_2();
void unused_3();
void unused_4();
void unused_5();
void unused_6();
void unused_7();
void unused_8();
void fn_80034860();
void seq_init_m_entry();
void fn_800348E0();
void fn_800349D8();
void fn_80034CAC();
void fn_800354F0();
void fn_800355E8();
void fn_80035764();
void fn_80035964();
void fn_800359BC();
void fn_80035A44();
void fn_80035F14();
void fn_800360E8();
void fn_800360EC();
void fn_800367B4();
void fn_80037414();
void fn_8003741C();
void fn_80037494();
void fn_8003756C();
void fn_80037634();

asm void fn_80033CD0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    lis r5, lbl_802261D8@ha
    stw r0, 0x24(r1)
    addi r4, r4, lbl_8022342C@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    addi r3, r5, lbl_802261D8@l
    stw r29, 0x14(r1)
    mr r31, r3
    stw r28, 0x10(r1)
    lwz r0, 0x44(r4)
    cmpwi r0, 0xb
    bne lbl_80033D1C
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    bl fn_800342CC
lbl_80033D1C:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x4
    cmplwi r0, 0x18
    bgt lbl_80033E00
    lis r3, jumptable_80208398@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208398@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x2
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    li r0, 0x1
    stw r0, 0xa4(r31)
    b lbl_80033E00
    lwz r0, 0xa4(r31)
    cmpwi r0, 0x2
    ble lbl_80033E00
    li r0, 0x2
    stw r0, 0xa4(r31)
lbl_80033E00:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x4
    cmplwi r0, 0x16
    bgt lbl_80033E5C
    lis r3, jumptable_8020833C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020833C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x198(r3)
    cmpwi r0, 0x0
    bne lbl_80033E48
    li r0, 0x5
    stw r0, 0xac(r31)
    b lbl_80033E5C
lbl_80033E48:
    li r0, 0x3
    stw r0, 0xac(r31)
    b lbl_80033E5C
    li r0, 0x3
    stw r0, 0xac(r31)
lbl_80033E5C:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x8
    cmplwi r0, 0x13
    bgt lbl_80033EA0
    lis r3, jumptable_802082EC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802082EC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_802261D8@ha
    li r0, 0x64
    addi r3, r3, lbl_802261D8@l
    sth r0, 0x9b8(r3)
    sth r0, 0x6fc(r3)
    sth r0, 0x440(r3)
    sth r0, 0x184(r3)
lbl_80033EA0:
    li r0, 0x0
    mr r29, r31
    stw r0, 0x94(r31)
    li r28, 0x0
    stw r0, 0x80(r31)
    stw r0, 0x84(r31)
    stw r0, 0x98(r31)
    stw r0, 0x144(r31)
    stw r0, 0x148(r31)
    stw r0, 0xbc(r31)
    stw r0, 0xc0(r31)
    b lbl_80033EE4
lbl_80033ED0:
    addi r3, r29, 0x14c
    li r4, 0x0
    bl fn_8004E8F4
    addi r29, r29, 0x2bc
    addi r28, r28, 0x1
lbl_80033EE4:
    lwz r0, 0x9c(r31)
    cmpw r28, r0
    blt lbl_80033ED0
    li r0, 0x0
    li r3, 0x0
    stw r0, 0x2220(r31)
    stw r0, 0x2224(r31)
    stw r0, 0x2228(r31)
    stw r0, 0x222c(r31)
    stw r0, 0x2230(r31)
    stw r0, 0x2234(r31)
    stw r0, 0x2238(r31)
    stw r0, 0x223c(r31)
    stw r0, 0x2240(r31)
    stw r0, 0x2244(r31)
    stw r0, 0x2248(r31)
    stw r0, 0x224c(r31)
    bl fn_80033F80
    mr r3, r30
    bl fn_8005AC08
    li r3, 0x0
    bl fn_800593FC
    lwz r0, 0x50(r31)
    li r3, 0x0
    stw r3, 0x2250(r31)
    clrlwi r0, r0, 28
    stw r3, 0x2254(r31)
    stw r3, 0x2258(r31)
    stw r3, 0x225c(r31)
    stw r3, 0x2260(r31)
    stw r0, 0x50(r31)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80033F80() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    lis r4, lbl_802231E8@ha
    stw r0, 0x14(r1)
    addi r0, r5, lbl_802261D8@l
    stw r31, 0xc(r1)
    mr r31, r0
    stw r30, 0x8(r1)
    mr r30, r3
    addi r3, r4, lbl_802231E8@l
    bl fn_800345E4
    cmpwi r30, 0x1
    beq lbl_80033FC4
    lwz r0, 0x8(r31)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x8(r31)
lbl_80033FC4:
    li r3, 0x0
    li r0, 0x3
    mr r4, r31
    stw r3, 0xbc(r31)
    stw r3, 0xc0(r31)
    mtctr r0
lbl_80033FDC:
    stw r3, 0x1e0(r4)
    sth r3, 0x186(r4)
    sth r3, 0x188(r4)
    sth r3, 0x18a(r4)
    sth r3, 0x18e(r4)
    sth r3, 0x190(r4)
    sth r3, 0x192(r4)
    sth r3, 0x194(r4)
    sth r3, 0x196(r4)
    sth r3, 0x198(r4)
    stw r3, 0x49c(r4)
    sth r3, 0x442(r4)
    sth r3, 0x444(r4)
    sth r3, 0x446(r4)
    sth r3, 0x44a(r4)
    sth r3, 0x44c(r4)
    sth r3, 0x44e(r4)
    sth r3, 0x450(r4)
    sth r3, 0x452(r4)
    sth r3, 0x454(r4)
    stw r3, 0x758(r4)
    sth r3, 0x6fe(r4)
    sth r3, 0x700(r4)
    sth r3, 0x702(r4)
    sth r3, 0x706(r4)
    sth r3, 0x708(r4)
    sth r3, 0x70a(r4)
    sth r3, 0x70c(r4)
    sth r3, 0x70e(r4)
    sth r3, 0x710(r4)
    stw r3, 0xa14(r4)
    sth r3, 0x9ba(r4)
    sth r3, 0x9bc(r4)
    sth r3, 0x9be(r4)
    sth r3, 0x9c2(r4)
    sth r3, 0x9c4(r4)
    sth r3, 0x9c6(r4)
    sth r3, 0x9c8(r4)
    sth r3, 0x9ca(r4)
    sth r3, 0x9cc(r4)
    addi r4, r4, 0xaf0
    bdnz lbl_80033FDC
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003409C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    li r11, 0x0
    stw r0, 0x24(r1)
    li r5, 0x8
    li r10, -0x1
    li r9, 0x10
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_802261D8@l
    li r8, 0x4
    li r7, 0x1
    stw r30, 0x18(r1)
    li r6, 0x64
    lis r4, 0x80
    li r0, 0x6
    stw r29, 0x14(r1)
    mr r30, r31
    li r29, 0x0
    stw r28, 0x10(r1)
    mr r28, r3
    stw r11, 0x0(r31)
    stw r11, 0x8(r31)
    stw r11, 0xc(r31)
    stw r11, 0x10(r31)
    stw r11, 0x14(r31)
    stw r11, 0x18(r31)
    stw r11, 0x1c(r31)
    stw r11, 0x20(r31)
    stw r11, 0x24(r31)
    stw r11, 0x28(r31)
    stw r11, 0x2c(r31)
    stw r11, 0x34(r31)
    stw r11, 0x30(r31)
    stw r11, 0x3c(r31)
    stw r10, 0x40(r31)
    stw r9, 0x44(r31)
    stw r8, 0x48(r31)
    stw r11, 0x4c(r31)
    stw r7, 0x50(r31)
    stw r6, 0x54(r31)
    stw r11, 0x58(r31)
    stw r11, 0x60(r31)
    stw r11, 0x64(r31)
    stw r11, 0x68(r31)
    stw r11, 0x6c(r31)
    stw r11, 0x70(r31)
    stw r11, 0x74(r31)
    stw r11, 0x78(r31)
    stw r5, 0xe8(r31)
    stw r5, 0xec(r31)
    stw r5, 0xf0(r31)
    stw r5, 0xf4(r31)
    stw r5, 0xf8(r31)
    stw r4, 0x100(r31)
    stw r11, 0x104(r31)
    stw r11, 0x108(r31)
    stw r11, 0x10c(r31)
    stw r11, 0x110(r31)
    stw r5, 0x7c(r31)
    stw r11, 0x94(r31)
    stw r11, 0x80(r31)
    stw r11, 0x84(r31)
    stw r11, 0x98(r31)
    stw r0, 0x9c(r31)
    stw r11, 0x144(r31)
    stw r11, 0x148(r31)
    stw r11, 0xbc(r31)
    stw r11, 0xc0(r31)
lbl_800341B0:
    mr r4, r29
    mr r5, r28
    addi r3, r31, 0x14c
    bl fn_8004E9F0
    addi r29, r29, 0x1
    addi r31, r31, 0x2bc
    cmpwi r29, 0xc
    blt lbl_800341B0
    li r4, 0x0
    li r3, -0x1
    stw r4, 0x221c(r30)
    li r0, 0x2
    mr r6, r30
    stw r4, 0x2220(r30)
    stw r4, 0x2224(r30)
    stw r4, 0x2228(r30)
    stw r4, 0x222c(r30)
    stw r4, 0x2230(r30)
    stw r4, 0x2234(r30)
    stw r4, 0x2238(r30)
    stw r4, 0x223c(r30)
    stw r4, 0x2240(r30)
    stw r4, 0x2244(r30)
    stw r4, 0x2248(r30)
    stw r4, 0x224c(r30)
    stw r4, 0x2268(r30)
    stw r3, 0x226c(r30)
    mtctr r0
lbl_80034220:
    stw r3, 0x2270(r6)
    stw r3, 0x22a0(r6)
    stw r3, 0x22d0(r6)
    stw r3, 0x2274(r6)
    stw r3, 0x22a4(r6)
    stw r3, 0x22d4(r6)
    stw r3, 0x2278(r6)
    stw r3, 0x22a8(r6)
    stw r3, 0x22d8(r6)
    stw r3, 0x227c(r6)
    stw r3, 0x22ac(r6)
    stw r3, 0x22dc(r6)
    stw r3, 0x2280(r6)
    stw r3, 0x22b0(r6)
    stw r3, 0x22e0(r6)
    stw r3, 0x2284(r6)
    stw r3, 0x22b4(r6)
    stw r3, 0x22e4(r6)
    addi r6, r6, 0x18
    bdnz lbl_80034220
    li r0, 0x0
    stw r3, 0x2308(r30)
    stw r3, 0x2318(r30)
    stw r3, 0x230c(r30)
    stw r3, 0x231c(r30)
    stw r3, 0x2310(r30)
    stw r3, 0x2320(r30)
    stw r3, 0x2314(r30)
    stw r3, 0x2324(r30)
    stw r0, 0x2250(r30)
    stw r0, 0x2254(r30)
    stw r0, 0x2258(r30)
    stw r0, 0x225c(r30)
    stw r0, 0x2260(r30)
    stw r0, 0x2264(r30)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800342CC() {
    nofralloc
    lis r4, lbl_802261D8@ha
    lha r0, 0x34(r3)
    addi r4, r4, lbl_802261D8@l
    stw r0, 0x98(r4)
    lha r0, 0xc(r3)
    stw r0, 0x174(r4)
    lha r0, 0xe(r3)
    stw r0, 0x430(r4)
    lha r0, 0x10(r3)
    stw r0, 0x6ec(r4)
    lha r0, 0x12(r3)
    stw r0, 0x9a8(r4)
    lha r0, 0x46(r3)
    sth r0, 0x184(r4)
    lha r0, 0x48(r3)
    sth r0, 0x440(r4)
    lha r0, 0x4a(r3)
    sth r0, 0x6fc(r4)
    lha r0, 0x4c(r3)
    sth r0, 0x9b8(r4)
    blr
}

asm void fn_80034320() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_802261D8@l
    stw r31, 0xc(r1)
    mr r31, r3
    lha r0, 0x196(r3)
    stw r0, 0xac(r4)
    lha r0, 0x192(r3)
    stw r0, 0xa4(r4)
    lha r0, 0x194(r3)
    stw r0, 0xa8(r4)
    lha r0, 0x19a(r3)
    stw r0, 0xb0(r4)
    lha r0, 0x19c(r3)
    stw r0, 0xb4(r4)
    lha r0, 0x19e(r3)
    stw r0, 0xb8(r4)
    lha r0, 0x1a0(r3)
    stw r0, 0x174(r4)
    lha r0, 0x1a2(r3)
    stw r0, 0x430(r4)
    lha r0, 0x1a4(r3)
    stw r0, 0x6ec(r4)
    lha r0, 0x1a6(r3)
    stw r0, 0x9a8(r4)
    bl fn_800345E4
    li r3, 0x24
    bl fn_800CE79C
    lha r0, 0x19a(r31)
    cmpwi r0, 0x2
    beq lbl_800343D4
    bge lbl_800343DC
    cmpwi r0, 0x0
    beq lbl_800343BC
    bge lbl_800343C8
    b lbl_800343DC
    b lbl_800343DC
lbl_800343BC:
    li r3, 0x24
    bl fn_800CE7AC
    b lbl_800343DC
lbl_800343C8:
    li r3, 0x20
    bl fn_800CE7AC
    b lbl_800343DC
lbl_800343D4:
    li r3, 0x4
    bl fn_800CE7AC
lbl_800343DC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800343F0() {
    nofralloc
    stwu r1, -0x20(r1)
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    li r5, 0x0
    lwz r0, 0x3fc(r4)
    addi r7, r1, 0x8
    stw r5, 0x14(r1)
    slwi r8, r0, 2
    lwz r0, 0x6b8(r4)
    stw r5, 0x10(r1)
    slwi r6, r0, 2
    lwz r3, 0x974(r4)
    lwz r0, 0xc30(r4)
    stw r5, 0xc(r1)
    slwi r4, r0, 2
    stw r5, 0x8(r1)
    slwi r5, r3, 2
    lwzx r3, r7, r8
    addi r0, r3, 0x1
    stwx r0, r7, r8
    lwzx r3, r7, r6
    addi r0, r3, 0x1
    stwx r0, r7, r6
    lwzx r3, r7, r5
    addi r0, r3, 0x1
    stwx r0, r7, r5
    lwzx r3, r7, r4
    addi r0, r3, 0x1
    stwx r0, r7, r4
    lwz r0, 0x8(r1)
    lwz r3, 0xc(r1)
    cmpw r0, r3
    bge lbl_80034478
    stw r3, 0x8(r1)
lbl_80034478:
    lwz r0, 0x8(r1)
    lwz r3, 0x10(r1)
    cmpw r0, r3
    bge lbl_8003448C
    stw r3, 0x8(r1)
lbl_8003448C:
    lwz r0, 0x8(r1)
    lwz r3, 0x14(r1)
    cmpw r0, r3
    bge lbl_800344A0
    stw r3, 0x8(r1)
lbl_800344A0:
    lis r3, lbl_802261D8@ha
    li r0, 0x4
    addi r4, r3, lbl_802261D8@l
    lwz r8, 0x8(r1)
    mr r7, r4
    li r9, 0x0
    mtctr r0
lbl_800344BC:
    li r0, 0x0
    addi r6, r7, 0x3fc
    cmpw r0, r9
    li r10, 0x0
    beq lbl_800344E4
    lwz r3, 0x0(r6)
    lwz r0, 0x3fc(r4)
    cmpw r3, r0
    bne lbl_800344E4
    li r10, 0x1
lbl_800344E4:
    li r0, 0x1
    addi r5, r4, 0x2bc
    cmpw r0, r9
    beq lbl_80034508
    lwz r3, 0x0(r6)
    lwz r0, 0x3fc(r5)
    cmpw r3, r0
    bne lbl_80034508
    addi r10, r10, 0x1
lbl_80034508:
    li r0, 0x2
    addi r5, r5, 0x2bc
    cmpw r0, r9
    beq lbl_8003452C
    lwz r3, 0x0(r6)
    lwz r0, 0x3fc(r5)
    cmpw r3, r0
    bne lbl_8003452C
    addi r10, r10, 0x1
lbl_8003452C:
    li r0, 0x3
    addi r5, r5, 0x2bc
    cmpw r0, r9
    beq lbl_80034550
    lwz r3, 0x0(r6)
    lwz r0, 0x3fc(r5)
    cmpw r3, r0
    bne lbl_80034550
    addi r10, r10, 0x1
lbl_80034550:
    cmpwi r8, 0x2
    beq lbl_80034594
    bge lbl_80034568
    cmpwi r8, 0x1
    bge lbl_80034574
    b lbl_800345D0
lbl_80034568:
    cmpwi r8, 0x4
    bge lbl_800345D0
    b lbl_800345B4
lbl_80034574:
    cmpwi r10, 0x0
    bne lbl_80034588
    li r0, 0x64
    sth r0, 0x184(r7)
    b lbl_800345D0
lbl_80034588:
    li r0, 0x64
    sth r0, 0x184(r7)
    b lbl_800345D0
lbl_80034594:
    cmpwi r10, 0x0
    bne lbl_800345A8
    li r0, 0x96
    sth r0, 0x184(r7)
    b lbl_800345D0
lbl_800345A8:
    li r0, 0x55
    sth r0, 0x184(r7)
    b lbl_800345D0
lbl_800345B4:
    cmpwi r10, 0x0
    bne lbl_800345C8
    li r0, 0xc8
    sth r0, 0x184(r7)
    b lbl_800345D0
lbl_800345C8:
    li r0, 0x46
    sth r0, 0x184(r7)
lbl_800345D0:
    addi r7, r7, 0x2bc
    addi r9, r9, 0x1
    bdnz lbl_800344BC
    addi r1, r1, 0x20
    blr
}

asm void fn_800345E4() {
    nofralloc
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x14(r4)
    subi r0, r4, 0x8
    cmplwi r0, 0x14
    bgt lbl_80034670
    lis r4, jumptable_802083FC@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_802083FC@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r5, 0x64
    b lbl_800346B8
    li r5, 0x64
    b lbl_800346B8
    lha r0, 0x190(r3)
    cmpwi r0, 0x2
    beq lbl_80034660
    bge lbl_80034644
    cmpwi r0, 0x0
    beq lbl_80034650
    bge lbl_80034658
    b lbl_800346B8
lbl_80034644:
    cmpwi r0, 0x4
    bge lbl_800346B8
    b lbl_80034668
lbl_80034650:
    li r5, 0x64
    b lbl_800346B8
lbl_80034658:
    li r5, 0x64
    b lbl_800346B8
lbl_80034660:
    li r5, 0x64
    b lbl_800346B8
lbl_80034668:
    li r5, 0x64
    b lbl_800346B8
lbl_80034670:
    lha r0, 0x190(r3)
    cmpwi r0, 0x2
    beq lbl_800346AC
    bge lbl_80034690
    cmpwi r0, 0x0
    beq lbl_8003469C
    bge lbl_800346A4
    b lbl_800346B8
lbl_80034690:
    cmpwi r0, 0x4
    bge lbl_800346B8
    b lbl_800346B4
lbl_8003469C:
    li r5, 0x7d
    b lbl_800346B8
lbl_800346A4:
    li r5, 0x64
    b lbl_800346B8
lbl_800346AC:
    li r5, 0x4b
    b lbl_800346B8
lbl_800346B4:
    li r5, 0x32
lbl_800346B8:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    stw r5, 0x54(r3)
    sth r5, 0x184(r3)
    sth r5, 0x440(r3)
    sth r5, 0x6fc(r3)
    sth r5, 0x9b8(r3)
    blr
}

asm void menu_values_init() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x1
    stw r0, 0x14(r1)
    beq lbl_8003472C
    bge lbl_800346FC
    cmpwi r3, 0x0
    bge lbl_80034708
    b lbl_80034758
lbl_800346FC:
    cmpwi r3, 0x3
    bge lbl_80034758
    b lbl_80034740
lbl_80034708:
    lis r4, fn_8002D464@ha
    li r3, 0x2
    addi r4, r4, fn_8002D464@l
    li r5, 0x8
    bl TskSetPrevMalloc
    li r0, 0x0
    stw r0, 0x0(r3)
    bl TskExecFunc
    b lbl_80034758
lbl_8003472C:
    lis r3, lbl_802261D8@ha
    li r0, 0x0
    addi r3, r3, lbl_802261D8@l
    stw r0, 0x14(r3)
    b lbl_80034758
lbl_80034740:
    li r3, 0x0
    bl fn_8002D648
    lis r3, lbl_802261D8@ha
    li r0, 0x0
    addi r3, r3, lbl_802261D8@l
    stw r0, 0x14(r3)
lbl_80034758:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80034768() {
    nofralloc
    lis r3, lbl_80228500@ha
    li r4, 0x0
    addi r5, r3, lbl_80228500@l
    li r3, -0x1
    li r0, 0x20
    stw r4, 0x0(r5)
    mr r6, r5
    li r7, 0x0
    stw r4, 0x4(r5)
    stw r3, 0x8(r5)
    stw r4, 0xc(r5)
    stw r3, 0x10(r5)
    stw r3, 0x14(r5)
    stw r4, 0x18(r5)
    stw r4, 0x1c(r5)
    mtctr r0
lbl_800347A8:
    addi r3, r7, 0x420
    stw r4, 0x20(r6)
    add r3, r5, r3
    addi r7, r7, 0x8
    stb r4, 0x0(r3)
    stw r4, 0x24(r6)
    stb r4, 0x1(r3)
    stw r4, 0x28(r6)
    stb r4, 0x2(r3)
    stw r4, 0x2c(r6)
    stb r4, 0x3(r3)
    stw r4, 0x30(r6)
    stb r4, 0x4(r3)
    stw r4, 0x34(r6)
    stb r4, 0x5(r3)
    stw r4, 0x38(r6)
    stb r4, 0x6(r3)
    stw r4, 0x3c(r6)
    addi r6, r6, 0x20
    stb r4, 0x7(r3)
    bdnz lbl_800347A8
    stw r4, 0x520(r5)
    stw r4, 0x524(r5)
    blr
}

asm void fn_80034808() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r8, r4
    mr r7, r6
    stw r0, 0x14(r1)
    mr r0, r5
    li r4, 0x0
    mr r5, r8
    mr r6, r0
    bl fn_80112F00
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void unused_1() {
    nofralloc
    blr
}

asm void unused_2() {
    nofralloc
    blr
}

asm void unused_3() {
    nofralloc
    blr
}

asm void unused_4() {
    nofralloc
    blr
}

asm void unused_5() {
    nofralloc
    blr
}

asm void unused_6() {
    nofralloc
    blr
}

asm void unused_7() {
    nofralloc
    blr
}

asm void unused_8() {
    nofralloc
    blr
}

asm void fn_80034860() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r5, 0x1
    stw r0, 0x14(r1)
    addi r4, r3, lbl_8022342C@l
    li r0, 0x3e9
    li r3, 0x800
    stw r5, lbl_80277078(r13)
    stw r0, 0x58(r4)
    bl TskSendMsg
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void seq_init_m_entry() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_801FE6C0@ha
    li r5, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    addi r3, r4, lbl_801FE6C0@l
    li r4, 0x5
    bl seq_init
    stw r31, lbl_80277080(r13)
    li r3, 0x0
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800348E0() {
    nofralloc
    lis r4, lbl_802261C8@ha
    li r8, 0x0
    addi r6, r4, lbl_802261C8@l
    li r0, 0x0
    lwz r4, 0x0(r6)
    li r5, 0x1
    lwz r7, 0xc(r4)
    cmplwi r7, 0x0
    beq lbl_80034928
    lwz r4, 0x10(r3)
    slw r0, r5, r0
    and. r0, r4, r0
    beq lbl_80034928
    lwz r4, 0x0(r7)
    lwz r0, 0x28(r4)
    cmpw r8, r0
    bge lbl_80034928
    mr r8, r0
lbl_80034928:
    lwzu r4, 0x4(r6)
    li r0, 0x1
    lwz r7, 0xc(r4)
    cmplwi r7, 0x0
    beq lbl_80034960
    lwz r4, 0x10(r3)
    slw r0, r5, r0
    and. r0, r4, r0
    beq lbl_80034960
    lwz r4, 0x0(r7)
    lwz r0, 0x28(r4)
    cmpw r8, r0
    bge lbl_80034960
    mr r8, r0
lbl_80034960:
    lwzu r4, 0x4(r6)
    li r0, 0x2
    lwz r7, 0xc(r4)
    cmplwi r7, 0x0
    beq lbl_80034998
    lwz r4, 0x10(r3)
    slw r0, r5, r0
    and. r0, r4, r0
    beq lbl_80034998
    lwz r4, 0x0(r7)
    lwz r0, 0x28(r4)
    cmpw r8, r0
    bge lbl_80034998
    mr r8, r0
lbl_80034998:
    lwz r4, 0x4(r6)
    li r0, 0x3
    lwz r7, 0xc(r4)
    cmplwi r7, 0x0
    beq lbl_800349D0
    lwz r4, 0x10(r3)
    slw r0, r5, r0
    and. r0, r4, r0
    beq lbl_800349D0
    lwz r4, 0x0(r7)
    lwz r0, 0x28(r4)
    cmpw r8, r0
    bge lbl_800349D0
    mr r8, r0
lbl_800349D0:
    mr r3, r8
    blr
}

asm void fn_800349D8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    addi r31, r5, lbl_802261D8@l
    mr r27, r3
    mr r28, r4
    addi r26, r31, 0x14c
    addi r30, r31, 0x408
    li r29, 0x0
    lwz r0, 0x14(r31)
    cmplwi r0, 0x19
    bgt lbl_80034A88
    lis r3, jumptable_802084C4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802084C4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_80034C98
    bl fn_8002DB54
    cmpwi r3, 0x0
    beq lbl_80034A88
    li r3, 0x0
    b lbl_80034C98
    mr r3, r26
    li r4, 0x0
    bl fn_8004DB7C
    li r3, 0x1
    b lbl_80034C98
    cmpwi r28, 0x0
    bne lbl_80034A68
    li r3, 0x0
    b lbl_80034C98
lbl_80034A68:
    mr r3, r26
    li r4, 0x0
    bl fn_8004DB7C
    mr r3, r30
    li r4, 0x0
    bl fn_8004DB7C
    li r3, 0x1
    b lbl_80034C98
lbl_80034A88:
    li r3, 0x0
    bl fn_8002D95C
    lwz r3, 0x0(r27)
    rlwinm. r0, r3, 0, 14, 14
    bne lbl_80034B60
    cmpwi r28, 0x1
    beq lbl_80034B00
    bge lbl_80034AB4
    cmpwi r28, 0x0
    bge lbl_80034AC0
    b lbl_80034B60
lbl_80034AB4:
    cmpwi r28, 0x4
    bge lbl_80034B60
    b lbl_80034B5C
lbl_80034AC0:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80034B60
    lwz r0, 0x14(r31)
    cmplwi r0, 0x1c
    bgt lbl_80034AEC
    lis r3, jumptable_80208450@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208450@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
lbl_80034AEC:
    mr r3, r30
    li r4, 0x0
    bl fn_8004DB7C
    li r29, 0x1
    b lbl_80034B60
lbl_80034B00:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80034B60
    lwz r0, 0x14(r31)
    cmpwi r0, 0x12
    beq lbl_80034B54
    bge lbl_80034B38
    cmpwi r0, 0x9
    beq lbl_80034B54
    bge lbl_80034B48
    cmpwi r0, 0x5
    bge lbl_80034B48
    cmpwi r0, 0x2
    bge lbl_80034B54
    b lbl_80034B48
lbl_80034B38:
    cmpwi r0, 0x1d
    bge lbl_80034B48
    cmpwi r0, 0x1b
    bge lbl_80034B54
lbl_80034B48:
    mr r3, r26
    li r4, 0x0
    bl fn_8004DB7C
lbl_80034B54:
    li r29, 0x1
    b lbl_80034B60
lbl_80034B5C:
    li r29, 0x1
lbl_80034B60:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x16
    beq lbl_80034B7C
    bge lbl_80034C6C
    cmpwi r0, 0x12
    beq lbl_80034B84
    b lbl_80034C6C
lbl_80034B7C:
    li r3, 0x1
    b lbl_80034C98
lbl_80034B84:
    lis r3, lbl_802261D8@ha
    cmpwi r28, 0x0
    addi r28, r3, lbl_802261D8@l
    lwz r0, 0x8(r28)
    ori r0, r0, 0x2
    stw r0, 0x8(r28)
    bne lbl_80034C6C
    lwz r4, 0x84(r28)
    cmpwi r4, 0x18
    bgt lbl_80034C1C
    cmpwi r4, 0x0
    ble lbl_80034C1C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_80034BF8
    bge lbl_80034BD8
    cmpwi r0, 0x0
    bge lbl_80034BE4
    b lbl_80034C1C
lbl_80034BD8:
    cmpwi r0, 0x3
    bge lbl_80034C1C
    b lbl_80034C0C
lbl_80034BE4:
    subi r0, r4, 0x1
    li r3, 0x1
    slw r3, r3, r0
    bl fn_8000B07C
    b lbl_80034C1C
lbl_80034BF8:
    subi r0, r4, 0x1
    li r3, 0x1
    slw r3, r3, r0
    bl fn_8000B064
    b lbl_80034C1C
lbl_80034C0C:
    subi r0, r4, 0x1
    li r3, 0x1
    slw r3, r3, r0
    bl fn_8000B04C
lbl_80034C1C:
    lwz r0, 0x8(r28)
    clrlwi. r0, r0, 31
    bne lbl_80034C6C
    lwz r0, 0x84(r28)
    cmpwi r0, 0x7
    beq lbl_80034C4C
    cmpwi r0, 0xb
    beq lbl_80034C4C
    cmpwi r0, 0x11
    beq lbl_80034C4C
    cmpwi r0, 0x18
    bne lbl_80034C60
lbl_80034C4C:
    lis r3, lbl_802231E8@ha
    li r0, 0x0
    addi r3, r3, lbl_802231E8@l
    stw r0, 0x28(r3)
    b lbl_80034C6C
lbl_80034C60:
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    stw r0, 0x28(r3)
lbl_80034C6C:
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 15, 16
    beq lbl_80034C80
    mr r3, r29
    b lbl_80034C98
lbl_80034C80:
    lwz r4, 0x14(r31)
    subi r3, r4, 0x3
    subfic r0, r4, 0x3
    nor r0, r3, r0
    srawi r0, r0, 31
    and r3, r29, r0
lbl_80034C98:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80034CAC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x10(r3)
    clrlwi. r0, r0, 31
    beq lbl_80034D04
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r31, 0xc(r3)
    b lbl_80034CF8
lbl_80034CE4:
    lwz r4, 0x0(r31)
    mr r3, r30
    li r5, 0x0
    bl fn_80035F14
    lwz r31, 0xc(r31)
lbl_80034CF8:
    cmplwi r31, 0x0
    bne lbl_80034CE4
    b lbl_80034D34
lbl_80034D04:
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r31, 0xc(r3)
    b lbl_80034D2C
lbl_80034D18:
    lwz r4, 0x0(r31)
    mr r3, r30
    li r5, 0x1
    bl fn_80035F14
    lwz r31, 0xc(r31)
lbl_80034D2C:
    cmplwi r31, 0x0
    bne lbl_80034D18
lbl_80034D34:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80034D74
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r31, 0xc(r3)
    b lbl_80034D68
lbl_80034D54:
    lwz r4, 0x0(r31)
    mr r3, r30
    li r5, 0x0
    bl fn_80035F14
    lwz r31, 0xc(r31)
lbl_80034D68:
    cmplwi r31, 0x0
    bne lbl_80034D54
    b lbl_80034DA4
lbl_80034D74:
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r31, 0xc(r3)
    b lbl_80034D9C
lbl_80034D88:
    lwz r4, 0x0(r31)
    mr r3, r30
    li r5, 0x1
    bl fn_80035F14
    lwz r31, 0xc(r31)
lbl_80034D9C:
    cmplwi r31, 0x0
    bne lbl_80034D88
lbl_80034DA4:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80034DE4
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x8(r3)
    lwz r31, 0xc(r3)
    b lbl_80034DD8
lbl_80034DC4:
    lwz r4, 0x0(r31)
    mr r3, r30
    li r5, 0x0
    bl fn_80035F14
    lwz r31, 0xc(r31)
lbl_80034DD8:
    cmplwi r31, 0x0
    bne lbl_80034DC4
    b lbl_80034E14
lbl_80034DE4:
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x8(r3)
    lwz r31, 0xc(r3)
    b lbl_80034E0C
lbl_80034DF8:
    lwz r4, 0x0(r31)
    mr r3, r30
    li r5, 0x1
    bl fn_80035F14
    lwz r31, 0xc(r31)
lbl_80034E0C:
    cmplwi r31, 0x0
    bne lbl_80034DF8
lbl_80034E14:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80034E54
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0xc(r3)
    lwz r31, 0xc(r3)
    b lbl_80034E48
lbl_80034E34:
    lwz r4, 0x0(r31)
    mr r3, r30
    li r5, 0x0
    bl fn_80035F14
    lwz r31, 0xc(r31)
lbl_80034E48:
    cmplwi r31, 0x0
    bne lbl_80034E34
    b lbl_80034E84
lbl_80034E54:
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0xc(r3)
    lwz r31, 0xc(r3)
    b lbl_80034E7C
lbl_80034E68:
    lwz r4, 0x0(r31)
    mr r3, r30
    li r5, 0x1
    bl fn_80035F14
    lwz r31, 0xc(r31)
lbl_80034E7C:
    cmplwi r31, 0x0
    bne lbl_80034E68
lbl_80034E84:
    lis r3, lbl_802261C8@ha
    lwz r0, 0x0(r30)
    addi r4, r3, lbl_802261C8@l
    li r7, 0x0
    lwz r6, 0x0(r4)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    extrwi r0, r0, 1, 14
    lwz r6, 0xc(r6)
    mr r5, r7
    lwz r9, 0xa4(r3)
    xori r31, r0, 0x1
    cmplwi r6, 0x0
    li r10, 0x0
    beq lbl_80034ED8
    lwz r6, 0x0(r6)
    lwz r0, 0x28(r6)
    cmpw r0, r9
    mr r5, r0
    blt lbl_80034ED8
    li r10, 0x1
lbl_80034ED8:
    addi r8, r4, 0x4
    mr r4, r7
    lwz r6, 0x0(r8)
    lwz r6, 0xc(r6)
    cmplwi r6, 0x0
    beq lbl_80034F08
    lwz r6, 0x0(r6)
    lwz r0, 0x28(r6)
    cmpw r0, r9
    mr r4, r0
    blt lbl_80034F08
    li r10, 0x1
lbl_80034F08:
    lwzu r6, 0x4(r8)
    mr r3, r7
    lwz r6, 0xc(r6)
    cmplwi r6, 0x0
    beq lbl_80034F34
    lwz r6, 0x0(r6)
    lwz r0, 0x28(r6)
    cmpw r0, r9
    mr r3, r0
    blt lbl_80034F34
    li r10, 0x1
lbl_80034F34:
    lwz r6, 0x4(r8)
    mr r0, r7
    lwz r6, 0xc(r6)
    cmplwi r6, 0x0
    beq lbl_80034F5C
    lwz r6, 0x0(r6)
    lwz r0, 0x28(r6)
    cmpw r0, r9
    blt lbl_80034F5C
    li r10, 0x1
lbl_80034F5C:
    cmpwi r10, 0x0
    beq lbl_800354CC
    cmpw r5, r4
    mr r9, r5
    li r11, 0x0
    bge lbl_80034F7C
    mr r9, r4
    li r11, 0x1
lbl_80034F7C:
    cmpw r9, r3
    bge lbl_80034F8C
    mr r9, r3
    li r11, 0x2
lbl_80034F8C:
    cmpw r9, r0
    bge lbl_80034F9C
    mr r9, r0
    li r11, 0x3
lbl_80034F9C:
    li r8, 0x0
    cmpw r9, r5
    stw r8, 0x10(r30)
    li r10, 0x0
    li r6, 0x1
    bne lbl_80034FC8
    lwz r7, 0x10(r30)
    slw r5, r6, r8
    li r10, 0x1
    or r5, r7, r5
    stw r5, 0x10(r30)
lbl_80034FC8:
    cmpw r9, r4
    li r4, 0x1
    bne lbl_80034FE8
    lwz r7, 0x10(r30)
    slw r5, r6, r4
    addi r10, r10, 0x1
    or r5, r7, r5
    stw r5, 0x10(r30)
lbl_80034FE8:
    cmpw r9, r3
    li r4, 0x2
    bne lbl_80035008
    lwz r7, 0x10(r30)
    slw r5, r6, r4
    addi r10, r10, 0x1
    or r5, r7, r5
    stw r5, 0x10(r30)
lbl_80035008:
    cmpw r9, r0
    li r4, 0x3
    bne lbl_80035028
    lwz r7, 0x10(r30)
    slw r5, r6, r4
    addi r10, r10, 0x1
    or r5, r7, r5
    stw r5, 0x10(r30)
lbl_80035028:
    cmpwi r10, 0x1
    ble lbl_80035154
    lwz r0, 0x20(r30)
    cmpwi r0, 0x0
    bge lbl_80035148
    lwz r0, 0x0(r30)
    oris r0, r0, 0x2000
    stw r0, 0x0(r30)
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8003506C
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    lwz r4, 0x0(r4)
    bl fn_800354F0
    b lbl_80035084
lbl_8003506C:
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x0(r4)
    bl fn_800355E8
lbl_80035084:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800350A8
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    lwz r4, 0x4(r4)
    bl fn_800354F0
    b lbl_800350C0
lbl_800350A8:
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x4(r4)
    bl fn_800355E8
lbl_800350C0:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800350E4
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    lwz r4, 0x8(r4)
    bl fn_800354F0
    b lbl_800350FC
lbl_800350E4:
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x8(r4)
    bl fn_800355E8
lbl_800350FC:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80035120
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    lwz r4, 0xc(r4)
    bl fn_800354F0
    b lbl_80035138
lbl_80035120:
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0xc(r4)
    bl fn_800355E8
lbl_80035138:
    li r0, 0x9
    li r3, 0x1
    stw r0, 0x8(r30)
    b lbl_800354D8
lbl_80035148:
    li r0, -0x1
    stw r0, 0x20(r30)
    b lbl_800354CC
lbl_80035154:
    cmpwi r11, 0x2
    beq lbl_80035374
    bge lbl_80035170
    cmpwi r11, 0x0
    beq lbl_8003517C
    bge lbl_80035278
    b lbl_800354CC
lbl_80035170:
    cmpwi r11, 0x4
    bge lbl_800354CC
    b lbl_80035420
lbl_8003517C:
    lwz r0, 0x0(r30)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    ori r0, r0, 0x4000
    stw r0, 0x0(r30)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x17
    bge lbl_800351A8
    cmpwi r0, 0x3
    beq lbl_800351B0
    b lbl_800351D8
lbl_800351A8:
    cmpwi r0, 0x1a
    bge lbl_800351D8
lbl_800351B0:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80035268
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x0(r4)
    bl fn_80035764
    b lbl_80035268
lbl_800351D8:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800351FC
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x0(r4)
    bl fn_80035764
lbl_800351FC:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80035220
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x4(r4)
    bl fn_800355E8
lbl_80035220:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80035244
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x8(r4)
    bl fn_800355E8
lbl_80035244:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80035268
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0xc(r4)
    bl fn_800355E8
lbl_80035268:
    li r0, 0x9
    li r3, 0x1
    stw r0, 0x8(r30)
    b lbl_800354D8
lbl_80035278:
    lwz r0, 0x0(r30)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    ori r0, r0, 0x4000
    stw r0, 0x0(r30)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x17
    bge lbl_800352A4
    cmpwi r0, 0x3
    beq lbl_800352AC
    b lbl_800352D4
lbl_800352A4:
    cmpwi r0, 0x1a
    bge lbl_800352D4
lbl_800352AC:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80035364
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x0(r4)
    bl fn_800355E8
    b lbl_80035364
lbl_800352D4:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800352F8
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x4(r4)
    bl fn_80035764
lbl_800352F8:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8003531C
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x0(r4)
    bl fn_800355E8
lbl_8003531C:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80035340
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x8(r4)
    bl fn_800355E8
lbl_80035340:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80035364
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0xc(r4)
    bl fn_800355E8
lbl_80035364:
    li r0, 0x9
    li r3, 0x1
    stw r0, 0x8(r30)
    b lbl_800354D8
lbl_80035374:
    lwz r0, 0x0(r30)
    ori r0, r0, 0x4000
    stw r0, 0x0(r30)
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800353A4
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x8(r4)
    bl fn_80035764
lbl_800353A4:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800353C8
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x0(r4)
    bl fn_800355E8
lbl_800353C8:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800353EC
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x4(r4)
    bl fn_800355E8
lbl_800353EC:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80035410
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0xc(r4)
    bl fn_800355E8
lbl_80035410:
    li r0, 0x9
    li r3, 0x1
    stw r0, 0x8(r30)
    b lbl_800354D8
lbl_80035420:
    lwz r0, 0x0(r30)
    ori r0, r0, 0x4000
    stw r0, 0x0(r30)
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80035450
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0xc(r4)
    bl fn_80035764
lbl_80035450:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80035474
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x0(r4)
    bl fn_800355E8
lbl_80035474:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80035498
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x4(r4)
    bl fn_800355E8
lbl_80035498:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800354BC
    lis r4, lbl_802261C8@ha
    mr r3, r30
    addi r4, r4, lbl_802261C8@l
    mr r5, r31
    lwz r4, 0x8(r4)
    bl fn_800355E8
lbl_800354BC:
    li r0, 0x9
    li r3, 0x1
    stw r0, 0x8(r30)
    b lbl_800354D8
lbl_800354CC:
    li r0, 0x8
    li r3, 0x0
    stw r0, 0x8(r30)
lbl_800354D8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800354F0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_802261D8@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lwz r0, 0x14(r31)
    cmpwi r0, 0xa
    beq lbl_800355CC
    cmpwi r0, 0xb
    bne lbl_80035528
    b lbl_800355CC
lbl_80035528:
    lwz r29, 0xc(r4)
    b lbl_800355C4
lbl_80035530:
    lwz r3, 0x0(r29)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800355C0
    lwz r30, 0x34(r3)
    cmplwi r30, 0x0
    beq lbl_800355C0
    lwz r0, 0x14(r31)
    cmpwi r0, 0x12
    beq lbl_80035590
    bge lbl_8003557C
    cmpwi r0, 0x9
    beq lbl_80035590
    bge lbl_800355B4
    cmpwi r0, 0x5
    bge lbl_800355B4
    cmpwi r0, 0x2
    bge lbl_80035590
    b lbl_800355B4
lbl_8003557C:
    cmpwi r0, 0x1d
    bge lbl_800355B4
    cmpwi r0, 0x1b
    bge lbl_80035590
    b lbl_800355B4
lbl_80035590:
    bl fn_8002DB54
    cmpwi r3, 0x0
    beq lbl_800355A8
    li r3, 0x0
    bl fn_8005A9A4
    b lbl_800355B4
lbl_800355A8:
    mr r3, r30
    li r4, 0x0
    bl fn_8004DB7C
lbl_800355B4:
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x1
    stw r0, 0x5c(r30)
lbl_800355C0:
    lwz r29, 0xc(r29)
lbl_800355C4:
    cmplwi r29, 0x0
    bne lbl_80035530
lbl_800355CC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800355E8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    addi r30, r3, lbl_802261D8@l
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r0, 0x14(r30)
    cmpwi r0, 0xa
    beq lbl_80035744
    cmpwi r0, 0xb
    bne lbl_80035628
    b lbl_80035744
lbl_80035628:
    lwz r28, 0xc(r4)
    b lbl_8003573C
lbl_80035630:
    lwz r3, 0x0(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80035738
    lwz r29, 0x34(r3)
    cmplwi r29, 0x0
    beq lbl_80035738
    bl fn_8002DB54
    cmpwi r3, 0x0
    beq lbl_80035668
    lwz r3, 0x88(r29)
    lwz r0, 0x84(r29)
    subf r0, r3, r0
    stw r0, 0x84(r29)
lbl_80035668:
    li r0, 0x0
    cmpwi r31, 0x0
    stw r0, 0x88(r29)
    beq lbl_8003567C
    b lbl_800356B8
lbl_8003567C:
    lwz r0, 0x14(r30)
    cmpwi r0, 0x2
    bne lbl_80035694
    mr r3, r29
    li r4, 0x1
    bl fn_8004DB7C
lbl_80035694:
    lwz r0, 0x14(r30)
    cmpwi r0, 0x4
    bne lbl_800356AC
    mr r3, r29
    li r4, 0x1
    bl fn_8004DB7C
lbl_800356AC:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_80035720
lbl_800356B8:
    lwz r0, 0x14(r30)
    cmpwi r0, 0x12
    beq lbl_800356FC
    bge lbl_800356E8
    cmpwi r0, 0x9
    beq lbl_800356FC
    bge lbl_80035720
    cmpwi r0, 0x5
    bge lbl_80035720
    cmpwi r0, 0x2
    bge lbl_800356FC
    b lbl_80035720
lbl_800356E8:
    cmpwi r0, 0x1d
    bge lbl_80035720
    cmpwi r0, 0x1b
    bge lbl_800356FC
    b lbl_80035720
lbl_800356FC:
    bl fn_8002DB54
    cmpwi r3, 0x0
    beq lbl_80035714
    li r3, 0x0
    bl fn_8005A9A4
    b lbl_80035720
lbl_80035714:
    mr r3, r29
    li r4, 0x0
    bl fn_8004DB7C
lbl_80035720:
    lwz r5, 0x58(r29)
    mr r3, r29
    mr r4, r31
    addi r0, r5, 0x1
    stw r0, 0x58(r29)
    bl fn_8001B888
lbl_80035738:
    lwz r28, 0xc(r28)
lbl_8003573C:
    cmplwi r28, 0x0
    bne lbl_80035630
lbl_80035744:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80035764() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r6, lbl_802261D8@ha
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    addi r30, r6, lbl_802261D8@l
    mr r25, r3
    mr r26, r5
    lwz r0, 0x14(r30)
    cmpwi r0, 0xc
    bge lbl_800357A0
    cmpwi r0, 0xa
    bge lbl_80035950
    b lbl_800357A0
    b lbl_80035950
lbl_800357A0:
    lis r3, lbl_802261D8@ha
    lwz r28, 0xc(r4)
    addi r31, r3, lbl_802261D8@l
    b lbl_800358CC
lbl_800357B0:
    lwz r3, 0x0(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800358C8
    lwz r29, 0x34(r3)
    cmplwi r29, 0x0
    beq lbl_800358C8
    bl fn_8002DB54
    cmpwi r3, 0x0
    beq lbl_800357E8
    lwz r3, 0x88(r29)
    lwz r0, 0x84(r29)
    subf r0, r3, r0
    stw r0, 0x84(r29)
lbl_800357E8:
    li r0, 0x0
    cmpwi r26, 0x0
    stw r0, 0x88(r29)
    beq lbl_800357FC
    b lbl_80035820
lbl_800357FC:
    lwz r3, 0x54(r29)
    addi r0, r3, 0x1
    stw r0, 0x54(r29)
    lwz r3, 0x54(r29)
    lwz r0, 0x50(r29)
    cmpw r3, r0
    ble lbl_80035848
    stw r3, 0x50(r29)
    b lbl_80035848
lbl_80035820:
    lwz r3, 0x0(r28)
    lwz r0, 0x2c(r3)
    cmpwi r0, 0x0
    beq lbl_8003583C
    lwz r3, 0x6c(r29)
    addi r0, r3, 0x1
    stw r0, 0x6c(r29)
lbl_8003583C:
    lwz r3, 0x60(r29)
    addi r0, r3, 0x1
    stw r0, 0x60(r29)
lbl_80035848:
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 28, 29
    bne lbl_80035860
    lwz r3, 0x64(r29)
    addi r0, r3, 0x1
    stw r0, 0x64(r29)
lbl_80035860:
    mr r3, r29
    mr r4, r26
    bl fn_8001B924
    lwz r0, 0x14(r30)
    cmpwi r0, 0x17
    bge lbl_80035884
    cmpwi r0, 0x3
    beq lbl_800358B4
    b lbl_80035890
lbl_80035884:
    cmpwi r0, 0x1a
    bge lbl_80035890
    b lbl_800358B4
lbl_80035890:
    cmpwi r27, 0x0
    bne lbl_800358A8
    mr r3, r29
    li r4, 0x3
    bl fn_8002D7A0
    li r27, 0x1
lbl_800358A8:
    mr r3, r29
    li r4, 0x2
    bl fn_8002D7A0
lbl_800358B4:
    lwz r0, 0x30(r29)
    stw r0, 0x2c(r29)
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_800358D4
lbl_800358C8:
    lwz r28, 0xc(r28)
lbl_800358CC:
    cmplwi r28, 0x0
    bne lbl_800357B0
lbl_800358D4:
    lwz r0, 0x0(r25)
    rlwinm. r0, r0, 0, 14, 14
    bne lbl_800358EC
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80035948
lbl_800358EC:
    lwz r0, 0x14(r30)
    cmpwi r0, 0xc
    beq lbl_8003591C
    bge lbl_80035908
    cmpwi r0, 0x5
    beq lbl_8003591C
    b lbl_8003593C
lbl_80035908:
    cmpwi r0, 0x15
    bge lbl_8003593C
    cmpwi r0, 0x13
    bge lbl_8003591C
    b lbl_8003593C
lbl_8003591C:
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lha r4, 0x18c(r5)
    lha r3, 0x448(r5)
    addi r4, r4, 0x1
    addi r0, r3, 0x1
    sth r4, 0x18c(r5)
    sth r0, 0x448(r5)
lbl_8003593C:
    li r3, 0x0
    bl fn_8005AC08
    b lbl_80035950
lbl_80035948:
    li r3, 0x0
    bl fn_8005A9A4
lbl_80035950:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80035964() {
    nofralloc
    lwz r4, 0x20(r3)
    cmpwi r4, 0x0
    blt lbl_80035978
    addi r0, r4, 0x1
    stw r0, 0x20(r3)
lbl_80035978:
    lwz r0, 0x20(r3)
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    stw r0, 0xc0(r4)
    cmpwi r0, 0x0
    lwz r0, 0x10(r3)
    stw r0, 0xbc(r4)
    bge lbl_800359A4
    li r0, 0x3
    stw r0, 0x2c(r3)
    b lbl_800359AC
lbl_800359A4:
    li r0, 0x2
    stw r0, 0x2c(r3)
lbl_800359AC:
    li r0, 0x1
    stw r0, 0x8(r3)
    li r3, 0x0
    blr
}

asm void fn_800359BC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x0(r3)
    lwz r5, 0x2220(r4)
    rlwinm. r0, r0, 0, 27, 27
    lwz r6, 0x2224(r4)
    beq lbl_80035A00
    lwz r7, 0x34(r5)
    li r0, 0x0
    lwz r5, 0x88(r7)
    lwz r4, 0x84(r7)
    subf r4, r5, r4
    stw r4, 0x84(r7)
    stw r0, 0x88(r7)
lbl_80035A00:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80035A28
    lwz r5, 0x34(r6)
    li r0, 0x0
    lwz r4, 0x88(r5)
    lwz r3, 0x84(r5)
    subf r3, r4, r3
    stw r3, 0x84(r5)
    stw r0, 0x88(r5)
lbl_80035A28:
    li r3, 0x0
    bl fn_8002D95C
    lwz r0, 0x14(r1)
    li r3, 0x0
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80035A44() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r0, 0x20(r3)
    cmpwi r0, 0x0
    bge lbl_80035C94
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x34(r3)
    cmpwi r0, 0x2
    ble lbl_80035C94
    lwz r3, 0x10(r30)
    li r4, 0x0
    clrlwi. r0, r3, 31
    beq lbl_80035A9C
    li r4, 0x1
lbl_80035A9C:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80035AA8
    addi r4, r4, 0x1
lbl_80035AA8:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80035AB4
    addi r4, r4, 0x1
lbl_80035AB4:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80035AC0
    addi r4, r4, 0x1
lbl_80035AC0:
    cmpwi r4, 0x1
    ble lbl_80035C94
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x12
    bne lbl_80035B1C
    li r28, 0x1
    li r29, 0x1
lbl_80035AE4:
    lwz r3, 0x10(r30)
    slw r0, r29, r28
    and. r0, r3, r0
    beq lbl_80035B08
    bl HSD_Rand
    clrlwi. r0, r3, 31
    beq lbl_80035B08
    mr r9, r28
    b lbl_80035B5C
lbl_80035B08:
    addi r28, r28, 0x1
    cmpwi r28, 0x3
    ble lbl_80035AE4
    li r28, 0x1
    b lbl_80035AE4
lbl_80035B1C:
    li r28, 0x0
    li r29, 0x1
lbl_80035B24:
    lwz r3, 0x10(r30)
    slw r0, r29, r28
    and. r0, r3, r0
    beq lbl_80035B48
    bl HSD_Rand
    clrlwi. r0, r3, 31
    beq lbl_80035B48
    mr r9, r28
    b lbl_80035B5C
lbl_80035B48:
    addi r28, r28, 0x1
    cmpwi r28, 0x3
    ble lbl_80035B24
    li r28, 0x0
    b lbl_80035B24
lbl_80035B5C:
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r5, r3, lbl_802261C8@l
    li r6, 0x0
    mtctr r0
lbl_80035B70:
    lwz r3, 0x0(r5)
    cmpw r6, r9
    li r7, 0x0
    lwz r8, 0xc(r3)
    bne lbl_80035BCC
    b lbl_80035BA8
lbl_80035B88:
    lwz r4, 0x0(r8)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r3, 0x0(r8)
    lwz r8, 0xc(r8)
    lwz r0, 0x260(r3)
    add r7, r7, r0
lbl_80035BA8:
    cmplwi r8, 0x0
    bne lbl_80035B88
    b lbl_80035BD4
    b lbl_80035BCC
lbl_80035BB8:
    lwz r4, 0x0(r8)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r8, 0xc(r8)
lbl_80035BCC:
    cmplwi r8, 0x0
    bne lbl_80035BB8
lbl_80035BD4:
    cmpw r6, r9
    bne lbl_80035BF0
    cmpwi r7, 0x0
    bne lbl_80035BF0
    lwz r0, 0x0(r30)
    ori r0, r0, 0x2000
    stw r0, 0x0(r30)
lbl_80035BF0:
    lwzu r3, 0x4(r5)
    li r7, 0x0
    addi r6, r6, 0x1
    lwz r8, 0xc(r3)
    cmpw r6, r9
    bne lbl_80035C50
    b lbl_80035C2C
lbl_80035C0C:
    lwz r4, 0x0(r8)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r3, 0x0(r8)
    lwz r8, 0xc(r8)
    lwz r0, 0x260(r3)
    add r7, r7, r0
lbl_80035C2C:
    cmplwi r8, 0x0
    bne lbl_80035C0C
    b lbl_80035C58
    b lbl_80035C50
lbl_80035C3C:
    lwz r4, 0x0(r8)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r8, 0xc(r8)
lbl_80035C50:
    cmplwi r8, 0x0
    bne lbl_80035C3C
lbl_80035C58:
    cmpw r6, r9
    bne lbl_80035C74
    cmpwi r7, 0x0
    bne lbl_80035C74
    lwz r0, 0x0(r30)
    ori r0, r0, 0x2000
    stw r0, 0x0(r30)
lbl_80035C74:
    addi r5, r5, 0x4
    addi r6, r6, 0x1
    bdnz lbl_80035B70
    mr r3, r30
    mr r4, r31
    bl fn_800360E8
    li r3, 0x0
    b lbl_80035EF4
lbl_80035C94:
    lwz r0, 0x10(r30)
    clrlwi. r0, r0, 31
    beq lbl_80035CF8
    lis r3, lbl_802261C8@ha
    li r5, 0x0
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r6, 0xc(r3)
    b lbl_80035CD8
lbl_80035CB8:
    lwz r4, 0x0(r6)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r3, 0x0(r6)
    lwz r6, 0xc(r6)
    lwz r0, 0x260(r3)
    add r5, r5, r0
lbl_80035CD8:
    cmplwi r6, 0x0
    bne lbl_80035CB8
    cmpwi r5, 0x0
    bne lbl_80035D28
    lwz r0, 0x0(r30)
    ori r0, r0, 0x2000
    stw r0, 0x0(r30)
    b lbl_80035D28
lbl_80035CF8:
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r5, 0xc(r3)
    b lbl_80035D20
lbl_80035D0C:
    lwz r4, 0x0(r5)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r5, 0xc(r5)
lbl_80035D20:
    cmplwi r5, 0x0
    bne lbl_80035D0C
lbl_80035D28:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80035D8C
    lis r3, lbl_802261C8@ha
    li r5, 0x0
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r6, 0xc(r3)
    b lbl_80035D6C
lbl_80035D4C:
    lwz r4, 0x0(r6)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r3, 0x0(r6)
    lwz r6, 0xc(r6)
    lwz r0, 0x260(r3)
    add r5, r5, r0
lbl_80035D6C:
    cmplwi r6, 0x0
    bne lbl_80035D4C
    cmpwi r5, 0x0
    bne lbl_80035DBC
    lwz r0, 0x0(r30)
    ori r0, r0, 0x2000
    stw r0, 0x0(r30)
    b lbl_80035DBC
lbl_80035D8C:
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r5, 0xc(r3)
    b lbl_80035DB4
lbl_80035DA0:
    lwz r4, 0x0(r5)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r5, 0xc(r5)
lbl_80035DB4:
    cmplwi r5, 0x0
    bne lbl_80035DA0
lbl_80035DBC:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80035E20
    lis r3, lbl_802261C8@ha
    li r5, 0x0
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x8(r3)
    lwz r6, 0xc(r3)
    b lbl_80035E00
lbl_80035DE0:
    lwz r4, 0x0(r6)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r3, 0x0(r6)
    lwz r6, 0xc(r6)
    lwz r0, 0x260(r3)
    add r5, r5, r0
lbl_80035E00:
    cmplwi r6, 0x0
    bne lbl_80035DE0
    cmpwi r5, 0x0
    bne lbl_80035E50
    lwz r0, 0x0(r30)
    ori r0, r0, 0x2000
    stw r0, 0x0(r30)
    b lbl_80035E50
lbl_80035E20:
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x8(r3)
    lwz r5, 0xc(r3)
    b lbl_80035E48
lbl_80035E34:
    lwz r4, 0x0(r5)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r5, 0xc(r5)
lbl_80035E48:
    cmplwi r5, 0x0
    bne lbl_80035E34
lbl_80035E50:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80035EB4
    lis r3, lbl_802261C8@ha
    li r5, 0x0
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0xc(r3)
    lwz r6, 0xc(r3)
    b lbl_80035E94
lbl_80035E74:
    lwz r4, 0x0(r6)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r3, 0x0(r6)
    lwz r6, 0xc(r6)
    lwz r0, 0x260(r3)
    add r5, r5, r0
lbl_80035E94:
    cmplwi r6, 0x0
    bne lbl_80035E74
    cmpwi r5, 0x0
    bne lbl_80035EE4
    lwz r0, 0x0(r30)
    ori r0, r0, 0x2000
    stw r0, 0x0(r30)
    b lbl_80035EE4
lbl_80035EB4:
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0xc(r3)
    lwz r5, 0xc(r3)
    b lbl_80035EDC
lbl_80035EC8:
    lwz r4, 0x0(r5)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r5, 0xc(r5)
lbl_80035EDC:
    cmplwi r5, 0x0
    bne lbl_80035EC8
lbl_80035EE4:
    mr r3, r30
    mr r4, r31
    bl fn_800360E8
    li r3, 0x0
lbl_80035EF4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80035F14() {
    nofralloc
    lis r6, lbl_802261D8@ha
    lwz r7, 0x18(r4)
    addi r6, r6, lbl_802261D8@l
    lwz r0, 0x14(r3)
    lwz r3, 0x14(r6)
    mulli r8, r7, 0x2bc
    subi r7, r3, 0x8
    cmplwi r7, 0x12
    add r3, r6, r8
    addi r3, r3, 0x14c
    bgt lbl_800360D4
    lis r6, jumptable_8020852C@ha
    slwi r7, r7, 2
    addi r6, r6, jumptable_8020852C@l
    lwzx r6, r6, r7
    mtctr r6
    bctr
    cmpwi r5, 0x0
    beq lbl_80035F64
    b lbl_800360D4
lbl_80035F64:
    cmpwi r0, 0x0
    bge lbl_80035F70
    li r0, 0x0
lbl_80035F70:
    lwz r5, 0x260(r4)
    sth r5, 0x3a(r3)
    lha r5, 0x3a(r3)
    lwz r6, 0x27c(r4)
    cmpw r5, r6
    bge lbl_80035F90
    extsh. r5, r5
    bge lbl_80035F98
lbl_80035F90:
    subi r5, r6, 0x1
    sth r5, 0x3a(r3)
lbl_80035F98:
    cmpwi r0, 0xe10
    bgt lbl_80035FA8
    cmpwi r0, 0x0
    bge lbl_80035FAC
lbl_80035FA8:
    li r0, 0xe10
lbl_80035FAC:
    lwz r6, 0x27c(r4)
    lis r5, 0x91a3
    subi r7, r5, 0x4c3b
    lha r5, 0x3a(r3)
    mullw r0, r6, r0
    mulhw r6, r7, r0
    add r0, r6, r0
    srawi r0, r0, 11
    srwi r6, r0, 31
    add r6, r0, r6
    srwi r0, r6, 31
    add r0, r0, r6
    srawi r0, r0, 1
    subf r0, r0, r5
    sth r0, 0x3a(r3)
    lha r0, 0x3a(r3)
    cmpwi r0, 0x0
    bge lbl_800360D4
    li r0, 0x0
    sth r0, 0x3a(r3)
    b lbl_800360D4
    cmpwi r5, 0x0
    beq lbl_8003600C
    b lbl_800360D4
lbl_8003600C:
    lwz r5, 0x0(r4)
    lwz r6, 0x9f8(r4)
    rlwinm. r5, r5, 0, 7, 7
    bnelr
    cmpwi r0, 0x0
    bge lbl_80036028
    li r0, 0x0
lbl_80036028:
    slwi r9, r6, 1
    lwz r5, 0x260(r4)
    add r8, r3, r9
    sth r5, 0x42(r8)
    lhau r5, 0x42(r8)
    lwz r6, 0x27c(r4)
    cmpw r5, r6
    bge lbl_80036050
    extsh. r5, r5
    bge lbl_80036058
lbl_80036050:
    subi r5, r6, 0x1
    sth r5, 0x0(r8)
lbl_80036058:
    cmpwi r0, 0x2a30
    bgt lbl_80036068
    cmpwi r0, 0x0
    bge lbl_8003606C
lbl_80036068:
    li r0, 0x2a30
lbl_8003606C:
    lwz r6, 0x27c(r4)
    lis r5, 0xc22e
    addi r7, r5, 0x4507
    lha r5, 0x0(r8)
    mullw r0, r6, r0
    mulhw r6, r7, r0
    add r0, r6, r0
    srawi r0, r0, 13
    srwi r6, r0, 31
    add r6, r0, r6
    srwi r0, r6, 31
    add r0, r0, r6
    srawi r0, r0, 1
    subf r0, r0, r5
    sth r0, 0x0(r8)
    lha r0, 0x0(r8)
    cmpwi r0, 0x0
    bge lbl_800360BC
    li r0, 0x0
    sth r0, 0x0(r8)
lbl_800360BC:
    li r0, 0x0
    add r5, r3, r9
    sth r0, 0x3c(r3)
    lwz r0, 0x28c(r4)
    sth r0, 0x48(r5)
    blr
lbl_800360D4:
    li r0, 0x0
    sth r0, 0x3c(r3)
    lwz r0, 0x28c(r4)
    sth r0, 0x3e(r3)
    blr
}

asm void fn_800360E8() {
    nofralloc
    blr
}

asm void fn_800360EC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r31, r3
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x20(r31)
    lwz r30, 0x2220(r3)
    lwz r29, 0x2224(r3)
    cmpwi r0, 0x0
    lwz r28, 0x34(r30)
    lwz r27, 0x34(r29)
    bge lbl_8003669C
    bl fn_8002B6D8
    cmpwi r3, 0x2
    bgt lbl_8003640C
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_80036210
    bl HSD_Rand
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800361AC
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r5, 0xc(r3)
    b lbl_80036170
lbl_8003615C:
    lwz r4, 0x0(r5)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r5, 0xc(r5)
lbl_80036170:
    cmplwi r5, 0x0
    bne lbl_8003615C
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r5, 0xc(r3)
    b lbl_800361A0
lbl_8003618C:
    lwz r4, 0x0(r5)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r5, 0xc(r5)
lbl_800361A0:
    cmplwi r5, 0x0
    bne lbl_8003618C
    b lbl_8003679C
lbl_800361AC:
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r5, 0xc(r3)
    b lbl_800361D4
lbl_800361C0:
    lwz r4, 0x0(r5)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r5, 0xc(r5)
lbl_800361D4:
    cmplwi r5, 0x0
    bne lbl_800361C0
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r5, 0xc(r3)
    b lbl_80036204
lbl_800361F0:
    lwz r4, 0x0(r5)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r5, 0xc(r5)
lbl_80036204:
    cmplwi r5, 0x0
    bne lbl_800361F0
    b lbl_8003679C
lbl_80036210:
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_800363CC
    lwz r0, 0x54(r28)
    cmpwi r0, 0x0
    beq lbl_80036288
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r5, 0xc(r3)
    b lbl_8003624C
lbl_80036238:
    lwz r4, 0x0(r5)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r5, 0xc(r5)
lbl_8003624C:
    cmplwi r5, 0x0
    bne lbl_80036238
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r5, 0xc(r3)
    b lbl_8003627C
lbl_80036268:
    lwz r4, 0x0(r5)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r5, 0xc(r5)
lbl_8003627C:
    cmplwi r5, 0x0
    bne lbl_80036268
    b lbl_8003679C
lbl_80036288:
    lwz r0, 0x54(r27)
    cmpwi r0, 0x0
    beq lbl_800362F8
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r5, 0xc(r3)
    b lbl_800362BC
lbl_800362A8:
    lwz r4, 0x0(r5)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r5, 0xc(r5)
lbl_800362BC:
    cmplwi r5, 0x0
    bne lbl_800362A8
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r5, 0xc(r3)
    b lbl_800362EC
lbl_800362D8:
    lwz r4, 0x0(r5)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r5, 0xc(r5)
lbl_800362EC:
    cmplwi r5, 0x0
    bne lbl_800362D8
    b lbl_8003679C
lbl_800362F8:
    lhz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80036368
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r5, 0xc(r3)
    b lbl_8003632C
lbl_80036318:
    lwz r4, 0x0(r5)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r5, 0xc(r5)
lbl_8003632C:
    cmplwi r5, 0x0
    bne lbl_80036318
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r5, 0xc(r3)
    b lbl_8003635C
lbl_80036348:
    lwz r4, 0x0(r5)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r5, 0xc(r5)
lbl_8003635C:
    cmplwi r5, 0x0
    bne lbl_80036348
    b lbl_8003679C
lbl_80036368:
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r5, 0xc(r3)
    b lbl_80036390
lbl_8003637C:
    lwz r4, 0x0(r5)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r5, 0xc(r5)
lbl_80036390:
    cmplwi r5, 0x0
    bne lbl_8003637C
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r5, 0xc(r3)
    b lbl_800363C0
lbl_800363AC:
    lwz r4, 0x0(r5)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r5, 0xc(r5)
lbl_800363C0:
    cmplwi r5, 0x0
    bne lbl_800363AC
    b lbl_8003679C
lbl_800363CC:
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_800363F0
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x1
    stw r0, 0x2c(r29)
    lwz r3, 0x28(r30)
    addi r0, r3, 0x1
    stw r0, 0x28(r30)
    b lbl_8003679C
lbl_800363F0:
    lwz r3, 0x2c(r30)
    addi r0, r3, 0x1
    stw r0, 0x2c(r30)
    lwz r3, 0x28(r29)
    addi r0, r3, 0x1
    stw r0, 0x28(r29)
    b lbl_8003679C
lbl_8003640C:
    lis r3, lbl_802261D8@ha
    addi r31, r3, lbl_802261D8@l
    lwz r0, 0x14(r31)
    cmpwi r0, 0x12
    bne lbl_80036564
    lis r3, lbl_802261C8@ha
    addi r30, r3, lbl_802261C8@l
lbl_80036428:
    bl HSD_Rand
    lwz r4, 0x34(r31)
    clrlwi r3, r3, 16
    li r6, 0x0
    li r5, 0x0
    subi r0, r4, 0x1
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r3, r0
    addi r8, r3, 0x1
    slwi r0, r8, 2
    lwzx r3, r30, r0
    lwz r4, 0xc(r3)
    b lbl_80036484
lbl_80036460:
    lwz r3, 0x0(r4)
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_80036480
    clrlwi. r0, r3, 31
    addi r5, r5, 0x1
    bne lbl_80036480
    addi r6, r6, 0x1
lbl_80036480:
    lwz r4, 0xc(r4)
lbl_80036484:
    cmplwi r4, 0x0
    bne lbl_80036460
    cmpw r6, r5
    beq lbl_80036428
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r5, r3, lbl_802261C8@l
    li r7, 0x0
    mtctr r0
lbl_800364A8:
    lwz r3, 0x0(r5)
    cmpw r7, r8
    lwz r6, 0xc(r3)
    bne lbl_800364F4
    b lbl_800364D0
lbl_800364BC:
    lwz r4, 0x0(r6)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r6, 0xc(r6)
lbl_800364D0:
    cmplwi r6, 0x0
    bne lbl_800364BC
    b lbl_800364FC
    b lbl_800364F4
lbl_800364E0:
    lwz r4, 0x0(r6)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r6, 0xc(r6)
lbl_800364F4:
    cmplwi r6, 0x0
    bne lbl_800364E0
lbl_800364FC:
    lwzu r3, 0x4(r5)
    addi r7, r7, 0x1
    lwz r6, 0xc(r3)
    cmpw r7, r8
    bne lbl_8003654C
    b lbl_80036528
lbl_80036514:
    lwz r4, 0x0(r6)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r6, 0xc(r6)
lbl_80036528:
    cmplwi r6, 0x0
    bne lbl_80036514
    b lbl_80036554
    b lbl_8003654C
lbl_80036538:
    lwz r4, 0x0(r6)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r6, 0xc(r6)
lbl_8003654C:
    cmplwi r6, 0x0
    bne lbl_80036538
lbl_80036554:
    addi r5, r5, 0x4
    addi r7, r7, 0x1
    bdnz lbl_800364A8
    b lbl_8003679C
lbl_80036564:
    lis r3, lbl_802261C8@ha
    addi r30, r3, lbl_802261C8@l
lbl_8003656C:
    bl HSD_Rand
    lwz r4, 0x34(r31)
    li r6, 0x0
    li r5, 0x0
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r8, r0, r3
    slwi r0, r8, 2
    lwzx r3, r30, r0
    lwz r4, 0xc(r3)
    b lbl_800365BC
lbl_80036598:
    lwz r3, 0x0(r4)
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_800365B8
    clrlwi. r0, r3, 31
    addi r5, r5, 0x1
    bne lbl_800365B8
    addi r6, r6, 0x1
lbl_800365B8:
    lwz r4, 0xc(r4)
lbl_800365BC:
    cmplwi r4, 0x0
    bne lbl_80036598
    cmpw r6, r5
    beq lbl_8003656C
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r5, r3, lbl_802261C8@l
    li r7, 0x0
    mtctr r0
lbl_800365E0:
    lwz r3, 0x0(r5)
    cmpw r7, r8
    lwz r6, 0xc(r3)
    bne lbl_8003662C
    b lbl_80036608
lbl_800365F4:
    lwz r4, 0x0(r6)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r6, 0xc(r6)
lbl_80036608:
    cmplwi r6, 0x0
    bne lbl_800365F4
    b lbl_80036634
    b lbl_8003662C
lbl_80036618:
    lwz r4, 0x0(r6)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r6, 0xc(r6)
lbl_8003662C:
    cmplwi r6, 0x0
    bne lbl_80036618
lbl_80036634:
    lwzu r3, 0x4(r5)
    addi r7, r7, 0x1
    lwz r6, 0xc(r3)
    cmpw r7, r8
    bne lbl_80036684
    b lbl_80036660
lbl_8003664C:
    lwz r4, 0x0(r6)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r6, 0xc(r6)
lbl_80036660:
    cmplwi r6, 0x0
    bne lbl_8003664C
    b lbl_8003668C
    b lbl_80036684
lbl_80036670:
    lwz r4, 0x0(r6)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r6, 0xc(r6)
lbl_80036684:
    cmplwi r6, 0x0
    bne lbl_80036670
lbl_8003668C:
    addi r5, r5, 0x4
    addi r7, r7, 0x1
    bdnz lbl_800365E0
    b lbl_8003679C
lbl_8003669C:
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r5, r3, lbl_802261C8@l
    li r7, 0x0
    mtctr r0
lbl_800366B0:
    lwz r0, 0x10(r31)
    lwz r3, 0x0(r5)
    sraw r0, r0, r7
    clrlwi. r0, r0, 31
    lwz r6, 0xc(r3)
    beq lbl_80036714
    b lbl_800366F0
lbl_800366CC:
    lwz r4, 0x0(r6)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r4, 0x0(r6)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r6, 0xc(r6)
lbl_800366F0:
    cmplwi r6, 0x0
    bne lbl_800366CC
    b lbl_8003671C
    b lbl_80036714
lbl_80036700:
    lwz r4, 0x0(r6)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r6, 0xc(r6)
lbl_80036714:
    cmplwi r6, 0x0
    bne lbl_80036700
lbl_8003671C:
    lwzu r3, 0x4(r5)
    addi r7, r7, 0x1
    lwz r0, 0x10(r31)
    lwz r6, 0xc(r3)
    sraw r0, r0, r7
    clrlwi r0, r0, 31
    cmpwi r0, 0x0
    beq lbl_80036788
    b lbl_80036764
lbl_80036740:
    lwz r4, 0x0(r6)
    lwz r3, 0x28(r4)
    addi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r4, 0x0(r6)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r6, 0xc(r6)
lbl_80036764:
    cmplwi r6, 0x0
    bne lbl_80036740
    b lbl_80036790
    b lbl_80036788
lbl_80036774:
    lwz r4, 0x0(r6)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    lwz r6, 0xc(r6)
lbl_80036788:
    cmplwi r6, 0x0
    bne lbl_80036774
lbl_80036790:
    addi r5, r5, 0x4
    addi r7, r7, 0x1
    bdnz lbl_800366B0
lbl_8003679C:
    lmw r27, 0xc(r1)
    li r3, 0x0
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800367B4() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    stw r28, 0x50(r1)
    mr r31, r3
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_800368D8
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    bne lbl_800368D8
    lis r3, lbl_802261C8@ha
    li r5, 0x0
    addi r4, r3, lbl_802261C8@l
    lwz r3, 0x0(r4)
    lwz r6, 0xc(r3)
    b lbl_80036830
lbl_80036814:
    lwz r3, 0x0(r6)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 28
    bne lbl_8003682C
    li r5, 0x1
    b lbl_80036838
lbl_8003682C:
    lwz r6, 0xc(r6)
lbl_80036830:
    cmplwi r6, 0x0
    bne lbl_80036814
lbl_80036838:
    lwzu r3, 0x4(r4)
    lwz r6, 0xc(r3)
    b lbl_80036860
lbl_80036844:
    lwz r3, 0x0(r6)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 28
    bne lbl_8003685C
    addi r5, r5, 0x1
    b lbl_80036868
lbl_8003685C:
    lwz r6, 0xc(r6)
lbl_80036860:
    cmplwi r6, 0x0
    bne lbl_80036844
lbl_80036868:
    lwzu r3, 0x4(r4)
    lwz r6, 0xc(r3)
    b lbl_80036890
lbl_80036874:
    lwz r3, 0x0(r6)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 28
    bne lbl_8003688C
    addi r5, r5, 0x1
    b lbl_80036898
lbl_8003688C:
    lwz r6, 0xc(r6)
lbl_80036890:
    cmplwi r6, 0x0
    bne lbl_80036874
lbl_80036898:
    lwz r3, 0x4(r4)
    lwz r6, 0xc(r3)
    b lbl_800368C0
lbl_800368A4:
    lwz r3, 0x0(r6)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 28
    bne lbl_800368BC
    addi r5, r5, 0x1
    b lbl_800368C8
lbl_800368BC:
    lwz r6, 0xc(r6)
lbl_800368C0:
    cmplwi r6, 0x0
    bne lbl_800368A4
lbl_800368C8:
    cmpwi r5, 0x1
    ble lbl_800368D8
    mr r3, r31
    bl fn_80037494
lbl_800368D8:
    lis r3, lbl_802261D8@ha
    addi r29, r3, lbl_802261D8@l
    lwz r0, 0x14(r29)
    cmplwi r0, 0x1c
    bgt lbl_80036A88
    lis r3, jumptable_80208578@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208578@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_802261D8@ha
    addi r30, r3, lbl_802261D8@l
    lwz r3, 0x8(r30)
    rlwinm. r0, r3, 0, 26, 26
    bne lbl_800369B8
    rlwinm. r0, r3, 0, 2, 2
    beq lbl_800369B8
    lwz r3, 0x3c(r30)
    rlwinm. r0, r3, 0, 1, 1
    bne lbl_800369B8
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800369B8
    lwz r0, 0x84(r30)
    lwz r4, 0x78(r30)
    cmpw r0, r4
    blt lbl_800369B8
    lwz r3, 0x74(r30)
    cmpwi r3, 0x0
    blt lbl_800369B8
    subi r0, r3, 0x1
    cmpwi r4, 0x8
    stw r0, 0x74(r30)
    bne lbl_80036968
    li r0, 0x0
    stw r0, 0x74(r30)
lbl_80036968:
    lwz r3, 0x84(r30)
    lwz r0, 0x78(r30)
    cmpw r3, r0
    ble lbl_80036980
    li r0, 0x0
    stw r0, 0x74(r30)
lbl_80036980:
    lwz r0, 0x74(r30)
    cmpwi r0, 0x0
    bne lbl_800369B8
    lis r4, lbl_802261D8@ha
    li r3, 0x1
    addi r5, r4, lbl_802261D8@l
    li r4, 0x0
    lwz r0, 0x0(r5)
    ori r0, r0, 0x401
    stw r0, 0x0(r5)
    bl fn_8002E03C
    li r0, -0x1
    stw r0, 0x74(r30)
    b lbl_80036A88
lbl_800369B8:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800369EC
    rlwinm. r0, r3, 0, 24, 26
    bne lbl_800369EC
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lwz r4, 0x1d4(r5)
    lwz r3, 0x1d0(r5)
    addi r4, r4, 0x1
    addi r0, r3, 0x1
    stw r4, 0x1d4(r5)
    stw r0, 0x1d0(r5)
lbl_800369EC:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80036A20
    andi. r0, r3, 0xd0
    bne lbl_80036A20
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lwz r4, 0x490(r5)
    lwz r3, 0x48c(r5)
    addi r4, r4, 0x1
    addi r0, r3, 0x1
    stw r4, 0x490(r5)
    stw r0, 0x48c(r5)
lbl_80036A20:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_80036A54
    andi. r0, r3, 0xb0
    bne lbl_80036A54
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lwz r4, 0x74c(r5)
    lwz r3, 0x748(r5)
    addi r4, r4, 0x1
    addi r0, r3, 0x1
    stw r4, 0x74c(r5)
    stw r0, 0x748(r5)
lbl_80036A54:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_80036A88
    rlwinm. r0, r3, 0, 25, 27
    bne lbl_80036A88
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lwz r4, 0xa08(r5)
    lwz r3, 0xa04(r5)
    addi r4, r4, 0x1
    addi r0, r3, 0x1
    stw r4, 0xa08(r5)
    stw r0, 0xa04(r5)
lbl_80036A88:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x0
    bne lbl_80036D48
    lis r3, lbl_802261C8@ha
    addi r29, r1, 0x28
    addi r5, r3, lbl_802261C8@l
    li r0, 0x4
    lis r3, lbl_802261D8@ha
    mr r4, r29
    addi r3, r3, lbl_802261D8@l
    lfs f4, lbl_80278728(r2)
    li r28, 0x0
    mtctr r0
lbl_80036ABC:
    stfs f4, 0x0(r4)
    li r7, 0x0
    lwz r6, 0x0(r5)
    lwz r6, 0xc(r6)
    cmplwi r6, 0x0
    beq lbl_80036BE8
    addi r28, r28, 0x1
    b lbl_80036BE8
lbl_80036ADC:
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80036B64
    lwz r9, 0x0(r6)
    lwz r8, 0x0(r9)
    rlwinm. r0, r8, 0, 7, 7
    bne lbl_80036BE4
    ori r0, r8, 0x8
    stw r0, 0x0(r9)
    lwz r8, 0x0(r6)
    lwz r9, 0x260(r8)
    cmpwi r9, -0x1
    bne lbl_80036B14
    lwz r9, 0x27c(r8)
lbl_80036B14:
    lwz r0, 0x27c(r8)
    lis r8, 0x4330
    stw r8, 0x38(r1)
    addi r7, r7, 0x1
    subf r9, r9, r0
    xoris r0, r0, 0x8000
    xoris r9, r9, 0x8000
    stw r0, 0x44(r1)
    lfd f2, lbl_80278730(r2)
    stw r9, 0x3c(r1)
    lfs f3, 0x0(r4)
    stw r8, 0x40(r1)
    lfd f1, 0x38(r1)
    lfd f0, 0x40(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fadds f0, f3, f0
    stfs f0, 0x0(r4)
    b lbl_80036BE4
lbl_80036B64:
    lwz r9, 0x0(r6)
    lwz r8, 0x0(r9)
    clrlwi. r0, r8, 31
    beq lbl_80036BE4
    rlwinm. r0, r8, 0, 7, 7
    bne lbl_80036BE4
    ori r0, r8, 0x8
    stw r0, 0x0(r9)
    lwz r8, 0x0(r6)
    lwz r9, 0x260(r8)
    cmpwi r9, -0x1
    bne lbl_80036B98
    lwz r9, 0x27c(r8)
lbl_80036B98:
    lwz r0, 0x27c(r8)
    lis r8, 0x4330
    stw r8, 0x40(r1)
    addi r7, r7, 0x1
    subf r9, r9, r0
    xoris r0, r0, 0x8000
    xoris r9, r9, 0x8000
    stw r0, 0x3c(r1)
    lfd f2, lbl_80278730(r2)
    stw r9, 0x44(r1)
    lfs f3, 0x0(r4)
    stw r8, 0x38(r1)
    lfd f1, 0x40(r1)
    lfd f0, 0x38(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fadds f0, f3, f0
    stfs f0, 0x0(r4)
lbl_80036BE4:
    lwz r6, 0xc(r6)
lbl_80036BE8:
    cmplwi r6, 0x0
    bne lbl_80036ADC
    cmpwi r7, 0x0
    beq lbl_80036C20
    xoris r6, r7, 0x8000
    lis r0, 0x4330
    stw r6, 0x44(r1)
    lfd f1, lbl_80278730(r2)
    stw r0, 0x40(r1)
    lfs f2, 0x0(r4)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x0(r4)
lbl_80036C20:
    addi r4, r4, 0x4
    addi r5, r5, 0x4
    bdnz lbl_80036ABC
    lfs f31, 0x28(r1)
    lfs f0, 0x2c(r1)
    fcmpo cr0, f31, f0
    bge lbl_80036C40
    fmr f31, f0
lbl_80036C40:
    lfs f0, 0x30(r1)
    fcmpo cr0, f31, f0
    bge lbl_80036C50
    fmr f31, f0
lbl_80036C50:
    lfs f0, 0x34(r1)
    fcmpo cr0, f31, f0
    bge lbl_80036C60
    fmr f31, f0
lbl_80036C60:
    mr r3, r31
    addi r4, r1, 0x28
    bl fn_800E3100
    mr r30, r3
    cmpwi r30, -0x1
    bne lbl_80037258
    li r5, 0x0
    li r3, 0x1
    stw r5, 0x10(r31)
    lfs f0, 0x28(r1)
    fcmpu cr0, f31, f0
    bne lbl_80036CA4
    lwz r4, 0x10(r31)
    slw r0, r3, r5
    mr r5, r3
    or r0, r4, r0
    stw r0, 0x10(r31)
lbl_80036CA4:
    lfs f0, 0x2c(r1)
    li r0, 0x1
    fcmpu cr0, f31, f0
    bne lbl_80036CC8
    lwz r4, 0x10(r31)
    slw r0, r3, r0
    addi r5, r5, 0x1
    or r0, r4, r0
    stw r0, 0x10(r31)
lbl_80036CC8:
    lfs f0, 0x8(r29)
    li r0, 0x2
    fcmpu cr0, f31, f0
    bne lbl_80036CEC
    lwz r4, 0x10(r31)
    slw r0, r3, r0
    addi r5, r5, 0x1
    or r0, r4, r0
    stw r0, 0x10(r31)
lbl_80036CEC:
    lfs f0, 0xc(r29)
    li r0, 0x3
    fcmpu cr0, f31, f0
    bne lbl_80036D10
    lwz r4, 0x10(r31)
    slw r0, r3, r0
    addi r5, r5, 0x1
    or r0, r4, r0
    stw r0, 0x10(r31)
lbl_80036D10:
    lwz r0, 0x0(r31)
    cmpw r5, r28
    ori r0, r0, 0x800
    stw r0, 0x0(r31)
    bne lbl_80036D34
    lwz r0, 0x0(r31)
    ori r0, r0, 0x100
    stw r0, 0x0(r31)
    b lbl_80036D40
lbl_80036D34:
    lwz r0, 0x0(r31)
    ori r0, r0, 0x400
    stw r0, 0x0(r31)
lbl_80036D40:
    li r30, 0x5
    b lbl_80037258
lbl_80036D48:
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r0, 0x8(r4)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80036E40
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r5, r3, lbl_802261C8@l
    addi r6, r1, 0x18
    li r7, 0x0
    mtctr r0
lbl_80036D74:
    lwz r3, 0x0(r5)
    li r10, 0x0
    li r9, 0x0
    lwz r8, 0xc(r3)
    b lbl_80036DAC
lbl_80036D88:
    lwz r3, 0x0(r8)
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_80036DA8
    rlwinm. r0, r3, 0, 27, 27
    addi r10, r10, 0x1
    beq lbl_80036DA8
    addi r9, r9, 0x1
lbl_80036DA8:
    lwz r8, 0xc(r8)
lbl_80036DAC:
    cmplwi r8, 0x0
    bne lbl_80036D88
    cmpw r9, r10
    bne lbl_80036DC8
    li r0, 0x1
    stw r0, 0x0(r6)
    b lbl_80036DD0
lbl_80036DC8:
    li r0, 0x0
    stw r0, 0x0(r6)
lbl_80036DD0:
    lwzu r3, 0x4(r5)
    li r10, 0x0
    li r9, 0x0
    lwz r8, 0xc(r3)
    b lbl_80036E08
lbl_80036DE4:
    lwz r3, 0x0(r8)
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_80036E04
    rlwinm. r0, r3, 0, 27, 27
    addi r10, r10, 0x1
    beq lbl_80036E04
    addi r9, r9, 0x1
lbl_80036E04:
    lwz r8, 0xc(r8)
lbl_80036E08:
    cmplwi r8, 0x0
    bne lbl_80036DE4
    cmpw r9, r10
    bne lbl_80036E24
    li r0, 0x1
    stw r0, 0x4(r6)
    b lbl_80036E2C
lbl_80036E24:
    li r0, 0x0
    stw r0, 0x4(r6)
lbl_80036E2C:
    addi r5, r5, 0x4
    addi r6, r6, 0x8
    addi r7, r7, 0x1
    bdnz lbl_80036D74
    b lbl_80036F30
lbl_80036E40:
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r5, r3, lbl_802261C8@l
    addi r6, r1, 0x18
    li r7, 0x0
    mtctr r0
lbl_80036E58:
    lwz r3, 0x0(r5)
    li r9, 0x0
    li r10, 0x0
    lwz r8, 0xc(r3)
    b lbl_80036E98
lbl_80036E6C:
    lwz r3, 0x0(r8)
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_80036E94
    rlwinm. r0, r3, 0, 27, 27
    addi r9, r9, 0x1
    bne lbl_80036E90
    clrlwi. r0, r3, 31
    bne lbl_80036E94
lbl_80036E90:
    addi r10, r10, 0x1
lbl_80036E94:
    lwz r8, 0xc(r8)
lbl_80036E98:
    cmplwi r8, 0x0
    bne lbl_80036E6C
    cmpw r10, r9
    bne lbl_80036EB4
    li r0, 0x1
    stw r0, 0x0(r6)
    b lbl_80036EBC
lbl_80036EB4:
    li r0, 0x0
    stw r0, 0x0(r6)
lbl_80036EBC:
    lwzu r3, 0x4(r5)
    li r9, 0x0
    li r10, 0x0
    lwz r8, 0xc(r3)
    b lbl_80036EFC
lbl_80036ED0:
    lwz r3, 0x0(r8)
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_80036EF8
    rlwinm. r0, r3, 0, 27, 27
    addi r9, r9, 0x1
    bne lbl_80036EF4
    clrlwi. r0, r3, 31
    bne lbl_80036EF8
lbl_80036EF4:
    addi r10, r10, 0x1
lbl_80036EF8:
    lwz r8, 0xc(r8)
lbl_80036EFC:
    cmplwi r8, 0x0
    bne lbl_80036ED0
    cmpw r10, r9
    bne lbl_80036F18
    li r0, 0x1
    stw r0, 0x4(r6)
    b lbl_80036F20
lbl_80036F18:
    li r0, 0x0
    stw r0, 0x4(r6)
lbl_80036F20:
    addi r5, r5, 0x4
    addi r6, r6, 0x8
    addi r7, r7, 0x1
    bdnz lbl_80036E58
lbl_80036F30:
    lwz r0, 0x8(r4)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80037024
    lwz r0, 0x18(r1)
    cmpwi r0, 0x0
    bne lbl_80036FB0
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x180(r3)
    lwz r0, 0x140(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80036F6C
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80036FB0
lbl_80036F6C:
    lwz r0, 0x260(r3)
    cmpwi r0, 0x0
    bge lbl_80036FB0
    lis r4, lbl_802261D8@ha
    li r0, 0x0
    addi r4, r4, lbl_802261D8@l
    stw r0, 0x1dc(r4)
    li r4, 0x1
    bl fn_8005114C
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lwz r4, 0x1e0(r5)
    lwz r3, 0x1c0(r5)
    addi r4, r4, 0x1
    addi r0, r3, 0x1
    stw r4, 0x1e0(r5)
    stw r0, 0x1c0(r5)
lbl_80036FB0:
    lwz r0, 0x1c(r1)
    cmpwi r0, 0x0
    bne lbl_80037024
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x43c(r3)
    lwz r0, 0x140(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80036FE0
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80037024
lbl_80036FE0:
    lwz r0, 0x260(r3)
    cmpwi r0, 0x0
    bge lbl_80037024
    lis r4, lbl_802261D8@ha
    li r0, 0x0
    addi r4, r4, lbl_802261D8@l
    stw r0, 0x498(r4)
    li r4, 0x1
    bl fn_8005114C
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lwz r4, 0x49c(r5)
    lwz r3, 0x47c(r5)
    addi r4, r4, 0x1
    addi r0, r3, 0x1
    stw r4, 0x49c(r5)
    stw r0, 0x47c(r5)
lbl_80037024:
    lwz r0, 0x14(r29)
    cmpwi r0, 0x12
    bne lbl_80037044
    mr r3, r31
    addi r4, r1, 0x18
    bl fn_800E26B0
    mr r30, r3
    b lbl_80037258
lbl_80037044:
    mr r3, r31
    addi r4, r1, 0x18
    bl fn_800E2E1C
    mr r30, r3
    cmpwi r30, -0x1
    bne lbl_80037258
    lwz r3, 0x18(r1)
    cmpwi r3, 0x0
    beq lbl_800370B8
    lwz r0, 0x1c(r1)
    cmpwi r0, 0x0
    beq lbl_800370B8
    lwz r0, 0x20(r1)
    cmpwi r0, 0x0
    beq lbl_800370B8
    lwz r0, 0x24(r1)
    cmpwi r0, 0x0
    beq lbl_800370B8
    lwz r0, 0x0(r31)
    li r30, 0x5
    rlwinm r0, r0, 0, 21, 19
    stw r0, 0x0(r31)
    lwz r0, 0x0(r31)
    ori r0, r0, 0x200
    stw r0, 0x0(r31)
    lwz r0, 0x0(r31)
    extrwi r0, r0, 4, 3
    stw r0, 0x10(r31)
    b lbl_80037258
lbl_800370B8:
    cmpwi r3, 0x0
    bne lbl_80037124
    lwz r0, 0x1c(r1)
    cmpwi r0, 0x0
    beq lbl_80037124
    lwz r0, 0x20(r1)
    cmpwi r0, 0x0
    beq lbl_80037124
    lwz r0, 0x24(r1)
    cmpwi r0, 0x0
    beq lbl_80037124
    lwz r4, 0x0(r31)
    li r0, 0x1
    li r30, 0x5
    li r3, 0x0
    rlwinm r4, r4, 0, 21, 19
    stw r4, 0x0(r31)
    lwz r4, 0x0(r31)
    ori r4, r4, 0x400
    stw r4, 0x0(r31)
    stw r0, 0x10(r31)
    bl fn_80029B10
    cmpwi r3, 0x0
    beq lbl_80037258
    lwz r3, 0x14(r31)
    bl stats_update_fastest_win_time
    b lbl_80037258
lbl_80037124:
    lwz r4, 0x1c(r1)
    cmpwi r4, 0x0
    bne lbl_80037190
    cmpwi r3, 0x0
    beq lbl_80037190
    lwz r0, 0x20(r1)
    cmpwi r0, 0x0
    beq lbl_80037190
    lwz r0, 0x24(r1)
    cmpwi r0, 0x0
    beq lbl_80037190
    lwz r4, 0x0(r31)
    li r0, 0x2
    li r30, 0x5
    li r3, 0x1
    rlwinm r4, r4, 0, 21, 19
    stw r4, 0x0(r31)
    lwz r4, 0x0(r31)
    ori r4, r4, 0x400
    stw r4, 0x0(r31)
    stw r0, 0x10(r31)
    bl fn_80029B10
    cmpwi r3, 0x0
    beq lbl_80037258
    lwz r3, 0x14(r31)
    bl stats_update_fastest_win_time
    b lbl_80037258
lbl_80037190:
    lwz r5, 0x20(r1)
    cmpwi r5, 0x0
    bne lbl_800371F8
    cmpwi r3, 0x0
    beq lbl_800371F8
    cmpwi r4, 0x0
    beq lbl_800371F8
    lwz r0, 0x24(r1)
    cmpwi r0, 0x0
    beq lbl_800371F8
    lwz r4, 0x0(r31)
    li r0, 0x4
    li r30, 0x5
    li r3, 0x2
    rlwinm r4, r4, 0, 21, 19
    stw r4, 0x0(r31)
    lwz r4, 0x0(r31)
    ori r4, r4, 0x400
    stw r4, 0x0(r31)
    stw r0, 0x10(r31)
    bl fn_80029B10
    cmpwi r3, 0x0
    beq lbl_80037258
    lwz r3, 0x14(r31)
    bl stats_update_fastest_win_time
    b lbl_80037258
lbl_800371F8:
    lwz r0, 0x24(r1)
    cmpwi r0, 0x0
    bne lbl_80037258
    cmpwi r3, 0x0
    beq lbl_80037258
    cmpwi r4, 0x0
    beq lbl_80037258
    cmpwi r5, 0x0
    beq lbl_80037258
    lwz r4, 0x0(r31)
    li r0, 0x8
    li r30, 0x5
    li r3, 0x3
    rlwinm r4, r4, 0, 21, 19
    stw r4, 0x0(r31)
    lwz r4, 0x0(r31)
    ori r4, r4, 0x400
    stw r4, 0x0(r31)
    stw r0, 0x10(r31)
    bl fn_80029B10
    cmpwi r3, 0x0
    beq lbl_80037258
    lwz r3, 0x14(r31)
    bl stats_update_fastest_win_time
lbl_80037258:
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r4, r3, lbl_802261C8@l
    addi r5, r1, 0x8
    li r6, 0x0
    mtctr r0
lbl_80037270:
    lwz r3, 0x0(r4)
    li r9, 0x0
    li r8, 0x0
    lwz r7, 0xc(r3)
    b lbl_800372A8
lbl_80037284:
    lwz r3, 0x0(r7)
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_800372A4
    rlwinm. r0, r3, 0, 27, 27
    addi r9, r9, 0x1
    beq lbl_800372A4
    addi r8, r8, 0x1
lbl_800372A4:
    lwz r7, 0xc(r7)
lbl_800372A8:
    cmplwi r7, 0x0
    bne lbl_80037284
    cmpw r8, r9
    bne lbl_800372C4
    li r0, 0x1
    stw r0, 0x0(r5)
    b lbl_800372CC
lbl_800372C4:
    li r0, 0x0
    stw r0, 0x0(r5)
lbl_800372CC:
    lwzu r3, 0x4(r4)
    li r9, 0x0
    li r8, 0x0
    lwz r7, 0xc(r3)
    b lbl_80037304
lbl_800372E0:
    lwz r3, 0x0(r7)
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_80037300
    rlwinm. r0, r3, 0, 27, 27
    addi r9, r9, 0x1
    beq lbl_80037300
    addi r8, r8, 0x1
lbl_80037300:
    lwz r7, 0xc(r7)
lbl_80037304:
    cmplwi r7, 0x0
    bne lbl_800372E0
    cmpw r8, r9
    bne lbl_80037320
    li r0, 0x1
    stw r0, 0x4(r5)
    b lbl_80037328
lbl_80037320:
    li r0, 0x0
    stw r0, 0x4(r5)
lbl_80037328:
    addi r4, r4, 0x4
    addi r5, r5, 0x8
    addi r6, r6, 0x1
    bdnz lbl_80037270
    lwz r0, 0x8(r1)
    cmpwi r0, 0x0
    beq lbl_80037364
    lwz r0, 0x0(r31)
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    rlwinm r0, r0, 0, 7, 5
    stw r0, 0x0(r31)
    lwz r3, 0x1c0(r4)
    addi r0, r3, 0x1
    stw r0, 0x1c0(r4)
lbl_80037364:
    lwz r0, 0xc(r1)
    cmpwi r0, 0x0
    beq lbl_80037390
    lwz r0, 0x0(r31)
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    rlwinm r0, r0, 0, 6, 4
    stw r0, 0x0(r31)
    lwz r3, 0x47c(r4)
    addi r0, r3, 0x1
    stw r0, 0x47c(r4)
lbl_80037390:
    lwz r0, 0x10(r1)
    cmpwi r0, 0x0
    beq lbl_800373BC
    lwz r0, 0x0(r31)
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    rlwinm r0, r0, 0, 5, 3
    stw r0, 0x0(r31)
    lwz r3, 0x738(r4)
    addi r0, r3, 0x1
    stw r0, 0x738(r4)
lbl_800373BC:
    lwz r0, 0x14(r1)
    cmpwi r0, 0x0
    beq lbl_800373E8
    lwz r0, 0x0(r31)
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    rlwinm r0, r0, 0, 4, 2
    stw r0, 0x0(r31)
    lwz r3, 0x9f4(r4)
    addi r0, r3, 0x1
    stw r0, 0x9f4(r4)
lbl_800373E8:
    mr r3, r30
    psq_l f31, 0x68(r1), 0, 0
    lwz r0, 0x74(r1)
    lfd f31, 0x60(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r29, 0x54(r1)
    lwz r28, 0x50(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_80037414() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_8003741C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, -0x1
    lwz r0, 0x8(r3)
    cmpwi r0, 0x5
    beq lbl_8003747C
    bge lbl_8003744C
    cmpwi r0, 0x3
    bge lbl_80037460
    b lbl_8003747C
lbl_8003744C:
    cmpwi r0, 0xd
    bge lbl_8003747C
    cmpwi r0, 0x7
    bge lbl_8003747C
    b lbl_80037474
lbl_80037460:
    li r4, 0x0
    bl fn_800367B4
    mr. r31, r3
    blt lbl_8003747C
    b lbl_80037480
lbl_80037474:
    li r4, 0x1
    bl fn_800367B4
lbl_8003747C:
    mr r3, r31
lbl_80037480:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80037494() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r3, 0x14(r3)
    cmpwi r3, 0x0
    beq lbl_8003754C
    subi r0, r3, 0x1
    stw r0, 0x14(r31)
    lwz r5, 0x14(r31)
    cmpwi r5, 0x0
    bne lbl_800374E4
    li r3, 0x300
    li r4, 0x3
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_80037538
lbl_800374E4:
    lis r3, 0x8889
    subi r0, r3, 0x7777
    mulhw r0, r0, r5
    add r3, r0, r5
    srawi r0, r3, 5
    srwi r4, r0, 31
    add r0, r0, r4
    cmpwi r0, 0xa
    bge lbl_80037538
    srawi r0, r3, 5
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0x3c
    subf. r0, r0, r5
    bne lbl_80037538
    li r3, 0x300
    li r4, 0x7
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80037538:
    lwz r0, 0x14(r31)
    cmpwi r0, -0x1
    bge lbl_8003754C
    li r0, -0x1
    stw r0, 0x14(r31)
lbl_8003754C:
    lwz r3, 0x18(r31)
    addi r0, r3, 0x1
    stw r0, 0x18(r31)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003756C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lis r3, 0x8889
    lwz r8, 0x14(r31)
    subi r12, r3, 0x7777
    lis r3, lbl_801FE6D0@ha
    lwz r4, 0x0(r31)
    mulhw r0, r12, r8
    lwz r5, 0x4(r31)
    lwz r6, 0x8(r31)
    addi r3, r3, lbl_801FE6D0@l
    lwz r7, 0x10(r31)
    add r0, r0, r8
    srawi r10, r0, 5
    srawi r0, r0, 5
    srwi r9, r0, 31
    srwi r11, r10, 31
    add r0, r0, r9
    mulli r0, r0, 0x3c
    add r9, r10, r11
    subf r0, r0, r8
    mulli r0, r0, 0x64
    mulhw r10, r12, r0
    add r0, r10, r0
    srawi r0, r0, 5
    srwi r10, r0, 31
    add r10, r0, r10
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x40(r31)
    lis r3, lbl_801FE700@ha
    addi r3, r3, lbl_801FE700@l
    stw r0, 0x8(r1)
    lwz r4, 0x1c(r31)
    lwz r5, 0x20(r31)
    lwz r6, 0x24(r31)
    lwz r7, 0x28(r31)
    lwz r8, 0x2c(r31)
    lwz r9, 0x30(r31)
    lwz r10, 0x3c(r31)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80037634() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x60(r4)
    li r3, 0x4000
    bl TskSendMsg
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* …C del port… */
/* RKO (04/10/26 09:33) — T5.53: C del port de los valores de menú (trabajo «huecos», paso 3), desde el asm de GNT4.
 * fn_8002D464 (tarea de menú) y fn_8002D648 son de chr_obj.c y siguen sin C del port. */
#include "game/tsk.h"

#define MENU_U32(b, o) (((gu32*)((u8*)(b) + (o)))->v)
#define MENU_S32(b, o) (((gs32*)((u8*)(b) + (o)))->v)

extern u8 lbl_802261D8[];           /* GameCfg (+0x14) */
extern u8 lbl_80228500[];           /* valores de menú: cabecera de 0x20 B, 0x100 palabras, 0x100 B y dos palabras */
extern u8 lbl_8022342C[];           /* +0x58: siguiente escena */
extern gs32 lbl_80277078;
s32 fn_8002D464(void* t, u32 msg);
void fn_8002D648(s32 x);
void menu_values_init(s32 mode);
void fn_80034768(void);
void fn_80034860(void);

/* 0: tarea de menú (prioridad 2, 8 B) ejecutada en el acto; 1: GameCfg+0x14 = 0; 2: fn_8002D648(0) y lo mismo */
void menu_values_init(s32 mode) {
    if (mode == 1) {
        MENU_S32(lbl_802261D8, 0x14) = 0;
    } else if (mode == 0) {
        u8* t = (u8*)TskSetPrevMalloc(2, GFNP(fn_8002D464), 8);

        MENU_S32(t, 0x0) = 0;
        TskExecFunc(t);
    } else if (mode == 2) {
        fn_8002D648(0);
        MENU_S32(lbl_802261D8, 0x14) = 0;
    }
}

void fn_80034768(void) {
    u8* s = lbl_80228500;
    s32 i;

    MENU_S32(s, 0x0) = 0;
    MENU_S32(s, 0x4) = 0;
    MENU_S32(s, 0x8) = -1;
    MENU_S32(s, 0xC) = 0;
    MENU_S32(s, 0x10) = -1;
    MENU_S32(s, 0x14) = -1;
    MENU_S32(s, 0x18) = 0;
    MENU_S32(s, 0x1C) = 0;
    for (i = 0; i < 0x100; i++) MENU_S32(s, 0x20 + i * 4) = 0;
    for (i = 0; i < 0x100; i++) s[0x420 + i] = 0;
    MENU_S32(s, 0x520) = 0;
    MENU_S32(s, 0x524) = 0;
}

/* ir a la escena 0x3E9 */
void fn_80034860(void) {
    lbl_80277078.v = 1;
    MENU_S32(lbl_8022342C, 0x58) = 0x3E9;
    TskSendMsg(0x800);
}


/* RKO (14/10/26 19:24) — T5.64 (diagnostico): unused_7 y unused_8, desde el asm: un blr (cuerpos vaciados en el original).
 * Los llamadores (code_800180e8.c y chr_act.c; battle.c) no usan r3. unused_7 tenía 179 llamadas como stub en la
 * ejecución larga; unused_8, 1 */
void unused_7(void* c);
void unused_8(void* b, void* v, s32 ang, s32 x, s32 d);

void unused_7(void* c) {
    (void)c;
}

void unused_8(void* b, void* v, s32 ang, s32 x, s32 d) {
    (void)b, (void)v, (void)ang, (void)x, (void)d;
}


/* RKO (15/10/26 20:07) — T5.66: fn_8003409C (1 llamada como stub, de chr_obj.c y seq9.c), desde el asm: GameCfg
 * (lbl_802261D8) a sus valores de partida. Palabras a 0 salvo +0x40 = -1, +0x44 = 0x10, +0x48 = 4, +0x50 = 1, +0x54 =
 * 100, +0x7C y +0xE8-0xF8 = 8, +0x9C = 6 y +0x100 = 0x800000 (el asm no toca +0x4, +0x38, +0x5C, +0x88-0x90,
 * +0xA0-0xB8, +0xC4-0xE4, +0xFC ni +0x114-0x140); las 12 fichas de jugador (+0x14C + i·0x2BC) con fn_8004E9F0(ficha,
 * i, x); +0x221C-0x224C y +0x2268 a 0, +0x226C-0x22FC y +0x2308-0x2324 a -1 y +0x2250-0x2264 a 0. */
void fn_8004E9F0(u32 a, u32 b, s32 c);
void fn_8003409C(s32 x);
void fn_8003409C(s32 x) {
    u8* g = lbl_802261D8;
    u32 o;
    s32 i;

    MENU_S32(g, 0x0) = 0;
    for (o = 0x8; o <= 0x2C; o += 4) MENU_S32(g, o) = 0;
    MENU_S32(g, 0x34) = 0;
    MENU_S32(g, 0x30) = 0;
    MENU_S32(g, 0x3C) = 0;
    MENU_S32(g, 0x40) = -1;
    MENU_S32(g, 0x44) = 0x10;
    MENU_S32(g, 0x48) = 4;
    MENU_S32(g, 0x4C) = 0;
    MENU_S32(g, 0x50) = 1;
    MENU_S32(g, 0x54) = 0x64;
    MENU_S32(g, 0x58) = 0;
    for (o = 0x60; o <= 0x78; o += 4) MENU_S32(g, o) = 0;
    for (o = 0xE8; o <= 0xF8; o += 4) MENU_S32(g, o) = 8;
    MENU_S32(g, 0x100) = 0x800000;
    for (o = 0x104; o <= 0x110; o += 4) MENU_S32(g, o) = 0;
    MENU_S32(g, 0x7C) = 8;
    MENU_S32(g, 0x94) = 0;
    MENU_S32(g, 0x80) = 0;
    MENU_S32(g, 0x84) = 0;
    MENU_S32(g, 0x98) = 0;
    MENU_S32(g, 0x9C) = 6;
    MENU_S32(g, 0x144) = 0;
    MENU_S32(g, 0x148) = 0;
    MENU_S32(g, 0xBC) = 0;
    MENU_S32(g, 0xC0) = 0;
    for (i = 0; i < 12; i++) fn_8004E9F0(GADDR(g + 0x14C + (u32)i * 0x2BC), (u32)i, x);
    for (o = 0x221C; o <= 0x224C; o += 4) MENU_S32(g, o) = 0;
    MENU_S32(g, 0x2268) = 0;
    for (o = 0x226C; o <= 0x22FC; o += 4) MENU_S32(g, o) = -1;
    for (o = 0x2308; o <= 0x2324; o += 4) MENU_S32(g, o) = -1;
    for (o = 0x2250; o <= 0x2264; o += 4) MENU_S32(g, o) = 0;
}


/* RKO (15/10/26 21:07) — T5.66: fn_80034808 (alcanzada en la ejecución larga con lo de T5.66, desde fn_8005466C),
 * desde el asm: envoltorio de fn_80112F00(c, 0, a, st, f) (code_8010a6ac.c). */
void fn_80112F00(void* c, s32 k, s32 a, gs32* st, void* f);
void fn_80034808(u8* c, s32 a, gs32* st, void* f);
void fn_80034808(u8* c, s32 a, gs32* st, void* f) {
    fn_80112F00(c, 0, a, st, f);
}


/* RKO (16/10/26 14:48) — T5.67: árbitro del combate (trabajo «hilos»), desde el asm de GNT4. fn_8003741C es el 0x1F/01
 * de la VM (seq9.c) y llama cada frame a fn_800367B4 con el estado del combate st (+0x0 flags, +0x8 tipo, +0x10 ganadores
 * por bit de equipo, +0x14 tiempo restante, +0x18 frames). Listas de equipo: lbl_802261C8[4] → centinela, +0xC primer
 * nodo; nodo +0x0 personaje, +0xC siguiente; personaje +0x0 flags (0x10 = caído, 0x01000000 = acompañante), +0x260
 * vida, +0x27C vida máxima, +0x34 ficha de jugador. GameCfg (lbl_802261D8) +0x14C + i·0x2BC = ficha del jugador i. */
#include "guest/ppcfp.h"
#include "guest/ppcint.h"

extern gu32 lbl_802261C8[4];        /* centinelas de las 4 listas de equipo */
extern gf32 lbl_80278728;           /* 0.0f */

#define HL_U32(a, o) MENU_U32(DP(u8, (a)), o) /* palabra de consola en la dirección a + o */

s32 fn_8004F234(s32 x);
s32 fn_8004F460(s32 x);
void fn_8002E03C(s32 a, s32 v);
s32 fn_800E3100(void* st, void* v);
s32 fn_800E26B0(void* st, void* b);
s32 fn_800E2E1C(void* st, void* b);
s32 fn_8005114C(u8* c, u32 mode);
s32 fn_80029B10(s32 team);
void stats_update_fastest_win_time(s32 t);
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
s32 fn_800367B4(u8* st);
void fn_80037494(u8* st);
s32 fn_8003741C(u32 a, u32 b);
s32 fn_80037414(u32 a, u32 b);

/* ¿tiene el equipo algún miembro con (flags & 0x18) == 0? (sin mirar 0x01000000) */
static s32 hl_team_alive(u32 head) {
    u32 n;

    for (n = HL_U32(head, 0xC); n != 0; n = HL_U32(n, 0xC)) {
        if ((HL_U32(HL_U32(n, 0x0), 0x0) & 0x18) == 0) return 1;
    }
    return 0;
}

/* 1 si todos los miembros sin 0x01000000 llevan 0x10 (lista vacía: 1) */
static s32 hl_team_dead(u32 head) {
    u32 n;
    s32 tot = 0, dead = 0;

    for (n = HL_U32(head, 0xC); n != 0; n = HL_U32(n, 0xC)) {
        u32 f = HL_U32(HL_U32(n, 0x0), 0x0);

        if (f & 0x01000000) continue;
        tot++;
        if (f & 0x10) dead++;
    }
    return dead == tot;
}

/* 1 si todos los miembros sin 0x01000000 llevan 0x10 o no llevan el bit 0 */
static s32 hl_team_out(u32 head) {
    u32 n;
    s32 tot = 0, out = 0;

    for (n = HL_U32(head, 0xC); n != 0; n = HL_U32(n, 0xC)) {
        u32 f = HL_U32(HL_U32(n, 0x0), 0x0);

        if (f & 0x01000000) continue;
        tot++;
        if ((f & 0x10) || !(f & 1)) out++;
    }
    return out == tot;
}

/* golpes de las fichas 0-3 según los bits 0x10-0x80 de st+0x0 (cada uno sin los otros tres): +0x84 y +0x88 */
static void hl_hits(u8* st, u8* g) {
    u32 f = MENU_U32(st, 0x0);

    if ((f & 0x10) && !(f & 0xE0)) {
        MENU_U32(g, 0x1D4) += 1;
        MENU_U32(g, 0x1D0) += 1;
    }
    f = MENU_U32(st, 0x0);
    if ((f & 0x20) && !(f & 0xD0)) {
        MENU_U32(g, 0x490) += 1;
        MENU_U32(g, 0x48C) += 1;
    }
    f = MENU_U32(st, 0x0);
    if ((f & 0x40) && !(f & 0xB0)) {
        MENU_U32(g, 0x74C) += 1;
        MENU_U32(g, 0x748) += 1;
    }
    f = MENU_U32(st, 0x0);
    if ((f & 0x80) && !(f & 0x70)) {
        MENU_U32(g, 0xA08) += 1;
        MENU_U32(g, 0xA04) += 1;
    }
}

/* gana un solo equipo por KO: st+0x0 sin 0x800 y con 0x400, st+0x10 = bit; récord de tiempo si fn_80029B10(team) */
static void hl_win(u8* st, u32 bit, s32 team) {
    MENU_U32(st, 0x0) = MENU_U32(st, 0x0) & ~0x800u;
    MENU_U32(st, 0x0) = MENU_U32(st, 0x0) | 0x400;
    MENU_U32(st, 0x10) = bit;
    if (fn_80029B10(team) != 0) stats_update_fastest_win_time(MENU_S32(st, 0x14));
}

/* árbitro por frame. Con más de un equipo vivo (y sin fn_8004F234/fn_8004F460), el reloj (fn_80037494); en los modos 2 y
 * 4, la cuenta atrás de GameCfg+0x74 (al llegar a 0: +0x0 |= 0x401 y fn_8002E03C(1, 0)); si no, en esos modos y en 8, 9,
 * 18, 21, 27 y 28, los golpes (hl_hits). Tiempo agotado (st+0x14 = 0): puntuación por equipo = media de (máx − vida) /
 * máx de sus miembros (todos sin 0x01000000 con GameCfg+0x8 & 0x40000000; si no, solo los que llevan el bit 0; a cada
 * uno le pone 0x8), fn_800E3100 y, si no decide, gana el máximo (fcmpu: con NaN puede no ganar nadie) → 5. Con tiempo:
 * equipos caídos, fn_800E26B0 (modo 0x12) o fn_800E2E1C; si no deciden, todos caídos (0x200, ganadores = st+0x0 bits
 * 25-28) o uno solo en pie (0x400). Al final quita 0x02000000 << t a cada equipo t caído y suma su +0x74. Devuelve el
 * resultado (5 = combate decidido, -1 = sigue). */
s32 fn_800367B4(u8* st) {
    u8* g = lbl_802261D8;
    s32 r;
    s32 t;

    if (fn_8004F234(0) == 0 && fn_8004F460(0) == 0) {
        s32 alive = 0;

        for (t = 0; t < 4; t++) alive += hl_team_alive(lbl_802261C8[t].v);
        if (alive > 1) fn_80037494(st);
    }
    switch (MENU_U32(g, 0x14)) {
    case 2:
    case 4: {
        u32 f8 = MENU_U32(g, 0x8);
        u32 f3c;
        s32 lim;

        if (!(f8 & 0x20) && (f8 & 0x20000000)) {
            f3c = MENU_U32(g, 0x3C);
            if (!(f3c & 0x40000000) && (f3c & 0x100)) {
                lim = MENU_S32(g, 0x78);
                if (MENU_S32(g, 0x84) >= lim && MENU_S32(g, 0x74) >= 0) {
                    MENU_S32(g, 0x74) = MENU_S32(g, 0x74) - 1;
                    if (lim == 8) MENU_S32(g, 0x74) = 0;
                    if (MENU_S32(g, 0x84) > MENU_S32(g, 0x78)) MENU_S32(g, 0x74) = 0;
                    if (MENU_S32(g, 0x74) == 0) {
                        MENU_U32(g, 0x0) = MENU_U32(g, 0x0) | 0x401;
                        fn_8002E03C(1, 0);
                        MENU_S32(g, 0x74) = -1;
                        break;
                    }
                }
            }
        }
        hl_hits(st, g);
        break;
    }
    case 8:
    case 9:
    case 18:
    case 21:
    case 27:
    case 28:
        hl_hits(st, g);
        break;
    default:
        break;
    }

    if (MENU_S32(st, 0x14) == 0) {
        gf32 sc[4];             /* puntuación por equipo (big-endian: la lee fn_800E3100) */
        s32 nteam = 0;
        f32 mx;

        for (t = 0; t < 4; t++) {
            u32 n = HL_U32(lbl_802261C8[t].v, 0xC);
            s32 cnt = 0;

            sc[t].v = lbl_80278728.v;
            if (n != 0) nteam++;
            for (; n != 0; n = HL_U32(n, 0xC)) {
                u8* c = DP(u8, HL_U32(n, 0x0));
                u32 fl = MENU_U32(c, 0x0);
                s32 cur, max;

                if (MENU_U32(g, 0x8) & 0x40000000) {
                    if (fl & 0x01000000) continue;
                } else {
                    if (!(fl & 1) || (fl & 0x01000000)) continue;
                }
                MENU_U32(c, 0x0) = fl | 8;
                c = DP(u8, HL_U32(n, 0x0));
                cur = MENU_S32(c, 0x260);
                if (cur == -1) cur = MENU_S32(c, 0x27C);
                max = MENU_S32(c, 0x27C);
                cnt++;
                sc[t].v = PPC_FADDS(sc[t].v, PPC_FDIVS((f32)(s32)((u32)max - (u32)cur), (f32)max));
            }
            if (cnt != 0) sc[t].v = PPC_FDIVS(sc[t].v, (f32)cnt);
        }
        mx = sc[0].v;
        if (mx < sc[1].v) mx = sc[1].v; /* fcmpo + bge: solo si es menor */
        if (mx < sc[2].v) mx = sc[2].v;
        if (mx < sc[3].v) mx = sc[3].v;
        r = fn_800E3100(st, (void*)sc);
        if (r == -1) {
            s32 nb = 0;

            MENU_U32(st, 0x10) = 0;
            if (mx == sc[0].v) {
                MENU_U32(st, 0x10) = MENU_U32(st, 0x10) | 1;
                nb = 1;
            }
            if (mx == sc[1].v) {
                MENU_U32(st, 0x10) = MENU_U32(st, 0x10) | 2;
                nb++;
            }
            if (mx == sc[2].v) {
                MENU_U32(st, 0x10) = MENU_U32(st, 0x10) | 4;
                nb++;
            }
            if (mx == sc[3].v) {
                MENU_U32(st, 0x10) = MENU_U32(st, 0x10) | 8;
                nb++;
            }
            MENU_U32(st, 0x0) = MENU_U32(st, 0x0) | 0x800;
            if (nb == nteam) {
                MENU_U32(st, 0x0) = MENU_U32(st, 0x0) | 0x100;
            } else {
                MENU_U32(st, 0x0) = MENU_U32(st, 0x0) | 0x400;
            }
            r = 5;
        }
    } else {
        gs32 dead[4];           /* big-endian: lo leen fn_800E26B0/fn_800E2E1C */

        if (MENU_U32(g, 0x8) & 0x40000000) {
            for (t = 0; t < 4; t++) dead[t].v = hl_team_dead(lbl_802261C8[t].v);
        } else {
            for (t = 0; t < 4; t++) dead[t].v = hl_team_out(lbl_802261C8[t].v);
        }
        if (MENU_U32(g, 0x8) & 0x40000000) {
            if (dead[0].v == 0) {
                u8* c = DP(u8, MENU_U32(g, 0x180));

                if ((!(MENU_U32(c, 0x140) & 0x01000000) || (MENU_U32(c, 0x130) & 2)) && MENU_S32(c, 0x260) < 0) {
                    MENU_S32(g, 0x1DC) = 0;
                    fn_8005114C(c, 1);
                    MENU_U32(g, 0x1E0) += 1;
                    MENU_U32(g, 0x1C0) += 1;
                }
            }
            if (dead[1].v == 0) {
                u8* c = DP(u8, MENU_U32(g, 0x43C));

                if ((!(MENU_U32(c, 0x140) & 0x01000000) || (MENU_U32(c, 0x130) & 2)) && MENU_S32(c, 0x260) < 0) {
                    MENU_S32(g, 0x498) = 0;
                    fn_8005114C(c, 1);
                    MENU_U32(g, 0x49C) += 1;
                    MENU_U32(g, 0x47C) += 1;
                }
            }
        }
        if (MENU_S32(g, 0x14) == 0x12) {
            r = fn_800E26B0(st, (void*)dead);
        } else {
            r = fn_800E2E1C(st, (void*)dead);
            if (r == -1) {
                s32 d0 = dead[0].v, d1 = dead[1].v, d2 = dead[2].v, d3 = dead[3].v;

                if (d0 != 0 && d1 != 0 && d2 != 0 && d3 != 0) {
                    r = 5;
                    MENU_U32(st, 0x0) = MENU_U32(st, 0x0) & ~0x800u;
                    MENU_U32(st, 0x0) = MENU_U32(st, 0x0) | 0x200;
                    MENU_U32(st, 0x10) = (MENU_U32(st, 0x0) >> 25) & 0xF;
                } else if (d0 == 0 && d1 != 0 && d2 != 0 && d3 != 0) {
                    r = 5;
                    hl_win(st, 1, 0);
                } else if (d1 == 0 && d0 != 0 && d2 != 0 && d3 != 0) {
                    r = 5;
                    hl_win(st, 2, 1);
                } else if (d2 == 0 && d0 != 0 && d1 != 0 && d3 != 0) {
                    r = 5;
                    hl_win(st, 4, 2);
                } else if (d3 == 0 && d0 != 0 && d1 != 0 && d2 != 0) {
                    r = 5;
                    hl_win(st, 8, 3);
                }
            }
        }
    }

    {
        s32 dd[4];

        for (t = 0; t < 4; t++) dd[t] = hl_team_dead(lbl_802261C8[t].v);
        if (dd[0] != 0) {
            MENU_U32(st, 0x0) = MENU_U32(st, 0x0) & ~0x02000000u;
            MENU_U32(g, 0x1C0) += 1;
        }
        if (dd[1] != 0) {
            MENU_U32(st, 0x0) = MENU_U32(st, 0x0) & ~0x04000000u;
            MENU_U32(g, 0x47C) += 1;
        }
        if (dd[2] != 0) {
            MENU_U32(st, 0x0) = MENU_U32(st, 0x0) & ~0x08000000u;
            MENU_U32(g, 0x738) += 1;
        }
        if (dd[3] != 0) {
            MENU_U32(st, 0x0) = MENU_U32(st, 0x0) & ~0x10000000u;
            MENU_U32(g, 0x9F4) += 1;
        }
    }
    return r;
}

/* 0x1F/08: devuelve 0 */
s32 fn_80037414(u32 a, u32 b) {
    (void)a, (void)b;
    return 0;
}

/* 0x1F/01: según st+0x8, 3-4 → fn_800367B4(st); 6 → fn_800367B4(st) y -1; el resto, -1. b no se lee */
s32 fn_8003741C(u32 a, u32 b) {
    u8* st = DP(u8, a);
    s32 k = MENU_S32(st, 0x8);

    (void)b;
    if (k == 3 || k == 4) return fn_800367B4(st);
    if (k == 6) fn_800367B4(st);
    return -1;
}

/* reloj: si st+0x14 no es 0, lo baja; a 0, sonido 3; con menos de 10 s y segundo exacto, sonido 7; nunca por debajo de
 * -1. Siempre st+0x18 += 1 */
void fn_80037494(u8* st) {
    s32 t;

    if (MENU_S32(st, 0x14) != 0) {
        MENU_U32(st, 0x14) = MENU_U32(st, 0x14) - 1;
        t = MENU_S32(st, 0x14);
        if (t == 0) {
            sound_queue_add(0x300, 3, 0x7F00, 0, 0);
        } else if (t / 60 < 10 && t % 60 == 0) {
            sound_queue_add(0x300, 7, 0x7F00, 0, 0);
        }
        if (MENU_S32(st, 0x14) < -1) MENU_S32(st, 0x14) = -1;
    }
    MENU_U32(st, 0x18) += 1;
}

/* RKO (16/10/26 14:56) — T5.67: preparación del combate (trabajo «hilos»), desde el asm de GNT4: vida inicial por modo,
 * marcadores de las fichas y recuento por equipos. */
#define MENU_S16(b, o) (((gs16*)((u8*)(b) + (o)))->v)

extern u8 lbl_802233A8[];           /* MenuCursor (0x84 B) */
extern u8 lbl_802231E8[];           /* partida (GAME_InitSave) */

void fn_8004E8F4(u8* pl);
void fn_8005AC08(void);
void fn_800593FC(void);
void fn_800CE79C(u32 m);
void fn_800CE7AC(u32 m);
void fn_800342CC(u8* p);
void fn_800345E4(u8* save);
void fn_80033CD0(s32 x);
void fn_80033F80(s32 x);
void fn_80034320(void* save);
void fn_800343F0(void);

/* fn_800345E4 con el r5 que trae el llamador: en los modos 12, 13 y 26 y en los demás que no son 8-9, 18, 21-24, 27-28,
 * si save+0x190 no está en 0-3, el asm guarda ese r5 sin tocar (basura del llamador). fn_80033F80 lo llega con
 * lbl_802261D8@ha (lis r5); fuera de ahí el port usa 0 (en el juego save+0x190 es 0-3). */
static void hl_hp_base(u8* save, u32 v) {
    u8* g = lbl_802261D8;

    switch (MENU_S32(g, 0x14)) {
    case 8:
    case 9:
    case 18:
    case 21:
    case 22:
    case 27:
    case 28:
        v = 100;
        break;
    case 23:
    case 24:
        v = 100;
        break;
    case 12:
    case 13:
    case 26:
        switch (MENU_S16(save, 0x190)) {
        case 0:
        case 1:
        case 2:
        case 3:
            v = 100;
            break;
        }
        break;
    default:
        switch (MENU_S16(save, 0x190)) {
        case 0:
            v = 125;
            break;
        case 1:
            v = 100;
            break;
        case 2:
            v = 75;
            break;
        case 3:
            v = 50;
            break;
        }
        break;
    }
    MENU_U32(g, 0x54) = v;
    MENU_S16(g, 0x184) = (s16)v;
    MENU_S16(g, 0x440) = (s16)v;
    MENU_S16(g, 0x6FC) = (s16)v;
    MENU_S16(g, 0x9B8) = (s16)v;
}

/* vida inicial (GameCfg+0x54 y +0x38 de las fichas 0-3) según el modo y save+0x190 (125/100/75/50) */
void fn_800345E4(u8* save) {
    hl_hp_base(save, 0);
}

/* valores de partida desde el MenuCursor p: +0x98, +0x28 de las fichas 0-3 (s32) y su +0x38 (s16) */
void fn_800342CC(u8* p) {
    u8* g = lbl_802261D8;

    MENU_S32(g, 0x98) = MENU_S16(p, 0x34);
    MENU_S32(g, 0x174) = MENU_S16(p, 0xC);
    MENU_S32(g, 0x430) = MENU_S16(p, 0xE);
    MENU_S32(g, 0x6EC) = MENU_S16(p, 0x10);
    MENU_S32(g, 0x9A8) = MENU_S16(p, 0x12);
    MENU_S16(g, 0x184) = MENU_S16(p, 0x46);
    MENU_S16(g, 0x440) = MENU_S16(p, 0x48);
    MENU_S16(g, 0x6FC) = MENU_S16(p, 0x4A);
    MENU_S16(g, 0x9B8) = MENU_S16(p, 0x4C);
}

/* opciones guardadas → GameCfg (+0xA4-0xB8 y +0x28 de las fichas 0-3), vida inicial y bits 0x24 de lbl_802772E8 según
 * save+0x19A (0: 0x24, 1: 0x20, 2: 0x4, otro: ninguno) */
void fn_80034320(void* save) {
    u8* g = lbl_802261D8;
    u8* s = save;

    MENU_S32(g, 0xAC) = MENU_S16(s, 0x196);
    MENU_S32(g, 0xA4) = MENU_S16(s, 0x192);
    MENU_S32(g, 0xA8) = MENU_S16(s, 0x194);
    MENU_S32(g, 0xB0) = MENU_S16(s, 0x19A);
    MENU_S32(g, 0xB4) = MENU_S16(s, 0x19C);
    MENU_S32(g, 0xB8) = MENU_S16(s, 0x19E);
    MENU_S32(g, 0x174) = MENU_S16(s, 0x1A0);
    MENU_S32(g, 0x430) = MENU_S16(s, 0x1A2);
    MENU_S32(g, 0x6EC) = MENU_S16(s, 0x1A4);
    MENU_S32(g, 0x9A8) = MENU_S16(s, 0x1A6);
    fn_800345E4(s);
    fn_800CE79C(0x24);
    switch (MENU_S16(s, 0x19A)) {
    case 0:
        fn_800CE7AC(0x24);
        break;
    case 1:
        fn_800CE7AC(0x20);
        break;
    case 2:
        fn_800CE7AC(4);
        break;
    default:
        break;
    }
}

/* marcadores de combate: vida inicial (con lbl_802261D8@ha en r5, como el asm), sin GameCfg+0x8 & 0x20 si x != 1,
 * +0xBC/+0xC0 = 0 y, en las 12 fichas, +0x94 = 0 y los s16 de +0x3A-0x4C salvo +0x40 a 0 */
void fn_80033F80(s32 x) {
    u8* g = lbl_802261D8;
    s32 i;

    hl_hp_base(lbl_802231E8, (GADDR(lbl_802261D8) + 0x8000) & 0xFFFF0000u);
    if (x != 1) MENU_U32(g, 0x8) = MENU_U32(g, 0x8) & ~0x20u;
    MENU_S32(g, 0xBC) = 0;
    MENU_S32(g, 0xC0) = 0;
    for (i = 0; i < 12; i++) {
        u8* p = g + i * 0x2BC;

        MENU_S32(p, 0x1E0) = 0;
        MENU_S16(p, 0x186) = 0;
        MENU_S16(p, 0x188) = 0;
        MENU_S16(p, 0x18A) = 0;
        MENU_S16(p, 0x18E) = 0;
        MENU_S16(p, 0x190) = 0;
        MENU_S16(p, 0x192) = 0;
        MENU_S16(p, 0x194) = 0;
        MENU_S16(p, 0x196) = 0;
        MENU_S16(p, 0x198) = 0;
    }
}

/* inicio de combate: en la escena 0xB, valores del MenuCursor (fn_800342CC); GameCfg+0xA4 (1 o 2 según el modo, 20 lo
 * limita a 2), +0xAC (5/3 según lbl_802231E8+0x198, o 3), vida 100 en los modos 8-9, 18, 21-24, 26-27; contadores a 0,
 * fn_8004E8F4 de las GameCfg+0x9C fichas, huecos de personaje a 0, fn_80033F80(0), fn_8005AC08, fn_800593FC, +0x2250-0x2260
 * a 0 y +0x50 &= 0xF */
void fn_80033CD0(s32 x) {
    u8* g = lbl_802261D8;
    s32 i;
    u32 o;
    u32 v50;

    (void)x; /* el asm lo deja en r3 para fn_8005AC08, que no lo lee */
    if (MENU_S32(lbl_8022342C, 0x44) == 0xB) fn_800342CC(lbl_802233A8);
    switch (MENU_S32(g, 0x14)) {
    case 9:
        MENU_S32(g, 0xA4) = 2;
        break;
    case 4:
    case 8:
    case 11:
    case 12:
    case 13:
    case 18:
    case 21:
    case 22:
    case 23:
    case 24:
    case 26:
    case 27:
    case 28:
        MENU_S32(g, 0xA4) = 1;
        break;
    case 20:
        if (MENU_S32(g, 0xA4) > 2) MENU_S32(g, 0xA4) = 2;
        break;
    default:
        break;
    }
    switch (MENU_S32(g, 0x14)) {
    case 4:
    case 11:
    case 12:
    case 13:
    case 26:
        if (MENU_S16(lbl_802231E8, 0x198) == 0) {
            MENU_S32(g, 0xAC) = 5;
        } else {
            MENU_S32(g, 0xAC) = 3;
        }
        break;
    case 6:
    case 7:
        MENU_S32(g, 0xAC) = 3;
        break;
    default:
        break;
    }
    switch (MENU_S32(g, 0x14)) {
    case 8:
    case 9:
    case 18:
    case 21:
    case 22:
    case 23:
    case 24:
    case 26:
    case 27:
        MENU_S16(g, 0x9B8) = 100;
        MENU_S16(g, 0x6FC) = 100;
        MENU_S16(g, 0x440) = 100;
        MENU_S16(g, 0x184) = 100;
        break;
    default:
        break;
    }
    MENU_S32(g, 0x94) = 0;
    MENU_S32(g, 0x80) = 0;
    MENU_S32(g, 0x84) = 0;
    MENU_S32(g, 0x98) = 0;
    MENU_S32(g, 0x144) = 0;
    MENU_S32(g, 0x148) = 0;
    MENU_S32(g, 0xBC) = 0;
    MENU_S32(g, 0xC0) = 0;
    for (i = 0; i < MENU_S32(g, 0x9C); i++) fn_8004E8F4(DP(u8, GADDR(g) + 0x14C + (u32)i * 0x2BC));
    for (o = 0x2220; o <= 0x224C; o += 4) MENU_S32(g, o) = 0;
    fn_80033F80(0);
    fn_8005AC08();
    fn_800593FC();
    v50 = MENU_U32(g, 0x50);
    for (o = 0x2250; o <= 0x2260; o += 4) MENU_S32(g, o) = 0;
    MENU_U32(g, 0x50) = v50 & 0xF;
}

/* 0x0F de seq5: vida de las fichas 0-3 según el tamaño del equipo más grande (mx) y si comparten equipo: 1 → 100;
 * 2 → 150 solo / 85 acompañado; 3 → 200 / 70; otro, sin cambios. Equipo = +0x2B0 de cada ficha; fuera de 0-3 el asm
 * incrementa una palabra de su pila (en el juego siempre es 0-3): el port lo ignora */
void fn_800343F0(void) {
    u8* g = lbl_802261D8;
    s32 cnt[4];
    s32 mx;
    s32 i, j;

    cnt[0] = cnt[1] = cnt[2] = cnt[3] = 0;
    for (j = 0; j < 4; j++) {
        u32 k = MENU_U32(g, 0x3FC + j * 0x2BC);

        if (k < 4) cnt[k]++;
    }
    mx = cnt[0];
    if (mx < cnt[1]) mx = cnt[1];
    if (mx < cnt[2]) mx = cnt[2];
    if (mx < cnt[3]) mx = cnt[3];
    for (i = 0; i < 4; i++) {
        u8* p = g + i * 0x2BC;
        s32 same = 0;

        for (j = 0; j < 4; j++) {
            if (j != i && MENU_S32(p, 0x3FC) == MENU_S32(g, 0x3FC + j * 0x2BC)) same++;
        }
        switch (mx) {
        case 1:
            MENU_S16(p, 0x184) = 100;
            break;
        case 2:
            MENU_S16(p, 0x184) = same == 0 ? 150 : 85;
            break;
        case 3:
            MENU_S16(p, 0x184) = same == 0 ? 200 : 70;
            break;
        default:
            break;
        }
    }
}

/* RKO (16/10/26 15:02) — T5.67: resultados del combate (trabajo «hilos»), desde el asm de GNT4: los 0x1F/02-05 y /09 de
 * la VM (seq9.c) reparten victorias (+0x28) y derrotas (+0x2C) de los personajes, rachas y marcas de las fichas de
 * jugador (personaje +0x34: +0x50 mejor racha, +0x54 racha, +0x58/+0x5C/+0x60/+0x64/+0x6C contadores, +0x84/+0x88
 * puntos) y la vida restante de cada ficha (+0x3A). */
s32 fn_8002DB54(void);
void fn_8005A9A4(s32 x);
void fn_8004DB7C(u32 a, u32 b);
void fn_8001B888(u8* pl, s32 lost);
void fn_8001B924(u8* pl, s32 lost);
void fn_8002D7A0(u8* pl, s32 x);
void fn_8002D95C(void);
int fn_8002B6D8(void);
u32 HSD_Rand(void);
void fn_80035F14(u8* st, u8* c, s32 mode);
void fn_800354F0(void* st, u32 head);
void fn_800355E8(void* st, u32 head, s32 x);
void fn_80035764(void* st, u32 head, s32 x);
void fn_800360E8(void* st, u32 b);
s32 fn_80034CAC(u32 a, u32 b);
s32 fn_80035964(u32 a, u32 b);
s32 fn_800359BC(u32 a, u32 b);
s32 fn_80035A44(u32 a, u32 b);
s32 fn_800360EC(u32 a, u32 b);

/* modos con rival «de verdad» (2-4, 9, 0x12, 0x1B, 0x1C): el resultado pasa por fn_8005A9A4 o fn_8004DB7C */
static s32 hl_mode_rival(s32 m) {
    return (m >= 2 && m < 5) || m == 9 || m == 0x12 || m == 0x1B || m == 0x1C;
}

/* vida restante de la ficha del personaje c (GameCfg+0x14C + c+0x18·0x2BC) al acabar: en los modos 8, 21, 23 y 24
 * (mode 0) +0x3A = vida acotada a [0, máx) menos máx·t/3600/2 (t = st+0x14 acotado a [0, 3600]); en el 26 (mode 0, sin
 * 0x01000000) lo mismo en el s16 +0x42 + 2·c+0x9F8 con t ≤ 10800, +0x3C = 0 y +0x48 + 2·k = c+0x28C; si no, +0x3C = 0
 * y +0x3E = c+0x28C */
void fn_80035F14(u8* st, u8* c, s32 mode) {
    u8* g = lbl_802261D8;
    s32 t = MENU_S32(st, 0x14);
    u32 pla = GADDR(g) + 0x14C + MENU_U32(c, 0x18) * 0x2BC;
    u8* pl;
    s32 v, mx;

    switch (MENU_S32(g, 0x14)) {
    case 8:
    case 21:
    case 23:
    case 24:
        if (mode != 0) break;
        pl = DP(u8, pla);
        if (t < 0) t = 0;
        MENU_S16(pl, 0x3A) = (s16)MENU_S32(c, 0x260);
        v = MENU_S16(pl, 0x3A);
        mx = MENU_S32(c, 0x27C);
        if (v >= mx || v < 0) MENU_S16(pl, 0x3A) = (s16)(mx - 1);
        if (t > 0xE10 || t < 0) t = 0xE10;
        mx = MENU_S32(c, 0x27C);
        v = MENU_S16(pl, 0x3A);
        MENU_S16(pl, 0x3A) = (s16)(v - (s32)((u32)mx * (u32)t) / 3600 / 2);
        if (MENU_S16(pl, 0x3A) < 0) MENU_S16(pl, 0x3A) = 0;
        break;
    case 26: {
        u32 k;
        u8* e;

        if (mode != 0) break;
        k = MENU_U32(c, 0x9F8);
        if (MENU_U32(c, 0x0) & 0x01000000) return;
        if (t < 0) t = 0;
        e = DP(u8, pla + (k << 1));
        MENU_S16(e, 0x42) = (s16)MENU_S32(c, 0x260);
        v = MENU_S16(e, 0x42);
        mx = MENU_S32(c, 0x27C);
        if (v >= mx || v < 0) MENU_S16(e, 0x42) = (s16)(mx - 1);
        if (t > 0x2A30 || t < 0) t = 0x2A30;
        mx = MENU_S32(c, 0x27C);
        v = MENU_S16(e, 0x42);
        MENU_S16(e, 0x42) = (s16)(v - (s32)((u32)mx * (u32)t) / 10800 / 2);
        if (MENU_S16(e, 0x42) < 0) MENU_S16(e, 0x42) = 0;
        pl = DP(u8, pla);
        MENU_S16(pl, 0x3C) = 0;
        MENU_S16(e, 0x48) = (s16)MENU_U32(c, 0x28C);
        return;
    }
    default:
        break;
    }
    pl = DP(u8, pla);
    MENU_S16(pl, 0x3C) = 0;
    MENU_S16(pl, 0x3E) = (s16)MENU_U32(c, 0x28C);
}

/* equipo ganador del desempate (st no se lee): en los modos ≠ 10/11, cada miembro sin 0x01000000 con ficha: resultado
 * de rival (modos de hl_mode_rival) y ficha+0x5C += 1 */
void fn_800354F0(void* st, u32 head) {
    u8* g = lbl_802261D8;
    u32 n;

    (void)st;
    if (MENU_S32(g, 0x14) == 10 || MENU_S32(g, 0x14) == 11) return;
    for (n = HL_U32(head, 0xC); n != 0; n = HL_U32(n, 0xC)) {
        u8* c = DP(u8, HL_U32(n, 0x0));
        u32 pla;

        if (MENU_U32(c, 0x0) & 0x01000000) continue;
        pla = MENU_U32(c, 0x34);
        if (pla == 0) continue;
        if (hl_mode_rival(MENU_S32(g, 0x14))) {
            if (fn_8002DB54() != 0) {
                fn_8005A9A4(0);
            } else {
                fn_8004DB7C(pla, 0);
            }
        }
        MENU_U32(DP(u8, pla), 0x5C) += 1;
    }
}

/* equipo perdedor (st no se lee): en los modos ≠ 10/11, cada miembro sin 0x01000000 con ficha: +0x84 -= +0x88 si
 * fn_8002DB54, +0x88 = 0; x = 0: fn_8004DB7C(ficha, 1) en los modos 2 y 4 y racha +0x54 = 0; x ≠ 0: resultado de rival;
 * +0x58 += 1 y fn_8001B888(ficha, x) */
void fn_800355E8(void* st, u32 head, s32 x) {
    u8* g = lbl_802261D8;
    u32 n;

    (void)st;
    if (MENU_S32(g, 0x14) == 10 || MENU_S32(g, 0x14) == 11) return;
    for (n = HL_U32(head, 0xC); n != 0; n = HL_U32(n, 0xC)) {
        u8* c = DP(u8, HL_U32(n, 0x0));
        u32 pla;
        u8* pl;

        if (MENU_U32(c, 0x0) & 0x01000000) continue;
        pla = MENU_U32(c, 0x34);
        if (pla == 0) continue;
        pl = DP(u8, pla);
        if (fn_8002DB54() != 0) MENU_U32(pl, 0x84) = MENU_U32(pl, 0x84) - MENU_U32(pl, 0x88);
        MENU_S32(pl, 0x88) = 0;
        if (x == 0) {
            if (MENU_S32(g, 0x14) == 2) fn_8004DB7C(pla, 1);
            if (MENU_S32(g, 0x14) == 4) fn_8004DB7C(pla, 1);
            MENU_S32(pl, 0x54) = 0;
        } else if (hl_mode_rival(MENU_S32(g, 0x14))) {
            if (fn_8002DB54() != 0) {
                fn_8005A9A4(0);
            } else {
                fn_8004DB7C(pla, 0);
            }
        }
        MENU_U32(pl, 0x58) += 1;
        fn_8001B888(pl, x);
    }
}

/* equipo ganador: en los modos ≠ 10/11, cada miembro sin 0x01000000 con ficha: +0x84 -= +0x88 si fn_8002DB54, +0x88 = 0;
 * x = 0: racha +0x54 += 1 (y +0x50 = máximo); x ≠ 0: +0x6C += 1 si el personaje tiene +0x2C, +0x60 += 1; +0x64 += 1 sin
 * GameCfg+0x8 & 0xC; fn_8001B924(ficha, x); fuera de los modos 3 y 0x17-0x19, el bit 0x4 de las fichas (fn_8002D7A0: 3
 * la primera vez, luego 2); +0x2C = +0x30. Con GameCfg+0x8 & 0x40000000, solo el primero. Después, con st+0x0 & 0x20000
 * o GameCfg+0x8 & 0x20: +0x40 (s16) de las fichas 0-1 += 1 en los modos 5, 0xC, 0x13 y 0x14, y fn_8005AC08; si no,
 * fn_8005A9A4(0).
 * El «primera vez» es r27, que el asm no inicia (stmw guarda el del llamador): el port empieza en 0. */
void fn_80035764(void* st, u32 head, s32 x) {
    u8* g = lbl_802261D8;
    u8* s = st;
    s32 m = MENU_S32(g, 0x14);
    s32 first = 0;
    u32 n;

    if (m >= 10 && m < 12) return;
    for (n = HL_U32(head, 0xC); n != 0; n = HL_U32(n, 0xC)) {
        u8* c = DP(u8, HL_U32(n, 0x0));
        u32 pla;
        u8* pl;

        if (MENU_U32(c, 0x0) & 0x01000000) continue;
        pla = MENU_U32(c, 0x34);
        if (pla == 0) continue;
        pl = DP(u8, pla);
        if (fn_8002DB54() != 0) MENU_U32(pl, 0x84) = MENU_U32(pl, 0x84) - MENU_U32(pl, 0x88);
        MENU_S32(pl, 0x88) = 0;
        if (x == 0) {
            s32 v;

            MENU_U32(pl, 0x54) += 1;
            v = MENU_S32(pl, 0x54);
            if (v > MENU_S32(pl, 0x50)) MENU_S32(pl, 0x50) = v;
        } else {
            if (MENU_U32(DP(u8, HL_U32(n, 0x0)), 0x2C) != 0) MENU_U32(pl, 0x6C) += 1;
            MENU_U32(pl, 0x60) += 1;
        }
        if (!(MENU_U32(g, 0x8) & 0xC)) MENU_U32(pl, 0x64) += 1;
        fn_8001B924(pl, x);
        m = MENU_S32(g, 0x14);
        if (!(m == 3 || (m >= 0x17 && m < 0x1A))) {
            if (first == 0) {
                fn_8002D7A0(pl, 3);
                first = 1;
            }
            fn_8002D7A0(pl, 2);
        }
        MENU_U32(pl, 0x2C) = MENU_U32(pl, 0x30);
        if (MENU_U32(g, 0x8) & 0x40000000) break;
    }
    if ((MENU_U32(s, 0x0) & 0x20000) || (MENU_U32(g, 0x8) & 0x20)) {
        m = MENU_S32(g, 0x14);
        if (m == 0xC || m == 5 || m == 0x13 || m == 0x14) {
            s16 a = MENU_S16(g, 0x18C);
            s16 b = MENU_S16(g, 0x448);

            MENU_S16(g, 0x18C) = (s16)(a + 1);
            MENU_S16(g, 0x448) = (s16)(b + 1);
        }
        fn_8005AC08();
    } else {
        fn_8005A9A4(0);
    }
}

/* fin del desempate: no hace nada (cuerpo vaciado en el original) */
void fn_800360E8(void* st, u32 b) {
    (void)st, (void)b;
}

/* 0x1F/02: reparto por rondas. Vida restante de cada personaje (fn_80035F14; mode 0 en los equipos de st+0x10); si algún
 * equipo tiene GameCfg+0xA4 rondas (+0x28 del primer personaje), el de más rondas gana (st+0x10 = bits de los empatados);
 * empate: con st+0x20 ≥ 0, st+0x20 = -1 y sigue; si no, st+0x0 |= 0x20000000 y cada equipo gana (0x10 << t en st+0x0) o
 * pierde; un ganador: st+0x0 |= 0x4000, fn_80035764 al ganador y fn_800355E8 a los demás con 0x10 << t (en los modos 3 y
 * 0x17-0x19, solo el equipo 0). Devuelve 1 (st+0x8 = 9) o 0 (st+0x8 = 8). b no se lee */
s32 fn_80034CAC(u32 a, u32 b) {
    u8* st = DP(u8, a);
    u8* g = lbl_802261D8;
    s32 t, lose, hit, mx, win, nb, m;
    s32 v[4];

    (void)b;
    for (t = 0; t < 4; t++) {
        s32 md = (MENU_U32(st, 0x10) & (1u << t)) ? 0 : 1;
        u32 n;

        for (n = HL_U32(lbl_802261C8[t].v, 0xC); n != 0; n = HL_U32(n, 0xC)) {
            fn_80035F14(st, DP(u8, HL_U32(n, 0x0)), md);
        }
    }
    lose = (MENU_U32(st, 0x0) & 0x20000) ? 0 : 1;
    {
        s32 lim = MENU_S32(g, 0xA4);

        hit = 0;
        for (t = 0; t < 4; t++) {
            u32 n = HL_U32(lbl_802261C8[t].v, 0xC);

            v[t] = 0;
            if (n != 0) {
                v[t] = MENU_S32(DP(u8, HL_U32(n, 0x0)), 0x28);
                if (v[t] >= lim) hit = 1;
            }
        }
    }
    if (hit == 0) goto none;
    mx = v[0];
    win = 0;
    if (mx < v[1]) {
        mx = v[1];
        win = 1;
    }
    if (mx < v[2]) {
        mx = v[2];
        win = 2;
    }
    if (mx < v[3]) {
        mx = v[3];
        win = 3;
    }
    MENU_U32(st, 0x10) = 0;
    nb = 0;
    if (mx == v[0]) {
        MENU_U32(st, 0x10) = MENU_U32(st, 0x10) | 1;
        nb = 1;
    }
    if (mx == v[1]) {
        MENU_U32(st, 0x10) = MENU_U32(st, 0x10) | 2;
        nb++;
    }
    if (mx == v[2]) {
        MENU_U32(st, 0x10) = MENU_U32(st, 0x10) | 4;
        nb++;
    }
    if (mx == v[3]) {
        MENU_U32(st, 0x10) = MENU_U32(st, 0x10) | 8;
        nb++;
    }
    if (nb > 1) {
        if (MENU_S32(st, 0x20) >= 0) {
            MENU_S32(st, 0x20) = -1;
            goto none;
        }
        MENU_U32(st, 0x0) = MENU_U32(st, 0x0) | 0x20000000;
        for (t = 0; t < 4; t++) {
            if (MENU_U32(st, 0x0) & (0x10u << t)) {
                fn_800354F0(st, lbl_802261C8[t].v);
            } else {
                fn_800355E8(st, lbl_802261C8[t].v, lose);
            }
        }
        MENU_S32(st, 0x8) = 9;
        return 1;
    }
    MENU_U32(st, 0x0) = MENU_U32(st, 0x0) | 0x4000;
    if (win == 0) {
        m = MENU_S32(g, 0x14);
        if (m == 3 || (m >= 0x17 && m < 0x1A)) {
            if (MENU_U32(st, 0x0) & 0x10) fn_80035764(st, lbl_802261C8[0].v, lose);
        } else {
            if (MENU_U32(st, 0x0) & 0x10) fn_80035764(st, lbl_802261C8[0].v, lose);
            if (MENU_U32(st, 0x0) & 0x20) fn_800355E8(st, lbl_802261C8[1].v, lose);
            if (MENU_U32(st, 0x0) & 0x40) fn_800355E8(st, lbl_802261C8[2].v, lose);
            if (MENU_U32(st, 0x0) & 0x80) fn_800355E8(st, lbl_802261C8[3].v, lose);
        }
    } else if (win == 1) {
        m = MENU_S32(g, 0x14);
        if (m == 3 || (m >= 0x17 && m < 0x1A)) {
            if (MENU_U32(st, 0x0) & 0x10) fn_800355E8(st, lbl_802261C8[0].v, lose);
        } else {
            if (MENU_U32(st, 0x0) & 0x20) fn_80035764(st, lbl_802261C8[1].v, lose);
            if (MENU_U32(st, 0x0) & 0x10) fn_800355E8(st, lbl_802261C8[0].v, lose);
            if (MENU_U32(st, 0x0) & 0x40) fn_800355E8(st, lbl_802261C8[2].v, lose);
            if (MENU_U32(st, 0x0) & 0x80) fn_800355E8(st, lbl_802261C8[3].v, lose);
        }
    } else if (win == 2) {
        if (MENU_U32(st, 0x0) & 0x40) fn_80035764(st, lbl_802261C8[2].v, lose);
        if (MENU_U32(st, 0x0) & 0x10) fn_800355E8(st, lbl_802261C8[0].v, lose);
        if (MENU_U32(st, 0x0) & 0x20) fn_800355E8(st, lbl_802261C8[1].v, lose);
        if (MENU_U32(st, 0x0) & 0x80) fn_800355E8(st, lbl_802261C8[3].v, lose);
    } else {
        if (MENU_U32(st, 0x0) & 0x80) fn_80035764(st, lbl_802261C8[3].v, lose);
        if (MENU_U32(st, 0x0) & 0x10) fn_800355E8(st, lbl_802261C8[0].v, lose);
        if (MENU_U32(st, 0x0) & 0x20) fn_800355E8(st, lbl_802261C8[1].v, lose);
        if (MENU_U32(st, 0x0) & 0x40) fn_800355E8(st, lbl_802261C8[2].v, lose);
    }
    MENU_S32(st, 0x8) = 9;
    return 1;
none:
    MENU_S32(st, 0x8) = 8;
    return 0;
}

/* 0x1F/03: st+0x20 += 1 si no es negativo; GameCfg+0xC0 = st+0x20, +0xBC = st+0x10; st+0x2C = 2 (≥ 0) o 3; st+0x8 = 1;
 * devuelve 0 */
s32 fn_80035964(u32 a, u32 b) {
    u8* st = DP(u8, a);
    u8* g = lbl_802261D8;
    s32 v;

    (void)b;
    v = MENU_S32(st, 0x20);
    if (v >= 0) MENU_U32(st, 0x20) = (u32)v + 1;
    v = MENU_S32(st, 0x20);
    MENU_S32(g, 0xC0) = v;
    MENU_U32(g, 0xBC) = MENU_U32(st, 0x10);
    MENU_S32(st, 0x2C) = v < 0 ? 3 : 2;
    MENU_S32(st, 0x8) = 1;
    return 0;
}

/* 0x1F/09: con st+0x0 & 0x10 / 0x20, la ficha del personaje del hueco 0 / 1 pasa +0x88 a +0x84 (+0x84 -= +0x88,
 * +0x88 = 0); fn_8002D95C; devuelve 0 */
s32 fn_800359BC(u32 a, u32 b) {
    u8* st = DP(u8, a);
    u8* g = lbl_802261D8;
    u32 c0 = MENU_U32(g, 0x2220);
    u32 c1 = MENU_U32(g, 0x2224);

    (void)b;
    if (MENU_U32(st, 0x0) & 0x10) {
        u8* pl = DP(u8, HL_U32(c0, 0x34));

        MENU_U32(pl, 0x84) = MENU_U32(pl, 0x84) - MENU_U32(pl, 0x88);
        MENU_S32(pl, 0x88) = 0;
    }
    if (MENU_U32(st, 0x0) & 0x20) {
        u8* pl = DP(u8, HL_U32(c1, 0x34));

        MENU_U32(pl, 0x84) = MENU_U32(pl, 0x84) - MENU_U32(pl, 0x88);
        MENU_S32(pl, 0x88) = 0;
    }
    fn_8002D95C();
    return 0;
}

/* +off += 1 en cada personaje de la lista del equipo con centinela head */
static void hl_add(u32 head, u32 off) {
    u32 n;

    for (n = HL_U32(head, 0xC); n != 0; n = HL_U32(n, 0xC)) MENU_U32(DP(u8, HL_U32(n, 0x0)), off) += 1;
}

/* victorias del equipo ganador (+0x28 de sus miembros); devuelve la suma de su vida (+0x260) */
static s32 hl_add_win(u32 head) {
    u32 n = HL_U32(head, 0xC);
    s32 sum = 0;

    while (n != 0) {
        u8* c = DP(u8, HL_U32(n, 0x0));

        MENU_U32(c, 0x28) += 1;
        c = DP(u8, HL_U32(n, 0x0));
        n = HL_U32(n, 0xC);
        sum += MENU_S32(c, 0x260);
    }
    return sum;
}

/* 0x1F/05: reparto de victorias. Con st+0x20 < 0, más de 2 equipos (GameCfg+0x34) y varios ganadores en st+0x10, sortea
 * uno con HSD_Rand & 1 recorriendo los equipos desde el 0 (desde el 1 en el modo 0x12); si no, ganan todos los de
 * st+0x10. Ganadores: +0x28 de sus miembros (st+0x0 |= 0x2000 si su vida suma 0); los demás, +0x2C. fn_800360E8;
 * devuelve 0 */
s32 fn_80035A44(u32 a, u32 b) {
    u8* st = DP(u8, a);
    u8* g = lbl_802261D8;
    s32 t;

    if (MENU_S32(st, 0x20) < 0 && MENU_S32(g, 0x34) > 2) {
        u32 f = MENU_U32(st, 0x10);
        s32 n = 0;

        if (f & 1) n = 1;
        if (f & 2) n++;
        if (f & 4) n++;
        if (f & 8) n++;
        if (n > 1) {
            s32 k0 = MENU_S32(g, 0x14) == 0x12 ? 1 : 0;
            s32 k = k0;
            s32 win;

            for (;;) {
                if ((MENU_U32(st, 0x10) & (1u << k)) && (HSD_Rand() & 1)) {
                    win = k;
                    break;
                }
                if (++k > 3) k = k0;
            }
            for (t = 0; t < 4; t++) {
                if (t == win) {
                    if (hl_add_win(lbl_802261C8[t].v) == 0) MENU_U32(st, 0x0) = MENU_U32(st, 0x0) | 0x2000;
                } else {
                    hl_add(lbl_802261C8[t].v, 0x2C);
                }
            }
            fn_800360E8(st, b);
            return 0;
        }
    }
    for (t = 0; t < 4; t++) {
        if (MENU_U32(st, 0x10) & (1u << t)) {
            if (hl_add_win(lbl_802261C8[t].v) == 0) MENU_U32(st, 0x0) = MENU_U32(st, 0x0) | 0x2000;
        } else {
            hl_add(lbl_802261C8[t].v, 0x2C);
        }
    }
    fn_800360E8(st, b);
    return 0;
}

/* 1 si ningún miembro sin 0x01000000 del equipo lleva el bit 0 (o no hay ninguno): el sorteo vuelve a tirar */
static s32 hl_team_nobit0(u32 head) {
    u32 n;
    s32 tot = 0, no1 = 0;

    for (n = HL_U32(head, 0xC); n != 0; n = HL_U32(n, 0xC)) {
        u32 f = HL_U32(HL_U32(n, 0x0), 0x0);

        if (f & 0x01000000) continue;
        tot++;
        if (!(f & 1)) no1++;
    }
    return no1 == tot;
}

/* el equipo t gana (+0x28 de sus miembros) y los demás pierden (+0x2C) */
static void hl_one_wins(s32 sel) {
    s32 t;

    for (t = 0; t < 4; t++) {
        if (t == sel) {
            hl_add(lbl_802261C8[t].v, 0x28);
        } else {
            hl_add(lbl_802261C8[t].v, 0x2C);
        }
    }
}

/* 0x1F/04: reparto de victorias de un combate de dos (huecos 0 y 1 de GameCfg+0x2220). Con st+0x20 ≥ 0: los equipos de
 * st+0x10 suman +0x28 y +0x2C, los demás +0x2C. Si no, con fn_8002B6D8() ≤ 2, según st+0x0: 0x40000 sorteo (HSD_Rand &
 * 0x100), 0x20000 por la racha de las fichas (+0x54) o su bit 0x4, 0x10000 gana el hueco 0 y si no el 1 (solo los dos
 * personajes). Con más jugadores, sorteo de un equipo con algún miembro con el bit 0 (en el modo 0x12, 1 + (n-1)·r/65536;
 * si no, r % n, con n = GameCfg+0x34). Devuelve 0. b no se lee */
s32 fn_800360EC(u32 a, u32 b) {
    u8* st = DP(u8, a);
    u8* g = lbl_802261D8;
    u32 c0 = MENU_U32(g, 0x2220);
    u32 c1 = MENU_U32(g, 0x2224);
    u32 pl0 = HL_U32(c0, 0x34);     /* el asm lee las dos fichas siempre */
    u32 pl1 = HL_U32(c1, 0x34);
    s32 t, sel;

    (void)b;
    if (MENU_S32(st, 0x20) >= 0) {
        for (t = 0; t < 4; t++) {
            u32 n = HL_U32(lbl_802261C8[t].v, 0xC);

            if ((MENU_S32(st, 0x10) >> t) & 1) {
                for (; n != 0; n = HL_U32(n, 0xC)) {
                    MENU_U32(DP(u8, HL_U32(n, 0x0)), 0x28) += 1;
                    MENU_U32(DP(u8, HL_U32(n, 0x0)), 0x2C) += 1;
                }
            } else {
                for (; n != 0; n = HL_U32(n, 0xC)) MENU_U32(DP(u8, HL_U32(n, 0x0)), 0x2C) += 1;
            }
        }
        return 0;
    }
    if (fn_8002B6D8() <= 2) {
        u32 f = MENU_U32(st, 0x0);

        if (f & 0x40000) {
            if (HSD_Rand() & 0x100) {
                hl_add(lbl_802261C8[0].v, 0x28);
                hl_add(lbl_802261C8[1].v, 0x2C);
            } else {
                hl_add(lbl_802261C8[1].v, 0x28);
                hl_add(lbl_802261C8[0].v, 0x2C);
            }
        } else if (f & 0x20000) {
            if (HL_U32(pl0, 0x54) != 0) {
                hl_add(lbl_802261C8[0].v, 0x28);
                hl_add(lbl_802261C8[1].v, 0x2C);
            } else if (HL_U32(pl1, 0x54) != 0) {
                hl_add(lbl_802261C8[1].v, 0x28);
                hl_add(lbl_802261C8[0].v, 0x2C);
            } else if (((gu16*)DP(u8, pl0))->v & 4) {
                hl_add(lbl_802261C8[0].v, 0x28);
                hl_add(lbl_802261C8[1].v, 0x2C);
            } else {
                hl_add(lbl_802261C8[1].v, 0x28);
                hl_add(lbl_802261C8[0].v, 0x2C);
            }
        } else if (f & 0x10000) {
            MENU_U32(DP(u8, c1), 0x2C) += 1;
            MENU_U32(DP(u8, c0), 0x28) += 1;
        } else {
            MENU_U32(DP(u8, c0), 0x2C) += 1;
            MENU_U32(DP(u8, c1), 0x28) += 1;
        }
        return 0;
    }
    if (MENU_S32(g, 0x14) == 0x12) {
        do {
            u32 r = HSD_Rand() & 0xFFFF;
            s32 n = MENU_S32(g, 0x34);

            sel = (s32)((u32)(n - 1) * r) / 65536 + 1;
        } while (hl_team_nobit0(HL_U32(GADDR(lbl_802261C8) + ((u32)sel << 2), 0x0)));
    } else {
        do {
            s32 r = (s32)HSD_Rand();

            sel = PPC_MODW(r, MENU_S32(g, 0x34));
        } while (hl_team_nobit0(HL_U32(GADDR(lbl_802261C8) + ((u32)sel << 2), 0x0)));
    }
    hl_one_wins(sel);
    return 0;
}

/* RKO (16/10/26 15:46) — T5.67: resto de la TU que alcanzan la VM y chr_obj.c (trabajo «hilos»), desde el asm de GNT4:
 * 0x1F/07 (fn_800349D8), 0x1F/0A (fn_800348E0), el mensaje 0x4000 de GameState (fn_80037634), la tarea del menú de
 * entrada (seq_init_m_entry) y unused_1-6 (blr en el original). */
#include "game/tcgseq.h"

extern char lbl_801FE6C0[];         /* .rodata: ruta del script del menú de entrada */
extern gs32 lbl_80277080;           /* .sbss: argumento de seq_init_m_entry */
void fn_8000B04C(u32 m);
void fn_8000B064(u32 m);
void fn_8000B07C(u32 m);
void fn_80037634(s32 x);
s32 seq_init_m_entry(s32 x);
s32 fn_800348E0(u32 a);
s32 fn_800349D8(u32 a, u32 b);
void unused_1(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
void unused_2(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
void unused_3(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
void unused_4(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
void unused_5(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
void unused_6(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);

/* blr en el DOL; los llamadores (code_80015200.c, depuración de golpes) les pasan seis valores que no se leen */
void unused_1(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w) {
    (void)c, (void)id, (void)t0, (void)t1, (void)t2, (void)w;
}
void unused_2(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w) {
    (void)c, (void)id, (void)t0, (void)t1, (void)t2, (void)w;
}
void unused_3(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w) {
    (void)c, (void)id, (void)t0, (void)t1, (void)t2, (void)w;
}
void unused_4(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w) {
    (void)c, (void)id, (void)t0, (void)t1, (void)t2, (void)w;
}
void unused_5(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w) {
    (void)c, (void)id, (void)t0, (void)t1, (void)t2, (void)w;
}
void unused_6(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w) {
    (void)c, (void)id, (void)t0, (void)t1, (void)t2, (void)w;
}

/* GameState+0x60 = x y mensaje 0x4000 */
void fn_80037634(s32 x) {
    MENU_S32(lbl_8022342C, 0x60) = x;
    TskSendMsg(0x4000);
}

/* script del menú de entrada (prioridad 5); lbl_80277080 = x; devuelve 0 */
s32 seq_init_m_entry(s32 x) {
    seq_init(lbl_801FE6C0, 5, 0);
    lbl_80277080.v = x;
    return 0;
}

/* 0x1F/0A: mayor +0x28 (rondas ganadas) del primer personaje de los equipos de st+0x10 (0 si ninguno) */
s32 fn_800348E0(u32 a) {
    u8* st = DP(u8, a);
    s32 mx = 0;
    s32 t;

    for (t = 0; t < 4; t++) {
        u32 n = HL_U32(lbl_802261C8[t].v, 0xC);

        if (n == 0) continue;
        if (!(MENU_U32(st, 0x10) & (1u << t))) continue;
        {
            s32 v = MENU_S32(DP(u8, HL_U32(n, 0x0)), 0x28);

            if (mx < v) mx = v;
        }
    }
    return mx;
}

/* 0x1F/07 (el hilo cede si no es 0): fin de combate según el modo. 10-11 → 0; 2-4 → 0 con fn_8002DB54, si no como el
 * resto; 6 → fn_8004DB7C(ficha 0, 0) y 1; 23-25 → b = 0: 0, si no fn_8004DB7C de las fichas 0 y 1 y 1. El resto:
 * fn_8002D95C y, sin st+0x0 & 0x20000, según b: 0 con 0x20 → fn_8004DB7C(ficha 1, 0) (salvo en los modos 2-4, 9, 18,
 * 27 y 28, que no lo llaman; 3 tampoco marca), 1 con 0x10 → fn_8004DB7C(ficha 0, 0) fuera de los modos de rival, 2-3
 * → marca. Modo 0x16 → 1; 0x12 → GameCfg+0x8 |= 2 y con b = 0 los desbloqueos de la ronda +0x84 (1-24) según la
 * dificultad lbl_802231E8+0x6 y lbl_802231E8+0x28 = la ronda (0 en 7, 11, 17 y 24) sin +0x8 & 1. Devuelve la marca
 * con st+0x0 & 0x18000; si no, la marca solo en el modo 3 */
s32 fn_800349D8(u32 a, u32 b) {
    u8* st = DP(u8, a);
    u8* g = lbl_802261D8;
    s32 bb = (s32)b;
    s32 r = 0;
    u32 m = MENU_U32(g, 0x14);

    switch (m) {
    case 10:
    case 11:
        return 0;
    case 2:
    case 3:
    case 4:
        if (fn_8002DB54() != 0) return 0;
        break;
    case 6:
        fn_8004DB7C(GADDR(g) + 0x14C, 0);
        return 1;
    case 23:
    case 24:
    case 25:
        if (bb == 0) return 0;
        fn_8004DB7C(GADDR(g) + 0x14C, 0);
        fn_8004DB7C(GADDR(g) + 0x408, 0);
        return 1;
    default:
        break;
    }
    fn_8002D95C();
    {
        u32 f = MENU_U32(st, 0x0);

        if (!(f & 0x20000)) {
            if (bb == 0) {
                if (f & 0x20) {
                    switch (MENU_U32(g, 0x14)) {
                    case 3:
                        break;
                    case 2:
                    case 4:
                    case 9:
                    case 18:
                    case 27:
                    case 28:
                        r = 1;
                        break;
                    default:
                        fn_8004DB7C(GADDR(g) + 0x408, 0);
                        r = 1;
                        break;
                    }
                }
            } else if (bb == 1) {
                if (f & 0x10) {
                    if (!hl_mode_rival(MENU_S32(g, 0x14))) fn_8004DB7C(GADDR(g) + 0x14C, 0);
                    r = 1;
                }
            } else if (bb == 2 || bb == 3) {
                r = 1;
            }
        }
    }
    m = MENU_U32(g, 0x14);
    if (m == 0x16) return 1;
    if (m == 0x12) {
        MENU_U32(g, 0x8) = MENU_U32(g, 0x8) | 2;
        if (bb == 0) {
            s32 v = MENU_S32(g, 0x84);

            if (v <= 0x18 && v > 0) {
                switch (MENU_S16(lbl_802231E8, 0x6)) {
                case 0:
                    fn_8000B07C(1u << (v - 1));
                    break;
                case 1:
                    fn_8000B064(1u << (v - 1));
                    break;
                case 2:
                    fn_8000B04C(1u << (v - 1));
                    break;
                default:
                    break;
                }
            }
            if (!(MENU_U32(g, 0x8) & 1)) {
                v = MENU_S32(g, 0x84);
                if (v == 7 || v == 11 || v == 17 || v == 24) {
                    MENU_S32(lbl_802231E8, 0x28) = 0;
                } else {
                    MENU_S32(lbl_802231E8, 0x28) = v;
                }
            }
        }
    }
    if (MENU_U32(st, 0x0) & 0x18000) return r;
    return MENU_S32(g, 0x14) == 3 ? r : 0;
}


/* RKO (30/10/26 08:23) — T5.79 (P4): fn_8003756C (0x20/08 por debug_print_group, chr_util.c), desde el asm: dos GLIB_DPrintf (la de seq.h) con el
 * estado de la escena s (lbl_801FE6D0: «flag%x mode%d step%d result%x time%d(%d:%02d)», con +0x14 en frames → segundos y
 * centésimas /60; lbl_801FE700: «stage%d round%d diffic%x wall%x / setup%d blood%x stg_p%x cam_p%x», el último por la pila).
 * El asm no lee x. */
extern u8 lbl_801FE6D0[];
extern u8 lbl_801FE700[];
void fn_8003756C(void* scene, s32 x);

void fn_8003756C(void* scene, s32 x) {
    u8* s = (u8*)scene;
    s32 t = MENU_S32(s, 0x14);

    (void)x;
    GLIB_DPrintf((char*)lbl_801FE6D0, MENU_S32(s, 0x0), MENU_S32(s, 0x4), MENU_S32(s, 0x8), MENU_S32(s, 0x10), t, t / 60,
                 (t % 60) * 100 / 60);
    GLIB_DPrintf((char*)lbl_801FE700, MENU_S32(s, 0x1C), MENU_S32(s, 0x20), MENU_S32(s, 0x24), MENU_S32(s, 0x28),
                 MENU_S32(s, 0x2C), MENU_S32(s, 0x30), MENU_S32(s, 0x3C), MENU_S32(s, 0x40));
}
#endif
