/* RKO (27/09/26 10:53) — T5.24: trozo final (mtx4) de sysdolphin/baselib/mtx.c (0x801C7038-0x801C71B0, G4NJDA; decomp
 * propio): reservas de vectores (0xC B) y matrices 3x4 (0x30 B) de HSD sobre objalloc. C en el DOL. */
#include "sysdolphin/objalloc.h"

extern HSD_ObjAllocData lbl_8024CA48;  /* vectores */
extern HSD_ObjAllocData lbl_8024CA74;  /* matrices */
extern char lbl_80276DF0[6];           /* "mtx.c" */
extern char lbl_80276DF8[4];           /* "vec" */
extern char lbl_80276DFC[4];           /* "mtx" */
void __assert(char* file, int line, char* cond);

void* HSD_VecAlloc(void) {
    void* v = HSD_ObjAlloc(&lbl_8024CA48);

    if (v == NULL) {
        __assert(lbl_80276DF0, 0x38C, lbl_80276DF8);
    }
    return v;
}

void HSD_VecFree(void* v) {
    if (v != NULL) {
        HSD_ObjFree(&lbl_8024CA48, v);
    }
}

void* HSD_MtxAlloc(void) {
    void* m = HSD_ObjAlloc(&lbl_8024CA74);

    if (m == NULL) {
        __assert(lbl_80276DF0, 0x3AB, lbl_80276DFC);
    }
    return m;
}

void HSD_MtxFree(void* m) {
    if (m != NULL) {
        HSD_ObjFree(&lbl_8024CA74, m);
    }
}

HSD_ObjAllocData* HSD_VecGetAllocData(void) {
    return &lbl_8024CA48;
}

void HSD_VecInitAllocData(void) {
    HSD_ObjAllocInit(&lbl_8024CA48, 0xC, 4);
}

HSD_ObjAllocData* HSD_MtxGetAllocData(void) {
    return &lbl_8024CA74;
}

void HSD_MtxInitAllocData(void) {
    HSD_ObjAllocInit(&lbl_8024CA74, 0x30, 4);
}
