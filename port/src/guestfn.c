/* RKO (26/09/26 11:40) — T4.3: búsquedas en la tabla de funciones y runtime de los stubs UNIMPL. */
#define _GNU_SOURCE
#include "guestfn.h"

#include <dlfcn.h>
#include <execinfo.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* RKO (27/11/26 07:23) — T9.5 (B): O5 (docs/f9/simulacion.md). gfn_host_of (cada GFNCALL: callbacks de HSD, m40 de PObjDisp…) era el 2,5-3,3 %
 * del frame en i686 por esta búsqueda binaria en ≈ 5312 entradas (13 pasos con saltos que la CPU no adivina). Ahora, CUBOS: la ventana
 * [primera función, última función] se parte en cubos de 2^GFN_CUBO_BITS = 64 bytes y gfn_cubo[b] guarda el índice de la primera
 * entrada de gfn_table con addr >= base del cubo b (lower_bound de la base). Para una dirección del cubo b se avanza desde ahí mientras
 * addr de la entrada < dirección: es el MISMO lower_bound que hacía la búsqueda binaria (la primera entrada >= dirección; con la tabla
 * ordenada, las entradas entre la base del cubo y la dirección son justo las que se saltan), así que el resultado es idéntico para
 * TODA dirección de 32 bits: dentro de la ventana, por eso; por debajo de la primera función o por encima del último cubo, NULL (la
 * búsqueda binaria tampoco encontraba igualdad allí). Cubos de 64 B: ≈ 32 400 cubos × 2 B ≈ 63 KiB (la tabla directa por palabra
 * serían ≈ 1 MiB), como mucho 9 entradas por cubo en G4NJDA y casi siempre 0-1 pasos. La tabla sale de gfn_table al arrancar (el
 * mismo sitio que la búsqueda); si gfn_table no estuviera ordenada, tuviera más de 65535 entradas o faltara memoria, se queda la
 * búsqueda binaria de siempre. Se construye en un constructor (antes de main y de cualquier hilo) y, por si acaso, a la primera
 * llamada. Prueba exhaustiva contra la búsqueda de hoy: port/tests/test_gfn_cubos.c (texto de los dos DOL, 0x80000000-0x817FFFFF
 * entero en ctest; los 2^32 con --todo). */
#define GFN_CUBO_BITS 6
static const uint16_t* gfn_cubo;
static uint32_t gfn_cubo_lo, gfn_ncubos;
static int gfn_cubo_hecho;

/* la búsqueda de siempre (T4.3): la red si no hay cubos */
static const GuestFn* gfn_by_guest_bin(uint32_t addr) {
    unsigned lo = 0, hi = gfn_count;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (gfn_table[mid].addr < addr) lo = mid + 1;
        else hi = mid;
    }
    return lo < gfn_count && gfn_table[lo].addr == addr ? &gfn_table[lo] : NULL;
}

static void gfn_cubos_construir(void) {
    if (gfn_cubo_hecho) return;
    gfn_cubo_hecho = 1;
    if (!gfn_count || gfn_count > 0xFFFFu) return;
    for (unsigned i = 1; i < gfn_count; i++)
        if (gfn_table[i - 1].addr > gfn_table[i].addr) return;
    uint32_t lo = gfn_table[0].addr, n = ((gfn_table[gfn_count - 1].addr - lo) >> GFN_CUBO_BITS) + 1;
    uint16_t* c = malloc(n * sizeof(*c));
    if (!c) return;
    unsigned i = 0;
    for (uint32_t b = 0; b < n; b++) {
        uint32_t base = lo + (b << GFN_CUBO_BITS);
        while (i < gfn_count && gfn_table[i].addr < base) i++;
        c[b] = (uint16_t)i;
    }
    gfn_cubo_lo = lo;
    gfn_ncubos = n;
    gfn_cubo = c;
}

__attribute__((constructor)) static void gfn_cubos_al_arrancar(void) { gfn_cubos_construir(); }

/* T9.5 (B): bytes de la tabla de cubos (0 = sin cubos: búsqueda binaria); para la prueba y el banco */
unsigned gfn_cubos_bytes(void) {
    gfn_cubos_construir();
    return gfn_cubo ? (unsigned)(gfn_ncubos * sizeof(*gfn_cubo)) : 0;
}

const GuestFn* gfn_by_guest(uint32_t addr) {
    if (__builtin_expect(!gfn_cubo_hecho, 0)) gfn_cubos_construir();
    if (__builtin_expect(!gfn_cubo, 0)) return gfn_by_guest_bin(addr);
    uint32_t d = addr - gfn_cubo_lo; /* por debajo de la primera función da la vuelta: fuera */
    if ((d >> GFN_CUBO_BITS) >= gfn_ncubos) return NULL;
    unsigned i = gfn_cubo[d >> GFN_CUBO_BITS];
    while (i < gfn_count && gfn_table[i].addr < addr) i++;
    return i < gfn_count && gfn_table[i].addr == addr ? &gfn_table[i] : NULL;
}

const GuestFn* gfn_by_host(const void* host) {
    for (unsigned i = 0; i < gfn_count; i++)
        if (gfn_table[i].host == host) return &gfn_table[i];
    return NULL;
}

/* ---- punteros a función en RAM de consola ---- */
#define SYNTH_MAX 256
static void* synth[SYNTH_MAX];
static unsigned nsynth;

uint32_t gfn_guest_of(void* host) {
    if (!host) return 0;
    const GuestFn* f = gfn_by_host(host);
    if (f) return f->addr;
    for (unsigned i = 0; i < nsynth; i++)
        if (synth[i] == host) return GFN_SYNTH_BASE + 4 * i;
    if (nsynth == SYNTH_MAX) {
        fprintf(stderr, "gfn_guest_of: demasiadas funciones del port sin dirección en el DOL\n");
        abort();
    }
    synth[nsynth] = host;
    return GFN_SYNTH_BASE + 4 * nsynth++;
}

void* gfn_host_of(uint32_t guest) {
    if (!guest) return NULL;
    if (guest >= GFN_SYNTH_BASE) {
        unsigned i = (guest - GFN_SYNTH_BASE) / 4;
        return i < nsynth ? synth[i] : NULL;
    }
    const GuestFn* f = gfn_by_guest(guest);
    return f ? f->host : NULL;
}

/* ---- UNIMPL ---- */
static unsigned* hits; /* llamadas por índice de gfn_table */
static unsigned* first; /* RKO (26/09/26 20:50) — T5.8: orden de la primera llamada (1, 2…) para la frontera */
static unsigned next_first = 1;
static unsigned long long total_calls, max_calls;
static int mode = -1;  /* 0 strict, 1 tolerant */
/* RKO (29/10/26 11:14) — T5.77 (P4): stubs cuya dirección no está en gfn_table (la tabla es de G4NJDA): los bloques C2 de la
 * cueva de SCON4 que siguen en stub (port/src/os/scon4_cave.c). Antes no se contaban ni salían en el informe, así que el port
 * arrancaba SCON4 sin decir que se saltaba el desbloqueo (T5.76). Se cuentan aparte, con su nombre, y salen en el aviso de la
 * primera llamada y en SCON4_UNIMPL_REPORT en su sitio por dirección. En G4NJDA nunca hay ninguno: nada cambia. */
#define XUNIMPL_MAX 32
static struct {
    uint32_t addr;
    const char* name;
    unsigned hits, first;
} xunimpl[XUNIMPL_MAX];
static unsigned nxunimpl;

void gunimpl_report(void) {
    static int done;
    if (done++) return;
    const char* path = getenv("SCON4_UNIMPL_REPORT");
    FILE* f = path ? fopen(path, "w") : NULL;
    unsigned distinct = 0;
    if (f) fprintf(f, "direccion\tnombre\tllamadas\torden\n");
    /* T5.77 (P4): los de fuera de gfn_table, ordenados por dirección e intercalados con los de la tabla */
    for (unsigned a = 1; a < nxunimpl; a++)
        for (unsigned b = a; b > 0 && xunimpl[b - 1].addr > xunimpl[b].addr; b--) {
            __typeof__(xunimpl[0]) t = xunimpl[b];
            xunimpl[b] = xunimpl[b - 1];
            xunimpl[b - 1] = t;
        }
    unsigned x = 0;
    for (unsigned i = 0; i <= gfn_count; i++) {
        for (; x < nxunimpl && (i == gfn_count || xunimpl[x].addr < gfn_table[i].addr); x++) {
            distinct++;
            if (f) fprintf(f, "0x%08X\t%s\t%u\t%u\n", xunimpl[x].addr, xunimpl[x].name, xunimpl[x].hits, xunimpl[x].first);
        }
        if (i == gfn_count || !hits || !hits[i]) continue;
        distinct++;
        if (f) fprintf(f, "0x%08X\t%s\t%u\t%u\n", gfn_table[i].addr, gfn_table[i].name, hits[i], first[i]);
    }
    if (f) fclose(f);
    if (distinct) fprintf(stderr, "UNIMPL: %u funciones sin portar alcanzadas%s%s\n", distinct, path ? " → " : "",
                          path ? path : "");
}

/* RKO (11/12/26 06:44) — T9.18b (B): UNIMPL con nombres en la Vita. Allí no hay -rdynamic ni tabla de símbolos del módulo: el dladdr de
 * port/src/vita/compat/dlfcn.h dice siempre que no sabe. Quien llama a un stub suele ser una función del juego ya portada, y esas están
 * en gfn_table con su función del host: se toma la de dirección de host más alta que no pase de la de vuelta (sin contar los stubs
 * UNIMPL, que viven juntos en su sección) y se escribe «≈ nombre+desplazamiento». Es aproximado: si quien llama es código del port
 * fuera de la tabla, sale la función de la tabla que lo precede en el enlazado; por eso el «≈» y la dirección delante. Más de 64 KiB
 * de desplazamiento = no se fía (NULL). En Thumb el bit 0 de las direcciones no cuenta. Solo se usa la primera vez de cada stub. */
#define GFN_CERCANA_MAX 0x10000ul
#if defined(__arm__)
#define GFN_BIT_THUMB ((uintptr_t)1)
#else
#define GFN_BIT_THUMB ((uintptr_t)0)   /* en x86 una función puede empezar en dirección impar */
#endif
static const GuestFn* gfn_cercana(const void* p, unsigned long* off) {
    uintptr_t a = (uintptr_t)p & ~GFN_BIT_THUMB, mejor = 0;
    const GuestFn* g = NULL;
    for (unsigned i = 0; i < gfn_count; i++) {
        uintptr_t h = (uintptr_t)gfn_table[i].host & ~GFN_BIT_THUMB;
        if (h == 0 || h > a || h <= mejor || gfn_is_unimpl(&gfn_table[i])) continue;
        mejor = h, g = &gfn_table[i];
    }
    if (!g || a - mejor >= GFN_CERCANA_MAX) return NULL;
    *off = (unsigned long)(a - mejor);
    return g;
}

static const char* caller_name(void* caller, char* buf, size_t n) {
    Dl_info di;
    const GuestFn* g;
    unsigned long off;
    if (dladdr(caller, &di) && di.dli_sname) {
        g = gfn_by_host(di.dli_saddr);
        snprintf(buf, n, "%s+0x%lx%s%s", di.dli_sname, (unsigned long)((char*)caller - (char*)di.dli_saddr),
                 g ? " = DOL " : "", g ? g->name : "");
    } else if ((g = gfn_cercana(caller, &off)) != NULL) {
        snprintf(buf, n, "%p ≈ %s+0x%lx (la función portada más cercana por debajo, de la tabla del DOL)", caller, g->name, off);
    } else {
        snprintf(buf, n, "%p (enlaza con -rdynamic para ver el nombre)", caller);
    }
    return buf;
}

/* T5.49: llamadas a stubs y SEQ-UNIMPL (seqtrace.c); la guarda de pila de los manejadores de la VM mira si cambia */
unsigned int gunimpl_any_hits;

unsigned long long gunimpl_hit(uint32_t addr, const char* name, void* caller) {
    gunimpl_any_hits++;
    if (mode < 0) {
        const char* m = getenv("SCON4_UNIMPL");
        mode = m && !strcmp(m, "tolerant");
        hits = calloc(gfn_count, sizeof(*hits));
        first = calloc(gfn_count, sizeof(*first));
        const char* mx = getenv("SCON4_UNIMPL_MAX_CALLS"); /* tolerante: parar tras N llamadas a stubs */
        max_calls = mx ? strtoull(mx, NULL, 0) : 0;
        atexit(gunimpl_report);
    }
    char who[256];
    const GuestFn* g = gfn_by_guest(addr);
    unsigned idx = g ? (unsigned)(g - gfn_table) : 0;
    if (mode == 0) {
        fprintf(stderr, "UNIMPL (estricto): 0x%08X %s, llamada desde %s\n", addr, name,
                caller_name(caller, who, sizeof(who)));
        void* bt[32];
        backtrace_symbols_fd(bt, backtrace(bt, 32), STDERR_FILENO);
        abort();
    }
    if (g && hits[idx]++ == 0) {
        first[idx] = next_first++;
        fprintf(stderr, "UNIMPL (tolerante): 0x%08X %s, primera llamada desde %s\n", addr, name,
                caller_name(caller, who, sizeof(who)));
    }
    if (!g) { /* T5.77 (P4): fuera de gfn_table (cueva de SCON4) */
        unsigned k = 0;
        while (k < nxunimpl && xunimpl[k].addr != addr) k++;
        if (k == nxunimpl && nxunimpl < XUNIMPL_MAX) {
            xunimpl[k].addr = addr;
            xunimpl[k].name = name;
            nxunimpl++;
        }
        if (k < nxunimpl && xunimpl[k].hits++ == 0) {
            xunimpl[k].first = next_first++;
            fprintf(stderr, "UNIMPL (tolerante): 0x%08X %s (fuera de la tabla de funciones: cueva de SCON4), primera llamada desde %s\n",
                    addr, name, caller_name(caller, who, sizeof(who)));
        }
    }
    if (max_calls && ++total_calls >= max_calls) {
        fprintf(stderr, "UNIMPL: tope de %llu llamadas a stubs (SCON4_UNIMPL_MAX_CALLS): fin\n", max_calls);
        exit(3);
    }
    return 0;
}

unsigned gunimpl_distinct_hits(void) {
    unsigned n = 0;
    for (unsigned i = 0; hits && i < gfn_count; i++) n += hits[i] != 0;
    for (unsigned k = 0; k < nxunimpl; k++) n += xunimpl[k].hits != 0; /* T5.77 (P4) */
    return n;
}

/* Los stubs generados viven en la sección "gunimpl_stubs" (el enlazador define __start_/__stop_). Si al enlazar ganó
 * la versión portada (símbolo fuerte), la tabla apunta a .text y no a esa sección. */
extern const char __start_gunimpl_stubs[], __stop_gunimpl_stubs[];

int gfn_is_unimpl(const GuestFn* f) {
    const char* p = (const char*)f->host;
    return p >= __start_gunimpl_stubs && p < __stop_gunimpl_stubs;
}
