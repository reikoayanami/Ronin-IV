/* RKO (26/09/26 10:35) — T4.2: memoria de consola del port (ver docs/adr/003-guest-memory.md). */
#ifndef PORT_GUESTMEM_H
#define PORT_GUESTMEM_H
#include <stdint.h>

#define GMEM_MAP_SIZE   0x02000000u /* 0x80000000-0x82000000: MEM1 (24 MiB) + pilas de corrutina (8 MiB) */
#define GMEM_MEM1_SIZE  0x01800000u
#define GMEM_STACK_BASE 0x81800000u

/* Mapea la RAM de consola en identidad (0x80000000) y su alias sin caché (0xC0000000). 0 = OK.
 * Incompatible con ASan (su shadow ocupa 0x7FFF8000-0x8FFF6FFF): usar UBSan.
 * Con GMEM_BASE_VARIABLE: deja a cero MEM1 del array __gmem_ram (la primera vez ya lo está) y devuelve 0. */
int gmem_init(void);
void gmem_shutdown(void);

/* RKO (07/11/26 12:27) — T7.12b (A): con GMEM_BASE_VARIABLE (opción SCON4_GMEM_BASE; la Vita) la RAM es el array __gmem_ram del binario
 * y no hay alias mapeado: gmem_init solo la deja a cero (ni memfd ni mmap) y la traducción suma la base (la de gmem.h). */
int gmem_fijar_pilas(void* p); /* T7.12b (A): en identidad no hace nada (las pilas están en la ventana mapeada) */
#if defined(GMEM_BASE_VARIABLE) && GMEM_BASE_VARIABLE
#include "guest/gmem.h"
/* RKO (07/11/26 17:17) — T7.12b (A): bloque de 8 MiB (alineado a 4 KiB) para la ventana de pilas de consola; llamar antes de gmem_init (la Vita:
 * la parte baja de la pila del hilo del juego). Sin llamarla, en Linux gmem_init lo pide al montón. 0 = OK. */
/* Traducción: base + desplazamiento (el alias 0xC0000000 cae en MEM1, como en DP); sin aserto, como antes. */
static inline void* gmem_host(uint32_t guest) {
    if (guest >= GMEM_UNCACHED && guest < GMEM_UNCACHED_END) guest -= GMEM_UNCACHED - GMEM_BASE;
    return gmem_raw_host(guest);
}
static inline uint32_t gmem_guest(const void* host) { return gmem_raw_guest(host); }
#else
/* Traducción: en el port la dirección de consola ES el puntero del host. */
static inline void* gmem_host(uint32_t guest) { return (void*)(uintptr_t)guest; }
static inline uint32_t gmem_guest(const void* host) { return (uint32_t)(uintptr_t)host; } /* T7.12b (A) */
#endif

extern int gmem_scon4; /* 1 si el DOL cargado es SG4JDA (lo fija dol_load) */
#endif
