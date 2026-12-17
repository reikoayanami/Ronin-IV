/* RKO (14/11/26 08:58) — T8.1 (A): la AI del port (port/src/os/ai.c, contrato include/os/ai.h) en tiempo virtual.
 *   apagado: AIInit, AIInitDMA, AIStartDMA, AIRegisterDMACallback, AISetDSPSampleRate… no escriben nada en MEM1 (los 24 MiB
 *     byte a byte), no arman alarmas ni llaman a nada; el AI-stream guarda y devuelve sus valores con la cuenta quieta;
 *   encendido: AIInit deja el AICR como la consola (stream 48 kHz, DSP 32 kHz) y las variables del SDK en el DOL;
 *   AI DMA: la interrupción de arranque a +17 ticks y luego una por bloque, a la hora EXACTA t0 + k·duración durante miles de
 *     bloques (32 kHz: 0x280 B = 202 320 ticks; 0x3C0 B = 303 480; 48 kHz: 134 880), con avances del reloj irregulares; el
 *     bloque en curso es el que programó el callback anterior; cambio de callback; parar y volver a arrancar; longitud 0;
 *   AI-stream: la cuenta = floor(t / 843) a 48 kHz y floor(2t / 2529) a 32 kHz, el disparo a la hora exacta con la cuenta
 *     del disparo, el rearme del DTK (+48000), pausa (cuenta quieta, sin interrupciones) y disparo = cuenta (no dispara). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guest/gmem.h"
#include "guestmem.h"
#include "os/ai.h"
#include "os/gos.h"
#include "os/sonido.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define DTHREAD  0x80900000u
#define MEM1_LEN 0x01800000u
#define AI_STATE 0x81FF0260u
#define ALARM_HANDLER(off) (((gu32*)gmem_host(AI_STATE + (off)))->v)   /* AiRegs: 0x00 alarma del stream, 0x28 la del DMA */

extern gu32 guest___AIS_Callback_80277680, guest___AID_Callback_80277684, guest___AI_init_flag_80277690,
    guest___AID_Active_80277694, guest___CallbackStack_80277688;
typedef struct DISC_STRUCT S64 {
    s64 v;
} S64;
extern S64 bound_32KHz_80277698, bound_48KHz_802776A0, min_wait_802776A8, max_wait_802776B0, buffer_802776B8;
void guest___AI_set_stream_sample_rate_80176914(u32 rate);

static void arrancar(int sonido) {
    gos_sonido_fijar(sonido);
    memset(gmem_host(DTHREAD), 0, 0x400);
    memset(gmem_host(0x80277680u), 0, 0x40);   /* .sbss de ai.c */
    ((gu32*)gmem_host(0x800000F8u))->v = 162000000u;   /* reloj del bus, como boot.c */
    gos_init(DTHREAD);
}

/* ------------------------------------------------------------- DMA ---- */
#define NBUF 3
static u32 bufs[NBUF] = {0x80500000u, 0x80500400u, 0x80500800u};
static u32 dma_len;          /* longitud que programa el callback */
static int dma_calls, dma_bad, dma_next;
static OSTime dma_t[8192];   /* hora de cada interrupción */
static u32 dma_cur[8192];    /* bloque en curso visto desde el callback */
static OSTime dma_bt0[8192]; /* inicio de ese bloque según gos_ai_dma */
static void cb_dma(void) {
    GosAiDma d;
    gos_ai_dma(&d);
    if (dma_calls < 8192) {
        dma_t[dma_calls] = OSGetTime();
        dma_cur[dma_calls] = d.addr;
        dma_bt0[dma_calls] = d.t0;
    }
    if (!d.activa) dma_bad++;
    dma_calls++;
    dma_next = (dma_next + 1) % NBUF;
    AIInitDMA(bufs[dma_next], dma_len);   /* el siguiente: lo copia el hardware al acabar el bloque en curso */
}
/* hilo principal que espera activamente: con gos_set_busy_ticks, las alarmas se disparan TARDE (en el primer punto de
 * rehabilitación de interrupciones después de su hora), como una interrupción con latencia */
static OSTime busy_fin;
static void main_ocupado(void) {
    while (OSGetTime() < busy_fin) {
        int e = OSDisableInterrupts();
        OSRestoreInterrupts(e);
    }
}
static int dma2_calls;
static void cb_dma2(void) { dma2_calls++; }

/* avanza `total` ticks en pasos pseudoaleatorios (1 tick a ~1,3 campos) */
static u32 rng = 12345;
static void avanzar(OSTime total) {
    while (total > 0) {
        rng = rng * 1103515245u + 12345u;
        OSTime p = 1 + (OSTime)((rng >> 8) % 900000u);
        if (p > total) p = total;
        gos_advance(p);
        total -= p;
    }
}

static void prueba_dma(u32 rate, u32 len, OSTime dur, int nbloques) {
    OSTime t0;
    int i, ok = 1;

    arrancar(1);
    AIInit(NULL);
    if (rate != AI_SAMPLERATE_32KHZ) AISetDSPSampleRate(rate);
    CHECK(AIGetDSPSampleRate() == rate);
    dma_calls = dma_bad = 0;
    dma_next = 0;
    dma_len = len;
    CHECK(AIRegisterDMACallback(cb_dma) == NULL);
    gos_advance(1000);
    AIInitDMA(bufs[0], len);
    CHECK(AIGetDMAStartAddr() == (bufs[0] & 0x03FFFFFFu) && AIGetDMALength() == len && !AIGetDMAEnableFlag());
    CHECK(ALARM_HANDLER(0x28) == 0);   /* programar no arranca */
    t0 = OSGetTime();
    AIStartDMA();
    CHECK(AIGetDMAEnableFlag() == 1 && AIGetDMABytesLeft() == len);
    gos_advance(AI_DMA_IRQ_LATENCIA - 1);
    CHECK(dma_calls == 0);
    gos_advance(1);
    CHECK(dma_calls == 1 && dma_t[0] == t0 + AI_DMA_IRQ_LATENCIA && dma_cur[0] == bufs[0]);
    avanzar(dur * nbloques - AI_DMA_IRQ_LATENCIA - 1);
    CHECK(dma_calls == nbloques);   /* la de arranque + nbloques - 1 finales de bloque */
    gos_advance(1);
    CHECK(dma_calls == nbloques + 1 && dma_bad == 0);
    for (i = 1; i <= nbloques && i < 8192; i++) {
        if (dma_t[i] != t0 + (OSTime)i * dur || dma_cur[i] != bufs[i % NBUF]) {
            if (ok) fprintf(stderr, "  bloque %d: t=%lld (esperado %lld) bloque 0x%08X\n", i, (long long)dma_t[i],
                            (long long)(t0 + (OSTime)i * dur), dma_cur[i]);
            ok = 0;
        }
    }
    CHECK(ok);
    {
        GosAiDma d;
        gos_ai_dma(&d);
        CHECK(d.activa && d.n == (u32)nbloques + 1 && d.t0 == t0 + (OSTime)nbloques * dur && d.t1 == d.t0 + dur && d.len == len);
        gos_advance(dur / 2);
        CHECK(AIGetDMABytesLeft() > 0 && AIGetDMABytesLeft() <= len && (AIGetDMABytesLeft() & 31) == 0);
    }
}

/* ------------------------------------------------------------ stream ---- */
static int s_calls;
static u32 s_count[16];
static OSTime s_t[16];
static int s_rearma;   /* 1: como __DTKCallbackForAIInterrupt, disparo = cuenta + 48000 */
static void cb_stream(u32 count) {
    if (s_calls < 16) {
        s_count[s_calls] = count;
        s_t[s_calls] = OSGetTime();
    }
    s_calls++;
    if (s_rearma) AISetStreamTrigger(count + 48000);
}
static void cb_stream_b(u32 count) { (void)count; }

/* RKO (14/11/26 09:44) — T8.1 (R): dos pruebas más.
 * 1) Apagado desde un hilo con busy ticks: ninguna de las que eran stub (ni el AI-stream, salvo AIRegisterStreamCallback, que ya lo
 *    hacía) rehabilita interrupciones; si lo hiciera, el tiempo virtual avanzaría 1024 ticks y saltarían alarmas (MEM1 no lo ve).
 * 2) Rearmar la alarma del disparo desde un hilo con busy ticks mientras vence otra alarma cuyo manejador también rearma: el
 *    OSCancelAlarm de ais_armar rehabilitaba las interrupciones antes del OSSetAlarm, el manejador enlazaba la alarma y el
 *    OSCreateAlarm + OSSetAlarm de vuelta la insertaba OTRA vez (cola de alarmas con un ciclo: gos_advance no acaba) y con la hora
 *    vieja (disparo 3000 en vez de 2000). */
#define G32AI(off) (((gu32*)gmem_host(AI_STATE + (off)))->v)
static OSTime t_apagado;
static void main_apagado(void) {
    OSTime t = OSGetTime();
    AIInit(NULL);
    AIRegisterDMACallback(cb_dma);
    AIInitDMA(0x80500000u, 0x280);
    AIStartDMA();
    AIStopDMA();
    AISetDSPSampleRate(AI_SAMPLERATE_48KHZ);
    AISetDSPSampleRate(AI_SAMPLERATE_32KHZ);
    guest___AI_set_stream_sample_rate_80176914(0);
    AISetStreamVolLeft(1);
    AISetStreamVolRight(2);
    AISetStreamTrigger(10);
    AIResetStreamSampleCount();
    AISetStreamPlayState(AI_STREAM_START);
    AISetStreamPlayState(AI_STREAM_STOP);
    (void)AIGetStreamSampleCount(), (void)AIGetDMABytesLeft(), (void)AIGetStreamSampleRate(), (void)AIGetDSPSampleRate();
    t_apagado = OSGetTime() - t;
}
static void x_rearma(OSAlarm* alarm, void* context) {
    (void)alarm, (void)context;
    AISetStreamTrigger(2000);   /* como un callback del DTK desde otra interrupción */
}
static void main_rearma(void) { AISetStreamTrigger(3000); }

int main(void) {
    setenv("SCON4_UNIMPL", "tolerant", 1);   /* OSRegisterVersion sigue siendo stub (como en GXInit) */
    if (gmem_init() != 0) return 1;

    /* ---- apagado: nada en MEM1, ninguna alarma, nada llamado ---- */
    {
        u8* antes;
        arrancar(0);
        antes = malloc(MEM1_LEN);
        memcpy(antes, gmem_host(0x80000000u), MEM1_LEN);
        dma_calls = 0;
        AIInit(NULL);
        CHECK(AIRegisterDMACallback(cb_dma) == NULL && AIRegisterDMACallback(cb_dma2) == NULL);
        AIInitDMA(0x80500000u, 0x280);
        AIStartDMA();
        AISetDSPSampleRate(AI_SAMPLERATE_48KHZ);
        CHECK(AIGetDSPSampleRate() == 0 && AIGetStreamSampleRate() == 0 && AIGetDMAEnableFlag() == 0);
        CHECK(AIGetDMAStartAddr() == 0 && AIGetDMALength() == 0 && AIGetDMABytesLeft() == 0);
        guest___AI_set_stream_sample_rate_80176914(0);
        /* AI-stream: como hasta T8.0 */
        CHECK(AIRegisterStreamCallback(cb_stream) == NULL && AIRegisterStreamCallback(cb_stream_b) == cb_stream);
        CHECK(AIRegisterStreamCallback(cb_stream) == cb_stream_b);
        AISetStreamVolLeft(0x12);
        AISetStreamVolRight(0x34);
        AISetStreamTrigger(10);
        AIResetStreamSampleCount();
        AISetStreamPlayState(AI_STREAM_START);
        CHECK(AIGetStreamPlayState() == 1 && AIGetStreamVolLeft() == 0x12 && AIGetStreamVolRight() == 0x34);   /* sin cruzar */
        AISetStreamPlayState(3);
        CHECK(AIGetStreamPlayState() == 1);
        CHECK(ALARM_HANDLER(0x00) == 0 && ALARM_HANDLER(0x28) == 0);
        s_calls = 0;
        gos_advance((OSTime)OS_TIMER_CLOCK * 10);   /* 10 s */
        CHECK(AIGetStreamSampleCount() == 0 && s_calls == 0 && dma_calls == 0 && dma2_calls == 0);
        CHECK(memcmp(antes, gmem_host(0x80000000u), MEM1_LEN) == 0);
        {
            GosAiDma d;
            gos_ai_dma(&d);
            CHECK(!d.activa && d.n == 0 && d.addr == 0);
        }
        free(antes);
    }

    /* RKO (14/11/26 09:44) — T8.1 (R): apagado, desde un hilo con busy ticks: el tiempo no avanza */
    arrancar(0);
    t_apagado = -1;
    gos_set_busy_ticks(1024);
    gos_run_main(main_apagado);
    gos_set_busy_ticks(0);
    CHECK(t_apagado == 0 && ALARM_HANDLER(0x00) == 0 && ALARM_HANDLER(0x28) == 0);

    /* RKO (14/11/26 09:44) — T8.1 (R): rearme reentrante de la alarma del disparo (ver arriba) */
    {
        OSAlarm* x = (OSAlarm*)gmem_host(0x80600100u);
        OSTime t0;
        int ciclo;

        arrancar(1);
        AIInit(NULL);
        AIRegisterStreamCallback(cb_stream);
        s_calls = 0;
        s_rearma = 0;
        AIResetStreamSampleCount();
        AISetStreamTrigger(1000000);
        t0 = OSGetTime();
        AISetStreamPlayState(AI_STREAM_START);
        OSCreateAlarm(x);
        OSSetAlarm(x, 500, x_rearma);   /* vence en la primera espera activa del hilo */
        gos_set_busy_ticks(1024);
        gos_run_main(main_rearma);
        gos_set_busy_ticks(0);
        ciclo = G32AI(0x10) == AI_STATE || G32AI(0x14) == AI_STATE;   /* prev/next de la alarma apuntando a sí misma */
        CHECK(!ciclo && AIGetStreamTrigger() == 2000 && ALARM_HANDLER(0x00) != 0);
        if (!ciclo) {
            gos_advance(t0 + (OSTime)843 * 2000 - 1 - OSGetTime());
            CHECK(s_calls == 0);
            gos_advance(1);
            CHECK(s_calls == 1 && s_count[0] == 2000 && s_t[0] == t0 + (OSTime)843 * 2000);
            gos_advance((OSTime)843 * 2000);
            CHECK(s_calls == 1);
        }
    }

    /* ---- encendido: AIInit como la consola ---- */
    arrancar(1);
    guest___AIS_Callback_80277680.v = 0x1234;
    AIInit((void*)gmem_host(0x80600000u));
    CHECK(guest___AI_init_flag_80277690.v == 1 && guest___AIS_Callback_80277680.v == 0 && guest___AID_Callback_80277684.v == 0);
    CHECK(guest___CallbackStack_80277688.v == 0x80600000u);
    CHECK(AIGetStreamSampleRate() == 1 && AIGetDSPSampleRate() == 0 && AIGetStreamPlayState() == 0);
    CHECK(AIGetStreamTrigger() == 0 && AIGetStreamSampleCount() == 0 && AIGetStreamVolLeft() == 0);
    /* OSNanosecondsToTicks con 162 MHz: 324 ticks cada 8 µs */
    CHECK(bound_32KHz_80277698.v == 1276 && bound_48KHz_802776A0.v == 1701 && min_wait_802776A8.v == 1701);
    CHECK(max_wait_802776B0.v == 2551 && buffer_802776B8.v == 121);
    guest___AI_init_flag_80277690.v = 1;
    AIInit(NULL);   /* ya iniciada: no hace nada */
    CHECK(guest___CallbackStack_80277688.v == 0x80600000u);
    /* con pila propia, el callback se llama igual (el port no cambia de pila) */
    dma_calls = 0;
    dma_len = 0x280;
    AIRegisterDMACallback(cb_dma);
    AIInitDMA(bufs[0], 0x280);
    AIStartDMA();
    gos_advance(AI_DMA_IRQ_LATENCIA);
    CHECK(dma_calls == 1 && guest___AID_Active_80277694.v == 0);

    /* ---- AI DMA: periodo exacto, sin deriva ---- */
    prueba_dma(AI_SAMPLERATE_32KHZ, 0x280, 202320, 6000);   /* MusyX: 160 muestras, 5 ms */
    prueba_dma(AI_SAMPLERATE_32KHZ, 0x3C0, 303480, 3000);   /* HVQM4: 240 muestras, 7,5 ms */
    prueba_dma(AI_SAMPLERATE_48KHZ, 0x280, 134880, 3000);
    prueba_dma(AI_SAMPLERATE_32KHZ, 0x20, 10116, 2000);     /* el bloque mínimo: 8 muestras */

    /* manejadores tarde (espera activa de 7777 ticks): los bloques siguen a la hora exacta, sin deriva */
    {
        OSTime t0;
        int i, ok = 1, tarde = 0;
        arrancar(1);
        AIInit(NULL);
        dma_calls = dma_bad = 0;
        dma_next = 0;
        dma_len = 0x280;
        AIRegisterDMACallback(cb_dma);
        AIInitDMA(bufs[0], 0x280);
        t0 = OSGetTime();
        AIStartDMA();
        gos_set_busy_ticks(7777);
        busy_fin = t0 + (OSTime)202320 * 2000;
        gos_run_main(main_ocupado);
        gos_set_busy_ticks(0);
        CHECK(dma_calls == 2001 && dma_bad == 0);
        for (i = 1; i < dma_calls; i++) {
            OSTime late = dma_t[i] - dma_bt0[i];
            if (dma_bt0[i] != t0 + (OSTime)i * 202320 || late < 0 || late >= 7777 || dma_cur[i] != bufs[i % NBUF]) ok = 0;
            if (late > 0) tarde++;
        }
        CHECK(ok && tarde > 1000);
    }

    /* cambio de callback: el viejo vuelve; las siguientes van al nuevo */
    prueba_dma(AI_SAMPLERATE_32KHZ, 0x280, 202320, 10);
    {
        int c = dma_calls;
        CHECK(AIRegisterDMACallback(cb_dma2) == cb_dma);
        dma2_calls = 0;
        gos_advance(202320 * 3);
        CHECK(dma_calls == c && dma2_calls == 3);
        CHECK(AIRegisterDMACallback(cb_dma) == cb_dma2);
    }
    /* parar y volver a arrancar */
    {
        OSTime t;
        int c;
        AIStopDMA();
        CHECK(ALARM_HANDLER(0x28) == 0 && AIGetDMABytesLeft() == 0);
        c = dma_calls;
        gos_advance(202320 * 5);
        CHECK(dma_calls == c);
        AIInitDMA(bufs[0], 0x280);
        t = OSGetTime();
        AIStartDMA();
        AIStartDMA();   /* ya activo: no rearranca */
        gos_advance(AI_DMA_IRQ_LATENCIA);
        CHECK(dma_calls == c + 1 && dma_t[c] == t + AI_DMA_IRQ_LATENCIA && dma_cur[c] == bufs[0]);
        gos_advance(202320 - AI_DMA_IRQ_LATENCIA);
        CHECK(dma_calls == c + 2 && dma_t[c + 1] == t + 202320);
    }
    /* longitud 0: el DMA espera sin interrupciones y sigue cuando la hay */
    {
        int c;
        dma_len = 0;   /* desde aquí el callback programa longitud 0 para el bloque siguiente */
        c = dma_calls;
        gos_advance(202320);
        CHECK(dma_calls == c + 1);   /* copia el de 0x280 que programó el callback anterior y avisa: este programa 0 */
        gos_advance(202320 * 4);
        CHECK(dma_calls == c + 1);   /* el bloque de longitud 0 no avisa y el DMA espera */
        {
            GosAiDma d;
            gos_ai_dma(&d);
            CHECK(!d.activa);
        }
        dma_len = 0x280;
        AIInitDMA(bufs[1], 0x280);   /* ya tiene longitud: arranca con la latencia */
        gos_advance(AI_DMA_IRQ_LATENCIA);
        CHECK(dma_calls == c + 2 && dma_cur[c + 1] == bufs[1]);
    }

    /* ---- AI-stream: cuenta y disparo en tiempo virtual ---- */
    arrancar(1);
    AIInit(NULL);
    CHECK(AIRegisterStreamCallback(cb_stream) == NULL);
    s_calls = 0;
    s_rearma = 1;
    AISetStreamVolLeft(0x40);
    AISetStreamVolRight(0x80);
    AIResetStreamSampleCount();
    AISetStreamTrigger(48000);
    gos_advance(5000);
    CHECK(AIGetStreamSampleCount() == 0 && ALARM_HANDLER(0x00) == 0);   /* parado: ni cuenta ni alarma */
    {
        OSTime t0 = OSGetTime();
        AISetStreamPlayState(AI_STREAM_START);
        CHECK(AIGetStreamVolLeft() == 0x40 && AIGetStreamVolRight() == 0x80);   /* a 48 kHz no pasa por el SRC */
        gos_advance(842);
        CHECK(AIGetStreamSampleCount() == 0);
        gos_advance(1);
        CHECK(AIGetStreamSampleCount() == 1);
        avanzar(843 * 1000 - 843 + 421);
        CHECK(AIGetStreamSampleCount() == 1000);
        avanzar((OSTime)843 * 48000 - OSGetTime() + t0 - 1);
        CHECK(s_calls == 0 && AIGetStreamSampleCount() == 47999);
        gos_advance(1);
        CHECK(s_calls == 1 && s_count[0] == 48000 && s_t[0] == t0 + (OSTime)843 * 48000);
        CHECK(AIGetStreamTrigger() == 96000);
        avanzar((OSTime)843 * 48000 * 9);
        CHECK(s_calls == 10 && s_count[9] == 480000 && s_t[9] == t0 + (OSTime)843 * 480000);
        /* pausa: la cuenta se queda y no hay interrupciones */
        AISetStreamPlayState(AI_STREAM_STOP);
        {
            u32 c = AIGetStreamSampleCount();
            CHECK(ALARM_HANDLER(0x00) == 0);
            gos_advance((OSTime)843 * 100000);
            CHECK(AIGetStreamSampleCount() == c && s_calls == 10);
        }
    }
    /* disparo = la cuenta actual: no dispara (la siguiente vez que pasa es tras 2^32 muestras) */
    s_rearma = 0;
    s_calls = 0;
    AIResetStreamSampleCount();
    AISetStreamTrigger(0);
    AISetStreamPlayState(AI_STREAM_START);
    avanzar((OSTime)843 * 200000);
    CHECK(s_calls == 0 && AIGetStreamSampleCount() == 200000);
    /* reiniciar la cuenta sonando: vuelve a 0 y el disparo cuenta desde ahí */
    AISetStreamTrigger(100);
    AIResetStreamSampleCount();
    {
        OSTime t = OSGetTime();
        avanzar((OSTime)843 * 100);
        CHECK(s_calls == 1 && s_count[0] == 100 && s_t[0] == t + 843 * 100);
    }
    /* 32 kHz (__AI_set_stream_sample_rate(0)): medios ticks exactos, 1264,5 por muestra */
    AISetStreamPlayState(AI_STREAM_STOP);
    guest___AI_set_stream_sample_rate_80176914(AI_SAMPLERATE_32KHZ);
    CHECK(AIGetStreamSampleRate() == 0 && AIGetStreamSampleCount() == 0 && AIGetDSPSampleRate() == 0);
    s_calls = 0;
    AISetStreamTrigger(3);
    AISetStreamVolLeft(0x11);
    AISetStreamVolRight(0x22);
    {
        OSTime t = OSGetTime();
        AISetStreamPlayState(AI_STREAM_START);   /* con el stream a 32 kHz pasa por el SRC: el SDK cruza los volúmenes */
        CHECK(AIGetStreamVolLeft() == 0x22 && AIGetStreamVolRight() == 0x11);
        gos_advance(1264);
        CHECK(AIGetStreamSampleCount() == 0);
        gos_advance(1);
        CHECK(AIGetStreamSampleCount() == 1);
        gos_advance(1264);   /* 2529 = 2 muestras exactas */
        CHECK(AIGetStreamSampleCount() == 2 && s_calls == 0);
        gos_advance(1264);   /* 3 muestras = 3793,5 → tick 3794 */
        CHECK(s_calls == 0);
        gos_advance(1);
        CHECK(s_calls == 1 && s_count[0] == 3 && s_t[0] == t + 3794);
        avanzar((OSTime)2529 * 500000);   /* 1 000 000 muestras más: sin deriva */
        CHECK(AIGetStreamSampleCount() == (u32)((OSGetTime() - t) * 2 / 2529) && AIGetStreamSampleCount() == 1000003);
    }

    printf("test_ai: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
