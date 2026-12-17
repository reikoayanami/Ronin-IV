/* RKO (27/09/26 12:20) — T5.19: game/seq_cmdcmn.c, TU PARCIAL (0x800A3ED4-0x800A5698 desde T5.21, G4NJDA): grupo de opcodes
 * 0x04 = SEQ_CmdI, aritmética entera de 32 bits sobre operandos (SEQ_RegCMD1/2). Casi todas dejan el resultado
 * también en r21 del hilo (el «acumulador» que miran los saltos condicionales); clamp y rand toman el 3.er valor de
 * la pila del hilo (r23) y lo sacan. El resto de la TU (CmdIC/IS/IL/F/P/IV/FV/FM, REG, TSK, SEQ1/2) sigue sin
 * portar. C++ en el DOL. */
#include "game/seq.h"
#include "game/tsk.h"

#define SEQ_ACC 0x15   /* r21 */

EXTERN_C_BEGIN
extern char lbl_80201D8C[];   /* "0x%x(%d) " */
int sprintf(char* s, const char* fmt, ...);
int HSD_Rand(void);
EXTERN_C_END

#ifndef __cplusplus
#define SEQ_CmdI SEQ_CmdI__FP6_SEQ_TP6SREG_TPUi
#define SEQ_CmdIS SEQ_CmdIS__FP6_SEQ_TP6SREG_TPUi
#define SEQ_CmdIC SEQ_CmdIC__FP6_SEQ_TP6SREG_TPUi
#define SEQ_CmdREG SEQ_CmdREG__FP6_SEQ_TP6SREG_TPUi
#define SEQ_CmdTSK SEQ_CmdTSK__FP6_SEQ_TP6SREG_TPUi
#endif

#define A SEQ_W(a)
#define B SEQ_W(b)

/* RKO (27/09/26 11:40) — T5.21: grupos 0x06 = SEQ_CmdIS y 0x05 = SEQ_CmdIC: SEQ_CmdI (subopcodes 00-0x15) con
 * operandos de 16 y 8 bits con signo (r21 recibe el valor extendido; el tope de clamp/rand, en la pila, sigue siendo de
 * 32 bits), y 0x16 = a (32 bits) = b extendido. Van antes de SEQ_CmdI en el DOL; allí, su asm (sus tablas de salto
 * están en mitad del .data de la TU). En el port, un solo auxiliar con el ancho como parámetro. */
#if defined(__MWERKS__)
extern u8 jumptable_8020DF08[];
extern u8 jumptable_8020DF64[];
extern gf64 lbl_802796C0;
asm seqw* SEQ_CmdIS(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stw r31, 0x12c(r1)
    mr r31, r4
    stw r30, 0x128(r1)
    mr r30, r5
    stw r29, 0x124(r1)
    stw r28, 0x120(r1)
    mr r28, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x16
    bgt lbl_800A44A0
    lis r5, jumptable_8020DF08@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020DF08@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r0, r3
    lis r4, lbl_80201D8C@ha
    addi r3, r1, 0x14
    lha r5, 0x0(r5)
    addi r4, r4, lbl_80201D8C@l
    mr r30, r0
    mr r6, r5
    crclr 6
    bl sprintf
    mr r3, r28
    addi r4, r1, 0x14
    bl SEQ_Print
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    lis r0, 0x4330
    stw r0, 0x118(r1)
    mr r30, r3
    lha r0, 0x0(r4)
    lfd f1, lbl_802796C0(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0x10(r1)
    stw r0, 0x11c(r1)
    lfd f0, 0x118(r1)
    fsubs f0, f0, f1
    stfs f0, 0x0(r3)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lha r0, 0x0(r5)
    sth r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    and r0, r3, r0
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    andc r0, r3, r0
    sth r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r30, r3
    lha r3, 0x0(r4)
    addi r0, r3, 0x1
    sth r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r30, r3
    lha r3, 0x0(r4)
    subi r0, r3, 0x1
    sth r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    add r0, r3, r0
    sth r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    subf r0, r3, r0
    sth r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    mullw r0, r3, r0
    sth r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    divw r0, r3, r0
    sth r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    slw r0, r3, r0
    sth r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    sraw r0, r3, r0
    sth r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    and r0, r3, r0
    sth r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    or r0, r3, r0
    sth r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    xor r0, r3, r0
    sth r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lha r0, 0x0(r5)
    nor r0, r0, r0
    sth r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    subf r0, r3, r0
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lha r0, 0x0(r5)
    neg r0, r0
    sth r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lha r0, 0x0(r5)
    slwi r0, r0, 16
    srawi r0, r0, 16
    sth r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lha r0, 0x0(r4)
    lha r3, 0x0(r5)
    lwz r4, 0x5c(r31)
    cmpw r3, r0
    bge lbl_800A43D8
    b lbl_800A43EC
lbl_800A43D8:
    lwz r0, 0x0(r4)
    cmpw r3, r0
    ble lbl_800A43E8
    mr r3, r0
lbl_800A43E8:
    mr r0, r3
lbl_800A43EC:
    sth r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r28, 0x5c(r31)
    lha r29, 0x0(r4)
    bl HSD_Rand
    lha r0, 0x0(r28)
    clrlwi r4, r3, 16
    lwz r3, 0x10(r1)
    subf r0, r29, r0
    mullw r0, r0, r4
    srawi r0, r0, 16
    addze r0, r0
    add r0, r29, r0
    sth r0, 0x0(r3)
    lwz r3, 0x10(r1)
    lha r0, 0x0(r3)
    stw r0, 0x54(r31)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A44A0
    mr r7, r30
    addi r5, r1, 0x8
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lha r0, 0x0(r5)
    stw r0, 0x0(r4)
    lwz r3, 0x8(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
lbl_800A44A0:
    lwz r0, 0x134(r1)
    mr r3, r30
    lwz r31, 0x12c(r1)
    lwz r30, 0x128(r1)
    lwz r29, 0x124(r1)
    lwz r28, 0x120(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm seqw* SEQ_CmdIC(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stw r31, 0x12c(r1)
    mr r31, r4
    stw r30, 0x128(r1)
    mr r30, r5
    stw r29, 0x124(r1)
    stw r28, 0x120(r1)
    mr r28, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x16
    bgt lbl_800A4B1C
    lis r5, jumptable_8020DF64@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020DF64@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r0, r3
    lis r4, lbl_80201D8C@ha
    addi r3, r1, 0x14
    lbz r5, 0x0(r5)
    addi r4, r4, lbl_80201D8C@l
    mr r30, r0
    extsb r5, r5
    mr r6, r5
    crclr 6
    bl sprintf
    mr r3, r28
    addi r4, r1, 0x14
    bl SEQ_Print
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    lis r0, 0x4330
    stw r0, 0x118(r1)
    mr r30, r3
    lbz r0, 0x0(r4)
    lfd f1, lbl_802796C0(r2)
    extsb r0, r0
    lwz r3, 0x10(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x11c(r1)
    lfd f0, 0x118(r1)
    fsubs f0, f0, f1
    stfs f0, 0x0(r3)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lbz r0, 0x0(r5)
    stb r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    extsb r0, r0
    extsb r3, r3
    and r0, r3, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    andc r0, r3, r0
    stb r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r30, r3
    lbz r3, 0x0(r4)
    addi r0, r3, 0x1
    stb r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r30, r3
    lbz r3, 0x0(r4)
    subi r0, r3, 0x1
    stb r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    add r0, r3, r0
    stb r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    subf r0, r3, r0
    stb r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    mullw r0, r3, r0
    stb r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    extsb r0, r0
    extsb r3, r3
    divw r0, r3, r0
    stb r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    extsb r0, r0
    extsb r3, r3
    slw r0, r3, r0
    stb r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    extsb r0, r0
    extsb r3, r3
    sraw r0, r3, r0
    stb r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    and r0, r3, r0
    stb r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    or r0, r3, r0
    stb r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    xor r0, r3, r0
    stb r0, 0x0(r5)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lbz r0, 0x0(r5)
    nor r0, r0, r0
    stb r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lbz r0, 0x0(r4)
    lbz r3, 0x0(r5)
    extsb r0, r0
    extsb r3, r3
    subf r0, r3, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lbz r0, 0x0(r5)
    neg r0, r0
    stb r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lbz r0, 0x0(r5)
    extsb r0, r0
    slwi r0, r0, 16
    srawi r0, r0, 16
    stb r0, 0x0(r4)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0x10(r1)
    mr r30, r3
    lwz r4, 0xc(r1)
    lbz r0, 0x0(r5)
    lbz r3, 0x0(r4)
    extsb r0, r0
    lwz r4, 0x5c(r31)
    extsb r3, r3
    cmpw r0, r3
    bge lbl_800A4A44
    b lbl_800A4A58
lbl_800A4A44:
    lwz r3, 0x0(r4)
    cmpw r0, r3
    ble lbl_800A4A54
    mr r0, r3
lbl_800A4A54:
    mr r3, r0
lbl_800A4A58:
    stb r3, 0x0(r5)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r28, 0x5c(r31)
    lbz r29, 0x0(r4)
    extsb r29, r29
    bl HSD_Rand
    lwz r0, 0x0(r28)
    clrlwi r4, r3, 16
    lwz r3, 0x10(r1)
    subf r0, r29, r0
    mullw r0, r0, r4
    srawi r0, r0, 16
    addze r0, r0
    add r0, r29, r0
    stb r0, 0x0(r3)
    lwz r3, 0x10(r1)
    lbz r0, 0x0(r3)
    extsb r0, r0
    stw r0, 0x54(r31)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A4B1C
    mr r7, r30
    addi r5, r1, 0x8
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lbz r0, 0x0(r5)
    extsb r0, r0
    stw r0, 0x0(r4)
    lwz r3, 0x8(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
lbl_800A4B1C:
    lwz r0, 0x134(r1)
    mr r3, r30
    lwz r31, 0x12c(r1)
    lwz r30, 0x128(r1)
    lwz r29, 0x124(r1)
    lwz r28, 0x120(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}
#else
/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);
#include "guest/ppcint.h"
static s32 nrd(const seqw* p, int n) {
    return n == 2 ? ((gs16*)p)->v : ((gs8*)p)->v;
}
static void nwr(seqw* p, int n, s32 v) {
    if (n == 2) {
        ((gs16*)p)->v = (s16)v;
    } else {
        ((gs8*)p)->v = (s8)v;
    }
}

static seqw* seq_cmd_narrow(_SEQ_T* seq, SREG_T* r, seqw* pc, int n) {
    seqw* a;
    seqw* b;
    s32 x;
    s32 y;
    s32 hi;
    int sub = (SEQ_W(pc) >> 16) & 0xFF;
    char buf[0x100];

    if (sub == 0x00 || sub == 0x05 || sub == 0x06) {
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        b = a;
    } else if (sub <= 0x16) {
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
    } else {
        return pc;
    }
    x = nrd(a, n);
    y = nrd(b, n);
    switch (sub) {
    case 0x00:
        msl_sprintf(buf, lbl_80201D8C, x, x);
        SEQ_Print(seq, buf);
        return pc;
    case 0x01:
        ((gf32*)a)->v = (f32)y;
        return pc;
    case 0x02: nwr(a, n, y); break;
    case 0x03: r->r[SEQ_ACC] = x & y; return pc;
    case 0x04: nwr(a, n, x & ~y); break;
    case 0x05: nwr(a, n, x + 1); break;
    case 0x06: nwr(a, n, x - 1); break;
    case 0x07: nwr(a, n, x + y); break;
    case 0x08: nwr(a, n, x - y); break;
    case 0x09: nwr(a, n, x * y); break;
    case 0x0A: nwr(a, n, PPC_DIVW(x, y)); break;
    case 0x0B: nwr(a, n, PPC_SLW(x, y)); break;
    case 0x0C: nwr(a, n, PPC_SRAW(x, y)); break;
    case 0x0D: nwr(a, n, x & y); break;
    case 0x0E: nwr(a, n, x | y); break;
    case 0x0F: nwr(a, n, x ^ y); break;
    case 0x10: nwr(a, n, ~y); break;
    case 0x11: r->r[SEQ_ACC] = x - y; return pc;
    case 0x12: nwr(a, n, -y); break;
    case 0x13: nwr(a, n, (s16)y); break;
    case 0x14: /* clamp(a, b, pop) */
        hi = ((gs32*)DP(seqw, r->r[ST_SP]))->v;
        nwr(a, n, x < y ? y : (x > hi ? hi : x));
        r->r[SEQ_ACC] = nrd(a, n);
        r->r[ST_SP] += 4;
        return pc;
    case 0x15: /* a = rand(b, pop) */
        /* RKO (30/09/26 22:08) — T5.44b: la versión de medias palabras lee el tope como s16 (lha, la mitad alta de la palabra);
         * la de bytes, la palabra entera (lwz). Lo encontró tools/ppcdiff.py */
        hi = n == 2 ? ((gs16*)DP(seqw, r->r[ST_SP]))->v : ((gs32*)DP(seqw, r->r[ST_SP]))->v;
        nwr(a, n, y + (hi - y) * (u16)HSD_Rand() / 0x10000);
        r->r[SEQ_ACC] = nrd(a, n);
        r->r[ST_SP] += 4;
        return pc;
    case 0x16: /* a (32 bits) = b extendido */
        ((gs32*)a)->v = y;
        r->r[SEQ_ACC] = y;
        return pc;
    }
    r->r[SEQ_ACC] = nrd(a, n);
    return pc;
}

seqw* SEQ_CmdIS(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    return seq_cmd_narrow(seq, r, pc, 2);
}

seqw* SEQ_CmdIC(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    return seq_cmd_narrow(seq, r, pc, 1);
}
#endif

#if defined(__MWERKS__)
extern u8 jumptable_8020DFC0[];  /* tabla de salto del switch (sigue en el .data del DOL) */
extern gf64 lbl_802796C0;          /* 4503601774854144.0 (conversión int → float) */
/* NONMATCHING en C (T5.19): 4 palabras de registros en el clamp (0x14). El DOL usa el asm original; el port, el C. */
asm seqw* SEQ_CmdI(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stw r31, 0x12c(r1)
    mr r31, r4
    stw r30, 0x128(r1)
    mr r30, r5
    stw r29, 0x124(r1)
    stw r28, 0x120(r1)
    mr r28, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x18
    bgt lbl_800A518C
    lis r5, jumptable_8020DFC0@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020DFC0@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r0, r3
    lis r4, lbl_80201D8C@ha
    addi r3, r1, 0x10
    lwz r5, 0x0(r5)
    addi r4, r4, lbl_80201D8C@l
    mr r30, r0
    mr r6, r5
    crclr 6
    bl sprintf
    mr r3, r28
    addi r4, r1, 0x10
    bl SEQ_Print
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    lis r0, 0x4330
    stw r0, 0x110(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    lfd f1, lbl_802796C0(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0xc(r1)
    stw r0, 0x114(r1)
    lfd f0, 0x110(r1)
    fsubs f0, f0, f1
    stfs f0, 0x0(r3)
    b lbl_800A518C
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
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    and r0, r3, r0
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    andc r0, r3, r0
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    addi r0, r3, 0x1
    stw r0, 0x0(r4)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    subi r0, r3, 0x1
    stw r0, 0x0(r4)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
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
    b lbl_800A518C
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
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    mullw r0, r3, r0
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    divw r0, r3, r0
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    slw r0, r3, r0
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    sraw r0, r3, r0
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    and r0, r3, r0
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    or r0, r3, r0
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    xor r0, r3, r0
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r30, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r5)
    nor r0, r0, r0
    stw r0, 0x0(r4)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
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
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r30, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r5)
    neg r0, r0
    stw r0, 0x0(r4)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r30, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r5)
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x0(r4)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    lwz r4, 0x5c(r31)
    cmpw r3, r0
    bge lbl_800A5044
    b lbl_800A5058
lbl_800A5044:
    lwz r0, 0x0(r4)
    cmpw r3, r0
    ble lbl_800A5054
    mr r3, r0
lbl_800A5054:
    mr r0, r3
lbl_800A5058:
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r28, 0x5c(r31)
    lwz r29, 0x0(r4)
    bl HSD_Rand
    lwz r0, 0x0(r28)
    clrlwi r4, r3, 16
    lwz r3, 0xc(r1)
    subf r0, r29, r0
    mullw r0, r0, r4
    srawi r0, r0, 16
    addze r0, r0
    add r0, r29, r0
    stw r0, 0x0(r3)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    and r0, r0, r3
    cmpw r0, r3
    bne lbl_800A5114
    stw r0, 0x54(r31)
    b lbl_800A518C
lbl_800A5114:
    li r0, 0x0
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r6, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r6)
    lwz r3, 0x0(r4)
    divw r0, r5, r3
    mullw r0, r0, r3
    subf r0, r0, r5
    stw r0, 0x0(r6)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x54(r31)
    b lbl_800A518C
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    stw r0, 0x0(r4)
lbl_800A518C:
    lwz r0, 0x134(r1)
    mr r3, r30
    lwz r31, 0x12c(r1)
    lwz r30, 0x128(r1)
    lwz r29, 0x124(r1)
    lwz r28, 0x120(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}
#else
seqw* SEQ_CmdI(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    gs32* hi;
    s32 lo;
    s32 v;
    char buf[0x100];

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* imprimir */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        msl_sprintf(buf, lbl_80201D8C, A, A);
        SEQ_Print(seq, buf);
        break;
    case 0x01: /* a (float) = b (int) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        ((gf32*)a)->v = (s32)B;
        break;
    case 0x02: /* mov */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x03: /* test */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        r->r[SEQ_ACC] = A & B;
        break;
    case 0x04: /* quitar bits */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = A & ~B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x05: /* inc */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        A = A + 1;
        r->r[SEQ_ACC] = A;
        break;
    case 0x06: /* dec */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        A = A - 1;
        r->r[SEQ_ACC] = A;
        break;
    case 0x07:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = A + B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x08:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A -= B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x09:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = A * B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x0A:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = PPC_DIVW((s32)A, (s32)B);
        r->r[SEQ_ACC] = A;
        break;
    case 0x0B:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = PPC_SLW(A, B);
        r->r[SEQ_ACC] = A;
        break;
    case 0x0C:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = PPC_SRAW((s32)A, B);
        r->r[SEQ_ACC] = A;
        break;
    case 0x0D:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = A & B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x0E:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = A | B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x0F:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = A ^ B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x10: /* not */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = ~B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x11: /* cmp */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        r->r[SEQ_ACC] = A - B;
        break;
    case 0x12: /* neg */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = -B;
        r->r[SEQ_ACC] = A;
        break;
    case 0x13: /* extender signo de 16 bits */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = (s32)(B << 16) >> 16;
        r->r[SEQ_ACC] = A;
        break;
    case 0x14: /* clamp(a, b, pop) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        hi = DP(gs32, r->r[ST_SP]);
        A = (s32)A < (s32)B ? B : ((s32)A > hi->v ? hi->v : A);
        r->r[SEQ_ACC] = A;
        r->r[ST_SP] += 4;
        break;
    case 0x15: /* a = rand(b, pop) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        hi = DP(gs32, r->r[ST_SP]);
        lo = B;
        A = lo + (hi->v - lo) * (u16)HSD_Rand() / 0x10000;
        r->r[SEQ_ACC] = A;
        r->r[ST_SP] += 4;
        break;
    case 0x16: /* ¿están todos los bits de b? */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = A & B;
        if (v == (s32)B) {
            r->r[SEQ_ACC] = v;
        } else {
            r->r[SEQ_ACC] = 0;
        }
        break;
    case 0x17:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = PPC_MODW((s32)A, (s32)B);
        r->r[SEQ_ACC] = A;
        break;
    case 0x18: /* abs */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        v = A;
        A = v < 0 ? -v : v;
        break;
    }
    return pc;
}
#endif

/* RKO (27/09/26 10:20) — T5.20: grupo 0x03 = SEQ_CmdREG, movimientos entre operandos y la pila del hilo */
seqw* SEQ_CmdREG(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    u32 v;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* a = b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        A = B;
        break;
    case 0x01: /* b = a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        B = A;
        break;
    case 0x02: /* intercambiar */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v = A;
        A = B;
        B = v;
        break;
    case 0x03: /* push a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        v = A;
        r->r[ST_SP] -= 4;
        SEQ_W(DP(seqw, r->r[ST_SP])) = v;
        break;
    case 0x04: /* pop → a (y al acumulador) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        v = SEQ_W(DP(seqw, r->r[ST_SP]));
        r->r[ST_SP] += 4;
        A = v;
        r->r[SEQ_ACC] = A;
        break;
    }
    return pc;
}

/* RKO (27/09/26 10:15) — T5.21: grupo 0x02 = SEQ_CmdTSK, tareas desde el script: pedir otro script (del mismo fichero
 * con desplazamiento en línea, o por nombre, al principio o al final de la cola de tareas), mensajes entre tareas y
 * acceso a los registros/la tarea de otro script. La tarea creada va a r19 y r21. */
#define SEQ_RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)
#define SKIP_STRING(pc)                                                                              \
    for (;;) {                                                                                       \
        u32 w_ = SEQ_W(pc);                                                                          \
        if (!(w_ & 0xFF000000) || !(w_ & 0x00FF0000) || !(w_ & 0x0000FF00) || !(w_ & 0x000000FF)) { \
            break;                                                                                   \
        }                                                                                            \
        pc++;                                                                                        \
    }                                                                                                \
    pc++

#if defined(__MWERKS__)
extern u8 jumptable_8020E024[];
/* El C de abajo CASA, pero su tabla de salto (0x8020E024, alineada a 4) iría al .data de la TU, que MWCC alinea a 8:
 * el DOL se desplazaría. Asm hasta que toda la TU (y sus tablas) esté en C (T5.21). */
asm seqw* SEQ_CmdTSK(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xf
    bgt lbl_800A5678
    lis r5, jumptable_8020E024@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E024@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
lbl_800A5344:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r6, 0x8(r1)
    lwz r3, 0x24(r29)
    lwz r4, 0x0(r31)
    lwz r5, 0x0(r5)
    lwz r6, 0x0(r6)
    bl SEQ_ReqSetNext
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800A5678
lbl_800A5384:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r6, 0x8(r1)
    lwz r3, 0x24(r29)
    lwz r4, 0x0(r31)
    lwz r5, 0x0(r5)
    lwz r6, 0x0(r6)
    bl SEQ_ReqSetPrev
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800A5678
lbl_800A53C4:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, 0x8(r1)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl SEQ_ReqLoadNext
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800A53F4:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A5420
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A5420
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A5420
    clrlwi. r0, r3, 24
    beq lbl_800A5420
    addi r31, r31, 0x4
    b lbl_800A53F4
lbl_800A5420:
    addi r31, r31, 0x4
    b lbl_800A5678
lbl_800A5428:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, 0x8(r1)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl SEQ_ReqLoadPrev
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800A5458:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A5484
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A5484
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A5484
    clrlwi. r0, r3, 24
    beq lbl_800A5484
    addi r31, r31, 0x4
    b lbl_800A5458
lbl_800A5484:
    addi r31, r31, 0x4
    b lbl_800A5678
lbl_800A548C:
    lwz r29, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    lwz r5, 0x0(r29)
    bl SEQ_ReqLoadNext
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A5678
lbl_800A54D4:
    lwz r29, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    lwz r5, 0x0(r29)
    bl SEQ_ReqLoadPrev
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A5678
lbl_800A551C:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl TskSendMsg
    b lbl_800A5678
lbl_800A553C:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl TskExecFunc
    b lbl_800A5678
lbl_800A555C:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    lwz r0, 0x1c(r3)
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A5678
lbl_800A5584:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    lwz r0, 0x34(r3)
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A5678
lbl_800A55AC:
    lwz r3, 0x14(r29)
    addi r31, r31, 0x4
    lwz r0, 0x34(r3)
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A5678
lbl_800A55C4:
    lwz r0, 0x14(r29)
    addi r31, r31, 0x4
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A5678
lbl_800A55D8:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl TskSendMsgCnt
    b lbl_800A5678
lbl_800A5604:
    addi r31, r31, 0x4
    bl TskReciveMsg
    b lbl_800A5678
lbl_800A5610:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl TskSendMsgFunc
    b lbl_800A5678
lbl_800A563C:
    lwz r29, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    lwz r5, 0x0(r29)
    bl TskSendMsgTOT
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
lbl_800A5678:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
seqw* SEQ_CmdTSK(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    seqw* sp;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* subscript (script + desplazamiento en línea) al principio de la cola */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(GADDR(SEQ_ReqSetNext(DP(void, seq->script), SEQ_W(pc), A, B)));
        pc++;
        break;
    case 0x01: /* ídem, al final */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(GADDR(SEQ_ReqSetPrev(DP(void, seq->script), SEQ_W(pc), A, B)));
        pc++;
        break;
    case 0x02: /* script por nombre en línea */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(GA_RAW(SEQ_ReqLoadNext((char*)pc, A, B)));
        SKIP_STRING(pc);
        break;
    case 0x03:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(GA_RAW(SEQ_ReqLoadPrev((char*)pc, A, B)));
        SKIP_STRING(pc);
        break;
    case 0x04: /* script por nombre en un operando; arg de la pila */
        sp = DP(seqw, r->r[ST_SP]);
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(GA_RAW(SEQ_ReqLoadNext(DP(char, A), B, SEQ_W(sp))));
        r->r[ST_SP] += 4;
        break;
    case 0x05:
        sp = DP(seqw, r->r[ST_SP]);
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(GA_RAW(SEQ_ReqLoadPrev(DP(char, A), B, SEQ_W(sp))));
        r->r[ST_SP] += 4;
        break;
    case 0x06:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        TskSendMsg(A);
        break;
    case 0x07:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        TskExecFunc(DP(void, A));
        break;
    case 0x08: /* registros del script de la tarea a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SEQ_RES(GA_RAW(DP(_SEQ_TSK, A)->seq.reg));
        break;
    case 0x09: /* tarea dueña de los registros a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SEQ_RES(DP(SREG_T, A)->r[SG_TASK]);
        break;
    case 0x0A: /* tarea propia */
        pc++;
        SEQ_RES(DP(SREG_T, seq->reg)->r[SG_TASK]);
        break;
    case 0x0B: /* registros propios */
        pc++;
        SEQ_RES(GA_RAW(seq->reg));
        break;
    case 0x0C:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        TskSendMsgCnt(A, B);
        break;
    case 0x0D:
        pc++;
        TskReciveMsg();
        break;
    case 0x0E:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        TskSendMsgFunc(DP(void, A), B);
        break;
    case 0x0F:
        sp = DP(seqw, r->r[ST_SP]);
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        TskSendMsgTOT(A, B, SEQ_W(sp));
        r->r[ST_SP] += 4;
        break;
    }
    return pc;
}
#endif
