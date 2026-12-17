/* RKO (30/09/26 21:13) — T5.44b: intérprete Gekko (PowerPC 750CL, 32 bits, big-endian) para la validación diferencial
 * asm ↔ C (tools/ppcdiff, contrato en ppc_interp.h). Lee las instrucciones de la memoria de consola del port (mapeada en
 * identidad: dirección de consola = puntero del host) y ejecuta sobre la misma memoria que el C del port.
 *
 * Decisiones de semántica (ver también el informe de T5.44b):
 *  - divw: /0 y 0x80000000 / -1 no atrapan; resultado como Dolphin: -1 si el dividendo es negativo, si no 0 (OV si OE).
 *    divwu /0 → 0.
 *  - Coma flotante: la de guest/ppcfp.h (la misma que usa el C del port): PPC_FRSP para redondear a simple,
 *    PPC_FMULS/FMADDS/… (Force25Bit + un solo redondeo), PPC_FRES/FRSQRTE (tablas de Gekko), PPC_FSEL, PPC_FCTIWZ.
 *    NaN como PPC: primer operando NaN silenciado; NaN generado = 0x7FF8000000000000 (x86 daría 0xFFF8…).
 *  - FPSCR: se guarda en cpu->fpscr; el bit NI ES el modo NI del port (PPC_GET_NI/PPC_SET_NI de ppcfp.h; desde T7.1,
 *    RKO 22/10/26 16:01, la variable gos_fp_ni de gos.c, que PPC_SET_NI cambia junto con el FTZ del host; antes, el FTZ
 *    de MXCSR): mffs lo lee de ahí y mtfsf/mtfsfi/mtfsb0/mtfsb1 lo escriben ahí, así que el asm interpretado y el C del
 *    port ven el mismo NI. No se emulan los bits de excepción ni FPRF (solo FPCC de fcmp*).
 *    Siempre se redondea al más cercano salvo fctiw, que respeta RN.
 *  - fctiw/fctiwz: entero en los 32 bits bajos; altos 0xFFF80000, o 0xFFF80001 si el resultado es 0 y el operando es
 *    negativo (-0.5 → 0): peculiaridad medida en hardware por Dolphin.
 *  - lfs / psq_l (float): conversión single → double exacta bit a bit (ConvertToDouble de Dolphin: conserva NaN
 *    señalizadores y subnormales). En lfs, ps1 = ps0 (como Gekko).
 *  - stfs / psq_st (float): si el double es representable en simple (lo normal: sale de lfs o de una operación simple)
 *    se convierte bit a bit (ConvertToSingle de Dolphin: una copia lfs→stfs es exacta, también con subnormales y NaN);
 *    si no lo es, se redondea al más cercano con (float), como hace el C del port. Con -DPPC_STFS_TRUNCATE se trunca
 *    como el hardware (ConvertToSingle de Dolphin).
 *  - Simples (opcode 59, frsp, fres): ps1 = ps0. Dobles, fsel, frsqrte, fmr/fneg/fabs/fnabs, fctiw*, lfd, mffs: solo ps0.
 *  - Formas con punto de coma flotante (CR1) → PPC_UNSUPPORTED (MWCC no las genera).
 *  - mftb: cpu->steps (determinista y creciente). mfmsr/mtmsr: MSR ficticio por hilo (inicial 0xB032: EE FP ME IR DR RI).
 *  - mfspr de SPR desconocido → 0; mtspr desconocido → se ignora. tw/twi atrapan solo si se cumple TO; sc siempre.
 *  - max_steps = 0: sin límite.
 * RKO (22/10/26 10:48) — T5.73: PPC_CALL_ABORT (el gancho termina la ejecución con ppc_call_abort_res: el fallo de una
 * llamada que el gancho ha ejecutado aparte, con su propio ppc_run) y el límite de pasos medido con cpu->steps desde la
 * entrada (igual que antes, salvo que ahora cuenta también los pasos de esas ejecuciones anidadas). */
#include "ppc_interp.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "guest/gmem.h"
#include "guest/ppcfp.h"
#include "guestmem.h"

#define SHADOW_MAX 4096 /* profundidad máxima de llamadas seguidas (FOLLOW con tail = 0) */

#define XER_SO   0x80000000u
#define XER_OV   0x40000000u
#define XER_CA   0x20000000u
#define FPSCR_NI 0x00000004u
#define DSIGN    0x8000000000000000ull

static _Thread_local uint32_t s_msr = 0x0000B032u;

/* ---- memoria de consola (big-endian) ---- */
static inline int win(uint32_t a, uint32_t n) { return GMEM_IN_WINDOW(a) && GMEM_IN_WINDOW(a + n - 1); }
/* RKO (02/10/26 19:01) — T5.48: FIFO de escritura de GX (0xCC008000, «write gather pipe»). En el port GX no dibuja: las
 * escrituras del asm se aceptan y se descartan (el C del port usa shims nulos), así se pueden comparar las funciones
 * que además de alimentar el FIFO actualizan estado en memoria. Las lecturas siguen fallando. */
#define GX_FIFO 0xCC008000u
/* RKO (22/10/26 12:32) — T5.73: sin desbordar (a + n con a = 0xFFFFFFFF daba 3 y una escritura en 0xFFFFFFFD-0xFFFFFFFF pasaba por la
 * FIFO: el asm no fallaba donde el C sí; lo destapó SEQ_CmdF/0x09 con [reg + imm32] = -1) */
static inline int gxfifo(uint32_t a, uint32_t n) { return a >= GX_FIFO && a <= GX_FIFO + 8 - n; }
/* RKO (09/10/26 20:13) — T5.57: si hay gancho (ppcdiff --fifo), cada escritura en la FIFO se le entrega por orden (el
 * registro de la copia privada de psdisp de T5.55, sin escribir en MEM1) */
void (*ppc_fifo_hook)(uint32_t v, uint32_t n);
/* RKO (24/10/26 17:39) — T7.9 (P3): registros de hardware (MMIO) 0xCC000000-0xCC00FFFF fuera de la FIFO (CP en 0xCC000000, PE en
 * 0xCC001000, PI en 0xCC003000…). Con ppc_mmio_modo = 0 (por defecto) nada cambia: fuera de la ventana, PPC_FAULT. Con 1
 * (ppcdiff --mmio descartar|registrar) se aceptan las lecturas y escrituras de 1, 2, 4 y 8 B: lo escrito se guarda en
 * ppc_mmio_mem (BE) y se relee (los GXPoke* del SDK leen el registro del PE antes de escribirlo; arranca a 0 y el arnés lo
 * pone a 0 en cada caso) y, si hay gancho, se le entrega cada escritura por orden (dirección, valor y n; una de 8 B son dos
 * de 4, la palabra alta primero). Más de 8 B (dcbz, lmw/stmw, psq) siguen fallando. Es la copia privada de T7.8
 * (build/t78/p1/tools_mmio), que aceptaba y descartaba las escrituras, hecha opción. */
int ppc_mmio_modo;
void (*ppc_mmio_hook)(uint32_t a, uint32_t v, uint32_t n);
uint8_t ppc_mmio_mem[0x10000];
static inline int mmio(uint32_t a, uint32_t n) {
    return ppc_mmio_modo && n <= 8 && a >= 0xCC000000u && a <= 0xCC010000u - n && !gxfifo(a, n);
}
static inline uint32_t mmio_ld(uint32_t a, uint32_t n) {
    uint32_t v = 0, o = a & 0xFFFFu;
    for (uint32_t k = 0; k < n; k++) v = (v << 8) | ppc_mmio_mem[o + k];
    return v;
}
static inline void mmio_st(uint32_t a, uint32_t v, uint32_t n) {
    uint32_t o = a & 0xFFFFu;
    for (uint32_t k = 0; k < n; k++) ppc_mmio_mem[o + k] = (uint8_t)(v >> (8 * (n - 1 - k)));
    if (ppc_mmio_hook) ppc_mmio_hook(a, v, n);
}
/* RKO (22/10/26 10:48) — T5.73: resultado que devuelve ppc_run cuando el gancho responde PPC_CALL_ABORT (ppc_interp.h) */
PpcResult ppc_call_abort_res;
static inline uint8_t ld8(uint32_t a) {
    if (mmio(a, 1)) return (uint8_t)mmio_ld(a, 1); /* T7.9 (P3): --mmio */
    return *(const uint8_t*)gmem_host(a);
}
static inline uint16_t ld16(uint32_t a) {
    uint16_t v;
    if (mmio(a, 2)) return (uint16_t)mmio_ld(a, 2);
    memcpy(&v, gmem_host(a), 2);
    return __builtin_bswap16(v);
}
static inline uint32_t ld32(uint32_t a) {
    uint32_t v;
    if (mmio(a, 4)) return mmio_ld(a, 4);
    memcpy(&v, gmem_host(a), 4);
    return __builtin_bswap32(v);
}
static inline uint64_t ld64(uint32_t a) {
    uint64_t v;
    if (mmio(a, 8)) return ((uint64_t)mmio_ld(a, 4) << 32) | mmio_ld(a + 4, 4);
    memcpy(&v, gmem_host(a), 8);
    return __builtin_bswap64(v);
}
static inline void st8(uint32_t a, uint8_t v) {
    if (gxfifo(a, 1)) {
        if (ppc_fifo_hook) ppc_fifo_hook(v, 1);
        return;
    }
    if (mmio(a, 1)) { /* T7.9 (P3): --mmio */
        mmio_st(a, v, 1);
        return;
    }
    *(uint8_t*)gmem_host(a) = v;
}
static inline void st16(uint32_t a, uint16_t v) {
    if (gxfifo(a, 2)) {
        if (ppc_fifo_hook) ppc_fifo_hook(v, 2);
        return;
    }
    if (mmio(a, 2)) { /* T7.9 (P3): --mmio */
        mmio_st(a, v, 2);
        return;
    }
    v = __builtin_bswap16(v);
    memcpy(gmem_host(a), &v, 2);
}
static inline void st32(uint32_t a, uint32_t v) {
    if (gxfifo(a, 4)) {
        if (ppc_fifo_hook) ppc_fifo_hook(v, 4);
        return;
    }
    if (mmio(a, 4)) { /* T7.9 (P3): --mmio */
        mmio_st(a, v, 4);
        return;
    }
    v = __builtin_bswap32(v);
    memcpy(gmem_host(a), &v, 4);
}
static inline void st64(uint32_t a, uint64_t v) {
    if (gxfifo(a, 8)) {
        if (ppc_fifo_hook) {
            ppc_fifo_hook((uint32_t)(v >> 32), 4);
            ppc_fifo_hook((uint32_t)v, 4);
        }
        return;
    }
    if (mmio(a, 8)) { /* T7.9 (P3): --mmio; dos de 4 B, la palabra alta primero (como en la FIFO) */
        mmio_st(a, (uint32_t)(v >> 32), 4);
        mmio_st(a + 4, (uint32_t)v, 4);
        return;
    }
    v = __builtin_bswap64(v);
    memcpy(gmem_host(a), &v, 8);
}

/* ---- enteros ---- */
static inline uint32_t rotl(uint32_t x, uint32_t n) { return (x << n) | (x >> ((32 - n) & 31)); }
static inline uint32_t rmask(uint32_t mb, uint32_t me) {
    uint32_t a = 0xFFFFFFFFu >> mb, b = 0xFFFFFFFFu << (31 - me);
    return mb <= me ? (a & b) : (a | b);
}
static inline void setcrf(PpcCpu* c, uint32_t f, uint32_t v) {
    uint32_t sh = 28 - 4 * f;
    c->cr = (c->cr & ~(0xFu << sh)) | ((v & 0xFu) << sh);
}
static inline void cr0(PpcCpu* c, uint32_t v) {
    uint32_t f = (int32_t)v < 0 ? 8 : (int32_t)v > 0 ? 4 : 2;
    c->cr = (c->cr & 0x0FFFFFFFu) | ((f | (c->xer >> 31)) << 28);
}
static inline uint32_t cmpf(PpcCpu* c, int lt, int gt) { return (lt ? 8u : gt ? 4u : 2u) | (c->xer >> 31); }
static inline void set_ca(PpcCpu* c, int ca) { c->xer = ca ? (c->xer | XER_CA) : (c->xer & ~XER_CA); }
static inline void set_ov(PpcCpu* c, int ov) { c->xer = ov ? (c->xer | XER_OV | XER_SO) : (c->xer & ~XER_OV); }
static inline uint32_t get_ca(const PpcCpu* c) { return (c->xer >> 29) & 1; }
/* a + b + cin con CA (setca) y OV (oe) */
static inline uint32_t add3(PpcCpu* c, uint32_t a, uint32_t b, uint32_t cin, int setca, int oe) {
    uint64_t s = (uint64_t)a + b + cin;
    uint32_t r = (uint32_t)s;
    if (setca) set_ca(c, (int)(s >> 32));
    if (oe) set_ov(c, (int)(((a ^ r) & (b ^ r)) >> 31));
    return r;
}
static inline int trap_cond(uint32_t to, uint32_t a, uint32_t b) {
    int32_t sa = (int32_t)a, sb = (int32_t)b;
    return ((to & 16) && sa < sb) || ((to & 8) && sa > sb) || ((to & 4) && a == b) || ((to & 2) && a < b) ||
           ((to & 1) && a > b);
}
static inline int crbit(const PpcCpu* c, uint32_t i) { return (int)((c->cr >> (31 - i)) & 1); }
static inline void set_crbit(PpcCpu* c, uint32_t i, int v) {
    uint32_t m = 0x80000000u >> i;
    c->cr = v ? (c->cr | m) : (c->cr & ~m);
}
/* condición de bc/bclr/bcctr (decrementa CTR si BO lo pide y ctr_ok) */
static inline int bo_ok(PpcCpu* c, uint32_t bo, uint32_t bi, int use_ctr) {
    int ctr_ok = 1;
    if (use_ctr && !(bo & 4)) {
        c->ctr--;
        ctr_ok = (c->ctr != 0) ^ (int)((bo >> 1) & 1);
    }
    int cond_ok = (bo & 16) || crbit(c, bi) == (int)((bo >> 3) & 1);
    return ctr_ok && cond_ok;
}

/* ---- coma flotante ---- */
/* ConvertToDouble de Dolphin: single → double exacto (NaN señalizadores y subnormales incluidos) */
static inline uint64_t sgl2dbl(uint32_t v) {
    uint64_t x = v, exp = (x >> 23) & 0xFF, frac = x & 0x007FFFFFu;
    if (exp > 0 && exp < 255) {
        uint64_t y = !(exp >> 7), z = y << 61 | y << 60 | y << 59;
        return ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29);
    }
    if (exp == 0 && frac != 0) {
        exp = 1023 - 126;
        do {
            frac <<= 1;
            exp -= 1;
        } while (!(frac & 0x00800000u));
        return ((x & 0x80000000u) << 32) | (exp << 52) | ((frac & 0x007FFFFFu) << 29);
    }
    uint64_t y = exp >> 7, z = y << 61 | y << 60 | y << 59; /* cero, infinito o NaN */
    return ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29);
}
/* ConvertToSingle de Dolphin: double → single por selección de bits (sin redondeo) */
static inline uint32_t dbl2sgl(uint64_t x) {
    uint32_t exp = (uint32_t)(x >> 52) & 0x7FF;
    if (exp > 896 || (x & ~DSIGN) == 0) return (uint32_t)(((x >> 32) & 0xC0000000u) | ((x >> 29) & 0x3FFFFFFFu));
    if (exp >= 874) {
        uint32_t t = (uint32_t)(0x80000000u | ((x & PPCFP_FRAC) >> 21));
        t >>= 905 - exp;
        return t | ((uint32_t)(x >> 32) & 0x80000000u);
    }
    return (uint32_t)(((x >> 32) & 0xC0000000u) | ((x >> 29) & 0x3FFFFFFFu));
}
/* stfs / psq_st (float): exacto si es representable en simple; si no, redondeo al más cercano como el C del port */
static inline uint32_t stfs_bits(uint64_t x) {
    uint32_t s = dbl2sgl(x);
    if (sgl2dbl(s) == x) return s;
#ifdef PPC_STFS_TRUNCATE
    return s;
#else
    float f = (float)ppcfp_dbl(x);
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
#endif
}
/* NaN a la PPC para a op b */
static inline double fnan2(double r, double a, double b) {
    if (!isnan(r)) return r;
    return isnan(a) ? ppcfp_quiet(a) : isnan(b) ? ppcfp_quiet(b) : ppcfp_dbl(PPCFP_NAN);
}
static inline double rsgl(double d) { return (double)PPC_FRSP(d); }
static inline double fneg_nn(double r) { return isnan(r) ? r : -r; } /* fnmadd/fnmsub: el NaN no cambia de signo */
static inline double dflip(double d, int op) {                       /* 0 neg, 1 abs, 2 nabs */
    uint64_t u = ppcfp_bits(d);
    u = op == 0 ? (u ^ DSIGN) : op == 1 ? (u & ~DSIGN) : (u | DSIGN);
    return ppcfp_dbl(u);
}
static inline uint32_t fcmp(double a, double b) { return isnan(a) || isnan(b) ? 1u : a < b ? 8u : a > b ? 4u : 2u; }
static inline void set_ps(PpcCpu* c, uint32_t d, double v0, double v1) {
    c->f[d].d = v0;
    c->ps1[d] = v1;
}
static inline uint32_t fpscr_get(const PpcCpu* c) { return (c->fpscr & ~FPSCR_NI) | (PPC_GET_NI() ? FPSCR_NI : 0); }
static inline void fpscr_set(PpcCpu* c, uint32_t v) {
    c->fpscr = v;
    int ni = (v & FPSCR_NI) != 0;
    if (ni != PPC_GET_NI()) PPC_SET_NI(ni);
}
/* fctiw (rn = modo de redondeo de FPSCR) y fctiwz (rn = 1) */
static inline uint64_t fcti(double b, uint32_t rn) {
    uint32_t v;
    if (rn == 1) {
        v = (uint32_t)PPC_FCTIWZ(b);
    } else if (isnan(b)) {
        v = 0x80000000u;
    } else if (b > 2147483647.0) {
        v = 0x7FFFFFFFu;
    } else if (b < -2147483648.0) {
        v = 0x80000000u;
    } else {
        double t = rn == 0 ? nearbyint(b) : rn == 2 ? ceil(b) : floor(b);
        v = (uint32_t)(int32_t)t;
    }
    uint64_t r = 0xFFF8000000000000ull | v;
    if (v == 0 && signbit(b)) r |= 0x100000000ull;
    return r;
}

/* ---- paired singles: carga/almacenamiento cuantizado (GQR) ---- */
static inline int gqr_size(uint32_t type) {
    return type == 0 ? 4 : (type == 4 || type == 6) ? 1 : (type == 5 || type == 7) ? 2 : 0;
}
static inline int gqr_scale(uint32_t s) { return s >= 32 ? (int)s - 64 : (int)s; } /* 6 bits con signo */
/* 0 = bien; 1 = fuera de la ventana (*fa, *fn); 2 = tipo de GQR reservado */
static int psq_load(PpcCpu* c, uint32_t fd, uint32_t ea, int w, int i, uint32_t* fa, uint32_t* fn) {
    uint32_t g = c->gqr[i], type = (g >> 16) & 7;
    int sz = gqr_size(type);
    if (!sz) return 2;
    uint32_t n = (uint32_t)(w ? sz : 2 * sz);
    if (!win(ea, n)) {
        *fa = ea;
        *fn = n;
        return 1;
    }
    float deq = ldexpf(1.0f, -gqr_scale((g >> 24) & 0x3F));
    double v[2] = {0.0, 1.0};
    for (int k = 0; k < (w ? 1 : 2); k++) {
        uint32_t a = ea + (uint32_t)(k * sz);
        float x;
        switch (type) {
        case 0: v[k] = ppcfp_dbl(sgl2dbl(ld32(a))); continue;
        case 4: x = (float)ld8(a); break;
        case 5: x = (float)ld16(a); break;
        case 6: x = (float)(int8_t)ld8(a); break;
        default: x = (float)(int16_t)ld16(a); break;
        }
        v[k] = (double)(x * deq);
    }
    set_ps(c, fd, v[0], v[1]);
    return 0;
}
static int psq_store(PpcCpu* c, uint32_t fs, uint32_t ea, int w, int i, uint32_t* fa, uint32_t* fn) {
    uint32_t g = c->gqr[i], type = g & 7;
    int sz = gqr_size(type);
    if (!sz) return 2;
    uint32_t n = (uint32_t)(w ? sz : 2 * sz);
    if (!win(ea, n) && !gxfifo(ea, n)) {
        *fa = ea;
        *fn = n;
        return 1;
    }
    float q = ldexpf(1.0f, gqr_scale((g >> 8) & 0x3F));
    for (int k = 0; k < (w ? 1 : 2); k++) {
        uint32_t a = ea + (uint32_t)(k * sz);
        double v = k ? c->ps1[fs] : c->f[fs].d;
        if (type == 0) {
            st32(a, stfs_bits(ppcfp_bits(v)));
            continue;
        }
        float x = (float)v * q;
        float lo = type == 4 || type == 5 ? 0.0f : type == 6 ? -128.0f : -32768.0f;
        float hi = type == 4 ? 255.0f : type == 5 ? 65535.0f : type == 6 ? 127.0f : 32767.0f;
        int32_t iv = isnan(x) ? 0 : x < lo ? (int32_t)lo : x > hi ? (int32_t)hi : (int32_t)x;
        if (sz == 1)
            st8(a, (uint8_t)iv);
        else
            st16(a, (uint16_t)iv);
    }
    return 0;
}

/* ---- campos de la instrucción ---- */
#define RD    ((insn >> 21) & 31)
#define RA    ((insn >> 16) & 31)
#define RB    ((insn >> 11) & 31)
#define RC    ((insn >> 6) & 31)
#define CRFD  ((insn >> 23) & 7)
#define CRFS  ((insn >> 18) & 7)
#define SIMM  ((int32_t)(int16_t)(insn & 0xFFFFu))
#define UIMM  (insn & 0xFFFFu)
#define RCBIT (insn & 1u)
#define OEBIT ((insn >> 10) & 1u)
#define R     (c->r)
#define RA0   (RA ? R[RA] : 0u)
#define FR(i) (c->f[i].d)

PpcResult ppc_run(PpcCpu* c, PpcCallHook hook, void* user, uint64_t max_steps) {
    PpcResult res;
    memset(&res, 0, sizeof res);
    uint32_t shadow[SHADOW_MAX];
    int sp = 0;
    const uint64_t steps0 = c->steps;   /* T5.73: el límite cuenta c->steps (también lo que avanza una ejecución anidada) */
    uint32_t pc = 0, insn = 0, fa = 0, fn = 0, ea;
    int fw = 0;
    const char* why = NULL;

/* memoria: comprobación de ventana (n bytes); w = 1 escritura */
#define CHK(e, n, w)          \
    do {                      \
        if (!win((e), (n)) && !((w) && gxfifo((e), (n))) && !mmio((e), (n))) { \
            fa = (e);         \
            fn = (n);         \
            fw = (w);         \
            goto fault;       \
        }                     \
    } while (0)
#define UNSUP(s)    \
    do {            \
        why = (s);  \
        goto unsup; \
    } while (0)
/* llamada (LK = 1): gancho con tail = 0; FOLLOW apila la vuelta en la pila sombra */
#define DO_CALL(t)                                                        \
    do {                                                                  \
        uint32_t t_ = (t);                                                \
        c->pc = pc;                                                       \
        int h_ = hook ? hook(c, t_, 0, user) : PPC_CALL_FOLLOW;          \
        if (h_ == PPC_CALL_ABORT) {                                       \
            c->pc = pc;                                                   \
            return ppc_call_abort_res;                                    \
        }                                                                 \
        if (h_ == PPC_CALL_HANDLED) {                                     \
            npc = c->lr & ~3u;                                            \
        } else {                                                          \
            if (sp >= SHADOW_MAX) UNSUP("pila sombra llena (recursión)"); \
            shadow[sp++] = pc + 4;                                        \
            c->depth++;                                                   \
            npc = t_;                                                     \
        }                                                                 \
    } while (0)
/* vuelta (blr): si el destino es la cima de la pila sombra, se saca */
#define DO_RET(t)                                  \
    do {                                           \
        npc = (t);                                 \
        if (sp > 0 && shadow[sp - 1] == npc) {     \
            sp--;                                  \
            c->depth--;                            \
        }                                          \
    } while (0)
/* posible salto de cola (b incondicional, bctr): gancho con tail = 1; HANDLED = volver al llamador */
#define DO_TAIL(t)                                              \
    do {                                                        \
        uint32_t t_ = (t);                                      \
        c->pc = pc;                                             \
        int h_ = hook ? hook(c, t_, 1, user) : PPC_CALL_FOLLOW; \
        if (h_ == PPC_CALL_ABORT) {                             \
            c->pc = pc;                                         \
            return ppc_call_abort_res;                          \
        }                                                       \
        if (h_ == PPC_CALL_HANDLED) {                           \
            DO_RET(c->lr & ~3u);                                \
        } else {                                                \
            npc = t_;                                           \
        }                                                       \
    } while (0)

    for (;;) {
        pc = c->pc;
        if (pc == PPC_RET_MAGIC) {
            res.st = PPC_OK;
            res.pc = pc;
            return res;
        }
        if (max_steps && c->steps - steps0 >= max_steps) {
            res.st = PPC_STEPLIMIT;
            res.pc = pc;
            snprintf(res.msg, sizeof res.msg, "max_steps (%llu) agotado en 0x%08X", (unsigned long long)max_steps,
                     pc);
            return res;
        }
        if ((pc & 3) || !win(pc, 4)) {
            res.st = PPC_FAULT;
            res.pc = pc;
            res.addr = pc;
            snprintf(res.msg, sizeof res.msg, "pc fuera de la ventana de consola: 0x%08X", pc);
            return res;
        }
        insn = ld32(pc);
        if (c->cov && pc >= c->cov_lo && pc < c->cov_hi) c->cov[(pc - c->cov_lo) >> 2] = 1;
        c->steps++;
        uint32_t npc = pc + 4;

        switch (insn >> 26) {
        case 3: /* twi */
            if (trap_cond(RD, R[RA], (uint32_t)SIMM)) goto trap;
            break;
        case 7: /* mulli */ R[RD] = (uint32_t)((int64_t)(int32_t)R[RA] * SIMM); break;
        case 8: /* subfic */ R[RD] = add3(c, ~R[RA], (uint32_t)SIMM, 1, 1, 0); break;
        case 10: /* cmpli */ setcrf(c, CRFD, cmpf(c, R[RA] < UIMM, R[RA] > UIMM)); break;
        case 11: /* cmpi */
            setcrf(c, CRFD, cmpf(c, (int32_t)R[RA] < SIMM, (int32_t)R[RA] > SIMM));
            break;
        case 12: /* addic */ R[RD] = add3(c, R[RA], (uint32_t)SIMM, 0, 1, 0); break;
        case 13: /* addic. */
            R[RD] = add3(c, R[RA], (uint32_t)SIMM, 0, 1, 0);
            cr0(c, R[RD]);
            break;
        case 14: /* addi */ R[RD] = RA0 + (uint32_t)SIMM; break;
        case 15: /* addis */ R[RD] = RA0 + (insn << 16); break;
        case 16: { /* bc, bca, bcl, bcla */
            uint32_t bd = (uint32_t)(int32_t)(int16_t)(insn & 0xFFFCu);
            uint32_t tgt = (insn & 2) ? bd : pc + bd;
            if (insn & 1) c->lr = pc + 4;
            if (bo_ok(c, RD, RA, 1)) {
                if (insn & 1)
                    DO_CALL(tgt);
                else
                    npc = tgt;
            }
            break;
        }
        case 17: /* sc */ goto trap;
        case 18: { /* b, ba, bl, bla */
            uint32_t li = insn & 0x03FFFFFCu;
            if (li & 0x02000000u) li |= 0xFC000000u;
            uint32_t tgt = (insn & 2) ? li : pc + li;
            if (insn & 1) {
                c->lr = pc + 4;
                DO_CALL(tgt);
            } else {
                DO_TAIL(tgt);
            }
            break;
        }
        case 19:
            switch ((insn >> 1) & 0x3FF) {
            case 0: /* mcrf */ setcrf(c, CRFD, (c->cr >> (28 - 4 * CRFS)) & 0xF); break;
            case 16: { /* bclr, bclrl */
                uint32_t tgt = c->lr & ~3u;
                int ok = bo_ok(c, RD, RA, 1);
                if (insn & 1) c->lr = pc + 4;
                if (ok) {
                    if (insn & 1)
                        DO_CALL(tgt);
                    else
                        DO_RET(tgt);
                }
                break;
            }
            case 528: { /* bcctr, bcctrl */
                uint32_t tgt = c->ctr & ~3u;
                int ok = bo_ok(c, RD, RA, 0);
                if (insn & 1) c->lr = pc + 4;
                if (ok) {
                    if (insn & 1)
                        DO_CALL(tgt);
                    else
                        DO_TAIL(tgt);
                }
                break;
            }
            case 33: /* crnor */ set_crbit(c, RD, !(crbit(c, RA) | crbit(c, RB))); break;
            case 129: /* crandc */ set_crbit(c, RD, crbit(c, RA) & !crbit(c, RB)); break;
            case 193: /* crxor */ set_crbit(c, RD, crbit(c, RA) ^ crbit(c, RB)); break;
            case 225: /* crnand */ set_crbit(c, RD, !(crbit(c, RA) & crbit(c, RB))); break;
            case 257: /* crand */ set_crbit(c, RD, crbit(c, RA) & crbit(c, RB)); break;
            case 289: /* creqv */ set_crbit(c, RD, !(crbit(c, RA) ^ crbit(c, RB))); break;
            case 417: /* crorc */ set_crbit(c, RD, crbit(c, RA) | !crbit(c, RB)); break;
            case 449: /* cror */ set_crbit(c, RD, crbit(c, RA) | crbit(c, RB)); break;
            case 150: /* isync */ break;
            default: UNSUP(NULL);
            }
            break;
        case 20: { /* rlwimi */
            uint32_t m = rmask(RC, (insn >> 1) & 31);
            R[RA] = (rotl(R[RD], RB) & m) | (R[RA] & ~m);
            if (RCBIT) cr0(c, R[RA]);
            break;
        }
        case 21: /* rlwinm */
            R[RA] = rotl(R[RD], RB) & rmask(RC, (insn >> 1) & 31);
            if (RCBIT) cr0(c, R[RA]);
            break;
        case 23: /* rlwnm */
            R[RA] = rotl(R[RD], R[RB] & 31) & rmask(RC, (insn >> 1) & 31);
            if (RCBIT) cr0(c, R[RA]);
            break;
        case 24: /* ori */ R[RA] = R[RD] | UIMM; break;
        case 25: /* oris */ R[RA] = R[RD] | (UIMM << 16); break;
        case 26: /* xori */ R[RA] = R[RD] ^ UIMM; break;
        case 27: /* xoris */ R[RA] = R[RD] ^ (UIMM << 16); break;
        case 28: /* andi. */
            R[RA] = R[RD] & UIMM;
            cr0(c, R[RA]);
            break;
        case 29: /* andis. */
            R[RA] = R[RD] & (UIMM << 16);
            cr0(c, R[RA]);
            break;

        case 31: {
            uint32_t xo = (insn >> 1) & 0x3FF, a = R[RA], b = R[RB], s = R[RD], r;
            int oe = (int)OEBIT;
            switch (xo) {
            case 0: /* cmp */ setcrf(c, CRFD, cmpf(c, (int32_t)a < (int32_t)b, (int32_t)a > (int32_t)b)); break;
            case 32: /* cmpl */ setcrf(c, CRFD, cmpf(c, a < b, a > b)); break;
            case 4: /* tw */
                if (trap_cond(RD, a, b)) goto trap;
                break;

            /* aritmética XO (xo | 0x200 = forma con OE) */
            case 266: case 778: r = add3(c, a, b, 0, 0, oe); goto arith;               /* add */
            case 10: case 522: r = add3(c, a, b, 0, 1, oe); goto arith;                /* addc */
            case 138: case 650: r = add3(c, a, b, get_ca(c), 1, oe); goto arith;       /* adde */
            case 202: case 714: r = add3(c, a, 0, get_ca(c), 1, oe); goto arith;       /* addze */
            case 234: case 746: r = add3(c, a, ~0u, get_ca(c), 1, oe); goto arith;     /* addme */
            case 40: case 552: r = add3(c, ~a, b, 1, 0, oe); goto arith;               /* subf */
            case 8: case 520: r = add3(c, ~a, b, 1, 1, oe); goto arith;                /* subfc */
            case 136: case 648: r = add3(c, ~a, b, get_ca(c), 1, oe); goto arith;      /* subfe */
            case 200: case 712: r = add3(c, ~a, 0, get_ca(c), 1, oe); goto arith;      /* subfze */
            case 232: case 744: r = add3(c, ~a, ~0u, get_ca(c), 1, oe); goto arith;    /* subfme */
            case 104: case 616: /* neg */
                r = 0u - a;
                if (oe) set_ov(c, a == 0x80000000u);
                goto arith;
            case 235: case 747: { /* mullw */
                int64_t p = (int64_t)(int32_t)a * (int32_t)b;
                r = (uint32_t)p;
                if (oe) set_ov(c, p != (int64_t)(int32_t)r);
                goto arith;
            }
            case 75: /* mulhw */ r = (uint32_t)((uint64_t)((int64_t)(int32_t)a * (int32_t)b) >> 32); goto arith;
            case 11: /* mulhwu */ r = (uint32_t)(((uint64_t)a * b) >> 32); goto arith;
            case 491: case 1003: { /* divw: sin excepción; como Dolphin */
                int ov = b == 0 || (a == 0x80000000u && b == 0xFFFFFFFFu);
                r = ov ? ((int32_t)a < 0 ? 0xFFFFFFFFu : 0u) : (uint32_t)((int32_t)a / (int32_t)b);
                if (oe) set_ov(c, ov);
                goto arith;
            }
            case 459: case 971: /* divwu */
                r = b ? a / b : 0u;
                if (oe) set_ov(c, b == 0);
                goto arith;
            arith:
                R[RD] = r;
                if (RCBIT) cr0(c, r);
                break;

            /* lógicas y desplazamientos (destino rA, fuente rS) */
            case 28: r = s & b; goto logic;     /* and */
            case 60: r = s & ~b; goto logic;    /* andc */
            case 444: r = s | b; goto logic;    /* or */
            case 412: r = s | ~b; goto logic;   /* orc */
            case 316: r = s ^ b; goto logic;    /* xor */
            case 124: r = ~(s | b); goto logic; /* nor */
            case 476: r = ~(s & b); goto logic; /* nand */
            case 284: r = ~(s ^ b); goto logic; /* eqv */
            case 24: r = (b & 0x20) ? 0u : s << (b & 31); goto logic;  /* slw */
            case 536: r = (b & 0x20) ? 0u : s >> (b & 31); goto logic; /* srw */
            case 792: { /* sraw */
                uint32_t sh = b & 0x3F;
                if (sh & 0x20) {
                    r = (uint32_t)((int32_t)s >> 31);
                    set_ca(c, (int32_t)s < 0);
                } else {
                    r = (uint32_t)((int32_t)s >> sh);
                    set_ca(c, (int32_t)s < 0 && (s & ((1u << sh) - 1)) != 0);
                }
                goto logic;
            }
            case 824: { /* srawi */
                uint32_t sh = RB;
                r = (uint32_t)((int32_t)s >> sh);
                set_ca(c, (int32_t)s < 0 && (s & ((1u << sh) - 1)) != 0);
                goto logic;
            }
            case 26: r = s ? (uint32_t)__builtin_clz(s) : 32u; goto logic; /* cntlzw */
            case 922: r = (uint32_t)(int32_t)(int16_t)s; goto logic;       /* extsh */
            case 954: r = (uint32_t)(int32_t)(int8_t)s; goto logic;        /* extsb */
            logic:
                R[RA] = r;
                if (RCBIT) cr0(c, r);
                break;

            /* carga/almacenamiento indexado */
            case 20: /* lwarx */
            case 23: ea = RA0 + b; CHK(ea, 4, 0); R[RD] = ld32(ea); break;               /* lwzx */
            case 55: ea = a + b; CHK(ea, 4, 0); R[RD] = ld32(ea); R[RA] = ea; break;     /* lwzux */
            case 87: ea = RA0 + b; CHK(ea, 1, 0); R[RD] = ld8(ea); break;                /* lbzx */
            case 119: ea = a + b; CHK(ea, 1, 0); R[RD] = ld8(ea); R[RA] = ea; break;     /* lbzux */
            case 279: ea = RA0 + b; CHK(ea, 2, 0); R[RD] = ld16(ea); break;              /* lhzx */
            case 311: ea = a + b; CHK(ea, 2, 0); R[RD] = ld16(ea); R[RA] = ea; break;    /* lhzux */
            case 343: ea = RA0 + b; CHK(ea, 2, 0); R[RD] = (uint32_t)(int16_t)ld16(ea); break; /* lhax */
            case 375: ea = a + b; CHK(ea, 2, 0); R[RD] = (uint32_t)(int16_t)ld16(ea); R[RA] = ea; break; /* lhaux */
            case 534: ea = RA0 + b; CHK(ea, 4, 0); R[RD] = __builtin_bswap32(ld32(ea)); break;  /* lwbrx */
            case 790: ea = RA0 + b; CHK(ea, 2, 0); R[RD] = __builtin_bswap16(ld16(ea)); break;  /* lhbrx */
            case 151: ea = RA0 + b; CHK(ea, 4, 1); st32(ea, s); break;                   /* stwx */
            case 183: ea = a + b; CHK(ea, 4, 1); st32(ea, s); R[RA] = ea; break;         /* stwux */
            case 215: ea = RA0 + b; CHK(ea, 1, 1); st8(ea, (uint8_t)s); break;           /* stbx */
            case 247: ea = a + b; CHK(ea, 1, 1); st8(ea, (uint8_t)s); R[RA] = ea; break; /* stbux */
            case 407: ea = RA0 + b; CHK(ea, 2, 1); st16(ea, (uint16_t)s); break;         /* sthx */
            case 439: ea = a + b; CHK(ea, 2, 1); st16(ea, (uint16_t)s); R[RA] = ea; break; /* sthux */
            case 662: ea = RA0 + b; CHK(ea, 4, 1); st32(ea, __builtin_bswap32(s)); break; /* stwbrx */
            case 918: ea = RA0 + b; CHK(ea, 2, 1); st16(ea, __builtin_bswap16((uint16_t)s)); break; /* sthbrx */
            case 150: /* stwcx. (sin SMP: siempre tiene éxito) */
                ea = RA0 + b;
                CHK(ea, 4, 1);
                st32(ea, s);
                c->cr = (c->cr & 0x0FFFFFFFu) | ((2u | (c->xer >> 31)) << 28);
                break;
            case 535: ea = RA0 + b; CHK(ea, 4, 0); FR(RD) = ppcfp_dbl(sgl2dbl(ld32(ea))); c->ps1[RD] = FR(RD); break; /* lfsx */
            case 567: ea = a + b; CHK(ea, 4, 0); FR(RD) = ppcfp_dbl(sgl2dbl(ld32(ea))); c->ps1[RD] = FR(RD); R[RA] = ea; break; /* lfsux */
            case 599: ea = RA0 + b; CHK(ea, 8, 0); c->f[RD].u = ld64(ea); break;         /* lfdx */
            case 631: ea = a + b; CHK(ea, 8, 0); c->f[RD].u = ld64(ea); R[RA] = ea; break; /* lfdux */
            case 663: ea = RA0 + b; CHK(ea, 4, 1); st32(ea, stfs_bits(c->f[RD].u)); break; /* stfsx */
            case 695: ea = a + b; CHK(ea, 4, 1); st32(ea, stfs_bits(c->f[RD].u)); R[RA] = ea; break; /* stfsux */
            case 727: ea = RA0 + b; CHK(ea, 8, 1); st64(ea, c->f[RD].u); break;          /* stfdx */
            case 759: ea = a + b; CHK(ea, 8, 1); st64(ea, c->f[RD].u); R[RA] = ea; break; /* stfdux */
            case 983: ea = RA0 + b; CHK(ea, 4, 1); st32(ea, (uint32_t)c->f[RD].u); break; /* stfiwx */
            case 597:   /* lswi */
            case 533: { /* lswx */
                uint32_t nb = xo == 597 ? (RB ? RB : 32u) : (c->xer & 0x7F);
                ea = xo == 597 ? RA0 : RA0 + b;
                if (!nb) break;
                CHK(ea, nb, 0);
                uint32_t rr = RD, sh = 24;
                R[rr] = 0;
                for (uint32_t k = 0; k < nb; k++) {
                    R[rr] |= (uint32_t)ld8(ea + k) << sh;
                    if (sh == 0) {
                        sh = 24;
                        if (k + 1 < nb) {
                            rr = (rr + 1) & 31;
                            R[rr] = 0;
                        }
                    } else {
                        sh -= 8;
                    }
                }
                break;
            }
            case 725:   /* stswi */
            case 661: { /* stswx */
                uint32_t nb = xo == 725 ? (RB ? RB : 32u) : (c->xer & 0x7F);
                ea = xo == 725 ? RA0 : RA0 + b;
                if (!nb) break;
                CHK(ea, nb, 1);
                uint32_t rr = RD, sh = 24;
                for (uint32_t k = 0; k < nb; k++) {
                    st8(ea + k, (uint8_t)(R[rr] >> sh));
                    if (sh == 0) {
                        sh = 24;
                        rr = (rr + 1) & 31;
                    } else {
                        sh -= 8;
                    }
                }
                break;
            }
            case 1014: /* dcbz */
                ea = (RA0 + b) & ~31u;
                CHK(ea, 32, 1);
                memset(gmem_host(ea), 0, 32);
                break;

            /* registros especiales */
            case 19: /* mfcr */ R[RD] = c->cr; break;
            case 144: { /* mtcrf */
                uint32_t crm = (insn >> 12) & 0xFF, m = 0;
                for (int i = 0; i < 8; i++)
                    if (crm & (0x80u >> i)) m |= 0xF0000000u >> (4 * i);
                c->cr = (s & m) | (c->cr & ~m);
                break;
            }
            case 83: /* mfmsr */ R[RD] = s_msr; break;
            case 146: /* mtmsr */ s_msr = s; break;
            case 339: { /* mfspr */
                uint32_t spr = ((insn >> 16) & 0x1F) | ((insn >> 6) & 0x3E0);
                r = spr == 1 ? c->xer : spr == 8 ? c->lr : spr == 9 ? c->ctr
                  : (spr >= 912 && spr <= 919) ? c->gqr[spr - 912]
                  : spr == 268 ? (uint32_t)c->steps : spr == 269 ? (uint32_t)(c->steps >> 32) : 0u;
                R[RD] = r;
                break;
            }
            case 467: { /* mtspr */
                uint32_t spr = ((insn >> 16) & 0x1F) | ((insn >> 6) & 0x3E0);
                if (spr == 1)
                    c->xer = s;
                else if (spr == 8)
                    c->lr = s;
                else if (spr == 9)
                    c->ctr = s;
                else if (spr >= 912 && spr <= 919)
                    c->gqr[spr - 912] = s;
                break;
            }
            case 371: { /* mftb */
                uint32_t tbr = ((insn >> 16) & 0x1F) | ((insn >> 6) & 0x3E0);
                R[RD] = tbr == 269 ? (uint32_t)(c->steps >> 32) : (uint32_t)c->steps;
                break;
            }
            case 512: /* mcrxr */
                setcrf(c, CRFD, c->xer >> 28);
                c->xer &= 0x0FFFFFFFu;
                break;
            case 54: case 86: case 246: case 278: case 470: case 982: /* dcbst dcbf dcbtst dcbt dcbi icbi */
            case 598: case 854: case 306: case 566:                   /* sync eieio tlbie tlbsync */
                break;
            default: UNSUP(NULL);
            }
            break;
        }

        /* carga/almacenamiento con desplazamiento */
        case 32: ea = RA0 + (uint32_t)SIMM; CHK(ea, 4, 0); R[RD] = ld32(ea); break;                  /* lwz */
        case 33: ea = R[RA] + (uint32_t)SIMM; CHK(ea, 4, 0); R[RD] = ld32(ea); R[RA] = ea; break;    /* lwzu */
        case 34: ea = RA0 + (uint32_t)SIMM; CHK(ea, 1, 0); R[RD] = ld8(ea); break;                   /* lbz */
        case 35: ea = R[RA] + (uint32_t)SIMM; CHK(ea, 1, 0); R[RD] = ld8(ea); R[RA] = ea; break;     /* lbzu */
        case 40: ea = RA0 + (uint32_t)SIMM; CHK(ea, 2, 0); R[RD] = ld16(ea); break;                  /* lhz */
        case 41: ea = R[RA] + (uint32_t)SIMM; CHK(ea, 2, 0); R[RD] = ld16(ea); R[RA] = ea; break;    /* lhzu */
        case 42: ea = RA0 + (uint32_t)SIMM; CHK(ea, 2, 0); R[RD] = (uint32_t)(int16_t)ld16(ea); break; /* lha */
        case 43: ea = R[RA] + (uint32_t)SIMM; CHK(ea, 2, 0); R[RD] = (uint32_t)(int16_t)ld16(ea); R[RA] = ea; break; /* lhau */
        case 36: ea = RA0 + (uint32_t)SIMM; CHK(ea, 4, 1); st32(ea, R[RD]); break;                   /* stw */
        case 37: ea = R[RA] + (uint32_t)SIMM; CHK(ea, 4, 1); st32(ea, R[RD]); R[RA] = ea; break;     /* stwu */
        case 38: ea = RA0 + (uint32_t)SIMM; CHK(ea, 1, 1); st8(ea, (uint8_t)R[RD]); break;           /* stb */
        case 39: ea = R[RA] + (uint32_t)SIMM; CHK(ea, 1, 1); st8(ea, (uint8_t)R[RD]); R[RA] = ea; break; /* stbu */
        case 44: ea = RA0 + (uint32_t)SIMM; CHK(ea, 2, 1); st16(ea, (uint16_t)R[RD]); break;         /* sth */
        case 45: ea = R[RA] + (uint32_t)SIMM; CHK(ea, 2, 1); st16(ea, (uint16_t)R[RD]); R[RA] = ea; break; /* sthu */
        case 46: { /* lmw */
            ea = RA0 + (uint32_t)SIMM;
            CHK(ea, 4 * (32 - RD), 0);
            for (uint32_t i = RD; i < 32; i++) R[i] = ld32(ea + 4 * (i - RD));
            break;
        }
        case 47: { /* stmw */
            ea = RA0 + (uint32_t)SIMM;
            CHK(ea, 4 * (32 - RD), 1);
            for (uint32_t i = RD; i < 32; i++) st32(ea + 4 * (i - RD), R[i]);
            break;
        }
        case 48: case 49: /* lfs, lfsu */
            ea = ((insn >> 26) == 49 ? R[RA] : RA0) + (uint32_t)SIMM;
            CHK(ea, 4, 0);
            FR(RD) = ppcfp_dbl(sgl2dbl(ld32(ea)));
            c->ps1[RD] = FR(RD);
            if ((insn >> 26) == 49) R[RA] = ea;
            break;
        case 50: case 51: /* lfd, lfdu */
            ea = ((insn >> 26) == 51 ? R[RA] : RA0) + (uint32_t)SIMM;
            CHK(ea, 8, 0);
            c->f[RD].u = ld64(ea);
            if ((insn >> 26) == 51) R[RA] = ea;
            break;
        case 52: case 53: /* stfs, stfsu */
            ea = ((insn >> 26) == 53 ? R[RA] : RA0) + (uint32_t)SIMM;
            CHK(ea, 4, 1);
            st32(ea, stfs_bits(c->f[RD].u));
            if ((insn >> 26) == 53) R[RA] = ea;
            break;
        case 54: case 55: /* stfd, stfdu */
            ea = ((insn >> 26) == 55 ? R[RA] : RA0) + (uint32_t)SIMM;
            CHK(ea, 8, 1);
            st64(ea, c->f[RD].u);
            if ((insn >> 26) == 55) R[RA] = ea;
            break;
        case 56: case 57: case 60: case 61: { /* psq_l, psq_lu, psq_st, psq_stu */
            uint32_t op = insn >> 26;
            int upd = op & 1, w = (int)((insn >> 15) & 1), i = (int)((insn >> 12) & 7);
            ea = (upd ? R[RA] : RA0) + (uint32_t)(((int32_t)(insn << 20)) >> 20);
            int st = op >= 60 ? psq_store(c, RD, ea, w, i, &fa, &fn) : psq_load(c, RD, ea, w, i, &fa, &fn);
            if (st == 1) {
                fw = op >= 60;
                goto fault;
            }
            if (st == 2) UNSUP("psq con tipo de GQR reservado (1-3)");
            if (upd) R[RA] = ea;
            break;
        }

        case 59: { /* coma flotante simple: resultado redondeado a simple en ps0 y ps1 */
            if (RCBIT) UNSUP("forma con punto (CR1)");
            double a = FR(RA), b = FR(RB), cc = FR(RC), r;
            switch ((insn >> 1) & 31) {
            case 18: r = rsgl(fnan2(a / b, a, b)); break;  /* fdivs */
            case 20: r = rsgl(fnan2(a - b, a, b)); break;  /* fsubs */
            case 21: r = rsgl(fnan2(a + b, a, b)); break;  /* fadds */
            case 24: r = PPC_FRES(b); break;               /* fres */
            case 25: r = PPC_FMULS(a, cc); break;          /* fmuls */
            case 28: r = PPC_FMSUBS(a, cc, b); break;      /* fmsubs */
            case 29: r = PPC_FMADDS(a, cc, b); break;      /* fmadds */
            case 30: r = PPC_FNMSUBS(a, cc, b); break;     /* fnmsubs */
            case 31: r = PPC_FNMADDS(a, cc, b); break;     /* fnmadds */
            default: UNSUP(NULL);
            }
            set_ps(c, RD, r, r);
            break;
        }

        case 63: { /* coma flotante doble */
            uint32_t x5 = (insn >> 1) & 31;
            double a = FR(RA), b = FR(RB), cc = FR(RC), r;
            if (x5 >= 16) { /* forma A */
                if (RCBIT) UNSUP("forma con punto (CR1)");
                switch (x5) {
                case 18: r = fnan2(a / b, a, b); break;          /* fdiv */
                case 20: r = fnan2(a - b, a, b); break;          /* fsub */
                case 21: r = fnan2(a + b, a, b); break;          /* fadd */
                case 23: r = PPC_FSEL(a, cc, b); break;          /* fsel */
                case 25: r = fnan2(a * cc, a, cc); break;        /* fmul */
                case 26: r = PPC_FRSQRTE(b); break;              /* frsqrte */
                case 28: r = PPC_FMSUB(a, cc, b); break;         /* fmsub */
                case 29: r = PPC_FMADD(a, cc, b); break;         /* fmadd */
                case 30: r = fneg_nn(PPC_FMSUB(a, cc, b)); break; /* fnmsub */
                case 31: r = fneg_nn(PPC_FMADD(a, cc, b)); break; /* fnmadd */
                default: UNSUP(NULL);
                }
                FR(RD) = r;
                break;
            }
            uint32_t xo = (insn >> 1) & 0x3FF;
            if (RCBIT && xo != 0 && xo != 32) UNSUP("forma con punto (CR1)");
            switch (xo) {
            case 0: case 32: { /* fcmpu, fcmpo */
                uint32_t f = fcmp(a, b);
                setcrf(c, CRFD, f);
                c->fpscr = (c->fpscr & ~0xF000u) | (f << 12);
                break;
            }
            case 12: r = rsgl(b); set_ps(c, RD, r, r); break;                /* frsp */
            case 14: c->f[RD].u = fcti(b, fpscr_get(c) & 3); break;         /* fctiw */
            case 15: c->f[RD].u = fcti(b, 1); break;                        /* fctiwz */
            case 40: FR(RD) = dflip(b, 0); break;                           /* fneg */
            case 72: c->f[RD].u = c->f[RB].u; break;                        /* fmr */
            case 136: FR(RD) = dflip(b, 2); break;                          /* fnabs */
            case 264: FR(RD) = dflip(b, 1); break;                          /* fabs */
            case 583: c->f[RD].u = 0xFFF8000000000000ull | fpscr_get(c); break; /* mffs */
            case 711: { /* mtfsf */
                uint32_t fm = (insn >> 17) & 0xFF, m = 0;
                for (int i = 0; i < 8; i++)
                    if (fm & (0x80u >> i)) m |= 0xF0000000u >> (4 * i);
                fpscr_set(c, (fpscr_get(c) & ~m) | ((uint32_t)c->f[RB].u & m));
                break;
            }
            case 134: { /* mtfsfi */
                uint32_t sh = 28 - 4 * CRFD;
                fpscr_set(c, (fpscr_get(c) & ~(0xFu << sh)) | (((insn >> 12) & 0xF) << sh));
                break;
            }
            case 38: fpscr_set(c, fpscr_get(c) | (0x80000000u >> RD)); break;  /* mtfsb1 */
            case 70: fpscr_set(c, fpscr_get(c) & ~(0x80000000u >> RD)); break; /* mtfsb0 */
            case 64: { /* mcrfs: copia el campo y limpia sus bits de excepción */
                uint32_t sh = 28 - 4 * CRFS, v = fpscr_get(c);
                setcrf(c, CRFD, (v >> sh) & 0xF);
                fpscr_set(c, v & ~((0xFu << sh) & 0x9FF80700u));
                break;
            }
            default: UNSUP(NULL);
            }
            break;
        }

        case 4: { /* paired singles */
            uint32_t x5 = (insn >> 1) & 31;
            if (x5 == 6 || x5 == 7) { /* psq_lx, psq_stx, psq_lux, psq_stux */
                uint32_t x6 = (insn >> 1) & 63;
                int upd = x6 >= 32, w = (int)((insn >> 10) & 1), i = (int)((insn >> 7) & 7);
                ea = (upd ? R[RA] : RA0) + R[RB];
                int st = (x6 & 1) ? psq_store(c, RD, ea, w, i, &fa, &fn) : psq_load(c, RD, ea, w, i, &fa, &fn);
                if (st == 1) {
                    fw = (int)(x6 & 1);
                    goto fault;
                }
                if (st == 2) UNSUP("psq con tipo de GQR reservado (1-3)");
                if (upd) R[RA] = ea;
                break;
            }
            uint32_t xo = (insn >> 1) & 0x3FF;
            if (xo == 1014) { /* dcbz_l */
                ea = (RA0 + R[RB]) & ~31u;
                CHK(ea, 32, 1);
                memset(gmem_host(ea), 0, 32);
                break;
            }
            if (RCBIT) UNSUP("forma con punto (CR1)");
            double a0 = FR(RA), a1 = c->ps1[RA], b0 = FR(RB), b1 = c->ps1[RB], c0 = FR(RC), c1 = c->ps1[RC];
            double d0, d1;
            switch (x5) {
            case 10: d0 = rsgl(fnan2(a0 + b1, a0, b1)); d1 = rsgl(c1); break;  /* ps_sum0 */
            case 11: d0 = rsgl(c0); d1 = rsgl(fnan2(a0 + b1, a0, b1)); break;  /* ps_sum1 */
            case 12: d0 = PPC_FMULS(a0, c0); d1 = PPC_FMULS(a1, c0); break;    /* ps_muls0 */
            case 13: d0 = PPC_FMULS(a0, c1); d1 = PPC_FMULS(a1, c1); break;    /* ps_muls1 */
            case 14: d0 = PPC_FMADDS(a0, c0, b0); d1 = PPC_FMADDS(a1, c0, b1); break; /* ps_madds0 */
            case 15: d0 = PPC_FMADDS(a0, c1, b0); d1 = PPC_FMADDS(a1, c1, b1); break; /* ps_madds1 */
            case 18: d0 = rsgl(fnan2(a0 / b0, a0, b0)); d1 = rsgl(fnan2(a1 / b1, a1, b1)); break; /* ps_div */
            case 20: d0 = rsgl(fnan2(a0 - b0, a0, b0)); d1 = rsgl(fnan2(a1 - b1, a1, b1)); break; /* ps_sub */
            case 21: d0 = rsgl(fnan2(a0 + b0, a0, b0)); d1 = rsgl(fnan2(a1 + b1, a1, b1)); break; /* ps_add */
            case 23: d0 = a0 >= 0.0 ? c0 : b0; d1 = a1 >= 0.0 ? c1 : b1; break; /* ps_sel */
            case 24: d0 = PPC_FRES(b0); d1 = PPC_FRES(b1); break;               /* ps_res */
            case 25: d0 = PPC_FMULS(a0, c0); d1 = PPC_FMULS(a1, c1); break;     /* ps_mul */
            case 26: d0 = rsgl(PPC_FRSQRTE(b0)); d1 = rsgl(PPC_FRSQRTE(b1)); break; /* ps_rsqrte */
            case 28: d0 = PPC_FMSUBS(a0, c0, b0); d1 = PPC_FMSUBS(a1, c1, b1); break;   /* ps_msub */
            case 29: d0 = PPC_FMADDS(a0, c0, b0); d1 = PPC_FMADDS(a1, c1, b1); break;   /* ps_madd */
            case 30: d0 = PPC_FNMSUBS(a0, c0, b0); d1 = PPC_FNMSUBS(a1, c1, b1); break; /* ps_nmsub */
            case 31: d0 = PPC_FNMADDS(a0, c0, b0); d1 = PPC_FNMADDS(a1, c1, b1); break; /* ps_nmadd */
            default:
                switch (xo) {
                case 0: case 32: case 64: case 96: { /* ps_cmpu0, ps_cmpo0, ps_cmpu1, ps_cmpo1 */
                    uint32_t f = xo >= 64 ? fcmp(a1, b1) : fcmp(a0, b0);
                    setcrf(c, CRFD, f);
                    c->fpscr = (c->fpscr & ~0xF000u) | (f << 12);
                    goto ps_done;
                }
                case 40: d0 = dflip(b0, 0); d1 = dflip(b1, 0); break;   /* ps_neg */
                case 72: d0 = b0; d1 = b1; break;                       /* ps_mr */
                case 136: d0 = dflip(b0, 2); d1 = dflip(b1, 2); break;  /* ps_nabs */
                case 264: d0 = dflip(b0, 1); d1 = dflip(b1, 1); break;  /* ps_abs */
                case 528: d0 = a0; d1 = b0; break;                      /* ps_merge00 */
                case 560: d0 = a0; d1 = b1; break;                      /* ps_merge01 */
                case 592: d0 = a1; d1 = b0; break;                      /* ps_merge10 */
                case 624: d0 = a1; d1 = b1; break;                      /* ps_merge11 */
                default: UNSUP(NULL);
                }
            }
            set_ps(c, RD, d0, d1);
        ps_done:
            break;
        }

        default: UNSUP(NULL);
        }
        c->pc = npc;
    }

fault:
    res.st = PPC_FAULT;
    res.pc = pc;
    res.addr = fa;
    res.insn = insn;
    {
        char d[64];
        snprintf(res.msg, sizeof res.msg, "%s de %u B en 0x%08X fuera de la ventana (%s)", fw ? "escritura" : "lectura",
                 fn, fa, ppc_disasm(insn, pc, d, sizeof d));
    }
    c->pc = pc;
    return res;
trap:
    res.st = PPC_TRAP;
    res.pc = pc;
    res.insn = insn;
    {
        char d[64];
        snprintf(res.msg, sizeof res.msg, "trap: %s", ppc_disasm(insn, pc, d, sizeof d));
    }
    c->pc = pc;
    return res;
unsup:
    res.st = PPC_UNSUPPORTED;
    res.pc = pc;
    res.insn = insn;
    {
        char d[64];
        ppc_disasm(insn, pc, d, sizeof d);
        snprintf(res.msg, sizeof res.msg, "no soportada: %s [%08X, op %u, xo %u]%s%s", d, insn, insn >> 26,
                 (insn >> 1) & 0x3FF, why ? ": " : "", why ? why : "");
    }
    c->pc = pc;
    return res;
#undef CHK
#undef UNSUP
#undef DO_CALL
#undef DO_RET
#undef DO_TAIL
}

/* ======================================================================================================== */
/* Desensamblado mínimo (para mensajes): mnemónico y operandos principales. */

static const char* const k_cond_t[4] = {"lt", "gt", "eq", "so"};
static const char* const k_cond_f[4] = {"ge", "le", "ne", "ns"};

typedef struct {
    uint16_t xo;
    char fmt;
    const char* name;
} DisOp;

/* opcode 31. Formatos: D rD,rA,rB · S rA,rS,rB · s rA,rS · d rD,rA · X rD,rA,rB (ld/st) · F fD,rA,rB · C cmp ·
 * B rA,rB · r rD · R rS · T mtcrf · M mfspr · m mtspr · W srawi · I lswi · x mcrxr · t tw · N nada */
static const DisOp k_op31[] = {
    {0, 'C', "cmpw"},      {32, 'C', "cmplw"},    {4, 't', "tw"},        {8, 'D', "subfc"},    {10, 'D', "addc"},
    {11, 'D', "mulhwu"},   {19, 'r', "mfcr"},     {20, 'X', "lwarx"},    {23, 'X', "lwzx"},    {24, 'S', "slw"},
    {26, 's', "cntlzw"},   {28, 'S', "and"},      {40, 'D', "subf"},     {54, 'B', "dcbst"},   {55, 'X', "lwzux"},
    {60, 'S', "andc"},     {75, 'D', "mulhw"},    {83, 'r', "mfmsr"},    {86, 'B', "dcbf"},    {87, 'X', "lbzx"},
    {104, 'd', "neg"},     {119, 'X', "lbzux"},   {124, 'S', "nor"},     {136, 'D', "subfe"},  {138, 'D', "adde"},
    {144, 'T', "mtcrf"},   {146, 'R', "mtmsr"},   {150, 'X', "stwcx."},  {151, 'X', "stwx"},   {183, 'X', "stwux"},
    {200, 'd', "subfze"},  {202, 'd', "addze"},   {215, 'X', "stbx"},    {232, 'd', "subfme"}, {234, 'd', "addme"},
    {235, 'D', "mullw"},   {246, 'B', "dcbtst"},  {247, 'X', "stbux"},   {266, 'D', "add"},    {278, 'B', "dcbt"},
    {279, 'X', "lhzx"},    {284, 'S', "eqv"},     {306, 'N', "tlbie"},   {311, 'X', "lhzux"},  {316, 'S', "xor"},
    {339, 'M', "mfspr"},   {343, 'X', "lhax"},    {371, 'M', "mftb"},    {375, 'X', "lhaux"},  {407, 'X', "sthx"},
    {412, 'S', "orc"},     {439, 'X', "sthux"},   {444, 'S', "or"},      {459, 'D', "divwu"},  {467, 'm', "mtspr"},
    {470, 'B', "dcbi"},    {476, 'S', "nand"},    {491, 'D', "divw"},    {512, 'x', "mcrxr"},  {533, 'X', "lswx"},
    {534, 'X', "lwbrx"},   {535, 'F', "lfsx"},    {536, 'S', "srw"},     {566, 'N', "tlbsync"}, {567, 'F', "lfsux"},
    {597, 'I', "lswi"},    {598, 'N', "sync"},    {599, 'F', "lfdx"},    {631, 'F', "lfdux"},  {661, 'X', "stswx"},
    {662, 'X', "stwbrx"},  {663, 'F', "stfsx"},   {695, 'F', "stfsux"},  {725, 'I', "stswi"},  {727, 'F', "stfdx"},
    {759, 'F', "stfdux"},  {790, 'X', "lhbrx"},   {792, 'S', "sraw"},    {824, 'W', "srawi"},  {854, 'N', "eieio"},
    {918, 'X', "sthbrx"},  {922, 's', "extsh"},   {954, 's', "extsb"},   {982, 'B', "icbi"},   {983, 'F', "stfiwx"},
    {1014, 'B', "dcbz"},
};
/* opcode 32-55 (índice op - 32) */
static const char* const k_ldst[24] = {"lwz", "lwzu", "lbz",  "lbzu", "stw",  "stwu",  "stb",  "stbu",
                                       "lhz", "lhzu", "lha",  "lhau", "sth",  "sthu",  "lmw",  "stmw",
                                       "lfs", "lfsu", "lfd",  "lfdu", "stfs", "stfsu", "stfd", "stfdu"};
/* formas A (5 bits) de 59/63/4: 'b' fD,fA,fB · 'c' fD,fA,fC · 'm' fD,fA,fC,fB · 'B' fD,fB */
static const char* fp_a_name(uint32_t op, uint32_t x5, char* fmt) {
    static const struct { uint8_t x5; char fmt; const char *n59, *n63, *n4; } T[] = {
        {10, 'm', NULL, NULL, "ps_sum0"},        {11, 'm', NULL, NULL, "ps_sum1"},
        {12, 'c', NULL, NULL, "ps_muls0"},       {13, 'c', NULL, NULL, "ps_muls1"},
        {14, 'm', NULL, NULL, "ps_madds0"},      {15, 'm', NULL, NULL, "ps_madds1"},
        {18, 'b', "fdivs", "fdiv", "ps_div"},    {20, 'b', "fsubs", "fsub", "ps_sub"},
        {21, 'b', "fadds", "fadd", "ps_add"},    {22, 'B', "fsqrts", "fsqrt", NULL},
        {23, 'm', NULL, "fsel", "ps_sel"},       {24, 'B', "fres", NULL, "ps_res"},
        {25, 'c', "fmuls", "fmul", "ps_mul"},    {26, 'B', NULL, "frsqrte", "ps_rsqrte"},
        {28, 'm', "fmsubs", "fmsub", "ps_msub"}, {29, 'm', "fmadds", "fmadd", "ps_madd"},
        {30, 'm', "fnmsubs", "fnmsub", "ps_nmsub"}, {31, 'm', "fnmadds", "fnmadd", "ps_nmadd"},
    };
    for (unsigned i = 0; i < sizeof T / sizeof T[0]; i++)
        if (T[i].x5 == x5) {
            *fmt = T[i].fmt;
            return op == 59 ? T[i].n59 : op == 63 ? T[i].n63 : T[i].n4;
        }
    return NULL;
}

const char* ppc_disasm(uint32_t insn, uint32_t pc, char* buf, int n) {
    uint32_t op = insn >> 26, d = RD, a = RA, b = RB;
    int32_t simm = SIMM;
    uint32_t uimm = UIMM;
    const char* dot = RCBIT ? "." : "";
#define P(...) snprintf(buf, (size_t)n, __VA_ARGS__)
    if (n <= 0) return buf;
    buf[0] = 0;
    switch (op) {
    case 3: P("twi %u, r%u, %d", d, a, simm); break;
    case 7: P("mulli r%u, r%u, %d", d, a, simm); break;
    case 8: P("subfic r%u, r%u, %d", d, a, simm); break;
    case 10: P("cmplwi cr%u, r%u, 0x%X", CRFD, a, uimm); break;
    case 11: P("cmpwi cr%u, r%u, %d", CRFD, a, simm); break;
    case 12: P("addic r%u, r%u, %d", d, a, simm); break;
    case 13: P("addic. r%u, r%u, %d", d, a, simm); break;
    case 14: a ? P("addi r%u, r%u, %d", d, a, simm) : P("li r%u, %d", d, simm); break;
    case 15: a ? P("addis r%u, r%u, 0x%X", d, a, uimm) : P("lis r%u, 0x%X", d, uimm); break;
    case 16: {
        uint32_t bd = (uint32_t)(int32_t)(int16_t)(insn & 0xFFFCu), tgt = (insn & 2) ? bd : pc + bd;
        uint32_t bo = d & 0x1E, bi = a;
        const char* lk = (insn & 1) ? "l" : "";
        if (bo == 12 || bo == 14)
            P("b%s%s cr%u, 0x%08X", k_cond_t[bi & 3], lk, bi >> 2, tgt);
        else if (bo == 4 || bo == 6)
            P("b%s%s cr%u, 0x%08X", k_cond_f[bi & 3], lk, bi >> 2, tgt);
        else if (bo == 16 || bo == 24)
            P("bdnz%s 0x%08X", lk, tgt);
        else if (bo == 18 || bo == 26)
            P("bdz%s 0x%08X", lk, tgt);
        else
            P("bc%s %u, %u, 0x%08X", lk, d, bi, tgt);
        break;
    }
    case 17: P("sc"); break;
    case 18: {
        uint32_t li = insn & 0x03FFFFFCu;
        if (li & 0x02000000u) li |= 0xFC000000u;
        P("b%s%s 0x%08X", (insn & 1) ? "l" : "", (insn & 2) ? "a" : "", (insn & 2) ? li : pc + li);
        break;
    }
    case 19: {
        uint32_t xo = (insn >> 1) & 0x3FF;
        static const struct { uint16_t xo; const char* n; } CR[] = {
            {33, "crnor"}, {129, "crandc"}, {193, "crxor"}, {225, "crnand"},
            {257, "crand"}, {289, "creqv"}, {417, "crorc"}, {449, "cror"},
        };
        if (xo == 16 || xo == 528) {
            const char* reg = xo == 16 ? "lr" : "ctr";
            const char* lk = (insn & 1) ? "l" : "";
            uint32_t bo = d & 0x1E;
            if (bo == 20 || bo == 28 || (d & 0x14) == 0x14)
                P("b%s%s", reg, lk);
            else if (bo == 12 || bo == 14)
                P("b%s%s%s cr%u", k_cond_t[a & 3], reg, lk, a >> 2);
            else if (bo == 4 || bo == 6)
                P("b%s%s%s cr%u", k_cond_f[a & 3], reg, lk, a >> 2);
            else
                P("bc%s%s %u, %u", reg, lk, d, a);
            break;
        }
        if (xo == 0) {
            P("mcrf cr%u, cr%u", CRFD, CRFS);
            break;
        }
        if (xo == 150) {
            P("isync");
            break;
        }
        if (xo == 50) {
            P("rfi");
            break;
        }
        for (unsigned i = 0; i < sizeof CR / sizeof CR[0]; i++)
            if (CR[i].xo == xo) {
                P("%s %u, %u, %u", CR[i].n, d, a, b);
                return buf;
            }
        P(".word 0x%08X", insn);
        break;
    }
    case 20: P("rlwimi%s r%u, r%u, %u, %u, %u", dot, a, d, b, RC, (insn >> 1) & 31); break;
    case 21: P("rlwinm%s r%u, r%u, %u, %u, %u", dot, a, d, b, RC, (insn >> 1) & 31); break;
    case 23: P("rlwnm%s r%u, r%u, r%u, %u, %u", dot, a, d, b, RC, (insn >> 1) & 31); break;
    case 24: insn == 0x60000000u ? P("nop") : P("ori r%u, r%u, 0x%X", a, d, uimm); break;
    case 25: P("oris r%u, r%u, 0x%X", a, d, uimm); break;
    case 26: P("xori r%u, r%u, 0x%X", a, d, uimm); break;
    case 27: P("xoris r%u, r%u, 0x%X", a, d, uimm); break;
    case 28: P("andi. r%u, r%u, 0x%X", a, d, uimm); break;
    case 29: P("andis. r%u, r%u, 0x%X", a, d, uimm); break;
    case 31: {
        uint32_t xo = (insn >> 1) & 0x3FF, x9 = xo & 0x1FF;
        const DisOp* o = NULL;
        const char* oe = "";
        for (unsigned i = 0; i < sizeof k_op31 / sizeof k_op31[0] && !o; i++)
            if (k_op31[i].xo == xo) o = &k_op31[i];
        if (!o && (xo & 0x200)) /* forma con OE de la aritmética */
            for (unsigned i = 0; i < sizeof k_op31 / sizeof k_op31[0] && !o; i++)
                if (k_op31[i].xo == x9 && (k_op31[i].fmt == 'D' || k_op31[i].fmt == 'd')) o = &k_op31[i], oe = "o";
        if (!o) {
            P(".word 0x%08X", insn);
            break;
        }
        uint32_t spr = ((insn >> 16) & 0x1F) | ((insn >> 6) & 0x3E0);
        switch (o->fmt) {
        case 'D': P("%s%s%s r%u, r%u, r%u", o->name, oe, dot, d, a, b); break;
        case 'd': P("%s%s%s r%u, r%u", o->name, oe, dot, d, a); break;
        case 'S':
            (xo == 444 && d == b) ? P("mr%s r%u, r%u", dot, a, d) : P("%s%s r%u, r%u, r%u", o->name, dot, a, d, b);
            break;
        case 's': P("%s%s r%u, r%u", o->name, dot, a, d); break;
        case 'X': P("%s r%u, r%u, r%u", o->name, d, a, b); break;
        case 'F': P("%s f%u, r%u, r%u", o->name, d, a, b); break;
        case 'C': P("%s cr%u, r%u, r%u", o->name, CRFD, a, b); break;
        case 'B': P("%s r%u, r%u", o->name, a, b); break;
        case 'r': P("%s r%u", o->name, d); break;
        case 'R': P("%s r%u", o->name, d); break;
        case 'T': P("mtcrf 0x%02X, r%u", (insn >> 12) & 0xFF, d); break;
        case 'M':
            spr == 8 && xo == 339   ? P("mflr r%u", d)
            : spr == 9 && xo == 339 ? P("mfctr r%u", d)
                                    : P("%s r%u, %u", o->name, d, spr);
            break;
        case 'm': spr == 8 ? P("mtlr r%u", d) : spr == 9 ? P("mtctr r%u", d) : P("mtspr %u, r%u", spr, d); break;
        case 'W': P("srawi%s r%u, r%u, %u", dot, a, d, b); break;
        case 'I': P("%s r%u, r%u, %u", o->name, d, a, b); break;
        case 'x': P("mcrxr cr%u", CRFD); break;
        case 't': P("tw %u, r%u, r%u", d, a, b); break;
        default: P("%s", o->name); break;
        }
        break;
    }
    case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43:
    case 44: case 45: case 46: case 47:
        P("%s r%u, %d(r%u)", k_ldst[op - 32], d, simm, a);
        break;
    case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55:
        P("%s f%u, %d(r%u)", k_ldst[op - 32], d, simm, a);
        break;
    case 56: case 57: case 60: case 61:
        P("%s f%u, %d(r%u), %u, qr%u", op == 56 ? "psq_l" : op == 57 ? "psq_lu" : op == 60 ? "psq_st" : "psq_stu", d,
          ((int32_t)(insn << 20)) >> 20, a, (insn >> 15) & 1, (insn >> 12) & 7);
        break;
    case 4: case 59: case 63: {
        uint32_t x5 = (insn >> 1) & 31, xo = (insn >> 1) & 0x3FF;
        char fmt = 0;
        if (op == 4 && (x5 == 6 || x5 == 7)) {
            uint32_t x6 = (insn >> 1) & 63;
            P("%s f%u, r%u, r%u, %u, qr%u", x6 == 6 ? "psq_lx" : x6 == 7 ? "psq_stx" : x6 == 38 ? "psq_lux" : "psq_stux",
              d, a, b, (insn >> 10) & 1, (insn >> 7) & 7);
            break;
        }
        const char* nm = (op == 59 || x5 >= 16 || (op == 4 && x5 >= 10)) ? fp_a_name(op, x5, &fmt) : NULL;
        if (nm) {
            switch (fmt) {
            case 'b': P("%s%s f%u, f%u, f%u", nm, dot, d, a, b); break;
            case 'c': P("%s%s f%u, f%u, f%u", nm, dot, d, a, RC); break;
            case 'm': P("%s%s f%u, f%u, f%u, f%u", nm, dot, d, a, RC, b); break;
            default: P("%s%s f%u, f%u", nm, dot, d, b); break;
            }
            break;
        }
        static const struct { uint16_t xo; uint8_t op; char fmt; const char* n; } X[] = {
            {0, 63, 'C', "fcmpu"},    {32, 63, 'C', "fcmpo"},     {12, 63, 'B', "frsp"},     {14, 63, 'B', "fctiw"},
            {15, 63, 'B', "fctiwz"},  {40, 63, 'B', "fneg"},      {72, 63, 'B', "fmr"},      {136, 63, 'B', "fnabs"},
            {264, 63, 'B', "fabs"},   {583, 63, 'D', "mffs"},     {711, 63, 'F', "mtfsf"},   {134, 63, 'I', "mtfsfi"},
            {38, 63, 'b', "mtfsb1"},  {70, 63, 'b', "mtfsb0"},    {64, 63, 'c', "mcrfs"},    {0, 4, 'C', "ps_cmpu0"},
            {32, 4, 'C', "ps_cmpo0"}, {64, 4, 'C', "ps_cmpu1"},   {96, 4, 'C', "ps_cmpo1"},  {40, 4, 'B', "ps_neg"},
            {72, 4, 'B', "ps_mr"},    {136, 4, 'B', "ps_nabs"},   {264, 4, 'B', "ps_abs"},   {528, 4, 'b', "ps_merge00"},
            {560, 4, 'b', "ps_merge01"}, {592, 4, 'b', "ps_merge10"}, {624, 4, 'b', "ps_merge11"}, {1014, 4, 'r', "dcbz_l"},
        };
        for (unsigned i = 0; i < sizeof X / sizeof X[0]; i++)
            if (X[i].xo == xo && X[i].op == op) {
                switch (X[i].fmt) {
                case 'C': P("%s cr%u, f%u, f%u", X[i].n, CRFD, a, b); break;
                case 'B': P("%s%s f%u, f%u", X[i].n, dot, d, b); break;
                case 'b': P("%s f%u, f%u, f%u", X[i].n, d, a, b); break;
                case 'D': P("%s%s f%u", X[i].n, dot, d); break;
                case 'F': P("mtfsf%s 0x%02X, f%u", dot, (insn >> 17) & 0xFF, b); break;
                case 'I': P("mtfsfi%s cr%u, %u", dot, CRFD, (insn >> 12) & 0xF); break;
                case 'c': P("mcrfs cr%u, cr%u", CRFD, CRFS); break;
                case 'r': P("%s r%u, r%u", X[i].n, a, b); break;
                default: P("%s%s %u", X[i].n, dot, d); break;
                }
                return buf;
            }
        P(".word 0x%08X", insn);
        break;
    }
    default: P(".word 0x%08X", insn); break;
    }
#undef P
    return buf;
}
