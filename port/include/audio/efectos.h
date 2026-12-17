/* RKO (20/11/26 01:19) — T8.16 (C): los efectos de MusyX en la salida del host (port/src/audio/efectos.c). Interno del módulo de audio
 * (salida.c y las pruebas). C99, sin hilos ni reloj de pared en lo que suena: con los mismos eventos, las mismas muestras.
 *
 * Qué hace, con los eventos del flujo sin pérdidas de la DSP (os/dsp_cola.h) en orden:
 *   - LA ARAM DEL HOST: una copia propia de los 16 MiB de la ARAM de la consola a la que se aplican, en orden, las escrituras que apunta la
 *     simulación (au_fx_aram). El renderizador lee las muestras de ella, nunca de la ARAM ni de la RAM de la consola (ADR 007, decisión 7).
 *   - EL TIC: cada foto de la DSP (la lista de órdenes y los PB/SPB de un tic de 5 ms) pasa por A (audio/mx_lista.h: el estado de cada voz
 *     ms a ms) y B (audio/mx_voz.h: la síntesis y la mezcla a los buses a 32 029 Hz, 160 muestras); de los buses L y R (el S y los envíos
 *     a los auxiliares quedan para T8.17) sale un bloque estéreo que se remuestrea 2 → 3 a 48 043 Hz (240 muestras, interpolación lineal
 *     como la música a 32 kHz; retardo de media muestra de entrada) y se deja en espera hasta que la música llegue a su sitio.
 *   - DÓNDE CAE: la muestra de salida i es la hora virtual t0 + i · 843 ticks (t0, la primera foto de la música: el origen del WAV de T8.3).
 *     El bloque de una foto de hora t empieza en la muestra (t − t0) · 2 / 1686 + 720: los 720 (15 ms, 3 bloques de la AI DMA) son la
 *     latencia de la consola, donde la lista del tic escribe en salAiGetDest (el búfer dos por delante del siguiente: suena tres bloques
 *     después; port/src/musyx/hw_dolphin.c). Los bloques seguidos se pegan uno tras otro (si la hora cae a ±120 muestras de donde acabó el
 *     anterior, va justo detrás: la AI DMA es periódica y exacta); si no (fotos perdidas, la AI parada), va donde dice su hora y el hueco es
 *     silencio. Las fotos anteriores a la primera de la música no tienen sitio y se descartan (se cuentan).
 *   - au_fx_mezclar suma a un trozo de la salida (la música, ya hecha) lo que haya de efectos en esas muestras y las da por consumidas.
 *
 * RKO (20/11/26 07:01) — T8.17 (B): LA SALIDA FINAL DE LA DSP, como el microcódigo de MusyX (desensamblado de A en T8.16; direcciones en palabras):
 *   - los auxiliares A/B (A, audio/mx_aux.h) vuelven a la mezcla del estudio antes de subirla (MIX_AUXA/AUXB, antes de UPLOAD_LRS);
 *   - SET_OPPOSITE_LR (0x020B) SIEMBRA los buses finales con el S del tic ANTERIOR (dspSurround, que OUTPUT dejó en la RAM): L = −S,
 *     R = +S, S = 0 (bucle de 160 en 0x0232-0x023B, con SET40: los almacenamientos saturan a 32 bits);
 *   - MIX_AUXB_NOWRITE (0x01F5 → 0x057A) suma a esos buses el principal de cada estudio maestro (L, R y S; saturando a 32 bits);
 *   - OUTPUT (0x0531) copia el bus S final (160 s32, la DRAM 0x0280) a dspSurround para el tic siguiente y escribe en el búfer de la AI
 *     L y R SATURADOS A 16 BITS (LSL16 + lectura de AC.M con SET40: sat16; en el búfer, R primero y L después).
 *   O sea: L = sat16(Lm − S[t−1]), R = sat16(Rm + S[t−1]): el canal S sale en CONTRAFASE en L y R con 5 ms de retraso (la matriz de
 *   Dolby Surround: un decodificador Pro Logic lo saca por detrás). En mono y en estéreo salCalcVolume no pone nada en S (en mono, además,
 *   todas las voces al centro: L = R; hw_volconv.c, synth.c): solo el modo surround (sndOutputMode(2), que GNT4 no usa: set_sound_mode
 *   solo pide 0 y 1) lo llena. El host lo hace igual en los tres modos: el modo lo pone la simulación en los volúmenes.
 *   - EL REMUESTREO 2 → 3: por defecto un FIR polifase con TABLA PROPIA (efectos_2a3.inc, tools/musyx/tabla_2a3.py: 97 taps a 3·32 029 Hz,
 *     Kaiser β = 7, corte 0,92 de la Nyquist de la entrada, Q15 con cada fase sumando 32768; plano hasta 12 kHz, imágenes ≥ 70 dB por debajo
 *     desde 17 kHz; la lineal de T8.16 pierde 3,8 dB a 12 kHz y deja imágenes a −7/−12 dB). Su retardo (24 muestras de salida exactas) se
 *     compensa al colocar el bloque: cae donde caía. No satura: puede pasar de 16 bits (hasta un 12 % en un escalón de fondo de escala);
 *     lo satura la suma con la música, donde satura la consola (la AI suma la DSP remuestreada y el DTK). SCON4_AUDIO_REMUESTREO=lineal (o
 *     AuEfectos.lineal = 1) vuelve a la lineal de T8.16 (para comparar y para la Vita si hiciera falta: ADR 007, decisión 9). */
#ifndef PORT_AUDIO_EFECTOS_H
#define PORT_AUDIO_EFECTOS_H

#include <stdint.h>
#include <stdio.h>

#include "os/dsp_cola.h"

#define AU_FX_ARAM      0x01000000u /* 16 MiB */
#define AU_FX_TIC_32K   160u        /* muestras por tic a 32 029 Hz */
#define AU_FX_TIC_48K   240u        /* las mismas a 48 043 Hz */
#define AU_FX_LATENCIA  720u        /* 15 ms a 48 043 Hz (3 bloques de la AI DMA) */
#define AU_FX_PEGA      120u        /* tolerancia para pegar un bloque al anterior */
#define AU_FX_LEJOS     (48043u * 30u) /* más de 30 s por delante de la música (sin fotos de la música): no se guarda */
#define AU_FX_HIST      32u         /* RKO (20/11/26 07:01) — T8.17 (B): historia del FIR 2 → 3 (taps por fase − 1) */
#define AU_FX_RETARDO   24u         /* retardo del FIR en muestras de salida (se compensa al colocar) */

struct AuFxMotor; /* el estado de A y B (efectos.c) */

/* RKO (23/11/26 21:36) — T8.24 (D): LO QUE LA AI DMA LEE DE LA RAM CUANDO NO SON LOS BÚFERES DE MUSYX (el vídeo: audio/salida.c, au_fx_ai). Va en su
 * PROPIO búfer de salida (no en el de los efectos: el deslizador «efectos» del port no le toca; el «general», sí, en el callback de SDL):
 *   - cada bloque (pares L/R a 32 029 Hz) pasa por el MISMO FIR 2 → 3 que los efectos, con su propia historia, seguida mientras los bloques se
 *     peguen (a ±AU_FX_PEGA de donde acabó el anterior) y a cero al empezar un tramo nuevo; a 48 043 Hz, tal cual;
 *   - cae en la muestra (t − t0) · 2 / 1686 de la salida (t = la hora a la que la AI EMPIEZA el bloque: sin los 720 de latencia de MusyX), con
 *     el retardo del FIR SIN compensar (AU_FX_RETARDO: 0,5 ms tarde, siempre igual; el bloque llega cuando empieza a sonar, sin margen);
 *   - LA TRANSICIÓN MusyX → vídeo: desde esa muestra la AI ya no lee los búferes de MusyX (su registro apunta al vídeo), así que los efectos ya
 *     colocados desde ahí NO SUENAN en la consola: se tiran, y el FIR y el «dónde cae» de los efectos empiezan de cero (la foto siguiente de
 *     MusyX, al volver, va a su hora). Vídeo → MusyX: el último búfer del vídeo suena entero y después vuelven los efectos (en la consola la AI
 *     lee antes 2 búferes VIEJOS de MusyX —lo que dejó la DSP antes del vídeo—: aquí, silencio; ver docs/f8 y el informe de T8.24 D).
 * RKO (24/11/26 13:32) — T8.26 (B): LA VUELTA DEL VÍDEO, COMO LA CONSOLA (medido en Dolphin con ganchos de la AI DMA; decisión del usuario, 24/11/26).
 *   Al empezar el vídeo la AI deja sin tocar el MusyX siguiente y los dos de detrás, que la DSP ya escribió (los dos últimos tics). Al volver,
 *   el tic de la vuelta cae al EMPEZAR el último bloque del vídeo (240 muestras a 32 kHz, no 160) y la AI toca: ese bloque, los 2 búferes
 *   VIEJOS (las 2 últimas fotos antes del vídeo) y luego la foto nueva, a fin + 320 (32 kHz) = fin + 480 (48 kHz), con fin = AuFxAi.sig.
 *   Así que la PRIMERA foto tras un vídeo (hay_sig = 0 por el corte y AuFxAi con bloque) cuya hora caiga en fin + 360 ± AU_FX_PEGA va a
 *   fin + 480 (no a su hora + 720, que la adelantaba 2,5 ms y dejaba luego un hueco de 2,5 ms al soltarse) y, delante, en [fin, fin + 480), las
 *   dos fotos viejas (guardadas al cortar, con el mismo 2 → 3). Con SCON4_AUDIO_WAV_DSP también se vuelcan (Dolphin las vuelca). Solo la
 *   salida del host: la simulación no lo ve. */
#define AU_FX_VUELTA    360u        /* la hora de la 1.ª foto tras un vídeo cae en fin + 360 (48 kHz); la consola la toca en fin + 480 */
#define AU_FX_AI_MAX 1024u /* muestras estéreo por bloque de au_fx_ai como mucho (salida.c parte los mayores) */
typedef struct AuFxAi {
    int32_t* buf;               /* muestras estéreo [base, base + n) de la salida */
    uint64_t base;
    uint32_t n, cap;
    int hay_sig;
    uint64_t sig;               /* dónde caería el bloque siguiente si va pegado */
    int32_t hist[2][AU_FX_HIST];/* historia del FIR */
    /* cuentas */
    uint64_t colocados, tramos, antes_t0, tarde, lejos, no_cero, cortes, tiradas, raros;
    int32_t pico;
} AuFxAi;

/* RKO (24/11/26 09:26) — T8.25 (B): MEDIDA Y VARIANTES REDUCIDAS DEL HOST, para el banco de la Vita (pase M, port/src/vita/banco_mezclador.c). A cero (lo
 * que deja au_fx_iniciar) todo es como siempre: ni una muestra cambia y no se lee ningún reloj.
 *   - medida (AuEfectos.medida, NULL por defecto): el coste del último tic por fases, con el reloj que dé quien mide (ns), y cuántas voces;
 *   - max_voces (0 = todas): como mucho N voces mezcladas. POR VOLUMEN Y CON PERMANENCIA: una voz que entra se queda hasta que deja de
 *     sonar; una nueva entra si hay sitio o si suena más que la más baja de dentro (que sale con su depop, como un corte de la DSP); la
 *     que se queda fuera calla (no se sintetiza ni avanza) hasta que re-arranca. Volumen = envolvente (la mayor del tic) × el mayor de los
 *     volúmenes de L y R;
 *   - src_lineal: el remuestreo de cada voz lineal (srcSelect 1 del microcódigo) en vez del polifase de 4 taps. */
#define AU_FX_FASES 5 /* 0 la lista (A), 1 las voces (B: ADPCM, SRC, envolvente, filtro, mezcla), 2 los auxiliares, 3 la salida final, 4 el 2 → 3 */
#define AU_FX_VOCES 64u
typedef struct AuFxMedida {
    uint64_t (*reloj)(void);  /* ns de un reloj monótono */
    uint64_t ns[AU_FX_FASES]; /* del último tic (au_fx_foto los pone a cero al empezar) */
    uint32_t voces;           /* voces que suenan en algún ms del último tic (antes del límite) */
    uint32_t mezcladas;       /* las que se mezclan (después del límite) */
} AuFxMedida;

typedef struct AuEfectos {
    uint8_t* aram;              /* la ARAM del host (AU_FX_ARAM bytes) */
    struct AuFxMotor* motor;
    FILE* traza;                /* el fichero de SCON4_AUDIO_EFECTOS_TRAZA (arranques y cortes de voz; lo abre y cierra salida.c) o NULL */
    /* RKO (22/11/26 20:10) — T8.18 (C): SCON4_AUDIO_WAV_DSP: la salida de la DSP a 32 029 Hz tal como la escribe en el búfer de la AI DMA (160 muestras
     * por tic, desde la primera foto, también antes de la música), lo que vuelca Dolphin en dspdump.wav; lo abre y cierra salida.c */
    FILE* wav_dsp;
    uint64_t wav_dsp_muestras;
    uint32_t frame;             /* el frame lógico de la última foto de la música (para la traza) */
    int callar;                 /* 1 = sin efectos (SCON4_AUDIO_EFECTOS=0): la ARAM se sigue copiando, el tic no se sintetiza */
    /* dónde cae el siguiente bloque */
    int hay_sig;
    uint64_t sig;
    /* remuestreo 2 → 3: la última muestra de entrada del bloque anterior (lineal) */
    int32_t x_ant[2];
    /* RKO (20/11/26 07:01) — T8.17 (B): el FIR (por defecto) y la salida final de la DSP */
    int lineal;                 /* 1 = la interpolación lineal de T8.16 (SCON4_AUDIO_REMUESTREO=lineal); 0 = el FIR de la tabla */
    int32_t hist[2][AU_FX_HIST];/* las últimas entradas de L y R (FIR) */
    int32_t s_ant[AU_FX_TIC_32K];/* dspSurround: el bus S final del tic anterior (SET_OPPOSITE_LR lo resta de L y lo suma a R) */
    uint64_t sobre16;           /* muestras del remuestreo que pasan de 16 bits (las satura la suma con la música) */
    uint64_t recortes_32;       /* sumas de la salida final de la DSP que saturan a 32 bits (no debería) */
    /* efectos en espera: muestras estéreo [base, base + n) de la salida */
    int32_t* buf;
    uint64_t base;
    uint32_t n, cap;
    /* cuentas (pruebas y diagnóstico) */
    uint64_t fotos, sintetizadas, antes_t0, saltos, tarde, escrituras, bytes_aram, aram_fuera, perdidas_fotos, perdidas_aram;
    uint64_t recortadas, lejos, muestras_no_cero, recortes_salida;
    uint64_t voces_ms;          /* subtramas de voz sintetizadas (de B: el coste por voz) */
    uint64_t sin_lista, errores_lista, s_no_cero, recortes_dsp, arranques, cortes;
    uint32_t errores_bits;      /* MXL_ERR_* de todos los tics */
    int32_t pico;               /* |muestra| más grande de los efectos (antes de sumar la música) */
    uint64_t ns_total, ns_max;  /* coste del tic (A + B + remuestreo), reloj del host: SOLO INFORMATIVO, no entra en nada de lo que suena */
    AuFxAi ai;                  /* RKO (23/11/26 21:36) — T8.24 (D): lo que la AI DMA lee de la RAM (el vídeo) */
    /* RKO (24/11/26 13:32) — T8.26 (B): la vuelta del vídeo (arriba). ult: las 2 últimas fotos sintetizadas (L y R a 32 kHz en [1, 160]; [0] la más
     * vieja); viejos: las de ult al cortar por un vídeo, que suenan al volver; las cuentas, para las pruebas */
    int32_t ult[2][2][AU_FX_TIC_32K + 1];
    int32_t viejos[2][2][AU_FX_TIC_32K + 1];
    int n_ult, n_viejos;
    uint64_t vueltas, viejos_sonados;
    /* RKO (24/11/26 09:26) — T8.25 (B): medida y variantes reducidas (arriba) */
    AuFxMedida* medida;
    uint32_t max_voces;
    int src_lineal;
    uint8_t lim[AU_FX_VOCES];   /* con max_voces, por voz de la DSP: 0 libre, 1 dentro, 2 fuera hasta que re-arranque */
    uint64_t lim_calladas, lim_expulsadas; /* voz·tics callados por el límite; voces sacadas para meter otra más fuerte */
} AuEfectos;

/* 0 = bien; -1 sin memoria (entonces todo lo demás no hace nada) */
int au_fx_iniciar(AuEfectos* fx, int callar);
void au_fx_cerrar(AuEfectos* fx);
/* una escritura en la ARAM (evento DSP_EV_ARAM) */
void au_fx_aram(AuEfectos* fx, uint32_t dir, const uint8_t* datos, uint32_t n);
/* una foto de la DSP; hay_t0/t0: el origen de la salida (la primera foto de la música) */
void au_fx_foto(AuEfectos* fx, const DspFoto* f, int hay_t0, int64_t t0);
/* pruebas: coloca un bloque de buses dados (AU_FX_TIC_32K muestras de L y de R, ya a 16 bits) como si fuera el de una foto de hora t */
void au_fx_bloque_prueba(AuEfectos* fx, int64_t t, int64_t t0, const int32_t* l, const int32_t* r);
/* un evento perdido por el tope del flujo */
void au_fx_perdido(AuEfectos* fx, uint32_t tipo);
/* suma los efectos de las muestras [idx, idx + n) de la salida (ganancia Q16 g_fx: 65536 = tal cual) a m1 → s1 y, si m2 no es NULL, a
 * m2 → s2 (estéreo intercalado; satura a 16 bits; s puede ser su m), y las da por consumidas */
void au_fx_mezclar(AuEfectos* fx, uint64_t idx, uint32_t n, int32_t g_fx, const int16_t* m1, int16_t* s1, const int16_t* m2, int16_t* s2);
/* RKO (20/11/26 07:01) — T8.17 (B): lo mismo con otra ganancia para la segunda salida (la de SDL: el deslizador «efectos» del port), en rampa
 * lineal de g2a a g2b a lo largo de las n muestras (muestra i: g2a + (g2b − g2a)·(i + 1)/n, como la de la música); la primera (el WAV), g1
 * fija. Los recortes se cuentan solo en la primera. */
void au_fx_mezclar_g(AuEfectos* fx, uint64_t idx, uint32_t n, int32_t g1, const int16_t* m1, int16_t* s1, int32_t g2a, int32_t g2b,
                     const int16_t* m2, int16_t* s2);
/* la salida final de la DSP de un tic (SET_OPPOSITE_LR + MIX_AUXB_NOWRITE + OUTPUT, arriba) sobre los buses de los estudios maestros ya
 * con los auxiliares: l/r = sat16(L − S_ant), sat16(R + S_ant) y S_ant = S. Suelta para las pruebas; motor_tic la usa. Devuelve cuántas
 * muestras de L/R saturaron a 16 bits. */
uint32_t au_fx_salida_dsp(AuEfectos* fx, const int32_t* bl, const int32_t* br, const int32_t* bs, int32_t* l, int32_t* r);
/* RKO (23/11/26 21:36) — T8.24 (D): un bloque que la AI DMA lee de la RAM y no es de MusyX (AuFxAi, arriba): n muestras estéreo lr (L, R intercaladas)
 * que empiezan a sonar a la hora virtual t, a medios ticks por muestra (AI_MEDIOS_TICKS_32K o _48K; otra cosa se cuenta y se ignora);
 * hay_t0/t0, el origen de la salida, como en au_fx_foto. Con SCON4_AUDIO_WAV_DSP (wav_dsp) también se vuelca, a 32 029 Hz, tal cual */
void au_fx_ai(AuEfectos* fx, int64_t t, int hay_t0, int64_t t0, const int16_t* lr, uint32_t n, uint32_t medios);
/* RKO (20/11/26 07:07) — T8.17 (B): sin los auxiliares de A (1; SCON4_AUDIO_AUX=0, opción de escucha del port) y sus cuentas (audio/mx_aux.h; NULL sin motor) */
struct MxaCuentas;
void au_fx_sin_aux(AuEfectos* fx, int apagado);
const struct MxaCuentas* au_fx_aux_cuentas(const AuEfectos* fx);
/* RKO (06/12/26 17:35) — T9.14 (B): el modo del salto de la reverb/eco sin envíos (0 sin, 1 con —por defecto—, 2 con sombra, 3-5 mutantes; mx_aux.h) */
void au_fx_aux_salto(AuEfectos* fx, int modo);

#endif
