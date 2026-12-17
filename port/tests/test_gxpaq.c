/* RKO (27/11/26 23:07) — T9.9a (A): test_gxpaq (ctest «gxpaq»), gxpaq sin aurora ni gxtrad y sin datos del juego: FIFO a mano con su RAM.
 *   1. conversión de cada formato (posición, normal con NBT y NBT3, colores, texturas, frac, índices de 8 y 16 bits, índices de matriz)
 *      frente a valores calculados aquí a mano;
 *   2. primitivos: quads, triángulos, tira, abanico, líneas, tira de líneas y puntos, con el giro y los vértices efectivos;
 *   3. lotes: lo que corta (estado, suceso aunque el registro no cambie, formato, clase, paleta) y lo que no (matrices: nueva ranura con el
 *      valor nuevo; VAT y bases de la lista blanca);
 *   4. la caché de DL: acierto en el frame siguiente y dentro del mismo frame; invalidación al cambiar un byte del array, de la DL o el VAT;
 *      una DL con XF dentro no se guarda; y siempre lo mismo que sin caché (forma canónica) y el mismo estado de gxestado que gxestado_frame. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gxpaq.h"

static int fallos;
#define CHECK(c)                                                                     \
    do {                                                                             \
        if (!(c)) {                                                                  \
            fprintf(stderr, "%s:%d: falla: %s\n", __FILE__, __LINE__, #c);           \
            fallos++;                                                                \
        }                                                                            \
    } while (0)

static uint8_t RAM[1u << 20];
static GxMemView MEM = {RAM, sizeof RAM};

typedef struct Buf {
    uint8_t b[1u << 16];
    uint32_t n;
} Buf;
static void b8(Buf* f, uint32_t v) { f->b[f->n++] = (uint8_t)v; }
static void b16(Buf* f, uint32_t v) { b8(f, v >> 8), b8(f, v); }
static void b32(Buf* f, uint32_t v) { b16(f, v >> 16), b16(f, v); }
static void bf(Buf* f, float x) {
    uint32_t w;
    memcpy(&w, &x, 4);
    b32(f, w);
}
static void cp(Buf* f, uint32_t reg, uint32_t v) { b8(f, 0x08), b8(f, reg), b32(f, v); }
static void bp(Buf* f, uint32_t reg, uint32_t v) { b8(f, 0x61), b32(f, (reg << 24) | (v & 0xFFFFFFu)); }
static void xf1(Buf* f, uint32_t a, uint32_t v) { b8(f, 0x10), b32(f, a), b32(f, v); }
static void xfm(Buf* f, uint32_t a, const float* m, unsigned n) {
    unsigned i;
    b8(f, 0x10), b32(f, ((n - 1u) << 16) | a);
    for (i = 0; i < n; i++) bf(f, m[i]);
}
static void dib(Buf* f, uint32_t op, uint32_t n) { b8(f, op), b16(f, n); }
static void w16(uint32_t dir, uint32_t v) { RAM[dir] = (uint8_t)(v >> 8), RAM[dir + 1] = (uint8_t)v; }
static void w32(uint32_t dir, uint32_t v) { w16(dir, v >> 16), w16(dir + 2, v); }
static void wf(uint32_t dir, float x) {
    uint32_t w;
    memcpy(&w, &x, 4);
    w32(dir, w);
}
static uint32_t fb(float x) {
    uint32_t w;
    memcpy(&w, &x, 4);
    return w;
}

/* los primitivos canónicos de un frame */
#define MAXP 512
static GxPaqCanPrim P[MAXP];
static unsigned NP;
static int recoger(void* ud, const GxPaqCanPrim* p) {
    (void)ud;
    if (NP < MAXP) P[NP] = *p;
    NP++;
    return 0;
}

static GxEstado ES, ES2;
static GxPaq PQ;

/* un frame por gxpaq con un estado recién iniciado; deja los primitivos en P */
static int frame1(const Buf* f, const GxPaqConfig* cfg) {
    int rc;
    gxpaq_iniciar(&PQ, cfg);
    gxestado_iniciar(&ES);
    rc = gxpaq_frame(&PQ, &ES, f->b, f->n, &MEM);
    NP = 0;
    gxpaq_canonico(&PQ, recoger, NULL);
    return rc;
}
static void cerrar1(void) {
    gxpaq_cerrar(&PQ);
    gxestado_cerrar(&ES);
}

/* VAT_A con POS (cnt, fmt, frac), NRM (cnt, fmt), CLR0/1 (cnt, fmt) y TEX0 (cnt, fmt, frac) */
static uint32_t vat_a(unsigned pc, unsigned pf, unsigned pfr, unsigned nc, unsigned nf, unsigned c0f, unsigned c1f, unsigned tc, unsigned tf,
                      unsigned tfr) {
    return pc | (pf << 1) | (pfr << 4) | (nc << 9) | (nf << 10) | (1u << 13) | (c0f << 14) | (1u << 17) | (c1f << 18) | (tc << 21) | (tf << 22) |
           (tfr << 25);
}

/* matrices de prueba: identidad desplazada en x por k */
static void matriz(float* m, float k) {
    memset(m, 0, 12 * sizeof *m);
    m[0] = m[5] = m[10] = 1.0f;
    m[3] = k;
}

/* ---- 1. formatos ---- */
static void prueba_formatos(void) {
    Buf f;
    float m[12];
    unsigned i;
    memset(&f, 0, sizeof f);
    memset(RAM, 0, sizeof RAM);
    matriz(m, 0.0f);
    xfm(&f, 0, m, 12);
    /* VCD: POS directa, NRM directa, CLR0 y CLR1 directos, TEX0 directa */
    cp(&f, 0x50, (1u << 9) | (1u << 11) | (1u << 13) | (1u << 15));
    cp(&f, 0x60, 1u);
    xf1(&f, 0x103F, 1); /* un texgen */
    /* vat 0: POS s16 frac 3 XYZ, NRM s8 (3), CLR0 RGB565, CLR1 RGBA4, TEX0 u16 frac 8 ST */
    cp(&f, 0x70, vat_a(1, 3, 3, 0, 1, 0, 3, 1, 2, 8));
    cp(&f, 0x80, 0), cp(&f, 0x90, 0);
    dib(&f, 0x90, 3);
    for (i = 0; i < 3; i++) {
        b16(&f, (uint32_t)(int16_t)(-8 * (int)i - 1)), b16(&f, 12), b16(&f, 0x7FFF); /* pos */
        b8(&f, (uint8_t)(int8_t)-64), b8(&f, 32), b8(&f, 0x7F);                           /* nrm */
        b16(&f, 0xF81F);                                                                   /* 565: r=31 g=0 b=31 */
        b16(&f, 0x1A5F);                                                                   /* RGBA4 */
        b16(&f, 0x0180 + i), b16(&f, 0xFFFF);                                              /* tex */
    }
    CHECK(frame1(&f, NULL) == GXDEC_OK);
    CHECK(NP == 1 && PQ.n_lotes == 1);
    if (NP == 1) {
        const GxPaqCanVtx* v = &P[0].v[0];
        CHECK(v->npos == 3 && v->nnrm == 3 && v->hay_clr == 3 && v->ntex[0] == 2);
        CHECK(v->pos[0] == fb(-1.0f / 8.0f) && v->pos[1] == fb(1.5f) && v->pos[2] == fb(32767.0f / 8.0f));
        CHECK(P[0].v[1].pos[0] == fb(-9.0f / 8.0f));
        CHECK(v->nrm[0] == fb(-1.0f) && v->nrm[1] == fb(0.5f) && v->nrm[2] == fb(127.0f / 64.0f));
        CHECK(v->clr[0][0] == 255 && v->clr[0][1] == 0 && v->clr[0][2] == 255 && v->clr[0][3] == 255);
        CHECK(v->clr[1][0] == 0x11 && v->clr[1][1] == 0xAA && v->clr[1][2] == 0x55 && v->clr[1][3] == 0xFF);
        CHECK(v->tex[0][0] == fb(384.0f / 256.0f) && v->tex[0][1] == fb(65535.0f / 256.0f));
        CHECK(v->m_pos != 0 && v->m_nrm != 0 && v->m_tex[0] != 0 && v->m_tex[1] == 0);
    }
    cerrar1();

    /* indexados: POS f32 XY por índice de 16 bits, CLR0 RGBA6 y CLR1 RGB8 por índice de 8 bits, NRM NBT3 s16 con 3 índices de 8 bits,
     * TEX0 s8 frac 1 S (un componente); PNMTXIDX y TEX0MTXIDX directos */
    memset(&f, 0, sizeof f);
    memset(RAM, 0, sizeof RAM);
    for (i = 0; i < 4; i++) {
        float mm[12];
        matriz(mm, (float)i);
        xfm(&f, 4 * 3 * i, mm, 12); /* filas 0, 3, 6, 9 */
    }
    cp(&f, 0x50, 1u | 2u | (3u << 9) | (2u << 11) | (2u << 13) | (2u << 15));
    cp(&f, 0x60, 2u);
    xf1(&f, 0x103F, 1);
    cp(&f, 0x71, (0u) | (4u << 1) | (1u << 9) | (3u << 10) | (1u << 13) | (4u << 14) | (0u << 17) | (1u << 18) | (0u << 21) | (1u << 22) |
                     (1u << 25) | (1u << 31));
    cp(&f, 0x81, 0), cp(&f, 0x91, 0);
    cp(&f, 0xA0, 0x1000), cp(&f, 0xB0, 8);  /* POS: 2 f32 */
    cp(&f, 0xA1, 0x2000), cp(&f, 0xB1, 18); /* NRM: 9 s16 */
    cp(&f, 0xA2, 0x3000), cp(&f, 0xB2, 3);  /* CLR0 RGBA6 */
    cp(&f, 0xA3, 0x4000), cp(&f, 0xB3, 3);  /* CLR1 RGB8 */
    cp(&f, 0xA4, 0x5000), cp(&f, 0xB4, 1);  /* TEX0 s8 */
    for (i = 0; i < 4; i++) {
        unsigned k;
        wf(0x1000 + 8 * i, (float)i + 0.25f), wf(0x1004 + 8 * i, -(float)i);
        for (k = 0; k < 9; k++) w16(0x2000 + 18 * i + 2 * k, (uint32_t)(uint16_t)(int16_t)((int)(100 * i + k) - 300));
        RAM[0x3000 + 3 * i] = (uint8_t)(0xFC | i), RAM[0x3001 + 3 * i] = 0x0F, RAM[0x3002 + 3 * i] = 0xC1; /* r=63 g=0+... */
        RAM[0x4000 + 3 * i] = (uint8_t)(10 + i), RAM[0x4001 + 3 * i] = 20, RAM[0x4002 + 3 * i] = 30;
        RAM[0x5000 + i] = (uint8_t)(int8_t)(-3 * (int)i);
    }
    dib(&f, 0x91, 3);
    for (i = 0; i < 3; i++) {
        b8(&f, 3 * i), b8(&f, 3 * (3 - i)); /* PNMTXIDX, TEX0MTXIDX */
        b16(&f, i);                        /* POS */
        b8(&f, i), b8(&f, i + 1), b8(&f, 0); /* NBT3: N de i, B de i+1, T de 0 */
        b8(&f, i), b8(&f, 3 - i), b8(&f, i); /* CLR0, CLR1, TEX0 */
    }
    CHECK(frame1(&f, NULL) == GXDEC_OK);
    CHECK(NP == 1);
    if (NP == 1) {
        for (i = 0; i < 3; i++) {
            const GxPaqCanVtx* v = &P[0].v[i];
            const uint32_t c6 = ((uint32_t)(0xFC | i) << 16) | 0x0FC1u;
            unsigned k;
            CHECK(v->npos == 2 && v->pos[0] == fb((float)i + 0.25f) && v->pos[1] == fb(-(float)i) && v->pos[2] == 0);
            CHECK(v->nnrm == 9);
            for (k = 0; k < 3; k++) {
                CHECK(v->nrm[k] == fb((float)((int)(100 * i + k) - 300) / 16384.0f));                  /* N: elemento i, 0..2 */
                CHECK(v->nrm[3 + k] == fb((float)((int)(100 * (i + 1) + 3 + k) - 300) / 16384.0f));    /* B: elemento i+1, 3..5 */
                CHECK(v->nrm[6 + k] == fb((float)((int)(6 + k) - 300) / 16384.0f));                    /* T: elemento 0, 6..8 */
            }
            CHECK(v->clr[0][0] == (uint8_t)((((c6 >> 18) & 63u) << 2) | (((c6 >> 18) & 63u) >> 4)));
            CHECK(v->clr[0][1] == (uint8_t)((((c6 >> 12) & 63u) << 2) | (((c6 >> 12) & 63u) >> 4)));
            CHECK(v->clr[0][2] == (uint8_t)((((c6 >> 6) & 63u) << 2) | (((c6 >> 6) & 63u) >> 4)));
            CHECK(v->clr[0][3] == (uint8_t)(((c6 & 63u) << 2) | ((c6 & 63u) >> 4)));
            CHECK(v->clr[1][0] == 10 + (3 - i) && v->clr[1][1] == 20 && v->clr[1][2] == 30 && v->clr[1][3] == 255);
            CHECK(v->ntex[0] == 1 && v->tex[0][0] == fb((float)(-3 * (int)i) / 2.0f));
        }
        /* matrices por vértice: posición fila 3i, textura fila 3(3-i); por valor (la fila 3 tiene k = 1 en cualquier vértice) */
        CHECK(P[0].v[1].m_pos == P[0].v[2].m_tex[0]); /* fila 3 */
        CHECK(P[0].v[0].m_pos != P[0].v[1].m_pos);
        CHECK(PQ.lotes[0].n_paleta == 4u + 3u);       /* filas 0,3,6,9 (posición y textura) + 3 normales */
    }
    cerrar1();
}

/* ---- 2. primitivos ---- */
static void un_prim(uint32_t op, unsigned n, const unsigned* esperado, unsigned n_esp, unsigned nv) {
    Buf f;
    unsigned i;
    memset(&f, 0, sizeof f);
    cp(&f, 0x50, 1u << 9);
    cp(&f, 0x70, 1u | (4u << 1)); /* POS f32 XYZ */
    dib(&f, op, n);
    for (i = 0; i < n; i++) bf(&f, (float)i), bf(&f, 0), bf(&f, 0);
    CHECK(frame1(&f, NULL) == GXDEC_OK);
    CHECK(NP * nv == n_esp);
    for (i = 0; i < NP && i * nv < n_esp; i++) {
        unsigned j;
        CHECK(P[i].nv == nv && P[i].clase == (nv == 3 ? GXPAQ_TRI : nv == 2 ? GXPAQ_LIN : GXPAQ_PUN));
        for (j = 0; j < nv; j++) CHECK(P[i].v[j].pos[0] == fb((float)esperado[i * nv + j]));
    }
    cerrar1();
}
static void prueba_prims(void) {
    static const unsigned Q[] = {0, 1, 2, 0, 2, 3};
    static const unsigned T[] = {0, 1, 2, 3, 4, 5};
    static const unsigned S[] = {0, 1, 2, 2, 1, 3, 2, 3, 4};
    static const unsigned F[] = {0, 1, 2, 0, 2, 3, 0, 3, 4};
    static const unsigned L[] = {0, 1, 2, 3};
    static const unsigned LS[] = {0, 1, 1, 2, 2, 3};
    static const unsigned PT[] = {0, 1, 2};
    un_prim(0x80, 6, Q, 6, 3);  /* quads de 6: un cuadrilátero efectivo */
    un_prim(0x88, 4, Q, 6, 3);  /* QUADS2 = QUADS */
    un_prim(0x90, 7, T, 6, 3);  /* 7 → 6 efectivos */
    un_prim(0x98, 5, S, 9, 3);
    un_prim(0xA0, 5, F, 9, 3);
    un_prim(0xA8, 5, L, 4, 2);
    un_prim(0xB0, 4, LS, 6, 2);
    un_prim(0xB8, 3, PT, 3, 1);
    un_prim(0x98, 2, S, 0, 3); /* tira incompleta: nada */
}

/* ---- 3. lotes ---- */
static void cabecera_simple(Buf* f) {
    float m[12];
    matriz(m, 0.0f);
    xfm(f, 0, m, 12);
    cp(f, 0x50, 1u << 9);
    cp(f, 0x70, 1u | (4u << 1));
}
static void tri(Buf* f, float x) {
    unsigned i;
    dib(f, 0x90, 3);
    for (i = 0; i < 3; i++) bf(f, x + (float)i), bf(f, 0), bf(f, 0);
}
static void prueba_lotes(void) {
    Buf f;
    float m[12];
    GxPaqConfig cfg;
    unsigned i;
    /* mismo estado → un lote; matriz cambiada entre medias → mismo lote, dos ranuras con valores distintos */
    memset(&f, 0, sizeof f);
    cabecera_simple(&f);
    tri(&f, 0);
    matriz(m, 5.0f);
    xfm(&f, 0, m, 12);
    cp(&f, 0x30, 0); /* W3 */
    cp(&f, 0xA5, 0x1234); /* W6 */
    bp(&f, 0x45, 2);  /* W8 */
    tri(&f, 10);
    CHECK(frame1(&f, NULL) == GXDEC_OK);
    CHECK(PQ.n_lotes == 1 && NP == 2 && PQ.lotes[0].n_paleta == 2 && PQ.lotes[0].n_dib == 2);
    if (NP == 2) CHECK(P[0].v[0].m_pos != P[1].v[0].m_pos);
    cerrar1();
    /* un BP de estado → dos lotes; el mismo valor otra vez → uno */
    memset(&f, 0, sizeof f);
    cabecera_simple(&f);
    bp(&f, 0x41, 0x4BC);
    tri(&f, 0);
    bp(&f, 0x41, 0x4BC);
    tri(&f, 1);
    bp(&f, 0x41, 0x4BD);
    tri(&f, 2);
    CHECK(frame1(&f, NULL) == GXDEC_OK);
    CHECK(PQ.n_lotes == 2 && PQ.st.corte_estado == 1);
    if (PQ.n_lotes == 2) CHECK(PQ.lotes[0].n_dib == 2 && PQ.lotes[1].n_dib == 1 && PQ.lotes[1].est->bp[0x41] == 0x4BD);
    cerrar1();
    /* suceso: copia del EFB con el mismo valor, y carga de TLUT → cortan aunque el registro quede igual */
    memset(&f, 0, sizeof f);
    cabecera_simple(&f);
    bp(&f, 0x52, 0x1);
    tri(&f, 0);
    bp(&f, 0x52, 0x1);
    tri(&f, 1);
    bp(&f, 0x66, 0);
    tri(&f, 2);
    tri(&f, 3);
    CHECK(frame1(&f, NULL) == GXDEC_OK);
    CHECK(PQ.n_lotes == 3 && PQ.st.corte_suceso == 2);
    cerrar1();
    /* el VAT cambia el formato de la posición (s16 frac 0) pero no la disposición canónica: mismo lote; con color: otro */
    memset(&f, 0, sizeof f);
    cabecera_simple(&f);
    tri(&f, 0);
    cp(&f, 0x70, 1u | (3u << 1));
    dib(&f, 0x90, 3);
    for (i = 0; i < 9; i++) b16(&f, i);
    cp(&f, 0x50, (1u << 9) | (1u << 13));
    cp(&f, 0x70, 1u | (4u << 1) | (1u << 13) | (5u << 14));
    dib(&f, 0x90, 3);
    for (i = 0; i < 3; i++) bf(&f, 0), bf(&f, 0), bf(&f, 0), b32(&f, 0x11223344);
    CHECK(frame1(&f, NULL) == GXDEC_OK);
    CHECK(PQ.n_lotes == 2 && PQ.st.corte_formato == 1 && PQ.lotes[0].n_dib == 2);
    if (NP == 3) CHECK(P[1].v[1].pos[0] == fb(3.0f) && P[2].v[0].clr[0][0] == 0x11 && P[2].v[0].clr[0][3] == 0x44);
    cerrar1();
    /* paleta: tope 8; 12 dibujos con PNMTXIDX distinto cada uno → se parte */
    memset(&f, 0, sizeof f);
    for (i = 0; i < 12; i++) {
        matriz(m, (float)i);
        xfm(&f, 4 * i, m, 12);
    }
    cp(&f, 0x50, 1u | (1u << 9));
    cp(&f, 0x70, 1u | (4u << 1));
    for (i = 0; i < 12; i++) {
        unsigned k;
        dib(&f, 0x90, 3);
        for (k = 0; k < 3; k++) b8(&f, i), bf(&f, 0), bf(&f, 0), bf(&f, 0);
    }
    memset(&cfg, 0, sizeof cfg);
    cfg.max_paleta = 8, cfg.cache_dl = 1, cfg.cache_kb = 1024;
    CHECK(frame1(&f, &cfg) == GXDEC_OK);
    CHECK(PQ.n_lotes == 2 && PQ.st.corte_paleta == 1 && PQ.lotes[0].n_paleta == 8 && PQ.lotes[1].n_paleta == 4);
    if (NP == 12) CHECK(P[11].v[0].m_pos != P[10].v[0].m_pos && P[11].lote == 1);
    cerrar1();
    /* líneas y triángulos: clase distinta → otro lote */
    memset(&f, 0, sizeof f);
    cabecera_simple(&f);
    tri(&f, 0);
    dib(&f, 0xA8, 2);
    for (i = 0; i < 6; i++) bf(&f, 0);
    CHECK(frame1(&f, NULL) == GXDEC_OK);
    CHECK(PQ.n_lotes == 2 && PQ.st.corte_clase == 1);
    cerrar1();
    /* RKO (28/11/26 21:57) — T9.10a (R): registros TEV y konst comparten BP 0xE0-0xE7 (bit 23; GXTev.c GXSetTevKColor): K0 cambia y después se
     * reescribe el registro 0 con el mismo valor → bp[0xE0] queda igual, pero la konst no: tiene que cortar (antes no cortaba); la misma
     * konst otra vez → no corta; y el estado del lote lleva el banco */
    memset(&f, 0, sizeof f);
    cabecera_simple(&f);
    bp(&f, 0xE0, 0x800000u | 0x10u); /* K0: rojo 0x10 */
    bp(&f, 0xE0, 0x000123u);         /* registro 0 (PREV): rojo 0x123 */
    tri(&f, 0);
    bp(&f, 0xE0, 0x800000u | 0x10u);
    bp(&f, 0xE0, 0x000123u);
    tri(&f, 1);
    bp(&f, 0xE0, 0x800000u | 0x20u); /* K0: rojo 0x20 */
    bp(&f, 0xE0, 0x000123u);
    tri(&f, 2);
    CHECK(frame1(&f, NULL) == GXDEC_OK);
    CHECK(PQ.n_lotes == 2 && PQ.st.corte_estado == 1);
    if (PQ.n_lotes == 2) CHECK(PQ.lotes[0].n_dib == 2 && PQ.lotes[1].n_dib == 1 && PQ.lotes[1].est->bp[0xE0] == 0x123u);
    if (PQ.n_lotes == 2) CHECK(PQ.lotes[0].est->banco.kra[0] == 0x800010u && PQ.lotes[1].est->banco.kra[0] == 0x800020u && PQ.lotes[1].est->banco.ra[0] == 0x123u);
    cerrar1();
    /* la lista blanca: lo que dice gxpaq.h */
    CHECK(gxpaq_lista_blanca(0x45) && gxpaq_lista_blanca(0xFE) && !gxpaq_lista_blanca(0x52) && !gxpaq_lista_blanca(0x41));
    CHECK(gxpaq_lista_blanca(0x100 + 0x30) && gxpaq_lista_blanca(0x100 + 0x97) && !gxpaq_lista_blanca(0x100 + 0x98));
    CHECK(gxpaq_lista_blanca(0x200 + 0x10B) && !gxpaq_lista_blanca(0x200 + 0x10C) && gxpaq_lista_blanca(0x200 + 0x467));
    CHECK(!gxpaq_lista_blanca(0x200 + 0x468) && !gxpaq_lista_blanca(0x200 + 0x600) && gxpaq_lista_blanca(0x900 + 0x18));
    CHECK(!gxpaq_lista_blanca(0x900 + 0x3F) && !gxpaq_lista_blanca(0x900 + 0x1A));
}

/* ---- 4. la caché de DL ---- */
static uint64_t hcan(const GxPaq* p) {
    unsigned i;
    uint64_t h = 0xcbf29ce484222325ull;
    NP = 0;
    gxpaq_canonico(p, recoger, NULL);
    for (i = 0; i < NP && i < MAXP; i++) {
        const uint8_t* b = (const uint8_t*)&P[i];
        size_t k;
        for (k = 0; k < sizeof P[i]; k++) h = (h ^ b[k]) * 0x100000001b3ull;
    }
    return h ^ NP;
}

/* la DL en RAM 0x8000 (tamaño 64): dos triángulos indexados (POS s16 por índice de 8 bits desde 0x9000, paso 6) */
static void dl_poner(int con_xf) {
    uint32_t p = 0x8000, i;
    memset(RAM + 0x8000, 0, 64);
    if (con_xf) { /* XF 0x1009 = 1 dentro de la DL */
        RAM[p++] = 0x10, w32(p, 0x1009), p += 4, w32(p, 1), p += 4;
    }
    RAM[p++] = 0x90, w16(p, 3), p += 2;
    for (i = 0; i < 3; i++) RAM[p++] = (uint8_t)i;
    RAM[p++] = 0x98, w16(p, 4), p += 2;
    for (i = 0; i < 4; i++) RAM[p++] = (uint8_t)(i + 2);
}
static void dl_arrays(void) {
    unsigned i;
    for (i = 0; i < 8; i++) w16(0x9000 + 6 * i, i), w16(0x9002 + 6 * i, 2 * i), w16(0x9004 + 6 * i, 3 * i);
}
static void fifo_dl(Buf* f, int dos_veces, uint32_t vat_fmt) {
    float m[12];
    memset(f, 0, sizeof *f);
    matriz(m, 1.0f);
    xfm(f, 0, m, 12);
    cp(f, 0x50, 2u << 9);
    cp(f, 0x70, 1u | (vat_fmt << 1));
    cp(f, 0xA0, 0x9000), cp(f, 0xB0, 6);
    b8(f, 0x40), b32(f, 0x8000), b32(f, 64);
    if (dos_veces) {
        matriz(m, 2.0f);
        xfm(f, 0, m, 12);
        b8(f, 0x40), b32(f, 0x8000), b32(f, 64);
    }
    cp(f, 0x50, 1u << 9);
    cp(f, 0x70, 1u | (4u << 1));
    tri(f, 7); /* un dibujo de la FIFO tras la DL (POS directa f32) */
}

static int g_cmp_malos;
/* un frame por dos gxpaq (con caché y sin ella) y por gxestado_frame: misma forma canónica y mismo estado */
static void doble(GxPaq* con, GxPaq* sin, GxEstado* e1, GxEstado* e2, GxEstado* e3, const Buf* f) {
    uint64_t h1, h2;
    const uint32_t d0 = e3->dec.n_dibujos; /* las cuentas de gxdec se acumulan entre frames */
    int r1 = gxpaq_frame(con, e1, f->b, f->n, &MEM), r2 = gxpaq_frame(sin, e2, f->b, f->n, &MEM);
    int r3 = gxestado_frame(e3, f->b, f->n, &MEM, NULL, NULL);
    CHECK(r1 == GXDEC_OK && r2 == GXDEC_OK && r3 == GXDEC_OK);
    h1 = hcan(con), h2 = hcan(sin);
    if (h1 != h2) g_cmp_malos++;
    CHECK(h1 == h2);
    CHECK(memcmp(&e1->dec.r, &e3->dec.r, sizeof e1->dec.r) == 0);
    CHECK(memcmp(&e1->st, &e3->st, sizeof e1->st) == 0 && e1->dec.n_dibujos == e3->dec.n_dibujos && e1->dec.n_vertices == e3->dec.n_vertices);
    CHECK(e1->dec.n_ordenes == e3->dec.n_ordenes && e1->tex_sucia == e3->tex_sucia && e1->n_persp == e3->n_persp);
    CHECK(con->st.dibujos == e3->dec.n_dibujos - d0);
}

static void prueba_cache(void) {
    static GxPaq con, sin;
    static GxEstado e1, e2, e3;
    GxPaqConfig c1, c2;
    Buf f;
    memset(&c1, 0, sizeof c1);
    c1.max_paleta = 64, c1.cache_dl = 1, c1.cache_kb = 1024, c1.hash_dec = 1;
    c2 = c1, c2.cache_dl = 0;
    gxpaq_iniciar(&con, &c1), gxpaq_iniciar(&sin, &c2);
    gxestado_iniciar(&e1), gxestado_iniciar(&e2), gxestado_iniciar(&e3);
    memset(RAM, 0, sizeof RAM);
    dl_poner(0), dl_arrays();
    fifo_dl(&f, 1, 3);
    /* frame 1: la primera llamada falla y se graba; la segunda (otra matriz) acierta en el mismo frame */
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl == 2 && con.st.dl_fallos == 1 && con.st.dl_aciertos == 1 && con.st.dib_cache == 2);
    CHECK(e1.dec.hash == e3.dec.hash); /* hash_dec = 1 */
    /* frame 2: aciertos */
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_aciertos == 2 && con.st.dl_fallos == 0);
    /* un byte del array que usa la DL → se invalida y se sigue a lo de sin caché */
    w16(0x9000 + 6 * 4 + 2, 99);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_invalidadas == 1 && con.st.dl_aciertos == 1);
    /* un byte FUERA de los bloques de 512 bytes que toca el rango usado → sigue acertando; dentro de su bloque, aunque fuera del rango,
     * invalida (gxpaq.c, hv_rango: más estricto, nunca menos) */
    w16(0x9400, 77);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_aciertos == 2 && con.st.dl_invalidadas == 0);
    w16(0x9000 + 6 * 7, 77);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_invalidadas == 1);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_aciertos == 2);
    /* un índice de la DL → invalida */
    RAM[0x8000 + 3 + 3 + 3 + 1] = 5;
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_invalidadas == 1);
    /* el VAT (s16 → u16) → invalida (y sale distinto: el array es el mismo) */
    fifo_dl(&f, 1, 2);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    /* RKO (11/12/26 12:01) — T9.19 (A): con las VARIANTES (gxpaq.c) el otro VAT no invalida la entrada: graba una variante nueva (un fallo) y la
     * segunda llamada acierta en ella; volver al VAT de antes acierta en la primera, y otra vez al nuevo, en la segunda (antes: una invalidación cada vez) */
    CHECK(con.st.dl_invalidadas == 0 && con.st.dl_fallos == 1 && con.st.dl_aciertos == 1);
    fifo_dl(&f, 1, 3);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_invalidadas == 0 && con.st.dl_fallos == 0 && con.st.dl_aciertos == 2);
    fifo_dl(&f, 1, 2);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_invalidadas == 0 && con.st.dl_fallos == 0 && con.st.dl_aciertos == 2);
    /* una DL con XF dentro: no se guarda (y el estado sale igual) */
    dl_poner(1);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_aciertos == 0 && con.st.dl_no_guardables == 2);
    /* vuelve a ser guardable al cambiar */
    dl_poner(0);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_aciertos == 2);
    CHECK(g_cmp_malos == 0);
    gxpaq_cerrar(&con), gxpaq_cerrar(&sin);
    gxestado_cerrar(&e1), gxestado_cerrar(&e2), gxestado_cerrar(&e3);
}

/* ---- 5. al azar: FIFO con DL, formatos y estado variados; con caché = sin caché = estado de gxestado_frame, frame a frame ---- */
static uint32_t semilla = 12345u;
static uint32_t azar(void) {
    semilla = semilla * 1103515245u + 12345u;
    return semilla >> 8;
}
static void prueba_azar(void) {
    static GxPaq con, sin;
    static GxEstado e1, e2, e3;
    GxPaqConfig c1, c2;
    Buf f;
    unsigned fr, k;
    memset(&c1, 0, sizeof c1);
    c1.max_paleta = 16, c1.cache_dl = 1, c1.cache_kb = 1024;
    c2 = c1, c2.cache_dl = 0;
    gxpaq_iniciar(&con, &c1), gxpaq_iniciar(&sin, &c2);
    gxestado_iniciar(&e1), gxestado_iniciar(&e2), gxestado_iniciar(&e3);
    memset(RAM, 0, sizeof RAM);
    for (k = 0; k < 0x2000; k++) RAM[0x10000 + k] = (uint8_t)azar();
    for (fr = 0; fr < 200; fr++) {
        unsigned d;
        /* tres DL en 0x20000 + 0x400·d: dibujos indexados de POS y TEX0 (índices de 8 bits) en el array de 0x10000 */
        if (fr == 0 || azar() % 8u == 0)
            for (d = 0; d < 3; d++) {
                uint32_t p = 0x20000 + 0x400 * d, n, i, nd = 1 + azar() % 3;
                memset(RAM + p, 0, 0x400);
                for (i = 0; i < nd; i++) {
                    static const uint8_t PR[] = {0x80, 0x90, 0x98, 0xA0, 0xA8, 0xB0, 0xB8};
                    RAM[p++] = PR[azar() % 7u], n = 1 + azar() % 9u, w16(p, n), p += 2;
                    for (; n; n--) RAM[p++] = (uint8_t)(azar() % 32u), RAM[p++] = (uint8_t)(azar() % 32u);
                }
            }
        if (azar() % 4u == 0) RAM[0x10000 + azar() % 0x200u] = (uint8_t)azar(); /* el array cambia a veces */
        memset(&f, 0, sizeof f);
        for (k = 0; k < 4; k++) {
            float m[12];
            matriz(m, (float)(azar() % 3u));
            xfm(&f, 4 * 3 * (azar() % 4u), m, 12);
        }
        cp(&f, 0x50, (2u << 9)), cp(&f, 0x60, 2u);
        xf1(&f, 0x103F, azar() % 3u);
        cp(&f, 0x30, 3u * (azar() % 4u) | ((3u * (azar() % 4u)) << 6));
        cp(&f, 0x70, (azar() & 1u) | ((azar() % 5u) << 1) | ((azar() % 4u) << 4) | ((azar() & 1u) << 21) | ((azar() % 5u) << 22) |
                         ((azar() % 6u) << 25));
        cp(&f, 0xA0, 0x10000), cp(&f, 0xB0, 4 + azar() % 12u);
        cp(&f, 0xA4, 0x10800), cp(&f, 0xB4, 2 + azar() % 8u);
        for (k = 0; k < 6; k++) {
            unsigned q = azar() % 6u;
            if (q == 0) bp(&f, 0x41, azar() % 2u);
            else if (q == 1) bp(&f, 0x52, 0x1);
            else if (q == 2) xf1(&f, 0x1009, azar() % 2u);
            else {
                b8(&f, 0x40), b32(&f, 0x20000 + 0x400 * (azar() % 3u)), b32(&f, 0x400);
            }
        }
        doble(&con, &sin, &e1, &e2, &e3, &f);
    }
    CHECK(g_cmp_malos == 0);
    fprintf(stderr, "azar: 200 frames; aciertos acumulados %llu, fallos %llu, invalidadas %llu\n", (unsigned long long)con.acum_aciertos,
            (unsigned long long)con.acum_fallos, (unsigned long long)con.acum_invalidadas);
    CHECK(con.acum_aciertos > 100 && con.acum_invalidadas > 0);
    gxpaq_cerrar(&con), gxpaq_cerrar(&sin);
    gxestado_cerrar(&e1), gxestado_cerrar(&e2), gxestado_cerrar(&e3);
}

/* RKO (28/11/26 00:04) — T9.9a (R): 6. el tope de u16 del lote (gxpaq.c, lote_para: corte_u16). Ninguna .dff ni el sintético de la red
 * pasan de 65536 vértices en un lote (el mutante «> 655360» no lo veía nadie). Una DL de 40000 puntos (POS con índice de 8 bits) llamada dos
 * veces en el mismo frame, con caché (fallo → fresco; acierto → dl_repetir) y sin ella: 80000 vértices con el mismo estado tienen que ir en dos
 * lotes de ≤ 65536, y cada punto tiene que salir con su posición (índices u16 que no dan la vuelta). */
#define U16_N 40000u
static uint32_t u16_cuenta, u16_malos;
static int u16_ver(void* ud, const GxPaqCanPrim* p) {
    const uint32_t e = (u16_cuenta % U16_N) & 0xFFu; /* el elemento del array que lee el punto */
    (void)ud;
    if (p->clase != GXPAQ_PUN || p->v[0].pos[0] != fb((float)e) || p->v[0].pos[1] != fb((float)(2u * e))) u16_malos++;
    u16_cuenta++;
    return 0;
}
static void prueba_u16(void) {
    static Buf f;
    unsigned k, i;
    float m[12];
    memset(RAM, 0, sizeof RAM);
    for (i = 0; i < 256u; i++) w16(0x9000 + 6 * i, i), w16(0x9002 + 6 * i, 2 * i), w16(0x9004 + 6 * i, 3 * i);
    RAM[0x40000] = 0xB8, w16(0x40001, U16_N); /* POINTS, vat 0 */
    for (i = 0; i < U16_N; i++) RAM[0x40003 + i] = (uint8_t)i;
    for (k = 0; k < 2u; k++) {
        GxPaqConfig c;
        uint32_t l;
        memset(&c, 0, sizeof c);
        c.max_paleta = 64, c.cache_dl = (uint8_t)(k == 0), c.cache_kb = 4096;
        memset(&f, 0, sizeof f);
        matriz(m, 0.0f);
        xfm(&f, 0, m, 12);
        cp(&f, 0x50, 2u << 9);         /* POS con índice de 8 bits */
        cp(&f, 0x70, 1u | (3u << 1)); /* XYZ s16, frac 0 */
        cp(&f, 0xA0, 0x9000), cp(&f, 0xB0, 6);
        for (i = 0; i < 2u; i++) b8(&f, 0x40), b32(&f, 0x40000), b32(&f, (3u + U16_N + 31u) & ~31u);
        CHECK(frame1(&f, &c) == GXDEC_OK);
        CHECK(PQ.n_lotes == 2u && PQ.st.corte_u16 == 1u && PQ.st.vertices == 2u * U16_N);
        if (k == 0) CHECK(PQ.st.dl_fallos == 1u && PQ.st.dl_aciertos == 1u);
        for (l = 0; l < PQ.n_lotes; l++) CHECK(PQ.lotes[l].n_vtx <= 65536u);
        u16_cuenta = u16_malos = 0;
        gxpaq_canonico(&PQ, u16_ver, NULL);
        CHECK(u16_cuenta == 2u * U16_N && u16_malos == 0);
        cerrar1();
    }
}

/* RKO (28/11/26 00:05) — T9.9a (R): 7. el último byte de un rango de array que cae JUSTO en el primer byte de un bloque de 512 (gxpaq.c,
 * hv_rango: b1 = (ini + n − 1) / 512). Con elementos de tamaño impar (RGB8, RGBA6, u8 XYZ: 3 bytes) y una base alineada a 32 pasa de verdad;
 * la red no lo pisaba (el mutante «ini + n − 2» salía NO VISTO). CLR0 RGB8 con índice de 8 bits, base 0x9FE0 y paso 3: el elemento 10 acaba en
 * 0xA000 (= 80 · 512). Cambiar ese byte tiene que invalidar la DL y salir igual que sin caché. */
static void prueba_borde(void) {
    static GxPaq con, sin;
    static GxEstado e1, e2, e3;
    GxPaqConfig c1, c2;
    static Buf f;
    float m[12];
    uint32_t p = 0x30000, i;
    memset(&c1, 0, sizeof c1);
    c1.max_paleta = 64, c1.cache_dl = 1, c1.cache_kb = 1024;
    c2 = c1, c2.cache_dl = 0;
    gxpaq_iniciar(&con, &c1), gxpaq_iniciar(&sin, &c2);
    gxestado_iniciar(&e1), gxestado_iniciar(&e2), gxestado_iniciar(&e3);
    memset(RAM, 0, sizeof RAM);
    for (i = 0; i < 33u; i++) RAM[0x9FE0 + i] = (uint8_t)(7u * i + 1u);
    RAM[p++] = 0xB8, w16(p, 11), p += 2; /* POINTS, vat 0: POS u8 XYZ directa + índice de CLR0 */
    for (i = 0; i < 11u; i++) RAM[p++] = (uint8_t)i, RAM[p++] = 1, RAM[p++] = 2, RAM[p++] = (uint8_t)i;
    memset(&f, 0, sizeof f);
    matriz(m, 0.0f);
    xfm(&f, 0, m, 12);
    cp(&f, 0x50, (1u << 9) | (2u << 13));
    cp(&f, 0x70, 1u | (1u << 13) | (1u << 14)); /* POS XYZ u8; CLR0 con formato RGB8 (3 bytes) */
    cp(&f, 0xA2, 0x9FE0), cp(&f, 0xB2, 3);
    b8(&f, 0x40), b32(&f, 0x30000), b32(&f, 64);
    doble(&con, &sin, &e1, &e2, &e3, &f); /* fallo y se graba */
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_aciertos == 1);
    RAM[0xA000] ^= 0x5A; /* el azul del elemento 10: el último byte del rango, el primero de su bloque */
    doble(&con, &sin, &e1, &e2, &e3, &f);
    CHECK(con.st.dl_invalidadas == 1 && con.st.dl_aciertos == 0);
    CHECK(g_cmp_malos == 0);
    gxpaq_cerrar(&con), gxpaq_cerrar(&sin);
    gxestado_cerrar(&e1), gxestado_cerrar(&e2), gxestado_cerrar(&e3);
}

/* RKO (28/11/26 00:08) — T9.9a (R): 8. S2 (gxpaq.c, tlut_cambia): una carga de TLUT fuera de las ranuras por defecto (o más larga que su región)
 * puede pisar la TMEM de una ranura, así que OLVIDA todas; recargar después la ranura con lo mismo que su última carga es otra vez un suceso. La
 * red no lo pisaba (el mutante que no olvida salía NO VISTO). Ranura 0 (tmem 0x200) cargada, D1, carga rara en tmem 0x201 (dentro de la región
 * de la ranura 0), D2, ranura 0 recargada igual que la primera vez, D3: D2 se dibujó con la TMEM pisada y D3 con la recargada → tres lotes. */
static void prueba_tlut_rara(void) {
    static Buf f;
    memset(&f, 0, sizeof f);
    cabecera_simple(&f);
    bp(&f, 0x64, 0x1234);
    bp(&f, 0x65, 0x200u | (16u << 10)); /* GX_TLUT0, 256 entradas */
    tri(&f, 0);
    bp(&f, 0x65, 0x201u | (16u << 10)); /* tmem 0x201: ninguna ranura por defecto (s < 0) */
    tri(&f, 1);
    bp(&f, 0x65, 0x200u | (16u << 10)); /* la ranura 0 otra vez, como la primera */
    tri(&f, 2);
    CHECK(frame1(&f, NULL) == GXDEC_OK);
    CHECK(PQ.n_lotes == 3 && PQ.st.corte_suceso == 2);
    cerrar1();
}

/* RKO (04/12/26 10:43) — T9.13a (A): 9. la VÍA RÁPIDA de la caché de DL (dl_rapido: tramos en bloque, partes «parciales» dibujo a dibujo,
 * «la salida ya está ahí» con el registro del frame anterior; validación por rachas de bloques contra copia) = la vía exacta (sin caché),
 * frame a frame, con la FIFO casi igual de un frame a otro (para que «ya está» trabaje) y cambios de vez en cuando que lo tienen que
 * romper: un dibujo fresco de tamaño variable delante (todo se desplaza), matrices con otro valor (otras ranuras), otro orden de llamadas,
 * estado entre medias, la DL o el array que cambian (un byte). Formatos distintos dentro de la misma DL (dos VAT: tramos que se parten),
 * índice de matriz por vértice y paleta pequeña (tramos parciales). Exige que cada pieza se haya usado (si no, la prueba no prueba nada). */
static void prueba_rapida(void) {
    static GxPaq con, sin;
    static GxEstado e1, e2, e3;
    static Buf f;
    GxPaqConfig c1, c2;
    uint64_t ya_v = 0, ya_m = 0, ya_i = 0, tram = 0, parc = 0, bloque = 0, copia_v = 0;
    unsigned fr, k, d, orden[6], kmat[4], estado[6], pref = 0, mi = 0, mt = 0;
    memset(&c1, 0, sizeof c1);
    c1.max_paleta = 8, c1.cache_dl = 1, c1.cache_kb = 4096;
    c2 = c1, c2.cache_dl = 0;
    gxpaq_iniciar(&con, &c1), gxpaq_iniciar(&sin, &c2);
    gxestado_iniciar(&e1), gxestado_iniciar(&e2), gxestado_iniciar(&e3);
    memset(RAM, 0, sizeof RAM);
    semilla = 777u;
    for (k = 0; k < 0x1000; k++) RAM[0x10000 + k] = (uint8_t)(azar() % 64u);
    for (k = 0; k < 6; k++) orden[k] = k % 4u, estado[k] = 0;
    for (k = 0; k < 4; k++) kmat[k] = k;
    for (fr = 0; fr < 400; fr++) {
        /* las DL: cuatro en 0x30000 + 0x800·d; de 2 a 7 dibujos con VAT 0 o 1 (formatos distintos), PNMTXIDX + POS + TEX0 por índice de 8 bits */
        for (d = 0; d < 4; d++)
            if (fr == 0 || azar() % 40u == 0) {
                uint32_t p = 0x30000 + 0x800 * d, i, n, nd = 2 + azar() % 6u;
                memset(RAM + p, 0, 0x800);
                for (i = 0; i < nd; i++) {
                    static const uint8_t PR[] = {0x80, 0x90, 0x98, 0xA0, 0xA8, 0xB0, 0xB8};
                    RAM[p++] = (uint8_t)(PR[azar() % 7u] | (azar() % 2u)), n = 1 + azar() % 12u, w16(p, n), p += 2;
                    for (; n; n--) RAM[p++] = (uint8_t)(3u * (2u * mi + azar() % 5u)), RAM[p++] = (uint8_t)(azar() % 32u), RAM[p++] = (uint8_t)(azar() % 32u);
                }
                mi = (mi + 1u) % 6u; /* filas de paleta distintas entre DL */
            }
        if (azar() % 30u == 0) RAM[0x10000 + azar() % 0x400u] ^= (uint8_t)(1u + azar() % 255u); /* el array cambia a veces */
        if (azar() % 12u == 0) pref = azar() % 4u;                                                /* el fresco de delante cambia */
        if (azar() % 15u == 0) kmat[azar() % 4u] = azar() % 5u;                                   /* una matriz cambia de valor */
        if (azar() % 25u == 0) orden[azar() % 6u] = azar() % 4u;                                 /* otro orden de llamadas */
        if (azar() % 20u == 0) estado[azar() % 6u] = azar() % 3u;                                /* estado entre llamadas */
        if (azar() % 18u == 0) mt = 3u * (azar() % 6u);                                          /* la matriz de TEX0 por defecto (CP 0x30) */
        memset(&f, 0, sizeof f);
        if (pref) { /* un dibujo fresco delante, POS directa f32 (VAT 2): desplaza todo lo de detrás */
            cp(&f, 0x50, 1u << 9), cp(&f, 0x60, 0), cp(&f, 0x72, 1u | (4u << 1));
            dib(&f, 0x92, 3u * pref);
            for (k = 0; k < 3u * pref; k++) bf(&f, (float)k), bf(&f, 1.0f), bf(&f, 0);
        }
        for (k = 0; k < 16; k++) {
            float m[12];
            matriz(m, (float)kmat[k % 4u]);
            xfm(&f, 4 * 3 * k, m, 12);
        }
        cp(&f, 0x50, 1u | (2u << 9)), cp(&f, 0x60, 2u);
        cp(&f, 0x30, mt << 6), xf1(&f, 0x103F, 1u); /* una texgen: la fila por defecto de TEX0 entra en la clave del plan */
        cp(&f, 0x70, 1u | (3u << 1) | (1u << 21) | (3u << 22));
        cp(&f, 0x71, 0u | (4u << 1) | (0u << 21) | (3u << 22) | (2u << 25));
        cp(&f, 0xA0, 0x10000), cp(&f, 0xB0, 8);
        cp(&f, 0xA4, 0x10800), cp(&f, 0xB4, 4);
        for (k = 0; k < 6; k++) {
            if (estado[k] == 1) bp(&f, 0x41, k & 1u);
            else if (estado[k] == 2) xf1(&f, 0x1009, k & 1u);
            b8(&f, 0x40), b32(&f, 0x30000 + 0x800 * orden[k]), b32(&f, 0x800);
        }
        doble(&con, &sin, &e1, &e2, &e3, &f);
        ya_v += con.st.ya_vtx, ya_m += con.st.ya_mtx, ya_i += con.st.ya_idx, tram += con.st.tramos, parc += con.st.tramos_parciales;
        bloque += con.st.dl_bloque, copia_v += con.st.bytes_copia;
    }
    CHECK(g_cmp_malos == 0);
    fprintf(stderr, "rápida: 400 frames; en bloque %llu, tramos %llu (parciales %llu), ya vtx %llu de %llu B, mtx %llu, idx %llu; invalidadas %llu\n",
            (unsigned long long)bloque, (unsigned long long)tram, (unsigned long long)parc, (unsigned long long)ya_v, (unsigned long long)copia_v,
            (unsigned long long)ya_m, (unsigned long long)ya_i, (unsigned long long)con.acum_invalidadas);
    CHECK(bloque > 500 && tram > 500 && parc > 0 && ya_v > 0 && ya_m > 0 && ya_i > 0 && ya_v < copia_v && con.acum_invalidadas > 0);
    gxpaq_cerrar(&con), gxpaq_cerrar(&sin);
    gxestado_cerrar(&e1), gxestado_cerrar(&e2), gxestado_cerrar(&e3);
}

/* RKO (04/12/26 11:24) — T9.13a (A): 10. TOPE Y LIBERACIÓN de las copias de bloques (gxpaq.h). 16 DL (un bloque cada una, 0x40000 + 0x200·d) con su
 * array propio (dos bloques, 0x60000 + 0x400·d) y tope pequeño. Fase 1 (300 frames): se usan por turnos grupos de dos DL; los grupos que dejan de
 * usarse se podan y SUS COPIAS SE LIBERAN (las copias vivas no pasan de unos pocos grupos; sin liberar, acabarían con las 16) y, mientras no se
 * usan, sus arrays y DL cambian a veces (al volver, la caché tiene que verlo: con caché = sin caché frame a frame). Fase 2 (200 frames): las 16
 * DL en cada frame, más que el tope y todo en uso (y en los 20 primeros: las copias crecen a las 16 DL y, al podar, la memoria tiene que
 * VOLVER: compactar): la poda no libera nada y la HISTÉRESIS impide que se repita cada frame. */
static void prueba_tope(void) {
    static GxPaq con, sin;
    static GxEstado e1, e2, e3;
    static Buf f;
    GxPaqConfig c1, c2;
    unsigned fr, d, k, max_copias = 0, podas1 = 0;
    memset(&c1, 0, sizeof c1);
    c1.max_paleta = 64, c1.cache_dl = 1, c1.cache_kb = 48;
    c2 = c1, c2.cache_dl = 0;
    gxpaq_iniciar(&con, &c1), gxpaq_iniciar(&sin, &c2);
    gxestado_iniciar(&e1), gxestado_iniciar(&e2), gxestado_iniciar(&e3);
    memset(RAM, 0, sizeof RAM);
    semilla = 4242u;
    for (k = 0; k < 16u * 0x400u; k++) RAM[0x60000 + k] = (uint8_t)(azar() % 64u);
    for (d = 0; d < 16u; d++) { /* DL d: dos dibujos de POS por índice de 8 bits */
        uint32_t p = 0x40000 + 0x200 * d, i;
        RAM[p++] = 0x90, w16(p, 6), p += 2;
        for (i = 0; i < 6; i++) RAM[p++] = (uint8_t)(azar() % 32u);
        RAM[p++] = 0x98, w16(p, 4), p += 2;
        for (i = 0; i < 4; i++) RAM[p++] = (uint8_t)(azar() % 32u);
    }
    for (fr = 0; fr < 500; fr++) {
        const unsigned g = (fr / 10u) % 8u;
        float m[12];
        if (fr < 300 && azar() % 6u == 0) { /* algo cambia en un grupo (casi siempre uno que no se está usando) */
            d = 2u * ((g + azar() % 7u) % 8u) + azar() % 2u;
            if (azar() % 2u) RAM[0x60000 + 0x400 * d + azar() % 0x100u] ^= (uint8_t)(1u + azar() % 63u);
            else RAM[0x40000 + 0x200 * d + 3u + azar() % 6u] = (uint8_t)(azar() % 32u);
        }
        memset(&f, 0, sizeof f);
        matriz(m, 1.0f);
        xfm(&f, 0, m, 12);
        cp(&f, 0x50, 2u << 9), cp(&f, 0x70, 1u | (3u << 1)), cp(&f, 0xB0, 6);
        for (d = 0; d < 16u; d++)
            if (fr < 20u || fr >= 300 || d / 2u == g) cp(&f, 0xA0, 0x60000 + 0x400 * d), b8(&f, 0x40), b32(&f, 0x40000 + 0x200 * d), b32(&f, 0x200);
        doble(&con, &sin, &e1, &e2, &e3, &f);
        if (fr >= 100 && fr < 300 && con.st.copias_kb > max_copias) max_copias = con.st.copias_kb;
        if (fr == 299) podas1 = con.acum_podas;
    }
    CHECK(g_cmp_malos == 0);
    fprintf(stderr, "tope: copias como mucho %u KB en la fase 1 (podas %u); fase 2: %u podas en 200 frames, caché %u KB\n", max_copias, podas1,
            con.acum_podas - podas1, con.st.cache_kb);
    CHECK(podas1 >= 10 && max_copias <= 8u && con.acum_podas - podas1 <= 6u && con.acum_invalidadas > 0);
    gxpaq_cerrar(&con), gxpaq_cerrar(&sin);
    gxestado_cerrar(&e1), gxestado_cerrar(&e2), gxestado_cerrar(&e3);
}

int main(void) {
    prueba_formatos();
    prueba_prims();
    prueba_lotes();
    prueba_cache();
    prueba_azar();
    prueba_u16(); /* RKO (28/11/26 00:04) — T9.9a (R) */
    prueba_borde(); /* RKO (28/11/26 00:05) — T9.9a (R) */
    prueba_tlut_rara(); /* RKO (28/11/26 00:08) — T9.9a (R) */
    prueba_rapida();    /* RKO (04/12/26 10:43) — T9.13a (A) */
    prueba_tope();      /* RKO (04/12/26 11:24) — T9.13a (A) */
    (void)ES2;
    if (fallos) {
        fprintf(stderr, "test_gxpaq: %d fallos\n", fallos);
        return 1;
    }
    printf("test_gxpaq: bien\n");
    return 0;
}
