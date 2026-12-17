/* RKO (26/09/26 21:37) — T5.13: la cola de ficheros FTSK de extremo a extremo en el port: SLIB_FtskCacheFile encola
 * (slib_ftask), fn_80011208 (game/m_frame.c, su C del port) la hace avanzar un paso por frame —abrir, reservar en el
 * pool, leer, esperar, cerrar, copiar a la FDB (ARAM) y liberar— y la siguiente llamada recoge el resultado.
 * Oráculo: los bytes que quedan en la FDB = los del fichero leído directamente del disco.
 * Sustituto: fn_8000EF78 (¿error de disco?, otra TU) → 0. RKO (27/09/26 15:31) — T5.38: ya no hace falta (fn_8000EF78 portada: modo de SLIB). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/game.h"
#include "game/sdk.h"
#include "game/slib.h"
#include "guestmem.h"
#include "os/gos.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

int fn_80011208(void* task, u32 msg);
int fn_800115DC(void);
extern u8 lbl_80222A70[0x14];

#define FILE_PATH "fpack/chr/obo1000.fpk" /* 73 680 B */

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0 || gos_dvd_mount(argv[1]) != 0) return 1;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(0x80A00000u), 0x200000);
    FdbManager* fdb = &lbl_80222A50;
    fdb->list.owner = FDB_END;
    DP_SET(fdb->list.prev, &fdb->list);
    DP_SET(fdb->list.next, &fdb->list);
    fn_80010A1C(8);
    fn_80010BF8(0x00100000u, 0x00100000u); /* 1 MiB de ARAM para la FDB */
    fn_80010E9C(4);
    CHECK(fn_800115DC() == 1);

    int free0 = fn_80012FCC((MHeap*)lbl_80222BA8);
    CHECK(SLIB_FtskCacheFile(FILE_PATH, 7, 0) == -1); /* encolada */
    CHECK(SLIB_FtskNum() == 1);
    int steps = 0;
    FtskEntry* t = fn_80010C04(FILE_PATH);
    while (t && !(t->flags & FTSK_DONE) && steps < 100) {
        fn_80011208(lbl_80222A70, 0);
        steps++;
    }
    CHECK(t && (t->flags & FTSK_DONE) && !(t->flags & FTSK_ERROR));
    CHECK(t && t->result == 0 && t->size == ((73680u + 0x1F) & ~0x1Fu)); /* el búfer temporal ya se liberó */
    CHECK(fn_80012FCC((MHeap*)lbl_80222BA8) == free0);
    printf("pasos: %d\n", steps);

    /* ya está en la FDB: comparar con el disco */
    u8* fromfdb = gmem_host(0x80800000u);
    u8* fromdvd = malloc(73680);
    CHECK(SLIB_FdbLoad(FILE_PATH, fromfdb) == ((73680u + 0x1F) & ~0x1Fu));
    DVDFileInfo fi;
    CHECK(DVDOpen(FILE_PATH, &fi) && fi.length == 73680);
    CHECK(DVDReadPrio(&fi, fromdvd, 73680, 0, 2) == 73680);
    CHECK(memcmp(fromfdb, fromdvd, 73680) == 0);
    CHECK(SLIB_FtskCacheFile(FILE_PATH, 7, 0) != -1); /* recogida: la tarea sale de la cola */
    CHECK(SLIB_FtskNum() == 0);

    /* sin tareas: el paso no hace nada */
    CHECK(fn_80011208(lbl_80222A70, 0) == 0 && fn_80011208(lbl_80222A70, 1) == 0);
    free(fromdvd);
    printf("test_m_frame: %s\n", fails ? "FALLO" : "OK");
    gos_dvd_unmount();
    gmem_shutdown();
    return fails != 0;
}
