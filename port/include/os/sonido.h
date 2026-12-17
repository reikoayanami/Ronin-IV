/* RKO (14/11/26 08:42) — T8.1 (orq): contrato del interruptor del sonido (ADR 007, decisiones técnicas 1-6 y 11).
 *
 * SCON4_SONIDO se lee UNA vez al arrancar, antes de gos_init y del juego, y vale para toda la ejecución (nunca cambia a mitad):
 *   sin la variable, «0» o «no» → APAGADO: exactamente lo de hoy (shims de MusyX, AI y DVD-stream mudos con la cuenta
 *       quieta, ARAlloc devuelve 0 sin escribir nada); el lockstep 75 × 4 sale igual a T5.80 byte a byte;
 *   «1» o «si» → ENCENDIDO: el SDK de audio como en la consola (AI DMA y AI-stream en tiempo virtual, ARAM colocada como en la
 *       consola); cambia lo que ve el juego, siempre de forma determinista (nada del host: ni reloj de pared ni dispositivo
 *       de audio), y tiene sus propias referencias.
 * Otro valor → mensaje en stderr y 2 (scon4-core sale con 2).
 *
 * Reparto de GOS_STATE (0x81FF0000, RAM de consola fuera de MEM1: no entra en los hashes de SCON4_PAD_LOG, sí en el estado
 * guardado; ver ai.c y gos.c): 0x000-0x0FF RunQueue (gos.c) · 0x100-0x137 VI (vi.c) · 0x200-0x24F StreamShim (ai.c) ·
 * 0x260-0x2FF AI: registros del AI-stream y AI DMA con su OSAlarm (ai.c, agente A de T8.1) · 0x300-0x37F ARAM/ARQ si hace falta
 * (aram.c, agente B de T8.1) · RKO (14/11/26 15:13) — T8.2 (A): 0x400-0x43F DvdStream: la unidad del DVD-stream en tiempo
 * virtual (pista en curso y siguiente, muestras, reloj; ai.c; 0x440-0x47F reservado para A) · RKO (15/11/26 14:23) — T8.4 (B): 0x480-0x4FF tarjeta
 * (os/tarjeta.h: un TarjetaDisp de 0x40 por ranura, card_dispositivo.c) · RKO (18/11/26 20:16) — T8.9 (orq): 0x500-0x57F la DSP virtual (os/dsp.h, agente C de T8.9) · RKO (23/11/26 00:08) — T8.19 (R): 0x580-0x5EF lecturas asíncronas del DVD
 * (DvdLect: cola, OSAlarm y modelo de la unidad; dvd.c, agente A de T8.19) · RKO (23/11/26 19:45) — T8.23 (orq): DvdLect crece a 0x80 B,
 * 0x580-0x5FF (el modelo de la unidad reajustado, agente C de T8.23) · desde 0x600, libre (MusyX, vídeo). C99, en libscon4_os. */
#ifndef PORT_OS_SONIDO_H
#define PORT_OS_SONIDO_H

/* Lee SCON4_SONIDO. Devuelve 0, o 2 con un mensaje si el valor no vale. Lo llama scon4-core antes de gos_init. */
int gos_sonido_entorno(void);
/* 0 = apagado (por defecto, también si nadie llamó a gos_sonido_entorno: pruebas, banco de la Vita), 1 = encendido. */
int gos_sonido(void);
/* Para las pruebas: fija el modo sin mirar el entorno. Solo antes de gos_init. */
void gos_sonido_fijar(int encendido);

/* RKO (15/11/26 08:22) — T8.3 (B): LA REGLA DE ENCENDIDO AL ARRANCAR (decisión del usuario en T8.0, ADR 007 «Valores por defecto»: encendido al
 * jugar, apagado en pruebas). La llama scon4-core en lugar de gos_sonido_entorno, antes de gos_init. `ventana_visible` = --ventana (o
 * SCON4_VENTANA=1) SIN SCON4_VENTANA_OCULTA=1 (y nunca con el visor solo). Fija el modo y dice en *sdl si hay que abrir el dispositivo de
 * audio de SDL3 (au_abrir):
 *   SCON4_SONIDO sin poner (o vacía): encendido solo con la ventana visible; si no, apagado (lo de hasta T8.2: pruebas, lockstep —su
 *       variante «ven» va con la oculta—, escenarios, la Vita);
 *   SCON4_SONIDO=0|no / 1|si: lo que diga, como gos_sonido_entorno (otro valor: mensaje y 2);
 *   *sdl = encendido Y ventana visible, salvo SCON4_AUDIO_SDL=0|1, que lo fuerza (pruebas; =1 con el sonido apagado no hace nada y se
 *       avisa; otro valor: mensaje y 2). Sin ventana visible y sin forzarlo, nunca hay audio de SDL (solo el WAV si se pide).
 * Devuelve 0 o 2. El modo no cambia después (como gos_sonido_entorno). */
int gos_sonido_arranque(int ventana_visible, int* sdl);

/* RKO (18/11/26 20:16) — T8.9 (orq): EL C DE MUSYX, INTERRUPTOR DE DESARROLLO hasta T8.14 (decisión del usuario, 18/11/26).
 * RKO (19/11/26 13:13) — T8.14 (D): EL INTERRUPTOR SE QUITA. gos_musyx() es «el sonido está encendido» (lo mismo que gos_sonido(), fijado a la vez
 * que él por gos_sonido_entorno, gos_sonido_arranque y gos_sonido_fijar):
 *   0 (sonido apagado) → MusyX son los shims de T5.58 (mxs_*, os/musyx_shim.c): lo de siempre, lockstep IGUAL a T5.80;
 *   1 (sonido encendido) → MusyX es el C del port (port/src/musyx/), entero.
 * SCON4_MUSYX ya no existe: si está puesta (con cualquier valor), un aviso en stderr y se ignora. */
int gos_musyx(void);
/* Para las pruebas y ppcdiff: fija el modo sin mirar el entorno (después de gos_sonido_fijar, que lo iguala al sonido). */
void gos_musyx_fijar(int c);

/* RKO (24/11/26 09:26) — T8.25 (A): GANCHO DE MEDIDA DEL HOST alrededor del tic de MusyX (el callback de usuario de 5 ms, snd_handle_irq, que
 * hw_dolphin.c llama desde call_user_callback): fin = 0 justo antes y fin = 1 justo después. NULL por defecto (nadie lo pone salvo el banco
 * de la Vita, port/src/vita/banco.c); solo mide tiempo de pared del host: no puede leer ni escribir la RAM de consola ni el tiempo
 * virtual (la simulación no cambia). */
extern void (*gos_musyx_tic_gancho)(int fin);

/* RKO (19/11/26 13:19) — T8.14 (D): EL MODO DE SONIDO (solo con el sonido encendido; port/src/os/sram.c). La llama OSInit (osinit.c): con gos_sonido() = 1,
 * Scb (la copia de la SRAM del SDK, .bss 0x80244760) queda como tras __OSInitSram con la SRAM de una consola nueva de Dolphin: ESTÉREO
 * (OSGetSoundMode da 1 y el arranque del juego llama a sndOutputMode(1) y OSSetSoundMode(1)); con 0, nada (Scb a cero: モノラル, como hasta T8.13).
 * OSSetSoundMode (sram.c) es el C fiel con el sonido encendido y el stub UNIMPL de siempre apagado. */
void gos_sram_arranque(void);
#endif
