/* RKO (23/10/26 21:05) — T7.8: copias EFB → XFB y EFB → textura (GXFrameBuf.c del SDK,
 * libs/dolphin/src/gx/GXFrameBuf.c). Partido de port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de
 * gx.c cuya homóloga está en GXFrameBuf.c, en el orden de gx.c y con sus comentarios. Lo compartido (__GXData,
 * ayudantes, prototipos entre ficheros) está en gx_interno.h. */
/* RKO (23/10/26 21:27) — T7.8 (P1): cada función escribe su FIFO exactamente como el SDK (GXFrameBuf.c casa en G4NJDA:
 * su C es el asm del DOL) y deja el estado sombra de __GXData como él. Los shims nulos de T5.14 (GXSetCopyFilter,
 * GXSetDispCopyGamma, GXSetCopyClamp, GXSetDispCopySrc/Dst/YScale, GXCopyDisp y GXSetCopyClear) pasan a C real;
 * GXCopyTex escribe ya sus BP; se añaden GXSetDispCopyFrame2Field y GXClearBoundingBox (eran UNIMPL). La copia en sí la
 * hará el backend (gxdec, BP 0x52); aquí solo se escriben las órdenes. Validado con ppcdiff --fifo (docs/ppcdiff.md,
 * «T7.8»). */
#include "gx_interno.h"
#include "os/gxfifo_entorno.h" /* RKO (24/10/26 19:23) — T7.10 (A1): gxfifo_copia_xfb, el límite de frame */

/* registros sombra de la copia EFB → XFB (GXData del SDK; los de la copia a textura están en gx_interno.h) */
enum {
    GXD_CPDISPSRC = 0x1E0,    /* BP 0x49: izquierda (bits 0-9), arriba (10-19) */
    GXD_CPDISPSIZE = 0x1E4,   /* BP 0x4A: ancho - 1, alto - 1 */
    GXD_CPDISPSTRIDE = 0x1E8, /* BP 0x4D: ancho·2 / 32 */
    GXD_CPDISP = 0x1EC,       /* BP 0x52: recorte, gamma, escala, borrar, frame2field… */
};

/* RKO (26/09/26 21:49) — T5.14: lo mínimo de GX para el ritmo de frame de HSD (video.c): GXDrawDone termina en el acto
 * y llama al callback; las copias EFB → XFB no hacen nada hasta F7.
 * RKO (23/10/26 22:32) — T7.8: las copias ya escriben su FIFO (BP 0x49-0x52) como el SDK; el dibujo lo hace el backend de imagen. */
/* RKO (23/10/26 21:27) — T7.8: GXSetCopyFilter: con aa, los cuatro BP 0x01-0x04 llevan las 12 posiciones de muestra
 * (4 bits cada coordenada, 6 por registro); sin aa, 0x0?666666. Luego BP 0x53/0x54 con los 7 coeficientes del filtro
 * vertical (6 bits) o, sin vf, 0, 0, 21, 22 | 21, 0, 0. bpSentNot = 0; sin sombra en __GXData. */
void GXSetCopyFilter(u8 aa, u8 sample[12][2], u8 vf, u8 vfilter[7]) {
    u32 ms[4], i, coeff0, coeff1;

    if (aa) {
        for (i = 0; i < 4; i++) {
            u32 r = 0, k = i * 3;

            r = gx_field(r, 0, 4, sample[k][0]);
            r = gx_field(r, 4, 4, sample[k][1]);
            r = gx_field(r, 8, 4, sample[k + 1][0]);
            r = gx_field(r, 12, 4, sample[k + 1][1]);
            r = gx_field(r, 16, 4, sample[k + 2][0]);
            r = gx_field(r, 20, 4, sample[k + 2][1]);
            ms[i] = gx_field(r, 24, 8, i + 1);
        }
    } else {
        ms[0] = 0x01666666;
        ms[1] = 0x02666666;
        ms[2] = 0x03666666;
        ms[3] = 0x04666666;
    }
    for (i = 0; i < 4; i++) gxi_write_ras_reg(ms[i]);
    coeff0 = gx_field(0, 24, 8, 0x53);
    coeff1 = gx_field(0, 24, 8, 0x54);
    if (vf) {
        coeff0 = gx_field(coeff0, 0, 6, vfilter[0]);
        coeff0 = gx_field(coeff0, 6, 6, vfilter[1]);
        coeff0 = gx_field(coeff0, 12, 6, vfilter[2]);
        coeff0 = gx_field(coeff0, 18, 6, vfilter[3]);
        coeff1 = gx_field(coeff1, 0, 6, vfilter[4]);
        coeff1 = gx_field(coeff1, 6, 6, vfilter[5]);
        coeff1 = gx_field(coeff1, 12, 6, vfilter[6]);
    } else {
        coeff0 = gx_field(coeff0, 0, 6, 0);
        coeff0 = gx_field(coeff0, 6, 6, 0);
        coeff0 = gx_field(coeff0, 12, 6, 21);
        coeff0 = gx_field(coeff0, 18, 6, 22);
        coeff1 = gx_field(coeff1, 0, 6, 21);
        coeff1 = gx_field(coeff1, 6, 6, 0);
        coeff1 = gx_field(coeff1, 12, 6, 0);
    }
    gxi_write_ras_reg(coeff0);
    gxi_write_ras_reg(coeff1);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* RKO (23/10/26 21:27) — T7.8: GXSetDispCopyGamma: cpDisp bits 7-8 = gamma (sin FIFO, la lleva GXCopyDisp) */
void GXSetDispCopyGamma(int gamma) { gx_ins(gxd() + GXD_CPDISP, 7, 2, (u32)gamma); }
/* GXSetCopyClear: más abajo, tras initialize.h (GXColor) */
/* RKO (23/10/26 21:27) — T7.8: GXSetCopyClamp: recorte arriba (clamp & 1) y abajo (clamp & 2) en los bits 0 y 1 de cpDisp
 * y de cpTex (+0x1FC), sin FIFO. */
void GXSetCopyClamp(int clamp) {
    u32 g = gxd(), t = ((u32)clamp & 1) == 1, b = ((u32)clamp & 2) == 2;

    gx_ins(g + GXD_CPDISP, 0, 1, t);
    gx_ins(g + GXD_CPDISP, 1, 1, b);
    gx_ins(g + GXD_CPTEX, 0, 1, t);
    gx_ins(g + GXD_CPTEX, 1, 1, b);
}
/* RKO (23/10/26 21:27) — T7.8: GXSetDispCopySrc: cpDispSrc (+0x1E0, BP 0x49) y cpDispSize (+0x1E4, BP 0x4A) desde 0 y
 * campo a campo, como GXSetTexCopySrc; sin FIFO. */
void GXSetDispCopySrc(u16 l, u16 t, u16 w, u16 h) {
    u32 g = gxd();

    DP(gu32, g + GXD_CPDISPSRC)->v = 0;
    gx_ins(g + GXD_CPDISPSRC, 0, 10, l);
    gx_ins(g + GXD_CPDISPSRC, 10, 10, t);
    gx_ins(g + GXD_CPDISPSRC, 24, 8, 0x49);
    DP(gu32, g + GXD_CPDISPSIZE)->v = 0;
    gx_ins(g + GXD_CPDISPSIZE, 0, 10, (u32)w - 1);
    gx_ins(g + GXD_CPDISPSIZE, 10, 10, (u32)h - 1);
    gx_ins(g + GXD_CPDISPSIZE, 24, 8, 0x4A);
}
/* RKO (23/10/26 21:27) — T7.8: GXSetDispCopyDst: cpDispStride (+0x1E8, BP 0x4D) = (u16)(w·2) >> 5; sin FIFO */
void GXSetDispCopyDst(u16 w, u16 h) {
    u32 g = gxd();

    (void)h;
    DP(gu32, g + GXD_CPDISPSTRIDE)->v = 0;
    gx_ins(g + GXD_CPDISPSTRIDE, 0, 10, (u32)(u16)(w * 2) >> 5);
    gx_ins(g + GXD_CPDISPSTRIDE, 24, 8, 0x4D);
}

/* RKO (23/10/26 21:27) — T7.8: __GXGetNumXfbLines del SDK (en el DOL, en línea en GXSetDispCopyYScale): líneas del XFB
 * para un alto de EFB y una escala iScale (8.8), con divwu (PPC_DIVWU) y el ajuste de las escalas entre 0x80 y 0x100;
 * como mucho 0x400. */
static u32 gx_num_xfb_lines(u32 efb_ht, u32 iscale) {
    u32 real = PPC_DIVWU((efb_ht - 1) * 0x100, iscale) + 1, d = iscale;

    if (d > 0x80 && d < 0x100) {
        while (d % 2 == 0) d /= 2;
        if (efb_ht % d == 0) real++;
    }
    if (real > 0x400) real = 0x400;
    return real;
}

/* RKO (23/10/26 21:27) — T7.8: GXSetDispCopyYScale: iScale = (u32)(256.0f / scale) & 0x1FF (fdivs y
 * __cvt_fp2unsigned), BP 0x4E con iScale; bpSentNot = 0; cpDisp bit 10 = (iScale != 256); devuelve las líneas del XFB
 * para el alto de cpDispSize. Antes devolvía scale·480: solo lo usa GXSetDispCopyDst, que no lo lee. */
u32 GXSetDispCopyYScale(f32 scale) {
    u32 is = PPC_FP2U((f64)(256.0f / scale)) & 0x1FF, g = gxd();

    gxi_write_ras_reg(gx_field(gx_field(0, 0, 9, is), 24, 8, 0x4E));
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
    gx_ins(g + GXD_CPDISP, 10, 1, is != 256);
    return gx_num_xfb_lines(((DP(gu32, g + GXD_CPDISPSIZE)->v >> 10) & 0x3FF) + 1, is);
}

/* RKO (23/10/26 21:27) — T7.8: GXCopyDisp (era shim nulo): con clear, BP zmode con comparar = 1 y función 7 (siempre) y
 * cmode0 sin mezcla ni lógica (sin guardarlos); si (clear o peCtrl con formato 3, Z) y peCtrl bit 6 (Z antes de
 * texturas), BP peCtrl con el bit 6 a 0; BP cpDispSrc, cpDispSize y cpDispStride; BP 0x4B con la dirección física / 32 (21
 * bits; el asm toma los bits 5-25 de dst); cpDisp bit 11 = clear, bit 14 = 1 y id 0x52, y BP cpDisp (la copia: el fin de
 * frame para el backend); con clear, BP zmode y cmode0 de nuevo; si se tocó, BP peCtrl. bpSentNot = 0. clear es u8
 * (clrlwi 24). dst no se lee: solo se codifica su dirección (GA_RAW, sin comprobar la ventana, como el asm). */
void GXCopyDisp(void* dst, int clear) {
    u32 g = gxd(), pe, cl = (u8)clear;
    int change = 0;

    if (cl) {
        gxi_write_ras_reg(gx_field(gx_field(DP(gu32, g + GXD_ZMODE)->v, 0, 1, 1), 1, 3, 7));
        gxi_write_ras_reg(gx_field(gx_field(DP(gu32, g + GXD_CMODE0)->v, 0, 1, 0), 1, 1, 0));
    }
    pe = DP(gu32, g + GXD_PECTRL)->v;
    if ((cl || (pe & 7) == 3) && ((pe >> 6) & 1) == 1) {
        change = 1;
        gxi_write_ras_reg(gx_field(pe, 6, 1, 0));
    }
    gxi_write_ras_reg(DP(gu32, g + GXD_CPDISPSRC)->v);
    gxi_write_ras_reg(DP(gu32, g + GXD_CPDISPSIZE)->v);
    gxi_write_ras_reg(DP(gu32, g + GXD_CPDISPSTRIDE)->v);
    gxi_write_ras_reg(gx_field(gx_field(0, 0, 21, (GA_RAW(dst) & 0x3FFFFFFFu) >> 5), 24, 8, 0x4B));
    gx_ins(g + GXD_CPDISP, 11, 1, cl);
    gx_ins(g + GXD_CPDISP, 14, 1, 1);
    gx_ins(g + GXD_CPDISP, 24, 8, 0x52);
    gxi_write_ras_reg(DP(gu32, g + GXD_CPDISP)->v);
    if (cl) {
        gxi_write_ras_reg(DP(gu32, g + GXD_ZMODE)->v);
        gxi_write_ras_reg(DP(gu32, g + GXD_CMODE0)->v);
    }
    if (change) gxi_write_ras_reg(DP(gu32, g + GXD_PECTRL)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
    /* RKO (24/10/26 19:23) — T7.10 (A1): límite de frame de la FIFO del port (SCON4_GXFIFO_LIMITE=copia,
     * os/gxfifo_entorno.h), con la cola que va tras el BP 0x52 (zmode y cmode0 con borrado, peCtrl si cambió). Solo lee:
     * ni FIFO ni RAM. */
    gxfifo_copia_xfb(DP(gu32, g + GXD_CPDISPSRC)->v, DP(gu32, g + GXD_CPDISPSIZE)->v, DP(gu32, g + GXD_CPDISPSTRIDE)->v,
                     (cl ? 10u : 0u) + (change ? 5u : 0u));
}

/* RKO (10/10/26 08:16) — T5.58: con la firma del SDK (GXColor por valor, como la declara video.c); era (u32, u32). En
 * x86-64 un struct de 4 B viaja en el mismo registro que un u32 y el shim no lo lee: solo cambia el tipo
 * (tools/protoxtu.py). */
/* RKO (16/10/26 14:58) — T5.67: guarda la z de borrado (24 bits, como el registro BP 0x51 del SDK) para GXPeekARGB */
/* RKO (23/10/26 21:05) — T7.8: gx_copy_clear_z (estático de gx.c) pasa a gxi_copy_clear_z (gx_interno.h): lo lee
 * GXPeekARGB, en gx_misc.c. */
/* RKO (23/10/26 21:27) — T7.8: y escribe ya sus tres BP: 0x4F (r en los bits 0-7, a en los 8-15), 0x50 (b, g) y 0x51
 * (z, 24 bits); bpSentNot = 0. gxi_copy_clear_z sigue igual (el modelo del EFB de T5.67 no cambia). */
u32 gxi_copy_clear_z = 0xFFFFFF; /* GX_MAX_Z24: la que pone __GXInitGX y pide initialize.c (vi.clear_z) */
void GXSetCopyClear(GXColor clr, u32 z) {
    u32 r;

    r = gx_field(0, 0, 8, clr.r);
    r = gx_field(r, 8, 8, clr.a);
    gxi_write_ras_reg(gx_field(r, 24, 8, 0x4F));
    r = gx_field(0, 0, 8, clr.b);
    r = gx_field(r, 8, 8, clr.g);
    gxi_write_ras_reg(gx_field(r, 24, 8, 0x50));
    gxi_write_ras_reg(gx_field(gx_field(0, 0, 24, z), 24, 8, 0x51));
    gxd16(GXD_BPSENTNOT)->v = 0;
    gxi_copy_clear_z = z & 0xFFFFFF;
}

/* C real: origen y tamaño de la copia EFB → textura en cpTexSrc (+0x1F0, BP 0x49) y cpTexSize (+0x1F4, BP 0x4A), cada
 * uno desde 0 y campo a campo (leer, insertar, escribir) como el asm. */
void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht) {
    u32 g = gxd();

    DP(gu32, g + GXD_CPTEXSRC)->v = 0;
    gx_ins(g + GXD_CPTEXSRC, 0, 10, left);
    gx_ins(g + GXD_CPTEXSRC, 10, 10, top);
    gx_ins(g + GXD_CPTEXSRC, 24, 8, 0x49);
    DP(gu32, g + GXD_CPTEXSIZE)->v = 0;
    gx_ins(g + GXD_CPTEXSIZE, 0, 10, (u32)wd - 1);
    gx_ins(g + GXD_CPTEXSIZE, 10, 10, (u32)ht - 1);
    gx_ins(g + GXD_CPTEXSIZE, 24, 8, 0x4A);
}

/* C real: destino de la copia EFB → textura en cpTex (+0x1FC), cpTexZ (+0x200) y cpTexStride (+0x1F8). Formato del
 * BP = fmt & 0xF (0x13 → 0xB): su bit 3 va al bit 3 de cpTex y los bits 0-2 a los bits 4-6; bits 15-16 = 3 con fmt
 * 0-3 o 0x26 (con signo, como el asm) y 2 con el resto; cpTexZ = (fmt & 0x10) != 0; bit 9 = mipmap. El stride sale
 * de __GetImageTileCount (teselas por fila × bloques por tesela). */
void GXSetTexCopyDst(u16 wd, u16 ht, u32 fmt, u8 mipmap) {
    u32 g = gxd(), pf = fmt & 0xF;
    gu32 row, col, cmp;

    *gxd8(GXD_CPTEXZ) = 0;
    if (fmt == 0x13) pf = 0xB;
    if ((s32)fmt == 0x26 || ((s32)fmt >= 0 && (s32)fmt < 4))
        gx_ins(g + GXD_CPTEX, 15, 2, 3);
    else
        gx_ins(g + GXD_CPTEX, 15, 2, 2);
    g = gxd();
    *DP(u8, g + GXD_CPTEXZ) = (fmt & 0x10) != 0;
    gx_ins(g + GXD_CPTEX, 3, 1, pf >> 3);
    pf &= 7;
    guest___GetImageTileCount(fmt, wd, ht, &row, &col, &cmp);
    g = gxd();
    DP(gu32, g + GXD_CPTEXSTRIDE)->v = 0;
    gx_ins(g + GXD_CPTEXSTRIDE, 0, 10, row.v * cmp.v);
    gx_ins(g + GXD_CPTEXSTRIDE, 24, 8, 0x4D);
    gx_ins(g + GXD_CPTEX, 9, 1, mipmap);
    gx_ins(g + GXD_CPTEX, 4, 3, pf);
}

/* RKO (23/10/26 21:27) — T7.8: GXSetDispCopyFrame2Field (era UNIMPL): cpDisp bits 12-13 = mode y cpTex bits 12-13 = 0;
 * sin FIFO. */
void GXSetDispCopyFrame2Field(int mode) {
    u32 g = gxd();

    gx_ins(g + GXD_CPDISP, 12, 2, (u32)mode);
    gx_ins(g + GXD_CPTEX, 12, 2, 0);
}

/* C real (mínimo): la copia EFB → textura no se hace hasta F7 (dest no se lee). Al hacer la copia, el asm manda a la
 * FIFO zmode/cmode0 (con clear) y peCtrl retocado, pero sin guardarlos en __GXData; lo que sí queda es cpTex
 * (+0x1FC): bit 11 = clear, bit 14 = 0 y el id BP 0x52 en el byte alto. bpSentNot = 0. */
/* RKO (23/10/26 21:27) — T7.8: ya escribe sus BP como el SDK: con clear, zmode (comparar, siempre) y cmode0 (sin mezcla
 * ni lógica); peCtrl retocado si hace falta (formato 3 si cpTexZ y no lo era; bit 6 a 0 si clear o formato 3 con el bit
 * 6), solo a la FIFO; cpTexSrc, cpTexSize, cpTexStride, BP 0x4B con la dirección física / 32 y cpTex; con clear, zmode
 * y cmode0 de nuevo; si se retocó, el peCtrl de __GXData. dest solo se codifica (GA_RAW). */
void GXCopyTex(void* dest, u8 clear) {
    u32 g = gxd(), pe;
    int change = 0;

    if (clear) {
        gxi_write_ras_reg(gx_field(gx_field(DP(gu32, g + GXD_ZMODE)->v, 0, 1, 1), 1, 3, 7));
        gxi_write_ras_reg(gx_field(gx_field(DP(gu32, g + GXD_CMODE0)->v, 0, 1, 0), 1, 1, 0));
    }
    pe = DP(gu32, g + GXD_PECTRL)->v;
    if (*DP(u8, g + GXD_CPTEXZ) && (pe & 7) != 3) {
        change = 1;
        pe = gx_field(pe, 0, 3, 3);
    }
    if ((clear || (pe & 7) == 3) && ((pe >> 6) & 1) == 1) {
        change = 1;
        pe = gx_field(pe, 6, 1, 0);
    }
    if (change) gxi_write_ras_reg(pe);
    gxi_write_ras_reg(DP(gu32, g + GXD_CPTEXSRC)->v);
    gxi_write_ras_reg(DP(gu32, g + GXD_CPTEXSIZE)->v);
    gxi_write_ras_reg(DP(gu32, g + GXD_CPTEXSTRIDE)->v);
    gxi_write_ras_reg(gx_field(gx_field(0, 0, 21, (GA_RAW(dest) & 0x3FFFFFFFu) >> 5), 24, 8, 0x4B));
    gx_ins(g + GXD_CPTEX, 11, 1, clear);
    gx_ins(g + GXD_CPTEX, 14, 1, 0);
    gx_ins(g + GXD_CPTEX, 24, 8, 0x52);
    gxi_write_ras_reg(DP(gu32, g + GXD_CPTEX)->v);
    if (clear) {
        gxi_write_ras_reg(DP(gu32, g + GXD_ZMODE)->v);
        gxi_write_ras_reg(DP(gu32, g + GXD_CMODE0)->v);
    }
    if (change) gxi_write_ras_reg(DP(gu32, g + GXD_PECTRL)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* RKO (23/10/26 21:27) — T7.8: GXClearBoundingBox (era UNIMPL): BP 0x550003FF y 0x560003FF; bpSentNot = 0 */
void GXClearBoundingBox(void) {
    gxi_write_ras_reg(0x550003FFu);
    gxi_write_ras_reg(0x560003FFu);
    gxd16(GXD_BPSENTNOT)->v = 0;
}
