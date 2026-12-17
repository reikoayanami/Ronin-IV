/* RKO (27/09/26 11:05) — T5.24: trozo inicial de sysdolphin/baselib/list.c (0x801CAF00-0x801CAFB8, G4NJDA; decomp
 * propio): reservas de listas simples (8 B: siguiente + dato) y dobles (0xC B). C en el DOL. */
#include "sysdolphin/objalloc.h"

extern HSD_ObjAllocData lbl_8024CCB8;  /* SList */
extern HSD_ObjAllocData lbl_8024CCE4;  /* DList */
extern char lbl_80276EB0[7];           /* "list.c" */
extern char lbl_80276EB8[5];           /* "list" */
void __assert(char* file, int line, char* cond);
void* memset(void* p, int c, GSIZE n);

void HSD_ListInitAllocData(void) {
    HSD_ObjAllocInit(&lbl_8024CCB8, 8, 4);
    HSD_ObjAllocInit(&lbl_8024CCE4, 0xC, 4);
}

HSD_ObjAllocData* HSD_SListGetAllocData(void) {
    return &lbl_8024CCB8;
}

HSD_ObjAllocData* HSD_DListGetAllocData(void) {
    return &lbl_8024CCE4;
}

void* HSD_SListAlloc(void) {
    void* list = HSD_ObjAlloc(&lbl_8024CCB8);

    if (list == NULL) {
        __assert(lbl_80276EB0, 0x4C, lbl_80276EB8);
    }
    memset(list, 0, 8);
    return list;
}
