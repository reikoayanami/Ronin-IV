/* RKO (27/09/26 13:03) — T5.28: trozo de una TU sin nombre (0x80087B40-0x80087B48, G4NJDA): matriz de mundo de un JObj. C en el DOL. */
#include "sysdolphin/jobj.h"

EXTERN_C_BEGIN
f32* fn_80087B40(HSD_JObj* jobj) {
    return (f32*)((u8*)jobj + 0x44);
}
EXTERN_C_END
