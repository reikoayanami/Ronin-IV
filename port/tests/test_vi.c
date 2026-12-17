/* RKO (26/09/26 16:20) — T4.4: retrace de VI virtual: frames exactos, orden callbacks/hilos y alarma entre frames. */
/* RKO (22/11/26 23:53) — T8.19 (B): VIGetNextField: el campo que viene alterna con cada retrace (1 antes del primero y tras los pares, 0 tras los
 * impares) y se invierte con HorVer.AdjustedDispPosY impar (RAM de consola 0x802454A2), como el asm del SDK. */
#include <stdio.h>
#include <string.h>

#include "coro.h"
#include "guestmem.h"
#include "os/gos.h"

#define ARENA 0x80400000u
typedef struct Objs {
    OSThread dflt, worker;
    OSAlarm mid;
} Objs;
static Objs* o;
static u32 nf[7]; /* RKO (22/11/26 23:53) — T8.19 (B): VIGetNextField antes del 1.er retrace y tras cada uno; [6] con HorVer impar */
u32 VIGetNextField(void);
static char logbuf[512];
static void LOG(const char* fmt, long long v) {
    char b[48];
    snprintf(b, sizeof(b), fmt, v);
    strcat(logbuf, b);
    strcat(logbuf, " ");
}

static void pre(u32 n) { LOG("pre%lld", n); }
static void post(u32 n) { LOG("post%lld", n); }
static void mid_alarm(OSAlarm* a, void* c) {
    (void)a, (void)c;
    LOG("A@%lld", OSGetTime());
}

static void* worker(void* arg) {
    (void)arg;
    LOG("Wstart", 0);
    for (int i = 1; i <= 3; i++) {
        VIWaitForRetrace();
        LOG("W%lld", i);
    }
    return NULL;
}

static void game_main(void) {
    VIInit();
    VISetPreRetraceCallback(pre);
    VISetPostRetraceCallback(post);
    OSCreateThread(&o->worker, worker, NULL, NULL, 0, 20, 1);
    OSResumeThread(&o->worker);
    OSCreateAlarm(&o->mid);
    OSSetAlarm(&o->mid, VI_FIELD_TICKS * 3 / 2, mid_alarm);
    nf[0] = VIGetNextField();
    for (int f = 1; f <= 5; f++) {
        VIWaitForRetrace();
        nf[f] = VIGetNextField();
        LOG("M%lld", f);
        if (f == 1) LOG("@%lld", OSGetTime());
    }
    LOG("end@%lld", OSGetTime());
    DP(gu16, 0x802454A2u)->v = 1; /* HorVer.AdjustedDispPosY impar */
    nf[6] = VIGetNextField();
    DP(gu16, 0x802454A2u)->v = 0;
}

int main(void) {
    if (gmem_init() != 0) return 1;
    o = gmem_host(ARENA);
    memset(o, 0, sizeof(*o));
    gos_init(GADDR(&o->dflt));
    gos_run_main(game_main);
    printf("registro: %s\n", logbuf);
    const char* exp = "Wstart pre1 post1 M1 @675675 W1 A@1013512 pre2 post2 M2 W2 pre3 post3 M3 W3 "
                      "pre4 post4 M4 pre5 post5 M5 end@3378375 ";
    int ok = !strcmp(logbuf, exp) && VIGetRetraceCount() == 5 && gstack_in_use() == 0;
    if (!ok) fprintf(stderr, "esperado: %s\n", exp);
    { /* RKO (22/11/26 23:53) — T8.19 (B) */
        static const u32 nf_exp[7] = {1, 0, 1, 0, 1, 0, 1};
        printf("VIGetNextField: %u %u %u %u %u %u | HorVer impar: %u\n", nf[0], nf[1], nf[2], nf[3], nf[4], nf[5], nf[6]);
        if (memcmp(nf, nf_exp, sizeof nf)) {
            fprintf(stderr, "VIGetNextField: esperado 1 0 1 0 1 0 | 1\n");
            ok = 0;
        }
    }
    gmem_shutdown();
    printf("test_vi: %s\n", ok ? "OK" : "FALLO");
    return !ok;
}
