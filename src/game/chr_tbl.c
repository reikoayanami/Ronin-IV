/* RKO (27/09/26 15:50) — T5.39: trozo sin nombre (0x8005CEAC-0x8005D4C8, G4NJDA): qué personajes y escenarios se pueden elegir (según desbloqueos), parejas incompatibles, tablas de trajes por personaje y un chequeo de choque entre objetos. En el DOL, su asm original; en el port, C de las tablas. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_8005D4C8();
void fn_800688B0();
void get_chr_unlocked_1();
void get_chr_unlocked_2();
extern u8 jumptable_8020A068[];
extern u8 jumptable_8020A0BC[];
extern u8 jumptable_8020A178[];
extern u8 lbl_802094C8[];
extern u8 lbl_80209584[];
extern u8 lbl_802261D8[];
void fn_8005CEAC();
void call_zz_8005d1d0_1();
void call_zz_8005d218_1();
void call_zz_8005d1d0_2();
void call_zz_8005d218_2();
void call_zz_8005d1d0_3();
void call_zz_8005d218_3();
void call_zz_8005d1d0_4();
void call_zz_8005d218_4();
void call_zz_8005d1d0_5();
void call_zz_8005d218_5();
void call_zz_8005d1d0_6();
void call_zz_8005d218_6();
void call_zz_8005d1d0_7();
void call_zz_8005d218_7();
void fn_8005D080();
void fn_8005D164();
void fn_8005D1D0();
void fn_8005D218();
void fn_8005D2F4();
void fn_8005D328();
void fn_8005D33C();
void fn_8005D350();
void fn_8005D39C();

asm void fn_8005CEAC() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x2
    blr
}

asm void call_zz_8005d1d0_1() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D1D0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d218_1() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D218
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d1d0_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D1D0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d218_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D218
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d1d0_3() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D1D0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d218_3() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D218
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d1d0_4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D1D0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d218_4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D218
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d1d0_5() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D1D0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d218_5() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D218
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d1d0_6() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D1D0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d218_6() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D218
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d1d0_7() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D1D0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005d218_7() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005D218
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005D080() {
    nofralloc
    cmpwi r3, 0x11
    beq lbl_8005D13C
    bge lbl_8005D0A4
    cmpwi r3, 0xf
    beq lbl_8005D0DC
    bge lbl_8005D15C
    cmpwi r3, 0xe
    bge lbl_8005D0BC
    b lbl_8005D15C
lbl_8005D0A4:
    cmpwi r3, 0x2c
    beq lbl_8005D11C
    bge lbl_8005D15C
    cmpwi r3, 0x2b
    bge lbl_8005D0FC
    b lbl_8005D15C
lbl_8005D0BC:
    cmpwi r4, 0xf
    bne lbl_8005D0CC
    li r3, 0x0
    blr
lbl_8005D0CC:
    cmpwi r4, 0x2b
    bne lbl_8005D15C
    li r3, 0x0
    blr
lbl_8005D0DC:
    cmpwi r4, 0xe
    bne lbl_8005D0EC
    li r3, 0x0
    blr
lbl_8005D0EC:
    cmpwi r4, 0x2b
    bne lbl_8005D15C
    li r3, 0x0
    blr
lbl_8005D0FC:
    cmpwi r4, 0xe
    bne lbl_8005D10C
    li r3, 0x0
    blr
lbl_8005D10C:
    cmpwi r4, 0xf
    bne lbl_8005D15C
    li r3, 0x0
    blr
lbl_8005D11C:
    cmpwi r4, 0x10
    bne lbl_8005D12C
    li r3, 0x0
    blr
lbl_8005D12C:
    cmpwi r4, 0x11
    bne lbl_8005D15C
    li r3, 0x0
    blr
lbl_8005D13C:
    cmpwi r4, 0x10
    bne lbl_8005D14C
    li r3, 0x0
    blr
lbl_8005D14C:
    cmpwi r4, 0x2c
    bne lbl_8005D15C
    li r3, 0x0
    blr
lbl_8005D15C:
    li r3, 0x1
    blr
}

asm void fn_8005D164() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x14
    stw r0, 0x14(r1)
    bgt lbl_8005D1B4
    lis r4, jumptable_8020A068@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_8020A068@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x80
    bl get_chr_unlocked_2
    b lbl_8005D1C0
    li r3, 0x10
    bl get_chr_unlocked_2
    b lbl_8005D1C0
    li r3, 0x20
    bl get_chr_unlocked_2
    b lbl_8005D1C0
lbl_8005D1B4:
    li r3, 0x0
    b lbl_8005D1C0
    li r3, 0x1
lbl_8005D1C0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005D1D0() {
    nofralloc
    cmpwi r3, 0x12
    beq lbl_8005D200
    bge lbl_8005D1EC
    cmpwi r3, 0x0
    beq lbl_8005D1F8
    bge lbl_8005D210
    b lbl_8005D208
lbl_8005D1EC:
    cmpwi r3, 0x21
    bge lbl_8005D208
    b lbl_8005D210
lbl_8005D1F8:
    li r3, 0x0
    blr
lbl_8005D200:
    li r3, 0x0
    blr
lbl_8005D208:
    li r3, 0x0
    blr
lbl_8005D210:
    li r3, 0x1
    blr
}

asm void fn_8005D218() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x2e
    stw r0, 0x14(r1)
    bgt lbl_8005D2D8
    lis r4, jumptable_8020A0BC@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_8020A0BC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_8005D2E4
    li r3, 0x0
    b lbl_8005D2E4
    li r3, 0x0
    b lbl_8005D2E4
    li r3, 0x0
    b lbl_8005D2E4
    li r3, 0x0
    b lbl_8005D2E4
    li r3, 0x0
    b lbl_8005D2E4
    lis r3, 0x40
    bl get_chr_unlocked_1
    b lbl_8005D2E4
    li r3, 0x0
    b lbl_8005D2E4
    li r3, 0x0
    b lbl_8005D2E4
    li r3, 0x0
    b lbl_8005D2E4
    li r3, 0x10
    bl get_chr_unlocked_2
    b lbl_8005D2E4
    li r3, 0x0
    b lbl_8005D2E4
    li r3, 0x40
    bl get_chr_unlocked_2
    b lbl_8005D2E4
    li r3, 0x80
    bl get_chr_unlocked_2
    b lbl_8005D2E4
    li r3, 0x100
    bl get_chr_unlocked_2
    b lbl_8005D2E4
    li r3, 0x0
    b lbl_8005D2E4
lbl_8005D2D8:
    li r3, 0x0
    b lbl_8005D2E4
    li r3, 0x1
lbl_8005D2E4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005D2F4() {
    nofralloc
    subi r0, r3, 0x8
    cmplwi r0, 0x1b
    bgt lbl_8005D320
    lis r3, jumptable_8020A178@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020A178@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, 0x80
    blr
lbl_8005D320:
    li r3, 0x0
    blr
}

asm void fn_8005D328() {
    nofralloc
    lis r4, lbl_80209584@ha
    slwi r0, r3, 2
    addi r3, r4, lbl_80209584@l
    lwzx r3, r3, r0
    blr
}

asm void fn_8005D33C() {
    nofralloc
    lis r4, lbl_802094C8@ha
    slwi r0, r3, 2
    addi r3, r4, lbl_802094C8@l
    lwzx r3, r3, r0
    blr
}

asm void fn_8005D350() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    bl fn_8005D4C8
    cmpwi r3, 0x0
    beq lbl_8005D384
    mr r3, r30
    mr r4, r31
    bl fn_8005D39C
lbl_8005D384:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005D39C() {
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
    lwz r3, 0x10(r3)
    lwz r31, 0x6c(r28)
    rlwinm. r0, r3, 0, 16, 16
    lwz r30, 0x6c(r4)
    bne lbl_8005D3E0
    lwz r4, 0x10(r29)
    rlwinm. r0, r4, 0, 16, 16
    beq lbl_8005D3E8
lbl_8005D3E0:
    li r3, 0x0
    b lbl_8005D4A8
lbl_8005D3E8:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8005D4A4
    rlwinm. r0, r4, 0, 26, 26
    beq lbl_8005D4A4
    lwz r4, 0x58(r28)
    lwz r0, 0x34(r4)
    cmpwi r0, 0x2
    blt lbl_8005D4A4
    lwz r3, 0x3c(r4)
    lwz r0, 0x40(r3)
    addi r5, r3, 0x40
    clrlwi. r0, r0, 30
    beq lbl_8005D424
    li r3, 0x0
    b lbl_8005D4A8
lbl_8005D424:
    lwz r3, 0x58(r29)
    bl fn_800688B0
    cmpwi r3, 0x0
    beq lbl_8005D4A4
    lwz r3, 0x10(r28)
    rlwinm. r0, r3, 0, 14, 14
    bne lbl_8005D448
    ori r0, r3, 0x10
    stw r0, 0x10(r28)
lbl_8005D448:
    lwz r3, 0x10(r29)
    rlwinm. r0, r3, 0, 14, 14
    bne lbl_8005D45C
    ori r0, r3, 0x10
    stw r0, 0x10(r29)
lbl_8005D45C:
    lwz r0, 0x10(r29)
    li r3, 0x1
    lwz r4, 0x10(r28)
    rlwinm r0, r0, 2, 18, 19
    or r0, r4, r0
    stw r0, 0x10(r28)
    lwz r0, 0x10(r28)
    lwz r4, 0x10(r29)
    rlwinm r0, r0, 2, 18, 19
    or r0, r4, r0
    stw r0, 0x10(r29)
    lha r0, 0x144(r30)
    sth r0, 0x72(r28)
    lha r0, 0x144(r31)
    sth r0, 0x72(r29)
    stw r29, 0x5c(r28)
    stw r28, 0x5c(r29)
    b lbl_8005D4A8
lbl_8005D4A4:
    li r3, 0x0
lbl_8005D4A8:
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
/* RKO (27/09/26 15:51) — T5.39: C del port de las tablas (el choque entre objetos, fn_8005D350/fn_8005D39C, sin portar). */
extern gs32 lbl_802094C8[47];       /* por personaje: traje por defecto (jugador 1) */
extern gs32 lbl_80209584[47];       /* por personaje: traje alternativo */
s32 get_chr_unlocked_1(u32 mask);
s32 get_chr_unlocked_2(u32 mask);
s32 fn_8005D1D0(s32 stage);
s32 fn_8005D218(u32 chr);

void fn_8005CEAC(void) {}

s32 call_zz_8005d1d0_1(s32 x) { return fn_8005D1D0(x); }
s32 call_zz_8005d218_1(s32 x) { return fn_8005D218(x); }
s32 call_zz_8005d1d0_2(s32 x) { return fn_8005D1D0(x); }
s32 call_zz_8005d218_2(s32 x) { return fn_8005D218(x); }
s32 call_zz_8005d1d0_3(s32 x) { return fn_8005D1D0(x); }
s32 call_zz_8005d218_3(s32 x) { return fn_8005D218(x); }
s32 call_zz_8005d1d0_4(s32 x) { return fn_8005D1D0(x); }
s32 call_zz_8005d218_4(s32 x) { return fn_8005D218(x); }
s32 call_zz_8005d1d0_5(s32 x) { return fn_8005D1D0(x); }
s32 call_zz_8005d218_5(s32 x) { return fn_8005D218(x); }
s32 call_zz_8005d1d0_6(s32 x) { return fn_8005D1D0(x); }
s32 call_zz_8005d218_6(s32 x) { return fn_8005D218(x); }
s32 call_zz_8005d1d0_7(s32 x) { return fn_8005D1D0(x); }
s32 call_zz_8005d218_7(s32 x) { return fn_8005D218(x); }

/* parejas que no pueden coincidir en el mismo combate (mismo personaje en otra forma) */
s32 fn_8005D080(s32 a, s32 b) {
    switch (a) {
    case 14: return !(b == 0xF || b == 0x2B);
    case 15: return !(b == 0xE || b == 0x2B);
    case 43: return !(b == 0xE || b == 0xF);
    case 44: return !(b == 0x10 || b == 0x11);
    case 17: return !(b == 0x10 || b == 0x2C);
    default: return 1;
    }
}

/* escenario de menú elegible */
s32 fn_8005D164(u32 s) {
    switch (s) {
    case 7: return get_chr_unlocked_2(0x80);
    case 15: return get_chr_unlocked_2(0x10);
    case 18: return get_chr_unlocked_2(0x20);
    default: return s <= 20 ? 1 : 0;
    }
}

/* escenario de combate elegible: 1-0x20 salvo 0x12 */
s32 fn_8005D1D0(s32 stage) { return stage >= 1 && stage <= 0x20 && stage != 0x12; }

/* personaje elegible (algunos, según desbloqueos) */
s32 fn_8005D218(u32 c) {
    switch (c) {
    case 0: case 8: case 14: case 15: case 16: case 17: case 20: case 28: case 35: case 37: case 41:
        return 0;
    case 22: return get_chr_unlocked_1(0x400000);
    case 36: return get_chr_unlocked_2(0x10);
    case 38: return get_chr_unlocked_2(0x40);
    case 39: return get_chr_unlocked_2(0x80);
    case 40: return get_chr_unlocked_2(0x100);
    default: return c <= 46 ? 1 : 0;
    }
}

/* personajes sin combate normal (flag 0x800000) */
s32 fn_8005D2F4(s32 c) {
    switch (c) {
    case 8: case 14: case 16: case 28: case 35: return 0x800000;
    default: return 0;
    }
}

s32 fn_8005D328(s32 c) { return lbl_80209584[c].v; }
s32 fn_8005D33C(s32 c) { return lbl_802094C8[c].v; }

/* RKO (10/10/26 16:15) — T5.60: choque entre dos objetos de golpe de proyectil (fn_8005D350 → fn_8005D39C; lo llama
 * fn_8010D9F4 de code_8010a6ac.c con cada pareja de las 5 listas), desde el asm. Objeto: +0x10 flags (0x8000 apagado,
 * 0x20 choca con otros proyectiles, 0x20000 no marcar; al chocar, 0x10 y los bits 0xC00 del otro << 2 como 0x3000),
 * +0x58 modelo de cajas (+0x34 nº, +0x3C tabla de 0x40 B; se usa la caja 1), +0x5C el otro objeto, +0x6C proyectil
 * (+0x144 s16, que pasa al +0x72 del otro). Los +0x6C se leen al principio, como el asm (r30/r31). */
#define TB_U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define TB_S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define TB_S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)

s32 fn_8005D4C8(void* a, void* b);              /* code_8005d4c8.c */
s32 fn_800688B0(void* m, void* unused, void* e); /* model1.c, sin C del port (lee r3 y r5; r4 = el modelo de a) */

s32 fn_8005D39C(void* a, void* b) {
    u8* pa = (u8*)a;
    u8* pb = (u8*)b;
    u32 fa = TB_U32(pa, 0x10), fb;
    u32 pra = TB_U32(pa, 0x6C);
    u32 prb = TB_U32(pb, 0x6C);
    u8* m;
    u8* e;

    if (fa & 0x8000) return 0;
    fb = TB_U32(pb, 0x10);
    if (fb & 0x8000) return 0;
    if (!(fa & 0x20)) return 0;
    if (!(fb & 0x20)) return 0;
    m = DP(u8, TB_U32(pa, 0x58));
    if (TB_S32(m, 0x34) < 2) return 0;
    e = DP(u8, TB_U32(m, 0x3C) + 0x40);
    if (TB_U32(e, 0x0) & 3) return 0;
    if (fn_800688B0(DP(void, TB_U32(pb, 0x58)), m, e) == 0) return 0;
    if (!(TB_U32(pa, 0x10) & 0x20000)) TB_U32(pa, 0x10) |= 0x10;
    if (!(TB_U32(pb, 0x10) & 0x20000)) TB_U32(pb, 0x10) |= 0x10;
    TB_U32(pa, 0x10) = TB_U32(pa, 0x10) | ((TB_U32(pb, 0x10) << 2) & 0x3000);
    TB_U32(pb, 0x10) = TB_U32(pb, 0x10) | ((TB_U32(pa, 0x10) << 2) & 0x3000);
    TB_S16(pa, 0x72) = TB_S16(DP(u8, prb), 0x144);
    TB_S16(pb, 0x72) = TB_S16(DP(u8, pra), 0x144);
    TB_U32(pa, 0x5C) = GADDR(pb);
    TB_U32(pb, 0x5C) = GADDR(pa);
    return 1;
}

/* el asm devuelve el r3 de fn_8005D4C8 o de fn_8005D39C, pero ningún llamador lo usa (code_8010a6ac.c la declara void) */
void fn_8005D350(void* a, void* b) {
    if (fn_8005D4C8(a, b) != 0) fn_8005D39C(a, b);
}
#endif
