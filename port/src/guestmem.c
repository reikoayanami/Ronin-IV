/* RKO (26/09/26 10:40) — T4.2: RAM de consola en identidad sobre un memfd (plan F4.2).
 * 0x80000000-0x82000000: MEM1 + pilas de corrutina; 0xC0000000-0xC1800000: alias sin caché de MEM1 (mismo memfd,
 * así que una escritura por un lado se ve por el otro, como en la consola). MAP_FIXED_NOREPLACE: si algo ya ocupa
 * la ventana (p.ej. el shadow de ASan) falla en vez de pisarlo. */
#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if !(defined(GMEM_BASE_VARIABLE) && GMEM_BASE_VARIABLE)
#include <sys/mman.h>
#include <unistd.h>
#elif defined(_WIN32)
#include <sys/mman.h> /* RKO (11/12/26 18:39) — T10.1: el mmap anónimo de port/src/win32/compat (VirtualAlloc) para las pilas */
#endif

#include "guestmem.h"

int gmem_scon4;

void gmem_fault(uint64_t addr, const char* file, int line) {
    fprintf(stderr, "gmem: puntero fuera de la ventana de consola 0x%llx (%s:%d)\n", (unsigned long long)addr, file,
            line);
    abort();
}

#if defined(GMEM_BASE_VARIABLE) && GMEM_BASE_VARIABLE
/* RKO (07/11/26 12:28) — T7.12b (A): base variable (ADR 005; la Vita no puede mapear en 0x80000000 ni tiene memfd/mmap). La RAM de consola
 * es este array: .bss del binario (a cero al arrancar, sin coste en el fichero), alineado a una página, 4 KiB (las páginas de guarda de las
 * pilas de corrutina, coro.c, piden alineación de página; más no: en la Vita, una .bss alineada a más de una página sale en otro
 * segmento LOAD y vita-elf-create falla, visto por C). dolsyms.ld define las variables del DOL relativas a él. Sin alias sin
 * caché: DP/gmem_host pliegan 0xC0000000 sobre MEM1 (gmem.h). */
/* RKO (07/11/26 16:33) — T7.12b (A): __gmem_ram ya no se define aquí sino en gen/dolsyms.S (tools/gen_guest.py --base-variable), en la
 * misma sección que las variables del DOL, para que estas sean relativas a ella y la Vita las reubique (con el PROVIDE del
 * dolsyms.ld salían absolutas). Mismo tamaño (GMEM_MAP_SIZE) y alineación (4 KiB). */
_Static_assert(GMEM_MAP_SIZE == 0x02000000u, "gen_guest.py --base-variable reserva 0x2000000 bytes para __gmem_ram");
static int gmem_iniciada, gmem_usada;
/* RKO (07/11/26 17:17) — T7.12b (A): la ventana de pilas de consola (0x81800000-0x82000000) va en este bloque (gmem.h). En la Vita lo fija la
 * plataforma con gmem_fijar_pilas antes de gmem_init (la parte baja de la pila real del hilo del juego: su kernel mata la aplicación
 * si el SP está fuera de la pila registrada del hilo); en Linux, si nadie lo fija, gmem_init lo pide al montón. */
unsigned char* gmem_pilas;

int gmem_fijar_pilas(void* p) {
    if (p == NULL || ((uintptr_t)p & 0xFFFu)) return -1; /* alineado a página: las guardas de coro.c */
    gmem_pilas = (unsigned char*)p;
    return 0;
}

int gmem_init(void) {
    if (gmem_iniciada) return 0;
    if (gmem_pilas == NULL) {
#if defined(__vita__)
        fprintf(stderr, "gmem: falta gmem_fijar_pilas (pilas de corrutina dentro de la pila del hilo del juego)\n");
        return -1;
#elif defined(_WIN32)
        /* RKO (11/12/26 18:39) — T10.1 (F10): la UCRT no tiene aligned_alloc; páginas propias (las guardas de coro.c son VirtualProtect) */
        void* p = mmap(NULL, GMEM_PILAS_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED) p = NULL;
        if (p == NULL || gmem_fijar_pilas(p) != 0) {
            perror("gmem: pilas de corrutina");
            return -1;
        }
#else
        void* p = aligned_alloc(0x1000, GMEM_PILAS_SIZE);
        if (p == NULL || gmem_fijar_pilas(p) != 0) {
            perror("gmem: pilas de corrutina");
            return -1;
        }
#endif
    }
    /* después de un gmem_shutdown, MEM1 vuelve a cero como con un memfd nuevo; las pilas (coro.c) las gestiona su asignador */
    if (gmem_usada) memset(__gmem_ram, 0, GMEM_MEM1_SIZE);
    gmem_iniciada = gmem_usada = 1;
    return 0;
}

void gmem_shutdown(void) { gmem_iniciada = 0; }
#else
static int mem_fd = -1;

int gmem_fijar_pilas(void* p) { /* T7.12b (A): en identidad la ventana de pilas ya está mapeada en 0x81800000 */
    (void)p;
    return 0;
}

static int map_at(uintptr_t at, size_t size) {
    void* p = mmap((void*)at, size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED_NOREPLACE, mem_fd, 0);
    if (p == MAP_FAILED || (uintptr_t)p != at) {
        fprintf(stderr, "gmem: no se puede mapear 0x%lx (+0x%zx): %s%s\n", (unsigned long)at, size, strerror(errno),
                errno == EEXIST ? " (ocupado: ¿compilado con ASan?)" : "");
        if (p != MAP_FAILED) munmap(p, size);
        return -1;
    }
    return 0;
}

int gmem_init(void) {
    if (mem_fd >= 0) return 0;
    mem_fd = memfd_create("scon4-guest-ram", MFD_CLOEXEC);
    if (mem_fd < 0 || ftruncate(mem_fd, GMEM_MAP_SIZE) != 0) {
        perror("gmem: memfd");
        return -1;
    }
    if (map_at(0x80000000u, GMEM_MAP_SIZE) != 0) return -1;
    if (map_at(0xC0000000u, GMEM_MEM1_SIZE) != 0) {
        munmap((void*)0x80000000u, GMEM_MAP_SIZE);
        return -1;
    }
    return 0;
}

void gmem_shutdown(void) {
    if (mem_fd < 0) return;
    munmap((void*)0x80000000u, GMEM_MAP_SIZE);
    munmap((void*)0xC0000000u, GMEM_MEM1_SIZE);
    close(mem_fd);
    mem_fd = -1;
}
#endif
