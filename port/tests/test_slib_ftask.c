/* RKO (27/09/26 05:00) — T5.3: game/slib_ftask.c (FTSK) compilada en el port (C).
 * Sustituto de otra TU: fn_800115DC (T5.7: el pool de nodos fn_80012D60 ya es el real). FTSK_Set y fn_80010C04 son las reales (T5.4). */
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "boot.h"
#include "game/slib.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

/* RKO (26/09/26 20:18) — T5.7: el pool lbl_80222BA8 es el heap real de game/slib_memory.c */
#define POOL_LO 0x80B00000u
#define POOL_SIZE 0x00200000u
static MHeap* pool_init(void) {
    MHeap* h = (MHeap*)lbl_80222BA8;
    M_Init(h, gmem_host(POOL_LO), POOL_SIZE);
    return h;
}
/* RKO (02/10/26 18:59) — T5.48: fn_800115DC ya es la real de m_frame.c (también devuelve 1): sin sustituto */

static void crash_on_bad_count(void) {
    lbl_80222A84.count = 5; /* no cuadra con la lista → el juego hace *(int*)1 = 0 */
    SLIB_FtskClear();
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    pool_init();
    FdbManager* fdb = &lbl_80222A50; /* FDB vacía */
    fdb->list.owner = FDB_END;
    DP_SET(fdb->list.prev, &fdb->list);
    DP_SET(fdb->list.next, &fdb->list);

    fn_80010E9C(0);
    CHECK(lbl_80222A84.free == 0 && lbl_80222A84.list.owner == FTSK_END);
    CHECK(DP(FtskLink, lbl_80222A84.list.next) == &lbl_80222A84.list && SLIB_FtskNum() == 0);

    fn_80010E9C(4);
    CHECK(lbl_80222A84.max == 4 && lbl_80222A84.count == 0 && lbl_80222A84.free >= POOL_LO + M_HDR && lbl_80222A84.free < POOL_LO + POOL_SIZE);
    CHECK(SLIB_FtskCacheFile("a.dat", 77, 0) == -1); /* se encola */
    FtskEntry* t = fn_80010C04("a.dat");
    CHECK(t && t->flags == 0x20 && t->state == 2 && t->param == 77 && SLIB_FtskNum() == 1);
    CHECK(SLIB_FtskCacheFile("a.dat", 77, 0) == -1); /* aún no terminada */
    t->flags |= FTSK_DONE;
    t->size = 128;
    CHECK(SLIB_FtskNum() == 0);                        /* las terminadas no cuentan */
    CHECK(SLIB_FtskCacheFile("a.dat", 77, 0) == 128);  /* se recoge y se libera */
    CHECK(lbl_80222A84.count == 0 && fn_80010C04("a.dat") == NULL);

    CHECK(fn_80010FF8("b.dat") == -1 && fn_80011090("c.dat") == -1 && fn_80011128("d.dat") == -1);
    CHECK(fn_80010C04("b.dat")->flags == 8 && fn_80010C04("c.dat")->flags == 4 && fn_80010C04("d.dat")->flags == 2);
    FtskEntry* c = fn_80010C04("c.dat");
    c->flags |= FTSK_DONE | FTSK_ERROR;
    CHECK(fn_80011090("c.dat") == -1); /* con error no se recoge */
    FtskEntry* b = fn_80010C04("b.dat");
    b->flags |= FTSK_DONE;
    b->result = 0x1234;
    CHECK(fn_80010FF8("b.dat") == 0x1234 && lbl_80222A84.count == 2);
    CHECK(SLIB_FtskNum() == 1); /* d pendiente; c terminada (con error) */

    SLIB_FtskClear();
    CHECK(lbl_80222A84.count == 0 && SLIB_FtskNum() == 0 && DP(FtskLink, lbl_80222A84.list.next) == &lbl_80222A84.list);
    CHECK(fn_80011128("e.dat") == -1 && lbl_80222A84.count == 1); /* los nodos volvieron al pool */

    pid_t pid = fork();
    if (pid == 0) {
        freopen("/dev/null", "w", stderr);
        crash_on_bad_count();
        _exit(0);
    }
    int st;
    waitpid(pid, &st, 0);
    CHECK(WIFSIGNALED(st) && WTERMSIG(st) == SIGABRT); /* GUEST_CRASH() */

    printf("test_slib_ftask: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
