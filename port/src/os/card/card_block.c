/* RKO (15/11/26 14:27) — T8.4 (A): CARDBlock.c del SDK (0x8017C2DC-0x8017C6E0, la FAT) en C del port, desde zeldaret/tp
 * libs/dolphin/src/card/CARDBlock.c (CC0) y el asm del DOL. La FAT son u16 big-endian en el área de trabajo (CU16). El DOL mete en
 * línea __CARDGetFatBlock en __CARDAllocBlock, __CARDFreeBlock y EraseCallback. */
#include "card_interno.h"

void* __CARDGetFatBlock(CARDControl* card) { return DP(void, card->currentFat); }

/* la FAT nueva ya está escrita: pasa a ser la vigente y la otra copia se pone al día */
void WriteCallback_8017C2E4(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;
    u32 fat0, fat1;

    card = card_block(chan);
    if (result >= 0) {
        fat0 = card->workArea + 0x6000;
        fat1 = card->workArea + 0x8000;
        if (card->currentFat == fat0) {
            card->currentFat = fat1;
            memcpy(DP(void, fat1), DP(void, fat0), 0x2000);
        } else {
            card->currentFat = fat0;
            memcpy(DP(void, fat0), DP(void, fat1), 0x2000);
        }
    }
    if (!card->apiCallback) __CARDPutControlBlock(card, result);
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        CARD_CB(callback)(chan, result);
    }
}

/* el sector de la FAT ya está borrado: se escribe */
void EraseCallback_8017C3B8(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;
    u32 fat, addr;

    card = card_block(chan);
    if (result < 0) goto error;
    fat = card->currentFat;
    addr = (fat - card->workArea) / CARD_SYSTEM_BLOCK_SIZE * (u32)card->sectorSize;
    result = __CARDWrite(chan, addr, CARD_SYSTEM_BLOCK_SIZE, DP(void, fat), WriteCallback_8017C2E4);
    if (result < 0) goto error;
    return;
error:
    if (!card->apiCallback) __CARDPutControlBlock(card, result);
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        CARD_CB(callback)(chan, result);
    }
}

s32 __CARDAllocBlock(s32 chan, u32 cBlock, CARDCallback callback) {
    CARDControl* card = NULL;
    u16* fat;
    u16 iBlock;
    u16 startBlock;
    u16 prevBlock = 0;
    u16 count;

    card = card_block(chan);
    if (!card->attached) return CARD_RESULT_NOCARD;
    fat = DP(u16, card->currentFat);
    if (CU16(fat, 3) < cBlock) return CARD_RESULT_INSSPACE;
    CU16(fat, 3) = (u16)(CU16(fat, 3) - cBlock);
    startBlock = 0xFFFF;
    iBlock = CU16(fat, 4);
    count = 0;
    while (0 < cBlock) {
        if (card->cBlock - 5 < (s32)++count) return CARD_RESULT_BROKEN;
        iBlock++;
        if (!CARDIsValidBlockNo(card, iBlock)) iBlock = 5;
        if (CU16(fat, iBlock) == 0x0000u) {
            if (startBlock == 0xFFFF) startBlock = iBlock;
            else CU16(fat, prevBlock) = iBlock;
            prevBlock = iBlock;
            CU16(fat, iBlock) = 0xFFFF;
            --cBlock;
        }
    }
    CU16(fat, 4) = iBlock;
    card->startBlock = startBlock;
    return __CARDUpdateFatBlock(chan, fat, callback);
}

s32 __CARDFreeBlock(s32 chan, u16 nBlock, CARDCallback callback) {
    CARDControl* card = NULL;
    u16* fat;
    u16 nextBlock;

    card = card_block(chan);
    if (!card->attached) return CARD_RESULT_NOCARD;
    fat = DP(u16, card->currentFat);
    while (nBlock != 0xFFFF) {
        if (!CARDIsValidBlockNo(card, nBlock)) return CARD_RESULT_BROKEN;
        nextBlock = CU16(fat, nBlock);
        CU16(fat, nBlock) = 0;
        nBlock = nextBlock;
        CU16(fat, 3) = (u16)(CU16(fat, 3) + 1);
    }
    return __CARDUpdateFatBlock(chan, fat, callback);
}

/* sube el contador, rehace la suma y escribe la FAT en la otra copia (borrar el sector y luego escribirlo) */
s32 __CARDUpdateFatBlock(s32 chan, u16* fat, CARDCallback callback) {
    CARDControl* card = NULL;
    u32 addr;

    card = card_block(chan);
    CU16(fat, 2) = (u16)(CU16(fat, 2) + 1);
    __CARDCheckSum((u8*)fat + 4, 0x1FFC, fat, (u16*)((u8*)fat + 2));
    DCStoreRange(fat, 0x2000);
    CARD_CB_SET(card->eraseCallback, callback);
    addr = (GADDR(fat) - card->workArea) / 8192u * (u32)card->sectorSize;
    return __CARDEraseSector(chan, addr, EraseCallback_8017C3B8);
}
