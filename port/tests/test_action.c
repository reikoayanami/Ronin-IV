/* RKO (27/09/26 14:40) — T5.34: acciones del combate (chr_act.c) y utilidades de vectores (vecutil.c, casada) en el port:
 *   - fn_80017FCC deja +0x23C/+0x240 a -1 y la velocidad a 0x100; check_new_action: sin acción pedida o igual a la
 *     actual → 0; pedida ≠ actual → 1 y limpia temporizadores; el flag 0x800 pide la acción por defecto (+0x248);
 *     ≥ 0x2000 se resta 0x2000;
 *   - set_timer_decrement (normal, pedida, estado de golpe) y fn_80017088 (velocidad del reproductor = v/256/60);
 *   - suma, resta, escala, copia y trasposición de vectores/matrices. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "guest/gmem.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

void fn_80017FCC(u8* c, s32 x);
s32 check_new_action(u8* c, s32 x);
void set_timer_decrement(u8* c, s32 v);
void fn_80017088(u8* c, s32 x);
void fn_8007A81C(gf32* d, gf32* a, gf32* b);
void fn_8007A788(gf32* d, gf32* a, gf32* b);
void fn_8007A7F4(gf32* d, gf32* a, f32 k);
void fn_8007A6FC(f32* m, gf32* s);
f64 fn_8007A6F4(f64 x);

#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    const u32 CHR = 0x80900000u, TSK = 0x80901000u, SUB = 0x80901100u, MP = 0x80901200u;
    memset(gmem_host(CHR), 0, 0x2000);
    u8* c = (u8*)gmem_host(CHR);
    U32(c, 0x38) = TSK;
    U32(gmem_host(TSK), 0x1C) = SUB;
    U32(c, 0x114) = MP;
    /* RKO (02/10/26 18:59) — T5.48: check_new_action llama ya al fn_8003D2D4 real (battle.c), que recorre las 20 entradas de
     * 0x40 B de c+0x16C → +0x3C: en el juego es el bloque de huecos del modelo; aquí, un bloque a cero */
    memset(gmem_host(0x80902000u), 0, 0x600);
    U32(c, 0x16C) = 0x80902000u;
    U32(gmem_host(0x80902000u), 0x3C) = 0x80902100u;
    /* RKO (03/10/26 17:25) — T5.51: check_new_action llama ya al fn_8003A1B4 real (code_800376b0.c), que pasa el nodo de huesos
     * dinámicos de c+0x168 a fn_80067C50 (reiniciar sus restricciones): un nodo a cero (+0x34 = 0 restricciones) */
    memset(gmem_host(0x80902800u), 0, 0x40);
    U32(c, 0x168) = 0x80902800u;
    fn_80017FCC(c, 0);
    CHECK(S32(c, 0x23C) == -1 && S32(c, 0x240) == -1 && S32(c, 0x238) == 0x100 && S32(c, 0x2EC) == 0x1E00);
    CHECK(check_new_action(c, 0) == 0);                  /* nada pedido */
    S32(c, 0x23C) = 8;
    S32(c, 0x2B0) = 5;
    CHECK(check_new_action(c, 0) == 1 && S32(c, 0x2B0) == 0 && S32(c, 0x2D4) == -1 && S32(c, 0x15C) == -1);
    S32(c, 0x240) = 8;
    CHECK(check_new_action(c, 0) == 0);                  /* ya es la actual */
    S32(c, 0x248) = 3;
    U32(c, 0x0) |= 0x800;
    CHECK(check_new_action(c, 0) == 1 && S32(c, 0x23C) == 3 && !(U32(c, 0x0) & 0x800));
    S32(c, 0x23C) = 0x2005;
    CHECK(check_new_action(c, 0) == 1 && S32(c, 0x23C) == 5);

    set_timer_decrement(c, 0);
    CHECK(S32(c, 0x238) == 0x100 && S32(gmem_host(SUB), 0x2C) == 0x100);
    set_timer_decrement(c, 0x80);
    CHECK(S32(c, 0x238) == 0x80);
    U32(c, 0x128) = 0x80000000;
    S32(c, 0x85C) = 0x40;
    set_timer_decrement(c, 0);
    CHECK(S32(c, 0x238) == 0x40);                        /* estado de golpe */
    U32(c, 0x128) = 0;
    set_timer_decrement(c, 0x200);
    fn_80017088(c, 0);
    CHECK(fabsf(F32(gmem_host(MP), 0x10) - 2.0f / 60.0f) < 1e-6f && S32(c, 0x258) == 0x200);

    gf32 a[4], b[4], d[4];
    for (int i = 0; i < 3; i++) { a[i].v = (f32)(i + 1); b[i].v = 10.0f; }
    fn_8007A81C(d, a, b);
    CHECK(d[0].v == 11.0f && d[2].v == 13.0f);
    fn_8007A788(d, a, b);
    CHECK(d[1].v == -8.0f);
    fn_8007A7F4(d, a, 2.0f);
    CHECK(d[2].v == 6.0f);
    CHECK(fn_8007A6F4(-2.5) == 2.5);
    gf32 m[12];
    for (int i = 0; i < 12; i++) m[i].v = (f32)i;
    f32* t = (f32*)gmem_host(0x80902000u);
    fn_8007A6FC(t, m);
    CHECK(((gf32*)t)[1].v == 4.0f && ((gf32*)t)[4].v == 1.0f && ((gf32*)t)[3].v == 3.0f);

    printf("test_action: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
