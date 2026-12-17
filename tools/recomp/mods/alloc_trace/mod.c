// RKO (26/09/26 15:10) — T4.4: traza de la API OSAlloc del juego dentro del recomp (oráculo para el OSAlloc del port).
// RECOMP_HOOK en la entrada (r3-r6) y RECOMP_HOOK_RETURN (r3 devuelto) de cada función; NO sustituye nada.
// Escribe un TSV en $SCON4_TRACE_OUT (n, evento, función, r3, r4, r5, r6) y deja de escribir tras
// $SCON4_TRACE_MAX retornos de OSAllocFromHeap (por defecto 2000). Mismas direcciones en G4NJDA y SG4JDA.
#include <stdio.h>
#include <stdlib.h>

#include "moderngekko/mod_abi.h"

static FILE* out;
static unsigned long n;
static unsigned allocs, max_allocs = 2000;
static int done;

static void emit(const char* ev, const char* fn, const CPUState* s, int args) {
    if (!out || done) return;
    fprintf(out, "%lu\t%s\t%s\t0x%08X\t0x%08X\t0x%08X\t0x%08X\n", n++, ev, fn, s->gpr[3], args ? s->gpr[4] : 0u,
            args ? s->gpr[5] : 0u, args ? s->gpr[6] : 0u);
}

#define TRACE(name)                                                                              \
    static void in_##name(CPUState* s) { emit("call", #name, s, 1); }                            \
    static void out_##name(CPUState* s) {                                                        \
        emit("ret", #name, s, 0);                                                                \
        if (__builtin_strcmp(#name, "OSAllocFromHeap") == 0 && !done && ++allocs >= max_allocs) { \
            done = 1;                                                                            \
            fflush(out);                                                                         \
            fprintf(stderr, "[alloc_trace] %u retornos de OSAllocFromHeap: traza completa\n", allocs); \
        }                                                                                        \
    }

TRACE(OSInitAlloc)
TRACE(OSCreateHeap)
TRACE(OSDestroyHeap)
TRACE(OSSetCurrentHeap)
TRACE(OSAllocFromHeap)
TRACE(OSFreeToHeap)
TRACE(OSAllocFromArenaLo)
TRACE(OSSetArenaLo)
TRACE(OSSetArenaHi)

#define HOOKS(addr, name) RECOMP_HOOK(addr, in_##name), RECOMP_HOOK_RETURN(addr, out_##name)
static const ModernGekkoModHook hooks[] = {
    HOOKS(0x80166358u, OSInitAlloc),     HOOKS(0x801663C8u, OSCreateHeap),       HOOKS(0x80166434u, OSDestroyHeap),
    HOOKS(0x80166348u, OSSetCurrentHeap), HOOKS(0x801661D0u, OSAllocFromHeap),   HOOKS(0x801662CCu, OSFreeToHeap),
    HOOKS(0x801667D8u, OSAllocFromArenaLo), HOOKS(0x801667D0u, OSSetArenaLo),   HOOKS(0x801667C8u, OSSetArenaHi),
};

static void on_unload(void) {
    if (out) fclose(out);
    fprintf(stderr, "[alloc_trace] %lu eventos, %u retornos de OSAllocFromHeap\n", n, allocs);
}

static const ModernGekkoModDesc descriptor = {
    .abi_version = MODERNGEKKO_MOD_ABI_VERSION,
    .cpu_abi_version = MODERNGEKKO_CPU_ABI_VERSION,
    .cpu_state_size = sizeof(CPUState),
    .game_id = "SG4JDA",
    .id = "alloc_trace",
    .version = "0.1.0",
    .display_name = "Traza OSAlloc (scon4-decomp T4.4)",
    .hooks = hooks,
    .num_hooks = sizeof(hooks) / sizeof(hooks[0]),
    .on_unload = on_unload,
};

MODERNGEKKO_MOD_EXPORT const ModernGekkoModDesc* moderngekko_get_mod(void) {
    const char* path = getenv("SCON4_TRACE_OUT");
    const char* max = getenv("SCON4_TRACE_MAX");
    if (max) max_allocs = (unsigned)atoi(max);
    if (!out) {
        out = fopen(path ? path : "alloc_trace.tsv", "w");
        if (out) fprintf(out, "n\tevento\tfuncion\tr3\tr4\tr5\tr6\n");
    }
    return &descriptor;
}
