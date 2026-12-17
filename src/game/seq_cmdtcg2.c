/* RKO (27/09/26 10:45) — T5.19: game/seq_cmdtcg2.c = 2.º trozo de seq_cmdtcg.c (0x800960B4-0x800967A8, G4NJDA):
 * grupo de opcodes 0x36 (celdas TCG y texturas del script, peticiones de otros scripts) y TCGRead/TCGRead2 (ids de
 * textura del script en los operandos). Es el primer grupo que ejecuta kuro/loading. Los grupos 0x37-0x3E, entre
 * TCGSEQ_Task y este trozo, siguen sin portar. C++ en el DOL (el grupo tiene nombre C en el mapa). */
#include "game/tcgseq.h"
#include "game/slib.h"
#include "game/sdk.h"

EXTERN_C_BEGIN
extern const gf32 lbl_802793A4;  /* 0.0f (literal de .sdata2 de la TU) */
void* fn_800710B0(seqw* name, int flags);       /* carga un fichero por nombre (0x800: …) */
void load_texture(void* data, u16 id);
void* get_texture_by_id(u16 id);
void fn_800704A4(void* tex, int x);
void set_loaded_texture_bytes(void* data, u16 id);
void fn_800D6670(int layout, int x);

/* salta una cadena en línea (terminada en 0 y rellenada a 4 bytes) */
#define SEQ_SKIP_STRING(pc)                                                                          \
    for (;;) {                                                                                       \
        u32 w_ = SEQ_W(pc);                                                                          \
        if (!(w_ & 0xFF000000) || !(w_ & 0x00FF0000) || !(w_ & 0x0000FF00) || !(w_ & 0x000000FF)) { \
            break;                                                                                   \
        }                                                                                            \
        pc++;                                                                                        \
    }                                                                                                \
    pc++

#define CD() GVP(_TCGCELLDATA, lbl_80277198)
#define CELL(i) DP(TcgCell, CD()->cells)[i]

#if defined(__MWERKS__)
extern u8 jumptable_8020D168[];  /* tabla de salto del switch (sigue en el .data del DOL) */
/* NONMATCHING en C (T5.19): 7 palabras en el caso 3 (MWCC reutiliza la dirección del heap entre las dos
 * liberaciones; el original la recalcula). El DOL usa el asm original; el port, el C. */
asm seqw* seq_opcode_group_36(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r24, 0x20(r1)
    mr r31, r5
    mr r24, r3
    mr r30, r4
    lwz r6, 0x0(r5)
    extrwi r0, r6, 8, 8
    cmplwi r0, 0xe
    bgt lbl_80096730
    lis r5, jumptable_8020D168@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020D168@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    lwz r4, lbl_80277198(r13)
    clrlwi r0, r6, 16
    lis r3, lbl_80222BA8@ha
    stw r0, 0x4(r4)
    addi r3, r3, lbl_80222BA8@l
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x4(r4)
    slwi r4, r0, 2
    bl F_LoadMalloc
    lwz r5, lbl_80277198(r13)
    li r4, 0x0
    stw r3, 0x0(r5)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x4(r3)
    lwz r3, 0x0(r3)
    slwi r5, r0, 2
    bl memset
    addi r31, r31, 0x4
    b lbl_80096730
    lwz r4, lbl_80277198(r13)
    clrlwi r0, r6, 16
    lis r3, lbl_80222BA8@ha
    stw r0, 0xc(r4)
    addi r3, r3, lbl_80222BA8@l
    lwz r4, lbl_80277198(r13)
    lwz r0, 0xc(r4)
    mulli r4, r0, 0xf4
    bl F_LoadMalloc
    lwz r5, lbl_80277198(r13)
    lis r4, lbl_80222BA8@ha
    addi r0, r4, lbl_80222BA8@l
    stw r3, 0x8(r5)
    mr r3, r0
    lwz r4, lbl_80277198(r13)
    lwz r0, 0xc(r4)
    mulli r4, r0, 0x68
    bl F_LoadMalloc
    lwz r6, lbl_80277198(r13)
    li r5, 0x0
    lfs f0, lbl_802793A4(r2)
    li r4, 0x0
    stw r3, 0x14(r6)
    b lbl_80096290
lbl_800961A4:
    lwz r7, 0x8(r3)
    li r3, 0x0
    addi r6, r4, 0x4
    li r0, -0x1
    stwx r3, r7, r4
    addi r29, r4, 0x8
    addi r28, r4, 0xc
    addi r27, r4, 0x10
    lwz r7, lbl_80277198(r13)
    addi r26, r4, 0x14
    addi r25, r4, 0x18
    addi r24, r4, 0x1c
    lwz r7, 0x8(r7)
    addi r12, r4, 0x20
    addi r11, r4, 0xc0
    addi r9, r4, 0x64
    stwx r0, r7, r6
    addi r8, r4, 0x98
    li r10, 0x64
    addi r7, r4, 0x9c
    lwz r30, lbl_80277198(r13)
    addi r6, r4, 0xa4
    addi r4, r4, 0xf4
    addi r5, r5, 0x1
    lwz r30, 0x8(r30)
    stwx r3, r30, r29
    lwz r29, lbl_80277198(r13)
    lwz r29, 0x8(r29)
    stwx r3, r29, r28
    lwz r28, lbl_80277198(r13)
    lwz r28, 0x8(r28)
    stwx r3, r28, r27
    lwz r27, lbl_80277198(r13)
    lwz r27, 0x8(r27)
    stwx r3, r27, r26
    lwz r26, lbl_80277198(r13)
    lwz r26, 0x8(r26)
    stwx r0, r26, r25
    lwz r25, lbl_80277198(r13)
    lwz r25, 0x8(r25)
    stwx r3, r25, r24
    lwz r24, lbl_80277198(r13)
    lwz r24, 0x8(r24)
    stwx r3, r24, r12
    lwz r12, lbl_80277198(r13)
    lwz r12, 0x8(r12)
    stwx r0, r12, r11
    lwz r11, lbl_80277198(r13)
    lwz r11, 0x8(r11)
    stfsx f0, r11, r9
    lwz r9, lbl_80277198(r13)
    lwz r9, 0x8(r9)
    stwx r10, r9, r8
    lwz r8, lbl_80277198(r13)
    lwz r8, 0x8(r8)
    stwx r10, r8, r7
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r3, r7, r6
lbl_80096290:
    lwz r3, lbl_80277198(r13)
    lwz r0, 0xc(r3)
    cmplw r5, r0
    blt lbl_800961A4
    addi r31, r31, 0x4
    b lbl_80096730
    lwz r4, lbl_80277198(r13)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x0(r4)
    bl SLIB_M_Free
    lwz r3, lbl_80277198(r13)
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x0(r3)
    lwz r3, lbl_80277198(r13)
    stw r0, 0x4(r3)
    b lbl_80096730
    lwz r4, lbl_80277198(r13)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x8(r4)
    bl SLIB_M_Free
    lwz r4, lbl_80277198(r13)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x14(r4)
    bl SLIB_M_Free
    lwz r3, lbl_80277198(r13)
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x8(r3)
    lwz r3, lbl_80277198(r13)
    stw r0, 0x14(r3)
    lwz r3, lbl_80277198(r13)
    stw r0, 0xc(r3)
    b lbl_80096730
    li r5, 0x0
    lfs f0, lbl_802793A4(r2)
    mr r4, r5
    b lbl_80096420
lbl_80096334:
    lwz r7, 0x8(r3)
    li r3, 0x0
    addi r6, r4, 0x4
    li r0, -0x1
    stwx r3, r7, r4
    addi r25, r4, 0x8
    addi r26, r4, 0xc
    addi r27, r4, 0x10
    lwz r7, lbl_80277198(r13)
    addi r28, r4, 0x14
    addi r29, r4, 0x18
    addi r30, r4, 0x1c
    lwz r7, 0x8(r7)
    addi r12, r4, 0x20
    addi r11, r4, 0xc0
    addi r9, r4, 0x64
    stwx r0, r7, r6
    addi r8, r4, 0x98
    li r10, 0x64
    addi r7, r4, 0x9c
    lwz r24, lbl_80277198(r13)
    addi r6, r4, 0xa4
    addi r4, r4, 0xf4
    addi r5, r5, 0x1
    lwz r24, 0x8(r24)
    stwx r3, r24, r25
    lwz r25, lbl_80277198(r13)
    lwz r25, 0x8(r25)
    stwx r3, r25, r26
    lwz r26, lbl_80277198(r13)
    lwz r26, 0x8(r26)
    stwx r3, r26, r27
    lwz r27, lbl_80277198(r13)
    lwz r27, 0x8(r27)
    stwx r3, r27, r28
    lwz r28, lbl_80277198(r13)
    lwz r28, 0x8(r28)
    stwx r0, r28, r29
    lwz r29, lbl_80277198(r13)
    lwz r29, 0x8(r29)
    stwx r3, r29, r30
    lwz r30, lbl_80277198(r13)
    lwz r30, 0x8(r30)
    stwx r3, r30, r12
    lwz r12, lbl_80277198(r13)
    lwz r12, 0x8(r12)
    stwx r0, r12, r11
    lwz r11, lbl_80277198(r13)
    lwz r11, 0x8(r11)
    stfsx f0, r11, r9
    lwz r9, lbl_80277198(r13)
    lwz r9, 0x8(r9)
    stwx r10, r9, r8
    lwz r8, lbl_80277198(r13)
    lwz r8, 0x8(r8)
    stwx r10, r8, r7
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r3, r7, r6
lbl_80096420:
    lwz r3, lbl_80277198(r13)
    lwz r0, 0xc(r3)
    cmplw r5, r0
    blt lbl_80096334
    addi r31, r31, 0x4
    b lbl_80096730
    lwz r24, 0x4(r31)
    addi r31, r31, 0x8
    mr r3, r31
    li r4, 0x800
    bl fn_800710B0
    clrlwi r4, r24, 16
    bl load_texture
lbl_80096454:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_80096480
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_80096480
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_80096480
    clrlwi. r0, r3, 24
    beq lbl_80096480
    addi r31, r31, 0x4
    b lbl_80096454
lbl_80096480:
    addi r31, r31, 0x4
    b lbl_80096730
    lwz r24, 0x4(r31)
    clrlwi r3, r24, 16
    bl get_texture_by_id
    cmplwi r3, 0x0
    beq lbl_800964A4
    li r4, 0x8
    bl fn_800704A4
lbl_800964A4:
    clrlwi r4, r24, 16
    li r3, 0x0
    bl set_loaded_texture_bytes
    addi r31, r31, 0x8
    b lbl_80096730
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    addi r31, r3, 0x4
    lwz r5, 0x0(r3)
    mr r3, r31
    lwz r0, 0x0(r4)
    li r4, 0x800
    add r24, r5, r0
    bl fn_800710B0
    clrlwi r4, r24, 16
    bl load_texture
lbl_800964EC:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_80096518
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_80096518
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_80096518
    clrlwi. r0, r3, 24
    beq lbl_80096518
    addi r31, r31, 0x4
    b lbl_800964EC
lbl_80096518:
    addi r31, r31, 0x4
    b lbl_80096730
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r3, 0x0(r3)
    lwz r0, 0x0(r4)
    add r24, r3, r0
    clrlwi r3, r24, 16
    bl get_texture_by_id
    cmplwi r3, 0x0
    beq lbl_80096558
    li r4, 0x8
    bl fn_800704A4
lbl_80096558:
    clrlwi r4, r24, 16
    li r3, 0x0
    bl set_loaded_texture_bytes
    addi r31, r30, 0x4
    b lbl_80096730
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r5, 0x10(r1)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_80099350
    stw r3, 0x4c(r30)
    li r4, 0x0
    stw r3, 0x54(r30)
    li r3, 0x0
    bl fn_800D6670
lbl_800965A8:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800965D4
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800965D4
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800965D4
    clrlwi. r0, r3, 24
    beq lbl_800965D4
    addi r31, r31, 0x4
    b lbl_800965A8
lbl_800965D4:
    addi r31, r31, 0x4
    b lbl_80096730
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r5, 0x10(r1)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl seq_init
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_8009660C:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_80096638
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_80096638
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_80096638
    clrlwi. r0, r3, 24
    beq lbl_80096638
    addi r31, r31, 0x4
    b lbl_8009660C
lbl_80096638:
    addi r31, r31, 0x4
    b lbl_80096730
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r31, r3
    lwz r6, 0x10(r1)
    lwz r3, 0x24(r24)
    lwz r4, 0x0(r31)
    lwz r5, 0x0(r5)
    lwz r6, 0x0(r6)
    bl fn_800993C0
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_80096730
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r31, r3
    lwz r6, 0x10(r1)
    lwz r3, 0x24(r24)
    lwz r4, 0x0(r31)
    lwz r5, 0x0(r5)
    lwz r6, 0x0(r6)
    bl seq_init_from_seq
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_80096730
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1
    lwz r5, 0x14(r1)
    mr r31, r3
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x0(r5)
    stw r0, 0x10(r4)
    b lbl_80096730
    lwz r24, 0x4(r31)
    addi r31, r31, 0x8
    mr r3, r31
    li r4, 0x0
    bl fn_800710B0
    clrlwi r4, r24, 16
    bl load_texture
lbl_80096700:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_8009672C
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_8009672C
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_8009672C
    clrlwi. r0, r3, 24
    beq lbl_8009672C
    addi r31, r31, 0x4
    b lbl_80096700
lbl_8009672C:
    addi r31, r31, 0x4
lbl_80096730:
    mr r3, r31
    lmw r24, 0x20(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
#else
seqw* seq_opcode_group_36(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    seqw* a7;
    seqw* a8;
    u32 id;
    u32 i;
    _TCGSEQ_TASK* t;
    void* tex;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* texturas: reservar n */
        CD()->ntex = SEQ_W(pc) & 0xFFFF;
        DP_SET(CD()->tex, (u32*)F_LoadMalloc(lbl_80222BA8, CD()->ntex * sizeof(u32)));
        memset(DP(void, CD()->tex), 0, CD()->ntex * sizeof(u32));
        pc++;
        break;
    case 0x01: /* celdas: reservar n e inicializar */
        CD()->ncell = SEQ_W(pc) & 0xFFFF;
        DP_SET(CD()->cells, (TcgCell*)F_LoadMalloc(lbl_80222BA8, CD()->ncell * sizeof(TcgCell)));
        DP_SET(CD()->extra, F_LoadMalloc(lbl_80222BA8, CD()->ncell * 0x68));
        for (i = 0; i < CD()->ncell; i++) {
            CELL(i).unk0 = 0;
            CELL(i).unk4 = -1;
            CELL(i).unk8 = 0;
            CELL(i).unkC = 0;
            CELL(i).unk10 = 0;
            CELL(i).unk14 = 0;
            CELL(i).unk18 = -1;
            CELL(i).unk1C = 0;
            CELL(i).unk20 = 0;
            CELL(i).unkC0 = -1;
            CELL(i).unk64 = lbl_802793A4.v;
            CELL(i).unk98 = 100;
            CELL(i).unk9C = 100;
            CELL(i).unkA4 = 0;
        }
        pc++;
        break;
    case 0x02: /* texturas: liberar */
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, CD()->tex));
        pc++;
        CD()->tex = 0;
        CD()->ntex = 0;
        break;
    case 0x03: /* celdas: liberar */
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, CD()->cells));
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, CD()->extra));
        pc++;
        CD()->cells = 0;
        CD()->extra = 0;
        CD()->ncell = 0;
        break;
    case 0x04: /* celdas: reinicializar */
        for (i = 0; i < CD()->ncell; i++) {
            CELL(i).unk0 = 0;
            CELL(i).unk4 = -1;
            CELL(i).unk8 = 0;
            CELL(i).unkC = 0;
            CELL(i).unk10 = 0;
            CELL(i).unk14 = 0;
            CELL(i).unk18 = -1;
            CELL(i).unk1C = 0;
            CELL(i).unk20 = 0;
            CELL(i).unkC0 = -1;
            CELL(i).unk64 = lbl_802793A4.v;
            CELL(i).unk98 = 100;
            CELL(i).unk9C = 100;
            CELL(i).unkA4 = 0;
        }
        pc++;
        break;
    case 0x05: /* load_txg: id inmediato + nombre */
        id = SEQ_W(pc + 1);
        pc += 2;
        tex = fn_800710B0(pc, 0x800);
        load_texture(tex, id);
        SEQ_SKIP_STRING(pc);
        break;
    case 0x06: /* delete_txg: id inmediato */
        id = SEQ_W(pc + 1);
        tex = get_texture_by_id(id);
        if (tex != NULL) {
            fn_800704A4(tex, 8);
        }
        set_loaded_texture_bytes(NULL, id);
        pc += 2;
        break;
    case 0x07: /* load_txg con id = operando + inmediato */
        pc = SEQ_RegCMD1(seq, r, &a7, pc);
        id = SEQ_W(pc) + SEQ_W(a7);
        pc++;
        tex = fn_800710B0(pc, 0x800);
        load_texture(tex, id);
        SEQ_SKIP_STRING(pc);
        break;
    case 0x08: /* delete_txg con id = operando + inmediato */
        pc = SEQ_RegCMD1(seq, r, &a8, pc);
        id = SEQ_W(pc) + SEQ_W(a8);
        tex = get_texture_by_id(id);
        if (tex != NULL) {
            fn_800704A4(tex, 8);
        }
        set_loaded_texture_bytes(NULL, id);
        pc++;
        break;
    case 0x09: /* script por nombre, al principio de la cola, + tarea de escena */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        t = fn_80099350((char*)pc, SEQ_W(a), SEQ_W(b));
        r->r[0x13] = GADDR(t);
        r->r[0x15] = GADDR(t);
        fn_800D6670(0, 0);
        SEQ_SKIP_STRING(pc);
        break;
    case 0x0A: /* seq_init: script por nombre, al final de la cola */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        t = seq_init((char*)pc, SEQ_W(a), SEQ_W(b));
        r->r[0x13] = GADDR(t);
        r->r[0x15] = GADDR(t);
        SEQ_SKIP_STRING(pc);
        break;
    case 0x0B: /* subscript del mismo fichero (desplazamiento inmediato), al principio */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        t = fn_800993C0(DP(void, seq->script), SEQ_W(pc), SEQ_W(a), SEQ_W(b));
        r->r[0x13] = GADDR(t);
        pc++;
        r->r[0x15] = GADDR(t);
        break;
    case 0x0C: /* subscript del mismo fichero, al final */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        t = seq_init_from_seq(DP(void, seq->script), SEQ_W(pc), SEQ_W(a), SEQ_W(b));
        r->r[0x13] = GADDR(t);
        pc++;
        r->r[0x15] = GADDR(t);
        break;
    case 0x0D:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        CD()->unk10 = SEQ_W(a);
        break;
    case 0x0E: /* load_txg sin flag 0x800 */
        id = SEQ_W(pc + 1);
        pc += 2;
        tex = fn_800710B0(pc, 0);
        load_texture(tex, id);
        SEQ_SKIP_STRING(pc);
        break;
    }
    return pc;
}
#endif

/* id de textura del script (0x7FFFFF00 + n) → índice n; otros valores tal cual */
s32 TCGRead2(s32* p) {
    s32 v = ((gs32*)p)->v;

    if (CD() != NULL && v >= 0x7FFFFF00) {
        return v - 0x7FFFFF00;
    }
    return v;
}

/* id de textura del script → su entrada en la tabla; otros valores tal cual */
s32 TCGRead(s32* p) {
    s32 v = ((gs32*)p)->v;
    _TCGCELLDATA* cd = CD();

    if (cd != NULL && v >= 0x7FFFFF00) {
#if defined(GMEM_TARGET_PC)
        return ((gs32*)DP(u32, cd->tex))[v - 0x7FFFFF00].v;
#else
        s32* tex = (s32*)cd->tex;
        return (tex + v)[0x100];  /* así el original: en 32 bits (v + 0x100) * 4 = (v - 0x7FFFFF00) * 4 */
#endif
    }
    return v;
}
EXTERN_C_END
