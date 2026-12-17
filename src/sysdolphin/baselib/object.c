/* RKO (27/09/26 12:20) — T5.23: sysdolphin/baselib/object.c (0x801CB1C8-0x801CB20C, G4NJDA): la clase base de los
 * objetos de HSD (hsdObj: hija de hsdClass, objetos de 8 B con el contador de referencias). C en el DOL. */
#include "sysdolphin/class.h"

extern HSD_ClassInfo lbl_8021ACA0;   /* hsdObj */
extern HSD_ClassInfo lbl_8021B128;   /* hsdClass */
extern char lbl_8021ACDC[];          /* "sysdolphin_base_library" */
extern char lbl_80276ED0[8];         /* "hsd_obj" */

void ObjInfoInit(void) {
    hsdInitClassInfo(&lbl_8021ACA0, &lbl_8021B128, lbl_8021ACDC, lbl_80276ED0, 0x3C, 8);
}
