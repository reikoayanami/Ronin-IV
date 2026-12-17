/* RKO (23/10/26 21:05) — T7.8: sincronía (GXDrawDone), GXSetMisc y lectura del EFB (GXMisc.c del SDK,
 * libs/dolphin/src/gx/GXMisc.c). Partido de port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de gx.c
 * cuya homóloga está en GXMisc.c, en el orden de gx.c y con sus comentarios. Lo compartido (__GXData, ayudantes,
 * prototipos entre ficheros) está en gx_interno.h. */
/* RKO (23/10/26 21:28) — T7.8 (P1): FIFO como el SDK. GXMisc.c no casa en el configure (no está en SDK_MATCHING): la
 * referencia es el asm del DOL (build/G4NJDA/asm/dolphin/gx/GXMisc.s), que aquí coincide con el SDK. Nuevo GXFlush (era
 * UNIMPL); GXDrawDone escribe ya su BP 0x45 y llama a GXFlush, pero sigue terminando en el acto (imagen.md §3.6: el
 * callback, inmediato, y sin OSDisableInterrupts/OSSleepThread); GXPixModeSync escribe su BP. GXPeekARGB (GXPeekZ) no
 * cambia (modelo de T5.67). Validado con ppcdiff --fifo (docs/ppcdiff.md, «T7.8»). */
#include "gx_interno.h"

void PPCSync(void); /* gx_init.c (T7.8): en el port no hace nada */

/* RKO (26/09/26 21:49) — T5.14: lo mínimo de GX para el ritmo de frame de HSD (video.c): GXDrawDone termina en el acto
 * y llama al callback; las copias EFB → XFB no hacen nada hasta F7.
 * RKO (24/10/26 18:45) — T7.9 (R): ya en F7: las copias escriben su FIFO (gx_framebuf.c, T7.8); la imagen la sacará el backend (T7.10 en
 * adelante); GXDrawDone sigue terminando en el acto. */
static void (*drawdone_cb)(void);
void GXSetDrawDoneCallback(void (*cb)(void)) { drawdone_cb = cb; }

/* RKO (23/10/26 21:28) — T7.8: GXFlush (801828E0; era UNIMPL): si dirtyState != 0, __GXSetDirtyState (gx_geometry.c);
 * ocho u32 a 0 en la FIFO (el relleno de 32 B que vacía el write-gather) y PPCSync. */
void GXFlush(void) {
    if (gxd32(GXD_DIRTYSTATE)->v != 0) guest___GXSetDirtyState();
    gxfifo_u32(0);
    gxfifo_u32(0);
    gxfifo_u32(0);
    gxfifo_u32(0);
    gxfifo_u32(0);
    gxfifo_u32(0);
    gxfifo_u32(0);
    gxfifo_u32(0);
    PPCSync();
}

/* RKO (23/10/26 21:28) — T7.8: GXDrawDone (80182AF4) es GXSetDrawDone + GXWaitDrawDone en línea: BP 0x45000002 (fin de
 * dibujo), GXFlush y DrawDone (lbl_80277780, .sbss) = 0; la espera la corta la interrupción de fin
 * (GXFinishInterruptHandler: DrawDone = 1 y el callback). En el port la interrupción llega en el acto: DrawDone = 1 y el
 * callback, sin OSDisableInterrupts/OSRestoreInterrupts (que pueden dar un retrace del VI virtual) ni OSSleepThread. */
void GXDrawDone(void) {
    gxi_write_ras_reg(0x45000002u);
    GXFlush();
    *DP(u8, DV_ADDR_lbl_80277780) = 0;
    *DP(u8, DV_ADDR_lbl_80277780) = 1;
    if (drawdone_cb) drawdone_cb();
}
void GXWaitDrawDone(void) {}

/* RKO (23/10/26 21:28) — T7.8: GXPixModeSync (era shim nulo): BP peCtrl; bpSentNot = 0 */
void GXPixModeSync(void) {
    u32 g = gxd();

    gxi_write_ras_reg(DP(gu32, g + GXD_PECTRL)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* RKO (23/10/26 21:05) — T7.8: GXPeekARGB (en realidad GXPeekZ) va con las lecturas del EFB de GXMisc.c del SDK; la z
 * de borrado la guarda GXSetCopyClear (gx_framebuf.c) en gxi_copy_clear_z (gx_interno.h; antes, estático de gx.c). */
/* RKO (16/10/26 14:58) — T5.67: GXPeekARGB (0x80182CBC; 3042 llamadas como stub en la ejecución larga sin mando). Por su
 * asm es en realidad GXPeekZ del SDK (el nombre del mapa está corrido): lee la palabra de 0xC8000000 | (x & 0x3FF) << 2 |
 * (y & 0x3FF) << 12 | 1 << 22 (el campo de 2 bits en 22 vale 1 = búfer Z; 0 sería el de color) y la guarda en *z (stw,
 * big-endian). Su único usuario es la oclusión de los destellos (fn_800E494C, code_800d9434.c: tapado si la z leída es
 * menor que 0xFFFFFF·z del destello y a más de 1000). Sin imagen, el port modela un EFB recién borrado: devuelve la z de
 * borrado del último GXSetCopyClear (0xFFFFFF hasta el primero). Así nada tapa un destello y solo cuentan los puntos
 * fuera del viewport; con el stub (que no escribía) el llamador leía 0 y todo destello salía tapado. ppcdiff no sirve
 * (el asm lee la MMIO del EFB): se valida con la ejecución larga. */
void GXPeekARGB(u16 x, u16 y, u32* z) {
    (void)x, (void)y;
    ((gu32*)(void*)z)->v = gxi_copy_clear_z;
}

/* C real: token 1 = tamaño de la caché de vértices (+0x4, u16), con +0x0 = (n == 0), bpSentNot = 1 y, si n != 0,
 * dirtyState |= 8; token 2/3 = +0x5A9/+0x5AA = (val != 0). Otro token (0 incluido, con signo): nada. Sin FIFO (como el
 * SDK). */
void GXSetMisc(s32 token, u32 val) {
    u32 g = gxd();

    switch (token) {
    case 1:
        DP(gu16, g + GXD_VNUM)->v = (u16)val;
        DP(gu16, g + 0x0)->v = DP(gu16, g + GXD_VNUM)->v == 0;
        DP(gu16, g + GXD_BPSENTNOT)->v = 1;
        if (DP(gu16, g + GXD_VNUM)->v != 0) DP(gu32, g + GXD_DIRTYSTATE)->v |= 0x8;
        break;
    case 2:
        *DP(u8, g + 0x5A9) = val != 0;
        break;
    case 3:
        *DP(u8, g + 0x5AA) = val != 0;
        break;
    default:
        break;
    }
}

/* RKO (24/10/26 17:35) — T7.9 (P3): los registros de hardware del port (gx_interno.h, gxi_mmio_w16/w32): la copia en el host, solo para que
 * los GXPoke* relean lo escrito como en la consola, y el gancho de ppcdiff --mmio registrar (NULL en el juego). */
u8 gxi_mmio[0x10000];
void (*gxi_mmio_gancho)(u32 dir, u32 v, u32 n);

/* RKO (24/10/26 17:35) — T7.9 (P3): los GXPoke* (GXMisc.c del SDK; asm en build/G4NJDA/asm/dolphin/gx/GXMisc.s, que coincide con el SDK).
 * Configuran el acceso de la CPU al EFB (GXPokeARGB/GXPokeZ, que el juego no usa) en los registros del PE (__peReg,
 * 0xCC001000): 0 modo Z, 1 modo de color (cmode0), 2 alfa de destino, 3 comparación de alfa y 4 lectura de alfa, de 16 bits
 * (sth). Solo los llama __GXInitGX. En el port no hay PE: van por gxi_mmio_w16 (copia en el host; los que leen el registro
 * antes de escribirlo, GX_GET_PE_REG(1), releen esa copia). Cada campo como el rlwimi del asm. */
/* registro 3: comparación (bits 8-) y umbral (bits 0-7) */
void GXPokeAlphaMode(u32 func, u8 threshold) { gxi_mmio_w16(gxi_pe_reg() + 6, (u16)gx_field(threshold, 8, 24, func)); }
/* registro 4: modo de lectura (bits 0-1) y bit 2 = 1 */
void GXPokeAlphaRead(u32 mode) { gxi_mmio_w16(gxi_pe_reg() + 8, (u16)gx_field(gx_field(0, 0, 2, mode), 2, 1, 1)); }
/* registro 1, bit 4 (actualizar alfa) */
void GXPokeAlphaUpdate(u8 update_enable) {
    u32 pe = gxi_pe_reg();

    gxi_mmio_w16(pe + 2, (u16)gx_field(gxi_mmio_r16(pe + 2), 4, 1, update_enable));
}
/* registro 1: bit 0 = mezcla o resta (type 1 o 3), bit 11 = resta (3), bit 1 = lógica (2), bits 12-15 op, 8-10 factor de
 * origen, 5-7 de destino; el id 0x41 de los bits 24-31 no cabe en el sth */
void GXPokeBlendMode(u32 type, u32 src_factor, u32 dst_factor, u32 op) {
    u32 pe = gxi_pe_reg(), reg = gxi_mmio_r16(pe + 2);

    reg = gx_field(reg, 0, 1, (s32)type == 1 || (s32)type == 3);
    reg = gx_field(reg, 11, 1, type == 3);
    reg = gx_field(reg, 1, 1, type == 2);
    reg = gx_field(reg, 12, 4, op);
    reg = gx_field(reg, 8, 3, src_factor);
    reg = gx_field(reg, 5, 3, dst_factor);
    reg = gx_field(reg, 24, 8, 0x41);
    gxi_mmio_w16(gxi_pe_reg() + 2, (u16)reg);
}
/* registro 1, bit 3 (actualizar color) */
void GXPokeColorUpdate(u8 update_enable) {
    u32 pe = gxi_pe_reg();

    gxi_mmio_w16(pe + 2, (u16)gx_field(gxi_mmio_r16(pe + 2), 3, 1, update_enable));
}
/* registro 2: alfa (bits 0-7) y activado (bit 8) */
void GXPokeDstAlpha(u8 enable, u8 alpha) { gxi_mmio_w16(gxi_pe_reg() + 4, (u16)gx_field(alpha, 8, 1, enable)); }
/* registro 1, bit 2 (tramado) */
void GXPokeDither(u8 dither) {
    u32 pe = gxi_pe_reg();

    gxi_mmio_w16(pe + 2, (u16)gx_field(gxi_mmio_r16(pe + 2), 2, 1, dither));
}
/* registro 0: comparar (bit 0), función (bits 1-3) y actualizar (bit 4) */
void GXPokeZMode(u8 compare_enable, u32 func, u8 update_enable) {
    gxi_mmio_w16(gxi_pe_reg(), (u16)gx_field(gx_field(gx_field(0, 0, 1, compare_enable), 1, 3, func), 4, 1, update_enable));
}
