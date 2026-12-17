/* RKO (27/09/26 14:14) — T5.32: trozo de una TU sin nombre (0x80062050-0x800620C8, G4NJDA): referencia del escenario. Matriz
 * de mundo del escenario (GameCfg+0x221C → +0x3C, matriz en +0x7C; si no hay, una por defecto) y su altura. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
extern u8 lbl_802261D8[];           /* GameCfg */
extern u8 lbl_8022342C[];           /* matriz por defecto */
extern gf32 lbl_80278E2C;           /* altura por defecto */

#define STAGE() (((gu32*)(lbl_802261D8 + 0x221C))->v)

void* fn_80062050(void) {
    u8* s;

    if (STAGE() == 0) {
        return lbl_8022342C;
    }
    s = DP(u8, ((gu32*)(DP(u8, STAGE()) + 0x3C))->v);
    if (s != NULL) {
        return s + 0x7C;
    }
    return lbl_8022342C;
}

f32 fn_80062090(void) {
    u8* s;

    if (STAGE() == 0) {
        return lbl_80278E2C.v;
    }
    s = DP(u8, ((gu32*)(DP(u8, STAGE()) + 0x3C))->v);
    if (s != NULL) {
        return ((gf32*)(s + 0x68))->v;
    }
    return lbl_80278E2C.v;
}
EXTERN_C_END
