/* RKO (15/11/26 14:27) — T8.4 (A): CARDRead.c del SDK (0x8017F318-0x8017F744: situarse en el fichero y leer) en C del port, desde
 * zeldaret/tp libs/dolphin/src/card/CARDRead.c (CC0) y el asm del DOL (el DOL no trae CARDCancel). */
#include "card_interno.h"

#define TRUNC(n, a) (((u32)(n)) & ~((u32)(a) - 1))
#define OFFSET(n, a) (((u32)(n)) & ((u32)(a) - 1))

/* *pcard: puntero del host (como __CARDGetControlBlock) */
s32 __CARDSeek(CARDFileInfo* fileInfo, s32 length, s32 offset, CARDControl** pcard) {
    CARDControl* card = NULL;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;
    u16* fat;

    result = __CARDGetControlBlock(fileInfo->chan, &card);
    if (result < 0) return result;
    if (!CARDIsValidBlockNo(card, fileInfo->iBlock) || card->cBlock * card->sectorSize <= fileInfo->offset)
        return __CARDPutControlBlock(card, CARD_RESULT_FATAL_ERROR);
    dir = __CARDGetDirBlock(card);
    ent = CARD_ENT(dir, fileInfo->fileNo);
    if (ent->length * card->sectorSize <= offset || ent->length * card->sectorSize < offset + length)
        return __CARDPutControlBlock(card, CARD_RESULT_LIMIT);
    card->fileInfo = GADDR(fileInfo);
    fileInfo->length = length;
    if (offset < fileInfo->offset) {
        fileInfo->offset = 0;
        fileInfo->iBlock = ent->startBlock;
        if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
    }
    fat = __CARDGetFatBlock(card);
    while ((u32)fileInfo->offset < TRUNC(offset, card->sectorSize)) {
        fileInfo->offset += card->sectorSize;
        fileInfo->iBlock = CU16(fat, fileInfo->iBlock);
        if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
    }
    fileInfo->offset = offset;
    *pcard = card;
    return CARD_RESULT_READY;
}

void ReadCallback_8017F4D0(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;
    u16* fat;
    CARDFileInfo* fileInfo;
    s32 length;

    card = card_block(chan);
    if (result < 0) goto error;
    fileInfo = DP(CARDFileInfo, card->fileInfo);
    if (fileInfo->length < 0) {
        result = CARD_RESULT_CANCELED;
        goto error;
    }
    length = (s32)(TRUNC(fileInfo->offset + card->sectorSize, card->sectorSize) - (u32)fileInfo->offset);
    fileInfo->length -= length;
    if (fileInfo->length <= 0) goto error;
    fat = __CARDGetFatBlock(card);
    fileInfo->offset += length;
    fileInfo->iBlock = CU16(fat, fileInfo->iBlock);
    if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
        result = CARD_RESULT_BROKEN;
        goto error;
    }
    result = __CARDRead(chan, (u32)card->sectorSize * (u32)fileInfo->iBlock,
                        (fileInfo->length < card->sectorSize) ? fileInfo->length : card->sectorSize, DP(void, card->buffer),
                        ReadCallback_8017F4D0);
    if (result < 0) goto error;
    return;
error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    CARD_CB(callback)(chan, result);
}

s32 CARDReadAsync(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset, CARDCallback callback) {
    CARDControl* card = NULL;
    s32 result;
    CARDDir* dir;
    CARDDir* ent;

    if (OFFSET(offset, CARD_SEG_SIZE) != 0 || OFFSET(length, CARD_SEG_SIZE) != 0) return CARD_RESULT_FATAL_ERROR;
    result = __CARDSeek(fileInfo, length, offset, &card);
    if (result < 0) return result;
    dir = __CARDGetDirBlock(card);
    ent = CARD_ENT(dir, fileInfo->fileNo);
    result = __CARDIsReadable(card, ent);
    if (result < 0) return __CARDPutControlBlock(card, result);
    DCInvalidateRange(buf, (u32)length);
    CARD_CB_SET(card->apiCallback, callback ? callback : __CARDDefaultApiCallback);
    offset = (s32)OFFSET(fileInfo->offset, card->sectorSize);
    length = (length < card->sectorSize - offset) ? length : card->sectorSize - offset;
    result = __CARDRead(fileInfo->chan, (u32)card->sectorSize * (u32)fileInfo->iBlock + (u32)offset, length, buf,
                        ReadCallback_8017F4D0);
    if (result < 0) __CARDPutControlBlock(card, result);
    return result;
}
