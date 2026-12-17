/* RKO (19/11/26 02:24) — T8.11 (A): prototipos del C del port de synthmacros.c (port/src/musyx/synthmacros.c; bloques de A, B y C; el resto de las
 * órdenes, T8.12) y las variables del DOL de la TU, más lo que llaman de otras TU sin C. Convención de mx_hw.h: punteros de consola que la
 * función desreferencia → puntero del host; u8/u16 donde el asm del llamado hace clrlwi. Las órdenes mcmd* reciben el cstep estático de
 * macHandleActive (lbl_80277B90) como puntero. B y C: si añadís algo aquí, avisad en build/t811/AVISOS.md. */
#ifndef SCON4_MUSYX_MX_MACROS_H
#define SCON4_MUSYX_MX_MACROS_H

#include "musyx/mx_synth.h"
#include "musyx/mx_tipos.h"

/* ---- .sbss de synthmacros.c en el DOL ---- */
extern MSTEP lbl_80277B90;                 /* cstep (estático de macHandleActive) */
extern mx_gu64 lbl_80277B98;               /* u64 macRealTime (palabra alta en 0x80277B98, baja en 0x80277B9C) */
extern GPTR(SYNTH_VOICE) lbl_80277BA0;     /* macTimeQueueRoot (ordenada por wait) */
extern GPTR(SYNTH_VOICE) lbl_80277BA4;     /* macActiveMacroRoot */
extern gu8 lbl_80277BA8;                   /* DebugMacroSteps */

/* ---- A: el núcleo ---- */
void macHandleActive(SYNTH_VOICE* svoice);
void macHandle(u32 deltaTime);
void TimeQueueAdd(SYNTH_VOICE* svoice);
void macMakeActive(SYNTH_VOICE* svoice);
void macMakeInactive(SYNTH_VOICE* svoice, MAC_STATE newState);

/* ---- B (macStart, macInit y macSetExternalKeyoff, en mx_synth.h) ---- */
void macSampleEndNotify(SYNTH_VOICE* svoice);
void macSetPedalState(SYNTH_VOICE* svoice, u32 state);
u32 mcmdWait(SYNTH_VOICE* svoice, MSTEP* cstep);
u32 mcmdGosub(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdLoop(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdPlayMacro(SYNTH_VOICE* svoice, MSTEP* cstep);
u32 mcmdAddKey(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdStartSample(SYNTH_VOICE* svoice, MSTEP* cstep);

/* ---- C ---- */
void mcmdVibrato(SYNTH_VOICE* svoice, MSTEP* cstep);
void DoSetPitch(SYNTH_VOICE* svoice);
void mcmdSetADSR(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdSetADSRFromCtrl(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdSetPitchADSR(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdSetPanning(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdSetSurroundPanning(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdScaleVolume(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdEnvelope(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdFadeIn(SYNTH_VOICE* svoice, MSTEP* cstep);
u32 mcmdRandomKey(SYNTH_VOICE* svoice, MSTEP* cstep);                  /* devuelve lo de mcmdWait (r3 intacto; C) */

/* ---- T8.12 (A) ---- */
/* RKO (19/11/26 07:23) — T8.12 (A): con C desde T8.12; varGet (s16) la llama también snd_midictrl.c */
s16 varGet(SYNTH_VOICE* svoice, u32 ctrl, u8 index);
void mcmdVolumeSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdPanningSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdPitchWheelSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdModWheelSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdPedalSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdPortamentoSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdReverbSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdPreAuxASelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdPreAuxBSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdPostAuxBSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdSurroundPanningSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdDopplerSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdTremoloSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdFilterSwitchSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdFilterParameterSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdAuxAFXSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdAuxBFXSelect(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdPortamento(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdVarCalculation(SYNTH_VOICE* svoice, MSTEP* cstep, u8 op);
void mcmdIfVarCompare(SYNTH_VOICE* svoice, MSTEP* cstep, u8 cmp);
void mcmdSendMessage(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdGetVID(SYNTH_VOICE* svoice, MSTEP* cstep);
void mcmdSetKeyGroup(SYNTH_VOICE* svoice, MSTEP* cstep);

/* ---- de otras TU sin C ---- */
u16 sndRand(void);                                          /* snd_math.c */
void sndConvertMs(gu32* time);                              /* snd_service.c */
u8 inpGetMidiLastNote(u8 midi, u8 midiSet);                 /* snd_midictrl.c */
u32 inpGetChannelDefaults(u8 midi, u8 midiSet);             /* CHANNEL_DEFAULTS* (empaquetada: lpf* desalineados) */
u16 inpGetModulation(SYNTH_VOICE* svoice);
void inpSetExCtrl(SYNTH_VOICE* svoice, u8 ctrl, s16 v);

#endif
