/* RKO (22/11/26 23:46) — T8.19 (A): el disco del vídeo (port/src/os/dvd.c): lecturas asíncronas con callback por una OSAlarm en tiempo virtual,
 * DVDCancel(Async), DVDGetCommandBlockStatus y DVDGetDriveStatus, con el FST y los datos de la ISO (movie/Tomy.h4m, el primer vídeo):
 *   - cb == NULL (FTSK): lo de siempre: lee en el acto, el tiempo no avanza (ni con busy ticks), ni el bloque ni DvdLect (GOS_STATE+0x580)
 *     cambian; DVDGetCommandBlockStatus, DVDGetDriveStatus y DVDClose tampoco mueven el tiempo con busy ticks;
 *   - con callback: el bloque como el SDK (orden 1, offset absoluto, estado 2 → 1), el búfer intacto hasta el final, el callback al tick
 *     exacto (emisión + L) con el resultado = bytes, dentro de él el bloque a 0 y la unidad «libre» (bloque ficticio), datos = la ISO;
 *   - encadenadas desde el callback (el anillo del vídeo): una cada L, sin recursión (dentro del callback la nueva espera, estado 2);
 *   - prioridades: 4 colas, la de número más bajo primero y FIFO dentro de cada una;
 *   - cancelar una que espera: callback(−3) y luego el de la cancelación (0), en el acto, estado 10; la que está en curso sigue;
 *   - cancelar la que está en curso: TRUE y una segunda cancelación FALSE; al acabar la transferencia (sus datos llegan) callback(−3),
 *     el de la cancelación (0), estado 10, y arranca la siguiente; DVDCancel de una terminada devuelve 0 sin esperar;
 *   - DVDCancel síncrono de la que está en curso: el hilo duerme y vuelve justo al acabar (emisión + L), con 0;
 *   - DVDClose: de una que espera, la cancela en el acto; de la que está en curso, espera a su fin cancelada;
 *   - DVDGetCommandBlockStatus: el estado del bloque con 3 → 1;
 *   - dos ejecuciones dan el mismo registro (determinista).
 * RKO (22/11/26 23:54) — T8.19 (A): la duración de cada lectura es la del modelo de la unidad de dvd.c (medidas de D en Dolphin): búsqueda 3 600 000 si no
 * sigue a la anterior, lectura del disco a 12,07 ticks por byte, transferencia 26 113 + 1,22552 por byte; las horas esperadas van escritas a
 * mano (4 786 529 = búsqueda + 0x18000 B; el anillo, una cada 1 186 529 del disco; 146 586 y 49 211 en régimen, como Dolphin). Las horas del
 * registro son relativas al principio de cada bloque de la prueba.
 * RKO (23/11/26 18:45) — T8.23 (C): el modelo de la unidad de dvd.c cambia (bloques de 32 KiB, lectura adelantada de 1 MiB, 1.ª lectura de cada fichero
 * medida): las horas esperadas salen de su réplica independiente en Python (build/t823/c/py/esperado_test_dvd.py, sobre modelo_nuevo.py, que da
 * el error frente a las 479 de Dolphin), paso a paso como esta prueba. Lo que se prueba es lo mismo; cambian las cifras y que, con la caché de la
 * unidad, las lecturas repetidas del principio del fichero ya no buscan: las esperas que dependían de una búsqueda (cancelar en curso, DVDCancel
 * síncrono) se hacen ahora con una fracción de la duración de la lectura. DvdLect mide 0x80 (GOS_STATE + 0x580-0x5FF). */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/sdk.h"
#include "guestmem.h"
#include "os/gos.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define BLK_CMD(fi)   U32((fi)->cb, 0x08)
#define BLK_STATE(fi) S32((fi)->cb, 0x0C)
#define BLK_OFF(fi)   U32((fi)->cb, 0x10)
#define BLK_LEN(fi)   U32((fi)->cb, 0x14)
#define BLK_ADDR(fi)  U32((fi)->cb, 0x18)
#define BLK_XFER(fi)  U32((fi)->cb, 0x20)

/* dvd.c (tipos del host) */
typedef void (*DVDCBCallback)(s32 result, void* block);
BOOL DVDCancelAsync(void* block, DVDCBCallback cb);
s32 DVDCancel(void* block);

/* RKO (23/11/26 18:45) — T8.23 (C): las duraciones del modelo de la unidad de dvd.c (réplica en Python: ver la cabecera) */
#define D1     4668490 /* 0x18000 B en +0x8000, la primera: búsqueda de un fichero sin medir (DVD_BUSCA) + 3 bloques del disco */
#define A0     4713287 /* el anillo: +0, la 1.ª de movie/Tomy.h4m (DVD_PRIMERA: la de Dolphin) */
#define A1     1202163 /* …las siguientes: el bloque a medias de la caché y 3 del disco (Dolphin: 1 202 186-1 201 683) */
#define R18848 49261   /* régimen: todo en la caché (Dolphin 49 212) */
#define R18    146583  /* (Dolphin, mediana 146 584) */
#define P1     3568337 /* 0x40 B al principio del fichero: por detrás de la caché → búsqueda (DVD_PRIMERA) */
#define P2     26254   /* 0x40 B del mismo bloque, ya en la caché */
#define C1     28684   /* 0x800 B en la caché */
#define K4     31192   /* 0x1000 B en la caché */
#define ESPERA 36000000 /* la unidad ha llenado su caché de sobra */
#define DTHREAD  0x80900000u
#define FIS      0x80904000u /* 6 DVDFileInfo de 0x40 */
#define BUF      0x80A00000u /* 6 búferes de 0x18000 */
#define BUFSZ    0x18000u
#define LECT     0x81FF0580u /* DvdLect */
#define RUTA     "movie/Tomy.h4m"

static DVDFileInfo* fi[6];
static u8* buf[6];
static u8* iso; /* el fichero entero, leído con DVDReadPrio */
static u32 iso_len;
static char registro[4096];
static int anillo_n;
static OSTime tb; /* principio del bloque de la prueba */

static void reg(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
static void reg(const char* fmt, ...) {
    size_t n = strlen(registro);
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(registro + n, sizeof(registro) - n, fmt, ap);
    va_end(ap);
}
static int cual(const void* f) {
    for (int i = 0; i < 6; i++)
        if (fi[i] == f) return i;
    return -1;
}
/* callback del fichero: (resultado, fi); apunta quién, resultado, hora, estado del bloque y de la unidad dentro */
static void cb_lect(s32 result, DVDFileInfo* f) {
    reg("R%d:%d@%lld/%d ", cual(f), (int)result, (long long)(OSGetTime() - tb), (int)(DVDGetCommandBlockStatus(f) * 10 + DVDGetDriveStatus()));
}
static void cb_cancel(s32 result, void* block) {
    reg("C%d:%d@%lld ", cual(block), (int)result, (long long)(OSGetTime() - tb));
}
static void cb_cancel2(s32 result, void* block) { reg("X%d:%d ", cual(block), (int)result); }
static void cb_mudo(s32 result, DVDFileInfo* f) { (void)result, (void)f; } /* RKO (23/11/26 22:12) — T8.24 (C): sin registro */
/* el anillo: cada callback pide la siguiente porción del mismo fichero (como fn_800CD95C → fn_800CD9F4) */
static void cb_anillo(s32 result, DVDFileInfo* f) {
    reg("A%d:%d@%lld", anillo_n, (int)result, (long long)(OSGetTime() - tb));
    CHECK(memcmp(buf[0], iso + (u32)anillo_n * BUFSZ, BUFSZ) == 0);
    if (++anillo_n < 4) {
        CHECK(DVDReadAsyncPrio(f, buf[0], BUFSZ, (s32)((u32)anillo_n * BUFSZ), (void*)cb_anillo, 2) == TRUE);
        reg("/%d", (int)DVDGetCommandBlockStatus(f)); /* espera (2): la unidad está en el callback */
    }
    strcat(registro, " ");
}

static void abrir_todo(void) {
    for (int i = 0; i < 6; i++) {
        memset(fi[i], 0, 0x40);
        CHECK(DVDOpen((char*)RUTA, fi[i]) == TRUE && fi[i]->length == iso_len);
        memset(buf[i], 0, BUFSZ);
    }
}

static void prueba(void) {
    OSTime t0;
    u8 antes_blk[0x30], antes_lect[0x80];

    registro[0] = 0;
    anillo_n = 0;
    abrir_todo();

    /* cb == NULL: lo de hasta T8.18, sin tiempo ni estado nuevo, también con busy ticks */
    gos_set_busy_ticks(1000);
    memcpy(antes_blk, fi[0]->cb, 0x30);
    memcpy(antes_lect, gmem_host(LECT), 0x80);
    t0 = OSGetTime();
    CHECK(DVDReadAsyncPrio(fi[0], buf[0], 0x8000, 0x100, NULL, 2) == TRUE);
    CHECK(memcmp(buf[0], iso + 0x100, 0x8000) == 0);
    CHECK(DVDGetCommandBlockStatus(fi[0]) == 0 && DVDGetDriveStatus() == 0 && DVDClose(fi[0]) == TRUE);
    CHECK(OSGetTime() == t0 && fi[0]->callback == 0);
    CHECK(memcmp(antes_blk, fi[0]->cb, 0x30) == 0 && memcmp(antes_lect, gmem_host(LECT), 0x80) == 0);
    gos_set_busy_ticks(0);
    memset(buf[0], 0, BUFSZ);

    /* una lectura con callback (la primera: búsqueda): hora exacta */
    tb = t0 = OSGetTime();
    CHECK(DVDReadAsyncPrio(fi[1], buf[1], BUFSZ, 0x8000, (void*)cb_lect, 2) == TRUE);
    CHECK(BLK_CMD(fi[1]) == 1 && BLK_OFF(fi[1]) == fi[1]->startAddr + 0x8000 && BLK_LEN(fi[1]) == BUFSZ && BLK_ADDR(fi[1]) == BUF + BUFSZ);
    CHECK(BLK_XFER(fi[1]) == 0 && fi[1]->callback == GFNU(cb_lect));
    CHECK(DVDGetCommandBlockStatus(fi[1]) == 1 && DVDGetDriveStatus() == 1);
    gos_advance(D1 - 1);
    CHECK(registro[0] == 0 && buf[1][0] == 0 && buf[1][BUFSZ - 1] == 0 && DVDGetCommandBlockStatus(fi[1]) == 1);
    gos_advance(1);
    CHECK(OSGetTime() == t0 + D1 && memcmp(buf[1], iso + 0x8000, BUFSZ) == 0);
    CHECK(DVDGetCommandBlockStatus(fi[1]) == 0 && DVDGetDriveStatus() == 0 && BLK_XFER(fi[1]) == BUFSZ);
    strcat(registro, "| ");

    /* el anillo: 4 encadenadas desde el callback (0 no sigue a la anterior: búsqueda; luego seguidas, cada una espera al disco) */
    tb = t0 = OSGetTime();
    CHECK(DVDReadAsyncPrio(fi[0], buf[0], BUFSZ, 0, (void*)cb_anillo, 2) == TRUE);
    gos_advance(A0 + 3 * A1 - 1);
    CHECK(anillo_n == 3 && DVDGetCommandBlockStatus(fi[0]) == 1);
    gos_advance(1);
    CHECK(anillo_n == 4 && DVDGetCommandBlockStatus(fi[0]) == 0 && DVDGetDriveStatus() == 0);
    /* régimen: mucho después, la siguiente seguida ya está en la unidad: solo la transferencia (con su tamaño) */
    gos_advance(ESPERA);
    tb = t0 = OSGetTime();
    CHECK(DVDReadAsyncPrio(fi[0], buf[0], 18848, (s32)(4 * BUFSZ), (void*)cb_lect, 2) == TRUE);
    gos_advance(R18848);
    CHECK(OSGetTime() - t0 == R18848 && DVDGetCommandBlockStatus(fi[0]) == 0 && memcmp(buf[0], iso + 4 * BUFSZ, 18848) == 0);
    gos_advance(ESPERA);
    tb = t0 = OSGetTime();
    CHECK(DVDReadAsyncPrio(fi[0], buf[0], BUFSZ, (s32)(4 * BUFSZ + 18848), (void*)cb_lect, 2) == TRUE);
    gos_advance(R18);
    CHECK(OSGetTime() - t0 == R18 && DVDGetCommandBlockStatus(fi[0]) == 0);
    strcat(registro, "| ");

    /* prioridades: A (2) en curso; luego B (3), C (1), D (2), E (1) → A, C, E, D, B (A busca; las demás, del mismo bloque, salen de la caché) */
    abrir_todo();
    tb = OSGetTime();
    DVDReadAsyncPrio(fi[1], buf[1], 0x40, 0, (void*)cb_lect, 2);
    DVDReadAsyncPrio(fi[2], buf[2], 0x40, 0x40, (void*)cb_lect, 3);
    DVDReadAsyncPrio(fi[3], buf[3], 0x40, 0x80, (void*)cb_lect, 1);
    DVDReadAsyncPrio(fi[4], buf[4], 0x40, 0xC0, (void*)cb_lect, 2);
    DVDReadAsyncPrio(fi[5], buf[5], 0x40, 0x100, (void*)cb_lect, 1);
    CHECK(DVDGetCommandBlockStatus(fi[1]) == 1 && DVDGetCommandBlockStatus(fi[2]) == 2 && DVDGetCommandBlockStatus(fi[5]) == 2);
    gos_advance(ESPERA);
    for (int i = 1; i < 6; i++) CHECK(memcmp(buf[i], iso + (u32)(i - 1) * 0x40, 0x40) == 0);
    strcat(registro, "| ");

    /* cancelar la que espera: en el acto; la que está en curso sigue */
    abrir_todo();
    tb = t0 = OSGetTime();
    DVDReadAsyncPrio(fi[1], buf[1], 0x800, 0, (void*)cb_lect, 2);
    DVDReadAsyncPrio(fi[2], buf[2], 0x800, 0x800, (void*)cb_lect, 2);
    CHECK(DVDCancelAsync(fi[2]->cb, cb_cancel) == TRUE && DVDGetCommandBlockStatus(fi[2]) == 10 && OSGetTime() == t0);
    CHECK(DVDCancelAsync(fi[2]->cb, cb_cancel2) == TRUE); /* ya cancelada: cb(0) */
    gos_advance(ESPERA);
    CHECK(buf[2][0] == 0 && memcmp(buf[1], iso, 0x800) == 0);
    strcat(registro, "| ");

    /* cancelar la que está en curso: acaba la transferencia y entonces −3; la segunda cancelación, FALSE; luego la siguiente */
    abrir_todo();
    tb = t0 = OSGetTime();
    DVDReadAsyncPrio(fi[1], buf[1], BUFSZ, 0x10000, (void*)cb_lect, 2);
    DVDReadAsyncPrio(fi[2], buf[2], 0x40, 0, (void*)cb_lect, 2);
    gos_advance(R18 / 2);
    CHECK(DVDCancelAsync(fi[1]->cb, cb_cancel) == TRUE && DVDGetCommandBlockStatus(fi[1]) == 1);
    CHECK(DVDCancelAsync(fi[1]->cb, cb_cancel2) == FALSE);
    gos_advance(R18 - R18 / 2 - 1);
    CHECK(DVDGetCommandBlockStatus(fi[1]) == 1);
    gos_advance(1);
    CHECK(OSGetTime() == t0 + R18 && DVDGetCommandBlockStatus(fi[1]) == 10 && DVDGetCommandBlockStatus(fi[2]) == 1);
    CHECK(memcmp(buf[1], iso + 0x10000, BUFSZ) == 0 && BLK_XFER(fi[1]) == BUFSZ); /* los datos llegaron */
    CHECK(DVDCancel(fi[1]->cb) == 0 && OSGetTime() == t0 + R18); /* terminada: sin esperar */
    gos_advance(P1);
    strcat(registro, "| ");

    /* DVDCancel síncrono: el hilo duerme hasta el fin de la transferencia */
    abrir_todo();
    tb = t0 = OSGetTime();
    DVDReadAsyncPrio(fi[3], buf[3], 0x1000, 0, (void*)cb_lect, 2);
    gos_advance(K4 / 3);
    CHECK(DVDCancel(fi[3]->cb) == 0);
    CHECK(OSGetTime() == t0 + K4 && DVDGetCommandBlockStatus(fi[3]) == 10 && DVDGetDriveStatus() == 0);
    strcat(registro, "| ");

    /* DVDClose: la que espera, en el acto; la que está en curso, al acabar */
    abrir_todo();
    tb = t0 = OSGetTime();
    DVDReadAsyncPrio(fi[4], buf[4], 0x1000, 0, (void*)cb_lect, 2);
    DVDReadAsyncPrio(fi[5], buf[5], 0x1000, 0x1000, (void*)cb_lect, 2);
    CHECK(DVDClose(fi[5]) == TRUE && OSGetTime() == t0 && DVDGetCommandBlockStatus(fi[5]) == 10);
    CHECK(DVDClose(fi[4]) == TRUE && OSGetTime() == t0 + K4 && DVDGetCommandBlockStatus(fi[4]) == 10);
    CHECK(DVDGetDriveStatus() == 0);

    /* estado 3 → 1 */
    BLK_STATE(fi[0]) = 3;
    CHECK(DVDGetCommandBlockStatus(fi[0]) == 1);
    BLK_STATE(fi[0]) = -1;
    CHECK(DVDGetCommandBlockStatus(fi[0]) == -1);
    BLK_STATE(fi[0]) = 0;

    /* RKO (23/11/26 22:12) — T8.24 (C): una lectura SIN callback invalida la lectura adelantada (dvd.c, lect_sin_cb): la siguiente con callback,
     * contigua a la anterior, ya no sale de la caché sino que busca. Control: la misma secuencia sin la lectura de en medio sale de la caché.
     * (Fuera del registro: cb_mudo.) */
    {
        OSTime d_cache, d_busca;

        abrir_todo();
        DVDReadAsyncPrio(fi[0], buf[0], 0x40, 0, (void*)cb_mudo, 2);
        gos_advance(ESPERA);
        t0 = OSGetTime();
        DVDReadAsyncPrio(fi[0], buf[0], 0x40, 0x40, (void*)cb_mudo, 2);
        while (DVDGetCommandBlockStatus(fi[0]) != 0) gos_advance(1000);
        d_cache = OSGetTime() - t0;
        gos_advance(ESPERA);
        CHECK(DVDReadPrio(fi[1], buf[1], 0x40, 0, 2) == 0x40); /* sin callback, otro fichero */
        t0 = OSGetTime();
        DVDReadAsyncPrio(fi[0], buf[0], 0x40, 0x80, (void*)cb_mudo, 2);
        while (DVDGetCommandBlockStatus(fi[0]) != 0) gos_advance(1000);
        d_busca = OSGetTime() - t0;
        CHECK(memcmp(buf[0], iso + 0x80, 0x40) == 0);
        CHECK(d_cache < 200000 && d_busca > 1000000);
        printf("lectura sin callback: de la caché %lld ticks; tras ella, búsqueda %lld\n", (long long)d_cache, (long long)d_busca);
    }
}

int main(int argc, char** argv) {
    static char r1[4096];
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "strict", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0 || gos_dvd_mount(argv[1]) != 0) return 1;
    for (int i = 0; i < 6; i++) {
        fi[i] = (DVDFileInfo*)gmem_host(FIS + 0x40u * (u32)i);
        buf[i] = (u8*)gmem_host(BUF + BUFSZ * (u32)i);
    }
    {
        DVDFileInfo f;
        CHECK(DVDOpen((char*)RUTA, &f) == TRUE);
        iso_len = f.length;
        iso = malloc(iso_len + 32);
        CHECK(iso && DVDReadPrio(&f, iso, (s32)iso_len, 0, 2) == (s32)iso_len);
    }
    for (int k = 0; k < 2; k++) {
        memset(gmem_host(DTHREAD), 0, 0x3000);
        memset(gmem_host(LECT), 0xA5, 0x80);
        gos_init(DTHREAD); /* tiempo virtual a 0, sin alarmas; DvdLect a 0 */
        CHECK(((u8*)gmem_host(LECT))[0] == 0 && ((u8*)gmem_host(LECT))[0x7F] == 0);
        gos_run_main(prueba);
        printf("registro %d: %s\n", k + 1, registro);
        if (k == 0) strcpy(r1, registro);
    }
    CHECK(strcmp(r1, registro) == 0); /* determinista */
    /* el registro esperado (horas relativas al principio de cada bloque, escritas a mano: ver la cabecera) */
    CHECK(strcmp(registro,
                 "R1:98304@4668490/0 | A0:98304@4713287/2 A1:98304@5915450/2 A2:98304@7117613/2 A3:98304@8319776 R0:18848@49261/0 "
                 "R0:98304@146583/0 | R1:64@3568337/0 R3:64@3594591/0 R5:64@3620845/0 R4:64@3647099/0 R2:64@3673353/0 | "
                 "R2:-3@0/101 C2:0@0 X2:0 R1:2048@28684/0 | R1:-3@146583/100 C1:0@146583 R2:64@3714920/0 | R3:-3@31192/100 | "
                 "R5:-3@0/101 R4:-3@31192/100 ") == 0);
    free(iso);
    printf("test_dvd: %s\n", fails ? "FALLO" : "OK");
    gos_dvd_unmount();
    gmem_shutdown();
    return fails != 0;
}
