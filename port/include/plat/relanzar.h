/* RKO (12/12/26 12:40) — T10.10 (F10, red local; ADR 009; buzón 20261212-1230/1233/1238): relanzar scon4-core con otros argumentos, para
 * empezar una partida en red desde el menú (la red empieza ANTES que el juego: un proceso nuevo arranca igual que desde la línea de órdenes).
 * Lo implementan:
 *   - port/src/core/relanzar_posix.c   (Linux y la Deck: execv de /proc/self/exe; si no se puede, execvp de argv[0])   — sesión de Linux
 *   - port/src/win32/relanzar_win32.c  (Windows: CreateProcessW + job KILL_ON_JOB_CLOSE; el padre espera y sale con el código del hijo)
 *                                                                                                                       — sesión de Windows
 *   (mientras no esté el de Windows, port/src/core/relanzar_ninguno.c: devuelve -1 con ENOSYS).
 * Contrato, como execv:
 *   - relanza ESTE programa (no el que diga argv[0]), con argv (terminado en NULL; argv[0] es solo el nombre que verá el hijo) y el entorno
 *     actual tal como esté en ese momento;
 *   - si va bien, NO VUELVE: en POSIX el proceso se sustituye; en Windows el padre espera al hijo y termina con su código (0, 2, 3, 4, 5…);
 *   - si no, devuelve -1 con errno (el llamante lo dice y sigue o sale).
 * Lo que tiene que hacer el llamante ANTES (código común): cerrar la ventana, el sonido y el mando (en Windows el padre sigue vivo mientras
 * espera), quitar del entorno lo que no debe heredar el hijo (SCON4_RED_MENU_PRUEBA) y armar argv (fuera los --red-* viejos, dentro los
 * nuevos). Ni stdio ni sockets abiertos se dan por heredados más allá de stdin/stdout/stderr. */
#ifndef SCON4_PLAT_RELANZAR_H
#define SCON4_PLAT_RELANZAR_H

#ifdef __cplusplus
extern "C" {
#endif

int plat_relanzar(char* const argv[]);

#ifdef __cplusplus
}
#endif
#endif
