/* RKO (28/11/26 02:17) — T9.9b (B): gxtex_red, la RED DE TEXTURAS de T9.9b (build/t99b/REGLAS.md, «Validación»): cada textura que el backend de la
 * Vita pediría en las .dff (cada mapa pendiente en cada dibujo, como emitir_texobj de gxtrad), con la entrada calculada aquí desde el registro
 * (comparada campo a campo con gxtex_entrada_mapa de A), convertida por gxtex (A) y comparada TEXEL A TEXEL, nivel a nivel, entre la
 * referencia de B desde GX (gxtex_ref.c, gxref_nivel) y el modelo del muestreo de la Vita sobre la salida de A (vref_nivel). No es un ctest
 * con .dff (son datos del juego: 77 sin ellas, como gxpaq_red); --sintetico sí.
 *
 *   gxtex_red [--modos m1,m2…] [--semilla S] [--lista FICH] [--volcado FICH] [--censo FICH] FICHERO.dff…
 *   gxtex_red --sintetico N [--semilla S]
 *
 * Modos con .dff (un GxEstado y una caché vivos por .dff y modo; el registro inicial del .dff y su FIFO de estado como un frame más; cada
 * frame entero con sus actualizaciones de golpe, dff_repro_frame_entero, como gxpaq_red):
 *   sincache  cada petición con gxtex_describir + gxtex_convertir (fría pura: todo se convierte)
 *   normal    dos pasadas con la caché viva (gxtex_cache_*): «fria» (empieza vacía) y «caliente» (la segunda; la RAM se rehace desde el
 *             frame 0 y el registro vuelve al inicial)
 *   estres    una pasada con la caché y MUTACIONES entre frames en la RAM del reproductor y en una copia de la FIFO del frame (las ven igual
 *             gxtex y la referencia): T1 un byte de una textura pedida en el frame anterior; T2 un byte de una TLUT pedida; T3 el formato de
 *             un image0 (BP 0x88-0x8B/0xA8-0xAB de la FIFO) a otro de igual o menos bits por texel (no lee más allá); T4 su ancho o alto (a
 *             menos); T5 max_lod de un mode1 (BP 0x84../0xA4..: los niveles); T6 el formato de TLUT de un BP 0x98../0xB8.. La caché tiene
 *             que convertir de nuevo lo que cambió.
 *   tope      la pasada con la caché a 64 KiB (expulsión LRU continua)
 *   alin1     la pasada con opc = {alin_texeles 1, alin_nivel 1, p4_alto_primero 1} (la otra disposición y el otro nibble de P4)
 * RKO (04/12/26 09:56) — T9.13a (B): las versiones salen ahora de gxtex_entrada_mapa_c con la memo de la caché (GxTexCacheCfg.ver_modo; 0 por defecto, el
 * camino del backend) y gxtex_cache_validar tras cada gxtex_cache_frame; CADA petición compara sus versiones con gxestado_hash de los bytes de
 * hoy (ver_dif, 7.º número de «mal»: la memo = el hash, petición a petición). Modos con un dígito detrás = el modo con ese ver_modo: normal4 y
 * estres4 (lote; van en los de por defecto), estres1 (el hash), estres5/estres6 (suma: no exacta como la copia), estres3 (la ABLACIÓN: un
 * mutante, tiene que salir mal).
 * RKO (04/12/26 10:22) — T9.13a (B): numeración nueva de gxtex.h (decisión del usuario 10:16): sin dígito = 0 = la SUMA EN LOTE (por defecto en la Vita;
 * con ella ver_dif = colisiones de la suma: «la versión cambia cuando cambian los bytes»); 4 = memo en lote exacta (normal4, estres4, por
 * defecto también); 6 = memo en el dibujo; 5 = suma en el dibujo; 1 = el hash; 3 = la ablación (mutante).
 * Por petición: (1) la entrada propia (formato, tamaño, niveles con la semántica de HEAD: filtro 1/2/5/6, min(max_lod/16 + 1, 1 + log2
 * (máx)), sin mips si no caben; física; TLUT de la ranura del mapa de gxestado) = la de A; (2) el formato destino del contrato (AVISOS 02:09
 * y 02:12, con las DECISIONES DEL USUARIO de 08:31: 565/5A3 → RGBA8; CMPR con índice 3 en un bloque de 3 colores → RGBA8 entera) y el descriptor (niveles, tamaños, paso, alineaciones, relleno a 0, bytes de GX); (3) por nivel, RGBA8 de la referencia (REPLICA;
 * CMPR con la fórmula BC1) = RGBA8 del modelo, texel a texel; en CMPR, además, la igualdad SIMBÓLICA (c0, c1, índice) y la diferencia con lo
 * que muestrea GX por clase (d_a índices 2/3 con c0 > c1; d_b índice 3 con c0 ≤ c1; d_c índice 2 con c0 ≤ c1; otro = 0) con la mayor
 * diferencia de canal de cada clase; (4) d_unorm: texeles cuyo modelo cambia con la conversión EXACTA (los 14 códigos de 5/6 bits). Lo ya
 * verificado no se repite: memo de (entrada de GX → salida de A) por dos hashes de 64 bits de cada lado (la caché que devuelve algo viejo da
 * otra salida para la misma entrada y se vuelve a comparar entero).
 * Salida (stdout, TSV): una línea por (modo, dff, pasada); por stderr, la primera diferencia de cada (modo, dff). --volcado: el volcado
 * acordado (AVISOS 02:09): T por textura distinta (tex_id, tex_ver, tlut_id, tlut_ver) por pasada, N por nivel, R al final. --censo: una
 * línea por textura distinta por contenido de la pasada sin caché (para el censo del corpus). Código: 0 todo igual; 1 alguna diferencia. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxdec.h"
#include "gxestado.h"
#include "gxtex.h"
#include "gxtex_ref.h"

/* ---- azar (semilla fija) ---- */
static uint64_t g_s = 0x9E3779B97F4A7C15ull;
static uint32_t az(void) {
    g_s = g_s * 6364136223846793005ull + 1442695040888963407ull;
    return (uint32_t)(g_s >> 33);
}
static uint32_t azn(uint32_t n) { return n ? az() % n : 0; }

/* ---- hashes ---- */
static uint64_t fnv(uint64_t h, const uint8_t* p, uint64_t n) {
    uint64_t i;
    for (i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001b3ull;
    return h;
}
static uint64_t mezcla(uint64_t h, const uint8_t* p, uint64_t n) { /* otro hash, independiente de FNV (xorshift-multiplicativo por bytes) */
    uint64_t i;
    for (i = 0; i < n; i++) {
        h += p[i] + 0x9E3779B97F4A7C15ull;
        h ^= h >> 29, h *= 0xBF58476D1CE4E5B9ull, h ^= h >> 32;
    }
    return h;
}
typedef struct H2 {
    uint64_t a, b;
} H2;
static void h2(H2* h, const void* p, uint64_t n) { h->a = fnv(h->a, (const uint8_t*)p, n), h->b = mezcla(h->b, (const uint8_t*)p, n); }
static void h2_ini(H2* h) { h->a = 0xcbf29ce484222325ull, h->b = 0x12345678ABCDEFull; }
static void h2_u32(H2* h, uint32_t v) {
    uint8_t b[4] = {(uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24)};
    h2(h, b, 4);
}

/* ---- la entrada propia (desde el registro; semántica de HEAD, gxtrad.c emitir_texobj de T7.5 R2, y el SDK) ---- */
typedef struct Ent {
    uint32_t fmt, w, h, niv, fis;
    const uint8_t* p;
    uint64_t tam;
    uint32_t tfmt, tn, tfis;
    const uint8_t* tp;
    int ranura;
} Ent;
static int ranura_propia(uint32_t tl) { /* las regiones por defecto del SDK (GXInit.c): 0x200 + 16·i → i, 0x300 + 64·j → 16 + j */
    uint32_t o = tl & 0x3FFu;
    if (o >= 0x200 && o < 0x300 && (o - 0x200) % 16 == 0) return (int)((o - 0x200) / 16);
    if (o >= 0x300 && (o - 0x300) % 64 == 0) return 16 + (int)((o - 0x300) / 64);
    return -1;
}
static int mi_entrada(const GxEstado* es, const GxRegFile* r, unsigned m, Ent* e) {
    const uint32_t b = m < 4 ? 0x80u + m : 0xA0u + (m - 4u);
    const uint32_t mode0 = r->bp[b], mode1 = r->bp[b + 4], img0 = r->bp[b + 8], img3 = r->bp[b + 0x14], tl = r->bp[b + 0x18];
    uint32_t minf = (mode0 >> 5) & 7u;
    memset(e, 0, sizeof *e);
    e->w = (img0 & 0x3FFu) + 1u, e->h = ((img0 >> 10) & 0x3FFu) + 1u, e->fmt = (img0 >> 20) & 0xFu, e->fis = (img3 & 0x1FFFFFu) << 5;
    e->ranura = -1;
    if (gxref_tesela(e->fmt, NULL, NULL) == 0) return -1;
    e->niv = 1;
    if (minf == 1 || minf == 2 || minf == 5 || minf == 6) {
        uint32_t lim = 1, d = e->w > e->h ? e->w : e->h;
        while ((d >>= 1) != 0) lim++;
        e->niv = ((mode1 >> 8) & 0xFFu) / 16u + 1u;
        if (e->niv > lim) e->niv = lim;
    }
    e->tam = gxref_desp_nivel(e->fmt, e->w, e->h, e->niv);
    e->p = gxdec_host(&es->dec.mem, e->fis, (uint32_t)e->tam);
    if (e->p == NULL && e->niv > 1) {
        e->niv = 1, e->tam = gxref_desp_nivel(e->fmt, e->w, e->h, 1);
        e->p = gxdec_host(&es->dec.mem, e->fis, (uint32_t)e->tam);
    }
    if (e->p == NULL) return -1;
    if (gxref_es_ci(e->fmt)) {
        e->tfmt = (tl >> 10) & 3u;
        e->ranura = ranura_propia(tl);
        if (e->ranura >= 0 && es->tlut[e->ranura].cargada) {
            e->tfis = es->tlut[e->ranura].dir, e->tn = es->tlut[e->ranura].entradas;
            e->tp = gxdec_host(&es->dec.mem, e->tfis, 2u * e->tn);
            if (e->tp == NULL) e->tn = 0;
        }
    }
    return 0;
}

/* ---- el contrato de formatos (AVISOS 02:09/02:12) ---- */
static uint32_t gxm_de(GxTexFmtV f) {
    switch (f) {
    case GXTEX_I8: return VREF_FMT_U8_RRRR;
    case GXTEX_IA8: return VREF_FMT_A8L8;
    case GXTEX_565: return VREF_FMT_U5U6U5_RGB;
    case GXTEX_1555: return VREF_FMT_U1U5U5U5_ARGB;
    case GXTEX_RGBA8: return VREF_FMT_U8U8U8U8_ABGR;
    case GXTEX_BC1: return VREF_FMT_UBC1_ABGR;
    case GXTEX_P4: return VREF_FMT_P4_ABGR;
    case GXTEX_P8: return VREF_FMT_P8_ABGR;
    default: return 0xFFFFFFFFu;
    }
}
static unsigned bpp_de(GxTexFmtV f) {
    switch (f) {
    case GXTEX_P4: case GXTEX_BC1: return 4;
    case GXTEX_I8: case GXTEX_P8: return 8;
    case GXTEX_IA8: case GXTEX_565: case GXTEX_1555: return 16;
    default: return 32;
    }
}
/* RKO (28/11/26 08:31) — T9.9b (B): decisión del usuario sobre CMPR (opción 2b de R). Regla propia de B: algún texel DENTRO de ancho×alto de algún
 * nivel cuyo bloque tiene c0 ≤ c1 (sin signo) y cuyo índice es 3 (la clase 3 de gxref_cmpr_clase: el medio con alfa 0 de GX). Los texeles del
 * relleno fuera de ancho×alto no se muestrean y no cuentan (como el «todo opaco» de RGB5A3). */
static int cmpr_con_transparente(const Ent* e) {
    unsigned n;
    for (n = 0; n < e->niv; n++) {
        const uint32_t wn = gxref_dim(e->w, n), hn = gxref_dim(e->h, n);
        const uint8_t* d = e->p + gxref_desp_nivel(e->fmt, e->w, e->h, n);
        uint32_t x, y;
        for (y = 0; y < hn; y++)
            for (x = 0; x < wn; x++)
                if (gxref_cmpr_clase(wn, d, x, y) == 3) return 1;
    }
    return 0;
}
static GxTexFmtV esperado(const Ent* e) {
    switch (e->fmt) {
    case GXREF_I4: case GXREF_I8: return GXTEX_I8;
    case GXREF_IA4: case GXREF_IA8: return GXTEX_IA8;
    /* DECISIÓN DEL USUARIO (orq, AVISOS 28/11/26 08:31): RGB565 y RGB5A3 → SIEMPRE RGBA8 (exacto: sin la diferencia unorm de U5U6U5/U1U5U5U5) */
    case GXREF_RGB565: case GXREF_RGB5A3: case GXREF_RGBA8: case GXREF_C14X2: return GXTEX_RGBA8;
    /* y CMPR → BC1 salvo si algún bloque de 3 colores (c0 ≤ c1) usa el índice 3: entonces la textura entera (todos los niveles) a RGBA8 como GX */
    case GXREF_CMPR: return cmpr_con_transparente(e) ? GXTEX_RGBA8 : GXTEX_BC1;
    case GXREF_C4: return GXTEX_P4;
    case GXREF_C8: return GXTEX_P8;
    default: return GXTEX_NINGUNO;
    }
}

/* ---- cuentas ---- */
typedef struct Cuentas {
    uint64_t frames, pedidas, nulas, verificadas, memo, niveles, texeles, difs, tex_dif, entrada_dif, nula_dif, desc_mal, fmt_mal, relleno_mal;
    uint64_t simb_dif, d_cl[4], d_unorm, fuera_ref, err_a, pal_mal, cmpr_rgba8;
    uint64_t ver_dif; /* RKO (04/12/26 09:56) — T9.13a (B): versiones de la memo ≠ gxestado_hash de los bytes de hoy */
    uint32_t max_cl[4];
    uint64_t mut[7];
    uint64_t por_fmt_tex[16], por_fmt_texeles[16];
    int dif_impresa;
} Cuentas;
static Cuentas C;
static const char* g_modo = "";
static const char* g_dff = "";
static const char* g_pasada = "";
static FILE* g_volc;
static FILE* g_censo;

static void primera(const char* fmt_txt, ...);
#include <stdarg.h>
static void primera(const char* fmt_txt, ...) {
    va_list ap;
    if (C.dif_impresa >= 3) return;
    C.dif_impresa++;
    fprintf(stderr, "DIF %s %s %s: ", g_modo, g_dff, g_pasada);
    va_start(ap, fmt_txt);
    vfprintf(stderr, fmt_txt, ap);
    va_end(ap);
    fputc('\n', stderr);
}

/* ---- memo de lo verificado: clave de GX → salida de A ---- */
typedef struct Memo {
    H2 gx, vi;
    uint8_t usado;
} Memo;
static Memo* g_memo;
static uint32_t g_nmemo, g_capmemo;
static Memo* memo_buscar(const H2* gx) {
    uint32_t i;
    if ((g_nmemo + 1) * 2 > g_capmemo) {
        Memo* v = g_memo;
        uint32_t c = g_capmemo, k;
        g_capmemo = c ? 2 * c : 4096;
        g_memo = (Memo*)calloc(g_capmemo, sizeof *g_memo);
        g_nmemo = 0;
        for (k = 0; k < c; k++)
            if (v[k].usado) *memo_buscar(&v[k].gx) = v[k];
        free(v);
    }
    i = (uint32_t)gx->a & (g_capmemo - 1);
    while (g_memo[i].usado && (g_memo[i].gx.a != gx->a || g_memo[i].gx.b != gx->b)) i = (i + 1) & (g_capmemo - 1);
    if (!g_memo[i].usado) g_memo[i].usado = 1, g_memo[i].gx = *gx, g_memo[i].vi.a = g_memo[i].vi.b = 0, g_nmemo++;
    return &g_memo[i];
}
static void memo_vaciar(void) {
    free(g_memo);
    g_memo = NULL, g_nmemo = g_capmemo = 0;
}

/* ---- la comparación de una textura ---- */
static uint8_t* g_r1;
static uint8_t* g_r2;
static uint8_t* g_r3;
static uint8_t* g_fu;
static void bufs(void) {
    if (g_r1 == NULL) {
        g_r1 = (uint8_t*)malloc(1024u * 1024u * 4u), g_r2 = (uint8_t*)malloc(1024u * 1024u * 4u);
        g_r3 = (uint8_t*)malloc(1024u * 1024u * 4u), g_fu = (uint8_t*)malloc(1024u * 1024u);
    }
}
static uint64_t fnv_rgba(const uint8_t* p, uint64_t n) { return fnv(0xcbf29ce484222325ull, p, n); }
static uint32_t rgba32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

/* compara la textura e (entrada propia) con la salida v de A (opc con la que se convirtió); devuelve los texeles distintos */
static uint64_t verificar(const Ent* e, const GxTexVita* v, const GxTexOpc* opc, const GxTexClave* k, long f, unsigned m) {
    const GxTexFmtV fe = esperado(e);
    const unsigned bpp = bpp_de(v->fmt);
    const unsigned at = opc && opc->alin_texeles ? opc->alin_texeles : 8, an = opc && opc->alin_nivel ? opc->alin_nivel : 16;
    const int p4a = opc ? opc->p4_alto_primero : 0;
    GxRefTlut tl;
    uint64_t dif_tex = 0, fin = 0;
    unsigned n;
    bufs();
    tl.fmt = e->tfmt, tl.n = e->tn, tl.p = e->tp;
    if (v->fmt != fe || v->gxm != gxm_de(v->fmt)) {
        C.fmt_mal++;
        primera("frame %ld mapa %u: formato destino %d (gxm %08lx), esperado %d (gxm %08lx) para GX %u %ux%u", f, m, (int)v->fmt,
                (unsigned long)v->gxm, (int)fe, (unsigned long)gxm_de(fe), e->fmt, e->w, e->h);
        return 1;
    }
    if (v->ancho != e->w || v->alto != e->h || v->niveles != e->niv || v->bytes_gx != e->tam ||
        v->n_paleta != (v->fmt == GXTEX_P4 ? 16u : v->fmt == GXTEX_P8 ? 256u : 0u) || v->bytes_paleta != 4u * v->n_paleta ||
        (v->n_paleta && v->paleta == NULL) || v->datos == NULL) {
        C.desc_mal++;
        primera("frame %ld mapa %u: descriptor %ux%u niv %u bytes_gx %u pal %u, esperado %ux%u niv %u bytes_gx %llu", f, m, v->ancho, v->alto,
                v->niveles, v->bytes_gx, v->n_paleta, e->w, e->h, e->niv, (unsigned long long)e->tam);
        return 1;
    }
    if (g_volc)
        fprintf(g_volc, "T\t%s\t%s\t%ld\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%s\t%u\t%u\n", g_dff, g_pasada, f, m, k ? k->tex_id : 0,
                k ? k->tex_ver : 0, k ? k->tlut_id : 0, k ? k->tlut_ver : 0, e->fmt, gxref_es_ci(e->fmt) ? e->tfmt : 0, e->w, e->h, e->niv,
                gxtex_nombre(v->fmt), v->bytes_gx, v->bytes);
    if (v->n_paleta) { /* la paleta ENTERA (también las entradas que ningún texel usa): entrada i = TLUT[i] (o 0x0000 fuera, convenio) */
        uint32_t i, mal = 0;
        for (i = 0; i < v->n_paleta; i++) {
            uint8_t o[4];
            gxref_tlut_rgba(e->tfmt, i < e->tn ? (uint32_t)e->tp[2 * i] << 8 | e->tp[2 * i + 1] : 0u, o);
            mal += memcmp(o, v->paleta + 4 * i, 4) != 0;
        }
        if (mal) {
            C.pal_mal += mal;
            primera("frame %ld mapa %u: %u entradas de la paleta distintas de la TLUT (fmt %u, %u entradas)", f, m, mal, e->tfmt, e->tn);
            dif_tex += mal;
        }
    }
    for (n = 0; n < e->niv; n++) {
        const GxTexNivel* L = &v->nivel[n];
        const uint32_t wn = gxref_dim(e->w, n), hn = gxref_dim(e->h, n);
        const uint32_t filas = v->fmt == GXTEX_BC1 ? (hn + 3) / 4 : hn;
        const uint64_t util = v->fmt == GXTEX_BC1 ? (uint64_t)((wn + 3) / 4) * 8 : ((uint64_t)wn * bpp + 7) / 8;
        const uint64_t alin_paso = v->fmt == GXTEX_BC1 ? 1 : ((uint64_t)at * bpp + 7) / 8;
        VRefTex t;
        uint64_t d = 0, cl[4] = {0, 0, 0, 0}, simb = 0, du = 0, i;
        long fuera;
        uint32_t x, y, pd = 0xFFFFFFFFu;
        if (L->ancho != wn || L->alto != hn || L->paso < util || (v->fmt == GXTEX_BC1 ? L->paso != util : L->paso % alin_paso != 0) ||
            L->desp % an != 0 || L->bytes != (uint64_t)L->paso * filas || (uint64_t)L->desp + L->bytes > v->bytes || L->desp < fin) {
            C.desc_mal++;
            primera("frame %ld mapa %u nivel %u: %ux%u paso %u desp %u bytes %u (útil %llu, alin %llu/%u, fin anterior %llu, total %u)", f, m, n,
                    L->ancho, L->alto, L->paso, L->desp, L->bytes, (unsigned long long)util, (unsigned long long)alin_paso, an,
                    (unsigned long long)fin, v->bytes);
            return dif_tex + 1;
        }
        /* relleno a 0: entre niveles y al final de cada fila */
        for (i = fin; i < L->desp; i++) C.relleno_mal += v->datos[i] != 0;
        for (y = 0; y < filas; y++)
            for (i = util; i < L->paso; i++) C.relleno_mal += v->datos[L->desp + (uint64_t)y * L->paso + i] != 0;
        fin = (uint64_t)L->desp + L->bytes;
        /* la referencia (REPLICA; CMPR con BC1) y el modelo */
        vref_conv_exacta = 0;
        fuera = gxref_nivel(e->fmt, e->w, e->h, n, e->p, e->tam, &tl, v->fmt == GXTEX_BC1 ? GXREF_CMPR_BC1 : GXREF_CMPR_GX, g_r1, g_fu);
        memset(&t, 0, sizeof t);
        t.fmt = v->gxm, t.ancho = wn, t.alto = hn, t.paso = L->paso, t.disposicion = VREF_LINEAL, t.datos = v->datos + L->desp;
        t.tam = v->bytes - L->desp, t.paleta = v->paleta, t.p4_alto_primero = (uint8_t)p4a;
        if (fuera < 0 || vref_nivel(&t, g_r2, NULL, 0) != 0) {
            C.desc_mal++;
            primera("frame %ld mapa %u nivel %u: la referencia (%ld) o el modelo no pueden leer", f, m, n, fuera);
            return dif_tex + 1;
        }
        C.fuera_ref += (uint64_t)fuera;
        for (i = 0; i < (uint64_t)wn * hn; i++)
            if (memcmp(g_r1 + 4 * i, g_r2 + 4 * i, 4) != 0) {
                if (d == 0) pd = (uint32_t)i;
                d++;
            }
        if (e->fmt == GXREF_CMPR && v->fmt == GXTEX_BC1) { /* la igualdad simbólica y GX frente a BC1 por clase */
            const uint8_t* dn = e->p + gxref_desp_nivel(e->fmt, e->w, e->h, n);
            gxref_nivel(e->fmt, e->w, e->h, n, e->p, e->tam, &tl, GXREF_CMPR_GX, g_r3, NULL);
            for (y = 0; y < hn; y++)
                for (x = 0; x < wn; x++) {
                    const uint8_t* b = t.datos + (uint64_t)(y / 4) * L->paso + (uint64_t)(x / 4) * 8;
                    uint32_t c0, c1, ix, a0 = b[0] | (uint32_t)b[1] << 8, a1 = b[2] | (uint32_t)b[3] << 8;
                    uint32_t ai = ((b[4] | (uint32_t)b[5] << 8 | (uint32_t)b[6] << 16 | (uint32_t)b[7] << 24) >> (2 * (4 * (y & 3) + (x & 3)))) & 3;
                    const uint8_t *g = g_r3 + ((uint64_t)y * wn + x) * 4, *vv = g_r2 + ((uint64_t)y * wn + x) * 4;
                    gxref_cmpr_simbolo(wn, dn, x, y, &c0, &c1, &ix);
                    simb += c0 != a0 || c1 != a1 || ix != ai;
                    if (memcmp(g, vv, 4) != 0) {
                        unsigned c = gxref_cmpr_clase(wn, dn, x, y), q;
                        cl[c]++;
                        for (q = 0; q < 4; q++) {
                            uint32_t dd = g[q] > vv[q] ? (uint32_t)(g[q] - vv[q]) : (uint32_t)(vv[q] - g[q]);
                            if (dd > C.max_cl[c]) C.max_cl[c] = dd;
                        }
                    }
                }
        }
        if (v->fmt == GXTEX_BC1) { /* d_unorm: lo que cambia con la conversión EXACTA */
            vref_conv_exacta = 1;
            vref_nivel(&t, g_r3, NULL, 0);
            vref_conv_exacta = 0;
            for (i = 0; i < (uint64_t)wn * hn; i++) du += memcmp(g_r3 + 4 * i, g_r2 + 4 * i, 4) != 0;
        }
        C.niveles++, C.texeles += (uint64_t)wn * hn, C.por_fmt_texeles[e->fmt] += (uint64_t)wn * hn;
        C.difs += d, C.simb_dif += simb, C.d_unorm += du;
        for (i = 0; i < 4; i++) C.d_cl[i] += cl[i];
        dif_tex += d + simb + cl[0];
        if (d && C.dif_impresa < 3)
            primera("frame %ld mapa %u GX %u %ux%u nivel %u (%ux%u) → %s: %llu texeles distintos; primero (%u,%u) ref %08lx vita %08lx", f, m,
                    e->fmt, e->w, e->h, n, wn, hn, gxtex_nombre(v->fmt), (unsigned long long)d, pd % wn, pd / wn, (unsigned long)rgba32(g_r1 + 4 * (uint64_t)pd),
                    (unsigned long)rgba32(g_r2 + 4 * (uint64_t)pd));
        if (simb && C.dif_impresa < 3) primera("frame %ld mapa %u nivel %u CMPR: %llu texeles con otros símbolos", f, m, n, (unsigned long long)simb);
        if (cl[0] && C.dif_impresa < 3) primera("frame %ld mapa %u nivel %u CMPR: %llu texeles de extremo distintos de GX", f, m, n, (unsigned long long)cl[0]);
        if (g_volc) {
            if (e->fmt == GXREF_CMPR && v->fmt == GXTEX_BC1) {
                gxref_nivel(e->fmt, e->w, e->h, n, e->p, e->tam, &tl, GXREF_CMPR_GX, g_r3, NULL);
                fprintf(g_volc, "N\t%u\t%u\t%u\t%016llx\t%016llx\t%llu\t", n, wn, hn, (unsigned long long)fnv_rgba(g_r3, (uint64_t)wn * hn * 4),
                        (unsigned long long)fnv_rgba(g_r2, (uint64_t)wn * hn * 4), (unsigned long long)d);
            } else {
                fprintf(g_volc, "N\t%u\t%u\t%u\t%016llx\t%016llx\t%llu\t", n, wn, hn, (unsigned long long)fnv_rgba(g_r1, (uint64_t)wn * hn * 4),
                        (unsigned long long)fnv_rgba(g_r2, (uint64_t)wn * hn * 4), (unsigned long long)d);
            }
            if (d) fprintf(g_volc, "%u,%u\t%08lx\t%08lx", pd % wn, pd / wn, (unsigned long)rgba32(g_r1 + 4 * (uint64_t)pd), (unsigned long)rgba32(g_r2 + 4 * (uint64_t)pd));
            else fprintf(g_volc, "-\t-\t-");
            if (e->fmt == GXREF_CMPR && v->fmt == GXTEX_BC1) fprintf(g_volc, "\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\n", (unsigned long long)simb, (unsigned long long)cl[1],
                                              (unsigned long long)cl[3], (unsigned long long)cl[2], (unsigned long long)cl[0], (unsigned long long)du);
            else fprintf(g_volc, "\t-\t-\t-\t-\t-\t%llu\n", (unsigned long long)du);
        }
    }
    C.verificadas++, C.por_fmt_tex[e->fmt]++;
    if (e->fmt == GXREF_CMPR && v->fmt == GXTEX_RGBA8) C.cmpr_rgba8++;
    if (dif_tex) C.tex_dif++;
    return dif_tex;
}

/* ---- una petición ---- */
static GxTexCache g_c;
static int g_usa_cache;
static GxTexOpc g_opc;
static uint8_t* g_dat; /* --sintetico */
static uint8_t* g_pal;
/* lo pedido en el frame (para las mutaciones T1/T2 del siguiente) */
typedef struct Usada {
    uint32_t fis, tam, tfis, tn, idx0; /* idx0: índice del texel (0, 0) (C4/C8/C14X2): T2 muta esa entrada de la TLUT, que sí se ve */
} Usada;
static Usada g_us[512];
static uint32_t g_nus;
/* el censo: textura distinta por contenido de la pasada */
typedef struct Cen {
    H2 h;
    uint32_t fmt, w, h_, niv, tfmt, tn, cargas;
    uint64_t tam;
} Cen;
static Cen* g_cen;
static uint32_t g_ncen, g_capcen;

static H2 clave_gx(const Ent* e) {
    H2 h;
    h2_ini(&h);
    h2_u32(&h, e->fmt), h2_u32(&h, e->w), h2_u32(&h, e->h), h2_u32(&h, e->niv), h2_u32(&h, e->tfmt), h2_u32(&h, e->tn);
    h2(&h, e->p, e->tam);
    if (e->tn) h2(&h, e->tp, 2u * e->tn);
    return h;
}
static H2 clave_vita(const GxTexVita* v, const GxTexOpc* opc) {
    H2 h;
    unsigned n;
    h2_ini(&h);
    h2_u32(&h, (uint32_t)v->fmt), h2_u32(&h, v->gxm), h2_u32(&h, v->niveles), h2_u32(&h, v->bytes), h2_u32(&h, v->n_paleta);
    h2_u32(&h, opc ? opc->p4_alto_primero : 0);
    for (n = 0; n < v->niveles && n < GXTEX_MAX_NIVELES; n++)
        h2_u32(&h, v->nivel[n].ancho), h2_u32(&h, v->nivel[n].alto), h2_u32(&h, v->nivel[n].paso), h2_u32(&h, v->nivel[n].desp), h2_u32(&h, v->nivel[n].bytes);
    if (v->datos) h2(&h, v->datos, v->bytes);
    if (v->paleta) h2(&h, v->paleta, v->bytes_paleta);
    return h;
}

static void censar(const Ent* e, const H2* h) {
    uint32_t i;
    for (i = 0; i < g_ncen; i++)
        if (g_cen[i].h.a == h->a && g_cen[i].h.b == h->b) {
            g_cen[i].cargas++;
            return;
        }
    if (g_ncen == g_capcen) g_cen = (Cen*)realloc(g_cen, (g_capcen = g_capcen ? 2 * g_capcen : 1024) * sizeof *g_cen);
    g_cen[g_ncen].h = *h, g_cen[g_ncen].fmt = e->fmt, g_cen[g_ncen].w = e->w, g_cen[g_ncen].h_ = e->h, g_cen[g_ncen].niv = e->niv;
    g_cen[g_ncen].tfmt = gxref_es_ci(e->fmt) ? e->tfmt : 9, g_cen[g_ncen].tn = e->tn, g_cen[g_ncen].tam = e->tam, g_cen[g_ncen].cargas = 1;
    g_ncen++;
}

/* RKO (28/11/26 02:19) — T9.9b (B): en DOS FASES por dibujo, como lo haría el backend (pide todas sus texturas y luego dibuja): primero todas las
 * peticiones de los mapas pendientes y DESPUÉS se verifica cada una con el puntero que devolvió gxtex. Si una conversión posterior invalida un
 * GxTexVita devuelto antes en el mismo dibujo (realloc de las entradas de la caché), ASan lo ve aquí. */
typedef struct Pet {
    Ent e;
    GxTexGx g;
    GxTexClave k;
    const GxTexVita* v;
    GxTexVita vl;
    unsigned m;
    int ok;
} Pet;
static uint8_t* g_datm[8];
static uint8_t* g_palm[8];

static void pedir(GxEstado* es, const GxRegFile* r, unsigned m, long f, Pet* q, unsigned slot) {
    Ent* e = &q->e;
    GxTexGx* g = &q->g;
    GxTexClave* k = &q->k;
    int mia = mi_entrada(es, r, m, e), suya;
    q->ok = 0, q->v = NULL, q->m = m;
    C.pedidas++;
    memset(g, 0, sizeof *g), memset(k, 0, sizeof *k);
    suya = gxtex_entrada_mapa_c(g_usa_cache ? &g_c : NULL, es, r, m, g, k); /* RKO (04/12/26 09:56) — T9.13a (B): con la memo de versiones */
    if (suya == 0) { /* RKO (04/12/26 09:56) — T9.13a (B): la versión de la memo = el hash de los bytes de hoy (textura y TLUT) */
        uint32_t vt = gxestado_hash(g->datos, g->bytes), vl = g->tlut ? gxestado_hash(g->tlut, 2u * g->tlut_entradas) : 0u;
        if (k->tex_ver != vt || (g->tlut && k->tlut_ver != vl)) {
            C.ver_dif++;
            primera("frame %ld mapa %u: versión de gxtex %08x/%08x, hash de los bytes %08x/%08x", f, m, k->tex_ver, k->tlut_ver, vt, vl);
        }
    }
    if ((mia == 0) != (suya == 0)) {
        C.nula_dif++;
        primera("frame %ld mapa %u: entrada propia %d, de A %d (GX %u %ux%u niv %u fis %06x)", f, m, mia, suya, e->fmt, e->w, e->h, e->niv, e->fis);
        return;
    }
    if (mia != 0) {
        C.nulas++;
        return;
    }
    if (g->fmt != e->fmt || g->ancho != e->w || g->alto != e->h || g->niveles != e->niv || g->datos != e->p || g->bytes < e->tam ||
        (gxref_es_ci(e->fmt) && (g->tlut_fmt != e->tfmt || g->tlut_entradas != e->tn || (e->tn && g->tlut != e->tp)))) {
        C.entrada_dif++;
        primera("frame %ld mapa %u: entrada de A fmt %u %ux%u niv %u bytes %u tlut %u/%u, propia fmt %u %ux%u niv %u tam %llu tlut %u/%u (ranura %d)", f,
                m, g->fmt, g->ancho, g->alto, g->niveles, g->bytes, g->tlut_fmt, g->tlut_entradas, e->fmt, e->w, e->h, e->niv, (unsigned long long)e->tam,
                e->tfmt, e->tn, e->ranura);
        return;
    }
    if (g_nus < 512) {
        g_us[g_nus].fis = e->fis, g_us[g_nus].tam = (uint32_t)e->tam, g_us[g_nus].tfis = e->tfis, g_us[g_nus].tn = e->tn;
        g_us[g_nus].idx0 = gxref_es_ci(e->fmt) ? gxref_indice(e->fmt, e->w, e->p, 0, 0) : 0;
        g_nus++;
    }
    if (g_usa_cache) {
        q->v = gxtex_cache_textura(&g_c, k, g);
    } else {
        memset(&q->vl, 0, sizeof q->vl);
        if (gxtex_describir(g, &g_opc, &q->vl) == GXTEX_OK) {
            g_datm[slot] = (uint8_t*)realloc(g_datm[slot], q->vl.bytes ? q->vl.bytes : 1u);
            g_palm[slot] = (uint8_t*)realloc(g_palm[slot], q->vl.bytes_paleta ? q->vl.bytes_paleta : 1u);
            if (gxtex_convertir(g, &g_opc, &q->vl, g_datm[slot], q->vl.bytes_paleta ? g_palm[slot] : NULL) == GXTEX_OK) q->v = &q->vl;
        }
    }
    if (q->v == NULL) {
        C.err_a++;
        primera("frame %ld mapa %u: gxtex no convierte GX %u %ux%u niv %u", f, m, e->fmt, e->w, e->h, e->niv);
        return;
    }
    q->ok = 1;
}
static void comprobar(const Pet* q, long f) {
    const GxTexOpc* opc = g_usa_cache ? &g_c.cfg.opc : &g_opc;
    H2 cg = clave_gx(&q->e), cv = clave_vita(q->v, opc);
    Memo* mo = memo_buscar(&cg);
    if (g_censo) censar(&q->e, &cg);
    if (mo->vi.a == cv.a && mo->vi.b == cv.b) {
        C.memo++;
        return;
    }
    if (verificar(&q->e, q->v, opc, &q->k, f, q->m) == 0) mo->vi = cv;
}

/* ---- el frame: gxestado con un visitante que pide las texturas pendientes en cada dibujo ---- */
static int visitar(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* c, const GxEstOrden* o) {
    long f = *(long*)ud;
    (void)o;
    if (c->tipo == GXDEC_DIBUJO) {
        static Pet q[8];
        unsigned pend = gxestado_tex_pendientes(es), m, n = 0, i;
        for (m = 0; m < 8; m++)
            if (pend & (1u << m)) pedir(es, r, m, f, &q[n], n), n++;
        for (i = 0; i < n; i++)
            if (q[i].ok) comprobar(&q[i], f);
    }
    return 0;
}
static GxEstado g_es;
static void un_frame(const uint8_t* fifo, uint32_t len, const GxMemView* mem, long f) {
    g_nus = 0;
    if (g_usa_cache) gxtex_cache_frame(&g_c), gxtex_cache_validar(&g_c); /* RKO (04/12/26 09:56) — T9.13a (B): la RAM ya es la del frame */
    gxestado_frame(&g_es, fifo, len, mem, visitar, &f);
    C.frames++;
}

/* ---- estrés: mutaciones entre frames ---- */
static uint8_t* g_fifo_mut;
static uint32_t g_cap_mut;
typedef struct PosBp {
    uint32_t pos;
    uint8_t reg;
} PosBp;
static PosBp g_pb[4096];
static uint32_t g_npb;
static int buscar_bp(void* ud, const GxRegFile* r, const GxCmd* c) {
    (void)ud, (void)r;
    if (c->tipo == GXDEC_BP && c->prof == 0 && g_npb < 4096) {
        unsigned q = c->reg;
        int img0 = (q >= 0x88 && q <= 0x8B) || (q >= 0xA8 && q <= 0xAB), m1 = (q >= 0x84 && q <= 0x87) || (q >= 0xA4 && q <= 0xA7);
        int tl = (q >= 0x98 && q <= 0x9B) || (q >= 0xB8 && q <= 0xBB);
        if (img0 || m1 || tl) g_pb[g_npb].pos = c->pos, g_pb[g_npb].reg = (uint8_t)q, g_npb++;
    }
    return 0;
}
static uint32_t bpp_gx(uint32_t fmt) {
    switch (fmt) {
    case GXREF_I4: case GXREF_C4: case GXREF_CMPR: return 4;
    case GXREF_I8: case GXREF_IA4: case GXREF_C8: return 8;
    case GXREF_RGBA8: return 32;
    default: return 16;
    }
}
/* aplica T1-T6; devuelve la FIFO (copia) */
static const uint8_t* mutar(const uint8_t* fifo, uint32_t len, uint8_t* ram, const GxRegFile* r0, const GxMemView* mem) {
    static GxDec dec;
    uint32_t k;
    if (len > g_cap_mut) g_fifo_mut = (uint8_t*)realloc(g_fifo_mut, g_cap_mut = len);
    memcpy(g_fifo_mut, fifo, len);
    if (g_nus && azn(2) == 0) { /* T1 */
        Usada* u = &g_us[azn(g_nus)];
        if (u->fis + u->tam <= DFF_RAM_TAM && u->tam) ram[u->fis + azn(u->tam)] ^= (uint8_t)(1u + azn(255)), C.mut[1]++;
    }
    if (g_nus && azn(3) == 0) { /* T2 */
        Usada* u = &g_us[azn(g_nus)];
        uint32_t b = azn(2) && u->idx0 < u->tn ? 2u * u->idx0 + azn(2) : azn(2u * u->tn);
        if (u->tn && u->tfis + 2u * u->tn <= DFF_RAM_TAM) ram[u->tfis + b] ^= (uint8_t)(1u + azn(255)), C.mut[2]++;
    }
    g_npb = 0;
    gxdec_iniciar(&dec, mem);
    dec.r = *r0;
    gxdec_run(&dec, g_fifo_mut, len, buscar_bp, NULL);
    for (k = 3; k <= 6; k++) {
        uint32_t i, tries;
        if (azn(4) != 0 || g_npb == 0) continue;
        for (tries = 0; tries < 16; tries++) {
            PosBp* p = &g_pb[azn(g_npb)];
            uint8_t* b = g_fifo_mut + p->pos;
            uint32_t q = p->reg, v = (uint32_t)b[2] << 16 | (uint32_t)b[3] << 8 | b[4], nv = v;
            int img0 = (q >= 0x88 && q <= 0x8B) || (q >= 0xA8 && q <= 0xAB), m1 = (q >= 0x84 && q <= 0x87) || (q >= 0xA4 && q <= 0xA7);
            if (k == 3 && img0) { /* otro formato con igual o menos bits por texel */
                static const uint32_t fm[11] = {0, 1, 2, 3, 4, 5, 6, 8, 9, 10, 14};
                uint32_t of = (v >> 20) & 0xF, nf = fm[azn(11)];
                if (nf == of || bpp_gx(nf) > bpp_gx(of) || gxref_tesela(of, NULL, NULL) == 0) continue;
                nv = (v & ~0xF00000u) | nf << 20;
            } else if (k == 4 && img0) { /* menos ancho o alto (raros: −1, /2, /3) */
                uint32_t w = (v & 0x3FF) + 1, h = ((v >> 10) & 0x3FF) + 1, s = azn(3);
                if (azn(2)) w = s == 0 ? (w > 1 ? w - 1 : 1) : s == 1 ? (w + 1) / 2 : (w + 2) / 3;
                else h = s == 0 ? (h > 1 ? h - 1 : 1) : s == 1 ? (h + 1) / 2 : (h + 2) / 3;
                nv = (v & ~0xFFFFFu) | (w - 1) | (h - 1) << 10;
            } else if (k == 5 && m1) { /* max_lod: otro número de niveles */
                nv = (v & ~0xFF00u) | (azn(11) * 16u + azn(16)) << 8;
            } else if (k == 6 && !img0 && !m1) { /* formato de la TLUT */
                nv = (v & ~0xC00u) | ((((v >> 10) & 3u) + 1u + azn(2)) % 3u) << 10;
            } else {
                continue;
            }
            if (nv == v) continue;
            b[2] = (uint8_t)(nv >> 16), b[3] = (uint8_t)(nv >> 8), b[4] = (uint8_t)nv;
            C.mut[k]++;
            break;
        }
        (void)i;
    }
    return g_fifo_mut;
}

/* ---- cuentas por pasada ---- */
static void cuentas_empezar(const char* pasada) {
    memset(&C, 0, sizeof C);
    g_pasada = pasada;
    if (g_usa_cache) memset(&g_c.st, 0, sizeof g_c.st);
}
static int cuentas_escribir(void) {
    uint64_t mal = C.pal_mal + C.difs + C.entrada_dif + C.nula_dif + C.desc_mal + C.fmt_mal + C.relleno_mal + C.simb_dif + C.d_cl[0] + C.err_a +
                   C.ver_dif; /* RKO (04/12/26 09:56) — T9.13a (B) */
    unsigned i;
    /* RKO (04/12/26 09:56) — T9.13a (B): + ver_dif, 7.º de «mal» */
    printf("%s\t%s\t%s\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu,%llu,%llu,%llu,%llu,%llu,%llu\t%llu\t%llu,%llu,%llu\t%u,%u,%u\t%llu\t%llu\t",
           g_modo, g_dff, g_pasada, (unsigned long long)C.frames, (unsigned long long)C.pedidas, (unsigned long long)C.nulas,
           (unsigned long long)C.verificadas, (unsigned long long)C.memo, (unsigned long long)C.niveles, (unsigned long long)C.texeles,
           (unsigned long long)C.difs, (unsigned long long)C.entrada_dif, (unsigned long long)C.nula_dif, (unsigned long long)(C.desc_mal + C.pal_mal),
           (unsigned long long)C.fmt_mal, (unsigned long long)C.relleno_mal, (unsigned long long)C.err_a, (unsigned long long)C.ver_dif,
           (unsigned long long)C.simb_dif,
           (unsigned long long)C.d_cl[1], (unsigned long long)C.d_cl[3], (unsigned long long)C.d_cl[2], C.max_cl[1], C.max_cl[3], C.max_cl[2],
           (unsigned long long)C.d_cl[0], (unsigned long long)C.d_unorm);
    printf("%llu\t%llu,%llu,%llu,%llu,%llu,%llu\t", (unsigned long long)C.fuera_ref, (unsigned long long)C.mut[1], (unsigned long long)C.mut[2],
           (unsigned long long)C.mut[3], (unsigned long long)C.mut[4], (unsigned long long)C.mut[5], (unsigned long long)C.mut[6]);
    if (g_usa_cache) printf("%llu,%llu,%llu,%u,%u", (unsigned long long)g_c.st.acum_aciertos, (unsigned long long)g_c.st.acum_fallos,
                            (unsigned long long)g_c.st.acum_expulsiones, g_c.st.kb_pico, g_c.st.sobre_tope);
    else printf("-");
    printf("\t");
    for (i = 0; i < 16; i++)
        if (C.por_fmt_tex[i]) printf("%s%u:%llu/%llu", i ? " " : "", i, (unsigned long long)C.por_fmt_tex[i], (unsigned long long)C.por_fmt_texeles[i]);
    printf("\t%llu\n", (unsigned long long)C.cmpr_rgba8);
    if (g_volc)
        fprintf(g_volc, "R\t%s\t%s\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\n", g_dff, g_pasada, (unsigned long long)C.verificadas,
                (unsigned long long)C.niveles, (unsigned long long)C.texeles, (unsigned long long)C.d_cl[1], (unsigned long long)C.d_cl[3],
                (unsigned long long)C.d_cl[2], (unsigned long long)C.d_cl[0], (unsigned long long)C.simb_dif, (unsigned long long)C.d_unorm);
    fflush(stdout);
    return mal != 0;
}

/* ---- un .dff en un modo ---- */
static int pasar_dff(const char* modo, const char* ruta, const Dff* d) {
    static GxRegFile ref;
    DffRepro rp;
    uint32_t n_est, f;
    uint8_t* est;
    /* RKO (04/12/26 09:56) — T9.13a (B): «normalN»/«estresN» = el modo con ver_modo N */
    char base[32];
    size_t lm = strlen(modo);
    int ver = -1; /* RKO (04/12/26 11:19) — T9.13a (B): -1 = sin dígito = GXTEX_VER_DEF (el defecto de la plataforma; en el PC, 6) */
    snprintf(base, sizeof base, "%s", modo);
    if (lm > 0 && lm < sizeof base && modo[lm - 1] >= '0' && modo[lm - 1] <= '9') ver = modo[lm - 1] - '0', base[lm - 1] = '\0';
    if (ver >= 0 && strcmp(base, "normal") != 0 && strcmp(base, "estres") != 0) /* RKO (04/12/26 10:41) — T9.13a (B): «alin1» es un modo, no alin + 1 */
        ver = -1, snprintf(base, sizeof base, "%s", modo);
    int mal = 0, pasada, npasadas = strcmp(base, "normal") == 0 ? 2 : 1;
    const int estres = strcmp(base, "estres") == 0;
    GxTexCacheCfg cfg;
    g_modo = modo, g_dff = ruta;
    memset(&cfg, 0, sizeof cfg), memset(&g_opc, 0, sizeof g_opc);
    cfg.ver_modo = (uint8_t)(ver < 0 ? GXTEX_VER_DEF : ver);
    modo = base;
    g_usa_cache = strcmp(modo, "sincache") != 0;
    if (strcmp(modo, "tope") == 0) cfg.tope_kb = 64;
    if (strcmp(modo, "alin1") == 0) cfg.opc.alin_texeles = 1, cfg.opc.alin_nivel = 1, cfg.opc.p4_alto_primero = 1;
    if (strcmp(modo, "sincache") != 0 && strcmp(modo, "normal") != 0 && strcmp(modo, "estres") != 0 && strcmp(modo, "tope") != 0 &&
        strcmp(modo, "alin1") != 0) {
        fprintf(stderr, "gxtex_red: modo desconocido %s\n", modo);
        return 1;
    }
    if (dff_repro_iniciar(&rp, d, 1) != DFF_OK) return 1;
    n_est = dff_estado_fifo(d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_est ? n_est : 1u);
    if (est == NULL) return 1;
    dff_estado_fifo(d, DFF_ESTADO_TLUT, est, n_est);
    dff_estado_regfile(d, &ref);
    gxestado_iniciar(&g_es);
    if (g_usa_cache) gxtex_cache_iniciar(&g_c, &cfg);
    memo_vaciar();
    for (pasada = 0; pasada < npasadas; pasada++) {
        cuentas_empezar(pasada == 0 ? (npasadas == 2 ? "fria" : modo) : "caliente");
        gxestado_restaurar_registro(&g_es, &ref);
        un_frame(est, n_est, &rp.mem, -1);
        for (f = 0; f < d->n_frames; f++) {
            const uint8_t* p;
            uint32_t n;
            dff_repro_frame_entero(&rp, f, &p, &n);
            if (estres && f > 0) p = mutar(p, n, rp.ram, &g_es.dec.r, &rp.mem);
            un_frame(p, n, &rp.mem, (long)f);
        }
        mal |= cuentas_escribir();
    }
    if (g_censo && strcmp(modo, "sincache") == 0) {
        uint32_t i;
        for (i = 0; i < g_ncen; i++)
            fprintf(g_censo, "%s\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%llu\n", ruta, g_cen[i].fmt, g_cen[i].w, g_cen[i].h_, g_cen[i].niv, g_cen[i].tfmt,
                    g_cen[i].tn, g_cen[i].cargas, (unsigned long long)g_cen[i].tam);
        g_ncen = 0;
    }
    if (g_usa_cache) gxtex_cache_cerrar(&g_c);
    gxestado_cerrar(&g_es);
    free(est);
    dff_repro_cerrar(&rp);
    return mal;
}

/* ---- --sintetico: todos los formatos, tamaños raros, mips y todas las TLUT, sin .dff ---- */
static int sintetico(uint32_t n_iter) {
    static const uint32_t fm[11] = {0, 1, 2, 3, 4, 5, 6, 8, 9, 10, 14};
    static const uint32_t tam[][2] = {{1, 1}, {3, 5}, {1024, 4}, {4, 1024}, {8, 8}, {9, 9}, {17, 3}, {2, 2}, {64, 64}, {5, 1}, {1, 7}, {640, 8},
                                      {256, 256}, {33, 65}, {7, 1024}};
    const uint32_t ntam = sizeof tam / sizeof tam[0];
    uint8_t* gx = (uint8_t*)malloc(4u << 20);
    uint8_t* pal = (uint8_t*)malloc(2u * 16384u);
    uint32_t it, f, s, i;
    int mal = 0;
    GxTexCacheCfg cfg;
    g_modo = "sintetico", g_dff = "-";
    memset(&cfg, 0, sizeof cfg);
    cfg.tope_kb = 256;
    gxtex_cache_iniciar(&g_c, &cfg);
    cuentas_empezar("sintetico");
    { /* RKO (28/11/26 08:31) — T9.9b (B): casos fijos de la decisión del usuario sobre CMPR. 16×8 (dos macroteselas, 8 bloques), todos con c0 > c1
       * salvo el bloque 5 (macrotesela 1, arriba-derecha), de 3 colores (c0 = 0x001F ≤ c1 = 0xF800). (1) su fila 0 usa el índice 3 → la textura
       * entera a RGBA8, igual a GX texel a texel; (2) sus índices solo 0-2 → BC1. Más (3): el índice 3 del bloque de 3 colores solo en un texel
       * del RELLENO (textura de 14×8: columna 15) → no cuenta, BC1. */
        static const struct { uint32_t w, fila0; GxTexFmtV esp; } caso[3] = {{16, 0x1Bu, GXTEX_RGBA8}, {16, 0x18u, GXTEX_BC1}, {14, 0x03u, GXTEX_BC1}};
        unsigned c;
        for (c = 0; c < 3; c++) {
            Ent e;
            GxTexGx g;
            GxTexVita v;
            memset(&e, 0, sizeof e), memset(gx, 0, 64);
            for (i = 0; i < 8; i++) gx[8 * i] = 0xF8, gx[8 * i + 3] = 0x1F, gx[8 * i + 4] = 0xE4, gx[8 * i + 7] = 0x1B; /* c0 = F800 > c1 = 001F */
            gx[40] = 0x00, gx[41] = 0x1F, gx[42] = 0xF8, gx[43] = 0x00, gx[44] = (uint8_t)caso[c].fila0, gx[47] = 0x24; /* bloque 5: 3 colores */
            e.fmt = GXREF_CMPR, e.w = caso[c].w, e.h = 8, e.niv = 1, e.tam = 64, e.p = gx;
            memset(&g, 0, sizeof g);
            g.fmt = e.fmt, g.ancho = e.w, g.alto = e.h, g.niveles = 1, g.datos = gx, g.bytes = 64;
            memset(&v, 0, sizeof v);
            C.pedidas++;
            if (gxtex_describir(&g, NULL, &v) != GXTEX_OK) { C.err_a++; continue; }
            g_dat = (uint8_t*)realloc(g_dat, v.bytes ? v.bytes : 1u);
            if (gxtex_convertir(&g, NULL, &v, g_dat, NULL) != GXTEX_OK) { C.err_a++; continue; }
            if (v.fmt != caso[c].esp) C.fmt_mal++, primera("caso fijo CMPR %u: formato %d, esperado %d", c, (int)v.fmt, (int)caso[c].esp);
            else verificar(&e, &v, NULL, NULL, -1, 10u + c);
        }
    }
    for (it = 0; it < n_iter; it++)
        for (f = 0; f < 11; f++)
            for (s = 0; s < ntam; s++) {
                Ent e;
                GxTexGx g;
                GxTexVita v;
                GxTexOpc opc;
                GxTexClave k;
                unsigned lim = 1, d, variante = azn(4);
                const GxTexVita* vc;
                memset(&e, 0, sizeof e);
                e.fmt = fm[f], e.w = tam[s][0], e.h = tam[s][1];
                d = e.w > e.h ? e.w : e.h;
                while ((d >>= 1) != 0) lim++;
                e.niv = 1 + azn(lim);
                if (it == 0) e.niv = (s & 1) ? lim : 1; /* la primera vuelta: todos los niveles o uno */
                e.tam = gxref_desp_nivel(e.fmt, e.w, e.h, e.niv);
                if (e.tam > (4u << 20)) continue;
                for (i = 0; i < e.tam; i++) gx[i] = (uint8_t)az();
                if (e.fmt == GXREF_RGB5A3 && variante < 2) /* opaca entera (→ 1555) la mitad de las veces */
                    for (i = 0; i < e.tam; i += 2) gx[i] |= 0x80;
                if (e.fmt == GXREF_CMPR && variante < 2) /* todos los bloques con c0 > c1 (4 colores): se quedan en BC1 (decisión del usuario) */
                    for (i = 0; i + 8 <= e.tam; i += 8) {
                        uint32_t c0 = (uint32_t)gx[i] << 8 | gx[i + 1], c1 = (uint32_t)gx[i + 2] << 8 | gx[i + 3];
                        if (c0 == c1) gx[i] = (uint8_t)(gx[i] ^ 0x80), c0 = (uint32_t)gx[i] << 8 | gx[i + 1];
                        if (c0 < c1) { uint8_t t0 = gx[i], t1 = gx[i + 1]; gx[i] = gx[i + 2], gx[i + 1] = gx[i + 3], gx[i + 2] = t0, gx[i + 3] = t1; }
                    }
                if (e.fmt == GXREF_CMPR && variante == 3) /* bloques con c0 ≤ c1 (3 colores) a propósito: con algún índice 3, a RGBA8 */
                    for (i = 0; i + 8 <= e.tam; i += 8)
                        if (gx[i] > gx[i + 2]) { uint8_t t0 = gx[i], t1 = gx[i + 1]; gx[i] = gx[i + 2], gx[i + 1] = gx[i + 3], gx[i + 2] = t0, gx[i + 3] = t1; }
                e.p = gx;
                if (gxref_es_ci(e.fmt)) {
                    const uint32_t nmax = e.fmt == GXREF_C4 ? 16u : e.fmt == GXREF_C8 ? 256u : 16384u;
                    e.tfmt = (it + s) % 4u; /* las tres TLUT del SDK y la 3 (sin definir: las dos partes la leen como RGB5A3) por turnos */
                    e.tn = variante == 0 ? 16u * azn(nmax / 16u + 1u) : nmax; /* a veces menos entradas: índices fuera (convenio) */
                    for (i = 0; i < 2u * 16384u; i++) pal[i] = (uint8_t)az();
                    e.tp = pal;
                }
                memset(&g, 0, sizeof g);
                g.fmt = e.fmt, g.ancho = e.w, g.alto = e.h, g.niveles = e.niv, g.datos = gx, g.bytes = (uint32_t)e.tam;
                g.tlut_fmt = e.tfmt, g.tlut_entradas = e.tn, g.tlut = e.tn ? pal : NULL;
                memset(&opc, 0, sizeof opc);
                switch ((it + f + s) % 4u) { /* por turnos: por defecto, compacto con P4 alto, 64/64, al azar */
                case 1: opc.alin_texeles = 1, opc.alin_nivel = 1, opc.p4_alto_primero = 1; break;
                case 2: opc.alin_texeles = 64, opc.alin_nivel = 64; break;
                case 3: opc.alin_texeles = (uint8_t)(1u << azn(7)), opc.alin_nivel = (uint8_t)(1u << azn(7)), opc.p4_alto_primero = (uint8_t)azn(2); break;
                default: break;
                }
                memset(&v, 0, sizeof v);
                C.pedidas++;
                if (gxtex_describir(&g, &opc, &v) != GXTEX_OK) {
                    C.err_a++;
                    primera("sintético: describir falla GX %u %ux%u niv %u", e.fmt, e.w, e.h, e.niv);
                    continue;
                }
                g_dat = (uint8_t*)realloc(g_dat, v.bytes ? v.bytes : 1u);
                g_pal = (uint8_t*)realloc(g_pal, v.bytes_paleta ? v.bytes_paleta : 1u);
                if (gxtex_convertir(&g, &opc, &v, g_dat, v.bytes_paleta ? g_pal : NULL) != GXTEX_OK) {
                    C.err_a++;
                    primera("sintético: convertir falla GX %u %ux%u niv %u", e.fmt, e.w, e.h, e.niv);
                    continue;
                }
                verificar(&e, &v, &opc, NULL, (long)it, f);
                /* la caché: clave nueva = convierte; la misma = acierto y lo mismo; otra versión con otros bytes = convierte otra vez */
                k.tex_id = 1u + f * 100u + s, k.tex_ver = it, k.tlut_id = e.tn ? 7u : 0u, k.tlut_ver = 0;
                gxtex_cache_frame(&g_c);
                vc = gxtex_cache_textura(&g_c, &k, &g);
                if (vc == NULL) {
                    C.err_a++;
                    continue;
                }
                verificar(&e, vc, &g_c.cfg.opc, &k, (long)it, f);
                {
                    uint64_t fa = g_c.st.acum_fallos;
                    vc = gxtex_cache_textura(&g_c, &k, &g);
                    if (vc == NULL || g_c.st.acum_fallos != fa) C.desc_mal++, primera("sintético: la misma clave no acierta");
                    else verificar(&e, vc, &g_c.cfg.opc, &k, (long)it, f);
                }
            }
    mal |= cuentas_escribir();
    printf("#sintetico: caché aciertos %llu fallos %llu expulsiones %llu kb_pico %u sobre_tope %u\n", (unsigned long long)g_c.st.acum_aciertos,
           (unsigned long long)g_c.st.acum_fallos, (unsigned long long)g_c.st.acum_expulsiones, g_c.st.kb_pico, g_c.st.sobre_tope);
    gxtex_cache_cerrar(&g_c);
    free(gx), free(pal);
    return mal;
}

int main(int argc, char** argv) {
    static Dff d;
    const char* modos[12] = {"sincache", "normal", "estres", "tope", "alin1", "normal4", "estres4", "normal0", "estres0"}; /* RKO (04/12/26 09:56) — T9.13a (B): + normal4, estres4.
                                                                                                                  * RKO (04/12/26 11:19): + normal0, estres0 (la suma en lote, el defecto de la Vita) */
    unsigned n_modos = 9, i, j, n_rutas = 0, cap = 0, abiertos = 0;
    char** rutas = NULL;
    long sint = -1;
    int a, mal = 0;
    for (a = 1; a < argc; a++) {
        if (strcmp(argv[a], "--modos") == 0 && a + 1 < argc) {
            char* s = argv[++a];
            n_modos = 0;
            for (char* t = strtok(s, ","); t != NULL && n_modos < 12; t = strtok(NULL, ",")) modos[n_modos++] = t;
        } else if (strcmp(argv[a], "--semilla") == 0 && a + 1 < argc) {
            g_s = strtoull(argv[++a], NULL, 0);
        } else if (strcmp(argv[a], "--sintetico") == 0 && a + 1 < argc) {
            sint = atol(argv[++a]);
        } else if (strcmp(argv[a], "--volcado") == 0 && a + 1 < argc) {
            g_volc = fopen(argv[++a], "w");
        } else if (strcmp(argv[a], "--censo") == 0 && a + 1 < argc) {
            g_censo = fopen(argv[++a], "w");
        } else if (strcmp(argv[a], "--lista") == 0 && a + 1 < argc) {
            FILE* l = fopen(argv[++a], "r");
            char linea[4096];
            if (l == NULL) return fprintf(stderr, "gxtex_red: no puedo leer %s\n", argv[a]), 2;
            while (fgets(linea, sizeof linea, l) != NULL) {
                size_t n = strcspn(linea, "\r\n");
                linea[n] = '\0';
                if (n == 0 || linea[0] == '#') continue;
                if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
                rutas[n_rutas] = (char*)malloc(n + 1);
                memcpy(rutas[n_rutas++], linea, n + 1);
            }
            fclose(l);
        } else if (argv[a][0] == '-') {
            fprintf(stderr, "uso: %s [--modos sincache,normal,estres,tope,alin1] [--semilla S] [--lista F] [--volcado F] [--censo F] FICHERO.dff… | --sintetico N\n", argv[0]);
            return 2;
        } else {
            if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
            rutas[n_rutas++] = argv[a];
        }
    }
    printf("#modo\tdff\tpasada\tframes\tpedidas\tnulas\tverificadas\tmemo\tniveles\ttexeles\tdifs\tmal(entrada,nula,desc,fmt,relleno,err_a,ver_dif)\tsimb_dif\td_a,d_b,d_c\tmax_a,max_b,max_c\totro\td_unorm\tfuera_tlut\tmut(T1..T6)\tcache(aciertos,fallos,expulsiones,kb_pico,sobre_tope)\tpor_fmt(tex/texeles)\tcmpr_rgba8\n");
    if (sint >= 0) return sintetico((uint32_t)sint);
    for (i = 0; i < n_rutas; i++) {
        if (dff_abrir(&d, rutas[i]) != DFF_OK) {
            fprintf(stderr, "gxtex_red: %s: %s\n", rutas[i], d.error);
            mal = 1;
            continue;
        }
        abiertos++;
        for (j = 0; j < n_modos; j++) mal |= pasar_dff(modos[j], rutas[i], &d);
        dff_cerrar(&d);
    }
    if (g_volc) fclose(g_volc);
    if (g_censo) fclose(g_censo);
    free(rutas); /* (las de --lista quedan: pocas y hasta el final) */
    if (abiertos == 0) {
        fprintf(stderr, "gxtex_red: ningún .dff (son datos del juego: no se versionan)\n");
        return 77;
    }
    return mal;
}
