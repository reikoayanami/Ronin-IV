/* RKO (24/10/26 17:19) — T7.9: GXPerf.c del SDK (métricas de la GPU: GXSetGPMetric, GXClearGPMetric…), que solo alcanza __GXInitGX.
 * Fichero creado por el orquestador antes de repartir el trabajo, para no tocar port/CMakeLists.txt en paralelo. */
#include "gx_interno.h"

/* RKO (24/10/26 17:35) — T7.9 (P3): GXSetGPMetric y GXClearGPMetric (GXPerf.c del SDK, que casa en G4NJDA: la referencia es su C, igual al asm
 * de build/G4NJDA/asm/dolphin/gx/GXPerf.s). Las métricas de la GPU no tienen sentido en el port, pero __GXInitGX las pone
 * (GX_PERF0_NONE, GX_PERF1_NONE) y el estado sombra (perf0/perf1/perfSel de __GXData, +0x59C/+0x5A0/+0x5A4) y lo que
 * escriben se mantienen como en la consola: XF 0x1006, BP 0x23/0x24/0x67 y CP 0x20 por la FIFO, y el registro 3 del CP
 * (0xCC000006, sth) y el 2 (0xCC000004) por gxi_mmio_w16 (gx_interno.h: en el port, una copia en el host; ppcdiff
 * --mmio registrar los compara con el asm). Los valores de los enums (GXPerf0 0-0x23, GXPerf1 0-0x16) van en los case
 * con su nombre del SDK; los switch son con signo (cmpwi en el asm). */
enum { GXD_PERF0 = 0x59C, GXD_PERF1 = 0x5A0, GXD_PERFSEL = 0x5A4 };

/* XF 0x1006 = v (GX_WRITE_XF_REG(6, v)) */
static void gxp_xf6(u32 v) { gxi_write_xf_reg(0x06, v); }
/* perfSel bits 4-7 = sel y CP 0x20 (GX_WRITE_SOME_REG4(8, 0x20, perfSel)) */
static void gxp_perfsel(u32 sel) {
    gx_ins(gxd() + GXD_PERFSEL, 4, 4, sel);
    gxi_write_cp_reg(0x20, gxd32(GXD_PERFSEL)->v);
}

/* GXSetGPMetric (80186A9C): primero desactiva lo que contaba la métrica anterior (según perf0 y perf1 de __GXData), luego
 * guarda las nuevas y programa sus contadores; bpSentNot = 0 */
void GXSetGPMetric(u32 perf0, u32 perf1) {
    switch ((s32)gxd32(GXD_PERF0)->v) {
    case 0x00: case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: /* VERTICES … XF_REGRD_CLKS, CLIP_RATIO, CLOCKS */
    case 0x06: case 0x07: case 0x08: case 0x09: case 0x0A: case 0x22:
        gxp_xf6(0);
        break;
    case 0x0B: case 0x0C: case 0x0D: case 0x0E: case 0x0F: case 0x10: case 0x11: case 0x12: /* TRIANGLES … TRIANGLES_2CLR */
    case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A:
        gxi_write_ras_reg(0x23000000u);
        break;
    case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20: case 0x21: /* QUAD_0CVG … AVG_QUAD_CNT */
        gxi_write_ras_reg(0x24000000u);
        break;
    default: /* NONE (0x23) y lo que no existe */
        break;
    }
    switch ((s32)gxd32(GXD_PERF1)->v) {
    case 0x00: case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07: /* TEXELS … TC_MISS, CLOCKS */
    case 0x08: case 0x15:
        gxi_write_ras_reg(0x67000000u);
        break;
    case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0D: case 0x0E: case 0x0F: case 0x10: /* VC_ELEMQ_FULL … VERTICES */
        gxp_perfsel(0);
        break;
    case 0x11: case 0x12: case 0x13: case 0x14: /* FIFO_REQ … CP_ALL_REQ: GX_SET_CP_REG(3, 0) */
        gxi_mmio_w16(gxi_cp_reg() + 6, 0);
        break;
    default: /* NONE (0x16) y lo que no existe */
        break;
    }

    gxd32(GXD_PERF0)->v = perf0;
    switch ((s32)perf0) {
    case 0x00: gxp_xf6(0x273); break; /* VERTICES (el SDK lo prohíbe con un aserto de depuración) */
    case 0x01: gxp_xf6(0x14A); break; /* CLIP_VTX */
    case 0x02: gxp_xf6(0x16B); break; /* CLIP_CLKS */
    case 0x03: gxp_xf6(0x84); break;  /* XF_WAIT_IN */
    case 0x04: gxp_xf6(0xC6); break;  /* XF_WAIT_OUT */
    case 0x05: gxp_xf6(0x210); break; /* XF_XFRM_CLKS */
    case 0x06: gxp_xf6(0x252); break; /* XF_LIT_CLKS */
    case 0x07: gxp_xf6(0x231); break; /* XF_BOT_CLKS */
    case 0x08: gxp_xf6(0x1AD); break; /* XF_REGLD_CLKS */
    case 0x09: gxp_xf6(0x1CE); break; /* XF_REGRD_CLKS */
    case 0x22: gxp_xf6(0x21); break;  /* CLOCKS */
    case 0x0A: gxp_xf6(0x153); break; /* CLIP_RATIO */
    case 0x0B: gxi_write_ras_reg(0x2300AE7Fu); break; /* TRIANGLES */
    case 0x0C: gxi_write_ras_reg(0x23008E7Fu); break; /* TRIANGLES_CULLED */
    case 0x0D: gxi_write_ras_reg(0x23009E7Fu); break; /* TRIANGLES_PASSED */
    case 0x0E: gxi_write_ras_reg(0x23001E7Fu); break; /* TRIANGLES_SCISSORED */
    case 0x0F: gxi_write_ras_reg(0x2300AC3Fu); break; /* TRIANGLES_0TEX */
    case 0x10: gxi_write_ras_reg(0x2300AC7Fu); break; /* TRIANGLES_1TEX */
    case 0x11: gxi_write_ras_reg(0x2300ACBFu); break; /* TRIANGLES_2TEX */
    case 0x12: gxi_write_ras_reg(0x2300ACFFu); break; /* TRIANGLES_3TEX */
    case 0x13: gxi_write_ras_reg(0x2300AD3Fu); break; /* TRIANGLES_4TEX */
    case 0x14: gxi_write_ras_reg(0x2300AD7Fu); break; /* TRIANGLES_5TEX */
    case 0x15: gxi_write_ras_reg(0x2300ADBFu); break; /* TRIANGLES_6TEX */
    case 0x16: gxi_write_ras_reg(0x2300ADFFu); break; /* TRIANGLES_7TEX */
    case 0x17: gxi_write_ras_reg(0x2300AE3Fu); break; /* TRIANGLES_8TEX */
    case 0x18: gxi_write_ras_reg(0x2300A27Fu); break; /* TRIANGLES_0CLR */
    case 0x19: gxi_write_ras_reg(0x2300A67Fu); break; /* TRIANGLES_1CLR */
    case 0x1A: gxi_write_ras_reg(0x2300AA7Fu); break; /* TRIANGLES_2CLR */
    case 0x1B: gxi_write_ras_reg(0x2402C0C6u); break; /* QUAD_0CVG */
    case 0x1C: gxi_write_ras_reg(0x2402C16Bu); break; /* QUAD_NON0CVG */
    case 0x1D: gxi_write_ras_reg(0x2402C0E7u); break; /* QUAD_1CVG */
    case 0x1E: gxi_write_ras_reg(0x2402C108u); break; /* QUAD_2CVG */
    case 0x1F: gxi_write_ras_reg(0x2402C129u); break; /* QUAD_3CVG */
    case 0x20: gxi_write_ras_reg(0x2402C14Au); break; /* QUAD_4CVG */
    case 0x21: gxi_write_ras_reg(0x2402C1ADu); break; /* AVG_QUAD_CNT */
    default: break;                                    /* NONE y lo que no existe */
    }

    gxd32(GXD_PERF1)->v = perf1;
    switch ((s32)perf1) {
    case 0x00: gxi_write_ras_reg(0x67000042u); break; /* TEXELS */
    case 0x01: gxi_write_ras_reg(0x67000084u); break; /* TX_IDLE */
    case 0x02: gxi_write_ras_reg(0x67000063u); break; /* TX_REGS */
    case 0x03: gxi_write_ras_reg(0x67000129u); break; /* TX_MEMSTALL */
    case 0x08: gxi_write_ras_reg(0x67000252u); break; /* TC_MISS */
    case 0x15: gxi_write_ras_reg(0x67000021u); break; /* CLOCKS */
    case 0x04: gxi_write_ras_reg(0x6700014Bu); break; /* TC_CHECK1_2 */
    case 0x05: gxi_write_ras_reg(0x6700018Du); break; /* TC_CHECK3_4 */
    case 0x06: gxi_write_ras_reg(0x670001CFu); break; /* TC_CHECK5_6 */
    case 0x07: gxi_write_ras_reg(0x67000211u); break; /* TC_CHECK7_8 */
    case 0x09: gxp_perfsel(2); break; /* VC_ELEMQ_FULL */
    case 0x0A: gxp_perfsel(3); break; /* VC_MISSQ_FULL */
    case 0x0B: gxp_perfsel(4); break; /* VC_MEMREQ_FULL */
    case 0x0C: gxp_perfsel(5); break; /* VC_STATUS7 */
    case 0x0D: gxp_perfsel(6); break; /* VC_MISSREP_FULL */
    case 0x0E: gxp_perfsel(7); break; /* VC_STREAMBUF_LOW */
    case 0x0F: gxp_perfsel(9); break; /* VC_ALL_STALLS */
    case 0x10: gxp_perfsel(8); break; /* VERTICES */
    case 0x11: gxi_mmio_w16(gxi_cp_reg() + 6, 2); break; /* FIFO_REQ: GX_SET_CP_REG(3, 2) */
    case 0x12: gxi_mmio_w16(gxi_cp_reg() + 6, 3); break; /* CALL_REQ */
    case 0x13: gxi_mmio_w16(gxi_cp_reg() + 6, 4); break; /* VC_MISS_REQ */
    case 0x14: gxi_mmio_w16(gxi_cp_reg() + 6, 5); break; /* CP_ALL_REQ */
    default: break;                                      /* NONE y lo que no existe */
    }

    gxd16(GXD_BPSENTNOT)->v = 0;
}

/* GXClearGPMetric (801872E4): GX_SET_CP_REG(2, 4), sth 4 en __cpReg + 4 (pone a cero los contadores) */
void GXClearGPMetric(void) { gxi_mmio_w16(gxi_cp_reg() + 4, 4); }
