/* RKO (27/09/26 11:55) — T5.23: sysdolphin/baselib/memory.c (0x801CB20C-0x801CB374, G4NJDA; decomp propio): la memoria
 * de HSD pasa por 5 callbacks que registra el juego (HSD_OSInit → los _HSD_Mem*DefaultCB de initialize.c, sobre el heap
 * de HSD). HSD_Alloc pide alineación de 32. C en el DOL. */
#include "sysdolphin/memory.h"

extern HSD_MemoryCallbacks lbl_8024CD10;
extern char lbl_8021ACF8[];      /* "memory.c" */
extern char lbl_8021AD04[];      /* "size == sizeof(HSD_MemoryCallbacks)" */
void __assert(char* file, int line, char* cond);

typedef void* (*HSD_AllocCB)(u32 size, u32 align, int flag);

void _HSD_MemSetCallbacks(HSD_MemoryCallbacks* cb, u32 size) {
    if (size != sizeof(HSD_MemoryCallbacks)) {
        __assert(lbl_8021ACF8, 0x14, lbl_8021AD04);
    }
    lbl_8024CD10 = *cb;
}

void* _HSD_MemAlloc(u32 size, u32 align, int flag) {
    return GFNCALL(HSD_AllocCB, lbl_8024CD10.alloc)(size, align, flag);
}

u32 _HSD_MemGetRemain(void) {
    return GFNCALL(u32 (*)(void), lbl_8024CD10.remain)();
}

int _HSD_MemCheckOwn(void* p) {
    return GFNCALL(int (*)(void*), lbl_8024CD10.check_own)(p);
}

void HSD_Free(void* p) {
    GFNCALL(void (*)(void*), lbl_8024CD10.free)(p);
}

void* HSD_Alloc(u32 size) {
    return GFNCALL(HSD_AllocCB, lbl_8024CD10.alloc)(size, 0x20, 0);
}
