/* RKO (27/09/26 03:00) — T5.2: game/slib_ram.c (G4NJDA). FDB: caché de ficheros en la ARAM. SLIB_FdbSetFile copia un
 * fichero a la zona de ARAM de la FDB (cur → lbl_80277018) y lo registra en una lista doblemente enlazada con centinela;
 * SLIB_FdbSearch la recorre comparando los últimos 15 caracteres de la ruta. C++ en el DOL.
 * RKO (27/09/26 05:40) — T5.4: la TU llega hasta 0x80010C04 (nombre, borrado, purga, init y copias por ARQ). */
#include "game/sdk.h"
#include "game/slib.h"

/* RKO (26/09/26 20:08) — T5.6: la TU empieza en 0x8001030C (recorrido vacío, compactación de la ARAM y lectura
 * parcial desde la FDB). */
#define FDB_MARK 0x80000000u /* mode: entrada ya colocada durante la compactación */

EXTERN_C_BEGIN
void DoNothing_IterLoadedFPK(int verbose) {
    FdbLink* link;

    if (verbose) {
        for (link = DP(FdbLink, lbl_80222A50.list.next); link->owner != FDB_END; link = DP(FdbLink, link->next)) {
        }
    }
}

/* Compacta la zona de ARAM: coloca las entradas de menor a mayor `data` a partir de 0, copiándolas por MEM1. */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.6): MWCC guarda la dirección de lbl_80222BA8 en un registro (r30) durante todo el bucle y el
 * original la recalcula en cada llamada (usa solo r29-r31); ni el acceso directo, ni goto, ni un inline, ni la forma de
 * la expresión lo cambian. El DOL usa el asm original; el port, el C. */
asm void fn_80010338(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_80222A50@ha
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_80222A50@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r0, 0x4(r31)
lbl_80010360:
    lwz r4, lbl_80277018(r13)
    li r30, 0x0
    lwz r5, 0x18(r31)
    b lbl_80010394
lbl_80010370:
    lwz r0, 0x0(r3)
    clrrwi. r0, r0, 31
    bne lbl_80010390
    lwz r0, 0x10(r3)
    cmplw r0, r4
    bge lbl_80010390
    mr r30, r3
    mr r4, r0
lbl_80010390:
    lwz r5, 0x8(r5)
lbl_80010394:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x1
    bne lbl_80010370
    cmplwi r30, 0x0
    beq lbl_80010430
    lwz r0, 0x0(r30)
    oris r0, r0, 0x8000
    stw r0, 0x0(r30)
    lwz r0, 0x10(r30)
    lwz r3, 0x4(r31)
    cmplw r0, r3
    bne lbl_800103D4
    lwz r0, 0x14(r30)
    add r0, r3, r0
    stw r0, 0x4(r31)
    b lbl_80010360
lbl_800103D4:
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x14(r30)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lwz r4, 0x10(r30)
    mr r29, r3
    lwz r5, 0x14(r30)
    bl fn_80010AC4
    lwz r0, 0x4(r31)
    mr r4, r29
    stw r0, 0x10(r30)
    lwz r3, 0x10(r30)
    lwz r5, 0x14(r30)
    bl fn_80010B54
    lwz r5, 0x4(r31)
    lis r3, lbl_80222BA8@ha
    lwz r0, 0x14(r30)
    addi r3, r3, lbl_80222BA8@l
    mr r4, r29
    add r0, r5, r0
    stw r0, 0x4(r31)
    bl SLIB_M_Free
    b lbl_80010360
lbl_80010430:
    lwz r4, 0x18(r31)
    b lbl_80010448
lbl_80010438:
    lwz r0, 0x0(r3)
    clrlwi r0, r0, 1
    stw r0, 0x0(r3)
    lwz r4, 0x8(r4)
lbl_80010448:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_80010438
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
void fn_80010338(void) {
    FdbLink* link;
    FdbEntry* e;
    FdbEntry* best;
    u32 min;
    void* tmp;

    lbl_80222A50.cur = 0;
loop:
    min = lbl_80277018.v;
    best = NULL;
    for (link = DP(FdbLink, lbl_80222A50.list.next); link->owner != FDB_END; link = DP(FdbLink, link->next)) {
        e = DP(FdbEntry, link->owner);
        if (!(e->mode & FDB_MARK) && e->data < min) {
            best = e;
            min = e->data;
        }
    }
    if (best != NULL) {
        best->mode |= FDB_MARK;
        if (best->data == lbl_80222A50.cur) {
            lbl_80222A50.cur += best->size;
            goto loop;
        }
        tmp = F_LoadMalloc(lbl_80222BA8, best->size);
        fn_80010AC4(tmp, best->data, best->size);
        best->data = lbl_80222A50.cur;
        fn_80010B54(best->data, tmp, best->size);
        lbl_80222A50.cur += best->size;
        SLIB_M_Free(GADDR(lbl_80222BA8), tmp);
        goto loop;
    }
    for (link = DP(FdbLink, lbl_80222A50.list.next); link->owner != FDB_END; link = DP(FdbLink, link->next)) {
        DP(FdbEntry, link->owner)->mode &= ~FDB_MARK;
    }
}
#endif

/* F_LoadSize desde la FDB: `size` bytes a partir de `offset` dentro del fichero cacheado. */
u32 fn_80010470(char* path, void* buf, s32 offset, s32 size) {
    FdbEntry* e;

    e = SLIB_FdbSearch(path);
    if (e == NULL) {
        return 0;
    }
    fn_80010AC4(buf, e->data + offset, size);
    return size;
}
EXTERN_C_END

unsigned int SLIB_FdbLoad(char* path, void* buf) {
    FdbEntry* e;

    e = SLIB_FdbSearch(path);
    if (e == NULL) {
        return 0;
    }
    fn_80010AC4(buf, e->data, e->size);
    return e->size;
}

unsigned int SLIB_FdbGetLength(char* path) {
    FdbEntry* e = SLIB_FdbSearch(path);
    return e != NULL ? e->size : 0;
}

int SLIB_FdbIsFile(char* path) {
    FdbEntry* e = SLIB_FdbSearch(path);
    return e == NULL ? 1 : 0;
}

FdbEntry* SLIB_FdbSearch(char* path) {
    FdbLink* link;
    FdbEntry* e;

    for (link = DP(FdbLink, lbl_80222A50.list.next); link->owner != FDB_END; link = DP(FdbLink, link->next)) {
        e = DP(FdbEntry, link->owner);
        if (SLIB_AreSameFile(e->name, path) == 0) {
            return e;
        }
    }
    return NULL;
}

EXTERN_C_BEGIN
FdbEntry* _SLIB_FdbSetFile(u32 aram, char* path) {
    FdbFreeNode* holder;
    FdbFreeNode* node;
    FdbEntry* e;
    FdbLink* tail;

    lbl_80222A50.count++;
    holder = DP(FdbFreeNode, lbl_80222A50.free);
    node = DP(FdbFreeNode, holder->next);
    if (node == NULL) {
        e = NULL;
    } else {
        holder->next = node->next;
        e = (FdbEntry*)((u8*)node + 4);
    }
    tail = DP(FdbLink, lbl_80222A50.list.prev);
    DP_SET(DP(FdbLink, tail->next)->prev, &e->link);
    DP_SET(e->link.owner, e);
    DP_SET(e->link.prev, tail);
    e->link.next = tail->next;
    DP_SET(tail->next, &e->link);
    fn_800108B4(e->name, path);
    e->data = aram;
    return e;
}
EXTERN_C_END

FdbEntry* SLIB_FdbSetFile(char* path, void* data, unsigned int size, unsigned int mode) {
    FdbManager* m = &lbl_80222A50;
    u32 dst;
    FdbEntry* e;

    size = (size + 0x1F) & ~0x1F;
    if (m->count + 1 >= m->max) {
        return NULL;
    }
    dst = m->cur;
    if (dst + size >= lbl_80277018.v) {
        return NULL;
    }
    fn_80010B54(dst, data, size);
    m->cur = m->cur + size;
    if (lbl_80277010.v < m->cur) {
        lbl_80277010.v = m->cur;
    }
    e = _SLIB_FdbSetFile(dst, path);
    e->size = size;
    e->mode = mode;
    e->unk18 = 0;
    return e;
}

FdbEntry* SLIB_FdbAutoCache(char* path, void* buf, unsigned int size) {
    if (lbl_80222A50.autocache == 0) {
        return NULL;
    }
    return SLIB_FdbSetFile(path, buf, size, lbl_80222A50.autocache);
}

unsigned int SLIB_FdbSetAutoCache(unsigned int mode) {
    unsigned int old = lbl_80222A50.autocache;
    lbl_80222A50.autocache = mode;
    return old;
}

FdbEntry* SLIB_FdbCacheFile(char* path, unsigned int mode, unsigned long unused1, unsigned long unused2) {
    FdbEntry* e;
    void* buf;
    u32 size;

    (void)unused1;
    (void)unused2;
    e = SLIB_FdbSearch(path);
    if (e != NULL) {
        return e;
    }
    buf = SLIB_LoadMallocFile(path);
    if (buf == NULL) {
        return NULL;
    }
    size = SLIB_GetHeapSize(lbl_80222BA8, buf);
    e = SLIB_FdbSetFile(path, buf, size, mode);
    SLIB_M_Free(GADDR(lbl_80222BA8), buf);
    return e;
}

EXTERN_C_BEGIN
int SLIB_AreSameFile(char* name, char* path) {
    s32 len = strlen(path);

    if (len > 15) {
        path = &path[len - 15];
    }
    return strcmp(name, path);
}
EXTERN_C_END

EXTERN_C_BEGIN
void fn_800108B4(char* dst, char* path) {
    s32 len = strlen(path);

    if (len > 15) {
        path = &path[len - 15];
    }
    strcpy(dst, path);
}

s32 fn_8001090C(FdbEntry* e) {
    FdbLink* p;
    FdbLink* n;
    FdbFreeNode* holder;
    FdbFreeNode* node;
    FdbLink* next;

    if (e == NULL) {
        return 0;
    }
    node = (FdbFreeNode*)((u8*)e - 4);
    lbl_80222A50.count--;
    next = DP(FdbLink, e->link.next);
    e->mode = 0;
    e->name[0] = 0;
    e->data = 0;
    p = DP(FdbLink, e->link.prev);
    n = DP(FdbLink, e->link.next);
    DP_SET(p->next, n);
    DP_SET(n->prev, p);
    holder = DP(FdbFreeNode, lbl_80222A50.free);
    node->next = holder->next;
    DP_SET(holder->next, node);
    return (s32)next->owner;
}

s32 fn_80010970(u32 mask, u32 keep) {
    FdbLink* link;
    FdbLink* next;
    FdbEntry* e;
    s32 n = 0;

    if (lbl_80222A50.free == 0) {
        return 0;
    }
    for (link = DP(FdbLink, lbl_80222A50.list.next); link->owner != FDB_END; link = next) {
        e = DP(FdbEntry, link->owner);
        next = DP(FdbLink, link->next);
        if (mask == 0 || (e->mode & mask)) {
            if (!(e->mode & keep)) {
                fn_8001090C(e);
                n++;
            }
        }
    }
    return n;
}

void fn_80010A1C(int max) {
    if (max == 0) {
        lbl_80222A50.autocache = 0;
        lbl_80222A50.cur = 0;
        lbl_80222A50.count = 0;
        lbl_80222A50.max = 0;
        lbl_80222A50.free = 0;
        lbl_80222A50.list.owner = FDB_END;
        DP_SET(lbl_80222A50.list.prev, &lbl_80222A50.list);
        DP_SET(lbl_80222A50.list.next, &lbl_80222A50.list);
        return;
    }
    lbl_80222A50.autocache = 0;
    lbl_80222A50.max = max;
    lbl_80222A50.cur = 0;
    lbl_80222A50.count = 0;
    DP_SET(lbl_80222A50.free, (FdbFreeNode*)fn_80012D60((s16)max, 0x2C));
    lbl_80222A50.list.owner = FDB_END;
    DP_SET(lbl_80222A50.list.prev, &lbl_80222A50.list);
    DP_SET(lbl_80222A50.list.next, &lbl_80222A50.list);
}

u32 fn_80010AC4(void* dst, u32 aram, u32 size) {
    lbl_80277014.v = 1;
    DCInvalidateRange(dst, size);
    ARQPostRequest(lbl_80222A30, 0, ARQ_TYPE_ARAM_TO_MRAM, 1, lbl_8027701C.v + aram, GADDR(dst), size, fn_80010BEC);
    while (lbl_80277014.v != 0) {
    }
    return size;
}

u32 fn_80010B54(u32 aram, void* src, u32 size) {
    lbl_80277014.v = 1;
    DCFlushRange(src, (size + 0x1F) & ~0x1F);
    ARQPostRequest(lbl_80222A30, 0, ARQ_TYPE_MRAM_TO_ARAM, 1, GADDR(src), lbl_8027701C.v + aram, size, fn_80010BEC);
    while (lbl_80277014.v != 0) {
    }
    return size;
}

void fn_80010BEC(u32 request) {
    (void)request;
    lbl_80277014.v = 0;
}

void fn_80010BF8(u32 base, u32 size) {
    lbl_8027701C.v = base;
    lbl_80277018.v = size;
}
EXTERN_C_END
