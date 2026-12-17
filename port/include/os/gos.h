/* RKO (26/09/26 13:45) — T4.4: SO determinista del port (hilos, colas de hilos, planificador, alarmas, tiempo,
 * interrupciones). Mismos nombres, firmas y layouts que el SDK de Dolphin (tp, CC0) para que el código de juego
 * portado los use tal cual; las estructuras viven en RAM de consola (DISC_STRUCT, punteros DISC_PTR).
 * Solo el subconjunto que usa GNT4 (sin mutex, colas de mensajes ni semáforos: el enlazador de CW los quitó).
 *
 * Diferencias con la consola (a propósito):
 *  - cada hilo corre en una corrutina con pila propia del port (coro.h); la pila que da el juego a OSCreateThread
 *    solo se registra (stackBase/stackEnd + OS_THREAD_STACK_MAGIC), no se usa;
 *  - el tiempo es virtual (gos_advance): no hay reloj real; las alarmas y la preempción por interrupción ocurren
 *    solo en puntos fijos (gos_advance y el bucle ocioso), así que la ejecución es determinista;
 *  - sin hilos listos, el planificador adelanta el tiempo hasta la siguiente alarma (o llama a gos_idle_hook). */
#ifndef PORT_OS_GOS_H
#define PORT_OS_GOS_H
#include "guest/gmem.h"

typedef s64 OSTime;
typedef u32 OSTick;
typedef s32 OSPriority;

typedef struct OSThread OSThread;
typedef struct OSAlarm OSAlarm;

typedef struct DISC_STRUCT OSThreadQueue {
    DISC_PTR(OSThread) head;
    DISC_PTR(OSThread) tail;
} OSThreadQueue;

typedef struct DISC_STRUCT OSThreadLink {
    DISC_PTR(OSThread) next;
    DISC_PTR(OSThread) prev;
} OSThreadLink;

typedef struct DISC_STRUCT OSMutexQueue {
    gmem_u32 head, tail; /* GNT4 no usa mutex: se mantiene vacío */
} OSMutexQueue;

struct DISC_STRUCT OSThread {
    u8 context[0x2C8];              /* 0x000 OSContext: no se usa en el port */
    u16 state;                      /* 0x2C8 */
    u16 attr;                       /* 0x2CA */
    s32 suspend;                    /* 0x2CC */
    s32 priority;                   /* 0x2D0 efectiva */
    s32 base;                       /* 0x2D4 */
    gmem_u32 val;                   /* 0x2D8 valor de salida */
    DISC_PTR(OSThreadQueue) queue;  /* 0x2DC */
    OSThreadLink link;              /* 0x2E0 */
    OSThreadQueue queueJoin;        /* 0x2E8 */
    gmem_u32 mutex;                 /* 0x2F0 */
    OSMutexQueue queueMutex;        /* 0x2F4 */
    OSThreadLink linkActive;        /* 0x2FC */
    gmem_u32 stackBase;             /* 0x304 */
    gmem_u32 stackEnd;              /* 0x308 */
    s32 error;                      /* 0x30C */
    gmem_u32 specific[2];           /* 0x310 */
};
GMEM_ASSERT_SIZE(OSThread, 0x318);

typedef void (*OSAlarmHandler)(OSAlarm* alarm, void* context);

struct DISC_STRUCT OSAlarm {
    gmem_u32 handler;        /* 0x00 puntero a función (gfn_guest_of) */
    u32 tag;                 /* 0x04 */
    OSTime fire;             /* 0x08 */
    DISC_PTR(OSAlarm) prev;  /* 0x10 */
    DISC_PTR(OSAlarm) next;  /* 0x14 */
    OSTime period;           /* 0x18 */
    OSTime start;            /* 0x20 */
};
GMEM_ASSERT_SIZE(OSAlarm, 0x28);

enum { OS_THREAD_STATE_READY = 1, OS_THREAD_STATE_RUNNING = 2, OS_THREAD_STATE_WAITING = 4,
       OS_THREAD_STATE_MORIBUND = 8 };
#define OS_PRIORITY_MIN       0
#define OS_PRIORITY_MAX       31
#define OS_THREAD_ATTR_DETACH 0x0001u
#define OS_THREAD_STACK_MAGIC 0xDEADBABEu
#define OS_BUS_CLOCK          162000000u
#define OS_TIMER_CLOCK        (OS_BUS_CLOCK / 4)
#define OSMillisecondsToTicks(ms) ((OSTime)(ms) * (OS_TIMER_CLOCK / 1000))

/* ---- API del SDK (subconjunto de GNT4 + los que el planificador necesita) ---- */
void __OSThreadInit(void);
void OSInitThreadQueue(OSThreadQueue* queue);
OSThread* OSGetCurrentThread(void);
int OSIsThreadSuspended(OSThread* thread);
int OSIsThreadTerminated(OSThread* thread);
s32 OSDisableScheduler(void);
s32 OSEnableScheduler(void);
void __OSReschedule(void);
void OSYieldThread(void);
int OSCreateThread(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, OSPriority priority,
                   u16 attr);
void OSExitThread(void* val);
void OSCancelThread(OSThread* thread);
int OSJoinThread(OSThread* thread, void* val);
void OSDetachThread(OSThread* thread);
s32 OSResumeThread(OSThread* thread);
s32 OSSuspendThread(OSThread* thread);
void OSSleepThread(OSThreadQueue* queue);
void OSWakeupThread(OSThreadQueue* queue);
int OSSetThreadPriority(OSThread* thread, OSPriority priority);
s32 OSGetThreadPriority(OSThread* thread);

void OSInitAlarm(void);
void OSCreateAlarm(OSAlarm* alarm);
void OSSetAlarm(OSAlarm* alarm, OSTime tick, OSAlarmHandler handler);
void OSSetPeriodicAlarm(OSAlarm* alarm, OSTime start, OSTime period, OSAlarmHandler handler);
void OSCancelAlarm(OSAlarm* alarm);
OSTime OSGetTime(void);
OSTick OSGetTick(void);

/* RKO (04/11/26 18:26) — T5.80 (P3): fecha y hora de un OSTime (SDK, OSTime.c; port/src/os/gos.c). En RAM de consola: el juego
 * pasa su dirección (el 0x61/CE de seq8.c, por GFNCALL a 0x8016D280) */
typedef struct DISC_STRUCT OSCalendarTime {
    s32 sec;  /* 0x00 */
    s32 min;  /* 0x04 */
    s32 hour; /* 0x08 */
    s32 mday; /* 0x0C */
    s32 mon;  /* 0x10: 0-11 */
    s32 year; /* 0x14 */
    s32 wday; /* 0x18: 0 = domingo */
    s32 yday; /* 0x1C */
    s32 msec; /* 0x20 */
    s32 usec; /* 0x24 */
} OSCalendarTime;
void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime* td);

int OSDisableInterrupts(void);
int OSEnableInterrupts(void);
int OSRestoreInterrupts(int level);

/* OSAlloc / OSArena (release) — port/src/os/alloc.c */
void* OSInitAlloc(void* arenaStart, void* arenaEnd, int maxHeaps);
int OSCreateHeap(void* start, void* end);
void OSDestroyHeap(int heap);
int OSSetCurrentHeap(int heap);
void* OSAllocFromHeap(int heap, u32 size);
void OSFreeToHeap(int heap, void* ptr);
void* OSGetArenaLo(void);
void* OSGetArenaHi(void);
void OSSetArenaLo(void* lo);
void OSSetArenaHi(void* hi);
void* OSAllocFromArenaLo(u32 size, u32 align);
void* OSAllocFromArenaHi(u32 size, u32 align);

/* VI: solo temporización (port/src/os/vi.c) */
typedef void (*VIRetraceCallback)(u32 retraceCount);
#define VI_FIELD_TICKS 675675 /* un campo NTSC: 40,5 MHz × 1001 / 60000 */
void VIInit(void);
void VIWaitForRetrace(void);
VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback cb);
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback cb);
u32 VIGetRetraceCount(void);
void gos_vi_reset(void);
/* RKO (29/09/26 21:55) — T5.40: AI-stream y DVD-stream mudos (port/src/os/ai.c); gos_init lo reinicia */
void gos_ai_reset(void);
/* RKO (14/11/26 10:23) — T8.1 (orq): el DMA pendiente de la ARAM (port/src/os/aram.c, GOS_STATE+0x300); gos_init lo reinicia */
void gos_aram_reset(void);

/* ARAM emulada (port/src/os/aram.c): puntero del host a una dirección de ARAM (aborta si se sale). */
u8* gos_aram_host(u32 addr);

/* RKO (26/09/26 20:25) — T5.5: DVD sobre la ISO del usuario (port/src/os/dvd.c): DVDConvertPathToEntrynum,
 * DVDFastOpen, DVDOpen, DVDReadPrio y DVDClose del SDK, síncronos (el juego de GNT4 solo usa las variantes
 * bloqueantes en slib_file). Rutas como en el FST, sin distinguir mayúsculas. 0 = OK. */
int gos_dvd_mount(const char* iso);
void gos_dvd_unmount(void);
/* RKO (22/11/26 23:45) — T8.19 (A): vacía la cola de lecturas asíncronas (DvdLect, GOS_STATE+0x580, dvd.c); la llama gos_init */
void gos_dvd_reset(void);
/* RKO (13/11/26 22:16) — T7.24b (A): recorrido del FST montado (para `scon4-core fpk`): número de entradas (con la raíz y los
 * directorios) y, de la i-ésima, la ruta del fichero (sin '/' inicial; NULL si es directorio, la raíz o está fuera) y su longitud. */
u32 gos_dvd_entradas(void);
const char* gos_dvd_entrada(u32 i, u32* longitud);

/* ---- control del port ---- */
/* RKO (26/09/26 21:49) — T5.14: ticks que avanza el tiempo virtual en cada rehabilitación de interrupciones (esperas
 * activas del juego); 0 = apagado (por defecto; gos_init lo reinicia). */
void gos_set_busy_ticks(OSTime ticks);
/* RKO (16/11/26 14:57) — T8.5 (B): una espera activa que NO toca las interrupciones (el juego sondeando CARDGetResultCode en
 * memory_card_mount): con las interrupciones habilitadas, lo mismo que una rehabilitación (busy ticks); si no, nada. */
void gos_espera_activa(void);
/* RKO (23/11/26 18:36) — T8.23 (C): el hilo actual gasta `ticks` de CPU (tiempo virtual) sin ceder: las alarmas vencen a su hora y los hilos de más prioridad
 * que despierten corren antes de que acabe (lo suyo no cuenta). Lo usa el decodificador de vídeo (coste fijo por fotograma I/P, decisión del
 * usuario de T8.23; constantes en game/HVQM4PlayerEx.c, fn_800CB8CC). Fuera de gos_run_main (arnés de ppcdiff, pruebas sin SO), nada. */
void gos_gastar(OSTime ticks);

/* Arranca el SO: el hilo del host que llama pasa a ser DefaultThread (prioridad 16), cuya estructura vive en
 * `default_thread` (en el juego: el DefaultThread estático del DOL). Requiere gmem_init(). */
void gos_init(u32 default_thread);
/* Ejecuta `main_fn` como DefaultThread en una corrutina con pila en RAM de consola y vuelve cuando termina. */
void gos_run_main(void (*main_fn)(void));
/* RKO (17/11/26 14:42) — T8.7 (C): el reinicio en caliente (OSResetSystem, osinit.c; el bucle de arranque de scon4_core.c y port/src/core/reinicio.c).
 * gos_reiniciar: solo desde un hilo del juego dentro de gos_run_main (gos_puede_reiniciar() ≠ 0): abandona todos los hilos (no vuelve)
 *   y hace que gos_run_main vuelva, como cuando main termina, liberando todas las corrutinas. La hora virtual (`now`) se guarda: el
 *   siguiente gos_init la conserva (el reloj de la consola no vuelve a 0 con un reinicio), y solo ese.
 * gos_reinicio_pedido: tras gos_run_main, 1 si volvió por gos_reiniciar (y lo olvida), 0 si main terminó. */
int gos_puede_reiniciar(void);
void gos_reiniciar(void) __attribute__((noreturn));
int gos_reinicio_pedido(void);
/* Adelanta el tiempo virtual `ticks` y dispara, en orden, las alarmas vencidas (como la interrupción del
 * decrementador) y después replanifica. Solo desde un hilo del SO (o el host antes de gos_run_main). */
void gos_advance(OSTime ticks);
/* Sin hilos listos ni alarmas pendientes: el port puede avanzar un frame (VI) aquí. Devuelve 0 si no hay nada que
 * hacer (bloqueo: todos los hilos esperan para siempre → abort con diagnóstico). */
extern int (*gos_idle_hook)(void);
#endif
