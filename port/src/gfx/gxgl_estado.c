/* RKO (02/12/26 21:55) — T9.10c (A): gxgl_estado, la TRADUCCIÓN DEL ESTADO DE GX A GLES2 de un dibujo y la OPERACIÓN LÓGICA REESCRITA desde la semántica
 * de GX (gxgl.h). C99 puro, sin GL (los GLenum como números de la especificación): va en scon4_gx y lo usa el oráculo de B. */
#include <math.h> /* RKO (03/12/26 01:34) — T9.11 (A): floorf, ceilf, lroundf (escala) */
#include <string.h>

#include "gxgl.h"

/* ============================================================ LA OPERACIÓN LÓGICA ============================================================
 * Decisión del usuario (T9.10c): la aproximación de las 16 operaciones lógicas se REESCRIBE desde la semántica de GX, sin Dolphin.
 *
 * SEMÁNTICA. GXLogicOp (GXEnum.h del SDK, libs/dolphin/include/dolphin/gx/GXEnum.h) tiene los 16 nombres en el orden de glLogicOp de OpenGL
 * 1.x (CLEAR, AND, AND_REVERSE, COPY, AND_INVERTED, NOOP, XOR, OR, NOR, EQUIV, INVERT, OR_REVERSE, COPY_INVERTED, OR_INVERTED, NAND, SET;
 * GX los llama REVAND = s & ~d, INVAND = ~s & d, REVOR = s | ~d, INVOR = ~s | d): bit a bit entre s (el color que sale del TEV, ya con la
 * niebla) y d (el del EFB), en cada componente que se escribe. GXSetBlendMode(GX_BM_LOGIC, …, op) pone cmode0 bit 1 y op en los bits 12-15
 * (port/src/os/gx/gx_pixel.c); con el bit 0 (mezcla) puesto gana la mezcla.
 *
 * QUÉ HAY EN GLES2 (y en vitaGL): nada de operaciones lógicas. Sí: la mezcla f = S·Fs ⊕ D·Fd (⊕ = suma, resta, resta inversa; GL_MIN/GL_MAX
 * de GL_EXT_blend_minmax, que vitaGL.h declara en las l. 285-286, ignoran los factores) con Fs, Fd ∈ {0, 1, S, 1−S, D, 1−D} (los de alfa no
 * sirven: el alfa es otro canal; las constantes no están en vitaGL), y lo que sale del fragmento, que generamos nosotros (gxsomb): s, 255−s
 * (exacto en enteros), 0 o 255.
 *
 * CÓMO SE ELIGE CADA FILA (build/t910c/a/logicop/derivar.py, búsqueda exhaustiva): para cada operación, todas las combinaciones (salida del
 * fragmento) × (ecuación) × (Fs) × (Fd), con el modelo de la mezcla de una GPU sobre unorm8 (S = s'/255, D = d/255, recorte a [0, 1] y
 * redondeo a 8 bits), frente a la operación bit a bit en los 65 536 pares (s, d). Se queda la de menor error MEDIO; desempata el máximo y lo
 * más simple (sin tocar la salida, sin min/max). La idea de cada fila (con S, D en [0, 1]): AND «s y d» ≈ el producto S·D, OR «s o d» = s + d
 * − (s y d) ≈ S + D − S·D, XOR = s + d − 2·(s y d) ≈ S(1−D) + D(1−S); las negadas, con 1 − x, que en 8 bits es exacto (~x = 255 − x). Así las
 * que tienen la forma «producto o suma de un término en s y uno en d» son EXACTAS cuando s y d son 0 o 255 (máscaras, blanco y negro) y en
 * medio dan el error de cambiar «bit a bit» por «proporcional» (18,7 niveles de media, 64 como mucho; XOR/EQUIV 37,4 y 127).
 *
 * Fila a fila (err = media / máximo en niveles de 8 bits; «ext.» = exacta en los extremos):
 *   0 CLEAR    0                     salida s, mezcla 0·S + 0·D               exacta
 *   1 AND      s & d ≈ S·D           salida s, ADD, Fs 0, Fd S                18,71 / 64, ext.  (MIN da 21,08 / 127: peor)
 *   2 REVAND   s & ~d ≈ S·(1−D)      salida s, ADD, Fs 1−D, Fd 0              18,71 / 64, ext.
 *   3 COPY     s                     salida s, sin mezcla                     exacta
 *   4 INVAND   ~s & d ≈ (1−S)·D      salida s, ADD, Fs 0, Fd 1−S              18,71 / 64, ext.
 *   5 NOOP     d                     salida s, ADD, Fs 0, Fd 1                exacta (no escribe nada)
 *   6 XOR      ≈ S(1−D) + D(1−S)     salida s, ADD, Fs 1−D, Fd 1−S            37,40 / 127, ext.
 *   7 OR       ≈ S + D(1−S)          salida s, ADD, Fs 1, Fd 1−S              18,71 / 64, ext.  (1 + 1 saturado: 21,08 / 127)
 *   8 NOR      ~(s|d) ≈ (1−S)(1−D)   salida 255−s, ADD, Fs 1−D, Fd 0          18,71 / 64, ext.
 *   9 EQUIV    ~(s^d) = XOR(~s, d)   salida 255−s, ADD, Fs 1−D, Fd 1−S'       37,40 / 127, ext.
 *  10 INV      ~d = 255 − d          salida 255, ADD, Fs 1−D, Fd 0            exacta
 *  11 REVOR    s | ~d                ver abajo
 *  12 INVCOPY  ~s = 255 − s          salida 255−s, sin mezcla                 exacta
 *  13 INVOR    ~s | d = OR(~s, d)    salida 255−s, ADD, Fs 1, Fd 1−S'         18,71 / 64, ext.
 *  14 NAND     ~(s&d)                ver abajo
 *  15 SET      255                   salida 255, sin mezcla                   exacta
 * REVOR y NAND no tienen ninguna combinación exacta en los extremos con una sola pasada: s | ~d = 1 − (1−S)·D y ~(s & d) = 1 − S·D piden
 * «1 − (algo de s)·D», que con una sola salida de color no se puede escribir (la constante 1 tendría que salir del fragmento y el factor de D,
 * de s, a la vez; probado en la búsqueda: ninguna da 0 errores en los cuatro pares extremos). La de menor error medio es
 *  11 REVOR    salida s, ADD, Fs 1, Fd 1−D (S + D·(1−D))             46,46 / 255
 *  14 NAND     salida 255−s, ADD, Fs 1, Fd 1−D ((1−S) + D·(1−D))      46,46 / 255
 * (y ver gxgl_logicop más abajo: lo que se usa, con el censo del juego).
 * NADA de Dolphin: ni su código ni su tabla (gxestado_logicop_aprox, la de aurora, también es ya la derivada de GX: opción b del usuario).
 * RKO (02/12/26 23:08) — T9.10c (R): DESEMPATE de las 8 filas en que A y el oráculo de B (port/tests/gxgl_ref.c) eran las dos exactas en las esquinas: se
 * toma el criterio de B («exacta en binario > más pares exactos > error medio»), no el del menor error medio. (1) La suma y la resta con
 * ONE, ONE las hace exactas cualquier mezclador (solo hay recorte), mientras que el producto S·D depende del redondeo de cada GPU (Mesa,
 * GXM): con la suma el PC y la Vita dan los mismos bytes. (2) El uso típico de una operación lógica son máscaras de bits que no se pisan, y
 * ahí s & d = d − ~s, s | d = s + d… son exactas (12 866 pares exactos frente a 3 588). (3) Lo que se pierde es poco y en un reparto
 * uniforme de pares que no es el de ningún uso real: 21,08 de error medio frente a 18,71 (127 de máximo frente a 64). REVOR y NAND quedan
 * como COPY e INVCOPY (sin mezcla; 63,75 frente a 46,46 de media, las dos con una esquina mal): la REVOR es la única que el juego usa en
 * directo (la demo de G4NJDA) y así gxgl hace lo mismo que aurora (gxestado_logicop_aprox: COPY). Filas nuevas:
 *   1 AND    salida 255−s, REVERSE_SUBTRACT, 1, 1  (D − (1−S))   ·  2 REVAND  salida s, SUBTRACT, 1, 1  (S − D)
 *   4 INVAND salida s, REVERSE_SUBTRACT, 1, 1  (D − S)           ·  7 OR      salida s, ADD, 1, 1  (S + D, satura)
 *   8 NOR    salida 255−s, SUBTRACT, 1, 1  ((1−S) − D)           · 13 INVOR   salida 255−s, ADD, 1, 1  ((1−S) + D)
 *  11 REVOR  COPY (sin mezcla)                                   · 14 NAND    INVCOPY (salida 255−s, sin mezcla)
 * (las cifras de arriba de esas filas son las de A, que se queda como alternativa documentada). */
#define L(sal, bl, eq, fs, fd, ex, em, mx, ext) {sal, bl, eq, fs, fd, ex, em, mx, ext}
static const GxGlLogic LOGIC[16] = {
    L(GXGL_SAL_TEV, 1, GXGL_FUNC_ADD, GXGL_ZERO, GXGL_ZERO, 1, 0, 0, 1),                                 /* 0 CLEAR */
    L(GXGL_SAL_INV, 1, GXGL_FUNC_REVERSE_SUBTRACT, GXGL_ONE, GXGL_ONE, 0, 2108, 127, 1),                 /* 1 AND = D − (1−S) */
    L(GXGL_SAL_TEV, 1, GXGL_FUNC_SUBTRACT, GXGL_ONE, GXGL_ONE, 0, 2108, 127, 1),                         /* 2 REVAND = S − D */
    L(GXGL_SAL_TEV, 0, GXGL_FUNC_ADD, GXGL_ONE, GXGL_ZERO, 1, 0, 0, 1),                                  /* 3 COPY */
    L(GXGL_SAL_TEV, 1, GXGL_FUNC_REVERSE_SUBTRACT, GXGL_ONE, GXGL_ONE, 0, 2108, 127, 1),                 /* 4 INVAND = D − S */
    L(GXGL_SAL_TEV, 1, GXGL_FUNC_ADD, GXGL_ZERO, GXGL_ONE, 1, 0, 0, 1),                                  /* 5 NOOP */
    L(GXGL_SAL_TEV, 1, GXGL_FUNC_ADD, GXGL_ONE_MINUS_DST_COLOR, GXGL_ONE_MINUS_SRC_COLOR, 0, 3740, 127, 1), /* 6 XOR */
    L(GXGL_SAL_TEV, 1, GXGL_FUNC_ADD, GXGL_ONE, GXGL_ONE, 0, 2108, 127, 1),                              /* 7 OR = S + D */
    L(GXGL_SAL_INV, 1, GXGL_FUNC_SUBTRACT, GXGL_ONE, GXGL_ONE, 0, 2108, 127, 1),                         /* 8 NOR = (1−S) − D */
    L(GXGL_SAL_INV, 1, GXGL_FUNC_ADD, GXGL_ONE_MINUS_DST_COLOR, GXGL_ONE_MINUS_SRC_COLOR, 0, 3740, 127, 1), /* 9 EQUIV */
    L(GXGL_SAL_UNO, 1, GXGL_FUNC_ADD, GXGL_ONE_MINUS_DST_COLOR, GXGL_ZERO, 1, 0, 0, 1),                  /* 10 INV */
    L(GXGL_SAL_TEV, 0, GXGL_FUNC_ADD, GXGL_ONE, GXGL_ZERO, 0, 6375, 255, 0),                             /* 11 REVOR = COPY */
    L(GXGL_SAL_INV, 0, GXGL_FUNC_ADD, GXGL_ONE, GXGL_ZERO, 1, 0, 0, 1),                                  /* 12 INVCOPY */
    L(GXGL_SAL_INV, 1, GXGL_FUNC_ADD, GXGL_ONE, GXGL_ONE, 0, 2108, 127, 1),                              /* 13 INVOR = (1−S) + D */
    L(GXGL_SAL_INV, 0, GXGL_FUNC_ADD, GXGL_ONE, GXGL_ZERO, 0, 6375, 255, 0),                             /* 14 NAND = INVCOPY */
    L(GXGL_SAL_UNO, 0, GXGL_FUNC_ADD, GXGL_ONE, GXGL_ZERO, 1, 0, 0, 1),                                  /* 15 SET */
};
#undef L
const GxGlLogic* gxgl_logicop(unsigned op) { return &LOGIC[op & 0xFu]; }

/* SOLO con la mezcla de GX (derivar.py gx): lo que gxtrad manda a aurora por el BP 0x41. RKO (02/12/26 22:35) — T9.10c (A): decisión del usuario
 * (opción b): esa tabla es AHORA gxestado_logicop_aprox (gxestado.c, con el porqué por fila); una sola tabla: aquí solo se devuelve. */
const uint8_t* gxgl_logicop_gx(unsigned op) { return gxestado_logicop_aprox(op); }

/* ============================================================ EL ESTADO ============================================================ */
static float f32de(uint32_t w) {
    float f;
    memcpy(&f, &w, 4);
    return f;
}

/* factor de GX (GX_BL_*) → GLenum; dst = 1 para el factor de destino (los códigos 2/3 cambian de sentido: GXBlendFactor DSTCLR/SRCCLR); sin
 * alfa en el EFB, DSTALPHA → ONE e INVDSTALPHA → ZERO (aurora gx.cpp, efb_has_alpha; un EFB sin alfa lee 255) */
static uint32_t factor(unsigned f, int dst, int alfa) {
    switch (f & 7u) {
    case 0: return GXGL_ZERO;
    case 1: return GXGL_ONE;
    case 2: return dst ? GXGL_SRC_COLOR : GXGL_DST_COLOR;
    case 3: return dst ? GXGL_ONE_MINUS_SRC_COLOR : GXGL_ONE_MINUS_DST_COLOR;
    case 4: return GXGL_SRC_ALPHA;
    case 5: return GXGL_ONE_MINUS_SRC_ALPHA;
    case 6: return alfa ? GXGL_DST_ALPHA : GXGL_ONE;
    default: return alfa ? GXGL_ONE_MINUS_DST_ALPHA : GXGL_ZERO;
    }
}

void gxgl_traducir(const GxRegFile* r, uint32_t ancho, uint32_t alto, GxGlEstado* e) { gxgl_traducir_esc(r, ancho, alto, 1.0f, 1.0f, NULL, NULL, NULL, e); }

/* RKO (03/12/26 01:34) — T9.11 (A): con escala y con los valores de la clase del 16:9 (gxgl.h). A escala 1 y sin reemplazos da los mismos bits que
 * gxgl_traducir de T9.10c: 2·ex/ancho con ex = 1 es 2/ancho exacto, y el scissor floor/ceil de enteros × 1 es el de antes */
void gxgl_traducir_esc(const GxRegFile* r, uint32_t ancho, uint32_t alto, float ex, float ey, const uint32_t* proy7, const uint32_t* vp6,
                       const uint32_t* sc2, GxGlEstado* e) {
    const uint32_t c0 = r->bp[0x41], c1 = r->bp[0x42], pe = r->bp[0x43], zm = r->bp[0x40], gm = r->bp[0x00];
    const unsigned fmt = pe & 7u;
    const int alfa = fmt == 1u; /* RGBA6_Z24: el único con alfa (GXPixelFmt; aurora efb_has_alpha) */
    const int up_c = (c0 >> 3) & 1u, up_a = (c0 >> 4) & 1u;
    int32_t sc[4];
    unsigned i;
    memset(e, 0, sizeof *e);
    e->fmt_pix = (uint8_t)fmt;
    e->alfa_efb = (uint8_t)alfa;
    if (fmt == 1u) e->marcas |= GXGL_M_RGBA6;
    else if (fmt == 2u) e->marcas |= GXGL_M_RGB565;
    else if (fmt != 0u) e->marcas |= GXGL_M_FMT_RARO;
    if (c0 & 4u) e->marcas |= GXGL_M_DITHER;
    /* máscaras: cmode0 bit 3 color, bit 4 alfa (GXSetColorUpdate / GXSetAlphaUpdate); sin alfa en el EFB, el alfa no se escribe */
    e->mask[0] = e->mask[1] = e->mask[2] = (uint8_t)up_c;
    e->mask[3] = (uint8_t)(up_a && alfa);
    /* la mezcla (cmode0: bit 0 mezcla, bit 1 lógica, bit 11 resta, 8-10 origen, 5-7 destino, 12-15 operación; GXSetBlendMode): con el bit 0,
     * resta (bit 11: d − s, sin factores) o mezcla; si no, con el bit 1, operación lógica; si no, nada */
    e->eq_rgb = e->eq_a = GXGL_FUNC_ADD;
    e->src_rgb = e->src_a = GXGL_ONE;
    e->dst_rgb = e->dst_a = GXGL_ZERO;
    e->op = (uint8_t)((c0 >> 12) & 0xFu);
    if (c0 & 1u) {
        e->blend = 1;
        if (c0 & (1u << 11)) {
            e->eq_rgb = e->eq_a = GXGL_FUNC_REVERSE_SUBTRACT; /* D·1 − S·1 (GX_BM_SUBTRACT: «dst − src», sin factores) */
            e->dst_rgb = e->dst_a = GXGL_ONE; /* RKO (02/12/26 22:15) — T9.10c (A): faltaba (lo vio la red sintética de B: salía d·0 − s) */
        } else {
            e->src_rgb = e->src_a = factor((c0 >> 8) & 7u, 0, alfa);
            e->dst_rgb = e->dst_a = factor((c0 >> 5) & 7u, 1, alfa);
        }
    } else if (c0 & 2u) {
        const GxGlLogic* l = gxgl_logicop(e->op);
        e->logic = 1;
        e->salida = l->salida;
        e->blend = l->blend;
        e->eq_rgb = e->eq_a = l->eq;
        e->src_rgb = e->src_a = l->src;
        e->dst_rgb = e->dst_a = l->dst;
        if (!l->exacta) e->marcas |= GXGL_M_LOGIC_APROX;
    }
    /* el alfa de destino (cmode1 bit 8, valor bits 0-7; GXSetDstAlpha): lo escrito en el alfa es la constante; la mezcla de color sigue con
     * el alfa del TEV. vitaGL no tiene glBlendColor: el fragmento saca alfa_efb en el alfa (gxsomb) y el alfa se escribe tal cual (ONE, ZERO).
     * Si un factor de color usa el alfa de ORIGEN, ese alfa ya es alfa_efb: se marca */
    if ((c1 & 0x100u) && e->mask[3]) {
        e->salida |= GXGL_SAL_ALFA_EFB;
        e->eq_a = GXGL_FUNC_ADD, e->src_a = GXGL_ONE, e->dst_a = GXGL_ZERO;
        if (!e->blend) e->blend = 1, e->eq_rgb = GXGL_FUNC_ADD, e->src_rgb = GXGL_ONE, e->dst_rgb = GXGL_ZERO;
        if (e->src_rgb == GXGL_SRC_ALPHA || e->src_rgb == GXGL_ONE_MINUS_SRC_ALPHA || e->dst_rgb == GXGL_SRC_ALPHA ||
            e->dst_rgb == GXGL_ONE_MINUS_SRC_ALPHA)
            e->marcas |= GXGL_M_DSTALFA_MEZCLA;
    }
    /* Z (zmode: bit 0 compara, 1-3 función GXCompare = orden de GL, bit 4 escribe; GXSetZMode). Sin comparar no se escribe (aurora gx.cpp
     * writesDepth = depthCompare && depthUpdate; y GL sin GL_DEPTH_TEST no escribe) */
    e->z_test = (uint8_t)(zm & 1u);
    e->z_func = GXGL_NEVER + ((zm >> 1) & 7u);
    e->z_escribe = (uint8_t)((zm & 1u) && ((zm >> 4) & 1u));
    if (!(zm & 1u) && ((zm >> 4) & 1u)) e->marcas |= GXGL_M_ZESC_SIN_TEST;
    if ((pe & 0x40u) && e->z_escribe && ((r->bp[0xF3] >> 16) & 0x3Fu) != 0x3Fu) e->marcas |= GXGL_M_ZTEMPRANA; /* alpha compare ≠ ALWAYS/ALWAYS */
    /* cull (genMode bits 14-15 del hardware: 1 = el GX_CULL_BACK del SDK, 2 = GX_CULL_FRONT; gx_geometry.c GXSetCullMode) */
    switch ((gm >> 14) & 3u) {
    case 1: e->cull = 1, e->cara = GXGL_BACK; break;
    case 2: e->cull = 1, e->cara = GXGL_FRONT; break;
    case 3: e->cull = 1, e->cara = GXGL_FRONT_AND_BACK, e->marcas |= GXGL_M_CULL_TODO; break;
    default: e->cara = GXGL_BACK; break;
    }
    /* scissor (inclusivo, en el EFB) → glScissor (y desde abajo), recortado al EFB */
    if (sc2 == NULL) {
        gxestado_scissor(r, sc);
    } else { /* RKO (03/12/26 01:34) — T9.11 (A): gxestado_scissor con BP 0x20/0x21 de la clase del 16:9 */
        const int32_t dx = 2 * (int32_t)(r->bp[0x59] & 0x3FFu), dy = 2 * (int32_t)((r->bp[0x59] >> 10) & 0x3FFu);
        sc[0] = (int32_t)((sc2[0] >> 12) & 0x7FFu) - dx, sc[1] = (int32_t)(sc2[0] & 0x7FFu) - dy;
        sc[2] = (int32_t)((sc2[1] >> 12) & 0x7FFu) - dx, sc[3] = (int32_t)(sc2[1] & 0x7FFu) - dy;
    }
    if (ex == 1.0f && ey == 1.0f) { /* T9.10c tal cual */
        int32_t x0 = sc[0] < 0 ? 0 : sc[0], y0 = sc[1] < 0 ? 0 : sc[1], x1 = sc[2], y1 = sc[3];
        if (x1 > (int32_t)ancho - 1) x1 = (int32_t)ancho - 1;
        if (y1 > (int32_t)alto - 1) y1 = (int32_t)alto - 1;
        e->sc_x = x0, e->sc_w = x1 >= x0 ? x1 - x0 + 1 : 0;
        e->sc_h = y1 >= y0 ? y1 - y0 + 1 : 0;
        e->sc_y = (int32_t)alto - 1 - y1;
        if (e->sc_h == 0) e->sc_y = 0;
    } else { /* RKO (03/12/26 01:34) — T9.11 (A): aurora map_logical_scissor: bordes × escala en float, floor el de arriba/izquierda y ceil el otro,
              * recortados al EFB físico (el rect lógico va de sc[0] a sc[2] + 1, inclusivo) */
        const int32_t wd = sc[2] - sc[0] + 1 > 0 ? sc[2] - sc[0] + 1 : 0, ht = sc[3] - sc[1] + 1 > 0 ? sc[3] - sc[1] + 1 : 0;
        const float fl = (float)sc[0] * ex, ft = (float)sc[1] * ey, fr = (float)(sc[0] + wd) * ex, fb = (float)(sc[1] + ht) * ey;
        int32_t l = (int32_t)floorf(fl), t = (int32_t)floorf(ft), rr = (int32_t)ceilf(fr), b = (int32_t)ceilf(fb);
        if (l < 0) l = 0;
        if (l > (int32_t)ancho) l = (int32_t)ancho;
        if (t < 0) t = 0;
        if (t > (int32_t)alto) t = (int32_t)alto;
        if (rr < l) rr = l;
        if (rr > (int32_t)ancho) rr = (int32_t)ancho;
        if (b < t) b = t;
        if (b > (int32_t)alto) b = (int32_t)alto;
        e->sc_x = l, e->sc_w = rr - l, e->sc_h = b - t;
        e->sc_y = e->sc_h ? (int32_t)alto - b : 0;
    }
    /* viewport y proyección → u_proy (gxgl.h, CONVENCIONES), en doble */
    {
        const uint32_t* V = vp6 != NULL ? vp6 : &r->xf_reg[0x1A];
        const uint32_t* P = proy7 != NULL ? proy7 : &r->xf_reg[0x20];
        const double sx = f32de(V[0]), sy = f32de(V[1]), sz = f32de(V[2]);
        const double ox = f32de(V[3]), oy = f32de(V[4]), oz = f32de(V[5]);
        const double p0 = f32de(P[0]), p1 = f32de(P[1]), p2 = f32de(P[2]);
        const double p3 = f32de(P[3]), p4 = f32de(P[4]), p5 = f32de(P[5]);
        /* RKO (03/12/26 01:34) — T9.11 (A): 2·esc/tamaño físico = 2/tamaño lógico (aurora map_logical_viewport: el origen − 1/12 lógico y × escala) */
        const double kx = 2.0 * (double)ex / ancho, ky = 2.0 * (double)ey / alto;
        /* RKO (02/12/26 22:15) — T9.10c (A): el desplazamiento de BP 0x59 (GXSetScissorBoxOffset) también mueve la geometría: EFB = pantalla −
         * desplazamiento (= 2·campo − 342), como el scissor (B, AVISOS 22:00; en el juego el campo es siempre 171: 0 px) */
        const double cx = ox - 2.0 * (double)(r->bp[0x59] & 0x3FFu), cy = oy - 2.0 * (double)((r->bp[0x59] >> 10) & 0x3FFu);
        double X[4] = {0, 0, 0, 0}, Y[4] = {0, 0, 0, 0}, Z[4] = {0, 0, 0, 0}, W[4] = {0, 0, 0, 0};
        if (P[6] == 0) { /* perspectiva */
            X[0] = p0, X[2] = p1, Y[1] = p2, Y[2] = p3, Z[2] = p4, Z[3] = p5, W[2] = -1.0;
        } else {
            X[0] = p0, X[3] = p1, Y[1] = p2, Y[3] = p3, Z[2] = p4, Z[3] = p5, W[3] = 1.0;
        }
        /* RKO (02/12/26 23:07) — T9.10c (R): la GC muestrea cada píxel en 7/12, no en 1/2 como GL (T7.16; aurora lo aplica en map_logical_viewport,
         * aurora-src lib/gx/gx.hpp kPixelCenterOffset): la geometría va GXGL_CENTRO_PX = 1/12 de píxel arriba y a la izquierda en el EFB. Solo en
         * u_proy (lo que se rasteriza); vp_* sigue siendo el viewport de GX y el scissor no se mueve. Sin esto, cada arista de contraste quedaba
         * a 1/12 px de la de aurora y los empates casco/cuerpo del contorno se resolvían distinto: las «motas» de personajes (R, AVISOS 23:06) */
        for (i = 0; i < 4; i++) {
            e->proy[0 + i] = (float)(kx * ((cx - GXGL_CENTRO_PX) * W[i] + sx * X[i]) - W[i]);
            e->proy[4 + i] = (float)(W[i] - ky * ((cy - GXGL_CENTRO_PX) * W[i] + sy * Y[i]));
            e->proy[8 + i] = (float)(2.0 * Z[i] + W[i]);
            e->proy[12 + i] = (float)W[i];
        }
        e->vp_w = (float)(2.0 * sx), e->vp_h = (float)(-2.0 * sy);
        e->vp_x = (float)(cx - sx), e->vp_y = (float)(cy + sy);
        e->z_cerca = (float)((oz - sz) / 16777215.0), e->z_lejos = (float)(oz / 16777215.0);
        e->zr[0] = (float)(sz / 2.0), e->zr[1] = (float)(oz - sz / 2.0); /* z de GX = oz + sz·ndc_gx = (sz/2)·ndc_gl + (oz − sz/2) */
        /* glDepthRangef recorta a [0, 1] (GLES2 §2.12.1); se recorta aquí para que el oráculo vea lo mismo que GL */
        if (!(e->z_cerca > 0.0f)) e->z_cerca = 0.0f;
        if (e->z_cerca > 1.0f) e->z_cerca = 1.0f;
        if (!(e->z_lejos > 0.0f)) e->z_lejos = 0.0f;
        if (e->z_lejos > 1.0f) e->z_lejos = 1.0f;
    }
}

/* ============================================================ RKO (03/12/26 01:34) — T9.11 (A): ESCALA, COPIAS Y RITMO ============================================================
 * Todo en float como aurora (aurora-src lib/gx/gx_shared.cpp map_logical_copy_rect y scale_copy_dst; port/src/gfx/aurora_comun.cpp tam_efb), para que
 * los redondeos caigan del mismo lado. */
void gxgl_tam(float escala, float aspecto, uint32_t* ancho, uint32_t* alto) {
    long h = lroundf((float)GXGL_LOG_ALTO * escala), w;
    if (h < 1) h = 1;
    w = aspecto > 0.0f ? lroundf((float)h * aspecto) : lroundf((float)GXGL_LOG_ANCHO * escala);
    if (w < 1) w = 1;
    *ancho = (uint32_t)w, *alto = (uint32_t)h;
}

static int32_t px_borde(float v, uint32_t max) { /* aurora: clamp(int(ceil(v − 0,5)), 0, max) */
    int32_t p = (int32_t)ceilf(v - 0.5f);
    if (p < 0) p = 0;
    if (p > (int32_t)max) p = (int32_t)max;
    return p;
}
void gxgl_copia_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t ancho, uint32_t alto, float ex, float ey, int32_t out[4]) {
    /* el borde movido 1/12 de píxel lógico arriba y a la izquierda, como la geometría (T7.16); a escala entera da los enteros de siempre */
    const float ox = (float)x - (float)GXGL_CENTRO_PX, oy = (float)y - (float)GXGL_CENTRO_PX;
    const int32_t l = px_borde(ox * ex, ancho), t = px_borde(oy * ey, alto);
    int32_t r = px_borde((ox + (float)w) * ex, ancho), b = px_borde((oy + (float)h) * ey, alto);
    if (w > 0 && r <= l) r = l + 1 < (int32_t)ancho ? l + 1 : (int32_t)ancho;
    if (h > 0 && b <= t) b = t + 1 < (int32_t)alto ? t + 1 : (int32_t)alto;
    out[0] = l, out[1] = t, out[2] = r - l > 0 ? r - l : 0, out[3] = b - t > 0 ? b - t : 0;
}
void gxgl_copia_dst(uint32_t dw, uint32_t dh, float ex, float ey, uint32_t* w, uint32_t* h) {
    long a = lroundf((float)dw * ex), b = lroundf((float)dh * ey);
    *w = (uint32_t)(a < 1 ? 1 : a), *h = (uint32_t)(b < 1 ? 1 : b);
}
void gxgl_filtro_v(uint32_t v0, uint32_t v1, uint32_t out[3]) { /* 7 coeficientes de 6 bits: 0-3 en BP 0x53, 4-6 en BP 0x54 */
#define C6(v, i) (((v) >> (6u * (i))) & 0x3Fu)
    out[0] = C6(v0, 0) + C6(v0, 1);
    out[1] = C6(v0, 2) + C6(v0, 3) + C6(v1, 0);
    out[2] = C6(v1, 1) + C6(v1, 2);
#undef C6
}
uint32_t gxgl_ritmo(uint32_t m, double hz_juego, double hz_pant) {
    if (!(hz_pant > 0.0) || hz_juego == hz_pant) return m;
    /* fase de medio frame: el vblank 0 ve el frame 0 y la primera repetición cae hacia la mitad del ciclo (con 59,94 frente a 60: una cada
     * 1001 vblanks, ≈ 16,7 s) */
    return (uint32_t)floor(((double)m + 0.5) * hz_juego / hz_pant);
}
