/* RKO (08/10/26 13:50) — T5.54: game/code_80057144.c (0x80057144-0x80057598, G4NJDA; tramo del hueco entre chr_init.c y chr_tbl.c, que va de 0x8005633C a 0x8005CEAC; sin parches de SCON4 en el hueco; decomp propio desde el asm de GNT4): récords (load_all_high_scores y load_high_scores, 2 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_800D3A1C();
extern u8 lbl_80200BF0[];
extern u8 lbl_80209230[];
extern u8 lbl_80224B58[];
extern u8 lbl_80277090[4];
extern u8 lbl_80277094[4];
void load_all_high_scores();
void load_high_scores();

asm void load_all_high_scores() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80224B58@ha
    li r4, 0xa
    stw r0, 0x14(r1)
    li r0, 0x0
    addi r3, r3, lbl_80224B58@l
    stw r4, lbl_80277094(r13)
    li r4, 0x0
    addi r3, r3, 0x268
    stw r0, lbl_80277090(r13)
    bl load_high_scores
    lis r3, lbl_80224B58@ha
    li r4, 0x1
    addi r3, r3, lbl_80224B58@l
    addi r3, r3, 0x3f8
    bl load_high_scores
    lis r3, lbl_80224B58@ha
    li r4, 0x0
    addi r3, r3, lbl_80224B58@l
    addi r3, r3, 0x588
    bl load_high_scores
    lis r3, lbl_80224B58@ha
    li r4, 0x0
    addi r3, r3, lbl_80224B58@l
    addi r3, r3, 0x718
    bl load_high_scores
    lis r3, lbl_80224B58@ha
    li r4, 0x0
    addi r3, r3, lbl_80224B58@l
    addi r3, r3, 0x8a8
    bl load_high_scores
    lis r3, lbl_80224B58@ha
    li r4, 0x5
    addi r3, r3, lbl_80224B58@l
    addi r3, r3, 0xa38
    bl load_high_scores
    lis r3, lbl_80224B58@ha
    li r4, 0x6
    addi r3, r3, lbl_80224B58@l
    addi r3, r3, 0xbc8
    bl load_high_scores
    lis r3, lbl_80224B58@ha
    li r4, 0x7
    addi r3, r3, lbl_80224B58@l
    addi r3, r3, 0xd58
    bl load_high_scores
    lis r3, lbl_80224B58@ha
    li r4, 0x8
    addi r3, r3, lbl_80224B58@l
    addi r3, r3, 0xee8
    bl load_high_scores
    lis r3, lbl_80224B58@ha
    li r4, 0x9
    addi r3, r3, lbl_80224B58@l
    addi r3, r3, 0x1078
    bl load_high_scores
    lis r3, lbl_80224B58@ha
    li r4, 0xa
    addi r3, r3, lbl_80224B58@l
    addi r3, r3, 0x1208
    bl load_high_scores
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void load_high_scores() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r5, lbl_80209230@ha
    lis r6, lbl_80200BF0@ha
    stw r0, 0x44(r1)
    addi r5, r5, lbl_80209230@l
    stmw r19, 0xc(r1)
    addi r31, r6, lbl_80200BF0@l
    mr r19, r4
    mr r30, r3
    addi r29, r5, 0x78
    addi r28, r5, 0xa0
    addi r27, r5, 0x28
    addi r26, r5, 0x50
    addi r25, r5, 0xc8
    addi r24, r5, 0xf0
    addi r23, r5, 0x118
    addi r22, r5, 0x0
    addi r21, r31, 0x30
    li r20, 0x0
    b lbl_80057578
lbl_800572A0:
    cmpw r20, r3
    subi r4, r3, 0x1
    bge lbl_800572B0
    mr r4, r20
lbl_800572B0:
    li r0, 0x0
    cmpwi r19, 0xa
    stw r0, 0xc(r30)
    stw r0, 0x10(r30)
    bne lbl_800572D8
    slwi r0, r4, 2
    addi r3, r31, 0x350
    lwzx r0, r3, r0
    stw r0, 0x14(r30)
    b lbl_800572E8
lbl_800572D8:
    slwi r0, r4, 2
    addi r3, r31, 0x328
    lwzx r0, r3, r0
    stw r0, 0x14(r30)
lbl_800572E8:
    slwi r0, r4, 2
    cmpwi r19, 0x5
    lwzx r3, r21, r0
    stw r3, 0x18(r30)
    bne lbl_8005730C
    addi r3, r31, 0x80
    lwzx r3, r3, r0
    stw r3, 0x1c(r30)
    b lbl_80057340
lbl_8005730C:
    cmpwi r19, 0x6
    bne lbl_80057324
    addi r3, r31, 0x58
    lwzx r3, r3, r0
    stw r3, 0x1c(r30)
    b lbl_80057340
lbl_80057324:
    cmpwi r19, 0x8
    bne lbl_8005733C
    addi r3, r31, 0xa8
    lwzx r3, r3, r0
    stw r3, 0x1c(r30)
    b lbl_80057340
lbl_8005733C:
    stw r3, 0x1c(r30)
lbl_80057340:
    cmpwi r19, 0x7
    bne lbl_80057368
    slwi r3, r4, 3
    addi r5, r31, 0x170
    add r5, r5, r3
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    sth r4, 0x20(r30)
    sth r3, 0x22(r30)
    b lbl_80057444
lbl_80057368:
    cmpwi r19, 0x6
    bne lbl_80057390
    slwi r3, r4, 3
    addi r5, r31, 0x120
    add r5, r5, r3
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    sth r4, 0x20(r30)
    sth r3, 0x22(r30)
    b lbl_80057444
lbl_80057390:
    cmpwi r19, 0x8
    bne lbl_800573C0
    mulli r3, r4, 0xc
    addi r5, r31, 0x1c0
    add r5, r5, r3
    lwz r3, 0x0(r5)
    lwz r4, 0x4(r5)
    sth r3, 0x20(r30)
    lwz r3, 0x8(r5)
    sth r4, 0x22(r30)
    sth r3, 0x24(r30)
    b lbl_80057444
lbl_800573C0:
    cmpwi r19, 0x9
    bne lbl_800573F0
    mulli r3, r4, 0xc
    addi r5, r31, 0x238
    add r5, r5, r3
    lwz r3, 0x0(r5)
    lwz r4, 0x4(r5)
    sth r3, 0x20(r30)
    lwz r3, 0x8(r5)
    sth r4, 0x22(r30)
    sth r3, 0x24(r30)
    b lbl_80057444
lbl_800573F0:
    cmpwi r19, 0xa
    bne lbl_80057420
    mulli r3, r4, 0xc
    addi r5, r31, 0x2b0
    add r5, r5, r3
    lwz r3, 0x0(r5)
    lwz r4, 0x4(r5)
    sth r3, 0x20(r30)
    lwz r3, 0x8(r5)
    sth r4, 0x22(r30)
    sth r3, 0x24(r30)
    b lbl_80057444
lbl_80057420:
    cmpwi r19, 0x0
    bne lbl_80057438
    addi r3, r31, 0xd0
    lwzx r3, r3, r0
    sth r3, 0x20(r30)
    b lbl_80057444
lbl_80057438:
    addi r3, r31, 0xf8
    lwzx r3, r3, r0
    sth r3, 0x20(r30)
lbl_80057444:
    cmpwi r19, 0x9
    bne lbl_8005745C
    addi r3, r31, 0x3c8
    lwzx r0, r3, r0
    stw r0, 0x10(r30)
    b lbl_80057480
lbl_8005745C:
    cmpwi r19, 0x7
    bne lbl_80057474
    addi r3, r31, 0x3a0
    lwzx r0, r3, r0
    stw r0, 0x10(r30)
    b lbl_80057480
lbl_80057474:
    addi r3, r31, 0x378
    lwzx r0, r3, r0
    stw r0, 0x10(r30)
lbl_80057480:
    li r3, 0x0
    li r0, 0x54
    sth r3, 0x26(r30)
    cmpwi r19, 0x7
    stb r0, 0x0(r30)
    stb r0, 0x5(r30)
    stb r0, 0x1(r30)
    stb r0, 0x6(r30)
    stb r0, 0x2(r30)
    stb r0, 0x7(r30)
    stb r0, 0x3(r30)
    stb r0, 0x8(r30)
    stb r0, 0x4(r30)
    stb r0, 0x9(r30)
    bne lbl_800574D8
    lwz r4, 0x0(r29)
    mr r3, r30
    bl fn_800D3A1C
    lwz r4, 0x0(r28)
    addi r3, r30, 0x5
    bl fn_800D3A1C
    b lbl_80057550
lbl_800574D8:
    cmpwi r19, 0x6
    bne lbl_800574FC
    lwz r4, 0x0(r27)
    mr r3, r30
    bl fn_800D3A1C
    lwz r4, 0x0(r26)
    addi r3, r30, 0x5
    bl fn_800D3A1C
    b lbl_80057550
lbl_800574FC:
    cmpwi r19, 0x8
    bne lbl_80057514
    lwz r4, 0x0(r25)
    mr r3, r30
    bl fn_800D3A1C
    b lbl_80057550
lbl_80057514:
    cmpwi r19, 0x9
    bne lbl_8005752C
    lwz r4, 0x0(r24)
    mr r3, r30
    bl fn_800D3A1C
    b lbl_80057550
lbl_8005752C:
    cmpwi r19, 0xa
    bne lbl_80057544
    lwz r4, 0x0(r23)
    mr r3, r30
    bl fn_800D3A1C
    b lbl_80057550
lbl_80057544:
    lwz r4, 0x0(r22)
    mr r3, r30
    bl fn_800D3A1C
lbl_80057550:
    addi r30, r30, 0x28
    addi r29, r29, 0x4
    addi r28, r28, 0x4
    addi r27, r27, 0x4
    addi r26, r26, 0x4
    addi r25, r25, 0x4
    addi r24, r24, 0x4
    addi r23, r23, 0x4
    addi r22, r22, 0x4
    addi r20, r20, 0x1
lbl_80057578:
    lwz r3, lbl_80277094(r13)
    cmpw r20, r3
    blt lbl_800572A0
    lmw r19, 0xc(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

#else
/* …C del port… */
/* RKO (15/10/26 20:00) — T5.66: los récords por defecto (load_all_high_scores, 1 llamada como stub en el arranque,
 * y load_high_scores, que pasa a alcanzarse), desde el asm. load_all_high_scores pone lbl_80277094 = 10 entradas por
 * tabla y lbl_80277090 = 0, y rellena las 11 tablas de la partida (lbl_80224B58 + 0x268 + k·0x190, 10 × 0x28 B) con
 * los modos 0, 1, 0, 0, 0, 5, 6, 7, 8, 9 y 10. load_high_scores(tabla, modo) copia de las tablas de lbl_80200BF0 los
 * valores de cada puesto y convierte los nombres por defecto (cadenas Shift-JIS de lbl_80209230) con fn_800D3A1C
 * (code_800cf300.c). */
#include "game/sdk.h"

#define HS_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define HS_H(p, o) (((gu16*)((u8*)(p) + (o)))->v)

extern u8 lbl_80224B58[];        /* búfer de la partida (.bss, 0x1670 B) */
extern u8 lbl_80200BF0[];        /* .rodata: tablas de los récords por defecto */
extern u8 lbl_80209230[];        /* .data: punteros a los nombres por defecto (Shift-JIS) */
extern gs32 lbl_80277090;        /* .sbss */
extern gs32 lbl_80277094;        /* .sbss: entradas por tabla */

void fn_800D3A1C(u8* dst, const void* sjis);
void load_high_scores(u8* rec, s32 mode);
void load_all_high_scores(void);

void load_all_high_scores(void) {
    lbl_80277094.v = 10;
    lbl_80277090.v = 0;
    load_high_scores(lbl_80224B58 + 0x268, 0);
    load_high_scores(lbl_80224B58 + 0x3F8, 1);
    load_high_scores(lbl_80224B58 + 0x588, 0);
    load_high_scores(lbl_80224B58 + 0x718, 0);
    load_high_scores(lbl_80224B58 + 0x8A8, 0);
    load_high_scores(lbl_80224B58 + 0xA38, 5);
    load_high_scores(lbl_80224B58 + 0xBC8, 6);
    load_high_scores(lbl_80224B58 + 0xD58, 7);
    load_high_scores(lbl_80224B58 + 0xEE8, 8);
    load_high_scores(lbl_80224B58 + 0x1078, 9);
    load_high_scores(lbl_80224B58 + 0x1208, 10);
}

/* Entrada de 0x28 B: +0x0 y +0x5 nombres de 5 B (0x54 de relleno), +0xC = 0, +0x10, +0x14, +0x18 y +0x1C palabras,
 * +0x20/+0x22/+0x24 medias palabras (sth de palabras de la tabla), +0x26 = 0. El puesto j es i salvo con i fuera de la
 * cuenta (n - 1; el asm compara con la cuenta que leyó la guarda del bucle, así que no pasa). Los nombres avanzan con i.
 * La cuenta lbl_80277094 se relee en cada vuelta. */
void load_high_scores(u8* rec, s32 mode) {
    u8* t = lbl_80200BF0;
    u8* nm = lbl_80209230;
    s32 i, n;

    for (i = 0; i < (n = lbl_80277094.v); i++) {
        s32 j = (i >= n) ? n - 1 : i;
        u32 o = (u32)j << 2;
        u32 v;

        HS_W(rec, 0xC) = 0;
        HS_W(rec, 0x10) = 0;
        if (mode == 10) {
            HS_W(rec, 0x14) = HS_W(t, 0x350 + o);
        } else {
            HS_W(rec, 0x14) = HS_W(t, 0x328 + o);
        }
        v = HS_W(t, 0x30 + o);
        HS_W(rec, 0x18) = v;
        if (mode == 5) {
            HS_W(rec, 0x1C) = HS_W(t, 0x80 + o);
        } else if (mode == 6) {
            HS_W(rec, 0x1C) = HS_W(t, 0x58 + o);
        } else if (mode == 8) {
            HS_W(rec, 0x1C) = HS_W(t, 0xA8 + o);
        } else {
            HS_W(rec, 0x1C) = v;
        }
        if (mode == 7) {
            u8* e = t + 0x170 + ((u32)j << 3);
            HS_H(rec, 0x20) = (u16)HS_W(e, 0x0);
            HS_H(rec, 0x22) = (u16)HS_W(e, 0x4);
        } else if (mode == 6) {
            u8* e = t + 0x120 + ((u32)j << 3);
            HS_H(rec, 0x20) = (u16)HS_W(e, 0x0);
            HS_H(rec, 0x22) = (u16)HS_W(e, 0x4);
        } else if (mode == 8) {
            u8* e = t + 0x1C0 + (u32)j * 0xC;
            HS_H(rec, 0x20) = (u16)HS_W(e, 0x0);
            HS_H(rec, 0x22) = (u16)HS_W(e, 0x4);
            HS_H(rec, 0x24) = (u16)HS_W(e, 0x8);
        } else if (mode == 9) {
            u8* e = t + 0x238 + (u32)j * 0xC;
            HS_H(rec, 0x20) = (u16)HS_W(e, 0x0);
            HS_H(rec, 0x22) = (u16)HS_W(e, 0x4);
            HS_H(rec, 0x24) = (u16)HS_W(e, 0x8);
        } else if (mode == 10) {
            u8* e = t + 0x2B0 + (u32)j * 0xC;
            HS_H(rec, 0x20) = (u16)HS_W(e, 0x0);
            HS_H(rec, 0x22) = (u16)HS_W(e, 0x4);
            HS_H(rec, 0x24) = (u16)HS_W(e, 0x8);
        } else if (mode == 0) {
            HS_H(rec, 0x20) = (u16)HS_W(t, 0xD0 + o);
        } else {
            HS_H(rec, 0x20) = (u16)HS_W(t, 0xF8 + o);
        }
        if (mode == 9) {
            HS_W(rec, 0x10) = HS_W(t, 0x3C8 + o);
        } else if (mode == 7) {
            HS_W(rec, 0x10) = HS_W(t, 0x3A0 + o);
        } else {
            HS_W(rec, 0x10) = HS_W(t, 0x378 + o);
        }
        HS_H(rec, 0x26) = 0;
        rec[0x0] = 0x54;
        rec[0x5] = 0x54;
        rec[0x1] = 0x54;
        rec[0x6] = 0x54;
        rec[0x2] = 0x54;
        rec[0x7] = 0x54;
        rec[0x3] = 0x54;
        rec[0x8] = 0x54;
        rec[0x4] = 0x54;
        rec[0x9] = 0x54;
        if (mode == 7) {
            fn_800D3A1C(rec, DP(void, HS_W(nm, 0x78 + ((u32)i << 2))));
            fn_800D3A1C(rec + 5, DP(void, HS_W(nm, 0xA0 + ((u32)i << 2))));
        } else if (mode == 6) {
            fn_800D3A1C(rec, DP(void, HS_W(nm, 0x28 + ((u32)i << 2))));
            fn_800D3A1C(rec + 5, DP(void, HS_W(nm, 0x50 + ((u32)i << 2))));
        } else if (mode == 8) {
            fn_800D3A1C(rec, DP(void, HS_W(nm, 0xC8 + ((u32)i << 2))));
        } else if (mode == 9) {
            fn_800D3A1C(rec, DP(void, HS_W(nm, 0xF0 + ((u32)i << 2))));
        } else if (mode == 10) {
            fn_800D3A1C(rec, DP(void, HS_W(nm, 0x118 + ((u32)i << 2))));
        } else {
            fn_800D3A1C(rec, DP(void, HS_W(nm, 0x0 + ((u32)i << 2))));
        }
        rec += 0x28;
    }
}
#undef HS_W
#undef HS_H
#endif
