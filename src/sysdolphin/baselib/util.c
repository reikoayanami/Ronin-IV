/* RKO (27/09/26 11:05) — T5.24: sysdolphin/baselib/util.c (0x801C71B0-0x801C737C, G4NJDA; decomp propio): utilidades
 * de HSD (color × color, n.º de bits a 1, índice → matriz de posición/normal de GX). C en el DOL. */
#include "sysdolphin/objalloc.h"

typedef struct HSD_Color {
    u8 r, g, b, a;
} HSD_Color;

extern char lbl_80276E00[7];     /* "util.c" */
extern char lbl_80276E08[2];     /* "0" */
void __assert(char* file, int line, char* cond);

void HSD_MulColor(HSD_Color* a, HSD_Color* b, HSD_Color* dst) {
    dst->r = (u32)(a->r * b->r) / 255;
    dst->g = (u32)(a->g * b->g) / 255;
    dst->b = (u32)(a->b * b->b) / 255;
    dst->a = (u32)(a->a * b->a) / 255;
}

s32 HSD_GetNbBits(u32 x) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 32; i++) {
        if (x & (1 << i)) {
            n++;
        }
    }
    return n;
}

u32 HSD_Index2PosNrmMtx(u32 i) {
    switch (i) {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 6;
    case 3:
        return 9;
    case 4:
        return 12;
    case 5:
        return 15;
    case 6:
        return 18;
    case 7:
        return 21;
    case 8:
        return 24;
    case 9:
        return 27;
    default:
        __assert(lbl_80276E00, 0x84, lbl_80276E08);
        return 0;
    }
}
