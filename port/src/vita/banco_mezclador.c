/* RKO (24/11/26 09:29) — T8.25 (B): EL PASE M DE scon4-banco: el mezclador del host (port/src/audio) sobre una grabación del hilo de audio hecha en el PC
 * (SCON4_AUDIO_GRABAR, formato MXG1 de audio/grabacion.h), sin la simulación, sin SDL y sin WAV. Contrato en banco_ext.h.
 *
 * Reproduce en orden lo que consumió el hilo de audio del port (las fotos de la música por render.c, las de la DSP y las escrituras en la
 * ARAM por efectos.c, los bloques de la AI) con las mismas llamadas que salida.c sin SDL: lo que sale es EL MISMO PCM que el WAV de la
 * ejecución grabada (música + efectos a 48 043 Hz), y se resume con un FNV-1a de 64 bits (bit a bit igual en x86-64, i686 y ARM; si no,
 * es un hallazgo). Mide con el reloj del host, POR TIC (cada foto de la DSP = 5 ms de sonido): la lista (A), las voces (B: ADPCM, SRC de
 * 4 taps, envolvente, filtro y mezcla), los auxiliares (reverb HI y eco), la salida final de la DSP y el 2 → 3 (efectos.h, AuFxMedida),
 * y, repartido en el tic en que cae, la música (render.c: la ISO, el ADP del DTK y su remuestreo), la mezcla final (au_fx_mezclar), las
 * escrituras en la ARAM del host y los bloques de la AI. Lo que no es del mezclador (leer y descomprimir la grabación, el hash, los
 * ficheros) queda fuera de la medida.
 *
 * escenarios.txt: «nombre iso tics M [opciones]» (tics = fotos de la DSP como mucho; 0 = toda la grabación). Opciones, separadas por espacios:
 *   g=RUTA           la grabación (relativa a la carpeta de datos; por defecto mxg/<nombre>.mxg)
 *   ref=HEX          el hash esperado (16 cifras): 0 = igual, 1 = distinto
 *   aux=0            sin la reverb ni el eco (SCON4_AUDIO_AUX=0)        } variantes reducidas, SOLO del host (efectos.h):
 *   voces=N          como mucho N voces mezcladas, por volumen          } cambian lo que suena (y el hash),
 *   src=lineal       el remuestreo de cada voz, lineal (no 4 taps)      } nunca la simulación
 *   remuestreo=lineal el 2 → 3 de los efectos, lineal (SCON4_AUDIO_REMUESTREO=lineal)
 *   fz=0|1           el modo «flush to zero» de la FPU durante el pase (ARM: FPSCR.FZ; x86: MXCSR.FTZ+DAZ, para imitar la Vita en el PC);
 *                    sin la opción, el que haya (sale en el resumen)
 *   fases=0          sin el desglose por fases (sin AuFxMedida: solo el total de cada llamada; para ver lo que cuesta medir, que en la
 *                    Vita es una llamada al sistema por lectura del reloj, ≈ 12 por tic)
 *   musica=0         sin la música (como SCON4_AUDIO_MUSICA=0: la salida es solo de efectos; se sigue leyendo y decodificando)
 *   pcm=1            además, <base>.pcm: el PCM de salida (s16 LE estéreo a 48 043 Hz; para comparar variantes en el PC)
 *   salto=0..5       RKO (06/12/26 17:37) — T9.14 (B): el salto de la reverb/eco sin envíos (audio/mx_aux.h): 0 sin, 1 con (el de por defecto si
 *                    no hay SCON4_AUDIO_AUX_SALTO), 2 con y con la sombra (compara el estado entero tras cada callback: línea «salto»), 3 mutante,
 *                    4 y 5 mutantes de la cola (saltan antes de que llegue a cero; los tres con la sombra)
 *   RKO (06/12/26 17:39) — T9.14 (A): EL PASE «ESCUCHA» (apagado si no se pide; los pases M de antes, igual):
 *   audio=1          la grabación se reproduce EN TIEMPO REAL por el camino de verdad: el bucle entero corre en un hilo propio (plat_hilo_crear,
 *                    trampolín por hilo) en el núcleo mezn, al ritmo del reloj (no mezcla más de colchon muestras por delante de la hora de pared
 *                    a 48 043 Hz) y el PCM va al dispositivo propio de la salida (audio/salida_disp.h: anillo → deriva → remuestreo 48 043 → 48 000
 *                    → sceAudioOut MAIN; en el PC, el dispositivo nulo, que solo lleva el reloj). El hash sigue siendo el del PCM mezclado (= el del
 *                    PC con las mismas opciones). Línea «escucha» en el .mezclador.txt: faltas, recortes, latencia, razón, coste del bloque
 *   mezn=0|1|2|3     el núcleo del hilo del mezclador y del dispositivo (por defecto 1; el 3 solo con CapUnlocker)
 *   colchon=N        el objetivo del anillo en muestras de 48 043 Hz (por defecto 2400 ≈ 50 ms, el de SDL)
 *   reducido=1       «sonido reducido» = aux=0 src=lineal remuestreo=lineal (lo de SCON4_AUDIO_REDUCIDO)
 * Salida (no <base>.resumen.txt: ese es de banco.c): <base>.mezclador.txt (coste por tic con p50/p95/p99/máx por fase, por número de voces, la música por frame, el hash) y
 * <base>.tiempos.tsv (una fila por tic, en ns; en la Vita el reloj es de µs). */
#include <stdarg.h>
#include <stdatomic.h> /* T9.14 (A, 18:22): el hilo lector */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio/efectos.h"
#include "audio/grabacion.h"
#include "audio/iso.h"
#include "audio/mx_aux.h"
#include "audio/render.h"
#include "audio/salida.h"      /* T9.14 (A, 18:38): au_volumen (vol=N) */
#include "audio/salida_disp.h" /* RKO (06/12/26 17:39) — T9.14 (A): el pase «escucha» */
#include "banco_ext.h"
#include "plataforma.h"
#ifdef __vita__
#include <psp2/kernel/threadmgr.h> /* T9.14 (A): sceKernelDelayThread */
#endif

#if defined(__x86_64__) || defined(__i386__)
#include <xmmintrin.h>
#endif
#ifndef __vita__
#include <time.h>
#endif

/* ---------------------------------------------------------------------------------------------------------------- reloj ---- */
static uint64_t reloj_ns(void) {
#ifdef __vita__
    return plat_us() * 1000u; /* sceKernelGetProcessTimeWide: µs */
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000u + (uint64_t)ts.tv_nsec;
#endif
}

/* ------------------------------------------------------------------------------------------------------- la FPU (fz=) ---- */
static unsigned fp_leer(void) {
#if defined(__x86_64__) || defined(__i386__)
    return _mm_getcsr();
#elif defined(__arm__)
    unsigned x;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(x));
    return x;
#else
    return 0;
#endif
}
static void fp_poner(unsigned x) {
#if defined(__x86_64__) || defined(__i386__)
    _mm_setcsr(x);
#elif defined(__arm__)
    __asm__ volatile("vmsr fpscr, %0" : : "r"(x));
#else
    (void)x;
#endif
}
static unsigned fp_con_fz(unsigned x, int fz) {
#if defined(__x86_64__) || defined(__i386__)
    return fz ? x | 0x8040u : x & ~0x8040u;
#elif defined(__arm__)
    return fz ? x | (1u << 24) : x & ~(1u << 24);
#else
    (void)fz;
    return x;
#endif
}
static int fp_fz(unsigned x) {
#if defined(__x86_64__) || defined(__i386__)
    return (x & 0x8040u) != 0;
#elif defined(__arm__)
    return (x >> 24) & 1u;
#else
    (void)x;
    return -1;
#endif
}

/* ------------------------------------------------------------------------------------------------------- el estado ---- */
#define FNV_INI 0xcbf29ce484222325ull
#define FNV_PRIMO 0x100000001b3ull
enum { C_LISTA, C_VOCES, C_AUX, C_SALIDA, C_REMUESTREO, C_FOTO, C_MUSICA, C_MEZCLA, C_ARAM, C_TOTAL, N_COL };
static const char* const COL[N_COL] = {"lista", "voces", "aux", "salida", "remuestreo", "foto", "musica", "mezcla", "aram", "total"};

typedef struct Estado {
    AuEfectos fx;
    AuFxMedida md;
    AuRender render;
    AuIso iso;
    int iso_ok;
    uint64_t mix_pos, hash, muestras;
    uint64_t ns_mezcla;          /* la mezcla final dentro de la música en curso */
    int sin_musica;
    int16_t cero[2 * 1024];
    FILE* pcm;
    int16_t w[2 * 1024];
    /* lo que se acumula hasta la foto siguiente de la DSP */
    uint64_t acc_musica, acc_mezcla, acc_aram;
    /* por tic */
    uint32_t n, cap;
    uint32_t* col[N_COL];
    uint8_t* voces;
    /* la música por frame */
    uint32_t n_mus, cap_mus;
    uint32_t* mus;               /* ns de render + mezcla de cada foto de la música */
    uint64_t ai_ns, ai_n, perdidos, aram_n, aram_bytes;
    /* RKO (06/12/26 17:39) — T9.14 (A): el pase «escucha» (audio=1): el PCM al dispositivo y el ritmo del reloj */
    int audio;
    uint64_t t0_ritmo;           /* reloj_ns del primer registro (0 = aún no) */
    uint32_t adelanto;           /* muestras que puede ir por delante de la hora de pared */
    uint64_t ns_espera;          /* lo dormido esperando al reloj (fuera de la medida) */
    /* RKO (06/12/26 18:11) — T9.14 (A): los parones del productor (de la salida de un ritmo() a la entrada del siguiente: E/S de la tarjeta, mezcla…) */
    uint64_t t_ult, paron_max;
    uint32_t parones20, parones50;
} Estado;

static void hash_bytes(uint64_t* h, const int16_t* s, uint32_t n) {
    uint64_t x = *h;
    uint32_t i;
    for (i = 0; i < n; i++) {
        uint16_t v = (uint16_t)s[i];
        x = (x ^ (v & 0xFFu)) * FNV_PRIMO;
        x = (x ^ (v >> 8)) * FNV_PRIMO;
    }
    *h = x;
}

/* lo que emite la música: como emitir() de salida.c para el WAV (sin SDL, sin las opciones del menú: música + efectos a 1,0) */
static void emitir(void* ctx, const int16_t* pcm, uint32_t n) {
    Estado* e = (Estado*)ctx;
    while (n > 0) {
        uint32_t k = n > 1024 ? 1024 : n;
        uint64_t t0 = reloj_ns();
        au_fx_mezclar(&e->fx, e->mix_pos, k, 65536, e->sin_musica ? e->cero : pcm, e->w, NULL, NULL);
        e->ns_mezcla += reloj_ns() - t0;
        e->mix_pos += k;
        hash_bytes(&e->hash, e->w, 2 * k);
        if (e->pcm) fwrite(e->w, 4, k, e->pcm); /* (el PC es little-endian: s16 LE tal cual) */
        if (e->audio) au_disp_meter(e->w, k);   /* RKO (06/12/26 17:39) — T9.14 (A): «escucha», al anillo del dispositivo */
        e->muestras += k;
        pcm += 2 * k, n -= k;
    }
}

/* RKO (06/12/26 17:39) — T9.14 (A): «escucha»: antes de cada registro, espera hasta que lo mezclado no vaya más de «adelanto» muestras por delante de la
 * hora de pared a 48 043 Hz (el juego, que corre al ritmo real, metería las fotos así); lo dormido no entra en la medida */
static void dormir_1ms(void) {
#ifdef __vita__
    sceKernelDelayThread(1000);
#else
    struct timespec ts = {0, 1000000};
    nanosleep(&ts, NULL);
#endif
}

/* RKO (06/12/26 18:22) — T9.14 (A): «escucha»: EL HILO LECTOR de la grabación. En la Vita, leer la grabación desde ux0 en el hilo del mezclador daba
 * parones de hasta 340 ms (entrega 4: fuera de la mezcla, que no pasa de 28 ms por tic), y el anillo de 50 ms se vaciaba. Ahora otro hilo (otro
 * núcleo) la lee a trozos de 256 KiB en un anillo de 8 MiB (≈ 14 s de vscom), lleno antes de empezar; el mezclador solo copia de memoria (leer_g).
 * Un productor y un consumidor: posiciones atómicas, sin cerrojos. Sin la escucha, fread como siempre */
#define LECT_CAP   (8u << 20)
#define LECT_TROZO (256u << 10)
static struct {
    FILE* f;
    uint8_t* anillo;
    _Atomic uint64_t esc, lec;
    _Atomic int fin, parar;
    int activo;
    uint64_t esperas_ns; /* lo que esperó el mezclador por datos (el lector no llegaba) */
} lect;
static int lector_hilo(void* a) {
    (void)a;
    while (!atomic_load(&lect.parar)) {
        uint64_t e = atomic_load(&lect.esc), l = atomic_load(&lect.lec);
        uint32_t pos = (uint32_t)(e % LECT_CAP), k = LECT_CAP - pos < LECT_TROZO ? LECT_CAP - pos : LECT_TROZO;
        size_t n;

        if (LECT_CAP - (e - l) < k) {
            dormir_1ms();
            continue;
        }
        n = fread(lect.anillo + pos, 1, k, lect.f);
        atomic_store(&lect.esc, e + n);
        if (n < k) break;
    }
    atomic_store(&lect.fin, 1);
    return 0;
}
static size_t leer_g(void* d, size_t n, FILE* g) {
    uint8_t* p = (uint8_t*)d;
    size_t hecho = 0;
    uint64_t t0 = 0;

    if (!lect.activo) return fread(d, 1, n, g);
    while (hecho < n) {
        uint64_t l = atomic_load(&lect.lec), e = atomic_load(&lect.esc);
        size_t k = (size_t)(e - l), pos = (size_t)(l % LECT_CAP);
        if (k == 0) {
            if (atomic_load(&lect.fin) && atomic_load(&lect.esc) == l) break;
            if (!t0) t0 = reloj_ns();
            dormir_1ms();
            continue;
        }
        if (k > n - hecho) k = n - hecho;
        if (k > LECT_CAP - pos) k = LECT_CAP - pos;
        memcpy(p + hecho, lect.anillo + pos, k);
        hecho += k;
        atomic_store(&lect.lec, l + k);
    }
    if (t0) lect.esperas_ns += reloj_ns() - t0;
    return hecho;
}

static void ritmo(Estado* e) {
    uint64_t t = reloj_ns();
    if (e->t0_ritmo == 0) e->t0_ritmo = t;
    if (e->t_ult) { /* T9.14 (A): el parón desde el ritmo() anterior */
        uint64_t p = t - e->t_ult;
        if (p > e->paron_max) e->paron_max = p;
        if (p > 20000000u) e->parones20++;
        if (p > 50000000u) e->parones50++;
    }
    while ((double)e->mix_pos >= (double)(t - e->t0_ritmo) * 48043e-9 + e->adelanto) {
        dormir_1ms();
        e->ns_espera += reloj_ns() - t;
        t = reloj_ns();
    }
    e->t_ult = t;
}

static int crecer(Estado* e) {
    uint32_t nc = e->cap ? e->cap * 2 : 16384, c;
    for (c = 0; c < N_COL; c++) {
        uint32_t* p = (uint32_t*)realloc(e->col[c], (size_t)nc * sizeof(uint32_t));
        if (p == NULL) return -1;
        e->col[c] = p;
    }
    {
        uint8_t* p = (uint8_t*)realloc(e->voces, nc);
        if (p == NULL) return -1;
        e->voces = p;
    }
    e->cap = nc;
    return 0;
}
static uint32_t a32(uint64_t ns) { return ns > 0xFFFFFFFFu ? 0xFFFFFFFFu : (uint32_t)ns; }

/* -------------------------------------------------------------------------------------------------- estadística ---- */
static int cmp_u32(const void* a, const void* b) {
    uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}
typedef struct Est { double media, p50, p95, p99, max; } Est;
static Est estad(const uint32_t* v, uint32_t n, uint32_t* tmp) {
    Est r = {0, 0, 0, 0, 0};
    uint64_t s = 0;
    uint32_t i;
    if (n == 0) return r;
    for (i = 0; i < n; i++) tmp[i] = v[i], s += v[i];
    qsort(tmp, n, sizeof *tmp, cmp_u32);
    r.media = (double)s / n / 1000.0;
    r.p50 = tmp[(uint32_t)((n - 1) * 0.50)] / 1000.0;
    r.p95 = tmp[(uint32_t)((n - 1) * 0.95)] / 1000.0;
    r.p99 = tmp[(uint32_t)((n - 1) * 0.99)] / 1000.0;
    r.max = tmp[n - 1] / 1000.0;
    return r;
}
static const char* hex64(uint64_t h, char* b) {
    snprintf(b, 17, "%08lx%08lx", (unsigned long)(uint32_t)(h >> 32), (unsigned long)(uint32_t)h);
    return b;
}

/* ------------------------------------------------------------------------------------------------------ opciones ---- */
typedef struct Opc {
    char g[256];
    int aux, src_lineal, remuestreo_lineal, pcm, fz, hay_ref, fases, sin_musica;
    uint32_t voces;
    uint64_t ref;
    int salto; /* RKO (06/12/26 17:36) — T9.14 (B): salto=0|1|2|3 (el salto de la reverb/eco sin envíos, audio/mx_aux.h); −1 = el de por defecto */
    int audio, mezn, reducido; /* RKO (06/12/26 17:39) — T9.14 (A): audio=1, mezn=N, reducido=1 */
    uint32_t colchon;          /* T9.14 (A): colchon=N (0 = 2400) */
    uint32_t volcar;           /* T9.14 (A, 18:11): volcar=N segundos (≤ 10) de lo que va al dispositivo, en <base>.sal.raw */
    uint32_t volcar_desde;     /* T9.14 (A, 18:29): volcar_desde=S: empieza a volcar a los S s de salida */
    uint32_t vol;              /* T9.14 (A, 18:38): vol=N: volumen general de la salida en % (au_volumen; 0 = 100), DESPUÉS de mezclar (el hash no cambia) */
} Opc;
static int opciones(const BancoCtx* ctx, Opc* o) {
    const char* p = ctx->arg ? ctx->arg : "";
    memset(o, 0, sizeof *o);
    o->aux = 1, o->fz = -1, o->fases = 1, o->salto = -1;
    o->mezn = 1; /* T9.14 (A) */
    snprintf(o->g, sizeof o->g, "mxg/%s.mxg", ctx->nombre);
    while (*p) {
        char t[256];
        size_t n = 0;
        while (*p == ' ' || *p == '\t') p++;
        while (*p && *p != ' ' && *p != '\t' && n + 1 < sizeof t) t[n++] = *p++;
        t[n] = 0;
        if (n == 0) break;
        if (strncmp(t, "g=", 2) == 0) snprintf(o->g, sizeof o->g, "%s", t + 2);
        else if (strcmp(t, "aux=0") == 0) o->aux = 0;
        else if (strcmp(t, "aux=1") == 0) o->aux = 1;
        else if (strncmp(t, "voces=", 6) == 0) o->voces = (uint32_t)strtoul(t + 6, NULL, 10);
        else if (strcmp(t, "src=lineal") == 0) o->src_lineal = 1;
        else if (strcmp(t, "remuestreo=lineal") == 0) o->remuestreo_lineal = 1;
        else if (strcmp(t, "pcm=1") == 0) o->pcm = 1;
        else if (strcmp(t, "fases=0") == 0) o->fases = 0;
        else if (strcmp(t, "musica=0") == 0) o->sin_musica = 1;
        else if (strcmp(t, "fz=0") == 0) o->fz = 0;
        else if (strcmp(t, "fz=1") == 0) o->fz = 1;
        else if (strncmp(t, "salto=", 6) == 0 && t[6] >= '0' && t[6] <= '5' && t[7] == 0) o->salto = t[6] - '0'; /* T9.14 (B) */
        else if (strcmp(t, "audio=1") == 0) o->audio = 1;                                                   /* T9.14 (A) */
        else if (strcmp(t, "audio=0") == 0) o->audio = 0;                                                   /* T9.14 (A) */
        else if (strncmp(t, "mezn=", 5) == 0 && t[5] >= '0' && t[5] <= '3' && t[6] == 0) o->mezn = t[5] - '0'; /* T9.14 (A) */
        else if (strncmp(t, "colchon=", 8) == 0) o->colchon = (uint32_t)strtoul(t + 8, NULL, 10);         /* T9.14 (A) */
        else if (strncmp(t, "volcar=", 7) == 0) o->volcar = (uint32_t)strtoul(t + 7, NULL, 10);            /* T9.14 (A) */
        else if (strncmp(t, "volcar_desde=", 13) == 0) o->volcar_desde = (uint32_t)strtoul(t + 13, NULL, 10); /* T9.14 (A, 18:29): s */
        else if (strncmp(t, "vol=", 4) == 0) o->vol = (uint32_t)strtoul(t + 4, NULL, 10);                  /* T9.14 (A, 18:38) */
        else if (strcmp(t, "reducido=1") == 0) o->reducido = 1, o->aux = 0, o->src_lineal = 1, o->remuestreo_lineal = 1; /* T9.14 (A) */
        else if (strncmp(t, "ref=", 4) == 0 && strlen(t + 4) == 16) {
            unsigned long a = strtoul((char[9]){t[4], t[5], t[6], t[7], t[8], t[9], t[10], t[11], 0}, NULL, 16);
            unsigned long b = strtoul(t + 12, NULL, 16);
            o->ref = (uint64_t)a << 32 | (uint32_t)b, o->hay_ref = 1;
        } else {
            ctx->pant("M: opción desconocida «%s»\n", t);
            return -1;
        }
    }
    return 0;
}

/* -------------------------------------------------------------------------------------------------------- el pase ---- */
static void soltar(Estado* e) {
    uint32_t c;
    au_fx_cerrar(&e->fx);
    if (e->iso_ok) au_iso_cerrar(&e->iso);
    for (c = 0; c < N_COL; c++) free(e->col[c]);
    free(e->voces);
    free(e->mus);
    if (e->pcm) fclose(e->pcm);
    free(e);
}

static int leer_nada(void* s, uint32_t off, uint32_t len, uint8_t* buf) {
    (void)s, (void)off;
    memset(buf, 0, len);
    return -1;
}

static int pase_m(const BancoCtx* ctx) { /* RKO (06/12/26 17:39) — T9.14 (A): el pase de siempre (antes banco_mezclador), + «escucha» */
    Opc o;
    Estado* e;
    FILE *g = NULL, *tsv = NULL, *res = NULL;
    uint8_t *buf = NULL, *ant = NULL, *cur = NULL;
    uint32_t cap = 0, n_ant = 0, c;
    DspFoto* foto = NULL;
    int16_t* ai = NULL;
    uint32_t ai_cap = 0;
    char ruta[512], h1[17], h2[17];
    char *gbuf = NULL, *tbuf = NULL; /* T9.14 (A, 18:11): búferes de stdio de la escucha */
    unsigned fp0, fp_pase;
    uint64_t t_ini, t_proc = 0, rec = 0;
    int rc = 2, roto = 0;

    if (opciones(ctx, &o) != 0) return 2;
    e = (Estado*)calloc(1, sizeof *e);
    if (e == NULL || au_fx_iniciar(&e->fx, 0) != 0) {
        ctx->pant("M: sin memoria para el mezclador (16 MiB de ARAM)\n");
        if (e) free(e);
        return 2;
    }
    e->hash = FNV_INI;
    e->md.reloj = reloj_ns;
    e->fx.medida = o.fases ? &e->md : NULL;
    e->fx.lineal = o.remuestreo_lineal;
    au_fx_sin_aux(&e->fx, !o.aux);
    if (o.salto >= 0) au_fx_aux_salto(&e->fx, o.salto); /* RKO (06/12/26 17:36) — T9.14 (B): sin la opción, SCON4_AUDIO_AUX_SALTO o 1 */
    e->fx.max_voces = o.voces;
    e->fx.src_lineal = o.src_lineal;
    e->sin_musica = o.sin_musica;
    e->iso_ok = au_iso_abrir(&e->iso, ctx->iso) == 0;
    if (!e->iso_ok) ctx->pant("M: no se puede abrir la ISO %s: la música, en silencio (y el hash, distinto)\n", ctx->iso);
    au_render_iniciar(&e->render, e->iso_ok ? au_iso_leer : leer_nada, &e->iso, emitir, e);
    if (o.audio) { /* RKO (06/12/26 17:39) — T9.14 (A): «escucha»: el dispositivo ya lo abrió banco_mezclador (en el mismo núcleo que este hilo) */
        e->adelanto = o.colchon ? o.colchon : 2400u; /* el nivel medio queda ≈ adelanto + media foto = el objetivo de la deriva */
        e->audio = 1;
    }
    snprintf(ruta, sizeof ruta, "%s/%s", ctx->dir, o.g);
    g = fopen(ruta, "rb");
    /* RKO (06/12/26 18:11) — T9.14 (A): «escucha»: búferes de stdio de 1 MiB para la grabación y el .tiempos.tsv (con los de newlib, cada pocos KB una
     * llamada de E/S a la tarjeta en el hilo del mezclador: parones que vacían el anillo) */
    if (o.audio && g) {
        gbuf = (char*)malloc(1u << 20);
        if (gbuf) setvbuf(g, gbuf, _IOFBF, 1u << 20);
    }
    foto = (DspFoto*)malloc(sizeof *foto);
    ant = (uint8_t*)calloc(1, MXG_FOTO_MAX), cur = (uint8_t*)malloc(MXG_FOTO_MAX);
    if (g == NULL || foto == NULL || ant == NULL || cur == NULL) {
        ctx->pant("M: %s: %s\n", ruta, g == NULL ? "no se puede abrir la grabación" : "sin memoria");
        goto fin;
    }
    {
        uint8_t h[12];
        if (leer_g(h, 12, g) != 12 || memcmp(h, "MXG1", 4) != 0 || mxg_g32(h + 4) != 1) { /* T9.14 (A): leer_g (hilo lector en la escucha) */
            ctx->pant("M: %s no es una grabación MXG1\n", ruta);
            goto fin;
        }
    }
    { /* fuera lo de un pase anterior: Vita3K no trunca con fopen(«w») */
        static const char* const ext[] = {".mezclador.txt", ".tiempos.tsv", ".pcm"};
        for (c = 0; c < 3; c++) snprintf(ruta, sizeof ruta, "%s%s", ctx->base, ext[c]), remove(ruta);
    }
    if (o.pcm) {
        snprintf(ruta, sizeof ruta, "%s.pcm", ctx->base);
        e->pcm = fopen(ruta, "wb");
    }
    snprintf(ruta, sizeof ruta, "%s.tiempos.tsv", ctx->base);
    tsv = fopen(ruta, "w");
    if (tsv && o.audio) {
        tbuf = (char*)malloc(1u << 20);
        if (tbuf) setvbuf(tsv, tbuf, _IOFBF, 1u << 20);
    }
    if (tsv) {
        fprintf(tsv, "# tic\tfoto\tframe\tvoces\tmezcladas");
        for (c = 0; c < N_COL; c++) fprintf(tsv, "\t%s_ns", COL[c]);
        fputc('\n', tsv);
    }
    ctx->pant("M %s: %s%s%s%s%s, hasta %lu tics\n", ctx->nombre, o.g, o.aux ? "" : " aux=0", o.src_lineal ? " src=lineal" : "",
              o.remuestreo_lineal ? " remuestreo=lineal" : "", o.voces ? " (con límite de voces)" : "", (unsigned long)ctx->frames);
    fp0 = fp_leer();
    fp_pase = o.fz < 0 ? fp0 : fp_con_fz(fp0, o.fz);
    fp_poner(fp_pase);
    t_ini = reloj_ns();
    for (;;) {
        uint8_t h[5];
        uint32_t tipo, len;
        uint64_t t0, d;

        if (ctx->frames && e->n >= ctx->frames) break;
        if (leer_g(h, 5, g) != 5) break;
        tipo = h[0], len = mxg_g32(h + 1);
        if (len > cap) {
            uint32_t nc = cap ? cap : 65536;
            uint8_t* p;
            while (nc < len) nc *= 2;
            p = (uint8_t*)realloc(buf, nc);
            if (p == NULL) { roto = 1; break; }
            buf = p, cap = nc;
        }
        if (len && leer_g(buf, len, g) != len) { roto = 1; break; }
        rec++;
        if (e->audio) ritmo(e); /* RKO (06/12/26 17:39) — T9.14 (A): «escucha», al ritmo del reloj */
        if (tipo == MXG_MUSICA && len == MXG_MUSICA_BYTES) {
            AuFoto f;
            mxg_musica_des(buf, &f);
            e->ns_mezcla = 0;
            t0 = reloj_ns();
            au_render_foto(&e->render, &f);
            d = reloj_ns() - t0;
            t_proc += d;
            e->acc_mezcla += e->ns_mezcla;
            e->acc_musica += d - (e->ns_mezcla < d ? e->ns_mezcla : d);
            e->fx.frame = f.frame;
            if (e->n_mus == e->cap_mus) {
                uint32_t nc = e->cap_mus ? e->cap_mus * 2 : 4096;
                uint32_t* p = (uint32_t*)realloc(e->mus, (size_t)nc * sizeof *p);
                if (p == NULL) { roto = 1; break; }
                e->mus = p, e->cap_mus = nc;
            }
            e->mus[e->n_mus++] = a32(d);
        } else if (tipo == MXG_ARAM && len >= 8 && mxg_g32(buf + 4) == len - 8) {
            t0 = reloj_ns();
            au_fx_aram(&e->fx, mxg_g32(buf), buf + 8, len - 8);
            d = reloj_ns() - t0;
            t_proc += d, e->acc_aram += d, e->aram_n++, e->aram_bytes += len - 8;
        } else if (tipo == MXG_FOTO) {
            int32_t nf = mxg_unrle(buf, len, ant, n_ant, cur);
            uint8_t* t;
            uint64_t tot;
            if (nf < 0 || mxg_foto_des(cur, (uint32_t)nf, foto) != 0) { roto = 1; break; }
            t = ant, ant = cur, cur = t, n_ant = (uint32_t)nf;
            if (e->n == e->cap && crecer(e) != 0) { roto = 1; break; }
            t0 = reloj_ns();
            au_fx_foto(&e->fx, foto, e->render.hay_prev, e->render.t0);
            d = reloj_ns() - t0;
            t_proc += d;
            c = e->n++;
            e->col[C_LISTA][c] = a32(e->md.ns[0]), e->col[C_VOCES][c] = a32(e->md.ns[1]), e->col[C_AUX][c] = a32(e->md.ns[2]);
            e->col[C_SALIDA][c] = a32(e->md.ns[3]), e->col[C_REMUESTREO][c] = a32(e->md.ns[4]), e->col[C_FOTO][c] = a32(d);
            e->col[C_MUSICA][c] = a32(e->acc_musica), e->col[C_MEZCLA][c] = a32(e->acc_mezcla), e->col[C_ARAM][c] = a32(e->acc_aram);
            tot = d + e->acc_musica + e->acc_mezcla + e->acc_aram;
            e->col[C_TOTAL][c] = a32(tot);
            e->voces[c] = (uint8_t)(e->md.voces > 255 ? 255 : e->md.voces);
            if (tsv) {
                fprintf(tsv, "%lu\t%lu\t%lu\t%lu\t%lu", (unsigned long)c, (unsigned long)foto->numero, (unsigned long)e->fx.frame,
                        (unsigned long)e->md.voces, (unsigned long)e->md.mezcladas);
                for (c = 0; c < N_COL; c++) fprintf(tsv, "\t%lu", (unsigned long)e->col[c][e->n - 1]);
                fputc('\n', tsv);
            }
            e->acc_musica = e->acc_mezcla = e->acc_aram = 0;
            if (e->n % 200u == 0) ctx->despierta();
            if (e->n % 4000u == 0) ctx->pant("  %lu tics (%.1f s de sonido)\n", (unsigned long)e->n, e->n * 0.005);
        } else if (tipo == MXG_PERDIDO && len == 4) {
            au_fx_perdido(&e->fx, mxg_g32(buf));
            e->perdidos++;
        } else if (tipo == MXG_AI && len >= 16 && mxg_g32(buf + 12) <= (len - 16) / 4) {
            uint32_t n = mxg_g32(buf + 12), i;
            if (2 * n > ai_cap) {
                int16_t* p = (int16_t*)realloc(ai, (size_t)2 * n * sizeof *p);
                if (p == NULL) { roto = 1; break; }
                ai = p, ai_cap = 2 * n;
            }
            for (i = 0; i < 2 * n; i++) ai[i] = (int16_t)(uint16_t)(buf[16 + 2 * i] | buf[17 + 2 * i] << 8);
            t0 = reloj_ns();
            au_fx_ai(&e->fx, (int64_t)mxg_g64(buf), e->render.hay_prev, e->render.t0, ai, n, mxg_g32(buf + 8));
            d = reloj_ns() - t0;
            t_proc += d, e->ai_ns += d, e->ai_n++;
        } else {
            roto = 1;
            break;
        }
    }
    {
        uint64_t t_pase = reloj_ns() - t_ini;
        uint32_t* tmp = (uint32_t*)malloc(((size_t)(e->n > e->n_mus ? e->n : e->n_mus) + 1) * sizeof(uint32_t));
        const MxaCuentas* x = au_fx_aux_cuentas(&e->fx);
        static const struct { unsigned a, b; } TR[] = {{0, 0}, {1, 4}, {5, 8}, {9, 12}, {13, 16}, {17, 24}, {25, 32}, {33, 255}};
        double seg = e->n * 0.005;
        AuDispCuentas dc; /* RKO (06/12/26 17:39) — T9.14 (A): «escucha»: las cuentas al acabar de mezclar (antes de vaciar el anillo: el vaciado
                           * final daría una falta que no es del pase), luego deja sonar lo que queda (≤ 0,5 s) y cierra */

        memset(&dc, 0, sizeof dc);
        if (e->audio) {
            int k;
            au_disp_cuentas(&dc);
            for (k = 0; k < 500 && au_disp_nivel() > 0; k++) dormir_1ms();
            au_disp_cerrar();
            {
                AuDispCuentas fin_c;
                au_disp_cuentas(&fin_c); /* las medias de latencia/bloque/razón, ya cerrado */
                fin_c.faltas = dc.faltas, fin_c.recortes = dc.recortes, fin_c.perdidas = dc.perdidas;
                dc = fin_c;
            }
        }
        fp_poner(fp0);
        snprintf(ruta, sizeof ruta, "%s.mezclador.txt", ctx->base);
        res = fopen(ruta, "w");
        if (res == NULL || tmp == NULL) {
            ctx->pant("M: no se puede escribir %s\n", ruta);
            free(tmp);
            goto fin;
        }
        fprintf(res, "# RKO — T8.25 (B): pase M (el mezclador del host) de scon4-banco\n");
        fprintf(res, "escenario\t%s\ngrabacion\t%s\nopciones\t%s\n", ctx->nombre, o.g, ctx->arg ? ctx->arg : "");
        fprintf(res, "variante\taux=%d voces=%lu src=%s remuestreo=%s fases=%d musica=%d\n", o.aux, (unsigned long)o.voces, o.src_lineal ? "lineal" : "4taps",
                o.remuestreo_lineal ? "lineal" : "fir", o.fases, !o.sin_musica);
        fprintf(res, "fpu\tal entrar 0x%08x, en el pase 0x%08x (fz %d)\n", fp0, fp_pase, fp_fz(fp_pase));
        fprintf(res, "grabacion_entera\t%s\n", roto ? "ROTA (se paró donde no se podía leer)" : "sí");
        fprintf(res, "tics\t%lu (%.2f s de sonido)\nregistros\t%lu (música %lu, ARAM %lu = %.1f MiB, AI %lu, perdidos %lu)\n", (unsigned long)e->n,
                seg, (unsigned long)rec, (unsigned long)e->n_mus, (unsigned long)e->aram_n, e->aram_bytes / 1048576.0, (unsigned long)e->ai_n,
                (unsigned long)e->perdidos);
        fprintf(res, "muestras\t%lu (%.2f s a 48 043 Hz)\n", (unsigned long)e->muestras, (double)e->muestras / 48043.0);
        fprintf(res, "hash\t%s\n", hex64(e->hash, h1));
        if (o.hay_ref) fprintf(res, "ref\t%s\t%s\n", hex64(o.ref, h2), o.ref == e->hash ? "IGUAL" : "DISTINTO");
        fprintf(res, "tiempo_mezclador\t%.3f ms (%.3f %% del tiempo de sonido; pase entero %.3f s)\n", t_proc / 1e6,
                seg > 0 ? t_proc / 1e7 / seg : 0.0, t_pase / 1e9);
        fprintf(res, "\n# por tic (5 ms de sonido = 5000 µs), en µs: media p50 p95 p99 máx  (total = foto + música + mezcla + aram)\n");
        for (c = 0; c < N_COL; c++) {
            Est s = estad(e->col[c], e->n, tmp);
            fprintf(res, "%-11s\t%9.3f\t%9.3f\t%9.3f\t%9.3f\t%9.3f\n", COL[c], s.media, s.p50, s.p95, s.p99, s.max);
        }
        {
            Est s = estad(e->col[C_TOTAL], e->n, tmp);
            uint32_t i, k = 0, k2 = 0;
            for (i = 0; i < e->n; i++) k += e->col[C_TOTAL][i] > 5000000u, k2 += e->col[C_TOTAL][i] > 1000000u;
            fprintf(res, "presupuesto\tmedia %.2f %% de un núcleo; tics de más de 1 ms: %lu; de más de 5 ms (tiempo real): %lu\n", s.media / 50.0,
                    (unsigned long)k2, (unsigned long)k);
        }
        {
            Est s = estad(e->mus, e->n_mus, tmp);
            fprintf(res, "musica_foto\t%lu fotos (frames): render + mezcla por frame, µs: media %.3f p50 %.3f p95 %.3f p99 %.3f máx %.3f\n",
                    (unsigned long)e->n_mus, s.media, s.p50, s.p95, s.p99, s.max);
        }
        fprintf(res, "ai\t%lu bloques, %.3f µs en total\n", (unsigned long)e->ai_n, e->ai_ns / 1000.0);
        fprintf(res, "\n# por voces que suenan en el tic: tics, voces y total (µs de media)\n");
        for (c = 0; c < sizeof TR / sizeof TR[0]; c++) {
            uint64_t sv = 0, st = 0, nn = 0;
            uint32_t i;
            for (i = 0; i < e->n; i++)
                if (e->voces[i] >= TR[c].a && e->voces[i] <= TR[c].b) nn++, sv += e->col[C_VOCES][i], st += e->col[C_TOTAL][i];
            if (nn) fprintf(res, "voces %2u-%-3u\t%7lu tics\tvoces %9.3f\ttotal %9.3f\n", TR[c].a, TR[c].b, (unsigned long)nn, sv / 1000.0 / nn,
                            st / 1000.0 / nn);
        }
        {
            uint32_t i, vmax = 0;
            uint64_t vs = 0;
            for (i = 0; i < e->n; i++) vs += e->voces[i], vmax = e->voces[i] > vmax ? e->voces[i] : vmax;
            fprintf(res, "voces_media\t%.2f (máx %lu); subtramas de voz %lu\n", e->n ? (double)vs / e->n : 0.0, (unsigned long)vmax,
                    (unsigned long)e->fx.voces_ms);
        }
        fprintf(res, "\n# cuentas del mezclador\n");
        fprintf(res, "efectos\t%lu fotos (%lu sintetizadas, %lu antes de la música, %lu recortadas); %lu saltos, %lu tarde, %lu lejos; pico %ld; "
                     "%lu recortes al mezclar; %lu tics con errores de la lista, %lu sin lista\n",
                (unsigned long)e->fx.fotos, (unsigned long)e->fx.sintetizadas, (unsigned long)e->fx.antes_t0, (unsigned long)e->fx.recortadas,
                (unsigned long)e->fx.saltos, (unsigned long)e->fx.tarde, (unsigned long)e->fx.lejos, (long)e->fx.pico,
                (unsigned long)e->fx.recortes_salida, (unsigned long)e->fx.errores_lista, (unsigned long)e->fx.sin_lista);
        if (x != NULL)
            fprintf(res, "auxiliares\t%s%lu tics, %lu callbacks, %lu envíos ≠ 0, %lu vueltas ≠ 0\n", o.aux ? "" : "(APAGADOS) ", (unsigned long)x->tics,
                    (unsigned long)x->callbacks, (unsigned long)x->muestras_envio_no0, (unsigned long)x->muestras_vuelta_no0);
        if (x != NULL) /* RKO (06/12/26 17:36) — T9.14 (B): el salto de la reverb/eco sin envíos (audio/mx_aux.h) */
            fprintf(res, "salto\tmodo %d (−1 = por defecto); callbacks de efecto %lu, con la entrada a 0 %lu, saltados %lu (%.2f %%); tics con efecto %lu, "
                         "todos saltados %lu (%.2f %%); fijas %lu; sombra %lu comparados, %lu DISTINTOS\n",
                    o.salto, (unsigned long)x->cb_efecto, (unsigned long)x->cb_cero, (unsigned long)x->saltados,
                    x->cb_efecto ? 100.0 * (double)x->saltados / (double)x->cb_efecto : 0.0, (unsigned long)x->tics_con_cb,
                    (unsigned long)x->tics_saltados, x->tics_con_cb ? 100.0 * (double)x->tics_saltados / (double)x->tics_con_cb : 0.0,
                    (unsigned long)x->fijas, (unsigned long)x->sombra_cb, (unsigned long)x->sombra_distintos);
        fprintf(res, "limite\t%lu voz·tics calladas, %lu expulsadas\n", (unsigned long)e->fx.lim_calladas, (unsigned long)e->fx.lim_expulsadas);
        fprintf(res, "musica\t%lu fotos, %lu lecturas de la ISO, %lu errores, %lu saltos\n", (unsigned long)e->render.fotos,
                (unsigned long)e->iso.lecturas, (unsigned long)e->render.errores, (unsigned long)e->render.saltos);
        if (e->audio) { /* RKO (06/12/26 17:39) — T9.14 (A): «escucha» */
            double sonado = (double)(t_pase - e->ns_espera) / 1e9;
            fprintf(res, "escucha\tmezn=%d colchon=%lu; %.2f s de pared (%.2f s de sonido mezclado; %.2f s dormidos esperando al reloj); dispositivo: "
                         "%s, %lu bloques de %u, faltas %lu, recortes %lu, perdidas %lu, latencia media %.1f ms (máx %.1f), razón final %.5f "
                         "(%.5f..%.5f), bloque %.1f µs de media (máx %.1f), espera en la salida %.0f µs por bloque, error 0x%08X, FP del hilo 0x%08x\n",
                    o.mezn, (unsigned long)(o.colchon ? o.colchon : 2400u), t_pase / 1e9, (double)e->muestras / 48043.0, e->ns_espera / 1e9,
                    dc.abierto ? "abierto" : "SIN ABRIR", (unsigned long)dc.bloques, AU_DISP_GRANO, (unsigned long)dc.faltas,
                    (unsigned long)dc.recortes, (unsigned long)dc.perdidas, dc.lat_media_ms, dc.lat_max_ms, dc.razon, dc.razon_min, dc.razon_max,
                    dc.bloque_us_media, dc.bloque_us_max, dc.espera_us_media, (unsigned)dc.error, dc.fp_hilo);
            fprintf(res, "productor\tparón máx %.1f ms; parones > 20 ms: %lu, > 50 ms: %lu (de la salida de un registro al siguiente, sin lo dormido); "
                         "hilo lector %s, el mezclador esperó datos %.1f ms en total\n",
                    e->paron_max / 1e6, (unsigned long)e->parones20, (unsigned long)e->parones50, lect.activo ? "sí" : "NO", lect.esperas_ns / 1e6);
            fprintf(res, "salida\ttardes %lu (la salida no esperó: < 1 ms), huecos %lu (de una vuelta a la siguiente > 1,25 bloques), máx %.2f ms entre vueltas "
                         "(un bloque = %.2f ms); lo que no ve el volcado\n",
                    (unsigned long)dc.tardes, (unsigned long)dc.huecos, dc.hueco_max_ms, 1e3 * AU_DISP_GRANO / AU_DISP_HZ);
            ctx->pant("escucha %s: faltas %lu, recortes %lu, latencia %.1f ms (máx %.1f), razón %.5f, parón máx %.1f ms; mezclador %.1f %% de la pared\n",
                      ctx->nombre, (unsigned long)dc.faltas, (unsigned long)dc.recortes, dc.lat_media_ms, dc.lat_max_ms, dc.razon, e->paron_max / 1e6,
                      sonado > 0 ? 100.0 * (double)t_proc / 1e9 / (t_pase / 1e9) : 0.0);
        }
        {
            Est s = estad(e->col[C_TOTAL], e->n, tmp);
            ctx->pant("M %s: %lu tics; por tic %.1f µs de media, p99 %.1f, máx %.1f (%.2f %% de un núcleo); hash %s%s\n", ctx->nombre,
                      (unsigned long)e->n, s.media, s.p99, s.max, s.media / 50.0, h1,
                      !o.hay_ref ? "" : o.ref == e->hash ? " = ref" : " DISTINTO de la ref");
        }
        free(tmp);
        rc = roto ? 2 : (o.hay_ref && o.ref != e->hash) ? 1 : 0;
        if (roto) ctx->pant("M: grabación rota tras %lu registros\n", (unsigned long)rec);
    }
fin:
    if (res) fclose(res);
    if (tsv) fclose(tsv);
    if (g) fclose(g);
    free(gbuf), free(tbuf); /* T9.14 (A): tras sus fclose */
    free(buf), free(ant), free(cur), free(foto), free(ai);
    if (e->audio) au_disp_cerrar(); /* T9.14 (A): idempotente (las salidas por error) */
    soltar(e);
    return rc;
}

/* RKO (06/12/26 17:39) — T9.14 (A): el pase M; con audio=1, entero en un hilo propio en el núcleo mezn (plat_hilo_crear: registrado en el trampolín por
 * hilo) con el entorno de coma flotante de este hilo (el de siempre del pase M: así el hash es el mismo), y el dispositivo con los mismos ganchos */
typedef struct HiloM {
    const BancoCtx* ctx;
    unsigned fp;
    int rc;
} HiloM;
static int hilo_m(void* a) {
    HiloM* h = (HiloM*)a;
    fp_poner(h->fp);
    h->rc = pase_m(h->ctx);
    return 0;
}
int banco_mezclador(const BancoCtx* ctx) {
    Opc o;
    AuDispHilos hh = {plat_hilo_crear, plat_hilo_esperar};
    HiloM h;
    int id, r;
    int16_t* volc = NULL; /* T9.14 (A, 18:11): volcar=N */
    uint32_t nv = 0;
    int lect_id = -1;     /* T9.14 (A, 18:22): el hilo lector */

    if (opciones(ctx, &o) != 0) return 2;
    if (!o.audio) return pase_m(ctx);
    au_disp_hilos(&hh);
    au_volumen(o.vol ? (int)o.vol : 100, 100); /* RKO (06/12/26 18:38) — T9.14 (A): vol=N (la ganancia del callback: anillo_dar, en rampa) */
    if (o.volcar) { /* RKO (06/12/26 18:11) — T9.14 (A): volcar=N: lo que va al dispositivo, en memoria hasta el final */
        nv = (o.volcar > 10 ? 10u : o.volcar) * AU_DISP_HZ;
        volc = (int16_t*)malloc((size_t)nv * 4u);
        if (volc == NULL) ctx->pant("M: sin memoria para volcar %lu muestras\n", (unsigned long)nv);
        au_disp_volcado(volc, volc ? nv : 0, o.volcar_desde * AU_DISP_HZ);
    }
    { /* el dispositivo desde aquí (en Linux, plat_hilo_crear cuenta los núcleos entre los permitidos al hilo que llama: desde el del mezclador,
       * ya fijado a uno, no habría otro); pase_m lo cierra al acabar */
        AuDispCfg cfg;
        memset(&cfg, 0, sizeof cfg);
        cfg.nucleos = 1u << o.mezn;
        cfg.colchon = o.colchon;
        if (au_disp_abrir(&cfg) != 0) {
            ctx->pant("M: no se pudo abrir el dispositivo de sonido (audio=1)\n");
            return 2;
        }
    }
    { /* RKO (06/12/26 18:22) — T9.14 (A): el hilo lector de la grabación (en otro núcleo: el 2, o el 1 si el mezclador va en el 2), con el anillo
       * lleno (o la grabación entera) antes de arrancar el mezclador; si no se puede, fread en el mezclador como antes */
        char ruta[600];
        unsigned nl = o.mezn == 2 ? 1u : 2u;
        snprintf(ruta, sizeof ruta, "%s/%s", ctx->dir, o.g);
        memset(&lect, 0, sizeof lect);
        lect.f = fopen(ruta, "rb");
        lect.anillo = lect.f ? (uint8_t*)malloc(LECT_CAP) : NULL;
        lect_id = lect.anillo ? plat_hilo_crear("scon4-lector", lector_hilo, NULL, 64u << 10, 1u << nl, 0) : -1;
        if (lect_id >= 0) {
            uint64_t t0 = reloj_ns();
            while (!atomic_load(&lect.fin) && atomic_load(&lect.esc) + LECT_TROZO <= LECT_CAP && reloj_ns() - t0 < 20000000000ull) dormir_1ms();
            lect.activo = 1;
            ctx->pant("M: hilo lector en el núcleo %u: %lu KiB leídos de antemano en %.2f s\n", nl, (unsigned long)(atomic_load(&lect.esc) >> 10),
                      (reloj_ns() - t0) / 1e9);
        } else {
            ctx->pant("M: sin hilo lector (%s): la grabación se lee en el hilo del mezclador\n", lect.f == NULL ? "no se abre" : "sin memoria o sin hilo");
            if (lect.f) fclose(lect.f), lect.f = NULL;
            free(lect.anillo), lect.anillo = NULL;
        }
    }
    h.ctx = ctx, h.fp = fp_leer(), h.rc = 2;
    id = plat_hilo_crear("scon4-mezclador", hilo_m, &h, 1u << 20, 1u << o.mezn, 0);
    if (id < 0) {
        ctx->pant("M: no se pudo crear el hilo del mezclador en el núcleo %d (0x%08X)\n", o.mezn, (unsigned)id);
        au_disp_cerrar();
    } else {
        r = plat_hilo_esperar(id, NULL, 0);
        if (r != 0) ctx->pant("M: plat_hilo_esperar = %d\n", r);
    }
    if (lect_id >= 0) { /* T9.14 (A): para el lector y lo suelta */
        atomic_store(&lect.parar, 1);
        plat_hilo_esperar(lect_id, NULL, 0);
        lect.activo = 0;
        fclose(lect.f), lect.f = NULL;
        free(lect.anillo), lect.anillo = NULL;
    }
    au_disp_cerrar(); /* (si pase_m salió antes de abrir la grabación; idempotente) */
    if (id < 0) return 2;
    if (volc) { /* T9.14 (A): s16 LE estéreo a 48 000 Hz (ARM y x86 son little-endian: tal cual) */
        char ruta[600];
        FILE* f;
        uint32_t n = au_disp_volcadas();
        au_disp_volcado(NULL, 0, 0);
        snprintf(ruta, sizeof ruta, "%s.sal.raw", ctx->base);
        f = fopen(ruta, "wb");
        if (f) fwrite(volc, 4, n, f), fclose(f);
        ctx->pant("M: volcadas %lu muestras (%.2f s) en %s%s\n", (unsigned long)n, n / (double)AU_DISP_HZ, ruta, f ? "" : ": NO SE PUDO ABRIR");
        free(volc);
    }
    return h.rc;
}
