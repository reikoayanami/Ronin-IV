/* RKO (27/09/26 11:20) — T5.23: archivos HSD (.dat). */
#ifndef SYSDOLPHIN_ARCHIVE_H
#define SYSDOLPHIN_ARCHIVE_H
#include "game/sdk.h"
#include "guest/gmem.h"

typedef struct DISC_STRUCT HSD_ArchiveHeader {
    u32 file_size;             /* 0x00 */
    u32 data_size;             /* 0x04 */
    u32 nb_reloc;              /* 0x08 */
    u32 nb_public;             /* 0x0C */
    u32 nb_extern;             /* 0x10 */
    u8 version[4];             /* 0x14 */
    u32 pad[2];                /* 0x18 */
} HSD_ArchiveHeader;

typedef struct DISC_STRUCT HSD_ArchiveSym {
    u32 offset;                /* en los datos */
    u32 name;                  /* en la tabla de nombres */
} HSD_ArchiveSym;

typedef struct DISC_STRUCT HSD_Archive {
    HSD_ArchiveHeader header;  /* 0x00 */
    DISC_PTR(u8) data;         /* 0x20 */
    DISC_PTR(u32) reloc;       /* 0x24 */
    DISC_PTR(HSD_ArchiveSym) pub; /* 0x28 */
    DISC_PTR(HSD_ArchiveSym) ext; /* 0x2C */
    DISC_PTR(char) symbols;    /* 0x30 */
    DISC_PTR(struct HSD_Archive) next; /* 0x34 lista de dependencias */
    DISC_PTR(char) name;       /* 0x38 */
    u32 flags;                 /* 0x3C 1 = montado sobre un fichero ya cargado (no se liberan las partes) */
    DISC_PTR(void) top;        /* 0x40 */
} HSD_Archive;
GMEM_ASSERT_SIZE(HSD_Archive, 0x44);

int HSD_ArchiveParse(HSD_Archive* ar, u8* data, u32 size);
void* HSD_ArchiveGetPublicAddress(HSD_Archive* ar, char* name);
char* HSD_ArchiveGetExtern(HSD_Archive* ar, int i);
void HSD_ArchiveLocateExtern(HSD_Archive* ar, char* name, void* addr);
void HSD_ArchiveFree(HSD_Archive* ar);
void HSD_ArchiveLoadDepends(HSD_Archive* ar, HSD_Archive* list, void* loader, void* arg);
void HSD_ArchiveResolveReference(HSD_Archive* ar, HSD_Archive* list);
void HSD_Free(void* p);
int strcmp(const char* a, const char* b);
#endif
