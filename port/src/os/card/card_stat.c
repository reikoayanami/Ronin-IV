/* RKO (15/11/26 14:27) — T8.4 (A): CARDStat.c del SDK (0x8017FC2C-0x801800AC) en C del port, desde zeldaret/tp
 * libs/dolphin/src/card/CARDStat.c (CC0) y el asm del DOL. La hora de CARDSetStatus es la virtual del port. */
#include "card_interno.h"

void UpdateIconOffsets_8017FC2C(CARDDir* ent, CARDStat* stat) {
    u32 offset;
    BOOL iconTlut;
    int i;

    offset = ent->iconAddr;
    if (offset == 0xFFFFFFFFu) {
        stat->bannerFormat = 0;
        stat->iconFormat = 0;
        stat->iconSpeed = 0;
        offset = 0;
    }
    iconTlut = 0;
    switch (CARDGetBannerFormat(ent)) {
    case CARD_STAT_BANNER_C8:
        stat->offsetBanner = offset;
        offset += CARD_BANNER_WIDTH * CARD_BANNER_HEIGHT;
        stat->offsetBannerTlut = offset;
        offset += 2 * 256;
        break;
    case CARD_STAT_BANNER_RGB5A3:
        stat->offsetBanner = offset;
        offset += 2 * CARD_BANNER_WIDTH * CARD_BANNER_HEIGHT;
        stat->offsetBannerTlut = 0xFFFFFFFFu;
        break;
    default:
        stat->offsetBanner = 0xFFFFFFFFu;
        stat->offsetBannerTlut = 0xFFFFFFFFu;
        break;
    }
    for (i = 0; i < CARD_ICON_MAX; ++i) {
        switch (CARDGetIconFormat(ent, i)) {
        case CARD_STAT_ICON_C8:
            stat->offsetIcon[i] = offset;
            offset += CARD_ICON_WIDTH * CARD_ICON_HEIGHT;
            iconTlut = 1;
            break;
        case CARD_STAT_ICON_RGB5A3:
            stat->offsetIcon[i] = offset;
            offset += 2 * CARD_ICON_WIDTH * CARD_ICON_HEIGHT;
            break;
        default:
            stat->offsetIcon[i] = 0xFFFFFFFFu;
            break;
        }
    }
    if (iconTlut) {
        stat->offsetIconTlut = offset;
        offset += 2 * 256;
    } else {
        stat->offsetIconTlut = 0xFFFFFFFFu;
    }
    stat->offsetData = offset;
}

s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat* stat) {
    CARDControl* card = NULL;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo) return CARD_RESULT_FATAL_ERROR;
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    dir = __CARDGetDirBlock(card);
    ent = &dir[fileNo];
    result = __CARDIsReadable(card, ent);
    if (result >= 0) {
        memcpy((u8*)stat + 0x28, (u8*)ent + 0x00, 4); /* gameName */
        memcpy((u8*)stat + 0x2C, (u8*)ent + 0x04, 2); /* company */
        stat->length = (u32)ent->length * (u32)card->sectorSize;
        memcpy((u8*)stat + 0x00, (u8*)ent + 0x08, CARD_FILENAME_MAX);
        stat->time = ent->time;
        stat->bannerFormat = ent->bannerFormat;
        stat->iconAddr = ent->iconAddr;
        stat->iconFormat = ent->iconFormat;
        stat->iconSpeed = ent->iconSpeed;
        stat->commentAddr = ent->commentAddr;
        UpdateIconOffsets_8017FC2C(ent, stat);
    }
    return __CARDPutControlBlock(card, result);
}

s32 CARDSetStatusAsync(s32 chan, s32 fileNo, CARDStat* stat, CARDCallback callback) {
    CARDControl* card = NULL;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo || (stat->iconAddr != 0xFFFFFFFFu && CARD_READ_SIZE <= stat->iconAddr) ||
        (stat->commentAddr != 0xFFFFFFFFu &&
         CARD_SYSTEM_BLOCK_SIZE - CARD_COMMENT_SIZE < stat->commentAddr % CARD_SYSTEM_BLOCK_SIZE))
        return CARD_RESULT_FATAL_ERROR;
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    dir = __CARDGetDirBlock(card);
    ent = &dir[fileNo];
    result = __CARDIsWritable(card, ent);
    if (result < 0) return __CARDPutControlBlock(card, result);
    ent->bannerFormat = stat->bannerFormat;
    ent->iconAddr = stat->iconAddr;
    ent->iconFormat = stat->iconFormat;
    ent->iconSpeed = stat->iconSpeed;
    ent->commentAddr = stat->commentAddr;
    UpdateIconOffsets_8017FC2C(ent, stat);
    if (ent->iconAddr == 0xFFFFFFFFu) CARDSetIconSpeed(ent, 0, CARD_STAT_SPEED_FAST);
    ent->time = card_segundos();
    result = __CARDUpdateDir(chan, callback);
    if (result < 0) __CARDPutControlBlock(card, result);
    return result;
}
