/* RKO (11/12/26 18:53) — T10.1 (F10, ADR 009): stdio.h de MinGW + rename con la regla de POSIX: si el destino existe, se SUSTITUYE (el rename
 * de la UCRT falla con EEXIST). Los guardados atómicos del port (escribir .tmp y renombrar: entreno.ini, mandos, opciones) dependen de eso.
 * Macro de objeto (no de función) para que valga en C y en C++: «std::rename(…)» pasa a std::scon4_rename, que el using de abajo
 * pone en std. En port/src/win32/plat_win32.c. */
#ifndef SCON4_WIN32_STDIO_H
#define SCON4_WIN32_STDIO_H
#include_next <stdio.h>
#ifdef __cplusplus
extern "C" int scon4_rename(const char* de, const char* a);
namespace std { using ::scon4_rename; }
#else
int scon4_rename(const char* de, const char* a);
#endif
#define rename scon4_rename
/* RKO (11/12/26 19:12) — T10.2: getline y getdelim (POSIX 2008; la UCRT no los trae) y freopen con «/dev/null» → «NUL» (las pruebas
 * callan así a los hijos). Solo en C, como el resto de lo de este bloque que no es rename. */
#ifndef __cplusplus
#include <sys/types.h>
ssize_t getdelim(char** linea, size_t* cap, int delim, FILE* f);
ssize_t getline(char** linea, size_t* cap, FILE* f);
FILE* scon4_freopen(const char* ruta, const char* modo, FILE* f);
#define freopen scon4_freopen
#endif
#endif
