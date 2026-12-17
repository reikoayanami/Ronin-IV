/* RKO (09/10/26 18:12) — T5.56: sysdolphin/particle/psdisptev.c (0x801A61A0-0x801A69B4, G4NJDA; TU del mapa sin fuente hasta ahora, dtk enlazaba su asm extraído; sin parches de SCON4; decomp propio desde el asm de GNT4): estado del TEV de las partículas de HSD con caché en lbl_80277890 (psSetupTevCommon, psSetupTevInvalidState y psSetupTev; 3 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXSetNumTevStages();
void GXSetNumTexGens();
void GXSetTevAlphaIn();
void GXSetTevAlphaOp();
void GXSetTevColorIn();
void GXSetTevColorOp();
void GXSetTevOp();
void GXSetTevOrder();
void GXSetTevSwapMode();
extern u8 lbl_80277890[8];
void psSetupTevCommon();
void psSetupTevInvalidState();
void psSetupTev();

asm void psSetupTevCommon() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    li r4, 0x0
    stw r0, 0x14(r1)
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psSetupTevInvalidState() {
    nofralloc
    li r0, -0x1
    stw r0, lbl_80277890(r13)
    blr
}

asm void psSetupTev() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, 0x8010
    stw r0, 0x14(r1)
    addi r5, r4, 0x480
    lwz r6, 0x4(r3)
    lwz r0, lbl_80277890(r13)
    and r6, r6, r5
    cmplw r6, r0
    beq lbl_801A69A4
    cmpwi r6, 0x0
    stw r6, lbl_80277890(r13)
    beq lbl_801A64AC
    bge lbl_801A6390
    cmpw r6, r4
    beq lbl_801A6920
    bge lbl_801A6364
    lis r4, 0x8000
    addi r0, r4, 0x400
    cmpw r6, r0
    beq lbl_801A65BC
    bge lbl_801A6354
    addi r0, r4, 0x80
    cmpw r6, r0
    beq lbl_801A63F4
    bge lbl_801A69A4
    addi r0, r4, 0x1
    cmpw r6, r0
    bge lbl_801A69A4
    b lbl_801A640C
lbl_801A6354:
    addi r0, r4, 0x480
    cmpw r6, r0
    beq lbl_801A6504
    b lbl_801A69A4
lbl_801A6364:
    addi r0, r4, 0x400
    cmpw r6, r0
    beq lbl_801A6758
    bge lbl_801A6384
    addi r0, r4, 0x80
    cmpw r6, r0
    beq lbl_801A6908
    b lbl_801A69A4
lbl_801A6384:
    cmpw r6, r5
    beq lbl_801A67E0
    b lbl_801A69A4
lbl_801A6390:
    lis r4, 0x10
    cmpw r6, r4
    beq lbl_801A68B0
    bge lbl_801A63C4
    cmpwi r6, 0x400
    beq lbl_801A6644
    bge lbl_801A63B8
    cmpwi r6, 0x80
    beq lbl_801A6494
    b lbl_801A69A4
lbl_801A63B8:
    cmpwi r6, 0x480
    beq lbl_801A6644
    b lbl_801A69A4
lbl_801A63C4:
    addi r0, r4, 0x400
    cmpw r6, r0
    beq lbl_801A669C
    bge lbl_801A63E4
    addi r0, r4, 0x80
    cmpw r6, r0
    beq lbl_801A6898
    b lbl_801A69A4
lbl_801A63E4:
    addi r0, r4, 0x480
    cmpw r6, r0
    beq lbl_801A66D0
    b lbl_801A69A4
lbl_801A63F4:
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x4(r3)
    lwz r0, lbl_80277890(r13)
    rlwinm r0, r0, 0, 25, 23
    stw r0, lbl_80277890(r13)
lbl_801A640C:
    li r3, 0x2
    bl GXSetNumTevStages
    li r3, 0x0
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0xff
    li r5, 0xff
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0xf
    li r5, 0x6
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x3
    li r5, 0x7
    li r6, 0x7
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x1
    li r4, 0xf
    li r5, 0x2
    li r6, 0x0
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x1
    li r4, 0x7
    li r5, 0x1
    li r6, 0x0
    li r7, 0x7
    bl GXSetTevAlphaIn
    b lbl_801A69A4
lbl_801A6494:
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x4(r3)
    lwz r0, lbl_80277890(r13)
    rlwinm r0, r0, 0, 25, 23
    stw r0, lbl_80277890(r13)
lbl_801A64AC:
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0xff
    li r5, 0xff
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0x2
    li r5, 0xf
    li r6, 0xf
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x1
    li r5, 0x7
    li r6, 0x7
    li r7, 0x7
    bl GXSetTevAlphaIn
    b lbl_801A69A4
lbl_801A6504:
    li r3, 0x3
    bl GXSetNumTevStages
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0x4
    li r5, 0x2
    li r6, 0x8
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x2
    li r5, 0x1
    li r6, 0x4
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x1
    li r4, 0xf
    li r5, 0x6
    li r6, 0x0
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x1
    li r4, 0x7
    li r5, 0x3
    li r6, 0x0
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x2
    li r4, 0xf
    li r5, 0xa
    li r6, 0x0
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x2
    li r4, 0x0
    li r5, 0x7
    li r6, 0x7
    li r7, 0x7
    bl GXSetTevAlphaIn
    b lbl_801A69A4
lbl_801A65BC:
    li r3, 0x2
    bl GXSetNumTevStages
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0xf
    li r5, 0x6
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x3
    li r5, 0x7
    li r6, 0x7
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x1
    li r4, 0xf
    li r5, 0x8
    li r6, 0x0
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x1
    li r4, 0x7
    li r5, 0x4
    li r6, 0x0
    li r7, 0x7
    bl GXSetTevAlphaIn
    b lbl_801A69A4
lbl_801A6644:
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0x4
    li r5, 0x2
    li r6, 0x8
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x2
    li r5, 0x1
    li r6, 0x4
    li r7, 0x7
    bl GXSetTevAlphaIn
    b lbl_801A69A4
lbl_801A669C:
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0x0
    bl GXSetTevOp
    b lbl_801A69A4
lbl_801A66D0:
    li r3, 0x2
    bl GXSetNumTevStages
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0x4
    li r5, 0x2
    li r6, 0x8
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x2
    li r5, 0x1
    li r6, 0x4
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x1
    li r4, 0x0
    li r5, 0xf
    li r6, 0xf
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x1
    li r4, 0x7
    li r5, 0x5
    li r6, 0x0
    li r7, 0x7
    bl GXSetTevAlphaIn
    b lbl_801A69A4
lbl_801A6758:
    li r3, 0x2
    bl GXSetNumTevStages
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0xf
    li r5, 0x6
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x7
    li r5, 0x3
    li r6, 0x5
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x1
    li r4, 0xf
    li r5, 0x8
    li r6, 0x0
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x1
    li r4, 0x7
    li r5, 0x4
    li r6, 0x0
    li r7, 0x7
    bl GXSetTevAlphaIn
    b lbl_801A69A4
lbl_801A67E0:
    li r3, 0x3
    bl GXSetNumTevStages
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0x4
    li r5, 0x2
    li r6, 0x8
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x2
    li r5, 0x1
    li r6, 0x4
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x1
    li r4, 0xf
    li r5, 0x6
    li r6, 0x0
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x1
    li r4, 0x7
    li r5, 0x3
    li r6, 0x0
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x2
    li r4, 0xf
    li r5, 0xa
    li r6, 0x0
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x2
    li r4, 0x7
    li r5, 0x5
    li r6, 0x0
    li r7, 0x7
    bl GXSetTevAlphaIn
    b lbl_801A69A4
lbl_801A6898:
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x4(r3)
    lwz r0, lbl_80277890(r13)
    rlwinm r0, r0, 0, 25, 23
    stw r0, lbl_80277890(r13)
lbl_801A68B0:
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0xff
    li r5, 0xff
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0xa
    li r5, 0xf
    li r6, 0xf
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x5
    li r5, 0x7
    li r6, 0x7
    li r7, 0x7
    bl GXSetTevAlphaIn
    b lbl_801A69A4
lbl_801A6908:
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x4(r3)
    lwz r0, lbl_80277890(r13)
    rlwinm r0, r0, 0, 25, 23
    stw r0, lbl_80277890(r13)
lbl_801A6920:
    li r3, 0x2
    bl GXSetNumTevStages
    li r3, 0x0
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0xff
    li r5, 0xff
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0xf
    li r5, 0x6
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x7
    li r5, 0x3
    li r6, 0x5
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x1
    li r4, 0xf
    li r5, 0x2
    li r6, 0x0
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x1
    li r4, 0x7
    li r5, 0x1
    li r6, 0x0
    li r7, 0x7
    bl GXSetTevAlphaIn
lbl_801A69A4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (09/10/26 18:13) — T5.56: C del port de psdisptev.c, escrito desde el asm de GNT4 (nombres del mapa; nada sacado
 * de KAR). Las llamadas a GX van a los shims del port (port/src/os/gx.c), que guardan el estado en __GXData. Lo que
 * se reproduce es la lógica: qué etapas del TEV monta cada combinación de bits de la partícula y la caché
 * lbl_80277890, que evita repetirlo mientras las partículas seguidas de psDispParticles (psdisp.c) piden lo mismo. */
#include "sysdolphin/particle.h"

extern gu32 lbl_80277890;   /* caché: kind & PS_TEV_MASK de la última partícula; 0xFFFFFFFF = inválida */

void GXSetNumTevStages(u8 n);
void GXSetNumTexGens(u8 n);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevColorOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevAlphaOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevOp(u32 stage, u32 mode);
void GXSetTevSwapMode(u32 stage, u32 ras_sel, u32 tex_sel);

/* bits de kind (+0x04) que deciden el TEV: 0x400 = con textura (coordenada y mapa 0); 0x80 = la textura interpola
 * entre los registros 1 y 0 en vez de ir directa (solo cuenta con 0x400: sin ella se borra de la partícula);
 * 0x100000 = color y alfa del vértice; 0x80000000 = modular también por el registro 2 */
#define PS_TEV_MASK 0x80100480u

/* entradas de color (GXTevColorArg) y de alfa (GXTevAlphaArg) del TEV */
enum {
    PS_CC_CPREV = 0x0, PS_CC_C0 = 0x2, PS_CC_C1 = 0x4, PS_CC_C2 = 0x6, PS_CC_TEXC = 0x8, PS_CC_RASC = 0xA,
    PS_CC_ZERO = 0xF,
};
enum {
    PS_CA_APREV = 0x0, PS_CA_A0 = 0x1, PS_CA_A1 = 0x2, PS_CA_A2 = 0x3, PS_CA_TEXA = 0x4, PS_CA_RASA = 0x5,
    PS_CA_ZERO = 0x7,
};

/* etapas 0-2: orden con coordenada y mapa 0 y COLOR0A0, suma con clamp a PREV en color y alfa; después, las tres sin
 * intercambio de canales */
void psSetupTevCommon(void) {
    u32 st;

    for (st = 0; st < 3; st++) {
        GXSetTevOrder(st, 0, 0, 4);
        GXSetTevColorOp(st, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(st, 0, 0, 0, 1, 0);
    }
    for (st = 0; st < 3; st++) GXSetTevSwapMode(st, 0, 0);
}

/* la próxima psSetupTev vuelve a montar el TEV sea cual sea la partícula */
void psSetupTevInvalidState(void) { lbl_80277890.v = 0xFFFFFFFFu; }

/* número de etapas y de coordenadas; la etapa 0 con la textura 0 o sin textura (coordenada y mapa NULL), y COLOR0A0 */
static void ps_tev_begin(u8 nstages, u8 ntex) {
    GXSetNumTevStages(nstages);
    GXSetNumTexGens(ntex);
    if (ntex != 0) GXSetTevOrder(0, 0, 0, 4);
    else GXSetTevOrder(0, 0xFF, 0xFF, 4);
}

/* entradas de color (a, b, c, d) y de alfa de una etapa: d + (1 - c)·a + c·b */
static void ps_tev_in(u32 st, u32 ca, u32 cb, u32 cc, u32 cd, u32 aa, u32 ab, u32 ac, u32 ad) {
    GXSetTevColorIn(st, ca, cb, cc, cd);
    GXSetTevAlphaIn(st, aa, ab, ac, ad);
}

/* TEV de la partícula p según kind & PS_TEV_MASK (nada si es lo mismo que en la caché). Las 16 combinaciones tienen
 * caso; las de 0x80 sin 0x400 quitan antes ese bit de la partícula y de la caché (la siguiente ya no las cambia). */
void psSetupTev(HSD_Particle* p) {
    u32 k = p->kind & PS_TEV_MASK;

    if (k == lbl_80277890.v) return;
    lbl_80277890.v = k;
    if ((k & 0x480u) == 0x80u) {
        p->kind &= ~0x80u;
        lbl_80277890.v &= ~0x80u;
        k &= ~0x80u;
    }
    switch (k) {
    case 0:                     /* color y alfa del registro 0 */
        ps_tev_begin(1, 0);
        ps_tev_in(0, PS_CC_C0, PS_CC_ZERO, PS_CC_ZERO, PS_CC_ZERO, PS_CA_A0, PS_CA_ZERO, PS_CA_ZERO, PS_CA_ZERO);
        break;
    case 0x400:                 /* registros 1 → 0 por la textura */
    case 0x480:
        ps_tev_begin(1, 1);
        ps_tev_in(0, PS_CC_C1, PS_CC_C0, PS_CC_TEXC, PS_CC_ZERO, PS_CA_A1, PS_CA_A0, PS_CA_TEXA, PS_CA_ZERO);
        break;
    case 0x100000:              /* el vértice */
        ps_tev_begin(1, 0);
        ps_tev_in(0, PS_CC_RASC, PS_CC_ZERO, PS_CC_ZERO, PS_CC_ZERO, PS_CA_RASA, PS_CA_ZERO, PS_CA_ZERO, PS_CA_ZERO);
        break;
    case 0x100400:              /* textura × vértice (GX_MODULATE) */
        ps_tev_begin(1, 1);
        GXSetTevOp(0, 0);
        break;
    case 0x100480:              /* registros 1 → 0 por la textura; el alfa, × el del vértice */
        ps_tev_begin(2, 1);
        ps_tev_in(0, PS_CC_C1, PS_CC_C0, PS_CC_TEXC, PS_CC_ZERO, PS_CA_A1, PS_CA_A0, PS_CA_TEXA, PS_CA_ZERO);
        ps_tev_in(1, PS_CC_CPREV, PS_CC_ZERO, PS_CC_ZERO, PS_CC_ZERO, PS_CA_ZERO, PS_CA_RASA, PS_CA_APREV, PS_CA_ZERO);
        break;
    case 0x80000000:            /* registro 2 × color del vértice (alfa del 2); × registro 0 */
        ps_tev_begin(2, 0);
        ps_tev_in(0, PS_CC_ZERO, PS_CC_C2, PS_CC_RASC, PS_CC_ZERO, PS_CA_A2, PS_CA_ZERO, PS_CA_ZERO, PS_CA_ZERO);
        ps_tev_in(1, PS_CC_ZERO, PS_CC_C0, PS_CC_CPREV, PS_CC_ZERO, PS_CA_ZERO, PS_CA_A0, PS_CA_APREV, PS_CA_ZERO);
        break;
    case 0x80000400:            /* registro 2 × color del vértice (alfa del 2); × textura */
        ps_tev_begin(2, 1);
        ps_tev_in(0, PS_CC_ZERO, PS_CC_C2, PS_CC_RASC, PS_CC_ZERO, PS_CA_A2, PS_CA_ZERO, PS_CA_ZERO, PS_CA_ZERO);
        ps_tev_in(1, PS_CC_ZERO, PS_CC_TEXC, PS_CC_CPREV, PS_CC_ZERO, PS_CA_ZERO, PS_CA_TEXA, PS_CA_APREV, PS_CA_ZERO);
        break;
    case 0x80000480:            /* registros 1 → 0 por la textura; × registro 2; × color del vértice */
        ps_tev_begin(3, 1);
        ps_tev_in(0, PS_CC_C1, PS_CC_C0, PS_CC_TEXC, PS_CC_ZERO, PS_CA_A1, PS_CA_A0, PS_CA_TEXA, PS_CA_ZERO);
        ps_tev_in(1, PS_CC_ZERO, PS_CC_C2, PS_CC_CPREV, PS_CC_ZERO, PS_CA_ZERO, PS_CA_A2, PS_CA_APREV, PS_CA_ZERO);
        ps_tev_in(2, PS_CC_ZERO, PS_CC_RASC, PS_CC_CPREV, PS_CC_ZERO, PS_CA_APREV, PS_CA_ZERO, PS_CA_ZERO, PS_CA_ZERO);
        break;
    case 0x80100000:            /* registro 2 × el vértice; × registro 0 */
        ps_tev_begin(2, 0);
        ps_tev_in(0, PS_CC_ZERO, PS_CC_C2, PS_CC_RASC, PS_CC_ZERO, PS_CA_ZERO, PS_CA_A2, PS_CA_RASA, PS_CA_ZERO);
        ps_tev_in(1, PS_CC_ZERO, PS_CC_C0, PS_CC_CPREV, PS_CC_ZERO, PS_CA_ZERO, PS_CA_A0, PS_CA_APREV, PS_CA_ZERO);
        break;
    case 0x80100400:            /* registro 2 × el vértice; × textura */
        ps_tev_begin(2, 1);
        ps_tev_in(0, PS_CC_ZERO, PS_CC_C2, PS_CC_RASC, PS_CC_ZERO, PS_CA_ZERO, PS_CA_A2, PS_CA_RASA, PS_CA_ZERO);
        ps_tev_in(1, PS_CC_ZERO, PS_CC_TEXC, PS_CC_CPREV, PS_CC_ZERO, PS_CA_ZERO, PS_CA_TEXA, PS_CA_APREV, PS_CA_ZERO);
        break;
    case 0x80100480:            /* registros 1 → 0 por la textura; × registro 2; × el vértice */
        ps_tev_begin(3, 1);
        ps_tev_in(0, PS_CC_C1, PS_CC_C0, PS_CC_TEXC, PS_CC_ZERO, PS_CA_A1, PS_CA_A0, PS_CA_TEXA, PS_CA_ZERO);
        ps_tev_in(1, PS_CC_ZERO, PS_CC_C2, PS_CC_CPREV, PS_CC_ZERO, PS_CA_ZERO, PS_CA_A2, PS_CA_APREV, PS_CA_ZERO);
        ps_tev_in(2, PS_CC_ZERO, PS_CC_RASC, PS_CC_CPREV, PS_CC_ZERO, PS_CA_ZERO, PS_CA_RASA, PS_CA_APREV, PS_CA_ZERO);
        break;
    default:                    /* no hay: k solo tiene bits de PS_TEV_MASK */
        break;
    }
}
#endif
