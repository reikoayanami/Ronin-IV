/* RKO (18/11/26 23:30) — T8.10 (orq): esqueleto; C del port de musyx/synth.c (0x801E38A0-0x801E6CF4). Dueños: B (arranque de sonidos y efectos,
 * su bloque) y C (el tic, los manejadores y el volumen, su bloque). Cada uno edita SOLO su bloque y solo con Edit. */
#include "musyx/mx_port.h"

/* ==== T8.10 (B): arranque de sonidos y efectos ==== */
/* RKO (18/11/26 23:38) — T8.10 (B): el arranque de sonidos y efectos de synth.c desde libs/musyx/src/musyx/runtime/synth.c (AxioDL, MIT;
 * 2.0.3, objetivo Dolphin: la TU casa con el DOL) y comprobado contra el asm (build/G4NJDA/asm/musyx/synth.s): synthStartSound (con
 * StartKeymap y unblockAllAllocatedVoices incrustadas, como en el DOL), las capas y mapas de teclas (StartLayer, StartKeymap, con
 * check_portamento incrustada), el portamento (do_voice_portamento, synthInitPortamento), los efectos (synthFXStart,
 * synthCheckFXRealloc, synthFXSetCtrl/14, synthFXCloneMidiSetup), synthSendKeyOff, el tempo (synthSetBpm, synthGetTicksPerSecond) y
 * synthInit (con synthSetBpm y synthInitJobQueue incrustadas). synthVoice[] (SYNTH_VOICE, 0x458 B) vive en el montón de HSD; los ids de
 * voz llevan el índice en el byte bajo (id & 0xFF), como el asm, sin comprobarlo. Nada mira el interruptor (mx_port.h): con
 * gos_musyx() == 0 nadie llama a esto. Lo que el asm deja sin definir se reproduce (ver StartLayer y StartKeymap). */
#include <string.h>

#include "musyx/mx_data.h"
#include "musyx/mx_hw.h"
#include "musyx/mx_synth.h"
#include "musyx/mx_voice.h"

#define MX_SND_ID_ERROR 0xFFFFFFFFu

/* synthVoice[i] sin comprobar i (como el asm: mulli por 0x458 sobre la base) */
static SYNTH_VOICE* sv_at(u32 i) { return DP(SYNTH_VOICE, synthVoice.v + i * (u32)sizeof(SYNTH_VOICE)); }

/* los ticks por segundo de cada tempo: [set][section]; set 0xFF = 8 (los efectos). 120 ppm → 0x1800 */
void synthSetBpm(u32 bpm, u8 set, u8 section) {
    if (set == 0xFF) set = 8;
    synthTicksPerSecond_8025BF50[set][section].v = ((bpm << 3) * 1536) / 240;
}

u32 synthGetTicksPerSecond(SYNTH_VOICE* svoice) {
    return synthTicksPerSecond_8025BF50[svoice->midiSet == 0xFF ? 8 : svoice->midiSet][svoice->section].v;
}

/* el portamento de una voz que arranca: con 0x20000 en cFlags (ya lo puso do_voice_portamento) no se toca; tipo 1 sin 0x1000
 * empieza de 0; si no, ya acabado. Parte de la última nota. */
void synthInitPortamento(SYNTH_VOICE* svoice) {
    if (svoice->cFlags & 0x20000) return;
    if (svoice->portType == 1) {
        if (!(svoice->cFlags & 0x1000)) {
            svoice->portTime = 0;
        } else {
            svoice->portTime = svoice->portDuration;
        }
    } else {
        svoice->portTime = svoice->portDuration;
    }
    svoice->portCurPitch = (u32)svoice->lastNote << 16;
}

/* el legato con el pedal de portamento (controlador 65): las voces vivas del mismo canal MIDI (sin bloquear, con portamento, sin la
 * tecla soltada) pasan a la tecla nueva y reciben ids nuevos encadenados (hijo/padre). Devuelve el id de la primera o SND_ID_ERROR;
 * *rejected = 1 si la primera aún arranca en legato (0x20002) o, sin ninguna, si había alguna en legato. */
u32 do_voice_portamento_801E3990(u8 key, u8 midi, u8 midiSet, u32 isMaster, gu32* rejected) {
    u32 i, vid, id = 0;
    SYNTH_VOICE* sv;
    SYNTH_VOICE* last_sv = NULL;
    u32 legatoVoiceIsStarting = 0;

    vid = MX_SND_ID_ERROR;
    for (i = 0, sv = sv_at(0); i < synthInfo.voiceNum; ++i, sv++) {
        if (sv->block == 0 && sv->id != MX_SND_ID_ERROR && sv->midi == midi && sv->midiSet == midiSet) {
            if (sv->cFlags & 2) legatoVoiceIsStarting = 1;
            if ((sv->cFlags & 0x10) != 0 && (sv->cFlags & 0x10000000008ull) != 0x8 && hwIsActive(i)) {
                if (vid == MX_SND_ID_ERROR && (sv->cFlags & 0x20002) == 0x20002) {
                    rejected->v = 1;
                    return MX_SND_ID_ERROR;
                }
                last_sv = sv;
                sv->portCurPitch = ((u32)sv->curNote << 16) + (u32)((sv->curDetune * 65536) / 100);
                sv->lastNote = (u8)sv->curNote;
                sv->curNote = (u16)(key + ((sv->curNote & 0xFF) - sv->orgNote));
                sv->orgNote = key;
                sv->curDetune = 0;
                sv->portTime = 0;
                sv->cFlags |= 0x20000;
                vidRemoveVoiceReferences(sv_at(i));
                if (vid == MX_SND_ID_ERROR) {
                    sv->child = MX_SND_ID_ERROR;
                    sv->parent = MX_SND_ID_ERROR;
                    vid = vidMakeNew(sv_at(i), isMaster);
                    id = sv->id;
                } else {
                    sv_at(id & 0xFF)->child = sv->id;
                    sv->parent = id;
                    id = sv->id;
                    vidMakeNew(sv_at(i), 0);
                }
            }
        }
    }
    if (vid != MX_SND_ID_ERROR) {
        voiceSetLastStarted(last_sv);
        inpSetMidiLastNote(last_sv->midi, last_sv->midiSet, (u8)last_sv->curNote);
        rejected->v = 0;
    } else {
        rejected->v = legatoVoiceIsStarting;
    }
    return vid;
}

/* check_portamento (incrustada en el DOL en StartLayer, StartKeymap y synthStartSound): con el pedal de portamento pisado (> 8064), el
 * legato; si no, *vid = SND_ID_ERROR y 1. Devuelve 0 si hay que rechazar el arranque. */
static inline u32 check_portamento(u8 key, u8 midi, u8 midiSet, u32 newVID, u32* vid) {
    gu32 rejected;

    if (inpGetMidiCtrl(65, midi, midiSet) > 8064) {
        *vid = do_voice_portamento_801E3990(key & 0x7F, midi, midiSet, newVID, &rejected);
        return rejected.v == 0;
    }
    *vid = MX_SND_ID_ERROR;
    return 1;
}

/* una capa: cada entrada cuyo rango de teclas contiene la tecla arranca su macro, mapa o capa (transpuesta, panorama y volumen de la
 * entrada, prioridad acumulada entre entradas); las voces que arrancan se encadenan (hijo/padre) y se bloquean hasta que
 * synthStartSound las suelta. Lo indefinido del asm: una entrada de tipo 0xC000 no arranca nada pero deja new_id (r28) como estaba: el
 * de la vuelta anterior y, en la primera, el r28 del llamador, que se reproduce con el parámetro r28 (synthStartSound: trackid;
 * StartKeymap: midi; la propia capa: su new_id). Desde un tipo 0xC000 la cadena se enlaza con ese valor como si fuera un id. */
static u32 start_keymap(u32 r28, u16 keymapID, s16 prio, u8 maxVoices, u32 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                        u8 section, u16 step, u16 trackid, u32 vidFlag, u8 vGroup, u8 studio, u32 itd);
static u32 start_layer(u32 r28, u16 layerID, s16 prio, u8 maxVoices, u32 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                       u8 section, u16 step, u16 trackid, u32 vidFlag, u8 vGroup, u8 studio, u32 itd) {
    gu16 n;
    u32 vid, new_id = r28, id = 0, la;
    LAYER* l;
    s32 p, k;
    u8 v, mKey;

    vid = MX_SND_ID_ERROR;
    if ((la = dataGetLayer(layerID, &n)) == 0) return vid;
    l = DP(LAYER, la);
    mKey = key & 0x7F;
    for (; n.v != 0; --n.v, l++) {
        if (l->id == 0xFFFF || l->keyLow > mKey || l->keyHigh < mKey) continue;
        k = mKey + l->transpose;
        if (k > 127) k = 127;
        else if (k < 0) k = 0;
        if ((l->id & 0xC000) == 0) {
            if (!check_portamento((u8)k, midi, midiSet, 0, &new_id)) continue;
            if (new_id != MX_SND_ID_ERROR) goto apply_new_id;
        }
        if ((l->panning & 0x80) == 0) {
            p = l->panning - 0x40 + panning;
            if (p < 0) p = 0;
            else if (p > 0x7F) p = 0x7F;
        } else {
            p = 0x80;
        }
        v = (u8)((vol * l->volume) / 0x7F);
        prio += l->prioOffset;
        if (prio > 0xFF) prio = 0xFF;
        else if (prio < 0) prio = 0;
        switch (l->id & 0xC000) {
        case 0:
            new_id = macStart(l->id, (u8)prio, maxVoices, allocId, (u8)(k | (key & 0x80)), v, (u8)p, midi, midiSet, section, step,
                              trackid, 0, vGroup, studio, itd);
            break;
        case 0x4000:   /* StartKeymap de verdad: su r28 es su midi */
            new_id = start_keymap(midi, l->id, prio, maxVoices, allocId, (u8)(k | (key & 0x80)), v, (u8)p, midi, midiSet, section,
                                  step, trackid, 0, vGroup, studio, itd);
            break;
        case 0x8000:
            new_id = start_layer(new_id, l->id, prio, maxVoices, allocId, (u8)(k | (key & 0x80)), v, (u8)p, midi, midiSet, section,
                                 step, trackid, 0, vGroup, studio, itd);
            break;
        }
        if (new_id == MX_SND_ID_ERROR) continue;
    apply_new_id:
        if (vid == MX_SND_ID_ERROR) {
            if (vidFlag != 0) {
                vid = vidMakeRoot(sv_at(new_id & 0xFF));
            } else {
                vid = new_id;
            }
        } else {
            sv_at(id & 0xFF)->child = new_id;
            sv_at(new_id & 0xFF)->parent = id;
        }
        id = new_id;
        while (sv_at(id & 0xFF)->child != MX_SND_ID_ERROR) {
            sv_at(id & 0xFF)->block = 1;
            id = sv_at(id & 0xFF)->child;
        }
        sv_at(id & 0xFF)->block = 1;
    }
    return vid;
}

/* el símbolo del DOL (solo synth.c llama a StartLayer, y desde aquí a start_layer): r28 a 0, como el arnés de ppcdiff, el único que la
 * llama por su nombre */
u32 StartLayer_801E3C30(u16 layerID, s16 prio, u8 maxVoices, u32 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                        u8 section, u16 step, u16 trackid, u32 vidFlag, u8 vGroup, u8 studio, u32 itd) {
    return start_layer(0, layerID, prio, maxVoices, allocId, key, vol, panning, midi, midiSet, section, step, trackid, vidFlag, vGroup,
                       studio, itd);
}

/* un mapa de teclas: la entrada de la tecla (key & 0x7F) arranca su macro o su capa (no otro mapa) con su transposición, panorama y
 * prioridad. Lo indefinido del asm (y de libs/musyx): el panorama se lee de keymap[key] con la tecla entera (bit 0x80 incluido). r28 es
 * el que verá StartLayer (start_layer): el midi en StartKeymap, el trackid incrustada en synthStartSound. */
static u32 start_keymap(u32 r28, u16 keymapID, s16 prio, u8 maxVoices, u32 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                        u8 section, u16 step, u16 trackid, u32 vidFlag, u8 vGroup, u8 studio, u32 itd) {
    u8 o;
    KEYMAP* keymap;
    s32 p, k;
    u32 vid, ka;

    if ((ka = dataGetKeymap(keymapID)) != 0) {
        keymap = DP(KEYMAP, ka);
        o = key & 0x7F;
        if (keymap[o].id != 0xFFFF && (keymap[o].id & 0xC000) != 0x4000) {
            if ((keymap[o].panning & 0x80) == 0) {
                p = keymap[key].panning - 0x40 + panning;
                if (p < 0) panning = 0;
                else if (p > 0x7F) panning = 0x7F;
                else panning = (u8)p;
            } else {
                panning = 0x80;
            }
            k = (key & 0x7F) + keymap[o].transpose;
            if (k > 127) k = 127;
            else if (k < 0) k = 0;
            prio += keymap[o].prioOffset;
            if (prio > 0xFF) prio = 0xFF;
            else if (prio < 0) prio = 0;
            if ((keymap[o].id & 0xC000) == 0) {
                if (!check_portamento((u8)k, midi, midiSet, vidFlag, &vid)) return MX_SND_ID_ERROR;
                if (vid != MX_SND_ID_ERROR) return vid;
                return macStart(keymap[o].id, (u8)prio, maxVoices, allocId, (u8)(k | (key & 0x80)), vol, panning, midi, midiSet,
                                section, step, trackid, (u8)vidFlag, vGroup, studio, itd);
            }
            return start_layer(r28, keymap[o].id, prio, maxVoices, allocId, (u8)(k | (key & 0x80)), vol, panning, midi, midiSet,
                               section, step, trackid, vidFlag & 0xFF, vGroup, studio, itd);
        }
    }
    return MX_SND_ID_ERROR;
}

u32 StartKeymap_801E3FF0(u16 keymapID, s16 prio, u8 maxVoices, u32 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                         u8 section, u16 step, u16 trackid, u32 vidFlag, u8 vGroup, u8 studio, u32 itd) {
    return start_keymap(midi, keymapID, prio, maxVoices, allocId, key, vol, panning, midi, midiSet, section, step, trackid, vidFlag,
                        vGroup, studio, itd);
}

/* unblockAllAllocatedVoices (incrustada en synthStartSound): suelta el bloqueo de toda la cadena de la voz */
static inline void unblock_all(u32 vid) {
    u32 id = vidGetInternalId(vid);

    while (id != MX_SND_ID_ERROR) {
        sv_at(id & 0xFF)->block = 0;
        id = sv_at(id & 0xFF)->child;
    }
}

/* arranca un sonido: el id dice qué es (0 macro, 0x4000 mapa de teclas, 0x8000 capa; 0xC000 nada). La prioridad, con su desplazamiento
 * (en u8, como el asm: el tope a 0xFF no hace nada). Mapas y capas sueltan el bloqueo de sus voces al acabar. */
u32 synthStartSound(u16 id, u8 prio, u8 max, u32 sourceID, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u8 section, u16 step,
                    u16 trackid, u8 vGroup, s16 prioOffset, u8 studio, u32 itd) {
    u32 vid;

    prio += prioOffset;
    switch (id & 0xC000) {
    case 0:
        if (!check_portamento(key, midi, midiSet, 1, &vid)) return MX_SND_ID_ERROR;
        if (vid != MX_SND_ID_ERROR) return vid;
        return macStart(id, prio, max, sourceID, key, vol, panning, midi, midiSet, section, step, trackid, 1, vGroup, studio, itd);
    case 0x4000:
        vid = start_keymap(trackid, id, prio, max, sourceID, key, vol, panning, midi, midiSet, section, step, trackid, 1, vGroup, studio,
                           itd);
        if (vid != MX_SND_ID_ERROR) unblock_all(vid);
        return vid;
    case 0x8000:
        vid = start_layer(trackid, id, prio, max, sourceID, key, vol, panning, midi, midiSet, section, step, trackid, 1, vGroup, studio,
                          itd);
        if (vid != MX_SND_ID_ERROR) unblock_all(vid);
        return vid;
    default:
        return MX_SND_ID_ERROR;
    }
}

/* un efecto de sonido (FX_TAB del grupo): tecla, volumen y panorama 0xFF = los de la tabla; allocId = fid | 0x80000000 */
u32 synthFXStart(u16 fid, u8 key, u8 vol, u8 pan, u8 studio, u32 itd) {
    FX_TAB* fx;
    u32 v = MX_SND_ID_ERROR;

    if ((fx = dataGetFX(fid)) != NULL) {
        if (key == 0xFF) key = fx->key;
        if (vol == 0xFF) vol = fx->volume;
        if (pan == 0xFF) pan = fx->panning;
        v = synthStartSound(fx->macro, fx->priority, fx->maxVoices, fid | 0x80000000u, key | 0x80, vol, pan, 0xFF, 0xFF, 0, 0, 0xFF,
                            fx->vGroup, 0, studio, itd);
    }
    return v;
}

/* 1 si el efecto, al arrancar, reutilizaría una voz suya (la que elegiría voiceAllocatePeek ya es de este efecto) */
s32 synthCheckFXRealloc(u16 fid) {
    FX_TAB* fx;
    u32 allocId;
    gu32 currentAllocId;

    fx = dataGetFX(fid);
    if (fx == NULL) return 0;
    allocId = fid | 0x80000000u;
    if (!voiceAllocatePeek(fx->priority, fx->maxVoices, allocId, 1, &currentAllocId)) return 0;
    return allocId == currentAllocId.v;
}

/* un controlador MIDI en todas las voces de la cadena del id (canal = la voz; el set MIDI de setup si aún arranca, 0x2); se para en
 * la primera voz que ya no es de ese id. 1 si tocó alguna. */
u32 synthFXSetCtrl(u32 vid, u8 ctrl, u8 value) {
    u32 i, ret = 0;

    vid = vidGetInternalId(vid);
    while (vid != MX_SND_ID_ERROR) {
        i = vid & 0xFF;
        if (vid != sv_at(i)->id) return ret;
        if (sv_at(i)->cFlags & 0x2) {
            inpSetMidiCtrl(ctrl, (u8)i, sv_at(i)->setup.midiSet, value);
        } else {
            inpSetMidiCtrl(ctrl, (u8)i, sv_at(i)->midiSet, value);
        }
        vid = sv_at(i)->child;
        ret = 1;
    }
    return ret;
}

u32 synthFXSetCtrl14(u32 vid, u8 ctrl, u16 value) {
    u32 i, ret = 0;

    vid = vidGetInternalId(vid);
    while (vid != MX_SND_ID_ERROR) {
        i = vid & 0xFF;
        if (vid != sv_at(i)->id) return ret;
        if (sv_at(i)->cFlags & 0x2) {
            inpSetMidiCtrl14(ctrl, (u8)i, sv_at(i)->setup.midiSet, value);
        } else {
            inpSetMidiCtrl14(ctrl, (u8)i, sv_at(i)->midiSet, value);
        }
        vid = sv_at(i)->child;
        ret = 1;
    }
    return ret;
}

/* volumen (7), panorama (10), reverb (91), pitch bend (128) y doppler (132) de src a dest */
void synthFXCloneMidiSetup(SYNTH_VOICE* dest, SYNTH_VOICE* src) {
    inpFXCopyCtrl(7, dest, src);
    inpFXCopyCtrl(10, dest, src);
    inpFXCopyCtrl(91, dest, src);
    inpFXCopyCtrl(128, dest, src);
    inpFXCopyCtrl(132, dest, src);
}

/* soltar la tecla de toda la cadena del id (las voces que siguen siendo de ese id); sin sndActive, nada */
u32 synthSendKeyOff(u32 voiceid) {
    u32 i, ret = 0;

    if (sndActive.v != 0) {
        voiceid = vidGetInternalId(voiceid);
        while (voiceid != MX_SND_ID_ERROR) {
            i = voiceid & 0xFF;
            if (voiceid == sv_at(i)->id) {
                macSetExternalKeyoff(sv_at(i));
                ret = 1;
            }
            voiceid = sv_at(i)->child;
        }
    }
    return ret;
}

/* el sintetizador (desde sndInit): voces en el montón (sin comprobar salMalloc, como el asm: MUSY_FATAL no está en el DOL),
 * faders (31 = 1, 23-30 = 0, los demás 4; 21 y 22 a volumen 1), los controladores MIDI, auxiliares e ITD, las macros, los ids, la
 * asignación de voces, las variables globales, la última voz arrancada, la cola de trabajos y el callback de la DSP. */
void synthInit(u32 mixFrq, u32 numVoices) {
    u32 i;
    SYNTH_VOICE* sv;

    synthRealTime.v = 0;
    synthInfo.mixFrq = mixFrq;
    synthSetBpm(120, 0xFF, 0);
    synthFlags.v = 0;
    synthMessageCallback.v = 0;
    synthVoice.v = GADDR(salMalloc(numVoices * (u32)sizeof(SYNTH_VOICE)));
    memset(DP(void, synthVoice.v), 0, numVoices * (u32)sizeof(SYNTH_VOICE));
    for (i = 0; i < numVoices; ++i) {
        sv = sv_at(i);
        sv->id = MX_SND_ID_ERROR;
        sv->cFlags = 0;
        sv->age = 0;
        sv->prio = 0;
        sv->midi = 0xFF;
        sv->volume = 0;
        sv->volTable = 0;
        sv->revVolScale = 128;
        sv->revVolOffset = 0;
        sv->panning[0] = sv->panTarget[0] = 0x400000;
        sv->panning[1] = sv->panTarget[1] = 0;
        sv->sweepOff[0] = 0;
        sv->sweepOff[1] = 0;
        sv->sweepNum[0] = 0;
        sv->sweepNum[1] = 0;
        sv->block = 0;
        sv->vGroup = 23;
        sv->keyGroup = 0;
        sv->itdMode = 1;
        sv->lfo[0].period = 0;
        sv->lfo[0].value = 0;
        sv->lfo[0].lastValue = 0x7FFF;
        sv->lfo[1].period = 0;
        sv->lfo[1].value = 0;
        sv->lfo[1].lastValue = 0x7FFF;
        sv->portTime = 25600;
        sv->portType = 0;
        sv->studio = 0;
        sv->lowPrecisionJob.voice = (u8)i;
        sv->lowPrecisionJob.jobTabIndex = 0xFF;
        sv->zeroOffsetJob.voice = (u8)i;
        sv->zeroOffsetJob.jobTabIndex = 0xFF;
        sv->eventJob.voice = (u8)i;
        sv->eventJob.jobTabIndex = 0xFF;
    }
    for (i = 0; i < 32; ++i) {
        synthMasterFader[i].volume = 0.0f;
        synthMasterFader[i].pauseVol = 1.0f;
        synthMasterFader[i].type = 4;
    }
    synthMasterFaderActiveFlags.v = 0;
    synthMasterFaderPauseActiveFlags.v = 0;
    synthMasterFader[31].type = 1;
    for (i = 0; i < 8; ++i) synthMasterFader[i + 23].type = 0;
    synthMasterFader[21].volume = 1.0f;
    synthMasterFader[22].volume = 1.0f;
    inpInit(NULL);
    for (i = 0; i < 8; ++i) {
        synthAuxACallback[i].v = 0;
        synthAuxAMIDI[i].v = 0xFF;
        synthAuxBCallback[i].v = 0;
        synthAuxBMIDI[i].v = 0xFF;
        synthITDDefault[i].sfx = 0;
        synthITDDefault[i].music = 0;
    }
    macInit();
    vidInit();
    synthInitAllocationAids();
    for (i = 0; i < 16; ++i) synthGlobalVariable[i].v = 0;
    voiceInitLastStarted();
    for (i = 0; i < 32; ++i) {   /* synthInitJobQueue */
        synthJobTable_8025C9E4[i].lowPrecision = 0;
        synthJobTable_8025C9E4[i].event = 0;
        synthJobTable_8025C9E4[i].zeroOffset = 0;
    }
    synthJobTableIndex_80277AE9.v = 0;
    hwSetMesgCallback(GFNU(synthHWMessageHandler_801E66B0));
}

/* ==== T8.10 (C): tic, manejadores y volumen ==== */
/* RKO (18/11/26 23:43) — T8.10 (C): el tic del sintetizador (synthHandle, con HandleVoices, HandleJobQueue, EventHandler y
 * HandleFaderTermination en línea, como en el DOL), los manejadores de voz (LowPrecisionHandler: LFO, vibrato, barridos, paneo y tono;
 * ZeroOffsetHandler: envolvente, fundidos, trémolo, paneo, volúmenes y filtro), la cola de trabajos (synthAddJob y sus tres
 * envoltorios), los fundidos maestros (synthVolume, synthIsFadeOutActive, synthSetMusicVolumeType) y los mensajes del hardware
 * (synthHWMessageHandler). Desde libs/musyx/src/musyx/runtime/synth.c (AxioDL, MIT; 2.0.3, objetivo Dolphin) y comprobado instrucción
 * a instrucción contra el asm (build/G4NJDA/asm/musyx/synth.s; mismas direcciones en SG4JDA). Además, en línea en el asm:
 * UpdateTimeMIDICtrl (el final de los tres manejadores), convert_cents, apply_portamento y synthInitPortamento (en LowPrecisionHandler)
 * y SetupFader (en synthVolume).
 * - Índices sin comprobar (voz, grupo de volumen, pista, ranura de la tabla de trabajos): aritmética de direcciones, como el asm (mulli
 *   sobre la base), no índices de array de C. «1 << vGroup» es el slw de PowerPC (PPC_SLW: 0 desde 32, el desplazamiento con 6 bits).
 * - Coma flotante: cada fmuls/fadds/fsubs/fdivs del asm con su macro de ppcfp.h y sus operandos en el mismo orden (frA, frC/frB); las
 *   conversiones de entero (el truco 0x4330… con fsubs) son la conversión de C; fctiwz y __cvt_fp2unsigned, PPC_FCTIWZ y PPC_FP2U. Las
 *   constantes de .sdata2 (0x8027C388-0x8027C3C7), como literales con sus mismos bits.
 * - Divisiones: divwu/divw con PPC_DIVWU/PPC_DIVW (los periodos de LFO y vibrato < 256 dividen entre 0 en el asm; Gekko no atrapa).
 * - Los manejadores son locales del DOL (nombre con la dirección: gnames) y solo los llama synthHandle; synthHWMessageHandler lo registra
 *   synthInit con GFNU. Variables y prototipos compartidos, en mx_synth.h (B). Nada mira el interruptor (mx_port.h). */
#include "guest/ppcfp.h"
#include "guest/ppcint.h"
#include "musyx/mx_voice.h"

/* lo que llaman y aún no tiene C (en el híbrido, el asm) y no está en mx_synth.h; u8/u16 donde el llamado hace clrlwi */
void macHandle(u32 deltaTime);                                   /* synthmacros.c */
void macSetPedalState(SYNTH_VOICE* svoice, u32 state);
void macSampleEndNotify(SYNTH_VOICE* sv);
u32 adsrHandleLowPrecision(ADSR_VARS* adsr, gu16* adsr_start, gu16* adsr_delta); /* synth_adsr.c */
u32 adsrRelease(ADSR_VARS* adsr);
u16 inpGetPitchBend(SYNTH_VOICE* svoice);                        /* snd_midictrl.c */
u16 inpGetModulation(SYNTH_VOICE* svoice);
u16 inpGetPedal(SYNTH_VOICE* svoice);
u16 inpGetDoppler(SYNTH_VOICE* svoice);
u16 inpGetTremolo(SYNTH_VOICE* svoice);
u16 inpGetPanning(SYNTH_VOICE* svoice);
u16 inpGetSurPanning(SYNTH_VOICE* svoice);
u16 inpGetVolume(SYNTH_VOICE* svoice);
u16 inpGetReverb(SYNTH_VOICE* svoice);
u16 inpGetPreAuxA(SYNTH_VOICE* svoice);
u16 inpGetPreAuxB(SYNTH_VOICE* svoice);
u16 inpGetPostAuxB(SYNTH_VOICE* svoice);
u16 inpGetFilterSwitch(SYNTH_VOICE* svoice);
u16 inpGetFilterParameter(SYNTH_VOICE* svoice);
u16 inpGetAuxA(u8 studio, u8 index, u8 midi, u8 midiSet);
u16 inpGetAuxB(u8 studio, u8 index, u8 midi, u8 midiSet);
s16 sndSin(u16 angle);                                           /* snd_math.c */
u16 sndGetPitch(u8 key, u32 sInfo);                              /* (u32 en libs/musyx; el asm solo usa los 16 bits bajos) */
u16 sndPitchUpOne(u16 note);
void sndConvertMs(gu32* time);                                   /* snd_service.c */
void seqStop(u32 seqId);                                         /* seq.c */
void seqPause(u32 seqId);
void seqMute(u32 seqId, u32 mask1, u32 mask2);
u32 vsSampleStartNotify(u32 voice);                              /* synth_vsamples.c */
void vsSampleEndNotify(u32 pubID);

/* las locales del DOL del bloque C */
void LowPrecisionHandler_801E46AC(u32 i);
void ZeroOffsetHandler_801E4DF0(u32 i);
void synthAddJob_801E55A0(SYNTH_VOICE* svoice, u32 jobType, u32 deltaTime);

typedef void (*MxAuxCallback)(u8 reason, SND_AUX_INFO* info, u32 user);

/* .sdata2 de synth.c (los bits del DOL) */
#define K_1_127   0x1.020408p-7f  /* @543 0x3C010204 = 1/127 */
#define K_VOZ     0x1.020408p-23f /* @544 0x34010204 = 1/(8192·1016) */
#define K_1_8192  0x1p-13f        /* @545 */
#define K_1_4096  0x1p-12f        /* @546 */
#define K_TREMOD  0x1.0004p-26f   /* @548 0x32800200 = 1.490207e-08 */
#define K_TREPASO 0.2f            /* @549 0x3E4CCCCD */
#define K_1_16383 0x1.0004p-14f   /* @550 0x38800200 = 1/16383 */

/* synthVoice[i], synthMasterFader[k] y synthJobTable[k] sin comprobar el índice (el asm multiplica sobre la base) */
static SYNTH_VOICE* voz(u32 i) { return DP(SYNTH_VOICE, synthVoice.v + i * 0x458u); }
static SYNTHMasterFader* fader(u32 k) { return DP(SYNTHMasterFader, GADDR(synthMasterFader) + k * 0x30u); }
static SYNTH_JOBTAB* ranura(u32 k) { return DP(SYNTH_JOBTAB, GADDR(synthJobTable_8025C9E4) + k * 0xCu); }
/* el resto de MWCC con divwu (divwu + mullw + subf): entre 0 da el dividendo */
static u32 resto_u(u32 a, u32 b) { return a - PPC_DIVWU(a, b) * b; }

/* UpdateTimeMIDICtrl (en línea al final de los tres manejadores) */
static void update_time_midi_ctrl(SYNTH_VOICE* sv) {
    if (sv->timeUsedByInput == 0) return;
    sv->timeUsedByInput = 0;
    sv->midiDirtyFlags = 0x7FFF;
}

/* HandleFaderTermination (en línea en synthHandle y synthVolume): al acabar un fundido, para, pausa o silencia su secuencia */
static void fader_termina(SYNTHMasterFader* smf) {
    switch (smf->seqMode) {
    case 1: seqStop(smf->seqId); break;
    case 2: seqPause(smf->seqId); break;
    case 3: seqMute(smf->seqId, 0, 0); break;
    }
}

/* el manejador de baja precisión de la voz i (cada 15 ms: 0xF00): LFO, vibrato, barridos, paneo, la ADSR del tono y el tono (nota +
 * desafinado + pitch bend + vibrato + portamento + ADSR, a tono con sndGetPitch, más barridos y Doppler) a hwSetPitch */
void LowPrecisionHandler_801E46AC(u32 i) {
    SYNTH_VOICE* sv = voz(i);
    u32 j, lowDeltaTime, ccents, cpitch, pbend, n, old, v;
    u16 modulation, portamento;
    s32 vrange, voff;
    gu16 adsr_start, adsr_delta;

    adsr_start.v = 0; /* adsrHandleLowPrecision los escribe; nadie los lee después */
    adsr_delta.v = 0;
    if (!hwIsActive(i) && sv->addr == 0) goto end;

    lowDeltaTime = (u32)(synthRealTime.v - sv->lastLowCallTime);
    sv->lastLowCallTime = synthRealTime.v;
    for (j = 0; j < 2; j++) {
        SYNTH_LFO* lfo = &sv->lfo[j];
        if (lfo->period == 0) continue;
        lfo->time += lowDeltaTime;
        lfo->value = sndSin((u16)PPC_DIVWU(resto_u(lfo->time, lfo->period) << 4, lfo->period >> 8));
        if (lfo->value != lfo->lastValue) {
            lfo->lastValue = lfo->value;
            if (sv->lfoUsedByInput[j] != 0) {
                sv->lfoUsedByInput[j] = 0;
                sv->midiDirtyFlags |= 0x7FFF;
            }
        }
    }

    if ((sv->cFlags & 0x2000) != 0) {
        sv->vibCurTime += lowDeltaTime;
        sv->vibCurOffset = sndSin((u16)PPC_DIVWU(resto_u(sv->vibCurTime, sv->vibPeriod) << 4, sv->vibPeriod >> 8));
    }

    if ((sv->sweepNum[0] | sv->sweepNum[1]) != 0) {
        u32 cntDelta = (lowDeltaTime & 0x00FFFFFFu) << 4; /* (lowDeltaTime << 8) >> 4 */
        u32 addFactor = lowDeltaTime & 0x0FFFFFFFu;      /* (lowDeltaTime << 4) >> 4 */
        for (j = 0; j < 2; j++) {
            if (sv->sweepNum[j] == 0) continue;
            sv->sweepCnt[j] = (s32)((u32)sv->sweepCnt[j] - cntDelta);
            if (sv->sweepCnt[j] <= 0) {
                sv->sweepCnt[j] = (s32)((u32)sv->sweepNum[j] << 16);
                sv->sweepOff[j] = 0;
            } else {
                sv->sweepOff[j] += (u32)(sv->sweepAdd[j] >> 12) * addFactor;
            }
        }
    }

    for (j = 0; j < 2; j++) {
        if (sv->panning[j] == sv->panTarget[j]) continue;
        sv->panTime[j] -= lowDeltaTime;
        if ((s32)sv->panTime[j] <= 0) {
            sv->panning[j] = sv->panTarget[j];
            sv->panTime[j] = 0;
        } else {
            sv->panning[j] = sv->panTarget[j] - (sv->panTime[j] >> 8) * (u32)sv->panDelta[j];
            v = sv->panning[j];
            sv->panning[j] = (s32)v < 0 ? 0 : v > 0x7F0000u ? 0x7F0000u : v;
        }
        sv->cFlags |= 0x200000000000ull;
    }

    if ((sv->cFlags & 0x20000000000ull) != 0 && adsrHandleLowPrecision(&sv->pitchADSR, &adsr_start, &adsr_delta) != 0)
        sv->cFlags &= ~0x20000000000ull;

    ccents = ((u32)sv->curNote << 16) + (u32)((s32)((u32)(s32)sv->curDetune << 16) / 100); /* sin desplazar un negativo (UB en C) */
    if ((sv->cFlags & 0x10030) != 0) {
        if (sv->midi == 0xFF) goto sin_pbend;
        pbend = inpGetPitchBend(sv);
        sv->pbLast = (u16)pbend;
    } else {
        pbend = sv->pbLast;
    }
    if (pbend != 0x2000) {
        s32 d = (s32)pbend - 0x2000;
        if (d < 0) ccents += (u32)sv->pbLowerKeyRange * (u32)d * 8;
        else ccents += (u32)sv->pbUpperKeyRange * (u32)d * 8;
    }
sin_pbend:

    if ((sv->cFlags & 0x2000) != 0) {
        modulation = inpGetModulation(sv);
        vrange = ((s32)sv->vibKeyRange << 8) + (((s32)sv->vibCentRange << 8) / 100);
        if (sv->vibModAddScale != 0) vrange += (s32)((u32)(s32)sv->vibModAddScale * (u32)(modulation >> 7)) >> 7;
        if ((sv->cFlags & 0x4000) != 0) voff = (s32)((u32)sv->vibCurOffset * (u32)(modulation >> 7)) >> 7;
        else voff = sv->vibCurOffset;
        ccents += (u32)((s32)((u32)vrange * (u32)voff) >> 4);
    }

    if (sv->midi != 0xFF) {
        portamento = inpGetMidiCtrl(0x41, sv->midi, sv->midiSet); /* SND_MIDICTRL_PORTAMENTO */
        if (portamento != sv->portLastCtrlState || (sv->cFlags & 0x21000) == 0x20000) {
            if (portamento <= 0x1F80) {
                sv->cFlags &= ~0x400ull;
            } else {
                if ((sv->cFlags & 0x400) == 0 && (sv->cFlags & 0x20000) == 0) { /* synthInitPortamento en línea */
                    if (sv->portType == 1 && (sv->cFlags & 0x1000) == 0) sv->portTime = 0;
                    else sv->portTime = sv->portDuration;
                    sv->portCurPitch = (u32)sv->lastNote << 16;
                }
                sv->cFlags |= 0x400;
            }
            sv->cFlags |= 0x1000;
            sv->portLastCtrlState = portamento;
        }
    }

    /* apply_portamento en línea */
    v = ccents;
    if ((sv->cFlags & 0x400) != 0 && (n = (sv->portDuration - sv->portTime) >> 8) != 0) {
        old = sv->portCurPitch;
        sv->portCurPitch = old + (u32)PPC_DIVW((s32)(lowDeltaTime * (u32)((s32)(ccents - old) >> 8)), (s32)n);
        if ((old < ccents && sv->portCurPitch < ccents) || (old > ccents && sv->portCurPitch > ccents)) {
            sv->portTime += lowDeltaTime;
            v = sv->portCurPitch;
        } else {
            sv->portTime = sv->portDuration;
        }
    }
    ccents = v;
    if ((sv->cFlags & 0x20000000000ull) != 0)
        ccents += (u32)((s32)((u32)(s32)sv->pitchADSRRange * (u32)(sv->pitchADSR.currentVolume >> 16)) >> 7);

    /* convert_cents en línea */
    cpitch = (u32)sndGetPitch((u8)(ccents >> 16), sv->sInfo) << 16;
    if ((ccents & 0xFFFF) != 0) {
        u32 t = cpitch >> 16;
        cpitch += (ccents & 0xFFFF) * ((u32)sndPitchUpOne((u16)t) - t);
    }
    cpitch = sv->sweepOff[1] + cpitch;
    cpitch = sv->sweepOff[0] + cpitch;
    v = (cpitch >> 16) * inpGetDoppler(sv);
    sv->curPitch = (u16)(v >> 13);
    hwSetPitch(i, (u16)(v >> 13));
    synthAddJob_801E55A0(sv, 0, 0xF00);

end:
    update_time_midi_ctrl(sv);
}

/* el manejador de desplazamiento cero de la voz i (al principio de cada bloque de 5 ms): envolvente, el fundido de su grupo y pista,
 * trémolo, paneo y paneo surround, los volúmenes (seco, auxiliares A y B) a hwSetVolume, el filtro paso bajo y la edad */
void ZeroOffsetHandler_801E4DF0(u32 i) {
    SYNTH_VOICE* sv = voz(i);
    u32 lowDeltaTime, volUpdate, pan, sp, lo;
    u16 modulation;
    s32 lfo_i;
    f32 f, vol, voiceVol, lfo, mscale, scale, cur, preVol, postVol, auxa, auxb, para;
    gu16 a0, b0;

    a0.v = 0; /* hwLowPassFrqToCoef los escribe siempre */
    b0.v = 0;
    if (!hwIsActive(i) && sv->addr == 0) goto end;

    lowDeltaTime = (u32)(synthRealTime.v - sv->lastZeroCallTime);
    sv->lastZeroCallTime = synthRealTime.v;

    if ((sv->cFlags & 0x8000) != 0) {
        sv->envCurrent += (u32)sv->envDelta * (lowDeltaTime >> 8);
        if (sv->envDelta < 0) {
            if ((s32)sv->envTarget >= (s32)sv->envCurrent) {
                sv->envCurrent = sv->envTarget;
                sv->cFlags &= ~0x8000ull;
            }
        } else if ((s32)sv->envTarget <= (s32)sv->envCurrent) {
            sv->envCurrent = sv->envTarget;
            sv->cFlags &= ~0x8000ull;
        }
        sv->volume = sv->envCurrent;
        volUpdate = 1;
    } else {
        volUpdate = (sv->cFlags & 0x100000000000ull) != 0;
    }
    sv->cFlags &= ~0x100000000000ull;

    f = PPC_FMULS(PPC_FMULS(fader(sv->vGroup)->pauseVol, fader(sv->vGroup)->volume), fader(sv->fxFlag != 0 ? 22 : 21)->volume);
    if (sv->track != 0xFF) vol = PPC_FMULS(K_1_127, PPC_FMULS(f, (f32)DP(gu8, GADDR(synthTrackVolume) + sv->track)->v));
    else vol = f;
    if (vol != sv->lastVolFaderScale) {
        sv->lastVolFaderScale = vol;
        volUpdate = 1;
    }

    voiceVol = PPC_FMULS(K_VOZ, (f32)sv->volume);
    if ((sv->treScale | sv->treModAddScale) != 0) {
        modulation = inpGetModulation(sv);
        lfo_i = (s16)inpGetTremolo(sv);
        lfo_i = 0x2000 - ((0x2000 - (lfo_i - 0x2000)) >> 1);
        mscale = PPC_FSUBS(1.0f, PPC_FMULS(K_TREMOD, PPC_FMULS((f32)modulation, (f32)(0x1000 - (s32)sv->treModAddScale))));
        lfo = PPC_FMULS(K_1_8192, (f32)lfo_i);
        scale = PPC_FMULS(K_1_4096, PPC_FMULS((f32)sv->treScale, mscale));
        cur = sv->treCurScale;
        if (cur < scale) {
            sv->treCurScale = cur = PPC_FADDS(cur, K_TREPASO);
            if (cur > scale) sv->treCurScale = scale;
        } else if (cur > scale) {
            sv->treCurScale = cur = PPC_FSUBS(cur, K_TREPASO);
            if (cur < scale) sv->treCurScale = scale;
        }
        voiceVol = PPC_FMULS(voiceVol, PPC_FSUBS(1.0f, PPC_FMULS(lfo, PPC_FSUBS(1.0f, sv->treCurScale))));
        volUpdate = 1;
    }

    if ((synthFlags.v & 1) == 0) { /* SYNTH_FLAG_MONO */
        u32 flags = synthFlags.v;
        if ((sv->cFlags & 0x200000000000ull) != 0 || (sv->midiDirtyFlags & 0x6) != 0) {
            sv->cFlags &= ~0x200000000000ull;
            pan = ((u32)inpGetPanning(sv) - 0x2000) << 9;
            pan = sv->panning[0] + pan;
            sv->lastPan = (s32)pan < 0 ? 0 : (s32)pan > 0x7F0000 ? 0x7F0000u : pan;
            if ((synthFlags.v & 2) != 0) { /* SYNTH_FLAG_SURROUND */
                sp = (u32)inpGetSurPanning(sv) << 9;
                sp = sv->panning[1] + sp;
                sv->lastSPan = sp;
                if (sp > 0x7F0000u) sv->lastSPan = 0x7F0000u;
            } else {
                sv->lastSPan = 0;
            }
            volUpdate = 1;
        } else if ((flags & 2) == 0) {
            sv->lastSPan = 0;
        }
    } else {
        sv->lastPan = 0x400000;
        sv->lastSPan = 0;
        volUpdate |= (sv->cFlags & 0x200000000000ull) != 0;
        sv->cFlags &= ~0x200000000000ull;
    }

    if (volUpdate != 0 || (sv->midiDirtyFlags & 0xF01) != 0) {
        preVol = voiceVol;
        postVol = PPC_FMULS(K_1_16383, PPC_FMULS(PPC_FMULS(voiceVol, vol), (f32)inpGetVolume(sv)));
        auxa = PPC_FMULS(K_1_16383, PPC_FMULS(postVol, (f32)inpGetReverb(sv)));
        auxa = PPC_FMULS(K_1_127, PPC_FMULS((f32)sv->revVolScale, auxa));
        auxa = PPC_FADDS(PPC_FMULS(K_1_16383, PPC_FMULS(preVol, (f32)inpGetPreAuxA(sv))), auxa);
        auxa = PPC_FADDS(PPC_FMULS(K_1_127, (f32)sv->revVolOffset), auxa);
        auxb = PPC_FMULS(K_1_16383, PPC_FMULS(postVol, (f32)inpGetPostAuxB(sv)));
        auxb = PPC_FADDS(PPC_FMULS(K_1_16383, PPC_FMULS(preVol, (f32)inpGetPreAuxB(sv))), auxb);
        sv->curOutputVolume = (u16)PPC_FCTIWZ(PPC_FMULS(32767.0f, postVol));
        hwSetVolume(i, sv->volTable, postVol, sv->lastPan, sv->lastSPan, auxa, auxb);
    }

    if ((sv->midiDirtyFlags & 0x6000) != 0) {
        if (inpGetFilterSwitch(sv) > 0x1FFF) {
            para = (f32)inpGetFilterParameter(sv);
            lo = sv->lpfLowerFrqBoundary;
            hwLowPassFrqToCoef(lo + PPC_FP2U(PPC_FMULS(PPC_FSUBS(1.0f, PPC_FMULS(K_1_16383, para)),
                                                       (f32)(sv->lpfUpperFrqBoundary - lo))),
                               &a0, &b0);
            hwSetFilter(i, 1, a0.v, b0.v);
        } else {
            hwSetFilter(i, 0, 0, 0);
        }
    }

    if (sv->age != 0) {
        sv->age -= (u32)sv->ageSpeed * lowDeltaTime;
        if ((s32)sv->age < 0) sv->age = 0;
        hwSetPriority(i, ((u32)sv->prio << 24) | (sv->age >> 15));
    }

    synthAddJob_801E55A0(sv, 1, (5u - hwGetTimeOffset()) << 8);

end:
    update_time_midi_ctrl(sv);
}

/* apunta el trabajo de la voz (0 baja precisión, 1 desplazamiento cero, 2 evento) en la ranura de dentro de deltaTime/256 tics (de 32);
 * si ya estaba en otra, lo saca de aquella (el de evento, no: se queda donde está). Es local del DOL y sus cinco llamadores (todos de esta
 * TU: los dos manejadores y los tres envoltorios de abajo) pasan 0, 1 o 2 constantes; con otro valor el asm escribiría con registros sin
 * iniciar: aquí no hace nada. */
void synthAddJob_801E55A0(SYNTH_VOICE* svoice, u32 jobType, u32 deltaTime) {
    u32 idx = ((deltaTime >> 8) + synthJobTableIndex_80277AE9.v) & 0x1F;
    SYNTH_JOBTAB* jobTab = ranura(idx);
    SYNTH_QUEUE* jq;
    u32 root; /* dirección de consola de la cabeza de la cola (un DISC_PTR) */

    switch ((s32)jobType) {
    case 0: /* SYNTH_JOBTYPE_LOW */
        jq = &svoice->lowPrecisionJob;
        if (jq->jobTabIndex != 0xFF) {
            if (jq->jobTabIndex == idx) return;
            if (jq->next != 0) DP(SYNTH_QUEUE, jq->next)->prev = jq->prev;
            if (jq->prev != 0) DP(SYNTH_QUEUE, jq->prev)->next = jq->next;
            else ranura(jq->jobTabIndex)->lowPrecision = jq->next;
        }
        root = GADDR(jobTab) + 0; /* lowPrecision */
        break;
    case 1: /* SYNTH_JOBTYPE_ZERO */
        jq = &svoice->zeroOffsetJob;
        if (jq->jobTabIndex != 0xFF) {
            if (jq->jobTabIndex == idx) return;
            if (jq->next != 0) DP(SYNTH_QUEUE, jq->next)->prev = jq->prev;
            if (jq->prev != 0) DP(SYNTH_QUEUE, jq->prev)->next = jq->next;
            else ranura(jq->jobTabIndex)->zeroOffset = jq->next;
        }
        root = GADDR(jobTab) + 8; /* zeroOffset */
        break;
    case 2: /* SYNTH_JOBTYPE_EVENT */
        jq = &svoice->eventJob;
        if (jq->jobTabIndex != 0xFF) return;
        root = GADDR(jobTab) + 4; /* event */
        break;
    default:
        return;
    }

    jq->jobTabIndex = (u8)idx;
    jq->next = DP(gu32, root)->v;
    if (DP(gu32, root)->v != 0) DP(SYNTH_QUEUE, DP(gu32, root)->v)->prev = GADDR(jq);
    jq->prev = 0;
    DP(gu32, root)->v = GADDR(jq);
}

void synthStartSynthJobHandling(SYNTH_VOICE* svoice) {
    svoice->lastLowCallTime = synthRealTime.v;
    svoice->lastZeroCallTime = synthRealTime.v;
    synthAddJob_801E55A0(svoice, 0, 0);
    synthAddJob_801E55A0(svoice, 1, 0);
}

void synthForceLowPrecisionUpdate(SYNTH_VOICE* svoice) {
    synthAddJob_801E55A0(svoice, 0, 0);
    synthAddJob_801E55A0(svoice, 1, 0);
}

void synthKeyStateUpdate(SYNTH_VOICE* svoice) { synthAddJob_801E55A0(svoice, 2, 0); }

/* EventHandler en línea en synthHandle: el pedal, el arranque pedido (0x20 → 0x10 y hwStart) y la soltura pedida (0x90 sin
 * 0x100_00000000: hwKeyOff y la ADSR del tono) */
static void manejador_evento(u32 i) {
    SYNTH_VOICE* sv = voz(i);

    if (hwIsActive(i) || sv->addr != 0) {
        macSetPedalState(sv, inpGetPedal(sv) > 0x1F80);
        if ((sv->cFlags & 0x20) != 0) {
            sv->cFlags &= ~0x20ull;
            sv->cFlags |= 0x10;
            hwStart(i, sv->studio);
        }
        if ((sv->cFlags & 0x10000000090ull) == 0x90) {
            sv->cFlags &= ~0x90ull;
            hwKeyOff(i);
            if ((sv->cFlags & 0x20000000000ull) != 0 && adsrRelease(&sv->pitchADSR) != 0) sv->cFlags &= ~0x20000000000ull;
        }
    }
    update_time_midi_ctrl(sv);
}

/* HandleJobQueue en línea en synthHandle: vacía la cola y llama al manejador de cada voz que no esté bloqueada */
static void cola(u32 raiz, void (*maneja)(u32)) { /* raiz: dirección de consola de la cabeza (un DISC_PTR) */
    SYNTH_QUEUE* jq = DP(SYNTH_QUEUE, DP(gu32, raiz)->v);
    SYNTH_QUEUE* sig;
    u32 v;

    while (jq != NULL) {
        sig = DP(SYNTH_QUEUE, jq->next);
        jq->jobTabIndex = 0xFF;
        v = jq->voice;
        if (voz(v)->block == 0) maneja(v);
        jq = sig;
    }
    DP(gu32, raiz)->v = 0;
}

/* el tic del sintetizador (cada 1 ms de las 5 subtramas, desde snd_handle_irq; deltaTime = 256): las macros, las tres colas de la ranura
 * actual (HandleVoices), y en la subtrama 0 los fundidos maestros (volumen y pausa) y los parámetros de los auxiliares con MIDI; el reloj
 * avanza */
void synthHandle(u32 deltaTime) {
    SYNTH_JOBTAB* jTab;
    SYNTHMasterFader* smf;
    u32 i, s, testFlag;

    if (synthInfo.numSamples == 0) return;
    macHandle(deltaTime);

    jTab = ranura(synthJobTableIndex_80277AE9.v);
    cola(GADDR(jTab) + 0, LowPrecisionHandler_801E46AC); /* lowPrecision */
    cola(GADDR(jTab) + 4, manejador_evento);             /* event */
    cola(GADDR(jTab) + 8, ZeroOffsetHandler_801E4DF0);   /* zeroOffset */
    synthJobTableIndex_80277AE9.v = (u8)((synthJobTableIndex_80277AE9.v + 1) & 0x1F);

    if (hwGetTimeOffset() == 0) {
        if ((synthMasterFaderActiveFlags.v | synthMasterFaderPauseActiveFlags.v) != 0) {
            for (i = 0, smf = synthMasterFader, testFlag = 1; i < 32; testFlag <<= 1, i++, smf++) {
                if ((synthMasterFaderActiveFlags.v & testFlag) != 0) {
                    smf->volume = PPC_FSUBS(smf->target, PPC_FMULS(smf->time, PPC_FSUBS(smf->target, smf->start)));
                    if ((smf->time = PPC_FSUBS(smf->time, smf->deltaTime)) <= 0.0f) {
                        smf->volume = smf->target;
                        fader_termina(smf);
                        if ((synthMasterFaderActiveFlags.v &= ~testFlag) == 0 && synthMasterFaderPauseActiveFlags.v == 0) break;
                    }
                }
                if ((synthMasterFaderPauseActiveFlags.v & testFlag) != 0) {
                    smf->pauseVol =
                        PPC_FSUBS(smf->pauseTarget, PPC_FMULS(smf->pauseTime, PPC_FSUBS(smf->pauseTarget, smf->pauseStart)));
                    if ((smf->pauseTime = PPC_FSUBS(smf->pauseTime, smf->pauseDeltaTime)) <= 0.0f) {
                        smf->pauseVol = smf->pauseTarget;
                        if ((synthMasterFaderPauseActiveFlags.v &= ~testFlag) == 0 && synthMasterFaderActiveFlags.v == 0) break;
                    }
                }
            }
        }

        for (s = 0; s < 8; s++) {
            if (synthAuxAMIDI[s].v != 0xFF) {
                SND_AUX_INFO info;
                for (i = 0; i < 4; i++)
                    info.data.parameterUpdate.para[i] = inpGetAuxA((u8)s, (u8)i, synthAuxAMIDI[s].v, synthAuxAMIDISet[s].v);
                GFNCALL(MxAuxCallback, synthAuxACallback[s].v)(1, &info, synthAuxAUser[s].v); /* SND_AUX_REASON_PARAMETERUPDATE */
            }
            if (synthAuxBMIDI[s].v != 0xFF) {
                SND_AUX_INFO info;
                for (i = 0; i < 4; i++)
                    info.data.parameterUpdate.para[i] = inpGetAuxB((u8)s, (u8)i, synthAuxBMIDI[s].v, synthAuxBMIDISet[s].v);
                GFNCALL(MxAuxCallback, synthAuxBCallback[s].v)(1, &info, synthAuxBUser[s].v);
            }
        }
    }

    hwFrameDone();
    synthRealTime.v += deltaTime;
}

/* SetupFader en línea en synthVolume: con tiempo, un fundido de start (el volumen de ahora) a target en pasos de 1280/tiempo; sin él, el
 * volumen al momento y, si hay secuencia, su final */
static void fader_prepara(SYNTHMasterFader* smf, f32 vol, u32 ltime, u8 seqMode, u32 seqId) {
    smf->seqMode = seqMode;
    smf->seqId = seqId;
    if (ltime != 0) {
        smf->start = smf->volume;
        smf->target = vol;
        smf->time = 1.0f;
        smf->deltaTime = PPC_FDIVS(1280.0f, (f32)ltime);
    } else {
        smf->target = vol;
        smf->volume = vol;
        if (smf->seqId != 0xFFFFFFFFu) fader_termina(smf); /* SND_ID_ERROR */
    }
}

/* el volumen de un grupo (o de todos los de un tipo: 0 música, 1 efectos, 2 y 3 los de usuario) en time ms */
void synthVolume(u8 volume, u16 time, u8 vGroup, u8 seqMode, u32 seqId) {
    gu32 ltime;
    u32 i;
    u8 type;
    f32 vol;
    SYNTHMasterFader* smf;

    ltime.v = time;
    if (time != 0) sndConvertMs(&ltime);
    vol = PPC_FMULS(K_1_127, (f32)volume);

    switch (vGroup) {
    case 0xFF: /* SND_ALL_VOLGROUPS */
        for (smf = synthMasterFader, i = 0; i < 32; i++, smf++) {
            if (smf->type == 0 || smf->type == 1) {
                fader_prepara(smf, vol, ltime.v, seqMode, 0xFFFFFFFFu);
                synthMasterFaderActiveFlags.v |= 1u << i;
            }
        }
        return;
    case 0xFC: /* SND_USERALL_VOLGROUPS */
        for (smf = synthMasterFader, i = 0; i < 32; i++, smf++) {
            if (smf->type == 2 || smf->type == 3) {
                fader_prepara(smf, vol, ltime.v, seqMode, 0xFFFFFFFFu);
                synthMasterFaderActiveFlags.v |= 1u << i;
            }
        }
        return;
    case 0xFA: type = 2; goto por_tipo; /* SND_USERMUSIC_VOLGROUPS */
    case 0xFB: type = 3; goto por_tipo; /* SND_USERFX_VOLGROUPS */
    case 0xFD: type = 0; goto por_tipo; /* SND_MUSIC_VOLGROUPS */
    case 0xFE: type = 1; goto por_tipo; /* SND_FX_VOLGROUPS */
    por_tipo:
        for (smf = synthMasterFader, i = 0; i < 32; i++, smf++) {
            if (smf->type == type) {
                fader_prepara(smf, vol, ltime.v, seqMode, 0xFFFFFFFFu);
                synthMasterFaderActiveFlags.v |= 1u << i;
            }
        }
        return;
    default:
        fader_prepara(fader(vGroup), vol, ltime.v, seqMode, seqId);
        synthMasterFaderActiveFlags.v |= PPC_SLW(1, vGroup);
        return;
    }
}

/* ¿el grupo baja de volumen (fundido activo con start > target, salvo los de tipo 4)? */
u32 synthIsFadeOutActive(u8 vGroup) {
    SYNTHMasterFader* smf = fader(vGroup);

    if (smf->type != 4 && (synthMasterFaderActiveFlags.v & PPC_SLW(1, vGroup)) != 0 && smf->start > smf->target) return 1;
    return 0;
}

void synthSetMusicVolumeType(u8 vGroup, u8 type) {
    if (sndActive.v != 0) fader(vGroup)->type = type;
}

/* los mensajes de HARDWARE.C (salMessageCallback): fin de muestra (si la voz no está bloqueada: a las muestras virtuales y, si el id
 * sigue siendo el de la voz, a la macro), matar la voz, y el principio y el fin de una muestra virtual. Devuelve lo de
 * vsSampleStartNotify (0 en los demás) */
u32 synthHWMessageHandler_801E66B0(u32 mesg, u32 voiceID) {
    u32 ret = 0;

    switch ((s32)mesg) {
    case 0: /* HW_MESSAGE_SAMPLE_END */
        if (voz(voiceID & 0xFF)->block != 0) break;
        vsSampleEndNotify(hwGetVirtualSampleID(voiceID & 0xFF));
        if (voiceID != voz(voiceID & 0xFF)->id) break;
        macSampleEndNotify(voz(voiceID & 0xFF));
        break;
    case 1: /* HW_MESSAGE_VOICE_KILL */
        voiceKill(voiceID & 0xFF);
        break;
    case 2: /* HW_MESSAGE_VIRTUAL_SAMPLE_START */
        ret = vsSampleStartNotify(voiceID);
        break;
    case 3: /* HW_MESSAGE_VIRTUAL_SAMPLE_END */
        vsSampleEndNotify(hwGetVirtualSampleID(voiceID & 0xFF));
        break;
    }
    return ret;
}
