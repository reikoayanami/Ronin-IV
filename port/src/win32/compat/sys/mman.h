/* RKO (11/12/26 18:38) — T10.1 (F10, ADR 009): sys/mman.h para Windows (MinGW no lo trae). Lo justo para el port: mmap ANÓNIMO (pilas del
 * host de coro_create_host), munmap y mprotect (páginas de guarda de las pilas de corrutina y de fpk/tarjeta), sobre VirtualAlloc,
 * VirtualFree y VirtualProtect (port/src/win32/plat_win32.c). Un mmap de fichero da MAP_FAILED con errno = ENOSYS. Va por delante en la
 * ruta de cabeceras solo en WIN32 (port/CMakeLists.txt), como compat/ de la Vita. */
#ifndef SCON4_WIN32_SYS_MMAN_H
#define SCON4_WIN32_SYS_MMAN_H
#include <stddef.h>
#include <sys/types.h>

#define PROT_NONE 0
#define PROT_READ 1
#define PROT_WRITE 2
#define PROT_EXEC 4
#define MAP_SHARED 0x01
#define MAP_PRIVATE 0x02
#define MAP_FIXED 0x10
#define MAP_ANONYMOUS 0x20
#define MAP_ANON MAP_ANONYMOUS
#define MAP_FAILED ((void*)-1)

#ifdef __cplusplus
extern "C" {
#endif
void* mmap(void* addr, size_t len, int prot, int flags, int fd, off_t off);
int munmap(void* addr, size_t len);
int mprotect(void* addr, size_t len, int prot);
#ifdef __cplusplus
}
#endif
#endif
