/* RKO (27/11/26 16:47) — T9.8 (A): pruebas de gxestado (port/src/gfx/gxestado.h) SIN aurora ni gxtrad: lo que demuestra que el corte sirve a
 * otro backend. Enlaza solo gxestado.c y gxdec.c (no scon4_gx: ahí está gxtrad). Un «backend de prueba» (un visitante que solo anota)
 * recorre la FIFO completa de gxtrad_prueba.h (que solo usa gxdec.h) y se comprueba lo que el estado le entrega: vértices efectivos,
 * arrays, ranuras de TLUT y el formato de la paleta mapa a mapa, la copia descrita, el fin de frame, los LOAD_INDX. Después: el 16:9
 * (clases ESCENA / HUD / TAL, el marcador, el frame MENÚ, los valores de proyección, viewport y scissor de cada clase y la tabla de
 * perspectivas), las ids y versiones, las funciones puras (ranuras, tamaños de textura, viewport y scissor del juego, copias de Z e
 * intensidad, operaciones lógicas) y que el estado serializable sale igual con el recorrido entero (con y sin visitante, resuelva
 * o no las texturas) que con el análisis, en la FIFO completa y en 200 frames al azar. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gxestado.h"
#include "gxtrad_prueba.h" /* solo gxdec.h: el escritor de FIFO y la FIFO completa */

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static uint8_t* ram;
static GxMemView vista;
static PrFifo fifo;

static uint32_t bits(float f) {
    uint32_t w;
    memcpy(&w, &f, 4);
    return w;
}
static uint32_t be32_prueba(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}
static float flt(uint32_t w) {
    float f;
    memcpy(&f, &w, 4);
    return f;
}

/* ---- el backend de prueba: anota lo que le entrega el estado ---- */
#define MAXD 64
typedef struct {
    int resolver; /* 1: resuelve las texturas en su sitio, como gxtrad */
    uint32_t n_dib, ne[MAXD], clase[MAXD], n_uv;
    uint64_t nec_pos[MAXD], nec_clr[MAXD];
    uint32_t pend[MAXD];
    int tlut_m[MAXD][8], reemit[MAXD][8];
    int tlut_ranura;
    uint32_t tlut_entradas, n_copias, n_pantalla, n_indx;
    GxEstCopia copia;
    uint64_t indx_nec[4];
    unsigned indx_array[4];
} Prueba;

static int visitante(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* c, const GxEstOrden* o) {
    Prueba* p = (Prueba*)ud;
    if (c->tipo == GXDEC_BP && c->reg == 0x65) p->tlut_ranura = o->tlut_ranura, p->tlut_entradas = o->tlut_entradas;
    if (c->tipo == GXDEC_BP && c->reg == 0x52) {
        if (o->copia.pantalla) p->n_pantalla++;
        else p->copia = o->copia, p->n_copias++;
    }
    if (c->tipo == GXDEC_XF_INDX && p->n_indx < 4) p->indx_array[p->n_indx] = o->indx_array, p->indx_nec[p->n_indx++] = o->indx_nec;
    if (c->tipo == GXDEC_DIBUJO && p->n_dib < MAXD) {
        const uint32_t d = p->n_dib++;
        unsigned m;
        CHECK(o->ne > 0);
        p->ne[d] = o->ne, p->clase[d] = o->clase;
        p->nec_pos[d] = o->array_nec[GXDEC_ATTR_POS], p->nec_clr[d] = o->array_nec[GXDEC_ATTR_CLR0];
        if (o->uv_vtx != NULL) p->n_uv++;
        p->pend[d] = 0;
        if (p->resolver) {
            p->pend[d] = gxestado_tex_pendientes(es);
            for (m = 0; m < 8; m++) {
                p->tlut_m[d][m] = -2, p->reemit[d][m] = 0;
                if (p->pend[d] & (1u << m)) p->tlut_m[d][m] = gxestado_tex_tlut(es, r, m, &p->reemit[d][m]);
            }
        }
    }
    return 0;
}

/* el estado serializable y lo que el recorrido deja para el frame siguiente (sin lo que solo es del render) */
static int mismo_estado(const GxEstado* a, const GxEstado* b) {
    unsigned i;
    if (memcmp(&a->dec.r, &b->dec.r, sizeof a->dec.r) != 0) return 0;
    if (a->tex_vista != b->tex_vista || a->tex_sucia != b->tex_sucia || a->fin_frame != b->fin_frame || a->rc != b->rc) return 0;
    if (a->dec.hash != b->dec.hash || a->frame != b->frame) return 0;
    if (a->st.tlut_sin_ranura != b->st.tlut_sin_ranura || a->st.dibujos_quitados != b->st.dibujos_quitados) return 0;
    for (i = 0; i < GXESTADO_NTLUT; i++)
        if (a->tlut[i].dir != b->tlut[i].dir || a->tlut[i].entradas != b->tlut[i].entradas || a->tlut[i].fmt != b->tlut[i].fmt ||
            a->tlut[i].cargada != b->tlut[i].cargada)
            return 0;
    return 1;
}

/* ---- la FIFO completa por el backend de prueba ---- */
static void prueba_completa(void) {
    GxEstado es;
    Prueba p;
    int rc;
    pr_fifo_completa(&fifo, ram);
    gxestado_iniciar(&es);
    memset(&p, 0, sizeof p);
    p.resolver = 1;
    rc = gxestado_frame(&es, fifo.b, fifo.n, &vista, visitante, &p);
    CHECK(rc == GXDEC_OK);
    CHECK(es.frame == 1 && es.rc == GXDEC_OK && es.fin_frame == 1);
    /* dibujos: TRIANGLES 3, QUADS2 4, QUADS 5 → 4, TRIFAN 2 y LINESTRIP 1 quitados, TRIANGLES 4 → 3, POINTS 2 (en la DL) */
    CHECK(p.n_dib == 5);
    CHECK(p.ne[0] == 3 && p.ne[1] == 4 && p.ne[2] == 4 && p.ne[3] == 3 && p.ne[4] == 2);
    CHECK(es.st.dibujos_quitados == 2);
    CHECK(p.clase[0] == GXESTADO_CLASE_TAL);
    /* arrays del primero: POS idx16 con índice máximo 5 y paso 6 → 36; CLR0 idx8 máximo 3, paso 4 → 16; los demás, directos */
    CHECK(p.nec_pos[0] == 36 && p.nec_clr[0] == 16);
    CHECK(p.nec_pos[1] == 0 && p.nec_clr[1] == 0);
    /* TLUT: ranura 3, 256 entradas, en PR_TLUT */
    CHECK(p.tlut_ranura == 3 && p.tlut_entradas == 256);
    CHECK(es.tlut[3].cargada && es.tlut[3].dir == PR_TLUT && es.tlut[3].entradas == 256);
    /* texturas en el primer dibujo: los mapas 0 (RGBA8: sin TLUT) y 5 (C8, ranura 3 con formato 2: cambia y estaba cargada → reemitir) */
    CHECK(p.pend[0] == ((1u << 0) | (1u << 5)));
    CHECK(p.tlut_m[0][0] == -1 && p.reemit[0][0] == 0);
    CHECK(p.tlut_m[0][5] == 3 && p.reemit[0][5] == 1);
    CHECK(es.tlut[3].fmt == 2);
    CHECK(p.pend[1] == 0); /* resueltas: ya no están pendientes */
    CHECK(es.tex_vista == ((1u << 0) | (1u << 5)) && es.tex_sucia == 0);
    /* la copia a textura: origen 16,8, 64×32, RGBA8 con mipmap → destino 32×16, en PR_COPIA; la de pantalla, aparte */
    CHECK(p.n_copias == 1 && p.n_pantalla == 1);
    CHECK(p.copia.x == 16 && p.copia.y == 8 && p.copia.ancho == 64 && p.copia.alto == 32);
    CHECK(p.copia.dst_ancho == 32 && p.copia.dst_alto == 16 && p.copia.mip == 1 && p.copia.fmt == 0x6 && p.copia.fis == PR_COPIA);
    CHECK(p.copia.z == 0 && p.copia.pantalla == 0);
    CHECK(es.copia_pantalla[0] == 0); /* 64×32 no es la copia de pantalla */
    /* LOAD_INDX_A: 2·48 + 12·4 y 1·48 + 4·4 */
    CHECK(p.n_indx == 2 && p.indx_array[0] == 12 && p.indx_nec[0] == 144 && p.indx_nec[1] == 64);
    /* sin 16:9: ninguna clase, ninguna perspectiva fuera de la tabla */
    CHECK(es.st.ancho_dib[0] == 0 && es.st.ancho_dib[1] == 0 && es.st.ancho_dib[2] == 0 && p.n_uv == 0);
    { /* XF 0x1026 = 0: todo en «perspectiva»; las XF de la FIFO cambian el viewport, así que hay varias parejas */
        uint32_t i, dib = 0;
        CHECK(es.n_persp >= 2 && es.persp_fuera == 0);
        for (i = 0; i < es.n_persp; i++) {
            dib += es.persp[i].dibujos;
            CHECK(es.persp[i].k == 1.0f);
        }
        CHECK(dib == 5);
    }
    /* el hash de gxdec del frame no depende de quién visite */
    {
        GxEstado b;
        gxestado_iniciar(&b);
        CHECK(gxestado_frame(&b, fifo.b, fifo.n, &vista, NULL, NULL) == GXDEC_OK);
        CHECK(mismo_estado(&es, &b));
        gxestado_cerrar(&b);
    }
    gxestado_cerrar(&es);
}

/* RKO (27/11/26 19:03) — T9.8 (A2): gxestado_frame POR PASOS (gxestado.h; como gxtrad): un visitante de gxdec que llama a gxestado_orden, al visitante
 * del backend de prueba y a gxestado_orden_fin */
typedef struct {
    GxEstado* es;
    Prueba* p;
} Pasos;
static int pasos_visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    Pasos* q = (Pasos*)ud;
    GxEstOrden o;
    int ret;
    if (!gxestado_orden(q->es, r, c, &o)) return 0;
    ret = q->p != NULL ? visitante(q->p, q->es, r, c, &o) : 0;
    gxestado_orden_fin(q->es, r, c);
    return ret;
}
static int frame_por_pasos(GxEstado* es, const uint8_t* fifo, uint32_t len, Prueba* p) {
    Pasos q;
    q.es = es, q.p = p;
    gxestado_frame_empezar(es, &vista);
    gxestado_frame_acabar(es, gxdec_run(&es->dec, fifo, len, pasos_visitar, &q));
    return es->rc;
}

/* ---- el estado serializable: recorrido (sin visitante, con uno que no resuelve y con uno que sí) frente al análisis ---- */
static void prueba_analisis(void) {
    GxEstado a, b, c, d, e2, e3; /* RKO (27/11/26 19:03) — T9.8 (A2): e2 y e3, por pasos (con el visitante que resuelve y sin visitante) */
    Prueba pb, pc, pe;
    uint64_t s = 0x5EED0098u;
    uint32_t f, distintos = 0;
    gxestado_iniciar(&a), gxestado_iniciar(&b), gxestado_iniciar(&c), gxestado_iniciar(&d), gxestado_iniciar(&e2), gxestado_iniciar(&e3);
    memset(&pb, 0, sizeof pb), memset(&pc, 0, sizeof pc), memset(&pe, 0, sizeof pe);
    pc.resolver = 1, pe.resolver = 1;
    for (f = 0; f < 201; f++) {
        if (f == 0) pr_fifo_completa(&fifo, ram);
        else pr_fifo_azar(&fifo, &s, 300);
        gxestado_frame(&a, fifo.b, fifo.n, &vista, NULL, NULL);
        pb.n_dib = pb.n_indx = 0;
        gxestado_frame(&b, fifo.b, fifo.n, &vista, visitante, &pb);
        pc.n_dib = pc.n_indx = 0;
        gxestado_frame(&c, fifo.b, fifo.n, &vista, visitante, &pc);
        gxestado_analizar(&d, fifo.b, fifo.n, &vista);
        pe.n_dib = pe.n_indx = 0;
        frame_por_pasos(&e2, fifo.b, fifo.n, &pe);
        frame_por_pasos(&e3, fifo.b, fifo.n, NULL);
        /* por pasos, lo mismo que gxestado_frame: el estado, y lo que ve el visitante (dibujos, vértices, arrays, texturas y paletas) */
        if (pe.n_dib != pc.n_dib || pe.n_indx != pc.n_indx || memcmp(pe.ne, pc.ne, pc.n_dib * sizeof pc.ne[0]) != 0 ||
            memcmp(pe.nec_pos, pc.nec_pos, pc.n_dib * sizeof pc.nec_pos[0]) != 0 || memcmp(pe.pend, pc.pend, pc.n_dib * sizeof pc.pend[0]) != 0 ||
            memcmp(pe.tlut_m, pc.tlut_m, pc.n_dib * sizeof pc.tlut_m[0]) != 0 || memcmp(e2.persp, c.persp, sizeof c.persp) != 0 ||
            e2.n_persp != c.n_persp || !mismo_estado(&a, &e2) || !mismo_estado(&a, &e3)) {
            if (distintos++ == 0) fprintf(stderr, "por pasos: distinto en el frame %u\n", f);
        }
        if (!mismo_estado(&a, &b) || !mismo_estado(&a, &c) || !mismo_estado(&a, &d)) {
            if (distintos++ == 0) fprintf(stderr, "estado distinto en el frame %u\n", f);
        }
    }
    CHECK(distintos == 0);
    /* poner + restaurar_registro */
    {
        GxEstado e;
        GxRegFile r = a.dec.r;
        gxestado_iniciar(&e);
        gxestado_poner(&e, &a.dec.r, a.tlut, a.tex_vista);
        CHECK(memcmp(&e.dec.r, &a.dec.r, sizeof r) == 0 && e.tex_vista == a.tex_vista && e.tex_sucia == a.tex_vista);
        CHECK(memcmp(e.tlut, a.tlut, sizeof e.tlut) == 0);
        memset(r.bp + 0x80, 0, 0x40 * sizeof r.bp[0]);
        r.bp[0xA0 + 0x14 + 2] = 0x123; /* image3 del mapa 6 */
        gxestado_restaurar_registro(&e, &r);
        CHECK(e.tex_vista == (1u << 6) && e.tex_sucia == (1u << 6));
        gxestado_cerrar(&e);
    }
    gxestado_cerrar(&a), gxestado_cerrar(&b), gxestado_cerrar(&c), gxestado_cerrar(&d), gxestado_cerrar(&e2), gxestado_cerrar(&e3);
}

/* ---- el 16:9 ---- */
/* POS directo f32 XY (8 bytes) en el VAT 0; matriz 0 = identidad; viewport de pantalla entera */
static void ancho_base(PrFifo* f) {
    static const uint32_t ident[12] = {0x3F800000u, 0, 0, 0, 0, 0x3F800000u, 0, 0, 0, 0, 0x3F800000u, 0};
    uint32_t vp[6];
    pr_cp(f, 0x50, 1u << 9);
    pr_cp(f, 0x60, 0);
    pr_cp(f, 0x70, 4u << 1);
    pr_cp(f, 0x30, 0);
    pr_xf(f, 0, 12, ident);
    vp[0] = bits(320.0f), vp[1] = bits(-240.0f), vp[2] = bits(16777215.0f), vp[3] = bits(662.0f), vp[4] = bits(582.0f), vp[5] = bits(16777215.0f);
    pr_xf(f, 0x101A, 6, vp);
    pr_bp(f, 0x20, (342u + 0u) | ((342u + 0u) << 12));
    pr_bp(f, 0x21, (342u + 479u) | ((342u + 639u) << 12));
    pr_bp(f, 0x59, 171u | (171u << 10));
}
static void proy(PrFifo* f, int orto) {
    uint32_t p[7];
    if (orto) /* x: [0, 640] → [−1, 1]; y: [0, 480] → [1, −1] */
        p[0] = bits(1.0f / 320.0f), p[1] = bits(-1.0f), p[2] = bits(-1.0f / 240.0f), p[3] = bits(1.0f), p[4] = 0, p[5] = bits(1.0f), p[6] = 1;
    else
        p[0] = bits(1.5f), p[1] = bits(0.25f), p[2] = bits(2.0f), p[3] = 0, p[4] = bits(-1.0f), p[5] = bits(-2.0f), p[6] = 0;
    pr_xf(f, 0x1020, 7, p);
}
static void quad(PrFifo* f, float x0, float y0, float x1, float y1) {
    pr_dib(f, 0x80, 0, 4);
    pr32(f, bits(x0)), pr32(f, bits(y0)), pr32(f, bits(x1)), pr32(f, bits(y0));
    pr32(f, bits(x1)), pr32(f, bits(y1)), pr32(f, bits(x0)), pr32(f, bits(y1));
}

static void prueba_ancho(void) {
    const float k = (640.0f / 480.0f) * (1080.0f / 1920.0f);
    GxEstado es;
    Prueba p;
    uint32_t w[7], a, b;
    int32_t sc[4];
    float vp[6];
    gxestado_iniciar(&es);
    CHECK(gxestado_ancho(&es, 1, k) == 1 && es.ancho == 1 && es.ancho_k == k);
    CHECK(gxestado_ancho(&es, 1, k) == 0);
    CHECK(gxestado_ancho(&es, 1, 3.0f) == 1 && es.ancho == 0 && es.ancho_k == 1.0f); /* k fuera de (0, 2]: 4:3 */
    gxestado_ancho(&es, 1, k);
    /* frame 1: perspectiva → ESCENA; ortográfica pequeña → HUD; ortográfica que cubre sin textura → TAL; otro viewport → TAL */
    fifo.n = 0;
    ancho_base(&fifo);
    proy(&fifo, 0);
    quad(&fifo, 0, 0, 1, 1);
    proy(&fifo, 1);
    quad(&fifo, 100, 100, 200, 200);
    quad(&fifo, 0, 0, 640, 480);
    {
        uint32_t v2[6];
        v2[0] = bits(128.0f), v2[1] = bits(-128.0f), v2[2] = bits(16777215.0f), v2[3] = bits(470.0f), v2[4] = bits(470.0f), v2[5] = bits(16777215.0f);
        pr_xf(&fifo, 0x101A, 6, v2);
        quad(&fifo, 0, 0, 1, 1);
    }
    memset(&p, 0, sizeof p);
    CHECK(gxestado_frame(&es, fifo.b, fifo.n, &vista, visitante, &p) == GXDEC_OK);
    CHECK(p.n_dib == 4);
    CHECK(p.clase[0] == GXESTADO_CLASE_ESCENA && p.clase[1] == GXESTADO_CLASE_HUD && p.clase[2] == GXESTADO_CLASE_TAL &&
          p.clase[3] == GXESTADO_CLASE_TAL);
    CHECK(es.st.ancho_dib[0] == 2 && es.st.ancho_dib[1] == 1 && es.st.ancho_dib[2] == 1);
    CHECK(es.st.ancho_frames_menu == 0 && es.st.ancho_imagen == 0);
    CHECK(es.n_persp == 1 && es.persp[0].dibujos == 1 && es.persp[0].vertices == 4 && es.persp[0].k == k);
    /* los valores de cada clase (con el registro del final: ortográfica y viewport de 256) */
    gxestado_ancho_proy(&es, &es.dec.r, GXESTADO_CLASE_ESCENA, w);
    CHECK(flt(w[0]) == (1.0f / 320.0f) * k && flt(w[1]) == -1.0f * k && w[6] == 1);
    gxestado_ancho_proy(&es, &es.dec.r, GXESTADO_CLASE_HUD, w);
    CHECK(w[0] == bits(1.0f / 320.0f) && w[1] == bits(-1.0f));
    gxestado_ancho_vp(&es, &es.dec.r, GXESTADO_CLASE_HUD, w);
    CHECK(flt(w[0]) == 128.0f * k && flt(w[3]) == 662.0f + k * (470.0f - 662.0f) && w[4] == bits(470.0f));
    gxestado_ancho_vp(&es, &es.dec.r, GXESTADO_CLASE_TAL, w);
    CHECK(w[0] == bits(128.0f) && w[3] == bits(470.0f)); /* valores del juego: con los 342, sin el −2 de aurora */
    gxestado_ancho_sc(&es, &es.dec.r, GXESTADO_CLASE_HUD, &a, &b);
    CHECK((a & 0xFFFu) == 342u && (b & 0xFFFu) == 342u + 479u);
    CHECK(((a >> 12) & 0x7FFu) == 342u + 80u && ((b >> 12) & 0x7FFu) == 342u + 559u); /* k = 0,75: 320 ± 240 → 80-559 */
    gxestado_ancho_sc(&es, &es.dec.r, GXESTADO_CLASE_TAL, &a, &b);
    CHECK(a == es.dec.r.bp[0x20] && b == es.dec.r.bp[0x21]);
    gxestado_viewport(&es.dec.r, vp);
    CHECK(vp[0] == 128.0f && vp[3] == 128.0f && vp[4] == 128.0f);
    gxestado_scissor(&es.dec.r, sc);
    CHECK(sc[0] == 0 && sc[1] == 0 && sc[2] == 639 && sc[3] == 479);

    /* frame 2: el marcador estirado → la ortográfica pequeña va TAL (y cuenta); una imagen con textura propia que cubre → HUD e imagen */
    gxestado_marcador(&es, 1);
    fifo.n = 0;
    ancho_base(&fifo);
    proy(&fifo, 1);
    quad(&fifo, 100, 100, 200, 200);
    pr_bp(&fifo, 0x41, 8u);                 /* escribe color */
    pr_bp(&fifo, 0x00, 0);                  /* una etapa del TEV */
    pr_bp(&fifo, 0x28, 0x40u);              /* etapa 0: mapa 0, coordenada 0, con textura */
    pr_bp(&fifo, 0x94, PR_TEX >> 5);        /* image3 del mapa 0: no es una copia de pantalla */
    quad(&fifo, 0, 0, 640, 480);
    quad(&fifo, 100, 100, 200, 200);        /* después de la imagen: al centro aunque esté estirado */
    memset(&p, 0, sizeof p);
    CHECK(gxestado_frame(&es, fifo.b, fifo.n, &vista, visitante, &p) == GXDEC_OK);
    CHECK(p.n_dib == 3);
    CHECK(p.clase[0] == GXESTADO_CLASE_TAL && p.clase[1] == GXESTADO_CLASE_HUD && p.clase[2] == GXESTADO_CLASE_HUD);
    CHECK(es.st.ancho_estirados == 1 && es.st.ancho_hud_estirado == 1 && es.st.ancho_imagen == 1);
    CHECK(es.ancho_imagen_ant == 1);

    /* frame 3: MENÚ (el anterior pintó una imagen) → la perspectiva va al centro */
    fifo.n = 0;
    ancho_base(&fifo);
    proy(&fifo, 0);
    quad(&fifo, 0, 0, 1, 1);
    memset(&p, 0, sizeof p);
    CHECK(gxestado_frame(&es, fifo.b, fifo.n, &vista, visitante, &p) == GXDEC_OK);
    CHECK(p.n_dib == 1 && p.clase[0] == GXESTADO_CLASE_HUD && es.st.ancho_frames_menu == 1 && es.ancho_imagen_ant == 0);

    /* frame 4: la copia de pantalla (0,0 640×480) y su lectura con coordenadas de pantalla: uv corregidas en el HUD */
    fifo.n = 0;
    ancho_base(&fifo);
    pr_bp(&fifo, 0x49, 0);
    pr_bp(&fifo, 0x4A, 639u | (479u << 10));
    pr_bp(&fifo, 0x4B, PR_COPIA >> 5);
    pr_bp(&fifo, 0x52, 6u << 4);
    memset(&p, 0, sizeof p);
    CHECK(gxestado_frame(&es, fifo.b, fifo.n, &vista, visitante, &p) == GXDEC_OK);
    CHECK(es.copia_pantalla[0] == PR_COPIA && p.n_copias == 1 && p.copia.ancho == 640);
    {
        /* POS f32 XY + TEX0 directo f32 ST; texgen 0 desde TEX0 con la identidad; etapa 0 lee el mapa 0 = la copia */
        uint32_t tg = 5u << 7;
        fifo.n = 0;
        ancho_base(&fifo);
        pr_cp(&fifo, 0x50, 1u << 9);
        pr_cp(&fifo, 0x60, 1u);
        pr_cp(&fifo, 0x70, (4u << 1) | (1u << 21) | (4u << 22));
        pr_cp(&fifo, 0x30, 60u << 6);
        pr_xf(&fifo, 0x1040, 1, &tg);
        proy(&fifo, 1);
        pr_bp(&fifo, 0x41, 8u);
        pr_bp(&fifo, 0x00, 1u); /* un texgen, una etapa */
        pr_bp(&fifo, 0x28, 0x40u);
        pr_bp(&fifo, 0x94, PR_COPIA >> 5);
        pr_dib(&fifo, 0x80, 0, 4);
        pr32(&fifo, bits(100)), pr32(&fifo, bits(100)), pr32(&fifo, bits(0.0f)), pr32(&fifo, bits(0.0f));
        pr32(&fifo, bits(200)), pr32(&fifo, bits(100)), pr32(&fifo, bits(1.0f)), pr32(&fifo, bits(0.0f));
        pr32(&fifo, bits(200)), pr32(&fifo, bits(200)), pr32(&fifo, bits(1.0f)), pr32(&fifo, bits(1.0f));
        pr32(&fifo, bits(100)), pr32(&fifo, bits(200)), pr32(&fifo, bits(0.0f)), pr32(&fifo, bits(1.0f));
        memset(&p, 0, sizeof p);
        CHECK(gxestado_frame(&es, fifo.b, fifo.n, &vista, visitante, &p) == GXDEC_OK);
        CHECK(p.n_dib == 1 && p.clase[0] == GXESTADO_CLASE_HUD && p.n_uv == 1 && es.st.ancho_uv == 1 && es.st.ancho_uv_no == 0);
        CHECK(es.vbuf != NULL && flt(be32_prueba(es.vbuf + 8)) == 0.5f + k * (0.0f - 0.5f) &&
              flt(be32_prueba(es.vbuf + 16 + 8)) == 0.5f + k * (1.0f - 0.5f));
    }
    /* 4:3 otra vez: sin clases */
    gxestado_ancho(&es, 0, k);
    memset(&p, 0, sizeof p);
    CHECK(gxestado_frame(&es, fifo.b, fifo.n, &vista, visitante, &p) == GXDEC_OK);
    CHECK(p.clase[0] == GXESTADO_CLASE_TAL && p.n_uv == 0 && es.st.ancho_dib[1] + es.st.ancho_dib[2] == 0);
    gxestado_cerrar(&es);
}

/* ---- ids, versiones y funciones puras ---- */
static void prueba_ids_y_puras(void) {
    GxEstado es;
    uint32_t k1[GXESTADO_NCLAVE] = {1, 0x4000, 6, 8, 8, 0, 0, 0}, k2[GXESTADO_NCLAVE] = {2, 0x6000, 1, 256, 0, 0, 0, 0}, i;
    GxEstId *e1, *e2;
    uint32_t v1;
    GxRegFile r;
    GxEstCopia c;
    gxestado_iniciar(&es);
    e1 = gxestado_id(&es, k1);
    e2 = gxestado_id(&es, k2);
    CHECK(e1 != NULL && e2 != NULL && e1->id == 1 && e2->id == 1);
    k1[1] = 0x4100;
    CHECK(gxestado_id(&es, k1)->id == 2);
    k1[1] = 0x4000;
    CHECK(gxestado_id(&es, k1)->id == 1);
    for (i = 0; i < 1000; i++) { /* la tabla crece y las ids siguen */
        k1[1] = 0x10000u + i;
        CHECK(gxestado_id(&es, k1)->id == 3 + i);
    }
    k1[1] = 0x4000;
    e1 = gxestado_id(&es, k1);
    CHECK(e1->id == 1);
    es.frame = 7;
    v1 = gxestado_version(&es, e1, ram + 0x4000, 256);
    CHECK(v1 == gxestado_hash(ram + 0x4000, 256) && es.st.bytes_hash == 256);
    ram[0x4000] ^= 0xFF; /* mismo frame: no se recalcula */
    CHECK(gxestado_version(&es, e1, ram + 0x4000, 256) == v1 && es.st.bytes_hash == 256);
    es.frame = 8;
    CHECK(gxestado_version(&es, e1, ram + 0x4000, 256) != v1 && es.st.bytes_hash == 512);
    ram[0x4000] ^= 0xFF;
    CHECK(gxestado_hash(ram, 13) == gxestado_hash(ram, 13) && gxestado_hash(ram, 13) != gxestado_hash(ram, 12));
    gxestado_cerrar(&es);

    CHECK(gxestado_ranura_tlut(0x200) == 0 && gxestado_ranura_tlut(0x2F0) == 15 && gxestado_ranura_tlut(0x300) == 16);
    CHECK(gxestado_ranura_tlut(0x3C0) == 19 && gxestado_ranura_tlut(0x201) == -1 && gxestado_ranura_tlut(0x1F0) == -1);
    CHECK(gxestado_ranura_tlut(0x400 | 0x230) == 3); /* solo los 10 bits del desplazamiento */
    CHECK(gxestado_tam_textura(0x6, 8, 8, 1) == 256 && gxestado_tam_textura(0x9, 8, 4, 1) == 32);
    CHECK(gxestado_tam_textura(0xE, 16, 16, 2) == 128 + 32 && gxestado_tam_textura(0x6, 1, 1, 40) == 40 * 64);
    CHECK(gxestado_tam_textura(0x7, 8, 8, 1) == 0 && gxestado_tam_textura(0xF, 8, 8, 1) == 0);
    CHECK(gxestado_bp_mapa(0) == 0x80 && gxestado_bp_mapa(3) == 0x83 && gxestado_bp_mapa(4) == 0xA0 && gxestado_bp_mapa(7) == 0xA3);
    CHECK(gxestado_vertices(0x80, 7) == 4 && gxestado_vertices(0x88, 3) == 0 && gxestado_vertices(0x90, 8) == 6);
    CHECK(gxestado_vertices(0x98, 2) == 0 && gxestado_vertices(0xA0, 3) == 3 && gxestado_vertices(0xA8, 3) == 2);
    CHECK(gxestado_vertices(0xB0, 1) == 0 && gxestado_vertices(0xB0, 2) == 2 && gxestado_vertices(0xB8, 1) == 1);
    memset(&r, 0, sizeof r);
    r.xf_mem[5] = 0x1234, r.xf_reg[0x26] = 0x5678;
    CHECK(gxestado_xf_palabra(&r, 5) == 0x1234 && gxestado_xf_palabra(&r, 0x1026) == 0x5678 && gxestado_xf_palabra(&r, 0x800) == 0);
    CHECK(gxestado_xf_palabra(&r, 0x1058) == 0);
    /* copias: de Z (PE en Z24) y de intensidad */
    r.bp[0x49] = 0, r.bp[0x4A] = 255u | (127u << 10), r.bp[0x4B] = 0x100, r.bp[0x43] = 3;
    gxestado_copia(&r, 6u << 4, &c);
    CHECK(c.z == 1 && c.fmt == 0x16 && c.ancho == 256 && c.alto == 128 && c.fis == 0x2000 && c.mip == 0 && c.pantalla == 0);
    r.bp[0x43] = 0;
    gxestado_copia(&r, (1u << 4) | (3u << 15) | (1u << 9), &c);
    CHECK(c.z == 0 && c.fmt == 0x1 && c.dst_ancho == 128 && c.dst_alto == 64);
    gxestado_copia(&r, (6u << 4) | (3u << 15), &c);
    CHECK(c.fmt == 0x26);
    gxestado_copia(&r, 1u << 14, &c);
    CHECK(c.pantalla == 1);
    /* operaciones lógicas. RKO (02/12/26 22:35) — T9.10c (A): la tabla reescrita desde GX (gxestado.c): COPY sin mezcla; REVOR (11) como COPY;
     * AND (1) = D·S (mezcla, origen 0, destino SRCCLR); SET (15) = S + D */
    CHECK(gxestado_logicop_aprox(3)[0] == 0 && gxestado_logicop_aprox(11)[0] == 0);
    CHECK(gxestado_logicop_aprox(1)[0] == 1 && gxestado_logicop_aprox(1)[2] == 0 && gxestado_logicop_aprox(1)[3] == 2);
    CHECK(gxestado_logicop_aprox(15)[0] == 1 && gxestado_logicop_aprox(15)[2] == 1 && gxestado_logicop_aprox(15)[3] == 1);
    /* scissor con el desplazamiento del SDK por defecto (h = 171) y con otro */
    r.bp[0x20] = (342u + 10u) | ((342u + 20u) << 12), r.bp[0x21] = (342u + 100u) | ((342u + 200u) << 12), r.bp[0x59] = 171u | (171u << 10);
    {
        int32_t sc[4];
        gxestado_scissor(&r, sc);
        CHECK(sc[0] == 20 && sc[1] == 10 && sc[2] == 200 && sc[3] == 100);
        r.bp[0x59] = 181u | (176u << 10); /* desplazamiento (20, 10) */
        gxestado_scissor(&r, sc);
        CHECK(sc[0] == 0 && sc[1] == 0 && sc[2] == 180 && sc[3] == 90);
    }
    /* RKO (27/11/26 19:20) — T9.8 (R): lo que un BP de textura hace a los mapas (gxestado_bp_textura, el atajo en línea de A2): mode0, mode1, image0,
     * image3 y tlut ensucian el mapa; image3 además lo marca como visto; image1 e image2 (TMEM) no tocan nada. La red de .dff no ve
     * la tlut sola (HSD escribe el texobj entero): sin esto, quitar la clase 6 pasaba la red y los ctest (mutante r3 de R) */
    {
        GxEstado t;
        memset(&t, 0, sizeof t);
        gxestado_bp_textura(&t, 0x98); /* tlut del mapa 0 */
        CHECK(t.tex_sucia == 0x01u && t.tex_vista == 0);
        gxestado_bp_textura(&t, 0xBB); /* tlut del mapa 7 */
        CHECK(t.tex_sucia == 0x81u && t.tex_vista == 0);
        gxestado_bp_textura(&t, 0x8D); /* image1 del mapa 1 */
        gxestado_bp_textura(&t, 0x92); /* image2 del mapa 2 */
        gxestado_bp_textura(&t, 0x9C); /* fuera de los mapas */
        CHECK(t.tex_sucia == 0x81u && t.tex_vista == 0);
        gxestado_bp_textura(&t, 0x95); /* image3 del mapa 1 */
        CHECK(t.tex_sucia == 0x83u && t.tex_vista == 0x02u);
        gxestado_bp_textura(&t, 0xA6); /* mode1 del mapa 6 */
        gxestado_bp_textura(&t, 0x8B); /* image0 del mapa 3 */
        gxestado_bp_textura(&t, 0xA4 - 4 + 1); /* mode0 del mapa 5 */
        CHECK(t.tex_sucia == 0xEBu && t.tex_vista == 0x02u);
    }
}

int main(void) {
    (void)pr64, (void)pr_bytes; /* piezas de gxtrad_prueba.h que esta prueba no usa */
    ram = (uint8_t*)malloc(PR_RAM_TAM);
    if (ram == NULL) return 1;
    pr_ram_llenar(ram);
    vista.base = ram, vista.size = PR_RAM_TAM;
    prueba_completa();
    prueba_analisis();
    prueba_ancho();
    prueba_ids_y_puras();
    free(ram);
    if (fallos) {
        fprintf(stderr, "test_gxestado: %d fallos\n", fallos);
        return 1;
    }
    printf("test_gxestado: OK\n");
    return 0;
}
