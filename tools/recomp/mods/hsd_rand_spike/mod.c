// RKO (25/09/26 22:10) — Spike T1.4: sustituir HSD_Rand (0x801CCDC8, 577 llamadas `bl` directas) por C propio
// dentro del recomp (ModernGekko RECOMP_PATCH) y comprobar que el parche se ejecuta.
//
// Semántica reimplementada a partir del desensamblado del DOL de SCON4/GNT4 (no de código de terceros):
//   seed_ptr = *(u32*)(r13 - 31264)            ; puntero a la semilla en .sdata
//   *seed_ptr = *seed_ptr * 214013 + 2531011    ; LCG
//   return (*seed_ptr >> 16) & 0xFFFF
#include <inttypes.h>
#include <stdio.h>

#include "moderngekko/mod_abi.h"

#define HSD_RAND_ADDR 0x801CCDC8u

static uint64_t s_calls;

static void hsd_rand_replacement(CPUState* state)
{
    const uint32_t seed_ptr = (uint32_t)moderngekko_mod_read(state, state->gpr[13] - 31264u, 4);
    const uint32_t seed = (uint32_t)moderngekko_mod_read(state, seed_ptr, 4) * 214013u + 2531011u;
    moderngekko_mod_write(state, seed_ptr, seed, 4);
    const uint32_t result = (seed >> 16) & 0xFFFFu;

    if (++s_calls <= 3)
        fprintf(stderr, "[hsd_rand_spike] llamada %" PRIu64 ": lr=%08x seed_ptr=%08x seed=%08x -> %u\n",
                s_calls, state->lr, seed_ptr, seed, result);
    moderngekko_mod_return_u32(state, result);
}

static void on_unload(void)
{
    fprintf(stderr, "[hsd_rand_spike] total de llamadas interceptadas: %" PRIu64 "\n", s_calls);
}

static const ModernGekkoModPatch patches[] = {
    RECOMP_PATCH(HSD_RAND_ADDR, hsd_rand_replacement),
};

static const ModernGekkoModDesc descriptor = {
    .abi_version = MODERNGEKKO_MOD_ABI_VERSION,
    .cpu_abi_version = MODERNGEKKO_CPU_ABI_VERSION,
    .cpu_state_size = sizeof(CPUState),
    .game_id = "SG4JDA",
    .id = "hsd_rand_spike",
    .version = "0.1.0",
    .display_name = "Spike HSD_Rand (scon4-decomp T1.4)",
    .patches = patches,
    .num_patches = 1u,
    .on_unload = on_unload,
};

MODERNGEKKO_MOD_EXPORT const ModernGekkoModDesc* moderngekko_get_mod(void)
{
    return &descriptor;
}
