/* RKO (27/09/26 11:08) — T5.24: trozo final de game/mobj.c (0x801AE0C0-0x801AE444, G4NJDA; decomp propio): liberar y
 * reservar MObj y materiales, lista de texturas de sombra y la clase hsdMObj (hija de hsdClass). */
#include "sysdolphin/mobj.h"

extern HSD_ObjInfo lbl_80219390;           /* hsdMObj */
extern HSD_ClassInfo lbl_8021B128;         /* hsdClass */
extern GPTR(HSD_ClassInfo) lbl_80277930;    /* clase por defecto fijada */
extern GPTR(void) lbl_80277938;
extern GPTR(HSD_TObj) lbl_8027793C;         /* texturas de sombra */
extern const gf32 lbl_8027BF24;             /* 1.0f */
extern char lbl_80276C58[7];               /* "mobj.c" */
extern char lbl_80276C60[5];               /* "mobj" */
extern char lbl_80276C70[4];               /* "mat" */
extern char lbl_80276C74[5];               /* "tobj" */
void __assert(char* file, int line, char* cond);
void* memset(void* p, int c, GSIZE n);
void HSD_TExpFreeTevDesc(void* tevdesc);
void HSD_TExpFreeList(void* texp, int type, int all);
void HSD_MObjSetup(void);
void HSD_MObjUnset(void);
int MObjLoad(HSD_MObj* mobj, HSD_MObjDesc* desc);
void MObjMakeTExp(void);
void MObjSetupTev(void);
void MObjUpdateFunc(void);

typedef void (*ObjFn)(void* obj);
#define PARENT_INFO DP(HSD_ClassInfo, lbl_80219390.parent.parent)

void HSD_MObjRemove(HSD_MObj* mobj) {
    if (mobj != NULL) {
        GFNCALL(ObjFn, HSD_OBJ_INFO(mobj)->parent.release)(mobj);
        GFNCALL(ObjFn, HSD_OBJ_INFO(mobj)->parent.destroy)(mobj);
    }
}

HSD_MObj* HSD_MObjAlloc(void) {
    HSD_MObj* mobj = (HSD_MObj*)hsdNew(GVP(HSD_ClassInfo, lbl_80277930) != NULL ? GVP(HSD_ClassInfo, lbl_80277930)
                                                                             : (HSD_ClassInfo*)&lbl_80219390);

    if (mobj == NULL) {
        __assert(lbl_80276C58, 0x44A, lbl_80276C60);
    }
    return mobj;
}

HSD_Material* HSD_MaterialAlloc(void) {
    HSD_Material* mat = (HSD_Material*)hsdAllocMemPiece(sizeof(HSD_Material));

    if (mat == NULL) {
        __assert(lbl_80276C58, 0x466, lbl_80276C70);
    }
    memset(mat, 0, sizeof(HSD_Material));
    mat->alpha = lbl_8027BF24.v;
    return mat;
}

void HSD_MObjAddShadowTexture(HSD_TObj* tobj) {
    HSD_TObj* t;

    if (tobj == NULL) {
        __assert(lbl_80276C58, 0x495, lbl_80276C74);
    }
    for (t = GVP(HSD_TObj, lbl_8027793C); t != NULL; t = DP(HSD_TObj, t->next)) {
        if (t == tobj) {
            return;
        }
    }
    DP_SET(tobj->next, GVP(HSD_TObj, lbl_8027793C));
    DP_SET(GV(lbl_8027793C), tobj);
}

void HSD_MObjDeleteShadowTexture(HSD_TObj* tobj) {
    gu32* p;
    HSD_TObj* t;

    if (tobj != NULL) {
        for (p = (gu32*)&lbl_8027793C; (t = DP(HSD_TObj, p->v)) != NULL; p = (gu32*)((u8*)t + 8)) {
            if (t == tobj) {
                p->v = GA_RAW(tobj->next);
                tobj->next = 0;
                return;
            }
        }
        return;
    }
    while ((t = GVP(HSD_TObj, lbl_8027793C)) != NULL) {
        HSD_TObj* next = DP(HSD_TObj, t->next);

        t->next = 0;
        DP_SET(GV(lbl_8027793C), next);
    }
}

void MObjRelease(HSD_MObj* mobj) {
    HSD_AObjRemove(DP(void, mobj->aobj));
    hsdFreeMemPiece(DP(void, mobj->mat), sizeof(HSD_Material));
    HSD_TObjRemoveAll(DP(HSD_TObj, mobj->tobj));
    if (mobj->tevdesc != 0) {
        HSD_TExpFreeTevDesc(DP(void, mobj->tevdesc));
    }
    if (mobj->texp != 0) {
        HSD_TExpFreeList(DP(void, mobj->texp), 7, 1);
    }
    if (mobj->pe != 0) {
        hsdFreeMemPiece(DP(void, mobj->pe), 0xC);
    }
    GFNCALL(ObjFn, PARENT_INFO->release)(mobj);
}

void MObjAmnesia(HSD_ClassInfo* info) {
    if (info == GVP(HSD_ClassInfo, lbl_80277930)) {
        DP_SET(GV(lbl_80277930), NULL);
    }
    if (info == (HSD_ClassInfo*)&lbl_80219390) {
        DP_SET(GV(lbl_80277938), NULL);
        DP_SET(GV(lbl_8027793C), NULL);
    }
    GFNCALL(void (*)(HSD_ClassInfo*), PARENT_INFO->amnesia)(info);
}

#if defined(__MWERKS__)
/* NONMATCHING en C: el original direcciona la clase y sus textos desde una base común del .data de la TU. El DOL usa el asm original; el port, el C. */
asm void MObjInfoInit(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80219390@ha
    lis r3, lbl_8021B128@ha
    stw r0, 0x14(r1)
    li r7, 0x54
    li r8, 0x20
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80219390@l
    addi r4, r3, lbl_8021B128@l
    addi r3, r31, 0x0
    addi r5, r31, 0x148
    addi r6, r31, 0x160
    bl hsdInitClassInfo
    lis r10, MObjRelease@ha
    lis r9, MObjAmnesia@ha
    lis r8, HSD_MObjSetup@ha
    lis r7, HSD_MObjUnset@ha
    lis r6, MObjLoad@ha
    lis r5, MObjMakeTExp@ha
    lis r4, MObjSetupTev@ha
    lis r3, MObjUpdateFunc@ha
    addi r11, r10, MObjRelease@l
    addi r10, r31, 0x0
    addi r9, r9, MObjAmnesia@l
    addi r8, r8, HSD_MObjSetup@l
    addi r7, r7, HSD_MObjUnset@l
    addi r6, r6, MObjLoad@l
    addi r5, r5, MObjMakeTExp@l
    addi r4, r4, MObjSetupTev@l
    addi r0, r3, MObjUpdateFunc@l
    stw r11, 0x30(r10)
    stw r9, 0x38(r10)
    stw r8, 0x3c(r10)
    stw r7, 0x50(r10)
    stw r6, 0x40(r10)
    stw r5, 0x44(r10)
    stw r4, 0x48(r10)
    stw r0, 0x4c(r10)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void MObjInfoInit(void) {
    hsdInitClassInfo(&lbl_80219390.parent, &lbl_8021B128, GP_RAW(char, GA_RAW(&lbl_80219390) + 0x148),
                     GP_RAW(char, GA_RAW(&lbl_80219390) + 0x160), sizeof(HSD_ObjInfo), sizeof(HSD_MObj));
    lbl_80219390.parent.release = GFNU(MObjRelease);
    lbl_80219390.parent.amnesia = GFNU(MObjAmnesia);
    lbl_80219390.m3C = GFNU(HSD_MObjSetup);
    lbl_80219390.m50 = GFNU(HSD_MObjUnset);
    lbl_80219390.m40 = GFNU(MObjLoad);
    lbl_80219390.m44 = GFNU(MObjMakeTExp);
    lbl_80219390.m48 = GFNU(MObjSetupTev);
    lbl_80219390.m4C = GFNU(MObjUpdateFunc);
}
#endif
