/* RKO (19/11/26 13:23) — T8.14 (C): prototipos del C del port de snd3d.c, reverb.c, reverb_fx.c y delay_fx.c (port/src/musyx/).
 * Los shims de T5.58 de las 7 que tenían, en mx_port.h (mxs_*). Convención de mx_hw.h: punteros que la función desreferencia → puntero del host (DP); el «user»
 * de los callbacks auxiliares, u32 de consola (lo pasa salHandleAuxProcessing por GFNCALL); los «bool» de MusyX, u32. Las locales del
 * DOL llevan la dirección en el nombre (CalcEmitter_801F62BC). */
#ifndef SCON4_MUSYX_MX_S3D_H
#define SCON4_MUSYX_MX_S3D_H

#include "musyx/mx_tipos.h"

/* snd3d.c */
void CalcEmitter_801F62BC(SND_EMITTER* em, gf32* vol, gf32* doppler, gf32* xPan, gf32* yPan, gf32* zPan, gf32* lpfFactor);
void s3dKillEmitterByFXID(FX_TAB* fxTab, u32 num);
u32 AddStartingEmitter(SND_EMITTER* em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 pitch, f32 lpfFactor);
void StartContinousEmitters(void);
void s3dHandle(void);
void s3dInit(u32 flags);

/* reverb.c */
u32 ReverbHICreate(_SND_REVHI_WORK* rev, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay, f32 crosstalk);
u32 ReverbHIModify(_SND_REVHI_WORK* rev, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay, f32 crosstalk);
void DoCrossTalk(gs32* a, gs32* b, f32 start, f32 end);
void HandleReverb(gs32* sptr, SND_AUX_REVERBHI* rv, s32 k);
void ReverbHICallback(gs32* left, gs32* right, gs32* surround, SND_AUX_REVERBHI* rev);

/* reverb_fx.c */
void sndAuxCallbackReverbHI(u8 reason, SND_AUX_INFO* info, u32 user);
u32 sndAuxCallbackUpdateSettingsReverbHI(SND_AUX_REVERBHI* rev);
u32 sndAuxCallbackPrepareReverbHI(SND_AUX_REVERBHI* rev);

/* delay_fx.c */
void sndAuxCallbackDelay(u8 reason, SND_AUX_INFO* info, u32 user);
u32 sndAuxCallbackUpdateSettingsDelay(SND_AUX_DELAY* delay);
u32 sndAuxCallbackPrepareDelay(SND_AUX_DELAY* delay);
u32 sndAuxCallbackShutdownDelay(SND_AUX_DELAY* delay);

#endif
