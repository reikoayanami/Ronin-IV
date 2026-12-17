/* RKO (27/09/26 15:20) — T5.37: fundidos de pantalla en el port (game/fade2.c: fade_background_task) con las constantes del DOL
 * (arranque desde la ISO) y el dibujo 2D como stubs tolerantes:
 *   - bit 1 (cortinilla): en la fase 0 cuenta 0x20 hasta 0x24 y al llegar se apaga; en la fase 1 solo dibuja;
 *   - bits 2, 3 y 4: se apagan en el primer frame; 0 y 5 se quedan;
 *   - bit 6 (zoom): fase 0 cuenta 0x18 hasta 0x1C, intercambia la ventana 0x10/0x14 y pasa a la fase 2, que cuenta 0x20
 *     hasta 0x24 y apaga el bit;
 *   - con la pausa del juego los contadores no avanzan; con msg ≠ 0 la tarea no hace nada.
 * RKO (27/09/26 15:29) — T5.38: con las primitivas 2D (game/tex2d.c) portadas, cada dibujo deja un objeto de 0x34 B en su capa:
 *   - la cortinilla: textura 0 centrada en (320, 240), 640×480, blanca con el alfa del fundido, mezcla 0x20;
 *   - el zoom: dos objetos (giro z distinto, misma escala) y fn_80084FD4 vacía las capas;
 *   - init_hsd_texture_obj no crea nada mientras hay frames de mando pendientes. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/fade.h"
#include "game/game.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

int fade_background_task(void* data, unsigned int msg);
void fn_80084FD4(void);
extern u8 lbl_8022B140[], lbl_8022B168[];
extern GameState lbl_8022342C;
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define LAYER_HEAD(l) U32(lbl_8022B168, 0xC + (l) * 4)

static void arena_reset(void) {
    U32(lbl_8022B140, 0) = 0x80A00000u;
    U32(lbl_8022B140, 4) = 0x80A00000u;
    U32(lbl_8022B140, 8) = 0;
    U32(lbl_8022B140, 0xC) = 0;
    fn_80084FD4();
}
extern gu32 lbl_802771B0;
extern gs16 lbl_80222FB0;

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    void* fv = gmem_host(0x80900000u);
    Fade* f = (Fade*)fv;
    memset(f, 0, sizeof(*f));
    lbl_802771B0.v = 0x80900000u;
    lbl_80222FB0.v = 0;
    arena_reset();

    /* msg ≠ 0: nada */
    f->flags = 0x02;
    f->unk24 = 2;
    CHECK(fade_background_task(fv, 1) == 0 && f->unk20 == 0 && f->flags == 0x02);

    /* bit 1, fase 1: dibuja sin contar */
    f->unkC = 1;
    fade_background_task(fv, 0);
    CHECK(f->unk20 == 0 && f->flags == 0x02);

    /* bit 1, fase 0: 0 → 1 → 2 y al tercer frame se apaga; con pausa no cuenta */
    f->unkC = 0;
    fade_background_task(fv, 0);
    CHECK(f->unk20 == 1);
    lbl_80222FB0.v = 1;
    fade_background_task(fv, 0);
    CHECK(f->unk20 == 1 && f->flags == 0x02);
    lbl_80222FB0.v = 0;
    fade_background_task(fv, 0);
    CHECK(f->unk20 == 2 && f->flags == 0x02);
    fade_background_task(fv, 0);
    CHECK(f->unk20 == 2 && f->flags == 0);

    /* el último frame dibujado (unk20 = 2 de 2) dejó la cortinilla en la capa 0 (unk30) */
    {
        u32 o = LAYER_HEAD(0);
        u8* q = (u8*)gmem_host(o);

        CHECK(o != 0 && U32(q, 0) != 0);   /* un objeto por frame dibujado, encadenados */
        while (U32(q, 0) != 0) q = (u8*)gmem_host(U32(q, 0));
        CHECK(U32(q, 4) == 0x100 && q[9] == 0x20 && S16(q, 0x10) == 0);
        CHECK(S16(q, 0xA) == 0x140 && S16(q, 0xC) == 0xF0 && S16(q, 0x12) == 0x280 && S16(q, 0x14) == 0x1E0);
        CHECK((U32(q, 0x18) & 0xFFFFFF00) == 0xFFFFFF00 && F32(q, 0x24) == 1.0f);
        CHECK(U32(lbl_8022B140, 0xC) == 4);   /* 4 frames dibujados (1 en la fase 1, 3 en la fase 0) */
    }
    arena_reset();
    CHECK(LAYER_HEAD(0) == 0);

    /* bits 2-4 se apagan; 0 y 5 no tienen efecto y se quedan */
    f->flags = 0x3D;
    fade_background_task(fv, 0);
    CHECK(f->flags == 0x21);

    /* bit 6: zoom (fase 0) y después fundido (fase 2) */
    memset(f, 0, sizeof(*f));
    f->flags = 0x40;
    f->unk1C = 2;
    f->unk24 = 3;
    f->unk10 = 10;
    f->unk14 = 200;
    f->unk30 = 5;
    fade_background_task(fv, 0);
    CHECK(f->unk18 == 1 && f->unk4 == 0);
    {
        u8* a = (u8*)gmem_host(LAYER_HEAD(5));
        u8* b = (u8*)gmem_host(U32(a, 0));

        CHECK(S16(a, 0x10) == 0xC8 && U32(a, 4) == (0x100 | 0x26 | 0x800) && U32(b, 0) == 0);
        CHECK(F32(a, 0x24) == F32(b, 0x24) && F32(a, 0x30) != F32(b, 0x30));
    }
    arena_reset();
    fade_background_task(fv, 0);
    CHECK(f->unk18 == 2 && f->unk4 == 2 && f->unk10 == 200 && f->unk14 == 10);
    for (int k = 0; k < 2; k++) fade_background_task(fv, 0);
    CHECK(f->unk20 == 2 && f->flags == 0x40);
    fade_background_task(fv, 0);
    CHECK(f->unk20 == 3 && f->flags == 0);

    /* frames de mando pendientes: no se crean objetos */
    arena_reset();
    lbl_8022342C.padQueue = 1;
    f->flags = 0x02;
    f->unkC = 1;
    fade_background_task(fv, 0);
    CHECK(LAYER_HEAD(5) == 0 && U32(lbl_8022B140, 0xC) == 0);
    lbl_8022342C.padQueue = 0;

    /* bit 6, fase 1: parado */
    f->flags = 0x40;
    f->unk4 = 1;
    f->unk18 = 0;
    fade_background_task(fv, 0);
    CHECK(f->unk18 == 0 && f->flags == 0x40);

    printf("test_fade: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
