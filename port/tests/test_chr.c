/* RKO (27/09/26 12:05) — T5.22: personajes en el port (game/chr_obj.c, chr_obj2.c, chr_file.c) con los datos del DOL
 * (arranque desde la ISO: tabla de nombres y cadenas de formato):
 *   - rutas: fpk_sprintf_concat/file_sprintf_concat («fpack/chr/sas0102.fpk», «chr/sas/0102», «fpack/cmn0304.fpk»);
 *   - listas de equipo: crear las 4 (fn_8002B948), añadir nodos al final (fn_8002B84C), contar vivos (fn_8002B498,
 *     fn_8002B664), quitar un nodo (fn_8002B7F8) y liberar todo (fn_8002B8BC) → el heap vuelve a su estado;
 *   - huecos: fn_8002E614 / fn_8002E638 (el primero ocupado desde i y luego desde 0). */
#include <stdio.h>
#include <string.h>

#include "boot.h"
#include "game/chr.h"
#include "game/slib.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

void fpk_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext);
void file_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext);
void fn_8002B948(void);
void fn_8002B8BC(void);
ChrNode* fn_8002B84C(s32 team);
ChrNode* fn_8002B7F8(ChrNode* n);
int fn_8002B498(ChrNode* head);
int fn_8002B664(ChrNode* head);
ChrP* fn_8002E614(int i);
ChrP* fn_8002E638(int i);
extern gu32 lbl_802261C8[4];

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(0x80A00000u), 0x100000);
    int free0 = fn_80012FCC((MHeap*)lbl_80222BA8);

    /* rutas (el búfer en RAM de consola, como en el juego) */
    char* buf = (char*)gmem_host(0x80900000u);
    fpk_sprintf_concat(buf, 1, 1, 1, 2, NULL);
    CHECK(!strcmp(buf, "fpack/chr/sas0102.fpk"));
    fpk_sprintf_concat(buf, 0, 0, 3, 4, NULL);
    CHECK(!strcmp(buf, "fpack/cmn0304.fpk"));
    fpk_sprintf_concat(buf, 2, 0, 0, 0, (char*)".x");
    CHECK(!strcmp(buf, "fpack/stg/cmn0000.x"));   /* el sufijo %02d%02d va en todos menos 0, 4 y 12 */
    file_sprintf_concat(buf, 1, 14, 0, 102, (char*)"");
    CHECK(!strcmp(buf, "chr/kan/0102"));
    file_sprintf_concat(buf, 7, 0, 0, 5, (char*)".seq");
    CHECK(!strcmp(buf, "title/0005.seq"));

    /* listas de equipo */
    fn_8002B948();
    ChrNode* head = DP(ChrNode, lbl_802261C8[0].v);
    CHECK(head != NULL && head->next == 0 && lbl_802261C8[3].v != 0);
    ChrP* c[3];
    ChrNode* n[3];
    for (int i = 0; i < 3; i++) {
        c[i] = (ChrP*)F_LoadMalloc(lbl_80222BA8, sizeof(ChrP));
        memset(c[i], 0, sizeof(ChrP));
        n[i] = fn_8002B84C(0);
        DP_SET(n[i]->chr, c[i]);
    }
    c[0]->flags = 1;
    c[1]->flags = 1 | 0x01000000;   /* acompañante: no cuenta en fn_8002B664 */
    c[2]->flags = 0;                /* muerto */
    CHECK(DP(ChrNode, head->next) == n[0] && DP(ChrNode, n[0]->next) == n[1] && DP(ChrNode, n[2]->prev) == n[1]);
    CHECK(fn_8002B498(head) == 2 && fn_8002B664(head) == 1);
    CHECK(fn_8002B7F8(n[1]) == n[2] && DP(ChrNode, n[0]->next) == n[2] && DP(ChrNode, n[2]->prev) == n[0]);
    CHECK(fn_8002B498(head) == 1);
    fn_8002B8BC();
    CHECK(lbl_802261C8[0].v == 0 && lbl_802261C8[3].v == 0);
    for (int i = 0; i < 3; i++) SLIB_M_Free(GADDR(lbl_80222BA8), c[i]);
    CHECK(fn_80012FCC((MHeap*)lbl_80222BA8) == free0);

    /* huecos */
    for (int i = 0; i < 12; i++) lbl_802261D8.chr[i] = 0;
    DP_SET(lbl_802261D8.chr[5], (ChrP*)gmem_host(0x80901000u));
    DP_SET(lbl_802261D8.chr[2], (ChrP*)gmem_host(0x80902000u));
    CHECK(fn_8002E614(5) == (ChrP*)gmem_host(0x80901000u) && fn_8002E614(4) == NULL);
    CHECK(fn_8002E638(3) == (ChrP*)gmem_host(0x80901000u));   /* desde 3 el primero es el 5 */
    CHECK(fn_8002E638(7) == (ChrP*)gmem_host(0x80902000u));   /* desde 7 no hay; desde 0 el primero es el 2 */

    printf("test_chr: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
