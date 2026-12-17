/* RKO (28/11/26 02:18) — T9.9b (A): gxtex_medir, las CIFRAS de gxtex sobre capturas .dff del juego (no es ctest: las .dff no se versionan; sale 77
 * sin ninguna). Modelo: port/tests/gxpaq_medir.c (T9.9a): el estado inicial como en dffview (registro grabado + la FIFO de
 * dff_estado_fifo(DFF_ESTADO_TLUT) como un frame más) y cada frame con dff_repro_frame_entero.
 *
 *   gxtex_medir [--rondas R] [--tope KB] [--alin N] FICHERO.dff…   (o --lista FICH)
 * RKO (04/12/26 09:36) — T9.13a (B): --ver N = GxTexCacheCfg.ver_modo (0 memo de versiones, por defecto; 1 el hash siempre, como T9.9b; 2 memo
 * con el memcmp de la libc; 3 ablación, solo tiempo; RKO (04/12/26 09:54) — T9.13a (B): 4 lote, 5 suma, 6 suma en lote; RKO (04/12/26 10:22): numeración nueva
 * de gxtex.h, 0 = suma en lote, 4 memo en lote, 5 suma, 6 memo). RKO (04/12/26 11:19): sin --ver, GXTEX_VER_DEF (en el PC, 6)
 *
 * El camino del backend: gxestado_frame con un visitante que, en cada dibujo, toma los mapas pendientes (gxestado_tex_pendientes, con su
 * gxestado_tex_tlut, como gxestado al resolver), los guarda como sucios y convierte (gxtex_mapa) los que el dibujo usa
 * (gxtex_mapas_usados). Se cronometra solo el trabajo de gxtex en cada dibujo (gxtex_entrada_mapa + gxtex_cache_textura: ids, versiones
 * —el hash del contenido, una vez por frame y clave—, búsqueda y conversión), no gxestado ni gxdec.
 *   FRÍA     la caché vaciada al empezar cada frame: todo lo que usa el frame se convierte (el primer frame de una escena, o sin caché).
 *   CALIENTE la caché viva (tras un pase entero de calentamiento): lo de un juego en marcha.
 * Por .dff: la mediana de las R rondas de la media de µs por frame (fría y caliente); por frame (del pase caliente de la ronda 1, y de
 * la fría para las conversiones): texturas distintas usadas, conversiones por formato destino, bytes GX y Vita del frame entero (fría),
 * aciertos, pico de memoria de la caché (KiB). */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "dff.h"
#include "gxdec.h"
#include "gxestado.h"
#include "gxtex.h"

static int64_t reloj_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
}

typedef struct Vis {
    GxTexCache* c;
    unsigned sucias;
    int64_t ns;
    uint32_t usos;
} Vis;

static int visitante(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* cm, const GxEstOrden* o) {
    Vis* v = (Vis*)ud;
    unsigned pend, usar, m;
    int re;
    int64_t t0;
    (void)o;
    if (cm->tipo != GXDEC_DIBUJO) return 0;
    pend = gxestado_tex_pendientes(es);
    for (m = 0; m < 8; m++)
        if (pend & (1u << m)) (void)gxestado_tex_tlut(es, r, m, &re);
    v->sucias |= pend;
    usar = v->sucias & gxtex_mapas_usados(r);
    if (usar == 0) return 0;
    v->sucias &= ~usar;
    t0 = reloj_ns();
    for (m = 0; m < 8; m++)
        if (usar & (1u << m)) (void)gxtex_mapa(v->c, es, r, m), v->usos++;
    v->ns += reloj_ns() - t0;
    return 0;
}

static int cmp_d(const void* a, const void* b) {
    const double x = *(const double*)a, y = *(const double*)b;
    return x < y ? -1 : x > y;
}

typedef struct Cifras {
    double us_fria, us_cal;
    double conv_fria, bytes_gx, bytes_vita, aciertos_cal, pedidas_cal, usos, hash_cal;
    uint32_t kb_pico, por_fmt[9], frames, max_conv, cmpr_rgba8;
    uint64_t pico_fria_kb;
} Cifras;

static GxRegFile g_ref;
static uint8_t* g_est;
static uint32_t g_n_est;

/* un pase entero (estado inicial + frames) con la caché c; fria = vaciarla cada frame. Devuelve µs medios por frame */
static double pase(const Dff* d, DffRepro* rp, GxTexCache* c, int fria, Cifras* cf) {
    static GxEstado es;
    Vis v;
    uint32_t f, n;
    const uint8_t* fifo;
    int64_t ns = 0;
    gxestado_iniciar(&es);
    gxestado_restaurar_registro(&es, &g_ref);
    memset(&v, 0, sizeof v);
    v.c = c;
    dff_repro_frame(rp, 0);
    gxtex_cache_frame(c);
    gxestado_frame(&es, g_est, g_n_est, &rp->mem, visitante, &v);
    for (f = 0; f < d->n_frames; f++) {
        dff_repro_frame_entero(rp, f, &fifo, &n);
        if (fria) gxtex_cache_vaciar(c);
        gxtex_cache_frame(c);
        v.ns = 0, v.usos = 0;
        { /* RKO (04/12/26 09:54) — T9.13a (B): los modos LOTE validan al empezar el frame (la RAM ya es la del frame): dentro de la medida */
            int64_t t0 = reloj_ns();
            gxtex_cache_validar(c);
            v.ns += reloj_ns() - t0;
        }
        gxestado_frame(&es, fifo, n, &rp->mem, visitante, &v);
        ns += v.ns;
        if (cf != NULL) {
            if (fria) {
                cf->conv_fria += c->st.conversiones, cf->bytes_gx += (double)c->st.bytes_gx, cf->bytes_vita += (double)c->st.bytes_vita;
                if (c->st.conversiones > cf->max_conv) cf->max_conv = c->st.conversiones;
                if (c->st.kb_vivos > cf->pico_fria_kb) cf->pico_fria_kb = c->st.kb_vivos;
                cf->usos += v.usos;
            } else {
                cf->aciertos_cal += c->st.aciertos, cf->pedidas_cal += c->st.pedidas, cf->hash_cal += (double)es.st.bytes_hash;
            }
        }
    }
    gxestado_cerrar(&es);
    return d->n_frames ? (double)ns / 1000.0 / d->n_frames : 0.0;
}

int main(int argc, char** argv) {
    static Dff d;
    const char* lista[256];
    int nl = 0, i, rondas = 3;
    uint32_t tope = 0, alin = 0;
    int ver = GXTEX_VER_DEF; /* RKO (04/12/26 09:36) — T9.13a (B). RKO (04/12/26 11:19): por defecto, el de la plataforma (gxtex.h, GXTEX_VER_DEF) */
    char linea[1024];
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--rondas") == 0 && i + 1 < argc) rondas = atoi(argv[++i]);
        else if (strcmp(argv[i], "--tope") == 0 && i + 1 < argc) tope = (uint32_t)atoi(argv[++i]);
        else if (strcmp(argv[i], "--alin") == 0 && i + 1 < argc) alin = (uint32_t)atoi(argv[++i]);
        else if (strcmp(argv[i], "--ver") == 0 && i + 1 < argc) ver = atoi(argv[++i]); /* RKO (04/12/26 09:36) — T9.13a (B): GxTexCacheCfg.ver_modo */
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
    printf("# gxtex_medir: µs por frame del trabajo de gxtex (mediana de %d rondas); fría = caché vaciada cada frame, caliente = caché viva\n", rondas);
    printf("dff\tframes\tus_fria\tus_cal\ttex_frame\tconv_fria_max\tKB_gx_frame\tKB_vita_frame\taciertos_cal%%\tKB_pico_cal\tusos_frame\tKB_hash_cal\tI8\tIA8\t565\t1555\tRGBA8\tBC1\tP4\tP8\tCMPR_a_RGBA8\n");
    {
        int abiertas = 0;
        for (i = 0; i < nl; i++) {
            DffRepro rp;
            uint32_t ne, k;
            double *uf, *uc;
            Cifras cf;
            GxTexCache c;
            GxTexCacheCfg cfg;
            int r;
            if (dff_abrir(&d, lista[i]) != DFF_OK) {
                fprintf(stderr, "no abre %s\n", lista[i]);
                continue;
            }
            abiertas++;
            dff_repro_iniciar(&rp, &d, 1);
            rp.texturas_antes = 1;
            dff_estado_regfile(&d, &g_ref);
            ne = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
            free(g_est);
            g_est = (uint8_t*)malloc(ne + 1u);
            g_n_est = dff_estado_fifo(&d, DFF_ESTADO_TLUT, g_est, ne);
            memset(&cfg, 0, sizeof cfg);
            cfg.tope_kb = tope, cfg.opc.alin_texeles = (uint8_t)alin;
            cfg.ver_modo = (uint8_t)ver; /* RKO (04/12/26 09:36) — T9.13a (B) */
            memset(&cf, 0, sizeof cf);
            uf = (double*)calloc((size_t)rondas, sizeof *uf), uc = (double*)calloc((size_t)rondas, sizeof *uc);
            for (r = 0; r < rondas; r++) {
                gxtex_cache_iniciar(&c, &cfg);
                uf[r] = pase(&d, &rp, &c, 1, r == 0 ? &cf : NULL);
                gxtex_cache_cerrar(&c);
                gxtex_cache_iniciar(&c, &cfg);
                (void)pase(&d, &rp, &c, 0, NULL); /* calentar: por_fmt = las texturas distintas del .dff por formato destino */
                if (r == 0)
                    for (k = 0; k < 9; k++) cf.por_fmt[k] = c.st.por_fmt[k];
                if (r == 0) cf.cmpr_rgba8 = c.st.cmpr_rgba8; /* T9.9b (A): CMPR distintas que caen a RGBA8 (índice 3 en 3 colores) */
                uc[r] = pase(&d, &rp, &c, 0, r == 0 ? &cf : NULL);
                if (r == 0) cf.kb_pico = c.st.kb_pico;
                gxtex_cache_cerrar(&c);
            }
            qsort(uf, (size_t)rondas, sizeof *uf, cmp_d);
            qsort(uc, (size_t)rondas, sizeof *uc, cmp_d);
            {
                const char* nom = strrchr(lista[i], '/');
                double nf = d.n_frames ? (double)d.n_frames : 1.0;
                printf("%s\t%u\t%.1f\t%.1f\t%.1f\t%u\t%.1f\t%.1f\t%.2f\t%u\t%.1f\t%.1f", nom ? nom + 1 : lista[i], d.n_frames, uf[rondas / 2], uc[rondas / 2],
                       cf.conv_fria / nf, cf.max_conv, cf.bytes_gx / 1024.0 / nf, cf.bytes_vita / 1024.0 / nf,
                       cf.pedidas_cal ? 100.0 * cf.aciertos_cal / cf.pedidas_cal : 0.0, cf.kb_pico, cf.usos / nf, cf.hash_cal / 1024.0 / nf);
                /* texturas distintas del .dff por formato destino (el pase de calentamiento de la ronda 1) */
                for (k = 1; k < 9; k++) printf("\t%u", cf.por_fmt[k]);
                printf("\t%u\n", cf.cmpr_rgba8);
            }
            free(uf), free(uc);
            dff_repro_cerrar(&rp);
            dff_cerrar(&d);
        }
        if (abiertas == 0) return 77;
    }
    return 0;
}
