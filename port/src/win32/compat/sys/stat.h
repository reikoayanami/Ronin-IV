/* RKO (11/12/26 18:38) — T10.1 (F10, ADR 009): sys/stat.h de MinGW + mkdir(ruta, modo) de POSIX. El mkdir de MinGW (io.h, direct.h) solo
 * toma la ruta: se incluyen aquí primero (sus guardas evitan que se vuelvan a leer) y después la macro tira el modo. Acepta también la forma
 * de un argumento, la que ya usaba el código _WIN32 de antes de F10 (tests/test_entrada.c). */
#ifndef SCON4_WIN32_SYS_STAT_H
#define SCON4_WIN32_SYS_STAT_H
#include_next <sys/stat.h>
#include <direct.h>
#include <io.h>
#define SCON4_MKDIR_(ruta, ...) _mkdir(ruta)
#define mkdir(...) SCON4_MKDIR_(__VA_ARGS__, 0)
#endif
