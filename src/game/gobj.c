/* RKO (27/09/26 12:15) — T5.25: game/gobj.c (0x801D902C-0x801D975C, G4NJDA; decomp propio): el bucle de procesos por frame (cada
 * s_link en orden; un proceso corre una vez por fase de frame 0-2 y lo que pida sobre su GObj se aplica al volver), el
 * dibujo por cámaras (bits de gx_link de la cámara) y la inicialización del sistema de GObj (tablas por p_link, gx_link
 * y s_link, reservas, tipos de objeto de HSD con sus funciones de liberación). C en el DOL. */
#include "game/gobj.h"
#include "sysdolphin/jobj.h"
#include "sysdolphin/objalloc.h"

extern gu32 lbl_8021BB80[4];     /* liberación de los 4 tipos de objeto de HSD */
extern HSD_ObjKindNode lbl_8021BBA0;
extern HSD_GObjLibInitDataType lbl_80276FB0; /* inicialización por defecto (8 B) */
extern u8 lbl_80277AC0;          /* tipos de objeto de HSD */
extern u8 lbl_80277AC1;
extern u8 lbl_80277AC2;
extern u8 lbl_80277AC3;
void* HSD_Alloc(u32 size);

#define DEFERRED_WORD (((gu32*)&lbl_8024DBA8)->v)

void wP_RunObjectFrameFunctions(void) {
    s32 i;
    HSD_GObjProc* proc;

    if (++lbl_80277AB4 > 2) {
        lbl_80277AB4 = 0;
    }
    for (i = 0; i <= lbl_80277A80.gproc_pri_max; i++) {
        lbl_80277AAC = i;
        for (proc = DP(HSD_GObjProc, GARR(lbl_80277AB8, i)); proc != NULL; proc = GVP(HSD_GObjProc, lbl_80277AA8)) {
            GV(lbl_80277AA8) = proc->next;
            if (proc->skip != lbl_80277AB4) {
                proc->skip = lbl_80277AB4;
                if (!proc->flag_b7 && !proc->flag_b6) {
                    GV(lbl_80277A94) = proc->gobj;
                    DP_SET(GV(lbl_80277AB0), proc);
                    GFNCALL(GObjProcFn, proc->on_invoke)(DP(HSD_GObj, proc->gobj));
                    GV(lbl_80277AA8) = proc->next;
                    if (DEFERRED_WORD != 0) {
                        lbl_8024DBA8.running = 1;
                        if (lbl_8024DBA8.destroy) {
                            fn_801D7E68(DP(HSD_GObj, proc->gobj));
                        } else {
                            if (lbl_8024DBA8.move) {
                                fn_801D7F50(lbl_8024DBA8.type, DP(HSD_GObj, proc->gobj), lbl_8024DBA8.p_link,
                                            lbl_8024DBA8.priority, DP(HSD_GObj, lbl_8024DBA8.other));
                            }
                            if (lbl_8024DBA8.remove_proc) {
                                fn_801D7800(proc);
                            }
                        }
                        DEFERRED_WORD = 0;
                    }
                    GV(lbl_80277A94) = 0;
                    GV(lbl_80277AB0) = 0;
                }
            }
        }
    }
}

u32 fn_801D91A0(int kind) {
    return lbl_8021BB80[kind].v;
}

/* dibujar los gx_link que marca la cámara, una vez por cada bit de pass_mask */
void fn_801D91B4(HSD_GObj* camera, u32 pass_mask) {
    HSD_GObj* save;
    int pass;
    u64 prios;
    int link;
    HSD_GObj* gobj;

    for (pass = 0; pass_mask != 0; pass_mask >>= 1, pass++) {
        if (!(pass_mask & 1)) {
            continue;
        }
        for (prios = camera->gxlink_prios, link = 0; prios != 0; prios >>= 1, link++) {
            if (!(prios & 1)) {
                continue;
            }
            for (gobj = DP(HSD_GObj, GARR(lbl_80277A9C, link)); gobj != NULL; gobj = DP(HSD_GObj, gobj->next_gx)) {
                if (gobj->render_cb != 0) {
                    save = GVP(HSD_GObj, lbl_80277A8C);
                    DP_SET(GV(lbl_80277A8C), gobj);
                    GFNCALL(GObjRenderFn, gobj->render_cb)(gobj, pass);
                    DP_SET(GV(lbl_80277A8C), save);
                }
            }
        }
    }
}

/* dibujar el gx_link extra (el máximo + 1) */
void fn_801D92A8(void) {
    HSD_GObj* save;
    HSD_GObj* gobj;

    for (gobj = DP(HSD_GObj, GARR(lbl_80277A9C, lbl_80277A80.gx_link_max + 1)); gobj != NULL;
         gobj = DP(HSD_GObj, gobj->next_gx)) {
        if (gobj->render_cb != 0) {
            save = GVP(HSD_GObj, lbl_80277A90);
            DP_SET(GV(lbl_80277A90), gobj);
            GFNCALL(GObjRenderFn, gobj->render_cb)(gobj, 0);
            DP_SET(GV(lbl_80277A90), save);
        }
    }
}

/* liberación de objetos de HSD (hsdObj): soltar la referencia y destruir si era la última */
static inline void obj_unref(HSD_Obj* obj) {
    if (obj != NULL) {
        u16 rc = obj->ref_count;
        int last = rc == HSD_OBJ_NOREF;

        last = last ? last : (obj->ref_count = rc - 1, rc == 0);
        if (last && obj != NULL) {
            GFNCALL(GObjRemoveFn, HSD_OBJ_INFO(obj)->parent.release)(obj);
            GFNCALL(GObjRemoveFn, HSD_OBJ_INFO(obj)->parent.destroy)(obj);
        }
    }
}

void fn_801D9328(HSD_Obj* obj) {
    obj_unref(obj);
}

void fn_801D93C0(HSD_Obj* obj) {
    obj_unref(obj);
}

u8 fn_801D94A0(HSD_GObjLibInitDataType* init, HSD_ObjKindNode* node);

void fn_801D9458(HSD_GObjLibInitDataType* init) {
    u8 base = fn_801D94A0(init, &lbl_8021BBA0);

    lbl_80277AC3 = base++;
    lbl_80277AC2 = base++;
    lbl_80277AC1 = base++;
    lbl_80277AC0 = base;
}

/* añadir un nodo de tipos de objeto al final; devuelve el primer índice que le toca */
u8 fn_801D94A0(HSD_GObjLibInitDataType* init, HSD_ObjKindNode* node) {
    gu32* pp = (gu32*)((u8*)init + 4);
    u8 n = 0;

    while (pp->v != 0) {
        n += DP(HSD_ObjKindNode, pp->v)->count;
        pp = DP(gu32, pp->v);
    }
    pp->v = GADDR(node);
    DP(HSD_ObjKindNode, pp->v)->next = 0;
    return n;
}

void fn_801D94D8(HSD_GObjLibInitDataType* init) {
    *init = lbl_80276FB0;
}

#if defined(__MWERKS__)
/* NONMATCHING en C: copia de 8 B de la inicialización a dos globales y contadores de los bucles (105 palabras). El DOL usa el asm original; el port, el C. */
asm void fn_801D94EC(HSD_GObjLibInitDataType* init) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_801D9458
    lwz r3, 0x0(r31)
    lwz r0, 0x4(r31)
    stw r3, lbl_80277A80(r13)
    stw r0, lbl_80277A84(r13)
    lbz r3, 0x0(r31)
    addi r0, r3, 0x1
    slwi r3, r0, 2
    bl HSD_Alloc
    stw r3, lbl_80277AA4(r13)
    lbz r3, 0x0(r31)
    addi r0, r3, 0x1
    slwi r3, r0, 2
    bl HSD_Alloc
    li r5, 0x0
    stw r3, lbl_80277AA0(r13)
    mr r4, r5
    li r6, 0x0
    b lbl_801D9564
lbl_801D954C:
    lwz r3, lbl_80277AA0(r13)
    addi r6, r6, 0x1
    stwx r4, r3, r5
    lwz r3, lbl_80277AA4(r13)
    stwx r4, r3, r5
    addi r5, r5, 0x4
lbl_801D9564:
    lbz r3, 0x0(r31)
    addi r0, r3, 0x1
    cmpw r6, r0
    blt lbl_801D954C
    lbz r3, 0x1(r31)
    addi r0, r3, 0x2
    slwi r3, r0, 2
    bl HSD_Alloc
    stw r3, lbl_80277A9C(r13)
    lbz r3, 0x1(r31)
    addi r0, r3, 0x2
    slwi r3, r0, 2
    bl HSD_Alloc
    li r6, 0x0
    stw r3, lbl_80277A98(r13)
    mr r5, r6
    mr r4, r6
    b lbl_801D95C4
lbl_801D95AC:
    lwz r3, lbl_80277A98(r13)
    addi r6, r6, 0x1
    stwx r4, r3, r5
    lwz r3, lbl_80277A9C(r13)
    stwx r4, r3, r5
    addi r5, r5, 0x4
lbl_801D95C4:
    lbz r3, 0x1(r31)
    addi r0, r3, 0x2
    cmpw r6, r0
    blt lbl_801D95AC
    lbz r3, 0x2(r31)
    addi r0, r3, 0x1
    slwi r3, r0, 2
    bl HSD_Alloc
    li r6, 0x0
    stw r3, lbl_80277AB8(r13)
    mr r4, r6
    mr r0, r6
    b lbl_801D9608
lbl_801D95F8:
    lwz r3, lbl_80277AB8(r13)
    addi r6, r6, 0x1
    stwx r0, r3, r4
    addi r4, r4, 0x4
lbl_801D9608:
    lbz r3, 0x2(r31)
    addi r5, r3, 0x1
    cmpw r6, r5
    blt lbl_801D95F8
    lbz r3, 0x0(r31)
    slwi r0, r5, 2
    addi r3, r3, 0x1
    mullw r3, r3, r0
    bl HSD_Alloc
    li r7, 0x0
    stw r3, lbl_80277ABC(r13)
    mr r6, r7
    mr r5, r7
    b lbl_801D9650
lbl_801D9640:
    lwz r3, lbl_80277ABC(r13)
    addi r7, r7, 0x1
    stwx r5, r3, r6
    addi r6, r6, 0x4
lbl_801D9650:
    lbz r4, 0x2(r31)
    lbz r3, 0x0(r31)
    addi r4, r4, 0x1
    addi r0, r3, 0x1
    mullw r0, r4, r0
    cmpw r7, r0
    blt lbl_801D9640
    lis r3, lbl_8024DB50@ha
    li r4, 0x38
    addi r3, r3, lbl_8024DB50@l
    li r5, 0x4
    bl HSD_ObjAllocInit
    lis r3, lbl_8024DB7C@ha
    li r4, 0x18
    addi r3, r3, lbl_8024DB7C@l
    li r5, 0x4
    bl HSD_ObjAllocInit
    lwz r4, 0x4(r31)
    li r3, 0x0
    b lbl_801D96AC
lbl_801D96A0:
    lbz r0, 0x4(r4)
    lwz r4, 0x0(r4)
    add r3, r3, r0
lbl_801D96AC:
    cmplwi r4, 0x0
    bne lbl_801D96A0
    cmpwi r3, 0x0
    beq lbl_801D9720
    slwi r3, r3, 2
    bl HSD_Alloc
    stw r3, lbl_80277A88(r13)
    li r8, 0x0
    lwz r9, 0x4(r31)
    b lbl_801D9714
lbl_801D96D4:
    li r7, 0x0
    mr r6, r8
    mr r5, r7
    b lbl_801D9704
lbl_801D96E4:
    lwz r4, 0x8(r9)
    addi r7, r7, 0x1
    lwz r3, lbl_80277A88(r13)
    addi r8, r8, 0x4
    lwzx r0, r4, r5
    addi r5, r5, 0x4
    stwx r0, r3, r6
    addi r6, r6, 0x4
lbl_801D9704:
    lbz r0, 0x4(r9)
    cmpw r7, r0
    blt lbl_801D96E4
    lwz r9, 0x0(r9)
lbl_801D9714:
    cmplwi r9, 0x0
    bne lbl_801D96D4
    b lbl_801D9728
lbl_801D9720:
    li r0, 0x0
    stw r0, lbl_80277A88(r13)
lbl_801D9728:
    li r0, 0x0
    lis r3, lbl_8024DBA8@ha
    stw r0, lbl_80277AB4(r13)
    stw r0, lbl_80277A94(r13)
    stw r0, lbl_80277AB0(r13)
    stw r0, lbl_8024DBA8@l(r3)
    stw r0, lbl_80277A90(r13)
    stw r0, lbl_80277A8C(r13)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void fn_801D94EC(HSD_GObjLibInitDataType* init) {
    HSD_ObjKindNode* node;
    s32 i;
    s32 n;
    s32 k;

    fn_801D9458(init);
    lbl_80277A80 = *(HSD_GObjLinkMax*)init;
    GV(lbl_80277A84) = init->kinds;
    DP_SET(GV(lbl_80277AA4), HSD_Alloc((init->p_link_max + 1) * 4));
    DP_SET(GV(lbl_80277AA0), HSD_Alloc((init->p_link_max + 1) * 4));
    for (i = 0; i < init->p_link_max + 1; i++) {
        GARR(lbl_80277AA0, i) = 0;
        GARR(lbl_80277AA4, i) = 0;
    }
    DP_SET(GV(lbl_80277A9C), HSD_Alloc((init->gx_link_max + 2) * 4));
    DP_SET(GV(lbl_80277A98), HSD_Alloc((init->gx_link_max + 2) * 4));
    for (i = 0; i < init->gx_link_max + 2; i++) {
        GARR(lbl_80277A98, i) = 0;
        GARR(lbl_80277A9C, i) = 0;
    }
    DP_SET(GV(lbl_80277AB8), HSD_Alloc((init->gproc_pri_max + 1) * 4));
    for (i = 0; i < init->gproc_pri_max + 1; i++) {
        GARR(lbl_80277AB8, i) = 0;
    }
    DP_SET(GV(lbl_80277ABC), HSD_Alloc((init->p_link_max + 1) * ((init->gproc_pri_max + 1) * 4)));
    for (i = 0; i < (init->gproc_pri_max + 1) * (init->p_link_max + 1); i++) {
        GARR(lbl_80277ABC, i) = 0;
    }
    HSD_ObjAllocInit(&lbl_8024DB50, sizeof(HSD_GObj), 4);
    HSD_ObjAllocInit(&lbl_8024DB7C, sizeof(HSD_GObjProc), 4);
    for (node = DP(HSD_ObjKindNode, init->kinds), n = 0; node != NULL; node = DP(HSD_ObjKindNode, node->next)) {
        n += node->count;
    }
    if (n != 0) {
        DP_SET(GV(lbl_80277A88), HSD_Alloc(n * 4));
        for (node = DP(HSD_ObjKindNode, init->kinds), n = 0; node != NULL; node = DP(HSD_ObjKindNode, node->next)) {
            for (k = 0; k < node->count; k++) {
                GARR(lbl_80277A88, n++) = DP(gu32, node->remove)[k].v;
            }
        }
    } else {
        GV(lbl_80277A88) = 0;
    }
    lbl_80277AB4 = 0;
    GV(lbl_80277A94) = 0;
    GV(lbl_80277AB0) = 0;
    DEFERRED_WORD = 0;
    GV(lbl_80277A90) = 0;
    GV(lbl_80277A8C) = 0;
}
#endif
