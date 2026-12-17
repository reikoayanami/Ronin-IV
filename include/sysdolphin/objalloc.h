/* RKO (27/09/26 10:48) — T5.24: reservas de objetos de tamaño fijo de HSD (baselib/objalloc.c) y tabla de IDs (id.c).
 * Cada reserva es un HSD_ObjAllocData (0x2C B) con su lista de libres (cada objeto libre empieza por el puntero al
 * siguiente); las reservas se encadenan en una lista global. Los bloques salen del heap de HSD o de un heap propio
 * fijado con HSD_ObjSetHeap. */
#ifndef SYSDOLPHIN_OBJALLOC_H
#define SYSDOLPHIN_OBJALLOC_H
#include "game/sdk.h"
#include "guest/gmem.h"

typedef struct DISC_STRUCT HSD_ObjAllocData {
    u32 num_limited : 1;       /* 0x00 bit 31: tope de objetos */
    u32 heap_limited : 1;      /*      bit 30: tope por memoria libre del heap */
    u32 : 30;
    DISC_PTR(void) freehead;   /* 0x04 */
    u32 used;                  /* 0x08 */
    u32 free;                  /* 0x0C */
    u32 peak;                  /* 0x10 */
    u32 num_limit;             /* 0x14 */
    u32 heap_limit_size;       /* 0x18 */
    u32 heap_limit_num;        /* 0x1C */
    u32 size;                  /* 0x20 */
    u32 align;                 /* 0x24 */
    DISC_PTR(struct HSD_ObjAllocData) next; /* 0x28 */
} HSD_ObjAllocData;
GMEM_ASSERT_SIZE(HSD_ObjAllocData, 0x2C);

typedef struct DISC_STRUCT HSD_ObjHeap {
    u32 top;                   /* 0x00 */
    u32 curr;                  /* 0x04 */
    u32 size;                  /* 0x08 */
    u32 remain;                /* 0x0C */
} HSD_ObjHeap;

/* entrada de la tabla de IDs: 101 cubos, encadenados */
typedef struct DISC_STRUCT HSD_IDEntry {
    DISC_PTR(struct HSD_IDEntry) next; /* 0x00 */
    u32 id;                    /* 0x04 */
    DISC_PTR(void) data;       /* 0x08 */
} HSD_IDEntry;
GMEM_ASSERT_SIZE(HSD_IDEntry, 0xC);

typedef struct DISC_STRUCT HSD_IDTable {
    DISC_PTR(HSD_IDEntry) table[101];
} HSD_IDTable;

void HSD_ObjSetHeap(u32 size, void* top);
void HSD_ObjGetHeap(u32* size, u32* top);
u32 HSD_ObjAllocAddFree(HSD_ObjAllocData* data, u32 num);
void* HSD_ObjAlloc(HSD_ObjAllocData* data);
void HSD_ObjFree(HSD_ObjAllocData* data, void* obj);
void HSD_ObjAllocInit(HSD_ObjAllocData* data, u32 size, u32 align);
s32 HSD_GetNbBits(u32 x);

HSD_ObjAllocData* HSD_IDGetAllocData(void);
void HSD_IDInitAllocData(void);
void HSD_IDSetup(void);
void HSD_IDInsertToTable(HSD_IDTable* t, u32 id, void* data);
void HSD_IDRemoveByIDFromTable(HSD_IDTable* t, u32 id);
void* HSD_IDGetDataFromTable(HSD_IDTable* t, u32 id, s32* success);
#endif
