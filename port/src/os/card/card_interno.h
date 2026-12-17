/* RKO (15/11/26 14:27) — T8.4 (A): lo común de port/src/os/card/card_*.c (el CARD del SDK en C del port; contrato en os/card.h).
 * Convenciones (las de aram.c): la RAM de consola se lee y escribe con DISC_STRUCT (big-endian); los punteros guardados en el
 * bloque de control son direcciones de consola (gmem_u32) y las callbacks, GFNU/GFNCALL. Los u16* del SDK (FAT, sumas) y las
 * salidas escalares (u16*, u32*, s32*, u64*) apuntan a RAM de consola: se leen y escriben con gu16/gu32/gs32 (como GXGetScissor).
 * Cada fichero es una TU del DOL y repite lo que el DOL llama o mete en línea (ppcdiff compara las llamadas a los callees). */
#ifndef PORT_OS_CARD_INTERNO_H
#define PORT_OS_CARD_INTERNO_H
#include <string.h>

#include "game/sdk.h" /* gnames.h: __CARD* → guest___CARD* */
#include "guest/gmem.h"
#include "guest/ppcint.h"
#include "os/card.h"
#include "os/gos.h"

typedef struct DISC_STRUCT __attribute__((packed, aligned(4))) CardU64 { u64 v; } CardU64; /* ídem (CARDGetSerialNo escribe en un u64 del juego que puede estar a 4) */
/* RKO (15/11/26 15:38) — T8.4 (orq): alineación 4 (como en la consola: CARDID.formatTime está en +12); con la de 8 de s64, UBSan (check.sh) marcaba el acceso */
typedef struct DISC_STRUCT __attribute__((packed, aligned(4))) CardS64 { s64 v; } CardS64;

/* la entrada n del directorio dir con la aritmética de 32 bits de la consola (un número de fichero basura da la vuelta como en el
 * asm, no un puntero del host fuera de la RAM) */
#define CARD_ENT(dir, n) DP(CARDDir, GADDR(dir) + (u32)(n) * 0x40u)

/* u16 de consola (FAT, sumas) */
#define CU16(p, i) (((gu16*)(p))[i].v)

/* el bloque de control por canal: la dirección de consola de __CARDBlock[chan] */
#define CARD_ADDR(chan) (CARD_BLOCK_ADDR + (u32)(chan) * 0x110u)
/* el número de canal de un bloque de control (card - __CARDBlock) */
static inline s32 card_chan(const CARDControl* card) { return (s32)((GADDR(card) - CARD_BLOCK_ADDR) / 0x110u); }

/* direcciones de consola de RAM ↔ host */
static inline u8* card_wa(const CARDControl* card) { return DP(u8, card->workArea); }

/* callbacks guardadas en RAM de consola */
#define CARD_CB_SET(field, f) ((field) = GFNU(f))
#define CARD_CB(v) GFNCALL(CARDCallback, (v))

/* los segundos del reloj del SO como el SDK: OSGetTime() / (__OSBusClock / 4), con el reloj de bus de los globales del SO
 * (0x800000F8) leído antes, como el asm (__div2i con signo) */
static inline u32 card_segundos(void) {
    u32 tps = DP(gu32, 0x800000F8u)->v >> 2;
    OSTime t = OSGetTime();
    return (u32)(t / (s64)tps);
}

/* las variables del SDK sin nombre en symbols.txt */
#define CARD_ENCODE   (DP(gu16, CARD_ENCODE_ADDR)->v)
#define CARD_FASTMODE (DP(gu16, CARD_FASTMODE_ADDR)->v)
#define CARD_VENDORID (DP(gu16, CARD_VENDORID_ADDR)->v)
#define CARD_PERMMASK (DP(gu8, CARD_PERMMASK_ADDR)->v)
#define CARD_OS_FLAGS (DP(gu8, CARD_OS_FLAGS_ADDR)->v)

#define CARDIsValidBlockNo(card, blockNo) ((blockNo) >= CARD_NUM_SYSTEM_BLOCK && (blockNo) < (card)->cBlock)
#define CARDSetIconSpeed(stat, n, f) \
    ((stat)->iconSpeed = (u16)(((stat)->iconSpeed & ~(CARD_STAT_SPEED_MASK << (2 * (n)))) | ((f) << (2 * (n)))))
#define CARDGetBannerFormat(stat) (((stat)->bannerFormat) & CARD_STAT_BANNER_MASK)
#define CARDGetIconFormat(stat, n) (((stat)->iconFormat >> (2 * (n))) & CARD_STAT_ICON_MASK)
#define CARDGetDirCheck(dir) ((CARDDirCheck*)&(dir)[CARD_MAX_FILE])

/* __CARDPutControlBlock tal cual, para las TU en las que el DOL la mete en línea */
static inline s32 card_put_inline(CARDControl* card, s32 result) {
    int enabled = OSDisableInterrupts();
    if (card->attached) card->result = result;
    else if (card->result == CARD_RESULT_BUSY) card->result = result;
    OSRestoreInterrupts(enabled);
    return result;
}

/* __CARDCheckSum (CARDCheck.c la mete en línea en sus funciones). Como el asm, acumula en memoria (las sumas pueden caer dentro del
 * rango sumado con punteros cualesquiera): primero *checksumInv = 0 y luego *checksum = 0; por elemento, *checksum += *p y
 * *checksumInv += ~*p releyendo *p. */
static inline void card_checksum_inline(void* ptr, int length, u16* checksum, u16* checksumInv) {
    gu16* p;
    int i;

    length /= (int)sizeof(u16);
    CU16(checksumInv, 0) = 0;
    CU16(checksum, 0) = 0;
    for (i = 0, p = (gu16*)ptr; i < length; i++, p++) {
        CU16(checksum, 0) = (u16)(CU16(checksum, 0) + p->v);
        CU16(checksumInv, 0) = (u16)(CU16(checksumInv, 0) + (u16)~p->v);
    }
    if (CU16(checksum, 0) == 0xFFFF) CU16(checksum, 0) = 0;
    if (CU16(checksumInv, 0) == 0xFFFF) CU16(checksumInv, 0) = 0;
}

/* stubs del port que el SDK llama como en la consola (UNIMPL tolerante: no hacen nada; como en AIInit y GXInit) */
void OSRegisterVersion(const char* id);
void OSRegisterResetFunction(void* info);
void DSPInit(void);
void DCStoreRange(void* addr, u32 len);
void DCInvalidateRange(void* addr, u32 len);
#endif
