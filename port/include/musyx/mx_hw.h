/* RKO (18/11/26 20:26) — T8.9 (B): prototipos del C del port de HARDWARE.C, hw_aramdma.c y snd_init.c (port/src/musyx/), y de lo que
 * llaman de otras TU de MusyX (con su dueño). Convención (mx_port.h): punteros de consola que la función desreferencia → puntero del
 * host (DP); direcciones que solo se guardan o se pasan (muestras, ARAM, búferes ajenos) → u32 de consola; punteros a función → u32
 * de consola (como los typedef SND_*_CALLBACK de mx_tipos.h; se llaman con GFNCALL). u8/u16 donde el asm del llamado hace clrlwi. */
#ifndef SCON4_MUSYX_MX_HW_H
#define SCON4_MUSYX_MX_HW_H

#include "musyx/mx_dolphin.h"
#include "musyx/mx_tipos.h"

/* ---- HARDWARE.C (B) ---- */
void snd_handle_irq_801FA458(void); /* local del DOL (snd_handle_irq): callback de la AI DMA que pasa hwInit a salInitAi */
s32 hwInit(gu32* frq, u16 numVoices, u16 numStudios, u32 flags);
void hwSetTimeOffset(u8 offset);
u8 hwGetTimeOffset(void);
u32 hwIsActive(u32 v);
void hwSetMesgCallback(u32 callback);
void hwSetPriority(u32 v, u32 prio);
void hwInitSamplePlayback(u32 v, u16 smpID, void* newsmp, u32 set_defadsr, u32 prio, u32 callbackUserValue, u32 setSRC,
                          u8 itdMode);
void hwBreak(s32 vid);
void hwSetADSR(u32 v, void* adsr, u8 mode);
void hwSetVirtualSampleLoopBuffer(u32 v, u32 addr, u32 len);
u32 hwGetVirtualSampleState(u32 v);
u8 hwGetSampleType(u32 v);
u16 hwGetSampleID(u32 v);
u32 hwGetSampleExtraData(u32 v);
void hwSetStreamLoopPS(u32 v, u8 ps);
void hwStart(u32 v, u8 studio);
void hwKeyOff(u32 v);
void hwSetPitch(u32 v, u16 speed);
void hwSetSRCType(u32 v, u8 salSRCType);
void hwSetPolyPhaseFilter(u32 v, u8 salCoefSel);
void hwLowPassFrqToCoef(u32 frq, gu16* a0, gu16* b1);
void hwSetFilter(u32 v, u8 mode, u16 coefA, u16 coefB);
void hwSetITDMode(u32 v, u8 mode);
void hwSetVolume(u32 v, u8 table, f32 vol, u32 pan, u32 span, f32 auxa, f32 auxb);
void hwSetAUXProcessingCallbacks(u8 studio, u32 auxA, u32 userA, u32 auxB, u32 userB);
u32 hwGetPos(u32 v);
void hwFlushStream(u32 base, u32 offset, u32 bytes, u8 hwStreamHandle, u32 callback, u32 user);
u32 hwGetStreamPlayBuffer(u8 hwStreamHandle);
u32 hwTransAddr(u32 samples);
u32 hwFrq2Pitch(u32 frq);
void hwInitSampleMem(u32 baseAddr, u32 length);
void hwSaveSample(gu32* header, gu32* data, ARAMInfo* aramInfo);
void hwRemoveSample(void* header, u32 data, ARAMInfo* aramInfo);
void hwSyncSampleMem(void);
void hwFrameDone(void);
void sndSetHooks(void* hooks);
void hwDisableHRTF(void);
void hwEnableCompressor(void);
u32 hwGetVirtualSampleID(u32 v);
u32 hwVoiceInStartup(u32 v);

/* ---- hw_aramdma.c (B) ---- */
void aramQueueCallback_801FB484(u32 ptr); /* local del DOL (aramQueueCallback): el callback de ARQ de todas sus peticiones */
void aramUploadData(u32 mram, u32 aram, u32 len, u32 highPrio, u32 callback, u32 user);
void aramSyncTransferQueue(void);
void aramInit(u32 length);
u32 aramGetZeroBuffer(void);
u32 aramGetFirstUserAddress(void);
u32 aramGetUserBytes(u32 totalBytes);
u32 aramStoreData(u32 src, u32 len, ARAMInfo* ai);
void aramRemoveData(u32 aram, u32 len, ARAMInfo* ai);
void InitStreamBuffers_801FBE84(void); /* local del DOL (InitStreamBuffers) */
u32 aramGetStreamBufferAddress(u8 id, gu32* len);

/* ---- snd_init.c (B): sndInit está en mx_port.h (sndInit/mxs_sndInit) ---- */
s32 sndInit(u8 voices, u8 music, u8 sfx, u8 studios, u32 flags, u32 aramSize);

/* ---- lo que llaman de otras TU (firmas que se usan aquí; si el dueño las declara en su cabecera, que coincidan) ---- */
/* hw_dolphin.c (C): musyx/mx_dolphin.h, incluida arriba */
/* hw_dspctrl.c (sin C en T8.9) */
u32 salInitDspCtrl(u8 numVoices, u8 numStudios, u32 defaultStudioDPL2);
void salHandleAuxProcessing(void);
void salActivateVoice(DSPvoice* dsp_vptr, u8 studio);
/* hw_volconv.c (sin C) */
void salCalcVolume(u8 voltab_index, SAL_VOLINFO* vi, f32 vol, u32 pan, u32 span, f32 auxa, f32 auxb, u32 itd, u32 dpl2);
/* synth_adsr.c, snd_math.c (sin C) */
u32 adsrConvertTimeCents(s32 tc);
f32 sndCos(f32 x);
f64 sndSqrt(f32 x); /* RKO (19/11/26 10:08) — T8.13 (C): f64, el asm deja en f1 el doble x·g sin frsp (musyx/mx_math.h) */
/* synthdata.c y s_data.c (A) */
void dataInit(u32 smpBase, u32 smpLength);
void dataInitStack(u32 aramBase, u32 aramSize);
/* seq.c, synth.c, stream.c, synth_vsamples.c, snd3d.c (sin C en T8.9) */
void seqInit(void);
void seqHandle(u32 deltaTime);
void synthInit(u32 mixFrq, u32 numVoices);
void synthHandle(u32 deltaTime);
void streamInit(void);
void streamCorrectLoops(void);
void streamHandle(void);
void vsInit(void);
void vsSampleUpdates(void);
void s3dInit(u32 flags);
void s3dHandle(void);

#endif
