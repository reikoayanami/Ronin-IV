/* RKO (26/09/26 13:55) — T4.4: SO determinista del port. Planificador, colas y prioridades adaptados de
 * zeldaret/tp libs/dolphin/src/os/OSThread.c y OSAlarm.c (CC0, ver docs/PROVENANCE.md): mismo algoritmo que el SDK,
 * con estas sustituciones:
 *   OSSaveContext/OSLoadContext → coro_switch (corrutinas, pila del port en RAM de consola);
 *   decrementador/reloj real    → tiempo virtual (gos_advance y bucle ocioso);
 *   bucle ocioso con interrupciones → adelantar el tiempo hasta la siguiente alarma, o gos_idle_hook.
 * Las estructuras del SO viven en RAM de consola (DISC_STRUCT); los punteros entre ellas son direcciones de consola.
 * Estado interno en RAM de consola (RunQueue) en GOS_STATE, por encima de las pilas de corrutina. */
#include "os/gos.h"
#include "os/tarjeta.h" /* RKO (15/11/26 14:23) — T8.4 (B): gos_tarjeta_reset */
#include "os/dsp.h"     /* RKO (18/11/26 20:35) — T8.9 (C): gos_dsp_reset */

#include "guest/ppcfp.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "coro.h"
#include "guestfn.h"
#include "guestmem.h"

#define GOS_STATE           0x81FF0000u /* libre: las 31 pilas acaban en 0x81FDF000 */
#define OS_ACTIVE_QUEUE     0x800000DCu /* __OSActiveThreadQueue */
#define OS_CURRENT_THREAD   0x800000E4u /* __OSCurrentThread */

#define T(g)  DP(OSThread, g)
#define A(g)  DP(OSAlarm, g)
#define G(p)  GADDR(p)

typedef struct DISC_STRUCT BeWord {
    gmem_u32 v;
} BeWord;

/* ---------------------------------------------------------------- estado ---- */
static OSThreadQueue* RunQueue;       /* [32] en GOS_STATE */
static u32 RunQueueBits;
static int RunQueueHint;
static s32 Reschedule;
static int in_interrupt;              /* dentro de un manejador de alarma */
static int irq_enabled = 1;
static OSTime now;
static u32 alarm_head, alarm_tail;
static u32 default_thread;
int (*gos_idle_hook)(void);

/* RKO (22/10/26 16:01) — T7.1: caché del modo NI. FPSCR.NI del juego (ppcfp.h: PPC_GET_NI lo lee en cada PPC_FRSP,
 * PPC_FMADDS…) es estado del SO del port, como `now`: sin punteros del host, lo serializa el rollback con lo demás.
 * Una sola variable para todos los hilos: el SDK lo fija una vez (OSInit → PPCSetFpNonIEEEMode) antes de crear hilos y el
 * juego no vuelve a tocarlo (fuera de OSInit, solo escriben el FPSCR el cambio de contexto de la FPU y los manejadores de
 * error de OSError, que el port no usa); las corrutinas siguen heredando del creador el «flush to zero» del host
 * (coro.c), que así coincide con la variable en todos los hilos. Antes de T7.1, NI se leía del MXCSR (ADR 004). */
int gos_fp_ni;

/* «Flush to zero» del host: resultados subnormales de las operaciones de C → ±0, lo que FPSCR.NI hace en Gekko.
 * RKO (05/11/26 17:45) — T7.14 (A): lo de cada arquitectura (MXCSR, FPCR, FPSCR) pasa a coro.c (coro_ftz), con el resto de lo que
 * depende de la CPU, para que gos_host_call (gos_host.c) lo use sin enlazar este fichero. */
static void host_ftz(int on) { coro_ftz(on); }

/* FPSCR.NI = on: la variable que leen las macros de ppcfp.h y el FTZ del hilo del host que llama (las corrutinas que se
 * creen después lo heredan). Lo llaman gos_init, OSInit, scon4-core y el intérprete de ppcdiff (mtfsb0/mtfsb1 29, mtfsf). */
void PPC_SET_NI(int on) {
    gos_fp_ni = on != 0;
    host_ftz(gos_fp_ni);
}

typedef struct HostThread {
    u32 guest;            /* OSThread en RAM de consola; 0 = libre */
    Coro coro;
    void* (*func)(void*);
    void* param;
    int zombie;           /* terminó en su propia corrutina: liberar la pila desde otra */
    int irq;              /* RKO (23/11/26 14:14) — T8.22 (D): irq_enabled cuando se le sacó del procesador (el EE de su MSR guardado) */
} HostThread;
static HostThread hosts[32];
static Coro host_coro;                 /* el hilo del host (antes/después de gos_run_main) */
static void (*main_entry)(void);
static int main_done;

static OSThreadQueue* active_queue(void) { return DP(OSThreadQueue, OS_ACTIVE_QUEUE); }
static u32 current_g(void) { return DP(BeWord, OS_CURRENT_THREAD)->v; }
static void set_current(u32 t) { DP(BeWord, OS_CURRENT_THREAD)->v = t; }

static HostThread* host_of(u32 t) {
    for (int i = 0; i < 32; i++)
        if (hosts[i].guest == t) return &hosts[i];
    return NULL;
}

static void reap(void) {
    u32 cur = current_g();
    for (int i = 0; i < 32; i++) {
        if (hosts[i].zombie && hosts[i].guest != cur) {
            coro_destroy(&hosts[i].coro);
            memset(&hosts[i], 0, sizeof(hosts[i]));
        }
    }
}

/* ------------------------------------------------------ colas (macros de tp) ---- */
static OSThreadLink* L(OSThread* t, int active) { return active ? &t->linkActive : &t->link; }

static void enqueue(OSThreadQueue* q, OSThread* t, int active) {
    u32 prev = q->tail;
    if (!prev) q->head = G(t);
    else L(T(prev), active)->next = G(t);
    L(t, active)->prev = prev;
    L(t, active)->next = 0;
    q->tail = G(t);
}

static void dequeue(OSThreadQueue* q, OSThread* t, int active) {
    u32 next = L(t, active)->next, prev = L(t, active)->prev;
    if (!next) q->tail = prev;
    else L(T(next), active)->prev = prev;
    if (!prev) q->head = next;
    else L(T(prev), active)->next = next;
}

static void enqueue_prio(OSThreadQueue* q, OSThread* t) {
    u32 n;
    for (n = q->head; n && T(n)->priority <= t->priority; n = T(n)->link.next) {}
    if (!n) {
        enqueue(q, t, 0);
        return;
    }
    t->link.next = n;
    u32 p = T(n)->link.prev;
    T(n)->link.prev = G(t);
    t->link.prev = p;
    if (!p) q->head = G(t);
    else T(p)->link.next = G(t);
}

static void dequeue_head(OSThreadQueue* q, OSThread* t) {
    u32 next = t->link.next;
    if (!next) q->tail = 0;
    else T(next)->link.prev = 0;
    q->head = next;
}

static int first_prio(void) { return RunQueueBits ? __builtin_clz(RunQueueBits) : 32; }

/* ------------------------------------------------------------ interrupciones ---- */
int OSDisableInterrupts(void) {
    int prev = irq_enabled;
    irq_enabled = 0;
    return prev;
}
/* RKO (26/09/26 21:49) — T5.14: tiempo de CPU en las esperas activas. En la consola, un bucle que sondea (p. ej.
 * Debug_PadPollRawQueueCount) acaba viendo el retrace porque la interrupción de VI llega sola; aquí el tiempo solo
 * avanza cuando un hilo cede. Con gos_set_busy_ticks(n > 0), cada vez que el código vuelve a habilitar interrupciones
 * (fuera de un manejador) el tiempo virtual avanza n ticks y se disparan las alarmas vencidas. Determinista; apagado
 * por defecto (los tests de orden exacto no lo usan). */
static OSTime busy_ticks;
static int busy_depth;
static void fire_due_alarms(void);
void __OSReschedule(void);
void gos_set_busy_ticks(OSTime ticks) { busy_ticks = ticks; }
static void busy_tick(void) {
    if (!busy_ticks || busy_depth || in_interrupt || !current_g()) return;
    busy_depth++;
    now += busy_ticks;
    fire_due_alarms();
    busy_depth--;
    __OSReschedule();
}

/* RKO (16/11/26 14:57) — T8.5 (B): ver gos.h */
void gos_espera_activa(void) {
    if (irq_enabled) busy_tick();
}

int OSEnableInterrupts(void) {
    int prev = irq_enabled;
    irq_enabled = 1;
    if (!prev) busy_tick();
    return prev;
}
int OSRestoreInterrupts(int level) {
    int prev = irq_enabled;
    irq_enabled = level != 0;
    if (!prev && irq_enabled) busy_tick();
    return prev;
}

/* ------------------------------------------------------------------- hilos ---- */
void OSInitThreadQueue(OSThreadQueue* queue) { queue->head = queue->tail = 0; }
OSThread* OSGetCurrentThread(void) { return current_g() ? T(current_g()) : NULL; }
int OSIsThreadSuspended(OSThread* thread) { return thread->suspend > 0; }
int OSIsThreadTerminated(OSThread* thread) {
    return thread->state == OS_THREAD_STATE_MORIBUND || thread->state == 0;
}

s32 OSDisableScheduler(void) {
    int e = OSDisableInterrupts();
    s32 count = Reschedule++;
    OSRestoreInterrupts(e);
    return count;
}
s32 OSEnableScheduler(void) {
    int e = OSDisableInterrupts();
    s32 count = Reschedule--;
    OSRestoreInterrupts(e);
    return count;
}

static void SetRun(OSThread* t) {
    t->queue = G(&RunQueue[t->priority]);
    enqueue(&RunQueue[t->priority], t, 0);
    RunQueueBits |= 1u << (OS_PRIORITY_MAX - t->priority);
    RunQueueHint = 1;
}

static void UnsetRun(OSThread* t) {
    OSThreadQueue* q = DP(OSThreadQueue, t->queue);
    dequeue(q, t, 0);
    if (!q->head) RunQueueBits &= ~(1u << (OS_PRIORITY_MAX - t->priority));
    t->queue = 0;
}

static s32 effective_priority(OSThread* t) { return t->base; } /* sin mutex: no hay herencia de prioridad */

static void fire_due_alarms(void);

static void switch_to(OSThread* next) {
    u32 from = current_g();
    set_current(G(next));
    if (from == G(next)) return;
    HostThread* hf = from ? host_of(from) : NULL;
    HostThread* ht = host_of(G(next));
    if (!ht) {
        fprintf(stderr, "gos: el hilo 0x%08X no tiene corrutina\n", G(next));
        abort();
    }
    if (hf) hf->irq = irq_enabled;
    coro_switch_to(hf ? &hf->coro : &host_coro, &ht->coro);
    reap(); /* de vuelta en `from`: liberar pilas de hilos que terminaron */
    /* RKO (23/11/26 14:14) — T8.22 (D): en la consola cada hilo vuelve con SU MSR (OSLoadContext): el que salió con las interrupciones habilitadas
     * (adelantado en busy_tick o en un OSRestoreInterrupts) vuelve con ellas habilitadas aunque el anterior se durmiera con ellas
     * deshabilitadas (VIWaitForRetrace). Sin esto, un hilo que espera activamente (el decodificador de vídeo en fn_800CD4F0) al que un
     * retrace adelanta vuelve con irq_enabled = 0, su OSRestoreInterrupts(0) ya no avanza el tiempo y el port se cuelga. Solo se pone a 1
     * (lo que hacía antes el que salía con 0 se conserva: no cambia nada de lo que ya funcionaba). */
    /* RKO (23/11/26 15:25) — T8.22 (R): simétrico, como OSLoadContext (srr1 entero): el que salió con EE = 0 (dormido en OSSleepThread dentro de su
     * OSDisableInterrupts) vuelve también con 0 aunque le despierte un hilo adelantado con EE = 1; si no, su OSRestoreInterrupts(1) no
     * gastaría el busy tick de la consola y las parejas anidadas avanzarían el tiempo dentro de una sección sin interrupciones. */
    if (hf) irq_enabled = hf->irq;
}

static OSThread* SelectThread(int yield) {
    if (Reschedule > 0 || in_interrupt) return NULL;
    OSThread* cur = OSGetCurrentThread();
    if (cur && cur->state == OS_THREAD_STATE_RUNNING) {
        if (!yield && cur->priority <= first_prio()) return NULL;
        cur->state = OS_THREAD_STATE_READY;
        SetRun(cur);
    }
    if (!RunQueueBits) {
        /* Ocioso: en la consola el CPU espera una interrupción. Aquí el tiempo salta a la siguiente alarma. */
        u32 saved = current_g();
        set_current(0);
        while (!RunQueueBits) {
            if (alarm_head) {
                if (now < A(alarm_head)->fire) now = A(alarm_head)->fire;
                fire_due_alarms();
            } else if (!gos_idle_hook || !gos_idle_hook()) {
                fprintf(stderr, "gos: bloqueo: ningún hilo listo y ninguna alarma pendiente (t=%lld)\n",
                        (long long)now);
                abort();
            }
        }
        set_current(saved);
    }
    RunQueueHint = 0;
    int prio = first_prio();
    OSThreadQueue* q = &RunQueue[prio];
    OSThread* next = T(q->head);
    dequeue_head(q, next);
    if (!q->head) RunQueueBits &= ~(1u << (OS_PRIORITY_MAX - prio));
    next->queue = 0;
    next->state = OS_THREAD_STATE_RUNNING;
    switch_to(next);
    return next;
}

void __OSReschedule(void) {
    if (RunQueueHint) SelectThread(0);
}

void OSYieldThread(void) {
    int e = OSDisableInterrupts();
    SelectThread(1);
    OSRestoreInterrupts(e);
}

static void thread_entry(void* arg) {
    HostThread* h = arg;
    irq_enabled = 1; /* RKO (23/11/26 14:14) — T8.22 (D): un hilo nuevo empieza con EE = 1 (OSCreateThread: srr1 con MSR_EE) */
    void* r = h->func(h->param);
    OSExitThread(r);
}

int OSCreateThread(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize,
                   OSPriority priority, u16 attr) {
    if (priority < OS_PRIORITY_MIN || priority > OS_PRIORITY_MAX) return 0;
    reap();
    HostThread* h = host_of(G(thread));
    if (!h) h = host_of(0);
    if (!h) {
        fprintf(stderr, "gos: más de 32 hilos\n");
        abort();
    }
    thread->state = OS_THREAD_STATE_READY;
    thread->attr = attr & 1u;
    thread->base = thread->priority = priority;
    thread->suspend = 1;
    thread->val = 0xFFFFFFFFu;
    thread->mutex = 0;
    OSInitThreadQueue(&thread->queueJoin);
    thread->queueMutex.head = thread->queueMutex.tail = 0;
    thread->stackBase = G(stack);
    thread->stackEnd = stack ? G(stack) - stackSize : 0;
    if (thread->stackEnd) DP(BeWord, thread->stackEnd)->v = OS_THREAD_STACK_MAGIC; /* en la pila del juego (BE) */
    thread->error = 0;
    thread->specific[0] = thread->specific[1] = 0;

    memset(h, 0, sizeof(*h));
    h->guest = G(thread);
    h->func = func;
    h->param = param;
    if (coro_create(&h->coro, thread_entry, h, &host_coro) != 0) {
        fprintf(stderr, "gos: sin pilas de corrutina libres\n");
        abort();
    }
    int e = OSDisableInterrupts();
    enqueue(active_queue(), thread, 1);
    OSRestoreInterrupts(e);
    return 1;
}

static void terminate(OSThread* t) {
    if (t->attr & 1) {
        dequeue(active_queue(), t, 1);
        t->state = 0;
    } else {
        t->state = OS_THREAD_STATE_MORIBUND;
    }
}

void OSExitThread(void* val) {
    int e = OSDisableInterrupts();
    OSThread* cur = OSGetCurrentThread();
    u32 me = G(cur);
    /* suele ser un entero: sin aserto de ventana. T7.12b (A): si apunta a la RAM de consola, su dirección (base variable) */
    if (!(cur->attr & 1)) cur->val = gmem_es_ram(val) ? GA_RAW(val) : (u32)(uintptr_t)val;
    terminate(cur);
    host_of(me)->zombie = 1;
    OSWakeupThread(&cur->queueJoin);
    RunQueueHint = 1;
    SelectThread(0); /* no vuelve: la corrutina de este hilo no se reanuda nunca */
    fprintf(stderr, "gos: OSExitThread volvió\n");
    abort();
    OSRestoreInterrupts(e);
}

void OSCancelThread(OSThread* thread) {
    int e = OSDisableInterrupts();
    switch (thread->state) {
    case OS_THREAD_STATE_READY:
        if (thread->suspend <= 0) UnsetRun(thread);
        break;
    case OS_THREAD_STATE_RUNNING:
        RunQueueHint = 1;
        break;
    case OS_THREAD_STATE_WAITING:
        dequeue(DP(OSThreadQueue, thread->queue), thread, 0);
        thread->queue = 0;
        break;
    default:
        OSRestoreInterrupts(e);
        return;
    }
    terminate(thread);
    HostThread* h = host_of(G(thread));
    if (h) h->zombie = 1; /* si es el actual, se libera tras cambiar de hilo */
    OSWakeupThread(&thread->queueJoin);
    reap();
    __OSReschedule();
    OSRestoreInterrupts(e);
}

static int is_active(OSThread* t) {
    if (t->state == 0) return 0;
    for (u32 a = active_queue()->head; a; a = T(a)->linkActive.next)
        if (a == G(t)) return 1;
    return 0;
}

int OSJoinThread(OSThread* thread, void* val) {
    int e = OSDisableInterrupts();
    if (!(thread->attr & 1) && thread->state != OS_THREAD_STATE_MORIBUND && !thread->queueJoin.head) {
        OSSleepThread(&thread->queueJoin);
        if (!is_active(thread)) {
            OSRestoreInterrupts(e);
            return 0;
        }
    }
    if (thread->state == OS_THREAD_STATE_MORIBUND) {
        if (val) *(s32*)val = (s32)thread->val; /* destino = variable del código portado: orden del host */
        dequeue(active_queue(), thread, 1);
        thread->state = 0;
        OSRestoreInterrupts(e);
        return 1;
    }
    OSRestoreInterrupts(e);
    return 0;
}

void OSDetachThread(OSThread* thread) {
    int e = OSDisableInterrupts();
    thread->attr |= 1;
    if (thread->state == OS_THREAD_STATE_MORIBUND) {
        dequeue(active_queue(), thread, 1);
        thread->state = 0;
    }
    OSWakeupThread(&thread->queueJoin);
    OSRestoreInterrupts(e);
}

s32 OSResumeThread(OSThread* thread) {
    int e = OSDisableInterrupts();
    s32 count = thread->suspend--;
    if (thread->suspend < 0) {
        thread->suspend = 0;
    } else if (thread->suspend == 0) {
        switch (thread->state) {
        case OS_THREAD_STATE_READY:
            thread->priority = effective_priority(thread);
            SetRun(thread);
            break;
        case OS_THREAD_STATE_WAITING: {
            OSThreadQueue* q = DP(OSThreadQueue, thread->queue);
            dequeue(q, thread, 0);
            thread->priority = effective_priority(thread);
            enqueue_prio(q, thread);
            break;
        }
        }
        __OSReschedule();
    }
    OSRestoreInterrupts(e);
    return count;
}

s32 OSSuspendThread(OSThread* thread) {
    int e = OSDisableInterrupts();
    s32 count = thread->suspend++;
    if (count == 0) {
        switch (thread->state) {
        case OS_THREAD_STATE_RUNNING:
            RunQueueHint = 1;
            thread->state = OS_THREAD_STATE_READY;
            break;
        case OS_THREAD_STATE_READY:
            UnsetRun(thread);
            break;
        case OS_THREAD_STATE_WAITING: {
            OSThreadQueue* q = DP(OSThreadQueue, thread->queue);
            dequeue(q, thread, 0);
            thread->priority = 0x20;
            enqueue(q, thread, 0);
            break;
        }
        }
        __OSReschedule();
    }
    OSRestoreInterrupts(e);
    return count;
}

void OSSleepThread(OSThreadQueue* queue) {
    int e = OSDisableInterrupts();
    OSThread* cur = OSGetCurrentThread();
    cur->state = OS_THREAD_STATE_WAITING;
    cur->queue = G(queue);
    enqueue_prio(queue, cur);
    RunQueueHint = 1;
    __OSReschedule();
    OSRestoreInterrupts(e);
}

void OSWakeupThread(OSThreadQueue* queue) {
    int e = OSDisableInterrupts();
    while (queue->head) {
        OSThread* t = T(queue->head);
        dequeue_head(queue, t);
        t->state = OS_THREAD_STATE_READY;
        if (t->suspend <= 0) SetRun(t);
    }
    __OSReschedule();
    OSRestoreInterrupts(e);
}

int OSSetThreadPriority(OSThread* thread, OSPriority priority) {
    if (priority < OS_PRIORITY_MIN || priority > OS_PRIORITY_MAX) return 0;
    int e = OSDisableInterrupts();
    if (thread->base != priority) {
        thread->base = priority;
        if (thread->suspend <= 0 && thread->priority != priority) {
            switch (thread->state) {
            case OS_THREAD_STATE_READY:
                UnsetRun(thread);
                thread->priority = priority;
                SetRun(thread);
                break;
            case OS_THREAD_STATE_WAITING: {
                OSThreadQueue* q = DP(OSThreadQueue, thread->queue);
                dequeue(q, thread, 0);
                thread->priority = priority;
                enqueue_prio(q, thread);
                break;
            }
            case OS_THREAD_STATE_RUNNING:
                RunQueueHint = 1;
                thread->priority = priority;
                break;
            }
        }
        __OSReschedule();
    }
    OSRestoreInterrupts(e);
    return 1;
}

s32 OSGetThreadPriority(OSThread* thread) { return thread->base; }

void __OSThreadInit(void) {
    OSThread* t = T(default_thread);
    memset(t, 0, sizeof(*t));
    t->state = OS_THREAD_STATE_RUNNING;
    t->attr = 1;
    t->priority = t->base = 0x10;
    t->val = 0xFFFFFFFFu;
    OSInitThreadQueue(&t->queueJoin);
    set_current(G(t));
    RunQueueBits = 0;
    RunQueueHint = 0;
    for (int p = 0; p <= 31; p++) OSInitThreadQueue(&RunQueue[p]);
    OSInitThreadQueue(active_queue());
    enqueue(active_queue(), t, 1);
    Reschedule = 0;
}

/* ------------------------------------------------------- tiempo y alarmas ---- */
OSTime OSGetTime(void) { return now; }
OSTick OSGetTick(void) { return (OSTick)now; }

/* RKO (04/11/26 18:26) — T5.80 (P3): OSTicksToCalendarTime (0x8016D280) y su GetDates (0x8016D0E4), del SDK (OSTime.c). Hasta
 * T5.80 era un stub UNIMPL que no escribía nada. Semántica del SDK de release que lleva el DOL (sin los ASSERT de la versión de
 * depuración): referencia, zeldaret/tp libs/dolphin/src/os/OSTime.c (CC0, docs/PROVENANCE.md); comprobada contra el asm de los
 * dos DOL (idéntico en G4NJDA y SG4JDA). Con el tiempo virtual de este fichero, OSGetTime() = 0 al arrancar es el
 * 01/01/2000 00:00:00 (sábado): es la fecha del port, determinista. Detalles del asm que se conservan:
 * - el reloj sale de la RAM de consola en cada uso, como OS_TIMER_CLOCK del SDK (*(u32*)0x800000F8 / 4; boot.c pone 162 MHz);
 * - restos y cocientes de 64 bits con signo (__mod2i/__div2i, que truncan como los de C); ticks − d, en u64;
 * - los días (año 0 = día 0, BIAS = 0xB2575 días hasta el 01/01/2000) y los segundos se quedan con la palabra baja del
 *   cociente de 64 bits; con segundos negativos, un día menos;
 * - GetDates: día de la semana (d + 6) % 7 con el resto con signo, el año empieza en d / 365 y baja mientras los días no
 *   lleguen al 1 de enero (año·365 + bisiestos, el producto en u32 como el mulli/subi del asm); años < 1 sin bisiestos;
 *   el mes, buscando hacia atrás en la tabla del año (las dos tablas, las del .data del DOL, 0x80216100/0x80216130). */
static const s32 gos_year_days[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
static const s32 gos_leap_year_days[12] = {0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335};

static int gos_is_leap(s32 y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

static s32 gos_leap_days(s32 y) {
    if (y < 1) return 0;
    return (y + 3) / 4 - (y - 1) / 100 + (y - 1) / 400;
}

void GetDates_8016D0E4(s32 days, OSCalendarTime* td) { /* RKO (04/11/26 22:25) — T5.80 (R): con el nombre del DOL (local en names.tsv) y enlace externo, como en la copia que validó P3: si no, 0x8016D0E4 sigue siendo el stub débil y el asm interpretado de OSTicksToCalendarTime (0x61/CE en ppcdiff_all) lo toma por UNIMPL */
    const s32* md;
    s32 year, n, month;

    td->wday = (s32)((u32)days + 6u) % 7;
    for (year = days / 365; days < (n = (s32)((u32)year * 365u + (u32)gos_leap_days(year))); year--) {
    }
    days = (s32)((u32)days - (u32)n);
    td->year = year;
    td->yday = days;
    md = gos_is_leap(year) ? gos_leap_year_days : gos_year_days;
    for (month = 12; days < md[--month];) {
    }
    td->mon = month;
    td->mday = days - md[month] + 1;
}

void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime* td) {
    u32 clk = DP(gu32, 0x800000F8u)->v >> 2;
    OSTime d = ticks % (OSTime)clk;
    s32 days, secs;

    if (d < 0) d += (OSTime)clk;
    td->usec = (s32)(u32)((OSTime)((u64)d * 8u) / (OSTime)(clk / 125000u) % 1000);
    td->msec = (s32)(u32)(d / (OSTime)(clk / 1000u) % 1000);
    ticks = (OSTime)((u64)ticks - (u64)d);
    days = (s32)((u32)(u64)(ticks / (OSTime)clk / 86400) + 0xB2575u);
    secs = (s32)(u32)(u64)(ticks / (OSTime)clk % 86400);
    if (secs < 0) {
        days -= 1;
        secs += 86400;
    }
    GetDates_8016D0E4(days, td);
    td->hour = secs / 60 / 60;
    td->min = secs / 60 % 60;
    td->sec = secs % 60;
}

/* RKO (15/11/26 15:26) — T8.4 (R): la cola se vacía solo en gos_init (alarm_reset), como el OSInit de la consola. OSInitAlarm del SDK
 * es idempotente: solo actúa si el manejador del decrementador aún no está puesto, y OSInit ya lo puso; así que, tras gos_init, es una
 * no-operación (CARDInit la llama con alarmas armadas: VI, AI, DVD). */
static void alarm_reset(void) { alarm_head = alarm_tail = 0; }
void OSInitAlarm(void) {}

void OSCreateAlarm(OSAlarm* alarm) {
    alarm->handler = 0;
    alarm->tag = 0;
}

/* refire: reinserción de una periódica tras dispararse. En la consola el reloj ya avanzó unos ciclos (start < time);
 * con tiempo virtual now == fire, así que se exige el siguiente disparo estrictamente posterior (si no, bucle). */
static void InsertAlarm(OSAlarm* alarm, OSTime fire, u32 handler, int refire) {
    if (alarm->period > 0) {
        fire = alarm->start;
        if (alarm->start < now || (refire && alarm->start <= now))
            fire += alarm->period * ((now - alarm->start) / alarm->period + 1);
    }
    alarm->handler = handler;
    alarm->fire = fire;
    for (u32 n = alarm_head; n; n = A(n)->next) {
        if (A(n)->fire <= fire) continue; /* a igual hora, detrás de las ya puestas (FIFO) */
        alarm->prev = A(n)->prev;
        A(n)->prev = G(alarm);
        alarm->next = n;
        if (alarm->prev) A(alarm->prev)->next = G(alarm);
        else alarm_head = G(alarm);
        return;
    }
    alarm->next = 0;
    alarm->prev = alarm_tail;
    if (alarm_tail) A(alarm_tail)->next = G(alarm);
    else alarm_head = G(alarm);
    alarm_tail = G(alarm);
}

void OSSetAlarm(OSAlarm* alarm, OSTime tick, OSAlarmHandler handler) {
    int e = OSDisableInterrupts();
    alarm->period = 0;
    InsertAlarm(alarm, now + tick, gfn_guest_of((void*)handler), 0);
    OSRestoreInterrupts(e);
}

void OSSetPeriodicAlarm(OSAlarm* alarm, OSTime start, OSTime period, OSAlarmHandler handler) {
    int e = OSDisableInterrupts();
    alarm->period = period;
    alarm->start = start;
    InsertAlarm(alarm, 0, gfn_guest_of((void*)handler), 0);
    OSRestoreInterrupts(e);
}

void OSCancelAlarm(OSAlarm* alarm) {
    int e = OSDisableInterrupts();
    if (!alarm->handler) {
        OSRestoreInterrupts(e);
        return;
    }
    u32 next = alarm->next;
    if (!next) alarm_tail = alarm->prev;
    else A(next)->prev = alarm->prev;
    if (alarm->prev) A(alarm->prev)->next = next;
    else alarm_head = next;
    alarm->handler = 0;
    OSRestoreInterrupts(e);
}

/* Equivalente a DecrementerExceptionCallback, repetido mientras haya alarmas vencidas. */
static void fire_due_alarms(void) {
    while (alarm_head && A(alarm_head)->fire <= now) {
        OSAlarm* alarm = A(alarm_head);
        alarm_head = alarm->next;
        if (!alarm_head) alarm_tail = 0;
        else A(alarm_head)->prev = 0;
        u32 handler = alarm->handler;
        alarm->handler = 0;
        if (alarm->period > 0) InsertAlarm(alarm, 0, handler, 1);
        OSAlarmHandler fn = (OSAlarmHandler)gfn_host_of(handler);
        OSDisableScheduler();
        in_interrupt++;
        if (fn) fn(alarm, NULL);
        in_interrupt--;
        OSEnableScheduler();
    }
}

void gos_advance(OSTime ticks) {
    OSTime target = now + ticks;
    while (alarm_head && A(alarm_head)->fire <= target) {
        if (now < A(alarm_head)->fire) now = A(alarm_head)->fire;
        fire_due_alarms();
    }
    now = target;
    if (current_g()) __OSReschedule();
}

/* ------------------------------------------------------------- arranque ---- */
/* RKO (17/11/26 14:42) — T8.7 (C): el reinicio en caliente (gos.h). en_main: main corre dentro de gos_run_main (solo entonces se puede volver al
 * host); reinicio: gos_run_main volvió por gos_reiniciar; hora_reinicio/hay_hora: la hora virtual que conserva el gos_init siguiente. */
static int en_main, reinicio, hay_hora;
static OSTime hora_reinicio;

void gos_init(u32 dthread) {
    RunQueue = DP(OSThreadQueue, GOS_STATE);
    memset(hosts, 0, sizeof(hosts));
    coro_init_host(&host_coro);
    default_thread = dthread;
    now = hay_hora ? hora_reinicio : 0; /* T8.7 (C): tras un reinicio, la hora sigue */
    hay_hora = 0;
    busy_ticks = 0;
    busy_depth = 0;
    irq_enabled = 1;
    in_interrupt = 0;
    main_done = 0;
    alarm_reset(); /* RKO (15/11/26 15:26) — T8.4 (R): antes OSInitAlarm(), que ahora es la del SDK (no-op tras OSInit) */
    gos_vi_reset();
    gos_ai_reset(); /* T5.40: cola de DVD-stream y estado de AI */
    gos_aram_reset(); /* RKO (14/11/26 10:23) — T8.1 (orq): DMA pendiente de la ARAM */
    gos_tarjeta_reset(); /* RKO (15/11/26 14:23) — T8.4 (B): el dispositivo de la tarjeta (GOS_STATE+0x480); sin SCON4_TARJETA, nada */
    gos_dsp_reset(); /* RKO (18/11/26 20:35) — T8.9 (C): la DSP virtual (GOS_STATE+0x500, os/dsp.h); con el sonido apagado, nada */
    gos_dvd_reset(); /* RKO (22/11/26 23:45) — T8.19 (A): la cola de lecturas asíncronas del DVD (GOS_STATE+0x580, dvd.c) */
    PPC_SET_NI(1); /* OSInit → PPCSetFpNonIEEEMode(): todo el juego corre con FPSCR.NI=1 (ppcfp.h) */
    __OSThreadInit();
}

static void main_trampoline(void* arg) {
    (void)arg;
    main_entry();
    main_done = 1;
    set_current(0);
    coro_switch_to(&host_of(default_thread)->coro, &host_coro);
}

void gos_run_main(void (*main_fn)(void)) {
    HostThread* h = host_of(0);
    if (!h) {
        fprintf(stderr, "gos: sin hueco para DefaultThread\n");
        abort();
    }
    memset(h, 0, sizeof(*h));
    h->guest = default_thread;
    main_entry = main_fn;
    if (coro_create(&h->coro, main_trampoline, NULL, &host_coro) != 0) abort();
    set_current(default_thread);
    en_main = 1;
    coro_switch_to(&host_coro, &h->coro);
    en_main = 0;
    /* de vuelta en el host: main terminó (o gos_reiniciar); liberar todas las corrutinas */
    for (int i = 0; i < 32; i++)
        if (hosts[i].guest) coro_destroy(&hosts[i].coro);
    memset(hosts, 0, sizeof(hosts));
}

/* RKO (17/11/26 14:42) — T8.7 (C): el reinicio en caliente (gos.h). Desde la corrutina del hilo que llama a OSResetSystem (o, en un manejador de
 * alarma, la del hilo sobre cuya pila corre): se guarda su contexto en su propio Coro, que gos_run_main destruye sin reanudarlo nunca, y se
 * vuelve a host_coro, justo detrás del coro_switch_to de gos_run_main. Lo que quede en las pilas abandonadas (marcos del juego y del port)
 * no se ejecuta más; las pilas vuelven al asignador. El planificador, las alarmas y el resto los repone el gos_init siguiente. */
int gos_puede_reiniciar(void) { return en_main && coro_actual() != NULL; }

void gos_reiniciar(void) {
    Coro* yo = coro_actual();

    if (!gos_puede_reiniciar()) {
        fprintf(stderr, "gos: gos_reiniciar fuera de gos_run_main\n");
        abort();
    }
    reinicio = 1;
    hora_reinicio = now;
    hay_hora = 1;
    irq_enabled = 0; /* nada del juego corre ya: ni esperas activas ni alarmas hasta el gos_init siguiente */
    set_current(0);
    coro_switch_to(yo, &host_coro);
    fprintf(stderr, "gos: una corrutina abandonada por gos_reiniciar se ha reanudado\n");
    abort();
}

int gos_reinicio_pedido(void) {
    int r = reinicio;

    reinicio = 0;
    return r;
}

/* RKO (23/11/26 18:36) — T8.23 (C): tiempo de CPU de un hilo (gos.h). En la consola, mientras un hilo calcula, el decrementador sigue: las alarmas vencen a su
 * hora y, si despiertan a un hilo de más prioridad, este le quita la CPU; el que calculaba sigue donde estaba cuando vuelve a ser el elegido y
 * solo cuenta el tiempo que ÉL ha corrido. Aquí: se avanza la hora hasta la próxima alarma (o el final), se disparan las vencidas y se
 * replanifica; lo que los otros hilos gasten mientras tanto no descuenta. Con las interrupciones deshabilitadas, la hora avanza sin disparar
 * nada (vencerán en la próxima rehabilitación o espera). Solo dentro de gos_run_main: en el arnés de ppcdiff (sin SO en marcha) no hace nada. */
void gos_gastar(OSTime ticks) {
    if (ticks <= 0 || !en_main || in_interrupt || !current_g()) return;
    if (!irq_enabled) {
        now += ticks;
        return;
    }
    while (ticks > 0) {
        OSTime fin = now + ticks;

        if (alarm_head && A(alarm_head)->fire < fin) {
            if (A(alarm_head)->fire > now) {
                ticks -= A(alarm_head)->fire - now;
                now = A(alarm_head)->fire;
            }
        } else {
            now = fin;
            ticks = 0;
        }
        fire_due_alarms();
        __OSReschedule();
    }
}
