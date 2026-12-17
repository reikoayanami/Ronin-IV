/* RKO (19/11/26 02:16) — T8.11 (orq): esqueleto; C del port de musyx/synthmacros.c (0x801E9CE0-0x801EEBC8), la VM de macros de MusyX. NO casa con
 * libs/musyx (93,9 %): el C sale del asm del DOL. Dueños en T8.11: A (núcleo), B (arranque, notificaciones, flujo y muestra), C (tono, ADSR,
 * panorama y volumen); el resto de las órdenes, en T8.12 (A, su bloque al final). Cada uno edita SOLO su bloque y solo con Edit. */
#include "musyx/mx_port.h"

/* ==== T8.11 (A): el núcleo — macHandleActive, macHandle, TimeQueueAdd, macMakeActive/Inactive ==== */
/* RKO (19/11/26 02:27) — T8.11 (A): el núcleo de la VM de macros, escrito DESDE EL ASM (build/G4NJDA/asm/musyx/synthmacros.s,
 * 0x801ED0F4-0x801EE728): macHandleActive (el intérprete: arranque de la voz y el bucle de hasta 32 pasos con su switch de 0x72 casos por
 * jumptable_8021D888), macHandle (la cola de tiempo y las macros activas), TimeQueueAdd, macMakeActive y macMakeInactive. Nombres y
 * estructura de libs/musyx/src/musyx/runtime/synthmacros.c (AxioDL, MIT) como guía; manda el asm:
 * - Incrustadas como en el DOL: en macHandleActive, mcmdEndOfMacro/mcmdStop (vidRemoveVoiceReferences + voiceFree), los saltos
 *   condicionales (IfKey, IfVelocity, IfModulation, IfRandom, Goto), WaitMs, SendKeyOff, SetPianoPanning, StopSample, KeyOff, SetKey,
 *   LastKey, PitchSweep, SetPitch, ScaleVolumeDLS, SetMod2Vibrato, SetupTremolo, Return, Trap/UntrapEvent, GetMessage, las órdenes de
 *   edad y prioridad, SendFlag, SetPitchWheelRange, ScaleReverb, SetPitchbendAfterKeyOff, SetupLFO, ModeSelect, SRCModeSelect y
 *   SetVarImmediate; en macHandle, HasHWEventTrap/CheckHWEventTrap/ExecuteTrap(1); en macMakeActive y macMakeInactive, UnYieldMacro (con
 *   y sin synthForceLowPrecisionUpdate). Las mcmd* propias del DOL se llaman (B, C; las de T8.12 desde el asm en el híbrido).
 * - Los índices que vienen de la macro (tipo de trampa, synthGlobalVariable de SendFlag, lfo de SetupLFO, la voz de SendKeyOff) no se
 *   comprueban, como en el asm: se escriben por base + desplazamiento.
 * - cstep es el MSTEP estático (lbl_80277B90): lo que el asm vuelve a leer de memoria se lee de cstep; lo que tiene en r26, de p0.
 * Nada mira el interruptor (mx_port.h). */
#include <string.h>

#include "musyx/mx_data.h"
#include "musyx/mx_hw.h"
#include "musyx/mx_macros.h"
#include "musyx/mx_voice.h"

#define A_CSTEP lbl_80277B90
#define A_RT lbl_80277B98.v
#define A_TQ GVP(SYNTH_VOICE, lbl_80277BA0)
#define A_ACT GVP(SYNTH_VOICE, lbl_80277BA4)
#define A_NEXT(sv, f) DP(SYNTH_VOICE, (sv)->f)

/* un u32 de la voz o de una tabla por base + desplazamiento (índices sin comprobar; no se toma la dirección de un campo big-endian) */
static gu32* a_w32(u32 base, u32 off) { return DP(gu32, base + off); }
static SYNTH_VOICE* a_voz(u32 i) { return DP(SYNTH_VOICE, synthVoice.v + i * 0x458u); }

/* los saltos condicionales (y Goto con macro): la macro para[0] >> 16, el paso para[1] & 0xFFFF; sin macro, nada */
static u32 a_salta(SYNTH_VOICE* svoice, u32 p0) {
    u32 a = dataGetMacro((u16)(p0 >> 16));

    if (a == 0) return 0;
    svoice->addr = a;
    svoice->curAddr = a + ((A_CSTEP.para[1] & 0xFFFF) << 3);
    return 1;
}

/* mcmdEndOfMacro / mcmdStop: la voz se libera y el bucle acaba */
static u32 a_fin(SYNTH_VOICE* svoice) {
    vidRemoveVoiceReferences(svoice);
    voiceFree(svoice);
    return 1;
}

/* la prioridad del hardware: prio en el byte alto, edad >> 15 debajo */
static void a_prioridad(SYNTH_VOICE* svoice) { hwSetPriority(svoice->id & 0xFF, ((u32)svoice->prio << 24) | (svoice->age >> 15)); }

/* PitchSweep (0x1D/0x1E): barrido k; la espera de 0 (mcmdWait con para[0] = 0) */
static u32 a_barrido(SYNTH_VOICE* svoice, u32 k) {
    s32 f;

    svoice->sweepOff[k] = 0;
    svoice->sweepNum[k] = (u8)(A_CSTEP.para[0] >> 8);
    svoice->sweepCnt[k] = (s32)((u32)svoice->sweepNum[k] << 16);
    f = (s16)(A_CSTEP.para[0] >> 16);
    if (f >= 0) {
        f = (s32)hwFrq2Pitch((u32)f);
    } else {
        f = -(s32)hwFrq2Pitch((u32)-f);
    }
    svoice->sweepAdd[k] = (s32)((u32)f << 16);
    A_CSTEP.para[0] = 0;
    return mcmdWait(svoice, &A_CSTEP);
}

/* local_vars[v] (v < 16) o synthGlobalVariable[v - 16] (v de 5 bits) */
static void a_var(SYNTH_VOICE* svoice, u32 v, s32 x) {
    if (v < 16) {
        svoice->local_vars[v] = x;
    } else {
        a_w32(GADDR(synthGlobalVariable), v * 4 - 0x40)->v = (u32)x;
    }
}

/* el arranque de la voz (cFlags bits 0-1): todo el estado de la VM y de los controladores, desde setup */
static void a_arranque(SYNTH_VOICE* svoice) {
    u8 lastNote;
    u32 cd;
    s32 i;

    if (svoice->cFlags & 1) {
        svoice->cFlags &= ~(u64)1;
        hwBreak(svoice->id & 0xFF);
    }
    svoice->panTarget[0] = svoice->panning[0] = (u32)svoice->setup.pan << 16;
    svoice->panTarget[1] = svoice->panning[1] = 0;
    svoice->volume = (u32)svoice->setup.vol << 16;
    svoice->volTable = 0;
    svoice->orgVolume = svoice->volume;
    svoice->midi = svoice->setup.midi;
    svoice->midiSet = svoice->setup.midiSet;
    svoice->section = svoice->setup.section;
    svoice->track = svoice->setup.track;
    svoice->itdMode = svoice->setup.itdMode;
    svoice->keyGroup = 0;
    svoice->vibModAddScale = 0;
    svoice->treScale = 0;
    inpInit(svoice);
    if ((lastNote = inpGetMidiLastNote(svoice->midi, svoice->midiSet)) != 0xFF) {
        svoice->lastNote = lastNote;
    } else {
        svoice->lastNote = svoice->orgNote;
    }
    inpSetMidiLastNote(svoice->midi, svoice->midiSet, svoice->orgNote);
    voiceSetLastStarted(svoice);
    svoice->vGroup = svoice->setup.vGroup;
    svoice->studio = svoice->setup.studio;
    svoice->portTime = 0;
    svoice->portDuration = 25600;
    svoice->portType = 0;
    if (svoice->midi != 0xFF) {
        svoice->portLastCtrlState = inpGetMidiCtrl(0x41, svoice->midi, svoice->midiSet);
    } else {
        svoice->portLastCtrlState = 0;
    }
    cd = inpGetChannelDefaults(svoice->midi, svoice->midiSet);
    svoice->pbLowerKeyRange = DP(CHANNEL_DEFAULTS, cd)->pbRange;
    svoice->pbUpperKeyRange = DP(CHANNEL_DEFAULTS, cd)->pbRange;
    svoice->lpfLowerFrqBoundary = DP(CHANNEL_DEFAULTS, cd)->lpfLowerFrqBoundary;
    svoice->lpfUpperFrqBoundary = DP(CHANNEL_DEFAULTS, cd)->lpfUpperFrqBoundary;
    svoice->revVolScale = 0x80;
    svoice->revVolOffset = 0;
    svoice->loop = 0;
    svoice->sweepNum[0] = 0;
    svoice->sweepNum[1] = 0;
    svoice->sweepOff[0] = 0;
    svoice->sweepOff[1] = 0;
    svoice->lfo[0].period = 0;
    svoice->lfo[0].value = 0;
    svoice->lfo[0].lastValue = 0x7FFF;
    svoice->lfo[1].period = 0;
    svoice->lfo[1].value = 0;
    svoice->lfo[1].lastValue = 0x7FFF;
    for (i = 0; i < 3; ++i) svoice->trapEventAddr[i] = 0;
    svoice->trapEventAny = 0;
    svoice->sInfo = 0xFFFFFFFF;
    svoice->playFrq = 0xFFFFFFFF;
    svoice->sampleId = 0xFFFF;
    svoice->pbLast = 0x2000;
    svoice->curOutputVolume = 0;
    svoice->cFlags &= 8;
    svoice->cFlags |= 0x300000000000ull;
    memset(svoice->local_vars, 0, sizeof(svoice->local_vars));
    svoice->waitTime = A_RT;
    svoice->macStartTime = A_RT;
    synthStartSynthJobHandling(svoice);
}

void macHandleActive(SYNTH_VOICE* svoice) {
    u32 ex, p0, i, id, a;
    s32 x;

    if (svoice->cFlags & 3) a_arranque(svoice);
    lbl_80277BA8.v = 0;
    do {
        if (++lbl_80277BA8.v > 32) break;
        A_CSTEP.para[0] = DP(MSTEP, svoice->curAddr)->para[0];
        A_CSTEP.para[1] = DP(MSTEP, svoice->curAddr)->para[1];
        svoice->curAddr += 8;
        ex = 0;
        p0 = A_CSTEP.para[0];
        switch (p0 & 0x7F) {
        case 0x00: /* mcmdEndOfMacro */
        case 0x01: /* mcmdStop */
            ex = a_fin(svoice);
            break;
        case 0x02: /* mcmdIfKey */
            if ((s32)svoice->curNote >= (s32)((p0 >> 8) & 0xFF)) a_salta(svoice, p0);
            break;
        case 0x03: /* mcmdIfVelocity */
            if (((svoice->volume >> 16) & 0xFF) >= ((p0 >> 8) & 0xFF)) a_salta(svoice, p0);
            break;
        case 0x04:
            ex = mcmdWait(svoice, &A_CSTEP);
            break;
        case 0x05:
            mcmdLoop(svoice, &A_CSTEP);
            break;
        case 0x06: /* mcmdGoto: sin macro, la voz se libera */
            ex = a_salta(svoice, p0) ? 0 : a_fin(svoice);
            break;
        case 0x07: /* mcmdWaitMs: el byte 6 de cstep (los ms) a 1 y mcmdWait */
            A_CSTEP.para[1] = (A_CSTEP.para[1] & ~0xFF00u) | 0x100u;
            ex = mcmdWait(svoice, &A_CSTEP);
            break;
        case 0x08:
            mcmdPlayMacro(svoice, &A_CSTEP);
            break;
        case 0x09: /* mcmdSendKeyOff: la voz (orgNote + b1) << 8 | para[0] & 0xFFFF0000 | i, si sigue viva */
            p0 = ((svoice->orgNote + ((p0 >> 8) & 0xFF)) << 8) | (p0 & 0xFFFF0000);
            for (i = 0; i < synthInfo.voiceNum; i++) {
                id = p0 | i;
                if (a_voz(i)->id == id && id != 0xFFFFFFFF && a_voz(id & 0xFF)->id == id) {
                    macSetExternalKeyoff(a_voz(id & 0xFF));
                }
            }
            break;
        case 0x0A: /* mcmdIfModulation */
            if (svoice->midi != 0xFF) {
                x = inpGetModulation(svoice);
                p0 = A_CSTEP.para[0];
                if ((((u32)x >> 7) & 0xFF) >= ((p0 >> 8) & 0xFF)) a_salta(svoice, p0);
            }
            break;
        case 0x0B: /* mcmdSetPianoPanning */
            x = (s32)(((u32)svoice->curNote - ((p0 >> 16) & 0xFF)) << 16);
            x = (s32)((u32)x * (u32)(s32)(s8)(p0 >> 8)) >> 7;
            x += (s32)((p0 >> 8) & 0xFF0000);
            if (x < 0) {
                x = 0;
            } else if (x > 0x7F0000) {
                x = 0x7F0000;
            }
            svoice->panTarget[0] = (u32)x;
            svoice->panning[0] = (u32)x;
            break;
        case 0x0C:
            mcmdSetADSR(svoice, &A_CSTEP);
            break;
        case 0x0D:
            mcmdScaleVolume(svoice, &A_CSTEP);
            break;
        case 0x0E:
            mcmdSetPanning(svoice, &A_CSTEP);
            break;
        case 0x0F:
            mcmdEnvelope(svoice, &A_CSTEP);
            break;
        case 0x10:
            mcmdStartSample(svoice, &A_CSTEP);
            break;
        case 0x11: /* mcmdStopSample */
            hwBreak(svoice->id & 0xFF);
            break;
        case 0x12: /* mcmdKeyOff */
            svoice->cFlags |= 0x80;
            synthKeyStateUpdate(svoice);
            break;
        case 0x13: /* mcmdIfRandom */
            x = (u8)sndRand();
            p0 = A_CSTEP.para[0];
            if ((u32)x >= ((p0 >> 8) & 0xFF)) a_salta(svoice, p0);
            break;
        case 0x14:
            mcmdFadeIn(svoice, &A_CSTEP);
            break;
        case 0x15:
            mcmdSetSurroundPanning(svoice, &A_CSTEP);
            break;
        case 0x16:
            mcmdSetADSRFromCtrl(svoice, &A_CSTEP);
            break;
        case 0x17:
            mcmdRandomKey(svoice, &A_CSTEP);
            break;
        case 0x18:
            ex = mcmdAddKey(svoice, &A_CSTEP);
            break;
        case 0x19: /* mcmdSetKey */
            svoice->curNote = (u16)((p0 >> 8) & 0x7F);
            svoice->curDetune = (s8)(A_CSTEP.para[0] >> 16);
            if (voiceIsLastStarted(svoice) != 0) inpSetMidiLastNote(svoice->midi, svoice->midiSet, (u8)svoice->curNote);
            A_CSTEP.para[0] = 4;
            ex = mcmdWait(svoice, &A_CSTEP);
            break;
        case 0x1A: /* mcmdLastKey: tope 0-127 */
            svoice->curNote = (u16)(svoice->lastNote + (s32)(s8)(p0 >> 8));
            x = svoice->curNote;
            if ((s16)x < 0) {
                x = 0;
            } else if ((u32)x > 0x7F) {
                x = 0x7F;
            }
            svoice->curNote = (u16)x;
            svoice->curDetune = (s8)(A_CSTEP.para[0] >> 16);
            if (svoice->midi != 0xFF) inpSetMidiLastNote(svoice->midi, svoice->midiSet, (u8)svoice->curNote);
            A_CSTEP.para[0] = 4;
            ex = mcmdWait(svoice, &A_CSTEP);
            break;
        case 0x1B:
            mcmdPortamento(svoice, &A_CSTEP);
            break;
        case 0x1C:
            mcmdVibrato(svoice, &A_CSTEP);
            break;
        case 0x1D:
            ex = a_barrido(svoice, 0);
            break;
        case 0x1E:
            ex = a_barrido(svoice, 1);
            break;
        case 0x1F: /* mcmdSetPitch: frecuencia de 24 bits; con muestra (sInfo != -1), DoSetPitch */
            svoice->playFrq = p0 >> 8;
            svoice->playFrq = svoice->playFrq | (A_CSTEP.para[1] & 0xFF);
            if (svoice->sInfo != 0xFFFFFFFF) DoSetPitch(svoice);
            break;
        case 0x20:
            mcmdSetPitchADSR(svoice, &A_CSTEP);
            break;
        case 0x21: /* mcmdScaleVolumeDLS */
            a = (p0 >> 8) & 0xFFFF;
            if ((p0 >> 24) == 0) {
                svoice->volume = ((svoice->volume >> 5) * a) >> 7;
            } else {
                svoice->volume = ((svoice->orgVolume >> 5) * a) >> 7;
            }
            if (svoice->volume > 0x7F0000) svoice->volume = 0x7F0000;
            svoice->cFlags |= 0x100000000000ull;
            break;
        case 0x22: /* mcmdSetMod2Vibrato */
            svoice->vibModAddScale = (s16)((s32)(s8)(p0 >> 8) << 8);
            x = svoice->vibModAddScale;
            if (x >= 0) {
                svoice->vibModAddScale = (s16)(x + ((s32)(s8)(A_CSTEP.para[0] >> 16) << 8) / 100);
            } else {
                svoice->vibModAddScale = (s16)(x - ((s32)(s8)(A_CSTEP.para[0] >> 16) << 8) / 100);
            }
            break;
        case 0x23: /* mcmdSetupTremolo */
            svoice->treScale = (u16)(p0 >> 8);
            svoice->treModAddScale = (u16)A_CSTEP.para[1];
            svoice->treCurScale = 1.0f; /* lbl_8027C404 */
            break;
        case 0x24: /* mcmdReturn */
            if (svoice->callStackEntryNum != 0) {
                svoice->addr = a_w32(GADDR(svoice), 0x6C + svoice->callStackIndex * 8)->v;
                svoice->curAddr = a_w32(GADDR(svoice), 0x70 + svoice->callStackIndex * 8)->v;
                svoice->callStackIndex = (u8)((svoice->callStackIndex - 1) & 3);
                svoice->callStackEntryNum--;
            }
            break;
        case 0x25:
            ex = mcmdGosub(svoice, &A_CSTEP);
            break;
        case 0x28: /* mcmdTrapEvent: la trampa de tipo b1 (sin tope); tipo 0 con pedal y keyoff pendientes → keyoff diferido */
            a = dataGetMacro((u16)(p0 >> 16));
            if (a != 0) {
                p0 = A_CSTEP.para[0];
                i = (p0 >> 8) & 0xFF;
                a_w32(GADDR(svoice), 0x50 + i * 4)->v = a;
                a_w32(GADDR(svoice), 0x5C + i * 4)->v = a + ((A_CSTEP.para[1] & 0xFFFF) << 3);
                svoice->trapEventAny = 1;
                if (i == 0 && (svoice->cFlags & 0x10000000008ull) == 0x10000000008ull) svoice->cFlags |= 0x40000000000ull;
            }
            break;
        case 0x29: /* mcmdUntrapEvent */
            a_w32(GADDR(svoice), 0x50 + ((p0 >> 8) & 0xFF) * 4)->v = 0;
            for (i = 0; (u8)i < 3; i++) {
                if (svoice->trapEventAddr[(u8)i] != 0) goto sigue;
            }
            svoice->trapEventAny = 0;
            break;
        case 0x2A:
            mcmdSendMessage(svoice, &A_CSTEP);
            break;
        case 0x2B: /* mcmdGetMessage: el siguiente mensaje (o 0) a la variable para[0] >> 8 (5 bits) */
            x = 0;
            if (svoice->mesgNum != 0) {
                x = (s32)a_w32(GADDR(svoice), 0x444 + svoice->mesgRead * 4)->v; /* mesgQueue[mesgRead], sin tope */
                svoice->mesgRead = (u8)((svoice->mesgRead + 1) & 3);
                svoice->mesgNum--;
            }
            a_var(svoice, (A_CSTEP.para[0] >> 8) & 0x1F, x);
            break;
        case 0x2C:
            mcmdGetVID(svoice, &A_CSTEP);
            break;
        case 0x30: /* mcmdAddAgeCounter */
            x = (s32)(svoice->age >> 15) + (s16)(p0 >> 16);
            if (x < 0) {
                svoice->age = 0;
            } else if (x > 0xFFFF) {
                svoice->age = 0x7FFF8000;
            } else {
                svoice->age = (u32)x << 15;
            }
            a_prioridad(svoice);
            break;
        case 0x31: /* mcmdSetAgeCounter */
            svoice->age = (p0 >> 1) & 0x7FFF8000;
            a_prioridad(svoice);
            break;
        case 0x32: /* mcmdSendFlag: synthGlobalVariable[b1] (sin tope) */
            a_w32(GADDR(synthGlobalVariable), ((p0 >> 8) & 0xFF) * 4)->v = (p0 >> 16) & 0xFF;
            break;
        case 0x33: /* mcmdSetPitchWheelRange */
            svoice->pbLowerKeyRange = (u8)(p0 >> 16);
            svoice->pbUpperKeyRange = (u8)(A_CSTEP.para[0] >> 8);
            break;
        case 0x34: /* mcmdScaleReverb */
            svoice->revVolScale = (u8)(p0 >> 8);
            svoice->revVolOffset = (u8)(A_CSTEP.para[0] >> 16);
            break;
        case 0x35: /* mcmdSetPitchbendAfterKeyOff */
            svoice->cFlags |= 0x10000;
            break;
        case 0x36: /* mcmdSetPriority */
            voiceSetPriority(svoice, (u8)(p0 >> 8));
            break;
        case 0x37: /* mcmdAddPriority: tope 0-255 */
            x = (s16)(svoice->prio + (s16)(p0 >> 16));
            voiceSetPriority(svoice, (u8)(x < 0 ? 0 : x > 0xFF ? 0xFF : x));
            break;
        case 0x38: /* mcmdSetAgeCounterSpeed */
            a = A_CSTEP.para[1];
            if (a != 0) {
                svoice->ageSpeed = (u16)((svoice->age >> 8) / a);
            } else {
                svoice->ageSpeed = 0;
            }
            break;
        case 0x39: /* mcmdSetAgeCounterByVolume */
            a = (p0 >> 16) + (u32)((s32)((A_CSTEP.para[1] & 0xFFFF) * ((svoice->volume >> 16) & 0xFF)) >> 7);
            svoice->age = a <= 60000 ? a << 15 : 0x75300000;
            a_prioridad(svoice);
            break;
        case 0x40:
            mcmdVolumeSelect(svoice, &A_CSTEP);
            break;
        case 0x41:
            mcmdPanningSelect(svoice, &A_CSTEP);
            break;
        case 0x42:
            mcmdPitchWheelSelect(svoice, &A_CSTEP);
            break;
        case 0x43:
            mcmdModWheelSelect(svoice, &A_CSTEP);
            break;
        case 0x44:
            mcmdPedalSelect(svoice, &A_CSTEP);
            break;
        case 0x45:
            mcmdPortamentoSelect(svoice, &A_CSTEP);
            break;
        case 0x46:
            mcmdReverbSelect(svoice, &A_CSTEP);
            break;
        case 0x47:
            mcmdSurroundPanningSelect(svoice, &A_CSTEP);
            break;
        case 0x48:
            mcmdDopplerSelect(svoice, &A_CSTEP);
            break;
        case 0x49:
            mcmdTremoloSelect(svoice, &A_CSTEP);
            break;
        case 0x4A:
            mcmdPreAuxASelect(svoice, &A_CSTEP);
            break;
        case 0x4B:
            mcmdPreAuxBSelect(svoice, &A_CSTEP);
            break;
        case 0x4C:
            mcmdPostAuxBSelect(svoice, &A_CSTEP);
            break;
        case 0x4D:
            mcmdAuxAFXSelect(svoice, &A_CSTEP);
            break;
        case 0x4E:
            mcmdAuxBFXSelect(svoice, &A_CSTEP);
            break;
        case 0x50: { /* mcmdSetupLFO: lfo[b1] (sin tope): periodo para[0] >> 16 ms; si ya corría, la fase para[1] & 0xFFFF ms */
            gu32 t0, t1;

            t0.v = p0 >> 16;
            sndConvertMs(&t0);
            a = GADDR(svoice) + ((p0 >> 8) & 0xFF) * 0xC;
            if (a_w32(a, 0x1C4)->v != 0) {
                t1.v = A_CSTEP.para[1] & 0xFFFF;
                sndConvertMs(&t1);
                a_w32(a, 0x1C0)->v = t1.v;
            }
            a_w32(a, 0x1C4)->v = t0.v;
            break;
        }
        case 0x58: /* mcmdModeSelect */
            svoice->volTable = ((p0 >> 8) & 0xFF) != 0;
            svoice->itdMode = ((A_CSTEP.para[0] >> 16) & 0xFF) == 0;
            break;
        case 0x59:
            mcmdSetKeyGroup(svoice, &A_CSTEP);
            break;
        case 0x5A: /* mcmdSRCModeSelect */
            hwSetSRCType(svoice->id & 0xFF, (u8)(p0 >> 8));
            hwSetPolyPhaseFilter(svoice->id & 0xFF, (u8)(A_CSTEP.para[0] >> 16));
            svoice->cFlags |= 0x80000000000ull;
            break;
        case 0x5E:
            mcmdFilterSwitchSelect(svoice, &A_CSTEP);
            break;
        case 0x5F:
            mcmdFilterParameterSelect(svoice, &A_CSTEP);
            break;
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
            mcmdVarCalculation(svoice, &A_CSTEP, (u8)((p0 & 0x7F) - 0x60));
            break;
        case 0x65: /* mcmdSetVarImmediate: con b1, un controlador externo; si no, la variable b2 (5 bits) */
            x = (s16)A_CSTEP.para[1];
            if ((p0 >> 8) & 0xFF) {
                inpSetExCtrl(svoice, (u8)(p0 >> 16), (s16)x);
            } else {
                a_var(svoice, (p0 >> 16) & 0x1F, x);
            }
            break;
        case 0x70:
        case 0x71:
            mcmdIfVarCompare(svoice, &A_CSTEP, (u8)((p0 & 0x7F) - 0x70));
            break;
        }
    sigue:;
    } while (ex == 0);
}

/* el tic de las macros: las de la cola de tiempo cuyo wait ya llegó pasan a activas (waitTime = su wait); cada activa, tras la trampa
 * de fin de muestra (tipo 1) si el hardware ya no suena, se interpreta; luego avanza macRealTime */
void macHandle(u32 deltaTime) {
    SYNTH_VOICE* svoice;
    SYNTH_VOICE* nextSv;
    u64 w;

    for (svoice = A_TQ; svoice != NULL && svoice->wait <= A_RT;) {
        nextSv = A_NEXT(svoice, nextTimeQueueMacro);
        w = svoice->wait;
        macMakeActive(svoice);
        svoice->waitTime = w;
        svoice = nextSv;
    }
    for (svoice = A_ACT; svoice != NULL; svoice = nextSv) {
        nextSv = A_NEXT(svoice, nextMacActive);
        if (svoice->trapEventAny != 0 && svoice->trapEventAddr[1] != 0) {
            if (!(svoice->cFlags & 0x20) && hwIsActive(svoice->id & 0xFF) == 0 && svoice->trapEventAny != 0 &&
                svoice->trapEventAddr[1] != 0) {
                svoice->curAddr = svoice->trapEventCurAddr[1];
                svoice->addr = svoice->trapEventAddr[1];
                svoice->trapEventAddr[1] = 0;
                macMakeActive(svoice);
            }
        }
        macHandleActive(svoice);
    }
    A_RT += deltaTime;
}

/* la cola de tiempo, ordenada por wait (tras los de igual wait) */
void TimeQueueAdd(SYNTH_VOICE* svoice) {
    SYNTH_VOICE* sv;
    SYNTH_VOICE* lastSv = NULL;

    for (sv = A_TQ; sv != NULL && sv->wait < svoice->wait;) {
        lastSv = sv;
        sv = A_NEXT(sv, nextTimeQueueMacro);
    }
    if (sv == NULL) {
        if (lastSv == NULL) {
            DP_SET(lbl_80277BA0.v, svoice);
            svoice->nextTimeQueueMacro = 0;
            svoice->prevTimeQueueMacro = 0;
        } else {
            DP_SET(lastSv->nextTimeQueueMacro, svoice);
            DP_SET(svoice->prevTimeQueueMacro, lastSv);
            svoice->nextTimeQueueMacro = 0;
        }
    } else {
        DP_SET(svoice->nextTimeQueueMacro, sv);
        svoice->prevTimeQueueMacro = sv->prevTimeQueueMacro;
        if (sv->prevTimeQueueMacro != 0) {
            DP_SET(A_NEXT(sv, prevTimeQueueMacro)->nextTimeQueueMacro, svoice);
        } else {
            DP_SET(lbl_80277BA0.v, svoice);
        }
        DP_SET(sv->prevTimeQueueMacro, svoice);
    }
}

/* UnYieldMacro (incrustada): fuera de la cola de tiempo (wait ni 0 ni -1), wait 0, waitTime = ahora, sin los bits de espera */
static void a_unyield(SYNTH_VOICE* svoice, u32 update) {
    if (svoice->wait == 0) return;
    if (svoice->wait != ~(u64)0) {
        if (svoice->prevTimeQueueMacro == 0) {
            lbl_80277BA0.v = svoice->nextTimeQueueMacro;
        } else {
            A_NEXT(svoice, prevTimeQueueMacro)->nextTimeQueueMacro = svoice->nextTimeQueueMacro;
        }
        if (svoice->nextTimeQueueMacro != 0) A_NEXT(svoice, nextTimeQueueMacro)->prevTimeQueueMacro = svoice->prevTimeQueueMacro;
    }
    if (update) synthForceLowPrecisionUpdate(svoice);
    svoice->wait = 0;
    svoice->waitTime = A_RT;
    svoice->cFlags &= ~(u64)0x40004;
}

void macMakeActive(SYNTH_VOICE* svoice) {
    if (svoice->macState == MAC_STATE_RUNNABLE) return;
    a_unyield(svoice, 1);
    svoice->nextMacActive = lbl_80277BA4.v;
    if (lbl_80277BA4.v != 0) DP_SET(A_ACT->prevMacActive, svoice);
    svoice->prevMacActive = 0;
    DP_SET(lbl_80277BA4.v, svoice);
    svoice->macState = MAC_STATE_RUNNABLE;
}

/* fuera de las activas si lo estaba; al pararla (STOPPED), también fuera de la cola de tiempo (sin forzar la actualización) */
void macMakeInactive(SYNTH_VOICE* svoice, MAC_STATE newState) {
    if (svoice->macState == newState) return;
    if (svoice->macState == MAC_STATE_RUNNABLE) {
        if (svoice->prevMacActive == 0) {
            lbl_80277BA4.v = svoice->nextMacActive;
        } else {
            A_NEXT(svoice, prevMacActive)->nextMacActive = svoice->nextMacActive;
        }
        if (svoice->nextMacActive != 0) A_NEXT(svoice, nextMacActive)->prevMacActive = svoice->prevMacActive;
    }
    if (newState == MAC_STATE_STOPPED) a_unyield(svoice, 0);
    svoice->macState = newState;
}

/* ==== T8.11 (B): macStart, macInit, notificaciones; órdenes de flujo y muestra ==== */
/* RKO (19/11/26 02:27) — T8.11 (B): el arranque de una macro (macStart, con macMakeInactive/macMakeActive incrustadas como en el DOL),
 * macInit, las notificaciones a la VM (fin de muestra, keyoff externo, pedal; ExecuteTrap incrustada) y las órdenes de flujo y muestra
 * (mcmdWait, mcmdGosub, mcmdLoop, mcmdPlayMacro, mcmdAddKey, mcmdStartSample). Escrito DESDE EL ASM (build/G4NJDA/asm/musyx/synthmacros.s;
 * esta TU no casa con libs/musyx, que solo da nombres y estructura): las condiciones de 64 bits de cFlags como las parejas and/xor/or. del
 * asm, el resto de sndRand con divwu (mcmdWait) o divw (mcmdLoop, PPC_DIVW: con para[1] >> 16 = 0 divide entre 0), las claves con signo de
 * 8 bits y los topes 0..0x7F con las comparaciones del asm. */
#include "guest/ppcint.h"
#include "musyx/mx_data.h"
#include "musyx/mx_hw.h"
#include "musyx/mx_macros.h"
#include "musyx/mx_voice.h"

/* lo que llaman y aún no tiene C (en el híbrido, el asm); u8 donde el llamado hace clrlwi */
void sndConvertTicks(gu32* time, SYNTH_VOICE* svoice);      /* snd_service.c (sndRand y sndConvertMs, en mx_macros.h) */
u16 seqGetMIDIPriority(u8 set, u8 channel);                 /* seq_api.c */
void inpResetMidiCtrl(u8 ch, u8 set, u32 coldReset);        /* snd_midictrl.c */
void inpResetChannelDefaults(u8 midi, u8 midiSet);

/* newsmp, la estática de mcmdStartSample (.bss) */
extern SAMPLE_INFO lbl_80269770;

/* las variables de la TU (mx_macros.h): macRealTime (u64 de la .sbss) y las dos raíces, como direcciones de consola */
#define MB_REALTIME lbl_80277B98.v
#define MB_COLA lbl_80277BA0.v
#define MB_ACTIVAS lbl_80277BA4.v

static SYNTH_VOICE* mb_voz(u32 i) { return DP(SYNTH_VOICE, synthVoice.v + i * (u32)sizeof(SYNTH_VOICE)); }

/* ExecuteTrap (incrustada en las tres notificaciones): salta a la trampa t si la hay y activa la macro */
static u32 mb_trampa(SYNTH_VOICE* svoice, u32 t) {
    if (svoice->trapEventAny != 0 && svoice->trapEventAddr[t] != 0) {
        svoice->curAddr = svoice->trapEventCurAddr[t];
        svoice->addr = svoice->trapEventAddr[t];
        svoice->trapEventAddr[t] = 0;
        macMakeActive(svoice);
        return 1;
    }
    return 0;
}

/* WAIT: espera ms o ticks (relativos al último despertar, a la hora actual, absolutos o desde el arranque); con el bit 8 de para[0] la
 * corta el keyoff (con el pedal pisado queda pendiente), con el bit 24 el fin de muestra; 0xFFFF = para siempre. 1 = la macro se duerme */
u32 mcmdWait(SYNTH_VOICE* svoice, MSTEP* cstep) {
    gu32 ms; /* en la pila: sndConvertMs/sndConvertTicks lo reescriben */
    u32 w;

    ms.v = cstep->para[1] >> 16;
    if (ms.v == 0) return 0;
    if ((cstep->para[0] >> 8) & 1) {
        if ((svoice->cFlags & 0x8ull) != 0) {
            if ((svoice->cFlags & 0x10000000000ull) == 0) return 0;
            svoice->cFlags |= 0x40000000000ull;
        }
        svoice->cFlags |= 0x4ull;
    } else {
        svoice->cFlags &= ~0x4ull;
    }
    if ((cstep->para[0] >> 24) & 1) {
        if ((svoice->cFlags & 0x20ull) == 0 && hwIsActive(svoice->id & 0xFF) == 0) return 0;
        svoice->cFlags |= 0x40000ull;
    } else {
        svoice->cFlags &= ~0x40000ull;
    }
    if ((cstep->para[0] >> 16) & 1) {
        u32 r = sndRand();
        ms.v = r - PPC_DIVWU(r, ms.v) * ms.v;
    }
    if (ms.v != 0xFFFF) {
        w = (cstep->para[1] >> 8) & 1;
        if (w != 0) {
            sndConvertMs(&ms);
        } else {
            sndConvertTicks(&ms, svoice);
        }
        if (w != 0) {
            if (cstep->para[1] & 1) {
                svoice->wait = svoice->macStartTime + ms.v;
            } else {
                svoice->wait = MB_REALTIME + ms.v;
            }
        } else {
            if (cstep->para[1] & 1) {
                svoice->wait = ms.v;
            } else {
                svoice->wait = svoice->waitTime + ms.v;
            }
        }
        if (!(svoice->wait > MB_REALTIME)) {
            svoice->waitTime = svoice->wait;
            svoice->wait = 0;
        }
    } else {
        svoice->wait = 0xFFFFFFFFFFFFFFFFull;
    }
    if (svoice->wait != 0) {
        if (svoice->wait != 0xFFFFFFFFFFFFFFFFull) TimeQueueAdd(svoice);
        macMakeInactive(svoice, MAC_STATE_YIELDED);
        return 1;
    }
    return 0;
}

/* GOSUB: apila (pila circular de 4) y salta a la macro para[0] >> 16, paso para[1]; sin ella, la voz acaba (mcmdEndOfMacro) */
u32 mcmdGosub(SYNTH_VOICE* svoice, MSTEP* cstep) {
    u32 addr = dataGetMacro(cstep->para[0] >> 16);
    u8 n;

    if (addr != 0) {
        svoice->callStackIndex = (u8)((svoice->callStackIndex + 1) & 3);
        svoice->callStack[svoice->callStackIndex].addr = svoice->addr;
        svoice->callStack[svoice->callStackIndex].curAddr = svoice->curAddr;
        n = (u8)(svoice->callStackEntryNum + 1);
        svoice->callStackEntryNum = n;
        if (n > 4) svoice->callStackEntryNum = 4;
        svoice->addr = addr;
        svoice->curAddr = addr + (cstep->para[1] & 0xFFFF) * 8;
        return 0;
    }
    vidRemoveVoiceReferences(svoice);
    voiceFree(svoice);
    return 1;
}

/* LOOP: repite desde el paso para[1] (para[1] >> 16 veces, o al azar; 0xFFFF = siempre); lo cortan el keyoff sin pedal (bit 8) o el
 * fin de muestra (bit 24) */
void mcmdLoop(SYNTH_VOICE* svoice, MSTEP* cstep) {
    u32 p0;

    if (svoice->loop == 0) {
        if ((cstep->para[0] >> 16) & 1) {
            u32 r = sndRand();
            u32 d = cstep->para[1] >> 16;
            svoice->loop = (u16)(r - (u32)PPC_DIVW((s32)r, (s32)d) * d);
        } else {
            svoice->loop = (u16)(cstep->para[1] >> 16);
        }
        if (svoice->loop == 0xFFFF) goto salta;
        svoice->loop = (u16)(svoice->loop + 1);
    } else if (svoice->loop == 0xFFFF) {
        goto salta;
    }
    svoice->loop = (u16)(svoice->loop - 1);
    if (svoice->loop == 0) return;
salta:
    p0 = cstep->para[0];
    if (((p0 >> 8) & 1) && (svoice->cFlags & 0x10000000008ull) == 0x8ull) {
        svoice->loop = 0;
        return;
    }
    if (((p0 >> 24) & 1) && (svoice->cFlags & 0x20ull) == 0 && hwIsActive(svoice->id & 0xFF) == 0) {
        svoice->loop = 0;
        return;
    }
    svoice->curAddr = svoice->addr + (cstep->para[1] & 0xFFFF) * 8;
}

/* PLAYMACRO: arranca otra macro como hija (tecla relativa a orgNote, con el canal, grupo y estudio de esta) y la encadena */
void mcmdPlayMacro(SYNTH_VOICE* svoice, MSTEP* cstep) {
    s32 key = (s32)svoice->orgNote + (s8)(u8)(cstep->para[0] >> 8);
    u32 k, nc;
    SYNTH_VOICE* nv;

    if (key < 0) {
        k = 0;
    } else if (key > 0x7F) {
        k = 0x7F;
    } else {
        k = (u32)key;
    }
    if (svoice->fxFlag != 0) k |= 0x80;
    svoice->block = 1;
    nc = macStart((u16)(cstep->para[0] >> 16), (u8)(cstep->para[1] >> 16), (u8)(cstep->para[1] >> 24), svoice->allocId, (u8)k,
                  (u8)(svoice->volume >> 16), (u8)(svoice->panning[0] >> 16), svoice->midi, svoice->midiSet, svoice->section,
                  (u16)cstep->para[1], svoice->track, 0, svoice->vGroup, svoice->studio, svoice->itdMode == 0);
    svoice->block = 0;
    if (nc != 0xFFFFFFFFu) {
        nv = mb_voz(nc & 0xFF);
        svoice->lastVID = DP(VID_LIST, nv->vidList)->vid;
        nv->parent = svoice->id;
        if (svoice->child != 0xFFFFFFFFu) {
            nv->child = svoice->child;
            mb_voz(svoice->child & 0xFF)->parent = nc;
        }
        svoice->child = nc;
        if (svoice->fxFlag != 0) synthFXCloneMidiSetup(nv, svoice);
    } else {
        svoice->lastVID = 0xFFFFFFFFu;
    }
}

/* ADDKEY: curNote += clave (o orgNote + clave si para[0] >> 24), topes 0..0x7F (con signo de 16 bits por abajo) y espera como WAIT */
u32 mcmdAddKey(SYNTH_VOICE* svoice, MSTEP* cstep) {
    u32 p0 = cstep->para[0];
    u16 n;

    if ((p0 >> 24) == 0) {
        svoice->curNote = (u16)(svoice->curNote + (s8)(u8)(p0 >> 8));
    } else {
        svoice->curNote = (u16)(svoice->orgNote + (s8)(u8)(p0 >> 8));
    }
    n = svoice->curNote;
    if ((s16)n < 0) {
        n = 0;
    } else if (n > 0x7F) {
        n = 0x7F;
    }
    svoice->curNote = n;
    svoice->curDetune = (s8)(u8)(cstep->para[0] >> 16);
    if (voiceIsLastStarted(svoice) != 0) inpSetMidiLastNote(svoice->midi, svoice->midiSet, (u8)svoice->curNote);
    cstep->para[0] = 4;
    return mcmdWait(svoice, cstep);
}

/* STARTSAMPLE: la muestra (para[0] >> 8) desde un desplazamiento fijo o escalado por el volumen (al revés o al derecho, /127) */
void mcmdStartSample(SYNTH_VOICE* svoice, MSTEP* cstep) {
    SAMPLE_INFO* ns = &lbl_80269770;
    u16 smp = (u16)(cstep->para[0] >> 8);

    if (dataGetSample(smp, ns) != 0) return;
    switch ((s32)(cstep->para[0] >> 24)) {
    case 0:
        ns->offset = cstep->para[1];
        break;
    case 1:
        ns->offset = (cstep->para[1] * (u32)(u8)(0x7F - (svoice->volume >> 16))) / 0x7F;
        break;
    case 2:
        ns->offset = (cstep->para[1] * (u32)(u8)(svoice->volume >> 16)) / 0x7F;
        break;
    default:
        ns->offset = 0;
        break;
    }
    if (ns->offset >= ns->length) ns->offset = ns->length - 1;
    hwInitSamplePlayback(svoice->id & 0xFF, smp, (void*)ns, (svoice->cFlags & 0x100ull) == 0,
                         ((u32)svoice->prio << 24) | (svoice->age >> 15), svoice->id, (svoice->cFlags & 0x80000000000ull) == 0,
                         svoice->itdMode);
    svoice->sInfo = ns->info;
    svoice->sampleId = smp;
    if (svoice->playFrq != 0xFFFFFFFFu) DoSetPitch(svoice);
    svoice->cFlags |= 0x20ull;
    synthKeyStateUpdate(svoice);
}

/* el fin de muestra: con la macro dormida, la trampa 1 o, si esperaba al fin de muestra, la despierta */
void macSampleEndNotify(SYNTH_VOICE* svoice) {
    if (svoice->macState != MAC_STATE_YIELDED) return;
    if (mb_trampa(svoice, 1) == 0 && (svoice->cFlags & 0x40000ull) != 0) macMakeActive(svoice);
}

/* el keyoff de fuera: marca la tecla soltada; con el pedal pisado queda pendiente (0x40000000000), si no, la trampa 0 o despierta la
 * espera que lo esperaba */
void macSetExternalKeyoff(SYNTH_VOICE* svoice) {
    svoice->cFlags |= 0x8ull;
    if (svoice->addr == 0) return;
    if ((svoice->cFlags & 0x10000000000ull) == 0) {
        if (mb_trampa(svoice, 0) == 0 && (svoice->cFlags & 0x4ull) != 0) macMakeActive(svoice);
    } else {
        svoice->cFlags |= 0x40000000000ull;
    }
}

/* el pedal (controlador 64): pisado lo marca; soltado entrega el keyoff pendiente y borra las dos marcas */
void macSetPedalState(SYNTH_VOICE* svoice, u32 state) {
    if (state != 0) {
        svoice->cFlags |= 0x10000000000ull;
        return;
    }
    if (svoice->addr != 0 && (svoice->cFlags & 0x40000000000ull) != 0) {
        if (mb_trampa(svoice, 0) == 0 && (svoice->cFlags & 0x4ull) != 0) macMakeActive(svoice);
    }
    svoice->cFlags &= ~0x50000000000ull;
}

/* macMakeInactive(svoice, MAC_STATE_STOPPED), incrustada en macStart: fuera de la lista de activas y de la cola de tiempo
 * (UnYieldMacro sin synthForceLowPrecisionUpdate) */
static void mb_para(SYNTH_VOICE* svoice) {
    SYNTH_VOICE* p;

    if (svoice->macState == MAC_STATE_STOPPED) return;
    if (svoice->macState == MAC_STATE_RUNNABLE) {
        if (svoice->prevMacActive == 0) {
            MB_ACTIVAS = svoice->nextMacActive;
        } else {
            DP(SYNTH_VOICE, svoice->prevMacActive)->nextMacActive = svoice->nextMacActive;
        }
        if (svoice->nextMacActive != 0) {
            p = DP(SYNTH_VOICE, svoice->nextMacActive);
            p->prevMacActive = svoice->prevMacActive;
        }
    }
    if (svoice->wait != 0) {
        if (svoice->wait != 0xFFFFFFFFFFFFFFFFull) {
            if (svoice->prevTimeQueueMacro == 0) {
                MB_COLA = svoice->nextTimeQueueMacro;
            } else {
                DP(SYNTH_VOICE, svoice->prevTimeQueueMacro)->nextTimeQueueMacro = svoice->nextTimeQueueMacro;
            }
            if (svoice->nextTimeQueueMacro != 0) {
                p = DP(SYNTH_VOICE, svoice->nextTimeQueueMacro);
                p->prevTimeQueueMacro = svoice->prevTimeQueueMacro;
            }
        }
        svoice->wait = 0;
        svoice->waitTime = MB_REALTIME;
        svoice->cFlags &= ~0x40004ull;
    }
    svoice->macState = MAC_STATE_STOPPED;
}

/* macMakeActive, incrustada en macStart (UnYieldMacro con synthForceLowPrecisionUpdate y a la cabeza de la lista de activas) */
static void mb_activa(SYNTH_VOICE* svoice) {
    SYNTH_VOICE* p;

    if (svoice->macState == MAC_STATE_RUNNABLE) return;
    if (svoice->wait != 0) {
        if (svoice->wait != 0xFFFFFFFFFFFFFFFFull) {
            if (svoice->prevTimeQueueMacro == 0) {
                MB_COLA = svoice->nextTimeQueueMacro;
            } else {
                DP(SYNTH_VOICE, svoice->prevTimeQueueMacro)->nextTimeQueueMacro = svoice->nextTimeQueueMacro;
            }
            if (svoice->nextTimeQueueMacro != 0) {
                p = DP(SYNTH_VOICE, svoice->nextTimeQueueMacro);
                p->prevTimeQueueMacro = svoice->prevTimeQueueMacro;
            }
        }
        synthForceLowPrecisionUpdate(svoice);
        svoice->wait = 0;
        svoice->waitTime = MB_REALTIME;
        svoice->cFlags &= ~0x40004ull;
    }
    svoice->nextMacActive = MB_ACTIVAS;
    if (MB_ACTIVAS != 0) DP(SYNTH_VOICE, MB_ACTIVAS)->prevMacActive = GADDR(svoice);
    svoice->prevMacActive = 0;
    MB_ACTIVAS = GADDR(svoice);
    svoice->macState = MAC_STATE_RUNNABLE;
}

/* arranca la macro macid en una voz nueva (bit 7 de key = efecto: su propio canal MIDI); devuelve el vid o 0xFFFFFFFF */
u32 macStart(u16 macid, u8 priority, u8 maxVoices, u32 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u8 section,
             u16 step, u16 trackid, u8 new_vid, u8 vGroup, u8 studio, u32 itd) {
    u32 addr, voice, vid, fx;
    u16 seqPrio;
    SYNTH_VOICE* svoice;

    addr = dataGetMacro(macid);
    if (addr == 0) return 0xFFFFFFFFu;
    fx = key & 0x80;
    if (fx == 0) {
        seqPrio = seqGetMIDIPriority(midiSet, midi);
        if (seqPrio != 0xFFFF) priority = (u8)seqPrio;
    }
    voice = voiceAllocate(priority, maxVoices, allocId, fx != 0);
    if (voice == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    svoice = mb_voz(voice);
    vidRemoveVoiceReferences(svoice);
    mb_para(svoice);
    svoice->cFlags = (svoice->cFlags & 0x10ull) | 0x2ull;
    if (hwIsActive(voice) != 0) svoice->cFlags |= 0x1ull;
    svoice->wait = 0;
    if (fx != 0) {
        svoice->fxFlag = 1;
        key &= 0x7F;
        inpResetMidiCtrl((u8)voice, 0xFF, 1);
        inpResetChannelDefaults((u8)voice, 0xFF);
        svoice->setup.midi = (u8)voice;
        svoice->setup.midiSet = 0xFF;
        svoice->setup.section = 0;
    } else {
        svoice->fxFlag = 0;
        svoice->setup.midi = midi;
        svoice->setup.midiSet = midiSet;
        svoice->setup.section = section;
    }
    svoice->macroId = macid;
    svoice->allocId = allocId;
    svoice->age = 0x75300000;
    svoice->ageSpeed = 0x400;
    svoice->addr = addr;
    svoice->curAddr = addr + (u32)step * 8;
    svoice->orgNote = key;
    svoice->curNote = key;
    svoice->curDetune = 0;
    svoice->setup.vol = vol;
    svoice->setup.pan = panning;
    svoice->setup.track = (u8)trackid;
    svoice->callStackEntryNum = 0;
    svoice->callStackIndex = 0;
    svoice->child = 0xFFFFFFFFu;
    svoice->parent = 0xFFFFFFFFu;
    svoice->lastVID = 0xFFFFFFFFu;
    svoice->setup.vGroup = vGroup;
    svoice->setup.studio = studio;
    svoice->setup.itdMode = itd == 0;
    svoice->mesgWrite = 0;
    svoice->mesgRead = 0;
    svoice->mesgNum = 0;
    svoice->id = voice | ((u32)macid << 16) | ((u32)key << 8);
    voiceSetPriority(svoice, priority);
    vid = vidMakeNew(svoice, new_vid);
    if (vid != 0xFFFFFFFFu) {
        mb_activa(svoice);
        return vid;
    }
    if (hwIsActive(voice) != 0) hwBreak((s32)voice);
    voiceFree(svoice);
    return 0xFFFFFFFFu;
}

/* las colas vacías, el reloj a 0 y todas las voces sin macro */
void macInit(void) {
    u32 i;
    SYNTH_VOICE* svoice;

    MB_ACTIVAS = 0;
    MB_COLA = 0;
    MB_REALTIME = 0;
    for (i = 0; i < synthInfo.voiceNum; i++) {
        svoice = mb_voz(i);
        svoice->addr = 0;
        svoice->macState = MAC_STATE_STOPPED;
        svoice->loop = 0;
    }
}

/* ==== T8.11 (C): órdenes de tono, ADSR, panorama y volumen ==== */
/* RKO (19/11/26 02:20) — T8.11 (C): las órdenes de tono, ADSR, panorama y volumen de la VM de macros, escritas DESDE EL ASM
 * (build/G4NJDA/asm/musyx/synthmacros.s, 0x801EA658-0x801EB5E8; mismas direcciones en SG4JDA): mcmdVibrato, DoSetPitch, mcmdSetADSR,
 * mcmdSetADSRFromCtrl, mcmdSetPitchADSR, mcmdSetPanning/mcmdSetSurroundPanning (DoPanningSetup incrustada en las dos), mcmdScaleVolume,
 * mcmdEnvelope/mcmdFadeIn (DoEnvelopeCalculation incrustada) y mcmdRandomKey (con mcmdSetKey incrustada). Nombres y estructura de
 * libs/musyx/src/musyx/runtime/synthmacros.c (AxioDL, MIT) como guía; manda el asm:
 * - cstep es el MSTEP que macHandleActive copia en .sbss (lbl_80277B90); svoice, la voz. Las órdenes son globales en el DOL.
 * - Las curvas (dataGetCurve) viven en los bancos en little-endian: se leen byte a byte de la RAM de consola, como el asm.
 * - Las tablas se leen de la RAM de consola sin comprobar el índice, como el asm (aritmética de direcciones): kf de DoSetPitch
 *   (lbl_8021D608, su bucle no tiene tope), dspDLSVolTab (lbl_8021E3D4, 131 floats; índices hasta 2047 o 511), midi2TimeTab
 *   (lbl_8021D624, índices hasta 511) y dspScale2IndexTab.
 * - Coma flotante con ppcfp.h, cada fmuls con sus operandos en el orden del asm; las constantes de .sdata2 (0x8027C3E0-0x8027C403) como
 *   literales con sus bits: 4096.0f, 2^-23 (FLT_EPSILON), 2^-7 y 1023.0f. Divisiones con PPC_DIVW/PPC_DIVWU (Gekko no atrapa).
 * - mcmdRandomKey devuelve lo que devuelve mcmdWait (r3 queda intacto tras el bl; libs/musyx la declara void); macHandleActive no lo
 *   mira. Nada mira el interruptor (mx_port.h). */
#include <stddef.h>

#include "guest/ppcfp.h"
#include "guest/ppcint.h"
#include "musyx/mx_data.h"
#include "musyx/mx_hw.h"
#include "musyx/mx_synth.h"
#include "musyx/mx_voice.h"

/* lo que llaman y aún no tiene C (en el híbrido, el asm) o es de otro bloque */
void sndConvertMs(gu32* time);                         /* snd_service.c */
void sndConvertTicks(gu32* time, SYNTH_VOICE* svoice);
u32 sndConvert2Ms(u32 time);
u16 sndRand(void);                                     /* el asm solo usa los 16 bits bajos (clrlwi) */
void adsrSetup(ADSR_VARS* adsr);                       /* synth_adsr.c */
u32 mcmdWait(SYNTH_VOICE* svoice, MSTEP* cstep);       /* bloque B */

/* tablas del DOL (.data de synthmacros.c y hw_dspctrl.c) */
extern gu16 lbl_8021D608[14];                          /* kf de DoSetPitch: 4096 … 8192 (2^(n/12) en 4.12) y un 0 */
extern gs32 lbl_8021D624[129];                         /* midi2TimeTab */
extern gf32 lbl_8021E3D4[131];                         /* dspDLSVolTab */
extern gu8 dspScale2IndexTab[1024];

#define K_4096    4096.0f   /* lbl_8027C3E0 0x45800000 */
#define K_FLT_EPS 0x1p-23f  /* lbl_8027C3E4 0x34000000 */
#define K_1_128   0x1p-7f   /* lbl_8027C3E8 0x3C000000 */
#define K_1023    1023.0f   /* lbl_8027C400 0x447FC000 */

static u8 c_b8(u32 a) { return DP(gu8, a)->v; }
/* un u16 little-endian (lhz y el giro de bytes de srawi/rlwimi) y un u32 little-endian (cuatro lbz y rlwimi) */
static u16 c_le16(u32 a) { u16 x = DP(gu16, a)->v; return (u16)((x >> 8) | (x << 8)); }
static u32 c_le32(u32 a) { return c_b8(a) | (u32)c_b8(a + 1) << 8 | (u32)c_b8(a + 2) << 16 | (u32)c_b8(a + 3) << 24; }
static u16 c_kf(u32 i) { return DP(gu16, GADDR(lbl_8021D608) + i * 2)->v; }
static f32 c_dlsvol(u32 i) { return DP(gf32, GADDR(lbl_8021E3D4) + i * 4)->v; }
static s32 c_m2t(u32 i) { return DP(gs32, GADDR(lbl_8021D624) + i * 4)->v; }
static u8 c_s2i(u32 i) { return DP(gu8, GADDR(dspScale2IndexTab) + i)->v; }
/* un campo u32 de la voz por su desplazamiento (no se toma la dirección de un campo big-endian) */
static gu32* c_campo(SYNTH_VOICE* sv, u32 off) { return DP(gu32, GADDR(sv) + off); }

/* el vibrato: modo (bits 0-1 del byte alto de para[0]: 0x4000 en cFlags), periodo en ms (bit 0 de para[1] >> 8) o en ticks; con periodo 0
 * se apaga (0x2000). Rango en teclas (s8, para[0] >> 8) y centésimas (s8, para[0] >> 16); el signo decide la fase de partida. */
void mcmdVibrato(SYNTH_VOICE* svoice, MSTEP* cstep) {
    gu32 time;
    s8 kr, cr;

    if ((cstep->para[0] >> 24) & 3) {
        svoice->cFlags |= 0x4000;
    } else {
        svoice->cFlags &= ~(u64)0x4000;
    }
    time.v = cstep->para[1] >> 16;
    if ((cstep->para[1] >> 8) & 1) {
        sndConvertMs(&time);
    } else {
        sndConvertTicks(&time, svoice);
    }
    if (time.v == 0) {
        svoice->cFlags &= ~(u64)0x2000;
        return;
    }
    svoice->cFlags |= 0x2000;
    svoice->vibPeriod = time.v;
    kr = (s8)(cstep->para[0] >> 8);
    cr = (s8)(cstep->para[0] >> 16);
    if (kr < 0) {
        svoice->vibCentRange = (u8)(cr < 0 ? -cr : cr);
        svoice->vibKeyRange = (u8)-kr;
        svoice->vibCurTime = svoice->vibPeriod >> 1;
        return;
    }
    if (cr < 0) {
        if (kr == 0) {
            svoice->vibCentRange = (u8)-cr;
            svoice->vibCurTime = svoice->vibPeriod >> 1;
        } else {
            svoice->vibCentRange = (u8)(100 - cr);
            kr--;
            svoice->vibCurTime = 0;
        }
    } else {
        svoice->vibCentRange = (u8)cr;
        svoice->vibCurTime = 0;
    }
    svoice->vibKeyRange = (u8)kr;
}

/* la nota y la desafinación (centésimas) de la frecuencia de reproducción frente a la de la muestra (24 bits bajos de playFrq y de
 * sInfo; la nota base de la muestra, el byte alto de sInfo). La razón en 4.12 (frq << 12 da la vuelta como en el asm), la octava por
 * potencias de 2 (11 como mucho) y el semitono buscando hacia abajo en kf SIN tope (como el asm: con una razón ≤ 4096 lee antes de la
 * tabla). */
void DoSetPitch(SYNTH_VOICE* svoice) {
    u32 frq = svoice->playFrq & 0xFFFFFF;
    u32 ofrq = svoice->sInfo & 0xFFFFFF;
    u32 f, of, no, i;
    s32 key, oKey;

    if (ofrq == frq) {
        svoice->curNote = (u16)(svoice->sInfo >> 24);
        svoice->curDetune = 0;
        return;
    }
    if (ofrq < frq) {
        f = PPC_DIVWU(frq << 12, ofrq);
    } else {
        f = PPC_DIVWU(ofrq << 12, frq);
    }
    of = f >> 12;
    for (no = 0; no < 11; no++) {
        if (of < (1u << (no + 1))) break;
    }
    f = PPC_DIVWU(f, 1u << no);
    for (i = 11;; i--) {
        if (f > c_kf(i)) break;
    }
    if (ofrq < frq) {
        svoice->curNote = (u16)((svoice->sInfo >> 24) + (no * 12 + i));
        svoice->curDetune = (s8)PPC_DIVWU((f - c_kf(i)) * 100, (u32)(c_kf(i + 1) - c_kf(i)));
        return;
    }
    key = (s32)(i + no * 12);
    oKey = (s32)(svoice->sInfo >> 24);
    if (key > oKey) {
        svoice->curDetune = 0;
        svoice->curNote = 0;
    } else {
        svoice->curNote = (u16)(oKey - key);
        svoice->curDetune = (s8)PPC_DIVWU(((u32)c_kf(i) - f) * 100, (u32)(c_kf(i + 1) - c_kf(i)));
    }
}

/* la envolvente de volumen desde una curva (id = (para[0] >> 8) & 0xFFFF): byte alto de para[0] 0 = lineal (4 u16), si no DLS (tiempos
 * en «time cents», escalas por volumen y nota si no son 0x80000000) */
void mcmdSetADSR(SYNTH_VOICE* svoice, MSTEP* cstep) {
    ADSR_INFO adsr;
    u32 p;
    s32 ascale, dscale;

    p = dataGetCurve((u16)(cstep->para[0] >> 8));
    if (p == 0) return;
    if ((cstep->para[0] >> 24) == 0) {
        adsr.data.linear.atime = c_le16(p + 0);
        adsr.data.linear.dtime = c_le16(p + 2);
        adsr.data.linear.slevel = c_le16(p + 4);
        adsr.data.linear.rtime = c_le16(p + 6);
        hwSetADSR(svoice->id & 0xFF, (void*)&adsr, 0);
    } else {
        adsr.data.dls.atime = (s32)c_le32(p + 0);
        adsr.data.dls.dtime = (s32)c_le32(p + 4);
        adsr.data.dls.slevel = (u16)PPC_FCTIWZ(PPC_FMULS(K_4096, c_dlsvol((u32)(c_le16(p + 8) >> 5))));
        adsr.data.dls.rtime = c_le16(p + 10);
        ascale = (s32)c_le32(p + 12);
        dscale = (s32)c_le32(p + 16);
        if ((u32)ascale != 0x80000000u) {
            adsr.data.dls.atime += PPC_FCTIWZ(PPC_FMULS(PPC_FMULS(K_FLT_EPS, (f32)svoice->orgVolume), (f32)ascale));
        }
        if ((u32)dscale != 0x80000000u) {
            adsr.data.dls.dtime += PPC_FCTIWZ(PPC_FMULS(PPC_FMULS(K_1_128, (f32)svoice->orgNote), (f32)dscale));
        }
        hwSetADSR(svoice->id & 0xFF, (void*)&adsr, 1);
    }
    svoice->cFlags |= 0x100;
}

/* la envolvente DLS desde controladores MIDI (sostenido: byte alto de para[0]; ataque y caída: bytes 1 y 2; relajación: byte bajo de
 * para[1]); el valor de 14 bits >> 7 indexa las tablas sin tope (el asm enmascara a 9 bits). hwSetADSR modo 2 (ya convertido). */
void mcmdSetADSRFromCtrl(SYNTH_VOICE* svoice, MSTEP* cstep) {
    ADSR_INFO adsr;
    f32 sScale;

    sScale = c_dlsvol((inpGetMidiCtrl((u8)(cstep->para[0] >> 24), svoice->midi, svoice->midiSet) >> 7) & 0x1FF);
    adsr.data.dls.atime = c_m2t((inpGetMidiCtrl((u8)(cstep->para[0] >> 8), svoice->midi, svoice->midiSet) >> 7) & 0x1FF);
    adsr.data.dls.dtime = c_m2t((inpGetMidiCtrl((u8)(cstep->para[0] >> 16), svoice->midi, svoice->midiSet) >> 7) & 0x1FF);
    adsr.data.dls.slevel = (u16)(193 - c_s2i(PPC_FP2U(PPC_FMULS(K_1023, sScale))));
    adsr.data.dls.rtime = (u16)c_m2t((inpGetMidiCtrl((u8)cstep->para[1], svoice->midi, svoice->midiSet) >> 7) & 0x1FF);
    adsr.data.dls.ascale = (s32)0x80000000u;
    adsr.data.dls.dscale = (s32)0x80000000u;
    hwSetADSR(svoice->id & 0xFF, (void*)&adsr, 2);
    svoice->cFlags |= 0x100;
}

/* la envolvente de tono (DLS desde una curva) y su rango en 8.8 semitonos (s8 de para[1]; las centésimas, s8 de para[1] >> 8, en el
 * sentido del signo del rango) */
void mcmdSetPitchADSR(SYNTH_VOICE* svoice, MSTEP* cstep) {
    u32 p, sl, rtime;
    s32 atime, dtime, ascale, dscale, cents;
    u16 slevel;

    p = dataGetCurve((u16)(cstep->para[0] >> 8));
    if (p == 0) return;
    svoice->pitchADSRRange = (s16)((s32)(s8)cstep->para[1] << 8);
    cents = ((s32)(s8)(cstep->para[1] >> 8) << 8) / 100;
    if (svoice->pitchADSRRange >= 0) {
        svoice->pitchADSRRange = (s16)(svoice->pitchADSRRange + cents);
    } else {
        svoice->pitchADSRRange = (s16)(svoice->pitchADSRRange - cents);
    }
    atime = (s32)c_le32(p + 0);
    dtime = (s32)c_le32(p + 4);
    slevel = c_le16(p + 8);
    rtime = c_le16(p + 10);
    ascale = (s32)c_le32(p + 12);
    dscale = (s32)c_le32(p + 16);
    if ((u32)ascale != 0x80000000u) {
        atime += PPC_FCTIWZ(PPC_FMULS(PPC_FMULS(K_FLT_EPS, (f32)svoice->orgVolume), (f32)ascale));
    }
    if ((u32)dscale != 0x80000000u) {
        dtime += PPC_FCTIWZ(PPC_FMULS(PPC_FMULS(K_1_128, (f32)svoice->orgNote), (f32)dscale));
    }
    svoice->pitchADSR.mode = 1;
    svoice->pitchADSR.data.dls.aMode = 0;
    svoice->pitchADSR.data.dls.aTime = adsrConvertTimeCents(atime);
    svoice->pitchADSR.data.dls.dTime = adsrConvertTimeCents(dtime);
    sl = (u32)slevel >> 2;
    if (sl > 0x3FF) sl = 0x3FF;
    svoice->pitchADSR.data.dls.sLevel = (u16)(193 - c_s2i(sl));
    svoice->pitchADSR.data.dls.rTime = rtime;
    adsrSetup(&svoice->pitchADSR);
    svoice->cFlags |= 0x20000000000ull;
}

/* DoPanningSetup (incrustada): panorama inicial (byte 1 de para[0]), destino a + s8 de para[1], en width = para[0] >> 16 ms; el paso
 * se divide entre width SIN convertir (lo convertido solo decide si hay paso) */
static void c_panning(SYNTH_VOICE* svoice, MSTEP* cstep, u32 pi) {
    u32 width = cstep->para[0] >> 16;
    s32 delta;
    gu32* pt = c_campo(svoice, (u32)offsetof(SYNTH_VOICE, panTime) + pi * 4);

    pt->v = width;
    sndConvertMs(pt);
    svoice->panning[pi] = (cstep->para[0] & 0xFF00) << 8;
    delta = (s32)(s8)cstep->para[1] << 16;
    svoice->panTarget[pi] = svoice->panning[pi] + (u32)delta;
    if (svoice->panTime[pi] != 0) {
        svoice->panDelta[pi] = PPC_DIVW(delta, (s32)width);
    } else {
        svoice->panDelta[pi] = delta;
    }
    svoice->cFlags |= 0x200000000000ull;
}

void mcmdSetPanning(SYNTH_VOICE* svoice, MSTEP* cstep) { c_panning(svoice, cstep, 0); }

void mcmdSetSurroundPanning(SYNTH_VOICE* svoice, MSTEP* cstep) { c_panning(svoice, cstep, 1); }

/* TranslateVolume (incrustada): con curva (≠ 0xFFFF y existente), el volumen 16.16 interpolado en la tabla de 128 bytes */
static u32 c_translate(u32 vol, u16 curve) {
    u32 p, vhigh, vlow;
    s32 b0;

    if (curve == 0xFFFF) return vol;
    p = dataGetCurve(curve);
    if (p == 0) return vol;
    vhigh = vol >> 16;
    vlow = vol & 0xFFFF;
    if (vhigh < 0x7F) {
        b0 = c_b8(p + vhigh);
        return vlow * (u32)((s32)c_b8(p + vhigh + 1) - b0) + ((u32)b0 << 16);
    }
    return (u32)c_b8(p + vhigh) << 16;
}

/* escala el volumen (actual, o el original si el byte 1 de para[1] no es 0) por (para[0] >> 8) & 0xFF / 127, suma el byte 2 de para[0]
 * en 16.16, tope 0x7F0000 y la curva (byte alto de para[0] | byte bajo de para[1] << 8) */
void mcmdScaleVolume(SYNTH_VOICE* svoice, MSTEP* cstep) {
    u32 scale = (cstep->para[0] >> 8) & 0xFF;

    if (((cstep->para[1] >> 8) & 0xFF) == 0) {
        svoice->volume = (svoice->volume * scale) / 127u;
    } else {
        svoice->volume = (svoice->orgVolume * scale) / 127u;
    }
    svoice->volume = svoice->volume + (cstep->para[0] & 0xFF0000);
    if (svoice->volume > 0x7F0000) svoice->volume = 0x7F0000;
    svoice->volume = c_translate(svoice->volume, (u16)((cstep->para[0] >> 24) | ((cstep->para[1] & 0xFF) << 8)));
    svoice->cFlags |= 0x100000000000ull;
}

/* DoEnvelopeCalculation (incrustada): del volumen start al destino (volumen · byte 1 de para[0] >> 7 + byte 2 en 16.16, tope y curva) en
 * el tiempo de para[1] >> 16 (ms o ticks), con el paso por ms (al menos 1 ms) */
static void c_envelope(SYNTH_VOICE* svoice, MSTEP* cstep, u32 start) {
    gu32 time;
    s32 mstime;
    u32 tvol;

    time.v = cstep->para[1] >> 16;
    if ((cstep->para[1] >> 8) & 1) {
        sndConvertMs(&time);
    } else {
        sndConvertTicks(&time, svoice);
    }
    mstime = (s32)sndConvert2Ms(time.v);
    if (mstime == 0) mstime = 1;
    tvol = ((svoice->volume * ((cstep->para[0] >> 8) & 0xFF)) >> 7) + (cstep->para[0] & 0xFF0000);
    if (tvol > 0x7F0000) tvol = 0x7F0000;
    tvol = c_translate(tvol, (u16)((cstep->para[0] >> 24) | ((cstep->para[1] & 0xFF) << 8)));
    svoice->envTarget = tvol;
    svoice->envCurrent = start;
    svoice->envDelta = PPC_DIVW((s32)(tvol - start), mstime);
    svoice->volume = start;
    svoice->cFlags |= 0x8000;
}

/* el volumen de partida se lee antes de convertir el tiempo (como el asm) */
void mcmdEnvelope(SYNTH_VOICE* svoice, MSTEP* cstep) { c_envelope(svoice, cstep, svoice->volume); }

void mcmdFadeIn(SYNTH_VOICE* svoice, MSTEP* cstep) { c_envelope(svoice, cstep, 0); }

/* una tecla al azar entre k1 y k2 (absolutas, ordenadas, o relativas a la nota actual con tope 0-127 si el byte 1 de para[1] no es 0) y
 * la desafinación (al azar entre -100 y 100 si el byte bajo de para[1] no es 0, si no el byte 2 de para[0]); luego mcmdSetKey
 * (incrustada): curNote, curDetune, la última nota del canal si es la última voz arrancada y la espera de 4 (mcmdWait). */
u32 mcmdRandomKey(SYNTH_VOICE* svoice, MSTEP* cstep) {
    u32 k1, k2, t, detune, r;
    s32 i1, i2;

    if (((cstep->para[1] >> 8) & 0xFF) == 0) {
        k1 = (cstep->para[0] >> 8) & 0xFF;
        k2 = cstep->para[0] >> 24;
        if (k1 > k2) {
            t = k1;
            k1 = k2;
            k2 = t;
        }
    } else {
        i1 = (s32)svoice->curNote - (s32)((cstep->para[0] >> 8) & 0xFF);
        i2 = (s32)svoice->curNote + (s32)(cstep->para[0] >> 24);
        k1 = (u8)(i1 < 0 ? 0 : i1 > 0x7F ? 0x7F : i1);
        k2 = (u8)(i2 < 0 ? 0 : i2 > 0x7F ? 0x7F : i2);
    }
    if (cstep->para[1] & 0xFF) {
        detune = (u8)((u32)sndRand() % 201 - 100);
    } else {
        detune = (cstep->para[0] >> 16) & 0xFF;
    }
    k1 &= 0xFF;
    r = sndRand();
    cstep->para[0] = (detune << 16) | 0x19 |
                     ((k1 + (u32)PPC_MODW((s32)r, (s32)((k2 & 0xFF) - k1 + 1))) << 8);
    cstep->para[1] = 0;
    /* mcmdSetKey */
    svoice->curNote = (u16)((cstep->para[0] >> 8) & 0x7F);
    svoice->curDetune = (s8)(cstep->para[0] >> 16);
    if (voiceIsLastStarted(svoice) != 0) {
        inpSetMidiLastNote(svoice->midi, svoice->midiSet, (u8)svoice->curNote);
    }
    cstep->para[0] = 4;
    return mcmdWait(svoice, cstep);
}

/* ==== T8.12 (A): el resto de las órdenes — *Select, portamento, variables, mensajes, GetVID, SetKeyGroup ==== */
/* RKO (19/11/26 07:13) — T8.12 (orq): bloque de A. */
/* RKO (19/11/26 07:22) — T8.12 (A): las 24 órdenes que faltan de la VM de macros, escritas DESDE EL ASM (build/G4NJDA/asm/musyx/synthmacros.s,
 * 0x801EB5E8-0x801ED0F4); libs/musyx/src/musyx/runtime/synthmacros.c (AxioDL, MIT) solo da nombres y estructura, y manda el asm:
 * - Las 15 mcmd*Select tienen el MISMO asm salvo tres constantes (la máscara de cFlags, el CTRL_DEST de la voz y la bandera de
 *   midiDirtyFlags; comprobado con diff del asm normalizado: en FilterSwitch/FilterParameter la máscara cabe en un li y cambia el orden
 *   de los registros, nada más). Por eso comparten x_select (SelectSource de libs/musyx, incrustada en cada una en el DOL); en las 15 la
 *   bandera no tiene el bit 31 y el compilador quitó la rama de inpSetGlobalMIDIDirtyFlag (x_select la tiene: con esas constantes no se
 *   toma). Las dos *AuxFX leen la máscara y la bandera de sus tablas del .data (lbl_8021D828/48, lbl_8021D858/78) con el índice
 *   para[1] >> 24 SIN tope, como el asm (base + desplazamiento), y su CTRL_DEST en inpAuxA/B[studio][i] (studio sin tope).
 * - varGet32/varSet32/varSet van incrustadas (en el DOL no existen): x_var es la variable (local_vars[i] o synthGlobalVariable[i - 16],
 *   i de 5 bits) por base + desplazamiento; varGet (s16) sí existe y la llama snd_midictrl.c. En mcmdIfVarCompare un controlador externo
 *   vale su u16 SIN signo (clrlwi) y una variable, sus 32 bits; en mcmdVarCalculation y varGet todo pasa por s16 (extsh).
 * - macPostMessage y ExecuteTrap(2) van incrustadas en mcmdSendMessage (x_post); la cola de mensajes, mesgQueue[mesgWrite] sin tope.
 * - op (VarCalculation) y cmp (IfVarCompare) fuera de 0-4 y 0-1 dejan en el asm el r30/r31 del llamador: macHandleActive (único
 *   llamador, comprobado en el asm: casos 0x60-0x64 → op = orden - 0x60; 0x70-0x71 → cmp = orden - 0x70) no los pasa nunca; aquí, 0.
 * Nada mira el interruptor (mx_port.h). */
#include "musyx/mx_macros.h"
#include "musyx/mx_voice.h"

/* lo que llaman y aún no tiene C (snd_midictrl.c, T8.12 C: los prototipos de libs/musyx); u8 donde el llamado hace clrlwi */
void inpAddCtrl(CTRL_DEST* dest, u8 ctrl, s32 scale, u8 comb, u32 isVar);
void inpSetGlobalMIDIDirtyFlag(u8 chan, u8 midiSet, s32 flag);
u16 inpGetExCtrl(SYNTH_VOICE* svoice, u8 ctrl);
void sndConvertTicks(gu32* time, SYNTH_VOICE* svoice); /* snd_service.c (la misma del bloque B) */

/* las tablas de las *AuxFX (.data: u64 mask[4] y u32 dirty[4] de cada una) y los controladores auxiliares de snd_midictrl.c (.bss) */
extern gu32 lbl_8021D828[8];
extern gu32 lbl_8021D848[4];
extern gu32 lbl_8021D858[8];
extern gu32 lbl_8021D878[4];
extern CTRL_DEST inpAuxA[8][4];
extern CTRL_DEST inpAuxB[8][4];

static SYNTH_VOICE* x_voz(u32 i) { return DP(SYNTH_VOICE, synthVoice.v + i * 0x458u); }

/* la variable i (ya en 5 bits): local_vars[i] (+0xAC) o synthGlobalVariable[i - 16] */
static gs32* x_var(SYNTH_VOICE* svoice, u32 i) {
    if (i < 16) return DP(gs32, GADDR(svoice) + 0xAC + i * 4);
    return DP(gs32, GADDR(synthGlobalVariable) + i * 4 - 0x40);
}

/* varGet incrustada (s16): con ctrl, el controlador externo index; si no, la variable index & 0x1F */
static s16 x_get16(SYNTH_VOICE* svoice, u32 ctrl, u32 index) {
    if (ctrl != 0) return (s16)inpGetExCtrl(svoice, (u8)index);
    return (s16)x_var(svoice, index & 0x1F)->v;
}

/* varGet32 incrustada (mcmdIfVarCompare): el controlador externo, su u16 sin signo; la variable, sus 32 bits */
static s32 x_get32(SYNTH_VOICE* svoice, u32 ctrl, u32 index) {
    if (ctrl != 0) return (s32)(u32)inpGetExCtrl(svoice, (u8)index);
    return x_var(svoice, index & 0x1F)->v;
}

/* SelectSource (incrustada en las 17 *Select): con la bandera tst aún sin poner, la pone y combina con 0; si no, combina con el byte
 * bajo de para[1]. La escala, (para[0] & 0xFFFF0000) / 100 con signo, ± ((s8 de para[1] >> 16) << 8) / 100 según su signo; el
 * controlador, el byte 1 de para[0]; «variable» si el byte 1 de para[1] no es 0. Después, la bandera sucia de la voz (o la global MIDI) */
static void x_select(SYNTH_VOICE* svoice, MSTEP* cstep, u32 dest, u64 tst, u32 dirty) {
    u32 comb = 0, p0;
    s32 scale, d;

    if ((svoice->cFlags & tst) == 0) {
        svoice->cFlags |= tst;
    } else {
        comb = cstep->para[1] & 0xFF;
    }
    p0 = cstep->para[0];
    scale = (s32)(p0 & 0xFFFF0000u) / 100;
    d = ((s32)(s8)(cstep->para[1] >> 16) << 8) / 100;
    if (scale < 0) {
        scale -= d;
    } else {
        scale += d;
    }
    inpAddCtrl(DP(CTRL_DEST, dest), (u8)(p0 >> 8), scale, (u8)comb, ((cstep->para[1] >> 8) & 0xFF) != 0);
    if (dirty & 0x80000000u) {
        inpSetGlobalMIDIDirtyFlag(svoice->midi, svoice->midiSet, (s32)dirty);
    } else {
        svoice->midiDirtyFlags |= dirty;
    }
}

/* las 15: CTRL_DEST de la voz (desplazamiento), máscara de cFlags y bandera de midiDirtyFlags */
void mcmdVolumeSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x224, 0x80000ull, 0x1); }
void mcmdPanningSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x248, 0x100000ull, 0x2); }
void mcmdPitchWheelSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x290, 0x200000ull, 0x8); }
void mcmdModWheelSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x2D8, 0x400000ull, 0x20); }
void mcmdPedalSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x2FC, 0x2000000ull, 0x40); }
void mcmdPortamentoSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x320, 0x1000000ull, 0x80); }
void mcmdReverbSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x368, 0x800000ull, 0x200); }
void mcmdPreAuxASelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x344, 0x20000000ull, 0x100); }
void mcmdPreAuxBSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x38C, 0x40000000ull, 0x400); }
void mcmdPostAuxBSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x3B0, 0x80000000ull, 0x800); }
void mcmdSurroundPanningSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x26C, 0x4000000ull, 0x4); }
void mcmdDopplerSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x2B4, 0x8000000ull, 0x10); }
void mcmdTremoloSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x3D4, 0x10000000ull, 0x1000); }
void mcmdFilterSwitchSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x3F8, 0x40ull, 0x2000); }
void mcmdFilterParameterSelect(SYNTH_VOICE* svoice, MSTEP* cstep) { x_select(svoice, cstep, GADDR(svoice) + 0x41C, 0x800ull, 0x4000); }

/* las dos auxiliares: i = para[1] >> 24 (sin tope) en las tablas y en inpAuxA/B[studio][i] (0x90 B por estudio, 0x24 por CTRL_DEST) */
static void x_auxfx(SYNTH_VOICE* svoice, MSTEP* cstep, u32 mask, u32 dirty, u32 aux) {
    u32 i = cstep->para[1] >> 24;
    u64 tst = ((u64)DP(gu32, mask + i * 8)->v << 32) | DP(gu32, mask + i * 8 + 4)->v;

    x_select(svoice, cstep, aux + (u32)svoice->studio * 0x90 + i * 0x24, tst, DP(gu32, dirty + i * 4)->v);
}
void mcmdAuxAFXSelect(SYNTH_VOICE* svoice, MSTEP* cstep) {
    x_auxfx(svoice, cstep, GADDR(lbl_8021D828), GADDR(lbl_8021D848), GADDR(inpAuxA));
}
void mcmdAuxBFXSelect(SYNTH_VOICE* svoice, MSTEP* cstep) {
    x_auxfx(svoice, cstep, GADDR(lbl_8021D858), GADDR(lbl_8021D878), GADDR(inpAuxB));
}

/* PORTAMENTO: tipo (byte 2 de para[0]), duración (para[1] >> 16 en ms con el bit 8 de para[1], si no en ticks) y modo (byte 1):
 * 0 apaga (controlador 0x41 a 0 si hay canal MIDI), 1 enciende (0x41 a 0x7F), 2 enciende si el 0x41 del canal pasa de 0x1F80 */
void mcmdPortamento(SYNTH_VOICE* svoice, MSTEP* cstep) {
    gu32 time; /* en la pila: sndConvertMs/sndConvertTicks lo reescriben */

    svoice->portType = (u8)(cstep->para[0] >> 16);
    time.v = cstep->para[1] >> 16;
    if ((cstep->para[1] >> 8) & 1) {
        sndConvertMs(&time);
    } else {
        sndConvertTicks(&time, svoice);
    }
    svoice->portDuration = time.v;
    switch ((cstep->para[0] >> 8) & 0xFF) {
    case 0:
        if (svoice->midi != 0xFF) inpSetMidiCtrl(0x41, svoice->midi, svoice->midiSet, 0);
        svoice->cFlags &= ~0x400ull;
        return;
    case 1:
        if (svoice->midi != 0xFF) inpSetMidiCtrl(0x41, svoice->midi, svoice->midiSet, 0x7F);
        break;
    case 2:
        if (svoice->midi == 0xFF || inpGetMidiCtrl(0x41, svoice->midi, svoice->midiSet) <= 0x1F80) return;
        break;
    default:
        return;
    }
    if ((svoice->cFlags & 0x400ull) == 0) synthInitPortamento(svoice);
    svoice->cFlags |= 0x400ull;
}

s16 varGet(SYNTH_VOICE* svoice, u32 ctrl, u8 index) { return x_get16(svoice, ctrl, index); }

/* VAR CALCULATION: b1 = b2 op b3 (0 +, 1 -, 2 ·, 3 / con 0 si divide entre 0, 4 + inmediato s16 de para[1] >> 8), todo en s16 y
 * saturado a [-0x8000, 0x7FFF]. Operando 1: controlador si para[0] >> 24, índice para[1] & 0xFF; operando 2: controlador si el byte 1
 * de para[1], índice el byte 2; destino: controlador si el byte 1 de para[0], índice el byte 2 */
void mcmdVarCalculation(SYNTH_VOICE* svoice, MSTEP* cstep, u8 op) {
    s16 s1, s2;
    s32 t;

    s1 = x_get16(svoice, cstep->para[0] >> 24, cstep->para[1] & 0xFF);
    if (op == 4) {
        s2 = (s16)(cstep->para[1] >> 8);
    } else {
        s2 = x_get16(svoice, (cstep->para[1] >> 8) & 0xFF, (cstep->para[1] >> 16) & 0xFF);
    }
    switch (op) {
    case 0:
    case 4:
        t = s1 + s2;
        break;
    case 1:
        t = s1 - s2;
        break;
    case 2:
        t = s1 * s2;
        break;
    case 3:
        t = s2 != 0 ? s1 / s2 : 0;
        break;
    default:
        t = 0; /* inalcanzable (ver arriba) */
        break;
    }
    if (t < -0x8000) {
        t = -0x8000;
    } else if (t > 0x7FFF) {
        t = 0x7FFF;
    }
    if ((cstep->para[0] >> 8) & 0xFF) {
        inpSetExCtrl(svoice, (u8)(cstep->para[0] >> 16), (s16)t);
    } else {
        x_var(svoice, (cstep->para[0] >> 16) & 0x1F)->v = (s16)t;
    }
}

/* IF VAR COMPARE: a (controlador si el byte 1 de para[0], índice el byte 2) y b (controlador si para[0] >> 24, índice para[1] & 0xFF);
 * cmp 0: a == b, 1: a < b con signo; el byte 1 de para[1] invierte; si se cumple, salta al paso para[1] >> 16 de la macro */
void mcmdIfVarCompare(SYNTH_VOICE* svoice, MSTEP* cstep, u8 cmp) {
    s32 a, b;
    u32 result;

    a = x_get32(svoice, (cstep->para[0] >> 8) & 0xFF, (cstep->para[0] >> 16) & 0xFF);
    b = x_get32(svoice, cstep->para[0] >> 24, cstep->para[1] & 0xFF);
    switch (cmp) {
    case 0:
        result = (u32)b - (u32)a == 0;
        break;
    case 1:
        result = a < b;
        break;
    default:
        result = 0; /* inalcanzable (ver arriba) */
        break;
    }
    if ((cstep->para[1] >> 8) & 0xFF) result = (result & 0xFF) == 0;
    if (result & 0xFF) svoice->curAddr = svoice->addr + ((cstep->para[1] >> 16) << 3);
}

/* macPostMessage incrustada: a la voz del vid (si existe y su cola de 4 no está llena) y, si tiene la trampa de mensaje (2), salta */
static void x_post(u32 vid, s32 mesg) {
    SYNTH_VOICE* sv;
    u32 id = vidGetInternalId(vid);

    if (id == 0xFFFFFFFFu) return;
    sv = x_voz(id & 0xFF);
    if (sv->mesgNum >= 4) return;
    sv->mesgNum = sv->mesgNum + 1;
    DP(gs32, GADDR(sv) + 0x444 + (u32)sv->mesgWrite * 4)->v = mesg; /* mesgQueue[mesgWrite], sin tope */
    sv->mesgWrite = (sv->mesgWrite + 1) & 3;
    if (sv->trapEventAny != 0 && sv->trapEventAddr[2] != 0) { /* ExecuteTrap(sv, 2) */
        sv->curAddr = sv->trapEventCurAddr[2];
        sv->addr = sv->trapEventAddr[2];
        sv->trapEventAddr[2] = 0;
        macMakeActive(sv);
    }
}

/* SEND MESSAGE: el mensaje es la variable (para[1] >> 8) & 0x1F. Sin el byte 1 de para[0]: a todas las voces con macro que tocan la
 * macro para[0] >> 16, o, con 0xFFFF, al synthMessageCallback (vid de la voz, mensaje); con él, a la voz cuyo vid está en la variable
 * para[1] & 0x1F */
void mcmdSendMessage(SYNTH_VOICE* svoice, MSTEP* cstep) {
    u32 p1 = cstep->para[1], p0, macro;
    s32 mesg = x_var(svoice, (p1 >> 8) & 0x1F)->v;
    u8 i;

    p0 = cstep->para[0];
    if (((p0 >> 8) & 0xFF) == 0) {
        macro = p0 >> 16;
        if (macro != 0xFFFF) {
            for (i = 0; i < synthInfo.voiceNum; ++i) {
                SYNTH_VOICE* sv = x_voz(i);
                if (sv->addr != 0 && macro == sv->macroId) x_post(DP(VID_LIST, sv->vidList)->vid, mesg);
            }
        } else if (synthMessageCallback.v != 0) {
            GFNCALL(void (*)(u32, s32), synthMessageCallback.v)(DP(VID_LIST, svoice->vidList)->vid, mesg);
        }
    } else {
        x_post((u32)x_var(svoice, p1 & 0x1F)->v, mesg);
    }
}

/* GET VID: a la variable (para[0] >> 8) & 0x1F, el vid de la voz (byte 2 de para[0] = 0) o el último vid arrancado (lastVID) */
void mcmdGetVID(SYNTH_VOICE* svoice, MSTEP* cstep) {
    u32 p0 = cstep->para[0], v;

    if (((p0 >> 16) & 0xFF) == 0) {
        v = DP(VID_LIST, svoice->vidList)->vid;
    } else {
        v = svoice->lastVID;
    }
    x_var(svoice, (p0 >> 8) & 0x1F)->v = (s32)v;
}

/* SET KEY GROUP (0x59, la alcanzan los bancos del juego): el grupo de la voz pasa a 0; con grupo kg (byte 1 de para[0]) != 0, cada voz
 * con macro, sin el bit 1 de cFlags y en ese grupo recibe keyoff (o muere con el byte 2), y la voz entra en el grupo */
void mcmdSetKeyGroup(SYNTH_VOICE* svoice, MSTEP* cstep) {
    u32 i, kg, kill;

    svoice->keyGroup = 0;
    kg = (cstep->para[0] >> 8) & 0xFF;
    kill = ((cstep->para[0] >> 16) & 0xFF) != 0;
    if (kg == 0) return;
    for (i = 0; i < synthInfo.voiceNum; ++i) {
        SYNTH_VOICE* sv = x_voz(i);
        if (sv->addr != 0 && (sv->cFlags & 2ull) == 0 && kg == sv->keyGroup) {
            if (kill == 0) {
                macSetExternalKeyoff(sv);
            } else {
                voiceKill(i);
            }
        }
    }
    svoice->keyGroup = (u8)kg;
}
