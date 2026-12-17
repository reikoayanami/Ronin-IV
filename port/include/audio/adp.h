/* RKO (15/11/26 08:22) — T8.3 (A): el decodificador ADP de la unidad de GameCube (el DVD-stream / DTK), propio. C99.
 *
 * Formato (descripción pública del ADPCM «ADP»/DTK, la familia del CD-XA; se ha leído como referencia, sin copiar, Dolphin
 * Source/Core/Core/HW/StreamADPCM.cpp, GPL-2.0-or-later, y comprobado contra el oráculo de B, build/t83/b/adp.py, y ffmpeg adpcm_dtk):
 *   - bloques de 32 B que dan 28 muestras estéreo s16;
 *   - byte 0 = cabecera del canal izquierdo, byte 1 = del derecho (2 y 3 son copias que no se miran);
 *     cabecera: nibble bajo = desplazamiento (0..15), nibble alto = filtro (0..3; 4..15 = sin predicción, como el filtro 0);
 *   - bytes 4..31: la muestra n del izquierdo es el nibble BAJO del byte 4+n y la del derecho el ALTO (con signo);
 *   - predicción en 1/64: filtro 0 → 0; 1 → 60·h1; 2 → 115·h1 − 52·h2; 3 → 98·h1 − 55·h2; se redondea ((p + 32) >> 6) y se satura
 *     a 22 bits con signo; la historia guarda la muestra con 6 bits de fracción, sin saturar: h = ((nibble << 12) >> despl) · 64 + p;
 *     la salida es h >> 6 saturada a s16;
 *   - la historia (h1, h2 por canal) empieza a 0 al empezar cada pista (la unidad, como Dolphin, reinicia el filtro al arrancar el
 *     stream y al pasar a la pista siguiente o dar la vuelta) y sigue de un bloque al siguiente. */
#ifndef PORT_AUDIO_ADP_H
#define PORT_AUDIO_ADP_H

#include <stdint.h>

#define ADP_BLOQUE   32
#define ADP_MUESTRAS 28

typedef struct AdpEstado {
    int32_t h[4]; /* izq h1, izq h2, der h1, der h2 (muestra × 64) */
} AdpEstado;

/* historia a 0 (empezar una pista) */
void adp_reiniciar(AdpEstado* e);
/* un bloque de 32 B → 28 muestras estéreo intercaladas (L, R) en pcm[56] */
void adp_bloque(AdpEstado* e, const uint8_t* blq, int16_t* pcm);

#endif
