/* RKO (15/11/26 08:22) — T8.3 (A): el decodificador ADP de la unidad (contrato y fuentes del formato en port/include/audio/adp.h). */
#include "audio/adp.h"

#include <string.h>

void adp_reiniciar(AdpEstado* e) { memset(e, 0, sizeof *e); }

static int32_t saturar(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }

/* una muestra de un canal: nib = 4 bits con signo ya extendido, cab = cabecera del canal, h = su historia */
static int16_t muestra(int32_t nib, uint8_t cab, int32_t* h) {
    int32_t p, v;

    switch (cab >> 4) { /* nibble alto entero: 4..15 = sin predicción (como Dolphin, ffmpeg adpcm_dtk y el oráculo de B) */
    case 1: p = h[0] * 60; break;
    case 2: p = h[0] * 115 - h[1] * 52; break;
    case 3: p = h[0] * 98 - h[1] * 55; break;
    default: p = 0; break;
    }
    /* |h| ≤ 2^22 (predicción de 22 bits + residuo de 2^21 como mucho): |115·h1| + |52·h2| < 2^30, cabe en 32 bits */
    p = saturar((p + 32) >> 6, -0x200000, 0x1FFFFF);
    v = ((nib * 4096) >> (cab & 15)) * 64 + p;
    h[1] = h[0];
    h[0] = v;
    return (int16_t)saturar(v >> 6, -0x8000, 0x7FFF);
}

void adp_bloque(AdpEstado* e, const uint8_t* blq, int16_t* pcm) {
    int n;

    for (n = 0; n < ADP_MUESTRAS; n++) {
        uint8_t b = blq[4 + n];
        int32_t lo = (int32_t)(b & 15), hi = (int32_t)(b >> 4);

        if (lo >= 8) lo -= 16;
        if (hi >= 8) hi -= 16;
        pcm[2 * n] = muestra(lo, blq[0], &e->h[0]);
        pcm[2 * n + 1] = muestra(hi, blq[1], &e->h[2]);
    }
}
