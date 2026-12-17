/* RKO (19/11/26 10:09) — T8.13 (C): prototipos de hw_volconv.c, snd_math.c y snd_service.c (port/src/musyx/). Los repetidos en otras cabeceras
 * (mx_hw.h, mx_synth.h, mx_macros.h) son idénticos. */
#ifndef SCON4_MUSYX_MX_MATH_H
#define SCON4_MUSYX_MX_MATH_H

#include "musyx/mx_tipos.h"

/* hw_volconv.c */
void salCalcVolume(u8 voltab_index, SAL_VOLINFO* vi, f32 vol, u32 pan, u32 span, f32 auxa, f32 auxb, u32 itd, u32 dpl2);

/* snd_math.c */
void salApplyMatrix(SND_FMATRIX* mat, SND_FVECTOR* in, SND_FVECTOR* out);
f32 salNormalizeVector(SND_FVECTOR* vec);

/* snd_service.c */
u16 sndRand(void);
s16 sndSin(u16 angle);
void* sndBSearch(void* key, void* base, s32 num, s32 len, void* cmp); /* cmp: dirección de consola (GFNP) */
f64 sndSqrt(f32 x);                                                   /* doble: el asm no hace frsp del resultado */
f32 sndCos(f32 x);
void sndConvertMs(gu32* time);
void sndConvertTicks(gu32* time, SYNTH_VOICE* svoice);
u32 sndConvert2Ms(u32 time);

#endif
