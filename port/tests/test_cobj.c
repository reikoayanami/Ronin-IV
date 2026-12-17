/* RKO (27/09/26 15:41) — T5.38: cámaras de HSD en el port (cobj.c, wobj.c, displayfunc2.c) con las tablas de clase del DOL
 * (arranque desde la ISO) y los callbacks de memoria de prueba de test_hsd_class:
 *   - HSD_CObjAlloc: clase CObj inicializada (padre hsdObj), ojo y objetivo son WObj, vista sucia;
 *   - ojo (0, 0, 64) mirando al origen con roll 0: HSD_CObjSetCurrent la deja actual y la matriz de vista es la
 *     identidad con z = -64; ojo y objetivo quedan limpios y la vista no se recalcula si no cambian;
 *   - roll de 90°: el vector up pasa a ser (-1, 0, 0) (giro -roll alrededor de la mirada);
 *   - lista Z: zlist_sort ordena por z (+0x2C) y deja el último enlace a 0; _HSD_ZListClear vacía las colas. */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "boot.h"
#include "guestmem.h"
#include "sysdolphin/class.h"
#include "sysdolphin/memory.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define NEAR(a, b) (fabsf((a) - (b)) < 1e-5f)
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)

void* HSD_CObjAlloc(void);
void HSD_CObjSetEyePosition(void* c, const void* v);
void HSD_CObjSetInterest(void* c, const void* v);
void HSD_CObjSetRoll(void* c, f32 roll);
s32 HSD_CObjSetCurrent(void* c);
void* HSD_CObjGetCurrent(void);
s32 HSD_CObjGetUpVector(void* c, void* v);
u32 zlist_sort(u32 list, s32 n, s32 link);
void _HSD_ZListClear(void);
extern HSD_ClassInfo lbl_80219BB8, lbl_8021A9C0, lbl_8021ACA0;
extern gu32 lbl_802779BC, lbl_80276D40;

static u32 bump = 0x80A00000u;
static void* t_alloc(u32 size, u32 align, int flag) {
    (void)flag;
    if (align < 4) align = 4;
    bump = (bump + align - 1) & ~(align - 1);
    void* p = gmem_host(bump);
    memset(p, 0, size);
    bump += size;
    return p;
}
static void t_free(void* p) { (void)p; }
static u32 t_remain(void) { return 0; }
static void t_clear(void) {}
static int t_own(void* p) { (void)p; return 1; }

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    HSD_MemoryCallbacks* cb = (HSD_MemoryCallbacks*)gmem_host(0x80900000u);
    cb->alloc = GFN(t_alloc);
    cb->free = GFN(t_free);
    cb->clear = GFN(t_clear);
    cb->remain = GFN(t_remain);
    cb->check_own = GFN(t_own);
    _HSD_MemSetCallbacks(cb, sizeof(*cb));

    u8* c = (u8*)HSD_CObjAlloc();
    CHECK(c != NULL && U32(c, 0) == GADDR(&lbl_80219BB8));
    CHECK(DP(HSD_ClassInfo, lbl_80219BB8.parent) == &lbl_8021ACA0 && lbl_80219BB8.obj_size == 0x8C);
    CHECK(U32(c, 0x24) != 0 && U32(c, 0x28) != 0 && U32(c, 0x24) != U32(c, 0x28));
    CHECK(U32(gmem_host(U32(c, 0x24)), 0) == GADDR(&lbl_8021A9C0));
    CHECK((U32(c, 8) & 0xC0000000u) == 0xC0000000u);

    gf32 eye[3], at[3], up[3];
    eye[0].v = 0.0f; eye[1].v = 0.0f; eye[2].v = 64.0f;
    at[0].v = 0.0f; at[1].v = 0.0f; at[2].v = 0.0f;
    HSD_CObjSetEyePosition(c, (void*)eye);
    HSD_CObjSetInterest(c, (void*)at);
    HSD_CObjSetRoll(c, 0.0f);
    CHECK(HSD_CObjGetUpVector(c, (void*)up) && NEAR(up[0].v, 0.0f) && NEAR(up[1].v, 1.0f) && NEAR(up[2].v, 0.0f));

    CHECK(HSD_CObjSetCurrent(c) == 1 && HSD_CObjGetCurrent() == c);
    static const f32 want[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, -64};
    int ok = 1;
    for (int i = 0; i < 12; i++) ok &= NEAR(F32(c, 0x54 + i * 4), want[i]);
    CHECK(ok);
    CHECK(!(U32(gmem_host(U32(c, 0x24)), 8) & 2) && !(U32(gmem_host(U32(c, 0x28)), 8) & 2));
    CHECK((U32(c, 8) & 0xC0000000u) == 0x80000000u);   /* vista limpia, inversa sucia */
    F32(c, 0x54) = 7.0f;                                 /* sin cambios no se recalcula */
    HSD_CObjSetCurrent(c);
    CHECK(F32(c, 0x54) == 7.0f);

    HSD_CObjSetRoll(c, (f32)M_PI_2);
    CHECK(U32(c, 8) & 0x40000000u);
    CHECK(HSD_CObjGetUpVector(c, (void*)up) && NEAR(up[0].v, -1.0f) && fabsf(up[1].v) < 1e-4f && NEAR(up[2].v, 0.0f));
    HSD_CObjSetCurrent(c);
    CHECK(fabsf(F32(c, 0x54)) < 1e-4f && NEAR(F32(c, 0x58), 1.0f));   /* derecha = up × mirada = (0, 1, 0) */

    /* lista Z: 3 entradas de 0x48 B con z 5, -2, 3 enlazadas por +0x3C */
    const u32 E = 0x80B00000u;
    u8* e = (u8*)gmem_host(E);
    memset(e, 0, 0x48 * 3);
    F32(e, 0x2C) = 5.0f;
    F32(e + 0x48, 0x2C) = -2.0f;
    F32(e + 0x90, 0x2C) = 3.0f;
    U32(e, 0x3C) = E + 0x48;
    U32(e + 0x48, 0x3C) = E + 0x90;
    U32(e + 0x90, 0x3C) = 0xDEADBEEFu;   /* basura: el orden por cuenta no la sigue */
    u32 h = zlist_sort(E, 3, 0x3C);
    CHECK(h == E + 0x48 && U32(e + 0x48, 0x3C) == E + 0x90 && U32(e + 0x90, 0x3C) == E && U32(e, 0x3C) == 0);
    _HSD_ZListClear();
    CHECK(lbl_802779BC.v == 0 && lbl_80276D40.v == GADDR(&lbl_802779BC));

    printf("test_cobj: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
