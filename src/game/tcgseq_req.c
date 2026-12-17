/* RKO (26/09/26 22:05) — T5.16: game/tcgseq_req.c, TU PARCIAL (0x800967A8-0x80096B9C, G4NJDA; nombre propio). Peticiones
 * de script SEQ: registran la tarea de la VM (TCGSEQ_Task, datos de 0x48 B = _TCGSEQ_TASK) en la prioridad pedida, al
 * principio (Next) o al final (Prev), cargan el script con LoadObj (o lo toman ya cargado) y lo preparan con
 * fn_80096A18 (T5.19: dentro de la TU; es SEQ_Setup_Inner para la tarea TCGSEQ). C++ en el DOL. */
#include "game/game.h"
#include "game/tsk.h"
#include "game/tcgseq.h"

EXTERN_C_BEGIN

_TCGSEQ_TASK* TCGSEQ_ReqLoadNext(char* path, int prio, int arg) {
    _TCGSEQ_TASK* t = (_TCGSEQ_TASK*)TskSetNextMalloc(prio, GFNP(TCGSEQ_Task), sizeof(_TCGSEQ_TASK));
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
    fn_80096A18(t, DPP(void, obj->seq), obj, 0);
    return t;
}

_TCGSEQ_TASK* TCGSEQ_ReqLoadPrev(char* path, int prio, int arg) {
    _TCGSEQ_TASK* t = (_TCGSEQ_TASK*)TskSetPrevMalloc(prio, GFNP(TCGSEQ_Task), sizeof(_TCGSEQ_TASK));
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
    fn_80096A18(t, DPP(void, obj->seq), obj, 0);
    return t;
}

/* script ya en memoria (desde otro script) */
_TCGSEQ_TASK* fn_800968F8(void* script, int x, int prio, int arg) {
    _TCGSEQ_TASK* t = (_TCGSEQ_TASK*)TskSetNextMalloc(prio, GFNP(TCGSEQ_Task), sizeof(_TCGSEQ_TASK));

    if (t == NULL) {
        return NULL;
    }
    t->state = 0;
    t->arg = arg;
    fn_80096A18(t, script, NULL, x);
    return t;
}

_TCGSEQ_TASK* fn_80096988(void* script, int x, int prio, int arg) {
    _TCGSEQ_TASK* t = (_TCGSEQ_TASK*)TskSetPrevMalloc(prio, GFNP(TCGSEQ_Task), sizeof(_TCGSEQ_TASK));

    if (t == NULL) {
        return NULL;
    }
    t->state = 0;
    t->arg = arg;
    fn_80096A18(t, script, NULL, x);
    return t;
}
/* = SEQ_Setup_Inner (seq_main.c) para una tarea TCGSEQ: prepara los hilos del script `script + off` */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.19): solo registros, como SEQ_Setup_Inner. El DOL usa el asm original; el port, el C. */
asm void fn_80096A18(_TCGSEQ_TASK* t, void* script, ObjEntry* obj, int off) {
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
    b lbl_80096A90
lbl_80096A64:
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
lbl_80096A90:
    lwz r0, 0x8(r30)
    cmpw r7, r0
    blt lbl_80096A64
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
    bge lbl_80096B20
lbl_80096B14:
    stw r4, 0x0(r3)
    addi r3, r3, 0x4
    bdnz lbl_80096B14
lbl_80096B20:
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
void fn_80096A18(_TCGSEQ_TASK* t, void* script, ObjEntry* obj, int off) {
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
