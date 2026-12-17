/* RKO (27/09/26 14:46) — RKO (27/09/26 14:46) — T5.35: game/eft_fam.c (G4NJDA): familias de partículas de cada personaje (reiniciarlas, quitarlas). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_8004F234();
void fn_8004F3F0();
void fn_8004F550();
void fn_8004F570();
void fn_800E42F0();
extern u8 lbl_8024AD70[];
extern u8 lbl_802773C0[8];
extern u8 lbl_80277830[4];
void psKillFamily();
void psKillGenerator();
void psKillParticle();
void psPauseFamily();
void psRestartFamily();
void fn_800E6298();
void fn_800E6364();
void fn_800E63B8();
void fn_800E6474();

asm void fn_800E6298() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    lwz r0, lbl_80277830(r13)
    cmplwi r0, 0x0
    mr r30, r0
    beq lbl_800E62E4
lbl_800E62C0:
    lbz r0, 0x19(r30)
    lwz r4, 0x978(r31)
    cmpw r0, r4
    bne lbl_800E62D8
    lhz r3, 0x1c(r30)
    bl psPauseFamily
lbl_800E62D8:
    lwz r30, 0x0(r30)
    cmplwi r30, 0x0
    bne lbl_800E62C0
lbl_800E62E4:
    lwz r0, 0x978(r31)
    lis r3, lbl_8024AD70@ha
    addi r3, r3, lbl_8024AD70@l
    slwi r0, r0, 2
    lwzx r3, r3, r0
    b lbl_800E6310
lbl_800E62FC:
    lwz r0, 0x4(r3)
    lwz r4, 0x0(r3)
    ori r0, r0, 0x800
    stw r0, 0x4(r3)
    mr r3, r4
lbl_800E6310:
    cmplwi r3, 0x0
    bne lbl_800E62FC
    lwz r5, lbl_80277830(r13)
    b lbl_800E6344
lbl_800E6320:
    lbz r3, 0x19(r5)
    lwz r0, 0x978(r31)
    lwz r4, 0x0(r5)
    cmpw r3, r0
    bne lbl_800E6340
    lwz r0, 0x4(r5)
    ori r0, r0, 0x800
    stw r0, 0x4(r5)
lbl_800E6340:
    mr r5, r4
lbl_800E6344:
    cmplwi r5, 0x0
    bne lbl_800E6320
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E6364() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_800E63A8
    lwz r4, 0x0(r3)
    rlwinm. r0, r4, 0, 7, 7
    beq lbl_800E6390
    bl fn_8004F550
    bl fn_800E63B8
    b lbl_800E63A8
lbl_800E6390:
    rlwinm. r0, r4, 0, 8, 8
    beq lbl_800E63A4
    bl fn_8004F570
    bl fn_800E63B8
    b lbl_800E63A8
lbl_800E63A4:
    bl fn_800E63B8
lbl_800E63A8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E63B8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, lbl_80277830(r13)
    cmplwi r0, 0x0
    mr r31, r0
    beq lbl_800E6404
lbl_800E63E0:
    lbz r0, 0x19(r31)
    lwz r4, 0x978(r30)
    cmpw r0, r4
    bne lbl_800E63F8
    lhz r3, 0x1c(r31)
    bl psKillFamily
lbl_800E63F8:
    lwz r31, 0x0(r31)
    cmplwi r31, 0x0
    bne lbl_800E63E0
lbl_800E6404:
    lwz r0, 0x978(r30)
    lis r3, lbl_8024AD70@ha
    addi r3, r3, lbl_8024AD70@l
    slwi r0, r0, 2
    lwzx r3, r3, r0
    b lbl_800E6428
lbl_800E641C:
    lwz r31, 0x0(r3)
    bl psKillParticle
    mr r3, r31
lbl_800E6428:
    cmplwi r3, 0x0
    bne lbl_800E641C
    lwz r3, lbl_80277830(r13)
    b lbl_800E6454
lbl_800E6438:
    lbz r4, 0x19(r3)
    lwz r0, 0x978(r30)
    lwz r31, 0x0(r3)
    cmpw r4, r0
    bne lbl_800E6450
    bl psKillGenerator
lbl_800E6450:
    mr r3, r31
lbl_800E6454:
    cmplwi r3, 0x0
    bne lbl_800E6438
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E6474() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, lbl_80277830(r13)
    cmplwi r0, 0x0
    beq lbl_800E6560
    mr r31, r0
    li r30, 0x0
lbl_800E64A4:
    lbz r0, 0x19(r31)
    lwz r4, 0x978(r29)
    cmpw r0, r4
    bne lbl_800E64C0
    lhz r3, 0x1c(r31)
    bl psRestartFamily
    addi r30, r30, 0x1
lbl_800E64C0:
    lwz r31, 0x0(r31)
    cmplwi r31, 0x0
    bne lbl_800E64A4
    lwz r0, 0x978(r29)
    li r3, 0x1
    lwz r4, lbl_802773C0(r13)
    cmpwi r30, 0x0
    slw r0, r3, r0
    or r0, r4, r0
    stw r0, lbl_802773C0(r13)
    beq lbl_800E6560
    lwz r0, 0x0(r29)
    clrlwi. r0, r0, 31
    beq lbl_800E6560
    mr r3, r29
    bl fn_8004F3F0
    cmpwi r3, 0x0
    beq lbl_800E6514
    mr r3, r29
    bl fn_800E6298
    b lbl_800E6560
lbl_800E6514:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_800E6560
    lwz r0, 0x868(r29)
    cmpwi r0, 0x0
    ble lbl_800E6560
    mr r3, r29
    bl fn_800E42F0
    cmpwi r3, 0x0
    beq lbl_800E6560
    mr r3, r29
    bl fn_800E6298
    lwz r0, 0x978(r29)
    li r3, 0x1
    lwz r4, lbl_802773C0(r13)
    slw r0, r3, r0
    andc r0, r4, r0
    stw r0, lbl_802773C0(r13)
lbl_800E6560:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
#include "guest/ppcint.h"
#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)

extern gu32 lbl_80277830;           /* lista de familias de partículas */
extern gu32 lbl_802773C0;           /* máscara de personajes con familias reiniciadas */
void psRestartFamily(s32 id, s32 link);   /* RKO (03/10/26 21:01) — T5.52: particle.c; el asm pasa también la lista en r4 (c+0x978) */
s32 fn_8004F3F0(u8* c);
s32 fn_8004F234(s32 x);
s32 fn_800E42F0(u8* c);
void fn_800E6298(u8* c);

/* reiniciar las familias de partículas del personaje (+0x978 = su índice) */
void fn_800E6474(u8* c) {
    u8* f;
    s32 n = 0;

    if (lbl_80277830.v == 0) return;
    for (f = DP(u8, lbl_80277830.v); f != NULL; f = DP(u8, CU32(f, 0x0))) {
        if ((s32)f[0x19] == CS32(c, 0x978)) {
            psRestartFamily(((gu16*)(f + 0x1C))->v, CS32(c, 0x978));
            n++;
        }
    }
    /* RKO (03/10/26 21:02) — T5.52: slw de PowerPC (desplazamientos de 32-63 dan 0; en x86 1u << n solo mira 5 bits) y el else
     * que faltaba: si fn_8004F3F0 da algo, el asm sale tras fn_800E6298 (ppcdiff: 3 DISTINTOS antes de arreglarlo) */
    lbl_802773C0.v |= PPC_SLW(1, (u32)CS32(c, 0x978));
    if (n != 0 && (CU32(c, 0x0) & 1)) {
        if (fn_8004F3F0(c) != 0) {
            fn_800E6298(c);
        } else if (fn_8004F234(0) != 0 && CS32(c, 0x868) > 0 && fn_800E42F0(c) != 0) {
            fn_800E6298(c);
            lbl_802773C0.v &= ~PPC_SLW(1, (u32)CS32(c, 0x978));
        }
    }
}
/* RKO (12/10/26 17:44) — T5.62 (mixtoA, para empalmar en eft_fam.c antes del #endif final): fn_800E6298, desde el asm:
 * pausar las familias de partículas del personaje c (+0x978 = su índice, releído en cada vuelta como el asm):
 * psPauseFamily(id, c+0x978) de cada generador suyo y el flag 0x800 en sus partículas (lbl_8024AD70[c+0x978], índice en
 * u32 como el asm) y en sus generadores (como fn_800E61D4 de code_800e5bc0.c, con la familia del personaje). La alcanza
 * fn_800E6474 cuando fn_800E42F0 (T5.62) da ≠ 0: 9 llamadas en la ejecución larga de mixtoA. */
extern u8 lbl_8024AD70[];              /* listas de partículas por familia */
void psPauseFamily(s32 id, s32 link);  /* particle.c */

void fn_800E6298(u8* c) {
    u8* p;

    for (p = DP(u8, lbl_80277830.v); p != NULL; p = DP(u8, CU32(p, 0x0))) {
        if ((s32)p[0x19] == CS32(c, 0x978)) psPauseFamily(((gu16*)(p + 0x1C))->v, CS32(c, 0x978));
    }
    for (p = DP(u8, DP(gu32, GADDR(lbl_8024AD70) + (CU32(c, 0x978) << 2))->v); p != NULL; p = DP(u8, CU32(p, 0x0))) {
        CU32(p, 0x4) |= 0x800;
    }
    for (p = DP(u8, lbl_80277830.v); p != NULL;) {
        u8* next = DP(u8, CU32(p, 0x0));

        if ((s32)p[0x19] == CS32(c, 0x978)) CU32(p, 0x4) |= 0x800;
        p = next;
    }
}

/* RKO (15/10/26 14:21) — T5.65: fn_800E63B8 y fn_800E6364 (0x03 de seq6.c, 3 llamadas como stub en la ejecución larga),
 * desde el asm. fn_800E63B8 quita las familias de partículas del personaje c (+0x978 = su índice, releído en cada vuelta
 * como el asm): psKillFamily(id, c+0x978) de cada generador suyo de lbl_80277830, psKillParticle de cada partícula de
 * lbl_8024AD70[c+0x978] (índice en u32; el siguiente se lee antes de matarla) y psKillGenerator de cada generador suyo
 * (el siguiente, antes de comparar). fn_800E6364: con c ≠ NULL, la de su dueño (bit 0x01000000 de c+0x0:
 * fn_8004F550), la de su acompañante (bit 0x00800000: fn_8004F570) o la suya; el asm pasa el retorno tal cual (NULL
 * incluido) y no comprueba nada más. */
void psKillFamily(s32 id, s32 link);   /* particle.c */
void psKillParticle(void* p);          /* particle.c (HSD_Particle*) */
void psKillGenerator(void* gp);        /* generator.c (PsGen*) */
u8* fn_8004F550(u8* c);                /* code_8004cfac.c: dueño */
u8* fn_8004F570(u8* c);                /* code_8004cfac.c: acompañante */
void fn_800E63B8(u8* c);
void fn_800E6364(u8* c);

void fn_800E63B8(u8* c) {
    u8* p;

    for (p = DP(u8, lbl_80277830.v); p != NULL; p = DP(u8, CU32(p, 0x0))) {
        if ((s32)p[0x19] == CS32(c, 0x978)) psKillFamily(((gu16*)(p + 0x1C))->v, CS32(c, 0x978));
    }
    for (p = DP(u8, DP(gu32, GADDR(lbl_8024AD70) + (CU32(c, 0x978) << 2))->v); p != NULL;) {
        u8* next = DP(u8, CU32(p, 0x0));

        psKillParticle(p);
        p = next;
    }
    for (p = DP(u8, lbl_80277830.v); p != NULL;) {
        u8* next = DP(u8, CU32(p, 0x0));

        if ((s32)p[0x19] == CS32(c, 0x978)) psKillGenerator(p);
        p = next;
    }
}

void fn_800E6364(u8* c) {
    u32 f;

    if (c == NULL) return;
    f = CU32(c, 0x0);
    if (f & 0x01000000) {
        fn_800E63B8(fn_8004F550(c));
    } else if (f & 0x00800000) {
        fn_800E63B8(fn_8004F570(c));
    } else {
        fn_800E63B8(c);
    }
}

#endif
