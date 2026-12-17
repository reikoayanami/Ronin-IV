/* RKO (23/11/26 10:24) — T8.21 (C): C del port de los planos P/B y su API de hvqm4/dec/hvqm4dec.c (contrato hvqm4/hvqm4_port.h): BpicPlaneDec,
 * HVQM4DecodePpic y HVQM4DecodeBpic. Escrito desde el asm del DOL (build/G4NJDA/asm/hvqm4/dec/hvqm4dec.s, 0x801DD6B4…0x801DEF1C);
 * Tilka/hvqm4 solo leído para entender (nada copiado). Como en T8.20:
 * - las direcciones se suman en 32 bits de consola (GADDR/DP), también los vectores y los pasos;
 * - los campos se releen de la RAM de consola donde el asm los relee (lhz del SeqObj en cada vuelta, el estado por plano tras cada llamada);
 * - los contadores son con signo (cmpw) aunque vengan de un lhz; los slw/sraw con desplazamientos grandes, con guest/ppcint.h;
 * - el fotograma se lee byte a byte (puede ir sin alinear: Gekko lo admite, el C no). */
#include "hvqm4/hvqm4_port.h"
#include "guest/ppcint.h"

/* lwz de una dirección de consola cualquiera, byte a byte */
static inline u32 pb_rd32(u32 a) {
    const u8* p = DP(u8, a);
    return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3];
}

/* ------------------------------------------------------------------------------------------------------------------------------ */
/* Un componente del vector (en línea en el asm, dos veces): la hoja del árbol (mvh/mvv) desplazada «res» bits, más «res» bits sueltos
 * del mismo lector (el primero el más alto), sumada al acumulado y devuelta a [−lim, lim) con lim = 1 << (res + 5) (un solo ajuste de
 * 2·lim, con signo: cmpw). res es el byte 0x819A/0x819C + (proc − 1) del estado. */
static s32 pb_vector(u32 bt, u32 res, s32 acc) {
    u32 v = PPC_SLW((u32)hvqm4_huff(bt), res);
    u32 lim = PPC_SLW(1, res + 5);
    s32 k;

    for (k = (s32)res - 1; k >= 0; k--) v += PPC_SLW(hvqm4_bit(bt), (u32)k);
    acc = (s32)((u32)acc + v);
    if (acc >= (s32)lim)
        acc = (s32)((u32)acc - (lim << 1));
    else if (acc < (s32)(0u - lim))
        acc = (s32)((u32)acc + (lim << 1));
    return acc;
}

/* ------------------------------------------------------------------------------------------------------------------------------ */
/* BpicPlaneDec (0x801DD6B4, 0x41C): los tres planos de un fotograma P/B, por macrobloques de 8×8 muestras de luma (pbx × pby bloques
 * 4×4 de cada plano). Prepara el estado por plano (HVQM4MCPlane, local), deja que spread_PB_descMap reparta los descriptores por el mapa
 * y recorre la imagen: el tipo del bloque de luma dice proc = (tipo >> 5) & 3 (0: sin movimiento → MCBlockDecDCNest; 1: pasada;
 * 2-3: futura) y, con movimiento, el bit 4: 0 = MCBlockDecMCNest (compensación + AOT), 1 = solo compensación de los pbn bloques de cada
 * plano con _MotionComp_xx según la mitad de muestra. El vector (en medias muestras de luma) se acumula entre macrobloques y vuelve a 0
 * cuando cambia el proc (también entre filas: el asm no lo reinicia por fila). */
void BpicPlaneDec(HVQM4SeqObj* seq, u8* present, u8* pasada, u8* futura) {
    HVQM4VideoState* st = HVQM4_VS(seq);
    u32 gst = GADDR(st);
    HVQM4MCPlane mc[3];
    u32 pr = GADDR(present), pa = GADDR(pasada), fu = GADDR(futura);
    s32 fila_n, proc_ant, mvx = 0, mvy = 0;
    u32 y, k;

    for (k = 0; k < 3; k++) {
        HVQM4PlaneDesc* pl = DP(HVQM4PlaneDesc, gst + k * 0x38u);
        HVQM4MCPlane* m = &mc[k];
        u32 t;

        m->racha = 0;
        m->dc = 0x7F;
        m->present = pr;
        m->pasada = pa;
        m->futura = fu;
        m->bloque = pl->datos;
        m->fila = m->bloque;
        m->paso_x = (u16)PPC_SRAW(8, pl->dx);
        m->pad26 = 0;
        m->paso_y = (u32)PPC_SRAW(8, pl->dy) * pl->ancho;
        m->pbx = pl->pbx;
        m->bw2pby = (u32)pl->bw2 * pl->pby;
        m->dst = 0; /* el asm no los escribe aquí (basura de pila) */
        m->ref = 0;
        t = pl->tam;
        pr += t;
        pa += t;
        fu += t;
    }
    spread_PB_descMap(seq, mc);

    /* spread_PB_descMap usa los mismos cursores: se rehacen (present y los mapas, desde el estado) */
    pr = GADDR(present);
    mc[0].present = pr;
    proc_ant = -1;
    y = 0;
    fila_n = 0;
    mc[0].bloque = st->planos[0].datos;
    mc[0].fila = mc[0].bloque;
    pr += st->planos[0].tam;
    mc[1].present = pr;
    mc[1].bloque = st->planos[1].datos;
    mc[1].fila = mc[1].bloque;
    pr += st->planos[1].tam;
    mc[2].present = pr;
    mc[2].bloque = st->planos[2].datos;
    mc[2].fila = mc[2].bloque;

    while (fila_n < (s32)seq->alto) {
        u32 x = 0;
        s32 col = 0;

        for (k = 0; k < 3; k++) mc[k].dst = mc[k].present;
        while (col < (s32)seq->ancho) {
            u32 tipo = DP(HVQM4BlockData, mc[0].bloque)->tipo;
            u32 proc = (tipo >> 5) & 3;

            if (proc == 0) {
                MCBlockDecDCNest(st, mc);
            } else {
                s32 p1 = (s32)proc - 1;

                if (p1 != proc_ant) {
                    proc_ant = p1;
                    for (k = 0; k < 3; k++) mc[k].ref = p1 == 0 ? mc[k].pasada : mc[k].futura;
                    mvy = 0;
                    mvx = 0;
                }
                /* los bits de resolución, por dirección (con proc = 3, 0x819C/0x819E: como el asm) */
                mvx = pb_vector(gst + 0x620C, DP(gu8, gst + (u32)proc_ant + 0x819A)->v, mvx);
                mvy = pb_vector(gst + 0x6220, DP(gu8, gst + (u32)proc_ant + 0x819C)->v, mvy);
                if (((tipo >> 4) & 1) == 0) {
                    MCBlockDecMCNest(st, mc, x + (u32)mvx, y + (u32)mvy);
                } else {
                    u32 vx = x + (u32)mvx, vy = y + (u32)mvy;

                    for (k = 0; k < 3; k++) {
                        HVQM4PlaneDesc* pl = DP(HVQM4PlaneDesc, gst + k * 0x38u);
                        u32 gpl = GADDR(pl);
                        s32 sx = PPC_SRAW((s32)vx, pl->dx);
                        s32 sy = PPC_SRAW((s32)vy, pl->dy);
                        u32 base = (u32)(sy >> 1) * pl->ancho + mc[k].ref + (u32)(sx >> 1);
                        u32 mx = (u32)sx & 1, my = (u32)sy & 1;
                        s32 n = pl->pbn, j;

                        for (j = 0; j < n; j++) {
                            u32 off = DP(gu32, gpl + 0x18 + (u32)j * 4)->v; /* pb_off[j]: con pbn > 4, lo que siga (como el asm) */
                            u32 an = pl->ancho;
                            u8* d = DP(u8, mc[k].dst + off);
                            const u8* s = DP(u8, base + off);

                            if (my) {
                                if (mx)
                                    _MotionComp_11(d, an, s, an);
                                else
                                    _MotionComp_01(d, an, s, an);
                            } else {
                                if (mx)
                                    _MotionComp_10(d, an, s, an);
                                else
                                    _MotionComp_00(d, an, s, an);
                            }
                        }
                    }
                }
            }
            x += 16;
            col += 8;
            for (k = 0; k < 3; k++) {
                mc[k].bloque += mc[k].pbx << 1;
                mc[k].dst += mc[k].paso_x;
            }
        }
        y += 16;
        for (k = 0; k < 3; k++) {
            mc[k].present += mc[k].paso_y;
            mc[k].fila += mc[k].bw2pby << 1;
            mc[k].bloque = mc[k].fila;
        }
        fila_n += 8;
    }
}

/* ------------------------------------------------------------------------------------------------------------------------------ */
/* setCode en línea de HVQM4DecodeBpic: el desplazamiento del flujo en fotograma + k (desde los datos, fotograma + 0x4C), su tamaño en el
 * primer u32 del flujo; ptr = flujo + 4 (0 si tam == 0); bit = −1. Mismo orden de escrituras que el asm: tam, ptr, bit. */
static void pb_set_code(u32 bb, u32 datos, u32 f, u32 k) {
    u32 p = datos + pb_rd32(f + k);
    u32 tam = pb_rd32(p);

    DP(gu32, bb + 0x4)->v = tam;
    DP(gu32, bb)->v = tam == 0 ? 0 : p + 4;
    DP(gu32, bb + 0xC)->v = 0xFFFFFFFFu;
}

/* HVQM4DecodeBpic (0x801DEA94, 0x488): la cabecera del fotograma P/B (bytes 0-5 → 0x8199, 0x8198, 0x819A, 0x819C, 0x819B, 0x819D), los
 * 17 lectores (sin dcrun, con mvh/mvv/mctype/mcproc), los árboles (bnum, bnumrun, dcv con signo y escala fotograma[0], aot escala 2, mvh
 * con signo, mctype), dc_max/dc_min y BpicPlaneDec. */
void HVQM4DecodeBpic(HVQM4SeqObj* seq, const u8* fotograma, u8* present, u8* pasada, u8* futura) {
    HVQM4VideoState* st = HVQM4_VS(seq);
    u32 g = GADDR(st);
    u32 f = GADDR(fotograma);
    u32 datos = f + 0x4C;
    const u8* fb = DP(u8, f);
    static const u16 lectores[17][2] = {
        {0x08, 0x618C}, {0x0C, 0x61B4}, {0x10, 0x61A0}, {0x14, 0x61C8}, {0x18, 0x60D8}, {0x1C, 0x6150}, {0x20, 0x61DC}, {0x24, 0x60EC},
        {0x28, 0x6164}, {0x2C, 0x61EC}, {0x30, 0x6100}, {0x34, 0x6178}, {0x38, 0x61FC}, {0x3C, 0x620C}, {0x40, 0x6220}, {0x44, 0x6248},
        {0x48, 0x6234},
    };
    u32 i;

    st->aot_shift = fb[1];
    st->dc_shift_pb = fb[0];
    DP(gu8, g + 0x819A)->v = fb[2];
    DP(gu8, g + 0x819C)->v = fb[3];
    DP(gu8, g + 0x819B)->v = fb[4];
    DP(gu8, g + 0x819D)->v = fb[5];
    for (i = 0; i < 17; i++) pb_set_code(g + lectores[i][1], datos, f, lectores[i][0]);

    readTree(&st->bnum[0], 0, 0);
    readTree(&st->bnumrun[0], 0, 0);
    readTree(&st->dcv[0], 1, fb[0]);
    readTree(&st->aot[0], 0, 2);
    readTree(&st->mvh, 1, 0);
    readTree(&st->mctype, 0, 0);
    st->dc_max = (s32)PPC_SLW(0x7F, fb[0]);
    st->dc_min = (s32)PPC_SLW((u32)-0x80, fb[0]);
    BpicPlaneDec(seq, present, pasada, futura);
}

/* HVQM4DecodePpic (0x801DEA70, 0x24): un P es un B cuya futura es la propia presente (mr r7, r5: el asm la pasa así; con proc 2-3 el
 * vector apuntaría a la imagen que se está escribiendo). */
void HVQM4DecodePpic(HVQM4SeqObj* seq, const u8* fotograma, u8* present, u8* pasada) {
    HVQM4DecodeBpic(seq, fotograma, present, pasada, present);
}
