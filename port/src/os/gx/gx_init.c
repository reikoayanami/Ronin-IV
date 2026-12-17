/* RKO (23/10/26 21:05) — T7.8: GXInit y los callbacks de región por defecto (GXInit.c del SDK,
 * libs/dolphin/src/gx/GXInit.c). Partido de port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de gx.c
 * cuya homóloga está en GXInit.c, en el orden de gx.c y con sus comentarios. Lo compartido (__GXData, ayudantes,
 * prototipos entre ficheros) está en gx_interno.h. */
/* RKO (23/10/26 21:29) — T7.8 (P1): FIFO como el SDK. GXInit.c no casa en el configure (PPCMthid2), así que la
 * referencia es el asm del DOL (build/G4NJDA/asm/dolphin/gx/GXInit.s), que en esto coincide con el SDK:
 * __GXInitRevisionBits escribe ya sus 8 CP 0x80 + i (vatB), XF 0x1000/0x1012 y BP 0x58, y GXInit sus BP 0x69/0x46 (con el
 * reloj del bus de 0x800000F8), CP 0x20 (perfSel), XF 0x1006 y BP 0x23/0x24/0x67. PPCSync (PPCArch.c, sin fichero en el
 * port) vive aquí como función vacía: la llama GXFlush (gx_misc.c) en cada GXDrawDone y, como stub UNIMPL, saldría en
 * cada frame. __GXInitGX sigue UNIMPL (ver más abajo).
 * RKO (24/10/26 18:45) — T7.9 (R): ya no: __GXInitGX es C desde T7.9 (al final del fichero). */
#include "gx_interno.h"

/* RKO (23/10/26 21:29) — T7.8: PPCSync (80164E20, `sc; blr`: la llamada al sistema del OS que hace un sync completo). En
 * el port no hay nada que sincronizar. En ppcdiff, quien la llame necesita «--stub PPCSync» (al ser de otro fichero de
 * os/gx se seguiría, y el intérprete para en `sc`). */
void PPCSync(void) {}

/* __GXDefaultTexRegionCallback (fn_80180170): región de caché de texturas por defecto según formato, mipmap e id % 8
 * (resto con signo, srawi + addze): TexRegions0 (+0x208), 1 (+0x288) o 2 (+0x308) de __GXData */
void* guest___GXDefaultTexRegionCallback(void* obj, u32 id) {
    s32 fmt = (s32)GXGetTexObjFmt(obj);
    u32 mip = GXGetTexObjMipMap(obj), r = (u32)((s32)id % 8) << 4, off;

    if (fmt == 6)
        off = mip ? GXD_TEXRGN2 : GXD_TEXRGN1;
    else if (fmt >= 8 && fmt < 0xB)
        off = GXD_TEXRGN0;
    else
        off = mip ? GXD_TEXRGN1 : GXD_TEXRGN0;
    return DP(void, gxd() + (r + off));
}

/* __GXDefaultTlutRegionCallback (fn_8018026C): TlutRegions[idx] (+0x388) o NULL si idx >= 20 */
void* guest___GXDefaultTlutRegionCallback(u32 idx) {
    if (idx >= 0x14) return NULL;
    return DP(void, gxd() + ((idx << 4) + GXD_TLUTRGN));
}

/* RKO (02/10/26 18:07) — T5.48: GXInit (801805C4) — decisión: necesita C real, pendiente (sigue el stub UNIMPL, que en
 * el arranque del port devuelve 0 → HSD_GXSetFifoObj(NULL)). Su asm escribe RAM de consola: __cpReg/__piReg/__peReg/
 * __memReg (.sbss), el GXFifoObj estático FifoObj_80245780 (GXInitFifoBase; es lo que devuelve), los ids de registro
 * del byte alto de genMode/bpMask/lpSize/tevc/teva/tref/tevKsel/suTs/suScis/cmode/zmode/peCtrl de __GXData, las
 * regiones de caché de texturas y de TLUT (GXInitTexCacheRegion ×24, GXInitTlutRegion ×20) y, en __GXInitGX
 * (80180BC4, ~75 llamadas a GX*), los callbacks de región (GXSetTexRegionCallback/GXSetTlutRegionCallback) y todo el
 * estado por defecto. Hasta que se porte: los registros de __GXData no llevan el id en el byte alto y GXLoadTexObj y
 * GXLoadTexObjPreLoaded usan los callbacks por defecto cuando el de __GXData es 0. */

/* RKO (04/10/26 09:18) — T5.53: GXInit (801805C4) y los callees que dejan estado en RAM de consola. Sustituye a la
 * decisión de T5.48 (más arriba): GXInit es C real salvo lo que solo va a la FIFO o a registros de hardware.
 *   - C real: los bytes de __GXData +0x5A8-0x5AA y tcsManEnab/tevTcEnab; __cpReg/__piReg/__peReg/__memReg (.sbss); el
 *     registro de la función de reinicio (una vez, resetFuncRegistered); los ids de registro BP del byte alto de genMode,
 *     bpMask, lpSize, tevc/teva/tref/tevKsel (y texmapId = 0xFF), iref, suTs0/suTs1, suScis0/1, cmode0/1, zmode y peCtrl;
 *     cpTex bits 7-8 = 0; zScale = 2^24 y zOffset = 0; dirtyState = dirtyVAT = 0; +0x5A4 bits 4-7 = 0; las 24 regiones
 *     de caché de texturas y las 20 de TLUT (direcciones de TMEM de GXTexRegionAddrTable / 0xC0000 + i·0x2000 y
 *     0xE0000 + i·0x8000). Devuelve el GXFifoObj estático (FifoObj_80245780).
 *   - Sin efecto en el port: lo que va a la FIFO (BP 0x69/0x46 con el reloj del bus, CP/XF, BP 0x23/0x24/0x67) y el
 *     sth de __cpReg+6 (registro de hardware 0xCC000006).
 *   - Callees que siguen en stub (UNIMPL, una vez en el arranque): OSRegisterVersion, __GXFifoInit, GXInitFifoBase,
 *     GXSetCPUFifo, GXSetGPFifo, OSRegisterResetFunction, __GXPEInit, PPCMfhid2/PPCMtwpar/PPCMthid2 y __GXInitGX (el
 *     estado por defecto de ~75 llamadas GX*, con los callbacks de región: siguen los respaldos de GXLoadTexObj y
 *     GXLoadTlut). Se llaman en el orden del asm.
 * Validado con ppcdiff (--tu port/src/os/gx.c; GXInit con una copia privada del intérprete que acepta las escrituras en
 * 0xCC000000-0xCC00FFFF).
 * RKO (24/10/26 18:45) — T7.9 (R): desfasado: la FIFO se escribe desde T7.8, el sth de __cpReg+6 va por gxi_mmio_w16 y __GXInitGX es C desde
 * T7.9 (ppcdiff --mmio registrar, sin copia privada). */

/* __GXInitRevisionBits (80180420): vatA[i] bit 30 y vatB[i] bit 31 a 1 (i = 0..7); lo demás (VAT, XF 0x1000/0x1012 y
 * BP 0x58) va a la FIFO */
/* RKO (23/10/26 21:29) — T7.8: y ya lo escribe: por cada i, CP 0x80 | i (VAT B) con vatB[i] tras ponerle el bit; luego
 * XF 0x1000 = 0x3F, XF 0x1012 = 1 y BP 0x5800000F. */
void guest___GXInitRevisionBits(void) {
    u32 i;

    for (i = 0; i < 8; i++) {
        gx_ins(gxd() + GXD_VATA + (i << 2), 30, 1, 1);
        gx_ins(gxd() + GXD_VATB + (i << 2), 31, 1, 1);
        gxi_write_cp_reg((u8)(i | 0x80), gxd32(GXD_VATB + (i << 2))->v);
    }
    gxi_write_xf_reg(0x00, 0x3F);
    gxi_write_xf_reg(0x12, 0x1);
    gxi_write_ras_reg(0x5800000Fu);
}

void OSRegisterVersion(const char* id);
void guest___GXFifoInit(void);
void GXInitFifoBase(void* fifo, void* base, u32 size);
void GXSetCPUFifo(void* fifo);
void GXSetGPFifo(void* fifo);
void OSRegisterResetFunction(void* info);
void guest___GXPEInit(void);
u32 PPCMfhid2(void);
void PPCMtwpar(u32 wpar);
void PPCMthid2(u32 hid2);
void guest___GXInitGX(void);

void* GXInit(void* base, u32 size) {
    void* fifo = DP(void, DV_ADDR_FifoObj_80245780);
    u32 g, i, tbl = DV_ADDR_GXTexRegionAddrTable_802171EC;

    OSRegisterVersion(DP(const char, DP(gu32, DV_ADDR_guest___GXVersion)->v));
    g = gxd();
    *DP(u8, g + 0x5A8) = 0;
    *DP(u8, g + 0x5A9) = 1;
    *DP(u8, g + 0x5AA) = 1;
    DP(gu32, g + GXD_TCSMANENAB)->v = 0;
    DP(gu32, g + GXD_TEVTCENAB)->v = 0;
    GXSetMisc(1, 0);
    DP(gu32, DV_ADDR_guest___cpReg)->v = 0xCC000000u;
    DP(gu32, DV_ADDR_guest___piReg)->v = 0xCC003000u;
    DP(gu32, DV_ADDR_guest___peReg)->v = 0xCC001000u;
    DP(gu32, DV_ADDR_guest___memReg)->v = 0xCC004000u;
    guest___GXFifoInit();
    GXInitFifoBase(fifo, base, size);
    GXSetCPUFifo(fifo);
    GXSetGPFifo(fifo);
    if (DP(gu32, DV_ADDR_gsym_80277754)->v == 0) { /* resetFuncRegistered */
        OSRegisterResetFunction(DP(void, DV_ADDR_GXResetFuncInfo_802172AC));
        DP(gu32, DV_ADDR_gsym_80277754)->v = 1;
    }
    guest___GXPEInit();
    {
        u32 hid2 = PPCMfhid2();

        PPCMtwpar(0x0C008000u);
        PPCMthid2(hid2 | 0x40000000u);
    }

    g = gxd();
    DP(gu32, g + GXD_GENMODE)->v = 0;
    gx_ins(g + GXD_GENMODE, 24, 8, 0x00);
    DP(gu32, g + GXD_BPMASK)->v = 0xFF;
    gx_ins(g + GXD_BPMASK, 24, 8, 0x0F);
    DP(gu32, g + GXD_LPSIZE)->v = 0;
    gx_ins(g + GXD_LPSIZE, 24, 8, 0x22);
    for (i = 0; i < 16; i++) {
        DP(gu32, g + GXD_TEVC + (i << 2))->v = 0;
        DP(gu32, g + GXD_TEVA + (i << 2))->v = 0;
        DP(gu32, g + GXD_TREF + ((i >> 1) << 2))->v = 0;
        DP(gu32, g + GXD_TEXMAPID + (i << 2))->v = 0xFF;
        gx_ins(g + GXD_TEVC + (i << 2), 24, 8, 0xC0 + i * 2);
        gx_ins(g + GXD_TEVA + (i << 2), 24, 8, 0xC1 + i * 2);
        gx_ins(g + GXD_TEVKSEL + ((i >> 1) << 2), 24, 8, 0xF6 + (i >> 1));
        gx_ins(g + GXD_TREF + ((i >> 1) << 2), 24, 8, 0x28 + (i >> 1));
    }
    DP(gu32, g + GXD_IREF)->v = 0;
    gx_ins(g + GXD_IREF, 24, 8, 0x27);
    for (i = 0; i < 8; i++) {
        DP(gu32, g + GXD_SUTS0 + (i << 2))->v = 0;
        DP(gu32, g + GXD_SUTS1 + (i << 2))->v = 0;
        gx_ins(g + GXD_SUTS0 + (i << 2), 24, 8, 0x30 + i * 2);
        gx_ins(g + GXD_SUTS1 + (i << 2), 24, 8, 0x31 + i * 2);
    }
    gx_ins(g + GXD_SUSCIS0, 24, 8, 0x20);
    gx_ins(g + GXD_SUSCIS1, 24, 8, 0x21);
    gx_ins(g + GXD_CMODE0, 24, 8, 0x41);
    gx_ins(g + GXD_CMODE1, 24, 8, 0x42);
    gx_ins(g + GXD_ZMODE, 24, 8, 0x40);
    gx_ins(g + GXD_PECTRL, 24, 8, 0x43);
    gx_ins(g + GXD_CPTEX, 7, 2, 0);
    DP(gf32, g + GXD_ZSCALE)->v = 16777216.0f; /* @267 */
    DP(gf32, g + GXD_ZOFFSET)->v = 0.0f;       /* @268 */
    DP(gu32, g + GXD_DIRTYSTATE)->v = 0;
    *DP(u8, g + GXD_DIRTYVAT) = 0;
    /* BP 0x69 y 0x46 (refresco y reloj de copia, con el reloj del bus de 0x800000F8) entre dos __GXFlushTextureState */
    /* RKO (23/10/26 21:29) — T7.8: ya se escriben: freqBase = __OSBusClock / 500; tras el primer __GXFlushTextureState,
     * BP 0x69000400 | freqBase >> 11, y tras el segundo, BP 0x46000200 | freqBase / 0x1080 (divisiones sin signo). */
    {
        u32 freq = DP(gu32, 0x800000F8u)->v / 500;

        guest___GXFlushTextureState();
        gxi_write_ras_reg((freq >> 11) | 0x400 | 0x69000000u);
        guest___GXFlushTextureState();
        gxi_write_ras_reg((freq / 0x1080) | 0x200 | 0x46000000u);
    }
    guest___GXInitRevisionBits();
    for (i = 0; i < 8; i++) {
        GXInitTexCacheRegion(DP(void, gxd() + GXD_TEXRGN0 + (i << 4)), 0, DP(gu32, tbl + (i << 2))->v, 0,
                             DP(gu32, tbl + (i << 2) + 0x20)->v, 0);
        GXInitTexCacheRegion(DP(void, gxd() + GXD_TEXRGN1 + (i << 4)), 0, DP(gu32, tbl + (i << 2) + 0x40)->v, 0,
                             DP(gu32, tbl + (i << 2) + 0x60)->v, 0);
        GXInitTexCacheRegion(DP(void, gxd() + GXD_TEXRGN2 + (i << 4)), 1, DP(gu32, tbl + (i << 2) + 0x80)->v, 0,
                             DP(gu32, tbl + (i << 2) + 0xA0)->v, 0);
    }
    for (i = 0; i < 16; i++) GXInitTlutRegion(DP(void, gxd() + GXD_TLUTRGN + (i << 4)), 0xC0000 + (i << 13), 0x10);
    for (i = 0; i < 4; i++)
        GXInitTlutRegion(DP(void, gxd() + GXD_TLUTRGN + ((i + 16) << 4)), 0xE0000 + (i << 15), 0x40);
    /* __cpReg+6 = 0 es un registro de hardware (0xCC000006): sin efecto en el port */
    /* RKO (24/10/26 17:35) — T7.9 (P3): GX_SET_CP_REG(3, 0) por gxi_mmio_w16 (gx_interno.h): en el port, solo la copia del host y el
     * gancho de ppcdiff --mmio registrar */
    gxi_mmio_w16(gxi_cp_reg() + 6, 0);
    g = gxd();
    gx_ins(g + GXD_MISC5A4, 4, 4, 0);
    /* CP 0x20, XF 0x1006 y BP 0x23/0x24/0x67 a la FIFO */
    /* RKO (23/10/26 21:29) — T7.8: ya se escriben: CP 0x20 con perfSel (+0x5A4, recién puesto), XF 0x1006 = 0 y BP
     * 0x23000000, 0x24000000 y 0x67000000. */
    gxi_write_cp_reg(0x20, DP(gu32, g + GXD_MISC5A4)->v);
    gxi_write_xf_reg(0x06, 0);
    gxi_write_ras_reg(0x23000000u);
    gxi_write_ras_reg(0x24000000u);
    gxi_write_ras_reg(0x67000000u);
    guest___GXSetIndirectMask(0);
    guest___GXSetTmemConfig(2);
    guest___GXInitGX();
    return fifo;
}

/* RKO (24/10/26 17:46) — T7.9 (P3): __GXInitGX (80180BC4; era UNIMPL), el estado por defecto de GX al final de GXInit. Como el SDK
 * (libs/dolphin/src/gx/GXInit.c) y, donde se separan, como el asm (build/G4NJDA/asm/dolphin/gx/GXInit.s): las 8
 * GXSetTexCoordGen del SDK son GXSetTexCoordGen2(i, MTX2x4, TEX0 + i, 0x3C, 0, PTIDENTITY) y los bucles de KSel/swap y de
 * GXSetTevDirect llaman a una función por etapa. Todas las llamadas, en el orden del asm. Los datos, de la RAM de consola
 * como el asm: el modo de vídeo (GXNtsc480IntDf…, según VIGetTvFormat: 0 NTSC, 1 PAL, 2 MPAL, 5 EURGB60, otro NTSC), los
 * colores clear/black/white (lbl_8027B71C/20/24, .sdata2), 0.0/1.0/0.1 (@268, lbl_8027B728/2C) y, en lbl_80217080, la
 * textura por defecto (+0x60), GXDefaultVATList (+0x80) y GXDefaultProjData (+0x150). Lo que el SDK pasa por puntero va en
 * locales big-endian (la identidad 3×4 y el GXTexObj, como en r1+0x2C y r1+0x5C); los GXColor, por valor (las funciones del
 * port los reciben así). Del modo de vídeo: fbWidth (+4), efbHeight (+6), xfbHeight (+8), viHeight (+0x10),
 * field_rendering (+0x18), aa (+0x19), sample_pattern (+0x1A) y vfilter (+0x32). Los callbacks de región van como
 * direcciones de consola (GFNP; GXSetTexRegionCallback/GXSetTlutRegionCallback de gx_texture.c). */
u32 VIGetTvFormat(void); /* os/vi.c */
void GXSetCopyClear(GXColor clr, u32 z);
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx);
void GXSetNumTexGens(u8 n);
void GXClearVtxDesc(void);
void GXInvalidateVtxCache(void);
void GXSetArray(s32 attr, void* base, u8 stride);
void GXSetVtxAttrFmtv(int vtxfmt, const void* list);
void GXSetLineWidth(u8 width, u32 tex_offsets);
void GXSetPointSize(u8 size, int fmt);
void GXEnableTexOffsets(u32 coord, u8 line_enable, u8 point_enable);
void GXLoadNrmMtxImm(Mtx mtx, u32 id);
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type);
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void GXSetProjectionv(const f32* ptr);
void GXSetCoPlanar(u8 enable);
void GXSetCullMode(s32 mode);
void GXSetClipMode(u32 mode);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
void GXSetScissorBoxOffset(s32 x_off, s32 y_off);
void GXSetFog(u32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void GXSetFogRangeAdj(u8 enable, u16 center, void* table);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetColorUpdate(u8 on);
void GXSetAlphaUpdate(u8 on);
void GXSetZMode(u8 enable, int func, u8 update);
void GXSetZCompLoc(u8 before_tex);
void GXSetDither(u8 dither);
void GXSetDstAlpha(u8 enable, u8 alpha);
void GXSetPixelFmt(int pix, int z);
void GXSetFieldMask(u8 odd_mask, u8 even_mask);
void GXSetFieldMode(u8 field, u8 half);
void GXSetDispCopySrc(u16 l, u16 t, u16 w, u16 h);
void GXSetDispCopyDst(u16 w, u16 h);
u32 GXSetDispCopyYScale(f32 scale);
void GXSetCopyClamp(int clamp);
void GXSetCopyFilter(u8 aa, u8 sample[12][2], u8 vf, u8 vfilter[7]);
void GXSetDispCopyGamma(int gamma);
void GXSetDispCopyFrame2Field(int mode);
void GXClearBoundingBox(void);

void guest___GXInitGX(void) {
    const u32 dat = DV_ADDR_lbl_80217080;
    GXColor clear = *DP(GXColor, DV_ADDR_lbl_8027B71C), black = *DP(GXColor, DV_ADDR_lbl_8027B720),
            white = *DP(GXColor, DV_ADDR_lbl_8027B724);
    const f32 cero = DP(gf32, DV_ADDR_gsym_8027B718)->v, uno = DP(gf32, DV_ADDR_lbl_8027B728)->v;
    gf32 identidad[12];
    gu32 tex_obj[8]; /* GXTexObj (0x20 B) */
    u32 rmode, i;
    u8* rm;

    switch (VIGetTvFormat()) {
    case 0: rmode = DV_ADDR_GXNtsc480IntDf; break;       /* VI_NTSC */
    case 1: rmode = DV_ADDR_GXPal528IntDf; break;        /* VI_PAL */
    case 5: rmode = DV_ADDR_GXEurgb60Hz480IntDf; break;  /* VI_EURGB60 */
    case 2: rmode = DV_ADDR_GXMpal480IntDf; break;       /* VI_MPAL */
    default: rmode = DV_ADDR_GXNtsc480IntDf; break;
    }
    rm = DP(u8, rmode);
#define RM16(off) (DP(gu16, rmode + (off))->v)

    GXSetCopyClear(clear, 0xFFFFFF);
    for (i = 0; i < 8; i++) GXSetTexCoordGen2(i, 1, 4 + i, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXClearVtxDesc();
    GXInvalidateVtxCache();
    for (i = 9; i <= 0x18; i++) GXSetArray((s32)i, DP(void, gxd()), 0); /* GX_VA_POS … GX_LIGHT_ARRAY, base __GXData */
    for (i = 0; i < 8; i++) GXSetVtxAttrFmtv((int)i, DP(void, dat + 0x80));
    GXSetLineWidth(6, 0);
    GXSetPointSize(6, 0);
    for (i = 0; i < 8; i++) GXEnableTexOffsets(i, 0, 0);
    for (i = 0; i < 12; i++) identidad[i].v = (i % 5) == 0 ? uno : cero; /* 1.0 en [0][0], [1][1] y [2][2] */
    GXLoadPosMtxImm((void*)identidad, 0);
    GXLoadNrmMtxImm((void*)identidad, 0);
    GXSetCurrentMtx(0);
    GXLoadTexMtxImm((void*)identidad, 0x3C, 0); /* GX_IDENTITY, GX_MTX3x4 */
    GXLoadTexMtxImm((void*)identidad, 0x7D, 0); /* GX_PTIDENTITY */
    GXSetViewport(cero, cero, (f32)RM16(0x4), (f32)RM16(0x8), cero, uno);
    GXSetProjectionv((const f32*)DP(void, dat + 0x150));
    GXSetCoPlanar(0);
    GXSetCullMode(2); /* GX_CULL_BACK */
    GXSetClipMode(0); /* GX_CLIP_ENABLE */
    GXSetScissor(0, 0, RM16(0x4), RM16(0x6));
    GXSetScissorBoxOffset(0, 0);
    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2); /* GX_COLOR0A0, GX_DISABLE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE */
    GXSetChanAmbColor(4, black);
    GXSetChanMatColor(4, white);
    GXSetChanCtrl(5, 0, 0, 1, 0, 0, 2); /* GX_COLOR1A1 */
    GXSetChanAmbColor(5, black);
    GXSetChanMatColor(5, white);
    GXInvalidateTexAll();
    GXSetTexRegionCallback(GFNP(guest___GXDefaultTexRegionCallback));
    GXSetTlutRegionCallback(GFNP(guest___GXDefaultTlutRegionCallback));
    GXInitTexObj((void*)tex_obj, DP(void, dat + 0x60), 4, 4, 3, 0, 0, 0); /* DefaultTexData, GX_TF_IA8, GX_CLAMP */
    for (i = 0; i < 8; i++) GXLoadTexObj((void*)tex_obj, i);
    for (i = 0; i < 8; i++) GXSetTevOrder(i, i, i, 4); /* GX_COLOR0A0 */
    for (i = 8; i < 16; i++) GXSetTevOrder(i, 0xFF, 0xFF, 0xFF); /* GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL */
    GXSetNumTevStages(1);
    GXSetTevOp(0, 3);                  /* GX_REPLACE */
    GXSetAlphaCompare(7, 0, 0, 7, 0);  /* GX_ALWAYS, GX_AOP_AND */
    GXSetZTexture(0, 0x11, 0);         /* GX_ZT_DISABLE, GX_TF_Z8 */
    for (i = 0; i < 16; i++) {
        GXSetTevKColorSel((s32)i, 6);  /* GX_TEV_KCSEL_1_4 */
        GXSetTevKAlphaSel((s32)i, 0);  /* GX_TEV_KASEL_1 */
        GXSetTevSwapMode(i, 0, 0);
    }
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 0, 0, 3);
    GXSetTevSwapModeTable(2, 1, 1, 1, 3);
    GXSetTevSwapModeTable(3, 2, 2, 2, 3);
    for (i = 0; i < 16; i++) GXSetTevDirect(i);
    GXSetNumIndStages(0);
    for (i = 0; i < 4; i++) GXSetIndTexCoordScale(i, 0, 0); /* GX_ITS_1 */
    GXSetFog(0, cero, uno, DP(gf32, DV_ADDR_lbl_8027B72C)->v, uno, black); /* GX_FOG_NONE, 0.0, 1.0, 0.1, 1.0 */
    GXSetFogRangeAdj(0, 0, NULL);
    GXSetBlendMode(0, 4, 5, 0); /* GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR */
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetZMode(1, 3, 1); /* GX_LEQUAL */
    GXSetZCompLoc(1);
    GXSetDither(1);
    GXSetDstAlpha(0, 0);
    GXSetPixelFmt(0, 0); /* GX_PF_RGB8_Z24, GX_ZC_LINEAR */
    GXSetFieldMask(1, 1);
    GXSetFieldMode(rm[0x18], (s32)RM16(0x10) == (s32)(RM16(0x8) << 1) ? 1 : 0); /* viHeight == 2·xfbHeight */
    GXSetDispCopySrc(0, 0, RM16(0x4), RM16(0x6));
    GXSetDispCopyDst(RM16(0x4), RM16(0x6));
    GXSetDispCopyYScale(PPC_FDIVS((f32)RM16(0x8), (f32)RM16(0x6))); /* xfbHeight / efbHeight (fdivs) */
    GXSetCopyClamp(3); /* GX_CLAMP_TOP | GX_CLAMP_BOTTOM */
    GXSetCopyFilter(rm[0x19], (u8(*)[2])(rm + 0x1A), 1, rm + 0x32);
    GXSetDispCopyGamma(0);       /* GX_GM_1_0 */
    GXSetDispCopyFrame2Field(0); /* GX_COPY_PROGRESSIVE */
    GXClearBoundingBox();
    GXPokeColorUpdate(1);
    GXPokeAlphaUpdate(1);
    GXPokeDither(0);
    GXPokeBlendMode(0, 0, 1, 0xF); /* GX_BM_NONE, GX_BL_ZERO, GX_BL_ONE, GX_LO_SET */
    GXPokeAlphaMode(7, 0);         /* GX_ALWAYS */
    GXPokeAlphaRead(1);            /* GX_READ_FF */
    GXPokeDstAlpha(0, 0);
    GXPokeZMode(1, 7, 1);          /* GX_ALWAYS */
    GXSetGPMetric(0x23, 0x16);     /* GX_PERF0_NONE, GX_PERF1_NONE */
    GXClearGPMetric();
#undef RM16
}
