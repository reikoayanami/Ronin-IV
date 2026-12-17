/* RKO (27/09/26 00:15) — T5.1: slib (biblioteca de sistema del juego): ficheros, memoria. Nombres de G4NJDA.map. */
#ifndef GAME_SLIB_H
#define GAME_SLIB_H
#include "game/cxx.h"
#include "guest/gmem.h"

EXTERN_C_BEGIN
/* slib_file.c */
void SLIB_OSFree(void* ptr);
void* SLIB_OSAlloc(u32 size);
u32 SLIB_GetFileEntryNum(char* path);
s32 F_GetLength(char* path);
BOOL SLIB_ConvertPathToEntrynum(char* path);
s32 F_IsFile(char* path);
void* fn_8000F2E0(char* path);
void* fn_8000F348(char* path);
void* SLIB_LoadMallocBFile(char* path);
void* SLIB_LoadMallocFile(char* path);
s32 SLIB_Return_0(void* dst, void* src, u32 size); /* copia de un bloque del heap sin implementar: 0 */
u32 SLIB_SomeKindOfRead(char* path, void* buf, s32 offset, s32 size);
u32 F_Load(char* path, void* buf);
u32 SLIB_LoadFile(char* path, void* buf);
s16 F_GetMode(void);
void F_SetMode(s16 mode);
void fn_8000F714(s16 mode); /* init de slib: modo de fichero, FPACK y FDB vacíos */

/* otras TU */
u32 SLIB_UnsupportedFileMode(char* path);
s32 SLIB_UnsupportedFileMode_2(char* path);
u32 SLIB_UnsupportedFileMode_3(char* path, void* buf);
s32 fn_8000E768(char* path);
u32 fn_8000E744(s32 index);
u32 fn_80010470(char* path, void* buf, s32 offset, s32 size); /* slib_ram: lectura parcial desde la FDB */
void fn_8000ED3C(void);           /* otra TU (F_SetMode(1)) */
void fn_8000EAA4(int a, int b);   /* otra TU */
void DoNothing_IterLoadedFPK(int verbose);
void fn_80010338(void);           /* slib_ram: compacta la zona de ARAM de la FDB */
void* AudioMalloc(u32 size);
void* M_Alloc_Full(void* pool, u32 size);
void* F_LoadMalloc(void* pool, u32 size);

extern gs32 lbl_80276FF8;         /* bloques reservados con SLIB_OSAlloc sin liberar */
extern gs16 lbl_80276FFC;         /* modo de acceso a ficheros (0 = DVD, 1 = no soportado) */
extern u8 lbl_80222BA8[];         /* pool de M_Alloc_Full / F_LoadMalloc */
EXTERN_C_END

/* C++ (nombres mangled en el DOL). El mangling codifica los tipos EXACTOS: Pc = char*, Pv = void*, i = int,
 * Ui = unsigned int (s32/u32 son long en el SDK → l/Ul): aquí se usan los tipos C básicos a propósito. */
#ifndef __cplusplus /* port (C): el símbolo del DOL es el mangled (ver game/cxx.h) */
#define FPACK_GetLength FPACK_GetLength__FPc
#define FPACK_IsFile FPACK_IsFile__FPc
#define FPACK_Load FPACK_Load__FPcPv
#define SLIB_FdbGetLength SLIB_FdbGetLength__FPc
#define SLIB_FdbIsFile SLIB_FdbIsFile__FPc
#define SLIB_FdbLoad SLIB_FdbLoad__FPcPv
#define SLIB_FdbAutoCache SLIB_FdbAutoCache__FPcPvUi
#define F_LoadSize F_LoadSize__FPcPvii
#define SLIB_SetPause SLIB_SetPause__FlUl
#define SLIB_MainPause SLIB_MainPause__Fi
#define SLIB_FdbSearch SLIB_FdbSearch__FPc
#define SLIB_FdbSetFile SLIB_FdbSetFile__FPcPvUiUi
#define SLIB_FdbSetAutoCache SLIB_FdbSetAutoCache__FUi
#define SLIB_FdbCacheFile SLIB_FdbCacheFile__FPcUiUlUl
#define SLIB_M_Free SLIB_M_Free__FUlPv
#define SLIB_FtskClear SLIB_FtskClear__Fv
#define SLIB_FtskCacheFile SLIB_FtskCacheFile__FPcUiUi
#define SLIB_FtskNum SLIB_FtskNum__Fv
#define LZS_Encode LZS_Encode__FPUcPUcUiUi
#define FPACK_Search FPACK_Search__FPc
#define FPACK_Close FPACK_Close__Fi
#define _FPACK_Close _FPACK_Close__Fi
#define strmfe strmfe__FPcPcPc
#endif
unsigned int FPACK_GetLength(char* path);
int FPACK_IsFile(char* path);
unsigned int FPACK_Load(char* path, void* buf);
unsigned int SLIB_FdbGetLength(char* path);
int SLIB_FdbIsFile(char* path);
unsigned int SLIB_FdbLoad(char* path, void* buf);
struct FdbEntry* SLIB_FdbAutoCache(char* path, void* buf, unsigned int size);
unsigned int F_LoadSize(char* path, void* buf, int offset, int size);

/* slib_pause.c — pausa temporizada: `count` frames devolviendo `step`, luego vuelve a 0. */
typedef struct DISC_STRUCT SlibPause {
    s16 value;  /* 0x0 lo que devuelve SLIB_MainPause este frame */
    s16 step;   /* 0x2 valor mientras dura la pausa (SLIB_SetPause pone 8) */
    s16 lock;   /* 0x4 < 0: pausa desactivada */
    s16 count;  /* 0x6 frames que quedan */
    u8 unk8[0x10]; /* el objeto mide 0x18 (symbols.txt): si midiera ≤ 8, MWCC lo trataría como dato pequeño (r13) */
} SlibPause;
EXTERN_C_BEGIN
extern SlibPause lbl_80222FB0;
EXTERN_C_END
void SLIB_SetPause(long frames, unsigned long unused);
s16 SLIB_MainPause(int value);

/* slib_ram.c — FDB: caché de ficheros en la ARAM (zona [lbl_8027701C, +lbl_80277018) rellenada en orden; copias por
 * ARQ con espera activa) + entradas en listas doblemente enlazadas en MEM1.
 * Todo vive en RAM de consola: los punteros son DISC_PTR (u32 en el port) y se usan con DP()/DP_SET(). */
struct FdbEntry;
typedef struct DISC_STRUCT FdbLink {
    DISC_PTR(struct FdbEntry) owner; /* 0x0 entrada dueña; 1 en el centinela de fin */
    DISC_PTR(struct FdbLink) prev;   /* 0x4 */
    DISC_PTR(struct FdbLink) next;   /* 0x8 */
} FdbLink;
typedef struct DISC_STRUCT FdbEntry {
    u32 mode;              /* 0x00 (último argumento de SLIB_FdbSetFile) */
    FdbLink link;          /* 0x04 */
    u32 data;              /* 0x10 copia del fichero: desplazamiento en la ARAM (lbl_8027701C + data) */
    u32 size;              /* 0x14 tamaño alineado a 32 */
    u32 unk18;             /* 0x18 */
    char name[16];         /* 0x1C últimos 15 caracteres de la ruta (SLIB_AreSameFile) */
} FdbEntry;
typedef struct DISC_STRUCT FdbFreeNode {
    DISC_PTR(struct FdbFreeNode) next; /* 0x0; la entrada empieza en +4 */
} FdbFreeNode;
typedef struct DISC_STRUCT FdbManager {
    s16 count;                       /* 0x00 entradas en uso */
    s16 max;                         /* 0x02 */
    u32 cur;                         /* 0x04 siguiente hueco: desplazamiento en la zona de ARAM de la FDB */
    u32 autocache;                   /* 0x08 != 0: F_Load guarda lo leído en la FDB (modo) */
    DISC_PTR(FdbFreeNode) free;      /* 0x0C lista de nodos libres */
    FdbLink list;                    /* 0x10 centinela incrustado: owner = 1 (FDB_END), prev = último, next = primero
                                      * (vacía: prev = next = &list). Se busca desde list.next y se añade tras list.prev */
    u32 unk1C;                       /* 0x1C */
} FdbManager;
GMEM_ASSERT_SIZE(FdbManager, 0x20);
#define FDB_END ((DISC_PTR(FdbEntry))1)

EXTERN_C_BEGIN
extern FdbManager lbl_80222A50;    /* la FDB */
extern gu32 lbl_80277010;          /* máximo de `cur` alcanzado */
extern gu32 lbl_80277018;          /* tamaño de la zona de ARAM de la FDB */
extern gu32 lbl_8027701C;          /* base de esa zona en la ARAM */
extern volatile gs32 lbl_80277014; /* 1 mientras hay una copia ARQ en curso */
extern u8 lbl_80222A30[];          /* ARQRequest de la FDB (0x20 B) */
FdbEntry* _SLIB_FdbSetFile(u32 aram, char* path);
int SLIB_AreSameFile(char* name, char* path);
void fn_800108B4(char* dst, char* path);            /* copia el nombre (últimos 15 caracteres) */
s32 fn_8001090C(FdbEntry* e);                       /* borra una entrada; devuelve el dueño del siguiente enlace */
s32 fn_80010970(u32 mask, u32 keep);                /* purga entradas por modo; devuelve cuántas */
void fn_80010A1C(int max);                          /* init de la FDB */
u32 fn_80010AC4(void* dst, u32 aram, u32 size);     /* ARAM → MEM1 */
u32 fn_80010B54(u32 aram, void* src, u32 size);     /* MEM1 → ARAM */
void fn_80010BEC(u32 request);                      /* callback de ARQ */
void fn_80010BF8(u32 base, u32 size);               /* zona de ARAM de la FDB */
u32 SLIB_GetHeapSize(void* pool, void* block);
EXTERN_C_END
FdbEntry* SLIB_FdbSearch(char* path);

/* slib_ftask.c — FTSK: cola de tareas de fichero (cargas en segundo plano). Misma forma de listas que la FDB. */
struct FtskEntry;
typedef struct DISC_STRUCT FtskLink {
    DISC_PTR(struct FtskEntry) owner; /* 0x0; 1 en el centinela */
    DISC_PTR(struct FtskLink) prev;   /* 0x4 */
    DISC_PTR(struct FtskLink) next;   /* 0x8 */
} FtskLink;
#define FTSK_DONE  0x100 /* flags: terminada */
#define FTSK_ERROR 0x200 /* flags: fallida */
typedef struct DISC_STRUCT FtskEntry {
    u32 flags;        /* 0x00 tipo (0x20, 8, 4, 2…) | FTSK_DONE | FTSK_ERROR */
    FtskLink link;    /* 0x04 */
    u32 result;       /* 0x10 */
    u32 state;        /* 0x14 2 = pendiente */
    u32 unk18;        /* 0x18 */
    u32 size;         /* 0x1C */
    u32 unk20;        /* 0x20 */
    u32 param;        /* 0x24 */
    u8 unk28[0x3C];   /* 0x28 */
    char name[0x3C];  /* 0x64 últimos 63 caracteres (strcmp_63_2): 64 B que caben porque el pool da 0xC0 + 4 por nodo */
} FtskEntry;
GMEM_ASSERT_SIZE(FtskEntry, 0xA0);
typedef struct DISC_STRUCT FtskManager {
    s16 count;                    /* 0x0 */
    s16 max;                      /* 0x2 */
    DISC_PTR(FdbFreeNode) free;   /* 0x4 pool de nodos (fn_80012D60) */
    FtskLink list;                /* 0x8 centinela incrustado */
} FtskManager;
GMEM_ASSERT_SIZE(FtskManager, 0x14);
#define FTSK_END ((DISC_PTR(FtskEntry))1)
EXTERN_C_BEGIN
extern FtskManager lbl_80222A84;
FtskEntry* fn_80010C04(char* path);   /* busca la tarea de un fichero (otra TU) */
FtskEntry* FTSK_Set(char* path);      /* crea una tarea (otra TU) */
void* fn_80012D60(int count, u32 size); /* pool de `count` nodos de `size` B (slib_memory; los llamadores pasan (s16)) */
int fn_800115DC(void);                /* otra TU */
s32 fn_80010E34(FtskEntry* t);
void fn_80010E9C(int max);
s32 fn_80010FF8(char* path);
s32 fn_80011090(char* path);
s32 fn_80011128(char* path);
EXTERN_C_END
void SLIB_FtskClear(void);
s32 SLIB_FtskCacheFile(char* path, unsigned int param, unsigned int unused);
s32 SLIB_FtskNum(void);
FdbEntry* SLIB_FdbSetFile(char* path, void* data, unsigned int size, unsigned int mode);
unsigned int SLIB_FdbSetAutoCache(unsigned int mode);
FdbEntry* SLIB_FdbCacheFile(char* path, unsigned int mode, unsigned long unused1, unsigned long unused2);
void SLIB_M_Free(unsigned long pool, void* block);
/* RKO (26/09/26 19:46) — T5.5: slib_pack.c — FPK: paquetes de ficheros comprimidos con LZS (formato de GNTool).
 * En disco: FpkHeader (0x10) + count × FpkEntry (0x20) + datos. Al abrir, `entries` (y en apertura completa `offset`
 * de cada entrada) pasan de desplazamientos a direcciones de consola.
 */
typedef struct DISC_STRUCT FpkEntry {
    char name[0x10];  /* 0x00 nombre (se compara con los últimos 15 caracteres de la ruta) */
    u32 unk10;        /* 0x10 */
    u32 offset;       /* 0x14 desplazamiento en el .fpk; tras FPACK_Open, dirección en RAM; 0 = entrada vacía */
    u32 csize;        /* 0x18 tamaño comprimido (== size: sin comprimir) */
    u32 size;         /* 0x1C tamaño descomprimido */
} FpkEntry;
GMEM_ASSERT_SIZE(FpkEntry, 0x20);
typedef struct DISC_STRUCT FpkHeader {
    u32 unk0;         /* 0x0 */
    int count;        /* 0x4 entradas (int, no s32 = long: MWCC compara distinto) */
    u32 entries;      /* 0x8 en disco, desplazamiento (0x10); al abrir se le suma la base */
    u32 unkC;         /* 0xC tamaño total */
} FpkHeader;
GMEM_ASSERT_SIZE(FpkHeader, 0x10);
#define FPACK_HEAD 0x100 /* flags: solo la cabecera en RAM (FPACK_OpenHead); los datos se leen del disco al cargar */
typedef struct DISC_STRUCT FpkPack {
    u32 flags;                    /* 0x00 modo de carga (0-4, & 0xF: de quién es la memoria) | FPACK_HEAD */
    DISC_PTR(FpkHeader) head;     /* 0x04 NULL = hueco libre */
    char path[0x80];              /* 0x08 ruta del .fpk (últimos 127 caracteres) */
} FpkPack;
GMEM_ASSERT_SIZE(FpkPack, 0x88);
EXTERN_C_BEGIN
extern gs32 lbl_80277000;         /* huecos de paquete (FPACK_Init) */
extern gs32 lbl_80277004;         /* paquetes abiertos (se abren y cierran en pila) */
extern GPTR(FpkPack) lbl_80277008; /* paquete del último FPACK_Search */
extern GPTR(FpkPack) lbl_8027700C; /* FpkPack[lbl_80277000] */
extern const char lbl_80277CF8[5]; /* extensión que fuerza strmfe (".fpk"; .sdata2, 5 B) */
void FPACK_Print(int verbose);
int FPACK_OpenHead(char* path, int mode);
int FPACK_Open(char* path, int mode);
void FPACK_Init(int max);
EXTERN_C_END
unsigned int LZS_Encode(unsigned char* dst, unsigned char* src, unsigned int csize, unsigned int size);
FpkEntry* FPACK_Search(char* path);
int FPACK_Close(int n);
int _FPACK_Close(int i);
void strmfe(char* dst, char* src, char* ext);
/* RKO (26/09/26 20:18) — T5.7: slib_memory.c — heap propio del juego (pool lbl_80222BA8 y otros). Lista circular de
 * bloques con cabecera de 0x20 B (datos en +0x20) y un bloque centinela incrustado en el MHeap (used = 1, size = 0).
 *   F_LoadMalloc: primer ajuste desde el cursor `cur`, parte el bloque si sobran ≥ 0x60 B.
 *   M_Alloc_Full: reserva del FINAL del bloque libre más grande (deja ≥ 0x40 B delante).
 *   SLIB_M_Free:  libera y fusiona con los vecinos libres. */
typedef struct DISC_STRUCT MBlock {
    DISC_PTR(struct MBlock) next; /* 0x0 */
    DISC_PTR(struct MBlock) prev; /* 0x4 */
    u32 size;                     /* 0x8 con la cabecera */
    s32 used;                     /* 0xC */
} MBlock;                         /* la cabecera ocupa M_HDR: 0x10 B más sin usar */
#define M_HDR 0x20
typedef struct DISC_STRUCT MHeap {
    DISC_PTR(MBlock) cur;         /* 0x00 donde empieza a buscar F_LoadMalloc */
    MBlock head;                  /* 0x04 centinela */
    u32 total;                    /* 0x14 tamaño de la zona (M_Init) */
} MHeap;
GMEM_ASSERT_SIZE(MHeap, 0x18);
typedef struct DISC_STRUCT MNodePool {
    DISC_PTR(FdbFreeNode) free;   /* 0x0 lista de nodos libres (FDB, FTSK…); cada nodo: siguiente + datos */
    DISC_PTR(FdbFreeNode) nodes;  /* 0x4 primer nodo (+0x10) */
    s32 count;                    /* 0x8 */
    u32 size;                     /* 0xC tamaño de los datos alineado a 32 (zancada = size + 4) */
} MNodePool;
GMEM_ASSERT_SIZE(MNodePool, 0x10);
EXTERN_C_BEGIN
void fn_80012C28(MNodePool* p, u32 count, u32 size);
void* fn_80012CF8(int count, u32 size);   /* pool de nodos con M_Alloc_Full */
s32 fn_80012DE4(void* pool, void* block, void* dst);
void fn_80012E20(MHeap* h, u32 x, s32 y); /* depuración: dibuja los bloques libres con GX */
int fn_80012FCC(MHeap* h);                /* bloques en uso (el centinela cuenta) */
MBlock* HeapGetLastUnused(MHeap* h);
u32 HeapDoNothing(MHeap* h);              /* hueco libre más grande − 0x40 */
void* fn_80013068(void* pool, void* old, u32 size); /* realloc */
void M_Init(MHeap* h, void* heap, u32 size);
EXTERN_C_END
#endif
