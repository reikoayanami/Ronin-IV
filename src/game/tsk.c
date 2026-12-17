/* RKO (26/09/26 21:59) — T5.15: game/tsk.c (0x80014894-0x80015200, G4NJDA; nombre de TU propio). Planificador de
 * tareas del juego: 30 prioridades, cada una con un nodo centinela en lbl_80222FC8[30]; todos los nodos (centinelas y
 * tareas) forman UNA lista circular: los centinelas tienen fn = 0 y cada tarea va delante del centinela de la
 * prioridad siguiente. Nodo = {siguiente, anterior, fn, pool} + datos de la tarea (fn recibe los datos y un mensaje).
 * TsksExec(a, b) ejecuta las prioridades [a, b) (el bucle de frame: 0-4, 5-24 y, al dibujar, 25-29).
 * C++ en el DOL. */
#include "game/sdk.h"
#include "game/slib.h"

typedef struct DISC_STRUCT TskNode {
    DISC_PTR(struct TskNode) next;  /* 0x0 */
    DISC_PTR(struct TskNode) prev;  /* 0x4 */
    DISC_PTR(void) fn;              /* 0x8 int fn(void* datos, int msg) (GFN); 0 = centinela */
    DISC_PTR(FdbFreeNode) pool;     /* 0xC pool de nodos de donde salió (0 = heap lbl_80222BA8) */
} TskNode;
GMEM_ASSERT_SIZE(TskNode, 0x10);

typedef int (*TskFunc)(void* data, int msg);
#define TSK_NPRIO 30
#define TSK_DATA(n) ((void*)((u8*)(n) + sizeof(TskNode)))
#define TSK_NODE(d) ((TskNode*)((u8*)(d) - sizeof(TskNode)))

EXTERN_C_BEGIN
extern TskNode lbl_80222FC8[TSK_NPRIO];
extern gs32 lbl_80277048;              /* mensajes recibidos (TskReciveMsg) en el envío en curso */

void fn_800148BC(TskNode* head);
int fn_80014904(TskNode* head);
int TskSendMsgTOT_Inner(TskNode* head, int msg, int cnt);
void TskExec(TskNode* head);
void fn_80014D60(TskNode* heads, int n);

void fn_80014894(void) {
    fn_800148BC(lbl_80222FC8);
}

/* recorrido vacío (quedó de un volcado de depuración) */
void fn_800148BC(TskNode* head) {
    TskNode* p = head;

    do {
        do {
            p = DPP(TskNode, p->next);
        } while (p->fn != 0);
    } while (p != head);
}

/* RKO (08/10/26 19:54) — T5.55: devuelve el nº de tareas de fn_80014904 (el asm lo deja en r3 y fn_8002C9B4 lo usa); antes era
 * void y el port dependía de que GCC dejara el valor en rax */
int fn_800148DC(void) {
    return fn_80014904(lbl_80222FC8);
}

/* nº de tareas */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.15): política de velocidad. El DOL usa el asm original; el port, el C. */
asm int fn_80014904(TskNode* head) {
    nofralloc
    li r5, 0x0
    mr r4, r3
lbl_8001490C:
    lwz r3, 0x0(r3)
    cmplw r3, r4
    beq lbl_8001492C
    lwz r0, 0x8(r3)
    cmplwi r0, 0x0
    beq lbl_8001490C
    addi r5, r5, 0x1
    b lbl_8001490C
lbl_8001492C:
    mr r3, r5
    blr
}
#else
int fn_80014904(TskNode* head) {
    TskNode* p = head;
    int n = 0;

    for (;;) {
        p = DPP(TskNode, p->next);
        if (p == head) {
            break;
        }
        if (p->fn != 0) {
            n++;
        }
    }
    return n;
}
#endif

/* datos de la primera tarea con esa función, o NULL */
void* fn_80014934(void* fn) {
    TskNode* p = lbl_80222FC8;

    for (;;) {
        p = DPP(TskNode, p->next);
        if (p == lbl_80222FC8) {
            break;
        }
        if (GA_RAW(p->fn) == GA_RAW(fn)) {
            return TSK_DATA(p);
        }
    }
    return NULL;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.15): política de velocidad. El DOL usa el asm original; el port, el C. */
asm void TskFree(void* data) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r5, -0x10(r3)
    lwz r4, -0xc(r3)
    stw r5, 0x0(r4)
    stw r4, 0x4(r5)
    lwz r4, -0x4(r3)
    cmplwi r4, 0x0
    beq lbl_800149A0
    lwz r0, 0x0(r4)
    stwu r0, -0x14(r3)
    stw r3, 0x0(r4)
    b lbl_800149B0
lbl_800149A0:
    lis r5, lbl_80222BA8@ha
    subi r4, r3, 0x10
    addi r3, r5, lbl_80222BA8@l
    bl SLIB_M_Free
lbl_800149B0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void TskFree(void* data) {
    TskNode* n = TSK_NODE(data);
    TskNode* next = DPP(TskNode, n->next);
    TskNode* prev = DPP(TskNode, n->prev);
    FdbFreeNode* pool;
    FdbFreeNode* fr;

    prev->next = n->next;
    DP_SET(next->prev, prev);
    pool = DPP(FdbFreeNode, n->pool);
    if (pool != NULL) {
        fr = (FdbFreeNode*)((u8*)n - 4);
        fr->next = pool->next;
        DP_SET(pool->next, fr);
        return;
    }
    SLIB_M_Free(GADDR(lbl_80222BA8), (void*)n);
}
#endif

int TskSendMsgTOT(int prio, int msg, int cnt) {
    return TskSendMsgTOT_Inner(&lbl_80222FC8[prio], msg, cnt);
}

/* envía msg a las tareas de una prioridad (hasta el siguiente centinela); cnt > 0: para al recibirse cnt veces */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.15): política de velocidad. El DOL usa el asm original; el port, el C. */
asm int TskSendMsgTOT_Inner(TskNode* head, int msg, int cnt) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    li r3, -0x1
    stw r0, lbl_80277048(r13)
lbl_80014A20:
    lwz r29, 0x0(r29)
    lwz r12, 0x8(r29)
    cmplwi r12, 0x0
    beq lbl_80014A54
    mr r4, r30
    addi r3, r29, 0x10
    mtctr r12
    bctrl
    cmpwi r31, 0x0
    beq lbl_80014A20
    lwz r0, lbl_80277048(r13)
    cmpw r0, r31
    blt lbl_80014A20
lbl_80014A54:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
int TskSendMsgTOT_Inner(TskNode* head, int msg, int cnt) {
    TskNode* p = head;
    TskFunc fn;
    int r = -1;

    lbl_80277048.v = 0;
    for (;;) {
        p = DPP(TskNode, p->next);
        fn = GFNCALL(TskFunc, p->fn);
        if (fn == NULL) {
            break;
        }
        r = fn(TSK_DATA(p), msg);
        if (cnt != 0 && lbl_80277048.v >= cnt) {
            break;
        }
    }
    return r;
}
#endif

int TskSendMsgFunc(void* data, int msg) {
    TskFunc fn = GFNCALL(TskFunc, TSK_NODE(data)->fn);
    int r = -1;

    if (fn != NULL) {
        r = fn(data, msg);
    }
    return r;
}

/* envía msg a todas las tareas; cnt > 0: para al recibirse cnt veces */
int TskSendMsgCnt(int msg, int cnt) {
    TskNode* p = lbl_80222FC8;
    TskNode* next;
    TskFunc fn;
    int r = -1;

    lbl_80277048.v = 0;
    for (;;) {
        fn = GFNCALL(TskFunc, p->fn);
        next = DPP(TskNode, p->next);
        if (fn != NULL) {
            r = fn(TSK_DATA(p), msg);
            if (cnt != 0 && lbl_80277048.v >= cnt) {
                break;
            }
        }
        if (next == lbl_80222FC8) {
            break;
        }
        p = next;
    }
    return r;
}

int TskSendMsg(int msg) {
    TskNode* p = lbl_80222FC8;
    TskNode* next;
    TskFunc fn;
    int r = -1;

    lbl_80277048.v = 0;
    for (;;) {
        fn = GFNCALL(TskFunc, p->fn);
        next = DPP(TskNode, p->next);
        if (fn != NULL) {
            r = fn(TSK_DATA(p), msg);
        }
        if (next == lbl_80222FC8) {
            break;
        }
        p = next;
    }
    return r;
}

#if defined(__MWERKS__)
/* NONMATCHING en C (T5.15): política de velocidad. El DOL usa el asm original; el port, el C. */
asm void TskReciveMsg(void) {
    nofralloc
    lwz r3, lbl_80277048(r13)
    addi r3, r3, 0x1
    stw r3, lbl_80277048(r13)
    blr
}
#else
void TskReciveMsg(void) {
    lbl_80277048.v++;
}
#endif

void TskExecFunc(void* data) {
    TskFunc fn = GFNCALL(TskFunc, TSK_NODE(data)->fn);

    if (fn != NULL) {
        fn(data, 0);
    }
}

void TsksExec(int from, int to) {
    TskNode* head = &lbl_80222FC8[from];
    int i;

    for (i = from; i < to; i++) {
        TskExec(head);
        head++;
    }
}

void TskExec(TskNode* head) {
    TskNode* p = head;
    TskFunc fn;

    for (;;) {
        p = DPP(TskNode, p->next);
        fn = GFNCALL(TskFunc, p->fn);
        if (fn == NULL) {
            break;
        }
        fn(TSK_DATA(p), 0);
    }
}

/* mensaje 0 a todas las tareas */
void fn_80014CC4(void) {
    TskNode* p = lbl_80222FC8;
    TskNode* next;
    TskFunc fn;

    for (;;) {
        fn = GFNCALL(TskFunc, p->fn);
        next = DPP(TskNode, p->next);
        if (fn != NULL) {
            fn(TSK_DATA(p), 0);
        }
        if (next == lbl_80222FC8) {
            break;
        }
        p = next;
    }
}

void fn_80014D2C(void) {
    lbl_80277048.v = 0;
    fn_80014D60(lbl_80222FC8, TSK_NPRIO);
}

/* encadena n centinelas en una lista circular vacía de tareas */
#if defined(__MWERKS__)
/* NONMATCHING en C (T5.15): política de velocidad. El DOL usa el asm original; el port, el C. */
asm void fn_80014D60(TskNode* heads, int n) {
    nofralloc
    stwu r1, -0x20(r1)
    li r6, 0x0
    subic. r0, r4, 0x1
    li r5, 0x0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r3, 0x0(r3)
    stw r3, 0x4(r3)
    stw r6, 0x8(r3)
    stw r6, 0xc(r3)
    ble lbl_80014F10
    subi r0, r4, 0x1
    subi r6, r4, 0x9
    cmpwi r0, 0x8
    ble lbl_80014EC8
    addi r0, r6, 0x7
    mr r7, r3
    srwi r0, r0, 3
    mtctr r0
    cmpwi r6, 0x0
    ble lbl_80014EC8
lbl_80014DB8:
    lwz r6, 0x0(r7)
    addi r29, r7, 0x10
    li r0, 0x0
    addi r30, r7, 0x20
    stw r6, 0x10(r7)
    addi r31, r7, 0x30
    addi r12, r7, 0x40
    addi r11, r7, 0x50
    stw r7, 0x14(r7)
    addi r10, r7, 0x60
    addi r9, r7, 0x70
    addi r8, r7, 0x80
    stw r29, 0x4(r6)
    addi r5, r5, 0x8
    stw r29, 0x0(r7)
    stw r0, 0x18(r7)
    stw r0, 0x1c(r7)
    lwz r6, 0x10(r7)
    stw r6, 0x20(r7)
    stw r29, 0x24(r7)
    stw r30, 0x4(r6)
    stw r30, 0x10(r7)
    stw r0, 0x28(r7)
    stw r0, 0x2c(r7)
    lwz r6, 0x20(r7)
    stw r6, 0x30(r7)
    stw r30, 0x34(r7)
    stw r31, 0x4(r6)
    stw r31, 0x20(r7)
    stw r0, 0x38(r7)
    stw r0, 0x3c(r7)
    lwz r6, 0x30(r7)
    stw r6, 0x40(r7)
    stw r31, 0x44(r7)
    stw r12, 0x4(r6)
    stw r12, 0x30(r7)
    stw r0, 0x48(r7)
    stw r0, 0x4c(r7)
    lwz r6, 0x40(r7)
    stw r6, 0x50(r7)
    stw r12, 0x54(r7)
    stw r11, 0x4(r6)
    stw r11, 0x40(r7)
    stw r0, 0x58(r7)
    stw r0, 0x5c(r7)
    lwz r6, 0x50(r7)
    stw r6, 0x60(r7)
    stw r11, 0x64(r7)
    stw r10, 0x4(r6)
    stw r10, 0x50(r7)
    stw r0, 0x68(r7)
    stw r0, 0x6c(r7)
    lwz r6, 0x60(r7)
    stw r6, 0x70(r7)
    stw r10, 0x74(r7)
    stw r9, 0x4(r6)
    stw r9, 0x60(r7)
    stw r0, 0x78(r7)
    stw r0, 0x7c(r7)
    lwz r6, 0x70(r7)
    stw r6, 0x80(r7)
    stw r9, 0x84(r7)
    stw r8, 0x4(r6)
    stw r8, 0x70(r7)
    stw r0, 0x88(r7)
    stw r0, 0x8c(r7)
    addi r7, r7, 0x80
    bdnz lbl_80014DB8
lbl_80014EC8:
    subi r4, r4, 0x1
    slwi r7, r5, 4
    subf r0, r5, r4
    li r6, 0x0
    add r3, r3, r7
    mtctr r0
    cmpw r5, r4
    bge lbl_80014F10
lbl_80014EE8:
    lwz r4, 0x0(r3)
    addi r5, r3, 0x10
    stw r4, 0x10(r3)
    stw r3, 0x14(r3)
    stw r5, 0x4(r4)
    stw r5, 0x0(r3)
    stw r6, 0x18(r3)
    stw r6, 0x1c(r3)
    addi r3, r3, 0x10
    bdnz lbl_80014EE8
lbl_80014F10:
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    addi r1, r1, 0x20
    blr
}
#else
void fn_80014D60(TskNode* heads, int n) {
    TskNode* p;
    TskNode* q;
    int i;

    DP_SET(heads->next, heads);
    DP_SET(heads->prev, heads);
    heads->fn = 0;
    heads->pool = 0;
    for (i = 0, p = heads; i < n - 1; i++, p++) {
        q = p + 1;
        q->next = p->next;
        DP_SET(q->prev, p);
        DP_SET(DPP(TskNode, p->next)->prev, q);
        DP_SET(p->next, q);
        q->fn = 0;
        q->pool = 0;
    }
}
#endif

/* inserta n al final de la prioridad prio (delante del centinela prio + 1) */
static inline void tsk_link_tail(TskNode* n, int prio) {
    TskNode* after;
    TskNode* last;

    last = DPP(TskNode, lbl_80222FC8[(prio + 1) % TSK_NPRIO].prev);
    after = DPP(TskNode, last->next);
    DP_SET(n->next, after);
    DP_SET(n->prev, last);
    DP_SET(after->prev, n);
    DP_SET(last->next, n);
}

/* tarea desde un pool de nodos (fn_80014FBC/fn_80014FE0) */
void* fn_80014F24(int prio, void* fn, MNodePool* pool) {
    FdbFreeNode* fr = DPP(FdbFreeNode, pool->free);
    TskNode* n;

    if (fr == NULL) {
        n = NULL;
    } else {
        n = (TskNode*)((u8*)fr + 4);
        pool->free = fr->next;
    }
    if (n == NULL) {
        return NULL;
    }
    tsk_link_tail(n, prio);
    DP_SET_RAW(n->fn, fn);
    n->pool = 0;
    DP_SET(n->pool, (FdbFreeNode*)pool);
    return TSK_DATA(n);
}

void* fn_80014FBC(int count, u32 size) {
    return fn_80012CF8(count, size + sizeof(TskNode));
}

void* fn_80014FE0(int count, u32 size) {
    return fn_80012D60(count, size + sizeof(TskNode));
}

void* fn_80015004(int prio, void* fn, u32 size) {
    TskNode* n = (TskNode*)M_Alloc_Full(lbl_80222BA8, size + sizeof(TskNode));

    if (n == NULL) {
        return NULL;
    }
    tsk_link_tail(n, prio);
    DP_SET_RAW(n->fn, fn);
    n->pool = 0;
    return TSK_DATA(n);
}

void* TskSetPrevMalloc(int prio, void* fn, u32 size) {
    TskNode* n = (TskNode*)F_LoadMalloc(lbl_80222BA8, size + sizeof(TskNode));

    if (n == NULL) {
        return NULL;
    }
    tsk_link_tail(n, prio);
    DP_SET_RAW(n->fn, fn);
    n->pool = 0;
    return TSK_DATA(n);
}

/* inserta al principio de la prioridad prio (detrás de su centinela) */
void* TskSetNextMalloc(int prio, void* fn, u32 size) {
    TskNode* n = (TskNode*)F_LoadMalloc(lbl_80222BA8, size + sizeof(TskNode));
    TskNode* after;
    TskNode* head;

    if (n == NULL) {
        return NULL;
    }
    head = &lbl_80222FC8[prio];
    after = DPP(TskNode, head->next);
    DP_SET(n->next, after);
    DP_SET(n->prev, head);
    DP_SET(after->prev, n);
    DP_SET(head->next, n);
    DP_SET_RAW(n->fn, fn);
    n->pool = 0;
    return TSK_DATA(n);
}
EXTERN_C_END
