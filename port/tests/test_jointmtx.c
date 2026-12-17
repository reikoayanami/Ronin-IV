/* RKO (27/09/26 13:05) — T5.28: matrices y matemáticas del port con las tablas del DOL (arranque desde la ISO):
 *   - MATH_Init crea las tablas: seno de 90° = 1, coseno de 90° ≈ 0; MATH_atan2 por octantes (0°, 45°, 90°, 180°, -90°
 *     en ángulos de 16 bits);
 *   - matrices de mundo de HSD: raíz trasladada (10, 0, 0) y girada 90° en Z, hijo trasladado (0, 5, 0):
 *     HSD_JObjSetupMatrixSub del hijo prepara también la raíz y deja al hijo en (5, 0, 0) de mundo; limpia el bit 0x40;
 *   - pool de nodos de huesos dinámicos: 8 listas vacías, alta de 2 nodos al principio y baja de uno (cuentas y enlaces). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/slib.h"
#include "guestmem.h"
#include "sysdolphin/class.h"
#include "sysdolphin/jobj.h"
#include "sysdolphin/memory.h"
#include "sysdolphin/objalloc.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define NEAR(a, b) (fabsf((a) - (b)) < 1e-3f)

void MATH_Init(void);
s32 MATH_atan2(f32 y, f32 x);
extern GPTR(f32) lbl_8027703C;
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void HSD_MtxInitAllocData(void);
void HSD_VecInitAllocData(void);
struct DynList;
void fn_800680E0(struct DynList* l, int n);
u8* fn_80067FBC(int n, struct DynList* l);
void fn_80067D14(u8* node, struct DynList* l);

static u32 bump = 0x80C00000u;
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
static u32 t_remain(void) { return 0x100000; }
static void t_clear(void) {}
static int t_own(void* p) { (void)p; return 1; }

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);   /* RObj (descriptores nulos) aún es stub */
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(0x80A00000u), 0x100000);
    HSD_MemoryCallbacks* cb = (HSD_MemoryCallbacks*)gmem_host(0x808F0000u);
    cb->alloc = GFN(t_alloc);
    cb->free = GFN(t_free);
    cb->clear = GFN(t_clear);
    cb->remain = GFN(t_remain);
    cb->check_own = GFN(t_own);
    _HSD_MemSetCallbacks(cb, sizeof(*cb));
    HSD_IDSetup();
    HSD_IDInitAllocData();
    HSD_MtxInitAllocData();
    HSD_VecInitAllocData();

    /* tablas */
    MATH_Init();
    gf32* s = (gf32*)GVP(f32, lbl_8027703C);
    CHECK(s != NULL && NEAR(s[0x1000].v, 1.0f) && NEAR(s[0x2000].v, 0.0f) && NEAR(s[0].v, 0.0f));
    CHECK(MATH_atan2(0.0f, 1.0f) == 0 && MATH_atan2(1.0f, 1.0f) == 0x2000 && MATH_atan2(1.0f, 0.0f) == 0x4000);
    CHECK(MATH_atan2(0.0f, -1.0f) == 0x8000 && MATH_atan2(-1.0f, 0.0f) == -0x4000);

    /* árbol de 2 JObj */
    HSD_Joint* A = (HSD_Joint*)gmem_host(0x80900000u);
    HSD_Joint* B = (HSD_Joint*)gmem_host(0x80900100u);
    memset(A, 0, 0x200);
    DP_SET(A->child, B);
    A->scale.x = A->scale.y = A->scale.z = 1.0f;
    A->translate.x = 10.0f;
    A->rotate[2] = (f32)(M_PI / 2);
    B->scale.x = B->scale.y = B->scale.z = 1.0f;
    B->translate.y = 5.0f;
    HSD_JObj* ja = HSD_JObjLoadJoint(A);
    HSD_JObj* jb = DP(HSD_JObj, ja->child);
    CHECK(ja != NULL && jb != NULL && (ja->flags & 0x40) && (jb->flags & 0x40));
    HSD_JObjSetupMatrixSub(jb);
    gf32* mb = (gf32*)((u8*)jb + 0x44);
    CHECK(!(ja->flags & 0x40) && !(jb->flags & 0x40));
    CHECK(NEAR(mb[3].v, 5.0f) && NEAR(mb[7].v, 0.0f) && NEAR(mb[11].v, 0.0f));
    CHECK(NEAR(mb[0].v, 0.0f) && NEAR(mb[1].v, -1.0f) && NEAR(mb[4].v, 1.0f));   /* giro de 90° en Z heredado */

    /* pool de nodos */
    u8* lists = (u8*)gmem_host(0x80908000u);
    fn_800680E0((struct DynList*)lists, 8);
    u8* l7 = lists + 7 * 0x18;
    CHECK(((gu32*)l7)[0].v == 1 && ((gu32*)l7)[2].v == GADDR(l7) && ((gs32*)l7)[5].v == 0);
    u8* n1 = fn_80067FBC(2, (struct DynList*)l7);
    u8* n2 = fn_80067FBC(1, (struct DynList*)l7);
    CHECK(n1 && n2 && ((gs32*)l7)[5].v == 2 && ((gu32*)l7)[2].v == GADDR(n2) && ((gu32*)n2)[2].v == GADDR(n1));
    CHECK(((gu32*)n1)[13].v == 2 && ((gu32*)(n1 + 0x40))[0].v == 3 && ((gu32*)n1)[15].v == GADDR(n1 + 0x40));
    fn_80067D14(n2, (struct DynList*)l7);
    CHECK(((gs32*)l7)[5].v == 1 && ((gu32*)l7)[2].v == GADDR(n1) && ((gu32*)n1)[1].v == GADDR(l7));

    printf("test_jointmtx: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
