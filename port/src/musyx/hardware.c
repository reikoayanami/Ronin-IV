/* RKO (18/11/26 20:16) — T8.9 (orq): esqueleto; C del port de musyx/ HARDWARE.C (0x801FA458-0x801FB484). Dueño: B.
 * RKO (18/11/26 20:30) — T8.9 (B): el C del port de HARDWARE.C entero (40 funciones), desde libs/musyx/src/musyx/runtime/HARDWARE.C (AxioDL,
 * MIT; 2.0.3, objetivo Dolphin: la TU casa con el DOL) y comprobado contra el asm (build/G4NJDA/asm/musyx/HARDWARE.s). Es la capa de
 * MusyX entre el sintetizador y la DSP: anota en dspVoice[v] (DSPvoice, 0xF8 B, en el montón de HSD; dspVoice es su base en .sbss)
 * lo que cambia en cada una de las 5 subtramas de 1 ms del bloque de 5 ms (changed[salTimeOffset], pitch[]) para que salBuildCommandList
 * lo convierta en órdenes de la DSP; el tic (snd_handle_irq), hwInit, la memoria de muestras (a hw_aramdma.c) y sndSetHooks.
 * Nada mira el interruptor salvo sndSetHooks (mx_port.h): con gos_musyx() == 0 es lo único que se alcanza, y llama a su shim. Lo que el
 * asm deja sin definir se reproduce (hwGetPos con un tipo de muestra desconocido devuelve su argumento; los índices de u8 sin
 * comprobar —salTimeOffset, el estudio, el tipo de SRC, el byte alto del pan— leen y escriben donde el asm, por eso van con aritmética
 * de direcciones y no con índices de array de C). Las constantes de .sdata2 van como literales (los mismos floats); las tablas
 * (itdOffTab, dspScale2IndexTab, dspSRCType/dspCoefSel) se leen de la RAM de consola, como el asm. */
#include <stddef.h>
#include <string.h>

#include "guest/ppcfp.h"
#include "musyx/mx_aux_hilo.h" /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4, los auxiliares en su hilo (SCON4_MUSYX_AUX) */
#include "musyx/mx_hw.h"
#include "musyx/mx_port.h"
#include "os/sontraza.h"   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */

void DCStoreRange(void* addr, u32 len); /* os/aram.c */

/* variables del DOL (HARDWARE.C, hw_dspctrl.c, synth.c, snd_init.c; las locales con su dirección: gnames) */
extern gu8 salTimeOffset;
extern gu8 salNumVoices;
extern gu8 salAuxFrame;
extern gu8 salFrame;
extern gu32 salHooks[3];               /* SND_HOOKS_EX: malloc, mallocPhysical, free (direcciones de consola) */
extern gu32 salMessageCallback;        /* SND_MESSAGE_CALLBACK */
extern gu32 dspVoice;                  /* DSPvoice* (hw_dspctrl.c) */
extern DSPstudioinfo dspStudio[8];     /* hw_dspctrl.c, 0xBC B cada uno */
extern gu32 dspHRTFOn;
extern gu32 dspCompressorOn;
extern SynthInfo synthInfo;
extern gu8 sndActive;
extern gu16 itdOffTab_80205B38[128];   /* .rodata local */
extern gu8 dspScale2IndexTab[1024];
extern gu16 gsym_80276FC0[3];          /* dspSRCType$194 = {1, 0, 2} (SAL_SRC_POLYPHASE, LINEAR, NONE) */
extern gu16 gsym_80276FC8[3];          /* dspCoefSel$199 = {0, 1, 2} */

/* dspVoice[v] sin comprobar v (como el asm: mulli por 0xF8 sobre la base) */
static DSPvoice* dv(u32 v) { return DP(DSPvoice, dspVoice.v + v * (u32)sizeof(DSPvoice)); }
/* changed[i] y pitch[i] con i de un u8 sin comprobar (salTimeOffset, lastUpdate.pitch) */
static gu32* chg(DSPvoice* d, u32 i) { return DP(gu32, GADDR(d) + (u32)offsetof(DSPvoice, changed) + i * 4); }
static gu32* pit(DSPvoice* d, u32 i) { return DP(gu32, GADDR(d) + (u32)offsetof(DSPvoice, pitch) + i * 4); }
static DSPstudioinfo* studio_at(u32 s) { return DP(DSPstudioinfo, GADDR(dspStudio) + s * (u32)sizeof(DSPstudioinfo)); }
static u16 tab16(gu16* t, u32 i) { return DP(gu16, GADDR(t) + i * 2)->v; }

/* el tic de MusyX: el callback de la AI DMA (cada 5 ms, desde salCallback de hw_dolphin.c). Sin sndActive, nada. La lista de órdenes
 * de la DSP del bloque, los auxiliares, el cambio de trama (salFrame alterna, salAuxFrame cuenta 0-2), changed[0..4] de las voces a 0,
 * y las 5 subtramas de 1 ms (seqHandle y synthHandle con 256 = 1 ms en 8.8), luego 3D, streams y muestras virtuales; cada paso entre
 * hwIRQEnterCritical/LeaveCritical como el asm. */
void snd_handle_irq_801FA458(void) {
    u8 r, i, v;

    /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4 (musyx/mx_aux_hilo.h): con SCON4_MUSYX_AUX, los auxiliares de este tic se apuntan para el hilo
     * «scon4-aux» en vez de llamar a salHandleAuxProcessing; los del tic anterior acaban dentro de salCtrlDsp, justo antes de su foto para el
     * mezclador del host (copia la estructura «user» que avanzan; RKO (03/12/26 15:00): ahí y no al empezar el tic, para que salBuildCommandList, que
     * no lee nada de lo que escriben, corra a la par). Apagado: la llamada de siempre. */
    if (sndActive.v == 0) return;
    streamCorrectLoops();
    hwIRQEnterCritical();
    salCtrlDsp(salAiGetDest());
    hwIRQLeaveCritical();
    hwIRQEnterCritical();
    if (mx_aux_hilo_on()) mx_aux_hilo_apuntar();
    else salHandleAuxProcessing();
    hwIRQLeaveCritical();
    hwIRQEnterCritical();
    salFrame.v ^= 1;
    salAuxFrame.v = (u8)((s32)(salAuxFrame.v + 1) % 3);
    for (v = 0; v < salNumVoices.v; ++v) {
        for (i = 0; i < 5; ++i) chg(dv(v), i)->v = 0;
    }
    hwIRQLeaveCritical();
    for (r = 0; r < 5; ++r) {
        hwIRQEnterCritical();
        hwSetTimeOffset(r);
        seqHandle(256);
        synthHandle(256);
        hwIRQLeaveCritical();
    }
    hwIRQEnterCritical();
    hwSetTimeOffset(0);
    s3dHandle();
    hwIRQLeaveCritical();
    hwIRQEnterCritical();
    streamHandle();
    hwIRQLeaveCritical();
    hwIRQEnterCritical();
    vsSampleUpdates();
    hwIRQLeaveCritical();
}

/* hwInit (la llama sndInit con *frq = 32000): la AI con el tic, el control de la DSP (voces, estudios, DPL2 = bit 0 de flags), el
 * compresor (bit 3), la DSP, las interrupciones y la AI DMA. 0 si todo va bien; -1 en cuanto algo falla (sin deshacer nada). */
s32 hwInit(gu32* frq, u16 numVoices, u16 numStudios, u32 flags) {
    hwInitIrq();
    salFrame.v = 0;
    salAuxFrame.v = 0;
    salMessageCallback.v = 0;
    if (salInitAi(GFNU(snd_handle_irq_801FA458), flags, frq) != 0) {
        if (salInitDspCtrl((u8)numVoices, (u8)numStudios, flags & 1) != 0) {
            if (flags & 0x8) hwEnableCompressor();
            if (salInitDsp(flags) != 0) {
                hwEnableIrq();
                salStartAi();
                return 0;
            }
        }
    }
    return -1;
}

void hwSetTimeOffset(u8 offset) { salTimeOffset.v = offset; }

u8 hwGetTimeOffset(void) { return salTimeOffset.v; }

u32 hwIsActive(u32 v) { return dv(v)->state != 0; }   /* != DSP_VOICE_STATE_INACTIVE */

void hwSetMesgCallback(u32 callback) { salMessageCallback.v = callback; }

void hwSetPriority(u32 v, u32 prio) { dv(v)->prio = prio; }

/* prepara la voz v para la muestra newsmp (SAMPLE_INFO, 0x20 B copiados tal cual): de changed[0..salTimeOffset] solo sobrevive el
 * bit 0x20 (corte pendiente), juntado en changed[0]; ADSR por defecto (lineal, sostenido 0x7FFF) si set_defadsr; las últimas
 * actualizaciones a 0xFF (nada enviado); SRC polifase con el filtro 1 si setSRC; y el modo ITD. */
void hwInitSamplePlayback(u32 v, u16 smpID, void* newsmp, u32 set_defadsr, u32 prio, u32 callbackUserValue, u32 setSRC,
                          u8 itdMode) {
    u8 i;
    u32 bf = 0;

    gos_sontraza("SP", 2, v, smpID, 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */

    for (i = 0; i <= salTimeOffset.v; ++i) {
        bf |= chg(dv(v), i)->v & 0x20;
        chg(dv(v), i)->v = 0;
    }
    dv(v)->changed[0] = bf;
    dv(v)->prio = prio;
    dv(v)->mesgCallBackUserValue = callbackUserValue;
    dv(v)->flags = 0;
    dv(v)->smp_id = smpID;
    memcpy(DP(void, GADDR(dv(v)) + (u32)offsetof(DSPvoice, smp_info)), newsmp, sizeof(SAMPLE_INFO));
    if (set_defadsr != 0) {
        dv(v)->adsr.mode = 0;   /* ADSR_MODE_LINEAR */
        dv(v)->adsr.data.dls.aTime = 0;
        dv(v)->adsr.data.dls.dTime = 0;
        dv(v)->adsr.data.dls.sLevel = 0x7FFF;
        dv(v)->adsr.data.dls.rTime = 0;
    }
    dv(v)->lastUpdate.pitch = 0xFF;
    dv(v)->lastUpdate.vol = 0xFF;
    dv(v)->lastUpdate.volA = 0xFF;
    dv(v)->lastUpdate.volB = 0xFF;
    if (setSRC != 0) {
        hwSetSRCType(v, 0);
        hwSetPolyPhaseFilter(v, 1);
    }
    hwSetITDMode(v, itdMode);
}

/* corte: si la voz arranca (estado 1) en la subtrama 0, startupBreak; y el bit 0x20 de la subtrama */
void hwBreak(s32 vid) {
    gos_sontraza("VB", 1, (u32)vid, 0, 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    if (dv((u32)vid)->state == 1 && salTimeOffset.v == 0) dv((u32)vid)->startupBreak = 1;
    chg(dv((u32)vid), salTimeOffset.v)->v |= 0x20;
}

/* la envolvente de la voz desde un ADSR_INFO: modo 0 lineal (sostenido ·8 con tope 0x7FFF); 1 DLS con tiempos en «time cents»
 * (adsrConvertTimeCents) y sostenido por dspScale2IndexTab (193 - tabla[min(nivel >> 2, 0x3FF)]); 2 DLS ya convertido; otro modo, solo
 * la marca 0x10 */
void hwSetADSR(u32 v, void* _adsr, u8 mode) {
    ADSR_INFO* adsr = (ADSR_INFO*)_adsr;
    u32 sl;

    switch (mode) {
    case 0:
        dv(v)->adsr.mode = 0;
        dv(v)->adsr.data.linear.aTime = adsr->data.linear.atime;
        dv(v)->adsr.data.linear.dTime = adsr->data.linear.dtime;
        sl = (u32)adsr->data.linear.slevel << 3;
        if (sl > 0x7FFF) sl = 0x7FFF;
        dv(v)->adsr.data.linear.sLevel = (u16)sl;
        dv(v)->adsr.data.linear.rTime = adsr->data.linear.rtime;
        break;
    case 1:
    case 2:
        dv(v)->adsr.mode = 1;   /* ADSR_MODE_DLS */
        dv(v)->adsr.data.dls.aMode = 0;
        if (mode == 1) {
            dv(v)->adsr.data.dls.aTime = adsrConvertTimeCents(adsr->data.dls.atime) & 0xFFFF;
            dv(v)->adsr.data.dls.dTime = adsrConvertTimeCents(adsr->data.dls.dtime) & 0xFFFF;
            sl = (u32)adsr->data.dls.slevel >> 2;
            if (sl > 0x3FF) sl = 0x3FF;
            dv(v)->adsr.data.dls.sLevel = (u16)(193 - dspScale2IndexTab[sl].v);
        } else {
            dv(v)->adsr.data.dls.aTime = (u32)adsr->data.dls.atime & 0xFFFF;
            dv(v)->adsr.data.dls.dTime = (u32)adsr->data.dls.dtime & 0xFFFF;
            dv(v)->adsr.data.dls.sLevel = adsr->data.dls.slevel;
        }
        dv(v)->adsr.data.dls.rTime = adsr->data.dls.rtime;
        break;
    }
    dv(v)->changed[0] |= 0x10;
}

void hwSetVirtualSampleLoopBuffer(u32 v, u32 addr, u32 len) {
    dv(v)->vSampleInfo.loopBufferAddr = addr;
    dv(v)->vSampleInfo.loopBufferLength = len;
}

u32 hwGetVirtualSampleState(u32 v) { return dv(v)->vSampleInfo.inLoopBuffer; }

u8 hwGetSampleType(u32 v) { return dv(v)->smp_info.compType; }

u16 hwGetSampleID(u32 v) { return dv(v)->smp_id; }

u32 hwGetSampleExtraData(u32 v) { return dv(v)->smp_info.extraData; }

void hwSetStreamLoopPS(u32 v, u8 ps) { dv(v)->streamLoopPS = ps; }

void hwStart(u32 v, u8 studio) {
    gos_sontraza("VS", 2, v, studio, 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    dv(v)->singleOffset = salTimeOffset.v;
    salActivateVoice(dv(v), studio);
}

void hwKeyOff(u32 v) {
    gos_sontraza("VK", 1, v, 0, 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    chg(dv(v), salTimeOffset.v)->v |= 0x40;
}

/* el tono (·16, con tope 0x3FFF antes) en la subtrama actual, salvo si es el último que se mandó */
void hwSetPitch(u32 v, u16 speed) {
    DSPvoice* d = dv(v);

    if (speed >= 0x4000) speed = 0x3FFF;
    if (d->lastUpdate.pitch != 0xFF && pit(d, d->lastUpdate.pitch)->v == (u32)speed * 16) return;
    pit(d, salTimeOffset.v)->v = (u32)speed * 16;
    chg(d, salTimeOffset.v)->v |= 8;
    d->lastUpdate.pitch = salTimeOffset.v;
}

void hwSetSRCType(u32 v, u8 salSRCType) {
    DSPvoice* d = dv(v);

    d->srcTypeSelect = tab16(gsym_80276FC0, salSRCType);
    d->changed[0] |= 0x100;
}

void hwSetPolyPhaseFilter(u32 v, u8 salCoefSel) {
    DSPvoice* d = dv(v);

    d->srcCoefSelect = tab16(gsym_80276FC8, salCoefSel);
    d->changed[0] |= 0x80;
}

/* coeficientes del paso bajo de un polo para frq Hz a 32 kHz, en simple como el asm (frq → float por la resta de 2^52 en fsubs):
 * c = 2 - cos(2π·frq/32000); b1 = sqrt(c² - 1) - c si no es c <= 1 (un NaN va por la raíz), si no -1; b1 a [-1, 1] con fcmpo (un NaN
 * acaba en 1); a0 = fctiwz(32768·(1 + b1)) y b1 = fctiwz(32768·-b1), en 16 bits. */
void hwLowPassFrqToCoef(u32 frq, gu16* _a0, gu16* _b1) {
    f32 c, b1, x;

    x = PPC_FRSP((f64)frq);
    x = PPC_FMULS(6.2831855f, x);
    x = PPC_FDIVS(x, 32000.0f);
    c = PPC_FSUBS(2.0f, sndCos(x));
    if (!(c <= 1.0f)) b1 = PPC_FSUBS(sndSqrt(PPC_FSUBS(PPC_FMULS(c, c), 1.0f)), c);
    else b1 = -1.0f;
    if (b1 <= 1.0f) {
        if (!(b1 >= -1.0f)) b1 = -1.0f;
    } else {
        b1 = 1.0f;
    }
    _a0->v = (u16)PPC_FCTIWZ(PPC_FMULS(32768.0f, PPC_FADDS(1.0f, b1)));
    _b1->v = (u16)PPC_FCTIWZ(PPC_FMULS(32768.0f, -b1));
}

/* filtro de la voz: encender (0xC00), cambiar coeficientes (0x800) o apagar (0x400) */
void hwSetFilter(u32 v, u8 mode, u16 coefA, u16 coefB) {
    DSPvoice* d = dv(v);

    if (d->filter.on == 0) {
        if (mode == 1) {
            d->filter.on = 1;
            d->filter.coefA = coefA;
            d->filter.coefB = coefB;
            d->changed[0] |= 0xC00;
        }
    } else {
        if (mode == 1) {
            d->filter.coefA = coefA;
            d->filter.coefB = coefB;
            d->changed[0] |= 0x800;
            return;
        }
        d->filter.on = 0;
        d->changed[0] |= 0x400;
    }
}

/* modo 0: sin ITD (bit 31 de flags y desplazamientos 16/16); otro: con ITD */
void hwSetITDMode(u32 v, u8 mode) {
    if (!mode) {
        dv(v)->flags |= 0x80000000u;
        dv(v)->itdShiftL = 16;
        dv(v)->itdShiftR = 16;
        return;
    }
    dv(v)->flags &= ~0x80000000u;
}

/* volúmenes a 1.0 como mucho (fcmpo con cror: un NaN pasa), salCalcVolume (ITD = bit 31 de flags, DPL2 = estudio de tipo 1), y cada
 * trío (seco, aux A, aux B) a 16 bits (fctiwz(32767·v)) que se manda si cambió o no se había mandado nunca (0xFF); con ITD, los
 * desplazamientos de itdOffTab por el byte (pan >> 16) & 0xFF (el rlwinm del asm; pasa de la tabla de 128 si es ≥ 0x80, como el asm).
 * SAL_VOLINFO a 0 antes: salCalcVolume escribe sus 9 campos en todos sus caminos (asm de hw_volconv), así que no cambia nada y ppcdiff
 * ve lo mismo que el asm (ceros en la pila) cuando su stub no escribe. */
void hwSetVolume(u32 v, u8 table, f32 vol, u32 pan, u32 span, f32 auxa, f32 auxb) {
    SAL_VOLINFO vi;
    DSPvoice* d = dv(v);
    u16 il, ir, is;

    memset(&vi, 0, sizeof(vi));
    if (vol >= 1.0f) vol = 1.0f;
    if (auxa >= 1.0f) auxa = 1.0f;
    if (auxb >= 1.0f) auxb = 1.0f;
    salCalcVolume(table, &vi, vol, pan, span, auxa, auxb, d->flags >> 31, studio_at(d->studio)->type == 1);
    il = (u16)PPC_FCTIWZ(PPC_FMULS(32767.0f, vi.volL));
    ir = (u16)PPC_FCTIWZ(PPC_FMULS(32767.0f, vi.volR));
    is = (u16)PPC_FCTIWZ(PPC_FMULS(32767.0f, vi.volS));
    if (d->lastUpdate.vol == 0xFF || d->volL != il || d->volR != ir || d->volS != is) {
        d->volL = il;
        d->volR = ir;
        d->volS = is;
        d->changed[0] |= 1;
        d->lastUpdate.vol = 0;
    }
    il = (u16)PPC_FCTIWZ(PPC_FMULS(32767.0f, vi.volAuxAL));
    ir = (u16)PPC_FCTIWZ(PPC_FMULS(32767.0f, vi.volAuxAR));
    is = (u16)PPC_FCTIWZ(PPC_FMULS(32767.0f, vi.volAuxAS));
    if (d->lastUpdate.volA == 0xFF || d->volLa != il || d->volRa != ir || d->volSa != is) {
        d->volLa = il;
        d->volRa = ir;
        d->volSa = is;
        d->changed[0] |= 2;
        d->lastUpdate.volA = 0;
    }
    il = (u16)PPC_FCTIWZ(PPC_FMULS(32767.0f, vi.volAuxBL));
    ir = (u16)PPC_FCTIWZ(PPC_FMULS(32767.0f, vi.volAuxBR));
    is = (u16)PPC_FCTIWZ(PPC_FMULS(32767.0f, vi.volAuxBS));
    if (d->lastUpdate.volB == 0xFF || d->volLb != il || d->volRb != ir || d->volSb != is) {
        d->volLb = il;
        d->volRb = ir;
        d->volSb = is;
        d->changed[0] |= 4;
        d->lastUpdate.volB = 0;
    }
    if (d->flags & 0x80000000u) { /* SetupITD(d, pan >> 16) */
        u32 p = (pan >> 16) & 0xFF;

        d->itdShiftL = tab16(itdOffTab_80205B38, p);
        d->itdShiftR = (u16)(32 - tab16(itdOffTab_80205B38, p));
        d->changed[0] |= 0x200;
    }
}

void hwSetAUXProcessingCallbacks(u8 studio, u32 auxA, u32 userA, u32 auxB, u32 userB) {
    DSPstudioinfo* s = studio_at(studio);

    s->auxAHandler = auxA;
    s->auxAUser = userA;
    s->auxBHandler = auxB;
    s->auxBUser = userB;
}

/* posición de reproducción (en muestras) de la voz que suena (estado 2; si no, 0) desde currentAddr, que devuelve la DSP: ADPCM (tipos
 * 0, 1, 4, 5) por bloques de 8 B = 14 muestras desde la dirección en nibbles; PCM8 (3) en bytes; PCM16 (2, 6) en palabras. Con otro tipo
 * el asm devuelve r3 sin tocar: el número de voz. */
u32 hwGetPos(u32 v) {
    DSPvoice* d = dv(v);
    u32 pos, off;

    if (d->state != 2) return 0;
    switch (d->smp_info.compType) {
    case 0:
    case 1:
    case 4:
    case 5:
        pos = ((d->currentAddr - d->smp_info.addr * 2) >> 4) * 14;
        off = d->currentAddr & 0xF;
        if (off >= 2) pos += off - 2;
        return pos;
    case 3:
        return d->currentAddr - d->smp_info.addr;
    case 2:
    case 6:
        return d->currentAddr - (d->smp_info.addr >> 1);
    default:
        return v;
    }
}

/* sube a su búfer de la ARAM (prioridad alta) bytes desde base + offset, alineados a 32 */
void hwFlushStream(u32 base, u32 offset, u32 bytes, u8 hwStreamHandle, u32 callback, u32 user) {
    gu32 len;
    u32 aram, mram;

    aram = aramGetStreamBufferAddress(hwStreamHandle, &len);
    bytes += offset & 31;
    offset &= ~31u;
    bytes = (bytes + 31) & ~31u;
    mram = base + offset;
    DCStoreRange(GP_RAW(void, mram), bytes);
    aramUploadData(mram, aram + offset, bytes, 1, callback, user);
}

u32 hwGetStreamPlayBuffer(u8 hwStreamHandle) { return aramGetStreamBufferAddress(hwStreamHandle, NULL); }

u32 hwTransAddr(u32 samples) { return samples; }

/* frq·4096 / synthInfo.mixFrq en simple (las dos conversiones con fsubs) y a u32 con __cvt_fp2unsigned */
u32 hwFrq2Pitch(u32 frq) {
    return PPC_FP2U(PPC_FDIVS(PPC_FMULS(4096.0f, PPC_FRSP((f64)frq)), PPC_FRSP((f64)synthInfo.mixFrq)));
}

void hwInitSampleMem(u32 baseAddr, u32 length) {
    (void)baseAddr;
    aramInit(length);
}

/* bytes de una muestra de len muestras: ADPCM (0, 1, 4, 5) en bloques de 14 muestras → 8 B; PCM16 (2, 6) ·2; los demás, tal cual */
static u32 convert_length(u32 len, u32 type) {
    switch (type) {
    case 0:
    case 1:
    case 4:
    case 5:
        return ((len + 13) / 14) * 8;
    case 2:
    case 6:
        return len * 2;
    default:
        return len;
    }
}

/* sube la muestra: header apunta al puntero de su SAMPLE_HEADER (+0x4 = tipo << 24 | longitud); *data = dirección de la muestra en la
 * RAM → su dirección en la ARAM (aramStoreData; 0 si no cabe) */
void hwSaveSample(gu32* header, gu32* data, ARAMInfo* aramInfo) {
    u32 w = DP(gu32, header->v)[1].v;

    data->v = aramStoreData(data->v, convert_length(w & 0xFFFFFF, w >> 24), aramInfo);
}

/* la quita de la ARAM (header = el SAMPLE_HEADER) */
void hwRemoveSample(void* header, u32 data, ARAMInfo* aramInfo) {
    u32 w = ((gu32*)header)[1].v;

    aramRemoveData(data, convert_length(w & 0xFFFFFF, w >> 24), aramInfo);
}

void hwSyncSampleMem(void) { aramSyncTransferQueue(); }

void hwFrameDone(void) {}

/* copia {malloc, free}; en 2.0.3 sin la variante Ex, mallocPhysical = malloc. Con gos_musyx() == 0, su shim (lo mismo). */
void sndSetHooks(void* hooks) {
    gu32* h = (gu32*)hooks;

    if (!gos_musyx()) {
        mxs_sndSetHooks(hooks);
        return;
    }
    salHooks[0].v = h[0].v;
    salHooks[1].v = h[0].v;
    salHooks[2].v = h[1].v;
}

void hwDisableHRTF(void) { dspHRTFOn.v = 0; }

void hwEnableCompressor(void) { dspCompressorOn.v = 1; }

u32 hwGetVirtualSampleID(u32 v) {
    if (dv(v)->state == 0) return 0xFFFFFFFFu;
    return dv(v)->virtualSampleID;
}

u32 hwVoiceInStartup(u32 v) { return dv(v)->state == 1; }
