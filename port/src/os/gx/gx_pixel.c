/* RKO (23/10/26 21:05) — T7.8: niebla, mezcla, Z y formato de píxel (GXPixel.c del SDK, libs/dolphin/src/gx/GXPixel.c).
 * Partido de port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de gx.c cuya homóloga está en
 * GXPixel.c, en el orden de gx.c y con sus comentarios. Lo compartido (__GXData, ayudantes, prototipos entre ficheros)
 * está en gx_interno.h. */
/* RKO (23/10/26 21:24) — T7.8 (P1): cada función escribe su FIFO exactamente como el SDK (GXPixel.c casa en G4NJDA, así
 * que su C es el asm del DOL): las mismas órdenes BP (GX_WRITE_RAS_REG = gxi_write_ras_reg: 0x61 + la palabra), en el
 * mismo orden, con los mismos valores y condiciones, y el estado sombra de __GXData como el SDK. Los shims nulos de T5.37
 * (GXSetPixelFmt, GXSetFieldMode, GXSetZMode, GXSetColorUpdate y GXSetAlphaUpdate) pasan a C real, GXSetFog y
 * GXSetFogRangeAdj calculan y escriben sus registros, y se añade GXSetFieldMask (era UNIMPL). Validado con
 * ppcdiff --fifo (docs/ppcdiff.md, «T7.8»). */
#include "gx_interno.h"

/* RKO (27/09/26 15:15) — T5.37: estado de GX que fija HSD cada frame (sin efecto hasta F7) */
/* RKO (23/10/26 21:24) — T7.8: ya con efecto. GXSetPixelFmt: peCtrl (+0x1DC) = p2f[pix] en los bits 0-2 y z en los 3-5,
 * leyendo p2f$328 de la RAM de consola (gsym_802179B0, .data del SDK) como el asm, también con pix fuera de rango; si
 * peCtrl cambia, BP peCtrl, genMode bit 9 = (pix == 2) y dirtyState |= 4; con p2f[pix] == 4 (formatos YUV), cmode1 bits
 * 9-10 = pix - 4 con el id 0x42 y BP cmode1. bpSentNot = 0. */
void GXSetPixelFmt(int pix, int z) {
    u32 g = gxd(), old = DP(gu32, g + GXD_PECTRL)->v;
    u32 p2f = DV_ADDR_gsym_802179B0 + ((u32)pix << 2);

    gx_ins(g + GXD_PECTRL, 0, 3, DP(gu32, p2f)->v);
    gx_ins(g + GXD_PECTRL, 3, 3, (u32)z);
    if (old != DP(gu32, g + GXD_PECTRL)->v) {
        gxi_write_ras_reg(DP(gu32, g + GXD_PECTRL)->v);
        g = gxd();
        gx_ins(g + GXD_GENMODE, 9, 1, pix == 2);
        gx_dirty(0x4);
    }
    if (DP(gu32, p2f)->v == 4) {
        g = gxd();
        gx_ins(g + GXD_CMODE1, 9, 2, (u32)pix - 4);
        gx_ins(g + GXD_CMODE1, 24, 8, 0x42);
        gxi_write_ras_reg(DP(gu32, g + GXD_CMODE1)->v);
    }
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* RKO (23/10/26 21:24) — T7.8: GXSetFieldMode: lpSize (+0x7C) bit 22 = half y BP lpSize; luego, entre dos
 * __GXFlushTextureState (gx_bump.c), BP 0x68 con field en el byte bajo. No toca bpSentNot. */
void GXSetFieldMode(u8 field, u8 half) {
    u32 g = gxd();

    gx_ins(g + GXD_LPSIZE, 22, 1, half);
    gxi_write_ras_reg(DP(gu32, g + GXD_LPSIZE)->v);
    guest___GXFlushTextureState();
    gxi_write_ras_reg((u32)field | 0x68000000u);
    guest___GXFlushTextureState();
}

/* RKO (23/10/26 21:24) — T7.8: GXSetZMode: zmode (+0x1D8) = activar (bit 0), función (1-3) y escribir (4); BP zmode;
 * bpSentNot = 0. GXSetColorUpdate / GXSetAlphaUpdate: cmode0 (+0x1D0) bit 3 / bit 4; BP cmode0; bpSentNot = 0. */
void GXSetZMode(u8 enable, int func, u8 update) {
    u32 g = gxd(), r = DP(gu32, g + GXD_ZMODE)->v;

    r = gx_field(r, 0, 1, enable);
    r = gx_field(r, 1, 3, (u32)func);
    r = gx_field(r, 4, 1, update);
    gxi_write_ras_reg(r);
    DP(gu32, g + GXD_ZMODE)->v = r;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}
void GXSetColorUpdate(u8 on) {
    u32 g = gxd(), r = gx_field(DP(gu32, g + GXD_CMODE0)->v, 3, 1, on);

    gxi_write_ras_reg(r);
    DP(gu32, g + GXD_CMODE0)->v = r;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}
void GXSetAlphaUpdate(u8 on) {
    u32 g = gxd(), r = gx_field(DP(gu32, g + GXD_CMODE0)->v, 4, 1, on);

    gxi_write_ras_reg(r);
    DP(gu32, g + GXD_CMODE0)->v = r;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* RKO (02/10/26 14:19) — T5.47: GXSetFog (GXPixel.c del SDK). En la consola calcula A/B/C de la niebla y escribe cinco
 * registros BP (0xEE, 0xEF, 0xF0, 0xF1 y 0xF2) en la FIFO (0xCC008000); eso no tiene efecto en el port hasta F7. Lo
 * único que deja en memoria de consola es __GXData->bpSentNot (+0x2, u16) = 0, que solo leen otras funciones GX (en el
 * port, shims): se replica igual para que la RAM de consola quede como en el DOL. ppcdiff no puede compararla (el asm
 * falla al escribir en la FIFO). */
/* RKO (23/10/26 21:24) — T7.8: ya calcula y escribe los cinco BP como el asm (todo en simple, como fsubs/fmuls/fdivs;
 * las comparaciones de B_mant con 1.0 y 0.5 en doble, como lfd + fcmpo; el «/ 2.0f» del SDK sale fmuls por 0.5, igual
 * resultado). Ortográfica (type bit 3): a = (far − near)/(end − start), c = (start − near)/(end − start) y fog1 = fog2 = 0
 * (sin id, como el SDK). Perspectiva: A, B y C, B normalizada a [0.5, 1] con su exponente, b_m = 8388638·B_mant
 * (__cvt_fp2unsigned) y a = A / (f32)(1 << (B_expn + 1)) con el slw de PowerPC (0 si el desplazamiento pasa de 31) y la
 * conversión entera con signo del asm (0x4330…). El color llega como GXColor (el asm lo lee como u32 BE: r en el byte
 * alto). bpSentNot = 0. */
static u32 gx_f2u(f32 f) {
    u32 b;

    memcpy(&b, &f, 4);
    return b;
}

void GXSetFog(u32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color) {
    u32 fog0 = 0, fog1 = 0, fog2 = 0, fog3 = 0, fogclr = 0, proj = (type >> 3) & 1, fsel = type & 7;
    u32 a_hex, c_hex, rgba;
    f32 a, c;

    if (proj) {
        if (farz == nearz || endz == startz) {
            a = 0.0f;
            c = 0.0f;
        } else {
            f32 A = 1.0f / (endz - startz);

            a = A * (farz - nearz);
            c = A * (startz - nearz);
        }
    } else {
        f32 A, B, C;
        s32 B_expn = 0;

        if (farz == nearz || endz == startz) {
            A = 0.0f;
            B = 0.5f;
            C = 0.0f;
        } else {
            f32 fn = farz - nearz, es = endz - startz;

            B = farz / fn;
            C = startz / es;
            A = (farz * nearz) / (fn * es);
        }
        while ((f64)B > 1.0) {
            B = B * 0.5f;
            B_expn++;
        }
        while (B > 0.0f && (f64)B < 0.5) {
            B = B * 2.0f;
            B_expn--;
        }
        a = A / (f32)(s32)PPC_SLW(1, (u32)(B_expn + 1));
        fog1 = gx_field(fog1, 0, 24, PPC_FP2U((f64)(8.388638e6f * B)));
        fog1 = gx_field(fog1, 24, 8, 0xEF);
        fog2 = gx_field(fog2, 0, 5, (u32)(B_expn + 1));
        fog2 = gx_field(fog2, 24, 8, 0xF0);
        c = C;
    }
    a_hex = gx_f2u(a);
    c_hex = gx_f2u(c);
    fog0 = gx_field(fog0, 0, 11, (a_hex >> 12) & 0x7FF);
    fog0 = gx_field(fog0, 11, 8, (a_hex >> 23) & 0xFF);
    fog0 = gx_field(fog0, 19, 1, a_hex >> 31);
    fog0 = gx_field(fog0, 24, 8, 0xEE);
    fog3 = gx_field(fog3, 0, 11, (c_hex >> 12) & 0x7FF);
    fog3 = gx_field(fog3, 11, 8, (c_hex >> 23) & 0xFF);
    fog3 = gx_field(fog3, 19, 1, c_hex >> 31);
    fog3 = gx_field(fog3, 20, 1, proj);
    fog3 = gx_field(fog3, 21, 3, fsel);
    fog3 = gx_field(fog3, 24, 8, 0xF1);
    rgba = (u32)color.r << 24 | (u32)color.g << 16 | (u32)color.b << 8 | color.a;
    fogclr = gx_field(fogclr, 0, 24, rgba >> 8);
    fogclr = gx_field(fogclr, 24, 8, 0xF2);
    gxi_write_ras_reg(fog0);
    gxi_write_ras_reg(fog1);
    gxi_write_ras_reg(fog2);
    gxi_write_ras_reg(fog3);
    gxi_write_ras_reg(fogclr);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* C real: cmode0 (activar, lógica, resta, factores y op) a la FIFO y a __GXData; bpSentNot = 0 */
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op) {
    u32 g = gxd();
    u32 r = DP(gu32, g + GXD_CMODE0)->v;

    r = gx_field(r, 11, 1, type == 3);
    r = gx_field(r, 0, 1, (u32)type);
    r = gx_field(r, 1, 1, type == 2);
    r = gx_field(r, 12, 4, (u32)op);
    r = gx_field(r, 8, 3, (u32)src);
    r = gx_field(r, 5, 3, (u32)dst);
    gxi_write_ras_reg(r); /* T7.8 */
    DP(gu32, g + GXD_CMODE0)->v = r;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* C real: cmode0 bit 2; BP cmode0 (T7.8); bpSentNot = 0 */
void GXSetDither(u8 dither) {
    u32 g = gxd(), r = gx_field(DP(gu32, g + GXD_CMODE0)->v, 2, 1, dither);

    gxi_write_ras_reg(r);
    DP(gu32, g + GXD_CMODE0)->v = r;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* C real: cmode1 = alfa (bits 0-7) y activar (bit 8); BP cmode1 (T7.8); bpSentNot = 0 */
void GXSetDstAlpha(u8 enable, u8 alpha) {
    u32 g = gxd();
    u32 r = gx_field(DP(gu32, g + GXD_CMODE1)->v, 0, 8, alpha);

    r = gx_field(r, 8, 1, enable);
    gxi_write_ras_reg(r);
    DP(gu32, g + GXD_CMODE1)->v = r;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* RKO (23/10/26 21:24) — T7.8: GXSetFieldMask (era UNIMPL): BP 0x44 con even en el bit 0 y odd en el 1; sin sombra en
 * __GXData; bpSentNot = 0. */
void GXSetFieldMask(u8 odd_mask, u8 even_mask) {
    u32 r = 0;

    r = gx_field(r, 0, 1, even_mask);
    r = gx_field(r, 1, 1, odd_mask);
    r = gx_field(r, 24, 8, 0x44);
    gxi_write_ras_reg(r);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* C real: peCtrl bit 6; BP peCtrl (T7.8); bpSentNot = 0 */
void GXSetZCompLoc(u8 before_tex) {
    u32 g = gxd();

    gx_ins(g + GXD_PECTRL, 6, 1, before_tex);
    gxi_write_ras_reg(DP(gu32, g + GXD_PECTRL)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* C real (mínimo): con enable, las 10 entradas u16 de la tabla de ajuste por distancia van a la FIFO (BP 0xE9-0xED) y
 * siempre el centro (BP 0xE8); nada de eso tiene sombra en __GXData. En RAM, bpSentNot = 0. */
/* RKO (23/10/26 21:24) — T7.8: ya las escribe: con enable (u8), cinco BP 0xE9 + i con las entradas 2i (bits 0-11) y
 * 2i + 1 (12-23) de la tabla (u16 BE en la RAM de consola); siempre BP 0xE8 con center + 342 (10 bits) y enable en el
 * bit 10. */
void GXSetFogRangeAdj(u8 enable, u16 center, void* table) {
    u32 i, r;

    if (enable) {
        for (i = 0; i < 10; i += 2) {
            r = gx_field(0, 0, 12, ((gu16*)table)[i].v);
            r = gx_field(r, 12, 12, ((gu16*)table)[i + 1].v);
            r = gx_field(r, 24, 8, (i >> 1) + 0xE9);
            gxi_write_ras_reg(r);
        }
    }
    r = gx_field(0, 0, 10, (u32)center + 342);
    r = gx_field(r, 10, 1, enable);
    r = gx_field(r, 24, 8, 0xE8);
    gxi_write_ras_reg(r);
    gxd16(GXD_BPSENTNOT)->v = 0;
}
