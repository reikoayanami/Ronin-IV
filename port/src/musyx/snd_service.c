/* RKO (19/11/26 10:01) — T8.13 (orq): esqueleto; C del port de musyx/snd_service.c (0x801FA184-0x801FA458): sndRand, sndSin, sndBSearch, sndSqrt, sndCos,
 * sndConvertMs/Ticks/2Ms. Dueño: C.
 * RKO (19/11/26 10:09) — T8.13 (C): el C de libs/musyx/src/musyx/runtime/snd_service.c (MIT) como guía, comprobado contra el asm de GNT4 instrucción a
 * instrucción. sndSqrt y sndCos son asm en libs/musyx (frsqrte + 3 Newton en doble; la serie de senos en pares de simple): aquí, la misma
 * secuencia de operaciones de Gekko con guest/ppcfp.h, operando a operando (frA/frC/frB deciden el NaN). sndBSearch llama al comparador
 * de consola con GFNCALL (los de synthdata.c tienen C; en el híbrido pueden ir al asm). Nada mira el interruptor (mx_port.h). */
#include "musyx/mx_port.h"
#include "musyx/mx_math.h"
#include "musyx/mx_synth.h"
#include "guest/ppcfp.h"
#include "guest/ppcint.h"

extern gu32 last_rnd;        /* .sdata, 1 al cargar el DOL */
extern gs16 sndSintab[1024]; /* .data: un cuarto de seno de 1024 pasos, 0..0x7FFF */

/* multiplicación lineal congruente; el asm devuelve los 16 bits de last_rnd >> 6 (extrwi 16, 10) */
u16 sndRand(void) {
    last_rnd.v *= 0xA8351D63u;
    return (u16)(last_rnd.v >> 6);
}

/* seno de un ángulo de 12 bits (4096 = una vuelta) desde el cuarto de tabla; el signo con neg + extsh */
s16 sndSin(u16 angle) {
    u32 a = angle & 0xFFFu;

    if (a < 0x400) return sndSintab[a].v;
    if (a < 0x800) return sndSintab[0x3FF - (a & 0x3FF)].v;
    if (a < 0xC00) return (s16)-sndSintab[a & 0x3FF].v;
    return (s16)-sndSintab[0x3FF - (a & 0x3FF)].v;
}

/* búsqueda binaria de libs/musyx (do-while: con num negativo da una vuelta, como el asm, que solo mira num == 0). Índices de 1 a num;
 * la mitad con srawi y la dirección base + len·(m − 1) en 32 bits (mullw, add). El comparador es una función de consola (r3 = clave,
 * r4 = elemento; devuelve s32: 0 = encontrado, < 0 = mirar abajo). */
void* sndBSearch(void* key, void* base, s32 num, s32 len, void* cmp) {
    s32 l, r, m, c;
    u32 ptr;

    if (num != 0) {
        l = 1;
        r = num;
        do {
            m = (s32)((u32)l + (u32)r) >> 1;
            ptr = GA_RAW(base) + (u32)len * ((u32)m - 1u);
            c = GFNCALL(s32 (*)(void*, void*), GA_RAW(cmp))(key, GP_RAW(void, ptr));
            if (c == 0) return GP_RAW(void, ptr);
            if (c < 0) r = (s32)((u32)m - 1u);
            else l = (s32)((u32)m + 1u);
        } while (l <= r);
    }
    return NULL;
}

/* fmul y fsub en doble con el NaN de Gekko (el de frA, si no el de frB/frC; generado: el NaN por defecto) */
static inline f64 d_mul(f64 a, f64 c) { return ppcfp_nan2(a * c, a, c); }
/* fnmsub frD, a, c, b = −(a·c − b) con un redondeo; un NaN no cambia de signo */
static inline f64 d_fnmsub(f64 a, f64 c, f64 b) {
    f64 r = PPC_FMSUB(a, c, b);
    return isnan(r) ? r : -r;
}

/* raíz de sqrtConsts {3, 0,5, 0}: x == ±0 → x (fcmpo + beqlr); si no, g = frsqrte(x) y 3 pasos de Newton en doble
 * (g·g; g·0,5; 3 − x·g² en fnmsub; g·t) y x·g SIN frsp: el resultado es doble (negativo o NaN: el NaN de frsqrte o el de x) */
f64 sndSqrt(f32 x) {
    f64 g, t;
    int k;

    if (x == 0.0f) return x;
    g = PPC_FRSQRTE(x);
    for (k = 0; k < 3; k++) {
        t = d_mul(g, g);
        g = d_mul(g, 0.5);
        t = d_fnmsub(x, t, 3.0);
        g = d_mul(g, t);
    }
    return d_mul(x, g);
}

/* coseno de _sinConsts (asm con pares de simple; solo cuenta ps0: lo que lee de ps1 son constantes o productos de ps0):
 * a = x + π/2 (ps_sum0); y = |a|·2/π; n = fctiwz(y); f = (y − n)·π/2, menos π/2 si n es impar; z = ±f (cambia el signo si el bit 0 de
 * n ^ n >> 1 vale 1) y la serie z + c0·z³ + c1·z⁵ + c2·z⁷ + c3·z⁹ + c7·z¹¹ con los productos y fmadds del asm; al final, negativo si a < 0
 * (fcmpo: con NaN no). */
static const f32 SC0 = -0x1.555556p-3f, SC1 = 0x1.11110ep-7f, SC2 = -0x1.a01806p-13f, SC3 = 0x1.71729ep-19f;
static const f32 SC4 = 0x1.45f306p-1f /* 2/π */, SC5 = 0x1.921fb6p+0f /* π/2 */, SC7 = 0x1.9a995p-26f;

f32 sndCos(f32 x) {
    f32 a, y, f, z2, z4, a8, b8, a9, b9, t10, r;
    s32 n;
    int neg, flip;

    a = PPC_FADDS(x, SC5);                 /* ps_sum0 f1, f1, f1, f6 */
    neg = a < 0.0f;                        /* fcmpo cr1, f1, f12 */
    y = PPC_FMULS(__builtin_fabsf(a), SC4);
    n = PPC_FCTIWZ(y);
    flip = (((u32)n >> 1) ^ (u32)n) & 1;
    f = PPC_FSUBS(y, PPC_FRSP((f64)n));    /* n con la resta de i2fMagic (2^52 + 2^31) en fsubs */
    f = PPC_FMULS(f, SC5);                 /* ps_muls1 f1, f1, f6 */
    if (n & 1) f = PPC_FSUBS(f, SC5);      /* f11 = ps_merge10 f6: π/2 */
    z2 = PPC_FMULS(f, f);
    if (flip) f = -f;                      /* ps_neg */
    z4 = PPC_FMULS(z2, z2);
    a8 = PPC_FMULS(SC0, f);                /* ps_muls0 f8, f0, f1 */
    b8 = PPC_FMULS(SC1, f);
    a9 = PPC_FMULS(SC2, f);                /* ps_muls0 f9, f2, f1 */
    b9 = PPC_FMULS(SC3, f);
    t10 = PPC_FMULS(f, SC7);               /* ps_muls1 f10, f1, f12 */
    a9 = PPC_FMULS(a9, z4);
    b9 = PPC_FMULS(b9, z4);
    t10 = PPC_FMULS(t10, z4);
    a9 = PPC_FMULS(a9, z2);
    b9 = PPC_FMULS(b9, z2);
    r = PPC_FMADDS(a8, z2, f);
    t10 = PPC_FMULS(t10, z4);
    r = PPC_FMADDS(z4, b8, r);             /* ps_madds1 f1, f5, f8, f1 */
    r = PPC_FADDS(r, a9);
    r = PPC_FMADDS(z2, b9, r);             /* ps_madds1 f1, f4, f9, f1 */
    r = PPC_FMADDS(t10, z2, r);
    if (neg) r = -r;
    return r;
}

/* milisegundos → unidades de 1/256 ms */
void sndConvertMs(gu32* time) { time->v <<= 8; }

/* ticks de la voz → ms·256: (t << 16) / ticks por segundo (divwu: entre 0 da 0) · 1000 >> 5 */
void sndConvertTicks(gu32* time, SYNTH_VOICE* svoice) {
    u32 tps = synthGetTicksPerSecond(svoice);

    time->v = (PPC_DIVWU(time->v << 16, tps) * 1000u) >> 5;
}

u32 sndConvert2Ms(u32 time) { return time >> 8; }
