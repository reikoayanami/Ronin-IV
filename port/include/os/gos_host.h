/* RKO (05/11/26 17:35) — T7.14: la llamada en la pila del host (imagen.md §3.5; ADR 006 punto 2). CONTRATO del orquestador: no
 * cambiar la API sin avisar en build/t714/AVISOS.md.
 *
 * El juego corre en corrutinas cuyas pilas viven en la RAM de consola (coro.h): 256 KiB por hilo, y su contenido lo puede leer
 * después código del juego (locales sin iniciar). Lo del host (aurora, Dawn, Mesa, SDL, ImGui) no puede dejar ahí sus marcos ni
 * correr con el entorno de coma flotante del juego (FTZ del modo NI). Hasta T7.13 había tres soluciones provisionales con ucontext
 * (gfx/ventana.c, input/pila_host.c, hsdview/hsdv_pila.c); gos_host_call las sustituye por una sola, portable:
 *   - una corrutina propia del host con su pila en el MONTÓN del host (no en la RAM de consola), de GOS_HOST_PILA bytes, creada la
 *     primera vez que se llama, y con el cambio de contexto de coro.h (un fichero por arquitectura: coro_x86_64.S hoy; ARM para
 *     la Vita, fibras o equivalente en Windows, ADR 005). Nada de ucontext.
 *   - el entorno de coma flotante del host se fija al crearla (sin FTZ: el que tenía el hilo principal antes de PPC_SET_NI) y el
 *     del juego vuelve intacto al regresar.
 *   - reentrante: desde la propia pila del host (o desde el hilo del host antes de gos_run_main) llama a fn directamente.
 *   - no toca el tiempo virtual, ni la planificación de hilos del SO del port, ni la RAM de consola: con las mismas entradas, la
 *     simulación es la misma llame quien llame (lockstep L1, ADR 006 punto 20). fn tampoco debe tocarlos.
 * fn no puede volver a entrar en el juego (ni llamar a funciones del DOL ni ceder a otro hilo del SO del port): solo lee. */
#ifndef PORT_OS_GOS_HOST_H
#define PORT_OS_GOS_HOST_H

#ifdef __cplusplus
extern "C" {
#endif

/* RKO (08/12/26 11:27) — T9.15 (A): GOS_HOST_PILA por plataforma (ADR 008 §Tarjeta, filas 41 y 44). En el PC, 8 MiB (aurora/Dawn/Mesa: lo que
 * medía la pila de ventana.c; no cambia). En la Vita, 1 MiB: por ahí pasan el volcado de la tarjeta (tarjeta.c: sceIo* de unos pocos KiB de
 * marcos, medido en la PSTV con gos_host_pila_usada en el pase TJ), el cierre del sonido (au_cerrar) y el mando; ni aurora ni la ventana
 * existen allí. Va en la zona del host de la pila del hilo del juego (plataforma.c: ZONA_HOST), que no tiene página de guarda: los 4 KiB de
 * abajo se pintan y gos_host_guarda_ok dice si alguien los pisó. */
#if defined(__vita__)
#define GOS_HOST_PILA (1u << 20) /* 1 MiB */
#else
#define GOS_HOST_PILA (8u << 20) /* 8 MiB: aurora/Dawn/Mesa (lo que medía la pila de ventana.c) */
#endif

/* RKO (08/12/26 11:27) — T9.15 (A): la pila del host se reserva AL ARRANCAR (el port y el banco), nunca en la primera gos_host_call: en T9.14
 * la primera llamada tardía (au_cerrar en un atexit) ya no tenía sitio y abortaba (docs/f9/sonido-vita.md §3.4). En el hilo que luego corre
 * el juego, antes de gos_run_main (en la Vita, después de coro_fijar_zona_host). 0, o -1 con el motivo en msg (el que arranca para con él).
 * Llamarla otra vez no hace nada. En el PC, si nadie la llama (pruebas, herramientas), gos_host_call la reserva en la primera llamada,
 * como antes; en la Vita eso es un error de programa: mensaje y abort(). */
int gos_host_preparar(char* msg, unsigned len);
/* Vita: los bytes de la pila del host que se han llegado a usar (pintada al prepararla; el máximo desde entonces) y si la guarda de 4 KiB del
 * fondo sigue intacta (1) o no (0). En el PC (sin pintar), 0 y 1. */
unsigned gos_host_pila_usada(void);
int gos_host_guarda_ok(void);

/* fn(arg) en la pila del host; vuelve cuando termina. */
void gos_host_call(void (*fn)(void*), void* arg);

/* Distinto de 0 si el código que llama corre ya en la pila del host (o en el hilo del host, fuera del juego). */
int gos_en_host(void);

#ifdef __cplusplus
}
#endif
#endif
