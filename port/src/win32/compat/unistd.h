/* RKO (11/12/26 18:38) — T10.1 (F10, ADR 009): unistd.h de MinGW + pread, que no trae (port/src/win32/plat_win32.c: ReadFile con OVERLAPPED
 * sobre el HANDLE del descriptor). Diferencia con POSIX: en un HANDLE síncrono, ReadFile con desplazamiento SÍ mueve el puntero del fichero;
 * el port no mezcla read y pread sobre el mismo descriptor (dvd.c e iso.c solo usan pread). Y fsync (= _commit: FlushFileBuffers). */
#ifndef SCON4_WIN32_UNISTD_H
#define SCON4_WIN32_UNISTD_H
#include_next <unistd.h>
#include <io.h>
#include <sys/types.h>
#ifdef __cplusplus
extern "C" {
#endif
ssize_t pread(int fd, void* buf, size_t n, off_t off);
/* RKO (11/12/26 19:12) — T10.2: fork de las pruebas, por repetición del programa (plat_win32.c; con sys/wait.h: waitpid) */
int fork(void); /* int, como el integrado de GCC (pid_t es de 64 bits en MinGW) */
static inline int fsync(int fd) { return _commit(fd); }
#ifdef __cplusplus
}
#endif
#endif
