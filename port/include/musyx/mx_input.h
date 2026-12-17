/* RKO (19/11/26 07:20) — T8.12 (C): prototipos del C del port de snd_midictrl.c (port/src/musyx/snd_midictrl.c): los controladores MIDI de MusyX
 * (inp*). Los que ya estaban en mx_synth.h y mx_macros.h se repiten aquí idénticos. Convención de mx_hw.h: punteros de consola que la
 * función desreferencia → puntero del host; u8/u16 donde el asm del llamado hace clrlwi; inpGetChannelDefaults devuelve la dirección
 * de consola (CHANNEL_DEFAULTS empaquetada: lpf* desalineados), como en mx_macros.h. */
#ifndef SCON4_MUSYX_MX_INPUT_H
#define SCON4_MUSYX_MX_INPUT_H

#include "musyx/mx_tipos.h"

/* ---- variables del DOL de snd_midictrl.c (las locales llevan la dirección en el nombre) ---- */
extern gu32 inpGlobalMIDIDirtyFlags_8026D198[8][16];
extern u8 midi_ctrl_8026D398[8][16][134];
extern CHANNEL_DEFAULTS inpChannelDefaults_80271698[8][16];
extern u8 fx_ctrl_80271B18[64][134];
extern CHANNEL_DEFAULTS inpFXChannelDefaults_80273C98[64];
extern u8 midi_lastNote_80273ED8[8][16];
extern u8 fx_lastNote_80273F58[64];
extern gu32 lpfHighFrequencyDefault_80277C38;
extern gu32 lpfLowFrequencyDefault_80277C3C;
extern const u8 inpColdMIDIDefaults_802059F8[134];  /* .rodata */
extern const u8 inpWarmMIDIDefaults_80205A80[134];
extern gu32 gsym_80220260[4];                       /* .data: dirtyMask$830 (inpGetAuxA) */
extern gu32 gsym_80220270[4];                       /* .data: dirtyMask$843 (inpGetAuxB) */
/* de synth.c (globales del DOL) */
extern CTRL_DEST inpAuxA[8][4];
extern CTRL_DEST inpAuxB[8][4];

/* ---- snd_midictrl.c ---- */
void inpSetGlobalMIDIDirtyFlag(u8 chan, u8 midiSet, s32 flag);
void inpSetRPNHi(u8 set, u8 channel, u8 value);
void inpSetRPNDec(u8 set, u8 channel);
void inpSetRPNInc(u8 set, u8 channel);
void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value);
void inpSetMidiCtrl14(u8 ctrl, u8 channel, u8 set, u16 value);
void inpResetMidiCtrl(u8 ch, u8 set, u32 coldReset);
u16 inpGetMidiCtrl(u8 ctrl, u8 channel, u8 set);
u32 inpGetChannelDefaults(u8 midi, u8 midiSet);
void inpResetChannelDefaults(u8 midi, u8 midiSet);
void inpAddCtrl(CTRL_DEST* dest, u8 ctrl, s32 scale, u8 comb, u32 isVar);
void inpFXCopyCtrl(u8 ctrl, SYNTH_VOICE* dvoice, SYNTH_VOICE* svoice);
void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);
u8 inpGetMidiLastNote(u8 midi, u8 midiSet);
u16 _GetInputValue(SYNTH_VOICE* svoice, CTRL_DEST* inp, u8 midi, u8 midiSet);   /* local del DOL (gnames.h la renombra) */
u16 inpGetVolume(SYNTH_VOICE* svoice);
u16 inpGetPanning(SYNTH_VOICE* svoice);
u16 inpGetSurPanning(SYNTH_VOICE* svoice);
u16 inpGetPitchBend(SYNTH_VOICE* svoice);
u16 inpGetDoppler(SYNTH_VOICE* svoice);
u16 inpGetModulation(SYNTH_VOICE* svoice);
u16 inpGetPedal(SYNTH_VOICE* svoice);
u16 inpGetPreAuxA(SYNTH_VOICE* svoice);
u16 inpGetReverb(SYNTH_VOICE* svoice);
u16 inpGetPreAuxB(SYNTH_VOICE* svoice);
u16 inpGetPostAuxB(SYNTH_VOICE* svoice);
u16 inpGetTremolo(SYNTH_VOICE* svoice);
u16 inpGetFilterSwitch(SYNTH_VOICE* svoice);
u16 inpGetFilterParameter(SYNTH_VOICE* svoice);
u16 inpGetAuxA(u8 studio, u8 index, u8 midi, u8 midiSet);
u16 inpGetAuxB(u8 studio, u8 index, u8 midi, u8 midiSet);
void inpInit(SYNTH_VOICE* svoice);
u8 inpTranslateExCtrl(u8 ctrl);
u16 inpGetExCtrl(SYNTH_VOICE* svoice, u8 ctrl);
void inpSetExCtrl(SYNTH_VOICE* svoice, u8 ctrl, s16 v);

/* ---- de otras TU (en el híbrido, su asm si aún no tienen C) ---- */
s16 varGet(SYNTH_VOICE* svoice, u32 ctrl, u8 index);   /* synthmacros.c (A, T8.12): extsh del resultado en _GetInputValue */
void synthKeyStateUpdate(SYNTH_VOICE* svoice);          /* synth.c */

#endif
