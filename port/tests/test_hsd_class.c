/* RKO (27/09/26 12:25) — T5.23: sistema de clases de HSD en el port (baselib/class.c, object.c, memory.c) con las
 * tablas de clase reales del DOL (arranque desde la ISO) y callbacks de memoria de prueba (bump allocator en MEM1):
 *   - hsdNew(&hsdObj): inicializa hsdObj → hsdClass de forma perezosa (ObjInfoInit/_hsdClassInfoInit vía la tabla de
 *     funciones), hereda los métodos del padre, escribe la clase en el objeto y cuenta nb_exist/nb_peak;
 *   - destroy devuelve la pieza a su lista de libres y el siguiente hsdNew la reutiliza;
 *   - hsdAllocMemPiece de un tamaño parte una pieza libre mayor y deja el resto en la entrada que toca. */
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

extern HSD_ClassInfo lbl_8021ACA0;   /* hsdObj */
extern HSD_ClassInfo lbl_8021B128;   /* hsdClass */

static u32 bump = 0x80A00000u;
static int nallocs;
static void* t_alloc(u32 size, u32 align, int flag) {
    (void)flag;
    if (align < 4) align = 4;
    bump = (bump + align - 1) & ~(align - 1);
    void* p = gmem_host(bump);
    bump += size;
    nallocs++;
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

    HSD_ClassInfo* obj = &lbl_8021ACA0;
    CHECK(!(obj->flags & 1) && !(lbl_8021B128.flags & 1));
    void* o1 = hsdNew(obj);
    CHECK(o1 != NULL);
    CHECK((obj->flags & 1) && (lbl_8021B128.flags & 1));            /* las dos clases inicializadas */
    CHECK(DP(HSD_ClassInfo, obj->parent) == &lbl_8021B128 && DP(HSD_ClassInfo, lbl_8021B128.child) == obj);
    CHECK(obj->obj_size == 8 && obj->alloc == lbl_8021B128.alloc);   /* métodos heredados */
    CHECK(((gu32*)o1)->v == GADDR(obj));                              /* el objeto empieza por su clase */
    CHECK(obj->nb_exist == 1 && obj->nb_peak == 1);
    void* o2 = hsdNew(obj);
    CHECK(o2 != NULL && o2 != o1 && obj->nb_exist == 2 && obj->nb_peak == 2);
    GFNCALL(void (*)(void*), obj->destroy)(o2);
    CHECK(obj->nb_exist == 1 && obj->nb_peak == 2);
    void* o3 = hsdNew(obj);
    CHECK(o3 == o2);                                                  /* reutiliza la pieza liberada */

    /* partir una pieza mayor: liberar una de 96 B y pedir una de 32 → quedan 64 libres en su entrada */
    int n0 = nallocs;
    void* big = hsdAllocMemPiece(96);
    hsdFreeMemPiece(big, 96);
    HSD_MemoryEntry* e96 = GetMemoryEntry(2);
    HSD_MemoryEntry* e64 = GetMemoryEntry(1);
    int f96 = e96->nb_free, f64 = e64->nb_free;
    /* agotar las piezas libres de 32 para forzar el partido */
    HSD_MemoryEntry* e32 = GetMemoryEntry(0);
    while (e32->free_list != 0) hsdAllocMemPiece(32);
    void* small = hsdAllocMemPiece(32);
    CHECK(small == big);                                              /* sale del principio de la de 96 */
    CHECK(e96->nb_free == f96 - 1 && e64->nb_free == f64 + 1);
    CHECK(DP(u8, e64->free_list) == (u8*)big + 32);                   /* el resto, a la lista de 64 */
    (void)n0;

    printf("test_hsd_class: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
