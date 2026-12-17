/* RKO (11/12/26 18:38) — T10.1 (F10, ADR 009): dlfcn.h para Windows (MinGW no lo trae). Solo Dl_info y dladdr, que usa port/src/guestfn.c
 * para nombrar a quien llama a un stub UNIMPL. Como en la Vita (port/src/vita/compat/dlfcn.h): dladdr dice siempre que no sabe (0) y
 * guestfn.c cae a gfn_cercana («≈ nombre+desplazamiento», la función portada más cercana de la tabla del DOL). Nombres de verdad con
 * DbgHelp (SymFromAddr) quedan para después si hacen falta. */
#ifndef SCON4_WIN32_DLFCN_H
#define SCON4_WIN32_DLFCN_H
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
