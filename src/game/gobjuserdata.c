/* RKO (27/09/26 12:13) — T5.25: game/gobjuserdata.c (0x801D8F38-0x801D902C, G4NJDA; decomp propio): datos de usuario del GObj con
 * su tipo y su función de liberación. C en el DOL. */
#include "game/gobj.h"

extern char lbl_8021BB20[0xF];   /* "gobjuserdata.c" */
extern char lbl_8021BB30[0x30];  /* "gobj->user_data_kind == HSD_GOBJ_USER_DATA_NONE" */
extern char lbl_8021BB60[0x1C];  /* "gobj->user_data_remove_func" */
void __assert(char* file, int line, char* cond);

void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data) {
    if (gobj->user_data_kind != 0xFF) {
        __assert(lbl_8021BB20, 0x28, lbl_8021BB30);
    }
    gobj->user_data_kind = kind;
    DP_SET(gobj->user_data, data);
    gobj->user_data_remove = GA_RAW(remove);
}

void fn_801D8FB4(HSD_GObj* gobj) {
    if (gobj->user_data_kind != 0xFF) {
        if (gobj->user_data_remove == 0) {
            __assert(lbl_8021BB20, 0x63, lbl_8021BB60);
        }
        GFNCALL(GObjRemoveFn, gobj->user_data_remove)(DP(void, gobj->user_data));
        gobj->user_data_kind = 0xFF;
        gobj->user_data = 0;
    }
}
