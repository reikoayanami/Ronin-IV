/* RKO (27/11/26 16:41) — T9.8 (B): gxtrad_flujo, la red del corte de T9.8 (gxestado fuera de gxtrad): pasa capturas .dff del juego por
 * gxtrad, sin aurora ni ventana, en varios modos, y escribe por cada unidad (el estado inicial, cada frame dibujado o analizado y
 * cada reemisión del rollback) el hash del flujo que sale por el sumidero (los bytes que vería aurora), el de las llamadas (bytes
 * de cada gxtrad_frame, su código y fin_frame: así también cuenta CUÁNDO se vacía el búfer) y el del estado serializable (GXES de
 * estado_gx.h, los 9400 bytes). Dos builds (HEAD y la del corte) tienen que dar el MISMO fichero, línea a línea.
 *
 *   gxtrad_flujo [--modos m1,m2…] [--volcar DIR] [--medir R] FICHERO.dff…   (o --lista FICH: una ruta por línea)
 *
 * Los punteros que gxtrad manda a aurora (bases de arrays, texturas, TLUT, claves de las copias) son del host: la RAM del reproductor
 * va en una dirección FIJA (FLUJO_RAM, mmap MAP_FIXED_NOREPLACE) para que el flujo no dependa de dónde caiga malloc (en el port, la
 * RAM de consola está en GMEM_HOST_BASE, también fija). Los vértices reescritos del 16:9 (vbuf) salen en línea, no por puntero.
 *
 * Modos (como dffview --entero salvo «trozos»; gxtrad_ancho y gxtrad_marcador antes de cada frame, como ventana_aurora.cpp):
 *   normal     4:3, frame entero (actualizaciones de golpe), los prólogos (DFF_BP52_PROLOGO) cortados en sus frames del juego
 *   trozos     el frame por trozos entre actualizaciones (dff_repro_trozo, texturas al empezar el frame): gxtrad_frame por trozo
 *   a169       16:9 (EFB físico 853×480: k = 640/480 · 480/853)
 *   a1610      16:10 (768×480)
 *   marcador   16:9 con el marcador estirado
 *   exactos    arrays_exactos = 1 (LOAD_ARRAYBASE sin redondear)
 *   alterna    16:9 encendido y apagado cada 7 frames y el marcador cada 5 (las reemisiones al cambiar)
 *   rollback   como T7.19: cada 10 frames guarda el GXES en N (bytes), dibuja N+1..N+3 («spec»), carga los bytes (en el mismo
 *              traductor o, una vez sí y otra no, en uno NUEVO), analiza N+1..N+3 (gxtrad_analizar, con la RAM de cada uno),
 *              estado_gx_restaurar y sigue dibujando en N+4
 *   rollback169  rollback con el 16:9 y el marcador estirado
 * El estado inicial (unidad «ini», f = -1) va como en dffview: gxtrad_restaurar con el registro grabado y gxtrad_frame con la FIFO de
 * dff_estado_fifo(DFF_ESTADO_TLUT).
 *
 * Salida (stdout, TSV): modo · dff · unidad (ini, dib, spec, anal, rest) · frame · llamadas · bytes · hash del flujo · hash de las
 * llamadas · hash del GXES (FNV-1a de 64 bits); y por (modo, dff) una línea «total». --volcar DIR: además, el flujo crudo de cada
 * (modo, dff) en DIR/<modo>__<n>.bin (n = orden en la lista; para buscar el primer byte distinto). --medir R: no hashea; R pasadas
 * del modo normal por fichero y, por pasada, µs de gxtrad_frame por frame (sin el inicial) y la mediana.
 * Sale 77 si no hay ningún .dff (son datos del juego: no se versionan). No es un ctest. */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>

#include "dff.h"
#include "estado_gx.h"
#include "gxdec.h"
#include "gxtrad.h"

/* lo que la red lee de dentro de GxTrad (por si el corte lo mueve: se cambia aquí o con -D, sin tocar lo demás). Con gxestado.h (el
 * corte de A, propuesta del 27/11/26 16:41 en build/t98/AVISOS.md): el registro y fin_frame en t->es y estado_gx_tomar/poner sobre
 * &t->es; sin él (HEAD 8256192), en el GxTrad. La misma fuente compila en las dos copias. */
#if defined(__has_include)
#if __has_include("gxestado.h")
#define FLUJO_CON_GXESTADO 1
#endif
#endif
#ifdef FLUJO_CON_GXESTADO
#ifndef FLUJO_DEC
#define FLUJO_DEC(t) ((t)->es.dec)
#endif
#ifndef FLUJO_FIN
#define FLUJO_FIN(t) ((t)->es.fin_frame)
#endif
#ifndef FLUJO_EST
#define FLUJO_EST(t) (&(t)->es)
#endif
#endif
#ifndef FLUJO_EST
#define FLUJO_EST(t) (t)
#endif
#ifndef FLUJO_DEC
#define FLUJO_DEC(t) ((t)->dec)
#endif
#ifndef FLUJO_EXACTOS
#define FLUJO_EXACTOS(t) ((t)->arrays_exactos)
#endif
#ifndef FLUJO_FIN
#define FLUJO_FIN(t) ((t)->fin_frame)
#endif

#define FLUJO_RAM ((uintptr_t)0x5c0000000000ull)
#define FLUJO_RAM_TAM ((size_t)DFF_RAM_TAM + DFF_TMEM_TAM)

typedef struct Modo {
    const char* nombre;
    int trozos, ancho, marcador, exactos, alterna, rollback;
    float k;
} Modo;

#define K169 (640.0f / 480.0f * 480.0f / 853.0f)
#define K1610 (640.0f / 480.0f * 480.0f / 768.0f)
static const Modo MODOS[] = {
    {"normal", 0, 0, 0, 0, 0, 0, 1.0f},      {"trozos", 1, 0, 0, 0, 0, 0, 1.0f},  {"a169", 0, 1, 0, 0, 0, 0, K169},
    {"a1610", 0, 1, 0, 0, 0, 0, K1610},      {"marcador", 0, 1, 1, 0, 0, 0, K169}, {"exactos", 0, 0, 0, 1, 0, 0, 1.0f},
    {"alterna", 0, 1, 1, 0, 1, 0, K169},     {"rollback", 0, 0, 0, 0, 0, 1, 1.0f}, {"rollback169", 0, 1, 1, 0, 0, 1, K169},
};
#define NMODOS (sizeof MODOS / sizeof MODOS[0])
#define RB_PERIODO 10u
#define RB_K 3u

/* ---- hashes ---- */
#define FNV0 0xcbf29ce484222325ull
static uint64_t fnv(uint64_t h, const void* p, size_t n) {
    const uint8_t* b = (const uint8_t*)p;
    size_t i;
    for (i = 0; i < n; i++) h = (h ^ b[i]) * 0x100000001b3ull;
    return h;
}
static uint64_t fnv32(uint64_t h, uint32_t v) {
    uint8_t b[4];
    b[0] = (uint8_t)(v >> 24), b[1] = (uint8_t)(v >> 16), b[2] = (uint8_t)(v >> 8), b[3] = (uint8_t)v;
    return fnv(h, b, 4);
}

/* la unidad en curso: lo que sale por el sumidero */
static struct {
    uint64_t h, hl, bytes, bytes_llamada;
    uint32_t llamadas;
    int sin_hash; /* --medir */
    FILE* volcado;
} U;
static uint64_t g_total_bytes, g_total_h; /* por (modo, dff) */

static void sumidero(void* ud, const void* datos, uint32_t len) {
    (void)ud;
    U.bytes += len, U.bytes_llamada += len;
    if (U.sin_hash) return;
    U.h = fnv(U.h, datos, len);
    if (U.volcado != NULL) fwrite(datos, 1, len, U.volcado);
}

static void unidad_empezar(void) {
    U.h = FNV0, U.hl = FNV0, U.bytes = 0, U.bytes_llamada = 0, U.llamadas = 0;
}

static int g_ultimo_rc;
/* una llamada a gxtrad_frame / analizar / restaurar ya hecha: sus bytes, su código y fin_frame */
static void llamada(const GxTrad* t, int rc) {
    U.hl = fnv32(U.hl, (uint32_t)U.bytes_llamada);
    U.hl = fnv32(U.hl, (uint32_t)rc);
    U.hl = fnv32(U.hl, FLUJO_FIN(t));
    U.bytes_llamada = 0, U.llamadas++;
    if (rc != GXDEC_OK) g_ultimo_rc = rc;
}

static uint64_t hash_gxes(const GxTrad* t) {
    static uint8_t buf[ESTADO_GX_TAM];
    EstadoGx e;
    uint32_t n;
    memset(&e, 0, sizeof e);
    estado_gx_tomar(FLUJO_EST(t), &e);
    n = estado_gx_guardar(&e, buf, sizeof buf);
    return fnv(FNV0, buf, n);
}

static void unidad_escribir(const Modo* m, const char* dff, const char* tipo, long f, const GxTrad* t) {
    const uint64_t hg = hash_gxes(t);
    g_total_bytes += U.bytes;
    g_total_h = fnv(g_total_h, &U.h, sizeof U.h);
    g_total_h = fnv(g_total_h, &U.hl, sizeof U.hl);
    g_total_h = fnv(g_total_h, &hg, sizeof hg);
    printf("%s\t%s\t%s\t%ld\t%u\t%llu\t%016llx\t%016llx\t%016llx\n", m->nombre, dff, tipo, f, U.llamadas, (unsigned long long)U.bytes,
           (unsigned long long)U.h, (unsigned long long)U.hl, (unsigned long long)hg);
}

/* ---- prólogos: cortes en los BP 0x52 con DFF_BP52_PROLOGO (como prologo_visitar de dffview.cpp) ---- */
typedef struct Cortes {
    uint32_t n, cap, *pos;
} Cortes;
static int prologo_visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    Cortes* k = (Cortes*)ud;
    (void)r;
    if (c->tipo == GXDEC_BP && c->prof == 0 && c->reg == 0x52 && (c->valor & DFF_BP52_PROLOGO) && c->len == 5) {
        if (k->n == k->cap) {
            uint32_t* nb = (uint32_t*)realloc(k->pos, (k->cap ? 2u * k->cap : 16u) * sizeof *nb);
            if (nb == NULL) return 0;
            k->pos = nb, k->cap = k->cap ? 2u * k->cap : 16u;
        }
        k->pos[k->n++] = c->pos;
    }
    return 0;
}
static void cortes_de(const GxTrad* t, const DffFrame* fr, Cortes* k) {
    static GxDec tmp;
    k->n = 0;
    tmp = FLUJO_DEC(t);
    gxdec_run(&tmp, fr->fifo, fr->fifo_tam, prologo_visitar, k);
}

/* ---- tiempo ---- */
static int64_t reloj_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
}
static int64_t g_ns_trad;
#ifdef FLUJO_UV
static uint64_t g_uv, g_uv_no, g_estirados;
#endif

static int trad(GxTrad* t, const uint8_t* p, uint32_t n, const GxMemView* mem, int analizar) {
    const int64_t t0 = reloj_ns();
    const int rc = analizar ? gxtrad_analizar(t, p, n, mem) : gxtrad_frame(t, p, n, mem);
    g_ns_trad += reloj_ns() - t0;
#ifdef FLUJO_UV /* diagnóstico de la cobertura (no va en la salida): dibujos que leen la copia de pantalla con el 16:9 */
    if (!analizar) g_uv += t->st.ancho_uv, g_uv_no += t->st.ancho_uv_no, g_estirados += t->st.ancho_estirados;
#endif
    llamada(t, rc);
    return rc;
}

/* un frame del .dff por gxtrad (dibujado o analizado), como reproducir() de dffview (--entero o por trozos) */
static void frame(const Modo* m, GxTrad* t, DffRepro* rp, const Dff* d, uint32_t f, int analizar, Cortes* k) {
    const DffFrame* fr = &d->frames[f];
    const uint8_t* p;
    uint32_t n, i, ini = 0;
    if (m->trozos && !analizar) {
        dff_repro_frame(rp, f);
        while (dff_repro_trozo(rp, &p, &n)) trad(t, p, n, &rp->mem, 0);
        return;
    }
    cortes_de(t, fr, k);
    if (k->n == 0) {
        dff_repro_frame_entero(rp, f, &p, &n);
        trad(t, p, n, &rp->mem, analizar);
        return;
    }
    {
        const int ta = rp->texturas_antes;
        rp->texturas_antes = 0;
        dff_repro_frame(rp, f);
        for (i = 0; i < k->n; i++) {
            dff_repro_hasta(rp, k->pos[i]);
            trad(t, fr->fifo + ini, k->pos[i] - ini, &rp->mem, analizar);
            ini = k->pos[i] + 5u;
        }
        dff_repro_hasta(rp, fr->fifo_tam);
        rp->texturas_antes = ta;
        trad(t, fr->fifo + ini, fr->fifo_tam - ini, &rp->mem, analizar);
    }
}

static void poner_ancho(const Modo* m, GxTrad* t, uint32_t f) {
    int a = m->ancho, mk = m->marcador;
    if (m->alterna) a = (f / 7u) % 2u == 0u, mk = (f / 5u) % 2u == 1u;
    if (m->ancho || m->alterna) {
        gxtrad_ancho(t, a, m->k);
        gxtrad_marcador(t, mk);
    }
}

static uint8_t* g_ram;

/* un (modo, dff). Devuelve 0 si fue bien. */
static int pasar(const Modo* m, const char* ruta, const Dff* d, const char* volcar, unsigned idx) {
    static GxTrad t;
    static GxRegFile ref;
    static uint8_t gxes[ESTADO_GX_TAM];
    DffRepro rp;
    Cortes k = {0, 0, NULL};
    uint32_t f, n_est, rb = 0;
    uint8_t* est;
    long guardado = -1;

    if (dff_repro_iniciar(&rp, d, 1) != DFF_OK) return 1;
    /* la RAM a la dirección fija (ver la cabecera) */
    memcpy(g_ram, rp.ram, FLUJO_RAM_TAM);
    free(rp.ram);
    rp.ram = g_ram, rp.mem.base = g_ram;
    rp.texturas_antes = 1; /* como dffview (dff.h, texturas_antes): solo cuenta por trozos */

    if (volcar != NULL && !U.sin_hash) {
        char nombre[1024];
        snprintf(nombre, sizeof nombre, "%s/%s__%u.bin", volcar, m->nombre, idx);
        U.volcado = fopen(nombre, "wb");
        if (U.volcado == NULL) fprintf(stderr, "gxtrad_flujo: no puedo escribir %s\n", nombre);
    }
    g_total_bytes = 0, g_total_h = FNV0, g_ultimo_rc = 0;
    gxtrad_iniciar(&t, sumidero, NULL);
    if (m->exactos) FLUJO_EXACTOS(&t) = 1;

    /* estado inicial (como preparar_inicio + emitir_inicio de dffview) */
    unidad_empezar();
    n_est = dff_estado_fifo(d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_est ? n_est : 1u);
    if (est == NULL) return 1;
    dff_estado_fifo(d, DFF_ESTADO_TLUT, est, n_est);
    dff_estado_regfile(d, &ref);
    poner_ancho(m, &t, 0);
    gxtrad_restaurar(&t, &ref);
    llamada(&t, 0);
    trad(&t, est, n_est, &rp.mem, 0);
    free(est);
    if (!U.sin_hash) unidad_escribir(m, ruta, "ini", -1, &t);
    g_ns_trad = 0;

    for (f = 0; f < d->n_frames; f++) {
        const int spec = m->rollback && guardado >= 0 && (long)f > guardado;
        poner_ancho(m, &t, f);
        unidad_empezar();
        frame(m, &t, &rp, d, f, 0, &k);
        if (!U.sin_hash) unidad_escribir(m, ruta, spec ? "spec" : "dib", (long)f, &t);
        if (!m->rollback) continue;
        if (guardado < 0 && f % RB_PERIODO == 4u && f + RB_K < d->n_frames) { /* guardar en N = f */
            EstadoGx e;
            estado_gx_tomar(FLUJO_EST(&t), &e);
            estado_gx_guardar(&e, gxes, sizeof gxes);
            guardado = (long)f;
        } else if (guardado >= 0 && (long)f == guardado + (long)RB_K) { /* rollback a N y resimular N+1..N+K */
            EstadoGx e, e2;
            uint32_t g;
            if (estado_gx_cargar(&e, gxes, sizeof gxes) != ESTADO_GX_OK) {
                fprintf(stderr, "gxtrad_flujo: %s: el GXES guardado no carga\n", ruta);
                return 1;
            }
            if (rb++ % 2u == 1u) { /* traductor NUEVO (como SCON4_VENTANA_ESTADO_PRUEBA) */
                gxtrad_cerrar(&t);
                gxtrad_iniciar(&t, sumidero, NULL);
            }
            estado_gx_poner(FLUJO_EST(&t), &e);
            for (g = (uint32_t)guardado + 1u; g <= f; g++) {
                poner_ancho(m, &t, g);
                unidad_empezar();
                frame(m, &t, &rp, d, g, 1, &k);
                if (!U.sin_hash) unidad_escribir(m, ruta, "anal", (long)g, &t);
            }
            unidad_empezar();
            estado_gx_tomar(FLUJO_EST(&t), &e2);
            estado_gx_restaurar(&t, &e2, &rp.mem);
            llamada(&t, 0);
            if (!U.sin_hash) unidad_escribir(m, ruta, "rest", (long)f, &t);
            guardado = -1;
        }
    }
    if (!U.sin_hash)
        printf("%s\t%s\ttotal\t%u\t%d\t%llu\t%016llx\t-\t-\n", m->nombre, ruta, d->n_frames, g_ultimo_rc,
               (unsigned long long)g_total_bytes, (unsigned long long)g_total_h);
#ifdef FLUJO_UV
    fprintf(stderr, "uv\t%s\t%s\t%llu\t%llu\t%llu\n", m->nombre, ruta, (unsigned long long)g_uv, (unsigned long long)g_uv_no,
            (unsigned long long)g_estirados);
    g_uv = g_uv_no = g_estirados = 0;
#endif
    gxtrad_cerrar(&t);
    if (U.volcado != NULL) fclose(U.volcado), U.volcado = NULL;
    free(k.pos);
    rp.ram = NULL; /* es g_ram: no la libera dff_repro_cerrar */
    dff_repro_cerrar(&rp);
    fflush(stdout);
    return 0;
}

static int cmp_i64(const void* a, const void* b) {
    const int64_t x = *(const int64_t*)a, y = *(const int64_t*)b;
    return x < y ? -1 : x > y;
}

int main(int argc, char** argv) {
    static Dff d;
    const char* volcar = NULL;
    char** rutas = NULL;
    unsigned n_rutas = 0, cap = 0, i, j, usar[NMODOS], n_usar = 0, medir = 0, abiertos = 0;
    int a, fallos = 0;
    void* mp;

    for (i = 0; i < NMODOS; i++) usar[n_usar++] = i;
    for (a = 1; a < argc; a++) {
        const char* r = NULL;
        if (strcmp(argv[a], "--modos") == 0 && a + 1 < argc) {
            char* s = argv[++a];
            n_usar = 0;
            for (char* tok = strtok(s, ","); tok != NULL; tok = strtok(NULL, ",")) {
                for (i = 0; i < NMODOS && strcmp(MODOS[i].nombre, tok) != 0; i++) {}
                if (i == NMODOS) {
                    fprintf(stderr, "gxtrad_flujo: modo desconocido %s\n", tok);
                    return 2;
                }
                usar[n_usar++] = i;
            }
        } else if (strcmp(argv[a], "--volcar") == 0 && a + 1 < argc) {
            volcar = argv[++a];
        } else if (strcmp(argv[a], "--medir") == 0 && a + 1 < argc) {
            medir = (unsigned)atoi(argv[++a]);
        } else if (strcmp(argv[a], "--lista") == 0 && a + 1 < argc) {
            FILE* l = fopen(argv[++a], "r");
            char linea[4096];
            if (l == NULL) {
                fprintf(stderr, "gxtrad_flujo: no puedo leer %s\n", argv[a]);
                return 2;
            }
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
            fprintf(stderr, "uso: %s [--modos m1,m2…] [--volcar DIR] [--medir R] [--lista FICH] FICHERO.dff…\n", argv[0]);
            return 2;
        } else {
            r = argv[a];
        }
        if (r != NULL) {
            if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
            rutas[n_rutas++] = (char*)r;
        }
    }
    mp = mmap((void*)FLUJO_RAM, FLUJO_RAM_TAM, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (mp == MAP_FAILED || mp != (void*)FLUJO_RAM) {
        fprintf(stderr, "gxtrad_flujo: no puedo poner la RAM en 0x%llx\n", (unsigned long long)FLUJO_RAM);
        return 1;
    }
    g_ram = (uint8_t*)mp;
    if (medir) U.sin_hash = 1;
    else printf("#modo\tdff\tunidad\tframe\tllamadas\tbytes\thash_flujo\thash_llamadas\thash_gxes\n");
    for (i = 0; i < n_rutas; i++) {
        int rc = dff_abrir(&d, rutas[i]);
        if (rc != DFF_OK) {
            fprintf(stderr, "gxtrad_flujo: %s: %s\n", rutas[i], d.error);
            fallos++;
            continue;
        }
        abiertos++;
        if (medir) {
            int64_t us[64];
            unsigned r, nr = medir > 64 ? 64 : medir;
            for (r = 0; r < nr; r++) {
                if (pasar(&MODOS[0], rutas[i], &d, NULL, i) != 0) fallos++;
                us[r] = d.n_frames ? g_ns_trad / (int64_t)d.n_frames : 0; /* ns por frame */
            }
            printf("medir\t%s\t%u frames", rutas[i], d.n_frames);
            for (r = 0; r < nr; r++) printf("\t%.1f", us[r] / 1e3);
            qsort(us, nr, sizeof us[0], cmp_i64);
            printf("\tmediana\t%.1f\n", us[nr / 2] / 1e3);
            fflush(stdout);
        } else {
            for (j = 0; j < n_usar; j++)
                if (pasar(&MODOS[usar[j]], rutas[i], &d, volcar, i) != 0) fallos++;
        }
        dff_cerrar(&d);
    }
    if (abiertos == 0) {
        fprintf(stderr, "gxtrad_flujo: ningún .dff (son datos del juego: no se versionan)\n");
        return 77;
    }
    return fallos ? 1 : 0;
}
