/* RKO (15/11/26 14:27) — T8.4 (A): CARDCreate.c del SDK (0x8017EFC8-0x8017F318) en C del port, desde zeldaret/tp
 * libs/dolphin/src/card/CARDCreate.c (CC0) y el asm del DOL. Como el SDK, un tamaño que no es múltiplo del sector (o 0) devuelve
 * FATAL_ERROR sin devolver el bloque de control (queda BUSY: un fallo del SDK que el DOL tiene). La hora es la virtual del port. */
#include "card_interno.h"

void CreateCallbackFat_8017EFC8(s32 chan, s32 result) {
    CARDControl* card = NULL;
    CARDDir* dir;
    CARDDir* ent;
    CARDDiskID* diskID;
    CARDFileInfo* fileInfo;
    u32 callback;

    card = card_block(chan);
    callback = card->apiCallback;
    card->apiCallback = 0;
    if (result >= 0) {
        dir = __CARDGetDirBlock(card);
        ent = &dir[card->freeNo];
        diskID = DP(CARDDiskID, card->diskID);
        memcpy((u8*)ent + 0x00, (u8*)diskID + 0x00, 4); /* gameName */
        memcpy((u8*)ent + 0x04, (u8*)diskID + 0x04, 2); /* company */
        ent->permission = 4;
        ent->copyTimes = 0;
        ent->startBlock = card->startBlock;
        ent->bannerFormat = 0;
        ent->iconAddr = 0xFFFFFFFFu;
        ent->iconFormat = 0;
        ent->iconSpeed = 0;
        ent->commentAddr = 0xFFFFFFFFu;
        CARDSetIconSpeed(ent, 0, CARD_STAT_SPEED_FAST);
        fileInfo = DP(CARDFileInfo, card->fileInfo);
        fileInfo->offset = 0;
        fileInfo->iBlock = ent->startBlock;
        ent->time = card_segundos();
        result = __CARDUpdateDir(chan, CARD_CB(callback));
        if (result < 0) goto after;
    } else {
    after:
        __CARDPutControlBlock(card, result);
        if (callback) CARD_CB(callback)(chan, result);
    }
}

s32 CARDCreateAsync(s32 chan, const char* fileName, u32 size, CARDFileInfo* fileInfo, CARDCallback callback) {
    CARDControl* card = NULL;
    CARDDir* dir;
    CARDDir* ent;
    CARDDiskID* diskID;
    u16 fileNo;
    u16 freeNo;
    u16* fat;
    s32 result;

    if (strlen(fileName) > (u32)CARD_FILENAME_MAX) return CARD_RESULT_NAMETOOLONG;
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    if (size <= 0 || (size - PPC_DIVWU(size, (u32)card->sectorSize) * (u32)card->sectorSize) != 0) return CARD_RESULT_FATAL_ERROR;
    freeNo = (u16)-1;
    dir = __CARDGetDirBlock(card);
    for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
        ent = &dir[fileNo];
        if (ent->gameName[0] == 0xFF) {
            if (freeNo == (u16)-1) freeNo = fileNo;
        } else {
            diskID = DP(CARDDiskID, card->diskID);
            if (memcmp((u8*)ent + 0x00, (u8*)diskID + 0x00, 4) == 0) {
                diskID = DP(CARDDiskID, card->diskID);
                if (memcmp((u8*)ent + 0x04, (u8*)diskID + 0x04, 2) == 0 && __CARDCompareFileName(ent, fileName))
                    return __CARDPutControlBlock(card, CARD_RESULT_EXIST);
            }
        }
    }
    if (freeNo == (u16)-1) return __CARDPutControlBlock(card, CARD_RESULT_NOENT);
    fat = __CARDGetFatBlock(card);
    if ((u32)(card->sectorSize * CU16(fat, CARD_FAT_FREEBLOCKS)) < size) return __CARDPutControlBlock(card, CARD_RESULT_INSSPACE);
    CARD_CB_SET(card->apiCallback, callback ? callback : __CARDDefaultApiCallback);
    card->freeNo = freeNo;
    ent = &dir[freeNo];
    ent->length = (u16)PPC_DIVWU(size, (u32)card->sectorSize);
    strncpy((char*)ent + 0x08, fileName, CARD_FILENAME_MAX);
    card->fileInfo = GADDR(fileInfo);
    fileInfo->chan = chan;
    fileInfo->fileNo = freeNo;
    result = __CARDAllocBlock(chan, PPC_DIVWU(size, (u32)card->sectorSize), CreateCallbackFat_8017EFC8);
    if (result < 0) return __CARDPutControlBlock(card, result);
    return result;
}
