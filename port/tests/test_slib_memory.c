/* RKO (26/09/26 20:18) — T5.7: game/slib_memory.c (heap del juego) compilada en el port (C).
 * Cabeceras de 0x20 B en RAM de consola (big-endian); se comprueba la forma exacta de la lista tras cada operación:
 * primer ajuste con partición (≥ 0x60 B sobrantes), M_Alloc_Full por el final del hueco mayor, fusiones al liberar,
 * realloc y pools de nodos. */
#include <stdio.h>
#include <string.h>

#include "game/sdk.h"
#include "game/slib.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define HEAP 0x80400000u
#define SIZE 0x1000u

static u32 blk(void* p) { return GADDR(p) - M_HDR; } /* dirección de la cabecera */

/* recorre la lista comprobando los enlaces y devuelve cuántos bloques hay (sin el centinela) */
static int walk(MHeap* h) {
    MBlock* b = DP(MBlock, h->head.next);
    MBlock* prev = &h->head;
    int n = 0;
    u32 total = 0;
    while (b != &h->head) {
        if (DP(MBlock, b->prev) != prev) return -1;
        total += b->size;
        prev = b;
        b = DP(MBlock, b->next);
        n++;
    }
    if (DP(MBlock, h->head.prev) != prev || total != h->total) return -1;
    return n;
}

int main(void) {
    if (gmem_init() != 0) return 1;
    MHeap* h = (MHeap*)gmem_host(0x80300000u);
    M_Init(h, gmem_host(HEAP), SIZE);
    void* hv = (void*)h; /* el heap como lo pasa el juego (void*) */
    MBlock* first = DP(MBlock, h->head.next);
    CHECK(GADDR(first) == HEAP && first->size == SIZE && first->used == 0 && h->head.used == 1 && h->total == SIZE);
    CHECK(walk(h) == 1 && fn_80012FCC(h) == 1 && HeapDoNothing(h) == SIZE - 0x40);
    CHECK(HeapGetLastUnused(h) == &h->head);

    /* primer ajuste: 0x30 → 0x40 útiles + cabecera; el resto queda libre detrás */
    u8* a = F_LoadMalloc(hv, 0x30);
    CHECK(a && blk(a) == HEAP && GADDR(a) == HEAP + M_HDR && SLIB_GetHeapSize(hv, a) == 0x40);
    CHECK(walk(h) == 2 && GADDR(DP(MBlock, h->cur)) == HEAP + 0x60 && fn_80012FCC(h) == 2);
    u8* b = F_LoadMalloc(hv, 0x100);
    CHECK(b && blk(b) == HEAP + 0x60 && walk(h) == 3);
    /* M_Alloc_Full: del final del hueco más grande */
    u8* c = M_Alloc_Full(hv, 0x80);
    CHECK(c && blk(c) == HEAP + SIZE - 0xA0 && SLIB_GetHeapSize(hv, c) == 0x80 && walk(h) == 4);
    CHECK(M_Alloc_Full(hv, SIZE) == NULL && SLIB_GetHeapSize(hv, NULL) == 0);
    CHECK(fn_80012FCC(h) == 4); /* 3 bloques en uso + el centinela */

    /* liberar b (vecinos: a en uso, hueco libre) → se fusiona con el de detrás */
    SLIB_M_Free(GADDR(h), b);
    CHECK(walk(h) == 3 && fn_80012FCC(h) == 3);
    /* liberar a → se fusiona con todo lo libre de delante del bloque de c */
    SLIB_M_Free(GADDR(h), a);
    CHECK(walk(h) == 2 && first->size == SIZE - 0xA0 && GADDR(DP(MBlock, h->cur)) == HEAP);
    SLIB_M_Free(GADDR(h), c);
    CHECK(walk(h) == 1 && first->size == SIZE && fn_80012FCC(h) == 1);

    /* si sobran < 0x60 B no se parte */
    M_Init(h, gmem_host(HEAP), 0x100);
    u8* d = F_LoadMalloc(hv, 0xA0);
    CHECK(d && SLIB_GetHeapSize(hv, d) == 0xE0 && walk(h) == 1 && F_LoadMalloc(hv, 4) == NULL);

    /* realloc: libera y vuelve a pedir; si cae en otro sitio, copia */
    M_Init(h, gmem_host(HEAP), SIZE);
    u8* e = fn_80013068(hv, NULL, 0x40);
    memset(e, 0x5A, 0x40);
    u8* f = F_LoadMalloc(hv, 0x40); /* ocupa el siguiente: e no puede crecer en su sitio */
    u8* g = fn_80013068(hv, e, 0x200);
    CHECK(g && g != e && g[0] == 0x5A && g[0x3F] == 0x5A && walk(h) == 4);
    (void)f;

    /* pools de nodos (FDB/FTSK): holder de 0x10 + count nodos de (align32(size) + 4) encadenados */
    M_Init((MHeap*)lbl_80222BA8, gmem_host(0x80500000u), 0x10000);
    MNodePool* np = (MNodePool*)fn_80012D60(3, 0x2C);
    CHECK(np && np->count == 3 && np->size == 0x40 && np->free == np->nodes && np->nodes == GADDR(np) + 0x10);
    FdbFreeNode* n0 = DP(FdbFreeNode, np->nodes);
    FdbFreeNode* n1 = DP(FdbFreeNode, n0->next);
    FdbFreeNode* n2 = DP(FdbFreeNode, n1->next);
    CHECK(GADDR(n1) == GADDR(n0) + 0x44 && GADDR(n2) == GADDR(n1) + 0x44 && n2->next == 0);
    MNodePool* np2 = (MNodePool*)fn_80012CF8(9, 1); /* 9 nodos: pasa por el bucle desenrollado de 8 */
    FdbFreeNode* m = DP(FdbFreeNode, np2->nodes);
    int k = 1;
    while (m->next) m = DP(FdbFreeNode, m->next), k++;
    CHECK(k == 9 && GADDR(m) == np2->nodes + 8 * 0x24);
    CHECK(fn_80012DE4(hv, g, NULL) == 0); /* copia de bloque sin implementar en el juego */

    printf("test_slib_memory: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
