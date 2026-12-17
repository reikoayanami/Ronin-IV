/* RKO (27/09/26 04:20) — T5.3: game/slib_ftask.c (0x80010DC4-0x80011208, G4NJDA). FTSK: cola de tareas de fichero.
 * Las funciones SLIB_Ftsk… y fn_… de pedir un fichero siguen el mismo patrón: si ya hay tarea para esa ruta, terminada y sin
 * error, se recoge el resultado y se libera; si no, se encola una tarea nueva y se devuelve -1 (aún no disponible).
 * C++ en el DOL. */
#include "game/sdk.h"
#include "game/slib.h"

/* RKO (27/09/26 05:45) — T5.4: la TU empieza en 0x80010C04. Los dos estáticos (comparar/copiar los últimos 63
 * caracteres de la ruta; dtk los llamaba strcmp_63/strcmp_63_2) van DETRÁS de quien los usa, como en el DOL. */
static int strcmp_63(char* name, char* path);
static void strcmp_63_2(char* dst, char* path);

EXTERN_C_BEGIN
FtskEntry* fn_80010C04(char* path) {
    FtskLink* link;
    FtskEntry* t;

    for (link = DP(FtskLink, lbl_80222A84.list.next); link->owner != FTSK_END; link = DP(FtskLink, link->next)) {
        t = DP(FtskEntry, link->owner);
        if (strcmp_63(t->name, path) == 0) {
            return t;
        }
    }
    return NULL;
}

FtskEntry* FTSK_Set(char* path) {
    FdbFreeNode* holder;
    FdbFreeNode* node;
    FtskEntry* t;
    FtskLink* tail;

    lbl_80222A84.count++;
    holder = DP(FdbFreeNode, lbl_80222A84.free);
    node = DP(FdbFreeNode, holder->next);
    if (node == NULL) {
        t = NULL;
    } else {
        holder->next = node->next;
        t = (FtskEntry*)((u8*)node + 4);
    }
    tail = DP(FtskLink, lbl_80222A84.list.prev);
    DP_SET(DP(FtskLink, tail->next)->prev, &t->link);
    DP_SET(t->link.owner, t);
    DP_SET(t->link.prev, tail);
    t->link.next = tail->next;
    DP_SET(tail->next, &t->link);
    strcmp_63_2(t->name, path);
    return t;
}
EXTERN_C_END

static int strcmp_63(char* name, char* path) {
    s32 len = strlen(path);

    if (len > 63) {
        path = &path[len - 63];
    }
    return strcmp(name, path);
}

static void strcmp_63_2(char* dst, char* path) {
    s32 len = strlen(path);

    if (len > 63) {
        path = &path[len - 63];
    }
    strcpy(dst, path);
}

void SLIB_FtskClear(void) {
    FtskLink* link;
    FtskLink* next;

    if (lbl_80222A84.free == 0) {
        return;
    }
    for (link = DP(FtskLink, lbl_80222A84.list.next); link->owner != FTSK_END; link = next) {
        next = DP(FtskLink, link->next);
        fn_80010E34(DP(FtskEntry, link->owner));
    }
    if (lbl_80222A84.count != 0) {
        GUEST_CRASH();
    }
}

EXTERN_C_BEGIN
s32 fn_80010E34(FtskEntry* t) {
    FtskLink* p;
    FtskLink* n;
    FdbFreeNode* holder;
    FdbFreeNode* node;
    FtskLink* next;

    if (t == NULL) {
        return 0;
    }
    node = (FdbFreeNode*)((u8*)t - 4);
    lbl_80222A84.count--;
    next = DP(FtskLink, t->link.next);
    t->flags = 0;
    t->state = 0;
    t->name[0] = 0;
    t->result = 0;
    p = DP(FtskLink, t->link.prev);
    n = DP(FtskLink, t->link.next);
    DP_SET(p->next, n);
    DP_SET(n->prev, p);
    holder = DP(FdbFreeNode, lbl_80222A84.free);
    node->next = holder->next;
    DP_SET(holder->next, node);
    return (s32)next->owner;
}

void fn_80010E9C(int max) {
    if (max == 0) {
        lbl_80222A84.count = 0;
        lbl_80222A84.max = 0;
        lbl_80222A84.free = 0;
        lbl_80222A84.list.owner = FTSK_END;
        DP_SET(lbl_80222A84.list.prev, &lbl_80222A84.list);
        DP_SET(lbl_80222A84.list.next, &lbl_80222A84.list);
        return;
    }
    lbl_80222A84.count = 0;
    lbl_80222A84.max = max;
    DP_SET(lbl_80222A84.free, (FdbFreeNode*)fn_80012D60((s16)max, 0xA4));
    lbl_80222A84.list.owner = FTSK_END;
    DP_SET(lbl_80222A84.list.prev, &lbl_80222A84.list);
    DP_SET(lbl_80222A84.list.next, &lbl_80222A84.list);
    fn_800115DC();
}
EXTERN_C_END

s32 SLIB_FtskCacheFile(char* path, unsigned int param, unsigned int unused) {
    FtskEntry* t;
    FdbEntry* e;
    s32 r;

    (void)unused;
    t = fn_80010C04(path);
    if (t != NULL) {
        if (t->flags & FTSK_ERROR) {
            return -1;
        }
        if (!(t->flags & FTSK_DONE)) {
            return -1;
        }
        r = t->size;
        fn_80010E34(t);
        return r;
    }
    e = SLIB_FdbSearch(path);
    if (e != NULL) {
        return e->size;
    }
    t = FTSK_Set(path);
    t->flags = 0x20;
    t->state = 2;
    t->result = 0;
    t->unk18 = 0;
    t->size = 0;
    t->unk20 = 0;
    t->param = param;
    return -1;
}

EXTERN_C_BEGIN
#define FTSK_REQUEST(name, type)                    \
    s32 name(char* path) {                          \
        FtskEntry* t;                               \
        s32 r;                                      \
                                                    \
        t = fn_80010C04(path);                      \
        if (t != NULL) {                            \
            if (t->flags & FTSK_ERROR) {            \
                return -1;                          \
            }                                       \
            if (!(t->flags & FTSK_DONE)) {          \
                return -1;                          \
            }                                       \
            r = t->result;                          \
            fn_80010E34(t);                         \
            return r;                                \
        }                                           \
        t = FTSK_Set(path);                         \
        t->flags = (type);                          \
        t->state = 2;                               \
        t->result = 0;                              \
        t->unk18 = 0;                               \
        t->size = 0;                                \
        t->unk20 = 0;                               \
        return -1;                                  \
    }
FTSK_REQUEST(fn_80010FF8, 8)
FTSK_REQUEST(fn_80011090, 4)
FTSK_REQUEST(fn_80011128, 2)
EXTERN_C_END

s32 SLIB_FtskNum(void) {
    FtskLink* link;
    s32 n = 0;

    if (lbl_80222A84.free == 0) {
        return 0;
    }
    for (link = DP(FtskLink, lbl_80222A84.list.next); link->owner != FTSK_END; link = DP(FtskLink, link->next)) {
        if (!(DP(FtskEntry, link->owner)->flags & FTSK_DONE)) {
            n++;
        }
    }
    return n;
}
