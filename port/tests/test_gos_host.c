/* RKO (05/11/26 17:42) — T7.14 (A): gos_host_call (os/gos_host.h), la llamada en la pila del host.
 * Comprueba, con el SO del port de verdad (gos_init + gos_run_main, como test_gos):
 *   - pila: dentro de la llamada, los locales están fuera de la RAM de consola, todos en la misma pila del host (también desde
 *     varios hilos del SO del port y desde un manejador de alarma, que corre en la corrutina del hilo ocioso), y la pila del hilo
 *     del juego que llama no cambia (un host que escribe 32 KiB de locales);
 *   - coma flotante: dentro, el entorno del host (sin el FTZ del modo NI, aunque el juego lo tenga), con PPC_GET_NI() == 1 (el
 *     estado del juego no se toca); fuera, el del juego intacto (FTZ y redondeo), aunque el host deje el suyo cambiado;
 *   - reentrancia (una llamada dentro de otra: directa, en la misma pila) y gos_en_host() en cada sitio;
 *   - una pila profunda: ~6 MiB de marcos en el host (GOS_HOST_PILA = 8 MiB);
 *   - el tiempo virtual y la planificación no cambian: el escenario se ejecuta con llamadas y sin ellas y da el mismo registro, el
 *     mismo tiempo final y la misma RAM de consola de los objetos (OSThread, colas, alarmas);
 *   - el coste por llamada (se imprime). */
#include <fenv.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "coro.h"
#include "guest/gmem.h"
#include "guest/ppcfp.h"
#include "guestmem.h"
#include "os/gos.h"
#include "os/gos_host.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define ARENA 0x80400000u
typedef struct Objs {
    OSThread dflt, t[3];
    OSThreadQueue q;
    OSAlarm alarm, periodic;
    u8 stacks[3][0x1000];
} Objs;
static Objs* o;

static char logbuf[1024];
static void LOG(const char* s) {
    strcat(logbuf, s);
    strcat(logbuf, " ");
}

static int ftz_on(void) {
    volatile f32 tiny = 1e-38f, k = 0.01f;
    return tiny * k == 0.0f; /* resultado subnormal → 0 solo con FTZ */
}
/* redondeo de SSE (fegetround de glibc solo mira la palabra x87; ver test_coro): 1/3 hacia arriba = 0x3EAAAAAB, como al más
 * cercano; hacia abajo o a cero = 0x3EAAAAAA. Con 2/3: al más cercano 0x3F2AAAAB, hacia arriba 0x3F2AAAAB, abajo 0x3F2AAAAA. */
static u32 sse_q(float a, float b) {
    volatile f32 x = a, y = b;
    f32 q = x / y;
    u32 u;
    memcpy(&u, &q, 4);
    return u;
}
/* RKO (07/11/26 12:30) — T7.12b (A): gmem_es_ram (gmem.h), también con base variable */
static int en_consola(const void* p) { return gmem_es_ram(p); }

/* ---------------------------------------------------------------- el host ---- */
static int con;                 /* esta pasada hace llamadas al host */
static unsigned n_llamadas, n_anidadas;
static uintptr_t pila_lo = UINTPTR_MAX, pila_hi; /* direcciones de locales vistas en el host */
static void anota(const void* p) {
    uintptr_t a = (uintptr_t)p;
    if (a < pila_lo) pila_lo = a;
    if (a > pila_hi) pila_hi = a;
}

static void f_anidada(void* arg) {
    int local = 0;
    anota(&local);
    CHECK(!en_consola(&local));
    CHECK(gos_en_host());
    CHECK(!ftz_on());
    *(int*)arg += 1;
    n_anidadas++;
}

/* lo que haría aurora o SDL: trabajo con el montón y la coma flotante del host, y una llamada anidada */
static void f_host(void* arg) {
    volatile char buf[256];
    int local = 0, anidada = 0;
    (void)arg;
    anota(&local);
    CHECK(!en_consola(&local));
    CHECK(gos_en_host());
    CHECK(!ftz_on());          /* el entorno del host... */
    CHECK(PPC_GET_NI() == 1);  /* ...sin tocar el modo NI del juego */
    CHECK(sse_q(1.0f, 3.0f) == 0x3EAAAAABu);
    char* m = malloc(1 << 16);
    CHECK(m != NULL);
    for (int i = 0; i < 256; i++) buf[i] = (char)i, m[i * 255] = (char)i;
    free(m);
    gos_host_call(f_anidada, &anidada); /* reentrante: directa */
    CHECK(anidada == 1 && buf[255] == (char)255);
    n_llamadas++;
}

#define HOST()                                    \
    do {                                          \
        if (con) gos_host_call(f_host, NULL);     \
    } while (0)

/* deja el redondeo del host cambiado (hacia abajo): al juego no le llega */
static void f_redondeo(void* arg) {
    (void)arg;
    fesetround(FE_DOWNWARD);
}
static void f_redondeo_bien(void* arg) {
    (void)arg;
    CHECK(sse_q(2.0f, 3.0f) == 0x3F2AAAAAu); /* sigue hacia abajo en el host: es su entorno */
    fesetround(FE_TONEAREST);
}

/* escribe 32 KiB de locales: en la pila del juego, la ensuciaría */
static void f_ensucia(void* arg) {
    volatile unsigned char b[32 * 1024];
    (void)arg;
    for (unsigned i = 0; i < sizeof b; i++) b[i] = 0xAB;
    anota((const void*)b);
}

/* ~6 MiB de marcos: 96 niveles de 64 KiB */
static __attribute__((noinline)) unsigned profundo(int n) {
    volatile unsigned char b[64 * 1024];
    unsigned s;
    for (unsigned i = 0; i < sizeof b; i += 256) b[i] = (unsigned char)(n + i);
    anota((const void*)b);
    s = n ? profundo(n - 1) : 0;
    return s + b[(n * 256) % sizeof b];
}
static void f_profundo(void* arg) {
    *(unsigned*)arg = profundo(95);
}

static void f_nada(void* arg) { (*(unsigned*)arg)++; }

static u64 fnv(const void* p, size_t n) {
    const unsigned char* b = p;
    u64 h = 1469598103934665603ull;
    for (size_t i = 0; i < n; i++) h = (h ^ b[i]) * 1099511628211ull;
    return h;
}

/* ---------------------------------------------------------------- el juego ---- */
static void alarm_handler(OSAlarm* a, void* ctx) {
    (void)a, (void)ctx;
    char b[32];
    CHECK(!gos_en_host()); /* el manejador corre en la corrutina del hilo que quedó ocioso */
    HOST();
    snprintf(b, sizeof(b), "A@%lld", (long long)OSGetTime());
    LOG(b);
    OSWakeupThread(&o->q);
}

static void periodic_handler(OSAlarm* a, void* ctx) {
    (void)a, (void)ctx;
    HOST();
    LOG("P");
}

static void* hilo(void* arg) {
    int id = (int)(uintptr_t)arg;
    volatile int centinela = 0x5CA4 + id;
    char b[16];
    for (int i = 0; i < 3; i++) {
        CHECK(!gos_en_host());
        HOST();
        CHECK(OSGetCurrentThread() == &o->t[id]); /* vuelve al hilo que llamó */
        CHECK(centinela == 0x5CA4 + id);
        CHECK(ftz_on() && PPC_GET_NI() == 1);
        snprintf(b, sizeof b, "T%d.%d", id, i);
        LOG(b);
        OSYieldThread();
    }
    if (id == 0) {
        OSSleepThread(&o->q); /* ocioso → alarma (con su llamada al host) → despierta */
        LOG("T0.d");
    }
    return arg;
}

static void game_main(void) {
    char b[48];
    s32 v;
    int local;
    LOG("M1");
    CHECK(!gos_en_host());
    CHECK(ftz_on() && PPC_GET_NI() == 1);
    CHECK(en_consola(&local));
    HOST(); /* la primera: crea la corrutina del host */
    if (con) {
        /* la pila del juego no cambia: [base de la pila, &local - 4 KiB) antes y después (gos_host_call y coro_switch usan
         * mucho menos de 4 KiB; f_ensucia escribe 32 KiB) */
        const Coro* c = coro_actual();
        CHECK(c && c->stack_lo);
        const unsigned char* lo = gmem_host(c->stack_lo);
        size_t n = (size_t)((uintptr_t)&local - 4096 - (uintptr_t)lo);
        u64 h0 = fnv(lo, n);
        gos_host_call(f_ensucia, NULL);
        CHECK(fnv(lo, n) == h0);
        /* coma flotante: el host deja el redondeo hacia abajo; el del juego (al más cercano, con FTZ) sigue igual */
        gos_host_call(f_redondeo, NULL);
        CHECK(sse_q(2.0f, 3.0f) == 0x3F2AAAABu && ftz_on());
        gos_host_call(f_redondeo_bien, NULL);
        /* pila profunda */
        unsigned r = 0;
        gos_host_call(f_profundo, &r);
        CHECK(r != 0);
        CHECK(pila_hi - pila_lo > (6u << 20) - (64u << 10)); /* ~6 MiB de marcos... */
        CHECK(pila_hi - pila_lo < GOS_HOST_PILA);            /* ...todos en la misma pila del host */
        /* coste */
        unsigned k = 0, N = 200000;
        struct timespec t0, t1;
        timespec_get(&t0, TIME_UTC);
        for (unsigned i = 0; i < N; i++) gos_host_call(f_nada, &k);
        timespec_get(&t1, TIME_UTC);
        CHECK(k == N);
        printf("coste: %.1f ns por llamada desde un hilo del juego\n",
               ((t1.tv_sec - t0.tv_sec) * 1e9 + (t1.tv_nsec - t0.tv_nsec)) / N);
    }
    for (int i = 0; i < 3; i++)
        OSCreateThread(&o->t[i], hilo, (void*)(uintptr_t)i, o->stacks[i] + 0x1000, 0x1000, 16, 0);
    OSCreateAlarm(&o->alarm);
    OSSetAlarm(&o->alarm, 5000, alarm_handler);
    for (int i = 0; i < 3; i++) OSResumeThread(&o->t[i]);
    LOG("M2");
    for (int i = 0; i < 3; i++) {
        HOST();
        OSYieldThread(); /* round-robin con T0-T2 */
        LOG("M");
    }
    for (int i = 0; i < 3; i++) {
        CHECK(OSJoinThread(&o->t[i], &v) == 1 && v == i);
    }
    OSCreateAlarm(&o->periodic);
    OSSetPeriodicAlarm(&o->periodic, OSGetTime() + 100, 100, periodic_handler);
    gos_advance(350);
    OSCancelAlarm(&o->periodic);
    HOST();
    snprintf(b, sizeof b, "M3@%lld", (long long)OSGetTime());
    LOG(b);
    CHECK(ftz_on() && PPC_GET_NI() == 1);
}

static void run_once(int llamadas, char* out, OSTime* fin, u64* h_objs) {
    memset(gmem_host(ARENA), 0, sizeof(Objs));
    o = gmem_host(ARENA);
    logbuf[0] = 0;
    con = llamadas;
    gos_init(GADDR(&o->dflt));
    gos_run_main(game_main);
    strcpy(out, logbuf);
    *fin = OSGetTime();
    *h_objs = fnv(o, sizeof(Objs));
}

static void f_desde_host(void* arg) {
    int local;
    CHECK(!en_consola(&local));
    CHECK(gos_en_host());
    CHECK(!ftz_on());
    *(int*)arg = 1;
}

int main(void) {
    char r_sin[1024], r_con[1024], r_con2[1024];
    OSTime t_sin, t_con, t_con2;
    u64 h_sin, h_con, h_con2;
    int hecho = 0;

    CHECK(gmem_init() == 0);
    if (fails) return 1;
    /* desde el hilo del host (fuera del juego): directa, sin FTZ dentro y con el de fuera repuesto */
    CHECK(gos_en_host());
    PPC_SET_NI(1);
    gos_host_call(f_desde_host, &hecho);
    CHECK(hecho == 1 && ftz_on() && PPC_GET_NI() == 1);
    PPC_SET_NI(0);
    gos_host_call(f_desde_host, &hecho);
    CHECK(!ftz_on());

    run_once(0, r_sin, &t_sin, &h_sin);
    printf("sin llamadas: %s(t=%lld)\n", r_sin, (long long)t_sin);
    CHECK(n_llamadas == 0);
    run_once(1, r_con, &t_con, &h_con);
    printf("con llamadas: %s(t=%lld; %u llamadas al host, %u anidadas)\n", r_con, (long long)t_con, n_llamadas,
           n_anidadas);
    CHECK(n_llamadas == 1 + 9 + 3 + 1 + 3 + 1 && n_anidadas == n_llamadas); /* main, hilos, M, alarma, periódica, final */
    run_once(1, r_con2, &t_con2, &h_con2); /* la corrutina del host ya existe: se reutiliza */
    CHECK(!strcmp(r_sin, r_con) && !strcmp(r_con, r_con2));
    CHECK(t_sin == t_con && t_con == t_con2);
    CHECK(h_sin == h_con && h_con == h_con2);
    CHECK(gstack_in_use() == 0);
    CHECK(gos_en_host()); /* de vuelta en el hilo del host */
    PPC_SET_NI(0);
    gmem_shutdown();
    if (fails) {
        fprintf(stderr, "test_gos_host: %d fallo(s)\n", fails);
        return 1;
    }
    printf("test_gos_host: OK\n");
    return 0;
}
