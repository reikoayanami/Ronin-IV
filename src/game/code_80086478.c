/* RKO (16/10/26 18:06) — T5.68: game/code_80086478.c (0x80086478-0x800868B0, G4NJDA; el hueco entre d_put.c y gfx2d.c; decomp propio desde el asm de GNT4). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXInvalidateTexAll();
void GXSetNumTevStages();
void GXSetNumTexGens();
void GXSetTevAlphaIn();
void GXSetTevAlphaOp();
void GXSetTevColorIn();
void GXSetTevColorOp();
void GXSetTevColorS10();
void GXSetTevKAlphaSel();
void GXSetTevKColor();
void GXSetTevKColorSel();
void GXSetTevOrder();
void GXSetTevSwapMode();
void GXSetTevSwapModeTable();
void GXSetTexCoordGen2();
extern u8 lbl_802770F0[4];
extern const gf32 lbl_80279290;
extern const gf32 lbl_80279294;
extern const gf32 lbl_80279298;
extern const gf32 lbl_8027929C;
extern const gf32 lbl_802792A0;
extern const gf32 lbl_802792A4;
void fn_80086478();

asm void fn_80086478() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    li r3, 0x0
    li r4, 0x1
    stw r0, 0x24(r1)
    li r5, 0x4
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    li r3, 0x1
    li r4, 0x1
    li r5, 0x4
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    li r3, 0x2
    bl GXSetNumTexGens
    bl GXInvalidateTexAll
    li r3, 0x5
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0xff
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0xf
    li r5, 0x8
    li r6, 0xe
    li r7, 0x2
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x0
    li r4, 0x7
    li r5, 0x4
    li r6, 0x6
    li r7, 0x1
    bl GXSetTevAlphaIn
    li r3, 0x0
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x0
    li r4, 0xc
    bl GXSetTevKColorSel
    li r3, 0x0
    li r4, 0x1c
    bl GXSetTevKAlphaSel
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    bl GXSetTevSwapMode
    li r3, 0x1
    li r4, 0x1
    li r5, 0x1
    li r6, 0xff
    bl GXSetTevOrder
    li r3, 0x1
    li r4, 0xf
    li r5, 0x8
    li r6, 0xe
    li r7, 0x0
    bl GXSetTevColorIn
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x1
    li r4, 0x7
    li r5, 0x4
    li r6, 0x6
    li r7, 0x0
    bl GXSetTevAlphaIn
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x1
    li r4, 0xd
    bl GXSetTevKColorSel
    li r3, 0x1
    li r4, 0x1d
    bl GXSetTevKAlphaSel
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0xff
    bl GXSetTevOrder
    li r3, 0x2
    li r4, 0xf
    li r5, 0x8
    li r6, 0xe
    li r7, 0x0
    bl GXSetTevColorIn
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x2
    li r4, 0x7
    li r5, 0x4
    li r6, 0x6
    li r7, 0x0
    bl GXSetTevAlphaIn
    li r3, 0x2
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x2
    li r4, 0xe
    bl GXSetTevKColorSel
    li r3, 0x2
    li r4, 0x1e
    bl GXSetTevKAlphaSel
    li r3, 0x2
    li r4, 0x0
    li r5, 0x2
    bl GXSetTevSwapMode
    li r3, 0x3
    li r4, 0xff
    li r5, 0xff
    li r6, 0xff
    bl GXSetTevOrder
    li r3, 0x3
    li r4, 0x0
    li r5, 0x1
    li r6, 0xe
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x3
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x3
    li r4, 0x7
    li r5, 0x7
    li r6, 0x7
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x3
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x3
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    li r3, 0x3
    li r4, 0xf
    bl GXSetTevKColorSel
    li r3, 0x4
    li r4, 0xff
    li r5, 0xff
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x4
    li r4, 0xf
    li r5, 0x0
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x4
    li r4, 0x7
    li r5, 0x5
    li r6, 0x6
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    lwz r5, lbl_80279290(r2)
    addi r4, r1, 0x18
    lwz r0, lbl_80279294(r2)
    li r3, 0x1
    stw r5, 0x18(r1)
    stw r0, 0x1c(r1)
    bl GXSetTevColorS10
    lwz r0, lbl_80279298(r2)
    addi r4, r1, 0x14
    li r3, 0x0
    stw r0, 0x14(r1)
    bl GXSetTevKColor
    lwz r0, lbl_8027929C(r2)
    addi r4, r1, 0x10
    li r3, 0x1
    stw r0, 0x10(r1)
    bl GXSetTevKColor
    lwz r0, lbl_802792A0(r2)
    addi r4, r1, 0xc
    li r3, 0x2
    stw r0, 0xc(r1)
    bl GXSetTevKColor
    lwz r0, lbl_802792A4(r2)
    addi r4, r1, 0x8
    li r3, 0x3
    stw r0, 0x8(r1)
    bl GXSetTevKColor
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    li r6, 0x2
    li r7, 0x3
    bl GXSetTevSwapModeTable
    li r3, 0x1
    li r4, 0x0
    li r5, 0x3
    li r6, 0x3
    li r7, 0x3
    bl GXSetTevSwapModeTable
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0x3
    li r7, 0x0
    bl GXSetTevSwapModeTable
    lwz r0, lbl_802770F0(r13)
    ori r0, r0, 0x20
    stw r0, lbl_802770F0(r13)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (30/10/26 08:26) — T5.79 (P4): C del port de fn_80086478, desde el asm (la llama d_put.c): el TEV de 5 etapas de un dibujo con dos
 * texturas (dos coordenadas de textura con la matriz 0x3C, colores constantes K0-K3 de lbl_80279298-lbl_802792A4, el registro
 * 1 en s10 de lbl_80279290 y tres tablas de intercambio) y el bit 0x20 de lbl_802770F0 (estado de GX tocado). Los colores
 * pasan por una copia en la pila, como el asm (MWCC pasa los GXColor por referencia a una copia). */
#include <string.h>
#include "sysdolphin/initialize.h"

extern gu32 lbl_802770F0;
extern const u8 lbl_80279290[8];   /* GXColorS10 del registro 1 */
extern const u8 lbl_80279298[4];   /* K0 */
extern const u8 lbl_8027929C[4];   /* K1 */
extern const u8 lbl_802792A0[4];   /* K2 */
extern const u8 lbl_802792A4[4];   /* K3 */
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx);
void GXSetNumTexGens(u8 n);
void GXInvalidateTexAll(void);
void GXSetNumTevStages(u8 n);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevColorOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevKColorSel(s32 stage, u32 sel);
void GXSetTevKAlphaSel(s32 stage, u32 sel);
void GXSetTevSwapMode(u32 stage, u32 ras_sel, u32 tex_sel);
void GXSetTevColorS10(u32 id, const void* color);
void GXSetTevKColor(u32 id, GXColor color);
void GXSetTevSwapModeTable(u32 table, u32 red, u32 green, u32 blue, u32 alpha);
void fn_80086478(void);

static GXColor k80086478_color(const u8* c) {
    GXColor k;

    memcpy(&k, c, 4);
    return k;
}

void fn_80086478(void) {
    u8 s10[8];

    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(2);
    GXInvalidateTexAll();
    GXSetNumTevStages(5);
    /* etapa 0 */
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevColorIn(0, 0xF, 8, 0xE, 2);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevAlphaIn(0, 7, 4, 6, 1);
    GXSetTevAlphaOp(0, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(0, 0xC);
    GXSetTevKAlphaSel(0, 0x1C);
    GXSetTevSwapMode(0, 0, 1);
    /* etapa 1 */
    GXSetTevOrder(1, 1, 1, 0xFF);
    GXSetTevColorIn(1, 0xF, 8, 0xE, 0);
    GXSetTevColorOp(1, 0, 0, 1, 0, 0);
    GXSetTevAlphaIn(1, 7, 4, 6, 0);
    GXSetTevAlphaOp(1, 0, 0, 1, 0, 0);
    GXSetTevKColorSel(1, 0xD);
    GXSetTevKAlphaSel(1, 0x1D);
    GXSetTevSwapMode(1, 0, 0);
    /* etapa 2 */
    GXSetTevOrder(2, 0, 0, 0xFF);
    GXSetTevColorIn(2, 0xF, 8, 0xE, 0);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(2, 7, 4, 6, 0);
    GXSetTevAlphaOp(2, 1, 0, 0, 1, 0);
    GXSetTevKColorSel(2, 0xE);
    GXSetTevKAlphaSel(2, 0x1E);
    GXSetTevSwapMode(2, 0, 2);
    /* etapa 3 */
    GXSetTevOrder(3, 0xFF, 0xFF, 0xFF);
    GXSetTevColorIn(3, 0, 1, 0xE, 0xF);
    GXSetTevColorOp(3, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(3, 7, 7, 7, 7);
    GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(3, 0, 0);
    GXSetTevKColorSel(3, 0xF);
    /* etapa 4 */
    GXSetTevOrder(4, 0xFF, 0xFF, 4);
    GXSetTevColorIn(4, 0xF, 0, 0xA, 0xF);
    GXSetTevColorOp(4, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(4, 7, 5, 6, 7);
    GXSetTevAlphaOp(4, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(4, 0, 0);
    memcpy(s10, lbl_80279290, 8);
    GXSetTevColorS10(1, s10);
    GXSetTevKColor(0, k80086478_color(lbl_80279298));
    GXSetTevKColor(1, k80086478_color(lbl_8027929C));
    GXSetTevKColor(2, k80086478_color(lbl_802792A0));
    GXSetTevKColor(3, k80086478_color(lbl_802792A4));
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 3, 3, 3);
    GXSetTevSwapModeTable(2, 0, 0, 3, 0);
    lbl_802770F0.v = lbl_802770F0.v | 0x20;
}
#endif
