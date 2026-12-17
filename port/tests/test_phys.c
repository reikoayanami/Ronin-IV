/* RKO (27/09/26 14:18) — T5.32: física y mando del personaje (chr_phys.c), escenario (stage.c) y PSVEC* del port:
 *   - fn_80062050/fn_80062090: matriz y altura del escenario (por defecto sin escenario);
 *   - fn_80042254 (ángulo en XZ) y fn_800421C4 (inclinación con el sqrtf de MSL) con las tablas de MATH_Init;
 *   - PSVECMag/PSVECDistance (frsqrte + Newton del SDK) ≈ sqrt;
 *   - update_ground_push: empuje a 90° con desaceleración hasta pararse (tabla de senos, recorte a ±100);
 *   - fn_80042960 / fn_800427FC: contadores por botón y anillo del historial;
 *   - reset_chr_physics pone todo a cero. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/slib.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define NEAR(a, b) (fabsf((a) - (b)) < 1e-4f)

void MATH_Init(void);
void* fn_80062050(void);
f32 fn_80062090(void);
s32 fn_80042254(gf32* v);
s32 fn_800421C4(gf32* v);
f32 PSVECMag(const void* v);
f32 PSVECDistance(const void* a, const void* b);
void update_ground_push(u8* c, s32 x);
void fn_80042960(u8* c, s32 x);
void fn_800427FC(u8* c, s32 x);
void reset_chr_physics(u8* c, s32 x);
extern u8 lbl_8022342C[];
extern gf32 lbl_80278E2C;

#define W32(a, x) (((gu32*)gmem_host(a))->v = (x))
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define U16(p, o) (((gu16*)((u8*)(p) + (o)))->v)

static void vec(gf32* v, f32 x, f32 y, f32 z) { v[0].v = x; v[1].v = y; v[2].v = z; }

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(0x80A00000u), 0x100000);
    MATH_Init();

    /* escenario */
    W32(0x802261D8u + 0x221C, 0);
    CHECK(fn_80062050() == (void*)lbl_8022342C && fn_80062090() == lbl_80278E2C.v);
    W32(0x80900000u + 0x3C, 0x80900100u);
    F32(gmem_host(0x80900100u), 0x68) = 5.0f;
    W32(0x802261D8u + 0x221C, 0x80900000u);
    CHECK(fn_80062050() == gmem_host(0x80900100u + 0x7C) && fn_80062090() == 5.0f);
    W32(0x802261D8u + 0x221C, 0);

    /* ángulos y longitudes */
    gf32 v[3], w[3];
    vec(v, 1, 0, 0);
    CHECK(fn_80042254(v) == 0x4000);
    vec(v, 0, 0, -1);
    CHECK(fn_80042254(v) == 0);
    vec(v, 0, 1, 0);
    CHECK(fn_800421C4(v) == 0x4000);
    vec(v, 3, 0, 4);
    CHECK(fn_800421C4(v) == 0);
    CHECK(NEAR(PSVECMag((const void*)v), 5.0f));
    vec(w, 0, 0, 0);
    CHECK(NEAR(PSVECDistance((const void*)v, (const void*)w), 5.0f) && PSVECMag((const void*)w) == 0.0f);

    /* empuje en el suelo: 10 a 90°, frenando 4 por frame */
    u8* c = (u8*)gmem_host(0x80910000u);
    memset(c, 0, 0xA08);
    reset_chr_physics(c, 0);
    F32(c, 0x1D4) = 10.0f;
    F32(c, 0x1D8) = -4.0f;
    U32(c, 0x1AC) = 0x4000;
    update_ground_push(c, 0);
    CHECK(NEAR(F32(c, 0x20C), -10.0f) && NEAR(F32(c, 0x214), 0.0f) && (U32(c, 0x1CC) & 1) && F32(c, 0x1D4) == 6.0f);
    update_ground_push(c, 0);
    update_ground_push(c, 0);                        /* 2 → −2: se para */
    CHECK(F32(c, 0x1D4) == 0.0f && F32(c, 0x1D8) == 0.0f && NEAR(F32(c, 0x20C), -18.0f));
    F32(c, 0x1D4) = 150.0f;
    F32(c, 0x1D8) = 0.0f;
    update_ground_push(c, 0);
    CHECK(F32(c, 0x1D4) == 100.0f);                  /* recorte */
    reset_chr_physics(c, 0);
    CHECK(F32(c, 0x1D4) == 0.0f && F32(c, 0x20C) == 0.0f && U32(c, 0x1CC) == 0);

    /* mando: pulsar el botón 4 y mantenerlo */
    U16(c, 0x3C0) = 0x10;
    U16(c, 0x3BE) = 0x10;
    fn_80042960(c, 0);
    CHECK(U32(c, 0x30C + 0x40 + 16) == 0 && (U16(c, 0x3C6) & 0x10) && U32(c, 0x30C + 0x80) == 0);
    fn_800427FC(c, 0);
    CHECK(((gs16*)(c + 0x30C + 0xAA))->v == 1 && U16(c, 0x30C + 0x88 + 2) == 0x10);
    U16(c, 0x3C0) = 0;
    for (int i = 0; i < 3; i++) fn_80042960(c, 0);
    CHECK(U32(c, 0x30C + 16) == 3 && (U16(c, 0x3CA) & 0x10) && U32(c, 0x30C + 0x80) == 3);

    printf("test_phys: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
