/* RKO (24/10/26 20:59) — T7.11: pruebas de la frame data en vivo (port/src/os/visor_fd.h). Esqueleto del orquestador; las escribe V3. */
/* RKO (24/10/26 21:18) — T7.11 (V3): pruebas de visor_fd (frame data en vivo) frente a las reglas de tools/framedata/framedata.py.
 *   1. Casos sintéticos con las cifras calculadas a mano: golpe, bloqueo, al aire, varias cajas, cadena, cortada, parón con el rival en
 *      hitstun (la ventaja sale de «libre», no de +0x2E4), proyectil, agarre, notación, en curso, mismo frame dos veces y reinicio.
 *   2. Los mismos casos escritos como fd.tsv (con el formato de framedata.c) y leídos otra vez: el lector devuelve los mismos VisorFrame,
 *      y framedata.py --detalle sobre ese fd.tsv da las mismas cifras que visor_fd (si hay python3).
 *   3. Frames reales: con la ISO, genera en DIR volcados cortos (tools/framedata/run_fd.sh con el scon4-core de esta build: fd_golpe,
 *      fd_bloqueo y fd_aire de G4NJDA y, si está su ISO, los _sg4) y compara ejecución a ejecución con framedata.py --detalle (huecos 0,
 *      1 y 11) y acción a acción con la tabla de framedata.py (los tres volcados juntos). Sin la ISO, la parte real se salta con un aviso.
 * Uso: test_visor_fd DIR                    (ctest «visor_fd»; VISOR_FD_FRAMES = tope de frames de cada pasada, 6200 por defecto)
 *      test_visor_fd DIR --tsv A.fd.tsv …   (solo la comparación sobre volcados ya hechos; para pasadas largas y fd_todos.sh)
 *      test_visor_fd DIR --coste A.fd.tsv   (coste por frame de visor_fd_paso)
 *      test_visor_fd DIR --publicado A.fd.tsv SALIDA   (lo que publica visor_fd_ultimo() frame a frame, para compararlo con el vivo) */
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "../src/os/visor_fd_interno.h"
#include "os/visor_fd.h"

#define NADA VISOR_FD_NADA

static int fallos;
#define OK(c, ...)                                                                                                                    \
    do {                                                                                                                              \
        if (!(c)) {                                                                                                                   \
            fallos++;                                                                                                                 \
            fprintf(stderr, "FALLO %s:%d: ", __FILE__, __LINE__);                                                                    \
            fprintf(stderr, __VA_ARGS__);                                                                                             \
            fputc('\n', stderr);                                                                                                      \
        }                                                                                                                             \
    } while (0)

/* ---------------------------------------------------------------- registro de cierres (gancho interno) */

typedef struct Cierre {
    int h;
    VisorFdMov m;
    VisorFdExtra x;
} Cierre;

typedef struct Cierres {
    Cierre* v;
    int n, cap;
} Cierres;

static void al_cerrar(void* ctx, int h, const VisorFdMov* m, const VisorFdExtra* x) {
    Cierres* c = (Cierres*)ctx;

    if (c->n == c->cap) {
        c->cap = c->cap ? 2 * c->cap : 256;
        c->v = (Cierre*)realloc(c->v, (size_t)c->cap * sizeof *c->v);
        if (!c->v) abort();
    }
    c->v[c->n].h = h;
    c->v[c->n].m = *m;
    c->v[c->n].x = *x;
    c->n++;
}

static const Cierre* busca(const Cierres* c, int h, uint32_t f0) {
    int i;

    for (i = 0; i < c->n; i++)
        if (c->v[i].h == h && c->v[i].m.frame_ini == f0) return &c->v[i];
    return NULL;
}

/* ---------------------------------------------------------------- escritor y lector de fd.tsv (formato de framedata.c) */

static const char* const COLS[] = {
    "frame", "escena", "hueco", "pj", "nombre", "cpu", "vida", "vmax", "ult_dano", "guardia", "gmax", "chakra", "pedida", "curso",
    "defecto", "mov", "fa", "vel", "anim", "x", "y", "z", "suelo", "ang", "ent", "ent_nueva", "f0", "f128", "f12c", "f130", "f138",
    "f140", "f148", "f87c", "libre", "g_espera", "g_dur", "g_fin", "g_activo", "g_nuevo", "g_num", "g_dano", "g_aturd", "g_guardia",
    "g_ang", "g_dir", "n_recib", "golpe_recib", "hitstun", "blockstun", "suelo_espera", "guard12c", "guard87c", "cajas", "esferas"};
#define NCOLS ((int)(sizeof COLS / sizeof COLS[0]))

static void esc_ticks(FILE* o, int32_t t) {
    if (t == -1) fputs("\t-1", o);
    else if ((t & 0xFF) == 0) fprintf(o, "\t%d", t / 256);
    else fprintf(o, "\t%.2f", (double)t / 256.0);
}

static void esc_vec(FILE* o, const char* sep, const float* v) { fprintf(o, "%s%.2f,%.2f,%.2f", sep, v[0], v[1], v[2]); }

static void esc_cabecera(FILE* o) {
    int i;

    fputs("# RKO — SCON4_FRAMEDATA (T5.68): escrito por test_visor_fd (T7.11 V3)\n", o);
    for (i = 0; i < NCOLS; i++) fprintf(o, "%s%s", i ? "\t" : "", COLS[i]);
    fputc('\n', o);
}

static void esc_fila(FILE* o, const VisorFrame* f, const VisorLuchador* l) {
    int i;

    fprintf(o, "%u\t%d\t%d\t%d\t%s", f->frame, f->escena, l->hueco, l->pj, l->nombre);
    fprintf(o, "\t%d\t%d\t%d\t%d\t%d\t%d\t%d", l->cpu, l->vida, l->vmax, l->ult_dano, l->guardia, l->gmax, l->chakra);
    fprintf(o, "\t%d\t%d\t%d\t%d", l->pedida, l->curso, l->defecto, l->mov);
    esc_ticks(o, l->fa);
    fprintf(o, "\t%d\t%.2f", l->vel, l->anim);
    fprintf(o, "\t%.2f\t%.2f\t%.2f\t%.2f\t%d", l->x, l->y, l->z, l->suelo, l->ang);
    fprintf(o, "\t%x\t%x", l->ent, l->ent_nueva);
    fprintf(o, "\t%x\t%x\t%x\t%x\t%x\t%x\t%x\t%x", l->f0, l->f128, l->f12c, l->f130, l->f138, l->f140, l->f148, l->f87c);
    fprintf(o, "\t%u", l->libre);
    esc_ticks(o, l->g_espera);
    esc_ticks(o, l->g_dur);
    esc_ticks(o, l->g_fin);
    fprintf(o, "\t%u\t%u\t%d\t%d\t%d\t%d\t%d\t%d", l->g_activo, l->g_nuevo, l->g_num, l->g_dano, l->g_aturd, l->g_guardia, l->g_ang,
            l->g_dir);
    fprintf(o, "\t%u\t%d", l->n_recib, l->golpe_recib);
    fprintf(o, "\t%d\t%d\t%d\t%u\t%u", l->hitstun, l->blockstun, l->suelo_espera, l->guard12c, l->guard87c);
    if (!l->cajas_nodo || !l->n_cajas) fputs("\t-", o);
    for (i = 0; l->cajas_nodo && i < l->n_cajas; i++) {
        const VisorCaja* c = &l->cajas[i];

        fprintf(o, "%s%d:%x:%d:%.2f", i ? "|" : "\t", c->i, c->flags, c->hueso, c->radio);
        esc_vec(o, ":", c->p0);
        esc_vec(o, ":", c->p1);
    }
    if (!l->esferas_nodo || !l->n_esferas) fputs("\t-", o);
    for (i = 0; l->esferas_nodo && i < l->n_esferas; i++) {
        const VisorEsfera* e = &l->esferas[i];

        fprintf(o, "%s%d:%x:%d:%.2f%s", i ? "|" : "\t", e->i, e->flags, e->hueso, e->radio, (e->flags & 0x10000) ? "*" : "");
        esc_vec(o, ":", e->c0);
        if (e->capsula) esc_vec(o, ":", e->c1);
    }
    if (l->esferas_nodo) fprintf(o, "/%d", l->esferas_off);
    fputc('\n', o);
}

typedef struct Lector {
    FILE* fp;
    int col[NCOLS];          /* COLS[i] → columna del fichero */
    char* lin;
    size_t cap;
    int hay_pend;            /* una fila leída que es ya del frame siguiente */
    char* campos[80];
    int ncampos;
    long filas;
} Lector;

static int lec_partir(Lector* r) {
    char* p = r->lin;
    size_t n = strlen(p);

    while (n && (p[n - 1] == '\n' || p[n - 1] == '\r')) p[--n] = '\0';
    r->ncampos = 0;
    for (;;) {
        char* t = strchr(p, '\t');

        if (r->ncampos < 80) r->campos[r->ncampos++] = p;
        if (!t) break;
        *t = '\0';
        p = t + 1;
    }
    return r->ncampos;
}

static int lec_abre(Lector* r, const char* ruta) {
    int i, k;

    memset(r, 0, sizeof *r);
    if (!(r->fp = fopen(ruta, "r"))) return 0;
    while (getline(&r->lin, &r->cap, r->fp) > 0) {
        if (r->lin[0] == '#') continue;
        lec_partir(r);
        for (i = 0; i < NCOLS; i++) {
            r->col[i] = -1;
            for (k = 0; k < r->ncampos; k++)
                if (!strcmp(r->campos[k], COLS[i])) r->col[i] = k;
            if (r->col[i] < 0) {
                fprintf(stderr, "%s: falta la columna %s\n", ruta, COLS[i]);
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

static const char* C(const Lector* r, int i) { return r->col[i] < r->ncampos ? r->campos[r->col[i]] : ""; }
static int32_t ci(const Lector* r, int i) { return (int32_t)strtol(C(r, i), NULL, 10); }
static uint32_t cx(const Lector* r, int i) { return (uint32_t)strtoul(C(r, i), NULL, 16); }
static float cf(const Lector* r, int i) { return strtof(C(r, i), NULL); }
static int32_t ct(const Lector* r, int i) {  /* temporizador en frames (con decimales si vel ≠ 0x100) → 1/256 de frame */
    double v = strtod(C(r, i), NULL);

    return v == -1.0 ? -1 : (int32_t)(v * 256.0 + (v < 0 ? -0.5 : 0.5));   /* sin libm: el test solo enlaza scon4_os */
}

static void lec_vec(const char** p, float* v) {
    char* e;
    int k;

    for (k = 0; k < 3; k++) {
        v[k] = strtof(*p, &e);
        *p = (*e == ',') ? e + 1 : e;
    }
}

static void lec_cajas(VisorLuchador* l, const char* s) {
    const char* p = s;

    if (!strcmp(s, "-")) return;  /* el TSV no distingue «nodo no válido» de «ninguna caja»: las dos dan «-» */
    l->cajas_nodo = 1;
    while (*p && l->n_cajas < VISOR_MAX_CAJAS) {
        VisorCaja* c = &l->cajas[l->n_cajas++];
        char* e;

        c->i = (int32_t)strtol(p, &e, 10);
        c->flags = (uint32_t)strtoul(e + 1, &e, 16);
        c->hueso = (int32_t)strtol(e + 1, &e, 10);
        c->radio = strtof(e + 1, &e);
        p = e + 1;
        lec_vec(&p, c->p0);
        p++;
        lec_vec(&p, c->p1);
        if (*p == '|') p++;
    }
}

static void lec_esferas(VisorLuchador* l, const char* s) {
    const char* p = s;
    const char* barra = strrchr(s, '/');

    if (!barra) return;           /* «-» sin «/n»: el nodo no es válido */
    l->esferas_nodo = 1;
    l->esferas_off = atoi(barra + 1);
    if (!strncmp(s, "-/", 2)) return;
    while (p < barra && l->n_esferas < VISOR_MAX_CAJAS) {
        VisorEsfera* e = &l->esferas[l->n_esferas++];
        char* q;

        e->i = (int32_t)strtol(p, &q, 10);
        e->flags = (uint32_t)strtoul(q + 1, &q, 16);
        e->hueso = (int32_t)strtol(q + 1, &q, 10);
        e->radio = strtof(q + 1, &q);
        if (*q == '*') q++;
        p = q + 1;
        lec_vec(&p, e->c0);
        if (*p == ':') {          /* segundo punto: cápsula */
            p++;
            lec_vec(&p, e->c1);
            e->capsula = 1;
        }
        if (*p == '|') p++;
    }
}

static void lec_luchador(const Lector* r, VisorLuchador* l) {
    memset(l, 0, sizeof *l);
    l->hueco = ci(r, 2);
    l->pj = ci(r, 3);
    snprintf(l->nombre, sizeof l->nombre, "%s", C(r, 4));
    l->cpu = ci(r, 5), l->vida = ci(r, 6), l->vmax = ci(r, 7), l->ult_dano = ci(r, 8), l->guardia = ci(r, 9), l->gmax = ci(r, 10);
    l->chakra = ci(r, 11), l->pedida = ci(r, 12), l->curso = ci(r, 13), l->defecto = ci(r, 14), l->mov = ci(r, 15);
    l->fa = ct(r, 16), l->vel = ci(r, 17), l->anim = cf(r, 18);
    l->x = cf(r, 19), l->y = cf(r, 20), l->z = cf(r, 21), l->suelo = cf(r, 22), l->ang = ci(r, 23);
    l->ent = cx(r, 24), l->ent_nueva = cx(r, 25);
    l->f0 = cx(r, 26), l->f128 = cx(r, 27), l->f12c = cx(r, 28), l->f130 = cx(r, 29), l->f138 = cx(r, 30), l->f140 = cx(r, 31);
    l->f148 = cx(r, 32), l->f87c = cx(r, 33);
    l->libre = (uint32_t)ci(r, 34);
    l->g_espera = ct(r, 35), l->g_dur = ct(r, 36), l->g_fin = ct(r, 37);
    l->g_activo = (uint32_t)ci(r, 38), l->g_nuevo = (uint32_t)ci(r, 39), l->g_num = ci(r, 40), l->g_dano = ci(r, 41);
    l->g_aturd = ci(r, 42), l->g_guardia = ci(r, 43), l->g_ang = ci(r, 44), l->g_dir = ci(r, 45);
    l->n_recib = (uint32_t)ci(r, 46), l->golpe_recib = ci(r, 47), l->hitstun = ci(r, 48), l->blockstun = ci(r, 49);
    l->suelo_espera = ci(r, 50), l->guard12c = (uint32_t)ci(r, 51), l->guard87c = (uint32_t)ci(r, 52);
    lec_cajas(l, C(r, 53));
    lec_esferas(l, C(r, 54));
}

/* el frame siguiente del volcado (todas sus filas); 0 al acabar */
static int lec_frame(Lector* r, VisorFrame* f) {
    int n = 0;

    for (;;) {
        if (!r->hay_pend) {
            if (getline(&r->lin, &r->cap, r->fp) <= 0) break;
            if (r->lin[0] == '#' || r->lin[0] == '\n') continue;
            lec_partir(r);
            r->filas++;
        }
        if (n && (uint32_t)strtoul(C(r, 0), NULL, 10) != f->frame) {
            r->hay_pend = 1;
            break;
        }
        r->hay_pend = 0;
        if (!n) {
            f->frame = (uint32_t)strtoul(C(r, 0), NULL, 10);
            f->escena = ci(r, 1);
        }
        if (n < VISOR_NSLOT) lec_luchador(r, &f->l[n++]);
    }
    f->n = n;
    return n > 0;
}

static void lec_cierra(Lector* r) {
    if (r->fp) fclose(r->fp);
    free(r->lin);
    memset(r, 0, sizeof *r);
}

/* visor_fd sobre un volcado entero (con un frame sin combate al final, que cierra lo pendiente como el final del volcado) */
static long pasa_volcado(const char* ruta, Cierres* c, int (*mira)(VisorFd*, const VisorFrame*, void*), void* ctx) {
    static VisorFrame f;
    Lector r;
    VisorFd* s = visor_fd_nuevo();
    long nf = 0;

    if (!lec_abre(&r, ruta)) {
        fprintf(stderr, "no se puede leer %s\n", ruta);
        fallos++;
        visor_fd_libera(s);
        return -1;
    }
    visor_fd_al_cerrar(s, al_cerrar, c);
    while (lec_frame(&r, &f)) {
        visor_fd_paso(s, &f);
        if (mira) mira(s, &f, ctx);
        nf++;
    }
    f.n = 0;
    f.frame++;
    visor_fd_paso(s, &f);
    lec_cierra(&r);
    visor_fd_libera(s);
    return nf;
}

/* ---------------------------------------------------------------- casos sintéticos */

#define SN 420
#define SB 1000u   /* frame del primer frame sintético */

typedef struct Sint {
    int presente;
    int32_t curso, fa, vel, g_espera, g_dur, vida, guardia, g_num, g_aturd, golpe_recib, hitstun, blockstun;
    uint32_t libre, g_activo, n_recib, f12c, f128, ent, ent_nueva, f0;
    float y;
} Sint;

static Sint T[3][SN];

static void s_base(void) {
    int h, i;

    memset(T, 0, sizeof T);
    for (h = 0; h < 3; h++)
        for (i = 0; i < SN; i++) {
            Sint* t = &T[h][i];

            t->presente = h < 2;
            t->curso = 1, t->fa = (i + 1) * 256, t->vel = 256, t->g_espera = t->g_dur = -1;
            t->vida = 100, t->guardia = 1000, t->libre = 1, t->f128 = 1, t->ent = 0x400;
            t->f0 = h == 2 ? 0x01000000u : 0;
        }
}

static void s_accion(int h, int a, int b, int32_t act, uint32_t f128) {  /* frames a … b (índices): la acción, fa = 1, 2…, sin libre */
    int i;

    for (i = a; i <= b; i++) {
        T[h][i].curso = act;
        T[h][i].fa = (i - a + 1) * 256;
        T[h][i].libre = 0;
        T[h][i].f128 = f128;
    }
    for (i = b + 1; i < SN && T[h][i].curso == 1; i++) T[h][i].fa = (i - b) * 256;  /* la acción de reposo vuelve a empezar */
}

#define S_CAMPO(h, a, b, campo, v)                                                                                                    \
    do {                                                                                                                              \
        int i_;                                                                                                                       \
        for (i_ = (a); i_ <= (b); i_++) T[h][i_].campo = (v);                                                                         \
    } while (0)

static void s_frame(int i, VisorFrame* f) {
    int h;

    memset(f, 0, sizeof *f);
    f->frame = SB + (uint32_t)i;
    f->escena = 6;
    for (h = 0; h < 3; h++) {
        const Sint* t = &T[h][i];
        VisorLuchador* l;

        if (!t->presente) continue;
        l = &f->l[f->n++];
        l->hueco = h == 2 ? 11 : h;
        l->pj = h == 0 ? 9 : h == 1 ? 8 : 15;
        snprintf(l->nombre, sizeof l->nombre, "%s", h == 0 ? "ino" : h == 1 ? "dmy" : "kar");
        l->vida = t->vida, l->vmax = 100, l->guardia = t->guardia, l->gmax = 1000;
        l->curso = t->curso, l->pedida = t->curso, l->defecto = 1, l->mov = t->curso >= 0xA0 ? t->curso - 0xA0 : 0;
        l->fa = t->fa, l->vel = t->vel, l->y = t->y, l->x = (float)h;
        l->ent = t->ent, l->ent_nueva = t->ent_nueva, l->f0 = t->f0, l->f128 = t->f128;
        l->f12c = t->f12c | (t->libre << 28), l->libre = t->libre;
        l->g_espera = t->g_espera, l->g_dur = t->g_dur, l->g_fin = -1, l->g_activo = t->g_activo, l->g_num = t->g_num;
        l->g_aturd = t->g_aturd, l->g_dano = t->g_aturd;
        l->n_recib = t->n_recib, l->golpe_recib = t->golpe_recib, l->hitstun = t->hitstun, l->blockstun = t->blockstun;
        if (h == 0) {   /* una caja y una esfera, para la ida y vuelta del TSV */
            l->cajas_nodo = l->esferas_nodo = 1;
            if (t->g_activo) {
                l->n_cajas = 1;
                l->cajas[0].i = 3, l->cajas[0].flags = 0x40, l->cajas[0].hueso = 6, l->cajas[0].radio = 2.5f;
                l->cajas[0].p1[0] = 1.25f, l->cajas[0].p1[1] = 10.5f, l->cajas[0].p1[2] = -3.75f;
            }
            l->n_esferas = 2, l->esferas_off = 1;
            l->esferas[0].i = 0, l->esferas[0].flags = 0x804, l->esferas[0].hueso = 3, l->esferas[0].radio = 4.0f;
            l->esferas[0].c0[1] = 8.5f;
            l->esferas[1].i = 2, l->esferas[1].flags = 0x10008, l->esferas[1].hueso = 5, l->esferas[1].radio = 1.5f;
            l->esferas[1].capsula = 1, l->esferas[1].c0[0] = -1.0f, l->esferas[1].c1[1] = 12.25f;
        }
    }
}

typedef struct Caso {
    const char* nombre;
    void (*monta)(void);
} Caso;

/* 5B (160) que conecta: arranque 15, 2 activos, total 45 (libre en el índice 145, el 46.º frame), recuperación 29; el rival anota el
 * golpe en el 15.º frame (hitstun 20), pierde 11 de vida un frame después y no está libre hasta 36 frames después: ventaja +5 */
static void c_golpe(void) {
    s_base();
    s_accion(0, 100, 144, 160, 0x80000001u);
    S_CAMPO(0, 100, 100, ent_nueva, 0x10);
    S_CAMPO(0, 100, 101, ent, 0x410);
    S_CAMPO(0, 114, 115, g_activo, 1);
    S_CAMPO(0, 100, 144, g_aturd, 20);
    S_CAMPO(0, 100, 144, g_num, 5);
    s_accion(1, 114, 149, 50, 0x30000u);
    S_CAMPO(1, 114, SN - 1, n_recib, 1);
    S_CAMPO(1, 114, 114, f12c, 0x04000000u);
    S_CAMPO(1, 114, SN - 1, golpe_recib, 5);
    S_CAMPO(1, 114, SN - 1, hitstun, 20);
    S_CAMPO(1, 115, SN - 1, vida, 89);
}

static void c_bloqueo(void) {  /* el mismo, bloqueado: guardia −165 en el frame del golpe, el rival libre 21 frames después: −10 */
    s_base();
    s_accion(0, 100, 144, 160, 0x80000001u);
    S_CAMPO(0, 100, 100, ent_nueva, 0x10);
    S_CAMPO(0, 114, 115, g_activo, 1);
    S_CAMPO(0, 100, 144, g_aturd, 20);
    S_CAMPO(0, 100, 144, g_num, 5);
    s_accion(1, 114, 134, 52, 1);
    S_CAMPO(1, 114, SN - 1, n_recib, 1);
    S_CAMPO(1, 114, 114, f12c, 0x02000000u);
    S_CAMPO(1, 114, SN - 1, golpe_recib, 5);
    S_CAMPO(1, 114, SN - 1, blockstun, 16);
    S_CAMPO(1, 114, SN - 1, guardia, 835);
}

static void c_aire(void) {  /* el mismo, al aire */
    s_base();
    s_accion(0, 100, 144, 160, 0x80000001u);
    S_CAMPO(0, 100, 100, ent_nueva, 0x10);
    S_CAMPO(0, 114, 115, g_activo, 1);
    S_CAMPO(0, 100, 144, g_aturd, 20);
}

/* 8B (226) con dos cajas (15-19 y 26-29) y dos golpes (8 y 9 de daño); la pulsación (8 + B) va en el frame anterior, en el salto (19) */
static void c_cajas(void) {
    s_base();
    s_accion(0, 99, 99, 19, 0x1001u);
    s_accion(0, 100, 157, 226, 0x80000001u);
    S_CAMPO(0, 99, 99, ent_nueva, 0x14);
    S_CAMPO(0, 99, 100, ent, 0x414);
    S_CAMPO(0, 114, 118, g_activo, 1);
    S_CAMPO(0, 125, 128, g_activo, 1);
    S_CAMPO(0, 100, 157, g_aturd, 8);
    S_CAMPO(0, 100, 120, g_num, 7);
    S_CAMPO(0, 121, 157, g_num, 8);
    s_accion(1, 114, 199, 50, 0x30000u);
    S_CAMPO(1, 114, SN - 1, n_recib, 1);
    S_CAMPO(1, 125, SN - 1, n_recib, 2);
    S_CAMPO(1, 114, 114, f12c, 0x04000000u);
    S_CAMPO(1, 125, 125, f12c, 0x04000000u);
    S_CAMPO(1, 114, 124, golpe_recib, 7);
    S_CAMPO(1, 125, SN - 1, golpe_recib, 8);
    S_CAMPO(1, 115, SN - 1, vida, 92);
    S_CAMPO(1, 126, SN - 1, vida, 83);
    S_CAMPO(1, 150, 180, f128, 0x40000u);   /* se levanta del suelo: derribo */
}

/* 5B cancelado en 6B (cadena) y, después, un 5B cortado por un golpe en su 3.er frame */
static void c_cadena(void) {
    s_base();
    s_accion(0, 100, 119, 160, 0x80000001u);
    s_accion(0, 120, 170, 161, 0x80000001u);
    S_CAMPO(0, 100, 100, ent_nueva, 0x10);
    S_CAMPO(0, 110, 110, ent_nueva, 0x10);
    S_CAMPO(0, 108, 112, ent, 0x411);
    S_CAMPO(0, 112, 113, g_activo, 1);
    S_CAMPO(0, 133, 135, g_activo, 1);
    S_CAMPO(0, 100, 170, g_aturd, 15);
    s_accion(0, 300, 302, 160, 0x80000001u);
    S_CAMPO(0, 300, 300, ent_nueva, 0x20);
    S_CAMPO(0, 302, SN - 1, n_recib, 1);
    s_accion(0, 303, 340, 50, 0x30000u);
}

/* parón global de 3 frames (114-116 con la misma fa y temporizadores) con la caja activa: 2 activos, no 5; el rival tiene hitstun 20,
 * pero no está libre hasta 47 frames después del golpe: la ventaja sale de «libre» (161 − 148 = +13), no de +0x2E4 */
static void c_paron(void) {
    int i;

    s_base();
    s_accion(0, 100, 147, 160, 0x80000001u);
    for (i = 115; i <= 117; i++) T[0][i].fa = 15 * 256;              /* 114, 115, 116 y 117 con fa 15: tres frames de parón */
    for (i = 118; i <= 147; i++) T[0][i].fa = (i - 102) * 256;
    S_CAMPO(0, 100, 147, g_espera, 0);
    S_CAMPO(0, 100, 100, ent_nueva, 0x20);
    S_CAMPO(0, 100, 100, ent, 0x428);
    S_CAMPO(0, 114, 118, g_activo, 1);
    S_CAMPO(0, 100, 147, g_aturd, 20);
    S_CAMPO(0, 100, 147, g_num, 9);
    s_accion(1, 114, 160, 50, 0x30000u);
    S_CAMPO(1, 114, SN - 1, n_recib, 3);
    S_CAMPO(1, 114, 114, f12c, 0x04000000u);
    S_CAMPO(1, 114, SN - 1, golpe_recib, 9);
    S_CAMPO(1, 114, SN - 1, hitstun, 20);
    S_CAMPO(1, 115, SN - 1, vida, 80);
}

/* proyectil (5A, 176: el golpe no es de su caja, «golpe*») y agarre (5Y, 400: el rival pasa a 0x1001) */
static void c_proyectil(void) {
    s_base();
    s_accion(0, 100, 152, 176, 0x80000001u);
    S_CAMPO(0, 100, 100, ent_nueva, 0x20);
    S_CAMPO(0, 100, 152, g_num, 4);
    s_accion(1, 137, 157, 50, 0x30000u);
    S_CAMPO(1, 137, SN - 1, n_recib, 1);
    S_CAMPO(1, 137, 137, f12c, 0x04000000u);
    S_CAMPO(1, 137, SN - 1, golpe_recib, 99);
    S_CAMPO(1, 138, SN - 1, vida, 93);
    s_accion(0, 200, 247, 400, 0xA0000001u);
    S_CAMPO(0, 200, 200, ent_nueva, 0x200);
    s_accion(1, 201, 300, 0x1001, 1);
}

/* notación: 3A (adelante y abajo), j.B en el aire y la continuación sin pulsación (289 → 403) */
static void c_nota(void) {
    s_base();
    s_accion(0, 100, 130, 179, 0x80000001u);
    S_CAMPO(0, 100, 100, ent_nueva, 0x20);
    S_CAMPO(0, 100, 100, ent, 0x429);
    s_accion(0, 150, 159, 20, 0x1800u);
    S_CAMPO(0, 150, 189, y, 10.0f);
    s_accion(0, 160, 189, 224, 0x80001800u);
    S_CAMPO(0, 160, 160, ent_nueva, 0x10);
    s_accion(0, 250, 290, 289, 0x80000001u);
    S_CAMPO(0, 250, 250, ent_nueva, 0x2000);
    s_accion(0, 291, 330, 403, 0x40000001u);
}

/* RKO (24/10/26 22:12) — T7.11 (R): casos de borde de las reglas de framedata.py. Los ocho casos de arriba y 496 ejecuciones reales no cazaban
 * mutantes de visor_fd.c en estas reglas (build/t711/rev/neg/mut: 0 de 8 con los sintéticos, 1 de 8 con los volcados); cada uno de
 * estos se compara con framedata.py como los demás (no lleva cifras a mano). */
/* cortada: al atacante le pegan en el frame 10 de su acción y acaba en el 12: kk_f1 − kk_own = 2, no es «cortada» (≤ 1) */
static void c_cortada2(void) {
    s_base();
    s_accion(0, 100, 111, 160, 0x80000001u);
    S_CAMPO(0, 106, 107, g_activo, 1);
    S_CAMPO(0, 100, 111, g_aturd, 20);
    S_CAMPO(0, 100, 111, g_num, 5);
    S_CAMPO(0, 109, SN - 1, n_recib, 1);
    s_accion(0, 112, 140, 50, 0x30000u);
    s_accion(1, 106, 130, 50, 0x30000u);
    S_CAMPO(1, 106, SN - 1, n_recib, 1);
    S_CAMPO(1, 106, 106, f12c, 0x04000000u);
    S_CAMPO(1, 106, SN - 1, golpe_recib, 5);
    S_CAMPO(1, 107, SN - 1, vida, 89);
}

/* «anillo»: la vida del rival vuelve a bajar 3 frames después del golpe sin golpe anotado: no es un evento «dano» (h … h + 3) */
static void c_anillo(void) {
    c_golpe();
    S_CAMPO(1, 117, SN - 1, vida, 86);
}

/* parón con vel = 0: framedata.py solo cuenta parón con la velocidad ≠ 0, así que estos tres frames sí cuentan (no como en c_paron) */
static void c_vel0(void) {
    c_paron();
    S_CAMPO(0, 115, 117, vel, 0);
}

/* «libre» en el primer frame del ataque: el primer frame libre se busca desde f0 + 1 */
static void c_libre_f0(void) {
    c_golpe();
    S_CAMPO(0, 100, 100, libre, 1);
}

/* derribo: el bit 0x40000 de +0x128 del rival solo en el frame del golpe (el intervalo de framedata.py lo incluye) */
static void c_derribo_h(void) {
    c_golpe();
    S_CAMPO(1, 114, 114, f128, 0x70000u);
}

/* tras el ataque, una acción negativa con los bits de ataque: framedata.py descarta las acciones < 0, no es «cadena» */
static void c_cadena_neg(void) {
    c_golpe();
    s_accion(0, 145, 150, -1, 0xC0000001u);
}

/* diez ataques seguidos que golpean sin que el rival vuelva a estar libre (todos esperan su primer frame libre a la vez): con
 * VFD_NMOV = 8 el más viejo se cerraba sin ventaja, derribo ni inactivo */
static void c_combo10(void) {
    int k;

    s_base();
    s_accion(1, 102, 300, 50, 0x30000u);
    S_CAMPO(1, 102, SN - 1, hitstun, 20);
    for (k = 0; k < 10; k++) {
        int a = 100 + 12 * k;

        s_accion(0, a, a + 11, 200 + k, 0x80000001u);
        S_CAMPO(0, a + 11, a + 11, libre, 1);
        S_CAMPO(0, a + 2, a + 3, g_activo, 1);
        S_CAMPO(0, a, a + 11, g_aturd, 20);
        S_CAMPO(0, a, a + 11, g_num, 10 + k);
        S_CAMPO(1, a + 2, SN - 1, n_recib, (uint32_t)(k + 1));
        S_CAMPO(1, a + 2, a + 2, f12c, 0x04000000u);
        S_CAMPO(1, a + 2, SN - 1, golpe_recib, 10 + k);
        S_CAMPO(1, a + 3, SN - 1, vida, 95 - 5 * k);
    }
}

static const Caso CASOS[] = {{"golpe", c_golpe}, {"bloqueo", c_bloqueo}, {"aire", c_aire}, {"cajas", c_cajas},
                             {"cadena", c_cadena}, {"paron", c_paron}, {"proyectil", c_proyectil}, {"nota", c_nota},
                             {"cortada2", c_cortada2}, {"anillo", c_anillo}, {"vel0", c_vel0}, {"libre_f0", c_libre_f0},
                             {"derribo_h", c_derribo_h}, {"cadena_neg", c_cadena_neg}, {"combo10", c_combo10}};

static Cierres CS;   /* los cierres de la última corrida sintética (el gancho guarda su dirección: no puede ser local) */

static Cierres corre_sint(VisorFd** fin, int hasta) {   /* frames 0 … hasta − 1 (y, si hasta = SN, un frame sin combate al final) */
    static VisorFrame f;
    VisorFd* s = visor_fd_nuevo();
    int i;

    memset(&CS, 0, sizeof CS);
    visor_fd_al_cerrar(s, al_cerrar, &CS);
    for (i = 0; i < hasta; i++) {
        s_frame(i, &f);
        visor_fd_paso(s, &f);
    }
    if (hasta == SN) {
        f.n = 0, f.frame = SB + SN;
        visor_fd_paso(s, &f);
    }
    if (fin) *fin = s;
    else visor_fd_libera(s);
    return CS;
}

static const Cierre* uno(const Cierres* c, uint32_t f0, int32_t act) {
    const Cierre* x = busca(c, 0, SB + f0);

    OK(x != NULL, "no se cerró el movimiento del frame %u", f0);
    if (x) OK(x->m.accion == act, "frame %u: acción %d (esperaba %d)", f0, x->m.accion, act);
    return x;
}

static void espera_mov(const char* q, const VisorFdMov* m, int32_t arr, int32_t act, int32_t rec, int32_t ven, int g, int b,
                       int32_t dano, int32_t aturd, const char* nota) {
    OK(m->valido && !m->en_curso, "%s: valido %d en_curso %d", q, m->valido, m->en_curso);
    OK(m->arranque == arr, "%s: arranque %d (esperaba %d)", q, m->arranque, arr);
    OK(m->activos == act, "%s: activos %d (esperaba %d)", q, m->activos, act);
    OK(m->recuperacion == rec, "%s: recuperación %d (esperaba %d)", q, m->recuperacion, rec);
    OK(m->ventaja == ven, "%s: ventaja %d (esperaba %d)", q, m->ventaja, ven);
    OK(m->golpeo == g && m->bloqueado == b, "%s: golpeo %d bloqueado %d (esperaba %d %d)", q, m->golpeo, m->bloqueado, g, b);
    OK(m->dano == dano, "%s: daño %d (esperaba %d)", q, m->dano, dano);
    OK(m->aturd == aturd, "%s: aturd %d (esperaba %d)", q, m->aturd, aturd);
    OK(!strcmp(m->nota, nota), "%s: nota «%s» (esperaba «%s»)", q, m->nota, nota);
}

static void pruebas_sinteticas(void) {
    Cierres c;
    const Cierre* x;
    VisorFd* s;
    static VisorFrame f;
    const VisorFdMov* u;
    int i;

    /* golpe, también en curso */
    c_golpe();
    c = corre_sint(&s, 106);
    u = visor_fd_ultimo(s, 0);
    OK(u->valido && u->en_curso && u->accion == 160 && u->arranque == NADA && u->activos == NADA && !strcmp(u->nota, "5B"),
       "en curso (frame 105): valido %d en_curso %d acción %d arranque %d nota %s", u->valido, u->en_curso, u->accion, u->arranque,
       u->nota);
    for (i = 106; i <= 114; i++) s_frame(i, &f), visor_fd_paso(s, &f);
    OK(u->en_curso && u->arranque == 15 && u->golpeo == 1 && u->dano == NADA, "frame 114: arranque %d golpeo %d daño %d", u->arranque,
       u->golpeo, u->dano);
    visor_fd_paso(s, &f);   /* el mismo frame otra vez: no cuenta */
    for (i = 115; i <= 145; i++) s_frame(i, &f), visor_fd_paso(s, &f);
    OK(u->en_curso && u->activos == 2 && u->recuperacion == 29 && u->ventaja == NADA && u->dano == 11,
       "frame 145 (libre el atacante, no el rival): en_curso %d activos %d recup %d ventaja %d daño %d", u->en_curso, u->activos,
       u->recuperacion, u->ventaja, u->dano);
    for (i = 146; i <= 150; i++) s_frame(i, &f), visor_fd_paso(s, &f);
    espera_mov("golpe", u, 15, 2, 29, 5, 1, 0, 11, 20, "5B");
    c = CS;
    x = uno(&c, 100, 160);
    if (x) {
        OK(x->x.total == 45 && x->x.inactivo == 36 && x->x.hitstun == 20 && x->x.primer_golpe == 15 && x->x.resultado == VFD_RES_GOLPE &&
               x->x.propio && x->x.derribo == 0 && x->x.visible_al_cerrar,
           "golpe: total %d inactivo %d hitstun %d primer %d res %d", x->x.total, x->x.inactivo, x->x.hitstun, x->x.primer_golpe,
           x->x.resultado);
        espera_mov("golpe (cierre)", &x->m, 15, 2, 29, 5, 1, 0, 11, 20, "5B");
    }
    OK(c.n == 1, "golpe: %d cierres (esperaba 1: el reposo y la reacción no son ataques)", c.n);
    visor_fd_libera(s);
    free(c.v);

    c_bloqueo();
    c = corre_sint(NULL, SN);
    if ((x = uno(&c, 100, 160))) {
        espera_mov("bloqueo", &x->m, 15, 2, 29, -10, 0, 1, 0, 20, "5B");
        OK(x->x.guardia_rival == 165 && x->x.blockstun == 16 && x->x.inactivo == 21, "bloqueo: guardia %d blockstun %d inactivo %d",
           x->x.guardia_rival, x->x.blockstun, x->x.inactivo);
    }
    free(c.v);

    c_aire();
    c = corre_sint(NULL, SN);
    if ((x = uno(&c, 100, 160))) {
        espera_mov("aire", &x->m, 15, 2, 29, NADA, 0, 0, NADA, NADA, "5B");
        OK(x->x.total == 45 && x->x.resultado == VFD_RES_AIRE && x->x.g_aturd == 20, "aire: total %d res %d", x->x.total, x->x.resultado);
    }
    free(c.v);

    c_cajas();
    c = corre_sint(NULL, SN);
    if ((x = uno(&c, 100, 226))) {
        espera_mov("cajas", &x->m, 15, 9, 29, 42, 1, 0, 17, 8, "8B");
        OK(x->x.total == 58 && x->x.n_golpes == 2 && x->x.derribo == 1 && x->x.inactivo == 75, "cajas: total %d golpes %d derribo %d",
           x->x.total, x->x.n_golpes, x->x.derribo);
    }
    OK(c.n == 1, "cajas: %d cierres (el salto 19 no es un ataque)", c.n);
    free(c.v);

    c_cadena();
    c = corre_sint(NULL, SN);
    if ((x = uno(&c, 100, 160))) {
        espera_mov("cadena (1.º)", &x->m, 13, 2, NADA, NADA, 0, 0, NADA, NADA, "5B");
        OK(x->x.cadena == 161 && x->x.total == NADA && !x->x.visible_al_cerrar, "cadena: cadena %d total %d visible %d", x->x.cadena,
           x->x.total, x->x.visible_al_cerrar);
    }
    if ((x = uno(&c, 120, 161))) espera_mov("cadena (2.º)", &x->m, 14, 3, 51 - 16, NADA, 0, 0, NADA, NADA, "6B");
    if ((x = uno(&c, 300, 160))) {
        OK(x->x.resultado == VFD_RES_CORTADA && x->m.recuperacion == NADA && x->m.ventaja == NADA && !strcmp(x->m.nota, "5A"),
           "cortada: res %d recup %d nota %s", x->x.resultado, x->m.recuperacion, x->m.nota);
    }
    free(c.v);

    c_paron();
    c = corre_sint(NULL, SN);
    if ((x = uno(&c, 100, 160))) {
        espera_mov("parón", &x->m, 15, 2, 29, 13, 1, 0, 20, 20, "2A");
        OK(x->x.total == 45 && x->x.inactivo == 47 && x->x.hitstun == 20 && x->x.dur == 48, "parón: total %d inactivo %d dur %d",
           x->x.total, x->x.inactivo, x->x.dur);
    }
    free(c.v);

    c_proyectil();
    c = corre_sint(NULL, SN);
    if ((x = uno(&c, 100, 176))) {
        espera_mov("proyectil", &x->m, NADA, 0, NADA, 158 - 153, 1, 0, 7, 0, "5A");
        OK(x->x.resultado == VFD_RES_GOLPE && !x->x.propio && x->x.primer_golpe == 38 && x->x.total == 53,
           "proyectil: res %d propio %d primer %d total %d", x->x.resultado, x->x.propio, x->x.primer_golpe, x->x.total);
    }
    if ((x = uno(&c, 200, 400))) {
        OK(x->m.golpeo == 1 && x->x.resultado == VFD_RES_AGARRE && !strcmp(x->m.nota, "5Y"), "agarre: golpeo %d res %d nota %s",
           x->m.golpeo, x->x.resultado, x->m.nota);
    }
    free(c.v);

    c_nota();
    c = corre_sint(NULL, SN);
    if ((x = uno(&c, 100, 179))) OK(!strcmp(x->m.nota, "3A"), "nota 3A: «%s»", x->m.nota);
    if ((x = uno(&c, 160, 224))) OK(!strcmp(x->m.nota, "j.B"), "nota j.B: «%s»", x->m.nota);
    if ((x = uno(&c, 250, 289))) OK(!strcmp(x->m.nota, "5X") && x->x.cadena == 403, "nota 5X: «%s» cadena %d", x->m.nota, x->x.cadena);
    if ((x = uno(&c, 291, 403))) OK(!strcmp(x->m.nota, ""), "continuación sin pulsación: «%s»", x->m.nota);
    free(c.v);

    /* reinicio: un frame sin combate a mitad cierra el movimiento con lo que se sabe (y lo deja publicado) */
    c_golpe();
    c = corre_sint(&s, 120);
    f.n = 0, f.frame = SB + 120;
    visor_fd_paso(s, &f);
    c = CS;
    u = visor_fd_ultimo(s, 0);
    OK(c.n == 1 && u->valido && !u->en_curso && u->arranque == 15 && u->activos == 2 && u->recuperacion == NADA && u->ventaja == NADA,
       "reinicio: cierres %d valido %d en_curso %d arranque %d activos %d recup %d", c.n, u->valido, u->en_curso, u->arranque,
       u->activos, u->recuperacion);
    OK(visor_fd_ultimo(s, 5)->valido == 0 && visor_fd_ultimo(s, -1)->valido == 0 && visor_fd_ultimo(s, 99)->valido == 0,
       "huecos sin movimiento o fuera de rango");
    visor_fd_libera(s);
    free(c.v);
    printf("visor_fd: casos sintéticos hechos (%d fallos hasta aquí)\n", fallos);
}

/* ---------------------------------------------------------------- framedata.py --detalle y la tabla */

static char RAIZ[1024];

typedef struct Det {      /* una fila de framedata.py --detalle */
    char* campo[40];
    int n;
} Det;

typedef struct Dets {
    Det* v;
    int n;
    char* buf;
    int col_frame, col[40];
} Dets;

static const char* const DCOLS[] = {"frame", "accion", "dur", "cadena", "resultado", "arranque", "activos", "total", "recup",
                                     "primer_golpe", "ventaja", "derribo", "dano", "guardia_rival", "hitstun", "blockstun", "inactivo",
                                     "g_aturd"};
enum { D_FRAME, D_ACCION, D_DUR, D_CADENA, D_RES, D_ARR, D_ACT, D_TOTAL, D_RECUP, D_PRIMER, D_VENT, D_DERR, D_DANO, D_GUARD, D_HIT,
       D_BLOCK, D_INACT, D_ATURD, D_N };

/* ejecuta ORDEN y guarda toda su salida (NULL si falla) */
static char* salida_de(const char* orden) {
    FILE* p = popen(orden, "r");
    char* b = NULL;
    size_t n = 0, cap = 0, k;

    if (!p) return NULL;
    for (;;) {
        if (n + 4096 + 1 > cap) {
            cap = cap ? 2 * cap : 65536;
            if (!(b = (char*)realloc(b, cap))) abort();
        }
        k = fread(b + n, 1, 4096, p);
        if (!k) break;
        n += k;
    }
    if (b) b[n] = '\0';
    if (pclose(p) != 0) {
        free(b);
        return NULL;
    }
    return b;
}

/* parte un texto TSV con cabecera en filas; columnas pedidas en cols (−1 si no está) */
static int parte_tsv(char* buf, Det** filas, const char* const* cols, int ncols, int* idx) {
    char* lin = buf;
    int n = 0, cap = 0, cab = 1, k;

    *filas = NULL;
    while (lin && *lin) {
        char* fin = strchr(lin, '\n');
        Det d;

        if (fin) *fin = '\0';
        d.n = 0;
        for (;;) {
            char* t = strchr(lin, '\t');

            if (d.n < 40) d.campo[d.n++] = lin;
            if (!t) break;
            *t = '\0';
            lin = t + 1;
        }
        if (cab) {
            for (k = 0; k < ncols; k++) {
                int j;

                idx[k] = -1;
                for (j = 0; j < d.n; j++)
                    if (!strcmp(d.campo[j], cols[k])) idx[k] = j;
            }
            cab = 0;
        } else if (d.n > 1) {
            if (n == cap) {
                cap = cap ? 2 * cap : 64;
                if (!(*filas = (Det*)realloc(*filas, (size_t)cap * sizeof **filas))) abort();
            }
            (*filas)[n++] = d;
        }
        lin = fin ? fin + 1 : NULL;
    }
    return n;
}

static const char* dv(const Det* d, const int* idx, int k) { return idx[k] >= 0 && idx[k] < d->n ? d->campo[idx[k]] : "?"; }

static void fmt_i(char* o, size_t n, int32_t v) {
    if (v == NADA) snprintf(o, n, "-");
    else snprintf(o, n, "%d", v);
}

static const char* nombre_res(int r, int propio) {
    static char b[16];
    static const char* const nom[] = {"aire", "golpe", "bloqueo", "?", "agarre", "dano", "cortada"};

    snprintf(b, sizeof b, "%s%s", nom[r], (r != VFD_RES_AIRE && r != VFD_RES_CORTADA && !propio) ? "*" : "");
    return b;
}

/* el valor de visor_fd para la columna k del detalle, como lo escribe framedata.py */
static void valor_vfd(const Cierre* c, int k, char* o, size_t n) {
    const VisorFdMov* m = &c->m;
    const VisorFdExtra* x = &c->x;

    switch (k) {
    case D_FRAME: snprintf(o, n, "%u", m->frame_ini); break;
    case D_ACCION: snprintf(o, n, "%d", m->accion); break;
    case D_DUR: fmt_i(o, n, x->dur); break;
    case D_CADENA: fmt_i(o, n, x->cadena); break;
    case D_RES: snprintf(o, n, "%s", nombre_res(x->resultado, x->propio)); break;
    case D_ARR: fmt_i(o, n, m->arranque); break;
    case D_ACT: fmt_i(o, n, m->activos); break;
    case D_TOTAL: fmt_i(o, n, x->total); break;
    case D_RECUP: fmt_i(o, n, m->recuperacion); break;
    case D_PRIMER: fmt_i(o, n, x->primer_golpe); break;
    case D_VENT: fmt_i(o, n, m->ventaja); break;
    case D_DERR: fmt_i(o, n, x->derribo); break;
    case D_DANO: fmt_i(o, n, m->dano); break;
    case D_GUARD: fmt_i(o, n, x->guardia_rival); break;
    case D_HIT: fmt_i(o, n, x->hitstun); break;
    case D_BLOCK: fmt_i(o, n, x->blockstun); break;
    case D_INACT: fmt_i(o, n, x->inactivo); break;
    case D_ATURD: fmt_i(o, n, x->g_aturd); break;
    }
}

typedef struct Cuenta {
    int movs, iguales, distintos, sin_par, sobran, tapados, api_mal;
} Cuenta;

/* framedata.py --detalle del hueco h sobre «rutas» frente a los cierres de visor_fd de ese hueco (volcado a volcado) */
static void compara_detalle(const char* ruta, int h, const Cierres* c, Cuenta* q, FILE* inf) {
    char orden[4096], a[64];
    char* buf;
    Det* filas;
    int idx[D_N], n, i, k;
    int* visto = (int*)calloc((size_t)c->n + 1, sizeof(int));

    snprintf(orden, sizeof orden, "python3 '%s/tools/framedata/framedata.py' '%s' --hueco %d --detalle 2>/dev/null", RAIZ, ruta, h);
    if (!(buf = salida_de(orden))) {
        fprintf(inf, "  hueco %d: framedata.py no da detalle (¿no hay hueco %d?)\n", h, h);
        free(visto);
        return;
    }
    n = parte_tsv(buf, &filas, DCOLS, D_N, idx);
    for (i = 0; i < n; i++) {
        uint32_t f0 = (uint32_t)strtoul(dv(&filas[i], idx, D_FRAME), NULL, 10);
        const Cierre* x = busca(c, h, f0);
        int dif = 0;

        q->movs++;
        if (!x) {
            q->sin_par++;
            fprintf(inf, "  SIN PAR hueco %d frame %u acción %s (%s)\n", h, f0, dv(&filas[i], idx, D_ACCION), dv(&filas[i], idx, D_RES));
            continue;
        }
        visto[x - c->v] = 1;
        for (k = 0; k < D_N; k++) {
            valor_vfd(x, k, a, sizeof a);
            if (strcmp(a, dv(&filas[i], idx, k))) {
                if (!dif) fprintf(inf, "  DISTINTO hueco %d frame %u acción %d:", h, f0, x->m.accion);
                fprintf(inf, " %s py=%s vfd=%s;", DCOLS[k], dv(&filas[i], idx, k), a);
                dif = 1;
            }
        }
        if (dif) fputc('\n', inf);
        /* lo publicado sigue las mismas cifras: aturd solo si tocó, golpeo/bloqueado según el resultado */
        {
            const char* res = dv(&filas[i], idx, D_RES);
            int g = !strncmp(res, "golpe", 5) || !strncmp(res, "agarre", 6) || !strncmp(res, "dano", 4);
            int b = !strncmp(res, "bloqueo", 7);
            int toca = x->x.n_golpes > 0;

            if (strcmp(res, "cortada") && (x->m.golpeo != g || x->m.bloqueado != b || x->m.aturd != (toca ? x->x.g_aturd : NADA))) {
                q->api_mal++;
                fprintf(inf, "  API hueco %d frame %u: golpeo %d bloqueado %d aturd %d (res %s)\n", h, f0, x->m.golpeo, x->m.bloqueado,
                        x->m.aturd, res);
            }
        }
        if (!x->x.visible_al_cerrar) q->tapados++;
        if (dif) q->distintos++;
        else q->iguales++;
    }
    for (i = 0; i < c->n; i++)
        if (c->v[i].h == h && !visto[i]) {
            q->sobran++;
            fprintf(inf, "  SOBRA hueco %d frame %u acción %d\n", h, c->v[i].m.frame_ini, c->v[i].m.accion);
        }
    free(filas);
    free(buf);
    free(visto);
}

/* «/».join de los valores distintos (enteros), como join_vals de framedata.py */
static void junta(const int32_t* v, int n, char* o, size_t cap) {
    int32_t u[512];
    int nu = 0, i, j;
    size_t k = 0;

    for (i = 0; i < n; i++) {
        if (v[i] == NADA) continue;
        for (j = 0; j < nu && u[j] != v[i]; j++) {}
        if (j == nu && nu < 512) u[nu++] = v[i];
    }
    for (i = 1; i < nu; i++)
        for (j = i; j > 0 && u[j - 1] > u[j]; j--) {
            int32_t t = u[j];
            u[j] = u[j - 1], u[j - 1] = t;
        }
    if (!nu) {
        snprintf(o, cap, "-");
        return;
    }
    o[0] = '\0';
    for (i = 0; i < nu && k + 16 < cap; i++) k += (size_t)snprintf(o + k, cap - k, "%s%d", i ? "/" : "", u[i]);
}

static const char* const TCOLS[] = {"accion", "n_aire", "n_golpe", "n_bloqueo", "n_cortada", "arranque", "activos", "total", "recup",
                                     "primer_golpe", "ventaja_golpe", "derribo", "ventaja_bloqueo", "dano", "guardia_rival", "hitstun",
                                     "blockstun", "inact_golpe", "inact_bloqueo", "g_aturd"};
#define NTC ((int)(sizeof TCOLS / sizeof TCOLS[0]))

/* la tabla de framedata.py (varios volcados juntos, hueco 0) frente a la misma agregación de los cierres de visor_fd */
static void compara_tabla(char* const* rutas, int nr, const Cierres* c, Cuenta* q, FILE* inf) {
    char orden[8192], a[256];
    char* buf;
    Det* filas;
    int idx[NTC], n, i, k, j;
    size_t l;
    int32_t* v = (int32_t*)malloc(sizeof(int32_t) * ((size_t)c->n + 1));

    l = (size_t)snprintf(orden, sizeof orden, "python3 '%s/tools/framedata/framedata.py'", RAIZ);
    for (i = 0; i < nr; i++) l += (size_t)snprintf(orden + l, sizeof orden - l, " '%s'", rutas[i]);
    snprintf(orden + l, sizeof orden - l, " 2>/dev/null");
    if (!(buf = salida_de(orden))) {
        fprintf(inf, "  tabla: framedata.py falló\n");
        fallos++;
        free(v);
        return;
    }
    n = parte_tsv(buf, &filas, TCOLS, NTC, idx);
    for (i = 0; i < n; i++) {
        int32_t act = (int32_t)strtol(dv(&filas[i], idx, 0), NULL, 10);
        int dif = 0;

        for (k = 1; k < NTC; k++) {
            int nv = 0, cnt = 0, conteo = k <= 4;

            for (j = 0; j < c->n; j++) {
                const Cierre* x = &c->v[j];
                int r = x->x.resultado, hit = r == VFD_RES_GOLPE || r == VFD_RES_AGARRE || r == VFD_RES_DANO, blk = r == VFD_RES_BLOQUEO;
                int air = r == VFD_RES_AIRE, cort = r == VFD_RES_CORTADA;
                int32_t val = NADA;

                if (x->h != 0 || x->m.accion != act) continue;
                if (k == 4) { cnt += cort; continue; }
                if (cort) continue;
                if (k == 1) { cnt += air; continue; }
                if (k == 2) { cnt += hit; continue; }
                if (k == 3) { cnt += blk; continue; }
                switch (k) {   /* las columnas de table(): unas sobre todas, otras solo sobre golpe o bloqueo */
                case 5: val = x->m.arranque; break;
                case 6: val = x->m.activos; break;
                case 9: val = x->x.primer_golpe; break;
                case 10: val = hit ? x->m.ventaja : NADA; break;
                case 11: val = hit ? x->x.derribo : NADA; break;
                case 12: val = blk ? x->m.ventaja : NADA; break;
                case 13: val = hit ? x->m.dano : NADA; break;
                case 14: val = blk ? x->x.guardia_rival : NADA; break;
                case 15: val = hit ? x->x.hitstun : NADA; break;
                case 16: val = blk ? x->x.blockstun : NADA; break;
                case 17: val = hit ? x->x.inactivo : NADA; break;
                case 18: val = blk ? x->x.inactivo : NADA; break;
                case 19: val = x->x.g_aturd; break;
                default: break;
                }
                v[nv++] = val;
            }
            if (k == 7 || k == 8) {   /* total y recup: de las ejecuciones al aire si las hay; si no, de todas */
                int hay_aire = 0;

                for (j = 0; j < c->n; j++)
                    if (c->v[j].h == 0 && c->v[j].m.accion == act && c->v[j].x.resultado == VFD_RES_AIRE) hay_aire = 1;
                nv = 0;
                for (j = 0; j < c->n; j++) {
                    const Cierre* x = &c->v[j];

                    if (x->h != 0 || x->m.accion != act || x->x.resultado == VFD_RES_CORTADA) continue;
                    if (hay_aire && x->x.resultado != VFD_RES_AIRE) continue;
                    v[nv++] = k == 7 ? x->x.total : x->m.recuperacion;
                }
            }
            if (conteo) snprintf(a, sizeof a, "%d", cnt);
            else junta(v, nv, a, sizeof a);
            if (strcmp(a, dv(&filas[i], idx, k))) {
                if (!dif) fprintf(inf, "  TABLA DISTINTA acción %d:", act);
                fprintf(inf, " %s py=%s vfd=%s;", TCOLS[k], dv(&filas[i], idx, k), a);
                dif = 1;
            }
        }
        if (dif) fputc('\n', inf), q->distintos++;
        else q->iguales++;
        q->movs++;
    }
    free(filas);
    free(buf);
    free(v);
}

/* ---------------------------------------------------------------- comparaciones sobre volcados */

typedef struct Vistazo {   /* lo que visor_fd_ultimo() publica mientras pasa: nunca un campo final con en_curso = 0 a medias */
    long frames, incoherentes;
} Vistazo;

static int mira_publicado(VisorFd* s, const VisorFrame* f, void* ctx) {
    Vistazo* v = (Vistazo*)ctx;
    int h;

    (void)f;
    v->frames++;
    for (h = 0; h < VISOR_NSLOT; h++) {
        const VisorFdMov* m = visor_fd_ultimo(s, h);

        if (!m->valido) continue;
        if (!m->en_curso && m->activos == NADA) v->incoherentes++;   /* terminado: activos siempre sabido */
        if (m->ventaja != NADA && m->recuperacion == NADA && m->arranque != NADA) v->incoherentes++;  /* con ventaja, el total ya está */
    }
    return 0;
}

static int compara_volcados(char* const* rutas, int nr, const char* titulo, FILE* inf, Cuenta* tot) {
    Cierres c = {0};
    Cuenta qd = {0}, qt = {0};
    Vistazo vis = {0};
    int i, h, e0 = fallos;

    for (i = 0; i < nr; i++) {
        Cierres ci_ = {0};
        static const int huecos[] = {0, 1, 11};

        fprintf(inf, "%s: %s\n", titulo, rutas[i]);
        if (pasa_volcado(rutas[i], &ci_, mira_publicado, &vis) < 0) continue;
        for (h = 0; h < 3; h++) compara_detalle(rutas[i], huecos[h], &ci_, &qd, inf);
        for (h = 0; h < ci_.n; h++) al_cerrar(&c, ci_.v[h].h, &ci_.v[h].m, &ci_.v[h].x);
        free(ci_.v);
    }
    compara_tabla(rutas, nr, &c, &qt, inf);
    fprintf(inf, "%s: detalle %d ejecuciones (huecos 0, 1 y 11): %d iguales, %d distintas, %d sin par, %d de más, %d tapadas por otra "
                 "antes de cerrar, %d con lo publicado mal; tabla %d acciones: %d iguales, %d distintas; %ld frames, %ld vistazos "
                 "incoherentes\n",
            titulo, qd.movs, qd.iguales, qd.distintos, qd.sin_par, qd.sobran, qd.tapados, qd.api_mal, qt.movs, qt.iguales, qt.distintos,
            vis.frames, vis.incoherentes);
    printf("%s: detalle %d (iguales %d, distintas %d, sin par %d, de más %d, tapadas %d); tabla %d acciones (iguales %d, distintas %d)\n",
           titulo, qd.movs, qd.iguales, qd.distintos, qd.sin_par, qd.sobran, qd.tapados, qt.movs, qt.iguales, qt.distintos);
    OK(qd.distintos == 0 && qd.sin_par == 0 && qd.sobran == 0 && qd.api_mal == 0, "%s: el detalle no coincide (ver el informe)", titulo);
    OK(qt.distintos == 0, "%s: la tabla no coincide (ver el informe)", titulo);
    OK(vis.incoherentes == 0, "%s: %ld vistazos incoherentes", titulo, vis.incoherentes);
    if (tot) {
        tot->movs += qd.movs, tot->iguales += qd.iguales, tot->distintos += qd.distintos;
    }
    free(c.v);
    return fallos == e0;
}

/* ida y vuelta: los casos sintéticos escritos como fd.tsv, leídos otra vez, y framedata.py sobre ellos */
static void sinteticos_por_tsv(const char* dir, int con_python) {
    char ruta[1200];
    int k, i, h;
    static VisorFrame a, b;

    for (k = 0; k < (int)(sizeof CASOS / sizeof CASOS[0]); k++) {
        FILE* o;
        Lector r;
        Cierres c = {0};
        Cuenta q = {0};

        snprintf(ruta, sizeof ruta, "%s/sint_%s.fd.tsv", dir, CASOS[k].nombre);
        CASOS[k].monta();
        if (!(o = fopen(ruta, "w"))) {
            OK(0, "no se puede escribir %s", ruta);
            return;
        }
        esc_cabecera(o);
        for (i = 0; i < SN; i++) {
            s_frame(i, &a);
            for (h = 0; h < a.n; h++) esc_fila(o, &a, &a.l[h]);
        }
        fclose(o);
        /* el lector devuelve lo mismo */
        OK(lec_abre(&r, ruta), "no se puede leer %s", ruta);
        for (i = 0; i < SN && lec_frame(&r, &b); i++) {
            s_frame(i, &a);
            OK(a.frame == b.frame && a.n == b.n && a.escena == b.escena, "%s frame %d: cabecera distinta", CASOS[k].nombre, i);
            for (h = 0; h < a.n && h < b.n; h++) {
                VisorLuchador* la = &a.l[h];
                VisorLuchador* lb = &b.l[h];

                if (!la->n_cajas) la->cajas_nodo = 0;  /* el TSV escribe «-» con el nodo sin cajas: el lector no lo distingue */
                OK(!memcmp(la, lb, sizeof *la), "%s frame %d hueco %d: el lector no devuelve la misma fila", CASOS[k].nombre, i, la->hueco);
            }
        }
        OK(i == SN, "%s: el lector dio %d frames de %d", CASOS[k].nombre, i, SN);
        lec_cierra(&r);
        if (!con_python) continue;
        pasa_volcado(ruta, &c, NULL, NULL);
        compara_detalle(ruta, 0, &c, &q, stderr);
        OK(q.movs > 0 && q.distintos == 0 && q.sin_par == 0 && q.sobran == 0 && q.api_mal == 0,
           "sintético %s frente a framedata.py: %d ejecuciones, %d distintas, %d sin par, %d de más", CASOS[k].nombre, q.movs, q.distintos,
           q.sin_par, q.sobran);
        free(c.v);
    }
    printf("visor_fd: ida y vuelta por fd.tsv%s hecha (%d fallos hasta aquí)\n", con_python ? " y framedata.py" : "", fallos);
}

/* coste por frame de visor_fd_paso: lotes de 512 frames en memoria (un VisorFrame mide ~66 KB) y solo se cronometra visor_fd_paso */
static void coste(const char* ruta) {
    enum { LOTE = 512 };
    VisorFrame* fr = (VisorFrame*)malloc(LOTE * sizeof *fr);
    int rep;

    if (!fr) abort();
    for (rep = 0; rep < 3; rep++) {
        Lector r;
        VisorFd* s = visor_fd_nuevo();
        long n = 0, k, i, luch = 0;
        double ns = 0;

        if (!lec_abre(&r, ruta)) {
            OK(0, "no se puede leer %s", ruta);
            break;
        }
        for (;;) {
            struct timespec t0, t1;

            for (k = 0; k < LOTE && lec_frame(&r, &fr[k]); k++) luch += fr[k].n;
            if (!k) break;
            clock_gettime(CLOCK_MONOTONIC, &t0);
            for (i = 0; i < k; i++) visor_fd_paso(s, &fr[i]);
            clock_gettime(CLOCK_MONOTONIC, &t1);
            ns += (double)(t1.tv_sec - t0.tv_sec) * 1e9 + (double)(t1.tv_nsec - t0.tv_nsec);
            n += k;
        }
        lec_cierra(&r);
        visor_fd_libera(s);
        if (n) printf("visor_fd: coste %ld frames (%.1f luchadores por frame) en %.2f ms: %.0f ns por frame\n", n, (double)luch / (double)n,
                      ns / 1e6, ns / (double)n);
    }
    free(fr);
}

/* ---------------------------------------------------------------- frames reales (con la ISO) */

static int existe(const char* p) {
    struct stat st;

    return stat(p, &st) == 0;
}

static void raiz_del_repo(void) {
    const char* e = getenv("SCON4_RAIZ");
    const char* f = __FILE__;
    const char* fin = strstr(f, "/port/tests/test_visor_fd.c");

    if (e && *e) snprintf(RAIZ, sizeof RAIZ, "%s", e);
    else if (fin) snprintf(RAIZ, sizeof RAIZ, "%.*s", (int)(fin - f), f);
    else snprintf(RAIZ, sizeof RAIZ, "%s/..", ".");
}

/* RKO (24/10/26 21:35) — T7.11 (V3): el juego no aguanta UBSan (regla de T7.3: los tests que arrancan el juego no van en ese preset).
 * En vez de condicionar el add_test (como entrada_vivo, que no tiene parte sin juego), la prueba mira SCON4_UBSAN en el CMakeCache.txt
 * de su build y, si está encendido, salta solo la parte que arranca el juego. */
static int build_con_ubsan(const char* dir_build) {
    char ruta[1300], lin[512];
    FILE* f;
    int si = 0;

    snprintf(ruta, sizeof ruta, "%s/CMakeCache.txt", dir_build);
    if (!(f = fopen(ruta, "r"))) return 0;
    while (fgets(lin, sizeof lin, f))
        if (!strncmp(lin, "SCON4_UBSAN:", 12) && strstr(lin, "=ON")) si = 1;
    fclose(f);
    return si;
}

static int pasadas_reales(const char* dir, const char* bin) {
    static const char* const pas[] = {"golpe", "bloqueo", "aire", "golpe_sg4", "bloqueo_sg4", "aire_sg4"};
    char iso_g4[1200], iso_sg4[1200], orden[16384], *rutas[6], *rutas_sg4[3];
    const char* fr = getenv("VISOR_FD_FRAMES");
    int frames = fr ? atoi(fr) : 6200, n = 0, i, nsg4 = 0, rc;
    size_t l;
    FILE* inf;
    char ruta_inf[1200];

    snprintf(iso_g4, sizeof iso_g4, "%s/orig/G4NJDA/G4NJDA.iso", RAIZ);
    snprintf(iso_sg4, sizeof iso_sg4, "%s/orig/SG4JDA/SG4JDA.iso", RAIZ);
    if (!existe(iso_g4)) {
        printf("visor_fd: AVISO: sin la ISO (%s), salto la comparación con frames reales\n", iso_g4);
        return 1;
    }
    if (access(bin, X_OK) != 0) {
        printf("visor_fd: AVISO: no está %s, salto la comparación con frames reales\n", bin);
        return 1;
    }
    {
        char db[1200];
        const char* barra = strrchr(bin, '/');

        snprintf(db, sizeof db, "%.*s", barra ? (int)(barra - bin) : 1, barra ? bin : ".");
        if (build_con_ubsan(db)) {
            printf("visor_fd: AVISO: build con UBSan (SCON4_UBSAN=ON), el juego no lo aguanta: salto la comparación con frames reales\n");
            return 1;
        }
    }
    /* las pasadas cortas, 3 a la vez, con run_fd.sh (padgen + volcado + tablas) y el scon4-core de esta build */
    l = (size_t)snprintf(orden, sizeof orden, "cd '%s' && (", RAIZ);
    for (i = 0; i < 6; i++) {
        int sg4 = i >= 3;

        if (sg4 && !existe(iso_sg4)) continue;
        l += (size_t)snprintf(orden + l, sizeof orden - l,
                              "BIN='%s' ISO=%s '%s/tools/framedata/run_fd.sh' '%s/tools/pad/fd_%s.pad' '%s/%s' %d > '%s/%s.run' 2>&1 & ",
                              bin, sg4 ? "SG4JDA" : "G4NJDA", RAIZ, RAIZ, pas[i], dir, pas[i], frames, dir, pas[i]);
        if (i == 2) l += (size_t)snprintf(orden + l, sizeof orden - l, "wait; ");
    }
    snprintf(orden + l, sizeof orden - l, "wait)");
    printf("visor_fd: genero las pasadas cortas (%d frames) en %s\n", frames, dir);
    fflush(stdout);
    rc = system(orden);
    OK(rc == 0, "las pasadas reales fallaron (rc %d)", rc);
    for (i = 0; i < 6; i++) {
        char* p = (char*)malloc(1200);

        snprintf(p, 1200, "%s/%s.fd.tsv", dir, pas[i]);
        if (!existe(p)) {
            if (i < 3) OK(0, "no se generó %s", p);
            free(p);
            continue;
        }
        if (i < 3) rutas[n++] = p;
        else rutas_sg4[nsg4++] = p;
    }
    snprintf(ruta_inf, sizeof ruta_inf, "%s/comparacion.txt", dir);
    inf = fopen(ruta_inf, "w");
    if (!inf) inf = stderr;
    if (n) compara_volcados(rutas, n, "G4NJDA", inf, NULL);
    if (nsg4) compara_volcados(rutas_sg4, nsg4, "SG4JDA", inf, NULL);
    else printf("visor_fd: AVISO: sin la ISO de SCON4, solo G4NJDA\n");
    if (n) coste(rutas[0]);
    if (inf != stderr) fclose(inf);
    printf("visor_fd: comparación en %s\n", ruta_inf);
    for (i = 0; i < n; i++) free(rutas[i]);
    for (i = 0; i < nsg4; i++) free(rutas_sg4[i]);
    return 1;
}

/* lo que publica visor_fd_ultimo() en cada frame del volcado (el formato del envoltorio de la build privada de T7.11 V3, que hace lo
 * mismo en vivo con visor_leer): las dos salidas tienen que ser idénticas */
static int publica_frame(VisorFd* s, const VisorFrame* f, void* ctx) {
    FILE* o = (FILE*)ctx;
    int h;

    for (h = 0; h < VISOR_NSLOT; h++) {
        const VisorFdMov* m = visor_fd_ultimo(s, h);

        if (!m->valido) continue;
        fprintf(o, "%u\t%d\t%u\t%d\t%d\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", f->frame, h, m->frame_ini, m->accion, m->en_curso, m->nota,
                m->arranque, m->activos, m->recuperacion, m->ventaja, m->golpeo, m->bloqueado, m->dano, m->aturd);
    }
    return 0;
}

int main(int argc, char** argv) {
    char dir[1024], bin[1200];
    int con_python;

    if (argc < 2) {
        fprintf(stderr, "uso: test_visor_fd DIR [--tsv A.fd.tsv …] [--coste A.fd.tsv]\n");
        return 2;
    }
    snprintf(dir, sizeof dir, "%s", argv[1]);
    if (mkdir(dir, 0755) != 0 && errno != EEXIST) {
        perror(dir);
        return 2;
    }
    raiz_del_repo();
    if (argc >= 3 && !strcmp(argv[2], "--coste")) {
        coste(argv[3]);
        return fallos ? 1 : 0;
    }
    if (argc >= 5 && !strcmp(argv[2], "--publicado")) {
        Cierres c = {0};
        FILE* o = fopen(argv[4], "w");

        if (!o) return 2;
        pasa_volcado(argv[3], &c, publica_frame, o);
        fclose(o);
        free(c.v);
        return fallos ? 1 : 0;
    }
    if (argc >= 3 && !strcmp(argv[2], "--tsv")) {
        char ruta_inf[1200];
        FILE* inf;

        snprintf(ruta_inf, sizeof ruta_inf, "%s/comparacion_tsv.txt", dir);
        inf = fopen(ruta_inf, "w");
        compara_volcados(argv + 3, argc - 3, "volcados", inf ? inf : stderr, NULL);
        if (inf) fclose(inf);
        printf("visor_fd: comparación en %s\n", ruta_inf);
        return fallos ? 1 : 0;
    }
    pruebas_sinteticas();
    con_python = system("python3 -c 'pass' > /dev/null 2>&1") == 0;
    if (!con_python) printf("visor_fd: AVISO: sin python3, no comparo con framedata.py\n");
    sinteticos_por_tsv(dir, con_python);
    {
        const char* barra = strrchr(dir, '/');

        snprintf(bin, sizeof bin, "%.*s/scon4-core", barra ? (int)(barra - dir) : 1, barra ? dir : ".");
    }
    if (con_python) pasadas_reales(dir, bin);
    if (fallos) fprintf(stderr, "test_visor_fd: %d fallos\n", fallos);
    else puts("test_visor_fd: OK");
    return fallos ? 1 : 0;
}
