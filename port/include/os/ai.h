/* RKO (14/11/26 08:53) — T8.1 (A): la AI del port (port/src/os/ai.c): AI DMA virtual común (MusyX en T8.9+, vídeo HVQM4 en T8.19+)
 * y AI-stream (DTK), en tiempo virtual. Firmas del SDK (tp, libs/dolphin/src/ai/ai.c, CC0) con tipos del host: los callbacks son
 * punteros a función del host (se guardan como dirección de consola, gfn_guest_of). Con el sonido apagado (os/sonido.h) todo
 * hace lo de hasta T8.0: las funciones que eran stub no hacen nada y devuelven 0; el AI-stream guarda y devuelve sus valores
 * con la cuenta quieta. C99. */
#ifndef PORT_OS_AI_H
#define PORT_OS_AI_H

#include "os/gos.h"

typedef void (*AIDCallback)(void);
typedef void (*AISCallback)(u32 count);

#define AI_STREAM_STOP      0
#define AI_STREAM_START     1
#define AI_SAMPLERATE_32KHZ 0
#define AI_SAMPLERATE_48KHZ 1

/* Frecuencias reales de la AI (Dolphin, Source/Core/Core/HW/AudioInterface.cpp y AudioCommon/Mixer.h, GPL-2.0-or-later, solo
 * referencia): dividendo fijo 54 MHz × 2 = 108 MHz; divisor de 48 kHz 1124 × 2 (GameCube) y el de 32 kHz 3/2 de ese:
 *   48 kHz → 54 MHz / 1124 ≈ 48 043 Hz;  32 kHz → 54 MHz / 1686 ≈ 32 029 Hz.
 * Con el reloj del port (OS_TIMER_CLOCK = 40,5 MHz) cada muestra dura 843 ticks (48 kHz) y 1264,5 ticks (32 kHz): se cuenta
 * en MEDIOS ticks (1686 y 2529), aritmética entera exacta. */
#define AI_MEDIOS_TICKS_48K 1686u
#define AI_MEDIOS_TICKS_32K 2529u
/* latencia de la interrupción de AI DMA al arrancar (Dolphin, DSP.cpp: 200 ciclos de CPU = 200/12 ticks, redondeado arriba) */
#define AI_DMA_IRQ_LATENCIA 17

/* --- SDK (las que están en el DOL, y las de tp que el port usa por su cuenta) --- */
void AIInit(void* stack);
AIDCallback AIRegisterDMACallback(AIDCallback callback);
void AIInitDMA(u32 start_addr, u32 length);
void AIStartDMA(void);
void AIStopDMA(void);          /* no está en el DOL */
u32 AIGetDMAStartAddr(void);   /* no está en el DOL: el registro (dirección física, la del próximo bloque) */
u32 AIGetDMALength(void);      /* no está en el DOL: ídem, longitud en bytes */
u32 AIGetDMABytesLeft(void);   /* no está en el DOL: bytes que le quedan al bloque en curso (múltiplo de 32) */
BOOL AIGetDMAEnableFlag(void); /* no está en el DOL */
void AISetDSPSampleRate(u32 rate);
u32 AIGetDSPSampleRate(void);
u32 AIGetStreamSampleRate(void);
AISCallback AIRegisterStreamCallback(AISCallback callback);
u32 AIGetStreamSampleCount(void);
void AIResetStreamSampleCount(void);
void AISetStreamTrigger(u32 trigger);
u32 AIGetStreamTrigger(void);  /* no está en el DOL */
void AISetStreamPlayState(u32 state);
u32 AIGetStreamPlayState(void);
void AISetStreamVolLeft(u8 vol);
u8 AIGetStreamVolLeft(void);
void AISetStreamVolRight(u8 vol);
u8 AIGetStreamVolRight(void);

/* --- para el host (salida de sonido, T8.3; vídeo, T8.23) y las pruebas --- */
typedef struct GosAiDma {
    u32 activa;     /* 1 = el DMA está en marcha y hay un bloque en curso */
    u32 addr;       /* dirección de consola (0x80000000 | física) del bloque en curso */
    u32 len;        /* bytes del bloque en curso (múltiplo de 32) */
    u32 n;          /* número de bloques empezados desde gos_init (el primero es el 1) */
    OSTime t0, t1;  /* inicio y fin del bloque en curso, en tiempo virtual */
    u32 medios;     /* medios ticks por muestra estéreo del bloque (1686 o 2529) */
} GosAiDma;
/* Estado del AI DMA (todo a 0 con el sonido apagado). */
void gos_ai_dma(GosAiDma* out);
void gos_ai_reset(void);
/* RKO (23/11/26 21:35) — T8.24 (D): GANCHO DEL HOST al EMPEZAR cada bloque de la AI DMA (cuando el registro se copia al bloque en curso con
 * longitud ≠ 0: dma_copiar), en el hilo de la simulación, con la dirección de consola (0x80000000 | física), los bytes, la hora virtual a la
 * que empieza a sonar y los medios ticks por muestra (1686 o 2529). Es para la salida de sonido (audio/salida.c: lo que la AI lee de la RAM
 * cuando no son los búferes de MusyX, o sea, el vídeo). NULL por defecto (lockstep, ctest, sin salida): ni se llama. El gancho solo LEE la
 * RAM de consola: nada de lo que hace vuelve al juego. */
typedef void (*GosAiDmaGancho)(u32 addr, u32 len, OSTime t0, u32 medios);
extern GosAiDmaGancho gos_ai_dma_gancho;

/* RKO (14/11/26 15:14) — T8.2 (A): la unidad del DVD-stream ahora (sonido encendido; todo a 0 si está apagado). Se calcula sobre
 * una copia: llamarla no cambia nada de la simulación. Para la salida de sonido (T8.3: qué bloque ADP del disco suena) y las
 * pruebas. Semántica en port/src/os/ai.c, sección DVD-stream. */
typedef struct GosDvdStream {
    u32 activo;          /* 1 = hay stream (m_stream de Dolphin; «¿suena?» = 1) */
    u32 corriendo;       /* 1 = avanza ahora (activo y la AI en marcha) */
    u32 parar_al_final;  /* «parar al final» pendiente */
    u32 inicio, longitud;            /* pista en curso: bytes en el disco */
    u32 sig_inicio, sig_longitud;    /* la siguiente (sin otro E1, la misma) */
    u32 muestras;        /* muestras estéreo de la pista en curso ya reproducidas (28 por bloque ADP de 32 B) */
    u32 posicion;        /* inicio + 32 · floor(muestras / 28): el bloque que suena */
    u32 fines;           /* finales de pista desde gos_init */
    OSTime t_fin;        /* hora virtual exacta del último final */
    OSTime t_fin_prevista;   /* si corriendo: la hora a la que acabará la en curso si la AI no cambia; si no, 0 */
    u32 medios;          /* medios ticks por muestra (1686 = 48 043 Hz, 2529 = 32 029 Hz) */
} GosDvdStream;
void gos_dvd_stream(GosDvdStream* out);

#endif
