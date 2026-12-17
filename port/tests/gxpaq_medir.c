/* RKO (27/11/26 23:04) — T9.9a (A): gxpaq_medir, las CIFRAS de gxpaq sobre capturas .dff del juego (no es ctest: las .dff no se versionan; sale 77
 * sin ninguna). Modelo: port/tests/gxtrad_flujo.c (T9.8, B): el estado inicial como en dffview (registro grabado + la FIFO de
 * dff_estado_fifo(DFF_ESTADO_TLUT) como un frame más) y cada frame con dff_repro_frame_entero.
 *
 *   gxpaq_medir [--rondas R] [--tsv DIR] [--comprobar] [--paleta N] [--cache-kb K] FICHERO.dff…   (o --lista FICH)
 *
 * Por .dff y ronda: pase FRÍO (GxPaq nuevo: la caché de DL vacía) y pase CALIENTE (el mismo GxPaq otra vez desde el frame 0, con la caché
 * viva; GxEstado y RAM desde el principio). µs de gxpaq_frame por frame (reloj monótono); de referencia, en la misma ronda, gxdec solo
 * (sin visitante, con su hash) y gxestado_frame sin visitante. Resumen: la mediana de las R rondas de la media por frame. Además, por frame
 * (de la ronda 1, pase caliente): dibujos, lotes, lotes del censo de T9.0 (la clave de build/t90/b/censo.c, copiada de
 * port/src/vita/banco_gx.c: pipeline + texturas + scissor, sin matrices), vértices, índices, matrices, bytes, aciertos de la caché…
 * --tsv DIR: una fila por frame en DIR/<n>.paq.tsv. --comprobar: además, frame a frame, (1) la forma canónica (gxpaq_canonico, hash) con la
 * caché y SIN ella es la misma, fría y caliente, y (2) el estado que deja gxpaq_frame en gxestado es el mismo que deja gxestado_frame
 * (registro, TLUT, mapas, cuentas, perspectivas, rc): lo que gxpaq.h promete.
 * Sin el hash de gxdec (como irá en la Vita: imagen-spike.md §2), compilando a mano gxpaq_medir.c con gxpaq.c, gxestado.c, dff.c y gxdec.c, todo
 * con -DGXDEC_SIN_HASH (build/t99a/a/medir_sinhash.sh). */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h> /* RKO (11/12/26 12:46) — T9.19 (A): --hilos */

#include "dff.h"
#include "gxdec.h"
#include "gxestado.h"
#include "gxpaq.h"

#ifdef GXDEC_SIN_HASH /* compilado a mano con gxdec.c -DGXDEC_SIN_HASH (el gxdec de la Vita, sin el hash FNV): ese gxdec.c no define el gancho */
GxDecExpansor gxdec_expansor;
#endif

static int64_t reloj_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
}

/* ---- la clave de lote del censo de T9.0 (copiada de port/src/vita/banco_gx.c, vis(): «e», sin matrices) ---- */
static uint64_t fnv32(uint64_t h, uint32_t v) {
    int i;
    for (i = 0; i < 4; i++) h = (h ^ ((v >> (8 * i)) & 0xFF)) * 0x100000001b3ull;
    return h;
}
typedef struct {
    uint64_t ult;
    uint32_t cambios;
} Censo;
static int vis_censo(void* ud, const GxRegFile* r, const GxCmd* cm) {
    Censo* c = (Censo*)ud;
    uint32_t gm, nst, nind, s, usados = 0, vk;
    uint64_t h = 0xcbf29ce484222325ull, pk, e;
    int k, m;
    if (cm->tipo != GXDEC_DIBUJO || cm->nvtx == 0) return 0;
    gm = r->bp[0x00];
    nst = ((gm >> 10) & 0xF) + 1, nind = (gm >> 16) & 7;
    h = fnv32(h, gm & 0x7FFFF & ~(3u << 14));
    for (s = 0; s < nst; s++) {
        uint32_t tr = r->bp[0x28 + s / 2];
        h = fnv32(h, r->bp[0xC0 + 2 * s]);
        h = fnv32(h, r->bp[0xC1 + 2 * s]);
        h = fnv32(h, (s & 1) ? (tr >> 12) & 0xFFF : tr & 0xFFF);
        if (nind) h = fnv32(h, r->bp[0x10 + s]);
    }
    for (k = 0; k < 8; k++) h = fnv32(h, r->bp[0xF6 + k]);
    h = fnv32(h, (r->bp[0xF3] >> 16) & 0xFF);
    h = fnv32(h, (r->bp[0xF1] >> 20) & 0xF);
    if (nind) h = fnv32(h, r->bp[0x27]);
    h = fnv32(h, r->xf_reg[0x09]);
    for (k = 0x0E; k <= 0x11; k++) h = fnv32(h, r->xf_reg[k]);
    h = fnv32(h, r->xf_reg[0x3F]);
    for (k = 0; k < (int)(gm & 0xF) && k < 8; k++) h = fnv32(h, r->xf_reg[0x40 + k]), h = fnv32(h, r->xf_reg[0x50 + k]);
    vk = (uint32_t)fnv32(fnv32(fnv32(fnv32(0xcbf29ce484222325ull, r->cp[0x50]), r->cp[0x60]), r->cp[0x70 + cm->vat]), r->cp[0x80 + cm->vat]);
    pk = fnv32(fnv32(fnv32(fnv32(fnv32(h, r->bp[0x40]), r->bp[0x41]), (gm >> 14) & 3), vk), r->bp[0x43]);
    for (s = 0; s < nst; s++) {
        uint32_t tr = r->bp[0x28 + s / 2], x = (s & 1) ? tr >> 12 : tr;
        if (x & 0x40) usados |= 1u << (x & 7);
    }
    for (s = 0; s < nind && s < 4; s++) usados |= 1u << ((r->bp[0x27] >> (6 * s)) & 7);
    e = pk;
    for (m = 0; m < 8; m++)
        if (usados & (1u << m)) {
            e = fnv32(e, r->bp[(m < 4 ? 0x94 : 0xB4) + (m & 3)]);
            e = fnv32(e, r->bp[(m < 4 ? 0x88 : 0xA8) + (m & 3)]);
            e = fnv32(e, r->bp[(m < 4 ? 0x80 : 0xA0) + (m & 3)]);
        }
    e = fnv32(e, r->bp[0x20]);
    e = fnv32(e, r->bp[0x21]);
    if (e != c->ult) c->cambios++;
    c->ult = e;
    return 0;
}

/* ---- la forma canónica como un hash por frame (para --comprobar) ---- */
static int cb_hash(void* ud, const GxPaqCanPrim* p) {
    uint64_t* h = (uint64_t*)ud;
    const uint8_t* b = (const uint8_t*)p;
    size_t i;
    for (i = 0; i < sizeof *p; i++) *h = (*h ^ b[i]) * 0x100000001b3ull;
    return 0;
}
static uint64_t canon_hash(const GxPaq* p) {
    uint64_t h = 0xcbf29ce484222325ull;
    uint32_t i;
    gxpaq_canonico(p, cb_hash, &h);
    /* RKO (11/12/26 12:28) — T9.19 (A): y la clase del 16:9 y la k de cada lote (la forma canónica no las lleva) */
    for (i = 0; i < p->n_lotes; i++) {
        uint32_t kb;
        memcpy(&kb, &p->lotes[i].k, 4);
        h = (h ^ p->lotes[i].clase_ancho) * 0x100000001b3ull;
        h = (h ^ kb) * 0x100000001b3ull;
    }
    return h;
}
/* RKO (11/12/26 12:28) — T9.19 (A): --ancho K: el 16:9 encendido con esa k en los tres estados (0 = apagado, como siempre) */
static float g_ancho_k;

/* el estado de gxestado que tiene que salir igual (lo que no es de la tabla de ids ni del búfer de uv) */
static int estado_igual(const GxEstado* a, const GxEstado* b) {
    if (memcmp(&a->dec.r, &b->dec.r, sizeof a->dec.r) != 0) return 0;
    if (a->frame != b->frame || a->fin_frame != b->fin_frame || a->rc != b->rc) return 0;
    if (memcmp(&a->st, &b->st, sizeof a->st) != 0) return 0;
    if (a->tex_vista != b->tex_vista || a->tex_sucia != b->tex_sucia) return 0;
    if (memcmp(a->tlut, b->tlut, sizeof a->tlut) != 0) return 0;
    if (a->n_persp != b->n_persp || a->persp_fuera != b->persp_fuera || memcmp(a->persp, b->persp, sizeof a->persp) != 0) return 0;
    if (a->dec.n_dibujos != b->dec.n_dibujos || a->dec.n_vertices != b->dec.n_vertices || a->dec.n_ordenes != b->dec.n_ordenes) return 0;
    return 1;
}

typedef struct Fila {
    uint32_t dib, vacios, lotes, censo, vtx, idx, prim, mtx, maxpal, b_vtx, b_mtx, b_idx, b_pal, b_est, dl, aci, fal, inv, nog, dibc;
    uint32_t c_est, c_suc, c_fmt, c_cla, c_pal, c_u16;
    double us_paq_fria, us_paq_cal, us_dec, us_est;
} Fila;

static int cmp_d(const void* a, const void* b) {
    const double x = *(const double*)a, y = *(const double*)b;
    return x < y ? -1 : x > y;
}

static GxRegFile g_ref;
static uint8_t* g_est;
static uint32_t g_n_est;

static void estado_ini(GxEstado* es) {
    gxestado_iniciar(es);
    gxestado_restaurar_registro(es, &g_ref);
    if (g_ancho_k > 0.0f) gxestado_ancho(es, 1, g_ancho_k); /* T9.19 (A) */
}

/* RKO (11/12/26 12:46) — T9.19 (A): --hilos: gxpaq_frame en sus trozos con el barrido repartido entre este hilo y otro (como el ayudante de la app) */
static int g_hilos;
static void* trabajar_hilo(void* a) {
    gxpaq_barrer_trabajar((GxPaq*)a);
    return NULL;
}
static int paq_frame(GxPaq* p, GxEstado* es, const uint8_t* fifo, uint32_t n, const GxMemView* mem) {
    pthread_t h;
    if (!g_hilos || p->cfg.barrido_viejo) return gxpaq_frame(p, es, fifo, n, mem);
    gxpaq_frame_empezar(p, es, fifo, n, mem);
    gxpaq_barrer_preparar(p);
    if (pthread_create(&h, NULL, trabajar_hilo, p) != 0) return -1;
    gxpaq_barrer_trabajar(p);
    pthread_join(h, NULL);
    gxpaq_barrer_aplicar(p);
    return gxpaq_frame_seguir(p);
}

/* un pase entero de gxpaq (ini + frames) con p; us[f] = µs de gxpaq_frame del frame f; out != NULL: cifras por frame */
static int pase(GxPaq* p, const Dff* d, DffRepro* rp, double* us, Fila* out, uint64_t* hcan, int* malos, GxPaq* q_sin) {
    static GxEstado es, es2, es3;
    uint32_t f;
    estado_ini(&es);
    if (malos != NULL) estado_ini(&es2), estado_ini(&es3);
    dff_repro_frame(rp, 0); /* la RAM desde el principio */
    paq_frame(p, &es, g_est, g_n_est, &rp->mem); /* T9.19 (A): paq_frame */
    if (malos != NULL) {
        gxestado_frame(&es2, g_est, g_n_est, &rp->mem, NULL, NULL);
        gxpaq_frame(q_sin, &es3, g_est, g_n_est, &rp->mem);
    }
    for (f = 0; f < d->n_frames; f++) {
        const uint8_t* fifo;
        uint32_t n;
        int64_t t0;
        int rc;
        if (dff_repro_frame_entero(rp, f, &fifo, &n) != DFF_OK) return 1;
        t0 = reloj_ns();
        rc = paq_frame(p, &es, fifo, n, &rp->mem); /* T9.19 (A): paq_frame */
        us[f] = (double)(reloj_ns() - t0) / 1e3;
        if (rc != GXDEC_OK) fprintf(stderr, "gxpaq_medir: frame %u: rc %d\n", f, rc);
        if (out != NULL) {
            Fila* x = &out[f];
            const GxPaqStats* s = &p->st;
            x->dib = s->dibujos, x->vacios = s->vacios, x->lotes = s->lotes, x->vtx = s->vertices, x->idx = s->indices, x->prim = s->primitivos;
            x->mtx = s->matrices, x->maxpal = s->max_paleta_lote, x->b_vtx = s->bytes_vtx, x->b_mtx = s->bytes_mtx, x->b_idx = s->bytes_idx;
            x->b_pal = s->bytes_paleta, x->b_est = s->bytes_estado, x->dl = s->dl, x->aci = s->dl_aciertos, x->fal = s->dl_fallos;
            x->inv = s->dl_invalidadas, x->nog = s->dl_no_guardables, x->dibc = s->dib_cache;
            x->c_est = s->corte_estado, x->c_suc = s->corte_suceso, x->c_fmt = s->corte_formato, x->c_cla = s->corte_clase;
            x->c_pal = s->corte_paleta, x->c_u16 = s->corte_u16;
        }
        if (malos != NULL) {
            uint64_t h1 = canon_hash(p), h2;
            gxestado_frame(&es2, fifo, n, &rp->mem, NULL, NULL);
            gxpaq_frame(q_sin, &es3, fifo, n, &rp->mem);
            h2 = canon_hash(q_sin);
            if (h1 != h2) {
                if (*malos < 5) fprintf(stderr, "gxpaq_medir: frame %u: la forma canónica con caché y sin ella NO coincide\n", f);
                (*malos)++;
            }
            if (!estado_igual(&es, &es2)) {
                if (*malos < 5) fprintf(stderr, "gxpaq_medir: frame %u: el estado de gxestado tras gxpaq_frame != gxestado_frame\n", f);
                (*malos)++;
            }
            if (hcan != NULL) hcan[f] = h1;
        }
    }
    gxestado_cerrar(&es);
    if (malos != NULL) gxestado_cerrar(&es2), gxestado_cerrar(&es3);
    return 0;
}

int main(int argc, char** argv) {
    static Dff d;
    char** rutas = NULL;
    const char* tsv = NULL;
    unsigned n_rutas = 0, cap = 0, i, rondas = 3, abiertos = 0, comprobar = 0, paleta = GXPAQ_PALETA_DEF, cache_kb = GXPAQ_CACHE_KB_DEF;
    int a, fallos = 0;

    for (a = 1; a < argc; a++) {
        if (strcmp(argv[a], "--rondas") == 0 && a + 1 < argc) rondas = (unsigned)atoi(argv[++a]);
        else if (strcmp(argv[a], "--tsv") == 0 && a + 1 < argc) tsv = argv[++a];
        else if (strcmp(argv[a], "--paleta") == 0 && a + 1 < argc) paleta = (unsigned)atoi(argv[++a]);
        else if (strcmp(argv[a], "--cache-kb") == 0 && a + 1 < argc) cache_kb = (unsigned)atoi(argv[++a]); /* RKO (04/12/26 11:20) — T9.13a (A): tope de la caché (poda) */
        else if (strcmp(argv[a], "--comprobar") == 0) comprobar = 1;
        else if (strcmp(argv[a], "--ancho") == 0 && a + 1 < argc) g_ancho_k = (float)atof(argv[++a]); /* RKO (11/12/26 12:28) — T9.19 (A) */
        else if (strcmp(argv[a], "--hilos") == 0) g_hilos = 1; /* RKO (11/12/26 12:46) — T9.19 (A) */
        else if (strcmp(argv[a], "--sin-hash") == 0) gxdec_sin_hash = 1; /* RKO (11/12/26 13:32) — T9.19 (A): como la app de la Vita (gxdec.h) */
        else if (strcmp(argv[a], "--lista") == 0 && a + 1 < argc) {
            FILE* l = fopen(argv[++a], "r");
            char linea[4096];
            if (l == NULL) return 2;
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
            fprintf(stderr, "uso: %s [--rondas R] [--tsv DIR] [--comprobar] [--paleta N] [--lista FICH] FICHERO.dff…\n", argv[0]);
            return 2;
        } else {
            if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
            rutas[n_rutas++] = argv[a];
        }
    }
    if (rondas < 1) rondas = 1;
    printf("#dff\tframes\tdibujos\tlotes\tlotes_censo\tvertices\tindices\tmatrices\tmtx_por_lote\tmax_pal\tKB_vtx\tKB_mtx\tKB_idx\tKB_pal\tKB_est"
           "\tdl\tdl_aciertos\tdl_fallos\tdl_inval\tdib_cache%%\tus_fria\tus_caliente\tus_gxdec\tus_gxestado\tcaliente/gxdec\tcache_KB\tus_f0_fria\tus_f0_caliente\n");
    for (i = 0; i < n_rutas; i++) {
        DffRepro rp;
        GxPaqConfig cfg;
        Fila* fl;
        double *us, *uf, *uc, *ud, *ue, *tmp, f0f[64], f0c[64];
        uint32_t f, r;
        int malos = 0;
        unsigned long dlkb = 0;
        if (dff_abrir(&d, rutas[i]) != DFF_OK) {
            fprintf(stderr, "gxpaq_medir: %s: %s\n", rutas[i], d.error);
            fallos++;
            continue;
        }
        abiertos++;
        if (dff_repro_iniciar(&rp, &d, 1) != DFF_OK) return 1;
        rp.texturas_antes = 1;
        dff_estado_regfile(&d, &g_ref);
        g_n_est = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
        g_est = (uint8_t*)malloc(g_n_est ? g_n_est : 1u);
        dff_estado_fifo(&d, DFF_ESTADO_TLUT, g_est, g_n_est);
        fl = (Fila*)calloc(d.n_frames ? d.n_frames : 1u, sizeof *fl);
        us = (double*)calloc(d.n_frames + 1u, sizeof *us);
        uf = (double*)calloc(rondas, sizeof *uf), uc = (double*)calloc(rondas, sizeof *uc);
        ud = (double*)calloc(rondas, sizeof *ud), ue = (double*)calloc(rondas, sizeof *ue);
        tmp = (double*)calloc(d.n_frames + 1u, sizeof *tmp);
        memset(&cfg, 0, sizeof cfg);
        cfg.max_paleta = paleta, cfg.cache_kb = cache_kb, cfg.cache_dl = 1;
        for (r = 0; r < rondas; r++) {
            static GxPaq p;
            static GxEstado es;
            double s;
            gxpaq_iniciar(&p, &cfg);
            pase(&p, &d, &rp, us, NULL, NULL, NULL, NULL); /* fría */
            for (s = 0, f = 0; f < d.n_frames; f++) s += us[f];
            uf[r] = d.n_frames ? s / d.n_frames : 0;
            if (r < 64) f0f[r] = us[0];
            pase(&p, &d, &rp, us, r == 0 ? fl : NULL, NULL, NULL, NULL); /* caliente */
            for (s = 0, f = 0; f < d.n_frames; f++) s += us[f], tmp[f] = us[f];
            uc[r] = d.n_frames ? s / d.n_frames : 0;
            if (r < 64) f0c[r] = us[0];
            if (r == 0) dlkb = p.st.cache_kb;
            if (r == 0)
                for (f = 0; f < d.n_frames; f++) fl[f].us_paq_cal = us[f];
            gxpaq_cerrar(&p);
            /* referencias: gxdec solo y gxestado_frame (mismo estado inicial y RAM) */
            estado_ini(&es);
            dff_repro_frame(&rp, 0);
            gxestado_frame(&es, g_est, g_n_est, &rp.mem, NULL, NULL);
            {
                double sd = 0, se = 0;
                for (f = 0; f < d.n_frames; f++) {
                    const uint8_t* fifo;
                    uint32_t n;
                    GxDec dec;
                    Censo c;
                    int64_t t0;
                    dff_repro_frame_entero(&rp, f, &fifo, &n);
                    gxdec_iniciar(&dec, &rp.mem);
                    dec.r = es.dec.r;
                    if (r == 0) { /* el censo de T9.0 (fuera de la medida) */
                        GxDec d2 = dec;
                        c.ult = 0, c.cambios = 0;
                        gxdec_run(&d2, fifo, n, vis_censo, &c);
                        fl[f].censo = c.cambios;
                    }
                    t0 = reloj_ns();
                    gxdec_run(&dec, fifo, n, NULL, NULL);
                    sd += (double)(reloj_ns() - t0) / 1e3;
                    t0 = reloj_ns();
                    gxestado_frame(&es, fifo, n, &rp.mem, NULL, NULL);
                    se += (double)(reloj_ns() - t0) / 1e3;
                }
                ud[r] = d.n_frames ? sd / d.n_frames : 0, ue[r] = d.n_frames ? se / d.n_frames : 0;
            }
            gxestado_cerrar(&es);
        }
        if (comprobar) {
            static GxPaq p, q;
            GxPaqConfig sin = cfg;
            sin.cache_dl = 0;
            gxpaq_iniciar(&p, &cfg);
            gxpaq_iniciar(&q, &sin);
            pase(&p, &d, &rp, us, NULL, NULL, &malos, &q); /* fría */
            pase(&p, &d, &rp, us, NULL, NULL, &malos, &q); /* caliente */
            fprintf(stderr, "comprobar\t%s\t%u frames × 2\t%s (%d)\tpodas %u, caché %u KB (copias %u)\túltimo frame: DL en bloque %u, lentas %u (16:9 k %.4f)\n",
                    rutas[i], d.n_frames, malos ? "DISTINTO" : "IGUAL", malos, p.acum_podas, p.st.cache_kb, p.st.copias_kb, p.st.dl_bloque, p.st.dl_lentas,
                    (double)g_ancho_k); /* RKO (04/12/26 11:20) — T9.13a (A); RKO (11/12/26 12:28) — T9.19 (A): + bloque/lentas y el 16:9 */
            gxpaq_cerrar(&p), gxpaq_cerrar(&q);
            if (malos) fallos++;
            { /* RKO (11/12/26 12:46) — T9.19 (A): el barrido en tres pasos (con --hilos, repartido entre dos hilos) frente a val_barrer de una pieza:
               * la forma canónica de cada frame, y al final de cada pase los sellos, los frames de los bloques, las copias y los vistos */
                static GxPaq pa, pb, qa, qb;
                GxPaqConfig cv = cfg;
                uint64_t* h1 = (uint64_t*)calloc(d.n_frames + 1u, sizeof *h1);
                uint64_t* h2 = (uint64_t*)calloc(d.n_frames + 1u, sizeof *h2);
                int ma = 0, mb = 0, dif = 0, ps;
                cv.barrido_viejo = 1;
                gxpaq_iniciar(&pa, &cfg), gxpaq_iniciar(&pb, &cv), gxpaq_iniciar(&qa, &sin), gxpaq_iniciar(&qb, &sin);
                for (ps = 0; ps < 2; ps++) {
                    pase(&pa, &d, &rp, us, NULL, h1, &ma, &qa);
                    pase(&pb, &d, &rp, us, NULL, h2, &mb, &qb);
                    for (f = 0; f < d.n_frames; f++) dif += h1[f] != h2[f];
                    if (getenv("BAR_DIAG")) fprintf(stderr, "pase %d: dif %d sello %u/%u n_blq %u/%u vis_c %u/%u vivas %u/%u copias %u/%u vistos %u/%u\n", ps, dif, pa.sello, pb.sello, pa.n_blq, pb.n_blq, pa.vis_c, pb.vis_c, pa.vivas, pb.vivas, pa.a_copias.n, pb.a_copias.n, pa.a_vistos[pa.vis_c].n, pb.a_vistos[pb.vis_c].n);
                    if (pa.sello != pb.sello || pa.n_blq != pb.n_blq || pa.vis_c != pb.vis_c || pa.vivas != pb.vivas) dif++;
                    else if (pa.n_blq && (memcmp(pa.blq_sello, pb.blq_sello, pa.n_blq * 4u) || memcmp(pa.blq_frame, pb.blq_frame, pa.n_blq * 4u) ||
                                         memcmp(pa.blq_copia, pb.blq_copia, pa.n_blq * 4u)))
                        dif++;
                    else if (pa.a_copias.n != pb.a_copias.n || memcmp(pa.a_copias.p, pb.a_copias.p, pa.a_copias.n)) dif++;
                    else if (pa.a_vistos[pa.vis_c].n != pb.a_vistos[pb.vis_c].n ||
                             memcmp(pa.a_vistos[pa.vis_c].p, pb.a_vistos[pb.vis_c].p, pa.a_vistos[pa.vis_c].n))
                        dif++;
                }
                fprintf(stderr, "barrido\t%s\ten tres pasos%s frente a val_barrer: %s (%d)\n", rutas[i], g_hilos ? " (dos hilos)" : "",
                        dif || ma || mb ? "DISTINTO" : "IGUAL", dif + ma + mb);
                if (dif || ma || mb) fallos++;
                gxpaq_cerrar(&pa), gxpaq_cerrar(&pb), gxpaq_cerrar(&qa), gxpaq_cerrar(&qb);
                free(h1), free(h2);
            }
        }
        { /* resumen (cifras: medias por frame del pase caliente de la ronda 1; µs: mediana de las rondas) */
            double S[20] = {0};
            uint32_t mp = 0, nf = d.n_frames ? d.n_frames : 1u, nr = rondas < 64 ? rondas : 64;
            for (f = 0; f < d.n_frames; f++) {
                const Fila* x = &fl[f];
                S[0] += x->dib, S[1] += x->lotes, S[2] += x->censo, S[3] += x->vtx, S[4] += x->idx, S[5] += x->mtx;
                S[6] += x->b_vtx, S[7] += x->b_mtx, S[8] += x->b_idx, S[9] += x->b_pal, S[10] += x->b_est, S[11] += x->dl, S[12] += x->aci;
                S[13] += x->fal, S[14] += x->inv, S[15] += x->dibc;
                if (x->maxpal > mp) mp = x->maxpal;
            }
            qsort(uf, rondas, sizeof *uf, cmp_d), qsort(uc, rondas, sizeof *uc, cmp_d);
            qsort(ud, rondas, sizeof *ud, cmp_d), qsort(ue, rondas, sizeof *ue, cmp_d);
            qsort(f0f, nr, sizeof *f0f, cmp_d), qsort(f0c, nr, sizeof *f0c, cmp_d);
            printf("%s\t%u\t%.0f\t%.1f\t%.1f\t%.0f\t%.0f\t%.1f\t%.2f\t%u\t%.0f\t%.0f\t%.0f\t%.0f\t%.0f\t%.1f\t%.1f\t%.2f\t%.2f\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f"
                   "\t%.2f\t%lu\t%.1f\t%.1f\n",
                   rutas[i], d.n_frames, S[0] / nf, S[1] / nf, S[2] / nf, S[3] / nf, S[4] / nf, S[5] / nf, S[1] > 0 ? S[5] / S[1] : 0.0, mp,
                   S[6] / nf / 1024, S[7] / nf / 1024, S[8] / nf / 1024, S[9] / nf / 1024, S[10] / nf / 1024, S[11] / nf, S[12] / nf, S[13] / nf,
                   S[14] / nf, S[0] > 0 ? 100.0 * S[15] / S[0] : 0.0, uf[rondas / 2], uc[rondas / 2], ud[rondas / 2], ue[rondas / 2],
                   ud[rondas / 2] > 0 ? uc[rondas / 2] / ud[rondas / 2] : 0.0, dlkb, f0f[nr / 2], f0c[nr / 2]);
            fflush(stdout);
        }
        if (tsv != NULL) {
            char nombre[1024];
            FILE* t;
            snprintf(nombre, sizeof nombre, "%s/%u.paq.tsv", tsv, i);
            if ((t = fopen(nombre, "w")) != NULL) {
                fprintf(t, "# %s (pase caliente de la ronda 1)\nframe\tdibujos\tvacios\tlotes\tlotes_censo\tvertices\tindices\tprimitivos\tmatrices\t"
                           "max_pal\tb_vtx\tb_mtx\tb_idx\tb_pal\tb_est\tdl\tdl_aciertos\tdl_fallos\tdl_inval\tdl_noguard\tdib_cache\t"
                           "c_estado\tc_suceso\tc_formato\tc_clase\tc_paleta\tc_u16\tus_caliente\n",
                        rutas[i]);
                for (f = 0; f < d.n_frames; f++) {
                    const Fila* x = &fl[f];
                    fprintf(t, "%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%.1f\n", f, x->dib,
                            x->vacios, x->lotes, x->censo, x->vtx, x->idx, x->prim, x->mtx, x->maxpal, x->b_vtx, x->b_mtx, x->b_idx, x->b_pal, x->b_est,
                            x->dl, x->aci, x->fal, x->inv, x->nog, x->dibc, x->c_est, x->c_suc, x->c_fmt, x->c_cla, x->c_pal, x->c_u16, x->us_paq_cal);
                }
                fclose(t);
            }
        }
        free(fl), free(us), free(uf), free(uc), free(ud), free(ue), free(tmp), free(g_est);
        g_est = NULL;
        dff_repro_cerrar(&rp);
        dff_cerrar(&d);
    }
    if (abiertos == 0) {
        fprintf(stderr, "gxpaq_medir: ningún .dff (son datos del juego: no se versionan)\n");
        return 77;
    }
    return fallos ? 1 : 0;
}
