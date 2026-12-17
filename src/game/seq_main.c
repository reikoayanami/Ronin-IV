/* RKO (27/09/26 09:15) — T5.19: game/seq_main.c (0x800C8DB0-0x800C9DCC, G4NJDA, 17 funciones). Núcleo de la VM SEQ:
 * ejecución por frame de los hilos (SEQ_Exec), manejadores de mensaje y de fin (SEQ_Msg/SEQ_Exit), decodificación de
 * operandos (SEQ_RegCMD1/2, SEQ_RegGP), reserva y liberación de los hilos, y la tarea genérica SEQ_Task con sus
 * peticiones (SEQ_Req*). El modelo está en include/game/seq.h. C++ en el DOL. */
#include "game/game.h"
#include "game/seq.h"
#include "game/tcgseq.h"
#include "game/slib.h"
#include "game/sdk.h"
#include "game/tsk.h"

EXTERN_C_BEGIN
extern u8 lbl_80222EB0[];
extern u8 lbl_80222E70[];
extern u8 lbl_802231A8[];
extern u8 lbl_80222E64[];
EXTERN_C_END

#if defined(__MWERKS__)
/* tabla de opcodes (lbl_802103A0, .data de la TU): en el port se usa la del DOL cargado en RAM de consola */
seqw* SEQ_CmdSEQ1(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdSEQ2(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdTSK(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdREG(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdI(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdIC(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdIS(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdIL(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdF(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdP(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdIV(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdFV(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdFM(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdRGB(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdMEM(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdFILE(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdOBJ(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdPAUSE(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdPRT(_SEQ_T* seq, SREG_T* r, seqw* pc);
EXTERN_C_BEGIN
seqw* seq_opcode_group_10(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_12(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_13(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_14(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_16(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_17(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_18(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_1A(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_1B(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_1C(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_1D(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_1E(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_1F(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_20(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_21(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_22(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_23(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_24(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_25(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_26(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_27(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_28(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_29(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_2A(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_2B(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_2C(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_2D(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_2E(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_2F(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_30(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_31(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_32(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_33(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_34(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_36(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_37(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_38(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_39(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_3A(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_3B(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_3C(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_3D(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_3E(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_3F(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_40(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_41(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_42(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_43(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_44(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_46(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_47(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_48(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_49(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_4A(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_4B(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_4C(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_4D(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_50(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_55(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_56(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_5B(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_5C(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_61(_SEQ_T* seq, SREG_T* r, seqw* pc);
EXTERN_C_END

SeqCmd lbl_802103A0[101] = {
    SEQ_CmdSEQ1, SEQ_CmdSEQ2, SEQ_CmdTSK, SEQ_CmdREG,
    SEQ_CmdI, SEQ_CmdIC, SEQ_CmdIS, SEQ_CmdIL,
    SEQ_CmdF, SEQ_CmdP, SEQ_CmdIV, SEQ_CmdFV,
    SEQ_CmdFM, SEQ_CmdRGB, SEQ_CmdMEM, SEQ_CmdFILE,
    seq_opcode_group_10, SEQ_CmdOBJ, seq_opcode_group_12, seq_opcode_group_13,
    seq_opcode_group_14, SEQ_CmdPAUSE, seq_opcode_group_16, seq_opcode_group_17,
    seq_opcode_group_18, SEQ_CmdPRT, seq_opcode_group_1A, seq_opcode_group_1B,
    seq_opcode_group_1C, seq_opcode_group_1D, seq_opcode_group_1E, seq_opcode_group_1F,
    seq_opcode_group_20, seq_opcode_group_21, seq_opcode_group_22, seq_opcode_group_23,
    seq_opcode_group_24, seq_opcode_group_25, seq_opcode_group_26, seq_opcode_group_27,
    seq_opcode_group_28, seq_opcode_group_29, seq_opcode_group_2A, seq_opcode_group_2B,
    seq_opcode_group_2C, seq_opcode_group_2D, seq_opcode_group_2E, seq_opcode_group_2F,
    seq_opcode_group_30, seq_opcode_group_31, seq_opcode_group_32, seq_opcode_group_33,
    seq_opcode_group_34, NULL, seq_opcode_group_36, seq_opcode_group_37,
    seq_opcode_group_38, seq_opcode_group_39, seq_opcode_group_3A, seq_opcode_group_3B,
    seq_opcode_group_3C, seq_opcode_group_3D, seq_opcode_group_3E, seq_opcode_group_3F,
    seq_opcode_group_40, seq_opcode_group_41, seq_opcode_group_42, seq_opcode_group_43,
    seq_opcode_group_44, NULL, seq_opcode_group_46, seq_opcode_group_47,
    seq_opcode_group_48, seq_opcode_group_49, seq_opcode_group_4A, seq_opcode_group_4B,
    seq_opcode_group_4C, seq_opcode_group_4D, NULL, NULL,
    seq_opcode_group_50, NULL, NULL, NULL,
    NULL, seq_opcode_group_55, seq_opcode_group_56, NULL,
    NULL, NULL, NULL, seq_opcode_group_5B,
    seq_opcode_group_5C, NULL, NULL, NULL,
    NULL, seq_opcode_group_61, NULL, NULL,
    NULL,
};
#endif

seqw* SEQ_Exit(_SEQ_T* seq, int x) {
    seqw* pc;
    SREG_T* g = DP(SREG_T, seq->reg);
    SREG_T* r;

    g->r[SG_EVENT] = 0;
    if (g->r[SG_EVMASK] & 0x200) {
        g->r[SG_EVENT] = 0x200;
        DP(SREG_T, seq->reg)->r[SG_TID] = 0xFFFC0001;
        g = DP(SREG_T, seq->reg);
        r = g + 1;
        pc = DP(seqw, g->r[SG_EVPC]);
        if (pc != NULL) {
#if defined(GMEM_TARGET_PC)
            s32 sp0_ = r->r[ST_SP];   /* T5.49: guarda de pila del manejador (seq.h) */
            unsigned int hits0_ = gunimpl_any_hits;
            seqw* pc0_ = pc;
#endif
            do {
                pc = SEQ_CMD(seq, r, pc);
            } while (pc != NULL);
#if defined(GMEM_TARGET_PC)
            seq_handler_check(seq, r, pc0_, sp0_, hits0_);
#endif
        }
    }
    return pc;
}

int SEQ_Msg(_SEQ_T* seq, int x, unsigned int msg) {
    SREG_T* g = DP(SREG_T, seq->reg);
    SREG_T* r;
    seqw* pc;
    u32 tid;

    if (g->r[SG_FLAGS] & 0x10) {
        return 0;
    }
    g->r[SG_MSG] = msg;
    g->r[SG_EVENT] = 0;
    if (g->r[SG_EVMASK] & 0x100) {
        g->r[SG_EVENT] = 0x100;
        g = DP(SREG_T, seq->reg);
        r = g + 1;
        pc = DP(seqw, g->r[SG_EVPC]);
        if (pc != NULL) {
#if defined(GMEM_TARGET_PC)
            s32 sp0_ = r->r[ST_SP];   /* T5.49: guarda de pila del manejador (seq.h) */
            unsigned int hits0_ = gunimpl_any_hits;
            seqw* pc0_ = pc;
#endif
            tid = g->r[SG_TID];
            g->r[SG_TID] = 0xFFFD0001;
            do {
                pc = SEQ_CMD(seq, r, pc);
            } while (pc != NULL);
#if defined(GMEM_TARGET_PC)
            seq_handler_check(seq, r, pc0_, sp0_, hits0_);
#endif
            DP(SREG_T, seq->reg)->r[SG_TID] = tid;
            return 1;
        }
    }
    return 0;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.19): solo registros (el contador de vivos, el desplazamiento del hilo y su puntero). El DOL usa el asm original; el port, el C. */
asm int SEQ_Exec(_SEQ_T* seq, int x) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r27, r3
    li r28, 0x0
    lwz r4, 0x14(r3)
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    beq lbl_800C9054
    li r0, 0x0
    stw r0, 0xc(r4)
    lwz r0, 0x10(r4)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_800C8F94
    lwz r3, 0x20(r4)
    subi r0, r3, 0x1
    stw r0, 0x20(r4)
    lwz r0, 0x20(r4)
    cmpwi r0, 0x0
    bne lbl_800C8F94
    li r0, 0x400
    stw r0, 0xc(r4)
lbl_800C8F94:
    lwz r0, 0x10(r4)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_800C8FC0
    lwz r3, 0x24(r4)
    subi r0, r3, 0x1
    stw r0, 0x24(r4)
    lwz r0, 0x24(r4)
    cmpwi r0, 0x0
    bne lbl_800C8FC0
    li r0, 0x800
    stw r0, 0xc(r4)
lbl_800C8FC0:
    lwz r0, 0x10(r4)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800C8FEC
    lwz r3, 0x28(r4)
    subi r0, r3, 0x1
    stw r0, 0x28(r4)
    lwz r0, 0x28(r4)
    cmpwi r0, 0x0
    bne lbl_800C8FEC
    li r0, 0x1000
    stw r0, 0xc(r4)
lbl_800C8FEC:
    lis r4, 0xffff
    lwz r3, 0x14(r27)
    addi r0, r4, 0x1
    stw r0, 0x4(r3)
    lwz r3, 0x14(r27)
    lwz r0, 0xc(r3)
    addi r29, r3, 0x60
    cmpwi r0, 0x0
    beq lbl_800C9054
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    beq lbl_800C9054
    lis r3, lbl_802103A0@ha
    addi r26, r3, lbl_802103A0@l
lbl_800C9024:
    lwz r0, 0x0(r5)
    mr r3, r27
    mr r4, r29
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r26, r0
    mtctr r12
    bctrl
    mr. r5, r3
    bne lbl_800C9024
    lwz r3, 0x14(r27)
    li r0, 0x0
    stw r0, 0xc(r3)
lbl_800C9054:
    lwz r6, 0x14(r27)
    addi r29, r6, 0x60
    lwz r5, 0x64(r6)
    cmplwi r5, 0x0
    beq lbl_800C90A0
    lis r4, 0xfffe
    lis r3, lbl_802103A0@ha
    addi r0, r4, 0x1
    stw r0, 0x4(r6)
    addi r26, r3, lbl_802103A0@l
lbl_800C907C:
    lwz r0, 0x0(r5)
    mr r3, r27
    mr r4, r29
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r26, r0
    mtctr r12
    bctrl
    mr. r5, r3
    bne lbl_800C907C
lbl_800C90A0:
    li r29, 0x1
    li r31, 0x60
    b lbl_800C91B4
lbl_800C90AC:
    lwz r4, 0x14(r27)
    lwz r0, 0x8(r4)
    add r30, r4, r31
    clrlwi. r0, r0, 31
    beq lbl_800C90D8
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_800C90D8
    addi r28, r28, 0x1
    b lbl_800C9160
lbl_800C90D8:
    lwz r5, 0x58(r30)
    cmplwi r5, 0x0
    beq lbl_800C9160
    lwz r3, 0x0(r30)
    addi r28, r28, 0x1
    cmpwi r3, 0x0
    ble lbl_800C9110
    lwz r0, 0x2c(r4)
    subf r0, r0, r3
    stw r0, 0x0(r30)
    lwz r0, 0x0(r30)
    srawi r0, r0, 8
    addze. r0, r0
    bgt lbl_800C9160
lbl_800C9110:
    lwz r4, 0x14(r27)
    lis r3, lbl_802103A0@ha
    addi r26, r3, lbl_802103A0@l
    stw r29, 0x4(r4)
lbl_800C9120:
    lwz r0, 0x0(r5)
    mr r3, r27
    mr r4, r30
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r26, r0
    mtctr r12
    bctrl
    mr. r5, r3
    bne lbl_800C9158
    lwz r0, 0x58(r30)
    cmplwi r0, 0x0
    bne lbl_800C9160
    subi r28, r28, 0x1
    b lbl_800C9160
lbl_800C9158:
    stw r5, 0x58(r30)
    b lbl_800C9120
lbl_800C9160:
    cmpwi r29, 0x1
    beq lbl_800C91AC
    lwz r5, 0x4(r30)
    cmplwi r5, 0x0
    beq lbl_800C91AC
    lwz r4, 0x14(r27)
    subis r0, r29, 0x2
    lis r3, lbl_802103A0@ha
    stw r0, 0x4(r4)
    addi r26, r3, lbl_802103A0@l
lbl_800C9188:
    lwz r0, 0x0(r5)
    mr r3, r27
    mr r4, r30
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r26, r0
    mtctr r12
    bctrl
    mr. r5, r3
    bne lbl_800C9188
lbl_800C91AC:
    addi r31, r31, 0x60
    addi r29, r29, 0x1
lbl_800C91B4:
    lwz r0, 0x8(r27)
    cmpw r29, r0
    blt lbl_800C90AC
    lwz r5, 0x14(r27)
    mr r3, r28
    lwz r4, 0x1c(r5)
    addi r0, r4, 0x1
    stw r0, 0x1c(r5)
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
/* RKO (29/10/26 17:17) — T5.78 (P5): el r26 de la consola tal como lo deja la VM. El asm de SEQ_Exec guarda r26-r31 y, antes de
 * cada despacho (bctrl en 0x800C903C, 0x800C9094, 0x800C9138 y 0x800C91A0), pone r26 = lbl_802103A0 (la tabla de opcodes); al
 * volver lo restaura (lmw r26). SEQ_Msg, SEQ_Exit y fn_80106E90 despachan con la tabla en r30/r31 y no tocan r26, y TskExec,
 * TsksExec y main tampoco: fuera de SEQ_Exec vale lo que dejó __init_registers (0). Algunos callees leen r26 sin escribirlo
 * (fn_8005AF08: el anillo de escenarios empieza en el 7 si se llega por la VM y en el 1 por la tarea de los menús); este global
 * se lo da. Antes del primer despacho el asm no llama a nada, así que ponerlo al entrar es lo mismo. Solo en el port. */
u32 seq_exec_r26;

int SEQ_Exec(_SEQ_T* seq, int x) {
    int alive = 0;
    SREG_T* g = DP(SREG_T, seq->reg);
    SREG_T* r;
    seqw* pc;
    int i;
    int off;
    u32 r26_0 = seq_exec_r26;   /* el r26 del llamador (stmw r26 / lmw r26) */

    seq_exec_r26 = GADDR(lbl_802103A0);
    if (g->r[SG_EVMASK] != 0) {
        g->r[SG_EVENT] = 0;
        if (g->r[SG_EVMASK] & 0x400) {
            g->r[SG_TIMER0]--;
            if (g->r[SG_TIMER0] == 0) {
                g->r[SG_EVENT] = 0x400;
            }
        }
        if (g->r[SG_EVMASK] & 0x800) {
            g->r[SG_TIMER0 + 1]--;
            if (g->r[SG_TIMER0 + 1] == 0) {
                g->r[SG_EVENT] = 0x800;
            }
        }
        if (g->r[SG_EVMASK] & 0x1000) {
            g->r[SG_TIMER0 + 2]--;
            if (g->r[SG_TIMER0 + 2] == 0) {
                g->r[SG_EVENT] = 0x1000;
            }
        }
        DP(SREG_T, seq->reg)->r[SG_TID] = 0xFFFF0001;
        g = DP(SREG_T, seq->reg);
        r = g + 1;
        if (g->r[SG_EVENT] != 0 && (pc = DP(seqw, g->r[SG_EVPC])) != NULL) {
            s32 sp0_ = r->r[ST_SP];   /* T5.49: guarda de pila del manejador (seq.h) */
            unsigned int hits0_ = gunimpl_any_hits;
            seqw* pc0_ = pc;

            do {
                pc = SEQ_CMD(seq, r, pc);
            } while (pc != NULL);
            seq_handler_check(seq, r, pc0_, sp0_, hits0_);
            DP(SREG_T, seq->reg)->r[SG_EVENT] = 0;
        }
    }
    g = DP(SREG_T, seq->reg);
    r = g + 1;
    pc = DP(seqw, r->r[ST_HOOK]);
    if (pc != NULL) {
        s32 sp0_ = r->r[ST_SP];   /* T5.49: guarda de pila del manejador (seq.h) */
        unsigned int hits0_ = gunimpl_any_hits;
        seqw* pc0_ = pc;

        g->r[SG_TID] = 0xFFFE0001;
        do {
            pc = SEQ_CMD(seq, r, pc);
        } while (pc != NULL);
        seq_handler_check(seq, r, pc0_, sp0_, hits0_);
    }
    for (i = 1, off = sizeof(SREG_T); i < seq->nthreads; off += sizeof(SREG_T), i++) {
        g = DP(SREG_T, seq->reg);
        r = (SREG_T*)((u8*)g + off);
        if ((g->r[SG_FLAGS] & 1) && lbl_80222FB0.value != 0) {
            alive++;
        } else if ((pc = DP(seqw, r->r[ST_PC])) != NULL) {
            alive++;
            if (r->r[ST_WAIT] > 0) {
                r->r[ST_WAIT] = r->r[ST_WAIT] - g->r[SG_SPEED];
                if (r->r[ST_WAIT] / 256 > 0) {
                    goto hook;
                }
            }
            DP(SREG_T, seq->reg)->r[SG_TID] = i;
        next:
            pc = SEQ_CMD(seq, r, pc);
            if (pc == NULL) {
                if ((u32)r->r[ST_PC] == 0) {
                    alive--;
                }
            } else {
                r->r[ST_PC] = GADDR(pc);
                goto next;
            }
        }
    hook:
        if (i != 1 && (pc = DP(seqw, r->r[ST_HOOK])) != NULL) {
            s32 sp0_ = r->r[ST_SP];   /* T5.49: guarda de pila del manejador (seq.h) */
            unsigned int hits0_ = gunimpl_any_hits;
            seqw* pc0_ = pc;

            DP(SREG_T, seq->reg)->r[SG_TID] = i + 0xFFFE0000;
            do {
                pc = SEQ_CMD(seq, r, pc);
            } while (pc != NULL);
            seq_handler_check(seq, r, pc0_, sp0_, hits0_);
        }
    }
    DP(SREG_T, seq->reg)->r[SG_FRAME]++;
    seq_exec_r26 = r26_0;
    return alive;
}
#endif

int SEQ_Task(_SEQ_TSK* t, unsigned int msg) {
    _TCGCELLDATA* save;

    if (msg != 0) {
        save = GVP(_TCGCELLDATA, lbl_80277198);
        set_lpCTD(NULL);
        SEQ_Msg(&t->seq, t->arg, msg);
        set_lpCTD(save);
        if (msg & 1) {
            if (!(DP(SREG_T, t->seq.reg)->r[SG_FLAGS] & 8)) {
                t->state = SEQ_EXIT;
            }
            return 1;
        }
        return (msg >> 9) & 1;
    }
    save = GVP(_TCGCELLDATA, lbl_80277198);
    set_lpCTD(NULL);
    if (t->state != SEQ_EXIT && SEQ_Exec(&t->seq, t->arg) == 0) {
        t->state = SEQ_EXIT;
    }
    if (t->state == SEQ_EXIT) {
        SEQ_Exit(&t->seq, t->arg);
        SEQ_Free(&t->seq, t->arg);
        TskFree((void*)t);
    }
    set_lpCTD(save);
    return 0;
}

/* dos operandos: el descriptor del primero va en el byte 1 de la palabra del opcode y el del segundo en el byte 0
 * (o, si el primero lleva palabra de extensión, en el byte alto de la palabra siguiente) */
/* RKO (30/09/26 21:40) — T5.44b: [reg + imm] con imm negativo (0xFFFFFFFC = -4) da la vuelta en 32 bits como en la consola; con
 * aritmética de punteros del host sumaba 4 GB (lo encontró tools/ppcdiff.py). Todos los punteros de operando son de
 * consola (mapeo en identidad). */
#if defined(GMEM_TARGET_PC)
/* RKO (07/11/26 12:30) — T7.12b (A): con GA_RAW/GP_RAW (la misma vuelta en 32 bits, también con base variable; en identidad, igual que antes) */
static seqw* seq_ptr_add(seqw* p, u32 off) {
    return GP_RAW(seqw, GA_RAW(p) + off);
}
#define SEQ_PTR_ADD(p, off) seq_ptr_add((p), (off))
#else
#define SEQ_PTR_ADD(p, off) ((seqw*)((u8*)(p) + (off)))   /* la expresión del original (casa) */
#endif

unsigned int* SEQ_RegCMD2(_SEQ_T* seq, SREG_T* r, unsigned int** a, unsigned int** b, unsigned int* pc) {
    u32 d;
    u32 n;
    u32 w;
    u32 v;

    d = (u8)(SEQ_W(pc) >> 8);
    if (d & 0x40) {
        n = d & 0x3F;
        if ((int)n < 0x18) {
            *a = DP(seqw, r->r[n]);
        } else if ((int)n < 0x30) {
            *a = DP(seqw, SEQ_GREG(seq, n));
        } else {
            SEQ_RegGP(n, a, pc + 1);
        }
        *a = SEQ_PTR_ADD(*a, SEQ_W(pc + 1));
        pc += 2;
        d = SEQ_W(pc) >> 24;
    } else if (d & 0x80) {
        n = d & 0x3F;
        if ((int)n < 0x18) {
            *a = DP(seqw, r->r[n]);
        } else if ((int)n < 0x30) {
            *a = DP(seqw, SEQ_GREG(seq, n));
        } else {
            SEQ_RegGP(n, a, pc + 1);
        }
        w = SEQ_W(pc + 1);
        n = (u16)w;
        if ((int)n < 0x18) {
            v = r->r[n];
        } else {
            v = SEQ_GREG(seq, n);
        }
        v += (s32)w >> 16;
        *a = SEQ_PTR_ADD(*a, v);
        pc += 2;
        d = SEQ_W(pc) >> 24;
    } else if ((int)d < 0x18) {
        *a = SEQ_REGP(r, d);
        d = (u8)SEQ_W(pc);
    } else if ((int)d < 0x30) {
        *a = SEQ_REGP(DP(SREG_T, seq->reg), d - 0x18);
        d = (u8)SEQ_W(pc);
    } else {
        pc = SEQ_RegGP(d, a, pc);
        d = SEQ_W(pc + 1) >> 24;
        pc++;
    }

    if (d & 0x40) {
        n = d & 0x3F;
        if ((int)n < 0x18) {
            *b = DP(seqw, r->r[n]);
        } else if ((int)n < 0x30) {
            *b = DP(seqw, SEQ_GREG(seq, n));
        } else {
            SEQ_RegGP(n, b, pc + 1);
        }
        *b = SEQ_PTR_ADD(*b, SEQ_W(pc + 1));
        pc += 2;
    } else if (d & 0x80) {
        n = d & 0x3F;
        if ((int)n < 0x18) {
            *b = DP(seqw, r->r[n]);
        } else if ((int)n < 0x30) {
            *b = DP(seqw, SEQ_GREG(seq, n));
        } else {
            SEQ_RegGP(n, b, pc + 1);
        }
        w = SEQ_W(pc + 1);
        n = (u16)w;
        if ((int)n < 0x18) {
            v = r->r[n];
        } else {
            v = SEQ_GREG(seq, n);
        }
        v += (s32)w >> 16;
        *b = SEQ_PTR_ADD(*b, v);
        pc += 2;
    } else if ((int)d < 0x18) {
        pc += 1;
        *b = SEQ_REGP(r, d);
    } else if ((int)d < 0x30) {
        pc += 1;
        *b = SEQ_REGP(DP(SREG_T, seq->reg), d - 0x18);
    } else {
        pc = SEQ_RegGP(d, b, pc) + 1;
    }
    return pc;
}

/* un operando: descriptor en el byte 0 de la palabra del opcode */
unsigned int* SEQ_RegCMD1(_SEQ_T* seq, SREG_T* r, unsigned int** a, unsigned int* pc) {
    u32 d = (u8)SEQ_W(pc);
    u32 n;
    u32 w;
    u32 v;

    if (d & 0x40) {
        n = d & 0x3F;
        if ((int)n < 0x18) {
            *a = DP(seqw, r->r[n]);
        } else if ((int)n < 0x30) {
            *a = DP(seqw, SEQ_GREG(seq, n));
        } else {
            SEQ_RegGP(n, a, pc + 1);
        }
        *a = SEQ_PTR_ADD(*a, SEQ_W(pc + 1));
        pc += 2;
    } else if (d & 0x80) {
        n = d & 0x3F;
        if ((int)n < 0x18) {
            *a = DP(seqw, r->r[n]);
        } else if ((int)n < 0x30) {
            *a = DP(seqw, SEQ_GREG(seq, n));
        } else {
            SEQ_RegGP(n, a, pc + 1);
        }
        w = SEQ_W(pc + 1);
        n = (u16)w;
        if ((int)n < 0x18) {
            v = r->r[n];
        } else {
            v = SEQ_GREG(seq, n);
        }
        v += (s32)w >> 16;
        *a = SEQ_PTR_ADD(*a, v);
        pc += 2;
    } else if ((int)d < 0x18) {
        pc += 1;
        *a = SEQ_REGP(r, d);
    } else if ((int)d < 0x30) {
        pc += 1;
        *a = SEQ_REGP(DP(SREG_T, seq->reg), d - 0x18);
    } else {
        pc = SEQ_RegGP(d, a, pc) + 1;
    }
    return pc;
}

/* operandos especiales 0x30-0x3F: estructuras del juego, o un inmediato en la palabra siguiente */
unsigned int* SEQ_RegGP(int n, unsigned int** a, unsigned int* pc) {
    switch (n) {
    case 0x30:
        *a = (seqw*)&lbl_8022342C;
        break;
    case 0x32:
        *a = (seqw*)lbl_80222EB0;
        break;
    case 0x33:
        *a = (seqw*)lbl_80222E70;
        break;
    case 0x34:
        *a = (seqw*)lbl_802231A8;
        break;
    case 0x39:
        *a = (seqw*)lbl_802231E8;
        break;
    case 0x3A:
        *a = (seqw*)&lbl_802233A8;
        break;
    case 0x3B:
        *a = (seqw*)&lbl_80222FB0;
        break;
    case 0x3C:
        *a = (seqw*)&lbl_802261D8;
        break;
    case 0x3D:
        *a = (seqw*)lbl_80222E64;
        break;
    case 0x3E:
        *a = pc + 1;
        pc += 2;
        break;
    case 0x3F:
        pc += 1;
        *a = pc;
        break;
    }
    return pc;
}

void SEQ_PrintREG(_SEQ_T* seq, int x) {
}

void SEQ_PrintSEQ(_SEQ_T* seq, int x) {
}

void SEQ_Print(_SEQ_T* seq, char* s) {
    SREG_T* g = DP(SREG_T, seq->reg);

    if (g->r[SG_PRINT] <= 0 && (g->r[SG_FLAGS] & 4)) {
        GLIB_DPrintf(s);
    }
}

void SEQ_Free(_SEQ_T* seq, int x) {
    ObjEntry* obj = DP(ObjEntry, seq->obj);

    if (obj != NULL && !(obj->flags & 0x30000)) {
        DeleteObj(obj);
    }
    seq->obj = 0;
    seq->script = 0;
    if (seq->reg != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, seq->reg));
    }
    seq->reg = 0;
}

EXTERN_C_BEGIN
void SEQ_Setup(_SEQ_T* seq, int nthreads, int nglob, int nstack) {
    seq->nthreads = nthreads + 1;
    seq->nglob = nglob;
    seq->nstack = nstack;
    seq->size = seq->nglob + seq->nthreads * sizeof(SREG_T) / sizeof(u32) + seq->nstack * (seq->nthreads - 1);
    DP_SET(seq->reg, (SREG_T*)F_LoadMalloc(lbl_80222BA8, seq->size * sizeof(u32)));
    DP_SET(seq->glob, DP(u32, seq->reg) + seq->nthreads * sizeof(SREG_T) / sizeof(u32));
    DP_SET(seq->stack, DP(u32, seq->glob) + seq->nglob);
    memset(DP(void, seq->reg), 0, seq->nthreads * sizeof(SREG_T) / sizeof(u32) * sizeof(u32));
}

/* prepara los hilos del script `script + off`: pila de cada hilo, estado global y pc del hilo 1 */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.19): solo registros (t, seq y la cabecera). El DOL usa el asm original; el port, el C. */
asm void SEQ_Setup_Inner(_SEQ_TSK* t, void* script, ObjEntry* obj, int off) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    add r31, r4, r6
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    addi r30, r29, 0x8
    stw r4, 0x2c(r3)
    mr r3, r30
    stw r5, 0x28(r29)
    lwz r4, 0x0(r31)
    lwz r5, 0x4(r31)
    lwz r6, 0x8(r31)
    bl SEQ_Setup
    li r7, 0x1
    li r6, 0x60
    b lbl_800C9A50
lbl_800C9A24:
    lwz r4, 0x10(r30)
    subf r3, r7, r0
    addi r0, r6, 0x5c
    lwz r5, 0x1c(r30)
    mullw r4, r4, r3
    lwz r3, 0x14(r30)
    addi r6, r6, 0x60
    addi r7, r7, 0x1
    slwi r4, r4, 2
    add r4, r5, r4
    stwx r4, r3, r0
lbl_800C9A50:
    lwz r0, 0x8(r30)
    cmpw r7, r0
    blt lbl_800C9A24
    lwz r6, 0x14(r30)
    li r5, 0x15
    li r4, 0x0
    stw r4, 0x0(r6)
    slwi r3, r5, 2
    subfic r0, r5, 0x17
    stw r4, 0x4(r6)
    add r3, r6, r3
    stw r4, 0x8(r6)
    stw r4, 0xc(r6)
    stw r4, 0x10(r6)
    stw r4, 0x14(r6)
    stw r4, 0x18(r6)
    stw r4, 0x1c(r6)
    stw r4, 0x20(r6)
    stw r4, 0x24(r6)
    stw r4, 0x28(r6)
    stw r4, 0x2c(r6)
    stw r4, 0x30(r6)
    stw r4, 0x34(r6)
    stw r4, 0x38(r6)
    stw r4, 0x3c(r6)
    stw r4, 0x40(r6)
    stw r4, 0x44(r6)
    stw r4, 0x48(r6)
    stw r4, 0x4c(r6)
    stw r4, 0x50(r6)
    mtctr r0
    cmpwi r5, 0x17
    bge lbl_800C9AE0
lbl_800C9AD4:
    stw r4, 0x0(r3)
    addi r3, r3, 0x4
    bdnz lbl_800C9AD4
lbl_800C9AE0:
    stw r29, 0x34(r6)
    li r3, 0x100
    addi r0, r31, 0x10
    lwz r4, 0x0(r30)
    stw r4, 0x3c(r6)
    lwz r4, 0x8(r30)
    stw r4, 0x40(r6)
    lwz r4, 0xc(r30)
    stw r4, 0x44(r6)
    lwz r4, 0x10(r30)
    stw r4, 0x48(r6)
    lwz r4, 0x14(r30)
    stw r4, 0x4c(r6)
    lwz r4, 0x18(r30)
    stw r4, 0x50(r6)
    lwz r4, 0x1c(r30)
    stw r4, 0x54(r6)
    lwz r4, 0x20(r30)
    stw r4, 0x58(r6)
    lwz r4, 0x24(r30)
    stw r4, 0x5c(r6)
    stw r3, 0x2c(r6)
    lwz r3, 0x14(r30)
    stw r0, 0xb8(r3)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
void SEQ_Setup_Inner(_SEQ_TSK* t, void* script, ObjEntry* obj, int off) {
    SeqHeader* h = (SeqHeader*)((u8*)script + off);
    _SEQ_T* seq = &t->seq;
    SREG_T* g;
    int j;
    int i;

    DP_SET(t->seq.script, script);
    DP_SET(t->seq.obj, obj);
    SEQ_Setup(seq, h->nthreads, h->nglob, h->nstack);
    for (i = 1, j = sizeof(SREG_T); i < seq->nthreads; j += sizeof(SREG_T), i++) {
        ((SREG_T*)((u8*)DP(SREG_T, seq->reg) + j))->r[ST_SP] =
            GADDR(DP(u32, seq->stack) + seq->nstack * (seq->nthreads - i));
    }
    g = DP(SREG_T, seq->reg);
    for (i = 0; i < 0x17; i++) {
        g->r[i] = 0;
    }
    g->r[SG_TASK] = GADDR(t);
    g->r[SG_SEQ + 0] = seq->size;
    g->r[SG_SEQ + 1] = seq->nthreads;
    g->r[SG_SEQ + 2] = seq->nglob;
    g->r[SG_SEQ + 3] = seq->nstack;
    g->r[SG_SEQ + 4] = GA_RAW(seq->reg);
    g->r[SG_SEQ + 5] = GA_RAW(seq->glob);
    g->r[SG_SEQ + 6] = GA_RAW(seq->stack);
    g->r[SG_SEQ + 7] = GA_RAW(seq->obj);
    g->r[SG_SEQ + 8] = GA_RAW(seq->script);
    g->r[SG_SPEED] = 0x100;
    DP(SREG_T, seq->reg)[1].r[ST_PC] = GADDR(h + 1);
}
#endif
EXTERN_C_END

_SEQ_TSK* SEQ_ReqLoadNext(char* path, int prio, int arg) {
    _SEQ_TSK* t = (_SEQ_TSK*)TskSetNextMalloc(prio, GFNP(SEQ_Task), sizeof(_SEQ_TSK));
    ObjEntry* obj;

    if (t == NULL) {
        return NULL;
    }
    t->state = 0;
    t->arg = arg;
    obj = LoadObj(path, OBJ_SEQ);
    if (obj == NULL) {
        TskFree((void*)t);
        return NULL;
    }
    SEQ_Setup_Inner(t, DP(void, obj->seq), obj, 0);
    return t;
}

_SEQ_TSK* SEQ_ReqLoadPrev(char* path, int prio, int arg) {
    _SEQ_TSK* t = (_SEQ_TSK*)TskSetPrevMalloc(prio, GFNP(SEQ_Task), sizeof(_SEQ_TSK));
    ObjEntry* obj;

    if (t == NULL) {
        return NULL;
    }
    t->state = 0;
    t->arg = arg;
    obj = LoadObj(path, OBJ_SEQ);
    if (obj == NULL) {
        TskFree((void*)t);
        return NULL;
    }
    SEQ_Setup_Inner(t, DP(void, obj->seq), obj, 0);
    return t;
}

_SEQ_TSK* SEQ_ReqSetNext(void* script, int off, int prio, int arg) {
    _SEQ_TSK* t = (_SEQ_TSK*)TskSetNextMalloc(prio, GFNP(SEQ_Task), sizeof(_SEQ_TSK));

    if (t == NULL) {
        return NULL;
    }
    t->state = 0;
    t->arg = arg;
    SEQ_Setup_Inner(t, script, NULL, off);
    return t;
}

_SEQ_TSK* SEQ_ReqSetPrev(void* script, int off, int prio, int arg) {
    _SEQ_TSK* t = (_SEQ_TSK*)TskSetPrevMalloc(prio, GFNP(SEQ_Task), sizeof(_SEQ_TSK));

    if (t == NULL) {
        return NULL;
    }
    t->state = 0;
    t->arg = arg;
    SEQ_Setup_Inner(t, script, NULL, off);
    return t;
}
