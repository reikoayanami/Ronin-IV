/* RKO (26/09/26 15:40) — T4.4: reproduce contra el OSAlloc del port la traza de la API OSAlloc grabada en el juego
 * real (recomp + tools/recomp/mods/alloc_trace) y compara cada valor devuelto.
 *   test_alloc ISO TRAZA.tsv
 * La traza puede traer llamadas duplicadas (el recomp ejecuta algún tramo por su vía de respaldo y el gancho salta
 * dos veces): como estas funciones no se anidan, un `call` idéntico con otro abierto o un `ret` sin `call`
 * abierto se descartan.
 * Además, el gancho se pierde algunas llamadas a OSSetArenaLo (función de 8 B en el mismo tramo de respaldo; es la
 * única que escribe __OSArenaLo, comprobado en el DOL). Por eso, SOLO en el primer OSAllocFromArenaLo tras
 * OSInitAlloc/OSSetArena* (o al principio) se permite resincronizar ArenaLo con el valor del juego; se cuenta y
 * todo lo demás debe coincidir exactamente. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "guestmem.h"
#include "os/gos.h"

typedef struct {
    char fn[32];
    u32 r[4];
} Call;

static void* P(u32 a) { return a ? gmem_host(a) : NULL; }
static u32 U(void* p) { return gmem_guest(p); } /* RKO (07/11/26 12:34) — T7.12b (A): gmem_guest, también con base variable */

int main(int argc, char** argv) {
    if (argc < 3) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    FILE* f = fopen(argv[2], "r");
    if (!f) {
        perror(argv[2]);
        return 1;
    }
    char line[256], ev[8], fn[32];
    Call open = {0};
    int has_open = 0;
    unsigned calls = 0, checked = 0, bad = 0, dup = 0, allocs = 0, frees = 0, resync = 0;
    int resync_ok = 1;
    fgets(line, sizeof(line), f); /* cabecera */
    while (fgets(line, sizeof(line), f)) {
        unsigned long n;
        u32 r[4];
        if (sscanf(line, "%lu\t%7s\t%31s\t%x\t%x\t%x\t%x", &n, ev, fn, &r[0], &r[1], &r[2], &r[3]) != 7) continue;
        if (!strcmp(ev, "call")) {
            if (has_open && !strcmp(open.fn, fn) && !memcmp(open.r, r, sizeof(r))) {
                dup++;
                continue;
            }
            if (has_open) {
                fprintf(stderr, "traza: %s abierta al llamar a %s (n=%lu)\n", open.fn, fn, n);
                return 1;
            }
            strcpy(open.fn, fn);
            memcpy(open.r, r, sizeof(r));
            has_open = 1;
            continue;
        }
        if (!has_open) {
            dup++;
            continue;
        }
        has_open = 0;
        calls++;
        u32 got = 0;
        int cmp = 1;
        const u32* a = open.r;
        if (!strcmp(fn, "OSInitAlloc")) resync_ok = 1, got = U(OSInitAlloc(P(a[0]), P(a[1]), (int)a[2]));
        else if (!strcmp(fn, "OSCreateHeap")) got = (u32)OSCreateHeap(P(a[0]), P(a[1]));
        else if (!strcmp(fn, "OSDestroyHeap")) OSDestroyHeap((int)a[0]), cmp = 0;
        else if (!strcmp(fn, "OSSetCurrentHeap")) got = (u32)OSSetCurrentHeap((int)a[0]);
        else if (!strcmp(fn, "OSAllocFromHeap")) got = U(OSAllocFromHeap((int)a[0], a[1])), allocs++;
        else if (!strcmp(fn, "OSFreeToHeap")) OSFreeToHeap((int)a[0], P(a[1])), cmp = 0, frees++;
        else if (!strcmp(fn, "OSAllocFromArenaLo")) {
            u32 lo = U(OSGetArenaLo());
            got = U(OSAllocFromArenaLo(a[0], a[1]));
            if (got != r[0] && resync_ok) { /* OSSetArenaLo no registrado justo antes */
                OSSetArenaLo(P(r[0]));
                got = U(OSAllocFromArenaLo(a[0], a[1]));
                resync++;
                printf("  resincronizado ArenaLo en n=%lu: 0x%08X → 0x%08X\n", n, lo, r[0]);
            }
            resync_ok = 0;
        }
        else if (!strcmp(fn, "OSSetArenaLo")) OSSetArenaLo(P(a[0])), cmp = 0, resync_ok = 1;
        else if (!strcmp(fn, "OSSetArenaHi")) OSSetArenaHi(P(a[0])), cmp = 0, resync_ok = 1;
        else {
            fprintf(stderr, "traza: función desconocida %s\n", fn);
            return 1;
        }
        if (cmp) {
            checked++;
            if (got != r[0] && bad++ < 10)
                fprintf(stderr, "  n=%lu %s(0x%08X, 0x%08X): port 0x%08X, juego 0x%08X\n", n, fn, a[0], a[1], got, r[0]);
        }
    }
    fclose(f);
    printf("OSAlloc: %u llamadas (%u OSAllocFromHeap, %u OSFreeToHeap), %u valores comparados, %u distintos, "
           "%u eventos duplicados descartados, %u resincronizaciones de ArenaLo\n", calls, allocs, frees, checked, bad, dup,
           resync);
    gmem_shutdown();
    printf("test_alloc: %s\n", bad || !checked ? "FALLO" : "OK");
    return bad || !checked;
}
