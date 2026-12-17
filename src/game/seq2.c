/* RKO (27/09/26 11:55) — T5.19: game/seq2.c = trozo de seq.c (0x800C6228-0x800C6534, G4NJDA): grupo de opcodes 0x3D,
 * fundidos de pantalla (game/fade.c). Los operandos son palabras en línea que pasan por TCGRead (ids de textura del
 * script). El resto de seq.c (≈140 KB, los demás grupos) sigue sin portar. C++ en el DOL. */
#include "game/tcgseq.h"

EXTERN_C_BEGIN
void fn_80099C78(s32 a, u32 b, s32 c, s32 d);
void fn_80099CDC(s32 a, u32 b, s32 c, s32 d);
void fn_80099D40(s32 x);
void fn_80099D4C(s32 a, s32 b, s32 c, s32 d, s32 e);
void fn_80099DAC(s32 a, s32 b, s32 c, s32 d, s32 e);
void fn_80099E2C(s32 a, u32 b, s32 c, s32 d);
void fn_80099E90(s32 a, u32 b, s32 c, s32 d);
s32 fn_80099EF0(void);
u32 fn_80099F0C(void);
void fn_80099F28(s32 x);
void fn_80099F3C(s32 x);
void fn_80099F50(u32 x);
void fn_80099F6C(u32 x);
void fn_80099F80(s32 x);
void fn_80099F94(int x);
void* fn_80085B2C(int x); /* T5.46: devuelve un puntero (code_800854d0.c) */

#define RD(n) TCGRead((s32*)(pc + (n)))

seqw* seq_opcode_group_3D(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 e2;  /* el 5.º valor de 0x0B va en otra variable (así lo asigna el original) */

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00:
        a = RD(1);
        b = RD(2);
        c = RD(3);
        d = RD(4);
        fn_80099E90(a, b, c, d);
        return pc + 5;
    case 0x01:
        a = RD(1);
        b = RD(2);
        c = RD(3);
        d = RD(4);
        fn_80099E2C(a, b, c, d);
        return pc + 5;
    case 0x02:
        a = RD(1);
        b = RD(2);
        c = RD(3);
        d = RD(4);
        e = RD(5);
        fn_80099DAC(a, b, c, d, e);
        return pc + 6;
    case 0x03:
        r->r[0x15] = fn_80099F0C();
        return pc + 1;
    case 0x04:
        a = RD(1);
        r->r[0x15] = fn_80099EF0() - a;
        return pc + 2;
    case 0x05:
        fn_80099F94(RD(1));
        return pc + 2;
    case 0x06:
        fn_80099F80(RD(1));
        return pc + 2;
    case 0x07:
        fn_80099F6C(RD(1));
        return pc + 2;
    case 0x08:
        fn_80099F3C(RD(1));
        return pc + 2;
    case 0x09:
        fn_80099F28(RD(1));
        return pc + 2;
    case 0x0A:
        fn_80085B2C(0x12);
        return pc + 1;
    case 0x0B:
        a = RD(1);
        b = RD(2);
        c = RD(3);
        d = RD(4);
        e2 = RD(5);
        fn_80099D4C(a, b, c, d, e2);
        return pc + 6;
    case 0x0C:
        fn_80099F50(RD(1));
        return pc + 2;
    case 0x0D:
        a = RD(1);
        b = RD(2);
        c = RD(3);
        d = RD(4);
        fn_80099CDC(a, b, c, d);
        return pc + 5;
    case 0x0E:
        a = RD(1);
        b = RD(2);
        c = RD(3);
        d = RD(4);
        fn_80099C78(a, b, c, d);
        return pc + 5;
    case 0x0F:
        fn_80099D40(RD(1));
        return pc + 2;
    }
    return pc;
}
EXTERN_C_END
