/* RKO (27/09/26 14:46) — T5.35: trozo de una TU sin nombre (0x8006324C-0x80063284, G4NJDA; entre las funciones de agarres):
 * anular el estado de +0x7FC (salvo el bit 0x8000) cuando el personaje lo pide por +0x128 / +0x148. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
#define CU32(o) (((gu32*)(c + (o)))->v)

void fn_8006324C(u8* c, s32 x) {
    u32 s = CU32(0x7FC);

    (void)x;
    if (s != 0 && !(s & 0x8000) && ((CU32(0x128) & 0x20000000) || (CU32(0x148) & 0x200000))) {
        CU32(0x7FC) = 0;
    }
}
EXTERN_C_END
