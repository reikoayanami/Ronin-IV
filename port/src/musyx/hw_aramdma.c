/* RKO (18/11/26 20:16) — T8.9 (orq): esqueleto; C del port de musyx/ hw_aramdma.c (0x801FB484-0x801FBF80). Dueño: B.
 * RKO (18/11/26 20:31) — T8.9 (B): el C del port de hw_aramdma.c (11 funciones; el DOL no trae aramSetUploadCallback, aramGetAvailableBytes,
 * aramAllocateStreamBuffer ni aramFreeStreamBuffer), desde libs/musyx/src/musyx/runtime/hw_aramdma.c (AxioDL, MIT; 2.0.3, objetivo
 * Dolphin: casa con el DOL) y comprobado contra el asm (build/G4NJDA/asm/musyx/hw_aramdma.s). La memoria de muestras de MusyX en la
 * ARAM: dos colas de 16 transferencias (aramQueueLo/Hi, .bss) sobre el ARQ del SDK (os/aram.c, fiel con el sonido encendido), la
 * subida de muestras con su ARAMInfo (aramWrite crece desde aramGetFirstUserAddress = base + 0x500; los 0x500 de abajo son el «búfer
 * de ceros» de la DSP, que aramInit limpia por DMA) y los 64 búferes de stream (GNT4 no usa streams: solo InitStreamBuffers y la
 * consulta de dirección). En el DOL, aramInit y aramStoreData llevan aramUploadData y aramSyncTransferQueue incrustadas: aquí son
 * llamadas (mismo efecto). Las esperas activas (cola llena, aramSyncTransferQueue) gastan los busy ticks de una espera
 * (gos_espera_activa, como el CARD en T8.5): con el ARQ síncrono del port nunca se entra en ellas (el callback de ARQ ya ha bajado
 * `valid` antes de volver ARQPostRequest; ver aramUploadData). */
#include <string.h>

#include "musyx/mx_hw.h"
#include "musyx/mx_port.h"
#include "os/gos.h"

u32 ARGetBaseAddress(void); /* os/aram.c */
u32 ARGetSize(void);

/* ARQRequest del SDK (dolphin/arq.h) en la RAM de consola */
typedef struct DISC_STRUCT MxARQRequest {
    u32 next;     /* 0x00 */
    u32 owner;    /* 0x04 */
    u32 type;     /* 0x08 */
    u32 priority; /* 0x0C */
    u32 source;   /* 0x10 */
    u32 dest;     /* 0x14 */
    u32 length;   /* 0x18 */
    u32 callback; /* 0x1C función de consola */
} MxARQRequest;
GMEM_ASSERT_SIZE(MxARQRequest, 0x20);

typedef struct DISC_STRUCT ARAMTransferJob {
    MxARQRequest arq; /* 0x00 */
    u32 callback;     /* 0x20 void (*)(u32): función de consola o 0 */
    u32 user;         /* 0x24 */
} ARAMTransferJob;
GMEM_ASSERT_SIZE(ARAMTransferJob, 0x28);

typedef struct DISC_STRUCT ARAMTransferQueue {
    ARAMTransferJob queue[16]; /* 0x000 */
    u8 write;                  /* 0x280 */
    u8 valid;                  /* 0x281 */
} ARAMTransferQueue;
GMEM_ASSERT_SIZE(ARAMTransferQueue, 0x284);

typedef struct DISC_STRUCT STREAM_BUFFER {
    u32 next;        /* STREAM_BUFFER* */
    u32 aram;
    u32 length;
    u32 allocLength;
} STREAM_BUFFER;
GMEM_ASSERT_SIZE(STREAM_BUFFER, 0x10);

/* variables del DOL (todas locales de la TU: con su dirección) */
extern ARAMTransferQueue aramQueueLo_80273FA8;
extern ARAMTransferQueue aramQueueHi_8027422C;
extern STREAM_BUFFER aramStreamBuffers_802744B0[64];
extern gu32 aramIdleStreamBuffers_80277C48;
extern gu32 aramFreeStreamBuffers_80277C4C;
extern gu32 aramUsedStreamBuffers_80277C50;
extern gu32 aramUploadChunkSize_80277C54;
extern gu32 aramUploadCallback_80277C58; /* void* (*)(u32 src, u32 len): función de consola; nadie la pone en el DOL */
extern gu32 aramStream_80277C5C;
extern gu32 aramTop_80277C60;

#define QLO (&aramQueueLo_80273FA8)
#define QHI (&aramQueueHi_8027422C)

/* el trabajo i de la cola, sin comprobar i (el `write` de un u8, como el asm) */
static ARAMTransferJob* job_at(ARAMTransferQueue* q, u32 i) { return DP(ARAMTransferJob, GADDR(q) + i * 0x28); }

/* `valid` lo baja el callback de ARQ (en la consola, en una interrupción): lectura volátil para las esperas */
static u8 q_valid(ARAMTransferQueue* q) { return *(volatile u8*)&((u8*)q)[0x281]; }

/* el callback de ARQ de todas las peticiones de MusyX: el callback del trabajo cuyo ARQRequest es ptr (si tiene) y una transferencia
 * menos en su cola (la de prioridad 1, la alta; si no, la baja) */
void aramQueueCallback_801FB484(u32 ptr) {
    ARAMTransferQueue* q = DP(MxARQRequest, ptr)->priority == 1 ? QHI : QLO;
    u32 i;

    for (i = 0; i < 16; ++i) {
        if (ptr == GADDR(&q->queue[i].arq) && q->queue[i].callback != 0)
            GFNCALL(void (*)(u32), q->queue[i].callback)(q->queue[i].user);
    }
    --q->valid;
}

/* pide una copia RAM → ARAM a la cola (alta si highPrio): espera (con las interrupciones abiertas entre vuelta y vuelta) a que haya
 * sitio, rellena el trabajo de `write` (dueño 42, tipo 0, callback de ARQ aramQueueCallback, el del llamador y su dato), lo pasa a
 * ARQPostRequest con los valores que acaba de escribir y cuenta una más. En el port el ARQ es síncrono: ARQPostRequest copia y entrega
 * la interrupción antes de volver (os/aram.c, ar_entregar), así que aramQueueCallback baja `valid` antes de esta subida y el u8 pasa un
 * momento por 0xFF; al acabar, el mismo estado que en la consola (allí la interrupción llega tras el OSRestoreInterrupts). */
void aramUploadData(u32 mram, u32 aram, u32 len, u32 highPrio, u32 callback, u32 user) {
    ARAMTransferQueue* q = highPrio != 0 ? QHI : QLO;
    int old;

    for (;;) {
        old = OSDisableInterrupts();
        if (q->valid < 16) {
            ARAMTransferJob* j = job_at(q, q->write);

            j->arq.owner = 42;
            j->arq.type = 0;    /* ARQ_TYPE_MRAM_TO_ARAM */
            j->arq.priority = highPrio != 0 ? 1 : 0;
            j->arq.source = mram;
            j->arq.dest = aram;
            j->arq.length = len;
            j->arq.callback = GFNU(aramQueueCallback_801FB484);
            j->callback = callback;
            j->user = user;
            ARQPostRequest((void*)j, j->arq.owner, j->arq.type, j->arq.priority, j->arq.source, j->arq.dest, j->arq.length,
                           GFNCALL(ARQCallback, j->arq.callback));
            ++q->valid;
            q->write = (u8)((q->write + 1) % 16);
            OSRestoreInterrupts(old);
            return;
        }
        OSRestoreInterrupts(old);
        gos_espera_activa();
    }
}

/* espera a que la cola baja quede vacía (la alta no se espera) */
void aramSyncTransferQueue(void) {
    while (q_valid(QLO) != 0) gos_espera_activa();
}

/* colas vacías, los 0x500 B de abajo de la ARAM de MusyX a cero por DMA (con un búfer temporal de salMallocPhysical, que se libera al
 * acabar), aramTop = base + length (con tope en ARGetSize), sin callback de subida y los búferes de stream */
void aramInit(u32 length) {
    u32 aramBase, i;
    u8* tmp;

    aramBase = ARGetBaseAddress();
    tmp = (u8*)salMallocPhysical(0x500);
    for (i = 0; i < 640; ++i) ((gu16*)tmp)[i].v = 0;
    DCFlushRange(tmp, 0x500);
    QLO->valid = 0;
    QLO->write = 0;
    QHI->valid = 0;
    QHI->write = 0;
    aramUploadData(GADDR(tmp), aramBase, 0x500, 0, 0, 0);
    aramSyncTransferQueue();
    salFree(tmp);
    aramTop_80277C60.v = aramBase + length;
    if (aramTop_80277C60.v > ARGetSize()) aramTop_80277C60.v = ARGetSize();
    aramUploadCallback_80277C58.v = 0;
    InitStreamBuffers_801FBE84();
}

u32 aramGetZeroBuffer(void) { return ARGetBaseAddress(); }

u32 aramGetFirstUserAddress(void) { return ARGetBaseAddress() + 0x500; }

u32 aramGetUserBytes(u32 totalBytes) { return totalBytes - 0x500; }

/* sube len B (redondeados a 32) desde src a ai->aramWrite y la avanza; devuelve la dirección de la ARAM o 0 si no cabe (hasta
 * aramStream si ai es la ARAM por defecto —aramBase = la primera dirección de usuario—, si no hasta ai->aramTop). Con callback de
 * subida (nadie lo pone en el DOL), por trozos de aramUploadChunkSize que da el callback, cada uno tras vaciar la cola baja. */
u32 aramStoreData(u32 src, u32 len, ARAMInfo* ai) {
    u32 addr, blkSize, buffer, dest;

    len = (len + 31) & ~31u;
    if (ai->aramBase == ARGetBaseAddress() + 0x500) {
        if (ai->aramWrite + len > aramStream_80277C5C.v) return 0;
    } else {
        if (ai->aramWrite + len > ai->aramTop) return 0;
    }
    addr = ai->aramWrite;
    if (aramUploadCallback_80277C58.v == 0) {
        DCFlushRange(GP_RAW(void, src), len);
        aramUploadData(src, ai->aramWrite, len, 0, 0, 0);
        ai->aramWrite += len;
        return addr;
    }
    while (len != 0) {
        aramSyncTransferQueue();
        blkSize = len < aramUploadChunkSize_80277C54.v ? len : aramUploadChunkSize_80277C54.v;
        buffer = GFNCALL(u32 (*)(u32, u32), aramUploadCallback_80277C58.v)(src, blkSize);
        DCFlushRange(GP_RAW(void, buffer), blkSize);
        dest = ai->aramWrite;
        aramUploadData(buffer, dest, blkSize, 0, 0, 0);
        ai->aramWrite += blkSize;
        len -= blkSize;
        src += blkSize;
    }
    return addr;
}

/* devuelve a la pila de la ARAM los len B (redondeados a 32) de arriba (sin comprobar que sean los de aram) */
void aramRemoveData(u32 aram, u32 len, ARAMInfo* ai) {
    (void)aram;
    ai->aramWrite -= (len + 31) & ~31u;
}

/* los 64 búferes de stream, encadenados y todos ociosos; aramStream = aramTop (los streams crecen hacia abajo desde arriba) */
void InitStreamBuffers_801FBE84(void) {
    u32 i;

    aramUsedStreamBuffers_80277C50.v = 0;
    aramFreeStreamBuffers_80277C4C.v = 0;
    aramIdleStreamBuffers_80277C48.v = GADDR(&aramStreamBuffers_802744B0[0]);
    for (i = 1; i < 64; ++i) aramStreamBuffers_802744B0[i - 1].next = GADDR(&aramStreamBuffers_802744B0[i]);
    aramStreamBuffers_802744B0[63].next = 0;
    aramStream_80277C5C.v = aramTop_80277C60.v;
}

/* dirección en la ARAM del búfer de stream id (y su longitud en *len si no es NULL); id sin comprobar, como el asm */
u32 aramGetStreamBufferAddress(u8 id, gu32* len) {
    STREAM_BUFFER* sb = DP(STREAM_BUFFER, GADDR(aramStreamBuffers_802744B0) + (u32)id * 0x10);

    if (len != NULL) len->v = sb->length;
    return sb->aram;
}
