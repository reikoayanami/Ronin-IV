/* RKO (15/11/26 14:27) — T8.4 (A): CARDRdwr.c del SDK (0x8017C034-0x8017C2DC: lecturas por segmentos de 512 B y escrituras por
 * páginas) en C del port, desde zeldaret/tp libs/dolphin/src/card/CARDRdwr.c (CC0) y el asm del DOL. */
#include "card_interno.h"

void BlockReadCallback_8017C034(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;

    card = card_block(chan);
    if (result >= 0) {
        card->xferred += 0x200;
        card->addr += 0x200;
        card->buffer += 0x200;
        if (--card->repeat > 0) {
            result = __CARDReadSegment(chan, BlockReadCallback_8017C034);
            if (result >= 0) return;
        }
    }
    if (!card->apiCallback) __CARDPutControlBlock(card, result);
    callback = card->xferCallback;
    if (callback) {
        card->xferCallback = 0;
        CARD_CB(callback)(chan, result);
    }
}

s32 __CARDRead(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback) {
    CARDControl* card = NULL;

    card = card_block(chan);
    if (card->attached == 0) return CARD_RESULT_NOCARD;
    CARD_CB_SET(card->xferCallback, callback);
    card->repeat = (s32)((u32)length / 512u);
    card->addr = addr;
    card->buffer = GADDR(dst);
    return __CARDReadSegment(chan, BlockReadCallback_8017C034);
}

void BlockWriteCallback_8017C174(s32 chan, s32 result) {
    CARDControl* card = NULL;
    u32 callback;

    card = card_block(chan);
    if (result >= 0) {
        card->xferred += card->pageSize;
        card->addr += card->pageSize;
        card->buffer += card->pageSize;
        if (--card->repeat > 0) {
            result = __CARDWritePage(chan, BlockWriteCallback_8017C174);
            if (result >= 0) return;
        }
    }
    if (!card->apiCallback) __CARDPutControlBlock(card, result);
    callback = card->xferCallback;
    if (callback) {
        card->xferCallback = 0;
        CARD_CB(callback)(chan, result);
    }
}

s32 __CARDWrite(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback) {
    CARDControl* card = NULL;

    card = card_block(chan);
    if (card->attached == 0) return CARD_RESULT_NOCARD;
    CARD_CB_SET(card->xferCallback, callback);
    card->repeat = PPC_DIVW(length, (s32)card->pageSize);
    card->addr = addr;
    card->buffer = GADDR(dst);
    return __CARDWritePage(chan, BlockWriteCallback_8017C174);
}

s32 CARDGetXferredBytes(s32 chan) { return card_block(chan)->xferred; }
