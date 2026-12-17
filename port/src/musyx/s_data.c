/* RKO (18/11/26 20:16) — T8.9 (orq): esqueleto; C del port de musyx/ s_data.c (0x801F1A5C-0x801F263C). Dueño: A.
 * RKO (18/11/26 20:37) — T8.9 (A): la pila de grupos de MusyX (2.0.3, el C de libs/musyx/src/musyx/runtime/s_data.c, MIT, sobre la RAM de consola y
 * contrastado con el asm de GNT4): dataInitStack (la pila por defecto gsDefault con su trozo de ARAM), InsertData (un id de macro, curva,
 * mapa, capa o muestra: alta en las tablas de synthdata.c o baja), sndPushGroup/sndPopGroup (cargar y descargar un grupo del proyecto:
 * muestras a la ARAM, macros, curvas, mapas, capas y efectos) y seqPlaySong/sndSeqPlayEx (empezar una canción de un grupo apilado; GNT4
 * no tiene canciones). ScanIDList, ScanIDListReverse, InsertSamples, Insert…/Remove… y GetPoolAddr van en línea, como en el DOL.
 * EL INTERRUPTOR (mx_port.h): sndPushGroup y sndPopGroup son la API que llama el juego; con gos_musyx() == 0, su shim y nada más. */
#include "musyx/mx_port.h"
#include "os/sontraza.h"   /* RKO (22/11/26 20:17) — T8.18 (B): traza SV1 */
#include "musyx/mx_hw.h"
#include "musyx/mx_data.h"

/* las TU sin C en T8.9 (snd3d.c, seq.c, synthvoice.c); hwDisableIrq/hwEnableIrq: mx_dolphin.h (por mx_hw.h) */
void s3dKillEmitterByFXID(FX_TAB* fxTab, u32 num);
void seqKillInstancesByGroupID(u16 sgid);
void synthKillVoicesByMacroReferences(gu16* ref);
void synthKillVoicesBySampleReferences(gu16* ref);
u32 seqStartPlay(u32 norm, u32 drum, u32 midiSetup, u32 song, u32 para, u8 studio, u16 sgid);

/* .bss/.sbss de s_data.c en el DOL */
extern GSTACK_INST gsDefault_8026B2A0;
extern gu32 gsNextID_80277BC8;
extern GPTR(GSTACK_INST) gsCurrent_80277BCC;
extern GPTR(GSTACK_INST) gsRoot_80277BD0;
extern gu8 sndActive;   /* snd_init.c */

#define GS_CURRENT GVP(GSTACK_INST, gsCurrent_80277BCC)

void dataInitStack(u32 aramBase, u32 aramSize) {
    GSTACK_INST* inst = &gsDefault_8026B2A0;

    GV(gsRoot_80277BD0) = 0;
    inst->id = (u32)-2;
    inst->sp = 0;
    inst->aramInfo.aramBase = aramBase;
    inst->aramInfo.aramWrite = aramBase;
    inst->aramInfo.aramTop = aramBase + aramSize;
    inst->next = GV(gsRoot_80277BD0);
    DP_SET(GV(gsRoot_80277BD0), inst);
    gsNextID_80277BC8.v = 0;
    DP_SET(GV(gsCurrent_80277BCC), inst);
}

/* GetPoolAddr: el MEM_DATA con ese id en la cadena que empieza en m (hasta nextOff = 0xFFFFFFFF), o NULL */
static MEM_DATA* get_pool_addr(u16 id, MEM_DATA* m) {
    while (m->nextOff != 0xFFFFFFFFu) {
        if (m->id == id) return m;
        m = (MEM_DATA*)((u8*)m + m->nextOff);
    }
    return NULL;
}

/* dataType: 0 macro, 1 muestra, 2 mapa (id | 0x4000), 3 capa (id | 0x8000), 4 curva; otro, nada. Al insertar, los datos se buscan en el
 * .poo (data; NULL → se inserta con datos NULL). */
void InsertData_801F1A9C(u16 id, POOL_DATA* data, u8 dataType, u32 remove) {
    MEM_DATA* m;

    switch (dataType) {
    case 0:
        if (!remove) {
            m = data == NULL ? NULL : get_pool_addr(id, (MEM_DATA*)((u8*)data + data->macroOff));
            dataInsertMacro(id, m != NULL ? GADDR(m) + 8 : 0);
        } else {
            dataRemoveMacro(id);
        }
        break;
    case 2:
        id |= 0x4000;
        if (!remove) {
            m = data == NULL ? NULL : get_pool_addr(id, (MEM_DATA*)((u8*)data + data->keymapOff));
            dataInsertKeymap(id, m != NULL ? GADDR(m) + 8 : 0);
        } else {
            dataRemoveKeymap(id);
        }
        break;
    case 3:
        id |= 0x8000;
        if (!remove) {
            m = data == NULL ? NULL : get_pool_addr(id, (MEM_DATA*)((u8*)data + data->layerOff));
            if (m != NULL) dataInsertLayer(id, GADDR(m) + 0xC, m->data.layer.num);
            else dataInsertLayer(id, 0, 0);
        } else {
            dataRemoveLayer(id);
        }
        break;
    case 4:
        if (!remove) {
            m = data == NULL ? NULL : get_pool_addr(id, (MEM_DATA*)((u8*)data + data->curveOff));
            dataInsertCurve(id, m != NULL ? GADDR(m) + 8 : 0);
        } else {
            dataRemoveCurve(id);
        }
        break;
    case 1:
        if (!remove) dataAddSampleReference(id, &GS_CURRENT->aramInfo);
        else dataRemoveSampleReference(id, &GS_CURRENT->aramInfo);
        break;
    }
}

/* ScanIDList: lista de id hasta 0xFFFF; una palabra con el bit 0x8000 abre un rango (id & 0x3FFF) … la palabra siguiente. El id del
 * rango es u16 como en el DOL (un tope 0xFFFF no acabaría nunca, igual que en la consola). */
static void scan_id_list(gu16* ref, void* data, u8 dataType, u32 remove) {
    u16 id;

    while (ref->v != 0xFFFF) {
        if (ref->v & 0x8000) {
            id = ref->v & 0x3FFF;
            while (id <= ref[1].v) {
                InsertData_801F1A9C(id, (POOL_DATA*)data, dataType, remove);
                ++id;
            }
            ref += 2;
        } else {
            InsertData_801F1A9C(ref->v, (POOL_DATA*)data, dataType, remove);
            ++ref;
        }
    }
}

/* ScanIDListReverse: la misma lista de atrás adelante (los rangos, de arriba abajo con id s16) */
static void scan_id_list_reverse(gu16* refBase, void* data, u8 dataType, u32 remove) {
    s16 id;
    gu16* ref;

    if (refBase->v != 0xFFFF) {
        ref = refBase;
        while (ref->v != 0xFFFF) ref++;
        ref--;
        while (ref >= refBase) {
            if (ref != refBase) {
                if (ref[-1].v & 0x8000) {
                    id = (s16)ref->v;
                    while (id >= (s16)(ref[-1].v & 0x3FFF)) {
                        InsertData_801F1A9C((u16)id, (POOL_DATA*)data, dataType, remove);
                        id--;
                    }
                    ref -= 2;
                } else {
                    InsertData_801F1A9C(ref->v, (POOL_DATA*)data, dataType, remove);
                    ref--;
                }
            } else {
                InsertData_801F1A9C(ref->v, (POOL_DATA*)data, dataType, remove);
                ref--;
            }
        }
    }
}

#define ID_LIST(prj, off) ((gu16*)((u8*)(prj) + (off)))

/* busca gid en la cadena de GROUP_DATA del proyecto; si sndActive y la pila actual tiene sitio (< 128), lo apila y da de alta sus
 * muestras (si el directorio entra), macros, curvas, mapas, capas y, si es de efectos, su tabla. 0 si no lo apila. */
u32 sndPushGroup(void* prj_data, u16 gid, void* samples, void* sdir, void* pool) {
    GROUP_DATA* g;
    GSTACK_INST* cur;
    s16 sp;

    gos_sontraza("GP", 1, gid, 0, 0, 0);   /* RKO (22/11/26 20:17) — T8.18 (B): traza SV1 */

    if (!gos_musyx()) return mxs_sndPushGroup(prj_data, gid, samples, sdir, pool);
    if (sndActive.v && (sp = (cur = GS_CURRENT)->sp) < 128) {
        g = (GROUP_DATA*)prj_data;
        while (g->nextOff != 0xFFFFFFFFu) {
            if (g->id == gid) {
                DP_SET(cur->gs[sp].gAddr, g);
                DP_SET(GS_CURRENT->gs[GS_CURRENT->sp].prjAddr, prj_data);
                DP_SET(GS_CURRENT->gs[GS_CURRENT->sp].sdirAddr, sdir);
                /* InsertSamples */
                if (dataInsertSDir((SDIR_DATA*)sdir, hwTransAddr(GADDR(samples))))
                    scan_id_list(ID_LIST(prj_data, g->sampleOff), sdir, 1, 0);
                scan_id_list(ID_LIST(prj_data, g->macroOff), pool, 0, 0);
                scan_id_list(ID_LIST(prj_data, g->curveOff), pool, 4, 0);
                scan_id_list(ID_LIST(prj_data, g->keymapOff), pool, 2, 0);
                scan_id_list(ID_LIST(prj_data, g->layerOff), pool, 3, 0);
                if (g->type == 1) {
                    FX_DATA* fd = (FX_DATA*)((u8*)prj_data + g->data.song.normpageOff);
                    dataInsertFX(gid, fd->fx, fd->num);
                }
                hwSyncSampleMem();
                ++GS_CURRENT->sp;
                return 1;
            }
            g = (GROUP_DATA*)((u8*)prj_data + g->nextOff);
        }
    }
    return 0;
}

/* desapila el último grupo (sin comprobar que haya: con la pila vacía lee gs[-1], como el asm), mata sus emisores 3D (efectos) o sus
 * secuencias y las voces que usan sus macros y muestras, y da de baja todos sus datos. Devuelve siempre 1. */
u32 sndPopGroup(void) {
    GSTACK_INST* cur;
    GROUP_DATA* g;
    SDIR_DATA* sdir;
    u8* prj;

    if (!gos_musyx()) return mxs_sndPopGroup();
    cur = GS_CURRENT;
    --cur->sp;
    g = DP(GROUP_DATA, cur->gs[cur->sp].gAddr);
    prj = DP(u8, cur->gs[cur->sp].prjAddr);
    sdir = DP(SDIR_DATA, cur->gs[cur->sp].sdirAddr);
    hwDisableIrq();
    if (g->type == 1) {
        FX_DATA* fd = (FX_DATA*)(prj + g->data.song.normpageOff);
        s3dKillEmitterByFXID(fd->fx, fd->num);
    } else {
        seqKillInstancesByGroupID(g->id);
    }
    synthKillVoicesByMacroReferences(ID_LIST(prj, g->macroOff));
    synthKillVoicesBySampleReferences(ID_LIST(prj, g->sampleOff));
    hwEnableIrq();
    scan_id_list_reverse(ID_LIST(prj, g->sampleOff), NULL, 1, 1);
    dataRemoveSDir(sdir);
    scan_id_list(ID_LIST(prj, g->macroOff), NULL, 0, 1);
    scan_id_list(ID_LIST(prj, g->curveOff), NULL, 4, 1);
    scan_id_list(ID_LIST(prj, g->keymapOff), NULL, 2, 1);
    scan_id_list(ID_LIST(prj, g->layerOff), NULL, 3, 1);
    if (g->type == 1) dataRemoveFX(g->id);
    return 1;
}

/* ---- canciones (GNT4 no tiene grupos de canción: sin llamadas en el juego) ----
 * El primer grupo sgid de cualquier pila (de gsRoot en adelante): si es de canción (tipo 0), busca sid en su MIDISETUP (0x54 B, hasta
 * songId 0xFFFF) y empieza la canción (con las interrupciones cortadas salvo irq_call); si no, 0xFFFFFFFF. */
static u32 play_song(u16 sgid, u16 sid, u32 arrfile, u32 para, u8 irq_call, u8 studio) {
    GSTACK_INST* gsi;
    s32 i;

    for (gsi = GVP(GSTACK_INST, gsRoot_80277BD0); gsi != NULL; gsi = DP(GSTACK_INST, gsi->next)) {
        for (i = 0; i < gsi->sp; ++i) {
            GROUP_DATA* g = DP(GROUP_DATA, gsi->gs[i].gAddr);
            u32 prj, norm, drum, ms;
            u32 seqId;

            if (g->id != sgid) continue;
            if (g->type != 0) return 0xFFFFFFFFu;
            prj = gsi->gs[i].prjAddr;
            norm = prj + g->data.song.normpageOff;
            drum = prj + g->data.song.drumpageOff;
            for (ms = prj + g->data.song.midiSetupOff; DP(gu16, ms)->v != 0xFFFF; ms += 0x54) {
                if (DP(gu16, ms)->v == sid) {
                    if (irq_call != 0) {
                        seqId = seqStartPlay(norm, drum, ms, arrfile, para, studio, sgid);
                    } else {
                        hwDisableIrq();
                        seqId = seqStartPlay(norm, drum, ms, arrfile, para, studio, sgid);
                        hwEnableIrq();
                    }
                    return seqId;
                }
            }
            return 0xFFFFFFFFu;
        }
    }
    return 0xFFFFFFFFu;
}

u32 seqPlaySong(u16 sgid, u16 sid, u32 arrfile, u32 para, u8 irq_call, u8 studio) {
    return play_song(sgid, sid, arrfile, para, irq_call, studio);
}

u32 sndSeqPlayEx(u16 sgid, u16 sid, u32 arrfile, u32 para, u8 studio) { return play_song(sgid, sid, arrfile, para, 0, studio); }
