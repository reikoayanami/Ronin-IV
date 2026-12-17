/* RKO (27/09/26 12:45) — T5.19: la VM SEQ en el port (game/seq_main.c + SEQ_CmdI de game/seq_cmdcmn.c) con un script
 * sintético en RAM de consola y la tabla de opcodes real del DOL (arranque desde la ISO):
 *   - SEQ_Setup_Inner: tamaño de la reserva, pila de cada hilo, copia de _SEQ_T en el estado global, pc del hilo 1;
 *   - operandos: registro del hilo, global (0x18), [reg + imm32] (0x40), [reg + reg + imm16] (0x80), inmediato en
 *     línea (0x3F) y GameCfg (0x3C);
 *   - SEQ_CmdI: mov/add/mul/cmp/test/clamp y el acumulador r21;
 *   - SEQ_CmdSEQ2 (control de flujo): bucle con bltz, bl/blr con la pila del hilo, sleep en 8.8 frames (el hilo no
 *     corre mientras espera) y arranque de otro hilo en script + desplazamiento;
 *   - T5.20: SEQ_CmdREG (intercambio, push/pop), grupo 0x3B (salto si a == b, var[i] = a == b ? c : d) y
 *     0x3C0A (var = rand % n), con variables del script (ids 0x7FFFFF00+n) en la tabla de la celda TCG en curso;
 *   - T5.21: SEQ_CmdP (salto a script + operando), SEQ_CmdIS (16 bits con signo) y SEQ_CmdSEQ1 01 (acabar el hilo:
 *     el hilo deja de contar como vivo);
 *   - al llegar a un opcode sin portar (modo tolerante) el hilo cede con el pc en ese opcode, y SEQ_Exec cuenta el
 *     hilo como vivo; SEQ_Free devuelve la memoria.
 * RKO (29/10/26 13:49) — T5.77 (P3): el opcode «sin portar» era 0x07000000 (CmdIL entero sin C); IL ya tiene C y su 0x00
 * imprime y sigue. Ahora es 0x07FF0000: fuera de la tabla de salto de IL (0x00-0x16), el asm devuelve el mismo pc y el
 * port cede con SEQ_CASE_UNIMPL, así que el test no depende de lo que quede por portar. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/game.h"
#include "game/seq.h"
#include "game/tcgseq.h"
#include "game/slib.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define SCRIPT 0x80900000u
#define DATA   0x80900100u

static u32 wpos;
static void W(u32 w) {
    ((gu32*)gmem_host(wpos))->v = w;
    wpos += 4;
}
static u32 R(u32 a) { return ((gu32*)gmem_host(a))->v; }

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(0x80A00000u), 0x100000);
    int free0 = fn_80012FCC((MHeap*)lbl_80222BA8);

    /* cabecera: 2 hilos, 4 palabras globales, 0x10 de pila por hilo */
    wpos = SCRIPT;
    W(2), W(4), W(0x10), W(0);
    u32 code = wpos;
    W(0x0402023F), W(0x00001234);                      /* mov r2, #0x1234 */
    W(0x0407023F), W(0x00000010);                      /* add r2, #0x10       → 0x1244 */
    W(0x0402033F), W(0x00000005);                      /* mov r3, #5 */
    W(0x04090203);                                     /* mul r2, r3          → 0x5B54 */
    W(0x0402043F), W(DATA);                            /* mov r4, #DATA */
    W(0x04024400), W(0x00000008), W(0x3F000000), W(7); /* mov [r4+8], #7 */
    W(0x0402053F), W(0x00000004);                      /* mov r5, #4 */
    W(0x04028400), W(0x00100005), W(0x3F000000), W(9); /* mov [r4+r5+0x10], #9 → DATA+0x14 */
    W(0x04021802);                                     /* mov g0, r2 */
    W(0x0411023F), W(0x00005B54);                      /* cmp r2, #0x5B54     → r21 = 0 */
    W(0x0402063F), W(50);                              /* mov r6, #50 */
    W(0x04140603);                                     /* clamp r6, r3, pop   → [5, 20] = 20 */
    u32 test = wpos;
    W(0x04037C00), W(0x00000000), W(0x3F000000), W(0x00000200); /* test GameCfg.flags, #0x200 → r21 */
    u32 stop = wpos;
    W(0x07FF0000);                                     /* grupo 0x07 (CmdIL), subopcode 0xFF: sin portar → cede */

    _SEQ_TSK* t = (_SEQ_TSK*)F_LoadMalloc(lbl_80222BA8, sizeof(_SEQ_TSK));
    memset(t, 0, sizeof(*t));
    SEQ_Setup_Inner(t, gmem_host(SCRIPT), NULL, 0);
    _SEQ_T* seq = &t->seq;
    CHECK(seq->nthreads == 3 && seq->nglob == 4 && seq->nstack == 0x10);
    CHECK(seq->size == 4 + 3 * 0x60 / 4 + 0x10 * 2);
    CHECK(seq->glob == seq->reg + 3 * 0x60 && seq->stack == seq->glob + 4 * 4);
    SREG_T* g = DP(SREG_T, seq->reg);
    CHECK(g[1].r[ST_SP] == (s32)(seq->stack + 0x10 * 2 * 4) && g[2].r[ST_SP] == (s32)(seq->stack + 0x10 * 4));
    CHECK(g->r[SG_SPEED] == 0x100 && g->r[SG_TASK] == (s32)GADDR(t) && g->r[SG_SEQ + 8] == (s32)SCRIPT);
    CHECK((u32)g[1].r[ST_PC] == code && g[2].r[ST_PC] == 0);

    /* GameCfg.flags = 0x280 (lo que pone el arranque) y el tope del clamp en la pila del hilo 1 */
    lbl_802261D8.flags = 0x280;
    g[1].r[ST_SP] -= 4;
    ((gs32*)gmem_host((u32)g[1].r[ST_SP]))->v = 20;
    u32 sp0 = (u32)g[1].r[ST_SP];

    int alive = SEQ_Exec(seq, 0);
    CHECK(alive == 1);                                 /* el hilo 1 sigue (cedió) y el 2 no tiene código */
    CHECK(g[1].r[2] == 0x5B54 && g[1].r[3] == 5 && g[1].r[4] == (s32)DATA && g[1].r[5] == 4);
    CHECK(R(DATA + 8) == 7 && R(DATA + 0x14) == 9);
    CHECK(g->r[0] == 0x5B54);                          /* global 0x18 = r0 del hilo 0 */
    CHECK(g[1].r[6] == 20 && (u32)g[1].r[ST_SP] == sp0 + 4); /* clamp saca el tope */
    CHECK(g[1].r[0x15] == 0x200);                      /* test: acumulador = flags & 0x200 */
    CHECK((u32)g[1].r[ST_PC] == stop);                 /* cedió en el opcode sin portar */
    CHECK(g->r[SG_FRAME] == 1 && g->r[SG_TID] == 1);

    /* sin el bit, el test da 0; el hilo sigue cediendo en el mismo sitio en cada frame */
    lbl_802261D8.flags = 0x080;
    g[1].r[ST_PC] = (s32)test;
    CHECK(SEQ_Exec(seq, 0) == 1);
    CHECK(g[1].r[0x15] == 0 && (u32)g[1].r[ST_PC] == stop);
    CHECK(SEQ_Exec(seq, 0) == 1 && (u32)g[1].r[ST_PC] == stop && g->r[SG_FRAME] == 3);

    SEQ_Free(seq, 0);
    CHECK(seq->reg == 0);
    SLIB_M_Free(GADDR(lbl_80222BA8), t);

    /* --- control de flujo --- */
    wpos = SCRIPT;
    W(2), W(4), W(0x10), W(0);
    W(0x0402023F), W(0);                               /* +10 mov r2, #0 */
    W(0x04050002);                                     /* +18 loop: inc r2 */
    W(0x0411023F), W(3);                               /* +1C cmp r2, #3 */
    W(0x01370000), W(0x18);                            /* +24 bltz loop */
    W(0x013C0000), W(0x50);                            /* +2C bl sub */
    W(0x01020002), W(0x60);                            /* +34 arrancar el hilo 2 en +60 */
    W(0x01000002);                                     /* +3C sleep 2 */
    u32 after = wpos;
    W(0x07FF0000);                                     /* +40 sin portar */
    W(0), W(0), W(0);                                  /* +44 relleno */
    W(0x0402073F), W(0x77);                            /* +50 sub: mov r7, #0x77 */
    W(0x01450000);                                     /* +58 blr */
    W(0);                                              /* +5C */
    W(0x0402083F), W(0x55);                            /* +60 hilo 2: mov r8, #0x55 */
    u32 t2stop = wpos;
    W(0x07FF0000);                                     /* +68 sin portar */

    t = (_SEQ_TSK*)F_LoadMalloc(lbl_80222BA8, sizeof(_SEQ_TSK));
    memset(t, 0, sizeof(*t));
    SEQ_Setup_Inner(t, gmem_host(SCRIPT), NULL, 0);
    seq = &t->seq;
    g = DP(SREG_T, seq->reg);
    u32 sp1 = (u32)g[1].r[ST_SP];
    CHECK(SEQ_Exec(seq, 0) == 2);                      /* frame 1: los dos hilos vivos */
    CHECK(g[1].r[2] == 3 && g[1].r[7] == 0x77 && (u32)g[1].r[ST_SP] == sp1);
    CHECK(g[1].r[ST_WAIT] == 0x200 && (u32)g[1].r[ST_PC] == after);
    CHECK(g[2].r[8] == 0x55 && (u32)g[2].r[ST_PC] == t2stop && g[2].r[ST_SP] == (s32)(seq->stack + 0x10 * 4));
    g[1].r[2] = 0;
    CHECK(SEQ_Exec(seq, 0) == 2);                      /* frame 2: el hilo 1 sigue durmiendo */
    CHECK(g[1].r[ST_WAIT] == 0x100 && g[1].r[2] == 0 && (u32)g[1].r[ST_PC] == after);
    CHECK(SEQ_Exec(seq, 0) == 2);                      /* frame 3: despierta y cede en el opcode sin portar */
    CHECK(g[1].r[ST_WAIT] == 0 && (u32)g[1].r[ST_PC] == after);
    SEQ_Free(seq, 0);
    SLIB_M_Free(GADDR(lbl_80222BA8), t);

    /* --- T5.20: REG, 0x3B, 0x3C0A con variables del script --- */
    _TCGCELLDATA* cd = (_TCGCELLDATA*)F_LoadMalloc(lbl_80222BA8, sizeof(_TCGCELLDATA));
    memset(cd, 0, sizeof(*cd));
    DP_SET(cd->tex, (u32*)F_LoadMalloc(lbl_80222BA8, 4 * 4));
    memset(DP(void, cd->tex), 0, 16);
    cd->ntex = 4;
    set_lpCTD(cd);
    wpos = SCRIPT;
    W(2), W(4), W(0x10), W(0);
    W(0x0402023F), W(0x11);                            /* +10 mov r2, #0x11 */
    W(0x0402033F), W(0x22);                            /* +18 mov r3, #0x22 */
    W(0x03020203);                                     /* +20 swap r2, r3 */
    W(0x03030002);                                     /* +24 push r2 (0x22) */
    W(0x03040004);                                     /* +28 pop r4 */
    W(0x3B010000), W(0x44), W(5), W(5);                /* +2C si 5 == 5 → +44 */
    W(0x0402053F), W(0xBAD);                           /* +3C (saltado) */
    W(0x3B210000), W(1), W(2), W(0x33), W(0x44), W(0x7FFFFF01); /* +44 var1 = 1 == 2 ? 0x33 : 0x44 */
    W(0x3C0A0000), W(1), W(0x7FFFFF02);               /* +5C var2 = rand % 1 = 0 */
    u32 stop3 = wpos;
    W(0x07FF0000);
    t = (_SEQ_TSK*)F_LoadMalloc(lbl_80222BA8, sizeof(_SEQ_TSK));
    memset(t, 0, sizeof(*t));
    SEQ_Setup_Inner(t, gmem_host(SCRIPT), NULL, 0);
    seq = &t->seq;
    g = DP(SREG_T, seq->reg);
    ((gs32*)DP(u32, cd->tex))[2].v = 7;
    SEQ_Exec(seq, 0);
    CHECK(g[1].r[2] == 0x22 && g[1].r[3] == 0x11 && g[1].r[4] == 0x22 && g[1].r[0x15] == 0x22);
    CHECK(g[1].r[5] == 0);                             /* el salto de 0x3B se tomó */
    CHECK(((gs32*)DP(u32, cd->tex))[1].v == 0x44 && ((gs32*)DP(u32, cd->tex))[2].v == 0);
    CHECK((u32)g[1].r[ST_PC] == stop3);
    SEQ_Free(seq, 0);
    SLIB_M_Free(GADDR(lbl_80222BA8), t);

    /* --- T5.21: CmdP, CmdIS, SEQ1 --- */
    wpos = SCRIPT;
    W(2), W(4), W(0x10), W(0);
    W(0x0402023F), W(0x20);                            /* +10 mov r2, #0x20 */
    W(0x09140002);                                     /* +18 saltar a script + r2 (= +20) */
    W(0x0402053F);                                     /* +1C (saltado) */
    W(0x0402063F), W(0x7FFF0000);                      /* +20 mov r6, #0x7FFF0000 */
    W(0x06050006);                                     /* +28 inc.s r6: 16 bits en +0 (mitad alta en BE) → 0x8000 */
    W(0x00010000);                                     /* +2C acabar el hilo */
    t = (_SEQ_TSK*)F_LoadMalloc(lbl_80222BA8, sizeof(_SEQ_TSK));
    memset(t, 0, sizeof(*t));
    SEQ_Setup_Inner(t, gmem_host(SCRIPT), NULL, 0);
    seq = &t->seq;
    g = DP(SREG_T, seq->reg);
    CHECK(SEQ_Exec(seq, 0) == 0);                      /* el único hilo acabó */
    CHECK(g[1].r[ST_PC] == 0 && g[1].r[5] == 0);
    CHECK((u32)g[1].r[6] == 0x80000000u && g[1].r[0x15] == -32768);
    set_lpCTD(NULL);
    SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, cd->tex));
    SLIB_M_Free(GADDR(lbl_80222BA8), cd);
    SEQ_Free(seq, 0);
    SLIB_M_Free(GADDR(lbl_80222BA8), t);
    CHECK(fn_80012FCC((MHeap*)lbl_80222BA8) == free0);

    printf("test_seq: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
