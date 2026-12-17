/* RKO (27/09/26 15:19) — T5.37: estado de los fundidos de pantalla de los scripts (0x38 B, en lbl_802771B0), compartido por
 * game/fade.c (setters) y game/fade2.c (fade_background_task). */
#ifndef GAME_FADE_H
#define GAME_FADE_H
#include "game/game.h"

typedef struct DISC_STRUCT Fade {
    u32 flags;          /* 0x00 modo en curso (bits 0-6) */
    s32 unk4;           /* 0x04 */
    u32 unk8;           /* 0x08 máscara */
    s32 unkC;           /* 0x0C */
    s32 unk10;          /* 0x10 */
    s32 unk14;          /* 0x14 */
    s32 unk18;          /* 0x18 contador */
    s32 unk1C;          /* 0x1C duración */
    s32 unk20;          /* 0x20 contador */
    s32 unk24;          /* 0x24 duración */
    s32 unk28;          /* 0x28 color inicial */
    s32 unk2C;          /* 0x2C color final */
    s32 unk30;          /* 0x30 */
    s32 unk34;          /* 0x34 */
} Fade;
GMEM_ASSERT_SIZE(Fade, 0x38);

#endif
