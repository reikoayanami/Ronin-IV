/* RKO (11/12/26 18:38) — T10.1 (F10, ADR 009): execinfo.h para Windows (MinGW no lo trae): backtrace (RtlCaptureStackBackTrace) y
 * backtrace_symbols_fd (dirección, módulo y desplazamiento en el módulo, sin nombres), en port/src/win32/plat_win32.c. Los usan guestfn.c
 * (UNIMPL estricto) y os/osreport.c (OSPanic) para escribir la pila antes de abortar. */
#ifndef SCON4_WIN32_EXECINFO_H
#define SCON4_WIN32_EXECINFO_H
#ifdef __cplusplus
extern "C" {
#endif
int backtrace(void** buffer, int size);
void backtrace_symbols_fd(void* const* buffer, int size, int fd);
#ifdef __cplusplus
}
#endif
#endif
