/* RKO (30/09/26 21:02) — T5.44b: declaraciones comunes del arnés diferencial (tools/ppcdiff): lo que genera
 * tools/ppcdiff.py por función (tabla de callees sustituidos, envoltorios --wrap y llamada a la función bajo prueba) y
 * lo que pone harness.c (registro de llamadas, valores de retorno deterministas). */
#ifndef PD_RT_H
#define PD_RT_H
#include <stdint.h>

/* clase de un argumento o retorno según su tipo C (el ABI de PPC: enteros/punteros en r3.., floats en f1..) */
typedef enum PdKind {
    PK_VOID = 0,
    PK_I32, PK_U32, PK_I16, PK_U16, PK_I8, PK_U8,
    PK_PTR,
    PK_F32, PK_F64,
    PK_OUTP,   /* T**: en el port es un puntero del host a una variable del host (salida); en el asm, una palabra */
    PK_SBV4,   /* RKO (01/10/26 07:29) — T5.45: struct de 4 B por valor (GXColor): en x86 va en un registro; MWCC pasa un puntero a una
                * copia. El valor que se registra es la palabra big-endian de sus 4 bytes */
    PK_I64,    /* RKO (23/11/26 18:32) — T8.23 (B): entero de 64 bits (s64/u64/OSTime), SOLO como argumento de un stub (OSSetAlarm): en el asm, un
                * par de registros alineado (r3:r4, r5:r6, r7:r8, r9:r10; alto en el primero); se registra el valor entero de 64 bits */
} PdKind;

#define PD_MAXARGS 24

typedef struct PdCallee {
    const char* name;     /* símbolo C del port */
    uint32_t addr;        /* dirección en el DOL */
    int nargs;
    uint8_t kind[PD_MAXARGS];
    uint8_t ret;
    uint8_t variadic;     /* solo se registran los argumentos fijos */
    uint32_t used;        /* bit i = el asm del callee lee el argumento i (tools/callgraph.py argregs): solo esos se
                           * comparan (los demás llevan basura en el asm, p. ej. un 3.er argumento que se ignora) */
    /* RKO (22/10/26 10:48) — T5.73: argumentos variádicos de los stubs. fmtarg = posición del formato de printf (el último
     * fijo, un char*: OSReport, GLIB_DPrintf, print_text_to_screen…) o -1; vafix = tipos fijos de --vastub («u», «s»,
     * «p», «f» por argumento) o NULL. Con uno de los dos, el envoltorio y el gancho leen también los variádicos */
    int fmtarg;
    const char* vafix;
} PdCallee;

/* generado por tools/ppcdiff.py */
extern const PdCallee pd_callees[];   /* ordenada por addr */
extern const int pd_ncallees;
extern const PdCallee pd_target;      /* la función bajo prueba */
extern const char* pd_target_file;
/* RKO (02/10/26 16:02) — T5.47: nombres de los parámetros de la función bajo prueba (de su definición; "" si no los
 * hay), para los papeles automáticos de los modos dirigidos */
extern const char* const pd_target_argnames[];
/* funciones del DOL que el port resuelve con la libc del host (memcpy, strlen…): el intérprete entra en su asm de MSL
 * en vez de tratarlas como stub UNIMPL */
extern const uint32_t pd_follow[];
extern const int pd_nfollow;
/* dirección de cada envoltorio __wrap_X (mismo orden que pd_callees): GFN(X) en la TU da &__wrap_X, que hay que
 * traducir a la dirección del DOL */
extern void* const pd_wrap_ptr[];
/* llama a la función bajo prueba con sus argumentos (iv: enteros/punteros en orden; fv: floats en orden) y deja el
 * retorno en *ret (entero, dirección de consola o bits del float) */
void pd_call_target(const uint64_t* iv, const double* fv, uint64_t* ret);

/* harness.c: lo llaman los envoltorios generados (lado C). Devuelve el retorno (entero, dirección de consola o bits
 * de float/double según pd_callees[idx].ret). */
uint64_t pd_c_stub(int idx, const uint64_t* iv, const double* fv);
static inline float pd_bits2f(uint64_t b) { union { uint32_t u; float f; } x; x.u = (uint32_t)b; return x.f; }
static inline double pd_bits2d(uint64_t b) { union { uint64_t u; double d; } x; x.u = b; return x.d; }
static inline uint64_t pd_f2bits(float f) { union { uint32_t u; float f; } x; x.f = f; return x.u; }
static inline uint64_t pd_d2bits(double d) { union { uint64_t u; double d; } x; x.d = d; return x.u; }
/* puntero del host → palabra de consola (dentro de la ventana: la misma dirección; NULL: 0; fuera: PD_HOSTPTR) */
uint32_t pd_c_ptr(const void* p);
/* salidas T** de la función bajo prueba: valor inicial y lo que dejó el C (dirección de consola o marca) */
#define PD_OUT_INIT 0x0BADCAFEu
extern uint32_t pd_outp_c[PD_MAXARGS];
extern uint32_t pd_outp_init[PD_MAXARGS];   /* T5.73: valor inicial de cada T** (PD_OUT_INIT salvo --outp) */
#define PD_HOSTPTR 0x00000001u   /* marca: puntero a la pila (host en C, pila del intérprete en el asm) */
#define PD_HOSTDATA 0x00000003u  /* marca: dato estático/heap del host (literales del port): casa con cualquier valor */
/* RKO (09/10/26 20:13) — T5.57: --outstub (tras pd_c_stub, el envoltorio del stub idx escribe la palabra fija en su
 * argumento de salida arg) y --fifo (escritura del C en la FIFO de GX: v en los bits bajos, n = 1, 2 o 4 bytes) */
void pd_c_outstub(int idx, int arg, void* p);
void pd_c_outstub_p(int idx, int arg, void* p); /* RKO (15/11/26 14:32) — T8.4 (A): --outstub de un T** */
void* pd_c_fnarg(uint32_t v); /* RKO (15/11/26 14:36) — T8.4 (A): argumento puntero a función de la función bajo prueba */
void pd_fifo_put(uint32_t v, uint32_t n);
/* RKO (22/10/26 10:48) — T5.73: argumentos variádicos y texto.
 * - pd_c_stub_va: tras pd_c_stub, el envoltorio de un stub variádico con formato (fmtarg) o con --vastub (vafix) añade al
 *   suceso los variádicos que lee de su va_list (los tipos salen del formato, con las reglas de parse_format de MSL).
 * - pd_c_text: los envoltorios de sprintf/vsprintf (msl_* y los del host) registran el texto que han escrito en s (n =
 *   lo que devolvieron); which 0 = sprintf, 1 = vsprintf. En el asm, el gancho ejecuta sprintf/vsprintf del DOL aparte y
 *   registra lo mismo.
 * - pd_vacmp: 0 = nada de esto (--no-va-cmp); pd_textfn: direcciones de sprintf y vsprintf en el DOL (0 = sin texto).
 * - pd_msl_sprintf: el sprintf de MSL del port sin envolver (para escribir el texto de los stubs), o NULL. */
#include <stdarg.h>
void pd_c_stub_va(int idx, const void* fmt, va_list* ap);
void pd_c_text(int which, const char* s, int n);
extern const int pd_vacmp;
extern const uint32_t pd_textfn[2];
extern int (*const pd_msl_sprintf)(char* s, const char* fmt, ...);
#endif
