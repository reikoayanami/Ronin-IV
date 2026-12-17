/* RKO (27/09/26 11:03) — T5.24: sysdolphin/baselib/dobj.c (0x801A7A9C-0x801A8138, G4NJDA; decomp propio, KAR solo de
 * referencia): objetos de dibujo (DObj, hijos de hsdClass): lista encadenada de pares material (MObj) + polígonos
 * (PObj). Al cargar, el tipo de dibujo (opaco / borde de textura / translúcido) sale del modo de render del MObj. */
#include "sysdolphin/jobj.h"

extern HSD_ObjInfo lbl_80218A10;           /* hsdDObj */
extern HSD_ClassInfo lbl_8021B128;         /* hsdClass */
extern char lbl_80218A58[];                /* "unexpected xlu type" + textos */
extern GPTR(HSD_ClassInfo) lbl_802778B8;    /* clase por defecto fijada */
extern GPTR(HSD_DObj) lbl_802778BC;         /* DObj actual */
extern char lbl_80276BF0[7];               /* "dobj.c" */
extern char lbl_80276BF8[4];               /* "0" */
extern char lbl_80276BFC[5];               /* "dobj" */
void __assert(char* file, int line, char* cond);
void HSD_Panic(char* file, int line, char* msg);
void HSD_PObjRemoveAnimAll(void* pobj, void* anim);
void HSD_MObjAddAnim(void* mobj, void* anim);
void HSD_PObjReqAnimAllByFlags(void* pobj, u32 flags, f32 frame);
void HSD_MObjReqAnimByFlags(void* mobj, u32 flags, f32 frame);
void HSD_AObjInterpretAnim(void* aobj, void* obj, gmem_u32 update);
void HSD_PObjAnimAll(void* pobj);
void HSD_MObjAnim(void* mobj);
void HSD_MObjSetCurrent(void* mobj);
void HSD_DObjDisp(HSD_DObj* dobj, f32* vmtx, f32* pmtx, u32 rendermode);

typedef int (*DObjLoadFn)(HSD_DObj* dobj, HSD_DObjDesc* desc);
typedef void (*ObjFn)(void* obj);

void HSD_DObjSetCurrent(HSD_DObj* dobj) {
    DP_SET(GV(lbl_802778BC), dobj);
}

void HSD_DObjSetFlags(HSD_DObj* dobj, u32 flags) {
    if (dobj != NULL) {
        dobj->flags |= flags;
    }
}

void HSD_DObjClearFlags(HSD_DObj* dobj, u32 flags) {
    if (dobj != NULL) {
        dobj->flags &= ~flags;
    }
}

/* listas de animación paralelas a la de DObj (cada nodo empieza por el puntero al siguiente) */
void HSD_DObjAddAnimAll(HSD_DObj* dobj, gu32* matanim, gu32* shapeanim) {
    HSD_DObj* dp;
    gu32* ma;
    gu32* sa;

    if (dobj == NULL) {
        return;
    }
    for (dp = dobj, ma = matanim, sa = shapeanim; dp != NULL;) {
        if (dp != NULL) {
            HSD_PObjRemoveAnimAll(DP(void, dp->pobj), sa != NULL ? DP(void, sa[1].v) : NULL);
            HSD_MObjAddAnim(DP(void, dp->mobj), ma);
        }
        dp = DP(HSD_DObj, dp->next);
        ma = ma != NULL ? DP(gu32, ma->v) : NULL;
        sa = sa != NULL ? DP(gu32, sa->v) : NULL;
    }
}

void HSD_DObjReqAnimAllByFlags(HSD_DObj* dobj, u32 flags, f32 frame) {
    HSD_DObj* dp;

    if (dobj == NULL) {
        return;
    }
    for (dp = dobj; dp != NULL; dp = DP(HSD_DObj, dp->next)) {
        if (dp != NULL) {
            HSD_PObjReqAnimAllByFlags(DP(void, dp->pobj), flags, frame);
            HSD_MObjReqAnimByFlags(DP(void, dp->mobj), flags, frame);
        }
    }
}

void HSD_DObjAnimAll(HSD_DObj* dobj) {
    HSD_DObj* dp;

    if (dobj == NULL) {
        return;
    }
    for (dp = dobj; dp != NULL; dp = DP(HSD_DObj, dp->next)) {
        if (dp != NULL) {
            HSD_AObjInterpretAnim(DP(void, dp->aobj), dp, HSD_OBJ_INFO(dp)->m44);
            HSD_PObjAnimAll(DP(void, dp->pobj));
            HSD_MObjAnim(DP(void, dp->mobj));
        }
    }
}

static inline void dobj_set_xlu(HSD_DObj* dobj, u32 type) {
    if (dobj != NULL) {
        dobj->flags = (dobj->flags & ~0xE) | type;
    }
}

#if defined(__MWERKS__)
/* NONMATCHING en C: solo reparto de registros (2 palabras). */
asm int DObjLoad(HSD_DObj* dobj, HSD_DObjDesc* desc) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r3, 0x4(r4)
    bl HSD_DObjLoadDesc
    stw r3, 0x4(r30)
    lwz r3, 0x8(r31)
    bl HSD_MObjLoadDesc
    stw r3, 0x8(r30)
    lwz r3, 0xc(r31)
    bl HSD_PObjLoadDesc
    stw r3, 0xc(r30)
    lwz r3, 0x8(r30)
    cmplwi r3, 0x0
    beq lbl_801A7D64
    lwz r4, 0x4(r3)
    lis r0, 0x4000
    rlwinm r3, r4, 0, 1, 2
    cmpw r3, r0
    beq lbl_801A7D0C
    bge lbl_801A7CE0
    cmpwi r3, 0x0
    beq lbl_801A7CF0
    b lbl_801A7D44
lbl_801A7CE0:
    lis r0, 0x6000
    cmpw r3, r0
    beq lbl_801A7D28
    b lbl_801A7D44
lbl_801A7CF0:
    cmplwi r30, 0x0
    beq lbl_801A7D64
    lwz r0, 0x14(r30)
    rlwinm r0, r0, 0, 31, 27
    ori r0, r0, 0x2
    stw r0, 0x14(r30)
    b lbl_801A7D64
lbl_801A7D0C:
    cmplwi r30, 0x0
    beq lbl_801A7D64
    lwz r0, 0x14(r30)
    rlwinm r0, r0, 0, 31, 27
    ori r0, r0, 0x8
    stw r0, 0x14(r30)
    b lbl_801A7D64
lbl_801A7D28:
    cmplwi r30, 0x0
    beq lbl_801A7D64
    lwz r0, 0x14(r30)
    rlwinm r0, r0, 0, 31, 27
    ori r0, r0, 0x4
    stw r0, 0x14(r30)
    b lbl_801A7D64
lbl_801A7D44:
    lis r3, lbl_80218A58@ha
    addi r3, r3, lbl_80218A58@l
    crclr 6
    bl OSReport
    la r3, lbl_80276BF0(r13)
    li r4, 0x13f
    la r5, lbl_80276BF8(r13)
    bl HSD_Panic
lbl_801A7D64:
    lwz r0, 0x14(r1)
    li r3, 0x0
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
int DObjLoad(HSD_DObj* dobj, HSD_DObjDesc* desc) {
    DP_SET(dobj->next, HSD_DObjLoadDesc(DP(HSD_DObjDesc, desc->next)));
    DP_SET(dobj->mobj, HSD_MObjLoadDesc(DP(void, desc->mobjdesc)));
    DP_SET(dobj->pobj, HSD_PObjLoadDesc(DP(void, desc->pobjdesc)));
    if (dobj->mobj != 0) {
        switch (DP(gu32, dobj->mobj)[1].v & 0x60000000) {
        case 0:
            dobj_set_xlu(dobj, 2);
            break;
        case 0x40000000:
            dobj_set_xlu(dobj, 8);
            break;
        case 0x60000000:
            dobj_set_xlu(dobj, 4);
            break;
        default:
            OSReport(lbl_80218A58);
            HSD_Panic(lbl_80276BF0, 0x13F, lbl_80276BF8);
            break;
        }
    }
    return 0;
}
#endif

HSD_DObj* HSD_DObjLoadDesc(HSD_DObjDesc* desc) {
    HSD_ClassInfo* info;
    HSD_DObj* dobj;

    if (desc == NULL) {
        return NULL;
    }
    if (desc->class_name == 0 || (info = hsdSearchClassInfo(DP(char, desc->class_name))) == NULL) {
        dobj = HSD_DObjAlloc();
    } else {
        dobj = (HSD_DObj*)hsdNew(info);
        if (dobj == NULL) {
            __assert(lbl_80276BF0, 0x181, lbl_80276BFC);
        }
    }
    GFNCALL(DObjLoadFn, HSD_OBJ_INFO(dobj)->m40)(dobj, desc);
    return dobj;
}

void HSD_DObjRemoveAll(HSD_DObj* dobj) {
    HSD_DObj* next;

    for (; dobj != NULL; dobj = next) {
        next = DP(HSD_DObj, dobj->next);
        if (dobj != NULL) {
            GFNCALL(ObjFn, HSD_OBJ_INFO(dobj)->parent.release)(dobj);
            GFNCALL(ObjFn, HSD_OBJ_INFO(dobj)->parent.destroy)(dobj);
        }
    }
}

HSD_DObj* HSD_DObjAlloc(void) {
    HSD_DObj* dobj = (HSD_DObj*)hsdNew(GVP(HSD_ClassInfo, lbl_802778B8) != NULL ? GVP(HSD_ClassInfo, lbl_802778B8)
                                                                             : (HSD_ClassInfo*)&lbl_80218A10);

    if (dobj == NULL) {
        __assert(lbl_80276BF0, 0x214, lbl_80276BFC);
    }
    return dobj;
}

void HSD_DObjResolveRefsAll(HSD_DObj* dobj, HSD_DObjDesc* desc) {
    for (; dobj != NULL && desc != NULL;
         dobj = DP(HSD_DObj, dobj->next), desc = DP(HSD_DObjDesc, desc->next)) {
        if (dobj != NULL && desc != NULL) {
            HSD_PObjResolveRefsAll(DP(void, dobj->pobj), DP(void, desc->pobjdesc));
        }
    }
}

void HSD_DObjDisp(HSD_DObj* dobj, f32* vmtx, f32* pmtx, u32 rendermode) {
    u32 no_mobj;
    HSD_Obj* pobj;

    HSD_MObjSetCurrent(DP(void, dobj->mobj));
    no_mobj = rendermode & 0x04000000;
    if (no_mobj == 0) {
        GFNCALL(void (*)(void*, u32), HSD_OBJ_INFO(DP(void, dobj->mobj))->m3C)(DP(void, dobj->mobj), rendermode);
    }
    for (pobj = DP(HSD_Obj, dobj->pobj); pobj != NULL; pobj = DP(HSD_Obj, ((gu32*)pobj)[1].v)) {
        GFNCALL(void (*)(void*, f32*, f32*, u32), HSD_OBJ_INFO(pobj)->m3C)(pobj, vmtx, pmtx, rendermode);
    }
    if (no_mobj == 0) {
        GFNCALL(void (*)(void*, u32), HSD_OBJ_INFO(DP(void, dobj->mobj))->m50)(DP(void, dobj->mobj), rendermode);
    }
    HSD_MObjSetCurrent(NULL);
}

void DObjRelease(HSD_DObj* dobj) {
    HSD_MObjRemove(DP(void, dobj->mobj));
    HSD_PObjRemoveAll(DP(void, dobj->pobj));
    HSD_AObjRemove(DP(void, dobj->aobj));
    GFNCALL(ObjFn, DP(HSD_ClassInfo, lbl_80218A10.parent.parent)->release)(dobj);
}

void DObjAmnesia(HSD_ClassInfo* info) {
    if (info == GVP(HSD_ClassInfo, lbl_802778B8)) {
        DP_SET(GV(lbl_802778B8), NULL);
    }
    GFNCALL(void (*)(HSD_ClassInfo*), DP(HSD_ClassInfo, lbl_80218A10.parent.parent)->amnesia)(info);
}

#if defined(__MWERKS__)
/* NONMATCHING en C: el original direcciona la clase y sus textos desde una base común del .data de la TU. */
asm void DObjInfoInit(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80218A10@ha
    lis r3, lbl_8021B128@ha
    stw r0, 0x14(r1)
    li r7, 0x48
    li r8, 0x18
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80218A10@l
    addi r4, r3, lbl_8021B128@l
    addi r3, r31, 0x0
    addi r5, r31, 0xfc
    addi r6, r31, 0x114
    bl hsdInitClassInfo
    lis r6, DObjRelease@ha
    lis r5, DObjAmnesia@ha
    lis r4, HSD_DObjDisp@ha
    lis r3, DObjLoad@ha
    addi r7, r6, DObjRelease@l
    addi r6, r31, 0x0
    addi r5, r5, DObjAmnesia@l
    addi r4, r4, HSD_DObjDisp@l
    addi r0, r3, DObjLoad@l
    stw r7, 0x30(r6)
    stw r5, 0x38(r6)
    stw r4, 0x3c(r6)
    stw r0, 0x40(r6)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void DObjInfoInit(void) {
    hsdInitClassInfo(&lbl_80218A10.parent, &lbl_8021B128, GP_RAW(char, GA_RAW(&lbl_80218A10) + 0xFC),
                     GP_RAW(char, GA_RAW(&lbl_80218A10) + 0x114), 0x48, sizeof(HSD_DObj));
    lbl_80218A10.parent.release = GFNU(DObjRelease);
    lbl_80218A10.parent.amnesia = GFNU(DObjAmnesia);
    lbl_80218A10.m3C = GFNU(HSD_DObjDisp);
    lbl_80218A10.m40 = GFNU(DObjLoad);
}
#endif

