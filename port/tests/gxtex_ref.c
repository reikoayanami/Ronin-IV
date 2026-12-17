/* RKO (28/11/26 02:07) — T9.9b (B): gxtex_ref.c, la referencia independiente de las texturas (el porqué y las fuentes, en gxtex_ref.h). */
#include "gxtex_ref.h"

#include <stdio.h>
#include <string.h>

/* ================= (a) GX ================= */

uint32_t gxref_tesela(uint32_t fmt, uint32_t* tw, uint32_t* th) {
    uint32_t w, h, b = 32;
    switch (fmt) {
    case GXREF_I4: case GXREF_C4: case GXREF_CMPR: w = 8, h = 8; break;    /* 4 bits por texel (CMPR: 8×8 = 4 bloques de 8 bytes) */
    case GXREF_I8: case GXREF_IA4: case GXREF_C8: w = 8, h = 4; break;     /* 8 bits */
    case GXREF_IA8: case GXREF_RGB565: case GXREF_RGB5A3: case GXREF_C14X2: w = 4, h = 4; break; /* 16 bits */
    case GXREF_RGBA8: w = 4, h = 4, b = 64; break;                         /* 32 bits: dos medias teselas de 32 (AR, GB) */
    default: return 0;
    }
    if (tw) *tw = w;
    if (th) *th = h;
    return b;
}

uint32_t gxref_dim(uint32_t d, unsigned nivel) {
    uint32_t r = nivel >= 32 ? 0 : d >> nivel;
    return r ? r : 1u;
}

uint64_t gxref_tam_nivel(uint32_t fmt, uint32_t w, uint32_t h, unsigned nivel) {
    uint32_t tw, th, b = gxref_tesela(fmt, &tw, &th);
    uint32_t wn = gxref_dim(w, nivel), hn = gxref_dim(h, nivel);
    if (!b) return 0;
    return (uint64_t)((wn + tw - 1) / tw) * ((hn + th - 1) / th) * b;
}

uint64_t gxref_desp_nivel(uint32_t fmt, uint32_t w, uint32_t h, unsigned nivel) {
    uint64_t s = 0;
    unsigned i;
    for (i = 0; i < nivel; i++) s += gxref_tam_nivel(fmt, w, h, i);
    return s;
}

int gxref_es_ci(uint32_t fmt) { return fmt == GXREF_C4 || fmt == GXREF_C8 || fmt == GXREF_C14X2; }

static uint32_t be16(const uint8_t* p) { return (uint32_t)p[0] << 8 | p[1]; }
/* replicación de bits de n a 8 (la de GX: YAGCD §17 y aurora ExpandTo8): 3 → abcabcab, 4 → abcdabcd, 5 → abcdeabc, 6 → abcdefab */
static uint8_t rep(uint32_t v, unsigned n) {
    uint32_t r = 0;
    int s = 8 - (int)n;
    while (s > -(int)n) {
        r |= s >= 0 ? v << s : v >> -s;
        s -= (int)n;
    }
    return (uint8_t)r;
}
static void rgba(uint8_t o[4], uint32_t r, uint32_t g, uint32_t b, uint32_t a) {
    o[0] = (uint8_t)r, o[1] = (uint8_t)g, o[2] = (uint8_t)b, o[3] = (uint8_t)a;
}
static void de565(uint32_t v, uint8_t o[4]) { rgba(o, rep(v >> 11 & 31, 5), rep(v >> 5 & 63, 6), rep(v & 31, 5), 255); }
static void de5a3(uint32_t v, uint8_t o[4]) {
    if (v & 0x8000u) rgba(o, rep(v >> 10 & 31, 5), rep(v >> 5 & 31, 5), rep(v & 31, 5), 255); /* 1 RRRRR GGGGG BBBBB: opaco */
    else rgba(o, rep(v >> 8 & 15, 4), rep(v >> 4 & 15, 4), rep(v & 15, 4), rep(v >> 12 & 7, 3)); /* 0 AAA RRRR GGGG BBBB */
}

void gxref_tlut_rgba(uint32_t tlut_fmt, uint32_t e, uint8_t out[4]) {
    switch (tlut_fmt) {
    case GXREF_TL_IA8: rgba(out, e & 0xFF, e & 0xFF, e & 0xFF, e >> 8); break; /* como la textura IA8: byte alto (el primero) = alfa */
    case GXREF_TL_RGB565: de565(e, out); break;
    default: de5a3(e, out); break; /* GX_TL_RGB5A3 (el 3, inválido, se lee como RGB5A3: no sale) */
    }
}

/* posición del texel (x, y) en las teselas: índice de la tesela y orden del texel dentro (fila a fila) */
static void pos_tesela(uint32_t fmt, uint32_t w, uint32_t x, uint32_t y, uint64_t* tesela, uint32_t* dentro, uint32_t* bytes) {
    uint32_t tw = 1, th = 1, b = gxref_tesela(fmt, &tw, &th);
    *tesela = (uint64_t)(y / th) * ((w + tw - 1) / tw) + x / tw;
    *dentro = (y % th) * tw + x % tw;
    *bytes = b;
}

uint32_t gxref_indice(uint32_t fmt, uint32_t w, const uint8_t* d, uint32_t x, uint32_t y) {
    uint64_t t;
    uint32_t k, b;
    pos_tesela(fmt, w, x, y, &t, &k, &b);
    if (fmt == GXREF_C4) return (d[t * b + k / 2] >> ((k & 1) ? 0 : 4)) & 15; /* el texel par en el nibble alto */
    if (fmt == GXREF_C8) return d[t * b + k];
    return be16(d + t * b + 2 * k) & 0x3FFFu; /* C14X2 */
}

/* CMPR: el bloque de 4×4 del texel (x, y): 8 bytes c0 (BE), c1 (BE), 4 filas de índices de 2 bits, el texel 0 en los bits 7-6 */
static const uint8_t* cmpr_bloque(uint32_t w, const uint8_t* d, uint32_t x, uint32_t y) {
    uint64_t macro = (uint64_t)(y / 8) * ((w + 7) / 8) + x / 8;
    uint32_t sub = ((y % 8) / 4) * 2 + (x % 8) / 4; /* Z: arriba-izquierda, arriba-derecha, abajo-izquierda, abajo-derecha */
    return d + macro * 32 + sub * 8;
}
static uint32_t cmpr_idx(const uint8_t* bl, uint32_t x, uint32_t y) { return (bl[4 + (y & 3)] >> (6 - 2 * (x & 3))) & 3; }

void gxref_cmpr_simbolo(uint32_t w, const uint8_t* d, uint32_t x, uint32_t y, uint32_t* c0, uint32_t* c1, uint32_t* idx) {
    const uint8_t* bl = cmpr_bloque(w, d, x, y);
    *c0 = be16(bl), *c1 = be16(bl + 2), *idx = cmpr_idx(bl, x, y);
}

unsigned gxref_cmpr_clase(uint32_t w, const uint8_t* d, uint32_t x, uint32_t y) {
    const uint8_t* bl = cmpr_bloque(w, d, x, y);
    uint32_t i = cmpr_idx(bl, x, y);
    if (i < 2) return 0;
    if (be16(bl) > be16(bl + 2)) return 1;
    return i == 2 ? 2 : 3;
}

/* los cuatro colores de un bloque CMPR como los muestrea GX (aurora texture_convert.cpp, BuildRGBA8FromCMPR: extremos por replicación;
 * c0 > c1: c2 = (5·c0 + 3·c1) >> 3, c3 = (3·c0 + 5·c1) >> 3 sobre los 8 bits; si no, c2 = (c0 + c1) >> 1 y c3 = ese mismo color con alfa 0) */
static void cmpr_paleta_gx(uint32_t c0, uint32_t c1, uint8_t p[4][4]) {
    unsigned k;
    de565(c0, p[0]), de565(c1, p[1]);
    for (k = 0; k < 3; k++) {
        if (c0 > c1) {
            p[2][k] = (uint8_t)((5u * p[0][k] + 3u * p[1][k]) >> 3);
            p[3][k] = (uint8_t)((3u * p[0][k] + 5u * p[1][k]) >> 3);
        } else {
            p[2][k] = (uint8_t)((p[0][k] + p[1][k]) >> 1);
            p[3][k] = p[2][k];
        }
    }
    p[2][3] = 255, p[3][3] = (uint8_t)(c0 > c1 ? 255 : 0);
}

int gxref_texel(uint32_t fmt, uint32_t w, const uint8_t* d, uint32_t x, uint32_t y, const GxRefTlut* tlut, int modo_cmpr,
                uint8_t out[4]) {
    uint64_t t;
    uint32_t k, b, v;
    if (gxref_es_ci(fmt)) {
        uint32_t i = gxref_indice(fmt, w, d, x, y);
        if (tlut == NULL || i >= tlut->n) { /* CONVENIO con A (AVISOS 02:09/02:11): se lee la entrada 0x0000 en el formato de la TLUT */
            gxref_tlut_rgba(tlut ? tlut->fmt : GXREF_TL_IA8, 0, out);
            return 1;
        }
        gxref_tlut_rgba(tlut->fmt, be16(tlut->p + 2 * i), out);
        return 0;
    }
    if (fmt == GXREF_CMPR) {
        uint8_t p[4][4];
        const uint8_t* bl = cmpr_bloque(w, d, x, y);
        if (modo_cmpr == GXREF_CMPR_BC1) vref_bc1_paleta(be16(bl), be16(bl + 2), p);
        else cmpr_paleta_gx(be16(bl), be16(bl + 2), p);
        memcpy(out, p[cmpr_idx(bl, x, y)], 4);
        return 0;
    }
    pos_tesela(fmt, w, x, y, &t, &k, &b);
    d += t * b;
    switch (fmt) {
    case GXREF_I4: v = rep((d[k / 2] >> ((k & 1) ? 0 : 4)) & 15, 4); rgba(out, v, v, v, v); break; /* I en los cuatro canales */
    case GXREF_I8: v = d[k]; rgba(out, v, v, v, v); break;
    case GXREF_IA4: v = rep(d[k] & 15, 4); rgba(out, v, v, v, rep(d[k] >> 4, 4)); break; /* AAAA IIII */
    case GXREF_IA8: v = d[2 * k + 1]; rgba(out, v, v, v, d[2 * k]); break;            /* byte 0 alfa, byte 1 intensidad */
    case GXREF_RGB565: de565(be16(d + 2 * k), out); break;
    case GXREF_RGB5A3: de5a3(be16(d + 2 * k), out); break;
    case GXREF_RGBA8: rgba(out, d[2 * k + 1], d[32 + 2 * k], d[32 + 2 * k + 1], d[2 * k]); break; /* AR ×16, luego GB ×16 */
    default: rgba(out, 0, 0, 0, 0); break;
    }
    return 0;
}

long gxref_nivel(uint32_t fmt, uint32_t w, uint32_t h, unsigned nivel, const uint8_t* datos, uint64_t tam, const GxRefTlut* tlut,
                 int modo_cmpr, uint8_t* out, uint8_t* fuera) {
    uint32_t wn = gxref_dim(w, nivel), hn = gxref_dim(h, nivel), x, y;
    uint64_t desp = gxref_desp_nivel(fmt, w, h, nivel), tn = gxref_tam_nivel(fmt, w, h, nivel);
    const uint8_t* d;
    long n = 0;
    if (tn == 0 || desp + tn > tam || datos == NULL) return -1;
    if (gxref_es_ci(fmt) && (tlut == NULL || (tlut->n && tlut->p == NULL))) return -1;
    d = datos + desp;
    for (y = 0; y < hn; y++)
        for (x = 0; x < wn; x++) {
            int f = gxref_texel(fmt, wn, d, x, y, tlut, modo_cmpr, out + ((size_t)y * wn + x) * 4);
            if (fuera) fuera[(size_t)y * wn + x] = (uint8_t)f;
            n += f;
        }
    return n;
}

/* ================= (b) el modelo de la Vita ================= */

int vref_conv_exacta = 0;
uint8_t vref_unorm8_exacta(uint32_t v, unsigned n) {
    uint32_t m = (1u << n) - 1u;
    return (uint8_t)((2u * 255u * v + m) / (2u * m)); /* round(v·255/m), empates hacia arriba (no hay: 510·v par, m·(2k + 1) impar) */
}
uint8_t vref_unorm8_replica(uint32_t v, unsigned n) { return n == 1 ? (uint8_t)(v ? 255 : 0) : rep(v, n); }
uint8_t vref_unorm8(uint32_t v, unsigned n) { return vref_conv_exacta ? vref_unorm8_exacta(v, n) : vref_unorm8_replica(v, n); }

/* componentes de una palabra de 4 (de LSB a MSB: k[0] bits bajos) con anchos a[0..3] → salida según el swizzle de 4 letras (A, B, G, R) */
static int sw4(uint32_t sw, const uint32_t k[4], const unsigned a[4], uint8_t o[4]) {
    uint8_t c[4];
    unsigned i;
    for (i = 0; i < 4; i++) c[i] = a[i] ? vref_unorm8(k[i], a[i]) : 255;
    switch (sw) {
    case VREF_SW4_ABGR: rgba(o, c[0], c[1], c[2], c[3]); break;
    case VREF_SW4_ARGB: rgba(o, c[2], c[1], c[0], c[3]); break;
    case VREF_SW4_RGBA: rgba(o, c[3], c[2], c[1], c[0]); break;
    case VREF_SW4_BGRA: rgba(o, c[1], c[2], c[3], c[0]); break;
    case VREF_SW4_1BGR: rgba(o, c[0], c[1], c[2], 255); break;
    case VREF_SW4_1RGB: rgba(o, c[2], c[1], c[0], 255); break;
    case VREF_SW4_RGB1: rgba(o, c[3], c[2], c[1], 255); break;
    case VREF_SW4_BGR1: rgba(o, c[1], c[2], c[3], 255); break;
    default: return -1;
    }
    return 0;
}
/* palabra de 4 componentes de 8 bits (U8U8U8U8 y las entradas de las paletas) */
static int de8888(uint32_t sw, uint32_t v, uint8_t o[4]) {
    const uint32_t k[4] = {v & 255, v >> 8 & 255, v >> 16 & 255, v >> 24};
    static const unsigned a[4] = {8, 8, 8, 8};
    return sw4(sw, k, a, o);
}
static uint32_t le16(const uint8_t* p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8; }
static uint32_t le32(const uint8_t* p) { return le16(p) | le16(p + 2) << 16; }

static uint32_t div_redondeo(uint32_t num, uint32_t den) { return (2u * num + den) / (2u * den); }
void vref_bc1_paleta(uint32_t c0, uint32_t c1, uint8_t p[4][4]) {
    const uint32_t v0[3] = {c0 >> 11 & 31, c0 >> 5 & 63, c0 & 31}, v1[3] = {c1 >> 11 & 31, c1 >> 5 & 63, c1 & 31};
    static const uint32_t m[3] = {31, 63, 31};
    unsigned k;
    for (k = 0; k < 3; k++) {
        p[0][k] = vref_unorm8(v0[k], k == 1 ? 6 : 5);
        p[1][k] = vref_unorm8(v1[k], k == 1 ? 6 : 5);
        if (c0 > c1) {
            p[2][k] = (uint8_t)div_redondeo(255u * (2u * v0[k] + v1[k]), 3u * m[k]);
            p[3][k] = (uint8_t)div_redondeo(255u * (v0[k] + 2u * v1[k]), 3u * m[k]);
        } else {
            p[2][k] = (uint8_t)div_redondeo(255u * (v0[k] + v1[k]), 2u * m[k]);
            p[3][k] = 0;
        }
    }
    p[0][3] = p[1][3] = p[2][3] = 255;
    p[3][3] = (uint8_t)(c0 > c1 ? 255 : 0);
}

int vref_texel(const VRefTex* t, uint32_t x, uint32_t y, uint8_t o[4]) {
    uint32_t base = t->fmt & VREF_BASE_MASCARA, sw = t->fmt & VREF_SWIZZLE_MASCARA, bpp;
    uint64_t off;
    const uint8_t* p;
    if (t->disposicion != VREF_LINEAL || x >= t->ancho || y >= t->alto) return -1;
    if (base == VREF_BASE_UBC1) {
        uint8_t pal[4][4], c[4];
        uint32_t i;
        off = (uint64_t)(y / 4) * t->paso + (uint64_t)(x / 4) * 8;
        if (off + 8 > t->tam) return -1;
        p = t->datos + off;
        vref_bc1_paleta(le16(p), le16(p + 2), pal);
        i = (le32(p + 4) >> (2 * (4 * (y & 3) + (x & 3)))) & 3;
        memcpy(c, pal[i], 4);
        /* la salida de BC1 en orden de componentes (R, G, B, A) = k[0..3]; el swizzle reordena */
        {
            const uint32_t k[4] = {c[0], c[1], c[2], c[3]};
            static const unsigned a[4] = {8, 8, 8, 8};
            return sw4(sw, k, a, o);
        }
    }
    switch (base) {
    case VREF_BASE_P4: bpp = 4; break;
    case VREF_BASE_U8: case VREF_BASE_P8: bpp = 8; break;
    case VREF_BASE_U4U4U4U4: case VREF_BASE_U1U5U5U5: case VREF_BASE_U5U6U5: case VREF_BASE_U8U8: bpp = 16; break;
    case VREF_BASE_U8U8U8U8: bpp = 32; break;
    default: return -1;
    }
    off = (uint64_t)y * t->paso + (uint64_t)x * bpp / 8;
    if (off + (bpp < 8 ? 1 : bpp / 8) > t->tam) return -1;
    p = t->datos + off;
    switch (base) {
    case VREF_BASE_P4: case VREF_BASE_P8: {
        uint32_t i = base == VREF_BASE_P8 ? p[0] : ((x & 1) == (uint32_t)(t->p4_alto_primero ? 1 : 0) ? p[0] & 15 : p[0] >> 4);
        if (t->paleta == NULL) return -1;
        return de8888(sw, le32(t->paleta + 4 * i), o);
    }
    case VREF_BASE_U8: {
        uint8_t v = p[0];
        switch (sw) {
        case VREF_SW1_000R: rgba(o, v, 0, 0, 0); break;
        case VREF_SW1_111R: rgba(o, v, 255, 255, 255); break;
        case VREF_SW1_RRRR: rgba(o, v, v, v, v); break;
        case VREF_SW1_0RRR: rgba(o, v, v, v, 0); break;
        case VREF_SW1_1RRR: rgba(o, v, v, v, 255); break;
        case VREF_SW1_R000: rgba(o, 0, 0, 0, v); break;
        case VREF_SW1_R111: rgba(o, 255, 255, 255, v); break;
        default: return -1;
        }
        return 0;
    }
    case VREF_BASE_U8U8: {
        uint8_t r = p[0], g = p[1]; /* R = byte bajo (componente 0), G = byte alto */
        switch (sw) {
        case VREF_SW2_00GR: rgba(o, r, g, 0, 0); break;
        case VREF_SW2_GRRR: rgba(o, r, r, r, g); break;
        case VREF_SW2_RGGG: rgba(o, g, g, g, r); break;
        case VREF_SW2_GRGR: rgba(o, r, g, r, g); break;
        case VREF_SW2_00RG: rgba(o, g, r, 0, 0); break;
        default: return -1;
        }
        return 0;
    }
    case VREF_BASE_U5U6U5: {
        uint32_t v = le16(p);
        uint8_t lo = vref_unorm8(v & 31, 5), mi = vref_unorm8(v >> 5 & 63, 6), hi = vref_unorm8(v >> 11, 5);
        if (sw == VREF_SW3_BGR) rgba(o, lo, mi, hi, 255);
        else if (sw == VREF_SW3_RGB) rgba(o, hi, mi, lo, 255);
        else return -1;
        return 0;
    }
    case VREF_BASE_U1U5U5U5: {
        uint32_t v = le16(p);
        /* ABGR/ARGB/1BGR/1RGB: el bit suelto arriba (U1U5U5U5); RGBA/BGRA/RGB1/BGR1: abajo (U5U5U5U1) */
        if (sw == VREF_SW4_ABGR || sw == VREF_SW4_ARGB || sw == VREF_SW4_1BGR || sw == VREF_SW4_1RGB) {
            const uint32_t k[4] = {v & 31, v >> 5 & 31, v >> 10 & 31, v >> 15};
            static const unsigned a[4] = {5, 5, 5, 1};
            return sw4(sw, k, a, o);
        } else {
            const uint32_t k[4] = {v & 1, v >> 1 & 31, v >> 6 & 31, v >> 11};
            static const unsigned a[4] = {1, 5, 5, 5};
            return sw4(sw, k, a, o);
        }
    }
    case VREF_BASE_U4U4U4U4: {
        uint32_t v = le16(p);
        const uint32_t k[4] = {v & 15, v >> 4 & 15, v >> 8 & 15, v >> 12};
        static const unsigned a[4] = {4, 4, 4, 4};
        return sw4(sw, k, a, o);
    }
    default: /* U8U8U8U8 */
        return de8888(sw, le32(p), o);
    }
}

int vref_nivel(const VRefTex* t, uint8_t* out, char* err, size_t nerr) {
    uint32_t x, y;
    for (y = 0; y < t->alto; y++)
        for (x = 0; x < t->ancho; x++)
            if (vref_texel(t, x, y, out + ((size_t)y * t->ancho + x) * 4) != 0) {
                if (err) snprintf(err, nerr, "vref: formato %08lx disposición %lu texel (%lu,%lu) fuera o sin modelo", (unsigned long)t->fmt,
                                  (unsigned long)t->disposicion, (unsigned long)x, (unsigned long)y);
                return -1;
            }
    return 0;
}
