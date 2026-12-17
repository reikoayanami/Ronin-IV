/* RKO (26/09/26 14:10) — T4.4: planificador determinista frente al orden que produciría el SDK de la consola.
 * Estructuras (OSThread, colas, alarmas) en RAM de consola; el escenario se ejecuta dos veces y debe dar el mismo
 * registro. El orden esperado está razonado paso a paso sobre OSThread.c/OSAlarm.c de tp. */
#include <stdio.h>
#include <string.h>

#include "coro.h"
#include "guest/gmem.h"
#include "guestmem.h"
#include "os/gos.h"
#include "guest/ppcfp.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

/* RAM de consola para el test (en el juego: bss/heap del DOL) */
#define ARENA 0x80400000u
typedef struct Objs {
    OSThread dflt, h, l, e1, e2;
    OSThreadQueue qH, qA, qM, qL;
    OSAlarm alarm, periodic;
    u8 stacks[5][0x1000]; /* pilas "del juego": solo se registran (magia en stackEnd) */
} Objs;
static Objs* o;

static char logbuf[512];
static void LOG(const char* s) {
    strcat(logbuf, s);
    strcat(logbuf, " ");
}

/* RKO (22/10/26 16:01) — T7.1: FPSCR.NI es gos_fp_ni (PPC_GET_NI) y PPC_SET_NI pone además el «flush to zero» del host,
 * que las operaciones de C necesitan y cada corrutina hereda de quien la crea: los dos tienen que coincidir en todo hilo. */
static int ftz_on(void) {
    volatile f32 tiny = 1e-38f, k = 0.01f;
    return tiny * k == 0.0f; /* resultado subnormal → 0 solo con FTZ */
}
static int ni_ok(int want) { return PPC_GET_NI() == want && ftz_on() == want; }

static void alarm_handler(OSAlarm* a, void* ctx) {
    (void)a, (void)ctx;
    char b[32];
    snprintf(b, sizeof(b), "A@%lld", (long long)OSGetTime());
    LOG(b);
    CHECK(OSGetCurrentThread() == NULL); /* ocioso: sin hilo actual, como en la consola */
    OSWakeupThread(&o->qA);
    OSWakeupThread(&o->qM);
}

static void* fh_full(void* arg) {
    (void)arg;
    LOG("H1");
    OSSleepThread(&o->qH);
    LOG("H2");
    OSCreateAlarm(&o->alarm);
    OSSetAlarm(&o->alarm, 1000, alarm_handler);
    OSSleepThread(&o->qA);
    LOG("H3");
    return NULL;
}

static void* fl(void* arg) {
    (void)arg;
    CHECK(ni_ok(1)); /* los hilos del juego corren con NI=1 (y el FTZ del host heredado) */
    LOG("L1");
    for (;;) OSSleepThread(&o->qL);
    return NULL;
}

static void* fe(void* arg) {
    char b[8];
    snprintf(b, sizeof(b), "E%da", (int)(uintptr_t)arg);
    LOG(b);
    OSYieldThread();
    snprintf(b, sizeof(b), "E%db", (int)(uintptr_t)arg);
    LOG(b);
    return arg;
}

static int periodic_count;
static void periodic_handler(OSAlarm* a, void* ctx) {
    (void)a, (void)ctx;
    periodic_count++;
}

static void game_main(void) {
    char b[32];
    s32 v = 0;
    LOG("M1");
    CHECK(ni_ok(1)); /* OSInit → modo no IEEE (variable y FTZ del host) */
    CHECK(DP(OSThread, 0x80000000u) != NULL); /* DP en la ventana */
    CHECK(OSGetCurrentThread() == &o->dflt);
    typedef struct DISC_STRUCT BeWord {
        u32 v;
    } BeWord;
    CHECK(DP(BeWord, 0x800000E4u)->v == GADDR(&o->dflt)); /* __OSCurrentThread en memoria baja */

    OSCreateThread(&o->h, fh_full, NULL, o->stacks[0] + 0x1000, 0x1000, 10, 0);
    OSCreateThread(&o->l, fl, NULL, o->stacks[1] + 0x1000, 0x1000, 20, 0);
    OSCreateThread(&o->e1, fe, (void*)1, o->stacks[2] + 0x1000, 0x1000, 16, 0);
    OSCreateThread(&o->e2, fe, (void*)2, o->stacks[3] + 0x1000, 0x1000, 16, 0);
    CHECK(DP(BeWord, GADDR(o->stacks[0]))->v == OS_THREAD_STACK_MAGIC);
    CHECK(OSIsThreadSuspended(&o->h));

    OSResumeThread(&o->h);  /* prioridad 10 < 16: preempción inmediata */
    LOG("M2");
    OSResumeThread(&o->l);  /* 20: no corre todavía */
    LOG("M3");
    OSResumeThread(&o->e1);
    OSResumeThread(&o->e2); /* misma prioridad: sin preempción */
    LOG("M4");
    OSYieldThread();        /* round-robin: E1, E2 y vuelta a main */
    LOG("M5");
    /* H despierta y preempta. OJO (semántica del SDK): SelectThread encola al hilo preemptado AL FINAL de su cola
     * (SetRun), así que main queda detrás de E1 y E2: cuando H duerme corren E1b y E2b antes de volver a main. */
    OSWakeupThread(&o->qH);
    LOG("M6");
    CHECK(OSJoinThread(&o->e1, &v) == 1); /* E1 ya terminó (ver arriba) */
    snprintf(b, sizeof(b), "M7:%d", (int)v);
    LOG(b);
    CHECK(OSJoinThread(&o->e2, &v) == 1); /* E2 ya estaba terminado */
    snprintf(b, sizeof(b), "M8:%d", (int)v);
    LOG(b);
    OSSleepThread(&o->qM); /* corre L (20) y duerme; ocioso → salta a la alarma (t=1000) → H y main */
    snprintf(b, sizeof(b), "M9:%lld", (long long)OSGetTime());
    LOG(b);
    OSCancelThread(&o->l);
    CHECK(OSIsThreadTerminated(&o->l) && OSIsThreadTerminated(&o->h));
    LOG("M10");
    OSCreateThread(&o->e1, fe, (void*)3, o->stacks[2] + 0x1000, 0x1000, 16, 0); /* reutiliza el OSThread */
    OSResumeThread(&o->e1);
    CHECK(OSJoinThread(&o->e1, &v) == 1); /* hilo vivo: main duerme, E3 corre entero, main vuelve */
    snprintf(b, sizeof(b), "M10b:%d", (int)v);
    LOG(b);
    OSCreateAlarm(&o->periodic);
    OSSetPeriodicAlarm(&o->periodic, OSGetTime() + 100, 100, periodic_handler);
    gos_advance(350); /* dispara en 1100, 1200 y 1300 */
    OSCancelAlarm(&o->periodic);
    gos_advance(1000);
    snprintf(b, sizeof(b), "M11:%d@%lld", periodic_count, (long long)OSGetTime());
    LOG(b);
}

static const char* EXPECTED =
    "M1 H1 M2 M3 M4 E1a E2a M5 H2 E1b E2b M6 M7:1 M8:2 L1 A@1000 H3 M9:1000 M10 E3a E3b M10b:3 M11:3@2350 ";

static void run_once(char* out) {
    memset(gmem_host(ARENA), 0, sizeof(Objs));
    o = gmem_host(ARENA);
    logbuf[0] = 0;
    periodic_count = 0;
    gos_init(GADDR(&o->dflt));
    gos_run_main(game_main);
    strcpy(out, logbuf);
}

int main(void) {
    CHECK(gmem_init() == 0);
    if (fails) return 1;
    char r1[512], r2[512];
    PPC_SET_NI(0);
    CHECK(ni_ok(0));
    run_once(r1);
    CHECK(ni_ok(1)); /* gos_init corrió en el hilo del host */
    printf("registro: %s\n", r1);
    CHECK(!strcmp(r1, EXPECTED));
    CHECK(gstack_in_use() == 0);
    run_once(r2);
    CHECK(!strcmp(r1, r2)); /* determinista */
    CHECK(gstack_in_use() == 0);
    gmem_shutdown();
    if (fails) {
        fprintf(stderr, "esperado: %s\ntest_gos: %d fallo(s)\n", EXPECTED, fails);
        return 1;
    }
    printf("test_gos: OK\n");
    return 0;
}
