/* RKO (30/09/26 14:32) — T5.43: trozo sin nombre (0x80037664-0x800376B0, G4NJDA): seq_init_game00, arranque del script de combate. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void TskExecFunc();
void fn_8002B948();
extern u8 lbl_801FE744[];
extern u8 lbl_802261D8[];
void seq_init();
void seq_init_game00();

asm void seq_init_game00() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    lis r3, lbl_801FE744@ha
    stw r0, 0x14(r1)
    addi r6, r4, lbl_802261D8@l
    li r4, 0x3
    addi r3, r3, lbl_801FE744@l
    lwz r0, 0x0(r6)
    li r5, 0x0
    ori r0, r0, 0x80
    stw r0, 0x0(r6)
    bl seq_init
    bl TskExecFunc
    bl fn_8002B948
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (30/09/26 14:33) — T5.43: C del port, escrito desde el asm (0x80037664, 0x4C B) */
#include "game/game.h"
#include "game/tcgseq.h"
#include "game/tsk.h"

extern char lbl_801FE744[];   /* ruta del script de combate */
void fn_8002B948(void);

/* arrancar el script de combate: flag 0x80 de la partida, script en la cola 3 (se ejecuta ya una vez) y listas de
 * equipo */
void seq_init_game00(void) {
    lbl_802261D8.flags |= 0x80;
    TskExecFunc((void*)seq_init(lbl_801FE744, 3, 0));
    fn_8002B948();
}
#endif
