/* RKO (27/09/26 11:20) — T5.22: game/chr_obj.c, TU PARCIAL (0x8002A7BC-0x8002B9E0, G4NJDA; nombre propio): las 4 listas
 * de equipo de personajes/objetos (centinelas en lbl_802261C8[4], nodos ChrNode de 0x14 B) y las altas que las usan.
 *   fn_8002B948/fn_8002B8BC  crear/liberar las 4 listas (opcodes 4200/4201)
 *   fn_8002B84C              añadir un nodo al final de un equipo
 *   fn_8002B140/B224/B30C/AA60  nodo + chr_init_static/team/player/dummy_team; los «acompañantes» (flag 0x01000000)
 *                            se enlazan con el nodo anterior
 *   fn_8002AB2C/AD30/A854, init_partner_chr  lo anterior + peso del personaje (fn_8002A7BC) y, con el flag 0x800000,
 *                            los objetos extra de 5 personajes (8, 14, 16, 28, 35)
 *   fn_8002B3C8…fn_8002B6D8  cuentas de personajes vivos por lista/equipos
 * C en el DOL. */
/* RKO (01/10/26 07:57) — T5.46: la TU llega ahora hasta chr_obj2.c (0x8002A7BC-0x8002E2E8) e incluye fn_8002B9E0 … fn_8002E2BC
 * (45 funciones más: fn_8002BACC, fn_8002C800, seq_init_char_sel, story_ending, seq_init_story…). En el DOL, su asm
 * original (bloque final); en el port, C. */
#include "game/chr.h"
#include "game/slib.h"

typedef GPTR(ChrNode) ChrHead;
extern ChrHead lbl_802261C8[4]; /* cabezas (centinelas) de las 4 listas de equipo */

#define HEAD(i) GVP(ChrNode, lbl_802261C8[i])
#define CFG lbl_802261D8

/* peso de cada personaje (suma en GameCfg.weight) */
void fn_8002A7BC(u32 chr) {
    switch (chr) {
    default:
        CFG.weight += 4;
        return;
    case 2:
    case 7:
    case 9:
    case 15:
    case 22:
    case 29:
    case 30:
        CFG.weight += 3;
        return;
    case 6:
    case 8:
    case 11:
    case 12:
    case 16:
    case 18:
    case 19:
    case 23:
    case 24:
    case 32:
    case 34:
    case 36:
    case 38:
    case 40:
        CFG.weight += 2;
        return;
    case 1:
    case 3:
    case 4:
    case 5:
    case 10:
    case 17:
    case 26:
    case 31:
    case 33:
    case 35:
    case 37:
    case 39:
        CFG.weight += 1;
        return;
    case 13:
    case 14:
    case 20:
    case 21:
    case 25:
    case 27:
    case 41:
        CFG.weight += 1;
        return;
    }
}

ChrNode* fn_8002AA60(PlayerCfg* pl, s32 team, s32 unk10, u32 flags, u32 flags154, s32 unk980, s32 x);
ChrNode* fn_8002B140(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                     s32 unk980, s32 unkC);
ChrNode* fn_8002B224(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                     s32 unk980, s32 unkC);
ChrNode* fn_8002B30C(PlayerCfg* pl, s32 team, u32 flags, u32 flags154, s32 x);
ChrNode* fn_8002B84C(s32 team);

/* objetos extra de algunos personajes (con el flag 0x800000) */
#define CHR_EXTRAS(fn, chr, team, cnt, unk20, hp, flags154, unk980, unkC)                                           \
    switch (chr) {                                                                                                   \
    case 14:                                                                                                         \
        fn(team, 11 - *(cnt), 0, 15, unk20, 0, hp, 0x01000000, flags154, unk980, unkC);                               \
        *(cnt) += 1;                                                                                                 \
        break;                                                                                                       \
    case 16:                                                                                                         \
        fn(team, 11 - *(cnt), 0, 17, unk20, 0, hp, 0x01000000, flags154, unk980, unkC);                               \
        *(cnt) += 1;                                                                                                 \
        break;                                                                                                       \
    case 8:                                                                                                          \
        fn(team, 11 - *(cnt), 0, 8, unk20, 0, hp, 0x01000000, flags154, unk980, unkC);                                \
        *(cnt) += 1;                                                                                                 \
        break;                                                                                                       \
    case 28:                                                                                                         \
        fn(team, 11 - *(cnt), 0, 28, unk20, 0, hp, 0x01000000, flags154, unk980, unkC);                               \
        *(cnt) += 1;                                                                                                 \
        break;                                                                                                       \
    case 35:                                                                                                         \
        fn(team, 11 - *(cnt), 0, 41, unk20, 0, hp, 0x01000000, flags154, unk980, unkC);                               \
        *(cnt) += 1;                                                                                                 \
        break;                                                                                                       \
    }

ChrNode* fn_8002A854(PlayerCfg* pl, s32 team, s32 unk10, u32 flags, u32 flags154, s32 unk980, s32* cnt, s32 x) {
    ChrNode* n = fn_8002AA60(pl, team, unk10, flags, flags154, unk980, x);

    fn_8002A7BC(pl->chr);
    CFG.unk34++;
    if ((flags & 0x800000) && x != 1) {
        CHR_EXTRAS(fn_8002B140, pl->chr, team, cnt, pl->unkC, pl->unk38, flags154, unk980, 0)
    }
    return n;
}

/* nodo + chr_init_dummy_team */
ChrNode* fn_8002AA60(PlayerCfg* pl, s32 team, s32 unk10, u32 flags, u32 flags154, s32 unk980, s32 x) {
    ChrNode* n = fn_8002B84C(team);
    ChrNode* p;

    DP_SET(n->chr, chr_init_dummy_team(pl, unk10, flags, flags154, unk980, x));
    DP(ChrP, n->chr)->team = GV(lbl_802261C8[team]);
    DP_SET(DP(ChrP, n->chr)->node, n);
    if (flags & 0x01000000) {
        p = DP(ChrNode, n->prev);
        if (p != HEAD(team)) {
            DP_SET(p->nextPartner, n);
            n->prevPartner = n->prev;
        }
    }
    CFG.nchr++;
    return n;
}

ChrNode* fn_8002AB2C(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                     s32 unk980, s32* cnt, s32 unkC) {
    ChrNode* n = fn_8002B140(team, slot, unk10, chr, unk20, unk124, hp, flags, flags154, unk980, unkC);

    fn_8002A7BC(chr);
    CFG.unk34++;
    if ((flags & 0x800000) && unkC != 1) {
        CHR_EXTRAS(fn_8002B140, chr, team, cnt, unk20, hp, flags154, unk980, unkC)
    }
    return n;
}

ChrNode* fn_8002AD30(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                     s32 unk980, s32* cnt, s32 unkC) {
    ChrNode* n = fn_8002B224(team, slot, unk10, chr, unk20, unk124, hp, flags, flags154, unk980, unkC);

    fn_8002A7BC(chr);
    CFG.unk34++;
    if ((flags & 0x800000) && unkC != 1) {
        CHR_EXTRAS(fn_8002B224, chr, team, cnt, unk20, hp, flags154, unk980, unkC)
    }
    return n;
}

ChrNode* init_partner_chr(PlayerCfg* pl, s32 team, u32 flags, u32 flags154, s32 unk980, s32* cnt, s32 x) {
    ChrNode* n = fn_8002B30C(pl, team, flags, flags154, x);

    fn_8002A7BC(pl->chr);
    CFG.unk34++;
    if ((flags & 0x800000) && x != 1) {
        CHR_EXTRAS(fn_8002B140, pl->chr, team, cnt, pl->unkC, pl->unk38, flags154, unk980, 0)
    }
    return n;
}

/* nodo + chr_init_static */
ChrNode* fn_8002B140(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                     s32 unk980, s32 unkC) {
    ChrNode* n = fn_8002B84C(team);
    ChrNode* p;

    DP_SET(n->chr, chr_init_static(slot, unk10, chr, unk20, unk124, hp, flags, flags154, unk980, unkC));
    DP(ChrP, n->chr)->team = GV(lbl_802261C8[team]);
    DP_SET(DP(ChrP, n->chr)->node, n);
    if (flags & 0x01000000) {
        p = DP(ChrNode, n->prev);
        if (p != HEAD(team)) {
            DP_SET(p->nextPartner, n);
            n->prevPartner = n->prev;
        }
    }
    CFG.nchr++;
    return n;
}

/* nodo + chr_init_team */
ChrNode* fn_8002B224(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                     s32 unk980, s32 unkC) {
    ChrNode* n = fn_8002B84C(team);
    ChrNode* p;

    DP_SET(n->chr, chr_init_team(team, slot, unk10, chr, unk20, unk124, hp, flags, flags154, unk980, unkC));
    DP(ChrP, n->chr)->team = GV(lbl_802261C8[team]);
    DP_SET(DP(ChrP, n->chr)->node, n);
    if (flags & 0x01000000) {
        p = DP(ChrNode, n->prev);
        if (p != HEAD(team)) {
            DP_SET(p->nextPartner, n);
            n->prevPartner = n->prev;
        }
    }
    CFG.nchr++;
    return n;
}

/* nodo + chr_init_player */
ChrNode* fn_8002B30C(PlayerCfg* pl, s32 team, u32 flags, u32 flags154, s32 x) {
    ChrNode* n = fn_8002B84C(team);
    ChrNode* p;

    DP_SET(n->chr, chr_init_player(pl, flags, flags154, x));
    DP(ChrP, n->chr)->team = GV(lbl_802261C8[team]);
    DP_SET(DP(ChrP, n->chr)->node, n);
    if (flags & 0x01000000) {
        p = DP(ChrNode, n->prev);
        if (p != HEAD(team)) {
            DP_SET(p->nextPartner, n);
            n->prevPartner = n->prev;
        }
    }
    CFG.nchr++;
    return n;
}

#define LISTS_READY() (GV(lbl_802261C8[0]) != 0 && GV(lbl_802261C8[1]) != 0 && GV(lbl_802261C8[2]) != 0 && GV(lbl_802261C8[3]) != 0)

/* equipos (de 2 en 2 listas) con algún personaje vivo que no esté fuera (0x10) */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): solo registros/orden (bucle sobre las 4 cabezas). El DOL usa el asm original;
 * el port, el C. */
asm int fn_8002B3C8(void) {
    nofralloc
    lis r3, lbl_802261C8@ha
    addi r5, r3, lbl_802261C8@l
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    beq lbl_8002B400
    lwz r0, 0x4(r5)
    cmplwi r0, 0x0
    beq lbl_8002B400
    lwz r0, 0x8(r5)
    cmplwi r0, 0x0
    beq lbl_8002B400
    lwz r0, 0xc(r5)
    cmplwi r0, 0x0
    bne lbl_8002B408
lbl_8002B400:
    li r3, 0x0
    blr
lbl_8002B408:
    li r0, 0x2
    li r3, 0x0
    li r6, 0x0
    mtctr r0
lbl_8002B418:
    lwz r4, 0x0(r5)
    lwz r7, 0xc(r4)
    b lbl_8002B448
lbl_8002B424:
    lwz r4, 0x0(r7)
    lwz r4, 0x0(r4)
    clrlwi. r0, r4, 31
    beq lbl_8002B444
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_8002B444
    addi r3, r3, 0x1
    b lbl_8002B450
lbl_8002B444:
    lwz r7, 0xc(r7)
lbl_8002B448:
    cmplwi r7, 0x0
    bne lbl_8002B424
lbl_8002B450:
    lwzu r4, 0x4(r5)
    lwz r7, 0xc(r4)
    b lbl_8002B480
lbl_8002B45C:
    lwz r4, 0x0(r7)
    lwz r4, 0x0(r4)
    clrlwi. r0, r4, 31
    beq lbl_8002B47C
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_8002B47C
    addi r3, r3, 0x1
    b lbl_8002B488
lbl_8002B47C:
    lwz r7, 0xc(r7)
lbl_8002B480:
    cmplwi r7, 0x0
    bne lbl_8002B45C
lbl_8002B488:
    addi r5, r5, 0x4
    addi r6, r6, 0x1
    bdnz lbl_8002B418
    blr
}
#else
int fn_8002B3C8(void) {
    ChrHead* h = lbl_802261C8;
    ChrNode* n;
    int count;
    int i;

    if (!LISTS_READY()) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 2; i++) {
        for (n = DP(ChrNode, GVP(ChrNode, h[0])->next); n != NULL; n = DP(ChrNode, n->next)) {
            if ((DP(ChrP, n->chr)->flags & 1) && !(DP(ChrP, n->chr)->flags & 0x10)) {
                count++;
                break;
            }
        }
        for (n = DP(ChrNode, GVP(ChrNode, h[1])->next); n != NULL; n = DP(ChrNode, n->next)) {
            if ((DP(ChrP, n->chr)->flags & 1) && !(DP(ChrP, n->chr)->flags & 0x10)) {
                count++;
                break;
            }
        }
        h += 2;
    }
    return count;
}
#endif

int fn_8002B498(ChrNode* head) {
    ChrNode* n;
    int count;

    if (!LISTS_READY()) {
        return 0;
    }
    count = 0;
    for (n = DP(ChrNode, head->next); n != NULL; n = DP(ChrNode, n->next)) {
        if ((DP(ChrP, n->chr)->flags & 1) && DP(ChrP, n->chr)->unk868 == 0) {
            count++;
        }
    }
    return count;
}

int fn_8002B510(ChrNode* head) {
    ChrNode* n;
    int count;
    u32 f;

    if (!LISTS_READY()) {
        return 0;
    }
    count = 0;
    for (n = DP(ChrNode, head->next); n != NULL; n = DP(ChrNode, n->next)) {
        f = DP(ChrP, n->chr)->flags;
        if ((f & 1) && !(f & 0x01000000) && !(f & 0x10)) {
            count++;
        }
    }
    return count;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): solo registros/orden (bucle sobre las 4 cabezas). El DOL usa el asm original;
 * el port, el C. */
asm int fn_8002B58C(void) {
    nofralloc
    lis r3, lbl_802261C8@ha
    addi r5, r3, lbl_802261C8@l
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    beq lbl_8002B5C4
    lwz r0, 0x4(r5)
    cmplwi r0, 0x0
    beq lbl_8002B5C4
    lwz r0, 0x8(r5)
    cmplwi r0, 0x0
    beq lbl_8002B5C4
    lwz r0, 0xc(r5)
    cmplwi r0, 0x0
    bne lbl_8002B5CC
lbl_8002B5C4:
    li r3, 0x0
    blr
lbl_8002B5CC:
    li r0, 0x2
    li r3, 0x0
    li r6, 0x0
    mtctr r0
lbl_8002B5DC:
    lwz r4, 0x0(r5)
    lwz r7, 0xc(r4)
    b lbl_8002B610
lbl_8002B5E8:
    lwz r4, 0x0(r7)
    lwz r4, 0x0(r4)
    clrlwi. r0, r4, 31
    beq lbl_8002B60C
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_8002B60C
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_8002B60C
    addi r3, r3, 0x1
lbl_8002B60C:
    lwz r7, 0xc(r7)
lbl_8002B610:
    cmplwi r7, 0x0
    bne lbl_8002B5E8
    lwzu r4, 0x4(r5)
    lwz r7, 0xc(r4)
    b lbl_8002B64C
lbl_8002B624:
    lwz r4, 0x0(r7)
    lwz r4, 0x0(r4)
    clrlwi. r0, r4, 31
    beq lbl_8002B648
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_8002B648
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_8002B648
    addi r3, r3, 0x1
lbl_8002B648:
    lwz r7, 0xc(r7)
lbl_8002B64C:
    cmplwi r7, 0x0
    bne lbl_8002B624
    addi r5, r5, 0x4
    addi r6, r6, 0x1
    bdnz lbl_8002B5DC
    blr
}
#else
int fn_8002B58C(void) {
    ChrHead* h = lbl_802261C8;
    ChrNode* n;
    int count;
    int i;
    u32 f;

    if (!LISTS_READY()) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 2; i++) {
        for (n = DP(ChrNode, GVP(ChrNode, h[0])->next); n != NULL; n = DP(ChrNode, n->next)) {
            f = DP(ChrP, n->chr)->flags;
            if ((f & 1) && !(f & 0x01000000) && !(f & 0x10)) {
                count++;
            }
        }
        for (n = DP(ChrNode, GVP(ChrNode, h[1])->next); n != NULL; n = DP(ChrNode, n->next)) {
            f = DP(ChrP, n->chr)->flags;
            if ((f & 1) && !(f & 0x01000000) && !(f & 0x10)) {
                count++;
            }
        }
        h += 2;
    }
    return count;
}
#endif

int fn_8002B664(ChrNode* head) {
    ChrNode* n;
    int count;
    u32 f;

    if (!LISTS_READY()) {
        return 0;
    }
    count = 0;
    for (n = DP(ChrNode, head->next); n != NULL; n = DP(ChrNode, n->next)) {
        f = DP(ChrP, n->chr)->flags;
        if ((f & 1) && !(f & 0x01000000)) {
            count++;
        }
    }
    return count;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): solo registros/orden (bucle sobre las 4 cabezas). El DOL usa el asm original;
 * el port, el C. */
asm int fn_8002B6D8(void) {
    nofralloc
    lis r3, lbl_802261C8@ha
    addi r5, r3, lbl_802261C8@l
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    beq lbl_8002B710
    lwz r0, 0x4(r5)
    cmplwi r0, 0x0
    beq lbl_8002B710
    lwz r0, 0x8(r5)
    cmplwi r0, 0x0
    beq lbl_8002B710
    lwz r0, 0xc(r5)
    cmplwi r0, 0x0
    bne lbl_8002B718
lbl_8002B710:
    li r3, 0x0
    blr
lbl_8002B718:
    li r0, 0x2
    li r3, 0x0
    li r7, 0x0
    mtctr r0
lbl_8002B728:
    lwz r4, 0x0(r5)
    lwz r8, 0xc(r4)
    b lbl_8002B760
lbl_8002B734:
    lwz r4, 0x0(r8)
    lwz r6, 0x0(r4)
    clrlwi. r0, r6, 31
    beq lbl_8002B75C
    lwz r0, 0x134(r4)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_8002B75C
    rlwinm. r0, r6, 0, 7, 7
    bne lbl_8002B75C
    addi r3, r3, 0x1
lbl_8002B75C:
    lwz r8, 0xc(r8)
lbl_8002B760:
    cmplwi r8, 0x0
    bne lbl_8002B734
    lwzu r4, 0x4(r5)
    lwz r8, 0xc(r4)
    b lbl_8002B7A0
lbl_8002B774:
    lwz r4, 0x0(r8)
    lwz r6, 0x0(r4)
    clrlwi. r0, r6, 31
    beq lbl_8002B79C
    lwz r0, 0x134(r4)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_8002B79C
    rlwinm. r0, r6, 0, 7, 7
    bne lbl_8002B79C
    addi r3, r3, 0x1
lbl_8002B79C:
    lwz r8, 0xc(r8)
lbl_8002B7A0:
    cmplwi r8, 0x0
    bne lbl_8002B774
    addi r5, r5, 0x4
    addi r7, r7, 0x1
    bdnz lbl_8002B728
    blr
}
#else
int fn_8002B6D8(void) {
    ChrHead* h = lbl_802261C8;
    ChrNode* n;
    ChrP* c;
    int count;
    int i;
    u32 f;

    if (!LISTS_READY()) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 2; i++) {
        for (n = DP(ChrNode, GVP(ChrNode, h[0])->next); n != NULL; n = DP(ChrNode, n->next)) {
            c = DP(ChrP, n->chr);
            f = c->flags;
            if ((f & 1) && !(c->flags134 & 0x200) && !(f & 0x01000000)) {
                count++;
            }
        }
        for (n = DP(ChrNode, GVP(ChrNode, h[1])->next); n != NULL; n = DP(ChrNode, n->next)) {
            c = DP(ChrP, n->chr);
            f = c->flags;
            if ((f & 1) && !(c->flags134 & 0x200) && !(f & 0x01000000)) {
                count++;
            }
        }
        h += 2;
    }
    return count;
}
#endif

ChrNode* fn_8002B7F8(ChrNode* n);

/* libera todos los nodos de un equipo */
void fn_8002B7B8(s32 team) {
    ChrNode* n = DP(ChrNode, HEAD(team)->next);

    while (n != NULL) {
        n = fn_8002B7F8(n);
    }
}

/* quita un nodo de su lista y devuelve el siguiente */
ChrNode* fn_8002B7F8(ChrNode* n) {
    ChrNode* prev = DP(ChrNode, n->prev);
    ChrNode* next;

    prev->next = n->next;
    next = DP(ChrNode, n->next);
    if (next != NULL) {
        DP_SET(next->prev, prev);
    }
    SLIB_M_Free(GADDR(lbl_80222BA8), n);
    return DP(ChrNode, prev->next);
}

/* añade un nodo vacío al final de un equipo */
ChrNode* fn_8002B84C(s32 team) {
    ChrNode* last = HEAD(team);
    ChrNode* n;

    while (last->next != 0) {
        last = DP(ChrNode, last->next);
    }
    n = (ChrNode*)F_LoadMalloc(lbl_80222BA8, sizeof(ChrNode));
    n->next = 0;
    DP_SET(n->prev, last);
    n->prevPartner = 0;
    n->nextPartner = 0;
    DP_SET(last->next, n);
    return n;
}

/* libera las 4 listas (opcode 4201) */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): solo registros/orden (bucle sobre las 4 cabezas). El DOL usa el asm original;
 * el port, el C. */
asm void fn_8002B8BC(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    lis r3, lbl_802261C8@ha
    stw r0, 0x24(r1)
    addi r4, r4, lbl_802261D8@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    addi r29, r3, lbl_802261C8@l
    lis r3, lbl_80222BA8@ha
    stw r28, 0x10(r1)
    addi r31, r3, lbl_80222BA8@l
    li r28, 0x0
    stw r30, 0x34(r4)
    stw r30, 0x30(r4)
lbl_8002B900:
    mr r3, r28
    bl fn_8002B7B8
    lwz r4, 0x0(r29)
    mr r3, r31
    bl SLIB_M_Free
    addi r28, r28, 0x1
    stw r30, 0x0(r29)
    cmpwi r28, 0x4
    addi r29, r29, 0x4
    blt lbl_8002B900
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
void fn_8002B8BC(void) {
    ChrHead* h = lbl_802261C8;
    int i = 0;

    CFG.unk34 = 0;
    CFG.nchr = 0;
    do {
        fn_8002B7B8(i);
        SLIB_M_Free(GADDR(lbl_80222BA8), GVP(void, *h));
        i++;
        GV(*h) = 0;
        h++;
    } while (i < 4);
}
#endif

/* crea las 4 listas vacías (opcode 4200) */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.22): solo registros/orden (bucle sobre las 4 cabezas). El DOL usa el asm original;
 * el port, el C. */
asm void fn_8002B948(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    lis r3, lbl_802261C8@ha
    stw r0, 0x24(r1)
    addi r4, r4, lbl_802261D8@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    addi r29, r3, lbl_802261C8@l
    lis r3, lbl_80222BA8@ha
    stw r28, 0x10(r1)
    addi r31, r3, lbl_80222BA8@l
    li r28, 0x0
    stw r30, 0x34(r4)
    stw r30, 0x30(r4)
    stw r30, 0x38(r4)
lbl_8002B990:
    mr r3, r31
    li r4, 0x14
    bl F_LoadMalloc
    stw r3, 0x0(r29)
    addi r28, r28, 0x1
    cmpwi r28, 0x4
    lwz r3, 0x0(r29)
    stw r30, 0xc(r3)
    lwz r3, 0x0(r29)
    addi r29, r29, 0x4
    stw r30, 0x10(r3)
    blt lbl_8002B990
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
void fn_8002B948(void) {
    ChrHead* h = lbl_802261C8;
    int i;

    CFG.unk34 = 0;
    CFG.nchr = 0;
    CFG.weight = 0;
    for (i = 0; i < 4; i++) {
        DP_SET(GV(*h), (ChrNode*)F_LoadMalloc(lbl_80222BA8, sizeof(ChrNode)));
        GVP(ChrNode, *h)->next = 0;
        GVP(ChrNode, *h)->prev = 0;
        h++;
    }
}
#endif

/* RKO (01/10/26 07:57) — T5.46: 0x8002B9E0-0x8002E2E8 (antes fuera de la TU). Declaraciones de lo que referencia el asm
 * (lbl_80222BA8, lbl_802261C8, lbl_802261D8, lbl_8022342C, fn_80012FCC y SLIB_MainPause__Fi ya están declarados arriba). */
#if defined(__MWERKS__)
void GLIB_DPrintf();
void HSD_Rand();
void SEQ_ReqLoadPrev__FPcii();
void TskFree();
void TskSendMsg();
void call_HSD_PadRumbleRemoveAll();
void file_sprintf_concat();
void fn_800116D0();
void fn_80014488();
void fn_800148DC();
void fn_8001B780();
void fn_8002E438();
void fn_8002E6DC();
void fn_8002F92C();
void fn_80030308();
void fn_80033CD0();
void fn_80033F80();
void fn_8003409C();
void fn_80037634();
void fn_8004D2E8();
void fn_8004D96C();
void fn_8004DAE8();
void fn_8005AC08();
void fn_8005D2F4();
void fn_80060ABC();
void fn_800878C4();
void fn_80099DAC();
void h4m_play();
extern u8 jumptable_80207930[];
extern u8 jumptable_80207950[];
extern u8 jumptable_8020797C[];
extern u8 jumptable_802079A8[];
extern u8 jumptable_802079D4[];
extern u8 jumptable_80207A00[];
extern u8 jumptable_80207A84[];
extern u8 jumptable_80207AF8[];
extern u8 jumptable_80207B6C[];
extern u8 jumptable_80207BDC[];
extern u8 jumptable_80207C14[];
extern u8 jumptable_80207C44[];
extern u8 jumptable_80207CB8[];
extern u8 jumptable_80207D24[];
extern u8 jumptable_80207D98[];
extern u8 lbl_801FE430[];
extern u8 lbl_801FE44C[];
extern u8 lbl_801FE458[];
extern u8 lbl_801FE644[];
extern u8 lbl_801FE650[];
extern u8 lbl_80222E64[];
extern u8 lbl_80222E70[];
extern u8 lbl_80222EB0[];
extern const u8 lbl_80278708[2];
extern const u8 lbl_8027870C[6];
extern const u8 lbl_80278714[3];
extern const u8 lbl_80278718[2];
extern const gf64 lbl_80278720;
void seq_init();
void seq_init_choice();
void stats_update_cumulative_play_time();
void fn_8002B9E0();
void fn_8002B9FC();
void fn_8002BACC();
void set_start_string_offset();
void fn_8002C6E0();
void fn_8002C71C();
void fn_8002C794();
void fn_8002C7D0();
void fn_8002C7FC();
void fn_8002C800();
void fn_8002C868();
void fn_8002C930();
void fn_8002C9B4();
void fn_8002D238();
void fn_8002D2C8();
void fn_8002D458();
void fn_8002D460();
void fn_8002D464();
void fn_8002D648();
void fn_8002D678();
void fn_8002D6C4();
void fn_8002D7A0();
void fn_8002D8A0();
void fn_8002D8E8();
void fn_8002D95C();
void fn_8002DA08();
void fn_8002DA78();
void fn_8002DAB4();
void fn_8002DB14();
void fn_8002DB2C();
void fn_8002DB54();
void fn_8002DB80();
void fn_8002DBE8();
void fn_8002DC68();
void fn_8002DD28();
void fn_8002DDD8();
void fn_8002DEB0();
void fn_8002DF34();
void seq_init_char_sel();
void fn_8002E03C();
void fn_8002E158();
void fn_8002E170();
void story_ending();
void seq_init_story();
void fn_8002E2BC();

asm void fn_8002B9E0() {
    nofralloc
    li r0, 0x0
    lis r3, lbl_802261C8@ha
    stwu r0, lbl_802261C8@l(r3)
    stw r0, 0x4(r3)
    stw r0, 0x8(r3)
    stw r0, 0xc(r3)
    blr
}

asm void fn_8002B9FC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lis r3, lbl_801FE430@ha
    lha r4, 0x7f4(r29)
    addi r3, r3, lbl_801FE430@l
    lha r5, 0x7f6(r29)
    lha r6, 0x7e0(r29)
    addi r4, r4, 0x1
    addi r5, r5, 0x1
    crclr 6
    bl GLIB_DPrintf
    lis r3, lbl_801FE44C@ha
    lha r4, 0x7f8(r29)
    addi r3, r3, lbl_801FE44C@l
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8002BAA4
    la r3, lbl_80278708(r2)
    crclr 6
    bl GLIB_DPrintf
    mr r31, r29
    li r30, 0x0
    b lbl_8002BA8C
lbl_8002BA74:
    lha r4, 0x7e2(r31)
    la r3, lbl_8027870C(r2)
    crclr 6
    bl GLIB_DPrintf
    addi r31, r31, 0x2
    addi r30, r30, 0x1
lbl_8002BA8C:
    lha r0, 0x7f6(r29)
    cmpw r30, r0
    blt lbl_8002BA74
    la r3, lbl_80278714(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_8002BAA4:
    la r3, lbl_80278718(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8002BACC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    li r12, -0x1
    addi r11, r3, 0x558
    stw r0, 0x34(r1)
    stmw r24, 0x10(r1)
    li r31, 0x0
    li r29, 0x0
    li r28, 0x0
    lwz r30, 0x7d8(r3)
    cmplwi r30, 0x0
    beq lbl_8002C6C4
    lwz r4, 0x0(r3)
    clrrwi. r0, r4, 31
    bne lbl_8002BB10
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_8002C6C4
lbl_8002BB10:
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 13, 13
    bne lbl_8002C6C4
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8002BB44
    lha r0, 0x7f8(r3)
    cmpwi r0, 0x0
    bge lbl_8002BB44
    li r0, 0x0
    sth r0, 0x7e0(r3)
    sth r0, 0x7f4(r3)
    sth r0, 0x7f6(r3)
lbl_8002BB44:
    lwz r0, 0x148(r3)
    rlwinm r0, r0, 0, 8, 5
    stw r0, 0x148(r3)
    lha r0, 0x7f8(r3)
    lwz r4, 0x250(r3)
    cmpwi r0, 0x0
    extsh r0, r4
    blt lbl_8002BB80
    lwz r0, 0x148(r3)
    oris r0, r0, 0x100
    stw r0, 0x148(r3)
    lha r0, 0x7f8(r3)
    slwi r0, r0, 1
    add r4, r3, r0
    lha r0, 0x7e2(r4)
lbl_8002BB80:
    lis r4, jumptable_802079D4@ha
    extsh r0, r0
    addi r4, r4, jumptable_802079D4@l
    li r9, 0x0
lbl_8002BB90:
    lwz r6, 0x0(r30)
    cmplwi r6, 0x0
    beq lbl_8002C5E8
    lwz r5, 0x38(r3)
    beq lbl_8002BBB4
    lwz r5, 0x1c(r5)
    lwz r5, 0x5c(r5)
    add r5, r5, r6
    b lbl_8002BBB8
lbl_8002BBB4:
    li r5, 0x0
lbl_8002BBB8:
    lha r6, 0x0(r11)
    slwi r8, r6, 1
    lhzx r7, r5, r8
    cmplwi r7, 0xa
    bgt lbl_8002C5D4
    slwi r7, r7, 2
    lwzx r7, r4, r7
    mtctr r7
    bctr
    li r5, 0x0
    li r29, 0x1
    sth r5, 0x0(r11)
    b lbl_8002C5D4
    lwz r7, 0x128(r3)
    clrrwi. r7, r7, 31
    beq lbl_8002BCA8
    addi r7, r8, 0x2
    lhzx r8, r5, r7
    rlwinm. r7, r8, 0, 17, 17
    beq lbl_8002BC18
    clrlwi r7, r8, 20
    li r8, 0x1
    addi r7, r7, 0x1
    b lbl_8002BC20
lbl_8002BC18:
    li r8, 0x0
    li r7, 0x1
lbl_8002BC20:
    subf r26, r8, r7
    mtctr r26
    cmpw r8, r7
    bge lbl_8002BCA8
lbl_8002BC30:
    add r25, r6, r8
    addi r25, r25, 0x1
    slwi r25, r25, 1
    lhzx r25, r5, r25
    extsh r24, r25
    rlwinm. r25, r24, 0, 19, 19
    beq lbl_8002BC68
    lha r25, 0x7f4(r3)
    lha r26, 0x7f6(r3)
    cmpw r25, r26
    bne lbl_8002BCA0
    lwz r26, 0x12c(r3)
    rlwinm. r26, r26, 0, 25, 25
    bne lbl_8002BCA0
lbl_8002BC68:
    clrlwi r26, r24, 20
    cmpw r0, r26
    bne lbl_8002BCA0
    sth r24, 0x4(r11)
    li r5, -0x1
    li r6, 0x0
    sth r5, 0x6(r11)
    sth r6, 0x8(r11)
    lha r5, 0x0(r11)
    add r5, r7, r5
    addi r5, r5, 0x1
    sth r5, 0x0(r11)
    sth r6, 0x2(r11)
    b lbl_8002C5D4
lbl_8002BCA0:
    addi r8, r8, 0x1
    bdnz lbl_8002BC30
lbl_8002BCA8:
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
    lha r8, 0x7f6(r3)
    lha r25, 0x7f4(r3)
    cmpw r8, r25
    bne lbl_8002C5DC
    lwz r6, 0x128(r3)
    clrrwi. r6, r6, 31
    beq lbl_8002BD20
    lha r7, 0x4(r11)
    clrlwi r6, r7, 20
    cmpw r6, r0
    beq lbl_8002BCEC
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002BCEC:
    rlwinm. r6, r7, 0, 19, 19
    beq lbl_8002BD2C
    cmpw r25, r8
    beq lbl_8002BD08
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002BD08:
    lwz r6, 0x12c(r3)
    rlwinm. r6, r6, 0, 25, 25
    beq lbl_8002BD2C
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002BD20:
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002BD2C:
    lha r7, 0x6(r11)
    extsh. r6, r7
    blt lbl_8002BD50
    lha r6, 0x7f8(r3)
    cmpwi r6, 0x0
    bge lbl_8002BD50
    lwz r6, 0x2b4(r3)
    cmpw r7, r6
    blt lbl_8002C5D4
lbl_8002BD50:
    lwz r6, 0x148(r3)
    oris r6, r6, 0x200
    stw r6, 0x148(r3)
    lha r6, 0x0(r11)
    slwi r6, r6, 1
    add r6, r5, r6
    lhz r7, 0x4(r6)
    cmplwi r7, 0xa
    bgt lbl_8002BE1C
    lis r8, jumptable_802079A8@ha
    slwi r7, r7, 2
    addi r8, r8, jumptable_802079A8@l
    lwzx r7, r8, r7
    mtctr r7
    bctr
    lhz r10, 0x3be(r3)
    b lbl_8002BE1C
    lhz r10, 0x3c0(r3)
    b lbl_8002BE1C
    lhz r10, 0x3c6(r3)
    b lbl_8002BE1C
    lhz r10, 0x3ca(r3)
    b lbl_8002BE1C
    lhz r10, 0x3c8(r3)
    b lbl_8002BE1C
    lhz r7, 0x3c0(r3)
    lhz r8, 0x3be(r3)
    andi. r7, r7, 0x2270
    rlwimi r7, r8, 0, 28, 31
    clrlwi r10, r7, 16
    b lbl_8002BE1C
    lhz r5, 0x3c0(r3)
    lhz r6, 0x3be(r3)
    andi. r5, r5, 0x2270
    rlwimi r5, r6, 0, 28, 31
    clrlwi r10, r5, 16
    b lbl_8002C5D4
    lhz r7, 0x3c6(r3)
    lhz r8, 0x3be(r3)
    andi. r7, r7, 0x2270
    rlwimi r7, r8, 0, 28, 31
    clrlwi r10, r7, 16
    b lbl_8002BE1C
    lhz r8, 0x3be(r3)
    lhz r7, 0x3c0(r3)
    andi. r8, r8, 0x4f
    andi. r7, r7, 0x230
    or r7, r8, r7
    clrlwi r10, r7, 16
    b lbl_8002BE1C
    lhz r10, 0x3c4(r3)
lbl_8002BE1C:
    lwz r8, 0x154(r3)
    rlwinm. r7, r8, 0, 9, 9
    beq lbl_8002BE30
    rlwinm r7, r10, 0, 19, 17
    clrlwi r10, r7, 16
lbl_8002BE30:
    rlwinm. r7, r8, 0, 11, 11
    beq lbl_8002BE40
    rlwinm r7, r10, 0, 28, 26
    clrlwi r10, r7, 16
lbl_8002BE40:
    rlwinm. r7, r8, 0, 10, 10
    beq lbl_8002BE50
    rlwinm r7, r10, 0, 27, 25
    clrlwi r10, r7, 16
lbl_8002BE50:
    lhz r7, 0xa(r6)
    cmplwi r7, 0x0
    bne lbl_8002BEB0
    lhz r7, 0x6(r6)
    clrlwi r8, r10, 16
    lhz r6, 0x8(r6)
    and r7, r8, r7
    cmpw r7, r6
    bne lbl_8002C5D4
    lha r6, 0x2(r11)
    addi r6, r6, 0x1
    sth r6, 0x2(r11)
    lha r7, 0x0(r11)
    lha r8, 0x2(r11)
    slwi r6, r7, 1
    addi r6, r6, 0x2
    lhzx r6, r5, r6
    cmpw r8, r6
    blt lbl_8002C5D4
    addi r7, r7, 0x6
    li r6, 0x0
    sth r7, 0x0(r11)
    sth r6, 0x2(r11)
    b lbl_8002BBB8
lbl_8002BEB0:
    lhz r7, 0x6(r6)
    clrlwi r8, r10, 16
    lhz r6, 0x8(r6)
    and r7, r8, r7
    and. r6, r7, r6
    beq lbl_8002C5D4
    lha r6, 0x2(r11)
    addi r6, r6, 0x1
    sth r6, 0x2(r11)
    lha r7, 0x0(r11)
    lha r8, 0x2(r11)
    slwi r6, r7, 1
    addi r6, r6, 0x2
    lhzx r6, r5, r6
    cmpw r8, r6
    blt lbl_8002C5D4
    addi r7, r7, 0x6
    li r6, 0x0
    sth r7, 0x0(r11)
    sth r6, 0x2(r11)
    b lbl_8002BBB8
    lha r8, 0x7f6(r3)
    lha r25, 0x7f4(r3)
    cmpw r8, r25
    bne lbl_8002C5DC
    lwz r6, 0x128(r3)
    clrrwi. r6, r6, 31
    beq lbl_8002BF70
    lha r7, 0x4(r11)
    clrlwi r6, r7, 20
    cmpw r6, r0
    beq lbl_8002BF3C
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002BF3C:
    rlwinm. r6, r7, 0, 19, 19
    beq lbl_8002BF7C
    cmpw r25, r8
    beq lbl_8002BF58
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002BF58:
    lwz r6, 0x12c(r3)
    rlwinm. r6, r6, 0, 25, 25
    beq lbl_8002BF7C
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002BF70:
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002BF7C:
    lha r7, 0x6(r11)
    extsh. r6, r7
    blt lbl_8002BFA0
    lha r6, 0x7f8(r3)
    cmpwi r6, 0x0
    bge lbl_8002BFA0
    lwz r6, 0x2b4(r3)
    cmpw r7, r6
    blt lbl_8002C5D4
lbl_8002BFA0:
    lwz r6, 0x148(r3)
    oris r6, r6, 0x200
    stw r6, 0x148(r3)
    lha r6, 0x0(r11)
    slwi r6, r6, 1
    add r6, r5, r6
    lhz r7, 0x4(r6)
    cmplwi r7, 0xa
    bgt lbl_8002C06C
    lis r8, jumptable_8020797C@ha
    slwi r7, r7, 2
    addi r8, r8, jumptable_8020797C@l
    lwzx r7, r8, r7
    mtctr r7
    bctr
    lhz r10, 0x3be(r3)
    b lbl_8002C06C
    lhz r10, 0x3c0(r3)
    b lbl_8002C06C
    lhz r10, 0x3c6(r3)
    b lbl_8002C06C
    lhz r10, 0x3ca(r3)
    b lbl_8002C06C
    lhz r10, 0x3c8(r3)
    b lbl_8002C06C
    lhz r7, 0x3c0(r3)
    lhz r8, 0x3be(r3)
    andi. r7, r7, 0x2270
    rlwimi r7, r8, 0, 28, 31
    clrlwi r10, r7, 16
    b lbl_8002C06C
    lhz r5, 0x3c0(r3)
    lhz r6, 0x3be(r3)
    andi. r5, r5, 0x2270
    rlwimi r5, r6, 0, 28, 31
    clrlwi r10, r5, 16
    b lbl_8002C5D4
    lhz r7, 0x3c6(r3)
    lhz r8, 0x3be(r3)
    andi. r7, r7, 0x2270
    rlwimi r7, r8, 0, 28, 31
    clrlwi r10, r7, 16
    b lbl_8002C06C
    lhz r8, 0x3be(r3)
    lhz r7, 0x3c0(r3)
    andi. r8, r8, 0x4f
    andi. r7, r7, 0x230
    or r7, r8, r7
    clrlwi r10, r7, 16
    b lbl_8002C06C
    lhz r10, 0x3c4(r3)
lbl_8002C06C:
    lwz r8, 0x154(r3)
    rlwinm. r7, r8, 0, 9, 9
    beq lbl_8002C080
    rlwinm r7, r10, 0, 19, 17
    clrlwi r10, r7, 16
lbl_8002C080:
    rlwinm. r7, r8, 0, 11, 11
    beq lbl_8002C090
    rlwinm r7, r10, 0, 28, 26
    clrlwi r10, r7, 16
lbl_8002C090:
    rlwinm. r7, r8, 0, 10, 10
    beq lbl_8002C0A0
    rlwinm r7, r10, 0, 27, 25
    clrlwi r10, r7, 16
lbl_8002C0A0:
    lhz r7, 0x6(r6)
    clrlwi r8, r10, 16
    lhz r6, 0x8(r6)
    and r7, r8, r7
    and. r6, r7, r6
    beq lbl_8002C5D4
    lha r6, 0x2(r11)
    addi r6, r6, 0x1
    sth r6, 0x2(r11)
    lha r7, 0x0(r11)
    lha r8, 0x2(r11)
    slwi r6, r7, 1
    addi r6, r6, 0x2
    lhzx r6, r5, r6
    cmpw r8, r6
    blt lbl_8002C5D4
    addi r7, r7, 0x5
    li r6, 0x0
    sth r7, 0x0(r11)
    sth r6, 0x2(r11)
    b lbl_8002BBB8
    addi r6, r8, 0x2
    li r29, 0x0
    lhzx r6, r5, r6
    extsh r7, r6
    rlwinm. r6, r7, 0, 18, 18
    beq lbl_8002C144
    lha r6, 0x7f6(r3)
    mr r8, r3
    clrlwi r25, r7, 20
    mtctr r6
    cmpwi r6, 0x0
    ble lbl_8002C144
lbl_8002C124:
    lha r6, 0x7e2(r8)
    cmpw r25, r6
    bne lbl_8002C13C
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002C13C:
    addi r8, r8, 0x2
    bdnz lbl_8002C124
lbl_8002C144:
    lha r31, 0x8(r11)
    clrlwi r8, r7, 20
    li r6, -0x1
    li r7, 0x0
    sth r8, 0x4(r11)
    mr r12, r8
    li r28, 0x0
    sth r6, 0x6(r11)
    sth r7, 0x8(r11)
    lha r6, 0x0(r11)
    addi r6, r6, 0x2
    sth r6, 0x0(r11)
    sth r7, 0x2(r11)
    lha r6, 0x0(r11)
    slwi r6, r6, 1
    lhzx r5, r5, r6
    cmplwi r5, 0x0
    beq lbl_8002C5DC
    b lbl_8002C5D4
    addi r7, r8, 0x2
    li r6, 0x0
    lhzx r7, r5, r7
    slwi r7, r7, 8
    sth r7, 0x6(r11)
    lha r7, 0x0(r11)
    slwi r7, r7, 1
    addi r7, r7, 0x4
    lhzx r5, r5, r7
    slwi r5, r5, 8
    sth r5, 0x8(r11)
    lha r5, 0x0(r11)
    addi r5, r5, 0x3
    sth r5, 0x0(r11)
    sth r6, 0x2(r11)
    b lbl_8002C5D4
    lha r8, 0x7f6(r3)
    lha r25, 0x7f4(r3)
    cmpw r8, r25
    bne lbl_8002C5DC
    lwz r7, 0x128(r3)
    clrrwi. r7, r7, 31
    beq lbl_8002C250
    addi r6, r6, 0x5
    lwz r26, 0x12c(r3)
    slwi r6, r6, 1
    lwzx r6, r5, r6
    and. r6, r26, r6
    beq lbl_8002C5D4
    lha r7, 0x4(r11)
    clrlwi r6, r7, 20
    cmpw r6, r0
    beq lbl_8002C220
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002C220:
    rlwinm. r6, r7, 0, 19, 19
    beq lbl_8002C25C
    cmpw r25, r8
    beq lbl_8002C23C
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002C23C:
    rlwinm. r6, r26, 0, 25, 25
    beq lbl_8002C25C
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002C250:
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002C25C:
    lha r7, 0x6(r11)
    extsh. r6, r7
    blt lbl_8002C280
    lha r6, 0x7f8(r3)
    cmpwi r6, 0x0
    bge lbl_8002C280
    lwz r6, 0x2b4(r3)
    cmpw r7, r6
    blt lbl_8002C5D4
lbl_8002C280:
    lwz r6, 0x148(r3)
    oris r6, r6, 0x200
    stw r6, 0x148(r3)
    lha r6, 0x0(r11)
    slwi r6, r6, 1
    add r6, r5, r6
    lhz r7, 0x4(r6)
    cmplwi r7, 0xa
    bgt lbl_8002C34C
    lis r8, jumptable_80207950@ha
    slwi r7, r7, 2
    addi r8, r8, jumptable_80207950@l
    lwzx r7, r8, r7
    mtctr r7
    bctr
    lhz r10, 0x3be(r3)
    b lbl_8002C34C
    lhz r10, 0x3c0(r3)
    b lbl_8002C34C
    lhz r10, 0x3c6(r3)
    b lbl_8002C34C
    lhz r10, 0x3ca(r3)
    b lbl_8002C34C
    lhz r10, 0x3c8(r3)
    b lbl_8002C34C
    lhz r7, 0x3c0(r3)
    lhz r8, 0x3be(r3)
    andi. r7, r7, 0x2270
    rlwimi r7, r8, 0, 28, 31
    clrlwi r10, r7, 16
    b lbl_8002C34C
    lhz r5, 0x3c0(r3)
    lhz r6, 0x3be(r3)
    andi. r5, r5, 0x2270
    rlwimi r5, r6, 0, 28, 31
    clrlwi r10, r5, 16
    b lbl_8002C5D4
    lhz r7, 0x3c6(r3)
    lhz r8, 0x3be(r3)
    andi. r7, r7, 0x2270
    rlwimi r7, r8, 0, 28, 31
    clrlwi r10, r7, 16
    b lbl_8002C34C
    lhz r8, 0x3be(r3)
    lhz r7, 0x3c0(r3)
    andi. r8, r8, 0x4f
    andi. r7, r7, 0x230
    or r7, r8, r7
    clrlwi r10, r7, 16
    b lbl_8002C34C
    lhz r10, 0x3c4(r3)
lbl_8002C34C:
    lwz r8, 0x154(r3)
    rlwinm. r7, r8, 0, 11, 11
    beq lbl_8002C360
    rlwinm r7, r10, 0, 28, 26
    clrlwi r10, r7, 16
lbl_8002C360:
    rlwinm. r7, r8, 0, 10, 10
    beq lbl_8002C370
    rlwinm r7, r10, 0, 27, 25
    clrlwi r10, r7, 16
lbl_8002C370:
    lhz r7, 0x6(r6)
    clrlwi r8, r10, 16
    lhz r6, 0x8(r6)
    and r7, r8, r7
    cmpw r7, r6
    bne lbl_8002C5D4
    lha r6, 0x2(r11)
    addi r6, r6, 0x1
    sth r6, 0x2(r11)
    lha r7, 0x0(r11)
    lha r8, 0x2(r11)
    slwi r6, r7, 1
    addi r6, r6, 0x2
    lhzx r6, r5, r6
    cmpw r8, r6
    blt lbl_8002C5D4
    addi r7, r7, 0x7
    li r6, 0x0
    sth r7, 0x0(r11)
    sth r6, 0x2(r11)
    b lbl_8002BBB8
    lwz r7, 0x128(r3)
    clrrwi. r7, r7, 31
    bne lbl_8002C3DC
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002C3DC:
    addi r7, r8, 0x2
    lhzx r7, r5, r7
    cmplwi r7, 0x7
    bgt lbl_8002C460
    lis r8, jumptable_80207930@ha
    slwi r7, r7, 2
    addi r8, r8, jumptable_80207930@l
    lwzx r7, r8, r7
    mtctr r7
    bctr
    lwz r7, 0x40(r3)
    lwz r27, 0x128(r7)
    b lbl_8002C460
    lwz r7, 0x40(r3)
    lwz r27, 0x138(r7)
    b lbl_8002C460
    lwz r7, 0x40(r3)
    lwz r27, 0x140(r7)
    b lbl_8002C460
    lwz r7, 0x40(r3)
    lwz r27, 0x12c(r7)
    b lbl_8002C460
    lwz r7, 0x40(r3)
    lwz r27, 0x130(r7)
    b lbl_8002C460
    lwz r7, 0x40(r3)
    lwz r27, 0x13c(r7)
    b lbl_8002C460
    lwz r7, 0x40(r3)
    lwz r27, 0x144(r7)
    b lbl_8002C460
    lwz r7, 0x40(r3)
    lwz r27, 0x134(r7)
lbl_8002C460:
    addi r6, r6, 0x2
    slwi r6, r6, 1
    lwzx r6, r5, r6
    and. r6, r27, r6
    beq lbl_8002C5D4
    lha r6, 0x0(r11)
    addi r6, r6, 0x4
    sth r6, 0x0(r11)
    b lbl_8002BBB8
    addi r7, r8, 0x2
    li r29, 0x0
    lhzx r7, r5, r7
    extsh r26, r7
    rlwinm. r7, r26, 0, 18, 18
    beq lbl_8002C4D4
    lha r7, 0x7f6(r3)
    mr r8, r3
    clrlwi r25, r26, 20
    mtctr r7
    cmpwi r7, 0x0
    ble lbl_8002C4D4
lbl_8002C4B4:
    lha r7, 0x7e2(r8)
    cmpw r25, r7
    bne lbl_8002C4CC
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002C4CC:
    addi r8, r8, 0x2
    bdnz lbl_8002C4B4
lbl_8002C4D4:
    addi r6, r6, 0x2
    clrlwi r8, r26, 20
    slwi r6, r6, 1
    lha r31, 0x8(r11)
    lwzx r28, r5, r6
    li r6, -0x1
    li r7, 0x0
    mr r12, r8
    sth r8, 0x4(r11)
    sth r6, 0x6(r11)
    sth r7, 0x8(r11)
    lha r6, 0x0(r11)
    addi r6, r6, 0x4
    sth r6, 0x0(r11)
    sth r7, 0x2(r11)
    lha r6, 0x0(r11)
    slwi r6, r6, 1
    lhzx r5, r5, r6
    cmplwi r5, 0x0
    beq lbl_8002C5DC
    b lbl_8002C5D4
    addi r6, r8, 0x2
    lwz r7, 0x28c(r3)
    lhzx r6, r5, r6
    extsh r6, r6
    cmpw r7, r6
    bge lbl_8002C54C
    lwz r6, 0x854(r3)
    rlwinm. r6, r6, 0, 28, 28
    beq lbl_8002C55C
lbl_8002C54C:
    lha r6, 0x0(r11)
    addi r6, r6, 0x2
    sth r6, 0x0(r11)
    b lbl_8002BBB8
lbl_8002C55C:
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
    addi r7, r8, 0x2
    lhzx r7, r5, r7
    cmplwi r7, 0x0
    bne lbl_8002C5A8
    addi r7, r6, 0x2
    lwz r8, 0x854(r3)
    slwi r7, r7, 1
    lwzx r7, r5, r7
    and. r7, r8, r7
    beq lbl_8002C59C
    li r5, 0x0
    sth r5, 0x0(r11)
    b lbl_8002C5D4
lbl_8002C59C:
    addi r6, r6, 0x4
    sth r6, 0x0(r11)
    b lbl_8002BBB8
lbl_8002C5A8:
    addi r7, r6, 0x2
    lwz r8, 0x854(r3)
    slwi r7, r7, 1
    lwzx r7, r5, r7
    and. r7, r8, r7
    beq lbl_8002C5CC
    addi r6, r6, 0x4
    sth r6, 0x0(r11)
    b lbl_8002BBB8
lbl_8002C5CC:
    li r5, 0x0
    sth r5, 0x0(r11)
lbl_8002C5D4:
    addi r30, r30, 0x4
    addi r11, r11, 0xa
lbl_8002C5DC:
    addi r9, r9, 0x1
    cmpwi r9, 0x40
    blt lbl_8002BB90
lbl_8002C5E8:
    cmpwi r29, 0x0
    beq lbl_8002C628
    li r0, 0x8
    addi r5, r3, 0x558
    li r4, 0x0
    mtctr r0
lbl_8002C600:
    sth r4, 0x0(r5)
    sth r4, 0xa(r5)
    sth r4, 0x14(r5)
    sth r4, 0x1e(r5)
    sth r4, 0x28(r5)
    sth r4, 0x32(r5)
    sth r4, 0x3c(r5)
    sth r4, 0x46(r5)
    addi r5, r5, 0x50
    bdnz lbl_8002C600
lbl_8002C628:
    extsh. r0, r12
    blt lbl_8002C6C4
    lha r4, 0x7f6(r3)
    lha r0, 0x7f4(r3)
    cmpw r4, r0
    bne lbl_8002C6C4
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8002C660
    lha r0, 0x7f8(r3)
    cmpwi r0, 0x0
    bge lbl_8002C660
    lwz r0, 0x2bc(r3)
    sth r0, 0x7e0(r3)
lbl_8002C660:
    lha r0, 0x7f6(r3)
    slwi r0, r0, 1
    add r4, r3, r0
    sth r12, 0x7e2(r4)
    lha r0, 0x7f6(r3)
    slwi r0, r0, 1
    add r4, r3, r0
    sth r31, 0x7e6(r4)
    lha r0, 0x7f6(r3)
    slwi r0, r0, 2
    add r4, r3, r0
    stw r28, 0x7ec(r4)
    lha r0, 0x7f6(r3)
    sth r0, 0x7f8(r3)
    lha r4, 0x7f6(r3)
    addi r0, r4, 0x1
    srwi r4, r0, 31
    clrlwi r0, r0, 31
    xor r0, r0, r4
    subf r0, r4, r0
    sth r0, 0x7f6(r3)
    lwz r0, 0x550(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8002C6C4
    bl fn_80060ABC
lbl_8002C6C4:
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void set_start_string_offset() {
    nofralloc
    stw r4, 0x7d8(r3)
    blr
}

asm void fn_8002C6E0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x0
    mr r5, r3
    stw r0, 0x14(r1)
    li r0, -0x1
    sth r4, 0x7f6(r3)
    addi r3, r5, 0x558
    sth r4, 0x7f4(r5)
    sth r0, 0x7f8(r5)
    bl fn_8002C71C
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002C71C() {
    nofralloc
    li r0, 0x8
    mtctr r0
lbl_8002C724:
    li r0, 0x0
    sth r0, 0x0(r3)
    sth r0, 0x2(r3)
    sth r0, 0x4(r3)
    sth r0, 0xa(r3)
    sth r0, 0xc(r3)
    sth r0, 0xe(r3)
    sth r0, 0x14(r3)
    sth r0, 0x16(r3)
    sth r0, 0x18(r3)
    sth r0, 0x1e(r3)
    sth r0, 0x20(r3)
    sth r0, 0x22(r3)
    sth r0, 0x28(r3)
    sth r0, 0x2a(r3)
    sth r0, 0x2c(r3)
    sth r0, 0x32(r3)
    sth r0, 0x34(r3)
    sth r0, 0x36(r3)
    sth r0, 0x3c(r3)
    sth r0, 0x3e(r3)
    sth r0, 0x40(r3)
    sth r0, 0x46(r3)
    sth r0, 0x48(r3)
    sth r0, 0x4a(r3)
    addi r3, r3, 0x50
    bdnz lbl_8002C724
    blr
}

asm void fn_8002C794() {
    nofralloc
    lis r6, 0x41c6
    lwz r7, 0x10(r3)
    addi r6, r6, 0x4e6d
    subf r0, r4, r5
    mullw r5, r7, r6
    addi r5, r5, 0x3039
    stw r5, 0x10(r3)
    lwz r3, 0x10(r3)
    srawi r3, r3, 16
    addze r3, r3
    clrlwi r3, r3, 17
    mullw r0, r3, r0
    srwi r0, r0, 15
    add r3, r4, r0
    blr
}

asm void fn_8002C7D0() {
    nofralloc
    lis r4, 0x41c6
    lwz r5, 0x10(r3)
    addi r0, r4, 0x4e6d
    mullw r4, r5, r0
    addi r0, r4, 0x3039
    stw r0, 0x10(r3)
    lwz r0, 0x10(r3)
    srawi r0, r0, 16
    addze r0, r0
    clrlwi r3, r0, 17
    blr
}

asm void fn_8002C7FC() {
    nofralloc
    blr
}

asm void fn_8002C800() {
    nofralloc
    lwz r4, 0x18(r3)
    li r0, 0x3
    cmpwi r4, 0x4
    bge lbl_8002C814
    mr r0, r4
lbl_8002C814:
    lwz r4, 0x44(r3)
    cmplwi r4, 0x0
    bne lbl_8002C838
    lis r3, lbl_80222EB0@ha
    slwi r0, r0, 6
    addi r3, r3, lbl_80222EB0@l
    add r3, r3, r0
    lwz r3, 0x24(r3)
    blr
lbl_8002C838:
    lwz r0, 0x10(r3)
    cmpwi r0, 0x0
    bne lbl_8002C84C
    lwz r3, 0x14(r4)
    blr
lbl_8002C84C:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 10, 10
    beq lbl_8002C860
    li r3, 0x0
    blr
lbl_8002C860:
    lwz r3, 0x14(r4)
    blr
}

asm void fn_8002C868() {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stw r31, 0x10c(r1)
    mr r31, r3
    lwz r0, 0xc(r3)
    cmpwi r0, 0x0
    beq lbl_8002C890
    li r3, 0x0
    b lbl_8002C91C
lbl_8002C890:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8002C900
    li r0, 0x0
    addi r3, r1, 0x8
    stw r0, 0x44(r31)
    li r4, 0x1
    li r6, 0x0
    li r7, 0xa
    lwz r5, 0x1c(r31)
    la r8, lbl_80278720(r2)
    bl file_sprintf_concat
    addi r3, r1, 0x8
    li r4, 0xb
    li r5, 0x0
    bl SEQ_ReqLoadPrev__FPcii
    cmplwi r3, 0x0
    bne lbl_8002C8DC
    b lbl_8002C91C
lbl_8002C8DC:
    lwz r4, 0x1c(r3)
    stw r31, 0x68(r4)
    lwz r3, 0x1c(r3)
    lwz r0, 0x50(r3)
    stw r0, 0x44(r31)
    bl HSD_Rand
    lwz r4, 0x44(r31)
    srawi r0, r3, 8
    stw r0, 0x10(r4)
lbl_8002C900:
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    beq lbl_8002C918
    lwz r0, 0x0(r31)
    ori r0, r0, 0x2
    stw r0, 0x0(r31)
lbl_8002C918:
    lwz r3, 0x44(r31)
lbl_8002C91C:
    lwz r0, 0x114(r1)
    lwz r31, 0x10c(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm void fn_8002C930() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_802261D8@l
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8002C95C
    li r3, 0x0
    bl fn_8002C9B4
lbl_8002C95C:
    lwz r3, 0x10(r31)
    bl stats_update_cumulative_play_time
    lwz r3, 0x24(r31)
    lwz r0, 0x10(r31)
    addi r3, r3, 0x1
    cmpwi r0, 0xb
    stw r3, 0x24(r31)
    beq lbl_8002C994
    bge lbl_8002C9A0
    cmpwi r0, 0x8
    bge lbl_8002C9A0
    cmpwi r0, 0x0
    bge lbl_8002C994
    b lbl_8002C9A0
lbl_8002C994:
    lwz r3, 0x20(r31)
    addi r0, r3, 0x1
    stw r0, 0x20(r31)
lbl_8002C9A0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002C9B4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    lis r4, lbl_801FE458@ha
    stw r0, 0x24(r1)
    addi r0, r3, lbl_802261D8@l
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_801FE458@l
    stw r30, 0x18(r1)
    mr r30, r0
    stw r29, 0x14(r1)
    bl fn_800148DC
    lis r4, lbl_80222BA8@ha
    mr r29, r3
    addi r3, r4, lbl_80222BA8@l
    bl fn_80012FCC
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    bne lbl_8002CA14
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D21C
lbl_8002CA14:
    cmpwi r29, 0x4
    bgt lbl_8002D21C
    bl call_HSD_PadRumbleRemoveAll
    lwz r3, 0x0(r30)
    lwz r0, 0x10(r30)
    rlwinm r3, r3, 0, 26, 24
    cmplwi r0, 0xd
    stw r3, 0x0(r30)
    bgt lbl_8002D21C
    lis r3, jumptable_80207BDC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207BDC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D21C
    lwz r0, 0x80(r30)
    li r3, 0x0
    stw r0, 0x140(r30)
    bl fn_8002D678
    cmpwi r3, 0x0
    bne lbl_8002CA88
    li r0, 0x4
    li r3, 0x8
    stw r0, 0x18(r30)
    bl fn_8002DF34
    b lbl_8002D21C
lbl_8002CA88:
    li r3, 0x8
    li r4, 0x0
    bl seq_init_char_sel
    b lbl_8002D21C
    lis r3, lbl_802261D8@ha
    lwz r4, 0x80(r30)
    addi r3, r3, lbl_802261D8@l
    li r5, 0x1
    lwz r0, 0x9c(r3)
    mr r6, r30
    stw r4, 0x140(r30)
    lwz r4, 0x7c(r30)
    stw r5, 0x80(r30)
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8002CB04
lbl_8002CAC8:
    lha r0, 0x152(r6)
    cmpwi r0, 0x2
    bne lbl_8002CAFC
    lha r3, 0x18c(r6)
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    mulli r3, r0, 0x14
    addi r0, r3, 0x218
    add r3, r6, r0
    stw r3, 0x148(r30)
    lha r0, 0x4(r3)
    stw r0, 0x80(r30)
lbl_8002CAFC:
    addi r6, r6, 0x2bc
    bdnz lbl_8002CAC8
lbl_8002CB04:
    lwz r3, 0x60(r30)
    lwz r0, 0x64(r30)
    stw r3, 0x48(r30)
    stw r0, 0x4c(r30)
    bl fn_8005D2F4
    lwz r6, 0x6c(r30)
    li r5, 0x4
    li r4, 0xa
    li r0, 0x40
    stw r3, 0x58(r30)
    lwz r3, 0x221c(r30)
    stw r6, 0x98(r30)
    stw r5, 0x18(r30)
    stw r4, 0x10(r30)
    stw r0, 0x0(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1000
    stw r0, 0x0(r3)
    b lbl_8002D21C
    lwz r0, 0x14(r30)
    cmplwi r0, 0x1b
    bgt lbl_8002CCEC
    lis r3, jumptable_80207B6C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207B6C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x225c(r30)
    cmpwi r0, 0x2
    beq lbl_8002CBC8
    bge lbl_8002CB90
    cmpwi r0, 0x0
    bge lbl_8002CB9C
    b lbl_8002D21C
lbl_8002CB90:
    cmpwi r0, 0x4
    bge lbl_8002D21C
    b lbl_8002CBD4
lbl_8002CB9C:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8002CBBC
    li r3, 0x3
    bl fn_8002D648
    li r0, 0x2
    stw r0, 0x225c(r30)
    b lbl_8002D21C
lbl_8002CBBC:
    li r3, 0x0
    bl story_ending
    b lbl_8002D21C
lbl_8002CBC8:
    li r3, 0x0
    bl fn_8002E438
    b lbl_8002D21C
lbl_8002CBD4:
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D21C
    lwz r0, 0x8(r30)
    clrlwi. r0, r0, 31
    beq lbl_8002CC64
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lha r3, 0x18c(r4)
    lwz r0, 0x7c(r4)
    cmpw r3, r0
    bne lbl_8002CC58
    lwz r0, 0x404(r4)
    cmpwi r0, 0x17
    bne lbl_8002CC58
    lwz r0, 0x225c(r30)
    cmpwi r0, 0x2
    beq lbl_8002CC44
    bge lbl_8002CC2C
    cmpwi r0, 0x0
    bge lbl_8002CC38
    b lbl_8002D21C
lbl_8002CC2C:
    cmpwi r0, 0x4
    bge lbl_8002D21C
    b lbl_8002CC4C
lbl_8002CC38:
    li r3, 0x0
    bl seq_init_story
    b lbl_8002D21C
lbl_8002CC44:
    li r0, 0x3
    stw r0, 0x225c(r30)
lbl_8002CC4C:
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D21C
lbl_8002CC58:
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D21C
lbl_8002CC64:
    lwz r0, 0x225c(r30)
    cmpwi r0, 0x2
    beq lbl_8002CC98
    bge lbl_8002CC80
    cmpwi r0, 0x0
    bge lbl_8002CC8C
    b lbl_8002D21C
lbl_8002CC80:
    cmpwi r0, 0x4
    bge lbl_8002D21C
    b lbl_8002CCAC
lbl_8002CC8C:
    li r3, 0x0
    bl seq_init_story
    b lbl_8002D21C
lbl_8002CC98:
    li r3, 0x0
    bl story_ending
    li r0, 0x3
    stw r0, 0x225c(r30)
    b lbl_8002D21C
lbl_8002CCAC:
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D21C
    lwz r0, 0x225c(r30)
    cmpwi r0, 0x3
    beq lbl_8002CCE0
    bge lbl_8002D21C
    cmpwi r0, 0x0
    bge lbl_8002CCD4
    b lbl_8002D21C
lbl_8002CCD4:
    li r3, 0x0
    bl fn_8002E438
    b lbl_8002D21C
lbl_8002CCE0:
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D21C
lbl_8002CCEC:
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D21C
    lwz r0, 0x14(r30)
    cmplwi r0, 0x1c
    bgt lbl_8002D21C
    lis r3, jumptable_80207AF8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207AF8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    bl fn_80033F80
    li r3, 0x8
    bl fn_8002DD28
    b lbl_8002D21C
    li r3, 0x8
    bl fn_8002DD28
    b lbl_8002D21C
    li r3, 0x8
    bl fn_8002DD28
    b lbl_8002D21C
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D21C
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8002CD74
    li r0, 0x4
    li r3, 0x8
    stw r0, 0x18(r30)
    bl fn_8002DF34
    b lbl_8002D21C
lbl_8002CD74:
    lwz r4, 0xa0(r30)
    lis r3, 0xf
    lwz r5, 0x84(r30)
    addi r0, r3, 0x423f
    addi r3, r4, 0x1
    addi r4, r5, 0x1
    stw r3, 0xa0(r30)
    cmpw r3, r0
    stw r4, 0x84(r30)
    ble lbl_8002CDA0
    stw r0, 0xa0(r30)
lbl_8002CDA0:
    li r3, 0x0
    bl fn_80033F80
    li r3, 0x0
    bl fn_8002D8E8
    li r3, 0x8
    li r4, 0x0
    bl seq_init_char_sel
    b lbl_8002D21C
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8002CDEC
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8002CDEC
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D21C
lbl_8002CDEC:
    li r3, 0x0
    bl fn_8002D8E8
    li r3, 0x8
    li r4, 0x0
    bl seq_init_char_sel
    b lbl_8002D21C
    lwz r0, 0x14(r30)
    cmplwi r0, 0x1c
    bgt lbl_8002D21C
    lis r3, jumptable_80207A84@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207A84@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x4
    li r3, 0x1
    stw r0, 0x18(r30)
    bl fn_80033F80
    li r3, 0xa
    li r0, 0x40
    stw r3, 0x10(r30)
    stw r0, 0x0(r30)
    b lbl_8002D21C
    li r3, 0x8
    li r4, 0x0
    bl seq_init_char_sel
    b lbl_8002D21C
    li r3, 0x0
    bl fn_8002E2BC
    cmpwi r3, 0x0
    bne lbl_8002D21C
    lwz r3, 0x14(r30)
    cmpwi r3, 0x12
    beq lbl_8002CF54
    li r0, 0x4
    cmpwi r3, 0x4
    stw r0, 0x18(r30)
    beq lbl_8002CEA4
    bge lbl_8002CE98
    cmpwi r3, 0x2
    beq lbl_8002CEA4
    b lbl_8002CF20
lbl_8002CE98:
    cmpwi r3, 0x1a
    bge lbl_8002CF20
    b lbl_8002CF20
lbl_8002CEA4:
    lha r0, 0x152(r30)
    cmpwi r0, 0x2
    bne lbl_8002CF20
    lha r0, 0x40e(r30)
    cmpwi r0, 0x2
    bne lbl_8002CF20
    lis r3, lbl_802261D8@ha
    li r4, 0x1
    addi r3, r3, lbl_802261D8@l
    stw r4, 0x80(r30)
    lwz r0, 0x9c(r3)
    mr r5, r30
    lwz r4, 0x7c(r30)
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8002CF20
lbl_8002CEE4:
    lhz r0, 0x14c(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8002CF18
    lha r3, 0x18c(r5)
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    mulli r3, r0, 0x14
    addi r0, r3, 0x218
    add r3, r5, r0
    stw r3, 0x148(r30)
    lha r0, 0x4(r3)
    stw r0, 0x80(r30)
lbl_8002CF18:
    addi r5, r5, 0x2bc
    bdnz lbl_8002CEE4
lbl_8002CF20:
    lwz r0, 0x80(r30)
    li r3, 0x8
    stw r0, 0x140(r30)
    bl fn_8002DF34
    b lbl_8002D21C
    li r3, 0x0
    bl fn_8002F92C
    li r3, 0x2
    bl seq_init_choice
    b lbl_8002D21C
    li r3, 0x8
    bl fn_8002DF34
    b lbl_8002D21C
lbl_8002CF54:
    lwz r0, 0x84(r30)
    cmplwi r0, 0x20
    bgt lbl_8002D20C
    lis r3, jumptable_80207A00@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207A00@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r3, r31, 0x60
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x6c
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x78
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x84
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x90
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x9c
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0xa8
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0xb4
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0xc0
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0xcc
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0xd8
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0xe4
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0xf0
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0xfc
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x108
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x114
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x120
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x12c
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x138
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x144
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x150
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x15c
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x168
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x174
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x180
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x18c
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x198
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x1a4
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x1b0
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x1bc
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x1c8
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x1d4
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
    addi r3, r31, 0x1e0
    li r4, 0x6
    li r5, 0x0
    bl seq_init
    b lbl_8002D21C
lbl_8002D20C:
    li r0, 0x3
    li r3, 0x3
    stw r0, 0x10(r30)
    bl fn_8002D648
lbl_8002D21C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8002D238() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r4, r3, lbl_802261D8@l
    lwz r0, 0x10(r4)
    cmplwi r0, 0xb
    bgt lbl_8002D2B8
    lis r3, jumptable_80207C14@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207C14@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8002D2A4
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    bl fn_80014488
    cmpwi r3, 0x0
    bge lbl_8002D2B8
    li r3, 0x1
    bl TskSendMsg
    li r3, 0x0
    bl fn_8002DC68
    b lbl_8002D2B8
lbl_8002D2A4:
    li r3, 0x0
    bl SLIB_MainPause__Fi
    b lbl_8002D2B8
    li r3, 0x1
    bl SLIB_MainPause__Fi
lbl_8002D2B8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002D2C8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0xc(r1)
    addi r31, r4, lbl_802261D8@l
    stw r30, 0x8(r1)
    addi r30, r31, 0x14c
    lwz r0, 0x44(r3)
    cmpwi r0, 0xb
    beq lbl_8002D440
    lwz r0, 0x10(r31)
    cmpwi r0, 0x4
    beq lbl_8002D440
    bge lbl_8002D31C
    cmpwi r0, 0x0
    beq lbl_8002D440
    bge lbl_8002D330
    b lbl_8002D440
lbl_8002D31C:
    cmpwi r0, 0xb
    beq lbl_8002D440
    bge lbl_8002D440
    cmpwi r0, 0x8
    bge lbl_8002D440
lbl_8002D330:
    li r3, 0x1
    bl fn_8002DAB4
    cmpwi r3, 0x0
    beq lbl_8002D440
    lwz r0, 0x0(r31)
    lis r3, lbl_80222E70@ha
    addi r8, r3, lbl_80222E70@l
    li r6, 0x0
    rlwinm. r0, r0, 0, 20, 20
    stw r6, 0x2c(r8)
    stw r6, 0x20(r8)
    stw r6, 0x28(r8)
    stw r6, 0x24(r8)
    stw r6, 0x38(r8)
    beq lbl_8002D39C
    lis r3, lbl_80222E64@ha
    addi r5, r3, lbl_80222E64@l
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r4, 0x24(r8)
    stw r3, 0x28(r8)
    stw r0, 0x20(r8)
    stw r6, 0x0(r5)
    stw r6, 0x4(r5)
    stw r6, 0x8(r5)
    b lbl_8002D440
lbl_8002D39C:
    lis r3, lbl_802261D8@ha
    lis r4, lbl_80222EB0@ha
    addi r3, r3, lbl_802261D8@l
    mr r9, r30
    lwz r0, 0x9c(r3)
    addi r10, r4, lbl_80222EB0@l
    li r11, 0x0
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8002D440
lbl_8002D3C4:
    lha r0, 0x6(r9)
    cmpwi r0, 0x2
    bne lbl_8002D430
    lwz r0, 0x20(r9)
    cmpwi r0, 0xa
    ble lbl_8002D430
    lwz r0, 0x38(r10)
    lwz r5, 0x24(r8)
    lwz r4, 0x24(r10)
    cmpwi r0, 0x0
    lwz r3, 0x28(r8)
    lwz r0, 0x28(r10)
    or r7, r5, r4
    lwz r5, 0x20(r8)
    lwz r4, 0x20(r10)
    or r6, r3, r0
    lwz r3, 0x2c(r8)
    lwz r0, 0x2c(r10)
    or r4, r5, r4
    stw r7, 0x24(r8)
    or r0, r3, r0
    stw r6, 0x28(r8)
    stw r4, 0x20(r8)
    stw r0, 0x2c(r8)
    bge lbl_8002D430
    subfic r0, r11, -0x1
    stw r0, 0x38(r8)
lbl_8002D430:
    addi r9, r9, 0x2bc
    addi r10, r10, 0x40
    addi r11, r11, 0x1
    bdnz lbl_8002D3C4
lbl_8002D440:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002D458() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_8002D460() {
    nofralloc
    blr
}

asm void fn_8002D464() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    addi r5, r5, lbl_802261D8@l
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r5
    beq lbl_8002D50C
    rlwinm. r0, r4, 0, 30, 30
    beq lbl_8002D504
    lwz r0, 0x4(r5)
    cmplwi r0, 0x0
    bne lbl_8002D4B0
    li r0, 0x0
    li r3, 0x1
    stw r0, 0x0(r27)
    b lbl_8002D634
lbl_8002D4B0:
    cmplwi r0, 0x1
    bne lbl_8002D4C0
    li r3, 0x1
    b lbl_8002D634
lbl_8002D4C0:
    cmplwi r0, 0x2
    bne lbl_8002D4D0
    li r3, 0x1
    b lbl_8002D634
lbl_8002D4D0:
    cmplwi r0, 0x3
    bne lbl_8002D4EC
    lwz r0, 0x0(r5)
    li r3, 0x1
    ori r0, r0, 0x40
    stw r0, 0x0(r5)
    b lbl_8002D634
lbl_8002D4EC:
    cmplwi r0, 0x4
    bne lbl_8002D504
    li r3, 0x0
    bl fn_8002DC68
    li r3, 0x1
    b lbl_8002D634
lbl_8002D504:
    li r3, 0x0
    b lbl_8002D634
lbl_8002D50C:
    lwz r0, 0x0(r27)
    cmpwi r0, 0xf0
    beq lbl_8002D620
    bge lbl_8002D534
    cmpwi r0, 0x1
    beq lbl_8002D554
    bge lbl_8002D630
    cmpwi r0, 0x0
    bge lbl_8002D540
    b lbl_8002D630
lbl_8002D534:
    cmpwi r0, 0xf2
    bge lbl_8002D630
    b lbl_8002D62C
lbl_8002D540:
    li r3, 0x0
    bl fn_8003409C
    lwz r3, 0x0(r27)
    addi r0, r3, 0x1
    stw r0, 0x0(r27)
lbl_8002D554:
    lis r3, lbl_8022342C@ha
    addi r30, r3, lbl_8022342C@l
    lwz r0, 0x44(r30)
    cmpwi r0, 0x9
    beq lbl_8002D630
    li r3, 0x0
    bl fn_8002C930
    lis r3, lbl_802261D8@ha
    mr r29, r28
    addi r31, r3, lbl_802261D8@l
    li r27, 0x0
    b lbl_8002D598
lbl_8002D584:
    addi r3, r29, 0x14c
    li r4, 0x0
    bl fn_8004D2E8
    addi r29, r29, 0x2bc
    addi r27, r27, 0x1
lbl_8002D598:
    lwz r0, 0x9c(r31)
    cmpw r27, r0
    blt lbl_8002D584
    li r3, 0x0
    bl fn_8002DAB4
    li r3, 0x0
    bl fn_8002D2C8
    lwz r0, 0x44(r30)
    cmpwi r0, 0xb
    beq lbl_8002D630
    li r3, 0x0
    bl fn_8002D238
    lwz r3, 0x14(r28)
    cmpwi r3, 0x0
    beq lbl_8002D630
    lwz r0, 0x18(r28)
    cmpwi r0, 0x7
    beq lbl_8002D630
    cmpwi r3, 0x14
    bne lbl_8002D5F0
    lwz r27, 0x9c(r31)
    b lbl_8002D5F4
lbl_8002D5F0:
    li r27, 0x2
lbl_8002D5F4:
    mr r29, r28
    li r30, 0x0
    b lbl_8002D614
lbl_8002D600:
    addi r3, r29, 0x14c
    li r4, 0x0
    bl fn_8004D96C
    addi r29, r29, 0x2bc
    addi r30, r30, 0x1
lbl_8002D614:
    cmpw r30, r27
    blt lbl_8002D600
    b lbl_8002D630
lbl_8002D620:
    li r0, 0xf1
    stw r0, 0x0(r27)
    b lbl_8002D630
lbl_8002D62C:
    bl TskFree
lbl_8002D630:
    li r3, 0x0
lbl_8002D634:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8002D648() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x4(r4)
    li r3, 0x2
    bl TskSendMsg
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002D678() {
    nofralloc
    lis r4, lbl_802261D8@ha
    li r3, 0x0
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x9c(r4)
    mtctr r0
    cmpwi r0, 0x0
    blelr
lbl_8002D694:
    lha r0, 0x152(r4)
    cmpwi r0, 0x2
    beq lbl_8002D6A8
    cmpwi r0, 0x3
    bne lbl_8002D6B8
lbl_8002D6A8:
    lhz r0, 0x14c(r4)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8002D6B8
    addi r3, r3, 0x1
lbl_8002D6B8:
    addi r4, r4, 0x2bc
    bdnz lbl_8002D694
    blr
}

asm void fn_8002D6C4() {
    nofralloc
    lis r5, lbl_802261D8@ha
    lis r4, lbl_80222EB0@ha
    addi r5, r5, lbl_802261D8@l
    lwz r0, 0x9c(r5)
    addi r7, r4, lbl_80222EB0@l
    addi r6, r5, 0x14c
    lwz r4, 0x14(r5)
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8002D798
lbl_8002D6EC:
    lha r5, 0x6(r6)
    li r8, 0x0
    cmpwi r5, 0x2
    bne lbl_8002D70C
    lwz r0, 0x20(r6)
    cmpwi r0, 0xa
    ble lbl_8002D70C
    li r8, 0x1
lbl_8002D70C:
    cmpwi r5, 0x3
    bne lbl_8002D724
    lwz r0, 0x20(r6)
    cmpwi r0, 0x0
    bge lbl_8002D724
    li r8, 0x1
lbl_8002D724:
    cmpwi r8, 0x0
    beq lbl_8002D770
    cmpwi r3, 0x0
    beq lbl_8002D738
    b lbl_8002D74C
lbl_8002D738:
    lwz r0, 0x28(r7)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8002D770
    li r3, 0x1
    blr
lbl_8002D74C:
    lwz r5, 0x28(r7)
    rlwinm. r0, r5, 0, 23, 23
    beq lbl_8002D760
    li r3, 0x1
    blr
lbl_8002D760:
    rlwinm. r0, r5, 0, 19, 19
    beq lbl_8002D770
    li r3, 0x1
    blr
lbl_8002D770:
    cmpwi r4, 0xe
    bne lbl_8002D78C
    lwz r0, 0x28(r7)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8002D78C
    li r3, 0x1
    blr
lbl_8002D78C:
    addi r6, r6, 0x2bc
    addi r7, r7, 0x40
    bdnz lbl_8002D6EC
lbl_8002D798:
    li r3, 0x0
    blr
}

asm void fn_8002D7A0() {
    nofralloc
    cmpwi r4, 0x2
    li r5, 0x0
    beq lbl_8002D858
    bge lbl_8002D7C0
    cmpwi r4, 0x0
    beq lbl_8002D7CC
    bge lbl_8002D814
    blr
lbl_8002D7C0:
    cmpwi r4, 0x4
    bgelr
    b lbl_8002D868
lbl_8002D7CC:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x9c(r4)
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8002D7FC
lbl_8002D7E4:
    lhz r0, 0x14c(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8002D7F4
    addi r5, r5, 0x1
lbl_8002D7F4:
    addi r4, r4, 0x2bc
    bdnz lbl_8002D7E4
lbl_8002D7FC:
    cmpwi r5, 0x0
    bnelr
    lhz r0, 0x0(r3)
    ori r0, r0, 0x4
    sth r0, 0x0(r3)
    blr
lbl_8002D814:
    lis r4, lbl_802261D8@ha
    li r6, 0x0
    addi r4, r4, lbl_802261D8@l
    mr r5, r4
    b lbl_8002D83C
lbl_8002D828:
    lhz r0, 0x14c(r5)
    addi r6, r6, 0x1
    rlwinm r0, r0, 0, 30, 28
    sth r0, 0x14c(r5)
    addi r5, r5, 0x2bc
lbl_8002D83C:
    lwz r0, 0x9c(r4)
    cmpw r6, r0
    blt lbl_8002D828
    lhz r0, 0x0(r3)
    ori r0, r0, 0x4
    sth r0, 0x0(r3)
    blr
lbl_8002D858:
    lhz r0, 0x0(r3)
    ori r0, r0, 0x4
    sth r0, 0x0(r3)
    blr
lbl_8002D868:
    lis r3, lbl_802261D8@ha
    li r5, 0x0
    addi r3, r3, lbl_802261D8@l
    mr r4, r3
    b lbl_8002D890
lbl_8002D87C:
    lhz r0, 0x14c(r4)
    addi r5, r5, 0x1
    rlwinm r0, r0, 0, 30, 28
    sth r0, 0x14c(r4)
    addi r4, r4, 0x2bc
lbl_8002D890:
    lwz r0, 0x9c(r3)
    cmpw r5, r0
    blt lbl_8002D87C
    blr
}

asm void fn_8002D8A0() {
    nofralloc
    lis r4, lbl_802261D8@ha
    li r3, 0x0
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x9c(r4)
    addi r4, r4, 0x14c
    mtctr r0
    cmpwi r0, 0x0
    blelr
lbl_8002D8C0:
    lha r0, 0x6(r4)
    cmpwi r0, 0x1
    bne lbl_8002D8D0
    addi r3, r3, 0x1
lbl_8002D8D0:
    cmpwi r0, 0x2
    bne lbl_8002D8DC
    addi r3, r3, 0x1
lbl_8002D8DC:
    addi r4, r4, 0x2bc
    bdnz lbl_8002D8C0
    blr
}

asm void fn_8002D8E8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    addi r30, r4, lbl_802261D8@l
    mr r27, r3
    li r28, 0x0
    addi r29, r30, 0x14c
    li r31, 0x0
    b lbl_8002D938
lbl_8002D914:
    mr r3, r29
    mr r4, r27
    bl fn_8001B780
    stw r31, 0x1c(r29)
    addi r28, r28, 0x1
    lhz r0, 0x0(r29)
    rlwinm r0, r0, 0, 26, 23
    sth r0, 0x0(r29)
    addi r29, r29, 0x2bc
lbl_8002D938:
    lwz r0, 0x9c(r30)
    cmpw r28, r0
    blt lbl_8002D914
    lmw r27, 0xc(r1)
    li r3, -0x1
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8002D95C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r5, r3, lbl_802261D8@l
    lwz r0, 0x14(r5)
    cmplwi r0, 0x1c
    bgt lbl_8002D9F8
    lis r3, jumptable_80207C44@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207C44@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lha r4, 0x152(r5)
    li r3, 0x258
    li r0, 0x1
    cmpwi r4, 0x3
    bne lbl_8002D9BC
    lwz r4, 0x16c(r5)
    cmpwi r4, 0x0
    bge lbl_8002D9BC
    stw r3, 0x16c(r5)
    stw r0, 0x170(r5)
lbl_8002D9BC:
    addi r5, r5, 0x408
    lha r4, 0x6(r5)
    cmpwi r4, 0x3
    bne lbl_8002D9E0
    lwz r4, 0x20(r5)
    cmpwi r4, 0x0
    bge lbl_8002D9E0
    stw r3, 0x20(r5)
    stw r0, 0x24(r5)
lbl_8002D9E0:
    li r3, 0x0
    bl fn_8002DAB4
    cmpwi r3, 0x0
    bne lbl_8002D9F8
    li r3, 0x0
    bl fn_8002DEB0
lbl_8002D9F8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002DA08() {
    nofralloc
    lis r3, lbl_802261D8@ha
    li r4, 0x0
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x9c(r3)
    addi r5, r3, 0x14c
    mr r3, r5
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8002DA70
lbl_8002DA2C:
    lha r0, 0x6(r3)
    cmpwi r0, 0x3
    bne lbl_8002DA64
    mulli r0, r4, 0x2bc
    lis r3, 0x8889
    subi r4, r3, 0x7777
    add r3, r5, r0
    lwz r0, 0x20(r3)
    mulhw r3, r4, r0
    add r0, r3, r0
    srawi r0, r0, 5
    srwi r3, r0, 31
    add r3, r0, r3
    blr
lbl_8002DA64:
    addi r3, r3, 0x2bc
    addi r4, r4, 0x1
    bdnz lbl_8002DA2C
lbl_8002DA70:
    li r3, -0x1
    blr
}

asm void fn_8002DA78() {
    nofralloc
    lis r4, lbl_802261D8@ha
    li r3, 0x0
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x9c(r4)
    addi r4, r4, 0x14c
    mtctr r0
    cmpwi r0, 0x0
    blelr
lbl_8002DA98:
    lha r0, 0x6(r4)
    cmpwi r0, 0x3
    bne lbl_8002DAA8
    addi r3, r3, 0x1
lbl_8002DAA8:
    addi r4, r4, 0x2bc
    bdnz lbl_8002DA98
    blr
}

asm void fn_8002DAB4() {
    nofralloc
    lis r4, lbl_802261D8@ha
    li r5, 0x0
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x9c(r4)
    addi r4, r4, 0x14c
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8002DB00
lbl_8002DAD4:
    lha r0, 0x6(r4)
    cmpwi r0, 0x2
    bne lbl_8002DAE4
    addi r5, r5, 0x1
lbl_8002DAE4:
    cmpwi r3, 0x0
    beq lbl_8002DAF8
    cmpwi r0, 0x3
    bne lbl_8002DAF8
    addi r5, r5, 0x1
lbl_8002DAF8:
    addi r4, r4, 0x2bc
    bdnz lbl_8002DAD4
lbl_8002DB00:
    lis r4, lbl_802261D8@ha
    mr r3, r5
    addi r4, r4, lbl_802261D8@l
    stw r5, 0x1c(r4)
    blr
}

asm void fn_8002DB14() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x148(r3)
    lwz r0, 0x0(r3)
    extrwi r3, r0, 1, 30
    blr
}

asm void fn_8002DB2C() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x10(r3)
    cmpwi r0, 0x0
    bne lbl_8002DB48
    li r3, 0x0
    blr
lbl_8002DB48:
    lwz r0, 0x144(r3)
    extrwi r3, r0, 1, 29
    blr
}

asm void fn_8002DB54() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x10(r3)
    cmpwi r0, 0x0
    bne lbl_8002DB70
    li r3, 0x0
    blr
lbl_8002DB70:
    lwz r3, 0x148(r3)
    lwz r0, 0x0(r3)
    extrwi r3, r0, 1, 25
    blr
}

asm void fn_8002DB80() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r0, 0x10(r4)
    cmplwi r0, 0x1a
    bgt lbl_8002DBC8
    lis r3, jumptable_80207CB8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207CB8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    blr
    lwz r0, 0x84(r4)
    cmpwi r0, 0x3e6
    blt lbl_8002DBC8
    li r3, 0x1
    blr
lbl_8002DBC8:
    lwz r3, 0x148(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8002DBE0
    li r3, 0x1
    blr
lbl_8002DBE0:
    li r3, 0x0
    blr
}

asm void fn_8002DBE8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_802261D8@l
    stw r30, 0x18(r1)
    mr r30, r31
    stw r29, 0x14(r1)
    li r29, 0x0
    stw r28, 0x10(r1)
    mr r28, r3
    b lbl_8002DC3C
lbl_8002DC1C:
    lhz r0, 0x14c(r30)
    clrlwi. r0, r0, 31
    beq lbl_8002DC34
    mr r4, r28
    addi r3, r30, 0x14c
    bl fn_8004DAE8
lbl_8002DC34:
    addi r30, r30, 0x2bc
    addi r29, r29, 0x1
lbl_8002DC3C:
    lwz r0, 0x9c(r31)
    cmpw r29, r0
    blt lbl_8002DC1C
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8002DC68() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_802261D8@l
    lwz r0, 0x10(r31)
    cmpwi r0, 0x7
    beq lbl_8002DCB4
    bge lbl_8002DC9C
    cmpwi r0, 0x0
    bge lbl_8002DCA8
    b lbl_8002DCBC
lbl_8002DC9C:
    cmpwi r0, 0xb
    beq lbl_8002DCA8
    b lbl_8002DCBC
lbl_8002DCA8:
    li r3, 0x0
    bl fn_8002DBE8
    b lbl_8002DCBC
lbl_8002DCB4:
    li r3, 0x2
    bl fn_8002DBE8
lbl_8002DCBC:
    lis r3, lbl_802261D8@ha
    li r0, 0x0
    addi r4, r3, lbl_802261D8@l
    lis r5, 0xe000
    lwz r3, 0x3c(r4)
    lis r7, lbl_8022342C@ha
    lwz r6, 0x8(r31)
    subi r5, r5, 0x21
    rlwinm r3, r3, 0, 3, 1
    addi r7, r7, lbl_8022342C@l
    and r5, r6, r5
    li r8, -0x1
    li r6, 0x3
    stw r8, 0x4c(r7)
    stw r6, 0x44(r7)
    stw r5, 0x8(r31)
    stw r3, 0x3c(r4)
    stw r0, 0x0(r31)
    stw r0, 0x10(r31)
    stw r0, 0x24(r31)
    stw r0, 0x14(r31)
    stw r0, 0x18(r31)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002DD28() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_802261D8@l
    lwz r0, 0x10(r31)
    cmpwi r0, 0x8
    bge lbl_8002DD58
    cmpwi r0, 0x3
    bge lbl_8002DD64
    b lbl_8002DDC0
lbl_8002DD58:
    cmpwi r0, 0xb
    beq lbl_8002DD64
    b lbl_8002DDC0
lbl_8002DD64:
    bl fn_8002DB2C
    cmpwi r3, 0x0
    bne lbl_8002DD98
    li r3, 0x0
    bl fn_8005AC08
    li r4, 0x0
    li r3, 0xa
    li r0, 0x41
    stw r4, 0x24(r31)
    stw r4, 0x225c(r31)
    stw r3, 0x10(r31)
    stw r0, 0x0(r31)
    b lbl_8002DDC0
lbl_8002DD98:
    li r3, 0x1
    li r4, 0x7
    li r0, 0x0
    stw r3, 0x0(r31)
    li r3, 0x0
    stw r4, 0x10(r31)
    stw r0, 0x24(r31)
    bl fn_8002E170
    li r3, 0x1
    b lbl_8002DDC4
lbl_8002DDC0:
    li r3, 0x0
lbl_8002DDC4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002DDD8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_802261D8@l
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x10(r31)
    cmpwi r0, 0x7
    beq lbl_8002DE98
    bge lbl_8002DE20
    cmpwi r0, 0x2
    beq lbl_8002DE98
    bge lbl_8002DE2C
    cmpwi r0, 0x0
    bge lbl_8002DE2C
    b lbl_8002DE98
lbl_8002DE20:
    cmpwi r0, 0xb
    beq lbl_8002DE2C
    b lbl_8002DE98
lbl_8002DE2C:
    lwz r0, 0x14(r31)
    cmplwi r0, 0x1c
    bgt lbl_8002DE98
    lis r3, jumptable_80207D24@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207D24@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    bl fn_80037634
    li r3, 0x2
    li r0, 0x0
    stw r30, 0x0(r31)
    stw r3, 0x10(r31)
    stw r0, 0x24(r31)
    b lbl_8002DE98
    li r3, 0x1
    li r5, 0x7
    li r4, 0x0
    li r0, 0x2
    stw r3, 0x0(r31)
    li r3, 0x6
    stw r5, 0x10(r31)
    stw r4, 0x24(r31)
    stw r0, 0x225c(r31)
    bl fn_80037634
lbl_8002DE98:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002DEB0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_802261D8@l
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x10(r31)
    cmpwi r0, 0x8
    bge lbl_8002DEF4
    cmpwi r0, 0x1
    beq lbl_8002DF1C
    bge lbl_8002DF00
    cmpwi r0, 0x0
    bge lbl_8002DF00
    b lbl_8002DF1C
lbl_8002DEF4:
    cmpwi r0, 0xb
    beq lbl_8002DF00
    b lbl_8002DF1C
lbl_8002DF00:
    li r3, 0x1
    bl fn_80037634
    li r3, 0x1
    li r0, 0x0
    stw r30, 0x0(r31)
    stw r3, 0x10(r31)
    stw r0, 0x24(r31)
lbl_8002DF1C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002DF34() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r5, r4, lbl_802261D8@l
    lwz r0, 0x10(r5)
    cmpwi r0, 0xb
    beq lbl_8002DF78
    bge lbl_8002DF6C
    cmpwi r0, 0x8
    bge lbl_8002DFA0
    cmpwi r0, 0x0
    bge lbl_8002DF78
    b lbl_8002DFA0
lbl_8002DF6C:
    cmpwi r0, 0xd
    beq lbl_8002DF78
    b lbl_8002DFA0
lbl_8002DF78:
    ori r3, r3, 0x1
    li r4, 0x3
    li r0, 0x0
    stw r3, 0x0(r5)
    li r3, 0x0
    stw r4, 0x10(r5)
    stw r0, 0x24(r5)
    bl fn_80030308
    li r3, 0x0
    bl fn_8002E6DC
lbl_8002DFA0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void seq_init_char_sel() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r5, r4, lbl_802261D8@l
    lwz r0, 0x10(r5)
    cmpwi r0, 0xc
    beq lbl_8002E010
    bge lbl_8002E02C
    cmpwi r0, 0x8
    bge lbl_8002E02C
    cmpwi r0, 0x0
    bge lbl_8002DFE8
    b lbl_8002E02C
lbl_8002DFE8:
    ori r3, r3, 0x1
    li r0, 0x0
    li r4, 0x6
    stw r3, 0x0(r5)
    li r3, 0x1
    stw r4, 0x10(r5)
    stw r0, 0x24(r5)
    stw r0, 0x225c(r5)
    bl seq_init_choice
    b lbl_8002E02C
lbl_8002E010:
    li r0, 0x0
    li r4, 0xa
    li r3, 0x40
    stw r4, 0x10(r5)
    stw r3, 0x0(r5)
    stw r0, 0x24(r5)
    stw r0, 0x225c(r5)
lbl_8002E02C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002E03C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_802261D8@l
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r0, 0x10(r31)
    cmplwi r0, 0xb
    bgt lbl_8002E140
    lis r3, jumptable_80207D98@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207D98@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    bl fn_80033CD0
    li r3, 0x0
    li r0, 0x6
    stw r30, 0x0(r31)
    stw r3, 0x8(r31)
    stw r0, 0x10(r31)
    stw r3, 0x24(r31)
    b lbl_8002E140
    li r3, 0x3
    bl fn_80037634
    li r0, 0x0
    stw r30, 0x0(r31)
    stw r0, 0x24(r31)
    b lbl_8002E140
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 28, 29
    beq lbl_8002E140
    li r3, 0x2
    bl fn_80037634
    li r0, 0x0
    stw r0, 0x24(r31)
    b lbl_8002E140
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_8002E118
    li r3, 0x8
    bl fn_80037634
    lwz r4, 0x8(r31)
    li r5, 0x2
    li r3, 0xb
    li r0, 0x0
    ori r4, r4, 0x20
    stw r5, 0x0(r31)
    stw r4, 0x8(r31)
    stw r3, 0x10(r31)
    stw r0, 0x24(r31)
    b lbl_8002E140
lbl_8002E118:
    rlwinm. r0, r3, 0, 28, 29
    beq lbl_8002E140
    li r3, 0x2
    bl fn_80037634
    li r4, 0x2
    li r3, 0x4
    li r0, 0x0
    stw r4, 0x0(r31)
    stw r3, 0x10(r31)
    stw r0, 0x24(r31)
lbl_8002E140:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002E158() {
    nofralloc
    lis r3, lbl_802261D8@ha
    li r0, 0x7
    addi r4, r3, lbl_802261D8@l
    li r3, 0x0
    stw r0, 0x18(r4)
    blr
}

asm void fn_8002E170() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x3
    stw r0, 0x14(r1)
    bl fn_8002D648
    li r3, 0x1
    bl fn_800878C4
    lwz r0, 0x14(r1)
    li r3, 0x0
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void story_ending() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x24(r1)
    li r0, 0x2
    addi r3, r3, lbl_802261D8@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r0, 0x225c(r3)
    bl fn_8002E158
    lis r4, lbl_8022342C@ha
    li r3, 0x1
    addi r31, r4, lbl_8022342C@l
    lwz r30, 0x4c(r31)
    lwz r29, 0x50(r31)
    bl fn_800878C4
    bl fn_800116D0
    li r3, 0x2
    li r4, 0x0
    li r5, 0x1
    bl h4m_play
    li r3, 0x1e
    li r4, 0x100
    li r5, 0x0
    li r6, 0x1
    li r7, 0x6
    bl fn_80099DAC
    bl fn_800116D0
    stw r30, 0x4c(r31)
    li r3, 0x3
    stw r29, 0x50(r31)
    bl fn_8002D648
    lwz r0, 0x24(r1)
    li r3, 0x0
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void seq_init_story() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x1
    stw r0, 0x14(r1)
    bl fn_800878C4
    lis r3, lbl_802261D8@ha
    li r5, 0x2
    addi r4, r3, lbl_802261D8@l
    li r3, 0x5
    lwz r0, 0x8c(r4)
    stw r5, 0x225c(r4)
    cmpwi r0, 0x0
    stw r3, 0x18(r4)
    bne lbl_8002E294
    lis r3, lbl_801FE644@ha
    li r4, 0x3
    addi r3, r3, lbl_801FE644@l
    li r5, 0x0
    bl seq_init
    b lbl_8002E2A8
lbl_8002E294:
    lis r3, lbl_801FE650@ha
    li r4, 0x3
    addi r3, r3, lbl_801FE650@l
    li r5, 0x0
    bl seq_init
lbl_8002E2A8:
    lwz r0, 0x14(r1)
    li r3, 0x1
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8002E2BC() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r0, 0x225c(r4)
    cmplwi r0, 0x0
    beq lbl_8002E2D8
    li r3, 0x0
    blr
lbl_8002E2D8:
    li r0, 0x1
    li r3, 0x0
    stw r0, 0x225c(r4)
    blr
}

#else
/* RKO (01/10/26 08:10) — T5.46: C del port de 0x8002B9E0-0x8002C930 (lo que llama el bucle por frame del personaje).
 * c es el chr_p (ChrP, 0xA08 B); los campos que chr.h aún no nombra se leen con desplazamientos crudos (CU32…). */
#include "game/seq.h"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CU16(c, o) (((gu16*)((u8*)(c) + (o)))->v)
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)
/* elemento i de un vector de s16/u32 del chr_p, con el índice de consola (u32, como el asm) */
#define CS16X(c, o, i) (DP(gs16, GADDR(c) + (o) + (u32)(s32)(i) * 2u)->v)
#define CU32X(c, o, i) (DP(gu32, GADDR(c) + (o) + (u32)(s32)(i) * 4u)->v)

void file_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext);
u32 HSD_Rand(void);
void fn_80060ABC(void* c);
extern char lbl_80278720[8];          /* extensión del script de entradas */
extern u8 lbl_80222EB0[0x100];        /* 4 bloques de 0x40 B por puerto: +0x24 = botones del frame */

/* registros de las cadenas de órdenes (c + 0x558, 64 de 10 B): posición en la cadena (medias palabras), cuenta de
 * frames, orden reconocida, ventana de tiempo y su segundo valor */
typedef struct DISC_STRUCT ChrCmdRec {
    s16 pos;   /* 0x0 */
    s16 cnt;   /* 0x2 */
    s16 cmd;   /* 0x4 */
    s16 timer; /* 0x6 */
    s16 unk8;  /* 0x8 */
} ChrCmdRec;
GMEM_ASSERT_SIZE(ChrCmdRec, 0xA);

/* media palabra i del script (índice con signo, en u32 como el asm) y palabra de 32 bits (dos medias palabras) */
#define HW(d, i)  (DP(gu16, (d) + (u32)(s32)(i) * 2u)->v)
#define W32(d, i) (((u32)HW(d, i) << 16) | HW(d, (s32)(i) + 1))

/* RKO (01/10/26 08:10) — T5.46: vacía las cabezas de las 4 listas de equipo */
void fn_8002B9E0(void) {
    GV(lbl_802261C8[0]) = 0;
    GV(lbl_802261C8[1]) = 0;
    GV(lbl_802261C8[2]) = 0;
    GV(lbl_802261C8[3]) = 0;
}

/* RKO (01/10/26 08:47) — T5.46: volcado de depuración del historial de órdenes (grupo 6 de debug_print_group) */
void GLIB_DPrintf(char* fmt, ...);
extern char lbl_801FE430[];
extern char lbl_801FE44C[];
extern char lbl_80278708[2];
extern char lbl_8027870C[6];
extern char lbl_80278714[3];
extern char lbl_80278718[2];
void fn_8002B9FC(void* cp, s32 x) {
    u8* c = (u8*)cp;
    s32 i;

    (void)x;
    GLIB_DPrintf(lbl_801FE430, CS16(c, 0x7F4) + 1, CS16(c, 0x7F6) + 1, CS16(c, 0x7E0));
    GLIB_DPrintf(lbl_801FE44C, CS16(c, 0x7F8));
    if (CU32(c, 0x12C) & 0x40) {
        GLIB_DPrintf(lbl_80278708);
        for (i = 0; i < CS16(c, 0x7F6); i++) GLIB_DPrintf(lbl_8027870C, CS16X(c, 0x7E2, i));
        GLIB_DPrintf(lbl_80278714);
    }
    GLIB_DPrintf(lbl_80278718);
}

/* RKO (01/10/26 08:10) — T5.46: botones que mira un paso de la cadena (k = selector del paso). k == 7 lee lo mismo que
 * 6, pero el asm sale del paso sin comprobarlo (*exit_ = 1). Fuera de 0-10 deja el valor del paso anterior. */
static u16 chr_cmd_btn(u8* cb, u32 k, u16 btn, s32* exit_) {
    switch (k) {
    case 0:
    case 1:
        return CU16(cb, 0x3BE);
    case 2:
        return CU16(cb, 0x3C0);
    case 3:
        return CU16(cb, 0x3C6);
    case 4:
        return CU16(cb, 0x3CA);
    case 5:
        return CU16(cb, 0x3C8);
    case 6:
        return (u16)((CU16(cb, 0x3C0) & 0x2270) | (CU16(cb, 0x3BE) & 0xF));
    case 7:
        *exit_ = 1;
        return (u16)((CU16(cb, 0x3C0) & 0x2270) | (CU16(cb, 0x3BE) & 0xF));
    case 8:
        return (u16)((CU16(cb, 0x3C6) & 0x2270) | (CU16(cb, 0x3BE) & 0xF));
    case 9:
        return (u16)((CU16(cb, 0x3BE) & 0x4F) | (CU16(cb, 0x3C0) & 0x230));
    case 10:
        return CU16(cb, 0x3C4);
    default:
        return btn;
    }
}

/* RKO (01/10/26 08:10) — T5.46: reconocimiento de órdenes del personaje (cadenas de entradas de su script). La tabla de
 * +0x7D8 (u32 por cadena, 0 = fin) da el desplazamiento de cada cadena en el script; cada cadena avanza su registro de
 * +0x558. Pasos (media palabra): 0 fin (reinicia todo), 1 orden previa, 2/5/10 entradas, 3/7 orden reconocida,
 * 4 ventana, 6 flags del rival, 8 vida, 9 flags de +0x854. Una orden reconocida entra en el historial de 2
 * (+0x7E2/+0x7E6/+0x7EC, índice +0x7F6). «continue» repite la misma cadena: el asm no avanza la tabla ni el registro,
 * solo el contador de 64 vueltas. */
void fn_8002BACC(void* cp, s32 x) {
    ChrP* c = (ChrP*)cp;
    u8* cb = (u8*)cp;
    u32 tbl = CU32(cb, 0x7D8);
    ChrCmdRec* rec = (ChrCmdRec*)(cb + 0x558);
    s32 res = -1;   /* r12: orden reconocida */
    s32 last8 = 0;  /* r31: unk8 del registro de la orden */
    u32 mask = 0;   /* r28: palabra del paso 7 */
    s32 reset = 0;  /* r29 */
    s32 prev;       /* r0: orden anterior */
    u16 btn = 0;    /* r10: en el asm, sin inicializar (arrastra el valor del paso anterior) */
    u32 sel = 0;    /* r27: ídem */
    s32 i;

    (void)x;
    if (tbl == 0) return;
    if (!((u32)c->flags & 0x80000000) && ((u32)c->flags & 0x01000000)) return;
    if (CU32(cb, 0x130) & 0x40000) return;
    if (!(CU32(cb, 0x12C) & 0x40) && CS16(cb, 0x7F8) < 0) {
        CS16(cb, 0x7E0) = 0;
        CS16(cb, 0x7F4) = 0;
        CS16(cb, 0x7F6) = 0;
    }
    CU32(cb, 0x148) &= ~0x03000000u;
    prev = (s16)CU32(cb, 0x250);
    if (CS16(cb, 0x7F8) >= 0) {
        CU32(cb, 0x148) |= 0x01000000;
        prev = CS16X(cb, 0x7E2, CS16(cb, 0x7F8));
    }

    for (i = 0; i < 0x40; i++) {
        u32 off = DP(gu32, tbl)->v;
        u32 data;
        s32 pos, p, ex;
        u16 op;
        u32 fl;

        if (off == 0) break;
        /* script del personaje: tarea → registros → r[0x17] del hilo 0 */
        data = DP(gu32, DP(gu32, (u32)c->task + 0x1C)->v + 0x5C)->v + off;
    parse:
        pos = rec->pos;
        op = HW(data, pos);
        switch (op) {
        case 0:
            reset = 1;
            rec->pos = 0;
            break;
        case 1: {
            s32 j, start, end;
            u16 w;

            if (!(CU32(cb, 0x128) & 0x80000000)) {
                rec->pos = 0;
                break;
            }
            w = HW(data, pos + 1);
            if (w & 0x4000) {
                start = 1;
                end = (w & 0xFFF) + 1;
            } else {
                start = 0;
                end = 1;
            }
            for (j = start; j < end; j++) {
                s16 v = (s16)HW(data, pos + j + 1);

                if (v & 0x1000) {
                    if (CS16(cb, 0x7F4) != CS16(cb, 0x7F6)) continue;
                    if (CU32(cb, 0x12C) & 0x40) continue;
                }
                if (prev != (v & 0xFFF)) continue;
                rec->cmd = v;
                rec->timer = -1;
                rec->unk8 = 0;
                rec->pos = (s16)(end + rec->pos + 1);
                rec->cnt = 0;
                goto adv;
            }
            rec->pos = 0;
            break;
        }
        case 2:
        case 5:
        case 10: {
            u32 f12c;

            if (CS16(cb, 0x7F6) != CS16(cb, 0x7F4)) continue;
            if (!(CU32(cb, 0x128) & 0x80000000)) {
                rec->pos = 0;
                break;
            }
            f12c = CU32(cb, 0x12C);
            if (op == 5 && !(f12c & W32(data, pos + 5))) break;
            if ((rec->cmd & 0xFFF) != prev) {
                rec->pos = 0;
                break;
            }
            if (rec->cmd & 0x1000) {
                if (CS16(cb, 0x7F4) != CS16(cb, 0x7F6)) {
                    rec->pos = 0;
                    break;
                }
                if (f12c & 0x40) {
                    rec->pos = 0;
                    break;
                }
            }
            if (rec->timer >= 0 && CS16(cb, 0x7F8) < 0 && rec->timer < CS32(cb, 0x2B4)) break;
            CU32(cb, 0x148) |= 0x02000000;
            p = rec->pos;
            ex = 0;
            btn = chr_cmd_btn(cb, HW(data, p + 2), btn, &ex);
            if (ex) break;
            fl = CU32(cb, 0x154);
            if (op != 5 && (fl & 0x400000)) btn &= (u16)~0x2000;
            if (fl & 0x100000) btn &= (u16)~0x10;
            if (fl & 0x200000) btn &= (u16)~0x20;
            if (op == 5 || (op == 2 && HW(data, p + 5) == 0)) {
                if ((btn & HW(data, p + 3)) != HW(data, p + 4)) break;
            } else {
                if ((btn & HW(data, p + 3) & HW(data, p + 4)) == 0) break;
            }
            rec->cnt++;
            if (rec->cnt < HW(data, rec->pos + 1)) break;
            rec->pos += op == 2 ? 6 : op == 5 ? 7 : 5;
            rec->cnt = 0;
            goto parse;
        }
        case 3:
        case 7: {
            s16 v;

            reset = 0;
            v = (s16)HW(data, pos + 1);
            if (v & 0x2000) {
                s32 n = CS16(cb, 0x7F6), k;

                for (k = 0; k < n; k++) {
                    if ((v & 0xFFF) == CS16X(cb, 0x7E2, k)) {
                        rec->pos = 0;
                        goto adv;
                    }
                }
            }
            last8 = rec->unk8;
            mask = op == 7 ? W32(data, pos + 2) : 0;
            res = v & 0xFFF;
            rec->cmd = (s16)res;
            rec->timer = -1;
            rec->unk8 = 0;
            rec->pos += op == 7 ? 4 : 2;
            rec->cnt = 0;
            if (HW(data, rec->pos) == 0) continue;
            break;
        }
        case 4:
            rec->timer = (s16)(HW(data, pos + 1) << 8);
            rec->unk8 = (s16)(HW(data, rec->pos + 2) << 8);
            rec->pos += 3;
            rec->cnt = 0;
            break;
        case 6: {
            u32 o;

            if (!(CU32(cb, 0x128) & 0x80000000)) {
                rec->pos = 0;
                break;
            }
            o = (u32)c->unk40; /* rival */
            switch (HW(data, pos + 1)) {
            case 0: sel = DP(gu32, o + 0x128)->v; break;
            case 1: sel = DP(gu32, o + 0x138)->v; break;
            case 2: sel = DP(gu32, o + 0x140)->v; break;
            case 3: sel = DP(gu32, o + 0x12C)->v; break;
            case 4: sel = DP(gu32, o + 0x130)->v; break;
            case 5: sel = DP(gu32, o + 0x13C)->v; break;
            case 6: sel = DP(gu32, o + 0x144)->v; break;
            case 7: sel = DP(gu32, o + 0x134)->v; break;
            }
            if (!(sel & W32(data, pos + 2))) break;
            rec->pos += 4;
            goto parse;
        }
        case 8:
            if (CS32(cb, 0x28C) >= (s16)HW(data, pos + 1) || (CU32(cb, 0x854) & 8)) {
                rec->pos += 2;
                goto parse;
            }
            rec->pos = 0;
            break;
        case 9: {
            u32 m = W32(data, pos + 2);

            if (HW(data, pos + 1) == 0) {
                if (CU32(cb, 0x854) & m) {
                    rec->pos = 0;
                    break;
                }
                rec->pos = (s16)(pos + 4);
                goto parse;
            }
            if (CU32(cb, 0x854) & m) {
                rec->pos = (s16)(pos + 4);
                goto parse;
            }
            rec->pos = 0;
            break;
        }
        default:
            break;
        }
    adv:
        tbl += 4;
        rec++;
    }

    if (reset) {
        ChrCmdRec* r = (ChrCmdRec*)(cb + 0x558);

        for (i = 0; i < 0x40; i++) r[i].pos = 0;
    }
    if ((s16)res >= 0 && CS16(cb, 0x7F6) == CS16(cb, 0x7F4)) {
        if (!(CU32(cb, 0x12C) & 0x40) && CS16(cb, 0x7F8) < 0) CS16(cb, 0x7E0) = (s16)CU32(cb, 0x2BC);
        CS16X(cb, 0x7E2, CS16(cb, 0x7F6)) = (s16)res;
        CS16X(cb, 0x7E6, CS16(cb, 0x7F6)) = (s16)last8;
        CU32X(cb, 0x7EC, CS16(cb, 0x7F6)) = mask;
        CS16(cb, 0x7F8) = CS16(cb, 0x7F6);
        CS16(cb, 0x7F6) = (s16)((CS16(cb, 0x7F6) + 1) % 2);
        if (CU32(cb, 0x550) & 0x00800000) fn_80060ABC(cb);
    }
}

/* RKO (01/10/26 08:10) — T5.46: tabla de cadenas de órdenes (0 = ninguna) */
void set_start_string_offset(ChrP* c, int x) {
    CU32(c, 0x7D8) = (u32)x;
}

void fn_8002C71C(void* p);

/* RKO (01/10/26 08:10) — T5.46: vacía el historial de órdenes y los 64 registros de cadena */
void fn_8002C6E0(void* c) {
    CS16(c, 0x7F6) = 0;
    CS16(c, 0x7F4) = 0;
    CS16(c, 0x7F8) = -1;
    fn_8002C71C((u8*)c + 0x558);
}

/* RKO (01/10/26 08:10) — T5.46: 64 registros de cadena a cero (solo los 3 primeros campos) */
void fn_8002C71C(void* p) {
    ChrCmdRec* r = (ChrCmdRec*)p;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        r[i].pos = 0;
        r[i].cnt = 0;
        r[i].cmd = 0;
    }
}

/* RKO (01/10/26 08:10) — T5.46: generador congruente de la zona global del script de entradas (+0x10): valor en
 * [lo, hi) y valor de 15 bits */
s32 fn_8002C794(void* g, s32 lo, s32 hi) {
    u32 t;

    CU32(g, 0x10) = CU32(g, 0x10) * 0x41C64E6Du + 0x3039;
    t = (u32)(CS32(g, 0x10) / 0x10000) & 0x7FFF;
    return lo + (s32)((t * (u32)(hi - lo)) >> 15);
}

s32 fn_8002C7D0(void* g) {
    CU32(g, 0x10) = CU32(g, 0x10) * 0x41C64E6Du + 0x3039;
    return (CS32(g, 0x10) / 0x10000) & 0x7FFF;
}

/* RKO (01/10/26 08:10) — T5.46: volcado de depuración vacío (grupo 12 de debug_print_group) */
void fn_8002C7FC(void* c, s32 x) {
    (void)c;
    (void)x;
}

/* RKO (01/10/26 08:10) — T5.46: botones del frame del personaje: sin script de entradas (+0x44), los de su puerto
 * (lbl_80222EB0, 0x40 B por puerto, hasta el 3); con script, su palabra +0x14 (0 si es de la CPU con el flag 0x200000) */
u32 fn_8002C800(void* cp, s32 x) {
    ChrP* c = (ChrP*)cp;
    s32 k = c->unk18 < 4 ? c->unk18 : 3;
    u32 g = (u32)c->unk44;

    (void)x;
    if (g == 0) return DP(gu32, GADDR(lbl_80222EB0) + (u32)k * 0x40u + 0x24)->v;
    if (c->unk10 == 0) return DP(gu32, g + 0x14)->v;
    if ((u32)c->flags & 0x00200000) return 0;
    return DP(gu32, g + 0x14)->v;
}

/* RKO (01/10/26 08:10) — T5.46: carga el script de entradas del personaje (file_sprintf_concat tipo 1, b = 10) si no
 * está (flag 4), le pasa el chr_p (+0x68 de sus registros = r[2] del hilo 1) y siembra su generador; devuelve su zona
 * global (+0x44) */
void* fn_8002C868(ChrP* c, s32 reset) {
    (void)reset;
    if (c->unkC != 0) return NULL;
    if (!((u32)c->flags & 4)) {
        char buf[0x100];
        _SEQ_TSK* t;

        c->unk44 = 0;
        file_sprintf_concat(buf, 1, c->chr, 0, 10, lbl_80278720);
        t = SEQ_ReqLoadPrev(buf, 0xB, 0);
        if (t == NULL) return NULL;
        DP(gu32, t->seq.reg + 0x68)->v = GADDR(c);
        c->unk44 = DP(gs32, t->seq.reg + 0x50)->v;
        DP(gs32, (u32)c->unk44 + 0x10)->v = (s32)HSD_Rand() >> 8;
    }
    if (c->unk10 != 0) c->flags |= 2;
    return DP(void, c->unk44);
}

/* RKO (08/10/26 13:33) — T5.54: C del port de la tarea por frame del combate (fn_8002D464, creada por
 * menu_values_init) y de lo que llama de esta TU: fn_8002C930, fn_8002D238, fn_8002D2C8, fn_8002D648, fn_8002DAB4,
 * fn_8002DBE8 y fn_8002DC68. g = GameCfg en bytes; PLE(i) = entrada de jugador i (PlayerCfg, +0x14C + i·0x2BC; su
 * +0x6 es el estado: 2 jugando, 3 eligiendo continuar). Las direcciones de las entradas y de los bloques de mando se
 * calculan en u32 de consola, como el asm. Desde el asm de GNT4 (SCON4 no parchea 0x8002C930-0x8002DD28). */
#include "game/tsk.h"

#define CFGB ((u8*)&lbl_802261D8)
#define PLE(i) DP(u8, GADDR(CFGB) + 0x14Cu + (u32)(s32)(i) * 0x2BCu)
extern u8 lbl_80222E64[];             /* 3 palabras de botones pendientes (+0x0 → +0x24, +0x4 → +0x28, +0x8 → +0x20) */
extern u8 lbl_80222E70[];             /* bloque de mando combinado (como los de lbl_80222EB0, que va justo detrás) */
void fn_8002C9B4(void);
void stats_update_cumulative_play_time(s32 mode);
/* RKO (08/10/26 15:10) — T5.54 (rev-chr): firma de la definición (code_80014480.c): dirección de consola del mando */
s32 fn_80014488(int x);
void fn_8003409C(s32 x);
void fn_8004D2E8(u32 pl, u32 x);
void fn_8004D96C(u8* pl, s32 x);
void fn_8004DAE8(u8* pl, s32 k);
void fn_8002DBE8(s32 k);
void fn_8002DC68(s32 x);
s32 fn_8002DAB4(s32 x);
void fn_8002D2C8(void);
void fn_8002D238(void);

/* RKO (08/10/26 13:33) — T5.54: por frame: con el bit 0x40 de GameCfg+0x0, fn_8002C9B4 (fin de la partida); tiempo de
 * juego acumulado del modo +0x10, frames de la partida +0x24 y, en los modos 0-7 y 11, también +0x20. x no se lee. */
void fn_8002C930(s32 x) {
    s32 m;

    (void)x;
    if (CU32(CFGB, 0x0) & 0x40) fn_8002C9B4();
    stats_update_cumulative_play_time(CS32(CFGB, 0x10));
    CS32(CFGB, 0x24) = (s32)((u32)CS32(CFGB, 0x24) + 1u);
    m = CS32(CFGB, 0x10);
    if ((m >= 0 && m < 8) || m == 0xB) CS32(CFGB, 0x20) = (s32)((u32)CS32(CFGB, 0x20) + 1u);
}

/* RKO (08/10/26 13:33) — T5.54: pausa según el modo +0x10 (jumptable_80207C14): en 1-3, 5-7 y 10, con el bit 0x20 de
 * GameCfg+0x0 mira el mando combinado (fn_80014488 < 0: mensaje 1 a las tareas y fin de la partida) y, sin él,
 * SLIB_MainPause(0); en 4 y 11, SLIB_MainPause(1); en 0, 8, 9 y > 11, nada. */
void fn_8002D238(void) {
    switch (CU32(CFGB, 0x10)) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 10:
        if (CU32(CFGB, 0x0) & 0x20) {
            if (fn_80014488((int)GADDR(lbl_80222E70)) < 0) {
                TskSendMsg(1);
                fn_8002DC68(0);
            }
        } else {
            SLIB_MainPause(0);
        }
        break;
    case 4:
    case 11:
        SLIB_MainPause(1);
        break;
    default:
        break;
    }
}

/* RKO (08/10/26 13:33) — T5.54: mando combinado lbl_80222E70 del frame (fuera de la escena 11 y solo en los modos 1-3 y
 * 5-7 con algún jugador en estado 2 o 3): borra +0x20…+0x2C y +0x38; con el bit 0x800 de GameCfg+0x0 toma las 3
 * palabras pendientes de lbl_80222E64 (y las borra); si no, une (or) las +0x20…+0x2C de los bloques de mando
 * (lbl_80222EB0, 0x40 B) de los jugadores en estado 2 con +0x20 > 10, y si el +0x38 del bloque es negativo, +0x38 =
 * -1 - i. Lee el +0x38 del bloque antes de escribir, como el asm. */
void fn_8002D2C8(void) {
    u8* e = lbl_80222E70;
    s32 m;
    s32 n;
    s32 i;

    if (lbl_8022342C.scene == 0xB) return;
    m = CS32(CFGB, 0x10);
    if (!((m >= 1 && m <= 3) || (m >= 5 && m <= 7))) return;
    if (fn_8002DAB4(1) == 0) return;
    CU32(e, 0x2C) = 0;
    CU32(e, 0x20) = 0;
    CU32(e, 0x28) = 0;
    CU32(e, 0x24) = 0;
    CU32(e, 0x38) = 0;
    if (CU32(CFGB, 0x0) & 0x800) {
        u8* s = lbl_80222E64;
        u32 a = CU32(s, 0x0);
        u32 b = CU32(s, 0x4);
        u32 c = CU32(s, 0x8);

        CU32(e, 0x24) = a;
        CU32(e, 0x28) = b;
        CU32(e, 0x20) = c;
        CU32(s, 0x0) = 0;
        CU32(s, 0x4) = 0;
        CU32(s, 0x8) = 0;
        return;
    }
    n = CS32(CFGB, 0x9C);
    for (i = 0; i < n; i++) {
        u8* pl = PLE(i);

        if (CS16(pl, 0x6) == 2 && CS32(pl, 0x20) > 10) {
            u8* q = DP(u8, GADDR(lbl_80222EB0) + (u32)i * 0x40u);
            s32 w = CS32(q, 0x38);

            CU32(e, 0x24) |= CU32(q, 0x24);
            CU32(e, 0x28) |= CU32(q, 0x28);
            CU32(e, 0x20) |= CU32(q, 0x20);
            CU32(e, 0x2C) |= CU32(q, 0x2C);
            if (w < 0) CS32(e, 0x38) = (s32)(0xFFFFFFFFu - (u32)i);
        }
    }
}

/* RKO (08/10/26 13:33) — T5.54: tarea por frame del combate (t: 8 B, +0x0 estado). Mensajes (msg != 0): solo el bit 2,
 * según GameCfg+0x4 (lo pone fn_8002D648): 0 reinicia el estado, 3 pone el bit 0x40 de GameCfg+0x0 (fin de partida en
 * el siguiente fn_8002C930), 4 termina la partida; devuelve 1 con 0-4 y 0 con lo demás. Sin mensaje, estado 0:
 * fn_8003409C(0) y pasa al 1; estado 1 (fuera de la escena 9): fn_8002C930, marcador de cada jugador (fn_8004D2E8),
 * cuenta de jugadores, mando combinado y, fuera de la escena 11, pausa y, con modo de combate +0x14 distinto de 0 y
 * +0x18 distinto de 7, fn_8004D96C de los jugadores (todos con el modo 0x14, si no los 2 primeros). 0xF0 → 0xF1, y
 * en 0xF1 se libera. */
s32 fn_8002D464(void* t, u32 msg) {
    s32 n;
    s32 i;

    if (msg != 0) {
        if (!(msg & 2)) return 0;
        switch (CU32(CFGB, 0x4)) {
        case 0:
            CS32(t, 0x0) = 0;
            return 1;
        case 1:
        case 2:
            return 1;
        case 3:
            CU32(CFGB, 0x0) |= 0x40;
            return 1;
        case 4:
            fn_8002DC68(0);
            return 1;
        default:
            return 0;
        }
    }
    switch (CS32(t, 0x0)) {
    case 0:
        fn_8003409C(0);
        CS32(t, 0x0) = (s32)((u32)CS32(t, 0x0) + 1u);
        /* fallthrough */
    case 1:
        if (lbl_8022342C.scene == 9) break;
        fn_8002C930(0);
        for (i = 0; i < CS32(CFGB, 0x9C); i++) fn_8004D2E8(GADDR(PLE(i)), 0);
        fn_8002DAB4(0);
        fn_8002D2C8();
        if (lbl_8022342C.scene == 0xB) break;
        fn_8002D238();
        n = CS32(CFGB, 0x14);
        if (n == 0) break;
        if (CS32(CFGB, 0x18) == 7) break;
        n = n == 0x14 ? CS32(CFGB, 0x9C) : 2;
        for (i = 0; i < n; i++) fn_8004D96C(PLE(i), 0);
        break;
    case 0xF0:
        CS32(t, 0x0) = 0xF1;
        break;
    case 0xF1:
        TskFree(t);
        break;
    default:
        break;
    }
    return 0;
}

/* RKO (08/10/26 13:33) — T5.54: GameCfg+0x4 = x y mensaje 2 a todas las tareas (lo atiende fn_8002D464) */
void fn_8002D648(s32 x) {
    CS32(CFGB, 0x4) = x;
    TskSendMsg(2);
}

/* RKO (08/10/26 13:33) — T5.54: jugadores en estado 2 (y en 3 si x != 0); lo guarda en GameCfg+0x1C */
s32 fn_8002DAB4(s32 x) {
    s32 n = CS32(CFGB, 0x9C);
    s32 k = 0;
    s32 i;

    for (i = 0; i < n; i++) {
        s32 st = CS16(PLE(i), 0x6);

        if (st == 2) k++;
        if (x != 0 && st == 3) k++;
    }
    CS32(CFGB, 0x1C) = k;
    return k;
}

/* RKO (08/10/26 13:33) — T5.54: fn_8004DAE8(entrada, k) de los jugadores con el bit 1 de su +0x0 (cuenta releída en
 * cada vuelta) */
void fn_8002DBE8(s32 k) {
    s32 i;

    for (i = 0; i < CS32(CFGB, 0x9C); i++) {
        u8* pl = PLE(i);

        if (CU16(pl, 0x0) & 1) fn_8004DAE8(pl, k);
    }
}

/* RKO (08/10/26 13:33) — T5.54: fin de la partida: fn_8002DBE8(2) en el modo 7, (0) en 0-6 y 11; vuelve a la escena 3
 * (GameState+0x4C = -1, +0x44 = 3), quita 0x20000020 de GameCfg+0x8 y 0x20000000 de +0x3C y pone a 0 +0x0, +0x10,
 * +0x24, +0x14 y +0x18. x no se lee. */
void fn_8002DC68(s32 x) {
    s32 m = CS32(CFGB, 0x10);
    u32 f3c;
    u32 f8;

    (void)x;
    if (m == 7) {
        fn_8002DBE8(2);
    } else if ((m >= 0 && m < 7) || m == 0xB) {
        fn_8002DBE8(0);
    }
    f3c = CU32(CFGB, 0x3C);
    f8 = CU32(CFGB, 0x8);
    lbl_8022342C.result = -1;
    lbl_8022342C.scene = 3;
    CU32(CFGB, 0x8) = f8 & 0xDFFFFFDFu;
    CU32(CFGB, 0x3C) = f3c & ~0x20000000u;
    CU32(CFGB, 0x0) = 0;
    CS32(CFGB, 0x10) = 0;
    CS32(CFGB, 0x24) = 0;
    CS32(CFGB, 0x14) = 0;
    CS32(CFGB, 0x18) = 0;
}

/* RKO (08/10/26 18:46) — T5.55: C del port del manejador de fin de partida (fn_8002C9B4; lo llaman fn_8002C930 con
 * el bit 0x40 de GameCfg+0x0 y, por mensaje, fn_8002D464) y de lo que llama de esta TU: fn_8002D678, fn_8002D8E8,
 * fn_8002DB2C, fn_8002DD28, fn_8002DF34, seq_init_char_sel, fn_8002E158, fn_8002E170, story_ending, seq_init_story y
 * fn_8002E2BC. GameCfg: +0x10 modo de juego (0-13), +0x14 modo de combate (0-28), +0x18 pantalla siguiente, +0x84
 * capítulo de la historia (0-0x20), +0x225C fase de la historia (0-3). Desde el asm de GNT4 (SCON4 no parchea
 * 0x8002C9B4-0x8002E2E8); las 5 tablas de salto (jumptable_80207A00…80207BDC) van como switch o como índice. */
#include "guest/ppcint.h"

struct _TCGSEQ_TASK;
extern char lbl_801FE458[];           /* .rodata: +0x60 + k·0xC = «story/sKK» (k = 0..0x20) */
extern char lbl_801FE644[];           /* «story/s0e» */
extern char lbl_801FE650[];           /* «story/s1e» */
/* tsk.c la define void, pero en el DOL deja en r3 lo que devuelve fn_80014904 (nº de tareas), y en el port GCC la
 * compila como salto de cola (eax lo trae). Aquí con retorno; pendiente: que tsk.c lo devuelva. */
s32 fn_800148DC(void);
void call_HSD_PadRumbleRemoveAll(void);
s32 fn_8005D2F4(s32 c);
struct _TCGSEQ_TASK* seq_init(char* path, int prio, int arg);
void seq_init_choice(int i);
void fn_800878C4(s16 f);
void fn_80099DAC(s32 a, s32 b, s32 c, s32 d, s32 e);
void fn_8001B780(u8* pl);
void fn_80033F80(s32 x);
s32 fn_8002E438(s32 x);
void fn_8002F92C(s32 x);
void fn_8005AC08(s32 x);
void fn_80030308(s32 x);
void fn_8002E6DC(s32 x);

/* RKO (08/10/26 18:46) — T5.55: jugadores en estado 2 o 3 sin el bit 0x40 de su +0x0 (0 sin jugadores). x no se lee. */
s32 fn_8002D678(s32 x) {
    s32 n = CS32(CFGB, 0x9C);
    s32 k = 0;
    s32 i;

    (void)x;
    for (i = 0; i < n; i++) {
        u8* pl = PLE(i);
        s32 st = CS16(pl, 0x6);

        if ((st == 2 || st == 3) && !(CU16(pl, 0x0) & 0x40)) k++;
    }
    return k;
}

/* RKO (08/10/26 18:46) — T5.55: cada jugador (cuenta releída en cada vuelta): fn_8001B780(entrada) (el asm deja x en
 * r4, que el callee no lee), +0x1C = 0 y quita 0xC0 de su +0x0 (u16). Devuelve -1. */
s32 fn_8002D8E8(s32 x) {
    s32 i;

    (void)x;
    for (i = 0; i < CS32(CFGB, 0x9C); i++) {
        u8* pl = PLE(i);

        fn_8001B780(pl);
        CS32(pl, 0x1C) = 0;
        CU16(pl, 0x0) = (u16)(CU16(pl, 0x0) & 0xFF3Fu);
    }
    return -1;
}

/* RKO (08/10/26 18:46) — T5.55: 0 en el modo 0; si no, el bit 2 de GameCfg+0x144 */
s32 fn_8002DB2C(void) {
    if (CS32(CFGB, 0x10) == 0) return 0;
    return (s32)((CU32(CFGB, 0x144) >> 2) & 1);
}

/* RKO (08/10/26 18:46) — T5.55: GameCfg+0x18 = 7; devuelve 0 */
s32 fn_8002E158(void) {
    CS32(CFGB, 0x18) = 7;
    return 0;
}

/* RKO (08/10/26 18:46) — T5.55: mensaje de fin (fn_8002D648(3)) y fn_800878C4(1); devuelve 0. x no se lee. */
s32 fn_8002E170(s32 x) {
    (void)x;
    fn_8002D648(3);
    fn_800878C4(1);
    return 0;
}

/* RKO (08/10/26 18:46) — T5.55: en los modos 3-7 y 11: con fn_8002DB2C() == 0, fn_8005AC08 y vuelta al modo 10
 * (GameCfg+0x0 = 0x41, +0x24 = +0x225C = 0; devuelve 0); si no, modo 7 (+0x0 = 1, +0x24 = 0), fn_8002E170 y devuelve
 * 1. En los demás modos, 0. x no se lee. */
s32 fn_8002DD28(s32 x) {
    s32 m = CS32(CFGB, 0x10);

    (void)x;
    if (!((m >= 3 && m < 8) || m == 0xB)) return 0;
    if (fn_8002DB2C() == 0) {
        fn_8005AC08(0);
        CS32(CFGB, 0x24) = 0;
        CS32(CFGB, 0x225C) = 0;
        CS32(CFGB, 0x10) = 0xA;
        CU32(CFGB, 0x0) = 0x41;
        return 0;
    }
    CU32(CFGB, 0x0) = 1;
    CS32(CFGB, 0x10) = 7;
    CS32(CFGB, 0x24) = 0;
    fn_8002E170(0);
    return 1;
}

/* RKO (08/10/26 18:46) — T5.55: en los modos 0-7, 11 y 13: GameCfg+0x0 = x | 1, modo 3, +0x24 = 0, fn_80030308(0) y
 * fn_8002E6DC(0); en los demás, nada */
void fn_8002DF34(s32 x) {
    s32 m = CS32(CFGB, 0x10);

    if ((m >= 0 && m < 8) || m == 0xB || m == 0xD) {
        CU32(CFGB, 0x0) = (u32)x | 1u;
        CS32(CFGB, 0x10) = 3;
        CS32(CFGB, 0x24) = 0;
        fn_80030308(0);
        fn_8002E6DC(0);
    }
}

/* RKO (08/10/26 18:46) — T5.55: a la selección de personaje: en los modos 0-7, GameCfg+0x0 = a | 1, modo 6, +0x24 =
 * +0x225C = 0 y seq_init_choice(1); en el 12, modo 10 con +0x0 = 0x40 (+0x24 = +0x225C = 0); en los demás, nada. b no
 * se lee. */
void seq_init_char_sel(int a, int b) {
    s32 m = CS32(CFGB, 0x10);

    (void)b;
    if (m >= 0 && m < 8) {
        CU32(CFGB, 0x0) = (u32)a | 1u;
        CS32(CFGB, 0x10) = 6;
        CS32(CFGB, 0x24) = 0;
        CS32(CFGB, 0x225C) = 0;
        seq_init_choice(1);
    } else if (m == 0xC) {
        CS32(CFGB, 0x10) = 0xA;
        CU32(CFGB, 0x0) = 0x40;
        CS32(CFGB, 0x24) = 0;
        CS32(CFGB, 0x225C) = 0;
    }
}

/* RKO (08/10/26 18:46) — T5.55: final de la historia: fase 2, fn_8002E158 y el vídeo 2 (h4m_play) entre dos
 * fn_800116D0, con fundido fn_80099DAC(0x1E, 0x100, 0, 1, 6); conserva GameState+0x4C/+0x50 (los leídos tras
 * fn_8002E158) y acaba con el mensaje de fin (fn_8002D648(3)). Devuelve 0; x no se lee. */
s32 story_ending(s32 x) {
    s32 res;
    s32 u50;

    (void)x;
    CS32(CFGB, 0x225C) = 2;
    fn_8002E158();
    res = lbl_8022342C.result;
    u50 = lbl_8022342C.unk50;
    fn_800878C4(1);
    fn_800116D0();
    h4m_play(2, 0, 1);
    fn_80099DAC(0x1E, 0x100, 0, 1, 6);
    fn_800116D0();
    lbl_8022342C.result = res;
    lbl_8022342C.unk50 = u50;
    fn_8002D648(3);
    return 0;
}

/* RKO (08/10/26 18:46) — T5.55: guion del epílogo: fase 2, pantalla 5 y «story/s0e» (GameCfg+0x8C == 0) o
 * «story/s1e» con prioridad 3. Devuelve 1; x no se lee. */
s32 seq_init_story(s32 x) {
    (void)x;
    fn_800878C4(1);
    CS32(CFGB, 0x225C) = 2;
    CS32(CFGB, 0x18) = 5;
    seq_init(CS32(CFGB, 0x8C) == 0 ? lbl_801FE644 : lbl_801FE650, 3, 0);
    return 1;
}

/* RKO (08/10/26 18:46) — T5.55: fase 0 → 1 (comparación sin signo); devuelve siempre 0. x no se lee. */
s32 fn_8002E2BC(s32 x) {
    (void)x;
    if (CU32(CFGB, 0x225C) == 0) CS32(CFGB, 0x225C) = 1;
    return 0;
}

/* RKO (08/10/26 18:46) — T5.55: registro elegido de la entrada i: +0xCC + (k mod d)·0x14, con k = s16 de su +0x40 y
 * d = GameCfg+0x7C (divw de Gekko); dirección en u32 de consola, como el asm (el resto puede ser negativo). */
static u32 finp_rec(s32 i, s32 d) {
    s32 k = CS16(PLE(i), 0x40);

    return GADDR(CFGB) + (u32)i * 0x2BCu + ((u32)PPC_MODW(k, d) * 0x14u + 0x218u);
}

/* RKO (08/10/26 18:46) — T5.55: capítulo de la historia (+0x84, sin signo): con 0-0x20, el guion «story/sKK» con
 * prioridad 6 (jumptable_80207A00); con más, modo 3 y mensaje de fin (fn_8002D648(3)). */
static void finp_story(void) {
    u32 k = CU32(CFGB, 0x84);

    if (k > 0x20) {
        CS32(CFGB, 0x10) = 3;
        fn_8002D648(3);
    } else {
        seq_init(lbl_801FE458 + 0x60 + k * 0xC, 6, 0);
    }
}

/* RKO (08/10/26 18:46) — T5.55: fin de la partida. Sin modo de combate (+0x14 == 0), fn_8002DC68 (vuelta al menú);
 * con más de 4 tareas vivas, espera (no hace nada); si no, para la vibración, quita el bit 0x40 de GameCfg+0x0 y
 * decide la pantalla siguiente según el modo de juego +0x10 (jumptable_80207BDC):
 *   1  combate 2-4, 9, 18, 27, 28: pantalla 4, fn_80033F80(1), modo 10 (+0x0 = 0x40); otros ≤ 28: selección
 *   2  fn_8002DC68
 *   3  según el combate (jumptable_80207AF8): fn_80033F80(0) y/o fn_8002DD28(8), fn_8002DC68 (28), y en 5, 10-13,
 *      19, 20 (sin el bit 0x100: récord +0xA0 hasta 999999 y +0x84 + 1) o 6-7 vuelta a la selección
 *   4  +0x140 = +0x80; sin jugadores activos (fn_8002D678), pantalla 4 y fn_8002DF34(8); si no, selección
 *   6  si fn_8002E2BC lo deja (siempre); combate 18: capítulo de la historia; si no, pantalla 4, y en 2 y 4 con los
 *      dos primeros jugadores en estado 2 el registro (finp_rec) del último con el bit 4; +0x140 = +0x80 y
 *      fn_8002DF34(8)
 *   7  historia según el combate (jumptable_80207B6C) y la fase +0x225C
 *   8, 9  capítulo de la historia
 *   10 fn_8002F92C(0) y seq_init_choice(2)
 *   11 +0x140 = +0x80, +0x80 = 1 o el registro del último jugador en estado 2, +0x48/+0x4C = +0x60/+0x64, +0x58 =
 *      fn_8005D2F4(+0x60), +0x98 = +0x6C, pantalla 4, modo 10 (+0x0 = 0x40) y bit 0x1000 en la +0x0 de sceneWork
 *   13 fn_8002DF34(8)
 *   0, 5, 12 y > 13: nada */
void fn_8002C9B4(void) {
    s32 ntsk = fn_800148DC();
    u32 bm;
    s32 st;
    s32 n;
    s32 d;
    s32 i;
    u32 rec;

    fn_80012FCC((MHeap*)lbl_80222BA8);
    if (CS32(CFGB, 0x14) == 0) {
        fn_8002DC68(0);
        return;
    }
    if (ntsk > 4) return;
    call_HSD_PadRumbleRemoveAll();
    CU32(CFGB, 0x0) &= ~0x40u;
    switch (CU32(CFGB, 0x10)) {
    case 1:
        bm = CU32(CFGB, 0x14);
        switch (bm) {
        case 2:
        case 3:
        case 4:
        case 9:
        case 18:
        case 27:
        case 28:
            CS32(CFGB, 0x18) = 4;
            fn_80033F80(1);
            CS32(CFGB, 0x10) = 0xA;
            CU32(CFGB, 0x0) = 0x40;
            break;
        default:
            if (bm <= 28) seq_init_char_sel(8, 0);
            break;
        }
        break;
    case 2:
        fn_8002DC68(0);
        break;
    case 3:
        switch (CU32(CFGB, 0x14)) {
        case 2:
        case 3:
        case 4:
        case 18:
        case 25:
        case 27:
            fn_80033F80(0);
            fn_8002DD28(8);
            break;
        case 8:
        case 9:
        case 21:
        case 22:
        case 23:
        case 24:
        case 26:
            fn_8002DD28(8);
            break;
        case 28:
            fn_8002DC68(0);
            break;
        case 5:
        case 10:
        case 11:
        case 12:
        case 13:
        case 19:
        case 20:
            if (CU32(CFGB, 0x0) & 0x100) {
                CS32(CFGB, 0x18) = 4;
                fn_8002DF34(8);
            } else {
                s32 a = (s32)((u32)CS32(CFGB, 0xA0) + 1u);
                s32 b = (s32)((u32)CS32(CFGB, 0x84) + 1u);

                CS32(CFGB, 0xA0) = a;
                CS32(CFGB, 0x84) = b;
                if (a > 999999) CS32(CFGB, 0xA0) = 999999;
                fn_80033F80(0);
                fn_8002D8E8(0);
                seq_init_char_sel(8, 0);
            }
            break;
        case 6:
        case 7:
            if ((CU32(CFGB, 0x8) & 0x20000000) && (CU32(CFGB, 0x3C) & 0x80)) {
                fn_8002DC68(0);
            } else {
                fn_8002D8E8(0);
                seq_init_char_sel(8, 0);
            }
            break;
        default: /* 0, 1, 14-17 y > 28 */
            break;
        }
        break;
    case 4:
        CS32(CFGB, 0x140) = CS32(CFGB, 0x80);
        if (fn_8002D678(0) == 0) {
            CS32(CFGB, 0x18) = 4;
            fn_8002DF34(8);
        } else {
            seq_init_char_sel(8, 0);
        }
        break;
    case 6:
        if (fn_8002E2BC(0) != 0) break;
        st = CS32(CFGB, 0x14);
        if (st == 0x12) {
            finp_story();
            break;
        }
        CS32(CFGB, 0x18) = 4;
        if ((st == 2 || st == 4) && CS16(CFGB, 0x152) == 2 && CS16(CFGB, 0x40E) == 2) {
            CS32(CFGB, 0x80) = 1;
            n = CS32(CFGB, 0x9C);
            d = CS32(CFGB, 0x7C);
            for (i = 0; i < n; i++) {
                if (CU16(PLE(i), 0x0) & 4) {
                    rec = finp_rec(i, d);
                    CU32(CFGB, 0x148) = rec;
                    CS32(CFGB, 0x80) = DP(gs16, rec + 4u)->v;
                }
            }
        }
        CS32(CFGB, 0x140) = CS32(CFGB, 0x80);
        fn_8002DF34(8);
        break;
    case 7:
        switch (CU32(CFGB, 0x14)) {
        case 2:
        case 4:
            st = CS32(CFGB, 0x225C);
            if (st == 0 || st == 1) {
                if (CU32(CFGB, 0x8) & 0x20000000) {
                    fn_8002D648(3);
                    CS32(CFGB, 0x225C) = 2;
                } else {
                    story_ending(0);
                }
            } else if (st == 2) {
                fn_8002E438(0);
            } else if (st == 3) {
                fn_8002DC68(0);
            }
            break;
        case 18:
            if (CU32(CFGB, 0x8) & 1) {
                if (CS16(CFGB, 0x18C) != CS32(CFGB, 0x7C) || CS32(CFGB, 0x404) != 0x17) {
                    fn_8002DC68(0);
                    break;
                }
                st = CS32(CFGB, 0x225C);
                if (st == 0 || st == 1) {
                    seq_init_story(0);
                } else if (st == 2 || st == 3) {
                    if (st == 2) CS32(CFGB, 0x225C) = 3;
                    fn_8002DC68(0);
                }
            } else {
                st = CS32(CFGB, 0x225C);
                if (st == 0 || st == 1) {
                    seq_init_story(0);
                } else if (st == 2) {
                    story_ending(0);
                    CS32(CFGB, 0x225C) = 3;
                } else if (st == 3) {
                    fn_8002DC68(0);
                }
            }
            break;
        case 3:
        case 8:
        case 9:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
            st = CS32(CFGB, 0x225C);
            if (st == 3) {
                fn_8002DC68(0);
            } else if (st >= 0 && st < 3) {
                fn_8002E438(0);
            }
            break;
        default: /* 0, 1, 5-7, 10-17, 19, 20 y > 27 */
            fn_8002DC68(0);
            break;
        }
        break;
    case 8:
    case 9:
        finp_story();
        break;
    case 10:
        fn_8002F92C(0);
        seq_init_choice(2);
        break;
    case 11:
        CS32(CFGB, 0x140) = CS32(CFGB, 0x80);
        n = CS32(CFGB, 0x9C);
        d = CS32(CFGB, 0x7C);
        CS32(CFGB, 0x80) = 1;
        for (i = 0; i < n; i++) {
            if (CS16(PLE(i), 0x6) == 2) {
                rec = finp_rec(i, d);
                CU32(CFGB, 0x148) = rec;
                CS32(CFGB, 0x80) = DP(gs16, rec + 4u)->v;
            }
        }
        {
            s32 a60 = CS32(CFGB, 0x60);
            s32 a64 = CS32(CFGB, 0x64);
            s32 r;
            s32 v6c;
            u32 sw;

            CS32(CFGB, 0x48) = a60;
            CS32(CFGB, 0x4C) = a64;
            r = fn_8005D2F4(a60);
            v6c = CS32(CFGB, 0x6C);
            CS32(CFGB, 0x58) = r;
            sw = CU32(CFGB, 0x221C);
            CS32(CFGB, 0x98) = v6c;
            CS32(CFGB, 0x18) = 4;
            CS32(CFGB, 0x10) = 0xA;
            CU32(CFGB, 0x0) = 0x40;
            DP(gu32, sw)->v |= 0x1000;
        }
        break;
    case 13:
        fn_8002DF34(8);
        break;
    default: /* 0, 5, 12 y > 13 */
        break;
    }
}

/* RKO (15/10/26 20:59) — T5.66: C del port de seis utilidades de GameCfg que alcanza la partida con mando (selección de
 * personaje, marcadores y fin de combate), desde el asm de GNT4. Entradas de jugador PLE(i) (0x2BC B desde +0x14C,
 * cuántas en +0x9C): +0x0 flags (u16), +0x6 estado (s16), +0x20 contador; bloques de mando de lbl_80222EB0 (0x40 B
 * por puerto, +0x28 botones pulsados). */
void fn_80033CD0(s32 x);
void fn_80037634(s32 x);

/* RKO (15/10/26 20:59) — T5.66: ¿algún jugador pide salir? Recorre las entradas (cuenta leída una vez) con su bloque
 * de mando: en estado 2 con contador > 10 o en estado 3 con contador < 0 vale 0x1000 (y también 0x100 si a != 0); en
 * el modo de combate 0xE vale 0x1000 siempre. 1 si alguno lo tiene, 0 si no. */
s32 fn_8002D6C4(s32 a) {
    s32 n = CS32(CFGB, 0x9C);
    s32 mode = CS32(CFGB, 0x14);
    s32 i;

    for (i = 0; i < n; i++) {
        u8* pl = PLE(i);
        u8* pad = DP(u8, GADDR(lbl_80222EB0) + (u32)i * 0x40u);
        s32 st = CS16(pl, 0x6);
        s32 f = 0;

        if (st == 2 && CS32(pl, 0x20) > 10) f = 1;
        if (st == 3 && CS32(pl, 0x20) < 0) f = 1;
        if (f) {
            if (a != 0 && (CU32(pad, 0x28) & 0x100)) return 1;
            if (CU32(pad, 0x28) & 0x1000) return 1;
        }
        if (mode == 0xE && (CU32(pad, 0x28) & 0x1000)) return 1;
    }
    return 0;
}

/* RKO (15/10/26 20:59) — T5.66: bit 0x4 de los flags (u16) de las entradas: x = 0 lo pone en pl si ninguna lo tiene
 * (cuenta leída una vez); 1 lo quita de todas y lo pone en pl; 2 lo pone en pl; 3 lo quita de todas (cuenta releída en
 * cada vuelta); otro x, nada. */
void fn_8002D7A0(u8* pl, s32 x) {
    s32 i, n, k;

    switch (x) {
    case 0:
        n = CS32(CFGB, 0x9C);
        k = 0;
        for (i = 0; i < n; i++) {
            if (CU16(PLE(i), 0x0) & 4) k++;
        }
        if (k != 0) return;
        CU16(pl, 0x0) = (u16)(CU16(pl, 0x0) | 4);
        return;
    case 1:
        for (i = 0; i < CS32(CFGB, 0x9C); i++) CU16(PLE(i), 0x0) = (u16)(CU16(PLE(i), 0x0) & ~4u);
        CU16(pl, 0x0) = (u16)(CU16(pl, 0x0) | 4);
        return;
    case 2:
        CU16(pl, 0x0) = (u16)(CU16(pl, 0x0) | 4);
        return;
    case 3:
        for (i = 0; i < CS32(CFGB, 0x9C); i++) CU16(PLE(i), 0x0) = (u16)(CU16(PLE(i), 0x0) & ~4u);
        return;
    default:
        return;
    }
}

/* RKO (15/10/26 20:59) — T5.66: jugadores en estado 3 (cuenta leída una vez) */
s32 fn_8002DA78(void) {
    s32 n = CS32(CFGB, 0x9C);
    s32 k = 0;
    s32 i;

    for (i = 0; i < n; i++) {
        if (CS16(PLE(i), 0x6) == 3) k++;
    }
    return k;
}

/* RKO (15/10/26 20:59) — T5.66: 0 en el modo 0; si no, el bit 0x40 de la palabra del registro +0x148 */
s32 fn_8002DB54(void) {
    if (CS32(CFGB, 0x10) == 0) return 0;
    return (s32)((DP(gu32, CU32(CFGB, 0x148))->v >> 6) & 1);
}

/* RKO (15/10/26 20:59) — T5.66: según el modo +0x10 (jumptable_80207CB8, 0-0x1A): 0 en el modo 0; en 8, 21, 23, 24 y
 * 26, 1 si el capítulo +0x84 llega a 0x3E6; si no (y en los demás modos y > 0x1A), el bit 0x4 de la palabra del
 * registro +0x148. */
s32 fn_8002DB80(void) {
    u32 m = CU32(CFGB, 0x10);

    if (m <= 0x1A) {
        switch (m) {
        case 0:
            return 0;
        case 8:
        case 21:
        case 23:
        case 24:
        case 26:
            if (CS32(CFGB, 0x84) >= 0x3E6) return 1;
            break;
        default:
            break;
        }
    }
    return (DP(gu32, CU32(CFGB, 0x148))->v & 4) ? 1 : 0;
}

/* RKO (15/10/26 20:59) — T5.66: avance del modo de juego +0x10 (jumptable_80207D98, 0-0xB) al acabar un combate; a no
 * se lee. 0: fn_80033CD0(0), +0x0 = v, +0x8 = 0, modo 6, +0x24 = 0. 1: fn_80037634(3), +0x0 = v, +0x24 = 0. 6: con 0xC
 * en +0x0, fn_80037634(2) y +0x24 = 0. 3: con 0x400 en +0x0, fn_80037634(8), +0x0 = 2, +0x8 |= 0x20, modo 0xB y
 * +0x24 = 0; si no, con 0xC, fn_80037634(2), +0x0 = 2, modo 4 y +0x24 = 0. Los demás, nada. */
void fn_8002E03C(s32 a, s32 v) {
    u32 m = CU32(CFGB, 0x10);
    u32 f;

    (void)a;
    if (m > 0xB) return;
    switch (m) {
    case 0:
        fn_80033CD0(0);
        CS32(CFGB, 0x0) = v;
        CU32(CFGB, 0x8) = 0;
        CS32(CFGB, 0x10) = 6;
        CS32(CFGB, 0x24) = 0;
        break;
    case 1:
        fn_80037634(3);
        CS32(CFGB, 0x0) = v;
        CS32(CFGB, 0x24) = 0;
        break;
    case 6:
        if (CU32(CFGB, 0x0) & 0xC) {
            fn_80037634(2);
            CS32(CFGB, 0x24) = 0;
        }
        break;
    case 3:
        f = CU32(CFGB, 0x0);
        if (f & 0x400) {
            u32 f8;

            fn_80037634(8);
            f8 = CU32(CFGB, 0x8);
            CU32(CFGB, 0x0) = 2;
            CU32(CFGB, 0x8) = f8 | 0x20;
            CS32(CFGB, 0x10) = 0xB;
            CS32(CFGB, 0x24) = 0;
        } else if (f & 0xC) {
            fn_80037634(2);
            CU32(CFGB, 0x0) = 2;
            CS32(CFGB, 0x10) = 4;
            CS32(CFGB, 0x24) = 0;
        }
        break;
    default:
        break;
    }
}

/* RKO (16/10/26 18:15) — T5.68: C del port de fn_8002D95C (18 242 llamadas en vscom con mando) y fn_8002DEB0, desde el
 * asm de GNT4 (SCON4 no parchea 0x8002D95C-0x8002DF34):
 *  - fn_8002D95C: en los modos de combate +0x14 2, 3, 4, 9, 18, 27 y 28 (jumptable_80207C44, 0-0x1C sin signo; los
 *    demás y > 0x1C, nada), las entradas de jugador 0 y 1 en estado 3 (eligiendo continuar) con contador < 0 pasan a
 *    contador 600 y +0x24 = 1; después, si fn_8002DAB4(0) da 0, fn_8002DEB0(0).
 *  - fn_8002DEB0(x): en los modos de juego +0x10 0, 2-7 y 0xB, fn_80037634(1), +0x0 = x, modo 1 y +0x24 = 0. */
void fn_8002DEB0(s32 x);

void fn_8002D95C(void) {
    switch (CU32(CFGB, 0x14)) {
    case 2:
    case 3:
    case 4:
    case 9:
    case 18:
    case 27:
    case 28:
        if (CS16(PLE(0), 0x6) == 3 && CS32(PLE(0), 0x20) < 0) {
            CS32(PLE(0), 0x20) = 0x258;
            CS32(PLE(0), 0x24) = 1;
        }
        if (CS16(PLE(1), 0x6) == 3 && CS32(PLE(1), 0x20) < 0) {
            CS32(PLE(1), 0x20) = 0x258;
            CS32(PLE(1), 0x24) = 1;
        }
        if (fn_8002DAB4(0) == 0) fn_8002DEB0(0);
        break;
    default:
        break;
    }
}

void fn_8002DEB0(s32 x) {
    switch (CS32(CFGB, 0x10)) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 0xB:
        fn_80037634(1);
        CS32(CFGB, 0x0) = x;
        CS32(CFGB, 0x10) = 1;
        CS32(CFGB, 0x24) = 0;
        break;
    default:
        break;
    }
}

/* RKO (29/10/26 11:04) — T5.77 (P2): C del port de fn_8002D458, fn_8002D460, fn_8002D8A0, fn_8002DA08, fn_8002DB14 y fn_8002DDD8,
 * desde el asm de GNT4 (SCON4 no parchea 0x8002D458-0x8002DEB0; cmpver: iguales en las dos versiones). fn_8002D8A0 y
 * fn_8002DDD8 son el fin de partida al perder (los llaman fn_8004DAE8/fn_8004DA18 y fn_8002D464): con ellas en stub la
 * historia de G4NJDA se congelaba en el fin de partida y en las スコアアタック la derrota contaba como victoria.
 *  - fn_8002D458: devuelve 0 (0x1D/08 de seq9.c). fn_8002D460: no hace nada (a y b no se leen).
 *  - fn_8002D8A0: jugadores en estado 1 o 2 (+0x6 de la entrada, s16); el asm declara void pero deja la cuenta en r3.
 *  - fn_8002DA08: +0x20 / 60 (división con signo) del primer jugador en estado 3; -1 si no hay. a no se lee.
 *  - fn_8002DB14: el bit 1 de la primera palabra de lo que apunta GameCfg+0x148.
 *  - fn_8002DDD8(x): en los modos de juego +0x10 0, 1, 3-6 y 0xB, según el modo de combate +0x14 (jumptable_80207D24,
 *    0-0x1C sin signo): 2, 3, 4, 9, 18, 25, 27 y 28 → fn_80037634(0), +0x0 = x, modo 2, +0x24 = 0; 8, 21-24 y 26 →
 *    +0x0 = 1, modo 7, +0x24 = 0, fase de la historia +0x225C = 2 y fn_80037634(6) (las escrituras antes de la llamada,
 *    como el asm). Los demás, nada. */
s32 fn_8002D458(void) {
    return 0;
}

void fn_8002D460(s32 a, s32 b) {
    (void)a;
    (void)b;
}

s32 fn_8002D8A0(void) {
    s32 n = CS32(CFGB, 0x9C);
    s32 k = 0;
    s32 i;

    for (i = 0; i < n; i++) {
        s32 st = CS16(PLE(i), 0x6);

        if (st == 1) k++;
        if (st == 2) k++;
    }
    return k;
}

s32 fn_8002DA08(s32 a) {
    s32 n = CS32(CFGB, 0x9C);
    s32 i;

    (void)a;
    for (i = 0; i < n; i++) {
        if (CS16(PLE(i), 0x6) == 3) return CS32(PLE(i), 0x20) / 60;
    }
    return -1;
}

s32 fn_8002DB14(void) {
    u32 p = CU32(CFGB, 0x148);

    return (s32)((DP(gu32, p)->v >> 1) & 1);
}

void fn_8002DDD8(s32 x) {
    switch (CS32(CFGB, 0x10)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 0xB:
        break;
    default:
        return;
    }
    switch (CU32(CFGB, 0x14)) {
    case 2:
    case 3:
    case 4:
    case 9:
    case 18:
    case 25:
    case 27:
    case 28:
        fn_80037634(0);
        CS32(CFGB, 0x0) = x;
        CS32(CFGB, 0x10) = 2;
        CS32(CFGB, 0x24) = 0;
        break;
    case 8:
    case 21:
    case 22:
    case 23:
    case 24:
    case 26:
        CS32(CFGB, 0x0) = 1;
        CS32(CFGB, 0x10) = 7;
        CS32(CFGB, 0x24) = 0;
        CS32(CFGB, 0x225C) = 2;
        fn_80037634(6);
        break;
    default:
        break;
    }
}
#undef PLE
#undef CFGB
#endif
