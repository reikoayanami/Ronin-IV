/* RKO (15/11/26 14:15) — T8.4 (A): el CARD del SDK de la GameCube en C del port (ADR 007, decisiones 12-15; docs/f8/tarjeta.md).
 * Tipos, constantes y API desde zeldaret/tp include/dolphin/card.h y libs/dolphin/src/card/__card.h (CC0), con las convenciones del port:
 * las estructuras viven en RAM de consola (DISC_STRUCT, big-endian) y los punteros guardados en ellas son direcciones de consola
 * (gmem_u32; las callbacks, GFNU/GFNCALL). Las funciones reciben y devuelven punteros del host a RAM de consola (DP/GADDR), como el resto
 * del SO del port (aram.c, ai.c).
 *
 * Reparto (build/t84/REGLAS.md):
 *  - A (port/src/os/card/card_*.c, un fichero por TU del DOL): las 88 funciones de CARD de 0x801797EC-0x80180170 salvo las que siguen.
 *  - B (port/src/os/card_dispositivo.c y la SRAM/fuente): el dispositivo virtual de sectores. Sustituye las 7 bajas de CARD
 *    (__CARDStart, __CARDReadSegment, __CARDWritePage, __CARDEraseSector, __CARDReadStatus, __CARDClearStatus, __CARDUnlock) y el EXI
 *    que el CARD necesita, más OSGetFontEncode y __OSLockSram/__OSLockSramEx/__OSUnlockSram/__OSUnlockSramEx. Las 5 locales del
 *    desbloqueo (bitrev, ReadArrayUnlock, DummyLen, InitCallback, DoneCallback) solo las llama __CARDUnlock: con el desbloqueo virtual
 *    quedan sin C (código muerto; usan el DSP).
 *
 * Contrato del dispositivo (lo que espera el C de A de las funciones de B; es lo que hace el hardware con el SDK de tp):
 *  - __CARDStart(chan, txCb, exiCb): como tp (guarda las callbacks no nulas en txCallback/exiCallback, unlockCallback = UnlockedCallback,
 *    EXILock, EXISelect, arma la alarma de vencimiento con TimeoutHandler según cmd[0]); BUSY si el EXI está ocupado, NOCARD sin tarjeta.
 *  - __CARDReadSegment(chan, cb): lee los 512 B de card->addr en card->buffer; al acabar (alarma, contexto de interrupción) se llama a
 *    __CARDTxHandler(chan, NULL), que deselecciona, desbloquea y llama a txCallback (= cb) con READY o NOCARD.
 *  - __CARDWritePage(chan, cb): programa card->pageSize B de card->buffer en card->addr; __CARDEraseSector(chan, addr, cb): borra (0xFF)
 *    el sector. Al acabar, la interrupción EXI del canal: la callback que el CARD registró con EXISetExiCallback (__CARDExiHandler desde
 *    DoMount), que cancela la alarma de vencimiento, lee y borra el estado (__CARDReadStatus/__CARDClearStatus) y llama a exiCallback.
 *  - __CARDReadStatus: bit 0x40 = desbloqueada (DoMount no llama a __CARDUnlock si ya lo está); 0x18 = error de programa/borrado (IOERROR).
 *  - __CARDUnlock(chan, flashID): lo llama DoMount con el EXI bloqueado; rellena los 12 B del flashID ANTES de volver (DoMount los copia
 *    a la SRAM en cuanto vuelve) y vuelve READY (o < 0). Al acabar (alarma), como DoneCallback de tp: con éxito, __CARDMountCallback(chan,
 *    CARD_RESULT_READY) con el EXI aún bloqueado (DoMount lo desbloquea en el paso 1) y el estado ya con 0x40; si falla,
 *    EXIUnlock y __CARDMountCallback(chan, NOCARD o IOERROR).
 *  - EXIGetID(chan, 0, &id): id de la tarjeta (EXI_MEMORY_CARD_*: 0x80 = 2043 bloques); 0 sin tarjeta.
 *  - EXISelect/EXIImm/EXIImmEx/EXISync/EXIDeselect: el protocolo de órdenes de __CARDReadVendorID (0x85: 2 B del fabricante) y
 *    __CARDEnableInterrupt (0x81 01/00), y lo que use Retry (solo con estado IOERROR: EXIImmEx + EXIDma con __CARDTxHandler).
 *  - EXIAttach(chan, extCb) / EXIDetach / EXIGetState (bit 0x08 = otro aparato en el puerto: WRONGDEVICE) / EXIProbe / EXILock(chan, 0,
 *    unlockedCb) (FALSE = ocupado: se llamará a unlockedCb al quedar libre) / EXIUnlock / EXISetExiCallback (devuelve la anterior).
 *
 * Estado: el del SDK, donde lo tiene el DOL (__CARDBlock 0x80245540, 2 × 0x110; __CARDDiskNone 0x80245760; __CARDEncode 0x80277728;
 * __CARDFastMode 0x8027772A; __CARDVendorID/__CARDPermMask 0x80276B10/12; el área de trabajo, la que pasa el juego a CARDMountAsync).
 * Sin SCON4_TARJETA (lo de hoy) nadie llama a nada de esto: fn_80089244 sigue en stub. */
#ifndef PORT_OS_CARD_H
#define PORT_OS_CARD_H
#include "guest/gtypes.h"
#include "guest/gmem.h"
#include "os/gos.h"
/* los nombres reservados del DOL (__CARD*, __OSLockSram…) → guest___… (gnames.h, generado en la build; como game/sdk.h) */
#if defined(__has_include)
#if __has_include("gnames.h")
#include "gnames.h"
#endif
#endif

#define CARD_FILENAME_MAX 32
#define CARD_MAX_FILE 127
#define CARD_ICON_MAX 8

typedef void (*CARDCallback)(s32 chan, s32 result);
typedef void (*EXICallback)(s32 chan, void* context); /* context: OSContext* (el port no lo usa) */

/* DVDDiskID del SDK (0x80000000 tras el arranque) */
typedef struct DISC_STRUCT CARDDiskID {
    char gameName[4];  /* 0x00 */
    char company[2];   /* 0x04 */
    u8 diskNumber;     /* 0x06 */
    u8 gameVersion;    /* 0x07 */
    u8 streaming;      /* 0x08 */
    u8 streamingBufSize; /* 0x09 */
    u8 padding[22];    /* 0x0A */
} CARDDiskID;
GMEM_ASSERT_SIZE(CARDDiskID, 0x20);

typedef struct DISC_STRUCT CARDFileInfo {
    s32 chan;   /* 0x00 */
    s32 fileNo; /* 0x04 */
    s32 offset; /* 0x08 */
    s32 length; /* 0x0C */
    u16 iBlock; /* 0x10 */
    u8 pad[2];
} CARDFileInfo;
GMEM_ASSERT_SIZE(CARDFileInfo, 0x14);

typedef struct DISC_STRUCT CARDDir {
    u8 gameName[4];                  /* 0x00 */
    u8 company[2];                   /* 0x04 */
    u8 _padding0;                    /* 0x06 */
    u8 bannerFormat;                 /* 0x07 */
    u8 fileName[CARD_FILENAME_MAX];  /* 0x08 */
    u32 time;                        /* 0x28 segundos desde el 01/01/2000 */
    u32 iconAddr;                    /* 0x2C 0xFFFFFFFF si no hay */
    u16 iconFormat;                  /* 0x30 */
    u16 iconSpeed;                   /* 0x32 */
    u8 permission;                   /* 0x34 */
    u8 copyTimes;                    /* 0x35 */
    u16 startBlock;                  /* 0x36 */
    u16 length;                      /* 0x38 */
    u8 _padding1[2];                 /* 0x3A */
    u32 commentAddr;                 /* 0x3C */
} CARDDir;
GMEM_ASSERT_SIZE(CARDDir, 0x40);

typedef struct DISC_STRUCT CARDDirCheck {
    u8 padding0[56];  /* 0x00 */
    u16 padding1;     /* 0x38 */
    s16 checkCode;    /* 0x3A */
    u16 checkSum;     /* 0x3C */
    u16 checkSumInv;  /* 0x3E */
} CARDDirCheck;
GMEM_ASSERT_SIZE(CARDDirCheck, 0x40);

typedef struct DISC_STRUCT CARDID {
    u8 serial[32];    /* 0x000 */
    u16 deviceID;     /* 0x020 */
    u16 size;         /* 0x022 */
    u16 encode;       /* 0x024 */
    u8 padding[470];  /* 0x026 */
    u16 checkSum;     /* 0x1FC */
    u16 checkSumInv;  /* 0x1FE */
} CARDID;
GMEM_ASSERT_SIZE(CARDID, 0x200);

typedef struct DISC_STRUCT CARDStat {
    char fileName[CARD_FILENAME_MAX]; /* 0x00 */
    u32 length;                       /* 0x20 */
    u32 time;                         /* 0x24 */
    u8 gameName[4];                   /* 0x28 */
    u8 company[2];                    /* 0x2C */
    u8 bannerFormat;                  /* 0x2E */
    u8 _pad0;
    u32 iconAddr;                     /* 0x30 */
    u16 iconFormat;                   /* 0x34 */
    u16 iconSpeed;                    /* 0x36 */
    u32 commentAddr;                  /* 0x38 */
    u32 offsetBanner;                 /* 0x3C */
    u32 offsetBannerTlut;             /* 0x40 */
    u32 offsetIcon[CARD_ICON_MAX];    /* 0x44 */
    u32 offsetIconTlut;               /* 0x64 */
    u32 offsetData;                   /* 0x68 */
} CARDStat;
GMEM_ASSERT_SIZE(CARDStat, 0x6C);

/* el bloque de control por canal (__CARDBlock[2] en 0x80245540) */
typedef struct DISC_STRUCT CARDControl {
    s32 attached;            /* 0x000 */
    s32 result;              /* 0x004 */
    u16 size;                /* 0x008 megabits (0x80 = 2043 bloques) */
    u16 pageSize;            /* 0x00A */
    s32 sectorSize;          /* 0x00C */
    u16 cBlock;              /* 0x010 */
    u16 vendorID;            /* 0x012 */
    s32 latency;             /* 0x014 */
    u8 id[12];               /* 0x018 flashID del desbloqueo */
    s32 mountStep;           /* 0x024 */
    s32 formatStep;          /* 0x028 */
    u32 scramble;            /* 0x02C */
    u8 task[0x50];           /* 0x030 DSPTaskInfo del desbloqueo (el port no la usa) */
    gmem_u32 workArea;       /* 0x080 */
    gmem_u32 currentDir;     /* 0x084 CARDDir* */
    gmem_u32 currentFat;     /* 0x088 u16* */
    OSThreadQueue threadQueue; /* 0x08C */
    u8 cmd[9];               /* 0x094 */
    u8 _pad0[3];
    s32 cmdlen;              /* 0x0A0 */
    u32 mode;                /* 0x0A4 */
    s32 retry;               /* 0x0A8 */
    s32 repeat;              /* 0x0AC */
    u32 addr;                /* 0x0B0 */
    gmem_u32 buffer;         /* 0x0B4 */
    s32 xferred;             /* 0x0B8 */
    u16 freeNo;              /* 0x0BC */
    u16 startBlock;          /* 0x0BE */
    gmem_u32 fileInfo;       /* 0x0C0 CARDFileInfo* */
    gmem_u32 extCallback;    /* 0x0C4 CARDCallback (GFNU) */
    gmem_u32 txCallback;     /* 0x0C8 */
    gmem_u32 exiCallback;    /* 0x0CC */
    gmem_u32 apiCallback;    /* 0x0D0 */
    gmem_u32 xferCallback;   /* 0x0D4 */
    gmem_u32 eraseCallback;  /* 0x0D8 */
    gmem_u32 unlockCallback; /* 0x0DC */
    OSAlarm alarm;           /* 0x0E0 */
    u32 cid;                 /* 0x108 id del EXI */
    gmem_u32 diskID;         /* 0x10C CARDDiskID* */
} CARDControl;
GMEM_ASSERT_SIZE(CARDControl, 0x110);

/* SRAM (OSRtc.h del SDK). La guarda B (__OSLockSram*: punteros del host a RAM de consola). */
typedef struct DISC_STRUCT OSSram {
    u16 checkSum;      /* 0x00 */
    u16 checkSumInv;   /* 0x02 */
    u32 ead0;          /* 0x04 */
    u32 ead1;          /* 0x08 */
    u32 counterBias;   /* 0x0C */
    s8 displayOffsetH; /* 0x10 */
    u8 ntd;            /* 0x11 */
    u8 language;       /* 0x12 */
    u8 flags;          /* 0x13 */
} OSSram;
GMEM_ASSERT_SIZE(OSSram, 0x14);

typedef struct DISC_STRUCT OSSramEx {
    u8 flashID[2][12];        /* 0x00 */
    u32 wirelessKeyboardID;   /* 0x18 */
    u16 wirelessPadID[4];     /* 0x1C */
    u8 dvdErrorCode;          /* 0x24 */
    u8 _padding0;             /* 0x25 */
    u8 flashIDCheckSum[2];    /* 0x26 */
    u16 gbs;                  /* 0x28 */
    u8 _padding1[2];          /* 0x2A */
} OSSramEx;
GMEM_ASSERT_SIZE(OSSramEx, 0x2C);

#define CARD_ATTR_PUBLIC  0x04u
#define CARD_ATTR_NO_COPY 0x08u
#define CARD_ATTR_NO_MOVE 0x10u
#define CARD_ATTR_GLOBAL  0x20u
#define CARD_ATTR_COMPANY 0x40u

#define CARD_FAT_AVAIL 0x0000u
#define CARD_FAT_CHECKSUM 0x0000u
#define CARD_FAT_CHECKSUMINV 0x0001u
#define CARD_FAT_CHECKCODE 0x0002u
#define CARD_FAT_FREEBLOCKS 0x0003u
#define CARD_FAT_LASTSLOT 0x0004u

#define CARD_WORKAREA_SIZE (5 * 8 * 1024)
#define CARD_SEG_SIZE 0x200u
#define CARD_PAGE_SIZE 0x80u
#define CARD_MAX_SIZE 0x01000000u
#define CARD_NUM_SYSTEM_BLOCK 5
#define CARD_SYSTEM_BLOCK_SIZE (8 * 1024u)
#define CARD_MAX_MOUNT_STEP (CARD_NUM_SYSTEM_BLOCK + 2)

#define CARD_STAT_SPEED_END 0
#define CARD_STAT_SPEED_FAST 1
#define CARD_STAT_SPEED_MIDDLE 2
#define CARD_STAT_SPEED_SLOW 3
#define CARD_STAT_SPEED_MASK 3

#define CARD_RESULT_UNLOCKED       1
#define CARD_RESULT_READY          0
#define CARD_RESULT_BUSY          -1
#define CARD_RESULT_WRONGDEVICE   -2
#define CARD_RESULT_NOCARD        -3
#define CARD_RESULT_NOFILE        -4
#define CARD_RESULT_IOERROR       -5
#define CARD_RESULT_BROKEN        -6
#define CARD_RESULT_EXIST         -7
#define CARD_RESULT_NOENT         -8
#define CARD_RESULT_INSSPACE      -9
#define CARD_RESULT_NOPERM       -10
#define CARD_RESULT_LIMIT        -11
#define CARD_RESULT_NAMETOOLONG  -12
#define CARD_RESULT_ENCODING     -13
#define CARD_RESULT_CANCELED     -14
#define CARD_RESULT_FATAL_ERROR -128

#define CARD_READ_SIZE 512
#define CARD_COMMENT_SIZE 64
#define CARD_ICON_WIDTH 32
#define CARD_ICON_HEIGHT 32
#define CARD_BANNER_WIDTH 96
#define CARD_BANNER_HEIGHT 32
#define CARD_STAT_ICON_NONE 0
#define CARD_STAT_ICON_C8 1
#define CARD_STAT_ICON_RGB5A3 2
#define CARD_STAT_ICON_MASK 3
#define CARD_STAT_BANNER_NONE 0
#define CARD_STAT_BANNER_C8 1
#define CARD_STAT_BANNER_RGB5A3 2
#define CARD_STAT_BANNER_MASK 3
#define CARD_ENCODE_ANSI 0
#define CARD_ENCODE_SJIS 1

/* EXI (tp exi.h) */
#define EXI_READ  0
#define EXI_WRITE 1
#define EXI_FREQ_16M 4
#define EXI_MEMORY_CARD_59   0x00000004u
#define EXI_MEMORY_CARD_251  0x00000010u
#define EXI_MEMORY_CARD_2043 0x00000080u

/* estado del SDK en sus direcciones del DOL */
#define CARD_BLOCK_ADDR     0x80245540u /* __CARDBlock[2] */
#define CARD_DISKNONE_ADDR  0x80245760u /* __CARDDiskNone (DVDDiskID, .bss) */
#define CARD_ENCODE_ADDR    0x80277728u /* __CARDEncode (u16, .sbss) */
#define CARD_FASTMODE_ADDR  0x8027772Au /* __CARDFastMode (u16, .sbss) */
#define CARD_VERSION_ADDR   0x80276B00u /* __CARDVersion (char*, .sdata) */
#define CARD_RESETINFO_ADDR 0x80216EC8u /* ResetFunctionInfo (OSResetFunctionInfo de OnReset = fn_8017AD68, .data) */
#define CARD_VENDORID_ADDR  0x80276B10u /* __CARDVendorID (u16 = 0xFFFF) */
#define CARD_PERMMASK_ADDR  0x80276B12u /* __CARDPermMask (u8 = 0x1C) */
#define CARD_OS_FLAGS_ADDR  0x800030E3u /* __gUnknown800030E3: bit 0x80 = CARD deshabilitado (__CARDDisable) */

static inline CARDControl* card_block(s32 chan) { return DP(CARDControl, CARD_BLOCK_ADDR + (u32)chan * 0x110u); }
static inline CARDDiskID* card_disknone(void) { return DP(CARDDiskID, CARD_DISKNONE_ADDR); }

void TimeoutHandler(OSAlarm* alarm, void* context);
/* SetupTimeoutAlarm del SDK (en el DOL, en línea en __CARDStart y Retry): cancela y, según la orden en curso (cmd[0]), arma la alarma
 * de vencimiento con el reloj de bus de los globales del SO (0x800000F8): 0xF2 (programar página) 100 ms; 0xF1 (borrar sector) y
 * 0xF4 con páginas de 128 B, 2 s × (sectorSize / 8 KiB); 0xF4 con páginas de 512 B, 2 s × (cBlock / 64); las demás, ninguna. */
static inline void card_alarma_vencimiento(CARDControl* card) {
    u32 tps = DP(gu32, 0x800000F8u)->v >> 2;

    OSCancelAlarm(&card->alarm);
    switch (card->cmd[0]) {
    case 0xF2:
        OSSetAlarm(&card->alarm, (OSTime)((tps / 1000u) * 100u), TimeoutHandler);
        break;
    case 0xF3:
        break;
    case 0xF4:
        if (card->pageSize > 0x80) {
            OSSetAlarm(&card->alarm, (OSTime)tps * 2 * (OSTime)((s32)card->cBlock / 0x40), TimeoutHandler);
            break;
        }
        /* fall through */
    case 0xF1:
        OSSetAlarm(&card->alarm, (OSTime)tps * 2 * (OSTime)(card->sectorSize / 0x2000), TimeoutHandler);
        break;
    }
}

/* ------------------------------------------------------------------------------------------------ API pública (DOL) ---- */
void CARDInit(void);
s32 CARDGetResultCode(s32 chan);
s32 CARDFreeBlocks(s32 chan, s32* byteNotUsed, s32* filesNotUsed);
s32 CARDGetWorkArea(s32 chan, u16* encode);   /* nombre del DOL; es CARDGetEncoding del SDK */
s32 CARDGetSize(s32 chan, u16* size);         /* nombre del DOL; es CARDGetMemSize del SDK */
s32 CARDGetSectorSize(s32 chan, u32* size);
BOOL fn_8017AD68(BOOL final);                 /* OnReset del SDK (ResetFunctionInfo) */
BOOL CARDGetFastMode(void);
s32 CARDCheckExAsync(s32 chan, s32* xferBytes, CARDCallback callback);
s32 CARDCheckAsync(s32 chan, CARDCallback callback);
s32 CARDCreateAsync(s32 chan, const char* fileName, u32 size, CARDFileInfo* fileInfo, CARDCallback callback);
s32 CARDDeleteAsync(s32 chan, const char* fileName, CARDCallback callback);
s32 CARDFormatAsync(s32 chan, CARDCallback callback);
BOOL CARDProbe(s32 chan);
s32 CARDMountAsync(s32 chan, void* workArea, CARDCallback detachCallback, CARDCallback attachCallback);
s32 CARDUnmount(s32 chan);
s32 CARDGetSerialNo(s32 chan, u64* serialNo);
s32 CARDOpen(s32 chan, const char* fileName, CARDFileInfo* fileInfo);
s32 CARDClose(CARDFileInfo* fileInfo);
s32 CARDGetXferredBytes(s32 chan);
s32 CARDReadAsync(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset, CARDCallback callback);
s32 CARDWriteAsync(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset, CARDCallback callback);
s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat* stat);
s32 CARDSetStatusAsync(s32 chan, s32 fileNo, CARDStat* stat, CARDCallback callback);

/* ------------------------------------------------------------------------------------- internas del SDK (de A) ---- */
void __CARDDefaultApiCallback(s32 chan, s32 result);
void __CARDExtHandler(s32 chan, void* context);
void __CARDExiHandler(s32 chan, void* context);
void __CARDTxHandler(s32 chan, void* context);
void __CARDUnlockedHandler(s32 chan, void* context);
s32 __CARDEnableInterrupt(s32 chan, BOOL enable);
s32 __CARDReadVendorID(s32 chan, u16* id);
void TimeoutHandler(OSAlarm* alarm, void* context);    /* local del DOL 0x80179E58 (nombre sin sufijo en symbols.txt) */
s32 Retry(s32 chan);                                   /* local del DOL 0x80179EFC */
void UnlockedCallback(s32 chan, s32 result);           /* local del DOL 0x8017A19C */
u16 __CARDGetFontEncode(void);
void __CARDSetDiskID(const CARDDiskID* id);
s32 __CARDGetControlBlock(s32 chan, CARDControl** pcard);
s32 __CARDPutControlBlock(CARDControl* card, s32 result);
void* __CARDGetFatBlock(CARDControl* card);
s32 __CARDAllocBlock(s32 chan, u32 cBlock, CARDCallback callback);
s32 __CARDFreeBlock(s32 chan, u16 nBlock, CARDCallback callback);
s32 __CARDUpdateFatBlock(s32 chan, u16* fat, CARDCallback callback);
CARDDir* __CARDGetDirBlock(CARDControl* card);
s32 __CARDUpdateDir(s32 chan, CARDCallback callback);
void __CARDCheckSum(void* ptr, int length, u16* checksum, u16* checksumInv);
s32 __CARDVerify(CARDControl* card);
void __CARDMountCallback(s32 chan, s32 result);
s32 __CARDFormatRegionAsync(s32 chan, u16 encode, CARDCallback callback);
BOOL __CARDCompareFileName(CARDDir* ent, const char* fileName);
s32 __CARDAccess(CARDControl* card, CARDDir* ent);
s32 __CARDIsWritable(CARDControl* card, CARDDir* ent);
s32 __CARDIsReadable(CARDControl* card, CARDDir* ent);
s32 __CARDGetFileNo(CARDControl* card, const char* fileName, s32* pfileNo);
BOOL __CARDIsOpened(CARDControl* card, s32 fileNo);
s32 __CARDRead(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback);
s32 __CARDWrite(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback);
s32 __CARDSeek(CARDFileInfo* fileInfo, s32 length, s32 offset, CARDControl** pcard);

/* ----------------------------------------------------------------------- funciones bajas que implementa B ---- */
s32 __CARDStart(s32 chan, CARDCallback txCallback, CARDCallback exiCallback);
s32 __CARDReadSegment(s32 chan, CARDCallback callback);
s32 __CARDWritePage(s32 chan, CARDCallback callback);
s32 __CARDEraseSector(s32 chan, u32 addr, CARDCallback callback);
s32 __CARDReadStatus(s32 chan, u8* status);
s32 __CARDClearStatus(s32 chan);
s32 __CARDUnlock(s32 chan, u8 flashID[12]);

BOOL EXIProbe(s32 chan);
s32 EXIGetID(s32 chan, u32 dev, u32* id);
BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedCallback);
BOOL EXIUnlock(s32 chan);
BOOL EXIAttach(s32 chan, EXICallback extCallback);
BOOL EXIDetach(s32 chan);
u32 EXIGetState(s32 chan);
EXICallback EXISetExiCallback(s32 chan, EXICallback exiCallback);
BOOL EXISelect(s32 chan, u32 dev, u32 freq);
BOOL EXIDeselect(s32 chan);
BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, EXICallback callback);
BOOL EXIImmEx(s32 chan, void* buf, s32 len, u32 mode);
BOOL EXISync(s32 chan);
BOOL EXIDma(s32 chan, void* buf, s32 len, u32 type, EXICallback callback);

u16 OSGetFontEncode(void);
OSSram* __OSLockSram(void);
OSSramEx* __OSLockSramEx(void);
BOOL __OSUnlockSram(BOOL commit);
BOOL __OSUnlockSramEx(BOOL commit);
#endif
