/* RKO (28/11/26 21:12) — T9.10a (B): la prueba de la referencia independiente del TEV (gxtev_ref.c) con RESPUESTAS A MANO (cada caso con su cuenta).
 * Sin datos del juego ni gxtev.c: solo gxtev_ref.c y los tipos de gxtev.h. Código 0 todo bien; 1 algún caso mal (lo dice por stderr). */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "gxtev_ref.h"

static int g_mal;
#define IGUAL(x, y)                                                                                                   \
    do {                                                                                                              \
        long x_ = (long)(x), y_ = (long)(y);                                                                          \
        if (x_ != y_) fprintf(stderr, "test_gxtev_ref:%d: %s = %ld, esperaba %ld\n", __LINE__, #x, x_, y_), g_mal = 1; \
    } while (0)
#define IGUALF(x, y)                                                                                                  \
    do {                                                                                                              \
        float x_ = (x), y_ = (y);                                                                                     \
        if (memcmp(&x_, &y_, 4) != 0) fprintf(stderr, "test_gxtev_ref:%d: %s = %.9g, esperaba %.9g\n", __LINE__, #x, x_, y_), g_mal = 1; \
    } while (0)

static uint32_t fw(float f) { uint32_t w; memcpy(&w, &f, 4); return w; }

/* un registro con una etapa y el swap 0 identidad: color d = dc, alfa d = da, lo demás ZERO; textura activa (mapa 0, coord 0), canal 0 */
static void base(GxRegFile* r, GxTevBanco* k, unsigned dc, unsigned da) {
    memset(r, 0, sizeof *r), memset(k, 0, sizeof *k);
    r->bp[0x00] = 0u << 10;                                 /* 1 etapa */
    r->bp[0xC0] = 15u << 12 | 15u << 8 | 15u << 4 | dc | 1u << 19;   /* a=b=c=ZERO, clamp */
    r->bp[0xC1] = 7u << 13 | 7u << 10 | 7u << 7 | da << 4 | 1u << 19;
    r->bp[0x28] = 0u | 0u << 3 | 1u << 6 | 0u << 7;
    r->bp[0xF6] = 0u | 1u << 2, r->bp[0xF7] = 2u | 3u << 2; /* tabla 0: r g b a */
    r->bp[0xF3] = 7u << 16 | 7u << 19;                      /* ALWAYS AND ALWAYS */
}

int main(void) {
    static GxRegFile r;
    static GxTevBanco k;
    GxTevPixEnt e;
    GxTevPixSal s;
    /* ---- piezas ---- */
    IGUAL(gxtev_ref_s11(0x7FF), -1);
    IGUAL(gxtev_ref_s11(0x400), -1024);
    IGUAL(gxtev_ref_s11(0x3FF), 1023);
    IGUAL(gxtev_ref_s11(0xFFF), -1); /* solo 11 bits */
    /* a = 255, c = 0: (255·256 + 128) >> 8 = 255 */
    IGUAL(gxtev_ref_combinar(255, 0, 0, 0, 0, 0, 0, 1), 255);
    /* c = 255 → c' = 256: b entero */
    IGUAL(gxtev_ref_combinar(0, 255, 255, 0, 0, 0, 0, 1), 255);
    /* 100·127 + 200·129 = 38500; +128 = 38628; >> 8 = 150; + d 10 = 160 */
    IGUAL(gxtev_ref_combinar(100, 200, 128, 10, 0, 0, 0, 1), 160);
    /* SUB: (255·256 + 127) >> 8 = 255; 255 − 255 = 0; con d = 0, −255 → 0 con clamp, −255 sin él */
    IGUAL(gxtev_ref_combinar(0, 255, 255, 255, 1, 0, 0, 1), 0);
    IGUAL(gxtev_ref_combinar(0, 255, 255, 0, 1, 0, 0, 1), 0);
    IGUAL(gxtev_ref_combinar(0, 255, 255, 0, 1, 0, 0, 0), -255);
    /* SUB con redondeo 127: a = 1, c = 0: (256 + 127) >> 8 = 1 → d 5 − 1 = 4 */
    IGUAL(gxtev_ref_combinar(1, 0, 0, 5, 1, 0, 0, 0), 4);
    /* bias +128, ×4: (100 + 128)·4 = 912 → 255 con clamp; 912 sin él */
    IGUAL(gxtev_ref_combinar(0, 0, 0, 100, 0, 1, 2, 1), 255);
    IGUAL(gxtev_ref_combinar(0, 0, 0, 100, 0, 1, 2, 0), 912);
    /* bias −128: 100 − 128 = −28 */
    IGUAL(gxtev_ref_combinar(0, 0, 0, 100, 0, 2, 0, 0), -28);
    /* ×2: (255·256·2 + 128) >> 8 = 510 */
    IGUAL(gxtev_ref_combinar(255, 0, 0, 0, 0, 0, 1, 0), 510);
    /* ÷2: sin redondeo; 101 → 50; −3 → ⌊−1,5⌋ = −2; a = 255, c = 0: (65280 >> 8 = 255 + 2·0)… (0 + 255) >> 1 = 127 */
    IGUAL(gxtev_ref_combinar(0, 0, 0, 101, 0, 0, 3, 0), 50);
    IGUAL(gxtev_ref_combinar(0, 0, 0, -3, 0, 0, 3, 0), -2);
    IGUAL(gxtev_ref_combinar(255, 0, 0, 0, 0, 0, 3, 0), 127);
    /* s11: sin clamp, a [−1024, 1023] */
    IGUAL(gxtev_ref_combinar(0, 0, 0, 1000, 0, 1, 2, 0), 1023);
    IGUAL(gxtev_ref_combinar(255, 255, 255, -1024, 1, 0, 0, 0), -1024);
    IGUAL(gxtev_ref_konst_frac(0), 255);
    IGUAL(gxtev_ref_konst_frac(4), 128);
    IGUAL(gxtev_ref_konst_frac(7), 32);
    IGUAL(gxtev_ref_acmp(4, 100, 100), 0);
    IGUAL(gxtev_ref_acmp(6, 100, 100), 1);
    IGUAL(gxtev_ref_acmp(0, 0, 0), 0);
    IGUAL(gxtev_ref_acmp(7, 0, 255), 1);

    /* ---- el píxel ---- */
    memset(&e, 0, sizeof e);
    e.tex[0][0] = 10, e.tex[0][1] = 20, e.tex[0][2] = 30, e.tex[0][3] = 40;
    base(&r, &k, 8, 4); /* d = TEXC / TEXA */
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 10); IGUAL(s.rgba[1], 20); IGUAL(s.rgba[2], 30); IGUAL(s.rgba[3], 40); IGUAL(s.descartado, 0); IGUAL(s.alfa_efb, 40);
    /* tswap = 1 con la tabla 1 = (a, b, g, r) */
    r.bp[0xC1] |= 1u << 2, r.bp[0xF8] = 3u | 2u << 2, r.bp[0xF9] = 1u | 0u << 2;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 40); IGUAL(s.rgba[1], 30); IGUAL(s.rgba[2], 20); IGUAL(s.rgba[3], 10);
    /* textura apagada en la orden → 255 (§P4) */
    r.bp[0x28] &= ~(1u << 6);
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 255); IGUAL(s.rgba[3], 255);
    /* konst: K0 = (1, 2, 3, 4), kcsel 12 (K0.rgb), kasel 28 (K0.a); y kcsel 21 (K1.g) con K1 = (0, 77, 0, 0) */
    base(&r, &k, 14, 6);
    k.kra[0] = 1u | 4u << 12 | 1u << 23, k.kbg[0] = 3u | 2u << 12 | 1u << 23;
    r.bp[0xF6] |= 12u << 4 | 28u << 9;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 1); IGUAL(s.rgba[1], 2); IGUAL(s.rgba[2], 3); IGUAL(s.rgba[3], 4);
    k.kbg[1] = 77u << 12 | 1u << 23;
    r.bp[0xF6] = (r.bp[0xF6] & ~(31u << 4)) | 21u << 4;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 77); IGUAL(s.rgba[1], 77); IGUAL(s.rgba[2], 77);
    /* registro C0 = (−5, 300, 1023, −1024) como d: salida & 255 = 251, 44, 255, 0 */
    base(&r, &k, 2, 1);
    k.ra[1] = (uint32_t)(-5 & 0x7FF) | (uint32_t)(-1024 & 0x7FF) << 12, k.bg[1] = 1023u | 300u << 12;
    r.bp[0xC0] &= ~(1u << 19), r.bp[0xC1] &= ~(1u << 19);
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 251); IGUAL(s.rgba[1], 44); IGUAL(s.rgba[2], 255); IGUAL(s.rgba[3], 0);
    /* como a (8 bits): C0.r = −5 → 251 por a con c = 0: (251·256 + 128) >> 8 = 251 */
    r.bp[0xC0] = 2u << 12 | 15u << 8 | 15u << 4 | 15u;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 251);
    /* dos etapas: la 0 escribe C1 = TEXC; la 1 suma C1 + RASC (clamp) a PREV */
    base(&r, &k, 8, 4);
    r.bp[0x00] = 1u << 10;
    r.bp[0xC0] |= 2u << 22, r.bp[0xC1] |= 2u << 22;
    r.bp[0xC2] = 15u << 12 | 15u << 8 | 15u << 4 | 4u | 1u << 19;          /* d = C1 … */
    r.bp[0xC2] = 10u << 12 | 15u << 8 | 15u << 4 | 4u | 1u << 19;          /* a = RASC, c = ZERO → + RASC */
    r.bp[0xC3] = 5u << 13 | 7u << 10 | 7u << 7 | 2u << 4 | 1u << 19;       /* a = RASA, d = C1.a */
    r.bp[0x28] |= (0u | 0u << 3 | 1u << 6 | 0u << 7) << 12;
    e.ras[0][0] = 250, e.ras[0][1] = 5, e.ras[0][2] = 0, e.ras[0][3] = 100;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 255); IGUAL(s.rgba[1], 25); IGUAL(s.rgba[2], 30); IGUAL(s.rgba[3], 140);
    /* COMP color R8_GT: a = TEXC (r 10), b = RASC (r 250) → no; RGB8_GT por canal (20 > 5 en g) */
    base(&r, &k, 15, 7);
    r.bp[0xC0] = 8u << 12 | 10u << 8 | 12u << 4 | 15u | 3u << 16 | 0u << 18 | 0u << 20 | 1u << 19;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 0); IGUAL(s.rgba[1], 0); IGUAL(s.rgba[2], 0);
    r.bp[0xC0] = (r.bp[0xC0] & ~(1u << 18 | 3u << 20)) | 3u << 20; /* RGB8_GT */
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 0); IGUAL(s.rgba[1], 255); IGUAL(s.rgba[2], 255);
    /* alfa COMP R8_EQ con las entradas de COLOR: TEXC.r 10 vs RASC.r 250 → no; A8_GT TEXA 40 > RASA 100 → no; A8_EQ no */
    r.bp[0xC1] = 4u << 13 | 5u << 10 | 6u << 7 | 7u << 4 | 3u << 16 | 1u << 18 | 0u << 20 | 1u << 19; /* c = KONST (kasel 0 = 255) */
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[3], 0);
    e.ras[0][0] = 10;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[3], 255);
    /* alpha compare: alfa 40 GREATER 40 → falla; AND ALWAYS → descartado; OR → no */
    base(&r, &k, 8, 4);
    r.bp[0xF3] = 40u | 4u << 16 | 7u << 19 | 0u << 22;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.descartado, 1); IGUAL(s.rgba[3], 40);
    r.bp[0xF3] |= 1u << 22;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.descartado, 0);
    /* alfa de destino */
    r.bp[0x42] = 0x100u | 0x33u;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.alfa_efb, 0x33); IGUAL(s.rgba[3], 40);
    /* niebla LIN ortográfica: a = 1 (exp 0x7F), c = 0, z = 2^23 → ze = 0,5 → q = 128; (rgb·128 + color·128) >> 8 */
    base(&r, &k, 8, 4);
    e.tex[0][0] = 200, e.tex[0][1] = 100, e.tex[0][2] = 0;
    r.bp[0xEE] = 0x7Fu << 11;
    r.bp[0xF1] = 1u << 20 | 2u << 21;
    r.bp[0xF2] = 0x0064FFu;
    e.z = 0x800000;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], 100); IGUAL(s.rgba[1], 100); IGUAL(s.rgba[2], 127); IGUAL(s.rgba[3], 40);
    /* perspectiva EXP: a = 2^−24·… : bm − (z >> bs) = 2^24 con bm = 2^24 − 1 + 1… usamos a = 0,25 (exp 0x7D), bm = 0x800000, bs = 1, z = 0 →
     * ze = 0,25·2^24/2^23 = 0,5; g = 0,5; fz = 1 − 2^−4 = 0,9375; q = (int)(240 + 0,5) = 240 */
    r.bp[0xEE] = 0x7Du << 11, r.bp[0xEF] = 0x800000u, r.bp[0xF0] = 1u, r.bp[0xF1] = 4u << 21, e.z = 0;
    memset(&s, 0, sizeof s), gxtev_ref_pixel(&r, &k, &e, &s);
    IGUAL(s.rgba[0], (200 * 16 + 0 * 240) >> 8); IGUAL(s.rgba[1], (100 * 16 + 100 * 240) >> 8); IGUAL(s.rgba[2], (0 * 16 + 255 * 240) >> 8);

    /* ---- el vértice ---- */
    {
        GxTevVtxEnt v;
        GxTevVtxSal o;
        unsigned i;
        memset(&v, 0, sizeof v);
        for (i = 0; i < 3; i++) v.m_pos[4 * i + i] = 1.0f, v.m_nrm[3 * i + i] = 1.0f;
        v.nrm[2] = 1.0f, v.clr[0][3] = 51;
        base(&r, &k, 10, 5); /* d = RASC / RASA: COLOR0 y ALPHA0 se usan */
        r.xf_reg[0x0C] = 0xFF8000FFu;                /* material 0 */
        r.xf_reg[0x0E] = 0;                          /* COLOR0: material del registro, sin luz */
        r.xf_reg[0x10] = 1;                          /* ALPHA0: material del vértice */
        memset(&o, 0, sizeof o), gxtev_ref_vertice(&r, &k, &v, &o);
        IGUALF(o.clr[0][0], 1.0f); IGUALF(o.clr[0][1], 128.0f / 255.0f); IGUALF(o.clr[0][2], 0.0f); IGUALF(o.clr[0][3], 51.0f / 255.0f);
        IGUALF(o.clr[1][0], 0.0f); IGUALF(o.nrm[2], 1.0f);
        /* luz 0 blanca en (0, 0, 2), CLAMP, sin atenuación (bit 10): df = 1 → material entero */
        r.xf_mem[0x603] = 0xFFFFFFFFu;
        r.xf_mem[0x60C] = fw(2.0f);
        r.xf_reg[0x0E] = 1u << 1 | 1u << 2 | 2u << 7 | 1u << 10;
        memset(&o, 0, sizeof o), gxtev_ref_vertice(&r, &k, &v, &o);
        IGUALF(o.clr[0][0], 1.0f); IGUALF(o.clr[0][1], 128.0f / 255.0f);
        /* SPOT: a = (1, 0, 0), k = (1, 0, 0,25), d = 2 → da = 2 → la mitad */
        r.xf_mem[0x604] = fw(1.0f), r.xf_mem[0x607] = fw(1.0f), r.xf_mem[0x609] = fw(0.25f);
        r.xf_reg[0x0E] |= 1u << 9;
        memset(&o, 0, sizeof o), gxtev_ref_vertice(&r, &k, &v, &o);
        IGUALF(o.clr[0][0], 0.5f); IGUALF(o.clr[0][1], (128.0f / 255.0f) * 0.5f);
        /* la luz detrás (z = −2): CLAMP da 0 → solo el ambiente (0) */
        r.xf_mem[0x60C] = fw(-2.0f);
        memset(&o, 0, sizeof o), gxtev_ref_vertice(&r, &k, &v, &o);
        IGUALF(o.clr[0][0], 0.0f);
        /* texgen 0: TEX0 ST con matriz ·2 y post-matriz con +1 en s (fila 0) → (0,25, 0,5) → (0,5, 1, 1) → (1,5, 1, 1) */
        base(&r, &k, 8, 4);
        r.xf_reg[0x3F] = 1, r.xf_reg[0x40] = 5u << 7, r.xf_reg[0x50] = 0, r.xf_reg[0x12] = 1;
        v.tex[0][0] = 0.25f, v.tex[0][1] = 0.5f;
        memset(v.m_tex, 0, sizeof v.m_tex);
        v.m_tex[0][0] = 2.0f, v.m_tex[0][5] = 2.0f, v.m_tex[0][10] = 1.0f;
        r.xf_mem[0x500] = fw(1.0f), r.xf_mem[0x503] = fw(1.0f), r.xf_mem[0x505] = fw(1.0f), r.xf_mem[0x50A] = fw(1.0f);
        memset(&o, 0, sizeof o), gxtev_ref_vertice(&r, &k, &v, &o);
        IGUALF(o.tex[0][0], 1.5f); IGUALF(o.tex[0][1], 1.0f); IGUALF(o.tex[0][2], 1.0f);
        /* sin dual tex: sin post */
        r.xf_reg[0x12] = 0;
        memset(&o, 0, sizeof o), gxtev_ref_vertice(&r, &k, &v, &o);
        IGUALF(o.tex[0][0], 0.5f);
        /* SRTG de COLOR0 en el texgen 1 que lee la etapa: (r, g, 1) del canal (material del registro) */
        r.bp[0x28] = 1u << 3 | 1u << 6;
        r.xf_reg[0x3F] = 2, r.xf_reg[0x41] = 2u << 4 | 2u << 7, r.xf_reg[0x0C] = 0x33669900u, r.xf_reg[0x0E] = 0;
        memset(&o, 0, sizeof o), gxtev_ref_vertice(&r, &k, &v, &o);
        IGUALF(o.tex[1][0], 51.0f / 255.0f); IGUALF(o.tex[1][1], 102.0f / 255.0f); IGUALF(o.tex[1][2], 1.0f);
        IGUALF(o.tex[0][0], 0.0f); /* el texgen 0 no lo lee nadie */
        IGUALF(o.clr[0][0], 51.0f / 255.0f); /* COLOR0 lo usa el SRTG */
    }
    if (!g_mal) printf("test_gxtev_ref: bien\n");
    return g_mal;
}
