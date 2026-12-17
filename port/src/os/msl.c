/* RKO (26/09/26 21:10) — T5.9: funciones de MSL (la libc del juego) cuya semántica difiere de la del host y que el
 * juego usa. En el DOL solo sobrevive `srand` de rand.c (rand lo eliminó el linker): guarda la semilla en su variable
 * (0x80276B78, big-endian), igual que el original, para que el estado de la RAM de consola coincida con Dolphin. */
#include "dolvars.h"
#include "guest/gmem.h"

void srand(unsigned int seed) {
    DP(gu32, DV_ADDR_lbl_80276B78)->v = seed;
}
