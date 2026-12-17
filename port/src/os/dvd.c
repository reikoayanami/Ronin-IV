/* RKO (26/09/26 20:25) — T5.5: DVD del SDK sobre la ISO del usuario (lectura síncrona con pread).
 * El FST se lee del disco al montar (no del que boot_from_iso deja en MEM1: así funciona también sin arrancar).
 * Números de entrada = índices del FST, como en la consola. DVDFileInfo vive en la pila del que llama (C del port,
 * struct nativa de game/sdk.h): solo se rellenan startAddr y length, lo único que lee el juego. */
#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "game/sdk.h"
#include "os/gos.h"

typedef struct DvdEntry {
    char* path;  /* ruta completa sin '/' inicial; NULL en directorios */
    u32 offset;  /* posición en el disco */
    u32 length;
} DvdEntry;

static int iso_fd = -1;
static DvdEntry* entries;
static u32 n_entries;

static u32 be32(const u8* p) { return (u32)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

void gos_dvd_unmount(void) {
    for (u32 i = 0; i < n_entries; i++) free(entries[i].path);
    free(entries);
    entries = NULL;
    n_entries = 0;
    if (iso_fd >= 0) close(iso_fd);
    iso_fd = -1;
}

int gos_dvd_mount(const char* iso) {
    u8 hdr[8];
    gos_dvd_unmount();
    iso_fd = open(iso, O_RDONLY);
    if (iso_fd < 0 || pread(iso_fd, hdr, 8, 0x424) != 8) goto fail;
    u32 fst_off = be32(hdr), fst_size = be32(hdr + 4);
    u8* fst = malloc(fst_size);
    if (!fst || pread(iso_fd, fst, fst_size, fst_off) != (ssize_t)fst_size) {
        free(fst);
        goto fail;
    }
    n_entries = be32(fst + 8);
    const char* names = (const char*)fst + n_entries * 12;
    entries = calloc(n_entries, sizeof(*entries));
    /* pila de directorios abiertos: (fin, longitud del prefijo) */
    u32 dir_end[64], dir_len[64], depth = 0;
    char prefix[512] = "";
    for (u32 i = 1; i < n_entries; i++) {
        const u8* e = fst + i * 12;
        while (depth && i >= dir_end[depth - 1]) prefix[dir_len[--depth]] = 0;
        const char* name = names + (be32(e) & 0xFFFFFF);
        if (e[0] & 1) { /* directorio: e+8 = índice del siguiente fuera de él */
            if (depth == 64) { free(fst); goto fail; }
            dir_len[depth] = strlen(prefix);
            dir_end[depth++] = be32(e + 8);
            snprintf(prefix + strlen(prefix), sizeof(prefix) - strlen(prefix), "%s/", name);
        } else {
            size_t n = strlen(prefix) + strlen(name) + 1;
            entries[i].path = malloc(n);
            snprintf(entries[i].path, n, "%s%s", prefix, name);
            entries[i].offset = be32(e + 4);
            entries[i].length = be32(e + 8);
        }
    }
    free(fst);
    return 0;
fail:
    fprintf(stderr, "dvd: no se pudo montar %s\n", iso);
    gos_dvd_unmount();
    return -1;
}

/* RKO (13/11/26 22:16) — T7.24b (A): recorrido del FST para `scon4-core fpk` (port/src/core/fpk_dump.c). Solo lee lo que dejó
 * gos_dvd_mount; el juego no lo usa. */
u32 gos_dvd_entradas(void) { return n_entries; }

const char* gos_dvd_entrada(u32 i, u32* longitud) {
    if (i == 0 || i >= n_entries || !entries[i].path) return NULL;
    if (longitud) *longitud = entries[i].length;
    return entries[i].path;
}

/* RKO (26/09/26 21:03) — T5.10: el montaje lo hace el host (gos_dvd_mount) antes de arrancar el juego */
void DVDInit(void) {}

s32 DVDConvertPathToEntrynum(char* path) {
    while (*path == '/') path++;
    for (u32 i = 1; i < n_entries; i++)
        if (entries[i].path && strcasecmp(entries[i].path, path) == 0) return (s32)i;
    return -1;
}

BOOL DVDFastOpen(s32 entrynum, DVDFileInfo* fi) {
    if (entrynum <= 0 || (u32)entrynum >= n_entries || !entries[entrynum].path) return FALSE;
    memset(fi, 0, sizeof(*fi));
    fi->startAddr = entries[entrynum].offset;
    fi->length = entries[entrynum].length;
    return TRUE;
}

BOOL DVDOpen(char* path, DVDFileInfo* fi) { return DVDFastOpen(DVDConvertPathToEntrynum(path), fi); }
/* RKO (22/11/26 23:45) — T8.19 (A): repaso para movie_sub_HVQM.c (fn_800CD708 abre «movie/Tomy.h4m»… de lbl_80210578): como el SDK (0x8016F628 y
 * 0x8016F69C), FALSE con una entrada negativa, fuera del FST o de directorio, y si no, startAddr, length, callback = 0 y estado 0 (lo que
 * leen DVDGetCommandBlockStatus y DVDReadAsyncPrio). El SDK no toca el resto del bloque y el port lo pone a 0 desde T5.5: se queda así
 * (nadie reabre un bloque en vuelo, y cambiarlo movería MEM1 del lockstep). El SDK además avisa por OSReport si no encuentra la ruta;
 * el port calla (el DTK pide pistas que no están: m203, m204). */

/* Como la unidad: lee `length` bytes desde `offset` aunque pasen del final del fichero (el juego pide tamaños
 * redondeados a 32). Devuelve los bytes leídos o -1. */
static void lect_sin_cb(void); /* RKO (23/11/26 22:02) — T8.24 (C): abajo, con el modelo de la unidad */

s32 DVDReadPrio(DVDFileInfo* fi, void* addr, s32 length, s32 offset, s32 prio) {
    (void)prio;
    if (iso_fd < 0 || length < 0) return -1;
    lect_sin_cb();
    ssize_t r = pread(iso_fd, addr, (size_t)length, (off_t)fi->startAddr + offset);
    return r == length ? length : -1;
}

/* RKO (26/09/26 21:37) — T5.13: variantes asíncronas que usa la cola FTSK (game/m_frame.c): la lectura se hace en el
 * acto y el bloque de comando queda terminado (estado 0); la unidad siempre está lista.
 * RKO (22/11/26 23:44) — T8.19 (A): EL DISCO DEL VÍDEO. Con callback (cb ≠ NULL, solo el anillo de movie_sub_HVQM.c: fn_800CD9F4 pasa
 * fn_800CD95C) la lectura va a la cola de la unidad y termina con una OSAlarm en tiempo virtual; con cb == NULL (FTSK, el único
 * llamador que se ejecuta hoy: `li r7, 0` en 0x80011504 de las dos versiones) es EXACTAMENTE lo de arriba (ver la sección siguiente). */

/* ---------------------------------------------------------------------------------------------------------------------------
 * RKO (22/11/26 23:44) — T8.19 (A): lecturas asíncronas con callback, DVDCancel(Async), DVDGetCommandBlockStatus y DVDGetDriveStatus.
 * Semántica del SDK de release que lleva el DOL (asm de dvd.s/dvdfs.s de G4NJDA, idéntico en SG4JDA; zeldaret/tp libs/dolphin/src/dvd
 * dvd.c y dvdlow.c, CC0, solo como referencia de lectura):
 *   DVDReadAsyncPrio (0x8016F9AC): OSPanic si offset < 0, offset > longitud, offset + length < 0 o ≥ longitud + 32; fi->callback = cb y
 *       DVDReadAbsAsyncPrio(&fi->cb, addr, length, inicio + offset, cbForReadAsync, prio); devuelve TRUE siempre.
 *   DVDReadAbsAsyncPrio (0x80171934): bloque = {orden 1, addr, length, offset, transferredSize 0, callback}; estado 2 (esperando), a la cola
 *       de su prioridad (__DVDPushWaitingQueue: 4 colas, FIFO dentro de cada una) y, si la unidad está libre, stateReady: la de prioridad
 *       más alta (número más bajo) pasa a ejecutarse (estado 1, currTransferSize = length).
 *   Fin de la transferencia (cbForStateBusy con TC): transferredSize += currTransferSize; la unidad pasa al bloque ficticio
 *       (DummyCommandBlock: «libre» para DVDGetDriveStatus, pero sin arrancar otra orden), estado 0 y callback(transferredSize, bloque);
 *       al volver, stateReady arranca la siguiente. Así el callback que encadena otra lectura (el anillo) nunca es recursivo: la nueva
 *       espera a que él vuelva.
 *   DVDCancelAsync (0x801721D4), por estado: −1, 0, 10 → cb(0, bloque); 1 → si ya hay una cancelación pendiente, FALSE; si no, la apunta
 *       (Canceling = 1, CancelCallback = cb) y DVDLowBreak (orden 1): la transferencia en curso ACABA (sus datos llegan) y en esa
 *       interrupción el bloque pasa a 10 con callback(−3) y luego cb(0); 2 → sale de la cola, estado 10, callback(−3) y cb(0) en el acto;
 *       8, 9 → TRUE sin llamar a nada. Los estados 3-7 y 11 (tapa, disco, motor) no existen en el port.
 *   DVDCancel (0x80172450): DVDCancelAsync con cbForCancelSync (OSWakeupThread(&__DVDThreadQueue)); FALSE → −1; si no, el hilo duerme en
 *       __DVDThreadQueue mientras el estado no sea −1, 0 ni 10; devuelve 0.
 *   DVDGetCommandBlockStatus (0x8017207C): el estado del bloque, con 3 → 1.
 *   DVDGetDriveStatus (0x801720C8): 0 sin orden o con el bloque ficticio; si no, el estado de la orden en curso (3 → 1).
 * Lo que el port hace distinto, a propósito:
 *   - LA DURACIÓN de cada lectura sale de un modelo de la unidad en tiempo virtual (lect_fin_hora, abajo; RKO (22/11/26 23:52) — T8.19 (A): con
 *     las medidas de D en Dolphin, que NO es fija), desde que la lectura pasa a ejecutarse hasta su fin; los
 *     datos se copian de la ISO en ese instante (la DMA ha terminado: el juego no mira el búfer antes del callback). Nunca el reloj ni
 *     el disco del host: pread de la ISO al dispararse la alarma, en el orden de la cola.
 *   - Una sola transferencia por bloque (el SDK parte las de más de 512 KiB; las del anillo son de ≤ 0x18000 B).
 *   - Error de pread (ISO truncada): estado −1 y callback(−1) (como un error fatal del SDK, que en la consola acaba en la pantalla de
 *     error; aquí no debería pasar nunca).
 *   - Sin OSDisableInterrupts en DVDGetCommandBlockStatus y DVDGetDriveStatus (y DVDClose de un bloque que no está en la cola no llama
 *     a DVDCancel): en el port leer una palabra es atómico, y rehabilitar interrupciones gasta busy ticks (T5.14), así que hacerlo
 *     movería la simulación de hoy (FTSK los llama en cada paso). Con la cola vacía devuelven lo mismo que hasta T8.18 (0).
 *   - La cola es solo la de lecturas: las órdenes del DVD-stream (ai.c, StreamShim) siguen en la suya (en la consola comparten la
 *     unidad; mientras suena el vídeo el DTK está parado) y DVDGetDriveStatus no las ve, como hasta hoy.
 * Estado en RAM de consola (serializable, nada en estáticas del host): DvdLect en GOS_STATE + 0x580 (0x81FF0580-0x81FF05FF desde T8.23); gos_init lo
 * pone a cero (gos_dvd_reset). Mientras la cola está vacía no se escribe nada en él. */
#define DVD_LECT_STATE 0x81FF0580u /* GOS_STATE + 0x580, hasta 0x81FF05FF (0x80 B desde T8.23) (reparto en os/sonido.h; RKO (23/11/26 00:08) — T8.19 (R)) */

/* RKO (22/11/26 23:52) — T8.19 (A): DURACIÓN DE UNA LECTURA ASÍNCRONA, en ticks del bus (40,5 MHz). Primero (provisional) era un campo de VI fijo. El agente D
 * de T8.19 la midió en Dolphin 2606 (build/dolphin_video/dvd.tsv: las 479 lecturas del anillo en la escena 1 de G4NJDA, emisión en fn_800CD9F4 →
 * entrada del callback fn_800CD95C; dos ejecuciones iguales ±20 ticks) y NO es fija: la unidad lee por delante. Tres casos: la 1.ª lectura de un
 * fichero 4,48-4,87 M (búsqueda + leer el bloque del disco), el llenado del anillo ≈ 1,19-1,20 M por 0x18000 B (cada lectura espera a que la
 * unidad tenga el bloque: ≈ 3,3 MB/s) y el régimen 146 586 por 0x18000 B (el bloque ya está en la unidad: solo la transferencia; 49 212 por
 * 18 848 B y 122 675 por 78 784 B → 26 113 + 1,22552 por byte). Con una cifra fija, el llenado (≈ 24 lecturas por vídeo) se acortaría y la
 * escena 1 saldría ≈ 130-140 frames más corta que en Dolphin (5034). Modelo (el de D, con constantes ajustadas a esas 479 medidas; nada del
 * código de Dolphin, solo sus tiempos como referencia):
 *   - si la lectura no empieza donde acabó la anterior (o es la primera), la unidad busca: los datos empiezan a llegar DVD_BUSQUEDA después;
 *   - desde ahí la unidad lee seguido a DVD_DISCO_NUM/DVD_DISCO_DEN ticks por byte y el bloque [o, o+n) está en ella cuando llega su final;
 *   - fin = máx(inicio + DVD_TRANSF_FIJA + n · DVD_TRANSF_NUM/DVD_TRANSF_DEN, hora en que la unidad tiene el bloque).
 * Error frente a Dolphin: régimen ±20 ticks; 1.ª lectura y llenado ≤ 0,31 M (7,6 ms, menos de medio campo: Dolphin cambia la velocidad con el radio
 * del disco —la unidad es de velocidad angular constante— y la búsqueda con la distancia; aquí son constantes); media de |error| 21 k ticks. */
/* RKO (23/11/26 18:35) — T8.23 (C): EL MODELO DE ARRIBA SE SUSTITUYE (decisión del usuario del 23/11/26: reajustarlo con las 479 medidas hasta que el
 * calendario de Tomy cuadre, medido y explicado). Su error era sistemático: en el llenado del anillo (46 lecturas) la unidad del port leía el disco
 * siempre a la misma velocidad desde la búsqueda, así que el error crecía lectura a lectura (Tomy −0,31 M y la apertura +0,31 M al acabar), y la
 * 1.ª de cada fichero era una sola cifra (±0,3 M). Lo que explica las medidas (leído en Dolphin 2606, Source/Core/Core/HW/DVD/DVDInterface.cpp
 * ScheduleReads y DVDMath.cpp, GPL: SOLO LEÍDO, ni su código ni sus constantes; todas las de aquí salen de ajustar dvd.tsv) es cómo trabaja la
 * unidad: lee el disco por BLOQUES de 32 KiB (DVD_BLQ, el bloque ECC del DVD) y, tras cada orden, sigue leyendo por delante a su caché
 * (DVD_CACHE = 1 MiB, de la que conserva los 2 bloques anteriores al último servido). Por eso:
 * RKO (23/11/26 19:35) — T8.23 (R): precisión de la procedencia: DVD_BLQ (32 KiB = 16 sectores de 2 048, el bloque ECC del formato DVD), DVD_CACHE (1 MiB)
 * y «los 2 bloques anteriores» NO salen del ajuste: son hechos de la unidad tal como los describe Dolphin (leídos, no copiados; un dato del
 * hardware no es código). Del ajuste a dvd.tsv salen DVD_TRANSF_*, DVD_BLQ_A/B, DVD_PRIMERA y DVD_BUSCA.
 *   - régimen (429 lecturas): el bloque ya está en la caché → solo la transferencia: DVD_TRANSF_FIJA + n · DVD_TRANSF_NUM/DVD_TRANSF_DEN (recta por
 *     las medianas de 0x18000 B = 146 584 y 78 784 B = 122 675; la de 18 848 B, 49 212, sale a +50);
 *   - llenado (46): la lectura empieza en el bloque que la anterior dejó a medias (en la caché: va a velocidad de transferencia) y los demás los lee
 *     del disco al momento, uno tras otro, a DVD_BLQ_A − DVD_BLQ_B · MiB ticks por bloque (/ DVD_BLQ_DEN): la velocidad crece con el radio (unidad de
 *     velocidad angular constante), aquí como recta en la posición (mínimos cuadrados sobre las 46: Tomy en el MiB 1388, 8ing 1217, apertura
 *     1347; residuo ≤ 900 por bloque). Por eso Tomy tarda 1 202 k por lectura y la apertura 1 188 k aunque el disco de Tomy va más deprisa: el
 *     trozo que sale de la caché depende de cómo cae el fichero en los bloques (0x...1D04 frente a 0x...695C);
 *   - 1.ª lectura de un fichero (3): búsqueda y espera al giro del disco, que en Dolphin dependen de la distancia y de la hora ABSOLUTA (el ángulo del
 *     disco): no son predecibles desde el port, así que van MEDIDAS, una por fichero (DVD_PRIMERA: la latencia de dvd.tsv menos lo que el modelo
 *     pone de transferencia y de bloques); otro fichero (el final, sin medir) usa su media, DVD_BUSCA.
 * Error frente a las 479 (build/t823/c/py/modelo_nuevo.py, réplica exacta en enteros): media de |error| 60 ticks (antes 20 867), máximo 7 040 (antes
 * 308 623); 1.ª de cada fichero 0; llenado medio 161, suma por vídeo −842 (Tomy), −43 (8ing), −710 (apertura) (antes −2,8 M, −0,38 M, +6,3 M);
 * régimen medio 49. Los que quedan (9 lecturas de +1,3 a +7 k: 1 202 912, 153 623, 148 4xx…) llegan tarde al callback en Dolphin con la unidad en
 * el mismo estado: el retraso es de la interrupción (otra en curso), no de la unidad. Lecturas sin callback (FTSK): fuera del modelo, como antes. */
#define DVD_BLQ         0x8000u   /* bloque ECC de la unidad */
#define DVD_CACHE       0x100000u /* lectura adelantada (caché de la unidad) */
#define DVD_TRANSF_FIJA 26176u    /* ticks por orden (orden + SDK hasta el callback) */
#define DVD_TRANSF_NUM  122485u   /* 1,22485 ticks por byte desde la caché */
#define DVD_TRANSF_DEN  100000u
#define DVD_BLQ_A       50235137u /* un bloque del disco: (A − B · (posición >> 20)) / DEN ticks: 396 521 en el MiB 1217, 381 650 en el 1388 */
#define DVD_BLQ_B       8696u
#define DVD_BLQ_DEN     100u
#define DVD_BUSCA       3497364u  /* búsqueda + giro de un fichero sin medir: la media de las tres de DVD_PRIMERA */
static const struct { u32 inicio, ticks; } DVD_PRIMERA[] = {
    /* posición absoluta de la 1.ª lectura (fi->startAddr de G4NJDA) → búsqueda + giro; dvd.tsv: latencia − TRANSF_FIJA − 3 bloques */
    {0x56C19D04u, 3542161u}, /* movie/Tomy.h4m: 4 713 287 */
    {0x4C1648A0u, 3653850u}, /* movie/8ing.h4m: 4 869 589 */
    {0x543B695Cu, 3296082u}, /* movie/opening.h4m: 4 477 906 */
};

#define DVD_COMMAND_READ   1
#define DVD_ESTADO_FATAL   (-1)
#define DVD_ESTADO_FIN     0
#define DVD_ESTADO_OCUPADO 1
#define DVD_ESTADO_ESPERA  2
#define DVD_ESTADO_CERRADA 3
#define DVD_ESTADO_PAUSA   8
#define DVD_ESTADO_IGNORADA 9
#define DVD_ESTADO_CANCELADA 10
#define DVD_RESULT_CANCELADA (-3)
#define DVD_FICTICIO 1u /* «executing = &DummyCommandBlock»: la unidad está en un callback de fin; no se arranca otra orden */

typedef struct DISC_STRUCT DvdBloque { /* DVDCommandBlock de la consola (el mismo que ai.c) */
    gmem_u32 next;          /* 0x00 */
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
} DvdBloque;
GMEM_ASSERT_SIZE(DvdBloque, 0x30);

typedef struct DISC_STRUCT DvdLect {
    OSAlarm alarm;          /* 0x00 fin de la transferencia en curso */
    gmem_u32 executing;     /* 0x28 bloque en curso, DVD_FICTICIO o 0 */
    u32 canceling;          /* 0x2C Canceling */
    gmem_u32 cancel_cb;     /* 0x30 CancelCallback (gfn_guest_of) */
    OSThreadQueue hilos;    /* 0x34 __DVDThreadQueue (DVDCancel) */
    u32 v_ini;              /* 0x3C modelo de la unidad (RKO (23/11/26 18:36) — T8.23 (C)): la lectura adelantada va de v_ini… */
    gmem_u32 cola[4][2];    /* 0x40 WaitingQueue: {primero, último} por prioridad 0-3, enlazadas por next/prev */
    u32 v_fin;              /* 0x60 …a v_fin (exclusivo; 0 = la unidad no ha leído nada) */
    u32 pad;                /* 0x64 */
    OSTime t_ini;           /* 0x68 empieza a leer v_ini a esta hora (el fin de la orden anterior)… */
    OSTime t_fin;           /* 0x70 …y tiene hasta v_fin a esta (0x70-0x7F: GOS_STATE + 0x5F0-0x5FF, libres hasta T8.23) */
    u32 pad2[2];            /* 0x78 */
} DvdLect;
GMEM_ASSERT_SIZE(DvdLect, 0x80);

typedef void (*DvdCBCallback)(s32 result, void* block);
typedef void (*DvdCallback)(s32 result, DVDFileInfo* fi);

static DvdLect* lect(void) { return DP(DvdLect, DVD_LECT_STATE); }

/* RKO (23/11/26 22:02) — T8.24 (C): una lectura SIN callback (DVDReadPrio: la cola FTSK del título, la demo, los combates…) mueve la cabeza a otro sitio
 * del disco y la unidad deja de leer por delante donde estaba: la lectura adelantada de la última lectura con callback ya no vale. Sin esto,
 * tras la apertura la caché seguía con el principio de Tomy.h4m (empieza justo donde acaba opening.h4m) y la 2.ª escena 1 (vuelta de la
 * demo) salía 5013 frames en el port frente a 5039 en Dolphin (hallazgo de B en T8.24: Tomy a +28 en vez de +50). Se vuelve al estado del
 * arranque (v_fin = 0: «la unidad no ha leído nada»): la siguiente lectura con callback busca (busca_ticks: DVD_PRIMERA del fichero, medida
 * en Dolphin también tras lecturas de otros ficheros). Estas lecturas siguen siendo instantáneas y no se modelan (lo de siempre). Sin
 * vídeos no hay lecturas con callback y v_fin es siempre 0: no se escribe NADA (la simulación de los 75 escenarios no cambia). */
static void lect_sin_cb(void) {
    DvdLect* l = lect();

    if (l->v_fin != 0) l->v_fin = 0;
}

void gos_dvd_reset(void) { memset(lect(), 0, sizeof(DvdLect)); }

static void lect_fin(OSAlarm* alarm, void* context);

/* Como OSPanic en el SDK de release (detiene la consola) */
static void dvd_panic(int line, const char* msg) {
    fprintf(stderr, "dvdfs.c:%d: %s\n", line, msg);
    abort();
}

static void cola_meter(DvdLect* l, DvdBloque* b, s32 prio) {
    b->next = 0;
    b->prev = l->cola[prio][1];
    if (l->cola[prio][1]) DP(DvdBloque, l->cola[prio][1])->next = GADDR(b);
    else l->cola[prio][0] = GADDR(b);
    l->cola[prio][1] = GADDR(b);
}

/* __DVDDequeueWaitingQueue: 1 si estaba en alguna cola */
static int cola_sacar(DvdLect* l, DvdBloque* b) {
    for (int p = 0; p < 4; p++)
        for (gmem_u32 n = l->cola[p][0]; n; n = DP(DvdBloque, n)->next) {
            if (n != GADDR(b)) continue;
            if (b->prev) DP(DvdBloque, b->prev)->next = b->next;
            else l->cola[p][0] = b->next;
            if (b->next) DP(DvdBloque, b->next)->prev = b->prev;
            else l->cola[p][1] = b->prev;
            b->next = b->prev = 0;
            return 1;
        }
    return 0;
}

/* compara punteros del host, sin GADDR: DVDClose también recibe DVDFileInfo de la pila del host (herramientas del port, slib_file) */
static int en_vuelo(const DvdLect* l, const void* block) {
    if (l->executing > DVD_FICTICIO && (const void*)DP(DvdBloque, l->executing) == block) return 1;
    for (int p = 0; p < 4; p++)
        for (gmem_u32 n = l->cola[p][0]; n; n = DP(DvdBloque, n)->next)
            if ((const void*)DP(DvdBloque, n) == block) return 1;
    return 0;
}

/* RKO (23/11/26 18:36) — T8.23 (C): un bloque leído del disco (ver DVD_BLQ_A) */
static OSTime blq_ticks(u32 b) { return (OSTime)((DVD_BLQ_A - DVD_BLQ_B * (b >> 20)) / DVD_BLQ_DEN); }

static OSTime busca_ticks(u32 o) {
    for (u32 i = 0; i < sizeof(DVD_PRIMERA) / sizeof(DVD_PRIMERA[0]); i++)
        if (DVD_PRIMERA[i].inicio == o) return (OSTime)DVD_PRIMERA[i].ticks;
    return (OSTime)DVD_BUSCA;
}

/* RKO (23/11/26 18:36) — T8.23 (C): la hora de fin de la lectura [o, o+n) que empieza ahora (modelo de la unidad: ver DVD_BLQ). Bloque a bloque: en la caché
 * (lo que la lectura adelantada tiene YA: proporcional al tiempo desde t_ini, en bloques enteros), transferencia; si no, del disco donde está la
 * cabeza (al final de lo leído) o, si no está ahí, búsqueda. Después la unidad sigue leyendo por delante desde el fin de la orden. Enteros: los
 * productos caben en 64 bits (tiempo < t_fin − t_ini ≈ 12 M por 1 MiB). */
static OSTime lect_fin_hora(DvdLect* l, u32 o, u32 n) {
    OSTime t = OSGetTime(), dur = DVD_TRANSF_FIJA;
    u32 b0 = o & ~(DVD_BLQ - 1u), b = b0, pos = o, quedan = n, en_cache = 0, c_ini = 0, c_fin = 0, cabeza = 0, b_fin;
    int busca = 0;

    if (l->v_fin != 0) {
        c_ini = l->v_fin > DVD_CACHE ? l->v_fin - DVD_CACHE : 0;
        if (t >= l->t_fin) c_fin = l->v_fin;
        else c_fin = (l->v_ini + (u32)((u64)(t - l->t_ini) * (l->v_fin - l->v_ini) / (u64)(l->t_fin - l->t_ini))) & ~(DVD_BLQ - 1u);
        cabeza = c_fin;
        if (b0 < c_ini) c_ini = c_fin = 0; /* leer por detrás de la caché la vacía (la cabeza sigue donde estaba) */
    }
    while (quedan != 0) {
        u32 trozo = DVD_BLQ - (pos & (DVD_BLQ - 1u));
        if (trozo > quedan) trozo = quedan;
        if (b >= c_ini && b < c_fin) en_cache += trozo;
        else {
            if (b != cabeza) busca = 1;
            else dur += blq_ticks(b);
            cabeza = b + DVD_BLQ;
        }
        pos += trozo, quedan -= trozo, b += DVD_BLQ;
    }
    dur += (OSTime)((u64)en_cache * DVD_TRANSF_NUM / DVD_TRANSF_DEN);
    if (busca) dur += busca_ticks(o);
    /* la lectura adelantada: desde el bloque siguiente al último (o desde donde iba, si ya lo había pasado) hasta 1 MiB por delante */
    b_fin = b;
    l->v_fin = b_fin + DVD_CACHE - 2u * DVD_BLQ;
    l->v_ini = b_fin >= c_fin ? b_fin : c_fin;
    if (l->v_ini > l->v_fin) l->v_ini = l->v_fin;
    l->t_ini = t + dur;
    l->t_fin = l->t_ini;
    for (b = l->v_ini; b < l->v_fin; b += DVD_BLQ) l->t_fin += blq_ticks(b);
    return t + dur;
}

/* stateReady + stateBusy: la primera de la cola de más prioridad pasa a ejecutarse; sin ninguna, la unidad queda libre */
static void lect_arrancar(DvdLect* l) {
    for (int p = 0; p < 4; p++) {
        if (!l->cola[p][0]) continue;
        DvdBloque* b = DP(DvdBloque, l->cola[p][0]);
        l->cola[p][0] = b->next;
        if (b->next) DP(DvdBloque, b->next)->prev = 0;
        else l->cola[p][1] = 0;
        b->next = b->prev = 0;
        l->executing = GADDR(b);
        b->state = DVD_ESTADO_OCUPADO;
        b->currTransferSize = b->length;
        OSCreateAlarm(&l->alarm);
        OSSetAlarm(&l->alarm, lect_fin_hora(l, b->offset, b->length) - OSGetTime(), lect_fin);
        return;
    }
    l->executing = 0;
}

/* manejador de la alarma (contexto de interrupción, como cbForStateBusy): fin de la transferencia en curso */
static void lect_fin(OSAlarm* alarm, void* context) {
    DvdLect* l = lect();
    DvdBloque* b = l->executing > DVD_FICTICIO ? DP(DvdBloque, l->executing) : NULL;
    s32 result;

    (void)alarm, (void)context;
    if (b == NULL) return;
    l->executing = DVD_FICTICIO;
    if (iso_fd >= 0 && pread(iso_fd, DP(void, b->addr), b->currTransferSize, (off_t)b->offset) == (ssize_t)b->currTransferSize) {
        b->transferredSize += b->currTransferSize;
        if (l->canceling) { /* DVDLowBreak pendiente: la transferencia acabó y en esta interrupción se cancela */
            gmem_u32 ccb = l->cancel_cb;
            l->canceling = 0;
            b->state = DVD_ESTADO_CANCELADA;
            if (b->callback) GFNCALL(DvdCBCallback, b->callback)(DVD_RESULT_CANCELADA, (void*)b);
            if (ccb) GFNCALL(DvdCBCallback, ccb)(0, (void*)b);
            lect_arrancar(l);
            return;
        }
        b->state = DVD_ESTADO_FIN;
        result = (s32)b->transferredSize;
    } else {
        fprintf(stderr, "dvd: no se pudo leer 0x%X B en 0x%08X de la ISO\n", (unsigned)b->currTransferSize, (unsigned)b->offset);
        l->canceling = 0;
        b->state = DVD_ESTADO_FATAL;
        result = -1;
    }
    if (b->callback) GFNCALL(DvdCBCallback, b->callback)(result, (void*)b);
    lect_arrancar(l);
}

BOOL DVDReadAbsAsyncPrio(void* block, void* addr, s32 length, s32 offset, DvdCBCallback callback, s32 prio) {
    DvdLect* l = lect();
    DvdBloque* b = (DvdBloque*)block;
    int e;

    if (prio < 0 || prio > 3) dvd_panic(0, "DVDReadAbsAsyncPrio(): prioridad fuera de 0-3"); /* el SDK indexaría fuera de WaitingQueue */
    b->command = DVD_COMMAND_READ;
    b->addr = GADDR(addr);
    b->length = (u32)length;
    b->offset = (u32)offset;
    b->transferredSize = 0;
    b->callback = GFNU(callback);
    e = OSDisableInterrupts();
    b->state = DVD_ESTADO_ESPERA;
    cola_meter(l, b, prio);
    if (!l->executing) lect_arrancar(l);
    OSRestoreInterrupts(e);
    return TRUE;
}

/* dvdfs.c: fin de la lectura → callback del fichero (fi->callback) con (resultado, fi) */
void cbForReadAsync(s32 result, void* block) {
    DVDFileInfo* fi = block;
    if (fi->callback) GFNCALL(DvdCallback, fi->callback)(result, fi);
}

BOOL DVDReadAsyncPrio(DVDFileInfo* fi, void* addr, s32 length, s32 offset, void* cb, s32 prio) {
    if (cb == NULL) return DVDReadPrio(fi, addr, length, offset, prio) >= 0; /* FTSK: lo de siempre (cabecera) */
    if (offset < 0 || (u32)offset > fi->length) dvd_panic(750, "DVDReadAsync(): specified area is out of the file  ");
    if (offset + length < 0 || (u32)(offset + length) >= fi->length + 32u)
        dvd_panic(756, "DVDReadAsync(): specified area is out of the file  ");
    fi->callback = GFNU(cb);
    DVDReadAbsAsyncPrio(fi->cb, addr, length, (s32)(fi->startAddr + (u32)offset), cbForReadAsync, prio);
    return TRUE;
}

/* sin OSDisableInterrupts (cabecera de la sección) */
s32 DVDGetCommandBlockStatus(DVDFileInfo* fi) {
    s32 st = ((const DvdBloque*)(const void*)fi->cb)->state;
    return st == DVD_ESTADO_CERRADA ? DVD_ESTADO_OCUPADO : st;
}

s32 DVDGetDriveStatus(void) {
    const DvdLect* l = lect();
    s32 st;

    if (l->executing <= DVD_FICTICIO) return 0;
    st = DP(DvdBloque, l->executing)->state;
    return st == DVD_ESTADO_CERRADA ? DVD_ESTADO_OCUPADO : st;
}

BOOL DVDCancelAsync(void* block, DvdCBCallback callback) {
    DvdLect* l = lect();
    DvdBloque* b = (DvdBloque*)block;
    int e = OSDisableInterrupts();

    switch (b->state) {
    case DVD_ESTADO_FATAL:
    case DVD_ESTADO_FIN:
    case DVD_ESTADO_CANCELADA:
        if (callback) callback(0, block);
        break;
    case DVD_ESTADO_OCUPADO:
        if (l->canceling) {
            OSRestoreInterrupts(e);
            return FALSE;
        }
        l->canceling = 1;
        l->cancel_cb = GFNU(callback);
        /* DVDLowBreak (orden 1 o 4): lo atiende lect_fin al acabar la transferencia */
        break;
    case DVD_ESTADO_ESPERA:
        cola_sacar(l, b);
        b->state = DVD_ESTADO_CANCELADA;
        if (b->callback) GFNCALL(DvdCBCallback, b->callback)(DVD_RESULT_CANCELADA, block);
        if (callback) callback(0, block);
        break;
    case DVD_ESTADO_PAUSA:
    case DVD_ESTADO_IGNORADA:
        break;
    default: /* 3-7, 11: tapa, disco y motor; la unidad del port no llega nunca a ellos */
        fprintf(stderr, "dvd: DVDCancelAsync con el bloque en el estado %d (no existe en el port)\n", (int)b->state);
        abort();
    }
    OSRestoreInterrupts(e);
    return TRUE;
}

void cbForCancelSync(s32 result, void* block) {
    (void)result, (void)block;
    OSWakeupThread(&lect()->hilos);
}

s32 DVDCancel(void* block) {
    DvdBloque* b = (DvdBloque*)block;
    int e;

    if (!DVDCancelAsync(block, cbForCancelSync)) return -1;
    e = OSDisableInterrupts();
    while (b->state != DVD_ESTADO_FATAL && b->state != DVD_ESTADO_FIN && b->state != DVD_ESTADO_CANCELADA)
        OSSleepThread(&lect()->hilos); /* el estado 3 (con sus órdenes) del SDK no existe en el port */
    OSRestoreInterrupts(e);
    return 0;
}

/* RKO (22/11/26 23:44) — T8.19 (A): el SDK (0x8016F764) hace DVDCancel(fi) y devuelve TRUE. Aquí solo si el bloque está en la cola de lecturas
 * asíncronas (en curso o esperando); si no, nada, como hasta T8.18: DVDCancel de un bloque terminado solo llama a cbForCancelSync, pero
 * rehabilitar interrupciones gasta busy ticks y movería la simulación de hoy (FTSK, slib_file y el DTK cierran a menudo). */
BOOL DVDClose(DVDFileInfo* fi) {
    if (en_vuelo(lect(), fi->cb)) DVDCancel(fi->cb);
    return TRUE;
}
