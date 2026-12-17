/* RKO (23/10/26 21:05) — T7.8: listas de dibujo (GXDisplayList.c del SDK, libs/dolphin/src/gx/GXDisplayList.c). Partido
 * de port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de gx.c cuya homóloga está en GXDisplayList.c,
 * en el orden de gx.c y con sus comentarios. Lo compartido (__GXData, ayudantes, prototipos entre ficheros) está en
 * gx_interno.h. */
#include "gx_interno.h"

/* C real: si hay estado sucio, __GXSetDirtyState; si vNum y bpSentNot son 0, __GXSendFlushPrim. La llamada a la lista
 * (GX_CMD_CALL_DL) solo va a la FIFO: la lista no se ejecuta hasta F7.
 * RKO (23/10/26 21:25) — T7.8 (P2): y ya va, como el asm: u8 0x40, la dirección de la lista tal como llega (u32 de consola,
 * sin quitarle los bits altos: el asm hace stw r3; gxdec la enmascara con 0x3FFFFFFF) y u32 nbytes. */
void GXCallDisplayList(void* list, u32 nbytes) {
    if (gxd32(GXD_DIRTYSTATE)->v != 0) guest___GXSetDirtyState();
    if (gxd32(GXD_VNUM_BP)->v == 0) guest___GXSendFlushPrim();
    gxfifo_u8(0x40);
    gxfifo_u32(GA_RAW(list));
    gxfifo_u32(nbytes);
}
