/* RKO (19/11/26 13:15) — T8.14 (A): prototipos del C del port de seq.c (port/src/musyx/seq.c, el secuenciador) y las variables del DOL de la TU;
 * B (seq_api.c) la incluye. Convención de mx_hw.h: punteros de consola que la función desreferencia → puntero del host; los que solo
 * guarda o pasa a otra TU que los recibe como u32 (seqStartPlay, de s_data.c) → u32; u8/u16 donde el asm del llamado hace clrlwi. */
#ifndef SCON4_MUSYX_MX_SEQ_H
#define SCON4_MUSYX_MX_SEQ_H

#include "musyx/mx_tipos.h"

/* ---- .bss/.sbss de seq.c en el DOL ---- */
extern NOTE lbl_8024E610[256];              /* seqNote */
extern SEQ_INSTANCE lbl_8024FA10[8];        /* seqInstance (0x1888 B cada una) */
extern gu16 seqMIDIPriority[8][16];
extern gu32 lbl_80277AC8;                   /* seq_next_id */
extern gu8 lbl_80277ACC;                    /* curFadeOutState */
extern gu32 lbl_80277AD0;                   /* curSeqId */
extern GPTR(NOTE) lbl_80277AD4;             /* noteFree */
extern GPTR(SEQ_INSTANCE) lbl_80277AD8;     /* cseq */
extern GPTR(SEQ_INSTANCE) lbl_80277ADC;     /* seqFreeRoot */
extern GPTR(SEQ_INSTANCE) lbl_80277AE0;     /* seqPausedRoot */
extern GPTR(SEQ_INSTANCE) seqActiveRoot;

/* ---- A: seq.c ---- */
u32 seqGetPrivateId(u32 seqId);
u32 seqStartPlay(u32 norm, u32 drum, u32 midiSetup, u32 song, u32 para, u8 studio, u16 sgid);
void StartPause(SEQ_INSTANCE* si);
void seqPause(u32 seqId);
void seqStop(u32 seqId);
void seqKillInstancesByGroupID(u16 sgid);
void seqSpeed(u32 seqId, u16 speed);
void seqContinue(u32 seqId);
void seqMute(u32 seqId, u32 mask1, u32 mask2);
void seqVolume(u8 volume, u16 time, u32 seqId, u8 mode);
void seqCrossFade(SND_CROSSFADE* ci, gu32* new_seqId, u8 irq_call);
SEQ_EVENT* GenerateNextTrackEvent(u8 trackId);
SEQ_EVENT* HandleEvent(SEQ_EVENT* event, u8 secIndex, gu32* loopFlag);
void InitTrackEvents(void);
u32 HandleTrackEvents(u8 secIndex, u32 deltaTime);
void seqHandle(u32 deltaTime);
void seqInit(void);

/* ---- lo que seq.c llama de otras TU ---- */
void sndSeqVolume(u8 volume, u16 time, u32 seqId, u8 mode);          /* seq_api.c (B) */
void sndSeqContinue(u32 seqId);
void sndSeqMute(u32 seqId, u32 mask1, u32 mask2);
void sndSeqSpeed(u32 seqId, u16 speed);
u32 seqPlaySong(u16 sgid, u16 sid, u32 arrfile, u32 para, u8 irq_call, u8 studio); /* s_data.c */
u32 sndSeqPlayEx(u16 sgid, u16 sid, u32 arrfile, u32 para, u8 studio);

#endif
