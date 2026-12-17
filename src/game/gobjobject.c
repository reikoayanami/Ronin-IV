/* RKO (27/09/26 12:13) — T5.25: game/gobjobject.c (0x801D8DF0-0x801D8F38, G4NJDA; decomp propio): buscar GObj por clasificador y
 * el objeto HSD del GObj (tipo + objeto; al quitarlo se llama a la función de liberación de su tipo). C en el DOL. */
#include "game/gobj.h"

extern char lbl_8021BAE8[0xD];   /* "gobjobject.c" */
extern char lbl_8021BAF8[0x24];  /* "gobj->obj_kind == HSD_GOBJ_OBJ_NONE" */
void __assert(char* file, int line, char* cond);

HSD_GObj* fn_801D8DF0(u16 classifier, u8 p_link) {
    HSD_GObj* gobj;

    for (gobj = DP(HSD_GObj, GARR(lbl_80277AA4, p_link)); gobj != NULL; gobj = DP(HSD_GObj, gobj->next)) {
        if (gobj->classifier == classifier) {
            return gobj;
        }
    }
    return gobj;
}

HSD_GObj* fn_801D8E20(u16 classifier) {
    HSD_GObj* gobj;
    s32 i;

    for (i = 0; i <= lbl_80277A80.p_link_max; i++) {
        for (gobj = DP(HSD_GObj, GARR(lbl_80277AA4, (u8)i)); gobj != NULL; gobj = DP(HSD_GObj, gobj->next)) {
            if (gobj->classifier == classifier) {
                return gobj;
            }
        }
    }
    return gobj;
}

void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj) {
    if (gobj->obj_kind != 0xFF) {
        __assert(lbl_8021BAE8, 0x2A, lbl_8021BAF8);
    }
    gobj->obj_kind = kind;
    DP_SET(gobj->hsd_obj, obj);
}

void fn_801D8EDC(HSD_GObj* gobj) {
    u8 kind = gobj->obj_kind;

    if (kind != 0xFF) {
        GFNCALL(GObjRemoveFn, GARR(lbl_80277A88, kind))(DP(void, gobj->hsd_obj));
        gobj->obj_kind = 0xFF;
        gobj->hsd_obj = 0;
    }
}
