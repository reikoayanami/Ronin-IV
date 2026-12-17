/* RKO (23/10/26 21:05) — T7.8: matrices, proyección, viewport y scissor (GXTransform.c del SDK,
 * libs/dolphin/src/gx/GXTransform.c). Partido de port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de
 * gx.c cuya homóloga está en GXTransform.c, en el orden de gx.c y con sus comentarios. Lo compartido (__GXData,
 * ayudantes, prototipos entre ficheros) está en gx_interno.h. */
#include "gx_interno.h"
#include "guest/ppcfp_lote.h" /* RKO (26/11/26 16:39) — T9.4 (A): O2, GXProject en lote */

/* RKO (23/10/26 21:25) — T7.8 (P2): las funciones de este fichero escriben su FIFO como el asm de GXTransform.c del DOL
 * (las órdenes de libs/dolphin/src/gx/GXTransform.c, en el mismo orden, con los mismos tamaños y valores), por
 * include/guest/gxfifo.h y las macros GX_WRITE_* de gx_interno.h (gxi_write_*). Los floats que el SDK copia con
 * psq_l/psq_st o lfs/stfs (matrices, proyección) van como sus 32 bits (gu32): el intérprete de ppcdiff y el hardware los
 * copian exactos, NaN incluidos. Validado con ppcdiff --fifo (docs/ppcdiff.md, «T7.8»). */

/* __GXSetMatrixIndex (fn_80186A18): con idx < 5 (con signo, cmpwi) CP 0x30 y XF 0x1018 con matIdxA; si no, CP 0x40 y XF
 * 0x1019 con matIdxB (leído una vez); bpSentNot = 1 */
void guest___GXSetMatrixIndex(u32 idx) {
    u32 g = gxd();

    if ((s32)idx < 5) {
        u32 a = DP(gu32, g + GXD_MATIDXA)->v;

        gxi_write_cp_reg(0x30, a);
        gxi_write_xf_reg(0x18, a);
    } else {
        u32 b = DP(gu32, g + GXD_MATIDXB)->v;

        gxi_write_cp_reg(0x40, b);
        gxi_write_xf_reg(0x19, b);
    }
    gxd16(GXD_BPSENTNOT)->v = 1;
}

/* C real: matIdxA bits 0-5 y __GXSetMatrixIndex(0) */
void GXSetCurrentMtx(u32 id) {
    gx_ins(gxd() + GXD_MATIDXA, 0, 6, id);
    guest___GXSetMatrixIndex(0);
}

/* RKO (23/10/26 21:25) — T7.8 (P2): las palabras w[ix[0..n-1]] de una matriz de consola, como sus 32 bits */
static void gxt_mtx_words(const void* mtx, const u8* ix, u32 n) {
    const gu32* m = (const gu32*)mtx;
    u32 i;

    for (i = 0; i < n; i++) gxfifo_u32(m[ix[i]].v);
}
static const u8 gxt_ix34[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
static const u8 gxt_ix33[9] = {0, 1, 2, 4, 5, 6, 8, 9, 10}; /* la 3×3 de una 3×4 (WriteMTXPS3x3from3x4) */

/* XF 0xB0000 | id·4 (12 palabras) y la matriz 3×4 (6 psq_st) */
void GXLoadPosMtxImm(Mtx mtx, u32 id) {
    gxfifo_u8(0x10);
    gxfifo_u32((id << 2) | 0xB0000u);
    gxt_mtx_words(mtx, gxt_ix34, 12);
}
/* RKO (02/10/26 19:49) — T5.49: GXLoadNrmMtxImm solo escribe en la FIFO (comando 0x10 + 9 floats)
 * RKO (23/10/26 21:25) — T7.8 (P2): XF 0x80000 | (id·3 + 0x400) (9 palabras) y la 3×3 de la 3×4 (psq_st + stfs ×3) */
void GXLoadNrmMtxImm(Mtx mtx, u32 id) {
    gxfifo_u8(0x10);
    gxfifo_u32((id * 3u + 0x400u) | 0x80000u);
    gxt_mtx_words(mtx, gxt_ix33, 9);
}

/* XF de la matriz de textura: dirección id·4 (o (id - 0x40)·4 + 0x500 con id >= 0x40, sin signo) y cuenta - 1 = 7 si
 * type == 1 (2×4) o 11 en otro caso; escribe 12 palabras si type == 0 (3×4) y 8 en otro caso (como el asm: con type = 2
 * la cabecera dice 12 y van 8). */
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type) {
    u32 addr = id >= 0x40 ? ((id - 0x40) << 2) + 0x500 : id << 2;
    u32 count = type == 1 ? 8 : 12;

    gxfifo_u8(0x10);
    gxfifo_u32(addr | ((count - 1) << 16));
    gxt_mtx_words(mtx, gxt_ix34, type == 0 ? 12 : 8);
}

/* __GXSetProjection (en línea en el DOL): XF 0x61020 (7 palabras), los 6 parámetros de __GXData (psq_l/psq_st) y el tipo */
static void gxt_set_projection(void) {
    u32 g = gxd(), i;

    gxfifo_u8(0x10);
    gxfifo_u32(0x61020u);
    for (i = 0; i < 6; i++) gxfifo_u32(DP(gu32, g + GXD_PROJMTX + (i << 2))->v);
    gxfifo_u32(DP(gu32, g + GXD_PROJTYPE)->v);
}

/* C real: tipo y los 6 parámetros de la proyección (m[0][0], m[1][1], m[2][2], m[2][3] y, según el tipo, m[0][3]/m[1][3]
 * en la ortográfica (type == 1) o m[0][2]/m[1][2] en el resto). Después la FIFO (XF 0x1020, solo lee __GXData) y
 * bpSentNot = 1. */
void GXSetProjection(void* mtx44, u32 type) {
    const gf32* m = (const gf32*)mtx44;
    u32 g = gxd();

    DP(gu32, g + GXD_PROJTYPE)->v = type;
    DP(gf32, g + GXD_PROJMTX + 0x00)->v = m[0].v;
    DP(gf32, g + GXD_PROJMTX + 0x08)->v = m[5].v;
    DP(gf32, g + GXD_PROJMTX + 0x10)->v = m[10].v;
    DP(gf32, g + GXD_PROJMTX + 0x14)->v = m[11].v;
    if (type == 1) {
        DP(gf32, g + GXD_PROJMTX + 0x04)->v = m[3].v;
        DP(gf32, g + GXD_PROJMTX + 0x0C)->v = m[7].v;
    } else {
        DP(gf32, g + GXD_PROJMTX + 0x04)->v = m[2].v;
        DP(gf32, g + GXD_PROJMTX + 0x0C)->v = m[6].v;
    }
    gxt_set_projection();
    gxd16(GXD_BPSENTNOT)->v = 1;
}

/* RKO (23/10/26 21:25) — T7.8 (P2): GXSetProjectionv (80186540, era UNIMPL): tipo = 0 si ptr[0] == 0.0 (fcmpu; NaN → 1),
 * los 6 parámetros ptr[1..6] copiados con psq_l/psq_st (bits exactos), __GXSetProjection y bpSentNot = 1 */
void GXSetProjectionv(const f32* ptr) {
    const gu32* p = (const gu32*)ptr;
    u32 g = gxd(), i, w[6];

    DP(gu32, g + GXD_PROJTYPE)->v = ((const gf32*)ptr)->v == 0.0f ? 0 : 1;
    for (i = 0; i < 6; i++) w[i] = p[1 + i].v; /* los 3 psq_l antes de los psq_st */
    for (i = 0; i < 6; i++) DP(gu32, g + GXD_PROJMTX + (i << 2))->v = w[i];
    gxt_set_projection();
    gxd16(GXD_BPSENTNOT)->v = 1;
}

/* __GXSetViewport (8018679C): XF 0x5101A (6 palabras) con la escala y el origen del viewport de __GXData: sx = wd·0.5,
 * sy = -ht·0.5, sz = far·zScale - near·zScale, ox = 342 + (left + sx), oy = 342 + (top + ht·0.5) y oz = far·zScale +
 * zOffset, en simple y con los operandos del asm (frA primero; fmuls por 0.5 en vez del /2 del SDK). No escribe en RAM.
 * RKO (23/10/26 21:25) — T7.8 (P2): antes era un shim nulo. */
void guest___GXSetViewport(void) {
    u32 g = gxd();
    f32 left = DP(gf32, g + GXD_VPLEFT + 0x00)->v, top = DP(gf32, g + GXD_VPLEFT + 0x04)->v;
    f32 wd = DP(gf32, g + GXD_VPLEFT + 0x08)->v, ht = DP(gf32, g + GXD_VPLEFT + 0x0C)->v;
    f32 nearz = DP(gf32, g + GXD_VPLEFT + 0x10)->v, farz = DP(gf32, g + GXD_VPLEFT + 0x14)->v;
    f32 zoff = DP(gf32, g + GXD_ZOFFSET)->v, zsc = DP(gf32, g + GXD_ZSCALE)->v;
    f32 sx = PPC_FMULS(wd, 0.5f), sy = PPC_FMULS(-ht, 0.5f), hy = PPC_FMULS(ht, 0.5f);
    f32 zmax = PPC_FMULS(farz, zsc), zmin = PPC_FMULS(nearz, zsc);

    gxfifo_u8(0x10);
    gxfifo_u32(0x5101Au);
    gxfifo_f32(sx);
    gxfifo_f32(sy);
    gxfifo_f32(PPC_FSUBS(zmax, zmin));
    gxfifo_f32(PPC_FADDS(342.0f, PPC_FADDS(left, sx)));
    gxfifo_f32(PPC_FADDS(342.0f, PPC_FADDS(top, hy)));
    gxfifo_f32(PPC_FADDS(zmax, zoff));
}

/* C real: los 6 floats del viewport en __GXData (+0x4F4), __GXSetViewport y bpSentNot = 1 */
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz) {
    u32 g = gxd();

    DP(gf32, g + GXD_VPLEFT + 0x00)->v = left;
    DP(gf32, g + GXD_VPLEFT + 0x04)->v = top;
    DP(gf32, g + GXD_VPLEFT + 0x08)->v = wd;
    DP(gf32, g + GXD_VPLEFT + 0x0C)->v = ht;
    DP(gf32, g + GXD_VPLEFT + 0x10)->v = nearz;
    DP(gf32, g + GXD_VPLEFT + 0x14)->v = farz;
    guest___GXSetViewport();
    gxd16(GXD_BPSENTNOT)->v = 1;
}

/* C real: suScis0 = arriba/izquierda y suScis1 = abajo/derecha (inclusive), cada coordenada + 342 en 11 bits (aritmética
 * de 32 bits como el asm); cada campo se lee, inserta y escribe por separado. A la FIFO y bpSentNot = 0. */
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht) {
    u32 g = gxd();
    u32 t = top + 0x156, l = left + 0x156;

    gx_ins(g + GXD_SUSCIS0, 0, 11, t);
    gx_ins(g + GXD_SUSCIS0, 12, 11, l);
    gx_ins(g + GXD_SUSCIS1, 0, 11, t + (ht - 1));
    gx_ins(g + GXD_SUSCIS1, 12, 11, l + (wd - 1));
    gxi_write_ras_reg(DP(gu32, g + GXD_SUSCIS0)->v); /* RKO (23/10/26 21:25) — T7.8 (P2): BP 0x20 y 0x21 */
    gxi_write_ras_reg(DP(gu32, g + GXD_SUSCIS1)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* RKO (23/10/26 21:25) — T7.8 (P2): GXSetScissorBoxOffset (801869B0, era UNIMPL): BP 0x59 con (x + 342) >> 1 en los bits
 * 0-9 y (y + 342) >> 1 en los 10-19 (en u32, como addi + rlwimi); bpSentNot = 0 */
void GXSetScissorBoxOffset(s32 x_off, s32 y_off) {
    u32 hx = (((u32)x_off + 0x156u) >> 1) & 0x3FF, hy = (((u32)y_off + 0x156u) >> 1) & 0x3FF;

    gxi_write_ras_reg(0x59000000u | (hy << 10) | hx);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* RKO (23/10/26 21:25) — T7.8 (P2): GXSetClipMode (801869F0, era UNIMPL): XF 0x1005 = mode y bpSentNot = 1 */
void GXSetClipMode(u32 mode) {
    gxi_write_xf_reg(0x05, mode);
    gxd16(GXD_BPSENTNOT)->v = 1;
}

/* RKO (04/10/26 09:34) — T5.53: lectores de la proyección, el viewport y el scissor que guardan las funciones de arriba
 * (GXTransform.c del SDK; GXProject lo llaman 108 sitios del DOL y GXGetProjectionv/GXGetViewportv 37 cada uno) y
 * GXSetViewportJitter (cobj.c). C real desde el asm; validado con ppcdiff (--tu port/src/os/gx.c). */

/* C real: como GXSetViewport, con top - 0.5 (fsubs) si field == 0 */
void GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field) {
    if (field == 0) top = top - 0.5f;
    GXSetViewport(left, top, wd, ht, nearz, farz);
}

/* C real: p[0] = 1.0 si la proyección es ortográfica (tipo != 0) o 0.0, y p[1..6] = los 6 parámetros de __GXData
 * (psq_l/psq_st: copia exacta de los bits) */
void GXGetProjectionv(f32* p) {
    gu32* d = (gu32*)p;
    u32 g = gxd(), i, w[6];

    ((gf32*)p)->v = DP(gu32, g + GXD_PROJTYPE)->v != 0 ? 1.0f : 0.0f;
    g = gxd();
    for (i = 0; i < 6; i++) w[i] = DP(gu32, g + GXD_PROJMTX + (i << 2))->v; /* los 3 psq_l antes de los psq_st */
    for (i = 0; i < 6; i++) d[1 + i].v = w[i];
}

/* C real: vp[0..5] = left, top, wd, ht, nearz, farz de __GXData (copia exacta de los bits) */
void GXGetViewportv(f32* vp) {
    gu32* d = (gu32*)vp;
    u32 g = gxd(), i, w[6];

    for (i = 0; i < 6; i++) w[i] = DP(gu32, g + GXD_VPLEFT + (i << 2))->v; /* los 3 psq_l antes de los psq_st */
    for (i = 0; i < 6; i++) d[i].v = w[i];
}

/* C real: inversa de GXSetScissor desde suScis0/suScis1 (11 bits, - 342; ancho y alto inclusive + 1), en u32 */
void GXGetScissor(u32* left, u32* top, u32* wd, u32* ht) {
    u32 g = gxd();
    u32 s0 = DP(gu32, g + GXD_SUSCIS0)->v, s1 = DP(gu32, g + GXD_SUSCIS1)->v;
    u32 l = (s0 >> 12) & 0x7FF, t = s0 & 0x7FF;

    ((gu32*)left)->v = l - 0x156;
    ((gu32*)top)->v = t - 0x156;
    ((gu32*)wd)->v = ((s1 >> 12) & 0x7FF) - l + 1;
    ((gu32*)ht)->v = (s1 & 0x7FF) - t + 1;
}

/* C real: proyecta (x, y, z) con la matriz de modelo-vista mtx (3×4), el vector de proyección pm (7 floats, como el de
 * GXGetProjectionv: pm[0] == 0 → perspectiva, con w = 1/-ez; si no, ortográfica, w = 1) y el viewport vp (6 floats) a
 * coordenadas de pantalla sx, sy, sz. Todo en simple (fmuls/fadds/fdivs), con los operandos en el orden del asm; vp se
 * lee entre las escrituras como en el asm.
 * RKO (10/10/26 16:18) — T5.60: cada operación con PPC_FMULS/PPC_FADDS/PPC_FSUBS/PPC_FDIVS (ppcfp.h), con el
 * primer argumento = frA del asm. Con + y * planos, GCC conmutaba operandos y con dos NaN salía el de frB: con ppcdiff
 * --strict-nan, 1 DISTINTO de 2000 sola y 61 en fn_8014D41C (code_8014cb78.c), que la sigue (aviso de T5.59). */
void GXProject(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz) {
    const gf32* m = (const gf32*)mtx;
    const gf32* p = (const gf32*)pm;
    const gf32* v = (const gf32*)vp;
    f32 ex, ey, ez, xc, yc, zc, w, a;

    /* RKO (26/11/26 16:39) — T9.4 (A): O2: el lote exacto (port/src/os/ppcfp_lote.c); si cae (o con SCON4_O2=lento), la vía de siempre */
    if (ppcfp_lote_on() && ppcfp_lote_project(x, y, z, mtx, pm, vp, sx, sy, sz)) return;
    ex = PPC_FADDS(m[3].v, PPC_FADDS(PPC_FMULS(m[2].v, z), PPC_FADDS(PPC_FMULS(m[0].v, x), PPC_FMULS(m[1].v, y))));
    ey = PPC_FADDS(m[7].v, PPC_FADDS(PPC_FMULS(m[6].v, z), PPC_FADDS(PPC_FMULS(m[4].v, x), PPC_FMULS(m[5].v, y))));
    ez = PPC_FADDS(m[11].v, PPC_FADDS(PPC_FMULS(m[10].v, z), PPC_FADDS(PPC_FMULS(m[8].v, x), PPC_FMULS(m[9].v, y))));
    if (0.0f == p[0].v) { /* fcmpu + bne: con NaN, ortográfica */
        w = PPC_FDIVS(1.0f, -ez);
        xc = PPC_FADDS(PPC_FMULS(ex, p[1].v), PPC_FMULS(ez, p[2].v));
        yc = PPC_FADDS(PPC_FMULS(ey, p[3].v), PPC_FMULS(ez, p[4].v));
        zc = PPC_FADDS(p[6].v, PPC_FMULS(ez, p[5].v));
    } else {
        xc = PPC_FADDS(p[2].v, PPC_FMULS(ex, p[1].v));
        yc = PPC_FADDS(p[4].v, PPC_FMULS(ey, p[3].v));
        w = 1.0f;
        zc = PPC_FADDS(p[6].v, PPC_FMULS(ez, p[5].v));
    }
    a = v[2].v;
    ((gf32*)sx)->v = PPC_FADDS(PPC_FMULS(a, 0.5f), PPC_FADDS(v[0].v, PPC_FMULS(w, PPC_FMULS(PPC_FMULS(xc, a), 0.5f))));
    a = v[3].v;
    ((gf32*)sy)->v = PPC_FADDS(PPC_FMULS(a, 0.5f), PPC_FADDS(v[1].v, PPC_FMULS(w, PPC_FMULS(PPC_FMULS(-yc, a), 0.5f))));
    a = v[5].v;
    ((gf32*)sz)->v = PPC_FADDS(a, PPC_FMULS(w, PPC_FMULS(zc, PPC_FSUBS(a, v[4].v))));
}
