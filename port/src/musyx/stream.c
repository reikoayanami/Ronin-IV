/* RKO (19/11/26 13:06) — T8.14 (orq): esqueleto; C del port de musyx/stream.c (0x801E747C-0x801E7FF4, los streams). Casa con libs/musyx (guía, comprobado contra el asm). Dueño: B. */
#include "musyx/mx_port.h"
/* RKO (19/11/26 13:16) — T8.14 (B): las 5 funciones del DOL, desde libs/musyx/src/musyx/runtime/stream.c (AxioDL, MIT; 2.0.3) comprobado contra el
 * asm (build/G4NJDA/asm/musyx/stream.s). SetHWMix y CheckOutputMode van incrustadas (en el DOL no existen). streamInit, streamHandle y
 * streamOutputModeChanged recorren synthInfo.voiceNum entradas de streamInfo (64 de 0x68 B) y streamKill las 64, con la dirección del
 * array (sin tope, como el asm). El callback de usuario (updateFunction) es una función de consola (GFNCALL): recibe los búferes como
 * direcciones crudas (GP_RAW) y puede cambiar el estado del stream, así que tras llamarlo se relee todo, como el asm. Coma flotante con
 * guest/ppcfp.h (u32 → float con un redondeo a simple, los fmuls en el orden del asm); los «% size», con PPC_DIVWU (size 0 = sin
 * división). El SAMPLE_INFO de STARTING es una local (la pila del juego es de consola): el asm no escribe extraData con PCM16 ni compType
 * con un tipo que no sea 0/1 (basura de la pila); aquí, ceros. GNT4 no usa streams: nadie los arranca y el tic solo recorre las
 * entradas libres. Nada mira el interruptor. */
#include <stddef.h>

#include "musyx/mx_hw.h"
#include "musyx/mx_stream.h"
#include "musyx/mx_synth.h"
#include "musyx/mx_voice.h"
#include "guest/ppcfp.h"
#include "guest/ppcint.h"

extern STREAM_INFO streamInfo_8025D538[64];
extern gu32 nextPublicID_80277B30;
extern struct streamDefaults streamDefaults_80277B34;
extern gu8 streamCallDelay_80277B3C;
extern gu8 streamCallCnt_80277B3D;
extern const gf32 gsym_8027C3C8; /* @63 = 1/127 */
extern const gf32 gsym_8027C3D8; /* @202 = 4096 */

typedef u32 (*MxStreamUpdate)(void* buffer1, u32 len1, void* buffer2, u32 len2, u32 user);

/* &streamInfo[i] */
static STREAM_INFO* b_si(u32 i) { return DP(STREAM_INFO, GADDR(streamInfo_8025D538) + i * (u32)sizeof(STREAM_INFO)); }

/* a % b con divwu (b = 0 → a) */
static u32 b_mod(u32 a, u32 b) { return a - PPC_DIVWU(a, b) * b; }

/* (n / 14) · 8: bytes ADPCM de n muestras enteras por bloque */
static u32 b_adpcm_off(u32 n) { return n / SND_STREAM_ADPCM_BLKSIZE * SND_STREAM_ADPCM_BLKBYTES; }

/* el callback del stream */
static u32 b_update(STREAM_INFO* si, u32 b1, u32 len1, u32 b2, u32 len2) {
    return GFNCALL(MxStreamUpdate, si->updateFunction)(GP_RAW(void, b1), len1, GP_RAW(void, b2), len2, si->user);
}

/* hwFlushStream sin callback */
static void b_flush(STREAM_INFO* si, u32 off, u32 bytes) { hwFlushStream(si->buffer, off, bytes, si->hwStreamHandle, 0, 0); }

/* SetHWMix: vol/auxa/auxb · 1/127 (fmuls con la constante en frA), pan y span << 16, tabla 0 */
static void b_set_hw_mix(STREAM_INFO* si) {
    f32 c = gsym_8027C3C8.v;

    hwSetVolume(si->voice, 0, PPC_FMULS(c, PPC_FRSP((f64)si->vol)), (u32)si->pan << 16, (u32)si->span << 16,
                PPC_FMULS(c, PPC_FRSP((f64)si->auxa)), PPC_FMULS(c, PPC_FRSP((f64)si->auxb)));
}

void streamInit(void) {
    u32 i;

    streamCallCnt_80277B3D.v = 0;
    streamCallDelay_80277B3C.v = 3; /* STREAM_UPDATE_DELAY */
    for (i = 0; i < synthInfo.voiceNum; i++) b_si(i)->state = STREAM_STATE_FREE;
    nextPublicID_80277B30.v = 0;
    streamDefaults_80277B34.lpfEnable = 0;
    streamDefaults_80277B34.lpfFrq = 0;
}

/* STARTING: arranca la voz con el búfer de la ARAM; PLAYING: pide al callback lo que la voz ya ha tocado y lo sube a la ARAM */
static void b_start(STREAM_INFO* si) {
    SAMPLE_INFO newsmp = {0};
    u32 v;

    newsmp.info = si->frq | 0x40000000u;
    newsmp.addr = hwGetStreamPlayBuffer(si->hwStreamHandle);
    newsmp.offset = 0;
    newsmp.length = si->size;
    newsmp.loop = 0;
    newsmp.loopLength = si->size;
    switch (si->type) {
    case 0: /* STREAM_TYPE_PCM16 */
        newsmp.compType = SAMPLE_TYPE_PCM16;
        break;
    case 1: /* STREAM_TYPE_ADPCM */
        newsmp.extraData = GADDR(si) + (u32)offsetof(STREAM_INFO, adpcmInfo);
        newsmp.compType = SAMPLE_TYPE_ADPCM_STREAM;
        hwSetStreamLoopPS(si->voice, si->lastPSFromBuffer);
        si->adpcmInfo.loopPS = si->adpcmInfo.initialPS = si->lastPSFromBuffer;
        break;
    }
    v = si->voice;
    hwInitSamplePlayback(v, 0xFFFF, (void*)&newsmp, 1, 0xFFFFFFFFu, DP(SYNTH_VOICE, synthVoice.v + v * 0x458u)->id, 1, 1);
    if (si->lpfEnable == 0) hwSetFilter(si->voice, 0, 0, 0);
    else hwSetFilter(si->voice, 1, si->lpfA0, si->lpfB0);
    hwSetPitch(si->voice, (u16)PPC_FCTIWZ(PPC_FMULS(gsym_8027C3D8.v, PPC_FDIVS(PPC_FRSP((f64)si->frq),
                                                                             PPC_FRSP((f64)synthInfo.mixFrq)))));
    b_set_hw_mix(si);
    hwStart(si->voice, si->studio);
    si->state = STREAM_STATE_PLAYING;
    if (!(si->flags & SND_STREAM_MANUALARAMUPD)) b_flush(si, 0, si->bytes);
}

static void b_play(STREAM_INFO* si) {
    u32 cpos, len, off;

    cpos = hwGetPos(si->voice);
    if (si->type == 1) cpos = cpos / SND_STREAM_ADPCM_BLKSIZE * SND_STREAM_ADPCM_BLKSIZE;
    if (si->last == cpos) return;
    if (si->last < cpos) {
        switch (si->type) {
        case 0:
            if ((len = b_update(si, si->buffer + si->last * 2u, cpos - si->last, 0, 0)) != 0 && si->state == STREAM_STATE_PLAYING) {
                cpos = b_mod(si->last + len, si->size);
                if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                    if (cpos != 0) b_flush(si, si->last * 2u, (cpos - si->last) * 2u);
                    else b_flush(si, si->last * 2u, (si->size - si->last) * 2u);
                }
                si->last = cpos;
            }
            break;
        case 1:
            off = b_adpcm_off(si->last);
            if ((len = b_update(si, si->buffer + off, cpos - si->last, 0, 0)) != 0 && si->state == STREAM_STATE_PLAYING) {
                cpos = b_mod(si->last + len, si->size);
                if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                    if (cpos != 0) b_flush(si, off, b_adpcm_off(cpos + 13) - off);
                    else b_flush(si, off, si->bytes - off);
                }
                si->last = cpos;
            }
            break;
        }
    } else if (cpos == 0) {
        switch (si->type) {
        case 0:
            if ((len = b_update(si, si->buffer + si->last * 2u, si->size - si->last, 0, 0)) != 0 &&
                si->state == STREAM_STATE_PLAYING) {
                cpos = b_mod(si->last + len, si->size);
                if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                    if (cpos == 0) b_flush(si, si->last * 2u, si->bytes - si->last * 2u);
                    else b_flush(si, si->last * 2u, (cpos - si->last) * 2u);
                }
                si->last = cpos;
            }
            break;
        case 1:
            off = b_adpcm_off(si->last);
            if ((len = b_update(si, si->buffer + off, si->size - si->last, 0, 0)) != 0 && si->state == STREAM_STATE_PLAYING) {
                cpos = b_mod(si->last + len, si->size);
                if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                    if (cpos == 0) b_flush(si, off, si->bytes - off);
                    else b_flush(si, off, b_adpcm_off(cpos + 13) - off);
                }
                si->last = cpos;
            }
            break;
        }
    } else {
        switch (si->type) {
        case 0:
            if ((len = b_update(si, si->buffer + si->last * 2u, si->size - si->last, si->buffer, cpos)) != 0 &&
                si->state == STREAM_STATE_PLAYING) {
                cpos = b_mod(si->last + len, si->size);
                if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                    if (len > si->size - si->last) {
                        b_flush(si, si->last * 2u, si->bytes - si->last * 2u);
                        b_flush(si, 0, cpos * 2u);
                    } else if (cpos == 0) {
                        b_flush(si, si->last * 2u, si->bytes - si->last * 2u);
                    } else {
                        b_flush(si, si->last * 2u, (cpos - si->last) * 2u);
                    }
                }
                si->last = cpos;
            }
            break;
        case 1:
            off = b_adpcm_off(si->last);
            if ((len = b_update(si, si->buffer + off, si->size - si->last, si->buffer, cpos)) != 0 &&
                si->state == STREAM_STATE_PLAYING) {
                cpos = b_mod(si->last + len, si->size);
                if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                    if (len > si->size - si->last) {
                        b_flush(si, off, si->bytes - off);
                        b_flush(si, 0, b_adpcm_off(cpos));
                    } else if (cpos == 0) {
                        b_flush(si, off, si->bytes - off);
                    } else {
                        b_flush(si, off, b_adpcm_off(cpos + 13) - off);
                    }
                }
                si->last = cpos;
            }
            break;
        }
    }
    /* el primer byte del búfer (predictor/escala del bloque) por la dirección sin caché */
    if (si->state == STREAM_STATE_PLAYING && !(si->flags & SND_STREAM_MANUALARAMUPD) && si->type == 1) {
        si->lastPSFromBuffer = (u8)(DP(gu32, si->buffer + 0x40000000u)->v >> 24);
        hwSetStreamLoopPS(si->voice, si->lastPSFromBuffer);
    }
}

/* cada 4.ª llamada (streamCallDelay = 3), los streams de cada voz */
void streamHandle(void) {
    u32 i;
    STREAM_INFO* si;

    if (streamCallCnt_80277B3D.v != 0) {
        streamCallCnt_80277B3D.v--;
        return;
    }
    streamCallCnt_80277B3D.v = streamCallDelay_80277B3C.v;
    for (i = 0; i < synthInfo.voiceNum; i++) {
        si = b_si(i);
        switch (si->state) {
        case STREAM_STATE_STARTING: b_start(si); break;
        case STREAM_STATE_PLAYING: b_play(si); break;
        }
    }
}

void streamCorrectLoops(void) {}

/* el stream (arrancando o sonando) de la voz: desbloquea la voz si sonaba, lo deja inactivo y avisa al callback con todo a 0 */
void streamKill(u32 voice) {
    u32 i;
    u8 state;
    STREAM_INFO* si;

    for (i = 0; i < 64; i++) {
        si = b_si(i);
        state = si->state;
        if ((state == STREAM_STATE_STARTING || state == STREAM_STATE_PLAYING) && si->voice == voice) {
            if (state == STREAM_STATE_PLAYING) voiceUnblock(si->voice);
            si->state = STREAM_STATE_INACTIVE;
            b_update(si, 0, 0, 0, 0);
            return;
        }
    }
}

/* tras cambiar el modo de salida: pan/span originales pasados por CheckOutputMode (mono: 64 y 0; estéreo: span 0) y, si no está
 * inactivo, SetHWMix */
void streamOutputModeChanged(void) {
    u32 i;
    STREAM_INFO* si;

    hwDisableIrq();
    for (i = 0; i < synthInfo.voiceNum; i++) {
        si = b_si(i);
        if (si->state == STREAM_STATE_FREE) continue;
        si->pan = si->orgPan;
        si->span = si->orgSPan;
        if (synthFlags.v & SYNTH_FLAG_MONO) {
            si->pan = 64;
            si->span = 0;
        } else if (!(synthFlags.v & SYNTH_FLAG_SURROUND)) {
            si->span = 0;
        }
        if (si->state != STREAM_STATE_INACTIVE) b_set_hw_mix(si);
    }
    hwEnableIrq();
}
