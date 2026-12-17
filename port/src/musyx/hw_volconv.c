/* RKO (19/11/26 10:01) — T8.13 (orq): esqueleto; C del port de musyx/hw_volconv.c (0x801F5BCC-0x801F62BC): salCalcVolume. NO casa con libs/musyx (0 %):
 * el C sale del asm del DOL. Dueño: C.
 * RKO (19/11/26 10:15) — T8.13 (C): salCalcVolume DESDE EL ASM de GNT4 (libs/musyx solo para los nombres: su CalcBus/CalcBusDPL2 está incrustado y
 * con otro orden de operandos). Cada fmuls/fadds/fsubs con sus operandos en el orden del asm (frA decide el NaN; --strict-nan), las
 * conversiones u32 → float con la resta de 2^52 en fsubs (un redondeo a simple), float → u32 con __cvt_fp2unsigned (PPC_FP2U: NaN → -1)
 * y fmod de MSL (msl_fmod, doble) con frsp. Las tablas se leen en 32 bits (base + i·4, sin tope: un volumen > 1 o NaN lee fuera, como
 * en la consola): la de volumen, dspDLSVolTab (lbl_8021E3D4) o, con voltab_index 0, musyx_vol_tab (lbl_80220038, 129 floats), y detrás
 * de esta los dos panoramas de 4 floats (pan_tab en +0x204, pan_tab_dpl2 en +0x214). Escribe los 9 floats de SAL_VOLINFO en los dos
 * caminos, en el orden del asm. Nada mira el interruptor (mx_port.h). */
#include "musyx/mx_port.h"
#include "musyx/mx_math.h"
#include "guest/ppcfp.h"

f64 msl_fmod(f64 x, f64 y); /* os/msl_math.c: fmod de MSL (el asm llama a la del DOL) */

extern gf32 lbl_8021E3D4[131];  /* dspDLSVolTab */
extern gf32 lbl_80220038[138];  /* musyx_vol_tab[129], pan_tab[4] (+0x204), pan_tab_dpl2[4] (+0x214) y relleno */
extern const gf32 lbl_8027C448; /* 127 */
extern const gf32 lbl_8027C44C; /* 1 */
extern const gf32 lbl_8027C450; /* 0,7079 (−3 dB del surround) */
extern const gf32 lbl_8027C460; /* 2,4220301e-07 ≈ 2/0x7F0000: pan de 0..0x7F0000 a 0..2 */
extern const gf64 lbl_8027C468; /* 1.0 (doble, el divisor de fmod) */
extern const gf32 lbl_8027C470; /* 2 */
extern const gf32 lbl_8027C474; /* 0,76604 (ITD) */
extern const gf32 lbl_8027C478; /* 0 */

/* float i de una tabla en base + i·4 (32 bits) */
static f32 tab(u32 base, u32 i) { return DP(gf32, base + (i << 2))->v; }

/* (1 − f)·tab[i] + f·tab[i + 1] */
static f32 interp(u32 base, u32 i, f32 f) {
    return PPC_FADDS(PPC_FMULS(PPC_FSUBS(lbl_8027C44C.v, f), tab(base, i)), PPC_FMULS(f, tab(base + 4, i)));
}

/* parte fraccionaria (fmod de MSL + frsp) */
static f32 frac(f32 x) { return PPC_FRSP(msl_fmod(x, lbl_8027C468.v)); }

/* volumen por la tabla: v127 = 127·vol; i = fp2u(v127) y la fracción v127 − (float)i */
static f32 vol_tab(u32 vt, f32 v127) {
    u32 i = PPC_FP2U(v127);

    return interp(vt, i, PPC_FSUBS(v127, PPC_FRSP((f64)i)));
}

typedef struct {
    f32 pan_f, span_f, pan_fm, span_fm, rpan_f, rpan_fm;
    u32 pan_i, span_i, pan_im, span_im, rpan_i, rpan_im;
} PanInfo;

/* un bus (desplazamientos de L, R y S en SAL_VOLINFO): S = 0,7079·(vs·sp), m = vs·spm, R = m·pan, L = m·panm (los S, R, L en ese orden) */
static void bus(u32 vt, u32 pt, f32 v127, const PanInfo* pi, SAL_VOLINFO* vi, u32 ol, u32 orr, u32 os) {
    f32 vs = vol_tab(vt, v127), m;

    DP(gf32, GADDR(vi) + os)->v = PPC_FMULS(lbl_8027C450.v, PPC_FMULS(vs, interp(pt, pi->span_i, pi->span_f)));
    m = PPC_FMULS(vs, interp(pt, pi->span_im, pi->span_fm));
    DP(gf32, GADDR(vi) + orr)->v = PPC_FMULS(m, interp(pt, pi->pan_i, pi->pan_f));
    DP(gf32, GADDR(vi) + ol)->v = PPC_FMULS(m, interp(pt, pi->pan_im, pi->pan_fm));
}

void salCalcVolume(u8 voltab_index, SAL_VOLINFO* vi, f32 vol, u32 pan, u32 span, f32 auxa, f32 auxb, u32 itd, u32 dpl2) {
    u32 vt = voltab_index != 0 ? GADDR(lbl_8021E3D4) : GADDR(lbl_80220038);
    u32 pt = GADDR(lbl_80220038) + 0x204, ptd = GADDR(lbl_80220038) + 0x214;
    f32 p, sp, t, vs, a, m;
    PanInfo pi;

    if (pan == 0x800000) {
        pan = 0;
        span = 0x7F0000;
    }
    pan = pan <= 0x10000 ? 0 : pan - 0x10000; /* subfc/addze/andc, sin saltos */
    span = span <= 0x10000 ? 0 : span - 0x10000;
    p = PPC_FMULS(lbl_8027C460.v, PPC_FRSP((f64)pan));
    sp = PPC_FMULS(lbl_8027C460.v, PPC_FRSP((f64)span));

    if (dpl2 != 0) { /* el panorama trasero, antes del ITD */
        pi.rpan_f = frac(p);
        pi.rpan_i = PPC_FP2U(p);
        t = PPC_FSUBS(lbl_8027C470.v, p);
        pi.rpan_fm = frac(t);
        pi.rpan_im = PPC_FP2U(t);
    }
    if (itd != 0) p = PPC_FADDS(lbl_8027C44C.v, PPC_FMULS(lbl_8027C474.v, PPC_FSUBS(p, lbl_8027C44C.v)));
    pi.pan_f = frac(p);
    pi.pan_i = PPC_FP2U(p);
    pi.span_f = frac(sp);
    pi.span_i = PPC_FP2U(sp);
    p = PPC_FSUBS(lbl_8027C470.v, p);
    sp = PPC_FSUBS(lbl_8027C470.v, sp);
    pi.pan_fm = frac(p);
    pi.pan_im = PPC_FP2U(p);
    pi.span_fm = frac(sp);
    pi.span_im = PPC_FP2U(sp);

    if (dpl2 == 0) {
        bus(vt, pt, PPC_FMULS(lbl_8027C448.v, vol), &pi, vi, 0x0, 0x4, 0x8);
        bus(vt, pt, PPC_FMULS(lbl_8027C448.v, auxa), &pi, vi, 0xC, 0x10, 0x14);
        bus(vt, pt, PPC_FMULS(lbl_8027C448.v, auxb), &pi, vi, 0x18, 0x1C, 0x20);
        return;
    }
    /* DPL2: R y L como un bus; el auxiliar B lleva la parte trasera, vs·sp por el panorama de pan_tab_dpl2 (y pan_tab[i + 1]) */
    vs = vol_tab(vt, PPC_FMULS(lbl_8027C448.v, vol));
    a = PPC_FMULS(vs, interp(pt, pi.span_i, pi.span_f));
    m = PPC_FMULS(vs, interp(pt, pi.span_im, pi.span_fm));
    vi->volR = PPC_FMULS(m, interp(pt, pi.pan_i, pi.pan_f));
    vi->volL = PPC_FMULS(m, interp(pt, pi.pan_im, pi.pan_fm));
    vi->volAuxBR = PPC_FMULS(a, PPC_FADDS(PPC_FMULS(PPC_FSUBS(lbl_8027C44C.v, pi.rpan_f), tab(ptd, pi.rpan_i)),
                                          PPC_FMULS(pi.rpan_f, tab(pt + 4, pi.rpan_i))));
    vi->volAuxBL = PPC_FMULS(a, PPC_FADDS(PPC_FMULS(PPC_FSUBS(lbl_8027C44C.v, pi.rpan_fm), tab(ptd, pi.rpan_im)),
                                          PPC_FMULS(pi.rpan_fm, tab(pt + 4, pi.rpan_im))));
    bus(vt, pt, PPC_FMULS(lbl_8027C448.v, auxa), &pi, vi, 0xC, 0x10, 0x14);
    vi->volS = lbl_8027C478.v;
    vi->volAuxBS = lbl_8027C478.v;
}
