/* RKO (15/11/26 14:27) — T8.4 (A): CARDWrite.c del SDK (0x8017F744-0x8017FA78: escribir un fichero sector a sector, borrar y
 * programar) en C del port, desde zeldaret/tp libs/dolphin/src/card/CARDWrite.c (CC0) y el asm del DOL. Al acabar, la hora del
 * fichero (la virtual del port) y el directorio. */
#include "card_interno.h"

#define OFFSET(n, a) (((u32)(n)) & ((u32)(a) - 1))

void EraseCallback_8017F8B4(s32 chan, s32 result);

void WriteCallback_8017F744(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;
    u16* fat;
    CARDDir* dir;
    CARDDir* ent;
    CARDFileInfo* fileInfo;

    card = card_block(chan);
    if (result >= 0) {
        fileInfo = DP(CARDFileInfo, card->fileInfo);
        if (fileInfo->length < 0) {
            result = CARD_RESULT_CANCELED;
            goto after;
        }
        fileInfo->length -= card->sectorSize;
        if (fileInfo->length <= 0) {
            dir = __CARDGetDirBlock(card);
            ent = CARD_ENT(dir, fileInfo->fileNo);
            ent->time = card_segundos();
            callback = card->apiCallback;
            card->apiCallback = 0;
            result = __CARDUpdateDir(chan, CARD_CB(callback));
            goto check;
        } else {
            fat = __CARDGetFatBlock(card);
            fileInfo->offset += card->sectorSize;
            fileInfo->iBlock = CU16(fat, fileInfo->iBlock);
            if ((fileInfo->iBlock < 5) || (fileInfo->iBlock >= card->cBlock)) {
                result = CARD_RESULT_BROKEN;
                goto after;
            }
            result = __CARDEraseSector(chan, (u32)card->sectorSize * (u32)fileInfo->iBlock, EraseCallback_8017F8B4);
        check:
            if (result < 0) goto after;
        }
    } else {
    after:
        callback = card->apiCallback;
        card->apiCallback = 0;
        __CARDPutControlBlock(card, result);
        CARD_CB(callback)(chan, result);
    }
}

void EraseCallback_8017F8B4(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;
    CARDFileInfo* fileInfo;

    card = card_block(chan);
    if (result >= 0) {
        fileInfo = DP(CARDFileInfo, card->fileInfo);
        result = __CARDWrite(chan, (u32)card->sectorSize * (u32)fileInfo->iBlock, card->sectorSize, DP(void, card->buffer),
                             WriteCallback_8017F744);
        if (result < 0) goto after;
    } else {
    after:
        callback = card->apiCallback;
        card->apiCallback = 0;
        __CARDPutControlBlock(card, result);
        CARD_CB(callback)(chan, result);
    }
}

s32 CARDWriteAsync(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset, CARDCallback callback) {
    CARDControl* card = NULL;
    s32 result;
    CARDDir* dir;
    CARDDir* ent;

    result = __CARDSeek(fileInfo, length, offset, &card);
    if (result < 0) return result;
    if (OFFSET(offset, card->sectorSize) != 0 || OFFSET(length, card->sectorSize) != 0)
        return __CARDPutControlBlock(card, CARD_RESULT_FATAL_ERROR);
    dir = __CARDGetDirBlock(card);
    ent = CARD_ENT(dir, fileInfo->fileNo);
    result = __CARDIsWritable(card, ent);
    if (result < 0) return __CARDPutControlBlock(card, result);
    DCStoreRange(buf, (u32)length);
    CARD_CB_SET(card->apiCallback, callback ? callback : __CARDDefaultApiCallback);
    card->buffer = GADDR(buf);
    result = __CARDEraseSector(fileInfo->chan, (u32)card->sectorSize * (u32)fileInfo->iBlock, EraseCallback_8017F8B4);
    if (result < 0) __CARDPutControlBlock(card, result);
    return result;
}
