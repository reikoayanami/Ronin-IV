/* RKO (10/12/26 16:18) — T9.18a (A): EL JUEGO EN LA APP DE LA VITA (scon4, SCON40000). app_main.c busca la ISO (T9.17), inicia vitaGL con el pool fijado y, si la
 * ISO está, llama a app_juego_arrancar: el juego arranca desde ESA ruta con tres hilos (render-nucleo.md): «scon4-juego» (núcleo 0, pila grande de
 * plat_hilo_juego, las corrutinas del juego dentro), el trabajador de gxcola (núcleo 1: gxgl_frame_cpu, sin GL) y «scon4-render» (núcleo 2:
 * gxgl_frame_gl, la presentación 960×544 16:9, appb_encima y el swap). La FIFO de GX en modo búfer; en cada copia al XFB (diagnóstico de gxfifo) la
 * FIFO del frame se copia a uno de dos búferes (contrato 3) y se mete en gxcola; la barrera c1 al salir de fn_80011884 (--wrap) y la de reserva al
 * empezar cada frame lógico (contrato 1). Mando en vivo: vita_mandos.h (SCON4_PAD_LIVE) con el lector de aquí (sceCtrl Ext2 | trasero → appb_mando).
 * Salir: Select+Start mantenidos 2 s (sin el menú de B: con él, mv_entrada nunca deja pasar los dos juntos) o app_salir (B: «Salir del port»).
 * Registro: ux0:data/scon4/registros/app.txt (el de app_main.c, que se reescribe entero en cada volcado) + una línea cada ~10 s; stderr del juego en
 * registros/juego.log, UNIMPL en registros/unimpl.tsv (y su tabla al final de app.txt al salir). Ganchos de B: app_b.h (débiles aquí). Solo la Vita. */
#ifndef SCON4_VITA_APP_JUEGO_H
#define SCON4_VITA_APP_JUEGO_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* el registro de app_main.c: lo que hay escrito y cómo se vuelca (app_juego lo usa con su cerrojo) */
typedef struct AppRegistro {
    char* buf;
    unsigned cap;
    unsigned* n;
    int (*volcar)(void);
} AppRegistro;

/* arranca el juego (no vuelve: sale con plat_salir). iso = la ruta elegida por iso_buscar; t0_us = plat_us() al entrar en main (para el arranque);
 * fpscr_render = el FPSCR del hilo que inició vitaGL (el del render y el de gxcola, como el banco hilos=3) */
void app_juego_arrancar(const char* iso, const AppRegistro* reg, uint64_t t0_us, uint32_t fpscr_render);

#ifdef __cplusplus
}
#endif
#endif
