/* RKO (14/11/26 15:14) — T8.2 (A): el DVD-stream en tiempo virtual con el sonido encendido (la pista avanza, acaba, pasa a la
 * siguiente o se para como en la unidad; ver la cabecera de la sección DVD-stream) y la traza SCON4_DTK_TRAZA; apagado, lo de
 * T5.40 sin cambiar nada. */
/* RKO (14/11/26 08:57) — T8.1 (A): la parte de AI deja de ser muda con el sonido encendido (AI DMA virtual y AI-stream en tiempo
 * virtual; ver la cabecera de la sección AI y include/os/ai.h) y su estado pasa a GOS_STATE + 0x260; apagado, lo de siempre. Lo
 * que sigue de esta cabecera (T5.40) describe el apagado y el DVD-stream, que no cambia en T8.1 (T8.2). */
/* RKO (29/09/26 21:05) — T5.40: backend MUDO y determinista del audio en streaming del disco (AI-stream y DVD-stream del
 * SDK), lo que llama el DTK (game/dtk.c). Firmas y números de orden de zeldaret/tp libs/dolphin (CC0).
 *
 * AI (registros del hardware, estado del host): sin audio. Se guardan y se devuelven volúmenes, estado de reproducción,
 * disparo y callback, pero la cuenta de muestras NO avanza (no hay reproducción hasta F8): nunca alcanza el disparo y
 * el callback de AI registrado (el __DTKCallbackForAIInterrupt del DTK) no se llama NUNCA. Consecuencia: una pista
 * no acaba y el DTK no pasa a la siguiente por sí solo.
 *
 * DVD-stream: las órdenes se encolan como en la unidad (una a una, por orden de llegada) y cada una termina
 * un campo de VI (VI_FIELD_TICKS) después de empezar, con una OSAlarm del port. El callback del juego se llama desde el
 * manejador de la alarma (contexto de interrupción, como cbForStateBusy) con (resultado, bloque), como el SDK:
 *   preparar → 0, salvo con AutoFinishing (ver abajo);
 *   cancelar, parar al final → 0;
 *   estado de error (DI E2 00, «¿suena?») → 1 mientras haya un stream preparado y sin cancelar; si no, 0;
 *   dirección de reproducción (E2 01, ×4) → el inicio del stream en el disco (la posición no avanza).
 * AutoFinishing, como stateBusy/cbForStateBusy del SDK (en el DOL, lbl_80277594): «parar al final» lo pone a 1 y el
 * siguiente «preparar» pregunta antes si el stream suena; si suena (preparado y sin cancelar), la orden se ignora
 * (estado 9 IGNORED, resultado -2) y sigue el stream anterior; si no, AutoFinishing vuelve a 0 y se prepara. El DTK pide
 * «parar al final» tras cada preparación, así que esto solo pesa si se prepara sin cancelar antes (DTKSetState(2) +
 * DTKFlushTracks); sus callbacks de preparación no miran el resultado.
 * Estado en RAM de consola: StreamShim en STREAM_STATE = GOS_STATE + 0x200 (0x81FF0200-0x81FF024F). RunQueue ocupa
 * 0x81FF0000-0x81FF00FF (gos.c) y VI 0x81FF0100-0x81FF0137 (vi.c); nada más usa 0x81FF02xx.
 *
 * Nombres: symbols.txt llamaba (hasta T5.40) cbForGetStream{ErrorStatus,PlayAddr,StartAddr,Length}Sync a 0x80171C78/D34/DF0/EAC, pero
 * su asm pone block->command = 7, 8, 9 y 10: son DVDCancelStreamAsync, DVDStopStreamAtEndAsync,
 * DVDGetStreamErrorStatusAsync y DVDGetStreamPlayAddrAsync (los cbFor…Sync de verdad no están en el DOL).
 * RKO (29/09/26 21:54) — T5.40: renombradas así en symbols.txt de las dos versiones (sin alias).
 * Bloques de orden: layout de la consola (big-endian). DVDFileInfo: la struct del port de game/sdk.h (startAddr, length
 * y callback nativos, como en dvd.c); su bloque (fi->cb) se trata como DVDCommandBlock. Firmas públicas con tipos del
 * host (void* para el bloque; callbacks = punteros a función del host), las mismas que declara game/dtk.c. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/sdk.h"
#include "os/ai.h"
#include "os/gos.h"
#include "os/sonido.h"
#include "os/sontraza.h"   /* RKO (22/11/26 20:13) — T8.18 (B): la traza SV1 (herramienta) */
#include "musyx/mx_synth.h"

#define STREAM_STATE 0x81FF0200u /* GOS_STATE + 0x200 */

#define DVD_COMMAND_INITSTREAM          6
#define DVD_COMMAND_CANCELSTREAM        7
#define DVD_COMMAND_STOP_STREAM_AT_END  8
#define DVD_COMMAND_REQUEST_AUDIO_ERROR 9
#define DVD_COMMAND_REQUEST_PLAY_ADDR   10
#define DVD_STATE_END     0
#define DVD_STATE_BUSY    1
#define DVD_STATE_WAITING 2
#define DVD_STATE_IGNORED 9
#define DVD_RESULT_IGNORED (-2)

typedef struct DISC_STRUCT DVDCommandBlock {
    gmem_u32 next;          /* 0x00 cola de espera */
    gmem_u32 prev;          /* 0x04 */
    u32 command;            /* 0x08 */
    s32 state;              /* 0x0C */
    u32 offset;             /* 0x10 */
    u32 length;             /* 0x14 */
    gmem_u32 addr;          /* 0x18 */
    u32 currTransferSize;   /* 0x1C */
    u32 transferredSize;    /* 0x20 */
    gmem_u32 id;            /* 0x24 */
    gmem_u32 callback;      /* 0x28 dirección de consola (gfn_guest_of) */
    gmem_u32 userData;      /* 0x2C */
} DVDCommandBlock;
GMEM_ASSERT_SIZE(DVDCommandBlock, 0x30);

typedef void (*DVDCBCallback)(s32 result, void* block);
typedef void (*DVDCallback)(s32 result, DVDFileInfo* fileInfo);

typedef struct DISC_STRUCT StreamShim {
    OSAlarm alarm;          /* 0x00 fin de la orden en curso */
    gmem_u32 first;         /* 0x28 cola: first = la que se ejecuta; enlazada por block->next */
    gmem_u32 last;          /* 0x2C */
    u32 busy;               /* 0x30 1 = alarma armada */
    u32 prepared;           /* 0x34 1 = stream preparado (hasta cancelarlo) */
    u32 start;              /* 0x38 posición en el disco del stream */
    u32 length;             /* 0x3C */
    u32 stopAtEnd;          /* 0x40 */
    u32 autoFinishing;      /* 0x44 AutoFinishing del SDK (ver cabecera) */
    OSTime stamp;           /* 0x48 hora a la que se armó la alarma */
} StreamShim;
GMEM_ASSERT_SIZE(StreamShim, 0x50);

/* RKO (14/11/26 15:14) — T8.2 (A): la unidad del DVD-stream con el sonido ENCENDIDO (en GOS_STATE + 0x400; ver la sección
 * DVD-stream). Con el sonido apagado no se toca. */
#define DVDS_STATE 0x81FF0400u /* GOS_STATE + 0x400, hasta 0x81FF043F (0x440-0x47F reservado para el DVD-stream) */

typedef struct DISC_STRUCT DvdStream {
    OSTime t0;          /* 0x00 inicio del tramo del reloj (las mismas horas a las que la AI rebasa su cuenta: ais_t0) */
    u64 base;           /* 0x08 muestras con la AI en marcha desde gos_init hasta t0 (no se reinicia con SCRESET) */
    u64 hecho;          /* 0x10 hasta qué muestra del reloj se ha aplicado a la pista */
    OSTime t_fin;       /* 0x18 hora virtual exacta del último final de pista */
    u32 activo;         /* 0x20 m_stream de Dolphin: 1 = hay stream (suena si la AI está en marcha) */
    u32 parar;          /* 0x24 «parar al final» (E1 00 con 0, 0) */
    u32 cur_inicio;     /* 0x28 pista en curso: posición en el disco (bytes) */
    u32 cur_long;       /* 0x2C longitud (bytes) */
    u32 sig_inicio;     /* 0x30 la siguiente (la del último E1; sin otro E1, la misma) */
    u32 sig_long;       /* 0x34 */
    u32 muestras;       /* 0x38 muestras estéreo de la pista en curso ya reproducidas */
    u32 fines;          /* 0x3C finales de pista desde gos_init */
} DvdStream;
GMEM_ASSERT_SIZE(DvdStream, 0x40);

static void dvds_rebasar(u32 aicr_viejo);
static void traza_aiint(u32 cuenta);
void cbForPrepareStreamAsync(s32 result, void* block);   /* RKO (22/11/26 20:14) — T8.18 (B): la traza SV1 la nombra antes */


/* ------------------------------------------------------------------ AI ---- */
/* RKO (14/11/26 08:55) — T8.1 (A): la AI del SDK fiel con el sonido encendido, en tiempo virtual (ADR 007, decisiones 3-6).
 * Contrato en include/os/ai.h. C desde el asm del DOL (ai.s, 0x801765EC-0x80176F20; casa con tp libs/dolphin/src/ai/ai.c, CC0,
 * salvo AIGetStreamSampleCount, AISetStreamSampleRate, AIStopDMA, AIGetDMA*, AICheckInit y AIReset, que el DOL no trae) y la
 * semántica de los registros de Dolphin (AudioInterface.cpp y DSP.cpp, GPL-2.0-or-later: solo referencia, no se copia nada).
 *
 * Registros (AICR 0xCC006C00, AIVR, AISCNT, AIIT; DSP 0xCC005030/32/36 del AI DMA) → AiRegs en GOS_STATE + 0x260 (0x81FF0260-
 * 0x81FF02FF), con sus dos OSAlarm. Variables del SDK (__AIS_Callback, __AID_Callback, __CallbackStack, __AI_init_flag,
 * __AID_Active, bound_32KHz… en .sbss 0x80277680-0x802776BF): con el sonido ENCENDIDO, las del DOL, como en la consola; con el
 * sonido APAGADO no se tocan (MEM1 igual que hasta T8.0) y el callback del stream va a AiRegs.ais_cb.
 *
 * APAGADO (gos_sonido() == 0) = exactamente lo de hasta T8.0: el AI-stream guarda y devuelve volúmenes, estado, disparo y callback,
 * la cuenta no avanza y no hay alarmas ni llamadas; AIInit, AIInitDMA, AIStartDMA, AIRegisterDMACallback, AISetDSPSampleRate,
 * AIGetDSPSampleRate y AIGetStreamSampleRate eran stubs UNIMPL (0, sin escribir nada) y lo siguen pareciendo.
 *
 * ENCENDIDO:
 * - AICR como en Dolphin: PSTAT (bit 0) arranca y para la cuenta; AISFR (bit 1: 1 = 48 kHz) y AIDFR (bit 6: 1 = 32 kHz) eligen las
 *   frecuencias; SCRESET (bit 5) pone la cuenta a 0 y no se guarda (se lee 0); escribir AIINT (bit 3) a 1 lo borra. La cuenta es
 *   perezosa: aiscnt muestras hasta ais_t0 más floor(2·(ahora − ais_t0) / medios) mientras suena, sin deriva. Al cambiar PSTAT, la
 *   frecuencia o al reiniciarla se rebasa (lo que lleve de muestra se pierde, como el m_last_cpu_time de Dolphin).
 * - Interrupción del stream (AIINT): una OSAlarm a la hora exacta en que la cuenta llega al disparo (el disparo dentro de
 *   (cuenta, cuenta nueva], como IncreaseSampleCount de Dolphin; si ya está en el disparo, la siguiente es tras 2^32 muestras).
 *   El manejador es __AISHandler: borra AIINT y llama a __AIS_Callback con la cuenta, en contexto de interrupción (el de las
 *   alarmas del SO del port, como stream_done). La máscara AIINTMSK no se modela (el SDK no la toca; la interrupción llega).
 * - AI DMA (DSP.cpp de Dolphin): al pasar de parado a activo se copia el registro (dirección, longitud) al bloque en curso y la
 *   interrupción AID llega AI_DMA_IRQ_LATENCIA ticks después; al acabar cada bloque (longitud/4 muestras estéreo a la frecuencia
 *   de la DSP: len·1264,5/4 o len·843/4 ticks, exacto porque len es múltiplo de 32) se vuelve a copiar el registro (lo que haya
 *   puesto AIInitDMA mientras tanto) y llega otra interrupción: el callback programa el bloque SIGUIENTE. Las horas son absolutas
 *   (t1 = t0 + duración; la alarma se arma a t1 aunque el manejador corra tarde): sin deriva. Longitud 0 al copiar = el DMA se
 *   queda esperando sin interrupciones hasta que AIInitDMA dé longitud (Dolphin espera al siguiente periodo de 32 B; aquí, al
 *   momento, con la latencia de arranque). AIStopDMA cancela la alarma. __AIDHandler llama a __AID_Callback con __AID_Active de
 *   guarda; __AICallbackStackSwitch no cambia de pila (el port corre en corrutinas): llama al callback directamente.
 * - __AI_SRC_INIT espera en la consola un flanco de 32 kHz y otro de 48 kHz (≤ 0,12 ms) y deja la cuenta en ~2 muestras que el
 *   llamador borra en seguida; aquí no pasa tiempo (el tiempo virtual solo avanza en los puntos fijos del SO) y deja los mismos
 *   bits del AICR (PSTAT y AISFR a 0) con la cuenta a 0. bound_32KHz… se calculan como en AIInit (del reloj de 0x800000F8) aunque
 *   el port no los use.
 * - El DMA no lo arranca nadie en T8.1 (MusyX es un shim y el vídeo un stub); el stream, el DTK (DTKInit + __DTKStartAi). */
#define AI_STATE 0x81FF0260u /* GOS_STATE + 0x260, hasta 0x81FF02FF */

#define AICR_PSTAT   0x01u
#define AICR_AISFR   0x02u
#define AICR_AIINT   0x08u
#define AICR_SCRESET 0x20u
#define AICR_AIDFR   0x40u

enum { DMA_PARADA = 0, DMA_ARRANQUE = 1, DMA_BLOQUE = 2, DMA_ESPERA = 3 };

typedef struct DISC_STRUCT AiRegs {
    OSAlarm ais_alarm;  /* 0x00 disparo del stream (AIINT) */
    OSAlarm dma_alarm;  /* 0x28 interrupción AID: arranque o fin de bloque */
    u32 aicr;           /* 0x50 AI control (sin SCRESET) */
    u32 aivr;           /* 0x54 volúmenes: bits 0-7 izquierdo, 8-15 derecho */
    u32 aiscnt;         /* 0x58 cuenta hasta ais_t0 */
    u32 aiit;           /* 0x5C disparo */
    OSTime ais_t0;      /* 0x60 */
    u16 dma_hi;         /* 0x68 DSP 0xCC005030: dirección, parte alta */
    u16 dma_lo;         /* 0x6A DSP 0xCC005032: parte baja */
    u16 dma_ctl;        /* 0x6C DSP 0xCC005036: bit 15 activo, 0-14 longitud / 32 */
    u16 dma_estado;     /* 0x6E DMA_* */
    u32 dma_addr;       /* 0x70 bloque en curso: dirección física */
    u32 dma_len;        /* 0x74 bloque en curso: bytes */
    OSTime dma_t0;      /* 0x78 inicio del bloque en curso */
    OSTime dma_t1;      /* 0x80 fin */
    u32 dma_n;          /* 0x88 bloques copiados desde gos_init */
    u32 dma_medios;     /* 0x8C medios ticks por muestra del bloque en curso */
    gmem_u32 ais_cb;    /* 0x90 callback del stream con el sonido apagado (dirección de consola) */
    u32 pad[3];         /* 0x94 */
} AiRegs;
GMEM_ASSERT_SIZE(AiRegs, 0xA0);

/* variables del SDK en el DOL (.sbss; las locales llevan la dirección en el nombre: tools/gen_guest.py) */
typedef struct DISC_STRUCT AiS64 {
    s64 v;
} AiS64;
extern gu32 guest___AIVersion;                 /* .sdata: puntero a la cadena de versión */
extern gu32 guest___AIS_Callback_80277680;
extern gu32 guest___AID_Callback_80277684;
extern gu32 guest___CallbackStack_80277688;
extern gu32 guest___AI_init_flag_80277690;
extern gu32 guest___AID_Active_80277694;
extern AiS64 bound_32KHz_80277698, bound_48KHz_802776A0, min_wait_802776A8, max_wait_802776B0, buffer_802776B8;
#define __AIS_Callback  guest___AIS_Callback_80277680.v
#define __AID_Callback  guest___AID_Callback_80277684.v
#define __CallbackStack guest___CallbackStack_80277688.v
#define __AI_init_flag  guest___AI_init_flag_80277690.v
#define __AID_Active    guest___AID_Active_80277694.v

void OSRegisterVersion(const char* id); /* stub del port (como en GXInit) */

/* las locales del DOL con su nombre del port (gnames.h): así 0x80176914… dejan de ser stubs */
void guest___AI_set_stream_sample_rate_80176914(u32 rate);
void guest___AISHandler_80176BBC(s16 interrupt, void* context);
void guest___AIDHandler_80176C38(s16 interrupt, void* context);
void guest___AICallbackStackSwitch_80176CE4(u32 cb);
void guest___AI_SRC_INIT_80176D3C(void);

static AiRegs* ai(void) { return DP(AiRegs, AI_STATE); }

static u32 ais_medios(const AiRegs* a) { return (a->aicr & AICR_AISFR) ? AI_MEDIOS_TICKS_48K : AI_MEDIOS_TICKS_32K; }
static u32 dsp_medios(const AiRegs* a) { return (a->aicr & AICR_AIDFR) ? AI_MEDIOS_TICKS_32K : AI_MEDIOS_TICKS_48K; }

/* muestras desde ais_t0 (solo encendido y sonando) */
static u64 ais_desde_t0(const AiRegs* a) { return (u64)(OSGetTime() - a->ais_t0) * 2u / ais_medios(a); }

static u32 ais_cuenta(const AiRegs* a) {
    if (!gos_sonido() || !(a->aicr & AICR_PSTAT)) return a->aiscnt;
    return a->aiscnt + (u32)ais_desde_t0(a);
}

static void ais_alarma(OSAlarm* alarm, void* context);

/* (re)arma la alarma del disparo: a la hora en que la cuenta llega a aiit; nada si está apagado o parado */
static void ais_armar(AiRegs* a) {
    u64 m, k;
    OSTime fire;
    int e;

    if (!gos_sonido()) return;
    if (!(a->aicr & AICR_PSTAT)) {
        OSCancelAlarm(&a->ais_alarm);
        return;
    }
    m = ais_desde_t0(a);
    k = (u32)(a->aiit - (a->aiscnt + (u32)m));
    if (k == 0) k = (u64)1 << 32;
    fire = a->ais_t0 + (OSTime)(((m + k) * ais_medios(a) + 1) / 2);   /* primer tick en que floor(2·dt/medios) ≥ m + k */
    if (a->ais_alarm.handler != 0 && a->ais_alarm.fire == fire) return;   /* ya armada a esa hora: no se reordena la cola */
    /* RKO (14/11/26 09:44) — T8.1 (R): cancelar y volver a armar con las interrupciones deshabilitadas. Sin esto, desde un hilo y con
     * busy ticks, el OSRestoreInterrupts de OSCancelAlarm avanzaba el tiempo y disparaba alarmas ANTES del OSSetAlarm: si un manejador
     * rearmaba esta misma alarma (un callback del DTK), el OSCreateAlarm de aquí la daba por libre estando enlazada y el OSSetAlarm la
     * insertaba otra vez (cola con un ciclo: gos_advance no acaba) y con la hora calculada antes (test_ai, «rearme reentrante») */
    e = OSDisableInterrupts();
    OSCancelAlarm(&a->ais_alarm);
    OSCreateAlarm(&a->ais_alarm);
    OSSetAlarm(&a->ais_alarm, fire - OSGetTime(), ais_alarma);
    OSRestoreInterrupts(e);
}

/* escritura en el AICR, con los efectos del hardware (AudioInterface.cpp de Dolphin, solo referencia) */
static void aicr_escribir(u32 val) {
    AiRegs* a = ai();
    u32 old = a->aicr;
    u32 cnt = ais_cuenta(a);

    /* RKO (14/11/26 15:14) — T8.2 (A): el reloj del DVD-stream se rebasa a las mismas horas que la cuenta (misma fase, sin deriva) */
    if (gos_sonido() && (((old ^ val) & (AICR_PSTAT | AICR_AISFR)) != 0 || (val & AICR_SCRESET))) dvds_rebasar(old);
    /* SCRESET no se guarda; AIINT lo pone el hardware y escribir 1 lo borra (escribir 0 lo deja) */
    a->aicr = (val & ~(AICR_SCRESET | AICR_AIINT)) | (old & AICR_AIINT & ~val);
    if (((old ^ val) & (AICR_PSTAT | AICR_AISFR)) != 0) {   /* parar, arrancar o cambiar de frecuencia: se rebasa */
        a->aiscnt = cnt;
        a->ais_t0 = OSGetTime();
    }
    if (val & AICR_SCRESET) {
        a->aiscnt = 0;
        a->ais_t0 = OSGetTime();
    }
    ais_armar(a);
}

/* ---- AI-stream ---- */
AISCallback AIRegisterStreamCallback(AISCallback callback) {
    u32 old;
    int e;

    if (!gos_sonido()) {   /* como hasta T8.0: se guarda y se devuelve (en AiRegs, fuera de MEM1); nunca se llama */
        old = ai()->ais_cb;
        e = OSDisableInterrupts();
        ai()->ais_cb = GFNU(callback);
        OSRestoreInterrupts(e);
        return old ? GFNCALL(AISCallback, old) : NULL;
    }
    old = __AIS_Callback;
    e = OSDisableInterrupts();
    __AIS_Callback = GFNU(callback);
    OSRestoreInterrupts(e);
    return old ? GFNCALL(AISCallback, old) : NULL;
}

/* no está en el DOL (en tp lee AISCNT) */
u32 AIGetStreamSampleCount(void) { return ais_cuenta(ai()); }

void AIResetStreamSampleCount(void) { aicr_escribir((ai()->aicr & ~AICR_SCRESET) | AICR_SCRESET); }

void AISetStreamTrigger(u32 trigger) {
    AiRegs* a = ai();

    a->aiit = trigger;
    ais_armar(a);
}

u32 AIGetStreamTrigger(void) { return ai()->aiit; }

void AISetStreamPlayState(u32 state) {
    AiRegs* a = ai();
    u8 vol_left, vol_right;
    int e;

    gos_sontraza("AP", 1, state, 0, 0, 0);   /* RKO (22/11/26 20:14) — T8.18 (B): traza SV1 (R: tras las declaraciones, como el resto del fichero) */

    if (!gos_sonido()) {   /* como hasta T8.0: el bit 0 del AICR, solo si cambia */
        if (state != AIGetStreamPlayState()) a->aicr = (a->aicr & ~AICR_PSTAT) | (state & 1);
        return;
    }
    if (state == AIGetStreamPlayState()) return;
    if (AIGetStreamSampleRate() == 0 && state == AI_STREAM_START) {
        /* el SDK guarda los volúmenes cruzados (r30 = derecho, r29 = izquierdo) y los repone así: se intercambian */
        vol_left = AIGetStreamVolRight();
        vol_right = AIGetStreamVolLeft();
        AISetStreamVolRight(0);
        AISetStreamVolLeft(0);
        e = OSDisableInterrupts();
        guest___AI_SRC_INIT_80176D3C();
        aicr_escribir((a->aicr & ~AICR_SCRESET) | AICR_SCRESET);
        aicr_escribir((a->aicr & ~AICR_PSTAT) | AICR_PSTAT);
        OSRestoreInterrupts(e);
        AISetStreamVolLeft(vol_left);
        AISetStreamVolRight(vol_right);
        return;
    }
    aicr_escribir((a->aicr & ~AICR_PSTAT) | state);
}

u32 AIGetStreamPlayState(void) { return ai()->aicr & AICR_PSTAT; }

void AISetStreamVolLeft(u8 vol) {
    gos_sontraza("AV", 1, vol, 0, 0, 0);   /* RKO (22/11/26 20:14) — T8.18 (B): traza SV1 */
    ai()->aivr = (ai()->aivr & ~0xFFu) | vol;
}
u8 AIGetStreamVolLeft(void) { return (u8)ai()->aivr; }
void AISetStreamVolRight(u8 vol) {
    gos_sontraza("AR", 1, vol, 0, 0, 0);   /* RKO (22/11/26 20:14) — T8.18 (B): traza SV1 */
    ai()->aivr = (ai()->aivr & ~0xFF00u) | ((u32)vol << 8);
}
u8 AIGetStreamVolRight(void) { return (u8)(ai()->aivr >> 8); }

u32 AIGetStreamSampleRate(void) {
    if (!gos_sonido()) return 0;   /* era stub */
    return (ai()->aicr >> 1) & 1;
}

/* rate 0 = 32 kHz (AIDFR = 1), 1 = 48 kHz */
void AISetDSPSampleRate(u32 rate) {
    AiRegs* a = ai();
    u8 vol_left, vol_right;
    u32 play_state, afr_state;
    int e;

    if (!gos_sonido()) return;   /* era stub */
    if (rate == AIGetDSPSampleRate()) return;
    aicr_escribir(a->aicr & ~AICR_AIDFR);
    if (rate != AI_SAMPLERATE_32KHZ) return;
    vol_left = AIGetStreamVolLeft();
    vol_right = AIGetStreamVolRight();
    play_state = a->aicr & AICR_PSTAT;
    afr_state = AIGetStreamSampleRate();
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    e = OSDisableInterrupts();
    guest___AI_SRC_INIT_80176D3C();
    aicr_escribir((a->aicr & ~AICR_SCRESET) | AICR_SCRESET);
    aicr_escribir((a->aicr & ~AICR_AISFR) | (afr_state << 1));
    aicr_escribir((a->aicr & ~AICR_PSTAT) | play_state);
    aicr_escribir(a->aicr | AICR_AIDFR);
    OSRestoreInterrupts(e);
    AISetStreamVolLeft(vol_left);
    AISetStreamVolRight(vol_right);
}

u32 AIGetDSPSampleRate(void) {
    if (!gos_sonido()) return 0;   /* era stub */
    return ((ai()->aicr >> 6) & 1) ^ 1;
}

/* local del DOL (0x80176914): AIInit la llama con 48 kHz */
void guest___AI_set_stream_sample_rate_80176914(u32 rate) {
    AiRegs* a = ai();
    u32 play_state, dsp_src_state;
    u8 vol_left, vol_right;
    int e;

    if (!gos_sonido()) return;
    if (rate == AIGetStreamSampleRate()) return;
    play_state = a->aicr & AICR_PSTAT;
    vol_left = AIGetStreamVolLeft();
    vol_right = AIGetStreamVolRight();
    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);
    dsp_src_state = a->aicr & AICR_AIDFR;
    aicr_escribir(a->aicr & ~AICR_AIDFR);
    e = OSDisableInterrupts();
    guest___AI_SRC_INIT_80176D3C();
    aicr_escribir(a->aicr | dsp_src_state);
    aicr_escribir((a->aicr & ~AICR_SCRESET) | AICR_SCRESET);
    aicr_escribir((a->aicr & ~AICR_AISFR) | (rate << 1));
    OSRestoreInterrupts(e);
    AISetStreamPlayState(play_state);
    AISetStreamVolLeft(vol_left);
    AISetStreamVolRight(vol_right);
}

/* local del DOL (0x80176D3C): ver la cabecera de la sección (sin espera; los mismos bits al acabar) */
void guest___AI_SRC_INIT_80176D3C(void) {
    AiRegs* a = ai();

    if (!gos_sonido()) return;
    aicr_escribir((a->aicr & ~(AICR_AISFR | AICR_PSTAT)) | AICR_SCRESET | AICR_PSTAT);   /* 32 kHz, en marcha */
    aicr_escribir(a->aicr | AICR_AISFR | AICR_PSTAT);                                     /* 48 kHz */
    aicr_escribir(a->aicr & ~(AICR_AISFR | AICR_PSTAT));                                  /* parado */
}

/* ---- AI DMA ---- */
AIDCallback AIRegisterDMACallback(AIDCallback callback) {
    u32 old;
    int e;

    if (!gos_sonido()) return NULL;   /* era stub */
    old = __AID_Callback;
    e = OSDisableInterrupts();
    __AID_Callback = GFNU(callback);
    OSRestoreInterrupts(e);
    return old ? GFNCALL(AIDCallback, old) : NULL;
}

static void dma_alarma(OSAlarm* alarm, void* context);

GosAiDmaGancho gos_ai_dma_gancho; /* RKO (23/11/26 21:35) — T8.24 (D): os/ai.h */

/* copia el registro al bloque en curso, que empieza en t0; 0 si la longitud es 0 (el DMA espera) */
static int dma_copiar(AiRegs* a, OSTime t0) {
    a->dma_addr = (((u32)a->dma_hi << 16) & 0x03FF0000u) | (a->dma_lo & 0xFFE0u);
    a->dma_len = (u32)(a->dma_ctl & 0x7FFFu) << 5;
    a->dma_t0 = t0;
    a->dma_medios = dsp_medios(a);
    if (a->dma_len == 0) {
        a->dma_t1 = t0;
        a->dma_estado = DMA_ESPERA;
        return 0;
    }
    /* len/4 muestras × medios / 2: len es múltiplo de 32, así que len/4 es par y la división es exacta */
    a->dma_t1 = t0 + (OSTime)((u64)(a->dma_len / 4) * a->dma_medios / 2);
    a->dma_n++;
    /* RKO (23/11/26 21:35) — T8.24 (D): el host ve el bloque que empieza a sonar (os/ai.h; NULL salvo con la salida de sonido abierta) */
    if (gos_ai_dma_gancho) gos_ai_dma_gancho(0x80000000u | a->dma_addr, a->dma_len, t0, a->dma_medios);
    return 1;
}

static void dma_armar(AiRegs* a, OSTime fire) {
    int e = OSDisableInterrupts();   /* RKO (14/11/26 09:44) — T8.1 (R): como en ais_armar, sin rehabilitar entre cancelar y armar */

    OSCancelAlarm(&a->dma_alarm);
    OSCreateAlarm(&a->dma_alarm);
    OSSetAlarm(&a->dma_alarm, fire - OSGetTime(), dma_alarma);
    OSRestoreInterrupts(e);
}

/* paso de parado (o esperando longitud) a activo: copia y la interrupción llega con la latencia */
static void dma_arrancar(AiRegs* a) {
    OSTime now = OSGetTime();

    if (!dma_copiar(a, now)) {   /* Dolphin también avisa al arrancar aunque la longitud sea 0 */
        a->dma_estado = DMA_ESPERA;
        dma_armar(a, now + AI_DMA_IRQ_LATENCIA);
        return;
    }
    a->dma_estado = DMA_ARRANQUE;
    dma_armar(a, now + AI_DMA_IRQ_LATENCIA);
}

static void dma_ctl_escribir(u16 val) {
    AiRegs* a = ai();
    u16 old = a->dma_ctl;

    a->dma_ctl = val;
    if (!(old & 0x8000u) && (val & 0x8000u)) {
        dma_arrancar(a);
    } else if ((old & 0x8000u) && !(val & 0x8000u)) {
        a->dma_estado = DMA_PARADA;   /* RKO (14/11/26 09:44) — T8.1 (R): antes de cancelar (su OSRestoreInterrupts puede disparar alarmas) */
        OSCancelAlarm(&a->dma_alarm);
    } else if ((val & 0x8000u) && a->dma_estado == DMA_ESPERA && (val & 0x7FFFu) && a->dma_alarm.handler == 0) {
        dma_arrancar(a);   /* esperaba longitud y ya la tiene */
    }
}

void AIInitDMA(u32 start_addr, u32 length) {
    AiRegs* a = ai();
    int e;

    if (!gos_sonido()) return;   /* era stub */
    e = OSDisableInterrupts();
    a->dma_hi = (u16)((a->dma_hi & 0xFC00u) | (start_addr >> 16));
    a->dma_lo = (u16)((a->dma_lo & 0x001Fu) | (start_addr & 0xFFFFu));
    dma_ctl_escribir((u16)((a->dma_ctl & 0x8000u) | ((length >> 5) & 0xFFFFu)));
    OSRestoreInterrupts(e);
}

void AIStartDMA(void) {
    if (!gos_sonido()) return;   /* era stub */
    dma_ctl_escribir(ai()->dma_ctl | 0x8000u);
}

void AIStopDMA(void) {
    if (!gos_sonido()) return;
    dma_ctl_escribir(ai()->dma_ctl & ~0x8000u);
}

BOOL AIGetDMAEnableFlag(void) { return gos_sonido() ? (ai()->dma_ctl >> 15) & 1 : 0; }

u32 AIGetDMAStartAddr(void) {
    if (!gos_sonido()) return 0;
    return (((u32)ai()->dma_hi << 16) & 0x03FF0000u) | (ai()->dma_lo & 0xFFE0u);
}

u32 AIGetDMALength(void) { return gos_sonido() ? (u32)(ai()->dma_ctl & 0x7FFFu) << 5 : 0; }

/* bloques de 32 B que le quedan al bloque en curso (redondeo arriba), × 32 */
u32 AIGetDMABytesLeft(void) {
    AiRegs* a = ai();
    OSTime left, per;

    if (!gos_sonido() || (a->dma_estado != DMA_ARRANQUE && a->dma_estado != DMA_BLOQUE)) return 0;
    left = a->dma_t1 - OSGetTime();
    if (left <= 0) return 0;
    per = (OSTime)a->dma_medios * 4;   /* 8 muestras × medios / 2 */
    return (u32)((left + per - 1) / per) << 5;
}

/* manejador de la alarma del DMA: la interrupción AID (arranque o fin de bloque) */
static void dma_alarma(OSAlarm* alarm, void* context) {
    AiRegs* a = ai();

    (void)alarm, (void)context;
    switch (a->dma_estado) {
    case DMA_ARRANQUE:
        a->dma_estado = DMA_BLOQUE;
        dma_armar(a, a->dma_t1);
        break;
    case DMA_BLOQUE:
        if (!dma_copiar(a, a->dma_t1)) return;   /* longitud 0: espera, sin interrupción */
        a->dma_estado = DMA_BLOQUE;
        dma_armar(a, a->dma_t1);
        break;
    case DMA_ESPERA:   /* la de arranque con longitud 0: si ya la hay, copia ahora; si no, avisa y espera */
        /* RKO (14/11/26 09:44) — T8.1 (R): a la hora de la alarma, no a la de su manejador (que llega tarde con busy ticks) */
        if (dma_copiar(a, alarm->fire)) {
            a->dma_estado = DMA_BLOQUE;
            dma_armar(a, a->dma_t1);
        }
        break;
    default:
        return;
    }
    { /* RKO (18/11/26 20:35) — T8.9 (C): como una interrupción de la consola, el manejador corre con las interrupciones cerradas y al volver
       * quedan como estaban (salCallback de MusyX las abre y las cierra: sin esto, el hilo interrumpido seguía con ellas cerradas). Solo con
       * la AI DMA en marcha, que solo arranca MusyX con el sonido encendido */
        int e = OSDisableInterrupts();
        guest___AIDHandler_80176C38(5, NULL);
        OSRestoreInterrupts(e);
    }
}

/* local del DOL (0x80176C38). El DSPCR (0xCC00500A: borrar AIDINT) no se modela */
void guest___AIDHandler_80176C38(s16 interrupt, void* context) {
    u32 cb = __AID_Callback;

    (void)interrupt, (void)context;
    if (!gos_sonido()) return;
    if (cb != 0 && __AID_Active == 0) {
        __AID_Active = 1;
        if (__CallbackStack != 0) guest___AICallbackStackSwitch_80176CE4(cb);
        else GFNCALL(AIDCallback, cb)();
        __AID_Active = 0;
    }
}

/* local del DOL (0x80176CE4): en la consola cambia r1 a __CallbackStack (y guarda el viejo en __OldStack); el port corre en
 * corrutinas con su propia pila, así que llama al callback sin más y __OldStack no se toca */
void guest___AICallbackStackSwitch_80176CE4(u32 cb) { GFNCALL(AIDCallback, cb)(); }

/* manejador de la alarma del stream: la interrupción AIINT */
static void ais_alarma(OSAlarm* alarm, void* context) {
    AiRegs* a = ai();

    (void)alarm, (void)context;
    a->aicr |= AICR_AIINT;   /* GenerateAudioInterrupt */
    guest___AISHandler_80176BBC(8, NULL);
}

/* local del DOL (0x80176BBC): borra AIINT y llama al callback con AISCNT */
void guest___AISHandler_80176BBC(s16 interrupt, void* context) {
    u32 cb = __AIS_Callback;

    (void)interrupt, (void)context;
    if (!gos_sonido()) return;
    aicr_escribir(ai()->aicr | AICR_AIINT);
    traza_aiint(ais_cuenta(ai()));   /* RKO (14/11/26 15:14) — T8.2 (A): herramienta; sin SCON4_DTK_TRAZA no hace nada */
    if (cb != 0) gos_sontraza("AI", 1, ais_cuenta(ai()), 0, 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    if (cb != 0) GFNCALL(AISCallback, cb)(ais_cuenta(ai()));
}

void AIInit(void* stack) {
    u32 r9;

    if (!gos_sonido()) return;   /* era stub: nada escrito */
    if (__AI_init_flag == 1) return;
    OSRegisterVersion(DP(const char, guest___AIVersion.v));
    /* OSNanosecondsToTicks(n) = n · (reloj del bus / 4 / 125000) / 8000, con el reloj de 0x800000F8 como el asm */
    r9 = (DP(gu32, 0x800000F8u)->v >> 2) / 125000u;
    bound_32KHz_80277698.v = (s64)(r9 * 31524u / 8000u);
    bound_48KHz_802776A0.v = (s64)(r9 * 42024u / 8000u);
    min_wait_802776A8.v = (s64)(r9 * 42000u / 8000u);
    max_wait_802776B0.v = (s64)(r9 * 63000u / 8000u);
    buffer_802776B8.v = (s64)(r9 * 3000u / 8000u);
    AIResetStreamSampleCount();   /* el asm escribe el AICR antes que los volúmenes y el disparo */
    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);
    AISetStreamTrigger(0);
    guest___AI_set_stream_sample_rate_80176914(AI_SAMPLERATE_48KHZ);
    AISetDSPSampleRate(AI_SAMPLERATE_32KHZ);
    __AIS_Callback = 0;
    __AID_Callback = 0;
    __CallbackStack = GA_RAW(stack);
    /* __OSSetInterruptHandler(5/8) y __OSUnmaskInterrupts: el port entrega las interrupciones con sus alarmas */
    __AI_init_flag = 1;
}

void gos_ai_dma(GosAiDma* out) {
    AiRegs* a = ai();

    out->activa = gos_sonido() && (a->dma_estado == DMA_ARRANQUE || a->dma_estado == DMA_BLOQUE);
    out->addr = out->activa ? 0x80000000u | a->dma_addr : 0;
    out->len = out->activa ? a->dma_len : 0;
    out->n = a->dma_n;
    out->t0 = a->dma_t0;
    out->t1 = a->dma_t1;
    out->medios = a->dma_medios;
}

static void ai_reset(void) {
    AiRegs* a = ai();
    u32 i;

    for (i = 0; i < sizeof(AiRegs); i++) ((u8*)a)[i] = 0;
}

/* --------------------------------------------------------- DVD-stream ---- */
/* RKO (14/11/26 15:14) — T8.2 (A): la unidad del DVD-stream en tiempo virtual con el sonido ENCENDIDO (ADR 007, decisión 10).
 * Semántica de la unidad según Dolphin (Source/Core/Core/HW/DVD/DVDInterface.cpp: ExecuteCommand AudioStream/RequestAudioStatus,
 * AdvanceDTK y DTKStreamingCallback; GPL-2.0-or-later: solo referencia, no se copia código) y del SDK (tp libs/dolphin/src/dvd/dvd.c,
 * CC0: stateBusy y cbForStateBusy). La cola de órdenes y su latencia (un campo de VI por orden) son las de T5.40; lo que cambia con
 * el sonido encendido es lo que hace y responde cada orden al terminar:
 *   E1 00 (preparar, DVDPrepareStream*): con «parar al final» puesto, se ignora (Dolphin; el SDK devuelve 0); si no, la pista pasa
 *       a ser la SIGUIENTE y, si no hay stream, también la EN CURSO desde su principio y empieza el stream. Antes, el SDK con
 *       AutoFinishing pregunta E2 00: si hay stream, la orden se ignora (estado 9, resultado -2), como en T5.40.
 *   E1 00 con 0, 0 (DVDStopStreamAtEnd): «parar al final» (aunque no haya stream, como Dolphin) y AutoFinishing = 1.
 *   E1 01 (DVDCancelStream): sin stream y sin «parar al final»; la pista y la posición se quedan.
 *   E2 00 («¿suena?», DVDGetStreamErrorStatus) → 1 mientras haya stream (también en pausa: es m_stream); 0 desde el final con
 *       «parar al final» o desde la cancelación.
 *   E2 01 (DVDGetStreamPlayAddr) → la posición en BYTES alineada a 32 KiB: la unidad da (posición & ~0x7FFF) >> 2 y cbForStateBusy
 *       la multiplica por 4 (es lo que guarda el DTK en lbl_80277294). Antes del primer E1, 0.
 * Avance: el ADP de la unidad son bloques de 32 B con 28 muestras estéreo, a la frecuencia del AI-stream (AISFR: 48 043 o 32 029 Hz,
 * en medios ticks, como la cuenta de la AI) y SOLO con la AI en marcha (PSTAT; DTKStreamingCallback: m_stream && IsPlaying): en la
 * pausa del DTK (y en «preparar en pausa») la posición no avanza. posición = inicio + 32 · floor(muestras / 28). El reloj es el de la
 * AI: muestras con PSTAT desde gos_init, rebasado a las mismas horas que la cuenta de la AI (cambio de PSTAT o AISFR, SCRESET); se
 * pierde la misma fracción de muestra que pierde la AI, así que la interrupción de cada segundo y la pista no derivan entre sí.
 * Final: cuando la pista en curso ha reproducido sus longitud/32 · 28 muestras (la hora exacta: t0 + ceil(muestras · medios / 2)), la
 * siguiente pasa a ser la en curso desde su principio; con «parar al final», se borra y el stream se acaba (posición = principio
 * de esa pista); sin él, sigue sin hueco con la siguiente (la misma si no hubo otro E1: la unidad da vueltas). El DTK siempre pide
 * «parar al final» tras preparar, así que en el juego cada pista acaba, el DTK lo ve en su consulta de cada segundo (E2 01 → E2 00 =
 * 0 → lbl_80277284 = 1) y en la siguiente interrupción (≈ 1 s después) pasa a la siguiente, para o re-prepara: el hueco entre el
 * final y la orden de preparar es de 1-2 s de la cuenta de la AI más las órdenes de un campo.
 * Diferencia con Dolphin: allí la posición avanza al LEER cada trozo (hasta 6 bloques = 168 muestras, ≈ 3,5 ms, por delante del
 * sonido); aquí un bloque cuenta cuando se ha reproducido entero y el final es la última muestra. Pista de longitud < 32: acaba al
 * empezar (con «parar al final») o se queda quieta al principio (sin él; Dolphin daría vueltas sin fin).
 * Pereza: nada de alarmas nuevas. El estado se pone al día (dvds_aplicar) al terminar cada orden y al rebasar el reloj; es
 * determinista y no depende de cuántas veces se ponga al día (aplicar n y m muestras = aplicar n + m). La hora de evaluación es la
 * del manejador (OSGetTime(); con busy ticks, la del manejador que llega tarde, como en T8.1). gos_dvd_stream() lo calcula sobre una
 * copia sin escribir nada. Estado: DvdStream (GOS_STATE + 0x400); StreamShim sigue con la cola y AutoFinishing. */
static DvdStream* dvds(void) { return DP(DvdStream, DVDS_STATE); }

static u32 medios_de(u32 aicr) { return (aicr & AICR_AISFR) ? AI_MEDIOS_TICKS_48K : AI_MEDIOS_TICKS_32K; }

/* muestras del reloj ahora, con el AICR del tramo en curso */
static u64 dvds_total(const DvdStream* d, u32 aicr) {
    if (!(aicr & AICR_PSTAT)) return d->base;
    return d->base + (u64)(OSGetTime() - d->t0) * 2u / medios_de(aicr);
}

/* hora a la que el reloj llega a la muestra x (x ≥ base) en el tramo en curso */
static OSTime dvds_hora(const DvdStream* d, u32 aicr, u64 x) {
    return d->t0 + (OSTime)(((x - d->base) * medios_de(aicr) + 1) / 2);
}

static u64 dvds_muestras_pista(u32 len) { return (u64)(len / 32u) * 28u; }

static u32 dvds_posicion(const DvdStream* d) { return d->cur_inicio + 32u * (d->muestras / 28u); }

/* ---- la traza (herramienta): SCON4_DTK_TRAZA=FICHERO ---- */
#define TRAZA_FRAME 0x80223460u /* GameState+0x34: frames lógicos (1.ª columna de SCON4_PAD_LOG) */
static FILE* traza;
static int traza_leida;

static FILE* traza_fichero(void) {
    const char* ruta;

    if (traza_leida) return traza;
    traza_leida = 1;
    ruta = getenv("SCON4_DTK_TRAZA");
    if (ruta == NULL || ruta[0] == 0) return NULL;
    traza = fopen(ruta, "w");
    if (traza == NULL) {
        fprintf(stderr, "SCON4_DTK_TRAZA: no se puede escribir %s\n", ruta);
        return NULL;
    }
    fprintf(traza, "# SCON4_DTK_TRAZA: hora virtual (ticks de 40,5 MHz y segundos), frame lógico, evento, resultado, posición, detalle\n"
                   "# sonido=%d\n", gos_sonido());
    return traza;
}

static void traza_linea(OSTime t, const char* ev, s32 res, u32 pos, const char* fmt, ...) __attribute__((format(printf, 5, 6)));
static void traza_linea(OSTime t, const char* ev, s32 res, u32 pos, const char* fmt, ...) {
    FILE* f = traza_fichero();
    va_list ap;

    if (f == NULL) return;
    fprintf(f, "%lld\t%lld.%06lld\t%u\t%s\t%d\t0x%08X\t", (long long)t, (long long)(t / OS_TIMER_CLOCK),
            (long long)((t % OS_TIMER_CLOCK) * 1000000 / OS_TIMER_CLOCK), (unsigned)DP(gu32, TRAZA_FRAME)->v, ev, (int)res,
            (unsigned)pos);
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fputc('\n', f);
    fflush(f);
}

static void traza_aiint(u32 cuenta) {
    GosDvdStream g;

    if (traza_fichero() == NULL) return;
    gos_dvd_stream(&g);   /* la posición de ahora, sobre una copia (la traza no cambia el estado) */
    traza_linea(OSGetTime(), "AIINT", (s32)cuenta, g.posicion, "disparo=%u suena=%u", (unsigned)ai()->aiit, (unsigned)g.activo);
}

/* RKO (22/11/26 20:13) — T8.18 (B): la traza SV1 (os/sontraza.h): SCON4_SONIDO_TRAZA=FICHERO. Solo escribe en el fichero. */
static FILE* sontraza;
static int sontraza_leida;

int gos_sontraza_activa(void) {
    const char* ruta;

    if (sontraza_leida) return sontraza != NULL;
    sontraza_leida = 1;
    ruta = getenv("SCON4_SONIDO_TRAZA");
    if (ruta == NULL || ruta[0] == 0) return 0;
    sontraza = fopen(ruta, "w");
    if (sontraza != NULL) setvbuf(sontraza, NULL, _IOLBF, 0);   /* línea a línea: sirve aunque el juego caiga */
    if (sontraza == NULL) fprintf(stderr, "SCON4_SONIDO_TRAZA: no se puede escribir %s\n", ruta);
    return sontraza != NULL;
}

void gos_sontraza(const char* ev, int n, u32 a, u32 b, u32 c, u32 d) {
    if (!gos_sontraza_activa()) return;
    fprintf(sontraza, "SV1 %s %u %08x %08x %08x", ev, (unsigned)DP(gu32, TRAZA_FRAME)->v, (unsigned)(u32)synthRealTime.v,
            (unsigned)(u32)OSGetTime(), (unsigned)a);
    if (n > 1) fprintf(sontraza, " %08x", (unsigned)b);
    if (n > 2) fprintf(sontraza, " %08x", (unsigned)c);
    if (n > 3) fprintf(sontraza, " %08x", (unsigned)d);
    fputc('\n', sontraza);
}

/* aplica a la pista las muestras del reloj hasta 'total' (AdvanceDTK de Dolphin, por muestras); 'trazar' = 0 para las copias */
static void dvds_aplicar(DvdStream* d, u64 total, u32 aicr, int trazar) {
    u64 n = total - d->hecho, pista, falta, k;

    d->hecho = total;
    while (d->activo && n > 0) {
        pista = dvds_muestras_pista(d->cur_long);
        /* RKO (14/11/26 16:27) — T8.2 (R): pista vacía (longitud < 32) sin «parar al final» y la siguiente también vacía: quieta, como
         * dice la cabecera. Sin esto, cada puesta al día con n > 0 contaba otro final (fines, t_fin y una línea FIN de traza): el
         * resultado dependía de cuántas veces se pusiera al día (con una siguiente no vacía sí acaba y pasa a ella, como antes) */
        if (pista == 0 && !d->parar && dvds_muestras_pista(d->sig_long) == 0) return;
        falta = pista - d->muestras;
        if (n < falta) {
            d->muestras += (u32)n;
            return;
        }
        n -= falta;
        /* final de la pista en curso, en la muestra total - n */
        d->fines++;
        d->t_fin = dvds_hora(d, aicr, total - n);
        d->cur_inicio = d->sig_inicio;
        d->cur_long = d->sig_long;
        d->muestras = 0;
        if (d->parar) {
            d->parar = 0;
            d->activo = 0;
        }
        if (trazar)
            traza_linea(d->t_fin, "FIN", d->activo, dvds_posicion(d), "%s; visto a %lld", d->activo ? "sigue" : "parada",
                        (long long)OSGetTime());
        pista = dvds_muestras_pista(d->cur_long);
        if (!d->activo) return;
        if (pista == 0) return;   /* pista vacía sin «parar al final»: quieta al principio */
        if (n >= pista) {         /* vueltas enteras de la misma pista de una vez */
            k = n / pista;
            n -= k * pista;
            d->fines += (u32)k;
            d->t_fin = dvds_hora(d, aicr, total - n);
            if (trazar) traza_linea(d->t_fin, "FIN", 1, dvds_posicion(d), "vueltas=%llu", (unsigned long long)k);
        }
    }
}

/* pone al día el estado de la simulación (solo encendido) */
static void dvds_al_dia(void) {
    DvdStream* d = dvds();

    dvds_aplicar(d, dvds_total(d, ai()->aicr), ai()->aicr, 1);
}

/* la AI va a rebasar su cuenta: el reloj del stream también, con el AICR de antes */
static void dvds_rebasar(u32 aicr_viejo) {
    DvdStream* d = dvds();
    u64 t = dvds_total(d, aicr_viejo);

    dvds_aplicar(d, t, aicr_viejo, 1);
    d->base = t;
    d->t0 = OSGetTime();
}

/* E1 00 de la unidad (offset ya en bytes; la unidad recibe offset >> 2) */
static void dvds_e1(DvdStream* d, u32 offset, u32 length) {
    offset &= ~3u;
    if (offset == 0 && length == 0) {
        d->parar = 1;
        return;
    }
    if (d->parar) return;
    d->sig_inicio = offset;
    d->sig_long = length;
    if (!d->activo) {
        d->cur_inicio = offset;
        d->cur_long = length;
        d->muestras = 0;
        d->activo = 1;
    }
}

void gos_dvd_stream(GosDvdStream* out) {
    DvdStream c;
    u32 aicr = ai()->aicr;
    u64 total;

    memset(out, 0, sizeof(*out));
    if (!gos_sonido()) return;
    c = *dvds();
    total = dvds_total(&c, aicr);
    dvds_aplicar(&c, total, aicr, 0);
    out->activo = c.activo;
    out->corriendo = c.activo && (aicr & AICR_PSTAT);
    out->parar_al_final = c.parar;
    out->inicio = c.cur_inicio;
    out->longitud = c.cur_long;
    out->sig_inicio = c.sig_inicio;
    out->sig_longitud = c.sig_long;
    out->muestras = c.muestras;
    out->posicion = dvds_posicion(&c);
    out->fines = c.fines;
    out->t_fin = c.t_fin;
    out->medios = medios_de(aicr);
    out->t_fin_prevista = out->corriendo ? dvds_hora(&c, aicr, total + (dvds_muestras_pista(c.cur_long) - c.muestras)) : 0;
}

static StreamShim* shim(void) { return DP(StreamShim, STREAM_STATE); }

static void stream_done(OSAlarm* alarm, void* context);

static void stream_reset(StreamShim* s) {
    s->first = s->last = 0;
    s->busy = s->prepared = s->stopAtEnd = s->autoFinishing = 0;
    s->start = s->length = 0;
    s->stamp = 0;
}

/* RKO (22/11/26 20:18) — T8.18 (B), PARCHE (no aplicado al árbol: cambia la simulación encendida y obliga a regenerar build/ref_sonido):
 * con el sonido ENCENDIDO cada orden del DVD-stream tarda lo que en Dolphin, MINIMUM_COMMAND_LATENCY_US = 300 µs por orden de la unidad
 * (Source/Core/Core/HW/DVD/DVDInterface.cpp, ExecuteCommand: las órdenes inmediatas E1/E2 acaban con ScheduleEvent de esa latencia;
 * solo leído, GPL), = 12 150 ticks de 40,5 MHz; y «preparar» con AutoFinishing son DOS órdenes de la unidad, como en el SDK (stateBusy
 * / cbForStateBusy de dvd.c: primero E2 00 con currTransferSize = 0 y, si no suena, el E1 con currTransferSize = 1). Apagado, un campo
 * de VI por orden como desde T5.40 (el lockstep apagado no cambia). */
#define DVDS_LATENCIA_ENC 12150 /* 300 µs × 40,5 MHz */

/* la orden de cabeza pasa a ejecutarse: termina dentro de un campo (apagado) o en 300 µs (encendido) */
static void stream_arm(StreamShim* s) {
    DVDCommandBlock* b = DP(DVDCommandBlock, s->first);

    b->state = DVD_STATE_BUSY;
    s->busy = 1;
    s->stamp = OSGetTime();
    if (gos_sonido() && b->command == DVD_COMMAND_INITSTREAM)
        b->currTransferSize = s->autoFinishing ? 0 : 1;   /* stateBusy: 0 = antes pregunta E2 00; 1 = el E1 directamente */
    OSCreateAlarm(&s->alarm);
    OSSetAlarm(&s->alarm, gos_sonido() ? DVDS_LATENCIA_ENC : VI_FIELD_TICKS, stream_done);
}

static BOOL stream_issue(DVDCommandBlock* block, u32 command, DVDCBCallback callback) {
    StreamShim* s = shim();
    int e;

    block->command = command;
    block->callback = GFNU(callback);
    e = OSDisableInterrupts();
    block->state = DVD_STATE_WAITING;
    block->next = 0;
    block->prev = s->last;
    if (s->last) DP(DVDCommandBlock, s->last)->next = GADDR(block);
    else s->first = GADDR(block);
    s->last = GADDR(block);
    if (!s->busy) stream_arm(s);
    OSRestoreInterrupts(e);
    return TRUE;
}

/* RKO (14/11/26 15:14) — T8.2 (A): una línea de traza por orden al terminar (herramienta; sin SCON4_DTK_TRAZA, nada) */
static void traza_orden(const DVDCommandBlock* b, s32 result, u32 pos) {
    static const char* const nombre[] = {"E1-preparar", "E1-cancelar", "E1-parar-al-final", "E2-suena", "E2-posicion"};
    const char* ev = (b->command >= 6 && b->command <= 10) ? nombre[b->command - 6] : "?";

    if (traza_fichero() == NULL) return;
    if (b->command == DVD_COMMAND_INITSTREAM)
        traza_linea(OSGetTime(), ev, result, pos, "inicio=0x%08X longitud=0x%X%s", (unsigned)b->offset, (unsigned)b->length,
                    result == DVD_RESULT_IGNORED ? " ignorada" : "");
    else
        traza_linea(OSGetTime(), ev, result, pos, "-");
}

/* con el sonido encendido: la orden b en la unidad virtual (cabecera de la sección) */
static void stream_done_encendido(StreamShim* s, DVDCommandBlock* b, s32* result, s32* state) {
    DvdStream* d = dvds();

    dvds_al_dia();
    switch (b->command) {
    case DVD_COMMAND_INITSTREAM:
        if (s->autoFinishing && d->activo) {   /* el E2 00 previo del SDK dice que suena: se ignora */
            *state = DVD_STATE_IGNORED;
            *result = DVD_RESULT_IGNORED;
            break;
        }
        s->autoFinishing = 0;
        dvds_e1(d, b->offset, b->length);
        break;
    case DVD_COMMAND_CANCELSTREAM:   /* E1 01 */
        d->parar = 0;
        d->activo = 0;
        break;
    case DVD_COMMAND_STOP_STREAM_AT_END:   /* E1 00 con 0, 0 */
        s->autoFinishing = 1;
        dvds_e1(d, 0, 0);
        break;
    case DVD_COMMAND_REQUEST_AUDIO_ERROR:   /* E2 00 */
        *result = d->activo ? 1 : 0;
        break;
    case DVD_COMMAND_REQUEST_PLAY_ADDR:   /* E2 01: ((posición & ~0x7FFF) >> 2) · 4 */
        *result = (s32)(dvds_posicion(d) & ~0x7FFFu);
        break;
    }
    traza_orden(b, *result, dvds_posicion(d));
}

/* manejador de la alarma: termina la orden de cabeza, llama a su callback y arranca la siguiente */
static void stream_done(OSAlarm* alarm, void* context) {
    StreamShim* s = shim();
    DVDCommandBlock* b = DP(DVDCommandBlock, s->first);
    s32 result = 0;
    s32 state = DVD_STATE_END;

    (void)alarm, (void)context;
    if (b == NULL) {
        s->busy = 0;
        return;
    }
    /* RKO (22/11/26 20:18) — T8.18 (B), PARCHE: la primera orden de «preparar» con AutoFinishing (E2 00). Si no suena, el SDK baja AutoFinishing
     * y manda el E1 (otros 300 µs, la misma orden sigue en cabeza); si suena, abajo se ignora como siempre (stream_done_encendido). */
    if (gos_sonido() && b->command == DVD_COMMAND_INITSTREAM && b->currTransferSize == 0) {
        dvds_al_dia();
        if (!dvds()->activo) {
            s->autoFinishing = 0;
            b->currTransferSize = 1;
            gos_sontraza("DF", 2, DVD_COMMAND_REQUEST_AUDIO_ERROR, 0, 0, 0);
            OSCreateAlarm(&s->alarm);
            OSSetAlarm(&s->alarm, DVDS_LATENCIA_ENC, stream_done);
            return;
        }
    }
    s->first = b->next;
    if (s->first) DP(DVDCommandBlock, s->first)->prev = 0;
    else s->last = 0;
    b->next = b->prev = 0;
    if (gos_sonido()) {   /* RKO (14/11/26 15:14) — T8.2 (A): la unidad en tiempo virtual (cabecera de la sección) */
        stream_done_encendido(s, b, &result, &state);
        goto fin;
    }
    switch (b->command) {
    case DVD_COMMAND_INITSTREAM:
        if (s->autoFinishing && s->prepared) {   /* AutoFinishing y el stream suena: se ignora */
            state = DVD_STATE_IGNORED;
            result = DVD_RESULT_IGNORED;
            break;
        }
        s->autoFinishing = 0;
        s->prepared = 1;
        s->start = b->offset;
        s->length = b->length;
        s->stopAtEnd = 0;
        break;
    case DVD_COMMAND_CANCELSTREAM:
        s->prepared = 0;
        s->stopAtEnd = 0;
        break;
    case DVD_COMMAND_STOP_STREAM_AT_END:
        s->autoFinishing = 1;
        s->stopAtEnd = s->prepared;
        break;
    case DVD_COMMAND_REQUEST_AUDIO_ERROR:
        result = s->prepared ? 1 : 0;
        break;
    case DVD_COMMAND_REQUEST_PLAY_ADDR:
        result = s->prepared ? (s32)s->start : 0;
        break;
    }
    traza_orden(b, result, s->prepared ? s->start : 0);
fin:
    b->state = state;
    gos_sontraza("DF", 2, b->command, (u32)result, 0, 0);   /* RKO (22/11/26 20:16) — T8.18 (B): traza SV1, solo del port: fin de la orden en la unidad (el DI de Dolphin) */
    if (b->callback && b->callback != GFNU(cbForPrepareStreamAsync)) gos_sontraza("DC", 2, b->callback, (u32)result, 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    if (b->callback) GFNCALL(DVDCBCallback, b->callback)(result, (void*)b);
    /* el callback puede haber encolado otra orden (busy sigue a 1 hasta aquí) */
    if (s->first) stream_arm(s);
    else s->busy = 0;
}

BOOL DVDPrepareStreamAbsAsync(void* block, u32 length, u32 offset, DVDCBCallback callback) {
    DVDCommandBlock* b = (DVDCommandBlock*)block;

    b->length = length;
    b->offset = offset;
    return stream_issue(b, DVD_COMMAND_INITSTREAM, callback);
}

BOOL DVDCancelStreamAsync(void* block, DVDCBCallback callback) {
    gos_sontraza("DX", 2, GADDR(block), GFNU(callback), 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    return stream_issue((DVDCommandBlock*)block, DVD_COMMAND_CANCELSTREAM, callback);
}

BOOL DVDStopStreamAtEndAsync(void* block, DVDCBCallback callback) {
    gos_sontraza("DE", 2, GADDR(block), GFNU(callback), 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    return stream_issue((DVDCommandBlock*)block, DVD_COMMAND_STOP_STREAM_AT_END, callback);
}

BOOL DVDGetStreamErrorStatusAsync(void* block, DVDCBCallback callback) {
    gos_sontraza("DS", 2, GADDR(block), GFNU(callback), 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    return stream_issue((DVDCommandBlock*)block, DVD_COMMAND_REQUEST_AUDIO_ERROR, callback);
}

BOOL DVDGetStreamPlayAddrAsync(void* block, DVDCBCallback callback) {
    gos_sontraza("DA", 2, GADDR(block), GFNU(callback), 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    return stream_issue((DVDCommandBlock*)block, DVD_COMMAND_REQUEST_PLAY_ADDR, callback);
}

/* dvdfs.c: fin de la preparación → callback del fichero (fi->callback) con (resultado, fi) */
void cbForPrepareStreamAsync(s32 result, void* block) {
    DVDFileInfo* fi = block;
    if (fi->callback) gos_sontraza("DC", 2, fi->callback, (u32)result, 0, 0);   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    if (fi->callback) GFNCALL(DVDCallback, fi->callback)(result, fi);
}

/* Como OSPanic en el SDK de release (detiene la consola): inicio y longitud múltiplos de 32 KiB y dentro del fichero */
static void stream_panic(int line, const char* msg, u32 a, u32 b) {
    fprintf(stderr, "dvdfs.c:%d: DVDPrepareStreamAsync(): ", line);
    fprintf(stderr, msg, a, b);
    fputc('\n', stderr);
    abort();
}

BOOL DVDPrepareStreamAsync(DVDFileInfo* fileInfo, u32 length, u32 offset, DVDCallback callback) {
    gos_sontraza("DP", 4, GADDR(fileInfo), length, offset, GFNU(callback));   /* RKO (22/11/26 20:13) — T8.18 (B): traza SV1 */
    if ((fileInfo->startAddr + offset) & 0x7FFF)
        stream_panic(1211, "Specified start address (filestart(0x%x) + offset(0x%x)) is not 32KB aligned",
                     fileInfo->startAddr, offset);
    if (length == 0) length = fileInfo->length - offset;
    if (length & 0x7FFF) stream_panic(1221, "Specified length (0x%x) is not a multiple of 32768(32*1024)", length, 0);
    if (offset > fileInfo->length || offset + length > fileInfo->length)
        stream_panic(1229, "The area specified (offset(0x%x), length(0x%x)) is out of the file", offset, length);
    fileInfo->callback = GFNU(callback);
    return DVDPrepareStreamAbsAsync(fileInfo->cb, length, fileInfo->startAddr + offset, cbForPrepareStreamAsync);
}

/* Registros de AI a cero (el AICR de la consola al encender; Dolphin: m_control = 0) y cola de DVD-stream vacía. Lo llama gos_init
 * (como gos_vi_reset): las OSAlarm pendientes se pierden con OSInitAlarm. No toca las variables del SDK en el DOL.
 * RKO (14/11/26 08:57) — T8.1 (A): el estado de AI ya no está en estáticas del host sino en AiRegs (GOS_STATE + 0x260). */
void gos_ai_reset(void) {
    ai_reset();
    stream_reset(shim());
    if (gos_sonido()) memset(dvds(), 0, sizeof(DvdStream));   /* RKO (14/11/26 15:14) — T8.2 (A): apagado no se toca */
}
