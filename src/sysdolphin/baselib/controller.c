/* RKO (26/09/26 21:49) — T5.14: HSD sysdolphin/baselib/controller.c, TU PARCIAL (la cola de estados crudos,
 * 0x801C2DB8-0x801C31E0 de 0x801C2DB8-0x801C47BC, G4NJDA). El callback de post-retrace del juego llama a
 * HSD_PadRenewRawStatus una vez por retrace: lee los 4 mandos (PADRead) a la cola circular; el bucle de frame los
 * consume (HSD_PadGetRawQueueCount/HSD_PadRenewMasterStatus…). Si la cola está llena, según qtype: 0 = fusiona los
 * botones en la siguiente, 1 = pisa la más antigua, 2 = descarta la nueva. Pendiente: clamp/AD/master/copy/reset/init.
 * C en el DOL. Decomp propio (doldecomp/kar solo como referencia). */
#include "game/sdk.h"

typedef struct DISC_STRUCT HSD_PadQueueEntry {
    PADStatus stat[4];      /* 0x00 */
    u32 motor;              /* 0x30 lo que devuelve PADRead */
} HSD_PadQueueEntry;
GMEM_ASSERT_SIZE(HSD_PadQueueEntry, 0x34);

typedef struct DISC_STRUCT HSD_PadLibData {
    u8 qnum;                /* 0x00 entradas de la cola */
    u8 qread;               /* 0x01 */
    u8 qwrite;              /* 0x02 */
    u8 qcount;              /* 0x03 */
    u8 qtype;               /* 0x04 */
    u8 pad5[3];
    DISC_PTR(HSD_PadQueueEntry) queue; /* 0x08 */
    u8 unkC[0x1E];
    u8 reset_switch_status; /* 0x2A */
    u8 reset_switch;        /* 0x2B */
    u8 unk2C[8];
} HSD_PadLibData;
GMEM_ASSERT_SIZE(HSD_PadLibData, 0x34);

extern HSD_PadLibData lbl_8024C7C0;
extern gu32 lbl_80205970[4];  /* PAD_CHAN0_BIT… */
int OSDisableInterrupts(void);
int OSRestoreInterrupts(int level);
void HSD_PadRumbleInterpret(void);

u8 HSD_PadGetRawQueueCount(void) {
    int e = OSDisableInterrupts();
    u8 n = lbl_8024C7C0.qcount;

    OSRestoreInterrupts(e);
    return n;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.14): política de velocidad. El DOL usa el asm original; el port, el C. */
asm void HSD_PadRenewRawStatus(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lis r3, lbl_8024C7C0@ha
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    addi r31, r3, lbl_8024C7C0@l
    bl HSD_PadRumbleInterpret
    addi r3, r1, 0x8
    bl PADRead
    lis r4, lbl_8024C7C0@ha
    stw r3, 0x38(r1)
    addi r5, r4, lbl_8024C7C0@l
    lbz r4, 0x2(r5)
    lbz r3, 0x3(r5)
    lbz r0, 0x0(r5)
    mulli r4, r4, 0x34
    lwz r5, 0x8(r5)
    cmplw r3, r0
    add r3, r5, r4
    bne lbl_801C2F48
    lbz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_801C2F28
    bge lbl_801C2E60
    cmpwi r0, 0x0
    bge lbl_801C2E6C
    b lbl_801C2F54
lbl_801C2E60:
    cmpwi r0, 0x3
    bge lbl_801C2F54
    b lbl_801C2FD8
lbl_801C2E6C:
    lbz r4, 0x1(r31)
    lbz r5, 0x0(r31)
    addi r6, r4, 0x1
    lwz r4, 0x8(r31)
    divw r0, r6, r5
    cmplwi r5, 0x1
    mullw r0, r0, r5
    subf r5, r0, r6
    clrlwi r0, r5, 24
    stb r5, 0x1(r31)
    mulli r0, r0, 0x34
    add r7, r4, r0
    beq lbl_801C2EE4
    lhz r4, 0x0(r3)
    lhz r0, 0x0(r7)
    or r0, r4, r0
    sth r0, 0x0(r7)
    lhz r4, 0xc(r3)
    lhz r0, 0xc(r7)
    or r0, r4, r0
    sth r0, 0xc(r7)
    lhz r4, 0x18(r3)
    lhz r0, 0x18(r7)
    or r0, r4, r0
    sth r0, 0x18(r7)
    lhz r4, 0x24(r3)
    lhz r0, 0x24(r7)
    or r0, r4, r0
    sth r0, 0x24(r7)
    b lbl_801C2F54
lbl_801C2EE4:
    lhz r4, 0x8(r1)
    lhz r0, 0x0(r7)
    lhz r6, 0x14(r1)
    or r0, r4, r0
    lhz r5, 0x20(r1)
    sth r0, 0x8(r1)
    lhz r4, 0x2c(r1)
    lhz r0, 0xc(r7)
    or r0, r6, r0
    sth r0, 0x14(r1)
    lhz r0, 0x18(r7)
    or r0, r5, r0
    sth r0, 0x20(r1)
    lhz r0, 0x24(r7)
    or r0, r4, r0
    sth r0, 0x2c(r1)
    b lbl_801C2F54
lbl_801C2F28:
    lbz r5, 0x1(r31)
    lbz r4, 0x0(r31)
    addi r5, r5, 0x1
    divw r0, r5, r4
    mullw r0, r0, r4
    subf r0, r0, r5
    stb r0, 0x1(r31)
    b lbl_801C2F54
lbl_801C2F48:
    lbz r4, 0x3(r31)
    addi r0, r4, 0x1
    stb r0, 0x3(r31)
lbl_801C2F54:
    lwz r4, 0x8(r1)
    lwz r0, 0xc(r1)
    stw r4, 0x0(r3)
    stw r0, 0x4(r3)
    lwz r4, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r4, 0x8(r3)
    stw r0, 0xc(r3)
    lwz r4, 0x18(r1)
    lwz r0, 0x1c(r1)
    stw r4, 0x10(r3)
    stw r0, 0x14(r3)
    lwz r4, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r4, 0x18(r3)
    stw r0, 0x1c(r3)
    lwz r4, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r4, 0x20(r3)
    stw r0, 0x24(r3)
    lwz r4, 0x30(r1)
    lwz r0, 0x34(r1)
    stw r4, 0x28(r3)
    stw r0, 0x2c(r3)
    lwz r0, 0x38(r1)
    stw r0, 0x30(r3)
    lbz r4, 0x2(r31)
    lbz r3, 0x0(r31)
    addi r4, r4, 0x1
    divw r0, r4, r3
    mullw r0, r0, r3
    subf r0, r0, r4
    stb r0, 0x2(r31)
lbl_801C2FD8:
    lbz r0, 0x12(r1)
    lis r3, lbl_80205970@ha
    addi r4, r3, lbl_80205970@l
    li r3, 0x0
    extsb r0, r0
    cmpwi r0, -0x1
    bne lbl_801C2FF8
    lwz r3, 0x0(r4)
lbl_801C2FF8:
    lbz r0, 0x1e(r1)
    addi r4, r4, 0x4
    extsb r0, r0
    cmpwi r0, -0x1
    bne lbl_801C3014
    lwz r0, 0x0(r4)
    or r3, r3, r0
lbl_801C3014:
    lbz r0, 0x2a(r1)
    addi r4, r4, 0x4
    extsb r0, r0
    cmpwi r0, -0x1
    bne lbl_801C3030
    lwz r0, 0x0(r4)
    or r3, r3, r0
lbl_801C3030:
    lbz r0, 0x36(r1)
    addi r4, r4, 0x4
    extsb r0, r0
    cmpwi r0, -0x1
    bne lbl_801C304C
    lwz r0, 0x0(r4)
    or r3, r3, r0
lbl_801C304C:
    cmplwi r3, 0x0
    beq lbl_801C3058
    bl PADReset
lbl_801C3058:
    bl OSGetResetSwitchState
    cmpwi r3, 0x0
    beq lbl_801C3070
    li r0, 0x1
    stb r0, 0x2a(r31)
    b lbl_801C308C
lbl_801C3070:
    lbz r0, 0x2a(r31)
    cmplwi r0, 0x0
    beq lbl_801C308C
    li r3, 0x1
    li r0, 0x0
    stb r3, 0x2b(r31)
    stb r0, 0x2a(r31)
lbl_801C308C:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
#else
void HSD_PadRenewRawStatus(void) {
    HSD_PadLibData* p = &lbl_8024C7C0;
    HSD_PadQueueEntry st;
    HSD_PadQueueEntry* dst;
    HSD_PadQueueEntry* next;
    u32 reset;

    HSD_PadRumbleInterpret();
    st.motor = PADRead(st.stat);
    dst = &DPP(HSD_PadQueueEntry, lbl_8024C7C0.queue)[lbl_8024C7C0.qwrite];
    if (lbl_8024C7C0.qcount == lbl_8024C7C0.qnum) {
        switch (p->qtype) {
        case 0:
            p->qread = (p->qread + 1) % p->qnum;
            next = &DPP(HSD_PadQueueEntry, p->queue)[p->qread];
            if (p->qnum != 1) {
                next->stat[0].button |= dst->stat[0].button;
                next->stat[1].button |= dst->stat[1].button;
                next->stat[2].button |= dst->stat[2].button;
                next->stat[3].button |= dst->stat[3].button;
            } else {
                st.stat[0].button |= next->stat[0].button;
                st.stat[1].button |= next->stat[1].button;
                st.stat[2].button |= next->stat[2].button;
                st.stat[3].button |= next->stat[3].button;
            }
            goto store;
        case 1:
            p->qread = (p->qread + 1) % p->qnum;
            goto store;
        case 2:
            goto check;
        }
    } else {
        lbl_8024C7C0.qcount++;
    }
store:
    *dst = st;
    lbl_8024C7C0.qwrite = (lbl_8024C7C0.qwrite + 1) % lbl_8024C7C0.qnum;
check:
    reset = 0;
    if (st.stat[0].err == -1) {
        reset = lbl_80205970[0].v;
    }
    if (st.stat[1].err == -1) {
        reset |= lbl_80205970[1].v;
    }
    if (st.stat[2].err == -1) {
        reset |= lbl_80205970[2].v;
    }
    if (st.stat[3].err == -1) {
        reset |= lbl_80205970[3].v;
    }
    if (reset) {
        PADReset(reset);
    }
    if (OSGetResetSwitchState()) {
        lbl_8024C7C0.reset_switch_status = 1;
    } else if (lbl_8024C7C0.reset_switch_status) {
        lbl_8024C7C0.reset_switch = 1;
        lbl_8024C7C0.reset_switch_status = 0;
    }
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.14): política de velocidad. El DOL usa el asm original; el port, el C. */
asm void HSD_PadFlushQueue(int mode) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8024C7C0@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_8024C7C0@l
    stw r30, 0x8(r1)
    mr r30, r3
    bl OSDisableInterrupts
    cmpwi r30, 0x1
    beq lbl_801C317C
    bge lbl_801C30DC
    cmpwi r30, 0x0
    bge lbl_801C316C
    b lbl_801C31C4
lbl_801C30DC:
    cmpwi r30, 0x3
    bge lbl_801C31C4
    b lbl_801C3190
    b lbl_801C316C
lbl_801C30EC:
    lbz r7, 0x1(r31)
    lbz r4, 0x0(r31)
    addi r5, r7, 0x1
    lwz r6, 0x8(r31)
    divw r0, r5, r4
    mullw r0, r0, r4
    subf r4, r0, r5
    clrlwi r0, r4, 24
    stb r4, 0x1(r31)
    mulli r4, r7, 0x34
    add r5, r6, r4
    mulli r0, r0, 0x34
    lhz r4, 0x0(r5)
    add r6, r6, r0
    lhz r0, 0x0(r6)
    or r0, r4, r0
    sth r0, 0x0(r6)
    lhz r4, 0xc(r5)
    lhz r0, 0xc(r6)
    or r0, r4, r0
    sth r0, 0xc(r6)
    lhz r4, 0x18(r5)
    lhz r0, 0x18(r6)
    or r0, r4, r0
    sth r0, 0x18(r6)
    lhz r4, 0x24(r5)
    lhz r0, 0x24(r6)
    or r0, r4, r0
    sth r0, 0x24(r6)
    lbz r4, 0x3(r31)
    subi r0, r4, 0x1
    stb r0, 0x3(r31)
lbl_801C316C:
    lbz r0, 0x3(r31)
    cmplwi r0, 0x1
    bgt lbl_801C30EC
    b lbl_801C31C4
lbl_801C317C:
    lbz r4, 0x2(r31)
    li r0, 0x0
    stb r0, 0x3(r31)
    stb r4, 0x1(r31)
    b lbl_801C31C4
lbl_801C3190:
    lbz r0, 0x3(r31)
    cmplwi r0, 0x1
    ble lbl_801C31C4
    lbz r4, 0x2(r31)
    cmplwi r4, 0x0
    beq lbl_801C31B0
    subi r4, r4, 0x1
    b lbl_801C31B8
lbl_801C31B0:
    lbz r4, 0x0(r31)
    subi r4, r4, 0x1
lbl_801C31B8:
    li r0, 0x1
    stb r4, 0x1(r31)
    stb r0, 0x3(r31)
lbl_801C31C4:
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void HSD_PadFlushQueue(int mode) {
    HSD_PadQueueEntry* a;
    HSD_PadQueueEntry* b;
    u8 i;
    int e = OSDisableInterrupts();

    switch (mode) {
    case 0: /* fusionar todo en la más reciente */
        while (lbl_8024C7C0.qcount > 1) {
            i = lbl_8024C7C0.qread;
            lbl_8024C7C0.qread = (i + 1) % lbl_8024C7C0.qnum;
            a = &DPP(HSD_PadQueueEntry, lbl_8024C7C0.queue)[i];
            b = &DPP(HSD_PadQueueEntry, lbl_8024C7C0.queue)[lbl_8024C7C0.qread];
            b->stat[0].button |= a->stat[0].button;
            b->stat[1].button |= a->stat[1].button;
            b->stat[2].button |= a->stat[2].button;
            b->stat[3].button |= a->stat[3].button;
            lbl_8024C7C0.qcount--;
        }
        break;
    case 1: /* vaciar */
        lbl_8024C7C0.qcount = 0;
        lbl_8024C7C0.qread = lbl_8024C7C0.qwrite;
        break;
    case 2: /* quedarse con la última */
        if (lbl_8024C7C0.qcount > 1) {
            lbl_8024C7C0.qread = lbl_8024C7C0.qwrite != 0 ? lbl_8024C7C0.qwrite - 1 : lbl_8024C7C0.qnum - 1;
            lbl_8024C7C0.qcount = 1;
        }
        break;
    }
    OSRestoreInterrupts(e);
}
#endif
