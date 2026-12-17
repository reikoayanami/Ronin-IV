/* RKO (04/12/26 13:51) — T9.13b-1 (B): gxcola_oraculo, el ORÁCULO de la cola: la salida del lado de GX en modo cola (port/src/gfx/gxcola.h: gxpaq + gxtex en
 * su hilo, un frame de cola) es la MISMA que en modo serie, frame a frame. No es ctest (las .dff no se versionan; sale 77 sin ninguna).
 *
 *   gxcola_oraculo [--rondas R] [--nucleo K] [--tex-ver N] [--estres] [--una] [--comprobar] [--mutante pisar|carrera|gancho|escribir] FICHERO.dff…
 * RKO (04/12/26 14:40): --comprobar = el modo comprobar de «c1» (gxlee.h: foto de lo que lee el frame en meter, comparación tras juntar; un cambio = fallo);
 * mutante «escribir» = el productor cambia un byte de la 1.ª DL del frame DESPUÉS de meter (dentro de la ventana) y lo repone tras juntar:
 * comprobar tiene que verlo en todos (la salida puede salir igual o no: es una carrera de verdad).
 * RKO (04/12/26 14:22): --una = la pasada en cola con gxtex DENTRO de gxpaq (GxPaqConfig.cb_dibujo, sin gxestado_frame) frente a la serie de DOS
 * pasadas (la de siempre): texturas convertidas, forma canónica y estado de gxpaq iguales (el estado de es_tex no cuenta: no hay).
 *
 * El trabajo de cada frame es el del pase G (port/src/vita/banco_gx.c, modo «cola»): gxpaq_frame con su GxEstado y su caché de DL, y gxtex (la
 * validación en lote al empezar y gxtex_mapa de los mapas que usa cada dibujo, sobre gxestado_frame con su propio GxEstado). Por frame se apunta,
 * DENTRO del trabajo: (1) la forma canónica de gxpaq (gxpaq_canonico, FNV-1a 64) y los lotes, (2) el estado que deja en gxestado (registro, TLUT,
 * cuentas, perspectivas, rc: lo de gxpaq_medir --comprobar) y (3) lo que devuelve gxtex_mapa (formato, tamaños, niveles y los BYTES convertidos y
 * la paleta). Las dos pasadas (serie = gxcola con cfg.serie; cola = el hilo «scon4-gxcola») arrancan igual (estado inicial como gxpaq_medir: el
 * registro grabado + la FIFO de dff_estado_fifo(DFF_ESTADO_TLUT)) y R rondas cada una (cachés vivas entre rondas: fría y calientes).
 * El productor (este hilo) hace de juego, con la barrera de M1: dff_repro_frame_entero(f) (escribe la RAM del frame f) → gxcola_meter(f) →
 * [mientras: --estres = el trabajo duerme 0-2 ms al azar en uno de cada tres frames; el productor copia memoria propia (tráfico)] → gxcola_juntar.
 * Mutantes (la prueba de que el oráculo VE una escritura en la ventana de M1): «pisar» = antes de meter(f), el productor cambia un byte de la RAM que
 * lee el frame (el 9.º de la primera DL del frame) y lo repone tras juntar: tiene que salir DISTINTO; «carrera» = el productor aplica las
 * actualizaciones de la RAM del frame f+1 ANTES de juntar el f (lo que pasaría sin barrera): cuenta los frames distintos (con las .dff de
 * combate, ≈ 0: el estudio de M1 dice que el juego casi nunca reescribe lo que lee el frame anterior; sin garantía de carrera real).
 * Compilar con -fsanitize=thread (a mano, como build/t99a/a/medir_sinhash.sh) para ver carreras en gxcola. */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "dff.h"
#include "gxcola.h"
#include "gxdec.h"
#include "gxestado.h"
#include "gxlee.h"
#include "gxpaq.h"
#include "gxtex.h"

#ifdef GXDEC_SIN_HASH
GxDecExpansor gxdec_expansor;
#endif

#define FNV0 0xcbf29ce484222325ull
static uint64_t fnv(uint64_t h, const void* p, size_t n) {
    const uint8_t* b = (const uint8_t*)p;
    size_t i;
    for (i = 0; i < n; i++) h = (h ^ b[i]) * 0x100000001b3ull;
    return h;
}
static uint64_t reloj_us(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000u + (uint64_t)ts.tv_nsec / 1000u;
}

static int g_una; /* RKO (04/12/26 14:22) — T9.13b-1 (B): --una (la pasada cola, con el gancho; la serie, con dos pasadas) */
/* ---- el trabajo (como el modo «cola» del pase G) ---- */
typedef struct Job {
    GxPaq paq;
    GxEstado es_paq, es_tex;
    GxTexCache texc;
    unsigned tex_sucias;
    const GxMemView* mem;
    uint64_t h_tex;
    uint32_t n_tex;
    int estres;
    int una; /* RKO (04/12/26 14:22) — T9.13b-1 (B): --una, gxtex en GxPaqConfig.cb_dibujo (una pasada) */
    uint32_t x;            /* generador del estrés (solo el trabajador) */
    uint64_t *hcan, *hest, *htex; /* por frame (de la ronda en curso) */
    uint32_t* lotes;
} Job;

static int cb_can(void* ud, const GxPaqCanPrim* p) {
    *(uint64_t*)ud = fnv(*(uint64_t*)ud, p, sizeof *p);
    return 0;
}
static uint64_t hash_estado(const GxEstado* a) {
    uint64_t h = FNV0;
    h = fnv(h, &a->dec.r, sizeof a->dec.r);
    h = fnv(h, &a->frame, sizeof a->frame), h = fnv(h, &a->fin_frame, sizeof a->fin_frame), h = fnv(h, &a->rc, sizeof a->rc);
    h = fnv(h, &a->st, sizeof a->st);
    h = fnv(h, &a->tex_vista, sizeof a->tex_vista), h = fnv(h, &a->tex_sucia, sizeof a->tex_sucia);
    h = fnv(h, a->tlut, sizeof a->tlut);
    h = fnv(h, &a->n_persp, sizeof a->n_persp), h = fnv(h, &a->persp_fuera, sizeof a->persp_fuera), h = fnv(h, a->persp, sizeof a->persp);
    h = fnv(h, &a->dec.n_dibujos, sizeof a->dec.n_dibujos), h = fnv(h, &a->dec.n_vertices, sizeof a->dec.n_vertices);
    h = fnv(h, &a->dec.n_ordenes, sizeof a->dec.n_ordenes);
    return h;
}
/* RKO (04/12/26 14:23) — T9.13b-1 (B): con --una el gancho de gxtex escribe en el estado de gxpaq lo que en dos pasadas escribía en es_tex
 * (tex_sucia, el formato de las ranuras de TLUT, st.tlut_sin_ranura, st.bytes_hash): el resto, de «p» sin eso; eso, de «t» (el estado que usó gxtex) */
static uint64_t hash_partido(const GxEstado* p, const GxEstado* t) {
    static GxEstado a;
    uint64_t h;
    a = *p;
    a.tex_sucia = 0, memset(a.tlut, 0, sizeof a.tlut), a.st.tlut_sin_ranura = 0, a.st.bytes_hash = 0;
    h = hash_estado(&a);
    h = fnv(h, &t->tex_sucia, sizeof t->tex_sucia), h = fnv(h, t->tlut, sizeof t->tlut);
    h = fnv(h, &t->st.bytes_hash, sizeof t->st.bytes_hash);
    return fnv(h, &t->st.tlut_sin_ranura, sizeof t->st.tlut_sin_ranura);
}
static int vis_tex(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* cm, const GxEstOrden* o) {
    Job* j = (Job*)ud;
    unsigned pend, usar, m;
    int re;
    (void)o;
    if (cm->tipo != GXDEC_DIBUJO) return 0;
    pend = gxestado_tex_pendientes(es);
    for (m = 0; m < 8; m++)
        if (pend & (1u << m)) (void)gxestado_tex_tlut(es, r, m, &re);
    j->tex_sucias |= pend;
    usar = j->tex_sucias & gxtex_mapas_usados(r);
    if (usar == 0) return 0;
    j->tex_sucias &= ~usar;
    for (m = 0; m < 8; m++)
        if (usar & (1u << m)) {
            const GxTexVita* t = gxtex_mapa(&j->texc, es, r, m);
            j->h_tex = fnv(j->h_tex, &m, sizeof m);
            if (t == NULL) {
                j->h_tex = fnv(j->h_tex, "-", 1);
                continue;
            }
            j->n_tex++;
            j->h_tex = fnv(j->h_tex, &t->fmt, sizeof t->fmt), j->h_tex = fnv(j->h_tex, &t->gxm, sizeof t->gxm);
            j->h_tex = fnv(j->h_tex, &t->ancho, sizeof t->ancho), j->h_tex = fnv(j->h_tex, &t->alto, sizeof t->alto);
            j->h_tex = fnv(j->h_tex, &t->niveles, sizeof t->niveles), j->h_tex = fnv(j->h_tex, &t->bytes, sizeof t->bytes);
            j->h_tex = fnv(j->h_tex, &t->n_paleta, sizeof t->n_paleta), j->h_tex = fnv(j->h_tex, &t->fuera_tlut, sizeof t->fuera_tlut);
            if (t->datos) j->h_tex = fnv(j->h_tex, t->datos, t->bytes);
            if (t->paleta) j->h_tex = fnv(j->h_tex, t->paleta, t->bytes_paleta);
        }
    return 0;
}
static int g_mut_gancho; /* RKO (04/12/26 14:26): --mutante gancho: el gancho se salta una de cada dos llamadas (tiene que salir DISTINTO) */
static void cb_tex(void* ud, GxEstado* es, const GxRegFile* r) { /* RKO (04/12/26 14:22) — T9.13b-1 (B): vis_tex como gancho de gxpaq */
    static unsigned n;
    GxCmd cm;
    if (g_mut_gancho && (n++ & 1u)) return;
    memset(&cm, 0, sizeof cm);
    cm.tipo = GXDEC_DIBUJO;
    (void)vis_tex(ud, es, r, &cm, NULL);
}
static int trabajo(void* ud, const GxColaFrame* f) {
    Job* j = (Job*)ud;
    uint64_t h = FNV0;
    int rc;
    if (j->estres) {
        j->x ^= j->x << 13, j->x ^= j->x >> 17, j->x ^= j->x << 5;
        if (j->x % 3u == 0) {
            struct timespec ts;
            ts.tv_sec = 0, ts.tv_nsec = (long)(j->x % 2001u) * 1000L;
            nanosleep(&ts, NULL);
        }
    }
    j->h_tex = FNV0, j->n_tex = 0;
    gxtex_cache_frame(&j->texc);
    gxtex_cache_validar(&j->texc); /* RKO (04/12/26 14:22): antes de gxpaq (con --una gxtex va dentro; la RAM es la misma) */
    rc = gxpaq_frame(&j->paq, &j->es_paq, f->fifo, f->len, j->mem);
    if (!j->una) rc |= gxestado_frame(&j->es_tex, f->fifo, f->len, j->mem, vis_tex, j);
    if (f->n != UINT32_MAX) {
        gxpaq_canonico(&j->paq, cb_can, &h);
        j->hcan[f->n] = h;
        j->lotes[f->n] = j->paq.n_lotes;
        if (!g_una) j->hest[f->n] = hash_estado(&j->es_paq) ^ (hash_estado(&j->es_tex) * 31u);
        else j->hest[f->n] = hash_partido(&j->es_paq, j->una ? &j->es_paq : &j->es_tex); /* --una: lo de texturas, del estado que usó gxtex */
        j->htex[f->n] = j->h_tex ^ ((uint64_t)j->n_tex << 48);
    }
    return rc;
}

static int vis_dl(void* ud, const GxRegFile* r, const GxCmd* c) { /* el mutante «pisar»: la primera DL del frame */
    (void)r;
    if (c->tipo != GXDEC_CALL_DL || c->dl_tam < 32) return 0;
    *(uint32_t*)ud = c->dl_dir;
    return 1;
}

static GxRegFile g_ref;
static uint8_t* g_est;
static uint32_t g_n_est;

static volatile uint64_t sumidero;
static void trafico(uint8_t* a, uint8_t* b, size_t n) { /* el «juego» mientras tanto: memoria propia */
    memcpy(b, a, n);
    memcpy(a, b, n);
    sumidero += a[n / 2];
}

typedef struct Pasada {
    uint64_t *hcan, *hest, *htex;
    uint32_t* lotes;
    uint32_t pisados, us_max;
    /* RKO (04/12/26 14:40) — T9.13b-1 (B): --comprobar (GxComprobar de gxlee.h: foto en meter, comparación tras juntar) */
    uint32_t cmp_frames, cmp_malos, cmp_escritos;
    uint64_t cmp_bytes, cmp_foto;
    unsigned cmp_tipos;
} Pasada;
static int g_comprobar;

/* una pasada entera (R rondas) en modo serie o cola */
static int pasada(const Dff* d, DffRepro* rp, int serie, int nucleo, unsigned rondas, int tex_ver, int estres, int mutante, Pasada* out) {
    static Job j;
    GxCola c;
    GxColaCfg cfg;
    GxPaqConfig pc;
    GxTexCacheCfg tc;
    uint32_t nfr = d->n_frames, r, f, sig_n = 0;
    const uint8_t* sig_fifo = NULL;
    size_t nt = 1u << 20;
    uint8_t *ta = malloc(nt), *tb = malloc(nt);
    if (!ta || !tb) return 1;
    memset(ta, 1, nt);
    memset(&j, 0, sizeof j);
    memset(&pc, 0, sizeof pc);
    pc.max_paleta = GXPAQ_PALETA_DEF, pc.cache_kb = GXPAQ_CACHE_KB_DEF, pc.cache_dl = 1;
    j.una = g_una && !serie;
    if (j.una) pc.cb_dibujo = cb_tex, pc.ud = &j;
    gxpaq_iniciar(&j.paq, &pc);
    memset(&tc, 0, sizeof tc);
    tc.ver_modo = (uint8_t)tex_ver;
    gxtex_cache_iniciar(&j.texc, &tc);
    j.mem = &rp->mem;
    j.estres = estres && !serie;
    j.x = 0x9E3779B9u;
    memset(&cfg, 0, sizeof cfg);
    cfg.trabajo = trabajo, cfg.ud = &j, cfg.nucleo = nucleo, cfg.serie = serie, cfg.reloj = reloj_us;
    if (gxcola_iniciar(&c, &cfg) != 0) {
        fprintf(stderr, "gxcola_oraculo: gxcola_iniciar falla\n");
        return 1;
    }
    GxComprobar cmp;
    gxcomprobar_iniciar(&cmp, &rp->mem, &g_ref);
    for (r = 0; r < rondas; r++) {
        GxColaFrame fr;
        j.hcan = out->hcan + (size_t)r * nfr, j.hest = out->hest + (size_t)r * nfr, j.htex = out->htex + (size_t)r * nfr;
        j.lotes = out->lotes + (size_t)r * nfr;
        gxestado_iniciar(&j.es_paq), gxestado_restaurar_registro(&j.es_paq, &g_ref);
        gxestado_iniciar(&j.es_tex), gxestado_restaurar_registro(&j.es_tex, &g_ref);
        j.tex_sucias = 0;
        dff_repro_frame(rp, 0); /* la RAM desde el principio */
        fr.n = UINT32_MAX, fr.fifo = g_est, fr.len = g_n_est, fr.extra = NULL;
        if (g_comprobar) cmp.r = g_ref, (void)gxcomprobar_foto(&cmp, g_est, g_n_est); /* el registro sigue */
        gxcola_meter(&c, &fr);
        gxcola_juntar(&c);
        for (f = 0; f < nfr; f++) {
            const uint8_t* fifo;
            uint32_t n;
            uint8_t* pis = NULL;
            uint8_t viejo = 0;
            if (mutante == 2 && !serie && f > 0) { /* carrera: las de f ya se aplicaron antes de juntar f-1 */
                fifo = sig_fifo, n = sig_n;
            } else if (dff_repro_frame_entero(rp, f, &fifo, &n) != DFF_OK) {
                return 1;
            }
            fr.n = f, fr.fifo = fifo, fr.len = n, fr.extra = NULL;
            if ((mutante == 1 || mutante == 4) && !serie) { /* pisar: un byte de la primera DL del frame (si la hay), de meter a juntar */
                GxDec t;
                uint32_t dir = 0;
                gxdec_iniciar(&t, &rp->mem);
                t.r = j.es_paq.dec.r; /* el registro de antes del frame (el trabajador está parado: juntado) */
                (void)gxdec_run(&t, fifo, n, vis_dl, &dir);
                if (dir) pis = (uint8_t*)gxdec_host(&rp->mem, dir, 32);
                if (pis && mutante == 1) viejo = pis[8], pis[8] ^= 0x5A, out->pisados++;
                else if (pis) viejo = pis[8];
            }
            if (g_comprobar && gxcomprobar_foto(&cmp, fifo, n) != 0) return fprintf(stderr, "gxcola_oraculo: comprobar sin memoria\n"), 1;
            if (g_comprobar) out->cmp_foto += cmp.n_bytes;
            gxcola_meter(&c, &fr);
            if (mutante == 4 && !serie && pis) pis[8] ^= 0x5A, out->cmp_escritos++; /* escribir: DENTRO de la ventana (carrera de verdad) */
            if (mutante == 2 && !serie && f + 1 < nfr) /* carrera: aplicar las de f+1 ANTES de juntar f */
                if (dff_repro_frame_entero(rp, f + 1, &sig_fifo, &sig_n) != DFF_OK) return 1;
            if (!serie) trafico(ta, tb, nt);
            gxcola_juntar(&c);
            if (g_comprobar) {
                GxComprobarRes cr;
                out->cmp_frames++;
                if (gxcomprobar_ver(&cmp, &cr)) out->cmp_malos++, out->cmp_bytes += cr.bytes, out->cmp_tipos |= cr.tipos;
            }
            if (c.st.us_trabajo > out->us_max) out->us_max = c.st.us_trabajo;
            if (pis) pis[8] = viejo;
        }
    }
    gxcola_cerrar(&c);
    gxcomprobar_cerrar(&cmp);
    gxestado_cerrar(&j.es_paq), gxestado_cerrar(&j.es_tex);
    gxtex_cache_cerrar(&j.texc);
    gxpaq_cerrar(&j.paq);
    free(ta), free(tb);
    return 0;
}

int main(int argc, char** argv) {
    static Dff d;
    char** rutas = NULL;
    unsigned n_rutas = 0, cap = 0, i, rondas = 2, abiertos = 0;
    int a, nucleo = -1, tex_ver = GXTEX_VER_DEF, estres = 0, mutante = 0, malos_tot = 0;

    for (a = 1; a < argc; a++) {
        const char* s = argv[a];
        if (strcmp(s, "--rondas") == 0 && a + 1 < argc) rondas = (unsigned)atoi(argv[++a]);
        else if (strcmp(s, "--nucleo") == 0 && a + 1 < argc) nucleo = atoi(argv[++a]);
        else if (strcmp(s, "--tex-ver") == 0 && a + 1 < argc) tex_ver = atoi(argv[++a]);
        else if (strcmp(s, "--estres") == 0) estres = 1;
        else if (strcmp(s, "--una") == 0) g_una = 1;
        else if (strcmp(s, "--comprobar") == 0) g_comprobar = 1;
        else if (strcmp(s, "--mutante") == 0 && a + 1 < argc) {
            ++a;
            mutante = strcmp(argv[a], "pisar") == 0 ? 1 : strcmp(argv[a], "carrera") == 0 ? 2 : strcmp(argv[a], "gancho") == 0 ? 3 : strcmp(argv[a], "escribir") == 0 ? 4 : -1;
            if (mutante == 3) g_mut_gancho = 1, g_una = 1, mutante = 0;
            if (mutante < 0) return fprintf(stderr, "gxcola_oraculo: mutante «%s»: pisar | carrera\n", argv[a]), 2;
        } else if (strcmp(s, "--lista") == 0 && a + 1 < argc) {
            FILE* f = fopen(argv[++a], "r");
            char l[1024];
            if (f == NULL) return 77;
            while (fgets(l, sizeof l, f)) {
                l[strcspn(l, "\r\n")] = 0;
                if (!l[0] || l[0] == '#') continue;
                if (n_rutas == cap) cap = cap ? cap * 2 : 16, rutas = (char**)realloc(rutas, cap * sizeof *rutas);
                rutas[n_rutas++] = strdup(l);
            }
            fclose(f);
        } else {
            if (n_rutas == cap) cap = cap ? cap * 2 : 16, rutas = (char**)realloc(rutas, cap * sizeof *rutas);
            rutas[n_rutas++] = strdup(s);
        }
    }
    if (rondas < 1) rondas = 1;
    for (i = 0; i < n_rutas; i++) {
        DffRepro rp;
        Pasada ps, pc;
        uint32_t nfr, k, malos[3] = {0, 0, 0}, primero = UINT32_MAX;
        size_t tot;
        if (dff_abrir(&d, rutas[i]) != DFF_OK) {
            fprintf(stderr, "gxcola_oraculo: %s: %s\n", rutas[i], d.error);
            continue;
        }
        abiertos++;
        if (dff_repro_iniciar(&rp, &d, 1) != DFF_OK) return 1;
        rp.texturas_antes = 1; /* como el pase G */
        dff_estado_regfile(&d, &g_ref);
        g_n_est = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
        g_est = (uint8_t*)malloc(g_n_est ? g_n_est : 1);
        dff_estado_fifo(&d, DFF_ESTADO_TLUT, g_est, g_n_est);
        nfr = d.n_frames;
        tot = (size_t)nfr * rondas;
        memset(&ps, 0, sizeof ps), memset(&pc, 0, sizeof pc);
        ps.hcan = calloc(tot, 8), ps.hest = calloc(tot, 8), ps.htex = calloc(tot, 8), ps.lotes = calloc(tot, 4);
        pc.hcan = calloc(tot, 8), pc.hest = calloc(tot, 8), pc.htex = calloc(tot, 8), pc.lotes = calloc(tot, 4);
        if (pasada(&d, &rp, 1, -1, rondas, tex_ver, 0, 0, &ps) != 0 || pasada(&d, &rp, 0, nucleo, rondas, tex_ver, estres, mutante, &pc) != 0) return 1;
        for (k = 0; k < tot; k++) {
            int m = 0;
            if (ps.hcan[k] != pc.hcan[k] || ps.lotes[k] != pc.lotes[k]) malos[0]++, m = 1;
            if (ps.hest[k] != pc.hest[k]) malos[1]++, m = 1;
            if (ps.htex[k] != pc.htex[k]) malos[2]++, m = 1;
            if (m && primero == UINT32_MAX) primero = k;
        }
        printf("%s: %u frames x %u rondas; cola (núcleo %d%s%s%s) frente a serie: forma canónica/lotes %u distintos, estado %u, texturas %u%s",
               rutas[i], nfr, rondas, nucleo, g_una ? ", UNA pasada" : "", estres ? ", estrés" : "", mutante == 1 ? ", MUTANTE pisar" : mutante == 2 ? ", MUTANTE carrera" : "",
               malos[0], malos[1], malos[2], malos[0] + malos[1] + malos[2] ? " → DISTINTO" : " → IGUAL");
        if (primero != UINT32_MAX) printf(" (primero: ronda %u frame %u)", primero / nfr + 1, primero % nfr);
        if (mutante == 1) printf("; %u frames pisados", pc.pisados);
        if (g_comprobar) /* RKO (04/12/26 14:40): lo que vio el modo comprobar en la pasada en cola */
            printf("; COMPROBAR: %u de %u frames con cambios en lo leído (%llu bytes, tipos 0x%x; foto media %.0f KB)%s", pc.cmp_malos, pc.cmp_frames,
                   (unsigned long long)pc.cmp_bytes, pc.cmp_tipos, pc.cmp_frames ? pc.cmp_foto / 1024.0 / pc.cmp_frames : 0.0,
                   mutante == 4 ? (pc.cmp_malos == pc.cmp_escritos ? " = los escritos (lo ve)" : " ≠ los escritos (¡NO lo ve!)") : "");
        printf("; trabajo máx %u us\n", pc.us_max);
        malos_tot += (int)(malos[0] + malos[1] + malos[2]);
        if (g_comprobar && mutante != 4 && pc.cmp_malos) malos_tot++; /* comprobar: un cambio en la ventana es un fallo */
        if (mutante == 4 && pc.cmp_malos != pc.cmp_escritos) malos_tot++;
        free(ps.hcan), free(ps.hest), free(ps.htex), free(ps.lotes), free(pc.hcan), free(pc.hest), free(pc.htex), free(pc.lotes);
        free(g_est);
        dff_repro_cerrar(&rp);
        dff_cerrar(&d);
    }
    if (!abiertos) {
        fprintf(stderr, "gxcola_oraculo: ningún .dff (son datos del juego: no se versionan)\n");
        return 77;
    }
    return malos_tot ? 1 : 0;
}
