/* RKO (30/09/26 22:06) — T5.44b: aritmética entera de Gekko que en C es trampa o comportamiento indefinido en x86: divw entre 0 o
 * 0x80000000/-1 (no atrapa: -1 si el dividendo es negativo, si no 0, como Dolphin), el resto que genera MWCC (divw +
 * mullw + subf) y slw/srw/sraw con desplazamiento >= 32 (0, o el relleno de signo). Para valores que vienen del script o
 * de datos (el port no debe caer donde la consola sigue). Lo encontró tools/ppcdiff.py (SIGFPE en SEQ_CmdI/0x0A). */
#ifndef GUEST_PPCINT_H
#define GUEST_PPCINT_H
#include "guest/gtypes.h"

#if defined(__MWERKS__)
#define PPC_DIVW(a, b)  ((s32)(a) / (s32)(b))
#define PPC_DIVWU(a, b) ((u32)(a) / (u32)(b))
#define PPC_MODW(a, b)  ((s32)(a) % (s32)(b))
#define PPC_SLW(a, n)   ((u32)(a) << (n))
#define PPC_SRW(a, n)   ((u32)(a) >> (n))
#define PPC_SRAW(a, n)  ((s32)(a) >> (n))
#else
static inline s32 PPC_DIVW(s32 a, s32 b) {
    if (b == 0 || (a == (s32)0x80000000 && b == -1)) return a < 0 ? -1 : 0;
    return a / b;
}
static inline u32 PPC_DIVWU(u32 a, u32 b) { return b ? a / b : 0; }
static inline s32 PPC_MODW(s32 a, s32 b) { return (s32)((u32)a - (u32)PPC_DIVW(a, b) * (u32)b); }
static inline u32 PPC_SLW(u32 a, u32 n) { n &= 0x3F; return n >= 32 ? 0 : a << n; }
static inline u32 PPC_SRW(u32 a, u32 n) { n &= 0x3F; return n >= 32 ? 0 : a >> n; }
static inline s32 PPC_SRAW(s32 a, u32 n) { n &= 0x3F; return n >= 32 ? (a < 0 ? -1 : 0) : a >> n; }
#endif
#endif /* GUEST_PPCINT_H */
