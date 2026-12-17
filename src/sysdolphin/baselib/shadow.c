/* RKO (27/09/26 11:05) — T5.24: trozo inicial de sysdolphin/baselib/shadow.c (0x801CB374-0x801CB3B0, G4NJDA; decomp
 * propio): reserva de sombras (0x28 B). C en el DOL. */
#include "sysdolphin/objalloc.h"

extern HSD_ObjAllocData lbl_8024CD28;

HSD_ObjAllocData* HSD_ShadowGetAllocData(void) {
    return &lbl_8024CD28;
}

void HSD_ShadowInitAllocData(void) {
    HSD_ObjAllocInit(&lbl_8024CD28, 0x28, 4);
}
