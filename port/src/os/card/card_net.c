/* RKO (15/11/26 14:27) — T8.4 (A): CARDNet.c del SDK (0x801800AC-0x80180170: solo CARDGetSerialNo en el DOL) en C del port, desde
 * zeldaret/tp libs/dolphin/src/card/CARDNet.c (CC0) y el asm. __CARDVendorID (0xFFFF) y __CARDPermMask (0x1C) son datos del DOL. */
#include "card_interno.h"

/* la serie: el XOR de los 4 u64 big-endian de serial[0..31] de la cabecera; *serialNo en RAM de consola (big-endian) */
s32 CARDGetSerialNo(s32 chan, u64* serialNo) {
    CARDControl* card = NULL;
    s32 result;
    u8* id;
    u64 code;
    int i;

    if (!(0 <= chan && chan < 2)) return CARD_RESULT_FATAL_ERROR;
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    id = DP(u8, card->workArea);
    for (code = 0, i = 0; i < 4; ++i) code ^= ((CardU64*)(id + 8 * i))->v;
    ((CardU64*)serialNo)->v = code;
    return __CARDPutControlBlock(card, CARD_RESULT_READY);
}
