/* RKO (23/10/26 21:05) — T7.8: TEV indirecto y máscara BP de texturas (GXBump.c del SDK, libs/dolphin/src/gx/GXBump.c).
 * Partido de port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de gx.c cuya homóloga está en
 * GXBump.c, en el orden de gx.c y con sus comentarios. Lo compartido (__GXData, ayudantes, prototipos entre ficheros)
 * está en gx_interno.h. */
#include "gx_interno.h"

/* RKO (24/10/26 17:24) — T7.9 (P1): cada función escribe su FIFO como su homóloga de GXBump.c (GX_WRITE_SOME_REG5(
 * GX_LOAD_BP_REG, x) = 0x61 + la palabra, gxi_write_ras_reg) y su estado sombra en __GXData, con las órdenes, el orden,
 * los valores y las condiciones del asm (ppcdiff --fifo). Nuevas: GXSetIndTexCoordScale y GXSetNumIndStages (las llama
 * __GXInitGX). En G4NJDA y SG4JDA, GXBump.c solo trae GXSetTevIndirect, GXSetIndTexCoordScale, GXSetNumIndStages,
 * GXSetTevDirect, __GXUpdateBPMask, __GXSetIndirectMask y __GXFlushTextureState (0x8018513C-0x801853B0, igual en las
 * dos): GXSetIndTexMtx, GXSetIndTexOrder, GXSetTevIndWarp/IndTile/IndBumpST/IndBumpXYZ/IndRepeat no están en el DOL. */
enum {
    GXD_INDTEXSCALE0 = 0x128, /* BP 0x25: escala s/t de las etapas indirectas 0 (bits 0-7) y 1 (8-15) */
    GXD_INDTEXSCALE1 = 0x12C, /* BP 0x26: etapas 2 y 3 */
};

/* __GXUpdateBPMask (fn_80185358): vacía en este SDK (blr) */
/* RKO (24/10/26 17:24) — T7.9 (P1): comprobado en el asm de G4NJDA y SG4JDA: 0x80185358, 4 bytes, un blr (en el SDK
 * casado, «void __GXUpdateBPMask(void) {}»). No escribe nada. */
void guest___GXUpdateBPMask(void) {}

/* __GXFlushTextureState (8018538C): manda bpMask (+0x124) a la FIFO y bpSentNot = 0 */
/* RKO (23/10/26 22:11) — T7.8 (R): ya manda el BP (GX_WRITE_SOME_REG5(GX_LOAD_BP_REG, bpMask) = 0x61 + la palabra),
 * como el asm. Sin él, GXSetFieldMode y GXInit (P1) daban menos escrituras de FIFO que el asm: ppcdiff --fifo
 * GXSetFieldMode sin «--stub __GXFlushTextureState», caso 0, «FIFO distinta en la escritura n.º 3 (de 8/4)». */
void guest___GXFlushTextureState(void) {
    gxi_write_ras_reg(gxd32(GXD_BPMASK)->v);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* __GXSetIndirectMask (8018535C): byte bajo de bpMask (+0x124) = mask; a la FIFO y bpSentNot = 0 */
/* RKO (23/10/26 22:11) — T7.8 (R): con su BP, como __GXFlushTextureState (lo llama GXInit) */
void guest___GXSetIndirectMask(u32 mask) {
    u32 g = gxd();

    gx_ins(g + GXD_BPMASK, 0, 8, mask);
    gxi_write_ras_reg(DP(gu32, g + GXD_BPMASK)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* RKO (04/10/26 09:42) — T5.53: tres funciones de estado de GX que el juego llama mucho (25, 17 y 15 sitios del DOL) y
 * que también usa __GXInitGX. Mismo criterio que T5.48; validadas con ppcdiff (--tu port/src/os/gx.c). */
/* C real: el registro de la etapa indirecta (BP 0x10 + stage, con los 10 parámetros); en RAM, bpSentNot = 0. utc_lod y
 * alpha_sel (9.º y 10.º) van en la pila del llamador en el DOL. */
/* RKO (24/10/26 17:24) — T7.9 (P1): ya manda el BP a la FIFO, como el asm (8018513C): ind_stage bits 0-1, format 2-3,
 * bias_sel 4-6, alpha_sel 7-8, matrix_sel 9-12, wrap_s 13-15, wrap_t 16-18, utc_lod 19, add_prev 20 e id 0x10 + stage
 * (bits 24-31). Sin sombra en __GXData. */
void GXSetTevIndirect(u32 tev_stage, u32 ind_stage, u32 format, u32 bias_sel, u32 matrix_sel, u32 wrap_s, u32 wrap_t,
                      u8 add_prev, u8 utc_lod, u32 alpha_sel) {
    u32 reg = 0;

    reg = gx_field(reg, 0, 2, ind_stage);
    reg = gx_field(reg, 2, 2, format);
    reg = gx_field(reg, 4, 3, bias_sel);
    reg = gx_field(reg, 7, 2, alpha_sel);
    reg = gx_field(reg, 9, 4, matrix_sel);
    reg = gx_field(reg, 13, 3, wrap_s);
    reg = gx_field(reg, 16, 3, wrap_t);
    reg = gx_field(reg, 19, 1, utc_lod);
    reg = gx_field(reg, 20, 1, add_prev);
    reg = gx_field(reg, 24, 8, tev_stage + 16);
    gxi_write_ras_reg(reg);
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* RKO (24/10/26 17:24) — T7.9 (P1): GXSetIndTexCoordScale (801851A8, nueva; la llama __GXInitGX con las 4 etapas).
 * Etapa 0/1 → IndTexScale0 (+0x128), bits 0-3/8-11 = scale_s y 4-7/12-15 = scale_t; etapa 2/3 → IndTexScale1 (+0x12C),
 * igual; id del BP (0x25 o 0x26) en los bits 24-31, y el registro entero a la FIFO. Cada campo se escribe en RAM antes
 * del siguiente (lwz/rlwimi/stw) y el BP relee la palabra, como el asm. Otra etapa (el switch compara con signo): solo
 * bpSentNot = 0. */
static void gx_ind_scale(u32 a, u32 sh, u32 scale_s, u32 scale_t, u32 id) {
    gx_ins(a, sh, 4, scale_s);
    gx_ins(a, sh + 4, 4, scale_t);
    gx_ins(a, 24, 8, id);
    gxi_write_ras_reg(DP(gu32, a)->v);
}
void GXSetIndTexCoordScale(u32 ind_state, u32 scale_s, u32 scale_t) {
    switch ((s32)ind_state) {
    case 0: gx_ind_scale(gxd() + GXD_INDTEXSCALE0, 0, scale_s, scale_t, 0x25); break;
    case 1: gx_ind_scale(gxd() + GXD_INDTEXSCALE0, 8, scale_s, scale_t, 0x25); break;
    case 2: gx_ind_scale(gxd() + GXD_INDTEXSCALE1, 0, scale_s, scale_t, 0x26); break;
    case 3: gx_ind_scale(gxd() + GXD_INDTEXSCALE1, 8, scale_s, scale_t, 0x26); break;
    default: break;
    }
    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* RKO (24/10/26 17:24) — T7.9 (P1): GXSetNumIndStages (801852EC, nueva; la llama __GXInitGX): genMode bits 16-18 = n y
 * dirtyState |= 6 (sin FIFO: el BP de genMode sale en el próximo __GXSetDirtyState). */
void GXSetNumIndStages(u8 n) {
    gx_ins(gxd() + GXD_GENMODE, 16, 3, n);
    gx_dirty(0x6);
}

/* C real: GXSetTevIndirect(stage, 0, …, 0) (etapa sin textura indirecta) */
void GXSetTevDirect(u32 tev_stage) { GXSetTevIndirect(tev_stage, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
