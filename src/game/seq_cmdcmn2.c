/* RKO (27/09/26 13:10) — T5.19: game/seq_cmdcmn2.c = 2.º trozo de seq_cmdcmn.c (0x800A5698-0x800A6068, G4NJDA): grupo
 * de opcodes 0x01 = SEQ_CmdSEQ2, control de flujo de la VM:
 *   00/01 sleep (frames en 8.8; solo dentro de un hilo, no en los manejadores), 02/03 arrancar el hilo n en
 *   script + desplazamiento, 04/05 pararlo, 06-08 esperar a que acabe; 32 b, 33-3A saltos según r21, 3B bdnz (r20);
 *   3C-44 bl (+ condicionales), 45-4D blr (+ condicionales), 4E/4F bucle con contador r20, 50/51 tabla de saltos.
 * Los destinos son desplazamientos desde el inicio del script (r23 del hilo 0) y la pila de retorno es la del hilo
 * (r23). C++ en el DOL. */
#include "game/seq.h"
#include "game/sdk.h"

#define SEQ_ACC 0x15   /* r21: resultado de la última operación */
#define SEQ_CNT 0x14   /* r20: contador de bucle */

#ifndef __cplusplus
#define SEQ_CmdSEQ2 SEQ_CmdSEQ2__FP6_SEQ_TP6SREG_TPUi
#define SEQ_CmdSEQ1 SEQ_CmdSEQ1__FP6_SEQ_TP6SREG_TPUi
#endif

#define G()          DP(SREG_T, seq->reg)
#define AT(off)      DP(seqw, G()->r[SG_SEQ + 8] + (off))   /* script + desplazamiento */
#define JUMP()       pc = AT(SEQ_W(pc + 1))
#define PUSH(v)      (r->r[ST_SP] -= 4, SEQ_W(DP(seqw, r->r[ST_SP])) = GADDR(v))
#define POP()        (pc = DP(seqw, SEQ_W(DP(seqw, r->r[ST_SP]))), r->r[ST_SP] += 4)
/* ¿se ejecuta dentro de un hilo (no en un manejador de evento/mensaje/fin/hook)? */
#define IN_THREAD(t) ((t = G()->r[SG_TID] >> 16) >= 0 || t < -4)
#define THREAD_SP(n) (seq->stack + seq->nstack * (seq->nthreads - (n)) * 4)

#define BR(cond)            \
    if (cond) {             \
        JUMP();             \
    } else {                \
        pc += 2;            \
    }                       \
    break
#define BL(cond)            \
    if (cond) {             \
        PUSH(pc + 2);       \
        JUMP();             \
    } else {                \
        pc += 2;            \
    }                       \
    break
#define BLR(cond)           \
    if (cond) {             \
        POP();              \
    } else {                \
        pc += 1;            \
    }                       \
    break

#if defined(__MWERKS__)
extern u8 jumptable_8020E064[];  /* tabla de salto del switch (sigue en el .data del DOL) */
/* NONMATCHING en C (T5.19): diferencia ESTRUCTURAL (orden de bloques del arranque de hilo, 12 B más corto),
 * pendiente de casar. El DOL usa el asm original; el port, el C (validado por test_seq). */
asm seqw* SEQ_CmdSEQ2(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    lwz r7, 0x0(r5)
    extrwi r0, r7, 8, 8
    cmplwi r0, 0x51
    bgt lbl_800A604C
    lis r6, jumptable_8020E064@ha
    slwi r0, r0, 2
    addi r6, r6, jumptable_8020E064@l
    lwzx r0, r6, r0
    mtctr r0
    bctr
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r3)
    srawi. r0, r0, 16
    bge lbl_800A56F4
    cmpwi r0, -0x4
    bge lbl_800A570C
lbl_800A56F4:
    lwz r4, 0x0(r31)
    rlwinm r3, r7, 8, 8, 23
    addi r0, r5, 0x4
    add r3, r4, r3
    stw r3, 0x0(r31)
    stw r0, 0x58(r31)
lbl_800A570C:
    li r5, 0x0
    b lbl_800A604C
    mr r6, r5
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x14(r30)
    lwz r0, 0x4(r4)
    srawi. r0, r0, 16
    bge lbl_800A5738
    cmpwi r0, -0x4
    bge lbl_800A5754
lbl_800A5738:
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r31)
    lwz r0, 0x0(r4)
    slwi r0, r0, 8
    add r0, r5, r0
    stw r0, 0x0(r31)
    stw r3, 0x58(r31)
lbl_800A5754:
    li r5, 0x0
    b lbl_800A604C
    extsh r7, r7
    lwz r6, 0x14(r30)
    mulli r8, r7, 0x60
    lwz r3, 0x4(r5)
    lwz r4, 0x5c(r6)
    li r0, 0x0
    addi r5, r5, 0x8
    add r4, r4, r3
    add r3, r6, r8
    stw r4, 0x58(r3)
    lwz r3, 0x14(r30)
    stwx r0, r3, r8
    lwz r4, 0x14(r30)
    lwz r3, 0x4(r4)
    srawi. r0, r3, 16
    bge lbl_800A57DC
    cmpwi r0, -0x4
    bge lbl_800A57A8
    b lbl_800A57DC
lbl_800A57A8:
    clrlwi r0, r3, 16
    cmpw r0, r7
    beq lbl_800A604C
    lwz r0, 0x8(r30)
    add r3, r4, r8
    lwz r4, 0x10(r30)
    subf r0, r7, r0
    lwz r6, 0x1c(r30)
    mullw r0, r4, r0
    slwi r0, r0, 2
    add r0, r6, r0
    stw r0, 0x5c(r3)
    b lbl_800A604C
lbl_800A57DC:
    lwz r0, 0x8(r30)
    add r3, r4, r8
    lwz r4, 0x10(r30)
    subf r0, r7, r0
    lwz r6, 0x1c(r30)
    mullw r0, r4, r0
    slwi r0, r0, 2
    add r0, r6, r0
    stw r0, 0x5c(r3)
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r3)
    clrlwi r0, r0, 16
    cmpw r0, r7
    bne lbl_800A604C
    add r3, r3, r8
    lwz r5, 0x58(r3)
    b lbl_800A604C
    mr r6, r5
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r6, 0x8(r1)
    addi r5, r3, 0x4
    lwz r7, 0x14(r30)
    li r4, 0x0
    lwz r0, 0x0(r6)
    lwz r6, 0x5c(r7)
    mulli r8, r0, 0x60
    lwz r3, 0x0(r3)
    add r6, r6, r3
    add r3, r7, r8
    stw r6, 0x58(r3)
    lwz r3, 0x14(r30)
    stwx r4, r3, r8
    lwz r6, 0x14(r30)
    lwz r4, 0x4(r6)
    srawi. r3, r4, 16
    bge lbl_800A58B0
    cmpwi r3, -0x4
    bge lbl_800A587C
    b lbl_800A58B0
lbl_800A587C:
    clrlwi r3, r4, 16
    cmpw r3, r0
    beq lbl_800A604C
    lwz r4, 0x8(r30)
    add r3, r6, r8
    lwz r6, 0x10(r30)
    subf r0, r0, r4
    lwz r4, 0x1c(r30)
    mullw r0, r6, r0
    slwi r0, r0, 2
    add r0, r4, r0
    stw r0, 0x5c(r3)
    b lbl_800A604C
lbl_800A58B0:
    lwz r4, 0x8(r30)
    add r3, r6, r8
    lwz r6, 0x10(r30)
    subf r4, r0, r4
    lwz r7, 0x1c(r30)
    mullw r4, r6, r4
    slwi r4, r4, 2
    add r4, r7, r4
    stw r4, 0x5c(r3)
    lwz r4, 0x14(r30)
    lwz r3, 0x4(r4)
    clrlwi r3, r3, 16
    cmpw r3, r0
    bne lbl_800A604C
    add r3, r4, r8
    lwz r5, 0x58(r3)
    b lbl_800A604C
    extsh r0, r7
    lwz r3, 0x14(r30)
    mulli r0, r0, 0x60
    li r4, 0x0
    addi r5, r5, 0x4
    add r3, r3, r0
    stw r4, 0x58(r3)
    b lbl_800A604C
    mr r6, r5
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    li r7, 0x0
    lwz r6, 0x14(r30)
    mr r5, r3
    lwz r0, 0x0(r4)
    mulli r0, r0, 0x60
    add r3, r6, r0
    stw r7, 0x58(r3)
    b lbl_800A604C
    extsh r0, r7
    lwz r3, 0x14(r30)
    mulli r0, r0, 0x60
    add r3, r3, r0
    lwz r0, 0x58(r3)
    cmpwi r0, 0x0
    beq lbl_800A5968
    li r5, 0x0
    b lbl_800A604C
lbl_800A5968:
    addi r5, r5, 0x4
    b lbl_800A604C
    mr r6, r5
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    mr r5, r3
    lwz r6, 0x14(r30)
    lwz r0, 0x0(r4)
    mulli r0, r0, 0x60
    add r3, r6, r0
    lwz r0, 0x58(r3)
    cmpwi r0, 0x0
    beq lbl_800A604C
    li r5, 0x0
    b lbl_800A604C
    extsh r0, r7
    lwz r3, 0x14(r30)
    mulli r0, r0, 0x60
    add r3, r3, r0
    lwz r0, 0x58(r3)
    cmplwi r0, 0x0
    beq lbl_800A59CC
    li r5, 0x0
    b lbl_800A604C
lbl_800A59CC:
    addi r5, r5, 0x4
    b lbl_800A604C
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bne lbl_800A5A08
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5A08:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    beq lbl_800A5A30
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5A30:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    ble lbl_800A5A58
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5A58:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    blt lbl_800A5A80
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5A80:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bge lbl_800A5AA8
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5AA8:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bgt lbl_800A5AD0
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5AD0:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bge lbl_800A5AF8
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5AF8:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    blt lbl_800A5B20
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5B20:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r3, 0x50(r31)
    cmpwi r3, 0x0
    bge lbl_800A5B48
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5B48:
    subi r0, r3, 0x1
    stw r0, 0x50(r31)
    lwz r0, 0x50(r31)
    cmpwi r0, 0x0
    beq lbl_800A5B70
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5B70:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r3, 0x5c(r31)
    addi r0, r5, 0x8
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bne lbl_800A5BDC
    lwz r3, 0x5c(r31)
    addi r0, r5, 0x8
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5BDC:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    beq lbl_800A5C1C
    lwz r3, 0x5c(r31)
    addi r0, r5, 0x8
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5C1C:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    ble lbl_800A5C5C
    lwz r3, 0x5c(r31)
    addi r0, r5, 0x8
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5C5C:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    blt lbl_800A5C9C
    lwz r3, 0x5c(r31)
    addi r0, r5, 0x8
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5C9C:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bge lbl_800A5CDC
    lwz r3, 0x5c(r31)
    addi r0, r5, 0x8
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5CDC:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bgt lbl_800A5D1C
    lwz r3, 0x5c(r31)
    addi r0, r5, 0x8
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5D1C:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bge lbl_800A5D5C
    lwz r3, 0x5c(r31)
    addi r0, r5, 0x8
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5D5C:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    blt lbl_800A5D9C
    lwz r3, 0x5c(r31)
    addi r0, r5, 0x8
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r5)
    lwz r3, 0x5c(r3)
    add r5, r3, r0
    b lbl_800A604C
lbl_800A5D9C:
    addi r5, r5, 0x8
    b lbl_800A604C
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bne lbl_800A5DD8
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
lbl_800A5DD8:
    addi r5, r5, 0x4
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    beq lbl_800A5E00
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
lbl_800A5E00:
    addi r5, r5, 0x4
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    ble lbl_800A5E28
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
lbl_800A5E28:
    addi r5, r5, 0x4
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    blt lbl_800A5E50
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
lbl_800A5E50:
    addi r5, r5, 0x4
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bge lbl_800A5E78
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
lbl_800A5E78:
    addi r5, r5, 0x4
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bgt lbl_800A5EA0
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
lbl_800A5EA0:
    addi r5, r5, 0x4
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    bge lbl_800A5EC8
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
lbl_800A5EC8:
    addi r5, r5, 0x4
    b lbl_800A604C
    lwz r0, 0x54(r31)
    cmpwi r0, 0x0
    blt lbl_800A5EF0
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
lbl_800A5EF0:
    addi r5, r5, 0x4
    b lbl_800A604C
    mr r6, r5
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    mr r5, r3
    addi r0, r5, 0x4
    lwz r3, 0x0(r4)
    stw r3, 0x50(r31)
    lwz r3, 0x5c(r31)
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    b lbl_800A604C
    lwz r3, 0x50(r31)
    cmpwi r3, 0x0
    bge lbl_800A5F50
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
lbl_800A5F50:
    subi r0, r3, 0x1
    stw r0, 0x50(r31)
    lwz r0, 0x50(r31)
    cmpwi r0, 0x0
    beq lbl_800A5F78
    lwz r3, 0x5c(r31)
    lwz r5, 0x0(r3)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A604C
lbl_800A5F78:
    addi r5, r5, 0x4
    b lbl_800A604C
    mr r6, r5
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    addi r5, r3, 0x4
    lwz r3, 0x0(r3)
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    blt lbl_800A5FBC
    cmpw r0, r3
    bge lbl_800A5FBC
    slwi r0, r0, 2
    lwzx r4, r5, r0
    cmplwi r4, 0x0
    bne lbl_800A5FC8
lbl_800A5FBC:
    slwi r0, r3, 2
    add r5, r5, r0
    b lbl_800A604C
lbl_800A5FC8:
    lwz r3, 0x14(r30)
    lwz r0, 0x5c(r3)
    add r5, r0, r4
    b lbl_800A604C
    mr r6, r5
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    addi r5, r3, 0x4
    lwz r6, 0x0(r3)
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    blt lbl_800A6014
    cmpw r0, r6
    bge lbl_800A6014
    slwi r4, r0, 2
    lwzx r0, r5, r4
    cmplwi r0, 0x0
    bne lbl_800A6020
lbl_800A6014:
    slwi r0, r6, 2
    add r5, r5, r0
    b lbl_800A604C
lbl_800A6020:
    lwz r3, 0x5c(r31)
    slwi r0, r6, 2
    add r0, r5, r0
    subi r3, r3, 0x4
    stw r3, 0x5c(r31)
    lwz r3, 0x5c(r31)
    stw r0, 0x0(r3)
    lwz r3, 0x14(r30)
    lwzx r0, r5, r4
    lwz r3, 0x5c(r3)
    add r5, r3, r0
lbl_800A604C:
    lwz r0, 0x24(r1)
    mr r3, r5
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
/* RKO (30/09/26 22:47) — T5.45: ppcdiff. (1) 0x4E devuelve el pc de detrás del operando (el asm: `mr r5, r3` y apila
 * r5 + 4), no pc + 1: la primera vuelta empieza en esa palabra y 0x4F vuelve a la siguiente. (2) Aritmética de
 * consola en u32: hilo n = reg + n·0x60 (mulli; n puede venir de un operando), tabla de 0x50/0x51 = pc + 4·idx y
 * pc + 4·n (slwi + lwzx/add), retorno apilado de 0x51. (3) Lo que se GUARDA en RAM de consola (ST_PC del hilo
 * arrancado = script + desplazamiento, ST_SP = pila del hilo) va en u32 sin DP/GADDR, como el asm (no lo desreferencia
 * aquí); el pc que se devuelve sí pasa por DP. */
#define THR(n)       DP(SREG_T, seq->reg + (u32)(n) * 0x60u)          /* &G()[n] (mulli, vuelta en 32 bits) */
#define PC_AT(p, n)  DP(seqw, GADDR(p) + ((u32)(n) << 2))             /* (p) + n palabras, en u32 */
#define TARGET(off)  ((u32)G()->r[SG_SEQ + 8] + (u32)(off))           /* script + desplazamiento, sin comprobar */
seqw* SEQ_CmdSEQ2(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 w = SEQ_W(pc);
    seqw* a;
    s32 n;
    s32 t;
    s32 tid;
    s32 cnt;
    s32 idx;
    s32 off;

    switch ((w >> 16) & 0xFF) {
    case 0x00: /* sleep imm16 */
        if (IN_THREAD(t)) {
            r->r[ST_WAIT] += (w & 0xFFFF) << 8;
            r->r[ST_PC] = GADDR(pc + 1);
        }
        pc = NULL;
        break;
    case 0x01: /* sleep operando */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (IN_THREAD(t)) {
            r->r[ST_WAIT] += SEQ_W(a) << 8;
            r->r[ST_PC] = GADDR(pc);
        }
        pc = NULL;
        break;
    case 0x02: /* arrancar el hilo n (imm16) */
        n = (s16)w;
        THR(n)->r[ST_PC] = TARGET(SEQ_W(pc + 1));
        pc += 2;
        THR(n)->r[ST_WAIT] = 0;
        tid = G()->r[SG_TID];
        if ((t = tid >> 16) >= 0 || t < -4) {
            THR(n)->r[ST_SP] = THREAD_SP(n);
            if ((u16)G()->r[SG_TID] == n) {
                pc = DP(seqw, THR(n)->r[ST_PC]);
            }
        } else if ((u16)tid != n) {
            THR(n)->r[ST_SP] = THREAD_SP(n);
        }
        break;
    case 0x03: /* arrancar el hilo n (operando) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        n = SEQ_W(a);
        THR(n)->r[ST_PC] = TARGET(SEQ_W(pc));
        pc++;
        THR(n)->r[ST_WAIT] = 0;
        tid = G()->r[SG_TID];
        if ((t = tid >> 16) >= 0 || t < -4) {
            THR(n)->r[ST_SP] = THREAD_SP(n);
            if ((u16)G()->r[SG_TID] == n) {
                pc = DP(seqw, THR(n)->r[ST_PC]);
            }
        } else if ((u16)tid != n) {
            THR(n)->r[ST_SP] = THREAD_SP(n);
        }
        break;
    case 0x04: /* parar el hilo n */
        n = (s16)w;
        pc++;
        THR(n)->r[ST_PC] = 0;
        break;
    case 0x05:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        THR(SEQ_W(a))->r[ST_PC] = 0;
        break;
    case 0x06: /* esperar a que acabe el hilo n */
        n = (s16)w;
        if (THR(n)->r[ST_PC] != 0) {
            pc = NULL;
        } else {
            pc++;
        }
        break;
    case 0x07:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (THR(SEQ_W(a))->r[ST_PC] != 0) {
            pc = NULL;
        }
        break;
    case 0x08:
        n = (s16)w;
        if ((u32)THR(n)->r[ST_PC] != 0) {
            pc = NULL;
        } else {
            pc++;
        }
        break;
    case 0x32:
        JUMP();
        break;
    case 0x33:
        BR(r->r[SEQ_ACC] == 0);
    case 0x34:
        BR(r->r[SEQ_ACC] != 0);
    case 0x35:
        BR(r->r[SEQ_ACC] > 0);
    case 0x36:
        BR(r->r[SEQ_ACC] >= 0);
    case 0x37:
        BR(r->r[SEQ_ACC] < 0);
    case 0x38:
        BR(r->r[SEQ_ACC] <= 0);
    case 0x39:
        BR(r->r[SEQ_ACC] < 0);
    case 0x3A:
        BR(r->r[SEQ_ACC] >= 0);
    case 0x3B: /* bdnz */
        cnt = r->r[SEQ_CNT];
        if (cnt < 0) {
            JUMP();
        } else {
            r->r[SEQ_CNT] = cnt - 1;
            BR(r->r[SEQ_CNT] != 0);
        }
        break;
    case 0x3C:
        PUSH(pc + 2);
        JUMP();
        break;
    case 0x3D:
        BL(r->r[SEQ_ACC] == 0);
    case 0x3E:
        BL(r->r[SEQ_ACC] != 0);
    case 0x3F:
        BL(r->r[SEQ_ACC] > 0);
    case 0x40:
        BL(r->r[SEQ_ACC] >= 0);
    case 0x41:
        BL(r->r[SEQ_ACC] < 0);
    case 0x42:
        BL(r->r[SEQ_ACC] <= 0);
    case 0x43:
        BL(r->r[SEQ_ACC] < 0);
    case 0x44:
        BL(r->r[SEQ_ACC] >= 0);
    case 0x45:
        POP();
        break;
    case 0x46:
        BLR(r->r[SEQ_ACC] == 0);
    case 0x47:
        BLR(r->r[SEQ_ACC] != 0);
    case 0x48:
        BLR(r->r[SEQ_ACC] > 0);
    case 0x49:
        BLR(r->r[SEQ_ACC] >= 0);
    case 0x4A:
        BLR(r->r[SEQ_ACC] < 0);
    case 0x4B:
        BLR(r->r[SEQ_ACC] <= 0);
    case 0x4C:
        BLR(r->r[SEQ_ACC] < 0);
    case 0x4D:
        BLR(r->r[SEQ_ACC] >= 0);
    case 0x4E: /* bucle: r20 = operando y apila el inicio */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[SEQ_CNT] = SEQ_W(a);
        PUSH(pc + 1);
        break;   /* el asm devuelve el pc de detrás del operando, sin sumarle 1 */
    case 0x4F: /* blrdnz */
        cnt = r->r[SEQ_CNT];
        if (cnt < 0) {
            POP();
        } else {
            r->r[SEQ_CNT] = cnt - 1;
            BLR(r->r[SEQ_CNT] != 0);
        }
        break;
    case 0x50: /* tabla de saltos: índice = operando, n entradas (0 = seguir) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        n = SEQ_W(pc);
        pc++;
        idx = SEQ_W(a);
        if (idx >= 0 && idx < n && (off = SEQ_W(PC_AT(pc, idx))) != 0) {
            pc = AT(off);
        } else {
            pc = PC_AT(pc, n);
        }
        break;
    case 0x51: /* ídem, apilando el retorno (detrás de la tabla) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        n = SEQ_W(pc);
        pc++;
        idx = SEQ_W(a);
        if (idx >= 0 && idx < n && SEQ_W(PC_AT(pc, idx)) != 0) {
            r->r[ST_SP] -= 4;
            SEQ_W(DP(seqw, r->r[ST_SP])) = GADDR(pc) + ((u32)n << 2);   /* retorno detrás de la tabla, en u32 */
            pc = AT(SEQ_W(PC_AT(pc, idx)));                             /* el asm relee la entrada tras apilar */
        } else {
            pc = PC_AT(pc, n);
        }
        break;
    }
    return pc;
}
#undef THR
#undef PC_AT
#undef TARGET
#endif

/* RKO (27/09/26 10:50) — T5.21: grupo 0x00 = SEQ_CmdSEQ1, control del script: 00 ceder un frame, 01 acabar el hilo,
 * 02 acabar todos, 03 parada de depuración (imprime y revienta a propósito), 04-06 impresión, 07 reactivar mensajes y
 * reiniciar r23 del hilo 0 con el script, 08 poner a cero la zona global. */
EXTERN_C_BEGIN
extern char lbl_80201D98[];   /* "sys_bp(): seq_p%08x reg_p%08x pc%08x\n" */
int sprintf(char* s, const char* fmt, ...);
EXTERN_C_END

#if defined(__MWERKS__)
extern u8 jumptable_8020E1AC[];
/* Su tabla de salto (0x8020E1AC) no está alineada a 8: si la generara el C iría al .data de la TU (alineado a 8) y
 * desplazaría el DOL. Asm hasta que toda la TU esté en C (T5.21). */
asm seqw* SEQ_CmdSEQ1(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stw r31, 0x10c(r1)
    mr r31, r5
    stw r30, 0x108(r1)
    mr r30, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x8
    bgt lbl_800A620C
    lis r5, jumptable_8020E1AC@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E1AC@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    li r31, 0x0
    b lbl_800A620C
    li r0, 0x0
    li r31, 0x0
    stw r0, 0x58(r4)
    b lbl_800A620C
    li r7, 0x1
    li r6, 0x60
    li r5, 0x0
    b lbl_800A60F4
lbl_800A60D4:
    lwz r4, 0x14(r30)
    addi r3, r6, 0x58
    addi r0, r6, 0x4
    addi r6, r6, 0x60
    stwx r5, r4, r3
    addi r7, r7, 0x1
    lwz r3, 0x14(r30)
    stwx r5, r3, r0
lbl_800A60F4:
    lwz r0, 0x8(r30)
    cmpw r7, r0
    blt lbl_800A60D4
    li r31, 0x0
    b lbl_800A620C
    lis r3, lbl_80201D98@ha
    mr r5, r30
    addi r0, r3, lbl_80201D98@l
    mr r6, r4
    mr r4, r0
    mr r7, r31
    addi r3, r1, 0x8
    crclr 6
    bl sprintf
    mr r3, r30
    addi r4, r1, 0x8
    bl SEQ_Print
    lwz r3, 0x14(r30)
    lwz r0, 0x30(r3)
    cmpwi r0, 0x0
    ble lbl_800A6160
    mr r3, r30
    li r4, 0x0
    bl SEQ_PrintSEQ
    mr r3, r30
    li r4, -0x1
    bl SEQ_PrintREG
lbl_800A6160:
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x1(r0)
    b lbl_800A620C
    addi r31, r31, 0x4
    mr r4, r31
    bl SEQ_Print
lbl_800A617C:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A61A8
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A61A8
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A61A8
    clrlwi. r0, r3, 24
    beq lbl_800A61A8
    addi r31, r31, 0x4
    b lbl_800A617C
lbl_800A61A8:
    addi r31, r31, 0x4
    b lbl_800A620C
    li r4, 0x0
    bl SEQ_PrintSEQ
    addi r31, r31, 0x4
    b lbl_800A620C
    li r4, -0x1
    bl SEQ_PrintREG
    addi r31, r31, 0x4
    b lbl_800A620C
    lwz r3, 0x14(r30)
    addi r31, r31, 0x4
    lwz r0, 0x8(r3)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x8(r3)
    lwz r0, 0x24(r30)
    lwz r3, 0x14(r30)
    stw r0, 0x5c(r3)
    b lbl_800A620C
    lwz r0, 0xc(r30)
    li r4, 0x0
    lwz r3, 0x18(r30)
    slwi r5, r0, 2
    bl memset
    addi r31, r31, 0x4
lbl_800A620C:
    lwz r0, 0x114(r1)
    mr r3, r31
    lwz r31, 0x10c(r1)
    lwz r30, 0x108(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}
#else
/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);
seqw* SEQ_CmdSEQ1(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    char buf[0x100];
    int i;
    int off;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* ceder */
        pc = NULL;
        break;
    case 0x01: /* acabar el hilo */
        r->r[ST_PC] = 0;
        pc = NULL;
        break;
    case 0x02: /* acabar todos los hilos (y sus rutinas por frame) */
        for (i = 1, off = sizeof(SREG_T); i < seq->nthreads; off += sizeof(SREG_T), i++) {
            ((SREG_T*)((u8*)DP(SREG_T, seq->reg) + off))->r[ST_PC] = 0;
            ((SREG_T*)((u8*)DP(SREG_T, seq->reg) + off))->r[ST_HOOK] = 0;
        }
        pc = NULL;
        break;
    case 0x03: /* parada de depuración */
        msl_sprintf(buf, lbl_80201D98, GADDR(seq), GADDR(r), GADDR(pc));
        SEQ_Print(seq, buf);
        if (DP(SREG_T, seq->reg)->r[SG_PRINT] > 0) {
            SEQ_PrintSEQ(seq, 0);
            SEQ_PrintREG(seq, -1);
        }
        pc++;
        GUEST_CRASH();
        break;
    case 0x04:
        pc++;
        SEQ_Print(seq, (char*)pc);
        for (;;) {
            u32 w = SEQ_W(pc);
            if (!(w & 0xFF000000) || !(w & 0x00FF0000) || !(w & 0x0000FF00) || !(w & 0x000000FF)) {
                break;
            }
            pc++;
        }
        pc++;
        break;
    case 0x05:
        SEQ_PrintSEQ(seq, 0);
        pc++;
        break;
    case 0x06:
        SEQ_PrintREG(seq, -1);
        pc++;
        break;
    case 0x07:
        pc++;
        DP(SREG_T, seq->reg)->r[SG_FLAGS] &= ~0x10;
        DP(SREG_T, seq->reg)->r[SG_SEQ + 8] = GA_RAW(seq->script);
        break;
    case 0x08:
        memset(DP(void, seq->glob), 0, seq->nglob * 4);
        pc++;
        break;
    }
    return pc;
}
#endif
