/* RKO (15/11/26 14:28) — T8.4 (B): la tarjeta virtual por debajo del CARD (port/src/os/card_dispositivo.c, tarjeta.c, sram.c; contrato en
 * include/os/tarjeta.h y card.h), sin datos del juego:
 *   SCON4_TARJETA: sin definir / «no» = nada reservado ni descrito; «ninguna», «ref»; valores malos, carpeta o .raw ilegibles → 2;
 *   apagado: gos_init no escribe nada en GOS_STATE+0x480-0x4FF ni en Ecb (patrones intactos);
 *   la imagen ref (2043 bloques, Shift-JIS) y su flashID; tarjeta_id_de;
 *   el EXI: sondeo, id 0x80, conexión, cerrojo con cola, NINGUNA (EXIProbe 0), OTRO (id 0x0A000000), sacar la tarjeta (ext callback);
 *   órdenes por el cable: estado 0x01 (bloqueada), fabricante 0xC221;
 *   horas virtuales EXACTAS: lectura de segmento a +39 509 (con los 512 B de la imagen), página a +52 661 + 417 (con la alarma de vencimiento
 *   de 100 ms armada y luego cancelada), borrado a +417 (sector a 0xFF), error de programa inyectado → Retry → acaba bien a 2 × 53 078;
 *   desbloqueo: el flashID en el acto;
 *   OSGetFontEncode (Shift-JIS con NTSC; ANSI con PAL) y la SRAM (cerrojo, sumas, sync).
 * Uso: test_tarjeta                         (las pruebas)
 *      test_tarjeta --volcar ref SALIDA     (la imagen ref del C, para tools/test_tarjeta.py)
 *      test_tarjeta --volcar gci CARPETA SALIDA */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guest/gmem.h"
#include "guestmem.h"
#include "os/card.h"
#include "os/gos.h"
#include "os/tarjeta.h"
#include "os/sonido.h" /* RKO (24/11/26 13:12) — T8.26 (A): gos_sonido_fijar, gos_sram_arranque */

void DSPInit(void);                         /* aram.c (T8.5) */
void DCStoreRange(void* addr, u32 len);     /* aram.c (T8.5) */
void OSRegisterVersion(const char* id);     /* osreport.c (T8.5) */
u32 OSGetSoundMode(void);                   /* osinit.c; RKO (24/11/26 13:12) — T8.26 (A) */
void OSSetSoundMode(u32 mode);              /* sram.c */

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define DTHREAD 0x80900000u
#define DISP    0x81FF0480u
#define ECB     0x8024A3B0u
#define WA      0x80600000u /* área de trabajo de prueba */
#define BUF     0x80610000u
#define G32(a) (((gu32*)gmem_host(a))->v)
#define G16(a) (((gu16*)gmem_host(a))->v)
#define G8(a)  (((gu8*)gmem_host(a))->v)

static void arrancar(void) {
    memset(gmem_host(DTHREAD), 0, 0x400);
    memset(gmem_host(ECB), 0, 0xC0);
    memset(gmem_host(0x80245540u), 0, 0x220); /* __CARDBlock */
    G32(0x800000F8u) = 162000000u;
    gos_init(DTHREAD);
}

static int n_cb;
static s32 r_cb;
static OSTime t_cb;
static void cb(s32 chan, s32 r) {
    (void)chan;
    n_cb++, r_cb = r, t_cb = OSGetTime();
}
static int n_ext;
static void cb_ext(s32 chan, void* ctx) {
    (void)chan, (void)ctx;
    n_ext++;
}

static int volcar(int argc, char** argv) {
    u8* img = NULL;
    u32 len = 0;
    char err[512] = "";
    FILE* f;
    if (argc == 4 && strcmp(argv[2], "ref") == 0)
        img = tarjeta_formatear(2043, 1, TARJETA_REF_FLASHID, TARJETA_REF_HORA, &len);
    else if (argc == 5 && strcmp(argv[2], "gci") == 0)
        img = tarjeta_construir_gci(argv[3], &len, err, sizeof err);
    if (img == NULL) {
        fprintf(stderr, "test_tarjeta --volcar: %s\n", err[0] ? err : "uso");
        return 2;
    }
    f = fopen(argv[argc - 1], "wb");
    if (f == NULL || fwrite(img, 1, len, f) != len) return 2;
    fclose(f);
    free(img);
    return 0;
}

/* lectura y escritura por el cable con el canal ya bloqueado */
static void cable(s32 chan, const u8* w, s32 nw, u8* r, s32 nr) {
    CHECK(EXISelect(chan, 0, EXI_FREQ_16M));
    if (nw) CHECK(EXIImmEx(chan, (void*)w, nw, EXI_WRITE));
    if (nr) CHECK(EXIImmEx(chan, r, nr, EXI_READ));
    CHECK(EXIDeselect(chan));
}

static void preparar_card(void) {
    CARDControl* c = card_block(0);
    c->attached = 1;
    c->workArea = WA;
    c->latency = 4;
    c->pageSize = 128;
    c->sectorSize = 0x2000;
    c->cBlock = 2048;
    c->size = 128;
}

/* RKO (16/11/26 14:59) — T8.5 (B): sondear CARDGetResultCode con BUSY es una espera activa (gos_espera_activa): con busy ticks, el montaje acaba sin
 * que nadie avance el tiempo (como memory_card_mount); sin ellos, el sondeo no lo mueve */
static s32 sondeo_r, sondeo_r1, sondeo_r2;
static int sondeo_n;
static OSTime sondeo_dt, sondeo_dt0;
/* RKO (16/11/26 15:44) — T8.5 (R): una orden que acaba dentro de los busy ticks del sondeo */
static void sondeo_fin(OSAlarm* alarm, void* context) {
    (void)alarm, (void)context;
    card_block(0)->result = CARD_RESULT_READY;
}
static void sondeo(void) {
    OSTime t;

    CARDInit();
    card_block(0)->result = CARD_RESULT_BUSY;
    t = OSGetTime();
    CHECK(CARDGetResultCode(0) == CARD_RESULT_BUSY);
    sondeo_dt0 = OSGetTime() - t;
    card_block(0)->result = CARD_RESULT_NOCARD;
    gos_set_busy_ticks(1024);
    t = OSGetTime();
    if (CARDMountAsync(0, DP(void, WA), cb, cb) == CARD_RESULT_READY) {
        while ((sondeo_r = CARDGetResultCode(0)) == CARD_RESULT_BUSY && sondeo_n < 100000) sondeo_n++;
    }
    sondeo_dt = OSGetTime() - t;
    /* RKO (16/11/26 15:44) — T8.5 (R): una sola lectura (lwz + blr): el sondeo que da BUSY lo devuelve aunque la orden acabe en sus busy ticks;
     * el siguiente da READY */
    gos_set_busy_ticks(0); /* que OSSetAlarm no la dispare ya al rehabilitar */
    card_block(0)->result = CARD_RESULT_BUSY;
    OSSetAlarm(DP(OSAlarm, BUF + 0x100), 1, sondeo_fin);
    gos_set_busy_ticks(1024);
    sondeo_r1 = CARDGetResultCode(0);
    sondeo_r2 = CARDGetResultCode(0);
    gos_set_busy_ticks(0);
}

int main(int argc, char** argv) {
    u32 len;
    u8* img;

    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (argc >= 2 && strcmp(argv[1], "--volcar") == 0) return volcar(argc, argv);
    if (gmem_init() != 0) return 1;

    /* ---- el interruptor ---- */
    unsetenv("SCON4_TARJETA");
    CHECK(gos_tarjeta_entorno() == 0 && gos_tarjeta() == TARJETA_NO && gos_tarjeta_descripcion() == NULL);
    CHECK(gos_tarjeta_imagen(0, &len) == NULL && len == 0);
    setenv("SCON4_TARJETA", "no", 1);
    CHECK(gos_tarjeta_entorno() == 0 && gos_tarjeta() == TARJETA_NO);
    setenv("SCON4_TARJETA", "si", 1);
    CHECK(gos_tarjeta_entorno() == 2);
    setenv("SCON4_TARJETA", "gci:", 1);
    CHECK(gos_tarjeta_entorno() == 2);
    setenv("SCON4_TARJETA", "gci:/no/existe/scon4", 1);
    CHECK(gos_tarjeta_entorno() == 2 && gos_tarjeta() == TARJETA_NO);
    {
        FILE* f = fopen("prueba_tarjeta_corta.raw", "wb"); /* en la carpeta de la build (ctest) */
        if (f) fwrite("hola", 1, 4, f), fclose(f);
        setenv("SCON4_TARJETA", "raw:prueba_tarjeta_corta.raw", 1);
        CHECK(gos_tarjeta_entorno() == 2);
    }
    setenv("SCON4_TARJETA", "ninguna", 1);
    CHECK(gos_tarjeta_entorno() == 0 && gos_tarjeta() == TARJETA_NINGUNA && gos_tarjeta_imagen(0, &len) == NULL);
    setenv("SCON4_TARJETA", "ref", 1);
    CHECK(gos_tarjeta_entorno() == 0 && gos_tarjeta() == TARJETA_REF);
    img = gos_tarjeta_imagen(0, &len);
    CHECK(img != NULL && len == 0x01000000u && gos_tarjeta_imagen(1, NULL) == NULL);
    if (img) {
        u8 fid[12];
        tarjeta_flashid_de(img, fid);
        CHECK(memcmp(fid, TARJETA_REF_FLASHID, 12) == 0);
        CHECK(img[0x22] == 0 && img[0x23] == 128 && img[0x25] == 1 && img[31] == 2);
        CHECK(img[0x2000 * 5] == 0xFF && img[0x2000 * 3 + 6] == 0x07 && img[0x2000 * 3 + 7] == 0xFB); /* FAT: 2043 libres */
    }
    CHECK(tarjeta_id_de(0x01000000u) == 0x80 && tarjeta_id_de(0x80000u) == 4 && tarjeta_id_de(0x200000u) == 0x10 &&
          tarjeta_id_de(12345) == 0);
    CHECK(tarjeta_formatear(100, 1, TARJETA_REF_FLASHID, 0, &len) == NULL);
    unsetenv("SCON4_TARJETA");

    /* ---- apagado: gos_init no toca GOS_STATE+0x480 ni Ecb ---- */
    {
        u8 pat[0x80], pat2[0xC0];
        CHECK(gos_tarjeta_fijar(TARJETA_NO, NULL) == 0);
        memset(gmem_host(DTHREAD), 0, 0x400);
        memset(gmem_host(DISP), 0xA5, 0x80);
        memset(gmem_host(ECB), 0x5A, 0xC0);
        memcpy(pat, gmem_host(DISP), 0x80);
        memcpy(pat2, gmem_host(ECB), 0xC0);
        gos_init(DTHREAD);
        gos_advance(OS_TIMER_CLOCK);
        CHECK(memcmp(pat, gmem_host(DISP), 0x80) == 0 && memcmp(pat2, gmem_host(ECB), 0xC0) == 0);
        CHECK(gos_tarjeta_insertar(0, TARJETA_VACIA, NULL, 0) == -1);
    }

    /* ---- ninguna ---- */
    CHECK(gos_tarjeta_fijar(TARJETA_NINGUNA, NULL) == 0);
    arrancar();
    CHECK(EXIProbe(0) == 0 && EXIProbe(1) == 0 && EXIAttach(0, cb_ext) == 0);
    {
        gu32 id;
        CHECK(EXIGetID(0, 0, (u32*)&id) == 0);
    }

    /* ---- ref: el EXI ---- */
    CHECK(gos_tarjeta_fijar(TARJETA_REF, NULL) == 0);
    arrancar();
    CHECK(G8(DISP + 0x28) == TARJETA_MEMORIA && G8(DISP + 0x29) == 0x01 && G32(DISP + 0x38) == 0x80);
    CHECK(G8(DISP + 0x40 + 0x28) == TARJETA_VACIA);
    CHECK(EXIProbe(0) == 1 && EXIProbe(1) == 0);
    {
        gu32 id;
        id.v = 0;
        CHECK(EXIGetID(0, 0, (u32*)&id) == 1 && id.v == 0x80);
        CHECK(G32(ECB + 0x1C) == 0x80 && G32(ECB + 0x20) == 1 && (G32(ECB + 0x0C) & 8) == 0);
    }
    CHECK(EXIAttach(0, cb_ext) == 1 && (EXIGetState(0) & 8) && EXIAttach(0, cb_ext) == 0);
    CHECK(EXILock(0, 0, NULL) == 1 && EXILock(0, 0, NULL) == 0 && (EXIGetState(0) & 16));
    {
        u8 w[2] = {0x83, 0}, r[2];
        cable(0, w, 2, r, 1);
        CHECK(r[0] == 0x01);
        w[0] = 0x85;
        cable(0, w, 2, r, 2);
        CHECK(r[0] == 0xC2 && r[1] == 0x21);
        w[0] = 0x81, w[1] = 0x01;
        cable(0, w, 2, NULL, 0);
        CHECK(G8(DISP + 0x34) == 1);
        {
            u8 st = 0;
            CHECK(__CARDReadStatus(0, &st) == 0 && st == 0x01 && __CARDClearStatus(0) == 0);
        }
    }
    CHECK(EXIUnlock(0) == 1 && EXIUnlock(0) == 0);
    CHECK(EXISelect(0, 0, 4) == 0); /* sin cerrojo no se selecciona */

    /* ---- órdenes con horas exactas ---- */
    preparar_card();
    CHECK(EXISetExiCallback(0, __CARDExiHandler) == NULL);
    img = gos_tarjeta_imagen(0, &len);
    {
        OSTime t0 = OSGetTime();
        CARDControl* c = card_block(0);
        c->addr = 0x2000;
        c->buffer = BUF;
        memset(gmem_host(BUF), 0, 512);
        n_cb = 0;
        CHECK(__CARDReadSegment(0, cb) == CARD_RESULT_READY);
        CHECK((EXIGetState(0) & (16 | 4)) == (16 | 4) && c->cmd[0] == 0x52 && c->cmdlen == 5 && c->mode == 0);
        gos_advance(39508);
        CHECK(n_cb == 0);
        gos_advance(1);
        CHECK(n_cb == 1 && r_cb == CARD_RESULT_READY && t_cb == t0 + 39509);
        CHECK(memcmp(gmem_host(BUF), img + 0x2000, 512) == 0);
        CHECK((EXIGetState(0) & (16 | 4)) == 0);
    }
    {
        OSTime t0 = OSGetTime();
        CARDControl* c = card_block(0);
        u32 i;
        c->addr = 0x2000 * 5 + 0x80;
        for (i = 0; i < 128; i++) G8(BUF + i) = (u8)(i * 7 + 1);
        n_cb = 0;
        CHECK(__CARDWritePage(0, cb) == CARD_RESULT_READY);
        CHECK(c->alarm.handler != 0 && c->alarm.fire == t0 + 4050000 && c->retry == 3 && c->mode == 1);
        gos_advance(52661);
        CHECK(n_cb == 0 && memcmp(img + 0x2000 * 5 + 0x80, gmem_host(BUF), 128) == 0);
        CHECK(G8(DISP + 0x29) & 0x80); /* ocupada programando */
        gos_advance(416);
        CHECK(n_cb == 0);
        gos_advance(1);
        CHECK(n_cb == 1 && r_cb == CARD_RESULT_READY && t_cb == t0 + 53078 && c->alarm.handler == 0);
        CHECK(G8(DISP + 0x29) == 0x01 && (EXIGetState(0) & 16) == 0);
    }
    {
        OSTime t0 = OSGetTime();
        CARDControl* c = card_block(0);
        n_cb = 0;
        CHECK(__CARDEraseSector(0, 0x2000 * 5, cb) == CARD_RESULT_READY);
        CHECK(c->alarm.handler != 0 && c->alarm.fire == t0 + 81000000 && (EXIGetState(0) & 16) == 0);
        CHECK(img[0x2000 * 5 + 0x80] == 0xFF && img[0x2000 * 6 - 1] == 0xFF && img[0x2000 * 6] == 0xFF);
        gos_advance(417);
        CHECK(n_cb == 1 && r_cb == CARD_RESULT_READY && t_cb == t0 + 417 && c->alarm.handler == 0);
    }
    { /* error de programa → __CARDExiHandler → Retry → la página otra vez */
        OSTime t0 = OSGetTime();
        CARDControl* c = card_block(0);
        c->addr = 0x2000 * 7;
        n_cb = 0;
        gos_tarjeta_error(0, 0x08);
        CHECK(__CARDWritePage(0, cb) == CARD_RESULT_READY);
        gos_advance(53078);
        CHECK(n_cb == 0 && c->retry == 2);
        gos_advance(53078);
        CHECK(n_cb == 1 && r_cb == CARD_RESULT_READY && t_cb == t0 + 2 * 53078 && G8(DISP + 0x29) == 0x01);
        CHECK(memcmp(img + 0x2000 * 7, gmem_host(BUF), 128) == 0);
    }

    /* ---- otro aparato y sacar la tarjeta ---- */
    n_ext = 0;
    CHECK(gos_tarjeta_insertar(0, TARJETA_OTRO, NULL, 0) == 0);
    CHECK(n_ext == 1 && (EXIGetState(0) & 8) == 0);
    {
        gu32 id;
        CHECK(EXIProbe(0) == 1 && EXIGetID(0, 0, (u32*)&id) == 1 && id.v == 0x0A000000u);
        CHECK(gos_tarjeta_imagen(0, NULL) == NULL);
        CHECK(EXIAttach(0, cb_ext) == 1 && EXILock(0, 0, NULL) == 1);
        {
            u8 fid[12];
            CHECK(__CARDUnlock(0, fid) == CARD_RESULT_NOCARD);
        }
        EXIUnlock(0);
    }
    CHECK(gos_tarjeta_insertar(0, TARJETA_VACIA, NULL, 0) == 0 && n_ext == 2);
    CHECK(EXIProbe(0) == 0);
    {
        u8* ref = tarjeta_formatear(2043, 1, TARJETA_REF_FLASHID, 0, &len);
        u8 fid[12];
        CHECK(gos_tarjeta_insertar(0, TARJETA_MEMORIA, ref, len) == 0 && EXIProbe(0) == 1);
        CHECK(EXIAttach(0, cb_ext) == 1 && EXILock(0, 0, NULL) == 1);
        CHECK(__CARDUnlock(0, fid) == CARD_RESULT_READY && memcmp(fid, TARJETA_REF_FLASHID, 12) == 0);
        CHECK(G8(DISP + 0x2B) == 3); /* desbloqueo en curso: no se deja correr (llamaría al montaje de A) */
        OSCancelAlarm((OSAlarm*)gmem_host(DISP));
        free(ref);
    }

    /* ---- OSGetFontEncode y la SRAM ---- */
    G16(0x80276A60u) = 0xFFFF;
    G32(0x800000CCu) = 0;
    CHECK(OSGetFontEncode() == CARD_ENCODE_SJIS && G32(0x802774A0u) == 0x80169054u && G16(0x80276A60u) == 1);
    G32(0x802774A0u) = 0;
    CHECK(OSGetFontEncode() == 1 && G32(0x802774A0u) == 0); /* ya fijado: vuelve sin más */
    G16(0x80276A60u) = 0xFFFF;
    G32(0x800000CCu) = 1; /* PAL */
    CHECK(OSGetFontEncode() == CARD_ENCODE_ANSI);
    G32(0x800000CCu) = 0;
    G16(0x80276A60u) = 0xFFFF;
    memset(gmem_host(0x80244760u), 0, 0x54);
    {
        OSSramEx* ex = __OSLockSramEx();
        CHECK(ex != NULL && GADDR(ex) == 0x80244774u && __OSLockSram() == NULL);
        ex->flashID[0][0] = 7;
        CHECK(__OSUnlockSramEx(1) == 1 && G32(0x802447A0u) == 0x40 && G32(0x802447A8u) == 0);
        OSSram* s = __OSLockSram();
        CHECK(s != NULL);
        s->counterBias = 0x00010002u;
        s->flags = 7;
        CHECK(__OSUnlockSram(1) == 1);
        CHECK(G8(0x80244760u + 0x13) == 4 && G16(0x80244760u) == 7 && G16(0x80244762u) == 0xFFF5); /* 1+2+0+4 y sus complementos */
        CHECK(__OSLockSram() != NULL && __OSUnlockSram(0) == 1);
    }
    /* ---- RKO (24/11/26 13:12) — T8.26 (A): la SRAM sobrevive al reinicio en caliente con el sonido encendido (el RTC del port, sram.c) ---- */
    {
        gos_sonido_fijar(1);
        memset(gmem_host(0x80244760u), 0, 0x54);
        gos_sram_arranque(); /* la primera vez: la SRAM de Dolphin (estéreo, sumas 0x002C/0xFFD0) */
        CHECK(G8(0x80244760u + 0x13) == 0x2C && G16(0x80244760u) == 0x002C && G16(0x80244762u) == 0xFFD0 && OSGetSoundMode() == 1);
        OSSetSoundMode(0); /* el menú サウンド: モノラル (commit → RTC) */
        CHECK(OSGetSoundMode() == 0 && G8(0x80244760u + 0x13) == 0x28);
        OSSramEx* ex = __OSLockSramEx();
        ex->flashID[0][3] = 0x5A;
        CHECK(__OSUnlockSramEx(1) == 1);
        memset(gmem_host(0x80244760u), 0, 0x54); /* el reinicio: MEM1 (Scb, en .bss) a cero; OSInit vuelve a llamar a gos_sram_arranque */
        gos_sram_arranque();
        CHECK(OSGetSoundMode() == 0 && G8(0x80244760u + 0x13) == 0x28 && G16(0x80244760u) == 0x0028 && G8(0x80244774u + 3) == 0x5A);
        CHECK(G32(0x802447A0u) == 0x40 && G32(0x802447A8u) == 0 && G32(0x802447ACu) == 1); /* offset, locked, sync */
        ex = __OSLockSramEx(); /* sin commit, lo que cambie en Scb no llega al RTC */
        ex->flashID[0][3] = 0x11;
        CHECK(__OSUnlockSramEx(0) == 1);
        memset(gmem_host(0x80244760u), 0, 0x54);
        gos_sram_arranque();
        CHECK(G8(0x80244774u + 3) == 0x5A && OSGetSoundMode() == 0);
        OSSetSoundMode(1);
        CHECK(OSGetSoundMode() == 1);
        gos_sonido_fijar(0);
        memset(gmem_host(0x80244760u), 0, 0x54);
        gos_sram_arranque(); /* apagado: no hace nada (Scb a cero, モノラル) */
        CHECK(G8(0x80244760u + 0x13) == 0 && OSGetSoundMode() == 0);
    }

    /* ---- RKO (16/11/26 14:59) — T8.5 (B): la alarma de vencimiento, una sola (card_alarma_vencimiento de os/card.h, también desde __CARDStart) ---- */
    CHECK(gos_tarjeta_fijar(TARJETA_REF, NULL) == 0);
    arrancar();
    {
        static const struct { u8 cmd; u16 page; u16 cb; s32 sec; OSTime dt; } v[] = {
            {0xF2, 0x80, 0x800, 0x2000, 4050000},            /* programar: 100 ms */
            {0xF1, 0x80, 0x800, 0x4000, 162000000},          /* borrar: 2 s × sectorSize / 8 KiB */
            {0xF4, 0x80, 0x800, 0x2000, 81000000},           /* 0xF4 con páginas de 128 B: como 0xF1 */
            {0xF4, 0x200, 0x100, 0x2000, 81000000 * 4},     /* 0xF4 con páginas de 512 B: 2 s × cBlock / 64 */
            {0xF3, 0x80, 0x800, 0x2000, 0},                 /* ninguna */
            {0x52, 0x80, 0x800, 0x2000, 0},                 /* las demás, ninguna */
        };
        CARDControl* c = card_block(0);
        for (unsigned i = 0; i < sizeof v / sizeof v[0]; i++) {
            OSTime t0 = OSGetTime();
            c->cmd[0] = v[i].cmd, c->pageSize = v[i].page, c->cBlock = v[i].cb, c->sectorSize = v[i].sec;
            OSSetAlarm(&c->alarm, 12345, TimeoutHandler); /* una vieja: siempre se cancela */
            card_alarma_vencimiento(c);
            CHECK(v[i].dt ? (c->alarm.handler != 0 && c->alarm.fire == t0 + v[i].dt) : c->alarm.handler == 0);
            OSCancelAlarm(&c->alarm);
        }
        /* __CARDStart arma la misma (borrado de sector de 8 KiB: 2 s) */
        c->sectorSize = 0x2000;
        c->attached = 1;
        c->cmd[0] = 0xF1;
        {
            OSTime t0 = OSGetTime();
            CHECK(__CARDStart(0, NULL, NULL) == CARD_RESULT_READY);
            CHECK(c->alarm.handler != 0 && c->alarm.fire == t0 + 81000000);
            OSCancelAlarm(&c->alarm);
            EXIDeselect(0);
            EXIUnlock(0);
        }
    }

    /* ---- T8.5 (B): sondear CARDGetResultCode avanza el tiempo con busy ticks (memory_card_mount) ---- */
    CHECK(gos_tarjeta_fijar(TARJETA_REF, NULL) == 0);
    arrancar();
    gos_run_main(sondeo);
    CHECK(sondeo_dt0 == 0);
    CHECK(sondeo_r == CARD_RESULT_READY && sondeo_n > 0 && sondeo_n < 100000);
    CHECK(sondeo_dt >= 81000 && sondeo_dt % 1024 == 0);
    CHECK(sondeo_r1 == CARD_RESULT_BUSY && sondeo_r2 == CARD_RESULT_READY); /* T8.5 (R) */

    /* ---- T8.5 (B): DSPInit (una vez: colas de tareas a 0 y __DSP_init_flag = 1), OSRegisterVersion y DCStoreRange (sin efecto) ---- */
    G32(0x80277708u) = 0;
    G32(0x80277718u) = G32(0x8027771Cu) = G32(0x80277720u) = G32(0x80277724u) = 0x55555555u;
    G32(0x80277710u) = G32(0x80277714u) = 0x66666666u;
    DSPInit();
    CHECK(G32(0x80277708u) == 1 && G32(0x80277718u) == 0 && G32(0x8027771Cu) == 0 && G32(0x80277720u) == 0 && G32(0x80277724u) == 0);
    CHECK(G32(0x80277710u) == 0x66666666u && G32(0x80277714u) == 0x66666666u); /* rude_task: no las toca */
    G32(0x80277718u) = 7;
    DSPInit();
    CHECK(G32(0x80277718u) == 7); /* ya iniciado: nada */
    {
        u8 antes[64];
        memcpy(antes, gmem_host(BUF), 64);
        DCStoreRange(gmem_host(BUF), 64);
        OSRegisterVersion(DP(const char, 0x80276A3Cu));
        CHECK(memcmp(antes, gmem_host(BUF), 64) == 0);
    }

    if (fails) {
        fprintf(stderr, "test_tarjeta: %d FALLOS\n", fails);
        return 1;
    }
    printf("test_tarjeta: OK\n");
    return 0;
}
