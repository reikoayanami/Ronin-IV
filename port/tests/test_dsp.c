/* RKO (18/11/26 20:46) — T8.9 (C): el SDK de la DSP (port/src/os/dsp.c), la DSP virtual (dsp_virtual.c, os/dsp.h) y hw_dolphin.c de MusyX (la capa de la AI
 * y la DSP), sobre el DOL de la ISO. Leen y escriben registros (MMIO), así que ppcdiff no llega: esta es su prueba de comportamiento.
 *   - APAGADO (gos_musyx() == 0): gos_init no escribe GOS_STATE + 0x500-0x57F y DSPInit hace lo de T8.5 (colas a 0 e init_flag) sin tocar la DSP
 *     virtual; con el sonido encendido y MusyX en shim, igual;
 *   - la DSP virtual: la ROM con 0x8071FEED, los 10 correos de arranque, DSP_INIT a +DSP_LAT_ARRANQUE con la interrupción (init_cb), cada
 *     lista (0xBABE0000 | tamaño + dirección) con DSP_RESUME a +DSP_LAT_LISTA (res_cb), el buzón CPU→DSP siempre vacío, el DSPCR (DSPINT
 *     reconocido), correos raros contados, las alarmas con las interrupciones cerradas y el estado del hilo intacto al volver;
 *   - la cola de tareas: __DSP_insert_task por prioridad (al principio, en medio, al final) y __DSP_remove_task (primera, última, en medio);
 *   - hw_dolphin: salInitDsp (la tarea en dsp_task, DSPInit, el arranque y la espera activa a DSP_INIT: DSP_LAT_ARRANQUE redondeado a busy
 *     ticks), salInitAi (búferes, índice 1, el primer bloque, 32000 Hz, numSamples), salStartAi y el tic: salCallback → el callback con las
 *     interrupciones abiertas → salCtrlDsp (lista y correos) → DSP_RESUME; el tic que espera a la DSP (salLogicIsWaiting); salGetStartDelay;
 *     salAiGetDest; hwInitIrq/hwEnableIrq/hwDisableIrq anidados; 1 s de tics sin correos raros. Argumento: la ISO (77 si no está). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/sdk.h"
#include "guestmem.h"
#include "musyx/mx_dolphin.h"
#include "musyx/mx_port.h"
#include "os/ai.h"
#include "os/dsp.h"
#include "os/gos.h"
#include "os/sonido.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define G32(a) (((gu32*)gmem_host(a))->v)

#define DTHREAD 0x80900000u
#define TAREA   0x80910000u /* DSPTaskInfo de prueba (0x50 B cada una) */
#define TAREA2  0x80910100u
#define TAREA3  0x80910200u
#define MONTON  0x80A00000u /* lo que da el gancho de memoria */
#define LISTA   0x80920000u

/* variables del DOL */
#define DSP_INIT_FLAG 0x80277708u
#define DSP_CURR      0x80277724u
#define DSP_FIRST     0x80277720u
#define DSP_LAST      0x8027771Cu
#define DSP_TASK      0x802748C0u /* dsp_task de hw_dolphin.c */
#define SAL_INITDONE  0x80277C78u
#define SAL_LASTTICK  0x80277C7Cu
#define SAL_ACTIVE    0x80277C80u
#define SAL_WAITING   0x80277C84u
#define SAL_DONE      0x80277C88u
#define SAL_BASE      0x80277C8Cu
#define SAL_INDEX     0x80277C90u
#define SAL_USERCB    0x80277C94u
#define HW_OLDSTATE   0x80277C68u
#define HW_LEVEL      0x80277C6Cu
extern gu32 salHooks[3];
extern gu16 dspCmdFirstSize;
extern gu32 dspCmdList;
extern SynthInfo synthInfo;

static void arrancar(int musyx) {
    gos_sonido_fijar(1);
    gos_musyx_fijar(musyx);
    memset(gmem_host(DTHREAD), 0, 0x400);
    gos_init(DTHREAD);
}

/* ---- callbacks de prueba (funciones del port: direcciones sintéticas) ---- */
static int n_init, n_res, n_req, n_done, irq_en_cb;
static u32 ult_tarea;
static void cb_init(void* t) { n_init++, ult_tarea = GADDR(t); irq_en_cb = OSDisableInterrupts(); }
static void cb_res(void* t) { n_res++, ult_tarea = GADDR(t); }
static void cb_req(void* t) { n_req++, (void)t; }
static void cb_done(void* t) { n_done++, (void)t; }

static void tarea(u32 a, u32 prio) {
    DSPTaskInfoG* t = gmem_host(a);
    memset(t, 0, sizeof *t);
    t->priority = prio;
    t->iram_mmem_addr = 0x80220B00u;
    t->iram_length = 0x1EC0;
    t->dram_mmem_addr = 0x80274920u;
    t->dram_length = 0x2000;
    t->dsp_init_vector = 0x10;
    t->dsp_resume_vector = 0x30;
    t->init_cb = GFNU(cb_init);
    t->res_cb = GFNU(cb_res);
    t->done_cb = GFNU(cb_done);
    t->req_cb = GFNU(cb_req);
}

/* ------------------------------------------------------------------------------------------------ apagado ---- */
static void apagado(void) {
    static u8 antes[0x80];
    memset(gmem_host(DSP_STATE), 0xA5, 0x80);
    memcpy(antes, gmem_host(DSP_STATE), 0x80);
    G32(DSP_INIT_FLAG) = 0;
    G32(DSP_CURR) = G32(DSP_FIRST) = G32(DSP_LAST) = 0x12345678u;
    arrancar(0);
    CHECK(gos_musyx() == 0);
    DSPInit();
    CHECK(G32(DSP_INIT_FLAG) == 1 && G32(DSP_CURR) == 0 && G32(DSP_FIRST) == 0 && G32(DSP_LAST) == 0);
    DSPInit(); /* ya iniciada */
    CHECK(memcmp(antes, gmem_host(DSP_STATE), 0x80) == 0); /* ni gos_dsp_reset ni DSPInit tocan la DSP virtual */
}

/* ------------------------------------------------------------------------------------- la DSP virtual ---- */
static OSTime t_arranque;
static void main_dsp(void) {
    DspVirtual* d = gos_dsp();
    OSTime t0;
    int e;

    CHECK(d->fase == DSP_FASE_ROM && DSPCheckMailFromDSP() == 1 && DSPCheckMailToDSP() == 0);
    G32(DSP_INIT_FLAG) = 0;
    DSPInit();
    CHECK(G32(DSP_INIT_FLAG) == 1 && (gos_dsp_leer(5) & 0x8ACu) == 0x800u);
    tarea(TAREA, 0);
    n_init = n_res = 0;
    t0 = OSGetTime();
    CHECK(DSPAddTask(gmem_host(TAREA)) == gmem_host(TAREA));
    /* __DSP_boot_task: leyó el 0x8071FEED (buzón vacío) y mandó los 10 correos */
    CHECK(DSPCheckMailFromDSP() == 0 && d->n_arranque == 10 && d->iram == 0x80220B00u && d->iram_len == 0x1EC0 && d->vector == 0x10);
    CHECK(d->raros == 0 && d->evento == DSP_EV_INIT && G32(DSP_CURR) == TAREA && G32(DSP_FIRST) == TAREA);
    CHECK(((DSPTaskInfoG*)gmem_host(TAREA))->state == 0 && ((DSPTaskInfoG*)gmem_host(TAREA))->flags == 1);
    /* con busy ticks de 1024 y las interrupciones abiertas: el OSRestoreInterrupts de DSPAddTask (+1024), la alarma de DSP_INIT armada a
     * t0 + 1024 + 3000 y el de su armado (+1024); la espera activa llega en 3072 y 4096 ≥ 4024 */
    while (n_init == 0) gos_espera_activa();
    t_arranque = OSGetTime() - t0;
    CHECK(t_arranque == 4 * 1024);
    CHECK(n_init == 1 && ult_tarea == TAREA && irq_en_cb == 0); /* la callback, con las interrupciones cerradas */
    CHECK(d->fase == DSP_FASE_AX && d->evento == DSP_EV_NADA && d->interrupciones == 1);
    CHECK(((DSPTaskInfoG*)gmem_host(TAREA))->state == 1 && (gos_dsp_leer(5) & 0x80u) == 0 && DSPCheckMailFromDSP() == 0);
    e = OSDisableInterrupts();
    CHECK(e == 1); /* el hilo sigue con las interrupciones abiertas */
    OSRestoreInterrupts(e);

    /* una lista: DSP_RESUME a +3000 exactos (gos_advance sin busy ticks) */
    gos_set_busy_ticks(0);
    e = OSDisableInterrupts();
    DSPSendMailToDSP(0xBABE0040u);
    CHECK(DSPCheckMailToDSP() == 0 && d->cabecera == 0xBABE0040u && d->evento == DSP_EV_NADA);
    DSPSendMailToDSP(LISTA);
    CHECK(DSPCheckMailToDSP() == 0 && d->cabecera == 0 && d->lista == LISTA && d->listas == 1 && d->evento == DSP_EV_RESUME);
    OSRestoreInterrupts(e);
    gos_advance(DSP_LAT_LISTA - 1);
    CHECK(n_res == 0);
    gos_advance(1);
    CHECK(n_res == 1 && ult_tarea == TAREA && d->interrupciones == 2 && DSPCheckMailFromDSP() == 0);
    /* correos raros: sin cabecera en el AX, o una lista con otra en curso */
    DSPSendMailToDSP(0x12345678u);
    CHECK(d->raros == 1 && d->evento == DSP_EV_NADA);
    DSPSendMailToDSP(0xBABE0010u);
    DSPSendMailToDSP(LISTA);
    DSPSendMailToDSP(0xBABE0010u);
    DSPSendMailToDSP(LISTA + 0x20);
    CHECK(d->raros == 2 && d->listas == 3);
    gos_advance(DSP_LAT_LISTA);
    CHECK(n_res == 2); /* la segunda pisó a la primera: una sola respuesta */
    gos_set_busy_ticks(1024);
}

/* ------------------------------------------------------------------- __DSPHandler: la máquina de tareas ---- */
/* el correo que «da» la DSP (sin la DSP virtual: para las ramas que el AX de MusyX no usa) y la interrupción */
#define DSP_RUDE      0x80277714u
#define DSP_RUDE_PEND 0x80277710u
static DspVirtual* dv;
static u32 correos0;
static void dar(u32 mail) {
    dv->de_dsp_hi = (u16)((mail >> 16) | 0x8000u);
    dv->de_dsp_lo = (u16)mail;
    correos0 = dv->raros; /* en la fase AX, cada correo de tarea cuenta como raro: así se cuentan */
    __DSPHandler(7, NULL);
}
static u32 enviados(void) { return dv->raros - correos0; }
static DSPTaskInfoG* T_(u32 a) { return gmem_host(a); }
static void cola3(u32 curr, int con_next) { /* TAREA → TAREA2 (→ TAREA3) */
    tarea(TAREA, 0), tarea(TAREA2, 1), tarea(TAREA3, 2);
    T_(TAREA)->next = TAREA2, T_(TAREA2)->prev = TAREA;
    if (con_next) T_(TAREA2)->next = TAREA3, T_(TAREA3)->prev = TAREA2;
    T_(TAREA)->flags = T_(TAREA2)->flags = T_(TAREA3)->flags = 1;
    T_(TAREA2)->state = 1, T_(TAREA2)->dram_addr = 0x1234;
    T_(TAREA3)->dram_addr = 0x5678;
    G32(DSP_FIRST) = TAREA, G32(DSP_LAST) = con_next ? TAREA3 : TAREA2, G32(DSP_CURR) = curr;
    G32(DSP_RUDE) = 0, G32(DSP_RUDE_PEND) = 0;
    n_init = n_res = n_req = n_done = 0;
}
static void manejador(void) {
    dv = gos_dsp();
    CHECK(dv->fase == DSP_FASE_AX);
    /* DSPINT se reconoce (escribiendo 1) y AIDINT/ARINT se quedan (se escriben a 0) */
    cola3(TAREA, 0);
    dv->dspcr = 0xA8;
    dar(0xDCD10004u);
    CHECK(n_req == 1 && dv->dspcr == 0x28 && enviados() == 0 && DSPCheckMailFromDSP() == 0);
    /* desconocido: nada */
    cola3(TAREA, 0);
    dar(0xDCD10009u);
    CHECK(n_req + n_res + n_init + n_done == 0 && enviados() == 0 && G32(DSP_CURR) == TAREA);
    /* DCD10002 (cede): sin siguiente y la primera → sigue (CDD10003) y res_cb */
    cola3(TAREA, 0);
    T_(TAREA)->next = 0;
    dar(0xDCD10002u);
    CHECK(enviados() == 1 && dv->ultimo == 0xCDD10003u && n_res == 1 && ult_tarea == TAREA && G32(DSP_CURR) == TAREA);
    /* sin siguiente y no es la primera → cambia a la primera (CDD10001 + __DSP_exec_task: 3 + 3 + 4 correos, la primera nueva) */
    cola3(TAREA2, 0);
    dar(0xDCD10002u);
    CHECK(enviados() == 11 && dv->ultimo == 0 && T_(TAREA2)->state == 2 && G32(DSP_CURR) == TAREA && n_res == 0);
    /* con siguiente → a la siguiente (que ya corrió: vector de reanudación, acaba con su dram_addr) */
    cola3(TAREA, 0);
    dar(0xDCD10002u);
    CHECK(enviados() == 11 && dv->ultimo == 0x1234u && T_(TAREA)->state == 2 && G32(DSP_CURR) == TAREA2);
    /* tarea «grosera» pendiente y es la actual → CDD10003, se olvida y res_cb */
    cola3(TAREA2, 0);
    G32(DSP_RUDE) = TAREA2, G32(DSP_RUDE_PEND) = 1;
    dar(0xDCD10002u);
    CHECK(enviados() == 1 && dv->ultimo == 0xCDD10003u && n_res == 1 && G32(DSP_RUDE) == 0 && G32(DSP_RUDE_PEND) == 0);
    /* pendiente y es otra → a ella */
    cola3(TAREA, 0);
    G32(DSP_RUDE) = TAREA2, G32(DSP_RUDE_PEND) = 1;
    dar(0xDCD10002u);
    CHECK(enviados() == 11 && dv->ultimo == 0x1234u && T_(TAREA)->state == 2 && G32(DSP_CURR) == TAREA2 && G32(DSP_RUDE_PEND) == 0);
    /* DCD10003 (acaba) con la grosera pendiente → done_cb, CDD10001, exec(NULL, grosera), quita la actual */
    cola3(TAREA, 0);
    G32(DSP_RUDE) = TAREA2, G32(DSP_RUDE_PEND) = 1;
    dar(0xDCD10003u);
    CHECK(n_done == 1 && enviados() == 11 && dv->ultimo == 0x1234u && G32(DSP_CURR) == TAREA2 && G32(DSP_FIRST) == TAREA2);
    CHECK(T_(TAREA)->state == 3 && T_(TAREA)->flags == 0 && G32(DSP_RUDE) == 0 && G32(DSP_RUDE_PEND) == 0);
    /* sin siguiente y la primera (la única) → done_cb, CDD10002, acabada y fuera */
    cola3(TAREA, 0);
    T_(TAREA)->next = 0, G32(DSP_LAST) = TAREA;
    dar(0xDCD10003u);
    CHECK(n_done == 1 && enviados() == 1 && dv->ultimo == 0xCDD10002u && T_(TAREA)->state == 3 && G32(DSP_FIRST) == 0);
    /* sin siguiente y no es la primera → a la primera y quita la última */
    cola3(TAREA2, 0);
    dar(0xDCD10003u);
    CHECK(n_done == 1 && enviados() == 11 && dv->ultimo == 0 && G32(DSP_CURR) == TAREA && G32(DSP_LAST) == TAREA);
    CHECK(T_(TAREA2)->state == 3 && T_(TAREA)->next == 0);
    /* con siguiente → a ella (nueva: acaba con 0) y quita la anterior (curr->prev, leído después de cambiar curr) */
    cola3(TAREA2, 1);
    dar(0xDCD10003u);
    CHECK(n_done == 1 && enviados() == 11 && dv->ultimo == 0 && G32(DSP_CURR) == TAREA3 && T_(TAREA)->next == TAREA3 && T_(TAREA2)->state == 3);
    /* cancelada (flags bit 1) y DCD10002 → como DCD10003 */
    cola3(TAREA, 0);
    T_(TAREA)->next = 0, G32(DSP_LAST) = TAREA, T_(TAREA)->flags = 3;
    dar(0xDCD10002u);
    CHECK(n_done == 1 && n_res == 0 && dv->ultimo == 0xCDD10002u && G32(DSP_FIRST) == 0);
    /* DCD10000 y DCD10001 con la tarea actual */
    cola3(TAREA2, 0);
    T_(TAREA2)->state = 0;
    dar(0xDCD10000u);
    CHECK(n_init == 1 && ult_tarea == TAREA2 && T_(TAREA2)->state == 1);
    dar(0xDCD10001u);
    CHECK(n_res == 1 && ult_tarea == TAREA2);
}

/* ------------------------------------------------------------------------------------- cola de tareas ---- */
static u32 cola(u32 v[4]) {
    u32 n = 0, t;
    for (t = G32(DSP_FIRST); t != 0 && n < 4; t = ((DSPTaskInfoG*)gmem_host(t))->next) v[n++] = t;
    return n;
}
static void cola_tareas(void) {
    u32 v[4];
    G32(DSP_FIRST) = G32(DSP_LAST) = G32(DSP_CURR) = 0;
    tarea(TAREA, 5), tarea(TAREA2, 2), tarea(TAREA3, 9);
    __DSP_insert_task(gmem_host(TAREA));
    CHECK(G32(DSP_CURR) == TAREA && cola(v) == 1);
    __DSP_insert_task(gmem_host(TAREA2)); /* prioridad menor: delante */
    CHECK(cola(v) == 2 && v[0] == TAREA2 && v[1] == TAREA && G32(DSP_LAST) == TAREA);
    __DSP_insert_task(gmem_host(TAREA3)); /* mayor: al final */
    CHECK(cola(v) == 3 && v[2] == TAREA3 && G32(DSP_LAST) == TAREA3 && ((DSPTaskInfoG*)gmem_host(TAREA3))->prev == TAREA);
    __DSP_remove_task(gmem_host(TAREA)); /* en medio */
    CHECK(cola(v) == 2 && v[0] == TAREA2 && v[1] == TAREA3 && G32(DSP_CURR) == TAREA3 && ((DSPTaskInfoG*)gmem_host(TAREA))->state == 3);
    __DSP_remove_task(gmem_host(TAREA3)); /* la última */
    CHECK(cola(v) == 1 && G32(DSP_LAST) == TAREA2 && G32(DSP_CURR) == TAREA2);
    __DSP_remove_task(gmem_host(TAREA2)); /* la única */
    CHECK(G32(DSP_FIRST) == 0 && G32(DSP_LAST) == 0 && G32(DSP_CURR) == 0);
}

/* ------------------------------------------------------------------------------------------ hw_dolphin ---- */
static u32 monton;
static void* gancho_malloc(u32 n) {
    void* p = gmem_host(monton);
    monton += (n + 31) & ~31u;
    return p;
}
static void gancho_free(void* p) { (void)p; }
static int n_tic, tic_irq, n_lista;
static u32 tic_delay;
/* hw_dspctrl.c no tiene C en T8.9: la de la prueba gana al stub débil */
void salBuildCommandList(void* dest, u32 nsDelay);
void salBuildCommandList(void* dest, u32 nsDelay) {
    (void)dest;
    tic_delay = nsDelay;
    n_lista++;
    dspCmdFirstSize.v = 0x40;
    dspCmdList.v = LISTA;
}
static void tic(void) {
    int e = OSDisableInterrupts();
    tic_irq = e; /* el tic corre con las interrupciones abiertas */
    OSRestoreInterrupts(e);
    n_tic++;
    hwIRQEnterCritical();
    salCtrlDsp(salAiGetDest());
    hwIRQLeaveCritical();
}
static void main_dolphin(void) {
    DspVirtual* d = gos_dsp();
    gu32 frq;
    OSTime t0;
    int e;

    /* hwInit: hwInitIrq, salInitAi, salInitDsp, hwEnableIrq, salStartAi */
    hwInitIrq();
    CHECK(G32(HW_OLDSTATE) == 1 && ((gu16*)gmem_host(HW_LEVEL))->v == 1);
    hwDisableIrq(); /* anidado: no toca oldState */
    G32(HW_OLDSTATE) = 1;
    CHECK(((gu16*)gmem_host(HW_LEVEL))->v == 2);
    hwEnableIrq();
    CHECK(((gu16*)gmem_host(HW_LEVEL))->v == 1 && OSDisableInterrupts() == 0); /* sigue cerrado */
    synthInfo.numSamples = 0;
    memset(gmem_host(MONTON), 0x77, 0xA00);
    CHECK(salInitAi(GFNU(tic), 0, &frq) == 1);
    CHECK(G32(SAL_BASE) == MONTON && frq.v == 32000 && synthInfo.numSamples == 0x20 && ((u8*)gmem_host(SAL_INDEX))[0] == 1);
    CHECK(G32(SAL_DONE) == 1 && G32(SAL_WAITING) == 0 && G32(SAL_ACTIVE) == 0 && G32(SAL_USERCB) == GFNU(tic));
    CHECK(((u8*)gmem_host(MONTON))[0] == 0 && ((u8*)gmem_host(MONTON))[0x9FF] == 0);
    CHECK(AIGetDMAStartAddr() == ((MONTON + 0x280) & 0x03FFFFFFu) && AIGetDMALength() == 0x280);
    CHECK(GADDR(salAiGetDest()) == MONTON + 3 * 0x280);
    t0 = OSGetTime();
    CHECK(salInitDsp(0) == 1);
    CHECK(OSGetTime() - t0 == 3 * 1024 && G32(SAL_INITDONE) == 1 && G32(SAL_DONE) == 1 && d->fase == DSP_FASE_AX);
    {
        DSPTaskInfoG* t = gmem_host(DSP_TASK);
        CHECK(t->iram_mmem_addr == 0x80220B00u && t->iram_length == 0x1EC0 && t->dram_mmem_addr == 0x80274920u && t->dram_length == 0x2000);
        CHECK(t->dsp_init_vector == 0x10 && t->dsp_resume_vector == 0x30 && t->init_cb == 0x801FC028u && t->res_cb == 0x801FC038u);
        CHECK(t->done_cb == 0x801FC09Cu && t->req_cb == 0 && t->priority == 0 && t->state == 1 && d->iram == 0x80220B00u);
    }
    CHECK(((gu16*)gmem_host(HW_LEVEL))->v == 1); /* salInitDsp deja el nivel como estaba */
    hwEnableIrq(); /* el de hwInit: abre */
    e = OSDisableInterrupts();
    CHECK(e == 1);
    OSRestoreInterrupts(e);
    gos_set_busy_ticks(0); /* desde aquí, el tiempo solo con gos_advance */
    salStartAi();
    CHECK(AIGetDMAEnableFlag() == 1);

    /* el primer tic: la interrupción de arranque (17 ticks) → salCallback → el tic → salCtrlDsp → lista → DSP_RESUME */
    n_tic = n_lista = 0;
    gos_advance(AI_DMA_IRQ_LATENCIA);
    CHECK(n_tic == 1 && n_lista == 1 && tic_irq == 1 && tic_delay == 0 && ((u8*)gmem_host(SAL_INDEX))[0] == 2);
    CHECK(G32(SAL_DONE) == 0 && d->listas == 1 && d->lista == LISTA && d->evento == DSP_EV_RESUME && G32(SAL_LASTTICK) == (u32)OSGetTime());
    CHECK(AIGetDMAStartAddr() == ((MONTON + 2 * 0x280) & 0x03FFFFFFu));
    gos_advance(DSP_LAT_LISTA);
    CHECK(G32(SAL_DONE) == 1 && n_tic == 1 && G32(SAL_ACTIVE) == 0);
    e = OSDisableInterrupts();
    CHECK(e == 1); /* tras la interrupción, el hilo sigue como estaba */
    OSRestoreInterrupts(e);
    /* salGetStartDelay: µs desde el último salCallback (40,5 ticks/µs) */
    G32(SAL_LASTTICK) = (u32)OSGetTime() - 40500u;
    CHECK(salGetStartDelay() == 1000);
    G32(SAL_LASTTICK) = (u32)OSGetTime();
    /* el tic que espera a la DSP: salCallback con la lista anterior sin acabar → salLogicIsWaiting; DSP_RESUME lo lanza */
    G32(SAL_DONE) = 0;
    salCallback_801FBF80();
    CHECK(n_tic == 1 && G32(SAL_WAITING) == 1 && ((u8*)gmem_host(SAL_INDEX))[0] == 3);
    dspResumeCallback_801FC038(NULL);
    CHECK(n_tic == 2 && G32(SAL_WAITING) == 0 && G32(SAL_DONE) == 0 && n_lista == 2);
    gos_advance(DSP_LAT_LISTA);
    CHECK(G32(SAL_DONE) == 1);
    /* 1 s de tics con su DMA: una lista por bloque, ningún correo raro, el índice da vueltas de 4 */
    {
        int tics = n_tic, listas = (int)d->listas;
        gos_advance(40500000);
        CHECK(n_tic - tics >= 199 && n_tic - tics <= 201 && (int)d->listas - listas == n_tic - tics && d->raros == 0);
        CHECK(n_lista == n_tic && G32(SAL_WAITING) == 0);
    }
    gos_set_busy_ticks(1024);
}

int main(int argc, char** argv) {
    BootState bs;
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    if (boot_from_iso(argv[1], &bs) != 0) return 77;
    apagado();
    arrancar(1);
    CHECK(gos_musyx() == 1);
    gos_set_busy_ticks(1024);
    gos_run_main(main_dsp);
    manejador();
    cola_tareas();
    /* hw_dolphin con la DSP virtual recién encendida y los ganchos de memoria de la prueba */
    arrancar(1);
    G32(DSP_INIT_FLAG) = 0;
    G32(DSP_FIRST) = G32(DSP_LAST) = G32(DSP_CURR) = 0;
    monton = MONTON;
    salHooks[0].v = GFNU(gancho_malloc), salHooks[1].v = GFNU(gancho_malloc), salHooks[2].v = GFNU(gancho_free);
    memset(gmem_host(0x80277680u), 0, 0x40); /* .sbss de ai.c */
    G32(0x800000F8u) = 162000000u;           /* reloj del bus (salGetStartDelay) */
    AIInit(NULL);
    gos_set_busy_ticks(1024);
    gos_run_main(main_dolphin);
    gos_set_busy_ticks(0);
    printf("test_dsp: arranque de la DSP en %lld ticks\n", (long long)t_arranque);
    if (fails) {
        fprintf(stderr, "test_dsp: %d fallos\n", fails);
        return 1;
    }
    printf("test_dsp: OK\n");
    return 0;
}
