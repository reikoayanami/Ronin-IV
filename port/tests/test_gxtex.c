/* RKO (28/11/26 02:15) — T9.9b (A): test_gxtex (ctest «gxtex»), gxtex sin aurora ni datos del juego:
 *   1. todos los formatos de GX × tamaños raros (1×1, 3×5, 7×9, 1024×4, 4×1024, no múltiplos del bloque) × mips × TLUT (los 3 formatos,
 *      entera, a medias y sin ella) × opciones (paso de 8 y compacto, P4 con el nibble bajo y alto, niveles a 64) con datos al azar,
 *      frente a la REFERENCIA INDEPENDIENTE de B (tests/gxtex_ref.c): gxref_nivel desde GX = vref_nivel sobre la salida de gxtex, texel a
 *      texel (CMPR con la fórmula BC1 de la referencia, GXREF_CMPR_BC1; el resto con la conversión de réplica);
 *      RKO (28/11/26 08:33) — T9.9b (A): decisiones del usuario: la CMPR que va a RGBA8 (índice 3 en 3 colores) se compara con GXREF_CMPR_GX; 565 y
 *      5A3 salen siempre en RGBA8; la CMPR al azar se prueba también forzada a 4 colores (→ BC1);
 *   2. casos a mano: el orden de los nibbles de I4, IA8 al revés, RGB5A3 opaca → 1555 con los bits tal cual, un bloque de CMPR byte a byte;
 *   3. gxestado_tex_desc (la elección de mips que sube de gxtrad): filtros con y sin mips, recorte al nivel 1×1, «los mips no caben»;
 *   4. la caché: acierto, versión nueva de la textura o de la TLUT, tope y LRU, lo usado en el frame no se expulsa, devoluciones de llamada,
 *      soltar_datos, vaciar; gxtex_entrada_mapa desde un GxEstado (clave de textura y TLUT).
 *   5. RKO (04/12/26 09:58) — T9.13a (B): la memo de versiones (gxtex_entrada_mapa_c con ver_modo 0, 2, 4, 5 y 6) frente al camino de siempre
 *      (gxtex_entrada_mapa con otro GxEstado gemelo) y frente a gxestado_hash de los bytes de hoy, 300 frames con cambios al azar entre frames
 *      (un byte de una textura o de la TLUT, el primero, el último —la cola de menos de 256 bytes—, cambios que se deshacen al frame siguiente,
 *      frames sin cambios), mips, el GxEstado reiniciado en la misma dirección con la caché viva y la tabla de ids creciendo (el atajo de ids).
 *   test_gxtex --dff FICH.dff [--frames N]: además, todas las texturas que usan los dibujos de esa .dff frente a la referencia (77 si falta). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxtex.h"
#include "gxtex_ref.h"

static int fallos;
static long comparados, texeles;
#define CHECK(c)                                                                     \
    do {                                                                             \
        if (!(c)) {                                                                  \
            fprintf(stderr, "%s:%d: falla: %s\n", __FILE__, __LINE__, #c);           \
            fallos++;                                                                \
        }                                                                            \
    } while (0)

static uint32_t semilla = 12345u;
static uint32_t azar(void) {
    semilla = semilla * 1664525u + 1013904223u;
    return semilla >> 8;
}

/* compara todos los niveles de g convertidos con opc frente a la referencia; 0 si todo igual */
static int comparar(const GxTexGx* g, const GxTexOpc* opc, const char* que) {
    GxTexVita v;
    uint8_t *datos, *pal = NULL, *a, *b;
    uint32_t i;
    int mal = 0, rc;
    GxRefTlut tl;
    rc = gxtex_describir(g, opc, &v);
    if (rc == GXTEX_OK && (g->fmt == 0x4 || g->fmt == 0x5) && v.fmt != GXTEX_RGBA8) fallos++, fprintf(stderr, "%s: 565/5A3 no es RGBA8\n", que);
    if (rc != GXTEX_OK) {
        fprintf(stderr, "%s: describir = %d\n", que, rc);
        fallos++;
        return 1;
    }
    datos = (uint8_t*)malloc(v.bytes + 1u);
    if (v.bytes_paleta) pal = (uint8_t*)malloc(v.bytes_paleta);
    CHECK(gxtex_convertir(g, opc, &v, datos, pal) == GXTEX_OK);
    tl.fmt = g->tlut_fmt, tl.n = g->tlut ? g->tlut_entradas : 0, tl.p = g->tlut;
    for (i = 0; i < v.niveles && !mal; i++) {
        const GxTexNivel* n = &v.nivel[i];
        VRefTex t;
        uint32_t k;
        long fr;
        char err[128];
        a = (uint8_t*)malloc((size_t)n->ancho * n->alto * 4u);
        b = (uint8_t*)malloc((size_t)n->ancho * n->alto * 4u);
        fr = gxref_nivel(g->fmt, g->ancho, g->alto, i, g->datos, g->bytes, gxref_es_ci(g->fmt) ? &tl : NULL,
                         v.fmt == GXTEX_BC1 ? GXREF_CMPR_BC1 : GXREF_CMPR_GX, a, NULL);
        memset(&t, 0, sizeof t);
        t.fmt = v.gxm, t.ancho = n->ancho, t.alto = n->alto, t.paso = n->paso, t.disposicion = VREF_LINEAL;
        t.datos = datos + n->desp, t.tam = v.bytes - n->desp, t.paleta = pal;
        t.p4_alto_primero = opc ? opc->p4_alto_primero : 0;
        if (fr < 0 || vref_nivel(&t, b, err, sizeof err) != 0) {
            fprintf(stderr, "%s: nivel %u: referencia %ld / modelo: %s\n", que, i, fr, err);
            mal = 1;
        } else {
            for (k = 0; k < n->ancho * n->alto; k++)
                if (memcmp(a + 4u * k, b + 4u * k, 4) != 0) {
                    fprintf(stderr, "%s: fmt %u %ux%u niveles %u: nivel %u (%ux%u) texel (%u,%u): GX %02x%02x%02x%02x, Vita (%s) %02x%02x%02x%02x\n",
                            que, g->fmt, g->ancho, g->alto, g->niveles, i, n->ancho, n->alto, k % n->ancho, k / n->ancho, a[4 * k],
                            a[4 * k + 1], a[4 * k + 2], a[4 * k + 3], gxtex_nombre(v.fmt), b[4 * k], b[4 * k + 1], b[4 * k + 2], b[4 * k + 3]);
                    mal = 1;
                    break;
                }
            texeles += (long)n->ancho * n->alto;
        }
        comparados++;
        free(a);
        free(b);
    }
    free(datos);
    free(pal);
    if (mal) fallos++;
    return mal;
}

static void prueba_formatos(void) {
    static const uint32_t FMT[] = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x8, 0x9, 0xA, 0xE};
    static const uint32_t TAM[][3] = {{1, 1, 1},  {3, 5, 1},   {8, 8, 4},   {7, 9, 4},   {16, 4, 5},  {1024, 4, 11}, {4, 1024, 3},
                                      {64, 64, 7}, {13, 7, 4}, {2, 2, 2},   {32, 16, 6}, {5, 3, 3},   {128, 1, 8}};
    static const GxTexOpc OPC[] = {{8, 16, 0}, {1, 1, 1}, {64, 64, 0}, {2, 4, 1}};
    uint8_t* datos = (uint8_t*)malloc(1u << 22);
    uint8_t tlut[2 * 16384];
    uint32_t f, s, o, tf, modo;
    for (f = 0; f < sizeof FMT / sizeof FMT[0]; f++)
        for (s = 0; s < sizeof TAM / sizeof TAM[0]; s++)
            for (o = 0; o < sizeof OPC / sizeof OPC[0]; o++)
                for (tf = 0; tf < (gxref_es_ci(FMT[f]) ? 3u : 1u); tf++)
                    for (modo = 0; modo < (FMT[f] == 0x5 || FMT[f] == 0xE ? 2u : gxref_es_ci(FMT[f]) ? 3u : 1u); modo++) {
                        GxTexGx g;
                        uint32_t i, ent;
                        char que[96];
                        memset(&g, 0, sizeof g);
                        g.fmt = FMT[f], g.ancho = TAM[s][0], g.alto = TAM[s][1], g.niveles = TAM[s][2];
                        g.bytes = (uint32_t)gxestado_tam_textura(g.fmt, g.ancho, g.alto, g.niveles);
                        for (i = 0; i < g.bytes; i++) datos[i] = (uint8_t)azar();
                        if (g.fmt == 0x5 && modo == 0)
                            for (i = 0; i < g.bytes; i += 2) datos[i] |= 0x80u; /* todo opaco (antes 1555; ahora RGBA8 igual) */
                        if (g.fmt == 0xE && modo == 1) /* todos los bloques de 4 colores (c0 > c1) → BC1 */
                            for (i = 0; i < g.bytes; i += 8) datos[i] |= 0x80u, datos[i + 2] &= 0x7Fu;
                        g.datos = datos;
                        if (gxref_es_ci(g.fmt)) {
                            ent = g.fmt == 0x8 ? 16u : g.fmt == 0x9 ? 256u : 16384u;
                            for (i = 0; i < 2u * ent; i++) tlut[i] = (uint8_t)azar();
                            g.tlut_fmt = tf;
                            if (modo == 0) g.tlut = tlut, g.tlut_entradas = ent;           /* entera */
                            else if (modo == 1) g.tlut = tlut, g.tlut_entradas = ent / 2u + 1u; /* a medias */
                        }
                        snprintf(que, sizeof que, "formatos[f%u s%u o%u t%u m%u]", FMT[f], s, o, tf, modo);
                        comparar(&g, &OPC[o], que);
                    }
    free(datos);
}

static void prueba_mano(void) {
    uint8_t d[64], out[64], pal[64];
    GxTexGx g;
    GxTexVita v;
    GxTexOpc compacto = {1, 1, 0};
    memset(&g, 0, sizeof g);
    /* I4 2×1: el texel 0 en el nibble alto, n·17 */
    memset(d, 0, sizeof d);
    d[0] = 0x3C;
    g.fmt = 0x0, g.ancho = 2, g.alto = 1, g.niveles = 1, g.datos = d, g.bytes = 32;
    CHECK(gxtex_describir(&g, &compacto, &v) == 0 && v.fmt == GXTEX_I8 && v.gxm == 0x00003000u && v.nivel[0].paso == 2);
    CHECK(gxtex_convertir(&g, &compacto, &v, out, NULL) == 0 && out[0] == 0x33 && out[1] == 0xCC);
    /* IA8: en GX A, I → en la Vita I, A */
    memset(d, 0, sizeof d);
    d[0] = 0x80, d[1] = 0x20;
    g.fmt = 0x3, g.ancho = 1, g.alto = 1;
    CHECK(gxtex_describir(&g, &compacto, &v) == 0 && v.fmt == GXTEX_IA8);
    CHECK(gxtex_convertir(&g, &compacto, &v, out, NULL) == 0 && out[0] == 0x20 && out[1] == 0x80);
    /* RGB5A3 opaca: los 16 bits tal cual en LE */
    d[0] = 0xFC, d[1] = 0x21; /* RGB5A3 opaca → RGBA8 (decisión del usuario): r5 = 31 → 255, g5 = 1 → 8, b5 = 1 → 8 */
    g.fmt = 0x5;
    CHECK(gxtex_describir(&g, &compacto, &v) == 0 && v.fmt == GXTEX_RGBA8 && v.gxm == 0x0C000000u);
    CHECK(gxtex_convertir(&g, &compacto, &v, out, NULL) == 0 && out[0] == 0xFF && out[1] == 0x08 && out[2] == 0x08 && out[3] == 0xFF);
    g.fmt = 0x4; /* RGB565 0xFC21 → RGBA8: r5 = 31 → 255, g6 = 33 → 0x86, b5 = 1 → 8 */
    CHECK(gxtex_describir(&g, &compacto, &v) == 0 && v.fmt == GXTEX_RGBA8);
    CHECK(gxtex_convertir(&g, &compacto, &v, out, NULL) == 0 && out[0] == 0xFF && out[1] == 0x86 && out[2] == 0x08 && out[3] == 0xFF);
    g.fmt = 0x5;
    d[0] = 0x7C; /* con alfa → RGBA8: a3 = 7 → 255, r4 = 0xC → 0xCC, g4 = 2 → 0x22, b4 = 1 → 0x11 */
    CHECK(gxtex_describir(&g, &compacto, &v) == 0 && v.fmt == GXTEX_RGBA8);
    CHECK(gxtex_convertir(&g, &compacto, &v, out, NULL) == 0 && out[0] == 0xCC && out[1] == 0x22 && out[2] == 0x11 && out[3] == 0xFF);
    /* CMPR 4×4: el bloque 0 de la tesela; c0, c1 a LE; fila 0 = 0b00011011 → texeles 0,1,2,3 = 0,1,2,3 → bits 2x */
    memset(d, 0, sizeof d);
    d[0] = 0xF8, d[1] = 0x00, d[2] = 0x07, d[3] = 0xE0, d[4] = 0x1B, d[5] = 0xFF, d[6] = 0x00, d[7] = 0xE4;
    g.fmt = 0xE, g.ancho = 4, g.alto = 4;
    CHECK(gxtex_describir(&g, &compacto, &v) == 0 && v.fmt == GXTEX_BC1 && v.bytes == 8 && v.gxm == 0x85000000u);
    CHECK(gxtex_convertir(&g, &compacto, &v, out, NULL) == 0);
    CHECK(out[0] == 0x00 && out[1] == 0xF8 && out[2] == 0xE0 && out[3] == 0x07);
    CHECK(out[4] == 0xE4 && out[5] == 0xFF && out[6] == 0x00 && out[7] == 0x1B);
    /* 3 colores (c0 = 0x0000 ≤ c1 = 0xF800) con el índice 3 en el texel (0,0) → la textura entera a RGBA8 como GX: medio (127,0,0) con A = 0 */
    memset(d, 0, sizeof d);
    d[2] = 0xF8, d[4] = 0xC0;
    g.fmt = 0xE, g.ancho = 4, g.alto = 4;
    CHECK(gxtex_describir(&g, &compacto, &v) == 0 && v.fmt == GXTEX_RGBA8 && v.nivel[0].paso == 16);
    CHECK(gxtex_convertir(&g, &compacto, &v, out, NULL) == 0 && out[0] == 127 && out[1] == 0 && out[2] == 0 && out[3] == 0);
    CHECK(out[4] == 0 && out[7] == 0xFF); /* (1,0): índice 0 = c0 negro opaco */
    /* el mismo bloque en una textura de 2×2: el índice 3 cae en el texel (3,0), fuera → no cuenta: BC1 */
    d[4] = 0x03;
    g.ancho = 2, g.alto = 2;
    CHECK(gxtex_describir(&g, &compacto, &v) == 0 && v.fmt == GXTEX_BC1);
    /* C4 → P4 2×1 con el nibble bajo primero, TLUT RGB565 de 2 entradas (el resto, 0x0000 → negro opaco) */
    memset(d, 0, sizeof d);
    d[0] = 0x10;
    {
        uint8_t tl[4] = {0xF8, 0x00, 0x07, 0xE0};
        g.fmt = 0x8, g.ancho = 2, g.alto = 1, g.tlut = tl, g.tlut_entradas = 2, g.tlut_fmt = 1;
        CHECK(gxtex_describir(&g, &compacto, &v) == 0 && v.fmt == GXTEX_P4 && v.n_paleta == 16);
        CHECK(gxtex_convertir(&g, &compacto, &v, out, pal) == 0 && out[0] == 0x01);
        CHECK(pal[0] == 0xFF && pal[1] == 0 && pal[2] == 0 && pal[3] == 0xFF && pal[4] == 0 && pal[5] == 0xFF && pal[6] == 0);
        CHECK(pal[8] == 0 && pal[11] == 0xFF && v.fuera_tlut == 14);
    }
    /* errores */
    g.fmt = 0x7;
    CHECK(gxtex_describir(&g, NULL, &v) == GXTEX_ERR_FORMATO);
    g.fmt = 0x6, g.bytes = 10;
    CHECK(gxtex_describir(&g, NULL, &v) == GXTEX_ERR_DATOS);
    g.bytes = 64, g.ancho = 0;
    CHECK(gxtex_describir(&g, NULL, &v) == GXTEX_ERR_TAM);
}

/* ---- gxestado_tex_desc y gxtex_entrada_mapa ---- */
static uint8_t RAM[1u << 20];
static GxMemView MEM = {RAM, sizeof RAM};

static void poner_mapa(GxRegFile* r, unsigned m, uint32_t fmt, uint32_t w, uint32_t h, uint32_t fis, uint32_t minf, uint32_t maxlod,
                       uint32_t minlod) {
    uint32_t b = gxestado_bp_mapa(m);
    r->bp[b] = minf << 5;
    r->bp[b + 4] = (maxlod << 8) | minlod;
    r->bp[b + 8] = (w - 1u) | ((h - 1u) << 10) | (fmt << 20);
    r->bp[b + 0x14] = fis >> 5;
}

static void prueba_desc(void) {
    static GxEstado es;
    GxRegFile r;
    GxEstTex t;
    gxestado_iniciar(&es);
    gxestado_mem(&es, &MEM);
    memset(&r, 0, sizeof r);
    /* 64×32 RGBA8, LIN_MIP_LIN (6), max_lod 255 → recorte a 16·6 = 96 (7 niveles: 64..1) */
    poner_mapa(&r, 0, 0x6, 64, 32, 0x1000, 6, 255, 200);
    gxestado_tex_desc(&es, &r, 0, &t);
    CHECK(t.filtro_mip == 1 && t.mip == 1 && t.max_lod == 96 && t.niveles == 7 && t.fuera == 0 && t.p == RAM + 0x1000);
    CHECK(t.tam == gxestado_tam_textura(0x6, 64, 32, 7));
    /* sin mips (LINEAR = 4): un nivel, max_lod 0 */
    poner_mapa(&r, 1, 0x6, 64, 32, 0x1000, 4, 255, 0);
    gxestado_tex_desc(&es, &r, 1, &t);
    CHECK(t.filtro_mip == 0 && t.mip == 0 && t.niveles == 1 && t.max_lod == 0);
    /* NEAR_MIP_NEAR (1) con max_lod 2,5 niveles → 3 niveles (32/16 + 1) */
    poner_mapa(&r, 5, 0x1, 16, 16, 0x2000, 1, 40, 0);
    gxestado_tex_desc(&es, &r, 5, &t);
    CHECK(t.bp == 0xA1 && t.mip == 1 && t.max_lod == 40 && t.niveles == 3);
    /* los mips no caben (al final de la RAM): sin mips, fuera = 1, el nivel 0 sí */
    poner_mapa(&r, 2, 0x6, 64, 64, (uint32_t)sizeof RAM - 64u * 64u * 4u, 2, 96, 0);
    gxestado_tex_desc(&es, &r, 2, &t);
    CHECK(t.filtro_mip == 1 && t.mip == 0 && t.niveles == 1 && t.fuera == 1 && t.p != NULL && t.max_lod == 96);
    /* ni el nivel 0 cabe; con filtro sin mips de un nivel: mip se queda (como gxtrad) */
    poner_mapa(&r, 3, 0x6, 64, 64, (uint32_t)sizeof RAM - 64u, 5, 0, 0);
    gxestado_tex_desc(&es, &r, 3, &t);
    CHECK(t.filtro_mip == 1 && t.mip == 1 && t.niveles == 1 && t.fuera == 1 && t.p == NULL);
    /* formato que no es de textura */
    poner_mapa(&r, 4, 0x7, 8, 8, 0x1000, 0, 0, 0);
    gxestado_tex_desc(&es, &r, 4, &t);
    CHECK(t.tam == 0 && t.p == NULL && t.fuera == 1);
    gxestado_cerrar(&es);
}

static int n_subidas, n_liberadas;
static int cb_subir(void* ud, GxTexVita* t) {
    (void)ud;
    n_subidas++;
    t->gpu = (void*)t;
    return 0;
}
static void cb_liberar(void* ud, GxTexVita* t) {
    (void)ud;
    CHECK(t->gpu != NULL);
    n_liberadas++;
}

static void prueba_cache(void) {
    static uint8_t d[4][64 * 64 * 4];
    GxTexCache c;
    GxTexCacheCfg cfg;
    GxTexGx g;
    GxTexClave k[4];
    const GxTexVita *t, *t2;
    uint32_t i;
    for (i = 0; i < sizeof d; i++) (&d[0][0])[i] = (uint8_t)azar();
    memset(&g, 0, sizeof g);
    g.fmt = 0x6, g.ancho = 64, g.alto = 64, g.niveles = 1, g.bytes = sizeof d[0];
    memset(&cfg, 0, sizeof cfg);
    cfg.tope_kb = 40; /* cabe 2 de 16 KiB y algo */
    cfg.cb_subir = cb_subir, cfg.cb_liberar = cb_liberar;
    gxtex_cache_iniciar(&c, &cfg);
    memset(k, 0, sizeof k);
    for (i = 0; i < 4; i++) k[i].tex_id = i + 1, k[i].tex_ver = 100 + i;
    gxtex_cache_frame(&c);
    g.datos = d[0];
    t = gxtex_cache_textura(&c, &k[0], &g);
    CHECK(t != NULL && t->datos != NULL && ((uintptr_t)t->datos & 15u) == 0 && c.st.fallos == 1 && n_subidas == 1);
    t2 = gxtex_cache_textura(&c, &k[0], &g);
    CHECK(t2 == t && c.st.aciertos == 1 && c.st.conversiones == 1);
    /* otra versión = otra entrada */
    k[1] = k[0], k[1].tex_ver++;
    g.datos = d[1];
    CHECK(gxtex_cache_textura(&c, &k[1], &g) != NULL && c.st.conversiones == 2);
    /* una tercera en el mismo frame: se pasa del tope (todo es del frame) */
    k[2].tex_id = 7;
    g.datos = d[2];
    CHECK(gxtex_cache_textura(&c, &k[2], &g) != NULL && c.st.sobre_tope == 1 && c.st.entradas == 3 && c.st.expulsiones == 0);
    /* frame nuevo: usar la 0; meter la 3 → expulsa la menos usada que no es de este frame (la 1, luego la 2) */
    gxtex_cache_frame(&c);
    g.datos = d[0];
    CHECK(gxtex_cache_textura(&c, &k[0], &g) == t);
    k[3].tex_id = 9;
    g.datos = d[3];
    CHECK(gxtex_cache_textura(&c, &k[3], &g) != NULL);
    CHECK(c.st.expulsiones == 2 && c.st.entradas == 2 && n_liberadas == 2);
    CHECK(gxtex_cache_textura(&c, &k[0], &g) == t); /* sigue viva */
    CHECK(c.st.kb_pico >= 48 && c.st.kb_vivos == 32);
    /* TLUT en la clave: misma textura con otra versión de TLUT = otra conversión */
    {
        GxTexClave kp = k[0];
        uint32_t conv = c.st.conversiones;
        kp.tlut_id = 3, kp.tlut_ver = 1;
        g.datos = d[0];
        CHECK(gxtex_cache_textura(&c, &kp, &g) != NULL && c.st.conversiones == conv + 1u);
        kp.tlut_ver = 2;
        CHECK(gxtex_cache_textura(&c, &kp, &g) != NULL && c.st.conversiones == conv + 2u);
    }
    /* entrada inválida: NULL y error */
    g.fmt = 0x7;
    k[2].tex_id = 50;
    CHECK(gxtex_cache_textura(&c, &k[2], &g) == NULL && c.st.errores == 1);
    g.fmt = 0x6;
    gxtex_cache_vaciar(&c);
    CHECK(c.st.entradas == 0 && c.st.kb_vivos == 0 && n_liberadas == n_subidas);
    /* muchas entradas (la tabla crece y los huecos se reciclan) con un tope que obliga a expulsar en cada frame */
    for (i = 0; i < 3000; i++) {
        GxTexClave kk;
        GxTexGx gg = g;
        memset(&kk, 0, sizeof kk);
        gg.ancho = gg.alto = 4, gg.bytes = 64;
        kk.tex_id = i % 700u + 1u, kk.tex_ver = i / 700u;
        if (i % 50u == 0) gxtex_cache_frame(&c);
        CHECK(gxtex_cache_textura(&c, &kk, &gg) != NULL);
    }
    CHECK(c.st.kb_vivos <= 40 + 4);
    gxtex_cache_cerrar(&c);
    CHECK(n_liberadas == n_subidas);
    /* soltar_datos: tras subir, sin copia en la CPU */
    cfg.soltar_datos = 1, cfg.tope_kb = 0;
    gxtex_cache_iniciar(&c, &cfg);
    gxtex_cache_frame(&c);
    g.datos = d[0];
    t = gxtex_cache_textura(&c, &k[0], &g);
    CHECK(t != NULL && t->datos == NULL && t->gpu != NULL && c.st.kb_vivos == 16);
    gxtex_cache_cerrar(&c);
    /* el contador de CMPR que cae a RGBA8 (índice 3 en 3 colores) */
    {
        static uint8_t cm[32];
        GxTexGx gc;
        GxTexClave kc;
        memset(&gc, 0, sizeof gc), memset(&kc, 0, sizeof kc);
        gc.fmt = 0xE, gc.ancho = gc.alto = 4, gc.niveles = 1, gc.datos = cm, gc.bytes = 32;
        cm[2] = 0xF8, cm[4] = 0xC0;
        gxtex_cache_iniciar(&c, NULL);
        gxtex_cache_frame(&c);
        kc.tex_id = 1;
        t = gxtex_cache_textura(&c, &kc, &gc);
        CHECK(t != NULL && t->fmt == GXTEX_RGBA8 && c.st.cmpr_rgba8 == 1);
        cm[0] = 0xFF, kc.tex_id = 2; /* c0 > c1: 4 colores → BC1, no cuenta */
        t = gxtex_cache_textura(&c, &kc, &gc);
        CHECK(t != NULL && t->fmt == GXTEX_BC1 && c.st.cmpr_rgba8 == 1);
        gxtex_cache_cerrar(&c);
    }
}

static void prueba_entrada(void) {
    static GxEstado es;
    GxRegFile r;
    GxTexGx g;
    GxTexClave k, k2;
    uint32_t i, b;
    gxestado_iniciar(&es);
    for (i = 0; i < sizeof RAM; i++) RAM[i] = (uint8_t)azar();
    gxestado_mem(&es, &MEM);
    es.frame = 1;
    memset(&r, 0, sizeof r);
    /* C8 16×4 en 0x4000 con la TLUT en la ranura 16 (TMEM 0x300), RGB5A3, 256 entradas en 0x8000 */
    poner_mapa(&r, 0, 0x9, 16, 4, 0x4000, 4, 0, 0);
    b = gxestado_bp_mapa(0);
    r.bp[b + 0x18] = 0x300u | (2u << 10);
    es.tlut[16].dir = 0x8000, es.tlut[16].entradas = 256, es.tlut[16].cargada = 1;
    CHECK(gxtex_entrada_mapa(&es, &r, 0, &g, &k) == 0);
    CHECK(g.fmt == 0x9 && g.ancho == 16 && g.alto == 4 && g.niveles == 1 && g.datos == RAM + 0x4000 && g.tlut == RAM + 0x8000);
    CHECK(g.tlut_entradas == 256 && g.tlut_fmt == 2 && k.tex_id != 0 && k.tlut_id != 0 && k.tex_id != k.tlut_id);
    CHECK(es.tlut[16].fmt == 2);
    /* el mismo frame: la misma clave (la versión se calcula una vez por frame) */
    RAM[0x4000] ^= 0xFF;
    CHECK(gxtex_entrada_mapa(&es, &r, 0, &g, &k2) == 0 && memcmp(&k, &k2, sizeof k) == 0);
    /* frame nuevo: versión nueva de la textura; la TLUT igual */
    es.frame = 2;
    CHECK(gxtex_entrada_mapa(&es, &r, 0, &g, &k2) == 0 && k2.tex_id == k.tex_id && k2.tex_ver != k.tex_ver && k2.tlut_ver == k.tlut_ver);
    /* frame nuevo con la TLUT cambiada */
    es.frame = 3, RAM[0x8001] ^= 0x55, k = k2;
    CHECK(gxtex_entrada_mapa(&es, &r, 0, &g, &k2) == 0 && k2.tex_ver == k.tex_ver && k2.tlut_ver != k.tlut_ver);
    /* otro formato de paleta = otra id de textura */
    r.bp[b + 0x18] = 0x300u | (1u << 10);
    CHECK(gxtex_entrada_mapa(&es, &r, 0, &g, &k2) == 0 && k2.tex_id != k.tex_id && g.tlut_fmt == 1);
    /* TLUT sin cargar: sin TLUT (clave tlut 0) */
    es.tlut[16].cargada = 0;
    CHECK(gxtex_entrada_mapa(&es, &r, 0, &g, &k2) == 0 && g.tlut == NULL && k2.tlut_id == 0);
    /* fuera de la RAM: -1 */
    poner_mapa(&r, 1, 0x6, 64, 64, (uint32_t)sizeof RAM - 16u, 4, 0, 0);
    CHECK(gxtex_entrada_mapa(&es, &r, 1, &g, &k2) == -1);
    /* mapas usados: etapa 0 con el mapa 2, etapa 1 sin textura, una indirecta con el mapa 5 */
    memset(&r, 0, sizeof r);
    r.bp[0x00] = (1u << 10) | (1u << 16);
    r.bp[0x28] = 0x40u | 2u;
    r.bp[0x27] = 5u;
    CHECK(gxtex_mapas_usados(&r) == ((1u << 2) | (1u << 5)));
    /* RKO (28/11/26 03:07) — T9.9b (R): la etapa IMPAR con textura (bits 12-18 de la TREF), la segunda indirecta (bits 6-8 de BP 0x27) y lo que
     * queda fuera de ntev/nbmp (lo de arriba no distingue «etapa impar = la par» ni «ntev sin + 1»: la etapa 1 iba sin textura) */
    r.bp[0x00] = (1u << 10) | (2u << 16);     /* 2 etapas del TEV, 2 indirectas */
    r.bp[0x28] = (0x40u | 2u) | ((0x40u | 6u) << 12);
    r.bp[0x29] = 0x40u | 7u;                  /* etapa 2: fuera (ntev = 2) */
    r.bp[0x27] = 5u | (3u << 6) | (1u << 12); /* indirectas 0 y 1 (mapas 5 y 3); la 2, fuera (nbmp = 2) */
    CHECK(gxtex_mapas_usados(&r) == ((1u << 2) | (1u << 6) | (1u << 5) | (1u << 3)));
    gxestado_cerrar(&es);
}

/* ---- --dff: todas las texturas que usan los dibujos de una .dff frente a la referencia ---- */
typedef struct Dffx {
    unsigned sucias;
    long texturas, malas;
    GxTexCache* c;
} Dffx;
static int vis_dff(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* cm, const GxEstOrden* o) {
    Dffx* x = (Dffx*)ud;
    unsigned m, usar;
    (void)o;
    if (cm->tipo != GXDEC_DIBUJO) return 0;
    {
        unsigned pend = gxestado_tex_pendientes(es);
        int re;
        for (m = 0; m < 8; m++)
            if (pend & (1u << m)) (void)gxestado_tex_tlut(es, r, m, &re);
        x->sucias |= pend;
    }
    usar = x->sucias & gxtex_mapas_usados(r);
    x->sucias &= ~usar;
    for (m = 0; m < 8; m++)
        if (usar & (1u << m)) {
            GxTexGx g;
            GxTexClave k;
            uint32_t antes = x->c->st.conversiones;
            if (gxtex_entrada_mapa(es, r, m, &g, &k) != 0) continue;
            if (gxtex_cache_textura(x->c, &k, &g) != NULL && x->c->st.conversiones != antes) { /* recién convertida: frente a la referencia */
                x->texturas++;
                x->malas += comparar(&g, &x->c->cfg.opc, "dff");
            }
        }
    return 0;
}

static int prueba_dff(const char* ruta, uint32_t max_frames) {
    static Dff d;
    static GxEstado es;
    GxTexCache c;
    DffRepro rp;
    GxRegFile ref;
    Dffx x;
    uint32_t f, n, ne;
    const uint8_t* fifo;
    uint8_t* est;
    if (dff_abrir(&d, ruta) != DFF_OK) return 77;
    dff_repro_iniciar(&rp, &d, 1);
    rp.texturas_antes = 1;
    dff_estado_regfile(&d, &ref);
    ne = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(ne + 1u);
    dff_estado_fifo(&d, DFF_ESTADO_TLUT, est, ne);
    gxestado_iniciar(&es);
    gxestado_restaurar_registro(&es, &ref);
    gxtex_cache_iniciar(&c, NULL);
    memset(&x, 0, sizeof x);
    x.c = &c;
    dff_repro_frame(&rp, 0);
    gxtex_cache_frame(&c);
    gxestado_frame(&es, est, ne, &rp.mem, vis_dff, &x);
    for (f = 0; f < d.n_frames && f < max_frames; f++) {
        dff_repro_frame_entero(&rp, f, &fifo, &n);
        gxtex_cache_frame(&c);
        gxestado_frame(&es, fifo, n, &rp.mem, vis_dff, &x);
    }
    printf("dff %s: %u frames, %ld texturas convertidas comparadas, %ld mal; caché: %llu pedidas, %llu aciertos, pico %u KiB\n", ruta,
           f, x.texturas, x.malas, (unsigned long long)c.st.acum_pedidas, (unsigned long long)c.st.acum_aciertos, c.st.kb_pico);
    gxtex_cache_cerrar(&c);
    gxestado_cerrar(&es);
    free(est);
    return x.malas ? 1 : 0;
}

/* RKO (04/12/26 09:58) — T9.13a (B): la memo de versiones = el camino de siempre (sección 5 de la cabecera) */
static void prueba_memo(void) {
    static const uint8_t MODOS[5] = {GXTEX_VER_MEMO, GXTEX_VER_MEMO_LIBC, GXTEX_VER_LOTE, GXTEX_VER_SUMA, GXTEX_VER_SUMA_LOTE}; /* por nombre */
    static GxEstado es, es2;
    static const uint32_t ZONA[4][2] = {{0x1000, 81}, {0x10000, 21848}, {0x4000, 64}, {0x8000, 512}}; /* I8 9×9, RGBA8 64×64 con 7 niveles, C8, TLUT */
    GxRegFile r;
    GxTexCache c;
    GxTexCacheCfg cfg;
    GxTexGx g, g2;
    GxTexClave k, k2;
    uint32_t mo, f, m, i, b, deshacer = 0, deshacer_v = 0, ig = 0, lote = 0, atajo = 0;
    /* RKO (04/12/26 11:19) — T9.13a (B): el defecto según la plataforma (decisión del usuario: fuera de la Vita, la memo exacta en el dibujo) */
    gxtex_cache_iniciar(&c, NULL);
    CHECK(c.cfg.ver_modo == GXTEX_VER_DEF);
    gxtex_cache_cerrar(&c);
#ifdef __vita__
    CHECK(GXTEX_VER_DEF == GXTEX_VER_SUMA_LOTE);
#else
    CHECK(GXTEX_VER_DEF == GXTEX_VER_MEMO);
#endif
    for (mo = 0; mo < 5; mo++) {
        for (i = 0; i < sizeof RAM; i++) RAM[i] = (uint8_t)azar();
        gxestado_iniciar(&es), gxestado_iniciar(&es2);
        gxestado_mem(&es, &MEM), gxestado_mem(&es2, &MEM);
        memset(&cfg, 0, sizeof cfg);
        cfg.ver_modo = MODOS[mo];
        gxtex_cache_iniciar(&c, &cfg);
        memset(&r, 0, sizeof r);
        poner_mapa(&r, 0, 0x1, 9, 9, 0x1000, 4, 0, 0);
        poner_mapa(&r, 1, 0x6, 64, 64, 0x10000, 5, 6u * 16u, 0);
        poner_mapa(&r, 2, 0x9, 16, 4, 0x4000, 4, 0, 0);
        b = gxestado_bp_mapa(2);
        r.bp[b + 0x18] = 0x300u | (2u << 10);
        for (f = 1; f <= 300; f++) {
            if (f == 10 || f == 150) { /* el GxEstado de nuevo en la misma dirección, la caché viva (ids otra vez desde 1) */
                gxestado_cerrar(&es), gxestado_cerrar(&es2);
                gxestado_iniciar(&es), gxestado_iniciar(&es2);
                gxestado_mem(&es, &MEM), gxestado_mem(&es2, &MEM);
                if (f == 10) { /* 100 claves antes que las de siempre: la tabla de ids (256, probablemente en la misma dirección) las tiene en
                                  otras ranuras y lo que apuntaba el atajo es ahora de otra clave */
                    uint32_t cl[GXESTADO_NCLAVE] = {0}, j;
                    for (j = 0; j < 100; j++) cl[0] = 3, cl[1] = 0x7000000u + j, (void)gxestado_id(&es, cl), (void)gxestado_id(&es2, cl);
                }
            }
            if (f % 40 == 20) { /* la tabla de ids crece (las mismas claves en los dos) */
                uint32_t cl[GXESTADO_NCLAVE] = {0}, j;
                for (j = 0; j < 200; j++) cl[0] = 3, cl[1] = f * 1000u + j, (void)gxestado_id(&es, cl), (void)gxestado_id(&es2, cl);
            }
            es.tlut[16].dir = es2.tlut[16].dir = 0x8000, es.tlut[16].entradas = es2.tlut[16].entradas = 256;
            es.tlut[16].cargada = es2.tlut[16].cargada = 1;
            es.frame = es2.frame = f;
            if (deshacer) RAM[deshacer] = (uint8_t)deshacer_v, deshacer = 0; /* el cambio del frame anterior vuelve */
            switch (azar() % 8u) {
            case 0: break;
            case 1: {
                const uint32_t* z = ZONA[azar() % 4u];
                RAM[z[0] + azar() % z[1]] ^= (uint8_t)(1u + azar() % 255u);
                break;
            }
            case 2: RAM[ZONA[azar() % 4u][0]] ^= 0x80; break;
            case 3: {
                const uint32_t* z = ZONA[azar() % 4u];
                RAM[z[0] + z[1] - 1u] ^= 0x01;
                break;
            }
            case 4: {
                const uint32_t* z = ZONA[azar() % 4u];
                deshacer = z[0] + azar() % z[1], deshacer_v = RAM[deshacer], RAM[deshacer] ^= 0x10;
                break;
            }
            case 6: { /* RKO (04/12/26 10:22) — T9.13a (B): el bit 31 de dos palabras del mismo carril (a 64 bytes): sin el xorshift de la suma, se cancela */
                uint32_t o = 0x10000u + 4u * (azar() % 1000u);
                RAM[o + 3u] ^= 0x80, RAM[o + 64u + 3u] ^= 0x80;
                break;
            }
            case 5: { /* dos palabras del mismo carril de la suma (a 64 bytes) intercambiadas: una suma sin pesos no lo ve */
                uint32_t o = 0x10000u + 4u * (azar() % 1024u), t;
                memcpy(&t, RAM + o, 4), memcpy(RAM + o, RAM + o + 64u, 4), memcpy(RAM + o + 64u, &t, 4);
                break;
            }
            default: RAM[0x10000 + 16384u + azar() % 5464u] ^= 0x04; break; /* un mip */
            }
            gxtex_cache_frame(&c);
            gxtex_cache_validar(&c);
            for (m = 0; m < 3; m++) {
                int a = gxtex_entrada_mapa_c(&c, &es, &r, m, &g, &k), a2 = gxtex_entrada_mapa(&es2, &r, m, &g2, &k2);
                CHECK(a == 0 && a2 == 0);
                if (a != 0 || a2 != 0) continue;
                CHECK(memcmp(&k, &k2, sizeof k) == 0 && memcmp(&g, &g2, sizeof g) == 0);
                CHECK(k.tex_ver == gxestado_hash(g.datos, g.bytes));
                if (g.tlut) CHECK(k.tlut_ver == gxestado_hash(g.tlut, 2u * g.tlut_entradas));
                (void)gxtex_cache_textura(&c, &k, &g);
                /* dos veces en el mismo frame: lo mismo */
                CHECK(gxtex_entrada_mapa_c(&c, &es, &r, m, &g, &k2) == 0 && memcmp(&k, &k2, sizeof k) == 0);
            }
            CHECK(es.st.bytes_hash == es2.st.bytes_hash);
            ig += c.st.memo_iguales, lote += c.st.lote_usadas, atajo += c.st.ids_atajo;
        }
        gxtex_cache_cerrar(&c);
        gxestado_cerrar(&es), gxestado_cerrar(&es2);
    }
    CHECK(ig > 300 && lote > 100 && atajo > 1000); /* la memo, el lote y el atajo se usaron de verdad */
    printf("test_gxtex: memo %u iguales, lote %u, atajo %u\n", ig, lote, atajo);
}

int main(int argc, char** argv) {
    int i, rc = 0;
    uint32_t frames = 0xFFFFFFFFu;
    const char* dff = NULL;
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--dff") == 0 && i + 1 < argc) dff = argv[++i];
        else if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc) frames = (uint32_t)atoi(argv[++i]);
    }
    if (dff != NULL) {
        rc = prueba_dff(dff, frames);
        if (rc == 77) printf("sin %s: 77\n", dff);
        return rc != 0 ? rc : fallos ? 1 : 0;
    }
    prueba_mano();
    prueba_desc();
    prueba_cache();
    prueba_entrada();
    prueba_memo(); /* RKO (04/12/26 09:58) — T9.13a (B) */
    prueba_formatos();
    printf("test_gxtex: %ld niveles y %ld texeles frente a la referencia; %d fallos\n", comparados, texeles, fallos);
    return fallos ? 1 : 0;
}
