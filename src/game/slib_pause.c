/* RKO (27/09/26 02:20) — T5.2: game/slib_pause.c (G4NJDA). Pausa temporizada del juego (C++ en el DOL). */
#include "game/slib.h"
#include "guest/gmem.h" /* SCON4() */

void SLIB_SetPause(long frames, unsigned long unused) {
    (void)unused;
    lbl_80222FB0.step = 8;
    lbl_80222FB0.count = frames;
    if (lbl_80222FB0.count == 0) {
        lbl_80222FB0.value = 0;
        lbl_80222FB0.step = 0;
    }
}

s16 SLIB_MainPause(int value) {
    SlibPause* p = &lbl_80222FB0;

    if (p->lock < 0) {
        p->value = 0;
        return 0;
    }
    if (p->count != 0) {
        p->count--;
        /* SCON4 (parche no documentado en SLIB_MainPause+0x40: sth → nop, docs/scon4/inventory.csv).
         * RKO (29/10/26 13:40) — T5.77: el nop es el `sth r3, 0x0(r5)` de ESTA rama (r3 = step); desde T5.2 se quitaba por error
         * el de la rama de abajo. El valor de pausa no volvía a 0 y en SCON4 la vuelta a la selección desde el
         * entrenamiento se quedaba en negro. Comprobado con ppcdiff --version SG4JDA (lo encontró P4). */
        if (!SCON4()) p->value = p->step;
        if (p->count == 0) {
            p->value = 0;
            p->step = 0;
        }
    } else {
        p->value = value;
    }
    return lbl_80222FB0.value;
}
