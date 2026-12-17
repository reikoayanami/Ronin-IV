/* RKO (27/09/26 12:05) — T5.23: sistema de clases de HSD (baselib/class.c). Cada clase es un HSD_ClassInfo en .data
 * con su función de inicialización (se llama la primera vez que se usa: rellena los métodos) y una tabla de métodos
 * desde +0x28; las subclases copian los métodos del padre (hsdInitClassInfo) y cambian los suyos. Los objetos empiezan
 * por el puntero a su clase. En el port los métodos son direcciones de consola (GFN/GFNCALL). */
#ifndef SYSDOLPHIN_CLASS_H
#define SYSDOLPHIN_CLASS_H
#include "game/sdk.h"
#include "guest/gmem.h"

typedef struct DISC_STRUCT HSD_ClassInfo {
    gmem_u32 info_init;        /* 0x00 void (void) */
    u32 flags;                 /* 0x04 1 = ya inicializada */
    DISC_PTR(char) library;    /* 0x08 */
    DISC_PTR(char) name;       /* 0x0C */
    s16 obj_size;              /* 0x10 */
    s16 info_size;             /* 0x12 */
    DISC_PTR(struct HSD_ClassInfo) parent; /* 0x14 */
    DISC_PTR(struct HSD_ClassInfo) next;   /* 0x18 hermanas */
    DISC_PTR(struct HSD_ClassInfo) child;  /* 0x1C */
    u32 nb_exist;              /* 0x20 */
    u32 nb_peak;               /* 0x24 */
    gmem_u32 alloc;            /* 0x28 void* (HSD_ClassInfo*) */
    gmem_u32 init;             /* 0x2C int (void* obj) */
    gmem_u32 release;          /* 0x30 void (void* obj) */
    gmem_u32 destroy;          /* 0x34 void (void* obj) */
    gmem_u32 amnesia;          /* 0x38 void (HSD_ClassInfo*) */
} HSD_ClassInfo;
GMEM_ASSERT_SIZE(HSD_ClassInfo, 0x3C);

/* tamaño de pieza de la reserva de clases (múltiplos de 32 B) */
typedef struct DISC_STRUCT HSD_MemoryEntry {
    u32 size;                  /* 0x00 */
    s32 nb_alloc;              /* 0x04 */
    s32 nb_free;               /* 0x08 */
    DISC_PTR(void) free_list;  /* 0x0C piezas libres (cada una empieza por el puntero a la siguiente) */
    DISC_PTR(struct HSD_MemoryEntry) next; /* 0x10 siguiente tamaño existente */
} HSD_MemoryEntry;
GMEM_ASSERT_SIZE(HSD_MemoryEntry, 0x14);

#define HSD_CLASS_INFO(o) DP(HSD_ClassInfo, *(gmem_u32*)&((gu32*)(o))->v)

void hsdInitClassInfo(HSD_ClassInfo* info, HSD_ClassInfo* parent, char* library, char* name, s32 info_size,
                      s32 obj_size);
HSD_MemoryEntry* GetMemoryEntry(int i);
void* hsdAllocMemPiece(s32 size);
void hsdFreeMemPiece(void* p, s32 size);
void* _hsdClassAlloc(HSD_ClassInfo* info);
int _hsdClassInit(void* obj);
void _hsdClassRelease(void* obj);
void _hsdClassDestroy(void* obj);
void _hsdClassAmnesia(HSD_ClassInfo* info);
void _hsdClassInfoInit(void);
void* hsdNew(HSD_ClassInfo* info);
HSD_ClassInfo* hsdSearchClassInfo(char* name);
#endif
