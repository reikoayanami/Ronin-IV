/* RKO (07/11/26 13:01) — T7.12b (C): autoprueba de la semántica de coma flotante del procesador con el modo NI puesto (coro_ftz(1): FZ en ARM,
 * FTZ en x86), para saber en la Vita REAL lo que la ADR 004 deja pendiente y lo que Vita3K puede no emular bien. Imprime los bits:
 *   vacía     = float mínimo normal × 0,5 (resultado subnormal): 00000000 si el FZ/FTZ vacía resultados;
 *   daz       = subnormal 0x00400000 (2^-127) × 2^24 = 2^-103 (normal): 0c000000 si la entrada subnormal se usa (Gekko, x86 sin
 *               DAZ), 00000000 si cuenta como 0 (DAZ: el FZ de ARM lo hace según el manual);
 *   tiny      = (float)(double)(2^-126·(1 − 2^-26)): 00000000 si la «pequeñez» se decide ANTES de redondear (Gekko, ARM),
 *               00800000 si DESPUÉS (x86): la «diferencia conocida» de la ADR 004;
 *   nan       = (float)(NaN 0xFFFFFFFF × 1): ffffffff si se propaga el NaN de la entrada (Gekko, x86; ARM con DN=0), 7fc00000 si sale
 *               el NaN por defecto (ARM con DN=1);
 *   decae     = p = 2^-126·1,866 (0x80eeabc8, el caso de modeldyn.c:13100); p + (0 − p)·0,5: 80eeabc8 si el producto subnormal se
 *               vacía (Gekko con NI, x86 con FTZ), 807755e4 si no (lo que dio Vita3K).
 * Lo que espera el port (= Gekko con NI = el PC): vacía 0, daz 0c000000, tiny 00800000 en x86 (diferencia aceptada), nan ffffffff,
 * decae 80eeabc8. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "coro.h"

int fp_autotest(char* msg, size_t len);

static uint32_t bits(float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
static float de_bits(uint32_t u) {
    float f;
    memcpy(&f, &u, 4);
    return f;
}

int fp_autotest(char* msg, size_t len) {
    volatile float minimo = de_bits(0x00800000u), medio = 0.5f, sub = de_bits(0x00400000u), p24 = 16777216.0f, uno = 1.0f;
    volatile float nan = de_bits(0xFFFFFFFFu), p = de_bits(0x80eeabc8u), cero = 0.0f;
    volatile double tiny_d = 0x1p-126 * (1.0 - 0x1p-26);
    int fz0 = coro_ftz(1);
    uint32_t vacia = bits(minimo * medio);
    uint32_t daz = bits(sub * p24);
    uint32_t tiny = bits((float)tiny_d);
    uint32_t n = bits(nan * uno);
    float k = (cero - p) * medio;
    uint32_t decae = bits(p + k);
    coro_ftz(fz0);
    snprintf(msg, len, "fp (NI): vacía %08x, daz %08x, tiny %08x, nan %08x, decae %08x", vacia, daz, tiny, n, decae);
    return !(vacia == 0 && daz == 0x0c000000u && n == 0xFFFFFFFFu && decae == 0x80eeabc8u);
}
