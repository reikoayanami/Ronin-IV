/* RKO (02/12/26 19:12) — T9.10b (A): gxsomb_medir, las CIFRAS de gxsomb y de la memo de describir sobre capturas .dff del juego (no es ctest: las .dff no
 * se versionan; sale 77 sin ninguna). Recorrido como port/tests/gxtev_medir.c (T9.10a): estado inicial (registro grabado + la FIFO de
 * dff_estado_fifo(DFF_ESTADO_TLUT) como un frame más) y cada frame con dff_repro_frame_entero; gxpaq_frame (sin caché de DL) da los lotes y
 * gxestado por pasos guarda el registro y el banco de 0xE0-0xE7 de cada dibujo.
 *
 *   gxsomb_medir [--rondas R] [--volcar DIR] [--paleta P] [--claves FICH] FICHERO.dff…   (o --lista FICH)
 *   (--claves: una línea «dff<TAB>clave<TAB>etapas» por cada clave de cada .dff: la lista por escena para el precalentado de la caché)
 *
 * Por .dff (una línea TSV) y en total:
 *  - claves (gxtev_clave de los dibujos que empiezan lote: lo que la caché de sombreadores tiene que tener para la escena) y textos distintos
 *    (FNV-1a de los 4 textos de producción: misma clave ⇒ mismo texto se comprueba; formas distintas con el mismo texto se cuentan);
 *  - µs de generar los 4 textos (GLSL v/f, CG v/f; mediana de R) por clave, tamaño de los textos y etapas;
 *  - PRESUPUESTO: por lote, n_paleta de gxpaq (cfg.max_paleta = P, 64 por defecto como el backend) y el nv de la forma: lotes cuyo vértice
 *    (nv + 3·n_paleta + 4 de u_proy) pasa de los 128 vec4 de GLES2; máximos de nv, luces, post-matrices, n_paleta, varyings y atributos;
 *  - LA MEMO: gxtev_describir_memo en TODOS los dibujos en orden (y aparte solo en los que empiezan lote, lo que hará la Vita) frente a
 *    gxtev_describir: GxTevDesc distintos (tiene que ser 0), cuántas descripciones se ahorran, y µs por frame de describir siempre frente a la
 *    memo en los lotes (mediana de R).
 * Con --volcar DIR escribe los textos de cada clave nueva (k<clave>_<glsl|cg>_<v|f>.txt, producción) para build/t910b/a/validar.sh y la cuenta
 * de instrucciones. */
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
#include "gxsomb.h"
#include "gxtev.h"

static int64_t reloj_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
}
static volatile uint64_t g_sumidero;

typedef struct Foto {
    GxRegFile r;
    GxTevBanco k;
    int32_t lote; /* índice del lote que empieza en este dibujo, −1 si no empieza ninguno */
} Foto;

typedef struct Vis {
    GxEstado* es;
    GxTevBanco k;
    Foto* f;
    uint32_t n, cap, num;
    const int32_t* empieza;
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
        v->f[v->n].lote = num < v->n_emp ? v->empieza[num] : -1;
        v->n++;
    }
    gxestado_orden_fin(v->es, r, c);
    return 0;
}

/* tabla clave → hash de los textos */
typedef struct Ent {
    uint64_t clave, htex;
} Ent;
typedef struct Tabla {
    Ent* t;
    uint32_t cap, n;
} Tabla;
static Ent* tabla_buscar(Tabla* c, uint64_t h, int* nueva) {
    uint32_t i;
    if (h == 0) h = 1;
    if (2 * (c->n + 1) > c->cap) {
        Tabla d;
        uint32_t j;
        d.cap = c->cap ? 2 * c->cap : 1024, d.n = 0;
        d.t = (Ent*)calloc(d.cap, sizeof *d.t);
        for (j = 0; j < c->cap; j++)
            if (c->t[j].clave) {
                int x;
                *tabla_buscar(&d, c->t[j].clave, &x) = c->t[j];
            }
        free(c->t);
        *c = d;
    }
    for (i = (uint32_t)(h ^ (h >> 29)) & (c->cap - 1);; i = (i + 1) & (c->cap - 1)) {
        if (c->t[i].clave == h) {
            *nueva = 0;
            return &c->t[i];
        }
        if (c->t[i].clave == 0) {
            c->t[i].clave = h, c->n++;
            *nueva = 1;
            return &c->t[i];
        }
    }
}
static uint64_t fnv(const void* p, size_t n, uint64_t h) {
    const uint8_t* b = (const uint8_t*)p;
    size_t i;
    for (i = 0; i < n; i++) h = (h ^ b[i]) * 0x100000001b3ull;
    return h;
}
static int cmp_d(const void* a, const void* b) {
    const double x = *(const double*)a, y = *(const double*)b;
    return x < y ? -1 : x > y;
}

#define TAM 131072
static char g_t[4][TAM];
static const char* const NOM[4] = {"glsl_v", "glsl_f", "cg_v", "cg_f"};

/* los 4 textos de producción; devuelve el hash de los cuatro y sus largos */
static uint64_t textos(const GxTevForma* f, unsigned max_paleta, int len[4]) {
    GxSombOpc o;
    uint64_t h = 0xcbf29ce484222325ull;
    unsigned i;
    o.banco = 0, o.max_paleta = (uint16_t)max_paleta;
    for (i = 0; i < 4; i++) {
        o.lenguaje = (uint8_t)(i >> 1);
        len[i] = gxsomb_texto(f, &o, i & 1u, g_t[i], TAM);
        if (len[i] > 0 && len[i] < TAM) h = fnv(g_t[i], (size_t)len[i], h);
    }
    return h;
}

typedef struct Tot {
    uint64_t lotes, lotes_excede, dib, memo_dif, memo_desc, memo_lotes_desc, memo_lotes, clave_texto_dif;
    uint32_t max_nv, max_luces, max_post, max_pal, max_var, max_atr, max_unif, max_etapas;
    uint32_t hist_pal[8]; /* n_paleta: ≤8, ≤16, ≤24, ≤28, ≤32, ≤48, ≤64, >64 */
} Tot;

int main(int argc, char** argv) {
    static Dff d;
    static GxTevDesc dd, dm;
    static GxTevMemo memo_t, memo_l;
    const char* lista[256];
    const char* volcar = NULL;
    FILE* fcl = NULL;
    int nl = 0, i, rondas = 3, abiertas = 0;
    unsigned max_pal = GXPAQ_PALETA_DEF;
    char linea[1024];
    Tabla gl_claves, gl_textos;
    Tot T;
    double us_gen_sum = 0, us_gen_n = 0, bytes_f = 0, bytes_v = 0, bytes_cf = 0;
    double us_gen_max = 0;
    double etapas_bytes[17] = {0}, etapas_n[17] = {0};
    memset(&gl_claves, 0, sizeof gl_claves), memset(&gl_textos, 0, sizeof gl_textos), memset(&T, 0, sizeof T);
    if (getenv("GXSOMB_RAPIDO")) gxsomb_rapido = 1; /* RKO (11/12/26 11:20) — T9.19 (B): los textos aproximados / sin el discard trivial (gxsomb.h) */
    if (getenv("GXSOMB_SIN_DESCARTE")) gxsomb_descarte_trivial = 0;
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--rondas") == 0 && i + 1 < argc) rondas = atoi(argv[++i]);
        else if (strcmp(argv[i], "--volcar") == 0 && i + 1 < argc) volcar = argv[++i];
        else if (strcmp(argv[i], "--paleta") == 0 && i + 1 < argc) max_pal = (unsigned)atoi(argv[++i]);
        else if (strcmp(argv[i], "--claves") == 0 && i + 1 < argc) fcl = fopen(argv[++i], "w");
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
    if (rondas > 16) rondas = 16;
    printf("# gxsomb_medir: paleta de gxpaq %u; textos con max_paleta %u; mediana de %d rondas\n", max_pal, (unsigned)GXSOMB_PALETA_DEF, rondas);
    printf("dff\tframes\tlotes_frame\tclaves\tclaves_frame_max\tmax_pal\tlotes_excede128\tmax_nv\tmemo_dif\tmemo_desc_todos\tmemo_desc_lotes\t"
           "us_desc_lotes\tus_memo_lotes\n");
    for (i = 0; i < nl; i++) {
        DffRepro rp;
        GxRegFile ref;
        GxEstado es, es_p;
        GxPaq p;
        GxPaqConfig cfg;
        Vis v;
        Tabla claves, cfr;
        uint32_t ne, n_est, f, j, cl_max = 0, max_pal_dff = 0, excede = 0, max_nv_dff = 0;
        uint64_t mdif = 0, mdesc_t = 0, mdesc_l = 0, nlotes = 0, ndib = 0;
        double us_desc = 0, us_memo = 0;
        uint8_t* est;
        const uint8_t* fifo;
        int32_t* empieza = NULL;
        uint32_t cap_emp = 0;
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
        cfg.max_paleta = max_pal, cfg.cache_kb = GXPAQ_CACHE_KB_DEF, cfg.cache_dl = 0;
        gxpaq_iniciar(&p, &cfg);
        gxestado_iniciar(&es), gxestado_iniciar(&es_p);
        gxestado_restaurar_registro(&es, &ref), gxestado_restaurar_registro(&es_p, &ref);
        memset(&v, 0, sizeof v);
        memset(&claves, 0, sizeof claves), memset(&cfr, 0, sizeof cfr);
        v.es = &es;
        gxtev_banco_iniciar(&v.k, &ref);
        gxtev_memo_iniciar(&memo_t), gxtev_memo_iniciar(&memo_l);
        dff_repro_frame(&rp, 0);
        gxpaq_frame(&p, &es_p, est, n_est, &rp.mem);
        gxestado_frame_empezar(&es, &rp.mem);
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
                    empieza = (int32_t*)realloc(empieza, nc * sizeof *empieza);
                    for (j = cap_emp; j < nc; j++) empieza[j] = -1;
                    cap_emp = nc;
                }
                empieza[num] = (int32_t)l;
                if (num + 1 > nem) nem = num + 1;
            }
            v.empieza = empieza, v.n_emp = nem;
            v.n = 0, v.num = 0;
            gxestado_frame_empezar(&es, &rp.mem);
            gxestado_frame_acabar(&es, gxdec_run(&es.dec, fifo, len, vis, &v));
            for (l = 0; l < nem; l++) empieza[l] = -1;
            if (cfr.t) memset(cfr.t, 0, cfr.cap * sizeof *cfr.t);
            cfr.n = 0;
            ndib += v.n;
            for (j = 0; j < v.n; j++) {
                int nueva;
                const GxTevDesc* pm;
                gxtev_describir(&v.f[j].r, &v.f[j].k, &dd);
                /* la memo en todos los dibujos, en orden */
                pm = gxtev_describir_memo(&memo_t, &v.f[j].r, &v.f[j].k, &nueva);
                if (memcmp(pm, &dd, sizeof dd) != 0) mdif++;
                mdesc_t += (uint64_t)nueva;
                if (v.f[j].lote >= 0) {
                    const GxPaqLote* L = &p.lotes[v.f[j].lote];
                    const uint64_t cl = gxtev_clave(&dd);
                    GxSombDisp ds;
                    GxSombOpc o;
                    Ent* e;
                    int nv_, lens[4], x;
                    uint32_t un;
                    pm = gxtev_describir_memo(&memo_l, &v.f[j].r, &v.f[j].k, &nueva);
                    if (memcmp(pm, &dd, sizeof dd) != 0) mdif++;
                    mdesc_l += (uint64_t)nueva;
                    nlotes++;
                    tabla_buscar(&cfr, cl, &x);
                    e = tabla_buscar(&claves, cl, &nv_);
                    if (nv_ && fcl)
                        fprintf(fcl, "%s\t%08lx%08lx\t%u\n", lista[i], (unsigned long)(cl >> 32), (unsigned long)(cl & 0xFFFFFFFFu), (unsigned)dd.forma.n_etapas);
                    e = tabla_buscar(&gl_claves, cl, &nv_);
                    if (nv_) { /* clave nueva en todo el corpus: textos, tiempo, tamaños */
                        const uint64_t h = textos(&dd.forma, GXSOMB_PALETA_DEF, lens);
                        double tt[16];
                        int r2, k2;
                        Ent* et;
                        e->htex = h;
                        et = tabla_buscar(&gl_textos, h, &k2);
                        (void)et;
                        for (r2 = 0; r2 < rondas; r2++) {
                            const int64_t t0 = reloj_ns();
                            int ls[4];
                            g_sumidero ^= textos(&dd.forma, GXSOMB_PALETA_DEF, ls);
                            tt[r2] = (double)(reloj_ns() - t0) / 1000.0;
                        }
                        qsort(tt, (size_t)rondas, sizeof tt[0], cmp_d);
                        us_gen_sum += tt[rondas / 2], us_gen_n += 1;
                        if (tt[rondas / 2] > us_gen_max) us_gen_max = tt[rondas / 2];
                        bytes_v += lens[0], bytes_f += lens[1], bytes_cf += lens[3];
                        etapas_bytes[dd.forma.n_etapas] += lens[1], etapas_n[dd.forma.n_etapas] += 1;
                        if (dd.forma.n_etapas > T.max_etapas) T.max_etapas = dd.forma.n_etapas;
                        if (volcar) {
                            unsigned q;
                            for (q = 0; q < 4; q++) {
                                char ruta[600];
                                FILE* fp;
                                snprintf(ruta, sizeof ruta, "%s/k%08lx%08lx_%s.txt", volcar, (unsigned long)(cl >> 32), (unsigned long)(cl & 0xFFFFFFFFu),
                                         NOM[q]);
                                fp = fopen(ruta, "w");
                                if (fp) fwrite(g_t[q], 1, (size_t)lens[q], fp), fclose(fp);
                            }
                        }
                    } else if (dd.forma.n_etapas) {
                        /* misma clave ⇒ mismo texto (de vez en cuando: es caro) */
                        if ((nlotes & 63u) == 0) {
                            int ls[4];
                            if (textos(&dd.forma, GXSOMB_PALETA_DEF, ls) != e->htex) T.clave_texto_dif++;
                        }
                    }
                    /* el presupuesto */
                    o.lenguaje = 0, o.banco = 0, o.max_paleta = (uint16_t)(L->n_paleta ? L->n_paleta : 1u);
                    gxsomb_disposicion(&dd.forma, &o, &ds);
                    un = ds.nv + 3u * L->n_paleta + 4u;
                    if (un > 128u) excede++;
                    if (L->n_paleta > max_pal_dff) max_pal_dff = L->n_paleta;
                    if (ds.nv > max_nv_dff) max_nv_dff = ds.nv;
                    if (ds.nv > T.max_nv) T.max_nv = ds.nv;
                    if (ds.n_luces > T.max_luces) T.max_luces = ds.n_luces;
                    if (ds.n_post > T.max_post) T.max_post = ds.n_post;
                    if (ds.varyings > T.max_var) T.max_var = ds.varyings;
                    if (ds.n_atrib > T.max_atr) T.max_atr = ds.n_atrib;
                    if (un > T.max_unif) T.max_unif = un;
                    {
                        const uint32_t np = L->n_paleta;
                        const unsigned b = np <= 8 ? 0 : np <= 16 ? 1 : np <= 24 ? 2 : np <= 28 ? 3 : np <= 32 ? 4 : np <= 48 ? 5 : np <= 64 ? 6 : 7;
                        T.hist_pal[b]++;
                    }
                }
            }
            if (cfr.n > cl_max) cl_max = cfr.n;
            /* el reloj: describir en los lotes frente a la memo en los lotes (memo fría al empezar el frame no: vive entre frames) */
            for (rr = 0; rr < rondas; rr++) {
                const int64_t t0 = reloj_ns();
                for (j = 0; j < v.n; j++) {
                    if (v.f[j].lote < 0) continue;
                    gxtev_describir(&v.f[j].r, &v.f[j].k, &dm);
                    g_sumidero ^= dm.forma.n_etapas;
                }
                t[rr] = (double)(reloj_ns() - t0) / 1000.0;
            }
            qsort(t, (size_t)rondas, sizeof t[0], cmp_d);
            us_desc += t[rondas / 2];
            for (rr = 0; rr < rondas; rr++) {
                static GxTevMemo mm;
                int64_t t0;
                mm = memo_l; /* el estado de la memo al acabar el frame anterior … aproximado: la de los lotes ya pasó por este frame */
                t0 = reloj_ns();
                for (j = 0; j < v.n; j++) {
                    int nueva;
                    if (v.f[j].lote < 0) continue;
                    g_sumidero ^= gxtev_describir_memo(&mm, &v.f[j].r, &v.f[j].k, &nueva)->forma.n_etapas;
                }
                t[rr] = (double)(reloj_ns() - t0) / 1000.0;
            }
            qsort(t, (size_t)rondas, sizeof t[0], cmp_d);
            us_memo += t[rondas / 2];
        }
        {
            const double nf = d.n_frames ? (double)d.n_frames : 1.0;
            printf("%s\t%u\t%.1f\t%u\t%u\t%u\t%u\t%u\t%llu\t%llu/%llu\t%llu/%llu\t%.1f\t%.1f\n", lista[i], d.n_frames, (double)nlotes / nf,
                   claves.n, cl_max, max_pal_dff, excede, max_nv_dff, (unsigned long long)mdif, (unsigned long long)mdesc_t, (unsigned long long)ndib,
                   (unsigned long long)mdesc_l, (unsigned long long)nlotes, us_desc / nf, us_memo / nf);
            fflush(stdout);
        }
        T.lotes += nlotes, T.lotes_excede += excede, T.dib += ndib, T.memo_dif += mdif, T.memo_desc += mdesc_t, T.memo_lotes_desc += mdesc_l;
        T.memo_lotes += nlotes;
        if (max_pal_dff > T.max_pal) T.max_pal = max_pal_dff;
        free(claves.t), free(cfr.t), free(empieza), free(v.f), free(est);
        gxpaq_cerrar(&p);
        gxestado_cerrar(&es), gxestado_cerrar(&es_p);
        dff_repro_cerrar(&rp);
        dff_cerrar(&d);
    }
    if (!abiertas) return 77;
    printf("# TOTAL: %d .dff, %llu dibujos, %llu lotes; claves %u, textos distintos %u, misma clave con otro texto %llu\n", abiertas,
           (unsigned long long)T.dib, (unsigned long long)T.lotes, gl_claves.n, gl_textos.n, (unsigned long long)T.clave_texto_dif);
    printf("# generar los 4 textos: %.1f µs de media por clave (máx. %.1f); bytes medios: GLSL v %.0f, GLSL f %.0f, CG f %.0f; etapas máx. %u\n",
           us_gen_n ? us_gen_sum / us_gen_n : 0.0, us_gen_max, us_gen_n ? bytes_v / us_gen_n : 0.0, us_gen_n ? bytes_f / us_gen_n : 0.0,
           us_gen_n ? bytes_cf / us_gen_n : 0.0, T.max_etapas);
    for (i = 1; i <= 16; i++)
        if (etapas_n[i] > 0) printf("#   %d etapas: %.0f claves, GLSL f %.0f bytes de media\n", i, etapas_n[i], etapas_bytes[i] / etapas_n[i]);
    printf("# presupuesto: max nv %u, luces %u, post %u, n_paleta %u, varyings %u, atributos %u, uniformes del vértice %u; lotes > 128 vec4: %llu de %llu\n",
           T.max_nv, T.max_luces, T.max_post, T.max_pal, T.max_var, T.max_atr, T.max_unif, (unsigned long long)T.lotes_excede, (unsigned long long)T.lotes);
    printf("# n_paleta por lote: ≤8 %u, ≤16 %u, ≤24 %u, ≤28 %u, ≤32 %u, ≤48 %u, ≤64 %u, >64 %u\n", T.hist_pal[0], T.hist_pal[1], T.hist_pal[2], T.hist_pal[3],
           T.hist_pal[4], T.hist_pal[5], T.hist_pal[6], T.hist_pal[7]);
    printf("# memo: %llu GxTevDesc distintos de describir (tiene que ser 0); describe %llu de %llu dibujos (todos) y %llu de %llu lotes\n",
           (unsigned long long)T.memo_dif, (unsigned long long)T.memo_desc, (unsigned long long)T.dib, (unsigned long long)T.memo_lotes_desc,
           (unsigned long long)T.memo_lotes);
    free(gl_claves.t), free(gl_textos.t);
    if (fcl) fclose(fcl);
    return T.memo_dif || T.clave_texto_dif ? 1 : 0;
}
