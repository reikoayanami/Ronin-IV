/* RKO (23/11/26 10:24) — T8.21 (A): C del port de la compensación de movimiento y los descriptores de los fotogramas P/B de hvqm4/dec/hvqm4dec.c
 * (contrato hvqm4/hvqm4_port.h): _MotionComp_00, _MotionComp_10, _MotionComp_01, _MotionComp_11, decode_PB_cc y spread_PB_descMap. Escrito
 * desde el asm del DOL (build/G4NJDA/asm/hvqm4/dec/hvqm4dec.s, 0x801DB6F0-0x801DBE98 y 0x801DD0EC-0x801DD6B0); Tilka/hvqm4 solo leído para
 * entender (nada copiado). Como el asm:
 * - las _MotionComp leen y escriben palabras de 32 bits que pueden ir sin alinear (el vector apunta a cualquier muestra; el destino puede
 *   ser el búfer local de 16 B de PrediAotBlock, en la pila del host): byte a byte, por el puntero del host, y el paso se suma con signo
 *   (add de 32 bits). Se respeta el orden de lecturas y escrituras del asm (cargan la fila siguiente antes de guardar la actual), por si
 *   origen y destino se pisan;
 * - las medias se calculan como el asm, dos muestras por palabra (máscara 0x00FF00FF): el resultado es el mismo que muestra a muestra;
 * - en decode_PB_cc y spread_PB_descMap las direcciones del mapa de bloques se suman en 32 bits de consola (GADDR/DP) y los campos de
 *   MCPlane y de la VideoState se releen donde el asm los relee; los contadores (rachas, sumas) son de 32 bits sin tope;
 * - getBit/decodeHuff en línea = hvqm4_bit/hvqm4_huff del contrato (mismo orden de lecturas y escrituras; el flujo, byte a byte). */
#include "hvqm4/hvqm4_port.h"

/* La transición del tipo de macrobloque (.rodata, u32[2][3]): tipo = tabla[bit][tipo]. Fuera de 0…2 (dos bits iniciales = 3) el asm lee
 * lo que haya detrás (lwzx sin tope): igual aquí, por la dirección de consola. */
extern gu32 lbl_802059A8[6];

/* ---- palabras por el puntero del host, byte a byte (big-endian, como lwz/stw) ---- */
static inline u32 mc_rd32(const u8* p) { return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3]; }
static inline void mc_wr32(u8* p, u32 v) {
    p[0] = (u8)(v >> 24);
    p[1] = (u8)(v >> 16);
    p[2] = (u8)(v >> 8);
    p[3] = (u8)v;
}
/* el paso: un registro de 32 bits que el asm suma con add (lwzux/stwux) */
#define MC_PASO(p, paso) ((p) + (s32)(paso))

#define MC_M 0x00FF00FFu

/* _MotionComp_10: la mitad «pares» (muestras 0 y 2 desplazadas) y la «impares» con el byte 4 de la fila (rlwimi 8,8,15 + lbz 4) */
static inline u32 mc_media_h(u32 w, u32 b4) {
    u32 a = ((w >> 8) & MC_M) + (w & MC_M);
    u32 b = (w & MC_M) + (b4 | ((w << 8) & 0x00FF0000u));

    a = ((a + 0x00010001u) >> 1) & MC_M;
    b = ((b + 0x00010001u) >> 1) & MC_M;
    return (a << 8) | b;
}

/* _MotionComp_01: dos filas */
static inline u32 mc_media_v(u32 w0, u32 w1) {
    u32 a = ((((w0 >> 8) & MC_M) + 0x00010001u + ((w1 >> 8) & MC_M)) >> 1) & MC_M;
    u32 b = (((w0 & MC_M) + 0x00010001u + (w1 & MC_M)) >> 1) & MC_M;

    return (a << 8) | b;
}

/* _MotionComp_11: las sumas horizontales de una fila (pares/impares) y la media de dos filas */
static inline u32 mc_suma_hp(u32 w) { return ((w >> 8) & MC_M) + (w & MC_M); }
static inline u32 mc_suma_hi(u32 w, u32 b4) { return (w & MC_M) + (b4 | ((w << 8) & 0x00FF0000u)); }
static inline u32 mc_media_4(u32 p0, u32 i0, u32 p1, u32 i1) {
    u32 a = ((p0 + p1 + 0x00020002u) >> 2) & MC_M;
    u32 b = ((i0 + i1 + 0x00020002u) >> 2) & MC_M;

    return (a << 8) | b;
}

/* _MotionComp_00 (0x801DB6D8, 0x24): copia 4 filas de 4 muestras. Orden: L0 S0 L1 S1 L2 S2 L3 S3. */
void _MotionComp_00(u8* dst, u32 paso_dst, const u8* src, u32 paso_src) {
    mc_wr32(dst, mc_rd32(src));
    src = MC_PASO(src, paso_src);
    dst = MC_PASO(dst, paso_dst);
    mc_wr32(dst, mc_rd32(src));
    src = MC_PASO(src, paso_src);
    dst = MC_PASO(dst, paso_dst);
    mc_wr32(dst, mc_rd32(src));
    mc_wr32(MC_PASO(dst, paso_dst), mc_rd32(MC_PASO(src, paso_src)));
}

/* _MotionComp_10 (0x801DB6FC, 0x124): media horizontal (a + b + 1) >> 1 con la muestra de la derecha (lee 5 por fila).
 * Orden: L0 B0 L1 S0 B1 L2 S1 B2 L3 S2 B3 S3 (L = palabra de la fila, B = su byte 4). */
void _MotionComp_10(u8* dst, u32 paso_dst, const u8* src, u32 paso_src) {
    u32 w = mc_rd32(src), b4, r;
    int f;

    for (f = 0; f < 3; f++) {
        b4 = src[4];
        src = MC_PASO(src, paso_src);
        r = mc_media_h(w, b4);
        w = mc_rd32(src);
        if (f) dst = MC_PASO(dst, paso_dst);
        mc_wr32(dst, r);
    }
    b4 = src[4];
    mc_wr32(MC_PASO(dst, paso_dst), mc_media_h(w, b4));
}

/* _MotionComp_01 (0x801DB820, 0x114): media vertical (a + b + 1) >> 1 con la fila de abajo (lee 5 filas).
 * Orden: L0 L1 L2 S0 L3 S1 L4 S2 S3. */
void _MotionComp_01(u8* dst, u32 paso_dst, const u8* src, u32 paso_src) {
    u32 w0 = mc_rd32(src), w1, r;
    int f;

    src = MC_PASO(src, paso_src);
    w1 = mc_rd32(src);
    for (f = 0; f < 3; f++) {
        r = mc_media_v(w0, w1);
        w0 = w1;
        /* la quinta fila con lwzx (sin actualizar el puntero); da igual: no se vuelve a usar */
        src = MC_PASO(src, paso_src);
        w1 = mc_rd32(src);
        if (f) dst = MC_PASO(dst, paso_dst);
        mc_wr32(dst, r);
    }
    mc_wr32(MC_PASO(dst, paso_dst), mc_media_v(w0, w1));
}

/* _MotionComp_11 (0x801DB934, 0x174): media de 4 (a + b + c + d + 2) >> 2 (lee 5 filas de 5).
 * Orden: L0 B0 L1 B1 L2 B2 S0 L3 B3 S1 L4 B4 S2 S3. */
void _MotionComp_11(u8* dst, u32 paso_dst, const u8* src, u32 paso_src) {
    u32 w = mc_rd32(src), b4 = src[4];
    u32 p0 = mc_suma_hp(w), i0 = mc_suma_hi(w, b4), p1, i1, r;
    int f;

    src = MC_PASO(src, paso_src);
    w = mc_rd32(src);
    b4 = src[4];
    p1 = mc_suma_hp(w);
    i1 = mc_suma_hi(w, b4);
    for (f = 0; f < 3; f++) {
        r = mc_media_4(p0, i0, p1, i1);
        p0 = p1;
        i0 = i1;
        src = MC_PASO(src, paso_src);
        w = mc_rd32(src);
        b4 = src[4];
        p1 = mc_suma_hp(w);
        i1 = mc_suma_hi(w, b4);
        if (f) dst = MC_PASO(dst, paso_dst);
        mc_wr32(dst, r);
    }
    mc_wr32(MC_PASO(dst, paso_dst), mc_media_4(p0, i0, p1, i1));
}

/* ---- descriptores ---- */
static inline u32 c_rd16(u32 a) { return ((u32)DP(gu8, a)->v << 8) | DP(gu8, a + 1)->v; }
static inline void c_wr8(u32 a, u32 v) { DP(gu8, a)->v = (u8)v; }

/* mcb_off[j] del plano k (lhz por puntero: con pbn > 4 sigue leyendo detrás, como el asm) */
#define MC_PLANO(sa, k) ((sa) + 0x38u * (u32)(k))

/* decode_PB_cc (0x801DBAA8, 0x3F4): el tipo de los bloques 4×4 del macrobloque actual en los tres mapas (byte +1 de cada BlockData):
 * t = (tipo << 5 | proc << 4) & 0xFF (r6 = tipo de macrobloque, r5 = proc; en el contrato, solo_mc y proc). Con proc == 1, t en todos. Si no, luma y luego croma (U y V a la vez) con el número de
 * bases de bnum[0]/bnum[1] (cada uno con su racha de ceros de bnumrun[0]/[1], guardada en mc[0].racha / mc[1].racha): racha > 0 → t
 * y racha − 1 (releída); racha 0 → decodeHuff; ≠ 0 (extsh) → t | bases (croma: nibble bajo a U, alto a V); 0 → t y racha nueva. */
void decode_PB_cc(HVQM4VideoState* st, HVQM4MCPlane* mc, u32 proc, u32 tipo) {
    u32 sa = GADDR(st);
    u32 t = ((tipo << 5) | (proc << 4)) & 0xFF;
    s32 n, k;

    if (proc == 1) {
        for (k = 0; k < 3; k++) {
            u32 pl = MC_PLANO(sa, k);
            u32 n8 = DP(gu8, pl + 0x34)->v;
            u32 offp = pl + 0x10;
            u32 blk = mc[k].bloque;
            u32 j;

            for (j = 0; j < n8; j++, offp += 2) c_wr8(blk + (c_rd16(offp) << 1) + 1, t);
        }
        return;
    }

    /* luma */
    {
        u32 offp = sa + 0x10;
        u32 blk = mc[0].bloque;

        for (n = (s32)st->planos[0].pbn; n > 0; n--) {
            u32 racha = mc[0].racha;
            u32 o = (c_rd16(offp) << 1) + 1;

            offp += 2;
            if (racha == 0) {
                s32 v = (s16)hvqm4_huff(sa + 0x618C); /* bnum[0] */

                if (v != 0) {
                    c_wr8(blk + o, t | (u32)v);
                } else {
                    c_wr8(blk + o, t);
                    mc[0].racha = (u32)hvqm4_huff(sa + 0x61B4); /* bnumrun[0] */
                }
            } else {
                c_wr8(blk + o, t);
                mc[0].racha = mc[0].racha - 1;
            }
        }
    }
    /* croma: U y V con el número de bases del plano 1 */
    {
        u32 offp = sa + 0x48;
        u32 bu = mc[1].bloque;
        u32 bv = mc[2].bloque;

        for (n = (s32)st->planos[1].pbn; n > 0; n--) {
            u32 racha = mc[1].racha;
            u32 o = (c_rd16(offp) << 1) + 1;

            offp += 2;
            if (racha == 0) {
                s32 v = (s16)hvqm4_huff(sa + 0x61A0); /* bnum[1] */

                if (v != 0) {
                    c_wr8(bu + o, t | ((u32)v & 0xF));
                    c_wr8(bv + o, t | (((u32)v >> 4) & 0xF));
                } else {
                    c_wr8(bu + o, t);
                    c_wr8(bv + o, t);
                    mc[1].racha = (u32)hvqm4_huff(sa + 0x61C8); /* bnumrun[1] */
                }
            } else {
                c_wr8(bu + o, t);
                c_wr8(bv + o, t);
                mc[1].racha = mc[1].racha - 1;
            }
        }
    }
}

/* decodeHuff repetido mientras la hoja valga ≥ 0xFF (cmpwi: con signo), sumando: la longitud de una racha */
static inline u32 mc_racha(u32 bt) {
    u32 suma = 0;
    s32 v;

    do {
        v = hvqm4_huff(bt);
        suma += (u32)v;
    } while (v >= 0xFF);
    return suma;
}

/* spread_PB_descMap (0x801DD0EC, 0x5C8): recorre los macrobloques de 8×8 muestras de luma (alto y ancho del SeqObj, releídos en cada
 * vuelta) y deja en los tres mapas el DC (macrobloques intra, tipo 0) y el tipo de cada bloque 4×4 (decode_PB_cc). El tipo de macrobloque
 * (0 intra, 1-2 con movimiento) y su proc van en rachas: mctype da 2 bits iniciales y la longitud de la racha; al acabarse, un bit elige el
 * siguiente con lbl_802059A8; mcproc da 1 bit inicial y, al acabarse la racha, se invierte. Si mcproc o mctype están vacíos (ptr == 0), el
 * asm deja el proc/racha (r27/r26) o el tipo/racha (r28/r25) con lo que tuviera el llamador (r26 = SeqObj, r27 = el fotograma, r28 =
 * present de HVQM4DecodeBpic; r25, de su llamador): aquí 0, como el arnés de ppcdiff, que arranca con los no volátiles a cero. Un flujo
 * del codificador no los lee sin haberlos escrito. */
void spread_PB_descMap(HVQM4SeqObj* seq, HVQM4MCPlane* mc) {
    u32 sa = seq->estado;
    HVQM4VideoState* st = DP(HVQM4VideoState, sa);
    u32 mcproc = sa + 0x6234, mctype = sa + 0x6248;
    u32 proc = 0, racha_proc = 0, tipo = 0, racha_tipo = 0;
    s32 y, x, k;

    if (DP(gu32, mcproc)->v != 0) {
        proc = hvqm4_bit(mcproc);
        racha_proc = mc_racha(mcproc);
    }
    if (DP(gu32, mctype)->v != 0) {
        tipo = hvqm4_bit(mctype) << 1;
        tipo |= hvqm4_bit(mctype);
        racha_tipo = mc_racha(mctype);
    }

    for (y = 0; y < (s32)seq->alto; y += 8) {
        for (k = 0; k < 3; k++) mc[k].dst = mc[k].present;
        for (x = 0; x < (s32)seq->ancho; x += 8) {
            if (racha_tipo == 0) {
                u32 b = hvqm4_bit(mctype);

                tipo = DP(gu32, GADDR(&lbl_802059A8[0]) + b * 0xC + (tipo << 2))->v;
                racha_tipo = mc_racha(mctype);
            }
            racha_tipo--;
            if (tipo == 0) {
                /* intra: el DC de cada bloque 4×4 de los tres planos, por predicción (mc[k].dc += suma de decodeHuff de dcv[k] mientras
                 * la hoja no quede estrictamente entre dc_min y dc_max, releídos por bloque) */
                for (k = 0; k < 3; k++) {
                    u32 pl = MC_PLANO(sa, k);
                    u32 dcv = sa + 0x60D8 + 0x14u * (u32)k;
                    u32 offp = pl + 0x10;

                    s32 n;

                    for (n = (s32)DP(gu8, pl + 0x34)->v; n > 0; n--) {
                        u32 o = c_rd16(offp) << 1;
                        u32 suma = 0;
                        s32 dmax = st->dc_max, dmin = st->dc_min, v;

                        offp += 2;
                        do {
                            v = hvqm4_huff(dcv);
                            suma += (u32)v;
                        } while (dmin >= v || v >= dmax);
                        mc[k].dc = (s32)((u32)mc[k].dc + suma);
                        c_wr8(mc[k].bloque + o, (u32)mc[k].dc);
                    }
                }
                decode_PB_cc(st, mc, 0, tipo);
            } else {
                mc[0].dc = 0x7F;
                mc[1].dc = 0x7F;
                mc[2].dc = 0x7F;
                if (racha_proc == 0) {
                    proc ^= 1;
                    racha_proc = mc_racha(mcproc);
                }
                racha_proc--;
                decode_PB_cc(st, mc, proc, tipo);
            }
            for (k = 0; k < 3; k++) {
                mc[k].dst = mc[k].dst + mc[k].paso_x;
                mc[k].bloque = mc[k].bloque + (mc[k].pbx << 1);
            }
        }
        for (k = 0; k < 3; k++) {
            u32 f;

            mc[k].present = mc[k].present + mc[k].paso_y;
            f = mc[k].fila + (mc[k].bw2pby << 1);
            mc[k].fila = f;
            mc[k].bloque = f;
        }
    }
}
