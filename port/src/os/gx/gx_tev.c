/* RKO (23/10/26 21:05) — T7.8: etapas del TEV (GXTev.c del SDK, libs/dolphin/src/gx/GXTev.c). Partido de
 * port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de gx.c cuya homóloga está en GXTev.c, en el
 * orden de gx.c y con sus comentarios. Lo compartido (__GXData, ayudantes, prototipos entre ficheros) está en
 * gx_interno.h. */
#include "gx_interno.h"

/* RKO (24/10/26 17:25) — T7.9 (P1): cada función escribe su FIFO como su homóloga de GXTev.c (GX_WRITE_RAS_REG = 0x61 +
 * la palabra, gxi_write_ras_reg; mismas órdenes, mismo orden, mismos valores y mismas condiciones que el asm, ppcdiff
 * --fifo) además de su estado sombra en __GXData (tevc/teva/tref/tevKsel, texmapId, tevTcEnab, genMode, bpSentNot y
 * dirtyState). GXSetAlphaCompare deja de ser nula; nuevas: GXSetZTexture (la llama __GXInitGX) y GXSetTevColorS10 (la
 * llama HSD_SetTevRegAll, tev2.c). Las 16 funciones de GXTev.c del DOL (0x801853B0-0x80185AD0, igual en G4NJDA y
 * SG4JDA) están todas aquí; GXSetTevClampMode no existe en el DOL. */

/* RKO (27/09/26 15:15) — T5.37: estado de GX que fija HSD cada frame (sin efecto hasta F7) */
/* RKO (24/10/26 18:45) — T7.9 (R): ya con efecto: desde T7.9 todo gx_tev.c escribe su FIFO. */
/* RKO (24/10/26 17:25) — T7.9 (P1): BP 0xF3 (prueba de alfa): ref0 bits 0-7, ref1 8-15, comp0 16-18, comp1 19-21 y op
 * 22-23; bpSentNot = 0. Sin sombra en __GXData. */
void GXSetAlphaCompare(int c0, u8 r0, int op, int c1, u8 r1) {
    u32 reg = 0xF3000000u;

    reg = gx_field(reg, 0, 8, r0);
    reg = gx_field(reg, 8, 8, r1);
    reg = gx_field(reg, 16, 3, (u32)c0);
    reg = gx_field(reg, 19, 3, (u32)c1);
    reg = gx_field(reg, 22, 2, (u32)op);
    gxi_write_ras_reg(reg);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* C real: tevc/teva[stage] = entradas de las tablas del DOL TEVCOpTableST0/ST1 y TEVAOpTableST0/ST1 (5 modos cada una,
 * etapa 0 aparte) conservando el byte alto (y el nibble bajo de teva: swap); a la FIFO y bpSentNot = 0. mode no se
 * comprueba (como el asm, que lee fuera de la tabla). */
/* RKO (24/10/26 17:25) — T7.9 (P1): los dos BP (tevc y luego teva) van a la FIFO antes de guardar cada uno, como el
 * asm. */
void GXSetTevOp(u32 stage, u32 mode) {
    const u32 tbl = DV_ADDR_TEVCOpTableST0_80217938;
    u32 ca, aa, g, p, c, a;

    if (stage == 0) {
        ca = tbl + (mode << 2);
        aa = ca + 0x28;
    } else {
        ca = tbl + (mode << 2) + 0x14;
        aa = tbl + (mode << 2) + 0x3C;
    }
    g = gxd();
    p = g + (stage << 2);
    c = DP(gu32, ca)->v;
    c = (DP(gu32, p + GXD_TEVC)->v & 0xFF000000u) | (c & 0x00FFFFFFu);
    gxi_write_ras_reg(c);
    DP(gu32, p + GXD_TEVC)->v = c;
    a = DP(gu32, p + GXD_TEVA)->v & 0xFF00000Fu;
    a |= DP(gu32, aa)->v & 0x00FFFFF0u;
    gxi_write_ras_reg(a);
    DP(gu32, p + GXD_TEVA)->v = a;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* RKO (02/10/26 19:49) — T5.49: GXSetTevColorOp / GXSetTevAlphaOp, C real sobre tevc[stage] (+0x130) / teva[stage] (+0x170):
 * bit 18 = op & 1; con op <= 1 (suma/resta), bits 20-21 = scale y 16-17 = bias; con op > 1 (comparaciones), bits
 * 20-21 = (op >> 1) & 3 y 16-17 = 3; bit 19 = clamp, bits 22-23 = out_reg. A la FIFO y bpSentNot = 0. */
/* RKO (24/10/26 17:25) — T7.9 (P1): con el BP en la FIFO antes de guardar el registro, como el asm. */
static void gx_tev_op(u32 base, u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg) {
    u32 g = gxd(), p = g + base + (stage << 2);
    u32 r = gx_field(DP(gu32, p)->v, 18, 1, (u32)op);

    if (op <= 1) {
        r = gx_field(r, 20, 2, scale);
        r = gx_field(r, 16, 2, bias);
    } else {
        r = gx_field(r, 20, 2, (u32)op >> 1);
        r = gx_field(r, 16, 2, 3);
    }
    r = gx_field(r, 19, 1, clamp);
    r = gx_field(r, 22, 2, out_reg);
    gxi_write_ras_reg(r);
    DP(gu32, p)->v = r;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}
void GXSetTevColorOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg) {
    gx_tev_op(GXD_TEVC, stage, op, bias, scale, clamp, out_reg);
}
void GXSetTevAlphaOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg) {
    gx_tev_op(GXD_TEVA, stage, op, bias, scale, clamp, out_reg);
}

/* RKO (02/10/26 19:49) — T5.49: GXSetTevKColorSel / GXSetTevKAlphaSel, C real sobre tevKsel[stage >> 1] (__GXData+0x1B0): etapa
 * impar → kcsel bits 14-18 / kasel bits 19-23; par → kcsel bits 4-8 / kasel bits 9-13. A la FIFO y bpSentNot = 0. */
/* RKO (24/10/26 17:25) — T7.9 (P1): el BP relee tevKsel[stage >> 1] ya guardado, como el asm. */
static void gx_tev_ksel(s32 stage, u32 sel, u32 sh_odd, u32 sh_even) {
    u32 g = gxd(), p = g + 0x1B0 + ((u32)(stage >> 1) << 2);

    gx_ins(p, (stage & 1) ? sh_odd : sh_even, 5, sel);
    gxi_write_ras_reg(DP(gu32, p)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}
void GXSetTevKColorSel(s32 stage, u32 sel) { gx_tev_ksel(stage, sel, 14, 4); }
void GXSetTevKAlphaSel(s32 stage, u32 sel) { gx_tev_ksel(stage, sel, 19, 9); }

/* C real: teva[stage] bits 0-1 (ras) y 2-3 (tex); a la FIFO y bpSentNot = 0 */
/* RKO (24/10/26 17:25) — T7.9 (P1): el BP relee teva[stage] ya guardado, como el asm. */
void GXSetTevSwapMode(u32 stage, u32 ras_sel, u32 tex_sel) {
    u32 g = gxd(), p = g + ((stage << 2) + GXD_TEVA);

    gx_ins(p, 0, 2, ras_sel);
    gx_ins(p, 2, 2, tex_sel);
    gxi_write_ras_reg(DP(gu32, p)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* C real: texmapId[stage], tevTcEnab, tref[stage / 2] (mitad según la paridad; color por la tabla c2r del DOL),
 * a la FIFO, bpSentNot = 0 y dirtyState |= 1. stage / 2 con signo (srawi + addze). */
/* RKO (24/10/26 17:25) — T7.9 (P1): el BP de tref[stage / 2] va a la FIFO tras guardar sus campos, como el asm. */
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color) {
    u32 g = gxd();
    u32 tr = g + (((u32)((s32)stage / 2) << 2) + GXD_TREF);
    u32 m = map & ~0x100u, tmap, rc, en;
    gu32* tc;

    DP(gu32, g + (stage << 2) + GXD_TEXMAPID)->v = map;
    tmap = m < 8 ? m : 0;
    if ((s32)coord >= 8) {
        tc = gxd32(GXD_TEVTCENAB);
        coord = 0;
        tc->v &= ~PPC_SLW(1, stage);
    } else {
        tc = gxd32(GXD_TEVTCENAB);
        tc->v |= PPC_SLW(1, stage);
    }
    if (stage & 1) {
        gx_ins(tr, 12, 3, tmap);
        gx_ins(tr, 15, 3, coord);
        rc = (s32)color == 0xFF ? 7 : DP(gu32, DV_ADDR_gsym_80217988 + (color << 2))->v;
        gx_ins(tr, 19, 3, rc);
        en = ((s32)map != 0xFF && !(map & 0x100)) ? 1 : 0;
        gx_ins(tr, 18, 1, en);
    } else {
        gx_ins(tr, 0, 3, tmap);
        gx_ins(tr, 3, 3, coord);
        rc = (s32)color == 0xFF ? 7 : DP(gu32, DV_ADDR_gsym_80217988 + (color << 2))->v;
        gx_ins(tr, 7, 3, rc);
        en = ((s32)map != 0xFF && !(map & 0x100)) ? 1 : 0;
        gx_ins(tr, 6, 1, en);
    }
    gxi_write_ras_reg(DP(gu32, tr)->v);
    g = gxd();
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
    DP(gu32, g + GXD_DIRTYSTATE)->v |= 0x1;
}

/* C real: genMode bits 10-13 = n - 1 y dirtyState |= 4 */
/* RKO (24/10/26 17:25) — T7.9 (P1): sin FIFO, como el SDK (el BP de genMode sale en el próximo __GXSetDirtyState). */
void GXSetNumTevStages(u8 n) {
    gx_ins(gxd() + GXD_GENMODE, 10, 4, (u32)n - 1);
    gx_dirty(0x4);
}

/* C real: tevc[stage] (+0x130) a = bits 12-15, b = 8-11, c = 4-7, d = 0-3; a la FIFO y bpSentNot = 0 */
/* RKO (24/10/26 17:25) — T7.9 (P1): con el BP antes de guardar el registro, como el asm (igual en GXSetTevAlphaIn). */
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d) {
    u32 g = gxd(), p = g + (stage << 2) + GXD_TEVC;
    u32 r = gx_field(DP(gu32, p)->v, 12, 4, a);

    r = gx_field(r, 8, 4, b);
    r = gx_field(r, 4, 4, c);
    r = gx_field(r, 0, 4, d);
    gxi_write_ras_reg(r);
    DP(gu32, p)->v = r;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* C real: teva[stage] (+0x170) a = bits 13-15, b = 10-12, c = 7-9, d = 4-6; a la FIFO y bpSentNot = 0 */
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d) {
    u32 g = gxd(), p = g + (stage << 2) + GXD_TEVA;
    u32 r = gx_field(DP(gu32, p)->v, 13, 3, a);

    r = gx_field(r, 10, 3, b);
    r = gx_field(r, 7, 3, c);
    r = gx_field(r, 4, 3, d);
    gxi_write_ras_reg(r);
    DP(gu32, p)->v = r;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* C real (mínimo): los registros de color del TEV (BP 0xE0 + 2·id y 0xE1 + 2·id: rojo/alfa y azul/verde) solo van a
 * la FIFO, sin sombra en __GXData; en RAM, bpSentNot = 0. El DOL pasa el GXColor por referencia; el port, por valor. */
/* RKO (24/10/26 17:25) — T7.9 (P1): ya van a la FIFO como en el asm (80185594): RA = rojo (bits 0-7) y alfa (12-19),
 * BG = azul y verde, en el orden RA, BG, BG, BG (el SDK y el asm escriben el BG tres veces; GXSetTevKColor, una). */
static u32 gx_rgba(GXColor c) { return (u32)c.r << 24 | (u32)c.g << 16 | (u32)c.b << 8 | c.a; }
void GXSetTevColor(u32 id, GXColor color) {
    u32 rgba = gx_rgba(color);
    u32 ra = (0xE0u + id * 2) << 24, bg = (0xE1u + id * 2) << 24;

    ra = gx_field(ra, 0, 8, rgba >> 24);
    ra = gx_field(ra, 12, 8, rgba & 0xFF);
    bg = gx_field(bg, 0, 8, (rgba >> 8) & 0xFF);
    bg = gx_field(bg, 12, 8, (rgba >> 16) & 0xFF);
    gxi_write_ras_reg(ra);
    gxi_write_ras_reg(bg);
    gxi_write_ras_reg(bg);
    gxi_write_ras_reg(bg);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* RKO (24/10/26 17:25) — T7.9 (P1): GXSetTevColorS10 (801855F4, nueva; la llama HSD_SetTevRegAll de tev2.c): como
 * GXSetTevColor con componentes s16 de 11 bits (rojo y alfa en RA, azul y verde en BG; RA, BG, BG, BG). El GXColorS10
 * (8 B, s16 r, g, b, a) va por referencia en el DOL (MWCC pasa un puntero a la copia) y aquí también: `color` apunta a
 * sus 8 bytes BE, como lo declara tev2.c. */
void GXSetTevColorS10(u32 id, const void* color) {
    const u8* c = (const u8*)color;
    u32 rg = (u32)c[0] << 24 | (u32)c[1] << 16 | (u32)c[2] << 8 | c[3];
    u32 ba = (u32)c[4] << 24 | (u32)c[5] << 16 | (u32)c[6] << 8 | c[7];
    u32 ra = (0xE0u + id * 2) << 24, bg = (0xE1u + id * 2) << 24;

    ra = gx_field(ra, 0, 11, (rg >> 16) & 0x7FF);
    ra = gx_field(ra, 12, 11, ba & 0x7FF);
    bg = gx_field(bg, 0, 11, (ba >> 16) & 0x7FF);
    bg = gx_field(bg, 12, 11, rg & 0x7FF);
    gxi_write_ras_reg(ra);
    gxi_write_ras_reg(bg);
    gxi_write_ras_reg(bg);
    gxi_write_ras_reg(bg);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* RKO (03/10/26 14:56) — T5.51: GXSetTevKColor (colores constantes del TEV: BP 0xE0 + 2·id y 0xE1 + 2·id con el bit de
 * registro K) como GXSetTevColor: solo FIFO, sin sombra en __GXData; en RAM, bpSentNot = 0. */
/* RKO (24/10/26 17:25) — T7.9 (P1): ya van a la FIFO (80185658): como GXSetTevColor con 8 en los bits 20-23 (registro
 * K) y solo RA y BG, una vez cada uno. */
void GXSetTevKColor(u32 id, GXColor color) {
    u32 rgba = gx_rgba(color);
    u32 ra = (0xE0u + id * 2) << 24, bg = (0xE1u + id * 2) << 24;

    ra = gx_field(ra, 0, 8, rgba >> 24);
    ra = gx_field(ra, 12, 8, rgba & 0xFF);
    ra = gx_field(ra, 20, 4, 8);
    bg = gx_field(bg, 0, 8, (rgba >> 8) & 0xFF);
    bg = gx_field(bg, 12, 8, (rgba >> 16) & 0xFF);
    bg = gx_field(bg, 20, 4, 8);
    gxi_write_ras_reg(ra);
    gxi_write_ras_reg(bg);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* RKO (04/10/26 09:42) — T5.53: tres funciones de estado de GX que el juego llama mucho (25, 17 y 15 sitios del DOL) y
 * que también usa __GXInitGX. Mismo criterio que T5.48; validadas con ppcdiff (--tu port/src/os/gx.c). */
/* C real: tabla de intercambio de canales table (0-3) en tevKsel[2·table] (rojo bits 0-1, verde 2-3) y
 * tevKsel[2·table + 1] (azul, alfa); a la FIFO y bpSentNot = 0 */
/* RKO (24/10/26 17:25) — T7.9 (P1): un BP por registro, cada uno tras guardar sus dos campos (el primero antes de tocar
 * el segundo), como el asm. */
void GXSetTevSwapModeTable(u32 table, u32 red, u32 green, u32 blue, u32 alpha) {
    u32 g = gxd(), k0 = g + GXD_TEVKSEL + (table << 3), k1 = g + GXD_TEVKSEL + (((table << 1) + 1) << 2);

    gx_ins(k0, 0, 2, red);
    gx_ins(k0, 2, 2, green);
    gxi_write_ras_reg(DP(gu32, k0)->v);
    gx_ins(k1, 0, 2, blue);
    gx_ins(k1, 2, 2, alpha);
    gxi_write_ras_reg(DP(gu32, k1)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* RKO (24/10/26 17:25) — T7.9 (P1): GXSetZTexture (80185880, nueva; la llama __GXInitGX): BP 0xF4 con el bias (24 bits)
 * y BP 0xF5 con el tipo (bits 0-1: Z8 = 0x11 → 0, Z16 = 0x13 → 1, Z24X8 = 0x16 → 2 y cualquier otro formato → 2; el
 * switch compara con signo) y op (bits 2-3); bpSentNot = 0. Sin sombra en __GXData. */
void GXSetZTexture(u32 op, u32 fmt, u32 bias) {
    u32 zenv0 = 0, zenv1 = 0, type;

    zenv0 = gx_field(zenv0, 0, 24, bias);
    zenv0 = gx_field(zenv0, 24, 8, 0xF4);
    switch ((s32)fmt) {
    case 0x11: type = 0; break; /* GX_TF_Z8 */
    case 0x13: type = 1; break; /* GX_TF_Z16 */
    case 0x16: type = 2; break; /* GX_TF_Z24X8 */
    default: type = 2; break;
    }
    zenv1 = gx_field(zenv1, 0, 2, type);
    zenv1 = gx_field(zenv1, 2, 2, op);
    zenv1 = gx_field(zenv1, 24, 8, 0xF5);
    gxi_write_ras_reg(zenv0);
    gxi_write_ras_reg(zenv1);
    gxd16(GXD_BPSENTNOT)->v = 0;
}
