/* RKO (27/09/26 15:09) — T5.36: mandos en el port (HSD controller3.c y pad0.c) con una cola de lecturas sintética:
 *   - HSD_PadRenewMasterStatus: saca la lectura de la cola, recorta (stick fuerte → máximo; gatillo bajo → 0),
 *     convierte el stick en dirección (derecha = 0x80000), normaliza, pulsados/soltados y repetición;
 *   - HSD_PadRenewCopyStatus copia el maestro; handle_controller_inputs lo pasa al mando del juego (0x40 B) con
 *     su dirección del stick (0x80000) y la unión de los mandos 0 y 1;
 *   - mando desconectado (error ≠ 0): todo a cero. */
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

void HSD_PadRenewMasterStatus(void);
void HSD_PadRenewCopyStatus(void);
void handle_controller_inputs(void);
extern u8 lbl_8024C7C0[], lbl_8024C7F4[], lbl_8024C904[], lbl_80222EB0[], lbl_80222E70[];
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    /* parámetros: cola de 2, sticks [15, 80] sin shift, gatillos [30, 140], ADC umbral 60 y sector de 0,5 rad (con 90° los sectores se solapan en los ejes) */
    const u32 Q = 0x80900000u;
    u8* p = lbl_8024C7C0;
    memset(gmem_host(Q), 0, 0x100);
    p[0x0] = 2; p[0x1] = 0; p[0x3] = 1;
    U32(p, 0x8) = Q;
    U32(p, 0xC) = 20; U32(p, 0x10) = 5;
    p[0x14] = 0; p[0x15] = 60; F32(p, 0x18) = 0.5f;
    p[0x1C] = 0; p[0x1D] = 0; p[0x1E] = 80; p[0x1F] = 15;
    p[0x20] = 0; p[0x21] = 140; p[0x22] = 30;
    p[0x23] = 0; p[0x24] = 140; p[0x25] = 30;
    p[0x26] = 80; p[0x27] = 140; p[0x28] = 140; p[0x29] = 0;
    /* lectura del mando 0: A (0x100), stick (100, 0) → recorta a 80, gatillo L 20 → 0, R 200 → 140 */
    u8* q = (u8*)gmem_host(Q);
    ((gu16*)q)->v = 0x100;
    q[2] = 100; q[3] = 0; q[6] = 20; q[7] = 200;
    for (int i = 1; i < 4; i++) q[i * 0xC + 0xA] = (u8)-1;   /* mandos 1-3 sin conectar */
    U32(q, 0x30) = 0x80000000;
    HSD_PadRenewMasterStatus();
    u8* m = lbl_8024C7F4;
    CHECK(p[0x3] == 0 && p[0x1] == 1);
    CHECK((s8)m[0x18] == 80 && m[0x1C] == 0 && m[0x1D] == 140 && m[0x41] == 1);
    CHECK(U32(m, 0) == (0x100 | 0x80000) && U32(m, 8) == (0x100 | 0x80000) && U32(m, 0x14) == 20);
    CHECK(F32(m, 0x20) == 1.0f && F32(m, 0x34) == 1.0f);
    CHECK(U32(lbl_8024C7F4 + 0x44, 0) == 0 && (s8)lbl_8024C7F4[0x44 + 0x42] == -1);
    HSD_PadRenewCopyStatus();
    CHECK(U32(lbl_8024C904, 0) == U32(m, 0) && F32(lbl_8024C904, 0x20) == 1.0f);
    handle_controller_inputs();
    u8* g = lbl_80222EB0;
    CHECK(U32(g, 0x24) & 0x100);
    CHECK(U32(g, 0x28) & 0x100);                       /* pulsado este frame */
    CHECK(U32(lbl_80222E70, 0x24) & 0x100);
    CHECK(U32(lbl_80222EB0 + 0x40, 0x24) == 0 && F32(lbl_80222EB0 + 0x40, 0x4) == 0.0f);

    printf("test_pad: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
