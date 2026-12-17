/* RKO (26/09/26 20:55) — T5.8: bloques C2 de la cueva de SCON4 (include/scon4/cave.h). Solo existen en SG4JDA, así que
 * no están en la tabla de gen_guest (generada de G4NJDA): stubs UNIMPL a mano con su dirección de SG4JDA. En G4NJDA
 * nunca se llaman (van bajo SCON4()). */
/* RKO (29/10/26 11:03) — T5.77 (P4): los dos C2 que el port llama al arrancar SG4JDA, en C desde el asm de la cueva
 * (build/SG4JDA/asm/scon4/exi2_cave.s, bloques de build/codes.json): «Unlock Everything v2» y «Battle Mode is the default
 * menu option». Escriben en RAM de consola con los tipos de gmem.h, como el resto del juego. */
#include "guestfn.h"
#include "guest/gmem.h"
#include "scon4/cave.h"

extern u8 lbl_802231E8[0x1C0];  /* partida (GAME_InitSave), como en game/game.h */
extern gs16 lbl_80243160[0x38]; /* estado de menú (s16), como en game/seq_scene.c */

/* RKO (29/10/26 11:03) — T5.77 (P4): «Unlock Everything v2 [Nick]», cueva 0x80196884 (0x90 B). El gancho sustituye al
 * `li r3, 0` de main+0x108 (el argumento de menu_values_init(0)) y vuelve a main+0x10C con r3 = 0: en el port, main lo
 * llama justo antes de menu_values_init(0). El asm hace, con r30 = 0x80220000 y r3 = -1:
 *   - stw r3 en 0x80223258…0x80223284 (12 palabras: lbl_802231E8+0x70…+0x9C);
 *   - stw r3 en 0x802232FC…0x8022333C (17 palabras: +0x114…+0x154);
 *   - stw 0x1FF03 (lis r31, 2; subi r3, r31, 0xFD) en 0x802232E8 (+0x100).
 * 29 palabras a -1 en total (docs/f5_cierre.md decía 22) y una con 0x1FF03; las de en medio (+0xA0…+0xFC, +0x104…+0x110)
 * no se tocan. Pisa r30 y r31 de main, que los recarga antes de leerlos (0x8000CA9C y 0x8000CAB8): sin efecto en el C. */
void scon4_c2_unlock_everything_v2_1(void) {
    gu32* w = (gu32*)lbl_802231E8;
    unsigned i;
    for (i = 0x70 / 4; i <= 0x9C / 4; i++) w[i].v = 0xFFFFFFFFu;
    for (i = 0x114 / 4; i <= 0x154 / 4; i++) w[i].v = 0xFFFFFFFFu;
    w[0x100 / 4].v = 0x1FF03u;
}

/* RKO (29/10/26 11:03) — T5.77 (P4): «Battle Mode is the default menu option [Nick]», cueva 0x80196914 (0x10 B). El gancho
 * sustituye al `sth r0, 0x0(r3)` (= 0) de fn_800D686C+0x10 por `li r0, 2; sth r0, 0x0(r3)` y repone r0 = 0 antes de volver a
 * +0x14: lbl_80243160[0] (el cursor del menú principal) empieza en 2 = バトルモード. */
void scon4_c2_battle_mode_is_the_default_menu_option_1(void) {
    lbl_80243160[0].v = 2;
}

/* RKO (30/09/26 07:19) — T5.41 */
/* RKO (29/10/26 11:03) — T5.77 (P4): sigue en stub a propósito. Nadie lo llama: el gancho de 0x3C/16 (0x80092154) está
 * modelado en línea en seq_opcode_group_3C (src/game/seq_cmdtcg.c, con seq_r7_prev de seqtrace.c, T5.71). Si alguien
 * llegara a llamarlo, gunimpl_hit lo cuenta en el informe de UNIMPL (T5.77, guestfn.c). */
void scon4_c2_add_random_select_and_reorder_css_v3_2(void) {
    gunimpl_hit(0x80196D7Cu, "scon4_c2_add_random_select_and_reorder_css_v3_2", __builtin_return_address(0));
}
