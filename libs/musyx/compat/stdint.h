/* RKO (26/09/26 09:10) - stdint.h minimo en C para compilar MusyX con MWCC (el MSL de tp solo lo trae en C++). */
#ifndef SCON4_COMPAT_STDINT_H
#define SCON4_COMPAT_STDINT_H
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed long int32_t;
typedef unsigned long uint32_t;
typedef signed long long int64_t;
typedef unsigned long long uint64_t;
typedef unsigned long uintptr_t;
typedef signed long intptr_t;
#endif
