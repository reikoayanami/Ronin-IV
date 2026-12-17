/* RKO (27/09/26 10:25) — T5.20: game/seq3.c = trozo de seq.c (0x800AA430-0x800AA9B8, G4NJDA): grupo de opcodes
 * 0x0F = SEQ_CmdFILE, ficheros desde el script sobre slib: carga (con o sin reserva, al búfer de un operando),
 * existencia, caché en la FDB, cabecera de un .fpk, cola FTSK y nombres compuestos. El resultado va a r19 y r21 del
 * hilo; los nombres van en línea (cadena rellenada a 4 B) o en un operando. C++ en el DOL. */
#include "game/seq.h"
#include "game/slib.h"

#define SEQ_RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)

#ifndef __cplusplus
#define SEQ_CmdFILE SEQ_CmdFILE__FP6_SEQ_TP6SREG_TPUi
#endif

EXTERN_C_BEGIN
/* RKO (30/09/26 14:49) — T5.43: firma real (chr_file.c): el destino es un char* (en el port, puntero del host: DP) */
void file_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext);
void fpk_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext);
extern const u8 lbl_80279730[8];   /* .sdata2: 8 B a cero */
#if defined(__MWERKS__)
/* el original las llama con menos argumentos de los de su nombre mangled */
FdbEntry* SLIB_FdbCacheFile__FPcUiUlUl(char* path, unsigned int mode);
s32 SLIB_FtskCacheFile__FPcUiUi(char* path, unsigned int param);
#define FDB_CACHE(p, m)  SLIB_FdbCacheFile__FPcUiUlUl(p, m)
#define FTSK_CACHE(p, m) SLIB_FtskCacheFile__FPcUiUi(p, m)
#else
#define FDB_CACHE(p, m)  SLIB_FdbCacheFile(p, m, 0, 0)
#define FTSK_CACHE(p, m) SLIB_FtskCacheFile(p, m, 0)
#endif
EXTERN_C_END

#define SKIP_STRING(pc)                                                                              \
    for (;;) {                                                                                       \
        u32 w_ = SEQ_W(pc);                                                                          \
        if (!(w_ & 0xFF000000) || !(w_ & 0x00FF0000) || !(w_ & 0x0000FF00) || !(w_ & 0x000000FF)) { \
            break;                                                                                   \
        }                                                                                            \
        pc++;                                                                                        \
    }                                                                                                \
    pc++

#define A SEQ_W(a)
#define B SEQ_W(b)
#define STR(p) ((char*)(p))
#define SP() DP(seqw, r->r[ST_SP])

seqw* SEQ_CmdFILE(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    seqw* sp;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* cargar «nombre» en el búfer a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SEQ_RES(SLIB_LoadFile(STR(pc), DP(void, A)));
        SKIP_STRING(pc);
        break;
    case 0x01:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(SLIB_Return_0(pc, DP(void, A), B));
        SKIP_STRING(pc);
        break;
    case 0x02:
        SEQ_RES(GA_RAW(SLIB_LoadMallocFile(STR(pc))));
        pc++;
        SKIP_STRING(pc);
        break;
    case 0x03:
        SEQ_RES(GA_RAW(SLIB_LoadMallocBFile(STR(pc))));
        pc++;
        SKIP_STRING(pc);
        break;
    case 0x04:
        SEQ_RES(F_IsFile(STR(pc)));
        pc++;
        SKIP_STRING(pc);
        break;
    case 0x05: /* cargar el fichero de nombre b en el búfer a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(SLIB_LoadFile(DP(char, B), DP(void, A)));
        break;
    case 0x06:
        sp = SP();
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(SLIB_Return_0(DP(void, SEQ_W(sp)), DP(void, A), B));
        r->r[ST_SP] += 4;
        break;
    case 0x07:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SEQ_RES(GA_RAW(SLIB_LoadMallocFile(DP(char, A))));
        break;
    case 0x08:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SEQ_RES(GA_RAW(SLIB_LoadMallocBFile(DP(char, A))));
        break;
    case 0x09:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SEQ_RES(F_IsFile(DP(char, A)));
        break;
    case 0x0A: /* nombre compuesto con 3 valores de la pila */
        sp = SP();
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        file_sprintf_concat(DP(char, A), B, SEQ_W(sp + 2), SEQ_W(sp + 1), SEQ_W(sp), (char*)lbl_80279730);
        r->r[ST_SP] += 12;
        break;
    case 0x0B: /* cachear «nombre» en la FDB */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        FDB_CACHE(STR(pc), A);
        SKIP_STRING(pc);
        break;
    case 0x0C:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FDB_CACHE(DP(char, A), B);
        break;
    case 0x0D:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SEQ_RES(SLIB_FdbSetAutoCache(A));
        break;
    case 0x0E: /* abrir la cabecera de «nombre».fpk */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SEQ_RES(FPACK_OpenHead(STR(pc), A));
        SKIP_STRING(pc);
        break;
    case 0x0F:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(FPACK_OpenHead(DP(char, A), B));
        break;
    case 0x10:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SEQ_RES(FPACK_Close(A));
        break;
    case 0x11:
        sp = SP();
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fpk_sprintf_concat(DP(char, A), B, SEQ_W(sp + 2), SEQ_W(sp + 1), SEQ_W(sp), NULL);
        r->r[ST_SP] += 12;
        break;
    case 0x12: /* ficheros pendientes en la cola FTSK */
        SEQ_RES(SLIB_FtskNum());
        pc++;
        break;
    case 0x13:
        SLIB_FtskClear();
        pc++;
        break;
    case 0x14: /* encolar «nombre» */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        SEQ_RES(FTSK_CACHE(STR(pc), A));
        SKIP_STRING(pc);
        break;
    case 0x15:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_RES(FTSK_CACHE(DP(char, A), B));
        break;
    }
    return pc;
}
