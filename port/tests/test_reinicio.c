/* RKO (17/11/26 14:46) — T8.7 (C): el reinicio en caliente del port (OSResetSystem → gos_reiniciar → gos_run_main vuelve → scon4_reinicio →
 * gos_init y gos_run_main otra vez; port/src/core/reinicio.c). Con la ISO (el DOL de verdad):
 *   1. la RAM tras scon4_reinicio es la de un arranque en frío (MEM1 y la ventana de pilas, byte a byte);
 *   2. un main con un hilo más, una alarma periódica y otra suelta reinicia desde el hilo secundario (con forceMenu: código 0): gos_run_main
 *      vuelve, no queda ninguna pila en uso, las alarmas de antes no vuelven a dispararse y el hilo abandonado no se reanuda;
 *   3. tras el reinicio, OSGetResetCode = 0x80000000, OSInit vuelve a hacerse (arena y ClearArena) y la hora virtual sigue;
 *   4. otro reinicio desde el hilo principal con OSResetSystem(0, 7, 0): código 0x80000007; un main que acaba no pide reinicio;
 *   5. todo dos veces en el mismo proceso, con el mismo registro (determinista). */
#include <stdio.h>
#include <string.h>

#include "boot.h"
#include "coro.h"
#include "dolvars.h"
#include "game/sdk.h"
#include "guest/gmem.h"
#include "guestmem.h"
#include "os/gos.h"
#include "reinicio.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define ARENA 0x80400000u /* dentro de la arena del juego (la borra el reinicio) */
typedef struct Objs {
    OSThread t;
    OSThreadQueue q;
    OSAlarm periodica, suelta;
} Objs;
static Objs* o;

static char reg[1024];
static int disparos, tras_reset;
static OSTime hora_reset;
static u32 codigo_visto;
static u32 arena_lo;

static void LOG(const char* s) {
    strncat(reg, s, sizeof(reg) - strlen(reg) - 2);
    strcat(reg, " ");
}

static u64 fnv(const u8* p, u32 n) {
    u64 h = 0xCBF29CE484222325ull;
    for (u32 i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

static void al(OSAlarm* a, void* c) {
    (void)a, (void)c;
    disparos++;
}

static void* secundario(void* arg) {
    (void)arg;
    LOG("S1");
    OSSleepThread(&o->q); /* lo despierta main */
    LOG("S2");
    hora_reset = OSGetTime();
    OSResetSystem(1, 0x55, 1); /* forceMenu: el código pasa a 0 */
    tras_reset = 1;            /* no debe llegar */
    return NULL;
}

static void main1(void) {
    o = DP(Objs, ARENA);
    memset(o, 0, sizeof(*o));
    codigo_visto = OSGetResetCode();
    LOG("M1");
    OSInitThreadQueue(&o->q);
    OSCreateAlarm(&o->periodica);
    OSSetPeriodicAlarm(&o->periodica, OSGetTime() + 1000, 1000, al);
    OSCreateAlarm(&o->suelta);
    OSSetAlarm(&o->suelta, 1000000000, al); /* vence mucho después del reinicio */
    OSCreateThread(&o->t, secundario, NULL, gmem_host(ARENA + 0x10000), 0x8000, 8, 0);
    OSResumeThread(&o->t);
    LOG("M2");
    gos_advance(5000);
    OSWakeupThread(&o->q);
    LOG("M3"); /* no debe llegar: el secundario (prioridad 8) reinicia antes de volver aquí */
    tras_reset = 1;
}

static void main2(void) {
    codigo_visto = OSGetResetCode();
    LOG("N1");
    CHECK(OSGetTime() >= hora_reset); /* la hora sigue */
    memset(gmem_host(0x80300000u), 0xAB, 0x100);
    OSInit(); /* vuelve a hacerse tras el reinicio */
    arena_lo = GADDR(OSGetArenaLo());
    CHECK(*(u8*)gmem_host(0x80300000u) == 0); /* ClearArena con el bit 31 y sin región guardada */
    hora_reset = OSGetTime();
    OSResetSystem(0, 7, 0);
    tras_reset = 1;
}

static void main3(void) {
    codigo_visto = OSGetResetCode();
    LOG("P1");
}

static u64 h_mem1, h_pilas;

static int una_vez(const char* iso, char* salida, size_t n) {
    u64 a, b;

    reg[0] = 0;
    disparos = tras_reset = 0;
    gos_init(DV_ADDR_DefaultThread_80244BD0);
    gos_run_main(main1);
    CHECK(gos_reinicio_pedido() == 1);
    CHECK(gos_reinicio_pedido() == 0); /* se olvida al leerlo */
    CHECK(gstack_in_use() == 0);
    CHECK(codigo_visto == 0 || codigo_visto == 0x80000007u); /* en frío (1.ª vuelta) o el de la vuelta anterior */
    CHECK(!tras_reset);
    CHECK(scon4_reinicio(iso) == 0);
    a = fnv(gmem_host(GMEM_BASE), GMEM_MEM1_SIZE);
    b = fnv(gmem_host(GMEM_STACK_BASE), GMEM_MAP_SIZE - GMEM_MEM1_SIZE);
    CHECK(a == h_mem1 && b == h_pilas); /* la RAM de un arranque en frío */
    {
        int d = disparos;
        gos_init(DV_ADDR_DefaultThread_80244BD0);
        CHECK(OSGetTime() == hora_reset); /* gos_init conserva la hora del reinicio */
        gos_advance(2000000000); /* las alarmas de antes ya no existen */
        CHECK(disparos == d);
    }
    gos_run_main(main2);
    CHECK(gos_reinicio_pedido() == 1);
    CHECK(codigo_visto == 0x80000000u && arena_lo == 0x8028C580u);
    CHECK(!tras_reset && gstack_in_use() == 0);
    CHECK(scon4_reinicio(iso) == 0);
    gos_init(DV_ADDR_DefaultThread_80244BD0);
    CHECK(OSGetTime() == hora_reset);
    gos_run_main(main3);
    CHECK(gos_reinicio_pedido() == 0); /* main acabó: no hay reinicio */
    CHECK(codigo_visto == 0x80000007u);
    /* deja la máquina para la vuelta siguiente: otra vez en frío salvo el código (el de la última vuelta) */
    if (scon4_reinicio(iso) != 0) return -1;
    snprintf(salida, n, "%s| disparos=%d", reg, disparos);
    return 0;
}

int main(int argc, char** argv) {
    char r1[1100], r2[1100];

    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    {
        BootState bs;
        if (boot_from_iso(argv[1], &bs) != 0) return 1;
    }
    h_mem1 = fnv(gmem_host(GMEM_BASE), GMEM_MEM1_SIZE);
    h_pilas = fnv(gmem_host(GMEM_STACK_BASE), GMEM_MAP_SIZE - GMEM_MEM1_SIZE);
    if (una_vez(argv[1], r1, sizeof r1) != 0 || una_vez(argv[1], r2, sizeof r2) != 0) return 1;
    printf("registro: %s\n", r1);
    CHECK(strcmp(r1, "M1 S1 M2 S2 N1 P1 | disparos=5") == 0);
    CHECK(strcmp(r1, r2) == 0);
    printf("test_reinicio: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
