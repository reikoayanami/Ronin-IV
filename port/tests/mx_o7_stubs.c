/* RKO (27/11/26 10:48) — T9.6 (A): lo mínimo para enlazar reverb.c + ppcfp_lote.c + el fuzz de O7 sin el resto del port (tools/check.sh [3c]: el fuzz y
 * sus mutantes, -DMX_O7_MUTANTE=n, en una build suelta con GMEM_BASE_VARIABLE). HandleReverb solo usa la RAM de consola, las constantes 0,3 y
 * 0,6 (que el fuzz pone) y el NI; lo demás (ReverbHICreate…) no se llama: si se llamara, abortaría. Solo x86 (el FTZ del host, como coro_ftz). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>

#include "guest/gmem.h"
#include "guest/ppcfp.h"
#include "guestmem.h"

#pragma GCC diagnostic ignored "-Wscalar-storage-order"

unsigned char __gmem_ram[GMEM_RAM_SIZE] __attribute__((aligned(4096)));
unsigned char* gmem_pilas;
int gos_fp_ni;
gf32 lbl_8027C518, lbl_8027C51C, lbl_8027C520, lbl_8027C524, lbl_8027C528, lbl_8027C52C, lbl_8027C538, lbl_8027C53C;
gf32 lbl_8027C550, lbl_8027C554, lbl_8027C558;
gf64 lbl_8027C530;
gu32 lbl_802229C0[8];

static void __attribute__((noreturn)) nada(const char* f) {
    fprintf(stderr, "mx_o7_stubs: %s no debería llamarse\n", f);
    abort();
}
void gmem_fault(uint64_t addr, const char* file, int line) {
    fprintf(stderr, "gmem_fault 0x%llx en %s:%d\n", (unsigned long long)addr, file, line);
    abort();
}
int gmem_init(void) { return 0; }
void PPC_SET_NI(int on) {
    gos_fp_ni = on != 0;
    _MM_SET_FLUSH_ZERO_MODE(gos_fp_ni ? _MM_FLUSH_ZERO_ON : _MM_FLUSH_ZERO_OFF);
}
int gos_musyx(void) { return 1; }
void* salMalloc(u32 len) { (void)len; nada("salMalloc"); }
void salFree(void* p) { (void)p; nada("salFree"); }
f64 msl_pow(f64 x, f64 y) { (void)x, (void)y; nada("msl_pow"); }
u32 mxs_ReverbHICreate(void* r, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) { (void)r, (void)a, (void)b, (void)c, (void)d, (void)e, (void)f; nada("mxs_ReverbHICreate"); }
u32 mxs_ReverbHIModify(void* r, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) { (void)r, (void)a, (void)b, (void)c, (void)d, (void)e, (void)f; nada("mxs_ReverbHIModify"); }
