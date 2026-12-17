/* RKO (27/09/26 11:08) — T5.24: trozo de game/mobj.c (0x801AD220-0x801AD360, G4NJDA; decomp propio, KAR solo de
 * referencia): carga de un MObj (material) desde su descriptor: modo de render, lista de texturas, copia del material
 * y del estado de píxel; después se compila su TEV. */
#include "sysdolphin/mobj.h"

extern char lbl_80276C58[7];     /* "mobj.c" */
extern char lbl_80276C60[5];     /* "mobj" */
void __assert(char* file, int line, char* cond);
void* memcpy(void* d, const void* s, GSIZE n);

typedef int (*MObjLoadFn)(HSD_MObj* mobj, HSD_MObjDesc* desc);

int MObjLoad(HSD_MObj* mobj, HSD_MObjDesc* desc) {
    mobj->rendermode = desc->rendermode;
    DP_SET(mobj->tobj, HSD_TObjLoadDesc(DP(HSD_TObjDesc, desc->texdesc)));
    DP_SET(mobj->mat, HSD_MaterialAlloc());
    memcpy(DP(void, mobj->mat), DP(void, desc->mat), sizeof(HSD_Material));
    mobj->rendermode |= 0x1000;
    if (desc->pedesc != 0) {
        DP_SET(mobj->pe, hsdAllocMemPiece(0xC));
        memcpy(DP(void, mobj->pe), DP(void, desc->pedesc), 0xC);
    }
    mobj->aobj = 0;
    return 0;
}

HSD_MObj* HSD_MObjLoadDesc(HSD_MObjDesc* desc) {
    HSD_ClassInfo* info;
    HSD_MObj* mobj;

    if (desc != NULL) {
        if (desc->class_name == 0 || (info = hsdSearchClassInfo(DP(char, desc->class_name))) == NULL) {
            mobj = HSD_MObjAlloc();
        } else {
            mobj = (HSD_MObj*)hsdNew(info);
            if (mobj == NULL) {
                __assert(lbl_80276C58, 0x175, lbl_80276C60);
            }
        }
        GFNCALL(MObjLoadFn, HSD_OBJ_INFO(mobj)->m40)(mobj, desc);
        HSD_MObjCompileTev(mobj);
        return mobj;
    }
    return NULL;
}
