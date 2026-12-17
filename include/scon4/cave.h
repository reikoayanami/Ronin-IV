/* RKO (26/09/26 20:34) — T5.8: bloques C2 de la cueva EXI2 de SCON4 (config/SG4JDA: scon4_c2_*), vistos desde el C del
 * juego. En G4NJDA las llamadas van bajo `if (SCON4())` y se pliegan; SG4JDA enlaza el asm de la TU (MatchingFor). En el
 * port son stubs UNIMPL hasta que se porten. */
#ifndef SCON4_CAVE_H
#define SCON4_CAVE_H
#include "game/cxx.h"

EXTERN_C_BEGIN
void scon4_c2_unlock_everything_v2_1(void); /* «Unlock Everything v2 [Nick]»: hook en main+0x108 */
void scon4_c2_battle_mode_is_the_default_menu_option_1(void); /* hook en fn_800D686C+0x10 */
/* RKO (30/09/26 07:19) — T5.41: «Add Random Select and Reorder CSS v3 [Nick]»: hook en seq_opcode_group_3C+0x5C8 (el lwzx
 * de la tabla del subopcode 0x16; 0x6DAD → personaje al azar) */
void scon4_c2_add_random_select_and_reorder_css_v3_2(void);
EXTERN_C_END
#endif
