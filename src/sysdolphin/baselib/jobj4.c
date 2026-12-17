/* RKO (27/09/26 10:57) — T5.24: trozo de sysdolphin/baselib/jobj.c (0x801BCF44-0x801BDB64, G4NJDA; decomp propio, KAR
 * solo de referencia): carga del árbol de JObj desde su descriptor (HSD_Joint), resolución de las instancias (hijos
 * que son referencias por ID a otro JObj ya cargado), contadores de referencias de hsdObj y enganche de hijos.
 * La carga recorre la lista de hijos del descriptor; cada JObj se registra en la tabla de IDs con su descriptor como ID.
 * Las funciones con los inline de referencias anidados van en el DOL con su asm original (C en el port). */
#include "sysdolphin/jobj.h"
#include "sysdolphin/objalloc.h"

extern HSD_ObjInfo lbl_8021A098;     /* hsdJObj */
extern char lbl_8021A278[9];         /* "object.h" */
extern char lbl_8021A284[0x27];      /* "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF" */
extern char lbl_8021A2AC[];          /* "HSD_OBJ(o)->ref_count_individual != 0" */
extern char lbl_80276D18[5];         /* "jobj" */
extern char lbl_80276D20[7];         /* "jobj.c" */
void __assert(char* file, int line, char* cond);
void* memcpy(void* d, const void* s, GSIZE n);
void PSMTXIdentity(f32* m);
void* HSD_MtxAlloc(void);
void* HSD_IDGetData(u32 id, s32* success);
void ref_INC(void* o);
#define JOBJ_STR ((char*)&lbl_8021A098)

typedef int (*JObjLoadFn)(HSD_JObj* jobj, HSD_Joint* desc, HSD_JObj* parent);
typedef void (*ObjFn)(void* obj);

static inline HSD_JObj* jobj_load_sub(HSD_Joint* desc, HSD_JObj* parent) {
    HSD_ClassInfo* info;
    HSD_JObj* jobj;

    if (desc == NULL) {
        return NULL;
    }
    if (desc->class_name == 0 || (info = hsdSearchClassInfo(DP(char, desc->class_name))) == NULL) {
        jobj = HSD_JObjAlloc();
    } else {
        jobj = (HSD_JObj*)hsdNew(info);
        if (jobj == NULL) {
            __assert(lbl_80276D20, 0x3D5, lbl_80276D18);
        }
    }
    GFNCALL(JObjLoadFn, HSD_OBJ_INFO(jobj)->m3C)(jobj, desc, parent);
    return jobj;
}

int JObjLoad(HSD_JObj* jobj, HSD_Joint* desc, HSD_JObj* parent) {
    HSD_Joint* child;

    jobj->child = 0;
    jobj->next = 0;
    jobj->parent = 0;
    jobj->flags |= desc->flags;
    if ((jobj->flags >> 14) & 1) { /* JOBJ_SPLINE */
        jobj->u = desc->u;
    } else if (jobj->flags & JOBJ_PTCL) {
        gu32* p;

        jobj->u = desc->u;
        for (p = DP(gu32, desc->u); p != NULL; p = DP(gu32, p->v)) {
            p[1].v |= 0x80000000;
        }
    } else {
        DP_SET(jobj->u, HSD_DObjLoadDesc(DP(HSD_DObjDesc, desc->u)));
    }
    DP_SET(jobj->robj, HSD_RObjLoadDesc(DP(void, desc->robjdesc)));
    jobj->rotate[0] = desc->rotate[0];
    jobj->rotate[1] = desc->rotate[1];
    jobj->rotate[2] = desc->rotate[2];
    jobj->scale = desc->scale;
    jobj->translate = desc->translate;
    PSMTXIdentity((f32*)((u8*)jobj + 0x44));
    jobj->scl = 0;
    if (desc->envelopemtx != 0) {
        DP_SET(jobj->envelopemtx, HSD_MtxAlloc());
        memcpy(DP(void, jobj->envelopemtx), DP(void, desc->envelopemtx), 0x30);
    }
    HSD_IDInsertToTable(NULL, GADDR(desc), jobj);
    DP_SET(jobj->desc, desc);
    if (!(desc->flags & JOBJ_INSTANCE)) {
        for (child = DP(HSD_Joint, desc->child); child != NULL; child = DP(HSD_Joint, child->next)) {
            HSD_JObj* c = jobj_load_sub(child, jobj);

            if (c == NULL) {
                return -1;
            }
            HSD_JObjAddChild(jobj, c);
        }
    }
    return 0;
}

HSD_JObj* HSD_JObjLoadJoint(HSD_Joint* desc) {
    HSD_JObj* jobj = jobj_load_sub(desc, NULL);

    HSD_JObjResolveRefsAll(jobj, desc);
    return jobj;
}

/* contadores de hsdObj (object.h) */
static inline void ref_inc(void* o) {
    HSD_Obj* obj = (HSD_Obj*)o;

    obj->ref_count++;
    if (obj->ref_count == HSD_OBJ_NOREF) {
        __assert(JOBJ_STR + 0x1E0, 0x5D, JOBJ_STR + 0x1EC);
    }
}

/* el JObj lleva DObj (ni spline ni partículas) */
static inline int jobj_has_dobj(HSD_JObj* jobj) {
    return (jobj->flags & (JOBJ_SPLINE | JOBJ_PTCL)) == 0;
}

#if defined(__MWERKS__)
/* NONMATCHING en C: la última condición (¿lleva DObj?) sale como booleano cntlzw en el original. */
asm void HSD_JObjResolveRefs(HSD_JObj* jobj, HSD_Joint* joint) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr. r29, r3
    lis r3, lbl_8021A098@ha
    addi r31, r3, lbl_8021A098@l
    beq lbl_801BD2C4
    cmplwi r30, 0x0
    bne lbl_801BD220
    b lbl_801BD2C4
lbl_801BD220:
    lwz r3, 0x80(r29)
    lwz r4, 0x3c(r30)
    bl HSD_RObjResolveRefsAll
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801BD2A4
    lwz r3, 0x10(r29)
    bl HSD_JObjUnref
    lwz r4, 0x8(r30)
    li r3, 0x0
    li r5, 0x0
    bl HSD_IDGetDataFromTable
    stw r3, 0x10(r29)
    lwz r0, 0x10(r29)
    cmplwi r0, 0x0
    bne lbl_801BD270
    addi r5, r31, 0x1d4
    la r3, lbl_80276D20(r13)
    li r4, 0x45f
    bl __assert
lbl_801BD270:
    lwz r4, 0x10(r29)
    cmplwi r4, 0x0
    beq lbl_801BD2A4
    lhz r3, 0x4(r4)
    addi r0, r3, 0x1
    sth r0, 0x4(r4)
    lhz r0, 0x4(r4)
    cmplwi r0, 0xffff
    bne lbl_801BD2A4
    addi r3, r31, 0x1e0
    addi r5, r31, 0x1ec
    li r4, 0x5d
    bl __assert
lbl_801BD2A4:
    lwz r0, 0x14(r29)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BD2C4
    lwz r3, 0x18(r29)
    lwz r4, 0x10(r30)
    bl HSD_DObjResolveRefsAll
lbl_801BD2C4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
void HSD_JObjResolveRefs(HSD_JObj* jobj, HSD_Joint* joint) {
    char* str = JOBJ_STR;
    HSD_JObj* child;

    if (jobj == NULL || joint == NULL) {
        return;
    }
    HSD_RObjResolveRefsAll(DP(void, jobj->robj), DP(void, joint->robjdesc));
    if (jobj->flags & JOBJ_INSTANCE) {
        HSD_JObjUnref(DP(HSD_JObj, jobj->child));
        DP_SET(jobj->child, (HSD_JObj*)HSD_IDGetDataFromTable(NULL, GA_RAW(joint->child), NULL));
        if (jobj->child == 0) {
            __assert(lbl_80276D20, 0x45F, str + 0x1D4);
        }
        child = DP(HSD_JObj, jobj->child);
        if (child != NULL) {
            child->object.ref_count++;
            if (child->object.ref_count == HSD_OBJ_NOREF) {
                __assert(str + 0x1E0, 0x5D, str + 0x1EC);
            }
        }
    }
    if (jobj_has_dobj(jobj)) {
        HSD_DObjResolveRefsAll(DP(HSD_DObj, jobj->u), DP(HSD_DObjDesc, joint->u));
    }
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C: MWCC mete la recursión 3 niveles dentro (inline); el DOL usa el asm original. */
asm void HSD_JObjResolveRefsAll(HSD_JObj* jobj, HSD_Joint* joint) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_23
    lis r5, lbl_8021A098@ha
    mr r27, r3
    mr r28, r4
    addi r31, r5, lbl_8021A098@l
    b lbl_801BD58C
lbl_801BD308:
    cmplwi r27, 0x0
    beq lbl_801BD3BC
    cmplwi r28, 0x0
    beq lbl_801BD3BC
    lwz r3, 0x80(r27)
    lwz r4, 0x3c(r28)
    bl HSD_RObjResolveRefsAll
    lwz r0, 0x14(r27)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801BD39C
    lwz r3, 0x10(r27)
    bl HSD_JObjUnref
    lwz r4, 0x8(r28)
    li r3, 0x0
    li r5, 0x0
    bl HSD_IDGetDataFromTable
    stw r3, 0x10(r27)
    lwz r0, 0x10(r27)
    cmplwi r0, 0x0
    bne lbl_801BD368
    addi r5, r31, 0x1d4
    la r3, lbl_80276D20(r13)
    li r4, 0x45f
    bl __assert
lbl_801BD368:
    lwz r4, 0x10(r27)
    cmplwi r4, 0x0
    beq lbl_801BD39C
    lhz r3, 0x4(r4)
    addi r0, r3, 0x1
    sth r0, 0x4(r4)
    lhz r0, 0x4(r4)
    cmplwi r0, 0xffff
    bne lbl_801BD39C
    addi r3, r31, 0x1e0
    addi r5, r31, 0x1ec
    li r4, 0x5d
    bl __assert
lbl_801BD39C:
    lwz r0, 0x14(r27)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BD3BC
    lwz r3, 0x18(r27)
    lwz r4, 0x10(r28)
    bl HSD_DObjResolveRefsAll
lbl_801BD3BC:
    lwz r0, 0x14(r27)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BD584
    lwz r29, 0x8(r28)
    lwz r30, 0x10(r27)
    b lbl_801BD574
lbl_801BD3D4:
    cmplwi r30, 0x0
    beq lbl_801BD464
    cmplwi r29, 0x0
    beq lbl_801BD464
    lwz r3, 0x80(r30)
    lwz r4, 0x3c(r29)
    bl HSD_RObjResolveRefsAll
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801BD444
    lwz r3, 0x10(r30)
    bl HSD_JObjUnref
    lwz r4, 0x8(r29)
    li r3, 0x0
    li r5, 0x0
    bl HSD_IDGetDataFromTable
    stw r3, 0x10(r30)
    lwz r0, 0x10(r30)
    cmplwi r0, 0x0
    bne lbl_801BD434
    addi r5, r31, 0x1d4
    la r3, lbl_80276D20(r13)
    li r4, 0x45f
    bl __assert
lbl_801BD434:
    lwz r3, 0x10(r30)
    cmplwi r3, 0x0
    beq lbl_801BD444
    bl ref_INC
lbl_801BD444:
    lwz r0, 0x14(r30)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BD464
    lwz r3, 0x18(r30)
    lwz r4, 0x10(r29)
    bl HSD_DObjResolveRefsAll
lbl_801BD464:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BD56C
    lwz r25, 0x8(r29)
    lwz r26, 0x10(r30)
    b lbl_801BD55C
lbl_801BD47C:
    cmplwi r26, 0x0
    beq lbl_801BD500
    cmplwi r25, 0x0
    beq lbl_801BD500
    lwz r3, 0x80(r26)
    lwz r4, 0x3c(r25)
    bl HSD_RObjResolveRefsAll
    lwz r0, 0x14(r26)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801BD4E0
    lwz r3, 0x10(r26)
    bl HSD_JObjUnref
    lwz r3, 0x8(r25)
    li r4, 0x0
    bl HSD_IDGetData
    stw r3, 0x10(r26)
    lwz r0, 0x10(r26)
    cmplwi r0, 0x0
    bne lbl_801BD4D8
    addi r5, r31, 0x1d4
    la r3, lbl_80276D20(r13)
    li r4, 0x45f
    bl __assert
lbl_801BD4D8:
    lwz r3, 0x10(r26)
    bl HSD_JObjRef
lbl_801BD4E0:
    lwz r0, 0x14(r26)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BD500
    lwz r3, 0x18(r26)
    lwz r4, 0x10(r25)
    bl HSD_DObjResolveRefsAll
lbl_801BD500:
    lwz r0, 0x14(r26)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BD554
    lwz r23, 0x8(r25)
    lwz r24, 0x10(r26)
    b lbl_801BD544
lbl_801BD518:
    mr r3, r24
    mr r4, r23
    bl HSD_JObjResolveRefs
    lwz r0, 0x14(r24)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BD53C
    lwz r3, 0x10(r24)
    lwz r4, 0x8(r23)
    bl HSD_JObjResolveRefsAll
lbl_801BD53C:
    lwz r24, 0x8(r24)
    lwz r23, 0xc(r23)
lbl_801BD544:
    cmplwi r24, 0x0
    beq lbl_801BD554
    cmplwi r23, 0x0
    bne lbl_801BD518
lbl_801BD554:
    lwz r26, 0x8(r26)
    lwz r25, 0xc(r25)
lbl_801BD55C:
    cmplwi r26, 0x0
    beq lbl_801BD56C
    cmplwi r25, 0x0
    bne lbl_801BD47C
lbl_801BD56C:
    lwz r30, 0x8(r30)
    lwz r29, 0xc(r29)
lbl_801BD574:
    cmplwi r30, 0x0
    beq lbl_801BD584
    cmplwi r29, 0x0
    bne lbl_801BD3D4
lbl_801BD584:
    lwz r27, 0x8(r27)
    lwz r28, 0xc(r28)
lbl_801BD58C:
    cmplwi r27, 0x0
    beq lbl_801BD59C
    cmplwi r28, 0x0
    bne lbl_801BD308
lbl_801BD59C:
    addi r11, r1, 0x30
    bl _restgpr_23
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
void HSD_JObjResolveRefsAll(HSD_JObj* jobj, HSD_Joint* joint) {
    for (; jobj != NULL && joint != NULL;
         jobj = DP(HSD_JObj, jobj->next), joint = DP(HSD_Joint, joint->next)) {
        HSD_JObjResolveRefs(jobj, joint);
        if (!(jobj->flags & JOBJ_INSTANCE)) {
            HSD_JObjResolveRefsAll(DP(HSD_JObj, jobj->child), DP(HSD_Joint, joint->child));
        }
    }
}
#endif

void HSD_JObjRef(HSD_JObj* jobj) {
    if (jobj != NULL) {
        jobj->object.ref_count++;
        if (jobj->object.ref_count == HSD_OBJ_NOREF) {
            __assert(lbl_8021A278, 0x5D, lbl_8021A284);
        }
    }
}

void* HSD_IDGetData(u32 id, s32* success) {
    return HSD_IDGetDataFromTable(NULL, id, success);
}

void ref_INC(void* o) {
    ((HSD_Obj*)o)->ref_count++;
    if (((HSD_Obj*)o)->ref_count == HSD_OBJ_NOREF) {
        __assert(lbl_8021A278, 0x5D, lbl_8021A284);
    }
}

#if !defined(__MWERKS__)
/* port: los inline de object.h que el DOL lleva dentro del asm */
static int ref_dec(HSD_Obj* o) {
    if (o->ref_count == HSD_OBJ_NOREF) {
        return 1;
    }
    return o->ref_count-- == 0;
}

static int iref_dec(HSD_Obj* o) {
    if (o->ref_count_individual == 0) {
        return 1;
    }
    return --o->ref_count_individual == 0;
}

static void obj_destroy(HSD_Obj* o) {
    GFNCALL(ObjFn, HSD_OBJ_INFO(o)->parent.release)(o);
    GFNCALL(ObjFn, HSD_OBJ_INFO(o)->parent.destroy)(o);
}
#endif

#if defined(__MWERKS__)
/* NONMATCHING en C: inline de referencias anidados (object.h); el DOL usa el asm original. */
asm void HSD_JObjUnref(HSD_JObj* jobj) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801BD7B4
    lis r3, 0x1
    lhz r4, 0x4(r31)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BD6BC
    b lbl_801BD6CC
lbl_801BD6BC:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r31)
    srwi r0, r0, 5
lbl_801BD6CC:
    cmpwi r0, 0x0
    beq lbl_801BD7B4
    lhz r3, 0x6(r31)
    subic. r0, r3, 0x1
    bge lbl_801BD714
    cmplwi r31, 0x0
    beq lbl_801BD7B4
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
    b lbl_801BD7B4
lbl_801BD714:
    addi r0, r3, 0x1
    sth r0, 0x6(r31)
    lhz r0, 0x6(r31)
    cmplwi r0, 0x0
    bne lbl_801BD740
    lis r3, lbl_8021A278@ha
    lis r5, lbl_8021A2AC@ha
    addi r3, r3, lbl_8021A278@l
    li r4, 0x9e
    addi r5, r5, lbl_8021A2AC@l
    bl __assert
lbl_801BD740:
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x4c(r4)
    mtctr r12
    bctrl
    lhz r3, 0x6(r31)
    cntlzw r0, r3
    srwi. r0, r0, 5
    beq lbl_801BD768
    b lbl_801BD77C
lbl_801BD768:
    subi r0, r3, 0x1
    sth r0, 0x6(r31)
    lhz r0, 0x6(r31)
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801BD77C:
    cmpwi r0, 0x0
    beq lbl_801BD7B4
    cmplwi r31, 0x0
    beq lbl_801BD7B4
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801BD7B4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_JObjUnrefThis(HSD_JObj* jobj) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801BD85C
    lhz r3, 0x6(r31)
    cntlzw r0, r3
    srwi. r0, r0, 5
    beq lbl_801BD7F4
    b lbl_801BD808
lbl_801BD7F4:
    subi r0, r3, 0x1
    sth r0, 0x6(r31)
    lhz r0, 0x6(r31)
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801BD808:
    cmpwi r0, 0x0
    beq lbl_801BD85C
    lhz r3, 0x4(r31)
    li r0, -0x1
    cmplwi r3, 0xffff
    beq lbl_801BD824
    mr r0, r3
lbl_801BD824:
    cmpwi r0, 0x0
    bge lbl_801BD85C
    cmplwi r31, 0x0
    beq lbl_801BD85C
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801BD85C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_JObjRemoveAll(HSD_JObj* jobj) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_801BDA00
    lwz r0, 0xc(r30)
    cmplwi r0, 0x0
    beq lbl_801BD9F8
    bl HSD_JObjGetPrev
    cmplwi r3, 0x0
    beq lbl_801BD8B0
    li r0, 0x0
    stw r0, 0x8(r3)
    b lbl_801BD9F8
lbl_801BD8B0:
    lwz r3, 0xc(r30)
    li r0, 0x0
    stw r0, 0x10(r3)
    b lbl_801BD9F8
lbl_801BD8C0:
    lwz r31, 0x8(r30)
    li r0, 0x0
    cmplwi r30, 0x0
    stw r0, 0xc(r30)
    stw r0, 0x8(r30)
    beq lbl_801BD9F4
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BD8FC
    b lbl_801BD90C
lbl_801BD8FC:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801BD90C:
    cmpwi r0, 0x0
    beq lbl_801BD9F4
    lhz r3, 0x6(r30)
    subic. r0, r3, 0x1
    bge lbl_801BD954
    cmplwi r30, 0x0
    beq lbl_801BD9F4
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
    b lbl_801BD9F4
lbl_801BD954:
    addi r0, r3, 0x1
    sth r0, 0x6(r30)
    lhz r0, 0x6(r30)
    cmplwi r0, 0x0
    bne lbl_801BD980
    lis r3, lbl_8021A278@ha
    lis r5, lbl_8021A2AC@ha
    addi r3, r3, lbl_8021A278@l
    li r4, 0x9e
    addi r5, r5, lbl_8021A2AC@l
    bl __assert
lbl_801BD980:
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x4c(r4)
    mtctr r12
    bctrl
    lhz r3, 0x6(r30)
    cntlzw r0, r3
    srwi. r0, r0, 5
    beq lbl_801BD9A8
    b lbl_801BD9BC
lbl_801BD9A8:
    subi r0, r3, 0x1
    sth r0, 0x6(r30)
    lhz r0, 0x6(r30)
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801BD9BC:
    cmpwi r0, 0x0
    beq lbl_801BD9F4
    cmplwi r30, 0x0
    beq lbl_801BD9F4
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801BD9F4:
    mr r30, r31
lbl_801BD9F8:
    cmplwi r30, 0x0
    bne lbl_801BD8C0
lbl_801BDA00:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void HSD_JObjUnref(HSD_JObj* jobj) {
    HSD_Obj* o = (HSD_Obj*)jobj;

    if (jobj == NULL || !ref_dec(o)) {
        return;
    }
    if (o->ref_count_individual == 0) {
        obj_destroy(o);
        return;
    }
    o->ref_count_individual++;
    if (o->ref_count_individual == 0) {
        __assert(lbl_8021A278, 0x9E, lbl_8021A2AC);
    }
    GFNCALL(ObjFn, HSD_OBJ_INFO(o)->m4C)(o);
    if (iref_dec(o)) {
        obj_destroy(o);
    }
}

void HSD_JObjUnrefThis(HSD_JObj* jobj) {
    HSD_Obj* o = (HSD_Obj*)jobj;

    if (jobj != NULL && iref_dec(o) && o->ref_count == HSD_OBJ_NOREF) {
        obj_destroy(o);
    }
}

void HSD_JObjRemoveAll(HSD_JObj* jobj) {
    HSD_JObj* next;

    if (jobj == NULL) {
        return;
    }
    if (jobj->parent != 0) {
        HSD_JObj* prev = HSD_JObjGetPrev(jobj);

        if (prev != NULL) {
            prev->next = 0;
        } else {
            DP(HSD_JObj, jobj->parent)->child = 0;
        }
    }
    for (; jobj != NULL; jobj = next) {
        next = DP(HSD_JObj, jobj->next);
        jobj->parent = 0;
        jobj->next = 0;
        HSD_JObjUnref(jobj);
    }
}
#endif

void HSD_JObjAddChild(HSD_JObj* jobj, HSD_JObj* child) {
    char* str = JOBJ_STR;
    HSD_JObj* last;
    u32 mask;
    HSD_JObj* p;

    if (jobj == NULL || child == NULL) {
        return;
    }
    if (child->parent != 0) {
        OSReport(str + 0x250);
        __assert(lbl_80276D20, 0x549, str + 0x26C);
    }
    if (child->next != 0) {
        OSReport(str + 0x284);
        __assert(lbl_80276D20, 0x54A, str + 0x23C);
    }
    if (jobj->child == 0) {
        DP_SET(jobj->child, child);
    } else {
        if (jobj->flags & JOBJ_INSTANCE) {
            __assert(lbl_80276D20, 0x550, str + 0x2A4);
        }
        for (last = DP(HSD_JObj, jobj->child); last->next != 0; last = DP(HSD_JObj, last->next)) {
            if (last == child) {
                __assert(lbl_80276D20, 0x553, str + 0x2C4);
            }
        }
        DP_SET(last->next, child);
    }
    DP_SET(child->parent, jobj);
    mask = (child->flags | (child->flags << 10)) & 0x70000000;
    for (p = jobj; p != NULL; p = DP(HSD_JObj, p->parent)) {
        if (!(mask & ~p->flags)) {
            break;
        }
        p->flags |= mask;
    }
}
