/* RKO (21/10/26 22:34) — T5.72: OSReport del SDK y el vsprintf de MSL en el port, desde el asm del DOL (MSL_C/printf.c,
 * 0x80190BA0-0x80192AFC, y MSL_C/ansi_fp.c, 0x8018F0D8-0x8018FCF0; decomp propio, sin copiar de ninguna otra fuente).
 *
 * - msl_vsprintf / msl_sprintf: el formateador del juego (__pformatter con __StringWrite). Hasta T5.71 GLIB_DPrintf y
 *   print_text_to_screen usaban el vsprintf del host, que no es el de la consola: con %s NULL el host escribe «(null)» y
 *   MSL nada; los %f/%e/%g de MSL convierten con su propia aritmética decimal (__num2dec: 32 cifras con redondeo a la
 *   par en cada producto de __timesdec) y después redondean con round_decimal; anchura > 509 o precisión que no cabe en
 *   512 B → MSL escribe el resto del formato tal cual y para; conversiones desconocidas, igual; %p = %#.8lx, etc.
 * - OSReport (SDK, 0x80167898): en la consola, va_start + vprintf a la UART. En el port solo escribe en stderr con
 *   SCON4_OSREPORT=1 (cualquier valor que no sea vacío ni «0») y no toca la RAM de consola (el vprintf de MSL sí cambia el
 *   FILE de stdout, __files+0x50: eso no se modela).
 *
 * Diferencias de plataforma (todas documentadas, sin efecto en el juego):
 * - La va_list es la del host. Los argumentos se leen con el tipo que el C del port pasa por la convención del port:
 *   enteros de 32 bits (int/u32) para d, i, o, u, x, X, c y el «*», también con «l» (en la consola long es de 32 bits), 64 bits para
 *   «ll», double para a/e/f/g (también con «L»: en MWCC long double = double) y punteros del host (char*, void*) para
 *   %s, %ls, %n y %p. El %p se marca en un byte de relleno del print_format (+0x6, que el asm deja sin iniciar) para
 *   leer un puntero y no un entero.
 * - %n escribe en big-endian (el dato está en RAM de consola, como todo lo que el juego pasa por puntero).
 * - %ls lee wchar_t de consola (u16 big-endian).
 * - En double2hex, las cifras de la mantisa salen de los bytes del double guardado en la pila (byte k/2 + 1): con
 *   precisión ≥ 16 el asm lee más allá del double (el resto del marco de double2hex y del llamador); aquí esos bytes
 *   valen 0, salvo el 8 (decform.style, que el asm pone a 0). El juego no usa %a.
 * - Con %ls y una cadena que no cabe en 512 B el asm no termina el búfer y strlen lee la pila; aquí el búfer lleva
 *   ceros detrás.
 *
 * Validación: ppcdiff de cada función contra su asm (envoltorios con los nombres del DOL: build/t572/texto/pd/msl_pd.c =
 * este fichero + msl_pd_wrap.c), de sprintf, GLIB_DPrintf y print_text_to_screen con --va en baterías de formatos, y un
 * comparador aleatorio de sprintf contra el asm (build/t572/texto/fuzz/msl_fuzz.c). Las funciones son static (o msl_*) a
 * propósito: no sustituyen a los stubs del DOL (guest_vsprintf…), así el modo híbrido sigue interpretando el asm de MSL
 * cuando lo llama otro asm (con la va_list de PPC). */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "guest/gmem.h"
#include "guest/ppcint.h"

extern u8 lbl_80217E78[];               /* __ctype_map de MSL (.data): 0x10 = cifra, 0x80 = mayúscula */
#define MSL_WEMPTY 0x80276B70u          /* @wstringBase0 (.sdata): L"" para %ls con NULL */
#define MSL_NULLSTR 0x80205510u         /* @stringBase0 de printf.c (.rodata): "" para %s con NULL, seguido de "-INF"…:
                                         * con %#s o un «0» delante de un signo, el asm sigue leyendo esos bytes */

/* print_format de printf.c (0x10 B; __pformatter lo copia antes de cada conversión: «por valor») */
typedef struct DISC_STRUCT MslFmt {
    u8 just;        /* +0x0: 0 izquierda («-»), 1 derecha, 2 rellena con ceros («0») */
    u8 sign;        /* +0x1: 0 solo «-», 1 «+», 2 « » */
    u8 precset;     /* +0x2: precisión explícita */
    u8 alt;         /* +0x3: «#» */
    u8 size;        /* +0x4: 0, 1 hh, 2 h, 3 l, 4 ll, 5 L, 6 ancho (wchar_t) */
    u8 conv;        /* +0x5: conversión; 0xFF = formato erróneo */
    u8 hostp;       /* +0x6: relleno en el asm; aquí 1 = venía de %p (solo port) */
    u8 pad7;
    s32 width;      /* +0x8 */
    s32 prec;       /* +0xC */
} MslFmt;

/* decimal de ansi_fp.c (0x2A B): text son cifras 0-9 (o 'I'/'N' en inf/NaN) hasta que __num2dec las pasa a ASCII */
typedef struct DISC_STRUCT MslDec {
    s8 sign;        /* +0x0 */
    u8 pad1;
    s16 exp;        /* +0x2 */
    u8 len;         /* +0x4 */
    u8 text[36];    /* +0x5 */
    u8 pad2;
} MslDec;

typedef struct DISC_STRUCT MslDecform {
    u8 style;
    u8 pad1;
    s16 digits;     /* +0x2 */
} MslDecform;

typedef void* (*MslWriteProc)(void* ctx, const char* s, u32 n);

static u64 msl_bits(f64 d) {
    u64 u;
    memcpy(&u, &d, 8);
    return u;
}
static f64 msl_dbl(u64 u) {
    f64 d;
    memcpy(&d, &u, 8);
    return d;
}

/* ---- ansi_fp.c ---- */

/* __count_trailing_zerol (0x8018FC80): búsqueda binaria de los ceros por la derecha (32 con x = 0) */
static u32 msl_ctz(u32 x) {
    s32 left = 32, step = 16, sh = 16;
    u32 n = 0, mask = 0xFFFFu;

    while (left != 0) {
        if ((x & mask) == 0) {
            n += (u32)sh;
            x = PPC_SRW(x, (u32)sh);
            left -= sh;
        } else if (mask == 1) {
            break;
        }
        if (step > 1) step /= 2;
        if (mask > 1) {
            mask = PPC_SRW(mask, (u32)step);
            sh -= step;
        }
    }
    return n;
}

/* __ull2dec (0x8018FB70): entero sin signo de 64 bits → decimal exacto */
static void msl_ull2dec(MslDec* d, u64 v) {
    u8* t = (u8*)d + 5;
    u8 *p, *q, c;

    d->sign = 0;
    if (v == 0) {
        d->exp = 0;
        d->len = 1;
        t[0] = 0;
        return;
    }
    d->len = 0;
    while (v != 0) {
        u8 k = d->len;

        d->len = (u8)(k + 1);
        t[k] = (u8)(v % 10u);
        v /= 10u;
    }
    p = t;
    q = t + d->len;
    for (;;) {
        q--;
        if (!(p < q)) break;
        c = *p;
        *p = *q;
        p++;
        *q = c;
    }
    d->exp = (s16)(d->len - 1);
}

/* __str2dec (0x8018F7F8): cadena de cifras ASCII → decimal de hasta 36 cifras. El asm compara el carácter 37 (no su
 * valor) con 5, así que con cualquier cifra detrás redondea: arriba si queda algo distinto de '0', si no a la par. */
static void msl_str2dec(MslDec* d, const char* s, s16 e) {
    u8* raw = (u8*)d;
    s32 i = 0;
    const char* r;
    u8* p;

    d->exp = e;
    d->sign = 0;
    while (i < 36 && (s8)*s != 0) {
        raw[5 + i] = (u8)((u8)*s - 0x30);
        s++;
        i++;
    }
    d->len = (u8)i;
    if ((s8)*s == 0) return;
    if ((s8)*s < 5) return;
    for (r = s + 1; (s8)*r != 0; r++)
        if ((s8)*r != 0x30) goto up;
    if ((raw[4 + i] & 1) == 0) return;   /* cifra 36 (con i = 0, el byte de len) */
up:
    p = raw + 5 + (d->len - 1);
    for (;;) {
        if (*p < 9) {
            *p = (u8)(*p + 1);
            return;
        }
        if (p == raw + 5) {
            *p = 1;
            d->exp = (s16)(d->exp + 1);
            return;
        }
        *p = 0;
        p--;
    }
}

/* __timesdec (0x8018F8E4): producto de dos decimales, columna a columna desde la cifra menos significativa, recortado a
 * 36 cifras con redondeo a la par. El búfer del asm (r1+0x8, ~0x50 B) basta para longitudes ≤ 36; aquí es mayor para
 * que unas longitudes imposibles no pisen la pila del host (en la consola pisarían el marco). */
static void msl_timesdec(MslDec* res, const MslDec* x, const MslDec* y) {
    u8 buf[0x210];
    const u8* xr = (const u8*)x;
    const u8* yr = (const u8*)y;
    u8* rr = (u8*)res;
    u32 acc = 0;
    s32 i = (s32)x->len + ((s32)y->len - 1);
    u8* ip = buf + (i + 1);
    u8* end = ip;
    s32 k;

    res->sign = 0;
    while (i > 0) {
        s32 ky = (s32)y->len - 1;
        s32 kx = i - ky - 1;
        s32 n;
        const u8 *px, *py;

        if (kx < 0) {
            kx = 0;
            ky = i - 1;
        }
        px = xr + 5 + kx;
        py = yr + 5 + ky;
        n = ky + 1;
        if (n > (s32)x->len - kx) n = (s32)x->len - kx;
        for (; n > 0; n--) acc += (u32)*px++ * (u32)*py--;
        *--ip = (u8)(acc % 10u);
        acc /= 10u;
        i--;
    }
    res->exp = (s16)(x->exp + y->exp);
    if (acc != 0) {
        *--ip = (u8)acc;
        res->exp = (s16)(res->exp + 1);
    }
    for (k = 0; k < 36 && ip < end; k++) rr[5 + k] = *ip++;
    res->len = (u8)k;
    if (ip < end && *ip >= 5) {
        if (*ip == 5) {
            const u8* q;

            for (q = ip + 1; q < end; q++)
                if (*q != 0) goto up;
            if ((ip[-1] & 1) == 0) return;
        }
    up:;
        {
            u8* p = rr + 5 + (res->len - 1);

            for (;;) {
                if (*p < 9) {
                    *p = (u8)(*p + 1);
                    return;
                }
                if (p == rr + 5) {
                    *p = 1;
                    res->exp = (s16)(res->exp + 1);
                    return;
                }
                *p = 0;
                p--;
            }
        }
    }
}

/* __two_exp (0x8018F4B8): 2^e en decimal. Tabla de @466 para -64, -53, -32, -16 y -8…8; el resto, 2^(e/2) al cuadrado
 * (e/2 truncado hacia 0) y, si e es impar, ×2 (e > 0) o ×0,5 (e ≤ 0). Las cadenas son las de @stringBase0 (.rodata
 * 0x80205430). */
static void msl_two_exp(MslDec* res, s16 e16) {
    s32 e = e16;

    switch ((u32)(e + 64)) {
    case 0:  msl_str2dec(res, "542101086242752217003726400434970855712890625", -20); return;
    case 11: msl_str2dec(res, "11102230246251565404236316680908203125", -16); return;
    case 32: msl_str2dec(res, "23283064365386962890625", -10); return;
    case 48: msl_str2dec(res, "152587890625", -5); return;
    case 56: msl_str2dec(res, "390625", -3); return;
    case 57: msl_str2dec(res, "78125", -3); return;
    case 58: msl_str2dec(res, "15625", -2); return;
    case 59: msl_str2dec(res, "3125", -2); return;
    case 60: msl_str2dec(res, "625", -2); return;
    case 61: msl_str2dec(res, "125", -1); return;
    case 62: msl_str2dec(res, "25", -1); return;
    case 63: msl_str2dec(res, "5", -1); return;
    case 64: msl_str2dec(res, "1", 0); return;
    case 65: msl_str2dec(res, "2", 0); return;
    case 66: msl_str2dec(res, "4", 0); return;
    case 67: msl_str2dec(res, "8", 0); return;
    case 68: msl_str2dec(res, "16", 1); return;
    case 69: msl_str2dec(res, "32", 1); return;
    case 70: msl_str2dec(res, "64", 1); return;
    case 71: msl_str2dec(res, "128", 2); return;
    case 72: msl_str2dec(res, "256", 2); return;
    default: {
        MslDec t, c, k;

        msl_two_exp(&t, (s16)(e / 2));
        msl_timesdec(res, &t, &t);
        if (e & 1) {
            c = *res;
            if (e16 > 0) {
                msl_str2dec(&k, "2", 0);
                msl_timesdec(res, &c, &k);
            } else {
                msl_str2dec(&k, "5", -1);
                msl_timesdec(res, &c, &k);
            }
        }
        return;
    }
    }
}

/* frexp de MSL (fdlibm, 0x801961D8): mantisa en [0,5, 1) y exponente; 0, inf y NaN tal cual */
static f64 msl_frexp(f64 x, s32* e) {
    u64 b = msl_bits(x);
    u32 hx = (u32)(b >> 32), ix = hx & 0x7FFFFFFFu, lx = (u32)b;

    *e = 0;
    if ((s32)ix >= 0x7FF00000 || (ix | lx) == 0) return x;
    if ((s32)ix < 0x00100000) {           /* subnormal: × 2^54 (exacto) */
        x = x * 18014398509481984.0;
        b = msl_bits(x);
        hx = (u32)(b >> 32);
        ix = hx & 0x7FFFFFFFu;
        *e = -54;
    }
    *e = *e + ((s32)ix >> 20) - 0x3FE;
    hx = (hx & 0x800FFFFFu) | 0x3FE00000u;
    return msl_dbl((u64)hx << 32 | (u32)b);
}

/* clase de fpclassify según los bits: 1 NaN, 2 inf, 3 cero, 4 normal, 5 subnormal */
static s32 msl_fpclass(u64 b) {
    u32 hi = (u32)(b >> 32), e = hi & 0x7FF00000u;

    if (e == 0x7FF00000u) return ((hi & 0xFFFFFu) != 0 || (u32)b != 0) ? 1 : 2;
    if (e == 0) return ((hi & 0xFFFFFu) != 0 || (u32)b != 0) ? 5 : 3;
    return 4;
}

/* __num2dec_internal (0x8018F27C): double → decimal exacto (hasta 36 cifras): mantisa sin los ceros de la derecha (entero
 * de 53 bits como mucho, __ull2dec) por 2^(exponente) (__two_exp). ldexp + modf + __cvt_dbl_usll del asm dan ese mismo
 * entero (todo exacto): aquí se saca de los bits de la mantisa de frexp. */
static void msl_num2dec_internal(MslDec* d, f64 x) {
    u64 b = msl_bits(x), fb;
    s8 sign = (s8)(b >> 63);
    MslDec p2, id;
    f64 fr;
    s32 ex;
    u32 lo, ctz;
    s16 nb;

    if (x == 0.0) {
        d->sign = sign;
        d->exp = 0;
        d->len = 1;
        d->text[0] = 0;
        return;
    }
    if (msl_fpclass(b) <= 2) {
        d->sign = sign;
        d->exp = 0;
        d->len = 1;
        d->text[0] = msl_fpclass(b) == 1 ? 'N' : 'I';
        return;
    }
    if (sign) x = -x;
    fr = msl_frexp(x, &ex);
    fb = msl_bits(fr);
    lo = (u32)fb;
    if (lo != 0) ctz = msl_ctz(lo);
    else ctz = msl_ctz((u32)(fb >> 32) | 0x100000u) + 32;
    nb = (s16)(0x35 - (s32)ctz);
    msl_two_exp(&p2, (s16)(ex - nb));
    msl_ull2dec(&id, ((fb & 0x000FFFFFFFFFFFFFull) | 0x0010000000000000ull) >> ctz);
    msl_timesdec(d, &id, &p2);
    d->sign = sign;
}

/* __num2dec (0x8018F0D8): decimal con f->digits cifras (máx. 36) redondeadas a la par, rellenas con ceros, exp de la
 * última cifra y cifras en ASCII. Inf y NaN ('I'/'N') salen tal cual. */
static void msl_num2dec(const MslDecform* f, f64 x, MslDec* d) {
    s16 dig = f->digits;
    u8* raw = (u8*)d;
    u8* t = raw + 5;
    s32 n, r, k;

    msl_num2dec_internal(d, x);
    if (t[0] > 9) return;
    if (dig > 36) dig = 36;
    n = dig;
    if (n > 0 && n < (s32)d->len) {
        u8* q = raw + n;

        if (q[5] > 5) {
            r = 1;
        } else if (q[5] < 5) {
            r = -1;
        } else {
            u8* a = q + 6;
            u8* z = raw + d->len + 5;

            for (; a < z; a++) {
                if (*a != 0) {
                    r = 1;
                    goto decided;
                }
            }
            r = (q[4] & 1) ? 1 : -1;
        }
    decided:
        d->len = (u8)n;
        if (r >= 0) {
            u8* p = t + (n - 1);

            for (;;) {
                if (*p < 9) {
                    *p = (u8)(*p + 1);
                    break;
                }
                if (p == t) {
                    *p = 1;
                    d->exp = (s16)(d->exp + 1);
                    break;
                }
                *p = 0;
                p--;
            }
        }
    }
    while ((s32)d->len < n) {
        u8 l = d->len;

        d->len = (u8)(l + 1);
        t[l] = 0;
    }
    d->exp = (s16)(d->exp - (d->len - 1));
    for (k = 0; k < (s32)d->len; k++) t[k] = (u8)(t[k] + 0x30);
}

/* ---- printf.c ---- */

/* round_decimal (0x80191C98): deja n cifras ASCII redondeando (5 exacto → a la par) y quita los ceros que queden a la
 * derecha; n < 0 o sin cifras → "0" con exp 0; acarreo hasta el principio → "1" con exp + 1. Con n = 0 y un 5 exacto,
 * la «cifra anterior» que mira el asm es el byte de len. */
static void msl_round_decimal(MslDec* d, s32 n) {
    u8* raw = (u8*)d;
    u8* q;
    s32 c, carry;

    if (n < 0) goto zero;
    if (n >= (s32)d->len) return;
    q = raw + 5 + n;
    c = (s8)(u8)(q[0] - 0x30);
    if (c == 5) {
        u8* z = raw + 5 + d->len;

        do {
            z--;
        } while (z > q && *z == 0x30);
        carry = z == q ? (q[-1] & 1) : 1;
    } else {
        carry = c > 5;
    }
    while (n != 0) {
        s32 v;

        q--;
        v = (s8)(u8)(*q + carry - 0x30);
        carry = v > 9;
        if (carry || v == 0) {
            n--;
            continue;
        }
        *q = (u8)(v + 0x30);
        break;
    }
    if (carry) {
        d->exp = (s16)(d->exp + 1);
        d->len = 1;
        raw[5] = 0x31;
        return;
    }
    if (n == 0) goto zero;
    d->len = (u8)n;
    return;
zero:
    d->exp = 0;
    d->len = 1;
    raw[5] = 0x30;
}

/* long2str (0x801923D8): entero de 32 bits hacia atrás desde end (end[-1] = 0). d/i con signo; o/u/x/X sin signo y sin
 * «+»/« » (f->sign = 0 en la copia). En el caso por defecto (otra conversión, inalcanzable desde __pformatter) el asm
 * divide por un r0 sin iniciar; aquí por 10. */
static char* msl_long2str(s32 num, char* end, MslFmt* f) {
    char* p = end - 1;
    s32 minus = 0, cnt = 0;
    u32 base = 10, v = (u32)num;

    end[-1] = 0;
    if (num == 0 && f->prec == 0 && (f->alt == 0 || f->conv != 'o')) return p;
    switch (f->conv) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            v = 0u - v;
            minus = 1;
        }
        break;
    case 'o':
        f->sign = 0;
        base = 8;
        break;
    case 'u':
        f->sign = 0;
        base = 10;
        break;
    case 'x':
    case 'X':
        f->sign = 0;
        base = 16;
        break;
    default:
        break;
    }
    do {
        u32 dg = v - PPC_DIVWU(v, base) * base;

        v = PPC_DIVWU(v, base);
        if ((s32)dg < 10) dg += 0x30;
        else if (f->conv == 'x') dg += 0x57;
        else dg += 0x37;
        *--p = (char)dg;
        cnt++;
    } while (v != 0);
    if (base == 8 && f->alt != 0 && *p != '0') {
        *--p = '0';
        cnt++;
    }
    if (f->just == 2) {
        f->prec = f->width;
        if (minus != 0 || f->sign != 0) f->prec = f->prec - 1;
        if (base == 16 && f->alt != 0) f->prec = f->prec - 2;
    }
    if ((s32)((u32)f->prec + (u32)(end - p)) > 0x1FD) return NULL;
    while (cnt < f->prec) {
        *--p = '0';
        cnt++;
    }
    if (base == 16 && f->alt != 0) {
        p[-1] = (char)f->conv;
        p -= 2;
        *p = '0';
    }
    if (minus != 0) *--p = '-';
    else if (f->sign == 1) *--p = '+';
    else if (f->sign == 2) *--p = ' ';
    return p;
}

/* longlong2str (0x801920FC): lo mismo con 64 bits (__mod2u/__div2u). Por defecto (inalcanzable) el asm usa r28:r29 sin
 * iniciar como base; aquí 10. */
static char* msl_longlong2str(u64 num, char* end, MslFmt* f) {
    char* p = end - 1;
    s32 minus = 0, cnt = 0;
    u64 base = 10;

    end[-1] = 0;
    if (num == 0 && f->prec == 0 && (f->alt == 0 || f->conv != 'o')) return p;
    switch (f->conv) {
    case 'd':
    case 'i':
        base = 10;
        if ((s64)num < 0) {
            num = 0ull - num;
            minus = 1;
        }
        break;
    case 'o':
        f->sign = 0;
        base = 8;
        break;
    case 'u':
        f->sign = 0;
        base = 10;
        break;
    case 'x':
    case 'X':
        f->sign = 0;
        base = 16;
        break;
    default:
        break;
    }
    do {
        u32 dg = (u32)(num % base);

        num = num / base;
        if ((s32)dg < 10) dg += 0x30;
        else if (f->conv == 'x') dg += 0x57;
        else dg += 0x37;
        *--p = (char)dg;
        cnt++;
    } while (num != 0);
    if (base == 8 && f->alt != 0 && *p != '0') {
        *--p = '0';
        cnt++;
    }
    if (f->just == 2) {
        f->prec = f->width;
        if (minus != 0 || f->sign != 0) f->prec = f->prec - 1;
        if (base == 16 && f->alt != 0) f->prec = f->prec - 2;
    }
    if ((s32)((u32)f->prec + (u32)(end - p)) > 0x1FD) return NULL;
    while (cnt < f->prec) {
        *--p = '0';
        cnt++;
    }
    if (base == 16 && f->alt != 0) {
        p[-1] = (char)f->conv;
        p -= 2;
        *p = '0';
    }
    if (minus != 0) *--p = '-';
    else if (f->sign == 1) *--p = '+';
    else if (f->sign == 2) *--p = ' ';
    return p;
}

static int msl_isupper(u8 c) { return (lbl_80217E78[c] & 0x80) != 0; }
static int msl_isdigit(u8 c) { return (lbl_80217E78[c] & 0x10) != 0; }

/* double2hex (0x80191DC4): %a/%A: "0x1." + prec cifras hex de la mantisa + "p" + exponente sin sesgo con signo. Siempre
 * "1." (también con 0 y subnormales); inf/NaN como float2str pero con la mayúscula según conv == 'A'. */
static char* msl_double2hex(f64 x, char* end, MslFmt* f) {
    u8 xb[8];
    MslDecform df;
    MslDec dec;
    MslFmt ef;
    u64 b = msl_bits(x);
    char* p;
    s32 k, ex;

    for (k = 0; k < 8; k++) xb[k] = (u8)(b >> (56 - 8 * k));
    if (f->prec > 0x1FD) return NULL;
    df.style = 0;
    df.pad1 = 0;
    df.digits = 0x20;
    msl_num2dec(&df, x, &dec);
    if (dec.text[0] == 'I') {
        if (xb[0] & 0x80) {
            p = end - 5;
            strcpy(p, f->conv == 'A' ? "-INF" : "-inf");
        } else {
            p = end - 4;
            strcpy(p, f->conv == 'A' ? "INF" : "inf");
        }
        return p;
    }
    if (dec.text[0] == 'N') {
        if (xb[0] & 0x80) {
            p = end - 5;
            strcpy(p, f->conv == 'A' ? "-NAN" : "-nan");
        } else {
            p = end - 4;
            strcpy(p, f->conv == 'A' ? "NAN" : "nan");
        }
        return p;
    }
    ex = (s32)(((u32)xb[0] << 8 | xb[1]) >> 4 & 0x7FFu) - 0x3FF;
    memset(&ef, 0, sizeof ef);
    ef.just = 1;
    ef.sign = 1;
    ef.conv = 'd';
    ef.width = 0;
    ef.prec = 1;
    p = msl_long2str(ex, end, &ef);
    *--p = f->conv == 'a' ? 'p' : 'P';
    for (k = f->prec; k >= 1; k--) {
        s32 idx = k / 2 + 1;
        u8 by = idx < 8 ? xb[idx] : 0;   /* 8: decform.style (0); más allá, la pila del asm (ver cabecera) */
        s8 nb = (k % 2 != 0) ? (s8)(by & 0xF) : (s8)((by >> 4) & 0xF);
        char c;

        if (nb < 10) c = (char)(nb + 0x30);
        else if (f->conv == 'a') c = (char)(nb + 0x57);
        else c = (char)(nb + 0x37);
        *--p = c;
    }
    if (f->prec != 0 || f->alt != 0) *--p = '.';
    p[-1] = '1';
    p -= 2;
    *p = f->conv == 'a' ? 'x' : 'X';
    *--p = '0';
    if (xb[0] & 0x80) *--p = '-';
    else if (f->sign == 1) *--p = '+';
    else if (f->sign == 2) *--p = ' ';
    return p;
}

/* float2str (0x801915AC): %e/%f/%g (y en mayúsculas) hacia atrás desde end, con __num2dec a 32 cifras, sin los ceros de
 * la derecha, y round_decimal a la precisión. %g elige e si exp < -4 o exp ≥ prec (y cambia f->conv y f->prec de la
 * copia). NULL si no cabe (> 509). */
static char* msl_float2str(f64 x, char* end, MslFmt* f) {
    MslDecform df;
    MslDec dec;
    u8* t = (u8*)&dec + 5;
    char* p;
    u8* q;
    s32 nf, ni, k;

    if (f->prec > 0x1FD) return NULL;
    df.style = 0;
    df.pad1 = 0;
    df.digits = 0x20;
    msl_num2dec(&df, x, &dec);
    q = t + dec.len;
    while (dec.len > 1 && *--q == 0x30) {
        dec.len = (u8)(dec.len - 1);
        dec.exp = (s16)(dec.exp + 1);
    }
    switch (t[0]) {
    case 0x30:
        dec.exp = 0;
        break;
    case 'I':
        if (x < 0.0) {
            p = end - 5;
            strcpy(p, msl_isupper(f->conv) ? "-INF" : "-inf");
        } else {
            p = end - 4;
            strcpy(p, msl_isupper(f->conv) ? "INF" : "inf");
        }
        return p;
    case 'N':
        if (dec.sign != 0) {
            p = end - 5;
            strcpy(p, msl_isupper(f->conv) ? "-NAN" : "-nan");
        } else {
            p = end - 4;
            strcpy(p, msl_isupper(f->conv) ? "NAN" : "nan");
        }
        return p;
    default:
        break;
    }
    p = end - 1;
    dec.exp = (s16)(dec.len + dec.exp - 1);
    end[-1] = 0;
    switch (f->conv) {
    case 'g':
    case 'G':
        if ((s32)dec.len > f->prec) msl_round_decimal(&dec, f->prec);
        if (dec.exp < -4 || dec.exp >= f->prec) {
            if (f->alt != 0) f->prec = f->prec - 1;
            else f->prec = dec.len - 1;
            f->conv = f->conv == 'g' ? 'e' : 'E';
            goto e_style;
        }
        if (f->alt != 0) {
            f->prec = f->prec - (dec.exp + 1);
        } else {
            f->prec = dec.len - (dec.exp + 1);
            if (f->prec < 0) f->prec = 0;
        }
        goto f_style;
    case 'e':
    case 'E':
        goto e_style;
    case 'f':
    case 'F':
        goto f_style;
    default:
        return p;
    }

e_style:
    if ((s32)dec.len > f->prec + 1) msl_round_decimal(&dec, f->prec + 1);
    {
        s32 ev = dec.exp, nd = 0;
        char sc = '+';

        if (ev < 0) {
            ev = -ev;
            sc = '-';
        }
        while (ev != 0 || nd < 2) {
            nd++;
            *--p = (char)(ev % 10 + 0x30);
            ev /= 10;
        }
        p[-1] = sc;
        p -= 2;
        *p = (char)f->conv;
    }
    if ((s32)((u32)f->prec + (u32)(end - p)) > 0x1FD) return NULL;
    if ((s32)dec.len < f->prec + 1) {
        k = f->prec + 2 - dec.len;
        while (--k != 0) *--p = '0';
    }
    k = dec.len;
    q = t + k;
    while (--k != 0) *--p = (char)*--q;
    if (f->prec != 0 || f->alt != 0) *--p = '.';
    *--p = (char)t[0];
    goto sign;

f_style:
    nf = dec.len - dec.exp - 1;
    if (nf < 0) nf = 0;
    if (nf > f->prec) {
        msl_round_decimal(&dec, dec.len - (nf - f->prec));
        nf = dec.len - dec.exp - 1;
        if (nf < 0) nf = 0;
    }
    ni = dec.exp + 1;
    if (ni < 0) ni = 0;
    if (ni + nf > 0x1FD) return NULL;
    q = t + dec.len;
    for (k = 0; k < f->prec - nf; k++) *--p = '0';
    for (k = 0; k < nf && k < (s32)dec.len; k++) *--p = (char)*--q;
    for (; k < nf; k++) *--p = '0';
    if (f->prec != 0 || f->alt != 0) *--p = '.';
    if (ni != 0) {
        for (k = 0; k < ni - (s32)dec.len; k++) *--p = '0';
        for (; k < ni; k++) *--p = (char)*--q;
    } else {
        *--p = '0';
    }

sign:
    if (dec.sign != 0) *--p = '-';
    else if (f->sign == 1) *--p = '+';
    else if (f->sign == 2) *--p = ' ';
    return p;
}

/* parse_format (0x801925F8): s apunta al '%'. Flags (- + espacio # 0), anchura (o *, negativa = izquierda), precisión
 * (o *, negativa = sin precisión), tamaño (h hh l ll L) y conversión, con los valores por defecto y los errores (0xFF)
 * de cada una. Devuelve el carácter siguiente a la conversión. */
static const char* msl_parse_format(const char* s, va_list* ap, MslFmt* out) {
    MslFmt f;
    const char* p = s + 1;
    s32 c = (s8)s[1];
    s32 more;

    memset(&f, 0, sizeof f);
    f.just = 1;
    if (c == '%') {
        f.conv = (u8)c;
        *out = f;
        return p + 1;
    }
    for (;;) {
        more = 1;
        switch (c) {
        case '-': f.just = 0; break;
        case '+': f.sign = 1; break;
        case ' ': if (f.sign != 1) f.sign = 2; break;
        case '#': f.alt = 1; break;
        case '0': if (f.just != 0) f.just = 2; break;
        default: more = 0; break;
        }
        if (!more) break;
        c = (s8)*++p;
    }
    if (c == '*') {
        s32 w = va_arg(*ap, int);

        f.width = w;
        if (w < 0) {
            f.just = 0;
            f.width = (s32)(0u - (u32)w);
        }
        c = (s8)*++p;
    } else {
        while (msl_isdigit((u8)c)) {
            f.width = (s32)((u32)c + (u32)f.width * 10u - 0x30u);
            c = (s8)*++p;
        }
    }
    if (f.width > 0x1FD) {
        f.conv = 0xFF;
        *out = f;
        return p + 1;
    }
    if (c == '.') {
        f.precset = 1;
        c = (s8)*++p;
        if (c == '*') {
            s32 pr = va_arg(*ap, int);

            f.prec = pr;
            if (pr < 0) f.precset = 0;
            c = (s8)*++p;
        } else {
            while (msl_isdigit((u8)c)) {
                f.prec = (s32)((u32)c + (u32)f.prec * 10u - 0x30u);
                c = (s8)*++p;
            }
        }
    }
    more = 1;
    switch (c) {
    case 'h':
        f.size = 2;
        if ((s8)p[1] == 'h') {
            f.size = 1;
            p++;
        }
        break;
    case 'l':
        f.size = 3;
        if ((s8)p[1] == 'l') {
            f.size = 4;
            p++;
        }
        break;
    case 'L':
        f.size = 5;
        break;
    default:
        more = 0;
        break;
    }
    if (more) c = (s8)*++p;
    f.conv = (u8)c;
    switch (c) {
    case 'd':
    case 'i':
    case 'o':
    case 'u':
    case 'x':
    case 'X':
        if (f.size == 5) f.conv = 0xFF;
        else if (f.precset == 0) f.prec = 1;
        else if (f.just == 2) f.just = 1;
        break;
    case 'f':
    case 'F':
        if (f.size == 2 || f.size == 4) f.conv = 0xFF;
        else if (f.precset == 0) f.prec = 6;
        break;
    case 'a':
    case 'A':
        if (f.precset == 0) f.prec = 13;
        if (f.size == 2 || f.size == 4 || f.size == 1) f.conv = 0xFF;
        break;
    case 'g':
    case 'G':
        if (f.prec == 0) f.prec = 1;   /* y sigue como e */
        /* fallthrough */
    case 'e':
    case 'E':
        if (f.size == 2 || f.size == 4 || f.size == 1) f.conv = 0xFF;
        else if (f.precset == 0) f.prec = 6;
        break;
    case 'p':
        f.conv = 'x';
        f.alt = 1;
        f.size = 3;
        f.prec = 8;
        f.hostp = 1;
        break;
    case 'c':
        if (f.size == 3) f.size = 6;
        else if (f.precset != 0 || f.size != 0) f.conv = 0xFF;
        break;
    case 's':
        if (f.size == 3) f.size = 6;
        else if (f.size != 0) f.conv = 0xFF;
        break;
    case 'n':
        if (f.size == 5) f.conv = 0xFF;
        break;
    default:
        f.conv = 0xFF;
        break;
    }
    *out = f;
    return p + 1;
}

/* unicode_to_UTF8 (0x8019069C) */
static s32 msl_utf8(char* s, u16 wc) {
    static const u8 lead[4] = {0x00, 0x00, 0xC0, 0xE0};   /* @41 (.sdata2 0x8027B810) */
    u32 w = wc;
    s32 n;
    char* p;

    if (s == NULL) return 0;
    n = w < 0x80 ? 1 : w < 0x800 ? 2 : 3;
    p = s + n;
    switch (n) {
    case 3:
        *--p = (char)((w & 0x3F) | 0x80);
        w = (w >> 6) & 0x3FF;
        /* fallthrough */
    case 2:
        *--p = (char)((w & 0x3F) | 0x80);
        w = (w >> 6) & 0x3FF;
        /* fallthrough */
    case 1:
        p[-1] = (char)(w | lead[n]);
        break;
    default:
        break;
    }
    return n;
}

/* wcstombs (0x801905FC) sobre wchar_t de consola (u16 big-endian) */
static s32 msl_wcstombs(char* dst, const u8* src, u32 n) {
    u32 cnt = 0;
    char tmp[8];
    s32 k;

    if (dst == NULL || src == NULL) return 0;
    memset(tmp, 0, sizeof tmp);
    while (cnt <= n) {
        u16 wc = (u16)((u32)src[0] << 8 | src[1]);

        if (wc == 0) {
            dst[cnt] = 0;
            break;
        }
        src += 2;
        k = msl_utf8(tmp, wc);
        if (cnt + (u32)k > n) break;
        {   /* strncpy(dst + cnt, tmp, k) */
            s32 j;

            for (j = 0; j < k && tmp[j] != 0; j++) dst[cnt + (u32)j] = tmp[j];
            for (; j < k; j++) dst[cnt + (u32)j] = 0;
        }
        cnt += (u32)k;
    }
    return (s32)cnt;
}

/* Marco de __pformatter (stwu r1, -0x2C0) con sus locales en el mismo orden: las conversiones se escriben hacia atrás
 * desde el final de buf y, con precisiones absurdas (%.500f de un número grande, %.509a), el asm se sale de buf por
 * abajo y pisa el print_format f y las copias (f.width/f.prec → relleno enorme) o, más abajo, el marco de float2str
 * (vuelve a 0x30303030 y revienta). Aquí pisa los mismos campos; lo que en la consola cae fuera del marco va a slack.
 * RKO (22/10/26 07:20) — T5.72: si solo pisa el byte bajo del LR guardado de float2str (+0x7 de este marco; p. ej. %.388f
 * de 7,6e238), la consola vuelve a otra instrucción de __pformatter (ahí, al caso de %a, que con su copia pisada acaba en
 * «formato erróneo»). Eso no se reproduce: el C sigue con f pisado y su relleno de ~8e8 B se sale de la RAM de consola y
 * revienta. Solo pasa con precisiones de cientos en e/f/g/a, que el juego no usa (el comparador de build/t572/texto/fuzz
 * las ejecuta aparte). */
typedef struct DISC_STRUCT MslPfFrame {
    u8 slack[0x400];
    u8 r1_0[8];       /* +0x0: cadena de marcos y LR del llamado */
    char sp[1];       /* +0x8: el espacio del relleno a la izquierda */
    char pad[1];      /* +0x9: carácter de relleno a la derecha (' ' o '0') */
    u8 r1_a[2];
    MslFmt c_dh;      /* +0xC: copia para double2hex */
    MslFmt c_f;       /* +0x1C: float2str */
    MslFmt c_ox;      /* +0x2C: long2str de o/u/x/X */
    MslFmt c_llox;    /* +0x3C: longlong2str de o/u/x/X */
    MslFmt c_di;      /* +0x4C: long2str de d/i */
    MslFmt c_lldi;    /* +0x5C: longlong2str de d/i */
    MslFmt f;         /* +0x6C: el formato de parse_format */
    char buf[0x200];  /* +0x7C: conversiones (hasta +0x27C) */
    u8 r1_27c[0x10];  /* +0x27C: sin uso (wcstombs puede escribir aquí su NUL) */
} MslPfFrame;

/* __pformatter (0x80190E38): recorre fmt, escribe los trozos literales con wp y cada conversión desde un búfer de 512 B
 * (las conversiones numéricas se escriben hacia atrás desde su final), con el relleno de anchura (ceros detrás del
 * signo con «0»). Un formato erróneo o una conversión que no cabe escriben el resto de fmt desde el '%' y terminan.
 * Devuelve los caracteres escritos o -1 si wp falla. */
static s32 msl_pformatter(MslWriteProc wp, void* ctx, const char* fmt, va_list* ap) {
    MslPfFrame fr;
    char* bend = fr.buf + 0x200;
    char* last = bend - 1;
    s32 count = 0, len, total;
    const char* pct;
    char* str;

    memset(&fr, 0, sizeof fr);
    fr.pad[0] = ' ';
    while ((s8)*fmt != 0) {
        pct = strchr(fmt, '%');
        if (pct == NULL) {
            len = (s32)strlen(fmt);
            count += len;
            if (len != 0 && wp(ctx, fmt, (u32)len) == NULL) return -1;
            return count;
        }
        len = (s32)(pct - fmt);
        count += len;
        if (len != 0 && wp(ctx, fmt, (u32)len) == NULL) return -1;
        fmt = msl_parse_format(pct, ap, &fr.f);
        switch (fr.f.conv) {
        case 'd':
        case 'i': {
            u32 v = 0;
            u64 vv = 0;

            if (fr.f.size == 3) v = va_arg(*ap, u32);
            else if (fr.f.size == 4) vv = va_arg(*ap, unsigned long long);
            else v = va_arg(*ap, u32);
            if (fr.f.size == 2) v = (u32)(s32)(s16)v;
            if (fr.f.size == 1) v = (u32)(s32)(s8)v;
            if (fr.f.size == 4) {
                fr.c_lldi = fr.f;
                str = msl_longlong2str(vv, bend, &fr.c_lldi);
            } else {
                fr.c_di = fr.f;
                str = msl_long2str((s32)v, bend, &fr.c_di);
            }
            if (str == NULL) goto bad;
            len = (s32)(last - str);
            break;
        }
        case 'o':
        case 'u':
        case 'x':
        case 'X': {
            u32 v = 0;
            u64 vv = 0;

            if (fr.f.size == 3) v = fr.f.hostp ? GA_RAW(va_arg(*ap, void*)) : va_arg(*ap, u32); /* T7.12b (A): GA_RAW, también con base variable */
            else if (fr.f.size == 4) vv = va_arg(*ap, unsigned long long);
            else v = va_arg(*ap, u32);
            if (fr.f.size == 2) v &= 0xFFFFu;
            if (fr.f.size == 1) v &= 0xFFu;
            if (fr.f.size == 4) {
                fr.c_llox = fr.f;
                str = msl_longlong2str(vv, bend, &fr.c_llox);
            } else {
                fr.c_ox = fr.f;
                str = msl_long2str((s32)v, bend, &fr.c_ox);
            }
            if (str == NULL) goto bad;
            len = (s32)(last - str);
            break;
        }
        case 'e':
        case 'E':
        case 'f':
        case 'F':
        case 'g':
        case 'G': {
            f64 d = va_arg(*ap, double);

            fr.c_f = fr.f;
            str = msl_float2str(d, bend, &fr.c_f);
            if (str == NULL) goto bad;
            len = (s32)(last - str);
            break;
        }
        case 'a':
        case 'A': {
            f64 d = va_arg(*ap, double);

            fr.c_dh = fr.f;
            str = msl_double2hex(d, bend, &fr.c_dh);
            if (str == NULL) goto bad;
            len = (s32)(last - str);
            break;
        }
        case 's':
            if (fr.f.size == 6) {
                const u8* w = va_arg(*ap, const u8*);

                if (w == NULL) w = DP(const u8, MSL_WEMPTY);
                if (msl_wcstombs(fr.buf, w, 0x200) < 0) goto bad;
                str = fr.buf;
            } else {
                str = va_arg(*ap, char*);
            }
            if (str == NULL) str = DP(char, MSL_NULLSTR);   /* "" (el host pondría «(null)») */
            if (fr.f.alt != 0) {
                len = (u8)*str++;              /* cadena de Pascal */
                if (fr.f.precset != 0 && len > fr.f.prec) len = fr.f.prec;
            } else if (fr.f.precset != 0) {
                const char* z;

                len = fr.f.prec;
                z = memchr(str, 0, (size_t)(u32)len);
                if (z != NULL) len = (s32)(z - str);
            } else {
                len = (s32)strlen(str);
            }
            break;
        case 'n': {
            u8* np = va_arg(*ap, u8*);

            switch (fr.f.size) {
            case 0:
            case 3: ((gs32*)np)->v = count; break;
            case 2: ((gs16*)np)->v = (s16)count; break;
            case 4:
                ((gs32*)(np + 4))->v = count;
                ((gs32*)np)->v = count >> 31;
                break;
            default: break;
            }
            continue;
        }
        case 'c':
            str = fr.buf;
            fr.buf[0] = (char)va_arg(*ap, int);
            len = 1;
            break;
        case '%':
            str = fr.buf;
            fr.buf[0] = '%';
            len = 1;
            break;
        default:
        bad:
            len = (s32)strlen(pct);
            count += len;
            if (len != 0 && wp(ctx, pct, (u32)len) == NULL) return -1;
            return count;
        }
        total = len;
        if (fr.f.just != 0) {
            fr.pad[0] = fr.f.just == 2 ? '0' : ' ';
            if ((*str == '+' || *str == '-' || *str == ' ') && fr.pad[0] == '0') {
                if (wp(ctx, str, 1) == NULL) return -1;
                str++;
                len--;
            }
            while (total < fr.f.width) {
                if (wp(ctx, fr.pad, 1) == NULL) return -1;
                total++;
            }
        }
        if (len != 0 && wp(ctx, str, (u32)len) == NULL) return -1;
        if (fr.f.just == 0) {
            while (total < fr.f.width) {
                fr.sp[0] = ' ';
                if (wp(ctx, fr.sp, 1) == NULL) return -1;
                total++;
            }
        }
        count += total;
    }
    return count;
}

/* __StringWrite (0x80190D74): copia como mucho max - pos (max = -1 en vsprintf: sin tope) */
typedef struct MslStr {
    char* buf;
    u32 max;
    u32 pos;
} MslStr;

static void* msl_strwrite(void* ctx, const char* s, u32 n) {
    MslStr* c = ctx;
    u32 k = c->pos + n > c->max ? c->max - c->pos : n;

    memcpy(c->buf + c->pos, s, k);
    c->pos += k;
    return (void*)1;
}

/* vsprintf (0x80190C80): __pformatter con __StringWrite y el NUL en s[resultado] (s[-2] si devolviera -1, como el asm) */
int msl_vsprintf(char* s, const char* fmt, va_list ap);
int msl_vsprintf(char* s, const char* fmt, va_list ap) {
    MslStr c;
    va_list aq;
    s32 r;

    c.buf = s;
    c.max = 0xFFFFFFFFu;
    c.pos = 0;
    va_copy(aq, ap);
    r = msl_pformatter(msl_strwrite, &c, fmt, &aq);
    va_end(aq);
    if (s != NULL) s[(u32)r < 0xFFFFFFFFu ? r : -2] = 0;
    return r;
}

/* sprintf (0x80190BA0) */
int msl_sprintf(char* s, const char* fmt, ...);
int msl_sprintf(char* s, const char* fmt, ...) {
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = msl_vsprintf(s, fmt, ap);
    va_end(ap);
    return r;
}

/* OSReport (SDK, 0x80167898): solo con SCON4_OSREPORT, a stderr con el formateador de MSL */
static void* msl_errwrite(void* ctx, const char* s, u32 n) {
    return fwrite(s, 1, n, (FILE*)ctx) == n ? ctx : NULL;
}

void OSReport(const char* fmt, ...);
void OSReport(const char* fmt, ...) {
    static int on = -1;
    va_list ap;

    if (on < 0) {
        const char* e = getenv("SCON4_OSREPORT");

        on = e != NULL && e[0] != 0 && strcmp(e, "0") != 0;
    }
    if (!on) return;
    va_start(ap, fmt);
    msl_pformatter(msl_errwrite, stderr, fmt, &ap);
    va_end(ap);
}

/* RKO (16/11/26 14:58) — T8.5 (B): OSRegisterVersion (0x8016599C, desde el asm): OSReport("%s\n", id) con el formato del DOL (lbl_80276A3C). La
 * llaman AIInit, ARInit, GXInit, CARDInit, DSPInit… en el arranque; como OSReport, muda sin SCON4_OSREPORT. */
void OSRegisterVersion(const char* id);
void OSRegisterVersion(const char* id) {
    OSReport(DP(const char, 0x80276A3Cu), id);
}

/* RKO (04/11/26 18:29) — T5.80 (P3): OSPanic (SDK, OSError.c, 0x80167918). En la consola: vprintf del mensaje con los argumentos,
 * OSReport(" in \"%s\" on line %d.\n"), la pila (16 marcos) y PPCHalt: la consola se para. En el port, el aserto del juego
 * (__assert → HSD_Panic → OSPanic, sysdolphin/baselib/debug.c) PARA la ejecución con un mensaje claro, con o sin
 * SCON4_OSREPORT y en los dos modos de UNIMPL: «OSPanic: MENSAJE in "FICHERO" on line N.» y la pila del host en stderr, y
 * abort() (SIGABRT, como GUEST_CRASH y el UNIMPL estricto; las pruebas de aborto lo esperan así). Hasta T5.80, __assert era
 * un stub: abortaba solo en el modo estricto y en el tolerante el juego seguía. Diferencia documentada: el mensaje se escribe
 * tal cual y no como formato (el único llamador del port, HSD_Panic, no pasa argumentos: en la consola, un % del mensaje
 * leería argumentos basura). El texto del aserto («assertion "…" failed») lo escribe __assert con OSReport: SCON4_OSREPORT=1. */
#include <execinfo.h>
#include <unistd.h>

void OSPanic(const char* file, int line, const char* msg, ...);
void OSPanic(const char* file, int line, const char* msg, ...) {
    void* bt[32];

    fprintf(stderr, "OSPanic: %s in \"%s\" on line %d.\n", msg ? msg : "", file ? file : "", line);
    fflush(stderr);
    backtrace_symbols_fd(bt, backtrace(bt, 32), STDERR_FILENO);
    abort();
}
