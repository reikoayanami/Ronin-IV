/* RKO (17/11/26 14:45) — T8.7 (C): el reinicio en caliente del port (ADR 007, decisión del usuario «本体メモリーカード画面へ»: volver al arranque
 * dentro del port, sin cerrar la ventana). OSResetSystem (port/src/os/osinit.c) apunta el código, gos_reiniciar abandona los hilos del juego
 * y gos_run_main vuelve a scon4_core.c, que llama aquí y después repite gos_init y gos_run_main con el main del DOL. Esto deja la máquina
 * como en un arranque nuevo del proceso salvo lo que la consola conserva en un reinicio:
 *   - MEM1 entera a cero y otra vez el DOL, el FST y los globales bajos del IPL (boot_from_iso), como al arrancar el proceso (gmem_init da la
 *     RAM a cero). En la consola la RAM no se borra, pero el arranque recarga el DOL, el CRT pone el .bss a cero y ClearArena borra la arena
 *     (la región guardada de __OSRebootParams es 0): lo que el juego puede leer sale igual. La ventana de pilas y GOS_STATE
 *     (0x81800000-0x82000000, solo del port) también a cero: las corrutinas ya están liberadas (gos_run_main) y gos_init repone el SO, el
 *     AI y el DVD-stream, la ARAM pendiente y el aparato de la tarjeta.
 *   - Los estáticos del host de clase «juego» (tools/estado_host.tsv) que gos_init y los init del juego no reponen: el modelo del r7 de la
 *     VM SEQ (seqtrace.c), los r26/r29 de la consola de seq_main.c y tcg_upd.c (cf1754_r31, de code_800cf300.c, se escribe siempre antes de
 *     leerse), los registros de hardware de GX que el juego relee (gxi_mmio, a 0), la z de borrado del EFB (la de __GXInitGX) y el callback
 *     de GXDrawDone; OSInit (initialized) y el código de reinicio los pone OSResetSystem; el mando (current, motores) PADInit y pad.c; el
 *     group_sp de MusyX, sndInit; vi.c (contador, callbacks, XFB), VIInit y gos_vi_reset.
 *   - SE CONSERVAN, como en la consola: la tarjeta virtual con su imagen (antes se vuelca lo pendiente al disco: gos_tarjeta_volcar, A; su
 *     aparato lo repone gos_init), la ARAM (16 MiB: el juego la vuelve a llenar antes de leerla; con el sonido apagado ARAlloc da 0) y el
 *     reloj virtual (gos.c: la hora sigue; la semilla de seed_random(OSGetTick()) sale otra, como en la consola). Del host: la ventana, el
 *     audio (salida.c consume las fotos del DVD-stream, que gos_init deja parado), el mando en vivo, la tabla y la grabación (el frame
 *     lógico sigue contando: pad.c), los registros y el tope de frames (vi.c cuenta todos los retrace), y guestfn (las direcciones
 *     sintéticas, idempotentes).
 *   - RKO (24/11/26 13:18) — T8.26 (A): con el sonido encendido, también la SRAM (el «RTC» del port en os/sram.c: OSInit la vuelve a leer en
 *     gos_sram_arranque, con el modo de sonido y el flashID que escribió el juego); apagado, Scb a cero como siempre.
 * Determinista: nada del host entra. Lo que hay detrás de los for (;;) de los llamadores no se ejecuta nunca. */
#include <stdio.h>
#include <string.h>

#include "boot.h"
#include "coro.h"
#include "game/sdk.h"
#include "guest/gmem.h"
#include "guestmem.h"
#include "os/gos.h"
#include "os/tarjeta.h"

#include "reinicio.h"

extern u32 seq_exec_r26;           /* src/game/seq_main.c */
extern u32 tcg_upd_r29;            /* src/game/tcg_upd.c */
extern u32 gxi_copy_clear_z;       /* port/src/os/gx/gx_framebuf.c */
extern u8 gxi_mmio[0x10000];       /* port/src/os/gx/gx_misc.c */
void GXSetDrawDoneCallback(void (*cb)(void)); /* gx_misc.c */
void gos_seqtrace_reinicio(void);  /* port/src/os/seqtrace.c */

int scon4_reinicio(const char* iso) {
    BootState bs;

    if (gstack_in_use() != 0) { /* gos_run_main las libera todas al volver */
        fprintf(stderr, "scon4: reinicio: quedan %u pilas de corrutina en uso\n", gstack_in_use());
        return -1;
    }
    gos_tarjeta_volcar(); /* A (tarjeta.h): lo pendiente al disco antes de seguir; la imagen se queda en memoria tal cual */
    memset(gmem_host(GMEM_BASE), 0, GMEM_MEM1_SIZE);
    memset(gmem_host(GMEM_STACK_BASE), 0, GMEM_MAP_SIZE - GMEM_MEM1_SIZE);
    if (boot_from_iso(iso, &bs) != 0) return -1;
    gos_seqtrace_reinicio();
    seq_exec_r26 = 0;
    tcg_upd_r29 = 0;
    memset(gxi_mmio, 0, sizeof(gxi_mmio));
    gxi_copy_clear_z = 0xFFFFFFu;
    GXSetDrawDoneCallback(NULL);
    return 0;
}
