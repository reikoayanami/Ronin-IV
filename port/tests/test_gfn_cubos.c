/* RKO (27/11/26 07:24) — T9.5 (B): prueba EXHAUSTIVA de O5 (gfn_by_guest / gfn_host_of por cubos, port/src/guestfn.c) contra la búsqueda de HOY
 * (la binaria de T4.3, copiada aquí tal cual de HEAD 2ba6f63). Uso: test_gfn_cubos main.dol [--todo]
 *   - toda dirección (cada byte) de las secciones de texto del DOL (cabecera leída por dol_load), con 256 B de margen a cada lado;
 *   - toda dirección de la RAM de consola 0x80000000-0x817FFFFF (cada byte: también las de datos, las de no-función y la cueva de SCON4);
 *   - 0x00000000-0x000FFFFF, 0x7FF00000-0x7FFFFFFF, 0x81800000-0x818FFFFF, 0xFFE00000-0xFFEFFFFF y las sintéticas (0xFFF00000…: tres
 *     funciones del port registradas con gfn_guest_of y la vuelta de 64 KiB después);
 *   - con --todo, los 2^32 valores (fuera de ctest: ≈ 1-3 min);
 *   - cada entrada de gfn_table se encuentra a sí misma (la primera si hubiera repetidas) y sale el reparto de entradas por cubo.
 * Lo que se compara: el puntero GuestFn* de gfn_by_guest (la misma entrada, no solo la misma dirección) y el void* de gfn_host_of. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "dolload.h"
#include "guestfn.h"
#include "guestmem.h"

/* ---- la búsqueda de hoy (HEAD 2ba6f63, guestfn.c), sin tocar ---- */
static const GuestFn* ref_by_guest(uint32_t addr) {
    unsigned lo = 0, hi = gfn_count;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (gfn_table[mid].addr < addr) lo = mid + 1;
        else hi = mid;
    }
    return lo < gfn_count && gfn_table[lo].addr == addr ? &gfn_table[lo] : NULL;
}
/* gfn_host_of de hoy: las sintéticas con la lista que se registra en main (synth[] es privada de guestfn.c; gfn_guest_of las da en orden) */
static void* ref_synth[3];
static unsigned ref_nsynth;
static void* ref_host_of(uint32_t guest) {
    if (!guest) return NULL;
    if (guest >= GFN_SYNTH_BASE) {
        unsigned i = (guest - GFN_SYNTH_BASE) / 4;
        return i < ref_nsynth ? ref_synth[i] : NULL;
    }
    const GuestFn* f = ref_by_guest(guest);
    return f ? f->host : NULL;
}

static unsigned long long comparadas, encontradas, distintas;
static void una(uint32_t a) {
    const GuestFn* r = ref_by_guest(a);
    const GuestFn* n = gfn_by_guest(a);
    void* rh = ref_host_of(a);
    void* nh = gfn_host_of(a);
    comparadas++;
    encontradas += r != NULL;
    if (r != n || rh != nh) {
        if (distintas++ < 20)
            fprintf(stderr, "DISTINTA 0x%08X: by_guest hoy %p cubos %p; host_of hoy %p cubos %p\n", a, (const void*)r, (const void*)n, rh, nh);
    }
}
static void rango(uint32_t desde, uint32_t hasta_incl) {
    for (uint32_t a = desde;; a++) {
        una(a);
        if (a == hasta_incl) break;
    }
}

static void f_sint0(void) {}
static void f_sint1(void) {}
static void f_sint2(void) {}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    int todo = argc > 2 && !strcmp(argv[2], "--todo");
    if (gmem_init() != 0) return 1;
    DolInfo di;
    if (dol_load(argv[1], &di, 1) != 0) return 1;
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    /* sintéticas: tres funciones del port sin dirección en el DOL */
    void* fs[3] = {(void*)f_sint0, (void*)f_sint1, (void*)f_sint2};
    for (unsigned k = 0; k < 3; k++) {
        uint32_t g = gfn_guest_of(fs[k]);
        if (g != GFN_SYNTH_BASE + 4 * k) { fprintf(stderr, "FALLO: sintética %u = 0x%08X\n", k, g); return 1; }
        ref_synth[ref_nsynth++] = fs[k];
    }

    /* 1) cada entrada de la tabla */
    unsigned mal = 0;
    for (unsigned i = 0; i < gfn_count; i++) {
        unsigned p = i;
        while (p > 0 && gfn_table[p - 1].addr == gfn_table[i].addr) p--;
        if (gfn_by_guest(gfn_table[i].addr) != &gfn_table[p] || gfn_host_of(gfn_table[i].addr) != gfn_table[p].host) mal++;
    }
    /* reparto de entradas por cubo de 64 B (informativo) */
    unsigned maxc = 0, cnt = 0;
    for (unsigned i = 0; i < gfn_count; i++) {
        cnt = (i > 0 && ((gfn_table[i].addr - gfn_table[0].addr) >> 6) == ((gfn_table[i - 1].addr - gfn_table[0].addr) >> 6)) ? cnt + 1 : 1;
        if (cnt > maxc) maxc = cnt;
    }

    /* 2) el texto del DOL, byte a byte */
    unsigned long long en_texto = 0, fn_texto = 0;
    for (unsigned s = 0; s < 7; s++) {
        if (!di.text[s].size) continue;
        unsigned long long c0 = comparadas, e0 = encontradas;
        rango(di.text[s].addr - 256, di.text[s].addr + di.text[s].size - 1 + 256);
        en_texto += comparadas - c0;
        fn_texto += encontradas - e0;
        printf("texto %u: 0x%08X-0x%08X (%u B + márgenes): %llu direcciones, %llu funciones\n", s, di.text[s].addr,
               di.text[s].addr + di.text[s].size - 1, di.text[s].size, comparadas - c0, encontradas - e0);
    }
    /* 3) la RAM de consola entera y las fronteras */
    rango(0x80000000u, 0x817FFFFFu);
    rango(0x00000000u, 0x000FFFFFu);
    rango(0x7FF00000u, 0x7FFFFFFFu);
    rango(0x81800000u, 0x818FFFFFu);
    rango(0xFFE00000u, 0xFFEFFFFFu);
    rango(GFN_SYNTH_BASE, GFN_SYNTH_BASE + 0xFFFFu);
    rango(0xFFFF0000u, 0xFFFFFFFFu);
    /* 4) --todo: los 2^32 */
    if (todo) rango(0x00000000u, 0xFFFFFFFFu);

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double s = (double)(t1.tv_sec - t0.tv_sec) + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-9;

    /* microbanco informativo: las 5312 direcciones de función, 200 vueltas */
    volatile uintptr_t sumidero = 0;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (unsigned v = 0; v < 200; v++)
        for (unsigned i = 0; i < gfn_count; i++) sumidero += (uintptr_t)ref_host_of(gfn_table[i].addr);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double tr = ((double)(t1.tv_sec - t0.tv_sec) * 1e9 + (double)(t1.tv_nsec - t0.tv_nsec)) / (200.0 * gfn_count);
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (unsigned v = 0; v < 200; v++)
        for (unsigned i = 0; i < gfn_count; i++) sumidero += (uintptr_t)gfn_host_of(gfn_table[i].addr);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double tn = ((double)(t1.tv_sec - t0.tv_sec) * 1e9 + (double)(t1.tv_nsec - t0.tv_nsec)) / (200.0 * gfn_count);
    (void)sumidero;

    printf("DOL %s (%s): %u funciones en gfn_table, %u mal en la tabla; cubos %u B, hasta %u entradas por cubo de 64 B\n",
           dol_variant_name(di.variant), argv[1], gfn_count, mal, gfn_cubos_bytes(), maxc);
    printf("texto del DOL: %llu direcciones, %llu funciones; en total %llu direcciones comparadas%s, %llu funciones, %llu DISTINTAS (%.1f s)\n",
           en_texto, fn_texto, comparadas, todo ? " (con los 2^32)" : "", encontradas, distintas, s);
    printf("microbanco (las %u direcciones de función × 200): hoy %.1f ns, cubos %.1f ns por gfn_host_of\n", gfn_count, tr, tn);
    int ok = !mal && !distintas && gfn_cubos_bytes() > 0 && fn_texto >= gfn_count;
    printf("test_gfn_cubos: %s\n", ok ? "OK" : "FALLO");
    return ok ? 0 : 1;
}
