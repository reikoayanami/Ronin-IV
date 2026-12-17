/* RKO (26/09/26 21:58) — T5.15: planificador de tareas (game/tsk.c) en el port: orden de ejecución por prioridad y
 * dentro de ella (TskSetPrevMalloc al final, TskSetNextMalloc al principio), mensajes (TskSendMsg, TskSendMsgTOT,
 * TskSendMsgCnt con TskReciveMsg), búsqueda y cuenta, TskFree al heap y a un pool de nodos (fn_80014FE0 + fn_80014F24).
 * Las tareas son funciones del test: se guardan con GFNP (dirección sintética) y se llaman con GFNCALL. */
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

void fn_80014D2C(void);
void TsksExec(int from, int to);
int TskSendMsg(int msg);
int TskSendMsgTOT(int prio, int msg, int cnt);
int TskSendMsgCnt(int msg, int cnt);
void TskReciveMsg(void);
void TskFree(void* data);
void* TskSetPrevMalloc(int prio, void* fn, u32 size);
void* TskSetNextMalloc(int prio, void* fn, u32 size);
void* fn_80014934(void* fn);
int fn_80014904(void* head);
void* fn_80014FE0(int count, u32 size);
void* fn_80014F24(int prio, void* fn, MNodePool* pool);
extern u8 lbl_80222FC8[];

static char log_[256];
static int task_a(void* data, int msg) {
    char b[16];
    snprintf(b, sizeof(b), "A%d:%d ", *(u8*)data, msg);
    strcat(log_, b);
    return 10 + msg;
}
static int task_b(void* data, int msg) {
    char b[16];
    snprintf(b, sizeof(b), "B%d:%d ", *(u8*)data, msg);
    strcat(log_, b);
    if (msg == 7) TskReciveMsg();
    return 20 + msg;
}

int main(void) {
    if (gmem_init() != 0) return 1;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(0x80A00000u), 0x100000);
    fn_80014D2C();
    CHECK(fn_80014904(lbl_80222FC8) == 0);

    u8* a1 = TskSetPrevMalloc(5, GFNP(task_a), 4);
    u8* a2 = TskSetPrevMalloc(5, GFNP(task_a), 4);
    u8* b1 = TskSetNextMalloc(5, GFNP(task_b), 4); /* delante de a1 */
    u8* b2 = TskSetPrevMalloc(0, GFNP(task_b), 4);
    u8* a3 = TskSetPrevMalloc(29, GFNP(task_a), 4);
    *a1 = 1, *a2 = 2, *b1 = 3, *b2 = 4, *a3 = 5;
    CHECK(fn_80014904(lbl_80222FC8) == 5);

    TsksExec(0, 30);
    CHECK(!strcmp(log_, "B4:0 B3:0 A1:0 A2:0 A5:0 "));
    log_[0] = 0;
    TsksExec(1, 5); /* nada en 1-4 */
    CHECK(log_[0] == 0);
    CHECK(TskSendMsg(3) == 13 && !strcmp(log_, "B4:3 B3:3 A1:3 A2:3 A5:3 ")); /* devuelve lo de la última */
    log_[0] = 0;
    CHECK(TskSendMsgTOT(5, 2, 0) == 12 && !strcmp(log_, "B3:2 A1:2 A2:2 "));
    log_[0] = 0;
    CHECK(TskSendMsgCnt(7, 2) == 27 && !strcmp(log_, "B4:7 B3:7 ")); /* para al 2.º TskReciveMsg */
    CHECK(fn_80014934(GFNP(task_b)) == b2 && fn_80014934((void*)0x12345) == NULL);

    int used = fn_80012FCC((MHeap*)lbl_80222BA8);
    TskFree(a1);
    CHECK(fn_80012FCC((MHeap*)lbl_80222BA8) == used - 1 && fn_80014904(lbl_80222FC8) == 4);
    log_[0] = 0;
    TsksExec(5, 6);
    CHECK(!strcmp(log_, "B3:0 A2:0 "));

    /* pool de nodos: 2 huecos; al liberar, el nodo vuelve al pool */
    MNodePool* pool = (MNodePool*)fn_80014FE0(2, 4);
    u8* p1 = fn_80014F24(3, GFNP(task_a), pool);
    u8* p2 = fn_80014F24(3, GFNP(task_a), pool);
    CHECK(p1 && p2 && fn_80014F24(3, GFNP(task_a), pool) == NULL); /* lleno */
    *p1 = 6, *p2 = 7;
    log_[0] = 0;
    TsksExec(3, 4);
    CHECK(!strcmp(log_, "A6:0 A7:0 "));
    TskFree(p1);
    u8* p3 = fn_80014F24(3, GFNP(task_a), pool);
    CHECK(p3 == p1); /* reutiliza el hueco */

    printf("test_tsk: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
