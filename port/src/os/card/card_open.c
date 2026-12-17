/* RKO (15/11/26 14:27) — T8.4 (A): CARDOpen.c del SDK (0x8017E9DC-0x8017EFC8: nombres, permisos, abrir y cerrar) en C del port,
 * desde zeldaret/tp libs/dolphin/src/card/CARDOpen.c (CC0) y el asm del DOL, con lo que el DOL mete en línea y lo que llama, que
 * es donde tp no casa (las 2 «casi»): __CARDIsWritable lleva __CARDAccess en línea; __CARDIsReadable llama a __CARDAccess y lleva en
 * línea el resto de __CARDIsWritable; __CARDGetFileNo lleva en línea __CARDAccess y __CARDCompareFileName; CARDOpen lleva en línea
 * __CARDGetFileNo pero llama a __CARDAccess y a __CARDCompareFileName. El comportamiento es el de tp. */
#include "card_interno.h"

BOOL __CARDCompareFileName(CARDDir* ent, const char* fileName) {
    const char* entName = (const char*)ent + 0x08;
    char c1;
    char c2;
    int n = CARD_FILENAME_MAX;

    while (--n >= 0) {
        if ((c1 = *entName++) != (c2 = *fileName++)) return 0;
        else if (c2 == '\0') return 1;
    }
    if (*fileName == '\0') return 1;
    return 0;
}

/* ent pertenece al juego del disco (o el disco es «ninguno») */
static inline s32 card_access_inline(CARDControl* card, CARDDir* ent) {
    u32 diskID = card->diskID;

    if (ent->gameName[0] == 0xFF) return CARD_RESULT_NOFILE;
    if (diskID == CARD_DISKNONE_ADDR || (memcmp((u8*)ent + 0x00, DP(u8, diskID) + 0x00, 4) == 0 &&
                                         memcmp((u8*)ent + 0x04, DP(u8, diskID) + 0x04, 2) == 0))
        return CARD_RESULT_READY;
    return CARD_RESULT_NOPERM;
}

/* el resto de __CARDIsWritable tras __CARDAccess: los permisos «global» (0x20) y «compañía» (0x40) */
static inline s32 card_writable_resto(CARDControl* card, CARDDir* ent, u32 diskID, s32 result) {
    u8 perm;

    (void)card;
    if (result == CARD_RESULT_NOPERM) {
        perm = ent->permission & CARD_PERMMASK;
        if (perm & 0x20 && (memcmp((u8*)ent + 0x00, DP(u8, CARD_DISKNONE_ADDR) + 0x00, 4) == 0 &&
                            memcmp((u8*)ent + 0x04, DP(u8, CARD_DISKNONE_ADDR) + 0x04, 2) == 0))
            return CARD_RESULT_READY;
        else if (perm & 0x40 && (memcmp((u8*)ent + 0x00, DP(u8, CARD_DISKNONE_ADDR) + 0x00, 4) == 0 &&
                                 memcmp((u8*)ent + 0x04, DP(u8, diskID) + 0x04, 2) == 0))
            return CARD_RESULT_READY;
    }
    return result;
}

s32 __CARDAccess(CARDControl* card, CARDDir* ent) { return card_access_inline(card, ent); }

s32 __CARDIsWritable(CARDControl* card, CARDDir* ent) {
    u32 diskID = card->diskID;
    return card_writable_resto(card, ent, diskID, card_access_inline(card, ent));
}

s32 __CARDIsReadable(CARDControl* card, CARDDir* ent) {
    u32 diskID = card->diskID;
    s32 result = card_writable_resto(card, ent, diskID, __CARDAccess(card, ent));

    if (result == CARD_RESULT_NOPERM && (ent->permission & 0x4)) return CARD_RESULT_READY;
    return result;
}

/* *pfileNo en RAM de consola (big-endian) */
s32 __CARDGetFileNo(CARDControl* card, const char* fileName, s32* pfileNo) {
    CARDDir* dir;
    CARDDir* ent;
    s32 fileNo;
    s32 result;

    if (!card->attached) return CARD_RESULT_NOCARD;
    dir = __CARDGetDirBlock(card);
    for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
        ent = &dir[fileNo];
        result = card_access_inline(card, ent);
        if (result < 0) continue;
        {
            /* __CARDCompareFileName en línea */
            const char* entName = (const char*)ent + 0x08;
            const char* fn = fileName;
            char c1, c2;
            int n = CARD_FILENAME_MAX, igual = -1;

            while (--n >= 0) {
                if ((c1 = *entName++) != (c2 = *fn++)) { igual = 0; break; }
                else if (c2 == '\0') { igual = 1; break; }
            }
            if (igual < 0) igual = (*fn == '\0');
            if (igual) {
                ((gs32*)pfileNo)->v = fileNo;
                return CARD_RESULT_READY;
            }
        }
    }
    return CARD_RESULT_NOFILE;
}

s32 CARDOpen(s32 chan, const char* fileName, CARDFileInfo* fileInfo) {
    CARDControl* card = NULL;
    s32 fileNo = 0;
    s32 result;
    CARDDir* dir;
    CARDDir* ent;
    s32 i;

    fileInfo->chan = -1;
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    /* __CARDGetFileNo en línea (con llamadas a __CARDAccess y __CARDCompareFileName) */
    if (!card->attached) {
        result = CARD_RESULT_NOCARD;
    } else {
        dir = __CARDGetDirBlock(card);
        result = CARD_RESULT_NOFILE;
        for (i = 0; i < CARD_MAX_FILE; i++) {
            if (__CARDAccess(card, &dir[i]) < 0) continue;
            if (__CARDCompareFileName(&dir[i], fileName)) {
                fileNo = i;
                result = CARD_RESULT_READY;
                break;
            }
        }
    }
    if (result >= 0) {
        dir = __CARDGetDirBlock(card);
        ent = &dir[fileNo];
        if (!CARDIsValidBlockNo(card, ent->startBlock)) {
            result = CARD_RESULT_BROKEN;
        } else {
            fileInfo->chan = chan;
            fileInfo->fileNo = fileNo;
            fileInfo->offset = 0;
            fileInfo->iBlock = ent->startBlock;
        }
    }
    return __CARDPutControlBlock(card, result);
}

s32 CARDClose(CARDFileInfo* fileInfo) {
    CARDControl* card = NULL;
    s32 result;

    result = __CARDGetControlBlock(fileInfo->chan, &card);
    if (result < 0) return result;
    fileInfo->chan = -1;
    return __CARDPutControlBlock(card, CARD_RESULT_READY);
}

BOOL __CARDIsOpened(CARDControl* card, s32 fileNo) {
    (void)card, (void)fileNo;
    return 0;
}
