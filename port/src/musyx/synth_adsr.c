/* RKO (19/11/26 07:13) — T8.12 (orq): esqueleto; C del port de musyx/synth_adsr.c (0x801F0904-0x801F10C4), las envolventes ADSR de MusyX. NO casa con
 * libs/musyx (95,6 %): el C sale del asm del DOL (libs/musyx, guía de nombres). Dueño: B.
 * RKO (19/11/26 07:22) — T8.12 (B): las 7 funciones, escritas desde el asm (build/G4NJDA/asm/musyx/synth_adsr.s), instrucción a instrucción;
 * libs/musyx/src/musyx/runtime/synth_adsr.c (AxioDL, MIT) solo para los nombres. Diferencias con libs/musyx que manda el asm:
 * adsrConvertTimeCents llama a pow (doble, la de MSL) y no a powf; las divisiones son divwu (sin signo) aunque los campos sean s32; los
 * desplazamientos del volumen y de su paso, srawi (con signo). ADSR_VARS (mx_tipos.h): +0x0 mode (0 lineal, 1 DLS/dB), +0x1 state (0
 * inicio, 1 ataque, 2 caída, 3 sostenimiento, 4 liberación), +0x4 cnt, +0x8 currentVolume, +0xC currentIndex, +0x10 currentDelta, +0x14
 * aTime, +0x18 dTime, +0x1C sLevel (u16), +0x20 rTime, +0x24 cutOff, +0x26 aMode.
 * Las tablas se leen de la RAM de consola con su dirección, como el asm, también fuera de rango: dspAttenuationTab (lbl_8021DE50, 194 u16;
 * el índice solo se recorta por abajo) y dspScale2IndexTab (1024 u8; índice currentVolume >> 21 con signo). La aritmética del volumen, del
 * índice y del paso da la vuelta en 32 bits (u32), como add/neg/subf. */
#include "musyx/mx_adsr.h"
#include "musyx/mx_port.h"
#include "guest/ppcfp.h"

double msl_pow(double x, double y);   /* os/msl_math.c: la pow de MSL, la que llama el asm */

extern gu16 lbl_8021DE50[194];        /* dspAttenuationTab */
extern gu8 dspScale2IndexTab[1024];
extern gf64 lbl_8027C420;             /* 2.0 */
extern gf32 lbl_8027C428;             /* 1.2715658e-08 = 1 / (1200 · 65536) */
extern gf32 lbl_8027C42C;             /* 1000.0 */
extern gf32 lbl_8027C438;             /* 3.238342e-04 */

/* dspAttenuationTab[max(193 - ((currentIndex + 0x8000) >> 16), 0)] << 16 (addis/addi, srawi, subfic y el max de srawi/andc) */
static s32 adsr_vol_de_indice(s32 idx) {
    s32 i = 193 - ((s32)((u32)idx + 0x8000u) >> 16);

    if (i < 0) i = 0;
    return (s32)((u32)DP(gu16, GADDR(lbl_8021DE50) + (u32)i * 2)->v << 16);
}

/* 1000 · 2^(tc / (1200 · 65536)) en milisegundos: tc a simple (fsubs), fmuls, pow doble de MSL, frsp, fmuls y __cvt_fp2unsigned */
u32 adsrConvertTimeCents(s32 tc) {
    f32 e = PPC_FMULS(lbl_8027C428.v, (f32)tc);
    f32 p = PPC_FRSP(msl_pow(lbl_8027C420.v, e));

    return PPC_FP2U(PPC_FMULS(lbl_8027C42C.v, p));
}

/* el paso al estado siguiente (y los que se saltan por tiempo 0 o sostenimiento 0); TRUE si la envolvente acaba (volumen 0). Un modo
 * distinto de 0 y 1, o un estado 3 o > 4, no toca nada y devuelve FALSE. */
u32 salChangeADSRState(ADSR_VARS* adsr) {
    u32 done = 0;

    switch (adsr->mode) {
    case 0: /* lineal */
        switch (adsr->state) {
        case 0:
            adsr->cnt = adsr->data.dls.aTime;
            if (adsr->cnt != 0) {
                adsr->state = 1;
                adsr->currentVolume = 0;
                adsr->currentDelta = (s32)(0x7FFF0000u / adsr->data.dls.aTime);
                break;
            }
            /* fallthrough */
        case 1:
            adsr->cnt = adsr->data.dls.dTime;
            if (adsr->cnt != 0) {
                adsr->state = 2;
                adsr->currentVolume = 0x7FFF0000;
                adsr->currentDelta = (s32)(0u - (0x7FFF0000u - ((u32)adsr->data.dls.sLevel << 16)) / adsr->data.dls.dTime);
                break;
            }
            /* fallthrough */
        case 2:
            if (adsr->data.dls.sLevel != 0) {
                adsr->state = 3;
                adsr->currentVolume = (s32)((u32)adsr->data.dls.sLevel << 16);
                adsr->currentDelta = 0;
                break;
            }
            /* fallthrough */
        case 4:
            adsr->currentVolume = 0;
            done = 1;
            break;
        default:
            break;
        }
        break;
    case 1: /* DLS (dB) */
        switch (adsr->state) {
        case 0:
            adsr->cnt = adsr->data.dls.aTime;
            if (adsr->cnt != 0) {
                adsr->state = 1;
                if (adsr->data.dls.aMode == 0) {
                    adsr->currentVolume = 0;
                    adsr->currentDelta = (s32)(0x7FFF0000u / adsr->cnt);
                } else {
                    adsr->currentIndex = 0;
                    adsr->currentVolume = 0;
                    adsr->currentDelta = (s32)(0xC10000u / adsr->cnt);
                }
                break;
            }
            /* fallthrough */
        case 1:
            /* (0xC1 - sLevel) en 32 bits (subfic), << 16 y / 0xC1 (mulhwu y srwi: exacta para todo sLevel), por dTime y >> 16 sin signo */
            adsr->cnt = (adsr->data.dls.dTime * (((0xC1u - adsr->data.dls.sLevel) << 16) / 0xC1u)) >> 16;
            if (adsr->cnt != 0) {
                adsr->state = 2;
                adsr->currentVolume = 0x7FFF0000;
                adsr->currentIndex = 0xC10000;
                adsr->currentDelta = (s32)(0u - ((0xC1u - adsr->data.dls.sLevel) << 16) / adsr->cnt);
                break;
            }
            /* fallthrough */
        case 2:
            if (adsr->data.dls.sLevel != 0) {
                adsr->state = 3;
                adsr->currentIndex = (s32)((u32)adsr->data.dls.sLevel << 16);
                adsr->currentVolume = adsr_vol_de_indice(adsr->currentIndex);
                adsr->currentDelta = 0;
                break;
            }
            /* fallthrough */
        case 4:
            adsr->currentVolume = 0;
            done = 1;
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return done;
}

/* estado 0 y salChangeADSRState */
u32 adsrSetup(ADSR_VARS* adsr) {
    adsr->state = 0;
    return salChangeADSRState(adsr);
}

/* liberación en rtime pasos: lineal, volumen / rtime (divwu) por paso; DLS, la cuenta sale del índice (en ataque lineal, el índice del
 * volumen por dspScale2IndexTab) · 3.238342e-4 · rtime en simple, >> 12. Con cuenta 0: cnt = 1, paso 0 (DLS, también índice y volumen a
 * 0) y TRUE. Otro modo: nada y FALSE. */
u32 adsrStartRelease(ADSR_VARS* adsr, u32 rtime) {
    switch (adsr->mode) {
    case 0:
        adsr->state = 4;
        adsr->cnt = rtime;
        if (rtime == 0) {
            adsr->cnt = 1;
            adsr->currentDelta = 0;
            return 1;
        }
        adsr->currentDelta = (s32)(0u - (u32)adsr->currentVolume / rtime);
        break;
    case 1:
        if (adsr->data.dls.aMode == 0 && adsr->state == 1)
            adsr->currentIndex =
                (s32)((0xC1u - DP(gu8, GADDR(dspScale2IndexTab) + (u32)(adsr->currentVolume >> 21))->v) << 16);
        adsr->cnt = PPC_FP2U(PPC_FMULS(PPC_FMULS(lbl_8027C438.v, (f32)adsr->currentIndex), (f32)rtime)) >> 12;
        adsr->state = 4;
        if (adsr->cnt == 0) {
            adsr->cnt = 1;
            adsr->currentVolume = 0;
            adsr->currentIndex = 0;
            adsr->currentDelta = 0;
            return 1;
        }
        adsr->currentDelta = (s32)(0u - (u32)adsr->currentIndex / adsr->cnt);
        break;
    default:
        break;
    }
    return 0;
}

/* adsrStartRelease con su rTime (el asm la lleva incrustada, rTime leído antes de mirar el modo); otro modo, FALSE */
u32 adsrRelease(ADSR_VARS* adsr) {
    if (adsr->mode >= 2) return 0;
    return adsrStartRelease(adsr, adsr->data.dls.rTime);
}

/* un paso de la envolvente: *adsr_start = volumen de antes >> 16 y *adsr_delta = el cambio >> 21 (con el signo fuera del desplazamiento);
 * al acabar la cuenta, salChangeADSRState (su resultado). En sostenimiento, el volumen y paso 0. Otro modo, nada y FALSE. */
u32 adsrHandle(ADSR_VARS* adsr, gu16* adsr_start, gu16* adsr_delta) {
    u32 done = 0;
    s32 old, d;

    switch (adsr->mode) {
    case 0:
        if (adsr->state == 3) {
            adsr_start->v = (u16)(adsr->currentVolume >> 16);
            adsr_delta->v = 0;
            break;
        }
        old = adsr->currentVolume;
        adsr->currentVolume = (s32)((u32)old + (u32)adsr->currentDelta);
        adsr_start->v = (u16)(old >> 16);
        d = adsr->currentDelta;
        if (d >= 0) adsr_delta->v = (u16)(d >> 21);
        else adsr_delta->v = (u16)(0u - (u32)((s32)(0u - (u32)d) >> 21));
        if (--adsr->cnt == 0) done = salChangeADSRState(adsr);
        break;
    case 1:
        if (adsr->state == 3) {
            adsr_start->v = (u16)(adsr->currentVolume >> 16);
            adsr_delta->v = 0;
            break;
        }
        old = adsr->currentVolume;
        if (adsr->data.dls.aMode == 0 && adsr->state == 1) {
            adsr->currentVolume = (s32)((u32)old + (u32)adsr->currentDelta);
        } else {
            adsr->currentIndex = (s32)((u32)adsr->currentIndex + (u32)adsr->currentDelta);
            adsr->currentVolume = adsr_vol_de_indice(adsr->currentIndex);
        }
        adsr_start->v = (u16)(old >> 16);
        d = (s32)((u32)adsr->currentVolume - (u32)old);
        if (d >= 0) adsr_delta->v = (u16)(d >> 21);
        else adsr_delta->v = (u16)(0u - (u32)((s32)(0u - (u32)d) >> 21));
        if (--adsr->cnt == 0) done = salChangeADSRState(adsr);
        break;
    default:
        break;
    }
    return done;
}

/* 15 pasos de adsrHandle (el tic de baja precisión); TRUE en cuanto uno acaba la envolvente */
u32 adsrHandleLowPrecision(ADSR_VARS* adsr, gu16* adsr_start, gu16* adsr_delta) {
    u8 i;

    for (i = 0; i < 15; i++)
        if (adsrHandle(adsr, adsr_start, adsr_delta) != 0) return 1;
    return 0;
}
