/* RKO (27/09/26 09:52) — T5.19: game/seq_cmdtcg.c (0x80090DE0-0x80090EF8, G4NJDA; 1 función). TCGSEQ_Task: la tarea
 * de un script SEQ con celda TCG. Igual que SEQ_Task (seq_main.c), pero con su celda activa mientras corre la VM y
 * actualizando la celda tras cada frame. C++ en el DOL.
 * RKO (27/09/26 09:50) — T5.20: la TU llega a 0x800960B4 con los grupos de opcodes TCG 0x3E, 0x3A, 0x3C, 0x3B, 0x39,
 * 0x38 y 0x37 (celdas 2D de los menús). En el DOL van en su asm original (la TU casa entera; SG4JDA enlaza el asm por
 * el hook C2 de SCON4 en el grupo 0x3C). En el port, C solo de los subopcodes que ya pidió la frontera; el resto avisa
 * con SEQ_CASE_UNIMPL (el hilo cede). Se completan por frontera. */
#include "game/tcgseq.h"
#include "game/tsk.h"

int TCGSEQ_Task(_TCGSEQ_TASK* t, unsigned int msg) {
    _TCGCELLDATA* save;

    if (msg != 0) {
        save = GVP(_TCGCELLDATA, lbl_80277198);
        set_lpCTD(&t->cell);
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
    set_lpCTD(&t->cell);
    if (t->state != SEQ_EXIT && SEQ_Exec(&t->seq, t->arg) == 0) {
        t->state = SEQ_EXIT;
    }
    if (t->state == SEQ_EXIT) {
        SEQ_Exit(&t->seq, t->arg);
        SEQ_Free(&t->seq, t->arg);
        TCG_FreeCellData(&t->cell);
        TskFree((void*)t);
        return 0;
    }
    TCG_UpdateCellData(&t->seq);
    set_lpCTD(save);
    return 0;
}

EXTERN_C_BEGIN
#define RD(n) TCGRead((s32*)(pc + (n)))
#define CD() GVP(_TCGCELLDATA, lbl_80277198)
#define CELL(i) DP(TcgCell, CD()->cells)[i]
u32 get_random(void);


#if defined(__MWERKS__)
/* destinos de los `bl` del asm (declarados solo para MWCC) */
void memcpy();
extern u8 jumptable_8020CE90[];
extern u8 jumptable_8020CEB0[];
extern u8 jumptable_8020CEDC[];
extern u8 jumptable_8020CF64[];
extern s32 lbl_8027703C;
extern gf32 lbl_802793A0;
extern const gf32 lbl_802793A4;
extern gf32 lbl_802793A8;
extern gf32 lbl_802793AC;
extern gf32 lbl_802793B0;
extern gf32 lbl_802793B4;
extern gf32 lbl_802793B8;
extern gf64 lbl_802793C0;
extern gf32 lbl_802793C8;

asm seqw* seq_opcode_group_3E(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x7
    bgt lbl_80091224
    lis r6, jumptable_8020CE90@ha
    slwi r0, r0, 2
    addi r6, r6, jumptable_8020CE90@l
    lwzx r0, r6, r0
    mtctr r0
    bctr
    mr r6, r5
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r28, r3
    bl TCGRead2
    lwz r4, 0x10(r1)
    slwi r0, r3, 2
    lwz r3, lbl_80277198(r13)
    addi r5, r28, 0x4
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r3)
    stwx r4, r3, r0
    b lbl_80091224
    mr r6, r5
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r28, r3
    bl TCGRead2
    lwz r4, lbl_80277198(r13)
    slwi r0, r3, 2
    lwz r3, 0x10(r1)
    addi r5, r28, 0x4
    lwz r4, 0x0(r4)
    lwzx r0, r4, r0
    stw r0, 0x0(r3)
    b lbl_80091224
    mr r6, r5
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r28, r3
    bl TCGRead2
    lwz r4, 0x8(r1)
    slwi r0, r3, 2
    lwz r3, lbl_80277198(r13)
    addi r5, r28, 0x4
    lha r4, 0x0(r4)
    lwz r3, 0x0(r3)
    stwx r4, r3, r0
    b lbl_80091224
    mr r6, r5
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r28, r3
    bl TCGRead2
    lwz r4, lbl_80277198(r13)
    slwi r0, r3, 2
    lwz r3, 0x8(r1)
    addi r5, r28, 0x4
    lwz r4, 0x0(r4)
    lwzx r0, r4, r0
    sth r0, 0x0(r3)
    b lbl_80091224
    mr r6, r5
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r29, r3
    bl TCGRead2
    mr r28, r3
    addi r3, r29, 0x4
    bl TCGRead
    lwz r5, 0x10(r1)
    slwi r4, r3, 2
    lwz r3, lbl_80277198(r13)
    slwi r0, r28, 2
    lwz r6, 0x0(r5)
    addi r5, r29, 0x8
    lwz r3, 0x0(r3)
    lwzx r4, r6, r4
    stwx r4, r3, r0
    b lbl_80091224
    mr r7, r5
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    mr r28, r3
    bl TCGRead
    lwz r6, 0x10(r1)
    addi r5, r28, 0x4
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r6)
    add r0, r0, r3
    stw r0, 0x0(r4)
    b lbl_80091224
    mr r6, r5
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r29, r3
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x4
    bl TCGRead
    lwz r4, 0x10(r1)
    slwi r0, r3, 2
    addi r5, r29, 0x8
    lwz r3, 0x0(r4)
    stwx r28, r3, r0
    b lbl_80091224
    mr r6, r5
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r30, r3
    bl TCGRead2
    mr r31, r3
    addi r3, r30, 0x4
    bl TCGRead
    lwz r4, 0x10(r1)
    li r5, 0x0
    cmpw r5, r3
    lwz r0, 0x0(r4)
    bge lbl_80091220
    cmpwi r3, 0x8
    subi r7, r3, 0x8
    ble lbl_800911E4
    addi r6, r7, 0x7
    mr r4, r0
    srwi r6, r6, 3
    mtctr r6
    cmpwi r7, 0x0
    ble lbl_800911E4
lbl_80091118:
    lwz r6, lbl_80277198(r13)
    add r28, r31, r5
    addi r12, r28, 0x1
    lwz r8, 0x0(r4)
    lwz r7, 0x0(r6)
    slwi r6, r28, 2
    addi r11, r28, 0x2
    addi r10, r28, 0x3
    stwx r8, r7, r6
    addi r9, r28, 0x4
    addi r8, r28, 0x5
    addi r7, r28, 0x6
    lwz r29, lbl_80277198(r13)
    addi r6, r28, 0x7
    lwz r28, 0x4(r4)
    slwi r12, r12, 2
    lwz r29, 0x0(r29)
    slwi r11, r11, 2
    slwi r10, r10, 2
    slwi r9, r9, 2
    stwx r28, r29, r12
    slwi r8, r8, 2
    slwi r7, r7, 2
    slwi r6, r6, 2
    lwz r12, lbl_80277198(r13)
    addi r5, r5, 0x8
    lwz r29, 0x8(r4)
    lwz r12, 0x0(r12)
    stwx r29, r12, r11
    lwz r11, lbl_80277198(r13)
    lwz r12, 0xc(r4)
    lwz r11, 0x0(r11)
    stwx r12, r11, r10
    lwz r10, lbl_80277198(r13)
    lwz r11, 0x10(r4)
    lwz r10, 0x0(r10)
    stwx r11, r10, r9
    lwz r9, lbl_80277198(r13)
    lwz r10, 0x14(r4)
    lwz r9, 0x0(r9)
    stwx r10, r9, r8
    lwz r8, lbl_80277198(r13)
    lwz r9, 0x18(r4)
    lwz r8, 0x0(r8)
    stwx r9, r8, r7
    lwz r7, lbl_80277198(r13)
    lwz r8, 0x1c(r4)
    addi r4, r4, 0x20
    lwz r7, 0x0(r7)
    stwx r8, r7, r6
    bdnz lbl_80091118
lbl_800911E4:
    slwi r6, r5, 2
    subf r4, r5, r3
    add r6, r0, r6
    mtctr r4
    cmpw r5, r3
    bge lbl_80091220
lbl_800911FC:
    lwz r3, lbl_80277198(r13)
    add r0, r31, r5
    lwz r4, 0x0(r6)
    slwi r0, r0, 2
    lwz r3, 0x0(r3)
    addi r6, r6, 0x4
    addi r5, r5, 0x1
    stwx r4, r3, r0
    bdnz lbl_800911FC
lbl_80091220:
    addi r5, r30, 0x8
lbl_80091224:
    lwz r0, 0x34(r1)
    mr r3, r5
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm seqw* seq_opcode_group_3A(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r29, r5
    mr r28, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xa
    bgt lbl_80091B74
    lis r3, jumptable_8020CEB0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020CEB0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r3, r29, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r7, r27, 0xf4
    lwz r8, 0x14(r29)
    li r6, 0x1
    lwz r0, 0x8(r4)
    li r4, 0x0
    addi r29, r29, 0x18
    add r5, r0, r7
    stw r6, 0xa4(r5)
    lwz r5, lbl_80277198(r13)
    lwz r0, 0x8(r5)
    add r5, r0, r7
    stw r26, 0xb0(r5)
    lwz r5, lbl_80277198(r13)
    lwz r0, 0x8(r5)
    add r5, r0, r7
    stw r25, 0xb4(r5)
    lwz r5, lbl_80277198(r13)
    lwz r0, 0x8(r5)
    add r5, r0, r7
    stw r3, 0xac(r5)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r4, 0xa8(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r8, 0xbc(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    lwz r0, 0xc0(r3)
    stw r0, 0xb8(r3)
    b lbl_80091B74
    addi r3, r29, 0x4
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r6, r3, 0xf4
    lwz r7, 0x8(r29)
    li r5, 0x0
    lwz r0, 0x8(r4)
    addi r29, r29, 0xc
    add r3, r0, r6
    stw r5, 0xa4(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r6
    stw r7, 0xc0(r3)
    b lbl_80091B74
    addi r3, r29, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r7, r27, 0xf4
    lwz r8, 0x14(r29)
    li r6, 0x2
    lwz r0, 0x8(r4)
    li r4, 0x0
    addi r29, r29, 0x18
    add r5, r0, r7
    stw r6, 0xa4(r5)
    lwz r5, lbl_80277198(r13)
    lwz r0, 0x8(r5)
    add r5, r0, r7
    stw r26, 0xb0(r5)
    lwz r5, lbl_80277198(r13)
    lwz r0, 0x8(r5)
    add r5, r0, r7
    stw r25, 0xb4(r5)
    lwz r5, lbl_80277198(r13)
    lwz r0, 0x8(r5)
    add r5, r0, r7
    stw r3, 0xac(r5)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r4, 0xa8(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r8, 0xbc(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    lwz r0, 0xc0(r3)
    stw r0, 0xb8(r3)
    b lbl_80091B74
    addi r3, r29, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0xc
    bl TCGRead
    addi r0, r25, 0x1
    subf r0, r26, r0
    mulli r4, r26, 0xf4
    mtctr r0
    cmpw r26, r25
    bgt lbl_8009150C
lbl_8009146C:
    lwz r5, lbl_80277198(r13)
    addi r0, r4, 0xa4
    li r6, 0x1
    addi r9, r4, 0xb0
    lwz r5, 0x8(r5)
    li r12, 0x0
    addi r8, r4, 0xb4
    li r10, 0x100
    stwx r6, r5, r0
    addi r7, r4, 0xac
    addi r5, r4, 0xa8
    addi r0, r4, 0xc0
    lwz r11, lbl_80277198(r13)
    li r6, -0x100
    lwz r11, 0x8(r11)
    stwx r12, r11, r9
    lwz r9, lbl_80277198(r13)
    lwz r9, 0x8(r9)
    stwx r10, r9, r8
    lwz r8, lbl_80277198(r13)
    lwz r8, 0x8(r8)
    stwx r3, r8, r7
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r12, r7, r5
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r7, r5, r4
    lwz r5, 0xc0(r7)
    stw r5, 0xbc(r7)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    stwx r6, r5, r0
    lwz r5, lbl_80277198(r13)
    lwz r0, 0x8(r5)
    add r5, r0, r4
    addi r4, r4, 0xf4
    lwz r0, 0xc0(r5)
    stw r0, 0xb8(r5)
    bdnz lbl_8009146C
lbl_8009150C:
    addi r29, r29, 0x14
    b lbl_80091B74
    addi r3, r29, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0xc
    bl TCGRead
    addi r0, r25, 0x1
    subf r0, r26, r0
    mulli r4, r26, 0xf4
    mtctr r0
    cmpw r26, r25
    bgt lbl_800915D4
lbl_8009154C:
    lwz r5, lbl_80277198(r13)
    addi r0, r4, 0xa4
    li r6, 0x1
    addi r8, r4, 0xb0
    lwz r5, 0x8(r5)
    li r11, 0x0
    addi r7, r4, 0xb4
    li r9, 0x100
    stwx r6, r5, r0
    addi r6, r4, 0xac
    addi r5, r4, 0xa8
    addi r0, r4, 0xbc
    lwz r10, lbl_80277198(r13)
    lwz r10, 0x8(r10)
    stwx r11, r10, r8
    lwz r8, lbl_80277198(r13)
    lwz r8, 0x8(r8)
    stwx r9, r8, r7
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r3, r7, r6
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x8(r6)
    stwx r11, r6, r5
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r6, r5, r4
    addi r4, r4, 0xf4
    lwz r5, 0xc0(r6)
    stw r5, 0xb8(r6)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    stwx r11, r5, r0
    bdnz lbl_8009154C
lbl_800915D4:
    addi r29, r29, 0x14
    b lbl_80091B74
    addi r3, r29, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r31, r3
    addi r3, r29, 0x10
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x14
    bl TCGRead
    cmpw r26, r25
    addi r6, r25, 0x1
    mulli r4, r26, 0xf4
    lwz r5, 0x18(r29)
    subf r6, r26, r6
    bgt lbl_800917C4
    srwi. r0, r6, 1
    mtctr r0
    beq lbl_8009173C
lbl_80091638:
    lwz r7, lbl_80277198(r13)
    addi r26, r4, 0xa4
    li r0, 0x1
    addi r25, r4, 0xb0
    lwz r7, 0x8(r7)
    addi r12, r4, 0xb4
    addi r11, r4, 0xac
    addi r9, r4, 0xa8
    stwx r0, r7, r26
    li r10, 0x0
    addi r8, r4, 0xbc
    addi r26, r4, 0x198
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r31, r7, r25
    addi r25, r4, 0x1a4
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r30, r7, r12
    addi r12, r4, 0x1a8
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r3, r7, r11
    addi r11, r4, 0x1a0
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r10, r7, r9
    addi r9, r4, 0x19c
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r5, r7, r8
    addi r8, r4, 0x1b0
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    add r27, r7, r4
    addi r4, r4, 0xf4
    lwz r7, 0xc0(r27)
    stw r7, 0xb8(r27)
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r0, r7, r26
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r31, r7, r25
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r30, r7, r12
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r3, r7, r11
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r10, r7, r9
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r5, r7, r8
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    add r27, r7, r4
    addi r4, r4, 0xf4
    lwz r7, 0xc0(r27)
    stw r7, 0xb8(r27)
    bdnz lbl_80091638
    andi. r6, r6, 0x1
    beq lbl_800917C4
lbl_8009173C:
    mtctr r6
lbl_80091740:
    lwz r7, lbl_80277198(r13)
    addi r26, r4, 0xa4
    li r0, 0x1
    addi r25, r4, 0xb0
    lwz r7, 0x8(r7)
    addi r12, r4, 0xb4
    addi r11, r4, 0xac
    addi r9, r4, 0xa8
    stwx r0, r7, r26
    li r10, 0x0
    addi r8, r4, 0xbc
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r31, r7, r25
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r30, r7, r12
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r3, r7, r11
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r10, r7, r9
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    stwx r5, r7, r8
    lwz r7, lbl_80277198(r13)
    lwz r7, 0x8(r7)
    add r27, r7, r4
    addi r4, r4, 0xf4
    lwz r7, 0xc0(r27)
    stw r7, 0xb8(r27)
    bdnz lbl_80091740
lbl_800917C4:
    addi r29, r29, 0x1c
    b lbl_80091B74
    addi r3, r29, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0xc
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r7, r26, 0xf4
    lwz r6, 0x14(r28)
    li r5, 0x0
    lwz r4, 0x8(r4)
    slwi r0, r25, 2
    lwz r6, 0x5c(r6)
    add r4, r4, r7
    addi r29, r29, 0x10
    stw r5, 0xa4(r4)
    add r4, r6, r3
    lwz r3, lbl_80277198(r13)
    lwzx r4, r4, r0
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r4, 0xc0(r3)
    b lbl_80091B74
    addi r3, r29, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x10
    bl TCGRead
    mr r31, r3
    addi r3, r29, 0x14
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x18
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r0, r25, 0xf4
    lwz r6, 0x14(r28)
    li r7, 0x1
    lwz r4, 0x8(r4)
    li r5, 0x0
    lwz r8, 0x5c(r6)
    add r6, r4, r0
    slwi r4, r26, 2
    stw r7, 0xa4(r6)
    add r6, r8, r3
    addi r29, r29, 0x1c
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r27, 0xb0(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r30, 0xb4(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r31, 0xac(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r5, 0xa8(r3)
    lwz r3, lbl_80277198(r13)
    lwzx r4, r6, r4
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r4, 0xbc(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0xc0(r3)
    stw r0, 0xb8(r3)
    b lbl_80091B74
    addi r3, r29, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x8
    bl TCGRead
    cmpw r26, r3
    addi r3, r3, 0x1
    mulli r7, r26, 0xf4
    lwz r8, 0xc(r29)
    subf r3, r26, r3
    li r6, 0x0
    bgt lbl_80091A08
    srwi. r0, r3, 2
    mtctr r0
    beq lbl_800919DC
lbl_8009194C:
    lwz r4, lbl_80277198(r13)
    addi r5, r7, 0xa4
    addi r0, r7, 0xc0
    lwz r4, 0x8(r4)
    stwx r6, r4, r5
    addi r5, r7, 0x198
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r8, r4, r0
    addi r0, r7, 0x1b4
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r5
    addi r5, r7, 0x28c
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r8, r4, r0
    addi r0, r7, 0x2a8
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r5
    addi r5, r7, 0x380
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r8, r4, r0
    addi r0, r7, 0x39c
    addi r7, r7, 0x3d0
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r5
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r8, r4, r0
    bdnz lbl_8009194C
    andi. r3, r3, 0x3
    beq lbl_80091A08
lbl_800919DC:
    mtctr r3
lbl_800919E0:
    lwz r4, lbl_80277198(r13)
    addi r5, r7, 0xa4
    addi r0, r7, 0xc0
    addi r7, r7, 0xf4
    lwz r4, 0x8(r4)
    stwx r6, r4, r5
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r8, r4, r0
    bdnz lbl_800919E0
lbl_80091A08:
    addi r29, r29, 0x10
    b lbl_80091B74
    addi r3, r29, 0x4
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x10
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x14
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    slwi r0, r26, 8
    mulli r7, r30, 0xf4
    li r6, 0x0
    lwz r5, 0x8(r4)
    or r0, r3, r0
    slwi r4, r27, 16
    add r3, r5, r7
    stw r6, 0xa4(r3)
    slwi r5, r28, 24
    or r0, r4, r0
    addi r29, r29, 0x18
    lwz r3, lbl_80277198(r13)
    or r4, r5, r0
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r4, 0xc0(r3)
    b lbl_80091B74
    addi r3, r29, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r31, r3
    addi r3, r29, 0x10
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x14
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x18
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    slwi r4, r30, 8
    mulli r0, r26, 0xf4
    li r6, 0x1
    lwz r5, 0x8(r5)
    or r4, r28, r4
    li r9, 0x0
    add r5, r5, r0
    stw r6, 0xa4(r5)
    slwi r5, r31, 16
    or r4, r5, r4
    slwi r6, r27, 24
    lwz r8, lbl_80277198(r13)
    li r7, 0xff
    or r4, r6, r4
    addi r29, r29, 0x1c
    lwz r5, 0x8(r8)
    add r5, r5, r0
    stw r9, 0xb0(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r7, 0xb4(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r3, 0xac(r5)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r9, 0xa8(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r4, 0xbc(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0xc0(r3)
    stw r0, 0xb8(r3)
lbl_80091B74:
    mr r3, r29
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm seqw* seq_opcode_group_3C(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r29, r5
    mr r27, r3
    mr r28, r4
    addi r3, r29, 0x4
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x8
    bl TCGRead2
    lis r4, 0x8000
    mr r31, r3
    subi r0, r4, 0x100
    cmpw r30, r0
    blt lbl_80091BE4
    lwz r3, lbl_80277198(r13)
    slwi r0, r30, 2
    lwz r3, 0x0(r3)
    add r3, r3, r0
    lwz r30, 0x400(r3)
lbl_80091BE4:
    lwz r0, 0x0(r29)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0xe
    beq lbl_80091F0C
    bge lbl_80091C5C
    cmpwi r0, 0x6
    beq lbl_80091D58
    bge lbl_80091C30
    cmpwi r0, 0x2
    beq lbl_80091CE8
    bge lbl_80091C20
    cmpwi r0, 0x0
    beq lbl_80091CB8
    bge lbl_80091CCC
    b lbl_80092274
lbl_80091C20:
    cmpwi r0, 0x4
    beq lbl_80091D20
    bge lbl_80091D3C
    b lbl_80091D04
lbl_80091C30:
    cmpwi r0, 0xa
    beq lbl_80091DF4
    bge lbl_80091C4C
    cmpwi r0, 0x8
    beq lbl_80091D98
    bge lbl_80091DBC
    b lbl_80091D74
lbl_80091C4C:
    cmpwi r0, 0xc
    beq lbl_80091E34
    bge lbl_80091EC0
    b lbl_80091E18
lbl_80091C5C:
    cmpwi r0, 0x16
    beq lbl_80092114
    bge lbl_80091C94
    cmpwi r0, 0x12
    beq lbl_80091FD4
    bge lbl_80091C84
    cmpwi r0, 0x10
    beq lbl_80091F54
    bge lbl_80091F90
    b lbl_80091F38
lbl_80091C84:
    cmpwi r0, 0x14
    beq lbl_8009207C
    bge lbl_800920C8
    b lbl_8009202C
lbl_80091C94:
    cmpwi r0, 0x19
    beq lbl_800921E8
    bge lbl_80091CAC
    cmpwi r0, 0x18
    bge lbl_8009219C
    b lbl_80092160
lbl_80091CAC:
    cmpwi r0, 0x80
    beq lbl_8009222C
    b lbl_80092274
lbl_80091CB8:
    lwz r3, lbl_80277198(r13)
    slwi r0, r31, 2
    lwz r3, 0x0(r3)
    stwx r30, r3, r0
    b lbl_80092274
lbl_80091CCC:
    lwz r4, lbl_80277198(r13)
    slwi r3, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r3
    add r0, r0, r30
    stwx r0, r4, r3
    b lbl_80092274
lbl_80091CE8:
    lwz r4, lbl_80277198(r13)
    slwi r3, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r3
    subf r0, r30, r0
    stwx r0, r4, r3
    b lbl_80092274
lbl_80091D04:
    lwz r4, lbl_80277198(r13)
    slwi r3, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r3
    and r0, r0, r30
    stwx r0, r4, r3
    b lbl_80092274
lbl_80091D20:
    lwz r4, lbl_80277198(r13)
    slwi r3, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r3
    or r0, r0, r30
    stwx r0, r4, r3
    b lbl_80092274
lbl_80091D3C:
    lwz r4, lbl_80277198(r13)
    slwi r3, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r3
    mullw r0, r0, r30
    stwx r0, r4, r3
    b lbl_80092274
lbl_80091D58:
    lwz r4, lbl_80277198(r13)
    slwi r3, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r3
    divw r0, r0, r30
    stwx r0, r4, r3
    b lbl_80092274
lbl_80091D74:
    lwz r3, lbl_80277198(r13)
    slwi r4, r31, 2
    lwz r5, 0x0(r3)
    lwzx r3, r5, r4
    divw r0, r3, r30
    mullw r0, r0, r30
    subf r0, r0, r3
    stwx r0, r5, r4
    b lbl_80092274
lbl_80091D98:
    addi r3, r29, 0xc
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    add r0, r31, r3
    slwi r0, r0, 2
    addi r3, r29, 0x10
    lwz r4, 0x0(r4)
    stwx r30, r4, r0
    b lbl_80092278
lbl_80091DBC:
    addi r3, r29, 0x4
    bl TCGRead2
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    add r0, r31, r3
    slwi r4, r0, 2
    slwi r0, r27, 2
    lwz r5, 0x0(r5)
    addi r3, r29, 0x10
    lwzx r4, r5, r4
    stwx r4, r5, r0
    b lbl_80092278
lbl_80091DF4:
    bl get_random
    divw r5, r3, r30
    lwz r4, lbl_80277198(r13)
    slwi r0, r31, 2
    lwz r4, 0x0(r4)
    mullw r5, r5, r30
    subf r3, r5, r3
    stwx r3, r4, r0
    b lbl_80092274
lbl_80091E18:
    lwz r4, lbl_80277198(r13)
    slwi r3, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r3
    andc r0, r0, r30
    stwx r0, r4, r3
    b lbl_80092274
lbl_80091E34:
    addi r3, r29, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    slwi r5, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r5
    subf r0, r30, r0
    stwx r0, r4, r5
    lwz r0, 0x0(r29)
    clrlwi r0, r0, 16
    cmpwi r0, 0x1
    beq lbl_80091EA0
    bge lbl_80091EB8
    cmpwi r0, 0x0
    bge lbl_80091E80
    b lbl_80091EB8
lbl_80091E80:
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x0(r4)
    lwzx r0, r4, r5
    cmpw r0, r27
    bge lbl_80091EB8
    subi r0, r3, 0x1
    stwx r0, r4, r5
    b lbl_80091EB8
lbl_80091EA0:
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x0(r4)
    lwzx r0, r4, r5
    cmpw r0, r27
    bge lbl_80091EB8
    stwx r3, r4, r5
lbl_80091EB8:
    addi r3, r29, 0x14
    b lbl_80092278
lbl_80091EC0:
    addi r3, r29, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    slwi r5, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r5
    add r0, r0, r30
    stwx r0, r4, r5
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x0(r4)
    lwzx r0, r4, r5
    cmpw r0, r27
    blt lbl_80091F04
    stwx r3, r4, r5
lbl_80091F04:
    addi r3, r29, 0x14
    b lbl_80092278
lbl_80091F0C:
    addi r3, r29, 0xc
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    mullw r30, r30, r3
    slwi r4, r31, 2
    lwz r5, 0x0(r5)
    addi r3, r29, 0x10
    lwzx r0, r5, r4
    add r0, r0, r30
    stwx r0, r5, r4
    b lbl_80092278
lbl_80091F38:
    lwz r4, lbl_80277198(r13)
    slwi r3, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r3
    xor r0, r0, r30
    stwx r0, r4, r3
    b lbl_80092274
lbl_80091F54:
    addi r3, r29, 0x4
    bl TCGRead2
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    add r0, r28, r27
    slwi r0, r0, 2
    lwz r4, 0x0(r4)
    stwx r3, r4, r0
    addi r3, r29, 0x10
    b lbl_80092278
lbl_80091F90:
    addi r3, r29, 0x4
    bl TCGRead2
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead2
    lwz r5, lbl_80277198(r13)
    add r4, r28, r27
    slwi r0, r3, 2
    addi r3, r29, 0x10
    lwz r5, 0x0(r5)
    slwi r4, r4, 2
    lwzx r4, r5, r4
    stwx r4, r5, r0
    b lbl_80092278
lbl_80091FD4:
    addi r3, r29, 0x4
    bl TCGRead2
    mr r30, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    lwz r0, 0x54(r28)
    cmpwi r0, 0x0
    beq lbl_80092014
    lwz r4, lbl_80277198(r13)
    slwi r0, r30, 2
    lwz r4, 0x0(r4)
    stwx r3, r4, r0
    b lbl_80092024
lbl_80092014:
    lwz r3, lbl_80277198(r13)
    slwi r0, r30, 2
    lwz r3, 0x0(r3)
    stwx r27, r3, r0
lbl_80092024:
    addi r3, r29, 0x10
    b lbl_80092278
lbl_8009202C:
    addi r3, r29, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    slwi r5, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r5
    add r0, r0, r30
    stwx r0, r4, r5
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x0(r4)
    lwzx r0, r4, r5
    cmpw r0, r27
    blt lbl_80092074
    subi r0, r3, 0x1
    stwx r0, r4, r5
lbl_80092074:
    addi r3, r29, 0x14
    b lbl_80092278
lbl_8009207C:
    addi r3, r29, 0xc
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    slwi r5, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r5
    add r0, r0, r30
    stwx r0, r4, r5
    b lbl_800920AC
lbl_800920A0:
    lwzx r0, r5, r4
    subf r0, r3, r0
    stwx r0, r5, r4
lbl_800920AC:
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x0(r4)
    lwzx r0, r5, r4
    cmpw r0, r3
    bge lbl_800920A0
    addi r3, r29, 0x10
    b lbl_80092278
lbl_800920C8:
    addi r3, r29, 0xc
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    slwi r5, r31, 2
    lwz r4, 0x0(r4)
    lwzx r0, r4, r5
    subf r0, r30, r0
    stwx r0, r4, r5
    b lbl_800920F8
lbl_800920EC:
    lwzx r0, r5, r4
    add r0, r0, r3
    stwx r0, r5, r4
lbl_800920F8:
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x0(r4)
    lwzx r0, r5, r4
    cmpwi r0, 0x0
    blt lbl_800920EC
    addi r3, r29, 0x10
    b lbl_80092278
lbl_80092114:
    addi r3, r29, 0x4
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0xc
    bl TCGRead2
    lwz r6, 0x14(r27)
    slwi r5, r28, 2
    lwz r4, lbl_80277198(r13)
    slwi r0, r3, 2
    lwz r6, 0x5c(r6)
    add r5, r30, r5
    lwz r4, 0x0(r4)
    addi r3, r29, 0x10
    lwzx r5, r6, r5
    stwx r5, r4, r0
    b lbl_80092278
lbl_80092160:
    addi r3, r29, 0x4
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0xc
    bl TCGRead
    lwz r4, 0x14(r27)
    slwi r0, r28, 2
    add r0, r30, r0
    lwz r4, 0x5c(r4)
    stwx r3, r4, r0
    addi r3, r29, 0x10
    b lbl_80092278
lbl_8009219C:
    addi r3, r29, 0x4
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x10
    bl TCGRead2
    mullw r5, r30, r28
    lwz r4, lbl_80277198(r13)
    slwi r0, r3, 2
    lwz r4, 0x0(r4)
    addi r3, r29, 0x14
    add r5, r27, r5
    stwx r5, r4, r0
    b lbl_80092278
lbl_800921E8:
    addi r3, r29, 0x4
    bl TCGRead
    mr r31, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0xc
    bl TCGRead
    lwz r4, 0x14(r27)
    slwi r0, r30, 2
    add r0, r31, r0
    lwz r4, 0x5c(r4)
    lwzx r0, r4, r0
    subf r0, r3, r0
    addi r3, r29, 0x10
    stw r0, 0x54(r28)
    b lbl_80092278
lbl_8009222C:
    addi r3, r29, 0x4
    bl TCGRead2
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    slwi r4, r28, 2
    lwz r5, 0x0(r5)
    lwzx r0, r5, r4
    and r6, r27, r0
    slw r6, r6, r3
    addi r3, r29, 0x10
    or r0, r0, r6
    stwx r0, r5, r4
    b lbl_80092278
lbl_80092274:
    addi r3, r29, 0xc
lbl_80092278:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

/* El C de abajo CASA (objdiff 100 %), pero su switch genera la tabla de salto en el .data de la TU, y las tablas de
 * los grupos vecinos (aún en asm) siguen en el .data del DOL: el DOL se desplazaría. Se enlaza el asm hasta que la TU
 * entera esté en C (T5.20). */
extern u8 jumptable_8020CEDC[];
asm seqw* seq_opcode_group_3B(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r31, r5
    mr r30, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x21
    bgt lbl_800924CC
    lis r3, jumptable_8020CEDC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020CEDC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    cmpw r27, r3
    beq lbl_800924CC
    addi r3, r31, 0x10
    b lbl_800924DC
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    cmpw r27, r3
    bne lbl_800924CC
    addi r3, r31, 0x10
    b lbl_800924DC
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    cmpw r27, r3
    blt lbl_800924CC
    addi r3, r31, 0x10
    b lbl_800924DC
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    cmpw r27, r3
    ble lbl_800924CC
    addi r3, r31, 0x10
    b lbl_800924DC
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    cmpw r27, r3
    bgt lbl_800924CC
    addi r3, r31, 0x10
    b lbl_800924DC
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    cmpw r27, r3
    bge lbl_800924CC
    addi r3, r31, 0x10
    b lbl_800924DC
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    and. r0, r27, r3
    bne lbl_800924CC
    addi r3, r31, 0x10
    b lbl_800924DC
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    and. r0, r27, r3
    beq lbl_800924CC
    addi r3, r31, 0x10
    b lbl_800924DC
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    and r0, r27, r3
    cmpw r27, r0
    beq lbl_800924CC
    addi r3, r31, 0x10
    b lbl_800924DC
    addi r3, r31, 0x4
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x10
    bl TCGRead2
    cmpw r29, r28
    bne lbl_80092458
    lwz r4, lbl_80277198(r13)
    slwi r0, r3, 2
    lwz r3, 0x0(r4)
    stwx r27, r3, r0
lbl_80092458:
    addi r3, r31, 0x14
    b lbl_800924DC
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x10
    bl TCGRead
    mr r30, r3
    addi r3, r31, 0x14
    bl TCGRead2
    cmpw r27, r28
    bne lbl_800924B4
    lwz r4, lbl_80277198(r13)
    slwi r0, r3, 2
    lwz r3, 0x0(r4)
    stwx r29, r3, r0
    b lbl_800924C4
lbl_800924B4:
    lwz r4, lbl_80277198(r13)
    slwi r0, r3, 2
    lwz r3, 0x0(r4)
    stwx r30, r3, r0
lbl_800924C4:
    addi r3, r31, 0x18
    b lbl_800924DC
lbl_800924CC:
    lwz r3, 0x14(r30)
    lwz r0, 0x4(r31)
    lwz r3, 0x5c(r3)
    add r3, r3, r0
lbl_800924DC:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}


asm seqw* seq_opcode_group_39(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stmw r25, 0x54(r1)
    mr r31, r5
    mr r27, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x80
    bgt lbl_8009430C
    lis r5, jumptable_8020CF64@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020CF64@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x10
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r4, 0xffe2
    mulli r0, r25, 0xf4
    li r6, 0x0
    lwz r5, 0x8(r5)
    subi r4, r4, 0xf
    add r5, r5, r0
    stw r27, 0x98(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r27, 0x9c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r27, 0x88(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r27, 0x8c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r26, 0x90(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r26, 0x94(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r6, 0x78(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r6, 0x7c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r3, 0x80(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r3, 0x84(r5)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r5, r3, r0
    lwz r3, 0x20(r5)
    and r3, r3, r4
    stw r3, 0x20(r5)
    lwz r3, 0x0(r31)
    clrlwi r3, r3, 16
    cmpwi r3, 0x1
    beq lbl_8009266C
    bge lbl_80092644
    cmpwi r3, 0x0
    bge lbl_80092650
    b lbl_800926A0
lbl_80092644:
    cmpwi r3, 0x3
    bge lbl_800926A0
    b lbl_80092688
lbl_80092650:
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0x20(r3)
    ori r0, r0, 0x2
    stw r0, 0x20(r3)
    b lbl_800926A0
lbl_8009266C:
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0x20(r3)
    oris r0, r0, 0x4
    stw r0, 0x20(r3)
    b lbl_800926A0
lbl_80092688:
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0x20(r3)
    oris r0, r0, 0x8
    stw r0, 0x20(r3)
lbl_800926A0:
    addi r31, r31, 0x14
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x10
    bl TCGRead
    lwz r6, lbl_80277198(r13)
    lis r4, 0xffe2
    mulli r7, r27, 0xf4
    li r5, 0x0
    lwz r6, 0x8(r6)
    subi r0, r4, 0xb
    addi r31, r31, 0x14
    add r4, r6, r7
    stw r26, 0x88(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r7
    stw r25, 0x90(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r7
    stw r5, 0x78(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r7
    stw r3, 0x80(r4)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r7
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    lwz r0, 0x20(r3)
    ori r0, r0, 0x4
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x10
    bl TCGRead
    lwz r6, lbl_80277198(r13)
    lis r4, 0xffe2
    mulli r7, r27, 0xf4
    li r5, 0x0
    lwz r6, 0x8(r6)
    subi r0, r4, 0x7
    addi r31, r31, 0x14
    add r4, r6, r7
    stw r26, 0x8c(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r7
    stw r25, 0x94(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r7
    stw r5, 0x7c(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r7
    stw r3, 0x84(r4)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r7
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    lwz r0, 0x20(r3)
    ori r0, r0, 0x8
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    lis r6, 0x4330
    xoris r0, r25, 0x8000
    stw r0, 0x14(r1)
    xoris r4, r3, 0x8000
    lis r3, 0xffff
    lwz r5, lbl_80277198(r13)
    stw r6, 0x10(r1)
    addi r0, r3, 0xfef
    lfd f1, lbl_802793C0(r2)
    mulli r7, r26, 0xf4
    lfd f0, 0x10(r1)
    addi r31, r31, 0x10
    lwz r3, 0x8(r5)
    fsubs f0, f0, f1
    stw r4, 0x1c(r1)
    add r3, r3, r7
    stw r6, 0x18(r1)
    stfs f0, 0x64(r3)
    lfd f0, 0x18(r1)
    lwz r3, lbl_80277198(r13)
    fsubs f0, f0, f1
    lwz r3, 0x8(r3)
    add r3, r3, r7
    stfs f0, 0x68(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r7
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    lwz r0, 0x20(r3)
    ori r0, r0, 0x10
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r25, 0xf4
    addi r31, r31, 0xc
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r3, 0x14(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    mulli r4, r25, 0xf4
    lwz r3, lbl_80277198(r13)
    addi r31, r31, 0xc
    stw r0, 0x18(r1)
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x18(r1)
    lwz r0, 0x8(r3)
    fsubs f0, f0, f1
    add r3, r0, r4
    stfs f0, 0x68(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r4
    lwz r0, 0x20(r3)
    ori r0, r0, 0x10
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r25, 0xf4
    li r0, -0x881
    lwz r4, 0x8(r4)
    addi r31, r31, 0xc
    add r4, r4, r5
    stw r3, 0xa0(r4)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r5
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x40
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r25, 0xf4
    li r0, -0x841
    lwz r4, 0x8(r4)
    addi r31, r31, 0xc
    add r4, r4, r5
    stw r3, 0xa0(r4)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r5
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x80
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x10
    bl TCGRead
    lis r5, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x24(r1)
    xoris r6, r26, 0x8000
    lwz r4, lbl_80277198(r13)
    xoris r0, r25, 0x8000
    stw r5, 0x20(r1)
    mulli r26, r27, 0xf4
    lfd f3, lbl_802793C0(r2)
    addi r3, r31, 0x14
    lfd f0, 0x20(r1)
    stw r6, 0x1c(r1)
    fsubs f1, f0, f3
    lfs f0, lbl_802793A0(r2)
    stw r5, 0x18(r1)
    lwz r4, 0x8(r4)
    lfd f2, 0x18(r1)
    fdivs f4, f1, f0
    add r4, r4, r26
    stw r0, 0x14(r1)
    stw r5, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f1, f2, f3
    fsubs f0, f0, f3
    stfs f1, 0xcc(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stfs f0, 0xd0(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stfs f4, 0xe4(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stfs f4, 0xe8(r4)
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x18
    bl TCGRead
    lis r5, 0x4330
    xoris r0, r25, 0x8000
    stw r0, 0x2c(r1)
    xoris r0, r3, 0x8000
    lwz r4, lbl_80277198(r13)
    addi r3, r31, 0x1c
    stw r5, 0x28(r1)
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x28(r1)
    lwz r4, 0x8(r4)
    fsubs f0, f0, f1
    stw r0, 0x34(r1)
    add r4, r4, r26
    stw r5, 0x30(r1)
    stfs f0, 0xd4(r4)
    lfd f0, 0x30(r1)
    lwz r4, lbl_80277198(r13)
    fsubs f0, f0, f1
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stfs f0, 0xd8(r4)
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x20
    bl TCGRead
    lis r4, 0x4330
    xoris r0, r25, 0x8000
    stw r0, 0x3c(r1)
    xoris r0, r3, 0x8000
    lwz r3, lbl_80277198(r13)
    addi r31, r31, 0x24
    stw r4, 0x38(r1)
    lfd f2, lbl_802793C0(r2)
    lfd f0, 0x38(r1)
    lwz r3, 0x8(r3)
    fsubs f1, f0, f2
    stw r0, 0x44(r1)
    add r3, r3, r26
    lfs f0, lbl_802793A4(r2)
    stw r4, 0x40(r1)
    stfs f1, 0xdc(r3)
    lfd f1, 0x40(r1)
    lwz r3, lbl_80277198(r13)
    fsubs f1, f1, f2
    lwz r0, 0x8(r3)
    add r3, r0, r26
    stfs f1, 0xe0(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r26
    stfs f0, 0xc4(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r26
    stfs f0, 0xc8(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r26
    lwz r0, 0x20(r3)
    rlwinm r0, r0, 0, 23, 20
    stw r0, 0x20(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r26
    lwz r0, 0x20(r3)
    ori r0, r0, 0x100
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x10
    bl TCGRead
    lis r5, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x34(r1)
    xoris r6, r26, 0x8000
    lwz r4, lbl_80277198(r13)
    xoris r0, r25, 0x8000
    stw r5, 0x30(r1)
    mulli r26, r27, 0xf4
    lfd f3, lbl_802793C0(r2)
    addi r3, r31, 0x14
    lfd f0, 0x30(r1)
    stw r6, 0x44(r1)
    fsubs f1, f0, f3
    lfs f0, lbl_802793A0(r2)
    stw r5, 0x40(r1)
    lwz r4, 0x8(r4)
    lfd f2, 0x40(r1)
    fdivs f4, f1, f0
    add r4, r4, r26
    stw r0, 0x3c(r1)
    stw r5, 0x38(r1)
    lfd f0, 0x38(r1)
    fsubs f1, f2, f3
    fsubs f0, f0, f3
    stfs f1, 0xcc(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stfs f0, 0xd0(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stfs f4, 0xe4(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stfs f4, 0xe8(r4)
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x18
    bl TCGRead
    lis r5, 0x4330
    xoris r0, r25, 0x8000
    stw r0, 0x2c(r1)
    xoris r0, r3, 0x8000
    lwz r4, lbl_80277198(r13)
    addi r3, r31, 0x1c
    stw r5, 0x28(r1)
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x28(r1)
    lwz r4, 0x8(r4)
    fsubs f0, f0, f1
    stw r0, 0x24(r1)
    add r4, r4, r26
    stw r5, 0x20(r1)
    stfs f0, 0xd4(r4)
    lfd f0, 0x20(r1)
    lwz r4, lbl_80277198(r13)
    fsubs f0, f0, f1
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stfs f0, 0xd8(r4)
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x20
    bl TCGRead
    lis r5, 0x4330
    xoris r0, r25, 0x8000
    stw r0, 0x1c(r1)
    xoris r3, r3, 0x8000
    lwz r4, lbl_80277198(r13)
    li r0, -0x501
    stw r5, 0x18(r1)
    addi r31, r31, 0x24
    lfd f2, lbl_802793C0(r2)
    lfd f0, 0x18(r1)
    lwz r4, 0x8(r4)
    fsubs f1, f0, f2
    stw r3, 0x14(r1)
    add r3, r4, r26
    lfs f0, lbl_802793A4(r2)
    stw r5, 0x10(r1)
    stfs f1, 0xdc(r3)
    lfd f1, 0x10(r1)
    lwz r3, lbl_80277198(r13)
    fsubs f1, f1, f2
    lwz r3, 0x8(r3)
    add r3, r3, r26
    stfs f1, 0xe0(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r26
    stfs f0, 0xc4(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r26
    stfs f0, 0xc8(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r26
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r26
    lwz r0, 0x20(r3)
    ori r0, r0, 0x200
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x10
    bl TCGRead
    lis r5, 0x4330
    xoris r0, r25, 0x8000
    stw r0, 0x3c(r1)
    xoris r0, r3, 0x8000
    xoris r6, r26, 0x8000
    lwz r4, lbl_80277198(r13)
    stw r5, 0x38(r1)
    mulli r26, r27, 0xf4
    lfd f3, lbl_802793C0(r2)
    addi r3, r31, 0x14
    lfd f1, 0x38(r1)
    lfs f0, lbl_802793A0(r2)
    fsubs f1, f1, f3
    lwz r4, 0x8(r4)
    stw r6, 0x44(r1)
    add r4, r4, r26
    fdivs f1, f1, f0
    stw r5, 0x40(r1)
    lfd f2, 0x40(r1)
    stw r0, 0x34(r1)
    stw r5, 0x30(r1)
    lfd f0, 0x30(r1)
    fsubs f2, f2, f3
    fsubs f0, f0, f3
    stfs f2, 0xcc(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stfs f1, 0xe4(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stfs f0, 0xd4(r4)
    bl TCGRead
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    addi r31, r31, 0x18
    lwz r3, lbl_80277198(r13)
    stw r0, 0x28(r1)
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x28(r1)
    lwz r0, 0x8(r3)
    fsubs f1, f0, f1
    lfs f0, lbl_802793A4(r2)
    add r3, r0, r26
    stfs f1, 0xdc(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r26
    stfs f0, 0xc4(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r26
    stfs f0, 0xc8(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r26
    lwz r0, 0x20(r3)
    rlwinm r0, r0, 0, 24, 21
    stw r0, 0x20(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r26
    lwz r0, 0x20(r3)
    ori r0, r0, 0x400
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r26, 0xf4
    addi r31, r31, 0x10
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r25, 0x14(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r3, 0xec(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x10
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r27, 0xf4
    addi r31, r31, 0x14
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r26, 0x14(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r25, 0xec(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r3, 0xf0(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r25, 0xf4
    addi r31, r31, 0xc
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r3, 0xa0(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    rlwinm r0, r0, 0, 26, 23
    stw r0, 0x20(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x800
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead2
    lwz r4, lbl_80277198(r13)
    mulli r5, r26, 0xf4
    addi r31, r31, 0x10
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r25, 0x14(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r3, 0xec(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    xoris r4, r25, 0x8000
    lis r0, 0x4330
    stw r4, 0x44(r1)
    mulli r7, r26, 0xf4
    lwz r4, 0x8(r5)
    stw r0, 0x40(r1)
    lfd f1, lbl_802793C0(r2)
    add r4, r4, r7
    lfd f0, 0x40(r1)
    lfs f2, 0x64(r4)
    fsubs f3, f0, f1
    lfs f1, lbl_802793A8(r2)
    stfs f2, 0x68(r4)
    lfs f0, lbl_802793AC(r2)
    b lbl_80093144
lbl_80093140:
    fadds f3, f3, f1
lbl_80093144:
    fcmpo cr0, f3, f0
    blt lbl_80093140
    lfs f0, lbl_802793A8(r2)
    b lbl_80093158
lbl_80093154:
    fsubs f3, f3, f0
lbl_80093158:
    fcmpo cr0, f3, f0
    bgt lbl_80093154
    lwz r6, lbl_80277198(r13)
    lis r4, 0xffff
    addi r0, r4, 0x1fef
    li r5, 0x0
    lwz r6, 0x8(r6)
    addi r31, r31, 0x10
    add r4, r6, r7
    stfs f3, 0x6c(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r7
    stw r3, 0x74(r4)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r7
    stw r5, 0x70(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r7
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    lwz r0, 0x20(r3)
    ori r0, r0, 0x1000
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    xoris r4, r25, 0x8000
    lis r0, 0x4330
    stw r4, 0x44(r1)
    mulli r7, r26, 0xf4
    lwz r4, 0x8(r5)
    stw r0, 0x40(r1)
    lfd f1, lbl_802793C0(r2)
    add r4, r4, r7
    lfd f0, 0x40(r1)
    lfs f2, 0x64(r4)
    fsubs f3, f0, f1
    lfs f1, lbl_802793A8(r2)
    stfs f2, 0x68(r4)
    lfs f0, lbl_802793AC(r2)
    b lbl_80093238
lbl_80093234:
    fadds f3, f3, f1
lbl_80093238:
    fcmpo cr0, f3, f0
    blt lbl_80093234
    lfs f0, lbl_802793A8(r2)
    b lbl_8009324C
lbl_80093248:
    fsubs f3, f3, f0
lbl_8009324C:
    fcmpo cr0, f3, f0
    bgt lbl_80093248
    lwz r6, lbl_80277198(r13)
    lis r4, 0xffff
    addi r0, r4, 0x2fef
    li r5, 0x0
    lwz r6, 0x8(r6)
    addi r31, r31, 0x10
    add r4, r6, r7
    stfs f3, 0x6c(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r7
    stw r3, 0x74(r4)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r7
    stw r5, 0x70(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r7
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    lwz r0, 0x20(r3)
    ori r0, r0, 0x2000
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    xoris r4, r25, 0x8000
    lis r0, 0x4330
    stw r4, 0x44(r1)
    mulli r7, r26, 0xf4
    lwz r4, 0x8(r5)
    stw r0, 0x40(r1)
    lfd f1, lbl_802793C0(r2)
    add r4, r4, r7
    lfd f0, 0x40(r1)
    lfs f2, 0x64(r4)
    fsubs f3, f0, f1
    lfs f1, lbl_802793A8(r2)
    stfs f2, 0x68(r4)
    lfs f0, lbl_802793AC(r2)
    b lbl_8009332C
lbl_80093328:
    fadds f3, f3, f1
lbl_8009332C:
    fcmpo cr0, f3, f0
    blt lbl_80093328
    lfs f0, lbl_802793A8(r2)
    b lbl_80093340
lbl_8009333C:
    fsubs f3, f3, f0
lbl_80093340:
    fcmpo cr0, f3, f0
    bgt lbl_8009333C
    lwz r6, lbl_80277198(r13)
    lis r4, 0xffff
    addi r0, r4, 0x4fef
    li r5, 0x0
    lwz r6, 0x8(r6)
    addi r31, r31, 0x10
    add r4, r6, r7
    stfs f3, 0x6c(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r7
    stw r3, 0x74(r4)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r7
    stw r5, 0x70(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r7
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    lwz r0, 0x20(r3)
    ori r0, r0, 0x4000
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x44(r1)
    mulli r5, r25, 0xf4
    lwz r3, lbl_80277198(r13)
    li r4, 0x0
    stw r0, 0x40(r1)
    li r0, -0x7011
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x40(r1)
    addi r31, r31, 0xc
    lwz r3, 0x8(r3)
    fsubs f1, f0, f1
    lfs f0, lbl_802793A4(r2)
    add r3, r3, r5
    stfs f1, 0x64(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r5
    stfs f0, 0x68(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r5
    stfs f0, 0x6c(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r5
    stw r4, 0x74(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r5
    stw r4, 0x70(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r5
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x8000
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x10
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r26, r26, 0xf4
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r27, 0x14(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    lwz r0, 0x20(r4)
    ori r0, r0, 0x20
    stw r0, 0x20(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r25, 0xec(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r3, 0xf0(r4)
    addi r3, r31, 0x14
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x18
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x1c
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    addi r31, r31, 0x20
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r27, 0x70(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r25, 0x74(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r3, 0xa0(r4)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x10
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r26, r26, 0xf4
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r27, 0x14(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    lwz r0, 0x20(r4)
    ori r0, r0, 0x20
    stw r0, 0x20(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r25, 0xec(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r3, 0xf0(r4)
    addi r3, r31, 0x14
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x18
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x1c
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    addi r31, r31, 0x20
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r27, 0x70(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r25, 0x74(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r26
    stw r3, 0xa0(r4)
    b lbl_8009430C
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r26, r3
    bl TCGRead
    mr r25, r3
    addi r3, r26, 0x4
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r25, 0xf4
    addi r31, r26, 0x8
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r3, 0x14(r4)
    lwz r3, lbl_80277198(r13)
    lwz r4, 0x8(r1)
    lwz r0, 0x8(r3)
    lwz r4, 0x0(r4)
    add r3, r0, r5
    stw r4, 0xa0(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r6, r26, 0xf4
    addi r31, r31, 0x10
    lwz r0, 0x8(r4)
    add r4, r0, r6
    stw r25, 0x14(r4)
    lwz r5, 0x14(r27)
    lwz r4, lbl_80277198(r13)
    lwz r5, 0x5c(r5)
    lwz r0, 0x8(r4)
    add r4, r5, r3
    add r3, r0, r6
    stw r4, 0xa0(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r6
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r4, 0xffe2
    mulli r6, r26, 0xf4
    addi r31, r31, 0x10
    lwz r5, 0x8(r5)
    subi r0, r4, 0xf
    add r4, r5, r6
    stw r25, 0x98(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r6
    stw r3, 0x9c(r4)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r6
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    mulli r6, r3, 0xf4
    lis r4, 0xffff
    lfs f0, lbl_802793A4(r2)
    lwz r3, 0x8(r5)
    addi r31, r31, 0x8
    addi r0, r4, 0xfef
    add r3, r3, r6
    stfs f0, 0x68(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r6
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x44(r1)
    lis r3, 0xffff
    lwz r4, lbl_80277198(r13)
    mulli r5, r25, 0xf4
    stw r0, 0x40(r1)
    addi r0, r3, 0xfef
    lfd f1, lbl_802793C0(r2)
    addi r31, r31, 0xc
    lfd f0, 0x40(r1)
    lwz r3, 0x8(r4)
    fsubs f0, f0, f1
    add r3, r3, r5
    stfs f0, 0x68(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r5
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x10
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x10
    bl TCGRead
    lis r7, 0x4330
    xoris r0, r26, 0x8000
    stw r7, 0x40(r1)
    xoris r6, r3, 0x8000
    xoris r4, r25, 0x8000
    lfd f3, lbl_802793C0(r2)
    stw r0, 0x44(r1)
    lis r3, 0xffff
    lwz r5, lbl_80277198(r13)
    addi r0, r3, 0xfef
    lfd f0, 0x40(r1)
    mulli r8, r27, 0xf4
    stw r6, 0x3c(r1)
    addi r31, r31, 0x14
    fsubs f1, f0, f3
    lwz r3, 0x8(r5)
    stw r7, 0x38(r1)
    add r3, r3, r8
    lfd f0, 0x38(r1)
    stw r4, 0x34(r1)
    fsubs f0, f0, f3
    stw r7, 0x30(r1)
    fdivs f2, f1, f0
    lfd f1, 0x30(r1)
    stw r6, 0x2c(r1)
    stw r7, 0x28(r1)
    lfd f0, 0x28(r1)
    stfs f2, 0x64(r3)
    fsubs f1, f1, f3
    fsubs f0, f0, f3
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    fdivs f0, f1, f0
    add r3, r3, r8
    stfs f0, 0x68(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r8
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    lwz r0, 0x20(r3)
    ori r0, r0, 0x10
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x10
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r4, 0xffe2
    mulli r0, r25, 0xf4
    li r6, 0x0
    lwz r5, 0x8(r5)
    subi r4, r4, 0xf
    addi r31, r31, 0x14
    add r5, r5, r0
    stw r27, 0x98(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r27, 0x9c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r27, 0x88(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r27, 0x8c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r26, 0x90(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r26, 0x94(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r6, 0x78(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r6, 0x7c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r3, 0x80(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r3, 0x84(r5)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r5, r3, r0
    lwz r3, 0x20(r5)
    and r3, r3, r4
    stw r3, 0x20(r5)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0x20(r3)
    oris r0, r0, 0x2
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    xoris r6, r25, 0x8000
    lis r5, 0x4330
    lwz r4, lbl_80277198(r13)
    mulli r0, r26, 0xf4
    stw r6, 0x44(r1)
    lwz r4, 0x8(r4)
    stw r5, 0x40(r1)
    add r5, r4, r0
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x40(r1)
    lfs f2, 0x64(r5)
    fsubs f0, f0, f1
    fadds f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    cmpwi r4, 0x2d0
    blt lbl_80093AAC
    lfs f0, lbl_802793A8(r2)
    fsubs f0, f2, f0
    stfs f0, 0x64(r5)
lbl_80093AAC:
    lwz r6, lbl_80277198(r13)
    xoris r5, r25, 0x8000
    lis r4, 0x4330
    stw r5, 0x44(r1)
    lwz r5, 0x8(r6)
    stw r4, 0x40(r1)
    add r4, r5, r0
    lfd f1, lbl_802793C0(r2)
    lfs f2, 0x64(r4)
    lfd f0, 0x40(r1)
    stfs f2, 0x68(r4)
    fsubs f3, f0, f1
    lfs f1, lbl_802793A8(r2)
    lwz r4, lbl_80277198(r13)
    lfs f0, lbl_802793AC(r2)
    lwz r5, 0x8(r4)
    add r4, r5, r0
    lfs f2, 0x64(r4)
    fadds f2, f3, f2
    b lbl_80093B00
lbl_80093AFC:
    fadds f2, f2, f1
lbl_80093B00:
    fcmpo cr0, f2, f0
    blt lbl_80093AFC
    lfs f0, lbl_802793A8(r2)
    b lbl_80093B14
lbl_80093B10:
    fsubs f2, f2, f0
lbl_80093B14:
    fcmpo cr0, f2, f0
    bgt lbl_80093B10
    add r5, r5, r0
    lis r4, 0xffff
    stfs f2, 0x6c(r5)
    li r5, 0x0
    addi r4, r4, 0x2fef
    addi r31, r31, 0x10
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x8(r6)
    add r6, r6, r0
    stw r3, 0x74(r6)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r5, 0x70(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r5, r3, r0
    lwz r3, 0x20(r5)
    and r3, r3, r4
    stw r3, 0x20(r5)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0x20(r3)
    ori r0, r0, 0x2000
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r26, 0xf4
    addi r31, r31, 0x10
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r25, 0xec(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r3, 0xf0(r4)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r3, 0xf4
    lwz r6, 0xc(r31)
    lwz r0, 0x8(r4)
    lwz r4, 0x8(r31)
    addi r31, r31, 0x10
    add r3, r0, r5
    stw r4, 0xec(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    stw r6, 0xf0(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    xoris r5, r25, 0x8000
    lis r0, 0x4330
    lwz r4, lbl_80277198(r13)
    mulli r6, r26, 0xf4
    stw r5, 0x44(r1)
    lwz r5, 0x8(r4)
    stw r0, 0x40(r1)
    add r4, r5, r6
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x40(r1)
    lfs f2, 0x64(r4)
    fsubs f1, f0, f1
    lfs f0, lbl_802793B4(r2)
    fsubs f3, f1, f2
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80093C7C
    lfs f0, lbl_802793B0(r2)
    fadds f3, f3, f0
lbl_80093C7C:
    lfs f0, lbl_802793B8(r2)
    fcmpo cr0, f3, f0
    ble lbl_80093C90
    lfs f0, lbl_802793B0(r2)
    fsubs f3, f3, f0
lbl_80093C90:
    add r4, r5, r6
    lfs f1, lbl_802793A8(r2)
    stfs f2, 0x68(r4)
    lfs f0, lbl_802793AC(r2)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r6
    lfs f2, 0x64(r4)
    fadds f2, f3, f2
    b lbl_80093CBC
lbl_80093CB8:
    fadds f2, f2, f1
lbl_80093CBC:
    fcmpo cr0, f2, f0
    blt lbl_80093CB8
    lfs f0, lbl_802793A8(r2)
    b lbl_80093CD0
lbl_80093CCC:
    fsubs f2, f2, f0
lbl_80093CD0:
    fcmpo cr0, f2, f0
    bgt lbl_80093CCC
    add r5, r0, r6
    lis r4, 0xffff
    stfs f2, 0x6c(r5)
    addi r0, r4, 0x1fef
    li r5, 0x0
    addi r31, r31, 0x10
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r6
    stw r3, 0x74(r4)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r6
    stw r5, 0x70(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r6
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r6
    lwz r0, 0x20(r3)
    ori r0, r0, 0x1000
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x44(r1)
    lfd f2, lbl_802793C0(r2)
    stw r0, 0x40(r1)
    lfs f0, lbl_802793B4(r2)
    lfd f1, 0x40(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80093D8C
    lfs f0, lbl_802793B0(r2)
    fadds f1, f1, f0
lbl_80093D8C:
    lfs f0, lbl_802793B8(r2)
    fcmpo cr0, f1, f0
    ble lbl_80093DA0
    lfs f0, lbl_802793B0(r2)
    fsubs f1, f1, f0
lbl_80093DA0:
    fmr f2, f1
    lfs f1, lbl_802793A8(r2)
    lfs f0, lbl_802793AC(r2)
    b lbl_80093DB4
lbl_80093DB0:
    fadds f2, f2, f1
lbl_80093DB4:
    fcmpo cr0, f2, f0
    blt lbl_80093DB0
    lfs f0, lbl_802793A8(r2)
    b lbl_80093DC8
lbl_80093DC4:
    fsubs f2, f2, f0
lbl_80093DC8:
    fcmpo cr0, f2, f0
    bgt lbl_80093DC4
    lwz r3, lbl_80277198(r13)
    mulli r5, r25, 0xf4
    lfs f0, lbl_802793A4(r2)
    li r4, 0x0
    lwz r3, 0x8(r3)
    li r0, -0x7011
    addi r31, r31, 0xc
    add r3, r3, r5
    stfs f2, 0x64(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r5
    stfs f0, 0x68(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r5
    stfs f0, 0x6c(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r5
    stw r4, 0x74(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r5
    stw r4, 0x70(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r5
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x8000
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r30, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x10
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0x14
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x18
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x1c
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r4, 0xffe2
    mulli r0, r25, 0xf4
    li r6, 0x0
    lwz r5, 0x8(r5)
    subi r4, r4, 0xf
    addi r31, r31, 0x20
    add r5, r5, r0
    stw r30, 0x98(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r29, 0x9c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r30, 0x88(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r29, 0x8c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r28, 0x90(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r27, 0x94(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r6, 0x78(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r6, 0x7c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r26, 0x80(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r3, 0x84(r5)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r5, r3, r0
    lwz r3, 0x20(r5)
    and r3, r3, r4
    stw r3, 0x20(r5)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0x20(r3)
    oris r0, r0, 0x10
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r6, r3, 0xf4
    li r5, 0x0
    lwz r3, 0x8(r4)
    li r0, -0x8e1
    addi r31, r31, 0x8
    add r3, r3, r6
    stw r5, 0xa0(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r4, r3, r6
    lwz r3, 0x20(r4)
    and r0, r3, r0
    stw r0, 0x20(r4)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x10
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0x14
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x18
    bl TCGRead
    mr r30, r3
    addi r3, r31, 0x1c
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r4, 0xffe2
    mulli r0, r25, 0xf4
    li r6, 0x0
    lwz r5, 0x8(r5)
    subi r4, r4, 0xf
    addi r31, r31, 0x20
    add r5, r5, r0
    stw r26, 0x98(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r27, 0x9c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r26, 0x88(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r27, 0x8c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r28, 0x90(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r29, 0x94(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r6, 0x78(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r6, 0x7c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r30, 0x80(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r3, 0x84(r5)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r5, r3, r0
    lwz r3, 0x20(r5)
    and r3, r3, r4
    stw r3, 0x20(r5)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0x20(r3)
    ori r0, r0, 0xc
    stw r0, 0x20(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r4, 0xffe2
    mulli r0, r27, 0xf4
    li r6, 0x0
    lwz r5, 0x8(r5)
    subi r4, r4, 0xf
    add r7, r5, r0
    lwz r5, 0x98(r7)
    stw r5, 0x88(r7)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r7, r5, r0
    lwz r5, 0x9c(r7)
    stw r5, 0x8c(r7)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r26, 0x90(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r26, 0x94(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r6, 0x78(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r6, 0x7c(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r3, 0x80(r5)
    lwz r5, lbl_80277198(r13)
    lwz r5, 0x8(r5)
    add r5, r5, r0
    stw r3, 0x84(r5)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r5, r3, r0
    lwz r3, 0x20(r5)
    and r3, r3, r4
    stw r3, 0x20(r5)
    lwz r3, 0x0(r31)
    clrlwi r3, r3, 16
    cmpwi r3, 0x1
    beq lbl_80094234
    bge lbl_8009420C
    cmpwi r3, 0x0
    bge lbl_80094218
    b lbl_80094268
lbl_8009420C:
    cmpwi r3, 0x3
    bge lbl_80094268
    b lbl_80094250
lbl_80094218:
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0x20(r3)
    ori r0, r0, 0x2
    stw r0, 0x20(r3)
    b lbl_80094268
lbl_80094234:
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0x20(r3)
    oris r0, r0, 0x4
    stw r0, 0x20(r3)
    b lbl_80094268
lbl_80094250:
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r0, 0x20(r3)
    oris r0, r0, 0x8
    stw r0, 0x20(r3)
lbl_80094268:
    addi r31, r31, 0x10
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead2
    lwz r4, lbl_80277198(r13)
    mulli r5, r27, 0xf4
    slwi r3, r3, 2
    lwz r0, 0x8(r4)
    addi r31, r31, 0x10
    add r4, r0, r5
    stw r26, 0xec(r4)
    lwz r6, lbl_80277198(r13)
    lwz r4, 0x0(r6)
    lwz r0, 0x8(r6)
    add r4, r4, r3
    add r3, r0, r5
    stw r4, 0xf0(r3)
    b lbl_8009430C
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r26, 0xf4
    addi r31, r31, 0x8
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r3, 0x14(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
lbl_8009430C:
    mr r3, r31
    lmw r25, 0x54(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm seqw* seq_opcode_group_38(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r26, 0x38(r1)
    mr r29, r5
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x7
    beq lbl_80094AA4
    bge lbl_80094380
    cmpwi r0, 0x3
    beq lbl_8009466C
    bge lbl_80094370
    cmpwi r0, 0x1
    beq lbl_8009449C
    bge lbl_80094584
    cmpwi r0, 0x0
    bge lbl_800943B4
    b lbl_800952DC
lbl_80094370:
    cmpwi r0, 0x5
    beq lbl_80094888
    bge lbl_800949D0
    b lbl_800947C0
lbl_80094380:
    cmpwi r0, 0x81
    beq lbl_80094EBC
    bge lbl_800943A4
    cmpwi r0, 0x9
    beq lbl_80094C94
    blt lbl_80094B9C
    cmpwi r0, 0x80
    bge lbl_80094D8C
    b lbl_800952DC
lbl_800943A4:
    cmpwi r0, 0x83
    beq lbl_8009511C
    bge lbl_800952DC
    b lbl_80094FEC
lbl_800943B4:
    addi r3, r29, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r6, 0x4330
    mulli r8, r28, 0xf4
    xoris r0, r26, 0x8000
    lwz r7, 0x8(r5)
    xoris r4, r27, 0x8000
    stw r4, 0xc(r1)
    li r5, 0x0
    add r7, r7, r8
    stw r0, 0x14(r1)
    lfs f0, 0x34(r7)
    li r4, 0x2
    stw r6, 0x8(r1)
    addi r29, r29, 0x14
    lfd f2, lbl_802793C0(r2)
    stfs f0, 0x44(r7)
    lfd f0, 0x8(r1)
    lwz r7, lbl_80277198(r13)
    stw r6, 0x10(r1)
    fsubs f1, f0, f2
    lwz r0, 0x8(r7)
    lfd f0, 0x10(r1)
    add r6, r0, r8
    lfs f3, 0x38(r6)
    fsubs f0, f0, f2
    stfs f3, 0x48(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stfs f1, 0x4c(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stfs f0, 0x50(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_8009449C:
    addi r3, r29, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r6, 0x4330
    mulli r8, r28, 0xf4
    xoris r0, r26, 0x8000
    lwz r7, 0x8(r5)
    xoris r4, r27, 0x8000
    stw r4, 0x14(r1)
    li r5, 0x0
    add r7, r7, r8
    stw r0, 0xc(r1)
    lfs f0, 0x34(r7)
    li r4, 0x4
    stw r6, 0x10(r1)
    addi r29, r29, 0x14
    lfd f2, lbl_802793C0(r2)
    stfs f0, 0x44(r7)
    lfd f0, 0x10(r1)
    lwz r7, lbl_80277198(r13)
    stw r6, 0x8(r1)
    fsubs f1, f0, f2
    lwz r0, 0x8(r7)
    lfd f0, 0x8(r1)
    add r6, r0, r8
    lfs f3, 0x38(r6)
    fsubs f0, f0, f2
    stfs f3, 0x48(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stfs f1, 0x4c(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stfs f0, 0x50(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_80094584:
    addi r3, r29, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r6, 0x4330
    mulli r8, r28, 0xf4
    xoris r0, r26, 0x8000
    lwz r7, 0x8(r5)
    xoris r4, r27, 0x8000
    stw r4, 0x14(r1)
    li r5, 0x0
    add r7, r7, r8
    stw r0, 0xc(r1)
    lfs f0, 0x34(r7)
    li r4, 0x8
    stw r6, 0x10(r1)
    addi r29, r29, 0x14
    lfd f2, lbl_802793C0(r2)
    stfs f0, 0x44(r7)
    lfd f0, 0x10(r1)
    lwz r7, lbl_80277198(r13)
    stw r6, 0x8(r1)
    fsubs f1, f0, f2
    lwz r0, 0x8(r7)
    lfd f0, 0x8(r1)
    add r6, r0, r8
    lfs f3, 0x38(r6)
    fsubs f0, f0, f2
    stfs f3, 0x48(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stfs f1, 0x4c(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stfs f0, 0x50(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_8009466C:
    addi r3, r29, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x10
    bl TCGRead
    lis r6, 0x4330
    xoris r0, r27, 0x8000
    stw r0, 0x14(r1)
    xoris r0, r3, 0x8000
    lwz r5, lbl_80277198(r13)
    xoris r4, r26, 0x8000
    stw r6, 0x10(r1)
    mulli r31, r28, 0xf4
    lfd f1, lbl_802793C0(r2)
    addi r3, r29, 0x14
    lfd f0, 0x10(r1)
    lwz r5, 0x8(r5)
    fsubs f0, f0, f1
    stw r4, 0xc(r1)
    add r4, r5, r31
    stw r6, 0x8(r1)
    stfs f0, 0x5c(r4)
    lfd f0, 0x8(r1)
    lwz r4, lbl_80277198(r13)
    fsubs f0, f0, f1
    stw r0, 0x1c(r1)
    lwz r0, 0x8(r4)
    stw r6, 0x18(r1)
    add r4, r0, r31
    stfs f0, 0x60(r4)
    lfd f0, 0x18(r1)
    lwz r4, lbl_80277198(r13)
    fsubs f0, f0, f1
    lwz r0, 0x8(r4)
    add r4, r0, r31
    stfs f0, 0x44(r4)
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x18
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x1c
    bl TCGRead
    lis r7, 0x4330
    xoris r0, r27, 0x8000
    stw r0, 0x24(r1)
    xoris r0, r3, 0x8000
    lwz r6, lbl_80277198(r13)
    xoris r5, r26, 0x8000
    stw r7, 0x20(r1)
    li r4, 0x10
    lfd f1, lbl_802793C0(r2)
    addi r29, r29, 0x20
    lfd f0, 0x20(r1)
    lwz r3, 0x8(r6)
    fsubs f0, f0, f1
    stw r5, 0x2c(r1)
    add r3, r3, r31
    stw r7, 0x28(r1)
    stfs f0, 0x48(r3)
    lfd f0, 0x28(r1)
    lwz r3, lbl_80277198(r13)
    stw r0, 0x34(r1)
    fsubs f0, f0, f1
    lwz r0, 0x8(r3)
    stw r7, 0x30(r1)
    add r3, r0, r31
    stfs f0, 0x4c(r3)
    lfd f0, 0x30(r1)
    lwz r3, lbl_80277198(r13)
    fsubs f0, f0, f1
    lwz r0, 0x8(r3)
    add r3, r0, r31
    stfs f0, 0x50(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r31
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_800947C0:
    addi r3, r29, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x10
    bl TCGRead
    lis r7, 0x4330
    xoris r0, r27, 0x8000
    stw r0, 0x34(r1)
    xoris r0, r3, 0x8000
    lwz r6, lbl_80277198(r13)
    xoris r5, r26, 0x8000
    stw r7, 0x30(r1)
    mulli r8, r28, 0xf4
    lfd f3, lbl_802793C0(r2)
    li r4, 0x20
    lfd f1, 0x30(r1)
    addi r29, r29, 0x14
    lfs f0, lbl_802793A0(r2)
    fsubs f1, f1, f3
    lwz r3, 0x8(r6)
    stw r5, 0x2c(r1)
    add r3, r3, r8
    fdivs f2, f1, f0
    stw r7, 0x28(r1)
    lfd f1, 0x28(r1)
    stw r0, 0x24(r1)
    stw r7, 0x20(r1)
    lfd f0, 0x20(r1)
    stfs f2, 0x30(r3)
    fsubs f1, f1, f3
    fsubs f0, f0, f3
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stfs f1, 0x4c(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stfs f0, 0x50(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_80094888:
    addi r3, r29, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    lis r5, 0x4330
    mulli r31, r28, 0xf4
    xoris r0, r3, 0x8000
    lwz r6, 0x8(r4)
    xoris r3, r27, 0x8000
    xoris r4, r26, 0x8000
    stw r3, 0x34(r1)
    add r6, r6, r31
    stw r5, 0x30(r1)
    lfs f0, 0x34(r6)
    addi r3, r29, 0x14
    lfd f3, lbl_802793C0(r2)
    stfs f0, 0x44(r6)
    lfd f0, 0x30(r1)
    lwz r6, lbl_80277198(r13)
    fsubs f2, f0, f3
    stw r4, 0x2c(r1)
    lwz r4, 0x8(r6)
    stw r5, 0x28(r1)
    add r4, r4, r31
    lfs f1, 0x38(r4)
    lfd f0, 0x28(r1)
    stfs f1, 0x48(r4)
    fsubs f1, f0, f3
    lwz r4, lbl_80277198(r13)
    stw r0, 0x24(r1)
    lwz r0, 0x8(r4)
    stw r5, 0x20(r1)
    add r4, r0, r31
    stfs f2, 0x54(r4)
    lfd f0, 0x20(r1)
    lwz r4, lbl_80277198(r13)
    fsubs f0, f0, f3
    lwz r0, 0x8(r4)
    add r4, r0, r31
    stfs f1, 0x58(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r31
    stfs f0, 0x4c(r4)
    bl TCGRead
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    addi r3, r29, 0x18
    lwz r4, lbl_80277198(r13)
    stw r0, 0x18(r1)
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x18(r1)
    lwz r0, 0x8(r4)
    fsubs f0, f0, f1
    add r4, r0, r31
    stfs f0, 0x50(r4)
    bl TCGRead
    lwz r6, lbl_80277198(r13)
    li r5, 0x0
    li r4, 0x40
    addi r29, r29, 0x1c
    lwz r0, 0x8(r6)
    add r6, r0, r31
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r31
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r31
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_800949D0:
    addi r3, r29, 0x4
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r7, r3, 0xf4
    lis r0, 0x4330
    lfs f2, lbl_802793C8(r2)
    lwz r3, 0x8(r4)
    addi r29, r29, 0x8
    stw r0, 0x28(r1)
    add r6, r3, r7
    lfd f3, lbl_802793C0(r2)
    lfs f1, 0x4c(r6)
    lfs f4, 0x44(r6)
    lfs f0, 0x64(r6)
    fsubs f1, f1, f4
    lwz r4, lbl_8027703C(r13)
    fmuls f0, f2, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x30(r1)
    lwz r0, 0x34(r1)
    stfd f0, 0x20(r1)
    srawi r5, r0, 31
    xor r0, r5, r0
    lwz r3, 0x24(r1)
    subf r0, r5, r0
    xoris r5, r0, 0x8000
    stw r5, 0x2c(r1)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    lfd f1, 0x28(r1)
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fsubs f3, f1, f3
    lfsx f0, r4, r0
    fmadds f0, f3, f0, f4
    stfs f0, 0x4c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r5, lbl_8027703C(r13)
    lwz r0, 0x8(r3)
    add r4, r0, r7
    lfs f1, 0x64(r4)
    lfs f0, 0x48(r4)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x18(r1)
    lwz r3, 0x1c(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r5, r0
    fmadds f0, f3, f1, f0
    stfs f0, 0x50(r4)
    b lbl_800952DC
lbl_80094AA4:
    addi r3, r29, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r6, 0x4330
    mulli r8, r28, 0xf4
    xoris r0, r26, 0x8000
    lwz r7, 0x8(r5)
    xoris r4, r27, 0x8000
    stw r4, 0x34(r1)
    li r5, 0x0
    add r7, r7, r8
    stw r0, 0x2c(r1)
    lfs f0, 0x34(r7)
    li r4, 0x2
    stw r6, 0x30(r1)
    addi r29, r29, 0x14
    lfd f1, lbl_802793C0(r2)
    stfs f0, 0x44(r7)
    lfd f0, 0x30(r1)
    lwz r7, lbl_80277198(r13)
    stw r6, 0x28(r1)
    fsubs f2, f0, f1
    lwz r0, 0x8(r7)
    lfd f0, 0x28(r1)
    add r6, r0, r8
    lfs f3, 0x38(r6)
    fsubs f1, f0, f1
    stfs f3, 0x48(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    lfs f0, 0x34(r6)
    fadds f0, f2, f0
    stfs f0, 0x4c(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    lfs f0, 0x38(r6)
    fadds f0, f1, f0
    stfs f0, 0x50(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_80094B9C:
    addi r3, r29, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r6, 0x4330
    mulli r8, r28, 0xf4
    xoris r0, r26, 0x8000
    lwz r7, 0x8(r5)
    xoris r4, r27, 0x8000
    stw r4, 0x34(r1)
    li r5, 0x0
    add r7, r7, r8
    stw r0, 0x2c(r1)
    lfs f0, 0x34(r7)
    li r4, 0x4
    stw r6, 0x30(r1)
    addi r29, r29, 0x14
    lfd f1, lbl_802793C0(r2)
    stfs f0, 0x44(r7)
    lfd f0, 0x30(r1)
    lwz r7, lbl_80277198(r13)
    stw r6, 0x28(r1)
    fsubs f2, f0, f1
    lwz r0, 0x8(r7)
    lfd f0, 0x28(r1)
    add r6, r0, r8
    lfs f3, 0x38(r6)
    fsubs f1, f0, f1
    stfs f3, 0x48(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    lfs f0, 0x34(r6)
    fadds f0, f2, f0
    stfs f0, 0x4c(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    lfs f0, 0x38(r6)
    fadds f0, f1, f0
    stfs f0, 0x50(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_80094C94:
    addi r3, r29, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x10
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    lis r6, 0x4330
    mulli r8, r28, 0xf4
    xoris r0, r26, 0x8000
    lwz r7, 0x8(r5)
    xoris r4, r27, 0x8000
    stw r4, 0x34(r1)
    li r5, 0x0
    add r7, r7, r8
    stw r0, 0x2c(r1)
    lfs f0, 0x34(r7)
    li r4, 0x8
    stw r6, 0x30(r1)
    addi r29, r29, 0x14
    lfd f1, lbl_802793C0(r2)
    stfs f0, 0x44(r7)
    lfd f0, 0x30(r1)
    lwz r7, lbl_80277198(r13)
    stw r6, 0x28(r1)
    fsubs f2, f0, f1
    lwz r0, 0x8(r7)
    lfd f0, 0x28(r1)
    add r6, r0, r8
    lfs f3, 0x38(r6)
    fsubs f1, f0, f1
    stfs f3, 0x48(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    lfs f0, 0x34(r6)
    fadds f0, f2, f0
    stfs f0, 0x4c(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    lfs f0, 0x38(r6)
    fadds f0, f1, f0
    stfs f0, 0x50(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r8
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r8
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_80094D8C:
    addi r3, r29, 0x4
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x10
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x14
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    lis r8, 0x4330
    mulli r10, r30, 0x68
    xoris r7, r27, 0x8000
    lwz r4, 0x14(r4)
    xoris r6, r26, 0x8000
    xoris r0, r28, 0x8000
    stw r7, 0x2c(r1)
    add r4, r4, r10
    stw r0, 0x34(r1)
    lfs f0, 0x4(r4)
    mulli r0, r30, 0xf4
    stw r6, 0x24(r1)
    li r5, 0x0
    lfd f3, lbl_802793C0(r2)
    addi r29, r29, 0x18
    stfs f0, 0x1c(r4)
    li r4, 0x80
    lwz r9, lbl_80277198(r13)
    stw r8, 0x30(r1)
    lwz r7, 0x14(r9)
    lfd f0, 0x30(r1)
    add r7, r7, r10
    stw r8, 0x28(r1)
    lfs f1, 0x8(r7)
    fsubs f2, f0, f3
    lfd f0, 0x28(r1)
    stfs f1, 0x20(r7)
    fsubs f1, f0, f3
    lwz r7, lbl_80277198(r13)
    stw r8, 0x20(r1)
    lwz r6, 0x14(r7)
    lfd f0, 0x20(r1)
    add r6, r6, r10
    lfs f4, 0xc(r6)
    fsubs f0, f0, f3
    stfs f4, 0x24(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x14(r6)
    add r6, r6, r10
    stfs f2, 0x28(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x14(r6)
    add r6, r6, r10
    stfs f1, 0x2c(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x14(r6)
    add r6, r6, r10
    stfs f0, 0x30(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x8(r6)
    add r6, r6, r0
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_80094EBC:
    addi r3, r29, 0x4
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x10
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x14
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    lis r8, 0x4330
    mulli r10, r30, 0x68
    xoris r7, r27, 0x8000
    lwz r4, 0x14(r4)
    xoris r6, r26, 0x8000
    xoris r0, r28, 0x8000
    stw r7, 0x2c(r1)
    add r4, r4, r10
    stw r0, 0x34(r1)
    lfs f0, 0x4(r4)
    mulli r0, r30, 0xf4
    stw r6, 0x24(r1)
    li r5, 0x0
    lfd f3, lbl_802793C0(r2)
    addi r29, r29, 0x18
    stfs f0, 0x1c(r4)
    li r4, 0x100
    lwz r9, lbl_80277198(r13)
    stw r8, 0x30(r1)
    lwz r7, 0x14(r9)
    lfd f0, 0x30(r1)
    add r7, r7, r10
    stw r8, 0x28(r1)
    lfs f1, 0x8(r7)
    fsubs f2, f0, f3
    lfd f0, 0x28(r1)
    stfs f1, 0x20(r7)
    fsubs f1, f0, f3
    lwz r7, lbl_80277198(r13)
    stw r8, 0x20(r1)
    lwz r6, 0x14(r7)
    lfd f0, 0x20(r1)
    add r6, r6, r10
    lfs f4, 0xc(r6)
    fsubs f0, f0, f3
    stfs f4, 0x24(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x14(r6)
    add r6, r6, r10
    stfs f2, 0x28(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x14(r6)
    add r6, r6, r10
    stfs f1, 0x2c(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x14(r6)
    add r6, r6, r10
    stfs f0, 0x30(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x8(r6)
    add r6, r6, r0
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_80094FEC:
    addi r3, r29, 0x4
    bl TCGRead
    mr r30, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x10
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0x14
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    lis r8, 0x4330
    mulli r10, r30, 0x68
    xoris r7, r27, 0x8000
    lwz r4, 0x14(r4)
    xoris r6, r26, 0x8000
    xoris r0, r28, 0x8000
    stw r7, 0x2c(r1)
    add r4, r4, r10
    stw r0, 0x34(r1)
    lfs f0, 0x4(r4)
    mulli r0, r30, 0xf4
    stw r6, 0x24(r1)
    li r5, 0x0
    lfd f3, lbl_802793C0(r2)
    addi r29, r29, 0x18
    stfs f0, 0x1c(r4)
    li r4, 0x200
    lwz r9, lbl_80277198(r13)
    stw r8, 0x30(r1)
    lwz r7, 0x14(r9)
    lfd f0, 0x30(r1)
    add r7, r7, r10
    stw r8, 0x28(r1)
    lfs f1, 0x8(r7)
    fsubs f2, f0, f3
    lfd f0, 0x28(r1)
    stfs f1, 0x20(r7)
    fsubs f1, f0, f3
    lwz r7, lbl_80277198(r13)
    stw r8, 0x20(r1)
    lwz r6, 0x14(r7)
    lfd f0, 0x20(r1)
    add r6, r6, r10
    lfs f4, 0xc(r6)
    fsubs f0, f0, f3
    stfs f4, 0x24(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x14(r6)
    add r6, r6, r10
    stfs f2, 0x28(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x14(r6)
    add r6, r6, r10
    stfs f1, 0x2c(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x14(r6)
    add r6, r6, r10
    stfs f0, 0x30(r6)
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x8(r6)
    add r6, r6, r0
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    stw r4, 0x1c(r3)
    b lbl_800952DC
lbl_8009511C:
    addi r3, r29, 0x4
    bl TCGRead
    mr r31, r3
    addi r3, r29, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r29, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r29, 0x10
    bl TCGRead
    mr r28, r3
    addi r3, r29, 0x14
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    lis r6, 0x4330
    mulli r30, r31, 0x68
    xoris r0, r3, 0x8000
    lwz r4, 0x14(r4)
    xoris r3, r26, 0x8000
    xoris r5, r27, 0x8000
    stw r3, 0x34(r1)
    add r7, r4, r30
    stw r6, 0x30(r1)
    lfs f0, 0x4(r7)
    xoris r4, r28, 0x8000
    lfd f4, lbl_802793C0(r2)
    addi r3, r29, 0x18
    stfs f0, 0x1c(r7)
    lfd f0, 0x30(r1)
    lwz r7, lbl_80277198(r13)
    fsubs f3, f0, f4
    stw r5, 0x2c(r1)
    lwz r5, 0x14(r7)
    stw r6, 0x28(r1)
    add r5, r5, r30
    lfs f1, 0x8(r5)
    lfd f0, 0x28(r1)
    stfs f1, 0x20(r5)
    fsubs f2, f0, f4
    lwz r5, lbl_80277198(r13)
    stw r4, 0x24(r1)
    lwz r4, 0x14(r5)
    stw r6, 0x20(r1)
    add r4, r4, r30
    lfs f1, 0xc(r4)
    lfd f0, 0x20(r1)
    stfs f1, 0x24(r4)
    fsubs f1, f0, f4
    lwz r4, lbl_80277198(r13)
    stw r0, 0x1c(r1)
    lwz r0, 0x14(r4)
    stw r6, 0x18(r1)
    add r4, r0, r30
    stfs f3, 0x34(r4)
    lfd f0, 0x18(r1)
    lwz r4, lbl_80277198(r13)
    fsubs f0, f0, f4
    lwz r0, 0x14(r4)
    add r4, r0, r30
    stfs f2, 0x38(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x14(r4)
    add r4, r0, r30
    stfs f1, 0x3c(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x14(r4)
    add r4, r0, r30
    stfs f0, 0x28(r4)
    bl TCGRead
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    addi r3, r29, 0x1c
    lwz r4, lbl_80277198(r13)
    stw r0, 0x10(r1)
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x10(r1)
    lwz r0, 0x14(r4)
    fsubs f0, f0, f1
    add r4, r0, r30
    stfs f0, 0x2c(r4)
    bl TCGRead
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    addi r3, r29, 0x20
    lwz r4, lbl_80277198(r13)
    stw r0, 0x8(r1)
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x8(r1)
    lwz r0, 0x14(r4)
    fsubs f0, f0, f1
    add r4, r0, r30
    stfs f0, 0x30(r4)
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r7, r31, 0xf4
    li r5, 0x0
    lwz r0, 0x8(r4)
    li r4, 0x400
    addi r29, r29, 0x24
    add r6, r0, r7
    stw r3, 0x2c(r6)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r5, 0x28(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r4, 0x1c(r3)
lbl_800952DC:
    mr r3, r29
    lmw r26, 0x38(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm seqw* seq_opcode_group_37(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r25, 0x34(r1)
    mr r31, r5
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0xe
    beq lbl_8009593C
    bge lbl_80095380
    cmpwi r0, 0x6
    beq lbl_800955E8
    bge lbl_80095354
    cmpwi r0, 0x2
    beq lbl_800954C0
    bge lbl_80095344
    cmpwi r0, 0x0
    beq lbl_800953E4
    bge lbl_80095490
    b lbl_8009609C
lbl_80095344:
    cmpwi r0, 0x4
    beq lbl_80095520
    bge lbl_8009559C
    b lbl_800954F0
lbl_80095354:
    cmpwi r0, 0xa
    beq lbl_800957F0
    bge lbl_80095370
    cmpwi r0, 0x8
    beq lbl_800956C0
    bge lbl_800956F0
    b lbl_80095634
lbl_80095370:
    cmpwi r0, 0xc
    beq lbl_800958D8
    bge lbl_80095908
    b lbl_80095880
lbl_80095380:
    cmpwi r0, 0x16
    beq lbl_80095E34
    bge lbl_800953B8
    cmpwi r0, 0x12
    beq lbl_80095C6C
    bge lbl_800953A8
    cmpwi r0, 0x10
    beq lbl_80095B28
    bge lbl_80095B70
    b lbl_80095A64
lbl_800953A8:
    cmpwi r0, 0x14
    beq lbl_80095DB4
    bge lbl_80095DF0
    b lbl_80095D6C
lbl_800953B8:
    cmpwi r0, 0x80
    beq lbl_80095A7C
    bge lbl_800953D4
    cmpwi r0, 0x18
    beq lbl_80095F00
    bge lbl_8009609C
    b lbl_80095E6C
lbl_800953D4:
    cmpwi r0, 0x82
    beq lbl_80095FDC
    bge lbl_8009609C
    b lbl_80095F48
lbl_800953E4:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x10
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r7, r27, 0xf4
    li r5, 0x0
    lwz r0, 0x8(r4)
    li r4, -0x1
    addi r31, r31, 0x14
    add r6, r0, r7
    stw r26, 0x4(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r7
    stw r25, 0xc(r6)
    lwz r6, lbl_80277198(r13)
    lwz r0, 0x8(r6)
    add r6, r0, r7
    stw r3, 0x8(r6)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r5, 0xa4(r3)
    lwz r3, lbl_80277198(r13)
    lwz r3, 0x8(r3)
    stwx r5, r3, r7
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r5, 0x10(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r7
    stw r4, 0xc0(r3)
    b lbl_8009609C
lbl_80095490:
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r0, r25, 0xf4
    addi r31, r31, 0xc
    lwz r4, 0x8(r4)
    add r4, r4, r0
    stw r3, 0x4(r4)
    b lbl_8009609C
lbl_800954C0:
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r0, r25, 0xf4
    addi r31, r31, 0xc
    lwz r4, 0x8(r4)
    add r4, r4, r0
    stw r3, 0xc(r4)
    b lbl_8009609C
lbl_800954F0:
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r0, r25, 0xf4
    addi r31, r31, 0xc
    lwz r4, 0x8(r4)
    add r4, r4, r0
    stw r3, 0x8(r4)
    b lbl_8009609C
lbl_80095520:
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    lis r4, 0x4330
    xoris r0, r25, 0x8000
    stw r0, 0x14(r1)
    xoris r0, r3, 0x8000
    lwz r3, lbl_80277198(r13)
    mulli r5, r26, 0xf4
    stw r4, 0x10(r1)
    addi r31, r31, 0x10
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x10(r1)
    lwz r3, 0x8(r3)
    fsubs f0, f0, f1
    stw r0, 0x1c(r1)
    add r3, r3, r5
    stw r4, 0x18(r1)
    stfs f0, 0x34(r3)
    lfd f0, 0x18(r1)
    lwz r3, lbl_80277198(r13)
    fsubs f0, f0, f1
    lwz r0, 0x8(r3)
    add r3, r0, r5
    stfs f0, 0x38(r3)
    b lbl_8009609C
lbl_8009559C:
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0x1c(r1)
    mulli r0, r25, 0xf4
    lwz r3, lbl_80277198(r13)
    addi r31, r31, 0xc
    stw r4, 0x18(r1)
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x18(r1)
    lwz r3, 0x8(r3)
    fsubs f0, f0, f1
    add r3, r3, r0
    stfs f0, 0x34(r3)
    b lbl_8009609C
lbl_800955E8:
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0x1c(r1)
    mulli r0, r25, 0xf4
    lwz r3, lbl_80277198(r13)
    addi r31, r31, 0xc
    stw r4, 0x18(r1)
    lfd f1, lbl_802793C0(r2)
    lfd f0, 0x18(r1)
    lwz r3, 0x8(r3)
    fsubs f0, f0, f1
    add r3, r3, r0
    stfs f0, 0x38(r3)
    b lbl_8009609C
lbl_80095634:
    addi r3, r31, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0xc
    bl TCGRead
    lis r4, 0x4330
    xoris r5, r25, 0x8000
    stw r5, 0x1c(r1)
    xoris r0, r3, 0x8000
    lwz r6, lbl_80277198(r13)
    mulli r5, r26, 0xf4
    stw r4, 0x18(r1)
    addi r31, r31, 0x10
    lwz r3, 0x8(r6)
    lfd f2, lbl_802793C0(r2)
    lfd f0, 0x18(r1)
    add r3, r3, r5
    lfs f1, 0x34(r3)
    fsubs f0, f0, f2
    stw r0, 0x14(r1)
    stw r4, 0x10(r1)
    fadds f1, f1, f0
    lfd f0, 0x10(r1)
    stfs f1, 0x34(r3)
    fsubs f0, f0, f2
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lfs f1, 0x38(r3)
    fadds f0, f1, f0
    stfs f0, 0x38(r3)
    b lbl_8009609C
lbl_800956C0:
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r0, r25, 0xf4
    addi r31, r31, 0xc
    lwz r4, 0x8(r4)
    add r4, r4, r0
    stw r3, 0x18(r4)
    b lbl_8009609C
lbl_800956F0:
    addi r3, r31, 0x4
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r3, r3, 0xf4
    li r0, 0x0
    lfs f0, lbl_802793A4(r2)
    lwz r4, 0x8(r4)
    li r6, -0x1
    li r5, 0x64
    stwx r0, r4, r3
    addi r31, r31, 0x8
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r6, 0x4(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r0, 0x8(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r0, 0xc(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r0, 0x14(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r6, 0x18(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r0, 0x1c(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r0, 0x20(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r6, 0xc0(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stfs f0, 0x64(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r5, 0x98(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r5, 0x9c(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r4, r4, r3
    stw r0, 0x10(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    add r3, r4, r3
    stw r0, 0xa4(r3)
    b lbl_8009609C
lbl_800957F0:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    mr r28, r3
    bl TCGRead
    mr r27, r3
    addi r3, r28, 0x4
    bl TCGRead
    mr r26, r3
    addi r3, r28, 0x8
    bl TCGRead
    mr r25, r3
    addi r3, r28, 0xc
    bl TCGRead
    lwz r6, 0xc(r1)
    mulli r8, r27, 0xf4
    lwz r4, lbl_80277198(r13)
    srwi r7, r26, 24
    lwz r6, 0x0(r6)
    rlwinm r5, r26, 0, 8, 15
    lwz r0, 0x8(r4)
    add r4, r7, r6
    addi r31, r28, 0x10
    rlwimi r5, r4, 24, 0, 7
    add r4, r0, r8
    rlwimi r5, r26, 0, 16, 31
    stw r5, 0x4(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r8
    stw r25, 0xc(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r8
    stw r3, 0x8(r4)
    b lbl_8009609C
lbl_80095880:
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r26, r3
    bl TCGRead
    mr r25, r3
    addi r3, r26, 0x4
    bl TCGRead
    lwz r6, 0x8(r1)
    mulli r0, r25, 0xf4
    lwz r4, lbl_80277198(r13)
    srwi r7, r3, 24
    lwz r6, 0x0(r6)
    rlwinm r5, r3, 0, 8, 15
    lwz r4, 0x8(r4)
    add r6, r7, r6
    addi r31, r26, 0x8
    rlwimi r5, r6, 24, 0, 7
    add r4, r4, r0
    rlwimi r5, r3, 0, 16, 31
    stw r5, 0x4(r4)
    b lbl_8009609C
lbl_800958D8:
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r0, r25, 0xf4
    addi r31, r31, 0xc
    lwz r4, 0x8(r4)
    add r4, r4, r0
    stw r3, 0x10(r4)
    b lbl_8009609C
lbl_80095908:
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead2
    lwz r4, lbl_80277198(r13)
    slwi r3, r3, 2
    addi r31, r31, 0xc
    lwz r4, 0x0(r4)
    lwzx r0, r4, r3
    rlwimi r0, r25, 0, 16, 31
    stwx r0, r4, r3
    b lbl_8009609C
lbl_8009593C:
    addi r3, r31, 0x4
    bl TCGRead
    mr r25, r3
    addi r3, r31, 0x8
    bl TCGRead
    addi r0, r3, 0x1
    lfs f0, lbl_802793A4(r2)
    subf r0, r25, r0
    mulli r4, r25, 0xf4
    mtctr r0
    cmpw r25, r3
    bgt lbl_80095A5C
lbl_8009596C:
    lwz r6, lbl_80277198(r13)
    li r3, 0x0
    addi r5, r4, 0x4
    li r0, -0x1
    lwz r6, 0x8(r6)
    addi r26, r4, 0x8
    addi r30, r4, 0xc
    addi r29, r4, 0x14
    stwx r3, r6, r4
    addi r28, r4, 0x18
    addi r27, r4, 0x1c
    addi r12, r4, 0x20
    lwz r6, lbl_80277198(r13)
    addi r11, r4, 0xc0
    addi r9, r4, 0x64
    addi r8, r4, 0x98
    lwz r25, 0x8(r6)
    li r10, 0x64
    addi r7, r4, 0x9c
    addi r6, r4, 0x10
    stwx r0, r25, r5
    addi r5, r4, 0xa4
    addi r4, r4, 0xf4
    lwz r25, lbl_80277198(r13)
    lwz r25, 0x8(r25)
    stwx r3, r25, r26
    lwz r26, lbl_80277198(r13)
    lwz r26, 0x8(r26)
    stwx r3, r26, r30
    lwz r30, lbl_80277198(r13)
    lwz r30, 0x8(r30)
    stwx r3, r30, r29
    lwz r29, lbl_80277198(r13)
    lwz r29, 0x8(r29)
    stwx r0, r29, r28
    lwz r28, lbl_80277198(r13)
    lwz r28, 0x8(r28)
    stwx r3, r28, r27
    lwz r27, lbl_80277198(r13)
    lwz r27, 0x8(r27)
    stwx r3, r27, r12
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
    lwz r6, lbl_80277198(r13)
    lwz r6, 0x8(r6)
    stwx r3, r6, r5
    bdnz lbl_8009596C
lbl_80095A5C:
    addi r31, r31, 0xc
    b lbl_8009609C
lbl_80095A64:
    addi r3, r31, 0x4
    bl TCGRead
    addi r3, r31, 0x8
    bl TCGRead
    addi r31, r31, 0xc
    b lbl_8009609C
lbl_80095A7C:
    addi r3, r31, 0x4
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x10
    bl TCGRead
    lis r6, 0x4330
    xoris r0, r28, 0x8000
    stw r0, 0x1c(r1)
    xoris r0, r3, 0x8000
    lwz r5, lbl_80277198(r13)
    xoris r4, r27, 0x8000
    stw r6, 0x18(r1)
    mulli r7, r29, 0x68
    lfd f1, lbl_802793C0(r2)
    addi r31, r31, 0x14
    lfd f0, 0x18(r1)
    lwz r3, 0x14(r5)
    fsubs f0, f0, f1
    stw r4, 0x14(r1)
    add r3, r3, r7
    stw r6, 0x10(r1)
    stfs f0, 0x4(r3)
    lfd f0, 0x10(r1)
    lwz r3, lbl_80277198(r13)
    stw r0, 0x24(r1)
    fsubs f0, f0, f1
    lwz r0, 0x14(r3)
    stw r6, 0x20(r1)
    add r3, r0, r7
    stfs f0, 0x8(r3)
    lfd f0, 0x20(r1)
    lwz r3, lbl_80277198(r13)
    fsubs f0, f0, f1
    lwz r0, 0x14(r3)
    add r3, r0, r7
    stfs f0, 0xc(r3)
    b lbl_8009609C
lbl_80095B28:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r27, 0xf4
    addi r31, r31, 0xc
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r3, 0x18(r4)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r5
    lwz r0, 0x1c(r3)
    oris r0, r0, 0x1
    stw r0, 0x1c(r3)
    b lbl_8009609C
lbl_80095B70:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    cmpw r27, r3
    addi r3, r3, 0x1
    mulli r7, r27, 0xf4
    li r6, 0x0
    subf r3, r27, r3
    bgt lbl_80095C64
    srwi. r0, r3, 2
    mtctr r0
    beq lbl_80095C38
lbl_80095BA8:
    lwz r4, lbl_80277198(r13)
    addi r5, r7, 0xa4
    addi r0, r7, 0xc0
    lwz r4, 0x8(r4)
    stwx r6, r4, r5
    addi r5, r7, 0x198
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r0
    addi r0, r7, 0x1b4
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r5
    addi r5, r7, 0x28c
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r0
    addi r0, r7, 0x2a8
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r5
    addi r5, r7, 0x380
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r0
    addi r0, r7, 0x39c
    addi r7, r7, 0x3d0
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r5
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r0
    bdnz lbl_80095BA8
    andi. r3, r3, 0x3
    beq lbl_80095C64
lbl_80095C38:
    mtctr r3
lbl_80095C3C:
    lwz r4, lbl_80277198(r13)
    addi r5, r7, 0xa4
    addi r0, r7, 0xc0
    addi r7, r7, 0xf4
    lwz r4, 0x8(r4)
    stwx r6, r4, r5
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r6, r4, r0
    bdnz lbl_80095C3C
lbl_80095C64:
    addi r31, r31, 0xc
    b lbl_8009609C
lbl_80095C6C:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    cmpw r27, r3
    addi r3, r3, 0x1
    mulli r8, r27, 0xf4
    li r7, 0x0
    subf r3, r27, r3
    li r5, -0x1
    bgt lbl_80095D64
    srwi. r0, r3, 2
    mtctr r0
    beq lbl_80095D38
lbl_80095CA8:
    lwz r4, lbl_80277198(r13)
    addi r6, r8, 0xa4
    addi r0, r8, 0xc0
    lwz r4, 0x8(r4)
    stwx r7, r4, r6
    addi r6, r8, 0x198
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r5, r4, r0
    addi r0, r8, 0x1b4
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r7, r4, r6
    addi r6, r8, 0x28c
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r5, r4, r0
    addi r0, r8, 0x2a8
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r7, r4, r6
    addi r6, r8, 0x380
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r5, r4, r0
    addi r0, r8, 0x39c
    addi r8, r8, 0x3d0
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r7, r4, r6
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r5, r4, r0
    bdnz lbl_80095CA8
    andi. r3, r3, 0x3
    beq lbl_80095D64
lbl_80095D38:
    mtctr r3
lbl_80095D3C:
    lwz r4, lbl_80277198(r13)
    addi r6, r8, 0xa4
    addi r0, r8, 0xc0
    addi r8, r8, 0xf4
    lwz r4, 0x8(r4)
    stwx r7, r4, r6
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x8(r4)
    stwx r5, r4, r0
    bdnz lbl_80095D3C
lbl_80095D64:
    addi r31, r31, 0xc
    b lbl_8009609C
lbl_80095D6C:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r5, r27, 0xf4
    addi r31, r31, 0xc
    lwz r0, 0x8(r4)
    add r4, r0, r5
    lwz r0, 0x4(r4)
    rlwimi r0, r3, 0, 16, 31
    stw r0, 0x4(r4)
    lwz r4, lbl_80277198(r13)
    lwz r0, 0x8(r4)
    add r4, r0, r5
    stw r3, 0xc(r4)
    b lbl_8009609C
lbl_80095DB4:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r6, lbl_80277198(r13)
    mulli r4, r27, 0xf4
    li r5, 0xf4
    lwz r6, 0x8(r6)
    mulli r0, r3, 0xf4
    add r3, r6, r4
    add r4, r6, r0
    bl memcpy
    addi r31, r31, 0xc
    b lbl_8009609C
lbl_80095DF0:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    slwi r0, r3, 16
    mulli r4, r27, 0xf4
    addi r31, r31, 0xc
    lwz r3, 0x8(r5)
    add r5, r3, r4
    lwz r4, 0x4(r5)
    clrrwi r3, r4, 24
    or r0, r3, r0
    rlwimi r0, r4, 0, 16, 31
    stw r0, 0x4(r5)
    b lbl_8009609C
lbl_80095E34:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r4, lbl_80277198(r13)
    mulli r0, r27, 0xf4
    addi r31, r31, 0xc
    lwz r4, 0x8(r4)
    add r4, r4, r0
    lwz r0, 0x10(r4)
    andc r0, r0, r3
    stw r0, 0x10(r4)
    b lbl_8009609C
lbl_80095E6C:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    lwz r0, 0x0(r31)
    clrlwi r0, r0, 16
    cmpwi r0, 0x1
    beq lbl_80095EC0
    bge lbl_80095EA0
    cmpwi r0, 0x0
    bge lbl_80095EAC
    b lbl_80095EF8
lbl_80095EA0:
    cmpwi r0, 0x3
    bge lbl_80095EF8
    b lbl_80095EDC
lbl_80095EAC:
    lwz r4, lbl_80277198(r13)
    mulli r0, r27, 0xf4
    lwz r4, 0x8(r4)
    stwx r3, r4, r0
    b lbl_80095EF8
lbl_80095EC0:
    lwz r5, lbl_80277198(r13)
    mulli r4, r27, 0xf4
    lwz r5, 0x8(r5)
    lwzx r0, r5, r4
    or r0, r0, r3
    stwx r0, r5, r4
    b lbl_80095EF8
lbl_80095EDC:
    lwz r5, lbl_80277198(r13)
    mulli r4, r27, 0xf4
    nor r0, r3, r3
    lwz r5, 0x8(r5)
    lwzx r3, r5, r4
    and r0, r3, r0
    stwx r0, r5, r4
lbl_80095EF8:
    addi r31, r31, 0xc
    b lbl_8009609C
lbl_80095F00:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead2
    lwz r6, lbl_80277198(r13)
    slwi r0, r3, 2
    mulli r4, r27, 0xf4
    addi r31, r31, 0xc
    lwz r5, 0x8(r6)
    lwz r3, 0x0(r6)
    add r4, r5, r4
    lfs f0, 0x64(r4)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    stwx r4, r3, r0
    b lbl_8009609C
lbl_80095F48:
    addi r3, r31, 0x4
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x10
    bl TCGRead
    lwz r5, lbl_80277198(r13)
    mulli r6, r29, 0xf4
    li r4, 0xc8
    lwz r0, 0x8(r5)
    addi r31, r31, 0x14
    add r5, r0, r6
    stw r28, 0x4(r5)
    lwz r5, lbl_80277198(r13)
    lwz r0, 0x8(r5)
    add r5, r0, r6
    stw r27, 0xc(r5)
    lwz r5, lbl_80277198(r13)
    lwz r0, 0x8(r5)
    add r5, r0, r6
    stw r3, 0x8(r5)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r6
    stw r4, 0x14(r3)
    lwz r3, lbl_80277198(r13)
    lwz r0, 0x8(r3)
    add r3, r0, r6
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
    b lbl_8009609C
lbl_80095FDC:
    addi r3, r31, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r31, 0x8
    bl TCGRead
    mr r28, r3
    addi r3, r31, 0xc
    bl TCGRead
    mr r29, r3
    addi r3, r31, 0x10
    bl TCGRead
    mr r30, r3
    addi r3, r31, 0x14
    bl TCGRead
    lis r6, 0x4330
    xoris r0, r28, 0x8000
    stw r0, 0x24(r1)
    xoris r4, r29, 0x8000
    lwz r5, lbl_80277198(r13)
    xoris r0, r30, 0x8000
    stw r6, 0x20(r1)
    mulli r7, r27, 0x68
    lfd f1, lbl_802793C0(r2)
    addi r31, r31, 0x18
    lfd f0, 0x20(r1)
    lwz r5, 0x14(r5)
    stw r4, 0x1c(r1)
    fsubs f0, f0, f1
    add r4, r5, r7
    stw r6, 0x18(r1)
    stfs f0, 0x4c(r4)
    lfd f0, 0x18(r1)
    lwz r4, lbl_80277198(r13)
    stw r0, 0x14(r1)
    fsubs f0, f0, f1
    lwz r0, 0x14(r4)
    stw r6, 0x10(r1)
    add r4, r0, r7
    stfs f0, 0x50(r4)
    lfd f0, 0x10(r1)
    lwz r4, lbl_80277198(r13)
    fsubs f0, f0, f1
    lwz r0, 0x14(r4)
    add r4, r0, r7
    stfs f0, 0x54(r4)
    lwz r4, lbl_80277198(r13)
    lwz r4, 0x14(r4)
    stwx r3, r4, r7
lbl_8009609C:
    mr r3, r31
    lmw r25, 0x34(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
#else /* port: grupos en parte, por frontera */
#include "scon4/cave.h"
extern unsigned int seq_r7_prev; /* port/src/os/seqtrace.c: r7 al entrar en el manejador (T5.71) */
s32 HSD_Randi(s32 n);            /* sysdolphin/baselib/random.c */
#include <string.h>          /* memcpy (0x37/14) */
#include "guest/ppcfp.h"     /* PPC_FCTIWZ (0x37/18) */

/* grupo 0x3B: saltos comparando dos valores (TCGRead) y asignaciones condicionales a variables del script
 * (0x20/0x21). El subopcode 0 y los no definidos saltan siempre. Destino = script + palabra 1. */
seqw* seq_opcode_group_3B(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 i;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x01:
        a = RD(2);
        if (a == RD(3)) {
            break;
        }
        return pc + 4;
    case 0x02:
        a = RD(2);
        if (a != RD(3)) {
            break;
        }
        return pc + 4;
    case 0x03:
        a = RD(2);
        if (a < RD(3)) {
            break;
        }
        return pc + 4;
    case 0x04:
        a = RD(2);
        if (a <= RD(3)) {
            break;
        }
        return pc + 4;
    case 0x05:
        a = RD(2);
        if (a > RD(3)) {
            break;
        }
        return pc + 4;
    case 0x06:
        a = RD(2);
        if (a >= RD(3)) {
            break;
        }
        return pc + 4;
    case 0x07:
        a = RD(2);
        if (a & RD(3)) {
            break;
        }
        return pc + 4;
    case 0x08:
        a = RD(2);
        if (!(a & RD(3))) {
            break;
        }
        return pc + 4;
    case 0x09:
        a = RD(2);
        if (a == (a & RD(3))) {
            break;
        }
        return pc + 4;
    case 0x20: /* si a == b: var[i] = c */
        a = RD(1);
        b = RD(2);
        c = RD(3);
        i = TCGRead2((s32*)(pc + 4));
        if (a == b) {
            ((gs32*)DP(u32, CD()->tex))[i].v = c;
        }
        return pc + 5;
    case 0x21: /* var[i] = a == b ? c : d */
        a = RD(1);
        b = RD(2);
        c = RD(3);
        d = RD(4);
        i = TCGRead2((s32*)(pc + 5));
        if (a == b) {
            ((gs32*)DP(u32, CD()->tex))[i].v = c;
        } else {
            ((gs32*)DP(u32, CD()->tex))[i].v = d;
        }
        return pc + 6;
    }
    return DP(seqw, DP(SREG_T, seq->reg)->r[SG_SEQ + 8] + SEQ_W(pc + 1));
}

/* RKO (30/09/26 07:23) — T5.41: constantes de .sdata2 del grupo 0x39 (valores leídos en main.dol) y ayudantes */
extern gf32 lbl_802793A0;   /* 100.0 */
extern gf32 lbl_802793A4;   /* 0.0 */
extern gf32 lbl_802793A8;   /* 720.0 */
extern gf32 lbl_802793AC;   /* -720.0 */
extern gf32 lbl_802793B0;   /* 360.0 */
extern gf32 lbl_802793B4;   /* -180.0 */
extern gf32 lbl_802793B8;   /* 180.0 */

/* RKO (30/09/26 07:23) — T5.41: ángulo a [-720, 720] (los dos bucles fcmpo/blt y fcmpo/bgt del asm) */
static f32 g39_wrap720(f32 a) {
    while (a < lbl_802793AC.v) {
        a += lbl_802793A8.v;
    }
    while (a > lbl_802793A8.v) {
        a -= lbl_802793A8.v;
    }
    return a;
}

/* RKO (30/09/26 07:23) — T5.41: escala de (x0, y0) a (x1, y1) en (nx, ny) frames: 98/9C y 88/8C = origen, 90/94 =
 * destino, 78/7C = 0, 80/84 = frames; quita los bits de escala (1-3, 17-20). Escrituras en el orden del asm de
 * 0x00, 0x1B, 0x21 y 0x23 */
static void g39_scale(TcgCell* c, s32 x0, s32 y0, s32 x1, s32 y1, s32 nx, s32 ny) {
    c->unk98 = x0;
    c->unk9C = y0;
    c->unk88 = x0;
    c->unk8C = y0;
    c->unk90 = x1;
    c->unk94 = y1;
    c->unk78 = 0;
    c->unk7C = 0;
    c->unk80 = nx;
    c->unk84 = ny;
    c->unk20 &= 0xFFE1FFF1;
}

/* RKO (30/09/26 07:23) — T5.41: grupo 0x39 completo desde el asm (0x800924F0-0x80094324, tabla jumptable_8020CF64):
 * subopcodes 0x00-0x25 y 0x80. Animaciones de la celda que hace avanzar TCG_UpdateCellData (tcg_upd.c) según los
 * bits de unk20: escala en % (1 x e y, 2 x, 3 y, 17 ida y vuelta, 18 frena, 19 acelera, 20 ida y vuelta x/y; de
 * 88/8C a 90/94 en 80/84 frames, frame en 78/7C, valor en 98/9C), giro (4: unk68 grados por frame; 12-14: de 68 a 6C
 * en 74 frames lineal/acelerando/frenando, frame en 70; 15: fijo), tipo especial (5: unk14 con sus datos EC/F0/A0),
 * texto (6, 7, 11: A0) y oscilaciones (8 posición, 9 escala, 10 giro: amplitud CC/D0, fase D4/D8, paso DC/E0 y factor
 * de la amplitud por frame E4/E8 = n/100; en curso C4/C8). Cada caso con su dirección en el asm */
seqw* seq_opcode_group_39(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 sub = (SEQ_W(pc) >> 16) & 0xFF;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    f32 ang;
    f32 cur;
    seqw* ra;

    switch (sub) {
    case 0x00: /* 0x80092530: escala x e y de a a b (%) en c frames, empezando ya en a; curva por la mitad baja del
                * opcode: 0 lineal (bit 1), 1 frena (bit 18), 2 acelera (bit 19) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        g39_scale(&CELL(i), a, a, b, b, c, c);
        switch ((u16)SEQ_W(pc)) {
        case 0:
            CELL(i).unk20 |= 0x2;
            break;
        case 1:
            CELL(i).unk20 |= 0x40000;
            break;
        case 2:
            CELL(i).unk20 |= 0x80000;
            break;
        }
        pc += 5;
        break;
    case 0x01: /* 0x800926A8: escala solo x de a a b en c frames (bit 2; sin tocar 98) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        pc += 5;
        CELL(i).unk88 = a;
        CELL(i).unk90 = b;
        CELL(i).unk78 = 0;
        CELL(i).unk80 = c;
        CELL(i).unk20 &= 0xFFE1FFF5;
        CELL(i).unk20 |= 0x4;
        break;
    case 0x02: /* 0x8009275C: escala solo y de a a b en c frames (bit 3; sin tocar 9C) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        pc += 5;
        CELL(i).unk8C = a;
        CELL(i).unk94 = b;
        CELL(i).unk7C = 0;
        CELL(i).unk84 = c;
        CELL(i).unk20 &= 0xFFE1FFF9;
        CELL(i).unk20 |= 0x8;
        break;
    case 0x03: /* 0x80092810: ángulo a y giro de b grados por frame (bit 4; quita 12-15) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        pc += 4;
        CELL(i).unk64 = (f32)a;
        CELL(i).unk68 = (f32)b;
        CELL(i).unk20 &= 0xFFFF0FEF;
        CELL(i).unk20 |= 0x10;
        break;
    case 0x04: /* 0x800928C4: tipo especial a (bit 5) */
        i = RD(1);
        a = RD(2);
        pc += 3;
        CELL(i).unk14 = a;
        CELL(i).unk20 |= 0x20;
        break;
    case 0x05: /* 0x8009290C: T5.30: giro de a grados por frame (bit 4; sin quitar 12-15) */
        i = RD(1);
        a = RD(2);
        pc += 3;
        CELL(i).unk68 = (f32)a;
        CELL(i).unk20 |= 0x10;
        break;
    case 0x06: /* 0x80092970: texto en script + a, modo del bit 6 (quita 7 y 11) */
        i = RD(1);
        a = RD(2);
        pc += 3;
        CELL(i).unkA0 = a;
        CELL(i).unk20 &= ~0x880;
        CELL(i).unk20 |= 0x40;
        break;
    case 0x07: /* 0x800929D4: texto en script + a, modo del bit 7 (quita 6 y 11) */
        i = RD(1);
        a = RD(2);
        pc += 3;
        CELL(i).unkA0 = a;
        CELL(i).unk20 &= ~0x840;
        CELL(i).unk20 |= 0x80;
        break;
    case 0x08: /* 0x80092A38: oscilación de la posición (bit 8; quita 9 y 10) */
    case 0x09: /* 0x80092C18: oscilación de la escala (bit 9; quita 8 y 10), mismos operandos: amplitud x/y, factor
                * de la amplitud (c/100, x e y), fase x/y y paso de la fase x/y */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        ang = (f32)c / lbl_802793A0.v;
        CELL(i).unkCC = (f32)a;
        CELL(i).unkD0 = (f32)b;
        CELL(i).unkE4 = ang;
        CELL(i).unkE8 = ang;
        d = RD(5);
        e = RD(6);
        CELL(i).unkD4 = (f32)d;
        CELL(i).unkD8 = (f32)e;
        f = RD(7);
        g = RD(8);
        pc += 9;
        CELL(i).unkDC = (f32)f;
        CELL(i).unkE0 = (f32)g;
        CELL(i).unkC4 = lbl_802793A4.v;
        CELL(i).unkC8 = lbl_802793A4.v;
        if (sub == 0x08) {
            CELL(i).unk20 &= ~0x600;
            CELL(i).unk20 |= 0x100;
        } else {
            CELL(i).unk20 &= ~0x500;
            CELL(i).unk20 |= 0x200;
        }
        break;
    case 0x0A: /* 0x80092DFC: oscilación del giro (bit 10; quita 8 y 9): amplitud a, factor b/100, fase c, paso d */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        CELL(i).unkCC = (f32)a;
        CELL(i).unkE4 = (f32)b / lbl_802793A0.v;
        CELL(i).unkD4 = (f32)c;
        d = RD(5);
        pc += 6;
        CELL(i).unkDC = (f32)d;
        CELL(i).unkC4 = lbl_802793A4.v;
        CELL(i).unkC8 = lbl_802793A4.v;
        CELL(i).unk20 &= ~0x300;
        CELL(i).unk20 |= 0x400;
        break;
    case 0x0B: /* 0x80092F38: tipo especial a con dato EC = b (bit 5); el del arranque (390B0000 1E 20 …) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        pc += 4;
        CELL(i).unk14 = a;
        CELL(i).unkEC = b;
        CELL(i).unk20 |= 0x20;
        break;
    case 0x0C: /* 0x80092F9C: tipo especial a con datos EC = b, F0 = c (bit 5) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        pc += 5;
        CELL(i).unk14 = a;
        CELL(i).unkEC = b;
        CELL(i).unkF0 = c;
        CELL(i).unk20 |= 0x20;
        break;
    case 0x0D: /* 0x8009301C: texto en script + a, modo del bit 11 (quita 6 y 7) */
        i = RD(1);
        a = RD(2);
        pc += 3;
        CELL(i).unkA0 = a;
        CELL(i).unk20 &= ~0xC0;
        CELL(i).unk20 |= 0x800;
        break;
    case 0x0E: /* 0x8009307C: tipo especial a con EC = número de la variable k del script (TCGRead2) (bit 5) */
        i = RD(1);
        a = RD(2);
        b = TCGRead2((s32*)(pc + 3));
        pc += 4;
        CELL(i).unk14 = a;
        CELL(i).unkEC = b;
        CELL(i).unk20 |= 0x20;
        break;
    case 0x0F: /* 0x800930E0: T5.35: girar desde el ángulo actual hasta a (llevado a ±720) en b frames, lineal (bit 12) */
    case 0x10: /* 0x800931D4: igual, acelerando (bit 13) */
    case 0x11: /* 0x800932C8: igual, frenando (bit 14) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        CELL(i).unk68 = CELL(i).unk64;
        ang = g39_wrap720((f32)a);
        pc += 4;
        CELL(i).unk6C = ang;
        CELL(i).unk74 = b;
        CELL(i).unk70 = 0;
        switch (sub) {
        case 0x0F:
            CELL(i).unk20 &= 0xFFFF1FEF;
            CELL(i).unk20 |= 0x1000;
            break;
        case 0x10:
            CELL(i).unk20 &= 0xFFFF2FEF;
            CELL(i).unk20 |= 0x2000;
            break;
        default:
            CELL(i).unk20 &= 0xFFFF4FEF;
            CELL(i).unk20 |= 0x4000;
            break;
        }
        break;
    case 0x12: /* 0x800933BC: ángulo fijo a, sin giro (bit 15; quita 4 y 12-14) */
        i = RD(1);
        a = RD(2);
        pc += 3;
        CELL(i).unk64 = (f32)a;
        CELL(i).unk68 = lbl_802793A4.v;
        CELL(i).unk6C = lbl_802793A4.v;
        CELL(i).unk74 = 0;
        CELL(i).unk70 = 0;
        CELL(i).unk20 &= ~0x7010;
        CELL(i).unk20 |= 0x8000;
        break;
    case 0x13: /* 0x80093484: tipo especial a con datos EC = b, F0 = c, 70 = d, 74 = e, A0 = f (bit 5) */
    case 0x14: /* 0x80093554: el mismo código */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        CELL(i).unk14 = a;
        CELL(i).unk20 |= 0x20;
        CELL(i).unkEC = b;
        CELL(i).unkF0 = c;
        d = RD(5);
        e = RD(6);
        f = RD(7);
        pc += 8;
        CELL(i).unk70 = d;
        CELL(i).unk74 = e;
        CELL(i).unkA0 = f;
        break;
    case 0x15: /* 0x80093624: tipo especial a con A0 = valor del registro (bit 5) */
        pc = SEQ_RegCMD1(seq, r, &ra, pc);
        i = TCGRead((s32*)pc);
        a = TCGRead((s32*)(pc + 1));
        pc += 2;
        CELL(i).unk14 = a;
        CELL(i).unkA0 = (s32)SEQ_W(ra);
        CELL(i).unk20 |= 0x20;
        break;
    case 0x16: /* 0x80093690: tipo especial a con A0 = _SEQ_T.script (r[SG_SEQ + 8] del hilo 0, +0x5C) + b: dirección
                * absoluta (TEXT() de tcg_upd.c vuelve a sumar el script, como el original) (bit 5) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        pc += 4;
        CELL(i).unk14 = a;
        CELL(i).unkA0 = DP(SREG_T, seq->reg)->r[SG_SEQ + 8] + b;
        CELL(i).unk20 |= 0x20;
        break;
    case 0x17: /* 0x80093700: T5.30: escala fija a/b (%) sin animación (quita 1-3 y 17-20) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        pc += 4;
        CELL(i).unk98 = a;
        CELL(i).unk9C = b;
        CELL(i).unk20 &= 0xFFE1FFF1;
        break;
    case 0x18: /* 0x8009376C: parar el giro (68 = 0; quita 4 y 12-15) */
        i = RD(1);
        pc += 2;
        CELL(i).unk68 = lbl_802793A4.v;
        CELL(i).unk20 &= 0xFFFF0FEF;
        break;
    case 0x19: /* 0x800937B4: giro de a grados por frame (bit 4; quita 12-15) */
        i = RD(1);
        a = RD(2);
        pc += 3;
        CELL(i).unk68 = (f32)a;
        CELL(i).unk20 &= 0xFFFF0FEF;
        CELL(i).unk20 |= 0x10;
        break;
    case 0x1A: /* 0x80093838: ángulo a/c y giro de b/c grados por frame (bit 4; quita 12-15) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        pc += 5;
        CELL(i).unk64 = (f32)a / (f32)c;
        CELL(i).unk68 = (f32)b / (f32)c;
        CELL(i).unk20 &= 0xFFFF0FEF;
        CELL(i).unk20 |= 0x10;
        break;
    case 0x1B: /* 0x80093924: como 0x00 con la escala de ida y vuelta (bit 17) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        pc += 5;
        g39_scale(&CELL(i), a, a, b, b, c, c);
        CELL(i).unk20 |= 0x20000;
        break;
    case 0x1C: /* 0x80093A38: girar a grados más desde el ángulo actual en b frames, acelerando (bit 13); si el final
                * (fctiwz) llega a 720, antes baja el actual 720 */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        if (PPC_FCTIWZ((f32)a + CELL(i).unk64) >= 0x2D0) {
            CELL(i).unk64 = CELL(i).unk64 - lbl_802793A8.v;
        }
        CELL(i).unk68 = CELL(i).unk64;
        ang = g39_wrap720((f32)a + CELL(i).unk64);
        CELL(i).unk6C = ang;
        pc += 4;
        CELL(i).unk74 = b;
        CELL(i).unk70 = 0;
        CELL(i).unk20 &= 0xFFFF2FEF;
        CELL(i).unk20 |= 0x2000;
        break;
    case 0x1D: /* 0x80093B88: datos EC = a, F0 = b */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        pc += 4;
        CELL(i).unkEC = a;
        CELL(i).unkF0 = b;
        break;
    case 0x1E: /* 0x80093BD4: EC/F0 con las palabras 2 y 3 tal cual (sin TCGRead) */
        i = RD(1);
        CELL(i).unkEC = (s32)SEQ_W(pc + 2);
        CELL(i).unkF0 = (s32)SEQ_W(pc + 3);
        pc += 4;
        break;
    case 0x1F: /* 0x80093C10: girar hasta a por el camino corto (diferencia llevada a (-180, 180]) en b frames, lineal
                * (bit 12) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        cur = CELL(i).unk64;
        ang = (f32)a - cur;
        if (ang <= lbl_802793B4.v) {
            ang += lbl_802793B0.v;
        }
        if (ang > lbl_802793B8.v) {
            ang -= lbl_802793B0.v;
        }
        CELL(i).unk68 = cur;
        ang = g39_wrap720(ang + CELL(i).unk64);
        CELL(i).unk6C = ang;
        pc += 4;
        CELL(i).unk74 = b;
        CELL(i).unk70 = 0;
        CELL(i).unk20 &= 0xFFFF1FEF;
        CELL(i).unk20 |= 0x1000;
        break;
    case 0x20: /* 0x80093D44: ángulo fijo a llevado a (-180, 180], sin giro (bit 15; quita 4 y 12-14) */
        i = RD(1);
        a = RD(2);
        ang = (f32)a;
        if (ang <= lbl_802793B4.v) {
            ang += lbl_802793B0.v;
        }
        if (ang > lbl_802793B8.v) {
            ang -= lbl_802793B0.v;
        }
        ang = g39_wrap720(ang);
        pc += 3;
        CELL(i).unk64 = ang;
        CELL(i).unk68 = lbl_802793A4.v;
        CELL(i).unk6C = lbl_802793A4.v;
        CELL(i).unk74 = 0;
        CELL(i).unk70 = 0;
        CELL(i).unk20 &= ~0x7010;
        CELL(i).unk20 |= 0x8000;
        break;
    case 0x21: /* 0x80093E68: escala x de a a c en e frames e y de b a d en f frames, ida y vuelta por separado
                * (bit 20) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        d = RD(5);
        e = RD(6);
        f = RD(7);
        pc += 8;
        g39_scale(&CELL(i), a, b, c, d, e, f);
        CELL(i).unk20 |= 0x100000;
        break;
    case 0x22: /* 0x80093FA0: quitar el texto y el tipo especial (A0 = 0; quita 5, 6, 7 y 11) */
        i = RD(1);
        pc += 2;
        CELL(i).unkA0 = 0;
        CELL(i).unk20 &= ~0x8E0;
        break;
    case 0x23: /* 0x80093FE4: como 0x21, lineal con x e y por separado (bits 2 y 3) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        d = RD(5);
        e = RD(6);
        f = RD(7);
        pc += 8;
        g39_scale(&CELL(i), a, b, c, d, e, f);
        CELL(i).unk20 |= 0xC;
        break;
    case 0x24: /* 0x8009411C: escala x e y desde la actual (98/9C) hasta a en b frames; curva por la mitad baja del
                * opcode como 0x00 */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        CELL(i).unk88 = CELL(i).unk98;
        CELL(i).unk8C = CELL(i).unk9C;
        CELL(i).unk90 = a;
        CELL(i).unk94 = a;
        CELL(i).unk78 = 0;
        CELL(i).unk7C = 0;
        CELL(i).unk80 = b;
        CELL(i).unk84 = b;
        CELL(i).unk20 &= 0xFFE1FFF1;
        switch ((u16)SEQ_W(pc)) {
        case 0:
            CELL(i).unk20 |= 0x2;
            break;
        case 1:
            CELL(i).unk20 |= 0x40000;
            break;
        case 2:
            CELL(i).unk20 |= 0x80000;
            break;
        }
        pc += 4;
        break;
    case 0x25: /* 0x80094270: EC = a y F0 = dirección de la variable k del script (CD()->tex + 4·k, TCGRead2) */
        i = RD(1);
        a = RD(2);
        b = TCGRead2((s32*)(pc + 3));
        pc += 4;
        CELL(i).unkEC = a;
        /* RKO (30/09/26 07:35) — T5.41: aritmética de 32 bits sin comprobar, como el asm (slwi + add): sin DP/GADDR */
        CELL(i).unkF0 = (s32)(CD()->tex + ((u32)b << 2));
        break;
    case 0x80: /* 0x800942C8: tipo especial a (bit 5), como 0x04; el asm avanza solo 2 palabras (addi 8) aunque lee la
                * palabra 2: se deja igual */
        i = RD(1);
        a = RD(2);
        pc += 2;
        CELL(i).unk14 = a;
        CELL(i).unk20 |= 0x20;
        break;
    default: /* 0x26-0x7F y 0x81-0xFF no existen: el asm devuelve el mismo pc (la consola repetiría el opcode) */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (29/09/26 22:43) — T5.41: grupo 0x3A completo desde el asm (0x80091248-0x80091B8C, tabla jumptable_8020CEB0):
 * subopcodes 0x00-0x0A, color de las celdas. Campos (tcg_upd.c): unkC0 color en curso (RGBA), unkA4 animación de color
 * (0 = ninguna, 1 = de unkB8 a unkBC y se para, 2 = ida y vuelta), unkA8 frame de unkAC, mezcla unkB0 → unkB4 (sobre
 * 256). Los casos que ya estaban leen ahora los operandos en el orden del asm (i primero). 0x06/0x07 leen de una tabla
 * del script: r[SG_SEQ + 8] del hilo 0 es la base del script (tcgseq_req.c), no la pila. Cada caso con su dirección */
seqw* seq_opcode_group_3A(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    s32 i;
    s32 j;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 n;
    u32 w;

    (void)r;
    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x80091288: celda i: del color en curso a w (palabra cruda) con la mezcla a → b en c frames */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        w = SEQ_W(pc + 5);
        pc += 6;
        CELL(i).unkA4 = 1;
        CELL(i).unkB0 = a;
        CELL(i).unkB4 = b;
        CELL(i).unkAC = c;
        CELL(i).unkA8 = 0;
        CELL(i).unkBC = w;
        CELL(i).unkB8 = (u32)CELL(i).unkC0;
        break;
    case 0x01: /* 0x80091340: celda i: color = palabra cruda, sin animación */
        i = RD(1);
        w = SEQ_W(pc + 2);
        pc += 3;
        CELL(i).unkA4 = 0;
        CELL(i).unkC0 = (s32)w;
        break;
    case 0x02: /* 0x8009137C: como 0x00 con ida y vuelta (modo 2) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        w = SEQ_W(pc + 5);
        pc += 6;
        CELL(i).unkA4 = 2;
        CELL(i).unkB0 = a;
        CELL(i).unkB4 = b;
        CELL(i).unkAC = c;
        CELL(i).unkA8 = 0;
        CELL(i).unkBC = w;
        CELL(i).unkB8 = (u32)CELL(i).unkC0;
        break;
    case 0x03: /* 0x80091434: celdas i..j: aparecer en c frames, de 0xFFFFFF00 (blanco transparente) a su color; la
                * palabra 4 no se usa */
        i = RD(1);
        j = RD(2);
        c = RD(3);
        for (; i <= j; i++) {
            CELL(i).unkA4 = 1;
            CELL(i).unkB0 = 0;
            CELL(i).unkB4 = 0x100;
            CELL(i).unkAC = c;
            CELL(i).unkA8 = 0;
            CELL(i).unkBC = (u32)CELL(i).unkC0;
            CELL(i).unkC0 = -0x100;
            CELL(i).unkB8 = (u32)CELL(i).unkC0;
        }
        pc += 5;
        break;
    case 0x04: /* 0x80091514: celdas i..j: desaparecer en c frames, de su color a 0; la palabra 4 no se usa */
        i = RD(1);
        j = RD(2);
        c = RD(3);
        for (; i <= j; i++) {
            CELL(i).unkA4 = 1;
            CELL(i).unkB0 = 0;
            CELL(i).unkB4 = 0x100;
            CELL(i).unkAC = c;
            CELL(i).unkA8 = 0;
            CELL(i).unkB8 = (u32)CELL(i).unkC0;
            CELL(i).unkBC = 0;
        }
        pc += 5;
        break;
    case 0x05: /* 0x800915DC: el 0x00 para las celdas i..j */
        i = RD(1);
        j = RD(2);
        a = RD(3);
        b = RD(4);
        c = RD(5);
        w = SEQ_W(pc + 6);
        for (; i <= j; i++) {
            CELL(i).unkA4 = 1;
            CELL(i).unkB0 = a;
            CELL(i).unkB4 = b;
            CELL(i).unkAC = c;
            CELL(i).unkA8 = 0;
            CELL(i).unkBC = w;
            CELL(i).unkB8 = (u32)CELL(i).unkC0;
        }
        pc += 7;
        break;
    case 0x06: { /* 0x800917CC: celda i: color = palabra b de la tabla en script + c, sin animación */
        u32 s;

        i = RD(1);
        b = RD(2);
        c = RD(3);
        s = (u32)DP(SREG_T, seq->reg)->r[SG_SEQ + 8];   /* base del script */
        pc += 4;
        CELL(i).unkA4 = 0;
        CELL(i).unkC0 = DP(gs32, s + c + b * 4)->v;
        break;
    }
    case 0x07: { /* 0x80091830: como 0x00 con el color final = palabra k de la tabla en script + off */
        s32 k;
        s32 off;
        u32 s;

        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        k = RD(5);
        off = RD(6);
        s = (u32)DP(SREG_T, seq->reg)->r[SG_SEQ + 8];   /* base del script */
        pc += 7;
        CELL(i).unkA4 = 1;
        CELL(i).unkB0 = a;
        CELL(i).unkB4 = b;
        CELL(i).unkAC = c;
        CELL(i).unkA8 = 0;
        CELL(i).unkBC = DP(gu32, s + off + k * 4)->v;
        CELL(i).unkB8 = (u32)CELL(i).unkC0;
        break;
    }
    case 0x08: /* 0x80091910: celdas i..j: color = palabra cruda, sin animación */
        i = RD(1);
        j = RD(2);
        w = SEQ_W(pc + 3);
        for (; i <= j; i++) {
            CELL(i).unkA4 = 0;
            CELL(i).unkC0 = (s32)w;
        }
        pc += 4;
        break;
    case 0x09: /* 0x80091A10: celda i: color = (a, b, c, d) como RGBA, sin animación; sin máscara por componente, como el
                * asm (slwi/or) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        d = RD(5);
        pc += 6;
        CELL(i).unkA4 = 0;
        CELL(i).unkC0 = (s32)(((u32)a << 24) | ((u32)b << 16) | ((u32)c << 8) | (u32)d);
        break;
    case 0x0A: /* 0x80091A90: celda i: del color en curso a (a, b, c, d) (RGBA, sin máscara) en n frames; mezcla 0 → 0xFF
                * (no 0x100, como el asm) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        d = RD(5);
        n = RD(6);
        pc += 7;
        CELL(i).unkA4 = 1;
        CELL(i).unkB0 = 0;
        CELL(i).unkB4 = 0xFF;
        CELL(i).unkAC = n;
        CELL(i).unkA8 = 0;
        CELL(i).unkBC = ((u32)a << 24) | ((u32)b << 16) | ((u32)c << 8) | (u32)d;
        CELL(i).unkB8 = (u32)CELL(i).unkC0;
        break;
    default: /* 0x0B-0xFF no existen: el asm devuelve el mismo pc (la consola repetiría el opcode) */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (29/09/26 22:46) — T5.41: ayudantes del grupo 0x3C (aritmética entera de Gekko que en x86 pararía o sería UB).
 * divw: /0 y 0x80000000/-1 no paran la consola (-1 si el dividendo es negativo, si no 0: la semántica de Dolphin,
 * Interpreter_Integer.cpp); en x86 darían SIGFPE */
static s32 g3c_divw(s32 a, s32 b) {
    if (b == 0 || (a == (s32)0x80000000 && b == -1)) {
        return a < 0 ? -1 : 0;
    }
    return a / b;
}

/* slw: cuenta con 6 bits (32-63 dan 0); en C, desplazar 32 o más es UB */
static u32 g3c_slw(u32 x, s32 n) {
    return (n & 0x20) ? 0 : x << (n & 0x1F);
}

/* RKO (29/09/26 22:46) — T5.41: grupo 0x3C completo desde el asm (0x80091B8C-0x8009228C, árbol de cmpwi sin tabla):
 * subopcodes 0x00-0x19 y 0x80 sobre las variables del script TCG (VAR = CD()->tex) y una tabla en los datos del
 * script (TBL = script + x + 4·y; r[0x17] del hilo 0 es _SEQ_T.script, SG_SEQ + 8). Como en el asm, TODOS leen antes
 * del switch a = RD(1) (con una indirección más si sale otro id de variable) y b = TCGRead2(pc + 2); TCGRead/TCGRead2
 * solo leen, y los formatos propios (0x09-0x80) releen sus operandos. 0x1A-0x7F y 0x81-0xFF: pc + 3 sin más.
 * Direcciones de TBL en 32 bits (DP comprueba la ventana), como la consola */
seqw* seq_opcode_group_3C(_SEQ_T* seq, SREG_T* r, seqw* pc) {
/* RKO (30/09/26 22:39) — T5.45: ppcdiff. VAR con el índice en u32 (slwi + lwzx/stwx: la consola da la vuelta en 32 bits;
 * el C indexaba el puntero del host con un s32 y un índice basura caía a > 4 GB) */
#define VAR(k) (DP(gs32, CD()->tex + ((u32)(k) << 2))->v)
#define TBL(x, y) (DP(gs32, DP(SREG_T, seq->reg)->r[0x17] + (x) + (y) * 4)->v)
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 k;

    a = RD(1);                      /* 0x80091BAC */
    b = TCGRead2((s32*)(pc + 2));   /* 0x80091BB8 */
    if (a >= 0x7FFFFF00) {          /* 0x80091BC8: el valor es otro id de variable → su contenido */
        a = VAR(a - 0x7FFFFF00);
    }
    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x80091CB8 */
        VAR(b) = a;
        break;
    case 0x01: /* 0x80091CCC */
        VAR(b) += a;
        break;
    case 0x02: /* 0x80091CE8 */
        VAR(b) -= a;
        break;
    case 0x03: /* 0x80091D04 */
        VAR(b) &= a;
        break;
    case 0x04: /* 0x80091D20 */
        VAR(b) |= a;
        break;
    case 0x05: /* 0x80091D3C: mullw (envuelve: -fwrapv) */
        VAR(b) *= a;
        break;
    case 0x06: /* 0x80091D58: divw */
        VAR(b) = g3c_divw(VAR(b), a);
        break;
    case 0x07: /* 0x80091D74: resto con divw/mullw/subf */
        c = VAR(b);
        VAR(b) = c - g3c_divw(c, a) * a;
        break;
    case 0x08: /* 0x80091D98: var[b + c] = a */
        c = RD(3);
        VAR(b + c) = a;
        return pc + 4;
    case 0x09: /* 0x80091DBC: var[k] = var[b + c] */
        k = TCGRead2((s32*)(pc + 1));
        c = RD(3);
        VAR(k) = VAR(b + c);
        return pc + 4;
    case 0x0A: /* 0x80091DF4: var[b] = azar % a (divw: resto con signo) */
        c = (s32)get_random();
        VAR(b) = c - g3c_divw(c, a) * a;
        break;
    case 0x0B: /* 0x80091E18: andc */
        VAR(b) &= ~a;
        break;
    case 0x0C: /* 0x80091E34: restar con vuelta; si baja de c: d - 1 (modo 0) o d (modo 1), por la mitad baja */
        c = RD(3);
        d = RD(4);
        VAR(b) -= a;
        switch ((u16)SEQ_W(pc)) {
        case 0:
            if (VAR(b) < c) {
                VAR(b) = d - 1;
            }
            break;
        case 1:
            if (VAR(b) < c) {
                VAR(b) = d;
            }
            break;
        }
        return pc + 5;
    case 0x0D: /* 0x80091EC0: sumar con vuelta; si llega a c: d */
        c = RD(3);
        d = RD(4);
        VAR(b) += a;
        if (VAR(b) >= c) {
            VAR(b) = d;
        }
        return pc + 5;
    case 0x0E: /* 0x80091F0C: var[b] += a·c */
        c = RD(3);
        VAR(b) += a * c;
        return pc + 4;
    case 0x0F: /* 0x80091F38 */
        VAR(b) ^= a;
        break;
    case 0x10: /* 0x80091F54: var[k + c] = d */
        k = TCGRead2((s32*)(pc + 1));
        c = RD(2);
        d = RD(3);
        VAR(k + c) = d;
        return pc + 4;
    case 0x11: /* 0x80091F90: var[d] = var[k + c] */
        k = TCGRead2((s32*)(pc + 1));
        c = RD(2);
        d = TCGRead2((s32*)(pc + 3));
        VAR(d) = VAR(k + c);
        return pc + 4;
    case 0x12: /* 0x80091FD4: var[k] = r21 ? d : c */
        k = TCGRead2((s32*)(pc + 1));
        c = RD(2);
        d = RD(3);
        if (r->r[0x15] != 0) {
            VAR(k) = d;
        } else {
            VAR(k) = c;
        }
        return pc + 4;
    case 0x13: /* 0x8009202C: sumar con vuelta; si llega a c: d - 1 */
        c = RD(3);
        d = RD(4);
        VAR(b) += a;
        if (VAR(b) >= c) {
            VAR(b) = d - 1;
        }
        return pc + 5;
    case 0x14: /* 0x8009207C: sumar módulo c (resta c mientras sea >= c) */
        c = RD(3);
        VAR(b) += a;
        while (VAR(b) >= c) {
            VAR(b) -= c;
        }
        return pc + 4;
    case 0x15: /* 0x800920C8: restar módulo c (suma c mientras sea negativo) */
        c = RD(3);
        VAR(b) -= a;
        while (VAR(b) < 0) {
            VAR(b) += c;
        }
        return pc + 4;
    case 0x16: /* 0x80092114: var[k] = TBL[c + 4d]. SCON4 engancha aquí un C2 (0x80092154, «Random Select»: 0x6DAD →
                * personaje al azar según el r7 que deja el opcode anterior) */
        c = RD(1);
        d = RD(2);
        k = TCGRead2((s32*)(pc + 3));
        /* RKO (21/10/26 18:37) — T5.71: el C2 de SCON4 (cueva 0x80196D7C) va detrás de la carga: con 0x6DAD (la casilla
         * «Random Select»), si el r7 de la entrada es un b, bl o bnz sin operandos (0x01320000, 0x013C0000, 0x01340000:
         * el camino del cursor de la selección), sortea HSD_Randi(0x29) hasta un personaje de 1 a 39 que no sea 15, 17
         * ni 20; si no, 0x28. Antes era un stub y el 0x6DAD llegaba a chr_init_static (caída en seq_init, T5.70). */
        if (SCON4()) {
            s32 v = TBL(c, d);
            if (v == 0x6DAD) {
                if (seq_r7_prev == 0x01320000 || seq_r7_prev == 0x013C0000 || seq_r7_prev == 0x01340000) {
                    do {
                        v = HSD_Randi(0x29);
                    } while (v <= 0 || v == 0xF || v == 0x11 || v == 0x14 || v >= 0x28);
                } else {
                    v = 0x28;
                }
            }
            VAR(k) = v;
        } else {
            VAR(k) = TBL(c, d);
        }
        return pc + 4;
    case 0x17: /* 0x80092160: TBL[c + 4d] = e */
        c = RD(1);
        d = RD(2);
        e = RD(3);
        TBL(c, d) = e;
        return pc + 4;
    case 0x18: /* 0x8009219C: var[k] = e + c·d */
        c = RD(1);
        d = RD(2);
        e = RD(3);
        k = TCGRead2((s32*)(pc + 4));
        VAR(k) = e + c * d;
        return pc + 5;
    case 0x19: /* 0x800921E8: r21 = TBL[c + 4d] - e */
        c = RD(1);
        d = RD(2);
        e = RD(3);
        r->r[0x15] = TBL(c, d) - e;
        return pc + 4;
    case 0x80: /* 0x8009222C: var[k] |= (c & var[k]) << d (slw; var[k] se lee una vez) */
        k = TCGRead2((s32*)(pc + 1));
        c = RD(2);
        d = RD(3);
        e = VAR(k);
        VAR(k) = (s32)((u32)e | g3c_slw((u32)(c & e), d));
        return pc + 4;
    default: /* 0x80092274: 0x1A-0x7F y 0x81-0xFF no hacen nada */
        break;
    }
    return pc + 3;
#undef TBL
#undef VAR
}

/* RKO (29/09/26 22:15) — T5.40: grupo 0x37 completo desde el asm (0x800952F4-0x800960B4): subopcodes 0x00-0x18 y
 * 0x80-0x82. Campos de la celda (tcg_upd.c): unk0 flags (1 = sin actualizar, 2 = sin dibujar), unk4 textura
 * (id << 24 | imagen << 16 | dato; -1 = ninguna), unk8 capa, unk10 flags de la textura (espejo, variante), unk14 tipo
 * especial (con el bit 0x20 de unk20), unk18 padre (-1 = ninguno), unkA4 animación de color, unkC0 color.
 * 0x09/0x0E: celda vacía, con las escrituras en el orden del asm */
static void tcg_cell_clear(TcgCell* c) {
    extern gf32 lbl_802793A4;   /* 0.0 */

    c->unk0 = 0;
    c->unk4 = -1;
    c->unk8 = 0;
    c->unkC = 0;
    c->unk14 = 0;
    c->unk18 = -1;
    c->unk1C = 0;
    c->unk20 = 0;
    c->unkC0 = -1;
    c->unk64 = lbl_802793A4.v;
    c->unk98 = 100;
    c->unk9C = 100;
    c->unk10 = 0;
    c->unkA4 = 0;
}

/* grupo 0x37: celdas (textura, capa, posición, padre, flags, color, copia y zona extra 3D). Cada caso con su dirección
 * en el asm */
seqw* seq_opcode_group_37(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    s32 i;
    s32 a;
    s32 b;
    s32 c;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800953E4: iniciar la celda i: unk4, unkC, unk8 */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        pc += 5;
        CELL(i).unk4 = a;
        CELL(i).unkC = b;
        CELL(i).unk8 = c;
        CELL(i).unkA4 = 0;
        CELL(i).unk0 = 0;
        CELL(i).unk10 = 0;
        CELL(i).unkC0 = -1;
        break;
    case 0x04: /* 0x80095520: posición de la celda i */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        pc += 4;
        CELL(i).x = (f32)a;
        CELL(i).y = (f32)b;
        break;
    case 0x01: /* T5.30: campos sueltos de la celda i */
    case 0x02:
    case 0x03:
    case 0x05:
    case 0x06:
    case 0x08:
    case 0x0C:
        i = RD(1);
        a = RD(2);
        switch ((SEQ_W(pc) >> 16) & 0xFF) {
        case 0x01: CELL(i).unk4 = a; break;       /* 0x80095490 */
        case 0x02: CELL(i).unkC = a; break;       /* 0x800954C0 */
        case 0x03: CELL(i).unk8 = a; break;       /* 0x800954F0 */
        case 0x05: CELL(i).x = (f32)a; break;     /* 0x8009559C */
        case 0x06: CELL(i).y = (f32)a; break;     /* 0x800955E8 */
        case 0x08: CELL(i).unk18 = a; break;      /* 0x800956C0 */
        case 0x0C: CELL(i).unk10 = a; break;      /* 0x800958D8 */
        }
        pc += 3;
        break;
    case 0x07: /* 0x80095634: desplazar la celda i */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        pc += 4;
        CELL(i).x = CELL(i).x + (f32)a;
        CELL(i).y = CELL(i).y + (f32)b;
        break;
    case 0x09: /* 0x800956F0: vaciar la celda i */
        i = RD(1);
        pc += 2;
        tcg_cell_clear(&CELL(i));
        break;
    case 0x0A: { /* 0x800957F0: como 0x00 sin tocar el resto, con el id de la textura (byte alto de t) + el registro */
        seqw* ra;
        u32 t;

        pc = SEQ_RegCMD1(seq, r, &ra, pc);
        i = TCGRead((s32*)pc);
        t = (u32)TCGRead((s32*)(pc + 1));
        b = TCGRead((s32*)(pc + 2));
        c = TCGRead((s32*)(pc + 3));
        pc += 4;
        CELL(i).unk4 = (s32)((((t >> 24) + SEQ_W(ra)) << 24) | (t & 0x00FFFFFF));
        CELL(i).unkC = b;
        CELL(i).unk8 = c;
        break;
    }
    case 0x0B: { /* 0x80095880: textura de la celda i (como 0x01) con el id + el registro */
        seqw* ra;
        u32 t;

        pc = SEQ_RegCMD1(seq, r, &ra, pc);
        i = TCGRead((s32*)pc);
        t = (u32)TCGRead((s32*)(pc + 1));
        pc += 2;
        CELL(i).unk4 = (s32)((((t >> 24) + SEQ_W(ra)) << 24) | (t & 0x00FFFFFF));
        break;
    }
    case 0x0D: { /* 0x80095908: 16 bits bajos de la variable k del script = a (lwz/rlwimi/stw) */
        s32 k;
        gs32* v;

        a = RD(1);
        k = TCGRead2((s32*)(pc + 2));
        pc += 3;
        v = (gs32*)DP(u32, CD()->tex) + k;
        v->v = (s32)(((u32)v->v & 0xFFFF0000) | ((u32)a & 0xFFFF));
        break;
    }
    case 0x0E: /* 0x8009593C: vaciar las celdas i..j */
        i = RD(1);
        b = RD(2);
        for (; i <= b; i++) {
            tcg_cell_clear(&CELL(i));
        }
        pc += 3;
        break;
    case 0x0F: /* 0x80095A64: lee dos operandos y no hace nada */
        (void)RD(1);
        (void)RD(2);
        pc += 3;
        break;
    case 0x10: /* 0x80095B28: padre de la celda i (como 0x08) y girar con él (bit 0x10000 de unk1C) */
        i = RD(1);
        a = RD(2);
        pc += 3;
        CELL(i).unk18 = a;
        CELL(i).unk1C |= 0x10000;
        break;
    case 0x11: /* 0x80095B70: celdas i..j: color 0 sin animación de color */
        i = RD(1);
        b = RD(2);
        for (; i <= b; i++) {
            CELL(i).unkA4 = 0;
            CELL(i).unkC0 = 0;
        }
        pc += 3;
        break;
    case 0x12: /* 0x80095C6C: celdas i..j: color -1 sin animación de color */
        i = RD(1);
        b = RD(2);
        for (; i <= b; i++) {
            CELL(i).unkA4 = 0;
            CELL(i).unkC0 = -1;
        }
        pc += 3;
        break;
    case 0x13: /* 0x80095D6C: dato de la textura (16 bits bajos de unk4) = a; unkC = a */
        i = RD(1);
        a = RD(2);
        pc += 3;
        CELL(i).unk4 = (s32)(((u32)CELL(i).unk4 & 0xFFFF0000) | ((u32)a & 0xFFFF));
        CELL(i).unkC = a;
        break;
    case 0x14: /* 0x80095DB4: copiar la celda j sobre la i (memcpy de 0xF4 B) */
        i = RD(1);
        b = RD(2);
        memcpy((void*)&CELL(i), (void*)&CELL(b), sizeof(TcgCell));
        pc += 3;
        break;
    case 0x15: { /* 0x80095DF0: imagen de la textura (bits 16-23 de unk4) = a; sin máscara: lo que pase de 8 bits va con
                  * OR al id, como en el asm (clrrwi/or/rlwimi) */
        u32 t;

        i = RD(1);
        a = RD(2);
        pc += 3;
        t = (u32)CELL(i).unk4;
        CELL(i).unk4 = (s32)((t & 0xFF000000) | ((u32)a << 16) | (t & 0xFFFF));
        break;
    }
    case 0x16: /* 0x80095E34: quitar los bits a de unk10 */
        i = RD(1);
        a = RD(2);
        pc += 3;
        CELL(i).unk10 &= ~a;
        break;
    case 0x17: /* 0x80095E6C: flags unk0 de la celda i según la mitad baja del opcode: 0 = a, 1 |= a, 2 &= ~a */
        i = RD(1);
        a = RD(2);
        switch ((u16)SEQ_W(pc)) {
        case 0:
            CELL(i).unk0 = a;
            break;
        case 1:
            CELL(i).unk0 |= a;
            break;
        case 2:
            CELL(i).unk0 &= ~a;
            break;
        }
        pc += 3;
        break;
    case 0x18: /* 0x80095F00: variable k del script = giro de la celda i (fctiwz) */
        i = RD(1);
        b = TCGRead2((s32*)(pc + 2));
        pc += 3;
        ((gs32*)DP(u32, CD()->tex))[b].v = PPC_FCTIWZ(CELL(i).unk64);
        break;
    case 0x80: { /* 0x80095A7C: punto 3D en curso de la zona extra de la celda i (0x68 B por celda, +4/+8/+0xC) */
        u8* e;

        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        pc += 5;
        e = DP(u8, CD()->extra) + i * 0x68;
        ((gf32*)(e + 0x4))->v = (f32)a;
        ((gf32*)(e + 0x8))->v = (f32)b;
        ((gf32*)(e + 0xC))->v = (f32)c;
        break;
    }
    case 0x81: /* 0x80095F48: como 0x00 (sin tocar el resto) con tipo especial 200 (textura en 3D, fn_800E0AF8) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        pc += 5;
        CELL(i).unk4 = a;
        CELL(i).unkC = b;
        CELL(i).unk8 = c;
        CELL(i).unk14 = 200;
        CELL(i).unk20 |= 0x20;
        break;
    case 0x82: { /* 0x80095FDC: zona extra de la celda i para el tipo 200: +0x4C/+0x50/+0x54 = (a, b, c) en float y
                  * +0x00 = d (flags) */
        s32 d;
        u8* e;

        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        d = RD(5);
        pc += 6;
        e = DP(u8, CD()->extra) + i * 0x68;
        ((gf32*)(e + 0x4C))->v = (f32)a;
        ((gf32*)(e + 0x50))->v = (f32)b;
        ((gf32*)(e + 0x54))->v = (f32)c;
        ((gs32*)e)->v = d;
        break;
    }
    default: /* 0x19-0x7F y 0x83-0xFF no existen: el asm devuelve el mismo pc (la consola repetiría el opcode) */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (T5.35) — grupo 0x3E: variables del script TCG (CD()->tex) ↔ registros de la VM
 * RKO (30/09/26 22:35) — T5.45: ppcdiff. (1) El asm lee lbl_80277198->tex en cada caso, después de los TCGRead: 0x05
 * y 0x06 no lo tocan y los no definidos tampoco (el C leía CD() al entrar y fallaba con la celda a NULL). (2) Índices
 * del script sumados en u32 (slwi + stwx/lwzx: la consola da la vuelta en 32 bits; el C sumaba al puntero del host
 * un s32 negativo). (3) 0x07 relee lbl_80277198 y ->tex en cada vuelta (el asm, también desenrollado) y lee la base
 * de `a` una sola vez. (4) Subopcodes > 7: SEQ_CASE_UNIMPL (convención; el asm devuelve el mismo pc). */
#define G3E_VAR(k) DP(gs32, CD()->tex + ((u32)(k) << 2))                  /* &var[k] en u32, como el asm */
#define G3E_AT(base, n) DP(gs32, (u32)(base) + ((u32)(n) << 2))          /* &((s32*)base)[n] en u32 */
seqw* seq_opcode_group_3E(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    s32 k, n, i;
    u32 src;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* var[k] = a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        k = TCGRead2((s32*)pc);
        G3E_VAR(k)->v = SEQ_W(a);
        pc += 1;
        break;
    case 0x01: /* a = var[k] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        k = TCGRead2((s32*)pc);
        ((gu32*)a)->v = G3E_VAR(k)->v;
        pc += 1;
        break;
    case 0x02: /* var[k] = (s16)a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        k = TCGRead2((s32*)pc);
        G3E_VAR(k)->v = ((gs16*)a)->v;
        pc += 1;
        break;
    case 0x03: /* (s16)a = var[k] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        k = TCGRead2((s32*)pc);
        ((gs16*)a)->v = (s16)G3E_VAR(k)->v;
        pc += 1;
        break;
    case 0x04: /* var[k] = a[n] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        k = TCGRead2((s32*)pc);
        n = TCGRead((s32*)(pc + 1));
        G3E_VAR(k)->v = G3E_AT(SEQ_W(a), n)->v;
        pc += 2;
        break;
    case 0x05: /* b = a + n */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        n = TCGRead((s32*)pc);
        ((gu32*)b)->v = SEQ_W(a) + (u32)n;
        pc += 1;
        break;
    case 0x06: /* a[n] = v */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        k = TCGRead((s32*)pc);
        n = TCGRead((s32*)(pc + 1));
        G3E_AT(SEQ_W(a), n)->v = k;
        pc += 2;
        break;
    case 0x07: /* var[k..k+n) = a[0..n) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        k = TCGRead2((s32*)pc);
        n = TCGRead((s32*)(pc + 1));
        src = SEQ_W(a);
        for (i = 0; i < n; i++) {
            G3E_VAR((u32)k + (u32)i)->v = G3E_AT(src, i)->v;
        }
        pc += 2;
        break;
    default: /* 0x08-0xFF no existen: el asm devuelve el mismo pc (la consola repetiría el opcode) */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef G3E_VAR
#undef G3E_AT

/* RKO (29/09/26 22:46) — T5.41: grupo 0x38 completo desde el asm (0x80094324-0x800952F4): subopcodes 0x00-0x09 y
 * 0x80-0x83 (los 0x00-0x02 de T5.35, revisados: coincidían). Arrancan los movimientos que hace TCG_UpdateCellData
 * (tcg_upd.c) según los bits de unk1C: origen 44/48, destino 4C/50, control 54/58 (Bézier), velocidad 5C/60 y factor
 * 30; unk2C frames y unk28 frame en curso. 0x80-0x83 mueven el punto 3D de la zona extra (CD()->extra, 0x68 B por
 * celda: +4 en curso, +1C origen, +28 destino, +34 control). Constantes y ayudantes del grupo (prefijo g38_): */
extern gf32 lbl_802793C8;          /* 182.04 = 0x10000 / 360 (grados → tabla de senos) */
extern gf32 lbl_802793A0;          /* 100.0 (0x38/04: escala en %) */
extern GPTR(f32) lbl_8027703C;     /* tabla de senos: 0x4000 entradas por vuelta (MATH_Init) */

/* seno/coseno de `a` grados como el asm: índice (fctiwz(182.04·a) + 2) >> 2 (lfsx con & 0xFFFC); coseno = +0x1000 */
static f32 g38_sin(f32 a) {
    u32 k = ((u32)PPC_FCTIWZ(lbl_802793C8.v * a) + 2) >> 2;

    return ((gf32*)GVP(f32, lbl_8027703C))[k & 0x3FFF].v;
}

static f32 g38_cos(f32 a) {
    u32 k = ((u32)PPC_FCTIWZ(lbl_802793C8.v * a) + 2) >> 2;

    return ((gf32*)GVP(f32, lbl_8027703C))[(k + 0x1000) & 0x3FFF].v;
}

/* abs del asm (srawi/xor/subf): 0x80000000 se queda igual, sin desbordamiento en C */
static s32 g38_abs(s32 v) {
    u32 s = (u32)(v >> 31);

    return (s32)(((u32)v ^ s) - s);
}

/* 0x00-0x02 y 0x07-0x09: la celda i va de su posición a (tx, ty) (rel: posición + (tx, ty)) en n frames; bits = curva
 * de unk1C (2 lineal, 4 acelera, 8 frena). Escrituras en el orden del asm: 44, 48, 4C, 50, 2C, 28, 1C */
static void g38_move2d(s32 i, s32 tx, s32 ty, s32 n, s32 rel, s32 bits) {
    CELL(i).unk44 = CELL(i).x;
    CELL(i).unk48 = CELL(i).y;
    if (rel) {
        CELL(i).unk4C = (f32)tx + CELL(i).x;
        CELL(i).unk50 = (f32)ty + CELL(i).y;
    } else {
        CELL(i).unk4C = (f32)tx;
        CELL(i).unk50 = (f32)ty;
    }
    CELL(i).unk2C = n;
    CELL(i).unk28 = 0;
    CELL(i).unk1C = bits;
}

/* 0x80-0x82: el punto 3D de la zona extra de la celda i va del actual (+4) a (tx, ty, tz) en n frames; bits = curva
 * (0x80 lineal, 0x100 acelera, 0x200 frena). Orden del asm: extra 1C, 20, 24, 28, 2C, 30; celda 2C, 28, 1C */
static void g38_move3d(s32 i, s32 tx, s32 ty, s32 tz, s32 n, s32 bits) {
    u8* ex = DP(u8, CD()->extra) + i * 0x68;

    ((gf32*)(ex + 0x1C))->v = ((gf32*)(ex + 0x04))->v;
    ((gf32*)(ex + 0x20))->v = ((gf32*)(ex + 0x08))->v;
    ((gf32*)(ex + 0x24))->v = ((gf32*)(ex + 0x0C))->v;
    ((gf32*)(ex + 0x28))->v = (f32)tx;
    ((gf32*)(ex + 0x2C))->v = (f32)ty;
    ((gf32*)(ex + 0x30))->v = (f32)tz;
    CELL(i).unk2C = n;
    CELL(i).unk28 = 0;
    CELL(i).unk1C = bits;
}

/* grupo 0x38: movimientos de la celda i (2D y punto 3D de la zona extra). Cada caso con su dirección en el asm; los
 * operandos, en el orden en que el asm llama a TCGRead */
seqw* seq_opcode_group_38(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 n;

    (void)seq;
    (void)r;
    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800943B4: de la posición a (a, b) en n frames, lineal */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        n = RD(4);
        pc += 5;
        g38_move2d(i, a, b, n, 0, 2);
        break;
    case 0x01: /* 0x8009449C: ídem acelerando */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        n = RD(4);
        pc += 5;
        g38_move2d(i, a, b, n, 0, 4);
        break;
    case 0x02: /* 0x80094584: ídem frenando */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        n = RD(4);
        pc += 5;
        g38_move2d(i, a, b, n, 0, 8);
        break;
    case 0x03: /* 0x8009466C: velocidad (a, b) por frame; al pasar un borde de (c, d)-(e, f) aparece por el otro (bit 4).
                * Sin frames: no toca 28/2C */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        CELL(i).unk5C = (f32)a;
        CELL(i).unk60 = (f32)b;
        CELL(i).unk44 = (f32)c;
        d = RD(5);
        e = RD(6);
        f = RD(7);
        pc += 8;
        CELL(i).unk48 = (f32)d;
        CELL(i).unk4C = (f32)e;
        CELL(i).unk50 = (f32)f;
        CELL(i).unk1C = 0x10;
        break;
    case 0x04: { /* 0x800947C0: acercamiento a (b, c): cada frame p = destino + (p − destino)·a/100 (bit 5). Sin frames */

        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        pc += 5;
        CELL(i).unk30 = (f32)a / lbl_802793A0.v;
        CELL(i).unk4C = (f32)b;
        CELL(i).unk50 = (f32)c;
        CELL(i).unk1C = 0x20;
        break;
    }
    case 0x05: /* 0x80094888: Bézier cuadrática de la posición a (c, d) con control (a, b) en n frames (bit 6) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        CELL(i).unk44 = CELL(i).x;
        CELL(i).unk48 = CELL(i).y;
        CELL(i).unk54 = (f32)a;
        CELL(i).unk58 = (f32)b;
        CELL(i).unk4C = (f32)c;
        d = RD(5);
        CELL(i).unk50 = (f32)d;
        n = RD(6);
        pc += 7;
        CELL(i).unk2C = n;
        CELL(i).unk28 = 0;
        CELL(i).unk1C = 0x40;
        break;
    case 0x06: { /* 0x800949D0: el destino gira alrededor del origen: 4C/50 = 44/48 + |fctiwz(4C − 44)|·(cos, sen) del
                  * giro unk64 (fmadds). No toca unk1C */
        f32 dist;

        i = RD(1);
        pc += 2;
        dist = (f32)g38_abs(PPC_FCTIWZ(CELL(i).unk4C - CELL(i).unk44));
        CELL(i).unk4C = PPC_FMADDS(dist, g38_cos(CELL(i).unk64), CELL(i).unk44);
        CELL(i).unk50 = PPC_FMADDS(dist, g38_sin(CELL(i).unk64), CELL(i).unk48);
        break;
    }
    case 0x07: /* 0x80094AA4: como 0x00 con destino relativo (posición + (a, b)) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        n = RD(4);
        pc += 5;
        g38_move2d(i, a, b, n, 1, 2);
        break;
    case 0x08: /* 0x80094B9C: como 0x01, relativo */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        n = RD(4);
        pc += 5;
        g38_move2d(i, a, b, n, 1, 4);
        break;
    case 0x09: /* 0x80094C94: como 0x02, relativo */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        n = RD(4);
        pc += 5;
        g38_move2d(i, a, b, n, 1, 8);
        break;
    case 0x80: /* 0x80094D8C: punto 3D de la zona extra, del actual a (a, b, c) en n frames, lineal (bit 7) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        n = RD(5);
        pc += 6;
        g38_move3d(i, a, b, c, n, 0x80);
        break;
    case 0x81: /* 0x80094EBC: ídem acelerando (bit 8) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        n = RD(5);
        pc += 6;
        g38_move3d(i, a, b, c, n, 0x100);
        break;
    case 0x82: /* 0x80094FEC: ídem frenando (bit 9) */
        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        n = RD(5);
        pc += 6;
        g38_move3d(i, a, b, c, n, 0x200);
        break;
    case 0x83: { /* 0x8009511C: punto 3D: Bézier del actual a (d, e, f) con control (a, b, c) en n frames (bit 10) */
        u8* ex;

        i = RD(1);
        a = RD(2);
        b = RD(3);
        c = RD(4);
        d = RD(5);
        ex = DP(u8, CD()->extra) + i * 0x68;   /* TCGRead solo lee: la base no cambia entre lecturas */
        ((gf32*)(ex + 0x1C))->v = ((gf32*)(ex + 0x04))->v;
        ((gf32*)(ex + 0x20))->v = ((gf32*)(ex + 0x08))->v;
        ((gf32*)(ex + 0x24))->v = ((gf32*)(ex + 0x0C))->v;
        ((gf32*)(ex + 0x34))->v = (f32)a;
        ((gf32*)(ex + 0x38))->v = (f32)b;
        ((gf32*)(ex + 0x3C))->v = (f32)c;
        ((gf32*)(ex + 0x28))->v = (f32)d;
        e = RD(6);
        ((gf32*)(ex + 0x2C))->v = (f32)e;
        f = RD(7);
        ((gf32*)(ex + 0x30))->v = (f32)f;
        n = RD(8);
        pc += 9;
        CELL(i).unk2C = n;
        CELL(i).unk28 = 0;
        CELL(i).unk1C = 0x400;
        break;
    }
    default: /* 0x0A-0x7F y 0x84-0xFF no existen: el asm devuelve el mismo pc (la consola repetiría el opcode) */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#endif
EXTERN_C_END
