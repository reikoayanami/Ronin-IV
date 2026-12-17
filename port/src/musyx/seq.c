/* RKO (19/11/26 13:06) — T8.14 (orq): esqueleto; C del port de musyx/seq.c (0x801DF8D4-0x801E38A0, el secuenciador). NO casa con libs/musyx (76,9 %): el C sale del asm del DOL. Dueño: A. */
#include "musyx/mx_port.h"

/* RKO (19/11/26 13:22) — T8.14 (A): el secuenciador de MusyX DESDE EL ASM (build/G4NJDA/asm/musyx/seq.s, 0x801DF8D4-0x801E38A0): las 17 funciones
 * del DOL (seqGetPrivateId, seqStartPlay, StartPause, seqPause, seqStop, seqKillInstancesByGroupID, seqSpeed, seqContinue, seqMute,
 * seqVolume, seqCrossFade, GenerateNextTrackEvent, HandleEvent, InitTrackEvents, HandleTrackEvents, seqHandle, seqInit). Nombres y
 * estructura de libs/musyx/src/musyx/runtime/seq.c 2.0.3 (AxioDL, MIT) como guía; manda el asm:
 * - Incrustadas como en el DOL: ClearNotes, ResetNotes, KillNotes, AllocateNote, FreeNote, HandleNotes, KeyOffNotes, seqFreeKeyOffNote,
 *   HandleKeyOffNotes, InitPublicIds, GetPublicId, DoPrgChange, BuildTransTab, SetTickDelta, HandleMasterTrack, RewindMTrack,
 *   GetStreamValue (la de 1.5.4+), InitStream, HandleStream, InsertGlobalEvent, GetNextEventTime, GetGlobalEvent e
 *   InitTrackEventsSection: aquí, estáticas a_*.
 * - Lo que difiere de libs/musyx (HandleTrackEvents y seqHandle, 97 %): SetTickDelta usa fmod y floor DOBLES de MSL (msl_fmod/msl_floor)
 *   con frsp, __cvt_fp2unsigned para la parte baja (PPC_FP2U) y fctiwz para la alta (PPC_FCTIWZ); libs usa fmodf/floorf.
 * - 2.0.3: DoPrgChange guarda program, synthStartSound recibe groupID | program << 16 | (midi == 9) << 24 y seqHandle suelta el pedal
 *   (inpSetMidiCtrl14(0x40, …, 0)) de los 16 canales al acabar una canción.
 * - Los índices que vienen de datos (trackId, midi, prg, secIndex, timeIndex, el estudio, seqId sin comprobar en seqSpeed/seqContinue/
 *   seqCrossFade) no se comprueban, como en el asm: base + desplazamiento en 32 bits (a_*()).
 * - El SND_PLAYPARA de seqCrossFade vive en la pila, como en el asm: seqPlaySong/sndSeqPlayEx lo reciben como dirección de consola
 *   (GADDR: la pila de la corrutina está en la ventana de consola).
 * Nada mira el interruptor (mx_port.h). */
#include <stddef.h>
#include <string.h>

#include "guest/ppcfp.h"
#include "musyx/mx_input.h"
#include "musyx/mx_seq.h"
#include "musyx/mx_synth.h"
#include "musyx/mx_voice.h"

u32 sndFXCheck(u32 vid);    /* snd_synthapi.c */
f64 msl_fmod(f64 x, f64 y); /* os/msl_math.c: fmod y floor de MSL (el asm llama a las del DOL) */
f64 msl_floor(f64 x);

extern const gf32 lbl_8027C368; /* 1/40960000 (2,4414062e-08) */
extern const gf32 lbl_8027C36C; /* 1/256 */
extern const gf32 lbl_8027C370; /* 65536 */
extern const gf64 lbl_8027C378; /* 65536.0 (doble, el divisor de fmod) */

#define A_NOTEFREE lbl_80277AD4.v
#define A_CSEQV lbl_80277AD8.v
#define A_CSEQ GVP(SEQ_INSTANCE, lbl_80277AD8)
#define A_CURSEQ lbl_80277AD0.v
#define A_FREE lbl_80277ADC.v
#define A_PAUSED lbl_80277AE0.v
#define A_ACTIVE seqActiveRoot.v
#define A_SI(a) DP(SEQ_INSTANCE, (a))
#define A_NOTE(a) DP(NOTE, (a))
#define A_EVP(a) DP(SEQ_EVENT, (a))

/* ---- base + desplazamiento (índices sin comprobar, en 32 bits como el asm) ---- */
static SEQ_INSTANCE* a_seqi(u32 i) { return DP(SEQ_INSTANCE, GADDR(lbl_8024FA10) + i * (u32)sizeof(SEQ_INSTANCE)); }
#define a_u8(b, off) DP(gu8, GADDR(b) + (u32)(off))
#define a_u32(b, off) DP(gu32, GADDR(b) + (u32)(off))
static gu16* a_prio(u32 set, u32 midi) { return DP(gu16, GADDR(seqMIDIPriority) + set * 32u + midi * 2u); }
static TRACK* a_trk(SEQ_INSTANCE* s, u32 t) { return DP(TRACK, GADDR(s) + (u32)offsetof(SEQ_INSTANCE, track) + t * (u32)sizeof(TRACK)); }
static CPAT* a_pat(SEQ_INSTANCE* s, u32 t) { return DP(CPAT, GADDR(s) + (u32)offsetof(SEQ_INSTANCE, pattern) + t * (u32)sizeof(CPAT)); }
static SEQ_EVENT* a_ev(SEQ_INSTANCE* s, u32 t) { return DP(SEQ_EVENT, GADDR(s) + (u32)offsetof(SEQ_INSTANCE, event) + t * (u32)sizeof(SEQ_EVENT)); }
static PRG_STATE* a_prg(SEQ_INSTANCE* s, u32 m) { return DP(PRG_STATE, GADDR(s) + (u32)offsetof(SEQ_INSTANCE, prgState) + m * (u32)sizeof(PRG_STATE)); }
static SEQ_SECTION* a_sec(SEQ_INSTANCE* s, u32 k) {
    return DP(SEQ_SECTION, GADDR(s) + (u32)offsetof(SEQ_INSTANCE, section) + k * (u32)sizeof(SEQ_SECTION));
}
static TICKS* a_time(SEQ_SECTION* sec, u32 k) { return DP(TICKS, GADDR(sec) + (u32)offsetof(SEQ_SECTION, time) + k * 8u); }
static TICKS* a_tdelta(SEQ_SECTION* sec, u32 k) { return DP(TICKS, GADDR(sec) + (u32)offsetof(SEQ_SECTION, tickDelta) + k * 8u); }
static gu32* a_used(SEQ_INSTANCE* s, u32 k) { return a_u32(s, (u32)offsetof(SEQ_INSTANCE, noteUsed) + k * 4u); }
static u8 a_tvg(SEQ_INSTANCE* s, u32 t) { return a_u8(s, (u32)offsetof(SEQ_INSTANCE, trackVolGroup) + t)->v; }

/* ---- las notas (seqNote: lista libre y, por instancia, noteUsed[2] ordenadas por endTime y noteKeyOff) ---- */

/* ClearNotes (incrustada en seqInit) */
static void a_clear_notes(void) {
    u32 ln = 0;
    s32 i;

    A_NOTEFREE = GADDR(&lbl_8024E610[0]);
    for (i = 0; i < 256; ++i) {
        lbl_8024E610[i].prev = ln;
        if (ln != 0) A_NOTE(ln)->next = GADDR(&lbl_8024E610[i]);
        ln = GADDR(&lbl_8024E610[i]);
    }
    A_NOTE(ln)->next = 0;
}

/* una lista entera (empieza en la palabra *head) a la cabeza de la libre */
static void a_reset_list(gu32* head) {
    u32 n = head->v;

    if (n != 0) {
        for (; A_NOTE(n)->next != 0; n = A_NOTE(n)->next) {
        }
        if (A_NOTEFREE != 0) {
            A_NOTE(n)->next = A_NOTEFREE;
            A_NOTE(A_NOTEFREE)->prev = n;
        }
        A_NOTEFREE = head->v;
        head->v = 0;
    }
}

/* ResetNotes */
static void a_reset_notes(SEQ_INSTANCE* seq) {
    u32 i;

    for (i = 0; i < 2; ++i) a_reset_list(a_used(seq, i));
    a_reset_list(a_u32(seq, (u32)offsetof(SEQ_INSTANCE, noteKeyOff)));
}

/* KillNotes */
static void a_kill_notes(SEQ_INSTANCE* seq) {
    u32 n, i;

    for (i = 0; i < 2; ++i)
        for (n = seq->noteUsed[i]; n != 0; n = A_NOTE(n)->next) voiceKillSound(A_NOTE(n)->id);
    for (n = seq->noteKeyOff; n != 0; n = A_NOTE(n)->next) voiceKillSound(A_NOTE(n)->id);
}

/* AllocateNote: de la libre a noteUsed[timeIndex de la sección] de cseq, delante de la primera con endTime mayor (con signo) */
static u32 a_alloc_note(u32 endTime, u8 section) {
    u32 n, nl, last_nl;
    NOTE* np;

    if ((n = A_NOTEFREE) != 0) {
        np = A_NOTE(n);
        if ((A_NOTEFREE = np->next) != 0) A_NOTE(A_NOTEFREE)->prev = 0;
        np->endTime = (s32)endTime;
        np->section = section;
        np->timeIndex = a_sec(A_CSEQ, section)->timeIndex;
        last_nl = 0;
        for (nl = a_used(A_CSEQ, np->timeIndex)->v; nl != 0; last_nl = nl, nl = A_NOTE(nl)->next) {
            if (A_NOTE(nl)->endTime > np->endTime) {
                np->next = nl;
                np->prev = last_nl;
                if (last_nl != 0) {
                    A_NOTE(last_nl)->next = n;
                } else {
                    a_used(A_CSEQ, np->timeIndex)->v = n;
                }
                A_NOTE(nl)->prev = n;
                return n;
            }
        }
        np->prev = last_nl;
        if (last_nl != 0) {
            A_NOTE(last_nl)->next = n;
        } else {
            a_used(A_CSEQ, np->timeIndex)->v = n;
        }
        np->next = 0;
    }
    return n;
}

/* FreeNote */
static void a_free_note(u32 n) {
    NOTE* np = A_NOTE(n);

    if (np->next != 0) A_NOTE(np->next)->prev = np->prev;
    if (np->prev != 0) {
        A_NOTE(np->prev)->next = np->next;
    } else {
        a_used(A_CSEQ, np->timeIndex)->v = np->next;
    }
    if ((np->next = A_NOTEFREE) != 0) A_NOTE(A_NOTEFREE)->prev = n;
    np->prev = 0;
    A_NOTEFREE = n;
}

/* la nota de cabeza de noteUsed[i] pasa a la cabeza de noteKeyOff */
static void a_to_keyoff(u32 note, u32 i) {
    if ((a_used(A_CSEQ, i)->v = A_NOTE(note)->next) != 0) A_NOTE(a_used(A_CSEQ, i)->v)->prev = 0;
    if ((A_NOTE(note)->next = A_CSEQ->noteKeyOff) != 0) A_NOTE(A_CSEQ->noteKeyOff)->prev = note;
    A_CSEQ->noteKeyOff = note;
}

/* HandleNotes: keyoff de las notas cuyo endTime ya pasó (con signo, frente a time[i].high de su sección) */
static u32 a_handle_notes(void) {
    u32 note, i;

    for (i = 0; i < 2; ++i) {
        note = a_used(A_CSEQ, i)->v;
        if (note != 0) {
            while (A_NOTE(note)->endTime <= a_time(a_sec(A_CSEQ, A_NOTE(note)->section), i)->high) {
                synthSendKeyOff(A_NOTE(note)->id);
                a_to_keyoff(note, i);
                note = a_used(A_CSEQ, i)->v;
                if (note == 0) break;
            }
        }
    }
    return A_CSEQ->noteUsed[0] != 0 || A_CSEQ->noteUsed[1] != 0;
}

/* KeyOffNotes (evento 0x7B) */
static void a_keyoff_notes(void) {
    u32 note, nextNote, i;

    for (i = 0; i < 2; ++i) {
        note = a_used(A_CSEQ, i)->v;
        while (note != 0) {
            nextNote = A_NOTE(note)->next;
            synthSendKeyOff(A_NOTE(note)->id);
            a_to_keyoff(note, i);
            note = nextNote;
        }
    }
}

/* seqFreeKeyOffNote */
static void a_free_keyoff_note(u32 n) {
    NOTE* np = A_NOTE(n);

    if (np->next != 0) A_NOTE(np->next)->prev = np->prev;
    if (np->prev != 0) {
        A_NOTE(np->prev)->next = np->next;
    } else {
        A_CSEQ->noteKeyOff = np->next;
    }
    if ((np->next = A_NOTEFREE) != 0) A_NOTE(A_NOTEFREE)->prev = n;
    np->prev = 0;
    A_NOTEFREE = n;
}

/* HandleKeyOffNotes: una vez de cada 5, las notas en keyoff cuya voz ya no suena vuelven a la libre */
static void a_handle_keyoff_notes(void) {
    u32 n, nn;

    if (A_CSEQ->keyOffCheck == 0) {
        n = A_CSEQ->noteKeyOff;
        while (n != 0) {
            nn = A_NOTE(n)->next;
            if (A_NOTE(n)->id != SND_ID_ERROR && sndFXCheck(A_NOTE(n)->id) == SND_ID_ERROR) a_free_keyoff_note(n);
            n = nn;
        }
    }
    A_CSEQ->keyOffCheck = (u8)((A_CSEQ->keyOffCheck + 1) % 5);
}

/* GetPublicId: el siguiente seq_next_id (sin el bit 31) que no use ninguna instancia activa ni en pausa */
static u32 a_public_id(u32 seqId) {
    u32 pub_id, si;

    do {
        pub_id = lbl_80277AC8.v++;
        lbl_80277AC8.v &= ~SND_SEQ_CROSSFADE_ID;
        for (si = A_ACTIVE; si != 0; si = A_SI(si)->next) {
            if (A_SI(si)->publicId == pub_id) {
                pub_id = SND_SEQ_ERROR_ID;
                break;
            }
        }
        for (si = A_PAUSED; si != 0; si = A_SI(si)->next) {
            if (A_SI(si)->publicId == pub_id) {
                pub_id = SND_SEQ_ERROR_ID;
                break;
            }
        }
    } while (pub_id == SND_SEQ_ERROR_ID);
    a_seqi(seqId)->publicId = pub_id;
    return pub_id;
}

u32 seqGetPrivateId(u32 seqId) {
    u32 si;

    for (si = A_ACTIVE; si != 0; si = A_SI(si)->next)
        if (A_SI(si)->publicId == (seqId & ~SND_SEQ_CROSSFADE_ID)) return A_SI(si)->index | (seqId & SND_SEQ_CROSSFADE_ID);
    for (si = A_PAUSED; si != 0; si = A_SI(si)->next)
        if (A_SI(si)->publicId == (seqId & ~SND_SEQ_CROSSFADE_ID)) return A_SI(si)->index | (seqId & SND_SEQ_CROSSFADE_ID);
    return SND_ID_ERROR;
}

/* DoPrgChange: el programa del canal (normtab, o drumtab en el 9) por la tabla de traducción; seqMIDIPriority[curSeqId][midi] = 0xFFFF */
static void a_prg_change(SEQ_INSTANCE* seq, u8 prg, u8 midi) {
    PRG_STATE* ps;

    a_prio(A_CURSEQ, midi)->v = 0xFFFF;
    if (midi != 9) {
        prg = a_u8(seq, (u32)offsetof(SEQ_INSTANCE, normTrans) + prg)->v;
        if (prg == 0xFF) return;
        ps = a_prg(seq, midi);
        ps->macId = DP(PAGE, seq->normtab + prg * 6u)->macro;
        ps->priority = DP(PAGE, seq->normtab + prg * 6u)->prio;
        ps->maxVoices = DP(PAGE, seq->normtab + prg * 6u)->maxVoices;
        ps->program = prg;
        return;
    }
    prg = a_u8(seq, (u32)offsetof(SEQ_INSTANCE, drumTrans) + prg)->v;
    if (prg == 0xFF) return;
    ps = a_prg(seq, midi);
    ps->macId = DP(PAGE, seq->drumtab + prg * 6u)->macro;
    ps->priority = DP(PAGE, seq->drumtab + prg * 6u)->prio;
    ps->maxVoices = DP(PAGE, seq->drumtab + prg * 6u)->maxVoices;
    ps->program = prg;
}

/* BuildTransTab: tab[0..127] = 0xFF y tab[page[i].index] = i hasta el índice 0xFF (i de 8 bits) */
static void a_trans(SEQ_INSTANCE* seq, u32 off, u32 page) {
    u8 i;

    for (i = 0; i < 128; ++i) a_u8(seq, off + i)->v = 0xFF;
    for (i = 0; DP(PAGE, page)->index != 0xFF; ++i, page += 6) a_u8(seq, off + DP(PAGE, page)->index)->v = i;
}

u32 seqStartPlay(u32 norm, u32 drum, u32 midiSetup, u32 song, u32 para, u8 studio, u16 sgid) {
    ARR* arr;
    SND_PLAYPARA* pp = DP(SND_PLAYPARA, para);
    MIDISETUP* ms = DP(MIDISETUP, midiSetup);
    u32 tracktab, oldCSeq, seqId, bpm, n;
    SEQ_INSTANCE* nseq;
    s32 i;

    if ((n = A_FREE) == 0) return SND_ID_ERROR;
    nseq = A_SI(n);
    if ((A_FREE = nseq->next) != 0) A_SI(A_FREE)->prev = 0;
    if ((nseq->next = A_ACTIVE) != 0) A_SI(A_ACTIVE)->prev = n;
    nseq->prev = 0;
    A_ACTIVE = n;
    nseq->state = SEQ_STATE_PLAYING;
    for (i = 0; i < 16; ++i) nseq->section[i].globalEventRoot = 0;
    seqId = nseq->index;
    nseq->syncActive = FALSE;
    nseq->normtab = norm;
    nseq->drumtab = drum;
    nseq->arrbase = song;
    nseq->groupID = sgid;
    a_trans(nseq, (u32)offsetof(SEQ_INSTANCE, normTrans), nseq->normtab);
    a_trans(nseq, (u32)offsetof(SEQ_INSTANCE, drumTrans), nseq->drumtab);
    nseq->defVGroup = (u8)(seqId + 23);
    for (i = 0; i < 64; ++i) nseq->trackVolGroup[i] = nseq->defVGroup;
    nseq->defStudio = studio;
    if (para == 0) {
        nseq->trackMute[0] = 0xFFFFFFFF;
        nseq->trackMute[1] = 0xFFFFFFFF;
        for (i = 0; i < 16; ++i) nseq->section[i].speed = 256;
        synthVolume(SND_PAUSEVOL_NORMAL, 0, nseq->defVGroup, 0, SND_ID_ERROR);
    } else {
        if (pp->flags & SND_PLAYPARA_TRACKMUTE) {
            nseq->trackMute[0] = pp->trackMute[0];
            nseq->trackMute[1] = pp->trackMute[1];
        } else {
            nseq->trackMute[0] = 0xFFFFFFFF;
            nseq->trackMute[1] = 0xFFFFFFFF;
        }
        if (pp->flags & SND_PLAYPARA_SPEED) {
            for (i = 0; i < 16; ++i) nseq->section[i].speed = pp->speed;
        } else {
            for (i = 0; i < 16; ++i) nseq->section[i].speed = 256;
        }
        if (pp->flags & SND_PLAYPARA_SEQVOLDEF) {
            for (i = 0; i < pp->numSeqVolDef; ++i) {
                a_u8(nseq, (u32)offsetof(SEQ_INSTANCE, trackVolGroup) + DP(SND_SEQVOLDEF, pp->seqVolDef + (u32)i * 2u)->track)->v =
                    DP(SND_SEQVOLDEF, pp->seqVolDef + (u32)i * 2u)->volGroup;
                synthSetMusicVolumeType(DP(SND_SEQVOLDEF, pp->seqVolDef + (u32)i * 2u)->volGroup, 0);
            }
        }
        if (pp->flags & SND_PLAYPARA_VOLUME) {
            synthVolume(pp->volume.target, pp->volume.time, nseq->defVGroup, SND_SEQVOL_CONTINUE, SND_SEQ_ERROR_ID);
            for (i = 0; i < pp->numFaded; ++i)
                synthVolume(pp->volume.target, pp->volume.time, DP(gu8, pp->faded + (u32)i)->v, SND_SEQVOL_CONTINUE, SND_SEQ_ERROR_ID);
        }
    }
    arr = DP(ARR, song);
    if (arr->info & 0x80000000) {
        nseq->trackSectionTab = song + arr->tsTab;
    } else {
        nseq->trackSectionTab = 0;
    }
    bpm = arr->info & 0x0FFFFFFF;
    if (!(arr->info & 0x40000000)) bpm <<= 10;
    for (i = 0; i < 16; ++i) {
        nseq->section[i].bpm = bpm;
        synthSetBpm(bpm >> 10, (u8)seqId, (u8)i);
        if (arr->mTrack != 0) {
            nseq->section[i].mTrack.base = song + arr->mTrack;
            nseq->section[i].mTrack.addr = nseq->section[i].mTrack.base;
        } else {
            nseq->section[i].mTrack.base = 0;
        }
        nseq->section[i].loopDisable = FALSE;
        nseq->section[i].loopCnt = 0;
    }
    tracktab = song + arr->tTab;
    for (i = 0; i < 64; ++i) {
        synthTrackVolume[i].v = SND_PAUSEVOL_NORMAL;
        nseq->pattern[i].addr = 0;
        if (DP(gu32, tracktab + (u32)i * 4u)->v != 0) {
            nseq->track[i].base = song + DP(gu32, tracktab + (u32)i * 4u)->v;
            nseq->track[i].addr = nseq->track[i].base;
        } else {
            nseq->track[i].base = 0;
            nseq->track[i].addr = 0;
        }
    }
    nseq->noteUsed[0] = 0;
    nseq->noteUsed[1] = 0;
    nseq->noteKeyOff = 0;
    for (i = 0; i < 16; ++i) inpResetMidiCtrl((u8)i, (u8)seqId, 1);
    for (i = 0; i < 16; ++i) nseq->prgState[i].macId = 0xFFFF;
    for (i = 0; i < 16; ++i) inpResetChannelDefaults((u8)i, (u8)seqId);
    if (midiSetup != 0) {
        for (i = 0; i < 16; ++i) {
            a_prg_change(nseq, ms->channel[i].program, (u8)i);
            inpSetMidiCtrl(SND_MIDICTRL_VOLUME, (u8)i, (u8)seqId, ms->channel[i].volume);
            inpSetMidiCtrl(SND_MIDICTRL_PANNING, (u8)i, (u8)seqId, ms->channel[i].panning);
            inpSetMidiCtrl(SND_MIDICTRL_REVERB, (u8)i, (u8)seqId, ms->channel[i].reverb);
            inpSetMidiCtrl(SND_MIDICTRL_CHORUS, (u8)i, (u8)seqId, ms->channel[i].chorus);
        }
    }
    for (i = 0; i < 16; ++i) a_prio(seqId, (u32)i)->v = 0xFFFF;
    for (i = 0; i < 16; ++i) {
        nseq->section[i].time[0].high = 0;
        nseq->section[i].time[0].low = 0;
        nseq->section[i].time[1].high = 0;
        nseq->section[i].time[1].low = 0;
        nseq->section[i].timeIndex = 0;
    }
    nseq->keyOffCheck = 0;
    if (para != 0 && (pp->flags & SND_PLAYPARA_PAUSE) != 0) StartPause(nseq);
    oldCSeq = A_CSEQV;
    A_CSEQV = n;
    InitTrackEvents();
    A_CSEQV = oldCSeq;
    return a_public_id(seqId);
}

/* SetTickDelta: tickDelta = (1/40960000)·(bpm·Δ)·((1/256)·speed); la parte baja, fmod(65536·tickDelta, 65536) y la alta, floor(tickDelta) */
static void a_tick_delta(SEQ_SECTION* section, u32 deltaTime) {
    f32 td;

    td = PPC_FMULS(lbl_8027C368.v, PPC_FMULS(PPC_FRSP((f64)section->bpm), PPC_FRSP((f64)deltaTime)));
    td = PPC_FMULS(td, PPC_FMULS(lbl_8027C36C.v, PPC_FRSP((f64)section->speed)));
    a_tdelta(section, section->timeIndex)->low = PPC_FP2U(PPC_FRSP(msl_fmod(PPC_FMULS(lbl_8027C370.v, td), lbl_8027C378.v)));
    a_tdelta(section, section->timeIndex)->high = PPC_FCTIWZ(PPC_FRSP(msl_floor(td)));
}

/* HandleMasterTrack: los cambios de tempo de la pista maestra hasta el tiempo actual (time de 32 bits frente a high, sin signo) */
static void a_master_track(u8 secIndex) {
    SEQ_SECTION* section = a_sec(A_CSEQ, secIndex);

    if (section->mTrack.base != 0) {
        while (DP(MTRACK_DATA, section->mTrack.addr)->time != 0xFFFFFFFF) {
            if (DP(MTRACK_DATA, section->mTrack.addr)->time > (u32)a_time(section, section->timeIndex)->high) break;
            if (DP(ARR, A_CSEQ->arrbase)->info & 0x40000000) {
                synthSetBpm((section->bpm = DP(MTRACK_DATA, section->mTrack.addr)->bpm) >> 10, (u8)A_CURSEQ, secIndex);
            } else {
                synthSetBpm(DP(MTRACK_DATA, section->mTrack.addr)->bpm, (u8)A_CURSEQ, secIndex);
                section->bpm = DP(MTRACK_DATA, section->mTrack.addr)->bpm << 10;
            }
            section->mTrack.addr += 8;
        }
    }
}

void StartPause(SEQ_INSTANCE* si) {
    u32 a = GADDR(si);

    if (si->prev != 0) {
        A_SI(si->prev)->next = si->next;
    } else {
        A_ACTIVE = si->next;
    }
    if (si->next != 0) A_SI(si->next)->prev = si->prev;
    if ((si->next = A_PAUSED) != 0) A_SI(A_PAUSED)->prev = a;
    si->prev = 0;
    A_PAUSED = a;
    si->state = SEQ_STATE_PAUSED;
}

void seqPause(u32 seqId) {
    SEQ_INSTANCE* si;

    seqId = seqGetPrivateId(seqId);
    if (seqId == SND_SEQ_ERROR_ID) return;
    if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
        si = a_seqi(seqId);
        if (si->state == SEQ_STATE_PLAYING) {
            StartPause(si);
            a_kill_notes(si);
            a_reset_notes(si);
        }
    } else {
        si = a_seqi(seqId & ~SND_SEQ_CROSSFADE_ID);
        if (si->state != SEQ_STATE_FREE) si->syncCrossInfo.flags |= 8;
    }
}

void seqStop(u32 seqId) {
    SEQ_INSTANCE* si;

    if ((seqId = seqGetPrivateId(seqId)) == SND_SEQ_ERROR_ID) return;
    if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
        si = a_seqi(seqId);
        switch (si->state) {
        case SEQ_STATE_PLAYING:
            if (si->prev != 0) {
                A_SI(si->prev)->next = si->next;
            } else {
                A_ACTIVE = si->next;
            }
            a_kill_notes(a_seqi(seqId));
            a_reset_notes(a_seqi(seqId));
            break;
        case SEQ_STATE_PAUSED:
            if (si->prev != 0) {
                A_SI(si->prev)->next = si->next;
            } else {
                A_PAUSED = si->next;
            }
            break;
        }
        if (si->next != 0) A_SI(si->next)->prev = si->prev;
        si->state = SEQ_STATE_FREE;
        if (A_FREE != 0) A_SI(A_FREE)->prev = GADDR(si);
        si->next = A_FREE;
        si->prev = 0;
        A_FREE = GADDR(si);
    } else {
        si = a_seqi(seqId & ~SND_SEQ_CROSSFADE_ID);
        if (si->state != SEQ_STATE_FREE) si->syncSeqIdPtr = 0;
    }
}

/* el siguiente se lee DESPUÉS de seqStop (que ya la ha pasado a la libre), como el asm */
void seqKillInstancesByGroupID(u16 sgid) {
    u32 si;

    for (si = A_ACTIVE; si != 0; si = A_SI(si)->next)
        if (A_SI(si)->groupID == sgid) seqStop(A_SI(si)->publicId);
    for (si = A_PAUSED; si != 0; si = A_SI(si)->next)
        if (A_SI(si)->groupID == sgid) seqStop(A_SI(si)->publicId);
}

/* sin comprobar el id (libs/musyx: solo un MUSY_ASSERT) */
void seqSpeed(u32 seqId, u16 speed) {
    u32 i;

    seqId = seqGetPrivateId(seqId);
    if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
        for (i = 0; i < 16; ++i) a_seqi(seqId)->section[i].speed = speed;
    } else {
        seqId &= ~SND_SEQ_CROSSFADE_ID;
        a_seqi(seqId)->syncCrossInfo.flags |= SND_CROSSFADE_SPEED;
        a_seqi(seqId)->syncCrossInfo.speed2 = speed;
    }
}

void seqContinue(u32 seqId) {
    SEQ_INSTANCE* si;
    u32 a;

    seqId = seqGetPrivateId(seqId);
    if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
        si = a_seqi(seqId);
        a = GADDR(si);
        if (si->state == SEQ_STATE_PAUSED) {
            if (si->prev != 0) {
                A_SI(si->prev)->next = si->next;
            } else {
                A_PAUSED = si->next;
            }
            if (si->next != 0) A_SI(si->next)->prev = si->prev;
            if ((si->next = A_ACTIVE) != 0) A_SI(A_ACTIVE)->prev = a;
            si->prev = 0;
            A_ACTIVE = a;
            si->state = SEQ_STATE_PLAYING;
        }
    } else {
        a_seqi(seqId & ~SND_SEQ_CROSSFADE_ID)->syncCrossInfo.flags &= ~SND_CROSSFADE_PAUSENEW;
    }
}

void seqMute(u32 seqId, u32 mask1, u32 mask2) {
    seqId = seqGetPrivateId(seqId);
    if (seqId == SND_SEQ_ERROR_ID) return;
    if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
        a_seqi(seqId)->trackMute[0] = mask1;
        a_seqi(seqId)->trackMute[1] = mask2;
    } else {
        seqId &= ~SND_SEQ_CROSSFADE_ID;
        a_seqi(seqId)->syncCrossInfo.flags |= SND_CROSSFADE_TRACKMUTE;
        a_seqi(seqId)->syncCrossInfo.trackMute2[0] = mask1;
        a_seqi(seqId)->syncCrossInfo.trackMute2[1] = mask2;
    }
}

/* un modo desconocido (4-15) no hace nada (libs/musyx: MUSY_FATAL, vacío en el DOL) */
void seqVolume(u8 volume, u16 time, u32 seqId, u8 mode) {
    u32 i, pub_id;

    pub_id = seqId;
    seqId = seqGetPrivateId(seqId);
    if (seqId == SND_SEQ_ERROR_ID) return;
    if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
        synthVolume(volume, time, a_seqi(seqId)->defVGroup, mode, pub_id);
        for (i = 0; i < 64; ++i)
            if (a_seqi(seqId)->trackVolGroup[i] != a_seqi(seqId)->defVGroup)
                synthVolume(volume, time, a_seqi(seqId)->trackVolGroup[i], SND_SEQVOL_CONTINUE, SND_SEQ_ERROR_ID);
    } else {
        seqId &= ~SND_SEQ_CROSSFADE_ID;
        switch (mode & SND_SEQVOL_MODEMASK) {
        case SND_SEQVOL_CONTINUE:
            a_seqi(seqId)->syncCrossInfo.vol2 = volume;
            break;
        case SND_SEQVOL_STOP:
            a_seqi(seqId)->syncSeqIdPtr = 0;
            break;
        case SND_SEQVOL_PAUSE:
            a_seqi(seqId)->syncCrossInfo.flags |= SND_CROSSFADE_PAUSENEW;
            a_seqi(seqId)->syncCrossInfo.vol2 = volume;
            break;
        case SND_SEQVOL_MUTE:
            a_seqi(seqId)->syncCrossInfo.flags |= SND_CROSSFADE_MUTENEW;
            a_seqi(seqId)->syncCrossInfo.vol2 = volume;
            break;
        default:
            break;
        }
    }
}

void seqCrossFade(SND_CROSSFADE* ci, gu32* new_seqId, u8 irq_call) {
    SND_PLAYPARA pp;
    SEQ_INSTANCE* si;
    u32 seqId;
    u16 time;

    seqId = seqGetPrivateId(ci->seqId1);
    if ((ci->flags & SND_CROSSFADE_SYNC) != 0) {
        si = a_seqi(seqId);
        memmove(&si->syncCrossInfo, ci, sizeof(SND_CROSSFADE));
        si->syncActive = TRUE;
        si->syncSeqIdPtr = GADDR(new_seqId);
        si->syncCrossInfo.flags &= ~SND_CROSSFADE_SYNC;
        new_seqId->v = ci->seqId1 | SND_SEQ_CROSSFADE_ID;
        return;
    }
    if (irq_call) {
        time = ci->time1 < 5 ? 5 : ci->time1;
        if ((ci->flags & SND_CROSSFADE_PAUSE) != 0) {
            seqVolume(0, time, ci->seqId1, SND_SEQVOL_PAUSE);
        } else if ((ci->flags & SND_CROSSFADE_MUTE) != 0) {
            seqVolume(0, time, ci->seqId1, SND_SEQVOL_MUTE);
        } else {
            seqVolume(0, time, ci->seqId1, SND_SEQVOL_STOP);
        }
    } else {
        if ((ci->flags & SND_CROSSFADE_PAUSE) != 0) {
            sndSeqVolume(0, ci->time1, ci->seqId1, SND_SEQVOL_PAUSE);
        } else if ((ci->flags & SND_CROSSFADE_MUTE) != 0) {
            sndSeqVolume(0, ci->time1, ci->seqId1, SND_SEQVOL_MUTE);
        } else {
            sndSeqVolume(0, ci->time1, ci->seqId1, SND_SEQVOL_STOP);
        }
    }
    if (new_seqId == NULL) return;
    if ((ci->flags & SND_CROSSFADE_CONTINUE) != 0) {
        if (seqGetPrivateId(ci->seqId2) != SND_SEQ_ERROR_ID) {
            if (irq_call) {
                seqContinue(ci->seqId2);
                seqVolume(ci->vol2, ci->time2, ci->seqId2, SND_SEQVOL_CONTINUE);
                if ((ci->flags & SND_CROSSFADE_TRACKMUTE) != 0) seqMute(ci->seqId2, ci->trackMute2[0], ci->trackMute2[1]);
                if ((ci->flags & SND_CROSSFADE_SPEED) != 0) seqSpeed(ci->seqId2, ci->speed2);
            } else {
                sndSeqContinue(ci->seqId2);
                sndSeqVolume(ci->vol2, ci->time2, ci->seqId2, SND_SEQVOL_CONTINUE);
                if ((ci->flags & SND_CROSSFADE_TRACKMUTE) != 0) sndSeqMute(ci->seqId2, ci->trackMute2[0], ci->trackMute2[1]);
                if ((ci->flags & SND_CROSSFADE_SPEED) != 0) sndSeqSpeed(ci->seqId2, ci->speed2);
            }
            new_seqId->v = ci->seqId2;
        } else {
            new_seqId->v = SND_SEQ_ERROR_ID;
        }
    } else {
        pp.flags = SND_PLAYPARA_VOLUME;
        if ((ci->flags & SND_CROSSFADE_PAUSENEW) != 0) pp.flags |= SND_PLAYPARA_PAUSE;
        if ((ci->flags & SND_CROSSFADE_SPEED) != 0) {
            pp.flags |= SND_PLAYPARA_SPEED;
            pp.speed = ci->speed2;
        }
        if ((ci->flags & SND_CROSSFADE_TRACKMUTE) != 0) {
            pp.flags |= SND_PLAYPARA_TRACKMUTE;
            pp.trackMute[0] = ci->trackMute2[0];
            pp.trackMute[1] = ci->trackMute2[1];
        }
        pp.volume.time = ci->time2;
        pp.volume.target = ci->vol2;
        pp.numFaded = 0;
        if (irq_call != 0) {
            if ((new_seqId->v = seqPlaySong(ci->gid2, ci->sid2, ci->arr2, GADDR(&pp), TRUE, ci->studio2)) != SND_SEQ_ERROR_ID &&
                (ci->flags & SND_CROSSFADE_MUTENEW) != 0)
                seqMute(new_seqId->v, 0, 0);
        } else {
            if ((new_seqId->v = sndSeqPlayEx(ci->gid2, ci->sid2, ci->arr2, GADDR(&pp), ci->studio2)) != SND_SEQ_ERROR_ID &&
                (ci->flags & SND_CROSSFADE_MUTENEW) != 0)
                sndSeqMute(new_seqId->v, 0, 0);
        }
    }
}

/* GetStreamValue (la de 1.5.4+): Δtiempo de 7 o 15 bits y Δdato de 7 o 15 bits con signo; 0x80 0x00 acaba (devuelve 0 sin escribir) */
static u32 a_stream_value(u32 stream, u16* deltaTime, SEQ_STREAM* st) {
    u8 b1, b2;
    s16 v;

    b1 = DP(gu8, stream)->v;
    b2 = DP(gu8, stream + 1)->v;
    if (b1 == 0x80 && b2 == 0) return 0;
    if ((b1 & 0x80) != 0) {
        *deltaTime = (u16)(((b1 & 0x7F) << 8) | b2);
        stream += 2;
    } else {
        *deltaTime = b1;
        stream += 1;
    }
    b1 = DP(gu8, stream)->v;
    b2 = DP(gu8, stream + 1)->v;
    if ((b1 & 0x80) != 0) {
        v = (s16)(((b1 & 0x7F) << 8) | b2);
        v = (s16)(v | ((v & 0x4000) << 1));
        st->nextDelta = v;
        stream += 2;
    } else {
        b1 = (u8)(b1 | ((b1 & 0x40) << 1));
        st->nextDelta = (s8)b1;
        stream += 1;
    }
    return stream;
}

/* InitStream */
static void a_init_stream(SEQ_STREAM* st, u32 off) {
    u16 delta;

    if (off != 0) {
        if ((st->nextAddr = a_stream_value(A_CSEQ->arrbase + off, &delta, st)) != 0) {
            st->nextTime = delta;
        } else {
            st->nextTime = 0x7FFFFFFF;
        }
    } else {
        st->nextTime = 0x7FFFFFFF;
    }
}

/* HandleStream */
static u16 a_handle_stream(SEQ_STREAM* st) {
    u16 delta;

    st->value = (u16)(st->value + st->nextDelta);
    if (st->nextAddr != 0) {
        if ((st->nextAddr = a_stream_value(st->nextAddr, &delta, st)) != 0) {
            st->nextTime += delta;
        } else {
            st->nextTime = 0x7FFFFFFF;
        }
    } else {
        st->nextTime = 0x7FFFFFFF;
    }
    return st->value;
}

/* el siguiente evento de la pista: 4 = patrón nuevo, 3 = bucle (0xFFFE), 0 = nota o control, 2 = pitch bend, 1 = modulación */
SEQ_EVENT* GenerateNextTrackEvent(u8 trackId) {
    SEQ_INSTANCE* cs = A_CSEQ;
    TRACK* track = a_trk(cs, trackId);
    CPAT* pattern = a_pat(cs, trackId);
    SEQ_EVENT* ev;
    u32 patternTime, pitchTime, modTime;

#define A_TE DP(TENTRY, track->addr)
#define A_ND DP(NOTE_DATA, pattern->addr)
    if (track->addr == 0) return NULL;
    ev = a_ev(cs, trackId);
    ev->trackId = trackId;
    ev->info.pattern.base = GADDR(pattern);
    if (pattern->addr == 0) {
    null_pattern_addr:
        if (A_TE->pattern == 0xFFFF) {
            track->addr = 0;
            return NULL;
        }
        if (A_TE->pattern == 0xFFFE) {
            if (cs->trackSectionTab == 0) {
                if (cs->section[0].loopDisable) {
                    track->addr = 0;
                    return NULL;
                }
            } else if (a_sec(cs, DP(gu8, cs->trackSectionTab + trackId)->v)->loopDisable) {
                track->addr = 0;
                return NULL;
            }
            ev->type = 3;
            ev->time = A_TE->time;
            track->addr = track->base + (u32)DP(gu16, track->addr + 10)->v * (u32)sizeof(TENTRY);
            return ev;
        }
        ev->type = 4;
        ev->time = A_TE->time;
        ev->info.trackAddr = track->addr;
        track->addr += (u32)sizeof(TENTRY);
        return ev;
    }
    pitchTime = pattern->pitchBend.nextTime;
    modTime = pattern->modulation.nextTime;
loop:
    patternTime = A_ND->time + pattern->lTime;
    if (patternTime >= pitchTime) goto use_pitch_time;
    if (patternTime >= modTime) goto use_mod_time;
    if (A_ND->key == 0xFF && A_ND->velocity == 0xFF) {
        pattern->addr = 0;
        goto null_pattern_addr;
    }
    ev->info.trackAddr = pattern->addr;
    pattern->lTime = patternTime;
    if ((A_ND->key & 0x80) != 0) {
        pattern->addr += 4;
        goto use_pattern_time;
    }
    if ((A_ND->key | A_ND->velocity) == 0) {
        pattern->addr += 4;
        goto loop;
    }
    pattern->addr += (u32)sizeof(NOTE_DATA);
use_pattern_time:
    ev->type = 0;
    ev->time = patternTime + pattern->baseTime;
    return ev;
use_pitch_time:
    if (pitchTime < modTime) {
        ev->time = pitchTime + pattern->baseTime;
        ev->type = 2;
        return ev;
    }
use_mod_time:
    ev->time = modTime + pattern->baseTime;
    ev->type = 1;
    return ev;
#undef A_TE
#undef A_ND
}

/* InsertGlobalEvent: en la lista de la sección, delante del primero con time mayor (sin signo) */
static void a_insert_event(SEQ_SECTION* section, SEQ_EVENT* event) {
    u32 el, last_el = 0, e = GADDR(event);

    for (el = section->globalEventRoot; el != 0; last_el = el, el = A_EVP(el)->next) {
        if (A_EVP(el)->time > event->time) {
            event->next = el;
            event->prev = last_el;
            if (last_el != 0) {
                A_EVP(last_el)->next = e;
            } else {
                section->globalEventRoot = e;
            }
            A_EVP(el)->prev = e;
            return;
        }
    }
    event->prev = last_el;
    if (last_el != 0) {
        A_EVP(last_el)->next = e;
    } else {
        section->globalEventRoot = e;
    }
    event->next = 0;
}

SEQ_EVENT* HandleEvent(SEQ_EVENT* event, u8 secIndex, gu32* loopFlag) {
    SEQ_INSTANCE* cs = A_CSEQ;
    CPAT* pa;
    NOTE_DATA* pe;
    TENTRY* tEntry;
    CPAT* pattern;
    PRG_STATE* ps;
    s32 velocity, key;
    u32 pptr, note;
    u16 macId;
    u8 midi;

    switch (event->type) {
    case 4:
        tEntry = DP(TENTRY, event->info.trackAddr);
        pattern = a_pat(cs, event->trackId);
        pptr = cs->arrbase + DP(gu32, cs->arrbase + DP(ARR, cs->arrbase)->pTab + (u32)tEntry->pattern * 4u)->v;
        pattern->addr = pptr + (u32)offsetof(SEQ_PATTERN, noteData);
        pattern->lTime = 0;
        pattern->baseTime = tEntry->time;
        pattern->patternInfo = GADDR(tEntry);
        a_init_stream(&pattern->pitchBend, DP(SEQ_PATTERN, pptr)->pitchBend);
        pattern->pitchBend.value = 0x2000;
        a_init_stream(&pattern->modulation, DP(SEQ_PATTERN, pptr)->modulation);
        pattern->modulation.value = 0;
        pattern->midi = DP(gu8, A_CSEQ->arrbase + DP(ARR, A_CSEQ->arrbase)->tmTab + event->trackId)->v;
        if (tEntry->prgChange != 0xFF) a_prg_change(A_CSEQ, tEntry->prgChange, pattern->midi);
        if (tEntry->velocity != 0xFF) inpSetMidiCtrl(SND_MIDICTRL_VOLUME, pattern->midi, (u8)A_CURSEQ, tEntry->velocity);
        break;

    case 0:
        pe = DP(NOTE_DATA, event->info.pattern.addr);
        pa = DP(CPAT, event->info.pattern.base);
        key = pe->key;
        velocity = pe->velocity;
        midi = pa->midi;
        if ((key & 0x80) != 0) {
            switch (velocity) {
            case 0:
                a_prg_change(cs, (u8)(key & 0x7F), midi);
                break;
            case 1:
                inpSetMidiCtrl(0x82, midi, (u8)A_CURSEQ, (u8)(key & 0x7F));
                break;
            default:
                if ((velocity & 0x80) != 0x80) break;
                switch (velocity & 0x7F) {
                case 0x68:
                    if (A_CSEQ->syncActive) {
                        seqCrossFade(&A_CSEQ->syncCrossInfo, DP(gu32, A_CSEQ->syncSeqIdPtr), TRUE);
                        A_CSEQ->syncActive = FALSE;
                    }
                    break;
                case 0x69:
                    a_prio(A_CURSEQ, midi)->v = (u16)(key & 0x7F);
                    break;
                case 0x6A:
                    a_prio(A_CURSEQ, midi)->v = (u16)((key & 0x7F) + 0x80);
                    break;
                case 0x79:
                    inpResetMidiCtrl(midi, (u8)A_CURSEQ, FALSE);
                    break;
                case 0x7B:
                    a_keyoff_notes();
                    break;
                default:
                    inpSetMidiCtrl((u8)(velocity & 0x7F), midi, (u8)A_CURSEQ, (u8)(key & 0x7F));
                    break;
                }
            }
            break;
        }
        if ((a_u32(cs, (u32)offsetof(SEQ_INSTANCE, trackMute) + (u32)(event->trackId / 32) * 4u)->v & (1u << (event->trackId & 0x1F))) != 0) {
            if ((macId = a_prg(cs, midi)->macId) != 0xFFFF) {
                key += DP(TENTRY, pa->patternInfo)->transpose;
                key = key < 0 ? 0 : key > 0x7F ? 0x7F : key;
                velocity += DP(TENTRY, pa->patternInfo)->velocityAdd;
                velocity = velocity < 0 ? 0 : velocity > 0x7F ? 0x7F : velocity;
                if ((note = a_alloc_note(event->time + pe->length, secIndex)) != 0) {
                    ps = a_prg(A_CSEQ, midi);
                    if ((A_NOTE(note)->id = synthStartSound(
                             macId, ps->priority, ps->maxVoices,
                             A_CSEQ->groupID | ((u32)ps->program << 16) | ((u32)(midi == 9 ? 1 : 0) << 24), (u8)key, (u8)velocity, 64,
                             midi, (u8)A_CURSEQ, secIndex, 0, event->trackId, a_tvg(A_CSEQ, event->trackId),
                             lbl_80277ACC.v ? -1 : 0, A_CSEQ->defStudio,
                             DP(synthITDInfo, GADDR(synthITDDefault) + A_CSEQ->defStudio * 2u)->music)) == SND_ID_ERROR)
                        a_free_note(note);
                }
            }
        }
        break;

    case 2:
        pa = DP(CPAT, event->info.pattern.base);
        inpSetMidiCtrl14(SND_MIDICTRL_PITCHBEND, pa->midi, (u8)A_CURSEQ, a_handle_stream(&pa->pitchBend));
        break;

    case 1:
        pa = DP(CPAT, event->info.pattern.base);
        inpSetMidiCtrl14(SND_MIDICTRL_MODULATION, pa->midi, (u8)A_CURSEQ, a_handle_stream(&pa->modulation));
        break;

    case 3:
        loopFlag->v |= 1;
        return NULL;
    }
    return GenerateNextTrackEvent(event->trackId);
}

void InitTrackEvents(void) {
    u32 i;
    SEQ_EVENT* ev;

    if (A_CSEQ->trackSectionTab == 0) {
        for (i = 0; i < 64; ++i)
            if ((ev = GenerateNextTrackEvent((u8)i)) != NULL) a_insert_event(&A_CSEQ->section[0], ev);
    } else {
        for (i = 0; i < 64; ++i)
            if ((ev = GenerateNextTrackEvent((u8)i)) != NULL) a_insert_event(a_sec(A_CSEQ, DP(gu8, A_CSEQ->trackSectionTab + i)->v), ev);
    }
}

/* InitTrackEventsSection (incrustada en HandleTrackEvents): sin tabla de secciones, todas las pistas a la sección 0 */
static void a_init_events_section(u8 secIndex) {
    u32 i;
    SEQ_EVENT* ev;

    if (A_CSEQ->trackSectionTab == 0) {
        for (i = 0; i < 64; ++i)
            if ((ev = GenerateNextTrackEvent((u8)i)) != NULL) a_insert_event(&A_CSEQ->section[0], ev);
    } else {
        for (i = 0; i < 64; ++i)
            if (secIndex == DP(gu8, A_CSEQ->trackSectionTab + i)->v && (ev = GenerateNextTrackEvent((u8)i)) != NULL)
                a_insert_event(a_sec(A_CSEQ, secIndex), ev);
    }
}

/* los eventos de la sección hasta el tiempo actual (GetNextEventTime, 0 sin eventos, frente a high: sin signo); el bucle vuelve a
 * loopPoint[secIndex] en el otro timeIndex */
u32 HandleTrackEvents(u8 secIndex, u32 deltaTime) {
    SEQ_SECTION* section = a_sec(A_CSEQ, secIndex);
    SEQ_EVENT* ev;
    gu32 loopFlag;
    u32 e;

    loopFlag.v = FALSE;
    while ((section->globalEventRoot == 0 ? 0u : A_EVP(section->globalEventRoot)->time) <= (u32)a_time(section, section->timeIndex)->high) {
        e = section->globalEventRoot; /* GetGlobalEvent */
        if (e != 0 && (section->globalEventRoot = A_EVP(e)->next) != 0) A_EVP(section->globalEventRoot)->prev = 0;
        if (e == 0) {
            if (!loopFlag.v) return FALSE;
            loopFlag.v = FALSE;
            section->timeIndex ^= 1;
            a_time(section, section->timeIndex)->high = (s32)DP(gu32, A_CSEQ->arrbase + (u32)offsetof(ARR, loopPoint) + secIndex * 4u)->v;
            a_time(section, section->timeIndex)->low = a_time(section, section->timeIndex ^ 1u)->low;
            if (a_sec(A_CSEQ, secIndex)->mTrack.base != 0) { /* RewindMTrack */
                a_sec(A_CSEQ, secIndex)->mTrack.addr = a_sec(A_CSEQ, secIndex)->mTrack.base;
                a_master_track(secIndex);
                a_tick_delta(a_sec(A_CSEQ, secIndex), deltaTime);
            }
            section->loopCnt += 1;
            a_init_events_section(secIndex);
            continue;
        }
        if ((ev = HandleEvent(A_EVP(e), secIndex, &loopFlag)) != NULL) a_insert_event(section, ev);
    }
    return TRUE;
}

/* el tiempo de la sección avanza tickDelta (16.16) en sus dos índices */
static void a_advance(SEQ_SECTION* sec) {
    u32 j, x;

    for (j = 0; j < 2; ++j) {
        x = sec->time[j].low + sec->tickDelta[j].low;
        sec->time[j].low = x & 0xFFFF;
        x >>= 16;
        sec->time[j].high += (s32)(x + (u32)sec->tickDelta[j].high);
    }
}

void seqHandle(u32 deltaTime) {
    u32 i, eventsActive, notesActive, s, nextSi;
    SEQ_INSTANCE* si;

    if (deltaTime == 0) return;
    s = A_ACTIVE;
    while (s != 0) {
        si = A_SI(s);
        nextSi = si->next;
        A_CSEQV = s;
        A_CURSEQ = si->index;
        lbl_80277ACC.v = (u8)synthIsFadeOutActive(si->defVGroup);
        if (A_CSEQ->trackSectionTab == 0) {
            a_master_track(0);
            a_tick_delta(&A_CSEQ->section[0], deltaTime);
            eventsActive = HandleTrackEvents(0, deltaTime);
            notesActive = a_handle_notes();
            a_handle_keyoff_notes();
            a_advance(&A_CSEQ->section[0]);
        } else {
            eventsActive = 0;
            for (i = 0; i < 16; ++i) {
                a_master_track((u8)i);
                a_tick_delta(&A_CSEQ->section[i], deltaTime);
                eventsActive |= HandleTrackEvents((u8)i, deltaTime);
            }
            notesActive = a_handle_notes();
            a_handle_keyoff_notes();
            for (i = 0; i < 16; ++i) a_advance(&A_CSEQ->section[i]);
        }
        if (eventsActive == 0 && notesActive == 0) {
            for (i = 0; i < 16; ++i) inpSetMidiCtrl14(0x40, (u8)i, (u8)A_CURSEQ, 0);
            if (si->prev != 0) {
                A_SI(si->prev)->next = nextSi;
            } else {
                A_ACTIVE = nextSi;
            }
            if (nextSi != 0) A_SI(nextSi)->prev = si->prev;
            a_reset_notes(si);
            si->state = SEQ_STATE_FREE;
            si->prev = 0;
            if ((si->next = A_FREE) != 0) A_SI(A_FREE)->prev = s;
            A_FREE = s;
        }
        s = nextSi;
    }
}

void seqInit(void) {
    u32 i, j;

    A_ACTIVE = 0;
    A_PAUSED = 0;
    for (i = 0; i < 8; ++i) {
        if (i == 0) {
            A_FREE = GADDR(&lbl_8024FA10[i]);
            lbl_8024FA10[i].prev = 0;
        } else {
            lbl_8024FA10[i - 1].next = GADDR(&lbl_8024FA10[i]);
            lbl_8024FA10[i].prev = GADDR(&lbl_8024FA10[i - 1]);
        }
        lbl_8024FA10[i].index = (u8)i;
        lbl_8024FA10[i].state = SEQ_STATE_FREE;
        for (j = 0; j < 16; ++j) seqMIDIPriority[i][j].v = 0xFFFF;
    }
    lbl_8024FA10[i - 1].next = 0;
    a_clear_notes();
    lbl_80277AC8.v = 0; /* InitPublicIds */
}
