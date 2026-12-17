/* RKO (15/11/26 08:25) — T8.3 (A): ganchos de prueba de la salida de sonido (port/src/audio/salida.c), solo para
 * port/tests/test_audio.c: meter fotos sintéticas en la cola (sin leer el juego), retener el hilo de audio (cola llena: el productor no
 * puede bloquear) y leer las cuentas. C99. */
#ifndef PORT_AUDIO_SALIDA_PRUEBA_H
#define PORT_AUDIO_SALIDA_PRUEBA_H

#include <stdint.h>

#include "audio/render.h"

typedef struct AuCuentas {
    int abierto, hilo, sdl, wav;       /* lo que hay abierto */
    uint32_t fotos_render;             /* fotos que ha procesado el render */
    uint64_t muestras;                 /* muestras de salida del render */
    uint32_t pendientes;               /* fotos en la lista privada del productor (cola llena) */
    uint32_t subflujos, saltos, perdidas;
    uint64_t consumidas;               /* muestras que se ha llevado el callback de SDL */
} AuCuentas;

/* como au_frame, pero con la foto dada (n se pone solo). No hace nada sin au_abrir */
void au_prueba_foto(const AuFoto* f);
/* 1 = el hilo de audio deja de sacar fotos (sigue vivo); 0 = sigue */
void au_prueba_retener(int on);
void au_prueba_cuentas(AuCuentas* c);

/* RKO (20/11/26 07:05) — T8.17 (B): la prueba del anillo de SDL sin dispositivo ni hilo (el núcleo del callback, anillo_dar de salida.c):
 * reiniciar con un «pedido máximo» del dispositivo dado (el objetivo sale de él), meter PCM como el hilo de audio, pedir como el
 * dispositivo (n muestras) y el nivel. Las opciones (au_pausa, au_volumen…) valen igual. Solo sin au_abrir. */
void au_prueba_anillo_reiniciar(uint32_t pedido);
void au_prueba_meter(const int16_t* pcm, uint32_t n);
void au_prueba_pedir(int16_t* b, uint32_t n);
uint32_t au_prueba_nivel(void);

#endif
