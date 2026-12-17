/* RKO (16/10/26 14:34) — T5.67: game/code_800c5edc.c (0x800C5EDC-0x800C6228, G4NJDA; el hueco entre seq5.c y seq2.c: el grupo 0x3F de la VM SEQ, el bloqueo del hilo del menú con mando; sin parches de SCON4; decomp propio desde el asm de GNT4). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void TCGRead();
void fn_8009A044();
void fn_8009A350();
void fn_8009A4B8();
void fn_8009A528();
void fn_8009A5A4();
void fn_8009A5C0();
void fn_8009A5DC();
void fn_8009A5F8();
void fn_8009A614();
void fn_8009A62C();
void get_lpCTD();
extern u8 jumptable_8020FFB8[];
void seq_opcode_group_3F();

asm void seq_opcode_group_3F() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r24, 0x10(r1)
    mr r31, r5
    mr r30, r3
    mr r29, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x9
    bgt lbl_800C6210
    lis r3, jumptable_8020FFB8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020FFB8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    bl get_lpCTD
    mr r29, r3
    addi r3, r31, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r25, 0xc(r31)
    mr r24, r3
    addi r3, r31, 0x10
    bl TCGRead
    mr r0, r3
    addi r3, r31, 0x14
    mr r26, r0
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x18
    bl TCGRead
    mr r0, r3
    mr r3, r30
    mr r30, r0
    mr r4, r24
    mr r5, r25
    mr r7, r26
    mr r6, r30
    bl fn_8009A62C
    mulli r5, r28, 0xf4
    lwz r0, 0x8(r29)
    li r4, 0x0
    addi r31, r31, 0x1c
    add r3, r0, r5
    stw r27, 0xa0(r3)
    lwz r0, 0x8(r29)
    add r3, r0, r5
    stw r30, 0xec(r3)
    lwz r0, 0x8(r29)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
    lwz r0, 0x8(r29)
    add r3, r0, r5
    stw r4, 0x14(r3)
    b lbl_800C6210
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r5, r3
    mr r3, r30
    mr r4, r27
    bl fn_8009A614
    addi r31, r31, 0xc
    b lbl_800C6210
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r5, r3
    mr r3, r30
    mr r4, r27
    bl fn_8009A5F8
    addi r31, r31, 0xc
    b lbl_800C6210
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r5, r3
    mr r3, r30
    mr r4, r27
    bl fn_8009A5DC
    addi r31, r31, 0xc
    b lbl_800C6210
    bl get_lpCTD
    mr r27, r3
    addi r3, r31, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0x8
    bl TCGRead
    mulli r0, r28, 0xf4
    lwz r4, 0x8(r27)
    lwz r6, 0x14(r30)
    mr r5, r3
    mr r3, r30
    add r4, r4, r0
    lwz r6, 0x5c(r6)
    lwz r0, 0xa0(r4)
    add r4, r6, r0
    bl fn_8009A528
    stw r3, 0x54(r29)
    addi r31, r31, 0xc
    b lbl_800C6210
    bl get_lpCTD
    mr r29, r3
    addi r3, r31, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0x8
    bl TCGRead
    mulli r0, r28, 0xf4
    lwz r4, 0x8(r29)
    lwz r6, 0x14(r30)
    mr r5, r3
    mr r3, r30
    add r4, r4, r0
    lwz r6, 0x5c(r6)
    lwz r0, 0xa0(r4)
    add r4, r6, r0
    bl fn_8009A4B8
    addi r31, r31, 0xc
    b lbl_800C6210
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r5, r3
    mr r3, r30
    mr r4, r27
    bl fn_8009A5C0
    addi r31, r31, 0xc
    b lbl_800C6210
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r5, r3
    mr r3, r30
    mr r4, r27
    bl fn_8009A5A4
    addi r31, r31, 0xc
    b lbl_800C6210
    bl get_lpCTD
    mr r28, r3
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r25, 0xc(r31)
    mr r26, r3
    addi r3, r31, 0x10
    bl TCGRead
    mr r24, r3
    addi r3, r31, 0x14
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x18
    bl TCGRead
    mulli r11, r27, 0xf4
    lwz r0, 0x8(r28)
    mr r8, r3
    li r10, 0x0
    add r3, r0, r11
    mr r4, r27
    stw r29, 0xa0(r3)
    mr r3, r30
    mr r5, r26
    mr r6, r25
    lwz r0, 0x8(r28)
    mr r7, r24
    add r9, r0, r11
    stw r8, 0xec(r9)
    lwz r0, 0x8(r28)
    add r9, r0, r11
    lwz r0, 0x20(r9)
    ori r0, r0, 0x20
    stw r0, 0x20(r9)
    lwz r0, 0x8(r28)
    add r9, r0, r11
    stw r10, 0x14(r9)
    bl fn_8009A350
    addi r31, r31, 0x1c
    b lbl_800C6210
    addi r3, r31, 0x4
    bl TCGRead
    mr r4, r3
    mr r3, r30
    li r5, 0x0
    bl fn_8009A044
    stw r3, 0x4c(r29)
    addi r31, r31, 0x8
lbl_800C6210:
    mr r3, r31
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

#else
/* RKO (16/10/26 14:42) — T5.67: grupo 0x3F de la VM SEQ (0x800C5EDC, 0x34C B, tabla jumptable_8020FFB8 de 0x00-0x09),
 * escrito desde el asm: el «escritor» de textos de las celdas TCG (estado de 0x18 B en script + off: +0 caracteres
 * escritos, +4 contador de frames, +8 paso, +0xC y +0x10 parámetros, +0x14 0). Los callees son las hojas de
 * code_8009a044.c (fn_8009A0xx). Era el
 * bloqueo del hilo del menú con mando (3F/00 al entrar en el menú principal). */
#include "game/tcgseq.h"

#define RD(n) TCGRead((s32*)(pc + (n)))
/* celda i: dirección en u32, como el asm (mulli 0xF4 + add sobre cd->cells, que se relee en cada acceso) */
#define CELL(i) DP(TcgCell, (u32)cd->cells + (u32)(i) * 0xF4)
/* base del script (r[0x17] del hilo 0 = _SEQ_T.script) + desplazamiento, en u32 y sin comprobar la ventana: el asm
 * solo pasa la dirección y el callee no la lee si off es 0 */
#define SCRIPT_AT(off) GP_RAW(void, (u32)DP(SREG_T, seq->reg)->r[0x17] + (u32)(off))

/* code_8009a044.c (firmas desde el asm): el primer argumento es el _SEQ_T y los desplazamientos (off) son posiciones en el
 * script del estado de 0x18 B; un off 0 no hace nada.
 * RKO (16/10/26 17:08) — T5.67 (rev-menu): rev-texto ya las portó con estas firmas; el _SEQ_T (struct big-endian) se pasa
 * con cast explícito a void* (regla de f5_workflow: sin él, -Wscalar-storage-order avisa en cada llamada). */
s32 fn_8009A044(void* seq, s32 off, s32 z);                       /* nº de caracteres del texto en off (r3) */
void fn_8009A350(void* seq, s32 i, s32 a, s32 b, s32 c, s32 off);  /* estado nuevo con el paso del texto de la celda i */
void fn_8009A4B8(void* seq, void* text, s32 off);                 /* +0 = caracteres de text, +4 = +8 */
s32 fn_8009A528(void* seq, void* text, s32 off);                  /* ¿texto escrito entero? (1 con text/off 0) */
void fn_8009A5A4(void* seq, s32 v, s32 off);                      /* [off + 0x10] = v */
void fn_8009A5C0(void* seq, s32 v, s32 off);                      /* [off + 0xC] = v */
void fn_8009A5DC(void* seq, s32 v, s32 off);                      /* [off + 8] = v */
void fn_8009A5F8(void* seq, s32 v, s32 off);                      /* [off + 4] = v */
void fn_8009A614(void* seq, s32 v, s32 off);                      /* [off] = v */
void fn_8009A62C(void* seq, s32 a, s32 b, s32 off, s32 c);        /* estado nuevo: 0, 0, a, b, c, 0 */

seqw* seq_opcode_group_3F(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    _TCGCELLDATA* cd;
    s32 i, a, b, c, d, e;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C5F20: celda i con texto en d y estado del escritor en e: fn_8009A62C(a, w3, e, c), y la celda
                * pasa a «texto» (+0x20 |= 0x20, +0x14 = 0) */
        cd = get_lpCTD();
        i = RD(1);
        a = RD(2);
        b = (s32)SEQ_W(pc + 3);
        c = RD(4);
        d = RD(5);
        e = RD(6);
        fn_8009A62C((void*)seq, a, b, e, c);
        pc += 7;
        CELL(i)->unkA0 = d;
        CELL(i)->unkEC = e;
        CELL(i)->unk20 |= 0x20;
        CELL(i)->unk14 = 0;
        break;
    case 0x01: /* 0x800C5FD0 */
        a = RD(1);
        b = RD(2);
        fn_8009A614((void*)seq, a, b);
        pc += 3;
        break;
    case 0x02: /* 0x800C5FFC */
        a = RD(1);
        b = RD(2);
        fn_8009A5F8((void*)seq, a, b);
        pc += 3;
        break;
    case 0x03: /* 0x800C6028 */
        a = RD(1);
        b = RD(2);
        fn_8009A5DC((void*)seq, a, b);
        pc += 3;
        break;
    case 0x04: /* 0x800C6054: r21 = ¿texto de la celda i escrito entero? */
        cd = get_lpCTD();
        i = RD(1);
        b = RD(2);
        r->r[0x15] = fn_8009A528((void*)seq, SCRIPT_AT(CELL(i)->unkA0), b);
        pc += 3;
        break;
    case 0x05: /* 0x800C60A4: reinicia el estado con el texto de la celda i */
        cd = get_lpCTD();
        i = RD(1);
        b = RD(2);
        fn_8009A4B8((void*)seq, SCRIPT_AT(CELL(i)->unkA0), b);
        pc += 3;
        break;
    case 0x06: /* 0x800C60F0 */
        a = RD(1);
        b = RD(2);
        fn_8009A5C0((void*)seq, a, b);
        pc += 3;
        break;
    case 0x07: /* 0x800C611C */
        a = RD(1);
        b = RD(2);
        fn_8009A5A4((void*)seq, a, b);
        pc += 3;
        break;
    case 0x08: /* 0x800C6148: como 0x00, pero el estado lo crea fn_8009A350 (paso = b / caracteres del texto) */
        cd = get_lpCTD();
        i = RD(1);
        a = RD(2);
        b = (s32)SEQ_W(pc + 3);
        c = RD(4);
        d = RD(5);
        e = RD(6);
        CELL(i)->unkA0 = d;
        CELL(i)->unkEC = e;
        CELL(i)->unk20 |= 0x20;
        CELL(i)->unk14 = 0;
        fn_8009A350((void*)seq, i, a, b, c, e);
        pc += 7;
        break;
    case 0x09: /* 0x800C61F0: r19 = caracteres del texto en w1 */
        a = RD(1);
        r->r[0x13] = fn_8009A044((void*)seq, a, 0);
        pc += 2;
        break;
    default: /* > 0x09 (0x800C6210): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef RD
#undef CELL
#undef SCRIPT_AT
#endif
