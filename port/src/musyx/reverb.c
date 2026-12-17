/* RKO (19/11/26 13:06) — T8.14 (orq): esqueleto; C del port de musyx/reverb.c (0x801FC5C8-0x801FD43C, la reverb HI que corre en la CPU). NO casa con libs/musyx (16,5 %): el C sale del asm del DOL. Dueño: C. */
/* RKO (19/11/26 13:26) — T8.14 (C): la reverb HI DESDE EL ASM de GNT4 (build/G4NJDA/asm/musyx/reverb.s; libs/musyx StdReverb/reverb.c solo para
 * los nombres: DoCrossTalk y HandleReverb son asm a mano de pares de simple, y lo que el compilador hizo con ReverbHICreate no es su C).
 * - ReverbHICreate/ReverbHIModify (tienen shim de T5.58): con gos_musyx() == 0, su mxs_* (os/musyx_shim.c), lo de siempre.
 * - Parámetros en rango con fcmpo y blt/bgt (y el último «ble a válido», que salta si no es «mayor»): un NaN los pasa todos.
 * - Cada línea de retardo (n muestras): (n + 2)·4 B de salMalloc a 0, último valor 0, la salida media línea por detrás y luego, con las
 *   dos a 0, n muestras por detrás (las vueltas con signo, como el asm; n se relee de la tabla lbl_802229C0).
 * - El coeficiente de cada línea en serie: 10^(-3·n / (32000·tiempo)) con el pow de MSL (msl_pow, doble) y frsp; el entero pasa a float
 *   con la resta de 2^52 en fsubs (un redondeo a simple).
 * - La amortiguación: si es < 0,05, 0,05 (con NaN se queda: bge salta si no es «menor»); luego 1 − (0,05 + 0,8·a). El retardo previo, fctiwz(32000·retardo).
 * - HandleReverb: 160 muestras en el orden exacto del asm (la muestra siguiente se lee antes de escribir las líneas; los búferes de las
 *   tres líneas de paso total y la longitud de la tercera se releen en cada muestra; el estado de las líneas se escribe al final), cada
 *   fmadds/fnmsubs/fmuls/fadds con sus operandos en el orden del asm (PPC_*), y fctiwz.
 * - DoCrossTalk (ps_mul + ps_sum0 + fctiw): a[i] = a·fin + b·inicio, b[i] = a·inicio + b·fin, de dos en dos; cada par se lee antes de
 *   escribir el anterior; fctiw redondea al más cercano (par en el empate: el modo RN del FPSCR que deja el SDK). */
#include <math.h>
#include <string.h>

#include "musyx/mx_port.h"
#include "musyx/mx_s3d.h"
#include "guest/ppcfp.h"

f64 msl_pow(f64 x, f64 y); /* os/msl_math.c: el pow de MSL (el asm llama al del DOL) */

extern gf32 lbl_8027C518;     /* 0.0 */
extern gf32 lbl_8027C51C;     /* 1.0 */
extern gf32 lbl_8027C520;     /* 0.01 (tiempo mínimo) */
extern gf32 lbl_8027C524;     /* 10 (tiempo máximo) */
extern gf32 lbl_8027C528;     /* 0.1 (retardo previo máximo) */
extern gf32 lbl_8027C52C;     /* 32000 */
extern gf64 lbl_8027C530;     /* 10.0 (doble, la base de pow) */
extern gf32 lbl_8027C538;     /* 0.05 */
extern gf32 lbl_8027C53C;     /* 0.8 */
extern gf32 lbl_8027C550;     /* 0.3 */
extern gf32 lbl_8027C554;     /* 0.6 */
extern gf32 lbl_8027C558;     /* 0.5 */
extern gu32 lbl_802229C0[8];  /* muestras de las líneas: 3 en serie (por canal), 2 de paso total y la tercera de cada canal */

/* (f32)(s32)v: xoris + la resta de 2^52+2^31 en fsubs */
static inline f32 rv_i2f(s32 v) { return PPC_FRSP((f64)v); }

/* ---- ReverbHICreate / ReverbHIModify ---- */
static s32 rv_rango(f32 col, f32 time, f32 mix, f32 damp, f32 pre, f32 cross) {
    f32 lo = lbl_8027C518.v, hi = lbl_8027C51C.v;

    if (col < lo || col > hi) return 0;
    if (time < lbl_8027C520.v || time > lbl_8027C524.v) return 0;
    if (mix < lo || mix > hi) return 0;
    if (cross < lo || cross > hi) return 0;
    if (damp < lo || damp > hi) return 0;
    if (pre < lo) return 0;
    return !(pre > lbl_8027C528.v); /* ble (salta si no es «mayor»): con NaN, válido */
}

/* una línea de retardo de *n muestras */
static void rv_linea(_SND_REVHI_DELAYLINE* ln, gu32* n) {
    s32 len = (s32)n->v + 2;
    u32 size = (u32)len << 2;

    ln->length = (s32)size;
    ln->inputs = GADDR(salMalloc(size));
    memset(DP(void, ln->inputs), 0, size);
    ln->lastOutput = lbl_8027C518.v;
    ln->outPoint = (s32)((u32)ln->inPoint - ((u32)(len >> 1) << 2));
    while (ln->outPoint < 0) ln->outPoint = (s32)((u32)ln->outPoint + (u32)ln->length);
    ln->inPoint = 0;
    ln->outPoint = 0;
    ln->outPoint = (s32)((u32)ln->inPoint - (n->v << 2));
    while (ln->outPoint < 0) ln->outPoint = (s32)((u32)ln->outPoint + (u32)ln->length);
}

u32 ReverbHICreate(_SND_REVHI_WORK* rev, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay, f32 crosstalk) {
    f32 st, d;
    u8 c, j, i;

    if (!gos_musyx()) return mxs_ReverbHICreate((void*)rev, coloration, time, mix, damping, preDelay, crosstalk);
    if (!rv_rango(coloration, time, mix, damping, preDelay, crosstalk)) return FALSE;
    memset(rev, 0, 0x1C4);
    st = PPC_FMULS(lbl_8027C52C.v, time);
    for (c = 0; c < 3; c++) {
        for (j = 0; j < 3; j++) { /* las líneas en serie C[3c + j] y su coeficiente */
            u32 n = (u32)c * 3 + j;
            f32 e;

            rv_linea(&rev->C[n], &lbl_802229C0[j]);
            e = PPC_FDIVS(rv_i2f((s32)(lbl_802229C0[j].v * (u32)-3)), st);
            rev->combCoef[n] = PPC_FRSP(msl_pow(lbl_8027C530.v, (f64)e));
        }
        for (j = 0; j < 2; j++) rv_linea(&rev->AP[(u32)c * 3 + j], &lbl_802229C0[3 + j]); /* paso total AP[3c], AP[3c + 1] */
        rv_linea(&rev->AP[(u32)c * 3 + 2], &lbl_802229C0[5 + c]);                         /* y AP[3c + 2], la del canal */
        rev->lpLastout[c] = lbl_8027C518.v;
    }
    rev->allPassCoeff = coloration;
    rev->level = mix;
    rev->crosstalk = crosstalk;
    rev->damping = damping;
    if (rev->damping < lbl_8027C538.v) rev->damping = lbl_8027C538.v; /* fcmpo + bge (salta si no es «menor»): con NaN, no */
    d = PPC_FMULS(lbl_8027C53C.v, rev->damping);
    d = PPC_FADDS(lbl_8027C538.v, d);
    rev->damping = PPC_FSUBS(lbl_8027C51C.v, d);
    rev->preDelayTime = PPC_FCTIWZ(PPC_FMULS(lbl_8027C52C.v, preDelay));
    if (rev->preDelayTime != 0) {
        for (i = 0; i < 3; i++) {
            u32 p = GADDR(salMalloc((u32)rev->preDelayTime << 2));

            rev->preDelayLine[i] = p;
            rev->preDelayPtr[i] = p;
            memset(DP(void, rev->preDelayLine[i]), 0, (u32)rev->preDelayTime << 2);
        }
    } else {
        rev->preDelayTime = 0;
        rev->preDelayPtr[0] = 0;
        rev->preDelayLine[0] = 0;
        rev->preDelayPtr[1] = 0;
        rev->preDelayLine[1] = 0;
        rev->preDelayPtr[2] = 0;
        rev->preDelayLine[2] = 0;
    }
    return TRUE;
}

/* en rango: libera las 9 líneas de paso total, las 9 en serie y, con retardo previo, sus 3 búferes, y vuelve a crear */
u32 ReverbHIModify(_SND_REVHI_WORK* rev, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay, f32 crosstalk) {
    u8 i;

    if (!gos_musyx()) return mxs_ReverbHIModify((void*)rev, coloration, time, mix, damping, preDelay, crosstalk);
    if (!rv_rango(coloration, time, mix, damping, preDelay, crosstalk)) return FALSE;
    for (i = 0; i < 9; i++) salFree(DP(void, rev->AP[i].inputs));
    for (i = 0; i < 9; i++) salFree(DP(void, rev->C[i].inputs));
    if (rev->preDelayTime != 0) {
        for (i = 0; i < 3; i++) salFree(DP(void, rev->preDelayLine[i]));
    }
    return ReverbHICreate(rev, coloration, time, mix, damping, preDelay, crosstalk);
}

/* ---- DoCrossTalk ---- */
/* fctiw con RN = 0 (al más cercano, par en el empate) sin depender del modo del host; saturación como fctiw */
static s32 rv_fctiw(f64 x) {
    f64 r, d;

    if (isnan(x)) return (s32)0x80000000u;
    if (x > 2147483647.0) return 0x7FFFFFFF;
    if (x < -2147483648.0) return (s32)0x80000000u;
    r = floor(x);
    d = x - r;
    if (d > 0.5 || (d == 0.5 && fmod(r, 2.0) != 0.0)) r += 1.0;
    return (s32)r;
}

/* ps_mul (frA la muestra, frC el coeficiente) y ps_sum0 (el producto de ps0 es frA) */
static inline s32 rv_ct(f32 x, f32 cx, f32 y, f32 cy) { return rv_fctiw(PPC_FADDS(PPC_FMULS(x, cx), PPC_FMULS(y, cy))); }

void DoCrossTalk(gs32* a, gs32* b, f32 start, f32 end) {
    f32 a0 = rv_i2f(a[0].v), b0 = rv_i2f(b[0].v), a1 = rv_i2f(a[1].v), b1 = rv_i2f(b[1].v);
    u32 k;

    for (k = 0; k < 80; k++) {
        f32 x0 = a0, y0 = b0, x1 = a1, y1 = b1;

        if (k < 79) { /* el par siguiente, antes de escribir este (lwzu a, lwzu b, lwz a + 1, lwz b + 1) */
            s32 na0 = a[2 * k + 2].v, nb0 = b[2 * k + 2].v, na1 = a[2 * k + 3].v, nb1 = b[2 * k + 3].v;

            a0 = rv_i2f(na0), b0 = rv_i2f(nb0), a1 = rv_i2f(na1), b1 = rv_i2f(nb1);
        }
        a[2 * k].v = rv_ct(x0, end, y0, start);
        b[2 * k].v = rv_ct(x0, start, y0, end);
        a[2 * k + 1].v = rv_ct(x1, end, y1, start);
        b[2 * k + 1].v = rv_ct(x1, start, y1, end);
    }
}

/* ---- HandleReverb ---- */
#define RV_F(buf, off) (DP(gf32, (u32)(buf) + (u32)(off))->v)

/* ---- O7 (ADR 008; RKO (27/11/26 10:40) — T9.6 (A)): HandleReverb en lote exacto (musyx/mx_o7.h) ----
 * Por qué da los mismos bits que la vía de siempre (el bucle de abajo, que sigue siendo la referencia):
 *  - Las operaciones: cada PPC_FMADDS/FNMSUBS/FMULS/FADDS del bucle tiene operandos float, así que en ppcfp.h es ppcfp_*_fff /
 *    PPC_FMULS / PPC_FADDS: producto exacto en doble, un redondeo en doble (el empate de FMADDS con 2Sum) y ppcfp_single. Las l_* de
 *    include/guest/ppcfp_lote_ops.h (T9.4) hacen esas mismas cuentas, y aquí van con los mismos operandos en el mismo orden (a, c, b);
 *    el bit 0 de mal marca lo único en que ppcfp_single depende del NI (diminuto con NI = 0). Sin fma del host (-ffp-contract=off;
 *    en ARM vmla.f64 no es fusionada y el producto de dos float es exacto en doble), sin x87 (i686 con -mfpmath=sse).
 *  - Sin NaN, sin infinitos, sin subnormales: las lecturas de memoria (líneas, retardo previo) y el estado (last, alast, lp)
 *    tienen que ser normales o ±0 con |v| < 2^100 (rv_acot) y los coeficientes (combCoef, allPassCoeff, damping, wet, dry, 0,3)
 *    normales o ±0 con |c| < 2 (rv_coef); las muestras de entrada son enteros (|x| ≤ 2^31). Con eso cada intermedio de una muestra
 *    queda por debajo de 2^115 (cuenta en el informe de T9.6: s8 < 2^102, t < 2^102, s9 < 2^103, … , la salida < 2^115): ningún
 *    redondeo a simple desborda, ninguna cuenta fabrica un NaN, y todo doble intermedio que no sea 0 es múltiplo de 2^-298 (normal
 *    en doble). FTZ/DAZ del host y FZ/DN de ARM no tocan nada; el lp nuevo se comprueba igual que una lectura (es estado).
 *  - fctiwz: |t| < 2^31 → (s32)t (trunca, como trunc); si no, satura con el signo, como PPC_FCTIWZ con t finito.
 *  - El orden de lecturas y escrituras: la GUARDA (por llamada) exige las 6 líneas, sptr (640 B), el retardo previo y la
 *    estructura en MEM1 con caché [0x80000000, 0x81800000) y disjuntos dos a dos; índices alineados y en [0, longitud); en ≠ sal en
 *    cada línea (la diferencia se conserva: avanzan juntas y dan la vuelta en la misma longitud); el puntero del retardo previo en
 *    [línea, fin). Así, dentro de una muestra ninguna lectura cae donde escribe esa muestra (salvo el retardo previo, que la vía de
 *    siempre también lee antes de escribir), lo que el bucle relee de la estructura en cada muestra (al[].inputs, al[2].length,
 *    preDelayLine/Ptr) solo cambia por la escritura de preDelayPtr, y DP() es lineal en esos trozos (punteros del host una vez).
 *  - Caída por muestra: la muestra se calcula entera en locales y se escribe al final; si mal ≠ 0, no se escribe nada de ella y la
 *    vía de siempre sigue desde esa muestra con el mismo estado (x se vuelve a leer de sptr[i], que nadie ha escrito). */
#include "musyx/mx_o7.h"
#include "guest/ppcfp_lote_ops.h"
#include <stdio.h>
#include <stdlib.h>

int mx_o7_modo = -1;
u32 mx_o7_cuenta[MX_O7_CN];
const char* const mx_o7_nombre[MX_O7_CN] = {"llamadas", "rapidas", "guarda", "caidas", "muestras_lentas"};

static void mx_o7_informe(void) {
    int i;

    for (i = 0; i < MX_O7_CN; i++) fprintf(stderr, "O7 %-16s %10lu\n", mx_o7_nombre[i], (unsigned long)mx_o7_cuenta[i]);
}

/* como SCON4_O2/SCON4_O4 (arreglo de T9.5): solo «rapido» o vacío/sin definir lo encienden; otro valor que no sea «lento», aviso */
int mx_o7_iniciar(void) {
    const char* v = getenv("SCON4_O7");
    const char* c = getenv("SCON4_O7_CUENTAS");

    mx_o7_modo = (v == NULL || v[0] == 0 || strcmp(v, "rapido") == 0) ? 1 : 0;
    if (!mx_o7_modo && strcmp(v, "lento") != 0) fprintf(stderr, "SCON4_O7=«%s» no es «rapido» ni «lento»: lento\n", v);
    if (c != NULL && c[0] == '1') atexit(mx_o7_informe);
    return mx_o7_modo;
}

void mx_o7_fijar(int on) { mx_o7_modo = on != 0; }

void mx_o7_cuentas_cero(void) { memset(mx_o7_cuenta, 0, sizeof(mx_o7_cuenta)); }

/* Mutantes para el fuzz (-DMX_O7_MUTANTE=n, solo en pruebas; tools/check.sh [3c] exige que todos salgan DISTINTOS): 1 sin el arreglo del
 * empate de FMADDS, 2 sin la prueba de «diminuto», 3 sin la cota 2^100 (solo especiales; equivalente: ver rv_fctiwz), 4 sin la guarda de
 * solapes, 5 sin en ≠ sal, 6 sin guardar preDelayPtr en cada muestra, 7 fctiwz sin saturar. */
#ifndef MX_O7_MUTANTE
#define MX_O7_MUTANTE 0
#endif
#if MX_O7_MUTANTE == 1
#define O7_FMADDS(a, c, b, m)  l_s((f64)(a) * (c) + (f64)(b), (m))
#define O7_FNMSUBS(a, c, b, m) (-l_s((f64)(a) * (c) - (f64)(b), (m)))
#else
#define O7_FMADDS(a, c, b, m)  l_fmadds((a), (c), (b), (m))
#define O7_FNMSUBS(a, c, b, m) l_fnmsubs((a), (c), (b), (m))
#endif
#if MX_O7_MUTANTE == 2
static inline f32 m2_madd(f32 a, f32 c, f64 bs) { /* l_madd sin la prueba de «diminuto» */
    f64 r = (f64)a * c + bs;
    u64 rb = ppcfp_bits(r);

    if (((u32)rb & 0x1FFFFFFFu) == 0x10000000u) {
        f64 ap = bs - r, bp = r + ap, da = (f64)a * c + ap, db = bs - bp, err = da + db;

        if (err != 0.0) r = ppcfp_dbl((err > 0.0) == (r > 0.0) ? rb + 1 : rb - 1);
    }
    return (f32)r;
}
#undef O7_FMADDS
#undef O7_FNMSUBS
#define O7_FMADDS(a, c, b, m)  m2_madd((a), (c), (f64)(b))
#define O7_FNMSUBS(a, c, b, m) (-m2_madd((a), (c), -(f64)(b)))
#define O7_FMULS(a, c, m)      ((f32)((f64)(a) * (c)))
#define O7_FADDS(a, b, m)      ((f32)((f64)(a) + (f64)(b)))
#else
#define O7_FMULS(a, c, m) l_fmuls((a), (c), (m))
#define O7_FADDS(a, b, m) l_fadds((a), (b), (m))
#endif
/* malo como lectura o estado: subnormal, inf, NaN o |v| ≥ 2^100 (exponente sesgado ≥ 227) */
static inline __attribute__((always_inline)) u32 rv_acot(u32 w) {
    u32 a = w << 1;
#if MX_O7_MUTANTE == 3
    return (a - 1u < 0x00FFFFFFu) | (a >= 0xFF000000u);
#endif
    return (a - 1u < 0x00FFFFFFu) | (a >= (227u << 24));
}
/* malo como coeficiente: subnormal, inf, NaN o |c| ≥ 2 */
static inline __attribute__((always_inline)) u32 rv_coef(u32 w) {
    u32 a = w << 1;
    return (a - 1u < 0x00FFFFFFu) | (a >= (128u << 24));
}
/* fctiwz de un t finito (sin NaN): trunca y satura como PPC_FCTIWZ */
static inline __attribute__((always_inline)) s32 rv_fctiwz(f32 t) {
    u32 w = l_w(t);

#if MX_O7_MUTANTE == 7
    (void)w;
    return (s32)t;
#endif
    if ((w & 0x7FFFFFFFu) < 0x4F000000u) return (s32)t; /* |t| < 2^31 */
    /* RKO (27/11/26 11:49) — T9.6 (R): un NaN da 0x80000000 como PPC_FCTIWZ, sea cual sea su signo (rama fría). Con las cotas no llega ningún NaN;
     * así, si alguna se aflojara (el mutante 3), no dependería del signo del NaN por defecto del host (x86 negativo, ARM positivo). */
    return (w >> 31) || (w & 0x7FFFFFFFu) > 0x7F800000u ? (s32)0x80000000u : 0x7FFFFFFF;
}

/* el trozo [a, a + n) de MEM1 con caché, sin desbordar */
static inline int rv_mem1(u32 a, u32 n) { return a >= GMEM_BASE && n <= GMEM_MEM1_END - a; }

/* el estado que va de muestra en muestra (el del bucle de siempre) y lo fijo de la llamada */
typedef struct {
    s32 in[3], out[3], ain[3], aout[3];
    f32 last[3], alast[3], lp, x;
} RvEst;
typedef struct {
    u32 buf[3], ab[3], len[3], alen[3]; /* las líneas en serie C[3k..] y de paso total AP[3k..] */
    f32 c[3], coef, damp, wet, dry, k03;
    s32 pdt;
    u32 pdline, pdend; /* retardo previo: [pdline, pdend) */
    gu32* pdp;
} RvPar;

/* la guarda: 1 si el lote puede ir (ver arriba) */
static int rv_guarda(const RvPar* P, const RvEst* E, u32 ra, u32 sp) {
    u32 ini[9], fin[9], n = 0, i, j, mal = 0;

    for (i = 0; i < 3; i++) {
        if (!(P->len[i] - 4u < 0x100000u) || (P->len[i] & 3) || (P->buf[i] & 3) || !rv_mem1(P->buf[i], P->len[i])) return 0;
        if (!(P->alen[i] - 4u < 0x100000u) || (P->alen[i] & 3) || (P->ab[i] & 3) || !rv_mem1(P->ab[i], P->alen[i])) return 0;
        if ((u32)E->in[i] >= P->len[i] || (u32)E->out[i] >= P->len[i] || ((E->in[i] | E->out[i]) & 3) || (E->in[i] == E->out[i] && MX_O7_MUTANTE != 5))
            return 0;
        if ((u32)E->ain[i] >= P->alen[i] || (u32)E->aout[i] >= P->alen[i] || ((E->ain[i] | E->aout[i]) & 3) ||
            (E->ain[i] == E->aout[i] && MX_O7_MUTANTE != 5))
            return 0;
        ini[n] = P->buf[i], fin[n++] = P->buf[i] + P->len[i];
        ini[n] = P->ab[i], fin[n++] = P->ab[i] + P->alen[i];
    }
    if ((sp & 3) || !rv_mem1(sp, 160 * 4) || (ra & 3) || !rv_mem1(ra, (u32)sizeof(SND_AUX_REVERBHI))) return 0;
    ini[n] = sp, fin[n++] = sp + 160 * 4;
    if (P->pdt != 0) {
        u32 p = P->pdp->v;

        if (!((u32)P->pdt - 2u < 0x100000u) || (P->pdline & 3) || !rv_mem1(P->pdline, (u32)P->pdt << 2)) return 0;
        if ((p & 3) || p < P->pdline || p >= P->pdend) return 0;
        ini[n] = P->pdline, fin[n++] = P->pdend;
    }
    for (i = 0; i < n && MX_O7_MUTANTE != 4; i++) {
        if (ini[i] < ra + (u32)sizeof(SND_AUX_REVERBHI) && ra < fin[i]) return 0;
        for (j = i + 1; j < n; j++)
            if (ini[i] < fin[j] && ini[j] < fin[i]) return 0;
    }
    for (i = 0; i < 3; i++) {
        mal |= rv_coef(l_w(P->c[i])) | rv_acot(l_w(E->last[i])) | rv_acot(l_w(E->alast[i]));
    }
    mal |= rv_coef(l_w(P->coef)) | rv_coef(l_w(P->damp)) | rv_coef(l_w(P->wet)) | rv_coef(l_w(P->dry)) | rv_coef(l_w(P->k03));
    mal |= rv_acot(l_w(E->lp));
    return !mal;
}

/* las muestras por el lote, desde la 0; devuelve cuántas dejó hechas (160 = todas) con E al día */
static u32 rv_lote(const RvPar* P, RvEst* E, gs32* sptr) {
    gu32* b0 = DP(gu32, P->buf[0]);
    gu32* b1 = DP(gu32, P->buf[1]);
    gu32* b2 = DP(gu32, P->buf[2]);
    gu32* a0 = DP(gu32, P->ab[0]);
    gu32* a1 = DP(gu32, P->ab[1]);
    gu32* a2 = DP(gu32, P->ab[2]);
    gu32* pd = P->pdt != 0 ? DP(gu32, P->pdline) : NULL;
    const f32 c0 = P->c[0], c1 = P->c[1], c2 = P->c[2], coef = P->coef, damp = P->damp, wet = P->wet, dry = P->dry, k03 = P->k03;
    const s32 len0 = (s32)P->len[0], len1 = (s32)P->len[1], len2 = (s32)P->len[2];
    const s32 alen0 = (s32)P->alen[0], alen1 = (s32)P->alen[1], alen2 = (s32)P->alen[2];
    s32 in0 = E->in[0], in1 = E->in[1], in2 = E->in[2], out0 = E->out[0], out1 = E->out[1], out2 = E->out[2];
    s32 ain0 = E->ain[0], ain1 = E->ain[1], ain2 = E->ain[2], aout0 = E->aout[0], aout1 = E->aout[1], aout2 = E->aout[2];
    f32 last0 = E->last[0], last1 = E->last[1], last2 = E->last[2], alast0 = E->alast[0], alast1 = E->alast[1], alast2 = E->alast[2];
    f32 lp = E->lp, x = E->x;
    u32 p = P->pdt != 0 ? P->pdp->v : 0, i;

    for (i = 0; i < 160; i++) {
        u32 mal = 0, w, np = 0;
        f32 in = x, nx = 0, s8, s9, sb, sc, sd, se, t, nl0, nl1, nl2, na0, na1, na2, nlp;

        if (pd != NULL) { /* sale lo que había (se lee antes de escribir, como la vía de siempre) y entra x */
            w = pd[(p - P->pdline) >> 2].v;
            mal |= rv_acot(w);
            in = l_f(w);
            np = p + 4 == P->pdend ? P->pdline : p + 4;
        }
        s8 = O7_FMADDS(c0, last0, in, &mal);
        if (i < 159) nx = (f32)(f64)sptr[i + 1].v; /* rv_i2f: un entero, nunca diminuto ni NaN */
        s9 = O7_FMADDS(c1, last1, in, &mal);
        w = b0[out0 >> 2].v, mal |= rv_acot(w), nl0 = l_f(w);
        w = b1[out1 >> 2].v, mal |= rv_acot(w), nl1 = l_f(w);
        t = O7_FADDS(nl0, nl1, &mal);
        sb = O7_FMADDS(c2, last2, in, &mal);
        w = b2[out2 >> 2].v, mal |= rv_acot(w), nl2 = l_f(w);
        t = O7_FADDS(t, nl2, &mal);
        sc = O7_FMADDS(coef, alast0, t, &mal);
        t = O7_FNMSUBS(coef, sc, alast0, &mal);
        w = a0[aout0 >> 2].v, mal |= rv_acot(w), na0 = l_f(w);
        sd = O7_FMADDS(coef, alast1, t, &mal);
        t = O7_FNMSUBS(coef, sd, alast1, &mal);
        w = a1[aout1 >> 2].v, mal |= rv_acot(w), na1 = l_f(w);
        t = O7_FMULS(t, k03, &mal);
        t = O7_FMADDS(damp, lp, t, &mal);
        se = O7_FMADDS(coef, alast2, t, &mal);
        nlp = t;
        mal |= rv_acot(l_w(nlp)); /* el lp de la muestra siguiente, acotado como el estado */
        t = O7_FNMSUBS(coef, se, alast2, &mal);
        w = a2[aout2 >> 2].v, mal |= rv_acot(w), na2 = l_f(w);
        t = O7_FMADDS(wet, t, O7_FMULS(dry, x, &mal), &mal);
        if (mal) break;
        /* la muestra, entera: escrituras y estado */
        if (pd != NULL) {
            pd[(p - P->pdline) >> 2].v = l_w(x);
            p = np;
            if (MX_O7_MUTANTE != 6) P->pdp->v = p;
        }
        b0[in0 >> 2].v = l_w(s8);
        b1[in1 >> 2].v = l_w(s9);
        b2[in2 >> 2].v = l_w(sb);
        a0[ain0 >> 2].v = l_w(sc);
        a1[ain1 >> 2].v = l_w(sd);
        a2[ain2 >> 2].v = l_w(se);
        sptr[i].v = rv_fctiwz(t);
        in0 += 4, out0 += 4, in1 += 4, out1 += 4, in2 += 4, out2 += 4;
        ain0 += 4, aout0 += 4, ain1 += 4, aout1 += 4, ain2 += 4, aout2 += 4;
        if (in0 == len0) in0 = 0;
        if (out0 == len0) out0 = 0;
        if (in1 == len1) in1 = 0;
        if (out1 == len1) out1 = 0;
        if (in2 == len2) in2 = 0;
        if (out2 == len2) out2 = 0;
        if (ain0 == alen0) ain0 = 0;
        if (aout0 == alen0) aout0 = 0;
        if (ain1 == alen1) ain1 = 0;
        if (aout1 == alen1) aout1 = 0;
        if (ain2 == alen2) ain2 = 0;
        if (aout2 == alen2) aout2 = 0;
        last0 = nl0, last1 = nl1, last2 = nl2, alast0 = na0, alast1 = na1, alast2 = na2;
        lp = nlp;
        x = nx;
    }
    E->in[0] = in0, E->in[1] = in1, E->in[2] = in2, E->out[0] = out0, E->out[1] = out1, E->out[2] = out2;
    E->ain[0] = ain0, E->ain[1] = ain1, E->ain[2] = ain2, E->aout[0] = aout0, E->aout[1] = aout1, E->aout[2] = aout2;
    E->last[0] = last0, E->last[1] = last1, E->last[2] = last2, E->alast[0] = alast0, E->alast[1] = alast1, E->alast[2] = alast2;
    E->lp = lp;
    E->x = x;
    return i;
}

void HandleReverb(gs32* sptr, SND_AUX_REVERBHI* rv, s32 k) {
    u32 ra = GADDR(rv), kk = (u32)k;
    _SND_REVHI_DELAYLINE* cl = DP(_SND_REVHI_DELAYLINE, ra + 0xB4 + kk * 3 * 0x14); /* C[3k..3k+2] */
    _SND_REVHI_DELAYLINE* al = DP(_SND_REVHI_DELAYLINE, ra + kk * 3 * 0x14);        /* AP[3k..3k+2] */
    gf32* cc = DP(gf32, ra + 0x16C + kk * 12);
    gf32* lpp = DP(gf32, ra + 0x190 + kk * 4);
    gu32* pdl = DP(gu32, ra + 0x1AC + kk * 4);
    gu32* pdp = DP(gu32, ra + 0x1B8 + kk * 4);
    f32 coef = rv->rv.allPassCoeff, damp = rv->rv.damping, lvl = rv->rv.level;
    f32 wet = PPC_FMULS(lvl, lbl_8027C554.v), dry = PPC_FSUBS(lbl_8027C554.v, wet);
    f32 c0 = cc[0].v, c1 = cc[1].v, c2 = cc[2].v, lp = lpp->v;
    s32 pdt = rv->rv.preDelayTime;
    u32 pdend = ((u32)pdt - 1) << 2;
    s32 in0 = cl[0].inPoint, out0 = cl[0].outPoint, in1 = cl[1].inPoint, out1 = cl[1].outPoint, in2 = cl[2].inPoint,
        out2 = cl[2].outPoint;
    f32 last0 = cl[0].lastOutput, last1 = cl[1].lastOutput, last2 = cl[2].lastOutput;
    s32 len0 = cl[0].length, len1 = cl[1].length, len2 = cl[2].length;
    u32 buf0 = cl[0].inputs, buf1 = cl[1].inputs, buf2 = cl[2].inputs;
    s32 ain0 = al[0].inPoint, aout0 = al[0].outPoint, ain1 = al[1].inPoint, aout1 = al[1].outPoint, ain2 = al[2].inPoint,
        aout2 = al[2].outPoint;
    f32 alast0 = al[0].lastOutput, alast1 = al[1].lastOutput, alast2 = al[2].lastOutput;
    s32 alen0 = al[0].length, alen1 = al[1].length, alen2;
    f32 x = rv_i2f(sptr[0].v), nx = 0, in, t, s8, s9;
    u32 i = 0;

    /* O7: el lote hasta donde pueda; la vía de siempre sigue desde la muestra i con el mismo estado */
    if (mx_o7_on()) {
        RvPar P;
        RvEst E;

        mx_o7_cuenta[MX_O7_LLAMADAS]++;
        P.buf[0] = buf0, P.buf[1] = buf1, P.buf[2] = buf2, P.len[0] = (u32)len0, P.len[1] = (u32)len1, P.len[2] = (u32)len2;
        P.ab[0] = al[0].inputs, P.ab[1] = al[1].inputs, P.ab[2] = al[2].inputs;
        P.alen[0] = (u32)alen0, P.alen[1] = (u32)alen1, P.alen[2] = (u32)al[2].length;
        P.c[0] = c0, P.c[1] = c1, P.c[2] = c2, P.coef = coef, P.damp = damp, P.wet = wet, P.dry = dry, P.k03 = lbl_8027C550.v;
        P.pdt = pdt, P.pdline = pdl->v, P.pdend = pdend + pdl->v, P.pdp = pdp;
        E.in[0] = in0, E.in[1] = in1, E.in[2] = in2, E.out[0] = out0, E.out[1] = out1, E.out[2] = out2;
        E.ain[0] = ain0, E.ain[1] = ain1, E.ain[2] = ain2, E.aout[0] = aout0, E.aout[1] = aout1, E.aout[2] = aout2;
        E.last[0] = last0, E.last[1] = last1, E.last[2] = last2, E.alast[0] = alast0, E.alast[1] = alast1, E.alast[2] = alast2;
        E.lp = lp, E.x = x;
        if (kk > 2 || !rv_guarda(&P, &E, ra, GADDR(sptr))) { /* k: el canal (0-2); otro saldría de la estructura */
            mx_o7_cuenta[MX_O7_GUARDA]++;
            mx_o7_cuenta[MX_O7_MUESTRAS_LENTAS] += 160;
        } else {
            i = rv_lote(&P, &E, sptr);
            in0 = E.in[0], in1 = E.in[1], in2 = E.in[2], out0 = E.out[0], out1 = E.out[1], out2 = E.out[2];
            ain0 = E.ain[0], ain1 = E.ain[1], ain2 = E.ain[2], aout0 = E.aout[0], aout1 = E.aout[1], aout2 = E.aout[2];
            last0 = E.last[0], last1 = E.last[1], last2 = E.last[2], alast0 = E.alast[0], alast1 = E.alast[1], alast2 = E.alast[2];
            lp = E.lp;
            if (i == 160) {
                mx_o7_cuenta[MX_O7_RAPIDAS]++;
            } else {
                mx_o7_cuenta[MX_O7_CAIDAS]++;
                mx_o7_cuenta[MX_O7_MUESTRAS_LENTAS] += 160 - i;
                x = rv_i2f(sptr[i].v); /* la de la vía de siempre (nadie ha escrito sptr[i]) */
            }
        }
    }
    for (; i < 160; i++) {
        u32 ab;

        in = x;
        if (pdt != 0) { /* el retardo previo: sale lo que había y entra la muestra */
            u32 line = pdl->v, p = pdp->v, end = pdend + line;

            p += 4;
            in = RV_F(p - 4, 0);
            RV_F(p - 4, 0) = x;
            if (p == end) p = line;
            pdp->v = p;
        }
        s8 = PPC_FMADDS(c0, last0, in);
        if (i < 159) nx = rv_i2f(sptr[i + 1].v);
        s9 = PPC_FMADDS(c1, last1, in);
        RV_F(buf0, in0) = s8;
        in0 += 4;
        RV_F(buf1, in1) = s9;
        t = RV_F(buf0, out0);
        out0 += 4;
        last1 = RV_F(buf1, out1);
        in1 += 4;
        out1 += 4;
        last0 = t;
        t = PPC_FADDS(t, last1);
        if (in0 == len0) in0 = 0;
        s8 = PPC_FMADDS(c2, last2, in);
        if (out0 == len0) out0 = 0;
        RV_F(buf2, in2) = s8;
        in2 += 4;
        if (in1 == len1) in1 = 0;
        last2 = RV_F(buf2, out2);
        out2 += 4;
        if (out1 == len1) out1 = 0;
        t = PPC_FADDS(t, last2);
        ab = al[0].inputs;
        s9 = PPC_FMADDS(coef, alast0, t);
        if (in2 == len2) in2 = 0;
        if (out2 == len2) out2 = 0;
        RV_F(ab, ain0) = s9;
        t = PPC_FNMSUBS(coef, s9, alast0);
        ain0 += 4;
        alast0 = RV_F(ab, aout0);
        aout0 += 4;
        ab = al[1].inputs;
        s8 = PPC_FMADDS(coef, alast1, t);
        if (ain0 == alen0) ain0 = 0;
        RV_F(ab, ain1) = s8;
        t = PPC_FNMSUBS(coef, s8, alast1);
        ain1 += 4;
        if (aout0 == alen0) aout0 = 0;
        alast1 = RV_F(ab, aout1);
        t = PPC_FMULS(t, lbl_8027C550.v);
        aout1 += 4;
        t = PPC_FMADDS(damp, lp, t);
        if (ain1 == alen1) ain1 = 0;
        ab = al[2].inputs;
        s9 = PPC_FMADDS(coef, alast2, t);
        lp = t;
        if (aout1 == alen1) aout1 = 0;
        RV_F(ab, ain2) = s9;
        t = PPC_FNMSUBS(coef, s9, alast2);
        alen2 = al[2].length;
        s8 = PPC_FMULS(dry, x);
        alast2 = RV_F(ab, aout2);
        ain2 += 4;
        aout2 += 4;
        t = PPC_FMADDS(wet, t, s8);
        if (ain2 == alen2) ain2 = 0;
        if (aout2 == alen2) aout2 = 0;
        sptr[i].v = PPC_FCTIWZ(t);
        x = nx;
    }
    cl = DP(_SND_REVHI_DELAYLINE, ra + 0xB4 + kk * 3 * 0x14);
    cl[0].inPoint = in0, cl[0].outPoint = out0, cl[1].inPoint = in1, cl[1].outPoint = out1, cl[2].inPoint = in2, cl[2].outPoint = out2;
    cl[0].lastOutput = last0, cl[1].lastOutput = last1, cl[2].lastOutput = last2;
    al[0].inPoint = ain0, al[0].outPoint = aout0, al[1].inPoint = ain1, al[1].outPoint = aout1, al[2].inPoint = ain2,
    al[2].outPoint = aout2;
    al[0].lastOutput = alast0, al[1].lastOutput = alast1, al[2].lastOutput = alast2;
    lpp->v = lp;
}

/* ---- ReverbHICallback ---- */
/* canal 0: la diafonía (si no es 0, también con NaN) con inicio 0,5·diafonía y fin 1 − inicio, y su reverb; luego los canales 1 y 2 */
void ReverbHICallback(gs32* left, gs32* right, gs32* surround, SND_AUX_REVERBHI* rev) {
    u8 i;

    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0: {
            f32 ct = rev->rv.crosstalk;

            if (lbl_8027C518.v != ct) {
                f32 s = PPC_FMULS(lbl_8027C558.v, ct);

                DoCrossTalk(left, right, s, PPC_FSUBS(lbl_8027C51C.v, s));
            }
            HandleReverb(left, rev, 0);
            break;
        }
        case 1: HandleReverb(right, rev, 1); break;
        case 2: HandleReverb(surround, rev, 2); break;
        }
    }
}
