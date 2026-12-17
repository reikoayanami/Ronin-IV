/* RKO (22/11/26 23:42) — T8.19 (B): contrato del interruptor de los vídeos (ADR 007, decisiones 18 y 19 y «Valores por defecto»).
 *
 * SCON4_VIDEOS se lee UNA vez al arrancar, antes de gos_init y del juego, y vale para toda la ejecución (nunca cambia a mitad):
 *   sin la variable, vacía, «0» o «no» → APAGADA: exactamente lo de hoy (el C de h4m_play vuelve en el acto, como el `blr` que pone
 *       SCON4 en su entrada); es lo de las pruebas, las referencias, el lockstep, los escenarios, la Vita y también AL JUGAR: a diferencia
 *       del sonido y de la tarjeta, la ventana visible NO la enciende (apagada por defecto en todo hasta T8.24, cuando los vídeos estén
 *       validados; desde T8.24 scon4-core llama a gos_videos_arranque, abajo, que SÍ la enciende con la ventana visible);
 *   «1» o «si» → ENCENDIDA: G4NJDA reproduciría sus cuatro vídeos (solo G4NJDA: con SCON4() h4m_play vuelve siempre). Mientras falte el
 *       reproductor (T8.20-T8.23), h4m_play encendida se porta como el stub UNIMPL de siempre (gunimpl_hit con su dirección del DOL:
 *       aborta en estricto, avisa y devuelve 0 en tolerante) y scon4-core lo dice al arrancar.
 * Otro valor → mensaje en stderr y 2 (scon4-core sale con 2). C99, en libscon4_os. */
#ifndef PORT_OS_VIDEOS_H
#define PORT_OS_VIDEOS_H

/* Lee SCON4_VIDEOS. Devuelve 0, o 2 con un mensaje si el valor no vale. Lo llama scon4-core antes de gos_init. */
int gos_videos_entorno(void);
/* 0 = apagada (por defecto, también si nadie llamó a gos_videos_entorno: pruebas, banco de la Vita), 1 = encendida. */
int gos_videos(void);
/* Para las pruebas y ppcdiff: fija el modo sin mirar el entorno. Solo antes de gos_init. */
void gos_videos_fijar(int encendida);
/* RKO (23/11/26 22:41) — T8.24 (D): LA REGLA DE ENCENDIDO AL ARRANCAR (decisión del usuario tras la sesión de T8.24: como el sonido, os/sonido.h
 * gos_sonido_arranque). La llama scon4-core en lugar de gos_videos_entorno, antes de gos_init y DESPUÉS de gos_sonido_arranque.
 * `ventana_visible`, la misma de gos_sonido_arranque (--ventana o SCON4_VENTANA=1 SIN SCON4_VENTANA_OCULTA=1):
 *   SCON4_VIDEOS sin poner (o vacía): ENCENDIDA solo con la ventana visible y el sonido encendido (al jugar; si el jugador apaga el sonido con
 *       SCON4_SONIDO=0, los vídeos se quedan apagados en vez de colgar h4m_play); si no, apagada (pruebas, lockstep —su «ven» va con la
 *       oculta—, oráculos, escenarios, la Vita: lo de hasta ahora);
 *   SCON4_VIDEOS=0|no / 1|si: lo que diga, como gos_videos_entorno (con 1 y el sonido apagado, scon4-core sale con 2, como antes);
 *   otro valor: mensaje y 2. */
int gos_videos_arranque(int ventana_visible);
#endif
