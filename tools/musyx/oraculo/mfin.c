/* RKO (18/11/26 23:32) — T8.10 (A): pasado de build/t89/c/ a tools/musyx/oraculo/; bateria.sh lo compila en la carpeta de salida (mfin.so, sin versionar). */
/* RKO (18/11/26 20:43) — T8.9 (C): biblioteca de LD_PRELOAD para la batería de MusyX (build/t89/c/bateria.sh). Al salir (exit: el tope SCON4_MAX_FRAMES), una
 * línea MUSYX-FIN en stderr con los FNV-1a de la ARAM de MusyX (0x4000-0x604000, gos_aram_host por dlsym), la .bss de MusyX (0x8025BF50-0x80276920),
 * su .sbss (0x80277AE8-0x80277C98) y su .sdata (0x80276FB8-0x80276FD4), y el estado de la DSP virtual (gos_dsp: fase, listas, interrupciones, raros).
 * Vale con el binario híbrido y con el normal; solo lee, después de la última línea del SCON4_PAD_LOG (patrón de build/t86/c/tfin.c). En linux-gcc la
 * dirección de consola es el puntero del host (ADR 003). */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>

typedef unsigned char* (*aram_fn)(uint32_t a);
typedef unsigned char* (*dsp_fn)(void);

static uint32_t fnv(const unsigned char* p, uint32_t n) {
    uint32_t h = 2166136261u;
    for (uint32_t i = 0; i < n; i++) h = (h ^ p[i]) * 16777619u;
    return h;
}
static uint32_t rd32(const unsigned char* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static const unsigned char* G(uint32_t a) { return (const unsigned char*)(uintptr_t)a; }

static aram_fn ar;
static dsp_fn ds;

static int mapeada(uintptr_t a, size_t n) {
    unsigned char v[64];
    uintptr_t p = a & ~(uintptr_t)4095;
    return n / 4096 + 2 <= sizeof v && mincore((void*)p, (a + n + 4095 - p) & ~(size_t)4095, v) == 0;
}

static void mfin(void) {
    const unsigned char* d;
    /* solo en scon4-core y con la RAM de consola puesta (LD_PRELOAD también entra en setarch y timeout) */
    if (!ar || !ds || !mapeada(0x80276000u, 0x2000)) return;
    d = ds();
    fprintf(stderr, "MUSYX-FIN f=%u aram=%08X bss=%08X sbss=%08X sdata=%08X dsp: fase=%u listas=%u ints=%u raros=%u arranque=%u\n", rd32(G(0x80223460u)),
            fnv(ar(0x4000u), 0x600000u), fnv(G(0x8025BF50u), 0x80276920u - 0x8025BF50u), fnv(G(0x80277AE8u), 0x80277C98u - 0x80277AE8u),
            fnv(G(0x80276FB8u), 0x80276FD4u - 0x80276FB8u), d[0x32], rd32(d + 0x44), rd32(d + 0x58), rd32(d + 0x54), rd32(d + 0x38));
}

__attribute__((constructor)) static void mfin_ini(void) {
    ar = (aram_fn)dlsym(RTLD_DEFAULT, "gos_aram_host");
    ds = (dsp_fn)dlsym(RTLD_DEFAULT, "gos_dsp");
    atexit(mfin);
}
