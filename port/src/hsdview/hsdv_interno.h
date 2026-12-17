/* RKO (05/11/26 14:40) — T7.13 (A): lo que comparten las piezas del lado del juego de hsdview (no es contrato: el contrato es hsdv.h).
 *   hsdv.c        el motor: arranque como scon4-core, la FIFO en modo búfer, el límite de copia y la llamada al host en su pila,
 *                 el volcado .dff y el bucle de frames con la HsdvOrden;
 *   hsdv_juego.c  lo que toca el C del juego (cabeceras de game/ y sysdolphin/): la inicialización de main, la escena (luces,
 *                 cámara y GObj del modelo), cargar y liberar un modelo del catálogo, la animación y un frame del bucle de juego;
 *   hsdv_pila.c   la pila del host (gos_host_call desde T7.14; antes, ucontext). */
#ifndef SCON4_HSDVIEW_HSDV_INTERNO_H
#define SCON4_HSDVIEW_HSDV_INTERNO_H

#include <stddef.h>

#include "hsdv.h"

/* ---- hsdv_juego.c (todo en el hilo principal del juego, DefaultThread) ---- */
/* Lo que hace main (src/game/m_main.c) antes del bucle de escenas y lo que hace GAME_Main antes del suyo (sin el menú), más la
 * escena de hsdview: luces de los menús y la cámara en perspectiva. 0, o ≠ 0 con un mensaje en stderr. */
int hsdvj_iniciar(void);
/* Carga la entrada del catálogo (paquete .fpk abierto con FPACK_OpenHead, LoadObj + fn_8006C0E8, GObj de modelo del juego y, si
 * hay .mot, el reproductor de movimientos). 0, o -1 con el motivo en err. */
int hsdvj_cargar(const HsdvModelo* m, char* err, size_t cap);
/* Libera el modelo cargado (si lo hay): reproductor, modelo con su GObj (fn_8006C028) y los .dat/.mot de la caché de objetos. */
void hsdvj_liberar(void);
int hsdvj_num_animaciones(void);
/* Antes de dibujar: pone la animación pedida (-1 = reposo), avanza `velocidad` frames (o uno con `paso` si está parada) y recalcula
 * las matrices del modelo; devuelve la animación que se dibuja (-1 = reposo: también si la pedida no existe o está vacía) y en
 * *frame y *fin el frame de animación y el final (0 sin animación). Con .mot, el reproductor del juego; sin él, las animaciones de
 * HSD del .dat (si las hay). */
int hsdvj_animar(int animacion, float velocidad, int paso, float* frame, float* fin);
/* Antes de dibujar: la cámara orbital alrededor del centro del modelo (encuadre automático con distancia 0). */
void hsdvj_camara(float giro, float inclinacion, float distancia);
/* Un frame del bucle de GAME_Main (src/game/m_game.c): entrada, procesos, render (fn_80011884) y copia al XFB (fn_80011804, donde
 * GXCopyDisp cierra el frame y hsdv.c llama al host). */
void hsdvj_frame(void);

/* ---- hsdv_pila.c ---- */
/* fn(arg) en una pila del host de 8 MiB (aurora, Dawn y Mesa no deben dejar marcos en la pila de la corrutina, en la RAM de consola);
 * vuelve cuando termina. Reentrante: desde la propia pila del host llama directamente.
 * RKO (05/11/26 17:43) — T7.14 (A): es gos_host_call (os/gos_host.h), con el entorno de coma flotante del host dentro; ya no hay
 * hsdv_pila_preparar (hacía falta llamarla antes de PPC_SET_NI(1) para que getcontext guardara el entorno sin FTZ). */
void hsdv_pila_llamar(void (*fn)(void*), void* arg);

#endif
