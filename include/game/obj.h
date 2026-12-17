/* RKO (26/09/26 22:11) — T5.17: caché de objetos (game/obj.c: LoadObj/DeleteObj…; init en SEQ_InitWork00). */
#ifndef GAME_OBJ_H
#define GAME_OBJ_H
#include "game/cxx.h"
#include "game/slib.h"

#define OBJ_DAT 0x01
#define OBJ_MOT 0x02
#define OBJ_PTL 0x04
#define OBJ_TXG 0x08
#define OBJ_SEQ 0x10
#define OBJ_TYPES 0x1F
#define OBJ_FULL 0x800  /* reservar con M_Alloc_Full / SLIB_LoadMallocBFile */
#define OBJ_NOCACHE 0x2000

struct ObjEntry;
typedef struct DISC_STRUCT ObjLink {
    DISC_PTR(struct ObjEntry) owner; /* 1 en el centinela */
    DISC_PTR(struct ObjLink) prev;
    DISC_PTR(struct ObjLink) next;
} ObjLink;
typedef struct DISC_STRUCT ObjEntry {
    u32 flags;                 /* 0x00 tipos cargados */
    u32 unk4;                  /* 0x04 */
    ObjLink link;              /* 0x08 */
    char name[16];             /* 0x14 */
    DISC_PTR(void) archive;    /* 0x24 HSD_Archive */
    DISC_PTR(void) scene;      /* 0x28 "scene_data" del archivo */
    DISC_PTR(void) jcv;        /* 0x2C tabla .jcv (reubicada) */
    DISC_PTR(void) mot;        /* 0x30 */
    DISC_PTR(void) ptl;        /* 0x34 {ptl, txg, ref, txf} */
    DISC_PTR(void) txg;        /* 0x38 */
    DISC_PTR(void) seq;        /* 0x3C */
} ObjEntry;
GMEM_ASSERT_SIZE(ObjEntry, 0x40);
typedef struct DISC_STRUCT ObjManager {
    u32 flags;                 /* 0x00 tipos que se añaden a toda carga */
    s16 count;                 /* 0x04 */
    s16 max;                   /* 0x06 */
    DISC_PTR(FdbFreeNode) free; /* 0x08 */
    ObjLink list;              /* 0x0C centinela */
} ObjManager;
GMEM_ASSERT_SIZE(ObjManager, 0x18);
#define OBJ_END ((DISC_PTR(ObjEntry))1)

EXTERN_C_BEGIN
extern ObjManager lbl_80229008;
ObjEntry* LoadObj(char* path, u32 types);
ObjEntry* DeleteObj(ObjEntry* e);
int DeleteAllObj(u32 with, u32 without);
EXTERN_C_END
#endif
