/* RKO (26/09/26 12:35) — T4.4: arranque del port desde la ISO del usuario: lo que hacen el IPL y el apploader
 * (docs/boot_state.md) + la carga del DOL. */
#ifndef PORT_BOOT_H
#define PORT_BOOT_H
#include "dolload.h"

typedef struct BootState {
    DolInfo dol;
    uint32_t fst_addr, fst_size, bi2_addr;
} BootState;

/* Requiere gmem_init(). Lee la cabecera, el DOL, el FST y bi2 de la ISO; escribe los globals bajos
 * (0x80000000-0x80000100) con los valores del IPL de Dolphin y coloca FST/bi2 en lo alto de MEM1. 0 = OK. */
int boot_from_iso(const char* iso, BootState* out);
#endif
