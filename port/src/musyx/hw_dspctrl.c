/* RKO (19/11/26 10:01) — T8.13 (orq): esqueleto; C del port de musyx/hw_dspctrl.c (0x801F263C-0x801F5BCC), el control de la DSP de MusyX: los estudios,
 * las voces de la DSP (dspVoice) y la lista de órdenes que la DSP ejecuta en cada frame. Dueños: A (salBuildCommandList, su bloque) y B (el
 * resto, su bloque). Cada uno edita SOLO su bloque y solo con Edit. */
#include "musyx/mx_port.h"

/* ==== T8.13 (B): estudios, voces de la DSP, depop, orden de voces, auxiliares ==== */
/* RKO (19/11/26 10:09) — T8.13 (B): las 13 funciones de hw_dspctrl.c que no son salBuildCommandList, desde
 * libs/musyx/src/musyx/runtime/hw_dspctrl.c (AxioDL, MIT; 2.0.3, objetivo Dolphin: la TU casa con el DOL) y comprobadas contra el asm
 * (build/G4NJDA/asm/musyx/hw_dspctrl.s) instrucción a instrucción. Lo que el asm deja sin comprobar se reproduce con aritmética de
 * direcciones (el estudio de un u8 sobre dspStudio sin tope, los índices s32 de SortVoices); las sumas que pueden desbordar, en u32
 * (el asm da la vuelta). Las órdenes de caché (DCFlushRange…) se llaman como el asm: en el port no hacen nada. */
#include <stddef.h>
#include <string.h>

#include "musyx/mx_dspctrl.h"
#include "musyx/mx_hw.h"
#include "musyx/mx_aux_hilo.h" /* RKO (03/12/26 14:44) — T9.12b-2 (B): D4 (salAuxPlan/salAuxEjecutar, la junta de salActivateStudio) */
#include "os/sontraza.h"   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */

typedef void (*MxDspAuxCallback)(u8 reason, SND_AUX_INFO* info, u32 user);
typedef u32 (*MxDspMesgCallback)(u32 mesg, u32 user);

/* dspStudio[s] con s de un u8 sin comprobar (como el asm: mulli por 0xBC sobre la base) */
static DSPstudioinfo* b_studio(u32 s) { return DP(DSPstudioinfo, GADDR(dspStudio) + s * (u32)sizeof(DSPstudioinfo)); }
/* dspVoice[i] */
static DSPvoice* b_voice(u32 i) { return DP(DSPvoice, dspVoice.v + i * (u32)sizeof(DSPvoice)); }
/* voices[i] de SortVoices (índice s32 sin comprobar) */
static gu32* b_vslot(gu32* voices, s32 i) { return DP(gu32, GADDR(voices) + (u32)i * 4u); }

/* el control de la DSP (desde hwInit): la lista de órdenes (0x800 B), el surround (0x280 B, a cero), las voces de la DSP (dspVoice,
 * con salMalloc; lo demás con salMallocPhysical) con su _PB (0xC4 B), su parche (0x80 B) y su trozo de 0x40 B del búfer ITD, los
 * estudios (_SPB de 0x36 B y 0x3C00 B para main[2], auxA[3] y auxB[3], de 0x780 B cada uno), el estudio 0 activo (DPL2 si
 * defaultStudioDPL2) y el historial HRTF. 0 si falla una reserva (sin deshacer nada; las de _PB y parche no se comprueban, como el
 * asm), 1 si todo va bien. */
u32 salInitDspCtrl(u8 numVoices, u8 numStudios, u32 defaultStudioDPL2) {
    u32 i, itdPtr;
    DSPvoice* d;
    _PB* pb;
    DSPstudioinfo* sp;

    salNumVoices.v = numVoices;
    salMaxStudioNum.v = numStudios;
    dspARAMZeroBuffer_80277BD8.v = aramGetZeroBuffer();
    if ((dspCmdList.v = GADDR(salMallocPhysical(0x800))) == 0) return 0;
    if ((dspSurround.v = GADDR(salMallocPhysical(0x280))) == 0) return 0;
    memset(DP(void, dspSurround.v), 0, 0x280);
    DCFlushRange(DP(void, dspSurround.v), 0x280);
    if ((dspVoice.v = GADDR(salMalloc((u32)salNumVoices.v * (u32)sizeof(DSPvoice)))) == 0) return 0;
    if ((dspITDBuffer.v = GADDR(salMallocPhysical((u32)salNumVoices.v << 6))) == 0) return 0;
    DCInvalidateRange(DP(void, dspITDBuffer.v), (u32)salNumVoices.v << 6);
    itdPtr = dspITDBuffer.v;
    for (i = 0; i < salNumVoices.v; ++i) {
        d = b_voice(i);
        d->state = 0;   /* DSP_VOICE_STATE_INACTIVE */
        d->postBreak = 0;
        d->startupBreak = 0;
        d->lastUpdate.pitch = 0xFF;
        d->lastUpdate.vol = 0xFF;
        d->lastUpdate.volA = 0xFF;
        d->lastUpdate.volB = 0xFF;
        d->pb = GADDR(salMallocPhysical(sizeof(_PB)));
        memset(DP(void, b_voice(i)->pb), 0, sizeof(_PB));
        b_voice(i)->patchData = GADDR(salMallocPhysical(0x80));
        d = b_voice(i);
        pb = DP(_PB, d->pb);
        pb->currHi = (u16)(d->pb >> 16);
        pb->currLo = (u16)d->pb;
        pb->update.dataHi = (u16)(d->patchData >> 16);
        pb->update.dataLo = (u16)d->patchData;
        pb->itd.bufferHi = (u16)(itdPtr >> 16);
        pb->itd.bufferLo = (u16)itdPtr;
        d->itdBuffer = itdPtr;
        itdPtr += 0x40;
        d->virtualSampleID = 0xFFFFFFFF;
        DCStoreRangeNoSync(DP(void, d->pb), sizeof(_PB));
        d = b_voice(i);
        d->changed[0] = 0;
        d->changed[1] = 0;
        d->changed[2] = 0;
        d->changed[3] = 0;
        d->changed[4] = 0;
    }
    for (i = 0; i < salMaxStudioNum.v; ++i) {
        sp = b_studio(i);
        sp->state = 0;   /* DSP_STUDIO_STATE_INACTIVE */
        if ((sp->spb = GADDR(salMallocPhysical(sizeof(_SPB)))) == 0) return 0;
        if ((sp->main[0] = GADDR(salMallocPhysical(0x3C00))) == 0) return 0;
        memset(DP(void, sp->main[0]), 0, 0x3C00);
        DCFlushRangeNoSync(DP(void, sp->main[0]), 0x3C00);
        sp->main[1] = sp->main[0] + 0x780;
        sp->auxA[0] = sp->main[1] + 0x780;
        sp->auxA[1] = sp->auxA[0] + 0x780;
        sp->auxA[2] = sp->auxA[1] + 0x780;
        sp->auxB[0] = sp->auxA[2] + 0x780;
        sp->auxB[1] = sp->auxB[0] + 0x780;
        sp->auxB[2] = sp->auxB[1] + 0x780;
        memset(DP(void, sp->spb), 0, sizeof(_SPB));
        sp->hostDPopSum.s = 0;
        sp->hostDPopSum.r = 0;
        sp->hostDPopSum.l = 0;
        sp->hostDPopSum.sA = 0;
        sp->hostDPopSum.rA = 0;
        sp->hostDPopSum.lA = 0;
        sp->hostDPopSum.sB = 0;
        sp->hostDPopSum.rB = 0;
        sp->hostDPopSum.lB = 0;
        DCFlushRangeNoSync(DP(void, sp->spb), sizeof(_SPB));
    }
    salActivateStudio(0, 1, defaultStudioDPL2 != 0 ? 1u : 0u);   /* SND_STUDIO_TYPE_DPL2 : SND_STUDIO_TYPE_STD */
    if ((dspHrtfHistoryBuffer.v = GADDR(salMallocPhysical(0x100))) == 0) return 0;
    salInitHRTFBuffer();
    return 1;
}

void salInitHRTFBuffer(void) {
    memset(DP(void, dspHrtfHistoryBuffer.v), 0, 0x100);
    DCFlushRangeNoSync(DP(void, dspHrtfHistoryBuffer.v), 0x100);
}

/* activa un estudio: sus búferes main/auxA/auxB y su _SPB a cero, sumas de depop a 0, sin voces ni entradas ni callbacks auxiliares.
 * Cada campo se lee justo antes de usarlo, como el asm (los memset podrían pisar el propio estudio). */
void salActivateStudio(u8 studio, u32 isMaster, u32 type) {
    DSPstudioinfo* sp;

    mx_aux_hilo_juntar(); /* RKO (03/12/26 14:44) — T9.12b-2 (B): D4: los búferes auxiliares van a cero (con el hilo de los auxiliares, antes se junta) */
    sp = b_studio(studio);
    memset(DP(void, sp->main[0]), 0, 0x3C00);
    DCFlushRangeNoSync(DP(void, sp->main[0]), 0x3C00);
    memset(DP(void, sp->spb), 0, sizeof(_SPB));
    sp->hostDPopSum.s = 0;
    sp->hostDPopSum.r = 0;
    sp->hostDPopSum.l = 0;
    sp->hostDPopSum.sA = 0;
    sp->hostDPopSum.rA = 0;
    sp->hostDPopSum.lA = 0;
    sp->hostDPopSum.sB = 0;
    sp->hostDPopSum.rB = 0;
    sp->hostDPopSum.lB = 0;
    DCFlushRangeNoSync(DP(void, sp->spb), sizeof(_SPB));
    memset(DP(void, sp->auxA[0]), 0, 0x780);
    DCFlushRangeNoSync(DP(void, sp->auxA[0]), 0x780);
    memset(DP(void, sp->auxB[0]), 0, 0x780);
    DCFlushRangeNoSync(DP(void, sp->auxB[0]), 0x780);
    sp->voiceRoot = 0;
    sp->alienVoiceRoot = 0;
    sp->state = 1;   /* DSP_STUDIO_STATE_ACTIVE */
    sp->isMaster = (u8)isMaster;
    sp->numInputs = 0;
    sp->type = type;
    sp->auxBHandler = 0;
    sp->auxAHandler = 0;
}

/* la rampa de un volumen hacia targetVol: si la diferencia con last_vol (en s16) está en [32, 160) o (-160, -32], delta ±1 durante
 * x = |d| >> 5 subtramas (marca resetMask en resetFlags[x] si x < 5) y last_vol avanza x·32; si el destino es 0 y la diferencia
 * > -32, volumen y last_vol a 0. 1 si hay rampa. Orden de escrituras del asm (los punteros pueden coincidir). */
u32 salCheckVolErrorAndResetDelta_801F2B78(gu16* dsp_vol, gu16* dsp_delta, gu16* last_vol, u16 targetVol, gu16* resetFlags,
                                           u16 resetMask) {
    s16 d, x;
    gu16* rf;

    if (targetVol != last_vol->v) {
        d = (s16)((s16)targetVol - (s16)last_vol->v);
        if (d >= 32 && d < 160) {
            x = (s16)(d >> 5);
            if (x < 5) {
                rf = DP(gu16, GADDR(resetFlags) + (u32)x * 2u);
                rf->v |= resetMask;
            }
            dsp_delta->v = 1;
            last_vol->v = (u16)(last_vol->v + ((u32)x << 5));
            return 1;
        }
        if (d <= -32 && d > -160) {
            x = (s16)(-d >> 5);
            if (x < 5) {
                rf = DP(gu16, GADDR(resetFlags) + (u32)x * 2u);
                rf->v |= resetMask;
            }
            dsp_delta->v = 0xFFFF;
            last_vol->v = (u16)(last_vol->v - ((u32)x << 5));
            return 1;
        }
        if (targetVol == 0 && d > -32) {
            last_vol->v = 0;
            dsp_vol->v = 0;
        }
    }
    dsp_delta->v = 0;
    return 0;
}

/* delta = (vol - last_vol) / 160 en s16 (división truncada) y last_vol avanza delta·160 */
void sal_setup_dspvol_801F2C6C(gu16* dsp_delta, gu16* last_vol, u16 vol) {
    dsp_delta->v = (u16)(((s32)(s16)vol - (s32)(s16)last_vol->v) / 160);
    last_vol->v = (u16)(last_vol->v + (u32)((s32)(s16)dsp_delta->v * 160));
}

/* la posición de reproducción que el host lleva de una voz sin bucle: avanza pitch·32 en 16.16 (0x200000 sin SRC, srcSelect 2) */
void sal_update_hostplayinfo_801F2CB4(DSPvoice* dsp_vptr) {
    u32 old_lo, pitch;

    if (dsp_vptr->smp_info.loopLength != 0) return;
    if (DP(_PB, dsp_vptr->pb)->srcSelect != 2) pitch = dsp_vptr->playInfo.pitch << 5;
    else pitch = 0x200000;
    old_lo = dsp_vptr->playInfo.posLo;
    dsp_vptr->playInfo.posLo = old_lo + (pitch << 16);
    if (old_lo > dsp_vptr->playInfo.posLo) dsp_vptr->playInfo.posHi = dsp_vptr->playInfo.posHi + (pitch >> 16) + 1;
    else dsp_vptr->playInfo.posHi = dsp_vptr->playInfo.posHi + (pitch >> 16);
}

/* el desvanecimiento del depop de un canal del estudio: delta = -suma/160 con tope ±20 (0 si |suma| < 160), el arranque de la DSP es
 * la suma y la suma avanza delta·160. dspStart son los u16 Hi/Lo de _SPB (un stw en el asm). */
void DoDepopFade_801F2D28(gu16* dspStart, gs16* dspDelta, gs32* hostSum) {
    s32 h = hostSum->v;
    u32 st;

    if (h <= -160) dspDelta->v = (h <= -3200) ? 0x14 : (s16)(-h / 160);
    else if (h >= 160) dspDelta->v = (h >= 3200) ? -0x14 : (s16)(-h / 160);
    else dspDelta->v = 0;
    st = (u32)hostSum->v;
    dspStart[0].v = (u16)(st >> 16);
    dspStart[1].v = (u16)st;
    hostSum->v = (s32)((u32)hostSum->v + (u32)((s32)dspDelta->v * 160));
}

/* suma con saturación a ±0x7FFFFF (AddDpop, incrustada en el asm) */
static void b_add_dpop(gs32* sum, u16 delta) {
    s32 s = (s32)((u32)sum->v + (u32)(s32)(s16)delta);
    sum->v = s;
    s = sum->v;
    sum->v = s > 0x7FFFFF ? 0x7FFFFF : (s < -0x7FFFFF ? -0x7FFFFF : s);
}

/* una voz que se corta: sin postBreak, su _PB parado, y lo que le quedaba en cada salida del mezclador (los dpop del _PB, según los
 * bits de mixerCtrl) pasa a las sumas de depop del estudio */
void HandleDepopVoice_801F2DD4(DSPstudioinfo* stp, DSPvoice* dsp_vptr) {
    _PB* pb;

    dsp_vptr->postBreak = 0;
    DP(_PB, dsp_vptr->pb)->state = 0;   /* DSP_PB_STATE_STOPPED */
    pb = DP(_PB, dsp_vptr->pb);
    if (pb->mixerCtrl & 0x1) b_add_dpop(DP(gs32, GADDR(stp) + (u32)offsetof(DSPstudioinfo, hostDPopSum.l)), pb->dpop.aL);
    if (pb->mixerCtrl & 0x2) b_add_dpop(DP(gs32, GADDR(stp) + (u32)offsetof(DSPstudioinfo, hostDPopSum.r)), pb->dpop.aR);
    if (pb->mixerCtrl & 0x4) b_add_dpop(DP(gs32, GADDR(stp) + (u32)offsetof(DSPstudioinfo, hostDPopSum.s)), pb->dpop.aS);
    if (pb->mixerCtrl & 0x10) b_add_dpop(DP(gs32, GADDR(stp) + (u32)offsetof(DSPstudioinfo, hostDPopSum.lA)), pb->dpop.aAuxAL);
    if (pb->mixerCtrl & 0x20) b_add_dpop(DP(gs32, GADDR(stp) + (u32)offsetof(DSPstudioinfo, hostDPopSum.rA)), pb->dpop.aAuxAR);
    if (pb->mixerCtrl & 0x80) b_add_dpop(DP(gs32, GADDR(stp) + (u32)offsetof(DSPstudioinfo, hostDPopSum.sA)), pb->dpop.aAuxAS);
    if (pb->mixerCtrl & 0x200) b_add_dpop(DP(gs32, GADDR(stp) + (u32)offsetof(DSPstudioinfo, hostDPopSum.lB)), pb->dpop.aAuxBL);
    if (pb->mixerCtrl & 0x400) b_add_dpop(DP(gs32, GADDR(stp) + (u32)offsetof(DSPstudioinfo, hostDPopSum.rB)), pb->dpop.aAuxBR);
    if (pb->mixerCtrl & 0x1000) b_add_dpop(DP(gs32, GADDR(stp) + (u32)offsetof(DSPstudioinfo, hostDPopSum.sB)), pb->dpop.aAuxBS);
}

/* la partición del quicksort de SortVoices: pivote el del medio (llevado a l), los de prio menor (sin signo) a la izquierda; devuelve
 * la posición final del pivote */
static s32 b_partition(gu32* voices, s32 l, s32 r) {
    s32 mid = (s32)((u32)l + (u32)r) / 2, last = l, i;
    u32 n, tmp;

    tmp = b_vslot(voices, l)->v;
    b_vslot(voices, l)->v = b_vslot(voices, mid)->v;
    b_vslot(voices, mid)->v = tmp;
    for (i = (s32)((u32)l + 1u), n = (u32)r - (u32)l; n != 0; --n, i = (s32)((u32)i + 1u)) {
        if (DP(DSPvoice, b_vslot(voices, i)->v)->prio < DP(DSPvoice, b_vslot(voices, l)->v)->prio) {
            last = (s32)((u32)last + 1u);
            tmp = b_vslot(voices, last)->v;
            b_vslot(voices, last)->v = b_vslot(voices, i)->v;
            b_vslot(voices, i)->v = tmp;
        }
    }
    tmp = b_vslot(voices, l)->v;
    b_vslot(voices, l)->v = b_vslot(voices, last)->v;
    b_vslot(voices, last)->v = tmp;
    return last;
}

/* quicksort de las voces por prioridad (ascendente). MWCC incrusta un nivel de la recursión: las dos llamadas de cada nivel van
 * como en el asm (partición del lado izquierdo y del derecho aquí mismo, y las cuatro llamadas recursivas de debajo). */
void SortVoices_801F30E0(gu32* voices, s32 l, s32 r) {
    s32 last, l2, r2, last2;

    if (l >= r) return;
    last = b_partition(voices, l, r);
    r2 = (s32)((u32)last - 1u);
    if (l < r2) {
        last2 = b_partition(voices, l, r2);
        SortVoices_801F30E0(voices, l, (s32)((u32)last2 - 1u));
        SortVoices_801F30E0(voices, (s32)((u32)last2 + 1u), r2);
    }
    l2 = (s32)((u32)last + 1u);
    if (l2 < r) {
        last2 = b_partition(voices, l2, r);
        SortVoices_801F30E0(voices, l2, (s32)((u32)last2 - 1u));
        SortVoices_801F30E0(voices, (s32)((u32)last2 + 1u), r);
    }
}

/* un mensaje de la voz al callback de mensajes (hwSetMesgCallback; en GNT4, synthHWMessageHandler): 0 si no hay */
u32 salSynthSendMessage(DSPvoice* dsp_vptr, u32 mesg) {
    if (salMessageCallback.v == 0) return 0;
    return GFNCALL(MxDspMesgCallback, salMessageCallback.v)(mesg, dsp_vptr->mesgCallBackUserValue);
}

/* engancha la voz al principio de la lista del estudio (si ya estaba activa, primero la desengancha y marca el corte 0x20 en
 * changed[0]) y la deja arrancando (DSP_VOICE_STATE_STARTING) */
void salActivateVoice(DSPvoice* dsp_vptr, u8 studio) {
    DSPstudioinfo* sp;

    if (dsp_vptr->state != 0) {
        salDeactivateVoice(dsp_vptr);
        dsp_vptr->changed[0] |= 0x20;
    }
    sp = b_studio(studio);
    dsp_vptr->postBreak = 0;
    if ((dsp_vptr->next = sp->voiceRoot) != 0) DP(DSPvoice, dsp_vptr->next)->prev = GADDR(dsp_vptr);
    dsp_vptr->prev = 0;
    sp->voiceRoot = GADDR(dsp_vptr);
    dsp_vptr->startupBreak = 0;
    dsp_vptr->state = 1;   /* DSP_VOICE_STATE_STARTING */
    dsp_vptr->studio = studio;
}

/* la desengancha de la lista de su estudio y la deja inactiva (nada si ya lo estaba) */
void salDeactivateVoice(DSPvoice* dsp_vptr) {
    gos_sontraza("VE", 2, GADDR(dsp_vptr), dspVoice.v, 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    if (dsp_vptr->state == 0) return;
    if (dsp_vptr->prev != 0) DP(DSPvoice, dsp_vptr->prev)->next = dsp_vptr->next;
    else b_studio(dsp_vptr->studio)->voiceRoot = dsp_vptr->next;
    if (dsp_vptr->next != 0) DP(DSPvoice, dsp_vptr->next)->prev = dsp_vptr->prev;
    dsp_vptr->state = 0;
}

/* en cada tic (snd_handle_irq): para cada estudio activo, los callbacks auxiliares del juego con el búfer auxiliar de hace dos tramas
 * ((salAuxFrame + 2) % 3; izquierda, derecha y surround de 0xA0 s32 cada uno): auxA siempre que haya, auxB solo en estudios STD
 * (tipo 0). En GNT4, studio 0 con sndAuxCallbackReverbHI y sndAuxCallbackDelay (code_800cf300.c). info vive en la pila de consola
 * (corrutina, coro.h), como el r1+8 del asm. */
void salHandleAuxProcessing(void) {
    u8 st;
    u32 work;
    DSPstudioinfo* sp;
    SND_AUX_INFO info;

    for (st = 0; st < salMaxStudioNum.v; ++st) {
        sp = b_studio(st);
        if (sp->state != 1) continue;
        if (sp->auxAHandler != 0) {
            work = sp->auxA[(s32)(salAuxFrame.v + 2) % 3];
            info.data.bufferUpdate.left = work;
            info.data.bufferUpdate.right = work + 0x280;
            info.data.bufferUpdate.surround = work + 0x500;
            GFNCALL(MxDspAuxCallback, sp->auxAHandler)(0, &info, sp->auxAUser);   /* SND_AUX_REASON_BUFFERUPDATE */
            DCFlushRangeNoSync(DP(void, work), 0x780);
        }
        if (sp->type == 0 && sp->auxBHandler != 0) {
            work = sp->auxB[(s32)(salAuxFrame.v + 2) % 3];
            info.data.bufferUpdate.left = work;
            info.data.bufferUpdate.right = work + 0x280;
            info.data.bufferUpdate.surround = work + 0x500;
            GFNCALL(MxDspAuxCallback, sp->auxBHandler)(0, &info, sp->auxBUser);
            DCFlushRangeNoSync(DP(void, work), 0x780);
        }
    }
}

/* RKO (03/12/26 14:44) — T9.12b-2 (B): D4, salHandleAuxProcessing en dos mitades para el hilo de los auxiliares (musyx/mx_aux_hilo.h; aux_hilo.c).
 * salAuxPlan, en el hilo del juego y en el tic: las MISMAS condiciones y lecturas que salHandleAuxProcessing (estudio activo, auxA con callback; auxB
 * con callback solo en STD), con el salAuxFrame de ese tic, y el callback ya resuelto con GFNCALL; salAuxEjecutar, en el hilo «scon4-aux»: las
 * llamadas en orden, cada una con su info (aquí en la pila del hilo; los callbacks de MusyX solo la leen por el puntero del host) y su
 * DCFlushRangeNoSync. Diferencia con salHandleAuxProcessing: el plan lee todos los estudios antes del primer callback; ningún callback de GNT4
 * (sndAuxCallbackReverbHI, sndAuxCallbackDelay) toca dspStudio. salHandleAuxProcessing sigue tal cual (apagado y ppcdiff). */
u32 salAuxPlan(MxAuxLlamada* l, u32 max, u8 aux_frame) {
    u8 st;
    u32 n = 0;
    DSPstudioinfo* sp;

    for (st = 0; st < salMaxStudioNum.v; ++st) {
        sp = b_studio(st);
        if (sp->state != 1) continue;
        if (sp->auxAHandler != 0 && n < max) {
            l[n].fn = (MxAuxCallback)GFNCALL(MxDspAuxCallback, sp->auxAHandler);
            l[n].work = sp->auxA[(s32)(aux_frame + 2) % 3];
            l[n++].user = sp->auxAUser;
        }
        if (sp->type == 0 && sp->auxBHandler != 0 && n < max) {
            l[n].fn = (MxAuxCallback)GFNCALL(MxDspAuxCallback, sp->auxBHandler);
            l[n].work = sp->auxB[(s32)(aux_frame + 2) % 3];
            l[n++].user = sp->auxBUser;
        }
    }
    return n;
}

void salAuxEjecutar(const MxAuxLlamada* l, u32 n) {
    SND_AUX_INFO info;
    u32 i, work;

    for (i = 0; i < n; i++) {
        work = l[i].work;
        info.data.bufferUpdate.left = work;
        info.data.bufferUpdate.right = work + 0x280;
        info.data.bufferUpdate.surround = work + 0x500;
        ((MxDspAuxCallback)l[i].fn)(0, &info, l[i].user);   /* SND_AUX_REASON_BUFFERUPDATE */
        DCFlushRangeNoSync(DP(void, work), 0x780);
    }
}

/* ==== T8.13 (A): salBuildCommandList ==== */
/* RKO (19/11/26 10:12) — T8.13 (A): salBuildCommandList (0x801F3338, 0x25F8 B), desde libs/musyx/src/musyx/runtime/hw_dspctrl.c (AxioDL,
 * MIT; 2.0.3, objetivo Dolphin: la TU casa con el DOL) y comprobada contra el asm (build/G4NJDA/asm/musyx/hw_dspctrl.s). Cada bloque de
 * 5 ms escribe en dspCmdList la lista de órdenes que ejecuta la DSP: por estudio activo SETUP (su _SPB), las entradas de otros estudios
 * (DL_AND_VOL_MIX), PB_ADDR del primer _PB de la cadena de voces (ordenadas por prioridad) y PROCESS, los auxiliares (MIX_AUXA/B, o
 * MIX_AUXB_LR en DPL2) y UPLOAD_LRS; después SET_OPPOSITE_LR, MIX_AUXB_NOWRITE de los maestros, el compresor y OUTPUT/END. La lista va en
 * trozos de 0xC0 u16 encadenados con MORE (cada trozo apunta el tamaño del siguiente en el anterior: dspCmdLastLoad[3]). Por voz: la
 * arrancada prepara su _PB entero (dirección y bucle según el tipo de muestra, ADPCM, SRC, filtro, volúmenes y mixerCtrl); la que ya
 * suena, las rampas de volumen (sal_setup_dspvol / salCheckVolErrorAndResetDelta), ITD, SRC, filtro; las dos, la envolvente y el parche
 * de las subtramas 1-4 (patchData: tono, ADSR, puestas a cero de las rampas por pbOffsets). Si los ciclos estimados de la DSP pasan de
 * __OSBusClock/400, mata esa voz, las que quedan del estudio y las de los estudios siguientes.
 * Como el asm: los globales dspCmd* se leen y escriben en su sitio (el trozo MORE va incrustado en cada orden: aquí, bcl_more); los
 * índices de u8 sin comprobar (estudio de una entrada, salFrame, salAuxFrame, mix_start = singleOffset, mixerCtrl en
 * dspMixerCyclesMain, ratioHi/srcSelect en dspSRCCycles, voices$341) con aritmética de direcciones; las tablas se leen de la RAM de
 * consola. Las variables que libs/musyx deja sin asignar en algún camino (un tipo de muestra desconocido: base, addr, las direcciones de
 * bucle) son de toda la función y empiezan en 0. */
#include "musyx/mx_adsr.h"

extern gu8 salFrame;
extern gu32 dspCmdLastLoad;   /* u16* */
extern gu32 dspCmdLastBase;   /* u16* */
extern gu16 dspCmdLastSize;
extern gu32 dspCmdCurBase;    /* u16* */
extern gu32 dspCmdMaxPtr;     /* u16* */
extern gu32 dspCmdPtr;        /* u16* */
extern gu16 dspCmdFirstSize;
extern gu32 dspHRTFOn;
extern gu32 dspCompressorOn;
extern gu32 gsym_8026BE98[64];               /* voices$341 (.bss local): DSPvoice* */
extern gu16 gsym_802059E0[9];                /* pbOffsets$340 = {10, 12, 24, 14, 16, 26, 18, 20, 22} */
extern gu16 dspMixerCyclesMain_802059C0[16]; /* .rodata local */
extern gu16 dspSRCCycles_80220020[9];        /* [3][3] (.data local) */
extern gu16 compressorTable[];

/* el u16 i de la orden en curso */
static gu16* bcl_c(u32 i) { return DP(gu16, dspCmdPtr.v + i * 2); }
/* MORE: cierra el trozo en curso (orden 13 con la dirección del siguiente; su tamaño redondeado a 4 va al trozo anterior —su u16 [3]
 * de MORE— o a dspCmdFirstSize) y abre el siguiente trozo de 0xC0 u16 donde acababa este */
static void bcl_more(void) {
    u16 size;

    bcl_c(0)->v = 13;
    bcl_c(1)->v = (u16)(dspCmdMaxPtr.v >> 16);
    bcl_c(2)->v = (u16)dspCmdMaxPtr.v;
    size = (u16)((dspCmdPtr.v + 8 - dspCmdCurBase.v + 3) & ~3u);
    if (dspCmdLastLoad.v != 0) {
        DP(gu16, dspCmdLastLoad.v + 6)->v = size;
        DCStoreRangeNoSync(DP(void, dspCmdLastBase.v), dspCmdLastSize.v);
    } else {
        dspCmdFirstSize.v = size;
    }
    dspCmdLastLoad.v = dspCmdPtr.v;
    dspCmdLastSize.v = size;
    dspCmdLastBase.v = dspCmdCurBase.v;
    dspCmdCurBase.v = dspCmdPtr.v = dspCmdMaxPtr.v;
    dspCmdMaxPtr.v = dspCmdPtr.v + 0x180;
}
/* sitio para n u16 más (dejando 4 para MORE), en u32 como el cmplw del asm */
static void bcl_room(u32 n) {
    if (dspCmdPtr.v + n * 2 > dspCmdMaxPtr.v - 8) bcl_more();
}
static DSPstudioinfo* bcl_studio(u32 s) { return DP(DSPstudioinfo, GADDR(dspStudio) + s * (u32)sizeof(DSPstudioinfo)); }
static gu32* bcl_vs(s32 i) { return DP(gu32, GADDR(gsym_8026BE98) + (u32)i * 4); }
/* campos u16/u32 por desplazamiento (no se toma la dirección de un campo big-endian) */
#define BCL16(p, T, f) DP(gu16, GADDR(p) + (u32)offsetof(T, f))
static gu32* bcl_changed(DSPvoice* d, u32 i) { return DP(gu32, GADDR(d) + (u32)offsetof(DSPvoice, changed) + i * 4); }
static gu32* bcl_pitch(DSPvoice* d, u32 i) { return DP(gu32, GADDR(d) + (u32)offsetof(DSPvoice, pitch) + i * 4); }
static gu16* bcl_upd(_PB* pb, u32 s) { return DP(gu16, GADDR(pb) + (u32)offsetof(_PB, update.updNum) + s * 2); }
static ADSR_VARS* bcl_adsr(DSPvoice* d) { return DP(ADSR_VARS, GADDR(d) + (u32)offsetof(DSPvoice, adsr)); }
static u32 bcl_w32(DSPstudioinfo* p, u32 off) { return DP(gu32, GADDR(p) + off)->v; }

/* las voces que quedan del estudio y las de los estudios siguientes, muertas (la DSP no daría abasto) */
static void bcl_kill_rest(u8 st, s32 v) {
    DSPvoice *d, *nx;
    DSPstudioinfo* sp;
    u8 st1;

    for (v = v - 1; v > 0; v--) {
        d = DP(DSPvoice, bcl_vs(v - 1)->v);
        if (d->state == 2) HandleDepopVoice_801F2DD4(bcl_studio(st), d);   /* DSP_VOICE_STATE_PLAYING */
        salDeactivateVoice(DP(DSPvoice, bcl_vs(v - 1)->v));
        salSynthSendMessage(DP(DSPvoice, bcl_vs(v - 1)->v), HW_MESSAGE_VOICE_KILL);
    }
    for (st1 = (u8)(st + 1); st1 < salMaxStudioNum.v; st1++) {
        sp = bcl_studio(st1);
        if (sp->state != 1) continue;
        for (d = DP(DSPvoice, sp->voiceRoot); d; d = nx) {
            nx = DP(DSPvoice, d->next);
            if (d->state == 2) HandleDepopVoice_801F2DD4(bcl_studio(st1), d);
            salDeactivateVoice(d);
            salSynthSendMessage(d, HW_MESSAGE_VOICE_KILL);
        }
    }
}

/* dest: el búfer de la AI DMA (salAiGetDest), solo se apunta en OUTPUT (sin aserto: los bits tal cual, como el asm) */
void salBuildCommandList(void* dest, u32 nsDelay) {
    u8 s, mix_start = 0, st, getAuxFrame, i;
    gu16 rro[5];   /* rampResetOffsetFlags (salCheckVolErrorAndResetDelta escribe en él) */
    DSPvoice *dsp_vptr, *next_dsp_vptr;
    u32 tmp_addr = 0, addr = 0, base = 0, in, voiceNum, cyclesUsed, pptr, VoiceDone = 0, newVoice = 0, procVoiceFlag;
    u32 offset, endAddr = 0, loopAddr = 0, zeroAddr = 0, bn, bo, lnd;
    gu16 adsr_start, adsr_delta;
    u16 old_adsr_delta;
    s32 current_delta, v;
    _PB *pb, *last_pb;
    _SPB* spb;
    DSPstudioinfo* stp;
    DSPinput* inp;

    adsr_start.v = 0;
    adsr_delta.v = 0;
    dspCmdCurBase.v = dspCmdPtr.v = dspCmdList.v;
    dspCmdMaxPtr.v = dspCmdPtr.v + 0x180;
    dspCmdLastLoad.v = 0;
    if (nsDelay < 200) cyclesUsed = 10430;
    else cyclesUsed = (nsDelay - 200) * (DP(gu32, 0x800000F8u)->v / 400 / 5000) + 10430;
    if (dspHRTFOn.v != 0) cyclesUsed += 45000;
    if (dspCompressorOn.v != 0) cyclesUsed += 3000;
    rro[0].v = 0;
    for (st = 0; st < salMaxStudioNum.v; st++) {
        stp = bcl_studio(st);
        if (stp->state != 1) continue;   /* DSP_STUDIO_STATE_ACTIVE */
        for (dsp_vptr = DP(DSPvoice, stp->voiceRoot); dsp_vptr; dsp_vptr = next_dsp_vptr) {
            next_dsp_vptr = DP(DSPvoice, dsp_vptr->next);
            if (dsp_vptr->postBreak != 0 || (dsp_vptr->changed[0] & 0x20) != 0) {
                HandleDepopVoice_801F2DD4(stp, dsp_vptr);
                if (dsp_vptr->virtualSampleID != 0xFFFFFFFFu) salSynthSendMessage(dsp_vptr, HW_MESSAGE_VIRTUAL_SAMPLE_END);
                if (dsp_vptr->state != 1 || dsp_vptr->startupBreak != 0) {   /* != DSP_VOICE_STATE_STARTING */
                    salDeactivateVoice(dsp_vptr);
                    dsp_vptr->startupBreak = 0;
                }
            }
        }
        for (dsp_vptr = DP(DSPvoice, stp->alienVoiceRoot); dsp_vptr; dsp_vptr = DP(DSPvoice, dsp_vptr->nextAlien))
            HandleDepopVoice_801F2DD4(stp, dsp_vptr);
        stp->alienVoiceRoot = 0;
        bcl_room(3);
        bcl_c(0)->v = 0;   /* SETUP */
        bcl_c(1)->v = (u16)(stp->spb >> 16);
        bcl_c(2)->v = (u16)stp->spb;
        dspCmdPtr.v += 6;
        cyclesUsed += 0x2C62;
        for (in = 0; in < stp->numInputs; in++) {
            bcl_room(6);
            inp = DP(DSPinput, GADDR(stp) + (u32)offsetof(DSPstudioinfo, in) + in * (u32)sizeof(DSPinput));
            bcl_c(0)->v = 1;   /* DL_AND_VOL_MIX */
            bcl_c(1)->v = (u16)(bcl_w32(bcl_studio(inp->studio), (u32)offsetof(DSPstudioinfo, main) + (salFrame.v ^ 1u) * 4) >> 16);
            inp = DP(DSPinput, GADDR(stp) + (u32)offsetof(DSPstudioinfo, in) + in * (u32)sizeof(DSPinput));
            bcl_c(2)->v = (u16)bcl_w32(bcl_studio(inp->studio), (u32)offsetof(DSPstudioinfo, main) + (salFrame.v ^ 1u) * 4);
            bcl_c(3)->v = inp->vol;
            bcl_c(4)->v = inp->volA;
            bcl_c(5)->v = inp->volB;
            dspCmdPtr.v += 12;
            cyclesUsed += 0x294D;
        }
        last_pb = NULL;
        for (v = 0, dsp_vptr = DP(DSPvoice, stp->voiceRoot); dsp_vptr; v++, dsp_vptr = DP(DSPvoice, dsp_vptr->next))
            bcl_vs(v)->v = GADDR(dsp_vptr);
        voiceNum = (u32)v;
        SortVoices_801F30E0(gsym_8026BE98, 0, (s32)(voiceNum - 1));
        procVoiceFlag = 0;
        for (v = (s32)voiceNum; v > 0; v--) {
            dsp_vptr = DP(DSPvoice, bcl_vs(v - 1)->v);
            if (dsp_vptr->state == 0) continue;   /* DSP_VOICE_STATE_INACTIVE */
            pb = DP(_PB, dsp_vptr->pb);
            for (s = 1; s < 5; s++) rro[s].v = 0;
            if (dsp_vptr->state == 1) {   /* DSP_VOICE_STATE_STARTING */
                dsp_vptr->virtualSampleID = 0xFFFFFFFFu;
                DP(_PB, dsp_vptr->pb)->ve.currentDelta = 0x8000;
                if (adsrSetup(bcl_adsr(dsp_vptr)) != 0) {
                    salSynthSendMessage(dsp_vptr, HW_MESSAGE_SAMPLE_END);
                    salDeactivateVoice(dsp_vptr);
                    continue;
                }
                dsp_vptr->virtualSampleID = 0xFFFFFFFFu;
                switch (dsp_vptr->smp_info.compType) {
                case SAMPLE_TYPE_ADPCM_VIRTUAL:
                case SAMPLE_TYPE_PCM16_VIRTUAL:
                    dsp_vptr->vSampleInfo.loopBufferLength = 0;
                    dsp_vptr->virtualSampleID = salSynthSendMessage(dsp_vptr, HW_MESSAGE_VIRTUAL_SAMPLE_START);
                    if (dsp_vptr->vSampleInfo.loopBufferLength == 0) {
                        salSynthSendMessage(dsp_vptr, HW_MESSAGE_VOICE_KILL);
                        salDeactivateVoice(dsp_vptr);
                        continue;
                    }
                    break;
                }
                pb->src.currentAddressFrac = 0;
                pb->src.last_samples[0] = 0;
                pb->src.last_samples[1] = 0;
                pb->src.last_samples[2] = 0;
                pb->src.last_samples[3] = 0;
                if ((dsp_vptr->flags & 0x80000000u) != 0) {
                    memset(DP(void, dsp_vptr->itdBuffer), 0, 0x40);
                    DCFlushRange(DP(void, dsp_vptr->itdBuffer), 0x40);
                    pb->itd.targetShiftL = dsp_vptr->itdShiftL;
                    pb->itd.shiftL = dsp_vptr->itdShiftL;
                    pb->itd.targetShiftR = dsp_vptr->itdShiftR;
                    pb->itd.shiftR = dsp_vptr->itdShiftR;
                    pb->itd.flag = 1;
                } else {
                    pb->itd.flag = 0;
                }
                switch (dsp_vptr->smp_info.compType) {
                case SAMPLE_TYPE_ADPCM:
                case SAMPLE_TYPE_ADPCM_STREAM:
                case SAMPLE_TYPE_ADPCM_VIRTUAL: {
                    SNDADPCMinfo* ai;

                    pb->addr.format = 0;
                    pb->adpcm.gain = 0;
                    ai = DP(SNDADPCMinfo, dsp_vptr->smp_info.extraData);
                    pb->adpcm.yn2 = 0;
                    pb->adpcm.yn1 = 0;
                    pb->adpcm.pred_scale = ai->initialPS;
                    for (i = 0; i < 8; i++) {
                        pb->adpcm.a[i][0] = (u16)ai->coefTab[i][0];
                        pb->adpcm.a[i][1] = (u16)ai->coefTab[i][1];
                    }
                    base = dsp_vptr->smp_info.addr * 2;
                    addr = base + 2;
                    dsp_vptr->playInfo.posLo = 0;
                    dsp_vptr->playInfo.posHi = 0;
                    if (dsp_vptr->smp_info.compType == SAMPLE_TYPE_ADPCM_STREAM ||
                        dsp_vptr->smp_info.compType == SAMPLE_TYPE_ADPCM_VIRTUAL) {
                        pb->loopType = 1;
                    } else {
                        pb->adpcmLoop.loop_yn2 = (u16)ai->loopY0;
                        pb->adpcmLoop.loop_yn1 = (u16)ai->loopY1;
                        pb->adpcmLoop.loop_pred_scale = ai->loopPS;
                        pb->loopType = 0;
                    }
                } break;
                case SAMPLE_TYPE_ADPCM_PLUS: {
                    DSPADPCMplusInfo* ai;
                    DSPADPCMblock* blk;

                    pb->addr.format = 0;
                    pb->adpcm.gain = 0;
                    offset = (dsp_vptr->smp_info.offset + 0xD) / 14;
                    ai = DP(DSPADPCMplusInfo, dsp_vptr->smp_info.extraData);
                    blk = DP(DSPADPCMblock, GADDR(ai) + (u32)offsetof(DSPADPCMplusInfo, blk) + offset * (u32)sizeof(DSPADPCMblock));
                    pb->adpcm.yn2 = (u16)blk->Y0;
                    pb->adpcm.yn1 = (u16)blk->Y1;
                    pb->adpcm.pred_scale = blk->PS;
                    pb->adpcmLoop.loop_yn2 = (u16)ai->loopY0;
                    pb->adpcmLoop.loop_yn1 = (u16)ai->loopY1;
                    pb->adpcmLoop.loop_pred_scale = ai->loopPS;
                    for (i = 0; i < 8; i++) {
                        pb->adpcm.a[i][0] = (u16)ai->coefTab[i][0];
                        pb->adpcm.a[i][1] = (u16)ai->coefTab[i][1];
                    }
                    base = dsp_vptr->smp_info.addr * 2;
                    addr = base + offset * 16 + 2;
                    dsp_vptr->playInfo.posHi = offset * 0xE;
                    dsp_vptr->playInfo.posLo = 0;
                } break;
                case SAMPLE_TYPE_PCM8:
                    pb->addr.format = 0x19;
                    pb->adpcm.gain = 0x100;
                    for (i = 0; i < 8; i++) {
                        pb->adpcm.a[i][0] = 0;
                        pb->adpcm.a[i][1] = 0;
                    }
                    base = dsp_vptr->smp_info.addr;
                    addr = dsp_vptr->smp_info.offset + base;
                    dsp_vptr->playInfo.posHi = dsp_vptr->smp_info.offset;
                    dsp_vptr->playInfo.posLo = 0;
                    break;
                case SAMPLE_TYPE_PCM16:
                case SAMPLE_TYPE_PCM16_VIRTUAL:
                    pb->addr.format = 0xA;
                    pb->adpcm.gain = 0x800;
                    for (i = 0; i < 8; i++) {
                        pb->adpcm.a[i][0] = 0;
                        pb->adpcm.a[i][1] = 0;
                    }
                    base = dsp_vptr->smp_info.addr >> 1;
                    addr = dsp_vptr->smp_info.offset + base;
                    dsp_vptr->playInfo.posHi = dsp_vptr->smp_info.offset;
                    dsp_vptr->playInfo.posLo = 0;
                    if (dsp_vptr->smp_info.compType == SAMPLE_TYPE_PCM16_VIRTUAL) pb->loopType = 1;
                    break;
                default:
                    break;
                }
                pb->addr.currentAddressHi = (u16)(addr >> 16);
                pb->addr.currentAddressLo = (u16)addr;
                dsp_vptr->currentAddr = addr;
                if (dsp_vptr->smp_info.loopLength != 0) {
                    pb->addr.loopFlag = 1;
                    switch (dsp_vptr->smp_info.compType) {
                    case SAMPLE_TYPE_ADPCM:
                    case SAMPLE_TYPE_ADPCM_PLUS:
                    case SAMPLE_TYPE_ADPCM_STREAM:
                        bn = dsp_vptr->smp_info.loop / 14;
                        bo = dsp_vptr->smp_info.loop - bn * 0xE;
                        loopAddr = base + bn * 16 + 2 + bo;
                        endAddr = dsp_vptr->smp_info.loop + dsp_vptr->smp_info.loopLength - 1;
                        bn = endAddr / 14;
                        bo = endAddr - bn * 0xE;
                        endAddr = base + bn * 16 + 2 + bo;
                        break;
                    case SAMPLE_TYPE_ADPCM_VIRTUAL:
                        loopAddr = dsp_vptr->vSampleInfo.loopBufferAddr * 2 + 2;
                        endAddr = dsp_vptr->smp_info.loop + dsp_vptr->smp_info.loopLength - 1;
                        bn = endAddr / 14;
                        bo = endAddr - bn * 0xE;
                        endAddr = base + bn * 16 + 2 + bo;
                        dsp_vptr->vSampleInfo.inLoopBuffer = 0;
                        break;
                    case SAMPLE_TYPE_PCM16_VIRTUAL:
                        loopAddr = dsp_vptr->vSampleInfo.loopBufferAddr >> 1;
                        endAddr = dsp_vptr->smp_info.loop + dsp_vptr->smp_info.loopLength + base - 1;
                        dsp_vptr->vSampleInfo.inLoopBuffer = 0;
                        break;
                    default:   /* PCM16, PCM8 y los desconocidos */
                        loopAddr = base + dsp_vptr->smp_info.loop;
                        endAddr = base + dsp_vptr->smp_info.loop + dsp_vptr->smp_info.loopLength - 1;
                        break;
                    }
                    pb->addr.loopAddressHi = (u16)(loopAddr >> 16);
                    pb->addr.loopAddressLo = (u16)loopAddr;
                    pb->addr.endAddressHi = (u16)(endAddr >> 16);
                    pb->addr.endAddressLo = (u16)endAddr;
                    pb->streamLoopCnt = 0;
                } else {
                    pb->addr.loopFlag = 0;
                    switch (dsp_vptr->smp_info.compType) {
                    case SAMPLE_TYPE_ADPCM:
                    case SAMPLE_TYPE_ADPCM_PLUS:
                    case SAMPLE_TYPE_ADPCM_STREAM:
                    case SAMPLE_TYPE_ADPCM_VIRTUAL:
                        bn = (dsp_vptr->smp_info.length - 1) / 14;
                        bo = (dsp_vptr->smp_info.length - 1) - bn * 0xE;
                        tmp_addr = base + bn * 16 + 2 + bo;
                        zeroAddr = dspARAMZeroBuffer_80277BD8.v * 2 + 2;
                        break;
                    case SAMPLE_TYPE_PCM8:
                        tmp_addr = base + dsp_vptr->smp_info.length - 1;
                        zeroAddr = dspARAMZeroBuffer_80277BD8.v;
                        break;
                    case SAMPLE_TYPE_PCM16:
                    case SAMPLE_TYPE_PCM16_VIRTUAL:
                        tmp_addr = base + dsp_vptr->smp_info.length - 1;
                        zeroAddr = dspARAMZeroBuffer_80277BD8.v >> 1;
                        break;
                    }
                    pb->addr.loopAddressHi = (u16)(zeroAddr >> 16);
                    pb->addr.loopAddressLo = (u16)zeroAddr;
                    pb->addr.endAddressHi = (u16)(tmp_addr >> 16);
                    pb->addr.endAddressLo = (u16)tmp_addr;
                }
                pb->srcSelect = dsp_vptr->srcTypeSelect;
                pb->coefSelect = dsp_vptr->srcCoefSelect;
                pb->lpf.flag = dsp_vptr->filter.on ? 1 : 0;
                if (dsp_vptr->filter.on != 0) {
                    pb->lpf.a0 = dsp_vptr->filter.coefA;
                    pb->lpf.b0 = dsp_vptr->filter.coefB;
                    pb->lpf.yn1 = 0;
                }
                pb->state = (mix_start = dsp_vptr->singleOffset) != 0 ? 0 : 1;   /* DSP_PB_STATE_STOPPED : PLAYING */
                pb->mix.vL = dsp_vptr->lastVolL = dsp_vptr->volL;
                pb->mix.vR = dsp_vptr->lastVolR = dsp_vptr->volR;
                pb->mix.vS = dsp_vptr->lastVolS = dsp_vptr->volS;
                pb->mix.vAuxAL = dsp_vptr->lastVolLa = dsp_vptr->volLa;
                pb->mix.vAuxAR = dsp_vptr->lastVolRa = dsp_vptr->volRa;
                pb->mix.vAuxAS = dsp_vptr->lastVolSa = dsp_vptr->volSa;
                pb->mixerCtrl = 0;
                if ((pb->mix.vL | pb->mix.vR) != 0) pb->mixerCtrl |= 3;
                if ((pb->mix.vAuxAL | pb->mix.vAuxAR) != 0) pb->mixerCtrl |= 0x30;
                if (pb->mix.vAuxAS != 0) pb->mixerCtrl |= 0x80;
                pb->mix.vAuxBL = dsp_vptr->lastVolLb = dsp_vptr->volLb;
                pb->mix.vAuxBR = dsp_vptr->lastVolRb = dsp_vptr->volRb;
                pb->mix.vAuxBS = dsp_vptr->lastVolSb = dsp_vptr->volSb;
                pb->mix.vDeltaL = 0;
                pb->mix.vDeltaR = 0;
                pb->mix.vDeltaS = 0;
                pb->mix.vDeltaAuxAL = 0;
                pb->mix.vDeltaAuxAR = 0;
                pb->mix.vDeltaAuxAS = 0;
                pb->mix.vDeltaAuxBL = 0;
                pb->mix.vDeltaAuxBR = 0;
                pb->mix.vDeltaAuxBS = 0;
                if (stp->type == 0) {   /* SND_STUDIO_TYPE_STD */
                    if ((pb->mix.vAuxBL | pb->mix.vAuxBR) != 0) pb->mixerCtrl |= 0x600;
                    if (pb->mix.vS != 0) pb->mixerCtrl |= 4;
                    if (pb->mix.vAuxAS != 0) pb->mixerCtrl |= 0x80;
                    if (pb->mix.vAuxBS != 0) pb->mixerCtrl |= 0x1000;
                } else {
                    pb->mixerCtrl |= 0x4000;
                    if ((pb->mix.vAuxBL | pb->mix.vAuxBR) != 0) pb->mixerCtrl |= 0x600;
                    if (pb->mix.vAuxAS != 0) pb->mixerCtrl |= 0x80;
                }
                dsp_vptr->state = 2;   /* DSP_VOICE_STATE_PLAYING */
                newVoice = 1;
                goto block_186;
            }
            if (dsp_vptr->smp_info.compType == SAMPLE_TYPE_ADPCM_STREAM || dsp_vptr->smp_info.compType == SAMPLE_TYPE_ADPCM_VIRTUAL) {
                pb->adpcmLoop.loop_pred_scale = dsp_vptr->streamLoopPS;
                if (dsp_vptr->smp_info.compType == SAMPLE_TYPE_ADPCM_VIRTUAL && dsp_vptr->vSampleInfo.inLoopBuffer == 0 &&
                    pb->streamLoopCnt != 0) {
                    lnd = dsp_vptr->vSampleInfo.loopBufferLength - 1;
                    bn = lnd / 14;
                    bo = lnd - bn * 14;
                    tmp_addr = dsp_vptr->vSampleInfo.loopBufferAddr * 2 + bn * 16 + 2 + bo;
                    dsp_vptr->smp_info.addr = dsp_vptr->vSampleInfo.loopBufferAddr;
                    pb->addr.endAddressHi = (u16)(tmp_addr >> 16);
                    pb->addr.endAddressLo = (u16)tmp_addr;
                    dsp_vptr->vSampleInfo.inLoopBuffer = 1;
                }
            } else if (dsp_vptr->smp_info.compType == SAMPLE_TYPE_PCM16_VIRTUAL) {
                if (dsp_vptr->vSampleInfo.inLoopBuffer == 0 && pb->streamLoopCnt != 0) {
                    tmp_addr = (dsp_vptr->vSampleInfo.loopBufferAddr >> 1) + (dsp_vptr->vSampleInfo.loopBufferLength - 1);
                    dsp_vptr->smp_info.addr = dsp_vptr->vSampleInfo.loopBufferAddr;
                    pb->addr.endAddressHi = (u16)(tmp_addr >> 16);
                    pb->addr.endAddressLo = (u16)tmp_addr;
                    dsp_vptr->vSampleInfo.inLoopBuffer = 1;
                }
            }
            if (dsp_vptr->smp_info.loopLength == 0 && dsp_vptr->playInfo.posHi >= dsp_vptr->smp_info.length) {
                salSynthSendMessage(dsp_vptr, HW_MESSAGE_SAMPLE_END);
                salDeactivateVoice(dsp_vptr);
                continue;
            }
            if ((dsp_vptr->changed[0] & 0x10) != 0 && adsrSetup(bcl_adsr(dsp_vptr)) != 0) {
                salSynthSendMessage(dsp_vptr, HW_MESSAGE_SAMPLE_END);
                salDeactivateVoice(dsp_vptr);
                continue;
            }
            /* las rampas de volumen: L/R y S */
            if ((dsp_vptr->changed[0] & 1) != 0) {
                sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaL), BCL16(dsp_vptr, DSPvoice, lastVolL), dsp_vptr->volL);
                sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaR), BCL16(dsp_vptr, DSPvoice, lastVolR), dsp_vptr->volR);
                sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaS), BCL16(dsp_vptr, DSPvoice, lastVolS), dsp_vptr->volS);
                if ((pb->mix.vDeltaL | pb->mix.vDeltaR) != 0) pb->mixerCtrl |= 0xB;
                else if ((pb->mix.vL | pb->mix.vR) != 0) pb->mixerCtrl |= 3;
                else pb->mixerCtrl &= ~3;
                if (stp->type == 0) {
                    if (pb->mix.vDeltaS != 0) pb->mixerCtrl |= 0xC;
                    else if (pb->mix.vS != 0) pb->mixerCtrl |= 4;
                    else pb->mixerCtrl &= ~4;
                } else {
                    pb->mixerCtrl &= ~4;
                }
            } else {
                if ((pb->mixerCtrl & 3) != 0) {
                    u32 lnd2 = salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vL), BCL16(pb, _PB, mix.vDeltaL),
                                                                      BCL16(dsp_vptr, DSPvoice, lastVolL), dsp_vptr->volL, rro, 1);
                    lnd2 |= salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vR), BCL16(pb, _PB, mix.vDeltaR),
                                                                   BCL16(dsp_vptr, DSPvoice, lastVolR), dsp_vptr->volR, rro, 2);
                    if ((lnd2 | pb->mix.vL | pb->mix.vR) == 0) pb->mixerCtrl &= 0xFFFC;
                    else pb->mixerCtrl |= 8;
                } else {
                    pb->mix.vDeltaL = 0;
                    pb->mix.vDeltaR = 0;
                }
                if ((pb->mixerCtrl & 4) != 0) {
                    if (stp->type == 0) {
                        u32 lnd2 = salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vS), BCL16(pb, _PB, mix.vDeltaS),
                                                                          BCL16(dsp_vptr, DSPvoice, lastVolS), dsp_vptr->volS, rro, 4);
                        if ((pb->mix.vS | lnd2) == 0) pb->mixerCtrl &= 0xFFFB;
                        else pb->mixerCtrl |= 8;
                    } else {
                        pb->mixerCtrl &= 0xFFFB;
                    }
                } else {
                    pb->mix.vDeltaS = 0;
                }
            }
            /* auxiliar A */
            if ((dsp_vptr->changed[0] & 2) != 0) {
                sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaAuxAL), BCL16(dsp_vptr, DSPvoice, lastVolLa), dsp_vptr->volLa);
                sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaAuxAR), BCL16(dsp_vptr, DSPvoice, lastVolRa), dsp_vptr->volRa);
                sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaAuxAS), BCL16(dsp_vptr, DSPvoice, lastVolSa), dsp_vptr->volSa);
                if ((pb->mix.vDeltaAuxAL | pb->mix.vDeltaAuxAR) != 0) pb->mixerCtrl |= 0x70;
                else if ((pb->mix.vAuxAL | pb->mix.vAuxAR) != 0) pb->mixerCtrl |= 0x30;
                else pb->mixerCtrl &= ~0x30;
                if (pb->mix.vDeltaAuxAS != 0) pb->mixerCtrl |= 0x180;
                else if (pb->mix.vAuxAS != 0) pb->mixerCtrl |= 0x80;
                else pb->mixerCtrl &= ~0x80;
            } else {
                if ((pb->mixerCtrl & 0x30) != 0) {
                    u32 lnd2 = salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vAuxAL), BCL16(pb, _PB, mix.vDeltaAuxAL),
                                                                      BCL16(dsp_vptr, DSPvoice, lastVolLa), dsp_vptr->volLa, rro, 8);
                    lnd2 |= salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vAuxAR), BCL16(pb, _PB, mix.vDeltaAuxAR),
                                                                   BCL16(dsp_vptr, DSPvoice, lastVolRa), dsp_vptr->volRa, rro, 0x10);
                    if ((lnd2 | pb->mix.vAuxAL | pb->mix.vAuxAR) == 0) pb->mixerCtrl &= ~0x30;
                    else pb->mixerCtrl |= 0x40;
                } else {
                    pb->mix.vDeltaAuxAL = 0;
                    pb->mix.vDeltaAuxAR = 0;
                }
                if ((pb->mixerCtrl & 0x80) != 0) {
                    u32 lnd2 = salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vAuxAS), BCL16(pb, _PB, mix.vDeltaAuxAS),
                                                                      BCL16(dsp_vptr, DSPvoice, lastVolSa), dsp_vptr->volSa, rro, 0x20);
                    if ((pb->mix.vAuxAS | lnd2) == 0) pb->mixerCtrl &= ~0x80;
                    else pb->mixerCtrl |= 0x100;
                } else {
                    pb->mix.vDeltaAuxAS = 0;
                }
            }
            /* auxiliar B (en DPL2, solo L/R y la marca 0x4000) */
            if ((dsp_vptr->changed[0] & 4) != 0) {
                if (stp->type == 0) {
                    sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaAuxBL), BCL16(dsp_vptr, DSPvoice, lastVolLb), dsp_vptr->volLb);
                    sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaAuxBR), BCL16(dsp_vptr, DSPvoice, lastVolRb), dsp_vptr->volRb);
                    sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaAuxBS), BCL16(dsp_vptr, DSPvoice, lastVolSb), dsp_vptr->volSb);
                    if ((pb->mix.vDeltaAuxBL | pb->mix.vDeltaAuxBR) != 0) pb->mixerCtrl |= 0xE00;
                    else if ((pb->mix.vAuxBL | pb->mix.vAuxBR) != 0) pb->mixerCtrl |= 0x600;
                    else pb->mixerCtrl &= ~0x600;
                    if (pb->mix.vDeltaAuxBS != 0) pb->mixerCtrl |= 0x3000;
                    else if (pb->mix.vAuxBS != 0) pb->mixerCtrl |= 0x1000;
                    else pb->mixerCtrl &= ~0x1000;
                } else {
                    sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaAuxBL), BCL16(dsp_vptr, DSPvoice, lastVolLb), dsp_vptr->volLb);
                    sal_setup_dspvol_801F2C6C(BCL16(pb, _PB, mix.vDeltaAuxBR), BCL16(dsp_vptr, DSPvoice, lastVolRb), dsp_vptr->volRb);
                    if ((pb->mix.vDeltaAuxBL | pb->mix.vDeltaAuxBR) != 0) pb->mixerCtrl |= 0x4E00;
                    else if ((pb->mix.vDeltaAuxAS | pb->mix.vAuxAS | pb->mix.vAuxBL | pb->mix.vAuxBR) != 0) pb->mixerCtrl |= 0x4600;
                    else pb->mixerCtrl &= ~0x4600;
                }
            } else if (stp->type == 0) {
                if ((pb->mixerCtrl & 0x600) != 0) {
                    u32 lnd2 = salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vAuxBL), BCL16(pb, _PB, mix.vDeltaAuxBL),
                                                                      BCL16(dsp_vptr, DSPvoice, lastVolLb), dsp_vptr->volLb, rro, 0x40);
                    lnd2 |= salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vAuxBR), BCL16(pb, _PB, mix.vDeltaAuxBR),
                                                                   BCL16(dsp_vptr, DSPvoice, lastVolRb), dsp_vptr->volRb, rro, 0x80);
                    if ((lnd2 | pb->mix.vAuxBL | pb->mix.vAuxBR) == 0) pb->mixerCtrl &= ~0x600;
                    else pb->mixerCtrl |= 0x800;
                } else {
                    pb->mix.vDeltaAuxBL = 0;
                    pb->mix.vDeltaAuxBR = 0;
                }
                if ((pb->mixerCtrl & 0x1000) != 0) {
                    u32 lnd2 = salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vAuxBS), BCL16(pb, _PB, mix.vDeltaAuxBS),
                                                                      BCL16(dsp_vptr, DSPvoice, lastVolSb), dsp_vptr->volSb, rro, 0x100);
                    if ((pb->mix.vAuxBS | lnd2) == 0) pb->mixerCtrl &= ~0x1000;
                    else pb->mixerCtrl |= 0x2000;
                } else {
                    pb->mix.vDeltaAuxBS = 0;
                }
            } else if ((pb->mixerCtrl & 0x4600) != 0) {
                u32 lnd2 = salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vAuxBL), BCL16(pb, _PB, mix.vDeltaAuxBL),
                                                                  BCL16(dsp_vptr, DSPvoice, lastVolLb), dsp_vptr->volLb, rro, 0x40);
                lnd2 |= salCheckVolErrorAndResetDelta_801F2B78(BCL16(pb, _PB, mix.vAuxBR), BCL16(pb, _PB, mix.vDeltaAuxBR),
                                                               BCL16(dsp_vptr, DSPvoice, lastVolRb), dsp_vptr->volRb, rro, 0x80);
                if ((lnd2 | pb->mix.vAuxBL | pb->mix.vAuxBR) == 0) pb->mixerCtrl &= ~0x4600;
                else pb->mixerCtrl |= 0x800;
            } else {
                pb->mix.vDeltaAuxBL = 0;
                pb->mix.vDeltaAuxBR = 0;
                pb->mixerCtrl |= 0x4600;
            }
            if ((dsp_vptr->changed[0] & 0x200) != 0) {
                pb->itd.targetShiftL = dsp_vptr->itdShiftL;
                pb->itd.targetShiftR = dsp_vptr->itdShiftR;
            }
            if ((dsp_vptr->changed[0] & 0x100) != 0) pb->srcSelect = dsp_vptr->srcTypeSelect;
            if ((dsp_vptr->changed[0] & 0x80) != 0) pb->coefSelect = dsp_vptr->srcCoefSelect;
            if ((dsp_vptr->changed[0] & 0x400) != 0) {
                pb->lpf.flag = dsp_vptr->filter.on ? 1 : 0;
                pb->lpf.yn1 = 0;
            }
            if ((dsp_vptr->changed[0] & 0x800) != 0 && dsp_vptr->filter.on) {
                pb->lpf.a0 = dsp_vptr->filter.coefA;
                pb->lpf.b0 = dsp_vptr->filter.coefB;
            }
            mix_start = 0;
            newVoice = 0;
            dsp_vptr->currentAddr = (u32)pb->addr.currentAddressHi << 16 | pb->addr.currentAddressLo;
        block_186:
            /* la subtrama de arranque (mix_start) y el parche de las siguientes */
            if ((bcl_changed(dsp_vptr, mix_start)->v & 0x40) != 0) adsrRelease(bcl_adsr(dsp_vptr));
            if ((bcl_changed(dsp_vptr, mix_start)->v & 8) != 0) {
                pb->src.ratioHi = (u16)(bcl_pitch(dsp_vptr, mix_start)->v >> 16);
                pb->src.ratioLo = (u16)bcl_pitch(dsp_vptr, mix_start)->v;
                dsp_vptr->playInfo.pitch = bcl_pitch(dsp_vptr, mix_start)->v;
            }
            VoiceDone = adsrHandle(bcl_adsr(dsp_vptr), BCL16(pb, _PB, ve.currentVolume), BCL16(pb, _PB, ve.currentDelta));
            old_adsr_delta = pb->ve.currentDelta;
            for (s = 0; s < 5; s++) pb->update.updNum[s] = 0;
            pptr = dsp_vptr->patchData;
            if (mix_start != 0) {
                DP(gu16, pptr)->v = 7;
                DP(gu16, pptr + 2)->v = 1;
                pptr += 4;
                bcl_upd(pb, mix_start)->v++;
            }
            sal_update_hostplayinfo_801F2CB4(dsp_vptr);
            for (s = (u8)(mix_start + 1); s < 5; s++) {
                if (VoiceDone != 0) {
                    DP(gu16, pptr)->v = 7;
                    DP(gu16, pptr + 2)->v = 0;
                    pptr += 4;
                    pb->update.updNum[s]++;
                    salSynthSendMessage(dsp_vptr, HW_MESSAGE_SAMPLE_END);
                    salDeactivateVoice(dsp_vptr);
                    break;
                }
                if (rro[s].v != 0) {
                    for (i = 0; i < 9; i++) {
                        if (((1u << i) & rro[s].v) != 0) {
                            DP(gu16, pptr)->v = gsym_802059E0[i].v;
                            DP(gu16, pptr + 2)->v = 0;
                            pptr += 4;
                            pb->update.updNum[s]++;
                        }
                    }
                }
                if ((dsp_vptr->changed[s] & 0x20) != 0) {
                    adsrStartRelease(bcl_adsr(dsp_vptr), 10);
                    dsp_vptr->postBreak = 1;
                } else if (dsp_vptr->postBreak == 0) {
                    if ((dsp_vptr->changed[s] & 0x40) != 0) adsrRelease(bcl_adsr(dsp_vptr));
                    if ((dsp_vptr->changed[s] & 8) != 0) {
                        DP(gu16, pptr)->v = 0x53;
                        DP(gu16, pptr + 2)->v = (u16)(dsp_vptr->pitch[s] >> 16);
                        DP(gu16, pptr + 4)->v = 0x54;
                        DP(gu16, pptr + 6)->v = (u16)dsp_vptr->pitch[s];
                        pptr += 8;
                        pb->update.updNum[s] += 2;
                        dsp_vptr->playInfo.pitch = dsp_vptr->pitch[s];
                    }
                }
                current_delta = dsp_vptr->adsr.currentDelta;
                VoiceDone = adsrHandle(bcl_adsr(dsp_vptr), &adsr_start, &adsr_delta);
                if (old_adsr_delta == adsr_delta.v) {
                    if (current_delta != 0) {
                        DP(gu16, pptr)->v = 0x32;
                        DP(gu16, pptr + 2)->v = adsr_start.v;
                        pptr += 4;
                        pb->update.updNum[s]++;
                    }
                } else {
                    DP(gu16, pptr)->v = 0x32;
                    DP(gu16, pptr + 2)->v = adsr_start.v;
                    DP(gu16, pptr + 4)->v = 0x33;
                    DP(gu16, pptr + 6)->v = adsr_delta.v;
                    pptr += 8;
                    pb->update.updNum[s] += 2;
                    old_adsr_delta = adsr_delta.v;
                }
                sal_update_hostplayinfo_801F2CB4(dsp_vptr);
            }
            if (VoiceDone != 0) {
                salSynthSendMessage(dsp_vptr, HW_MESSAGE_SAMPLE_END);
                salDeactivateVoice(dsp_vptr);
            }
            DCStoreRangeNoSync(DP(void, dsp_vptr->patchData), pptr - dsp_vptr->patchData);
            /* los ciclos de la DSP */
            cyclesUsed += 0x4FE;
            cyclesUsed += DP(gu16, GADDR(dspMixerCyclesMain_802059C0) + (u32)(pb->mixerCtrl & 0xF) * 2)->v;
            cyclesUsed += DP(gu16, GADDR(dspMixerCyclesMain_802059C0) + (u32)((pb->mixerCtrl >> 4) & 0x1F) * 2)->v;
            cyclesUsed += DP(gu16, GADDR(dspMixerCyclesMain_802059C0) + (u32)((pb->mixerCtrl >> 9) & 0x1F) * 2)->v;
            if (pb->lpf.flag == 1) cyclesUsed += 0x229;
            switch (pb->src.ratioHi) {
            case 0:
            case 1:
                cyclesUsed += DP(gu16, GADDR(dspSRCCycles_80220020) + (u32)pb->src.ratioHi * 6 + (u32)pb->srcSelect * 2)->v;
                break;
            default:
                cyclesUsed += DP(gu16, GADDR(dspSRCCycles_80220020) + 12 + (u32)pb->srcSelect * 2)->v;
                break;
            }
            for (s = 0; s < 5; s++) cyclesUsed += (u32)pb->update.updNum[s] * 4;
            if (cyclesUsed > DP(gu32, 0x800000F8u)->v / 400) {
                if (newVoice == 0 && VoiceDone == 0) HandleDepopVoice_801F2DD4(stp, dsp_vptr);
                salDeactivateVoice(dsp_vptr);
                salSynthSendMessage(dsp_vptr, HW_MESSAGE_VOICE_KILL);
                bcl_kill_rest(st, v);
                break;
            }
            if (last_pb == NULL) {
                bcl_room(3);
                bcl_c(0)->v = 2;   /* PB_ADDR */
                bcl_c(1)->v = (u16)(GADDR(pb) >> 16);
                bcl_c(2)->v = (u16)GADDR(pb);
                dspCmdPtr.v += 6;
                procVoiceFlag = 1;
            } else {
                last_pb->nextHi = (u16)(GADDR(pb) >> 16);
                last_pb->nextLo = (u16)GADDR(pb);
                procVoiceFlag = 1;
                DCFlushRangeNoSync((void*)last_pb, sizeof(_PB));
            }
            last_pb = pb;
        }
        if (procVoiceFlag != 0) {
            bcl_room(1);
            bcl_c(0)->v = 3;   /* PROCESS */
            dspCmdPtr.v += 2;
        }
        if (last_pb != NULL) {
            last_pb->nextHi = 0;
            last_pb->nextLo = 0;
            DCFlushRangeNoSync((void*)last_pb, sizeof(_PB));
        }
        getAuxFrame = (u8)((s32)(salAuxFrame.v + 1) % 3);
        if (stp->auxAHandler != 0) {
            bcl_room(5);
            bcl_c(0)->v = 4;   /* MIX_AUXA */
            bcl_c(1)->v = (u16)(bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxA) + salAuxFrame.v * 4u) >> 16);
            bcl_c(2)->v = (u16)bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxA) + salAuxFrame.v * 4u);
            bcl_c(3)->v = (u16)(bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxA) + getAuxFrame * 4u) >> 16);
            bcl_c(4)->v = (u16)bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxA) + getAuxFrame * 4u);
            dspCmdPtr.v += 10;
        }
        if (stp->type == 0) {
            if (stp->auxBHandler != 0) {
                bcl_room(5);
                bcl_c(0)->v = 5;   /* MIX_AUXB */
                bcl_c(1)->v = (u16)(bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxB) + salAuxFrame.v * 4u) >> 16);
                bcl_c(2)->v = (u16)bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxB) + salAuxFrame.v * 4u);
                bcl_c(3)->v = (u16)(bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxB) + getAuxFrame * 4u) >> 16);
                bcl_c(4)->v = (u16)bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxB) + getAuxFrame * 4u);
                dspCmdPtr.v += 10;
            }
        } else {
            bcl_room(5);
            bcl_c(0)->v = 16;   /* MIX_AUXB_LR */
            bcl_c(1)->v = (u16)(bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxB) + salFrame.v * 4u) >> 16);
            bcl_c(2)->v = (u16)bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxB) + salFrame.v * 4u);
            bcl_c(3)->v = (u16)(bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxB) + (salFrame.v ^ 1u) * 4u) >> 16);
            bcl_c(4)->v = (u16)bcl_w32(stp, (u32)offsetof(DSPstudioinfo, auxB) + (salFrame.v ^ 1u) * 4u);
            dspCmdPtr.v += 10;
        }
        bcl_room(3);
        bcl_c(0)->v = 6;   /* UPLOAD_LRS */
        bcl_c(1)->v = (u16)(bcl_w32(stp, (u32)offsetof(DSPstudioinfo, main) + salFrame.v * 4u) >> 16);
        bcl_c(2)->v = (u16)bcl_w32(stp, (u32)offsetof(DSPstudioinfo, main) + salFrame.v * 4u);
        dspCmdPtr.v += 6;
        spb = DP(_SPB, stp->spb);
        for (s = 0; s < 9; s++)   /* l, r, s, lA, rA, sA, lB, rB, sB: Hi/Lo y Delta de _SPB, la suma de DSPhostDPop */
            DoDepopFade_801F2D28(DP(gu16, GADDR(spb) + s * 6u), DP(gs16, GADDR(spb) + s * 6u + 4),
                                 DP(gs32, GADDR(stp) + (u32)offsetof(DSPstudioinfo, hostDPopSum) + s * 4u));
        DCFlushRangeNoSync((void*)spb, sizeof(_SPB));
    }
    bcl_room(3);
    bcl_c(0)->v = 17;   /* SET_OPPOSITE_LR */
    bcl_c(1)->v = (u16)(dspSurround.v >> 16);
    bcl_c(2)->v = (u16)dspSurround.v;
    dspCmdPtr.v += 6;
    for (st = 0; st < salMaxStudioNum.v; st++) {
        stp = bcl_studio(st);
        if (stp->state != 1 || stp->isMaster == 0) continue;
        bcl_room(3);
        bcl_c(0)->v = 9;   /* MIX_AUXB_NOWRITE */
        bcl_c(1)->v = (u16)(bcl_w32(bcl_studio(st), (u32)offsetof(DSPstudioinfo, main) + salFrame.v * 4u) >> 16);
        bcl_c(2)->v = (u16)bcl_w32(bcl_studio(st), (u32)offsetof(DSPstudioinfo, main) + salFrame.v * 4u);
        dspCmdPtr.v += 6;
    }
    if (dspCompressorOn.v != 0) {
        bcl_room(5);
        bcl_c(0)->v = 18;
        bcl_c(1)->v = 0x8000;
        bcl_c(2)->v = 10;
        bcl_c(3)->v = (u16)(GADDR(compressorTable) >> 16);
        bcl_c(4)->v = (u16)GADDR(compressorTable);
        dspCmdPtr.v += 10;
    }
    bcl_room(5);
    {
        u16 size;

        bcl_c(0)->v = 14;   /* OUTPUT */
        bcl_c(1)->v = (u16)(dspSurround.v >> 16);
        bcl_c(2)->v = (u16)dspSurround.v;
        bcl_c(3)->v = (u16)(GA_RAW(dest) >> 16);
        bcl_c(4)->v = (u16)GA_RAW(dest);
        dspCmdPtr.v += 10;
        bcl_c(0)->v = 15;   /* END */
        dspCmdPtr.v += 2;
        size = (u16)((dspCmdPtr.v - dspCmdCurBase.v + 3) & ~3u);
        if (dspCmdLastLoad.v != 0) {
            DP(gu16, dspCmdLastLoad.v + 6)->v = size;
            DCStoreRangeNoSync(DP(void, dspCmdLastBase.v), dspCmdLastSize.v);
        } else {
            dspCmdFirstSize.v = size;
        }
    }
    DCStoreRangeNoSync(DP(void, dspCmdCurBase.v), dspCmdPtr.v - dspCmdCurBase.v);
}
