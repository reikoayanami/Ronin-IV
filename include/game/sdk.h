/* RKO (27/09/26 00:12) — T5.1: la parte del SDK de Dolphin y de HSD que usa el código de juego, común al DOL y al port.
 * Firmas del SDK (tp, CC0). En el port las implementa port/src/os (o son stubs UNIMPL de gen_guest). */
#ifndef GAME_SDK_H
#define GAME_SDK_H
#include "game/cxx.h"
#include "guest/gtypes.h"
#include "guest/gmem.h"
/* RKO (26/09/26 21:40) — T5.11: en el port, nombres reservados del DOL → guest_… (tools/gen_guest.py) */
#if !defined(__MWERKS__) && defined(__has_include)
#if __has_include("gnames.h")
#include "gnames.h"
#endif
#endif

EXTERN_C_BEGIN
/* OSAlloc (la memoria que devuelve es RAM de consola; puntero del host en identidad en el port) */
void* OSAllocFromHeap(int heap, u32 size);
void OSFreeToHeap(int heap, void* ptr);
/* RKO (26/09/26 21:16) — T5.11 (HSD initialize) */
int OSCreateHeap(void* start, void* end);
void OSDestroyHeap(int heap);
int OSSetCurrentHeap(int heap);
u32 OSGetPhysicalMemSize(void);
void VIWaitForRetrace(void);
void OSReport(const char* fmt, ...);

/* DVD: DVDFileInfo vive en la pila del que llama; el juego solo lee `length` (+0x34 en la consola). */
typedef struct DVDFileInfo {
    u8 cb[0x30]; /* DVDCommandBlock */
    u32 startAddr;
    u32 length;
    u32 callback; /* RKO (26/09/26 21:37) — T5.13: u32 (no void*) para que mida 0x3C también en el port: la cola FTSK
                   * la guarda dentro de su entrada, justo antes del nombre */
} DVDFileInfo;
s32 DVDConvertPathToEntrynum(char* path);
BOOL DVDFastOpen(s32 entrynum, DVDFileInfo* fi);
BOOL DVDOpen(char* path, DVDFileInfo* fi);
BOOL DVDClose(DVDFileInfo* fi);
s32 DVDReadPrio(DVDFileInfo* fi, void* addr, s32 length, s32 offset, s32 prio);
BOOL DVDReadAsyncPrio(DVDFileInfo* fi, void* addr, s32 length, s32 offset, void* cb, s32 prio);
s32 DVDGetCommandBlockStatus(DVDFileInfo* fi);
s32 DVDGetDriveStatus(void);

/* MSL (en el port: la libc del host) */
GSIZE strlen(const char* s);
int strcmp(const char* a, const char* b);
char* strcpy(char* dst, const char* src);
/* RKO (26/09/26 19:46) — T5.5 (slib_pack) */
char* strcat(char* dst, const char* src);
char* strchr(const char* s, int c);
void* memcpy(void* dst, const void* src, GSIZE n);
/* RKO (26/09/26 20:18) — T5.7 (slib_memory) */
void* memset(void* dst, int c, GSIZE n);

/* Caché y ARAM */
#define OSRoundUp32B(x) (((u32)(x) + 32 - 1) & ~(32 - 1)) /* dolphin/os.h */
void DCFlushRange(void* addr, u32 len);
void DCInvalidateRange(void* addr, u32 len);
typedef void (*ARQCallback)(u32 request);
void ARQPostRequest(void* request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                    ARQCallback callback);
#define ARQ_TYPE_MRAM_TO_ARAM 0
#define ARQ_TYPE_ARAM_TO_MRAM 1

/* RKO (26/09/26 20:18) — T5.7: GX (valores de los enums de tp) y la FIFO de escritura. En el DOL, los inline del SDK
 * escriben en 0xCC008000; en el port son funciones (port/src/os/gx.c: sin efecto hasta el render de F7). */
/* RKO (23/10/26 20:52) — T7.7: GXPosition2f32/GXColor4u8 ya escriben en la FIFO del port (include/guest/gxfifo.h); el resto de
 * gx.c, en T7.8-T7.9.
 * RKO (23/10/26 22:32) — T7.8: gx.c está partido en port/src/os/gx/ y la mitad ya escribe su FIFO; TEV, texturas y luces, en T7.9.
 * RKO (24/10/26 18:45) — T7.9 (R): hecho: desde T7.9 todo port/src/os/gx escribe su FIFO. */
typedef f32 Mtx[3][4];
void GXBegin(int type, int vtxfmt, u16 nverts);
void GXSetCurrentMtx(u32 id);
void GXLoadPosMtxImm(Mtx mtx, u32 id);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac);
void GXSetVtxDesc(int attr, int type);
#define GX_LINES 0xA8
#define GX_VTXFMT0 0
#define GX_VA_POS 9
#define GX_VA_CLR0 11
#define GX_DIRECT 1
#define GX_POS_XY 0
#define GX_F32 4
#define GX_CLR_RGBA 1
#define GX_RGBA8 5
#if defined(__MWERKS__)
typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    s8 s8;
    s16 s16;
    s32 s32;
    f32 f32;
} PPCWGPipe;
volatile PPCWGPipe GXWGFifo : 0xCC008000;
static inline void GXPosition2f32(const f32 x, const f32 y) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
}
static inline void GXColor4u8(const u8 r, const u8 g, const u8 b, const u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}
#else
void GXPosition2f32(f32 x, f32 y);
void GXColor4u8(u8 r, u8 g, u8 b, u8 a);
#endif

/* RKO (26/09/26 20:49) — T5.9 (m_sys): arranque del SO, arena y reset */
void OSInit(void);
void VIInit(void);
void DVDInit(void);
void* OSGetArenaLo(void);
void* OSGetArenaHi(void);
void OSSetArenaLo(void* lo);
void OSSetArenaHi(void* hi);
void* OSInitAlloc(void* arenaStart, void* arenaEnd, int maxHeaps);
void* OSAllocFromArenaLo(u32 size, u32 align);
long OSCheckHeap(int heap);
u32 OSGetResetCode(void);
BOOL DVDCheckDisk(void);
void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);
void* GXInit(void* base, u32 size); /* → GXFifoObj* */
void GXFlush(void);
extern u8 GXNtsc480IntDf[0x3C]; /* GXRenderModeObj */
void srand(unsigned int seed);   /* MSL (en el port: la del juego, port/src/os/msl.c) */

/* RKO (26/09/26 21:49) — T5.14: rutinas del runtime para guardar/restaurar registros (las usa el asm de respaldo) */
#if defined(__MWERKS__)
void _savegpr_14(void);
void _restgpr_14(void);
void _savegpr_15(void);
void _restgpr_15(void);
void _savegpr_16(void);
void _restgpr_16(void);
void _savegpr_17(void);
void _restgpr_17(void);
void _savegpr_18(void);
void _restgpr_18(void);
void _savegpr_19(void);
void _restgpr_19(void);
void _savegpr_20(void);
void _restgpr_20(void);
void _savegpr_21(void);
void _restgpr_21(void);
void _savegpr_22(void);
void _restgpr_22(void);
void _savegpr_23(void);
void _restgpr_23(void);
void _savegpr_24(void);
void _restgpr_24(void);
void _savegpr_25(void);
void _restgpr_25(void);
void _savegpr_26(void);
void _restgpr_26(void);
void _savegpr_27(void);
void _restgpr_27(void);
void _savegpr_28(void);
void _restgpr_28(void);
void _savegpr_29(void);
void _restgpr_29(void);
void _savegpr_30(void);
void _restgpr_30(void);
void _savegpr_31(void);
void _restgpr_31(void);
#endif

/* RKO (26/09/26 21:49) — T5.14: PAD del SDK (layout de consola: el juego lo guarda en su cola) */
typedef struct DISC_STRUCT PADStatus {
    u16 button;
    s8 stickX, stickY, substickX, substickY;
    u8 triggerL, triggerR, analogA, analogB;
    s8 err;             /* 0 bien, -1 sin mando, -2 transferencia, -3 ocupado */
    u8 pad;
} PADStatus;
GMEM_ASSERT_SIZE(PADStatus, 0xC);
u32 PADRead(PADStatus* status);  /* 4 canales; devuelve la máscara de canales con respuesta de motor */
BOOL PADReset(u32 mask);
BOOL OSGetResetSwitchState(void);

/* HSD (sysdolphin) */
void HSD_ClearVtxDesc(void);
void* HSD_CObjGetCurrent(void);
void HSD_CObjGetViewingMtx(void* cobj, Mtx mtx);
void HSD_SetupRenderMode(u32 mode);
void HSD_StateSetLineWidth(u8 width, int unit);
void HSD_StateSetPointSize(u8 size, int unit);
void* HSD_GetCurrentRenderPass(void);
int HSD_SetInitParameter(int param, ...);
struct GXRenderModeObj;
gu32* HSD_AllocateXFB(int n, struct GXRenderModeObj* rmode); /* XFB[3]: direcciones de consola (big-endian) */
void* HSD_AllocateFIFO(u32 size);
void HSD_GXSetFifoObj(void* fifo);
void HSD_InitComponent(void);
void HSD_SetZSortMode(int a, int b);
struct HSD_ObjAllocData;
u32 HSD_ObjAllocAddFree(struct HSD_ObjAllocData* data, u32 n);
struct HSD_ObjAllocData* HSD_AObjGetAllocData(void);
struct HSD_ObjAllocData* HSD_FObjGetAllocData(void);
struct HSD_ObjAllocData* HSD_IDGetAllocData(void);
struct HSD_ObjAllocData* HSD_SListGetAllocData(void);
struct HSD_ObjAllocData* HSD_VecGetAllocData(void);
struct HSD_ObjAllocData* HSD_MtxGetAllocData(void);
struct HSD_ObjAllocData* HSD_RObjGetAllocData(void);
struct HSD_ObjAllocData* HSD_RvalueObjGetAllocData(void);
struct HSD_ObjAllocData* HSD_ShadowGetAllocData(void);
void HSD_PadReset(void);
void* HSD_VISetUserPreRetraceCallback(void* cb);
void* HSD_VISetUserPostRetraceCallback(void* cb);
void HSD_VISetBlack(int black);
void HSD_Do_Nothing(void);
void hsdDumpClassStat(int a, int b, int c);
void HSD_ObjGetHeap(u32* size, u32* top);
void HSD_ObjDumpStat(void);
int HSD_GetHeap(void);
EXTERN_C_END
#endif
