/* RKO (15/11/26 08:22) — T8.3 (A): el render de la música en tiempo virtual (port/src/audio/render.c): de una secuencia de fotos del
 * DVD-stream (una por frame lógico, la cola de salida.c) a PCM estéreo s16 a 48 043 Hz, lo que tocaría la unidad. Sin hilos ni
 * reloj: con las mismas fotos y el mismo disco, las mismas muestras (el WAV repetible y las pruebas). Interno del módulo (salida.c
 * y port/tests/test_audio.c). C99.
 *
 * Cada foto trae la hora virtual y el estado de la unidad (GosDvdStream, os/ai.h). Entre dos fotos P y C:
 *   - lo que ha sonado del stream sale de muestras/inicio/fines: el resto de la pista de P (si acabó: C.fines > P.fines), las vueltas
 *     enteras de la siguiente, y el principio de la de C hasta C.muestras; el final cae en su muestra exacta (dentro del frame);
 *   - silencio cuando el stream no suena (parado tras «parar al final», cancelado, sin preparar) o la AI está en pausa (la posición no
 *     avanza): su duración sale de la hora virtual. El silencio va DESPUÉS de lo que sonó si el stream se paró en el intervalo y
 *     ANTES si empezó; mientras el stream suena seguido no se mete ninguna muestra de relleno (el contador del stream y el de la salida
 *     son la misma cuenta: solo se re-sincronizan en los silencios);
 *   - 32 029 Hz: interpolación lineal a 48 043 Hz (exactamente 2 → 3); 48 043 Hz: las muestras tal cual;
 *   - volumen: el del AI-stream (lineal, 255 = 1,0), en rampa lineal de la foto P a la C a lo largo del intervalo (a 255, exacto);
 *   - «sin hueco» (foto.sin_hueco): al acabar con «parar al final» una pista que el DTK va a volver a preparar igual (foto.dtk_misma),
 *     el render sigue con la misma pista desde su principio en vez del silencio, y cuando la simulación la re-arranca sigue con la
 *     suya (absorbe el re-arranque: no se oye dos veces el principio, ni la bajada del volumen y la pausa de la AI con que el DTK la
 *     vuelve a preparar). Sale del bucle (fundido de 5 ms) si suena otra pista, si el DTK ya no la va a repetir, si se apaga la opción
 *     o si el hueco pasa de 4 s. */
#ifndef PORT_AUDIO_RENDER_H
#define PORT_AUDIO_RENDER_H

#include <stdint.h>

#include "audio/adp.h"
#include "os/ai.h"

#define AU_HZ        48043u /* frecuencia de salida (la del AI-stream a 48 kHz: 54 MHz / 1124) */
#define AU_FUNDIDO   240u   /* 5 ms a 48 043 Hz: fundidos del host (salida del bucle «sin hueco») */

/* la foto de un frame lógico (salida.c la llena en el hilo de la simulación; las pruebas, a mano) */
typedef struct AuFoto {
    uint32_t n;          /* número de foto (1, 2, …) */
    uint32_t frame;      /* frame lógico (GameState+0x34) */
    int64_t t;           /* hora virtual (OSGetTime) */
    GosDvdStream s;      /* la unidad (gos_dvd_stream) */
    uint8_t vol_l, vol_r;/* volumen del AI-stream (AIGetStreamVolLeft/Right, 0-255) */
    uint8_t dtk_misma;   /* 1 = el DTK volverá a preparar la misma pista cuando acabe (repetición 2, o 1 con una sola pista) */
    uint8_t sin_hueco;   /* la opción «sin hueco» en ese frame */
    /* RKO (15/11/26 08:40) — T8.3 (A): para el bucle «sin hueco», lo que el DTK quiere: al re-preparar la pista, __DTKStopAi pone el volumen del AI
     * a 0 y lo pausa unos frames (el re-arranque que hay que absorber); dentro del bucle valen el volumen guardado del DTK y la pausa solo
     * si es la del DTK (estado 2) */
    uint8_t dtk_estado;  /* 0 parado, 1 sonando, 2 en pausa, 3 cambiando */
    uint8_t dtk_vol_l, dtk_vol_r; /* volumen guardado del DTK (DTKSetVolume) */
    /* RKO (20/11/26 01:20) — T8.16 (C): el número de secuencia común con el flujo de la DSP (os/dsp_cola.h, gos_dsp_flujo_secuencia): el hilo de audio
     * junta las dos colas en el orden de la simulación. 0 = sin flujo (solo música). render.c no lo mira */
    uint64_t sec;
} AuFoto;

/* lectura del disco: 0 = bien. Lo que no se puede leer sale como silencio */
typedef int (*AuLeer)(void* ctx, uint32_t off, uint32_t len, uint8_t* buf);
/* salida del render: n muestras estéreo intercaladas */
typedef void (*AuEmitir)(void* ctx, const int16_t* pcm, uint32_t n);

/* una pista ADP en curso de decodificación */
typedef struct AuVoz {
    uint32_t inicio, longitud; /* bytes en el disco; longitud 0 = ninguna */
    uint32_t pos;              /* siguiente muestra de la pista */
    uint32_t blq;              /* bloque que hay en pcm (UINT32_MAX = ninguno) */
    AdpEstado adp;
    int16_t pcm[2 * ADP_MUESTRAS];
} AuVoz;

typedef struct AuRender {
    AuLeer leer;
    void* leer_ctx;
    AuEmitir emitir;
    void* emitir_ctx;
    int hay_prev;
    AuFoto prev;
    int64_t t0;          /* hora de la primera foto: la muestra 0 de la salida */
    uint64_t emitidas;   /* muestras de salida dadas */
    AuVoz voz;           /* la que sigue al stream */
    /* 32 kHz → 48 kHz */
    uint32_t fase;
    int32_t x0[2], x1[2];
    /* «sin hueco» */
    int bucle;
    AuVoz bvoz;
    uint64_t b_hueco;    /* muestras seguidas con el stream parado dentro del bucle */
    AuVoz svoz;          /* voz que sale con fundido */
    uint32_t s_rest;
    /* intervalo en curso: rampa de volumen */
    uint64_t i_pos, i_n;
    uint32_t v0[2], v1[2];
    /* salida a trozos */
    int16_t buf[2 * 1024];
    uint32_t nbuf;
    /* cuentas (pruebas y diagnóstico) */
    uint32_t fotos, bucles, salidas_bucle, errores, saltos;
    int64_t dt_max;      /* el intervalo más largo entre dos fotos (ticks): cargas sin frame lógico */
    uint32_t dt_largos;  /* intervalos de más de 50 ms */
} AuRender;

void au_render_iniciar(AuRender* r, AuLeer leer, void* leer_ctx, AuEmitir emitir, void* emitir_ctx);
/* la foto siguiente: emite lo que ha sonado desde la anterior (la primera solo fija el origen) */
void au_render_foto(AuRender* r, const AuFoto* f);
/* muestras de salida que corresponden a la hora virtual t (desde la primera foto) */
uint64_t au_render_reloj(const AuRender* r, int64_t t);

#endif
