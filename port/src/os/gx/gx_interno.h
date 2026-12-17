/* RKO (23/10/26 21:05) — T7.8: lo compartido por los ficheros de port/src/os/gx/, que salen de partir port/src/os/gx.c
 * (1693 líneas) por fichero del SDK sin cambiar nada del comportamiento (las funciones, sus cuerpos y sus comentarios
 * son los de gx.c). Cada función va en el fichero de su homóloga de libs/dolphin/src/gx: GXAttr.c → gx_attr.c, GXBump.c
 * → gx_bump.c, GXDisplayList.c → gx_displaylist.c, GXFrameBuf.c → gx_framebuf.c, GXGeometry.c → gx_geometry.c, GXInit.c
 * → gx_init.c, GXLight.c → gx_light.c, GXMisc.c → gx_misc.c, GXPixel.c → gx_pixel.c, GXTev.c → gx_tev.c, GXTexture.c →
 * gx_texture.c y GXTransform.c → gx_transform.c (de GXPerf.c el port no tiene nada). Las que no son del SDK, en el más
 * cercano y con un comentario: GXPosition2f32/GXColor4u8 en gx_geometry.c y GXPeekARGB (GXPeekZ) en gx_misc.c. Aquí:
 * las cabeceras de gx.c, la vista de __GXData (desplazamientos GXD_* y los ayudantes en línea gxd, gxd32/16/8,
 * gx_field, gx_ins y gx_dirty), los criterios de cada tramo que valen para varias áreas, los prototipos de lo que se
 * llama de un fichero a otro y el estado del port de varias áreas (gxi_*). No es API pública: solo lo incluyen los
 * ficheros de este directorio (con comillas, desde su carpeta). ppcdiff: la TU de una función de GX es su fichero, que
 * tools/ppcdiff.py encuentra solo; los callees de los otros ficheros de os/gx se siguen por defecto (como cuando eran
 * de la misma TU; docs/ppcdiff.md, «T7.8»). */
#ifndef PORT_OS_GX_INTERNO_H
#define PORT_OS_GX_INTERNO_H

/* (cabecera de gx.c, T5.7) */
/* RKO (26/09/26 20:18) — T5.7: los inline de la FIFO de GX del SDK (en la consola escriben en 0xCC008000). En el port
 * son funciones sin efecto hasta que haya render (F7, aurora); las demás funciones GX del DOL siguen como UNIMPL.
 * RKO (24/10/26 18:45) — T7.9 (R): ya no: desde T7.7-T7.9 todo os/gx escribe su FIFO por include/guest/gxfifo.h y __GXInitGX es C; solo
 * quedan como UNIMPL las funciones GX que el juego no alcanza. */
#include "game/sdk.h"

#include "guest/gxfifo.h"

#include <math.h>
#include "sysdolphin/initialize.h" /* GXLightObj, GXColor */

#include "dolvars.h"

/* RKO (02/10/26 17:56) — T5.48: estado de GX que el combate fija por frame (GXAttr.c, GXGeometry.c, GXLight.c, GXTev.c,
 * GXPixel.c, GXTransform.c, GXTexture.c y GXDisplayList.c del SDK). Criterio, según el asm de cada función:
 *   - Lo que solo va a la FIFO (0xCC008000) no tiene efecto en el port hasta F7 (aurora): no se escribe.
 *   - Lo que escribe en RAM de consola es C real fiel: los registros sombra de __GXData (GXData del SDK, 0x5B0 B en .bss
 *     en lbl_80245800; el puntero está en .sdata2) y los GXTexObj del juego. Cada escritura se hace en el orden del asm
 *     (leer, insertar el campo como rlwimi, escribir), con las direcciones en u32 como el asm.
 * Validado con ppcdiff (y con una copia privada del arnés en la que la FIFO es un sumidero: con el arnés de tools/ el asm
 * falla al escribir en 0xCC008000 y esos casos salen como «ventana (solo asm)», sin comparar la memoria). */
/* RKO (23/10/26 21:05) — T7.8: en F7 el criterio de T5.48 cambia: cada función escribe su FIFO exactamente como el SDK
 * (libs/dolphin/src/gx/GX*.c y las macros GX_WRITE_* de __gx.h; la verdad final es el asm, ppcdiff --fifo). Ver
 * docs/f7/imagen.md §2.1. Mientras no se haga, lo que dice «a la FIFO» en estos ficheros aún no se escribe.
 * RKO (23/10/26 22:32) — T7.8: hecho en píxel, copia, varios, init, transformaciones, geometría, atributos y listas de dibujo (y los BP de
 * bpMask y __GXSetTmemConfig/GXInvalidateTexAll): escriben su FIFO como el SDK por include/guest/gxfifo.h. Faltan TEV, texturas,
 * luces y bump (T7.9).
 * RKO (24/10/26 18:45) — T7.9 (R): hecho también en TEV, texturas, luces, bump, __GXInitGX, los GXPoke* y GXPerf: ya todo lo que dice «a la
 * FIFO» en estos ficheros se escribe (los registros de hardware, por gxi_mmio_w16/w32). */
#include <string.h>
#include "guest/ppcfp.h"
#include "guest/ppcint.h"

/* desplazamientos en GXData (los que usan estas funciones) */
enum {
    GXD_VNUM_BP = 0x000,  /* u16 vNum + u16 bpSentNot (GXCallDisplayList lee los dos como u32) */
    GXD_BPSENTNOT = 0x002,
    GXD_VNUM = 0x004,
    GXD_VLIM = 0x006,
    GXD_VCDLO = 0x014,
    GXD_VCDHI = 0x018,
    GXD_VATA = 0x01C, /* [8] */
    GXD_VATB = 0x03C,
    GXD_VATC = 0x05C,
    GXD_MATIDXA = 0x080,
    GXD_MATIDXB = 0x084,
    GXD_SUTS0 = 0x0B8, /* [8] */
    GXD_SUTS1 = 0x0D8,
    GXD_TREF = 0x100, /* [8] */
    GXD_IREF = 0x120,
    GXD_TEVC = 0x130, /* [16] */
    GXD_TEVA = 0x170, /* [16] */
    GXD_CMODE0 = 0x1D0,
    GXD_CMODE1 = 0x1D4,
    GXD_PECTRL = 0x1DC,
    GXD_GENMODE = 0x204,
    GXD_TEXRGN0 = 0x208, /* GXTexRegion[8] (0x10 B) */
    GXD_TEXRGN1 = 0x288,
    GXD_TEXRGN2 = 0x308,
    GXD_TLUTRGN = 0x388, /* GXTlutRegion[20] (0x10 B) */
    GXD_TEXRGNCB = 0x4C8,
    GXD_TLUTRGNCB = 0x4CC,
    GXD_NRMTYPE = 0x4D0,
    GXD_HASNRMS = 0x4D4,   /* u8 */
    GXD_HASBINRMS = 0x4D5, /* u8 */
    GXD_TIMAGE0 = 0x514, /* [8] */
    GXD_TMODE0 = 0x534,  /* [8] */
    GXD_TEXMAPID = 0x554, /* [16] */
    GXD_TCSMANENAB = 0x594,
    GXD_TEVTCENAB = 0x598,
    GXD_DIRTYVAT = 0x5AB, /* u8 */
    GXD_DIRTYSTATE = 0x5AC,
};

static inline u32 gxd(void) { return DP(gu32, DV_ADDR_guest___GXData)->v; }
static inline gu32* gxd32(u32 off) { return DP(gu32, gxd() + off); }
static inline gu16* gxd16(u32 off) { return DP(gu16, gxd() + off); }
static inline u8* gxd8(u32 off) { return DP(u8, gxd() + off); }

/* campo de n bits en el bit sh (LSB = 0) de un valor: rlwimi con la máscara dentro de [sh, sh + n) */
static inline u32 gx_field(u32 reg, u32 sh, u32 n, u32 v) {
    u32 m = (n >= 32 ? 0xFFFFFFFFu : ((1u << n) - 1u)) << sh;

    return (reg & ~m) | ((v << sh) & m);
}
/* lo mismo leyendo y escribiendo la palabra de consola de la dirección a */
static inline void gx_ins(u32 a, u32 sh, u32 n, u32 v) {
    gu32* p = DP(gu32, a);

    p->v = gx_field(p->v, sh, n, v);
}
static inline void gx_dirty(u32 bits) { gxd32(GXD_DIRTYSTATE)->v |= bits; }

/* RKO (02/10/26 21:35) — T5.50: los stubs de GX más llamados por frame en la frontera (GXTev.c, GXPixel.c, GXLight.c,
 * GXTexture.c y GXFrameBuf.c del SDK). Mismo criterio que T5.48: lo que solo va a la FIFO (0xCC008000) no se escribe;
 * lo que queda en RAM de consola (registros sombra de __GXData, GXTlutObj/GXTexObj y regiones de TLUT del juego) es C
 * real en el orden del asm. Validado con ppcdiff (--tu port/src/os/gx.c).
 * RKO (24/10/26 18:45) — T7.9 (R): el criterio de la FIFO ya no vale: desde T7.8-T7.9 también se escribe (ver arriba, T7.8). */

/* registros sombra de la copia EFB → textura (GXData del SDK) */
enum {
    GXD_CPTEXSRC = 0x1F0,    /* BP 0x49: izquierda (bits 0-9), arriba (10-19) */
    GXD_CPTEXSIZE = 0x1F4,   /* BP 0x4A: ancho - 1, alto - 1 */
    GXD_CPTEXSTRIDE = 0x1F8, /* BP 0x4D: teselas por fila × bloques por tesela */
    GXD_CPTEX = 0x1FC,       /* BP 0x52: formato, mipmap, borrar… */
    GXD_CPTEXZ = 0x200,      /* u8: copia de Z (formato con el bit 0x10) */
};

/* RKO (04/10/26 08:56) — T5.53: proyección, viewport, scissor y GXBegin (GXTransform.c y GXGeometry.c del SDK). Mismo
 * criterio que T5.48: lo que solo va a la FIFO (0xCC008000) no se escribe; los registros sombra de __GXData que otras
 * funciones releen (proyección +0x4D8-0x4F0, viewport +0x4F4-0x508, suScis0/1 +0xF8/+0xFC) son C real en el orden del
 * asm. Validado con ppcdiff (--tu port/src/os/gx.c).
 * RKO (24/10/26 18:45) — T7.9 (R): lo de la FIFO ya no vale: desde T7.8 también se escribe. */
enum {
    GXD_SUSCIS0 = 0x0F8,  /* BP 0x20: arriba (bits 0-10) e izquierda (12-22), con el desplazamiento 342 */
    GXD_SUSCIS1 = 0x0FC,  /* BP 0x21: abajo y derecha */
    GXD_PROJTYPE = 0x4D8, /* 0 perspectiva, 1 ortográfica */
    GXD_PROJMTX = 0x4DC,  /* [6]: p0..p5 */
    GXD_VPLEFT = 0x4F4,   /* left, top, wd, ht, nearz, farz */
};

enum {
    GXD_LPSIZE = 0x07C,
    GXD_BPMASK = 0x124,
    GXD_TEVKSEL = 0x1B0, /* [8] */
    GXD_ZMODE = 0x1D8,
    GXD_MISC5A4 = 0x5A4,
    GXD_ZOFFSET = 0x50C,
    GXD_ZSCALE = 0x510,
};

/* RKO (23/10/26 21:16) — T7.8: las macros de escritura de registros de la FIFO del SDK (libs/dolphin/src/gx/__gx.h,
 * sin DEBUG), para que cada área escriba su FIFO con las mismas órdenes y tamaños que el DOL sin redefinirlas por su
 * cuenta: GX_WRITE_U8/U16/U32/F32 son gxfifo_u8/u16/u32/f32 (include/guest/gxfifo.h). Al partir gx.c aún no las usa
 * nadie. */
static inline void gxi_write_ras_reg(u32 v) { /* GX_WRITE_RAS_REG: BP (0x61) + la palabra (id << 24 | valor) */
    gxfifo_u8(0x61);
    gxfifo_u32(v);
}
static inline void gxi_write_xf_reg(u32 addr, u32 v) { /* GX_WRITE_XF_REG: XF (0x10) de 1 palabra en 0x1000 + addr */
    gxfifo_u8(0x10);
    gxfifo_u32(0x1000u + addr);
    gxfifo_u32(v);
}
static inline void gxi_write_cp_reg(u8 reg, u32 v) { /* GX_WRITE_SOME_REG2/3/4 (a = 0x08): CP (0x08) + reg + palabra */
    gxfifo_u8(0x08);
    gxfifo_u8(reg);
    gxfifo_u32(v);
}

/* ---- RKO (23/10/26 21:05) — T7.8: lo que se llama de un fichero a otro de os/gx (antes, todo en la misma TU) ---- */
/* gx_attr.c */
void guest___GXSetVCD(void);
void guest___GXSetVAT(void);
void guest___GXCalculateVLim(void);
/* gx_bump.c */
void guest___GXUpdateBPMask(void);
void guest___GXFlushTextureState(void);
void guest___GXSetIndirectMask(u32 mask);
/* gx_geometry.c */
void guest___GXSetGenMode(void);
void guest___GXSetDirtyState(void);
void guest___GXSendFlushPrim(void);
/* gx_init.c */
void* guest___GXDefaultTexRegionCallback(void* obj, u32 id);
void* guest___GXDefaultTlutRegionCallback(u32 idx);
void guest___GXInitRevisionBits(void);
/* gx_misc.c */
void GXSetMisc(s32 token, u32 val);
/* gx_texture.c */
void guest___SetSURegs_80184BCC(u32 tmap, u32 tcoord);
void guest___GXSetSUTexRegs(void);
void guest___GetImageTileCount(u32 fmt, u16 w, u16 h, gu32* row, gu32* col, gu32* cmp);
void guest___GXSetTmemConfig(u32 config);
u32 GXGetTexObjFmt(void* obj);
u8 GXGetTexObjMipMap(void* obj);
void GXInitTexCacheRegion(void* region, u8 is_32b_mipmap, u32 tmem_even, s32 size_even, u32 tmem_odd, s32 size_odd);
void GXInitTlutRegion(void* region, u32 tmem_addr, u32 tlut_size);
/* gx_transform.c */
void guest___GXSetMatrixIndex(u32 idx);
void guest___GXSetViewport(void);

/* Estado del port de varias áreas (en gx.c era estático): la z de borrado (24 bits) del último GXSetCopyClear
 * (gx_framebuf.c), que lee GXPeekARGB (gx_misc.c). Vive en el host, como antes, no en la RAM de consola. */
extern u32 gxi_copy_clear_z;

/* ---- RKO (24/10/26 17:26) — T7.9 (P2): lo de gx_texture.c y gx_light.c que llama __GXInitGX (gx_init.c), con las firmas
 * del port. Los callbacks de región son direcciones de consola: GXSetTexRegionCallback(GFNP(fn)) devuelve el anterior. ---- */
/* gx_texture.c */
void* GXSetTexRegionCallback(void* f);
void* GXSetTlutRegionCallback(void* f);
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXLoadTexObj(void* obj, u32 id);
void GXInvalidateTexAll(void);
/* gx_light.c */
void GXSetNumChans(u8 n);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetChanAmbColor(s32 chan, GXColor color);
void GXSetChanMatColor(s32 chan, GXColor color);

/* ---- RKO (24/10/26 17:27) — T7.9 (P1): TEV y bump que llama __GXInitGX (gx_init.c), con las firmas de gx_tev.c y
 * gx_bump.c ---- */
/* gx_bump.c */
void GXSetTevIndirect(u32 tev_stage, u32 ind_stage, u32 format, u32 bias_sel, u32 matrix_sel, u32 wrap_s, u32 wrap_t,
                      u8 add_prev, u8 utc_lod, u32 alpha_sel);
void GXSetIndTexCoordScale(u32 ind_state, u32 scale_s, u32 scale_t);
void GXSetNumIndStages(u8 n);
void GXSetTevDirect(u32 tev_stage);
/* gx_tev.c */
void GXSetTevOp(u32 stage, u32 mode);
void GXSetTevKColorSel(s32 stage, u32 sel);
void GXSetTevKAlphaSel(s32 stage, u32 sel);
void GXSetTevSwapMode(u32 stage, u32 ras_sel, u32 tex_sel);
void GXSetTevSwapModeTable(u32 table, u32 red, u32 green, u32 blue, u32 alpha);
void GXSetAlphaCompare(int c0, u8 r0, int op, int c1, u8 r1);
void GXSetZTexture(u32 op, u32 fmt, u32 bias);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void GXSetNumTevStages(u8 n);

/* ---- RKO (24/10/26 17:34) — T7.9 (P3): los registros de hardware (MMIO, 0xCC000000-0xCC00FFFF: CP en 0xCC000000, PE en
 * 0xCC001000, PI en 0xCC003000…) que escriben GXInit, los GXPoke* (gx_misc.c) y GXSetGPMetric/GXClearGPMetric (gx_perf.c).
 * En el port no hay hardware detrás: cada escritura se guarda en gxi_mmio (copia en el host, BE, desplazamiento =
 * dirección & 0xFFFF; no es RAM de consola) solo para releerla, como hacen los GXPoke* del SDK con el registro 1 del PE
 * (GX_GET_PE_REG antes de GX_SET_PE_REG), y se avisa a gxi_mmio_gancho si lo hay (ppcdiff --mmio registrar compara así
 * estas escrituras con las del asm; docs/ppcdiff.md, «T7.9»). Nada más del port lee gxi_mmio. Definidos en gx_misc.c. ---- */
extern u8 gxi_mmio[0x10000];
extern void (*gxi_mmio_gancho)(u32 dir, u32 v, u32 n);
/* Si la dirección no es de registros (las bases __cpReg/__peReg son variables de RAM: ppcdiff las rellena al azar), la
 * escritura y la lectura van a la RAM de consola, como el sth/lhz del asm. */
static inline int gxi_es_mmio(u32 dir, u32 n) { return dir >= 0xCC000000u && dir <= 0xCC010000u - n; }
static inline void gxi_mmio_w16(u32 dir, u16 v) { /* sth en un registro de hardware */
    u32 o = dir & 0xFFFFu;

    if (!gxi_es_mmio(dir, 2)) {
        DP(gu16, dir)->v = v;
        return;
    }
    gxi_mmio[o] = (u8)(v >> 8);
    gxi_mmio[(o + 1) & 0xFFFFu] = (u8)v;
    if (gxi_mmio_gancho) gxi_mmio_gancho(dir, v, 2);
}
static inline u16 gxi_mmio_r16(u32 dir) { /* lhz de un registro de hardware: lo último escrito (0 al arrancar) */
    u32 o = dir & 0xFFFFu;

    if (!gxi_es_mmio(dir, 2)) return DP(gu16, dir)->v;
    return (u16)((gxi_mmio[o] << 8) | gxi_mmio[(o + 1) & 0xFFFFu]);
}
static inline void gxi_mmio_w32(u32 dir, u32 v) { /* stw en un registro de hardware */
    u32 o = dir & 0xFFFFu, k;

    if (!gxi_es_mmio(dir, 4)) {
        DP(gu32, dir)->v = v;
        return;
    }
    for (k = 0; k < 4; k++) gxi_mmio[(o + k) & 0xFFFFu] = (u8)(v >> (24 - 8 * k));
    if (gxi_mmio_gancho) gxi_mmio_gancho(dir, v, 4);
}
/* las bases de los bloques de registros (__cpReg, __peReg…: .sbss del SDK, las pone GXInit) */
static inline u32 gxi_cp_reg(void) { return DP(gu32, DV_ADDR_guest___cpReg)->v; }
static inline u32 gxi_pe_reg(void) { return DP(gu32, DV_ADDR_guest___peReg)->v; }
/* gx_misc.c */
void GXPokeColorUpdate(u8 update_enable);
void GXPokeAlphaUpdate(u8 update_enable);
void GXPokeDither(u8 dither);
void GXPokeBlendMode(u32 type, u32 src_factor, u32 dst_factor, u32 op);
void GXPokeAlphaMode(u32 func, u8 threshold);
void GXPokeAlphaRead(u32 mode);
void GXPokeDstAlpha(u8 enable, u8 alpha);
void GXPokeZMode(u8 compare_enable, u32 func, u8 update_enable);
/* gx_perf.c */
void GXSetGPMetric(u32 perf0, u32 perf1);
void GXClearGPMetric(void);

#endif
