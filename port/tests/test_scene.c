/* RKO (29/09/26 21:11) — T5.40: dibujo de la escena por cámara y utilidades de modelo en el port (game/scene_draw.c), con el
 * sistema de GObj y las cámaras de HSD reales (arranque desde la ISO) y un heap de prueba:
 *   - las 8 funciones del trozo son las portadas (no los stubs UNIMPL) y GFNP(fn_80064120) vuelve a la del port;
 *   - fn_80064098 cuenta la primera lista (terminada en 0) que exista en m+0x24 (+4, +8, +0xC); sin ninguna devuelve m;
 *   - fn_800642FC oculta (0) o muestra (1) la cadena de DObj de un hueco sin tocar los demás bits ni huecos; otros
 *     modos no hacen nada; sin descriptor, con 0 huecos o fuera de rango, nada; -1 se rechaza y otro negativo pasa;
 *   - fn_800643A0 deja modo y DObj excluido en lbl_802770B0/B4 y recorre el árbol con fn_80064424 (si está portada,
 *     oculta/muestra todos los DObj del árbol salvo el excluido); fuera de rango no toca nada;
 *   - fn_8006428C sin objeto o sin cámaras en la escena devuelve NULL; fn_80064210 devuelve 0; aspecto 1.27 del DOL;
 *   - fn_80064120 (callback de la cámara): sin CObj no dibuja; con CObj la hace actual, dibuja los gx_link de su máscara
 *     en 3 pasadas (7) y después aplica el modo Z de m_sys (+0x34/+0x38); llamado desde el gx_link de cámaras;
 *   - fn_800641A4 destruye todos los GObj de clasificador 0 (cámaras) de cualquier p_link sin liberar su objeto, los
 *     saca del gx_link de cámaras y devuelve cuántos. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/gobj.h"
#include "guestfn.h"
#include "guestmem.h"
#include "sysdolphin/memory.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define H(a) ((u8*)gmem_host(a))
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)

s32 fn_80064098(void* m);
void fn_80064120(void* gobj, int pass);
s32 fn_800641A4(void);
s32 fn_80064210(void);
void* fn_8006428C(void* p);
void fn_800642FC(void* m, s32 slot, s32 mode);
void fn_800643A0(void* m, s32 slot, s32 mode);
extern gs32 lbl_802770B0;
extern gu32 lbl_802770B4;
extern gf32 lbl_80278EE8;
extern u8 lbl_802231A8[];
extern gs32 lbl_802779B4, lbl_802779B8;   /* modo de orden Z: pedido / activo */

void fn_801D94EC(HSD_GObjLibInitDataType* init);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
HSD_GObj* fn_801D8E20(u16 classifier);
void fn_801D92A8(void);
void* HSD_CObjAlloc(void);
void HSD_CObjSetEyePosition(void* c, const void* v);
void HSD_CObjSetInterest(void* c, const void* v);
void HSD_CObjSetRoll(void* c, f32 roll);
void* HSD_CObjGetCurrent(void);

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
static u32 t_remain(void) { return 0x100000; }
static void t_clear(void) {}
static int t_own(void* p) { (void)p; return 1; }
static int removed_obj;
static void obj_remove(void* p) { (void)p; removed_obj++; }

/* dibujo: clasificador + 8·pasada; durante el dibujo la cámara es la actual, el GObj el que se dibuja y el modo Z
 * todavía no se ha aplicado (centinela 7) */
static char rtrace[64];
static int nrtrace, draw_ok;
static void* want_cobj;
static void render_cb(HSD_GObj* g, int pass) {
    if (nrtrace < 63) rtrace[nrtrace++] = (char)('A' + g->classifier + 8 * pass);
    draw_ok &= HSD_CObjGetCurrent() == want_cobj && GVP(HSD_GObj, lbl_80277A8C) == g && lbl_802779B4.v == 7;
}
static void draw_reset(void) {
    nrtrace = 0;
    draw_ok = 1;
    memset(rtrace, 0, sizeof(rtrace));
    lbl_802779B4.v = 7;
    lbl_802779B8.v = 7;
}

/* direcciones de consola de los datos sintéticos */
#define MODEL 0x80B00000u  /* modelo */
#define SET  0x80B00100u   /* juego de animaciones (+4, +8, +0xC) */
#define L3   0x80B00200u   /* lista de 3 */
#define L0   0x80B00220u   /* lista vacía */
#define L2   0x80B00240u   /* lista de 2 */
#define DESC 0x80B00300u   /* descriptor: s16 número de huecos */
#define SLOTS 0x80B01000u  /* 3 huecos de 0xB4 B; el -2 cae en SLOTS - 0x168 y el 3 en SLOTS + 0x21C */
#define A1   0x80B02000u   /* DObj del hueco 1 (y del JObj raíz), seguido de A2 */
#define A2   0x80B02040u
#define B1   0x80B02080u   /* DObj del hueco 2 (y del primer hijo) */
#define DQ   0x80B020C0u   /* DObj del hueco -2 */
#define JR   0x80B03000u   /* JObj raíz */
#define JC1  0x80B03100u
#define JC2  0x80B03200u   /* sin DObj */
#define DFL(d) U32(H(d), 0x14)

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    /* enlace: las 8 del trozo son las del port y el puntero de consola del callback de cámara vuelve a él */
    static const u32 fns[8] = {0x80064098u, 0x80064120u, 0x800641A4u, 0x80064210u,
                               0x80064218u, 0x8006428Cu, 0x800642FCu, 0x800643A0u};
    for (int i = 0; i < 8; i++) {
        const GuestFn* f = gfn_by_guest(fns[i]);
        CHECK(f != NULL && !gfn_is_unimpl(f));
    }
    CHECK(GFN(fn_80064120) == 0x80064120u && gfn_host_of(0x80064120u) == (void*)fn_80064120);
    CHECK(lbl_80278EE8.v == 1.27f);
    CHECK(fn_80064210() == 0);

    /* número de animaciones */
    memset(H(MODEL), 0, 0x3000);
    memset(H(A1), 0, 0x1300);
    U32(H(MODEL), 0x24) = SET;
    for (int i = 0; i < 3; i++) U32(H(L3), i * 4) = 0x80C00000u + i;
    U32(H(L3), 0xC) = 0;
    U32(H(L0), 0) = 0;
    U32(H(L2), 0) = 1;
    U32(H(L2), 4) = 2;
    U32(H(L2), 8) = 0;
    U32(H(SET), 4) = L3;
    U32(H(SET), 8) = L2;
    CHECK(fn_80064098(H(MODEL)) == 3);
    U32(H(SET), 4) = 0;
    U32(H(SET), 8) = L0;
    U32(H(SET), 0xC) = L2;
    CHECK(fn_80064098(H(MODEL)) == 0);   /* +8 existe aunque esté vacía: no se mira +0xC */
    U32(H(SET), 8) = 0;
    CHECK(fn_80064098(H(MODEL)) == 2);
    U32(H(SET), 0xC) = 0;
    CHECK(fn_80064098(H(MODEL)) == (s32)MODEL);   /* el original sale sin cargar r3: devuelve el argumento */

    /* modelo: 3 huecos; hueco 0 sin DObj, hueco 1 → A1 → A2, hueco 2 → B1 */
    S16(H(DESC), 0) = 3;
    U32(H(MODEL), 0x28) = DESC;
    U32(H(MODEL), 0x3C) = SLOTS;
    U32(H(SLOTS) + 1 * 0xB4, 0xB0) = A1;
    U32(H(SLOTS) + 2 * 0xB4, 0xB0) = B1;
    U32(H(SLOTS) - 2 * 0xB4, 0xB0) = DQ;
    U32(H(SLOTS) + 3 * 0xB4, 0xB0) = DQ;   /* tras el último hueco: el 3 no debe usarse */
    U32(H(A1), 4) = A2;
    DFL(A1) = 0x10;
    DFL(A2) = 0x10;
    DFL(B1) = 0x10;
    DFL(DQ) = 0x10;

    fn_800642FC(H(MODEL), 1, 0);
    CHECK(DFL(A1) == 0x11 && DFL(A2) == 0x11 && DFL(B1) == 0x10);
    fn_800642FC(H(MODEL), 1, 2);   /* modo sin caso: recorre sin cambiar */
    fn_800642FC(H(MODEL), 1, -1);
    CHECK(DFL(A1) == 0x11 && DFL(A2) == 0x11);
    fn_800642FC(H(MODEL), 1, 1);
    CHECK(DFL(A1) == 0x10 && DFL(A2) == 0x10);
    fn_800642FC(H(MODEL), 0, 0);   /* hueco sin DObj */
    fn_800642FC(H(MODEL), 3, 0);   /* fuera de rango */
    fn_800642FC(H(MODEL), -1, 0);
    CHECK(DFL(A1) == 0x10 && DFL(A2) == 0x10 && DFL(B1) == 0x10 && DFL(DQ) == 0x10);
    fn_800642FC(H(MODEL), -2, 0);   /* solo se rechaza -1: el hueco -2 se usa, como en el original */
    CHECK(DFL(DQ) == 0x11);
    fn_800642FC(H(MODEL), 2, 0);
    CHECK(DFL(B1) == 0x11 && DFL(A1) == 0x10);
    S16(H(DESC), 0) = 0;
    fn_800642FC(H(MODEL), 2, 1);
    CHECK(DFL(B1) == 0x11);
    U32(H(MODEL), 0x28) = 0;
    fn_800642FC(H(MODEL), 2, 1);
    CHECK(DFL(B1) == 0x11);
    U32(H(MODEL), 0x28) = DESC;
    S16(H(DESC), 0) = 3;
    DFL(B1) = 0x10;
    DFL(DQ) = 0x10;

    /* árbol: raíz (A1 → A2) con hijos C1 (B1) y C2 (sin DObj) */
    U32(H(MODEL), 0x34) = JR;
    U32(H(JR), 0x10) = JC1;
    U32(H(JR), 0x18) = A1;
    U32(H(JC1), 0x08) = JC2;
    U32(H(JC1), 0x0C) = JR;
    U32(H(JC1), 0x18) = B1;
    U32(H(JC2), 0x0C) = JR;
    {
        const GuestFn* w = gfn_by_guest(0x80064424u);
        int stub = w != NULL && gfn_is_unimpl(w);
        unsigned h0 = gunimpl_distinct_hits();

        lbl_802770B0.v = 0x55;
        lbl_802770B4.v = 0;
        fn_800643A0(H(MODEL), 3, 0);   /* fuera de rango: nada */
        CHECK(lbl_802770B0.v == 0x55 && lbl_802770B4.v == 0 && gunimpl_distinct_hits() == h0);
        fn_800643A0(H(MODEL), 1, 0);
        CHECK(lbl_802770B0.v == 0 && lbl_802770B4.v == A1);
        if (stub)
            CHECK(gunimpl_distinct_hits() == h0 + 1);   /* el recorrido llegó a la retrollamada */
        else
            CHECK(DFL(A1) == 0x10 && DFL(A2) == 0x11 && DFL(B1) == 0x11);
        fn_800643A0(H(MODEL), 2, 1);
        CHECK(lbl_802770B0.v == 1 && lbl_802770B4.v == B1);
        if (!stub) CHECK(DFL(A1) == 0x10 && DFL(A2) == 0x10 && DFL(B1) == 0x11);
    }

    /* cámara de la escena de un objeto ya cargado (p+0x20): sin objeto o sin cámaras, NULL */
    {
        u8* p = H(0x80B04200u);
        u8* e = H(0x80B04000u);
        u8* scene = H(0x80B04100u);

        memset(p, 0, 0x40);
        memset(e, 0, 0x40);
        memset(scene, 0, 0x10);
        CHECK(fn_8006428C(p) == NULL);
        U32(p, 0x20) = 0x80B04000u;
        U32(e, 0x28) = 0x80B04100u;
        CHECK(fn_8006428C(p) == NULL);
    }

    /* GObj de HSD: 4 p_link, 2 gx_link (+ el de cámaras, 2), 3 s_link; nuestro tipo de objeto 0 cuenta liberaciones */
    HSD_MemoryCallbacks* cb = (HSD_MemoryCallbacks*)gmem_host(0x808F0000u);
    cb->alloc = GFN(t_alloc);
    cb->free = GFN(t_free);
    cb->clear = GFN(t_clear);
    cb->remain = GFN(t_remain);
    cb->check_own = GFN(t_own);
    _HSD_MemSetCallbacks(cb, sizeof(*cb));
    HSD_ObjKindNode* kinds = (HSD_ObjKindNode*)gmem_host(0x808F1000u);
    gu32* rm = (gu32*)gmem_host(0x808F1100u);
    memset(kinds, 0, sizeof(*kinds));
    rm[0].v = GFN(obj_remove);
    kinds->count = 1;
    DP_SET(kinds->remove, rm);
    HSD_GObjLibInitDataType* init = (HSD_GObjLibInitDataType*)gmem_host(0x808F0100u);
    memset(init, 0, sizeof(*init));
    init->p_link_max = 3;
    init->gx_link_max = 1;
    init->gproc_pri_max = 2;
    DP_SET(init->kinds, kinds);
    fn_801D94EC(init);

    /* CObj: ojo (0, 0, 64) mirando al origen */
    void* cobj = HSD_CObjAlloc();
    gf32 eye[3], at[3];
    eye[0].v = 0.0f; eye[1].v = 0.0f; eye[2].v = 64.0f;
    at[0].v = 0.0f; at[1].v = 0.0f; at[2].v = 0.0f;
    HSD_CObjSetEyePosition(cobj, (void*)eye);
    HSD_CObjSetInterest(cobj, (void*)at);
    HSD_CObjSetRoll(cobj, 0.0f);
    CHECK(cobj != NULL && HSD_CObjGetCurrent() == NULL);

    /* b y d en el gx_link 0 (prioridades 7 y 3), c en el 1 */
    HSD_GObj* gb = fn_801D7D88(1, 1, 0);
    HSD_GObj* gc = fn_801D7D88(2, 1, 0);
    HSD_GObj* gd = fn_801D7D88(3, 1, 0);
    fn_801D8520(gb, GFNP(render_cb), 0, 7);
    fn_801D8520(gd, GFNP(render_cb), 0, 3);
    fn_801D8520(gc, GFNP(render_cb), 1, 1);

    /* cámara sin CObj: HSD_CObjSetCurrent falla y no se dibuja ni se toca el modo Z */
    HSD_GObj* cam0 = fn_801D7D88(0, 0, 0x80);
    cam0->gxlink_prios = 1;
    draw_reset();
    fn_80064120((void*)cam0, 0);
    CHECK(nrtrace == 0 && lbl_802779B4.v == 7 && lbl_802779B8.v == 7 && HSD_CObjGetCurrent() == NULL);

    /* cámara como en el juego (fn_800D6248): clasificador 0, CObj como objeto y fn_80064120 en el gx_link de cámaras */
    HSD_GObj* cam = fn_801D7D88(0, 0, 0x80);
    fn_801D8E70(cam, 0, cobj);
    fn_801D86B8(cam, GFNP(fn_80064120), 0x1E);
    cam->gxlink_prios = 1;
    CHECK(GARR(lbl_80277A9C, lbl_80277A80.gx_link_max + 1) == GADDR(cam) && cam->render_cb == 0x80064120u);
    S32(lbl_802231A8, 0x34) = 1;
    S32(lbl_802231A8, 0x38) = 0;
    want_cobj = cobj;
    draw_reset();
    fn_801D92A8();   /* gx_link de cámaras → fn_80064120(cam, 0) */
    CHECK(!strcmp(rtrace, "DBLJTR") && draw_ok);
    if (strcmp(rtrace, "DBLJTR")) fprintf(stderr, "dibujo: %s\n", rtrace);
    CHECK(HSD_CObjGetCurrent() == cobj && lbl_802779B4.v == 1 && lbl_802779B8.v == 0);
    CHECK(GVP(HSD_GObj, lbl_80277A8C) == NULL && GVP(HSD_GObj, lbl_80277A90) == NULL);

    /* máscara con los dos gx_link; el pase recibido no importa */
    cam->gxlink_prios = 3;
    draw_reset();
    fn_80064120((void*)cam, 5);
    CHECK(!strcmp(rtrace, "DBCLJKTRS") && draw_ok && lbl_802779B4.v == 1 && lbl_802779B8.v == 0);
    if (strcmp(rtrace, "DBCLJKTRS")) fprintf(stderr, "dibujo: %s\n", rtrace);

    /* destruir las cámaras: cam0 y cam (p_link 0) y cam2 (p_link 2), sin liberar sus objetos */
    HSD_GObj* cam2 = fn_801D7D88(0, 2, 0);
    fn_801D8E70(cam2, 0, gmem_host(0x80B05000u));
    removed_obj = 0;
    CHECK(fn_800641A4() == 3);
    CHECK(fn_801D8E20(0) == NULL && removed_obj == 0);
    CHECK(GARR(lbl_80277A9C, lbl_80277A80.gx_link_max + 1) == 0);
    CHECK(fn_801D8E20(1) == gb && fn_801D8E20(2) == gc && fn_801D8E20(3) == gd);
    CHECK(fn_800641A4() == 0);
    fn_801D8E70(gb, 0, gmem_host(0x80B05100u));   /* control: sin el 0xFF, destruir libera el objeto */
    fn_801D7E68(gb);
    CHECK(removed_obj == 1);

    printf("test_scene: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
