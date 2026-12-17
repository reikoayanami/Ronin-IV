/* RKO (19/11/26 13:06) — T8.14 (orq): esqueleto; C del port de musyx/synth_vsamples.c (0x801F10C4-0x801F1A5C, las muestras virtuales). Casa con libs/musyx (guía, comprobado contra el asm). Dueño: B. */
#include "musyx/mx_port.h"
/* RKO (19/11/26 13:16) — T8.14 (B): las 5 funciones del DOL, desde libs/musyx/src/musyx/runtime/synth_vsamples.c (AxioDL, MIT; 2.0.3) comprobado
 * contra el asm (build/G4NJDA/asm/musyx/synth_vsamples.s). vsNewInstanceID, vsAllocateBuffer y vsFreeBuffer van incrustadas (en el DOL no
 * existen). Los búferes (vs.streamBuffer, 64 de 0x2C B) y vs.voices (64 B) se indexan con la dirección (índices u8 sin tope, como el
 * asm: numBuffers o una voz > 63 leen más allá). El callback de usuario (vs.callback) es una función de consola (GFNCALL) que recibe
 * el SND_VIRTUALSAMPLE_INFO del búfer (en el .bss: puntero del host). GNT4 no usa muestras virtuales: vs.callback sigue a 0 (vsInit) y
 * vsSampleUpdates sale enseguida; el arranque y el fin de muestra solo llegan aquí con una muestra de tipo virtual. Nada mira el
 * interruptor. */
#include "musyx/mx_hw.h"
#include "musyx/mx_macros.h"
#include "musyx/mx_stream.h"
#include "musyx/mx_synth.h"
#include "musyx/mx_voice.h"
#include "guest/ppcint.h"

extern VS vs;

typedef u32 (*MxVsCallback)(u8 reason, SND_VIRTUALSAMPLE_INFO* info);

#define B_VS_BUF  8u      /* offsetof(VS, streamBuffer) */
#define B_VS_VOZ  0xB08u  /* offsetof(VS, voices) */

/* &vs.streamBuffer[i] y &vs.voices[v] */
static VS_BUFFER* b_buf(u32 i) { return DP(VS_BUFFER, GADDR(&vs) + B_VS_BUF + i * (u32)sizeof(VS_BUFFER)); }
static gu8* b_voz(u32 v) { return DP(gu8, GADDR(&vs) + B_VS_VOZ + v); }

/* vs.callback(reason, &sb->info) */
static u32 b_cb(u8 reason, VS_BUFFER* sb) { return GFNCALL(MxVsCallback, vs.callback)(reason, &sb->info); }

/* vsFreeBuffer: libre y la voz sin búfer */
static void b_free(u32 i) {
    b_buf(i)->state = VS_STATE_FREE;
    b_voz(b_buf(i)->voice)->v = VS_BUFFER_NONE;
}

void vsInit(void) {
    u32 i;

    vs.numBuffers = 0;
    for (i = 0; i < 64; i++) b_voz(i)->v = VS_BUFFER_NONE;
    vs.nextInstID = 0;
    vs.callback = 0;
}

/* al arrancar una muestra virtual en la voz: suelta los búferes de esa voz, toma uno libre, le da el búfer de la ARAM y un id de
 * instancia nuevo y avisa al callback (INIT); con callback que devuelve 0, el id público ((instID << 8) | voz); si no, -1 */
u32 vsSampleStartNotify(u32 voiceID) {
    u8 voice = (u8)voiceID, sb, i;
    u16 instID;
    VS_BUFFER* b;

    for (i = 0; i < vs.numBuffers; i++) {
        if (b_buf(i)->state != VS_STATE_FREE && b_buf(i)->voice == voice) b_free(i);
    }
    /* vsAllocateBuffer */
    for (sb = 0; sb < vs.numBuffers; sb++) {
        if (b_buf(sb)->state != VS_STATE_FREE) continue;
        b_buf(sb)->state = VS_STATE_STREAMING;
        b_buf(sb)->last = 0;
        break;
    }
    if (sb == vs.numBuffers) sb = VS_BUFFER_NONE;
    b_voz(voice)->v = sb;
    if (sb == VS_BUFFER_NONE) {
        hwSetVirtualSampleLoopBuffer(voice, 0, 0);
        return 0xFFFFFFFFu;
    }
    hwSetVirtualSampleLoopBuffer(voice, aramGetStreamBufferAddress(b_voz(voice)->v, NULL), vs.bufferLength);
    b = b_buf(sb);
    b->info.smpID = hwGetSampleID(voice);
    /* vsNewInstanceID: el siguiente que no use ningún búfer ocupado */
    do {
        instID = vs.nextInstID++;
        for (i = 0; i < vs.numBuffers; i++) {
            if (b_buf(i)->state != VS_STATE_FREE && b_buf(i)->info.instID == instID) break;
        }
    } while (i != vs.numBuffers);
    b->info.instID = instID;
    if ((b->info.vid = vidGetPublicId(voiceID)) != 0xFFFFFFFFu) b->info.seqID = seqGetInstanceForVoice(b->info.vid);
    else b->info.seqID = 0xFFFFFFFFu;
    b->info.data.start.extraData = hwGetSampleExtraData(voice);
    b->smpType = hwGetSampleType(voice);
    b->voice = voice;
    if (vs.callback != 0 && b_cb(SND_VIRTUALSAMPLE_REASON_INIT, b) == 0) return ((u32)b->info.instID << 8) | voice;
    hwSetVirtualSampleLoopBuffer(voice, 0, 0);
    b_free(sb);
    return 0xFFFFFFFFu;
}

/* fin de la muestra del id público: si el búfer de su voz es de esa instancia, avisa al callback (STOP) y lo suelta */
void vsSampleEndNotify(u32 pubID) {
    u32 sb;

    if (pubID == 0xFFFFFFFFu) return;
    sb = b_voz((u8)pubID)->v;
    if (sb == VS_BUFFER_NONE) return;
    if (b_buf(sb)->info.instID != ((pubID >> 8) & 0xFFFF)) return;
    if (vs.callback != 0) b_cb(SND_VIRTUALSAMPLE_REASON_STOP, b_buf(sb));
    b_free(sb);
}

/* pide al callback (UPDATE) lo tocado desde sb->last hasta cpos (en dos trozos si dio la vuelta) y avanza last con lo que devuelva */
void vsUpdateBuffer(VS_BUFFER* sb, u32 cpos) {
    u32 len, last = sb->last;

    if (last == cpos) return;
    if (sb->smpType != SAMPLE_TYPE_ADPCM_VIRTUAL && sb->smpType != SAMPLE_TYPE_PCM16_VIRTUAL) return;
    sb->info.data.update.off1 = sb->smpType == SAMPLE_TYPE_ADPCM_VIRTUAL
                                    ? last / SND_STREAM_ADPCM_BLKSIZE * SND_STREAM_ADPCM_BLKBYTES : last * 2u;
    if (last < cpos) {
        sb->info.data.update.len1 = cpos - sb->last;
        sb->info.data.update.off2 = 0;
        sb->info.data.update.len2 = 0;
    } else {
        sb->info.data.update.len1 = vs.bufferLength - sb->last;
        sb->info.data.update.off2 = 0;
        sb->info.data.update.len2 = cpos;
    }
    if ((len = b_cb(SND_VIRTUALSAMPLE_REASON_UPDATE, sb)) != 0) {
        len += sb->last;
        sb->last = len - PPC_DIVWU(len, vs.bufferLength) * vs.bufferLength;
    }
}

/* cada tic: los búferes de las voces con muestra virtual; los que se vacían (DRAINING) acaban la voz cuando no quedan muestras buenas */
void vsSampleUpdates(void) {
    u32 i, cpos, realCPos, nextSamples;
    VS_BUFFER* sb;

    if (vs.callback == 0) return;
    for (i = 0; i < 64; i++) {
        if (b_voz(i)->v == VS_BUFFER_NONE || hwGetVirtualSampleState(i) == 0) continue;
        sb = b_buf(b_voz(i)->v);
        realCPos = hwGetPos(i);
        if (sb->smpType == SAMPLE_TYPE_ADPCM_VIRTUAL) cpos = realCPos / SND_STREAM_ADPCM_BLKSIZE * SND_STREAM_ADPCM_BLKSIZE;
        else cpos = realCPos;
        switch (sb->state) {
        case VS_STATE_STREAMING:
            vsUpdateBuffer(sb, cpos);
            break;
        case VS_STATE_DRAINING:
        case VS_STATE_DRAINING_ABORT:
            if ((((u32)sb->info.instID << 8) | sb->voice) == hwGetVirtualSampleID(sb->voice)) {
                vsUpdateBuffer(sb, cpos);
                if (realCPos >= sb->finalLast) sb->finalGoodSamples -= realCPos - sb->finalLast;
                else sb->finalGoodSamples -= vs.bufferLength - (sb->finalLast - realCPos);
                sb->finalLast = realCPos;
                nextSamples = (u32)(((s32)DP(SYNTH_VOICE, synthVoice.v + sb->voice * 0x458u)->curPitch * 160 + 0xFFF) / 4096);
                if ((s32)nextSamples > (s32)sb->finalGoodSamples) {
                    if (!hwVoiceInStartup(sb->voice)) {
                        if (sb->state == VS_STATE_DRAINING) {
                            hwBreak(sb->voice);
                            macSampleEndNotify(DP(SYNTH_VOICE, synthVoice.v + sb->voice * 0x458u));
                        } else {
                            voiceKill(sb->voice);
                        }
                    }
                    sb->state = VS_STATE_FREE;
                    b_voz(sb->voice)->v = VS_BUFFER_NONE;
                }
            } else {
                sb->state = VS_STATE_FREE;
                b_voz(sb->voice)->v = VS_BUFFER_NONE;
            }
            break;
        }
    }
}
