/* RKO (27/09/26 11:10) — T5.24: trozo final de game/pobj.c (0x801BA2B8-0x801BA528, G4NJDA; decomp propio): release
 * del PObj (suelta la JObj, las formas o las envolventes), amnesia y la clase hsdPObj (hija de hsdClass). */
#include "sysdolphin/mobj.h"
#include "sysdolphin/memory.h"

extern HSD_ObjInfo lbl_80219D58;           /* hsdPObj */
extern HSD_ClassInfo lbl_8021B128;         /* hsdClass */
extern GPTR(HSD_ClassInfo) lbl_80277978;
extern GPTR(void) lbl_8027797C;
extern GPTR(void) lbl_80277980;
extern u32 lbl_80277984;
extern u32 lbl_80277988;
extern u32 lbl_8027798C;
extern u32 lbl_80277990;
void HSD_PObjDisp(void);
void SetupEnvelopeModelMtx(void);
int PObjLoad(HSD_PObj* pobj, HSD_PObjDesc* desc);
void PObjUpdateFunc(void);

typedef void (*ObjFn)(void* obj);
#define PARENT_INFO DP(HSD_ClassInfo, lbl_80219D58.parent.parent)

#if defined(__MWERKS__)
/* NONMATCHING en C: solo reparto de registros (6 palabras). El DOL usa el asm original; el port, el C. */
asm void PObjRelease(HSD_PObj* pobj) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r3, 0x18(r3)
    cmplwi r3, 0x0
    beq lbl_801BA2E8
    bl HSD_AObjRemove
lbl_801BA2E8:
    lhz r0, 0xc(r28)
    rlwinm r0, r0, 0, 18, 19
    cmpwi r0, 0x1000
    beq lbl_801BA314
    bge lbl_801BA308
    cmpwi r0, 0x0
    beq lbl_801BA3A0
    b lbl_801BA3A8
lbl_801BA308:
    cmpwi r0, 0x2000
    beq lbl_801BA34C
    b lbl_801BA3A8
lbl_801BA314:
    lwz r31, 0x14(r28)
    cmplwi r31, 0x0
    beq lbl_801BA3A8
    lhz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_801BA334
    lwz r3, 0x1c(r31)
    bl HSD_Free
lbl_801BA334:
    cmplwi r31, 0x0
    beq lbl_801BA3A8
    mr r3, r31
    li r4, 0x20
    bl hsdFreeMemPiece
    b lbl_801BA3A8
lbl_801BA34C:
    lwz r29, 0x14(r28)
    b lbl_801BA394
lbl_801BA354:
    lwz r30, 0x4(r29)
    b lbl_801BA380
lbl_801BA35C:
    lwz r31, 0x0(r30)
    lwz r3, 0x4(r30)
    bl HSD_JObjUnrefThis
    cmplwi r30, 0x0
    beq lbl_801BA37C
    mr r3, r30
    li r4, 0xc
    bl hsdFreeMemPiece
lbl_801BA37C:
    mr r30, r31
lbl_801BA380:
    cmplwi r30, 0x0
    bne lbl_801BA35C
    mr r3, r29
    bl HSD_SListRemove
    mr r29, r3
lbl_801BA394:
    cmplwi r29, 0x0
    bne lbl_801BA354
    b lbl_801BA3A8
lbl_801BA3A0:
    lwz r3, 0x14(r28)
    bl HSD_JObjUnrefThis
lbl_801BA3A8:
    lis r4, lbl_80219D58@ha
    mr r3, r28
    addi r4, r4, lbl_80219D58@l
    lwz r4, 0x14(r4)
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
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
void PObjRelease(HSD_PObj* pobj) {
    if (pobj->aobj != 0) {
        HSD_AObjRemove(DP(void, pobj->aobj));
    }
    switch (pobj->flags & POBJ_TYPE_MASK) {
    case POBJ_SHAPEANIM: {
        HSD_ShapeSet* ss = DP(HSD_ShapeSet, pobj->u);

        if (ss != NULL) {
            if (ss->flags & 2) {
                HSD_Free(DP(void, ss->blend));
            }
            if (ss != NULL) {
                hsdFreeMemPiece(ss, sizeof(HSD_ShapeSet));
            }
        }
        break;
    }
    case POBJ_ENVELOPE: {
        HSD_SList* list = DP(HSD_SList, pobj->u);

        while (list != NULL) {
            HSD_Envelope* env = DP(HSD_Envelope, list->data);

            while (env != NULL) {
                HSD_Envelope* next = DP(HSD_Envelope, env->next);

                HSD_JObjUnrefThis(DP(HSD_JObj, env->jobj));
                if (env != NULL) {
                    hsdFreeMemPiece(env, sizeof(HSD_Envelope));
                }
                env = next;
            }
            list = HSD_SListRemove(list);
        }
        break;
    }
    case POBJ_SKIN:
        HSD_JObjUnrefThis(DP(HSD_JObj, pobj->u));
        break;
    }
    GFNCALL(ObjFn, PARENT_INFO->release)(pobj);
}
#endif

void PObjAmnesia(HSD_ClassInfo* info) {
    if (info == GVP(HSD_ClassInfo, lbl_80277978)) {
        DP_SET(GV(lbl_80277978), NULL);
    }
    if (info == (HSD_ClassInfo*)&lbl_80219D58) {
        if (_HSD_MemCheckOwn(GVP(void, lbl_8027797C))) {
            DP_SET(GV(lbl_8027797C), NULL);
            lbl_80277984 = 0;
        }
        if (_HSD_MemCheckOwn(GVP(void, lbl_80277980))) {
            DP_SET(GV(lbl_80277980), NULL);
            lbl_80277988 = 0;
        }
        lbl_8027798C = 0;
        lbl_80277990 = 0;
    }
    GFNCALL(void (*)(HSD_ClassInfo*), PARENT_INFO->amnesia)(info);
}

#if defined(__MWERKS__)
/* NONMATCHING en C: el original direcciona la clase y sus textos desde una base común del .data de la TU. El DOL usa el asm original; el port, el C. */
asm void PObjInfoInit(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80219D58@ha
    lis r3, lbl_8021B128@ha
    stw r0, 0x14(r1)
    li r7, 0x4c
    li r8, 0x1c
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80219D58@l
    addi r4, r3, lbl_8021B128@l
    addi r3, r31, 0x0
    addi r5, r31, 0x318
    addi r6, r31, 0x330
    bl hsdInitClassInfo
    lis r8, PObjRelease@ha
    lis r7, PObjAmnesia@ha
    lis r6, HSD_PObjDisp@ha
    lis r5, SetupEnvelopeModelMtx@ha
    lis r4, PObjLoad@ha
    lis r3, PObjUpdateFunc@ha
    addi r9, r8, PObjRelease@l
    addi r8, r31, 0x0
    addi r7, r7, PObjAmnesia@l
    addi r6, r6, HSD_PObjDisp@l
    addi r5, r5, SetupEnvelopeModelMtx@l
    addi r4, r4, PObjLoad@l
    addi r0, r3, PObjUpdateFunc@l
    stw r9, 0x30(r8)
    stw r7, 0x38(r8)
    stw r6, 0x3c(r8)
    stw r5, 0x40(r8)
    stw r4, 0x44(r8)
    stw r0, 0x48(r8)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void PObjInfoInit(void) {
    hsdInitClassInfo(&lbl_80219D58.parent, &lbl_8021B128, GP_RAW(char, GA_RAW(&lbl_80219D58) + 0x318),
                     GP_RAW(char, GA_RAW(&lbl_80219D58) + 0x330), 0x4C, sizeof(HSD_PObj));
    lbl_80219D58.parent.release = GFNU(PObjRelease);
    lbl_80219D58.parent.amnesia = GFNU(PObjAmnesia);
    lbl_80219D58.m3C = GFNU(HSD_PObjDisp);
    lbl_80219D58.m40 = GFNU(SetupEnvelopeModelMtx);
    lbl_80219D58.m44 = GFNU(PObjLoad);
    lbl_80219D58.m48 = GFNU(PObjUpdateFunc);
}
#endif
