/* RKO (15/11/26 08:13) — T8.3 (A): la salida de sonido del host (port/src/audio/). Interfaz fijada en build/t83/REGLAS.md entre A
 * (este módulo) y B (opciones, encendido por defecto). C99, prefijo au_.
 *
 * Qué hace: con el sonido encendido (os/sonido.h), la música del juego va por el DVD-stream (DTK). Una vez por frame lógico, el hilo
 * de la simulación copia a una cola numerada la «foto» de la unidad (gos_dvd_stream, os/ai.h), el volumen del AI-stream y la hora
 * virtual; un hilo del host la consume, lee las pistas ADP de la ISO con su propio descriptor, las decodifica y las suena en tiempo
 * virtual: al WAV (SCON4_AUDIO_WAV, repetible byte a byte) y/o al dispositivo de SDL3. NADA del host entra en el juego: el host solo
 * lee, y solo desde el hilo de la simulación (au_frame); la simulación sale igual con y sin salida.
 *
 * Apagado (gos_sonido() == 0) o sin au_abrir: todas las au_* vuelven sin hacer nada (ni hilo, ni fichero, ni SDL).
 * Las de opciones (au_pausa, au_volumen, au_silencio, au_sin_hueco) se pueden llamar en cualquier momento y desde cualquier hilo,
 * también antes de au_abrir (guardan el valor). */
#ifndef PORT_AUDIO_SALIDA_H
#define PORT_AUDIO_SALIDA_H

#ifdef __cplusplus
extern "C" {
#endif

/* hilo principal, tras gos_dvd_mount y antes de gos_run_main; 0 = bien (también si no hay nada que hacer).
 * iso: la misma ruta que gos_dvd_mount (se abre aparte, solo lectura); sdl: 1 = dispositivo SDL3 (solo en builds con SCON4_SDL);
 * wav: ruta o NULL (SCON4_AUDIO_WAV). Con sdl = 0 y wav = NULL no hace nada. Registra au_cerrar con atexit. */
int au_abrir(const char* iso, int sdl, const char* wav);
/* hilo de la simulación, una vez por frame lógico: publica en la cola la foto del DVD-stream (nunca bloquea) */
void au_frame(void);
/* la pausa del port (menú F10, pausa con imagen): el dispositivo se calla con una rampa corta (el WAV no la ve: va en tiempo virtual) */
void au_pausa(int pausado);
/* 0..100 cada uno, de las opciones (solo el dispositivo; el WAV es lo que daría la consola) */
void au_volumen(int general, int musica);
/* silencio de las opciones (solo el dispositivo, con rampa) */
void au_silencio(int on);
/* la opción «sin hueco» (ADR 007): solo cambia lo que suena (dispositivo y WAV), nunca la simulación. Por defecto 0 (fiel) */
void au_sin_hueco(int on);
/* RKO (20/11/26 07:05) — T8.17 (B): el deslizador «efectos» del port, 0..100 (por defecto 100): solo los efectos de MusyX, solo el dispositivo
 * (con rampa por trozo, como «musica»); el WAV es lo que daría la consola */
void au_volumen_efectos(int efectos);
/* la salida del host en mono: 0 = estéreo (por defecto: lo que da la consola), 1 = (L + R)/2 en los dos canales, solo el dispositivo
 * (un altavoz, un oído), con un fundido de 5 ms al cambiar. No es el modo del juego (サウンド: モノラル/ステレオ, que va en la simulación) */
void au_salida_mono(int on);
/* 1 si au_abrir abrió la salida (WAV o dispositivo): las opciones de sonido hacen algo; 0 con el sonido apagado o sin salida */
int au_abierta(void);
/* RKO (06/12/26 17:36) — T9.14 (A): «sonido reducido» (por defecto 0): 1 = sin la reverb ni el eco del host, el remuestreo de las voces lineal y el 2 → 3
 * lineal (las variantes de audio/efectos.h); solo el host (el dispositivo y el WAV), nunca la simulación. Se aplica antes de la foto de la DSP
 * siguiente. SCON4_AUDIO_REDUCIDO=1 lo enciende al abrir. _vale: lo pedido ahora */
void au_sonido_reducido(int on);
int au_sonido_reducido_vale(void);
/* al salir, por cualquier camino (también lo llama atexit): vacía la cola, cierra el WAV y el dispositivo. Idempotente */
void au_cerrar(void);

#ifdef __cplusplus
}
#endif

#endif
