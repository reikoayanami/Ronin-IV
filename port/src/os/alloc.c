/* RKO (26/09/26 15:30) — T4.4: OSAlloc/OSArena del SDK (versión release), adaptado de zeldaret/tp
 * libs/dolphin/src/os/OSAlloc.c y OSArena.c (CC0). Mismo algoritmo (primer ajuste, celdas de 0x20 B de cabecera,
 * lista libre ordenada con fusión). Los metadatos (Cell, HeapDesc) viven en la RAM de consola (DISC_STRUCT) y el
 * estado global en SUS direcciones del DOL (__OSCurrHeap, HeapArray, NumHeaps, ArenaStart/End, __OSArenaLo/Hi),
 * así el código de juego que lea esas variables ve lo mismo que en la consola. */
#include "os/gos.h"

#include "dolvars.h"
#include "guestmem.h"

typedef struct DISC_STRUCT Cell {
    DISC_PTR(struct Cell) prev;
    DISC_PTR(struct Cell) next;
    s32 size;
} Cell;
GMEM_ASSERT_SIZE(Cell, 0xC);

typedef struct DISC_STRUCT HeapDesc {
    s32 size;
    DISC_PTR(Cell) free;
    DISC_PTR(Cell) allocated;
} HeapDesc;
GMEM_ASSERT_SIZE(HeapDesc, 0xC);

typedef struct DISC_STRUCT BeS32 {
    s32 v;
} BeS32;
#define DOLV(name) (DP(BeS32, DV_ADDR_##name)->v) /* variable de 32 bits del DOL */
#define CurrHeap   DOLV(guest___OSCurrHeap)
#define HeapArrayG DOLV(HeapArray_80277478)
#define NumHeaps   DOLV(NumHeaps_8027747C)
#define ArenaStart DOLV(ArenaStart_80277480)
#define ArenaEnd   DOLV(ArenaEnd_80277484)
#define ArenaLo    DOLV(guest___OSArenaLo_80276A48)
#define ArenaHi    DOLV(guest___OSArenaHi_80277488)

#define C(g) DP(Cell, g)
#define G(p) GADDR(p)

static HeapDesc* heap_desc(int heap) { return DP(HeapDesc, (u32)HeapArrayG) + heap; }

static u32 DLAddFront(u32 list, Cell* cell) {
    cell->next = list;
    cell->prev = 0;
    if (list) C(list)->prev = G(cell);
    return G(cell);
}

static u32 DLExtract(u32 list, Cell* cell) {
    if (cell->next) C(cell->next)->prev = cell->prev;
    if (!cell->prev) return cell->next;
    C(cell->prev)->next = cell->next;
    return list;
}

static u32 DLInsert(u32 list, Cell* cell) {
    u32 prev = 0, next;
    for (next = list; next; prev = next, next = C(next)->next)
        if (G(cell) <= next) break;
    cell->next = next;
    cell->prev = prev;
    if (next) {
        C(next)->prev = G(cell);
        if (G(cell) + (u32)cell->size == next) { /* fusionar con la siguiente */
            cell->size += C(next)->size;
            next = C(next)->next;
            cell->next = next;
            if (next) C(next)->prev = G(cell);
        }
    }
    if (prev) {
        C(prev)->next = G(cell);
        if (prev + (u32)C(prev)->size == G(cell)) { /* fusionar con la anterior */
            C(prev)->size += cell->size;
            C(prev)->next = next;
            if (next) C(next)->prev = prev;
        }
        return list;
    }
    return G(cell);
}

void* OSAllocFromHeap(int heap, u32 size) {
    HeapDesc* hd = heap_desc(heap);
    size = (size + 0x20 + 0x1F) & 0xFFFFFFE0u;
    u32 cell;
    for (cell = hd->free; cell; cell = C(cell)->next)
        if ((s32)size <= C(cell)->size) break;
    if (!cell) return NULL;
    Cell* c = C(cell);
    s32 leftover = c->size - (s32)size;
    if ((u32)leftover < 0x40u) {
        hd->free = DLExtract(hd->free, c);
    } else {
        c->size = (s32)size;
        Cell* n = C(cell + size);
        n->size = leftover;
        n->prev = c->prev;
        n->next = c->next;
        if (n->next) C(n->next)->prev = G(n);
        if (n->prev) C(n->prev)->next = G(n);
        else hd->free = G(n);
    }
    hd->allocated = DLAddFront(hd->allocated, c);
    return gmem_host(cell + 0x20);
}

void OSFreeToHeap(int heap, void* ptr) {
    HeapDesc* hd = heap_desc(heap);
    Cell* c = C(G(ptr) - 0x20);
    hd->allocated = DLExtract(hd->allocated, c);
    hd->free = DLInsert(hd->free, c);
}

int OSSetCurrentHeap(int heap) {
    int prev = CurrHeap;
    CurrHeap = heap;
    return prev;
}

void* OSInitAlloc(void* arenaStart, void* arenaEnd, int maxHeaps) {
    HeapArrayG = (s32)G(arenaStart);
    NumHeaps = maxHeaps;
    for (int i = 0; i < maxHeaps; i++) {
        HeapDesc* hd = heap_desc(i);
        hd->size = -1;
        hd->free = hd->allocated = 0;
    }
    CurrHeap = -1;
    u32 start = (G(arenaStart) + (u32)maxHeaps * sizeof(HeapDesc) + 0x1F) & 0xFFFFFFE0u;
    ArenaStart = (s32)start;
    ArenaEnd = (s32)(G(arenaEnd) & 0xFFFFFFE0u);
    return gmem_host(start);
}

int OSCreateHeap(void* start, void* end) {
    u32 s = (G(start) + 0x1Fu) & ~31u, e = G(end) & ~31u;
    for (int heap = 0; heap < NumHeaps; heap++) {
        HeapDesc* hd = heap_desc(heap);
        if (hd->size < 0) {
            hd->size = (s32)(e - s);
            Cell* c = C(s);
            c->prev = c->next = 0;
            c->size = hd->size;
            hd->free = s;
            hd->allocated = 0;
            return heap;
        }
    }
    return -1;
}

void OSDestroyHeap(int heap) {
    HeapDesc* hd = heap_desc(heap);
    hd->size = -1;
    hd->free = hd->allocated = 0;
}

void* OSGetArenaLo(void) { return gmem_host((u32)ArenaLo); }
void* OSGetArenaHi(void) { return gmem_host((u32)ArenaHi); }
void OSSetArenaLo(void* lo) { ArenaLo = (s32)G(lo); }
void OSSetArenaHi(void* hi) { ArenaHi = (s32)G(hi); }

void* OSAllocFromArenaLo(u32 size, u32 align) {
    u32 p = ((u32)ArenaLo + align - 1) & ~(align - 1);
    u32 lo = (p + size + align - 1) & ~(align - 1);
    ArenaLo = (s32)lo;
    return gmem_host(p);
}

void* OSAllocFromArenaHi(u32 size, u32 align) {
    u32 hi = ((u32)ArenaHi & ~(align - 1)) - size;
    hi &= ~(align - 1);
    ArenaHi = (s32)hi;
    return gmem_host(hi);
}

/* RKO (02/10/26 14:19) — T5.47: OSCheckHeap (OSAlloc.c del SDK, versión release): recorre las celdas ocupadas y las
 * libres del montón comprobando enlaces, rango de la arena, alineación y tamaños; devuelve los bytes libres (sin las
 * cabeceras de 0x20 B) o -1 tras un OSReport con la cadena del DOL y su línea. Mismas comparaciones que el asm: tamaño
 * de celda sin signo frente a 0x40, totales con signo con la vuelta de 32 bits, celda + tamaño < siguiente sin signo. */
void OSReport(const char* fmt, ...);
#define CHEAP_MSG(off) DP(const char, DV_ADDR_gsym_80214A10 + (off)) /* "OSCheckHeap: Failed … in %d" */
#define CHEAP_ASSERT(cond, off, line)              \
    do {                                           \
        if (!(cond)) {                             \
            OSReport(CHEAP_MSG(off), (int)(line)); \
            return -1;                             \
        }                                          \
    } while (0)

long OSCheckHeap(int heap) {
    HeapDesc* hd;
    u32 cell, next, size, start, end;
    s32 total = 0, free_ = 0;

    CHEAP_ASSERT(HeapArrayG != 0, 0x000, 0x382);
    CHEAP_ASSERT(0 <= heap && heap < NumHeaps, 0x024, 0x383);
    hd = DP(HeapDesc, (u32)HeapArrayG + (u32)heap * (u32)sizeof(HeapDesc));
    CHEAP_ASSERT(0 <= hd->size, 0x05C, 0x386);
    CHEAP_ASSERT(hd->allocated == 0 || C(hd->allocated)->prev == 0, 0x084, 0x388);
    start = (u32)ArenaStart;
    end = (u32)ArenaEnd;
    for (cell = hd->allocated; cell != 0; cell = next) {
        CHEAP_ASSERT(start <= cell && cell < end, 0x0D4, 0x38B);
        CHEAP_ASSERT((cell & 0x1F) == 0, 0x114, 0x38C);
        next = C(cell)->next;
        CHEAP_ASSERT(next == 0 || C(next)->prev == cell, 0x14C, 0x38D);
        size = (u32)C(cell)->size;
        CHEAP_ASSERT(size >= 0x40, 0x198, 0x38E);
        CHEAP_ASSERT((size & 0x1F) == 0, 0x1CC, 0x38F);
        total = (s32)((u32)total + size);
        CHEAP_ASSERT(0 < total && total <= hd->size, 0x20C, 0x392);
    }
    CHEAP_ASSERT(hd->free == 0 || C(hd->free)->prev == 0, 0x248, 0x39A);
    for (cell = hd->free; cell != 0; cell = next) {
        CHEAP_ASSERT(start <= cell && cell < end, 0x0D4, 0x39D);
        CHEAP_ASSERT((cell & 0x1F) == 0, 0x114, 0x39E);
        next = C(cell)->next;
        CHEAP_ASSERT(next == 0 || C(next)->prev == cell, 0x14C, 0x39F);
        size = (u32)C(cell)->size;
        CHEAP_ASSERT(size >= 0x40, 0x198, 0x3A0);
        CHEAP_ASSERT((size & 0x1F) == 0, 0x1CC, 0x3A1);
        CHEAP_ASSERT(next == 0 || cell + size < next, 0x290, 0x3A2);
        total = (s32)((u32)total + size);
        free_ = (s32)((u32)free_ + size - 0x20u);
        CHEAP_ASSERT(0 < total && total <= hd->size, 0x20C, 0x3A6);
    }
    CHEAP_ASSERT(total == hd->size, 0x2F0, 0x3AD);
    return free_;
}

/* RKO (02/10/26 14:46) — T5.47: OSGetPhysicalMemSize (OSMemory.c del SDK): lee OSBootInfo.memory_size (0x80000028), que
 * rellena el arranque del port (boot.c) igual que el apploader en la consola. */
u32 OSGetPhysicalMemSize(void);

u32 OSGetPhysicalMemSize(void) { return DP(BeS32, 0x80000028u)->v; }
