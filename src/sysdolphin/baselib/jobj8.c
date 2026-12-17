/* RKO (27/09/26 11:00) — T5.24: trozo final de sysdolphin/baselib/jobj.c (0x801BF80C-0x801BFEFC, G4NJDA; decomp
 * propio): la clase hsdJObj (hija de hsdObj): init (flags 0x40, escala 1), liberar hijos (desengancharse del padre y
 * soltar DObj/RObj/AObj), release, amnesia y la inicialización de la clase con sus métodos. */
#include "sysdolphin/jobj.h"
#include "sysdolphin/objalloc.h"

extern HSD_ObjInfo lbl_8021A098;           /* hsdJObj */
extern HSD_ClassInfo lbl_8021ACA0;         /* hsdObj */
extern GPTR(HSD_ClassInfo) lbl_80277998;
extern GPTR(void) lbl_8027799C;
extern GPTR(HSD_JObj) lbl_802779AC;
extern const gf32 lbl_8027C040;             /* 1.0f */
extern char lbl_80276D20[7];               /* "jobj.c" */
extern char lbl_80276D2C[5];               /* "prev" */
void HSD_Panic(char* file, int line, char* msg);
void __assert(char* file, int line, char* cond);
void HSD_VecFree(void* v);
void HSD_MtxFree(void* m);
void HSD_RObjRemoveAll(void* robj);
void HSD_JObjMakeMatrix(HSD_JObj* jobj);
void HSD_JObjMakePositionMtx(void);
void HSD_JObjDispSub(void);
int JObjLoad(HSD_JObj* jobj, HSD_Joint* desc, HSD_JObj* parent);
void JObjReleaseChild(HSD_JObj* jobj);
void JObjUpdateFunc(void);
#define PARENT_INFO DP(HSD_ClassInfo, lbl_8021A098.parent.parent)

int JObjInit(HSD_JObj* jobj) {
    int r = GFNCALL(int (*)(void*), PARENT_INFO->init)(jobj);

    if (r >= 0) {
        jobj->flags = 0x40;
        r = 0;
        jobj->scale.x = lbl_8027C040.v;
        jobj->scale.y = lbl_8027C040.v;
        jobj->scale.z = lbl_8027C040.v;
    }
    return r;
}

#if defined(__MWERKS__)
/* NONMATCHING en C: inline de referencias y de desenganche anidados; el DOL usa el asm original. */
asm void JObjReleaseChild(HSD_JObj* jobj) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    lis r3, lbl_8021A098@ha
    lwz r29, 0x10(r28)
    addi r31, r3, lbl_8021A098@l
    cmplwi r29, 0x0
    beq lbl_801BFBB4
    lwz r0, 0x14(r28)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801BF9D0
    cmplwi r29, 0x0
    beq lbl_801BFBAC
    lis r3, 0x1
    lhz r4, 0x4(r29)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BF8DC
    b lbl_801BF8EC
lbl_801BF8DC:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r29)
    srwi r0, r0, 5
lbl_801BF8EC:
    cmpwi r0, 0x0
    beq lbl_801BFBAC
    lhz r3, 0x6(r29)
    subic. r0, r3, 0x1
    bge lbl_801BF934
    cmplwi r29, 0x0
    beq lbl_801BFBAC
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
    b lbl_801BFBAC
lbl_801BF934:
    addi r0, r3, 0x1
    sth r0, 0x6(r29)
    lhz r0, 0x6(r29)
    cmplwi r0, 0x0
    bne lbl_801BF958
    addi r3, r31, 0x1e0
    addi r5, r31, 0x214
    li r4, 0x9e
    bl __assert
lbl_801BF958:
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x4c(r4)
    mtctr r12
    bctrl
    lhz r3, 0x6(r29)
    cntlzw r0, r3
    srwi. r0, r0, 5
    beq lbl_801BF980
    b lbl_801BF994
lbl_801BF980:
    subi r0, r3, 0x1
    sth r0, 0x6(r29)
    lhz r0, 0x6(r29)
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801BF994:
    cmpwi r0, 0x0
    beq lbl_801BFBAC
    cmplwi r29, 0x0
    beq lbl_801BFBAC
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
    b lbl_801BFBAC
lbl_801BF9D0:
    li r3, 0x0
    stw r3, 0xc(r29)
    lwz r29, 0x10(r28)
    cmplwi r29, 0x0
    beq lbl_801BFBAC
    lwz r4, 0xc(r29)
    cmplwi r4, 0x0
    beq lbl_801BFBA4
    cmplwi r29, 0x0
    beq lbl_801BFA00
    cmplwi r4, 0x0
    bne lbl_801BFA08
lbl_801BFA00:
    li r3, 0x0
    b lbl_801BFA50
lbl_801BFA08:
    lwz r4, 0x10(r4)
    cmplw r29, r4
    bne lbl_801BFA34
    b lbl_801BFA50
    b lbl_801BFA34
lbl_801BFA1C:
    lwz r0, 0x8(r4)
    cmplw r0, r29
    bne lbl_801BFA30
    mr r3, r4
    b lbl_801BFA50
lbl_801BFA30:
    mr r4, r0
lbl_801BFA34:
    cmplwi r4, 0x0
    bne lbl_801BFA1C
    addi r5, r31, 0x2d4
    la r3, lbl_80276D20(r13)
    li r4, 0x5ef
    bl HSD_Panic
    li r3, 0x0
lbl_801BFA50:
    cmplwi r3, 0x0
    beq lbl_801BFA64
    li r0, 0x0
    stw r0, 0x8(r3)
    b lbl_801BFBA4
lbl_801BFA64:
    lwz r3, 0xc(r29)
    li r0, 0x0
    stw r0, 0x10(r3)
    b lbl_801BFBA4
lbl_801BFA74:
    lwz r30, 0x8(r29)
    li r0, 0x0
    cmplwi r29, 0x0
    stw r0, 0xc(r29)
    stw r0, 0x8(r29)
    beq lbl_801BFBA0
    lis r3, 0x1
    lhz r4, 0x4(r29)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BFAB0
    b lbl_801BFAC0
lbl_801BFAB0:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r29)
    srwi r0, r0, 5
lbl_801BFAC0:
    cmpwi r0, 0x0
    beq lbl_801BFBA0
    lhz r3, 0x6(r29)
    subic. r0, r3, 0x1
    bge lbl_801BFB08
    cmplwi r29, 0x0
    beq lbl_801BFBA0
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
    b lbl_801BFBA0
lbl_801BFB08:
    addi r0, r3, 0x1
    sth r0, 0x6(r29)
    lhz r0, 0x6(r29)
    cmplwi r0, 0x0
    bne lbl_801BFB2C
    addi r3, r31, 0x1e0
    addi r5, r31, 0x214
    li r4, 0x9e
    bl __assert
lbl_801BFB2C:
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x4c(r4)
    mtctr r12
    bctrl
    lhz r3, 0x6(r29)
    cntlzw r0, r3
    srwi. r0, r0, 5
    beq lbl_801BFB54
    b lbl_801BFB68
lbl_801BFB54:
    subi r0, r3, 0x1
    sth r0, 0x6(r29)
    lhz r0, 0x6(r29)
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801BFB68:
    cmpwi r0, 0x0
    beq lbl_801BFBA0
    cmplwi r29, 0x0
    beq lbl_801BFBA0
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801BFBA0:
    mr r29, r30
lbl_801BFBA4:
    cmplwi r29, 0x0
    bne lbl_801BFA74
lbl_801BFBAC:
    li r0, 0x0
    stw r0, 0x10(r28)
lbl_801BFBB4:
    lwz r3, 0xc(r28)
    cmplwi r3, 0x0
    beq lbl_801BFCC8
    cmplwi r28, 0x0
    beq lbl_801BFCC8
    cmplwi r3, 0x0
    lwz r29, 0x8(r28)
    beq lbl_801BFCC0
    lwz r30, 0x10(r3)
    cmplw r30, r28
    bne lbl_801BFBE8
    stw r29, 0x10(r3)
    b lbl_801BFC60
lbl_801BFBE8:
    cmplwi r28, 0x0
    beq lbl_801BFBF8
    cmplwi r3, 0x0
    bne lbl_801BFC00
lbl_801BFBF8:
    li r30, 0x0
    b lbl_801BFC44
lbl_801BFC00:
    cmplw r28, r30
    bne lbl_801BFC28
    li r30, 0x0
    b lbl_801BFC44
    b lbl_801BFC28
lbl_801BFC14:
    lwz r0, 0x8(r30)
    cmplw r0, r28
    bne lbl_801BFC24
    b lbl_801BFC44
lbl_801BFC24:
    mr r30, r0
lbl_801BFC28:
    cmplwi r30, 0x0
    bne lbl_801BFC14
    addi r5, r31, 0x2d4
    la r3, lbl_80276D20(r13)
    li r4, 0x5ef
    bl HSD_Panic
    li r30, 0x0
lbl_801BFC44:
    cmplwi r30, 0x0
    bne lbl_801BFC5C
    la r3, lbl_80276D20(r13)
    li r4, 0x572
    la r5, lbl_80276D2C(r13)
    bl __assert
lbl_801BFC5C:
    stw r29, 0x8(r30)
lbl_801BFC60:
    lwz r6, 0xc(r28)
    lis r4, 0x9000
    b lbl_801BFCB0
lbl_801BFC6C:
    lwz r3, 0x10(r6)
    subi r5, r4, 0x1
    b lbl_801BFC90
lbl_801BFC78:
    lwz r7, 0x14(r3)
    lwz r3, 0x8(r3)
    slwi r0, r7, 10
    or r0, r7, r0
    rlwinm r0, r0, 0, 1, 3
    or r5, r5, r0
lbl_801BFC90:
    cmplwi r3, 0x0
    bne lbl_801BFC78
    lwz r3, 0x14(r6)
    andc. r0, r3, r5
    beq lbl_801BFCB8
    and r0, r3, r5
    stw r0, 0x14(r6)
    lwz r6, 0x8(r6)
lbl_801BFCB0:
    cmplwi r6, 0x0
    bne lbl_801BFC6C
lbl_801BFCB8:
    li r0, 0x0
    stw r0, 0xc(r28)
lbl_801BFCC0:
    li r0, 0x0
    stw r0, 0x8(r28)
lbl_801BFCC8:
    lwz r0, 0x14(r28)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BFCF4
    lwz r3, 0x18(r28)
    cmplwi r3, 0x0
    beq lbl_801BFCF4
    bl HSD_DObjRemoveAll
    li r0, 0x0
    stw r0, 0x18(r28)
lbl_801BFCF4:
    lwz r3, 0x80(r28)
    cmplwi r3, 0x0
    beq lbl_801BFD0C
    bl HSD_RObjRemoveAll
    li r0, 0x0
    stw r0, 0x80(r28)
lbl_801BFD0C:
    lwz r3, 0x7c(r28)
    cmplwi r3, 0x0
    beq lbl_801BFD24
    bl HSD_AObjRemove
    li r0, 0x0
    stw r0, 0x7c(r28)
lbl_801BFD24:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
void JObjReleaseChild(HSD_JObj* jobj) {
    HSD_JObj* child = DP(HSD_JObj, jobj->child);
    HSD_JObj* parent;

    if (child != NULL) {
        if (jobj->flags & JOBJ_INSTANCE) {
            HSD_JObjUnref(child);
        } else {
            child->parent = 0;
            HSD_JObjRemoveAll(DP(HSD_JObj, jobj->child));
        }
        jobj->child = 0;
    }
    parent = DP(HSD_JObj, jobj->parent);
    if (parent != NULL) {
        HSD_JObj* next = DP(HSD_JObj, jobj->next);

        if (DP(HSD_JObj, parent->child) == jobj) {
            DP_SET(parent->child, next);
        } else {
            HSD_JObj* prev = HSD_JObjGetPrev(jobj);

            if (prev == NULL) {
                __assert(lbl_80276D20, 0x572, lbl_80276D2C);
            }
            DP_SET(prev->next, next);
        }
        /* recalcular los bits de jerarquía (0x70000000) del padre y su cadena */
        for (parent = DP(HSD_JObj, jobj->parent); parent != NULL; parent = DP(HSD_JObj, parent->next)) {
            u32 mask = 0x8FFFFFFF;
            HSD_JObj* c;

            for (c = DP(HSD_JObj, parent->child); c != NULL; c = DP(HSD_JObj, c->next)) {
                mask |= (c->flags | (c->flags << 10)) & 0x70000000;
            }
            if (!(parent->flags & ~mask)) {
                break;
            }
            parent->flags &= mask;
        }
        jobj->parent = 0;
        jobj->next = 0;
    }
    if (!(jobj->flags & (JOBJ_SPLINE | JOBJ_PTCL)) && jobj->u != 0) {
        HSD_DObjRemoveAll(DP(HSD_DObj, jobj->u));
        jobj->u = 0;
    }
    if (jobj->robj != 0) {
        HSD_RObjRemoveAll(DP(void, jobj->robj));
        jobj->robj = 0;
    }
    if (jobj->aobj != 0) {
        HSD_AObjRemove(DP(void, jobj->aobj));
        jobj->aobj = 0;
    }
}
#endif

void JObjRelease(HSD_JObj* jobj) {
    GFNCALL(void (*)(HSD_JObj*), HSD_OBJ_INFO(jobj)->m4C)(jobj);
    if (HSD_IDGetDataFromTable(NULL, GADDR(DP(HSD_Joint, jobj->desc)), NULL) == jobj) {
        HSD_IDRemoveByIDFromTable(NULL, GADDR(DP(HSD_Joint, jobj->desc)));
    }
    if (jobj->scl != 0) {
        HSD_VecFree(DP(void, jobj->scl));
    }
    if (jobj->envelopemtx != 0) {
        HSD_MtxFree(DP(void, jobj->envelopemtx));
    }
    GFNCALL(void (*)(void*), PARENT_INFO->release)(jobj);
}

void JObjAmnesia(HSD_ClassInfo* info) {
    if (info == GVP(HSD_ClassInfo, lbl_80277998)) {
        DP_SET(GV(lbl_80277998), NULL);
    }
    if (info == (HSD_ClassInfo*)&lbl_8021A098) {
        DP_SET(GV(lbl_8027799C), NULL);
        DP_SET(GV(lbl_802779AC), NULL);
    }
    GFNCALL(void (*)(HSD_ClassInfo*), PARENT_INFO->amnesia)(info);
}

#if defined(__MWERKS__)
/* NONMATCHING en C: el original direcciona la clase y sus textos desde una base común del .data de la TU. */
asm void JObjInfoInit(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8021A098@ha
    lis r3, lbl_8021ACA0@ha
    stw r0, 0x14(r1)
    li r7, 0x54
    li r8, 0x88
    stw r31, 0xc(r1)
    addi r31, r4, lbl_8021A098@l
    addi r4, r3, lbl_8021ACA0@l
    addi r3, r31, 0x0
    addi r5, r31, 0x39c
    addi r6, r31, 0x3b4
    bl hsdInitClassInfo
    lis r11, JObjInit@ha
    lis r10, JObjRelease@ha
    lis r9, JObjAmnesia@ha
    lis r8, HSD_JObjMakeMatrix@ha
    lis r7, HSD_JObjMakePositionMtx@ha
    lis r6, HSD_JObjDispSub@ha
    lis r5, JObjLoad@ha
    lis r4, JObjReleaseChild@ha
    lis r3, JObjUpdateFunc@ha
    addi r12, r11, JObjInit@l
    addi r11, r31, 0x0
    addi r10, r10, JObjRelease@l
    addi r9, r9, JObjAmnesia@l
    addi r8, r8, HSD_JObjMakeMatrix@l
    addi r7, r7, HSD_JObjMakePositionMtx@l
    addi r6, r6, HSD_JObjDispSub@l
    addi r5, r5, JObjLoad@l
    addi r4, r4, JObjReleaseChild@l
    addi r0, r3, JObjUpdateFunc@l
    stw r12, 0x2c(r11)
    stw r10, 0x30(r11)
    stw r9, 0x38(r11)
    stw r8, 0x40(r11)
    stw r7, 0x44(r11)
    stw r6, 0x48(r11)
    stw r5, 0x3c(r11)
    stw r4, 0x4c(r11)
    stw r0, 0x50(r11)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void JObjInfoInit(void) {
    HSD_ObjInfo* info = &lbl_8021A098;

    hsdInitClassInfo(&info->parent, &lbl_8021ACA0, GP_RAW(char, GA_RAW(info) + 0x39C),
                     GP_RAW(char, GA_RAW(info) + 0x3B4), sizeof(HSD_ObjInfo), sizeof(HSD_JObj));
    info->parent.init = GFNU(JObjInit);
    info->parent.release = GFNU(JObjRelease);
    info->parent.amnesia = GFNU(JObjAmnesia);
    info->m40 = GFNU(HSD_JObjMakeMatrix);
    info->m44 = GFNU(HSD_JObjMakePositionMtx);
    info->m48 = GFNU(HSD_JObjDispSub);
    info->m3C = GFNU(JObjLoad);
    info->m4C = GFNU(JObjReleaseChild);
    info->m50 = GFNU(JObjUpdateFunc);
}
#endif

