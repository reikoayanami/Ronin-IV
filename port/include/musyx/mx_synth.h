/* RKO (18/11/26 23:38) — T8.10 (B): prototipos del C del port de synth.c (port/src/musyx/synth.c; bloques de B y de C) y las variables del DOL de
 * synth.c que comparten los dos bloques, más lo que llaman de otras TU sin C (macros, midictrl). Convención de mx_hw.h: punteros que la
 * función desreferencia → puntero del host (DP); direcciones y punteros a función que solo se guardan → u32 de consola; u8/u16 donde el
 * asm del llamado hace clrlwi; los «bool» de MusyX (unsigned long) son u32. Las locales del DOL llevan la dirección en el nombre. */
#ifndef SCON4_MUSYX_MX_SYNTH_H
#define SCON4_MUSYX_MX_SYNTH_H

#include "musyx/mx_tipos.h"

/* u64 de la .sbss (synthRealTime), big-endian */
typedef struct DISC_STRUCT mx_gu64 { u64 v; } mx_gu64;

/* ---- variables del DOL de synth.c (las dos mitades) ---- */
extern gu32 synthTicksPerSecond_8025BF50[9][16];
extern SynthInfo synthInfo;
extern SYNTHMasterFader synthMasterFader[32];
extern gu8 synthTrackVolume[64];
extern SYNTH_JOBTAB synthJobTable_8025C9E4[32];
extern gu32 synthAuxAUser[8];
extern gu32 synthAuxACallback[8];          /* SND_AUX_CALLBACK */
extern gu32 synthAuxBUser[8];
extern gu32 synthAuxBCallback[8];
extern synthITDInfo synthITDDefault[8];
extern gs32 synthGlobalVariable[16];
extern gu8 synthJobTableIndex_80277AE9;
extern gu8 synthAuxBMIDISet[8];
extern gu8 synthAuxBMIDI[8];
extern gu8 synthAuxAMIDISet[8];
extern gu8 synthAuxAMIDI[8];
extern gu32 synthMasterFaderPauseActiveFlags;
extern gu32 synthMasterFaderActiveFlags;
extern gu32 synthFlags;
extern gu32 synthVoice;                    /* SYNTH_VOICE* (salMalloc, 0x458 B por voz) */
extern gu32 synthMessageCallback;          /* SYNTH_MESSAGE_CALLBACK */
extern gu8 synthIdleWaitActive;
extern mx_gu64 synthRealTime;
extern gu8 sndActive;

/* ---- synth.c, bloque de B ---- */
void synthSetBpm(u32 bpm, u8 set, u8 section);
u32 synthGetTicksPerSecond(SYNTH_VOICE* svoice);
void synthInitPortamento(SYNTH_VOICE* svoice);
u32 do_voice_portamento_801E3990(u8 key, u8 midi, u8 midiSet, u32 isMaster, gu32* rejected);  /* locales del DOL */
u32 StartLayer_801E3C30(u16 layerID, s16 prio, u8 maxVoices, u32 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                        u8 section, u16 step, u16 trackid, u32 vidFlag, u8 vGroup, u8 studio, u32 itd);
u32 StartKeymap_801E3FF0(u16 keymapID, s16 prio, u8 maxVoices, u32 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                         u8 section, u16 step, u16 trackid, u32 vidFlag, u8 vGroup, u8 studio, u32 itd);
u32 synthStartSound(u16 id, u8 prio, u8 max, u32 sourceID, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u8 section, u16 step,
                    u16 trackid, u8 vGroup, s16 prioOffset, u8 studio, u32 itd);
u32 synthFXStart(u16 fid, u8 key, u8 vol, u8 pan, u8 studio, u32 itd);
s32 synthCheckFXRealloc(u16 fid);
u32 synthFXSetCtrl(u32 vid, u8 ctrl, u8 value);
u32 synthFXSetCtrl14(u32 vid, u8 ctrl, u16 value);
void synthFXCloneMidiSetup(SYNTH_VOICE* dest, SYNTH_VOICE* src);
u32 synthSendKeyOff(u32 voiceid);
void synthInit(u32 mixFrq, u32 numVoices);

/* ---- synth.c, bloque de C ---- */
void synthHandle(u32 deltaTime);
void synthVolume(u8 volume, u16 time, u8 vGroup, u8 seqMode, u32 seqId);
u32 synthIsFadeOutActive(u8 vGroup);
void synthSetMusicVolumeType(u8 vGroup, u8 type);
void synthStartSynthJobHandling(SYNTH_VOICE* svoice);
void synthForceLowPrecisionUpdate(SYNTH_VOICE* svoice);
void synthKeyStateUpdate(SYNTH_VOICE* svoice);
u32 synthHWMessageHandler_801E66B0(u32 mesg, u32 voiceID);  /* local del DOL: synthInit la pasa a hwSetMesgCallback */

/* ---- lo que llaman de otras TU sin C (en el híbrido, su asm) ---- */
/* synthmacros.c (T8.11-T8.12) */
void macInit(void);
u32 macStart(u16 macid, u8 priority, u8 maxVoices, u32 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u8 section,
             u16 step, u16 trackid, u8 new_vid, u8 vGroup, u8 studio, u32 itd);
void macSetExternalKeyoff(SYNTH_VOICE* svoice);
/* snd_service.c (la de synthdata.c, misma firma): synth.c no la llama; declarada aquí para que ppcdiff la sustituya (--stub, búsqueda
 * real del modo musyx) en las dataGet* que se siguen con --follow */
void* sndBSearch(void* key, void* base, s32 num, s32 len, void* cmp);
/* snd_midictrl.c */
u16 inpGetMidiCtrl(u8 ctrl, u8 channel, u8 set);
void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value);
void inpSetMidiCtrl14(u8 ctrl, u8 channel, u8 set, u16 value);
void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);
void inpInit(SYNTH_VOICE* svoice);
void inpFXCopyCtrl(u8 ctrl, SYNTH_VOICE* dvoice, SYNTH_VOICE* svoice);

#endif
