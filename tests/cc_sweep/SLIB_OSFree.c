/* RKO (26/09/26 11:15) — game/slib_file.c: SLIB_OSFree */
#include "types.h"
void* HSD_GetHeap(void);
void OSFreeToHeap(void* heap, void* ptr);
extern s32 lbl_80276FF8;

void SLIB_OSFree(void* ptr) {
    lbl_80276FF8--;
    OSFreeToHeap(HSD_GetHeap(), ptr);
}
