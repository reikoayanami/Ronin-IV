/* RKO (18/11/26 23:39) — T8.10 (A): prototipos del C del port de synthvoice.c (port/src/musyx/synthvoice.c): los ids de voz (vid*), la
 * asignación y el robo de voces, voiceFree/voiceKill*, synthKillVoicesBy* y las «últimas voces arrancadas». Convención de mx_hw.h:
 * punteros de consola que la función desreferencia → puntero del host; u8/u16 donde el asm del llamado hace clrlwi. */
#ifndef SCON4_MUSYX_MX_VOICE_H
#define SCON4_MUSYX_MX_VOICE_H

#include "musyx/mx_tipos.h"

void vidInit(void);
void vidRemoveVoiceReferences(SYNTH_VOICE* svoice);
u32 vidMakeRoot(SYNTH_VOICE* svoice);
u32 vidMakeNew(SYNTH_VOICE* svoice, u32 isMaster);
u32 vidGetInternalId(u32 vid);
u32 vidGetPublicId(u32 voiceID);
void voiceSetPriority(SYNTH_VOICE* svoice, u8 prio);
s32 voiceAllocateFind_801EF428(u8 priority, u8 maxVoices, u32 allocId, u8 fxFlag); /* local del DOL (voiceAllocateFind) */
u32 voiceAllocate(u8 priority, u8 maxVoices, u32 allocId, u8 fxFlag);              /* la voz o 0xFFFFFFFF */
u32 voiceAllocatePeek(u8 priority, u8 maxVoices, u32 allocId, u8 fxFlag, gu32* currentAllocId);
void voiceFree(SYNTH_VOICE* svoice);
void synthInitAllocationAids(void);
void voiceUnblock(u32 voice);
void voiceKill(u32 vi);
s32 voiceKillSound(u32 voiceid);
void synthKillVoicesByMacroReferences(gu16* ref);
void synthKillVoicesBySampleReferences(gu16* ref);
u32 voiceIsLastStarted(SYNTH_VOICE* svoice);
void voiceSetLastStarted(SYNTH_VOICE* svoice);
void voiceResetLastStarted(SYNTH_VOICE* svoice);
void voiceInitLastStarted(void);

#endif
