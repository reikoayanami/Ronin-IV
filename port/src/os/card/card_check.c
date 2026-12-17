/* RKO (15/11/26 14:27) — T8.4 (A): CARDCheck.c del SDK (0x8017C944-0x8017D880: sumas, verificación de la cabecera, del directorio y
 * de la FAT, CARDCheck) en C del port, desde zeldaret/tp libs/dolphin/src/card/CARDCheck.c (CC0) y el asm del DOL. El DOL mete en
 * línea __CARDCheckSum en todas las de esta TU (card_checksum_inline). La serie de la tarjeta (VerifyID) usa el LCG de 64 bits del SDK
 * sobre la hora de formateo (serial[12..19], big-endian) y el flashID de la SRAM del canal. */
#include "card_interno.h"

void __CARDCheckSum(void* ptr, int length, u16* checksum, u16* checksumInv) {
    card_checksum_inline(ptr, length, checksum, checksumInv);
}

s32 VerifyID_8017CAF4(CARDControl* card) {
    CARDID* id;
    gu16 checksum, checksumInv;
    OSSramEx* sramEx;
    s64 rand;
    int i;

    id = DP(CARDID, card->workArea);
    if (id->deviceID != 0 || id->size != card->size) return CARD_RESULT_BROKEN;
    card_checksum_inline((u8*)id, sizeof(CARDID) - sizeof(u32), (u16*)&checksum, (u16*)&checksumInv);
    if (id->checkSum != checksum.v || id->checkSumInv != checksumInv.v) return CARD_RESULT_BROKEN;
    rand = ((CardS64*)((u8*)id + 12))->v;
    sramEx = __OSLockSramEx();
    for (i = 0; i < 12; i++) {
        rand = (rand * 1103515245 + 12345) >> 16;
        if (id->serial[i] != (u8)(sramEx->flashID[card_chan(card)][i] + rand)) {
            __OSUnlockSramEx(0);
            return CARD_RESULT_BROKEN;
        }
        rand = ((rand * 1103515245 + 12345) >> 16) & 0x7FFF;
    }
    __OSUnlockSramEx(0);
    if (id->encode != __CARDGetFontEncode()) return CARD_RESULT_ENCODING;
    return CARD_RESULT_READY;
}

s32 VerifyDir_8017CD78(CARDControl* card, int* pcurrent) {
    CARDDir* dir[2];
    CARDDirCheck* check[2];
    gu16 checkSum, checkSumInv;
    int i;
    int errors;
    int current;

    current = errors = 0;
    for (i = 0; i < 2; i++) {
        dir[i] = DP(CARDDir, card->workArea + (1 + i) * CARD_SYSTEM_BLOCK_SIZE);
        check[i] = CARDGetDirCheck(dir[i]);
        card_checksum_inline((u8*)dir[i], CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), (u16*)&checkSum, (u16*)&checkSumInv);
        if (check[i]->checkSum != checkSum.v || check[i]->checkSumInv != checkSumInv.v) {
            ++errors;
            current = i;
            card->currentDir = 0;
        }
    }
    if (0 == errors) {
        if (card->currentDir == 0) {
            if ((check[0]->checkCode - check[1]->checkCode) < 0) current = 0;
            else current = 1;
            card->currentDir = GADDR(dir[current]);
            memcpy(dir[current], dir[current ^ 1], CARD_SYSTEM_BLOCK_SIZE);
        } else {
            current = (card->currentDir == GADDR(dir[0])) ? 0 : 1;
        }
    }
    if (pcurrent) ((gs32*)pcurrent)->v = current;
    return errors;
}

s32 VerifyFAT_8017CFB8(CARDControl* card, int* pcurrent) {
    u16* fat[2];
    u16* fatp;
    u16 nBlock;
    u16 cFree;
    int i;
    gu16 checkSum, checkSumInv;
    int errors;
    int current;

    current = errors = 0;
    for (i = 0; i < 2; i++) {
        fatp = fat[i] = DP(u16, card->workArea + (3 + i) * CARD_SYSTEM_BLOCK_SIZE);
        card_checksum_inline((u8*)fatp + 4, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), (u16*)&checkSum, (u16*)&checkSumInv);
        if (CU16(fatp, CARD_FAT_CHECKSUM) != checkSum.v || CU16(fatp, CARD_FAT_CHECKSUMINV) != checkSumInv.v) {
            ++errors;
            current = i;
            card->currentFat = 0;
            continue;
        }
        cFree = 0;
        for (nBlock = CARD_NUM_SYSTEM_BLOCK; nBlock < card->cBlock; nBlock++) {
            if (CU16(fatp, nBlock) == CARD_FAT_AVAIL) cFree++;
        }
        if (cFree != CU16(fatp, CARD_FAT_FREEBLOCKS)) {
            ++errors;
            current = i;
            card->currentFat = 0;
            continue;
        }
    }
    if (0 == errors) {
        if (card->currentFat == 0) {
            if (((s16)CU16(fat[0], CARD_FAT_CHECKCODE) - (s16)CU16(fat[1], CARD_FAT_CHECKCODE)) < 0) current = 0;
            else current = 1;
            card->currentFat = GADDR(fat[current]);
            memcpy(fat[current], fat[current ^ 1], CARD_SYSTEM_BLOCK_SIZE);
        } else {
            current = (card->currentFat == GADDR(fat[0])) ? 0 : 1;
        }
    }
    if (pcurrent) ((gs32*)pcurrent)->v = current;
    return errors;
}

s32 __CARDVerify(CARDControl* card) {
    s32 result;
    int errors;

    result = VerifyID_8017CAF4(card);
    if (result < 0) return result;
    errors = VerifyDir_8017CD78(card, NULL);
    errors += VerifyFAT_8017CFB8(card, NULL);
    switch (errors) {
    case 0:
        return CARD_RESULT_READY;
    case 1:
        return CARD_RESULT_BROKEN;
    default:
        return CARD_RESULT_BROKEN;
    }
}

/* comprueba y repara (una copia mala del directorio o de la FAT, bloques huérfanos, cuenta de libres) */
s32 CARDCheckExAsync(s32 chan, s32* xferBytes, CARDCallback callback) {
    CARDControl* card = NULL;
    CARDDir* dir[2];
    u16* fat[2];
    u16* map;
    u16* cfat;
    s32 result;
    int errors;
    gs32 currentFat, currentDir;
    s32 fileNo;
    u16 iBlock;
    u16 cBlock;
    u16 cFree;
    BOOL updateFat = 0;
    BOOL updateDir = 0;
    BOOL updateOrphan = 0;
    int enabled;

    if (xferBytes) ((gs32*)xferBytes)->v = 0;
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    result = VerifyID_8017CAF4(card);
    if (result < 0) return __CARDPutControlBlock(card, result);
    errors = VerifyDir_8017CD78(card, (int*)&currentDir);
    errors += VerifyFAT_8017CFB8(card, (int*)&currentFat);
    if (1 < errors) return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);

    dir[0] = DP(CARDDir, card->workArea + (1 + 0) * CARD_SYSTEM_BLOCK_SIZE);
    dir[1] = DP(CARDDir, card->workArea + (1 + 1) * CARD_SYSTEM_BLOCK_SIZE);
    fat[0] = DP(u16, card->workArea + (3 + 0) * CARD_SYSTEM_BLOCK_SIZE);
    fat[1] = DP(u16, card->workArea + (3 + 1) * CARD_SYSTEM_BLOCK_SIZE);
    switch (errors) {
    case 0:
        break;
    case 1:
        if (!card->currentDir) {
            card->currentDir = GADDR(dir[currentDir.v]);
            memcpy(dir[currentDir.v], dir[currentDir.v ^ 1], CARD_SYSTEM_BLOCK_SIZE);
            updateDir = 1;
        } else {
            card->currentFat = GADDR(fat[currentFat.v]);
            memcpy(fat[currentFat.v], fat[currentFat.v ^ 1], CARD_SYSTEM_BLOCK_SIZE);
            updateFat = 1;
        }
        break;
    }

    map = fat[currentFat.v ^ 1];
    memset(map, 0, CARD_SYSTEM_BLOCK_SIZE);
    for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
        CARDDir* ent;

        ent = &DP(CARDDir, card->currentDir)[fileNo];
        if (ent->gameName[0] == 0xFF) continue;
        for (iBlock = ent->startBlock, cBlock = 0; iBlock != 0xFFFF && cBlock < ent->length;
             iBlock = CU16(DP(u16, card->currentFat), iBlock), ++cBlock) {
            if (!CARDIsValidBlockNo(card, iBlock) || 1 < (CU16(map, iBlock) = (u16)(CU16(map, iBlock) + 1)))
                return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
        }
        if (cBlock != ent->length || iBlock != 0xFFFF) return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
    }

    cFree = 0;
    for (iBlock = CARD_NUM_SYSTEM_BLOCK; iBlock < card->cBlock; iBlock++) {
        u16 nextBlock;

        cfat = DP(u16, card->currentFat);
        nextBlock = CU16(cfat, iBlock);
        if (CU16(map, iBlock) == 0) {
            if (nextBlock != CARD_FAT_AVAIL) {
                CU16(cfat, iBlock) = CARD_FAT_AVAIL;
                updateOrphan = 1;
            }
            cFree++;
        } else if (!CARDIsValidBlockNo(card, nextBlock) && nextBlock != 0xFFFF) {
            return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
        }
    }
    cfat = DP(u16, card->currentFat);
    if (cFree != CU16(cfat, CARD_FAT_FREEBLOCKS)) {
        CU16(cfat, CARD_FAT_FREEBLOCKS) = cFree;
        updateOrphan = 1;
    }
    if (updateOrphan) {
        card_checksum_inline((u8*)DP(u16, card->currentFat) + 4, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32),
                             DP(u16, card->currentFat), (u16*)((u8*)DP(u16, card->currentFat) + 2));
    }
    memcpy(fat[currentFat.v ^ 1], fat[currentFat.v], CARD_SYSTEM_BLOCK_SIZE);
    if (updateDir) {
        if (xferBytes) ((gs32*)xferBytes)->v = CARD_SYSTEM_BLOCK_SIZE;
        return __CARDUpdateDir(chan, callback);
    }
    if (updateFat | updateOrphan) {
        if (xferBytes) ((gs32*)xferBytes)->v = CARD_SYSTEM_BLOCK_SIZE;
        return __CARDUpdateFatBlock(chan, DP(u16, card->currentFat), callback);
    }
    __CARDPutControlBlock(card, CARD_RESULT_READY);
    if (callback) {
        enabled = OSDisableInterrupts();
        callback(chan, CARD_RESULT_READY);
        OSRestoreInterrupts(enabled);
    }
    return CARD_RESULT_READY;
}

/* xferBytes en la pila del llamador (en el asm, la de CARDCheckAsync) */
s32 CARDCheckAsync(s32 chan, CARDCallback callback) {
    gs32 xferBytes;
    return CARDCheckExAsync(chan, (s32*)&xferBytes, callback);
}
