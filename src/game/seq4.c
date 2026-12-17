/* RKO (27/09/26 10:05) — T5.21: game/seq4.c = trozo de seq.c (0x800A75C0-0x800A76EC, G4NJDA): grupo de opcodes 0x15 =
 * SEQ_CmdPAUSE, mandos y pausa desde el script (modo del lector de mandos, pausa de slib, vaciar la cola). C++ en el
 * DOL. */
#include "game/seq.h"
#include "game/slib.h"

#ifndef __cplusplus
#define SEQ_CmdPAUSE SEQ_CmdPAUSE__FP6_SEQ_TP6SREG_TPUi
#endif

EXTERN_C_BEGIN
void fn_80014740(int mode);
void fn_800146CC(void);
s32 fn_80014488(int x);
s32 fn_80014284(int x);
void PadFlushQueue(int x);
#if defined(__MWERKS__)
void SLIB_SetPause__FlUl(long frames);   /* el original la llama con un solo argumento */
#define SET_PAUSE(n) SLIB_SetPause__FlUl(n)
#else
#define SET_PAUSE(n) SLIB_SetPause(n, 0)
#endif
EXTERN_C_END

seqw* SEQ_CmdPAUSE(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    s32 v;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80014740(SEQ_W(a));
        break;
    case 0x01:
        fn_800146CC();
        pc++;
        break;
    case 0x02:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        v = fn_80014488(SEQ_W(a));
        r->r[0x13] = v;
        r->r[0x15] = v;
        break;
    case 0x03:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SET_PAUSE(SEQ_W(a));
        break;
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x08:
    case 0x09:
    case 0x0A:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        PadFlushQueue(SEQ_W(a));
        break;
    case 0x0B:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        v = fn_80014284(SEQ_W(a));
        r->r[0x13] = v;
        r->r[0x15] = v;
        break;
    }
    return pc;
}
