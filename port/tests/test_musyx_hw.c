/* RKO (18/11/26 20:34) — T8.9 (B): la ARAM de MusyX (port/src/musyx/hw_aramdma.c y la parte de muestras de hardware.c) sobre el AR/ARQ REAL
 * del port (os/aram.c, sonido encendido), que ppcdiff sustituye por stubs. Sobre el DOL de la ISO (las variables de MusyX y del SDK
 * son las de su .bss/.sbss), con SCON4_SONIDO=1 fijado como en ppcdiff (hasta T8.14 también SCON4_MUSYX=c) y los ganchos de memoria de la prueba:
 *   - aramInit(0x600000) tras ARInit/ARQInit/ARAlloc del juego: los 0x500 B de abajo de la ARAM de MusyX (0x4000) a cero por DMA y
 *     el resto sin tocar, un salMallocPhysical(0x500) liberado al acabar, la cola baja con su trabajo 0 escrito como en la consola (y
 *     el ARQRequest avanzado por el ARQ: bloque de 0x1000), vacía al volver; aramTop = aramStream = 0x604000 y los 64 búferes de
 *     stream encadenados;
 *   - aramStoreData con la ARAM por defecto: copia redondeada a 32, devuelve la dirección y avanza aramWrite; llena (contra aramStream
 *     o contra ai->aramTop si no es la de por defecto): 0 sin copiar; aramRemoveData; hwSaveSample/hwRemoveSample con las longitudes
 *     de ADPCM, PCM16 y PCM8;
 *   - la cola gira (17 subidas: write vuelve a 1) y siempre acaba vacía (el callback de ARQ corre dentro de ARQPostRequest);
 *   - la prioridad alta con callback de usuario (lo llama aramQueueCallback con su dato) y hwFlushStream (alineado a 32);
 *   - las interrupciones quedan abiertas al acabar, y con gos_musyx() == 0 sndSetHooks es el shim (mismo resultado). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/sdk.h"
#include "guestfn.h"
#include "guestmem.h"
#include "musyx/mx_hw.h"
#include "musyx/mx_port.h"
#include "os/gos.h"
#include "os/sonido.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define G32(a) (((gu32*)gmem_host(a))->v)
#define G8(a)  (*(u8*)gmem_host(a))

u32 ARInit(void* stack_index_addr, u32 num_entries);
u32 ARAlloc(u32 length);
void ARQInit(void);

#define TABLA (0x80241A78u + 0x430u)
#define QLO 0x80273FA8u          /* aramQueueLo: 16 trabajos de 0x28 B, write en +0x280, valid en +0x281 */
#define QHI 0x8027422Cu
#define SBUF 0x802744B0u         /* aramStreamBuffers[64] de 0x10 B */
#define IDLE 0x80277C48u
#define FREE 0x80277C4Cu
#define USED 0x80277C50u
#define UPCB 0x80277C58u
#define STREAM 0x80277C5Cu
#define TOP 0x80277C60u
#define HOOKS 0x80700000u        /* SND_HOOKS de la prueba */
#define AINFO 0x80700010u        /* ARAMInfo */
#define HDR 0x80700020u          /* SAMPLE_HEADER (2 palabras) y su puntero en +0x10 */
#define DATA 0x80700040u         /* palabra de datos de hwSaveSample */
#define SRC 0x80701000u          /* datos en MEM1 */
#define HEAP 0x80780000u         /* montón de la prueba */

static u32 heap_top = HEAP, nmalloc, nfree, ult_malloc, ult_free;
static void* t_malloc(u32 len) {
    u32 a = heap_top;
    heap_top += (len + 31) & ~31u;
    nmalloc++;
    ult_malloc = len;
    return gmem_host(a);
}
static void t_free(void* p) {
    nfree++;
    ult_free = GADDR(p);
}
static u32 ncb, ult_user;
static void t_cb(u32 user) {
    ncb++;
    ult_user = user;
}

static void ganchos(void) {
    G32(HOOKS) = gfn_guest_of((void*)t_malloc);
    G32(HOOKS + 4) = gfn_guest_of((void*)t_free);
    sndSetHooks(gmem_host(HOOKS));
}

int main(int argc, char** argv) {
    u8* src;
    ARAMInfo* ai;
    u32 i;

    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    /* apagado: sndSetHooks es el shim (lo mismo) */
    CHECK(gos_musyx() == 0);
    ganchos();
    CHECK(G32(0x80273F98u) == G32(HOOKS) && G32(0x80273F9Cu) == G32(HOOKS) && G32(0x80273FA0u) == G32(HOOKS + 4));

    gos_sonido_fijar(1);
    gos_musyx_fijar(1);
    CHECK(gos_musyx() == 1);
    memset(gmem_host(0x80273F98u), 0, 12);
    ganchos();
    CHECK(G32(0x80273F98u) == G32(HOOKS) && G32(0x80273F9Cu) == G32(HOOKS) && G32(0x80273FA0u) == G32(HOOKS + 4));
    CHECK(ARInit(gmem_host(TABLA), 8) == 0x4000);
    ARQInit();
    CHECK(ARAlloc(0x600000) == 0x4000);

    /* aramInit */
    memset(gos_aram_host(0x4000), 0xAA, 0x800);
    memset(gmem_host(QLO), 0x55, 0x284 * 2);
    memset(gmem_host(HEAP), 0xCC, 0x1000); /* el búfer temporal sale de aquí: aramInit tiene que ponerlo a cero */
    nmalloc = nfree = 0;
    aramInit(0x600000);
    for (i = 0; i < 0x500; i++) CHECK(*gos_aram_host(0x4000 + i) == 0);
    CHECK(*gos_aram_host(0x4500) == 0xAA);
    CHECK(nmalloc == 1 && ult_malloc == 0x500 && nfree == 1 && ult_free == HEAP);
    CHECK(G8(QLO + 0x280) == 1 && G8(QLO + 0x281) == 0 && G8(QHI + 0x280) == 0 && G8(QHI + 0x281) == 0);
    CHECK(G32(QLO + 4) == 42 && G32(QLO + 8) == 0 && G32(QLO + 0xC) == 0);
    CHECK(G32(QLO + 0x10) == HEAP + 0x1000 && G32(QLO + 0x14) == 0x5000 && G32(QLO + 0x18) == 0x500u - 0x1000u); /* avanzado por ARQ */
    CHECK(G32(QLO + 0x1C) == 0x801FB484u && G32(QLO + 0x20) == 0 && G32(QLO + 0x24) == 0);
    CHECK(G32(TOP) == 0x604000 && G32(STREAM) == 0x604000 && G32(UPCB) == 0);
    CHECK(G32(USED) == 0 && G32(FREE) == 0 && G32(IDLE) == SBUF);
    for (i = 0; i < 63; i++) CHECK(G32(SBUF + i * 0x10) == SBUF + (i + 1) * 0x10);
    CHECK(G32(SBUF + 63 * 0x10) == 0);
    CHECK(aramGetFirstUserAddress() == 0x4500 && aramGetZeroBuffer() == 0x4000 && aramGetUserBytes(0x600000) == 0x5FFB00);

    /* aramStoreData con la ARAM por defecto */
    src = gmem_host(SRC);
    for (i = 0; i < 0x200; i++) src[i] = (u8)(i * 13 + 1);
    ai = gmem_host(AINFO);
    ai->aramBase = 0x4500;
    ai->aramTop = 0x604000;
    ai->aramWrite = 0x4500;
    CHECK(aramStoreData(SRC, 0x30, ai) == 0x4500);
    CHECK(ai->aramWrite == 0x4540 && memcmp(gos_aram_host(0x4500), src, 0x40) == 0 && *gos_aram_host(0x4540) == 0xAA);
    CHECK(G8(QLO + 0x280) == 2 && G8(QLO + 0x281) == 0);
    /* llena contra aramStream */
    ai->aramWrite = 0x603FF0;
    CHECK(aramStoreData(SRC, 0x10, ai) == 0 && ai->aramWrite == 0x603FF0 && G8(QLO + 0x280) == 2);
    ai->aramWrite = 0x603FE0;
    CHECK(aramStoreData(SRC, 0x20, ai) == 0x603FE0 && ai->aramWrite == 0x604000);
    CHECK(memcmp(gos_aram_host(0x603FE0), src, 0x20) == 0);
    /* otra ARAMInfo: contra su aramTop */
    ai->aramBase = 0x700000;
    ai->aramTop = 0x700100;
    ai->aramWrite = 0x7000E0;
    CHECK(aramStoreData(SRC, 0x21, ai) == 0 && ai->aramWrite == 0x7000E0);
    CHECK(aramStoreData(SRC + 0x20, 0x20, ai) == 0x7000E0 && ai->aramWrite == 0x700100);
    CHECK(memcmp(gos_aram_host(0x7000E0), src + 0x20, 0x20) == 0);
    aramRemoveData(0x7000E0, 0x1F, ai);
    CHECK(ai->aramWrite == 0x7000E0);

    /* hwSaveSample / hwRemoveSample: ADPCM 28 muestras → 16 B (32), PCM16 0x30 → 0x60, PCM8 0x21 → 0x21 (0x40) */
    ai->aramBase = 0x4500;
    ai->aramTop = 0x604000;
    ai->aramWrite = 0x5000;
    G32(HDR + 0x10) = HDR;
    G32(HDR + 4) = (0u << 24) | 28;
    G32(DATA) = SRC;
    hwSaveSample(gmem_host(HDR + 0x10), gmem_host(DATA), ai);
    CHECK(G32(DATA) == 0x5000 && ai->aramWrite == 0x5020);
    G32(HDR + 4) = (2u << 24) | 0x30;
    G32(DATA) = SRC;
    hwSaveSample(gmem_host(HDR + 0x10), gmem_host(DATA), ai);
    CHECK(G32(DATA) == 0x5020 && ai->aramWrite == 0x5080 && memcmp(gos_aram_host(0x5020), src, 0x60) == 0);
    hwRemoveSample(gmem_host(HDR), 0x5020, ai);
    CHECK(ai->aramWrite == 0x5020);
    G32(HDR + 4) = (3u << 24) | 0x21;
    G32(DATA) = SRC;
    hwSaveSample(gmem_host(HDR + 0x10), gmem_host(DATA), ai);
    CHECK(G32(DATA) == 0x5020 && ai->aramWrite == 0x5060);
    hwRemoveSample(gmem_host(HDR), 0x5020, ai);
    G32(HDR + 4) = (5u << 24) | 15; /* ADPCM: 2 bloques → 16 B → 32 */
    hwRemoveSample(gmem_host(HDR), 0x5000, ai);
    CHECK(ai->aramWrite == 0x5000);

    /* la cola gira: 17 subidas más (write pasa de 16 y vuelve a empezar) y siempre vacía */
    {
        u32 w0 = G8(QLO + 0x280);
        for (i = 0; i < 17; i++) aramUploadData(SRC, 0x6000 + i * 0x20, 0x20, 0, 0, 0);
        CHECK(G8(QLO + 0x280) == (w0 + 17) % 16 && G8(QLO + 0x281) == 0);
        aramSyncTransferQueue();
        hwSyncSampleMem();
    }

    /* prioridad alta con callback del usuario */
    ncb = 0;
    aramUploadData(SRC + 0x40, 0x6800, 0x20, 1, gfn_guest_of((void*)t_cb), 0x1234);
    CHECK(ncb == 1 && ult_user == 0x1234 && G8(QHI + 0x280) == 1 && G8(QHI + 0x281) == 0);
    CHECK(G32(QHI + 0xC) == 1 && G32(QHI + 0x20) == gfn_guest_of((void*)t_cb) && G32(QHI + 0x24) == 0x1234);
    CHECK(memcmp(gos_aram_host(0x6800), src + 0x40, 0x20) == 0);

    /* hwFlushStream: base + (offset & ~31), bytes + (offset & 31) redondeados a 32, al búfer de stream (prioridad alta) */
    G32(SBUF + 0x10 + 4) = 0x500000;  /* búfer 1: aram */
    G32(SBUF + 0x10 + 8) = 0x1000;    /* length */
    memset(gos_aram_host(0x500000), 0, 0x80);
    ncb = 0;
    hwFlushStream(SRC, 0x25, 0x10, 1, gfn_guest_of((void*)t_cb), 7);
    CHECK(ncb == 1 && ult_user == 7 && memcmp(gos_aram_host(0x500020), src + 0x20, 0x20) == 0 && *gos_aram_host(0x500040) == 0);
    CHECK(*gos_aram_host(0x50001F) == 0 && G32(QHI + 0x28 + 0x18) == 0x20 && G8(QHI + 0x281) == 0);
    CHECK(hwGetStreamPlayBuffer(1) == 0x500000);

    /* interrupciones abiertas */
    CHECK(OSDisableInterrupts() == 1);
    OSRestoreInterrupts(1);

    if (fails) {
        fprintf(stderr, "test_musyx_hw: %d fallos\n", fails);
        return 1;
    }
    printf("test_musyx_hw: OK\n");
    return 0;
}
