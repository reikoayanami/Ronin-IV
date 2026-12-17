/* RKO (27/09/26 14:46) — RKO (27/09/26 14:46) — T5.35: game/chr_look.c (G4NJDA): objetivo de la mirada (la cabeza del rival) para los huesos dinámicos del personaje. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_8002C6E0();
void fn_8004F570();
void fn_80060ABC();
void fn_8001B09C();
void fn_8001B324();

asm void fn_8001B09C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    lwz r3, 0x550(r3)
    rlwinm. r0, r3, 0, 8, 8
    beq lbl_8001B0C8
    li r3, -0x1
    b lbl_8001B30C
lbl_8001B0C8:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8001B12C
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8001B12C
    lha r30, 0x554(r31)
    li r0, -0x1
    cmpwi r30, -0x1
    sth r0, 0x554(r31)
    beq lbl_8001B114
    lwz r0, 0x550(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8001B114
    lwz r4, 0x34(r31)
    cmplwi r4, 0x0
    beq lbl_8001B114
    lwz r3, 0x78(r4)
    addi r0, r3, 0x1
    stw r0, 0x78(r4)
lbl_8001B114:
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_8002C6E0
    addi r3, r30, 0xa0
    b lbl_8001B30C
lbl_8001B12C:
    lwz r4, 0x128(r31)
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8001B1E8
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8001B190
    lha r30, 0x554(r31)
    li r0, -0x1
    cmpwi r30, -0x1
    sth r0, 0x554(r31)
    beq lbl_8001B178
    lwz r0, 0x550(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8001B178
    lwz r4, 0x34(r31)
    cmplwi r4, 0x0
    beq lbl_8001B178
    lwz r3, 0x78(r4)
    addi r0, r3, 0x1
    stw r0, 0x78(r4)
lbl_8001B178:
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_8002C6E0
    addi r3, r30, 0xa0
    b lbl_8001B30C
lbl_8001B190:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8001B308
    lha r30, 0x554(r31)
    li r0, -0x1
    cmpwi r30, -0x1
    sth r0, 0x554(r31)
    beq lbl_8001B1D0
    lwz r0, 0x550(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8001B1D0
    lwz r4, 0x34(r31)
    cmplwi r4, 0x0
    beq lbl_8001B1D0
    lwz r3, 0x78(r4)
    addi r0, r3, 0x1
    stw r0, 0x78(r4)
lbl_8001B1D0:
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_8002C6E0
    addi r3, r30, 0xa0
    b lbl_8001B30C
lbl_8001B1E8:
    rlwinm. r0, r4, 0, 27, 27
    beq lbl_8001B248
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8001B308
    lha r30, 0x554(r31)
    li r0, -0x1
    cmpwi r30, -0x1
    sth r0, 0x554(r31)
    beq lbl_8001B230
    lwz r0, 0x550(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8001B230
    lwz r4, 0x34(r31)
    cmplwi r4, 0x0
    beq lbl_8001B230
    lwz r3, 0x78(r4)
    addi r0, r3, 0x1
    stw r0, 0x78(r4)
lbl_8001B230:
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_8002C6E0
    addi r3, r30, 0xa0
    b lbl_8001B30C
lbl_8001B248:
    rlwinm. r0, r3, 0, 9, 9
    beq lbl_8001B2AC
    lwz r30, 0x34(r31)
    mr r3, r31
    bl fn_8004F570
    cmplwi r3, 0x0
    beq lbl_8001B28C
    lwz r0, 0x1c(r31)
    cmpwi r0, 0xe
    beq lbl_8001B278
    cmpwi r0, 0x10
    bne lbl_8001B28C
lbl_8001B278:
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 3, 3
    bne lbl_8001B28C
    li r3, -0x1
    b lbl_8001B30C
lbl_8001B28C:
    lwz r0, 0x550(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8001B2A4
    li r0, 0x1
    stw r0, 0x90(r30)
    b lbl_8001B2AC
lbl_8001B2A4:
    li r0, 0x0
    stw r0, 0x90(r30)
lbl_8001B2AC:
    lwz r0, 0x550(r31)
    clrlwi. r0, r0, 31
    beq lbl_8001B308
    lha r30, 0x554(r31)
    li r0, -0x1
    cmpwi r30, -0x1
    sth r0, 0x554(r31)
    beq lbl_8001B2F0
    lwz r0, 0x550(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8001B2F0
    lwz r4, 0x34(r31)
    cmplwi r4, 0x0
    beq lbl_8001B2F0
    lwz r3, 0x78(r4)
    addi r0, r3, 0x1
    stw r0, 0x78(r4)
lbl_8001B2F0:
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_8002C6E0
    addi r3, r30, 0xa0
    b lbl_8001B30C
lbl_8001B308:
    li r3, -0x1
lbl_8001B30C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001B324() {
    nofralloc
    lwz r4, 0x40(r3)
    li r0, 0x0
    cmplwi r4, 0x0
    beq lbl_8001B348
    lwz r4, 0x110(r4)
    cmplwi r4, 0x0
    beq lbl_8001B348
    lwz r4, 0x3c(r4)
    lwz r0, 0x4e0(r4)
lbl_8001B348:
    lwz r4, 0x110(r3)
    lwz r4, 0x104(r4)
    stw r0, 0x3e34(r4)
    lwz r4, 0x110(r3)
    lwz r4, 0x104(r4)
    stw r0, 0x4020(r4)
    lwz r4, 0x12c(r3)
    rlwinm. r4, r4, 0, 15, 15
    beq lbl_8001B43C
    lwz r4, 0x110(r3)
    lwz r5, 0x3c(r4)
    lwz r4, 0x438(r5)
    ori r4, r4, 0x1
    stw r4, 0x438(r5)
    lwz r4, 0x1c(r3)
    cmpwi r4, 0x11
    bne lbl_8001B3A0
    lwz r4, 0x110(r3)
    lwz r5, 0x3c(r4)
    lwz r4, 0x4d58(r5)
    oris r4, r4, 0x8
    stw r4, 0x4d58(r5)
lbl_8001B3A0:
    lwz r4, 0x110(r3)
    lwz r4, 0x104(r4)
    stw r0, 0x3e8(r4)
    lwz r4, 0x1c(r3)
    cmpwi r4, 0x22
    bne lbl_8001B4DC
    lwz r4, 0x110(r3)
    lwz r5, 0x3c(r4)
    lwz r4, 0x5460(r5)
    ori r4, r4, 0x1
    stw r4, 0x5460(r5)
    lwz r4, 0x110(r3)
    lwz r5, 0x3c(r4)
    lwz r4, 0x5514(r5)
    ori r4, r4, 0x1
    stw r4, 0x5514(r5)
    lwz r4, 0x110(r3)
    lwz r4, 0x104(r4)
    stw r0, 0x4cf0(r4)
    lwz r4, 0x110(r3)
    lwz r4, 0x104(r4)
    stw r0, 0x4d94(r4)
    lwz r4, 0x110(r3)
    lwz r5, 0x3c(r4)
    lwz r4, 0x55c8(r5)
    ori r4, r4, 0x1
    stw r4, 0x55c8(r5)
    lwz r4, 0x110(r3)
    lwz r5, 0x3c(r4)
    lwz r4, 0x567c(r5)
    ori r4, r4, 0x1
    stw r4, 0x567c(r5)
    lwz r4, 0x110(r3)
    lwz r4, 0x104(r4)
    stw r0, 0x4e38(r4)
    lwz r4, 0x110(r3)
    lwz r4, 0x104(r4)
    stw r0, 0x4edc(r4)
    b lbl_8001B4DC
lbl_8001B43C:
    lwz r4, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r0, 0x438(r4)
    clrrwi r0, r0, 1
    stw r0, 0x438(r4)
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x22
    bne lbl_8001B4BC
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8001B494
    lwz r4, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r0, 0x5460(r4)
    clrrwi r0, r0, 1
    stw r0, 0x5460(r4)
    lwz r4, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r0, 0x5514(r4)
    clrrwi r0, r0, 1
    stw r0, 0x5514(r4)
    b lbl_8001B4BC
lbl_8001B494:
    lwz r4, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r0, 0x55c8(r4)
    clrrwi r0, r0, 1
    stw r0, 0x55c8(r4)
    lwz r4, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r0, 0x567c(r4)
    clrrwi r0, r0, 1
    stw r0, 0x567c(r4)
lbl_8001B4BC:
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x11
    bne lbl_8001B4DC
    lwz r4, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r0, 0x4d58(r4)
    rlwinm r0, r0, 0, 13, 11
    stw r0, 0x4d58(r4)
lbl_8001B4DC:
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x26
    bnelr
    lwz r4, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r0, 0x4f74(r4)
    oris r0, r0, 0x8
    stw r0, 0x4f74(r4)
    lwz r4, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r0, 0x5028(r4)
    oris r0, r0, 0x8
    stw r0, 0x5028(r4)
    lwz r3, 0x110(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x50dc(r3)
    oris r0, r0, 0x8
    stw r0, 0x50dc(r3)
    blr
}

#else
#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)

/* RKO (04/10/26 09:50) — T5.53: fn_8001B09C, desde el asm. Comando de la tabla de entrada pendiente en +0x554 (s16) → 0xA0 +
 * comando, o -1. Lo deja a -1 al tomarlo, lo cuenta en el jugador (+0x34 → +0x78) si +0x550 tiene 0x80000, y corta el
 * movimiento (fn_80060ABC, fn_8002C6E0). Los bits de +0x550 dicen en qué estado vale (en el aire 4/8, con +0x12C & 0x800
 * 0x10, agachado 2, de pie 1); 0x00800000 lo bloquea. Lo llama fn_800185D4 (code_800180e8.c): en stub devolvía 0 y
 * get_chr_action pedía la acción 0 (bucle sin ceder en hr/ita/0000.seq). */
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)
void fn_80060ABC(void* c);
void fn_8002C6E0(void* c);
u8* fn_8004F570(u8* c);

static s32 look_take(u8* c) {
    s32 n = CS16(c, 0x554);
    u32 pl;

    CS16(c, 0x554) = -1;
    if (n != -1 && (CU32(c, 0x550) & 0x80000)) {
        pl = CU32(c, 0x34);
        if (pl != 0) CS32(DP(u8, pl), 0x78) = CS32(DP(u8, pl), 0x78) + 1;
    }
    fn_80060ABC(c);
    fn_8002C6E0(c);
    return n + 0xA0;
}

s32 fn_8001B09C(u8* c) {
    u32 f = CU32(c, 0x550);
    u32 g;

    if (f & 0x00800000) return -1;
    if ((CU32(c, 0x12C) & 0x800) && (f & 0x10)) return look_take(c);
    g = CU32(c, 0x128);
    if (g & 0x800) {
        if (f & 4) return look_take(c);
        if (f & 8) return look_take(c);
        return -1;
    }
    if (g & 0x10) {
        if (f & 2) return look_take(c);
        return -1;
    }
    if (f & 0x00400000) {
        u32 pl = CU32(c, 0x34);   /* el asm lo lee antes de llamar a fn_8004F570 */
        u8* o = fn_8004F570(c);

        if (o != NULL && (CS32(c, 0x1C) == 0xE || CS32(c, 0x1C) == 0x10) && !(CU32(o, 0x12C) & 0x10000000)) return -1;
        CS32(DP(u8, pl), 0x90) = (CU32(c, 0x550) & 0x01000000) ? 1 : 0;
    }
    if (CU32(c, 0x550) & 1) return look_take(c);
    return -1;
}

/* objetivo de mirada de los huesos dinámicos = cabeza (hueco 6) del rival; flags de huecos según el personaje */
void fn_8001B324(u8* c) {
    u8* foe = DP(u8, CU32(c, 0x40));
    u32 tgt = 0;
    u8* m = DP(u8, CU32(c, 0x110));
    u8* st = DP(u8, CU32(m, 0x104));        /* estado procedural por hueco (modeldyn) */
    u8* sl = DP(u8, CU32(m, 0x3C));         /* huecos */
    s32 k = CS32(c, 0x1C);

    if (foe != NULL && CU32(foe, 0x110) != 0) {
        tgt = CU32(DP(u8, CU32(DP(u8, CU32(foe, 0x110)), 0x3C)), 0x4E0);
    }
    CU32(st, 0x3E34) = tgt;
    CU32(st, 0x4020) = tgt;
    if (CU32(c, 0x12C) & 0x10000) {
        CU32(sl, 0x438) |= 1;
        if (k == 0x11) CU32(sl, 0x4D58) |= 0x80000;
        CU32(st, 0x3E8) = tgt;
        if (k == 0x22) {
            CU32(sl, 0x5460) |= 1;
            CU32(sl, 0x5514) |= 1;
            CU32(st, 0x4CF0) = tgt;
            CU32(st, 0x4D94) = tgt;
            CU32(sl, 0x55C8) |= 1;
            CU32(sl, 0x567C) |= 1;
            CU32(st, 0x4E38) = tgt;
            CU32(st, 0x4EDC) = tgt;
        }
    } else {
        CU32(sl, 0x438) &= ~1;
        if (k == 0x22) {
            if (CU32(c, 0x854) & 2) {
                CU32(sl, 0x5460) &= ~1;
                CU32(sl, 0x5514) &= ~1;
            } else {
                CU32(sl, 0x55C8) &= ~1;
                CU32(sl, 0x567C) &= ~1;
            }
        }
        if (k == 0x11) CU32(sl, 0x4D58) &= ~0x80000;
    }
    if (k == 0x26) {
        CU32(sl, 0x4F74) |= 0x80000;
        CU32(sl, 0x5028) |= 0x80000;
        CU32(sl, 0x50DC) |= 0x80000;
    }
}
#endif
