/* RKO (22/10/26 19:11) — T7.2: la ventana del port (aurora), primera versión: abre la ventana de aurora y, en cada
 * retrace de VI del juego, presenta un frame que solo borra la pantalla a un color que cambia con el frame lógico.
 * El ritmo lo marca un limitador propio a 59,94 Hz con el reloj del host, sin vsync (ADR 006, decisión del usuario).
 * RKO (05/11/26 17:43) — T7.14 (B): ahora dibuja el juego: en cada copia del EFB al XFB, la FIFO del frame por gxtrad → aurora
 * (uso, variables y diseño en la cabecera de ventana.c). Sin --wrap ni ucontext: la llamada al host es gos_host_call.
 *
 * Reglas (ADR 006, «nada de la ventana entra en la simulación»):
 *  - ni el reloj del host ni los eventos de la ventana tocan la RAM de consola ni el tiempo virtual del SO del port;
 *  - todo lo de aurora/SDL/Dawn corre en la pila del host (gos_host_call; nunca en la corrutina del hilo del juego, que vive
 *    en la RAM de consola y tiene 256 KiB);
 *  - aurora escribe solo en la carpeta que se le da (userPath y cachePath) y la caché de sombreadores de Mesa va a la
 *    misma carpeta (MESA_SHADER_CACHE_DIR y XDG_CACHE_HOME del proceso).
 * Solo existe con -DSCON4_VENTANA=ON (preset linux-gcc-ventana); docs/f7/ventana.md. */
#ifndef SCON4_GFX_VENTANA_H
#define SCON4_GFX_VENTANA_H

#ifdef __cplusplus
extern "C" {
#endif

/* RKO (05/11/26 17:43) — T7.14 (B): antes de gxfifo_entorno() (scon4-core, con --ventana): la ventana necesita la FIFO en modo
 * búfer; si SCON4_GXFIFO no está, la pone a «bufer» (en el entorno del proceso). Devuelve 0, o 2 con un mensaje si
 * SCON4_GXFIFO=descartar o SCON4_GXFIFO_LIMITE=pad (la ventana presenta en la copia al XFB). */
int ventana_preparar_fifo(void);

/* Abre la ventana (aurora) y engancha la presentación al cierre de cada frame (la copia al XFB, un diagnóstico de gxfifo).
 * `dir`: carpeta de datos de aurora (userPath = dir/user, cachePath = dir/cache); NULL = $SCON4_VENTANA_DIR o, si no está,
 * <carpeta del ejecutable>/scon4-ventana. El resto de opciones, de las variables SCON4_VENTANA_* (ventana.c). `visor`: distinto
 * de 0 si el visor 2D (--visor) comparte el proceso y la cola de eventos de SDL (ventana.c, «Eventos»).
 * Llamar después de gxfifo_entorno, gxdiag_entorno y gxdff_entorno (el diagnóstico va tras los suyos), de gmem_init (la RAM de
 * consola ya mapeada cuando Dawn y Mesa reservan) y antes del modo NI y de gos_run_main, desde el hilo principal.
 * 0 = OK; si falla, mensaje en stderr.
 * RKO (11/11/26 19:56) — T7.21a (B): `vivo`: distinto de 0 si hay fuente «vivo» (--mando, SCON4_PAD_LIVE, SCON4_MANDO_VIRTUAL): la capa de
 * interfaz sobre la imagen (sobre.h) tiene entonces atajos (F3/F4/F5), pausa con imagen y tarjetas del mando. */
int ventana_abrir(const char* dir, int visor, int vivo);

/* RKO (11/11/26 19:56) — T7.21a (B): la capa de interfaz sobre la imagen (sobre.h; interfaz.cpp). ventana_sobre: ¿está activa? (después de
 * ventana_abrir). ventana_sobre_logico: su frame lógico; scon4-core lo pone en gos_visor_despues (os/pad.c: una vez por frame
 * lógico, en el gancho del mando y DESPUÉS de consumir la fila y de la pausa del port; el visor 2D va antes, en gos_visor_frame):
 * lee el estado de los luchadores (visor_leer) y avanza la frame data en vivo y el historial de los paneles. Solo lee; no hace
 * nada si la capa no está activa. */
int ventana_sobre(void);
void ventana_sobre_logico(void);

/* RKO (12/12/26 12:49) — T10.10 (F10, red local): las pantallas de la partida en red arrancada desde el menú (red_pantalla.cpp; las usa
 * core/red_menu.c). Un frame por llamada: eventos de la ventana, la última imagen del juego si la hay y la pantalla encima.
 *   tipo 0, LA ESPERA: fase 0 = esperando al otro (crea: ip = la de este PC, puerto, retardo y el aviso del cortafuegos), 1 = conectando (se
 *           une: ip = la del otro), 2 = la tarjeta; botón «Cancelar» (ratón, B, Esc).
 *   tipo 1, EL AVISO: terminada = 0 «no se juega» / 1 «partida terminada»; detalle = los mensajes de la red; botón «Aceptar» (ratón, A, B, Intro, Esc).
 * Devuelve 0 (nada), 1 (el botón) o 2 (la ventana cerrada por el usuario). en_juego: 1 desde el juego (gancho del mando: por gos_host_call),
 * 0 desde main antes de gos_init. Sin ventana, 0. ventana_red_pantalla_fin: suelta los mandos que abrió (al acabar la espera). */
typedef struct VentanaRedPantalla {
    int tipo, fase;
    const char* ip;
    unsigned puerto;
    int retardo;
    int terminada;
    const char* detalle;
} VentanaRedPantalla;
int ventana_red_pantalla(const VentanaRedPantalla* p, int en_juego);
void ventana_red_pantalla_fin(void);
int ventana_activa(void); /* T10.10: ventana_abrir hecho y sin cerrar */

/* Cierra aurora (tras esperar las capturas pendientes) y escribe las medidas del ritmo en stderr (y por frame en
 * $SCON4_VENTANA_TSV si está). Idempotente; ventana_abrir la registra también con atexit (el tope SCON4_MAX_FRAMES y el
 * cierre de la ventana salen con exit desde el juego). */
void ventana_cerrar(void);

#ifdef __cplusplus
}
#endif
#endif
