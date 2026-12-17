/* RKO (17/11/26 14:45) — T8.7 (C): el reinicio en caliente del port (reinicio.c). Tras un gos_run_main que vuelve con gos_reinicio_pedido() ≠ 0:
 * rehace la máquina para el arranque siguiente (MEM1 desde el DOL de la ISO, los estáticos del juego; tarjeta, ARAM y reloj conservados).
 * Después, el llamador repite PPC_SET_NI(1), gos_init, gos_set_busy_ticks y gos_run_main. 0, o -1 con un mensaje. */
#ifndef SCON4_REINICIO_H
#define SCON4_REINICIO_H
int scon4_reinicio(const char* iso);
#endif
