/* RKO (12/12/26 12:52) — T10.10 (F10, red local; ADR 009): la partida en red arrancada desde el menú F10 (red_menu.c: relanzar el port, la espera
 * y el aviso). Solo con SCON4_RED y SCON4_VENTANA. */
#ifndef SCON4_CORE_RED_MENU_H
#define SCON4_CORE_RED_MENU_H

#include "red/red.h"

/* Al principio de main, antes de tocar argv y antes de cualquier otro atexit: guarda los argumentos y registra el relanzamiento (el último atexit). */
void red_menu_iniciar(int argc, char** argv);
/* Con la ventana abierta y SIN red: la pestaña Red del menú (em_red_registrar) y SCON4_RED_MENU_PRUEBA (después de poner gos_visor_despues).
 * iso: la del arranque (T10.11b: la huella con la que se comparan las partidas de la lista; vive todo el proceso).
 * 0; -1 con mensaje (SCON4_RED_MENU_PRUEBA mal escrita, o Winsock). */
int red_menu_registrar(const char* iso);
/* RKO (12/12/26 18:17) — T10.11b: la huella de este PC (scon4_core.c: la del saludo). 0, o -1 */
int scon4_red_huella(const char* iso, RedHuella* hu);
/* Con --red-menu y la ventana abierta: los ganchos de la espera y del final (antes de red_arranque). ro tiene que vivir toda la partida. */
void red_menu_ganchos(RedOpciones* ro);
/* Tras un red_arranque bueno: fuera la pantalla de espera (suelta los mandos que abrió). */
void red_menu_conectado(void);
/* red_arranque ha fallado (2, 3) o se ha cancelado (RED_CANCELADA): con --red-menu, el aviso (si no se canceló) y el relanzamiento sin red al
 * salir; devuelve el código con que sale main (0). Sin --red-menu, r tal cual (la línea de órdenes, como siempre). */
int red_menu_fallo(int r);

#endif
