/* RKO (11/12/26 18:38) — T10.1 (F10, ADR 009): fcntl.h de MinGW + lo que le falta al port: O_CLOEXEC (= _O_NOINHERIT: el descriptor no pasa a
 * los hijos) y posix_fadvise (un consejo: en Windows no hace nada y devuelve 0). El modo binario de open/fopen lo pone binmode.o para
 * todo el programa (port/src/win32/CMakeLists.txt), no O_BINARY fichero a fichero. */
#ifndef SCON4_WIN32_FCNTL_H
#define SCON4_WIN32_FCNTL_H
#include_next <fcntl.h>
#ifndef O_CLOEXEC
#define O_CLOEXEC _O_NOINHERIT
#endif
#ifndef POSIX_FADV_NORMAL
#define POSIX_FADV_NORMAL 0
#define POSIX_FADV_RANDOM 1
#define POSIX_FADV_SEQUENTIAL 2
#define POSIX_FADV_WILLNEED 3
#define POSIX_FADV_DONTNEED 4
#define POSIX_FADV_NOREUSE 5
#endif
#define posix_fadvise(fd, off, len, consejo) ((void)(fd), (void)(off), (void)(len), (void)(consejo), 0)
#endif
