/* RKO (28/11/26 02:09) — T9.9b (B): prueba de la REFERENCIA de texturas (gxtex_ref.{h,c}) con respuestas a mano: una referencia que acepta
 * lo que sea no vale. Las esperadas van en literales (calculadas a mano en el comentario), no con las funciones de la referencia. Casos: las teselas
 * y el orden de las teselas (fila a fila) en cada formato, tamaños que no son múltiplo (3×5, 1×1, 9×9), los niveles y sus desplazamientos (y lo
 * mismo que gxestado_tam_textura), la replicación de bits de GX = la conversión unorm de GL ES para 4/5/6 bits, I4 nibble alto primero, IA4/IA8,
 * RGB565, RGB5A3 en sus dos ramas, RGBA8 AR/GB, C4/C8/C14X2 con las tres TLUT e índice fuera, CMPR (orden Z de los bloques, bits de los índices,
 * las dos fórmulas y las clases), y el modelo de la Vita: L8, RRRR, A8L8, L8A8, 565 en los dos órdenes, 1555 y 5551, 4444, 8888, UBC1 (orden
 * de los índices LE, 1BGR), P4 en los dos órdenes de nibble, P8, el paso de fila y lo que se sale. Ctest «gxtex_ref» (solo gxtex_ref.c y
 * gxestado.c + gxdec.c para comparar tamaños). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gxtex_ref.h"
#include "gxestado.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)
#define PX(o, r, g, b, a) ((o)[0] == (r) && (o)[1] == (g) && (o)[2] == (b) && (o)[3] == (a))

static uint8_t buf[4096];
static uint8_t out[64 * 64 * 4];

static int px(uint32_t fmt, uint32_t w, uint32_t x, uint32_t y, const GxRefTlut* t, int modo, uint8_t o[4]) {
    return gxref_texel(fmt, w, buf, x, y, t, modo, o);
}

int main(void) {
    uint8_t o[4];
    uint32_t tw, th, v, i;

    /* ---- teselas y tamaños ---- */
    CHECK(gxref_tesela(GXREF_I4, &tw, &th) == 32 && tw == 8 && th == 8);
    CHECK(gxref_tesela(GXREF_CMPR, &tw, &th) == 32 && tw == 8 && th == 8);
    CHECK(gxref_tesela(GXREF_C8, &tw, &th) == 32 && tw == 8 && th == 4);
    CHECK(gxref_tesela(GXREF_IA4, &tw, &th) == 32 && tw == 8 && th == 4);
    CHECK(gxref_tesela(GXREF_C14X2, &tw, &th) == 32 && tw == 4 && th == 4);
    CHECK(gxref_tesela(GXREF_RGBA8, &tw, &th) == 64 && tw == 4 && th == 4);
    CHECK(gxref_tesela(7, NULL, NULL) == 0 && gxref_tesela(0xB, NULL, NULL) == 0 && gxref_tesela(0xF, NULL, NULL) == 0);
    CHECK(gxref_tam_nivel(GXREF_I8, 3, 5, 0) == 64);      /* 1 × 2 teselas de 8×4 */
    CHECK(gxref_tam_nivel(GXREF_CMPR, 1, 1, 0) == 32);    /* una macrotesela entera */
    CHECK(gxref_tam_nivel(GXREF_RGBA8, 9, 9, 0) == 576);  /* 3 × 3 × 64 */
    /* 8×8 I8 con 4 niveles: 8×8 = 2 teselas (64), 4×4 = 1 (32), 2×2 = 1, 1×1 = 1 → desplazamientos 0, 64, 96, 128 */
    CHECK(gxref_desp_nivel(GXREF_I8, 8, 8, 1) == 64 && gxref_desp_nivel(GXREF_I8, 8, 8, 2) == 96 && gxref_desp_nivel(GXREF_I8, 8, 8, 3) == 128);
    /* 1024×4 RGB565, 3 niveles: 256×1 teselas, 128×1, 64×1 (alto 2 y 1) = (256 + 128 + 64)·32 */
    CHECK(gxref_desp_nivel(GXREF_RGB565, 1024, 4, 3) == (256 + 128 + 64) * 32u);
    CHECK(gxref_dim(5, 1) == 2 && gxref_dim(5, 3) == 1 && gxref_dim(1024, 10) == 1 && gxref_dim(1024, 40) == 1);
    { /* lo mismo que gxestado_tam_textura en una rejilla de formatos, tamaños y niveles */
        static const uint32_t fm[11] = {0, 1, 2, 3, 4, 5, 6, 8, 9, 10, 14};
        uint32_t f, w, h, n, malos = 0;
        for (f = 0; f < 11; f++)
            for (w = 1; w <= 1024; w = w * 3 + 1)
                for (h = 1; h <= 1024; h = h * 2 + 3)
                    for (n = 1; n <= 11; n++)
                        malos += gxref_desp_nivel(fm[f], w, h, n) != gxestado_tam_textura(fm[f], w, h, n);
        CHECK(malos == 0);
    }

    /* ---- replicación de bits (GX) = unorm exacta (GL ES) para 4, 5 y 6 bits; 3 bits NO (solo RGB5A3, que la Vita no tiene) ---- */
    for (v = 0; v < 16; v++) CHECK(vref_unorm8_exacta(v, 4) == v * 17 && vref_unorm8_replica(v, 4) == v * 17);
    for (v = 0; v < 32; v++) CHECK(vref_unorm8_replica(v, 5) == ((v << 3) | (v >> 2)));
    for (v = 0; v < 64; v++) CHECK(vref_unorm8_replica(v, 6) == ((v << 2) | (v >> 4)));
    { /* la tabla de los códigos que redondean distinto (gxtex_ref.h): 5 bits 3, 7, 24, 28; 6 bits 11-15 y 48-52; ±1 */
        uint32_t d5 = 0, d6 = 0;
        for (v = 0; v < 32; v++)
            if (vref_unorm8_exacta(v, 5) != vref_unorm8_replica(v, 5)) {
                d5++;
                CHECK(v == 3 || v == 7 || v == 24 || v == 28);
                printf("unorm 5 bits: %2u replica %3u exacta %3u\n", v, vref_unorm8_replica(v, 5), vref_unorm8_exacta(v, 5));
            }
        for (v = 0; v < 64; v++)
            if (vref_unorm8_exacta(v, 6) != vref_unorm8_replica(v, 6)) {
                d6++;
                CHECK((v >= 11 && v <= 15) || (v >= 48 && v <= 52));
                printf("unorm 6 bits: %2u replica %3u exacta %3u\n", v, vref_unorm8_replica(v, 6), vref_unorm8_exacta(v, 6));
            }
        CHECK(d5 == 4 && d6 == 10);
        CHECK(vref_unorm8_exacta(3, 5) == 25 && vref_unorm8_replica(3, 5) == 24);
        CHECK(vref_unorm8_exacta(15, 6) == 61 && vref_unorm8_replica(15, 6) == 60);
    }
    CHECK(vref_unorm8(1, 1) == 255 && vref_unorm8(0, 1) == 0);
    CHECK(vref_unorm8_exacta(3, 3) == 109 && vref_unorm8_replica(3, 3) == 109); /* round(109,29); GX 011 011 01 = 0x6D */
    CHECK(vref_unorm8_exacta(1, 3) == 36 && vref_unorm8_replica(1, 3) == 36);   /* round(36,43); GX 001 001 00 = 0x24 */

    /* ---- I4: 16×8 (dos teselas); el texel par en el nibble alto ---- */
    memset(buf, 0, sizeof buf);
    buf[0] = 0x0F;  /* (0,0) = 0x00, (1,0) = 0xFF */
    buf[4] = 0x9A;  /* fila 1 (4 bytes por fila de 8): (0,1) = 0x99, (1,1) = 0xAA */
    buf[32] = 0x50; /* tesela 1: (8,0) = 0x55 */
    px(GXREF_I4, 16, 0, 0, NULL, 0, o); CHECK(PX(o, 0, 0, 0, 0));
    px(GXREF_I4, 16, 1, 0, NULL, 0, o); CHECK(PX(o, 255, 255, 255, 255));
    px(GXREF_I4, 16, 0, 1, NULL, 0, o); CHECK(PX(o, 0x99, 0x99, 0x99, 0x99));
    px(GXREF_I4, 16, 1, 1, NULL, 0, o); CHECK(PX(o, 0xAA, 0xAA, 0xAA, 0xAA));
    px(GXREF_I4, 16, 8, 0, NULL, 0, o); CHECK(PX(o, 0x55, 0x55, 0x55, 0x55));

    /* ---- I8: 16×8 = 2×2 teselas de 8×4: (8,0) en 32, (0,4) en 64, (9,5) en 96 + 8 + 1 ---- */
    memset(buf, 0, sizeof buf);
    buf[32] = 0x11, buf[64] = 0x22, buf[96 + 9] = 0x33, buf[7 + 3 * 8] = 0x44;
    px(GXREF_I8, 16, 8, 0, NULL, 0, o); CHECK(PX(o, 0x11, 0x11, 0x11, 0x11));
    px(GXREF_I8, 16, 0, 4, NULL, 0, o); CHECK(PX(o, 0x22, 0x22, 0x22, 0x22));
    px(GXREF_I8, 16, 9, 5, NULL, 0, o); CHECK(PX(o, 0x33, 0x33, 0x33, 0x33));
    px(GXREF_I8, 16, 7, 3, NULL, 0, o); CHECK(PX(o, 0x44, 0x44, 0x44, 0x44));
    /* 3×5: una tesela de ancho; (2,4) = segunda tesela, fila 0, columna 2 → 32 + 2 */
    buf[34] = 0x77;
    px(GXREF_I8, 3, 2, 4, NULL, 0, o); CHECK(PX(o, 0x77, 0x77, 0x77, 0x77));

    /* ---- IA4 (AAAA IIII) e IA8 (byte 0 alfa, byte 1 intensidad) ---- */
    memset(buf, 0, sizeof buf);
    buf[1] = 0x5A;
    px(GXREF_IA4, 8, 1, 0, NULL, 0, o); CHECK(PX(o, 0xAA, 0xAA, 0xAA, 0x55));
    buf[2] = 0x12, buf[3] = 0x34; /* IA8 (1,0) */
    px(GXREF_IA8, 4, 1, 0, NULL, 0, o); CHECK(PX(o, 0x34, 0x34, 0x34, 0x12));
    buf[32 + 8 * 3 + 2 * 2] = 0xC0, buf[32 + 8 * 3 + 2 * 2 + 1] = 0x0C; /* IA8 8×4: tesela 1, (6,3) → 32 + (3·4 + 2)·2 */
    px(GXREF_IA8, 8, 6, 3, NULL, 0, o); CHECK(PX(o, 0x0C, 0x0C, 0x0C, 0xC0));

    /* ---- RGB565 BE ---- */
    memset(buf, 0, sizeof buf);
    buf[0] = 0xF8, buf[1] = 0x00; /* rojo */
    buf[2] = 0x07, buf[3] = 0xE0; /* verde */
    buf[4] = 0x00, buf[5] = 0x1F; /* azul */
    buf[6] = 0x84, buf[7] = 0x10; /* 10000 100000 10000 → 132, 130, 132 */
    px(GXREF_RGB565, 4, 0, 0, NULL, 0, o); CHECK(PX(o, 255, 0, 0, 255));
    px(GXREF_RGB565, 4, 1, 0, NULL, 0, o); CHECK(PX(o, 0, 255, 0, 255));
    px(GXREF_RGB565, 4, 2, 0, NULL, 0, o); CHECK(PX(o, 0, 0, 255, 255));
    px(GXREF_RGB565, 4, 3, 0, NULL, 0, o); CHECK(PX(o, 132, 130, 132, 255));

    /* ---- RGB5A3 ---- */
    buf[0] = 0xFF, buf[1] = 0xFF; /* opaco blanco */
    buf[2] = 0x3A, buf[3] = 0xBC; /* 0 011 1010 1011 1100: A = 011 → 01101101 = 0x6D; R 0xAA, G 0xBB, B 0xCC */
    buf[4] = 0x00, buf[5] = 0x00; /* transparente negro */
    buf[6] = 0xC2, buf[7] = 0x10; /* 1 10000 10000 10000 → 132, 132, 132, 255 */
    px(GXREF_RGB5A3, 4, 0, 0, NULL, 0, o); CHECK(PX(o, 255, 255, 255, 255));
    px(GXREF_RGB5A3, 4, 1, 0, NULL, 0, o); CHECK(PX(o, 0xAA, 0xBB, 0xCC, 0x6D));
    px(GXREF_RGB5A3, 4, 2, 0, NULL, 0, o); CHECK(PX(o, 0, 0, 0, 0));
    px(GXREF_RGB5A3, 4, 3, 0, NULL, 0, o); CHECK(PX(o, 132, 132, 132, 255));

    /* ---- RGBA8: (1,0) AR en 2-3, GB en 34-35; segunda tesela de 8×4 en 64 ---- */
    memset(buf, 0, sizeof buf);
    buf[2] = 0x80, buf[3] = 0x11, buf[34] = 0x22, buf[35] = 0x33;
    px(GXREF_RGBA8, 4, 1, 0, NULL, 0, o); CHECK(PX(o, 0x11, 0x22, 0x33, 0x80));
    buf[64 + 2 * 15] = 0xA0, buf[64 + 2 * 15 + 1] = 0xA1, buf[96 + 2 * 15] = 0xA2, buf[96 + 2 * 15 + 1] = 0xA3; /* (7,3) en 8×4 */
    px(GXREF_RGBA8, 8, 7, 3, NULL, 0, o); CHECK(PX(o, 0xA1, 0xA2, 0xA3, 0xA0));

    /* ---- paletas ---- */
    {
        static uint8_t pal[2 * 300];
        GxRefTlut t;
        memset(pal, 0, sizeof pal);
        pal[2 * 5] = 0x40, pal[2 * 5 + 1] = 0x90;   /* IA8: A 0x40, I 0x90 */
        pal[2 * 200] = 0xF8, pal[2 * 200 + 1] = 0x1F; /* 565: 11111 000000 11111 → magenta */
        pal[2 * 7] = 0x3A, pal[2 * 7 + 1] = 0xBC;   /* 5A3 */
        t.p = pal, t.n = 256;
        memset(buf, 0, sizeof buf);
        buf[0] = 0x57; /* C4: (0,0) = 5, (1,0) = 7 */
        t.fmt = GXREF_TL_IA8;
        CHECK(px(GXREF_C4, 8, 0, 0, &t, 0, o) == 0 && PX(o, 0x90, 0x90, 0x90, 0x40));
        t.fmt = GXREF_TL_RGB5A3;
        CHECK(px(GXREF_C4, 8, 1, 0, &t, 0, o) == 0 && PX(o, 0xAA, 0xBB, 0xCC, 0x6D));
        CHECK(gxref_indice(GXREF_C4, 8, buf, 1, 0) == 7);
        buf[8] = 200; /* C8 8×4: (0,1) */
        t.fmt = GXREF_TL_RGB565;
        CHECK(px(GXREF_C8, 8, 0, 1, &t, 0, o) == 0 && PX(o, 255, 0, 255, 255));
        t.n = 200; /* índice 200 fuera de 200 entradas */
        CHECK(px(GXREF_C8, 8, 0, 1, &t, 0, o) == 1 && PX(o, 0, 0, 0, 255)); /* convenio: 0x0000 en RGB565 = negro opaco */
        buf[2] = 0xC0, buf[3] = 0x05; /* C14X2 (1,0): 0xC005 & 0x3FFF = 5 */
        t.fmt = GXREF_TL_IA8, t.n = 300;
        CHECK(gxref_indice(GXREF_C14X2, 4, buf, 1, 0) == 5);
        CHECK(px(GXREF_C14X2, 4, 1, 0, &t, 0, o) == 0 && PX(o, 0x90, 0x90, 0x90, 0x40));
        CHECK(px(GXREF_C4, 8, 0, 0, NULL, 0, o) == 1); /* sin TLUT */
    }

    /* ---- CMPR: macrotesela 16×8 (dos), bloques en orden Z, índices MSB primero ---- */
    memset(buf, 0, sizeof buf);
    /* bloque 0 (arriba-izquierda): c0 = rojo F800, c1 = azul 001F (c0 > c1: 4 colores); fila 0 = 00 01 10 11 */
    buf[0] = 0xF8, buf[1] = 0x00, buf[2] = 0x00, buf[3] = 0x1F, buf[4] = 0x1B;
    /* bloque 1 (arriba-derecha): c0 = 001F, c1 = F800 (c0 ≤ c1: 3 colores); fila 1 = 11 10 01 00 */
    buf[8] = 0x00, buf[9] = 0x1F, buf[10] = 0xF8, buf[11] = 0x00, buf[12 + 1] = 0xE4;
    /* bloque 2 (abajo-izquierda): c0 = c1 = 07E0; todo índice 3 → transparente */
    buf[16] = 0x07, buf[17] = 0xE0, buf[18] = 0x07, buf[19] = 0xE0, memset(buf + 20, 0xFF, 4);
    /* bloque 3: c0 = FFFF > c1 = 0000, índice 2 en (7,7) */
    buf[24] = 0xFF, buf[25] = 0xFF, buf[31] = 0x02;
    /* macrotesela 1 (x 8-15): su bloque 0 con c0 = 07E0 > c1 = 0, índice 1 en (8,0) */
    buf[32] = 0x07, buf[33] = 0xE0, buf[36] = 0x40;
    px(GXREF_CMPR, 16, 0, 0, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 255, 0, 0, 255));
    px(GXREF_CMPR, 16, 1, 0, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 0, 0, 255, 255));
    /* GX: c2 = (5·255 + 3·0) >> 3 = 159 en R, (5·0 + 3·255) >> 3 = 95 en B; c3 al revés */
    px(GXREF_CMPR, 16, 2, 0, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 159, 0, 95, 255));
    px(GXREF_CMPR, 16, 3, 0, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 95, 0, 159, 255));
    /* BC1: c2 = round(255·(2·31 + 0)/93) = 170, round(255·31/93) = 85 */
    px(GXREF_CMPR, 16, 2, 0, NULL, GXREF_CMPR_BC1, o); CHECK(PX(o, 170, 0, 85, 255));
    px(GXREF_CMPR, 16, 3, 0, NULL, GXREF_CMPR_BC1, o); CHECK(PX(o, 85, 0, 170, 255));
    /* bloque 1, fila 1: (4,1) índice 3, (5,1) 2, (6,1) 1, (7,1) 0. GX: c2 = (0 + 255) >> 1 = 127; c3 = (127, 0, 127, 0). BC1: c2 =
     * round(255·31/62) = 127,5 → 128 (empate hacia arriba), c3 = (0, 0, 0, 0) */
    px(GXREF_CMPR, 16, 4, 1, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 127, 0, 127, 0));
    px(GXREF_CMPR, 16, 5, 1, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 127, 0, 127, 255));
    px(GXREF_CMPR, 16, 4, 1, NULL, GXREF_CMPR_BC1, o); CHECK(PX(o, 0, 0, 0, 0));
    px(GXREF_CMPR, 16, 5, 1, NULL, GXREF_CMPR_BC1, o); CHECK(PX(o, 128, 0, 128, 255));
    px(GXREF_CMPR, 16, 6, 1, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 255, 0, 0, 255));
    px(GXREF_CMPR, 16, 7, 1, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 0, 0, 255, 255));
    px(GXREF_CMPR, 16, 4, 0, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 0, 0, 255, 255)); /* fila 0 del bloque 1: índices 0 → c0 */
    px(GXREF_CMPR, 16, 1, 5, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 0, 255, 0, 0));  /* bloque 2: medio de dos verdes, alfa 0 */
    px(GXREF_CMPR, 16, 1, 5, NULL, GXREF_CMPR_BC1, o); CHECK(PX(o, 0, 0, 0, 0));
    px(GXREF_CMPR, 16, 7, 7, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 159, 159, 159, 255)); /* (5·255) >> 3 = 159 */
    px(GXREF_CMPR, 16, 7, 7, NULL, GXREF_CMPR_BC1, o); CHECK(PX(o, 170, 170, 170, 255));
    px(GXREF_CMPR, 16, 8, 0, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 0, 0, 0, 255));       /* índice 1 = c1 = negro */
    px(GXREF_CMPR, 16, 9, 0, NULL, GXREF_CMPR_GX, o); CHECK(PX(o, 0, 255, 0, 255));
    CHECK(gxref_cmpr_clase(16, buf, 0, 0) == 0 && gxref_cmpr_clase(16, buf, 2, 0) == 1 && gxref_cmpr_clase(16, buf, 5, 1) == 2 &&
          gxref_cmpr_clase(16, buf, 4, 1) == 3);

    /* ---- el nivel entero: 8×8 I8 con 4 niveles, el nivel 3 (1×1) en el byte 128; nivel que no cabe → −1 ---- */
    memset(buf, 0, sizeof buf);
    buf[128] = 0xEE, buf[96] = 0xDD, buf[97] = 0xDC, buf[96 + 8] = 0xDB; /* nivel 2 (2×2): (0,0), (1,0), (0,1) */
    CHECK(gxref_nivel(GXREF_I8, 8, 8, 3, buf, 160, NULL, 0, out, NULL) == 0 && PX(out, 0xEE, 0xEE, 0xEE, 0xEE));
    CHECK(gxref_nivel(GXREF_I8, 8, 8, 2, buf, 160, NULL, 0, out, NULL) == 0 && PX(out, 0xDD, 0xDD, 0xDD, 0xDD) &&
          PX(out + 4, 0xDC, 0xDC, 0xDC, 0xDC) && PX(out + 8, 0xDB, 0xDB, 0xDB, 0xDB));
    CHECK(gxref_nivel(GXREF_I8, 8, 8, 3, buf, 159, NULL, 0, out, NULL) == -1);
    CHECK(gxref_nivel(7, 8, 8, 0, buf, 4096, NULL, 0, out, NULL) == -1);
    {
        GxRefTlut t;
        uint8_t fu[64];
        static uint8_t pal[32];
        memset(pal, 0xFF, sizeof pal), memset(buf, 0x3C, 32); /* C4 8×8: índices 3 y 12 alternos; 4 entradas → los 12 fuera */
        t.fmt = GXREF_TL_RGB565, t.n = 4, t.p = pal;
        CHECK(gxref_nivel(GXREF_C4, 8, 8, 0, buf, 32, &t, 0, out, fu) == 32 && fu[0] == 0 && fu[1] == 1);
    }

    /* ======== el modelo de la Vita ======== */
    {
        VRefTex t;
        static uint8_t pal[256 * 4];
        memset(&t, 0, sizeof t);
        memset(buf, 0, sizeof buf);
        t.datos = buf, t.tam = sizeof buf, t.disposicion = VREF_LINEAL;
        t.ancho = 4, t.alto = 4, t.paso = 8;
        buf[8 + 2] = 0x5C; /* (2,1) con paso 8 */
        t.fmt = VREF_FMT_L8; CHECK(vref_texel(&t, 2, 1, o) == 0 && PX(o, 0x5C, 0x5C, 0x5C, 255));
        t.fmt = VREF_FMT_U8_RRRR; CHECK(vref_texel(&t, 2, 1, o) == 0 && PX(o, 0x5C, 0x5C, 0x5C, 0x5C));
        t.fmt = VREF_BASE_U8 | VREF_SW1_R000; CHECK(vref_texel(&t, 2, 1, o) == 0 && PX(o, 0, 0, 0, 0x5C));
        t.fmt = VREF_BASE_U8 | 0x0000u; CHECK(vref_texel(&t, 2, 1, o) == -1); /* U8_R: no fija G, B ni A */
        buf[8 + 4] = 0x11, buf[8 + 5] = 0x99; /* U8U8 (2,1) con paso 8: byte bajo 0x11 (R), alto 0x99 (G) */
        t.fmt = VREF_FMT_A8L8; CHECK(vref_texel(&t, 2, 1, o) == 0 && PX(o, 0x11, 0x11, 0x11, 0x99));
        t.fmt = VREF_FMT_L8A8; CHECK(vref_texel(&t, 2, 1, o) == 0 && PX(o, 0x99, 0x99, 0x99, 0x11));
        buf[0] = 0x00, buf[1] = 0xF8; /* 0xF800 LE */
        t.fmt = VREF_FMT_U5U6U5_RGB; CHECK(vref_texel(&t, 0, 0, o) == 0 && PX(o, 255, 0, 0, 255));
        t.fmt = VREF_FMT_U5U6U5_BGR; CHECK(vref_texel(&t, 0, 0, o) == 0 && PX(o, 0, 0, 255, 255));
        buf[0] = 0x1F, buf[1] = 0x80; /* 0x801F: ARGB1555 → A 1, B 31; ABGR1555 → A 1, R 31; RGBA5551 → R 16, G 0, B 15, A 1 */
        t.fmt = VREF_FMT_U1U5U5U5_ARGB; CHECK(vref_texel(&t, 0, 0, o) == 0 && PX(o, 0, 0, 255, 255));
        t.fmt = VREF_FMT_U1U5U5U5_ABGR; CHECK(vref_texel(&t, 0, 0, o) == 0 && PX(o, 255, 0, 0, 255));
        t.fmt = VREF_BASE_U1U5U5U5 | VREF_SW4_RGBA; CHECK(vref_texel(&t, 0, 0, o) == 0 && PX(o, 132, 0, 123, 255));
        buf[0] = 0x4B, buf[1] = 0xA6; /* 0xA64B ARGB4444: A 0xAA, R 0x66, G 0x44, B 0xBB */
        t.fmt = VREF_FMT_U4U4U4U4_ARGB; CHECK(vref_texel(&t, 0, 0, o) == 0 && PX(o, 0x66, 0x44, 0xBB, 0xAA));
        t.paso = 16;
        buf[16 + 4] = 1, buf[16 + 5] = 2, buf[16 + 6] = 3, buf[16 + 7] = 4; /* (1,1): bytes R G B A */
        t.fmt = VREF_FMT_U8U8U8U8_ABGR; CHECK(vref_texel(&t, 1, 1, o) == 0 && PX(o, 1, 2, 3, 4));
        t.fmt = VREF_BASE_U8U8U8U8 | VREF_SW4_ARGB; CHECK(vref_texel(&t, 1, 1, o) == 0 && PX(o, 3, 2, 1, 4));
        t.fmt = VREF_BASE_U8U8U8U8 | VREF_SW4_1BGR; CHECK(vref_texel(&t, 1, 1, o) == 0 && PX(o, 1, 2, 3, 255));
        CHECK(vref_texel(&t, 4, 0, o) == -1); /* fuera del ancho */
        /* UBC1 8×8, paso 16 (dos bloques por fila): bloque (1,1) en 16 + 8: c0 = F800 > c1 = 001F LE; índices: texel (1,2) del bloque =
         * bits 2·(4·2 + 1) = 18-19 → 2 */
        memset(buf, 0, 64);
        t.ancho = 8, t.alto = 8, t.paso = 16;
        buf[24] = 0x00, buf[25] = 0xF8, buf[26] = 0x1F, buf[27] = 0x00;
        buf[24 + 4 + 2] = 0x08; /* bits 16-23: los bits 18-19 = 10b */
        t.fmt = VREF_FMT_UBC1_ABGR; CHECK(vref_texel(&t, 5, 6, o) == 0 && PX(o, 170, 0, 85, 255));
        CHECK(vref_texel(&t, 4, 4, o) == 0 && PX(o, 255, 0, 0, 255));
        buf[24] = 0x1F, buf[25] = 0x00, buf[26] = 0x00, buf[27] = 0xF8, buf[28] = 0x03; /* c0 ≤ c1, texel (0,0) del bloque = 3 */
        CHECK(vref_texel(&t, 4, 4, o) == 0 && PX(o, 0, 0, 0, 0));
        t.fmt = VREF_BASE_UBC1 | VREF_SW4_1BGR; CHECK(vref_texel(&t, 4, 4, o) == 0 && PX(o, 0, 0, 0, 255));
        CHECK(vref_texel(&t, 5, 6, o) == 0 && PX(o, 128, 0, 128, 255));
        /* paletas: entrada 3 = bytes 10 20 30 40 (ABGR: R G B A), entrada 12 = 50 60 70 80 */
        memset(pal, 0, sizeof pal);
        pal[12] = 0x10, pal[13] = 0x20, pal[14] = 0x30, pal[15] = 0x40;
        pal[48] = 0x50, pal[49] = 0x60, pal[50] = 0x70, pal[51] = 0x80;
        t.paleta = pal, t.ancho = 4, t.alto = 2, t.paso = 2;
        buf[2] = 0x3C; /* P4 fila 1: (0,1) y (1,1) */
        t.fmt = VREF_FMT_P4_ABGR, t.p4_alto_primero = 0;
        CHECK(vref_texel(&t, 0, 1, o) == 0 && PX(o, 0x50, 0x60, 0x70, 0x80) && vref_texel(&t, 1, 1, o) == 0 && PX(o, 0x10, 0x20, 0x30, 0x40));
        t.p4_alto_primero = 1;
        CHECK(vref_texel(&t, 0, 1, o) == 0 && PX(o, 0x10, 0x20, 0x30, 0x40));
        t.fmt = VREF_FMT_P8_ABGR, t.paso = 4, buf[4 + 3] = 12;
        CHECK(vref_texel(&t, 3, 1, o) == 0 && PX(o, 0x50, 0x60, 0x70, 0x80));
        t.paleta = NULL; CHECK(vref_texel(&t, 3, 1, o) == -1);
        t.tam = 7, t.paleta = pal; CHECK(vref_texel(&t, 3, 1, o) == -1); /* el byte 7 no es legible con tam 7 */
        t.tam = sizeof buf, t.disposicion = 1; CHECK(vref_texel(&t, 0, 0, o) == -1);
    }

    /* ---- de un extremo al otro: texturas de GX al azar, una «transcodificación» hecha aquí a mano (RGBA8 → U8U8U8U8, I8 → U8_RRRR, CMPR
     * → UBC1 con los bytes dados la vuelta) y el modelo tiene que dar lo mismo que la referencia (con CMPR, el modo BC1) ---- */
    {
        static uint8_t gx[64 * 64 * 4], vi[64 * 64 * 4], r1[64 * 64 * 4], r2[64 * 64 * 4];
        uint64_t s = 12345;
        uint32_t w = 24, h = 16, x, y, k, malos = 0;
        VRefTex t;
        for (k = 0; k < sizeof gx; k++) s = s * 6364136223846793005ull + 1442695040888963407ull, gx[k] = (uint8_t)(s >> 56);
        memset(&t, 0, sizeof t);
        t.disposicion = VREF_LINEAL, t.datos = vi, t.tam = sizeof vi, t.ancho = w, t.alto = h;
        /* RGBA8 */
        gxref_nivel(GXREF_RGBA8, w, h, 0, gx, sizeof gx, NULL, 0, r1, NULL);
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++) memcpy(vi + (y * w + x) * 4, r1 + (y * w + x) * 4, 4);
        t.fmt = VREF_FMT_U8U8U8U8_ABGR, t.paso = w * 4;
        CHECK(vref_nivel(&t, r2, NULL, 0) == 0 && memcmp(r1, r2, w * h * 4) == 0);
        /* CMPR 24×16: 3×2 macroteselas, cada bloque a su sitio lineal (6×4 bloques) con c0/c1 a LE y los índices invertidos */
        for (y = 0; y < h / 4; y++)
            for (x = 0; x < w / 4; x++) {
                const uint8_t* b = gx + ((y / 2) * (w / 8) + x / 2) * 32 + ((y & 1) * 2 + (x & 1)) * 8;
                uint8_t* d = vi + y * (w / 4) * 8 + x * 8;
                uint32_t ind = 0, fy, fx;
                d[0] = b[1], d[1] = b[0], d[2] = b[3], d[3] = b[2];
                for (fy = 0; fy < 4; fy++)
                    for (fx = 0; fx < 4; fx++) ind |= (uint32_t)((b[4 + fy] >> (6 - 2 * fx)) & 3) << (2 * (4 * fy + fx));
                d[4] = (uint8_t)ind, d[5] = (uint8_t)(ind >> 8), d[6] = (uint8_t)(ind >> 16), d[7] = (uint8_t)(ind >> 24);
            }
        gxref_nivel(GXREF_CMPR, w, h, 0, gx, sizeof gx, NULL, GXREF_CMPR_BC1, r1, NULL);
        t.fmt = VREF_FMT_UBC1_ABGR, t.paso = (w / 4) * 8;
        CHECK(vref_nivel(&t, r2, NULL, 0) == 0 && memcmp(r1, r2, w * h * 4) == 0);
        /* y frente a GX: solo difieren las clases 1-3 */
        gxref_nivel(GXREF_CMPR, w, h, 0, gx, sizeof gx, NULL, GXREF_CMPR_GX, r1, NULL);
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++)
                if (memcmp(r1 + (y * w + x) * 4, r2 + (y * w + x) * 4, 4) != 0 && gxref_cmpr_clase(w, gx, x, y) == 0) malos++;
        CHECK(malos == 0);
        /* I8 */
        gxref_nivel(GXREF_I8, w, h, 0, gx, sizeof gx, NULL, 0, r1, NULL);
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++) vi[y * 32 + x] = r1[(y * w + x) * 4];
        t.fmt = VREF_FMT_U8_RRRR, t.paso = 32;
        CHECK(vref_nivel(&t, r2, NULL, 0) == 0 && memcmp(r1, r2, w * h * 4) == 0);
    }

    for (i = 0; i < 1; i++) (void)i;
    if (fallos) fprintf(stderr, "gxtex_ref: %d fallos\n", fallos);
    else printf("gxtex_ref: bien\n");
    return fallos ? 1 : 0;
}
