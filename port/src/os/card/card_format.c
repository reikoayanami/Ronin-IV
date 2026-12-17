/* RKO (15/11/26 14:27) — T8.4 (A): CARDFormat.c del SDK (0x8017E1F8-0x8017E9DC) en C del port, desde zeldaret/tp
 * libs/dolphin/src/card/CARDFormat.c (CC0) y el asm del DOL. La cabecera nueva: serie = flashID de la SRAM del canal + LCG de 64 bits
 * de la hora (OSGetTime, la virtual del port), counterBias e idioma de la SRAM, estado DTV del VI y hora de formateo; dos directorios
 * vacíos y dos FAT con todos los bloques libres; luego borra y escribe los 5 bloques del sistema.
 * El estado DTV (__VIRegs[55], 0xCC00206E: bit 0 = cable de componentes, bit 1 = consola NTSC-J) lo da gos_vi_dtv() (B, os/tarjeta.h:
 * 2 = japonesa sin cable de componentes); solo entra en serial[28..31] y en la suma de la cabecera. */
#include "card_interno.h"
#include "os/tarjeta.h" /* gos_vi_dtv (B) */

void FormatCallback_8017E1F8(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;
    int step;

    card = card_block(chan);
    if (result < 0) goto error;
    ++card->formatStep;
    if (card->formatStep < CARD_NUM_SYSTEM_BLOCK) {
        result = __CARDEraseSector(chan, (u32)card->sectorSize * (u32)card->formatStep, FormatCallback_8017E1F8);
        if (result >= 0) return;
    } else if (card->formatStep < 2 * CARD_NUM_SYSTEM_BLOCK) {
        step = card->formatStep - CARD_NUM_SYSTEM_BLOCK;
        result = __CARDWrite(chan, (u32)card->sectorSize * (u32)step, CARD_SYSTEM_BLOCK_SIZE,
                             DP(u8, card->workArea + CARD_SYSTEM_BLOCK_SIZE * (u32)step), FormatCallback_8017E1F8);
        if (result >= 0) return;
    } else {
        card->currentDir = card->workArea + (1 + 0) * CARD_SYSTEM_BLOCK_SIZE;
        memcpy(DP(void, card->currentDir), DP(u8, card->workArea + (1 + 1) * CARD_SYSTEM_BLOCK_SIZE), CARD_SYSTEM_BLOCK_SIZE);
        card->currentFat = card->workArea + (3 + 0) * CARD_SYSTEM_BLOCK_SIZE;
        memcpy(DP(void, card->currentFat), DP(u8, card->workArea + (3 + 1) * CARD_SYSTEM_BLOCK_SIZE), CARD_SYSTEM_BLOCK_SIZE);
    }
error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    CARD_CB(callback)(chan, result);
}

s32 __CARDFormatRegionAsync(s32 chan, u16 encode, CARDCallback callback) {
    CARDControl* card = NULL;
    CARDID* id;
    u8* idb;
    CARDDir* dir;
    u16* fat;
    s16 i;
    s32 result;
    OSSram* sram;
    OSSramEx* sramEx;
    u16 dvdstatus;
    OSTime time;
    s64 rand;

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    id = DP(CARDID, card->workArea);
    idb = (u8*)id;
    memset(id, 0xFF, CARD_SYSTEM_BLOCK_SIZE);
    dvdstatus = gos_vi_dtv();
    id->encode = encode;
    sram = __OSLockSram();
    ((gu32*)(idb + 20))->v = sram->counterBias;
    ((gu32*)(idb + 24))->v = sram->language;
    __OSUnlockSram(0);
    rand = time = OSGetTime();
    sramEx = __OSLockSramEx();
    for (i = 0; i < 12; i++) {
        rand = (rand * 1103515245 + 12345) >> 16;
        idb[i] = (u8)(sramEx->flashID[chan][i] + rand);
        rand = ((rand * 1103515245 + 12345) >> 16) & 0x7FFF;
    }
    __OSUnlockSramEx(0);
    ((gu32*)(idb + 28))->v = dvdstatus;
    ((CardS64*)(idb + 12))->v = time;
    id->deviceID = 0;
    id->size = card->size;
    __CARDCheckSum((u8*)id, sizeof(CARDID) - sizeof(u32), (u16*)(idb + 0x1FC), (u16*)(idb + 0x1FE));
    for (i = 0; i < 2; i++) {
        CARDDirCheck* check;

        dir = DP(CARDDir, card->workArea + (1 + i) * CARD_SYSTEM_BLOCK_SIZE);
        memset(dir, 0xFF, CARD_SYSTEM_BLOCK_SIZE);
        check = CARDGetDirCheck(dir);
        check->checkCode = i;
        __CARDCheckSum((u8*)dir, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), (u16*)((u8*)check + 0x3C), (u16*)((u8*)check + 0x3E));
    }
    for (i = 0; i < 2; i++) {
        fat = DP(u16, card->workArea + (3 + i) * CARD_SYSTEM_BLOCK_SIZE);
        memset(fat, 0x00, CARD_SYSTEM_BLOCK_SIZE);
        CU16(fat, CARD_FAT_CHECKCODE) = (u16)i;
        CU16(fat, CARD_FAT_FREEBLOCKS) = (u16)(card->cBlock - CARD_NUM_SYSTEM_BLOCK);
        CU16(fat, CARD_FAT_LASTSLOT) = CARD_NUM_SYSTEM_BLOCK - 1;
        __CARDCheckSum((u8*)fat + 4, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), fat, (u16*)((u8*)fat + 2));
    }
    CARD_CB_SET(card->apiCallback, callback ? callback : __CARDDefaultApiCallback);
    DCStoreRange(DP(void, card->workArea), CARD_WORKAREA_SIZE);
    card->formatStep = 0;
    result = __CARDEraseSector(chan, (u32)card->sectorSize * (u32)card->formatStep, FormatCallback_8017E1F8);
    if (result < 0) __CARDPutControlBlock(card, result);
    return result;
}

s32 CARDFormatAsync(s32 chan, CARDCallback callback) {
    return __CARDFormatRegionAsync(chan, __CARDGetFontEncode(), callback);
}
