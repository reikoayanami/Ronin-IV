/* RKO (27/09/26 11:05) — T5.24: trozo inicial de game/displayfunc.c (0x801BFEFC-0x801BFF2C, G4NJDA; decomp propio):
 * reserva de la lista Z de dibujo (0x48 B). C en el DOL. */
#include "sysdolphin/objalloc.h"

extern HSD_ObjAllocData lbl_8024B168;

void HSD_ZListInitAllocData(void) {
    HSD_ObjAllocInit(&lbl_8024B168, 0x48, 4);
}
