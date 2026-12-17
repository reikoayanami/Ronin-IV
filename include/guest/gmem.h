/* RKO (26/09/26 09:35) — T4.1: acceso a la memoria de consola común a MWCC (DOL) y GCC en C (port x86-64).
 *
 * Modelo del port (plan F4): la RAM de la consola se mapea en identidad en 0x80000000 del proceso de PC, en
 * big-endian (los datos se copian tal cual del DOL/disco). Por eso una dirección de consola es también una
 * dirección válida del host, pero:
 *   - los punteros del host miden 8 bytes: dentro de estructuras de consola se guardan como u32 (DISC_PTR);
 *   - los escalares están en big-endian: las estructuras de consola llevan DISC_STRUCT (scalar_storage_order).
 * En MWCC todas las macros se reducen a C normal: el DOL matching no cambia (tools/check.sh lo comprueba).
 *
 * Uso:
 *   typedef struct DISC_STRUCT Foo { s32 hp; DISC_PTR(struct Foo) next; f32 x; } Foo;
 *   GMEM_ASSERT_SIZE(Foo, 0xC);
 *   Foo* n = DP(Foo, foo->next);        // leer un puntero de consola
 *   DP_SET(foo->next, n);               // escribir un puntero de consola
 *   if (SCON4()) { ... }                // lógica solo de Super Clash of Ninja 4
 *
 * Reglas (GCC, scalar_storage_order):
 *   - Toda estructura anidada dentro de una DISC_STRUCT también debe ser DISC_STRUCT.
 *   - No se puede tomar la dirección de un campo escalar (&foo->hp): GCC da error. Copiar a una local.
 *   - Nada de punteros del host dentro de DISC_STRUCT: siempre DISC_PTR.
 */
#ifndef GUEST_GMEM_H
#define GUEST_GMEM_H

#include "guest/gtypes.h"

#if defined(__MWERKS__)
#define GMEM_TARGET_DOL 1
#elif defined(__GNUC__) && !defined(__cplusplus)
#define GMEM_TARGET_PC 1
#else
#error "gmem.h: solo MWCC (DOL) o GCC en modo C (port); scalar_storage_order no existe en C++"
#endif

/* Ventana de consola: MEM1 (24 MiB) + pilas de corrutina del port (0x81800000-0x82000000) y su alias sin caché. */
#define GMEM_BASE         0x80000000u
#define GMEM_MEM1_END     0x81800000u
#define GMEM_WINDOW_END   0x82000000u
#define GMEM_UNCACHED     0xC0000000u
#define GMEM_UNCACHED_END 0xC1800000u

#define GMEM_IN_WINDOW(a) \
    (((a) >= GMEM_BASE && (a) < GMEM_WINDOW_END) || ((a) >= GMEM_UNCACHED && (a) < GMEM_UNCACHED_END))

#if GMEM_TARGET_DOL
/* ---- MWCC: C de siempre, sin coste ---- */
typedef u32 gmem_u32;

#define DISC_STRUCT
#define DISC_PTR(T)            T*
#define DP(T, v)               ((T*)(v))
#define DP_SET(lhs, p)         ((lhs) = (p))
#define GADDR(p)               ((gmem_u32)(p))
#define GP_RAW(T, v)           ((T*)(v))
#define GA_RAW(p)              ((gmem_u32)(p))
#define DP_SET_RAW(lhs, p)     ((lhs) = (p))
#define GMEM_ASSERT_SIZE(T, n) typedef char gmem_size_##T[(sizeof(T) == (n)) ? 1 : -1]

#if defined(VERSION_SG4JDA)
#define SCON4() 1
#else
#define SCON4() 0
#endif

#else
/* ---- GCC (port): big-endian por estructura, punteros de 32 bits con aserto de rango ---- */
typedef u32 gmem_u32;

#define DISC_STRUCT            __attribute__((scalar_storage_order("big-endian")))
#define DISC_PTR(T)            gmem_u32
#define GMEM_ASSERT_SIZE(T, n) _Static_assert(sizeof(T) == (n), "tamaño de " #T " distinto al de la consola")

__attribute__((noreturn, cold)) void gmem_fault(uint64_t addr, const char* file, int line);

static inline gmem_u32 gmem_check(uint64_t a, const char* file, int line) {
    if (a != 0 && !GMEM_IN_WINDOW(a)) gmem_fault(a, file, line);
    return (gmem_u32)a;
}

#if defined(GMEM_BASE_VARIABLE) && GMEM_BASE_VARIABLE
/* RKO (07/11/26 12:27) — T7.12b (A): BASE VARIABLE (ADR 005; opción de CMake SCON4_GMEM_BASE, la de la Vita). La RAM de consola es un array
 * del propio binario, __gmem_ram (port/src/guestmem.c: 32 MiB = MEM1 + pilas de corrutina), en la dirección que le dé el cargador,
 * y las variables del DOL son símbolos relativos a él (dolsyms.ld con PROVIDE(n = __gmem_ram + off), tools/gen_guest.py
 * --base-variable). Una dirección de consola ya NO es un puntero del host:
 *   DP(T, v)  = __gmem_ram + (v & 0x01FFFFFF) tras el aserto de ventana (el alias sin caché 0xC0000000 cae en la misma MEM1);
 *   GADDR(p)  = 0x80000000 + (p - __gmem_ram), con aserto de que p está dentro de __gmem_ram (caza los punteros del host que el
 *               juego guardaría en su RAM: en identidad pasaban si caían por debajo de 4 GB);
 *   GP_RAW/GA_RAW: sin aserto y en aritmética de 32 bits: una BIYECCIÓN exacta, GA_RAW(GP_RAW(v)) == v para todo u32 (el -1
 *               de FTSK, enteros y FLOATS guardados en un puntero: HSD_ByteCodeEval apila floats con GP_RAW). Por eso GP_RAW no
 *               pliega el alias 0xC0000000 (07/11/26 12:47: plegarlo rompía los floats negativos 0xC0xxxxxx de la pila del bytecode, visto en
 *               el lockstep de vscom, frame 600); el alias solo lo pliegan DP y gmem_host, que reciben direcciones de verdad.
 *               Los valores < 0x10000 (NULL + desplazamiento) van y vuelven tal cual, como en identidad.
 * 0 ↔ NULL en los cuatro. GMEM_HOST_BASE = puntero del host de la dirección física 0 (0x80000000). */
extern unsigned char __gmem_ram[];
#define GMEM_RAM_SIZE  (GMEM_WINDOW_END - GMEM_BASE)
#define GMEM_ADDR_MASK 0x01FFFFFFu
#define GMEM_HOST_BASE ((unsigned char*)__gmem_ram)

/* RKO (07/11/26 17:16) — T7.12b (A): la VENTANA DE PILAS de consola [0x81800000, 0x82000000) (las pilas de las corrutinas del SO del port,
 * coro.c) no está en __gmem_ram sino en el bloque gmem_pilas (8 MiB, alineado a 4 KiB; port/src/guestmem.c). En la Vita es la
 * parte baja de la pila REAL del hilo del juego: su kernel comprueba el SP contra la pila registrada del hilo también en entradas
 * asíncronas (expulsión, cambio perezoso de VFP), no solo en llamadas al sistema, y mataba la aplicación con el SP en una corrutina
 * de __gmem_ram (stop reason 0x10006 en padr_hook). En Linux sale del montón, para que el lockstep valide la traducción.
 * Las últimas 8 MiB de __gmem_ram quedan sin usar (los símbolos del DOL de gen/dolsyms.S y el tamaño no cambian). */
extern unsigned char* gmem_pilas;
#define GMEM_PILAS_OFF  0x01800000u /* GMEM_STACK_BASE - GMEM_BASE */
#define GMEM_PILAS_SIZE 0x00800000u

static inline void* gmem_dp(gmem_u32 v, const char* file, int line) {
    gmem_u32 o;
    if (v == 0) return (void*)0;
    if (!GMEM_IN_WINDOW(v)) gmem_fault(v, file, line);
    o = v & GMEM_ADDR_MASK;
    if (o >= GMEM_PILAS_OFF) return gmem_pilas + (o - GMEM_PILAS_OFF); /* el alias 0xC0000000 solo cubre MEM1 */
    return __gmem_ram + o;
}
static inline gmem_u32 gmem_ga(const void* p, const char* file, int line) {
    uintptr_t o = (uintptr_t)p - (uintptr_t)__gmem_ram;
    if (p == (const void*)0) return 0;
    if (o < GMEM_PILAS_OFF) return GMEM_BASE + (gmem_u32)o;
    o = (uintptr_t)p - (uintptr_t)gmem_pilas;
    if (o < GMEM_PILAS_SIZE) return GMEM_BASE + GMEM_PILAS_OFF + (gmem_u32)o;
    gmem_fault((uint64_t)(uintptr_t)p, file, line);
}
/* En uintptr_t (puede salir del array).
 * RKO (07/11/26 14:13) — T7.12b (A): los valores BAJOS (< 0x10000, la página nula de la consola) van y vuelven tal cual, como en
 * identidad: el código descompilado hace «NULL + desplazamiento» (fn_80087B40(NULL) = 0x44, guardado con GA_RAW en
 * modeldyn.c) y la consola guarda 0x44; con la resta de la base salía otro número (hash del montón distinto en 16 de los 75
 * escenarios). Para seguir siendo biyección, los v cuya imagen caería en [0, 0x10000) (solo en hosts de 32 bits: los v
 * desde 0x80000000 - __gmem_ram) toman la imagen que tendrían los valores bajos, y al revés. NULL ↔ 0 es el caso k = 0.
 * RKO (07/11/26 17:16) — T7.12b (A): la ventana de pilas va a gmem_pilas; el v cuya imagen «modular» (__gmem_ram + v - 0x80000000) caería
 * dentro de gmem_pilas toma la imagen que la ventana de pilas deja libre (__gmem_ram + 0x1800000…), y al revés: sigue siendo
 * biyección (GA_RAW deshace en el orden inverso). */
#define GMEM_RAW_BAJA 0x10000u
static inline void* gmem_raw_host(gmem_u32 v) {
    uintptr_t p;
    gmem_u32 o;
    if (v < GMEM_RAW_BAJA) return (void*)(uintptr_t)v;
    o = v - GMEM_BASE;
    if (o - GMEM_PILAS_OFF < GMEM_PILAS_SIZE) return gmem_pilas + (o - GMEM_PILAS_OFF);
    p = (uintptr_t)__gmem_ram + (uintptr_t)o;
#if UINTPTR_MAX == 0xFFFFFFFFu
    if (p < GMEM_RAW_BAJA) p = (uintptr_t)__gmem_ram + (uintptr_t)(gmem_u32)((gmem_u32)p - GMEM_BASE);
#endif
    if (p - (uintptr_t)gmem_pilas < GMEM_PILAS_SIZE) p = (uintptr_t)__gmem_ram + GMEM_PILAS_OFF + (p - (uintptr_t)gmem_pilas);
    return (void*)p;
}
static inline gmem_u32 gmem_raw_guest(const void* p) {
    uintptr_t q = (uintptr_t)p;
    gmem_u32 g;
    if (q < GMEM_RAW_BAJA) return (gmem_u32)q;
    if (q - (uintptr_t)gmem_pilas < GMEM_PILAS_SIZE) return GMEM_BASE + GMEM_PILAS_OFF + (gmem_u32)(q - (uintptr_t)gmem_pilas);
    if (q - ((uintptr_t)__gmem_ram + GMEM_PILAS_OFF) < GMEM_PILAS_SIZE)
        q = (uintptr_t)gmem_pilas + (q - ((uintptr_t)__gmem_ram + GMEM_PILAS_OFF));
    g = (gmem_u32)(q - (uintptr_t)__gmem_ram) + GMEM_BASE;
#if UINTPTR_MAX == 0xFFFFFFFFu
    if (g < GMEM_RAW_BAJA) return g - (gmem_u32)(uintptr_t)__gmem_ram + GMEM_BASE;
#endif
    return g;
}
/* 1 si el puntero del host apunta dentro de la RAM de consola (para el código que distingue punteros de consola de locales del host) */
static inline int gmem_es_ram(const void* p) {
    return (uintptr_t)p - (uintptr_t)__gmem_ram < GMEM_PILAS_OFF || (uintptr_t)p - (uintptr_t)gmem_pilas < GMEM_PILAS_SIZE;
}

/* RKO (07/11/26 12:32) — T7.12b (A): GADDR y GA_RAW también se aplican a ENTEROS en el código del juego (campos DISC_PTR, que son u32:
 * GA_RAW(e->mot) == GA_RAW(res) en obj.c, seq_main.c, tcgseq_req.c…); en identidad da igual, aquí no: un entero ya es la
 * dirección de consola y no se le resta la base. __builtin_classify_type (5 = puntero, también arrays y funciones, que decaen)
 * elige la rama en compilación; el (uintptr_t) intermedio evita el aviso de la rama descartada. */
#define GMEM_ES_PUNTERO(x) (__builtin_classify_type(x) == 5)
#define DP(T, v)       ((T*)gmem_dp((gmem_u32)(v), __FILE__, __LINE__))
#define GADDR(p)       __builtin_choose_expr(GMEM_ES_PUNTERO(p), gmem_ga((const void*)(uintptr_t)(p), __FILE__, __LINE__), \
                                             gmem_check((uint64_t)(uintptr_t)(p), __FILE__, __LINE__))
#define DP_SET(lhs, p) ((lhs) = GADDR(p))
#define GP_RAW(T, v)   ((T*)gmem_raw_host((gmem_u32)(v)))
#define GA_RAW(p)      __builtin_choose_expr(GMEM_ES_PUNTERO(p), gmem_raw_guest((const void*)(uintptr_t)(p)), (gmem_u32)(uintptr_t)(p))
#else
/* Identidad (ADR 003): la dirección de consola ES el puntero del host. */
#define GMEM_HOST_BASE ((unsigned char*)(uintptr_t)GMEM_BASE)
static inline int gmem_es_ram(const void* p) {
    uintptr_t a = (uintptr_t)p;
    return a <= 0xFFFFFFFFu && GMEM_IN_WINDOW(a);
}
/* NULL (0) se permite en ambos sentidos, como en la consola. */
#define DP(T, v)       ((T*)(uintptr_t)gmem_check((gmem_u32)(v), __FILE__, __LINE__))
#define GADDR(p)       gmem_check((uint64_t)(uintptr_t)(p), __FILE__, __LINE__)
#define DP_SET(lhs, p) ((lhs) = GADDR(p))
/* RKO (26/09/26 19:46) — T5.5: sin aserto, para valores que el juego mete en un puntero sin ser direcciones
 * (p. ej. el -1 de "aún no cargado" de FTSK). */
#define GP_RAW(T, v)   ((T*)(uintptr_t)(gmem_u32)(v))
#define GA_RAW(p)      ((gmem_u32)(uintptr_t)(p))
#endif
/* RKO (26/09/26 21:49) — T5.14: guardar en un DISC_PTR un valor que puede no ser dirección (punteros a función GFN) */
#define DP_SET_RAW(lhs, p) ((lhs) = GA_RAW(p))

/* SG4JDA frente a G4NJDA se decide al cargar el DOL del usuario (port/src/dolload.c, T4.2). */
extern int gmem_scon4;
#define SCON4() (gmem_scon4)
#endif

/* RKO (26/09/26 20:05) — T5.5: global del DOL que es un PUNTERO. En MWCC va desnuda (T* nombre): envuelta en un
 * struct como gs32, MWCC direcciona distinto base[i].campo (add+stw d(r) frente a addi+stwx; visto en slib_pack).
 * Tampoco vale DP(T, nombre) en MWCC: la conversión (T*)(T*) ya cambia el direccionamiento. Por eso:
 *   extern GPTR(FpkPack) lbl_8027700C;
 *   FpkPack* p = GVP(FpkPack, lbl_8027700C);   (leer: en MWCC es la variable tal cual)
 *   DP_SET(GV(lbl_8027700C), p);               (escribir)
 * Igual con un campo DISC_PTR(T) que se indexa: DPP(T, h->entries)[i] (sin conversión en MWCC). */
#if GMEM_TARGET_DOL
#define GPTR(T)        T*
#define GV(name)       (name)
#define GVP(T, name)   (name)
#define DPP(T, field)  (field)
#else
#define GPTR(T)        struct DISC_STRUCT { gmem_u32 v; }
#define GV(name)       ((name).v)
#define GVP(T, name)   DP(T, (name).v)
#define DPP(T, field)  DP(T, field)
#endif

/* RKO (26/09/26 21:16) — T5.11: puntero a función guardado en RAM de consola (tablas de callbacks). En el DOL es la
 * dirección de la función; en el port, gfn_guest_of (la del DOL si existe; si no, una sintética 0xFFF0xxxx). */
#if GMEM_TARGET_DOL
#define GFN(f) ((void*)(f))
#else
extern uint32_t gfn_guest_of(void* host);
#define GFN(f) gfn_guest_of((void*)(f))
#endif
/* RKO (27/09/26 11:00) — T5.24: lo mismo como u32 (métodos de clases de HSD guardados en campos gmem_u32) */
#if GMEM_TARGET_DOL
#define GFNU(f) ((u32)(f))
#else
#define GFNU(f) GFN(f)
#endif
/* RKO (26/09/26 21:37) — T5.13: lo mismo como void* (parámetros de funciones del DOL que reciben un puntero a función) */
#define GFNP(f) GP_RAW(void, GFN(f))
/* RKO (26/09/26 21:49) — T5.14: llamar a un puntero a función guardado en RAM de consola (callbacks, clases de HSD).
 * En el port se traduce con gfn_host_of (función portada o su stub UNIMPL). */
#if GMEM_TARGET_DOL
#define GFNCALL(T, v) ((T)(v))
#else
extern void* gfn_host_of(uint32_t guest);
#define GFNCALL(T, v) ((T)gfn_host_of((uint32_t)(v)))
#endif

/* RKO (27/09/26 04:10) — T5.3: el "crash" intencionado del juego (*(int*)1 = 0, a modo de aserto). En el DOL genera la
 * misma escritura (li r0,0; stw r0,1(r0)); en el port aborta con archivo y línea. */
#if GMEM_TARGET_DOL
#define GUEST_CRASH() (*(volatile s32*)1 = 0)
#else
#define GUEST_CRASH() gmem_fault(1, __FILE__, __LINE__)
#endif

/* RKO (27/09/26 01:20) — T5.1: variables GLOBALES del DOL vistas desde el código de juego. Viven en RAM de consola
 * (big-endian) y scalar_storage_order solo se aplica a structs, así que cada global escalar se declara como un struct
 * de un solo campo: `extern gs32 lbl_80276FF8;  lbl_80276FF8.v++;`. En MWCC el código generado es el mismo que con la
 * variable desnuda (comprobado en game/slib_file.c: TU al 100 % y DOL OK). */
typedef struct DISC_STRUCT gs8 { s8 v; } gs8;
typedef struct DISC_STRUCT gu8 { u8 v; } gu8;
typedef struct DISC_STRUCT gs16 { s16 v; } gs16;
typedef struct DISC_STRUCT gu16 { u16 v; } gu16;
typedef struct DISC_STRUCT gs32 { s32 v; } gs32;
typedef struct DISC_STRUCT gu32 { u32 v; } gu32;
typedef struct DISC_STRUCT gf32 { f32 v; } gf32;
typedef struct DISC_STRUCT gf64 { f64 v; } gf64;

#endif /* GUEST_GMEM_H */
