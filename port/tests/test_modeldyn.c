/* RKO (27/09/26 12:48) — T5.27: animación procedural de articulaciones en el port (game/modeldyn.c, vec4.c) con las tablas del DOL
 * (arranque desde la ISO; la tabla de senos la rellena el juego al arrancar, aquí se construye una de prueba):
 *   - fn_80072388 reserva e inicia el estado de 0xA4 B por hueco (cuaternión identidad, índices a -1) y fn_800722F0
 *     lo libera (el heap vuelve a su estado);
 *   - fn_80076B90 marca el hueco (flags 9 + opciones) y el hueco del modelo (bit 1);
 *   - fn_800766F4 tipo 1 copia los parámetros y tipo 2 gira la matriz de reposo del hueco: con a = 90° el eje es
 *     (0, 1, 0) y la identidad pasa a un giro de 90° alrededor de Z. */
#include <math.h>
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
#define NEAR(a, b) (fabsf((a) - (b)) < 1e-3f)

void fn_80072388(GameModel* m);
void fn_800722F0(GameModel* m);
void fn_80076B90(GameModel* m, int idx, u32 addr, u32 flags);
void fn_800766F4(GameModel* m, u8* desc, int idx, int flag);
void PSMTXIdentity(f32* m);
extern GPTR(f32) lbl_8027703C;
#define E(i) (DP(u8, m->unk104) + (i) * 0xA4)
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(0x80A00000u), 0x100000);
    int free0 = fn_80012FCC((MHeap*)lbl_80222BA8);

    /* tabla de senos de 0x4000 entradas (la del juego se genera al arrancar) */
    gf32* tab = (gf32*)gmem_host(0x80980000u);
    for (int i = 0; i < 0x4000; i++) tab[i].v = (f32)sin(i * 2.0 * M_PI / 0x4000);
    DP_SET(GV(lbl_8027703C), (f32*)tab);

    GameModel* m = (GameModel*)gmem_host(0x80910000u);
    memset(m, 0, sizeof(GameModel) + 3 * sizeof(ModelSlot));
    m->nslots = 3;
    DP_SET(m->slots, (ModelSlot*)((u8*)m + sizeof(GameModel)));
    for (int i = 0; i < 3; i++) PSMTXIdentity((f32*)((u8*)&DP(ModelSlot, m->slots)[i] + 0x74));

    fn_80072388(m);
    CHECK(m->unk104 != 0 && m->unk108 == 0 && m->unk10C == 0);
    CHECK(F32(E(2), 0x14) == 1.0f && F32(E(2), 0x18) == 0.0f && F32(E(2), 0x20) == 0.0f);   /* cuaternión identidad */
    CHECK(S16(E(1), 0x62) == -1 && S16(E(1), 0x6A) == -1 && S16(E(1), 0x5A) == 0);
    int free1 = fn_80012FCC((MHeap*)lbl_80222BA8);
    fn_80072388(m);                                  /* ya reservado: no reserva otra vez */
    CHECK(fn_80012FCC((MHeap*)lbl_80222BA8) == free1);

    fn_80076B90(m, 1, 0x80901234u, 1 | 4);
    CHECK(U32(E(1), 0x4) == (9 | 0x4000) && U32(E(1), 0x8) == 0x80901234u);
    CHECK((DP(ModelSlot, m->slots)[1].flags & 1) && !(DP(ModelSlot, m->slots)[0].flags & 1));

    /* tipo 1: parámetros; tipo 2 con (a = 0°, b = 0) → eje (1,0,0), giro w = 90° → giro de 90° alrededor de X */
    u8* d = (u8*)gmem_host(0x80908000u);
    memset(d, 0, 0x40);
    U32(d, 0x0) = 1;
    F32(d, 0x24) = 2.5f;
    F32(d, 0x28) = -3.0f;
    fn_800766F4(m, d, 0, 0);
    CHECK(U32(E(0), 0xC) == GADDR(d) && F32(E(0), 0x3C) == 2.5f && F32(E(0), 0x40) == -3.0f);
    CHECK(!(U32(E(0), 0x0) & 1) && (U32(E(0), 0x4) & 0x17) == 0x17);
    U32(d, 0x0) = 2;
    F32(d, 0x24) = 90.0f;
    F32(d, 0x28) = 0.0f;
    fn_800766F4(m, d, 2, 1);
    gf32* rest = (gf32*)((u8*)&DP(ModelSlot, m->slots)[2] + 0x74);
    /* a = 90° → eje (0, 1, 0): la base que lleva X al eje es un giro de 90° alrededor de Z */
    CHECK(NEAR(rest[0].v, 0.0f) && NEAR(rest[1].v, -1.0f) && NEAR(rest[4].v, 1.0f) && NEAR(rest[5].v, 0.0f));
    CHECK(NEAR(rest[10].v, 1.0f) && NEAR(rest[3].v, 0.0f));
    CHECK(DP(ModelSlot, m->slots)[2].flags & 1);

    fn_800722F0(m);
    CHECK(m->unk104 == 0 && fn_80012FCC((MHeap*)lbl_80222BA8) == free0);

    printf("test_modeldyn: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
