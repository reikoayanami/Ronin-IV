/* RKO (27/11/26 22:54) — T9.9a (B): prueba del ORÁCULO de triángulos (gxpaq_oraculo.{h,c}) con casos cuya respuesta se sabe a mano: un oráculo que acepta
 * lo que sea no vale. Las respuestas esperadas se escriben con literales (floats y bytes calculados a mano en los comentarios), no con las
 * funciones del oráculo. Casos: strip impar (giro del triángulo 1), fan, quads (diagonal 0-2) incompletos (6 vértices → 1 quad), RGB565, RGBA6,
 * RGBA4, frac en s16/u8, POS XY, NBT3 con tres índices de 8 bits, índices de 16 bits, triángulos incompletos (dibujo vacío que cuenta),
 * PNMTXIDX en el vértice frente a CP 0x30, TEXnMTXIDX por defecto y numTexGens, líneas (LINESTRIP) y puntos, y una DL en línea.
 * Solo gxdec.c + el oráculo (sin gxpaq): ctest «gxpaq_oraculo». */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gxpaq_oraculo.h"
#include "gxtrad_prueba.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static uint32_t bits(float f) {
    uint32_t w;
    memcpy(&w, &f, 4);
    return w;
}

static uint8_t ram[PR_RAM_TAM];
static PrFifo fifo;

/* VCD_LO: PNMTXIDX bit 0, TEXnMTXIDX bit 1+n, POS 9-10, NRM 11-12, CLR0 13-14, CLR1 15-16; VCD_HI: TEXn 2n */
#define VCD_POS(t) ((uint32_t)(t) << 9)
#define VCD_NRM(t) ((uint32_t)(t) << 11)
#define VCD_C0(t) ((uint32_t)(t) << 13)
#define VCD_C1(t) ((uint32_t)(t) << 15)
/* VAT_A: POS cnt 0 fmt 1-3 frac 4-8; NRM cnt 9 fmt 10-12; C0 cnt 13 fmt 14-16; C1 cnt 17 fmt 18-20; T0 cnt 21 fmt 22-24 frac 25-29;
 * ByteDequant 30; NBT3 31 */
#define VA_POS(cnt, fmt, frac) ((uint32_t)(cnt) | (uint32_t)(fmt) << 1 | (uint32_t)(frac) << 4)
#define VA_NRM(cnt, fmt) ((uint32_t)(cnt) << 9 | (uint32_t)(fmt) << 10)
#define VA_C0(cnt, fmt) ((uint32_t)(cnt) << 13 | (uint32_t)(fmt) << 14)
#define VA_C1(cnt, fmt) ((uint32_t)(cnt) << 17 | (uint32_t)(fmt) << 18)
#define VA_T0(cnt, fmt, frac) ((uint32_t)(cnt) << 21 | (uint32_t)(fmt) << 22 | (uint32_t)(frac) << 25)
#define BDQ (1u << 30)

static const GxCanVtx* V(const GxOraculo* o, uint32_t p, unsigned k) { return &o->vtx[o->prim[p].v[k]]; }

int main(void) {
    static GxOraculo o;
    GxMemView mem;
    uint32_t i, w[12];
    uint64_t h3, h0, ht;
    uint32_t dl_ini;

    (void)pr_fifo_azar, (void)pr_fifo_completa, (void)pr_ram_llenar, (void)pr_bytes, (void)pr64; /* de gxtrad_prueba.h, sin usar aquí */
    memset(ram, 0, sizeof ram);
    mem.base = ram, mem.size = PR_RAM_TAM;

    /* ---- matrices: posición 0 (filas 0-2) = 1..12, posición 3 (palabras 12-23) = 101..112, textura 30 (120-131) = 201..212 ---- */
    for (i = 0; i < 12; i++) w[i] = 1 + i;
    pr_xf(&fifo, 0, 12, w);
    for (i = 0; i < 12; i++) w[i] = 101 + i;
    pr_xf(&fifo, 12, 12, w);
    for (i = 0; i < 12; i++) w[i] = 201 + i;
    pr_xf(&fifo, 120, 12, w);
    for (i = 0; i < 9; i++) w[i] = 301 + i; /* normal 3: 0x400 + 9 */
    pr_xf(&fifo, 0x409, 9, w);
    w[0] = 1; /* numTexGens = 1 */
    pr_xf(&fifo, 0x103F, 1, w);
    pr_cp(&fifo, 0x30, 0u | 30u << 6); /* PN 0, TEX0 30 */

    /* caso 1: TRISTRIP de 5, POS s16 XYZ frac 4 directo, CLR0 RGB565 directo, sin PNMTXIDX (CP 0x30 → matriz 0) */
    pr_cp(&fifo, 0x50, VCD_POS(1) | VCD_C0(1));
    pr_cp(&fifo, 0x60, 0);
    pr_cp(&fifo, 0x70, VA_POS(1, 3, 4) | VA_C0(0, 0) | BDQ);
    pr_dib(&fifo, 0x98, 0, 5);
    {
        static const uint16_t c565[5] = {0xF81F, 0x07E0, 0x8410, 0x0000, 0xFFFF};
        for (i = 0; i < 5; i++) pr16(&fifo, i * 16 + 8), pr16(&fifo, (uint32_t)(-(int32_t)(i * 16)) & 0xFFFF), pr16(&fifo, 1), pr16(&fifo, c565[i]);
    }
    /* caso 2: TRIANGLES con 2 vértices: dibujo 1, vacío */
    pr_dib(&fifo, 0x90, 0, 2);
    for (i = 0; i < 2; i++) pr16(&fifo, 0), pr16(&fifo, 0), pr16(&fifo, 0), pr16(&fifo, 0);
    /* caso 3: TRIFAN de 4 en VAT 1, PNMTXIDX directo (= 3), POS f32 XY, CLR0 RGBA6 directo */
    pr_cp(&fifo, 0x50, 1u | VCD_POS(1) | VCD_C0(1));
    pr_cp(&fifo, 0x71, VA_POS(0, 4, 0) | VA_C0(1, 4) | BDQ);
    pr_dib(&fifo, 0xA0, 1, 4);
    {
        static const uint32_t c6[4] = {0xFC0FC0, 0x0420E0, 0x000000, 0xFFFFFF};
        for (i = 0; i < 4; i++) {
            pr8(&fifo, 3);
            pr32(&fifo, bits((float)i + 0.25f)), pr32(&fifo, bits(-2.0f * (float)i));
            pr8(&fifo, c6[i] >> 16), pr8(&fifo, c6[i] >> 8), pr8(&fifo, c6[i]);
        }
    }
    /* caso 4: QUADS de 6 (4 efectivos) en VAT 2: POS indexada 16 bits (array 0 en 0x1000, paso 6, s16 XYZ frac 0), CLR1 RGBA4 directo,
     * TEX0 indexada 8 bits (array 4 en 0x2000, paso 2, u8 ST frac 1) */
    pr_cp(&fifo, 0x50, VCD_POS(3) | VCD_C1(1));
    pr_cp(&fifo, 0x60, 2u);
    pr_cp(&fifo, 0xA0, 0x80001000u); /* virtual: el hardware usa la física */
    pr_cp(&fifo, 0xB0, 0x106u);      /* paso de 8 bits: 0x106 & 0xFF = 6 */
    pr_cp(&fifo, 0xA4, 0x2000u);
    pr_cp(&fifo, 0xB4, 2u);
    pr_cp(&fifo, 0x72, VA_POS(1, 3, 0) | VA_C1(1, 3) | VA_T0(1, 0, 1) | BDQ);
    for (i = 0; i < 300; i++) { /* elemento i de POS: (i, -i, 2i); de TEX0: (i, 255 - i) */
        ram[0x1000 + 6 * i] = (uint8_t)(i >> 8), ram[0x1000 + 6 * i + 1] = (uint8_t)i;
        ram[0x1000 + 6 * i + 2] = (uint8_t)((-(int32_t)i) >> 8), ram[0x1000 + 6 * i + 3] = (uint8_t)(-(int32_t)i);
        ram[0x1000 + 6 * i + 4] = (uint8_t)((2 * i) >> 8), ram[0x1000 + 6 * i + 5] = (uint8_t)(2 * i);
        if (i < 256) ram[0x2000 + 2 * i] = (uint8_t)i, ram[0x2000 + 2 * i + 1] = (uint8_t)(255 - i);
    }
    pr_dib(&fifo, 0x80, 2, 6);
    {
        static const uint16_t ip[6] = {258, 1, 299, 7, 0, 0};
        static const uint16_t c4[6] = {0x1234, 0xF0F0, 0x0F0F, 0xABCD, 0, 0};
        for (i = 0; i < 6; i++) pr16(&fifo, ip[i]), pr16(&fifo, c4[i]), pr8(&fifo, 10 + i);
    }
    /* caso 5: NBT3 indexada de 8 bits (VAT 3): array 1 en 0x3000, paso 9 (NBT s8 = 9 bytes), elemento e = bytes 9e..9e+8 = 9e + k;
     * POS directo u8 XY frac 2; un POINTS con 1 vértice: índices (1, 2, 0) */
    pr_cp(&fifo, 0x50, VCD_POS(1) | VCD_NRM(2));
    pr_cp(&fifo, 0x60, 0);
    pr_cp(&fifo, 0xA1, 0x3000u);
    pr_cp(&fifo, 0xB1, 9u);
    for (i = 0; i < 27; i++) ram[0x3000 + i] = (uint8_t)(i * 4u); /* s8: 0,4,8,..,104 */
    pr_cp(&fifo, 0x73, VA_POS(0, 0, 2) | VA_NRM(1, 1) | BDQ | (1u << 31));
    pr_cp(&fifo, 0x30, 3u | 30u << 6); /* PN 3 por defecto: normal en 0x400 + 9 */
    pr_dib(&fifo, 0xB8, 3, 1);
    pr8(&fifo, 7), pr8(&fifo, 255), pr8(&fifo, 1), pr8(&fifo, 2), pr8(&fifo, 0);
    /* caso 6: LINESTRIP de 3 (VAT 1 sigue: PNMTXIDX + POS f32 XY + CLR0 RGBA6) dentro de una DL en 0x4000 */
    pr_cp(&fifo, 0x50, 1u | VCD_POS(1) | VCD_C0(1));
    dl_ini = fifo.n;
    pr_dib(&fifo, 0xB0, 1, 3);
    for (i = 0; i < 3; i++) pr8(&fifo, 0), pr32(&fifo, bits(1.5f * (float)i)), pr32(&fifo, bits(3.0f)), pr8(&fifo, 0), pr8(&fifo, 0), pr8(&fifo, 0);
    {
        const uint32_t n = fifo.n - dl_ini;
        memcpy(ram + 0x4000, fifo.b + dl_ini, n);
        memset(ram + 0x4000 + n, 0, 64);
        fifo.n = dl_ini;
        pr_calldl(&fifo, 0x4000, (n + 31u) & ~31u);
    }

    gxor_iniciar(&o, NULL);
    CHECK(gxor_frame(&o, fifo.b, fifo.n, &mem) == GXDEC_OK);
    h0 = gxor_mtx_hash((const uint32_t[]){1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}, 12);
    h3 = gxor_mtx_hash((const uint32_t[]){101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112}, 12);
    ht = gxor_mtx_hash((const uint32_t[]){201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212}, 12);
    {
        /* FNV-1a de 64 de la palabra 1 en BE (00 00 00 01) a mano: el valor de referencia de FNV de 4 bytes */
        uint64_t h = 0xcbf29ce484222325ull;
        h = (h ^ 0) * 0x100000001b3ull, h = (h ^ 0) * 0x100000001b3ull, h = (h ^ 0) * 0x100000001b3ull, h = (h ^ 1) * 0x100000001b3ull;
        CHECK(gxor_mtx_hash((const uint32_t[]){1}, 1) == h);
    }
    /* dibujos: 0 strip, 1 vacío, 2 fan, 3 quads, 4 punto, 5 línea */
    CHECK(o.n_dibujos == 6);
    CHECK(o.n_prim == 3 + 2 + 2 + 1 + 2);
    CHECK(o.censo.dibujos_vacios == 1 && o.censo.sobrantes == 2 + 2);
    /* strip: (0,1,2), (2,1,3), (2,3,4) */
    CHECK(o.prim[0].dibujo == 0 && o.prim[1].dibujo == 0 && o.prim[2].dibujo == 0);
    CHECK(V(&o, 0, 0)->pos[0] == bits(0.5f) && V(&o, 0, 1)->pos[0] == bits(1.5f) && V(&o, 0, 2)->pos[0] == bits(2.5f));
    CHECK(V(&o, 1, 0)->pos[0] == bits(2.5f) && V(&o, 1, 1)->pos[0] == bits(1.5f) && V(&o, 1, 2)->pos[0] == bits(3.5f));
    CHECK(V(&o, 2, 0)->pos[0] == bits(2.5f) && V(&o, 2, 1)->pos[0] == bits(3.5f) && V(&o, 2, 2)->pos[0] == bits(4.5f));
    CHECK(V(&o, 1, 2)->pos[1] == bits(-3.0f) && V(&o, 1, 2)->pos[2] == bits(0.0625f) && V(&o, 0, 0)->npos == 3);
    CHECK(V(&o, 0, 0)->pos[1] == bits(-0.0f) || V(&o, 0, 0)->pos[1] == bits(0.0f)); /* -0·16 = 0: s16 0 → +0 */
    CHECK(V(&o, 0, 0)->pos[1] == 0);
    /* 565: F81F → ff00ff; 07E0 → 00ff00; 8410 → R 16<<3|16>>2 = 0x84, G 32<<2|32>>4 = 0x82, B 0x84 */
    CHECK(memcmp(V(&o, 0, 0)->clr[0], "\xff\x00\xff\xff", 4) == 0);
    CHECK(memcmp(V(&o, 0, 1)->clr[0], "\x00\xff\x00\xff", 4) == 0);
    CHECK(memcmp(V(&o, 0, 2)->clr[0], "\x84\x82\x84\xff", 4) == 0);
    CHECK(V(&o, 0, 0)->hay_clr == 1 && V(&o, 0, 0)->nnrm == 0 && V(&o, 0, 0)->ntex[0] == 0);
    CHECK(V(&o, 0, 0)->m_pos == h0 && V(&o, 0, 0)->m_tex[0] == ht && V(&o, 0, 0)->m_tex[1] == 0);
    /* fan: (0,1,2), (0,2,3); POS XY f32; matriz 3; RGBA6 FC0FC0 → ff00ff00, 0420E0 → 04 08 0c 82 */
    CHECK(o.prim[3].dibujo == 2 && o.prim[4].dibujo == 2);
    CHECK(V(&o, 3, 0)->pos[0] == bits(0.25f) && V(&o, 3, 1)->pos[0] == bits(1.25f) && V(&o, 3, 2)->pos[0] == bits(2.25f));
    CHECK(V(&o, 4, 0)->pos[0] == bits(0.25f) && V(&o, 4, 1)->pos[0] == bits(2.25f) && V(&o, 4, 2)->pos[0] == bits(3.25f));
    CHECK(V(&o, 4, 2)->pos[1] == bits(-6.0f) && V(&o, 4, 2)->npos == 2 && V(&o, 4, 2)->pos[2] == 0);
    CHECK(memcmp(V(&o, 3, 0)->clr[0], "\xff\x00\xff\x00", 4) == 0);
    CHECK(memcmp(V(&o, 3, 1)->clr[0], "\x04\x08\x0c\x82", 4) == 0);
    CHECK(memcmp(V(&o, 4, 2)->clr[0], "\xff\xff\xff\xff", 4) == 0);
    CHECK(V(&o, 3, 0)->m_pos == h3 && V(&o, 3, 0)->m_nrm == 0); /* sin NRM, sin matriz normal */
    /* quads: (0,1,2), (0,2,3) con índices 258, 1, 299, 7; RGBA4 1234 → 11 22 33 44; F0F0 → ff 00 ff 00; TEX0 u8 frac 1: (10+k)/2 → i/2 */
    CHECK(o.prim[5].dibujo == 3 && o.prim[6].dibujo == 3);
    CHECK(V(&o, 5, 0)->pos[0] == bits(258.0f) && V(&o, 5, 0)->pos[1] == bits(-258.0f) && V(&o, 5, 0)->pos[2] == bits(516.0f));
    CHECK(V(&o, 5, 1)->pos[0] == bits(1.0f) && V(&o, 5, 2)->pos[0] == bits(299.0f));
    CHECK(V(&o, 6, 0)->pos[0] == bits(258.0f) && V(&o, 6, 1)->pos[0] == bits(299.0f) && V(&o, 6, 2)->pos[0] == bits(7.0f));
    CHECK(memcmp(V(&o, 5, 0)->clr[1], "\x11\x22\x33\x44", 4) == 0 && memcmp(V(&o, 5, 1)->clr[1], "\xff\x00\xff\x00", 4) == 0);
    CHECK(V(&o, 5, 0)->hay_clr == 2 && V(&o, 5, 0)->ntex[0] == 2);
    CHECK(V(&o, 5, 0)->tex[0][0] == bits(5.0f) && V(&o, 5, 0)->tex[0][1] == bits(122.5f)); /* elemento 10: (10, 245) / 2 */
    CHECK(V(&o, 6, 2)->tex[0][0] == bits(6.5f) && V(&o, 6, 2)->tex[0][1] == bits(121.0f));   /* elemento 13: (13, 242) / 2 */
    CHECK(V(&o, 5, 0)->m_pos == h0);
    /* punto: POS u8 XY frac 2: (7, 255)/4; NBT3 (1, 2, 0): N = elemento 1 comps 0-2 = bytes 9,10,11 → 36,40,44 /64; B = elemento 2 comps
     * 3-5 = bytes 21,22,23 → 84,88,92; T = elemento 0 comps 6-8 = bytes 6,7,8 → 24,28,32 */
    CHECK(o.prim[7].clase == GXOR_PUNTO && o.prim[7].nv == 1 && o.prim[7].dibujo == 4);
    CHECK(V(&o, 7, 0)->pos[0] == bits(1.75f) && V(&o, 7, 0)->pos[1] == bits(63.75f) && V(&o, 7, 0)->npos == 2);
    CHECK(V(&o, 7, 0)->nnrm == 9 && V(&o, 7, 0)->m_pos == h3);
    CHECK(V(&o, 7, 0)->m_nrm == gxor_mtx_hash((const uint32_t[]){301, 302, 303, 304, 305, 306, 307, 308, 309}, 9));
    CHECK(V(&o, 7, 0)->nrm[0] == bits(36.0f / 64) && V(&o, 7, 0)->nrm[2] == bits(44.0f / 64));
    CHECK(V(&o, 7, 0)->nrm[3] == bits(84.0f / 64) && V(&o, 7, 0)->nrm[5] == bits(92.0f / 64));
    CHECK(V(&o, 7, 0)->nrm[6] == bits(24.0f / 64) && V(&o, 7, 0)->nrm[8] == bits(32.0f / 64));
    /* línea en la DL: (0,1), (1,2), matriz 0 por el byte del vértice */
    CHECK(o.prim[8].clase == GXOR_LINEA && o.prim[9].clase == GXOR_LINEA && o.prim[8].dibujo == 5 && o.prim[9].dibujo == 5);
    CHECK(V(&o, 8, 0)->pos[0] == bits(0.0f) && V(&o, 8, 1)->pos[0] == bits(1.5f));
    CHECK(V(&o, 9, 0)->pos[0] == bits(1.5f) && V(&o, 9, 1)->pos[0] == bits(3.0f) && V(&o, 9, 1)->pos[1] == bits(3.0f));
    CHECK(V(&o, 9, 1)->m_pos == h0);
    CHECK(o.censo.vsz_distinto == 0 && o.censo.sin_memoria == 0);
    /* conversiones sueltas */
    CHECK(gxor_comp((const uint8_t*)"\xff\xff", 3, 0) == bits(-1.0f));
    CHECK(gxor_comp((const uint8_t*)"\x80\x00", 3, 15) == bits(-1.0f));
    CHECK(gxor_comp((const uint8_t*)"\xff\xff", 2, 16) == bits(65535.0f / 65536.0f));
    CHECK(gxor_comp((const uint8_t*)"\x01", 0, 31) == bits(1.0f / 2147483648.0f));
    CHECK(gxor_comp((const uint8_t*)"\x7f\xc0\x00\x01", 4, 7) == 0x7fc00001u); /* f32: bits tal cual, frac no cuenta */
    {
        uint8_t c[4];
        gxor_color((const uint8_t*)"\x12\x34\x56\x78", 2, c); /* RGBX8: alfa 255 */
        CHECK(memcmp(c, "\x12\x34\x56\xff", 4) == 0);
        gxor_color((const uint8_t*)"\x12\x34\x56", 1, c);
        CHECK(memcmp(c, "\x12\x34\x56\xff", 4) == 0);
        gxor_color((const uint8_t*)"\x12\x34\x56\x78", 5, c);
        CHECK(memcmp(c, "\x12\x34\x56\x78", 4) == 0);
    }
    gxor_cerrar(&o);
    if (fallos) {
        fprintf(stderr, "test_gxpaq_oraculo: %d fallos\n", fallos);
        return 1;
    }
    printf("test_gxpaq_oraculo: bien\n");
    return 0;
}
