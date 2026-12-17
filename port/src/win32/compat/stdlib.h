/* RKO (11/12/26 18:38) — T10.1 (F10, ADR 009): stdlib.h de MinGW + realpath de POSIX (port/src/win32/plat_win32.c: _fullpath y, como en
 * POSIX, NULL con errno = ENOENT si la ruta no existe; video_herr.c y fpk_dump.c cuentan con eso). Con resolved == NULL, malloc.
 * RKO (11/12/26 18:44) — T10.1: y setenv/unsetenv (las pruebas fijan así el entorno), sobre _putenv_s de la UCRT (con "" la quita). */
#ifndef SCON4_WIN32_STDLIB_H
#define SCON4_WIN32_STDLIB_H
#include_next <stdlib.h>
#include <errno.h>
#ifdef __cplusplus
extern "C" {
#endif
char* realpath(const char* ruta, char* resuelta);
static inline int setenv(const char* nombre, const char* valor, int sobrescribir) {
    if (nombre == NULL || *nombre == '\0' || valor == NULL) return errno = EINVAL, -1;
    if (!sobrescribir && getenv(nombre) != NULL) return 0;
    return _putenv_s(nombre, valor) == 0 ? 0 : (errno = EINVAL, -1);
}
static inline int unsetenv(const char* nombre) {
    if (nombre == NULL || *nombre == '\0') return errno = EINVAL, -1;
    return _putenv_s(nombre, "") == 0 ? 0 : (errno = EINVAL, -1);
}
#ifdef __cplusplus
}
#endif
#endif
