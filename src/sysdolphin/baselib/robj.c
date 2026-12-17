/* RKO (27/09/26 11:05) — T5.24: trozo inicial de sysdolphin/baselib/robj.c (0x801C78B4-0x801C7910, G4NJDA; decomp
 * propio): reservas de RObj (0x1C B) y de sus valores (0xC B). C en el DOL. */
#include "sysdolphin/objalloc.h"

extern HSD_ObjAllocData lbl_8024CAA0;
extern HSD_ObjAllocData lbl_8024CACC;

void HSD_RObjInitAllocData(void) {
    HSD_ObjAllocInit(&lbl_8024CAA0, 0x1C, 4);
    HSD_ObjAllocInit(&lbl_8024CACC, 0xC, 4);
}

HSD_ObjAllocData* HSD_RObjGetAllocData(void) {
    return &lbl_8024CAA0;
}

HSD_ObjAllocData* HSD_RvalueObjGetAllocData(void) {
    return &lbl_8024CACC;
}
