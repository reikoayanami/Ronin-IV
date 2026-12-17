/* RKO (26/09/26 20:18) — T5.7: game/slib_memory.c (0x80012C28-0x80013324, G4NJDA). Heap propio del juego (ver
 * game/slib.h: MHeap/MBlock) y pools de nodos de tamaño fijo encima (FDB, FTSK…). El pool general es lbl_80222BA8.
 * La TU empieza en los pools de nodos (fn_80012C28…, sin etiqueta en G4NJDA.map, detrás de MATH_Init) y acaba en
 * M_Init (detrás va un GLIB_DPrintf de otra TU). C++ en el DOL: solo SLIB_M_Free va mangled. */
#include "game/sdk.h"
#include "game/slib.h"

#define M_BLOCK(p) ((MBlock*)((u8*)(p) - M_HDR))
#define M_DATA(b)  ((void*)((u8*)(b) + M_HDR))
#define ALIGN32(n) (((n) + 0x1F) & ~0x1F)

EXTERN_C_BEGIN
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.7): solo asignación de registros (nodo en r8 en vez de r6); probadas formas del bucle, tipos y órdenes. El DOL usa el asm original; el port, el C. */
asm void fn_80012C28(MNodePool* p, u32 count, u32 size) {
    nofralloc
    addi r5, r5, 0x1f
    subi r0, r4, 0x1
    clrrwi r11, r5, 5
    addi r6, r3, 0x10
    stw r11, 0xc(r3)
    cmplwi r0, 0x0
    li r10, 0x0
    stw r4, 0x8(r3)
    stw r6, 0x4(r3)
    lwz r5, 0x4(r3)
    stw r5, 0x0(r3)
    ble lbl_80012CEC
    cmplwi r0, 0x8
    subi r3, r4, 0x9
    ble lbl_80012CC4
    addi r0, r3, 0x7
    addi r5, r11, 0x4
    srwi r0, r0, 3
    mtctr r0
    cmplwi r3, 0x0
    ble lbl_80012CC4
lbl_80012C7C:
    add r7, r6, r5
    addi r10, r10, 0x8
    stw r7, 0x0(r6)
    add r3, r7, r5
    add r6, r3, r5
    stw r3, 0x0(r7)
    add r9, r6, r5
    add r8, r9, r5
    stw r6, 0x0(r3)
    add r7, r8, r5
    add r3, r7, r5
    stw r9, 0x0(r6)
    add r6, r3, r5
    stw r8, 0x0(r9)
    stw r7, 0x0(r8)
    stw r3, 0x0(r7)
    stw r6, 0x0(r3)
    bdnz lbl_80012C7C
lbl_80012CC4:
    subi r3, r4, 0x1
    addi r4, r11, 0x4
    subf r0, r10, r3
    mtctr r0
    cmplw r10, r3
    bge lbl_80012CEC
lbl_80012CDC:
    add r0, r6, r4
    stw r0, 0x0(r6)
    mr r6, r0
    bdnz lbl_80012CDC
lbl_80012CEC:
    li r0, 0x0
    stw r0, 0x0(r6)
    blr
}
#else
void fn_80012C28(MNodePool* p, u32 count, u32 size) {
    FdbFreeNode* node;
    u32 i;

    size = ALIGN32(size);
    p->size = size;
    p->count = count;
    node = (FdbFreeNode*)((u8*)p + 0x10);
    DP_SET(p->nodes, node);
    p->free = p->nodes;
    for (i = 0; i < count - 1; i++) {
        node = DP(FdbFreeNode, DP_SET(node->next, (FdbFreeNode*)((u8*)node + size + 4)));
    }
    node->next = 0;
}
#endif

void* fn_80012CF8(int count, u32 size) {
    MNodePool* p = (MNodePool*)M_Alloc_Full(lbl_80222BA8, (ALIGN32(size) + 4) * count + 0x10);

    fn_80012C28(p, count, size);
    return (void*)p;
}

void* fn_80012D60(int count, u32 size) {
    MNodePool* p = (MNodePool*)F_LoadMalloc(lbl_80222BA8, (ALIGN32(size) + 4) * count + 0x10);

    fn_80012C28(p, count, size);
    return (void*)p;
}

u32 SLIB_GetHeapSize(void* pool, void* block) {
    (void)pool;
    if (block != NULL) {
        return M_BLOCK(block)->size - M_HDR;
    }
    return 0;
}

s32 fn_80012DE4(void* pool, void* block, void* dst) {
    (void)pool;
    if (block != NULL) {
        return SLIB_Return_0(dst, block, M_BLOCK(block)->size - M_HDR);
    }
    return 0;
}

/* Barra de ocupación: una línea amarilla por bloque libre, 600 píxeles = todo el heap, desde (x, y). */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.7): 5 palabras de registros (centinela y escala intercambiados en r26/r27); 720 órdenes de declaraciones y variantes. El DOL usa el asm original; el port, el C. */
EXTERN_C_END
extern "C" const f64 lbl_80277D98; /* 2^52 (u32 → f32) */
extern "C" const f64 lbl_80277DA0; /* 2^52 + 2^31 (s32 → f32) */
EXTERN_C_BEGIN
asm void fn_80012E20(MHeap* h, u32 x, s32 y) {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r25, 0x64(r1)
    mr r25, r3
    mr r28, r4
    mr r29, r5
    lwz r26, 0x14(r3)
    lwz r30, 0x4(r3)
    bl HSD_ClearVtxDesc
    li r3, 0x0
    bl GXSetCurrentMtx
    bl HSD_CObjGetCurrent
    addi r4, r1, 0x8
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x8
    li r4, 0x0
    bl GXLoadPosMtxImm
    lis r3, 0x6800
    addi r3, r3, 0x2
    bl HSD_SetupRenderMode
    li r3, 0x0
    li r4, 0x9
    li r5, 0x0
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x0
    li r4, 0xb
    li r5, 0x1
    li r6, 0x5
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0x10
    li r4, 0x5
    bl HSD_StateSetLineWidth
    li r3, 0x20
    li r4, 0x5
    bl HSD_StateSetPointSize
    lis r3, 0x1b4f
    addi r31, r25, 0x4
    subi r0, r3, 0x7e4b
    mulhwu r0, r0, r26
    mr r27, r31
    srwi r26, r0, 6
lbl_80012EEC:
    lwz r0, 0xc(r31)
    cmpwi r0, 0x0
    bne lbl_80012FAC
    lwz r0, 0x8(r31)
    li r3, 0xa8
    li r4, 0x0
    li r5, 0x2
    divwu r25, r0, r26
    bl GXBegin
    subf r0, r30, r31
    lis r7, 0x4330
    divwu r0, r0, r26
    xoris r5, r29, 0x8000
    stw r7, 0x38(r1)
    lis r6, 0xcc01
    lfd f4, lbl_80277D98(r2)
    li r4, 0xff
    add r3, r28, r0
    stw r5, 0x44(r1)
    add r0, r25, r3
    lfd f2, lbl_80277DA0(r2)
    stw r3, 0x3c(r1)
    li r3, 0x0
    stw r7, 0x40(r1)
    lfd f1, 0x38(r1)
    lfd f0, 0x40(r1)
    fsubs f3, f1, f4
    stw r0, 0x4c(r1)
    fsubs f1, f0, f2
    stw r7, 0x48(r1)
    stfs f3, -0x8000(r6)
    lfd f0, 0x48(r1)
    stfs f1, -0x8000(r6)
    fsubs f1, f0, f4
    stb r4, -0x8000(r6)
    stb r4, -0x8000(r6)
    stb r3, -0x8000(r6)
    stb r4, -0x8000(r6)
    stw r5, 0x54(r1)
    stw r7, 0x50(r1)
    lfd f0, 0x50(r1)
    stfs f1, -0x8000(r6)
    fsubs f0, f0, f2
    stfs f0, -0x8000(r6)
    stb r4, -0x8000(r6)
    stb r4, -0x8000(r6)
    stb r3, -0x8000(r6)
    stb r4, -0x8000(r6)
lbl_80012FAC:
    lwz r31, 0x0(r31)
    cmplw r31, r27
    bne lbl_80012EEC
    lmw r25, 0x64(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}
#else
void fn_80012E20(MHeap* h, u32 x, s32 y) {
    Mtx mtx;
    MBlock* b;
    MBlock* base;
    MBlock* head;
    u32 total;
    u32 len;
    u32 x0;

    total = h->total;
    base = DPP(MBlock, h->head.next);
    HSD_ClearVtxDesc();
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), mtx);
    GXLoadPosMtxImm(mtx, 0);
    HSD_SetupRenderMode(0x68000002);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    HSD_StateSetLineWidth(0x10, 5);
    HSD_StateSetPointSize(0x20, 5);
    b = &h->head;
    head = b;
    total /= 600;
    do {
        if (b->used == 0) {
            len = b->size / total;
            GXBegin(GX_LINES, GX_VTXFMT0, 2);
            x0 = x + (GADDR(b) - GADDR(base)) / total;
            GXPosition2f32(x0, y);
            GXColor4u8(0xFF, 0xFF, 0, 0xFF);
            GXPosition2f32(len + x0, y);
            GXColor4u8(0xFF, 0xFF, 0, 0xFF);
        }
        b = DPP(MBlock, b->next);
    } while (b != head);
}
#endif

int fn_80012FCC(MHeap* h) {
    MBlock* b = &h->head;
    int n = 0;

    do {
        switch (b->used) {
        case 1:
            n++;
            break;
        case 0:
            break;
        default:
            GUEST_CRASH();
            break;
        }
        b = DPP(MBlock, b->next);
    } while (b != &h->head);
    return n;
}

MBlock* HeapGetLastUnused(MHeap* h) {
    MBlock* b = &h->head;
    MBlock* head = b;

    do {
        b = DPP(MBlock, b->next);
    } while (b != head);
    return b;
}

u32 HeapDoNothing(MHeap* h) {
    MBlock* b = &h->head;
    u32 max = 0;
    u32 n;

    do {
        if (b->used == 0) {
            n = b->size - 0x40;
            if (max < n) {
                max = n;
            }
        }
        b = DPP(MBlock, b->next);
    } while (b != &h->head);
    return max;
}

void* fn_80013068(void* pool, void* old, u32 size) {
    void* p;

    size = ALIGN32(size);
    if (old == NULL) {
        p = F_LoadMalloc(pool, size);
    } else {
        SLIB_M_Free(GADDR(pool), old);
        p = F_LoadMalloc(pool, size);
        if (old != p) {
            memcpy(p, old, size);
        }
    }
    return p;
}

void* M_Alloc_Full(void* pool, u32 size) {
    MHeap* h = (MHeap*)pool;
    MBlock* b;
    MBlock* n;
    MBlock* best;
    u32 max;

    size = ALIGN32(size);
    b = &h->head;
    max = 0;
    best = NULL;
    do {
        if (b->used == 0 && max < b->size) {
            max = b->size;
            best = b;
        }
        b = DPP(MBlock, b->next);
    } while (b != &h->head);
    if (best == NULL || max < size + 0x40) {
        return NULL;
    }
    n = (MBlock*)((u8*)best + max - size - M_HDR);
    n->used = 1;
    DP_SET(n->prev, best);
    n->next = best->next;
    n->size = size + M_HDR;
    DP_SET(DPP(MBlock, best->next)->prev, n);
    best->size = max - size - M_HDR;
    DP_SET(best->next, n);
    return M_DATA(n);
}

void* F_LoadMalloc(void* pool, u32 size) {
    MHeap* h = (MHeap*)pool;
    MBlock* start;
    MBlock* b;
    MBlock* n;
    u32 avail;
    u32 rest;
    void* p;

    b = DPP(MBlock, h->cur);
    size = ALIGN32(size);
    start = b;
    do {
        if (b->used == 0) {
            avail = b->size - M_HDR;
            if (avail >= size) {
                rest = avail - size;
                if (rest >= 0x60) {
                    n = (MBlock*)((u8*)b + size + M_HDR);
                    n->used = 0;
                    DP_SET(n->prev, b);
                    n->next = b->next;
                    n->size = rest;
                    DP_SET(DPP(MBlock, b->next)->prev, n);
                    b->size = size + M_HDR;
                    DP_SET(b->next, n);
                }
                p = M_DATA(b);
                b->used = 1;
                h->cur = b->next;
                goto done;
            }
        }
        b = DPP(MBlock, b->next);
    } while (b != start);
    p = NULL;
done:
    return p;
}
EXTERN_C_END

/* RKO (07/11/26 12:37) — T7.12b (A): pool es una DIRECCIÓN DE CONSOLA (en la consola, unsigned long = puntero): DP. Los llamadores pasan
 * GADDR(lbl_80222BA8) (antes, unos el puntero del host como entero y otros GADDR: igual en identidad, no con base variable). */
void SLIB_M_Free(unsigned long pool, void* block) {
    MHeap* h = DP(MHeap, pool);
    MBlock* b = M_BLOCK(block);
    MBlock* prev;
    MBlock* next;
    MBlock* after;

    next = DPP(MBlock, b->next);
    prev = DPP(MBlock, b->prev);
    after = DPP(MBlock, next->next);

    b->used = 0;
    DP_SET(h->cur, b);
    if (prev->used == 0) {
        DP_SET(h->cur, prev);
        prev->next = b->next;
        prev->size += b->size;
        b = prev;
        DP_SET(next->prev, prev);
    }
    if (next->used == 0) {
        b->next = next->next;
        b->size += next->size;
        DP_SET(after->prev, b);
    }
}

EXTERN_C_BEGIN
void M_Init(MHeap* h, void* heap, u32 size) {
    MBlock* b = (MBlock*)heap;

    memset(heap, 0, size);
    h->head.used = 1;
    DP_SET(h->head.prev, b);
    DP_SET(h->head.next, b);
    h->head.size = 0;
    b->used = 0;
    DP_SET(b->prev, &h->head);
    DP_SET(b->next, &h->head);
    b->size = size;
    h->total = size;
    DP_SET(h->cur, b);
}
EXTERN_C_END
