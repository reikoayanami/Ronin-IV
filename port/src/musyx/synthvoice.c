/* RKO (18/11/26 23:30) — T8.10 (orq): esqueleto; C del port de musyx/synthvoice.c (0x801EEBC8-0x801F07E4). Dueño: A.
 * RKO (18/11/26 23:40) — T8.10 (A): las voces de MusyX (2.0.3, el C de libs/musyx/src/musyx/runtime/synthvoice.c, MIT, escrito sobre la RAM de
 * consola y contrastado con el asm de GNT4): los ids de voz públicos (vidList: lista ordenada por vid en vidRoot y libre en vidFree),
 * las listas de prioridad (voicePrioSortRootList de prioridades presentes, voicePrioSortVoices por prioridad), la lista de voces libres
 * (voiceList), la búsqueda y el robo de voces (voiceAllocateFind), voiceFree/voiceKill y las últimas voces arrancadas por canal MIDI.
 * Como en el DOL, voiceRemovePriority y voiceFree van incrustadas en quien las usa (voiceSetPriority; voiceKill, voiceUnblock) y
 * voiceAllocateDo en voiceAllocate. Todo el estado vive en la .bss/.sbss del DOL (las locales llevan la dirección en el nombre). Las
 * funciones no miran el interruptor (mx_port.h): con gos_musyx() == 0 nadie las llama. */
#include "musyx/mx_port.h"
#include "musyx/mx_hw.h"
#include "musyx/mx_voice.h"

/* de otras TU de MusyX */
void macMakeInactive(SYNTH_VOICE* svoice, MAC_STATE newState); /* synthmacros.c (sin C) */
void streamKill(u32 voice);                                    /* stream.c (sin C) */
extern gu32 synthVoice;                                        /* synth.c: SYNTH_VOICE* (synthInfo.voiceNum voces) */
extern SynthInfo synthInfo;
extern gu8 synthIdleWaitActive;
extern gu8 sndActive;

/* .bss/.sbss de synthvoice.c en el DOL */
extern VID_LIST vidList_80269790[128];
extern SYNTH_VOICELIST voicePrioSortVoices[64];
extern u8 voicePrioSortVoicesRoot[256];
extern SYNTH_ROOTLIST voicePrioSortRootList[256];
extern SYNTH_VOICELIST voiceList[64];
extern u8 synth_last_fxstarted_8026A690[64];
extern u8 synth_last_started_8026A6D0[8][16];
extern GPTR(VID_LIST) vidFree_80277BB0;
extern GPTR(VID_LIST) vidRoot_80277BB4;
extern gu32 vidCurrentId_80277BB8;
extern gu16 voicePrioSortRootListRoot;
extern gu8 voiceMusicRunning;
extern gu8 voiceFxRunning;
extern gu8 voiceListInsert;
extern gu8 voiceListRoot;

#define VIDS vidList_80269790
#define vidFree GVP(VID_LIST, vidFree_80277BB0)
#define vidRoot GVP(VID_LIST, vidRoot_80277BB4)
#define vidCurrentId vidCurrentId_80277BB8.v
#define rootListRoot voicePrioSortRootListRoot.v
#define musicRunning voiceMusicRunning.v
#define fxRunning voiceFxRunning.v
#define listInsert voiceListInsert.v
#define listRoot voiceListRoot.v
#define SV(i) (&DP(SYNTH_VOICE, synthVoice.v)[i])
/* las «últimas arrancadas»: el asm indexa sin tope (id & 0xFF hasta 255; midiSet y midi hasta 0xFE), como bytes desde la base */
#define LAST_FX(i) (((u8*)synth_last_fxstarted_8026A690)[i])
#define LAST(set, midi) (((u8*)synth_last_started_8026A6D0)[(set) * 16 + (midi)])

/* ---- ids de voz ---- */
void vidInit(void) {
    s32 i;
    VID_LIST* lvl;

    vidCurrentId = 0;
    vidRoot_80277BB4.v = 0;
    DP_SET(vidFree_80277BB0.v, VIDS);
    for (lvl = NULL, i = 0; i < 128; lvl = &VIDS[i], ++i) {
        DP_SET(VIDS[i].prev, lvl);
        if (lvl != NULL) DP_SET(lvl->next, &VIDS[i]);
    }
    lvl->next = 0;
}

/* incrustada (vidGetInternalId, voiceKillSound): la entrada de vid en la lista ordenada, o NULL */
static inline VID_LIST* get_vidlist(u32 vid) {
    VID_LIST* vl = vidRoot;

    while (vl != NULL) {
        if (vl->vid == vid) return vl;
        if (vl->vid > vid) break;
        vl = DP(VID_LIST, vl->next);
    }
    return NULL;
}

/* incrustada (vidMakeNew): el siguiente id libre de 0xFFFFFFFF */
static inline u32 get_newvid(void) {
    u32 vid;

    do {
        vid = vidCurrentId++;
    } while (vid == 0xFFFFFFFF);
    return vid;
}

/* incrustada (vidRemoveVoiceReferences): saca svoice->vidList (o vidMasterList, con master) de la lista ordenada, la pone al frente
 * de la libre y deja el campo a NULL; como el asm, relee el campo de la voz en cada paso */
#define VL_CAMPO (master ? svoice->vidMasterList : svoice->vidList)
static inline void vidRemove(SYNTH_VOICE* svoice, int master) {
    VID_LIST* vl = DP(VID_LIST, VL_CAMPO);

    if (vl->prev != 0) DP(VID_LIST, vl->prev)->next = vl->next;
    else vidRoot_80277BB4.v = vl->next;
    vl = DP(VID_LIST, VL_CAMPO);
    if (vl->next != 0) DP(VID_LIST, vl->next)->prev = vl->prev;
    DP(VID_LIST, VL_CAMPO)->next = vidFree_80277BB0.v;
    if (vidFree != NULL) vidFree->prev = VL_CAMPO;
    DP(VID_LIST, VL_CAMPO)->prev = 0;
    vidFree_80277BB0.v = VL_CAMPO;
    if (master) svoice->vidMasterList = 0;
    else svoice->vidList = 0;
}
#undef VL_CAMPO

void vidRemoveVoiceReferences(SYNTH_VOICE* svoice) {
    if (svoice->id == 0xFFFFFFFF) return;

    voiceResetLastStarted(svoice);
    if (svoice->parent != 0xFFFFFFFF) {
        SV(svoice->parent & 0xFF)->child = svoice->child;
        if (svoice->child != 0xFFFFFFFF) SV(svoice->child & 0xFF)->parent = svoice->parent;
        vidRemove(svoice, 0);
    } else if (svoice->child != 0xFFFFFFFF) {
        DP(VID_LIST, svoice->vidList)->root = svoice->child;
        if (svoice->vidList != svoice->vidMasterList) DP(VID_LIST, svoice->vidMasterList)->root = svoice->child;
        SV(svoice->child & 0xFF)->parent = 0xFFFFFFFF;
        SV(svoice->child & 0xFF)->vidMasterList = svoice->vidMasterList;
        if (svoice->vidList != svoice->vidMasterList) vidRemove(svoice, 0);
        svoice->vidList = 0;
        svoice->vidMasterList = 0;
    } else if (svoice->vidList != svoice->vidMasterList) {
        vidRemove(svoice, 0);
        vidRemove(svoice, 1);
    } else {
        vidRemove(svoice, 0);
        svoice->vidMasterList = 0;
    }
}

u32 vidMakeRoot(SYNTH_VOICE* svoice) {
    svoice->vidMasterList = svoice->vidList;
    return DP(VID_LIST, svoice->vidList)->vid;
}

/* un id nuevo (2.0.2: si el siguiente libre queda por debajo del que choca, vuelve a recorrer desde la raíz) en su sitio de la lista
 * ordenada, con la primera entrada libre; sin entradas libres, 0xFFFFFFFF (el id ya gastado) */
u32 vidMakeNew(SYNTH_VOICE* svoice, u32 isMaster) {
    u32 vid;
    VID_LIST* nvl;
    VID_LIST* lvl;
    VID_LIST* vl;

    vid = get_newvid();
retry:
    lvl = NULL;
    nvl = vidRoot;
    while (nvl != NULL) {
        if (nvl->vid > vid) break;
        if (nvl->vid == vid) {
            vid = get_newvid();
            if (vid < nvl->vid) goto retry;
        }
        lvl = nvl;
        nvl = DP(VID_LIST, nvl->next);
    }
    if ((vl = vidFree) == NULL) return 0xFFFFFFFF;
    vidFree_80277BB0.v = vl->next;
    if (vidFree != NULL) vidFree->prev = 0;
    if (lvl == NULL) DP_SET(vidRoot_80277BB4.v, vl);
    else DP_SET(lvl->next, vl);
    DP_SET(vl->prev, lvl);
    DP_SET(vl->next, nvl);
    if (nvl != NULL) DP_SET(nvl->prev, vl);
    vl->vid = vid;
    vl->root = svoice->id;
    if (isMaster) DP_SET(svoice->vidMasterList, vl);
    else svoice->vidMasterList = 0;
    DP_SET(svoice->vidList, vl);
    return isMaster ? vid : svoice->id;
}

u32 vidGetInternalId(u32 vid) {
    VID_LIST* vl;

    if (vid != 0xFFFFFFFF && (vl = get_vidlist(vid)) != NULL) return vl->root;
    return 0xFFFFFFFF;
}

/* el vid público de una voz interna: el de la entrada cuya cadena (root → child…) la contiene */
u32 vidGetPublicId(u32 voiceID) {
    VID_LIST* vl;
    u32 id;

    for (vl = vidRoot; vl != NULL; vl = DP(VID_LIST, vl->next))
        for (id = vl->root; id != 0xFFFFFFFF; id = SV(id & 0xFF)->child)
            if (id == voiceID) return vl->vid;
    return 0xFFFFFFFF;
}

/* ---- prioridades ---- */
/* incrustada (voiceSetPriority, voiceFree): saca la voz de la lista de su prioridad y, si era la única, la prioridad de la lista de
 * prioridades presentes */
static inline void voiceRemovePriority(SYNTH_VOICE* svoice) {
    SYNTH_VOICELIST* vps = &voicePrioSortVoices[svoice->id & 0xFF];
    SYNTH_ROOTLIST* rps;

    if (vps->user != 1) return;
    if (vps->prev != 0xFF) voicePrioSortVoices[vps->prev].next = vps->next;
    else voicePrioSortVoicesRoot[svoice->prio] = vps->next;
    if (vps->next != 0xFF) {
        voicePrioSortVoices[vps->next].prev = vps->prev;
    } else if (vps->prev == 0xFF) {
        rps = &voicePrioSortRootList[svoice->prio];
        if (rps->prev != 0xFFFF) voicePrioSortRootList[rps->prev].next = rps->next;
        else rootListRoot = rps->next;
        if (rps->next != 0xFFFF) voicePrioSortRootList[rps->next].prev = rps->prev;
    }
    vps->user = 0;
}

void voiceSetPriority(SYNTH_VOICE* svoice, u8 prio) {
    u16 li = 0; /* siempre se asigna: con prio >= la raíz, la primera vuelta no sale */
    SYNTH_VOICELIST* vps;
    u16 i;
    u32 v;

    v = (u8)svoice->id;
    vps = &voicePrioSortVoices[v];
    if (vps->user == 1) {
        if (svoice->prio == prio) return;
        voiceRemovePriority(svoice);
    }
    vps->user = 1;
    vps->prev = 0xFF;
    if ((vps->next = voicePrioSortVoicesRoot[prio]) != 0xFF) {
        voicePrioSortVoices[voicePrioSortVoicesRoot[prio]].prev = (u8)v;
    } else if (rootListRoot != 0xFFFF) {
        if (prio >= rootListRoot) {
            for (i = rootListRoot; i != 0xFFFF; i = voicePrioSortRootList[i].next) {
                if (i > prio) break;
                li = i;
            }
            voicePrioSortRootList[li].next = prio;
            voicePrioSortRootList[prio].prev = li;
            voicePrioSortRootList[prio].next = i;
            if (i != 0xFFFF) voicePrioSortRootList[i].prev = prio;
        } else {
            voicePrioSortRootList[prio].next = rootListRoot;
            voicePrioSortRootList[prio].prev = 0xFFFF;
            voicePrioSortRootList[rootListRoot].prev = prio;
            rootListRoot = prio;
        }
    } else {
        voicePrioSortRootList[prio].next = 0xFFFF;
        voicePrioSortRootList[prio].prev = 0xFFFF;
        rootListRoot = prio;
    }
    voicePrioSortVoicesRoot[prio] = (u8)v;
    svoice->prio = prio;
    hwSetPriority(svoice->id & 0xFF, ((u32)prio << 24) | (svoice->age >> 15));
}

/* ---- asignación y robo de voces ---- */
/* La voz para un sonido nuevo de prioridad «priority», o -1. Con más de maxVoices voces vivas del mismo allocId, roba la más vieja de
 * ellas (de prioridad <= priority, sin bloquear ni con el bit 1 de cFlags; con el tope de música/efectos lleno, del mismo tipo); si
 * no, una libre (voiceListRoot) o, si no hay, la más vieja robable de prioridad <= priority. Con synthIdleWaitActive, -1. */
s32 voiceAllocateFind_801EF428(u8 priority, u8 maxVoices, u32 allocId, u8 fxFlag) {
    s32 i;
    s32 num;
    s32 voice;
    u16 p;
    u32 type_alloc;

    if (synthIdleWaitActive.v != 0) return -1;
    if (fxFlag != 0) {
        type_alloc = fxRunning >= synthInfo.maxSFX && synthInfo.voiceNum > synthInfo.maxSFX;
        if (synthInfo.maxSFX <= maxVoices) goto skip_alloc;
    } else {
        type_alloc = musicRunning >= synthInfo.maxMusic && synthInfo.voiceNum > synthInfo.maxMusic;
        if (synthInfo.maxMusic <= maxVoices) goto skip_alloc;
    }
    num = 0;
    voice = -1;
    for (p = rootListRoot; p != 0xFFFF && priority >= p && voice == -1; p = voicePrioSortRootList[p].next) {
        for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
            SYNTH_VOICE* sv = SV(i);
            if (allocId != sv->allocId) continue;
            num++;
            if (sv->block == 0 && (type_alloc == 0 || fxFlag == sv->fxFlag) && (sv->cFlags & 2) == 0) {
                if (voice != -1) {
                    if (sv->age < SV(voice)->age) voice = i;
                } else {
                    voice = i;
                }
            }
        }
    }
    if (num >= maxVoices) return voice;
    for (; p != 0xFFFF && num < maxVoices; p = voicePrioSortRootList[p].next)
        for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next)
            if (allocId == SV(i)->allocId) num++;
    if (num >= maxVoices) return voice;
skip_alloc:
    if (listRoot != 0xFF && type_alloc == 0) return listRoot;
    if (priority < rootListRoot) return -1;
    voice = -1;
    for (p = rootListRoot; p != 0xFFFF && priority >= p && voice == -1; p = voicePrioSortRootList[p].next) {
        for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
            SYNTH_VOICE* sv = SV(i);
            if (sv->block == 0 && (type_alloc == 0 || fxFlag == sv->fxFlag) && (sv->cFlags & 2) == 0) {
                if (voice != -1) {
                    if (SV(voice)->age > sv->age) voice = i;
                } else {
                    voice = i;
                }
            }
        }
    }
    if (voice == -1) return -1;
    if (SV(voice)->prio <= priority) return voice;
    return -1;
}

/* voiceAllocateDo incrustada: la voz sale de la lista libre (o deja de contar en su tipo, si se roba) y cuenta en el tipo pedido.
 * Devuelve la voz de voiceAllocateFind (r3 sigue intacto en el asm; libs/musyx no tiene return). */
u32 voiceAllocate(u8 priority, u8 maxVoices, u32 allocId, u8 fxFlag) {
    s32 voice = voiceAllocateFind_801EF428(priority, maxVoices, allocId, fxFlag);
    SYNTH_VOICELIST* sfv;
    s32 i;

    if (voice != -1) {
        sfv = &voiceList[voice];
        if (sfv->user == 1) {
            i = sfv->prev;
            if (i != 0xFF) voiceList[i].next = sfv->next;
            else listRoot = sfv->next;
            i = sfv->next;
            if (i != 0xFF) voiceList[i].prev = sfv->prev;
            if (voice == listInsert) listInsert = sfv->prev;
            sfv->user = 0;
        } else if (SV(voice)->fxFlag != 0) {
            fxRunning--;
        } else {
            musicRunning--;
        }
        if (fxFlag != 0) fxRunning++;
        else musicRunning++;
    }
    return (u32)voice;
}

u32 voiceAllocatePeek(u8 priority, u8 maxVoices, u32 allocId, u8 fxFlag, gu32* currentAllocId) {
    s32 voice = voiceAllocateFind_801EF428(priority, maxVoices, allocId, fxFlag);

    if (voice == -1) return 0;
    if (voiceList[voice].user == 1) return 0;
    currentAllocId->v = SV(voice)->allocId;
    return 1;
}

/* voiceFree (incrustada también en voiceKill y voiceUnblock): macros parados, fuera de su prioridad, a la cola de la lista libre (si
 * no estaba) descontándola de su tipo, e id = 0xFFFFFFFF */
static inline void voice_free(SYNTH_VOICE* svoice) {
    u32 i;
    SYNTH_VOICELIST* sfv;

    macMakeInactive(svoice, MAC_STATE_STOPPED);
    voiceRemovePriority(svoice);
    svoice->addr = 0;
    svoice->prio = 0;
    sfv = &voiceList[(i = svoice->id & 0xFF)];
    if (sfv->user == 0) {
        sfv->user = 1;
        if (listRoot != 0xFF) {
            sfv->next = 0xFF;
            sfv->prev = listInsert;
            voiceList[listInsert].next = (u8)i;
        } else {
            sfv->next = 0xFF;
            sfv->prev = 0xFF;
            listRoot = (u8)i;
        }
        listInsert = (u8)i;
        if (svoice->fxFlag != 0) fxRunning--;
        else musicRunning--;
    }
    svoice->id = 0xFFFFFFFF;
}

void voiceFree(SYNTH_VOICE* svoice) { voice_free(svoice); }

/* voiceInitFreeList + voiceInitPrioSort: todas las voces libres en orden; ninguna prioridad. Con voiceNum = 0 el asm escribe el 0xFF
 * de «voiceList[-1].next» (un byte antes de voiceList, en voicePrioSortRootList[255]): igual aquí. */
void synthInitAllocationAids(void) {
    u32 i;

    for (i = 0; i < synthInfo.voiceNum; ++i) {
        voiceList[i].prev = (u8)(i - 1);
        voiceList[i].next = (u8)(i + 1);
        voiceList[i].user = 1;
    }
    voiceList[0].prev = 0xFF;
    *(u8*)((uintptr_t)voiceList + (uintptr_t)(synthInfo.voiceNum * 4 - 3)) = 0xFF; /* voiceList[voiceNum - 1].next */
    listRoot = 0;
    listInsert = (u8)(synthInfo.voiceNum - 1);
    for (i = 0; i < synthInfo.voiceNum; ++i) voicePrioSortVoices[i].user = 0;
    for (i = 0; i < 256; ++i) voicePrioSortVoicesRoot[i] = 0xFF;
    rootListRoot = 0xFFFF;
    fxRunning = 0;
    musicRunning = 0;
}

void voiceUnblock(u32 voice) {
    if (voice == 0xFFFFFFFF) return;
    if (hwIsActive(voice)) hwBreak((s32)voice);
    SV(voice)->id = voice;
    voice_free(SV(voice));
    SV(voice)->block = 0;
}

void voiceKill(u32 vi) {
    SYNTH_VOICE* sv = SV(vi);

    if (sv->addr != 0) {
        vidRemoveVoiceReferences(sv);
        sv->cFlags &= ~(u64)3;
        sv->age = 0;
        voice_free(sv);
    }
    if (sv->block != 0) streamKill(vi);
    hwBreak((s32)vi);
}

/* mata la cadena de voces del vid público (las que siguen siendo esa voz interna); 0 si mató alguna, -1 si no o sin sndActive */
s32 voiceKillSound(u32 voiceid) {
    s32 ret = -1;
    u32 next_voiceid;
    u32 i;

    if (sndActive.v != 0) {
        for (voiceid = vidGetInternalId(voiceid); voiceid != 0xFFFFFFFF; voiceid = next_voiceid) {
            i = voiceid & 0xFF;
            next_voiceid = SV(i)->child;
            if (voiceid == SV(i)->id) {
                voiceKill(i);
                ret = 0;
            }
        }
    }
    return ret;
}

/* tras quitar un grupo (sndPopGroup): mata las voces sin macro y no bloqueadas, y las que usan un macro (o muestra) de la lista
 * (id sueltos o rangos 0x8000|primero, último; acaba en 0xFFFF) */
void synthKillVoicesByMacroReferences(gu16* ref) {
    u32 i;
    u16 id;

    for (i = 0; i < synthInfo.voiceNum; ++i)
        if (SV(i)->addr == 0 && SV(i)->block == 0) voiceKill(i);
    while (ref[0].v != 0xFFFF) {
        if (ref[0].v & 0x8000) {
            for (id = ref[0].v & 0x3FFF; id <= ref[1].v; ++id)
                for (i = 0; i < synthInfo.voiceNum; ++i)
                    if (SV(i)->addr != 0 && id == SV(i)->macroId) voiceKill(i);
            ref += 2;
        } else {
            for (i = 0; i < synthInfo.voiceNum; ++i)
                if (SV(i)->addr != 0 && ref[0].v == SV(i)->macroId) voiceKill(i);
            ref++;
        }
    }
}

void synthKillVoicesBySampleReferences(gu16* ref) {
    u32 i;
    u16 id;

    for (i = 0; i < synthInfo.voiceNum; ++i)
        if (SV(i)->addr == 0 && SV(i)->block == 0) voiceKill(i);
    while (ref[0].v != 0xFFFF) {
        if (ref[0].v & 0x8000) {
            for (id = ref[0].v & 0x3FFF; id <= ref[1].v; ++id)
                for (i = 0; i < synthInfo.voiceNum; ++i)
                    if (SV(i)->addr != 0 && id == SV(i)->sampleId) voiceKill(i);
            ref += 2;
        } else {
            for (i = 0; i < synthInfo.voiceNum; ++i)
                if (SV(i)->addr != 0 && ref[0].v == SV(i)->sampleId) voiceKill(i);
            ref++;
        }
    }
}

/* ---- la última voz arrancada por canal (midiSet, midi) o, en los efectos (midiSet 0xFF), por voz ---- */
u32 voiceIsLastStarted(SYNTH_VOICE* svoice) {
    u32 i;

    if (svoice->id != 0xFFFFFFFF && svoice->midi != 0xFF) {
        i = svoice->id & 0xFF;
        if (svoice->midiSet == 0xFF) {
            if (LAST_FX(i) == i) return 1;
        } else if (LAST(svoice->midiSet, svoice->midi) == i) {
            return 1;
        }
    }
    return 0;
}

void voiceSetLastStarted(SYNTH_VOICE* svoice) {
    u32 i;

    if (svoice->id != 0xFFFFFFFF && svoice->midi != 0xFF) {
        i = svoice->id & 0xFF;
        if (svoice->midiSet == 0xFF) LAST_FX(i) = (u8)i;
        else LAST(svoice->midiSet, svoice->midi) = (u8)i;
    }
}

void voiceResetLastStarted(SYNTH_VOICE* svoice) {
    u32 i;

    if (svoice->id != 0xFFFFFFFF && svoice->midi != 0xFF) {
        i = svoice->id & 0xFF;
        if (svoice->midiSet == 0xFF) {
            if (LAST_FX(i) == i) LAST_FX(i) = 0xFF;
        } else if (i == LAST(svoice->midiSet, svoice->midi)) {
            LAST(svoice->midiSet, svoice->midi) = 0xFF;
        }
    }
}

void voiceInitLastStarted(void) {
    u32 i, j;

    for (i = 0; i < 8; ++i)
        for (j = 0; j < 16; ++j) synth_last_started_8026A6D0[i][j] = 0xFF;
    for (j = 0; j < 64; ++j) synth_last_fxstarted_8026A690[j] = 0xFF;
}
