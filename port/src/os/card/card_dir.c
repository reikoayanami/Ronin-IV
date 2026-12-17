/* RKO (15/11/26 14:27) — T8.4 (A): CARDDir.c del SDK (0x8017C6E0-0x8017C944, el directorio) en C del port, desde zeldaret/tp
 * libs/dolphin/src/card/CARDDir.c (CC0) y el asm del DOL. El DOL mete en línea __CARDGetDirBlock en EraseCallback y __CARDUpdateDir. */
#include "card_interno.h"

CARDDir* __CARDGetDirBlock(CARDControl* card) { return DP(CARDDir, card->currentDir); }

/* el directorio nuevo ya está escrito: pasa a ser el vigente y la otra copia se pone al día */
void WriteCallback_8017C6E8(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;
    u32 dir0, dir1;

    card = card_block(chan);
    if (result >= 0) {
        dir0 = card->workArea + 0x2000;
        dir1 = card->workArea + 0x4000;
        if (card->currentDir == dir0) {
            card->currentDir = dir1;
            memcpy(DP(void, dir1), DP(void, dir0), 0x2000);
        } else {
            card->currentDir = dir0;
            memcpy(DP(void, dir0), DP(void, dir1), 0x2000);
        }
    }
    if (!card->apiCallback) __CARDPutControlBlock(card, result);
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        CARD_CB(callback)(chan, result);
    }
}

void EraseCallback_8017C7B8(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;
    u32 dir, addr;

    card = card_block(chan);
    if (result >= 0) {
        dir = card->currentDir;
        addr = (dir - card->workArea) / 0x2000 * (u32)card->sectorSize;
        result = __CARDWrite(chan, addr, 0x2000, DP(void, dir), WriteCallback_8017C6E8);
        if (result >= 0) return;
    }
    if (!card->apiCallback) __CARDPutControlBlock(card, result);
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        CARD_CB(callback)(chan, result);
    }
}

s32 __CARDUpdateDir(s32 chan, CARDCallback callback) {
    CARDControl* card = NULL;
    CARDDirCheck* check;
    u32 addr;
    CARDDir* dir;

    card = card_block(chan);
    if (!card->attached) return CARD_RESULT_NOCARD;
    dir = DP(CARDDir, card->currentDir);
    check = CARDGetDirCheck(dir);
    ++check->checkCode;
    __CARDCheckSum((u8*)dir, 0x2000 - sizeof(u32), (u16*)((u8*)check + 0x3C), (u16*)((u8*)check + 0x3E));
    DCStoreRange((u8*)dir, 0x2000);
    CARD_CB_SET(card->eraseCallback, callback);
    addr = (GADDR(dir) - card->workArea) / 0x2000 * (u32)card->sectorSize;
    return __CARDEraseSector(chan, addr, EraseCallback_8017C7B8);
}
