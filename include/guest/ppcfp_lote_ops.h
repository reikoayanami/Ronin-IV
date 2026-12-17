/* RKO (27/11/26 10:37) — T9.6 (A): las operaciones de los lotes exactos (las l_* de T9.4, port/src/os/ppcfp_lote.c), en una cabecera para que las
 * use también O7 (port/src/musyx/reverb.c, HandleReverb). Texto movido tal cual de ppcfp_lote.c; único cambio: l_s_diminuto (fuera
 * de línea y fría) pasó a extern y la revisión (R) la devolvió a static: ver l_s_diminuto abajo.
 * Lo que garantizan (comentario de ppcfp_lote.c): con entradas normales o ±0 (l_ent), cada l_* hace la MISMA cuenta en doble que la
 * vía lenta de ppcfp.h con operandos float (producto exacto, un redondeo en doble, el empate de FMADDS con 2Sum, y luego a simple) y
 * marca en *mal (bit 0) lo único en que la vía lenta dependería del NI (diminuto con NI = 0). Interna: solo para los lotes. */
#ifndef GUEST_PPCFP_LOTE_OPS_H
#define GUEST_PPCFP_LOTE_OPS_H

#include <string.h>
#include "guest/gtypes.h"
#include "guest/ppcfp.h"

#define L static inline __attribute__((always_inline))

L f32 l_f(u32 w) {
    f32 f;
    memcpy(&f, &w, 4);
    return f;
}
L u32 l_w(f32 f) {
    u32 w;
    memcpy(&w, &f, 4);
    return w;
}
/* entrada mala: subnormal (0 < 2|w| < 2^24), inf o NaN */
L u32 l_ent(u32 w) {
    u32 a = w << 1;
    return (a - 1u < 0x00FFFFFFu) | (a >= 0xFF000000u);
}
/* salida mala: NaN */
L u32 l_sal(u32 w) { return (w << 1) > 0xFF000000u; }
/* a simple, con la prueba de «diminuto» (0 < |r| < 2^-126; 2·bits − 1 deja el 0 arriba del todo).
 * RKO (26/11/26 18:04) — T9.4 (R): con NI = 1 (el juego entero, desde OSInit) el diminuto ya no cae: sale ±0 con el signo de r, lo
 * mismo que ppcfp_single, y un ±0 es una entrada válida de lo que sigue (el invariante «normal o cero» se mantiene). Solo con NI = 0
 * cae (ahí ppcfp_single deja el subnormal del host, que el lote no quiere ver). Rama rara y fuera de línea (l_s_diminuto: en línea,
 * el código de los lotes casi se duplicaba en ARM, 15 → 28 KB; así, 18,7 KB): el NI se lee solo dentro. Lo encontró
 * el contador de B: el 10,4 % de las PSMTXInverse de sg4_modo_ver_1v1 y sg4_entreno caían por una matriz casi identidad con
 * términos fuera de la diagonal de ±1e-30 (sus productos, ≈ 1e-59, son diminutos legítimos). */
/* El caso raro, fuera de línea (no infla cada sitio): con NI = 1, los bits de ±0 (los de ppcfp_single); con NI = 0, 1 (un
 * subnormal de doble que no se usa: el bit 0 marca la caída) */
/* RKO (27/11/26 11:41) — T9.6 (R): otra vez static en cada unidad (como en T9.4), no extern: una función global obliga a guardar todos los registros
 * de coma flotante alrededor de la llamada (sin IPA-RA si es interponible: -fPIC/PIE del PC), y en x86-64 el código de los lotes de O2
 * cambiaba (ppcfp_lote.o: +3-5 % en inverse, invxpose, multvec y project); así ppcfp_lote.o vuelve a ser el de HEAD
 * en x86-64, i686 y los tres modos de la Vita, y la copia cuesta unas pocas instrucciones. */
static __attribute__((noinline, cold, unused)) u64 l_s_diminuto(u64 b) { return PPC_GET_NI() ? b & 0x8000000000000000ull : 1; }
L f32 l_s(f64 r, u32* mal) {
    u64 b = ppcfp_bits(r);

    if (__builtin_expect((b << 1) - 1 < 0x701FFFFFFFFFFFFFull, 0)) {
        b = l_s_diminuto(b);
        *mal |= (u32)b & 1;
        r = ppcfp_dbl(b);
    }
    return (f32)r;
}
/* a·c + bs con un solo redondeo a simple: ppcfp_madd_fff copiada. RKO (26/11/26 16:50) — T9.4 (A): el empate (la misma prueba
 * entera de la palabra baja) NO cae a la vía lenta: lo arregla aquí con las mismas operaciones (2Sum) que ppcfp_madd_fff,
 * porque con traslaciones (fmadds 1·a3 + v de PSMTXConcat) la suma exacta cae en el punto medio muy a menudo (≈ la
 * mitad de los Concat de un microbanco caían). Rama rara; todo en dobles normales (ningún FZ la toca). */
L f32 l_madd(f32 a, f32 c, f64 bs, u32* mal) {
    f64 r = (f64)a * c + bs;
    u64 rb = ppcfp_bits(r);

    if (__builtin_expect(((u32)rb & 0x1FFFFFFFu) == 0x10000000u, 0)) {
        f64 ap = bs - r, bp = r + ap;
        f64 da = (f64)a * c + ap, db = bs - bp;
        f64 err = da + db;

        if (err != 0.0) r = ppcfp_dbl((err > 0.0) == (r > 0.0) ? rb + 1 : rb - 1);
    }
    return l_s(r, mal);
}
L f32 l_fmuls(f32 a, f32 c, u32* mal) { return l_s((f64)a * c, mal); }
L f32 l_fmadds(f32 a, f32 c, f32 b, u32* mal) { return l_madd(a, c, (f64)b, mal); }
L f32 l_fmsubs(f32 a, f32 c, f32 b, u32* mal) { return l_madd(a, c, -(f64)b, mal); }
L f32 l_fnmadds(f32 a, f32 c, f32 b, u32* mal) { return -l_fmadds(a, c, b, mal); }
L f32 l_fnmsubs(f32 a, f32 c, f32 b, u32* mal) { return -l_fmsubs(a, c, b, mal); }
L f32 l_fadds(f32 a, f32 b, u32* mal) { return l_s((f64)a + (f64)b, mal); }
L f32 l_fsubs(f32 a, f32 b, u32* mal) { return l_s((f64)a - (f64)b, mal); }
L f32 l_fdivs(f32 a, f32 b, u32* mal) { return l_s((f64)a / (f64)b, mal); }

/* [p, p + n) y [q, q + m) se solapan */
L int l_solapa(const void* p, u32 n, const void* q, u32 m) {
    const char* a = (const char*)p;
    const char* b = (const char*)q;
    return a < b + m && b < a + n;
}

#endif /* GUEST_PPCFP_LOTE_OPS_H */
