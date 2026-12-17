/* RKO (27/09/26 12:37) — T5.26: animaciones de modelos en el port (game/model2.c) con las tablas del DOL (arranque desde la ISO):
 *   - LoadObj_readMOTHeader reubica un .mot sintético (tabla de animaciones y punteros de las pistas) una sola vez;
 *   - fn_8006EBCC crea 2 reproductores para un modelo de 90 articulaciones (la 2.ª sin JObj): disposición del bloque,
 *     tabla de animaciones a cero, estado por articulación (hueco solo si tiene JObj, canales por defecto) y los flags
 *     del esqueleto de personaje con sus tablas de reasignación (fn_8006E154). */
#include <stdio.h>
#include <string.h>

#include "boot.h"
#include "game/model.h"
#include "game/slib.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

int LoadObj_readMOTHeader(void* h);
extern u8 lbl_8020A3C0[];

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(0x80A00000u), 0x100000);

    /* .mot: cabecera (0x0C) · tabla (2 entradas, la 2.ª nula) en 0x10 · animación en 0x20 · 2 pistas en 0x28 */
    u8* mot = (u8*)gmem_host(0x80900000u);
    memset(mot, 0, 0x100);
    ((gs16*)(mot + 6))->v = 2;
    ((gu32*)(mot + 8))->v = 0x10;
    ((gu32*)(mot + 0x10))->v = 0x20;
    ((gs16*)(mot + 0x22))->v = 2;
    ((gu32*)(mot + 0x24))->v = 0x08;                   /* pistas relativas a la animación */
    ((gu32*)(mot + 0x28 + 0x10))->v = 0x40;
    ((gu32*)(mot + 0x28 + 0x14))->v = 0x44;
    ((gu32*)(mot + 0x48 + 0x10))->v = 0x50;
    CHECK(LoadObj_readMOTHeader(mot) == 0);
    u32 base = GADDR(mot);
    CHECK(((gu32*)(mot + 8))->v == base + 0x10 && ((gu32*)(mot + 0x10))->v == base + 0x20);
    CHECK(((gu32*)(mot + 0x14))->v == 0);
    CHECK(((gu32*)(mot + 0x24))->v == base + 0x28);
    CHECK(((gu32*)(mot + 0x38))->v == base + 0x20 + 0x40 && ((gu32*)(mot + 0x3C))->v == base + 0x20 + 0x44);
    CHECK(((gu32*)(mot + 0x58))->v == base + 0x20 + 0x50);
    CHECK(LoadObj_readMOTHeader(mot) == 1);          /* ya reubicado */

    /* modelo de 90 articulaciones; la 1 sin JObj */
    GameModel* m = (GameModel*)gmem_host(0x80910000u);
    memset(m, 0, sizeof(GameModel) + 90 * sizeof(ModelSlot));
    gs16* animA = (gs16*)gmem_host(0x80908000u);
    animA[0].v = 90;
    DP_SET(m->animA, (s16*)animA);
    m->nslots = 90;
    DP_SET(m->slots, (ModelSlot*)((u8*)m + sizeof(GameModel)));
    for (int i = 0; i < 90; i++) {
        if (i != 1) DP(ModelSlot, m->slots)[i].jobj = 0x80001000u;
    }
    MotPlayer* p = fn_8006EBCC(m, 2, 3, 0);
    CHECK(p != NULL);
    if (p == NULL) return 1;
    MotPlayer* p1 = p + 1;
    CHECK(p->flags == 2 && p1->flags == 2 && p->nanims == 3 && p->njoints == 90);
    CHECK(DP(GameModel, p->model) == m && DP(ModelSlot, p->slots) == DP(ModelSlot, m->slots));
    CHECK(p->anims == GADDR((u8*)p + 2 * 0x40) && p->anims == p1->anims && p->joints == p1->joints);
    CHECK(p->joints == GADDR((u8*)p + ((2 * 0x40 + 3 * 4 + 0xF) & ~0xF)));
    CHECK(DP(gu32, p->anims)[0].v == 0 && DP(gu32, p->anims)[2].v == 0);
    CHECK(DP(f32, p->mtx) == (f32*)((u8*)m + 0xA0));
    MotJoint* j = DP(MotJoint, p->joints);
    CHECK(DP(ModelSlot, j[0].slot) == &DP(ModelSlot, m->slots)[0] && j[1].slot == 0);
    CHECK(j[2].ch[1].unk8 == 0.0f && j[2].ch[2].table != 0 && p->speed > 0.0166f && p->speed < 0.0167f);
    /* esqueleto de personaje (>= 90): flags por hueso y tablas de reasignación */
    CHECK(j[0].flags == 0x010044C1 && j[1].flags == 0x01002140 && j[20].flags == 0x010004C0);
    CHECK(j[21].flags == 0x01000000 && j[60].flags == 0x020004C0 && j[89].flags == 0x040004C0);
    CHECK(DP(u8, p->remapA) == lbl_8020A3C0 + 0x8C && DP(u8, p->remapB) == lbl_8020A3C0 + 0x144);

    printf("test_motion: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
