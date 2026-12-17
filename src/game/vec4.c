/* RKO (27/09/26 12:45) — T5.27: trozo de una TU de utilidades (0x8008832C-0x80088390, G4NJDA; nombre propio): iniciar vectores
 * de 4 floats (w = 1 en +0xC o en +0, a cero) y de 3 a cero. C en el DOL. */
#include "game/sdk.h"
#include "guest/gmem.h"

EXTERN_C_BEGIN
extern const gf32 lbl_80279320;  /* 1.0f */
extern const gf32 lbl_80279338;  /* 0.0f */

typedef struct DISC_STRUCT Vec4 {
    f32 x, y, z, w;
} Vec4;

void fn_8008832C(Vec4* v) {
    v->w = lbl_80279338.v;
    v->z = lbl_80279338.v;
    v->x = lbl_80279338.v;
    v->y = lbl_80279320.v;
}

void fn_80088348(Vec4* v) {
    v->w = lbl_80279338.v;
    v->z = lbl_80279338.v;
    v->y = lbl_80279338.v;
    v->x = lbl_80279320.v;
}

void fn_80088364(Vec4* v) {
    v->w = lbl_80279338.v;
    v->z = lbl_80279338.v;
    v->y = lbl_80279338.v;
    v->x = lbl_80279338.v;
}

void fn_8008837C(Vec4* v) {
    v->z = lbl_80279338.v;
    v->y = lbl_80279338.v;
    v->x = lbl_80279338.v;
}
EXTERN_C_END
