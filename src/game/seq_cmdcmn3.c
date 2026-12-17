/* RKO (27/09/26 09:45) — T5.21: game/seq_cmdcmn3.c = 3.er trozo de seq_cmdcmn.c (0x800A2A8C-0x800A32C0, G4NJDA): grupo
 * de opcodes 0x09 = SEQ_CmdP, punteros de la VM: mov/suma/resta/cmp, dirección de un operando, conversión
 * desplazamiento ↔ puntero del script, push/pop de direcciones, tabla de palabras del script, y saltos/llamadas y
 * arranque de hilo con el destino en un operando (el gemelo de SEQ_CmdSEQ2, que lo lleva en línea). C++ en el DOL. */
#include "game/seq.h"

#define SEQ_ACC 0x15

#ifndef __cplusplus
#define SEQ_CmdP SEQ_CmdP__FP6_SEQ_TP6SREG_TPUi
#endif

EXTERN_C_BEGIN
extern const u8 lbl_802796C8[8];   /* formato de depuración (.sdata2) */
int sprintf(char* s, const char* fmt, ...);
EXTERN_C_END

#define A SEQ_W(a)
#define B SEQ_W(b)
#define SCRIPT() DP(SREG_T, seq->reg)->r[SG_SEQ + 8]
#define G() DP(SREG_T, seq->reg)
#define THREAD_SP(n) (seq->stack + seq->nstack * (seq->nthreads - (n)) * 4)
#define JUMP_A() pc = DP(seqw, SCRIPT() + A)
#define BR(cond)            \
    if (cond) {             \
        JUMP_A();           \
    } else {                \
        pc += 1;            \
    }                       \
    break
#define CALL(cond)                                   \
    if (cond) {                                      \
        r->r[ST_SP] -= 4;                            \
        SEQ_W(DP(seqw, r->r[ST_SP])) = GADDR(pc);    \
        JUMP_A();                                    \
    }                                                \
    break

#if defined(__MWERKS__)
extern u8 jumptable_8020DDC4[];  /* tabla de salto del switch (sigue en el .data del DOL) */
/* NONMATCHING en C (T5.21): solo el arranque de hilo (0x26), el mismo patrón que SEQ_CmdSEQ2 02/03 (el original
 * direcciona el pc del hilo como base + n·0x60 + 0x58; probados campos con nombre y aritmética de bytes). El resto
 * de casos casa. El DOL usa el asm original; el port, el C. */
asm seqw* SEQ_CmdP(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stw r31, 0x11c(r1)
    mr r31, r4
    stw r30, 0x118(r1)
    mr r30, r5
    stw r29, 0x114(r1)
    mr r29, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x26
    bgt lbl_800A32A0
    lis r5, jumptable_8020DDC4@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020DDC4@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    addi r3, r1, 0x10
    lwz r5, 0x0(r4)
    la r4, lbl_802796C8(r2)
    crclr 6
    bl sprintf
    mr r3, r29
    addi r4, r1, 0x10
    bl SEQ_Print
    b lbl_800A32A0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r30, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0x5c(r31)
    mr r30, r3
    addi r0, r4, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    subi r0, r3, 0x4
    stw r0, 0x0(r4)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A32A0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    add r0, r3, r0
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A32A0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x8(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    subf r0, r3, r0
    stw r0, 0x0(r4)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A32A0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x8(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    subf r0, r3, r0
    stw r0, 0x54(r31)
    b lbl_800A32A0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r0, 0x8(r1)
    mr r30, r3
    lwz r4, 0xc(r1)
    stw r0, 0x0(r4)
    b lbl_800A32A0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x14(r29)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x5c(r5)
    lwz r0, 0x0(r4)
    lwz r3, 0xc(r1)
    add r0, r5, r0
    stw r0, 0x0(r3)
    b lbl_800A32A0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x14(r29)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x5c(r5)
    lwz r0, 0x0(r4)
    lwz r3, 0xc(r1)
    subf r0, r5, r0
    stw r0, 0x0(r3)
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0x5c(r31)
    mr r30, r3
    lwz r5, 0xc(r1)
    subi r0, r4, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r5, 0x0(r3)
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0x5c(r31)
    mr r30, r3
    lwz r5, 0x0(r4)
    addi r0, r4, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0xc(r1)
    stw r5, 0x0(r3)
    b lbl_800A32A0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    addi r30, r3, 0x4
    lwz r5, 0x14(r29)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r3)
    slwi r0, r0, 2
    lwz r4, 0x5c(r5)
    add r0, r3, r0
    lwz r3, 0xc(r1)
    lwzx r0, r4, r0
    stw r0, 0x0(r3)
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bne lbl_800A2DC0
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
lbl_800A2DC0:
    addi r30, r3, 0x4
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    beq lbl_800A2DF8
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
lbl_800A2DF8:
    addi r30, r3, 0x4
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    ble lbl_800A2E30
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
lbl_800A2E30:
    addi r30, r3, 0x4
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    blt lbl_800A2E68
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
lbl_800A2E68:
    addi r30, r3, 0x4
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bge lbl_800A2EA0
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
lbl_800A2EA0:
    addi r30, r3, 0x4
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bgt lbl_800A2ED8
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
lbl_800A2ED8:
    addi r30, r3, 0x4
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bge lbl_800A2F10
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
lbl_800A2F10:
    addi r30, r3, 0x4
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    blt lbl_800A2F48
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
lbl_800A2F48:
    addi r30, r3, 0x4
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0x5c(r31)
    subi r0, r4, 0x4
    stw r0, 0x5c(r31)
    lwz r4, 0x5c(r31)
    stw r3, 0x0(r4)
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    mr r30, r3
    cmpwi r0, 0x0
    bne lbl_800A32A0
    lwz r3, 0x5c(r31)
    subi r0, r3, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r30, 0x0(r3)
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    mr r30, r3
    cmpwi r0, 0x0
    beq lbl_800A32A0
    lwz r3, 0x5c(r31)
    subi r0, r3, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r30, 0x0(r3)
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    mr r30, r3
    cmpwi r0, 0x0
    ble lbl_800A32A0
    lwz r3, 0x5c(r31)
    subi r0, r3, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r30, 0x0(r3)
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    mr r30, r3
    cmpwi r0, 0x0
    blt lbl_800A32A0
    lwz r3, 0x5c(r31)
    subi r0, r3, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r30, 0x0(r3)
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    mr r30, r3
    cmpwi r0, 0x0
    bge lbl_800A32A0
    lwz r3, 0x5c(r31)
    subi r0, r3, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r30, 0x0(r3)
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    mr r30, r3
    cmpwi r0, 0x0
    bgt lbl_800A32A0
    lwz r3, 0x5c(r31)
    subi r0, r3, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r30, 0x0(r3)
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    mr r30, r3
    cmpwi r0, 0x0
    bge lbl_800A32A0
    lwz r3, 0x5c(r31)
    subi r0, r3, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r30, 0x0(r3)
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r0, 0x54(r31)
    mr r30, r3
    cmpwi r0, 0x0
    blt lbl_800A32A0
    lwz r3, 0x5c(r31)
    subi r0, r3, 0x4
    stw r0, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r30, 0x0(r3)
    lwz r4, 0x14(r29)
    lwz r3, 0xc(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r30, r4, r0
    b lbl_800A32A0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r3, 0x8(r1)
    li r4, 0x0
    lwz r0, 0x0(r5)
    lwz r6, 0x14(r29)
    mulli r7, r0, 0x60
    lwz r3, 0x0(r3)
    lwz r5, 0x5c(r6)
    add r5, r5, r3
    add r3, r6, r7
    stw r5, 0x58(r3)
    lwz r3, 0x14(r29)
    stwx r4, r3, r7
    lwz r5, 0x14(r29)
    lwz r4, 0x4(r5)
    srawi. r3, r4, 16
    bge lbl_800A3260
    cmpwi r3, -0x4
    bge lbl_800A322C
    b lbl_800A3260
lbl_800A322C:
    clrlwi r3, r4, 16
    cmpw r3, r0
    beq lbl_800A32A0
    lwz r4, 0x8(r29)
    add r3, r5, r7
    lwz r5, 0x10(r29)
    subf r0, r0, r4
    lwz r4, 0x1c(r29)
    mullw r0, r5, r0
    slwi r0, r0, 2
    add r0, r4, r0
    stw r0, 0x5c(r3)
    b lbl_800A32A0
lbl_800A3260:
    lwz r4, 0x8(r29)
    add r3, r5, r7
    lwz r5, 0x10(r29)
    subf r4, r0, r4
    lwz r6, 0x1c(r29)
    mullw r4, r5, r4
    slwi r4, r4, 2
    add r4, r6, r4
    stw r4, 0x5c(r3)
    lwz r4, 0x14(r29)
    lwz r3, 0x4(r4)
    clrlwi r3, r3, 16
    cmpw r3, r0
    bne lbl_800A32A0
    add r3, r4, r7
    lwz r30, 0x58(r3)
lbl_800A32A0:
    lwz r0, 0x124(r1)
    mr r3, r30
    lwz r31, 0x11c(r1)
    lwz r30, 0x118(r1)
    lwz r29, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}
#else
/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);
seqw* SEQ_CmdP(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    s32 n;
    s32 t;
    s32 tid;
    char buf[0x100];

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        msl_sprintf(buf, (const char*)lbl_802796C8, A);
        SEQ_Print(seq, buf);
        break;
    case 0x01: /* a = b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x02: /* descartar de la pila */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[ST_SP] += 4;
        r->r[SEQ_ACC] = A;
        break;
    case 0x03:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        A = A - 4;
        r->r[SEQ_ACC] = A;
        break;
    case 0x04:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = A + B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x05:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A -= B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x06:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        r->r[SEQ_ACC] = A - B;
        break;
    case 0x07: /* a = &b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = GADDR(b);
        break;
    case 0x08: /* a = script + b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = SCRIPT() + B;
        break;
    case 0x09: /* a = b - script */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = B - SCRIPT();
        break;
    case 0x0A: /* push &a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        n = GADDR(a);
        r->r[ST_SP] -= 4;
        SEQ_W(DP(seqw, r->r[ST_SP])) = n;
        break;
    case 0x0B: /* pop → a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        n = SEQ_W(DP(seqw, r->r[ST_SP]));
        r->r[ST_SP] += 4;
        A = n;
        break;
    case 0x0C: /* a = palabra b de la tabla en script + desplazamiento en línea */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        pc++;
        A = ((gu32*)DP(seqw, SCRIPT() + SEQ_W(pc - 1)))[B].v;
        break;
    case 0x14: /* saltar a script + a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        JUMP_A();
        break;
    case 0x15:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        BR(r->r[SEQ_ACC] == 0);
    case 0x16:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        BR(r->r[SEQ_ACC] != 0);
    case 0x17:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        BR(r->r[SEQ_ACC] > 0);
    case 0x18:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        BR(r->r[SEQ_ACC] >= 0);
    case 0x19:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        BR(r->r[SEQ_ACC] < 0);
    case 0x1A:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        BR(r->r[SEQ_ACC] <= 0);
    case 0x1B:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        BR(r->r[SEQ_ACC] < 0);
    case 0x1C:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        BR(r->r[SEQ_ACC] >= 0);
    case 0x1D: /* llamar a script + a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[ST_SP] -= 4;
        SEQ_W(DP(seqw, r->r[ST_SP])) = GADDR(pc);
        JUMP_A();
        break;
    case 0x1E:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        CALL(r->r[SEQ_ACC] == 0);
    case 0x1F:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        CALL(r->r[SEQ_ACC] != 0);
    case 0x20:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        CALL(r->r[SEQ_ACC] > 0);
    case 0x21:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        CALL(r->r[SEQ_ACC] >= 0);
    case 0x22:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        CALL(r->r[SEQ_ACC] < 0);
    case 0x23:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        CALL(r->r[SEQ_ACC] <= 0);
    case 0x24:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        CALL(r->r[SEQ_ACC] < 0);
    case 0x25:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        CALL(r->r[SEQ_ACC] >= 0);
    case 0x26: /* arrancar el hilo a en script + b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        n = A;
        G()[n].r[ST_PC] = SCRIPT() + B;
        G()[n].r[ST_WAIT] = 0;
        tid = G()->r[SG_TID];
        if ((t = tid >> 16) >= 0 || t < -4) {
            G()[n].r[ST_SP] = GADDR(THREAD_SP(n));
            if ((u16)G()->r[SG_TID] == n) {
                pc = DP(seqw, G()[n].r[ST_PC]);
            }
        } else if ((u16)tid != n) {
            G()[n].r[ST_SP] = GADDR(THREAD_SP(n));
        }
        break;
    }
    return pc;
}
#endif
