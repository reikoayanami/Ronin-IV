/* RKO (26/09/26 16:10) — T4.4: temporización de VI (retrace) del port. Solo la parte de tiempo y sincronización que
 * usa GNT4 (VIInit, VIWaitForRetrace, callbacks pre/post); framebuffer y modos de vídeo llegan en F7 (aurora).
 * El retrace es una alarma periódica interna de un campo NTSC (59,94 Hz = 675675 ticks de 40,5 MHz), así que el
 * bucle ocioso del planificador salta al siguiente frame igual que a cualquier alarma: tiempo virtual y determinista.
 * Semántica del manejador como __VIRetraceHandler del SDK: ++contador, PreCB(contador), PostCB(contador) y despertar a
 * quien espera en VIWaitForRetrace. */
#include "os/gos.h"
#include "os/sontraza.h"   /* RKO (22/11/26 20:17) — T8.18 (B): traza SV1 */

#include <stdio.h>
#include <stdlib.h>

#define VI_ALARM 0x81FF0100u /* GOS_STATE + 0x100 (RunQueue ocupa 0x81FF0000-0x81FF00FF) */
#define VI_QUEUE 0x81FF0130u

static u32 retrace_count;
static VIRetraceCallback pre_cb, post_cb;
static int vi_ready;
/* RKO (29/09/26 22:01) — T5.40: tope determinista de frames (SCON4_MAX_FRAMES, para tools/frontier.sh): al llegar, sale con
 * código 4 (atexit escribe el informe de UNIMPL). 0 = sin tope. */
static u32 max_frames;
/* RKO (17/11/26 14:44) — T8.7 (C): el tope cuenta los retrace de toda la ejecución: tras un reinicio en caliente (OSResetSystem), VIInit vuelve a
 * poner a 0 el contador que ve el juego, pero no este (herramienta; sin reinicio, igual que retrace_count) */
static u32 retrace_total;

static void vi_retrace(OSAlarm* alarm, void* ctx) {
    (void)alarm, (void)ctx;
    if (gos_sontraza_activa()) gos_sontraza("VR", 2, DP(gu32, 0x80223464u)->v, DP(gu32, 0x80223468u)->v, 0, 0);   /* RKO (22/11/26 20:17) — T8.18 (B): traza SV1 */
    ++retrace_count;
    ++retrace_total;
    if (max_frames && retrace_total >= max_frames) {
        fprintf(stderr, "scon4: tope de %u frames\n", max_frames);
        exit(4);
    }
    if (pre_cb) pre_cb(retrace_count);
    if (post_cb) post_cb(retrace_count);
    OSWakeupThread(DP(OSThreadQueue, VI_QUEUE));
}

void VIInit(void) {
    if (vi_ready) return;
    vi_ready = 1;
    retrace_count = 0;
    {
        const char* mf = getenv("SCON4_MAX_FRAMES");

        max_frames = mf ? (u32)strtoul(mf, NULL, 0) : 0;
    }
    pre_cb = post_cb = NULL;
    OSInitThreadQueue(DP(OSThreadQueue, VI_QUEUE));
    OSAlarm* a = DP(OSAlarm, VI_ALARM);
    OSCreateAlarm(a);
    OSSetPeriodicAlarm(a, OSGetTime() + VI_FIELD_TICKS, VI_FIELD_TICKS, vi_retrace);
}

void VIWaitForRetrace(void) {
    int e = OSDisableInterrupts();
    u32 start = retrace_count;
    do {
        OSSleepThread(DP(OSThreadQueue, VI_QUEUE));
    } while (start == retrace_count);
    OSRestoreInterrupts(e);
}

VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback cb) {
    int e = OSDisableInterrupts();
    VIRetraceCallback old = pre_cb;
    pre_cb = cb;
    OSRestoreInterrupts(e);
    return old;
}

VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback cb) {
    int e = OSDisableInterrupts();
    VIRetraceCallback old = post_cb;
    post_cb = cb;
    OSRestoreInterrupts(e);
    return old;
}

u32 VIGetRetraceCount(void) { return retrace_count; }

/* RKO (22/11/26 23:41) — T8.19 (B): VIGetNextField (0x80174850, vi.c del SDK), el campo que viene. Lo usa solo el reproductor de vídeo
 * (HVQM4PlayerEx 0x800CBD50, cuando VideoState+0x3C4 == 1: compara con +0x3C8 para presentar en el campo bueno). El asm, entre
 * OSDisableInterrupts y OSRestoreInterrupts: GetCurrentDisplayPosition lee los contadores de VI (hct/vct, 0xCC00202C/2E), media línea
 * h = 2·(vct−1) + (hct−1)/hlw; campo actual c = 1 si h < CurrTiming->nhlines (+0x18; el primer campo del cuadro), si no 0; y devuelve
 * (c ^ 1) ^ (HorVer.AdjustedDispPosY & 1) (HorVer .bss 0x80245498, +0xA).
 * En el port no hay contadores de VI: el retrace es la alarma periódica de un campo (vi_retrace), así que el campo actual sale de la
 * paridad de esa alarma, coherente con ella. Como en el SDK (__VIInit pone DI0 a mitad del cuadro, 0x1000 | (nhlines/2 + 1) en 0xCC002030
 * —0x8017339C—, y DI1 en 0xCC002034 —0x80173378—), hay un retrace por campo y se alternan: tomo los retrace impares (el 1.º tras VIInit, el 3.º…) como el principio del
 * primer campo (c = 1) y los pares, y el tramo antes del 1.º, como el segundo (c = 0). Qué paridad tenía la consola al encender no lo dice
 * el asm (depende del hardware al arrancar): decisión documentada, determinista, que el reproductor (T8.22) contrastará con Dolphin.
 * Diferencia aceptada: DI0 cae media línea (1287 ticks) antes del segundo campo; con la alarma uniforme del port no existe ese medio.
 * HorVer se lee de la RAM de consola como el asm (en el port nadie lo escribe: 0, el de 640×480 NTSC con viYOrigin 0). */
#define VI_HORVER_ADJ_DISP_POS_Y 0x802454A2u /* HorVer + 0xA */
u32 VIGetNextField(void);

u32 VIGetNextField(void) {
    int e = OSDisableInterrupts();
    u32 c = retrace_count & 1u; /* 1 = primer campo del cuadro */
    OSRestoreInterrupts(e);
    return (c ^ 1u) ^ (DP(gu16, VI_HORVER_ADJ_DISP_POS_Y)->v & 1u);
}

/* RKO (26/09/26 21:49) — T5.14: configuración de VI (sin salida de vídeo hasta F7): se registra y ya */
static u32 next_fb;

/* para tests: gos_init nuevo → VIInit vuelve a armar la alarma. RKO (17/11/26 14:44) — T8.7 (C): y, como en el reinicio en caliente, sin el XFB pedido */
void gos_vi_reset(void) {
    vi_ready = 0;
    next_fb = 0;
}
void VISetNextFrameBuffer(void* fb) { next_fb = GADDR(fb); }
void VIConfigure(void* rm) { (void)rm; }
void VISetBlack(int black) { (void)black; }
void VIFlush(void) {}
u32 VIGetTvFormat(void) { return 0; } /* NTSC */

/* RKO (02/10/26 14:46) — T5.47: VIGetDTVStatus (vi.c del SDK): en la consola, bit 0 del registro VI 0xCC00206E (cable de
 * componentes / 480p disponible). El port no tiene ese hardware: 0, como sin cable (m_boot no ofrece el progresivo).
 * ppcdiff no puede compararla (el asm lee el registro). */
u32 VIGetDTVStatus(void);

u32 VIGetDTVStatus(void) { return 0; }
