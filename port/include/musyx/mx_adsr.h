/* RKO (19/11/26 07:21) — T8.12 (B): prototipos del C del port de synth_adsr.c (port/src/musyx/synth_adsr.c), las envolventes ADSR de MusyX. Los
 * llaman el tic del sintetizador (synth.c: adsrHandleLowPrecision, adsrRelease), las órdenes de macro (synthmacros.c: adsrSetup,
 * adsrConvertTimeCents), hwSetADSR (HARDWARE.C: adsrConvertTimeCents) y la lista de órdenes de la DSP (hw_dspctrl.c, aún en asm: adsrSetup,
 * adsrHandle, adsrStartRelease). adsr_start/adsr_delta son u16 de consola (sth). */
#ifndef SCON4_MUSYX_MX_ADSR_H
#define SCON4_MUSYX_MX_ADSR_H

#include "musyx/mx_tipos.h"

u32 adsrConvertTimeCents(s32 tc);
u32 salChangeADSRState(ADSR_VARS* adsr);
u32 adsrSetup(ADSR_VARS* adsr);
u32 adsrStartRelease(ADSR_VARS* adsr, u32 rtime);
u32 adsrRelease(ADSR_VARS* adsr);
u32 adsrHandle(ADSR_VARS* adsr, gu16* adsr_start, gu16* adsr_delta);
u32 adsrHandleLowPrecision(ADSR_VARS* adsr, gu16* adsr_start, gu16* adsr_delta);

#endif
