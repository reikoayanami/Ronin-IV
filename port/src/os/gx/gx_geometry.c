/* RKO (23/10/26 21:05) — T7.8: GXBegin, estado sucio, genMode, líneas y puntos (GXGeometry.c del SDK,
 * libs/dolphin/src/gx/GXGeometry.c). Partido de port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de
 * gx.c cuya homóloga está en GXGeometry.c, en el orden de gx.c y con sus comentarios. Lo compartido (__GXData,
 * ayudantes, prototipos entre ficheros) está en gx_interno.h. */
#include "gx_interno.h"

/* RKO (23/10/26 19:31) — T7.7: escriben en la FIFO del port (include/guest/gxfifo.h) como el inline del SDK en 0xCC008000:
 * x e y como dos f32 (stfs, stfs) y r, g, b, a como cuatro u8 (stb × 4). En el modo por defecto (descartar) solo se
 * cuentan. ppcdiff --fifo ya no las envuelve: ve lo que escriben por el gancho de gx_fifo (T7.7, docs/ppcdiff.md). El
 * resto de gx.c aún no escribe (T7.8-T7.9).
 * RKO (23/10/26 21:25) — T7.8 (P2): el resto de este fichero ya escribe (ver más abajo).
 * RKO (24/10/26 18:45) — T7.9 (R): y, desde T7.9, el resto de os/gx también. */

/* RKO (23/10/26 21:05) — T7.8: GXPosition2f32 y GXColor4u8 no son funciones del SDK (son los inline de GXVert.h que
 * escriben en GXWGFifo); van aquí, con GXBegin, porque son los vértices de los dibujos. */
void GXPosition2f32(f32 x, f32 y) {
    gxfifo_f32(x);
    gxfifo_f32(y);
}
void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    gxfifo_u8(r);
    gxfifo_u8(g);
    gxfifo_u8(b);
    gxfifo_u8(a);
}

/* RKO (23/10/26 21:25) — T7.8 (P2): las funciones de este fichero escriben su FIFO como el asm de GXGeometry.c del DOL
 * (libs/dolphin/src/gx/GXGeometry.c: mismas órdenes, orden, tamaños y valores) por include/guest/gxfifo.h y los gxi_write_*
 * de gx_interno.h, y dejan en __GXData lo mismo que el SDK. Validado con ppcdiff --fifo (docs/ppcdiff.md, «T7.8»). */

/* RKO (27/09/26 15:15) — T5.37: estado de GX que fija HSD cada frame (sin efecto hasta F7)
 * RKO (23/10/26 21:25) — T7.8 (P2): ya no es un shim nulo: lpSize (+0x7C) bits 8-15 = tamaño y 19-21 = desplazamiento de
 * coordenadas (cada campo se lee, se inserta y se escribe), BP con lpSize y bpSentNot = 0 */
void GXSetPointSize(u8 size, int fmt) {
    u32 g = gxd();

    gx_ins(g + GXD_LPSIZE, 8, 8, size);
    gx_ins(g + GXD_LPSIZE, 19, 3, (u32)fmt);
    gxi_write_ras_reg(DP(gu32, g + GXD_LPSIZE)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* __GXSetGenMode (fn_801831E0): BP con genMode y bpSentNot = 0 */
void guest___GXSetGenMode(void) {
    gxi_write_ras_reg(gxd32(GXD_GENMODE)->v);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* __GXSetDirtyState (fn_80182EE4): manda a la FIFO el estado sucio (con sus efectos en RAM) y dirtyState = 0 */
void guest___GXSetDirtyState(void) {
    u32 ds = gxd32(GXD_DIRTYSTATE)->v;

    if (ds & 0x1) guest___GXSetSUTexRegs();
    if (ds & 0x2) guest___GXUpdateBPMask();
    if (ds & 0x4) guest___GXSetGenMode();
    if (ds & 0x8) guest___GXSetVCD();
    if (ds & 0x10) guest___GXSetVAT();
    if (ds & 0x18) guest___GXCalculateVLim();
    gxd32(GXD_DIRTYSTATE)->v = 0;
}

/* __GXSendFlushPrim (fn_80183034): un primitivo vacío: 0x98 (puntos, VAT 0), u16 vNum y (vNum·vLim + 3) / 4 palabras a 0
 * (mullw de los dos u16; ninguna si el producto es 0); bpSentNot = 1 */
void guest___GXSendFlushPrim(void) {
    u32 g = gxd(), vnum = DP(gu16, g + GXD_VNUM)->v, n = vnum * DP(gu16, g + GXD_VLIM)->v, i;

    gxfifo_u8(0x98);
    gxfifo_u16((u16)vnum);
    for (i = 0; i < (n + 3) >> 2; i++) gxfifo_u32(0); /* n + 3 no da la vuelta: n <= 0xFFFF² */
    gxd16(GXD_BPSENTNOT)->v = 1;
}

/* C real: genMode bits 14-15 con FRONT/BACK cambiados (el registro del hardware los tiene al revés) y dirtyState |= 4 */
void GXSetCullMode(s32 mode) {
    u32 m = (u32)mode, hw = ((m >> 1) & 1) | ((m & 1) << 1);

    gx_ins(gxd() + GXD_GENMODE, 14, 2, hw);
    gx_dirty(0x4);
}

/* C real: como GXCallDisplayList. Con estado sucio, lo que haría __GXSetDirtyState (el asm lo lleva en línea, con las
 * mismas llamadas y dirtyState = 0); con vNum y bpSentNot a 0, __GXSendFlushPrim. El comando (tipo | formato) y el número
 * de vértices solo van a la FIFO.
 * RKO (23/10/26 21:25) — T7.8 (P2): y ya van: u8 (vtxfmt | type) y u16 nverts, después del estado sucio y del flush. */
void GXBegin(int type, int vtxfmt, u16 nverts) {
    if (gxd32(GXD_DIRTYSTATE)->v != 0) guest___GXSetDirtyState();
    if (gxd32(GXD_VNUM_BP)->v == 0) guest___GXSendFlushPrim();
    gxfifo_u8((u8)((u32)vtxfmt | (u32)type));
    gxfifo_u16(nverts);
}

/* RKO (04/10/26 09:42) — T5.53: tres funciones de estado de GX que el juego llama mucho (25, 17 y 15 sitios del DOL) y
 * que también usa __GXInitGX. Mismo criterio que T5.48; validadas con ppcdiff (--tu port/src/os/gx.c). */
/* C real: lpSize (+0x7C) bits 0-7 = ancho de línea y 16-18 = desplazamiento de coordenadas; a la FIFO y bpSentNot = 0 */
void GXSetLineWidth(u8 width, u32 tex_offsets) {
    u32 g = gxd();

    gx_ins(g + GXD_LPSIZE, 0, 8, width);
    gx_ins(g + GXD_LPSIZE, 16, 3, tex_offsets);
    gxi_write_ras_reg(DP(gu32, g + GXD_LPSIZE)->v); /* RKO (23/10/26 21:25) — T7.8 (P2) */
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* RKO (09/10/26 20:16) — T5.57: GXEnableTexOffsets (GXGeometry.c del SDK), desde el asm. Mismo criterio que T5.48: deja
 * estado en __GXData, así que es C real. suTs0[coord] (+0xB8 + 4·coord) bit 18 = line_enable (bit 0 de r4, que el asm
 * no recorta) y bit 19 = point_enable (u8, clrlwi); cada campo se lee, se inserta y se escribe por separado, como el
 * asm. Después el registro va a la FIFO (BP 0x61; sin efecto en el port hasta F7) y bpSentNot = 0.
 * RKO (23/10/26 21:25) — T7.8 (P2): el BP ya se escribe (gxi_write_ras_reg). */
void GXEnableTexOffsets(u32 coord, u8 line_enable, u8 point_enable) {
    u32 g = gxd(), ts = g + (coord << 2);

    gx_ins(ts + GXD_SUTS0, 18, 1, line_enable);
    gx_ins(ts + GXD_SUTS0, 19, 1, point_enable);
    gxi_write_ras_reg(DP(gu32, ts + GXD_SUTS0)->v); /* RKO (23/10/26 21:25) — T7.8 (P2) */
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* RKO (23/10/26 21:25) — T7.8 (P2): GXSetCoPlanar (801831AC, era UNIMPL): genMode bit 19 = enable (bit 0 de r3, sin
 * recortar), BP 0xFE080000 (máscara: solo el bit 19 del registro siguiente) y BP con genMode. No toca bpSentNot. */
void GXSetCoPlanar(u8 enable) {
    u32 g = gxd();

    gx_ins(g + GXD_GENMODE, 19, 1, enable);
    gxi_write_ras_reg(0xFE080000u);
    gxi_write_ras_reg(DP(gu32, g + GXD_GENMODE)->v);
}
