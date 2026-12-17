/* RKO (27/09/26 11:10) — T5.24: trozo de game/pobj.c (0x801B7C00-0x801B8178, G4NJDA; decomp propio, KAR solo de
 * referencia): carga de la lista de polígonos (PObj) desde sus descriptores. Según el tipo, el PObj lleva la JObj de
 * la que cuelga (piel rígida: se resuelve después por ID), un conjunto de formas (animación de formas, copiado) o
 * listas de envolventes (JObj + peso por vértice, construidas en listas SList). */
#include "sysdolphin/mobj.h"
#include "sysdolphin/objalloc.h"

extern HSD_ObjInfo lbl_80219D58;           /* hsdPObj + textos */
extern const gf32 lbl_8027BFF8;             /* 0.0f */
extern char lbl_80276CE8[7];               /* "pobj.c" */
extern char lbl_80276CF0[5];               /* "pobj" */
void __assert(char* file, int line, char* cond);
void HSD_Panic(char* file, int line, char* msg);
void* memset(void* p, int c, GSIZE n);
void* HSD_Alloc(u32 size);
#define POBJ_STR ((char*)&lbl_80219D58)

typedef int (*PObjLoadFn)(HSD_PObj* pobj, HSD_PObjDesc* desc);
typedef void (*ObjFn)(void* obj);

#if !defined(__MWERKS__)
/* port: lo que el DOL lleva dentro del asm de PObjLoad */
static HSD_ShapeSet* shapeset_load(HSD_ShapeSet* desc) {
    HSD_ShapeSet* ss = (HSD_ShapeSet*)hsdAllocMemPiece(sizeof(HSD_ShapeSet));

    if (ss == NULL) {
        __assert(lbl_80276CE8, 0x1E2, POBJ_STR + 0x58);
    }
    memset(ss, 0, sizeof(HSD_ShapeSet));
    ss->flags = desc->flags;
    ss->nb_shape = desc->nb_shape;
    ss->nb_vertex_index = desc->nb_vertex_index;
    ss->vertex_desc = desc->vertex_desc;
    ss->vertex_idx_list = desc->vertex_idx_list;
    ss->nb_normal_index = desc->nb_normal_index;
    ss->normal_desc = desc->normal_desc;
    ss->normal_idx_list = desc->normal_idx_list;
    if (ss->flags & 2) {
        typedef struct DISC_STRUCT { f32 v; } gf32;
        gf32* blend = (gf32*)HSD_Alloc(ss->nb_shape * 4);
        int i;

        ss->blend = GADDR(blend);
        for (i = 0; i < ss->nb_shape; i++) {
            blend[i].v = lbl_8027BFF8.v;
        }
    } else {
        union { f32 f; u32 u; } b;

        b.f = lbl_8027BFF8.v;
        ss->blend = b.u;
    }
    return ss;
}

static HSD_SList* envelope_load(gu32* desc) {
    HSD_SList* head = NULL;
    HSD_SList* last = NULL;

    if (desc == NULL) {
        return NULL;
    }
    for (; desc->v != 0; desc++) {
        HSD_EnvelopeDesc* ed = DP(HSD_EnvelopeDesc, desc->v);
        HSD_Envelope* envs = NULL;
        HSD_Envelope* elast = NULL;
        HSD_SList* list;

        for (; ed->joint != 0; ed++) {
            HSD_Envelope* env = (HSD_Envelope*)hsdAllocMemPiece(sizeof(HSD_Envelope));

            if (env == NULL) {
                __assert(lbl_80276CE8, 0x1A9, POBJ_STR + 0x4C);
            }
            memset(env, 0, sizeof(HSD_Envelope));
            if (elast != NULL) {
                DP_SET(elast->next, env);
            } else {
                envs = env;
            }
            env->weight = ed->weight;
            elast = env;
        }
        list = (HSD_SList*)HSD_SListAlloc();
        if (last != NULL) {
            DP_SET(last->next, list);
        } else {
            head = list;
        }
        DP_SET(list->data, envs);
        last = list;
    }
    return head;
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C: textos por base común del .data de la TU e inline de referencias. El DOL usa el asm original; el port, el C. */
asm int PObjLoad(HSD_PObj* pobj, HSD_PObjDesc* desc) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    mr r25, r4
    mr r31, r3
    lis r4, lbl_80219D58@ha
    lwz r3, 0x4(r25)
    addi r30, r4, lbl_80219D58@l
    bl HSD_PObjLoadDesc
    stw r3, 0x4(r31)
    lwz r0, 0x8(r25)
    stw r0, 0x8(r31)
    lhz r0, 0xc(r25)
    sth r0, 0xc(r31)
    lhz r0, 0xe(r25)
    sth r0, 0xe(r31)
    lwz r0, 0x10(r25)
    stw r0, 0x10(r31)
    lhz r0, 0xc(r31)
    rlwinm r0, r0, 0, 18, 19
    cmpwi r0, 0x1000
    beq lbl_801B7C7C
    bge lbl_801B7C70
    cmpwi r0, 0x0
    beq lbl_801B7E18
    b lbl_801B7E08
lbl_801B7C70:
    cmpwi r0, 0x2000
    beq lbl_801B7D4C
    b lbl_801B7E08
lbl_801B7C7C:
    lwz r29, 0x14(r25)
    li r3, 0x20
    bl hsdAllocMemPiece
    mr. r26, r3
    bne lbl_801B7CA0
    addi r5, r30, 0x58
    la r3, lbl_80276CE8(r13)
    li r4, 0x1e2
    bl __assert
lbl_801B7CA0:
    mr r3, r26
    li r4, 0x0
    li r5, 0x20
    bl memset
    lhz r0, 0x0(r29)
    sth r0, 0x0(r26)
    lhz r0, 0x2(r29)
    sth r0, 0x2(r26)
    lwz r0, 0x4(r29)
    stw r0, 0x4(r26)
    lwz r0, 0x8(r29)
    stw r0, 0x8(r26)
    lwz r0, 0xc(r29)
    stw r0, 0xc(r26)
    lwz r0, 0x10(r29)
    stw r0, 0x10(r26)
    lwz r0, 0x14(r29)
    stw r0, 0x14(r26)
    lwz r0, 0x18(r29)
    stw r0, 0x18(r26)
    lhz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_801B7D3C
    lhz r0, 0x2(r26)
    slwi r3, r0, 2
    bl HSD_Alloc
    li r4, 0x0
    stw r3, 0x1c(r26)
    lfs f0, lbl_8027BFF8(r2)
    mr r5, r4
    b lbl_801B7D2C
lbl_801B7D1C:
    lwz r3, 0x1c(r26)
    addi r4, r4, 0x1
    stfsx f0, r3, r5
    addi r5, r5, 0x4
lbl_801B7D2C:
    lhz r0, 0x2(r26)
    cmpw r4, r0
    blt lbl_801B7D1C
    b lbl_801B7D44
lbl_801B7D3C:
    lfs f0, lbl_8027BFF8(r2)
    stfs f0, 0x1c(r26)
lbl_801B7D44:
    stw r26, 0x14(r31)
    b lbl_801B7E18
lbl_801B7D4C:
    lwz r26, 0x14(r25)
    li r0, 0x0
    addi r27, r1, 0x8
    cmplwi r26, 0x0
    stw r0, 0x8(r1)
    bne lbl_801B7DF0
    b lbl_801B7E00
    b lbl_801B7DF0
lbl_801B7D6C:
    li r0, 0x0
    addi r28, r1, 0xc
    stw r0, 0xc(r1)
    lwz r29, 0x0(r26)
    b lbl_801B7DC8
lbl_801B7D80:
    li r3, 0xc
    bl hsdAllocMemPiece
    mr. r25, r3
    bne lbl_801B7DA0
    addi r5, r30, 0x4c
    la r3, lbl_80276CE8(r13)
    li r4, 0x1a9
    bl __assert
lbl_801B7DA0:
    mr r3, r25
    li r4, 0x0
    li r5, 0xc
    bl memset
    stw r25, 0x0(r28)
    lfs f0, 0x4(r29)
    addi r29, r29, 0x8
    lwz r3, 0x0(r28)
    stfs f0, 0x8(r3)
    lwz r28, 0x0(r28)
lbl_801B7DC8:
    lwz r0, 0x0(r29)
    cmplwi r0, 0x0
    bne lbl_801B7D80
    bl HSD_SListAlloc
    stw r3, 0x0(r27)
    addi r26, r26, 0x4
    lwz r0, 0xc(r1)
    lwz r3, 0x0(r27)
    stw r0, 0x4(r3)
    lwz r27, 0x0(r27)
lbl_801B7DF0:
    lwz r0, 0x0(r26)
    cmplwi r0, 0x0
    bne lbl_801B7D6C
    lwz r0, 0x8(r1)
lbl_801B7E00:
    stw r0, 0x14(r31)
    b lbl_801B7E18
lbl_801B7E08:
    addi r5, r30, 0x64
    la r3, lbl_80276CE8(r13)
    li r4, 0x22a
    bl HSD_Panic
lbl_801B7E18:
    li r3, 0x1
    bl _HSD_NeedCacheInvalidate
    li r3, 0x0
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
int PObjLoad(HSD_PObj* pobj, HSD_PObjDesc* desc) {
    DP_SET(pobj->next, HSD_PObjLoadDesc(DP(HSD_PObjDesc, desc->next)));
    pobj->verts = desc->verts;
    pobj->flags = desc->flags;
    pobj->n_display = desc->n_display;
    pobj->display = desc->display;
    switch (pobj->flags & POBJ_TYPE_MASK) {
    case POBJ_SKIN:
        break;
    case POBJ_SHAPEANIM:
        DP_SET(pobj->u, shapeset_load(DP(HSD_ShapeSet, desc->u)));
        break;
    case POBJ_ENVELOPE:
        DP_SET(pobj->u, envelope_load(DP(gu32, desc->u)));
        break;
    default:
        HSD_Panic(lbl_80276CE8, 0x22A, POBJ_STR + 0x64);
        break;
    }
    _HSD_NeedCacheInvalidate(1);
    return 0;
}
#endif

HSD_PObj* HSD_PObjLoadDesc(HSD_PObjDesc* desc) {
    HSD_ClassInfo* info;
    HSD_PObj* pobj;

    if (desc != NULL) {
        if (desc->class_name == 0 || (info = hsdSearchClassInfo(DP(char, desc->class_name))) == NULL) {
            pobj = HSD_PObjAlloc();
        } else {
            pobj = (HSD_PObj*)hsdNew(info);
            if (pobj == NULL) {
                __assert(lbl_80276CE8, 0x247, lbl_80276CF0);
            }
        }
        GFNCALL(PObjLoadFn, HSD_OBJ_INFO(pobj)->m44)(pobj, desc);
        return pobj;
    }
    return NULL;
}

void HSD_PObjRemoveAll(HSD_PObj* pobj) {
    HSD_PObj* next;

    for (; pobj != NULL; pobj = next) {
        next = DP(HSD_PObj, pobj->next);
        if (pobj != NULL) {
            GFNCALL(ObjFn, HSD_OBJ_INFO(pobj)->parent.release)(pobj);
            GFNCALL(ObjFn, HSD_OBJ_INFO(pobj)->parent.destroy)(pobj);
        }
    }
}

HSD_PObj* HSD_PObjAlloc(void) {
    extern GPTR(HSD_ClassInfo) lbl_80277978;
    HSD_PObj* pobj = (HSD_PObj*)hsdNew(GVP(HSD_ClassInfo, lbl_80277978) != NULL ? GVP(HSD_ClassInfo, lbl_80277978)
                                                                             : (HSD_ClassInfo*)&lbl_80219D58);

    if (pobj == NULL) {
        __assert(lbl_80276CE8, 0x2A9, lbl_80276CF0);
    }
    return pobj;
}

/* referencia individual a la JObj (object.h) */
static inline void jobj_iref_inc(HSD_JObj* jobj) {
    jobj->object.ref_count_individual++;
    if (jobj->object.ref_count_individual == 0) {
        __assert(POBJ_STR + 0xAC, 0x9E, POBJ_STR + 0xB8);
    }
}

#if defined(__MWERKS__)
/* NONMATCHING en C: textos por base común del .data de la TU e inline de referencias. El DOL usa el asm original; el port, el C. */
asm void HSD_PObjResolveRefsAll(HSD_PObj* pobj, HSD_PObjDesc* desc) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    lis r5, lbl_80219D58@ha
    mr r30, r3
    mr r31, r4
    addi r29, r5, lbl_80219D58@l
    b lbl_801B8150
lbl_801B7FCC:
    cmplwi r30, 0x0
    beq lbl_801B8148
    cmplwi r31, 0x0
    beq lbl_801B8148
    lhz r0, 0xc(r30)
    rlwinm r0, r0, 0, 18, 19
    cmpwi r0, 0x2000
    beq lbl_801B7FFC
    bge lbl_801B8148
    cmpwi r0, 0x0
    beq lbl_801B80CC
    b lbl_801B8148
lbl_801B7FFC:
    lwz r27, 0x14(r30)
    lwz r26, 0x14(r31)
    cmplwi r27, 0x0
    beq lbl_801B8148
    cmplwi r26, 0x0
    bne lbl_801B80B4
    b lbl_801B8148
    b lbl_801B80B4
lbl_801B801C:
    lwz r28, 0x4(r27)
    b lbl_801B8098
lbl_801B8024:
    lwz r3, 0x4(r28)
    bl HSD_JObjUnrefThis
    lwz r4, 0x0(r25)
    li r3, 0x0
    li r5, 0x0
    bl HSD_IDGetDataFromTable
    stw r3, 0x4(r28)
    lwz r0, 0x4(r28)
    cmplwi r0, 0x0
    bne lbl_801B805C
    addi r5, r29, 0xa0
    la r3, lbl_80276CE8(r13)
    li r4, 0x2ca
    bl __assert
lbl_801B805C:
    lwz r4, 0x4(r28)
    cmplwi r4, 0x0
    beq lbl_801B8090
    lhz r3, 0x6(r4)
    addi r0, r3, 0x1
    sth r0, 0x6(r4)
    lhz r0, 0x6(r4)
    cmplwi r0, 0x0
    bne lbl_801B8090
    addi r3, r29, 0xac
    addi r5, r29, 0xb8
    li r4, 0x9e
    bl __assert
lbl_801B8090:
    lwz r28, 0x0(r28)
    addi r25, r25, 0x8
lbl_801B8098:
    cmplwi r28, 0x0
    beq lbl_801B80AC
    lwz r0, 0x0(r25)
    cmplwi r0, 0x0
    bne lbl_801B8024
lbl_801B80AC:
    lwz r27, 0x0(r27)
    addi r26, r26, 0x4
lbl_801B80B4:
    cmplwi r27, 0x0
    beq lbl_801B8148
    lwz r25, 0x0(r26)
    cmplwi r25, 0x0
    bne lbl_801B801C
    b lbl_801B8148
lbl_801B80CC:
    lwz r3, 0x14(r30)
    bl HSD_JObjUnrefThis
    li r0, 0x0
    stw r0, 0x14(r30)
    lwz r4, 0x14(r31)
    cmplwi r4, 0x0
    beq lbl_801B8148
    li r3, 0x0
    li r5, 0x0
    bl HSD_IDGetDataFromTable
    stw r3, 0x14(r30)
    lwz r0, 0x14(r30)
    cmplwi r0, 0x0
    bne lbl_801B8114
    addi r5, r29, 0xe0
    la r3, lbl_80276CE8(r13)
    li r4, 0x2e5
    bl __assert
lbl_801B8114:
    lwz r4, 0x14(r30)
    cmplwi r4, 0x0
    beq lbl_801B8148
    lhz r3, 0x6(r4)
    addi r0, r3, 0x1
    sth r0, 0x6(r4)
    lhz r0, 0x6(r4)
    cmplwi r0, 0x0
    bne lbl_801B8148
    addi r3, r29, 0xac
    addi r5, r29, 0xb8
    li r4, 0x9e
    bl __assert
lbl_801B8148:
    lwz r30, 0x4(r30)
    lwz r31, 0x4(r31)
lbl_801B8150:
    cmplwi r30, 0x0
    beq lbl_801B8160
    cmplwi r31, 0x0
    bne lbl_801B7FCC
lbl_801B8160:
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
void HSD_PObjResolveRefsAll(HSD_PObj* pobj, HSD_PObjDesc* desc) {
    for (; pobj != NULL && desc != NULL;
         pobj = DP(HSD_PObj, pobj->next), desc = DP(HSD_PObjDesc, desc->next)) {
        if (pobj == NULL || desc == NULL) {
            continue;
        }
        switch (pobj->flags & POBJ_TYPE_MASK) {
        case POBJ_ENVELOPE: {
            HSD_SList* list = DP(HSD_SList, pobj->u);
            gu32* dl = DP(gu32, desc->u);

            if (list == NULL || dl == NULL) {
                break;
            }
            for (; list != NULL; list = DP(HSD_SList, list->next), dl++) {
                HSD_EnvelopeDesc* ed = DP(HSD_EnvelopeDesc, dl->v);
                HSD_Envelope* env;

                if (ed == NULL) {
                    break;
                }
                for (env = DP(HSD_Envelope, list->data); env != NULL && ed->joint != 0;
                     env = DP(HSD_Envelope, env->next), ed++) {
                    HSD_JObjUnrefThis(DP(HSD_JObj, env->jobj));
                    DP_SET(env->jobj, (HSD_JObj*)HSD_IDGetDataFromTable(NULL, GA_RAW(ed->joint), NULL));
                    if (env->jobj == 0) {
                        __assert(lbl_80276CE8, 0x2CA, POBJ_STR + 0xA0);
                    }
                    if (env->jobj != 0) {
                        jobj_iref_inc(DP(HSD_JObj, env->jobj));
                    }
                }
            }
            break;
        }
        case POBJ_SKIN:
            HSD_JObjUnrefThis(DP(HSD_JObj, pobj->u));
            pobj->u = 0;
            if (desc->u != 0) {
                DP_SET(pobj->u, (HSD_JObj*)HSD_IDGetDataFromTable(NULL, GA_RAW(desc->u), NULL));
                if (pobj->u == 0) {
                    __assert(lbl_80276CE8, 0x2E5, POBJ_STR + 0xE0);
                }
                if (pobj->u != 0) {
                    jobj_iref_inc(DP(HSD_JObj, pobj->u));
                }
            }
            break;
        }
    }
}
#endif
