/* RKO (27/09/26 11:05) — T5.24: trozo inicial de sysdolphin/baselib/aobj.c (0x801AE444-0x801AE490, G4NJDA; decomp
 * propio): reserva de AObj (0x1C B) y callback de fin de animación. C en el DOL. */
#include "sysdolphin/objalloc.h"

extern HSD_ObjAllocData lbl_8024B0D0;
extern u32 lbl_80277944;
extern u32 lbl_80277948;

void HSD_AObjInitAllocData(void) {
    HSD_ObjAllocInit(&lbl_8024B0D0, 0x1C, 4);
}

HSD_ObjAllocData* HSD_AObjGetAllocData(void) {
    return &lbl_8024B0D0;
}

void HSD_AObjInitEndCallBack(void) {
    lbl_80277948 = 0;
    lbl_80277944 = 0;
}
