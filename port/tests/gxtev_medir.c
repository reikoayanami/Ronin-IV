/* RKO (28/11/26 21:17) — T9.10a (A): gxtev_medir, las CIFRAS de gxtev sobre capturas .dff del juego (no es ctest: las .dff no se versionan; sale 77 sin
 * ninguna). Recorrido como port/tests/gxtex_medir.c y gxpaq_medir.c (T9.9a/b): el estado inicial como en dffview (registro grabado + la FIFO de
 * dff_estado_fifo(DFF_ESTADO_TLUT) como un frame más) y cada frame con dff_repro_frame_entero.
 *
 *   gxtev_medir [--rondas R] FICHERO.dff…   (o --lista FICH)
 *
 * Por frame: (1) gxpaq_frame (sin caché de DL: numeración limpia) da los dibujos que EMPIEZAN un lote (GxPaqLote.dib[0].num); (2) gxestado por
 * pasos (gxestado_frame_empezar + gxdec_run con un visitante propio, como gxestado.h) numera TODAS las órdenes de dibujo igual que gxpaq (con las
 * vacías) y, en cada dibujo que llega a gxestado, guarda una copia del registro y del banco de 0xE0-0xE7 (gxtev_banco_bp en cada BP). Después se
 * cronometra, sobre esas copias y fuera del recorrido, gxtev_describir + gxtev_clave: (a) en TODOS los dibujos y (b) solo en los que empiezan lote
 * (lo que hará la Vita: una descripción por lote). µs por frame = mediana de las R rondas de la suma del frame, media de los frames.
 * Claves: distintas en toda la .dff (lo que tendría que precalentar la caché de sombreadores para esa escena), media y máximo por frame, y
 * descripciones enteras distintas (forma + valores: los uniformes que cambian). Marcas: dibujos con indirecta / textura Z / alfa de bump / raro. */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "dff.h"
#include "gxdec.h"
#include "gxestado.h"
#include "gxpaq.h"
#include "gxtev.h"

static int64_t reloj_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
}

static volatile uint64_t g_sumidero; /* que el compilador no quite el trabajo cronometrado */

typedef struct Foto {
    GxRegFile r;
    GxTevBanco k;
    uint8_t lote; /* 1: empieza un lote de gxpaq */
} Foto;

typedef struct Vis {
    GxEstado* es;
    GxTevBanco k;
    Foto* f;
    uint32_t n, cap, num;
    const uint8_t* empieza; /* por número de dibujo del frame */
    uint32_t n_emp;
} Vis;

static int vis(void* ud, const GxRegFile* r, const GxCmd* c) {
    Vis* v = (Vis*)ud;
    GxEstOrden o;
    uint32_t num = 0;
    if (c->tipo == GXDEC_BP) gxtev_banco_bp(&v->k, c->reg, c->valor);
    if (c->tipo == GXDEC_DIBUJO) num = v->num++;
    if (!gxestado_orden(v->es, r, c, &o)) return 0;
    if (c->tipo == GXDEC_DIBUJO) {
        if (v->n == v->cap) {
            v->cap = v->cap ? 2 * v->cap : 4096;
            v->f = (Foto*)realloc(v->f, (size_t)v->cap * sizeof *v->f);
            if (v->f == NULL) return 1;
        }
        v->f[v->n].r = *r;
        v->f[v->n].k = v->k;
        v->f[v->n].lote = (uint8_t)(num < v->n_emp && v->empieza[num]);
        v->n++;
    }
    gxestado_orden_fin(v->es, r, c);
    return 0;
}

/* claves (64 bits) distintas: tabla abierta simple */
typedef struct Conj {
    uint64_t* t;
    uint32_t cap, n;
} Conj;
static int conj_pon(Conj* c, uint64_t h) {
    uint32_t i;
    if (h == 0) h = 1;
    if (2 * (c->n + 1) > c->cap) {
        Conj d;
        uint32_t j;
        d.cap = c->cap ? 2 * c->cap : 1024, d.n = 0;
        d.t = (uint64_t*)calloc(d.cap, sizeof *d.t);
        for (j = 0; j < c->cap; j++)
            if (c->t[j]) conj_pon(&d, c->t[j]);
        free(c->t);
        *c = d;
    }
    for (i = (uint32_t)(h ^ (h >> 29)) & (c->cap - 1);; i = (i + 1) & (c->cap - 1)) {
        if (c->t[i] == h) return 0;
        if (c->t[i] == 0) {
            c->t[i] = h, c->n++;
            return 1;
        }
    }
}
static uint64_t fnv(const void* p, size_t n) {
    const uint8_t* b = (const uint8_t*)p;
    uint64_t h = 0xcbf29ce484222325ull;
    size_t i;
    for (i = 0; i < n; i++) h = (h ^ b[i]) * 0x100000001b3ull;
    return h;
}
static int cmp_d(const void* a, const void* b) {
    const double x = *(const double*)a, y = *(const double*)b;
    return x < y ? -1 : x > y;
}

int main(int argc, char** argv) {
    static Dff d;
    const char* lista[256];
    int nl = 0, i, rondas = 3, abiertas = 0;
    char linea[1024];
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--rondas") == 0 && i + 1 < argc) rondas = atoi(argv[++i]);
        else if (strcmp(argv[i], "--lista") == 0 && i + 1 < argc) {
            FILE* f = fopen(argv[++i], "r");
            if (f == NULL) return 77;
            while (nl < 256 && fgets(linea, sizeof linea, f)) {
                size_t k = strlen(linea);
                while (k && (linea[k - 1] == '\n' || linea[k - 1] == ' ')) linea[--k] = 0;
                if (k) lista[nl++] = strdup(linea);
            }
            fclose(f);
        } else if (nl < 256) lista[nl++] = argv[i];
    }
    if (rondas < 1) rondas = 1;
    printf("# gxtev_medir: µs por frame de gxtev_describir + gxtev_clave (mediana de %d rondas); sizeof(GxTevDesc) = %u, sizeof(GxTevForma) = %u\n", rondas,
           (unsigned)sizeof(GxTevDesc), (unsigned)sizeof(GxTevForma));
    printf("dff\tframes\tdib_frame\tlotes_frame\tus_todos\tus_lotes\tns_desc\tclaves_dff\tclaves_frame\tclaves_frame_max\tdesc_dff\tetapas_max\tm_ind\tm_ztex\tm_bump\tm_raro\n");
    for (i = 0; i < nl; i++) {
        DffRepro rp;
        GxRegFile ref;
        GxEstado es, es_p;
        GxPaq p;
        GxPaqConfig cfg;
        Vis v;
        Conj claves, descs, cfr;
        uint32_t ne, n_est, f, j;
        uint8_t* est;
        const uint8_t* fifo;
        double sum_todos = 0, sum_lotes = 0, nd = 0, nlotes = 0, cl_fr = 0, ns_desc = 0;
        uint32_t cl_max = 0, et_max = 0, m[4] = {0, 0, 0, 0};
        uint8_t* empieza = NULL;
        uint32_t cap_emp = 0;
        static GxTevDesc dd;
        if (dff_abrir(&d, lista[i]) != DFF_OK) {
            fprintf(stderr, "no abre %s\n", lista[i]);
            continue;
        }
        abiertas++;
        dff_repro_iniciar(&rp, &d, 1);
        dff_estado_regfile(&d, &ref);
        ne = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
        est = (uint8_t*)malloc(ne + 1u);
        n_est = dff_estado_fifo(&d, DFF_ESTADO_TLUT, est, ne);
        memset(&cfg, 0, sizeof cfg);
        cfg.max_paleta = GXPAQ_PALETA_DEF, cfg.cache_kb = GXPAQ_CACHE_KB_DEF, cfg.cache_dl = 0;
        gxpaq_iniciar(&p, &cfg);
        gxestado_iniciar(&es), gxestado_iniciar(&es_p);
        gxestado_restaurar_registro(&es, &ref), gxestado_restaurar_registro(&es_p, &ref);
        memset(&v, 0, sizeof v);
        memset(&claves, 0, sizeof claves), memset(&descs, 0, sizeof descs), memset(&cfr, 0, sizeof cfr);
        v.es = &es;
        gxtev_banco_iniciar(&v.k, &ref);
        dff_repro_frame(&rp, 0);
        gxpaq_frame(&p, &es_p, est, n_est, &rp.mem);
        gxestado_frame_empezar(&es, &rp.mem);
        v.n = 0, v.num = 0, v.n_emp = 0;
        gxestado_frame_acabar(&es, gxdec_run(&es.dec, est, n_est, vis, &v));
        for (f = 0; f < d.n_frames; f++) {
            uint32_t len, l, nem = 0;
            double t[16];
            int rr;
            dff_repro_frame_entero(&rp, f, &fifo, &len);
            gxpaq_frame(&p, &es_p, fifo, len, &rp.mem);
            for (l = 0; l < p.n_lotes; l++) {
                const uint32_t num = p.lotes[l].dib[0].num;
                if (num >= cap_emp) {
                    const uint32_t nc = num * 2u + 1024u;
                    empieza = (uint8_t*)realloc(empieza, nc);
                    memset(empieza + cap_emp, 0, nc - cap_emp);
                    cap_emp = nc;
                }
                empieza[num] = 1;
                if (num + 1 > nem) nem = num + 1;
            }
            v.empieza = empieza, v.n_emp = nem;
            v.n = 0, v.num = 0;
            gxestado_frame_empezar(&es, &rp.mem);
            gxestado_frame_acabar(&es, gxdec_run(&es.dec, fifo, len, vis, &v));
            for (l = 0; l < nem; l++) empieza[l] = 0;
            /* cifras de claves y marcas (fuera del reloj) */
            if (cfr.t) memset(cfr.t, 0, cfr.cap * sizeof *cfr.t);
            cfr.n = 0;
            for (j = 0; j < v.n; j++) {
                gxtev_describir(&v.f[j].r, &v.f[j].k, &dd);
                conj_pon(&claves, gxtev_clave(&dd));
                conj_pon(&cfr, gxtev_clave(&dd));
                conj_pon(&descs, fnv(&dd.forma, sizeof dd.forma) ^ (fnv(&dd.val, sizeof dd.val) * 31u));
                if (dd.forma.n_etapas > et_max) et_max = dd.forma.n_etapas;
                if (dd.marcas & GXTEV_M_IND) m[0]++;
                if (dd.marcas & GXTEV_M_ZTEX) m[1]++;
                if (dd.marcas & GXTEV_M_BUMP) m[2]++;
                if (dd.marcas & GXTEV_M_RARO) m[3]++;
                if (v.f[j].lote) nlotes++;
            }
            cl_fr += cfr.n;
            if (cfr.n > cl_max) cl_max = cfr.n;
            nd += v.n;
            /* el reloj: (a) todos, (b) los que empiezan lote */
            for (rr = 0; rr < rondas && rr < 16; rr++) {
                int64_t t0 = reloj_ns();
                for (j = 0; j < v.n; j++) {
                    gxtev_describir(&v.f[j].r, &v.f[j].k, &dd);
                    g_sumidero ^= gxtev_clave(&dd);
                }
                t[rr] = (double)(reloj_ns() - t0) / 1000.0;
            }
            qsort(t, (size_t)(rondas < 16 ? rondas : 16), sizeof t[0], cmp_d);
            sum_todos += t[(rondas < 16 ? rondas : 16) / 2];
            for (rr = 0; rr < rondas && rr < 16; rr++) {
                int64_t t0 = reloj_ns();
                for (j = 0; j < v.n; j++) {
                    if (!v.f[j].lote) continue;
                    gxtev_describir(&v.f[j].r, &v.f[j].k, &dd);
                    g_sumidero ^= gxtev_clave(&dd);
                }
                t[rr] = (double)(reloj_ns() - t0) / 1000.0;
            }
            qsort(t, (size_t)(rondas < 16 ? rondas : 16), sizeof t[0], cmp_d);
            sum_lotes += t[(rondas < 16 ? rondas : 16) / 2];
        }
        {
            const char* nom = strrchr(lista[i], '/');
            const double nf = d.n_frames ? (double)d.n_frames : 1.0;
            ns_desc = nd > 0 ? sum_todos * 1000.0 / nd : 0.0;
            printf("%s\t%u\t%.1f\t%.1f\t%.1f\t%.1f\t%.0f\t%u\t%.1f\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n", nom ? nom + 1 : lista[i], d.n_frames, nd / nf, nlotes / nf,
                   sum_todos / nf, sum_lotes / nf, ns_desc, claves.n, cl_fr / nf, cl_max, descs.n, et_max, m[0], m[1], m[2], m[3]);
            fflush(stdout);
        }
        free(claves.t), free(descs.t), free(cfr.t), free(empieza), free(v.f), free(est);
        gxpaq_cerrar(&p);
        gxestado_cerrar(&es), gxestado_cerrar(&es_p);
        dff_repro_cerrar(&rp);
        dff_cerrar(&d);
    }
    return abiertas ? 0 : 77;
}
