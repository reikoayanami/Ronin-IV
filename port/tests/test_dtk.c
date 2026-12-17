/* RKO (29/09/26 21:47) — T5.40: música en streaming del disco en el port: DTK (game/dtk.c), get_song (game/sound_song.c) y
 * el backend mudo de AI-stream y DVD-stream (port/src/os/ai.c), con los datos del DOL y el FST de la ISO (arranque desde
 * la ISO; tiempo virtual con gos_advance, cada orden de DVD acaba un campo de VI después de empezar):
 *   - DTKInit: parado, cola vacía, volumen 0xFF/0xFF, 48000 muestras por interrupción y registra
 *     __DTKCallbackForAIInterrupt en AI; DTKSetVolume solo llega a AI mientras suena;
 *   - DTKQueueTrack abre la pista en el disco (m022 no existe → 1), la encadena al final y avisa con el evento 8 si la
 *     máscara de la pista lo pide;
 *   - DTKSetState(1): «cambiando» (3) hasta que la preparación acaba (un campo exacto); entonces suena (AI con el
 *     volumen guardado, evento 1) y pide «parar al final»; mientras cambia, SetState, Flush y get_song devuelven 0;
 *   - backend mudo: sin interrupciones de AI la pista suena para siempre (600 campos sin cambios);
 *   - pausa y reanudación síncronas (eventos 4 y 1); preparar en pausa (4) solo desde parado (evento 0x20);
 *   - interrupción de AI simulada: posición = inicio del stream; con el stream cortado por detrás, «no suena» y la
 *     siguiente cambia de pista con el evento 0x10 según la repetición (0: siguiente, y tras la última vuelve a la primera
 *     parado; 1: la cola en bucle; 2: la misma pista; 3: fuera de rango, se queda cambiando); el estado de la unidad
 *     solo mira el byte bajo;
 *   - DTKSetState(0) cancela y al acabar avisa con el evento 2 (la cola se queda); DTKFlushTracks vacía la cola
 *     (diferido si suena, en el acto si no) y llama a su callback una vez; pausa estando parado: avisa sin cambiar de
 *     estado; con la cola vacía y sonando, encolar arranca solo;
 *   - get_song: para cada id de la tabla (0-21, 40-71, 80-82) y algunos por sprintf (83, 100, 151) encola
 *     «audio/bgm/m<id>.trk» (el fichero del FST) en la pista fija, repetición 2 si va en bucle y 0 si no, y suena; el
 *     bucle forzado (lbl_802769B8 ≠ -1) manda; sin fichero (30, -1) «suena» sin pista; si no está parado, vacía y 0.
 * RKO (14/11/26 15:20) — T8.2 (A): con el sonido ENCENDIDO, la unidad del DVD-stream en tiempo virtual (port/src/os/ai.c):
 *   - apagado: GOS_STATE + 0x400 (DvdStream) sin tocar y gos_dvd_stream a 0 (lo de arriba es el apagado de siempre);
 *   - una pista (m002: 258048 muestras) acaba al tick exacto (ts + 258048 × 843), «¿suena?» = 1 hasta el tick antes y 0 desde
 *     él; E2 01 da la posición en bytes alineada a 32 KiB; la cuenta de la AI y la del stream van juntas; el DTK lo ve en la
 *     consulta del segundo 6 y en la del 7 se para (repetición 0, evento 0x10);
 *   - repetición 1: m002 → m003 → m002, cada una a su hora; repetición 2: re-prepara la misma con el hueco de la consola;
 *   - pausa: la posición no avanza (y «¿suena?» sigue a 1); al reanudar, el final se corre lo que duró la pausa;
 *   - la unidad sola: sin «parar al final» da vueltas sin hueco; un E1 con stream pasa a ser la siguiente; «parar al final»
 *     acaba y deja la posición al principio; AutoFinishing ignora (9, -2); cancelar conserva la posición; «parar al final»
 *     sin stream hace que la unidad ignore el E1 siguiente (Dolphin); 32 029 Hz (medios ticks impares);
 *   - la traza SCON4_DTK_TRAZA (test_dtk_traza.tsv en el directorio de trabajo): el FIN a la hora exacta, AIINT y órdenes.
 * RKO (22/11/26 22:13) — T8.18 (B): encendido, cada orden de la unidad dura L = 12 150 ticks (300 µs, MINIMUM_COMMAND_LATENCY_US de Dolphin;
 * parche de latencia del DVD-stream) y «preparar» con AutoFinishing son dos órdenes (E2 00 + E1, 2L), como el SDK; las horas de
 * las pruebas encendidas van con L y 2L, y las preparaciones se comprueban al tick (en L−1 o 2L−1 aún no han acabado). El apagado
 * sigue en un campo de VI por orden (la prueba de arriba, VI_FIELD_TICKS − 1 / + 1). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/sdk.h"
#include "guestmem.h"
#include "os/ai.h"
#include "os/gos.h"
#include "os/sonido.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define FIH(t)       ((DVDFileInfo*)(void*)((u8*)(t) + 0x14))   /* DVDFileInfo de una DTKTrack (struct del port) */
#define BLK_CMD(b)   U32(b, 0x08)                                /* DVDCommandBlock (big-endian): orden */
#define BLK_STATE(b) S32(b, 0x0C)                                /* 0 terminada, 1 en curso, 2 esperando */

/* ai.c (tipos del host, como en game/dtk.c) */
typedef void (*AISCallback)(u32 count);
typedef void (*DVDCBCallback)(s32 result, void* block);
AISCallback AIRegisterStreamCallback(AISCallback cb);
u32 AIGetStreamSampleCount(void);
u32 AIGetStreamPlayState(void);
void AISetStreamVolLeft(u8 v);
void AISetStreamVolRight(u8 v);
u8 AIGetStreamVolLeft(void);
u8 AIGetStreamVolRight(void);
BOOL DVDCancelStreamAsync(void* block, DVDCBCallback cb);
BOOL DVDGetStreamErrorStatusAsync(void* block, DVDCBCallback cb);
BOOL DVDGetStreamPlayAddrAsync(void* block, DVDCBCallback cb);
BOOL DVDPrepareStreamAbsAsync(void* block, u32 length, u32 offset, DVDCBCallback cb);
BOOL DVDStopStreamAtEndAsync(void* block, DVDCBCallback cb);
void gos_ai_reset(void);

/* DTK y get_song */
void fn_800CDB50(u8 left, u8 right);   /* DTKSetVolume */
void* fn_800CDB98(void);               /* DTKGetCurrentTrack */
u32 fn_800CDBA0(void);                 /* DTKGetState */
s32 fn_800CDBA8(u32 st);               /* DTKSetState */
void fn_800CDD14(s32 x);               /* DTKSetRepeatMode */
s32 fn_800CDD1C(void* cb);             /* DTKFlushTracks */
s32 fn_800CDD8C(char* fileName, void* track, u32 eventMask, void* cb);   /* DTKQueueTrack */
void fn_800CDE74(void);                /* DTKInit */
void fn_800CDFB0(u32 count);           /* __DTKCallbackForAIInterrupt */
void fn_800CE208(s32 result, void* block);   /* __DTKCallbackForStreamStatus */
s32 get_song(s32 id);

extern gu32 lbl_80277280, lbl_80277284, lbl_80277288, lbl_80277290, lbl_80277294, lbl_8027729C, lbl_802772A0,
    lbl_802772A4, lbl_802772A8;
extern gs32 lbl_80277298;
extern gu8 lbl_8027728C, lbl_8027728D;
extern u8 lbl_80241958[0x30], lbl_80241988[0x30], lbl_802419B8[0x30], lbl_802419E8[0x30], lbl_80241A18[0x30],
    lbl_80241A48[0x30];
extern gs32 lbl_802772D8, lbl_802772DC, lbl_802772E0, lbl_802772E4, lbl_802769B8;
extern u8 lbl_80241FC8[0x50];   /* DTKTrack de get_song */

#define DTHREAD 0x80900000u
#define BLK     0x80901000u   /* bloque de orden del test */
#define T1      0x80901100u
#define T2      0x80901200u
#define SONG    0x80241FC8u
#define M002    0x0E0C0000u   /* audio/bgm/m002.trk en el FST de G4NJDA (0x48000 B) */
#define M003    0x0E108000u   /* audio/bgm/m003.trk (0x68000 B) */

static char evlog[256];
static void ev(char who, u32 e) {
    size_t n = strlen(evlog);
    snprintf(evlog + n, sizeof(evlog) - n, "%c%X ", who, (unsigned)e);
}
static void cb_a(u32 e) { ev('A', e); }
static void cb_b(u32 e) { ev('B', e); }
static void cb_flush(void) { strncat(evlog, "F ", sizeof(evlog) - strlen(evlog) - 1); }

static u8* blk;
static s32 res;
static void cb_res(s32 r, void* b) {
    (void)b;
    res = r;
}
static void field(int n) { gos_advance((OSTime)n * VI_FIELD_TICKS); }
static void settle(void) { field(8); }   /* vacía la cola de órdenes (las cadenas de callbacks son de 3 como mucho) */
static s32 play_addr(void) {
    res = -99;
    DVDGetStreamPlayAddrAsync(blk, cb_res);
    settle();
    return res;
}
static s32 playing(void) {   /* estado de error de la unidad: 1 = suena */
    res = -99;
    DVDGetStreamErrorStatusAsync(blk, cb_res);
    settle();
    return res;
}
/* fin de pista: el test corta el stream por detrás; la 1.ª interrupción de AI ve posición 0 y «no suena»
 * (lbl_80277284 = 1) y la 2.ª cambia de pista según la repetición */
static void end_of_track(void) {
    DVDCancelStreamAsync(blk, NULL);
    settle();
    fn_800CDFB0(0);
    settle();
    CHECK(lbl_80277284.v == 1 && lbl_80277294.v == 0);
    fn_800CDFB0(0);
    settle();
}
/* RKO (14/11/26 15:20) — T8.2 (A): ayudas del modo encendido */
static void hasta(OSTime t) {   /* avanza el tiempo virtual hasta la hora t */
    if (t > OSGetTime()) gos_advance(t - OSGetTime());
}
static void encender(void) {   /* sonido encendido, SO, AI y DTK desde cero (tiempo virtual 0) */
    gos_sonido_fijar(1);
    memset(gmem_host(DTHREAD), 0, 0x3000);
    memset(gmem_host(0x80277680u), 0, 0x40);   /* .sbss del AI del SDK */
    gos_init(DTHREAD);
    AIInit(NULL);
    fn_800CDE74();
    evlog[0] = 0;
}

/* posición y longitud en el disco de audio/bgm/m<id>.trk (0 si no existe) */
static u32 fst_start(s32 id, u32* len) {
    char p[32];
    DVDFileInfo fi;
    snprintf(p, sizeof(p), "audio/bgm/m%03d.trk", (int)id);
    if (!DVDOpen(p, &fi)) return 0;
    *len = fi.length;
    return fi.startAddr;
}
/* bucle según la tabla de get_song (jumptable_80210638: bloques de 0x10 con li r0,1 / de 0xC con r4 = 0) */
static int song_loops(s32 id) {
    if ((id >= 2 && id <= 4) || (id >= 6 && id <= 8) || id == 20 || id == 21) return 0;
    return (id >= 0 && id <= 21) || (id >= 40 && id <= 71);
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    setenv("SCON4_DTK_TRAZA", "test_dtk_traza.tsv", 1);   /* T8.2: la traza (herramienta), en el directorio de trabajo */
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0 || gos_dvd_mount(argv[1]) != 0) return 1;
    memset(gmem_host(DTHREAD), 0, 0x3000);
    memset(gmem_host(0x81FF0400u), 0xA5, 0x80);   /* T8.2: DvdStream (y lo reservado): el apagado no lo toca, ni gos_init */
    gos_init(DTHREAD);   /* tiempo virtual a 0, sin alarmas */
    gos_ai_reset();
    blk = (u8*)gmem_host(BLK);
    u8* t1 = (u8*)gmem_host(T1);
    u8* t2 = (u8*)gmem_host(T2);
    static char p_m002[] = "audio/bgm/m002.trk", p_m003[] = "audio/bgm/m003.trk", p_m022[] = "audio/bgm/m022.trk";

    /* DTKInit */
    lbl_8027729C.v = 2;
    lbl_802772A8.v = T1;
    lbl_80277290.v = 1;
    lbl_80277294.v = 5;
    fn_800CDE74();
    CHECK(fn_800CDBA0() == 0 && fn_800CDB98() == NULL && lbl_802772A4.v == 0 && lbl_802772A0.v == 0);
    CHECK(lbl_80277290.v == 48000 && lbl_80277294.v == 0 && lbl_80277298.v == 0);
    CHECK(lbl_8027728D.v == 0xFF && lbl_8027728C.v == 0xFF);
    CHECK(AIGetStreamPlayState() == 0 && AIGetStreamVolLeft() == 0 && AIGetStreamVolRight() == 0);
    {
        AISCallback old = AIRegisterStreamCallback(NULL);
        CHECK(old == fn_800CDFB0);
        AIRegisterStreamCallback(old);
    }

    /* volumen parado: se guarda (izquierdo en 0x8D, derecho en 0x8C) y no llega a AI */
    fn_800CDB50(0x40, 0x80);
    CHECK(lbl_8027728D.v == 0x40 && lbl_8027728C.v == 0x80 && AIGetStreamVolLeft() == 0 && AIGetStreamVolRight() == 0);

    /* cola */
    CHECK(fn_800CDD8C(p_m022, t1, 0x3F, GFNP(cb_a)) == 1);   /* no está en el disco */
    CHECK(lbl_802772A4.v == 0 && lbl_802772A8.v == 0 && evlog[0] == 0);
    CHECK(fn_800CDD8C(p_m002, t1, 0x3F, GFNP(cb_a)) == 0);
    CHECK(lbl_802772A4.v == T1 && lbl_802772A0.v == T1 && lbl_802772A8.v == T1 && fn_800CDB98() == (void*)t1);
    CHECK(U32(t1, 0) == 0 && U32(t1, 4) == 0 && U32(t1, 0xC) == 0x3F && U32(t1, 0x10) == GFNU(cb_a));
    CHECK(FIH(t1)->startAddr == M002 && FIH(t1)->length == 0x48000);
    CHECK(!strcmp(evlog, "A8 ") && fn_800CDBA0() == 0);   /* parado: no arranca */
    CHECK(fn_800CDD8C(p_m003, t2, 0x11, GFNP(cb_b)) == 0);   /* su máscara no tiene el 8: no avisa */
    CHECK(U32(t1, 4) == T2 && U32(t2, 0) == T1 && U32(t2, 4) == 0 && lbl_802772A0.v == T2 && lbl_802772A8.v == T1);
    CHECK(FIH(t2)->startAddr == M003 && FIH(t2)->length == 0x68000 && !strcmp(evlog, "A8 "));

    /* DTKSetState(1): cambiando hasta que la unidad prepara el stream */
    CHECK(fn_800CDBA8(1) == 1 && fn_800CDBA0() == 3);
    CHECK(BLK_CMD(t1 + 0x14) == 6 && BLK_STATE(t1 + 0x14) == 1);   /* preparar, en curso */
    CHECK(U32(t1, 0x14 + 0x10) == M002 && U32(t1, 0x14 + 0x14) == 0x48000);   /* toda la pista */
    lbl_802772DC.v = -7;
    CHECK(fn_800CDBA8(0) == 0 && fn_800CDD1C(GFNP(cb_flush)) == 0 && get_song(0) == 0);
    CHECK(lbl_80277280.v == 0 && lbl_802772DC.v == -7);
    gos_advance(VI_FIELD_TICKS - 1);
    CHECK(fn_800CDBA0() == 3 && !strcmp(evlog, "A8 "));
    gos_advance(1);
    CHECK(fn_800CDBA0() == 1 && !strcmp(evlog, "A8 A1 ") && BLK_STATE(t1 + 0x14) == 0);
    CHECK(AIGetStreamPlayState() == 1 && AIGetStreamVolLeft() == 0x40 && AIGetStreamVolRight() == 0x80);
    CHECK(AIGetStreamSampleCount() == 0);
    CHECK(BLK_CMD(lbl_80241A48) == 8 && BLK_STATE(lbl_80241A48) == 1);   /* «parar al final», en curso */
    settle();
    CHECK(BLK_STATE(lbl_80241A48) == 0 && play_addr() == (s32)M002 && playing() == 1);

    /* volumen sonando: a AI en el acto */
    fn_800CDB50(0x20, 0x30);
    CHECK(AIGetStreamVolLeft() == 0x20 && AIGetStreamVolRight() == 0x30);

    /* backend mudo: la interrupción de AI no llega nunca → la pista no acaba */
    lbl_80277294.v = 0x1234;
    field(600);
    CHECK(fn_800CDBA0() == 1 && lbl_802772A8.v == T1 && lbl_80277294.v == 0x1234 && AIGetStreamSampleCount() == 0);
    CHECK(!strcmp(evlog, "A8 A1 "));

    /* pausa y reanudación */
    CHECK(fn_800CDBA8(2) == 1 && fn_800CDBA0() == 2 && AIGetStreamPlayState() == 0);
    CHECK(fn_800CDBA8(2) == 1 && fn_800CDBA8(4) == 1 && fn_800CDBA0() == 2);   /* ya en pausa; 4 solo desde parado */
    CHECK(!strcmp(evlog, "A8 A1 A4 "));
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    CHECK(fn_800CDBA8(1) == 1 && fn_800CDBA0() == 1 && AIGetStreamPlayState() == 1);
    CHECK(AIGetStreamVolLeft() == 0x20 && AIGetStreamVolRight() == 0x30 && !strcmp(evlog, "A8 A1 A4 A1 "));

    /* interrupción de AI simulada: posición (= inicio del stream) y después estado; suena → sigue */
    fn_800CDFB0(0);
    CHECK(BLK_CMD(lbl_802419B8) == 10 && BLK_STATE(lbl_802419B8) == 1);
    field(1);
    CHECK(lbl_80277294.v == M002 && BLK_CMD(lbl_802419E8) == 9 && BLK_STATE(lbl_802419E8) == 1);
    field(1);
    CHECK(lbl_80277284.v == 0 && fn_800CDBA0() == 1 && lbl_802772A8.v == T1 && BLK_STATE(lbl_802419E8) == 0);

    /* estado de la unidad: solo cuenta el byte bajo (0x100 = no suena) */
    lbl_80277294.v = 5;
    fn_800CE208(1, NULL);
    CHECK(lbl_80277284.v == 0 && lbl_80277294.v == 5);
    fn_800CE208(0x100, NULL);
    CHECK(lbl_80277284.v == 1 && lbl_80277294.v == 0);
    lbl_80277284.v = 0;

    /* fin de la pista 1 sin repetición: pasa a la 2 */
    evlog[0] = 0;
    DVDCancelStreamAsync(blk, NULL);
    settle();
    CHECK(playing() == 0 && fn_800CDBA0() == 1);
    fn_800CDFB0(0);
    settle();
    CHECK(lbl_80277284.v == 1 && lbl_80277294.v == 0 && fn_800CDBA0() == 1 && lbl_802772A8.v == T1);
    fn_800CDFB0(0);
    field(1);
    CHECK(lbl_80277284.v == 0 && fn_800CDBA0() == 3 && lbl_802772A8.v == T2 && !strcmp(evlog, "A10 "));
    CHECK(AIGetStreamPlayState() == 0 && AIGetStreamVolLeft() == 0 && AIGetStreamVolRight() == 0);
    CHECK(BLK_CMD(t2 + 0x14) == 6 && BLK_STATE(t2 + 0x14) == 1);
    field(1);
    CHECK(fn_800CDBA0() == 1 && !strcmp(evlog, "A10 B1 ") && AIGetStreamPlayState() == 1 && AIGetStreamVolLeft() == 0x20);
    settle();
    CHECK(play_addr() == (s32)M003);

    /* fin de la última sin repetición: vuelve a la primera y se para, sin pedir nada a la unidad */
    evlog[0] = 0;
    end_of_track();
    CHECK(fn_800CDBA0() == 0 && lbl_802772A8.v == T1 && AIGetStreamPlayState() == 0 && !strcmp(evlog, "B10 "));

    /* repetición 1: toda la cola en bucle */
    fn_800CDD14(1);
    CHECK(lbl_80277298.v == 1);
    evlog[0] = 0;
    CHECK(fn_800CDBA8(1) == 1);
    settle();
    CHECK(fn_800CDBA0() == 1 && play_addr() == (s32)M002 && !strcmp(evlog, "A1 "));
    evlog[0] = 0;
    end_of_track();
    CHECK(fn_800CDBA0() == 1 && lbl_802772A8.v == T2 && play_addr() == (s32)M003 && !strcmp(evlog, "A10 B1 "));
    evlog[0] = 0;
    end_of_track();   /* la última → la primera, sonando */
    CHECK(fn_800CDBA0() == 1 && lbl_802772A8.v == T1 && play_addr() == (s32)M002 && !strcmp(evlog, "B10 A1 "));

    /* repetición 2: la misma pista */
    fn_800CDD14(2);
    evlog[0] = 0;
    end_of_track();
    CHECK(fn_800CDBA0() == 1 && lbl_802772A8.v == T1 && play_addr() == (s32)M002 && !strcmp(evlog, "A10 A1 "));

    /* repetición 3 (fuera del switch): se queda cambiando sin pedir nada, como el original */
    fn_800CDD14(3);
    evlog[0] = 0;
    end_of_track();
    CHECK(fn_800CDBA0() == 3 && lbl_802772A8.v == T1 && !strcmp(evlog, "A10 ") && fn_800CDBA8(0) == 0);
    lbl_8027729C.v = 1;
    fn_800CDD14(0);

    /* DTKSetState(0): cancela; al acabar, evento 2 y parado (la cola se queda) */
    evlog[0] = 0;
    CHECK(fn_800CDBA8(0) == 1 && fn_800CDBA0() == 3);
    CHECK(AIGetStreamPlayState() == 0 && AIGetStreamVolLeft() == 0 && AIGetStreamVolRight() == 0);
    CHECK(BLK_CMD(lbl_80241958) == 7 && BLK_STATE(lbl_80241958) == 1);
    field(1);
    CHECK(fn_800CDBA0() == 0 && !strcmp(evlog, "A2 "));
    CHECK(lbl_802772A8.v == T1 && lbl_802772A4.v == T1 && lbl_802772A0.v == T2);
    CHECK(fn_800CDBA8(0) == 1 && playing() == 0 && play_addr() == 0);

    /* DTKSetState(4): preparar en pausa desde parado → pausa (evento 0x20) sin sonar; luego sonar */
    evlog[0] = 0;
    AISetStreamVolLeft(0x55);
    CHECK(fn_800CDBA8(4) == 1 && fn_800CDBA0() == 3 && BLK_CMD(t1 + 0x14) == 6);
    field(1);
    CHECK(fn_800CDBA0() == 2 && !strcmp(evlog, "A20 ") && AIGetStreamPlayState() == 0 && AIGetStreamVolLeft() == 0);
    CHECK(BLK_CMD(lbl_80241A18) == 8 && BLK_STATE(lbl_80241A18) == 1);
    settle();
    CHECK(play_addr() == (s32)M002 && playing() == 1);
    CHECK(fn_800CDBA8(1) == 1 && fn_800CDBA0() == 1 && AIGetStreamPlayState() == 1 && !strcmp(evlog, "A20 A1 "));

    /* DTKFlushTracks sonando: cancela y al acabar cierra, vacía y llama al callback una vez */
    evlog[0] = 0;
    lbl_80277288.v = 5;
    CHECK(fn_800CDD1C(GFNP(cb_flush)) == 1 && fn_800CDBA0() == 3 && lbl_80277280.v == GFNU(cb_flush));
    CHECK(BLK_CMD(lbl_80241988) == 7 && BLK_STATE(lbl_80241988) == 1);
    field(1);
    CHECK(fn_800CDBA0() == 0 && lbl_802772A4.v == 0 && lbl_802772A0.v == 0 && lbl_802772A8.v == 0);
    CHECK(lbl_80277280.v == 0 && lbl_80277288.v == 0 && AIGetStreamPlayState() == 0 && !strcmp(evlog, "F "));
    CHECK(playing() == 0);

    /* parado: pausa avisa (4) sin cambiar de estado; DTKFlushTracks en el acto; sin callback no llama a nada */
    evlog[0] = 0;
    CHECK(fn_800CDD8C(p_m002, t1, 0x3F, GFNP(cb_a)) == 0 && fn_800CDBA0() == 0);
    CHECK(fn_800CDBA8(2) == 1 && fn_800CDBA0() == 0);
    CHECK(fn_800CDD1C(GFNP(cb_flush)) == 1 && fn_800CDBA0() == 0 && lbl_802772A4.v == 0 && lbl_802772A8.v == 0);
    CHECK(lbl_80277280.v == 0 && !strcmp(evlog, "A8 A4 F "));
    CHECK(fn_800CDD1C(NULL) == 1 && !strcmp(evlog, "A8 A4 F "));

    /* sonar con la cola vacía: 1 en el acto; al encolar arranca solo */
    evlog[0] = 0;
    CHECK(fn_800CDBA8(1) == 1 && fn_800CDBA0() == 1 && AIGetStreamPlayState() == 0);
    CHECK(fn_800CDD8C(p_m003, t2, 0x11, GFNP(cb_b)) == 0 && fn_800CDBA0() == 3 && lbl_802772A8.v == T2);
    settle();
    CHECK(fn_800CDBA0() == 1 && !strcmp(evlog, "B1 ") && play_addr() == (s32)M003);
    CHECK(fn_800CDD1C(NULL) == 1);
    settle();
    CHECK(fn_800CDBA0() == 0 && lbl_802772A4.v == 0);

    /* get_song: cada id de la tabla (nombres de .sdata2) y algunos por sprintf → su fichero del FST */
    CHECK(lbl_802769B8.v == -1);   /* dato del DOL: sin bucle forzado */
    {
        s32 ids[64];
        int n = 0, bad = 0;
        for (s32 i = 0; i <= 21; i++) ids[n++] = i;
        for (s32 i = 40; i <= 71; i++) ids[n++] = i;
        for (s32 i = 80; i <= 83; i++) ids[n++] = i;
        ids[n++] = 100;
        ids[n++] = 151;
        for (int k = 0; k < n; k++) {
            s32 id = ids[k];
            u32 len = 0, start = fst_start(id, &len);
            int lp = song_loops(id), ok;

            lbl_802772E0.v = lbl_802772E4.v = 7;
            ok = start != 0 && get_song(id) == 1;
            ok &= lbl_802772DC.v == id && lbl_802772E0.v == 0 && lbl_802772E4.v == 0 && lbl_802772D8.v == lp;
            ok &= lbl_80277298.v == (lp ? 2 : 0) && fn_800CDBA0() == 3;
            ok &= lbl_802772A4.v == SONG && lbl_802772A0.v == SONG && lbl_802772A8.v == SONG;
            ok &= FIH(lbl_80241FC8)->startAddr == start && FIH(lbl_80241FC8)->length == len;
            ok &= U32(lbl_80241FC8, 0xC) == 0 && U32(lbl_80241FC8, 0x10) == 0;
            settle();
            ok &= fn_800CDBA0() == 1 && AIGetStreamPlayState() == 1 && play_addr() == (s32)start;
            ok &= get_song(0) == 0 && lbl_802772DC.v == id && fn_800CDBA0() == 3;   /* sonando: vacía y 0 */
            settle();
            ok &= fn_800CDBA0() == 0 && lbl_802772A4.v == 0 && playing() == 0;
            if (!ok) {
                fprintf(stderr, "FALLO get_song(%d)\n", (int)id);
                bad++;
            }
        }
        CHECK(n == 60 && bad == 0);
    }

    /* bucle forzado: manda sobre la tabla */
    lbl_802769B8.v = 0;
    CHECK(get_song(0) == 1 && lbl_802772D8.v == 0 && lbl_80277298.v == 0);   /* m000 va en bucle */
    settle();
    CHECK(fn_800CDD1C(NULL) == 1);
    settle();
    lbl_802769B8.v = 5;
    CHECK(get_song(2) == 1 && lbl_802772D8.v == 5 && lbl_80277298.v == 2);   /* m002 no */
    settle();
    CHECK(fn_800CDD1C(NULL) == 1);
    settle();
    lbl_802769B8.v = -1;
    CHECK(fn_800CDBA0() == 0 && lbl_802772A4.v == 0);

    /* sin fichero (m030; -1 → «m-01»): sin pista, pero «suena»; la siguiente petición lo vacía y devuelve 0 */
    CHECK(get_song(30) == 1 && lbl_802772DC.v == 30 && lbl_802772A4.v == 0 && lbl_802772A8.v == 0);
    CHECK(fn_800CDBA0() == 1 && lbl_80277298.v == 0);
    CHECK(get_song(0) == 0 && fn_800CDBA0() == 3);
    settle();
    CHECK(fn_800CDBA0() == 0 && lbl_802772DC.v == 30);
    CHECK(get_song(-1) == 1 && lbl_802772DC.v == -1 && lbl_802772A4.v == 0 && fn_800CDBA0() == 1);

    /* RKO (14/11/26 15:20) — T8.2 (A): el apagado no ha tocado la unidad virtual (GOS_STATE + 0x400) y gos_dvd_stream da ceros */
    {
        GosDvdStream g;
        const u8* d = (const u8*)gmem_host(0x81FF0400u);
        int i, igual = 1;

        for (i = 0; i < 0x80; i++) igual &= d[i] == 0xA5;
        CHECK(igual);
        memset(&g, 0x5A, sizeof(g));
        gos_dvd_stream(&g);
        CHECK(g.activo == 0 && g.corriendo == 0 && g.inicio == 0 && g.posicion == 0 && g.fines == 0 && g.t_fin == 0 && g.medios == 0);
    }

    /* RKO (14/11/26 09:02) — T8.1 (A) / RKO (14/11/26 15:20) — T8.2 (A): con el sonido ENCENDIDO. La interrupción de AI llega en
     * tiempo virtual (T8.1: al sonar, la cuenta empieza de 0 con el disparo a 48000 y 48000 × 843 ticks después
     * __DTKCallbackForAIInterrupt rearma el disparo y pregunta la posición) y la unidad del DVD-stream avanza: la pista acaba (T8.2) */
    {
        const OSTime F = VI_FIELD_TICKS, S1 = (OSTime)843 * 48000;   /* un campo; un «segundo» del DTK (48000 muestras) */
        const OSTime L = 12150;   /* una orden de la unidad con el sonido encendido (300 µs); preparar con AutoFinishing, 2L (RKO 22/11/26 22:13 — T8.18 B) */
        const u32 N2 = 0x48000 / 32 * 28, N3 = 0x68000 / 32 * 28;      /* m002: 258048 muestras (5,37 s); m003: 372736 (7,76 s) */
        GosDvdStream g;
        OSTime ts, tend, tend1, ts2, tr, ta, te, t;
        u32 m;
        int bad;

        /* 1. una pista, repetición 0 */
        encender();
        CHECK(fn_800CDD8C(p_m002, t1, 0x3F, GFNP(cb_a)) == 0);
        CHECK(fn_800CDBA8(1) == 1 && fn_800CDBA0() == 3);
        gos_dvd_stream(&g);
        CHECK(g.activo == 0 && g.fines == 0 && g.medios == 1686);
        gos_advance(L - 1);   /* preparar sin AutoFinishing (tras gos_init): UNA orden, al tick (RKO 22/11/26 22:13 — T8.18 B) */
        CHECK(fn_800CDBA0() == 3);
        gos_advance(1);
        ts = OSGetTime();
        tend = tend1 = ts + (OSTime)N2 * 843;
        CHECK(fn_800CDBA0() == 1 && AIGetStreamPlayState() == 1 && AIGetStreamTrigger() == 48000);
        gos_dvd_stream(&g);
        CHECK(g.activo && g.corriendo && g.inicio == M002 && g.longitud == 0x48000 && g.sig_inicio == M002 && g.muestras == 0);
        CHECK(g.posicion == M002 && g.t_fin_prevista == tend && g.parar_al_final == 0);
        settle();
        gos_dvd_stream(&g);
        CHECK(g.parar_al_final == 1 && g.muestras == (u32)(8 * F * 2 / 1686));
        lbl_80277294.v = 0x1234;
        hasta(ts + S1 - 1);
        CHECK(AIGetStreamSampleCount() == 47999 && AIGetStreamTrigger() == 48000 && lbl_80277294.v == 0x1234);
        gos_advance(1);
        CHECK(AIGetStreamTrigger() == 96000);
        hasta(ts + S1 + L);   /* E2 01: 48014 muestras = 1714 bloques = 0xD640 B → 0x8000 (alineada a 32 KiB) (RKO 22/11/26 22:13 — T8.18 B) */
        CHECK(lbl_80277294.v == M002 + 0x8000 && fn_800CDBA0() == 1 && lbl_80277284.v == 0 && lbl_802772A8.v == T1);
        hasta(ts + 5 * S1 + L);   /* 240014 muestras = 8571 bloques = 0x42F60 B → 0x40000 (RKO 22/11/26 22:13 — T8.18 B) */
        CHECK(lbl_80277294.v == M002 + 0x40000 && lbl_80277284.v == 0 && AIGetStreamTrigger() == 48000 * 6);
        /* la cuenta de la AI y la del stream van juntas (se rebasan a las mismas horas) */
        bad = 0;
        for (t = OSGetTime() + 1; t < tend - 2 * F; t += 1234567) {
            hasta(t);
            gos_dvd_stream(&g);
            bad += g.muestras != AIGetStreamSampleCount() || g.posicion != M002 + 32 * (g.muestras / 28);
        }
        CHECK(bad == 0);
        /* el final, al tick: «¿suena?» = 1 en tend - 1 y 0 desde tend (órdenes de L ticks con la cola libre) (RKO 22/11/26 22:13 — T8.18 B) */
        hasta(tend - 1 - L);
        res = -99;
        DVDGetStreamErrorStatusAsync(blk, cb_res);
        hasta(tend - 1);
        CHECK(res == 1);
        gos_dvd_stream(&g);
        CHECK(g.activo && g.muestras == N2 - 1 && g.posicion == M002 + 0x48000 - 32 && g.fines == 0 && g.t_fin_prevista == tend);
        res = -99;
        DVDGetStreamErrorStatusAsync(blk, cb_res);
        gos_advance(1);
        gos_dvd_stream(&g);
        CHECK(!g.activo && !g.corriendo && g.fines == 1 && g.t_fin == tend && g.posicion == M002 && g.muestras == 0);
        CHECK(g.parar_al_final == 0 && g.t_fin_prevista == 0);
        hasta(tend - 1 + L);
        CHECK(res == 0);
        /* el DTK: lo ve en la consulta del segundo 6 (E2 00 = 0 → lbl_80277284) y en la del 7 se para */
        CHECK(fn_800CDBA0() == 1 && lbl_80277284.v == 0);
        hasta(ts + 6 * S1 + 2 * L - 1);   /* E2 01 y E2 00 seguidas: 2L (RKO 22/11/26 22:13 — T8.18 B) */
        CHECK(lbl_80277284.v == 0 && lbl_80277294.v == M002);   /* E2 01 tras el final: el principio de la pista */
        gos_advance(1);
        CHECK(lbl_80277284.v == 1 && lbl_80277294.v == 0 && fn_800CDBA0() == 1);
        hasta(ts + 7 * S1 + L - 1);
        CHECK(fn_800CDBA0() == 1 && !strcmp(evlog, "A8 A1 "));
        gos_advance(1);
        CHECK(fn_800CDBA0() == 0 && lbl_802772A8.v == T1 && AIGetStreamPlayState() == 0 && !strcmp(evlog, "A8 A1 A10 "));
        field(600);
        gos_dvd_stream(&g);
        CHECK(fn_800CDBA0() == 0 && !strcmp(evlog, "A8 A1 A10 ") && !g.activo && g.fines == 1);

        /* 2. repetición 1: m002 → m003 → m002, cada una a su hora */
        encender();
        fn_800CDD14(1);
        CHECK(fn_800CDD8C(p_m002, t1, 0x3F, GFNP(cb_a)) == 0 && fn_800CDD8C(p_m003, t2, 0x11, GFNP(cb_b)) == 0);
        CHECK(fn_800CDBA8(1) == 1);
        gos_advance(L);
        ts = OSGetTime();
        tend = ts + (OSTime)N2 * 843;
        hasta(ts + 7 * S1 + L);   /* para m002 (una orden) y pide preparar m003 */
        CHECK(fn_800CDBA0() == 3 && lbl_802772A8.v == T2 && AIGetStreamPlayState() == 0 && !strcmp(evlog, "A8 A1 A10 "));
        gos_dvd_stream(&g);
        CHECK(!g.activo && g.fines == 1 && g.t_fin == tend);
        gos_advance(2 * L - 1);   /* preparar con AutoFinishing (lo puso el «parar al final» de m002) y sin stream: DOS órdenes (RKO 22/11/26 22:13 — T8.18 B) */
        CHECK(fn_800CDBA0() == 3);
        gos_advance(1);
        ts2 = OSGetTime();
        CHECK(fn_800CDBA0() == 1 && !strcmp(evlog, "A8 A1 A10 B1 ") && AIGetStreamPlayState() == 1);
        gos_dvd_stream(&g);
        CHECK(g.activo && g.corriendo && g.inicio == M003 && g.longitud == 0x68000 && g.muestras == 0);
        CHECK(g.t_fin_prevista == ts2 + (OSTime)N3 * 843);
        hasta(ts2 + 8 * S1 + 2 * L);   /* m003 acaba entre el segundo 7 y el 8; el 8 lo ve */
        CHECK(fn_800CDBA0() == 1 && lbl_80277284.v == 1 && lbl_802772A8.v == T2);
        hasta(ts2 + 9 * S1 + 3 * L);   /* el 9 vuelve a la primera (toda la cola en bucle): cancelar + preparar (2) (RKO 22/11/26 22:13 — T8.18 B) */
        CHECK(fn_800CDBA0() == 1 && lbl_802772A8.v == T1 && !strcmp(evlog, "A8 A1 A10 B1 B10 A1 "));
        gos_dvd_stream(&g);
        CHECK(g.activo && g.inicio == M002 && g.fines == 2 && g.t_fin == ts2 + (OSTime)N3 * 843 && g.muestras == 0);

        /* 3. repetición 2: re-prepara la misma pista; el hueco de la consola, del final a la nueva preparación */
        encender();
        fn_800CDD14(2);
        CHECK(fn_800CDD8C(p_m002, t1, 0x3F, GFNP(cb_a)) == 0 && fn_800CDBA8(1) == 1);
        gos_advance(L);
        ts = OSGetTime();
        tend = ts + (OSTime)N2 * 843;
        hasta(ts + 7 * S1 + L);
        CHECK(fn_800CDBA0() == 3 && lbl_802772A8.v == T1 && !strcmp(evlog, "A8 A1 A10 "));
        gos_advance(2 * L - 1);   /* re-preparar con AutoFinishing: dos órdenes (RKO 22/11/26 22:13 — T8.18 B) */
        CHECK(fn_800CDBA0() == 3);
        gos_advance(1);
        CHECK(fn_800CDBA0() == 1 && !strcmp(evlog, "A8 A1 A10 A1 ") && AIGetStreamTrigger() == 48000);
        gos_dvd_stream(&g);
        CHECK(g.activo && g.corriendo && g.inicio == M002 && g.muestras == 0 && g.fines == 1 && g.t_fin == tend);
        CHECK(OSGetTime() - tend == 7 * S1 + 3 * L - (OSTime)N2 * 843);   /* 65 749 986 ticks: 1,62 s (con un campo por orden, 1,66) (RKO 22/11/26 22:13 — T8.18 B) */
        hasta(OSGetTime() + (OSTime)N2 * 843);   /* la segunda vuelta dura lo mismo */
        gos_dvd_stream(&g);
        CHECK(!g.activo && g.fines == 2 && g.t_fin == OSGetTime());

        /* 4. la pausa del DTK: la AI parada no avanza la pista; «¿suena?» sigue a 1; al reanudar, el final se corre */
        encender();
        CHECK(fn_800CDD8C(p_m002, t1, 0x3F, GFNP(cb_a)) == 0 && fn_800CDBA8(1) == 1);
        gos_advance(L);
        ts = OSGetTime();
        hasta(ts + 2 * S1 + 12345);
        CHECK(fn_800CDBA8(2) == 1 && fn_800CDBA0() == 2 && AIGetStreamPlayState() == 0);
        gos_dvd_stream(&g);
        m = g.muestras;
        CHECK(m == 96014 && g.activo && !g.corriendo && g.t_fin_prevista == 0);
        field(600);
        gos_dvd_stream(&g);
        CHECK(g.muestras == m && g.activo && g.fines == 0 && playing() == 1);
        CHECK(fn_800CDBA8(1) == 1 && fn_800CDBA0() == 1);
        tr = OSGetTime();
        gos_dvd_stream(&g);
        CHECK(g.corriendo && g.muestras == m && g.t_fin_prevista == tr + (OSTime)(N2 - m) * 843);
        hasta(tr + (OSTime)(N2 - m) * 843 - 1);
        gos_dvd_stream(&g);
        CHECK(g.activo && g.fines == 0 && g.muestras == N2 - 1);
        gos_advance(1);
        gos_dvd_stream(&g);
        CHECK(!g.activo && g.fines == 1 && g.t_fin == OSGetTime());
        CHECK(fn_800CDBA8(0) == 1);
        settle();
        CHECK(fn_800CDBA0() == 0);

        /* 5. la unidad sola (órdenes directas; el DTK sin pista no pregunta nada) */
        encender();
        res = -99;
        DVDPrepareStreamAbsAsync(blk, 0x8000, M002, cb_res);
        field(1);
        CHECK(res == 0 && BLK_STATE(blk) == 0);
        gos_dvd_stream(&g);
        CHECK(g.activo && !g.corriendo && g.inicio == M002 && g.longitud == 0x8000 && g.muestras == 0);
        AISetStreamPlayState(1);
        ta = OSGetTime();
        /* sin «parar al final» da vueltas a la misma sin hueco: 28672 muestras por vuelta */
        hasta(ta + 3 * (OSTime)28672 * 843 + 5);
        gos_dvd_stream(&g);
        CHECK(g.activo && g.fines == 3 && g.muestras == 0 && g.t_fin == ta + 3 * (OSTime)28672 * 843 && g.posicion == M002);
        /* un E1 con stream y sin AutoFinishing: pasa a ser la siguiente, la en curso sigue */
        DVDPrepareStreamAbsAsync(blk, 0x10000, M003, cb_res);
        field(1);
        CHECK(res == 0 && BLK_STATE(blk) == 0);
        gos_dvd_stream(&g);
        CHECK(g.inicio == M002 && g.sig_inicio == M003 && g.sig_longitud == 0x10000 && g.fines == 3);
        hasta(ta + 4 * (OSTime)28672 * 843);
        gos_dvd_stream(&g);
        CHECK(g.activo && g.inicio == M003 && g.longitud == 0x10000 && g.fines == 4 && g.muestras == 0);
        /* «parar al final»: al final de m003 (57344 muestras), sin stream y con la posición al principio */
        DVDStopStreamAtEndAsync(blk, cb_res);
        field(1);
        gos_dvd_stream(&g);
        CHECK(res == 0 && g.parar_al_final && g.activo);
        te = ta + (4 * (OSTime)28672 + 57344) * 843;
        hasta(te - 1);
        gos_dvd_stream(&g);
        CHECK(g.activo && g.fines == 4 && g.posicion == M003 + 0x10000 - 32);
        gos_advance(1);
        gos_dvd_stream(&g);
        CHECK(!g.activo && g.fines == 5 && g.t_fin == te && g.posicion == M003 && !g.parar_al_final);
        CHECK(play_addr() == (s32)M003 && playing() == 0);
        /* AutoFinishing (puesto por «parar al final»): sin stream se prepara (dos órdenes, 2L al tick); con stream se ignora (9, -2) */
        res = -99;
        DVDPrepareStreamAbsAsync(blk, 0x8000, M002, cb_res);
        gos_advance(2 * L - 1);   /* RKO (22/11/26 22:13) — T8.18 (B) */
        CHECK(res == -99);
        gos_advance(1);
        gos_dvd_stream(&g);
        CHECK(res == 0 && g.activo && g.inicio == M002 && g.muestras == 0);
        DVDStopStreamAtEndAsync(blk, NULL);
        field(1);
        res = -99;
        DVDPrepareStreamAbsAsync(blk, 0x10000, M003, cb_res);
        field(1);
        gos_dvd_stream(&g);
        CHECK(res == -2 && BLK_STATE(blk) == 9 && g.sig_inicio == M002 && g.inicio == M002);
        /* cancelar: sin stream; la posición se queda */
        hasta(OSGetTime() + (OSTime)20000 * 843);
        DVDCancelStreamAsync(blk, NULL);
        field(1);
        gos_dvd_stream(&g);
        m = g.posicion;
        CHECK(!g.activo && m > M002 && !g.parar_al_final);
        field(60);
        gos_dvd_stream(&g);
        CHECK(g.posicion == m && playing() == 0 && play_addr() == (s32)(m & ~0x7FFFu));
        /* «parar al final» sin stream: la unidad ignora el E1 siguiente (el SDK devuelve 0) hasta cancelar (Dolphin) */
        DVDStopStreamAtEndAsync(blk, NULL);
        field(1);
        res = -99;
        DVDPrepareStreamAbsAsync(blk, 0x8000, M002, cb_res);
        field(1);
        CHECK(res == 0 && BLK_STATE(blk) == 0 && playing() == 0);
        DVDCancelStreamAsync(blk, NULL);
        field(1);
        DVDPrepareStreamAbsAsync(blk, 0x8000, M002, cb_res);
        field(1);
        CHECK(res == 0 && playing() == 1);
        /* RKO (14/11/26 16:27) — T8.2 (R): una pista vacía (longitud 0, inicio ≠ 0) sin «parar al final» se queda quieta: ningún
         * final nuevo por muchas veces que se ponga al día (antes, uno por cada orden con muestras de por medio) */
        DVDCancelStreamAsync(blk, NULL);
        field(1);
        DVDPrepareStreamAbsAsync(blk, 0, M003, cb_res);
        field(1);
        gos_dvd_stream(&g);
        m = g.fines;
        CHECK(res == 0 && g.activo && g.inicio == M003 && g.longitud == 0 && playing() == 1 && playing() == 1 && play_addr() == (s32)M003);
        gos_dvd_stream(&g);
        CHECK(g.activo && g.fines == m && g.muestras == 0 && g.posicion == M003);
        /* a 32 029 Hz: 1264,5 ticks por muestra (redondeo arriba de los medios ticks) */
        {
            void guest___AI_set_stream_sample_rate_80176914(u32 rate);

            DVDCancelStreamAsync(blk, NULL);
            field(1);
            AISetStreamPlayState(0);
            guest___AI_set_stream_sample_rate_80176914(AI_SAMPLERATE_32KHZ);
            DVDPrepareStreamAbsAsync(blk, 0x8000, M002, cb_res);
            field(1);
            CHECK(res == 0 && AIGetStreamSampleRate() == 0 && AIGetStreamPlayState() == 0);
            AISetStreamPlayState(1);
            ta = OSGetTime();
            AISetStreamTrigger(1001);   /* una interrupción a media muestra de tick: borrar AIINT no rebasa el reloj */
            gos_dvd_stream(&g);
            m = g.fines;   /* los finales se cuentan desde gos_init */
            CHECK(g.corriendo && g.medios == 2529 && g.t_fin_prevista == ta + 36255744);   /* 28672 × 2529 / 2 */
            hasta(ta + 1264);
            gos_dvd_stream(&g);
            CHECK(g.muestras == 0);
            gos_advance(1);
            gos_dvd_stream(&g);
            CHECK(g.muestras == 1);
            hasta(ta + 36255744 - 1);
            gos_dvd_stream(&g);
            CHECK(g.fines == m && g.muestras == 28671 && g.activo);
            gos_advance(1);
            gos_dvd_stream(&g);
            CHECK(g.fines == m + 1 && g.t_fin == ta + 36255744 && g.muestras == 0 && g.activo);   /* sin «parar al final»: vuelta */
            /* un stream que empieza a mitad del tramo del reloj, en una muestra impar: el final, con el redondeo arriba */
            {
                u64 h;

                DVDCancelStreamAsync(blk, NULL);
                field(1);
                t = OSGetTime();
                while ((t + L - ta) * 2 / 2529 % 2 == 0) t += 1000;   /* preparar sin AutoFinishing: una orden, L (RKO 22/11/26 22:13 — T8.18 B) */
                hasta(t);
                DVDPrepareStreamAbsAsync(blk, 0x8000, M002, cb_res);
                gos_advance(L);
                h = (u64)(OSGetTime() - ta) * 2 / 2529;
                gos_dvd_stream(&g);
                CHECK(h % 2 == 1 && g.muestras == 0 && g.t_fin_prevista == ta + (OSTime)(((h + 28672) * 2529 + 1) / 2));
                hasta(g.t_fin_prevista - 1);
                gos_dvd_stream(&g);
                CHECK(g.fines == m + 1 && g.muestras == 28671);
                gos_advance(1);
                gos_dvd_stream(&g);
                CHECK(g.fines == m + 2 && g.t_fin == OSGetTime() && g.muestras == 0);
            }
        }
        gos_sonido_fijar(0);

        /* 6. la traza: el final de la prueba 1 a su hora exacta, interrupciones de AI y órdenes de los dos modos */
        {
            FILE* f = fopen("test_dtk_traza.tsv", "r");
            char linea[512], pref[48];
            int fin1 = 0, aiint = 0, suena = 0, sonido0 = 0;

            CHECK(f != NULL);
            snprintf(pref, sizeof(pref), "%lld\t", (long long)tend1);
            while (f && fgets(linea, sizeof(linea), f)) {
                sonido0 |= !strcmp(linea, "# sonido=0\n");
                fin1 |= !strncmp(linea, pref, strlen(pref)) && strstr(linea, "\tFIN\t0\t") != NULL && strstr(linea, "parada");
                aiint += strstr(linea, "\tAIINT\t") != NULL;
                suena += strstr(linea, "\tE2-suena\t") != NULL;
            }
            if (f) fclose(f);
            CHECK(sonido0 && fin1 && aiint > 20 && suena > 20);
        }
    }

    printf("test_dtk: %s\n", fails ? "FALLO" : "OK");
    gos_dvd_unmount();
    gmem_shutdown();
    return fails != 0;
}
