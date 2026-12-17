/* RKO (27/09/26 14:29) — T5.33: reproductor de movimiento del port (model2.c) con un .mot sintético en RAM de consola:
 *   - fn_8006DFE4 pone el movimiento 0 (fn_8006D568 + animation_parse enlazan la curva lineal con el canal de
 *     traslación de la articulación 0 y su hueco);
 *   - handle_mot_flags avanza el frame e interpola las claves (medios floats 1,2,3 → 3,4,5 entre los frames 0 y 10);
 *   - al final se queda en la última clave y marca el bit 2 (fin); fuera de rango, sin movimiento, devuelve 0;
 *   - read_coordinate: la clave es la mitad alta de un f32. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/model.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

s32 fn_8006DFE4(MotPlayer* p, u8* tbl, s32 n, f32 blend);
s32 handle_mot_flags(MotPlayer* p);
void read_coordinate(gf32* dst, gu16* src);

#define A(x) gmem_host(x)
#define W32(a, x) (((gu32*)A(a))->v = (x))
#define W16(a, x) (((gu16*)A(a))->v = (x))
#define WF(a, x) (((gf32*)A(a))->v = (x))
#define RF(a) (((gf32*)A(a))->v)

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    const u32 P = 0x80900000u, J = 0x80900100u, S = 0x80900200u, TBL = 0x80900300u, MOT = 0x80900320u;
    const u32 CRV = 0x80900340u, TIM = 0x80900380u, KEY = 0x809003A0u, MDL = 0x80901000u;
    memset(A(P), 0, 0x2000);
    gu16 h[4];
    gf32 f[4];
    h[0].v = 0x3F80; h[1].v = 0xC000; h[2].v = 0; h[3].v = 0x4049;
    read_coordinate(f, h);
    CHECK(f[0].v == 1.0f && f[1].v == -2.0f && f[2].v == 0.0f && f[3].v > 3.1f && f[3].v < 3.2f);

    /* .mot: tabla (primero 0, 1 movimiento) → movimiento (1 curva, mezcla 0, fin 10) → curva lineal de traslación */
    W16(TBL + 4, 0); W16(TBL + 6, 1); W32(TBL + 8, TBL + 0x10); W32(TBL + 0x10, MOT);
    W16(MOT + 2, 1); W32(MOT + 4, CRV); WF(MOT + 8, 0.0f); WF(MOT + 0xC, 10.0f);
    W32(CRV + 0, 0x02000001); W16(CRV + 4, 0); W16(CRV + 6, 2); W32(CRV + 0x10, TIM); W32(CRV + 0x14, KEY);
    WF(TIM, 0.0f); WF(TIM + 4, 10.0f);
    W16(KEY + 0, 0x3F80); W16(KEY + 2, 0x4000); W16(KEY + 4, 0x4040); W16(KEY + 6, 0);   /* 1, 2, 3 */
    W16(KEY + 8, 0x4040); W16(KEY + 10, 0x4080); W16(KEY + 12, 0x40A0); W16(KEY + 14, 0); /* 3, 4, 5 */
    W32(S + 0xA8, 0x80905000u);                    /* el hueco tiene JObj */

    MotPlayer* p = (MotPlayer*)A(P);
    p->flags = 2;
    p->joints = J;
    p->slots = S;
    p->speed = 1.0f;
    p->njoints = 1;
    p->mtx = MDL + 0xA0;
    p->model = MDL;
    CHECK(handle_mot_flags(p) == 0);               /* sin movimiento */
    CHECK(fn_8006DFE4(p, (u8*)A(TBL), 1, 0.0f) == 0 && p->unk1C == 0);   /* fuera de la tabla */
    CHECK(fn_8006DFE4(p, (u8*)A(TBL), 0, 0.0f) == 1);
    CHECK(p->unk1C == MOT && p->unk20 == 0 && ((gu32*)A(J + 0xC))->v == S);
    CHECK(((gu32*)A(J + 0x10 + 0xC))->v == CRV && ((gu32*)A(J + 0x10 + 0x28))->v == S + 4);
    p->frame = 4.0f;
    CHECK(handle_mot_flags(p) == 1 && p->frame == 5.0f);
    CHECK(RF(S + 4) == 2.0f && RF(S + 8) == 3.0f && RF(S + 0xC) == 4.0f);
    CHECK((((gu32*)A(S))->v & 0x1C0) == 0x1C0 && !(p->flags & 2));
    p->frame = 8.0f;
    handle_mot_flags(p);                           /* frame 9: 9 + 1 ≥ fin → bit 2 */
    CHECK(RF(S + 4) > 2.7f && RF(S + 4) < 2.9f && (p->flags & 2));
    p->frame = 11.0f;
    p->flags &= ~2;
    handle_mot_flags(p);                           /* pasado el final: última clave */
    CHECK(RF(S + 4) == 3.0f && RF(S + 8) == 4.0f && RF(S + 0xC) == 5.0f);

    printf("test_motplay: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
