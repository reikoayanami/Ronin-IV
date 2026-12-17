/* RKO (27/09/26 11:05) — T5.24: trozo inicial de sysdolphin/baselib/fobj.c (0x801B5CCC-0x801B5D08, G4NJDA; decomp
 * propio): reserva de FObj (0x30 B). C en el DOL. */
#include "sysdolphin/objalloc.h"

extern HSD_ObjAllocData lbl_8024B128;

HSD_ObjAllocData* HSD_FObjGetAllocData(void) {
    return &lbl_8024B128;
}

void HSD_FObjInitAllocData(void) {
    HSD_ObjAllocInit(&lbl_8024B128, 0x30, 4);
}
