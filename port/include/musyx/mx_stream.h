/* RKO (19/11/26 13:14) — T8.14 (B): prototipos del C del port de seq_api.c, stream.c, synth_vsamples.c y synth_ac.c (port/src/musyx/; dueño B).
 * Convención de mx_hw.h: punteros que la función desreferencia → puntero del host (DP); direcciones que solo se guardan → u32 de
 * consola; u8/u16 donde el asm del llamado hace clrlwi. Las que ya declaraban otras TU (synth.c, synthvoice.c, synthmacros.c,
 * snd_synthapi.c, mx_hw.h) tienen aquí la misma firma. sndGetPitch y sndPitchUpOne devuelven u16 como las declara synth.c (su único
 * llamador, que solo usa los 16 bits bajos: slwi 16 / clrlwi 16); el asm deja el valor entero en r3 (validado aparte con ppcdiff). */
#ifndef SCON4_MUSYX_MX_STREAM_H
#define SCON4_MUSYX_MX_STREAM_H

#include "musyx/mx_tipos.h"

/* ---- seq_api.c ---- */
void sndSeqSpeed(u32 seqId, u16 speed);
void sndSeqContinue(u32 seqId);
void sndSeqMute(u32 seqId, u32 mask1, u32 mask2);
void sndSeqVolume(u8 volume, u16 time, u32 seqId, u8 mode);
u16 seqGetMIDIPriority(u8 set, u8 channel);
u32 seqGetInstanceForVoice(u32 vid);

/* ---- stream.c ---- */
void streamInit(void);
void streamHandle(void);
void streamCorrectLoops(void);
void streamKill(u32 voice);
void streamOutputModeChanged(void);

/* ---- synth_vsamples.c ---- */
void vsInit(void);
u32 vsSampleStartNotify(u32 voiceID);
void vsSampleEndNotify(u32 pubID);
void vsUpdateBuffer(VS_BUFFER* sb, u32 cpos);
void vsSampleUpdates(void);

/* ---- synth_ac.c ---- */
u16 sndPitchUpOne(u16 note);
u16 sndGetPitch(u8 key, u32 sInfo);

#endif
