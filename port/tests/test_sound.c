/* RKO (27/09/26 15:54) — T5.39: cola de sonido, vibración, aleatorio de HSD y tablas del modo demo en el port (sound_q.c,
 * sound_play.c, rumble.c, random.c, chr_tbl.c), con los datos del DOL (arranque desde la ISO):
 *   - sound_queue_add encola en el primer hueco, quita por (id, sonido) con 0x1000 y vacía con id 0; vol 0x7F00 de una
 *     voz depende del escenario; sound_queue_play descuenta retardos y, con la máscara de canales a 0, descarta;
 *   - vibración: una orden «motor 2 durante 3 frames, fin» enciende el motor, lo apaga al acabar y vuelve a la reserva;
 *     las órdenes se ordenan por prioridad;
 *   - HSD_Rand es el LCG semilla·0x343FD + 0x269EC3; HSD_Randi(n) < n;
 *   - escenarios y personajes elegibles del modo demo (0x12 no; los desbloqueos de SCON4 no afectan a G4NJDA). */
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
#define S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)

s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
void sound_queue_play(s32 r);
extern u8 lbl_80242298[], lbl_802261D8[], lbl_8024C7C0[], lbl_8024CA18[];
extern gs32 lbl_802772B0;
extern gu32 lbl_802772E8, lbl_80276F00;
void HSD_PadRumbleInit(u16 n, void* buf);
s32 HSD_PadRumbleAdd(u8 chan, s32 id, s32 duration, u8 prio, u32 script);
void HSD_PadRumbleInterpret(void);
u32 gos_pad_motor(int chan);
u32 HSD_Rand(void);
s32 HSD_Randi(s32 n);
s32 fn_8005D1D0(s32 stage);
s32 fn_8005D080(s32 a, s32 b);
s32 fn_8005D2F4(s32 c);

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    /* cola */
    sound_queue_add(0, 0, 0, 0, 0);
    CHECK(lbl_802772B0.v == 0);
    sound_queue_add(0x305, 0x0102, 0x40, 2, 7);
    sound_queue_add(0x205, 0x0003, 0x10, 0, 0);
    CHECK(lbl_802772B0.v == 2 && S16(lbl_80242298, 0) == 0x305 && S16(lbl_80242298, 2) == 0x102);
    CHECK(S16(lbl_80242298, 6) == 2 && S16(lbl_80242298, 8) == 0x40 && U32(lbl_80242298, 0x10) == 7);
    CHECK(S16(lbl_80242298, 0x14) == 0x205);
    ((gs32*)(lbl_802261D8 + 0x80))->v = 9;
    sound_queue_add(0x301, 0x300, 0x7F00, 0, 0);   /* voz con volumen por escenario: 9 → 0x50 */
    CHECK(S16(lbl_80242298, 0x28 + 8) == 0x50);
    sound_queue_add(0x1301, 0x300, 0, 0, 0);       /* quitar (0x301, 0x300) */
    CHECK(lbl_802772B0.v == 2 && S16(lbl_80242298, 0x28) == 0);
    CHECK(sound_queue_add(0x100, -1, 0, 0, 0) == 0);   /* id bajo 0 con sonido negativo: no */
    lbl_802772E8.v = 0;
    sound_queue_play(0);   /* el efecto (sin retardo) se lanza y se descarta; la voz solo descuenta */
    CHECK(S16(lbl_80242298, 0x14) == 0 && S16(lbl_80242298, 6) == 1 && lbl_802772B0.v == 1);
    sound_queue_play(0);
    sound_queue_play(0);
    CHECK(S16(lbl_80242298, 0) == 0 && lbl_802772B0.v == 0);

    /* vibración: guion en RAM de consola (u16 big-endian) */
    u8* pool = (u8*)gmem_host(0x80900000u);
    u8* scr = (u8*)gmem_host(0x80901000u);
    ((gu16*)scr)[0].v = (1 << 13) | 3;   /* motor 2 durante 3 frames */
    ((gu16*)scr)[1].v = 0;               /* fin (duración -2) */
    HSD_PadRumbleInit(4, pool);
    CHECK(U32(lbl_8024C7C0, 0x30) == 0x80900000u && U32(pool, 0) == 0x80900020u && U32(pool, 0x60) == 0);
    CHECK(HSD_PadRumbleAdd(0, 1, -2, 5, 0x80901000u) == 1);
    CHECK(HSD_PadRumbleAdd(0, 2, -2, 3, 0x80901000u) == 1);
    u8* first = (u8*)gmem_host(U32(lbl_8024CA18, 8));
    CHECK(first[9] == 3 && ((gu16*)(lbl_8024CA18 + 4))->v == 2);   /* prioridad menor primero */
    HSD_PadRumbleInterpret();
    CHECK(lbl_8024CA18[0] == 2 && gos_pad_motor(0) == 1);   /* motor 2 → PADControlMotor(1) */
    HSD_PadRumbleInterpret();
    HSD_PadRumbleInterpret();
    HSD_PadRumbleInterpret();   /* 4.º frame: fin de guion → las dos vuelven a la reserva y el motor se para */
    CHECK(U32(lbl_8024CA18, 8) == 0 && ((gu16*)(lbl_8024CA18 + 4))->v == 0);
    CHECK(lbl_8024CA18[0] == 0 && gos_pad_motor(0) == 2);

    /* aleatorio */
    gu32* seed = DP(gu32, lbl_80276F00.v);
    seed->v = 1;
    u32 r = HSD_Rand();
    CHECK(seed->v == 1u * 0x343FDu + 0x269EC3u && r == (seed->v >> 16));
    int ok = 1;
    for (int i = 0; i < 1000; i++) ok &= (u32)HSD_Randi(33) < 33;
    CHECK(ok);

    /* tablas del modo demo */
    CHECK(fn_8005D1D0(1) && fn_8005D1D0(0x20) && !fn_8005D1D0(0x12) && !fn_8005D1D0(0) && !fn_8005D1D0(0x21));
    CHECK(fn_8005D080(14, 15) == 0 && fn_8005D080(14, 1) == 1 && fn_8005D080(17, 0x2C) == 0);
    CHECK(fn_8005D2F4(8) == 0x800000 && fn_8005D2F4(9) == 0);

    printf("test_sound: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
