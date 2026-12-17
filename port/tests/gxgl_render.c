/* RKO (02/12/26 22:02) — T9.10c (A): gxgl_render, el RENDER SIN VENTANA de frames enteros de .dff con gxgl (GLES2 sobre EGL sin superficie, como
 * port/tests/gxsomb_banco.c: EGL_MESA_platform_surfaceless; radeonsi o, con LIBGL_ALWAYS_SOFTWARE=1, llvmpipe). Nunca abre ventana ni pantalla.
 *
 *   gxgl_render [opciones] FICHERO.dff…          (o --tsv F: líneas «id <TAB> ruta.dff <TAB> n_frames <TAB> lote», el lotes.tsv de B)
 *   --lote L       frames que se sacan (desde 0; «0,15,30» o rangos con paso «0-59/5», como dffview --lote); sin --lote, ninguno
 *   --png DIR      DIR/<id>_fNNNN.png: el EFB desde 0,0, 640×480 RGB (lo que coge la captura canónica de aurora a escala 1)
 *   --ids DIR      DIR/<id>_fNNNN_ids.png: segundo render (otro GxGl con su estado) con la salida = n.º de dibujo + 1 (R·65536 + G·256 + B)
 *   --z DIR        DIR/<id>_fNNNN_z.png: otro render con la salida = la z de 24 bits del fragmento que queda (R alta, G, B); sin mezcla
 *   --quitar-dibujos F  TSV «frame <TAB> dibujo» (n.º de gxdec; o «id <TAB> frame <TAB> dibujo» con --tsv): no se pintan en ningún render
 *   --estado F     TSV del estado GL de cada dibujo de los frames del lote (gxgl.h, la fila de AVISOS 21:49)
 *   --dibujos F    TSV por dibujo de los frames del lote (lote, vértices, clave, paleta, mapas, marcas)
 *   --coste F      TSV por frame (TODOS): lotes, dibujos, llamadas, cambios, programas, paleta, memo, ns
 *   --claves F     TSV por .dff: clave, paleta (8/64), salida, lotes, frames donde sale (la lista de precalentado)
 *   --censo F      TSV por .dff: operaciones lógicas, marcas, copias, lotes con paleta 8/64
 *   --memo N       0 describir siempre, 1 memo de gxtev, 2 memo + tev_cambia de gxpaq (por defecto 2)
 *   --comprobar-memo   además describe siempre y compara (st.memo_mal tiene que ser 0)
 *   --pal-peq N    paleta pequeña (por defecto 8; 0 = solo 64)
 *   --copia-blanca diagnóstico: lo que lee el destino de una copia del EFB, blanco opaco (las copias son de T9.11)
 *   --cmpr-gx      diagnóstico: los CMPR decodificados como GX en la CPU (aurora también) en vez de BC1 en la GPU (lo de la Vita)
 *   --z-aurora     diagnóstico: Z en float de 32 bits e invertida, como aurora (ES3: no es lo de la Vita)
 *   --clr-blanco   diagnóstico: color de vértice ausente = blanco (Dolphin) en vez de 0 (contrato y aurora)
 *   --sin-gl       sin llamadas de GL (la CPU: gxpaq + gxtex sin subir + describir + uniformes)
 *   --rondas N     pasa cada .dff N veces (el coste: mediana por frame en la última; la caché de DL y de texturas, calientes desde la 2.ª)
 * RKO (03/12/26 01:34) — T9.11 (A): copias del EFB, escala, aspecto, presentación, ritmo y GXPeekZ (gxgl.h, «YA HACE»; AVISOS de build/t911 01:20-01:27):
 *   POR DEFECTO las copias del EFB a textura y la del XFB están ENCENDIDAS (cfg.copias = cfg.xfb = 1); --sin-copias = lo de T9.10c
 *   --escala E     EFB físico de gxgl_tam(E, aspecto) (alto = lround(480·E)); sin --escala ni --aspecto, 640×528 como en T9.10c
 *   --aspecto A    4:3 (por defecto) o W:H (16:9 de la Vita = 960:544): gxestado_ancho(es, 1, k = (640/480)·(alto/ancho)) y marcador normal en cada frame
 *   --png DIR      ahora al tamaño físico de los 640×480 lógicos (gxgl_copia_rect): 640×480 a escala 1 en 4:3, 960×544 a 1,1333 en 960:544
 *   --copias DIR   por copia de los frames del lote: <id>_fNNNN_cKK_efb.png (EFB RGBA antes), _dst.png (el destino tal cual), _tras.png (tras el
 *                  borrado, si borra) y con --z-legible _z.png / _ztras.png (z de 24 bits en RGB); DIR/<id>_copias.tsv con los registros crudos
 *   --copias-lista F   TSV de TODAS las copias (todos los frames): el censo de las copias
 *   --antiparpadeo el filtro vertical de las copias (SCON4_VENTANA_ANTIPARPADEO / dffview --antiparpadeo)
 *   --copia-aurora diagnóstico: los formatos como aurora (565 sin cuantizar…)
 *   --z-legible    la Z como textura (GL_OES_depth_texture + packed_depth_stencil): --copias con Z y --peekz
 *   --pantalla DIR <id>_fNNNN_pant.png: gxgl_presentar a --pantalla-tam WxH (960x544) con --pantalla-filtro lin|near (lin)
 *   --ritmo F      TSV del ritmo simulado (sin vsync): por vblank de la pantalla (--hz-pantalla, 60) el frame que se ve con el juego a 59,94
 *                  (60000/1001) y anclado a la pantalla, y por frame del .dff las copias al XFB (0 = se repite el anterior; 2 = la última)
 *   --peekz N      GXPeekZ de prueba en los frames del lote: N puntos lógicos (pseudoaleatorios fijos) frente a la Z leída entera (--z-legible)
 *   --captura-aurora  --png como la captura nativa de aurora (gxgl_captura_aurora): a escala < 1 pasa por la misma copia reducida y reescalada
 *                  que la referencia (544×408 y 720×408); a escala ≥ 1, lo mismo que sin ella
 * Código: 0 bien; 1 error (GL, compilación, PNG); 77 sin EGL/GLES o sin .dff. */
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2.h>
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxestado.h"
#include "gxgl.h"

static int egl_iniciar(void) {
    PFNEGLGETPLATFORMDISPLAYEXTPROC gpd = (PFNEGLGETPLATFORMDISPLAYEXTPROC)eglGetProcAddress("eglGetPlatformDisplayEXT");
    EGLDisplay dpy = gpd ? gpd(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, NULL) : EGL_NO_DISPLAY;
    const EGLint at[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT, EGL_NONE};
    const EGLint ca[] = {EGL_CONTEXT_MAJOR_VERSION, 2, EGL_NONE};
    EGLConfig cfg;
    EGLContext ctx;
    EGLint n = 0;
    if (dpy == EGL_NO_DISPLAY || !eglInitialize(dpy, NULL, NULL)) return 0;
    if (!eglChooseConfig(dpy, at, &cfg, 1, &n) || n < 1) return 0;
    if (!eglBindAPI(EGL_OPENGL_ES_API)) return 0;
    ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ca);
    if (ctx == EGL_NO_CONTEXT || !eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, ctx)) return 0;
    fprintf(stderr, "gxgl_render: %s (%s)\n", (const char*)glGetString(GL_RENDERER), (const char*)glGetString(GL_VERSION));
    return 1;
}

/* ---- --lote (la sintaxis de dffview) ---- */
static void lote_leer(const char* s, uint8_t* m, uint32_t n) {
    while (*s) {
        char* e;
        long a = strtol(s, &e, 10), b = a, k = 1;
        if (e == s) break;
        s = e;
        if (*s == '-') b = strtol(s + 1, &e, 10), s = e;
        if (*s == '/') k = strtol(s + 1, &e, 10), s = e;
        if (k < 1) k = 1;
        for (; a <= b; a += k)
            if (a >= 0 && (uint32_t)a < n) m[a] = 1;
        if (*s == ',') s++;
    }
}

static int png(const char* ruta, const uint8_t* rgba, uint32_t w, uint32_t h, int rgb) {
    png_image im;
    memset(&im, 0, sizeof im);
    im.version = PNG_IMAGE_VERSION, im.width = w, im.height = h, im.format = rgb ? PNG_FORMAT_RGB : PNG_FORMAT_RGBA;
    if (rgb) { /* RGBA → RGB en el sitio */
        uint32_t i;
        uint8_t* p = (uint8_t*)rgba;
        for (i = 0; i < w * h; i++) p[3 * i] = rgba[4 * i], p[3 * i + 1] = rgba[4 * i + 1], p[3 * i + 2] = rgba[4 * i + 2];
    }
    if (!png_image_write_to_file(&im, ruta, 0, rgba, 0, NULL)) return fprintf(stderr, "gxgl_render: no puedo escribir %s\n", ruta), 0;
    return 1;
}

static FILE *f_est, *f_dib, *f_coste, *f_claves, *f_censo;
/* --quitar-dibujos: (id, frame, dibujo) ordenados */
typedef struct Quitar { char id[96]; uint32_t frame, dib; } Quitar;
static Quitar* g_q;
static uint32_t g_nq;
static int cmp_q(const void* a, const void* b) {
    const Quitar *x = (const Quitar*)a, *y = (const Quitar*)b;
    int c = strcmp(x->id, y->id);
    if (c) return c;
    if (x->frame != y->frame) return x->frame < y->frame ? -1 : 1;
    return x->dib < y->dib ? -1 : x->dib > y->dib;
}
static int leer_quitar(const char* ruta) {
    FILE* f = fopen(ruta, "r");
    char l[1024];
    uint32_t cap = 0;
    if (!f) return 0;
    while (fgets(l, sizeof l, f)) {
        char* c[3];
        int n = 0;
        char* t = strtok(l, "\t\r\n");
        if (!t || t[0] == '#') continue;
        while (t && n < 3) c[n++] = t, t = strtok(NULL, "\t\r\n");
        if (g_nq == cap) g_q = (Quitar*)realloc(g_q, (cap = cap ? 2u * cap : 1024u) * sizeof *g_q);
        memset(&g_q[g_nq], 0, sizeof g_q[g_nq]);
        if (n == 3) snprintf(g_q[g_nq].id, sizeof g_q[g_nq].id, "%s", c[0]), g_q[g_nq].frame = (uint32_t)atol(c[1]), g_q[g_nq].dib = (uint32_t)atol(c[2]);
        else if (n == 2) g_q[g_nq].frame = (uint32_t)atol(c[0]), g_q[g_nq].dib = (uint32_t)atol(c[1]);
        else continue;
        g_nq++;
    }
    fclose(f);
    qsort(g_q, g_nq, sizeof *g_q, cmp_q);
    return 1;
}
/* los dibujos a quitar de (id, frame): los de ese id y los sin id («»), en una lista ordenada */
static uint32_t* g_ql;
static uint32_t g_ql_cap;
static uint32_t quitar_de(const char* id, uint32_t frame) {
    uint32_t i, n = 0;
    for (i = 0; i < g_nq; i++)
        if ((g_q[i].id[0] == 0 || !strcmp(g_q[i].id, id)) && g_q[i].frame == frame) {
            if (n == g_ql_cap) g_ql = (uint32_t*)realloc(g_ql, (g_ql_cap = g_ql_cap ? 2u * g_ql_cap : 256u) * sizeof *g_ql);
            g_ql[n++] = g_q[i].dib;
        }
    { /* ordenadas (puede haber de dos orígenes) */
        uint32_t a, b;
        for (a = 1; a < n; a++)
            for (b = a; b > 0 && g_ql[b - 1] > g_ql[b]; b--) {
                const uint32_t t = g_ql[b];
                g_ql[b] = g_ql[b - 1], g_ql[b - 1] = t;
            }
    }
    return n;
}
static const char* g_id;
static uint32_t g_frame;
static void cb_estado(void* ud, const GxGlDibInfo* d) {
    const GxGlEstado* e = d->est;
    (void)ud;
    fprintf(f_est, "%s\t%u\t%u\t%u\t%u\t0x%04X\t0x%04X\t0x%04X\t0x%04X\t0x%04X\t0x%04X\t%u%u%u%u\t%u\t%u\t%u\t%u\t0x%04X\t%u\t%.9g\t%.9g\t%u\t0x%04X\t0x%04X\t%d\t%d\t%d\t%d\t%.9g\t%.9g\t%.9g\t%.9g\t%u\t0x%X\n",
            g_id, g_frame, d->dibujo, d->lote, e->blend, e->eq_rgb, e->eq_a, e->src_rgb, e->dst_rgb, e->src_a, e->dst_a, e->mask[0], e->mask[1],
            e->mask[2], e->mask[3], e->logic, e->op, e->salida, e->z_test, e->z_func, e->z_escribe, e->z_cerca, e->z_lejos, e->cull, e->cara,
            GXGL_CW, e->sc_x, e->sc_y, e->sc_w, e->sc_h, e->vp_x, e->vp_y, e->vp_w, e->vp_h, e->fmt_pix, d->marcas);
}
static void cb_dib(void* ud, const GxGlDibInfo* d) {
    unsigned m;
    (void)ud;
    fprintf(f_dib, "%s\t%u\t%u\t%u\t%u\t0x%02X\t%016llx\t%u\t%u\t0x%X\t0x%02X", g_id, g_frame, d->dibujo, d->lote, d->vtx, d->prim, (unsigned long long)d->clave,
            d->pal_peq ? 8u : 64u, d->clase, d->marcas, d->mapas);
    for (m = 0; m < 8; m++)
        if (d->mapas & (1u << m))
            fprintf(f_dib, "\t%u:%08X:%u:%ux%u:%06X:%u", m, d->tex_fis[m], d->tex_fmt[m], d->tex_w[m], d->tex_h[m], d->tex_mode0[m], d->tex_niv[m]);
    fputc('\n', f_dib);
}

/* las claves de un .dff (lista de precalentado): (clave, paleta, salida) → lotes y frames */
typedef struct Clave { uint64_t k; unsigned pal, sal; uint64_t lotes; uint32_t frames, ult; } Clave;
static Clave* g_cl;
static uint32_t g_ncl, g_capcl;
static void cb_clave(void* ud, uint64_t k, unsigned pal, unsigned sal, unsigned lotes) {
    uint32_t i;
    (void)ud;
    for (i = 0; i < g_ncl; i++)
        if (g_cl[i].k == k && g_cl[i].pal == pal && g_cl[i].sal == sal) break;
    if (i == g_ncl) {
        if (g_ncl == g_capcl) g_cl = (Clave*)realloc(g_cl, (g_capcl = g_capcl ? 2u * g_capcl : 256u) * sizeof *g_cl);
        memset(&g_cl[i], 0, sizeof g_cl[i]);
        g_cl[i].k = k, g_cl[i].pal = pal, g_cl[i].sal = sal, g_cl[i].ult = 0xFFFFFFFFu;
        g_ncl++;
    }
    g_cl[i].lotes += lotes;
    if (g_cl[i].ult != g_frame) g_cl[i].frames++, g_cl[i].ult = g_frame;
}

typedef struct Opc {
    const char *lote, *png, *ids, *z;
    GxGlCfg cfg;
    unsigned rondas;
    /* RKO (03/12/26 01:34) — T9.11 (A) */
    const char *copias, *pantalla;
    float k169;           /* 16:9: k de gxestado_ancho (0 = 4:3) */
    uint32_t pw, ph;      /* --pantalla-tam */
    int plin;             /* --pantalla-filtro lin */
    uint32_t peekz;       /* --peekz N */
    double hz_pant;       /* --hz-pantalla */
    int captura_aurora;   /* --captura-aurora: --png como la captura nativa de aurora (gxgl_captura_aurora) */
    uint32_t peekz_dib;   /* --peekz-dib D: gxgl_peekz_pedir antes del dibujo D (con --z: frente al render de Z sin los dibujos ≥ D) */
    int z_escrita;        /* --z-escrita: el render de --z solo pinta donde se escribe la Z (= el búfer de Z; gxgl.h, ids 3) */
} Opc;
static uint16_t pz_xy[128];

/* ---- RKO (03/12/26 01:34) — T9.11 (A): las copias para el oráculo de B (cfg.cb_copia) y el censo ---- */
static const char* g_copias_dir;
static int g_sel, g_ult;
static FILE *f_ctsv, *f_clist, *f_ritmo;
static uint8_t* g_buf;
static size_t g_buf_cap;
static uint8_t* buf(size_t n) {
    if (n > g_buf_cap) {
        free(g_buf);
        g_buf = (uint8_t*)malloc(n);
        g_buf_cap = g_buf ? n : 0;
    }
    return g_buf;
}
static int png(const char* ruta, const uint8_t* rgba, uint32_t w, uint32_t h, int rgb);
static void cb_copia(void* ud, GxGl* g, const GxGlCopiaInfo* c) {
    const uint32_t W = g->cfg.ancho, H = g->cfg.alto;
    char r[1024];
    uint8_t* b;
    unsigned k;
    (void)ud;
    if (c->fase == 0 && f_clist && g_ult && g_frame != 0xFFFFFFFFu)
        fprintf(f_clist, "%s\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t0x%02X\t%u\t%u\t%08X\t%u\t%u\t%u\t%u\t%u\t%u\n", g_id, g_frame, c->n, c->c.pantalla, c->c.x,
                c->c.y, c->c.ancho, c->c.alto, c->c.dst_ancho, c->c.dst_alto, c->c.fmt, c->c.mip, (c->c.cpv >> 11) & 1u, c->c.fis, c->hecha, c->dst_w,
                c->dst_h, c->c.z, (c->c.cpv >> 7) & 3u, (c->c.cpv >> 10) & 1u);
    if (!g_copias_dir || !g_sel) return;
    if ((b = buf((size_t)W * H * 4u + (size_t)c->dst_w * c->dst_h * 4u)) == NULL) return;
    if (c->fase == 0) {
        if (f_ctsv) {
            fprintf(f_ctsv, "%u\t%u", g_frame, c->n);
            for (k = 0; k < 12u; k++) fprintf(f_ctsv, "\t0x%06X", c->bp[k]);
            fprintf(f_ctsv, "\t0x%06X\t0x%06X\t%.9g\t%.9g\t%d\t%d\t%d\t%d\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t0x%02X\t%u\n", c->bp40, c->bp41, c->ex, c->ey,
                    c->rect[0], c->rect[1], c->rect[2], c->rect[3], c->dst_w, c->dst_h, W, H, c->hecha, c->lineal, c->n_x, c->n_y, c->c.fmt,
                    c->c.pantalla);
        }
        snprintf(r, sizeof r, "%s/%s_f%04u_c%02u_efb.png", g_copias_dir, g_id, g_frame, c->n);
        if (gxgl_leer(g, W, H, b) == 0) png(r, b, W, H, 0);
        if (g->z_tex) {
            snprintf(r, sizeof r, "%s/%s_f%04u_c%02u_z.png", g_copias_dir, g_id, g_frame, c->n);
            if (gxgl_leer_z(g, W, H, b) == 0) png(r, b, W, H, 1);
        }
    } else if (c->fase == 1) {
        uint32_t w = 0, h = 0;
        if (!c->hecha) return;
        snprintf(r, sizeof r, "%s/%s_f%04u_c%02u_dst.png", g_copias_dir, g_id, g_frame, c->n);
        if (gxgl_copia_leer(g, c->c.pantalla ? GXGL_FIS_XFB : c->c.fis, &w, &h, b, (uint32_t)g_buf_cap) == 0) png(r, b, w, h, 0);
    } else {
        snprintf(r, sizeof r, "%s/%s_f%04u_c%02u_tras.png", g_copias_dir, g_id, g_frame, c->n);
        if (gxgl_leer(g, W, H, b) == 0) png(r, b, W, H, 0);
        if (g->z_tex) {
            snprintf(r, sizeof r, "%s/%s_f%04u_c%02u_ztras.png", g_copias_dir, g_id, g_frame, c->n);
            if (gxgl_leer_z(g, W, H, b) == 0) png(r, b, W, H, 1);
        }
    }
}

static int cmp_u64(const void* a, const void* b) {
    const uint64_t x = *(const uint64_t*)a, y = *(const uint64_t*)b;
    return x < y ? -1 : x > y;
}

/* RKO (03/12/26 01:56) — T9.11 (A): los cortes de un prólogo (como prologo_visitar de dffview.cpp) */
typedef struct Cortes { uint32_t n, pos[512]; } Cortes;
static int prologo_visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    Cortes* ct = (Cortes*)ud;
    (void)r;
    if (c->tipo == GXDEC_BP && c->prof == 0 && c->reg == 0x52 && (c->valor & DFF_BP52_PROLOGO) && c->len == 5 && ct->n < 512u) ct->pos[ct->n++] = c->pos;
    return 0;
}

static int pasar(const char* id, const char* ruta, const char* lote, const Opc* o) {
    static Dff d;
    static GxRegFile ref;
    uint8_t* rgba; /* RKO (03/12/26 01:34) — T9.11 (A): el EFB físico entero (antes 640×480 fijo) */
    uint32_t* xfb_n = NULL; /* copias al XFB por frame (--ritmo) */
    int32_t sal[4];         /* los 640×480 lógicos en el EFB físico (--png, --ids, --z) */
    GxEstado es, es2, es3;
    GxGl g, g2, g3;
    DffRepro rp;
    uint8_t* est = NULL;
    uint8_t* sel = NULL;
    uint32_t n_est, f, ronda;
    uint64_t* ns = NULL;
    int mal = 0;
    struct { uint64_t lotes, dibujos, llamadas, prog, estado, tex, pal[2], describe, reutiliza, memo_mal, logic[16], copias, copias_borran,
             linea, copia, sin_tex, ind, marcas[16];
             uint64_t hechas, xfb, lee, lee_fmt, lee_tam, cz, raro, caja, gamma, esc_y, kb_max, vivas_max; } cen; /* RKO (03/12/26 01:34) — T9.11 (A) */
    if (dff_abrir(&d, ruta) != DFF_OK) return fprintf(stderr, "gxgl_render: %s: %s\n", ruta, d.error), 1;
    gxgl_copia_rect(0, 0, GXGL_LOG_ANCHO, GXGL_LOG_ALTO, o->cfg.ancho, o->cfg.alto, o->cfg.esc_x, o->cfg.esc_y, sal);
    rgba = (uint8_t*)malloc((size_t)o->cfg.ancho * o->cfg.alto * 4u + 16u);
    xfb_n = (uint32_t*)calloc(d.n_frames ? d.n_frames : 1u, sizeof *xfb_n);
    if (rgba == NULL || xfb_n == NULL) return fprintf(stderr, "gxgl_render: sin memoria\n"), 1;
    if (o->copias) {
        char r[1024];
        snprintf(r, sizeof r, "%s/%s_copias.tsv", o->copias, id);
        if ((f_ctsv = fopen(r, "w")) != NULL)
            fprintf(f_ctsv, "#frame\tn\tbp43\tbp49\tbp4A\tbp4B\tbp4D\tbp4E\tbp4F\tbp50\tbp51\tbp52\tbp53\tbp54\tbp40\tbp41\tex\tey\tx0\ty0\tw\th\tdst_w\tdst_h\tefb_w\tefb_h\thecha\tlineal\tn_x\tn_y\tfmt\tpantalla\n");
    }
    memset(&cen, 0, sizeof cen);
    sel = (uint8_t*)calloc(d.n_frames ? d.n_frames : 1u, 1);
    ns = (uint64_t*)calloc((size_t)(d.n_frames ? d.n_frames : 1u) * 3u, sizeof *ns);
    if (lote) lote_leer(lote, sel, d.n_frames);
    g_ncl = 0;
    for (ronda = 0; ronda < (o->rondas ? o->rondas : 1u) && !mal; ronda++) {
        const int ult = ronda + 1u == (o->rondas ? o->rondas : 1u);
        if (dff_repro_iniciar(&rp, &d, 1) != DFF_OK) {
            mal = 1;
            break;
        }
        n_est = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
        est = (uint8_t*)malloc(n_est ? n_est : 1u);
        dff_estado_fifo(&d, DFF_ESTADO_TLUT, est, n_est);
        dff_estado_regfile(&d, &ref);
        gxestado_iniciar(&es), gxestado_restaurar_registro(&es, &ref);
        if (o->k169 > 0.0f) gxestado_ancho(&es, 1, o->k169), gxestado_marcador(&es, 0); /* RKO (03/12/26 01:34) — T9.11 (A): 16:9 */
        if (gxgl_iniciar(&g, &o->cfg, &es) != 0) return fprintf(stderr, "gxgl_render: gxgl_iniciar: %s\n", g.error_txt), 1;
        if (o->ids && ult) {
            GxGlCfg c2 = o->cfg;
            c2.ids = 1;
            c2.copias = c2.xfb = c2.z_legible = 0, c2.cb_copia = NULL; /* RKO (03/12/26 01:34) — T9.11 (A): copiar un EFB de ids no tiene sentido */
            gxestado_iniciar(&es2), gxestado_restaurar_registro(&es2, &ref);
            if (o->k169 > 0.0f) gxestado_ancho(&es2, 1, o->k169), gxestado_marcador(&es2, 0);
            if (gxgl_iniciar(&g2, &c2, &es2) != 0) return fprintf(stderr, "gxgl_render: gxgl_iniciar (ids)\n"), 1;
            gxgl_frame(&g2, est, n_est, &rp.mem);
        }
        if (o->z && ult) {
            GxGlCfg c3 = o->cfg;
            c3.ids = o->z_escrita ? 3 : 2; /* RKO (03/12/26 02:11) — T9.11 (A): --z-escrita = el búfer de Z (gxgl.h, ids 3) */
            c3.copias = c3.xfb = c3.z_legible = 0, c3.cb_copia = NULL; /* RKO (03/12/26 01:34) — T9.11 (A) */
            gxestado_iniciar(&es3), gxestado_restaurar_registro(&es3, &ref);
            if (o->k169 > 0.0f) gxestado_ancho(&es3, 1, o->k169), gxestado_marcador(&es3, 0);
            if (gxgl_iniciar(&g3, &c3, &es3) != 0) return fprintf(stderr, "gxgl_render: gxgl_iniciar (z)\n"), 1;
            gxgl_frame(&g3, est, n_est, &rp.mem);
        }
        if (getenv("GXGL_ZPRUEBA") && g.z_tex) { /* RKO (03/12/26 01:50) — T9.11 (A): diagnóstico: borrar la Z a 0,25 y leerla con GXPeekZ */
            const uint16_t xy[2] = {10, 10};
            uint32_t zz = 0;
            glBindFramebuffer(GL_FRAMEBUFFER, g.fbo), glDisable(GL_SCISSOR_TEST), glDepthMask(GL_TRUE), glClearDepthf(0.25f), glClear(GL_DEPTH_BUFFER_BIT);
            glEnable(GL_SCISSOR_TEST);
            gxgl_peekz(&g, 1, xy, &zz);
            fprintf(stderr, "gxgl_render: ZPRUEBA borrado 0,25 → %06X (esperado %06X)\n", zz, (unsigned)(0.25 * 16777215.0 + 0.5));
        }
        g_id = id, g_frame = 0xFFFFFFFFu, g_sel = 0; /* RKO (03/12/26 01:34) — T9.11 (A): cb_copia */
        gxgl_frame(&g, est, n_est, &rp.mem); /* el estado inicial (como dffview: DFF_ESTADO_TLUT antes del frame 0) */
        for (f = 0; f < d.n_frames && !mal; f++) {
            const uint8_t* p;
            uint32_t n;
            /* RKO (03/12/26 01:56) — T9.11 (A): un frame con prólogo (DFF_BP52_PROLOGO: frames del juego dentro, cada uno terminado en su copia de pantalla
             * convertida) va como en dffview --entero (las referencias de B): cada frame de dentro es un gxgl_frame (su borrado al empezar, su clase del
             * 16:9) con sus actualizaciones de memoria antes y sin esa copia marcada; el último trozo es el frame que se saca */
            {
                static GxDec tmp;
                Cortes ct;
                ct.n = 0;
                tmp = es.dec;
                gxdec_run(&tmp, d.frames[f].fifo, d.frames[f].fifo_tam, prologo_visitar, &ct);
                if (ct.n) {
                    const int ta = rp.texturas_antes;
                    uint32_t k, ini = 0;
                    rp.texturas_antes = 0;
                    dff_repro_frame(&rp, f);
                    g_id = id, g_frame = 0xFFFFFFFFu, g_sel = 0;
                    for (k = 0; k < ct.n; k++) {
                        dff_repro_hasta(&rp, ct.pos[k]);
                        if (o->k169 > 0.0f) {
                            gxestado_ancho(&es, 1, o->k169), gxestado_marcador(&es, 0);
                            if (o->ids && ult) gxestado_ancho(&es2, 1, o->k169), gxestado_marcador(&es2, 0);
                            if (o->z && ult) gxestado_ancho(&es3, 1, o->k169), gxestado_marcador(&es3, 0);
                        }
                        gxgl_frame(&g, d.frames[f].fifo + ini, ct.pos[k] - ini, &rp.mem);
                        if (o->ids && ult) gxgl_frame(&g2, d.frames[f].fifo + ini, ct.pos[k] - ini, &rp.mem);
                        if (o->z && ult) gxgl_frame(&g3, d.frames[f].fifo + ini, ct.pos[k] - ini, &rp.mem);
                        ini = ct.pos[k] + 5u;
                    }
                    dff_repro_hasta(&rp, d.frames[f].fifo_tam);
                    rp.texturas_antes = ta;
                    p = d.frames[f].fifo + ini, n = d.frames[f].fifo_tam - ini;
                    if (ult) fprintf(stderr, "gxgl_render: %s f%u: prólogo de %u frames del juego (como dffview --entero)\n", id, f, ct.n);
                } else {
                    dff_repro_frame_entero(&rp, f, &p, &n);
                }
            }
            g_id = id, g_frame = f;
            g.cfg.volcar_frame = (uint8_t)(o->cfg.volcar_lote >= 0 && sel[f] && ult);
            if (g_nq) {
                const uint32_t nq = quitar_de(id, f);
                gxgl_quitar(&g, g_ql, nq);
                if (o->ids && ult) gxgl_quitar(&g2, g_ql, nq);
                if (o->z && ult) gxgl_quitar(&g3, g_ql, nq);
            }
            /* RKO (03/12/26 01:34) — T9.11 (A): el 16:9 antes de cada frame (como dffview --aspecto y gxtrad_flujo); las copias del lote al oráculo */
            if (o->k169 > 0.0f) {
                gxestado_ancho(&es, 1, o->k169), gxestado_marcador(&es, 0);
                if (o->ids && ult) gxestado_ancho(&es2, 1, o->k169), gxestado_marcador(&es2, 0);
                if (o->z && ult) gxestado_ancho(&es3, 1, o->k169), gxestado_marcador(&es3, 0);
            }
            g_sel = sel[f] && ult, g_ult = ult;
            if (o->peekz_dib && sel[f] && ult && g.z_tex) { /* RKO (03/12/26 02:06) — T9.11 (A): GXPeekZ antes del dibujo D, frente al render de --z sin los dibujos ≥ D */
                uint32_t i, semilla = 777u + f;
                for (i = 0; i < 64u; i++) {
                    semilla = semilla * 1103515245u + 12345u, pz_xy[2u * i] = (uint16_t)((semilla >> 8) % GXGL_LOG_ANCHO);
                    semilla = semilla * 1103515245u + 12345u, pz_xy[2u * i + 1u] = (uint16_t)((semilla >> 8) % GXGL_LOG_ALTO);
                }
                gxgl_peekz_pedir(&g, o->peekz_dib, 64u, pz_xy);
                if (o->z && ult) {
                    static uint32_t* lq;
                    if (lq == NULL && (lq = (uint32_t*)malloc(200000u * sizeof *lq)) != NULL)
                        for (i = 0; i < 200000u; i++) lq[i] = o->peekz_dib + i;
                    if (lq) gxgl_quitar(&g3, lq, 200000u);
                }
            }
            gxgl_frame(&g, p, n, &rp.mem);
            if (ult) xfb_n[f] = g.st.copias_pantalla;
            if (g.error) {
                fprintf(stderr, "gxgl_render: %s f%u: %s\n", id, f, g.error_txt);
                mal = 1;
                break;
            }
            if (o->ids && ult) gxgl_frame(&g2, p, n, &rp.mem);
            if (o->z && ult) gxgl_frame(&g3, p, n, &rp.mem);
            if ((o->ids && ult && g2.error) || (o->z && ult && g3.error)) {
                fprintf(stderr, "gxgl_render: %s f%u (ids/z): %s %s\n", id, f, o->ids ? g2.error_txt : "", o->z ? g3.error_txt : "");
                mal = 1;
                break;
            }
            ns[3u * f] = g.st.ns_paq, ns[3u * f + 1] = g.st.ns_lotes, ns[3u * f + 2] = g.st.ns_dibujo;
            if (!ult) continue;
            {
                const GxGlStats* s = &g.st;
                unsigned k;
                cen.lotes += s->lotes, cen.dibujos += s->dibujos, cen.llamadas += s->llamadas, cen.prog += s->cambios_prog;
                cen.estado += s->cambios_estado, cen.tex += s->cambios_tex, cen.pal[0] += s->lotes_pal[0], cen.pal[1] += s->lotes_pal[1];
                cen.describe += s->describe, cen.reutiliza += s->reutiliza, cen.memo_mal += s->memo_mal;
                for (k = 0; k < 16; k++) cen.logic[k] += s->logic[k], cen.marcas[k] += (s->marcas_or >> k) & 1u;
                cen.copias += s->copias, cen.copias_borran += s->copias_borran, cen.linea += s->lotes_linea, cen.copia += s->lotes_copia;
                cen.sin_tex += s->lotes_sin_tex, cen.ind += s->lotes_ind;
                if (f_coste)
                    fprintf(f_coste, "%s\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%llu\t%llu\t%llu\t0x%X\t%u\t%u\t%u"
                            "\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%llu\t%u\t%u\n", id, f, s->lotes, s->dibujos,
                            s->llamadas, s->cambios_prog, s->cambios_estado, s->cambios_tex, s->prog_nuevos, s->prog_vivos, s->lotes_pal[0],
                            s->lotes_pal[1], s->describe, s->reutiliza, s->memo_mal, s->lotes_linea, (unsigned long long)s->ns_paq,
                            (unsigned long long)s->ns_lotes, (unsigned long long)s->ns_dibujo, s->marcas_or, s->clr_ausente, s->quitados, s->tev_igual,
                            /* RKO (03/12/26 01:34) — T9.11 (A): las copias */
                            s->copias, s->copias_hechas, s->copias_pantalla, s->lee_copia, s->lee_copia_fmt, s->lee_copia_tam, s->copias_vivas,
                            s->kb_copias, (unsigned long long)s->ns_copias, s->llamadas_copia, s->copias_nuevas);
                cen.hechas += s->copias_hechas, cen.xfb += s->xfb_copias, cen.lee += s->lee_copia, cen.lee_fmt += s->lee_copia_fmt;
                cen.lee_tam += s->lee_copia_tam, cen.cz += s->copias_z, cen.raro += s->copias_fmt_raro, cen.caja += s->copias_caja;
                cen.gamma += s->xfb_gamma, cen.esc_y += s->xfb_escala_y;
                if (s->kb_copias > cen.kb_max) cen.kb_max = s->kb_copias;
                if (s->copias_vivas > cen.vivas_max) cen.vivas_max = s->copias_vivas;
                if (f_claves) gxgl_claves(&g, cb_clave, NULL);
            }
            if (!sel[f]) continue;
            if (f_est) gxgl_dibujos(&g, cb_estado, NULL);
            if (f_dib) gxgl_dibujos(&g, cb_dib, NULL);
            if (o->png && !o->cfg.sin_gl) {
                char r[1024];
                snprintf(r, sizeof r, "%s/%s_f%04u.png", o->png, id, f);
                if (o->captura_aurora) { /* RKO (03/12/26 01:41) — T9.11 (A): como la captura nativa de aurora (gxgl.h) */
                    if (gxgl_captura_aurora(&g, rgba, NULL, NULL) != 0 || !png(r, rgba, (uint32_t)sal[2], (uint32_t)sal[3], 1)) mal = 1;
                } else if (gxgl_leer(&g, (uint32_t)sal[2], (uint32_t)sal[3], rgba) != 0 || !png(r, rgba, (uint32_t)sal[2], (uint32_t)sal[3], 1)) {
                    mal = 1;
                }
            }
            if (o->ids) {
                char r[1024];
                snprintf(r, sizeof r, "%s/%s_f%04u_ids.png", o->ids, id, f);
                if (gxgl_leer(&g2, (uint32_t)sal[2], (uint32_t)sal[3], rgba) != 0 || !png(r, rgba, (uint32_t)sal[2], (uint32_t)sal[3], 1)) mal = 1;
            }
            if (o->z) {
                char r[1024];
                snprintf(r, sizeof r, "%s/%s_f%04u_z.png", o->z, id, f);
                if (gxgl_leer(&g3, (uint32_t)sal[2], (uint32_t)sal[3], rgba) != 0 || !png(r, rgba, (uint32_t)sal[2], (uint32_t)sal[3], 1)) mal = 1;
            }
            if (o->peekz_dib && g.z_tex) { /* RKO (03/12/26 02:06) — T9.11 (A): el resultado de gxgl_peekz_pedir */
                uint32_t nr = 0, i, igual = 0, maxd = 0;
                const uint32_t* zr = gxgl_peekz_resultado(&g, &nr);
                uint8_t* z3 = o->z ? (uint8_t*)malloc((size_t)o->cfg.ancho * o->cfg.alto * 4u) : NULL;
                if (zr && z3 && gxgl_leer(&g3, (uint32_t)sal[2], (uint32_t)sal[3], z3) == 0) {
                    for (i = 0; i < nr; i++) {
                        const uint32_t px = (uint32_t)(((float)pz_xy[2u * i] + 0.5f) * o->cfg.esc_x), py = (uint32_t)(((float)pz_xy[2u * i + 1u] + 0.5f) * o->cfg.esc_y);
                        const uint8_t* q = z3 + ((size_t)py * (uint32_t)sal[2] + px) * 4u;
                        const uint32_t zc = (uint32_t)q[0] << 16 | (uint32_t)q[1] << 8 | q[2];
                        const uint32_t dd = zc > zr[i] ? zc - zr[i] : zr[i] - zc;
                        igual += dd == 0;
                        if (dd > maxd) maxd = dd;
                    }
                }
                fprintf(stderr, "gxgl_render: %s f%u: GXPeekZ antes del dibujo %u: %u puntos%s; frente al render de --z sin los dibujos ≥ %u: %u iguales, máx. dif. %u\n", id, f,
                        o->peekz_dib, nr, zr ? "" : " (no se llegó)", o->peekz_dib, igual, maxd);
                free(z3);
            }
            if (o->pantalla && !o->cfg.sin_gl) { /* RKO (03/12/26 01:34) — T9.11 (A): la presentación */
                char r[1024];
                uint8_t* b = buf((size_t)o->pw * o->ph * 4u);
                snprintf(r, sizeof r, "%s/%s_f%04u_pant.png", o->pantalla, id, f);
                if (b == NULL || gxgl_presentar(&g, o->pw, o->ph, o->plin, b) != 0 || !png(r, b, o->pw, o->ph, 1)) mal = 1;
            }
            if (o->peekz && g.z_tex) { /* RKO (03/12/26 01:34) — T9.11 (A): GXPeekZ frente a la Z leída entera */
                uint16_t* xy = (uint16_t*)malloc(o->peekz * 4u);
                uint32_t* zz = (uint32_t*)malloc(o->peekz * 4u);
                uint8_t* zb = buf((size_t)o->cfg.ancho * o->cfg.alto * 4u);
                uint32_t i, malos = 0, semilla = 12345u + f;
                if (xy && zz && zb && gxgl_leer_z(&g, o->cfg.ancho, o->cfg.alto, zb) == 0) {
                    for (i = 0; i < o->peekz; i++) {
                        semilla = semilla * 1103515245u + 12345u, xy[2u * i] = (uint16_t)((semilla >> 8) % GXGL_LOG_ANCHO);
                        semilla = semilla * 1103515245u + 12345u, xy[2u * i + 1u] = (uint16_t)((semilla >> 8) % GXGL_LOG_ALTO);
                    }
                    if (gxgl_peekz(&g, o->peekz, xy, zz) == 0) {
                        for (i = 0; i < o->peekz; i++) {
                            const uint32_t px = (uint32_t)(((float)xy[2u * i] + 0.5f) * o->cfg.esc_x), py = (uint32_t)(((float)xy[2u * i + 1u] + 0.5f) * o->cfg.esc_y);
                            const uint8_t* q = zb + ((size_t)py * o->cfg.ancho + px) * 4u;
                            const uint32_t zr = (uint32_t)q[0] << 16 | (uint32_t)q[1] << 8 | q[2];
                            if (zr != zz[i]) malos++;
                        }
                        fprintf(stderr, "gxgl_render: %s f%u: GXPeekZ %u puntos, %u distintos de la Z leída\n", id, f, o->peekz, malos);
                        if (malos) mal = 1;
                        if (o->z) { /* la Z leída (textura de profundidad) frente al render de --z (la z del fragmento como color): independientes */
                            uint8_t* z3 = (uint8_t*)malloc((size_t)o->cfg.ancho * o->cfg.alto * 4u);
                            uint32_t k, dif = 0, n = (uint32_t)sal[2] * (uint32_t)sal[3], maxd = 0;
                            if (z3 && gxgl_leer(&g3, (uint32_t)sal[2], (uint32_t)sal[3], z3) == 0 && gxgl_leer_z(&g, (uint32_t)sal[2], (uint32_t)sal[3], zb) == 0) {
                                for (k = 0; k < n; k++) {
                                    const int32_t a1 = (int32_t)((uint32_t)zb[4u * k] << 16 | (uint32_t)zb[4u * k + 1u] << 8 | zb[4u * k + 2u]);
                                    const int32_t a2 = (int32_t)((uint32_t)z3[4u * k] << 16 | (uint32_t)z3[4u * k + 1u] << 8 | z3[4u * k + 2u]);
                                    const uint32_t dd = (uint32_t)(a1 > a2 ? a1 - a2 : a2 - a1);
                                    if (dd) dif++;
                                    if (dd > maxd) maxd = dd;
                                }
                                fprintf(stderr, "gxgl_render: %s f%u: Z leída frente al render de --z: %u de %u píxeles distintos (máx. %u)\n", id, f, dif, n, maxd);
                            }
                            free(z3);
                        }
                    } else {
                        fprintf(stderr, "gxgl_render: %s f%u: gxgl_peekz falla\n", id, f), mal = 1;
                    }
                }
                free(xy), free(zz);
            }
        }
        if (o->ids && ult) gxgl_cerrar(&g2), gxestado_cerrar(&es2);
        if (o->z && ult) gxgl_cerrar(&g3), gxestado_cerrar(&es3);
        gxgl_cerrar(&g);
        gxestado_cerrar(&es);
        free(est), est = NULL;
        dff_repro_cerrar(&rp);
    }
    if (f_claves) {
        uint32_t i;
        for (i = 0; i < g_ncl; i++)
            fprintf(f_claves, "%s\t%016llx\t%u\t%u\t%llu\t%u\n", id, (unsigned long long)g_cl[i].k, g_cl[i].pal ? 64u : (unsigned)o->cfg.pal_peq,
                    g_cl[i].sal, (unsigned long long)g_cl[i].lotes, g_cl[i].frames);
    }
    if (f_censo) {
        unsigned k;
        fprintf(f_censo, "%s\t%u\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t", id, d.n_frames,
                (unsigned long long)cen.lotes, (unsigned long long)cen.dibujos, (unsigned long long)cen.llamadas, (unsigned long long)cen.prog,
                (unsigned long long)cen.estado, (unsigned long long)cen.tex, (unsigned long long)cen.pal[0], (unsigned long long)cen.pal[1],
                (unsigned long long)cen.describe, (unsigned long long)cen.reutiliza, (unsigned long long)cen.memo_mal, (unsigned long long)cen.copias,
                (unsigned long long)cen.copias_borran, (unsigned long long)cen.linea, (unsigned long long)cen.copia, (unsigned long long)cen.sin_tex,
                (unsigned long long)cen.ind);
        for (k = 0; k < 16; k++) fprintf(f_censo, "%s%llu", k ? "," : "", (unsigned long long)cen.logic[k]);
        fputc('\t', f_censo);
        for (k = 0; k < 14; k++) fprintf(f_censo, "%s%llu", k ? "," : "", (unsigned long long)cen.marcas[k]);
        /* RKO (03/12/26 01:34) — T9.11 (A): las copias */
        fprintf(f_censo, "\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu", (unsigned long long)cen.hechas, (unsigned long long)cen.xfb,
                (unsigned long long)cen.lee, (unsigned long long)cen.lee_fmt, (unsigned long long)cen.lee_tam, (unsigned long long)cen.cz,
                (unsigned long long)cen.raro, (unsigned long long)cen.caja, (unsigned long long)cen.gamma, (unsigned long long)cen.esc_y,
                (unsigned long long)cen.kb_max, (unsigned long long)cen.vivas_max);
        fputc('\n', f_censo);
    }
    if (f_ritmo && d.n_frames) { /* RKO (03/12/26 01:34) — T9.11 (A): el ritmo simulado (sin vsync) */
        const double hz_gx = 60000.0 / 1001.0, hz = o->hz_pant > 0.0 ? o->hz_pant : 60.0;
        uint32_t m, ult_xfb = 0, rep_gx = 0, ceros = 0, dobles = 0, prev = 0xFFFFFFFFu;
        for (f = 0; f < d.n_frames; f++) ceros += xfb_n[f] == 0, dobles += xfb_n[f] > 1;
        for (m = 0;; m++) {
            const uint32_t fg = gxgl_ritmo(m, hz_gx, hz), fa = gxgl_ritmo(m, hz, hz);
            uint32_t vis;
            if (fg >= d.n_frames) break;
            /* lo que se ve con el reloj de GX: el XFB del último frame acabado con alguna copia al XFB (0 copias: el de antes; 2: la última) */
            if (xfb_n[fg]) ult_xfb = fg;
            vis = ult_xfb;
            if (vis == prev) rep_gx++;
            prev = vis;
            fprintf(f_ritmo, "%s\t%u\t%u\t%u\t%u\t%u\n", id, m, fg, vis, fa < d.n_frames ? fa : d.n_frames - 1u, xfb_n[fg]);
        }
        fprintf(f_ritmo, "#resumen\t%s\tframes %u\tvblanks %u (%.4f Hz)\trepetidos con el reloj de GX %u\tframes sin copia al XFB %u\tcon 2 o más %u\n", id,
                d.n_frames, m, hz, rep_gx, ceros, dobles);
    }
    free(xfb_n), free(rgba);
    if (f_ctsv) fclose(f_ctsv), f_ctsv = NULL;
    if (f_coste && d.n_frames) { /* resumen: medianas de la última ronda */
        uint64_t* t = (uint64_t*)malloc(d.n_frames * sizeof *t);
        unsigned c;
        fprintf(f_coste, "#mediana\t%s", id);
        for (c = 0; c < 3; c++) {
            for (f = 0; f < d.n_frames; f++) t[f] = ns[3u * f + c];
            qsort(t, d.n_frames, sizeof *t, cmp_u64);
            fprintf(f_coste, "\t%llu", (unsigned long long)t[d.n_frames / 2u]);
        }
        fputc('\n', f_coste);
        free(t);
    }
    free(sel), free(ns);
    dff_cerrar(&d);
    return mal;
}

int main(int argc, char** argv) {
    Opc o;
    int a, mal = 0, hechos = 0;
    const char* tsv = NULL;
    float escala = 0.0f, aspecto = 0.0f; /* RKO (03/12/26 01:34) — T9.11 (A) */
    memset(&o, 0, sizeof o);
    o.cfg.pal_peq = GXGL_PALETA_PEQ, o.cfg.memo = 2, o.cfg.volcar_lote = -1;
    o.cfg.copias = o.cfg.xfb = 1, o.pw = 960, o.ph = 544, o.plin = 1, o.hz_pant = 60.0;
    /* RKO (11/12/26 11:19) — T9.19 (B): los sombreadores aproximados / sin el discard trivial de la Vita (gxsomb.h), para ver la imagen en el PC */
    if (getenv("GXSOMB_RAPIDO")) gxsomb_rapido = 1;
    if (getenv("GXSOMB_SIN_DESCARTE")) gxsomb_descarte_trivial = 0;
    if (getenv("GXGL_APARTE")) gxgl_aparte = 1; /* RKO (11/12/26 12:38) — T9.19 (B2): las pasadas aparte de la Vita (gxgl.h), para comparar en el PC */
    if (getenv("GXGL_VBO_FRAME")) gxgl_vbo_frame = 1; /* RKO (11/12/26 13:32) — T9.19 (B2): el VBO y el IBO por frame (gxgl.h), para comparar en el PC */
    for (a = 1; a < argc && argv[a][0] == '-'; a++) {
        const char* x = argv[a];
        const char* v = a + 1 < argc ? argv[a + 1] : NULL;
        FILE** ff = NULL;
        if (!strcmp(x, "--lote") && v) o.lote = v, a++;
        else if (!strcmp(x, "--png") && v) o.png = v, a++;
        else if (!strcmp(x, "--ids") && v) o.ids = v, a++;
        else if (!strcmp(x, "--z") && v) o.z = v, a++;
        else if (!strcmp(x, "--tsv") && v) tsv = v, a++;
        else if (!strcmp(x, "--quitar-dibujos") && v) {
            if (!leer_quitar(v)) return fprintf(stderr, "gxgl_render: no puedo leer %s\n", v), 2;
            a++;
        }
        else if (!strcmp(x, "--memo") && v) o.cfg.memo = (uint8_t)atoi(v), a++;
        else if (!strcmp(x, "--pal-peq") && v) o.cfg.pal_peq = (uint8_t)atoi(v), a++;
        else if (!strcmp(x, "--rondas") && v) o.rondas = (unsigned)atoi(v), a++;
        else if (!strcmp(x, "--comprobar-memo")) o.cfg.comprobar_memo = 1;
        else if (!strcmp(x, "--sin-gl")) o.cfg.sin_gl = 1;
        else if (!strcmp(x, "--clr-blanco")) o.cfg.clr_blanco = 1;
        else if (!strcmp(x, "--z-aurora")) o.cfg.z_aurora = 1;
        else if (!strcmp(x, "--cmpr-gx")) o.cfg.cmpr_gx = 1;
        else if (!strcmp(x, "--copia-blanca")) o.cfg.copia_blanca = 1;
        else if (!strcmp(x, "--modo") && v) o.cfg.ids = (uint8_t)atoi(v), a++; /* diagnóstico: el render principal en modo ids (1) o z (2) */
        else if (!strcmp(x, "--volcar-lote") && v) o.cfg.volcar_lote = atoi(v), a++;
        else if (!strcmp(x, "--estado")) ff = &f_est;
        else if (!strcmp(x, "--dibujos")) ff = &f_dib;
        else if (!strcmp(x, "--coste")) ff = &f_coste;
        else if (!strcmp(x, "--claves")) ff = &f_claves;
        else if (!strcmp(x, "--censo")) ff = &f_censo;
        /* RKO (03/12/26 01:34) — T9.11 (A) */
        else if (!strcmp(x, "--escala") && v) escala = (float)atof(v), a++;
        else if (!strcmp(x, "--aspecto") && v) {
            unsigned aw = 0, ah = 0;
            if (sscanf(v, "%u:%u", &aw, &ah) != 2 || !aw || !ah) return fprintf(stderr, "gxgl_render: --aspecto W:H (4:3, 16:9, 960:544)\n"), 2;
            aspecto = (float)aw / (float)ah, a++;
            if (aw * 3u == ah * 4u) aspecto = -1.0f; /* 4:3: el de siempre */
        }
        else if (!strcmp(x, "--sin-copias")) o.cfg.copias = o.cfg.xfb = 0;
        else if (!strcmp(x, "--copias") && v) o.copias = v, a++;
        else if (!strcmp(x, "--copias-lista")) ff = &f_clist;
        else if (!strcmp(x, "--antiparpadeo")) o.cfg.antiparpadeo = 1;
        else if (!strcmp(x, "--copia-aurora")) o.cfg.copia_aurora = 1;
        else if (!strcmp(x, "--z-legible")) o.cfg.z_legible = 1;
        else if (!strcmp(x, "--pantalla") && v) o.pantalla = v, a++;
        else if (!strcmp(x, "--pantalla-tam") && v) {
            if (sscanf(v, "%ux%u", &o.pw, &o.ph) != 2 || !o.pw || !o.ph) return fprintf(stderr, "gxgl_render: --pantalla-tam WxH\n"), 2;
            a++;
        }
        else if (!strcmp(x, "--pantalla-filtro") && v) o.plin = strcmp(v, "near") != 0, a++;
        else if (!strcmp(x, "--ritmo")) ff = &f_ritmo;
        else if (!strcmp(x, "--hz-pantalla") && v) o.hz_pant = atof(v), a++;
        else if (!strcmp(x, "--peekz") && v) o.peekz = (uint32_t)atoi(v), a++;
        else if (!strcmp(x, "--captura-aurora")) o.captura_aurora = 1;
        else if (!strcmp(x, "--peekz-dib") && v) o.peekz_dib = (uint32_t)atoi(v), a++;
        else if (!strcmp(x, "--z-escrita")) o.z_escrita = 1;
        else if (!strcmp(x, "--bilineal-gpu")) o.cfg.bilineal_gpu = 1; /* RKO (03/12/26 01:47) — T9.11 (A): la caja con el filtro de la GPU, como aurora */
        else return fprintf(stderr, "gxgl_render: opción desconocida %s (ver la cabecera de port/tests/gxgl_render.c)\n", x), 2;
        if (ff) {
            if (!v || !(*ff = fopen(v, "w"))) return fprintf(stderr, "gxgl_render: no puedo abrir %s\n", v ? v : "(nada)"), 2;
            a++;
        }
    }
    if (f_est) fprintf(f_est, "#id\tframe\tdibujo\tlote\tblend\teq_rgb\teq_a\tsrc_rgb\tdst_rgb\tsrc_a\tdst_a\tmask\tlogic\top\tsalida\tz_test\tz_func\tz_esc\tz_cerca\tz_lejos\tcull\tcara\tfront\tsc_x\tsc_y\tsc_w\tsc_h\tvp_x\tvp_y\tvp_w\tvp_h\tfmt_pix\tmarcas\n");
    if (f_dib) fprintf(f_dib, "#id\tframe\tdibujo\tlote\tvtx\tprim\tclave\tpaleta\tclase\tmarcas\tmapas\tmapa:fis:fmt:wxh:mode0:niveles…\n");
    if (f_coste) fprintf(f_coste, "#id\tframe\tlotes\tdibujos\tllamadas\tcambios_prog\tcambios_estado\tcambios_tex\tprog_nuevos\tprog_vivos\tlotes_pal_peq\tlotes_pal_64\tdescribe\treutiliza\tmemo_mal\tlotes_linea\tns_paq\tns_lotes\tns_dibujo\tmarcas\tclr_ausente\tquitados\ttev_igual\n");
    if (f_claves) fprintf(f_claves, "#id\tclave\tpaleta\tsalida\tlotes\tframes\n");
    if (f_censo) fprintf(f_censo, "#id\tframes\tlotes\tdibujos\tllamadas\tcambios_prog\tcambios_estado\tcambios_tex\tlotes_pal_peq\tlotes_pal_64\tdescribe\treutiliza\tmemo_mal\tcopias\tcopias_borran\tlotes_linea\tlotes_copia\tlotes_sin_tex\tlotes_ind\tlogic[0-15]\tframes_con_marca[bit 0-13]\n");
    /* RKO (03/12/26 01:34) — T9.11 (A): el EFB físico y su escala (gxgl.h); sin --escala ni --aspecto, 640×528 a escala 1 (T9.10c) */
    if (escala > 0.0f || aspecto != 0.0f) {
        gxgl_tam(escala > 0.0f ? escala : 1.0f, aspecto > 0.0f ? aspecto : 0.0f, &o.cfg.ancho, &o.cfg.alto);
        o.cfg.esc_x = (float)o.cfg.ancho / (float)GXGL_LOG_ANCHO, o.cfg.esc_y = (float)o.cfg.alto / (float)GXGL_LOG_ALTO;
        if (aspecto > 0.0f) o.k169 = (float)((640.0 / 480.0) * (double)o.cfg.alto / (double)o.cfg.ancho), o.cfg.ancho169 = 1;
        fprintf(stderr, "gxgl_render: EFB físico %ux%u (escala %g × %g)%s\n", o.cfg.ancho, o.cfg.alto, o.cfg.esc_x, o.cfg.esc_y,
                o.k169 > 0.0f ? " con 16:9" : "");
    } else {
        o.cfg.ancho = 640, o.cfg.alto = 528, o.cfg.esc_x = o.cfg.esc_y = 1.0f;
    }
    if (o.copias || f_clist) o.cfg.cb_copia = cb_copia, g_copias_dir = o.copias;
    if (f_clist) fprintf(f_clist, "#id\tframe\tn\tpantalla\tx\ty\tw\th\tdst_w\tdst_h\tfmt\tmip\tborra\tfis\thecha\tdst_w_fis\tdst_h_fis\tz\tgamma\tescala_y\n");
    if (f_ritmo) fprintf(f_ritmo, "#id\tvblank\tframe_gx\txfb_visto_gx\tframe_anclado\tcopias_xfb_del_frame\n");
    if (a >= argc && !tsv) return fprintf(stderr, "gxgl_render: ningún .dff (son datos del juego: no se versionan)\n"), 77;
    if (!o.cfg.sin_gl && !egl_iniciar()) return fprintf(stderr, "gxgl_render: sin EGL sin superficie / GLES 2 (salta)\n"), 77;
    if (tsv) {
        FILE* l = fopen(tsv, "r");
        char linea[8192];
        if (!l) return fprintf(stderr, "gxgl_render: no puedo leer %s\n", tsv), 2;
        while (fgets(linea, sizeof linea, l)) {
            char *id = strtok(linea, "\t\r\n"), *ruta = strtok(NULL, "\t\r\n"), *nf = strtok(NULL, "\t\r\n"), *lt = strtok(NULL, "\t\r\n");
            (void)nf;
            if (!id || id[0] == '#' || !ruta) continue;
            mal |= pasar(id, ruta, lt ? lt : o.lote, &o), hechos++;
        }
        fclose(l);
    }
    for (; a < argc; a++) {
        const char* b = strrchr(argv[a], '/');
        char id[512];
        size_t n;
        b = b ? b + 1 : argv[a];
        n = strcspn(b, ".");
        snprintf(id, sizeof id, "%.*s", (int)n, b);
        mal |= pasar(id, argv[a], o.lote, &o), hechos++;
    }
    if (gxgl_aparte) /* RKO (11/12/26 12:38) — T9.19 (B2) */
        fprintf(stderr, "gxgl_render: pasadas aparte: %u frames, %u copias\n", gxgl_aparte_frames, gxgl_aparte_copias);
    if (gxgl_vbo_frame) /* RKO (11/12/26 13:32) — T9.19 (B2) */
        fprintf(stderr, "gxgl_render: VBO por frame: %u frames (el último, %u KiB)\n", gxgl_vbo_frame_frames, gxgl_vbo_frame_kib);
    if (f_est) fclose(f_est);
    if (f_dib) fclose(f_dib);
    if (f_coste) fclose(f_coste);
    if (f_claves) fclose(f_claves);
    if (f_censo) fclose(f_censo);
    if (f_clist) fclose(f_clist);
    if (f_ritmo) fclose(f_ritmo);
    return hechos ? mal : 77;
}
