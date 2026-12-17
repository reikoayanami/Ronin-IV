/* RKO (20/11/26 01:23) — T8.16 (A): la lista de órdenes de la DSP de MusyX y el estado de cada voz ms a ms (audio/mx_lista.h, donde está la
 * semántica de cada orden). Fuentes: port/src/musyx/hw_dspctrl.c (salBuildCommandList, que escribe la lista y el PB; salInitDspCtrl, el
 * búfer de parche; HandleDepopVoice, salCheckVolErrorAndResetDelta, sal_setup_dspvol), port/src/musyx/synth_adsr.c (adsrHandle: la
 * envolvente por ms en unidades de muestra), el PB (port/include/musyx/mx_tipos.h) y el microcódigo (µc: dsp_import.c 2.0.3, el del DOL,
 * desensamblado con tools/musyx/dsp_dis.py; direcciones en palabras de la IRAM).
 * Del host: solo lee la foto. C99, sin memoria dinámica. */
#include "audio/mx_lista.h"

#include <string.h>

/* ---- el _PB en u16 (port/include/musyx/mx_tipos.h; 98 u16 = 196 B) ---- */
enum {
    PB_NEXT_HI = 0, PB_NEXT_LO = 1, PB_SRC_SELECT = 4, PB_COEF_SELECT = 5, PB_MIXER_CTRL = 6, PB_STATE = 7, PB_LOOP_TYPE = 8,
    PB_MIX = 9,              /* vL, vDeltaL, vR, vDeltaR, vAuxAL, …, vAuxAS, vDeltaAuxAS (18) */
    PB_ITD = 27,             /* flag, bufferHi, bufferLo, shiftL, shiftR, targetShiftL, targetShiftR */
    PB_UPD_NUM = 34,         /* updNum[5] */
    PB_UPD_DATA_HI = 39, PB_UPD_DATA_LO = 40,
    PB_DPOP = 41,            /* 9 */
    PB_VE_VOL = 50, PB_VE_DELTA = 51,
    PB_FIR = 52,
    PB_LOOP_FLAG = 55, PB_FORMAT = 56, PB_LOOP_HI = 57, PB_LOOP_LO = 58, PB_END_HI = 59, PB_END_LO = 60, PB_CUR_HI = 61, PB_CUR_LO = 62,
    PB_COEF = 63,            /* a[8][2] */
    PB_GAIN = 79, PB_PS = 80, PB_YN1 = 81, PB_YN2 = 82,
    PB_RATIO_HI = 83, PB_RATIO_LO = 84, PB_FRAC = 85, PB_LAST = 86,
    PB_LOOP_PS = 90, PB_LOOP_YN1 = 91, PB_LOOP_YN2 = 92,
    PB_LPF_FLAG = 93, PB_LPF_YN1 = 94, PB_LPF_A0 = 95, PB_LPF_B0 = 96,
    PB_STREAM_LOOP_CNT = 97,
};

/* el volumen v y su delta de cada bus en _PBMIX (orden MXL_BUS_*: L R S AL AR AS BL BR BS) */
static const uint8_t k_bus_vol[MXL_BUSES] = {9, 11, 23, 13, 15, 25, 17, 19, 21};
/* el bit de mixerCtrl que manda el bus a su salida, y el de su rampa (salBuildCommandList: |= 3 / 0xB, 4 / 0xC, 0x30 / 0x70, 0x80 /
 * 0x180, 0x600 / 0xE00, 0x1000 / 0x3000) */
static const uint16_t k_bus_on[MXL_BUSES] = {0x1, 0x2, 0x4, 0x10, 0x20, 0x80, 0x200, 0x400, 0x1000};
static const uint16_t k_bus_rampa[MXL_BUSES] = {0x8, 0x8, 0x8, 0x40, 0x40, 0x100, 0x800, 0x800, 0x2000};

/* DSPvoice en la RAM de consola: 248 B (GMEM_ASSERT_SIZE en hw_dolphin.c); changed[0] en +36 (pb, patchData, itdBuffer, next, prev,
 * nextAlien, mesgCallBackUserValue, prio, currentAddr: 9 u32) */
#define DSPV_BYTES   248u
#define DSPV_CHANGED 36u
#define DSPV_STATE   240u   /* RKO (20/11/26 01:55) — T8.16 (R): DSPvoice.state (u8; 0 inactiva, 1 arrancando, 2 sonando) */

#define ORDENES_MAX 4096u   /* tope de órdenes leídas (la lista de 1024 u16 no da para más) */

static uint16_t be16(const uint8_t* p) { return (uint16_t)((uint16_t)p[0] << 8 | p[1]); }
static uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

/* lo que hace falta de la foto para leerla */
typedef struct Lector {
    const DspFoto* f;
    int lista, voces, spb[MXL_ESTUDIOS];
    int pb[MXL_VOCES];        /* trozo del PB de cada voz (-1) */
    int parche[MXL_VOCES];    /* trozo de parche de cada voz (-1) */
} Lector;

/* el u16 de consola en «dir» si está dentro del trozo k */
static int trozo_u16(const Lector* L, int k, uint32_t dir, uint16_t* v) {
    const DspColaTrozo* t;
    if (k < 0) return 0;
    t = &L->f->trozo[k];
    if (dir < t->dir || dir + 2u > t->dir + t->bytes || ((dir - t->dir) & 1u)) return 0;
    *v = be16(L->f->datos + t->off + (dir - t->dir));
    return 1;
}

/* la voz cuyo PB está en «dir» (-1 si no está en la foto) */
static int voz_de_pb(const Lector* L, uint32_t dir) {
    uint32_t i;
    for (i = 0; i < MXL_VOCES; i++)
        if (L->pb[i] >= 0 && L->f->trozo[L->pb[i]].dir == dir) return (int)i;
    return -1;
}

static void leer_pb(const Lector* L, int v, uint16_t* pb) {
    const DspColaTrozo* t = &L->f->trozo[L->pb[v]];
    uint32_t i;
    for (i = 0; i < MXL_PB_U16; i++) pb[i] = be16(L->f->datos + t->off + i * 2u);
}

/* changed[0] de la voz v (0 si la foto no trae dspVoice) */
static uint32_t changed0(const Lector* L, int v) {
    const DspColaTrozo* t;
    if (L->voces < 0) return 0;
    t = &L->f->trozo[L->voces];
    if ((uint32_t)(v + 1) * DSPV_BYTES > t->bytes) return 0;
    return be32(L->f->datos + t->off + (uint32_t)v * DSPV_BYTES + DSPV_CHANGED);
}

/* RKO (20/11/26 01:55) — T8.16 (R): DSPvoice.state de la voz v en la foto (después de salBuildCommandList); -1 si la foto no trae dspVoice */
static int estado_dspvoice(const Lector* L, int v) {
    const DspColaTrozo* t;
    if (L->voces < 0) return -1;
    t = &L->f->trozo[L->voces];
    if ((uint32_t)(v + 1) * DSPV_BYTES > t->bytes) return -1;
    return L->f->datos[t->off + (uint32_t)v * DSPV_BYTES + DSPV_STATE];
}

static int preparar(Lector* L, const DspFoto* f) {
    uint32_t i;
    memset(L, 0, sizeof *L);
    L->f = f;
    L->lista = L->voces = -1;
    for (i = 0; i < MXL_ESTUDIOS; i++) L->spb[i] = -1;
    for (i = 0; i < MXL_VOCES; i++) L->pb[i] = L->parche[i] = -1;
    for (i = 0; i < f->n_trozos && i < DSP_COLA_TROZOS; i++) {
        const DspColaTrozo* t = &f->trozo[i];
        if (t->off + t->bytes > DSP_COLA_DATOS || t->off + t->bytes > f->bytes) continue;   /* no está entero en la foto */
        switch (t->tipo) {
        case DSP_TROZO_LISTA: if (L->lista < 0) L->lista = (int)i; break;
        case DSP_TROZO_PB: if (t->indice < MXL_VOCES && t->bytes == MXL_PB_U16 * 2u) L->pb[t->indice] = (int)i; break;
        case DSP_TROZO_SPB: if (t->indice < MXL_ESTUDIOS && t->bytes == MXL_SPB_U16 * 2u) L->spb[t->indice] = (int)i; break;
        case DSP_TROZO_VOCES: if (L->voces < 0 && t->bytes % DSPV_BYTES == 0) L->voces = (int)i; break;
        case DSP_TROZO_PARCHE: if (t->indice < MXL_VOCES) L->parche[t->indice] = (int)i; break;
        default: break;
        }
    }
    return L->lista >= 0 ? 0 : -1;
}

const char* mxl_nombre_orden(uint16_t o) {
    switch (o) {
    case 0: return "SETUP";
    case 1: return "DL_AND_VOL_MIX";
    case 2: return "PB_ADDR";
    case 3: return "PROCESS";
    case 4: return "MIX_AUXA";
    case 5: return "MIX_AUXB";
    case 6: return "UPLOAD_LRS";
    case 9: return "MIX_AUXB_NOWRITE";
    case 13: return "MORE";
    case 14: return "OUTPUT";
    case 15: return "END";
    case 16: return "MIX_AUXB_LR";
    case 17: return "SET_OPPOSITE_LR";
    case 18: return "COMPRESSOR";
    default: return "?";
    }
}

void mxl_iniciar(MxlEstado* e) { memset(e, 0, sizeof *e); }

/* ---- la copia de la DSP: qué escribe la CPU en una voz que ya suena (ver mx_lista.h) ---- */
/* campos que la DSP nunca devuelve (los escribe solo la CPU): se toman siempre de la foto. El resto (state, los v* de _PBMIX, itd.shift,
 * dpop, la dirección actual, ps/yn1/yn2, src.frac/last_samples, lpf.yn1, streamLoopCnt) y los que también cambian las órdenes de
 * actualización (src.ratio) son del lado de la DSP. */
static int campo_de_cpu(uint32_t i) {
    if (i <= PB_MIXER_CTRL || i == PB_LOOP_TYPE) return 1;                     /* next, curr, srcSelect, coefSelect, mixerCtrl, loopType */
    if (i >= PB_MIX && i < PB_ITD) return ((i - PB_MIX) & 1u) != 0;            /* los vDelta* (salBuildCommandList los escribe en cada tic) */
    if (i >= PB_ITD && i < PB_UPD_NUM) return i != PB_ITD + 3 && i != PB_ITD + 4;   /* itd menos shiftL/R */
    if (i >= PB_UPD_NUM && i < PB_DPOP) return 1;                              /* update */
    if (i == PB_VE_VOL || i == PB_VE_DELTA) return 1;                          /* adsrHandle en block_186, en cada tic */
    if (i >= PB_FIR && i < PB_CUR_HI) return 1;                                /* fir, loopFlag, format, loop y end */
    if (i >= PB_COEF && i <= PB_GAIN) return 1;                                /* coeficientes y ganancia */
    if (i >= PB_LOOP_PS && i <= PB_LOOP_YN2) return 1;                         /* contexto del bucle */
    if (i == PB_LPF_FLAG || i == PB_LPF_A0 || i == PB_LPF_B0) return 1;
    return 0;
}

static void fuente_de_pb(MxlFuente* s, const uint16_t* pb) {
    uint32_t i;
    s->formato = (uint8_t)pb[PB_FORMAT];
    s->bucle = (uint8_t)pb[PB_LOOP_FLAG];
    s->loop_type = (uint8_t)pb[PB_LOOP_TYPE];
    s->ps = (uint8_t)pb[PB_PS];
    s->dir_actual = (uint32_t)pb[PB_CUR_HI] << 16 | pb[PB_CUR_LO];
    s->dir_bucle = (uint32_t)pb[PB_LOOP_HI] << 16 | pb[PB_LOOP_LO];
    s->dir_fin = (uint32_t)pb[PB_END_HI] << 16 | pb[PB_END_LO];
    for (i = 0; i < 16; i++) s->coef[i] = (int16_t)pb[PB_COEF + i];
    s->ganancia = pb[PB_GAIN];
    s->yn1 = (int16_t)pb[PB_YN1];
    s->yn2 = (int16_t)pb[PB_YN2];
    s->loop_ps = (uint8_t)pb[PB_LOOP_PS];
    s->loop_yn1 = (int16_t)pb[PB_LOOP_YN1];
    s->loop_yn2 = (int16_t)pb[PB_LOOP_YN2];
    s->frac = pb[PB_FRAC];
    for (i = 0; i < 4; i++) s->ult[i] = (int16_t)pb[PB_LAST + i];
}

/* las 5 subtramas de una voz conocida sobre la copia de la DSP «pb» (que avanza); los parches de la foto */
static void subtramas(const Lector* L, int v, uint16_t* pb, MxlVoz* z, uint32_t* err) {
    uint32_t s, b, k, dir_parche = (uint32_t)pb[PB_UPD_DATA_HI] << 16 | pb[PB_UPD_DATA_LO], leidos = 0;
    int sono = 0;

    z->ms_parada = MXL_MS;
    for (s = 0; s < MXL_MS; s++) {
        MxlVozMs* m = &z->ms[s];
        uint32_t n = pb[PB_UPD_NUM + s];
        /* 1. las órdenes de actualización de la subtrama: pares (desplazamiento, valor) seguidos desde update.data */
        for (k = 0; k < n; k++, leidos++) {
            uint16_t off, val;
            if (!trozo_u16(L, L->parche[v], dir_parche + leidos * 4u, &off) ||
                !trozo_u16(L, L->parche[v], dir_parche + leidos * 4u + 2u, &val) || off >= MXL_PB_U16) {
                *err |= MXL_ERR_PARCHE;
                continue;
            }
            pb[off] = val;
            if (z->n_parches < 255) z->n_parches++;
        }
        /* 2. lo que suena en la subtrama */
        m->suena = pb[PB_STATE] == 1;
        m->src_select = (uint8_t)pb[PB_SRC_SELECT];
        m->coef_select = (uint8_t)pb[PB_COEF_SELECT];
        m->lpf_on = pb[PB_LPF_FLAG] == 1;
        m->lpf_a0 = pb[PB_LPF_A0];
        m->lpf_b0 = pb[PB_LPF_B0];
        m->mixer_ctrl = pb[PB_MIXER_CTRL];
        m->ratio = (uint32_t)pb[PB_RATIO_HI] << 16 | pb[PB_RATIO_LO];
        m->buses = 0;
        for (b = 0; b < MXL_BUSES; b++) {
            m->vol[b].v0 = pb[k_bus_vol[b]];
            m->vol[b].delta = (m->mixer_ctrl & k_bus_rampa[b]) ? (int16_t)pb[k_bus_vol[b] + 1] : 0;
            if (m->mixer_ctrl & k_bus_on[b]) m->buses |= (uint16_t)(1u << b);
        }
        m->env.v0 = pb[PB_VE_VOL];
        m->env.delta = (int16_t)pb[PB_VE_DELTA];
        if (m->suena) sono = 1;
        else if (sono && z->ms_parada == MXL_MS) z->ms_parada = (uint8_t)s;
        /* 3. lo que la DSP devuelve al acabar la subtrama. La envolvente: µc 0x31E-0x34F (32 valores e0 + k·delta, k = 0..31, en SET16: 16 bits
         * con vuelta; devuelve e0 + 32·delta), y solo si state == 1 (0x310: con state != 1 salta a 0x40E). Los volúmenes los rampa la ROM
         * (0x8282, rampa; 0x80E7/0x81F9 sin ella) sobre los v* del PB, que vuelve entero a la RAM al acabar el tic (0x446): no se usa la
         * ROM (decisión 9); v0 + k·delta y la vuelta de 16 bits, como la envolvente (a contrastar con Dolphin en T8.18). */
        if (m->suena) {
            for (b = 0; b < MXL_BUSES; b++)
                if (m->vol[b].delta) pb[k_bus_vol[b]] = (uint16_t)(m->vol[b].v0 + MXL_MUESTRAS_MS * (uint32_t)(int32_t)m->vol[b].delta);
            pb[PB_VE_VOL] = (uint16_t)(m->env.v0 + MXL_MUESTRAS_MS * (uint32_t)(int32_t)m->env.delta);
            /* RKO (20/11/26 01:31) — T8.16 (A): el ITD (µc 0x3CC-0x404): con itd.flag, shiftL/R se acercan 1 por subtrama a su objetivo */
            if (pb[PB_ITD]) {
                for (b = 3; b <= 4; b++) {
                    int16_t sh = (int16_t)pb[PB_ITD + b], ob = (int16_t)pb[PB_ITD + b + 2];
                    if (sh > ob) sh--;
                    else if (sh < ob) sh++;
                    pb[PB_ITD + b] = (uint16_t)sh;
                }
            }
        }
    }
}

/* una voz que aparece en una cadena */
static void voz_en_cadena(MxlEstado* e, const Lector* L, int v, int salto, MxlVoz* z, uint32_t* err) {
    uint16_t cpu[MXL_PB_U16], dsp[MXL_PB_U16];
    uint32_t c0 = changed0(L, v), i;
    int arranca, conocida;

    leer_pb(L, v, cpu);
    if (c0 & 0x20u) arranca = 1;                         /* re-arranque en el mismo hueco (corte 0x20) */
    else if (salto) arranca = 0;                         /* sin la foto anterior no se sabe */
    else if (e->desactivada[v]) arranca = 1;             /* RKO (20/11/26 01:55) — T8.16 (R): desactivada en el tic anterior y otra vez en la cadena */
    else arranca = !e->en_cadena[v];                     /* no estaba en la cadena: acaba de arrancar */
    conocida = arranca || (!salto && e->conocida[v]);   /* tras una foto perdida no se sabe dónde va: muda hasta que re-arranque */

    z->indice = (uint8_t)v;
    z->pb_dir = L->f->trozo[L->pb[v]].dir;
    z->en_cadena = 1;
    z->arranca = (uint8_t)arranca;
    z->corta = (uint8_t)(e->sonando[v] && (arranca || salto));
    if (!conocida) {
        z->muda = 1;
        z->ms_parada = MXL_MS;
        fuente_de_pb(&z->fuente, cpu);
        memcpy(z->pb, cpu, sizeof cpu);
        e->conocida[v] = 0;
        e->sonando[v] = 0;
        e->desactivada[v] = estado_dspvoice(L, v) == 0; /* RKO (20/11/26 01:55) — T8.16 (R) */
        memcpy(e->pb_cpu[v], cpu, sizeof cpu);
        return;
    }
    if (arranca) {
        memcpy(dsp, cpu, sizeof cpu);                    /* la CPU escribió el PB entero */
        z->lpf_reset = 1;
        /* la subtrama de arranque: la del primer «state = 1» de las actualizaciones (singleOffset); 0 si ya sale sonando */
        z->ms_arranque = 0;
        if (cpu[PB_STATE] != 1)
            for (i = 0; i < MXL_MS; i++)
                if (cpu[PB_UPD_NUM + i]) { z->ms_arranque = (uint8_t)i; break; }
    } else {
        memcpy(dsp, e->pb[v], sizeof dsp);
        for (i = 0; i < MXL_PB_U16; i++)
            if (campo_de_cpu(i)) dsp[i] = cpu[i];
        /* los v* de _PBMIX: la CPU solo los escribe al arrancar o a 0 en salCheckVolErrorAndResetDelta → si cambian en la foto */
        for (i = 0; i < MXL_BUSES; i++)
            if (cpu[k_bus_vol[i]] != e->pb_cpu[v][k_bus_vol[i]]) dsp[k_bus_vol[i]] = cpu[k_bus_vol[i]];
        /* src.ratio: block_186 lo escribe con changed[mix_start] & 8 (mix_start = 0 en una voz que ya suena) */
        if (c0 & 0x8u) { dsp[PB_RATIO_HI] = cpu[PB_RATIO_HI]; dsp[PB_RATIO_LO] = cpu[PB_RATIO_LO]; }
        /* lpf.yn1 a 0 con changed[0] & 0x400 */
        if (c0 & 0x400u) { dsp[PB_LPF_YN1] = 0; z->lpf_reset = 1; }
    }
    if (L->voces < 0) *err |= MXL_ERR_VOCES;
    if (cpu[PB_UPD_NUM] | cpu[PB_UPD_NUM + 1] | cpu[PB_UPD_NUM + 2] | cpu[PB_UPD_NUM + 3] | cpu[PB_UPD_NUM + 4])
        if (L->parche[v] < 0) *err |= MXL_ERR_PARCHE;
    memcpy(z->pb, dsp, sizeof dsp);
    fuente_de_pb(&z->fuente, dsp);
    subtramas(L, v, dsp, z, err);
    memcpy(e->pb[v], dsp, sizeof dsp);
    memcpy(e->pb_cpu[v], cpu, sizeof cpu);
    e->conocida[v] = 1;
    e->sonando[v] = dsp[PB_STATE] == 1;
    e->desactivada[v] = estado_dspvoice(L, v) == 0; /* RKO (20/11/26 01:55) — T8.16 (R) */
}

int mxl_tic(MxlEstado* e, const DspFoto* f, MxlTic* t) {
    Lector L;
    uint32_t pc, o, n_ord = 0, i, err = 0;
    uint8_t vista[MXL_VOCES], cadena_ahora[MXL_VOCES];
    int est = -1, salto, fin = 0;

    memset(t, 0, sizeof *t);
    t->numero = f->numero;
    t->tiempo = f->tiempo;
    if (preparar(&L, f) != 0) {
        t->errores = MXL_ERR_ORDEN;
        return -1;
    }
    if (f->recortada) err |= MXL_ERR_RECORTADA;
    salto = f->numero != e->ultimo + 1;
    if (salto) err |= MXL_ERR_SALTO;
    memset(vista, 0, sizeof vista);
    memset(cadena_ahora, 0, sizeof cadena_ahora);

    pc = f->lista;
    while (!fin) {
        uint16_t w[5];
        uint32_t nw;
        if (n_ord++ >= ORDENES_MAX || !trozo_u16(&L, L.lista, pc, &w[0])) { err |= MXL_ERR_ORDEN; break; }
        o = w[0];
        switch (o) {
        case 3: case 15: nw = 1; break;
        case 0: case 2: case 6: case 9: case 13: case 17: nw = 3; break;
        case 4: case 5: case 14: case 16: case 18: nw = 5; break;
        case 1: nw = 6; break;
        default: nw = 0; break;
        }
        if (nw == 0) { err |= MXL_ERR_ORDEN; break; }
        for (i = 1; i < nw && i < 5; i++)
            if (!trozo_u16(&L, L.lista, pc + i * 2u, &w[i])) { err |= MXL_ERR_ORDEN; fin = 1; }
        if (fin) break;
        if (t->n_ordenes < 255) t->n_ordenes++;
        switch (o) {
        case 0: {   /* SETUP: el estudio es el del SPB con esa dirección */
            uint32_t d = (uint32_t)w[1] << 16 | w[2], s;
            est = -1;
            for (s = 0; s < MXL_ESTUDIOS; s++)
                if (L.spb[s] >= 0 && f->trozo[L.spb[s]].dir == d) { est = (int)s; break; }
            if (est < 0) {   /* sin su SPB en la foto: el primer hueco libre (sin depop) */
                for (s = 0; s < MXL_ESTUDIOS && t->estudio[s].activo; s++) {}
                est = s < MXL_ESTUDIOS ? (int)s : (int)MXL_ESTUDIOS - 1;
            } else {
                const uint8_t* p = f->datos + f->trozo[L.spb[est]].off;
                uint32_t b;
                for (b = 0; b < MXL_BUSES; b++) {
                    t->estudio[est].depop_inicio[b] = (int32_t)be32(p + b * 6u);
                    t->estudio[est].depop_delta[b] = (int16_t)be16(p + b * 6u + 4u);
                }
            }
            if (!t->estudio[est].activo) t->n_estudios++;
            t->estudio[est].activo = 1;
            t->estudio[est].spb_dir = d;
        } break;
        case 1:
            if (est >= 0) {
                MxlEstudio* S = &t->estudio[est];
                if (S->n_entradas < 4) {
                    S->entrada[S->n_entradas].dir = (uint32_t)w[1] << 16 | w[2];
                    trozo_u16(&L, L.lista, pc + 6u, &S->entrada[S->n_entradas].vol);
                    trozo_u16(&L, L.lista, pc + 8u, &S->entrada[S->n_entradas].vol_a);
                    trozo_u16(&L, L.lista, pc + 10u, &S->entrada[S->n_entradas].vol_b);
                }
                S->n_entradas++;
            }
            break;
        case 2: {   /* PB_ADDR: la cadena */
            uint32_t d = (uint32_t)w[1] << 16 | w[2];
            uint32_t pasos = 0;
            while (d != 0 && est >= 0) {
                int v = voz_de_pb(&L, d);
                uint16_t hi, lo;
                if (v < 0 || vista[v] || ++pasos > MXL_VOCES || t->n_voces >= MXL_VOCES) { err |= MXL_ERR_PB; break; }
                vista[v] = 1;
                cadena_ahora[v] = 1;
                t->estudio[est].voces[t->estudio[est].n_voces++] = t->n_voces;
                t->voz[t->n_voces].estudio = (uint8_t)est;
                voz_en_cadena(e, &L, v, salto, &t->voz[t->n_voces], &err);
                t->n_voces++;
                e->estudio[v] = (uint8_t)est;
                e->pb_dir[v] = f->trozo[L.pb[v]].dir;
                hi = be16(f->datos + f->trozo[L.pb[v]].off + PB_NEXT_HI * 2u);
                lo = be16(f->datos + f->trozo[L.pb[v]].off + PB_NEXT_LO * 2u);
                d = (uint32_t)hi << 16 | lo;
            }
        } break;
        case 3: break;   /* PROCESS: la mezcla es de B */
        case 4:
            if (est >= 0) {
                t->estudio[est].aux_a = 1;
                t->estudio[est].aux_a_esc = (uint32_t)w[1] << 16 | w[2];
                t->estudio[est].aux_a_lee = (uint32_t)w[3] << 16 | w[4];
            }
            break;
        case 5: case 16:
            if (est >= 0) {
                t->estudio[est].aux_b = 1;
                t->estudio[est].dpl2 = o == 16;
                t->estudio[est].aux_b_esc = (uint32_t)w[1] << 16 | w[2];
                t->estudio[est].aux_b_lee = (uint32_t)w[3] << 16 | w[4];
            }
            break;
        case 6: if (est >= 0) t->estudio[est].main_dir = (uint32_t)w[1] << 16 | w[2]; break;
        case 17: t->surround_dir = (uint32_t)w[1] << 16 | w[2]; break;
        case 9: {   /* el maestro: el estudio cuyo principal es ese */
            uint32_t d = (uint32_t)w[1] << 16 | w[2], s;
            for (s = 0; s < MXL_ESTUDIOS; s++)
                if (t->estudio[s].activo && t->estudio[s].main_dir == d) t->estudio[s].maestro = 1;
        } break;
        case 18: t->compresor = 1; break;
        case 13: pc = ((uint32_t)w[1] << 16 | w[2]) - nw * 2u; break;   /* MORE: sigue allí */
        case 14:
            t->surround_dir = (uint32_t)w[1] << 16 | w[2];
            t->salida_dir = (uint32_t)w[3] << 16 | w[4];
            break;
        case 15: fin = 2; break;
        default: break;
        }
        pc += nw * 2u;
    }
    if (fin != 2) err |= MXL_ERR_SIN_FIN;

    /* las que sonaban y ya no están en ninguna cadena: cortadas al principio del tic */
    for (i = 0; i < MXL_VOCES; i++) {
        if (cadena_ahora[i]) continue;
        if (e->en_cadena[i] && e->sonando[i] && t->n_voces < MXL_VOCES) {
            MxlVoz* z = &t->voz[t->n_voces++];
            z->indice = (uint8_t)i;
            z->estudio = e->estudio[i];
            z->corta = 1;
            z->ms_parada = MXL_MS;
            z->pb_dir = e->pb_dir[i];
            memcpy(z->pb, e->pb[i], sizeof z->pb);
            fuente_de_pb(&z->fuente, e->pb[i]);
        }
        e->sonando[i] = 0;
        e->conocida[i] = 0;
        e->desactivada[i] = 0;
    }
    memcpy(e->en_cadena, cadena_ahora, sizeof cadena_ahora);
    e->ultimo = f->numero;
    t->errores = err;
    return 0;
}
