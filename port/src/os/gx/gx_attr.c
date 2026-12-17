/* RKO (23/10/26 21:05) — T7.8: descripción y formato de los vértices (VCD/VAT), arrays, coordenadas de textura
 * (GXAttr.c del SDK, libs/dolphin/src/gx/GXAttr.c). Partido de port/src/os/gx.c sin cambiar nada del comportamiento:
 * las funciones de gx.c cuya homóloga está en GXAttr.c, en el orden de gx.c y con sus comentarios. Lo compartido
 * (__GXData, ayudantes, prototipos entre ficheros) está en gx_interno.h. */
#include "gx_interno.h"

/* RKO (23/10/26 21:25) — T7.8 (P2): las funciones de este fichero escriben su FIFO como el asm de GXAttr.c del DOL
 * (libs/dolphin/src/gx/GXAttr.c: mismas órdenes, orden, tamaños y valores) por include/guest/gxfifo.h y los gxi_write_*
 * de gx_interno.h, y dejan en __GXData lo mismo que el SDK. Validado con ppcdiff --fifo (docs/ppcdiff.md, «T7.8»). */

/* RKO (27/09/26 10:54) — T5.24: invalidaciones de caché de GX que piden los cargadores de HSD (sin efecto sin render)
 * RKO (23/10/26 21:25) — T7.8 (P2): la orden 0x48 (invalidar la caché de vértices) */
void GXInvalidateVtxCache(void) { gxfifo_u8(0x48); }

/* C real: vcdLo/vcdHi a 0 (con POS = DIRECT), sin normales y dirtyState |= 8 */
void GXClearVtxDesc(void) {
    gu32* lo = gxd32(GXD_VCDLO);

    lo->v = 0;
    lo->v = gx_field(lo->v, 9, 2, 1);
    gxd32(GXD_VCDHI)->v = 0;
    *gxd8(GXD_HASNRMS) = 0;
    *gxd8(GXD_HASBINRMS) = 0;
    gx_dirty(0x8);
}

/* C real: solo toca __GXData (vcdLo/vcdHi, normales) y dirtyState |= 8. attr sin signo (cmplwi 0x19): fuera de rango y
 * 21-24 no cambian nada. */
void GXSetVtxDesc(int attr, int type) {
    u32 a = (u32)attr, t = (u32)type;

    switch (a) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: /* PNMTXIDX, TEX0MTXIDX…TEX7MTXIDX */
        gx_ins(gxd() + GXD_VCDLO, a, 1, t);
        break;
    case 9: /* POS */
        gx_ins(gxd() + GXD_VCDLO, 9, 2, t);
        break;
    case 10: /* NRM */
        if (type != 0) {
            *gxd8(GXD_HASNRMS) = 1;
            *gxd8(GXD_HASBINRMS) = 0;
            gxd32(GXD_NRMTYPE)->v = t;
        } else {
            *gxd8(GXD_HASNRMS) = 0;
        }
        break;
    case 25: /* NBT */
        if (type != 0) {
            *gxd8(GXD_HASBINRMS) = 1;
            *gxd8(GXD_HASNRMS) = 0;
            gxd32(GXD_NRMTYPE)->v = t;
        } else {
            *gxd8(GXD_HASBINRMS) = 0;
        }
        break;
    case 11: /* CLR0 */
        gx_ins(gxd() + GXD_VCDLO, 13, 2, t);
        break;
    case 12: /* CLR1 */
        gx_ins(gxd() + GXD_VCDLO, 15, 2, t);
        break;
    case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: /* TEX0…TEX7 */
        gx_ins(gxd() + GXD_VCDHI, (a - 13) * 2, 2, t);
        break;
    default:
        break;
    }
    if (*gxd8(GXD_HASNRMS) != 0 || *gxd8(GXD_HASBINRMS) != 0)
        gx_ins(gxd() + GXD_VCDLO, 11, 2, gxd32(GXD_NRMTYPE)->v);
    else
        gx_ins(gxd() + GXD_VCDLO, 11, 2, 0);
    gx_dirty(0x8);
}

/* RKO (23/10/26 21:25) — T7.8 (P2): SETVAT del SDK, compartido por GXSetVtxAttrFmt y GXSetVtxAttrFmtv: los campos de attr
 * en vatA/vatB/vatC (direcciones de consola de las palabras del formato). attr - 9 sin signo (cmplwi 0x10): fuera de
 * rango y 21-24 no cambian nada. */
static void gxa_setvat(u32 va, u32 vb, u32 vc, u32 attr, u32 c, u32 t, u32 f) {
    switch (attr - 9) {
    case 0: /* POS */
        gx_ins(va, 0, 1, c);
        gx_ins(va, 1, 3, t);
        gx_ins(va, 4, 5, f);
        break;
    case 1:  /* NRM */
    case 16: /* NBT */
        gx_ins(va, 10, 3, t);
        if (c == 2) {
            gx_ins(va, 9, 1, 1);
            gx_ins(va, 31, 1, 1);
        } else {
            gx_ins(va, 9, 1, c);
            gx_ins(va, 31, 1, 0);
        }
        break;
    case 2: /* CLR0 */
        gx_ins(va, 13, 1, c);
        gx_ins(va, 14, 3, t);
        break;
    case 3: /* CLR1 */
        gx_ins(va, 17, 1, c);
        gx_ins(va, 18, 3, t);
        break;
    case 4: /* TEX0 */
        gx_ins(va, 21, 1, c);
        gx_ins(va, 22, 3, t);
        gx_ins(va, 25, 5, f);
        break;
    case 5: /* TEX1 */
        gx_ins(vb, 0, 1, c);
        gx_ins(vb, 1, 3, t);
        gx_ins(vb, 4, 5, f);
        break;
    case 6: /* TEX2 */
        gx_ins(vb, 9, 1, c);
        gx_ins(vb, 10, 3, t);
        gx_ins(vb, 13, 5, f);
        break;
    case 7: /* TEX3 */
        gx_ins(vb, 18, 1, c);
        gx_ins(vb, 19, 3, t);
        gx_ins(vb, 22, 5, f);
        break;
    case 8: /* TEX4 */
        gx_ins(vb, 27, 1, c);
        gx_ins(vb, 28, 3, t);
        gx_ins(vc, 0, 5, f);
        break;
    case 9: /* TEX5 */
        gx_ins(vc, 5, 1, c);
        gx_ins(vc, 6, 3, t);
        gx_ins(vc, 9, 5, f);
        break;
    case 10: /* TEX6 */
        gx_ins(vc, 14, 1, c);
        gx_ins(vc, 15, 3, t);
        gx_ins(vc, 18, 5, f);
        break;
    case 11: /* TEX7 */
        gx_ins(vc, 23, 1, c);
        gx_ins(vc, 24, 3, t);
        gx_ins(vc, 27, 5, f);
        break;
    default:
        break;
    }
}

/* dirtyState |= 0x10 y dirtyVAT |= 1 << vtxfmt (slw de vtxfmt & 0xFF, en un byte) */
static void gxa_vat_dirty(int vtxfmt) {
    u8* dv;

    gx_dirty(0x10);
    dv = gxd8(GXD_DIRTYVAT);
    *dv = (u8)(*dv | (u8)PPC_SLW(1, (u32)vtxfmt & 0xFF));
}

/* C real: vatA/vatB/vatC[vtxfmt], dirtyState |= 0x10 y dirtyVAT |= 1 << vtxfmt (slw, en un byte). attr - 9 sin signo
 * (cmplwi 0x10): fuera de rango y 21-24 solo marcan sucio. (RKO 23/10/26 21:25 — T7.8 (P2): el switch pasa a gxa_setvat.) */
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac) {
    u32 base = gxd() + ((u32)vtxfmt << 2);

    gxa_setvat(base + GXD_VATA, base + GXD_VATB, base + GXD_VATC, (u32)attr, (u32)cnt, (u32)type, frac);
    gxa_vat_dirty(vtxfmt);
}

/* RKO (23/10/26 21:25) — T7.8 (P2): GXSetVtxAttrFmtv (80182234, era UNIMPL): recorre la lista de GXVtxAttrFmtList de
 * consola (0x10 B: attr u32, cnt u32, type u32 y frac u8 en +0xC) hasta attr == 0xFF (GX_VA_NULL) con SETVAT en el formato
 * vtxfmt, y marca sucio como GXSetVtxAttrFmt. Sin FIFO (la manda __GXSetVAT). La lista se lee por su puntero, sin DP:
 * puede estar en la pila del host (un array local de un llamador en C), como las matrices de GXLoadPosMtxImm. */
void GXSetVtxAttrFmtv(int vtxfmt, const void* list) {
    u32 base = gxd() + ((u32)vtxfmt << 2);
    const u8* l = (const u8*)list;

    for (; ((const gu32*)l)->v != 0xFF; l += 0x10)
        gxa_setvat(base + GXD_VATA, base + GXD_VATB, base + GXD_VATC, ((const gu32*)l)->v, ((const gu32*)(l + 4))->v,
                   ((const gu32*)(l + 8))->v, l[0xC]);
    gxa_vat_dirty(vtxfmt);
}

/* RKO (23/10/26 21:25) — T7.8 (P2): GXSetArray, antes un shim nulo. Con attr == 25 (NBT, cmpwi) usa el de NRM (10);
 * cpAttr = attr - 9: CP 0xA0 | cpAttr con la dirección física (base & 0x3FFFFFFF) y CP 0xB0 | cpAttr con el paso (u8).
 * El byte del registro es (cpAttr | 0xA0) & 0xFF, como el stb del asm. */
void GXSetArray(s32 attr, void* base, u8 stride) {
    u32 cp = (attr == 25 ? 10u : (u32)attr) - 9;

    gxi_write_cp_reg((u8)(cp | 0xA0), GA_RAW(base) & 0x3FFFFFFFu);
    gxi_write_cp_reg((u8)(cp | 0xB0), stride);
}

/* cntlzw (32 con 0) */
static inline u32 gxa_cntlzw(u32 x) { return x ? (u32)__builtin_clz(x) : 32u; }

/* __GXSetVCD (fn_80181DC0): CP 0x50 con vcdLo y CP 0x60 con vcdHi; después __GXXfVtxSpecs (en línea): XF 0x1008 con
 * colores = (33 - cntlzw((vcdLo >> 13) & 0xF)) / 2, normales = 2 si hasBiNrms, 1 si hasNrms, 0 si no, en los bits 2-3, y
 * texturas = (33 - cntlzw(vcdHi & 0xFFFF)) / 2 en los bits 4-...; bpSentNot = 1.
 * RKO (23/10/26 21:25) — T7.8 (P2): antes solo bpSentNot = 1. */
void guest___GXSetVCD(void) {
    u32 g = gxd(), nrm, cols, tex;

    gxi_write_cp_reg(0x50, DP(gu32, g + GXD_VCDLO)->v);
    gxi_write_cp_reg(0x60, DP(gu32, g + GXD_VCDHI)->v);
    nrm = *gxd8(GXD_HASBINRMS) != 0 ? 2 : *gxd8(GXD_HASNRMS) != 0 ? 1 : 0;
    cols = (33 - gxa_cntlzw((DP(gu32, g + GXD_VCDLO)->v >> 13) & 0xF)) >> 1;
    tex = (33 - gxa_cntlzw(DP(gu32, g + GXD_VCDHI)->v & 0xFFFF)) >> 1;
    gxi_write_xf_reg(0x08, cols | (nrm << 2) | (tex << 4));
    gxd16(GXD_BPSENTNOT)->v = 1;
}

/* __GXSetVAT (fn_801824B4): por cada bit i de dirtyVAT (do-while: al menos una vuelta), CP 0x70|i, 0x80|i y 0x90|i con
 * vatA/vatB/vatC[i]; dirtyVAT = 0.
 * RKO (23/10/26 21:25) — T7.8 (P2): antes solo dirtyVAT = 0. */
void guest___GXSetVAT(void) {
    u32 g = gxd(), dirty = *gxd8(GXD_DIRTYVAT), i = 0;

    do {
        if (dirty & 1) {
            gxi_write_cp_reg((u8)(i | 0x70), DP(gu32, g + GXD_VATA + (i << 2))->v);
            gxi_write_cp_reg((u8)(i | 0x80), DP(gu32, g + GXD_VATB + (i << 2))->v);
            gxi_write_cp_reg((u8)(i | 0x90), DP(gu32, g + GXD_VATC + (i << 2))->v);
        }
        dirty >>= 1;
        i++;
    } while (dirty != 0);
    *gxd8(GXD_DIRTYVAT) = 0;
}

/* __GXCalculateVLim (fn_80181E7C): con vNum != 0, vLim = bytes por vértice según vcdLo/vcdHi y vatA[0] (tablas
 * tbl1/tbl2/tbl3 del DOL, 4 B cada una) */
void guest___GXCalculateVLim(void) {
    u32 g = gxd(), vcd, vat, hi, n, i;
    const u32 tbl1 = DV_ADDR_gsym_80276B20, tbl2 = DV_ADDR_gsym_80276B24, tbl3 = DV_ADDR_gsym_80276B28;

    if (DP(gu16, g + GXD_VNUM)->v == 0) return;
    vcd = DP(gu32, g + GXD_VCDLO)->v;
    vat = DP(gu32, g + GXD_VATA)->v;
    hi = DP(gu32, g + GXD_VCDHI)->v;
    n = 0;
    for (i = 0; i <= 8; i++) n += (vcd >> i) & 1; /* índices de matriz */
    n += *DP(u8, tbl3 + ((vcd >> 9) & 3));
    n += *DP(u8, tbl3 + ((vcd >> 11) & 3)) * (((vat >> 9) & 1) == 1 ? 3u : 1u);
    n += *DP(u8, tbl1 + ((vcd >> 13) & 3));
    n += *DP(u8, tbl1 + ((vcd >> 15) & 3));
    for (i = 0; i < 16; i += 2) n += *DP(u8, tbl2 + ((hi >> i) & 3));
    DP(gu16, g + GXD_VLIM)->v = (u16)n;
}

/* C real: genMode (cuenta de 4 bits) y dirtyState |= 4; el XF 0x103F va a la FIFO
 * RKO (23/10/26 21:25) — T7.8 (P2): y ya va (XF 0x103F = n, entre el genMode y el dirtyState, como el asm) */
void GXSetNumTexGens(u8 n) {
    gx_ins(gxd() + GXD_GENMODE, 0, 4, n);
    gxi_write_xf_reg(0x3F, n);
    gx_dirty(0x4);
}

/* C real: el registro de la coordenada (XF 0x1040+dst, 0x1050+dst) solo va a la FIFO, pero el índice de matriz de la
 * coordenada se guarda en matIdxA/matIdxB y __GXSetMatrixIndex(dst + 1) deja bpSentNot = 1. dst > 6 sin signo cae en el
 * campo de TEX7.
 * RKO (23/10/26 21:25) — T7.8 (P2): los dos registros XF ya van a la FIFO, calculados como el asm:
 *   - fila y forma por src (sin signo; > 20 o TEXCOORD0-6: fila 5, forma 0): POS 0, NRM 1, BINRM 3 y TANGENT 4 (forma 1);
 *     TEX0-7 → 5-12; COLOR0/1 → 2;
 *   - por func (con signo): 0 (MTX3x4) bit 1 = 1; 1 (MTX2x4) bit 1 = 0; 2-9 (BUMP) bits 4-6 = 1, 12-14 = src - 12 y 15-17
 *     = func - 2; 10 (SRTG) bits 4-6 = 2 con COLOR0 (src == 19) o 3, y fila 2; con todos, bit 2 = forma y bits 7-11 =
 *     fila; func < 0 o > 10: registro 0;
 *   - XF 0x1040 + dst con ese registro y XF 0x1050 + dst con (pt_mtx - 0x40) & 0x3F y normalize (bit 0) en el bit 8. */
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx) {
    u32 g = gxd(), row = 5, form = 0, reg = 0;
    s32 fn = (s32)func;

    switch (src) {
    case 0: row = 0, form = 1; break;
    case 1: row = 1, form = 1; break;
    case 2: row = 3, form = 1; break;
    case 3: row = 4, form = 1; break;
    case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: row = src + 1; break;
    case 19: case 20: row = 2; break;
    default: break;
    }
    if (fn == 0 || fn == 1) {
        reg = (fn == 0 ? 0x2u : 0u) | (form << 2) | ((row & 0x1F) << 7);
    } else if (fn >= 2 && fn <= 9) {
        reg = (form << 2) | (1u << 4) | ((row & 0x1F) << 7) | (((src - 12) & 7) << 12) | (((func - 2) & 7) << 15);
    } else if (fn == 10) {
        reg = (form << 2) | ((src == 19 ? 2u : 3u) << 4) | (2u << 7);
    }
    gxfifo_u8(0x10);
    gxfifo_u32(dst + 0x1040);
    gxfifo_u32(reg);
    gxfifo_u8(0x10);
    gxfifo_u32(dst + 0x1050);
    gxfifo_u32(((pt_mtx - 0x40) & 0x3F) | ((u32)(normalize & 1) << 8));
    switch (dst) {
    case 0: gx_ins(g + GXD_MATIDXA, 6, 6, mtx); break;
    case 1: gx_ins(g + GXD_MATIDXA, 12, 6, mtx); break;
    case 2: gx_ins(g + GXD_MATIDXA, 18, 6, mtx); break;
    case 3: gx_ins(g + GXD_MATIDXA, 24, 6, mtx); break;
    case 4: gx_ins(g + GXD_MATIDXB, 0, 6, mtx); break;
    case 5: gx_ins(g + GXD_MATIDXB, 6, 6, mtx); break;
    case 6: gx_ins(g + GXD_MATIDXB, 12, 6, mtx); break;
    default: gx_ins(g + GXD_MATIDXB, 18, 6, mtx); break;
    }
    guest___GXSetMatrixIndex(dst + 1);
}
