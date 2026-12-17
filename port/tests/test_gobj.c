/* RKO (27/09/26 12:20) — T5.25: sistema de GObj de HSD en el port (game/gobj*.c) con el HSD real (objalloc) y un heap de prueba:
 *   - inicialización (fn_801D94EC) con 4 p_link, 2 gx_link y 3 s_link;
 *   - crear en los 4 modos (prioridad desde el final / desde el principio, detrás / delante de otro) y el orden de la
 *     lista del p_link; buscar por clasificador;
 *   - procesos: el bucle por frame los ejecuta en orden de s_link y de p_link, una vez por frame; un proceso que
 *     destruye su propio GObj se aplica al volver (diferido) y el siguiente proceso sigue corriendo;
 *   - listas de dibujo: la cámara dibuja solo los gx_link de su máscara, en orden de prioridad de render;
 *   - datos de usuario y objeto: las funciones de liberación se llaman al destruir. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/gobj.h"
#include "guestmem.h"
#include "sysdolphin/memory.h"
#include "sysdolphin/objalloc.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

void fn_801D94EC(HSD_GObjLibInitDataType* init);
void wP_RunObjectFrameFunctions(void);
HSD_GObj* fn_801D8DF0(u16 classifier, u8 p_link);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D91B4(HSD_GObj* camera, u32 pass_mask);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);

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

static char trace[256];
static int ntrace;
static HSD_GObj* victim;
static void proc_cb(HSD_GObj* g) {
    trace[ntrace++] = (char)('a' + g->classifier);
    if (g == victim) fn_801D7E68(g);   /* se destruye a sí mismo: diferido */
}
static char rtrace[64];
static int nrtrace;
static void render_cb(HSD_GObj* g, int pass) { rtrace[nrtrace++] = (char)('A' + g->classifier + 8 * pass); }
static int removed_ud, removed_obj;
static void ud_remove(void* p) { (void)p; removed_ud++; }
static void obj_remove(void* p) { (void)p; removed_obj++; }

static int order_ok(u8 p_link, const char* expect) {
    char got[32];
    int n = 0;
    for (HSD_GObj* g = DP(HSD_GObj, GARR(lbl_80277AA4, p_link)); g; g = DP(HSD_GObj, g->next)) got[n++] = (char)('a' + g->classifier);
    got[n] = 0;
    if (strcmp(got, expect)) fprintf(stderr, "p_link %u: %s (esperado %s)\n", p_link, got, expect);
    return !strcmp(got, expect);
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    HSD_MemoryCallbacks* cb = (HSD_MemoryCallbacks*)gmem_host(0x808F0000u);
    cb->alloc = GFN(t_alloc);
    cb->free = GFN(t_free);
    cb->clear = GFN(t_clear);
    cb->remain = GFN(t_remain);
    cb->check_own = GFN(t_own);
    _HSD_MemSetCallbacks(cb, sizeof(*cb));

    /* tipos de objeto propios: 1 función de liberación */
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
    /* el nuestro es el tipo 0; los 4 de HSD se añaden detrás (1-4) */
    extern u8 lbl_80277AC3, lbl_80277AC0;
    CHECK(lbl_80277A80.p_link_max == 3 && lbl_80277A80.gproc_pri_max == 2);
    CHECK(lbl_80277AC3 == 1 && lbl_80277AC0 == 4);

    /* crear: p_link 1, prioridades 5, 2, 9 en modo 0 → orden por prioridad; modo 1 con prioridad 5 → delante de c(5) */
    HSD_GObj* ga = fn_801D7D88(0, 1, 5);
    HSD_GObj* gb = fn_801D7D88(1, 1, 2);
    HSD_GObj* gc = fn_801D7D88(2, 1, 9);
    HSD_GObj* gd = fn_801D7DC4(3, 1, 5);
    CHECK(order_ok(1, "bdac"));
    HSD_GObj* ge = fn_801D7E00(4, gb);   /* detrás de b */
    fn_801D7E34(5, gb);                  /* f delante de b */
    CHECK(order_ok(1, "fbedac"));
    CHECK(fn_801D8DF0(3, 1) == gd && fn_801D8DF0(3, 0) == NULL);
    CHECK(DP(HSD_GObj, GARR(lbl_80277AA0, 1)) == gc);

    /* procesos: s_link 1 para a/c, s_link 0 para e; el bucle recorre s_link 0 y luego 1 (en orden de p_link) */
    GObj_CreateProcWithCallback(ga, GFNP(proc_cb), 1);
    GObj_CreateProcWithCallback(gc, GFNP(proc_cb), 1);
    GObj_CreateProcWithCallback(ge, GFNP(proc_cb), 0);
    HSD_GObj* gz = fn_801D7D88(6, 0, 0);   /* p_link 0: va antes en su s_link */
    GObj_CreateProcWithCallback(gz, GFNP(proc_cb), 1);
    wP_RunObjectFrameFunctions();
    trace[ntrace] = 0;
    CHECK(!strcmp(trace, "egac"));
    if (strcmp(trace, "egac")) fprintf(stderr, "traza: %s\n", trace);

    /* destrucción diferida: a se destruye en su proceso; c sigue corriendo en el mismo frame */
    fn_801D8F38(ga, 0, GFNP(ud_remove), gmem_host(0x808F2000u));
    fn_801D8E70(ga, 0, gmem_host(0x808F2100u));
    victim = ga;
    ntrace = 0;
    wP_RunObjectFrameFunctions();
    trace[ntrace] = 0;
    CHECK(!strcmp(trace, "egac"));
    CHECK(order_ok(1, "fbedc") && removed_ud == 1 && removed_obj == 1);
    ntrace = 0;
    wP_RunObjectFrameFunctions();
    trace[ntrace] = 0;
    CHECK(!strcmp(trace, "egc"));

    /* dibujo: b y d en gx_link 0 (prioridades 7 y 3), c en gx_link 1; la cámara solo marca el 0 */
    fn_801D8520(gb, GFNP(render_cb), 0, 7);
    fn_801D8520(gd, GFNP(render_cb), 0, 3);
    fn_801D8520(gc, GFNP(render_cb), 1, 1);
    HSD_GObj* cam = fn_801D7D88(7, 3, 0);
    cam->gxlink_prios = 1;
    fn_801D91B4(cam, 3);                  /* dos pasadas */
    rtrace[nrtrace] = 0;
    CHECK(!strcmp(rtrace, "DBLJ"));
    if (strcmp(rtrace, "DBLJ")) fprintf(stderr, "render: %s\n", rtrace);

    printf("test_gobj: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
