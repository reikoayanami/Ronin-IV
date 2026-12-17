/* RKO (27/09/26 12:11) — T5.25: game/gobjproc.c (0x801D7510-0x801D7AB4, G4NJDA; decomp propio): procesos de los GObj. Cada s_link
 * tiene una lista global de procesos ordenada por el p_link de su GObj (lbl_80277ABC guarda el último de cada par
 * s_link/p_link para insertar rápido); cada GObj encadena además sus procesos por child. C en el DOL. */
#include "game/gobj.h"
#include "sysdolphin/objalloc.h"

extern char lbl_8021BA10[0xB];   /* "gobjproc.c" */
extern char lbl_8021BA1C[0x29];  /* "s_link <= HSD_GObjLibInitData.gproc_pri_max" */
extern char lbl_80276FA8[6];     /* "proc" */
void __assert(char* file, int line, char* cond);

#define PROC_LAST(s, p) GARR(lbl_80277ABC, (p) + (s) * (lbl_80277A80.p_link_max + 1))

#if defined(__MWERKS__)
/* NONMATCHING en C: solo reparto de registros tras el tope de 15 min. El DOL usa el asm original; el port, el C. */
asm void fn_801D7510(HSD_GObjProc* proc) {
    nofralloc
    lbz r4, lbl_80277A80(r13)
    lbz r0, 0xc(r3)
    addi r4, r4, 0x1
    lwz r8, 0x10(r3)
    mullw r4, r0, r4
    lwz r6, lbl_80277ABC(r13)
    lbz r10, 0x2(r8)
    add r4, r10, r4
    slwi r5, r4, 2
    lwzx r7, r6, r5
    cmplwi r7, 0x0
    beq lbl_801D7588
    mr r11, r8
    b lbl_801D757C
lbl_801D7548:
    lwz r9, 0x18(r11)
    b lbl_801D7570
lbl_801D7550:
    lbz r4, 0xc(r9)
    cmplw r4, r0
    bne lbl_801D756C
    cmplw r7, r9
    bne lbl_801D75E8
    stwx r3, r6, r5
    b lbl_801D75E8
lbl_801D756C:
    lwz r9, 0x0(r9)
lbl_801D7570:
    cmplwi r9, 0x0
    bne lbl_801D7550
    lwz r11, 0xc(r11)
lbl_801D757C:
    cmplwi r11, 0x0
    bne lbl_801D7548
    b lbl_801D758C
lbl_801D7588:
    stwx r3, r6, r5
lbl_801D758C:
    lbz r4, lbl_80277A80(r13)
    lwz r5, lbl_80277ABC(r13)
    addi r4, r4, 0x1
    mullw r4, r0, r4
    add r4, r10, r4
    slwi r4, r4, 2
    b lbl_801D75B4
lbl_801D75A8:
    lwzx r9, r5, r4
    cmplwi r9, 0x0
    bne lbl_801D75E8
lbl_801D75B4:
    cmpwi r10, 0x0
    subi r10, r10, 0x1
    subi r4, r4, 0x4
    bne lbl_801D75A8
    lwz r5, lbl_80277AB8(r13)
    slwi r6, r0, 2
    li r4, 0x0
    lwzx r5, r5, r6
    stw r5, 0x4(r3)
    lwz r5, lbl_80277AB8(r13)
    stwx r3, r5, r6
    stw r4, 0x8(r3)
    b lbl_801D75F8
lbl_801D75E8:
    lwz r4, 0x4(r9)
    stw r4, 0x4(r3)
    stw r3, 0x4(r9)
    stw r9, 0x8(r3)
lbl_801D75F8:
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beq lbl_801D7608
    stw r3, 0x8(r4)
lbl_801D7608:
    lwz r5, 0x18(r8)
    lis r4, lbl_8024DBA8@ha
    addi r4, r4, lbl_8024DBA8@l
    stw r5, 0x0(r3)
    stw r3, 0x18(r8)
    lbz r4, 0x0(r4)
    extrwi. r4, r4, 1, 24
    beqlr
    lwz r5, 0x8(r3)
    lwz r4, lbl_80277AB0(r13)
    cmplw r5, r4
    bnelr
    lwz r5, 0x4(r3)
    lwz r4, lbl_80277AA8(r13)
    cmplw r5, r4
    bnelr
    lwz r4, lbl_80277AAC(r13)
    cmpw r0, r4
    bnelr
    stw r3, lbl_80277AA8(r13)
    blr
}
#else
void fn_801D7510(HSD_GObjProc* proc) {
    int s = proc->s_link;
    HSD_GObj* gobj = DP(HSD_GObj, proc->gobj);
    s32 p = gobj->p_link;
    HSD_GObjProc* last = DP(HSD_GObjProc, PROC_LAST(s, p));
    HSD_GObjProc* q;
    HSD_GObj* g;

    if (last != NULL) {
        for (g = gobj; g != NULL; g = DP(HSD_GObj, g->prev)) {
            for (q = DP(HSD_GObjProc, g->proc); q != NULL; q = DP(HSD_GObjProc, q->child)) {
                if (q->s_link == s) {
                    if (last == q) {
                        DP_SET(PROC_LAST(s, p), proc);
                    }
                    goto insert;
                }
            }
        }
    } else {
        DP_SET(PROC_LAST(s, p), proc);
    }
    while (p-- != 0) {
        q = DP(HSD_GObjProc, PROC_LAST(s, p));
        if (q != NULL) {
            goto insert;
        }
    }
    proc->next = GARR(lbl_80277AB8, s);
    DP_SET(GARR(lbl_80277AB8, s), proc);
    proc->prev = 0;
    goto link;
insert:
    proc->next = q->next;
    DP_SET(q->next, proc);
    DP_SET(proc->prev, q);
link:
    if (proc->next != 0) {
        DP_SET(DP(HSD_GObjProc, proc->next)->prev, proc);
    }
    proc->child = gobj->proc;
    DP_SET(gobj->proc, proc);
    if (lbl_8024DBA8.running && DP(HSD_GObjProc, proc->prev) == GVP(HSD_GObjProc, lbl_80277AB0) &&
        DP(HSD_GObjProc, proc->next) == GVP(HSD_GObjProc, lbl_80277AA8) && s == lbl_80277AAC) {
        DP_SET(GV(lbl_80277AA8), proc);
    }
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C: solo reparto de registros tras el tope de 15 min. El DOL usa el asm original; el port, el C. */
asm void fn_801D765C(HSD_GObjProc* proc) {
    nofralloc
    lis r4, lbl_8024DBA8@ha
    lwz r5, 0x10(r3)
    lbz r0, lbl_8024DBA8@l(r4)
    lbz r9, 0xc(r3)
    extrwi. r0, r0, 1, 24
    lbz r8, 0x2(r5)
    beq lbl_801D768C
    lwz r0, lbl_80277AA8(r13)
    cmplw r3, r0
    bne lbl_801D768C
    lwz r0, 0x4(r3)
    stw r0, lbl_80277AA8(r13)
lbl_801D768C:
    lbz r4, lbl_80277A80(r13)
    lwz r6, lbl_80277ABC(r13)
    addi r0, r4, 0x1
    mullw r0, r9, r0
    add r0, r8, r0
    slwi r5, r0, 2
    lwzx r0, r6, r5
    cmplw r3, r0
    bne lbl_801D76DC
    lwz r7, 0x8(r3)
    cmplwi r7, 0x0
    beq lbl_801D76D4
    lwz r4, 0x10(r7)
    lbz r0, 0x2(r4)
    cmpw r0, r8
    bne lbl_801D76D4
    stwx r7, r6, r5
    b lbl_801D76DC
lbl_801D76D4:
    li r0, 0x0
    stwx r0, r6, r5
lbl_801D76DC:
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq lbl_801D76F4
    lwz r0, 0x4(r3)
    stw r0, 0x4(r4)
    b lbl_801D7704
lbl_801D76F4:
    lwz r5, 0x4(r3)
    slwi r0, r9, 2
    lwz r4, lbl_80277AB8(r13)
    stwx r5, r4, r0
lbl_801D7704:
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beqlr
    lwz r0, 0x8(r3)
    stw r0, 0x8(r4)
    blr
}
#else
void fn_801D765C(HSD_GObjProc* proc) {
    int s = proc->s_link;
    int p = DP(HSD_GObj, proc->gobj)->p_link;

    if (lbl_8024DBA8.running && proc == GVP(HSD_GObjProc, lbl_80277AA8)) {
        GV(lbl_80277AA8) = proc->next;
    }
    if (proc == DP(HSD_GObjProc, PROC_LAST(s, p))) {
        HSD_GObjProc* prev = DP(HSD_GObjProc, proc->prev);

        if (prev != NULL && DP(HSD_GObj, prev->gobj)->p_link == p) {
            DP_SET(PROC_LAST(s, p), prev);
        } else {
            DP_SET(PROC_LAST(s, p), NULL);
        }
    }
    if (proc->prev != 0) {
        DP(HSD_GObjProc, proc->prev)->next = proc->next;
    } else {
        GARR(lbl_80277AB8, s) = proc->next;
    }
    if (proc->next != 0) {
        DP(HSD_GObjProc, proc->next)->prev = proc->prev;
    }
}
#endif

HSD_GObjProc* GObj_CreateProcWithCallback(HSD_GObj* gobj, void* cb, u8 s_link) {
    HSD_GObjProc* proc = (HSD_GObjProc*)HSD_ObjAlloc(&lbl_8024DB7C);

    if (proc == NULL) {
        __assert(lbl_8021BA10, 0x1F, lbl_80276FA8);
    }
    if (s_link > lbl_80277A80.gproc_pri_max) {
        __assert(lbl_8021BA10, 0xD8, lbl_8021BA1C);
    }
    proc->s_link = s_link;
    proc->flag_b7 = proc->flag_b6 = 0;
    proc->skip = 3;
    DP_SET(proc->gobj, gobj);
    proc->on_invoke = GA_RAW(cb);
    fn_801D7510(proc);
    return proc;
}

/* quitar un proceso (si es el que corre, se difiere) */
static inline void proc_remove(HSD_GObjProc* proc) {
    HSD_GObj* gobj;
    HSD_GObjProc* q;
    int s;
    int p;
    u32 running = lbl_8024DBA8.running;

    if (!running && proc == GVP(HSD_GObjProc, lbl_80277AB0)) {
        lbl_8024DBA8.remove_proc = 1;
        return;
    }
    gobj = DP(HSD_GObj, proc->gobj);
    s = proc->s_link;
    p = gobj->p_link;
    if (running && proc == GVP(HSD_GObjProc, lbl_80277AA8)) {
        GV(lbl_80277AA8) = proc->next;
    }
    if (proc == DP(HSD_GObjProc, PROC_LAST(s, p))) {
        HSD_GObjProc* prev = DP(HSD_GObjProc, proc->prev);

        if (prev != NULL && DP(HSD_GObj, prev->gobj)->p_link == p) {
            DP_SET(PROC_LAST(s, p), prev);
        } else {
            DP_SET(PROC_LAST(s, p), NULL);
        }
    }
    if (proc->prev != 0) {
        DP(HSD_GObjProc, proc->prev)->next = proc->next;
    } else {
        GARR(lbl_80277AB8, s) = proc->next;
    }
    if (proc->next != 0) {
        DP(HSD_GObjProc, proc->next)->prev = proc->prev;
    }
    q = DP(HSD_GObjProc, gobj->proc);
    if (q == proc) {
        gobj->proc = proc->child;
    } else {
        while (DP(HSD_GObjProc, q->child) != proc) {
            q = DP(HSD_GObjProc, q->child);
        }
        q->child = proc->child;
    }
    HSD_ObjFree(&lbl_8024DB7C, proc);
}

#if defined(__MWERKS__)
/* NONMATCHING en C: solo reparto de registros tras el tope de 15 min. El DOL usa el asm original; el port, el C. */
asm void fn_801D7800(HSD_GObjProc* proc) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8024DBA8@ha
    stw r0, 0x14(r1)
    addi r5, r4, lbl_8024DBA8@l
    lbz r4, 0x0(r5)
    extrwi. r6, r4, 1, 24
    bne lbl_801D783C
    lwz r0, lbl_80277AB0(r13)
    cmplw r3, r0
    bne lbl_801D783C
    li r0, 0x1
    rlwimi r4, r0, 5, 26, 26
    stb r4, 0x0(r5)
    b lbl_801D7934
lbl_801D783C:
    lwz r9, 0x10(r3)
    cmplwi r6, 0x0
    lbz r7, 0xc(r3)
    lbz r8, 0x2(r9)
    beq lbl_801D7864
    lwz r0, lbl_80277AA8(r13)
    cmplw r3, r0
    bne lbl_801D7864
    lwz r0, 0x4(r3)
    stw r0, lbl_80277AA8(r13)
lbl_801D7864:
    lbz r4, lbl_80277A80(r13)
    lwz r6, lbl_80277ABC(r13)
    addi r0, r4, 0x1
    mullw r0, r7, r0
    add r0, r8, r0
    slwi r5, r0, 2
    lwzx r0, r6, r5
    cmplw r3, r0
    bne lbl_801D78B4
    lwz r10, 0x8(r3)
    cmplwi r10, 0x0
    beq lbl_801D78AC
    lwz r4, 0x10(r10)
    lbz r0, 0x2(r4)
    cmpw r0, r8
    bne lbl_801D78AC
    stwx r10, r6, r5
    b lbl_801D78B4
lbl_801D78AC:
    li r0, 0x0
    stwx r0, r6, r5
lbl_801D78B4:
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq lbl_801D78CC
    lwz r0, 0x4(r3)
    stw r0, 0x4(r4)
    b lbl_801D78DC
lbl_801D78CC:
    lwz r5, 0x4(r3)
    slwi r0, r7, 2
    lwz r4, lbl_80277AB8(r13)
    stwx r5, r4, r0
lbl_801D78DC:
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beq lbl_801D78F0
    lwz r0, 0x8(r3)
    stw r0, 0x8(r4)
lbl_801D78F0:
    lwz r4, 0x18(r9)
    cmplw r4, r3
    bne lbl_801D7910
    lwz r0, 0x0(r3)
    stw r0, 0x18(r9)
    b lbl_801D7924
    b lbl_801D7910
lbl_801D790C:
    mr r4, r0
lbl_801D7910:
    lwz r0, 0x0(r4)
    cmplw r0, r3
    bne lbl_801D790C
    lwz r0, 0x0(r3)
    stw r0, 0x0(r4)
lbl_801D7924:
    lis r5, lbl_8024DB7C@ha
    mr r4, r3
    addi r3, r5, lbl_8024DB7C@l
    bl HSD_ObjFree
lbl_801D7934:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void fn_801D7800(HSD_GObjProc* proc) {
    proc_remove(proc);
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C: solo reparto de registros tras el tope de 15 min. El DOL usa el asm original; el port, el C. */
asm void fn_801D7944(HSD_GObj* gobj) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8024DBA8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r5, lbl_8024DBA8@l
    stw r30, 0x8(r1)
    lwz r4, 0x18(r3)
    b lbl_801D7A94
lbl_801D7968:
    lbz r0, 0x0(r31)
    lwz r30, 0x0(r4)
    extrwi. r3, r0, 1, 24
    bne lbl_801D799C
    lwz r0, lbl_80277AB0(r13)
    cmplw r4, r0
    bne lbl_801D799C
    lis r3, lbl_8024DBA8@ha
    li r4, 0x1
    lbzu r0, lbl_8024DBA8@l(r3)
    rlwimi r0, r4, 5, 26, 26
    stb r0, 0x0(r3)
    b lbl_801D7A90
lbl_801D799C:
    lwz r9, 0x10(r4)
    cmplwi r3, 0x0
    lbz r7, 0xc(r4)
    lbz r8, 0x2(r9)
    beq lbl_801D79C4
    lwz r0, lbl_80277AA8(r13)
    cmplw r4, r0
    bne lbl_801D79C4
    lwz r0, 0x4(r4)
    stw r0, lbl_80277AA8(r13)
lbl_801D79C4:
    lbz r3, lbl_80277A80(r13)
    lwz r6, lbl_80277ABC(r13)
    addi r0, r3, 0x1
    mullw r0, r7, r0
    add r0, r8, r0
    slwi r5, r0, 2
    lwzx r0, r6, r5
    cmplw r4, r0
    bne lbl_801D7A14
    lwz r10, 0x8(r4)
    cmplwi r10, 0x0
    beq lbl_801D7A0C
    lwz r3, 0x10(r10)
    lbz r0, 0x2(r3)
    cmpw r0, r8
    bne lbl_801D7A0C
    stwx r10, r6, r5
    b lbl_801D7A14
lbl_801D7A0C:
    li r0, 0x0
    stwx r0, r6, r5
lbl_801D7A14:
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    beq lbl_801D7A2C
    lwz r0, 0x4(r4)
    stw r0, 0x4(r3)
    b lbl_801D7A3C
lbl_801D7A2C:
    lwz r5, 0x4(r4)
    slwi r0, r7, 2
    lwz r3, lbl_80277AB8(r13)
    stwx r5, r3, r0
lbl_801D7A3C:
    lwz r3, 0x4(r4)
    cmplwi r3, 0x0
    beq lbl_801D7A50
    lwz r0, 0x8(r4)
    stw r0, 0x8(r3)
lbl_801D7A50:
    lwz r3, 0x18(r9)
    cmplw r3, r4
    bne lbl_801D7A70
    lwz r0, 0x0(r4)
    stw r0, 0x18(r9)
    b lbl_801D7A84
    b lbl_801D7A70
lbl_801D7A6C:
    mr r3, r0
lbl_801D7A70:
    lwz r0, 0x0(r3)
    cmplw r0, r4
    bne lbl_801D7A6C
    lwz r0, 0x0(r4)
    stw r0, 0x0(r3)
lbl_801D7A84:
    lis r3, lbl_8024DB7C@ha
    addi r3, r3, lbl_8024DB7C@l
    bl HSD_ObjFree
lbl_801D7A90:
    mr r4, r30
lbl_801D7A94:
    cmplwi r4, 0x0
    bne lbl_801D7968
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void fn_801D7944(HSD_GObj* gobj) {
    HSD_GObjProc* proc;
    HSD_GObjProc* next;

    for (proc = DP(HSD_GObjProc, gobj->proc); proc != NULL; proc = next) {
        next = DP(HSD_GObjProc, proc->child);
        proc_remove(proc);
    }
}
#endif
