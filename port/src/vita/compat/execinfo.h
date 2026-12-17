/* RKO (07/11/26 12:28) — T7.12b (C): execinfo.h para la Vita (VitaSDK no lo trae): backtrace y backtrace_symbols_fd, que usan guestfn.c
 * (UNIMPL estricto) y os/osreport.c (OSPanic) solo para escribir la pila antes de abortar. En la Vita no hay desenrollado
 * de pila fiable sin las tablas de unwind: no da ningún marco y el mensaje de antes (nombre, fichero, línea) basta. */
#ifndef SCON4_VITA_EXECINFO_H
#define SCON4_VITA_EXECINFO_H
static inline int backtrace(void** buffer, int size) {
    (void)buffer, (void)size;
    return 0;
}
static inline void backtrace_symbols_fd(void* const* buffer, int size, int fd) { (void)buffer, (void)size, (void)fd; }
#endif
