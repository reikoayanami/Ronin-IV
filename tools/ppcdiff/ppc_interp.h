/* RKO (30/09/26 21:02) — T5.44b: intérprete Gekko (PowerPC 750CL) mínimo para la validación diferencial asm ↔ C
 * (tools/ppcdiff). Ejecuta el código ORIGINAL del DOL cargado en la memoria de consola del port (gmem, 0x80000000),
 * leyendo las instrucciones de esa misma memoria; las llamadas (bl/bctrl/blrl y saltos de cola a otra función) pasan
 * por un gancho que decide si se sigue dentro o se sustituyen por un stub. Coma flotante con la semántica de Gekko de
 * guest/ppcfp.h (la misma que usa el C del port). */
#ifndef PPC_INTERP_H
#define PPC_INTERP_H
#include <stdint.h>

typedef union PpcFpr {
    double d;
    uint64_t u;
} PpcFpr;

typedef struct PpcCpu {
    uint32_t r[32];
    PpcFpr f[32];     /* ps0 */
    double ps1[32];   /* segunda mitad de los paired singles */
    uint32_t cr, lr, ctr, xer, fpscr;
    uint32_t gqr[8];
    uint32_t pc;
    uint64_t steps;
    int depth;        /* profundidad de llamadas seguidas (0 = función bajo prueba) */
    /* Cobertura (opcional; NULL = sin medir): en cada instrucción ejecutada con cov_lo <= pc < cov_hi, ppc_run pone
     * cov[(pc - cov_lo) >> 2] = 1. El arnés la usa para medir qué parte de la función bajo prueba se ha ejecutado;
     * cov debe tener al menos (cov_hi - cov_lo) / 4 bytes. */
    uint8_t* cov;
    uint32_t cov_lo, cov_hi;
} PpcCpu;

/* Valor de LR con el que el arnés entra en la función: al volver a él, ppc_run termina con PPC_OK. */
#define PPC_RET_MAGIC 0xFFFFFFF0u

enum { PPC_CALL_FOLLOW = 0, PPC_CALL_HANDLED = 1, PPC_CALL_ABORT = 2 };
/* Gancho de llamadas. Se invoca:
 *   - en toda rama con LK=1 (bl, bla, bcl, bctrl, bclrl) con tail = 0, ANTES de saltar; cpu->lr ya vale la dirección
 *     de vuelta;
 *   - en `b`/`ba` incondicional y en `bctr` (LK=0) con tail = 1 (posible salto de cola; el gancho devuelve FOLLOW si
 *     el destino no es el inicio de una función).
 * HANDLED: el gancho ya ha hecho el efecto de la llamada (resultado en r3/f1, volátiles machacados); el intérprete
 * sigue en cpu->lr (en un salto de cola, eso es volver al llamador). FOLLOW: se salta al destino; si tail = 0, la
 * dirección de vuelta se apila en una pila sombra y depth++; un blr/bclr cuyo destino es la cima de esa pila la saca y
 * hace depth--.
 * RKO (22/10/26 10:48) — T5.73: ABORT: ppc_run termina en el acto y devuelve ppc_call_abort_res (lo rellena el gancho; p. ej.
 * el fallo de una llamada que el gancho ha ejecutado con un ppc_run anidado, para que salga igual que si se hubiera seguido). */
typedef int (*PpcCallHook)(PpcCpu* cpu, uint32_t target, int tail, void* user);

typedef enum {
    PPC_OK = 0,        /* volvió a PPC_RET_MAGIC */
    PPC_FAULT,         /* acceso a memoria fuera de la ventana (addr) o pc fuera de código */
    PPC_UNSUPPORTED,   /* instrucción no implementada (insn) */
    PPC_STEPLIMIT,     /* max_steps agotado (bucle infinito, p. ej. un subopcode inexistente de la VM) */
    PPC_TRAP           /* tw/twi/sc */
} PpcStatus;

typedef struct PpcResult {
    PpcStatus st;
    uint32_t pc, addr, insn;
    char msg[160];
} PpcResult;

/* T5.73: lo que devuelve ppc_run tras PPC_CALL_ABORT */
extern PpcResult ppc_call_abort_res;

/* Memoria: ventana de gmem (GMEM_IN_WINDOW: MEM1 0x80000000-0x81800000, pilas 0x81800000-0x82000000 y el espejo sin
 * caché 0xC0000000-0xC1800000 → misma memoria). Cualquier otra dirección → PPC_FAULT. Big-endian. */
PpcResult ppc_run(PpcCpu* cpu, PpcCallHook hook, void* user, uint64_t max_steps);

/* RKO (09/10/26 20:13) — T5.57: escrituras en la FIFO de GX (0xCC008000-0xCC008007). Con NULL (por defecto) se aceptan
 * y se descartan, como desde T5.48. Si no, cada escritura llama a ppc_fifo_hook(v, n) por orden: n = 1, 2 o 4 bytes con
 * el valor en los bits bajos; una de 8 B (stfd) son dos de 4 B (la palabra alta primero). Lo usa ppcdiff --fifo. */
extern void (*ppc_fifo_hook)(uint32_t v, uint32_t n);
/* RKO (24/10/26 17:39) — T7.9 (P3): registros de hardware 0xCC000000-0xCC00FFFF (MMIO) fuera de la FIFO. ppc_mmio_modo = 0 (por
 * defecto): como siempre, fuera de la ventana (PPC_FAULT). 1: se aceptan lecturas y escrituras de hasta 8 B; lo escrito se
 * guarda en ppc_mmio_mem (BE, desplazamiento = dirección & 0xFFFF) y se relee, y cada escritura se entrega a ppc_mmio_hook
 * (si no es NULL) con la dirección, el valor en los bits bajos y n = 1, 2 o 4 (una de 8 B son dos de 4, la alta primero).
 * Lo usa ppcdiff --mmio descartar|registrar. */
extern int ppc_mmio_modo;
extern void (*ppc_mmio_hook)(uint32_t a, uint32_t v, uint32_t n);
extern uint8_t ppc_mmio_mem[0x10000];

/* Desensamblado mínimo de una palabra (mnemónico + operandos) para los informes; devuelve buf. */
const char* ppc_disasm(uint32_t insn, uint32_t pc, char* buf, int n);
#endif
