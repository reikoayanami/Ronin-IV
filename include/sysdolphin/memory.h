/* RKO (27/09/26 11:55) — T5.23: memoria de HSD (baselib/memory.c): 5 callbacks del juego registrados por HSD_OSInit. */
#ifndef SYSDOLPHIN_MEMORY_H
#define SYSDOLPHIN_MEMORY_H
#include "game/sdk.h"
#include "guest/gmem.h"

typedef struct DISC_STRUCT HSD_MemoryCallbacks {
    gmem_u32 alloc;      /* void* (u32 size, u32 align, int flag) */
    gmem_u32 free;       /* void (void*) */
    gmem_u32 clear;      /* void (void) */
    gmem_u32 remain;     /* u32 (void) */
    gmem_u32 check_own;  /* int (void*) */
} HSD_MemoryCallbacks;

void _HSD_MemSetCallbacks(HSD_MemoryCallbacks* cb, u32 size);
void* _HSD_MemAlloc(u32 size, u32 align, int flag);
u32 _HSD_MemGetRemain(void);
int _HSD_MemCheckOwn(void* p);
void HSD_Free(void* p);
void* HSD_Alloc(u32 size);
#endif
