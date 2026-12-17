/* RKO (15/11/26 14:28) — T8.4 (A): la prueba común de la tarjeta (A: la API del CARD del SDK, port/src/os/card/; B añade sus casos del
 * dispositivo). Sobre el DOL de la ISO (boot_from_iso: __CARDPermMask, __CARDVendorID, el ID del disco en 0x80000000) y el SO del port en
 * tiempo virtual, con SCON4_TARJETA=ref fijada por gos_tarjeta_fijar (la tarjeta de referencia de B, en memoria):
 *   - montar (pasa por el desbloqueo), bloques libres, crear (y EXIST, NAMETOOLONG, tamaño no múltiplo = FATAL sin soltar el bloque),
 *     escribir y leer 2 sectores, Get/SetStatus (offsets de icono y banner, hora virtual), cerrar, abrir (y NOFILE), comprobar, serie,
 *     llenar la tarjeta (INSSPACE y NOENT), borrar (bloques devueltos), formatear y volver a montar (vacía), desmontar;
 *   - la misma secuencia dos veces: la misma imagen byte a byte, la misma área de trabajo y las mismas horas virtuales de cada callback.
 * El CARD no tiene «renombrar» en el DOL (CARDRename no está): no se prueba. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/sdk.h"
#include "guestmem.h"
#include "os/card.h"
#include "os/gos.h"
#include "os/tarjeta.h"

typedef struct DISC_STRUCT CardU64v { u64 v; } CardU64v;

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define CHECKEQ(a, b)                                                                                                     \
    do {                                                                                                                  \
        long long _a = (long long)(a), _b = (long long)(b);                                                               \
        if (_a != _b) fprintf(stderr, "FALLO %s:%d: %s = %lld, esperado %lld\n", __FILE__, __LINE__, #a, _a, _b), fails++; \
    } while (0)

#define DTHREAD  0x80900000u
#define WORKAREA 0x80B00000u /* 40 KiB, alineada a 32 */
#define FINFO    0x80A00000u /* CARDFileInfo */
#define FINFO2   0x80A00040u
#define STAT     0x80A00100u /* CARDStat */
#define BUF      0x80C00000u /* 16 KiB */
#define BUF2     0x80C10000u
#define SECTOR   0x2000

/* lo que ve cada pasada (para comparar dos pasadas) */
#define MAXEV 4096
typedef struct Pasada {
    OSTime t[MAXEV];  /* hora de cada callback de la API */
    s32 r[MAXEV];     /* su resultado */
    int n;
    u8* img;          /* copia de la imagen al acabar */
    u32 len;
    u8 wa[CARD_WORKAREA_SIZE];
} Pasada;
static Pasada pas[2];
static Pasada* pa;
static int api_llamadas, det_llamadas;

static void cb_api(s32 chan, s32 result) {
    (void)chan;
    api_llamadas++;
    if (pa && pa->n < MAXEV) pa->t[pa->n] = OSGetTime(), pa->r[pa->n] = result, pa->n++;
}
static void cb_det(s32 chan, s32 result) { (void)chan, (void)result, det_llamadas++; }

/* espera a que acabe la operación en curso del canal; devuelve su resultado */
static s32 esperar(s32 chan) {
    int vueltas = 0;
    while (CARDGetResultCode(chan) == CARD_RESULT_BUSY && vueltas < 2000000) gos_advance(2000), vueltas++;
    return CARDGetResultCode(chan);
}

static CARDFileInfo* fi(u32 a) { return DP(CARDFileInfo, a); }
static u8* mem(u32 a) { return DP(u8, a); }

static void secuencia(void) {
    gs32 libres, ficheros, fileNo;
    gu16 enc, tam;
    gu32 sec;
    CardU64v serie;
    CARDStat* st = DP(CARDStat, STAT);
    CARDControl* card = card_block(0);
    CARDDir* dir;
    s32 r, antes_bloques;
    int i, n;
    OSTime t0;
    char nombre[40];

    CARDInit();
    CHECKEQ(CARDGetResultCode(0), CARD_RESULT_NOCARD);
    CHECKEQ(CARDProbe(0), 1);
    CHECKEQ(CARDProbe(1), 0);

    /* montar: id, fabricante, estado, desbloqueo, flashID a la SRAM, 5 bloques del sistema y verificación */
    r = CARDMountAsync(0, mem(WORKAREA), cb_det, cb_api);
    CHECK(r == CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECKEQ(card->attached, 1);
    CHECKEQ(card->mountStep, CARD_MAX_MOUNT_STEP);
    CHECKEQ(card->size, 0x80);
    CHECKEQ(card->sectorSize, SECTOR);
    CHECKEQ(card->cBlock, 2048);
    CHECKEQ(card->pageSize, 128);
    CHECK(card->currentDir == WORKAREA + 0x2000 || card->currentDir == WORKAREA + 0x4000);
    CHECK(card->currentFat == WORKAREA + 0x6000 || card->currentFat == WORKAREA + 0x8000);
    CHECKEQ(CARDGetWorkArea(0, (u16*)&enc), CARD_RESULT_READY);
    CHECKEQ(enc.v, CARD_ENCODE_SJIS);
    CHECKEQ(CARDGetSize(0, (u16*)&tam), CARD_RESULT_READY);
    CHECKEQ(tam.v, 0x80);
    CHECKEQ(CARDGetSectorSize(0, (u32*)&sec), CARD_RESULT_READY);
    CHECKEQ(sec.v, SECTOR);
    CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, (s32*)&ficheros), CARD_RESULT_READY);
    CHECKEQ(libres.v, 2043 * SECTOR);
    CHECKEQ(ficheros.v, 127);
    CHECKEQ(CARDGetSerialNo(0, (u64*)&serie), CARD_RESULT_READY);
    {
        u64 x = 0;
        for (i = 0; i < 4; i++) x ^= ((CardU64v*)(mem(WORKAREA) + 8 * i))->v;
        CHECK(serie.v == x);
    }
    CHECKEQ(CARDCheckAsync(0, cb_api), CARD_RESULT_READY); /* sin nada que reparar: acaba en el acto */
    CHECKEQ(CARDGetResultCode(0), CARD_RESULT_READY);

    /* crear */
    CHECKEQ(CARDCreateAsync(0, "un_nombre_demasiado_largo_para_la_tarjeta", 2 * SECTOR, fi(FINFO), cb_api),
            CARD_RESULT_NAMETOOLONG);
    t0 = OSGetTime();
    r = CARDCreateAsync(0, "SCON4_PRUEBA_sys", 2 * SECTOR, fi(FINFO), cb_api);
    CHECKEQ(r, CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECK(OSGetTime() > t0);
    CHECKEQ(fi(FINFO)->chan, 0);
    CHECKEQ(fi(FINFO)->fileNo, 0);
    CHECKEQ(fi(FINFO)->offset, 0);
    CHECKEQ(fi(FINFO)->iBlock, 5);
    dir = DP(CARDDir, card->currentDir);
    CHECK(memcmp((u8*)&dir[0], (u8*)mem(0x80000000u), 4) == 0);       /* gameName = el del disco */
    CHECK(memcmp((u8*)&dir[0] + 4, (u8*)mem(0x80000004u), 2) == 0);   /* company */
    CHECK(strcmp((char*)&dir[0] + 8, "SCON4_PRUEBA_sys") == 0);
    CHECKEQ(dir[0].length, 2);
    CHECKEQ(dir[0].startBlock, 5);
    CHECKEQ(dir[0].permission, 4);
    CHECKEQ(dir[0].iconSpeed, 1);
    CHECK(dir[0].time >= (u32)(t0 / OS_TIMER_CLOCK) && dir[0].time <= (u32)(OSGetTime() / OS_TIMER_CLOCK));
    CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, (s32*)&ficheros), CARD_RESULT_READY);
    CHECKEQ(libres.v, 2041 * SECTOR);
    CHECKEQ(ficheros.v, 126);
    CHECKEQ(CARDCreateAsync(0, "SCON4_PRUEBA_sys", 2 * SECTOR, fi(FINFO2), cb_api), CARD_RESULT_EXIST);
    CHECKEQ(CARDGetResultCode(0), CARD_RESULT_EXIST);
    /* tamaño no múltiplo del sector: FATAL y el bloque de control se queda ocupado (el SDK no lo suelta) */
    CHECKEQ(CARDCreateAsync(0, "OTRO", 100, fi(FINFO2), cb_api), CARD_RESULT_FATAL_ERROR);
    CHECKEQ(CARDGetResultCode(0), CARD_RESULT_BUSY);
    card->result = CARD_RESULT_READY; /* lo que haría un desmontaje; para seguir */

    /* escribir y leer los 2 sectores */
    for (i = 0; i < 2 * SECTOR; i++) mem(BUF)[i] = (u8)(i * 7 + (i >> 8));
    t0 = OSGetTime();
    CHECKEQ(CARDWriteAsync(fi(FINFO), mem(BUF), 2 * SECTOR, 0, cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECKEQ(CARDGetXferredBytes(0) >= 2 * SECTOR, 1);
    memset(mem(BUF2), 0, 2 * SECTOR);
    CHECKEQ(CARDReadAsync(fi(FINFO), mem(BUF2), 2 * SECTOR, 0, cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECK(memcmp(mem(BUF), mem(BUF2), 2 * SECTOR) == 0);
    /* una lectura de 512 B en el segundo sector */
    memset(mem(BUF2), 0, 512);
    CHECKEQ(CARDReadAsync(fi(FINFO), mem(BUF2), 512, SECTOR + 1024, cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECK(memcmp(mem(BUF) + SECTOR + 1024, mem(BUF2), 512) == 0);
    CHECKEQ(CARDReadAsync(fi(FINFO), mem(BUF2), 100, 0, cb_api), CARD_RESULT_FATAL_ERROR); /* no múltiplo de 512 */
    CHECKEQ(CARDReadAsync(fi(FINFO), mem(BUF2), 512, 2 * SECTOR, cb_api), CARD_RESULT_LIMIT);
    /* lo escrito está en la imagen: bloque 5 */
    {
        u32 len;
        u8* img = gos_tarjeta_imagen(0, &len);
        CHECK(img != NULL && len == 2048u * SECTOR);
        if (img) CHECK(memcmp(img + 5 * SECTOR, mem(BUF), 2 * SECTOR) == 0);
    }

    /* estado */
    CHECKEQ(CARDGetStatus(0, 0, st), CARD_RESULT_READY);
    CHECK(strcmp(st->fileName, "SCON4_PRUEBA_sys") == 0);
    CHECKEQ(st->length, 2 * SECTOR);
    CHECKEQ(st->iconAddr, 0xFFFFFFFFu);
    CHECKEQ(st->offsetBanner, 0xFFFFFFFFu);
    CHECKEQ(st->offsetData, 0);
    CHECKEQ(CARDGetStatus(0, 1, st), CARD_RESULT_NOFILE);
    CHECKEQ(CARDGetStatus(0, 127, st), CARD_RESULT_FATAL_ERROR);
    CHECKEQ(CARDGetStatus(0, 0, st), CARD_RESULT_READY);
    st->bannerFormat = CARD_STAT_BANNER_C8;
    st->iconAddr = 0;
    st->iconFormat = CARD_STAT_ICON_C8;          /* un icono CI8 */
    st->iconSpeed = CARD_STAT_SPEED_SLOW;
    st->commentAddr = 0x1C0 - 0x40;
    t0 = OSGetTime();
    CHECKEQ(CARDSetStatusAsync(0, 0, st, cb_api), CARD_RESULT_READY);
    CHECKEQ(st->offsetBanner, 0);
    CHECKEQ(st->offsetBannerTlut, 96 * 32);
    CHECKEQ(st->offsetIcon[0], 96 * 32 + 512);
    CHECKEQ(st->offsetIcon[1], 0xFFFFFFFFu);
    CHECKEQ(st->offsetIconTlut, 96 * 32 + 512 + 1024);
    CHECKEQ(st->offsetData, 96 * 32 + 512 + 1024 + 512);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    dir = DP(CARDDir, card->currentDir);
    CHECKEQ(dir[0].bannerFormat, CARD_STAT_BANNER_C8);
    CHECKEQ(dir[0].iconAddr, 0);
    CHECKEQ(dir[0].commentAddr, 0x1C0 - 0x40);
    CHECKEQ(dir[0].time, (u32)(t0 / OS_TIMER_CLOCK)); /* la hora virtual de la llamada */
    st->iconAddr = 600; /* ≥ 512: no vale */
    CHECKEQ(CARDSetStatusAsync(0, 0, st, cb_api), CARD_RESULT_FATAL_ERROR);

    /* cerrar, abrir */
    CHECKEQ(CARDClose(fi(FINFO)), CARD_RESULT_READY);
    CHECKEQ(fi(FINFO)->chan, -1);
    CHECKEQ(CARDOpen(0, "NO_EXISTE", fi(FINFO)), CARD_RESULT_NOFILE);
    CHECKEQ(CARDOpen(0, "SCON4_PRUEBA_sys", fi(FINFO)), CARD_RESULT_READY);
    CHECKEQ(fi(FINFO)->fileNo, 0);
    CHECKEQ(fi(FINFO)->iBlock, 5);
    CHECKEQ(CARDCheckAsync(0, cb_api), CARD_RESULT_READY);

    /* llenar: un fichero con todos los bloques libres menos uno, luego uno de 2 → INSSPACE; después ficheros de 1 bloque hasta NOENT */
    CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, NULL), CARD_RESULT_READY);
    antes_bloques = libres.v / SECTOR;
    CHECKEQ(CARDCreateAsync(0, "GRANDE", (u32)(antes_bloques - 1) * SECTOR, fi(FINFO2), cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECKEQ(CARDCreateAsync(0, "DOS", 2 * SECTOR, fi(FINFO2), cb_api), CARD_RESULT_INSSPACE);
    CHECKEQ(CARDCreateAsync(0, "UNO_0", SECTOR, fi(FINFO2), cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, (s32*)&ficheros), CARD_RESULT_READY);
    CHECKEQ(libres.v, 0);
    CHECKEQ(ficheros.v, 124);
    CHECKEQ(CARDCreateAsync(0, "UNO_1", SECTOR, fi(FINFO2), cb_api), CARD_RESULT_INSSPACE);
    CHECKEQ(CARDDeleteAsync(0, "GRANDE", cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECKEQ(CARDDeleteAsync(0, "GRANDE", cb_api), CARD_RESULT_NOFILE);
    n = 0;
    for (i = 1; i < 200; i++) {
        snprintf(nombre, sizeof nombre, "UNO_%d", i);
        r = CARDCreateAsync(0, nombre, SECTOR, fi(FINFO2), cb_api);
        if (r < 0) break;
        if (esperar(0) < 0) break;
        n++;
    }
    CHECKEQ(r, CARD_RESULT_NOENT);
    CHECKEQ(n, 125);
    CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, (s32*)&ficheros), CARD_RESULT_READY);
    CHECKEQ(ficheros.v, 0);
    CHECKEQ(libres.v, (antes_bloques - 1 - 125) * SECTOR);
    CHECKEQ(CARDCheckAsync(0, cb_api), CARD_RESULT_READY);

    /* borrar el de prueba: sus 2 bloques vuelven */
    CHECKEQ(CARDDeleteAsync(0, "SCON4_PRUEBA_sys", cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECKEQ(CARDOpen(0, "SCON4_PRUEBA_sys", fi(FINFO)), CARD_RESULT_NOFILE);
    CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, (s32*)&ficheros), CARD_RESULT_READY);
    CHECKEQ(libres.v, (antes_bloques + 1 - 125) * SECTOR);
    CHECKEQ(ficheros.v, 1);

    /* formatear: vacía; montar otra vez */
    CHECKEQ(CARDFormatAsync(0, cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, (s32*)&ficheros), CARD_RESULT_READY);
    CHECKEQ(libres.v, 2043 * SECTOR);
    CHECKEQ(ficheros.v, 127);
    CHECKEQ(CARDUnmount(0), CARD_RESULT_READY);
    CHECKEQ(card->attached, 0);
    CHECKEQ(CARDGetResultCode(0), CARD_RESULT_NOCARD);
    CHECKEQ(CARDMountAsync(0, mem(WORKAREA), cb_det, cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, (s32*)&ficheros), CARD_RESULT_READY);
    CHECKEQ(libres.v, 2043 * SECTOR);
    CHECKEQ(CARDGetWorkArea(0, (u16*)&enc), CARD_RESULT_READY);
    CHECKEQ(enc.v, CARD_ENCODE_SJIS);
    CHECKEQ(CARDUnmount(0), CARD_RESULT_READY);
    CHECKEQ(det_llamadas, 0); /* el desmontaje pedido no llama a la de extracción */
}

static void arrancar(void) {
    memset(gmem_host(DTHREAD), 0, 0x400);
    memset(gmem_host(0x80A00000u), 0, 0x300000);
    memset(gmem_host(CARD_BLOCK_ADDR), 0, 0x240);                 /* __CARDBlock y __CARDDiskNone (.bss) */
    memset(gmem_host(CARD_ENCODE_ADDR), 0, 4);                    /* __CARDEncode, __CARDFastMode (.sbss) */
    ((gu32*)gmem_host(0x800000F8u))->v = 162000000u;              /* reloj del bus, como boot.c */
    CHECK(gos_tarjeta_fijar(TARJETA_REF, NULL) == 0);
    gos_init(DTHREAD);
}

static void pasada(int k) {
    u32 len;
    u8* img;

    pa = &pas[k];
    memset(pa, 0, sizeof *pa);
    api_llamadas = det_llamadas = 0;
    arrancar();
    gos_run_main(secuencia);
    img = gos_tarjeta_imagen(0, &len);
    CHECK(img != NULL);
    if (img) {
        pa->img = malloc(len);
        memcpy(pa->img, img, len);
        pa->len = len;
    }
    memcpy(pa->wa, gmem_host(WORKAREA), CARD_WORKAREA_SIZE);
    pa = NULL;
}

/* RKO (15/11/26 14:31) — T8.4 (B): los casos del dispositivo (port/src/os/card_dispositivo.c), cada uno en su arranque:
 *   montaje a la hora EXACTA (desbloqueo 81 000 + 5 bloques × 16 segmentos × 39 509 ticks), flashID y su suma en la SRAM, la tarjeta queda
 *   desbloqueada (0x41); el formateo del SDK a la hora T deja los bloques 0-4 IGUALES a tarjeta_formatear(…, T) (el gemelo de tarjeta.py) y
 *   tarda 5 borrados + 320 páginas; el segundo montaje no desbloquea (80 × 39 509); sacar la tarjeta montada → la callback de extracción con
 *   NOCARD; «ninguna» → NOCARD; otro aparato → WRONGDEVICE; cabecera dañada → BROKEN; formateada en ANSI → ENCODING. */
static s32 b_r;
static int b_n, b_det;
static OSTime b_t;
static s32 b_det_r;
static void cb_b(s32 chan, s32 result) { (void)chan, b_n++, b_r = result, b_t = OSGetTime(); }
static void cb_b_det(s32 chan, s32 result) { (void)chan, b_det++, b_det_r = result; }
static int b_caso;
static const u8* b_img;
static u32 b_len;

static void b_secuencia(void) {
    CARDControl* card = card_block(0);
    OSTime t0;
    u32 len, i;
    u8 suma = 0;

    if (b_img) CHECK(gos_tarjeta_insertar(0, b_caso == 1 ? TARJETA_OTRO : TARJETA_MEMORIA, b_img, b_len) == 0);
    else if (b_caso == 1) CHECK(gos_tarjeta_insertar(0, TARJETA_OTRO, NULL, 0) == 0);
    CARDInit();
    b_n = b_det = 0;
    t0 = OSGetTime();
    switch (b_caso) {
    case 0: { /* montaje, formateo, segundo montaje, extracción */
        u8* img;
        u8* ref;
        OSSramEx* ex = DP(OSSramEx, 0x80244760u + 0x14u);
        CHECKEQ(CARDMountAsync(0, mem(WORKAREA), cb_b_det, cb_b), CARD_RESULT_READY);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        CHECKEQ(b_n, 1);
        CHECKEQ(b_t - t0, 81000 + 80 * 39509);
        CHECK(memcmp(ex->flashID[0], TARJETA_REF_FLASHID, 12) == 0);
        for (i = 0; i < 12; i++) suma = (u8)(suma + TARJETA_REF_FLASHID[i]);
        CHECKEQ(ex->flashIDCheckSum[0], (u8)~suma);
        CHECKEQ(((gu8*)gmem_host(0x81FF0480u + 0x29u))->v, 0x41);
        t0 = OSGetTime();
        CHECKEQ(CARDFormatAsync(0, cb_b), CARD_RESULT_READY);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        CHECKEQ(b_t - t0, 5 * 417 + 5 * 64 * 53078);
        img = gos_tarjeta_imagen(0, &len);
        ref = tarjeta_formatear(2043, CARD_ENCODE_SJIS, TARJETA_REF_FLASHID, t0, &len);
        CHECK(img && ref && memcmp(img, ref, 5 * SECTOR) == 0);
        free(ref);
        CHECKEQ(CARDUnmount(0), CARD_RESULT_READY);
        t0 = OSGetTime();
        CHECKEQ(CARDMountAsync(0, mem(WORKAREA), cb_b_det, cb_b), CARD_RESULT_READY);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        CHECKEQ(b_t - t0, 80 * 39509);
        CHECKEQ(b_det, 0);
        CHECKEQ(gos_tarjeta_insertar(0, TARJETA_VACIA, NULL, 0), 0);
        CHECKEQ(b_det, 1);
        CHECKEQ(b_det_r, CARD_RESULT_NOCARD);
        CHECKEQ(card->attached, 0);
        CHECKEQ(CARDGetResultCode(0), CARD_RESULT_NOCARD);
        CHECKEQ(CARDProbe(0), 0);
        break;
    }
    case 1: /* otro aparato */
        CHECKEQ(CARDProbe(0), 1);
        CHECKEQ(CARDMountAsync(0, mem(WORKAREA), cb_b_det, cb_b), CARD_RESULT_WRONGDEVICE);
        CHECKEQ(CARDGetResultCode(0), CARD_RESULT_WRONGDEVICE);
        break;
    case 2: /* ninguna */
        CHECKEQ(CARDProbe(0), 0);
        CHECKEQ(CARDMountAsync(0, mem(WORKAREA), cb_b_det, cb_b), CARD_RESULT_NOCARD);
        CHECKEQ(CARDGetResultCode(0), CARD_RESULT_NOCARD);
        break;
    default: /* 3 rota (BROKEN), 4 ANSI (ENCODING) */
        CHECKEQ(CARDMountAsync(0, mem(WORKAREA), cb_b_det, cb_b), CARD_RESULT_READY);
        CHECKEQ(esperar(0), b_caso == 3 ? CARD_RESULT_BROKEN : CARD_RESULT_ENCODING);
        CHECKEQ(b_n, 1);
        CHECKEQ(b_r, b_caso == 3 ? CARD_RESULT_BROKEN : CARD_RESULT_ENCODING);
        break;
    }
}

static void casos_b(void) {
    u32 len;
    u8* ref = tarjeta_formatear(2043, CARD_ENCODE_SJIS, TARJETA_REF_FLASHID, TARJETA_REF_HORA, &len);
    u8* ansi = tarjeta_formatear(2043, CARD_ENCODE_ANSI, TARJETA_REF_FLASHID, TARJETA_REF_HORA, &len);
    int c;

    ref[0x30] ^= 1; /* relleno de la cabecera: la suma ya no casa */
    for (c = 0; c < 5; c++) {
        b_caso = c;
        b_img = c == 3 ? ref : c == 4 ? ansi : NULL;
        b_len = len;
        arrancar();
        if (c == 2) {
            CHECK(gos_tarjeta_fijar(TARJETA_NINGUNA, NULL) == 0);
            gos_init(DTHREAD);
        }
        gos_run_main(b_secuencia);
    }
    free(ref);
    free(ansi);
}

/* RKO (15/11/26 15:30) — T8.4 (R): casos de la revisión, cada uno en su arranque, para lo que las dos pasadas y casos_b no tocaban (y para las
 * mutaciones que el ppcdiff de A no detectaba):
 *   0  __CARDSeek en el borde: leer y escribir hasta el último byte del fichero es READY (`<` → `<=` daría LIMIT); un byte más, LIMIT;
 *   1  permisos de __CARDIsWritable/__CARDIsReadable con la máscara abierta (0xFF): GLOBAL (0x20) con juego y compañía «ninguno»,
 *      COMPANY (0x40) con juego «ninguno» y la compañía del disco, y los cruces (NOPERM); PUBLIC (0x04) solo para leer; con la máscara
 *      del DOL (0x1C) GLOBAL ya no vale;
 *   2  __CARDExiHandler con el EXI ocupado: FATAL_ERROR a la callback (la consola lo enmascara: solo una llamada directa lo alcanza);
 *   3  error de borrado persistente: exactamente 3 intentos (retry = 3) y IOERROR a la API;
 *   4  una copia del directorio dañada: el montaje da BROKEN; CARDCheck la repara (xferBytes = 8 KiB) y el siguiente montaje es READY;
 *   5  lo mismo con una copia de la FAT;
 *   6  un bloque huérfano (FAT ocupada sin fichero, cuenta de libres coherente): montaje READY, CARDCheck lo libera y la cuenta vuelve;
 *   7  directorio y FAT dañados a la vez: el montaje da BROKEN y CARDCheck también;
 *   8  una copia de la FAT con la suma bien pero la cuenta de libres mal (VerifyFAT): BROKEN y CARDCheck la repara. */
#define R_ENT     0x80A00200u /* una entrada de directorio de prueba */
#define R_DISP(o) (0x81FF0480u + (o)) /* TarjetaDisp de la ranura 0 (card_dispositivo.c) */
static int r_caso;
static u8* r_img;
static u32 r_len;
static int r_n;
static s32 r_r;
static void cb_r(s32 chan, s32 result) { (void)chan, r_n++, r_r = result; }

static void r_suma(u8* p, u32 len, u8* s) { /* __CARDCheckSum en big-endian, en s[0..3] */
    u16 a = 0, b = 0;
    u32 i;
    for (i = 0; i + 1 < len; i += 2) {
        u16 w = (u16)((p[i] << 8) | p[i + 1]);
        a = (u16)(a + w), b = (u16)(b + (u16)~w);
    }
    if (a == 0xFFFF) a = 0;
    if (b == 0xFFFF) b = 0;
    s[0] = (u8)(a >> 8), s[1] = (u8)a, s[2] = (u8)(b >> 8), s[3] = (u8)b;
}

static s32 r_perm(CARDControl* card, int escribir, const u8 juego[4], const u8 comp[2], u8 perm) {
    CARDDir* e = DP(CARDDir, R_ENT);
    memset(e, 0xFF, sizeof *e);
    memcpy((u8*)e, juego, 4);
    memcpy((u8*)e + 4, comp, 2);
    e->permission = perm;
    return escribir ? __CARDIsWritable(card, e) : __CARDIsReadable(card, e);
}

static void r_secuencia(void) {
    CARDControl* card = card_block(0);
    gs32 libres, xfer;

    CARDInit();
    r_n = 0;
    CHECKEQ(CARDMountAsync(0, mem(WORKAREA), cb_det, cb_r), CARD_RESULT_READY);
    if (r_caso >= 4 && r_caso != 6) {
        CHECKEQ(esperar(0), CARD_RESULT_BROKEN);
        CHECKEQ(r_r, CARD_RESULT_BROKEN);
        CHECKEQ(card->attached, 1);
        CHECKEQ(CARDCheckExAsync(0, (s32*)&xfer, cb_r), r_caso == 7 ? CARD_RESULT_BROKEN : CARD_RESULT_READY);
        if (r_caso == 7) return;
        CHECKEQ(xfer.v, SECTOR);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        CHECKEQ(r_r, CARD_RESULT_READY);
        CHECKEQ(CARDUnmount(0), CARD_RESULT_READY);
        CHECKEQ(CARDMountAsync(0, mem(WORKAREA), cb_det, cb_r), CARD_RESULT_READY);
        CHECKEQ(esperar(0), CARD_RESULT_READY); /* las dos copias, buenas */
        CHECKEQ(CARDCheckExAsync(0, (s32*)&xfer, cb_r), CARD_RESULT_READY);
        CHECKEQ(xfer.v, 0); /* nada que reparar */
        return;
    }
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    switch (r_caso) {
    case 0: { /* el borde de __CARDSeek */
        int i;
        CHECKEQ(CARDCreateAsync(0, "BORDE", SECTOR, fi(FINFO), cb_r), CARD_RESULT_READY);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        for (i = 0; i < SECTOR; i++) mem(BUF)[i] = (u8)(i * 13 + 5);
        CHECKEQ(CARDWriteAsync(fi(FINFO), mem(BUF), SECTOR, 0, cb_r), CARD_RESULT_READY);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        memset(mem(BUF2), 0, 512);
        CHECKEQ(CARDReadAsync(fi(FINFO), mem(BUF2), 512, SECTOR - 512, cb_r), CARD_RESULT_READY); /* acaba en el último byte */
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        CHECK(memcmp(mem(BUF) + SECTOR - 512, mem(BUF2), 512) == 0);
        CHECKEQ(CARDReadAsync(fi(FINFO), mem(BUF2), 1024, SECTOR - 512, cb_r), CARD_RESULT_LIMIT);
        CHECKEQ(CARDReadAsync(fi(FINFO), mem(BUF2), 512, SECTOR, cb_r), CARD_RESULT_LIMIT);
        break;
    }
    case 1: { /* permisos */
        static const u8 cero[4] = {0, 0, 0, 0}, otro[4] = {'X', 'Y', 'Z', 'W'};
        const u8* disco = mem(0x80000000u);
        u8 mascara = ((gu8*)mem(CARD_PERMMASK_ADDR))->v;
        CHECKEQ(mascara, 0x1C); /* la del DOL */
        CHECKEQ(r_perm(card, 1, disco, disco + 4, 0), CARD_RESULT_READY);
        CHECKEQ(r_perm(card, 1, otro, disco + 4, 0x20), CARD_RESULT_NOPERM);
        CHECKEQ(r_perm(card, 1, cero, cero, 0x20), CARD_RESULT_NOPERM); /* GLOBAL, pero fuera de la máscara */
        CHECKEQ(r_perm(card, 0, otro, disco + 4, 0x04), CARD_RESULT_READY); /* PUBLIC: leer sí */
        CHECKEQ(r_perm(card, 1, otro, disco + 4, 0x04), CARD_RESULT_NOPERM);
        ((gu8*)mem(CARD_PERMMASK_ADDR))->v = 0xFF;
        CHECKEQ(r_perm(card, 1, cero, cero, 0x20), CARD_RESULT_READY);              /* GLOBAL */
        CHECKEQ(r_perm(card, 1, cero, disco + 4, 0x20), CARD_RESULT_NOPERM);        /* GLOBAL pide la compañía «ninguna» */
        CHECKEQ(r_perm(card, 1, cero, disco + 4, 0x40), CARD_RESULT_READY);         /* COMPANY */
        CHECKEQ(r_perm(card, 1, cero, cero, 0x40), CARD_RESULT_NOPERM);             /* COMPANY pide la compañía del disco */
        CHECKEQ(r_perm(card, 1, otro, disco + 4, 0x60), CARD_RESULT_NOPERM);        /* los dos piden el juego «ninguno» */
        CHECKEQ(r_perm(card, 0, cero, cero, 0x40), CARD_RESULT_NOPERM);
        CHECKEQ(r_perm(card, 0, cero, cero, 0x44), CARD_RESULT_READY);
        ((gu8*)mem(CARD_PERMMASK_ADDR))->v = mascara;
        break;
    }
    case 2: /* __CARDExiHandler con el EXI ocupado */
        r_n = 0;
        card->exiCallback = GFNU(cb_r);
        CHECKEQ(EXILock(0, 0, NULL), 1);
        __CARDExiHandler(0, NULL);
        CHECKEQ(r_n, 1);
        CHECKEQ(r_r, CARD_RESULT_FATAL_ERROR);
        CHECKEQ(card->exiCallback, 0);
        CHECKEQ(EXIUnlock(0), 1);
        break;
    case 3: { /* borrado con error persistente: 3 intentos */
        u32 antes;
        int vueltas = 0;
        CHECKEQ(CARDCreateAsync(0, "ERRONEO", SECTOR, fi(FINFO), cb_r), CARD_RESULT_READY);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        antes = ((gu32*)mem(R_DISP(0x3C)))->v;
        r_n = 0;
        CHECKEQ(CARDWriteAsync(fi(FINFO), mem(BUF), SECTOR, 0, cb_r), CARD_RESULT_READY);
        while (CARDGetResultCode(0) == CARD_RESULT_BUSY && vueltas++ < 100000) {
            if (((gu8*)mem(R_DISP(0x36)))->v == 0) gos_tarjeta_error(0, 0x10);
            gos_advance(8);
        }
        CHECKEQ(CARDGetResultCode(0), CARD_RESULT_IOERROR);
        CHECKEQ(r_n, 1);
        CHECKEQ(r_r, CARD_RESULT_IOERROR);
        CHECKEQ(((gu32*)mem(R_DISP(0x3C)))->v - antes, 3);
        gos_tarjeta_error(0, 0);
        break;
    }
    case 6: /* huérfano */
        CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, NULL), CARD_RESULT_READY);
        CHECKEQ(libres.v, 2042 * SECTOR);
        CHECKEQ(CARDCheckExAsync(0, (s32*)&xfer, cb_r), CARD_RESULT_READY);
        CHECKEQ(xfer.v, SECTOR);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, NULL), CARD_RESULT_READY);
        CHECKEQ(libres.v, 2043 * SECTOR);
        CHECKEQ(CARDUnmount(0), CARD_RESULT_READY); /* lo reparado está en la tarjeta: otro montaje lo ve sano */
        CHECKEQ(CARDMountAsync(0, mem(WORKAREA), cb_det, cb_r), CARD_RESULT_READY);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        CHECKEQ(CARDFreeBlocks(0, (s32*)&libres, NULL), CARD_RESULT_READY);
        CHECKEQ(libres.v, 2043 * SECTOR);
        CHECKEQ(CARDCheckExAsync(0, (s32*)&xfer, cb_r), CARD_RESULT_READY);
        CHECKEQ(xfer.v, 0);
        break;
    }
    CHECKEQ(CARDUnmount(0), CARD_RESULT_READY);
}

static void casos_r(void) {
    int c;
    for (c = 0; c < 9; c++) {
        u8* fat;
        int i;
        r_caso = c;
        arrancar();
        r_img = tarjeta_formatear(2043, CARD_ENCODE_SJIS, TARJETA_REF_FLASHID, TARJETA_REF_HORA, &r_len);
        switch (c) {
        case 4: case 7: /* el directorio 1: un byte del relleno de una entrada libre, sin rehacer la suma */
            r_img[2 * SECTOR + 0x100] ^= 0x01;
            if (c == 4) break;
            /* fallthrough */
        case 5: /* la FAT 1 */
            r_img[4 * SECTOR + 0x200] ^= 0x01;
            break;
        case 6: /* el bloque 100, ocupado en las dos FAT sin fichero; la cuenta de libres y las sumas, coherentes */
            for (i = 0; i < 2; i++) {
                fat = r_img + (3 + i) * SECTOR;
                fat[200] = 0xFF, fat[201] = 0xFF;
                fat[6] = (u8)((2042 >> 8) & 0xFF), fat[7] = (u8)(2042 & 0xFF);
                r_suma(fat + 4, SECTOR - 4, fat);
            }
            break;
        case 8: /* la FAT 1 dice 2042 libres (hay 2043), con su suma rehecha */
            fat = r_img + 4 * SECTOR;
            fat[6] = (u8)(2042 >> 8), fat[7] = (u8)(2042 & 0xFF);
            r_suma(fat + 4, SECTOR - 4, fat);
            break;
        }
        CHECK(gos_tarjeta_insertar(0, TARJETA_MEMORIA, r_img, r_len) == 0);
        gos_run_main(r_secuencia);
        free(r_img);
        r_img = NULL;
    }
}

int main(int argc, char** argv) {
    BootState bs;

    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1); /* OSRegisterVersion, DSPInit y OSRegisterResetFunction siguen en stub */
    if (gmem_init() != 0) return 1;
    if (boot_from_iso(argv[1], &bs) != 0) {
        printf("test_card: sin ISO (%s): se omite\n", argv[1]);
        return 77;
    }
    pasada(0);
    if (fails) goto fin;
    pasada(1);
    /* dos pasadas: la misma imagen, la misma área de trabajo y los mismos callbacks a las mismas horas virtuales */
    CHECKEQ(pas[1].n, pas[0].n);
    CHECK(pas[0].n > 20);
    CHECK(memcmp(pas[0].t, pas[1].t, sizeof pas[0].t) == 0);
    CHECK(memcmp(pas[0].r, pas[1].r, sizeof pas[0].r) == 0);
    CHECK(pas[0].len == pas[1].len && pas[0].img && pas[1].img && memcmp(pas[0].img, pas[1].img, pas[0].len) == 0);
    CHECK(memcmp(pas[0].wa, pas[1].wa, CARD_WORKAREA_SIZE) == 0);
    casos_b(); /* RKO (15/11/26 14:31) — T8.4 (B) */
    casos_r(); /* RKO (15/11/26 15:30) — T8.4 (R) */
fin:
    if (fails) {
        fprintf(stderr, "test_card: %d fallos\n", fails);
        return 1;
    }
    printf("test_card: OK (%d callbacks; última a %lld ticks)\n", pas[0].n, pas[0].n ? (long long)pas[0].t[pas[0].n - 1] : 0LL);
    return 0;
}
