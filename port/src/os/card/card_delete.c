/* RKO (15/11/26 14:27) — T8.4 (A): CARDDelete.c del SDK (0x8017FA78-0x8017FC2C) en C del port, desde zeldaret/tp
 * libs/dolphin/src/card/CARDDelete.c (CC0) y el asm del DOL (el DOL no trae CARDFastDeleteAsync). */
#include "card_interno.h"

void DeleteCallback_8017FA78(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;

    card = card_block(chan);
    callback = card->apiCallback;
    card->apiCallback = 0;
    if (result < 0) goto error;
    result = __CARDFreeBlock(chan, card->startBlock, CARD_CB(callback));
    if (result < 0) goto error;
    return;
error:
    __CARDPutControlBlock(card, result);
    if (callback) CARD_CB(callback)(chan, result);
}

s32 CARDDeleteAsync(s32 chan, const char* fileName, CARDCallback callback) {
    CARDControl* card = NULL;
    gs32 fileNo = {0};
    s32 result;
    CARDDir* dir;
    CARDDir* ent;

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    result = __CARDGetFileNo(card, fileName, (s32*)&fileNo);
    if (result < 0) return __CARDPutControlBlock(card, result);
    if (__CARDIsOpened(card, fileNo.v)) return __CARDPutControlBlock(card, CARD_RESULT_BUSY);
    dir = __CARDGetDirBlock(card);
    ent = &dir[fileNo.v];
    card->startBlock = ent->startBlock;
    memset(ent, 0xFF, sizeof(CARDDir));
    CARD_CB_SET(card->apiCallback, callback ? callback : __CARDDefaultApiCallback);
    result = __CARDUpdateDir(chan, DeleteCallback_8017FA78);
    if (result < 0) __CARDPutControlBlock(card, result);
    return result;
}
