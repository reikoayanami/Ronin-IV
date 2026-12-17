/* RKO (19/11/26 07:13) — T8.12 (orq): esqueleto; C del port de musyx/snd_synthapi.c (0x801E6EF4-0x801E747C), la API de efectos y volumen de MusyX
 * (sndFXStartPara, sndFXCheck, sndFXKeyOff, sndFXCtrl, sndVolume, sndMasterVolume, sndOutputMode, sndSetAuxProcessingCallbacks). Dueño: B.
 * Entradas que llama el juego: con gos_musyx() == 0 devuelven su mxs_* de os/musyx_shim.c (mx_port.h). */
/* RKO (19/11/26 07:22) — T8.12 (B): las 8 entradas, desde libs/musyx/src/musyx/runtime/snd_synthapi.c (AxioDL, MIT; 2.0.3: synthFXStart con la
 * tecla 255) comprobado contra el asm (build/G4NJDA/asm/musyx/snd_synthapi.s); el código del DOL sigue en libs/musyx. Cada una empieza con
 * `if (!gos_musyx()) return mxs_…(…);` (el shim de T5.58, lo de siempre) y si no, el C fiel entre hwDisableIrq/hwEnableIrq. Los índices por
 * estudio se hacen con la dirección del array, como el asm (stbx/stwx/lbz sin tope). sndOutputMode es la del asm tal cual: quién la
 * llama y con qué modo no cambia en este tramo (el modo de sonido, en T8.14). seqGetPrivateId y streamOutputModeChanged aún no tienen C
 * (en el híbrido, su asm). */
#include <stdarg.h>

#include "musyx/mx_dolphin.h"
#include "musyx/mx_aux_hilo.h" /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4 (la junta antes de cambiar los auxiliares) */
#include "musyx/mx_hw.h"
#include "musyx/mx_port.h"
#include "musyx/mx_synth.h"
#include "musyx/mx_voice.h"
#include "os/sontraza.h"   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */

u32 seqGetPrivateId(u32 seqId);        /* seq.c (sin C) */
void streamOutputModeChanged(void);    /* stream.c (sin C) */

/* synthFXSetCtrl entre interrupciones cerradas; TRUE si alguna voz de la cadena del id existía */
u32 sndFXCtrl(u32 vid, u8 ctrl, u8 value) {
    u32 ret;

    if (!gos_musyx()) return mxs_sndFXCtrl(vid, ctrl, value);
    hwDisableIrq();
    ret = synthFXSetCtrl(vid, ctrl, value);
    hwEnableIrq();
    return ret;
}

/* synthSendKeyOff entre interrupciones cerradas */
u32 sndFXKeyOff(u32 vid) {
    u32 ret;

    gos_sontraza("FK", 1, vid, 0, 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */

    if (!gos_musyx()) return mxs_sndFXKeyOff(vid);
    hwDisableIrq();
    ret = synthSendKeyOff(vid);
    hwEnableIrq();
    return ret;
}

/* synthFXStart(fid, tecla 255, vol, pan, estudio, synthITDDefault[estudio].sfx) y, si da voz y numPara != 0, numPara pares (controlador,
 * valor) de los variádicos (__va_arg de enteros: el controlador es el byte bajo): por debajo de 0x40, 0x80 y 0x84, synthFXSetCtrl14 con
 * el valor en 16 bits; los demás, synthFXSetCtrl con 8. Devuelve el id (SND_ID_ERROR sin voz). */
u32 sndFXStartPara(u16 fid, u8 vol, u8 pan, u8 studio, u8 numPara, ...) {
    va_list ap;
    u32 vid, value;
    u8 i, ctrl;

    gos_sontraza("FX", 4, fid, vol, pan, studio);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    if (!gos_musyx()) return mxs_sndFXStartPara(fid, vol, pan, studio, numPara);
    hwDisableIrq();
    vid = synthFXStart(fid, 0xFF, vol, pan, studio, DP(synthITDInfo, GADDR(synthITDDefault) + studio * 2u)->sfx);
    if (vid != SND_ID_ERROR && numPara != 0) {
        va_start(ap, numPara);
        for (i = 0; i < numPara; i++) {
            ctrl = (u8)va_arg(ap, u32);
            value = va_arg(ap, u32);
            if (ctrl < 0x40 || ctrl == 0x80 || ctrl == 0x84) synthFXSetCtrl14(vid, ctrl, (u16)value);
            else synthFXSetCtrl(vid, ctrl, (u8)value);
        }
        va_end(ap);
    }
    hwEnableIrq();
    return vid;
}

/* el mismo id si la voz vive (vidGetInternalId != SND_ID_ERROR); si no, SND_ID_ERROR */
u32 sndFXCheck(u32 vid) {
    if (!gos_musyx()) return mxs_sndFXCheck(vid);
    hwDisableIrq();
    if (vidGetInternalId(vid) == SND_ID_ERROR) vid = SND_ID_ERROR;
    hwEnableIrq();
    return vid;
}

/* synthVolume(volume, time, volgroup, 0, -1) */
void sndVolume(u8 volume, u16 time, u8 volgroup) {
    gos_sontraza("MV", 3, volume, time, volgroup, 0);   /* RKO (22/11/26 20:14) — T8.18 (B): traza SV1 */
    if (!gos_musyx()) {
        mxs_sndVolume(volume, time, volgroup);
        return;
    }
    hwDisableIrq();
    synthVolume(volume, time, volgroup, 0, SND_ID_ERROR);
    hwEnableIrq();
}

/* el volumen de la música (grupo 0x15) y/o de los efectos (0x16) */
void sndMasterVolume(u8 volume, u16 time, u8 music, u8 fx) {
    gos_sontraza("MM", 4, volume, time, music, fx);   /* RKO (22/11/26 20:14) — T8.18 (B): traza SV1 */
    if (!gos_musyx()) {
        mxs_sndMasterVolume(volume, time, music, fx);
        return;
    }
    hwDisableIrq();
    if (music != 0) synthVolume(volume, time, 0x15, 0, SND_ID_ERROR);
    if (fx != 0) synthVolume(volume, time, 0x16, 0, SND_ID_ERROR);
    hwEnableIrq();
}

/* 0 mono (synthFlags |= 1, &= ~2), 1 estéreo (&= ~3), 2 surround (&= ~1, |= 2), cada uno con hwDisableHRTF; otro (cmpwi: también los
 * negativos), nada. Si synthFlags cambió: cFlags |= 0x200000000000 en cada voz de synthInfo.voiceNum y streamOutputModeChanged. */
void sndOutputMode(u32 mode) {
    u32 old, i;

    if (!gos_musyx()) {
        mxs_sndOutputMode(mode);
        return;
    }
    old = synthFlags.v;
    switch (mode) {
    case 0:
        synthFlags.v = old | 1;
        synthFlags.v &= ~2u;
        hwDisableHRTF();
        break;
    case 1:
        synthFlags.v = old & ~1u;
        synthFlags.v = old & ~3u;
        hwDisableHRTF();
        break;
    case 2:
        synthFlags.v = old & ~1u;
        synthFlags.v |= 2;
        hwDisableHRTF();
        break;
    default:
        break;
    }
    if (old == synthFlags.v) return;
    for (i = 0; i < synthInfo.voiceNum; i++) DP(SYNTH_VOICE, synthVoice.v)[i].cFlags |= 0x200000000000ull;
    streamOutputModeChanged();
}

/* los callbacks auxiliares A y B del estudio: con callback, su MIDI y, si no es 0xFF, el juego de controladores (seqGetPrivateId), el
 * callback y su usuario (con MIDI 0xFF, ni callback ni usuario: como libs/musyx); sin callback, callback 0 y MIDI 0xFF. Luego
 * hwSetAUXProcessingCallbacks con los cuatro tal cual. Callbacks y usuarios son palabras de consola que solo se guardan (GA_RAW). */
void sndSetAuxProcessingCallbacks(u8 studio, void* auxA, void* userA, u8 midiA, u32 seqIdA, void* auxB, void* userB,
                                  u8 midiB, u32 seqIdB) {
    u32 a, ua, b, ub;

    mx_aux_hilo_juntar(); /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4: con el hilo de los auxiliares, lo apuntado acaba antes de cambiarlos */
    if (!gos_musyx()) {
        mxs_sndSetAuxProcessingCallbacks(studio, auxA, userA, midiA, seqIdA, auxB, userB, midiB, seqIdB);
        return;
    }
    a = GA_RAW(auxA), ua = GA_RAW(userA), b = GA_RAW(auxB), ub = GA_RAW(userB);
    hwDisableIrq();
    if (a != 0) {
        DP(gu8, GADDR(synthAuxAMIDI) + studio)->v = midiA;
        if (midiA != 0xFF) {
            DP(gu8, GADDR(synthAuxAMIDISet) + studio)->v = (u8)seqGetPrivateId(seqIdA);
            DP(gu32, GADDR(synthAuxACallback) + studio * 4u)->v = a;
            DP(gu32, GADDR(synthAuxAUser) + studio * 4u)->v = ua;
        }
    } else {
        DP(gu32, GADDR(synthAuxACallback) + studio * 4u)->v = 0;
        DP(gu8, GADDR(synthAuxAMIDI) + studio)->v = 0xFF;
    }
    if (b != 0) {
        DP(gu8, GADDR(synthAuxBMIDI) + studio)->v = midiB;
        if (midiB != 0xFF) {
            DP(gu8, GADDR(synthAuxBMIDISet) + studio)->v = (u8)seqGetPrivateId(seqIdB);
            DP(gu32, GADDR(synthAuxBCallback) + studio * 4u)->v = b;
            DP(gu32, GADDR(synthAuxBUser) + studio * 4u)->v = ub;
        }
    } else {
        DP(gu32, GADDR(synthAuxBCallback) + studio * 4u)->v = 0;
        DP(gu8, GADDR(synthAuxBMIDI) + studio)->v = 0xFF;
    }
    hwSetAUXProcessingCallbacks(studio, a, ua, b, ub);
    hwEnableIrq();
}
