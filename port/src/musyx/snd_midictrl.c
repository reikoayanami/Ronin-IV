/* RKO (19/11/26 07:13) — T8.12 (orq): esqueleto; C del port de musyx/snd_midictrl.c (0x801F7E74-0x801FA184), los controladores MIDI de MusyX (inp*).
 * La TU casa con libs/musyx: su C es la guía, comprobado contra el asm. Dueño: C.
 * RKO (19/11/26 07:22) — T8.12 (C): los controladores MIDI de MusyX (2.0.3, el C de libs/musyx/src/musyx/runtime/snd_midictrl.c, MIT, escrito sobre
 * la RAM de consola y contrastado con el asm de GNT4). Por canal MIDI (midi_ctrl[8 juegos][16 canales][134]) y por voz de efecto
 * (fx_ctrl[64][134]): los valores de 7 bits de cada controlador (el de 14 bits es MSB << 7 | LSB, con el LSB en ctrl + 32 o ctrl + 1),
 * las RPN (100/101: 0 = rango del pitch bend; 0x7F7D/0x7F7E = límites del filtro paso bajo) con sus valores por defecto de canal, las
 * banderas sucias globales (las auxiliares por estudio) y por voz (midiDirtyFlags, un bit por entrada), las últimas notas, y la
 * mezcla de hasta 4 fuentes de cada entrada de una voz (_GetInputValue: controladores, variables, LFO, nota, volumen, tiempo).
 * Como en el DOL, inpSetRPNLo va incrustada en inpSetMidiCtrl, GetInputValue en las 15 inpGet*, GetGlobalInputValue e
 * inpResetGlobalMIDIDirtyFlag en inpGetAuxA/B, inpResetGlobalMIDIDirtyFlags en inpInit e inpSetMidiCtrl14 en inpSetExCtrl.
 * Los índices (juego, canal, ctrl, estudio, índice) no se comprueban: el asm multiplica sobre la base (con juego 0xFF, las RPN de
 * inpSetMidiCtrl escriben fuera de midi_ctrl, como en la consola). Las funciones no miran el interruptor (mx_port.h). */
#include "musyx/mx_port.h"
#include "musyx/mx_input.h"
#include "musyx/mx_synth.h"
#include "musyx/mx_macros.h"
#include <string.h>

/* las de libs/musyx/include/musyx/sal.h */
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define CLAMP(value, min, max) ((value) > (max) ? (max) : (value) < (min) ? (min) : (value))
#define CLAMP_INV(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))

/* direcciones sin comprobar el índice (el asm multiplica sobre la base) */
static u8* mctrl(u8 set, u8 ch) { return DP(u8, GADDR(midi_ctrl_8026D398) + set * 0x860u + ch * 0x86u); }
static u8* fctrl(u8 ch) { return DP(u8, GADDR(fx_ctrl_80271B18) + ch * 0x86u); }
static CHANNEL_DEFAULTS* chdef(u8 set, u8 ch) { return DP(CHANNEL_DEFAULTS, GADDR(inpChannelDefaults_80271698) + set * 0x90u + ch * 9u); }
static CHANNEL_DEFAULTS* fxdef(u8 ch) { return DP(CHANNEL_DEFAULTS, GADDR(inpFXChannelDefaults_80273C98) + ch * 9u); }
static gu32* gdirty(u8 set, u8 ch) { return DP(gu32, GADDR(inpGlobalMIDIDirtyFlags_8026D198) + set * 0x40u + ch * 4u); }
static CTRL_DEST* auxa(u8 studio, u8 index) { return DP(CTRL_DEST, GADDR(inpAuxA) + studio * 0x90u + index * 0x24u); }
static CTRL_DEST* auxb(u8 studio, u8 index) { return DP(CTRL_DEST, GADDR(inpAuxB) + studio * 0x90u + index * 0x24u); }
/* synthVoice[i] (synthVoice se relee en cada vuelta, como el asm) */
static SYNTH_VOICE* voz(u32 i) { return DP(SYNTH_VOICE, synthVoice.v + i * 0x458u); }
static u32 es_canal(SYNTH_VOICE* sv, u8 set, u8 channel) { return set == sv->midiSet && channel == sv->midi; }

void inpSetGlobalMIDIDirtyFlag(u8 chan, u8 midiSet, s32 flag) {
    gu32* f = gdirty(midiSet, chan);
    f->v |= (u32)flag;
}

/* ---- las RPN (registered parameter numbers: midi_ctrl[...][100] | [101] << 8) ---- */
static u16 rpn_de(u8 set, u8 channel) {
    u8* c = mctrl(set, channel);
    return (u16)(c[100] | c[101] << 8);
}

void inpSetRPNHi(u8 set, u8 channel, u8 value) {
    u32 i, frq;
    u8 range;
    CHANNEL_DEFAULTS* cd;

    switch (rpn_de(set, channel)) {
    case 0:
        range = value > 24 ? 24 : value;
        chdef(set, channel)->pbRange = range;
        for (i = 0; i < synthInfo.voiceNum; ++i) {
            if (es_canal(voz(i), set, channel)) {
                voz(i)->pbUpperKeyRange = range;
                voz(i)->pbLowerKeyRange = range;
            }
        }
        break;
    case 0x7F7D:
        cd = chdef(set, channel);
        frq = (u32)value << 9 | (cd->lpfLowerFrqBoundary & 0x1FF);
        cd->lpfLowerFrqBoundary = frq;
        for (i = 0; i < synthInfo.voiceNum; ++i)
            if (es_canal(voz(i), set, channel)) voz(i)->lpfLowerFrqBoundary = frq;
        break;
    case 0x7F7E:
        cd = chdef(set, channel);
        frq = (u32)value << 9 | (cd->lpfUpperFrqBoundary & 0x1FF);
        cd->lpfUpperFrqBoundary = frq;
        for (i = 0; i < synthInfo.voiceNum; ++i)
            if (es_canal(voz(i), set, channel)) voz(i)->lpfUpperFrqBoundary = frq;
        break;
    default:
        break;
    }
}

/* inpSetRPNLo (en línea en inpSetMidiCtrl: el DOL no la tiene suelta) */
static inline void set_rpn_lo(u8 set, u8 channel, u8 value) {
    u32 i, frq;
    CHANNEL_DEFAULTS* cd;

    switch (rpn_de(set, channel)) {
    case 0x7F7D:
        cd = chdef(set, channel);
        frq = (u32)value << 2 | (cd->lpfLowerFrqBoundary & 0xFE00);
        cd->lpfLowerFrqBoundary = frq;
        for (i = 0; i < synthInfo.voiceNum; ++i)
            if (es_canal(voz(i), set, channel)) voz(i)->lpfLowerFrqBoundary = frq;
        break;
    case 0x7F7E:
        cd = chdef(set, channel);
        frq = (u32)value << 2 | (cd->lpfUpperFrqBoundary & 0xFE00);
        cd->lpfUpperFrqBoundary = frq;
        for (i = 0; i < synthInfo.voiceNum; ++i)
            if (es_canal(voz(i), set, channel)) voz(i)->lpfUpperFrqBoundary = frq;
        break;
    }
}

void inpSetRPNDec(u8 set, u8 channel) {
    u32 i;
    u8 range;
    CHANNEL_DEFAULTS* cd;

    switch (rpn_de(set, channel)) {
    case 0:
        cd = chdef(set, channel);
        range = cd->pbRange;
        if (range != 0) --range;
        cd->pbRange = range;
        for (i = 0; i < synthInfo.voiceNum; ++i) {
            if (es_canal(voz(i), set, channel)) {
                voz(i)->pbUpperKeyRange = range;
                voz(i)->pbLowerKeyRange = range;
            }
        }
        break;
    case 0x7F7D:
        cd = chdef(set, channel);
        if (cd->lpfLowerFrqBoundary != 0) cd->lpfLowerFrqBoundary = cd->lpfLowerFrqBoundary - 1;
        /* el valor del canal se relee en cada voz (el asm no lo guarda en un registro) */
        for (i = 0; i < synthInfo.voiceNum; ++i)
            if (es_canal(voz(i), set, channel)) voz(i)->lpfLowerFrqBoundary = cd->lpfLowerFrqBoundary;
        break;
    case 0x7F7E:
        cd = chdef(set, channel);
        if (cd->lpfUpperFrqBoundary != 0) cd->lpfUpperFrqBoundary = cd->lpfUpperFrqBoundary - 1;
        for (i = 0; i < synthInfo.voiceNum; ++i)
            if (es_canal(voz(i), set, channel)) voz(i)->lpfUpperFrqBoundary = cd->lpfUpperFrqBoundary;
        break;
    default:
        break;
    }
}

void inpSetRPNInc(u8 set, u8 channel) {
    u32 i;
    u8 range;
    CHANNEL_DEFAULTS* cd;

    switch (rpn_de(set, channel)) {
    case 0:
        cd = chdef(set, channel);
        range = cd->pbRange;
        if (range < 24) ++range;
        cd->pbRange = range;
        for (i = 0; i < synthInfo.voiceNum; ++i) {
            if (es_canal(voz(i), set, channel)) {
                voz(i)->pbUpperKeyRange = range;
                voz(i)->pbLowerKeyRange = range;
            }
        }
        break;
    case 0x7F7D:
        cd = chdef(set, channel);
        if (cd->lpfLowerFrqBoundary != 0x3FFF) cd->lpfLowerFrqBoundary = cd->lpfLowerFrqBoundary + 1;
        for (i = 0; i < synthInfo.voiceNum; ++i)
            if (es_canal(voz(i), set, channel)) voz(i)->lpfLowerFrqBoundary = cd->lpfLowerFrqBoundary;
        break;
    case 0x7F7E:
        cd = chdef(set, channel);
        if (cd->lpfUpperFrqBoundary != 0x3FFF) cd->lpfUpperFrqBoundary = cd->lpfUpperFrqBoundary + 1;
        for (i = 0; i < synthInfo.voiceNum; ++i)
            if (es_canal(voz(i), set, channel)) voz(i)->lpfUpperFrqBoundary = cd->lpfUpperFrqBoundary;
        break;
    default:
        break;
    }
}

/* ---- los controladores ---- */
void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value) {
    u32 i, changed;
    u8* dest;

    if (channel == 0xFF) return;
    /* las RPN van con el juego tal cual, también 0xFF (fuera de midi_ctrl, como en el asm) */
    dest = set != 0xFF ? mctrl(set, channel) : fctrl(channel);
    switch (ctrl) {
    case 6:
        inpSetRPNHi(set, channel, value);
        changed = 1;
        break;
    case 38:
        set_rpn_lo(set, channel, value);
        changed = 1;
        break;
    case 96:
        inpSetRPNDec(set, channel);
        changed = 1;
        break;
    case 97:
        inpSetRPNInc(set, channel);
        changed = 1;
        break;
    default:
        changed = dest[ctrl] != (u8)(value & 0x7F);
        break;
    }
    dest[ctrl] = value & 0x7F;
    if (changed) {
        for (i = 0; i < synthInfo.voiceNum; ++i) {
            if (es_canal(voz(i), set, channel)) {
                voz(i)->midiDirtyFlags = 0x7FFF;
                synthKeyStateUpdate(voz(i));
            }
        }
        if (set != 0xFF) gdirty(set, channel)->v = 0xFF;
    }
}

void inpSetMidiCtrl14(u8 ctrl, u8 channel, u8 set, u16 value) {
    if (channel == 0xFF) return;

    if (ctrl < 64) {
        inpSetMidiCtrl(ctrl & 31, channel, set, (u8)(value >> 7));
        inpSetMidiCtrl((ctrl & 31) + 32, channel, set, value & 0x7F);
    } else if (ctrl == 128 || ctrl == 129) {
        inpSetMidiCtrl(ctrl & 254, channel, set, (u8)(value >> 7));
        inpSetMidiCtrl((ctrl & 254) + 1, channel, set, value & 0x7F);
    } else if (ctrl == 132 || ctrl == 133) {
        inpSetMidiCtrl(ctrl & 254, channel, set, (u8)(value >> 7));
        inpSetMidiCtrl((ctrl & 254) + 1, channel, set, value & 0x7F);
    } else {
        inpSetMidiCtrl(ctrl, channel, set, (u8)(value >> 7));
    }
}

void inpResetMidiCtrl(u8 ch, u8 set, u32 coldReset) {
    const u8* values = DP(const u8, coldReset ? GADDR(inpColdMIDIDefaults_802059F8) : GADDR(inpWarmMIDIDefaults_80205A80));
    u8* dest = set != 0xFF ? mctrl(set, ch) : fctrl(ch);
    u32 i;

    if (coldReset) {
        memcpy(dest, values, 134);
    } else {
        for (i = 0; i < 134; ++i)
            if (values[i] != 0xFF) dest[i] = values[i];
    }
    inpSetMidiLastNote(ch, set, 0xFF);
}

u16 inpGetMidiCtrl(u8 ctrl, u8 channel, u8 set) {
    u8* c;

    if (channel == 0xFF) return 0;
    c = set != 0xFF ? mctrl(set, channel) : fctrl(channel);
    if (ctrl < 0x40) return (u16)(c[ctrl & 0x1F] << 7 | c[(ctrl & 0x1F) + 0x20]);
    if (ctrl < 0x46) return c[ctrl] < 0x40 ? 0 : 0x3FFF;
    if (ctrl >= 0x60 && ctrl < 0x66) return 0;
    if (ctrl == 0x80 || ctrl == 0x81) return (u16)(c[ctrl & 0xFE] << 7 | c[(ctrl & 0xFE) + 1]);
    if (ctrl == 0x84 || ctrl == 0x85) return (u16)(c[ctrl & 0xFE] << 7 | c[(ctrl & 0xFE) + 1]);
    return (u16)(c[ctrl] << 7);
}

/* devuelve la dirección de consola (mx_macros.h) */
u32 inpGetChannelDefaults(u8 midi, u8 midiSet) {
    if (midiSet == 0xFF) return GADDR(fxdef(midi));
    return GADDR(chdef(midiSet, midi));
}

void inpResetChannelDefaults(u8 midi, u8 midiSet) {
    CHANNEL_DEFAULTS* cd = midiSet != 0xFF ? chdef(midiSet, midi) : fxdef(midi);

    cd->pbRange = 2;
    cd->lpfLowerFrqBoundary = lpfLowFrequencyDefault_80277C3C.v;
    cd->lpfUpperFrqBoundary = lpfHighFrequencyDefault_80277C38.v;
}

void inpAddCtrl(CTRL_DEST* dest, u8 ctrl, s32 scale, u8 comb, u32 isVar) {
    u8 n;

    if (comb == 0) dest->numSource = 0;
    if (dest->numSource < 4) {
        n = dest->numSource;
        dest->numSource = n + 1;
        if (isVar == 0) ctrl = inpTranslateExCtrl(ctrl);
        else comb |= 0x10;
        dest->source[n].midiCtrl = ctrl;
        dest->source[n].combine = comb;
        dest->source[n].scale = scale;
    }
}

void inpFXCopyCtrl(u8 ctrl, SYNTH_VOICE* dvoice, SYNTH_VOICE* svoice) {
    u8* d = fctrl((u8)dvoice->id);
    u8* s = fctrl((u8)svoice->id);

    if (ctrl < 64) {
        d[ctrl & 31] = s[ctrl & 31];
        d[(ctrl & 31) + 32] = s[(ctrl & 31) + 32];
    } else if (ctrl == 128 || ctrl == 129) {
        d[ctrl & 254] = s[ctrl & 254];
        d[(ctrl & 254) + 1] = s[(ctrl & 254) + 1];
    } else if (ctrl == 132 || ctrl == 133) {
        d[ctrl & 254] = s[ctrl & 254];
        d[(ctrl & 254) + 1] = s[(ctrl & 254) + 1];
    } else {
        d[ctrl] = s[ctrl];
    }
}

void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key) {
    if (midiSet != 0xFF) *DP(u8, GADDR(midi_lastNote_80273ED8) + midiSet * 16u + midi) = key;
    else *DP(u8, GADDR(fx_lastNote_80273F58) + midi) = key;
}

u8 inpGetMidiLastNote(u8 midi, u8 midiSet) {
    if (midiSet != 0xFF) return *DP(u8, GADDR(midi_lastNote_80273ED8) + midiSet * 16u + midi);
    return *DP(u8, GADDR(fx_lastNote_80273F58) + midi);
}

/* ---- el valor de una entrada: hasta 4 fuentes combinadas ----
 * combine & 0xF: 0 = poner, 1 = sumar, 2 = multiplicar, 3 = restar (4-15: nada); bit 0x10 = la fuente es una variable (varGet).
 * Las fuentes «con signo» (pitch bend 128, modulación 1, panorama 10, LFO 160/161, surround 131 y las variables) van centradas en
 * 0x2000 y fijan sign; las demás, de 0 a 0x3FFF. sign es r28 en el asm y NO se inicia: si la primera fuente que combina no es un
 * «poner» (combine 1-3 sin una 0 antes), el asm usa el r28 de quien llamó a la inpGet* (un no volátil del llamador). Aquí, 0: el r28
 * con el que ppcdiff arranca el asm. En GNT4 no se alcanza: inpInit pone combine 0 en la fuente 0 de cada entrada y solo las órdenes
 * *Select de las macros (inpAddCtrl con comb != 0 sobre una entrada vacía) dejarían otra cosa, y ningún banco las usa (censo de T8.11). */
u16 _GetInputValue(SYNTH_VOICE* svoice, CTRL_DEST* inp, u8 midi, u8 midiSet) {
    u32 i, value, sign = 0;
    u8 ctrl, comb;
    s32 tmp, vtmp;

    for (value = 0, i = 0; i < inp->numSource; ++i) {
        comb = inp->source[i].combine;
        if (comb & 0x10) {
            tmp = svoice != NULL ? varGet(svoice, 0, inp->source[i].midiCtrl) : 0;
            goto con_signo;
        }
        ctrl = inp->source[i].midiCtrl;
        if (ctrl == 128 || ctrl == 1 || ctrl == 10 || ctrl == 160 || ctrl == 161 || ctrl == 131) {
            switch (ctrl) {
            case 160:
            case 161:
                if (svoice != NULL) {
                    tmp = (s32)((u32)(s32)svoice->lfo[ctrl - 160].value << 1);
                    svoice->lfoUsedByInput[ctrl - 160] = 1;
                } else {
                    tmp = 0;
                }
                break;
            default:
                tmp = inpGetMidiCtrl(ctrl, midi, midiSet) - 0x2000;
                break;
            }
        con_signo:
            tmp = (s32)((u32)tmp * (u32)(inp->source[i].scale >> 1)) >> 15;
            tmp = CLAMP_INV(tmp, -0x2000, 0x1FFF);
            switch (inp->source[i].combine & 15) {
            case 0:
                value = tmp + 0x2000;
                sign = 1;
                break;
            case 1:
                if (sign != 0) {
                    vtmp = (s32)(value + tmp - 0x2000);
                    value = CLAMP_INV(vtmp, -0x2000, 0x1FFF) + 0x2000;
                } else {
                    vtmp = (s32)(value + tmp);
                    value = CLAMP(vtmp, 0, 0x3FFF);
                }
                break;
            case 2:
                if (sign != 0) {
                    vtmp = (s32)((value - 0x2000) * (u32)tmp) >> 13;
                } else {
                    vtmp = (s32)(((u32)tmp * value) >> 13);
                    sign = 1;
                }
                value = CLAMP_INV(vtmp, -0x2000, 0x1FFF) + 0x2000;
                break;
            case 3:
                if (sign != 0) {
                    vtmp = (s32)(value - 0x2000 - tmp);
                    value = CLAMP_INV(vtmp, -0x2000, 0x1FFF) + 0x2000;
                } else {
                    vtmp = (s32)(value - tmp);
                    value = CLAMP(vtmp, 0, 0x3FFF);
                }
                break;
            }
        } else {
            switch (ctrl) {
            case 162:
                tmp = svoice != NULL ? svoice->orgNote << 7 : 0;
                break;
            case 163:
                tmp = svoice != NULL ? (s32)(svoice->orgVolume >> 9) : 0;
                break;
            case 164:
                if (svoice != NULL) {
                    tmp = (s32)(u32)((synthRealTime.v - svoice->macStartTime) >> 8);
                    if (tmp > 0x3FFF) tmp = 0x3FFF;
                    svoice->timeUsedByInput = 1;
                } else {
                    tmp = 0;
                }
                break;
            default:
                tmp = inpGetMidiCtrl(ctrl, midi, midiSet);
                break;
            }
            tmp = (s32)((u32)tmp * (u32)(inp->source[i].scale >> 1)) >> 15;
            if (tmp > 0x3FFF) tmp = 0x3FFF;
            switch (inp->source[i].combine & 15) {
            case 0:
                value = (u32)tmp;
                sign = 0;
                break;
            case 1:
                if (sign != 0) {
                    vtmp = (s32)(value + tmp - 0x2000);
                    value = CLAMP_INV(vtmp, -0x2000, 0x1FFF) + 0x2000;
                } else {
                    value += (u32)tmp;
                    value = MIN(value, 0x3FFFu);
                }
                break;
            case 2:
                if (sign != 0) {
                    vtmp = (s32)((u32)tmp * (value - 0x2000)) >> 14;
                    value = CLAMP_INV(vtmp, -0x2000, 0x1FFF) + 0x2000;
                } else {
                    value = (value * (u32)tmp) >> 14;
                    value = MIN(value, 0x3FFFu);
                }
                break;
            case 3:
                if (sign != 0) {
                    vtmp = (s32)(value - 0x2000 - tmp);
                    value = CLAMP_INV(vtmp, -0x2000, 0x1FFF) + 0x2000;
                } else {
                    vtmp = (s32)(value - tmp);
                    value = CLAMP(vtmp, 0, 0x3FFF);
                }
                break;
            }
        }
    }
    inp->oldValue = (u16)value;
    return (u16)value;
}

/* GetInputValue (en línea en cada inpGet*): si el bit de la entrada no está sucio, el valor anterior */
#define GET_INPUT(campo, mascara)                                                                  \
    if (!(svoice->midiDirtyFlags & (mascara))) return svoice->campo.oldValue;                    \
    svoice->midiDirtyFlags = svoice->midiDirtyFlags & ~(u32)(mascara);                           \
    return _GetInputValue(svoice, &svoice->campo, svoice->midi, svoice->midiSet)

u16 inpGetVolume(SYNTH_VOICE* svoice) { GET_INPUT(inpVolume, 0x1); }
u16 inpGetPanning(SYNTH_VOICE* svoice) { GET_INPUT(inpPanning, 0x2); }
u16 inpGetSurPanning(SYNTH_VOICE* svoice) { GET_INPUT(inpSurroundPanning, 0x4); }
u16 inpGetPitchBend(SYNTH_VOICE* svoice) { GET_INPUT(inpPitchBend, 0x8); }
u16 inpGetDoppler(SYNTH_VOICE* svoice) { GET_INPUT(inpDoppler, 0x10); }
u16 inpGetModulation(SYNTH_VOICE* svoice) { GET_INPUT(inpModulation, 0x20); }
u16 inpGetPedal(SYNTH_VOICE* svoice) { GET_INPUT(inpPedal, 0x40); }
u16 inpGetPreAuxA(SYNTH_VOICE* svoice) { GET_INPUT(inpPreAuxA, 0x100); }
u16 inpGetReverb(SYNTH_VOICE* svoice) { GET_INPUT(inpReverb, 0x200); }
u16 inpGetPreAuxB(SYNTH_VOICE* svoice) { GET_INPUT(inpPreAuxB, 0x400); }
u16 inpGetPostAuxB(SYNTH_VOICE* svoice) { GET_INPUT(inpPostAuxB, 0x800); }
u16 inpGetTremolo(SYNTH_VOICE* svoice) { GET_INPUT(inpTremolo, 0x1000); }
u16 inpGetFilterSwitch(SYNTH_VOICE* svoice) { GET_INPUT(inpFilterSwitch, 0x2000); }
u16 inpGetFilterParameter(SYNTH_VOICE* svoice) { GET_INPUT(inpFilterParameter, 0x4000); }

/* GetGlobalInputValue con inpResetGlobalMIDIDirtyFlag (en línea en inpGetAuxA/B): la máscara de la tabla estática del DOL
 * (dirtyMask$830/$843, índice sin comprobar) contra las banderas globales del canal; si está sucia, se limpia y se recalcula */
static inline u16 get_global(CTRL_DEST* inp, u32 dirtyMask, u8 midi, u8 midiSet) {
    gu32* f = gdirty(midiSet, midi);
    u32 ret = (dirtyMask & f->v) != 0;

    if (ret) f->v = f->v & ~dirtyMask;
    if (!ret) return inp->oldValue;
    return _GetInputValue(NULL, inp, midi, midiSet);
}

u16 inpGetAuxA(u8 studio, u8 index, u8 midi, u8 midiSet) {
    return get_global(auxa(studio, index), DP(gu32, GADDR(gsym_80220260) + index * 4u)->v, midi, midiSet);
}

u16 inpGetAuxB(u8 studio, u8 index, u8 midi, u8 midiSet) {
    return get_global(auxb(studio, index), DP(gu32, GADDR(gsym_80220270) + index * 4u)->v, midi, midiSet);
}

/* una fuente de una entrada de la voz */
static void fuente(CTRL_DEST* d, u32 k, u8 ctrl, u8 comb) {
    d->source[k].midiCtrl = ctrl;
    d->source[k].combine = comb;
    d->source[k].scale = 0x10000;
}

void inpInit(SYNTH_VOICE* svoice) {
    u32 i, s;

    if (svoice != NULL) {
        fuente(&svoice->inpVolume, 0, 7, 0);
        fuente(&svoice->inpVolume, 1, 11, 2);
        svoice->inpVolume.numSource = 2;
        fuente(&svoice->inpPanning, 0, 10, 0);
        svoice->inpPanning.numSource = 1;
        fuente(&svoice->inpSurroundPanning, 0, 131, 0);
        svoice->inpSurroundPanning.numSource = 1;
        fuente(&svoice->inpPitchBend, 0, 128, 0);
        svoice->inpPitchBend.numSource = 1;
        fuente(&svoice->inpModulation, 0, 1, 0);
        svoice->inpModulation.numSource = 1;
        fuente(&svoice->inpPedal, 0, 64, 0);
        svoice->inpPedal.numSource = 1;
        fuente(&svoice->inpPortamento, 0, 65, 0);
        svoice->inpPortamento.numSource = 1;
        svoice->inpPreAuxA.numSource = 0;
        fuente(&svoice->inpReverb, 0, 91, 0);
        svoice->inpReverb.numSource = 1;
        svoice->inpPreAuxB.numSource = 0;
        fuente(&svoice->inpPostAuxB, 0, 93, 0);
        svoice->inpPostAuxB.numSource = 1;
        fuente(&svoice->inpDoppler, 0, 132, 0);
        svoice->inpDoppler.numSource = 1;
        svoice->inpTremolo.numSource = 0;
        fuente(&svoice->inpFilterSwitch, 0, 0x4F, 0);
        svoice->inpFilterSwitch.numSource = 1;
        fuente(&svoice->inpFilterParameter, 0, 0x1F, 0);
        svoice->inpFilterParameter.numSource = 1;
        svoice->midiDirtyFlags = 0x7FFF;
        svoice->lfoUsedByInput[0] = 0;
        svoice->lfoUsedByInput[1] = 0;
        svoice->timeUsedByInput = 0;
    } else {
        for (s = 0; s < 8; ++s) {
            for (i = 0; i < 4; ++i) {
                inpAuxA[s][i].numSource = 0;
                inpAuxB[s][i].numSource = 0;
            }
        }
        /* inpResetGlobalMIDIDirtyFlags */
        for (s = 0; s < 8; ++s)
            for (i = 0; i < 16; ++i) inpGlobalMIDIDirtyFlags_8026D198[s][i].v = 0xFF;
    }
    lpfLowFrequencyDefault_80277C3C.v = 80;
    lpfHighFrequencyDefault_80277C38.v = 16000;
}

u8 inpTranslateExCtrl(u8 ctrl) {
    switch (ctrl) {
    case 0x80: ctrl = 0x80; break;
    case 0x81: ctrl = 0x82; break;
    case 0x82: ctrl = 0xA0; break;
    case 0x83: ctrl = 0xA1; break;
    case 0x84: ctrl = 0x83; break;
    case 0x85: ctrl = 0x84; break;
    case 0x86: ctrl = 0xA2; break;
    case 0x87: ctrl = 0xA3; break;
    case 0x88: ctrl = 0xA4; break;
    }
    return ctrl;
}

/* el valor de 14 bits de un controlador extendido de la voz (los LFO, centrados en 0x2000); con ctrl sin traducir para el MIDI */
u16 inpGetExCtrl(SYNTH_VOICE* svoice, u8 ctrl) {
    u16 v;

    switch (inpTranslateExCtrl(ctrl)) {
    case 160: v = (u16)(((u32)(s32)svoice->lfo[0].value << 1) + 0x2000); break;
    case 161: v = (u16)(((u32)(s32)svoice->lfo[1].value << 1) + 0x2000); break;
    default: v = svoice->midi != 0xFF ? inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) : 0; break;
    }
    return v;
}

/* fija un controlador extendido de la voz, recortado a 0-0x3FFF (los LFO no se fijan); con inpSetMidiCtrl14 en línea */
void inpSetExCtrl(SYNTH_VOICE* svoice, u8 ctrl, s16 value) {
    s16 v = value < 0 ? 0 : value > 0x3FFF ? 0x3FFF : value;

    switch (inpTranslateExCtrl(ctrl)) {
    case 161:
    case 160:
        break;
    default:
        if (svoice->midi != 0xFF) inpSetMidiCtrl14(ctrl, svoice->midi, svoice->midiSet, (u16)v);
        break;
    }
}
