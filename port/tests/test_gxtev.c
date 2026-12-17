/* RKO (28/11/26 21:15) — T9.10a (A): test_gxtev, casos de gxtev con la respuesta calculada A MANO (en el comentario de cada caso) según la semántica
 * de port/src/gfx/gxtev.h (§P el píxel, §V el vértice, «La forma»): la fórmula del TEV con bias/escala/resta/clamp/s11, las comparaciones,
 * konst, swaps, textura apagada, alpha compare, niebla LIN ortográfica y EXP en perspectiva, alfa de destino, el banco de 0xE0-0xE7, la
 * normalización de la clave (lo que no se usa no la cambia; lo que se usa, sí) y el vértice (material, luz difusa con y sin ángulo, spot,
 * texgens 2×4 y 3×4, post-matriz con normalización, SRTG y emboss). Sin datos del juego. Con «--dff FICH», además describe cada dibujo de
 * una .dff (determinismo y volcado): 77 si no abre. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxdec.h"
#include "gxestado.h"
#include "gxtev.h"

static int g_fallos, g_casos;
#define CHECK(c, ...)                                                                                                                     \
    do {                                                                                                                                  \
        g_casos++;                                                                                                                        \
        if (!(c)) {                                                                                                                       \
            g_fallos++;                                                                                                                   \
            printf("FALLO %s:%d: ", __FILE__, __LINE__);                                                                                  \
            printf(__VA_ARGS__);                                                                                                          \
            printf("\n");                                                                                                                 \
        }                                                                                                                                 \
    } while (0)

static uint32_t fbits(float f) {
    uint32_t b;
    memcpy(&b, &f, 4);
    return b;
}

/* ---- armar registros como el SDK (port/src/os/gx/gx_tev.c y compañía) ---- */
static void etapas(GxRegFile* r, unsigned n) { r->bp[0x00] = (r->bp[0x00] & ~(0xFu << 10)) | ((n - 1u) << 10); }
static void color_in(GxRegFile* r, unsigned s, unsigned a, unsigned b, unsigned c, unsigned d, unsigned op, unsigned bias, unsigned esc,
                     unsigned clamp, unsigned dest) {
    r->bp[0xC0 + 2 * s] = d | c << 4 | b << 8 | a << 12 | bias << 16 | op << 18 | clamp << 19 | esc << 20 | dest << 22;
}
static void alfa_in(GxRegFile* r, unsigned s, unsigned a, unsigned b, unsigned c, unsigned d, unsigned op, unsigned bias, unsigned esc,
                    unsigned clamp, unsigned dest, unsigned swras, unsigned swtex) {
    r->bp[0xC1 + 2 * s] = swras | swtex << 2 | d << 4 | c << 7 | b << 10 | a << 13 | bias << 16 | op << 18 | clamp << 19 | esc << 20 | dest << 22;
}
static void orden(GxRegFile* r, unsigned s, unsigned map, unsigned coord, unsigned en, unsigned chan) {
    const uint32_t x = map | coord << 3 | en << 6 | chan << 7;
    uint32_t* t = &r->bp[0x28 + s / 2];
    if (s & 1) *t = (*t & 0xFFFu) | x << 12;
    else *t = (*t & ~0xFFFu) | x;
}
static void ksel(GxRegFile* r, unsigned s, unsigned kc, unsigned ka) {
    uint32_t* k = &r->bp[0xF6 + s / 2];
    if (s & 1) *k = (*k & ~(0x3FFu << 14)) | kc << 14 | ka << 19;
    else *k = (*k & ~(0x3FFu << 4)) | kc << 4 | ka << 9;
}
static void swap_tabla(GxRegFile* r, unsigned t, unsigned cr, unsigned cg, unsigned cb, unsigned ca) {
    r->bp[0xF6 + 2 * t] = (r->bp[0xF6 + 2 * t] & ~0xFu) | cr | cg << 2;
    r->bp[0xF7 + 2 * t] = (r->bp[0xF7 + 2 * t] & ~0xFu) | cb | ca << 2;
}
static void base(GxRegFile* r) {
    unsigned t;
    memset(r, 0, sizeof *r);
    for (t = 0; t < 4; t++) swap_tabla(r, t, 0, 1, 2, 3);
    r->bp[0xF3] = 7u << 16 | 7u << 19; /* ALWAYS, ALWAYS, AND */
    etapas(r, 1);
}
static void pix(const GxRegFile* r, const GxTevBanco* k, const GxTevPixEnt* e, GxTevPixSal* s) {
    GxTevDesc d;
    gxtev_describir(r, k, &d);
    memset(s, 0, sizeof *s);
    gxtev_pixel(&d, e, s);
}
#define RGBA(s, R, G, B, A) ((s).rgba[0] == (R) && (s).rgba[1] == (G) && (s).rgba[2] == (B) && (s).rgba[3] == (A))
static void ent(GxTevPixEnt* e, const uint8_t t[4], const uint8_t ras[4]) {
    unsigned i;
    memset(e, 0, sizeof *e);
    for (i = 0; i < GXTEV_NETAPAS; i++) memcpy(e->tex[i], t, 4);
    memcpy(e->ras[0], ras, 4);
    memcpy(e->ras[1], ras, 4);
}

static void pruebas_pixel(void) {
    GxRegFile r;
    GxTevBanco k;
    GxTevPixEnt e;
    GxTevPixSal s;
    static const uint8_t t1[4] = {255, 128, 0, 200}, r1[4] = {255, 128, 64, 100};
    memset(&k, 0, sizeof k);
    /* 1. modular TEXC·RASC (a = 0, b = TEXC, c = RASC, d = 0), alfa TEXA·RASA:
     *    r: c' = 256, L = 255·256 + 128 = 65408 >> 8 = 255;  g: c' = 129, 128·129 + 128 = 16640 >> 8 = 65;  b: 0 + 128 >> 8 = 0;
     *    a: c' = 100, 200·100 + 128 = 20128 >> 8 = 78 */
    base(&r);
    color_in(&r, 0, 15, 8, 10, 15, 0, 0, 0, 1, 0);
    alfa_in(&r, 0, 7, 4, 5, 7, 0, 0, 0, 1, 0, 0, 0);
    orden(&r, 0, 0, 0, 1, 0);
    ent(&e, t1, r1);
    pix(&r, &k, &e, &s);
    CHECK(RGBA(s, 255, 65, 0, 78) && !s.descartado && s.alfa_efb == 78, "modular %u %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2], s.rgba[3]);
    /* 5. alpha compare sobre a = 78: comp0 GREATER 100 (no), comp1 LESS 80 (sí): OR pasa, AND descarta, XOR pasa, XNOR descarta */
    {
        static const unsigned op[4] = {0, 1, 2, 3}, desc[4] = {1, 0, 0, 1};
        unsigned i;
        for (i = 0; i < 4; i++) {
            r.bp[0xF3] = 100u | 80u << 8 | 4u << 16 | 1u << 19 | op[i] << 22;
            pix(&r, &k, &e, &s);
            CHECK(s.descartado == desc[i], "alpha compare op %u: %u", i, s.descartado);
        }
        r.bp[0xF3] = 7u << 16 | 7u << 19;
    }
    /* 8. alfa de destino 0x33 */
    r.bp[0x42] = 0x133;
    pix(&r, &k, &e, &s);
    CHECK(s.alfa_efb == 0x33 && s.rgba[3] == 78, "alfa de destino %u", s.alfa_efb);
    r.bp[0x42] = 0;
    /* 6. niebla LIN ortográfica: a = 1.0 (BP 0xEE = 127 << 11), c = 0.25 (125 << 11), z = 2^23 → ze = 0.5, g = 0.25, q = 64; color blanco:
     *    r (255·192 + 255·64) >> 8 = 255; g (65·192 + 16320) = 28800 >> 8 = 112; b 16320 >> 8 = 63; el alfa no cambia */
    r.bp[0xEE] = 127u << 11;
    r.bp[0xF1] = 125u << 11 | 1u << 20 | 2u << 21;
    r.bp[0xF2] = 0xFFFFFF;
    e.z = 8388608u;
    pix(&r, &k, &e, &s);
    CHECK(RGBA(s, 255, 112, 63, 78), "niebla LIN orto %u %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2], s.rgba[3]);
    /* 7. niebla EXP en perspectiva saturada: a = 1, c = 0, bm = 1000, bs = 0, z = 0 → ze = 16777.216, g = 1, fz = 1 − 2^-8 = 0.99609375,
     *    q = (int)(255 + 0.5) = 255: r (255 + 255·255) >> 8 = 255; g (65 + 65025) >> 8 = 254; b 65025 >> 8 = 254 */
    r.bp[0xF1] = 4u << 21;
    r.bp[0xEF] = 1000;
    r.bp[0xF0] = 0;
    e.z = 0;
    pix(&r, &k, &e, &s);
    CHECK(RGBA(s, 255, 254, 254, 78), "niebla EXP persp %u %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2], s.rgba[3]);
    /* rango: centro = 400 − 342 = 58, x = 58 → d = 0 → kf = 256·32 = 8192: factor 1 (lo mismo) */
    r.bp[0xE8] = 400u | 1u << 10;
    r.bp[0xE9] = 300u | 400u << 12;
    e.x = 58;
    pix(&r, &k, &e, &s);
    CHECK(RGBA(s, 255, 254, 254, 78), "niebla rango centro %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2]);
    r.bp[0xE8] = 0;
    r.bp[0xF1] = 0;
    /* 2. resta con bias −128, escala 2, sin clamp: a = 0, b = ONE, c = HALF, d = C0 = (1000, −1000, 100, ·):
     *    c' = 129, L = 255·129 = 32895, ·2 = 65790, +127 = 65917 >> 8 = 257 → −257;
     *    r (1000 − 128)·2 − 257 = 1487 → 1023 → & 255 = 255; g (−1128)·2 − 257 = −2513 → −1024 → 0; b (−28)·2 − 257 = −313 → & 255 = 199;
     *    alfa todo ZERO → (0 + 128) >> 8 = 0 */
    base(&r);
    color_in(&r, 0, 15, 12, 13, 2, 1, 2, 1, 0, 0);
    alfa_in(&r, 0, 7, 7, 7, 7, 0, 0, 0, 1, 0, 0, 0);
    r.bp[0xE2] = (1000u & 0x7FF) | (0u << 12);
    r.bp[0xE3] = (100u & 0x7FF) | ((uint32_t)(-1000) & 0x7FFu) << 12;
    gxtev_banco_iniciar(&k, &r);
    pix(&r, &k, &e, &s);
    CHECK(RGBA(s, 255, 0, 199, 0), "resta/bias/escala %u %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2], s.rgba[3]);
    /* con clamp: r 1487 → 255, g → 0, b → 0 */
    color_in(&r, 0, 15, 12, 13, 2, 1, 2, 1, 1, 0);
    pix(&r, &k, &e, &s);
    CHECK(RGBA(s, 255, 0, 0, 0), "resta con clamp %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2]);
    /* a, b, c se envuelven a 8 bits: c = C0 (r 1000 → 232, g −1000 → 24, b 100), a = ZERO, b = ONE, d = ZERO:
     *    r c' = 233, 255·233 + 128 = 59543 >> 8 = 232; g c' = 24, 6120 + 128 = 6248 >> 8 = 24; b c' = 100, 25500 + 128 = 25628 >> 8 = 100 */
    color_in(&r, 0, 15, 12, 2, 15, 0, 0, 0, 1, 0);
    pix(&r, &k, &e, &s);
    CHECK(RGBA(s, 232, 24, 100, 0), "envoltura de c %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2]);
    /* 3. dividir por 2 con bias +128: d = RASC (101, 0, 255): (101 + 128) >> 1 = 114; 128 >> 1 = 64; 383 >> 1 = 191 */
    {
        static const uint8_t r3[4] = {101, 0, 255, 0};
        base(&r);
        color_in(&r, 0, 15, 15, 15, 10, 0, 1, 3, 1, 0);
        alfa_in(&r, 0, 7, 7, 7, 7, 0, 0, 0, 1, 0, 0, 0);
        orden(&r, 0, 0, 0, 0, 0);
        ent(&e, t1, r3);
        memset(&k, 0, sizeof k);
        pix(&r, &k, &e, &s);
        CHECK(RGBA(s, 114, 64, 191, 0), "dividir %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2]);
        /* resta y dividir: −(0) … d = RASC, bias −128, op resta: (101 − 128) = −27 >> 1 = −14 (hacia −∞) → & 255 = 242 (sin clamp) */
        color_in(&r, 0, 15, 15, 15, 10, 1, 2, 3, 0, 0);
        pix(&r, &k, &e, &s);
        CHECK(s.rgba[0] == 242 && s.rgba[1] == 192 && s.rgba[2] == 63, "dividir negativo %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2]);
    }
    /* 4. comparaciones: color RGB8_GT (bias 3, escala 3, op 0) a = TEXC (10, 200, 50), b = RASC (20, 100, 50), c = ONE, d = ZERO → (0, 255, 0);
     *    alfa GR16_GT (escala 1, op 0) con el color: 200·256 + 10 > 100·256 + 20 → d + c = 0 + KONST(kasel 0 = 255) = 255 */
    {
        static const uint8_t t4[4] = {10, 200, 50, 0}, r4[4] = {20, 100, 50, 0};
        base(&r);
        color_in(&r, 0, 8, 10, 12, 15, 0, 3, 3, 1, 0);
        alfa_in(&r, 0, 7, 7, 6, 7, 0, 3, 1, 1, 0, 0, 0);
        orden(&r, 0, 0, 0, 1, 0);
        ent(&e, t4, r4);
        pix(&r, &k, &e, &s);
        CHECK(RGBA(s, 0, 255, 0, 255), "comparación RGB8_GT/GR16_GT %u %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2], s.rgba[3]);
        /* R8_EQ (escala 0, op 1): 10 = 20 no → d = 0 en las tres; alfa GR16_EQ: no → 0; BGR24_GT (2, 0): 50·65536 + … iguales en b, 200 > 100 → sí */
        color_in(&r, 0, 8, 10, 12, 15, 1, 3, 0, 1, 0);
        alfa_in(&r, 0, 7, 7, 6, 7, 1, 3, 1, 1, 0, 0, 0);
        pix(&r, &k, &e, &s);
        CHECK(RGBA(s, 0, 0, 0, 0), "comparación R8_EQ/GR16_EQ %u %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2], s.rgba[3]);
        color_in(&r, 0, 8, 10, 12, 15, 0, 3, 2, 1, 0);
        alfa_in(&r, 0, 7, 7, 6, 7, 1, 3, 3, 1, 0, 0, 0); /* A8_EQ: ZERO = ZERO → d + c = 255 */
        pix(&r, &k, &e, &s);
        CHECK(RGBA(s, 255, 255, 255, 255), "comparación BGR24_GT/A8_EQ %u %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2], s.rgba[3]);
    }
    /* 9. swap: tabla 1 = (a, b, g, r) para la textura; TEXC de (1, 2, 3, 4) = (4, 3, 2), TEXA = 1 (pasar d) */
    {
        static const uint8_t t9[4] = {1, 2, 3, 4};
        base(&r);
        swap_tabla(&r, 1, 3, 2, 1, 0);
        color_in(&r, 0, 15, 15, 15, 8, 0, 0, 0, 1, 0);
        alfa_in(&r, 0, 7, 7, 7, 4, 0, 0, 0, 1, 0, 0, 1);
        orden(&r, 0, 2, 1, 1, 0);
        ent(&e, t9, r1);
        pix(&r, &k, &e, &s);
        CHECK(RGBA(s, 4, 3, 2, 1), "swap %u %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2], s.rgba[3]);
        /* 11. la misma con la textura apagada en el orden: TEXC = TEXA = 255 */
        orden(&r, 0, 2, 1, 0, 0);
        pix(&r, &k, &e, &s);
        CHECK(RGBA(s, 255, 255, 255, 255), "textura apagada %u %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2], s.rgba[3]);
        /* canal 7 (cero) y 5 (bump): RASC = 0 */
        color_in(&r, 0, 15, 15, 15, 10, 0, 0, 0, 1, 0);
        orden(&r, 0, 0, 0, 0, 7);
        pix(&r, &k, &e, &s);
        CHECK(s.rgba[0] == 0 && s.rgba[1] == 0 && s.rgba[2] == 0, "canal cero");
        orden(&r, 0, 0, 0, 0, 1); /* COLOR1A1 = r1 */
        pix(&r, &k, &e, &s);
        CHECK(s.rgba[0] == 255 && s.rgba[1] == 128 && s.rgba[2] == 64, "canal 1 %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2]);
    }
    /* 10. konst y el banco: K1 = (10, 20, 30, 40) (bit 23); después C1 (bit 23 = 0) en la misma dirección no la toca.
     *     color d = KONST kcsel 13 (K1) → (10, 20, 30); alfa d = KONST kasel 29 (K1_A) → 40; kcsel 4 → 128, kasel 7 → 32; kcsel 21 (K1_G) → 20 */
    {
        base(&r);
        color_in(&r, 0, 15, 15, 15, 14, 0, 0, 0, 1, 0);
        alfa_in(&r, 0, 7, 7, 7, 6, 0, 0, 0, 1, 0, 0, 0);
        ksel(&r, 0, 13, 29);
        memset(&k, 0, sizeof k);
        gxtev_banco_bp(&k, 0xE2, 0x800000u | 10u | 40u << 12);
        gxtev_banco_bp(&k, 0xE3, 0x800000u | 30u | 20u << 12);
        gxtev_banco_bp(&k, 0xE2, 5u);
        gxtev_banco_bp(&k, 0xE3, 6u);
        pix(&r, &k, &e, &s);
        CHECK(RGBA(s, 10, 20, 30, 40), "konst %u %u %u %u", s.rgba[0], s.rgba[1], s.rgba[2], s.rgba[3]);
        CHECK(k.ra[1] == 5u && k.bg[1] == 6u && k.kra[1] == (0x800000u | 10u | 40u << 12), "banco");
        ksel(&r, 0, 4, 7);
        pix(&r, &k, &e, &s);
        CHECK(RGBA(s, 128, 128, 128, 32), "fracciones %u %u", s.rgba[0], s.rgba[3]);
        ksel(&r, 0, 21, 9);
        pix(&r, &k, &e, &s);
        CHECK(RGBA(s, 20, 20, 20, 0), "K1_G y kasel reservado %u %u", s.rgba[0], s.rgba[3]);
    }
    /* dos etapas: la salida es el destino de la ÚLTIMA (etapa 1 escribe C0 y la salida es C0; PREV queda con lo de la 0) */
    {
        base(&r);
        etapas(&r, 2);
        color_in(&r, 0, 15, 15, 15, 12, 0, 0, 0, 1, 0);           /* PREV = 255 */
        alfa_in(&r, 0, 7, 7, 7, 7, 0, 0, 0, 1, 0, 0, 0);
        color_in(&r, 1, 15, 15, 15, 13, 0, 0, 0, 1, 1);           /* C0 = 128 */
        alfa_in(&r, 1, 7, 7, 7, 0, 0, 1, 0, 1, 1, 0, 0);          /* C0.a = PREV.a(0) + 128 = 128 */
        memset(&k, 0, sizeof k);
        pix(&r, &k, &e, &s);
        CHECK(RGBA(s, 128, 128, 128, 128), "salida = destino de la última %u %u", s.rgba[0], s.rgba[3]);
    }
}

static void pruebas_clave(void) {
    GxRegFile r, q;
    GxTevBanco k;
    GxTevDesc a, b;
    memset(&k, 0, sizeof k);
    base(&r);
    color_in(&r, 0, 15, 8, 10, 15, 0, 0, 0, 1, 0);
    alfa_in(&r, 0, 7, 4, 5, 7, 0, 0, 0, 1, 0, 0, 0);
    orden(&r, 0, 0, 0, 1, 0);
    r.xf_reg[0x40] = 5u << 7; /* TEX0, 2×4 */
    r.xf_reg[0x09] = 1, r.xf_reg[0x3F] = 1; /* un canal y un texgen: sin la marca de rareza */
    gxtev_describir(&r, &k, &a);
#define IGUAL_SI(mod, txt)                                                                                                                \
    do {                                                                                                                                  \
        q = r;                                                                                                                            \
        mod;                                                                                                                              \
        gxtev_describir(&q, &k, &b);                                                                                                      \
        CHECK(gxtev_forma_igual(&a, &b) && gxtev_clave(&a) == gxtev_clave(&b), "la clave cambia con %s", txt);                             \
    } while (0)
#define DISTINTA_SI(mod, txt)                                                                                                             \
    do {                                                                                                                                  \
        q = r;                                                                                                                            \
        mod;                                                                                                                              \
        gxtev_describir(&q, &k, &b);                                                                                                      \
        CHECK(!gxtev_forma_igual(&a, &b) && gxtev_clave(&a) != gxtev_clave(&b), "la clave NO cambia con %s", txt);                         \
    } while (0)
    IGUAL_SI(color_in(&q, 3, 1, 2, 3, 4, 1, 1, 1, 1, 1), "una etapa fuera de n");
    IGUAL_SI(ksel(&q, 0, 13, 29), "ksel sin KONST");
    IGUAL_SI(swap_tabla(&q, 2, 3, 3, 3, 3), "una tabla de swap que no se usa");
    IGUAL_SI(q.xf_reg[0x41] = 0x12345u, "un texgen sin usar");
    IGUAL_SI(q.bp[0xF2] = 0x123456u, "el color de la niebla (valor)");
    IGUAL_SI(q.bp[0xF3] = 7u << 16 | 7u << 19 | 99u, "una referencia del alpha compare (valor)");
    IGUAL_SI(q.xf_reg[0x0C] = 0x11223344u, "el color de material (valor)");
    IGUAL_SI(q.xf_reg[0x40] = 5u << 7 | 1u << 2, "la forma de entrada con TEX0 (c = 1 igual)");
    IGUAL_SI(q.bp[0x10] = 3u, "IND_CMD solo con la etapa ind. (marca, sin efecto)");
    DISTINTA_SI(color_in(&q, 0, 15, 8, 10, 14, 0, 0, 0, 1, 0), "una entrada de color");
    DISTINTA_SI(swap_tabla(&q, 0, 1, 1, 2, 3), "una componente de swap que se mira");
    DISTINTA_SI(orden(&q, 0, 3, 0, 1, 0), "el mapa de la etapa");
    DISTINTA_SI(q.xf_reg[0x40] = 5u << 7 | 2u, "la proyección del texgen usado");
    DISTINTA_SI(q.bp[0xF1] = 4u << 21, "el tipo de niebla");
    DISTINTA_SI(q.xf_reg[0x0E] = 1u, "el material del canal COLOR0 (del vértice)");
    DISTINTA_SI(etapas(&q, 2), "el número de etapas");
    /* la forma de entrada con una fila sin definir (entrada (0, 0, 0): v.z = forma ? 0 : 1) sí cuenta (lo vio B, AVISOS 21:18) */
    {
        static GxTevDesc a2;
        q = r;
        q.xf_reg[0x40] = 13u << 7;
        gxtev_describir(&q, &k, &a2);
        q.xf_reg[0x40] = 13u << 7 | 1u << 2;
        gxtev_describir(&q, &k, &b);
        CHECK(!gxtev_forma_igual(&a2, &b) && (b.marcas & GXTEV_M_RARO), "forma de entrada con fila sin definir");
    }
    /* los valores sí cambian con lo que es valor */
    q = r;
    q.xf_reg[0x0C] = 0x11223344u;
    gxtev_describir(&q, &k, &b);
    CHECK(memcmp(&a.val, &b.val, sizeof a.val) != 0 && b.val.mat[0][0] == 0x11, "el material va en val");
    /* marcas */
    q = r;
    q.bp[0x10] = 1u << 9;
    q.bp[0xF5] = 1u << 2;
    gxtev_describir(&q, &k, &b);
    CHECK((b.marcas & (GXTEV_M_IND | GXTEV_M_ZTEX)) == (GXTEV_M_IND | GXTEV_M_ZTEX) && b.ind_etapas == 1u, "marcas ind/ztex %x", b.marcas);
    CHECK(a.marcas == 0, "sin marcas %x", a.marcas);
    {
        char txt[4096];
        const int n = gxtev_texto(&a, txt, sizeof txt), m = gxtev_texto(&a, NULL, 0);
        CHECK(n > 0 && n == m && strstr(txt, "E0 c=15,8,10,15") != NULL, "volcado (%d/%d)", n, m);
    }
}

static void ident(float* m, unsigned filas) {
    unsigned i;
    memset(m, 0, sizeof(float) * 4 * filas);
    for (i = 0; i < filas; i++) m[4 * i + i] = 1.0f;
}

static void pruebas_vertice(void) {
    GxRegFile r;
    GxTevBanco k;
    GxTevDesc d;
    GxTevVtxEnt e;
    GxTevVtxSal s;
    unsigned i;
    memset(&k, 0, sizeof k);
    memset(&e, 0, sizeof e);
    ident(e.m_pos, 3);
    memset(e.m_nrm, 0, sizeof e.m_nrm);
    e.m_nrm[0] = e.m_nrm[4] = e.m_nrm[8] = 1.0f;
    for (i = 0; i < 8; i++) ident(e.m_tex[i], 3);
    e.nrm[2] = 1.0f;
    e.clr[0][3] = 51;
    base(&r);
    color_in(&r, 0, 15, 15, 15, 10, 0, 0, 0, 1, 0);
    alfa_in(&r, 0, 7, 7, 7, 5, 0, 0, 0, 1, 0, 0, 0);
    orden(&r, 0, 0, 0, 0, 0);
    /* material del registro (0x80, 0x40, 0x20) y alfa del vértice (51/255) */
    r.xf_reg[0x0C] = 0x80402000u;
    r.xf_reg[0x0E] = 0;
    r.xf_reg[0x10] = 1;
    gxtev_describir(&r, &k, &d);
    memset(&s, 0, sizeof s);
    gxtev_vertice(&d, &e, &s);
    CHECK(s.clr[0][0] == 128.0f / 255.0f && s.clr[0][1] == 64.0f / 255.0f && s.clr[0][2] == 32.0f / 255.0f && s.clr[0][3] == 51.0f / 255.0f,
          "material %g %g", (double)s.clr[0][0], (double)s.clr[0][3]);
    /* luz difusa CLAMP sin atenuación (bit 9 = 0, bit 10 = 1), luz 0 en (0, 0, 10) blanca, ambiente 0, material 255:
     *    N = (0, 0, 1), L = (0, 0, 1) → 1·1 = 1.0 exacto; con N = (0, 0, −1) → 0; con la luz en (10, 0, 10): L.z = 10/sqrtf(200) */
    r.xf_reg[0x0C] = 0xFFFFFFFFu;
    r.xf_reg[0x0A] = 0;
    r.xf_reg[0x0E] = 1u << 1 | 1u << 2 | 2u << 7 | 1u << 10;
    r.xf_mem[0x600 + 3] = 0xFFFFFFFFu;
    r.xf_mem[0x600 + 12] = fbits(10.0f);
    gxtev_describir(&r, &k, &d);
    memset(&s, 0, sizeof s);
    gxtev_vertice(&d, &e, &s);
    CHECK(s.clr[0][0] == 1.0f && s.clr[0][2] == 1.0f, "luz de frente %g", (double)s.clr[0][0]);
    e.nrm[2] = -1.0f;
    gxtev_vertice(&d, &e, &s);
    CHECK(s.clr[0][0] == 0.0f, "luz de espaldas %g", (double)s.clr[0][0]);
    e.nrm[2] = 1.0f;
    r.xf_mem[0x600 + 10] = fbits(10.0f);
    gxtev_describir(&r, &k, &d);
    gxtev_vertice(&d, &e, &s);
    {
        const float esp = 10.0f / sqrtf(200.0f);
        CHECK(fbits(s.clr[0][1]) == fbits(esp), "luz a 45° %.9g / %.9g", (double)s.clr[0][1], (double)esp);
    }
    /* spot (bits 9 y 10) con a = (1, 0, 0) y k = (2, 0, 0): at = 1/2 → 0.5·L.z */
    r.xf_reg[0x0E] = 1u << 1 | 1u << 2 | 2u << 7 | 1u << 9 | 1u << 10;
    r.xf_mem[0x600 + 4] = fbits(1.0f);
    r.xf_mem[0x600 + 7] = fbits(2.0f);
    gxtev_describir(&r, &k, &d);
    gxtev_vertice(&d, &e, &s);
    {
        const float esp = (0.5f * (10.0f / sqrtf(200.0f)));
        CHECK(fbits(s.clr[0][1]) == fbits(esp), "spot %.9g / %.9g", (double)s.clr[0][1], (double)esp);
    }
    /* texgens: 0 = TEX0 2×4 con filas (2, 0, 0, 0.5), (0, 3, 0, 0) → (2s + 0.5, 3t, 1); 1 = POS 3×4 ABC1 identidad → (x, y, z);
     *   2 = SRTG de COLOR0 → (r, g, 1); 3 = emboss del 0 con la luz 0 en (10, 0, 10), T = (1, 0, 0), B = (0, 1, 0): (s0 + L.x, t0 + 0, 1) */
    base(&r);
    etapas(&r, 4);
    for (i = 0; i < 4; i++) {
        color_in(&r, i, 15, 15, 15, 8, 0, 0, 0, 1, 0);
        alfa_in(&r, i, 7, 7, 7, 7, 0, 0, 0, 1, 0, 0, 0);
        orden(&r, i, i, i, 1, 0);
    }
    r.xf_reg[0x3F] = 4;
    r.xf_reg[0x40] = 5u << 7;
    r.xf_reg[0x41] = 1u << 1 | 1u << 2 | 0u << 7;
    r.xf_reg[0x42] = 2u << 4 | 2u << 7;
    r.xf_reg[0x43] = 1u << 4 | 0u << 12 | 0u << 15;
    r.xf_reg[0x0C] = 0x40800000u; /* material COLOR0 = (64, 128, 0) */
    r.xf_mem[0x600 + 10] = fbits(10.0f);
    r.xf_mem[0x600 + 12] = fbits(10.0f);
    e.tex[0][0] = 0.25f, e.tex[0][1] = 0.5f;
    e.pos[0] = 1.0f, e.pos[1] = 2.0f, e.pos[2] = 3.0f;
    e.tan[0] = 1.0f, e.bin[1] = 1.0f;
    memset(e.m_tex[0], 0, sizeof e.m_tex[0]);
    e.m_tex[0][0] = 2.0f, e.m_tex[0][3] = 0.5f, e.m_tex[0][5] = 3.0f;
    gxtev_describir(&r, &k, &d);
    memset(&s, 0, sizeof s);
    gxtev_vertice(&d, &e, &s);
    CHECK(s.tex[0][0] == 1.0f && s.tex[0][1] == 1.5f && s.tex[0][2] == 1.0f, "texgen 2×4 %g %g %g", (double)s.tex[0][0], (double)s.tex[0][1],
          (double)s.tex[0][2]);
    CHECK(s.tex[1][0] == 1.0f && s.tex[1][1] == 2.0f && s.tex[1][2] == 3.0f, "texgen 3×4 POS %g %g %g", (double)s.tex[1][0], (double)s.tex[1][1],
          (double)s.tex[1][2]);
    CHECK(s.tex[2][0] == 64.0f / 255.0f && s.tex[2][1] == 128.0f / 255.0f && s.tex[2][2] == 1.0f, "SRTG %g %g", (double)s.tex[2][0], (double)s.tex[2][1]);
    {
        /* L = (10 − 1, 0 − 2, 10 − 3)/|·| (P = pos con m_pos identidad) */
        float L[3] = {9.0f, -2.0f, 7.0f};
        const float d2 = (L[0] * L[0] + L[1] * L[1]) + L[2] * L[2], dd = sqrtf(d2);
        L[0] = L[0] / dd, L[1] = L[1] / dd;
        CHECK(fbits(s.tex[3][0]) == fbits(1.0f + L[0]) && fbits(s.tex[3][1]) == fbits(1.5f + L[1]) && s.tex[3][2] == 1.0f, "emboss %.9g %.9g",
              (double)s.tex[3][0], (double)s.tex[3][1]);
    }
    CHECK(s.tex[4][0] == 0.0f && s.tex[5][2] == 0.0f, "texgens sin usar a 0");
    /* post-matriz con normalización (XF 0x1012): texgen 1 (1, 2, 3) normalizado y la post-matriz de la fila 61 = 2·identidad:
     *   (2·1/√14, 2·2/√14, 2·3/√14) */
    r.xf_reg[0x12] = 1;
    r.xf_reg[0x51] = 61u | 1u << 8;
    for (i = 0; i < 12; i++) r.xf_mem[0x500 + 4 * 61 + i] = fbits((i % 5) == 0 ? 2.0f : 0.0f);
    gxtev_describir(&r, &k, &d);
    gxtev_vertice(&d, &e, &s);
    {
        const float l = sqrtf((1.0f * 1.0f + 2.0f * 2.0f) + 3.0f * 3.0f);
        const float x = 1.0f / l, y = 2.0f / l, z = 3.0f / l;
        CHECK(fbits(s.tex[1][0]) == fbits(((2.0f * x + 0.0f * y) + 0.0f * z) + 0.0f) && fbits(s.tex[1][2]) == fbits(((0.0f * x + 0.0f * y) + 2.0f * z) + 0.0f),
              "post normalizada %.9g %.9g", (double)s.tex[1][0], (double)s.tex[1][2]);
    }
    /* el emboss no lleva post-matriz aunque XF 0x1012 esté (su origen 0 sí: post de la fila 0 = 0 → (0, 0, 0) + L) */
    gxtev_describir(&r, &k, &d);
    CHECK(d.forma.tg[3].post == 0 && d.forma.tg[0].post == 1, "post y emboss");
    CHECK(d.val.luz[0].pos[0] == 10.0f, "la luz del emboss va en val");
}

/* --dff: cada dibujo de los primeros 30 frames, descrito dos veces (determinismo) y volcado; el banco, orden a orden */
typedef struct VisDff {
    GxTevBanco k;
    unsigned long dibujos, malos, ztex, ind;
} VisDff;
static int vis_dff(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* c, const GxEstOrden* o) {
    VisDff* v = (VisDff*)ud;
    static GxTevDesc a, b;
    char txt[8192];
    (void)es, (void)o;
    if (c->tipo == GXDEC_BP) gxtev_banco_bp(&v->k, c->reg, c->valor);
    if (c->tipo != GXDEC_DIBUJO) return 0;
    gxtev_describir(r, &v->k, &a);
    gxtev_describir(r, &v->k, &b);
    v->dibujos++;
    if (memcmp(&a, &b, sizeof a) != 0 || gxtev_clave(&a) != gxtev_clave(&b) || gxtev_texto(&a, txt, sizeof txt) <= 0) v->malos++;
    if (a.marcas & GXTEV_M_ZTEX) v->ztex++;
    if (a.marcas & GXTEV_M_IND) v->ind++;
    return 0;
}
static int con_dff(const char* fich) {
    static Dff df;
    static GxEstado es;
    static VisDff v;
    DffRepro rp;
    uint32_t f, nfr, ne, n;
    uint8_t* est;
    const uint8_t* fifo;
    GxRegFile ref;
    if (dff_abrir(&df, fich) != DFF_OK) return 77;
    dff_repro_iniciar(&rp, &df, 1);
    dff_estado_regfile(&df, &ref);
    ne = dff_estado_fifo(&df, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(ne + 1u);
    n = dff_estado_fifo(&df, DFF_ESTADO_TLUT, est, ne);
    gxestado_iniciar(&es);
    gxestado_restaurar_registro(&es, &ref);
    memset(&v, 0, sizeof v);
    gxtev_banco_iniciar(&v.k, &ref);
    dff_repro_frame(&rp, 0);
    gxestado_frame(&es, est, n, &rp.mem, vis_dff, &v);
    nfr = df.n_frames < 30 ? df.n_frames : 30;
    for (f = 0; f < nfr; f++) {
        uint32_t len;
        dff_repro_frame_entero(&rp, f, &fifo, &len);
        gxestado_frame(&es, fifo, len, &rp.mem, vis_dff, &v);
    }
    CHECK(v.dibujos > 0 && v.malos == 0, "--dff: %lu dibujos, %lu mal", v.dibujos, v.malos);
    printf("--dff %s: %lu dibujos en %u frames, ztex %lu, ind %lu\n", fich, v.dibujos, (unsigned)nfr, v.ztex, v.ind);
    free(est);
    gxestado_cerrar(&es);
    dff_repro_cerrar(&rp);
    dff_cerrar(&df);
    return 0;
}

int main(int argc, char** argv) {
    pruebas_pixel();
    pruebas_clave();
    pruebas_vertice();
    if (argc > 2 && strcmp(argv[1], "--dff") == 0) {
        const int rc = con_dff(argv[2]);
        if (rc == 77) {
            printf("test_gxtev: %d casos, %d fallos; sin la .dff %s (77)\n", g_casos, g_fallos, argv[2]);
            return g_fallos ? 1 : 77;
        }
    }
    printf("test_gxtev: %d casos, %d fallos\n", g_casos, g_fallos);
    return g_fallos ? 1 : 0;
}
