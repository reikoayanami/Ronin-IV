/* RKO (07/11/26 12:28) — T7.12b (C): dlfcn.h de la Vita con lo que le falta al de VitaSDK: Dl_info y dladdr (los usa port/src/guestfn.c
 * para nombrar a quien llama a un stub UNIMPL). La Vita no tiene tabla de símbolos dinámicos del propio módulo: dladdr dice
 * siempre que no sabe (0) y guestfn.c escribe la dirección sin nombre. Va por delante en la ruta de cabeceras solo en el preset
 * vita (port/src/vita/CMakeLists.txt); el resto lo da el dlfcn.h de VitaSDK (#include_next). */
#ifndef SCON4_VITA_DLFCN_H
#define SCON4_VITA_DLFCN_H
#include_next <dlfcn.h>

typedef struct {
    const char* dli_fname;
    void* dli_fbase;
    const char* dli_sname;
    void* dli_saddr;
} Dl_info;

static inline int dladdr(const void* addr, Dl_info* info) {
    (void)addr;
    if (info) info->dli_fname = 0, info->dli_fbase = 0, info->dli_sname = 0, info->dli_saddr = 0;
    return 0;
}
#endif
