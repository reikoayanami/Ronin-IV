/* RKO (20/11/26 07:05) — T8.17 (A): los auxiliares de MusyX en el host (audio/mx_aux.h: el camino de la consola, el estado y la aritmética).
 * La reverb HI es la de port/src/musyx/reverb.c (desde el asm de GNT4) y el eco la de port/src/musyx/delay_fx.c (de libs/musyx, AxioDL, MIT,
 * comprobado contra el asm), con la misma aritmética, en el mismo orden, sobre la memoria del host. C99, sin estado global. */
#include "audio/mx_aux.h"

#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/* ---- la coma flotante de Gekko con FPSCR.NI = 1 (la de guest/ppcfp.h con operandos float, sin depender del FTZ del host ni de la fma de la
 * libm): el producto de dos float cabe exacto en doble y la suma o el producto en doble y un redondeo a simple dan la operación en simple
 * (53 >= 2·24 + 2) ---- */
static inline uint64_t ax_bits(double d) { uint64_t u; memcpy(&u, &d, 8); return u; }
static inline double ax_dbl(uint64_t u) { double d; memcpy(&d, &u, 8); return d; }
static inline double ax_quiet(double d) { return ax_dbl(ax_bits(d) | 0x0008000000000000ull); }
#define AX_NAN 0x7FF8000000000000ull

/* redondeo a simple con NI: lo que antes de redondear no llega a 2^-126 es ±0 (ForceSingle) */
static inline float ax_single(double d) {
    if (isnan(d)) return (float)d;
    if ((ax_bits(d) & ~0x8000000000000000ull) < 0x3810000000000000ull) return signbit(d) ? -0.0f : 0.0f;
    return (float)d;
}
static inline float ax_i2f(int32_t v) { return ax_single((double)v); }
static inline double ax_nan2(double r, double a, double b) {
    if (!isnan(r)) return r;
    return isnan(a) ? ax_quiet(a) : isnan(b) ? ax_quiet(b) : ax_dbl(AX_NAN);
}
static inline float ax_fmuls(float a, float c) {
    double r = (double)a * (double)c;
    if (isnan(r)) r = isnan(a) ? ax_quiet(a) : isnan(c) ? ax_quiet(c) : ax_dbl(AX_NAN);
    return ax_single(r);
}
static inline float ax_fadds(float a, float b) { return ax_single(ax_nan2((double)a + (double)b, a, b)); }
static inline float ax_fsubs(float a, float b) { return ax_single(ax_nan2((double)a - (double)b, a, b)); }
/* a·c ± b con un solo redondeo a simple (el empate al pasar a simple se decide con el error de la suma, como ppcfp_madd_fff) */
static inline double ax_madd(float a, float c, float b, int sub) {
    double bs = sub ? -(double)b : (double)b, r = (double)a * (double)c + bs;
    uint64_t rb;
    if (isnan(r)) return isnan(a) ? ax_quiet(a) : isnan(b) ? ax_quiet(b) : isnan(c) ? ax_quiet(c) : ax_dbl(AX_NAN);
    rb = ax_bits(r);
    if ((rb & 0x1FFFFFFFull) == 0x10000000ull) {
        double ap = bs - r, bp = r + ap, da = (double)a * (double)c + ap, db = bs - bp, err = da + db;
        if (err != 0.0) r = ax_dbl((err > 0.0) == (r > 0.0) ? rb + 1 : rb - 1);
    }
    return r;
}
static inline float ax_fmadds(float a, float c, float b) { return ax_single(ax_madd(a, c, b, 0)); }
static inline float ax_fnmsubs(float a, float c, float b) {
    float r = ax_single(ax_madd(a, c, b, 1));
    return isnan(r) ? r : -r;
}
/* fctiwz: truncar con saturación (NaN y < -2^31 → 0x80000000) */
static inline int32_t ax_fctiwz(double x) {
    double t;
    if (isnan(x)) return (int32_t)0x80000000u;
    t = trunc(x);
    if (t >= 2147483648.0) return 0x7FFFFFFF;
    if (t < -2147483648.0) return (int32_t)0x80000000u;
    return (int32_t)t;
}
/* fctiw con RN: al más cercano, par en el empate (rv_fctiw de reverb.c) */
static inline int32_t ax_fctiw(double x) {
    double r, d;
    if (isnan(x)) return (int32_t)0x80000000u;
    if (x > 2147483647.0) return 0x7FFFFFFF;
    if (x < -2147483648.0) return (int32_t)0x80000000u;
    r = floor(x);
    d = x - r;
    if (d > 0.5 || (d == 0.5 && fmod(r, 2.0) != 0.0)) r += 1.0;
    return (int32_t)r;
}

/* las constantes de la reverb en el DOL (lbl_8027C518…: reverb.c) */
#define RV_CERO 0.0f
#define RV_UNO  1.0f
#define RV_MEDIO 0.5f
#define RV_03   0.3f
#define RV_06   0.6f

static inline uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static inline float bef(const uint8_t* p) { uint32_t u = be32(p); float f; memcpy(&f, &u, 4); return f; }
static inline int igualf(float a, float b) { return memcmp(&a, &b, 4) == 0; }

/* ---- la reverb HI ---- */
int mxa_reverb_foto(MxaReverb* r, const uint8_t* u, int reiniciar) {
    int32_t in[18], out[18], len[18], previo, pos[3];
    uint32_t dl[18], dp[3];
    float ap, comb[9], lvl, damp, ct;
    int i, igual = 1;

    for (i = 0; i < 18; i++) { /* AP[0..8] en 0, C[0..8] en 0xB4: 0x14 B cada una */
        const uint8_t* q = u + (i < 9 ? 0x14 * i : 0xB4 + 0x14 * (i - 9));
        in[i] = (int32_t)be32(q), out[i] = (int32_t)be32(q + 4), len[i] = (int32_t)be32(q + 8), dl[i] = be32(q + 0xC);
    }
    ap = bef(u + 0x168);
    for (i = 0; i < 9; i++) comb[i] = bef(u + 0x16C + 4 * i);
    lvl = bef(u + 0x19C), damp = bef(u + 0x1A0), previo = (int32_t)be32(u + 0x1A4), ct = bef(u + 0x1A8);
    for (i = 0; i < 3; i++) dp[i] = be32(u + 0x1AC + 4 * i), pos[i] = (int32_t)(be32(u + 0x1B8 + 4 * i) - dp[i]);
    r->desactivada = u[0x1C4];
    if (r->desactivada) return 0; /* a medio crear (UpdateSettings interrumpido): el callback no hace nada; se mira en la siguiente */
    /* que valga: longitudes en bytes múltiplos de 4 y que quepan, punteros dentro */
    for (i = 0; i < 18; i++)
        if (len[i] <= 0 || (len[i] & 3) || len[i] > (int32_t)(MXA_LINEA_MAX * 4) || in[i] < 0 || in[i] >= len[i] || (in[i] & 3) ||
            out[i] < 0 || out[i] >= len[i] || (out[i] & 3))
            return -1;
    if (previo < 0 || previo > (int32_t)MXA_PREVIO_MAX) return -1;
    if (previo != 0)
        for (i = 0; i < 3; i++)
            if (pos[i] < 0 || pos[i] >= previo * 4 || (pos[i] & 3)) return -1;
    /* ¿es el estado del host? */
    for (i = 0; i < 18 && igual; i++) igual = in[i] == r->in[i] && out[i] == r->out[i] && len[i] == r->len[i] && dl[i] == r->dir_linea[i];
    for (i = 0; i < 9 && igual; i++) igual = igualf(comb[i], r->comb[i]);
    igual = igual && igualf(ap, r->coef_ap) && igualf(lvl, r->level) && igualf(damp, r->damping) && igualf(ct, r->crosstalk) &&
            previo == r->previo;
    for (i = 0; i < 3 && igual; i++) igual = dp[i] == r->dir_previo[i] && (previo == 0 || pos[i] == r->pos_previo[i]);
    if (igual && !reiniciar) return 1;
    /* RKO (06/12/26 17:45) — T9.14 (B): la marca fija depende solo de los parámetros (longitudes, coeficientes, diafonía, retardo previo; no de
     * las direcciones ni de los punteros): si Modify los deja igual, se queda */
    {
        int mismos = r->fija && memcmp(len, r->len, sizeof len) == 0 && igualf(ap, r->coef_ap) && igualf(lvl, r->level) &&
                     igualf(damp, r->damping) && igualf(ct, r->crosstalk) && previo == r->previo;
        for (i = 0; i < 9 && mismos; i++) mismos = igualf(comb[i], r->comb[i]);
        r->fija = (uint8_t)mismos;
    }
    /* otra vez desde la foto, con las líneas a cero (ReverbHICreate: lastOutput y lpLastout a 0, las líneas a 0) */
    memcpy(r->in, in, sizeof in), memcpy(r->out, out, sizeof out), memcpy(r->len, len, sizeof len), memcpy(r->dir_linea, dl, sizeof dl);
    memcpy(r->comb, comb, sizeof comb);
    r->coef_ap = ap, r->level = lvl, r->damping = damp, r->crosstalk = ct, r->previo = previo;
    for (i = 0; i < 3; i++) r->dir_previo[i] = dp[i], r->pos_previo[i] = previo != 0 ? pos[i] : 0;
    memset(r->last, 0, sizeof r->last);
    memset(r->lp, 0, sizeof r->lp);
    memset(r->linea, 0, sizeof r->linea);
    memset(r->linea_previo, 0, sizeof r->linea_previo);
    /* RKO (06/12/26 17:35) — T9.14 (B): todo a +0 (quieta); la marca fija, arriba */
    for (i = 0; i < 18; i++) r->cero[i] = UINT32_MAX;
    for (i = 0; i < 3; i++) r->cero_previo[i] = UINT32_MAX;
    return 0;
}

/* DoCrossTalk: a[i] = a·fin + b·inicio, b[i] = a·inicio + b·fin (cada par se lee antes de escribir; aquí a y b no se solapan) */
static void rv_diafonia(int32_t* a, int32_t* b, float inicio, float fin) {
    unsigned i;
    for (i = 0; i < MXA_TIC; i++) {
        float x = ax_i2f(a[i]), y = ax_i2f(b[i]);
        a[i] = ax_fctiw(ax_fadds(ax_fmuls(x, fin), ax_fmuls(y, inicio)));
        b[i] = ax_fctiw(ax_fadds(ax_fmuls(x, inicio), ax_fmuls(y, fin)));
    }
}

#define LF(n, off) (r->linea[(n)][(uint32_t)(off) >> 2])

/* HandleReverb del canal k: C[3k..3k+2] (índices 9 + 3k…) en serie con su coeficiente, AP[3k..3k+2] de paso total, el filtro de la
 * amortiguación entre la 2.ª y la 3.ª, mezcla seco/mojado y fctiwz; el mismo orden de operaciones que reverb.c */
static void rv_canal(MxaReverb* r, int32_t* sp, unsigned k) {
    const unsigned c0 = 9 + 3 * k, a0 = 3 * k;
    float coef = r->coef_ap, damp = r->damping, lvl = r->level;
    float wet = ax_fmuls(lvl, RV_06), dry = ax_fsubs(RV_06, wet);
    float cc0 = r->comb[3 * k], cc1 = r->comb[3 * k + 1], cc2 = r->comb[3 * k + 2], lp = r->lp[k];
    int32_t pdt = r->previo, pend = (pdt - 1) * 4, pp = r->pos_previo[k];
    int32_t in0 = r->in[c0], out0 = r->out[c0], in1 = r->in[c0 + 1], out1 = r->out[c0 + 1], in2 = r->in[c0 + 2], out2 = r->out[c0 + 2];
    int32_t len0 = r->len[c0], len1 = r->len[c0 + 1], len2 = r->len[c0 + 2];
    float last0 = r->last[c0], last1 = r->last[c0 + 1], last2 = r->last[c0 + 2];
    int32_t ain0 = r->in[a0], aout0 = r->out[a0], ain1 = r->in[a0 + 1], aout1 = r->out[a0 + 1], ain2 = r->in[a0 + 2], aout2 = r->out[a0 + 2];
    int32_t alen0 = r->len[a0], alen1 = r->len[a0 + 1], alen2 = r->len[a0 + 2];
    float alast0 = r->last[a0], alast1 = r->last[a0 + 1], alast2 = r->last[a0 + 2];
    unsigned i;

    for (i = 0; i < MXA_TIC; i++) {
        float x = ax_i2f(sp[i]), in = x, t, s8, s9;

        if (pdt != 0) { /* el retardo previo: sale lo que había y entra la muestra; vuelve al principio al llegar a (pdt − 1)·4 */
            pp += 4;
            in = r->linea_previo[k][(pp - 4) >> 2];
            r->linea_previo[k][(pp - 4) >> 2] = x;
            if (pp == pend || pp >= pdt * 4) pp = 0; /* (el segundo, solo con pdt = 1, que en la consola se saldría del búfer) */
        }
        s8 = ax_fmadds(cc0, last0, in);
        s9 = ax_fmadds(cc1, last1, in);
        LF(c0, in0) = s8;
        in0 += 4;
        LF(c0 + 1, in1) = s9;
        t = LF(c0, out0);
        out0 += 4;
        last1 = LF(c0 + 1, out1);
        in1 += 4;
        out1 += 4;
        last0 = t;
        t = ax_fadds(t, last1);
        if (in0 == len0) in0 = 0;
        s8 = ax_fmadds(cc2, last2, in);
        if (out0 == len0) out0 = 0;
        LF(c0 + 2, in2) = s8;
        in2 += 4;
        if (in1 == len1) in1 = 0;
        last2 = LF(c0 + 2, out2);
        out2 += 4;
        if (out1 == len1) out1 = 0;
        t = ax_fadds(t, last2);
        s9 = ax_fmadds(coef, alast0, t);
        if (in2 == len2) in2 = 0;
        if (out2 == len2) out2 = 0;
        LF(a0, ain0) = s9;
        t = ax_fnmsubs(coef, s9, alast0);
        ain0 += 4;
        alast0 = LF(a0, aout0);
        aout0 += 4;
        s8 = ax_fmadds(coef, alast1, t);
        if (ain0 == alen0) ain0 = 0;
        LF(a0 + 1, ain1) = s8;
        t = ax_fnmsubs(coef, s8, alast1);
        ain1 += 4;
        if (aout0 == alen0) aout0 = 0;
        alast1 = LF(a0 + 1, aout1);
        t = ax_fmuls(t, RV_03);
        aout1 += 4;
        t = ax_fmadds(damp, lp, t);
        if (ain1 == alen1) ain1 = 0;
        s9 = ax_fmadds(coef, alast2, t);
        lp = t;
        if (aout1 == alen1) aout1 = 0;
        LF(a0 + 2, ain2) = s9;
        t = ax_fnmsubs(coef, s9, alast2);
        s8 = ax_fmuls(dry, x);
        alast2 = LF(a0 + 2, aout2);
        ain2 += 4;
        aout2 += 4;
        t = ax_fmadds(wet, t, s8);
        if (ain2 == alen2) ain2 = 0;
        if (aout2 == alen2) aout2 = 0;
        sp[i] = ax_fctiwz(t);
    }
    r->in[c0] = in0, r->out[c0] = out0, r->in[c0 + 1] = in1, r->out[c0 + 1] = out1, r->in[c0 + 2] = in2, r->out[c0 + 2] = out2;
    r->last[c0] = last0, r->last[c0 + 1] = last1, r->last[c0 + 2] = last2;
    r->in[a0] = ain0, r->out[a0] = aout0, r->in[a0 + 1] = ain1, r->out[a0 + 1] = aout1, r->in[a0 + 2] = ain2, r->out[a0 + 2] = aout2;
    r->last[a0] = alast0, r->last[a0 + 1] = alast1, r->last[a0 + 2] = alast2;
    r->lp[k] = lp;
    r->pos_previo[k] = pp;
}

/* ReverbHICallback: la diafonía (si no es 0, también con NaN) con inicio 0,5·diafonía y fin 1 − inicio en L/R, y la reverb de cada canal */
void mxa_reverb_tic(MxaReverb* r, int32_t* l, int32_t* rr, int32_t* s) {
    if (r->desactivada) return;
    if (RV_CERO != r->crosstalk) {
        float ini = ax_fmuls(RV_MEDIO, r->crosstalk);
        rv_diafonia(l, rr, ini, ax_fsubs(RV_UNO, ini));
    }
    rv_canal(r, l, 0);
    rv_canal(r, rr, 1);
    rv_canal(r, s, 2);
}

/* ---- el eco ---- */
int mxa_eco_foto(MxaEco* e, const uint8_t* u, int reiniciar) {
    uint32_t tam[3], pos[3], fb[3], sal[3], dir[3];
    int i, igual = 1;

    for (i = 0; i < 3; i++) {
        tam[i] = be32(u + 4 * i), pos[i] = be32(u + 0xC + 4 * i), fb[i] = be32(u + 0x18 + 4 * i), sal[i] = be32(u + 0x24 + 4 * i);
        dir[i] = be32(u + 0x30 + 4 * i);
        if (tam[i] == 0 || tam[i] > MXA_ECO_BLOQUES || pos[i] >= tam[i]) return -1;
    }
    for (i = 0; i < 3 && igual; i++)
        igual = tam[i] == e->tam[i] && pos[i] == e->pos[i] && fb[i] == e->fb[i] && sal[i] == e->salida[i] && dir[i] == e->dir[i];
    if (igual && !reiniciar) return 1;
    memcpy(e->tam, tam, sizeof tam), memcpy(e->pos, pos, sizeof pos), memcpy(e->fb, fb, sizeof fb), memcpy(e->salida, sal, sizeof sal);
    memcpy(e->dir, dir, sizeof dir);
    memset(e->buf, 0, sizeof e->buf); /* sndAuxCallbackUpdateSettingsDelay: los búferes a 0 */
    for (i = 0; i < 3; i++) e->cero[i] = UINT32_MAX; /* RKO (06/12/26 17:35) — T9.14 (B): todo a 0 (quieto) */
    return 0;
}

/* (s32)((u32)a·b) >> 7 aritmético (mullw + srawi) */
static inline int32_t eco_mul7(int32_t a, uint32_t b) { return mxv_asr((int32_t)((uint32_t)a * b), 7); }

/* sndAuxCallbackDelay: por canal, un anillo de tam bloques de 160; sale lo de hace tam tics (por output) y entra la muestra más lo que
 * salía (por feedback) */
void mxa_eco_tic(MxaEco* e, int32_t* left, int32_t* right, int32_t* sur) {
    int32_t* lb = e->buf[0] + e->pos[0] * MXA_TIC;
    int32_t* rb = e->buf[1] + e->pos[1] * MXA_TIC;
    int32_t* sb = e->buf[2] + e->pos[2] * MXA_TIC;
    unsigned i;

    for (i = 0; i < MXA_TIC; i++) {
        int32_t l = lb[i], r = rb[i], s = sb[i];

        lb[i] = (int32_t)((uint32_t)eco_mul7(l, e->fb[0]) + (uint32_t)left[i]);
        rb[i] = (int32_t)((uint32_t)eco_mul7(r, e->fb[1]) + (uint32_t)right[i]);
        sb[i] = (int32_t)((uint32_t)eco_mul7(s, e->fb[2]) + (uint32_t)sur[i]);
        left[i] = eco_mul7(l, e->salida[0]);
        right[i] = eco_mul7(r, e->salida[1]);
        sur[i] = eco_mul7(s, e->salida[2]);
    }
    for (i = 0; i < 3; i++) e->pos[i] = (e->pos[i] + 1) % e->tam[i];
}

/* ---- RKO (06/12/26 17:35) — T9.14 (B): el salto (mx_aux.h) ---- */
static inline uint32_t suma_sat(uint32_t a, uint32_t b) { return a > UINT32_MAX - b ? UINT32_MAX : a + b; }

/* los 3 × 160 s32 de un búfer de auxiliar, todos a 0 */
static int buf_cero(const int32_t (*buf)[MXA_TIC]) {
    uint32_t o = 0;
    unsigned c, i;
    for (c = 0; c < 3; c++)
        for (i = 0; i < MXA_TIC; i++) o |= (uint32_t)buf[c][i];
    return o == 0;
}

/* los mutantes 4 y 5 (mx_aux.h): «a cero» = |v| < umbral (la cola SIN llegar a +0); 0 = de verdad (todos los bits a 0) */
static float rv_umbral(int modo) { return modo == 4 ? 1e-30f : modo == 5 ? 1.0f : 0.0f; }
static int32_t eco_umbral(int modo) { return modo == 4 ? 1 : modo == 5 ? 4 : 0; }
static int casi_cero(float v, float umbral) { return fabsf(v) < umbral; }

/* quieta: líneas, retardo previo, lastOutput y lpLastout con todos los bits a 0 (según las cuentas; lo escalar se mira) */
static int rv_quieta(const MxaReverb* r, float umbral) {
    static const float CEROS[18];
    unsigned j;
    for (j = 0; j < 18; j++)
        if (r->cero[j] < (uint32_t)r->len[j] >> 2) return 0;
    if (r->previo != 0)
        for (j = 0; j < 3; j++)
            if (r->cero_previo[j] < (uint32_t)r->previo) return 0;
    if (umbral != 0.0f) {
        for (j = 0; j < 18; j++)
            if (!casi_cero(r->last[j], umbral)) return 0;
        for (j = 0; j < 3; j++)
            if (!casi_cero(r->lp[j], umbral)) return 0;
        return 1;
    }
    return memcmp(r->last, CEROS, sizeof r->last) == 0 && memcmp(r->lp, CEROS, sizeof r->lp) == 0;
}

/* tras un tic CALCULADO (in_antes = los punteros de entrada de antes): con la entrada a 0, se miran las posiciones recién escritas de cada
 * línea (las 160 desde in_antes, o la línea entera si es más corta) y se suman a la cuenta si están todas a +0; si no, la cuenta vuelve a 0
 * (con la entrada distinta de 0 no se mira: a 0 directamente, que es lo prudente) */
static void rv_cuenta(MxaReverb* r, const int32_t* in_antes, int entrada_cero, float umbral) {
    static const float CEROS[21];
    unsigned j, k;
    /* RKO (06/12/26 17:55) — T9.14 (B): para no pagar el recorrido en toda la cola: si lastOutput/lpLastout (lo último leído de cada línea y el
     * filtro) no están a +0, la reverb aún no está quieta y las cuentas vuelven a 0 sin mirar (prudente: solo retrasa, como mucho len/160 tics) */
    if (entrada_cero && umbral == 0.0f && (memcmp(r->last, CEROS, sizeof r->last) != 0 || memcmp(r->lp, CEROS, sizeof r->lp) != 0)) entrada_cero = 0;
    for (j = 0; j < 18; j++) {
        uint32_t L = (uint32_t)r->len[j] >> 2, p = (uint32_t)in_antes[j] >> 2, n = L < MXA_TIC ? L : MXA_TIC, o = 0;
        const float* ln = r->linea[j];
        if (!entrada_cero) { r->cero[j] = 0; continue; }
        for (k = 0; k < n; k++) {
            uint32_t u;
            memcpy(&u, &ln[p], 4);
            o |= umbral != 0.0f ? (uint32_t)!casi_cero(ln[p], umbral) : u;
            if (++p == L) p = 0;
        }
        r->cero[j] = o ? 0 : suma_sat(r->cero[j], MXA_TIC);
    }
    for (k = 0; k < 3; k++) r->cero_previo[k] = entrada_cero ? suma_sat(r->cero_previo[k], MXA_TIC) : 0; /* entra la muestra: +0 */
}

/* el tic saltado: lo que haría rv_canal con todo a +0 salvo las cuentas de punteros (y escribe los +0 del retardo previo donde los escribiría) */
static void rv_avanza(MxaReverb* r) {
    unsigned j, k, i;
    for (j = 0; j < 18; j++) { /* 160 veces «+4; == len → 0» desde [0, len) con todo múltiplo de 4 = + 640 módulo len */
        r->in[j] = (int32_t)(((uint32_t)r->in[j] + 4u * MXA_TIC) % (uint32_t)r->len[j]);
        r->out[j] = (int32_t)(((uint32_t)r->out[j] + 4u * MXA_TIC) % (uint32_t)r->len[j]);
    }
    if (r->previo != 0)
        for (k = 0; k < 3; k++) {
            int32_t pdt = r->previo, pend = (pdt - 1) * 4, pp = r->pos_previo[k];
            for (i = 0; i < MXA_TIC; i++) {
                pp += 4;
                r->linea_previo[k][(pp - 4) >> 2] = 0.0f;
                if (pp == pend || pp >= pdt * 4) pp = 0;
            }
            r->pos_previo[k] = pp;
        }
}

static int eco_quieto(const MxaEco* e) { return e->cero[0] >= e->tam[0] && e->cero[1] >= e->tam[1] && e->cero[2] >= e->tam[2]; }

/* tras un tic calculado (pos_antes = el bloque que se escribió) */
static void eco_cuenta(MxaEco* e, const uint32_t* pos_antes, int entrada_cero, int32_t umbral) {
    unsigned c, i;
    for (c = 0; c < 3; c++) {
        const int32_t* b = e->buf[c] + pos_antes[c] * MXA_TIC;
        uint32_t o = 0;
        if (!entrada_cero) { e->cero[c] = 0; continue; }
        for (i = 0; i < MXA_TIC; i++) o |= umbral ? (uint32_t)(b[i] > umbral || b[i] < -umbral) : (uint32_t)b[i];
        e->cero[c] = o ? 0 : suma_sat(e->cero[c], 1);
    }
}

/* el callback de la reverb con el salto (modo ≥ 1): devuelve 1 si se ha saltado */
static int rv_con_salto(MxaEstado* a, MxaReverb* r, int32_t (*buf)[MXA_TIC]) {
    float umbral = rv_umbral(a->salto);
    /* RKO (06/12/26 17:58) — T9.14 (B, hallazgo 1 de R): con la diafonía NaN o ±Inf la entrada a 0 NO le llega a 0 a la reverb (rv_diafonia: 0·NaN o
     * 0·Inf = NaN y fctiw(NaN) = 0x80000000): no cuenta como «entrada a 0» (si no, cero_previo cuenta +0 donde entra −2^31 y, con nivel 1
     * —seco 0, salida 0—, se marca fija y se salta con el retardo previo lleno: build/t914/r/prueba_salto.c). Con la diafonía finita,
     * 0·x = ±0 y fctiw(±0) = 0: sí llega a 0 */
    int cero = buf_cero(buf) && isfinite(r->crosstalk), quieta = cero && rv_quieta(r, umbral);
    int32_t in_antes[18];

    if (cero) a->c.cb_cero++;
    if (cero && (a->salto == 3 || (quieta && (r->fija || a->salto >= 4)))) { /* 4 y 5: sin la marca fija */
        rv_avanza(r);
        return 1;
    }
    memcpy(in_antes, r->in, sizeof in_antes);
    mxa_reverb_tic(r, buf[0], buf[1], buf[2]);
    rv_cuenta(r, in_antes, cero, umbral);
    if (quieta && !r->fija && buf_cero(buf) && rv_quieta(r, umbral)) r->fija = 1, a->c.fijas++;
    return 0;
}

static int eco_con_salto(MxaEstado* a, MxaEco* e, int32_t (*buf)[MXA_TIC]) {
    int cero = buf_cero(buf);
    uint32_t pos_antes[3];
    unsigned c;

    if (cero) a->c.cb_cero++;
    if (cero && (a->salto == 3 || eco_quieto(e))) {
        for (c = 0; c < 3; c++) e->pos[c] = (e->pos[c] + 1) % e->tam[c];
        return 1;
    }
    memcpy(pos_antes, e->pos, sizeof pos_antes);
    mxa_eco_tic(e, buf[0], buf[1], buf[2]);
    eco_cuenta(e, pos_antes, cero, eco_umbral(a->salto));
    return 0;
}

/* ---- el tic ---- */
/* RKO (06/12/26 17:35) — T9.14 (B): el modo por defecto del salto (SCON4_AUDIO_AUX_SALTO; se lee una vez; −1 = sin leer). Opción del host: no cambia la simulación */
static int aux_salto_env = -1;

void mxa_iniciar(MxaEstado* a, int apagado) {
    memset(a, 0, sizeof *a);
    a->apagado = apagado;
    if (aux_salto_env < 0) {
        const char* d = getenv("SCON4_AUDIO_AUX_SALTO");
        aux_salto_env = d != NULL && d[0] >= '0' && d[0] <= '5' && d[1] == 0 ? d[0] - '0' : 1;
    }
    a->salto = aux_salto_env;
}

void mxa_salto(MxaEstado* a, int modo) {
    unsigned s, b, i;
    a->salto = modo >= 0 && modo <= 5 ? modo : 1;
    for (s = 0; s < MXL_ESTUDIOS; s++)
        for (b = 0; b < 2; b++) {
            MxaReverb* r = a->aux[s][b].reverb;
            MxaEco* e = a->aux[s][b].eco;
            if (r) {
                for (i = 0; i < 18; i++) r->cero[i] = 0;
                for (i = 0; i < 3; i++) r->cero_previo[i] = 0;
                r->fija = 0;
            }
            if (e)
                for (i = 0; i < 3; i++) e->cero[i] = 0;
        }
}

void mxa_cerrar(MxaEstado* a) {
    unsigned s, b;
    for (s = 0; s < MXL_ESTUDIOS; s++)
        for (b = 0; b < 2; b++) {
            free(a->aux[s][b].reverb);
            free(a->aux[s][b].eco);
            free(a->aux[s][b].sombra_reverb);
            free(a->aux[s][b].sombra_eco);
            a->aux[s][b].reverb = NULL;
            a->aux[s][b].eco = NULL;
            a->aux[s][b].sombra_reverb = NULL;
            a->aux[s][b].sombra_eco = NULL;
        }
}

/* RKO (08/12/26 15:57) — T9.16a (B): apagar/encender en caliente (mx_aux.h). Al cambiar, los auxiliares vuelven a como los deja mxa_iniciar: memoria de los
 * efectos fuera y aux[][] a cero (búferes de envío/vuelta, «visto», «efecto_ok», tipo, punteros); el modo del salto y las cuentas se quedan. Sin esto,
 * al volver a encender se sumaban a la mezcla las vueltas que quedaron en los búferes al apagar (y una línea de la reverb podía seguir sonando si los
 * punteros de la foto coincidían por casualidad): pendiente de T9.14 (R) */
void mxa_apagar(MxaEstado* a, int apagado) {
    apagado = apagado ? 1 : 0;
    if (apagado != a->apagado) {
        mxa_cerrar(a);
        memset(a->aux, 0, sizeof a->aux);
    }
    a->apagado = apagado;
}

static const DspColaTrozo* trozo(const DspFoto* f, uint32_t tipo, uint32_t indice, uint32_t min_bytes) {
    uint32_t i;
    for (i = 0; i < f->n_trozos && i < DSP_COLA_TROZOS; i++)
        if (f->trozo[i].tipo == tipo && f->trozo[i].indice == indice && f->trozo[i].bytes >= min_bytes &&
            f->trozo[i].off + f->trozo[i].bytes <= f->bytes)
            return &f->trozo[i];
    return NULL;
}
static const DspColaTrozo* trozo_aux(const DspFoto* f, unsigned s, unsigned b) {
    uint32_t i;
    for (i = 0; i < f->n_trozos && i < DSP_COLA_TROZOS; i++)
        if (f->trozo[i].tipo == DSP_TROZO_AUX && (f->trozo[i].indice >> 4) == ((uint32_t)s << 4 | b) &&
            f->trozo[i].off + f->trozo[i].bytes <= f->bytes)
            return &f->trozo[i];
    return NULL;
}

/* RKO (06/12/26 17:35) — T9.14 (B): la sombra (modos 2 y 3): el mismo callback sobre otro estado, siempre calculado, con la entrada de antes (ent) y el mismo
 * «reiniciar»; luego, el estado entero (hasta las cuentas del salto) y la salida, bit a bit */
static void sombra(MxaEstado* a, MxaAux* x, int eco, const uint8_t* user, int reiniciar, int32_t (*ent)[MXA_TIC], int32_t (*buf)[MXA_TIC]) {
    int distinto;
    if (eco) {
        if (!x->sombra_eco && !(x->sombra_eco = (MxaEco*)calloc(1, sizeof(MxaEco)))) return;
        if (mxa_eco_foto(x->sombra_eco, user, reiniciar) >= 0) mxa_eco_tic(x->sombra_eco, ent[0], ent[1], ent[2]);
        distinto = memcmp(x->eco, x->sombra_eco, offsetof(MxaEco, cero)) != 0;
    } else {
        if (!x->sombra_reverb && !(x->sombra_reverb = (MxaReverb*)calloc(1, sizeof(MxaReverb)))) return;
        if (mxa_reverb_foto(x->sombra_reverb, user, reiniciar) >= 0) mxa_reverb_tic(x->sombra_reverb, ent[0], ent[1], ent[2]);
        distinto = memcmp(x->reverb, x->sombra_reverb, offsetof(MxaReverb, cero)) != 0;
    }
    distinto = distinto || memcmp(ent, buf, sizeof(int32_t) * 3 * MXA_TIC) != 0;
    a->c.sombra_cb++;
    a->c.sombra_distintos += distinto;
}

/* el callback de la CPU sobre el búfer k del auxiliar; RKO (06/12/26 17:35) — T9.14 (B): devuelve 1 si ha llegado a un efecto (reverb o eco), 2 si además se ha saltado */
static int aux_callback(MxaEstado* a, MxaAux* x, const DspFoto* f, const DspColaTrozo* tz, int32_t (*buf)[MXA_TIC]) {
    unsigned tipo = tz->indice & 0xF;
    int ok, reiniciar, salt;
    int32_t ent[3][MXA_TIC];

    a->c.callbacks++;
    if (tipo != x->tipo || tz->dir != x->user) x->efecto_ok = 0, x->tipo = (uint8_t)tipo, x->user = tz->dir;
    if (tipo == DSP_AUX_REVERB_HI && tz->bytes >= 0x1E0) {
        if (!x->reverb && !(x->reverb = (MxaReverb*)calloc(1, sizeof(MxaReverb)))) goto mudo;
        reiniciar = !x->efecto_ok;
        ok = mxa_reverb_foto(x->reverb, f->datos + tz->off, reiniciar);
        if (x->reverb->desactivada) { x->efecto_ok = 0; return 0; }   /* tempDisableFX: el callback no toca el búfer */
        if (ok < 0) goto raro;
        if (ok == 0 && x->efecto_ok) a->c.reinicios++;
        x->efecto_ok = 1;
        a->c.cb_efecto++;
        if (a->salto == 0) { mxa_reverb_tic(x->reverb, buf[0], buf[1], buf[2]); return 1; }
        if (a->salto >= 2) memcpy(ent, buf, sizeof ent);
        salt = rv_con_salto(a, x->reverb, buf);
        a->c.saltados += salt;
        if (a->salto >= 2) sombra(a, x, 0, f->datos + tz->off, reiniciar, ent, buf);
        return 1 + salt;
    }
    if (tipo == DSP_AUX_DELAY && tz->bytes >= 0x60) {
        if (!x->eco && !(x->eco = (MxaEco*)calloc(1, sizeof(MxaEco)))) goto mudo;
        reiniciar = !x->efecto_ok;
        ok = mxa_eco_foto(x->eco, f->datos + tz->off, reiniciar);
        if (ok < 0) goto raro;
        if (ok == 0 && x->efecto_ok) a->c.reinicios++;
        x->efecto_ok = 1;
        a->c.cb_efecto++;
        if (a->salto == 0) { mxa_eco_tic(x->eco, buf[0], buf[1], buf[2]); return 1; }
        if (a->salto >= 2) memcpy(ent, buf, sizeof ent);
        salt = eco_con_salto(a, x->eco, buf);
        a->c.saltados += salt;
        if (a->salto >= 2) sombra(a, x, 1, f->datos + tz->off, reiniciar, ent, buf);
        return 1 + salt;
    }
raro: /* otro callback (o una estructura que no vale): no sabemos qué haría; que no vuelva el envío en seco */
    a->c.efecto_raro++;
    x->efecto_ok = 0;
    memset(buf, 0, sizeof(int32_t) * 3 * MXA_TIC);
    return 0;
mudo:
    a->c.sin_memoria++;
    memset(buf, 0, sizeof(int32_t) * 3 * MXA_TIC);
    return 0;
}

/* la suma de la DSP a un bus (40 bits; al guardar, la parte media satura y la baja va tal cual: SET40) */
static inline int32_t suma_bus(int32_t bus, int32_t v, uint64_t* sat) {
    int64_t s = (int64_t)bus + v;
    if (s == (int32_t)s) return (int32_t)s;
    (*sat)++;
    return (int32_t)((s > 0 ? 0x7FFF0000u : 0x80000000u) | ((uint32_t)s & 0xFFFFu));
}

void mxa_tic(MxaEstado* a, const DspFoto* f, const MxlTic* t, MxvMezcla* m) {
    unsigned s, b, c, i, maestros = 0, n_cb = 0, n_salt = 0; /* RKO (06/12/26 17:35) — T9.14 (B): callbacks de efecto del tic y cuántos saltados */

    if (a->apagado) return;
    a->c.tics++;
    for (s = 0; s < MXL_ESTUDIOS; s++) maestros += t->estudio[s].activo && t->estudio[s].maestro;
    for (s = 0; s < MXL_ESTUDIOS; s++) {
        const MxlEstudio* st = &t->estudio[s];
        const DspColaTrozo* te;
        const uint8_t* sd;
        int en_salida = st->activo && (!maestros || st->maestro);

        if (!st->activo) { /* al volver a activarse, salActivateStudio pone sus búferes a cero */
            a->aux[s][0].visto = a->aux[s][1].visto = 0;
            continue;
        }
        if (!st->aux_a && !st->aux_b) continue;
        te = trozo(f, DSP_TROZO_ESTUDIO, s, 0x58);
        if (!te) { a->c.sin_estudio++; continue; }
        sd = f->datos + te->off;
        for (b = 0; b < 2; b++) {
            MxaAux* x = &a->aux[s][b];
            const DspColaTrozo* tz;
            uint32_t esc = b ? st->aux_b_esc : st->aux_a_esc, lee = b ? st->aux_b_lee : st->aux_a_lee;
            unsigned ie = 3, il = 3, envio_bus = b ? MXL_BUS_BL : MXL_BUS_AL;
            int no0 = 0;

            if (!(b ? st->aux_b : st->aux_a)) continue;
            if (b && st->dpl2) { a->c.dpl2++; continue; } /* MIX_AUXB_LR (DPL2): GNT4 no lo usa; sin hacer */
            for (i = 0; i < 3; i++) x->dir[i] = be32(sd + (b ? 0x3C : 0x30) + 4 * i);
            for (i = 0; i < 3; i++) {
                if (x->dir[i] == esc && ie == 3) ie = i;
                if (x->dir[i] == lee && il == 3) il = i;
            }
            if (ie == 3 || il == 3) { a->c.dir_desconocida++; continue; }
            if (!x->visto) memset(x->buf, 0, sizeof x->buf), x->visto = 1;
            /* 1. la DSP: escribe los envíos del tic en auxX[f] … */
            for (c = 0; c < 3; c++)
                for (i = 0; i < MXA_TIC; i++) {
                    int32_t v = m->estudio[s].m[envio_bus + c][i];
                    x->buf[ie][c][i] = v;
                    if (v) {
                        no0 = 1, a->c.muestras_envio_no0++;
                        if (llabs(v) > a->c.pico_envio) a->c.pico_envio = llabs(v);
                    }
                }
            a->c.envios += no0;
            /* … y suma a L/R/S lo que lee de auxX[(f + 1) % 3] (lo que devolvió el callback en el tic anterior) */
            for (c = 0; c < 3; c++)
                for (i = 0; i < MXA_TIC; i++) {
                    int32_t v = x->buf[il][c][i], antes, despues;
                    if (!v) continue;
                    a->c.muestras_vuelta_no0++;
                    if (llabs(v) > a->c.pico_vuelta) a->c.pico_vuelta = llabs(v);
                    antes = m->estudio[s].m[MXL_BUS_L + c][i];
                    despues = suma_bus(antes, v, &a->c.saturados);
                    m->estudio[s].m[MXL_BUS_L + c][i] = despues;
                    if (en_salida)
                        m->salida.m[MXL_BUS_L + c][i] = (int32_t)((uint32_t)m->salida.m[MXL_BUS_L + c][i] + ((uint32_t)despues - (uint32_t)antes));
                }
            a->c.vueltas++;
            /* 2. la CPU (salHandleAuxProcessing): con el estudio activo, el callback sobre auxX[(f + 2) % 3]; el B solo en STD */
            if (sd[0x50] != 1 || (b && be32(sd + 0x54) != 0)) continue;
            tz = trozo_aux(f, s, b);
            if (!tz) continue; /* sin callback (auxXHandler 0): la lista no traería MIX_AUX; no pasa */
            {
                int r = aux_callback(a, x, f, tz, x->buf[(ie + 2) % 3]);
                n_cb += r != 0, n_salt += r == 2;
            }
        }
    }
    if (n_cb) a->c.tics_con_cb++, a->c.tics_saltados += n_salt == n_cb;
}
