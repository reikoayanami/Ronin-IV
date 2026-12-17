/* RKO (02/12/26 21:56) — T9.10c (B): traducción independiente del estado de GX a GLES2 y tabla de B de la operación lógica (contrato en gxgl_ref.h).
 * Cada campo se lee aquí de su registro con su desplazamiento escrito otra vez; cada regla lleva su fuente. */
#include "gxgl_ref.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static float xf_f(const GxRegFile* r, unsigned dir) { /* registro de XF 0x1000 + i como float */
    float f;
    uint32_t u = r->xf_reg[dir - 0x1000u];
    memcpy(&f, &u, 4);
    return f;
}

/* ---- la tabla de la operación lógica ----
 * Semántica (GXEnum.h, GXLogicOp, en este orden; la operación es BIT A BIT entre el color del fragmento s y el del EFB d, en cada componente que
 * se escribe): CLEAR 0 · AND s&d · REVAND s&~d · COPY s · INVAND ~s&d · NOOP d · XOR s^d · OR s|d · NOR ~(s|d) · EQUIV ~(s^d) · INV ~d ·
 * REVOR s|~d · INVCOPY ~s · INVOR ~s|d · NAND ~(s&d) · SET 1. GLES2 no tiene operaciones lógicas (ni GXM): se aproxima con UNA pasada de mezcla.
 * Espacio buscado (build/t910c/b/logicop/buscar.py, exhaustivo): salida del sombreador s' ∈ {s, ~s = 255 − s, 0, 255} (la salida del fragmento la
 * generamos nosotros), ecuación ∈ {ADD, SUBTRACT, REVERSE_SUBTRACT} × Fs, Fd ∈ {ZERO, ONE, SRC_COLOR, 1−SRC_COLOR, DST_COLOR, 1−DST_COLOR}, más
 * MIN/MAX (vitaGL los define: ~/vitasdk/arm-vita-eabi/include/vitaGL.h:285-286; GLES2 a secas no) y SIN glBlendColor/GL_CONSTANT_* (vitaGL no los
 * tiene). Criterio, en orden: (1) exacta en las 4 esquinas binarias (s, d ∈ {0, 255}: la tabla de verdad); (2) más pares exactos de los 65 536;
 * (3) menor error medio; (4) a igualdad, sin MIN/MAX y sin tocar el sombreador. Con valores que no son 0/255 una operación bit a bit no se puede
 * hacer con aritmética: lo que importa es la tabla de verdad (máscaras) y, después, ser exacta en cuantos más pares mejor.
 * La misma fórmula vale para el alfa (si se escribe) y en RGBA6 (el mismo álgebra con 63 en vez de 255).
 * Por qué REVOR y NAND no pueden ser exactas ni en binario: con d = 0 las dos dan 255 para TODO s; la salida de la mezcla con d = 0 es
 * s'·Fs(s', 0) ≤ s', así que s' tendría que ser 255 para los dos valores de s (y Fs = 1); entonces con d = 255 el resultado no depende de s,
 * y REVOR(s, 255) = s, NAND(s, 255) = ~s sí dependen. Falla una esquina como poco; se toma la de menor error con el criterio de arriba. */
static const GxGlRefLogica TABLA[16] = {
    /* CLEAR: 0·s' + 0·d = 0. Exacta. */
    {GXGLR_SAL_TEV, GXGLR_FUNC_ADD, GXGLR_ZERO, GXGLR_ZERO, 2, "CLEAR"},
    /* AND: s & d. Con s' = ~s y d − s' (REVERSE_SUBTRACT, ONE, ONE) = max(0, s + d − 255): exacta en binario y en los 12 866 pares en que los
     * bits a 1 de ~s caen todos en d (s & d = d − ~s); empata con MIN (que necesita GL_MIN) en las tres cifras. s·d (DST_COLOR, ZERO) tiene
     * menos error medio (18,7 frente a 21,1) pero solo 3 588 pares exactos: se prefiere la exacta en máscaras. */
    {GXGLR_SAL_INV, GXGLR_FUNC_REVERSE_SUBTRACT, GXGLR_ONE, GXGLR_ONE, 1, "AND"},
    /* REVAND: s & ~d = s − d cuando los bits de d están en s; SUBTRACT ONE ONE = max(0, s − d). Exacta en binario; 12 866 pares. */
    {GXGLR_SAL_TEV, GXGLR_FUNC_SUBTRACT, GXGLR_ONE, GXGLR_ONE, 1, "REVAND"},
    /* COPY: s. Exacta. */
    {GXGLR_SAL_TEV, GXGLR_FUNC_ADD, GXGLR_ONE, GXGLR_ZERO, 2, "COPY"},
    /* INVAND: ~s & d = d − s cuando los bits de s están en d; REVERSE_SUBTRACT ONE ONE = max(0, d − s). Exacta en binario; 12 866 pares. */
    {GXGLR_SAL_TEV, GXGLR_FUNC_REVERSE_SUBTRACT, GXGLR_ONE, GXGLR_ONE, 1, "INVAND"},
    /* NOOP: d. ZERO, ONE. Exacta (equivale a no escribir el color). */
    {GXGLR_SAL_TEV, GXGLR_FUNC_ADD, GXGLR_ZERO, GXGLR_ONE, 2, "NOOP"},
    /* XOR: s ^ d. s(1 − d) + d(1 − s) (ONE_MINUS_DST_COLOR, ONE_MINUS_SRC_COLOR): exacta en binario y siempre que s o d sea 0 o 255 (2 332
     * pares; con s = 255 da 255 − d = ~d exacto). Es la única forma del espacio exacta en binario. */
    {GXGLR_SAL_TEV, GXGLR_FUNC_ADD, GXGLR_ONE_MINUS_DST_COLOR, GXGLR_ONE_MINUS_SRC_COLOR, 1, "XOR"},
    /* OR: s | d = s + d cuando no comparten bits; ADD ONE ONE (satura). Exacta en binario; 12 866 pares; empata con MAX. s + d(1 − s) tiene
     * menos error medio pero 3 588 exactos. */
    {GXGLR_SAL_TEV, GXGLR_FUNC_ADD, GXGLR_ONE, GXGLR_ONE, 1, "OR"},
    /* NOR: ~(s | d) = ~s & ~d = ~s − d cuando los bits de d están en ~s; s' = ~s, SUBTRACT ONE ONE. Exacta en binario; 12 866 pares. */
    {GXGLR_SAL_INV, GXGLR_FUNC_SUBTRACT, GXGLR_ONE, GXGLR_ONE, 1, "NOR"},
    /* EQUIV: ~(s ^ d) = ~s ^ d: s' = ~s y la fórmula del XOR. Exacta en binario; 2 332 pares. */
    {GXGLR_SAL_INV, GXGLR_FUNC_ADD, GXGLR_ONE_MINUS_DST_COLOR, GXGLR_ONE_MINUS_SRC_COLOR, 1, "EQUIV"},
    /* INV: ~d = 255 − d. s' = 255 y ONE_MINUS_DST_COLOR, ZERO: 1·(1 − d). Exacta en los 65 536 (sin glBlendColor). */
    {GXGLR_SAL_UNO, GXGLR_FUNC_ADD, GXGLR_ONE_MINUS_DST_COLOR, GXGLR_ZERO, 2, "INV"},
    /* REVOR: s | ~d. Imposible exacta (arriba). Empatan COPY (s), SET (255) e INV (~d): 1 esquina mal, 6 561 exactos, error medio 63,75; se
     * queda COPY (sin tocar el sombreador). */
    {GXGLR_SAL_TEV, GXGLR_FUNC_ADD, GXGLR_ONE, GXGLR_ZERO, 0, "REVOR"},
    /* INVCOPY: ~s. s' = ~s, ONE, ZERO. Exacta. */
    {GXGLR_SAL_INV, GXGLR_FUNC_ADD, GXGLR_ONE, GXGLR_ZERO, 2, "INVCOPY"},
    /* INVOR: ~s | d = OR(~s, d): s' = ~s, ADD ONE ONE. Exacta en binario; 12 866 pares. */
    {GXGLR_SAL_INV, GXGLR_FUNC_ADD, GXGLR_ONE, GXGLR_ONE, 1, "INVOR"},
    /* NAND: ~(s & d). Imposible exacta (arriba). Empatan INVCOPY (~s) y SET: 1 esquina mal, 6 561 exactos, 63,75; se queda INVCOPY. */
    {GXGLR_SAL_INV, GXGLR_FUNC_ADD, GXGLR_ONE, GXGLR_ZERO, 0, "NAND"},
    /* SET: 255. s' = 255, ONE, ZERO. Exacta. */
    {GXGLR_SAL_UNO, GXGLR_FUNC_ADD, GXGLR_ONE, GXGLR_ZERO, 2, "SET"},
};

const GxGlRefLogica* gxgl_ref_logica(unsigned op) { return &TABLA[op & 15u]; }

unsigned gxgl_ref_logica_exacta(unsigned op, unsigned s, unsigned d) {
    unsigned r;
    switch (op & 15u) {
    case 0: r = 0; break;
    case 1: r = s & d; break;
    case 2: r = s & ~d; break;
    case 3: r = s; break;
    case 4: r = ~s & d; break;
    case 5: r = d; break;
    case 6: r = s ^ d; break;
    case 7: r = s | d; break;
    case 8: r = ~(s | d); break;
    case 9: r = ~(s ^ d); break;
    case 10: r = ~d; break;
    case 11: r = s | ~d; break;
    case 12: r = ~s; break;
    case 13: r = ~s | d; break;
    case 14: r = ~(s & d); break;
    default: r = 255; break;
    }
    return r & 255u;
}

/* factores de GX (GXEnum.h GXBlendFactor: ZERO ONE SRCCLR INVSRCCLR SRCALPHA INVSRCALPHA DSTALPHA INVDSTALPHA). El 2/3 es DSTCLR/INVDSTCLR como
 * factor de ORIGEN (GX_BL_DSTCLR = GX_BL_SRCCLR) y SRCCLR/INVSRCCLR como factor de DESTINO: cada factor de color se refiere al OTRO operando. */
static uint16_t factor_gx(unsigned f, int es_src) {
    static const uint16_t T[8] = {GXGLR_ZERO, GXGLR_ONE, 0, 0, GXGLR_SRC_ALPHA, GXGLR_ONE_MINUS_SRC_ALPHA, GXGLR_DST_ALPHA,
                                  GXGLR_ONE_MINUS_DST_ALPHA};
    if (f == 2) return es_src ? GXGLR_DST_COLOR : GXGLR_SRC_COLOR;
    if (f == 3) return es_src ? GXGLR_ONE_MINUS_DST_COLOR : GXGLR_ONE_MINUS_SRC_COLOR;
    return T[f & 7u];
}

void gxgl_ref_traducir(const GxRegFile* r, GxGlRef* e) {
    const uint32_t gen = r->bp[0x00], zm = r->bp[0x40], c0 = r->bp[0x41], c1 = r->bp[0x42], pe = r->bp[0x43];
    const uint32_t s0 = r->bp[0x20], s1 = r->bp[0x21], so = r->bp[0x59];
    memset(e, 0, sizeof *e);
    /* peCtrl (GXSetPixelFmt / GXSetZCompLoc): formato 0-2, formato de Z 3-5, comparación antes de la textura bit 6 */
    e->fmt_pix = (uint8_t)(pe & 7u), e->fmt_z = (uint8_t)((pe >> 3) & 7u), e->z_antes = (uint8_t)((pe >> 6) & 1u);
    /* cmode0 (GXSetBlendMode, GXSetColorUpdate, GXSetAlphaUpdate, GXSetDither): bit 0 mezcla, 1 lógica, 2 dither, 3 color, 4 alfa, 5-7 factor
     * de destino, 8-10 de origen, 11 resta, 12-15 operación. El SDK de serie escribe en el bit 0 el bit bajo del tipo (NONE 0, BLEND 1, LOGIC 2,
     * SUBTRACT 3: la resta lleva bit 0 = 1 y bit 11 = 1) y en el bit 1 «tipo = LOGIC». Precedencia elegida para combinaciones que el SDK no
     * escribe: bit 0 manda (con bit 11 = resta), después bit 1 (el censo de gxgl_red cuenta si aparece alguna rara). */
    e->dither = (uint8_t)((c0 >> 2) & 1u);
    e->mask[0] = e->mask[1] = e->mask[2] = (uint8_t)((c0 >> 3) & 1u);
    e->mask[3] = (uint8_t)((c0 >> 4) & 1u);
    /* RGB8_Z24 (formato 0) y RGB565_Z16 (2) no tienen alfa en el EFB: no se escribe y el alfa de destino se lee como 255 (factores DSTALPHA = 1). */
    if (e->fmt_pix != 1) e->mask[3] = 0;
    if (c0 & 1u)
        e->modo = (c0 >> 11) & 1u ? 2 : 1;
    else if (c0 & 2u)
        e->modo = 3;
    else
        e->modo = 0;
    e->op = (uint8_t)((c0 >> 12) & 15u);
    e->salida = GXGLR_SAL_TEV;
    switch (e->modo) {
    case 0: /* sin mezcla: el fragmento tal cual */
        e->blend = 0, e->eq_rgb = e->eq_a = GXGLR_FUNC_ADD, e->src_rgb = e->src_a = GXGLR_ONE, e->dst_rgb = e->dst_a = GXGLR_ZERO;
        break;
    case 1: /* mezcla: s·Fs + d·Fd con los mismos factores en el alfa */
        e->blend = 1, e->eq_rgb = e->eq_a = GXGLR_FUNC_ADD;
        e->src_rgb = e->src_a = factor_gx((c0 >> 8) & 7u, 1);
        e->dst_rgb = e->dst_a = factor_gx((c0 >> 5) & 7u, 0);
        break;
    case 2: /* resta (GXSetBlendMode GX_BM_SUBTRACT: «dst − src», los factores no cuentan) */
        e->blend = 1, e->eq_rgb = e->eq_a = GXGLR_FUNC_REVERSE_SUBTRACT;
        e->src_rgb = e->src_a = GXGLR_ONE, e->dst_rgb = e->dst_a = GXGLR_ONE;
        break;
    default: { /* lógica: la tabla */
        const GxGlRefLogica* t = gxgl_ref_logica(e->op);
        e->blend = 1, e->eq_rgb = e->eq_a = t->eq, e->src_rgb = e->src_a = t->src, e->dst_rgb = e->dst_a = t->dst, e->salida = t->salida;
        break;
    }
    }
    /* sin alfa en el EFB: DSTALPHA = 1, INVDSTALPHA = 0 */
    if (e->fmt_pix != 1) {
        uint16_t* f[4] = {&e->src_rgb, &e->dst_rgb, &e->src_a, &e->dst_a};
        for (int i = 0; i < 4; i++)
            if (*f[i] == GXGLR_DST_ALPHA) *f[i] = GXGLR_ONE;
            else if (*f[i] == GXGLR_ONE_MINUS_DST_ALPHA) *f[i] = GXGLR_ZERO;
    }
    /* cmode1 (GXSetDstAlpha): bits 0-7 el alfa, bit 8 encendido: lo ESCRITO en el alfa es la constante (el factor de la mezcla sigue siendo el
     * alfa del TEV) */
    e->alfa_cte = (uint8_t)(c1 & 0xFFu);
    if ((c1 >> 8) & 1u) e->salida |= GXGLR_SAL_ALFA_CTE;
    /* zmode (GXSetZMode): bit 0 comparar, 1-3 función (GXCompare en el orden de GL), bit 4 escribir. Sin comparar no se escribe: GXCopyTex pone
     * compare = 1 y ALWAYS antes de un borrado para que la Z se escriba (GXFrameBuf.c), lo que solo tiene sentido si la escritura va con la
     * comparación encendida. */
    e->z_test = (uint8_t)(zm & 1u);
    e->z_func = (uint16_t)(GXGLR_NEVER + ((zm >> 1) & 7u));
    e->z_esc = (uint8_t)(e->z_test && ((zm >> 4) & 1u));
    if (!e->z_test) e->z_func = GXGLR_ALWAYS;
    /* cull (GXSetCullMode): el SDK cambia FRONT y BACK al escribir genMode 14-15 (valor del hardware 1 = GX_CULL_BACK del SDK, 2 = GX_CULL_FRONT,
     * 3 todas). Qué giro es la cara delantera: CORREGIDO el 02/12/26 22:14 con la imagen (AVISOS 22:12, A): con «delantera = horaria en el EFB
     * (y hacia abajo)» los personajes salían tapados por su casco invertido del contorno; aurora (validada frente al FIFO Player de Dolphin en
     * T7.10-T7.18, SSIM ≥ 0,98) y el SSIM de gxgl dicen lo contrario: la cara DELANTERA es la ANTIHORARIA en el EFB (= horaria con la y hacia
     * arriba, en NDC: el «clockwise» de la documentación de GX es antes de la vuelta del viewport, sy < 0). Así: 1 descarta las HORARIAS del EFB
     * (las traseras), 2 las antihorarias. */
    e->cull_hw = (uint8_t)((gen >> 14) & 3u);
    e->cull = e->cull_hw == 0 ? GXGLR_CULL_NADA : e->cull_hw == 1 ? GXGLR_CULL_CW : e->cull_hw == 2 ? GXGLR_CULL_CCW : GXGLR_CULL_TODO;
    /* desplazamiento (GXSetScissorBoxOffset): campos de 10 bits = (off + 342) >> 1; pasa de pantalla (con los 342) al EFB restando 2·campo */
    e->off_x = (int32_t)(2u * (so & 0x3FFu)) - 342, e->off_y = (int32_t)(2u * ((so >> 10) & 0x3FFu)) - 342;
    /* scissor (GXSetScissor): BP 0x20 = arriba (0-10) e izquierda (12-22), BP 0x21 = abajo y derecha INCLUSIVOS, todo + 342 */
    e->sc_x0 = (int32_t)((s0 >> 12) & 0x7FFu) - 342 - e->off_x, e->sc_y0 = (int32_t)(s0 & 0x7FFu) - 342 - e->off_y;
    e->sc_x1 = (int32_t)((s1 >> 12) & 0x7FFu) - 342 - e->off_x + 1, e->sc_y1 = (int32_t)(s1 & 0x7FFu) - 342 - e->off_y + 1;
    /* viewport (__GXSetViewport): sx = w/2, sy = −h/2, sz = zmax − zmin, ox = 342 + izq + w/2, oy = 342 + arriba + h/2, oz = zmax */
    e->sx = xf_f(r, 0x101A), e->sy = xf_f(r, 0x101B), e->sz = xf_f(r, 0x101C);
    e->ox = xf_f(r, 0x101D), e->oy = xf_f(r, 0x101E), e->oz = xf_f(r, 0x101F);
    e->vp_w = 2.0 * fabs(e->sx), e->vp_h = 2.0 * fabs(e->sy);
    e->vp_x = e->ox - 342.0 - e->off_x - fabs(e->sx);
    e->vp_y = e->oy - 342.0 - e->off_y - fabs(e->sy);
    /* z: NDC de GX en [−1, 0] (GXSetProjection: cerca → −1, lejos → 0); z = oz + sz·ndc → cerca = oz − sz, lejos = oz */
    e->z_cerca = (e->oz - e->sz) / 16777215.0, e->z_lejos = e->oz / 16777215.0;
    /* proyección (GXSetProjection): XF 0x1020-0x1025 = p0..p5, 0x1026 = tipo */
    for (int i = 0; i < 6; i++) e->p[i] = xf_f(r, 0x1020u + (unsigned)i);
    e->ortho = (uint8_t)(r->xf_reg[0x26] & 1u);
}

int gxgl_ref_proyectar(const GxGlRef* e, const double v[3], double out[3]) {
    double xc, yc, zc, wc;
    const double* p0 = NULL;
    (void)p0;
    if (e->ortho) { /* [[p0,0,0,p1],[0,p2,0,p3],[0,0,p4,p5],[0,0,0,1]] */
        xc = e->p[0] * v[0] + e->p[1], yc = e->p[2] * v[1] + e->p[3], zc = e->p[4] * v[2] + e->p[5], wc = 1.0;
    } else { /* [[p0,0,p1,0],[0,p2,p3,0],[0,0,p4,p5],[0,0,−1,0]] */
        xc = e->p[0] * v[0] + e->p[1] * v[2], yc = e->p[2] * v[1] + e->p[3] * v[2], zc = e->p[4] * v[2] + e->p[5], wc = -v[2];
    }
    if (!(wc > 0.0)) return 0;
    /* pantalla = o + s·ndc (con los 342) → EFB restando 342 y el desplazamiento */
    /* RKO (02/12/26 23:07) — T9.10c (R): y 1/12 de píxel arriba-izquierda: la GC muestrea en 7/12 del píxel y GL en 1/2 (T7.16; aurora-src lib/gx/gx.hpp
     * kPixelCenterOffset). Faltaba aquí y en gxgl: era la causa de las «motas» de personajes */
    out[0] = e->ox + e->sx * (xc / wc) - 342.0 - e->off_x - 1.0 / 12.0;
    out[1] = e->oy + e->sy * (yc / wc) - 342.0 - e->off_y - 1.0 / 12.0;
    out[2] = (e->oz + e->sz * (zc / wc)) / 16777215.0;
    return 1;
}

/* ---- evaluar una mezcla de GL en RGBA8 ---- */
static double fac(uint16_t f, const double s[4], const double d[4], int c) {
    switch (f) {
    case GXGLR_ZERO: return 0.0;
    case GXGLR_ONE: return 1.0;
    case GXGLR_SRC_COLOR: return s[c];
    case GXGLR_ONE_MINUS_SRC_COLOR: return 1.0 - s[c];
    case GXGLR_DST_COLOR: return d[c];
    case GXGLR_ONE_MINUS_DST_COLOR: return 1.0 - d[c];
    case GXGLR_SRC_ALPHA: return s[3];
    case GXGLR_ONE_MINUS_SRC_ALPHA: return 1.0 - s[3];
    case GXGLR_DST_ALPHA: return d[3];
    case GXGLR_ONE_MINUS_DST_ALPHA: return 1.0 - d[3];
    default: return NAN;
    }
}

void gxgl_ref_mezclar(uint8_t blend, uint16_t eq_rgb, uint16_t eq_a, uint16_t src_rgb, uint16_t dst_rgb, uint16_t src_a, uint16_t dst_a,
                      uint8_t salida, uint8_t alfa_cte, const uint8_t mask[4], const uint8_t s[4], const uint8_t d[4], uint8_t out[4]) {
    double sp[4], dd[4];
    for (int c = 0; c < 4; c++) {
        unsigned v = s[c];
        switch (salida & 3u) {
        case GXGLR_SAL_INV: v = 255u - v; break;
        case GXGLR_SAL_CERO: v = 0; break;
        case GXGLR_SAL_UNO: v = 255; break;
        default: break;
        }
        if (c == 3 && (salida & GXGLR_SAL_ALFA_FRAG)) v = alfa_cte; /* GL literal: el fragmento sale con ese alfa (también para el factor) */
        sp[c] = v / 255.0, dd[c] = d[c] / 255.0;
    }
    for (int c = 0; c < 4; c++) {
        double r;
        if (!mask[c]) {
            out[c] = d[c];
            continue;
        }
        if (!blend) {
            r = sp[c];
        } else {
            const uint16_t eq = c < 3 ? eq_rgb : eq_a, fs = c < 3 ? src_rgb : src_a, fd = c < 3 ? dst_rgb : dst_a;
            const double a = sp[c] * fac(fs, sp, dd, c), b = dd[c] * fac(fd, sp, dd, c);
            switch (eq) {
            case GXGLR_FUNC_SUBTRACT: r = a - b; break;
            case GXGLR_FUNC_REVERSE_SUBTRACT: r = b - a; break;
            case GXGLR_MIN: r = sp[c] < dd[c] ? sp[c] : dd[c]; break;
            case GXGLR_MAX: r = sp[c] > dd[c] ? sp[c] : dd[c]; break;
            default: r = a + b; break;
            }
        }
        if (!(r > 0.0)) r = 0.0;
        if (r > 1.0) r = 1.0;
        out[c] = (uint8_t)lrint(r * 255.0);
        if (c == 3 && (salida & GXGLR_SAL_ALFA_CTE)) out[c] = alfa_cte; /* GX: solo lo ESCRITO es la constante; el factor era el del TEV */
    }
}

int gxgl_ref_texto(const GxRegFile* r, char* out, unsigned n) {
    return snprintf(out, n, "gen=%06x zm=%06x c0=%06x c1=%06x pe=%06x sc0=%06x sc1=%06x so=%06x vp=%08x,%08x,%08x,%08x,%08x,%08x pt=%u",
                    (unsigned)r->bp[0x00], (unsigned)r->bp[0x40], (unsigned)r->bp[0x41], (unsigned)r->bp[0x42], (unsigned)r->bp[0x43],
                    (unsigned)r->bp[0x20], (unsigned)r->bp[0x21], (unsigned)r->bp[0x59], (unsigned)r->xf_reg[0x1A], (unsigned)r->xf_reg[0x1B],
                    (unsigned)r->xf_reg[0x1C], (unsigned)r->xf_reg[0x1D], (unsigned)r->xf_reg[0x1E], (unsigned)r->xf_reg[0x1F],
                    (unsigned)r->xf_reg[0x26]);
}
