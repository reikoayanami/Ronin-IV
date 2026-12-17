/* RKO (27/09/26 13:03) — T5.28: trozo de una TU sin nombre (0x80088114-0x80088130, G4NJDA): traslación de una matriz 3×4. C en el
 * DOL. */
#include "sysdolphin/jobj.h"

typedef struct DISC_STRUCT Mtx34 {
    f32 m[3][4];
} Mtx34;

EXTERN_C_BEGIN
void maybeLoadBonePosition(Mtx34* m, HSD_Vec3* v) {
    v->x = m->m[0][3];
    v->y = m->m[1][3];
    v->z = m->m[2][3];
}
EXTERN_C_END
