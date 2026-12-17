/* RKO (02/12/26 22:16) — T9.10c (A): test_gxgl, la prueba SIN GL de gxgl_estado.c (gxgl.h): (1) cada fila de la operación lógica, evaluada con el modelo de
 * la mezcla de una GPU sobre unorm8 (el de build/t910c/a/logicop/derivar.py) frente a la operación bit a bit de GX en los 65 536 pares (s, d),
 * da lo que la fila declara (exacta, error medio, máximo, extremos); (2) gxgl_traducir con registros hechos a mano: mezcla y factores, resta, alfa
 * del EFB, alfa de destino, Z, cull, scissor, viewport y proyección (un punto de NDC de GX a NDC de GL y a la z de 24 bits). */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "gxgl.h"

static int fallos;
#define CHECK(c, ...) do { if (!(c)) { fallos++; fprintf(stderr, "FALLO %s:%d: ", __FILE__, __LINE__); fprintf(stderr, __VA_ARGS__); fputc('\n', stderr); } } while (0)

static unsigned ref(unsigned op, unsigned s, unsigned d) {
    const unsigned ns = ~s & 255u, nd = ~d & 255u;
    switch (op) {
    case 0: return 0;
    case 1: return s & d;
    case 2: return s & nd;
    case 3: return s;
    case 4: return ns & d;
    case 5: return d;
    case 6: return s ^ d;
    case 7: return s | d;
    case 8: return ~(s | d) & 255u;
    case 9: return ~(s ^ d) & 255u;
    case 10: return nd;
    case 11: return s | nd;
    case 12: return ns;
    case 13: return ns | d;
    case 14: return ~(s & d) & 255u;
    default: return 255;
    }
}
static double fac(uint32_t f, double S, double D) {
    switch (f) {
    case GXGL_ZERO: return 0;
    case GXGL_ONE: return 1;
    case GXGL_SRC_COLOR: return S;
    case GXGL_ONE_MINUS_SRC_COLOR: return 1 - S;
    case GXGL_DST_COLOR: return D;
    case GXGL_ONE_MINUS_DST_COLOR: return 1 - D;
    default: return -1000;
    }
}
static unsigned mezcla(const GxGlLogic* l, unsigned s, unsigned d) {
    const unsigned so = l->salida == GXGL_SAL_INV ? 255u - s : l->salida == GXGL_SAL_CERO ? 0u : l->salida == GXGL_SAL_UNO ? 255u : s;
    const double S = so / 255.0, D = d / 255.0;
    double f;
    if (!l->blend) f = S;
    else if (l->eq == GXGL_MIN) f = S < D ? S : D;
    else if (l->eq == GXGL_MAX) f = S > D ? S : D;
    else {
        const double a = S * fac(l->src, S, D), b = D * fac(l->dst, S, D);
        f = l->eq == GXGL_FUNC_ADD ? a + b : l->eq == GXGL_FUNC_SUBTRACT ? a - b : b - a;
    }
    if (f < 0) f = 0;
    if (f > 1) f = 1;
    return (unsigned)(f * 255.0 + 0.5);
}

static void logic(void) {
    unsigned op, s, d;
    for (op = 0; op < 16; op++) {
        const GxGlLogic* l = gxgl_logicop(op);
        unsigned long tot = 0;
        unsigned mx = 0, ext = 1;
        for (s = 0; s < 256; s++)
            for (d = 0; d < 256; d++) {
                const unsigned g = mezcla(l, s, d), r = ref(op, s, d), e = g > r ? g - r : r - g;
                tot += e;
                if (e > mx) mx = e;
                if (e && (s == 0 || s == 255) && (d == 0 || d == 255)) ext = 0;
            }
        CHECK(l->exacta == (tot == 0), "op %u: exacta %u, error total %lu", op, l->exacta, tot);
        CHECK((unsigned)(tot * 100.0 / 65536.0 + 0.5) == l->err_medio, "op %u: err_medio %u, medido %.4f", op, l->err_medio, tot / 65536.0);
        CHECK(mx == l->err_max, "op %u: err_max %u, medido %u", op, l->err_max, mx);
        CHECK(ext == l->extremos, "op %u: extremos %u, medido %u", op, l->extremos, ext);
        CHECK(l->salida <= GXGL_SAL_UNO, "op %u: salida %u", op, l->salida);
    }
}

static uint32_t fbits(float f) {
    uint32_t w;
    memcpy(&w, &f, 4);
    return w;
}
/* el registro de un frame normal: viewport 640×480, perspectiva near 0,1 far 32768, scissor entero, BP 0x59 = 171|171 (0 px) */
static void base(GxRegFile* r) {
    memset(r, 0, sizeof *r);
    r->xf_reg[0x1A] = fbits(320.0f), r->xf_reg[0x1B] = fbits(-240.0f), r->xf_reg[0x1C] = fbits(16777215.0f);
    r->xf_reg[0x1D] = fbits(320.0f + 342.0f), r->xf_reg[0x1E] = fbits(240.0f + 342.0f), r->xf_reg[0x1F] = fbits(16777215.0f);
    r->xf_reg[0x20] = fbits(1.5f), r->xf_reg[0x21] = fbits(0.0f), r->xf_reg[0x22] = fbits(2.0f), r->xf_reg[0x23] = fbits(0.0f);
    r->xf_reg[0x24] = fbits(-0.1f / 32767.9f), r->xf_reg[0x25] = fbits(-32768.0f * 0.1f / 32767.9f), r->xf_reg[0x26] = 0;
    r->bp[0x20] = 342u | (342u << 12), r->bp[0x21] = (342u + 479u) | ((342u + 639u) << 12), r->bp[0x59] = 171u | (171u << 10);
    r->bp[0x41] = 0x18u; /* color y alfa update */
    r->bp[0x40] = 0x17u; /* compara LEQUAL y escribe */
}
static void punto(const GxGlEstado* e, const double p[4], double o[4]) {
    unsigned i, k;
    for (i = 0; i < 4; i++) {
        o[i] = 0;
        for (k = 0; k < 4; k++) o[i] += e->proy[4 * i + k] * p[k];
    }
}

static void traducir(void) {
    GxRegFile r;
    GxGlEstado e;
    double p[4], o[4];
    /* sin mezcla */
    base(&r);
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(!e.blend && e.mask[0] && e.mask[1] && e.mask[2] && !e.mask[3], "sin mezcla / máscaras (RGB8: sin alfa)");
    CHECK(e.z_test && e.z_func == GXGL_NEVER + 3u && e.z_escribe, "z");
    CHECK(e.sc_x == 0 && e.sc_y == 48 && e.sc_w == 640 && e.sc_h == 480, "scissor %d %d %d %d", e.sc_x, e.sc_y, e.sc_w, e.sc_h);
    CHECK(fabs(e.vp_x) < 1e-6 && fabs(e.vp_y) < 1e-6 && fabs(e.vp_w - 640) < 1e-6 && fabs(e.vp_h - 480) < 1e-6, "viewport");
    CHECK(e.z_cerca == 0.0f && e.z_lejos == 1.0f, "rango de z %g %g", e.z_cerca, e.z_lejos);
    /* un punto de vista a z = −100 en el centro: NDC de GL (0, 1 − 2·240/528) y la z de GX */
    p[0] = 0, p[1] = 0, p[2] = -100, p[3] = 1;
    punto(&e, p, o);
    /* RKO (02/12/26 23:07) — T9.10c (R): con el centro de píxel de la GC (GXGL_CENTRO_PX = 1/12 px arriba-izquierda) */
    CHECK(fabs(o[0] / o[3] + 2.0 * GXGL_CENTRO_PX / 640.0) < 1e-6 && fabs(o[1] / o[3] - (1.0 - 2.0 * (240.0 - GXGL_CENTRO_PX) / 528.0)) < 1e-6, "centro: %g %g",
          o[0] / o[3], o[1] / o[3]);
    {
        const double ndc_gx = (-0.1 / 32767.9 * -100.0 + -32768.0 * 0.1 / 32767.9) / 100.0, z_gx = 16777215.0 + 16777215.0 * ndc_gx;
        const double z_gl = e.zr[0] * (o[2] / o[3]) + e.zr[1];
        CHECK(fabs(z_gl - z_gx) < 2.0, "z de 24 bits: %f frente a %f", z_gl, z_gx);
        CHECK(o[2] / o[3] > -1 && o[2] / o[3] < 1, "dentro del clip de GL");
    }
    /* la esquina de arriba a la izquierda del viewport de GX (ndc x −1, y +1) → píxel (0, 0) del EFB = arriba en GL: NDC (−1, 1) */
    p[0] = -100.0 / 1.5, p[1] = 100.0 / 2.0, p[2] = -100, p[3] = 1;
    punto(&e, p, o);
    CHECK(fabs(o[0] / o[3] + 1 + 2.0 * GXGL_CENTRO_PX / 640.0) < 1e-5 && fabs(o[1] / o[3] - 1 - 2.0 * GXGL_CENTRO_PX / 528.0) < 1e-5, "esquina: %g %g",
          o[0] / o[3], o[1] / o[3]);
    /* el desplazamiento de BP 0x59 mueve la geometría y el scissor igual (EFB = pantalla − desplazamiento) */
    base(&r);
    r.bp[0x59] = (171u + 8u) | ((171u + 4u) << 10);
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(fabs(e.vp_x + 16) < 1e-6 && fabs(e.vp_y + 8) < 1e-6, "viewport con desplazamiento %g %g", e.vp_x, e.vp_y);
    CHECK(e.sc_x == 0 && e.sc_w == 640 - 16 && e.sc_h == 480 - 8, "scissor con desplazamiento %d %d %d", e.sc_x, e.sc_w, e.sc_h);
    /* mezcla: origen DSTCLR (2), destino INVSRCCLR (3) */
    base(&r);
    r.bp[0x41] = 0x18u | 1u | (2u << 8) | (3u << 5);
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(e.blend && e.eq_rgb == GXGL_FUNC_ADD && e.src_rgb == GXGL_DST_COLOR && e.dst_rgb == GXGL_ONE_MINUS_SRC_COLOR, "mezcla DSTCLR/INVSRCCLR");
    /* DSTALPHA sin alfa en el EFB (RGB8) → ONE; con RGBA6 → DST_ALPHA */
    r.bp[0x41] = 0x18u | 1u | (6u << 8) | (7u << 5);
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(e.src_rgb == GXGL_ONE && e.dst_rgb == GXGL_ZERO, "DSTALPHA en RGB8");
    r.bp[0x43] = 1;
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(e.src_rgb == GXGL_DST_ALPHA && e.dst_rgb == GXGL_ONE_MINUS_DST_ALPHA && e.mask[3], "DSTALPHA en RGBA6");
    /* resta: d − s, sin factores */
    base(&r);
    r.bp[0x41] = 0x18u | 1u | (1u << 11) | (4u << 8);
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(e.blend && e.eq_rgb == GXGL_FUNC_REVERSE_SUBTRACT && e.src_rgb == GXGL_ONE && e.dst_rgb == GXGL_ONE, "resta");
    /* lógica: la fila de la tabla */
    base(&r);
    r.bp[0x41] = 0x18u | 2u | (12u << 12);
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(e.logic && e.op == 12 && e.salida == GXGL_SAL_INV && !e.blend, "INVCOPY");
    /* con la mezcla puesta, la lógica no cuenta */
    r.bp[0x41] |= 1u;
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(!e.logic && e.blend, "mezcla gana a la lógica");
    /* alfa de destino con RGBA6 y alfa update: el alfa sale de alfa_efb */
    base(&r);
    r.bp[0x43] = 1, r.bp[0x42] = 0x100u | 0x80u;
    gxgl_traducir(&r, 640, 528, &e);
    CHECK((e.salida & GXGL_SAL_ALFA_EFB) && e.blend && e.src_a == GXGL_ONE && e.dst_a == GXGL_ZERO, "alfa de destino");
    r.bp[0x41] = 0x18u | 1u | (4u << 8) | (5u << 5);
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(e.marcas & GXGL_M_DSTALFA_MEZCLA, "alfa de destino con SRCALPHA: marcado");
    /* cull: bits 14-15 del hardware (1 = el «back» del SDK) */
    base(&r);
    r.bp[0x00] = 1u << 14;
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(e.cull && e.cara == GXGL_BACK, "cull 1");
    r.bp[0x00] = 2u << 14;
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(e.cull && e.cara == GXGL_FRONT, "cull 2");
    r.bp[0x00] = 3u << 14;
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(e.cull && e.cara == GXGL_FRONT_AND_BACK && (e.marcas & GXGL_M_CULL_TODO), "cull 3");
    /* Z sin comparar: no escribe (como aurora) y se marca */
    base(&r);
    r.bp[0x40] = 0x10u;
    gxgl_traducir(&r, 640, 528, &e);
    CHECK(!e.z_test && !e.z_escribe && (e.marcas & GXGL_M_ZESC_SIN_TEST), "z sin comparar");
    /* ortográfica: z de GX = oz + sz·(p4·z + p5) */
    base(&r);
    r.xf_reg[0x26] = 1, r.xf_reg[0x20] = fbits(2.0f / 640.0f), r.xf_reg[0x21] = fbits(-1.0f), r.xf_reg[0x22] = fbits(-2.0f / 480.0f);
    r.xf_reg[0x23] = fbits(1.0f), r.xf_reg[0x24] = fbits(-0.001f), r.xf_reg[0x25] = fbits(-0.5f);
    gxgl_traducir(&r, 640, 528, &e);
    p[0] = 0, p[1] = 0, p[2] = 100, p[3] = 1; /* píxel (0, 0): NDC de GX (−1, +1) */
    punto(&e, p, o);
    CHECK(fabs(o[0] + 1 + 2.0 * GXGL_CENTRO_PX / 640.0) < 1e-5 && fabs(o[1] - 1 - 2.0 * GXGL_CENTRO_PX / 528.0) < 1e-5 && o[3] == 1, "ortográfica: %g %g %g",
          o[0], o[1], o[3]);
    CHECK(fabs(e.zr[0] * o[2] + e.zr[1] - (16777215.0 + 16777215.0 * (-0.1 - 0.5))) < 2.0, "z ortográfica");
}

/* RKO (03/12/26 01:37) — T9.11 (A): la parte pura de la escala, el 16:9, las copias y el ritmo (gxgl.h) */
static void escala(void) {
    GxRegFile r;
    GxGlEstado a, b;
    uint32_t w, h, fv[3], i, rep;
    int32_t rc[4];
    double p[4], o[4];
    /* tamaños de la Vita (ADR 008, «Menú gráfico») */
    gxgl_tam(0.85f, 0.0f, &w, &h); CHECK(w == 544 && h == 408, "4:3 a 0,85: %ux%u", w, h);
    gxgl_tam(544.0f / 480.0f, 0.0f, &w, &h); CHECK(w == 725 && h == 544, "4:3 a 1,1333: %ux%u", w, h);
    gxgl_tam(0.85f, 960.0f / 544.0f, &w, &h); CHECK(w == 720 && h == 408, "960:544 a 0,85: %ux%u", w, h);
    gxgl_tam(544.0f / 480.0f, 960.0f / 544.0f, &w, &h); CHECK(w == 960 && h == 544, "960:544 a 1,1333: %ux%u", w, h);
    gxgl_tam(1.0f, 0.0f, &w, &h); CHECK(w == 640 && h == 480, "4:3 a 1: %ux%u", w, h);
    /* a escala 1 y sin reemplazos, gxgl_traducir_esc = gxgl_traducir bit a bit (T9.10c no cambia) */
    base(&r);
    gxgl_traducir(&r, 640, 528, &a), gxgl_traducir_esc(&r, 640, 528, 1.0f, 1.0f, NULL, NULL, NULL, &b);
    CHECK(memcmp(&a, &b, sizeof a) == 0, "traducir_esc a escala 1");
    { /* los reemplazos con los mismos valores del registro, también */
        uint32_t P[7], V[6], S[2];
        memcpy(P, &r.xf_reg[0x20], sizeof P), memcpy(V, &r.xf_reg[0x1A], sizeof V), S[0] = r.bp[0x20], S[1] = r.bp[0x21];
        gxgl_traducir_esc(&r, 640, 528, 1.0f, 1.0f, P, V, S, &b);
        CHECK(memcmp(&a, &b, sizeof a) == 0, "traducir_esc con los reemplazos del registro");
    }
    /* a 1,5 × 1,1333 (960×544, 16:9 de la Vita): el scissor entero (0..639, 0..479) llena el FBO y la esquina lógica (640, 480) cae en la física
     * (960, 544) con el 1/12 movido también × escala */
    gxgl_traducir_esc(&r, 960, 544, 1.5f, 544.0f / 480.0f, NULL, NULL, NULL, &b);
    CHECK(b.sc_x == 0 && b.sc_y == 0 && b.sc_w == 960 && b.sc_h == 544, "scissor a 960×544: %d %d %d %d", b.sc_x, b.sc_y, b.sc_w, b.sc_h);
    r.xf_reg[0x26] = 1, r.xf_reg[0x20] = fbits(2.0f / 640.0f), r.xf_reg[0x21] = fbits(-1.0f), r.xf_reg[0x22] = fbits(-2.0f / 480.0f);
    r.xf_reg[0x23] = fbits(1.0f), r.xf_reg[0x24] = fbits(-0.001f), r.xf_reg[0x25] = fbits(-0.5f);
    gxgl_traducir_esc(&r, 960, 544, 1.5f, 544.0f / 480.0f, NULL, NULL, NULL, &b);
    p[0] = 640, p[1] = 480, p[2] = 100, p[3] = 1;
    punto(&b, p, o);
    CHECK(fabs(o[0] - (1 - 2.0 * 1.5 * GXGL_CENTRO_PX / 960.0)) < 1e-5 && fabs(o[1] + 1 - 2.0 * (544.0 / 480.0) * GXGL_CENTRO_PX / 544.0) < 1e-5,
          "esquina a 960×544: %g %g", o[0], o[1]);
    /* scissor a escala no entera: hacia fuera */
    base(&r);
    r.bp[0x20] = (342u + 10u) | ((342u + 11u) << 12), r.bp[0x21] = (342u + 20u) | ((342u + 21u) << 12);
    gxgl_traducir_esc(&r, 725, 544, 725.0f / 640.0f, 544.0f / 480.0f, NULL, NULL, NULL, &b);
    CHECK(b.sc_x == (int32_t)floorf(11.0f * (725.0f / 640.0f)) && b.sc_w == (int32_t)ceilf(22.0f * (725.0f / 640.0f)) - b.sc_x, "scissor hacia fuera x %d %d",
          b.sc_x, b.sc_w);
    CHECK(b.sc_y == 544 - (int32_t)ceilf(21.0f * (544.0f / 480.0f)), "scissor hacia fuera y %d", b.sc_y);
    /* copias: a escala 1 el rect lógico; a 1,4708 el borde de la sombra de 256 deja fuera el píxel 376 (aurora gx_shared.cpp, T7.14) */
    gxgl_copia_rect(0, 0, 256, 256, 640, 528, 1.0f, 1.0f, rc); CHECK(rc[0] == 0 && rc[1] == 0 && rc[2] == 256 && rc[3] == 256, "rect a 1");
    gxgl_copia_rect(16, 8, 100, 50, 640, 528, 1.0f, 1.0f, rc); CHECK(rc[0] == 16 && rc[1] == 8 && rc[2] == 100 && rc[3] == 50, "rect desplazado a 1");
    gxgl_copia_rect(0, 0, 256, 256, 941, 706, 1.4708f, 1.4708f, rc); CHECK(rc[2] == 376, "rect a 1,4708: ancho %d", rc[2]);
    gxgl_copia_rect(0, 0, 640, 480, 960, 544, 1.5f, 544.0f / 480.0f, rc); CHECK(rc[2] == 960 && rc[3] == 544, "pantalla a 960×544: %dx%d", rc[2], rc[3]);
    gxgl_copia_dst(320, 240, 1.5f, 544.0f / 480.0f, &w, &h); CHECK(w == 480 && h == 272, "destino 320×240 a 960×544: %ux%u", w, h);
    gxgl_copia_dst(256, 256, 1.0f, 1.0f, &w, &h); CHECK(w == 256 && h == 256, "destino a 1");
    /* el filtro de SCON4 (8, 8, 10, 12, 10, 8, 8; censo de T7.17) */
    gxgl_filtro_v(8u | 8u << 6 | 10u << 12 | 12u << 18, 10u | 8u << 6 | 8u << 12, fv);
    CHECK(fv[0] == 16 && fv[1] == 32 && fv[2] == 16, "filtro %u %u %u", fv[0], fv[1], fv[2]);
    /* ritmo: con 59,94 frente a 60, una repetición cada 1001 vblanks; anclado, ninguna */
    for (i = 1, rep = 0; i < 10010u; i++) rep += gxgl_ritmo(i, 60000.0 / 1001.0, 60.0) == gxgl_ritmo(i - 1u, 60000.0 / 1001.0, 60.0);
    CHECK(rep == 10, "repeticiones en 10010 vblanks: %u", rep);
    CHECK(gxgl_ritmo(0, 60000.0 / 1001.0, 60.0) == 0 && gxgl_ritmo(123, 60.0, 60.0) == 123, "ritmo: el vblank 0 y anclado");
}

int main(void) {
    logic();
    traducir();
    escala();
    if (fallos) fprintf(stderr, "test_gxgl: %d fallos\n", fallos);
    else printf("test_gxgl: bien\n");
    return fallos != 0;
}
