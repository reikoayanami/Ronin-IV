/* RKO (23/11/26 06:46) — T8.20 (C): C del port de los fotogramas I y la API de hvqm4/dec/hvqm4dec.c (contrato hvqm4/hvqm4_port.h): IpicBlockDec,
 * IpicLineDec, IpicPlaneDec, HVQM4InitDecoder, HVQM4InitSeqObj, HVQM4BuffSize, HVQM4SetBuffer y HVQM4DecodeIpic. Escrito desde el asm del
 * DOL (build/G4NJDA/asm/hvqm4/dec/hvqm4dec.s); Tilka/hvqm4 solo leído para entender (nada copiado). Como el asm:
 * - las direcciones se suman en 32 bits de consola (GADDR/DP), también los pasos de la imagen;
 * - los campos se releen de la RAM de consola donde el asm los relee (lhz tras un sth, lwz tras una llamada);
 * - los contadores son con signo (cmpwi), aunque vengan de un lhz: bw = 0 da −1 vueltas (ninguna), no 65535;
 * - divw entre 0 (h_samp/v_samp = 0) y los sraw/slw con desplazamientos grandes, con guest/ppcint.h. */
#include "hvqm4/hvqm4_port.h"
#include "guest/ppcint.h"

/* u8* de consola de una dirección de 32 bits */
static inline u8* c_p8(u32 a) { return DP(u8, a); }

/* lhz/lwz de una dirección de consola cualquiera (el fotograma no tiene por qué ir alineado: Gekko lo admite) */
static inline u32 c_rd16(u32 a) {
    const u8* p = c_p8(a);
    return (u32)p[0] << 8 | p[1];
}
static inline u32 c_rd32(u32 a) {
    const u8* p = c_p8(a);
    return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3];
}

/* ------------------------------------------------------------------------------------------------------------------------------ */
/* IpicBlockDec (0x801DB3C4, 0x144): un bloque 4×4 según su tipo; luego fila_ant y fila_sig avanzan un bloque. El valor de la izquierda
 * para el siguiente es el DC del actual (tipos 0 y 8) o el del bloque de la derecha (AOT: el DC no predice, se relee tras la llamada). */
void IpicBlockDec(HVQM4VideoState* st, u8* dst, u32 paso, HVQM4IpicState* ss) {
    u32 tipo = ss->act.tipo;

    if (tipo == 0) {
        HVQM4BlockData* a = DP(HVQM4BlockData, ss->fila_ant);
        u32 v = ss->act.valor;
        u32 arriba = (a->tipo & 0x77) ? v : a->valor;
        HVQM4BlockData* b = DP(HVQM4BlockData, ss->fila_sig);
        u32 abajo = (b->tipo & 0x77) ? v : b->valor;
        u32 izq = ss->val_izq;
        u32 der = (ss->sig.tipo & 0x77) ? v : ss->sig.valor;

        WeightImBlock(dst, paso, v, arriba, abajo, izq, der);
        ss->val_izq = (u8)v;
    } else if (tipo == 8) {
        /* DC plano: cuatro filas de cuatro (el asm escribe cada fila de derecha a izquierda) */
        u8 v = ss->act.valor;
        u32 g = GADDR(dst);
        int f, k;

        for (f = 0; f < 4; f++, g += paso)
            for (k = 3; k >= 0; k--) c_p8(g + (u32)k)[0] = v;
        ss->val_izq = v;
    } else {
        IntraAotBlock(st, dst, paso, ss->act.valor, tipo, ss->plano);
        ss->val_izq = ss->sig.valor;
    }
    ss->fila_ant += 2;
    ss->fila_sig += 2;
}

/* IpicLineDec (0x801DB508, 0xDC): una fila de bw bloques; al final fila_act salta el último, el borde derecho y el izquierdo de la
 * siguiente (+3 bloques, antes de decodificar el último), y fila_ant/fila_sig, que IpicBlockDec ya dejó en el borde, +2. */
void IpicLineDec(HVQM4VideoState* st, u8* dst, u32 paso, HVQM4IpicState* ss, u32 bw) {
    s32 n = (s32)(bw - 1);
    u32 g = GADDR(dst);

    ss->sig = *DP(HVQM4BlockData, ss->fila_act);
    ss->val_izq = DP(HVQM4BlockData, ss->fila_act)->valor;
    while (n > 0) {
        ss->act = ss->sig;
        ss->fila_act += 2;
        ss->sig = *DP(HVQM4BlockData, ss->fila_act);
        IpicBlockDec(st, c_p8(g), paso, ss);
        g += 4;
        n--;
    }
    ss->act = ss->sig;
    ss->fila_act += 6;
    IpicBlockDec(st, c_p8(g), paso, ss);
    ss->fila_ant += 4;
    ss->fila_sig += 4;
}

/* IpicPlaneDec (0x801DB5E4, 0xF4): el plano entero, de 4 en 4 filas de píxeles. En la primera fila de bloques «arriba» es la propia
 * fila; desde la segunda, fila_ant vuelve al principio del mapa (y va una fila por detrás); en la última, «abajo» es la propia fila. */
void IpicPlaneDec(HVQM4VideoState* st, u32 plano, u8* dst) {
    HVQM4PlaneDesc* pl = DP(HVQM4PlaneDesc, GADDR(st) + plano * 0x38u);
    u32 ancho = pl->ancho;
    s32 v = (s32)pl->bh;
    u32 bw2 = pl->bw2;
    u32 bw = pl->bw;
    u32 paso4 = ancho << 2;
    u32 g = GADDR(dst);
    u32 datos;
    HVQM4IpicState ss;

    ss.plano = plano;
    datos = pl->datos;
    ss.fila_ant = datos;
    ss.fila_act = datos;
    ss.fila_sig = datos + (bw2 << 1);
    if (v > 0) {
        IpicLineDec(st, c_p8(g), ancho, &ss, bw);
        g += paso4;
        v--;
    }
    ss.fila_ant = pl->datos;
    while (v > 1) {
        IpicLineDec(st, c_p8(g), ancho, &ss, bw);
        g += paso4;
        v--;
    }
    if (v > 0) {
        ss.fila_sig = ss.fila_act;
        IpicLineDec(st, c_p8(g), ancho, &ss, bw);
    }
}

/* ------------------------------------------------------------------------------------------------------------------------------ */
/* HVQM4InitDecoder (0x801DDCA8, 0x224): las tres tablas globales del TU */
void HVQM4InitDecoder(void) {
    s32 i;

    for (i = -0x80; i < 0x180; i++) lbl_8024DBB8[i + 0x80] = i < 0 ? 0 : i > 0xFF ? 0xFF : (u8)i;
    lbl_8024DDB8[0].v = 0;
    for (i = 1; i < 0x10; i++) lbl_8024DDB8[i].v = (0x1000 / (i << 4)) << 4;
    lbl_8024DDF8[0].v = 0;
    for (i = 1; i < 0x200; i++) lbl_8024DDF8[i].v = 0x1000 / i;
}

/* HVQM4InitSeqObj (0x801DDECC, 0x24) */
void HVQM4InitSeqObj(HVQM4SeqObj* seq, HVQM4VideoInfo* info) {
    seq->ancho = info->ancho;
    seq->alto = info->alto;
    seq->h_samp = info->h_samp;
    seq->v_samp = info->v_samp;
}

/* HVQM4BuffSize (0x801DDEF0, 0x68): el VideoState (0x81A0) y los mapas de bloques con borde de los tres planos */
u32 HVQM4BuffSize(HVQM4SeqObj* seq) {
    u32 bw = (u32)seq->ancho >> 2;
    u32 cw = bw;
    u32 bh, ch;

    if (seq->h_samp == 2) cw = (u32)((s32)bw >> 1);
    bh = (u32)seq->alto >> 2;
    ch = bh;
    if (seq->v_samp == 2) ch = (u32)((s32)bh >> 1);
    return (((bw + 2) * (bh + 2) + (((cw + 2) * (ch + 2)) << 1)) << 1) + 0x81A0u;
}

/* el descriptor de un plano (en línea en HVQM4SetBuffer); dx/dy ya calculados por el llamador, bw/bh también (el plano 0 con srwi, los
 * de croma con divw) */
static void c_plano(HVQM4SeqObj* seq, HVQM4PlaneDesc* pl, u32 dx, u32 dy, u32 hs4, u32 vs4, int croma) {
    pl->dx = (u8)dx;
    pl->ancho = (u16)PPC_SRAW((s32)seq->ancho, pl->dx);
    pl->dy = (u8)dy;
    pl->alto = (u16)PPC_SRAW((s32)seq->alto, pl->dy);
    pl->tam = (u32)pl->ancho * pl->alto;
    pl->pbx = (u8)PPC_SRAW(2, pl->dx);
    pl->pby = (u8)PPC_SRAW(2, pl->dy);
    pl->pbn = (u8)(pl->pbx * pl->pby);
    if (croma) {
        pl->bw = (u16)PPC_DIVW((s32)seq->ancho, (s32)hs4);
        pl->bh = (u16)PPC_DIVW((s32)seq->alto, (s32)vs4);
    } else {
        pl->bw = (u16)(seq->ancho >> 2);
        pl->bh = (u16)(seq->alto >> 2);
    }
    pl->bw2 = (u16)(pl->bw + 2);
    pl->bh2 = (u16)(pl->bh + 2);
    pl->mcb_off[0] = 0;
    pl->mcb_off[3] = 1;
    pl->mcb_off[1] = pl->bw2;
    pl->mcb_off[2] = (u16)(pl->bw2 + 1);
    pl->pb_off[0] = 0;
    pl->pb_off[3] = 4;
    pl->pb_off[1] = (u32)pl->ancho << 2;
    pl->pb_off[2] = ((u32)pl->ancho << 2) + 4;
}

/* {0x7F, 0xFF} en n bloques desde g con paso (en bloques) releído de bw2 en cada uno (el asm relee el lhz) */
static void c_borde_col(HVQM4PlaneDesc* pl, u32 g, s32 n) {
    for (; n > 0; n--) {
        c_p8(g)[0] = 0x7F;
        c_p8(g)[1] = 0xFF;
        g += (u32)pl->bw2 << 1;
    }
}

/* HVQM4SetBuffer (0x801DDF58, 0x6C4): seq->estado = workbuff, los tres descriptores (por seq->estado), el nido, los árboles de cada
 * lector y los mapas de bloques detrás del VideoState con su borde (estos por workbuff, el argumento, como el asm) */
void HVQM4SetBuffer(HVQM4SeqObj* seq, void* workbuff) {
    u32 wb = GADDR(workbuff);
    HVQM4VideoState* st;
    u32 h, v, w, a, apaisado, mapa;
    int i;

    seq->estado = wb;
    st = HVQM4_VS(seq);
    c_plano(seq, &st->planos[0], 0, 0, 0, 0, 0);
    h = seq->h_samp;
    v = seq->v_samp;
    st = HVQM4_VS(seq);
    c_plano(seq, &st->planos[1], h == 2, v == 2, h << 2, v << 2, 1);
    h = seq->h_samp;
    v = seq->v_samp;
    st = HVQM4_VS(seq);
    c_plano(seq, &st->planos[2], h == 2, v == 2, h << 2, v << 2, 1);

    /* ancho >= alto sin saltos: ((w | ~a) − ((w − a) >> 1)) >> 31 */
    w = seq->ancho;
    a = seq->alto;
    apaisado = ((w | ~a) - ((w - a) >> 1)) >> 31;
    st = DP(HVQM4VideoState, wb);
    st->apaisado = (u8)apaisado;
    if (apaisado) {
        st->nido_w = 0x46;
        st->nido_h = 0x26;
    } else {
        st->nido_w = 0x26;
        st->nido_h = 0x46;
    }

    st->bnum[1].arbol = wb + 0x30C0;
    st->bnum[0].arbol = wb + 0x30C0;
    st->bnumrun[1].arbol = wb + 0x10B0;
    st->bnumrun[0].arbol = wb + 0x10B0;
    st->dcv[2].arbol = wb + 0xA8;
    st->dcv[1].arbol = wb + 0xA8;
    st->dcv[0].arbol = wb + 0xA8;
    st->dcrun[2].arbol = wb + 0x10B0;
    st->dcrun[1].arbol = wb + 0x10B0;
    st->dcrun[0].arbol = wb + 0x10B0;
    st->aot[2].arbol = wb + 0x20B8;
    st->aot[1].arbol = wb + 0x20B8;
    st->aot[0].arbol = wb + 0x20B8;
    st->mvv.arbol = wb + 0x40C8;
    st->mvh.arbol = wb + 0x40C8;
    st->mctype.arbol = wb + 0x50D0;
    st->mcproc.arbol = wb + 0x50D0;

    mapa = wb + 0x81A0;
    for (i = 0; i < 3; i++) {
        HVQM4PlaneDesc* pl = DP(HVQM4PlaneDesc, wb + (u32)i * 0x38u);
        u32 g;
        s32 n;

        pl->borde = mapa;
        pl->datos = mapa + (((u32)pl->bw2 << 1) + 2);
        n = (s32)pl->bw2;
        g = pl->borde;
        mapa += ((u32)pl->bw2 * pl->bh2) << 1;
        for (; n > 0; n--, g += 2) { /* borde de arriba */
            c_p8(g)[0] = 0x7F;
            c_p8(g)[1] = 0xFF;
        }
        n = (s32)pl->bw2;
        g = mapa;
        for (; n > 0; n--) { /* borde de abajo, de atrás adelante */
            g -= 2;
            c_p8(g)[0] = 0x7F;
            c_p8(g)[1] = 0xFF;
        }
        n = (s32)pl->bh2 - 2; /* borde izquierdo, sin las esquinas */
        c_borde_col(pl, pl->borde + ((u32)pl->bw2 << 1), n);
        n = (s32)pl->bh2 - 2; /* borde derecho */
        c_borde_col(pl, pl->borde + ((u32)pl->bw2 << 2) - 2, n);
    }
}

/* setCode (en línea): tam = u32 del flujo en datos + desp; ptr = esa dirección + 4 (0 si tam == 0); bit = −1 */
static void c_set_code(HVQM4BitBuf* bb, u32 datos, u32 f, u32 k) {
    u32 p = datos + c_rd32(f + k);
    u32 tam = c_rd32(p);

    bb->tam = tam;
    bb->ptr = tam ? p + 4 : 0;
    bb->bit = -1;
}

/* HVQM4DecodeIpic (0x801DE61C, 0x454): la cabecera del fotograma (byte 0 = dc_shift, 1 = aot_shift, +4/+6 = posición del nido,
 * +8…+0x44 = desplazamientos de los 16 flujos desde +0x48), los cuatro árboles, los mapas de tipos y DC, el nido y los tres planos en
 * `present` seguidos */
void HVQM4DecodeIpic(HVQM4SeqObj* seq, const u8* fotograma, u8* present) {
    HVQM4VideoState* st = HVQM4_VS(seq);
    u32 f = GADDR(fotograma);
    u32 datos = f + 0x48;
    u32 g = GADDR(present);
    u32 i;

    st->aot_shift = c_p8(f)[1];
    c_set_code(&st->bnum[0].buf, datos, f, 0x08);
    c_set_code(&st->bnumrun[0].buf, datos, f, 0x0C);
    c_set_code(&st->bnum[1].buf, datos, f, 0x10);
    c_set_code(&st->bnumrun[1].buf, datos, f, 0x14);
    for (i = 0; i < 3; i++) {
        c_set_code(&st->dcv[i].buf, datos, f, 0x18 + i * 0xC);
        c_set_code(&st->aot[i].buf, datos, f, 0x1C + i * 0xC);
        c_set_code(&st->fijo[i], datos, f, 0x20 + i * 0xC);
    }
    for (i = 0; i < 3; i++) c_set_code(&st->dcrun[i].buf, datos, f, 0x3C + i * 4);

    readTree(&st->bnum[0], 0, 0);
    readTree(&st->bnumrun[0], 0, 0);
    readTree(&st->dcv[0], 1, c_p8(f)[0]);
    readTree(&st->aot[0], 0, 2);
    st->dc_max = (s32)PPC_SLW(0x7F, c_p8(f)[0]);
    st->dc_min = (s32)PPC_SLW((u32)-0x80, c_p8(f)[0]);
    Ipic_BasisNumDec(st);
    IpicDcvDec(st);
    MakeNest(st, c_rd16(f + 4), c_rd16(f + 6));
    MakeNestMinMax(st);
    for (i = 0; i < 3; i++) {
        IpicPlaneDec(st, i, c_p8(g));
        g += st->planos[i].tam;
    }
}
