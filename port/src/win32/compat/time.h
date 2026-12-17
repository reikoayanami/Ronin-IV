/* RKO (11/12/26 18:40) — T10.1 (F10, ADR 009): time.h de MinGW con las funciones «_r» de POSIX (localtime_r, gmtime_r: MinGW las da con
 * _POSIX_THREAD_SAFE_FUNCTIONS) y timegm (= _mkgmtime de la UCRT: struct tm en UTC → time_t). Las usa tarjeta_herr.c (hora de un .gci). */
#ifndef SCON4_WIN32_TIME_H
#define SCON4_WIN32_TIME_H
#ifndef _POSIX_THREAD_SAFE_FUNCTIONS
#define _POSIX_THREAD_SAFE_FUNCTIONS 200112L
#endif
#include_next <time.h>
#ifndef timegm
#define timegm _mkgmtime
#endif
#endif
