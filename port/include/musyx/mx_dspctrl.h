/* RKO (19/11/26 10:08) — T8.13 (B): prototipos del C del port de hw_dspctrl.c (port/src/musyx/hw_dspctrl.c): el control de la DSP de MusyX
 * (estudios, voces de la DSP, depop, orden de voces, auxiliares; y salBuildCommandList, de A). Convención de mx_port.h/mx_hw.h:
 * punteros de consola que la función desreferencia → puntero del host (DP); punteros a función → u32 de consola (GFNCALL). Las
 * locales del DOL llevan su dirección en el nombre (gnames.h). Las que ya están en mx_hw.h (salInitDspCtrl, salHandleAuxProcessing,
 * salActivateVoice) se repiten aquí idénticas. */
#ifndef SCON4_MUSYX_MX_DSPCTRL_H
#define SCON4_MUSYX_MX_DSPCTRL_H

#include "musyx/mx_tipos.h"

/* ---- variables del DOL de hw_dspctrl.c (y las de hw_dolphin/HARDWARE que se usan aquí) ---- */
extern gu8 salNumVoices;
extern gu8 salMaxStudioNum;
extern gu8 salAuxFrame;
extern gu32 salMessageCallback;          /* SND_MESSAGE_CALLBACK */
extern gu32 dspARAMZeroBuffer_80277BD8;  /* .sbss local (dspARAMZeroBuffer) */
extern gu32 dspCmdList;                  /* u16*  */
extern gu32 dspSurround;                 /* s32*  */
extern gu32 dspITDBuffer;                /* s16*  */
extern gu32 dspHrtfHistoryBuffer;        /* s16*  */
extern gu32 dspVoice;                    /* DSPvoice* (salNumVoices × 0xF8 B, en el montón) */
extern DSPstudioinfo dspStudio[8];       /* 0xBC B cada uno */

/* ---- el SDK (os/aram.c los dos primeros; los NoSync aún sin C: stub UNIMPL, en el híbrido el asm) ---- */
void DCFlushRange(void* addr, u32 nBytes);
void DCInvalidateRange(void* addr, u32 nBytes);
void DCFlushRangeNoSync(void* addr, u32 nBytes);
void DCStoreRangeNoSync(void* addr, u32 nBytes);

/* ---- hw_dspctrl.c (B) ---- */
u32 salInitDspCtrl(u8 numVoices, u8 numStudios, u32 defaultStudioDPL2);
void salInitHRTFBuffer(void);
void salActivateStudio(u8 studio, u32 isMaster, u32 type); /* type: SND_STUDIO_TYPE (0 STD, 1 DPL2), palabra entera */
/* locales del DOL que llama salBuildCommandList (A). Los punteros u16 apuntan a campos de _PB/DSPvoice (base + desplazamiento: no se
 * toma la dirección de un campo big-endian). */
u32 salCheckVolErrorAndResetDelta_801F2B78(gu16* dsp_vol, gu16* dsp_delta, gu16* last_vol, u16 targetVol, gu16* resetFlags,
                                           u16 resetMask);
void sal_setup_dspvol_801F2C6C(gu16* dsp_delta, gu16* last_vol, u16 vol);
void sal_update_hostplayinfo_801F2CB4(DSPvoice* dsp_vptr);
/* dspStart: los dos u16 Hi/Lo de un _SPB (el asm escribe un stw, a menudo sin alinear: aquí, las dos mitades); dspDelta: el u16 Delta
 * que le sigue; hostSum: el s32 de DSPhostDPop del estudio */
void DoDepopFade_801F2D28(gu16* dspStart, gs16* dspDelta, gs32* hostSum);
void HandleDepopVoice_801F2DD4(DSPstudioinfo* stp, DSPvoice* dsp_vptr);
void SortVoices_801F30E0(gu32* voices, s32 l, s32 r); /* voices: array de DSPvoice* de consola (voices$341 de salBuildCommandList) */
u32 salSynthSendMessage(DSPvoice* dsp_vptr, u32 mesg);
void salActivateVoice(DSPvoice* dsp_vptr, u8 studio);
void salDeactivateVoice(DSPvoice* dsp_vptr);
void salHandleAuxProcessing(void);

/* ---- hw_dspctrl.c (A) ---- */
/* RKO (19/11/26 10:22) — T8.13 (A): la lista de órdenes del bloque (desde salCtrlDsp, hw_dolphin.c: dest = salAiGetDest()) */
void salBuildCommandList(void* dest, u32 nsDelay);

#endif
