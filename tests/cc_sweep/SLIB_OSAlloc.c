/* RKO (26/09/26 11:05) — game/slib_file.c: SLIB_OSAlloc (0x8000F0A4) */
#include "types.h"
void* HSD_GetHeap(void);
void* OSAllocFromHeap(void* heap, u32 size);
extern s32 lbl_80276FF8;   /* nº de bloques reservados */

void* SLIB_OSAlloc(u32 size) {
    void* p = OSAllocFromHeap(HSD_GetHeap(), size);
    lbl_80276FF8++;
    return p;
}
