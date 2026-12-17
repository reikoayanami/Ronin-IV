/* RKO (27/09/26 06:00) — T5.4: ARAM (16 MiB de memoria auxiliar de audio de la GameCube) y ARQ en el port.
 * La ARAM es un búfer del host (no es RAM de consola: el juego solo la toca por DMA). ARQPostRequest copia en el acto y
 * llama al callback (en la consola la copia es asíncrona; el juego de GNT4 espera activamente a que termine, así que
 * hacerla síncrona no cambia su comportamiento). DCFlushRange/DCInvalidateRange: sin efecto (no hay cachés que emular).
 *
 * RKO (14/11/26 08:55) — T8.1 (B): AR y ARQ del SDK FIELES con el sonido encendido (ADR 007, decisión técnica 11; contrato del
 * interruptor en os/sonido.h). C del port desde zeldaret/tp libs/dolphin/src/ar/{ar,arq}.c (CC0), comprobado frente al asm del DOL
 * (build/G4NJDA/asm/dolphin/ar/{ar,arq}.s; mismas direcciones en SG4JDA): ARRegisterDMACallback, ARStartDMA, ARAlloc, ARInit,
 * ARGetBaseAddress, ARGetSize, __ARHandler, __ARChecksize, __ARQServiceQueueLo, __ARQCallbackHack, __ARQInterruptServiceRoutine,
 * ARQInit y ARQPostRequest (el DOL no trae ARFree, ARCheckInit, ARReset, ARClear ni ARQRemove*: no se escriben). El estado vive
 * donde en la consola: las variables __AR_* y __ARQ* de .sbss (0x802776C0-0x80277707, por dolvars.h), la tabla de longitudes de
 * ARAlloc que pasa el juego a ARInit (lbl_80241A78 + 0x430) y los ARQRequest del que pide la copia (big-endian).
 *
 * APAGADO (gos_sonido() == 0, lo de antes de T8.1, byte a byte): ARInit, ARQInit, ARAlloc, ARGetBaseAddress, ARGetSize,
 * ARRegisterDMACallback y ARStartDMA devuelven 0 y no escriben nada (como sus stubs UNIMPL en tolerante, salvo el aviso
 * «UNIMPL» de la primera llamada, que ya no sale); ARQPostRequest copia en el acto y llama al callback sin escribir el ARQRequest
 * ni la cola. Ninguna llamada a OSDisableInterrupts/OSRestoreInterrupts (con gos_set_busy_ticks, cada rehabilitación avanza el
 * tiempo virtual). Consecuencia que se conserva: la zona de la FDB de SLIB (lbl_8027701C) empieza en 0 de la ARAM.
 *
 * ENCENDIDO (como la consola):
 *  - ARInit(lbl_80241A78 + 0x430, 8) = 0x4000 y ARAlloc(0x600000) = 0x4000 (MusyX, sndInit), ARAlloc(0x100000) = 0x604000 (la FDB
 *    de SLIB: lbl_8027701C = 0x604000, lbl_80277018 = 0x9FC000) y ARAlloc(0x600000) = 0x704000 (AudioInit; MusyX no la usa: su
 *    aramInit coloca las muestras desde ARGetBaseAddress() = 0x4000). Es una pila desde 0x4000 (los 16 KiB de abajo los reserva el
 *    SDK); la longitud de cada bloque se anota en la tabla del juego y __AR_FreeBlocks baja de 8 a 5.
 *  - __ARChecksize: el resultado de su sondeo en una GameCube de serie (16 MiB internos, sin expansión): la escritura de prueba en
 *    0x1000000 (más allá de la ARAM) no se guarda y la lectura vuelve a 0 (Dolphin, Source/Core/Core/HW/DSP.cpp, GPL-2.0-or-later,
 *    solo como referencia: fuera de m_aram.size va al HSP, que sin dispositivo no guarda nada), así que __AR_InternalSize =
 *    __AR_Size = 0x1000000, __AR_ExpansionSize = 0 y *(u32*)0x800000D0 = 0x1000000 (el mismo valor que ya pone boot.c). No se
 *    hacen las copias de prueba (sus búferes están en la pila del SDK, que en el port es la del host).
 *  - No se modelan: los registros de la DSP (__DSPRegs: refresco, modo de la ARAM, estado del DMA), OSRegisterVersion, ni
 *    __OSSetInterruptHandler(6, __ARHandler) / __OSUnmaskInterrupts (el port no tiene tabla de interrupciones; tampoco vi.c ni ai.c
 *    la escriben): __ARHandler se llama directamente al acabar un DMA.
 *  - DMA de la ARAM SÍNCRONO (lo sigue siendo, ADR 007 / REGLAS de T8.1): ARStartDMA copia en el acto (la dirección de RAM con la
 *    máscara de 26 bits del registro, como el hardware; la longitud tal cual, sin redondear a 32, como antes) y deja la interrupción
 *    pendiente en GOS_STATE + 0x300 (ArDma). ARQPostRequest la entrega al salir, después de su OSRestoreInterrupts (en la consola
 *    la interrupción no puede llegar antes): con las interrupciones deshabilitadas llama a __ARHandler → __AR_Callback (la ISR de
 *    ARQ), que llama al callback del ARQRequest y arranca el siguiente bloque o petición; se repite mientras quede una pendiente.
 *    Así el estado de la cola (__ARQRequestPending*, __ARQCallback*) y los ARQRequest (longitud, origen y destino avanzados por
 *    bloques de __ARQChunkSize en la prioridad baja) quedan como en la consola al acabar la copia. Las OSDisableInterrupts/
 *    OSRestoreInterrupts del SDK se llaman como en el asm (con busy ticks avanzan el tiempo virtual: es lo que hace el resto del
 *    SDK del port y entra en las referencias «con sonido»).
 *  - Fuera de los 16 MiB: aborta (gos_aram_host), como antes; en la consola se reflejaría cada 64 MiB o iría al HSP, pero el juego
 *    nunca lo hace. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dolvars.h"
#include "game/sdk.h"
#include "guest/gmem.h"
#include "guestmem.h"
#include "os/dsp_cola.h"
#include "os/gos.h"
#include "os/sonido.h"

#define ARAM_SIZE 0x01000000u
static u8 aram[ARAM_SIZE];

u8* gos_aram_host(u32 addr) {
    if (addr >= ARAM_SIZE) {
        fprintf(stderr, "aram: dirección 0x%08X fuera de los 16 MiB\n", addr);
        abort();
    }
    return &aram[addr];
}

/* ------------------------------------------------------- estado en RAM de consola (T8.1) ---- */
#define V(n) (DV(gu32, n).v)
#define AR_Callback        V(guest___AR_Callback_802776C0)      /* dirección de consola (GFNU) */
#define AR_Size            V(guest___AR_Size_802776C4)
#define AR_InternalSize    V(guest___AR_InternalSize_802776C8)
#define AR_ExpansionSize   V(guest___AR_ExpansionSize_802776CC)
#define AR_StackPointer    V(guest___AR_StackPointer_802776D0)
#define AR_FreeBlocks      V(guest___AR_FreeBlocks_802776D4)
#define AR_BlockLength     V(guest___AR_BlockLength_802776D8)   /* dirección de consola: siguiente casilla de la tabla */
#define AR_init_flag       V(guest___AR_init_flag_802776DC)
#define ARQ_QueueHi        V(guest___ARQRequestQueueHi_802776E0)
#define ARQ_TailHi         V(guest___ARQRequestTailHi_802776E4)
#define ARQ_QueueLo        V(guest___ARQRequestQueueLo_802776E8)
#define ARQ_TailLo         V(guest___ARQRequestTailLo_802776EC)
#define ARQ_PendingHi      V(guest___ARQRequestPendingHi_802776F0)
#define ARQ_PendingLo      V(guest___ARQRequestPendingLo_802776F4)
#define ARQ_CallbackHi     V(guest___ARQCallbackHi_802776F8)
#define ARQ_CallbackLo     V(guest___ARQCallbackLo_802776FC)
#define ARQ_ChunkSize      V(guest___ARQChunkSize_80277700)
#define ARQ_init_flag      V(guest___ARQ_init_flag_80277704)

#define ARAM_BASE      0x4000u     /* ARGetBaseAddress: los 16 KiB de abajo son del SDK */
#define OS_ARAM_SIZE   0x800000D0u /* globales del SO: tamaño de la ARAM (lo escribe __ARChecksize por 0xC00000D0) */
#define ARQ_PRIORITY_LOW  0
#define ARQ_PRIORITY_HIGH 1

/* ARQRequest del SDK (dolphin/ar.h), en RAM de consola */
typedef struct DISC_STRUCT ARQRequestG {
    gmem_u32 next;     /* 0x00 */
    u32 owner;         /* 0x04 */
    u32 type;          /* 0x08 ARQ_TYPE_* */
    u32 priority;      /* 0x0C (ARQPostRequest no lo escribe) */
    u32 source;        /* 0x10 */
    u32 dest;          /* 0x14 */
    u32 length;        /* 0x18 */
    gmem_u32 callback; /* 0x1C dirección de consola (GFNU); __ARQCallbackHack si no hay */
} ARQRequestG;
GMEM_ASSERT_SIZE(ARQRequestG, 0x20);

/* DMA de la ARAM en curso (lo que en la consola son los registros de la DSP y su interrupción): GOS_STATE + 0x300 (reparto en
 * os/sonido.h: 0x300-0x37F para ARAM/ARQ). Solo con el sonido encendido. */
#define AR_DMA_STATE 0x81FF0300u
typedef struct DISC_STRUCT ArDma {
    u32 pendiente; /* 0x00 1 = DMA acabado y su interrupción aún sin entregar */
    u32 type;      /* 0x04 el último DMA (para depurar; nadie lo lee) */
    u32 mram;      /* 0x08 */
    u32 aram;      /* 0x0C */
    u32 length;    /* 0x10 */
} ArDma;
GMEM_ASSERT_SIZE(ArDma, 0x14);
static ArDma* ar_dma(void) { return DP(ArDma, AR_DMA_STATE); }

/* RKO (14/11/26 10:23) — T8.1 (orq, hallazgo 4 de R): gos_init lo reinicia, como gos_ai_reset con AiRegs (GOS_STATE, fuera de MEM1) */
void gos_aram_reset(void) { memset(ar_dma(), 0, sizeof(ArDma)); }

typedef void (*ARCallback)(void);

/* prototipos (los nombres reservados pasan por gnames.h a guest___…) */
ARCallback ARRegisterDMACallback(ARCallback callback);
void ARStartDMA(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length);
u32 ARAlloc(u32 length);
u32 ARInit(void* stack_index_addr, u32 num_entries);
u32 ARGetBaseAddress(void);
u32 ARGetSize(void);
void __ARHandler(s16 exception, void* context);
void __ARChecksize(void);
void __ARQServiceQueueLo(void);
void __ARQCallbackHack(u32 unused);
void __ARQInterruptServiceRoutine(void);
void ARQInit(void);

/* ---------------------------------------------------------------------------------- AR ---- */
ARCallback ARRegisterDMACallback(ARCallback callback) {
    u32 old_callback;
    int old;

    if (!gos_sonido()) return NULL;
    old_callback = AR_Callback;
    old = OSDisableInterrupts();
    AR_Callback = GFNU(callback);
    OSRestoreInterrupts(old);
    return (ARCallback)gfn_host_of(old_callback);
}

/* la copia del DMA, en el acto; la interrupción queda pendiente (la entrega ar_entregar) */
void ARStartDMA(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length) {
    ArDma* d;
    u8* m;
    int old;

    if (!gos_sonido()) return;
    old = OSDisableInterrupts();
    d = ar_dma();
    d->type = type, d->mram = mainmem_addr, d->aram = aram_addr, d->length = length;
    if (length != 0) {
        m = DP(u8, 0x80000000u | (mainmem_addr & 0x03FFFFFFu)); /* el registro de RAM tiene 26 bits (dirección física) */
        gos_aram_host(aram_addr + length - 1);
        if (type == ARQ_TYPE_MRAM_TO_ARAM) {
            memcpy(gos_aram_host(aram_addr), m, length);
            /* RKO (20/11/26 01:18) — T8.16 (C): la copia de la escritura al flujo del host (os/dsp_cola.h), para su propia ARAM: solo copia, nunca
             * espera; con el flujo cerrado (sin WAV ni SDL, o el sonido apagado) vuelve al instante. Es la única escritura en la ARAM con el
             * sonido encendido (ARQPostRequest llega aquí por arq_start; el camino apagado de ARQPostRequest no abre nunca el flujo) */
            gos_dsp_flujo_aram(aram_addr, m, length);
        } else {
            memcpy(m, gos_aram_host(aram_addr), length);
        }
    }
    d->pendiente = 1;
    OSRestoreInterrupts(old);
}

u32 ARAlloc(u32 length) {
    u32 tmp;
    int old;

    if (!gos_sonido()) return 0;
    old = OSDisableInterrupts();
    tmp = AR_StackPointer;
    AR_StackPointer = tmp + length;
    DP(gu32, AR_BlockLength)->v = length;
    AR_BlockLength = AR_BlockLength + 4;
    AR_FreeBlocks = AR_FreeBlocks - 1;
    OSRestoreInterrupts(old);
    return tmp;
}

u32 ARInit(void* stack_index_addr, u32 num_entries) {
    int old;

    if (!gos_sonido()) return 0;
    if (AR_init_flag == 1) return ARAM_BASE;
    /* OSRegisterVersion(__ARVersion): no se modela (en la consola solo es un OSReport) */
    old = OSDisableInterrupts();
    AR_Callback = 0;
    /* __OSSetInterruptHandler(6, __ARHandler) y __OSUnmaskInterrupts(0x02000000): no se modelan (ver cabecera) */
    AR_FreeBlocks = num_entries;
    AR_StackPointer = ARAM_BASE;
    AR_BlockLength = GADDR(stack_index_addr);
    /* refresco de la SDRAM (__DSPRegs[13]): se reescribe con su propio valor; sin efecto */
    __ARChecksize();
    AR_init_flag = 1;
    OSRestoreInterrupts(old);
    return AR_StackPointer;
}

u32 ARGetBaseAddress(void) { return gos_sonido() ? ARAM_BASE : 0; }

u32 ARGetSize(void) { return gos_sonido() ? AR_Size : 0; }

/* interrupción del DMA de la ARAM (en la consola, la 6, con su contexto propio): llama al callback registrado */
void __ARHandler(s16 exception, void* context) {
    (void)exception, (void)context;
    if (!gos_sonido()) return;
    if (AR_Callback) GFNCALL(ARCallback, AR_Callback)();
}

/* el resultado del sondeo del tamaño en una GameCube de serie (ver la cabecera) */
void __ARChecksize(void) {
    u32 size;

    if (!gos_sonido()) return;
    size = ARAM_SIZE;
    AR_InternalSize = size;
    AR_ExpansionSize = 0;
    /* la prueba en 0x1000000 lee 0 ≠ 0xDEADBEEF: sin expansión, no se toca el modo de la ARAM */
    DP(gu32, OS_ARAM_SIZE)->v = size;
    AR_Size = size;
}

/* entrega las interrupciones de DMA pendientes, con las interrupciones deshabilitadas como en la consola; la ISR de ARQ puede
 * arrancar otro DMA (el siguiente bloque o petición), que se entrega en la vuelta siguiente */
static void ar_entregar(void) {
    ArDma* d = ar_dma();
    int old;

    if (!d->pendiente) return;
    old = OSDisableInterrupts();
    while (d->pendiente) {
        d->pendiente = 0;
        __ARHandler(6, NULL);
    }
    OSRestoreInterrupts(old);
}

/* --------------------------------------------------------------------------------- ARQ ---- */
static ARQRequestG* rq(u32 a) { return DP(ARQRequestG, a); }

static void arq_start(const ARQRequestG* r, u32 length) {
    if (r->type == ARQ_TYPE_MRAM_TO_ARAM) ARStartDMA(r->type, r->source, r->dest, length);
    else ARStartDMA(r->type, r->dest, r->source, length);
}

/* __ARQPopTaskQueueHi del SDK (en el DOL va inline en la ISR y en ARQPostRequest) */
static void arq_pop_hi(void) {
    if (ARQ_QueueHi) {
        arq_start(rq(ARQ_QueueHi), rq(ARQ_QueueHi)->length);
        ARQ_CallbackHi = rq(ARQ_QueueHi)->callback;
        ARQ_PendingHi = ARQ_QueueHi;
        ARQ_QueueHi = rq(ARQ_QueueHi)->next;
    }
}

void __ARQServiceQueueLo(void) {
    ARQRequestG* p;

    if (!gos_sonido()) return;
    if (ARQ_PendingLo == 0 && ARQ_QueueLo) {
        ARQ_PendingLo = ARQ_QueueLo;
        ARQ_QueueLo = rq(ARQ_QueueLo)->next;
    }
    if (ARQ_PendingLo) {
        p = rq(ARQ_PendingLo);
        if (p->length <= ARQ_ChunkSize) {
            arq_start(p, p->length);
            ARQ_CallbackLo = p->callback;
        } else {
            arq_start(p, ARQ_ChunkSize);
        }
        /* también tras el último bloque (la longitud se queda «negativa», como en la consola) */
        p->length -= ARQ_ChunkSize;
        p->source += ARQ_ChunkSize;
        p->dest += ARQ_ChunkSize;
    }
}

void __ARQCallbackHack(u32 unused) { (void)unused; }

void __ARQInterruptServiceRoutine(void) {
    if (!gos_sonido()) return;
    if (ARQ_CallbackHi) {
        GFNCALL(ARQCallback, ARQ_CallbackHi)(ARQ_PendingHi);
        ARQ_PendingHi = 0;
        ARQ_CallbackHi = 0;
    } else if (ARQ_CallbackLo) {
        GFNCALL(ARQCallback, ARQ_CallbackLo)(ARQ_PendingLo);
        ARQ_PendingLo = 0;
        ARQ_CallbackLo = 0;
    }
    arq_pop_hi();
    if (ARQ_PendingHi == 0) __ARQServiceQueueLo();
}

void ARQInit(void) {
    if (!gos_sonido()) return;
    if (ARQ_init_flag != 1) {
        /* OSRegisterVersion(__ARQVersion): no se modela */
        ARQ_QueueHi = 0;
        ARQ_QueueLo = 0;
        ARQ_ChunkSize = 0x1000;
        ARRegisterDMACallback(__ARQInterruptServiceRoutine);
        ARQ_PendingHi = 0;
        ARQ_PendingLo = 0;
        ARQ_CallbackHi = 0;
        ARQ_CallbackLo = 0;
        ARQ_init_flag = 1;
    }
}

void ARQPostRequest(void* request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                    ARQCallback callback) {
    ARQRequestG* r;
    u32 ra;
    int level;

    if (!gos_sonido()) { /* apagado: lo de antes de T8.1 */
        (void)owner, (void)priority;
        if (type == ARQ_TYPE_MRAM_TO_ARAM) {
            gos_aram_host(dest + length - 1);
            memcpy(gos_aram_host(dest), DP(u8, source), length);
        } else {
            gos_aram_host(source + length - 1);
            memcpy(DP(u8, dest), gos_aram_host(source), length);
        }
        if (callback) callback(GADDR(request));
        return;
    }
    r = (ARQRequestG*)request;
    ra = GADDR(request);
    r->next = 0;
    r->owner = owner;
    r->type = type;
    r->source = source;
    r->dest = dest;
    r->length = length;
    r->callback = callback ? GFNU(callback) : GFNU(__ARQCallbackHack);
    level = OSDisableInterrupts();
    switch ((s32)priority) { /* el asm compara con signo; otro valor no encola */
    case ARQ_PRIORITY_LOW:
        if (ARQ_QueueLo) rq(ARQ_TailLo)->next = ra;
        else ARQ_QueueLo = ra;
        ARQ_TailLo = ra;
        break;
    case ARQ_PRIORITY_HIGH:
        if (ARQ_QueueHi) rq(ARQ_TailHi)->next = ra;
        else ARQ_QueueHi = ra;
        ARQ_TailHi = ra;
        break;
    }
    if (ARQ_PendingHi == 0 && ARQ_PendingLo == 0) {
        arq_pop_hi();
        if (ARQ_PendingHi == 0) __ARQServiceQueueLo();
    }
    OSRestoreInterrupts(level);
    ar_entregar(); /* el DMA ya acabó: su interrupción llega en cuanto se rehabilitan */
}

void DCFlushRange(void* addr, u32 len) { (void)addr, (void)len; }
void DCInvalidateRange(void* addr, u32 len) { (void)addr, (void)len; }

/* RKO (16/11/26 14:58) — T8.5 (B): DCStoreRange (0x80166B08; la llaman el CARD y la tarjeta del juego): dcbst por líneas de 32 B y sc. Sin caché en el
 * port: nada que hacer (sin efecto en la RAM de consola, como DCFlushRange). */
void DCStoreRange(void* addr, u32 len);
void DCStoreRange(void* addr, u32 len) { (void)addr, (void)len; }
/* RKO (19/11/26 11:07) — T8.13 (orq): DCFlushRangeNoSync (0x80166B38) y DCStoreRangeNoSync (0x80166B64): dcbf/dcbst por líneas de 32 B sin el sc
 * final (las llaman hw_dspctrl y synth de MusyX). Sin caché en el port: nada que hacer, como DCFlushRange y DCStoreRange. */
void DCFlushRangeNoSync(void* addr, u32 len);
void DCFlushRangeNoSync(void* addr, u32 len) { (void)addr, (void)len; }
void DCStoreRangeNoSync(void* addr, u32 len);
void DCStoreRangeNoSync(void* addr, u32 len) { (void)addr, (void)len; }

/* RKO (18/11/26 20:35) — T8.9 (C): DSPInit (T8.5, B) pasa a port/src/os/dsp.c con el resto del SDK de la DSP (y la DSP virtual). */
