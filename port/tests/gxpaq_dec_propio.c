/* RKO (04/12/26 14:42) — T9.13b-1 (A): gxpaq_dec_propio, la prueba del recorrido propio de gxpaq (gxpaq.c, recorrer_propio) frente al de siempre
 * (gxdec_run de toda la FIFO con el visitante: GxPaq.dec_viejo = 1). Dos GxPaq con su GxEstado, en paralelo frame a frame (cachés vivas entre
 * rondas), con la MISMA entrada; por frame compara: rc, la forma canónica (FNV-1a 64) y los lotes, TODAS las cuentas (GxPaqStats entero, sin
 * reloj) y el estado de gxestado con lo de gxdec (registro, hash de la FIFO, n_ordenes/dibujos/vértices, err_pos/err_prof, TLUT, texturas,
 * perspectivas, cuentas). Modos (por .dff, todos por defecto):
 *   normal   la FIFO tal cual, caché de DL encendida;          sincache  sin caché (todo CALL_DL por gxdec);
 *   hashdec  cfg.hash_dec = 1;                                   corta     cada frame, la FIFO cortada en un sitio al azar (errores de corte);
 *   pisa     cada frame, una copia de la FIFO con 1-4 bytes cambiados al azar (opcodes malos, BP/CP/XF raros, CALL_DL a otro sitio).
 * No es ctest (las .dff no se versionan; 77 sin ellas). Uso: gxpaq_dec_propio [--rondas R] [--modos m1,m2] FICHERO.dff…  (rc 1 si algo difiere)
 * Con -DGXDEC_SIN_HASH (todo compilado así) el hash de la FIFO no se calcula en ninguno de los dos. */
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
static int cb_can(void* ud, const GxPaqCanPrim* p) {
    *(uint64_t*)ud = fnv(*(uint64_t*)ud, p, sizeof *p);
    return 0;
}
static uint64_t hash_estado(const GxEstado* a) {
    uint64_t h = FNV0;
    h = fnv(h, &a->dec.r, sizeof a->dec.r), h = fnv(h, &a->dec.hash, sizeof a->dec.hash);
    h = fnv(h, &a->dec.n_ordenes, sizeof a->dec.n_ordenes), h = fnv(h, &a->dec.n_dibujos, sizeof a->dec.n_dibujos);
    h = fnv(h, &a->dec.n_vertices, sizeof a->dec.n_vertices);
    h = fnv(h, &a->dec.err_pos, sizeof a->dec.err_pos), h = fnv(h, &a->dec.err_prof, sizeof a->dec.err_prof);
    h = fnv(h, &a->frame, sizeof a->frame), h = fnv(h, &a->fin_frame, sizeof a->fin_frame), h = fnv(h, &a->rc, sizeof a->rc);
    h = fnv(h, &a->st, sizeof a->st);
    h = fnv(h, &a->tex_vista, sizeof a->tex_vista), h = fnv(h, &a->tex_sucia, sizeof a->tex_sucia);
    h = fnv(h, a->tlut, sizeof a->tlut);
    h = fnv(h, &a->n_persp, sizeof a->n_persp), h = fnv(h, &a->persp_fuera, sizeof a->persp_fuera), h = fnv(h, a->persp, sizeof a->persp);
    return h;
}

static uint32_t g_x = 0x9E3779B9u;
static uint32_t azar(void) {
    g_x ^= g_x << 13, g_x ^= g_x >> 17, g_x ^= g_x << 5;
    return g_x;
}

/* modo: 0 normal, 1 sincache, 2 hashdec, 3 corta, 4 pisa */
static int una(const char* ruta, unsigned rondas, int modo) {
    static const char* const NOMBRE[5] = {"normal", "sincache", "hashdec", "corta", "pisa"};
    static Dff d;
    static GxPaq p1, p2;
    static GxEstado es1, es2;
    DffRepro rp;
    GxRegFile ref;
    GxPaqConfig c;
    uint8_t *est, *copia = NULL;
    uint32_t n_est, f, v, mal = 0, primero = UINT32_MAX, errores = 0, cap = 0;
    if (dff_abrir(&d, ruta) != DFF_OK || dff_repro_iniciar(&rp, &d, 1) != DFF_OK) {
        fprintf(stderr, "gxpaq_dec_propio: no abre %s\n", ruta);
        return 2;
    }
    rp.texturas_antes = 1;
    dff_estado_regfile(&d, &ref);
    n_est = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_est ? n_est : 1u);
    dff_estado_fifo(&d, DFF_ESTADO_TLUT, est, n_est);
    memset(&c, 0, sizeof c);
    c.max_paleta = GXPAQ_PALETA_DEF, c.cache_kb = GXPAQ_CACHE_KB_DEF, c.cache_dl = modo != 1, c.hash_dec = modo == 2;
    gxpaq_iniciar(&p1, &c), gxpaq_iniciar(&p2, &c);
    p1.dec_viejo = 1;
    g_x = 0x9E3779B9u;
    for (v = 0; v < rondas; v++) {
        gxestado_iniciar(&es1), gxestado_restaurar_registro(&es1, &ref);
        gxestado_iniciar(&es2), gxestado_restaurar_registro(&es2, &ref);
        dff_repro_frame(&rp, 0);
        (void)gxpaq_frame(&p1, &es1, est, n_est, &rp.mem), (void)gxpaq_frame(&p2, &es2, est, n_est, &rp.mem);
        for (f = 0; f < d.n_frames; f++) {
            const uint8_t* fifo;
            uint32_t n;
            uint64_t h1 = FNV0, h2 = FNV0;
            int rc1, rc2;
            if (dff_repro_frame_entero(&rp, f, &fifo, &n) != DFF_OK) return 2;
            if (modo == 3 && n > 0) n = azar() % n;
            if (modo == 4 && n > 0) {
                unsigned k, nk = 1u + azar() % 4u;
                if (n > cap) {
                    free(copia);
                    cap = n, copia = (uint8_t*)malloc(cap);
                    if (copia == NULL) return 2;
                }
                memcpy(copia, fifo, n);
                for (k = 0; k < nk; k++) copia[azar() % n] = (uint8_t)azar();
                fifo = copia;
            }
            rc1 = gxpaq_frame(&p1, &es1, fifo, n, &rp.mem);
            rc2 = gxpaq_frame(&p2, &es2, fifo, n, &rp.mem);
            if (rc1 != 0) errores++;
            gxpaq_canonico(&p1, cb_can, &h1), gxpaq_canonico(&p2, cb_can, &h2);
            if (rc1 != rc2 || h1 != h2 || p1.n_lotes != p2.n_lotes || memcmp(&p1.st, &p2.st, sizeof p1.st) != 0 ||
                hash_estado(&es1) != hash_estado(&es2)) {
                if (mal == 0) {
                    primero = v * d.n_frames + f;
                    fprintf(stderr, "  %s %s frame %u.%u: rc %d/%d can %d lotes %u/%u st %d estado %d (n_ordenes %u/%u err %u/%u)\n", NOMBRE[modo], ruta, v,
                            f, rc1, rc2, h1 != h2, p1.n_lotes, p2.n_lotes, memcmp(&p1.st, &p2.st, sizeof p1.st) != 0,
                            hash_estado(&es1) != hash_estado(&es2), es1.dec.n_ordenes, es2.dec.n_ordenes, es1.dec.err_pos, es2.dec.err_pos);
                }
                mal++;
            }
        }
        gxestado_cerrar(&es1), gxestado_cerrar(&es2);
    }
    printf("dec_propio\t%s\t%s\t%u frames × %u\t%s (%u)\tprimero %d\tframes con error %u\n", NOMBRE[modo], ruta, d.n_frames, rondas,
           mal ? "DISTINTO" : "IGUAL", mal, mal ? (int)primero : -1, errores);
    gxpaq_cerrar(&p1), gxpaq_cerrar(&p2);
    free(est), free(copia);
    return mal ? 1 : 0;
}

int main(int argc, char** argv) {
    unsigned rondas = 2, modos = 0x1Fu;
    int i, m, rc = 0, n = 0;
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--rondas") == 0 && i + 1 < argc) {
            rondas = (unsigned)atoi(argv[++i]);
            continue;
        }
        if (strcmp(argv[i], "--modos") == 0 && i + 1 < argc) {
            static const char* const NOMBRE[5] = {"normal", "sincache", "hashdec", "corta", "pisa"};
            const char* s = argv[++i];
            modos = 0;
            for (m = 0; m < 5; m++)
                if (strstr(s, NOMBRE[m]) != NULL) modos |= 1u << m;
            continue;
        }
        for (m = 0; m < 5; m++)
            if (modos & (1u << m)) rc |= una(argv[i], rondas, m);
        n++;
    }
    if (n == 0) {
        fprintf(stderr, "uso: gxpaq_dec_propio [--rondas R] [--modos normal,sincache,hashdec,corta,pisa] FICHERO.dff…\n");
        return 77;
    }
    return rc;
}
