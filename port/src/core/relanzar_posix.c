/* RKO (12/12/26 12:40) — T10.10: plat_relanzar en POSIX (port/include/plat/relanzar.h). execv sustituye el proceso: la ventana, el sonido y
 * los sockets se cierran solos (FD_CLOEXEC no hace falta para los nuestros: el hijo es un scon4-core nuevo que no los usa). */
#include "plat/relanzar.h"

#include <errno.h>
#include <stdio.h>
#include <unistd.h>

int plat_relanzar(char* const argv[]) {
    if (!argv || !argv[0]) return errno = EINVAL, -1;
    fflush(stdout), fflush(stderr);
    execv("/proc/self/exe", argv); /* Linux y la Deck: este mismo binario, aunque argv[0] sea relativo o un nombre del PATH */
    execvp(argv[0], argv);
    return -1; /* errno, el de execvp */
}
