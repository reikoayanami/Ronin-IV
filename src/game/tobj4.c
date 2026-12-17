/* RKO (27/09/26 11:09) — T5.24: trozo final de game/tobj.c (0x801AADF0-0x801AB264, G4NJDA; decomp propio): liberar y
 * reservar TObj, paletas (0x10 B), TEV de textura (0x20 B) y descriptores de imagen (0x18 B), y la clase hsdTObj
 * (hija de hsdObj). */
#include "sysdolphin/mobj.h"

extern HSD_ObjInfo lbl_80218B30;           /* hsdTObj */
extern HSD_ClassInfo lbl_8021ACA0;         /* hsdObj */
extern GPTR(HSD_ClassInfo) lbl_802778C0;    /* clase por defecto fijada */
extern GPTR(HSD_TObj) lbl_802778C4;
extern char lbl_80276C08[7];               /* "tobj.c" */
extern char lbl_80276C24[5];               /* "tlut" */
extern char lbl_80276C30[4];               /* "new" */
extern char lbl_80276C34[4];               /* "tev" */
extern char lbl_80276C38[6];               /* "idesc" */
void __assert(char* file, int line, char* cond);
void* memset(void* p, int c, GSIZE n);
void HSD_Free(void* p);
void MakeTextureMtx(void);
int TObjLoad(HSD_TObj* tobj, HSD_TObjDesc* desc);
void TObjMakeTExp(void);
void TObjUpdateFunc(void);

typedef void (*ObjFn)(void* obj);
#define PARENT_INFO DP(HSD_ClassInfo, lbl_80218B30.parent.parent)

void HSD_TObjRemoveAll(HSD_TObj* tobj) {
    HSD_TObj* next;

    for (; tobj != NULL; tobj = next) {
        next = DP(HSD_TObj, tobj->next);
        if (tobj != NULL) {
            GFNCALL(ObjFn, HSD_OBJ_INFO(tobj)->parent.release)(tobj);
            GFNCALL(ObjFn, HSD_OBJ_INFO(tobj)->parent.destroy)(tobj);
        }
    }
}

HSD_TObj* HSD_TObjAlloc(void) {
    HSD_TObj* tobj = (HSD_TObj*)hsdNew(GVP(HSD_ClassInfo, lbl_802778C0) != NULL ? GVP(HSD_ClassInfo, lbl_802778C0)
                                                                             : (HSD_ClassInfo*)&lbl_80218B30);

    if (tobj == NULL) {
        __assert(lbl_80276C08, 0x812, lbl_80276C30);
    }
    return tobj;
}

void HSD_TObjFree(HSD_TObj* tobj) {
    if (tobj != NULL) {
        GFNCALL(ObjFn, HSD_OBJ_INFO(tobj)->parent.destroy)(tobj);
    }
}

void* HSD_TlutAlloc(void) {
    void* tlut = hsdAllocMemPiece(0x10);

    if (tlut == NULL) {
        __assert(lbl_80276C08, 0x82F, lbl_80276C24);
    }
    memset(tlut, 0, 0x10);
    return tlut;
}

void HSD_TlutFree(void* tlut) {
    if (tlut != NULL) {
        hsdFreeMemPiece(tlut, 0x10);
    }
}

void* HSD_TObjTevAlloc(void) {
    void* tev = hsdAllocMemPiece(0x20);

    if (tev == NULL) {
        __assert(lbl_80276C08, 0x85A, lbl_80276C34);
    }
    memset(tev, 0, 0x20);
    return tev;
}

void* HSD_ImageDescAlloc(void) {
    void* idesc = hsdAllocMemPiece(0x18);

    if (idesc == NULL) {
        __assert(lbl_80276C08, 0x885, lbl_80276C38);
    }
    memset(idesc, 0, 0x18);
    return idesc;
}

void HSD_ImageDescFree(void* idesc) {
    hsdFreeMemPiece(idesc, 0x18);
}

int TObjInit(HSD_TObj* tobj) {
    int r = GFNCALL(int (*)(void*), PARENT_INFO->init)(tobj);

    if (r >= 0) {
        r = 0;
        tobj->id = 0xFFFF;
    }
    return r;
}

void TObjRelease(HSD_TObj* tobj) {
    HSD_AObjRemove(DP(void, tobj->aobj));
    if (tobj->tlut != 0) {
        hsdFreeMemPiece(DP(void, tobj->tlut), 0x10);
    }
    if (tobj->tev != 0) {
        hsdFreeMemPiece(DP(void, tobj->tev), 0x20);
    }
    if (tobj->tluttbl != 0) {
        int i;

        for (i = 0; DP(gu32, tobj->tluttbl)[i].v != 0; i++) {
            if (DP(gu32, tobj->tluttbl)[i].v != 0) {
                hsdFreeMemPiece(DP(void, DP(gu32, tobj->tluttbl)[i].v), 0x10);
            }
        }
        HSD_Free(DP(void, tobj->tluttbl));
    }
    GFNCALL(ObjFn, PARENT_INFO->release)(tobj);
}

void TObjAmnesia(HSD_ClassInfo* info) {
    if (info == GVP(HSD_ClassInfo, lbl_802778C0)) {
        DP_SET(GV(lbl_802778C0), NULL);
    }
    if (info == (HSD_ClassInfo*)&lbl_80218B30) {
        DP_SET(GV(lbl_802778C4), NULL);
    }
    GFNCALL(void (*)(HSD_ClassInfo*), PARENT_INFO->amnesia)(info);
}

#if defined(__MWERKS__)
/* NONMATCHING en C: el original direcciona la clase y sus textos desde una base común del .data de la TU. El DOL usa el asm original; el port, el C. */
asm void TObjInfoInit(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80218B30@ha
    lis r3, lbl_8021ACA0@ha
    stw r0, 0x14(r1)
    li r7, 0x4c
    li r8, 0xac
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80218B30@l
    addi r4, r3, lbl_8021ACA0@l
    addi r3, r31, 0x0
    addi r5, r31, 0x4a8
    addi r6, r31, 0x4c0
    bl hsdInitClassInfo
    lis r9, TObjInit@ha
    lis r8, TObjRelease@ha
    lis r7, TObjAmnesia@ha
    lis r6, TObjLoad@ha
    lis r5, TObjMakeTExp@ha
    lis r4, MakeTextureMtx@ha
    lis r3, TObjUpdateFunc@ha
    addi r10, r9, TObjInit@l
    addi r9, r31, 0x0
    addi r8, r8, TObjRelease@l
    addi r7, r7, TObjAmnesia@l
    addi r6, r6, TObjLoad@l
    addi r5, r5, TObjMakeTExp@l
    addi r4, r4, MakeTextureMtx@l
    addi r0, r3, TObjUpdateFunc@l
    stw r10, 0x2c(r9)
    stw r8, 0x30(r9)
    stw r7, 0x38(r9)
    stw r6, 0x40(r9)
    stw r5, 0x44(r9)
    stw r4, 0x3c(r9)
    stw r0, 0x48(r9)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void TObjInfoInit(void) {
    hsdInitClassInfo(&lbl_80218B30.parent, &lbl_8021ACA0, GP_RAW(char, GA_RAW(&lbl_80218B30) + 0x4A8),
                     GP_RAW(char, GA_RAW(&lbl_80218B30) + 0x4C0), 0x4C, sizeof(HSD_TObj));
    lbl_80218B30.parent.init = GFNU(TObjInit);
    lbl_80218B30.parent.release = GFNU(TObjRelease);
    lbl_80218B30.parent.amnesia = GFNU(TObjAmnesia);
    lbl_80218B30.m40 = GFNU(TObjLoad);
    lbl_80218B30.m44 = GFNU(TObjMakeTExp);
    lbl_80218B30.m3C = GFNU(MakeTextureMtx);
    lbl_80218B30.m48 = GFNU(TObjUpdateFunc);
}
#endif
