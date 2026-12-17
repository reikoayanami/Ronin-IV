/* RKO (18/11/26 20:34) — T8.9 (C): prototipos del C del port de hw_dolphin.c (port/src/musyx/hw_dolphin.c; convención de mx_hw.h y mx_port.h: punteros a
 * función como u32 de consola). Las locales del DOL llevan su dirección en el nombre (gnames). */
#ifndef SCON4_MUSYX_MX_DOLPHIN_H
#define SCON4_MUSYX_MX_DOLPHIN_H

#include "musyx/mx_tipos.h"

void salCallback_801FBF80(void);              /* local: la interrupción de la AI DMA */
void dspInitCallback_801FC028(void* task);    /* local: DSP_INIT */
void dspResumeCallback_801FC038(void* task);  /* local: DSP_RESUME */
void dspDoneCallback_801FC09C(void* task);    /* local */
u32 salInitAi(u32 callback, u32 flags, gu32* outFreq);
void salStartAi(void);                        /* el asm deja en r3 lo de AIStartDMA (void): nadie lo mira */
void* salAiGetDest(void);
u32 salInitDsp(u32 flags);                    /* el asm no lee el argumento (hwInit le pasa sus banderas) */
void salCtrlDsp(void* dest);
u32 salGetStartDelay(void);
void hwInitIrq(void);
void hwEnableIrq(void);
void hwDisableIrq(void);
void hwIRQEnterCritical(void);
void hwIRQLeaveCritical(void);

#endif
