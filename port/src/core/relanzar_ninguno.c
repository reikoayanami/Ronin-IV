/* RKO (12/12/26 12:40) — T10.10: plat_relanzar sin implementación (Windows mientras no esté port/src/win32/relanzar_win32.c; lo escribe la
 * sesión de Windows). Devuelve -1 con ENOSYS: el menú lo dice y la partida sigue sin red. */
#include "plat/relanzar.h"

#include <errno.h>

int plat_relanzar(char* const argv[]) {
    (void)argv;
    return errno = ENOSYS, -1;
}
