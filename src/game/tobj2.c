/* RKO (27/09/26 11:09) — T5.24: trozo de game/tobj.c (0x801A8928-0x801A8BBC, G4NJDA; decomp propio, KAR solo de
 * referencia): carga de la lista de texturas (TObj) desde sus descriptores: la TObj copia la transformación, el modo
 * de repetición y de mezcla y apunta a la imagen del .dat; paleta y TEV se copian a piezas propias. */
#include "sysdolphin/mobj.h"

extern GPTR(HSD_TObj) lbl_802778C4;         /* lista de texturas actual */
extern char lbl_80276C08[7];               /* "tobj.c" */
extern char lbl_80276C10[5];               /* "tobj" */
void __assert(char* file, int line, char* cond);
void* memcpy(void* d, const void* s, GSIZE n);

void* HSD_TlutLoadDesc(void* desc);
void* HSD_TObjTevLoadDesc(void* desc);

typedef int (*TObjLoadFn)(HSD_TObj* tobj, HSD_TObjDesc* desc);

int TObjLoad(HSD_TObj* tobj, HSD_TObjDesc* desc) {
    DP_SET(tobj->next, HSD_TObjLoadDesc(DP(HSD_TObjDesc, desc->next)));
    tobj->id = desc->id;
    tobj->src = desc->src;
    tobj->mtx_dirty = 0x3C;
    tobj->rotate[0] = desc->rotate[0];
    tobj->rotate[1] = desc->rotate[1];
    tobj->rotate[2] = desc->rotate[2];
    tobj->scale = desc->scale;
    tobj->translate = desc->translate;
    tobj->wrap_s = desc->wrap_s;
    tobj->wrap_t = desc->wrap_t;
    tobj->repeat_s = desc->repeat_s;
    tobj->repeat_t = desc->repeat_t;
    tobj->flags = desc->flags;
    tobj->blending = desc->blending;
    tobj->mag_filt = desc->mag_filt;
    tobj->imagedesc = desc->imagedesc;
    DP_SET(tobj->tlut, HSD_TlutLoadDesc(DP(void, desc->tlutdesc)));
    tobj->lod = desc->lod;
    tobj->aobj = 0;
    tobj->flags |= 0x80000000;
    tobj->tlut_no = 0xFF;
    DP_SET(tobj->tev, HSD_TObjTevLoadDesc(DP(void, desc->tevdesc)));
    _HSD_NeedCacheInvalidate(2);
    return 0;
}

HSD_TObj* HSD_TObjLoadDesc(HSD_TObjDesc* desc) {
    HSD_ClassInfo* info;
    HSD_TObj* tobj;

    if (desc != NULL) {
        if (desc->class_name == 0 || (info = hsdSearchClassInfo(DP(char, desc->class_name))) == NULL) {
            tobj = HSD_TObjAlloc();
        } else {
            tobj = (HSD_TObj*)hsdNew(info);
            if (tobj == NULL) {
                __assert(lbl_80276C08, 0x1ED, lbl_80276C10);
            }
        }
        GFNCALL(TObjLoadFn, HSD_OBJ_INFO(tobj)->m40)(tobj, desc);
        return tobj;
    }
    return NULL;
}

void* HSD_TlutLoadDesc(void* desc) {
    if (desc != NULL) {
        void* tlut = HSD_TlutAlloc();

        memcpy(tlut, desc, 0x10);
        return tlut;
    }
    return NULL;
}

void* HSD_TObjTevLoadDesc(void* desc) {
    if (desc != NULL) {
        void* tev = HSD_TObjTevAlloc();

        memcpy(tev, desc, 0x20);
        return tev;
    }
    return NULL;
}

HSD_TObj* _HSD_TObjGetCurrentByType(HSD_TObj* from, u32 mapping) {
    HSD_TObj* tp = from == NULL ? GVP(HSD_TObj, lbl_802778C4) : DP(HSD_TObj, from->next);

    for (; tp != NULL; tp = DP(HSD_TObj, tp->next)) {
        if ((tp->flags & 0xF) == mapping) {
            return tp;
        }
    }
    return NULL;
}
