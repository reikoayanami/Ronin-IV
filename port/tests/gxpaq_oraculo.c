/* RKO (27/11/26 22:53) — T9.9a (B): el oráculo independiente de triángulos (contrato en gxpaq_oraculo.h). SIN leer port/src/gfx/gxpaq.c.
 *
 * FUENTES de la semántica de GX (lo que hace el hardware con cada vértice; cada decisión, con la suya):
 *  [Y]   YAGCD (Yet Another GameCube Documentation, «CP registers» y «XF registers»): disposición de VCD_LO/HI (0x50/0x60) y VAT_A/B/C
 *        (0x70/0x80/0x90 + v), el orden de los atributos dentro del vértice (PNMTXIDX, TEX0-7MTXIDX, POS, NRM, CLR0, CLR1, TEX0-7), los
 *        formatos (componente u8 s8 u16 s16 f32; color RGB565 RGB8 RGBX8 RGBA4 RGBA6 RGBA8), el «shift» (frac) de POS y TEX y la fracción
 *        FIJA de las normales (6 bits con 8 bits, 14 con 16), las matrices por defecto de MATINDEX_A/B y numTexGens (XF 0x103F).
 *  [SDK] libs/dolphin/src/gx: GXTransform.c (GXLoadPosMtxImm: addr = id·4, 12 palabras; GXLoadNrmMtxImm: addr = id·3 + 0x400, 9 palabras;
 *        GXLoadTexMtxImm: addr = id·4, 8 o 12; GXSetCurrentMtx / __GXSetMatrixIndex: el índice por defecto va a CP 0x30/0x40 y a XF
 *        0x1018/0x1019 con los mismos bits), GXAttr.c (GXSetVtxAttrFmt: el bit 30 de VAT_A, ByteDequant, siempre a 1).
 *  [F7]  docs/f7/imagen.md y la cabecera de gxdec.c: direcciones físicas (& 0x3FFFFFFF), paso de 8 bits, formatos 5-7 como f32 y colores 6-7
 *        de 4 bytes como RGBA8 (lo que hace gxdec; ninguna .dff los usa: ver el censo).
 *  [GXE] port/src/gfx/gxestado.h (contrato de T9.8): «el hardware no dibuja un primitivo incompleto» (QUADS n − n % 4, TRIANGLES n − n % 3,
 *        STRIP/FAN nada con < 3, LINES n − n % 2, LINESTRIP nada con < 2). Aquí se calcula aparte (sin llamar a gxestado).
 * Decisiones (las mismas que tiene que tomar gxpaq; acordadas en AVISOS):
 *  - Entero con frac → (float)(v · 2^−frac), exacto (|v| < 2^24 y la potencia de 2 no desnormaliza: frac ≤ 31); aquí dividiendo en double por 2^frac y
 *    pasando a float, a propósito distinto de una tabla de escalas. f32 (y 5-7): los bits tal cual (NaN incluido).
 *  - Normales: frac 6 (s8/u8) o 14 (s16/u16) [Y]; u8/u16 no los usa el SDK para normales (se cuentan: censo.nrm_sin_signo).
 *  - Colores: expansión del hardware replicando los bits altos [Y]: 5 bits x → x<<3 | x>>2, 6 → x<<2 | x>>4, 4 → x<<4 | x; sin alfa → 255.
 *    El formato manda (el bit cnt RGB/RGBA no cambia lo que se lee; se cuenta si no casa: censo.clr_cnt_raro).
 *  - NBT: 9 componentes seguidas (N, B, T). NBT3 (indexado, bit 31 de VAT_A): tres índices; la parte j sale de base + idx_j·paso + j·3·tamaño
 *    de componente (el elemento del array es NBT entero y cada índice elige el suyo; así lo leen Dolphin y aurora: referencia de semántica,
 *    no de código).
 *  - Quads: (0,1,2) y (0,2,3) por quad [Y: el quad se parte por la diagonal 0-2; aurora y Dolphin igual]. QUADS2 = QUADS (gxdec.h).
 *    Strip: el triángulo i es (i, i+1, i+2) si i es par y (i+1, i, i+2) si es impar (el giro se conserva). Fan: (0, i+1, i+2).
 *  - Matrices: PNMTXIDX/TEXnMTXIDX del vértice (6 bits: el XF solo tiene 64 filas; censo.mtxidx_alto si el byte pasa de 63) o, si el
 *    vértice no lo lleva, el de CP 0x30/0x40 (el que inserta el cargador de vértices del CP; censo si difiere de XF 0x1018/0x1019).
 *    m_tex solo para n < numTexGens (XF 0x103F & 0xF, a lo sumo 8). */
#include "gxpaq_oraculo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t be16(const uint8_t* p) { return ((uint32_t)p[0] << 8) | p[1]; }
static uint32_t be32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}
static uint32_t f2u(float f) {
    uint32_t w;
    memcpy(&w, &f, 4);
    return w;
}

static unsigned tam_comp(unsigned fmt) { return fmt <= 1 ? 1u : fmt <= 3 ? 2u : 4u; }
static unsigned tam_color(unsigned fmt) {
    static const uint8_t t[8] = {2, 3, 4, 2, 3, 4, 4, 4};
    return t[fmt & 7u];
}

uint32_t gxor_comp(const uint8_t* p, unsigned fmt, unsigned frac) {
    long v;
    switch (fmt) {
    case 0: v = p[0]; break;
    case 1: v = (long)(int8_t)p[0]; break;
    case 2: v = (long)be16(p); break;
    case 3: v = (long)(int16_t)be16(p); break;
    default: return be32(p); /* f32 y 5-7 [F7] */
    }
    return f2u((float)((double)v / (double)(1ull << (frac & 31u)))); /* exacto en double y al pasar a float (|v| < 2^17) */
}

void gxor_color(const uint8_t* p, unsigned fmt, uint8_t o[4]) {
    uint32_t w;
    switch (fmt) {
    case 0: /* RGB565 */
        w = be16(p);
        o[0] = (uint8_t)(((w >> 11) & 31u) << 3 | ((w >> 11) & 31u) >> 2);
        o[1] = (uint8_t)(((w >> 5) & 63u) << 2 | ((w >> 5) & 63u) >> 4);
        o[2] = (uint8_t)((w & 31u) << 3 | (w & 31u) >> 2);
        o[3] = 255;
        break;
    case 1: /* RGB8 */
        o[0] = p[0], o[1] = p[1], o[2] = p[2], o[3] = 255;
        break;
    case 2: /* RGBX8: el cuarto byte no cuenta */
        o[0] = p[0], o[1] = p[1], o[2] = p[2], o[3] = 255;
        break;
    case 3: /* RGBA4: RRRRGGGG BBBBAAAA */
        o[0] = (uint8_t)((p[0] >> 4) * 17u), o[1] = (uint8_t)((p[0] & 15u) * 17u);
        o[2] = (uint8_t)((p[1] >> 4) * 17u), o[3] = (uint8_t)((p[1] & 15u) * 17u);
        break;
    case 4: { /* RGBA6: 24 bits RRRRRRGG GGGGBBBB BBAAAAAA */
        unsigned k;
        w = ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | p[2];
        for (k = 0; k < 4; k++) {
            const uint32_t x = (w >> (18 - 6 * k)) & 63u;
            o[k] = (uint8_t)(x << 2 | x >> 4);
        }
        break;
    }
    default: /* RGBA8 y 6-7 [F7] */
        o[0] = p[0], o[1] = p[1], o[2] = p[2], o[3] = p[3];
        break;
    }
}

uint64_t gxor_mtx_hash(const uint32_t* w, unsigned n) {
    uint64_t h = 0xcbf29ce484222325ull;
    unsigned i, k;
    for (i = 0; i < n; i++)
        for (k = 0; k < 4; k++) h = (h ^ ((w[i] >> (24 - 8 * k)) & 0xFFu)) * 0x100000001b3ull;
    return h;
}

/* ---- la disposición del vértice, decodificada aquí desde VCD/VAT [Y] (y comparada con la de gxdec_vtx) ---- */
typedef struct Attr {
    unsigned tipo, cnt, fmt, frac, nbt3, tam, desp;
} Attr;

static uint32_t disposicion(const GxRegFile* r, unsigned vat, Attr a[GXDEC_NATTR], unsigned* bytedeq) {
    const uint32_t lo = r->cp[0x50], hi = r->cp[0x60], va = r->cp[0x70 + vat], vb = r->cp[0x80 + vat], vc = r->cp[0x90 + vat];
    /* TEXn: cnt, fmt y shift (frac) en VAT_A/B/C [Y] */
    const unsigned tcnt[8] = {(va >> 21) & 1u, vb & 1u, (vb >> 9) & 1u, (vb >> 18) & 1u, (vb >> 27) & 1u, (vc >> 5) & 1u, (vc >> 14) & 1u, (vc >> 23) & 1u};
    const unsigned tfmt[8] = {(va >> 22) & 7u, (vb >> 1) & 7u, (vb >> 10) & 7u, (vb >> 19) & 7u, (vb >> 28) & 7u, (vc >> 6) & 7u, (vc >> 15) & 7u, (vc >> 24) & 7u};
    const unsigned tfr[8] = {(va >> 25) & 31u, (vb >> 4) & 31u, (vb >> 13) & 31u, (vb >> 22) & 31u, vc & 31u, (vc >> 9) & 31u, (vc >> 18) & 31u, (vc >> 27) & 31u};
    unsigned i;
    uint32_t off = 0;
    memset(a, 0, sizeof(Attr) * GXDEC_NATTR);
    for (i = 0; i <= 8; i++) a[i].tipo = (lo >> i) & 1u;
    a[9].tipo = (lo >> 9) & 3u, a[10].tipo = (lo >> 11) & 3u, a[11].tipo = (lo >> 13) & 3u, a[12].tipo = (lo >> 15) & 3u;
    for (i = 0; i < 8; i++) a[13 + i].tipo = (hi >> (2 * i)) & 3u;
    a[9].cnt = va & 1u, a[9].fmt = (va >> 1) & 7u, a[9].frac = (va >> 4) & 31u;
    a[10].cnt = (va >> 9) & 1u, a[10].fmt = (va >> 10) & 7u;
    a[10].frac = a[10].fmt <= 1 ? 6u : a[10].fmt <= 3 ? 14u : 0u; /* fracción fija de las normales [Y] */
    a[10].nbt3 = a[10].tipo >= 2 && a[10].cnt == 1 && ((va >> 31) & 1u);
    a[11].cnt = (va >> 13) & 1u, a[11].fmt = (va >> 14) & 7u;
    a[12].cnt = (va >> 17) & 1u, a[12].fmt = (va >> 18) & 7u;
    for (i = 0; i < 8; i++) a[13 + i].cnt = tcnt[i], a[13 + i].fmt = tfmt[i], a[13 + i].frac = tfr[i];
    *bytedeq = (va >> 30) & 1u;
    for (i = 0; i < GXDEC_NATTR; i++) {
        unsigned t = 0;
        if (a[i].tipo == 0) t = 0;
        else if (i < 9) t = 1;
        else if (a[i].tipo >= 2) t = (a[i].tipo == 2 ? 1u : 2u) * (a[i].nbt3 ? 3u : 1u);
        else if (i == 9) t = (a[i].cnt ? 3u : 2u) * tam_comp(a[i].fmt);
        else if (i == 10) t = (a[i].cnt ? 9u : 3u) * tam_comp(a[i].fmt);
        else if (i <= 12) t = tam_color(a[i].fmt);
        else t = (a[i].cnt ? 2u : 1u) * tam_comp(a[i].fmt);
        a[i].tam = t, a[i].desp = off;
        off += t;
    }
    return off;
}

/* el elemento de un atributo: directo (en el vértice) o del array (física = base + idx·paso + extra) */
static const uint8_t* elemento(GxOraculo* o, const GxRegFile* r, const uint8_t* vtx, const Attr* a, unsigned attr, unsigned parte,
                               uint32_t extra, uint32_t tam) {
    uint32_t idx, arr = attr - 9u, fis;
    const uint8_t* p;
    if (a->tipo == 1) return vtx + a->desp;
    idx = a->tipo == 2 ? vtx[a->desp + parte] : be16(vtx + a->desp + 2u * parte);
    if (attr == 9 && idx == (a->tipo == 2 ? 0xFFu : 0xFFFFu)) o->censo.pos_idx_unos++;
    fis = (r->cp[0xA0 + arr] & 0x3FFFFFFFu) + idx * (r->cp[0xB0 + arr] & 0xFFu) + extra;
    p = gxdec_host(&o->dec.mem, fis, tam);
    if (p == NULL) o->censo.sin_memoria++;
    return p;
}

static int crecer(void** p, uint32_t* cap, uint32_t n, size_t tam) {
    if (n < *cap) return 1;
    {
        const uint32_t nc = *cap ? 2u * *cap : 4096u;
        void* q = realloc(*p, (size_t)nc * tam);
        if (q == NULL) return 0;
        *p = q, *cap = nc;
    }
    return 1;
}

/* convierte el vértice i del dibujo; devuelve su índice en o->vtx (o UINT32_MAX sin memoria) */
static uint32_t vertice(GxOraculo* o, const GxRegFile* r, const GxCmd* c, const Attr* a, uint32_t i) {
    const uint8_t* vtx = c->vtx + (size_t)i * c->vsz;
    GxCanVtx* v;
    unsigned k, j, ntg;
    uint32_t pn, tm[8];
    if (!crecer((void**)&o->vtx, &o->cap_vtx, o->n_vtx, sizeof(GxCanVtx))) return UINT32_MAX;
    v = &o->vtx[o->n_vtx];
    memset(v, 0, sizeof *v);
    /* POS (siempre en un dibujo de verdad; sin POS en el VCD el vértice no tiene posición: se deja npos = 0) */
    if (a[9].tipo) {
        const unsigned nc = a[9].cnt ? 3u : 2u, cs = tam_comp(a[9].fmt);
        const uint8_t* p = elemento(o, r, vtx, &a[9], 9, 0, 0, nc * cs);
        if (p != NULL)
            for (k = 0; k < nc; k++) v->pos[k] = gxor_comp(p + k * cs, a[9].fmt, a[9].frac);
        v->npos = (uint8_t)nc;
    }
    if (a[10].tipo) {
        const unsigned nc = a[10].cnt ? 9u : 3u, cs = tam_comp(a[10].fmt);
        if (a[10].nbt3) {
            for (j = 0; j < 3; j++) {
                const uint8_t* p = elemento(o, r, vtx, &a[10], 10, j, j * 3u * cs, 3u * cs);
                if (p != NULL)
                    for (k = 0; k < 3; k++) v->nrm[3 * j + k] = gxor_comp(p + k * cs, a[10].fmt, a[10].frac);
            }
        } else {
            const uint8_t* p = elemento(o, r, vtx, &a[10], 10, 0, 0, nc * cs);
            if (p != NULL)
                for (k = 0; k < nc; k++) v->nrm[k] = gxor_comp(p + k * cs, a[10].fmt, a[10].frac);
        }
        v->nnrm = (uint8_t)nc;
    }
    for (j = 0; j < 2; j++)
        if (a[11 + j].tipo) {
            const uint8_t* p = elemento(o, r, vtx, &a[11 + j], 11 + j, 0, 0, tam_color(a[11 + j].fmt));
            if (p != NULL) gxor_color(p, a[11 + j].fmt, v->clr[j]);
            v->hay_clr |= (uint8_t)(1u << j);
        }
    for (j = 0; j < 8; j++)
        if (a[13 + j].tipo) {
            const unsigned nc = a[13 + j].cnt ? 2u : 1u, cs = tam_comp(a[13 + j].fmt);
            const uint8_t* p = elemento(o, r, vtx, &a[13 + j], 13 + j, 0, 0, nc * cs);
            if (p != NULL)
                for (k = 0; k < nc; k++) v->tex[j][k] = gxor_comp(p + k * cs, a[13 + j].fmt, a[13 + j].frac);
            v->ntex[j] = (uint8_t)nc;
        }
    /* matrices por valor */
    pn = r->cp[0x30] & 63u;
    for (j = 0; j < 8; j++) tm[j] = j < 4 ? (r->cp[0x30] >> (6 + 6 * j)) & 63u : (r->cp[0x40] >> (6 * (j - 4))) & 63u;
    if (a[0].tipo) {
        if (vtx[a[0].desp] > 63) o->censo.mtxidx_alto++;
        pn = vtx[a[0].desp] & 63u;
    }
    for (j = 0; j < 8; j++)
        if (a[1 + j].tipo) {
            if (vtx[a[1 + j].desp] > 63) o->censo.mtxidx_alto++;
            tm[j] = vtx[a[1 + j].desp] & 63u;
        }
    v->m_pos = gxor_mtx_hash(&r->xf_mem[4 * pn], 12);
    if (v->nnrm) v->m_nrm = gxor_mtx_hash(&r->xf_mem[0x400 + 3 * (pn & 31u)], 9); /* sin normal, la matriz normal no se usa (acordado con A) */
    ntg = r->xf_reg[0x3F] & 15u;
    if (ntg > 8) ntg = 8;
    for (j = 0; j < ntg; j++) v->m_tex[j] = gxor_mtx_hash(&r->xf_mem[4 * tm[j]], 12);
    return o->n_vtx++;
}

static int prim(GxOraculo* o, uint32_t dib, unsigned clase, unsigned nv, uint32_t a, uint32_t b, uint32_t c) {
    GxOrPrim* p;
    if (!crecer((void**)&o->prim, &o->cap_prim, o->n_prim, sizeof(GxOrPrim))) return 0;
    p = &o->prim[o->n_prim++];
    p->dibujo = dib, p->clase = (uint8_t)clase, p->nv = (uint8_t)nv, p->v[0] = a, p->v[1] = b, p->v[2] = c;
    o->censo.prims[clase]++;
    return 1;
}

static int visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    GxOraculo* o = (GxOraculo*)ud;
    Attr a[GXDEC_NATTR];
    GxVtxAttr g[GXDEC_NATTR];
    unsigned bd, i, op;
    uint32_t vsz, n, ne, base, dib;
    if (c->tipo != GXDEC_DIBUJO) return 0;
    dib = o->n_dibujos++;
    o->censo.dibujos++;
    op = (c->prim >> 3) & 7u;
    o->censo.prim_op[op]++;
    n = c->nvtx;
    switch (c->prim) {
    case 0x80: case 0x88: ne = n - n % 4u; break;
    case 0x90: ne = n - n % 3u; break;
    case 0x98: case 0xA0: ne = n < 3u ? 0 : n; break;
    case 0xA8: ne = n - n % 2u; break;
    case 0xB0: ne = n < 2u ? 0 : n; break;
    default: ne = n; break;
    }
    o->censo.sobrantes += n - ne;
    if (ne == 0) {
        o->censo.dibujos_vacios++;
        return 0;
    }
    vsz = disposicion(r, c->vat, a, &bd);
    gxdec_vtx(r, c->vat, g);
    if (vsz != c->vsz) o->censo.vsz_distinto++;
    for (i = 0; i < GXDEC_NATTR; i++)
        if (a[i].tipo != g[i].tipo || a[i].tam != g[i].tam || a[i].desp != g[i].desp ||
            (a[i].tipo && i >= 9 && (a[i].cnt != g[i].cnt || a[i].fmt != g[i].fmt || (i != 10 && a[i].frac != g[i].frac) ||
                                     a[i].nbt3 != g[i].nbt3)))
            o->censo.vsz_distinto++;
    if (vsz != c->vsz) return 0; /* no debería pasar: lo dice el censo */
    /* censo de formatos */
    for (i = 0; i < GXDEC_NATTR; i++) {
        if (!a[i].tipo) continue;
        if (a[i].tipo == 1) o->censo.directo[i]++;
        else if (a[i].tipo == 2) o->censo.idx8[i]++;
        else o->censo.idx16[i]++;
        if (i < 9) continue;
        if (i == 9) o->censo.fmt_comp[0][a[i].fmt]++, o->censo.pos_xy += !a[i].cnt;
        else if (i == 10) o->censo.fmt_comp[1][a[i].fmt]++, o->censo.nbt += a[i].cnt, o->censo.nbt3 += a[i].nbt3,
                          o->censo.nrm_sin_signo += a[i].fmt == 0 || a[i].fmt == 2;
        else if (i <= 12) {
            const int con_alfa = a[i].fmt >= 3;
            o->censo.fmt_clr[a[i].fmt]++;
            if (con_alfa != (int)a[i].cnt) o->censo.clr_cnt_raro++;
        } else o->censo.fmt_comp[2][a[i].fmt]++, o->censo.tex_s += !a[i].cnt;
        if ((i == 9 || i >= 13) && a[i].fmt < 4 && a[i].frac) o->censo.frac_no0[i == 9 ? 0 : 1]++;
    }
    (void)bd;
    if (((r->cp[0x30] ^ r->xf_reg[0x18]) & 0x3FFFFFFFu) || ((r->cp[0x40] ^ r->xf_reg[0x19]) & 0xFFFFFFu))
        o->censo.cp_xf_matidx_distinto++;
    base = o->n_vtx;
    for (i = 0; i < ne; i++)
        if (vertice(o, r, c, a, i) == UINT32_MAX) return -100;
    o->censo.vertices += ne;
    switch (c->prim) {
    case 0x80: case 0x88:
        for (i = 0; i < ne; i += 4)
            if (!prim(o, dib, GXOR_TRI, 3, base + i, base + i + 1, base + i + 2) ||
                !prim(o, dib, GXOR_TRI, 3, base + i, base + i + 2, base + i + 3)) return -100;
        break;
    case 0x90:
        for (i = 0; i < ne; i += 3)
            if (!prim(o, dib, GXOR_TRI, 3, base + i, base + i + 1, base + i + 2)) return -100;
        break;
    case 0x98:
        for (i = 0; i + 2 < ne; i++) {
            const int ok = (i & 1u) ? prim(o, dib, GXOR_TRI, 3, base + i + 1, base + i, base + i + 2)
                                    : prim(o, dib, GXOR_TRI, 3, base + i, base + i + 1, base + i + 2);
            if (!ok) return -100;
        }
        break;
    case 0xA0:
        for (i = 0; i + 2 < ne; i++)
            if (!prim(o, dib, GXOR_TRI, 3, base, base + i + 1, base + i + 2)) return -100;
        break;
    case 0xA8:
        for (i = 0; i < ne; i += 2)
            if (!prim(o, dib, GXOR_LINEA, 2, base + i, base + i + 1, 0)) return -100;
        break;
    case 0xB0:
        for (i = 0; i + 1 < ne; i++)
            if (!prim(o, dib, GXOR_LINEA, 2, base + i, base + i + 1, 0)) return -100;
        break;
    default:
        for (i = 0; i < ne; i++)
            if (!prim(o, dib, GXOR_PUNTO, 1, base + i, 0, 0)) return -100;
        break;
    }
    return 0;
}

void gxor_iniciar(GxOraculo* o, const GxRegFile* inicial) {
    memset(o, 0, sizeof *o);
    gxdec_iniciar(&o->dec, NULL);
    if (inicial != NULL) o->dec.r = *inicial;
}

void gxor_cerrar(GxOraculo* o) {
    free(o->vtx);
    free(o->prim);
    o->vtx = NULL, o->prim = NULL, o->cap_vtx = o->cap_prim = 0;
}

int gxor_frame(GxOraculo* o, const uint8_t* fifo, uint32_t len, const GxMemView* mem) {
    o->n_vtx = o->n_prim = o->n_dibujos = 0;
    o->dec.mem = *mem;
    o->rc = gxdec_run(&o->dec, fifo, len, visitar, o);
    return o->rc;
}

int gxor_vtx_texto(const GxCanVtx* v, char* out, unsigned n) {
    int k = 0;
    unsigned i, j;
#define AP(...) k += snprintf(out + (k < (int)n ? k : (int)n), (k < (int)n ? n - (unsigned)k : 0u), __VA_ARGS__)
    AP("pos");
    for (i = 0; i < v->npos; i++) AP(" %08x", (unsigned)v->pos[i]);
    if (v->nnrm) {
        AP(" nrm");
        for (i = 0; i < v->nnrm; i++) AP(" %08x", (unsigned)v->nrm[i]);
    }
    for (j = 0; j < 2; j++)
        if (v->hay_clr & (1u << j)) AP(" clr%u %02x%02x%02x%02x", j, v->clr[j][0], v->clr[j][1], v->clr[j][2], v->clr[j][3]);
    for (j = 0; j < 8; j++)
        if (v->ntex[j]) {
            AP(" tex%u", j);
            for (i = 0; i < v->ntex[j]; i++) AP(" %08x", (unsigned)v->tex[j][i]);
        }
    AP(" mpos %016llx mnrm %016llx", (unsigned long long)v->m_pos, (unsigned long long)v->m_nrm);
    for (j = 0; j < 8; j++)
        if (v->m_tex[j]) AP(" mtex%u %016llx", j, (unsigned long long)v->m_tex[j]);
#undef AP
    return k;
}
