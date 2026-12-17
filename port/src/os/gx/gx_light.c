/* RKO (23/10/26 21:05) — T7.8: luces y canales de color (GXLight.c del SDK, libs/dolphin/src/gx/GXLight.c). Partido de
 * port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de gx.c cuya homóloga está en GXLight.c, en el
 * orden de gx.c y con sus comentarios. Lo compartido (__GXData, ayudantes, prototipos entre ficheros) está en
 * gx_interno.h. */
#include "gx_interno.h"

/* RKO (30/09/26 22:37) — T5.45: GXLightObj (GXLight.c del SDK). El objeto vive en RAM de consola (lo rellena HSD_LObj):
 * C real en big-endian con la misma aritmética que el asm del DOL (simple, sin FMA; MWCC pasa a multiplicar por 1/d en
 * GXInitLightSpot). GXLoadLightObjImm solo escribe en la FIFO (0xCC008000) y en __GXData: shim nulo hasta F7.
 * RKO (24/10/26 18:45) — T7.9 (R): ya no es un shim nulo: GXLoadLightObjImm escribe su FIFO desde T7.9 (más abajo). */

typedef struct DISC_STRUCT GXLightObjBE {
    u8 pad00[0xC];
    u8 color[4]; /* 0x0C */
    f32 a[3];    /* 0x10 atenuación angular */
    f32 k[3];    /* 0x1C atenuación por distancia */
    f32 pos[3];  /* 0x28 */
    f32 dir[3];  /* 0x34 (negada) */
} GXLightObjBE;
GMEM_ASSERT_SIZE(GXLightObjBE, 0x40);

void GXInitLightAttn(GXLightObj* l, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    GXLightObjBE* o = (GXLightObjBE*)l;

    o->a[0] = a0;
    o->a[1] = a1;
    o->a[2] = a2;
    o->k[0] = k0;
    o->k[1] = k1;
    o->k[2] = k2;
}

/* RKO (22/10/26 11:20) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f32 msl_cosf(f32 x);
/* spot: 0 OFF, 1 FLAT, 2 COS, 3 COS2, 4 SHARP, 5 RING1, 6 RING2 (cmplwi: fuera de 0..6 = OFF) */
void GXInitLightSpot(GXLightObj* l, f32 cutoff, u32 spot) {
    GXLightObjBE* o = (GXLightObjBE*)l;
    f32 cr, inv, d, a0, a1, a2;

    if (cutoff <= 0.0f || cutoff > 90.0f) spot = 0;
    cr = msl_cosf((3.1415927f * cutoff) / 180.0f); /* cosf de MSL = frsp(cos(double)) */
    switch (spot) {
    case 1:
        a0 = -1000.0f * cr;
        a1 = 1000.0f;
        a2 = 0.0f;
        break;
    case 2:
        inv = 1.0f / (1.0f - cr);
        a0 = -cr * inv;
        a1 = inv;
        a2 = 0.0f;
        break;
    case 3:
        inv = 1.0f / (1.0f - cr);
        a0 = 0.0f;
        a1 = -cr * inv;
        a2 = inv;
        break;
    case 4:
        d = (1.0f - cr) * (1.0f - cr);
        inv = 1.0f / d;
        a0 = inv * (cr * (cr - 2.0f));
        a1 = 2.0f * inv;
        a2 = -inv;
        break;
    case 5:
        d = (1.0f - cr) * (1.0f - cr);
        inv = 1.0f / d;
        a2 = -4.0f * inv;
        a0 = a2 * cr;
        a1 = (4.0f * (1.0f + cr)) * inv;
        break;
    case 6:
        d = (1.0f - cr) * (1.0f - cr);
        inv = 1.0f / d;
        a0 = 1.0f - inv * ((2.0f * cr) * cr);
        a1 = (4.0f * cr) * inv;
        a2 = -2.0f * inv;
        break;
    default:
        a0 = 1.0f;
        a1 = 0.0f;
        a2 = 0.0f;
        break;
    }
    o->a[0] = a0;
    o->a[1] = a1;
    o->a[2] = a2;
}

/* dist: 0 OFF, 1 GENTLE, 2 MEDIUM, 3 STEEP (cmpwi: negativos y ≥ 4 = OFF) */
void GXInitLightDistAttn(GXLightObj* l, f32 ref_dist, f32 ref_br, s32 dist) {
    GXLightObjBE* o = (GXLightObjBE*)l;
    f32 k0, k1, k2, t;

    if (ref_dist < 0.0f) dist = 0;
    if (ref_br <= 0.0f || ref_br >= 1.0f) dist = 0;
    switch (dist) {
    case 1:
        k0 = 1.0f;
        k1 = (1.0f - ref_br) / (ref_br * ref_dist);
        k2 = 0.0f;
        break;
    case 2:
        t = ref_br * ref_dist;
        k0 = 1.0f;
        k1 = (0.5f * (1.0f - ref_br)) / t;
        k2 = (0.5f * (1.0f - ref_br)) / (ref_dist * t);
        break;
    case 3:
        k0 = 1.0f;
        k1 = 0.0f;
        k2 = (1.0f - ref_br) / (ref_dist * (ref_br * ref_dist));
        break;
    default:
        k0 = 1.0f;
        k1 = 0.0f;
        k2 = 0.0f;
        break;
    }
    o->k[0] = k0;
    o->k[1] = k1;
    o->k[2] = k2;
}

void GXInitLightPos(GXLightObj* l, f32 x, f32 y, f32 z) {
    GXLightObjBE* o = (GXLightObjBE*)l;

    o->pos[0] = x;
    o->pos[1] = y;
    o->pos[2] = z;
}

void GXInitLightDir(GXLightObj* l, f32 nx, f32 ny, f32 nz) {
    GXLightObjBE* o = (GXLightObjBE*)l;

    o->dir[0] = -nx;
    o->dir[1] = -ny;
    o->dir[2] = -nz;
}

/* El DOL pasa el GXColor por referencia (r4 → copia en la pila); el port, por valor (firma de initialize.c). */
void GXInitLightColor(GXLightObj* l, GXColor c) {
    GXLightObjBE* o = (GXLightObjBE*)l;

    o->color[0] = c.r;
    o->color[1] = c.g;
    o->color[2] = c.b;
    o->color[3] = c.a;
}

/* RKO (24/10/26 17:24) — T7.9 (P2): la FIFO de las luces y los canales, como el SDK (GXLight.c casa en G4NJDA; la verdad
 * es el asm, build/G4NJDA/asm/dolphin/gx/GXLight.s). GXLoadLightObjImm deja de ser nulo; GXSetChanCtrl, GXSetNumChans y
 * GXSetChanAmb/MatColor escriben sus XF. */

/* GXLoadLightObjImm (80183E1C): la luz entera a la memoria de luces del XF. idx = (31 - cntlzw(light)) & 7 (la máscara
 * GX_LIGHTn → n; light = 0 da 7, como el asm); XF 0x10 de 16 palabras (cuenta 15 en los bits 16-19) desde 0x600 + idx·16:
 * tres ceros, el color (+0xC) y los 12 floats de +0x10 a +0x3C (a, k, pos y dir) tal cual. El asm los copia con psq_l/
 * psq_st de tipo float, que no tocan los bits: aquí van como palabras (un NaN o un subnormal llegan igual). bpSentNot = 1. */
void GXLoadLightObjImm(GXLightObj* l, int id) {
    gu32* o = (gu32*)l;
    u32 light = (u32)id, i;
    u32 idx = (31u - (light ? (u32)__builtin_clz(light) : 32u)) & 7u;

    gxfifo_u8(0x10);
    gxfifo_u32(((idx << 4) + 0x600u) | 0xF0000u);
    gxfifo_u32(0);
    gxfifo_u32(0);
    gxfifo_u32(0);
    gxfifo_u32(o[3].v);
    for (i = 4; i < 16; i++) gxfifo_u32(o[i].v);
    gxd16(GXD_BPSENTNOT)->v = 1;
}

/* C real (mínimo): el registro de canal (XF 0x100E+chan; con COLOR0A0/COLOR1A1 también el de alfa) solo va a la FIFO;
 * en RAM, bpSentNot = 1. */
/* RKO (24/10/26 17:24) — T7.9 (P2): ya lo escribe (801840A4): el registro se arma como el asm (bit 0 mat_src, 1 enable,
 * 2-5 light_mask & 0xF, 6 amb_src, 7-8 diff_fn o 0 si attn_fn = 0, 9 attn_fn != 2, 10 attn_fn != 0, 11-14 light_mask >> 4)
 * y va a XF 0x100E + (chan & 3); con chan = 4 (COLOR0A0) también a 0x1010 y con 5 (COLOR1A1) a 0x1011 (con signo). */
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn) {
    u32 reg = 0;

    reg = gx_field(reg, 1, 1, enable);
    reg = gx_field(reg, 0, 1, (u32)mat_src);
    reg = gx_field(reg, 6, 1, (u32)amb_src);
    reg = gx_field(reg, 7, 2, attn_fn == 0 ? 0u : (u32)diff_fn);
    reg = gx_field(reg, 9, 1, attn_fn != 2);
    reg = gx_field(reg, 10, 1, attn_fn != 0);
    reg = gx_field(reg, 2, 4, light_mask & 0xF);
    reg = gx_field(reg, 11, 4, (light_mask >> 4) & 0xF);
    gxi_write_xf_reg(0x0E + ((u32)chan & 3), reg);
    if (chan == 4)
        gxi_write_xf_reg(0x10, reg);
    else if (chan == 5)
        gxi_write_xf_reg(0x11, reg);
    gxd16(GXD_BPSENTNOT)->v = 1;
}

/* C real: genMode bits 4-6 y dirtyState |= 4; el XF 0x1009 va a la FIFO */
/* RKO (24/10/26 17:24) — T7.9 (P2): y ya lo escribe, entre los dos (XF 0x1009 = n, el u8 entero, como el clrlwi del asm). */
void GXSetNumChans(u8 n) {
    gx_ins(gxd() + GXD_GENMODE, 4, 3, n);
    gxi_write_xf_reg(0x09, n);
    gx_dirty(0x4);
}

/* C real: color de material del canal en ambColor/matColor de __GXData (+0xB0 canal 0, +0xB4 canal 1; el XF 0x100C +
 * canal va a la FIFO). COLOR0/COLOR1 (0/1) cambian RGB y conservan el alfa; ALPHA0/ALPHA1 (2/3) solo el alfa;
 * COLOR0A0/COLOR1A1 (4/5) la palabra entera. Otro canal (< 0 o > 5): no hace nada. bpSentNot = 1 antes de guardar. */
/* RKO (03/10/26 14:56) — T5.51: el cuerpo pasa a gx_chan_color, común con GXSetChanAmbColor (mismo asm con otra base). */
/* RKO (24/10/26 17:24) — T7.9 (P2): y escribe su XF antes de guardar, como el asm: 0x1000 + xf + idx (xf = 0x0A ambiente,
 * 0x0C material) con el registro ya armado; luego bpSentNot = 1 y ambColor/matColor[idx]. */
static void gx_chan_color(u32 base, u32 xf, s32 chan, GXColor color) {
    u32 c = ((u32)color.r << 24) | ((u32)color.g << 16) | ((u32)color.b << 8) | color.a;
    u32 g, idx, r;

    switch (chan) {
    case 0:
        idx = 0;
        r = (gxd32(base)->v & 0xFFu) | (c & 0xFFFFFF00u);
        break;
    case 1:
        idx = 1;
        r = (gxd32(base + 4)->v & 0xFFu) | (c & 0xFFFFFF00u);
        break;
    case 2:
        idx = 0;
        r = (gxd32(base)->v & 0xFFFFFF00u) | color.a;
        break;
    case 3:
        idx = 1;
        r = (gxd32(base + 4)->v & 0xFFFFFF00u) | color.a;
        break;
    case 4:
        idx = 0;
        r = c;
        break;
    case 5:
        idx = 1;
        r = c;
        break;
    default:
        return;
    }
    gxi_write_xf_reg(xf + idx, r);
    g = gxd();
    DP(gu16, g + GXD_BPSENTNOT)->v = 1;
    DP(gu32, g + (idx << 2) + base)->v = r;
}

void GXSetChanMatColor(s32 chan, GXColor color) { gx_chan_color(0xB0, 0x0C, chan, color); }

/* RKO (03/10/26 14:56) — T5.51: GXSetChanAmbColor, C real: como GXSetChanMatColor sobre ambColor de __GXData (+0xA8
 * canal 0, +0xAC canal 1; el XF 0x100A + canal va a la FIFO). */
void GXSetChanAmbColor(s32 chan, GXColor color) { gx_chan_color(0xA8, 0x0A, chan, color); }
