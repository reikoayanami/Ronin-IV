/* RKO (27/09/26 11:45) — T5.22: game/chr_obj2.c = 2.º trozo de chr_obj.c (0x8002E2E8-0x8002E6DC, G4NJDA): huecos de
 * personaje de GameCfg (+0x2220, 12) y altas de los modos historia/entrada (fn_8002E2E8…fn_8002E580: de momento solo
 * en asm en el DOL; en el port siguen siendo stubs hasta que la frontera los pida). C en el DOL. */
#include "game/chr.h"

#define SLOT(i) (lbl_802261D8.chr[i])

#if defined(__MWERKS__)
extern u8 jumptable_80207DC8[];
/* destinos de los `bl` del asm (declarados solo para MWCC) */
void fn_800D5198();
void fn_800575A0();
void seq_init_m_entry();
int fn_8002E580(int x);
void fn_80056D28();
void fn_80099DAC();
void fn_8002D648();
void seq_init_game00();
asm int fn_8002E2E8(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    addi r31, r3, lbl_802261D8@l
    li r29, 0x0
    lha r0, 0x152(r31)
    cmpwi r0, 0x0
    beq lbl_8002E31C
    addi r30, r31, 0x14c
    li r29, 0x1
    b lbl_8002E330
lbl_8002E31C:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x0
    beq lbl_8002E330
    addi r30, r31, 0x408
    li r29, 0x0
lbl_8002E330:
    lis r3, lbl_802261D8@ha
    li r7, 0x5
    addi r4, r3, lbl_802261D8@l
    li r6, 0x3
    lwz r0, 0x226c(r4)
    li r5, 0xff
    stw r7, 0x18(r31)
    li r3, 0x0
    lwz r28, 0x2270(r4)
    stw r6, 0x225c(r31)
    lwz r27, 0x2274(r4)
    stw r5, 0x98(r31)
    lwz r26, 0x22a0(r4)
    stw r0, 0x80(r31)
    lwz r25, 0x22a4(r4)
    bl seq_init_game00
    mr r3, r30
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    bl chr_init_player
    cmpwi r29, 0x0
    bne lbl_8002E3C4
    lwz r3, 0x98(r31)
    li r0, 0x0
    mr r5, r28
    mr r6, r26
    stw r3, 0x8(r1)
    li r3, 0x0
    li r4, 0x10
    li r7, 0x0
    stw r0, 0xc(r1)
    li r8, 0x64
    li r9, 0x0
    li r10, 0x0
    bl chr_init_static
    b lbl_8002E3F8
lbl_8002E3C4:
    lwz r3, 0x98(r31)
    li r0, 0x0
    mr r5, r27
    mr r6, r25
    stw r3, 0x8(r1)
    li r3, 0x1
    li r4, 0x10
    li r7, 0x0
    stw r0, 0xc(r1)
    li r8, 0x64
    li r9, 0x0
    li r10, 0x0
    bl chr_init_static
lbl_8002E3F8:
    lis r4, lbl_802261D8@ha
    li r3, 0x0
    addi r5, r4, lbl_802261D8@l
    lwz r4, 0x2220(r5)
    lwz r0, 0x124(r4)
    ori r0, r0, 0x2
    stw r0, 0x124(r4)
    lwz r4, 0x2224(r5)
    lwz r0, 0x124(r4)
    ori r0, r0, 0x2
    stw r0, 0x124(r4)
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm int fn_8002E438(int x) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    li r6, 0x5
    stw r0, 0x14(r1)
    addi r5, r4, lbl_802261D8@l
    li r4, 0x3
    lwz r0, 0x14(r5)
    stw r6, 0x18(r5)
    cmplwi r0, 0x1b
    stw r4, 0x225c(r5)
    bgt lbl_8002E4E8
    lis r4, jumptable_80207DC8@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80207DC8@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r3, 0x4
    bl fn_8002E580
    b lbl_8002E4E8
    li r3, 0x7
    bl fn_8002E580
    b lbl_8002E4E8
    li r3, 0x2
    bl fn_8002E580
    b lbl_8002E4E8
    li r3, 0x6
    bl fn_8002E580
    b lbl_8002E4E8
    li r3, 0x3
    bl fn_8002E580
    b lbl_8002E4E8
    li r3, 0x5
    bl fn_8002E580
    b lbl_8002E4E8
    li r3, 0x8
    bl fn_8002E580
    b lbl_8002E4E8
    li r3, 0x9
    bl fn_8002E580
    b lbl_8002E4E8
    li r3, 0xa
    bl fn_8002E580
lbl_8002E4E8:
    cmpwi r3, 0x0
    bge lbl_8002E514
    li r3, 0x1e
    li r4, 0x100
    li r5, 0x0
    li r6, 0x1
    li r7, 0x6
    bl fn_80099DAC
    bl fn_800116D0
    li r3, 0x3
    bl fn_8002D648
lbl_8002E514:
    lwz r0, 0x14(r1)
    li r3, 0x0
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
/* RKO (29/10/26 11:06) — T5.77 (P2): C del port de fn_8002E2E8 y fn_8002E438, desde el asm de GNT4 (SCON4 no parchea
 * 0x8002E2E8-0x8002E614; cmpver: iguales en las dos versiones). GameCfg (lbl_802261D8) por desplazamientos crudos; las
 * entradas de jugador están en +0x14C y +0x408 (0x2BC B, estado en +0x6). */
#define CFGB ((u8*)&lbl_802261D8)
#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)

void seq_init_game00(void);           /* seq_game.c: el asm carga r3 = 0 antes de llamarla, pero no lo lee */
ChrP* chr_init_player(PlayerCfg* pl, u32 flags, u32 flags154, s32 x);
ChrP* chr_init_static(s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154, s32 unk980,
                      s32 unkC);
void fn_80099DAC(s32 a, s32 b, s32 c, s32 d, s32 e);
void fn_800116D0(void);
void fn_8002D648(s32 x);
s32 fn_8002E580(s32 x);

/* RKO (29/10/26 11:06) — T5.77 (P2): 0x1D/04, la entrada del modo de combate de la historia: el jugador es la entrada 0 si su
 * estado (+0x152) no es 0 (y entonces la CPU va al hueco 1), si no la 1 (la CPU, al hueco 0). GameCfg+0x18 = 5, fase
 * +0x225C = 3, +0x98 = 0xFF y +0x80 = +0x226C; seq_init_game00(0), chr_init_player(entrada, 0, 0, 0) y el rival con
 * chr_init_static(hueco, 0x10, personaje, +0x20, 0, 100, 0, 0, +0x98, 0): hueco 1 con +0x2274/+0x22A4, hueco 0 con
 * +0x2270/+0x22A0. Después, bit 2 en +0x124 de los personajes de los huecos 0 y 1. Devuelve 0. a no se lee.
 * Con las dos entradas en estado 0 el asm pasa el r30 de su llamador (sin iniciar, tools/nvread.py): el port elige la
 * entrada 1, la de la misma rama (r29 = 0). En el juego siempre hay un jugador en la 0 o en la 1. */
s32 fn_8002E2E8(s32 a) {
    u8* pl = DP(u8, GADDR(CFGB) + 0x408u);
    s32 p0 = 0;
    u32 w226c;
    s32 c2270;
    s32 c2274;
    s32 c22a0;
    s32 c22a4;

    (void)a;
    if (CS16(CFGB, 0x152) != 0) {
        pl = DP(u8, GADDR(CFGB) + 0x14Cu);
        p0 = 1;
    }
    w226c = CU32(CFGB, 0x226C);
    CS32(CFGB, 0x18) = 5;
    c2270 = CS32(CFGB, 0x2270);
    CS32(CFGB, 0x225C) = 3;
    c2274 = CS32(CFGB, 0x2274);
    CS32(CFGB, 0x98) = 0xFF;
    c22a0 = CS32(CFGB, 0x22A0);
    CU32(CFGB, 0x80) = w226c;
    c22a4 = CS32(CFGB, 0x22A4);
    seq_init_game00();
    chr_init_player((PlayerCfg*)pl, 0, 0, 0);
    if (p0 == 0) {
        chr_init_static(0, 0x10, c2270, c22a0, 0, 0x64, 0, 0, CS32(CFGB, 0x98), 0);
    } else {
        chr_init_static(1, 0x10, c2274, c22a4, 0, 0x64, 0, 0, CS32(CFGB, 0x98), 0);
    }
    CU32(DP(u8, SLOT(0)), 0x124) |= 2;
    CU32(DP(u8, SLOT(1)), 0x124) |= 2;
    return 0;
}

/* RKO (29/10/26 11:06) — T5.77 (P2): alta en la ネームエントリー al acabar un modo (la llama fn_8002C9B4): GameCfg+0x18 = 5 y fase
 * +0x225C = 3 (también fuera de la tabla); según el modo de combate +0x14 (jumptable_80207DC8, 0-0x1B sin signo),
 * fn_8002E580(k) con la tabla de récords k: 2 → 4, 3 y 25 → 7, 4 → 9, 8 y 21 → 2, 9 → 3, 22 → 5, 23 y 24 → 6, 26 → 8,
 * 27 → 10. Si el resultado (o, fuera de la tabla, x: el asm compara el r3 de entrada) es negativo (sin récord), fundido
 * fn_80099DAC(0x1E, 0x100, 0, 1, 6), fn_800116D0 y mensaje de fin fn_8002D648(3). Devuelve 0. */
s32 fn_8002E438(s32 x) {
    u32 m = CU32(CFGB, 0x14);
    s32 r = x;

    CS32(CFGB, 0x18) = 5;
    CS32(CFGB, 0x225C) = 3;
    switch (m) {
    case 2:  r = fn_8002E580(4); break;
    case 3:
    case 25: r = fn_8002E580(7); break;
    case 4:  r = fn_8002E580(9); break;
    case 8:
    case 21: r = fn_8002E580(2); break;
    case 9:  r = fn_8002E580(3); break;
    case 22: r = fn_8002E580(5); break;
    case 23:
    case 24: r = fn_8002E580(6); break;
    case 26: r = fn_8002E580(8); break;
    case 27: r = fn_8002E580(0xA); break;
    default: break;
    }
    if (r < 0) {
        fn_80099DAC(0x1E, 0x100, 0, 1, 6);
        fn_800116D0();
        fn_8002D648(3);
    }
    return 0;
}
#endif

int fn_8002E528(void) {
    return 0;
}

#if defined(__MWERKS__)
asm void fn_8002E530(int x) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r5, r5, lbl_802261D8@l
    lha r0, 0x152(r5)
    cmpwi r0, 0x0
    beq lbl_8002E55C
    addi r3, r5, 0x14c
    b lbl_8002E56C
lbl_8002E55C:
    lha r0, 0x40e(r5)
    cmpwi r0, 0x0
    beq lbl_8002E56C
    addi r3, r5, 0x408
lbl_8002E56C:
    bl fn_80056D28
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm int fn_8002E580(int x) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    addi r3, r4, lbl_802261D8@l
    lha r0, 0x152(r3)
    cmpwi r0, 0x0
    beq lbl_8002E5B8
    addi r31, r3, 0x14c
    b lbl_8002E5C8
lbl_8002E5B8:
    lha r0, 0x40e(r3)
    cmpwi r0, 0x0
    beq lbl_8002E5C8
    addi r31, r3, 0x408
lbl_8002E5C8:
    mr r3, r29
    bl fn_800D5198
    bl fn_800575A0
    mr r3, r31
    mr r4, r29
    bl fn_80056D28
    mr. r30, r3
    blt lbl_8002E5F4
    mr r3, r31
    mr r4, r29
    bl seq_init_m_entry
lbl_8002E5F4:
    lwz r0, 0x24(r1)
    mr r3, r30
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
s32 fn_80056D28(void* pl, s32 k);      /* code_8005633c.c: puesto de pl en la tabla de récords k (< 0 si no entra) */
s32 fn_800D5198(s32 k);                /* stg_obj.c: puesto en la tabla de récords k */
void fn_800575A0(int x);               /* code_80057598.c */
s32 seq_init_m_entry(s32 x);           /* code_80033cd0.c */

/* RKO (29/10/26 11:06) — T5.77 (P2): 0x1D/05: fn_80056D28(entrada, x) con la entrada del jugador (la 0 si su estado no es 0, si no
 * la 1); con las dos en estado 0 el asm le pasa x tal cual (r3 de entrada, sin tocar): aquí también, como dirección
 * cruda (GP_RAW, sin comprobar la ventana, como la consola). Devuelve lo que devuelve fn_80056D28. */
s32 fn_8002E530(s32 x) {
    void* pl = GP_RAW(void, (u32)x);

    if (CS16(CFGB, 0x152) != 0) {
        pl = DP(u8, GADDR(CFGB) + 0x14Cu);
    } else if (CS16(CFGB, 0x40E) != 0) {
        pl = DP(u8, GADDR(CFGB) + 0x408u);
    }
    return fn_80056D28(pl, x);
}

/* RKO (29/10/26 11:06) — T5.77 (P2): alta en la tabla de récords k (la llama fn_8002E438): fn_800575A0(fn_800D5198(k)) (el
 * puesto en la tabla de la ランキング) y el puesto r = fn_80056D28(entrada, k) del jugador (la 0 si su estado no es 0, si no la
 * 1); si entra (r ≥ 0), el script de la ネームエントリー: seq_init_m_entry(entrada) (el asm le pasa la entrada en r3 y k
 * en r4, que no lee). Devuelve r. Con las dos entradas en estado 0 el asm usa el r31 de su llamador (sin iniciar,
 * tools/nvread.py): el port elige la entrada 1, como fn_8002E2E8. */
s32 fn_8002E580(s32 x) {
    u8* pl = DP(u8, GADDR(CFGB) + 0x408u);
    s32 r;

    if (CS16(CFGB, 0x152) != 0) {
        pl = DP(u8, GADDR(CFGB) + 0x14Cu);
    }
    fn_800575A0(fn_800D5198(x));
    r = fn_80056D28(pl, x);
    if (r >= 0) seq_init_m_entry((s32)GADDR(pl));
    return r;
}
#undef CS16
#undef CS32
#undef CU32
#undef CFGB
#endif

/* personaje del hueco i (NULL si está vacío) */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): registros/forma del bucle. El DOL usa el asm original; el port, el C. */
asm ChrP* fn_8002E614(int i) {
    nofralloc
    lis r4, lbl_802261D8@ha
    slwi r3, r3, 2
    addi r0, r4, lbl_802261D8@l
    add r3, r0, r3
    lwz r3, 0x2220(r3)
    cmplwi r3, 0x0
    bnelr
    li r3, 0x0
    blr
}
#else
ChrP* fn_8002E614(int i) {
    ChrP* c = DP(ChrP, SLOT(i));

    if (c == NULL) {
        return NULL;
    }
    return c;
}
#endif

/* personaje del hueco i o, si está vacío, el primero ocupado desde i y luego desde 0 */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): registros/forma del bucle. El DOL usa el asm original; el port, el C. */
asm ChrP* fn_8002E638(int i) {
    nofralloc
    lis r4, lbl_802261D8@ha
    slwi r5, r3, 2
    addi r0, r4, lbl_802261D8@l
    add r4, r0, r5
    mr r6, r0
    lwz r0, 0x2220(r4)
    cmplwi r0, 0x0
    beq lbl_8002E660
    mr r3, r0
    blr
lbl_8002E660:
    subfic r0, r3, 0xc
    mtctr r0
    cmpwi r3, 0xc
    bge lbl_8002E698
lbl_8002E670:
    lwz r0, 0x2220(r4)
    cmplwi r0, 0x0
    beq lbl_8002E68C
    slwi r0, r3, 2
    add r3, r6, r0
    lwz r3, 0x2220(r3)
    blr
lbl_8002E68C:
    addi r4, r4, 0x4
    addi r3, r3, 0x1
    bdnz lbl_8002E670
lbl_8002E698:
    li r0, 0xc
    mr r3, r6
    li r4, 0x0
    mtctr r0
lbl_8002E6A8:
    lwz r0, 0x2220(r3)
    cmplwi r0, 0x0
    beq lbl_8002E6C4
    slwi r0, r4, 2
    add r3, r6, r0
    lwz r3, 0x2220(r3)
    blr
lbl_8002E6C4:
    addi r3, r3, 0x4
    addi r4, r4, 0x1
    bdnz lbl_8002E6A8
    add r3, r6, r5
    lwz r3, 0x2220(r3)
    blr
}
#else
ChrP* fn_8002E638(int i) {
    int j;

    if (SLOT(i) != 0) {
        return DP(ChrP, SLOT(i));
    }
    for (j = i; j < 12; j++) {
        if (SLOT(j) != 0) {
            return DP(ChrP, SLOT(j));
        }
    }
    for (j = 0; j < 12; j++) {
        if (SLOT(j) != 0) {
            return DP(ChrP, SLOT(j));
        }
    }
    return DP(ChrP, SLOT(i));
}
#endif
