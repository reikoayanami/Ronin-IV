/* RKO (27/09/26 03:40) — T5.2: game/slib_ram.c (FDB) y game/slib_pause.c compiladas en el port (C).
 * RKO (27/09/26 06:10) — T5.4: FDB real (fn_80010A1C + fn_80010BF8) sobre la ARAM emulada del port.
 * RKO (26/09/26 20:18) — T5.7: sin sustitutos: el pool de nodos y el heap lbl_80222BA8 son los de slib_memory. */
#include <stdio.h>
#include <string.h>

#include "boot.h"
#include "game/slib.h"
#include "guestmem.h"
#include "os/gos.h"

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

#define ARAM_BASE 0x00100000u /* zona de ARAM de la FDB */
#define ARAM_SIZE 0x1000u

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    MHeap* ph = pool_init();
    int used0 = fn_80012FCC(ph);
    fn_80010A1C(4);
    fn_80010BF8(ARAM_BASE, ARAM_SIZE);
    CHECK(lbl_80222A50.max == 4 && lbl_80222A50.list.owner == FDB_END);
    u8* data = gmem_host(0x80700000u); /* los búferes de DMA están en RAM de consola */
    u8* out = gmem_host(0x80700400u);
    for (int i = 0; i < 100; i++) data[i] = (u8)i;
    FdbEntry* e = SLIB_FdbSetFile("dir/sub/player_a.dat", data, 100, 7);
    CHECK(e && e->size == 128 && e->mode == 7 && e->unk18 == 0 && e->data == 0);
    CHECK(!memcmp(gos_aram_host(ARAM_BASE), data, 100)); /* copiado a la ARAM por ARQ */
    CHECK(!strcmp(e->name, "sub/player_a.dat" + 1));     /* últimos 15 caracteres */
    CHECK(lbl_80222A50.count == 1 && lbl_80222A50.cur == 128 && lbl_80277010.v == 128 && lbl_80277014.v == 0);
    CHECK(SLIB_FdbSearch("otro/sub/player_a.dat") == e);
    CHECK(SLIB_FdbSearch("dir/sub/player_b.dat") == NULL);
    CHECK(SLIB_FdbGetLength("dir/sub/player_a.dat") == 128 && SLIB_FdbGetLength("nada.dat") == 0);
    CHECK(SLIB_FdbIsFile("dir/sub/player_a.dat") == 0 && SLIB_FdbIsFile("nada.dat") == 1); /* sic: 0 = está */
    memset(out, 0, 128);
    CHECK(SLIB_FdbLoad("x/sub/player_a.dat", out) == 128 && !memcmp(out, data, 100)); /* vuelta de la ARAM */

    CHECK(SLIB_FdbAutoCache("a/b/sin_cache.dat", data, 10) == NULL);
    CHECK(SLIB_FdbSetAutoCache(3) == 0);
    FdbEntry* f = SLIB_FdbAutoCache("a/b/con_cache.dat", data, 10);
    CHECK(f && f->mode == 3 && f->size == 32 && f->data == 128 && SLIB_FdbSearch("a/b/con_cache.dat") == f);
    CHECK(SLIB_FdbSetFile("a/b/enorme.dat", data, 4000, 1) == NULL); /* no cabe en la zona de ARAM */

    CHECK(fn_8001090C(f) == (s32)FDB_END && lbl_80222A50.count == 1); /* era la última: devuelve el fin */
    CHECK(SLIB_FdbSearch("a/b/con_cache.dat") == NULL && SLIB_FdbSearch("dir/sub/player_a.dat") == e);
    SLIB_FdbSetFile("m1.dat", data, 4, 1);
    SLIB_FdbSetFile("m3.dat", data, 4, 3);
    CHECK(lbl_80222A50.count == 3);
    CHECK(fn_80010970(1, 2) == 1); /* modo & 1 y sin el 2: solo m1 */
    CHECK(SLIB_FdbSearch("m1.dat") == NULL && SLIB_FdbSearch("m3.dat") != NULL);
    CHECK(fn_80010970(0, 0) == 2 && lbl_80222A50.count == 0); /* máscara 0 = todas */
    CHECK(SLIB_FdbSetFile("otra.dat", data, 4, 1) != NULL);   /* los nodos volvieron al pool */

    /* T5.6: lectura parcial (fn_80010470, la que usa F_LoadSize) y compactación de la ARAM (fn_80010338) */
    fn_80010A1C(4);
    fn_80010BF8(ARAM_BASE, ARAM_SIZE);
    for (int i = 0; i < 96; i++) data[i] = (u8)(0x40 + i);
    FdbEntry* ea = SLIB_FdbSetFile("ca.dat", data, 32, 1);
    FdbEntry* eb = SLIB_FdbSetFile("cb.dat", data + 32, 32, 1);
    FdbEntry* ec = SLIB_FdbSetFile("cc.dat", data + 64, 32, 1);
    CHECK(ea && eb && ec && ea->data == 0 && eb->data == 32 && ec->data == 64);
    memset(out, 0, 16);
    CHECK(fn_80010470("cc.dat", out, 5, 10) == 10 && !memcmp(out, data + 69, 10));
    CHECK(fn_80010470("nada.dat", out, 0, 4) == 0);
    fn_8001090C(eb); /* hueco en [32, 64) */
    int used1 = fn_80012FCC(ph);
    fn_80010338();
    CHECK(fn_80012FCC(ph) == used1 && used1 > used0); /* el temporal de la copia se libera */
    CHECK(ea->data == 0 && ec->data == 32 && lbl_80222A50.cur == 64);
    CHECK(ea->mode == 1 && ec->mode == 1); /* marcas de la compactación quitadas */
    CHECK(!memcmp(gos_aram_host(ARAM_BASE + 32), data + 64, 32) && SLIB_FdbLoad("cc.dat", out) == 32 &&
          !memcmp(out, data + 64, 32));
    DoNothing_IterLoadedFPK(1);

    fn_80010A1C(1);
    CHECK(SLIB_FdbSetFile("a.dat", data, 4, 1) == NULL); /* se acepta si count + 1 < max */
    fn_80010A1C(0);
    CHECK(lbl_80222A50.free == 0 && fn_80010970(0, 0) == 0);

    /* slib_pause: SCON4() quita el `sth` de la rama "con pausa" (parche sth → nop del mod en +0x40).
     * RKO (29/10/26 14:01) — T5.77: hasta T5.2-T5.76 el C lo quitaba de la rama "sin pausa"; la prueba comprobaba ese error. */
    lbl_80222FB0.lock = 0;
    lbl_80222FB0.count = 0;
    gmem_scon4 = 0;
    CHECK(SLIB_MainPause(5) == 5);
    gmem_scon4 = 1;
    lbl_80222FB0.value = 9;
    CHECK(SLIB_MainPause(5) == 5); /* sin pausa, SCON4 también guarda la entrada */
    SLIB_SetPause(2, 0);
    CHECK(SLIB_MainPause(1) == 5 && SLIB_MainPause(1) == 0 && lbl_80222FB0.step == 0); /* con pausa no guarda step */
    gmem_scon4 = 0;
    SLIB_SetPause(2, 0);
    CHECK(SLIB_MainPause(1) == 8 && SLIB_MainPause(1) == 0 && lbl_80222FB0.step == 0);

    printf("test_slib_ram: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
