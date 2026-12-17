/* RKO (26/11/26 08:00) — T9.2 (A): gxdec SIN el hash FNV para el pase G (banco_gx.c): el mismo port/src/gfx/gxdec.c, compilado otra vez aquí con
 * GXDEC_SIN_HASH (su fnv() no hace nada) y con los nombres públicos cambiados a bgx_sh_*, para que conviva en el banco con el gxdec de
 * siempre (scon4_gx, con hash). No es una copia: si gxdec.c cambia, esto cambia con él. La ADR 008 apaga el hash en la Vita salvo en
 * lockstep; este pase mide cuánto cuesta. */
#define GXDEC_SIN_HASH 1
#define gxdec_host bgx_sh_gxdec_host
#define gxdec_vtx bgx_sh_gxdec_vtx
#define gxdec_iniciar bgx_sh_gxdec_iniciar
#define gxdec_run bgx_sh_gxdec_run
#define gxdec_texto bgx_sh_gxdec_texto
#define gxdec_volcar bgx_sh_gxdec_volcar
#include "../gfx/gxdec.c"
