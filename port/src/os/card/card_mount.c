/* RKO (15/11/26 14:27) — T8.4 (A): CARDMount.c del SDK (0x8017D880-0x8017E1F8: montaje por pasos) en C del port, desde zeldaret/tp
 * libs/dolphin/src/card/CARDMount.c (CC0) y el asm del DOL. Pasos: 0 = id del EXI, fabricante, estado y, si no está desbloqueada,
 * __CARDUnlock (el dispositivo de B) y el flashID a la SRAM; 1 = comprobación del flashID de la SRAM (y del fabricante en las
 * 0x80000004), interrupción EXI habilitada; 2-6 = lectura de los 5 bloques del sistema al área de trabajo; al final __CARDVerify.
 * El DOL mete DoUnmount en línea en CARDUnmount. */
#include "card_interno.h"

static const u32 SectorSizeTable[8] = { 8 * 1024, 16 * 1024, 32 * 1024, 64 * 1024, 128 * 1024, 256 * 1024, 0, 0 };
static const u32 LatencyTable[8] = { 4, 8, 16, 32, 64, 128, 256, 512 };

void DoUnmount_8017E0B0(s32 chan, s32 result);

BOOL IsCard_8017D880(u32 id) {
    u32 size;
    s32 sectorSize;

    if (id & 0xFFFF0000u && (id != 0x80000004u || CARD_VENDORID == 0xFFFF)) return 0;
    if ((id & 3) != 0) return 0;
    size = id & 0xFC;
    switch (size) {
    case 4:
    case 8:
    case 16:
    case 32:
    case 64:
    case 128:
        break;
    default:
        return 0;
    }
    sectorSize = (s32)SectorSizeTable[(id & 0x00003800) >> 11];
    if (sectorSize == 0) return 0;
    if ((size * 1024 * 1024 / 8) / (u32)sectorSize < 8) return 0;
    return 1;
}

BOOL CARDProbe(s32 chan) {
    if (CARD_OS_FLAGS & 0x80) return 0;
    return EXIProbe(chan);
}

s32 DoMount_8017D984(s32 chan) {
    CARDControl* card = NULL;
    gu32 id = {0};
    gu32 status = {0}; /* como en __CARDExiHandler: una palabra a 0, el byte 0 es el estado */
    s32 result;
    OSSramEx* sram;
    int i;
    u8 checkSum;
    int step;
    u16 vendorID;

    card = card_block(chan);
    if (card->mountStep == 0) {
        if (EXIGetID(chan, 0, (u32*)&id) == 0) result = CARD_RESULT_NOCARD;
        else if (IsCard_8017D880(id.v)) result = CARD_RESULT_READY;
        else result = CARD_RESULT_WRONGDEVICE;
        if (result < 0) goto error;
        card->cid = id.v;
        card->size = (u16)(id.v & 0xFC);
        card->sectorSize = (s32)SectorSizeTable[(id.v & 0x00003800) >> 11];
        card->cBlock = (u16)PPC_DIVWU((u32)card->size * 1024 * 1024 / 8, (u32)card->sectorSize);
        card->latency = (s32)LatencyTable[(id.v & 0x00000700) >> 8];
        result = __CARDReadVendorID(chan, (u16*)((u8*)card + 0x12));
        if (result < 0) goto error;
        if (CARDGetFastMode() && (card->vendorID >> 8) == 0xEC) card->pageSize = 512;
        else card->pageSize = 128;
        result = __CARDClearStatus(chan);
        if (result < 0) goto error;
        result = __CARDReadStatus(chan, (u8*)&status);
        if (result < 0) goto error;
        if (!EXIProbe(chan)) {
            result = CARD_RESULT_NOCARD;
            goto error;
        }
        if (!((status.v >> 24) & 0x40)) {
            result = __CARDUnlock(chan, (u8*)card + 0x18);
            if (result < 0) goto error;
            checkSum = 0;
            sram = __OSLockSramEx();
            for (i = 0; i < 12; i++) {
                sram->flashID[chan][i] = card->id[i];
                checkSum += card->id[i];
            }
            sram->flashIDCheckSum[chan] = (u8)~checkSum;
            __OSUnlockSramEx(1);
            return result;
        } else {
            card->mountStep = 1;
            checkSum = 0;
            sram = __OSLockSramEx();
            for (i = 0; i < 12; i++) checkSum += sram->flashID[chan][i];
            __OSUnlockSramEx(0);
            if (sram->flashIDCheckSum[chan] != (u8)~checkSum) {
                result = CARD_RESULT_IOERROR;
                goto error;
            }
        }
    }
    if (card->mountStep == 1) {
        if (card->cid == 0x80000004u) {
            sram = __OSLockSramEx();
            vendorID = ((gu16*)((u8*)sram + chan * 12))->v;
            __OSUnlockSramEx(0);
            if (CARD_VENDORID == 0xFFFF || vendorID != CARD_VENDORID) {
                result = CARD_RESULT_WRONGDEVICE;
                goto error;
            }
        }
        card->mountStep = 2;
        result = __CARDEnableInterrupt(chan, 1);
        if (result < 0) goto error;
        EXISetExiCallback(chan, __CARDExiHandler);
        EXIUnlock(chan);
        DCInvalidateRange(DP(void, card->workArea), CARD_WORKAREA_SIZE);
    }
    step = card->mountStep - 2;
    result = __CARDRead(chan, (u32)card->sectorSize * (u32)step, CARD_SYSTEM_BLOCK_SIZE,
                        DP(u8, card->workArea + CARD_SYSTEM_BLOCK_SIZE * (u32)step), __CARDMountCallback);
    if (result < 0) __CARDPutControlBlock(card, result);
    return result;
error:
    EXIUnlock(chan);
    DoUnmount_8017E0B0(chan, result);
    return result;
}

void __CARDMountCallback(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;

    card = card_block(chan);
    switch (result) {
    case CARD_RESULT_READY:
        if (++card->mountStep < CARD_MAX_MOUNT_STEP) {
            result = DoMount_8017D984(chan);
            if (0 <= result) return;
        } else {
            result = __CARDVerify(card);
        }
        break;
    case CARD_RESULT_UNLOCKED:
        CARD_CB_SET(card->unlockCallback, __CARDMountCallback);
        if (!EXILock(chan, 0, __CARDUnlockedHandler)) return;
        card->unlockCallback = 0;
        result = DoMount_8017D984(chan);
        if (result >= 0) return;
        break;
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_NOCARD:
        DoUnmount_8017E0B0(chan, result);
        break;
    }
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    CARD_CB(callback)(chan, result);
}

s32 CARDMountAsync(s32 chan, void* workArea, CARDCallback detachCallback, CARDCallback attachCallback) {
    CARDControl* card = NULL;
    int enabled;

    if (chan < 0 || 2 <= chan) return CARD_RESULT_FATAL_ERROR;
    if (CARD_OS_FLAGS & 0x80) return CARD_RESULT_NOCARD;
    card = card_block(chan);
    enabled = OSDisableInterrupts();
    if (card->result == CARD_RESULT_BUSY) {
        OSRestoreInterrupts(enabled);
        return CARD_RESULT_BUSY;
    }
    if (!card->attached && (EXIGetState(chan) & 0x08)) {
        OSRestoreInterrupts(enabled);
        return CARD_RESULT_WRONGDEVICE;
    }
    card->result = CARD_RESULT_BUSY;
    card->workArea = GADDR(workArea);
    CARD_CB_SET(card->extCallback, detachCallback);
    CARD_CB_SET(card->apiCallback, attachCallback ? attachCallback : __CARDDefaultApiCallback);
    card->exiCallback = 0;
    if (!card->attached && !EXIAttach(chan, __CARDExtHandler)) {
        card->result = CARD_RESULT_NOCARD;
        OSRestoreInterrupts(enabled);
        return CARD_RESULT_NOCARD;
    }
    card->mountStep = 0;
    card->attached = 1;
    EXISetExiCallback(chan, NULL);
    OSCancelAlarm(&card->alarm);
    card->currentDir = 0;
    card->currentFat = 0;
    OSRestoreInterrupts(enabled);
    CARD_CB_SET(card->unlockCallback, __CARDMountCallback);
    if (!EXILock(chan, 0, __CARDUnlockedHandler)) return CARD_RESULT_READY;
    card->unlockCallback = 0;
    return DoMount_8017D984(chan);
}

void DoUnmount_8017E0B0(s32 chan, s32 result) {
    CARDControl* card = NULL;
    int enabled;

    card = card_block(chan);
    enabled = OSDisableInterrupts();
    if (card->attached) {
        EXISetExiCallback(chan, NULL);
        EXIDetach(chan);
        OSCancelAlarm(&card->alarm);
        card->attached = 0;
        card->result = result;
        card->mountStep = 0;
    }
    OSRestoreInterrupts(enabled);
}

s32 CARDUnmount(s32 chan) {
    CARDControl* card = NULL;
    s32 result;
    int enabled;

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    /* DoUnmount(chan, NOCARD) en línea */
    card = card_block(chan);
    enabled = OSDisableInterrupts();
    if (card->attached) {
        EXISetExiCallback(chan, NULL);
        EXIDetach(chan);
        OSCancelAlarm(&card->alarm);
        card->attached = 0;
        card->result = CARD_RESULT_NOCARD;
        card->mountStep = 0;
    }
    OSRestoreInterrupts(enabled);
    return CARD_RESULT_READY;
}
