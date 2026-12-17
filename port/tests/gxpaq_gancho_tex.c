/* RKO (04/12/26 14:18) — T9.13b-1 (A): gxpaq_gancho_tex, la prueba del gancho de texturas de gxpaq (GxPaqConfig.cb_dibujo, propuesta de B):
 * gxtex DENTRO de la pasada de gxpaq (una decodificación de la FIFO) da lo MISMO que gxtex sobre su propia pasada de gxestado_frame (la
 * referencia: el pase G y gxcola_oraculo hasta T9.13b-1). Dos tuberías en serie, con sus cachés vivas entre rondas (R rondas: fría y calientes):
 *   ref:    gxpaq_frame(p1, es1) y después gxestado_frame(es_tex, visitante vis_ref) con gxtex_mapa de los mapas que usa cada dibujo;
 *   gancho: gxpaq_frame(p2, es2) con cfg.cb_dibujo = gancho (lo mismo que vis_ref sin el GxCmd), sobre el GxEstado de gxpaq.
 * Por frame compara (1) la forma canónica de gxpaq (FNV-1a 64) y los lotes, (2) el estado de gxestado (es1 contra es2: el gancho vacía las
 * texturas pendientes antes que gxestado_orden_fin, que ya no encuentra nada: tiene que quedar igual; salvo st.bytes_hash, que gxtex suma en
 * el GxEstado que le dan: el de es2 se compara con el de la pasada de la referencia) y (3) lo que devuelve gxtex_mapa en el
 * ORDEN de las llamadas (formato, tamaños, niveles, BYTES convertidos y paleta) y cuántas. No es ctest (las .dff no se versionan; 77 sin ellas).
 *   gxpaq_gancho_tex [--rondas R] FICHERO.dff…      salida: una línea por .dff, «IGUAL» o «DISTINTO (frames)»; rc 1 si alguna es distinta. */
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxdec.h"
#include "gxestado.h"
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

typedef struct Tex {
    GxTexCache c;
    unsigned sucias;
    uint64_t h;
    uint32_t n, llamadas;
} Tex;

static void tex_dibujo(Tex* t, GxEstado* es, const GxRegFile* r) { /* como vis_tex de port/src/vita/banco_gx.c */
    unsigned pend = gxestado_tex_pendientes(es), usar, m;
    int re;
    t->llamadas++;
    for (m = 0; m < 8; m++)
        if (pend & (1u << m)) (void)gxestado_tex_tlut(es, r, m, &re);
    t->sucias |= pend;
    usar = t->sucias & gxtex_mapas_usados(r);
    if (usar == 0) return;
    t->sucias &= ~usar;
    for (m = 0; m < 8; m++)
        if (usar & (1u << m)) {
            const GxTexVita* x = gxtex_mapa(&t->c, es, r, m);
            t->h = fnv(t->h, &m, sizeof m);
            if (x == NULL) {
                t->h = fnv(t->h, "-", 1);
                continue;
            }
            t->n++;
            t->h = fnv(t->h, &x->fmt, sizeof x->fmt), t->h = fnv(t->h, &x->gxm, sizeof x->gxm);
            t->h = fnv(t->h, &x->ancho, sizeof x->ancho), t->h = fnv(t->h, &x->alto, sizeof x->alto);
            t->h = fnv(t->h, &x->niveles, sizeof x->niveles), t->h = fnv(t->h, &x->bytes, sizeof x->bytes);
            t->h = fnv(t->h, &x->n_paleta, sizeof x->n_paleta), t->h = fnv(t->h, &x->fuera_tlut, sizeof x->fuera_tlut);
            if (x->datos) t->h = fnv(t->h, x->datos, x->bytes);
            if (x->paleta) t->h = fnv(t->h, x->paleta, x->bytes_paleta);
        }
}
static int vis_ref(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* cm, const GxEstOrden* o) {
    (void)o;
    if (cm->tipo == GXDEC_DIBUJO) tex_dibujo((Tex*)ud, es, r);
    return 0;
}
static void gancho(void* ud, GxEstado* es, const GxRegFile* r) { tex_dibujo((Tex*)ud, es, r); }

static int cb_can(void* ud, const GxPaqCanPrim* p) {
    *(uint64_t*)ud = fnv(*(uint64_t*)ud, p, sizeof *p);
    return 0;
}
static uint64_t hash_estado(const GxEstado* a) { /* lo de gxcola_oraculo (B) */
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

static int una(const char* ruta, unsigned rondas) {
    static Dff d;
    static GxPaq p1, p2;
    static GxEstado es1, es2, es_tex;
    static Tex t1, t2;
    DffRepro rp;
    GxRegFile ref;
    GxPaqConfig c1, c2;
    GxTexCacheCfg tc;
    uint8_t* est;
    uint32_t n_est, f, v, mal = 0, primero = UINT32_MAX, n_tex = 0, ll1 = 0, ll2 = 0;
    if (dff_abrir(&d, ruta) != DFF_OK || dff_repro_iniciar(&rp, &d, 1) != DFF_OK) {
        fprintf(stderr, "gxpaq_gancho_tex: no abre %s\n", ruta);
        return 2;
    }
    rp.texturas_antes = 1;
    dff_estado_regfile(&d, &ref);
    n_est = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_est ? n_est : 1u);
    dff_estado_fifo(&d, DFF_ESTADO_TLUT, est, n_est);
    memset(&c1, 0, sizeof c1);
    c1.max_paleta = GXPAQ_PALETA_DEF, c1.cache_kb = GXPAQ_CACHE_KB_DEF, c1.cache_dl = 1;
    c2 = c1, c2.cb_dibujo = gancho, c2.ud = &t2;
    gxpaq_iniciar(&p1, &c1), gxpaq_iniciar(&p2, &c2);
    memset(&tc, 0, sizeof tc);
    memset(&t1, 0, sizeof t1), memset(&t2, 0, sizeof t2);
    gxtex_cache_iniciar(&t1.c, &tc), gxtex_cache_iniciar(&t2.c, &tc);
    for (v = 0; v < rondas; v++) {
        gxestado_iniciar(&es1), gxestado_restaurar_registro(&es1, &ref);
        gxestado_iniciar(&es2), gxestado_restaurar_registro(&es2, &ref);
        gxestado_iniciar(&es_tex), gxestado_restaurar_registro(&es_tex, &ref);
        t1.sucias = t2.sucias = 0;
        dff_repro_frame(&rp, 0);
        /* el frame de estado (sin texturas: como gxcola_oraculo, que no pasa gxtex por él) */
        c2.cb_dibujo = NULL, p2.cfg.cb_dibujo = NULL;
        gxpaq_frame(&p1, &es1, est, n_est, &rp.mem), gxpaq_frame(&p2, &es2, est, n_est, &rp.mem);
        (void)gxestado_frame(&es_tex, est, n_est, &rp.mem, NULL, NULL);
        p2.cfg.cb_dibujo = gancho;
        for (f = 0; f < d.n_frames; f++) {
            const uint8_t* fifo;
            uint32_t n;
            uint64_t h1 = FNV0, h2 = FNV0;
            int rc1, rc2;
            if (dff_repro_frame_entero(&rp, f, &fifo, &n) != DFF_OK) return 2;
            rc1 = gxpaq_frame(&p1, &es1, fifo, n, &rp.mem);
            t1.h = FNV0, t1.n = 0, t1.llamadas = 0;
            gxtex_cache_frame(&t1.c), gxtex_cache_validar(&t1.c);
            rc1 |= gxestado_frame(&es_tex, fifo, n, &rp.mem, vis_ref, &t1);
            t2.h = FNV0, t2.n = 0, t2.llamadas = 0;
            gxtex_cache_frame(&t2.c), gxtex_cache_validar(&t2.c);
            rc2 = gxpaq_frame(&p2, &es2, fifo, n, &rp.mem);
            gxpaq_canonico(&p1, cb_can, &h1), gxpaq_canonico(&p2, cb_can, &h2);
            /* gxtex cuenta los bytes que hashea en el GxEstado que le dan (st.bytes_hash): con el gancho, el de gxpaq; en la referencia, el de
             * su pasada (es_tex). Ese contador tiene que ser el de es_tex y, para comparar lo demás, se le pone el de es1 */
            if (es2.st.bytes_hash != es_tex.st.bytes_hash) rc2 |= 0x100;
            es2.st.bytes_hash = es1.st.bytes_hash;
            n_tex += t1.n, ll1 += t1.llamadas, ll2 += t2.llamadas;
            if (rc1 != rc2 || h1 != h2 || p1.n_lotes != p2.n_lotes || hash_estado(&es1) != hash_estado(&es2) || t1.h != t2.h || t1.n != t2.n) {
                if (mal == 0) {
                    primero = v * d.n_frames + f;
                    fprintf(stderr, "  %s frame %u.%u: rc %d/%d can %d lotes %u/%u estado %d tex %d (n %u/%u)\n", ruta, v, f, rc1, rc2, h1 != h2,
                            p1.n_lotes, p2.n_lotes, hash_estado(&es1) != hash_estado(&es2), t1.h != t2.h, t1.n, t2.n);
#ifdef GANCHO_DIAG
                    fprintf(stderr, "  r %d frame %d/%d fin %d rc %d st %d vista %x/%x sucia %x/%x tlut %d persp %d dec %d\n",
                            memcmp(&es1.dec.r, &es2.dec.r, sizeof es1.dec.r) != 0, es1.frame, es2.frame, es1.fin_frame != es2.fin_frame,
                            es1.rc != es2.rc, memcmp(&es1.st, &es2.st, sizeof es1.st) != 0, es1.tex_vista, es2.tex_vista, es1.tex_sucia,
                            es2.tex_sucia, memcmp(es1.tlut, es2.tlut, sizeof es1.tlut) != 0, es1.n_persp != es2.n_persp,
                            es1.dec.n_dibujos != es2.dec.n_dibujos);
#endif
                }
                mal++;
            }
        }
        gxestado_cerrar(&es1), gxestado_cerrar(&es2), gxestado_cerrar(&es_tex);
    }
    printf("gancho_tex\t%s\t%u frames × %u\t%s (%u)\tprimero %d\ttexturas %u\tllamadas ref %u gancho %u\n", ruta, d.n_frames, rondas,
           mal ? "DISTINTO" : "IGUAL", mal, mal ? (int)primero : -1, n_tex, ll1, ll2);
    gxtex_cache_cerrar(&t1.c), gxtex_cache_cerrar(&t2.c);
    gxpaq_cerrar(&p1), gxpaq_cerrar(&p2);
    free(est);
    return mal ? 1 : 0;
}

int main(int argc, char** argv) {
    unsigned rondas = 2;
    int i, rc = 0, n = 0;
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--rondas") == 0 && i + 1 < argc) {
            rondas = (unsigned)atoi(argv[++i]);
            continue;
        }
        rc |= una(argv[i], rondas), n++;
    }
    if (n == 0) {
        fprintf(stderr, "uso: gxpaq_gancho_tex [--rondas R] FICHERO.dff…\n");
        return 77;
    }
    return rc;
}
