/* RKO (18/11/26 20:16) — T8.9 (orq): esqueleto; C del port de musyx/ hw_dolphin.c (0x801FBF80-0x801FC448). Dueño: C.
 * RKO (18/11/26 20:34) — T8.9 (C): el C del port de hw_dolphin.c entero (15 funciones): la capa de MusyX sobre la AI DMA y la DSP del SDK. Desde
 * libs/musyx/src/musyx/runtime/hw_dolphin.c (AxioDL, MIT; 2.0.3, objetivo Dolphin: la TU casa con el DOL) y comprobado contra el asm
 * (build/G4NJDA/asm/musyx/hw_dolphin.s; mismas direcciones en SG4JDA). El estado, en sus variables del DOL (.sbss 0x80277C68-0x80277C97 y
 * .bss dsp_task/dram_image); los punteros a función, como direcciones de consola (GFNU/GFNCALL). Nada mira el interruptor: solo lo
 * alcanza hwInit con gos_musyx() == 1 (mx_port.h).
 *
 * En tiempo virtual (ADR 007; os/dsp.h):
 *  - el tic: la AI DMA de ai.c llama a salCallback al acabar cada bloque de 0x280 B (160 muestras estéreo a 32 029 Hz, 5 ms); salCallback
 *    programa el siguiente de los 4 búferes y, si la DSP acabó la lista anterior, llama al callback de MusyX (snd_handle_irq) con las
 *    interrupciones abiertas; si no, lo deja para dspResumeCallback (DSP_RESUME de la DSP virtual);
 *  - salInitDsp espera a DSP_INIT en un bucle activo («while (!salDspInitIsDone)», sin llamadas en el asm): aquí cada vuelta es una espera
 *    activa del SO (gos_espera_activa: los busy ticks de una rehabilitación), que deja llegar la interrupción de la DSP virtual. Con
 *    busy ticks 0 (las pruebas que no los ponen) no saldría nunca, como el asm en un intérprete sin interrupciones;
 *  - salGetStartDelay da los µs desde el último salCallback con OSGetTick (la hora virtual): dentro del tic es 0. */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "musyx/mx_dolphin.h"
#include "musyx/mx_port.h"
#include "musyx/mx_s3d.h" /* RKO (20/11/26 07:02) — T8.17 (A): los callbacks auxiliares */
#include "os/ai.h"
#include "os/dsp.h"
#include "os/dsp_cola.h"
#include "os/gos.h"
#include "os/sonido.h"  /* T8.25 (A): gos_musyx_tic_gancho */
#include "musyx/mx_aux_hilo.h" /* RKO (03/12/26 15:00) — T9.12b-2 (B): D4 (la junta antes de la foto de la DSP) */
#include "os/sontraza.h"   /* RKO (22/11/26 20:17) — T8.18 (B): traza SV1 */

void DCFlushRange(void* addr, u32 len); /* os/aram.c */
/* hw_dspctrl.c (sin C en T8.9: el asm en el híbrido) */
void salBuildCommandList(void* dest, u32 nsDelay);

/* variables del DOL (las locales con su dirección: gnames) */
extern gu32 oldState_80277C68;
extern gu16 hwIrqLevel_80277C6C;
extern OSThreadQueue salWaitForDSPThreadQueue_80277C70;
extern gu32 salDspInitIsDone_80277C78;
extern gu32 salLastTick_80277C7C;
extern gu32 salLogicActive_80277C80;
extern gu32 salLogicIsWaiting_80277C84;
extern gu32 salDspIsDone_80277C88;
extern gu32 salAIBufferBase_80277C8C;
extern gu8 salAIBufferIndex;
extern gu32 userCallback_80277C94;     /* función de consola: el tic de MusyX (snd_handle_irq) */
extern DSPTaskInfoG dsp_task_802748C0;
extern u8 dram_image_80274920[0x2000];
extern u8 dspSlave[0x1EC0];            /* el microcódigo AX (.data) */
extern gu16 dspSlaveLength;
extern gu16 dspCmdFirstSize;           /* hw_dspctrl.c */
extern gu32 dspCmdList;
extern SynthInfo synthInfo;            /* synth.c */
/* RKO (19/11/26 13:15) — T8.14 (D): lo que copia salStartDsp a la cola del host (hw_dspctrl.c; mismos prototipos que mx_dspctrl.h) */
extern gu8 salNumVoices;
extern gu8 salMaxStudioNum;
extern gu32 dspVoice;                  /* DSPvoice* (salNumVoices × 0xF8 B, en el montón) */
extern DSPstudioinfo dspStudio[8];

#define DMA_BUFFER_LEN 0x280u

typedef void (*SalUserCallback)(void);

/* callUserCallback (en línea en el asm de salCallback y dspResumeCallback): el tic, con las interrupciones abiertas, si no está ya en curso */
static void call_user_callback(void) {
    if (salLogicActive_80277C80.v) return;
    salLogicActive_80277C80.v = 1;
    OSEnableInterrupts();
    if (gos_musyx_tic_gancho) gos_musyx_tic_gancho(0); /* RKO (24/11/26 09:26) — T8.25 (A): medida del host (os/sonido.h), NULL por defecto */
    GFNCALL(SalUserCallback, userCallback_80277C94.v)();
    if (gos_musyx_tic_gancho) gos_musyx_tic_gancho(1);
    OSDisableInterrupts();
    salLogicActive_80277C80.v = 0;
}

/* la interrupción de la AI DMA (local del DOL): el siguiente de los 4 búferes ((índice + 1) % 4, en dirección física) y el tic */
void salCallback_801FBF80(void) {
    u8 idx = (u8)((salAIBufferIndex.v + 1) % 4);

    salAIBufferIndex.v = idx;
    AIInitDMA(salAIBufferBase_80277C8C.v + 0x80000000u + idx * DMA_BUFFER_LEN, DMA_BUFFER_LEN);
    salLastTick_80277C7C.v = OSGetTick();
    if (salDspIsDone_80277C88.v) call_user_callback();
    else salLogicIsWaiting_80277C84.v = 1;
}

/* DSP_INIT (local del DOL) */
void dspInitCallback_801FC028(void* task) {
    (void)task;
    salDspIsDone_80277C88.v = 1;
    salDspInitIsDone_80277C78.v = 1;
}

/* DSP_RESUME (local del DOL): la lista acabó; si el tic esperaba a la DSP, ahora */
void dspResumeCallback_801FC038(void* task) {
    (void)task;
    gos_sontraza("DR", 1, task ? GADDR(task) : 0, 0, 0, 0);   /* RKO (22/11/26 20:17) — T8.18 (B): traza SV1 */
    salDspIsDone_80277C88.v = 1;
    if (salLogicIsWaiting_80277C84.v) {
        salLogicIsWaiting_80277C84.v = 0;
        call_user_callback();
    }
}

/* la tarea acabó (local del DOL; solo tras DSPCancelTask, que GNT4 no llama) */
void dspDoneCallback_801FC09C(void* task) {
    (void)task;
    OSWakeupThread(&salWaitForDSPThreadQueue_80277C70);
}

/* los 4 búferes de la AI DMA (0xA00 B, memoria física de los ganchos), el callback del tic y el primer bloque; 32 000 Hz para MusyX */
u32 salInitAi(u32 callback, u32 flags, gu32* outFreq) {
    void* p;

    (void)flags;
    p = salMallocPhysical(4 * DMA_BUFFER_LEN);
    salAIBufferBase_80277C8C.v = GADDR(p);
    if (p == NULL) return 0;
    memset(p, 0, 4 * DMA_BUFFER_LEN);
    DCFlushRange(DP(void, salAIBufferBase_80277C8C.v), 4 * DMA_BUFFER_LEN);
    salLogicIsWaiting_80277C84.v = 0;
    salDspIsDone_80277C88.v = 1;
    salAIBufferIndex.v = 1;
    salLogicActive_80277C80.v = 0;
    userCallback_80277C94.v = callback;
    AIRegisterDMACallback(salCallback_801FBF80);
    AIInitDMA(salAIBufferBase_80277C8C.v + 0x80000000u + salAIBufferIndex.v * DMA_BUFFER_LEN, DMA_BUFFER_LEN);
    synthInfo.numSamples = 0x20;
    outFreq->v = 32000;
    return 1;
}

/* el asm devuelve lo que deje AIStartDMA en r3 (void en el SDK): nadie lo mira (hwInit lo descarta) */
void salStartAi(void) { AIStartDMA(); }

/* el búfer que se rellena ahora: dos por delante del que suena (sin comprobar el puntero: el asm solo lo calcula) */
void* salAiGetDest(void) {
    u8 idx = (u8)((salAIBufferIndex.v + 2) % 4);
    return GP_RAW(void, salAIBufferBase_80277C8C.v + idx * DMA_BUFFER_LEN);
}

/* la tarea de la DSP (el AX de dspSlave en la IRAM, la DRAM en dram_image), su arranque, y la espera a DSP_INIT (ver la cabecera) */
u32 salInitDsp(u32 flags) {
    DSPTaskInfoG* t = &dsp_task_802748C0;

    (void)flags;
    t->iram_mmem_addr = GADDR(dspSlave);
    t->iram_length = dspSlaveLength.v;
    t->iram_addr = 0;
    t->dram_mmem_addr = GADDR(dram_image_80274920);
    t->dram_length = 0x2000;
    t->dram_addr = 0;
    t->dsp_init_vector = 0x10;
    t->dsp_resume_vector = 0x30;
    t->init_cb = GFNU(dspInitCallback_801FC028);
    t->res_cb = GFNU(dspResumeCallback_801FC038);
    t->done_cb = GFNU(dspDoneCallback_801FC09C);
    t->req_cb = 0;
    t->priority = 0;
    OSInitThreadQueue(&salWaitForDSPThreadQueue_80277C70);
    DSPInit();
    DSPAddTask((void*)t);
    salDspInitIsDone_80277C78.v = 0;
    hwEnableIrq();
    while (!salDspInitIsDone_80277C78.v) gos_espera_activa(); /* no es una llamada del DOL: ppcdiff no la ve */
    hwDisableIrq();
    return 1;
}

/* RKO (19/11/26 13:15) — T8.14 (D): LA COPIA A LA COLA DEL HOST (ADR 007, decisión técnica 7; os/dsp_cola.h). Lo que leería la DSP de verdad con esta lista:
 * la lista de órdenes entera (el búfer dspCmdList de 1024 u16 que reserva salInitDspCtrl: los trozos encadenados con MORE van seguidos dentro
 * de él), el _PB de cada voz de la DSP (dspVoice[i].pb, i < salNumVoices) y el _SPB de cada estudio (dspStudio[i].spb, i < salMaxStudioNum,
 * los que tienen). Solo se lee la RAM de consola (y solo dentro de MEM1: con punteros raros, p. ej. en ppcdiff, se omiten); nada se escribe
 * en ella ni en GOS_STATE, y nada de la cola vuelve a la simulación. La DSP virtual no cambia. */
#define CMDLIST_BYTES (1024u * 2u)
/* RKO (20/11/26 01:23) — T8.16 (A): audio/mx_lista.c lee changed[0] en +36 de cada DSPvoice de 248 B (DSP_TROZO_VOCES) */
GMEM_ASSERT_SIZE(DSPvoice, 248);

/* RKO (20/11/26 01:23) — T8.16 (A): HERRAMIENTA, el volcado de fotos para las pruebas del renderizador: SCON4_DSP_VOLCAR=fichero[:desde[:n]] escribe
 * en el fichero las fotos desde..desde+n-1 (por defecto 1 y 4000) tal cual las publica la cola: por foto «MXF1», numero (u64), tiempo (s64),
 * lista, tam_primera, n_trozos, bytes, recortada (u32), los n_trozos DspColaTrozo y los bytes de datos (en el orden del host). Lo lee
 * mx_lista_volcar (port/tools). Datos del juego: no se versionan. Solo lee la cola (después de publicar): la simulación no cambia. */
static struct { int estado; FILE* fp; unsigned long long desde, n; DspFoto* f; } dsp_volcado;
static void dsp_cola_volcar(u64 numero) {
    if (dsp_volcado.estado == 0) {
        const char* v = getenv("SCON4_DSP_VOLCAR");
        char ruta[512];
        const char* c;
        dsp_volcado.estado = 2;
        if (!v || !*v) return;
        dsp_volcado.desde = 1;
        dsp_volcado.n = 4000;
        c = strchr(v, ':');
        snprintf(ruta, sizeof ruta, "%.*s", c ? (int)(c - v) : (int)strlen(v), v);
        if (c) sscanf(c + 1, "%llu:%llu", &dsp_volcado.desde, &dsp_volcado.n);
        dsp_volcado.f = (DspFoto*)malloc(sizeof(DspFoto));
        dsp_volcado.fp = dsp_volcado.f ? fopen(ruta, "wb") : NULL;
        if (!dsp_volcado.fp) { fprintf(stderr, "SCON4_DSP_VOLCAR: no se puede abrir %s\n", ruta); return; }
        dsp_volcado.estado = 1;
    }
    if (dsp_volcado.estado != 1 || numero < dsp_volcado.desde) return;
    if (numero >= dsp_volcado.desde + dsp_volcado.n) {
        fclose(dsp_volcado.fp);
        dsp_volcado.estado = 2;
        return;
    }
    if (gos_dsp_cola_leer(numero, dsp_volcado.f) == 1) {
        DspFoto* f = dsp_volcado.f;
        fwrite("MXF1", 1, 4, dsp_volcado.fp);
        fwrite(&f->numero, 8, 1, dsp_volcado.fp);
        fwrite(&f->tiempo, 8, 1, dsp_volcado.fp);
        fwrite(&f->lista, 4, 1, dsp_volcado.fp);
        fwrite(&f->tam_primera, 4, 1, dsp_volcado.fp);
        fwrite(&f->n_trozos, 4, 1, dsp_volcado.fp);
        fwrite(&f->bytes, 4, 1, dsp_volcado.fp);
        fwrite(&f->recortada, 4, 1, dsp_volcado.fp);
        fwrite(f->trozo, sizeof(DspColaTrozo), f->n_trozos, dsp_volcado.fp);
        fwrite(f->datos, 1, f->bytes, dsp_volcado.fp);
        fflush(dsp_volcado.fp);
    }
}
/* RKO (20/11/26 01:57) — T8.16 (R): sitio para todo lo que se pide (lista + 64 PB + 8 SPB + dspVoice + 64 parches): si no cabe en la foto, lo
 * descarta gos_dsp_cola_meter y la marca «recortada» (antes, los parches de más se perdían aquí sin marca) */
/* RKO (20/11/26 07:02) — T8.17 (A): + 8 DSPstudioinfo y 16 estructuras de los auxiliares (DSP_TROZO_ESTUDIO / DSP_TROZO_AUX) */
#define FOTO_PIDE (1u + 64u + 8u + 8u + 16u + 1u + 64u)
/* RKO (20/11/26 07:02) — T8.17 (A): lo que lee audio/mx_aux.c de estas estructuras (big-endian, tal cual en la RAM de consola) */
_Static_assert(offsetof(DSPstudioinfo, auxA) == 0x30 && offsetof(DSPstudioinfo, auxB) == 0x3C && offsetof(DSPstudioinfo, state) == 0x50 &&
                   offsetof(DSPstudioinfo, type) == 0x54, "DSPstudioinfo: mx_aux.c");
GMEM_ASSERT_SIZE(SND_AUX_REVERBHI, 0x1E0);
GMEM_ASSERT_SIZE(SND_AUX_DELAY, 0x60);
_Static_assert(offsetof(SND_AUX_REVERBHI, rv.combCoef) == 0x16C && offsetof(SND_AUX_REVERBHI, rv.preDelayPtr) == 0x1B8 &&
                   offsetof(SND_AUX_REVERBHI, tempDisableFX) == 0x1C4 && offsetof(SND_AUX_DELAY, left) == 0x30, "aux: mx_aux.c");
/* RKO (20/11/26 07:02) — T8.17 (A): el auxiliar b (0 A, 1 B) del estudio st: su estructura user si hay callback (solo se lee) */
static u32 dsp_cola_aux(DspColaTrozo* t, u32 n, u32 st, u32 b, u32 handler, u32 user) {
    u32 tipo = DSP_AUX_OTRO, bytes = 0;
    void* f;

    if (handler == 0 || n >= FOTO_PIDE) return n;
    /* gfn_host_of y no GFNU: GFNU de una función sin dirección le daría una sintética (estado de la simulación) */
    f = gfn_host_of(handler);
    if (f == (void*)sndAuxCallbackReverbHI) tipo = DSP_AUX_REVERB_HI, bytes = (u32)sizeof(SND_AUX_REVERBHI);
    else if (f == (void*)sndAuxCallbackDelay) tipo = DSP_AUX_DELAY, bytes = (u32)sizeof(SND_AUX_DELAY);
    if (bytes != 0 && !gos_dsp_cola_en_mem1(user, bytes)) bytes = 0;
    t[n++] = (DspColaTrozo){DSP_TROZO_AUX, DSP_AUX_INDICE(st, b, tipo), user, bytes, 0};
    return n;
}
static void dsp_cola_foto(u32 list) {
    DspColaTrozo t[FOTO_PIDE];
    u32 n = 0, i, nv = salNumVoices.v, vb = dspVoice.v, ns = salMaxStudioNum.v;

    t[n++] = (DspColaTrozo){DSP_TROZO_LISTA, 0, list, CMDLIST_BYTES, 0};
    if (gos_dsp_cola_en_mem1(vb, nv * (u32)sizeof(DSPvoice)))
        for (i = 0; i < nv && n < FOTO_PIDE; i++)
            t[n++] = (DspColaTrozo){DSP_TROZO_PB, i, DP(DSPvoice, vb + i * (u32)sizeof(DSPvoice))->pb, (u32)sizeof(_PB), 0};
    for (i = 0; i < ns && i < 8 && n < FOTO_PIDE; i++)
        if (dspStudio[i].spb != 0) t[n++] = (DspColaTrozo){DSP_TROZO_SPB, i, dspStudio[i].spb, (u32)sizeof(_SPB), 0};
    /* RKO (20/11/26 07:02) — T8.17 (A): los estudios y las estructuras de sus auxiliares (la reverb HI y el eco de GNT4: sus parámetros y el estado de sus
     * punteros, que la simulación avanza igual que la consola aunque sus búferes estén a cero; el host hace el efecto con ellos) */
    for (i = 0; i < ns && i < 8 && n < FOTO_PIDE; i++) {
        DSPstudioinfo* sp = &dspStudio[i];
        if (sp->spb == 0) continue;
        t[n++] = (DspColaTrozo){DSP_TROZO_ESTUDIO, i, GADDR(sp), (u32)sizeof(DSPstudioinfo), 0};
        n = dsp_cola_aux(t, n, i, 0, sp->auxAHandler, sp->auxAUser);
        n = dsp_cola_aux(t, n, i, 1, sp->auxBHandler, sp->auxBUser);
    }
    /* RKO (20/11/26 01:20) — T8.16 (A): el array dspVoice (changed[0] sigue intacto aquí: snd_handle_irq lo pone a 0 después) y los datos de parche de
     * cada voz con órdenes de actualización (4 B por orden: la suma de pb->update.updNum[0..4]), que la DSP lee con su PB. Solo se lee. */
    if (n < FOTO_PIDE && gos_dsp_cola_en_mem1(vb, nv * (u32)sizeof(DSPvoice)))
        t[n++] = (DspColaTrozo){DSP_TROZO_VOCES, 0, vb, nv * (u32)sizeof(DSPvoice), 0};
    if (gos_dsp_cola_en_mem1(vb, nv * (u32)sizeof(DSPvoice)))
        for (i = 0; i < nv && n < FOTO_PIDE; i++) {
            DSPvoice* d = DP(DSPvoice, vb + i * (u32)sizeof(DSPvoice));
            u32 k, nu = 0;
            if (!gos_dsp_cola_en_mem1(d->pb, (u32)sizeof(_PB))) continue;
            for (k = 0; k < 5; k++) nu += DP(_PB, d->pb)->update.updNum[k];
            if (nu > 0x20) nu = 0x20; /* el búfer de parche es de 0x80 B (salInitDspCtrl) */
            if (nu != 0) t[n++] = (DspColaTrozo){DSP_TROZO_PARCHE, i, d->patchData, nu * 4u, 0};
        }
    dsp_cola_volcar(gos_dsp_cola_meter(list, dspCmdFirstSize.v, n, t)); /* RKO (20/11/26 01:23) — T8.16 (A): el volcado (herramienta) */
}

/* la lista de órdenes del bloque (salBuildCommandList, con el retardo de arranque) y salStartDsp en línea: el correo 0xBABE0000 | tamaño
 * y luego la dirección, esperando a que la DSP lea cada uno. RKO (19/11/26 13:15) — T8.14 (D): y antes del correo, la copia a la cola del host */
void salCtrlDsp(void* dest) {
    u32 list;

    gos_sontraza("DL", 1, GADDR(dest), 0, 0, 0);   /* RKO (22/11/26 20:17) — T8.18 (B): traza SV1 */

    salBuildCommandList(dest, salGetStartDelay());
    list = dspCmdList.v;
    salDspIsDone_80277C88.v = 0;
    PPCSync();
    mx_aux_hilo_juntar_tic(); /* RKO (03/12/26 15:00) — T9.12b-2 (B): D4: los auxiliares del tic anterior (hilo «scon4-aux») acaban antes de la foto, que copia su «user» */
    dsp_cola_foto(list); /* no es una llamada del DOL: ppcdiff no la ve */
    DSPSendMailToDSP(dspCmdFirstSize.v | 0xBABE0000u);
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(list);
    while (DSPCheckMailToDSP()) {
    }
}

/* OSTicksToMicroseconds(OSGetTick() - salLastTick), con el reloj del bus de 0x800000F8 como el asm: ticks · 8 / (reloj / 4 / 125 000) */
u32 salGetStartDelay(void) {
    u32 t = OSGetTick();
    u32 div = (u32)(((u64)(DP(gu32, 0x800000F8u)->v >> 2) * 0x431BDE83u) >> 32) >> 15;

    return ((t - salLastTick_80277C7C.v) << 3) / div;
}

void hwInitIrq(void) {
    oldState_80277C68.v = (u32)OSDisableInterrupts();
    hwIrqLevel_80277C6C.v = 1;
}

void hwEnableIrq(void) {
    if (--hwIrqLevel_80277C6C.v == 0) OSRestoreInterrupts((int)oldState_80277C68.v);
}

void hwDisableIrq(void) {
    if (hwIrqLevel_80277C6C.v++ == 0) oldState_80277C68.v = (u32)OSDisableInterrupts();
}

void hwIRQEnterCritical(void) { OSDisableInterrupts(); }

void hwIRQLeaveCritical(void) { OSEnableInterrupts(); }
