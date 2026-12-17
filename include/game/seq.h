/* RKO (27/09/26 09:05) — T5.19: la VM SEQ (bytecode .seq de Eighting). game/seq_main.c = núcleo del intérprete
 * (SEQ_Exec/Msg/Exit, operandos SEQ_RegCMD1/2/RegGP, reserva de hilos); los opcodes van en seq.c/seq_cmdcmn.c y se
 * despachan por el byte alto de la palabra con la tabla lbl_802103A0 (101 grupos).
 *
 * Modelo (deducido del asm):
 *   - Un script tiene N hilos. Cada hilo es un SREG_T de 24 registros de 32 bits (0x60 B). El hilo 0 no ejecuta
 *     código: sus registros son el estado global (SG_*) y, a la vez, los registros globales 0x18-0x2F de la VM.
 *   - Operandos (byte descriptor): 0x00-0x17 registro del hilo, 0x18-0x2F global, 0x30-0x3F especiales (RegGP:
 *     estructuras del juego o inmediato en línea), bit 0x40 = [reg + imm32], bit 0x80 = [reg + reg2 + imm16].
 *   - Un opcode devuelve el pc siguiente; 0 = el hilo cede hasta el frame siguiente (el pc guardado es el del
 *     último opcode que devolvió otro pc; el opcode pone ST_PC a 0 para terminar el hilo).
 * Todo el bytecode y los registros viven en RAM de consola (big-endian): en el port se leen con SEQ_W/SREG. */
#ifndef GAME_SEQ_H
#define GAME_SEQ_H
#include "game/cxx.h"
#include "game/obj.h"
#include "guest/gmem.h"

typedef struct DISC_STRUCT SREG_T {
    s32 r[0x18];
} SREG_T;
GMEM_ASSERT_SIZE(SREG_T, 0x60);

/* registros de un hilo */
#define ST_WAIT 0x00    /* espera en 8.8 frames: se le resta SG_SPEED cada frame */
#define ST_HOOK 0x01    /* pc de la rutina por frame (tras ejecutar todos los hilos; la del hilo 1 va antes) */
#define ST_PC   0x16
#define ST_SP   0x17    /* pila del hilo (crece hacia abajo desde su zona) */
/* registros del hilo 0 (estado global) */
#define SG_TID    0x01  /* hilo en curso: n, o 0xFFFE0000+n (hook), 0xFFFF0001 evento, 0xFFFD0001 mensaje, 0xFFFC0001 fin */
#define SG_FLAGS  0x02  /* 1 = se para con la pausa, 4 = SEQ_Print, 8 = no terminar con el mensaje 1, 0x10 = sin mensajes */
#define SG_EVENT  0x03  /* evento en curso (0x100 mensaje, 0x200 fin, 0x400/0x800/0x1000 temporizadores) */
#define SG_EVMASK 0x04  /* eventos con manejador */
#define SG_EVPC   0x05  /* pc del manejador de eventos */
#define SG_MSG    0x06  /* último mensaje de tarea */
#define SG_FRAME  0x07  /* frames ejecutados */
#define SG_TIMER0 0x08  /* 3 temporizadores (0x08-0x0A) */
#define SG_SPEED  0x0B  /* 0x100 = 1 frame por frame */
#define SG_PRINT  0x0C  /* nivel de SEQ_Print (> 0: callado) */
#define SG_TASK   0x0D  /* datos de la tarea dueña */
#define SG_SEQ    0x0F  /* 0x0F-0x17: copia de _SEQ_T (sin unk4) */

typedef struct DISC_STRUCT _SEQ_T {
    s32 size;                  /* 0x00 palabras reservadas (hilos + globales + pilas) */
    s32 unk4;                  /* 0x04 */
    s32 nthreads;              /* 0x08 hilos + 1 (el 0 es el global) */
    s32 nglob;                 /* 0x0C palabras de la zona global */
    s32 nstack;                /* 0x10 palabras de pila por hilo */
    DISC_PTR(SREG_T) reg;      /* 0x14 registros: reg[0] global, reg[1..] hilos */
    DISC_PTR(u32) glob;        /* 0x18 */
    DISC_PTR(u32) stack;       /* 0x1C */
    DISC_PTR(ObjEntry) obj;    /* 0x20 objeto del que sale el script (se borra al liberar) */
    DISC_PTR(void) script;     /* 0x24 */
} _SEQ_T;
GMEM_ASSERT_SIZE(_SEQ_T, 0x28);

typedef struct DISC_STRUCT _SEQ_TSK {
    s32 state;                 /* 0x00 0xF0 = terminar */
    u32 arg;                   /* 0x04 */
    _SEQ_T seq;                /* 0x08 */
} _SEQ_TSK;
GMEM_ASSERT_SIZE(_SEQ_TSK, 0x30);

/* cabecera de un script (en script + desplazamiento): hilos - 1, globales, pila por hilo, ?; el código del hilo 1
 * empieza detrás (+0x10) */
typedef struct DISC_STRUCT SeqHeader {
    s32 nthreads;
    s32 nglob;
    s32 nstack;
    s32 unkC;
} SeqHeader;

#define SEQ_EXIT 0xF0

/* una palabra de bytecode / un registro por dirección (big-endian en el port) */
typedef unsigned int seqw;   /* palabra de bytecode/operando: `unsigned int` como en el mangling (u32 es long en MWCC) */
#if defined(GMEM_TARGET_PC)
/* RKO (24/11/26 13:14) — T8.26 (A): en el port, sin exigir alineación. Un guion de la demo (G4NJDA, f ≈ 900: el hilo 11 del script 0x803174E0)
 * lleva un bnz a script + 0x9EB5 (desplazamiento impar en los datos del juego) y la VM lee el opcode en 0x80321395: la consola hace un lwz
 * desalineado (SEQ_Exec, 800C9024 «lwz r0, 0(r5)»; Gekko lo admite) y lee 00000000 = 00/00 «ceder», igual que aquí. Con gu32 (alineación 4)
 * era UB (UBSan: seq_main.c:496); el tipo empaquetado da el mismo valor big-endian con cualquier dirección (en x86, el mismo código). */
typedef struct DISC_STRUCT __attribute__((packed)) seqw_be {
    u32 v;
} seqw_be;
#define SEQ_W(p)       (((seqw_be*)(p))->v)
#else
#define SEQ_W(p)       (((gu32*)(p))->v)
#endif
#define SEQ_REGP(r, i) ((seqw*)(r) + (i))  /* dirección del registro i (no se puede tomar & de un campo BE) */

/* valor del registro global n (0x18-0x2F): los globales son los registros del hilo 0 */
#if defined(GMEM_TARGET_PC)
#define SEQ_GREG(seq, n) SEQ_W(SEQ_REGP(DP(SREG_T, (seq)->reg), (n)) - 0x18)
#else
#define SEQ_GREG(seq, n) ((seq)->reg - 1)->r[n]   /* así lo direcciona el original (el índice pasa de 0x17) */
#endif

typedef seqw* (*SeqCmd)(struct _SEQ_T* seq, struct SREG_T* r, unsigned int* pc);
#if defined(GMEM_TARGET_PC)
EXTERN_C_BEGIN
extern gu32 lbl_802103A0[101];   /* tabla de opcodes (direcciones de consola, BE) */
void seq_trace(const void* seq, const void* r, const void* pc);  /* port/src/os/seqtrace.c (SCON4_SEQ_TRACE) */
/* T5.20: grupo portado solo en parte en el port (el DOL enlaza su asm entero): subopcode sin portar → aviso y cede */
void* seq_unimpl_case(const char* fn, const void* pc);
#define SEQ_CASE_UNIMPL(pc) return (seqw*)seq_unimpl_case(__func__, pc)
/* RKO (02/10/26 20:20) — T5.49: un SEQ-UNIMPL dentro de un manejador (evento, mensaje, fin, hook) lo corta con llamadas sin
 * desapilar: la pila del hilo 1 baja en cada evento hasta pisar memoria ajena (T5.49: 8 B por evento 0x200 → tabla de
 * modelos; luego +0x958 de un personaje). Los sitios que ejecutan un manejador guardan el SP al empezar y, si hubo un
 * SEQ-UNIMPL o una llamada a un stub UNIMPL y el SP no volvió, lo restauran y lo avisan (una vez por pc de manejador). Solo en el port: el DOL ejecuta
 * el grupo entero. */
extern unsigned int gunimpl_any_hits;   /* port/src/guestfn.c */
void seq_handler_check(const void* seq, void* r, const void* pc0, s32 sp0, unsigned int hits0);
/* RKO (11/12/26 06:40) — T9.18b (B): opcode fuera de la tabla (byte alto ≥ 101) o con entrada nula. En la consola el bctrl salta a
 * lo que haya tras lbl_802103A0 (con el relleno 0xCC del guion de Tayuya de SCON4, a media get_song: Dolphin cae con
 * «Unhandled Exception 3», docs/verify/estados.md); en el port saltaba a NULL (rc 139). Ahora va a seq_op_fuera
 * (port/src/os/seqtrace.c): avisa «SEQ-FUERA» una vez por pc y termina el hilo (ST_PC = 0) o el manejador (devuelve NULL).
 * Comportamiento definido solo del port; con un opcode dentro de la tabla no cambia nada. */
seqw* seq_op_fuera(struct _SEQ_T* seq, struct SREG_T* r, unsigned int* pc);
static inline SeqCmd seq_cmd_de(seqw* pc) {
    unsigned int op = SEQ_W(pc) >> 24;
    u32 v = op < 101 ? (u32)lbl_802103A0[op].v : 0;
    SeqCmd f = v != 0 ? GFNCALL(SeqCmd, v) : (SeqCmd)0;
    return f != (SeqCmd)0 ? f : seq_op_fuera;
}
EXTERN_C_END
#define SEQ_CMD(seq, r, pc) (seq_trace(seq, r, pc), seq_cmd_de(pc)(seq, r, pc))
#else
EXTERN_C_BEGIN
extern SeqCmd lbl_802103A0[101];
EXTERN_C_END
#define SEQ_CMD(seq, r, pc) lbl_802103A0[*(pc) >> 24](seq, r, pc)
#endif

#ifndef __cplusplus
#define SEQ_Exit SEQ_Exit__FP6_SEQ_Ti
#define SEQ_Msg SEQ_Msg__FP6_SEQ_TiUi
#define SEQ_Exec SEQ_Exec__FP6_SEQ_Ti
#define SEQ_Task SEQ_Task__FP8_SEQ_TSKUi
#define SEQ_RegCMD2 SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
#define SEQ_RegCMD1 SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
#define SEQ_RegGP SEQ_RegGP__FiPPUiPUi
#define SEQ_PrintREG SEQ_PrintREG__FP6_SEQ_Ti
#define SEQ_PrintSEQ SEQ_PrintSEQ__FP6_SEQ_Ti
#define SEQ_Print SEQ_Print__FP6_SEQ_TPc
#define SEQ_Free SEQ_Free__FP6_SEQ_Ti
#define SEQ_ReqLoadNext SEQ_ReqLoadNext__FPcii
#define SEQ_ReqLoadPrev SEQ_ReqLoadPrev__FPcii
#define SEQ_ReqSetNext SEQ_ReqSetNext__FPviii
#define SEQ_ReqSetPrev SEQ_ReqSetPrev__FPviii
#endif
/* nombres del mapa con tipos que no son los reales (copiados de otra función): se declaran con el nombre mangled
 * tal cual y enlace C, en los dos compiladores */
#define SEQ_Setup SEQ_Setup__FP6_SEQ_TPvP9_OBJECT_Ti
#define SEQ_Setup_Inner SEQ_Setup_Inner__FP6_SEQ_TPvP9_OBJECT_Ti

seqw* SEQ_Exit(struct _SEQ_T* seq, int x);
int SEQ_Msg(struct _SEQ_T* seq, int x, unsigned int msg);
int SEQ_Exec(struct _SEQ_T* seq, int x);
int SEQ_Task(struct _SEQ_TSK* t, unsigned int msg);
unsigned int* SEQ_RegCMD2(struct _SEQ_T* seq, struct SREG_T* r, unsigned int** a, unsigned int** b, unsigned int* pc);
unsigned int* SEQ_RegCMD1(struct _SEQ_T* seq, struct SREG_T* r, unsigned int** a, unsigned int* pc);
unsigned int* SEQ_RegGP(int n, unsigned int** a, unsigned int* pc);
void SEQ_PrintREG(struct _SEQ_T* seq, int x);
void SEQ_PrintSEQ(struct _SEQ_T* seq, int x);
void SEQ_Print(struct _SEQ_T* seq, char* s);
void SEQ_Free(struct _SEQ_T* seq, int x);
struct _SEQ_TSK* SEQ_ReqLoadNext(char* path, int prio, int arg);
struct _SEQ_TSK* SEQ_ReqLoadPrev(char* path, int prio, int arg);
struct _SEQ_TSK* SEQ_ReqSetNext(void* script, int off, int prio, int arg);
struct _SEQ_TSK* SEQ_ReqSetPrev(void* script, int off, int prio, int arg);

EXTERN_C_BEGIN
void SEQ_Setup(struct _SEQ_T* seq, int nthreads, int nglob, int nstack);
void SEQ_Setup_Inner(struct _SEQ_TSK* t, void* script, ObjEntry* obj, int off);
void GLIB_DPrintf(char* fmt, ...);
EXTERN_C_END
#endif
